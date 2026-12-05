// SLib insert (sound automation) doppler / fadein / 3dVolume classes, engine functions 0x801BF61C-0x801C083C (packet D0230, part of a larger TU).
// Layouts (from the asm):
//   SLib_insert_doppler (0x20): vptr +0x00 (lbl_8044F45C), u16 +0x04 (2), u16 +0x06 (2), float +0x0C (1.0), float +0x10 (1.0),
//     float +0x14 (10.0 = max gain, +0x10 = min gain), MTH_tt_Curve* +0x18 (signed distance curve), MTH_tt_Curve* +0x1C (angle curve).
//   SLib_insert_instance_doppler: vptr (lbl_8044F448), flags +0x04 (3), SLib_insert* +0x08, float +0x0C (gain).
//   SLib_insert_fadein (0x14): vptr (lbl_8044F4BC), u16 +0x04 (1), u16 +0x06 (4), MTH_tt_Curve* +0x0C, float +0x10.
//   SLib_insert_instance_fadein: vptr (lbl_8044F478), flags +0x04 (3), SLib_insert* +0x08, state +0x0C, value +0x10, float +0x14.
//   SLib_insert_3dVolume (the insert, at SLib_insert_instance_3dVolume +0x08): float rng[3][3] +0x10, MTH_tt_Curve* crv[3] +0x34,
//     float k44[3] +0x44, k50[3] +0x50, k5c[3] +0x5C.
//   SLib_insert_instance_3dVolume: vptr +0x00, flags +0x04, insert* +0x08, float +0x18, float a[5][3] at +0x1C (a[k][axis] = +0x1C+12k+4axis).
// Virtual slot i sits at object vptr + 8 + 4*i (slot 0 = dtor, 2 = Copy, 3 = po_Duplicate).

#define PFL(T, base, off) (*(T*)((char*)(base) + (off)))

extern char lbl_804A807C[0x480];                 // engine heap (K3D heap manager)
extern void* lbl_8054DD80;                       // global passed to the curve loader
extern char lbl_8044F448[];                      // vtables of the instance / insert classes (data labels)
extern char lbl_8044F45C[];
extern char lbl_8044F478[];
extern char lbl_8044F48C[];
extern char lbl_8044F4BC[];

class SLib_insert;
class SLib_instance;
class SLib_insert_instance;
struct MTH_tt_Curve;
struct MTH_tt_Vector3;
struct SLib_tt_Micro;

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" char* fn_802CC540(long idx);
extern "C" unsigned long fn_8002CCDC(void* pp, long a, long b, long c);
extern "C" float fn_8002CE54(void* pp, long a, long b);
extern "C" void fn_800312A4(unsigned long a, void* b, void (*cb)(void*), void* c, long d);
extern "C" void MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref(void* p);
extern "C" void MTH_CurveDestroyFile__FP12MTH_tt_Curve(void* curve);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" float MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(const void* curve, float f);
extern "C" unsigned long fn_801D3548(void* curve, long n);
extern "C" double PSVECMag(const void* v);
extern "C" void fn_80010CE0(void* out, const void* in, const void* m);
extern "C" float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const void* a, const void* b);
extern "C" void SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(void* micro, float& f);
extern "C" void* GetNextActiveMicro__4SLibFRl(void* slib, long* idx);
extern "C" unsigned long GetOutputFromRouting__4SLibFUl(void* slib, unsigned long mask);
extern "C" void* pt_GetMicroOrientation__4SLibFl(void* slib, long ch);
extern "C" void* pt_GetMicroPosition__4SLibFl(void* slib, long ch);
extern "C" void* GetGroupInsert__4SLibFUll(void* slib, unsigned long n, long k);
extern "C" long iGetiVolFromfVol__4SLibFf(void* self, float f);
extern "C" void fn_801BDF08(void* self);
extern "C" void* __ct__19SLib_insert_dopplerFv(void* self);
extern "C" float fn_80016250(float x);           // fabs
extern "C" double fn_802B845C(float base, float exponent);
extern "C" float fn_801BC674(float x);
template <class T> void SLib_Clamp(T& v, T lo, T hi);
template <class T> T SLib_Blend(T a, T b, float f);

