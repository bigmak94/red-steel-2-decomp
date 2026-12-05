// SNL / SKL / Flexi engine 0x8015F168-0x80161948 (packet D0513): SNL instance allocation and duplication, the
// SNL teardown (Destroy), the sound-position and loader-release walks, the SNL trigger/volume helpers, the SKL morph
// target setters and the Flexi IFV (interpolated float / vector) accessors.
// Layouts (raw offsets, from the asm):
//   SNL: vptr +0x0, +0x18 owner OBJ*, +0x20 kind word (copied by Duplicate), +0x24 SNL_Link*, +0x28 state
//     (0 idle, 1..5 playing / fading), +0x34 float timer, +0x38 / +0x3C, +0x44 / +0x48 / +0x4C handle words (-1 at
//     ctor), +0x50..+0x90 SLib instance slots (+0x98 vector, the sound position).
//   SKL: +0x38 morph block: [0x000] ids (unsigned long x 128), [0x200] weights (float x 128), [0x400] used count,
//     [0x404] morph factor (float).
//   Flexi: +0x20 kind word (IFV accessors use kind 0 for floats and 5 for the vector), +0x2C aux block with the
//     float values at +4*id (id 0..9) and the vector at +0x08 (id 100).

#include "LyN/lyn.h"

struct MDF;
struct OBJ;
struct SLib_instance;
struct SNL;
struct SNL_Link;
struct SKL;
struct Flexi;
struct MTH_tt_Curve;

// Virtual shape of the SLib objects (loader, SLib instances, SNL itself). Slot i lives at vptr + 8 + 4*i.
struct SNL_VS {
    virtual void s0(long);
    virtual void s1(void*);
    virtual void s2(void*);
    virtual void s3(void*);
    virtual void s4(void*);
    virtual void s5(void*, long);
    virtual void s6(void*);
    virtual void s7(void*);
    virtual void s8(const void*);
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void* s25(void*, void*);
};

// Virtual shape of an SLib instance held in an SNL slot: slot 4 takes no argument.
struct SLib_VN {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void s4();
};

extern char lbl_804A807C[0x480];            // engine heap
extern char* lbl_8054E004;                  // SLib loader / sound object (vtable calls, time at +0x9D4)
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F078;                  // 1.0f
extern float lbl_8054F0DC;                  // 0.5f
extern double lbl_8054F068;                 // 2^52 (int conversion bias)
extern float lbl_8054F258[2];               // {100.0f, 0.0f}

extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_802CC540(long idx);
extern "C" char* fn_8015EE78(char* self);
extern "C" long fn_801C828C(void* loader, void* p);
extern "C" long fn_80091ED0(const void* child);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_80120E50(void* self);
extern "C" void fn_800F94B0(void* self);
extern "C" void fn_8012107C(void* self, void* obj, void* nw, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);
void LOA_AddRefToAddress(void* p, long n);

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))

struct SLib_instance;
struct SNL_Link {
    char pad0[0xc];
    void Destroy();
};

struct SNL {
    ~SNL();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    long i_GetStatus();
    void AutoDestroyInstance(SLib_instance* inst);
    long i_GetVolume(float a, float b, MTH_tt_Curve* c, unsigned long* out);
    static SNL* spo_GetNewSNLInstance(OBJ* obj, MDF* mdf);
    SNL* po_GetNewInstance(OBJ* obj, MDF* mdf);
    SNL* po_Duplicate(OBJ* obj, unsigned long n, MDF* mdf);
};

struct SKL {
    void SetMorphTargets(unsigned long* ids, float* weights, unsigned long n);
    void SetMorphFactor(float f);
    void ApplyMorph();
};

struct Flexi {
    char p0[0x20];
    unsigned long kind;
    char p1[8];
    char* aux;
    MTH_tt_Vector3* IFVGetv(long id);
    void IFVSetv(long id, MTH_tt_Vector3* v);
    void IFVSetf(long id, float v);
    float IFVGetf(long id);
};

