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
// NONMATCHING: 98.9% loop register choice and block layout
extern "C" void* fn_801C1C2C(char* self);
// NONMATCHING: 98.7% register allocation of the count and loop index
extern "C" void OnCreate__24SLib_insert_instance_panFP17SLib_set_instanceP4SLib(char* self, char* set, void* slib);
// NONMATCHING: 87.7% logic from the asm; self/set/slib kept in r27-r29 instead of r28-r30 and the blend loop schedule differ (996 vs 1004 bytes)
extern "C" void fn_801C2488(char* self, char* set, void* slib);
// NONMATCHING: 91.2% register allocation in the blend loop
extern "C" void CalcMinMax__24SLib_insert_instance_panFP4SLibUl(char* self, void* slib, unsigned long ul);
template <class T> T SLib_Blend(T a, T b, float f);
extern "C" unsigned long GetOutputFromRouting__4SLibFUl(void* slib, unsigned long mask);
extern "C" void* GetNextActiveMicro__4SLibFRl(void* slib, long* idx);
// NONMATCHING: 75.7% logic from the asm; the target keeps 0.0f/1.0f in f30/f31 across calls (literal constants used here), the frame and gpr save set differ (988 vs 996 bytes)
extern "C" void ProcessPan__24SLib_insert_instance_panFP17SLib_set_instanceP13SLib_tt_MicroPf(char* self, char* set, char* micro, float* out);
extern "C" void SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(void* micro, float& f);
extern "C" float* pt_GetMicroOrientation__4SLibFl(void* slib, long ch);
extern "C" float PSVECMag(const float* v);
extern "C" void fn_80015FD4(float* dst, const float* src, float scale);
extern "C" void CalcOffset__17SLib_set_instanceFP14MTH_tt_Vector3lUl(void* self, float* out, long idx, unsigned long flags);
extern "C" void* pt_GetMicroOwner__4SLibFl(void* slib, long ch);
// NONMATCHING: 43.0% paired-single vector math written in plain floats; frsqrte normalize not reproduced
extern "C" float f_CalcPan__24SLib_insert_instance_panFPfPfP13SLib_tt_MicroP17SLib_set_instancePC14MTH_tt_Vector3Ul(char* self, float* a, float* out, char* micro, char* set, const void* vec, unsigned long ul);
template <class T> void SLib_Clamp(T& v, T lo, T hi);
extern float lbl_8054F574;
extern float lbl_8054F430;                       // minimum vector length (1e-5f)                       // constant stored to the pan output in the no-orientation path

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
// NONMATCHING: 41.7% flag word constant-folded (target builds it with li/ori around the stores), 2 instructions short
extern "C" void* fn_801C1AF8(char* self, char* owner) {
    unsigned long f = 0;
    f |= 1;
    *(void**)(self + 0x08) = owner;
    *(void**)self = (void*)lbl_8044F538;
    f |= 2;
    LYN_W(self, 0x04) = f;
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
// NONMATCHING: 70.3% branch structure from the asm; the flag words are re-read from the table after each store as the target does; the tail loop (n >= 0x1003) layout and register allocation differ (896 vs 1008 bytes)
extern "C" void fn_801C1D50(char* self, unsigned char** pp, unsigned long n) {
    if (n < 0x1000) {
        LYN_W(self, 0x0C) = fn_8002CCDC(pp, 2, 0, 0) & ~0x40000UL;
        for (long i = 0; i < 2; i++) {
            LYN_F(self, 0x10 + i * 0x20) = fn_8002CE54(pp, 2, 0);
            LYN_F(self, 0x50 + i * 4) = fn_8002CE54(pp, 2, 0);
            LYN_F(self, 0x60 + i * 4) = fn_8002CE54(pp, 2, 0);
            LYN_F(self, 0x58 + i * 4) = -LYN_F(self, 0x60 + i * 4);
            LYN_F(self, 0x68 + i * 4) = fn_8002CE54(pp, 2, 0);
        }
        LYN_F(self, 0x70) = fn_8002CE54(pp, 2, 0);
        LYN_F(self, 0x74) = fn_8002CE54(pp, 2, 0);
        return;
    }
    unsigned long fl = fn_8002CCDC(pp, 2, 0, 0);
    fl &= ~0x10000UL;
    fl &= ~0x20000UL;
    fl &= ~0x80000UL;
    LYN_W(self, 0x0C) = fl;
    unsigned long cnt = (n < 0x1004) ? fn_8002CCDC(pp, 2, 0, 0) : 8;
    for (long i = 0; i < 2; i++) {
        for (unsigned long k = 0; k < cnt; k++) {
            LYN_F(self, 0x10 + i * 0x20 + k * 4) = fn_8002CE54(pp, 2, 0);
        }
        LYN_F(self, 0x50 + i * 4) = fn_8002CE54(pp, 2, 0);
        LYN_F(self, 0x58 + i * 4) = fn_8002CE54(pp, 2, 0);
        LYN_F(self, 0x60 + i * 4) = fn_8002CE54(pp, 2, 0);
        LYN_F(self, 0x68 + i * 4) = fn_8002CE54(pp, 2, 0);
    }
    LYN_F(self, 0x70) = fn_8002CE54(pp, 2, 0);
    LYN_F(self, 0x74) = fn_8002CE54(pp, 2, 0);
    if (n < 0x1001) return;
    if (n < 0x1004) fn_8002CCDC(pp, 2, 0, 0);
    for (unsigned long i = 0; i < cnt; i++) {
        unsigned long v = fn_8002CCDC(pp, 2, 0, 0);
        LYN_W(self, 0x78 + i * 4) = v;
        LYN_W(self, 0x0C) = LYN_W(self, 0x0C) | (LYN_W(self, 0x78 + i * 4) & 0x10000UL);
        LYN_W(self, 0x0C) = LYN_W(self, 0x0C) | (LYN_W(self, 0x78 + i * 4) & 0x20000UL);
        LYN_W(self, 0x0C) = LYN_W(self, 0x0C) | (LYN_W(self, 0x78 + i * 4) & 0x80000UL);
    }
    if (n < 0x1002) return;
    for (unsigned long j = 0; j < cnt; j++) {
        if (n == 0x1002) {
            for (long s = 0; s < 7; s++) fn_8002CD98(pp, 2, 0);
        }
        for (long k = 0; k < 5; k++) {
            long v = fn_8002CD98(pp, 2, 0);
            *(long*)(self + 0x98 + j * 0x14 + k * 4) = v;
            if (*(long*)(self + 0x98 + j * 0x14 + k * 4) != -10000) {
                LYN_W(self, 0x0C) = LYN_W(self, 0x0C) | 0x40000UL;
                LYN_W(self, 0x78 + j * 4) = LYN_W(self, 0x78 + j * 4) | 0x40000UL;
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
// NONMATCHING: 41.7% flag word constant-folded (target builds it with li/ori), 2 instructions short
extern "C" void* __ct__24SLib_insert_instance_panFP11SLib_insert(char* self, char* ins) {
    unsigned long f = 1;
    *(void**)(self + 0x08) = ins;
    *(void**)self = (void*)lbl_8044F568;
    f |= 2;
    f |= 8;
    LYN_W(self, 0x04) = f;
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
// NONMATCHING: 87.7% register allocation of self/set/slib and the blend-loop schedule differ (996 vs 1004 bytes)
extern "C" void fn_801C2488(char* self, char* set, void* slib) {
    unsigned long count = *(unsigned short*)(set + 0x1E0);
    if (LYN_W(*(char**)(self + 0x08), 0x0C) & 0x10000) {
        CalcMinMax__24SLib_insert_instance_panFP4SLibUl(self, *(void**)(set + 0x04), LYN_W(set, 0x19C));
    }
    float total = 0.0f;
    float C[8];
    float B[16];
    float A[8];
    memset(A, 0, 0x20);
    memset(B, 0, 0x40);
    unsigned long routed = GetOutputFromRouting__4SLibFUl(slib, LYN_W(set, 0x19C));
    long idx = 0;
    char* micro = (char*)GetNextActiveMicro__4SLibFRl(slib, &idx);
    long none = 1;
    for (; micro != 0; micro = (char*)GetNextActiveMicro__4SLibFRl(slib, &idx)) {
        if (routed & (1UL << LYN_W(micro, 0x04))) {
            memset(C, 0, 0x20);
            none = 0;
            ProcessPan__24SLib_insert_instance_panFP17SLib_set_instanceP13SLib_tt_MicroPf(self, set, micro, C);
            for (unsigned long i = 0; i < count; i++) {
                SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(micro, C[i]);
                float c = C[i];
                total += c;
                B[i] = LYN_F(self, 0x0C + i * 4) * c + B[i];
                A[i] = A[i] + c;
                B[8 + i] = LYN_F(self, 0x2C + i * 4) * c + B[8 + i];
            }
        }
    }
    if (none == 0 && total != 0.0f) {
        for (unsigned long i = 0; i < count; i++) {
            LYN_F(self, 0x0C + i * 4) = B[i] / A[i];
            LYN_F(self, 0x2C + i * 4) = B[8 + i] / A[i];
        }
        LYN_F(set, 0xA8) = LYN_F(self, 0x0C);
        char* tbl = *(char**)(set + 0x224);
        LYN_F(set, 0xB0) = LYN_F(self, 0x2C);
        float one = 1.0f;
        LYN_F(set, 0xAC) = one;
        LYN_F(set, 0xB4) = one;
        if (tbl != 0) {
            for (unsigned long i = 0; i < count; i++) {
                LYN_F(*(char**)(set + 0x224) + i * 0xB8, 0x18) = LYN_F(self, 0x0C + i * 4);
                LYN_F(*(char**)(set + 0x224) + i * 0xB8, 0x1C) = one;
                LYN_W(*(char**)(set + 0x224) + i * 0xB8, 0x04) = LYN_W(*(char**)(set + 0x224) + i * 0xB8, 0x04) | 1;
                LYN_F(*(char**)(set + 0x224) + i * 0xB8, 0x28) = LYN_F(self, 0x2C + i * 4);
                LYN_F(*(char**)(set + 0x224) + i * 0xB8, 0x2C) = one;
                LYN_W(*(char**)(set + 0x224) + i * 0xB8, 0x04) = LYN_W(*(char**)(set + 0x224) + i * 0xB8, 0x04) | 2;
                if (LYN_F(*(char**)(set + 0x224) + i * 0xB8, 0x18) == 0.0f && LYN_F(*(char**)(set + 0x224) + i * 0xB8, 0x28) == 0.0f) {
                    unsigned long w = LYN_W(*(char**)(self + 0x08), 0x78 + i * 4) & 0xFFFF0000UL;
                    if (!(w & 0x20000UL) && !(w & 0x10000UL)) {
                        LYN_W(*(char**)(set + 0x224) + i * 0xB8, 0x04) = LYN_W(*(char**)(set + 0x224) + i * 0xB8, 0x04) | 0x10;
                    }
                }
            }
        } else {
            char* ins = *(char**)(self + 0x08);
            if ((LYN_W(ins, 0x0C) & 0x30000UL) == 0) {
                LYN_W(set, 0x08) = LYN_W(set, 0x08) | 0x80000UL;
            }
        }
    }
    if (count > 1) {
        for (unsigned long j = 0; j < count; j++) {
            char* ins = *(char**)(self + 0x08);
            if (LYN_W(ins, 0x78 + j * 4) & 0x40000UL) {
                char* ch = pt_GetChannelItem__13SLib_instanceFUl(set, j);
                for (long k = 0; k < 5; k++) {
                    LYN_W(ch, 0x44 + k * 4) = LYN_W(ch, 0x44 + k * 4) + LYN_W(ins, 0x98 + j * 0x14 + k * 4);
                }
                LYN_W(ch, 0x04) = LYN_W(ch, 0x04) | 8;
            }
        }
    } else {
        char* ins = *(char**)(self + 0x08);
        if (LYN_W(ins, 0x0C) & 0x40000UL) {
            for (long k = 0; k < 5; k++) {
                LYN_W(set, 0x80 + k * 4) = LYN_W(set, 0x80 + k * 4) + LYN_W(ins, 0x98 + k * 4);
            }
        }
    }
}

// ---- 0x801C2874: SLib_insert_instance_pan::ProcessPan(SLib_set_instance*, SLib_tt_Micro*, float*)
// NONMATCHING: 75.7% the target keeps 0.0f/1.0f in f30/f31 across calls and saves f30/f31; frame and gpr save set differ (988 vs 996 bytes)
extern "C" void ProcessPan__24SLib_insert_instance_panFP17SLib_set_instanceP13SLib_tt_MicroPf(char* self, char* set, char* micro, float* out) {
    unsigned long count = *(unsigned short*)(set + 0x1E0);
    long ok = (LYN_W((*(char**)(self + 0x08)), 0x0C) & 0x10000UL) != 0;
    if (ok) {
        float* orient = pt_GetMicroOrientation__4SLibFl(*(void**)(set + 0x04), LYN_W(micro, 0x04));
        void* owner = pt_GetMicroOwner__4SLibFl(*(void**)(set + 0x04), LYN_W(micro, 0x04));
        ok = (orient != 0) && (owner != 0);
    }
    if (ok) {
        float tmp8[2];
        float tmp30[16];
        float arr[8];
        arr[0] = f_CalcPan__24SLib_insert_instance_panFPfPfP13SLib_tt_MicroP17SLib_set_instancePC14MTH_tt_Vector3Ul(
            self, tmp8, out, micro, set, (const void*)(set + 0xD8), 0xFFFFFFFFUL);
        for (unsigned long i = 0; i < count; i++) {
            out[i] = out[0];
            tmp30[2 * i] = tmp8[0];
            tmp30[2 * i + 1] = tmp8[1];
            arr[i] = arr[0];
        }
        unsigned long cnt2 = LYN_W(set, 0x220);
        unsigned long orf = 0;
        for (unsigned long k = 0; k < cnt2; k++) {
            orf |= LYN_W(*(char**)(set + 0x224) + k * 0xB8, 0x04);
        }
        if (orf & 0x20UL) {
            for (unsigned long k = 0; k < cnt2; k++) {
                char* ch = *(char**)(set + 0x224) + k * 0xB8;
                unsigned long idx = LYN_W(ch, 0x00);
                if (LYN_W(ch, 0x04) & 0x20UL) {
                    if (LYN_W((*(char**)(self + 0x08)), 0x78 + idx * 4) & 0x10000UL) {
                        arr[idx] = f_CalcPan__24SLib_insert_instance_panFPfPfP13SLib_tt_MicroP17SLib_set_instancePC14MTH_tt_Vector3Ul(
                            self, tmp30 + 2 * idx, out + idx, micro, set, (const void*)(ch + 0x88), idx);
                    }
                }
            }
        }
        for (unsigned long i = 0; i < count; i++) {
            unsigned long fl = LYN_W((*(char**)(self + 0x08)), 0x78 + i * 4) & 0xFFFF0000UL;
            for (unsigned long j = 0; j < 2; j++) {
                unsigned long off = 0x0C + i * 4 + j * 0x20;
                unsigned long m = fl & 0x30000UL;
                if (m == 0x20000UL) {
                    LYN_F(self, off) = LYN_F((*(char**)(self + 0x08)), 0x10 + i * 4 + j * 0x20);
                } else if (m == 0x10000UL) {
                    LYN_F(self, off) = tmp30[2 * i + j];
                } else if (m == 0x30000UL) {
                    float a = arr[i];
                    if (a <= LYN_F((*(char**)(self + 0x08)), 0x70)) {
                        arr[i] = 1.0f;
                    } else if (a <= LYN_F((*(char**)(self + 0x08)), 0x74)) {
                        arr[i] = 1.0f + (LYN_F((*(char**)(self + 0x08)), 0x70) - a) / (LYN_F((*(char**)(self + 0x08)), 0x74) - LYN_F((*(char**)(self + 0x08)), 0x70));
                    } else {
                        arr[i] = 0.0f;
                    }
                    if (fl & 0x80000UL) {
                        arr[i] = 1.0f - arr[i];
                    }
                    LYN_F(self, off) = SLib_Blend<float>(tmp30[2 * i + j], LYN_F((*(char**)(self + 0x08)), 0x10 + i * 4 + j * 0x20), arr[i]);
                    LYN_F(self, off) = SLib_Blend<float>(tmp30[2 * i + j], LYN_F(self, off), LYN_F((*(char**)(self + 0x08)), 0x68 + j * 4));
                    SLib_Clamp<float>(*(float*)(self + off), -1.0f, 1.0f);
                } else {
                    LYN_F(self, off) = 0.0f;
                }
            }
        }
    } else {
        for (unsigned long i = 0; i < count; i++) {
            out[i] = lbl_8054F574;
            unsigned long fl = LYN_W((*(char**)(self + 0x08)), 0x78 + i * 4);
            for (unsigned long j = 0; j < 2; j++) {
                unsigned long off = 0x0C + i * 4 + j * 0x20;
                if (fl & 0x20000UL) {
                    LYN_F(self, off) = LYN_F((*(char**)(self + 0x08)), 0x10 + i * 4 + j * 0x20);
                } else {
                    LYN_F(self, off) = 0.0f;
                }
            }
        }
    }
}

// ---- 0x801C2C58: SLib_insert_instance_pan::f_CalcPan(float*, float*, SLib_tt_Micro*, SLib_set_instance*, const MTH_tt_Vector3*, unsigned long)
// NONMATCHING: 43.0% the target normalizes with frsqrte plus a Newton step and uses paired-single adds (psq_l/ps_add) for the vector math; plain floats here
extern "C" float f_CalcPan__24SLib_insert_instance_panFPfPfP13SLib_tt_MicroP17SLib_set_instancePC14MTH_tt_Vector3Ul(char* self, float* a, float* b, char* micro, char* set, const void* vec, unsigned long ul) {
    float* orient = pt_GetMicroOrientation__4SLibFl(*(void**)(set + 0x04), LYN_W(micro, 0x04));
    char* owner = (char*)pt_GetMicroOwner__4SLibFl(*(void**)(set + 0x04), LYN_W(micro, 0x04));
    float v20[3];
    CalcOffset__17SLib_set_instanceFP14MTH_tt_Vector3lUl(set, v20, LYN_W(micro, 0x04), ul);
    float t14[3];
    float t8[3];
    for (long c = 0; c < 3; c++) {
        t14[c] = v20[c] + *(float*)((char*)vec + c * 4);
    }
    for (long c = 0; c < 3; c++) {
        t8[c] = t14[c] - orient[c];
    }
    float len = PSVECMag(t8);
    if (len < lbl_8054F430) {
        *b = lbl_8054F574;
        a[0] = lbl_8054F060;
        a[1] = lbl_8054F060;
        return lbl_8054F060;
    }
    *b = lbl_8054F078 / len;
    fn_80015FD4(t8, t8, lbl_8054F078 / len);
    char* slib = *(char**)(set + 0x04);
    for (unsigned long k = 0; k < 2; k++) {
        char* src = (k == 0) ? owner : owner + 0x10;
        float w[3];
        for (long c = 0; c < 3; c++) {
            w[c] = *(float*)(src + c * 4);
        }
        float d = w[0] * w[0] + w[1] * w[1] + w[2] * w[2];
        if (lbl_8054F060 == d) {
            w[0] = lbl_8054F060;
            w[1] = lbl_8054F060;
            w[2] = lbl_8054F060;
        } else {
            fn_80015FD4(w, w, lbl_8054F078 / PSVECMag(w));
        }
        a[k] = t8[0] * w[0] + t8[1] * w[1] + t8[2] * w[2];
        char* mp = micro + k * 4;
        float lo = LYN_F(mp, 0x0C);
        float hi = LYN_F(mp, 0x14);
        float dot = a[k];
        if (((dot < 0.0f) ? -dot : dot) <= lo) {
            a[k] = lbl_8054F060;
        } else if (dot >= hi) {
            a[k] = lbl_8054F078;
        } else if (dot <= -hi) {
            a[k] = lbl_8054F080;
        } else if (dot <= lo) {
            a[k] = (dot + lo) / (hi - lo);
        } else {
            a[k] = (dot - lo) / (hi - lo);
        }
        a[k] = a[k] * LYN_F(slib, 0x9E4);
        a[k] = a[k] * LYN_F(self, 0x5C + k * 4);
        SLib_Clamp<float>(a[k], lbl_8054F080, lbl_8054F078);
        a[k] = LYN_F(self, 0x4C + k * 4) * a[k] + LYN_F(self, 0x54 + k * 4);
    }
    return len;
}

// ---- 0x801C2F74: SLib_insert_instance_pan::CalcMinMax(SLib*, unsigned long)
extern "C" void CalcMinMax__24SLib_insert_instance_panFP4SLibUl(char* self, void* slib, unsigned long ul) {
    char* grp = (char*)GetGroupInsert__4SLibFUll(slib, ul, 0);
    if (grp != 0) {
        float half = lbl_8054F0DC;
        unsigned long i = 0;
        unsigned long off = 0;
        do {
            char* g = grp + off;
            char* d = self + off;
            float b1 = SLib_Blend<float>(LYN_F(*(char**)(self + 0x08), 0x50 + off), LYN_F(g, 0x0C), LYN_F(grp, 0x08));
            LYN_F(d, 0x5C) = b1;
            float b2 = SLib_Blend<float>(LYN_F(*(char**)(self + 0x08), 0x58 + off), LYN_F(g, 0x14), LYN_F(grp, 0x08));
            float b3 = SLib_Blend<float>(LYN_F(*(char**)(self + 0x08), 0x60 + off), LYN_F(g, 0x1C), LYN_F(grp, 0x08));
            LYN_F(d, 0x4C) = half * (b3 - b2);
            LYN_F(d, 0x54) = half * (b3 + b2);
            i++;
            off += 4;
        } while (i < 2);
    } else {
        float half = lbl_8054F0DC;
        for (long i = 0; i < 2; i++) {
            unsigned long off = i * 4;
            char* ins = *(char**)(self + 0x08);
            LYN_F(self, 0x5C + off) = LYN_F(ins, 0x50 + off);
            ins = *(char**)(self + 0x08);
            LYN_F(self, 0x4C + off) = half * (LYN_F(ins, 0x60 + off) - LYN_F(ins, 0x58 + off));
            ins = *(char**)(self + 0x08);
            LYN_F(self, 0x54 + off) = half * (LYN_F(ins, 0x60 + off) + LYN_F(ins, 0x58 + off));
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
// NONMATCHING: 81.3% float constant load order and mr placement differ
extern "C" void* __ct__15SLib_insert_lfeFv(char* self) {
    fn_801BDF08(self);
    float b = lbl_8054F278;
    float a = lbl_8054FC80;
    float one = lbl_8054F078;
    *(void**)self = (void*)lbl_8044F5AC;
    LYN_F(self, 0x0C) = one;
    LYN_F(self, 0x10) = a;
    LYN_F(self, 0x14) = b;
    *(short*)(self + 0x06) = 1;
    return self;
}