// Base insert object: only the vtable is shared (slot 2 = Copy).
class SLib_insert {
public:
    virtual ~SLib_insert();                       // slot 0 (0x08)
    virtual void v1();                            // slot 1 (0x0C)
    virtual void Copy(SLib_insert* src);          // slot 2 (0x10)
    virtual SLib_insert* po_Duplicate();          // slot 3 (0x14)
};

// Non-polymorphic base whose inline ctor is the engine's base-insert ctor (fn_801BDF08): the derived vptr store follows it.
struct SLib_insert_base_nv {
    SLib_insert_base_nv() { fn_801BDF08(this); }
};

class SLib_insert_doppler : public SLib_insert_base_nv {
public:
    SLib_insert_doppler();
    virtual ~SLib_insert_doppler();
    virtual void v1();
    virtual void Copy(SLib_insert* src);
    virtual SLib_insert* po_Duplicate();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    unsigned long u_GetRAMSize(unsigned long ul) const;
    unsigned short type;                          // +0x04
    unsigned short param;                         // +0x06
    char pad08[4];
    float f0C;                                    // +0x0C
    float f10;                                    // +0x10
    float f14;                                    // +0x14
    MTH_tt_Curve* c18;                            // +0x18
    MTH_tt_Curve* c1C;                            // +0x1C
};

class SLib_insert_instance {
public:
    enum te_Notification { te_Notification_0, te_Notification_1 };
};

class SLib_insert_instance_doppler {
public:
    SLib_insert_instance_doppler(SLib_insert* src);
    virtual ~SLib_insert_instance_doppler();
    virtual void Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    float ProcessDopplerFactor(SLib_instance* inst, long idx, float* o1, float* o2);
    unsigned long flags;                          // +0x04
    SLib_insert* ins;                             // +0x08
    float gain;                                   // +0x0C
};

class SLib_insert_fadein : public SLib_insert_base_nv {
public:
    SLib_insert_fadein();
    virtual ~SLib_insert_fadein();
    virtual void v1();
    virtual void Copy(SLib_insert* src);
    virtual SLib_insert* po_Duplicate();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Load(unsigned char** pp, unsigned long ul);
    unsigned short type;                          // +0x04
    unsigned short param;                         // +0x06
    char pad08[4];
    MTH_tt_Curve* curve;                          // +0x0C
    float f10;                                    // +0x10
};

class SLib_insert_instance_fadein {
public:
    SLib_insert_instance_fadein(SLib_insert* src);
    virtual ~SLib_insert_instance_fadein();
    virtual void Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    unsigned long flags;                          // +0x04
    SLib_insert* ins;                             // +0x08
    unsigned long state;                          // +0x0C
    unsigned long value;                          // +0x10
    float f14;                                    // +0x14
};

class SLib_insert_instance_3dVolume {
public:
    virtual ~SLib_insert_instance_3dVolume();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    long i_AxisComputing(SLib_instance* inst, const MTH_tt_Vector3* v1, const MTH_tt_Vector3* v2, long axis);
    unsigned long flags;                          // +0x04
    SLib_insert* ins;                             // +0x08 (SLib_insert_3dVolume: see header)
    char pad0C[0xC];
    float f18;                                    // +0x18
    float a[5][3];                                // +0x1C
};

// Views on the raw objects reached through pointers.
struct SLib_3dVol_ins_ {
    char p0[0x10];
    float rng[3][3];                              // +0x10 (axis-major)
    MTH_tt_Curve* crv[3];                         // +0x34
    char p40[4];
    float k44[3];                                 // +0x44
    float k50[3];                                 // +0x50
    float k5c[3];                                 // +0x5C
};

struct SLib_ginsert_ {
    char p0[8];
    float f8;
    float fc;
    float f10;
    float f14;
    float f18;
};

// ---------------------------------------------------------------- SLib_insert_instance_3dVolume

