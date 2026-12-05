// Engine: EFF lasso patterns (curve sampling, IFV accessors), LIP::Apply, ACT/RDP IFV accessors.
#include "LyN/lyn.h"

struct MTH_tt_Curve;
struct LOA_tt_Ref;
struct GOM_morph;

// Lasso state, pointed to by EFF+0x234 (size >= 0x64).
struct EFF_LS_ {
    unsigned long a00;              // 0x00
    unsigned long count;            // 0x04 samples in use
    void* data;                     // 0x08 sample buffer, 12 bytes per sample
    short flag0c;                   // 0x0C set to 1 by FirstInit
    unsigned long cap;              // 0x10 sample capacity (IFV 0x64, clamped to 1000)
    long a14;                       // 0x14 IFV 0x65 (init -1)
    long a18;                       // 0x18 IFV 0x66
    float f1c, f20, f24, f28;       // 0x1C..0x28 IFV 0x64..0x67 (init 1, 1, 0.1, 1)
    MTH_tt_Vector3 v2c;             // 0x2C base point (IFV 0x64)
    MTH_tt_Vector3 v38;             // 0x38 IFV 0x65
    MTH_tt_Vector3 v44;             // 0x44 IFV 0x66
    MTH_tt_Vector3 v50;             // 0x50 IFV 0x67
    MTH_tt_Curve* c5c;              // 0x5C curve A (loaded, destroyed with the lasso)
    MTH_tt_Curve* c60;              // 0x60 curve B
};

// EFF object: EFF+0x18 object (matrix source), EFF+0x22C flags (bit 0), EFF+0x234 lasso state.
class EFF {
public:
    char pad00[0x18];
    void* obj18;
    char pad1c[0x22C - 0x1C];
    unsigned short flags22c;
    char pad22e[0x234 - 0x22E];
    EFF_LS_* st;

    void Lasso_SampleCurve();
    void Lasso_SampleZero();
    void Lasso_AllocPattern();
    void Lasso_Destroy();
    void Lasso_FirstInit();
    void Lasso_Duplicate(EFF* other);
    void Lasso_Prepare_K3DRender();
    unsigned long* Lasso_Load(unsigned long* p);
    void Lasso_IFVSeti(long id, long v);
    long Lasso_IFVGeti(long id);
    void Lasso_IFVSetf(long id, float v);
    float Lasso_IFVGetf(long id);
    void Lasso_IFVSetv(long id, MTH_tt_Vector3* v);
    MTH_tt_Vector3* Lasso_IFVGetv(long id);
};

// Engine externals (declared where used; see docs/MAIN_DOL_GUIDE.md).
extern char lbl_804A807C[0x480];                 // heap descriptor table
extern void* lbl_8054DD80;                       // loader context
extern void* lbl_8054DF98;                       // current LIP
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void* fn_8006D108(void* obj, long a, long b);
extern "C" unsigned long fn_8002CCDC(char** s, long kind, long a, long b);
extern "C" float fn_8002CE54(char** s, long kind, long a);
extern "C" unsigned short fn_8002CC1C(char** s, long kind, long a);
extern "C" void fn_8002CE84(MTH_tt_Vector3* dst, char** cur, unsigned char mode, const char* name);
extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(), void* ctx, unsigned long flags);
extern "C" long fn_80026B40(long v);
extern "C" void fn_800837F8(void* self, long id, float v);
extern "C" void fn_80188828(void* o, void* a, float f, long mode);
extern "C" float fn_80188C50(void* o, void* a, float f, long b, long c, long d, long e);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);
void MTH_CurveDestroyFile(MTH_tt_Curve* c);
void LOA_AddRefToAddress(void* p, long n);
void MTH_p_Callback_CurveLoad(LOA_tt_Ref* r);

