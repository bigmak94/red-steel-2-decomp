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
    float f_InitTriggerClock(void* arg);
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

// SNL trigger / track / record layouts (used by fn_8015F62C and f_InitTriggerClock).
struct SLib_Clock {
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual unsigned long Time(long);
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void* Track();
};
struct SNL_Trig {
    char p0[4];
    unsigned short type;
    unsigned short mod;
    unsigned long key;
    char p1[0x1c];
    float a;
    char p2[0x14];
    float b;
};
struct SLib_Rec {
    unsigned long p0;
    unsigned long time;
    unsigned long p8;
    unsigned long key;
    unsigned long val;
};
struct SLib_Trk {
    char p0[0x4c];
    unsigned long count;
    char* recs;
    unsigned short* idx;
    char p1[0xc];
    unsigned long base;
};
#define SLIB_REC(t, j) ((SLib_Rec*)((t)->recs + (unsigned long)(t)->idx[(j)] * 0x14))

// ---- SNL state machine (fn_8015F62C, Apply) -------------------------------------------------------------------------
// SNL layout used here: +0x24 link, +0x28 state (1 idle, 2 start, 3 fade, 4 stopped, 5 playing), +0x2c level,
// +0x30 / +0x34 float timers, +0x38 / +0x3c trigger times, +0x40 track, +0x44 / +0x48 / +0x4c handles, +0x50 / +0x54
// / +0x5c / +0x60 / +0x68 / +0x80 / +0x84 / +0x8c SLib instance slots, +0x58 / +0x64 last volumes, +0x74 / +0x78 / +0x7c
// / +0x88 / +0x94 accumulators, +0x98 position vector. SNL_Rec (fn_8015E7DC result): +0xc curve, +0x10 / +0x14 / +0x18
// floats, +0x24 curve, +0x28 / +0x2c floats, +0x30 curve, +0x34 / +0x38 / +0x40 floats.
struct SNL_NV {
    virtual void n0();
    virtual void n1();
    virtual void n2();
    virtual void n3();
    virtual void n4();
};
struct SNL_Rec {
    char p0[0xc];
    MTH_tt_Curve* c0c;
    float f10;
    float f14;
    float f18;
    char p1[8];
    MTH_tt_Curve* c24;
    float f28;
    float f2c;
    MTH_tt_Curve* c30;
    float f34;
    float f38;
    char p2[4];
    float f40;
};
extern "C" void* fn_8015E7DC(void* link, unsigned long a, unsigned long b);
extern "C" void fn_801C6F48(float v);
#define FLT(p, o) (*(float*)((char*)(p) + (o)))