// NONMATCHING: 87% branch layout of the tail (cror/bge forms, this->ins reloads); logic follows the asm
long SLib_insert_instance_3dVolume::i_AxisComputing(SLib_instance* inst, const MTH_tt_Vector3* v1, const MTH_tt_Vector3* v2, long axis) {
    SLib_3dVol_ins_* ins3 = (SLib_3dVol_ins_*)ins;
    float f28 = 1.0f;
    float f31 = ins3->rng[axis][0];
    float f30 = ins3->rng[axis][1];
    float f29 = ins3->rng[axis][2];
    float tmp[3];
    fn_80010CE0(tmp, v2, v1);
    float val;
    switch (axis) {
    case 0:
        val = fn_80016250(MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(tmp, (char*)inst + 0xE4));
        break;
    case 1:
        val = fn_80016250(MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(tmp, (char*)inst + 0xF4));
        break;
    case 2:
        val = fn_80016250(MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(tmp, (char*)inst + 0x104));
        break;
    default:
        return 0;
    }
    if (!ins3->crv[axis]) {
        void* g = GetGroupInsert__4SLibFUll(PFL(void*, inst, 0x4), PFL(unsigned long, inst, 0x19C), 2);
        if (g) {
            SLib_ginsert_* gi = (SLib_ginsert_*)g;
            f31 = SLib_Blend<float>(f31, gi->fc * ((SLib_3dVol_ins_*)ins)->rng[axis][0], gi->f8);
            f30 = SLib_Blend<float>(f30, gi->f10 * ((SLib_3dVol_ins_*)ins)->rng[axis][1], gi->f8);
            f29 = SLib_Blend<float>(f29, gi->f14 * ((SLib_3dVol_ins_*)ins)->rng[axis][2], gi->f8);
            f28 = gi->f18;
            if (f30 < f31 || f29 < f30) {
                f31 = ((SLib_3dVol_ins_*)ins)->rng[axis][0];
                f30 = ((SLib_3dVol_ins_*)ins)->rng[axis][1];
                f29 = ((SLib_3dVol_ins_*)ins)->rng[axis][2];
            }
        }
        if (val > f31) return 0;
        if (val > f30) {
            float x = fn_801BC674(f31 / val);
            float t = 1000.0f * x;
            t = t * PFL(float, PFL(void*, inst, 0x4), 0x9DC);
            t = t * ins3->k44[axis];
            t = t * f28;
            return (long)(0.5f + t);
        }
        if (f29 > 0.0f) {
            f28 = f28 * PFL(float, PFL(void*, inst, 0x4), 0x9DC);
            float t1 = fn_80016250(f28 - 1.0f);
            if (t1 >= 0.0000001f) {
                f28 = f28 * ins3->k44[axis];
                if (!(fn_80016250(f18 - f28) < 0.0000001f
                    && fn_80016250(a[0][axis] - f31) < 0.0000001f
                    && fn_80016250(a[2][axis] - f30) < 0.0000001f
                    && fn_80016250(a[1][axis] - f29) < 0.0000001f)) {
                    float r = (float)fn_802B845C(f31 / f30, 0.5f * f28);
                    f18 = f28;
                    a[0][axis] = f31;
                    a[1][axis] = f29;
                    a[2][axis] = f30;
                    a[3][axis] = r / (f29 - f30);
                    a[4][axis] = r;
                }
                return iGetiVolFromfVol__4SLibFf((char*)this + axis * 4, a[3][axis] * (f30 - val) + a[4][axis]);
            }
            return iGetiVolFromfVol__4SLibFf((char*)ins + axis * 4, ins3->k50[axis] * (f30 - val) + ins3->k5c[axis]);
        }
        return iGetiVolFromfVol__4SLibFf((char*)ins + axis * 4, ins3->k5c[axis]);
    } else {
        float* lim = (float*)ins3->crv[axis];
        SLib_Clamp<float>(val, lim[0], lim[1]);
        float r = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(ins3->crv[axis], val);
        return (long)(100.0f * r + 0.5f);
    }
}

extern "C" void fn_801BF9E0() {}

SLib_insert_instance_3dVolume::~SLib_insert_instance_3dVolume() {}

// ---------------------------------------------------------------- SLib_insert_doppler

SLib_insert_doppler::SLib_insert_doppler() {
    f0C = 1.0f;
    f10 = 1.0f;
    f14 = 10.0f;
    param = 2;
    type = 2;
    c18 = 0;
    c1C = 0;
}

