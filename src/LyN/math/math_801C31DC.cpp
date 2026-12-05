// SLib insert (sound automation) classes and helpers, engine functions 0x801C31DC-0x801C4630 (part of a larger TU).
// Layouts (from the asm):
//   SLib_insert_user: vptr +0x00, u16 type +0x04 (0x1003), u16 param +0x06, channel mask +0x08,
//     flags +0x0C (default 0x00800101), MTH_tt_Curve* +0x10, float +0x14, float +0x18.
//   SLib_insert_lfe / SLib_insert_pitch: vptr +0x00, floats +0x0C/+0x10/+0x14.
//   SLib_insert_instance: vptr +0x00, flags +0x04, SLib_insert* +0x08.
//     _user: state +0x0C (1 running, 2 fading, 3 applying, 4 stopped), value +0x10, out +0x14.
//     _pitch: scale +0x0C (1.0 by default).
// Virtual slot i sits at object vptr + 8 + 4*i (slot 0 = dtor, 2 = Copy, 3 = po_Duplicate).

#define PF(T, base, off) (*(T*)((char*)(base) + (off)))

extern char lbl_804A807C[0x480];                 // engine heap (K3D heap manager)
extern char lbl_804BF0D0[0x80];                  // float table, indexed by mode (0x13..0x32)
extern void* lbl_8054DD80;                       // global passed to the curve loader

class SLib_insert_instance;
class SLib_insert_user;
class SLib_instance;
struct MTH_tt_Curve;
struct SLib_tt_Micro;

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" char* fn_802CC540(long idx);
extern "C" unsigned long fn_8002CCDC(void* pp, long a, long b, long c);
extern "C" float fn_8002CE54(void* pp, long a, long b);
extern "C" void fn_800312A4(unsigned long a, void* b, void (*cb)(void*), void* c, long d);
extern "C" void MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref(void* p);
extern "C" void Priv_ReadDOEf32__FPfPPvUcPCc(float* f, void** pp, unsigned char u, const char* s);
extern "C" void fn_8002D720(long a, void* b, long c, long d, long e);
extern "C" void MTH_CurveDestroyFile__FP12MTH_tt_Curve(void* curve);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" float MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(const void* curve, float f);
extern "C" unsigned long fn_801D3548(void* curve, long n);
extern "C" int fn_802AE468(void);
extern "C" float PSVECMag(const void* v);
extern "C" void fn_80010CE0(void* out, const void* in, const void* m);
extern "C" void SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(void* micro, float& f);
extern "C" void* GetNextActiveMicro__4SLibFRl(unsigned long slib, long* idx);
extern "C" unsigned long GetOutputFromRouting__4SLibFUl(unsigned long slib, unsigned long mask);
extern "C" void* pt_GetMicroOrientation__4SLibFl(void* slib, long ch);
extern "C" void pt_GetChannelItem__13SLib_instanceFUl(void* p, unsigned long ch);
extern "C" void SetChannelVolume__13SLib_instanceFUll(void* p, unsigned long ch, long v);
extern "C" void SetChannelPan__13SLib_instanceFUlf(void* p, unsigned long ch, float v);
extern "C" void SetChannelSPan__13SLib_instanceFUlf(void* p, unsigned long ch, float v);
extern "C" void* memset(void* d, long c, unsigned long n);
extern "C" void fn_801BDF08(void* self);
extern "C" void* __ct__15SLib_insert_lfeFv(void* self);
extern "C" void* __ct__16SLib_insert_userFl(void* self, long p);
// NONMATCHING: 88.7% wrap-loop block order
extern "C" void fn_801C3E94(void* self, void* p, float v, float* out);

// Base insert object: only the vtable is shared (slot 2 = Copy).
class SLib_insert {
public:
    virtual ~SLib_insert();                       // slot 0 (0x08)
    virtual void v1();                            // slot 1 (0x0C)
    virtual void Copy(SLib_insert* src);          // slot 2 (0x10)
    virtual SLib_insert* po_Duplicate();          // slot 3 (0x14)
};

class SLib_insert_lfe {
public:
    virtual ~SLib_insert_lfe();
    virtual void v1();
    virtual void Copy(SLib_insert* src);
    virtual SLib_insert* po_Duplicate();
    float f0C;
    float f10;
    float f14;
};

