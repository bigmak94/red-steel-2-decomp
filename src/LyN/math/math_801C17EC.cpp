// SLib insert (sound automation) fadeout / pan / lfe objects, engine 0x801C17EC-0x801C31DC (packet D0273).
// fadeout (0x18 bytes): vptr +0x00, u16 type +0x04 (2), u16 +0x06 (0x19), u32 +0x0C, float/u32 +0x10,
//   MTH_tt_Curve* +0x14.
// pan (0x138 bytes): vptr +0x00, u16 +0x04 (0x1004), u16 +0x06 (5), u32 flags +0x0C, 0x10..0x4F and 0x50..0x6F
//   arrays (8 floats each, stride 0x20 for the first block), 0x70/0x74 floats, 0x78..0x97 words, eight 5-word
//   entries at 0x98 (stride 0x14, default -10000).
// lfe: vptr +0x00, u16 +0x06 (1), floats +0x0C (1.0), +0x10, +0x14.
// instance objects: vptr +0x00, flags +0x04, SLib_insert* +0x08.
// Virtual slot 4 (+0x10) of an insert is CopyFrom, used by po_Duplicate.
#include "LyN/lyn.h"

#define LYN_F(p, off) (*(float*)((char*)(p) + (off)))
#define LYN_W(p, off) (*(unsigned long*)((char*)(p) + (off)))

