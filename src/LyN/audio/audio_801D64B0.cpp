// SLib 3D-cone insert (SLib_insert_3dCone / SLib_insert_instance_3dCone) and SLib_set_instance sorted-sequence
// functions of packet D0341: engine 0x801D64B0-0x801D9728. All 25 functions are written.
// Several symbols were transferred by position from R4 and do not match the code: 801D6960 is named
// b_IsEqual__21SLib_aux_vocalmorpher but is the SLib_insert_instance_3dCone ctor (vptr, flags 1|2|8, insert);
// 801D6524..801D68B0 are SLib_insert_3dCone ctor / dtor / GetRAMSize / Load / Duplicate / Copy (R4 order).
// Vtables: lbl_8044FC04 = SLib_insert_3dCone, lbl_8044FBF0 = SLib_insert_instance_3dCone.
// The 801D70CC..801D9534 sequence functions share the layouts SLib_set_instance / SLib_smp_ / SLib_instance below.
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
extern "C" void fn_801BDF08(void*);
extern "C" float fn_8002CE54(void*, long, long);
extern "C" void fn_8002CE84(void*, void*, long, long);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" long fn_8002CC1C(void*, long, long);
extern "C" void fn_800312A4(void*, void*, void (*)(), void*, unsigned long);
void Priv_ReadDOEf32(float*, void**, unsigned char, const char*);
void LOA_AddRefToAddress(void*, long);
void MTH_CurveDestroyFile(MTH_tt_Curve*);
void MTH_p_Callback_CurveLoad(LOA_tt_Ref*);

// SLib_insert_3dCone layout (raw offsets): +0x10 inner cos, +0x18 outer cos, +0x1C volume curve,
// +0x20 filter curve, +0x24 local cone axis (3 floats), +0x08 channel mask (0x100 = LFE)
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

// ---- 801D6524: SLib_aux_vocalmorpher default setup (base init, vptr, fields), returns this ----
extern "C" void* fn_801D6524(void* self) {
    SLib_vm_* o = (SLib_vm_*)self;
    fn_801BDF08(self);
    o->vptr = lbl_8044FC04;
    o->u6 = 0x1A;
    o->u4 = 2;
    o->f10 = 0.867f;
    o->f18 = 0.506f;
    o->p1c = 0;
    o->p20 = 0;
    o->f24 = 1.0f;
    o->f28 = 0.0f;
    o->f2c = 0.0f;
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
        long a = fn_8002CC1C(h, 2, 0);
        long b = fn_8002CC1C(h, 2, 0);
        o->i8 = 0;
        if ((unsigned short)a != 0xFFFF) o->i8 = 1 << (unsigned short)a;
        if ((unsigned short)b != 0xFFFF) o->i8 |= 0x100;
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
// Vector copy written with a register variable: the lyn.h macro hard-codes f0, which pushes the float copies to f1.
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
    {
        register float* rd = &d->f24;
        register float* rs = &s->f24;
        register float t;
        asm {
            psq_l t, 0(rs), 0, 0
            psq_st t, 0(rd), 0, 0
            psq_l t, 8(rs), 1, 0
            psq_st t, 8(rd), 1, 0
        }
    }
    d->i8 = s->i8;
}

// ---- 801D6960: b_IsEqual (const): writes a temporary object (vptr lbl_8044FBF0, flags 0xB) ----
class SLib_aux_vocalmorpher {
public:
    void b_IsEqual(const SLib_aux* aux) const;
};
// (symbol name transferred by position from R4; the code is an inline-ctor style init: vptr, flags 1|2|8, aux at +8)
void SLib_aux_vocalmorpher::b_IsEqual(const SLib_aux* aux) const {
    unsigned long* p = (unsigned long*)this;
    p[1] = 1;
    p[1] |= 2;
    p[2] = (unsigned long)aux;
    p[0] = (unsigned long)lbl_8044FBF0;
    p[1] |= 8;
}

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
    SLib_tt_Micro* GetNextActiveMicro(long& cursor);
    unsigned long GetOutputFromRouting(unsigned long routing);
};
// SLib_instance: +0x78 volume accumulator (mB), +0x7C low-pass cap (Hz), +0x19C routing word,
// +0x1E0 channel count, +0x224 channel records (stride 0xB8: +0x04 flags, +0x0C volume).
struct SLib_chan_ { char p0[4]; unsigned long flags; char p8[4]; long vol; char p10[0xa8]; };
class SLib_instance {
public:
    virtual void s0(); virtual void s1(); virtual void s2();
    virtual void Start(long);                             // +0x14
    virtual void Stop();                                  // +0x18
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28();
    virtual void QueueSubmit(unsigned long queue, unsigned long n, void* entries);   // +0x7C
    virtual void Flush();                                 // +0x80
    virtual void Resume();                                // +0x84
    virtual void s32();
    virtual void Release();                               // +0x8C
    struct tt_QueueItem { unsigned long w0; unsigned long w4; };
    unsigned long u_GetLfeRank() const;
    void QueueReset(unsigned long queue);
    void QueueReplace(unsigned long n, tt_QueueItem* items, unsigned long flag);
    char p4[4];
    unsigned long flags8;     // +0x08
    char p0c[0x6c];
    long acc78;               // +0x78
    unsigned long cap7c;      // +0x7C
    char p80[0x11c];
    unsigned long routing;    // +0x19C
    char p1a0[0x40];
    unsigned short nchan;     // +0x1E0
    char p1e2[0x1a];
    tt_QueueItem* queue[2];   // +0x1FC
    unsigned long qcap[2];    // +0x204
    unsigned long f20c;       // +0x20C queue being played
    char p210[4];
    unsigned long f214;       // +0x214
    unsigned long f218;       // +0x218
    unsigned long f21c;       // +0x21C
    char p220[4];
    SLib_chan_* chan;         // +0x224
};
// SLib_smp (sequence data, type 3): +0x04 u16 type, +0x14 entry count, +0x18 entry array (entry +0x08 wave),
// +0x1C chance table (stride 0x18, +0x04 float), +0x20 loop start, +0x24 loop end (0 = last), +0x28 loop
// count (0 none, -1 forever), +0x2C flags (0x2 / 0x4 chance modes), +0x3C index table (count words).
struct SLib_chance_ { char p0[4]; float f4; char p8[0x10]; };
struct SLib_smp_ {
    char p0[4];
    unsigned short type;      // +0x04
    char p6[0xe];
    unsigned long count;      // +0x14
    void** arr;               // +0x18
    SLib_chance_* chance;     // +0x1C
    unsigned long loop0;      // +0x20
    unsigned long loop1;      // +0x24
    unsigned long loops;      // +0x28
    unsigned long flags;      // +0x2C
    char p30[0xc];
    unsigned long* index;     // +0x3C
    char p40[0x100];
    void* p140;               // +0x140
};
class SLib_set_instance {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26();
    virtual void StopRq(long a, long b);                  // +0x74
    void CalcOffset(MTH_tt_Vector3* out, long a, unsigned long b);
    void UpdateChainSection();
    void SetInstChance(unsigned long idx, float f) const;
    SLib_instance* po_PlayFileRq(unsigned long idx);
    void ClearTimeLine();
    SLib* sl;                 // +0x04
    char p8[4];
    SLib_smp_* smp;           // +0x0C
    char p10[0xc8];
    MTH_tt_Vector3 vd8;       // +0xD8
    char pe4[0x110];
    unsigned long f1f4;       // +0x1F4
    char p1f8[0x14];
    unsigned long f20c;       // +0x20C current queue
    char p210[0x20];
    SLib_instance* h230;      // +0x230 sound handle
    char p234[0x84];
    unsigned long cur2b8;     // +0x2B8 current index (-1 none)
    char p2bc[4];
    unsigned long* buf2c0;    // +0x2C0
    unsigned long* buf2c4;    // +0x2C4
    char p2c8[2];
    unsigned short qmax2ca;   // +0x2CA
    char p2cc[8];
    unsigned short st2d4;     // +0x2D4
    unsigned short st2d6;     // +0x2D6
    unsigned long w2d8;       // +0x2D8
    unsigned long w2dc;       // +0x2DC
    char p2e0[0x2c];
    unsigned long f30c;       // +0x30C
};
struct CRange_ { float lo; float hi; };                 // curve: first two floats = x range
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);
template <class T> void SLib_Clamp(T& v, T lo, T hi);
void SLib_ApplyMicroBalance(SLib_tt_Micro* m, float& w);
class SLib_insert_instance_3dCone {
public:
    void CalcAxis(SLib_instance* inst);
    float ProcessCos(SLib_set_instance* ss, SLib_tt_Micro* micro, float* out);
    char pad0[8];
    SLib_vm_* p8;          // +0x08 SLib_insert_3dCone
    MTH_tt_Vector3 axis;   // +0x0C
};