class SLib_insert_pitch {
public:
    virtual ~SLib_insert_pitch();
    virtual void v1();
    virtual void Copy(SLib_insert* src);
    virtual SLib_insert* po_Duplicate();
    float f0C;
    float f10;
    float f14;
};

class SLib_insert_user {
public:
    SLib_insert_user(long p);
    virtual ~SLib_insert_user();
    virtual void v1();
    virtual void Copy(SLib_insert* src);
    virtual SLib_insert* po_Duplicate();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    static void GlobalReset();
    unsigned long u_GetRAMSize(unsigned long ul) const;
    unsigned short type;                          // +0x04
    unsigned short param;                         // +0x06
    unsigned long chmask;                         // +0x08
    unsigned long flags;                          // +0x0C
    MTH_tt_Curve* curve;                          // +0x10
    float f14;                                    // +0x14
    float f18;                                    // +0x18
};

class SLib_insert_instance {
public:
    enum te_Notification { NOTIF_0, NOTIF_1, NOTIF_2, NOTIF_3, NOTIF_4 };
};

class SLib_insert_instance_pitch {
public:
    virtual ~SLib_insert_instance_pitch();
    virtual void Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    SLib_insert_instance_pitch(SLib_insert* src);
    unsigned long flags;                          // +0x04
    SLib_insert* ins;                             // +0x08
    float scale;                                  // +0x0C
};

class SLib_insert_instance_user {
public:
    SLib_insert_instance_user(SLib_insert* src);
    virtual ~SLib_insert_instance_user();
    virtual void Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Activate(unsigned long on);
    void DoRunning(SLib_instance* p, unsigned long ul);
    void Process_Dist(SLib_instance* p, unsigned long ul);
    void DoFading(SLib_instance* p);
    void ApplyOnInstance(SLib_instance* p);
    unsigned long flags;                          // +0x04
    SLib_insert* ins;                             // +0x08
    unsigned long state;                          // +0x0C
    float value;                                  // +0x10
    float out;                                    // +0x14
};

// ---------------------------------------------------------------- free functions