// NONMATCHING: 92% state machine logic follows the asm; register allocation and state dispatch layout differ
extern "C" void fn_8015F62C(char* self) {
    if (PTR(self, 0x24)) {
        if (PTR(self, 0x68) && fn_80091ED0(PTR(self, 0x68)) == 0) {
            ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x68));
            PTR(self, 0x68) = 0;
        }
        if (PTR(self, 0x80) || PTR(self, 0x8c)) {
            float t = FLT(self, 0x34) + FLT(lbl_8054E004, 0x9d4);
            FLT(self, 0x34) = t;
            char* i80 = PTR(self, 0x80);
            if (i80) {
                if ((long)U32(i80, 0x1e4) <= -10000 || U32(self, 0x78) == 0) {
                    ((SNL_VS*)lbl_8054E004)->s4(i80);
                    if (PTR(self, 0x84)) ((SNL_VS*)lbl_8054E004)->s5(PTR(self, 0x84), 0);
                    PTR(self, 0x84) = 0;
                    PTR(self, 0x80) = 0;
                } else {
                    long ex = (long)((float)(long)U32(self, 0x78) * t + 0.5f);
                    U32(i80, 0x78) = U32(i80, 0x78) + (U32(self, 0x88) + ex);
                }
            }
            char* i8c = PTR(self, 0x8c);
            if (i8c) {
                if ((long)U32(i8c, 0x1e4) <= -10000 || U32(self, 0x78) == 0) {
                    ((SNL_VS*)lbl_8054E004)->s4(i8c);
                    PTR(self, 0x8c) = 0;
                } else {
                    long ex = (long)((float)(long)U32(self, 0x78) * t + 0.5f);
                    U32(i8c, 0x78) = U32(i8c, 0x78) + (U32(self, 0x94) + ex);
                }
            }
        }
        unsigned long st = U32(self, 0x28);
        if (st == 1 || st == 4 || st == 5) {
            if (PTR(self, 0x50) && fn_80091ED0(PTR(self, 0x50)) == 0) {
                ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x50));
                PTR(self, 0x50) = 0;
            }
            if (PTR(self, 0x54) && fn_80091ED0(PTR(self, 0x54)) == 0) {
                ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x54));
                PTR(self, 0x54) = 0;
            }
            if (PTR(self, 0x5c) && fn_80091ED0(PTR(self, 0x5c)) == 0) {
                ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x5c));
                PTR(self, 0x5c) = 0;
            }
            if (PTR(self, 0x60) && fn_80091ED0(PTR(self, 0x60)) == 0) {
                ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x60));
                PTR(self, 0x60) = 0;
            }
            if (st != 1 && PTR(self, 0x50) == 0 && PTR(self, 0x5c) == 0) ((SNL_NV*)self)->n4();
            if (st == 5 && PTR(self, 0x50)) {
                SNL_Rec* rec = (SNL_Rec*)fn_8015E7DC(PTR(self, 0x24), U32(self, 0x44), U32(self, 0x4c));
                if (!rec) {
                    ((SNL_NV*)self)->n4();
                } else {
                    float t5 = FLT(self, 0x30) + FLT(lbl_8054E004, 0x9d4);
                    FLT(self, 0x30) = t5;
                    if (t5 > rec->f18) {
                        U32(self, 0x28) = 1;
                    } else {
                        long v = (long)U32(self, 0x74) + (long)((float)(long)U32(self, 0x7c) * t5 + 0.5f);
                        U32(self, 0x58) = (unsigned long)v;
                        U32(PTR(self, 0x50), 0x78) = U32(PTR(self, 0x50), 0x78) + (unsigned long)v;
                    }
                }
            }
        } else if (st == 2 || st == 3) {
            float timer = FLT(lbl_8054E004, 0x9d4);
            SNL_Rec* rec = (SNL_Rec*)fn_8015E7DC(PTR(self, 0x24), U32(self, 0x44), U32(self, 0x48));
            if (!rec) {
                ((SNL_NV*)self)->n4();
            } else {
                if (st == 3) {
                    if (!(FLT(self, 0x2c) - rec->f10 >= 0.0f)) {
                        if (PTR(self, 0x54) && fn_80091ED0(PTR(self, 0x54))) {
                            ((SNL_VS*)lbl_8054E004)->s5(PTR(self, 0x54), 0);
                            PTR(self, 0x54) = 0;
                        }
                    }
                    FLT(self, 0x2c) = FLT(self, 0x2c) + timer;
                } else {
                    if (PTR(self, 0x50)) {
                        unsigned long cur = ((SLib_Clock*)PTR(self, 0x50))->Time(0);
                        unsigned long rate = U32(PTR(self, 0x50), 0x1e8);
                        SLib_Trk* trk = (SLib_Trk*)((SLib_Clock*)PTR(self, 0x50))->Track();
                        long delta = (long)(U32(self, 0x38) - cur);
                        long adv = (long)(timer * (float)rate + 0.5f);
                        unsigned long t38 = U32(self, 0x38);
                        unsigned long t3c = U32(self, 0x3c);
                        if (t38 < t3c && cur >= t3c) {
                            FLT(self, 0x2c) = -(float)(unsigned long)((unsigned long)delta + trk->base) / (float)rate;
                        } else if (U32(self, 0x40) != (unsigned long)trk || delta <= adv) {
                            FLT(self, 0x2c) = 0.0f;
                            U32(self, 0x28) = 3;
                        } else {
                            FLT(self, 0x2c) = -(float)(unsigned long)delta / (float)rate;
                        }
                    }
                    if (PTR(self, 0x5c)) fn_801C6F48(timer + (rec->f28 - FLT(self, 0x2c)));
                    if (U32(self, 0x60)) fn_801C6F48(timer + (rec->f28 - FLT(self, 0x2c)));
                    if (PTR(self, 0x68)) fn_801C6F48(timer + (rec->f40 - FLT(self, 0x2c)));
                }
                if (PTR(self, 0x50)) {
                    long v1 = ((SNL*)self)->i_GetVolume(FLT(self, 0x2c) - rec->f10, rec->f14, rec->c0c, 0);
                    U32(self, 0x58) = (unsigned long)v1;
                    U32(PTR(self, 0x50), 0x78) = U32(PTR(self, 0x50), 0x78) + (unsigned long)v1;
                    long v2 = ((SNL*)self)->i_GetVolume(FLT(self, 0x2c) - rec->f34, rec->f38, rec->c30, 0);
                    U32(PTR(self, 0x50), 0x94) = U32(PTR(self, 0x50), 0x94) + (unsigned long)v2;
                    U32(PTR(self, 0x50), 0x98) = U32(PTR(self, 0x50), 0x98) + (unsigned long)v2;
                    U32(PTR(self, 0x50), 0x9c) = U32(PTR(self, 0x50), 0x9c) + (unsigned long)v2;
                    U32(PTR(self, 0x50), 0xa0) = U32(PTR(self, 0x50), 0xa0) + (unsigned long)v2;
                    if (rec->c0c) {
                        float key = U32(rec, 0x14) != 0 ? rec->f14 : ((float*)rec->c0c)[1];
                        if (!(FLT(self, 0x2c) - rec->f10 >= key)) {
                            U32(PTR(self, 0x50), 0x44) = (unsigned long)-10000;
                            ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x50));
                            PTR(self, 0x50) = 0;
                        }
                    } else {
                        if (!(FLT(self, 0x2c) >= rec->f10)) {
                            U32(PTR(self, 0x50), 0x44) = (unsigned long)-10000;
                            ((SNL_VS*)lbl_8054E004)->s4(PTR(self, 0x50));
                            PTR(self, 0x50) = 0;
                        }
                    }
                }
                if (PTR(self, 0x5c)) {
                    long v3 = ((SNL*)self)->i_GetVolume(FLT(self, 0x2c) - rec->f28, rec->f2c, rec->c24, 0);
                    U32(self, 0x64) = (unsigned long)v3;
                    U32(PTR(self, 0x5c), 0x78) = U32(PTR(self, 0x5c), 0x78) + (unsigned long)v3;
                }
                if (!PTR(self, 0x50)) {
                    if (rec->c24) {
                        float key = U32(rec, 0x2c) != 0 ? rec->f2c : ((float*)rec->c24)[1];
                        if ((FLT(self, 0x2c) - rec->f28) > key) {
                            U32(self, 0x44) = U32(self, 0x48);
                            U32(self, 0x48) = 0xffffffff;
                            PTR(self, 0x50) = PTR(self, 0x5c);
                            PTR(self, 0x54) = PTR(self, 0x60);
                            PTR(self, 0x5c) = 0;
                            PTR(self, 0x60) = 0;
                            U32(self, 0x28) = 1;
                        }
                    } else if (FLT(self, 0x2c) > rec->f28) {
                        U32(self, 0x44) = U32(self, 0x48);
                        U32(self, 0x48) = 0xffffffff;
                        PTR(self, 0x50) = PTR(self, 0x5c);
                        PTR(self, 0x54) = PTR(self, 0x60);
                        PTR(self, 0x5c) = 0;
                        PTR(self, 0x60) = 0;
                        U32(self, 0x28) = 1;
                    }
                }
            }
        }
        if (PTR(self, 0x5c)) ((SNL_VS*)PTR(self, 0x5c))->s8(self + 0x98);
        if (PTR(self, 0x50)) ((SNL_VS*)PTR(self, 0x50))->s8(self + 0x98);
        if (PTR(self, 0x68)) ((SNL_VS*)PTR(self, 0x68))->s8(self + 0x98);
        if (PTR(self, 0x80)) ((SNL_VS*)PTR(self, 0x80))->s8(self + 0x98);
        if (PTR(self, 0x8c)) ((SNL_VS*)PTR(self, 0x8c))->s8(self + 0x98);
    }
}