// ---- 801D6984: 3dCone instance notification (R4 Notify + ProcessParameters, inlined) ----
// n == 0: flag the instance for filtering when the cone has a filter curve.
// n == 1: weighted mean of cos(angle to cone axis) over the active micros, then volume (mB) from the
// inner/outer cone and the volume curve (+0x1C), low-pass cap from the filter curve (+0x20), and the
// volume applied to every non-LFE channel outside the cone's channel mask.
#define SLib_M_CapFilter(inst, f)                                                   \
    if ((inst)->cap7c != 0) {                                                       \
        (inst)->cap7c = ((inst)->cap7c <= (unsigned long)(long)(0.5f + (f)))        \
            ? (inst)->cap7c : (unsigned long)(long)(0.5f + (f));                    \
    } else {                                                                        \
        (inst)->cap7c = (long)(0.5f + (f));                                         \
    }                                                                               \
    SLib_Clamp<unsigned long>((inst)->cap7c, 50, 20000);
// NONMATCHING: 99.4% register allocation of the arguments / micro cursor (r26/r27 swapped), fcmpu operand order
extern "C" void fn_801D6984(SLib_insert_instance_3dCone* self, long n, SLib_instance* inst, SLib* sl) {
    switch (n) {
    case 0:
        if (self->p8->p20) inst->flags8 |= 0x100;
        break;
    case 1: {
        float acc;
        float total = 0.0f;
        acc = total;
        long cursor = 0;
        unsigned long mask = sl->GetOutputFromRouting(inst->routing);
        SLib_tt_Micro* m = sl->GetNextActiveMicro(cursor);
        self->CalcAxis(inst);
        while (m) {
            if (mask & (1 << m->f4)) {
                float w;
                float c = self->ProcessCos((SLib_set_instance*)inst, m, &w);
                SLib_ApplyMicroBalance(m, w);
                acc += c * w;
                total += w;
            }
            m = sl->GetNextActiveMicro(cursor);
        }
        if (total == 0.0f) break;
        float a;
        float cs = acc / total;
        SLib_vm_* ins = self->p8;
        long vol;
        if (cs >= ins->f10) {
            vol = 0;
            if (ins->p1c) vol = (long)(100.0f * MTH_f32_CurveInterpolate((MTH_tt_Curve*)ins->p1c, ((CRange_*)ins->p1c)->lo) + 0.5f);
            CRange_* c = (CRange_*)self->p8->p20;
            if (c) {
                float f = MTH_f32_CurveInterpolate((MTH_tt_Curve*)c, c->lo);
                SLib_M_CapFilter(inst, f)
            }
        } else if (cs >= ins->f18) {
            float t = (cs - ins->f10) / (ins->f18 - ins->f10);
            if (ins->p1c) {
                a = t;
                SLib_Clamp<float>(a, ((CRange_*)ins->p1c)->lo, ((CRange_*)ins->p1c)->hi);
                vol = (long)(100.0f * MTH_f32_CurveInterpolate((MTH_tt_Curve*)self->p8->p1c, a) + 0.5f);
            } else {
                vol = (long)(-10000.0f * t + 0.5f);
            }
            ins = self->p8;
            if (ins->p20) {
                a = t;
                SLib_Clamp<float>(a, ((CRange_*)ins->p20)->lo, ((CRange_*)ins->p20)->hi);
                float f = MTH_f32_CurveInterpolate((MTH_tt_Curve*)self->p8->p20, a);
                SLib_M_CapFilter(inst, f)
            }
        } else {
            if (ins->p1c) vol = (long)(100.0f * MTH_f32_CurveInterpolate((MTH_tt_Curve*)ins->p1c, ((CRange_*)ins->p1c)->hi) + 0.5f);
            else vol = -10000;
            CRange_* c = (CRange_*)self->p8->p20;
            if (c) {
                float f = MTH_f32_CurveInterpolate((MTH_tt_Curve*)c, c->hi);
                SLib_M_CapFilter(inst, f)
            }
        }
        unsigned short nch = inst->nchan;
        inst->acc78 += vol;
        if (nch > 1) {
            unsigned long fl = self->p8->i8;
            if (fl & 0x1ff) {
                unsigned long lfe;
                if (fl & 0x100) lfe = inst->u_GetLfeRank();
                else lfe = (unsigned long)-1;
                for (unsigned long i = 0; i < nch; i++) {
                    if (i != lfe && !(self->p8->i8 & (1 << i))) {
                        inst->chan[i].vol -= vol;
                        inst->chan[i].flags |= 4;
                    }
                }
            }
        }
        break;
    }
    }
}