// Unnamed: deleting-destructor style helper for a 0x18-byte object (returns its argument).
extern "C" void* fn_801C31DC(void* self, short flag) {
    if (self && flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" long fn_801C322C() {
    return 0x18;
}

// Curve/value loader for SLib_insert_user (reads a record from the file at src, size in bytes).
// NONMATCHING: 86.2% block layout of the flag-switch and load order
extern "C" void fn_801C3600(void* self, void* src, unsigned long size) {
    char* s = (char*)self;
    PF(unsigned long, s, 0xC) = fn_8002CCDC(src, 2, 0, 0);
    fn_800312A4(fn_8002CCDC(src, 2, 0, 0), s + 0x10, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    if (size < 0x1000) return;
    PF(float, s, 0x14) = fn_8002CE54(src, 2, 0);
    PF(float, s, 0x18) = fn_8002CE54(src, 2, 0);
    if (size < 0x1001) return;
    Priv_ReadDOEf32__FPfPPvUcPCc(0, (void**)src, 1, 0);
    fn_8002D720(0, src, 0x200, 1, 0);
    PF(unsigned long, s, 0xC) &= ~0x02000000UL;
    PF(unsigned long, s, 0xC) &= ~0x04000000UL;
    if (size < 0x1002) {
        unsigned long bit = 0;
        switch (PF(unsigned long, s, 0xC) & 0xFF00) {
        case 0x900: bit = 0x01; break;
        case 0xA00: bit = 0x02; break;
        case 0xB00: bit = 0x04; break;
        case 0xC00: bit = 0x08; break;
        case 0xD00: bit = 0x10; break;
        case 0xE00: bit = 0x20; break;
        case 0xF00: bit = 0x40; break;
        case 0x1000: bit = 0x80; break;
        }
        PF(unsigned long, s, 0x8) = (PF(unsigned long, s, 0x8) & ~0x1FFUL) | bit;
        if (PF(unsigned long, s, 0x8) & 0x1FF)
            PF(unsigned long, s, 0xC) = (PF(unsigned long, s, 0xC) & ~0xFF00UL) | 0x100;
    }
    if ((PF(unsigned long, s, 0x8) & 0x1FF) && (PF(unsigned long, s, 0xC) & 0xFF00) == 0x200)
        PF(unsigned long, s, 0xC) = (PF(unsigned long, s, 0xC) & ~0xFF00UL) | 0x100;
    if (size < 0x1003) return;
    PF(unsigned long, s, 0x8) = fn_8002CCDC(src, 2, 0, 0);
    unsigned long fl = PF(unsigned long, s, 0xC);
    if ((fl & 0xFF) == 0x33) {
        PF(unsigned long, s, 0xC) = (fl & ~0x00700000UL) | 0x00800000UL;
    } else if ((fl & 0x00F00000UL) == 0) {
        PF(unsigned long, s, 0xC) = fl | 0x00800000UL;
    }
}

// Process one value through a curve (wrap / clamp / hold depending on the flags). Writes *out.
extern "C" void fn_801C3E94(void* self, void* p, float v, float* out) {
    SLib_insert_instance_user* me = (SLib_insert_instance_user*)self;
    SLib_insert_user* ins = (SLib_insert_user*)me->ins;
    MTH_tt_Curve* curve = ins->curve;
    float* c = (float*)curve;
    unsigned long fl = ins->flags;
    if (v > c[1]) {
        if (fl & 0x00800000UL) {
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, c[1]);
        } else if (fl & 0x00100000UL) {
            while (v > c[1]) v = v - (c[1] - c[0]);
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, v);
        } else if (fl & 0x00200000UL) {
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, c[1]);
            me->state = 3;
        } else if (fl & 0x00400000UL) {
            me->state = 2;
        } else {
            me->state = 0;
        }
    } else if (v >= c[0]) {
        *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, v);
    } else {
        if (fl & 0x00800000UL) {
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, c[0]);
        } else if (fl & 0x00100000UL) {
            while (v < c[0]) v = v + (c[1] - c[0]);
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, v);
        } else if (fl & 0x00200000UL) {
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, me->value);
            me->ApplyOnInstance((SLib_instance*)p);
            me->state = 3;
        } else if (fl & 0x00400000UL) {
            me->state = 2;
        } else {
            me->state = 0;
        }
    }
}

// ---------------------------------------------------------------- SLib_insert_lfe

// Unnamed-ctor-based duplicate is in the _pitch/_user classes; the lfe ctor is defined elsewhere.
// NONMATCHING: 99.9% float copy scheduling
void SLib_insert_lfe::Copy(SLib_insert* src) {
    f0C = fn_8002CE54(src, 2, 0);
    f10 = fn_8002CE54(src, 2, 0);
    f14 = fn_8002CE54(src, 2, 0);
}

// ---------------------------------------------------------------- SLib_insert_pitch

SLib_insert* SLib_insert_pitch::po_Duplicate() {
    char* hdl = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx;
    if (hdl) idx = *(unsigned long*)(hdl + (*(unsigned long*)(heap + 0x388) << 2));
    else idx = 0;
    unsigned long flags = *(unsigned long*)(heap + idx * 0x2C + 0x3C);
    void* obj = fn_800400DC(lbl_804A807C, 0x18, flags);
    if (obj) obj = __ct__15SLib_insert_lfeFv(obj);
    ((SLib_insert*)obj)->Copy((SLib_insert*)this);
    return (SLib_insert*)obj;
}

// NONMATCHING: 99.1% float copy scheduling
void SLib_insert_pitch::Copy(SLib_insert* src) {
    SLib_insert_pitch* s = (SLib_insert_pitch*)src;
    f0C = s->f0C;
    f10 = s->f10;
    f14 = s->f14;
}

// ---------------------------------------------------------------- SLib_insert_instance_pitch

// NONMATCHING: 78.5% vptr store placed by the compiler before the field stores
SLib_insert_instance_pitch::SLib_insert_instance_pitch(SLib_insert* src) {
    flags = 1;
    flags |= 2;
    ins = src;
    scale = 1.0f;
}

SLib_insert_instance_pitch::~SLib_insert_instance_pitch() {}

