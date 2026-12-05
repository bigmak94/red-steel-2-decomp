// SLib insert (sound automation) classes and helpers, engine functions 0x801C31DC-0x801C4630 (part of a larger TU).
// Layouts (from the asm):
//   SLib_insert_user: vptr +0x00, u16 type +0x04 (0x1003), u16 param +0x06, channel mask +0x08,
//     flags +0x0C (default 0x00800101), MTH_tt_Curve* +0x10, float +0x14, float +0x18.
//   SLib_insert base (fn_801BDF08): vptr +0x00, u16 type +0x04, u16 param +0x06, channel mask +0x08.
//   SLib_insert_lfe / SLib_insert_pitch: base, floats +0x0C/+0x10/+0x14 (pitch: base, min, max factors).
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
    unsigned short type;                          // +0x04
    unsigned short param;                         // +0x06
    unsigned long chmask;                         // +0x08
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
    unsigned short type;                          // +0x04
    unsigned short param;                         // +0x06
    unsigned long chmask;                         // +0x08
    float f0C;
    float f10;
    float f14;
};

// The SLib_insert base constructor (vptr, type/param/mask cleared) is out of line: fn_801BDF08.
struct SLib_insert_base {
    SLib_insert_base() { fn_801BDF08(this); }
};

class SLib_insert_user : public SLib_insert_base {
public:
    SLib_insert_user(long p);
    virtual ~SLib_insert_user();
    virtual void v1();
    virtual void Copy(SLib_insert* src);
    virtual SLib_insert* po_Duplicate();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    static void GlobalReset();
    // Input mode accessor: an inline call per test keeps CW from merging the 3..0x12 / 0x13..0x32 range checks.
    unsigned char GetMode() const { return flags & 0xFF; }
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
    SLib_insert_instance(SLib_insert* src) {
        flags = 1;
        ins = src;
    }
    virtual void Notify(te_Notification n, void* data, unsigned long ul);
    unsigned long flags;                          // +0x04
    SLib_insert* ins;                             // +0x08
};

class SLib_insert_instance_pitch : public SLib_insert_instance {
public:
    virtual ~SLib_insert_instance_pitch();
    virtual void Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    SLib_insert_instance_pitch(SLib_insert* src);
    float scale;                                  // +0x0C
};

class SLib_insert_instance_user : public SLib_insert_instance {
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
    long state;                                   // +0x0C
    float value;                                  // +0x10
    float out;                                    // +0x14
};

// ---------------------------------------------------------------- SLib_insert_lfe helpers

// Unnamed: deleting-destructor style helper for a 0x18-byte object (returns its argument).
extern "C" void* fn_801C31DC(void* self, short flag) {
    if (self && flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" long fn_801C322C() {
    return 0x18;
}

// ---------------------------------------------------------------- SLib_insert_lfe

// The lfe constructor is defined elsewhere. Note: this "Copy" reads three floats from a data stream (src is used as
// the stream pointer), so the transferred name is probably wrong for this slot (it behaves like a Load).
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

void SLib_insert_pitch::Copy(SLib_insert* src) {
    SLib_insert_pitch* s = (SLib_insert_pitch*)src;
    f0C = s->f0C;
    f10 = s->f10;
    f14 = s->f14;
}

// ---------------------------------------------------------------- SLib_insert_instance_pitch

SLib_insert_instance_pitch::SLib_insert_instance_pitch(SLib_insert* src) : SLib_insert_instance(src) {
    scale = 1.0f;
    flags |= 2;
}

// Notification 0 (start): pick a random pitch scale between base*min and base*max;
// 1 (update): apply it to the instance pitch (+0xA4), clamped to [0.001, 100].
void SLib_insert_instance_pitch::Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul) {
    switch (n) {
    case SLib_insert_instance::NOTIF_0: {
        SLib_insert_pitch* sp = (SLib_insert_pitch*)ins;
        float lo;
        float hi;
        hi = sp->f0C * sp->f10;
        lo = sp->f0C * sp->f14;
        float r = (float)fn_802AE468() / 32767.0f;
        scale = r * (hi - lo) + lo;
        break;
    }
    case SLib_insert_instance::NOTIF_1: {
        char* p = (char*)data;
        float v = PF(float, p, 0xA4) * scale;
        PF(float, p, 0xA4) = v;
        if (v < 0.001f) {
            PF(float, p, 0xA4) = 0.001f;
        } else if (v > 100.0f) {
            PF(float, p, 0xA4) = 100.0f;
        }
        break;
    }
    }
}