// ---- SNL instance factory -------------------------------------------------------------------------------------
// Reuses mdf when given; otherwise takes a fresh 0xA4-byte instance from the heap pool selected by the
// engine-heap table (lbl_804A807C + 0x388 index, records of 0x2C bytes, pool pointer at +0x3C) and constructs it.
SNL* SNL::spo_GetNewSNLInstance(OBJ* obj, MDF* mdf) {
    char* s;
    if (mdf) {
        s = (char*)mdf;
    } else {
        char* cur = (char*)fn_802CC540(0);
        char* h = lbl_804A807C;
        long k;
        if (cur) k = *(long*)(cur + (*(long*)(h + 0x388) << 2));
        else k = 0;
        s = (char*)fn_800400DC(h, 0xA4, *(void**)(h + k * 0x2c + 0x3c));
        if (s) s = fn_8015EE78(s);
    }
    *(OBJ**)(s + 0x18) = obj;
    return (SNL*)s;
}

SNL* SNL::po_GetNewInstance(OBJ* obj, MDF* mdf) { return spo_GetNewSNLInstance(obj, mdf); }

// Releases every SLib instance / loader slot of the SNL and destroys its link when b == 0 (deleting when a && this).
extern "C" void fn_8015F208(char* self, unsigned long a, unsigned long b) {
    if (b != 0) return;
    if (PTR(self, 0x50) && fn_801C828C(lbl_8054E004, PTR(self, 0x50))) ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x50));
    if (PTR(self, 0x5c) && fn_801C828C(lbl_8054E004, PTR(self, 0x5c))) ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x5c));
    if (PTR(self, 0x54) && fn_801C828C(lbl_8054E004, PTR(self, 0x54))) ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x54));
    if (PTR(self, 0x60) && fn_801C828C(lbl_8054E004, PTR(self, 0x60))) ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x60));
    if (PTR(self, 0x68) && fn_801C828C(lbl_8054E004, PTR(self, 0x68))) ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x68));
    if (PTR(self, 0x80) && fn_801C828C(lbl_8054E004, PTR(self, 0x80))) ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x80));
    if (PTR(self, 0x8c) && fn_801C828C(lbl_8054E004, PTR(self, 0x8c))) ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x8c));
    if (PTR(self, 0x24)) ((SNL_Link*)PTR(self, 0x24))->Destroy();
    PTR(self, 0x24) = 0;
    fn_80120F5C(self, a, b);
    if (a && self) ((SNL_VS*)self)->s0(1);
}

// Duplicates the SNL through its virtual clone (slot 25), copies the kind word and shares the link.
SNL* SNL::po_Duplicate(OBJ* obj, unsigned long n, MDF* mdf) {
    char* nw = (char*)((SNL_VS*)this)->s25(obj, mdf);
    fn_8012107C(this, obj, nw, n);
    U32(nw, 0x20) = U32(this, 0x20);
    if (PTR(this, 0x24)) {
        PTR(nw, 0x24) = PTR(this, 0x24);
        LOA_AddRefToAddress(PTR(this, 0x24), 1);
    }
    return (SNL*)nw;
}

// Sets the sound position: copies the 12-byte vector to the SNL (+0x98) and forwards it to every instance slot.
extern "C" void fn_8015F480(char* self, const MTH_tt_Vector3* v) {
    char* sl = PTR(self, 0x5c);
    {
        register const MTH_tt_Vector3* _s = v;
        register MTH_tt_Vector3* _d = (MTH_tt_Vector3*)(self + 0x98);
        asm { psq_l f1, 0(_s), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f1, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0 }
    }
    if (sl) ((SNL_VS*)sl)->s8(self + 0x98);
    if (PTR(self, 0x50)) ((SNL_VS*)PTR(self, 0x50))->s8(self + 0x98);
    if (PTR(self, 0x68)) ((SNL_VS*)PTR(self, 0x68))->s8(self + 0x98);
    if (PTR(self, 0x80)) ((SNL_VS*)PTR(self, 0x80))->s8(self + 0x98);
    if (PTR(self, 0x8c)) ((SNL_VS*)PTR(self, 0x8c))->s8(self + 0x98);
}