// NONMATCHING: 90.4% scheduling of the random-scale expression
void SLib_insert_instance_pitch::Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul) {
    if (n == SLib_insert_instance::NOTIF_0) {
        SLib_insert_pitch* sp = (SLib_insert_pitch*)ins;
        float f30 = sp->f0C * sp->f10;
        float f31 = sp->f0C * sp->f14;
        float r = (float)fn_802AE468() / 32767.0f;
        scale = r * (f30 - f31) + f31;
    } else if (n == SLib_insert_instance::NOTIF_1) {
        char* p = (char*)data;
        float v = PF(float, p, 0xA4) * scale;
        PF(float, p, 0xA4) = v;
        if (v < 0.001f) {
            PF(float, p, 0xA4) = 0.001f;
        } else if (v > 100.0f) {
            PF(float, p, 0xA4) = 100.0f;
        }
    }
}

// ---------------------------------------------------------------- SLib_insert_user

// NONMATCHING: 68.8% vptr store placed by the compiler first; base-ctor call order
SLib_insert_user::SLib_insert_user(long p) {
    fn_801BDF08(this);
    param = (unsigned short)p;
    curve = 0;
    flags = 0x00800101;
    f14 = 0.0f;
    f18 = 0.0f;
    type = 0x1003;
}

void SLib_insert_user::GlobalReset() {
    memset(lbl_804BF0D0, 0, 0x80);
}

unsigned long SLib_insert_user::u_GetRAMSize(unsigned long ul) const {
    unsigned long r = 0x1C;
    if (ul && curve) r = fn_801D3548(curve, 1) + 0x1C;
    return r;
}

SLib_insert* SLib_insert_user::po_Duplicate() {
    char* hdl = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx;
    if (hdl) idx = *(unsigned long*)(hdl + (*(unsigned long*)(heap + 0x388) << 2));
    else idx = 0;
    unsigned long fl = *(unsigned long*)(heap + idx * 0x2C + 0x3C);
    void* obj = fn_800400DC(lbl_804A807C, 0x1C, fl);
    if (obj) obj = __ct__16SLib_insert_userFl(obj, param);
    ((SLib_insert*)obj)->Copy((SLib_insert*)this);
    return (SLib_insert*)obj;
}

void SLib_insert_user::Copy(SLib_insert* src) {
    SLib_insert_user* s = (SLib_insert_user*)src;
    flags = s->flags;
    MTH_tt_Curve* old = curve;
    f14 = s->f14;
    f18 = s->f18;
    if (old) MTH_CurveDestroyFile__FP12MTH_tt_Curve(old);
    curve = s->curve;
    if (curve) LOA_AddRefToAddress__FPvl(curve, 1);
}

SLib_insert_user::~SLib_insert_user() {
    if (curve) MTH_CurveDestroyFile__FP12MTH_tt_Curve(curve);
    curve = 0;
}

// ---------------------------------------------------------------- SLib_insert_instance_user

// NONMATCHING: 70.9% vptr store placed by the compiler first
SLib_insert_instance_user::SLib_insert_instance_user(SLib_insert* src) {
    flags = 1;
    flags |= 2;
    flags |= 0x10;
    flags |= 4;
    ins = src;
    state = 0;
    value = 0.0f;
    out = 0.0f;
}

SLib_insert_instance_user::~SLib_insert_instance_user() {}

// NONMATCHING: 96.6% extra register copy of the instance pointer
void SLib_insert_instance_user::Activate(unsigned long on) {
    if (on) {
        if ((unsigned long)(state - 2) <= 1 || state == 0) state = 1;
    } else {
        SLib_insert_user* ins_u = (SLib_insert_user*)ins;
        state = 0;
        if (ins_u->flags & 0x00040000UL) {
            float* c = (float*)ins_u->curve;
            value = c[0];
            out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(ins_u->curve, c[0]);
        }
        if (((SLib_insert_user*)ins)->flags & 0x00080000UL) {
            state = 4;
        }
    }
}