// ---- 801D6E28: SLib_insert_instance_3dCone::CalcAxis(SLib_instance*): axis = normalize(u^T * R(inst->m)) ----
// R(inst->m) = MTH_TrMatrixSetRotation into a 0x90 local; u = this->p8 + 0x24 (3 floats).
// Paired-single asm with register variables: the compiler allocates them by lifetime (v reuses one register).
void SLib_insert_instance_3dCone::CalcAxis(SLib_instance* inst) {
    float tr[36];
    memset(tr, 0, 0x90);
    tr[31] = 1.0f; tr[26] = 1.0f; tr[21] = 1.0f; tr[16] = 1.0f;
    tr[15] = 1.0f; tr[10] = 1.0f; tr[5] = 1.0f; tr[0] = 1.0f;
    MTH_TrMatrixSetRotation((MTH_tt_TrMatrix*)tr, (const MTH_tt_Matrix44*)((char*)inst + 0xe4));
    // axis = u * R (u = the cone's local axis, row vector; R = 3x3 rotation of the instance matrix)
    register float* m = tr;
    register float* u = (float*)((char*)p8 + 0x24);
    register MTH_tt_Vector3* out = &axis;
    register float v, uz, row, acc, tmp, sq;
    asm {
        psq_l row, 0(m), 0, 0
        psq_l v, 0(u), 0, 0
        psq_l uz, 8(u), 1, 0
        ps_muls0 acc, row, v
        psq_l row, 16(m), 0, 0
        ps_madds1 acc, row, v, acc
        psq_l row, 32(m), 0, 0
        ps_madds0 acc, row, uz, acc
        psq_st acc, 0(out), 0, 0
        ps_mul sq, acc, acc
        psq_l acc, 8(m), 1, 0
        psq_l row, 24(m), 1, 0
        ps_merge00 tmp, acc, row
        psq_l row, 40(m), 1, 0
        ps_mul acc, v, tmp
        ps_mul tmp, uz, row
        ps_sum0 v, acc, row, acc
        ps_add v, tmp, v
        psq_st v, 8(out), 1, 0
        lfs v, 8(out)
        ps_madd v, v, v, sq
        ps_sum0 v, v, sq, sq
    }
    if (0.0f != v) {
        register float three = 3.0f;
        register float half = 0.5f;
        register float k;
        register float r;
        asm {
            frsqrte r, v
            fmuls k, r, r
            fmuls half, r, half
            fnmsubs k, k, v, three
            fmuls v, k, half
        }
        fn_80015FD4(out, out, v);
    } else {
        out->z = 0.0f;
        out->y = 0.0f;
        out->x = 0.0f;
    }
}

// ---- 801D6F40: SLib_insert_instance_3dCone::ProcessCos(set, micro, out): dot(normalized offset, axis) ----
// *out = 1/|v| (or 100000 when degenerate), returns the dot product (or 1.0 on the degenerate path).
// Paired-single asm (VECAdd/VECSub fused, then the dot product) with register variables.
float SLib_insert_instance_3dCone::ProcessCos(SLib_set_instance* ss, SLib_tt_Micro* micro, float* out) {
    MTH_tt_Vector3 d, pos, off;
    MTH_tt_Vector3* orient = ss->sl->pt_GetMicroOrientation(micro->f4);
    void* owner = ss->sl->pt_GetMicroOwner(micro->f4);
    MTH_tt_Vector3* p = &ss->vd8;
    *out = 0.0f;
    if (p && orient && owner) {
        ss->CalcOffset(&off, micro->f4, 0xFFFFFFFF);
        // pos = off + instance position; d = micro position - pos
        register MTH_tt_Vector3* pp = &pos;
        register MTH_tt_Vector3* po = &off;
        register MTH_tt_Vector3* pd = &d;
        register MTH_tt_Vector3* mo = orient;
        register SLib_set_instance* si = ss;
        register float b, a, e, c;
        asm {
            psq_l a, 0(po), 0, 0
            psq_l b, 0xd8(si), 0, 0
            psq_l c, 0(mo), 0, 0
            ps_add e, a, b
            psq_l b, 0xe0(si), 1, 0
            psq_l a, 8(po), 1, 0
            psq_st e, 0(pp), 0, 0
            ps_sub e, c, e
            ps_add b, a, b
            psq_st e, 0(pd), 0, 0
            psq_l a, 8(mo), 1, 0
            psq_st b, 8(pp), 1, 0
            ps_sub b, a, b
            psq_st b, 8(pd), 1, 0
        }
        float mag = PSVECMag(pd);
        if (mag < 1e-5f) {
            *out = 100000.0f;
            return 1.0f;
        }
        *out = 1.0f / mag;
        fn_80015FD4(pd, pd, *out);
        register SLib_insert_instance_3dCone* self = this;
        register float x, y, z;
        asm {
            psq_l x, 4(pd), 0, 0
            psq_l y, 0x10(self), 0, 0
            psq_l z, 0(pd), 0, 0
            ps_mul x, x, y
            psq_l y, 0xc(self), 0, 0
            ps_madd y, z, y, x
            ps_sum0 x, y, x, x
        }
        return x;
    }
    *out = 100000.0f;
    return 1.0f;
}