extern char lbl_804A807C[0x480];                 // engine heap (K3D heap manager)
extern char lbl_8044F538[];                      // vtable SLib_insert_instance_fadeout (ctor fn_801C1AF8)
extern char lbl_8044F54C[];                      // vtable SLib_insert_fadeout
extern char lbl_8044F568[];                      // vtable SLib_insert_instance_pan
extern char lbl_8044F57C[];                      // vtable SLib_insert_pan
extern char lbl_8044F5AC[];                      // vtable SLib_insert_lfe
extern void* lbl_8054DD80;                       // curve load context
extern float lbl_8054F060;                       // 0.0f
extern float lbl_8054F078;                       // 1.0f
extern float lbl_8054F080;                       // -1.0f
extern float lbl_8054F0DC;                       // 0.5f
extern float lbl_8054F258;                       // 100.0f
extern float lbl_8054F278;                       // lfe default (+0x14)
extern float lbl_8054FC80;                       // lfe default (+0x10)

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* info);
extern "C" char* fn_802CC540(long kind);
extern "C" void fn_801BDF08(void* self);
extern "C" unsigned long fn_8002CCDC(void* pp, long a, long b, long c);
extern "C" long fn_8002CD98(void* pp, long a, long b);
extern "C" float fn_8002CE54(void* pp, long a, long b);
extern "C" void fn_800312A4(unsigned long id, void* dst, void* cb, void* ctx, long flags);
extern "C" void MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref(void* ref);
extern "C" void MTH_CurveDestroyFile__FP12MTH_tt_Curve(void* curve);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" float MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(void* curve, float t);
extern "C" unsigned long fn_801D3548(void* curve, long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* GetGroupInsert__4SLibFUll(void* slib, unsigned long id, long kind);
extern "C" void SetChannelPan__13SLib_instanceFUlf(void* p, unsigned long ch, float v);
extern "C" void SetChannelSPan__13SLib_instanceFUlf(void* p, unsigned long ch, float v);
extern "C" char* pt_GetChannelItem__13SLib_instanceFUl(void* p, unsigned long ch);
extern "C" void* fn_801C1C2C(char* self);
extern "C" void OnCreate__24SLib_insert_instance_panFP17SLib_set_instanceP4SLib(char* self, char* set, void* slib);
extern "C" void fn_801C2488(char* self, char* set, void* slib);
extern "C" void CalcMinMax__24SLib_insert_instance_panFP4SLibUl(char* self, void* slib, unsigned long ul);
template <class T> T SLib_Blend(T a, T b, float f);
extern "C" unsigned long GetOutputFromRouting__4SLibFUl(void* slib, unsigned long mask);
extern "C" void* GetNextActiveMicro__4SLibFRl(void* slib, long* idx);
extern "C" void ProcessPan__24SLib_insert_instance_panFP17SLib_set_instanceP13SLib_tt_MicroPf(char* self, char* set, char* micro, float* out);
extern "C" void SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(void* micro, float& f);
extern "C" float* pt_GetMicroOrientation__4SLibFl(void* slib, long ch);
extern "C" float PSVECMag(const float* v);
extern "C" void fn_80015FD4(float* dst, const float* src, float scale);
extern "C" void CalcOffset__17SLib_set_instanceFP14MTH_tt_Vector3lUl(void* self, float* out, long idx, unsigned long flags);
extern "C" void* pt_GetMicroOwner__4SLibFl(void* slib, long ch);
struct SLib_insert_instance_pan_;
struct SLib_set_instance_;
extern "C" float f_CalcPan__24SLib_insert_instance_panFPfPfP13SLib_tt_MicroP17SLib_set_instancePC14MTH_tt_Vector3Ul(SLib_insert_instance_pan_* self, float* a, float* out, char* micro, SLib_set_instance_* set, const void* vec, unsigned long ul);
template <class T> void SLib_Clamp(T& v, T lo, T hi);

// Vtable view of the insert objects: CopyFrom is virtual index 2 (vptr +0x10, after the 8-byte header).
class SLib_insert_dup_base {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void CopyFrom(void* src);
    virtual void Slot3();
};

// ---- 0x801C17EC: deleting-dtor style helper, flag > 0 frees
extern "C" void* fn_801C17EC(char* self, short flag) {
    if (self != 0 && flag > 0) {
        fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x801C183C: SLib_insert_fadeout::SLib_insert_fadeout()
extern "C" void* __ct__19SLib_insert_fadeoutFv(char* self) {
    fn_801BDF08(self);
    *(void**)self = (void*)lbl_8044F54C;
    LYN_W(self, 0x0C) = 0;
    LYN_W(self, 0x10) = 0;
    *(short*)(self + 0x06) = 0x19;
    *(short*)(self + 0x04) = 2;
    LYN_W(self, 0x14) = 0;
    return self;
}

// ---- 0x801C1898: SLib_insert_fadeout::~SLib_insert_fadeout(), flag > 0 frees
extern "C" void* __dt__19SLib_insert_fadeoutFv(char* self, short flag) {
    if (self != 0) {
        void* curve = *(void**)(self + 0x14);
        *(void**)self = (void*)lbl_8044F54C;
        if (curve != 0) {
            MTH_CurveDestroyFile__FP12MTH_tt_Curve(curve);
        }
        *(void**)(self + 0x14) = 0;
        if (flag > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// ---- 0x801C1914: SLib_insert_fadeout::u_GetRAMSize(unsigned long) const
extern "C" unsigned long u_GetRAMSize__19SLib_insert_fadeoutCFUl(char* self, unsigned long n) {
    unsigned long r = 0x18;
    if (n != 0) {
        void* curve = *(void**)(self + 0x14);
        if (curve != 0) {
            r = fn_801D3548(curve, 1) + 0x18;
        }
    }
    return r;
}

// ---- 0x801C1958: SLib_insert_fadeout::po_Duplicate()
// NONMATCHING: 94.5% heap base reloaded for the info lookup instead of CSE with the alloc call
extern "C" void* po_Duplicate__19SLib_insert_fadeoutFv(char* self) {
    void* p = fn_802CC540(0);
    unsigned long k;
    if (p != 0) {
        k = *(unsigned long*)((char*)p + *(unsigned long*)((char*)lbl_804A807C + 0x388) * 4);
    } else {
        k = 0;
    }
    void* info = *(void**)((char*)lbl_804A807C + k * 0x2C + 0x3C);
    void* obj = fn_800400DC(lbl_804A807C, 0x18, info);
    if (obj != 0) {
        obj = __ct__19SLib_insert_fadeoutFv((char*)obj);
    }
    ((SLib_insert_dup_base*)obj)->CopyFrom(self);
    return obj;
}

// ---- 0x801C19F4: SLib_insert_fadeout::Copy(SLib_insert*)
extern "C" void Copy__19SLib_insert_fadeoutFP11SLib_insert(char* self, char* src) {
    LYN_W(self, 0x0C) = LYN_W(src, 0x0C);
    void* old = *(void**)(self + 0x14);
    LYN_W(self, 0x10) = LYN_W(src, 0x10);
    if (old != 0) {
        MTH_CurveDestroyFile__FP12MTH_tt_Curve(old);
    }
    void* curve = *(void**)(src + 0x14);
    *(void**)(self + 0x14) = curve;
    if (curve != 0) {
        LOA_AddRefToAddress__FPvl(curve, 1);
    }
}

// ---- 0x801C1A5C: fadeout instance load from the stream (named as the instance ctor in the symbol table)
extern "C" void __ct__28SLib_insert_instance_fadeoutFP11SLib_insert(char* self, unsigned char** pp, unsigned long n) {
    LYN_W(self, 0x0C) = fn_8002CCDC(pp, 2, 0, 0);
    if (n >= 1) {
        LYN_W(self, 0x10) = fn_8002CCDC(pp, 2, 0, 0);
        unsigned long id = fn_8002CCDC(pp, 2, 0, 0);
        if (id != 0) {
            fn_800312A4(id, self + 0x14, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        }
    }
}

// ---- 0x801C1AF8: instance ctor (vtable lbl_8044F538), owner at +0x08, flags 3
// Flags are written through a struct member (|= on the member keeps the li/ori sequence; a local folds it).
struct SLib_insert_instance_ { void* vt; unsigned long flags; char* ins; };
extern "C" void* fn_801C1AF8(char* self, char* owner) {
    SLib_insert_instance_* s = (SLib_insert_instance_*)self;
    s->flags = 0;
    s->flags |= 1;
    s->ins = owner;
    s->vt = (void*)lbl_8044F538;
    s->flags |= 2;
    return self;
}

// ---- 0x801C1B1C: fadeout instance Notify(kind, ctx, ul). kind 0 = reset and add level, kind 1 = tick
// NONMATCHING: 95.6% branch order of the kind switch
extern "C" void fn_801C1B1C(char* self, long kind, char* ctx, unsigned long ul) {
    switch (kind) {
    case 0:
        LYN_W(ctx, 0x48) = 0;
        LYN_W(ctx, 0x80) = LYN_W(ctx, 0x80) + LYN_W(*(char**)(self + 0x08), 0x0C);
        break;
    case 1: {
        char* ins = *(char**)(self + 0x08);
        if (LYN_W(ins, 0x10) & 1) {
            long v = 0;
            void* curve = *(void**)(ins + 0x14);
            if (curve != 0) {
                float t = *(float*)((char*)curve + 4);
                float f = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, t);
                v = (long)(lbl_8054F258 * f + lbl_8054F0DC);
            }
            LYN_W(ctx, 0x80) = LYN_W(ctx, 0x80) + v;
        } else {
            LYN_W(ctx, 0x80) = LYN_W(ctx, 0x80) + LYN_W(ins, 0x0C);
        }
        break;
    }
    }
}

// ---- 0x801C1BDC: SLib_insert_instance_fadeout::~SLib_insert_instance_fadeout(), flag > 0 frees
extern "C" void* __dt__28SLib_insert_instance_fadeoutFv(char* self, short flag) {
    if (self != 0 && flag > 0) {
        fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x801C1C2C: SLib_insert_pan::SLib_insert_pan()
// NONMATCHING: 98.9% loop register choice and block layout
extern "C" void* fn_801C1C2C(char* self) {
    fn_801BDF08(self);
    *(void**)self = (void*)lbl_8044F57C;
    *(short*)(self + 0x06) = 5;
    *(short*)(self + 0x04) = 0x1004;
    LYN_W(self, 0x0C) = 0;
    memset(self + 0x10, 0, 0x40);
    memset(self + 0x50, 0, 8);
    memset(self + 0x58, 0, 8);
    memset(self + 0x60, 0, 8);
    memset(self + 0x68, 0, 8);
    float one = lbl_8054F078;
    float m1 = lbl_8054F080;
    float zero = lbl_8054F060;
    LYN_F(self, 0x70) = zero;
    LYN_F(self, 0x74) = one;
    LYN_F(self, 0x54) = one;
    LYN_F(self, 0x50) = one;
    LYN_F(self, 0x5C) = m1;
    LYN_F(self, 0x58) = m1;
    LYN_F(self, 0x64) = one;
    LYN_F(self, 0x60) = one;
    memset(self + 0x78, 0, 0x20);
    for (long i = 0; i < 8; i++) {
        char* e = self + i * 0x14;
        for (long k = 0; k < 5; k++) {
            *(unsigned long*)(e + 0x98 + k * 4) = (unsigned long)-10000;
        }
    }
    return self;
}

// ---- 0x801C1D48: SLib_insert_pan::u_GetRAMSize(unsigned long) const
extern "C" unsigned long fn_801C1D48(char* self, unsigned long n) {
    return 0x138;
}

// ---- 0x801C1D50: SLib_insert_pan::Load(unsigned char**, unsigned long) (size selects the stream format)
struct SLib_insert_pan_ {
    void* vt;
    unsigned short type;              // 0x04
    unsigned short kind;              // 0x06
    char pad08[4];
    unsigned long flags;              // 0x0C
    float vol[2][8];                  // 0x10 per side, per channel
    float v50[2];                     // 0x50
    float v58[2];                     // 0x58
    float v60[2];                     // 0x60
    float v68[2];                     // 0x68
    float f70;                        // 0x70
    float f74;                        // 0x74
    unsigned long chFlags[8];         // 0x78
    long rev[8][5];                   // 0x98 (default -10000)
};
extern "C" void fn_801C1D50(char* self_, unsigned char** pp, unsigned long n) {
    SLib_insert_pan_* self = (SLib_insert_pan_*)self_;
    unsigned long i;
    unsigned long j;
    unsigned long k;
    unsigned long cnt;
    if (n < 0x1000) {
        self->flags = fn_8002CCDC(pp, 2, 0, 0) & ~0x40000UL;
        for (i = 0; i < 2; i++) {
            self->vol[i][0] = fn_8002CE54(pp, 2, 0);
            self->v50[i] = fn_8002CE54(pp, 2, 0);
            self->v60[i] = fn_8002CE54(pp, 2, 0);
            self->v58[i] = -self->v60[i];
            self->v68[i] = fn_8002CE54(pp, 2, 0);
        }
        self->f70 = fn_8002CE54(pp, 2, 0);
        self->f74 = fn_8002CE54(pp, 2, 0);
        return;
    }
    self->flags = fn_8002CCDC(pp, 2, 0, 0);
    self->flags &= ~0x10000UL;
    self->flags &= ~0x20000UL;
    self->flags &= ~0x80000UL;
    if (n < 0x1004) {
        cnt = fn_8002CCDC(pp, 2, 0, 0);
    } else {
        cnt = 8;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < cnt; j++) {
            self->vol[i][j] = fn_8002CE54(pp, 2, 0);
        }
        self->v50[i] = fn_8002CE54(pp, 2, 0);
        self->v58[i] = fn_8002CE54(pp, 2, 0);
        self->v60[i] = fn_8002CE54(pp, 2, 0);
        self->v68[i] = fn_8002CE54(pp, 2, 0);
    }
    self->f70 = fn_8002CE54(pp, 2, 0);
    self->f74 = fn_8002CE54(pp, 2, 0);
    if (n < 0x1001) return;
    if (n < 0x1004) fn_8002CCDC(pp, 2, 0, 0);
    for (i = 0; i < cnt; i++) {
        self->chFlags[i] = fn_8002CCDC(pp, 2, 0, 0);
        self->flags |= self->chFlags[i] & 0x10000UL;
        self->flags |= self->chFlags[i] & 0x20000UL;
        self->flags |= self->chFlags[i] & 0x80000UL;
    }
    if (n < 0x1002) return;
    if (n == 0x1002) {
        for (j = 0; j < cnt; j++) {
            for (i = 0; i < 7; i++) {
                fn_8002CD98(pp, 2, 0);
            }
            for (i = 0; i < 5; i++) {
                self->rev[j][i] = fn_8002CD98(pp, 2, 0);
                if (self->rev[j][i] != -10000) {
                    self->flags |= 0x40000UL;
                    self->chFlags[j] |= 0x40000UL;
                }
            }
        }
    }
    if (n < 0x1003) return;
    for (k = 0; k < cnt; k++) {
        for (i = 0; i < 5; i++) {
            self->rev[k][i] = fn_8002CD98(pp, 2, 0);
            if (self->rev[k][i] != -10000) {
                self->flags |= 0x40000UL;
                self->chFlags[k] |= 0x40000UL;
            }
        }
    }
}

// ---- 0x801C2140: SLib_insert_pan::po_Duplicate()
// NONMATCHING: 94.5% heap base reloaded for the info lookup instead of CSE with the alloc call
extern "C" void* po_Duplicate__15SLib_insert_panFv(char* self) {
    void* p = fn_802CC540(0);
    unsigned long k;
    if (p != 0) {
        k = *(unsigned long*)((char*)p + *(unsigned long*)((char*)lbl_804A807C + 0x388) * 4);
    } else {
        k = 0;
    }
    void* info = *(void**)((char*)lbl_804A807C + k * 0x2C + 0x3C);
    void* obj = fn_800400DC(lbl_804A807C, 0x138, info);
    if (obj != 0) {
        obj = fn_801C1C2C((char*)obj);
    }
    ((SLib_insert_dup_base*)obj)->CopyFrom(self);
    return obj;
}

// ---- 0x801C21DC: SLib_insert_pan::Copy(SLib_insert*)
// NONMATCHING: 96.9% pointer and loop scheduling differ
extern "C" void fn_801C21DC(char* self, char* src) {
    LYN_W(self, 0x0C) = LYN_W(src, 0x0C);
    for (long i = 0; i < 2; i++) {
        char* sp = src + i * 0x20;
        char* dp = self + i * 0x20;
        for (long j = 0; j < 8; j++) {
            char* a = sp + j * 4;
            char* b = dp + j * 4;
            LYN_F(b, 0x10) = LYN_F(a, 0x10);
        }
        char* s2 = src + i * 4;
        char* d2 = self + i * 4;
        LYN_F(d2, 0x50) = LYN_F(s2, 0x50);
        LYN_F(d2, 0x58) = LYN_F(s2, 0x58);
        LYN_F(d2, 0x60) = LYN_F(s2, 0x60);
        LYN_F(d2, 0x68) = LYN_F(s2, 0x68);
    }
    LYN_F(self, 0x70) = LYN_F(src, 0x70);
    LYN_F(self, 0x74) = LYN_F(src, 0x74);
    for (long j = 0; j < 8; j++) {
        char* a = src + j * 4;
        char* b = self + j * 4;
        LYN_W(b, 0x78) = LYN_W(a, 0x78);
    }
    for (long i = 0; i < 8; i++) {
        char* se = src + i * 0x14;
        char* de = self + i * 0x14;
        for (long k = 0; k < 5; k++) {
            char* a = se + k * 4;
            char* b = de + k * 4;
            LYN_W(b, 0x98) = LYN_W(a, 0x98);
        }
    }
}

// ---- 0x801C22D4: SLib_insert_instance_pan::SLib_insert_instance_pan(SLib_insert*)
extern "C" void* __ct__24SLib_insert_instance_panFP11SLib_insert(char* self, char* ins) {
    SLib_insert_instance_* s = (SLib_insert_instance_*)self;
    s->flags = 1;
    s->flags |= 2;
    s->ins = ins;
    s->vt = (void*)lbl_8044F568;
    s->flags |= 8;
    return self;
}

// ---- 0x801C22F8: SLib_insert_instance_pan::Notify(te_Notification, void*, unsigned long)
extern "C" void Notify__24SLib_insert_instance_panFQ220SLib_insert_instance15te_NotificationPvUl(char* self, long n, char* data, unsigned long ul) {
    switch (n) {
    case 0:
        OnCreate__24SLib_insert_instance_panFP17SLib_set_instanceP4SLib(self, data, (void*)ul);
        break;
    case 1:
        fn_801C2488(self, data, (void*)ul);
        break;
    }
}

// ---- 0x801C2328: SLib_insert_instance_pan::OnCreate(SLib_set_instance*, SLib*)
// NONMATCHING: 98.7% register allocation of the count and loop index
extern "C" void OnCreate__24SLib_insert_instance_panFP17SLib_set_instanceP4SLib(char* self, char* set, void* slib) {
    unsigned long count = *(unsigned short*)(set + 0x1E0);
    memset(self + 0x0C, 0, 0x40);
    float a = LYN_F(self, 0x0C);
    float one = lbl_8054F078;
    LYN_F(set, 0xA8) = a;
    LYN_F(set, 0xAC) = one;
    LYN_F(set, 0xB0) = LYN_F(self, 0x2C);
    LYN_F(set, 0xB4) = one;
    char* ins = *(char**)(self + 0x08);
    if (LYN_W(ins, 0x0C) & 0x10000) {
        CalcMinMax__24SLib_insert_instance_panFP4SLibUl(self, *(void**)(set + 0x04), LYN_W(set, 0x19C));
    }
    if (count > 1) {
        for (unsigned long i = 0, off = 0; i < count; i++, off += 4) {
            SetChannelPan__13SLib_instanceFUlf(set, i, lbl_8054F060);
            SetChannelSPan__13SLib_instanceFUlf(set, i, lbl_8054F060);
            char* in2 = *(char**)(self + 0x08);
            if (LYN_W(in2, 0x78 + off) & 0x40000) {
                char* ch = pt_GetChannelItem__13SLib_instanceFUl(set, i);
                for (long k = 0; k < 5; k++) {
                    LYN_W(ch, 0x30 + k * 4) = 0;
                }
                LYN_W(ch, 0x04) = LYN_W(ch, 0x04) | 8;
            }
        }
    } else {
        char* in2 = *(char**)(self + 0x08);
        if (LYN_W(in2, 0x0C) & 0x40000) {
            LYN_W(set, 0x08) = LYN_W(set, 0x08) | 0x2000;
            for (long k = 0; k < 5; k++) {
                LYN_W(set, 0x48 + k * 4) = 0;
            }
        }
    }
}

// ---- 0x801C2488: SLib_insert_instance_pan::OnUpdateCurrData(SLib_set_instance*, SLib*)
struct SLib_insert_instance_pan_ {
    void* vt;
    unsigned long flags;              // 0x04
    SLib_insert_pan_* ins;            // 0x08
    float pan[2][8];                  // 0x0C current pan per side, per channel
    float range[2];                   // 0x4C
    float center[2];                  // 0x54
    float gain[2];                    // 0x5C
};
struct SLib_channel_item_ {           // 0xB8 bytes, SLib_set_instance+0x224
    unsigned long idx;                // 0x00
    unsigned long flags;              // 0x04
    char pad08[0x10];
    float pan0;                       // 0x18
    float pan0w;                      // 0x1C
    char pad20[8];
    float pan1;                       // 0x28
    float pan1w;                      // 0x2C
    long rev30[5];                    // 0x30
    long rev44[5];                    // 0x44
    char pad58[0x30];
    float pos[3];                     // 0x88
    char pad94[0x24];
};
struct SLib_set_instance_ {
    char pad00[4];
    void* slib;                       // 0x04
    unsigned long flags;              // 0x08
    char pad0C[0x3C];
    long rev48[5];                    // 0x48
    char pad5C[0x24];
    long rev80[5];                    // 0x80
    char pad94[0x14];
    float panA8;                      // 0xA8
    float panAC;                      // 0xAC
    float panB0;                      // 0xB0
    float panB4;                      // 0xB4
    char padB8[0x20];
    float pos[3];                     // 0xD8
    char padE4[0xB8];
    unsigned long routing;            // 0x19C
    char pad1A0[0x40];
    unsigned short count;             // 0x1E0
    char pad1E2[0x3E];
    unsigned long nChan;              // 0x220
    SLib_channel_item_* chan;         // 0x224
};
extern "C" void fn_801C2488(char* self_, char* set_, void* slib) {
    SLib_insert_instance_pan_* self = (SLib_insert_instance_pan_*)self_;
    SLib_set_instance_* set = (SLib_set_instance_*)set_;
    unsigned long count = set->count;
    if (self->ins->flags & 0x10000) {
        CalcMinMax__24SLib_insert_instance_panFP4SLibUl(self_, set->slib, set->routing);
    }
    float total = 0.0f;
    float cur[8];
    float weight[8];
    float sum[2][8];
    memset(weight, 0, sizeof(weight));
    memset(sum, 0, sizeof(sum));
    unsigned long routed = GetOutputFromRouting__4SLibFUl(slib, set->routing);
    long idx = 0;
    char* micro;
    unsigned long i;
    long none = 1;
    for (micro = (char*)GetNextActiveMicro__4SLibFRl(slib, &idx); micro != 0; micro = (char*)GetNextActiveMicro__4SLibFRl(slib, &idx)) {
        if (routed & (1 << LYN_W(micro, 0x04))) {
            none = 0;
            memset(cur, 0, sizeof(cur));
            ProcessPan__24SLib_insert_instance_panFP17SLib_set_instanceP13SLib_tt_MicroPf(self_, set_, micro, cur);
            for (i = 0; i < count; i++) {
                SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(micro, cur[i]);
                total += cur[i];
                sum[0][i] += self->pan[0][i] * cur[i];
                sum[1][i] += self->pan[1][i] * cur[i];
                weight[i] += cur[i];
            }
        }
    }
    if (!none && total) {
        for (i = 0; i < count; i++) {
            self->pan[0][i] = sum[0][i] / weight[i];
            self->pan[1][i] = sum[1][i] / weight[i];
        }
        set->panA8 = self->pan[0][0];
        set->panB0 = self->pan[1][0];
        set->panAC = 1.0f;
        set->panB4 = 1.0f;
        if (set->chan != 0) {
            for (i = 0; i < count; i++) {
                set->chan[i].pan0 = self->pan[0][i];
                set->chan[i].pan0w = 1.0f;
                set->chan[i].flags |= 1;
                set->chan[i].pan1 = self->pan[1][i];
                set->chan[i].pan1w = 1.0f;
                set->chan[i].flags |= 2;
                if (!set->chan[i].pan0 && !set->chan[i].pan1) {
                    unsigned long w = self->ins->chFlags[i] & 0xFFFF0000UL;
                    if (!(w & 0x20000UL) && !(w & 0x10000UL)) {
                        set->chan[i].flags |= 0x10;
                    }
                }
            }
        } else if ((self->ins->flags & 0x30000UL) == 0) {
            set->flags |= 0x80000UL;
        }
    }
    if (count > 1) {
        for (unsigned long j = 0; j < count; j++) {
            if (self->ins->chFlags[j] & 0x40000UL) {
                SLib_channel_item_* ch = (SLib_channel_item_*)pt_GetChannelItem__13SLib_instanceFUl(set_, j);
                for (long k = 0; k < 5; k++) {
                    ch->rev44[k] += self->ins->rev[j][k];
                }
                ch->flags |= 8;
            }
        }
    } else if (self->ins->flags & 0x40000UL) {
        for (long k = 0; k < 5; k++) {
            set->rev80[k] += self->ins->rev[0][k];
        }
    }
}

// ---- 0x801C2874: SLib_insert_instance_pan::ProcessPan(SLib_set_instance*, SLib_tt_Micro*, float*)
// NONMATCHING: 99.6% logic verified; only scratch registers of the flag switch differ (ins/fl in r6/r3 vs r5/r6)
extern "C" void ProcessPan__24SLib_insert_instance_panFP17SLib_set_instanceP13SLib_tt_MicroPf(char* self_, char* set_, char* micro, float* out) {
    SLib_insert_instance_pan_* self = (SLib_insert_instance_pan_*)self_;
    SLib_set_instance_* set = (SLib_set_instance_*)set_;
    unsigned long count = set->count;
    long ok = (self->ins->flags & 0x10000UL) != 0;
    if (ok) {
        float* orient = pt_GetMicroOrientation__4SLibFl(set->slib, LYN_W(micro, 0x04));
        void* owner = pt_GetMicroOwner__4SLibFl(set->slib, LYN_W(micro, 0x04));
        if (orient == 0 || owner == 0) {
            ok = 0;
        }
    }
    if (ok) {
        float pan[2];
        float dist[8];
        float chanPan[8][2];
        unsigned long i;
        unsigned long j;
        dist[0] = f_CalcPan__24SLib_insert_instance_panFPfPfP13SLib_tt_MicroP17SLib_set_instancePC14MTH_tt_Vector3Ul(
            self, pan, out, micro, set, set->pos, 0xFFFFFFFFUL);
        for (i = 0; i < count; i++) {
            out[i] = out[0];
            dist[i] = dist[0];
            chanPan[i][0] = pan[0];
            chanPan[i][1] = pan[1];
        }
        unsigned long all = 0;
        for (j = 0; j < set->nChan; j++) {
            all |= set->chan[j].flags;
        }
        if (all & 0x20UL) {
            for (j = 0; j < set->nChan; j++) {
                SLib_channel_item_* ch = &set->chan[j];
                unsigned long idx = ch->idx;
                if ((ch->flags & 0x20UL) && (self->ins->chFlags[idx] & 0x10000UL)) {
                    dist[idx] = f_CalcPan__24SLib_insert_instance_panFPfPfP13SLib_tt_MicroP17SLib_set_instancePC14MTH_tt_Vector3Ul(
                        self, chanPan[idx], &out[idx], micro, set, ch->pos, idx);
                }
            }
        }
        for (i = 0; i < count; i++) {
            for (j = 0; j < 2; j++) {
                unsigned long fl = self->ins->chFlags[i] & 0xFFFF0000UL;
                switch (fl & 0x30000UL) {
                case 0x20000UL:
                    self->pan[j][i] = self->ins->vol[j][i];
                    break;
                case 0x10000UL:
                    self->pan[j][i] = chanPan[i][j];
                    break;
                case 0x30000UL:
                    if (dist[i] <= self->ins->f70) {
                        dist[i] = 1.0f;
                    } else if (dist[i] <= self->ins->f74) {
                        dist[i] = 1.0f + (self->ins->f70 - dist[i]) / (self->ins->f74 - self->ins->f70);
                    } else {
                        dist[i] = 0.0f;
                    }
                    if (fl & 0x80000UL) {
                        dist[i] = 1.0f - dist[i];
                    }
                    self->pan[j][i] = SLib_Blend<float>(chanPan[i][j], self->ins->vol[j][i], dist[i]);
                    self->pan[j][i] = SLib_Blend<float>(chanPan[i][j], self->pan[j][i], self->ins->v68[j]);
                    SLib_Clamp<float>(self->pan[j][i], -1.0f, 1.0f);
                    break;
                default:
                    self->pan[j][i] = 0.0f;
                    break;
                }
            }
        }
    } else {
        for (unsigned long i = 0; i < count; i++) {
            out[i] = 100000.0f;
            for (unsigned long j = 0; j < 2; j++) {
                if (self->ins->chFlags[i] & 0x20000UL) {
                    self->pan[j][i] = self->ins->vol[j][i];
                } else {
                    self->pan[j][i] = 0.0f;
                }
            }
        }
    }
}

struct SLib_tt_Micro_ { char pad00[4]; long ch; char pad08[4]; float lo[2]; float hi[2]; };
// ---- 0x801C2C58: SLib_insert_instance_pan::f_CalcPan(float*, float*, SLib_tt_Micro*, SLib_set_instance*, const MTH_tt_Vector3*, unsigned long)
// pan[k] (k = 0 left/right, 1 front/back) = dot(normalized micro->emitter direction, normalized owner axis k), mapped
// through the micro's dead zone lo[k] / full range hi[k], scaled by SLib+0x9E4 and gain[k], clamped to [-1, 1] and
// remapped with range/center. *inv = 1/distance (100000 when the emitter sits on the micro). Returns the distance.
// SLib_tt_Micro: +0x04 channel, +0x0C lo[2], +0x14 hi[2].
// NONMATCHING: 98.5% logic verified; only callee-saved GPR assignment differs (&d/&pos in r26/r25, inv/vec/ul/owner r24-r21)
extern "C" float f_CalcPan__24SLib_insert_instance_panFPfPfP13SLib_tt_MicroP17SLib_set_instancePC14MTH_tt_Vector3Ul(SLib_insert_instance_pan_* self, float* a, float* inv, char* micro, SLib_set_instance_* set, const void* vec, unsigned long ul) {
    register float three;
    register float half;
    float off[3];
    float pos[3];
    float d[3];
    float* orient = pt_GetMicroOrientation__4SLibFl(set->slib, LYN_W(micro, 0x04));
    char* owner = (char*)pt_GetMicroOwner__4SLibFl(set->slib, LYN_W(micro, 0x04));
    CalcOffset__17SLib_set_instanceFP14MTH_tt_Vector3lUl(set, off, LYN_W(micro, 0x04), ul);
    register float* pd = d;
    register float* pp = pos;
    {
        register float* po = off;
        register const void* pv = vec;
        register float* pm = orient;
        register float bz, bxy, az, axy;
        asm {
            psq_l axy, 0(po), 0, 0
            psq_l bxy, 0(pv), 0, 0
            psq_l az, 8(po), 1, 0
            psq_l bz, 8(pv), 1, 0
            ps_add bxy, axy, bxy
            ps_add bz, az, bz
            psq_st bxy, 0(pp), 0, 0
            psq_st bz, 8(pp), 1, 0
            psq_l az, 0(pm), 0, 0
            ps_sub bxy, bxy, az
            psq_st bxy, 0(pd), 0, 0
            psq_l bxy, 8(pm), 1, 0
            ps_sub bz, bz, bxy
            psq_st bz, 8(pd), 1, 0
        }
    }
    float len = PSVECMag(pd);
    if (len < 1e-5f) {
        *inv = 100000.0f;
        len = 0.0f;
        for (unsigned long i = 0; i < 2; i++) {
            a[i] = len;
        }
    } else {
    *inv = 1.0f / len;
    fn_80015FD4(pd, pd, *inv);
    for (unsigned long k = 0; k < 2; k++) {
        register char* src = k ? owner + 0x10 : owner;
        register float sq;
        register float xy;
        asm {
            psq_l sq, 0(src), 0, 0
            psq_st sq, 0(pp), 0, 0
            ps_mul xy, sq, sq
            psq_l sq, 8(src), 1, 0
            psq_st sq, 8(pp), 1, 0
        }
        asm {
            lfs sq, 8(pp)
            ps_madd sq, sq, sq, xy
            ps_sum0 sq, sq, xy, xy
        }
        if (0.0f != sq) {
            half = 0.5f;
            three = 3.0f;
            register float r;
            register float t;
            asm {
                frsqrte r, sq
                fmuls t, r, r
                fmuls r, r, half
                fnmsubs t, t, sq, three
                fmuls r, t, r
            }
            fn_80015FD4(pp, pp, r);
        } else {
            pos[2] = 0.0f;
            pos[1] = 0.0f;
            pos[0] = 0.0f;
        }
        register float dot;
        register float yz;
        register float dx;
        asm {
            psq_l yz, 4(pd), 0, 0
            psq_l dot, 4(pp), 0, 0
            psq_l dx, 0(pd), 0, 0
            ps_mul yz, yz, dot
            psq_l dot, 0(pp), 0, 0
            ps_madd dot, dx, dot, yz
            ps_sum0 dot, dot, yz, yz
        }
        a[k] = dot;
        float x = a[k];
        float hi;
        float lo = ((SLib_tt_Micro_*)micro)->lo[k];
        if (__fabs(x) <= lo) {
            a[k] = 0.0f;
        } else if (x >= (hi = ((SLib_tt_Micro_*)micro)->hi[k])) {
            a[k] = 1.0f;
        } else if (x <= -hi) {
            a[k] = -1.0f;
        } else if (x > lo) {
            a[k] = (x - lo) / (hi - lo);
        } else {
            a[k] = (x + lo) / (hi - lo);
        }
        a[k] = a[k] * LYN_F(set->slib, 0x9E4);
        a[k] = a[k] * self->gain[k];
        SLib_Clamp<float>(a[k], -1.0f, 1.0f);
        a[k] = self->range[k] * a[k] + self->center[k];
    }
    }
    return len;
}

// ---- 0x801C2F74: SLib_insert_instance_pan::CalcMinMax(SLib*, unsigned long)
struct SLib_group_pan_ { char pad00[8]; float t; float gain[2]; float lo[2]; float hi[2]; };   // group insert blend
extern "C" void CalcMinMax__24SLib_insert_instance_panFP4SLibUl(char* self_, void* slib, unsigned long ul) {
    SLib_insert_instance_pan_* self = (SLib_insert_instance_pan_*)self_;
    SLib_group_pan_* grp = (SLib_group_pan_*)GetGroupInsert__4SLibFUll(slib, ul, 0);
    if (grp != 0) {
        for (long i = 0; i < 2; i++) {
            self->gain[i] = SLib_Blend<float>(self->ins->v50[i], grp->gain[i], grp->t);
            float lo = SLib_Blend<float>(self->ins->v58[i], grp->lo[i], grp->t);
            float hi = SLib_Blend<float>(self->ins->v60[i], grp->hi[i], grp->t);
            self->range[i] = 0.5f * (hi - lo);
            self->center[i] = 0.5f * (hi + lo);
        }
    } else {
        for (long i = 0; i < 2; i++) {
            self->gain[i] = self->ins->v50[i];
            self->range[i] = 0.5f * (self->ins->v60[i] - self->ins->v58[i]);
            self->center[i] = 0.5f * (self->ins->v60[i] + self->ins->v58[i]);
        }
    }
}

// ---- 0x801C30E0: SLib_insert_instance_pan::~SLib_insert_instance_pan(), flag > 0 frees
extern "C" void* __dt__24SLib_insert_instance_panFv(char* self, short flag) {
    if (self != 0 && flag > 0) {
        fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x801C3130: deleting-dtor style helper (SLib_insert_lfe), flag > 0 frees
extern "C" void* fn_801C3130(char* self, short flag) {
    if (self != 0 && flag > 0) {
        fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x801C3180: SLib_insert_lfe::SLib_insert_lfe()
struct SLib_insert_lfe_ { void* vt; short type; short kind; char pad08[4]; float a; float b; float c; };
extern "C" void* __ct__15SLib_insert_lfeFv(char* self) {
    fn_801BDF08(self);
    SLib_insert_lfe_* s = (SLib_insert_lfe_*)self;
    s->vt = (void*)lbl_8044F5AC;
    s->a = 1.0f;
    s->b = 1.02f;
    s->c = 0.98f;
    s->kind = 1;
    return self;
}