// Sample the curves over the pattern: each sample is base + (diff * t) + curveA(t)*v44 + curveB(t)*v50.
// NONMATCHING: 92% register allocation of the curve temporaries, reload order of the lasso pointer
void EFF::Lasso_SampleCurve() {
    if (st->count == 0) return;
    MTH_tt_Vector3 diff;
    fn_80010CE0(&diff, &st->v38, &st->v2c);
    float step = 1.0f / (float)(st->cap + 1);
    for (unsigned long i = 0; i < st->cap; i++) {
        float t = (float)(i + 1) * step;
        MTH_tt_Vector3 dt;
        fn_80015FD4(&dt, &diff, t);
        EFF_LS_* s = st;
        float fa = 0.0f;
        float fb = fa;
        if (s->c5c != 0) {
            float c = MTH_f32_CurveInterpolate(s->c5c, t * *(float*)((char*)s->c5c + 4));
            fa = s->f1c * c;
        }
        if (st->c60 != 0) {
            float c = MTH_f32_CurveInterpolate(st->c60, t * *(float*)((char*)st->c60 + 4));
            fb = st->f20 * c;
        }
        MTH_tt_Vector3 a20, a14, a8;
        fn_80015FD4(&a20, &st->v44, fa);
        fn_80015FD4(&a14, &st->v50, fb);
        MTH_Vec3Add(&a8, &dt, &a20);
        MTH_Vec3Add(&a8, &a8, &a14);
        MTH_Vec3Add((MTH_tt_Vector3*)((char*)st->data + i * 12), &st->v2c, &a8);
    }
}

void EFF::Lasso_SampleZero() {
    if (st->count == 0) return;
    if (st->count == st->cap) return;
    Lasso_AllocPattern();
}

// Resize the sample buffer to the nearest 2^n-1 capacity and resample the old pattern into it.
extern "C" void* memset(void* p, int c, unsigned long n);
struct MEM_HeapSlot_ { void* owner; char pad[0x28]; };   // heap table lbl_804A807C+0x3C, stride 0x2C
// NONMATCHING: 98.6% register allocation only: this/size swapped (r31/r30) and the first copy loop's volatile
// registers rotated; logic, block layout and every instruction otherwise verified
void EFF::Lasso_AllocPattern() {
    unsigned long size;
    if (st->cap == 0) {
        st->count = 0;
        fn_800403C4(lbl_804A807C, st->data);
        st->data = 0;
        return;
    }
    unsigned long bits = 0;
    unsigned long n = st->cap;
    while (n != 0) {
        n >>= 1;
        bits++;
    }
    unsigned long full = (1ul << bits) - 1;
    unsigned long lowm = (1ul << (bits - 1)) - 1;
    if (full - st->cap > st->cap - lowm) st->cap = lowm;
    else st->cap = full;
    size = st->cap * 12;
    if (st->count != 0) {
        if (st->cap < st->count) {
            unsigned long step = (st->count + 1) / (st->cap + 1);
            unsigned long src = step - 1;
            for (unsigned long i = 0; i < st->cap; i++) {
                MTH_M_VecCopy((MTH_tt_Vector3*)((char*)st->data + i * 12), (MTH_tt_Vector3*)((char*)st->data + src * 12));
                src += step;
            }
            st->data = fn_800404E8(lbl_804A807C, st->data, size);
        } else {
            st->data = fn_800404E8(lbl_804A807C, st->data, size);
            memset(st->data, 0, size);
            unsigned long step = (st->cap + 1) / (st->count + 1);
            unsigned long dst = step - 1;
            for (unsigned long i = 0; i < st->count; i++) {
                MTH_M_VecCopy((MTH_tt_Vector3*)((char*)st->data + dst * 12), (MTH_tt_Vector3*)((char*)st->data + i * 12));
                dst += step;
            }
        }
        st->count = st->cap;
    } else {
        unsigned long* tab = fn_802CC540(0);
        unsigned long idx = tab ? tab[*(unsigned long*)(lbl_804A807C + 0x388)] : 0;
        st->data = fn_800400DC(lbl_804A807C, size, ((MEM_HeapSlot_*)(lbl_804A807C + 0x3C))[idx].owner);
        st->count = st->cap;
        Lasso_SampleZero();
    }
}

void EFF::Lasso_Destroy() {
    if (st->count != 0) {
        st->count = 0;
        fn_800403C4(lbl_804A807C, st->data);
        st->data = 0;
    }
    MTH_CurveDestroyFile(st->c5c);
    MTH_CurveDestroyFile(st->c60);
    fn_800403C4(lbl_804A807C, st);
    st = 0;
}