// Clears every slot of the SNL that holds key (the instance being destroyed).
extern "C" void fn_8015F560(void* key, char* self) {
    if (U32(self, 0x50) == (unsigned long)key) U32(self, 0x50) = 0;
    if (U32(self, 0x54) == (unsigned long)key) U32(self, 0x54) = 0;
    if (U32(self, 0x5c) == (unsigned long)key) U32(self, 0x5c) = 0;
    if (U32(self, 0x60) == (unsigned long)key) U32(self, 0x60) = 0;
    if (U32(self, 0x68) == (unsigned long)key) U32(self, 0x68) = 0;
    if (U32(self, 0x6c) == (unsigned long)key) U32(self, 0x6c) = 0;
    if (U32(self, 0x80) == (unsigned long)key) U32(self, 0x80) = 0;
    if (U32(self, 0x84) == (unsigned long)key) U32(self, 0x84) = 0;
    if (U32(self, 0x8c) == (unsigned long)key) U32(self, 0x8c) = 0;
    if (U32(self, 0x90) == (unsigned long)key) U32(self, 0x90) = 0;
}

// Not decompiled yet: fn_8015F62C (SNL state machine, 2364 bytes), fn_8015FF68 (i_StartRq, 3208 bytes),
// f_InitTriggerClock (936 bytes, trigger clock binary search), ApplyMorph (1008 bytes, morph blend, 0x790 frame).

// ---- SNL state queries and teardown --------------------------------------------------------------------------
long SNL::i_GetStatus() {
    switch (*(long*)((char*)this + 0x28)) {
        case 0: return 0;
        case 1: return 1;
        case 4: return 1;
        case 2: return 2;
        case 3: return 2;
        case 5: return 1;
        default: return -1;
    }
}

void SNL::AutoDestroyInstance(SLib_instance* inst) { ((SNL_VS*)lbl_8054E004)->s5(inst, 0); }

// Stops the SNL: resets its handle words and releases every instance / loader slot (state back to 4).
extern "C" long fn_80161048(char* self) {
    U32(self, 0x44) = 0xffffffff;
    U32(self, 0x48) = 0xffffffff;
    if (!PTR(self, 0x24)) return 0;
    long st = *(long*)(self + 0x28);
    if (st == 4 || st == 0) return 0;
    if (PTR(self, 0x50) && fn_80091ED0(PTR(self, 0x50))) {
        ((SLib_VN*)PTR(self, 0x50))->s4();
        if (PTR(self, 0x54)) ((SNL_VS*)lbl_8054E004)->s5(PTR(self, 0x54), 0);
        PTR(self, 0x54) = 0;
    }
    if (PTR(self, 0x5c) && fn_80091ED0(PTR(self, 0x5c))) {
        ((SLib_VN*)PTR(self, 0x5c))->s4();
        if (PTR(self, 0x60)) ((SNL_VS*)lbl_8054E004)->s5(PTR(self, 0x60), 0);
        PTR(self, 0x60) = 0;
    }
    if (PTR(self, 0x68)) {
        ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x68));
        PTR(self, 0x68) = 0;
    }
    if (PTR(self, 0x80)) {
        ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x80));
        char* p84 = PTR(self, 0x84);
        PTR(self, 0x80) = 0;
        if (p84) ((SNL_VS*)lbl_8054E004)->s5(p84, 0);
        PTR(self, 0x84) = 0;
    }
    if (PTR(self, 0x8c)) {
        ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x8c));
        PTR(self, 0x8c) = 0;
    }
    U32(self, 0x78) = 0;
    U32(self, 0x28) = 4;
    return 0;
}

