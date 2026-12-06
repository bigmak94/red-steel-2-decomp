// SLib aux / vocal morpher / insert-instance / set-instance functions of packet D0341: engine 0x801D64B0-0x801D9728.
// Written here: 801D64B0-801D6960, 801D6E28 (CalcAxis), 801D6F40 (ProcessCos), 801D707C, 801D8D84, 801D9534.
// Not written yet (no verified logic): 801D6984, 801D70CC, 801D7810, 801D7B1C, 801D8178, 801D8A30, 801D8DF0, 801D920C.
// Vtables: lbl_8044FC04 = SLib_aux_vocalmorpher, lbl_8044FBF0 = SLib_insert_instance_3dCone.
#include "LyN/lyn.h"

class SLib_aux;
class SLib_instance;
struct MTH_tt_Curve;
struct LOA_tt_Ref;

extern char lbl_804A807C[0x480];                 // engine heap
extern char lbl_8044FC04[0x10];                 // vtable SLib_aux_vocalmorpher
extern char lbl_8044FBF0[0x10];                 // vtable (SLib_insert_instance_3dCone)
extern void* lbl_8054DD80;                       // curve load callback user data (sda21)
extern float lbl_8054F060;                       // 0.0f
extern float lbl_8054F078;                       // 1.0f
extern float lbl_8054FC98;                       // 0.867f
extern float lbl_8054FC9C;                       // 0.506f
extern float lbl_8054F0DC;                 // 0.5f
extern float lbl_8054F1D8;                 // 3.0f