// ---- 801D707C: ~SLib_insert_instance_3dCone(flag): heap-free when flag > 0 ----
extern "C" void* __dt__27SLib_insert_instance_3dConeFv(void* self, short flag) {
    if (self && flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// ---- 801D70CC: SLib_set_instance sequence start (sorted mode): copy the index table, pick the first entry,
// po_PlayFileRq it, then fill the handle's queues: plain list (loops == 0), `loops` repetitions of the loop
// section [loop0, end) followed by the tail, or two endless queues (loops == -1); chance resets on the way.
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" unsigned long fn_801CD610(SLib_set_instance* self, unsigned long* buf, unsigned long lo, unsigned long hi);
extern "C" void fn_801CDBCC(void*, void*, long, unsigned long*, void*);
extern "C" void* __construct_new_array(void*, void (*)(), void (*)(), unsigned long, long);
// NONMATCHING: 99.0% register allocation (end/prev/k/wave), and the target materializes (loop0 != 0) as a bool (subic/subfe)
extern "C" void fn_801D70CC(SLib_set_instance* self) {
    SLib_smp_* s = self->smp;
    void* arr;
    void* wave;
    s = (s->type == 3) ? s : 0;
    if (!self->buf2c0) self->buf2c0 = (unsigned long*)fn_8001CBD8(lbl_804A807C, s->count * 4);
    memcpy(self->buf2c0, s->index, s->count * 4);
    if (!self->buf2c4) self->buf2c4 = (unsigned long*)fn_8001CBD8(lbl_804A807C, s->count * 4);
    memcpy(self->buf2c4, s->index, s->count * 4);
    if (s->loops != 0) {
        if (s->loop0 != 0) self->cur2b8 = fn_801CD610(self, self->buf2c0, 0, s->loop0);
        else self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop0, s->loop1 + 1);
    } else {
        self->cur2b8 = fn_801CD610(self, self->buf2c0, 0, s->count);
    }
    if (self->cur2b8 == 0xFFFFFFFF) return;
    if (!(self->h230 = self->po_PlayFileRq(self->cur2b8))) return;
    self->f20c = 0;
    self->st2d4 = 0;
    self->st2d6 = 0xFFFF;
    self->w2d8 = 0;
    self->w2dc = 0;
    wave = 0;
    for (unsigned long i = 0; i < s->count; i++) {
        void* e = s->arr[i];
        if (e) {
            wave = *(void**)((char*)e + 8);
            break;
        }
    }
    if (!wave) {
        if (self->h230) self->h230->Stop();
        return;
    }
    self->h230->QueueReset(0);
    self->h230->QueueReset(1);
    if (s->loops != 0xFFFFFFFF) {
        unsigned long n = (s->loops + 1) * (s->count * 2);
        self->qmax2ca = (n > 20) ? n : 20;
    } else {
        unsigned long n = s->count * 2;
        self->qmax2ca = (n > 20) ? n : 20;
    }
    long n2 = self->qmax2ca * 2;
    arr = __construct_new_array(fn_8001CBD8(lbl_804A807C, n2 * 8 + 0x10), 0, 0, 8, n2);
    unsigned long cnt = 0;
    fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
    if (s->loops == 0) {
        while (cnt < s->count) {
            if (s->flags & 6) self->SetInstChance(self->cur2b8, 0.0f);
            unsigned long prev = self->cur2b8;
            self->cur2b8 = fn_801CD610(self, self->buf2c0, 0, s->count);
            fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
            if (s->flags & 2) self->SetInstChance(prev, s->chance[prev].f4);
        }
        fn_801CDBCC(self, arr, 0, &cnt, 0);
        self->h230->QueueSubmit(self->f20c, cnt, arr);
    } else if (s->loops != 0xFFFFFFFF) {
        unsigned long prev = 0xFFFFFFFF;
        unsigned long end;
        if (s->loop1 != 0) end = s->loop1 + 1;
        else end = s->count;
        for (unsigned long k = 0; k < s->loops; k++) {
            if (s->flags & 6) {
                if (s->loop0 == 0 || s->loop0 != s->loop1) self->SetInstChance(self->cur2b8, 0.0f);
                if (prev != 0xFFFFFFFF) self->SetInstChance(prev, s->chance[prev].f4);
            }
            prev = self->cur2b8;
            self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop0, end);
            fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
            if (s->flags & 2) self->SetInstChance(prev, s->chance[prev].f4);
            if (s->flags & 6) {
                for (unsigned long i = 0; i < s->count; i++) {
                    if (i != prev) self->SetInstChance(i, s->chance[i].f4);
                }
            }
        }
        if (s->count > s->loop1 + 1) {
            self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop1 + 1, s->count);
            if (self->cur2b8 != 0xFFFFFFFF) fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
        }
        fn_801CDBCC(self, arr, 0, &cnt, 0);
        self->h230->QueueSubmit(self->f20c, cnt, arr);
    } else {
        unsigned long prev = 0xFFFFFFFF;
        unsigned long end;
        if (s->loop1 != 0) end = s->loop1 + 1;
        else end = s->count;
        unsigned long lim = end - s->loop0;
        if (s->loop0 != 0) lim++;
        for (self->f20c = 0; self->f20c < 2; self->f20c++) {
            while (cnt < self->qmax2ca) {
                while (cnt < lim) {
                    if (cnt >= self->qmax2ca) break;
                    if (s->flags & 6) {
                        if (s->loop0 == 0 || s->loop0 != s->loop1) self->SetInstChance(self->cur2b8, 0.0f);
                        if (prev != 0xFFFFFFFF) self->SetInstChance(prev, s->chance[prev].f4);
                    }
                    prev = self->cur2b8;
                    self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop0, end);
                    fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
                    if (s->flags & 2) self->SetInstChance(prev, s->chance[prev].f4);
                }
                if (s->flags & 6) {
                    for (unsigned long i = 0; i < s->count; i++) {
                        if (i != prev) self->SetInstChance(i, s->chance[i].f4);
                    }
                }
                lim += end - s->loop0;
            }
            self->h230->QueueSubmit(self->f20c, cnt, arr);
        }
        self->f20c = 0;
        if (prev != 0xFFFFFFFF) self->SetInstChance(prev, s->chance[prev].f4);
    }
    if (arr) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
}