// Vector copy with a compiler-allocated temporary: a hard-coded f0 in the asm (MTH_M_VecCopy) keeps the allocator
// off f0 for the whole function, the target uses f0 for later float constants.
#define LASSO_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
// Base point and end point from the object matrix (translation row 0x80), end += 5 * X axis (row 0x40).
void EFF::Lasso_FirstInit() {
    if (flags22c & 1) {
        fn_80017540(&st->v2c, 0.0f, 0.0f, 0.0f);
        fn_80017540(&st->v38, 5.0f, 0.0f, 0.0f);
    } else {
        void* m1 = fn_8006D108(obj18, 1, 1);
        LASSO_VecCopyR(&st->v2c, (MTH_tt_Vector3*)((char*)m1 + 0x80));
        void* m2 = fn_8006D108(obj18, 1, 1);
        LASSO_VecCopyR(&st->v38, (MTH_tt_Vector3*)((char*)m2 + 0x80));
        register float k = 5.0f;
        void* m3 = fn_8006D108(obj18, 1, 1);
        {
            register const MTH_tt_Vector3* _a = (MTH_tt_Vector3*)((char*)m3 + 0x40);
            register MTH_tt_Vector3* _v = &st->v38;
            register float az, vz, axy, vxy;
            asm {
                psq_l axy, 0(_a), 0, 0
                psq_l vxy, 0(_v), 0, 0
                lfs vz, 8(_v)
                lfs az, 8(_a)
                ps_madds0 vxy, axy, k, vxy
                psq_st vxy, 0(_v), 0, 0
                fmadds vz, az, k, vz
                stfs vz, 8(_v)
            }
        }
    }
    fn_80017540(&st->v44, 0.0f, 1.0f, 0.0f);
    fn_80017540(&st->v50, 0.0f, 0.0f, 1.0f);
    st->f24 = 0.1f;
    st->f1c = 1.0f;
    st->f20 = 1.0f;
    st->cap = 15;
    st->count = 0;
    st->a14 = -1;
    st->data = 0;
    st->c5c = 0;
    st->c60 = 0;
    st->f28 = 1.0f;
    st->flag0c = 1;
}

void EFF::Lasso_Duplicate(EFF* other) {
    st->count = 0;
    st->data = 0;
    other->st->c5c = st->c5c;
    other->st->c60 = st->c60;
    LOA_AddRefToAddress(st->c5c, 1);
    LOA_AddRefToAddress(st->c60, 1);
}

extern "C" void fn_801384DC(EFF* self) {
    self->Lasso_SampleZero();
}

extern "C" void fn_801384E0() {
}

void EFF::Lasso_Prepare_K3DRender() {
    if (st->count != st->cap) Lasso_AllocPattern();
    Lasso_SampleCurve();
}

// Read a lasso from the stream: four counts/floats, the base vectors and two curves. Returns the advanced cursor.
// NONMATCHING: 98% one extra instruction (464 vs 460 bytes); register allocation of the buffer cursor
unsigned long* EFF::Lasso_Load(unsigned long* p) {
    char* buf = (char*)p;
    st->cap = fn_8002CCDC(&buf, 2, 0, 0);
    st->a14 = fn_8002CCDC(&buf, 2, 0, 0);
    st->a18 = fn_8002CCDC(&buf, 2, 0, 0);
    st->f1c = fn_8002CE54(&buf, 2, 0);
    st->f20 = fn_8002CE54(&buf, 2, 0);
    st->f24 = fn_8002CE54(&buf, 2, 0);
    st->f28 = fn_8002CE54(&buf, 2, 0);
    st->flag0c = (short)fn_8002CC1C(&buf, 2, 0);
    fn_8002CE84(&st->v2c, &buf, 2, 0);
    fn_8002CE84(&st->v38, &buf, 2, 0);
    fn_8002CE84(&st->v44, &buf, 2, 0);
    fn_8002CE84(&st->v50, &buf, 2, 0);
    unsigned long id = fn_8002CCDC(&buf, 2, 0, 0);
    if (id != 0) fn_800312A4(id, &st->c5c, (void (*)())MTH_p_Callback_CurveLoad, lbl_8054DD80, 0);
    id = fn_8002CCDC(&buf, 2, 0, 0);
    if (id != 0) fn_800312A4(id, &st->c60, (void (*)())MTH_p_Callback_CurveLoad, lbl_8054DD80, 0);
    return (unsigned long*)buf;
}