SLib_insert_doppler::~SLib_insert_doppler() {
    if (c18) MTH_CurveDestroyFile__FP12MTH_tt_Curve(c18);
    c18 = 0;
    if (c1C) MTH_CurveDestroyFile__FP12MTH_tt_Curve(c1C);
    c1C = 0;
}

extern "C" void fn_801BFB30(SLib_insert_doppler* self, void* pp, unsigned long n) {
    self->f0C = fn_8002CE54(pp, 2, 0);
    self->f14 = fn_8002CE54(pp, 2, 0);
    if (n >= 1) {
        self->f10 = fn_8002CE54(pp, 2, 0);
        unsigned long r = fn_8002CCDC(pp, 2, 0, 0);
        if (r) fn_800312A4(r, &self->c18, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        r = fn_8002CCDC(pp, 2, 0, 0);
        if (r) fn_800312A4(r, &self->c1C, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
}

unsigned long SLib_insert_doppler::u_GetRAMSize(unsigned long ul) const {
    unsigned long size = 0x20;
    if (ul) {
        if (c1C) size = fn_801D3548(c1C, 1) + 0x20;
        if (c18) size += fn_801D3548(c18, 1);
    }
    return size;
}

SLib_insert* SLib_insert_doppler::po_Duplicate() {
    char* tbl = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long e;
    if (tbl) e = *(unsigned long*)(tbl + (*(unsigned long*)(heap + 0x388) << 2));
    else e = 0;
    unsigned long flags = *(unsigned long*)(heap + e * 0x2c + 0x3c);
    void* p = fn_800400DC(heap, 0x20, flags);
    SLib_insert_doppler* d = (SLib_insert_doppler*)p;
    if (p) d = (SLib_insert_doppler*)__ct__19SLib_insert_dopplerFv(p);
    d->Copy((SLib_insert*)this);
    return (SLib_insert*)d;
}

void SLib_insert_doppler::Copy(SLib_insert* src) {
    SLib_insert_doppler* s = (SLib_insert_doppler*)src;
    MTH_tt_Curve* old = c18;
    f0C = s->f0C;
    f10 = s->f10;
    f14 = s->f14;
    if (old) MTH_CurveDestroyFile__FP12MTH_tt_Curve(old);
    c18 = s->c18;
    if (c18) LOA_AddRefToAddress__FPvl(c18, 1);
    if (c1C) MTH_CurveDestroyFile__FP12MTH_tt_Curve(c1C);
    c1C = s->c1C;
    if (c1C) LOA_AddRefToAddress__FPvl(c1C, 1);
}

// ---------------------------------------------------------------- SLib_insert_instance_doppler

SLib_insert_instance_doppler::SLib_insert_instance_doppler(SLib_insert* src) {
    ins = src;
    flags = 1;
    flags |= 2;
}

// NONMATCHING: 86% block layout / float op scheduling differs; logic follows the asm
void SLib_insert_instance_doppler::Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul) {
    if (n == 0) {
        gain = 1.0f;
        return;
    }
    if (n != 1) return;
    float o2 = 0.0f;
    long idx = 0;
    float f28 = 0.0f;
    float f27 = 0.0f;
    long r27 = 0;
    unsigned long mask = GetOutputFromRouting__4SLibFUl((void*)ul, PFL(unsigned long, data, 0x19C));
    void* micro = GetNextActiveMicro__4SLibFRl((void*)ul, &idx);
    while (micro) {
        long chan = PFL(long, micro, 0x4);
        if (mask & (1UL << chan)) {
            float o1;
            float f29 = ProcessDopplerFactor((SLib_instance*)data, chan, &o1, &o2);
            SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(micro, o1);
            f28 = f29 * o1 + f28;
            f27 = f27 + o1;
            MTH_tt_Curve* c = ((SLib_insert_doppler*)ins)->c18;
            if (c) {
                float r = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(c, o2);
                r27 += (long)(100.0f * r + 0.5f);
            }
        }
        micro = GetNextActiveMicro__4SLibFRl((void*)ul, &idx);
    }
    if (f27 != 0.0f) {
        float v = f28 / f27;
        gain = v;
        float g = PFL(float, data, 0xA4) * v;
        if (g < 0.0f) g = 0.0f;
        else if (g > 10.0f) g = 10.0f;
        PFL(float, data, 0xA4) = g;
    }
    PFL(unsigned long, data, 0x78) += r27;
}

// NONMATCHING: 87% block layout and float op scheduling differ; logic follows the asm
float SLib_insert_instance_doppler::ProcessDopplerFactor(SLib_instance* inst, long idx, float* o1, float* o2) {
    *o1 = 0.0f;
    void* orient = pt_GetMicroOrientation__4SLibFl(PFL(void*, inst, 0x4), idx);
    if (!orient) return 1.0f;
    void* pos = pt_GetMicroPosition__4SLibFl(PFL(void*, inst, 0x4), idx);
    if (!pos) return 1.0f;
    float tmp1[3];
    fn_80010CE0(tmp1, (char*)inst + 0xD8, orient);
    double lenD = PSVECMag(tmp1);
    float len = (float)lenD;
    *o1 = len;
    if (len < 0.00001f) {
        *o1 = 100000.0f;
        return 1.0f;
    }
    *o1 = 1.0f / len;
    float tmp2[3];
    fn_80010CE0(tmp2, pos, (char*)inst + 0x130);
    *o2 = PSVECMag(tmp2);
    float dot = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(tmp2, tmp1);
    if (dot < 0.0f) *o2 = -*o2;
    SLib_insert_doppler* ds = (SLib_insert_doppler*)ins;
    if (ds->c1C) {
        return MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(ds->c1C, dot / len);
    }
    float f31 = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(tmp2, tmp1);
    float d3 = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(pos, tmp1);
    float den = 300.0f * len - d3;
    float r = (den == 0.0f) ? 1.0f : f31 / den;
    float g = r * ds->f0C;
    g = g * PFL(float, PFL(void*, inst, 0x4), 0x9E0);
    g = g + 1.0f;
    if (g >= ds->f10) {
        if (g > ds->f14) g = ds->f14;
    } else {
        g = ds->f10;
    }
    return g;
}

SLib_insert_instance_doppler::~SLib_insert_instance_doppler() {}

// ---------------------------------------------------------------- unnamed insert class (vtable lbl_8044F48C, 0x14 bytes)

struct SLib_ins_8044F48C_ {
    void* vptr;
    unsigned short type;
    unsigned short param;
    char pad08[4];
    void* curve;                                  // +0x0C
    float f10;                                    // +0x10
};

// NONMATCHING: 99% instruction scheduling differs; logic follows the asm
extern "C" void* fn_801C01D0(void* self) {
    fn_801BDF08(self);
    SLib_ins_8044F48C_* s = (SLib_ins_8044F48C_*)self;
    s->vptr = lbl_8044F48C;
    s->type = 1;
    s->param = 3;
    s->curve = 0;
    s->f10 = 0.0f;
    return self;
}

// NONMATCHING: 90% register/stack allocation differs (120 vs 124 bytes); logic follows the asm
extern "C" void* fn_801C022C(void* self, long flags) {
    if (self) {
        SLib_ins_8044F48C_* s = (SLib_ins_8044F48C_*)self;
        void* c = s->curve;
        s->vptr = lbl_8044F48C;
        if (c) MTH_CurveDestroyFile__FP12MTH_tt_Curve(c);
        s->curve = 0;
        if (flags > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" unsigned long fn_801C02A8(void* self, unsigned long ul) {
    unsigned long size = 0x14;
    if (ul) {
        void* c = ((SLib_ins_8044F48C_*)self)->curve;
        if (c) size = fn_801D3548(c, 1) + 0x14;
    }
    return size;
}

extern "C" SLib_insert* fn_801C02EC(void* self) {
    char* tbl = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long e;
    if (tbl) e = *(unsigned long*)(tbl + (*(unsigned long*)(heap + 0x388) << 2));
    else e = 0;
    unsigned long flags = *(unsigned long*)(heap + e * 0x2c + 0x3c);
    void* p = fn_800400DC(heap, 0x14, flags);
    SLib_insert* d = (SLib_insert*)p;
    if (p) d = (SLib_insert*)fn_801C01D0(p);
    d->Copy((SLib_insert*)self);
    return d;
}

extern "C" void fn_801C0388(void* self, void* src) {
    SLib_ins_8044F48C_* s = (SLib_ins_8044F48C_*)self;
    SLib_ins_8044F48C_* o = (SLib_ins_8044F48C_*)src;
    if (s->curve) MTH_CurveDestroyFile__FP12MTH_tt_Curve(s->curve);
    s->curve = o->curve;
    if (s->curve) LOA_AddRefToAddress__FPvl(s->curve, 1);
    s->f10 = o->f10;
}

void SLib_insert_fadein::Load(unsigned char** pp, unsigned long ul) {
    unsigned long r = fn_8002CCDC(pp, 2, 0, 0);
    fn_800312A4(r, &curve, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    if (ul >= 1) f10 = fn_8002CE54(pp, 2, 0);
}

// NONMATCHING: 97% scheduling of the curve-init block differs; logic follows the asm
SLib_insert_instance_fadein::SLib_insert_instance_fadein(SLib_insert* src) {
    flags = 0;
    ins = src;
    state = 0;
    f14 = 0.0f;
    value = 0;
    MTH_tt_Curve* c = ((SLib_insert_fadein*)src)->curve;
    if (c) {
        float lim0 = *(float*)c;
        f14 = lim0;
        value = (long)(100.0f * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(c, lim0) + 0.5f);
    }
    flags = 1;
    flags |= 2;
}

// NONMATCHING: 73% mode-dispatch block layout differs (504 vs 532 bytes); logic follows the asm
void SLib_insert_instance_fadein::Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul) {
    SLib_insert_fadein* in = (SLib_insert_fadein*)ins;
    MTH_tt_Curve* curve = in->curve;
    if (!curve) return;
    float* lim = (float*)curve;
    if ((int)n == 0) {
        state = 0;
        f14 = lim[0];
        long v = (long)(100.0f * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, f14) + 0.5f);
        value = v;
        PFL(unsigned long, data, 0x78) += v;
        return;
    }
    if ((int)n != 1) return;
    unsigned long mode = PFL(unsigned long, data, 0x14);
    if (mode - 2 <= 1) {
        state = 0;
        PFL(unsigned long, data, 0x78) += value;
        return;
    }
    if (mode == 0) {
        state = 0;
        PFL(unsigned long, data, 0x78) += value;
        return;
    }
    if (mode == 1) {
        if (state == 0) {
            state = 1;
            f14 = lim[0];
            long v = (long)(100.0f * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, f14) + 0.5f);
            value = v;
            PFL(unsigned long, data, 0x78) += v;
            return;
        }
        if (state != 1) return;
        float delta;
        if (in->f10 != 0.0f) {
            delta = PFL(float, PFL(void*, data, 0x4), 0x9D0) * ((lim[1] - lim[0]) / in->f10);
        } else {
            delta = PFL(float, PFL(void*, data, 0x4), 0x9D0);
        }
        f14 = f14 + delta;
        if (!(f14 >= lim[1])) {
            f14 = lim[1];
            state = 2;
        }
        long v = (long)(100.0f * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, f14) + 0.5f);
        value = v;
        PFL(unsigned long, data, 0x78) += v;
        return;
    }
    if (mode == 4) {
        PFL(unsigned long, data, 0x78) += value;
    }
}

SLib_insert_instance_fadein::~SLib_insert_instance_fadein() {}

// NONMATCHING: 99% instruction scheduling differs; logic follows the asm
SLib_insert_fadein::SLib_insert_fadein() {
    type = 1;
    param = 4;
    curve = 0;
    f10 = 0.0f;
}

SLib_insert_fadein::~SLib_insert_fadein() {
    MTH_tt_Curve* c = curve;
    if (c) MTH_CurveDestroyFile__FP12MTH_tt_Curve(c);
    curve = 0;
}

// Blend is kept after its callers (the target calls it out of line).
template <class T> T SLib_Blend(T a, T b, float f) {
    return a + f * (b - a);
}