// ---- 801D7810: SLib_set_instance sorted-sequence update: when the handle finished the current queue,
// refill the other one with the endless loop section [loop0, end) and submit it (queue index toggles 0/1) ----
// NONMATCHING: 99.9% the first h230 test loads into r4 instead of r0 (logic identical)
extern "C" void fn_801D7810(SLib_set_instance* self) {
    SLib_smp_* s;
    void* arr;
    unsigned long end;
    unsigned long prev;
    void* wave;
    unsigned long lim;
    unsigned long cnt;
    if (!self->h230) return;
    s = self->smp;
    s = (s->type == 3) ? s : 0;
    self->UpdateChainSection();
    SLib_instance* h = self->h230;
    if (h->f20c == self->f20c) return;
    wave = 0;
    for (unsigned long i = 0; i < s->count; i++) {
        void* e = s->arr[i];
        if (e) {
            wave = *(void**)((char*)e + 8);
            break;
        }
    }
    if (!wave) {
        if (h) h->Stop();
        return;
    }
    if (s->loops != 0xFFFFFFFF) return;
    long n2 = self->qmax2ca * 2;
    arr = __construct_new_array(fn_8001CBD8(lbl_804A807C, n2 * 8 + 0x10), 0, 0, 8, n2);
    prev = 0xFFFFFFFF;
    if (s->loop1 != 0) end = s->loop1 + 1;
    else end = s->count;
    lim = end - s->loop0;
    cnt = 0;
    while (cnt < self->qmax2ca) {
        while (cnt < lim) {
            if (cnt >= self->qmax2ca) break;
            if (s->flags & 6) {
                if (self->cur2b8 != 0xFFFFFFFF && (s->loop0 == 0 || s->loop0 != s->loop1))
                    self->SetInstChance(self->cur2b8, 0.0f);
                if (prev != 0xFFFFFFFF) self->SetInstChance(prev, s->chance[prev].f4);
            }
            prev = self->cur2b8;
            if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop0, end)) == 0xFFFFFFFF) break;
            fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
            if (s->flags & 2) self->SetInstChance(prev, s->chance[prev].f4);
        }
        if (s->flags & 6) {
            for (unsigned long i = 0; i < s->count; i++) {
                if (i != prev) self->SetInstChance(i, s->chance[i].f4);
            }
        }
        lim += end - s->loop0;
    }
    if (prev != 0xFFFFFFFF) self->SetInstChance(prev, s->chance[prev].f4);
    self->h230->QueueSubmit(self->f20c, cnt, arr);
    self->f20c = 1 - self->f20c;
    if (arr) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
}

// ---- 801D7B1C: SLib_set_instance sorted-sequence stop (deferred): queue the remaining loop passes
// (state 1/2, flag 0x20) and the tail [loop1 + 1, count) (flag 0x40; 0x50 in state 3), then either
// submit to the running handle (flag 0x8: restart) or reset both queues and release the handle ----
extern "C" void fn_801C6FE8(void*, long);
// NONMATCHING: 99.2% register allocation (arr/k/prev/len) and the cached handle register
extern "C" void fn_801D7B1C(SLib_set_instance* self) {
    SLib_smp_* s;
    void* arr;
    void* wave;
    unsigned long cnt;
    s = self->smp;
    s = (s->type == 3) ? s : 0;
    fn_801C6FE8(self, 3);
    SLib_instance* h = self->h230;
    if (!h) return;
    wave = 0;
    for (unsigned long i = 0; i < s->count; i++) {
        void* e = s->arr[i];
        if (e) {
            wave = *(void**)((char*)e + 8);
            break;
        }
    }
    if (!wave) {
        if (h) h->Stop();
        return;
    }
    self->UpdateChainSection();
    if (s->flags & 8) {
        self->h230->Stop();
        self->h230->QueueReset(0);
        self->h230->QueueReset(1);
        self->ClearTimeLine();
    }
    long n2 = (s->count * 2 + 1) * 2;
    arr = __construct_new_array(fn_8001CBD8(lbl_804A807C, n2 * 8 + 0x10), 0, 0, 8, n2);
    cnt = 0;
    memcpy(self->buf2c0, self->buf2c4, s->count * 4);
    switch (self->st2d4) {
    case 1:
        if (s->flags & 0x20) {
            unsigned long prev = 0xFFFFFFFF;
            unsigned long len = s->loop1 - s->loop0 + 1;
            for (unsigned long k = 0; k < s->loops; k++) {
                if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop0, s->loop1 + 1)) == 0xFFFFFFFF) break;
                fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
                if (s->flags & 6) self->SetInstChance(self->cur2b8, 0.0f);
                if (prev != 0xFFFFFFFF && (s->flags & 2)) self->SetInstChance(prev, s->chance[prev].f4);
                if ((k + 1) % len == 0) {
                    for (unsigned long j = 0; j < len; j++)
                        self->SetInstChance(j + s->loop0, s->chance[j + s->loop0].f4);
                    if (s->flags & 2) self->SetInstChance(self->cur2b8, 0.0f);
                }
                prev = self->cur2b8;
            }
        }
        if (s->flags & 0x40) {
            if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop1 + 1, s->count)) != 0xFFFFFFFF) {
                fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
                self->SetInstChance(self->cur2b8, 0.0f);
            }
        }
        break;
    case 2:
        if (s->flags & 0x20) {
            for (unsigned long i = 0; i < s->count; i++) self->SetInstChance(i, s->chance[i].f4);
            unsigned long prev = 0xFFFFFFFF;
            unsigned long len = s->loop1 - s->loop0 + 1;
            for (unsigned long k = 0; k < s->loops; k++) {
                if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop0, s->loop1 + 1)) == 0xFFFFFFFF) break;
                fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
                if (s->flags & 6) self->SetInstChance(self->cur2b8, 0.0f);
                if (prev != 0xFFFFFFFF && (s->flags & 2)) self->SetInstChance(prev, s->chance[prev].f4);
                if ((k + 1) % len == 0) {
                    for (unsigned long j = 0; j < len; j++)
                        self->SetInstChance(j + s->loop0, s->chance[j + s->loop0].f4);
                    if (s->flags & 2) self->SetInstChance(self->cur2b8, 0.0f);
                }
                prev = self->cur2b8;
            }
        }
        if (s->flags & 0x40) {
            if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop1 + 1, s->count)) != 0xFFFFFFFF) {
                fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
                self->SetInstChance(self->cur2b8, 0.0f);
            }
        }
        break;
    case 3:
        if (s->flags & 0x50) {
            if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop1 + 1, s->count)) != 0xFFFFFFFF) {
                fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
                self->SetInstChance(self->cur2b8, 0.0f);
            }
        }
        break;
    }
    fn_801CDBCC(self, arr, 0, &cnt, 0);
    if (s->flags & 8) {
        self->h230->QueueSubmit(0, cnt, arr);
        self->h230->Start(0);
    } else {
        self->h230->QueueReset(0);
        self->h230->QueueReset(1);
        self->h230->f20c = 0;
        self->f20c = 0;
        self->h230->f214 = 0;
        self->h230->f218 = 0;
        self->h230->f21c = 0;
        self->h230->QueueSubmit(0, cnt, arr);
        self->h230->Release();
    }
    if (arr) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
}