extern "C" void fn_801B7D80(void*, long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_800400DC(void*, void*, void*);
extern "C" unsigned long* fn_802CC540(long);
extern "C" long fn_801D3548(void*, long);
extern "C" void fn_801BDF08();
extern "C" float fn_8002CE54(void*, long, long);
extern "C" void fn_8002CE84(void*, void*, long, long);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" long fn_8002CC1C(void*, long, long);
extern "C" void fn_800312A4(void*, void*, void (*)(), void*, unsigned long);
void Priv_ReadDOEf32(float*, void**, unsigned char, const char*);
void LOA_AddRefToAddress(void*, long);
void MTH_CurveDestroyFile(MTH_tt_Curve*);
void MTH_p_Callback_CurveLoad(LOA_tt_Ref*);

// SLib_aux_vocalmorpher layout (raw offsets)
struct SLib_vm_ {
    void* vptr;             // +0x00
    unsigned short u4;      // +0x04
    unsigned short u6;      // +0x06
    long i8;                // +0x08
    char pad0c[4];
    float f10;              // +0x10
    char pad14[4];
    float f18;              // +0x18
    void* p1c;              // +0x1C curve
    void* p20;              // +0x20 curve
    float f24;              // +0x24
    float f28;              // +0x28
    float f2c;              // +0x2C
};

// ---- 801D64B0 .. 801D64C4: empty accessors (SLib_mic / SLib_aux_ringmodulator) ----
extern "C" long fn_801D64B0() { return 0; }
extern "C" void fn_801D64B8(void*, long) {}
extern "C" unsigned long fn_801D64BC(void*) { return 0; }
extern "C" void fn_801D64C4(void*, void*) {}

// ---- 801D64C8: release helper (non-null: detach, then heap-free when flag > 0) ----
extern "C" void* fn_801D64C8(void* self, short flag) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 801D6524: SLib_aux_vocalmorpher default setup (vptr, fields), returns this ----
// NONMATCHING: 76% float constant/vtable schedule differs
extern "C" void* fn_801D6524(void* self) {
    SLib_vm_* o = (SLib_vm_*)self;
    fn_801BDF08();
    float c0 = lbl_8054F060;
    float c1 = lbl_8054F078;
    float c2 = lbl_8054FC9C;
    float c3 = lbl_8054FC98;
    o->vptr = lbl_8044FC04;
    o->u6 = 0x1A;
    o->u4 = 2;
    o->f10 = c3;
    o->f18 = c2;
    o->p1c = 0;
    o->p20 = 0;
    o->f24 = c1;
    o->f28 = c0;
    o->f2c = c0;
    return self;
}

// ---- 801D6634: size of the object (0x30 + curve sizes when flag set) ----
extern "C" long fn_801D6634(void* self, long flag) {
    SLib_vm_* o = (SLib_vm_*)self;
    long r = 0x30;
    if (flag) {
        if (o->p1c) r = fn_801D3548(o->p1c, 1) + 0x30;
        if (o->p20) r += fn_801D3548(o->p20, 1);
    }
    return r;
}

// ---- 801D65A0: ~SLib_aux_vocalmorpher(flag): release both curves, heap-free when flag > 0 ----
extern "C" void* fn_801D65A0(void* self, short flag) {
    if (self) {
        SLib_vm_* o = (SLib_vm_*)self;
        o->vptr = lbl_8044FC04;
        if (o->p1c) MTH_CurveDestroyFile((MTH_tt_Curve*)o->p1c);
        o->p1c = 0;
        if (o->p20) MTH_CurveDestroyFile((MTH_tt_Curve*)o->p20);
        o->p20 = 0;
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 801D669C: load the morpher from a data handle (mode < 2: bit flags, else a single word) ----
// NONMATCHING: 95% register allocation around the 0x8 flag computation
extern "C" void fn_801D669C(void* self, void* h, unsigned long mode) {
    SLib_vm_* o = (SLib_vm_*)self;
    Priv_ReadDOEf32(0, (void**)h, 1, 0);
    Priv_ReadDOEf32(0, (void**)h, 1, 0);
    o->f10 = fn_8002CE54(h, 2, 0);
    o->f18 = fn_8002CE54(h, 2, 0);
    unsigned long n = fn_8002CCDC(h, 2, 0, 0);
    if (n) fn_800312A4((void*)n, &o->p1c, (void (*)())&MTH_p_Callback_CurveLoad, lbl_8054DD80, 0);
    n = fn_8002CCDC(h, 2, 0, 0);
    if (n) fn_800312A4((void*)n, &o->p20, (void (*)())&MTH_p_Callback_CurveLoad, lbl_8054DD80, 0);
    fn_8002CE84(&o->f24, h, 2, 0);
    if (mode < 2) {
        unsigned short a = (unsigned short)fn_8002CC1C(h, 2, 0);
        unsigned short b = (unsigned short)fn_8002CC1C(h, 2, 0);
        o->i8 = 0;
        if (a != 0xFFFF) o->i8 = 1 << a;
        if (b != 0xFFFF) o->i8 |= 0x100;
    } else {
        o->i8 = fn_8002CCDC(h, 2, 0, 0);
    }
}

// vtable dispatch helper: slot 2 sits at offset 0x10 (two header words first)
class SLib_vm_vt {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(void* self);
};

// ---- 801D6814: slot lookup, construct a 0x30 SLib_aux_vocalmorpher from the slot, then vfunc 4 (obj, self) ----
extern "C" void* fn_801D6814(void* self) {
    unsigned long* t = fn_802CC540(0);
    char* base = lbl_804A807C;
    long r0;
    if (t) r0 = t[*(unsigned long*)(base + 0x388)];
    else r0 = 0;
    void* v = *(void**)(base + r0 * 0x2c + 0x3c);
    void* obj = fn_800400DC(base, (void*)0x30, v);
    if (obj) obj = fn_801D6524(obj);
    ((SLib_vm_vt*)obj)->v2(self);
    return obj;
}

// ---- 801D68B0: SLib_aux_vocalmorpher::Copy(const SLib_aux*): copy fields, swap curve refs ----
// NONMATCHING: 99% float temporary register (f1 vs f0)
extern "C" void fn_801D68B0(void* self, void* src) {
    SLib_vm_* d = (SLib_vm_*)self;
    SLib_vm_* s = (SLib_vm_*)src;
    float t10 = s->f10;
    d->f10 = t10;
    void* old = d->p1c;
    float t18 = s->f18;
    d->f18 = t18;
    if (old) MTH_CurveDestroyFile((MTH_tt_Curve*)old);
    void* nw = s->p1c;
    d->p1c = nw;
    if (nw) LOA_AddRefToAddress(nw, 1);
    if (d->p20) MTH_CurveDestroyFile((MTH_tt_Curve*)d->p20);
    void* nw2 = s->p20;
    d->p20 = nw2;
    if (nw2) LOA_AddRefToAddress(nw2, 1);
    MTH_M_VecCopy((MTH_tt_Vector3*)&d->f24, (MTH_tt_Vector3*)&s->f24);
    d->i8 = s->i8;
}

// ---- 801D6960: b_IsEqual (const): writes a temporary object (vptr lbl_8044FBF0, flags 0xB) ----
class SLib_aux_vocalmorpher {
public:
    void b_IsEqual(const SLib_aux* aux) const;
};
// NONMATCHING: 42% compiler folds the flag constants (target keeps li/ori steps)
void SLib_aux_vocalmorpher::b_IsEqual(const SLib_aux* aux) const {
    unsigned long* p = (unsigned long*)this;
    unsigned long fl = 1;
    fl |= 2;
    unsigned long vt = (unsigned long)lbl_8044FBF0;
    p[2] = (unsigned long)aux;
    fl |= 8;
    p[0] = vt;
    p[1] = fl;
}

// ---- 801D6E28: SLib_insert_instance_3dCone::CalcAxis(SLib_instance*): axis = normalize(u^T * R(inst->m)) ----
// R(inst->m) = MTH_TrMatrixSetRotation into a 0x90 local; u = this->p8 + 0x24 (3 floats).
// NONMATCHING: 9% paired-single math written as plain float C (logic verified against asm)
struct MTH_tt_TrMatrix;
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix*, const MTH_tt_Matrix44*);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_80015FD4(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src, float k);   // vector scale
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern float lbl_8054F430;   // 1e-5f
extern float lbl_8054F574;   // 100000.0f
class SLib_set_instance;
class SLib_tt_Micro { public: char pad0[4]; long f4; };
class SLib {
public:
    MTH_tt_Vector3* pt_GetMicroOrientation(long);
    void* pt_GetMicroOwner(long);
};
class SLib_insert_instance_3dCone {
public:
    void CalcAxis(SLib_instance* inst);
    float ProcessCos(SLib_set_instance* ss, SLib_tt_Micro* micro, float* out);
    char pad0[8];
    void* p8;
    MTH_tt_Vector3 axis;   // +0x0C
};
void SLib_insert_instance_3dCone::CalcAxis(SLib_instance* inst) {
    float tr[36];
    memset(tr, 0, 0x90);
    tr[0] = 1.0f; tr[5] = 1.0f; tr[10] = 1.0f; tr[15] = 1.0f;
    tr[16] = 1.0f; tr[21] = 1.0f; tr[26] = 1.0f; tr[31] = 1.0f;
    MTH_TrMatrixSetRotation((MTH_tt_TrMatrix*)tr, (const MTH_tt_Matrix44*)((char*)inst + 0xe4));
    const float* u = (const float*)((char*)p8 + 0x24);
    MTH_tt_Vector3* out = &axis;
    out->x = u[0] * tr[0] + u[1] * tr[4] + u[2] * tr[8];
    out->y = u[0] * tr[1] + u[1] * tr[5] + u[2] * tr[9];
    out->z = u[0] * tr[2] + u[1] * tr[6] + u[2] * tr[10];
    float len2 = out->x * out->x + out->y * out->y + out->z * out->z;
    if (lbl_8054F060 == len2) {
        out->z = lbl_8054F060;
        out->y = lbl_8054F060;
        out->x = lbl_8054F060;
    } else {
        float r = (float)__frsqrte((double)len2);
        float h = r * lbl_8054F0DC;
        float k = (lbl_8054F1D8 - r * r * len2) * h;
        fn_80015FD4(out, out, k);
    }
}

// ---- 801D6F40: SLib_insert_instance_3dCone::ProcessCos(set, micro, out): dot(normalized offset, axis) ----
// *out = 1/|v| (or 100000 when degenerate), returns the dot product (or 1.0 on the degenerate path).
// NONMATCHING: 66% paired-single dot product and CalcOffset call order written as plain float C (logic verified)
class SLib_set_instance {
public:
    void CalcOffset(MTH_tt_Vector3* out, long a, unsigned long b);
    void UpdateChainSection();
    char pad0[0xd8];
    MTH_tt_Vector3 vd8;   // +0xD8
};
float SLib_insert_instance_3dCone::ProcessCos(SLib_set_instance* ss, SLib_tt_Micro* micro, float* out) {
    MTH_tt_Vector3 tmp1, tmp2, tmp3;
    SLib* sl = (SLib*)*(void**)((char*)ss + 0x4);
    MTH_tt_Vector3* orient = sl->pt_GetMicroOrientation(micro->f4);
    void* owner = ((SLib*)*(void**)((char*)ss + 0x4))->pt_GetMicroOwner(micro->f4);
    *out = lbl_8054F060;
    if (&ss->vd8 && orient && owner) {
        ss->CalcOffset(&tmp1, micro->f4, 0xFFFFFFFF);
        tmp2.x = tmp1.x + ss->vd8.x;
        tmp2.y = tmp1.y + ss->vd8.y;
        tmp2.z = tmp1.z + ss->vd8.z;
        tmp3.x = orient->x - tmp2.x;
        tmp3.y = orient->y - tmp2.y;
        tmp3.z = orient->z - tmp2.z;
        float mag = PSVECMag(&tmp3);
        if (mag >= lbl_8054F430) {
            *out = lbl_8054F078 / mag;
            fn_80015FD4(&tmp3, &tmp3, *out);
            return tmp3.x * axis.x + tmp3.y * axis.y + tmp3.z * axis.z;
        }
    }
    *out = lbl_8054F574;
    return lbl_8054F078;
}

// ---- 801D707C: ~SLib_insert_instance_3dCone(flag): heap-free when flag > 0 ----
extern "C" void* __dt__27SLib_insert_instance_3dConeFv(void* self, short flag) {
    if (self && flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// ---- 801D8D84: slot lookup, then construct-into-slot with size = self; returns the new block ----
extern "C" void* fn_801D8D84(void* self) {
    unsigned long* t = fn_802CC540(0);
    char* base = lbl_804A807C;
    long r0;
    if (t) r0 = t[*(unsigned long*)(base + 0x388)];
    else r0 = 0;
    void* v = *(void**)(base + r0 * 0x2c + 0x3c);
    return fn_800400DC(base, self, v);
}

// ---- 801D9534: set-instance chain update (type-3 owner, rebuilds a 2n-entry table, vfuncs 0x18 / 0x7C) ----
// NONMATCHING: 97% early-return branch layout and register allocation
extern "C" long fn_801C67A8(void*, long*, long*);
extern "C" void fn_801D8A30(void*);
extern "C" void fn_801CDBCC(void*, void*, long, unsigned long*, void*);
extern "C" void* __construct_new_array(void*, void (*)(), void (*)(), unsigned long, long);
class SLib_vt_slots {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4();                                    // +0x18
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28();
    virtual void s29(long, unsigned long, void*);         // +0x7C
};
struct SLib_si_set_ {
    char p0[4];
    unsigned short type;     // +0x04
    char p6[0xe];
    unsigned long count;     // +0x14
    void** arr;              // +0x18
    char p1c[4];
    long u20;                // +0x20
    long u24;                // +0x24
    unsigned long u28;       // +0x28
    char p2c[0x114];
    void* p140;              // +0x140
};
struct SLib_si_ {
    char p0[0xc];
    SLib_si_set_* pC;        // +0x0C
    char p10[0x1f4 - 0x10];
    unsigned long f1f4;      // +0x1F4
    char p1f8[0x20c - 0x1f8];
    unsigned long f20c;      // +0x20C
    char p210[0x230 - 0x210];
    SLib_vt_slots* p230;     // +0x230
    char p234[0x30c - 0x234];
    unsigned long f30c;      // +0x30C
};
extern "C" void fn_801D9534(void* selfv) {
    SLib_si_* self = (SLib_si_*)selfv;
    if (!self->p230) return;
    SLib_si_set_* s = self->pC;
    if (s->type != 3) s = 0;
    if (self->f30c != 0) {
        if (self->f1f4 == 0) return;
        long flag = 0;
        void* t = s->p140;
        if (t) {
            long spC = (long)t;
            long sp8 = -1;
            if (fn_801C67A8(self, &spC, &sp8) != 0) flag = 1;
        } else {
            flag = 1;
        }
        if (flag) fn_801D8A30(self);
        return;
    }
    ((SLib_set_instance*)self)->UpdateChainSection();
    if (s->u28 != 0xFFFFFFFF) return;
    if (((SLib_si_*)self->p230)->f20c == self->f20c) return;
    void* r28 = 0;
    for (unsigned long i = 0; i < s->count; i++) {
        void* e = s->arr[i];
        if (e) { r28 = *(void**)((char*)e + 8); break; }
    }
    if (!r28) {
        if (self->p230) self->p230->s4();
        return;
    }
    long n = s->u24 - s->u20 + 1;
    void* block = fn_801D8D84((void*)(unsigned long)(n * 2 * 8 + 0x10));
    void* arr = __construct_new_array(block, 0, 0, 8, n * 2);
    unsigned long tmp = 0;
    for (unsigned long i = s->u20; i <= (unsigned long)s->u24; i++) {
        fn_801CDBCC(self, arr, (long)i, &tmp, r28);
    }
    self->p230->s29(self->f20c, tmp, arr);
    self->f20c = 1 - self->f20c;
    if (arr) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
}