// Volume of a curve at distance a (scaled by 1/b when b != 0), clamped to the curve's first / last key; out gets
// 1 when the clamp hit the far end. Returns the curve value as a percentage (rounded).
long SNL::i_GetVolume(float a, float b, MTH_tt_Curve* c, unsigned long* out) {
    unsigned long far = 1;
    long r = 0;
    if (c) {
        if (*(unsigned long*)&b != 0) a = a / b;
        far = 0;
        float* k = (float*)c;
        if (a < k[0]) {
            a = k[0];
        } else if (a > k[1]) {
            far = 1;
            a = k[1];
        }
        float v = MTH_f32_CurveInterpolate(c, a);
        r = (long)(lbl_8054F258[0] * v + lbl_8054F0DC);
    }
    if (out) *out = far;
    return r;
}

// ---- SKL morph targets ------------------------------------------------------------------------------------------
void SKL::SetMorphTargets(unsigned long* ids, float* weights, unsigned long n) {
    unsigned long bytes;
    char* buf = PTR(this, 0x38);
    if (buf) {
        bytes = n << 2;
        memcpy(buf, ids, bytes);
        memcpy(buf + 0x200, weights, bytes);
        U32(buf, 0x400) = 0;
        unsigned long idx = 0;
        unsigned long* tab = (unsigned long*)buf;
        for (unsigned long j = 0; j < 0x80; j++) {
            if (tab[j] != 0xffffffff) U32(buf, 0x400) = idx + 1;
            idx++;
        }
    }
}

void SKL::SetMorphFactor(float f) {
    char* buf = PTR(this, 0x38);
    if (buf) *(float*)(buf + 0x404) = f;
}

extern "C" void fn_8016129C(char* self) {
    char* buf = PTR(self, 0x38);
    if (buf) {
        fn_800403C4(lbl_804A807C, buf);
        PTR(self, 0x38) = 0;
    }
}

extern "C" void fn_801612E4(char* self) {
    if (PTR(self, 0x38)) fn_80120E50(self);
}

extern "C" void fn_80161398(char* self) {
    fn_800F94B0(self);
    ((SKL*)self)->ApplyMorph();
}

// ---- Flexi interpolated floats / vector ------------------------------------------------------------------------
MTH_tt_Vector3* Flexi::IFVGetv(long id) {
    if (kind == 5 && id == 100) return (MTH_tt_Vector3*)(aux + 8);
    return 0;
}

void Flexi::IFVSetv(long id, MTH_tt_Vector3* v) {
    if (kind != 5) return;
    if (id != 100) return;
    MTH_M_VecCopy((MTH_tt_Vector3*)(aux + 8), v);
}

void Flexi::IFVSetf(long id, float v) {
    if (kind != 0) return;
    switch (id) {
        case 0: break;
        case 1: *(float*)(aux + 0x4) = v; break;
        case 2: *(float*)(aux + 0x8) = v; break;
        case 3: *(float*)(aux + 0xc) = v; break;
        case 4: *(float*)(aux + 0x10) = v; break;
        case 5: *(float*)(aux + 0x14) = v; break;
        case 6: *(float*)(aux + 0x18) = v; break;
        case 7: *(float*)(aux + 0x1c) = v; break;
        case 8: *(float*)(aux + 0x20) = v; break;
        case 9: *(float*)(aux + 0x24) = v; break;
    }
}

float Flexi::IFVGetf(long id) {
    if (kind == 0) {
        switch (id) {
            case 0: break;
            case 1: return *(float*)(aux + 0x4);
            case 2: return *(float*)(aux + 0x8);
            case 3: return *(float*)(aux + 0xc);
            case 4: return *(float*)(aux + 0x10);
            case 5: return *(float*)(aux + 0x14);
            case 6: return *(float*)(aux + 0x18);
            case 7: return *(float*)(aux + 0x1c);
            case 8: return *(float*)(aux + 0x20);
            case 9: return *(float*)(aux + 0x24);
        }
    }
    return lbl_8054F060;
}