// ---- 801D8178: SLib_set_instance sorted-sequence stop (jump to the end): pick the next entry of the
// remaining section; none left: terminate the handle's current queue; else rebuild the rest of the
// sequence (remaining loop passes, tail) and QueueReplace it, then reset the sequence state ----
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
// NONMATCHING: 99.3% register allocation of the loop variables per case and the cached handle register
extern "C" void fn_801D8178(SLib_set_instance* self) {
    SLib_smp_* s;
    void* arr;
    void* wave;
    unsigned long cnt;
    s = self->smp;
    s = (s->type == 3) ? s : 0;
    fn_801C6FE8(self, 3);
    SLib_instance* h = self->h230;
    if (!h) return;
    wave = 0;
    for (unsigned long i = 0; i < s->count; i++) {
        void* e = s->arr[i];
        if (e) {
            wave = *(void**)((char*)e + 8);
            break;
        }
    }
    if (!wave) {
        if (h) h->Stop();
        return;
    }
    self->UpdateChainSection();
    switch (self->st2d4) {
    case 1:
        self->cur2b8 = 0xFFFFFFFF;
        if (s->flags & 0x20) {
            for (unsigned long i = 0; i < s->count; i++) self->SetInstChance(i, s->chance[i].f4);
            unsigned long c;
            if ((self->cur2b8 = c = fn_801CD610(self, self->buf2c0, s->loop0, s->loop1 + 1)) != 0xFFFFFFFF) {
                if (s->flags & 6) self->SetInstChance(c, 0.0f);
                break;
            }
        }
        if (s->flags & 0x40) {
            self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop1 + 1, s->count);
            for (unsigned long i = s->loop1 + 1; i < s->count; i++) self->SetInstChance(i, 0.0f);
        }
        break;
    case 2:
        if (s->flags & 0x20) {
            for (unsigned long i = 0; i < s->count; i++) self->SetInstChance(i, s->chance[i].f4);
            if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop0, s->loop1 + 1)) != 0xFFFFFFFF) break;
        } else {
            self->cur2b8 = 0xFFFFFFFF;
        }
        if (s->flags & 0x40) {
            self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop1 + 1, s->count);
            for (unsigned long i = s->loop1 + 1; i < s->count; i++) self->SetInstChance(i, 0.0f);
        }
        break;
    case 3:
        if (s->flags & 0x50) {
            self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop1 + 1, s->count);
            for (unsigned long i = s->loop1 + 1; i < s->count; i++) self->SetInstChance(i, 0.0f);
        }
        break;
    }
    if (self->cur2b8 == 0xFFFFFFFF) {
        self->h230->Flush();
        if (self->h230->qcap[self->h230->f20c] < self->h230->f218 + 2) {
            SLib_instance::tt_QueueItem* np = (SLib_instance::tt_QueueItem*)fn_800404E8(
                lbl_804A807C, self->h230->queue[self->h230->f20c], (self->h230->qcap[self->h230->f20c] + 2) * 8);
            self->h230->queue[self->h230->f20c] = np;
        }
        self->h230->qcap[self->h230->f20c] = self->h230->f218 + 2;
        self->h230->queue[self->h230->f20c][self->h230->f218 + 1].w4 = 0;
        self->h230->queue[self->h230->f20c][self->h230->f218 + 1].w0 = 0;
        self->h230->Resume();
        return;
    }
    long n2 = ((s->count - self->cur2b8 + 1) * 2 + 1) * 2;
    arr = __construct_new_array(fn_8001CBD8(lbl_804A807C, n2 * 8 + 0x10), 0, 0, 8, n2);
    cnt = 0;
    self->ClearTimeLine();
    fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
    self->SetInstChance(self->cur2b8, 0.0f);
    switch (self->st2d4) {
    case 1:
        if (s->flags & 0x20) {
            unsigned long k = 0;
            unsigned long prev = self->cur2b8;
            unsigned long len = s->loop1 - s->loop0 + 1;
            for (; k < s->loops - 1; k++) {
                if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop0, s->loop1 + 1)) == 0xFFFFFFFF) break;
                fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
                if (s->flags & 6) self->SetInstChance(self->cur2b8, 0.0f);
                if (prev != 0xFFFFFFFF && (s->flags & 2)) self->SetInstChance(prev, s->chance[prev].f4);
                if ((k + 2) % len == 0) {
                    for (unsigned long j = 0; j < len; j++)
                        self->SetInstChance(j + s->loop0, s->chance[j + s->loop0].f4);
                    if (s->flags & 2) self->SetInstChance(self->cur2b8, 0.0f);
                }
                prev = self->cur2b8;
            }
        }
        if (s->flags & 0x40) {
            if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop1 + 1, s->count)) != 0xFFFFFFFF) {
                fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
                self->SetInstChance(self->cur2b8, 0.0f);
            }
        }
        break;
    case 2:
        if (s->flags & 0x20) {
            unsigned long k = 0;
            unsigned long prev = self->cur2b8;
            unsigned long len = s->loop1 - s->loop0 + 1;
            for (; k < s->loops - 1; k++) {
                if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop0, s->loop1 + 1)) == 0xFFFFFFFF) break;
                fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
                if (s->flags & 6) self->SetInstChance(self->cur2b8, 0.0f);
                if (prev != 0xFFFFFFFF && (s->flags & 2)) self->SetInstChance(prev, s->chance[prev].f4);
                if ((k + 2) % len == 0) {
                    for (unsigned long j = 0; j < len; j++)
                        self->SetInstChance(j + s->loop0, s->chance[j + s->loop0].f4);
                    if (s->flags & 2) self->SetInstChance(self->cur2b8, 0.0f);
                }
                prev = self->cur2b8;
            }
        }
        if (s->flags & 0x40) {
            if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop1 + 1, s->count)) != 0xFFFFFFFF) {
                fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
                self->SetInstChance(self->cur2b8, 0.0f);
            }
        }
        break;
    case 3:
        if (s->flags & 0x50) {
            if ((self->cur2b8 = fn_801CD610(self, self->buf2c0, s->loop1 + 1, s->count)) != 0xFFFFFFFF) {
                fn_801CDBCC(self, arr, self->cur2b8, &cnt, wave);
                self->SetInstChance(self->cur2b8, 0.0f);
            }
        }
        break;
    }
    self->st2d4 = 0;
    self->st2d6 = 0xFFFF;
    self->w2d8 = 0;
    self->w2dc = 0;
    fn_801CDBCC(self, arr, 0, &cnt, 0);
    self->h230->QueueReplace(cnt, (SLib_instance::tt_QueueItem*)arr, 1);
    if (arr) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
}