void EFF::Lasso_IFVSeti(long id, long v) {
    switch (id) {
    case 0x64:
        st->cap = ((unsigned long)v > 0x3E8) ? 0x3E8 : v;
        break;
    case 0x65:
        st->a14 = v;
        break;
    case 0x66:
        st->a18 = v;
        break;
    }
}

long EFF::Lasso_IFVGeti(long id) {
    switch (id) {
    case 0x64: return st->cap;
    case 0x65: return st->a14;
    case 0x66: return st->a18;
    }
    return 0;
}

void EFF::Lasso_IFVSetf(long id, float v) {
    switch (id) {
    case 0x64: st->f1c = v; break;
    case 0x65: st->f20 = v; break;
    case 0x66: st->f24 = v; break;
    case 0x67: st->f28 = v; break;
    }
}

float EFF::Lasso_IFVGetf(long id) {
    switch (id) {
    case 0x64: return st->f1c;
    case 0x65: return st->f20;
    case 0x66: return st->f24;
    case 0x67: return st->f28;
    }
    return 0.0f;
}

void EFF::Lasso_IFVSetv(long id, MTH_tt_Vector3* v) {
    switch (id) {
    case 0x64: MTH_M_VecCopy(&st->v2c, v); break;
    case 0x65: MTH_M_VecCopy(&st->v38, v); break;
    case 0x66: MTH_M_VecCopy(&st->v44, v); break;
    case 0x67: MTH_M_VecCopy(&st->v50, v); break;
    }
}

MTH_tt_Vector3* EFF::Lasso_IFVGetv(long id) {
    switch (id) {
    case 0x64: return &st->v2c;
    case 0x65: return &st->v38;
    case 0x66: return &st->v44;
    case 0x67: return &st->v50;
    }
    return 0;
}

// LIP (light/ live effect) object: +0x18 object, +0x24 / +0x50 sub-objects, +0x4C id, +0x78 result flag.
extern float lbl_8054DBB8;                       // frame step (time delta)
class LIP {
public:
    char p00[0x18];
    void* obj18;
    char p1c[0x08];
    void* o24;
    char a28[0x24];
    unsigned short u4c;
    char p4e[2];
    void* o50;
    char a54[0x24];
    long f78;

    void Apply();
    long GetGomInstance(GOM_morph** out, void* o, unsigned long n);
};

// NONMATCHING: 99.8% register allocation of the this pointer
void LIP::Apply() {
    if (o24 != 0) {
        lbl_8054DF98 = this;
        GOM_morph* m;
        if (GetGomInstance(&m, obj18, u4c) != 0) {
            fn_80188828(o24, &a28, lbl_8054DBB8, 1);
        }
    }
    if (o50 != 0) {
        lbl_8054DF98 = this;
        f78 = fn_80188C50(o50, &a54, lbl_8054DBB8, 0, 0, 0, 0) > 0.0f;
    }
}

// Forward to the ACT's sub-object (only the id 0x64 is handled here).
extern "C" void fn_801389C4(void* self, long id, float v) {
    if (id != 0x64) return;
    fn_800837F8(self, 0, v);
}

extern "C" float fn_801389D8(void* self, long id) {
    if (id == 0x64) {
        char* sub = *(char**)((char*)self + 0x30);
        return *(float*)(sub + 0x4C);
    }
    return 0.0f;
}

// RDP render-state data, pointed to by RDP+0x20.
struct RDP_D_ {
    char p00;
    unsigned char b01, b02, b03;    // 0x01..0x03 (ids 1..3)
    long i04, i08, i0c;             // 0x04, 0x08, 0x0C (ids 0x64..0x66, via fn_80026B40)
    char p10[4];
    float f14, f18, f1c, f20;       // 0x14..0x20 (ids 0x140..0x143 area)
    unsigned char b24, b25;         // 0x24, 0x25 (ids 0x12C, 0x12D)
    char p26[2];
    float f28, f2c, f30, f34;       // 0x28..0x34
    long i38;                       // 0x38 (id 0x190)
    float f3c, f40;                 // 0x3C, 0x40
    long i44;                       // 0x44 (id 0x191, via fn_80026B40)
    float f48, f4c, f50, f54, f58;  // 0x48..0x58
    long i5c, i60, i64, i68;        // 0x5C..0x68
    float f6c, f70;                 // 0x6C, 0x70
    char p74[4];
    float f7c, f80;                 // 0x7C, 0x80
};