// Channel-mode bookkeeping and interpolation for one notification step.
// NONMATCHING: 83.7% block layout of the mode 0x33 loop and clamp
void SLib_insert_instance_user::Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul) {
    SLib_insert_user* ins_u = (SLib_insert_user*)ins;
    if (!ins_u->curve) return;
    char* p = (char*)data;
    if (n == SLib_insert_instance::NOTIF_0) {
        unsigned char mode = (unsigned char)ins_u->flags;
        if (mode == 1) {
            value = 0.0f;
        } else if (mode == 2) {
            value = PSVECMag(p + 0x130);
        } else if (mode == 0x33) {
            long idx = 0;
            void* micro = GetNextActiveMicro__4SLibFRl(ul, &idx);
            unsigned long mask = GetOutputFromRouting__4SLibFUl(ul, PF(unsigned long, p, 0x19C));
            float acc = 0.0f;
            unsigned long bit = 1;
            while (micro) {
                if ((bit << PF(unsigned long, micro, 4)) & mask) {
                    void* orient = pt_GetMicroOrientation__4SLibFl(PF(void*, p, 4), PF(long, micro, 4));
                    float vec[3];
                    fn_80010CE0(vec, p + 0xD8, orient);
                    acc = PSVECMag(vec);
                }
                micro = GetNextActiveMicro__4SLibFRl(ul, &idx);
            }
            value = acc;
        } else if (mode >= 3 && mode <= 0x12) {
            value = PF(float, p, 0x194 + mode * 4);
        } else if (mode >= 0x13 && mode <= 0x32) {
            value = *(float*)(lbl_804BF0D0 + mode * 4 - 0x4C);
        }
        float* c = (float*)ins_u->curve;
        if (value < c[0]) value = c[0];
        else if (value > c[1]) value = c[1];
        out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(ins_u->curve, value);

        unsigned long kind = ins_u->flags & 0xFF00UL;
        if (ins_u->chmask & 0x1FF) {
            unsigned long cnt = PF(unsigned short, p, 0x1E0);
            if (cnt >= 8) cnt = 8;
            for (unsigned long i = 0; i < cnt; i++) {
                if (ins_u->chmask & (1UL << i)) {
                    if (kind == 0x100 || kind == 0x300 || kind == 0x400)
                        pt_GetChannelItem__13SLib_instanceFUl(p, i);
                }
            }
        }
    } else if (n == SLib_insert_instance::NOTIF_4) {
        if (ins_u->flags & 0x10000UL) {
            if ((unsigned long)(state - 2) <= 1 || state == 0) state = 1;
        }
    } else if (n == SLib_insert_instance::NOTIF_2) {
        if (ins_u->flags & 0x20000UL) {
            Activate(0);
        } else if (ins_u->flags & 0x1000000UL) {
            if ((unsigned long)(state - 2) <= 1 || state == 0) state = 1;
        }
    } else if (n != SLib_insert_instance::NOTIF_1) {
        return;
    }
    switch (state) {
    case 1: DoRunning((SLib_instance*)data, ul); break;
    case 2: DoFading((SLib_instance*)data); break;
    case 3: ApplyOnInstance((SLib_instance*)data); break;
    }
}

// NONMATCHING: 95.0% mode dispatch block order
void SLib_insert_instance_user::DoRunning(SLib_instance* p, unsigned long ul) {
    char* pc = (char*)p;
    SLib_insert_user* ins_u = (SLib_insert_user*)ins;
    unsigned char mode = (unsigned char)ins_u->flags;
    if (mode == 1) {
        float dt = PF(float, PF(char*, pc, 4), 0x9D0);
        value = value + dt;
    } else if (mode == 2) {
        value = PSVECMag(pc + 0x130);
    } else if (mode == 0x33) {
        Process_Dist(p, ul);
        return;
    } else if (mode >= 3 && mode <= 0x12) {
        value = PF(float, pc, 0x194 + mode * 4);
    } else if (mode >= 0x13 && mode <= 0x32) {
        value = *(float*)(lbl_804BF0D0 + mode * 4 - 0x4C);
    }
    fn_801C3E94(this, p, value, &out);
    if (state != 0) ApplyOnInstance(p);
}