// ---- 801D8A30: SLib_set_instance sorted-sequence restart from the current position: stop and reset the
// handle, then queue the rest of the current section (state 1: intro / loop / tail, 2: loop / tail, 3: tail)
// and start queue 0 ----
extern "C" void* fn_801D8D84(unsigned long size);
// NONMATCHING: 99.4% the handle is cached in r4 in the target (extra mr r3,r4 before the Stop call)
extern "C" void fn_801D8A30(SLib_set_instance* self) {
    SLib_smp_* s;
    void* arr;
    void* wave;
    unsigned long cnt;
    self->f30c = 0;
    s = self->smp;
    s = (s->type == 3) ? s : 0;
    fn_801C6FE8(self, 3);
    SLib_instance* h = self->h230;
    if (!h) return;
    wave = 0;
    for (unsigned long i = 0; i < s->count; i++) {
        void* e = s->arr[i];
        if (e) {
            wave = *(void**)((char*)e + 8);
            break;
        }
    }
    if (!wave) {
        if (h) h->Stop();
        return;
    }
    self->UpdateChainSection();
    self->h230->Stop();
    self->h230->QueueReset(0);
    self->h230->QueueReset(1);
    self->ClearTimeLine();
    long n = s->count * 2;
    arr = __construct_new_array(fn_801D8D84(n * 8 + 0x10), 0, 0, 8, n);
    cnt = 0;
    switch (self->st2d4) {
    case 1:
        if (s->flags & 0x10)
            for (unsigned long i = self->st2d6 + 1; i < s->loop0; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        if (s->flags & 0x20)
            for (unsigned long i = s->loop0; i <= s->loop1; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        if (s->flags & 0x40)
            for (unsigned long i = s->loop1 + 1; i < s->count; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        break;
    case 2:
        if (s->flags & 0x30)
            for (unsigned long i = self->st2d6 + 1; i <= s->loop1; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        if (s->flags & 0x40)
            for (unsigned long i = s->loop1 + 1; i < s->count; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        break;
    case 3:
        if (s->flags & 0x50)
            for (unsigned long i = self->st2d6 + 1; i < s->count; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        break;
    }
    fn_801CDBCC(self, arr, 0, &cnt, 0);
    self->h230->QueueSubmit(0, cnt, arr);
    self->h230->Start(0);
    if (arr) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
}

// ---- 801D8D84: slot lookup, then construct-into-slot with size = self; returns the new block ----
extern "C" void* fn_801D8D84(unsigned long size) {
    unsigned long* t = fn_802CC540(0);
    char* base = lbl_804A807C;
    long r0;
    if (t) r0 = t[*(unsigned long*)(base + 0x388)];
    else r0 = 0;
    void* v = *(void**)(base + r0 * 0x2c + 0x3c);
    return fn_800400DC(base, (void*)size, v);
}

// ---- 801D8DF0: SLib_set_instance sorted-sequence stop (play the release part): like 801D8A30, but flag 0x8
// restarts the handle and flag 0x200 defers to the virtual stop request (slot 0x74, f30c = 1) ----
// NONMATCHING: 99.5% the handle is cached in r4 in the target (extra mr r3,r4 before the Stop call)
extern "C" void fn_801D8DF0(SLib_set_instance* self) {
    SLib_smp_* s;
    void* arr;
    void* wave;
    unsigned long cnt;
    s = self->smp;
    s = (s->type == 3) ? s : 0;
    fn_801C6FE8(self, 3);
    SLib_instance* h = self->h230;
    if (!h) return;
    wave = 0;
    for (unsigned long i = 0; i < s->count; i++) {
        void* e = s->arr[i];
        if (e) {
            wave = *(void**)((char*)e + 8);
            break;
        }
    }
    if (!wave) {
        if (h) h->Stop();
        return;
    }
    self->UpdateChainSection();
    unsigned long fl = s->flags;
    if (fl & 8) {
        self->h230->Stop();
        self->h230->QueueReset(0);
        self->h230->QueueReset(1);
        self->ClearTimeLine();
    } else if (fl & 0x200) {
        self->StopRq(1, 1);
        self->f30c = 1;
        return;
    }
    long n = s->count * 2;
    arr = __construct_new_array(fn_801D8D84(n * 8 + 0x10), 0, 0, 8, n);
    cnt = 0;
    switch (self->st2d4) {
    case 1:
        if (s->flags & 0x10)
            for (unsigned long i = self->st2d6 + 1; i < s->loop0; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        if (s->flags & 0x20)
            for (unsigned long i = s->loop0; i <= s->loop1; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        if (s->flags & 0x40)
            for (unsigned long i = s->loop1 + 1; i < s->count; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        break;
    case 2:
        if (s->flags & 0x30)
            for (unsigned long i = self->st2d6 + 1; i <= s->loop1; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        if (s->flags & 0x40)
            for (unsigned long i = s->loop1 + 1; i < s->count; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        break;
    case 3:
        if (s->flags & 0x50)
            for (unsigned long i = self->st2d6 + 1; i < s->count; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        break;
    }
    fn_801CDBCC(self, arr, 0, &cnt, 0);
    if (s->flags & 8) {
        self->h230->QueueSubmit(0, cnt, arr);
        self->h230->Start(0);
    } else {
        self->h230->QueueReset(0);
        self->h230->QueueReset(1);
        self->h230->f20c = 0;
        self->f20c = 0;
        self->h230->f214 = 0;
        self->h230->f218 = 0;
        self->h230->f21c = 0;
        self->h230->QueueSubmit(0, cnt, arr);
        self->h230->Release();
    }
    if (arr) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
}

// ---- 801D920C: SLib_set_instance sorted-sequence replace: rebuild the rest of the sequence after the
// last played entry (st2d6) and QueueReplace it into the running handle, then reset the sequence state ----
// NONMATCHING: 99.3% the handle is cached in r4 in the target (extra mr r3,r4 before the Stop call)
extern "C" void fn_801D920C(SLib_set_instance* self) {
    SLib_smp_* s;
    void* arr;
    void* wave;
    unsigned long cnt;
    s = self->smp;
    s = (s->type == 3) ? s : 0;
    fn_801C6FE8(self, 3);
    SLib_instance* h = self->h230;
    if (!h) return;
    wave = 0;
    for (unsigned long i = 0; i < s->count; i++) {
        void* e = s->arr[i];
        if (e) {
            wave = *(void**)((char*)e + 8);
            break;
        }
    }
    if (!wave) {
        if (h) h->Stop();
        return;
    }
    self->UpdateChainSection();
    long n = (s->count - self->st2d6 + 1) * 2 + 1;
    arr = __construct_new_array(fn_801D8D84(n * 8 + 0x10), 0, 0, 8, n);
    cnt = 0;
    self->ClearTimeLine();
    switch (self->st2d4) {
    case 1:
        if (s->flags & 0x10)
            for (unsigned long i = self->st2d6 + 1; i < s->loop0; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        if (s->flags & 0x20)
            for (unsigned long i = s->loop0; i <= s->loop1; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        if (s->flags & 0x40)
            for (unsigned long i = s->loop1 + 1; i < s->count; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        break;
    case 2:
        if (s->flags & 0x30)
            for (unsigned long i = self->st2d6 + 1; i <= s->loop1; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        if (s->flags & 0x40)
            for (unsigned long i = s->loop1 + 1; i < s->count; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        break;
    case 3:
        if (s->flags & 0x50)
            for (unsigned long i = self->st2d6 + 1; i < s->count; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
        break;
    }
    self->st2d4 = 0;
    self->st2d6 = 0xFFFF;
    self->w2d8 = 0;
    self->w2dc = 0;
    fn_801CDBCC(self, arr, 0, &cnt, 0);
    self->h230->QueueReplace(cnt, (SLib_instance::tt_QueueItem*)arr, 1);
    if (arr) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
}

// ---- 801D9534: SLib_set_instance sorted-sequence update: deferred stop pending (f30c): restart through
// 801D8A30 once the chain allows it; endless loop (loops == -1): when the handle moved to the other queue,
// refill the idle one with the loop section [loop0, loop1] and toggle the queue index ----
extern "C" long fn_801C67A8(void*, void**, long*);
// NONMATCHING: 99.9% the first h230 test loads into r4 instead of r0 (logic identical)
extern "C" void fn_801D9534(SLib_set_instance* self) {
    SLib_smp_* s;
    unsigned long cnt;
    unsigned long i;
    long n;
    void* wave;
    void* arr;
    if (!self->h230) return;
    s = self->smp;
    s = (s->type == 3) ? s : 0;
    if (self->f30c != 0) {
        if (self->f1f4 == 0) return;
        long flag = 0;
        if (s->p140) {
            void* a = s->p140;
            long b = -1;
            if (fn_801C67A8(self, &a, &b) != 0) flag = 1;
        } else {
            flag = 1;
        }
        if (flag) fn_801D8A30(self);
        return;
    }
    self->UpdateChainSection();
    if (s->loops != 0xFFFFFFFF) return;
    SLib_instance* h = self->h230;
    if (h->f20c == self->f20c) return;
    wave = 0;
    for (unsigned long i = 0; i < s->count; i++) {
        void* e = s->arr[i];
        if (e) {
            wave = *(void**)((char*)e + 8);
            break;
        }
    }
    if (!wave) {
        if (h) h->Stop();
        return;
    }
    n = (s->loop1 - s->loop0 + 1) * 2;
    arr = __construct_new_array(fn_801D8D84(n * 8 + 0x10), 0, 0, 8, n);
    cnt = 0;
    for (i = s->loop0; i <= s->loop1; i++) fn_801CDBCC(self, arr, i, &cnt, wave);
    self->h230->QueueSubmit(self->f20c, cnt, arr);
    self->f20c = 1 - self->f20c;
    if (arr) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
}