// ---- SNL trigger clock ------------------------------------------------------------------------------------------------
// Trigger record (arg): +4 u16 type (1 = search the track's timeline, 2 = track base time), +6 u16 modulus, +8 key
// (0 = any), +0x28 / +0x40 float window bounds. Clock object (SNL +0x50): slot 6 = current time, slot 17 = the playing
// track, +0x10 enable word, +0x1e8 rate. Track: +0x4c count, +0x50 record base, +0x54 u16 index table, +0x64 base time.
// Record (0x14 bytes): +4 time, +0xc key, +0x10 value.

// NONMATCHING: 89.8% logic follows the asm; fmin select (fsel) and the bsearch/loop layout differ
float SNL::f_InitTriggerClock(void* arg) {
    char* self = (char*)this;
    SNL_Trig* tr = (SNL_Trig*)arg;
    if (!PTR(self, 0x50)) return lbl_8054F060;
    if (tr->type == 1) {
        unsigned long rate = U32(PTR(self, 0x50), 0x1e8);
        unsigned long r29 = 0;
        SLib_Trk* inst = (SLib_Trk*)((SLib_Clock*)PTR(self, 0x50))->Track();
        float fmin = (tr->b - tr->a >= 0.0f) ? tr->a : tr->b;
        if (!inst || inst->count == 0) return lbl_8054F060;
        unsigned long cur = ((SLib_Clock*)PTR(self, 0x50))->Time(0);
        long k = -1;
        if (inst->count != 0) {
            if (cur <= SLIB_REC(inst, 0)->time) {
                k = 0;
            } else if (cur >= SLIB_REC(inst, inst->count - 1)->time) {
                k = -1;
            } else {
                unsigned long lo = 0;
                unsigned long hi = inst->count;
                while (hi - lo > 1) {
                    unsigned long mid = (hi + lo) >> 1;
                    unsigned long m = (unsigned long)((long)(SLIB_REC(inst, mid)->time - cur) >> 31);
                    lo = (mid & m) | (lo & ~m);
                    hi = (hi & m) | (mid & ~m);
                }
                k = (long)hi;
            }
        }
        unsigned long j = (unsigned long)k;
        if (j < inst->count) {
            for (unsigned long ctr = inst->count - j; ctr != 0; ctr--, j++) {
                SLib_Rec* rec = SLIB_REC(inst, j);
                if (rec->time <= cur) continue;
                if (tr->key != 0 && rec->key != tr->key) continue;
                if (tr->mod != 0 && rec->val % (unsigned long)tr->mod != 0) continue;
                r29 = j;
                float v = -((float)(rec->time - cur) / (float)rate);
                if (!(v > fmin)) {
                    U32(self, 0x40) = (unsigned long)inst;
                    U32(self, 0x38) = rec->time;
                    U32(self, 0x3c) = cur;
                    return v;
                }
            }
        }
        if (U32(PTR(self, 0x50), 0x10) == 0) return lbl_8054F060;
        for (unsigned long j = 0; j < r29 + 1; j++) {
            SLib_Rec* rec = SLIB_REC(inst, j);
            if (tr->key != 0 && rec->key != tr->key) continue;
            if (tr->mod != 0 && rec->val % (unsigned long)tr->mod != 0) continue;
            float v = -((float)(rec->time + (inst->base - cur)) / (float)rate);
            if (!(v > fmin)) {
                U32(self, 0x38) = rec->time;
                U32(self, 0x40) = (unsigned long)inst;
                U32(self, 0x3c) = cur;
                return v;
            }
        }
        return lbl_8054F060;
    }
    if (tr->type == 2) {
        SLib_Trk* inst = (SLib_Trk*)((SLib_Clock*)PTR(self, 0x50))->Track();
        if (!inst) return lbl_8054F060;
        unsigned long rate = U32(PTR(self, 0x50), 0x1e8);
        U32(self, 0x40) = (unsigned long)inst;
        U32(self, 0x38) = inst->base;
        U32(self, 0x3c) = ((SLib_Clock*)PTR(self, 0x50))->Time(0);
        return -((float)(U32(self, 0x38) - U32(self, 0x3c)) / (float)rate);
    }
    return lbl_8054F060;
}

// Not decompiled yet: fn_8015FF68 (i_StartRq, 3208 bytes), ApplyMorph (1008 bytes, morph blend, 0x790 frame).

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