SLib_insert_instance_pitch::~SLib_insert_instance_pitch() {}

// ---------------------------------------------------------------- SLib_insert_user

SLib_insert_user::SLib_insert_user(long p) {
    param = (unsigned short)p;
    curve = 0;
    flags = 0x00800101;
    f14 = 0.0f;
    f18 = 0.0f;
    type = 0x1003;
}

SLib_insert_user::~SLib_insert_user() {
    if (curve) MTH_CurveDestroyFile__FP12MTH_tt_Curve(curve);
    curve = 0;
}

unsigned long SLib_insert_user::u_GetRAMSize(unsigned long ul) const {
    unsigned long r = 0x1C;
    if (ul && curve) r = fn_801D3548(curve, 1) + 0x1C;
    return r;
}

void SLib_insert_user::GlobalReset() {
    memset(lbl_804BF0D0, 0, 0x80);
}

// Curve/value loader for SLib_insert_user (reads the insert record from the data stream *pp, by file version).
extern "C" void fn_801C3600(void* self, void** pp, unsigned long version) {
    SLib_insert_user* o = (SLib_insert_user*)self;
    o->flags = fn_8002CCDC(pp, 2, 0, 0);
    fn_800312A4(fn_8002CCDC(pp, 2, 0, 0), &o->curve, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    if (version < 0x1000) return;
    o->f14 = fn_8002CE54(pp, 2, 0);
    o->f18 = fn_8002CE54(pp, 2, 0);
    if (version < 0x1001) return;
    Priv_ReadDOEf32__FPfPPvUcPCc(0, pp, 1, 0);
    fn_8002D720(0, pp, 0x200, 1, 0);
    o->flags &= ~0x02000000UL;
    o->flags &= ~0x04000000UL;
    if (version < 0x1002) {
        // old files: the channel number was stored in the kind field (0x900..0x1000)
        o->chmask &= ~0x1FFUL;
        switch (o->flags & 0xFF00) {
        case 0x900: o->chmask |= 0x01; break;
        case 0xA00: o->chmask |= 0x02; break;
        case 0xB00: o->chmask |= 0x04; break;
        case 0xC00: o->chmask |= 0x08; break;
        case 0xD00: o->chmask |= 0x10; break;
        case 0xE00: o->chmask |= 0x20; break;
        case 0xF00: o->chmask |= 0x40; break;
        case 0x1000: o->chmask |= 0x80; break;
        }
        if (o->chmask & 0x1FF) o->flags = (o->flags & ~0xFF00UL) | 0x100;
    }
    if ((o->chmask & 0x1FF) && (o->flags & 0xFF00) == 0x200)
        o->flags = (o->flags & ~0xFF00UL) | 0x100;
    if (version < 0x1003) return;
    o->chmask = fn_8002CCDC(pp, 2, 0, 0);
    if ((o->flags & 0xFF) == 0x33) {
        o->flags &= ~0x00100000UL;
        o->flags &= ~0x00200000UL;
        o->flags &= ~0x00400000UL;
        o->flags |= 0x00800000UL;
    } else if ((o->flags & 0x00F00000UL) == 0) {
        o->flags |= 0x00800000UL;
    }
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

// ---------------------------------------------------------------- SLib_insert_instance_user

SLib_insert_instance_user::SLib_insert_instance_user(SLib_insert* src) : SLib_insert_instance(src) {
    ins = src;                                    // re-stored after the base ctor (store order of the target)
    state = 0;
    value = 0.0f;
    out = 0.0f;
    flags |= 2;
    flags |= 0x10;
    flags |= 4;
}

extern "C" void fn_801C39B8(void*) {
}

// Notification 0 (start): sample the input value by mode (flags & 0xFF), clamp it to the curve range and
// interpolate; 4 / 2: restart (or Activate(0)) depending on flags; 1 (update): run the state machine.
// NONMATCHING: 99.9% mask / hoisted constant 1 swap registers (r27/r28) in the mode 0x33 loop
void SLib_insert_instance_user::Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul) {
    SLib_insert_user* ins_u = (SLib_insert_user*)ins;
    if (!ins_u->curve) return;
    switch (n) {
    case SLib_insert_instance::NOTIF_0: {
        if (ins_u->GetMode() == 1) {
            value = 0.0f;
        } else if (ins_u->GetMode() == 2) {
            value = PSVECMag(((char*)data) + 0x130);
        } else if (ins_u->GetMode() == 0x33) {
            long idx = 0;
            void* micro = GetNextActiveMicro__4SLibFRl(ul, &idx);
            unsigned long mask = GetOutputFromRouting__4SLibFUl(ul, PF(unsigned long, ((char*)data), 0x19C));
            float mag = 0.0f;
            while (micro) {
                if (mask & (1UL << PF(unsigned long, micro, 4))) {
                    void* orient = pt_GetMicroOrientation__4SLibFl(PF(void*, ((char*)data), 4), PF(long, micro, 4));
                    float vec[3];
                    fn_80010CE0(vec, ((char*)data) + 0xD8, orient);
                    mag = PSVECMag(vec);
                }
                micro = GetNextActiveMicro__4SLibFRl(ul, &idx);
            }
            value = mag;
        } else if (ins_u->GetMode() >= 3 && ins_u->GetMode() <= 0x12) {
            value = ((float*)(((char*)data) + 0x194))[ins_u->GetMode()];
        } else if (ins_u->GetMode() >= 0x13 && ins_u->GetMode() <= 0x32) {
            value = ((float*)(lbl_804BF0D0 - 0x4C))[ins_u->GetMode()];
        }
        float* c = (float*)((SLib_insert_user*)ins)->curve;
        float mn = c[0];
        float mx = c[1];
        if (value < mn) value = mn;
        else if (value > mx) value = mx;
        out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(((SLib_insert_user*)ins)->curve, value);
        unsigned long kind = ((SLib_insert_user*)ins)->flags & 0xFF00UL;
        if (((SLib_insert_user*)ins)->chmask & 0x1FF) {
            unsigned long cnt;
            unsigned long nb = PF(unsigned short, ((char*)data), 0x1E0);
            cnt = 8;
            if (nb < 8) cnt = nb;
            for (unsigned long i = 0; i < cnt; i++) {
                if (((SLib_insert_user*)ins)->chmask & (1UL << i)) {
                    if (kind == 0x100 || kind == 0x300 || kind == 0x400)
                        pt_GetChannelItem__13SLib_instanceFUl(((char*)data), i);
                }
            }
        }
        break;
    }
    case SLib_insert_instance::NOTIF_1:
        break;
    case SLib_insert_instance::NOTIF_4:
        if (ins_u->flags & 0x10000UL) {
            if ((unsigned long)(state - 2) <= 1 || state == 0) state = 1;
        }
        break;
    case SLib_insert_instance::NOTIF_2:
        if (ins_u->flags & 0x20000UL) {
            Activate(0);
        } else if (ins_u->flags & 0x1000000UL) {
            if ((unsigned long)(state - 2) <= 1 || state == 0) state = 1;
        }
        break;
    default:
        return;
    }
    switch (state) {
    case 1: DoRunning((SLib_instance*)data, ul); break;
    case 2: DoFading((SLib_instance*)data); break;
    case 3: ApplyOnInstance((SLib_instance*)data); break;
    }
}

void SLib_insert_instance_user::Activate(unsigned long on) {
    if (on) {
        if ((unsigned long)(state - 2) <= 1 || state == 0) state = 1;
    } else {
        SLib_insert_user* ins_u = (SLib_insert_user*)ins;
        state = 0;
        if (ins_u->flags & 0x00040000UL) {
            value = *(float*)ins_u->curve;
            out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(ins_u->curve, value);
        }
        if (((SLib_insert_user*)ins)->flags & 0x00080000UL) {
            state = 4;
        }
    }
}

void SLib_insert_instance_user::DoRunning(SLib_instance* p, unsigned long ul) {
    char* pc = (char*)p;
    SLib_insert_user* ins_u = (SLib_insert_user*)ins;
    if (ins_u->GetMode() == 1) {
        value += PF(float, PF(char*, pc, 4), 0x9D0);
    } else if (ins_u->GetMode() == 2) {
        value = PSVECMag(pc + 0x130);
    } else if (ins_u->GetMode() == 0x33) {
        Process_Dist(p, ul);
        return;
    } else if (ins_u->GetMode() >= 3 && ins_u->GetMode() <= 0x12) {
        value = ((float*)(pc + 0x194))[ins_u->GetMode()];
    } else if (ins_u->GetMode() >= 0x13 && ins_u->GetMode() <= 0x32) {
        value = ((float*)(lbl_804BF0D0 - 0x4C))[ins_u->GetMode()];
    }
    fn_801C3E94(this, p, value, &out);
    if (state != 0) ApplyOnInstance(p);
}

// Process one value through a curve (hold / wrap / stop / fade / off past either end, flags 0x00F00000).
// Writes *out (the interpolated curve value) and may change the instance state.
// The wrap loops re-read ins->curve for the low bound (volatile read reproduces the reload).
extern "C" void fn_801C3E94(void* self, void* p, float v, float* out) {
    SLib_insert_instance_user* me = (SLib_insert_instance_user*)self;
    SLib_insert_user* ins = (SLib_insert_user*)me->ins;
    float* c = (float*)ins->curve;
    if (v > c[1]) {
        unsigned long fl = ins->flags;
        if (fl & 0x00800000UL) {
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(c, c[1]);
        } else if (fl & 0x00100000UL) {
            while (v > c[1]) v = v - (c[1] - (*(float* volatile*)&ins->curve)[0]);
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(c, v);
        } else if (fl & 0x00200000UL) {
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(c, c[1]);
            me->state = 3;
        } else if (fl & 0x00400000UL) {
            me->state = 2;
        } else {
            me->state = 0;
        }
    } else if (v < c[0]) {
        unsigned long fl = ins->flags;
        if (fl & 0x00800000UL) {
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(c, c[0]);
        } else if (fl & 0x00100000UL) {
            while (v < c[0]) v = v + (c[1] - (*(float* volatile*)&ins->curve)[0]);
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(c, v);
        } else if (fl & 0x00200000UL) {
            *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(c, me->value);
            me->ApplyOnInstance((SLib_instance*)p);
            me->state = 3;
        } else if (fl & 0x00400000UL) {
            me->state = 2;
        } else {
            me->state = 0;
        }
    } else {
        *out = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(c, v);
    }
}

// 1/d with a floor (d < 1e-5 -> 1e5); the double parameter reproduces the frsp of the target.
inline float SLib_SafeInv(double x) { return ((float)x < 0.00001f) ? 100000.0f : 1.0f / (float)x; }

// Distance mode (0x33): weight the curve value of every active micro by 1 / its distance to the source.
// NONMATCHING: 99.3% slib / micro swap registers (r28/r29)
void SLib_insert_instance_user::Process_Dist(SLib_instance* p, unsigned long slib) {
    char* pc = (char*)p;
    void* micro;
    long idx;
    float a;
    float inv;
    float mag = 0.0f;
    float wsum = mag;
    float sum = mag;
    idx = 0;
    a = 0.0f;
    inv = 1.0f;
    if (slib) {
        micro = GetNextActiveMicro__4SLibFRl(slib, &idx);
        unsigned long mask = GetOutputFromRouting__4SLibFUl(slib, PF(unsigned long, pc, 0x19C));
        while (micro) {
            if (mask & (1UL << PF(unsigned long, micro, 4))) {
                void* orient = pt_GetMicroOrientation__4SLibFl(PF(void*, pc, 4), PF(long, micro, 4));
                float vec[3];
                fn_80010CE0(vec, pc + 0xD8, orient);
                mag = PSVECMag(vec);
                fn_801C3E94(this, p, mag, &a);
                inv = SLib_SafeInv(mag);
                SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(micro, inv);
                wsum += a * inv;
                sum += inv;
            }
            micro = GetNextActiveMicro__4SLibFRl(slib, &idx);
        }
        if (sum) out = wsum / sum;
        value = mag;
        ApplyOnInstance(p);
    }
}

// Fade: move out by value * frame time (SLib+0x9D0) until the target level (insert +0x18) is reached.
void SLib_insert_instance_user::DoFading(SLib_instance* p) {
    out = value * PF(float, PF(char*, p, 4), 0x9D0) + out;
    if (value > 0.0f && out >= ((SLib_insert_user*)ins)->f18) {
        out = ((SLib_insert_user*)ins)->f18;
        state = 3;
    } else if (value < 0.0f && out <= ((SLib_insert_user*)ins)->f18) {
        out = ((SLib_insert_user*)ins)->f18;
        state = 3;
    }
    ApplyOnInstance(p);
}

inline unsigned long SLib_MinU(unsigned long a, unsigned long b) { return (a < b) ? a : b; }

// Apply the current curve output to the sound instance: per channel (mask +0x08 bits 0..8) or globally,
// by kind (flags & 0xFF00): 0x100 volume, 0x200 pitch scale, 0x300 pan, 0x400 surround pan,
// 0x500..0x800 extra volumes, 0x1100 low-pass cutoff (min with the current one, clamped to 50..20000).
void SLib_insert_instance_user::ApplyOnInstance(SLib_instance* p) {
    char* pc = (char*)p;
    unsigned long cnt;
    unsigned long kind = ((SLib_insert_user*)ins)->flags & 0xFF00UL;
    if (kind == 0x1100) PF(unsigned long, pc, 0x8) |= 0x100UL;
    if (((SLib_insert_user*)ins)->chmask & 0x1FF) {
        unsigned long n = PF(unsigned short, pc, 0x1E0);
        cnt = 8;
        if (n < 8) cnt = n;
        for (unsigned long i = 0; i < cnt; i++) {
            if (((SLib_insert_user*)ins)->chmask & (1UL << i)) {
                switch (kind) {
                case 0x100: SetChannelVolume__13SLib_instanceFUll(p, i, (long)(100.0f * out + 0.5f)); break;
                case 0x300: SetChannelPan__13SLib_instanceFUlf(p, i, out); break;
                case 0x400: SetChannelSPan__13SLib_instanceFUlf(p, i, out); break;
                }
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
            if (cur) {
                PF(unsigned long, pc, 0x7C) = SLib_MinU(cur, (long)(0.5f + out));
            } else {
                PF(long, pc, 0x7C) = (long)(0.5f + out);
            }
            long v = PF(long, pc, 0x7C);
            long m = (v - 0x32) >> 31;
            v = (0x32 & m) | (v & ~m);
            m = (0x4E20 - v) >> 31;
            v = (0x4E20 & m) | (v & ~m);
            PF(long, pc, 0x7C) = v;
            break;
        }
        }
    }
}

SLib_insert_instance_user::~SLib_insert_instance_user() {}