class RDP {
public:
    char p00[0x20];
    RDP_D_* d;

    void IFVSeti(long id, long v);
    long IFVGeti(long id);
    void IFVSetf(long id, float v);
    float IFVGetf(long id);
};

void RDP::IFVSeti(long id, long v) {
    switch (id) {
    case 0x1:   d->b01 = (unsigned char)v; break;
    case 0x2:   d->b02 = (unsigned char)v; break;
    case 0x3:   d->b03 = (unsigned char)v; break;
    case 0x64:  d->i04 = fn_80026B40(v); break;
    case 0x65:  d->i08 = fn_80026B40(v); break;
    case 0x66:  d->i0c = fn_80026B40(v); break;
    case 0x12C: d->b24 = (unsigned char)v; break;
    case 0x12D: d->b25 = (unsigned char)v; break;
    case 0x190: d->i38 = v; break;
    case 0x191: d->i44 = fn_80026B40(v); break;
    case 0x192: d->i5c = v; break;
    case 0x193: d->i60 = v; break;
    case 0x194: d->i64 = v; break;
    case 0x195: d->i68 = v; break;
    }
}

long RDP::IFVGeti(long id) {
    switch (id) {
    case 0x1:   return d->b01;
    case 0x2:   return d->b02;
    case 0x3:   return d->b03;
    case 0x64:  return fn_80026B40(d->i04);
    case 0x65:  return fn_80026B40(d->i08);
    case 0x66:  return fn_80026B40(d->i0c);
    case 0x12C: return d->b24;
    case 0x12D: return d->b25;
    case 0x190: return d->i38;
    case 0x191: return fn_80026B40(d->i44);
    case 0x192: return d->i5c;
    case 0x193: return d->i60;
    case 0x194: return d->i64;
    case 0x195: return d->i68;
    }
    return 0;
}

// NONMATCHING: 99.6% switch layout (case bodies order differs from the target block order)
void RDP::IFVSetf(long id, float v) {
    switch (id) {
    case 0x140: d->f14 = v; break;
    case 0x141: d->f1c = v; break;
    case 0x142: d->f20 = v; break;
    case 0x143: d->f28 = v; break;
    case 0x144: d->f2c = v; break;
    case 0x145: d->f30 = v; break;
    case 0x146: d->f34 = v; break;
    case 0x147: d->f18 = v; break;
    case 0x1A4: d->f3c = v; break;
    case 0x1A5: d->f40 = v; break;
    case 0x1A6: d->f48 = v; break;
    case 0x1A7: d->f4c = v; break;
    case 0x1A8: d->f50 = v; break;
    case 0x1A9: d->f54 = v; break;
    case 0x1AA: d->f58 = v; break;
    case 0x1AB: d->f6c = v; break;
    case 0x1AC: d->f70 = v; break;
    case 0x2D0: d->f7c = v; break;
    case 0x2D1: d->f80 = v; break;
    }
}

// NONMATCHING: 99.5% switch layout (case bodies order differs from the target block order)
float RDP::IFVGetf(long id) {
    switch (id) {
    case 0x140: return d->f14;
    case 0x141: return d->f1c;
    case 0x142: return d->f20;
    case 0x143: return d->f28;
    case 0x144: return d->f2c;
    case 0x145: return d->f30;
    case 0x146: return d->f34;
    case 0x147: return d->f18;
    case 0x1A4: return d->f3c;
    case 0x1A5: return d->f40;
    case 0x1A6: return d->f48;
    case 0x1A7: return d->f4c;
    case 0x1A8: return d->f50;
    case 0x1A9: return d->f54;
    case 0x1AA: return d->f58;
    case 0x1AB: return d->f6c;
    case 0x1AC: return d->f70;
    case 0x2D0: return d->f7c;
    case 0x2D1: return d->f80;
    }
    return 0.0f;
}