// NONMATCHING: 78.1% loop accumulator scheduling
void SLib_insert_instance_user::Process_Dist(SLib_instance* p, unsigned long slib) {
    char* pc = (char*)p;
    if (slib == 0) return;
    float mag = 0.0f;
    float a = 0.0f;
    float inv = 1.0f;
    float f27 = 0.0f;
    float f28 = 0.0f;
    long idx = 0;
    void* micro = GetNextActiveMicro__4SLibFRl(slib, &idx);
    unsigned long mask = GetOutputFromRouting__4SLibFUl(slib, PF(unsigned long, pc, 0x19C));
    while (micro) {
        if ((1UL << PF(unsigned long, micro, 4)) & mask) {
            void* orient = pt_GetMicroOrientation__4SLibFl(PF(void*, pc, 4), PF(long, micro, 4));
            float vec[3];
            fn_80010CE0(vec, pc + 0xD8, orient);
            mag = PSVECMag(vec);
            fn_801C3E94(this, p, mag, &a);
            inv = (mag >= 0.00001f) ? 1.0f / mag : 100000.0f;
            SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(micro, inv);
            f27 = f27 + inv;
            f28 = a * inv + f28;
        }
        micro = GetNextActiveMicro__4SLibFRl(slib, &idx);
    }
    if (f27 != 0.0f) out = f28 / f27;
    value = mag;
    ApplyOnInstance(p);
}

// NONMATCHING: 76.8% branch layout of the clamp tests
void SLib_insert_instance_user::DoFading(SLib_instance* p) {
    char* pc = (char*)p;
    SLib_insert_user* ins_u = (SLib_insert_user*)ins;
    out = value * PF(float, pc, 0x9D0) + out;
    if (value > 0.0f) {
        if (out >= ins_u->f18) {
            out = ins_u->f18;
            state = 3;
            ApplyOnInstance(p);
            return;
        }
    }
    if (value < 0.0f) {
        if (out <= ins_u->f18) {
            out = ins_u->f18;
            state = 3;
        }
    }
    ApplyOnInstance(p);
}

// NONMATCHING: 80.7% case-block layout of the 0x1100 min/clamp path
void SLib_insert_instance_user::ApplyOnInstance(SLib_instance* p) {
    char* pc = (char*)p;
    SLib_insert_user* ins_u = (SLib_insert_user*)ins;
    unsigned long kind = ins_u->flags & 0xFF00UL;
    if (kind == 0x1100) PF(unsigned long, pc, 0x8) |= 0x100UL;
    if (ins_u->chmask & 0x1FF) {
        unsigned long n = PF(unsigned short, pc, 0x1E0);
        unsigned long cnt = 8;
        if (n < 8) cnt = n;
        for (unsigned long i = 0; i < cnt; i++) {
            if (ins_u->chmask & (1UL << i)) {
                if (kind == 0x100) SetChannelVolume__13SLib_instanceFUll(p, i, (long)(100.0f * out + 0.5f));
                else if (kind == 0x300) SetChannelPan__13SLib_instanceFUlf(p, i, out);
                else if (kind == 0x400) SetChannelSPan__13SLib_instanceFUlf(p, i, out);
            }
        }
    } else {
        switch (kind) {
        case 0x100: PF(long, pc, 0x78) += (long)(100.0f * out + 0.5f); break;
        case 0x200: PF(float, pc, 0xA4) = PF(float, pc, 0xA4) * out; break;
        case 0x300:
            PF(float, pc, 0xA8) = out;
            PF(float, pc, 0xAC) = 1.0f;
            break;
        case 0x400:
            PF(float, pc, 0xB0) = out;
            PF(float, pc, 0xB4) = 1.0f;
            break;
        case 0x500: PF(long, pc, 0x94) += (long)(100.0f * out + 0.5f); break;
        case 0x600: PF(long, pc, 0x98) += (long)(100.0f * out + 0.5f); break;
        case 0x700: PF(long, pc, 0x9C) += (long)(100.0f * out + 0.5f); break;
        case 0x800: PF(long, pc, 0xA0) += (long)(100.0f * out + 0.5f); break;
        case 0x1100: {
            unsigned long cur = PF(unsigned long, pc, 0x7C);
            long t = (long)(out + 0.5f);
            long r0 = t;
            if (cur != 0) {
                if (cur < (unsigned long)t) r0 = (long)cur;
            }
            PF(long, pc, 0x7C) = r0;
            long v = PF(long, pc, 0x7C);
            if (v < 0x32) v = 0x32;
            if (v > 0x4E20) v = 0x4E20;
            PF(long, pc, 0x7C) = v;
            break;
        }
        }
    }
}

extern "C" void fn_801C39B8(void*) {
}
