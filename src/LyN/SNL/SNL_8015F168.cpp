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
    virtual char* s3(void* snd, long flags, void (*cb)(void*, char*), void* a, void* b);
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
    unsigned long pu_GetEntryIdx(unsigned long key);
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
// floats, +0x24 curve, +0x28 / +0x2c floats, +0x30 curve, +0x34 / +0x38 / +0x40 floats, +0x1c fade-out time,
// +0x3c one-shot sound (started into slot +0x68).
// SNL_D below is the same layout as real members: fields reached through PTR()/U32() offset macros get their address
// CSE'd into a saved register (addi rX, self, 0x88), which the original never does.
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
    float f1c;
    char p1[4];
    MTH_tt_Curve* c24;
    float f28;
    float f2c;
    MTH_tt_Curve* c30;
    float f34;
    float f38;
    void* snd3;
    float f40;
};
extern "C" void* fn_8015E7DC(void* link, unsigned long a, unsigned long b);
extern "C" void fn_801C6F48(void* inst, float delay);
#define FLT(p, o) (*(float*)((char*)(p) + (o)))

struct SNL_D {
    char p0[0x24];
    char* p24;
    long u28;
    float f2c;
    float f30;
    float f34;
    unsigned long u38;
    unsigned long u3c;
    unsigned long u40;
    unsigned long u44;
    unsigned long u48;
    unsigned long u4c;
    char* p50;
    char* p54;
    unsigned long u58;
    char* p5c;
    char* p60;
    unsigned long u64;
    char* p68;
    unsigned long u6c;
    unsigned long u70;
    unsigned long u74;
    unsigned long u78;
    unsigned long u7c;
    char* p80;
    char* p84;
    unsigned long u88;
    char* p8c;
    unsigned long u90;
    unsigned long u94;
};

// Per-frame update. State 1 / 4 / 5: drop finished instances, notify (slot 4) when nothing plays, ramp the volume of
// state 5 (cross-fade out). State 2 / 3: follow the trigger clock of the queued track (state 3 once the trigger time
// is reached, delay of the queued instances = dt + start offset - clock), apply the curves and swap the queued pair
// into the current slots once the fade-in curve is done.
// NONMATCHING: 99.8% logic verified block by block; two scratch registers (trigger delta / +0x3c) swapped
extern "C" void fn_8015F62C(char* self) {
    SNL_D* s = (SNL_D*)self;
    if (s->p24) {
        if (s->p68 && fn_80091ED0(s->p68) == 0) {
            ((SNL_VS*)lbl_8054E004)->s4(s->p68);
            s->p68 = 0;
        }
        if (s->p80 || s->p8c) {
            s->f34 = s->f34 + FLT(lbl_8054E004, 0x9d4);
            if (s->p80) {
                if ((long)U32(s->p80, 0x1e4) <= -10000 || s->u78 == 0) {
                    ((SNL_VS*)lbl_8054E004)->s4(s->p80);
                    if (s->p84) ((SNL_VS*)lbl_8054E004)->s5(s->p84, 0);
                    s->p84 = 0;
                    s->p80 = 0;
                } else {
                    long ex = s->u88 + (long)((float)(long)s->u78 * s->f34 + 0.5f);
                    U32(s->p80, 0x78) = U32(s->p80, 0x78) + ex;
                }
            }
            if (s->p8c) {
                if ((long)U32(s->p8c, 0x1e4) <= -10000 || s->u78 == 0) {
                    ((SNL_VS*)lbl_8054E004)->s4(s->p8c);
                    s->p8c = 0;
                } else {
                    long ex = s->u94 + (long)((float)(long)s->u78 * s->f34 + 0.5f);
                    U32(s->p8c, 0x78) = U32(s->p8c, 0x78) + ex;
                }
            }
        }
        switch (s->u28) {
        case 1:
        case 4:
        case 5:
            if (s->p50 && fn_80091ED0(s->p50) == 0) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p50);
                s->p50 = 0;
            }
            if (s->p54 && fn_80091ED0(s->p54) == 0) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p54);
                s->p54 = 0;
            }
            if (s->p5c && fn_80091ED0(s->p5c) == 0) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p5c);
                s->p5c = 0;
            }
            if (s->p60 && fn_80091ED0(s->p60) == 0) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p60);
                s->p60 = 0;
            }
            if (s->u28 != 1 && !s->p50 && !s->p5c) ((SNL_NV*)self)->n4();
            if (s->u28 == 5 && s->p50) {
                SNL_Rec* rec = (SNL_Rec*)fn_8015E7DC(s->p24, s->u44, s->u4c);
                if (!rec) {
                    ((SNL_NV*)self)->n4();
                } else {
                    float t5 = s->f30 + FLT(lbl_8054E004, 0x9d4);
                    s->f30 = t5;
                    if (t5 > rec->f18) {
                        s->u28 = 1;
                    } else {
                        long v = (long)s->u74 + (long)((float)(long)s->u7c * t5 + 0.5f);
                        s->u58 = (unsigned long)v;
                        U32(s->p50, 0x78) = U32(s->p50, 0x78) + (unsigned long)v;
                    }
                }
            }
            break;
        case 2:
        case 3: {
            float dt = FLT(lbl_8054E004, 0x9d4);
            SNL_Rec* rec = (SNL_Rec*)fn_8015E7DC(s->p24, s->u44, s->u48);
            if (!rec) {
                ((SNL_NV*)self)->n4();
                break;
            }
            if (s->u28 == 3) {
                if (s->f2c - rec->f10 >= 0.0f && s->p54 && fn_80091ED0(s->p54)) {
                    ((SNL_VS*)lbl_8054E004)->s5(s->p54, 0);
                    s->p54 = 0;
                }
                s->f2c = s->f2c + dt;
            } else {
                if (s->p50) {
                    unsigned long cur = ((SLib_Clock*)s->p50)->Time(0);
                    unsigned long rate = U32(s->p50, 0x1e8);
                    SLib_Trk* trk = (SLib_Trk*)((SLib_Clock*)s->p50)->Track();
                    long delta = (long)(s->u38 - cur);
                    long adv = (long)(dt * (float)rate + 0.5f);
                    if (s->u38 < s->u3c) {
                        if (cur >= s->u3c) {
                            s->f2c = -(float)(unsigned long)((unsigned long)delta + trk->base) / (float)rate;
                        } else if (s->u40 != (unsigned long)trk || delta <= adv) {
                            s->f2c = dt = 0.0f;
                            s->u28 = 3;
                        } else {
                            s->f2c = -(float)(unsigned long)delta / (float)rate;
                        }
                    } else {
                        if (s->u40 != (unsigned long)trk || delta <= adv) {
                            s->f2c = dt = 0.0f;
                            s->u28 = 3;
                        } else {
                            s->f2c = -(float)(unsigned long)delta / (float)rate;
                        }
                    }
                }
                if (s->p5c) fn_801C6F48(s->p5c, dt + (rec->f28 - s->f2c));
                if (s->p60) fn_801C6F48(s->p60, dt + (rec->f28 - s->f2c));
                if (s->p68) fn_801C6F48(s->p68, dt + (rec->f40 - s->f2c));
            }
            if (s->p50) {
                long v1 = ((SNL*)self)->i_GetVolume(s->f2c - rec->f10, rec->f14, rec->c0c, 0);
                s->u58 = (unsigned long)v1;
                U32(s->p50, 0x78) = U32(s->p50, 0x78) + (unsigned long)v1;
                long v2 = ((SNL*)self)->i_GetVolume(s->f2c - rec->f34, rec->f38, rec->c30, 0);
                U32(s->p50, 0x94) = U32(s->p50, 0x94) + (unsigned long)v2;
                U32(s->p50, 0x98) = U32(s->p50, 0x98) + (unsigned long)v2;
                U32(s->p50, 0x9c) = U32(s->p50, 0x9c) + (unsigned long)v2;
                U32(s->p50, 0xa0) = U32(s->p50, 0xa0) + (unsigned long)v2;
                if (rec->c0c) {
                    float key = U32(rec, 0x14) != 0 ? rec->f14 : ((float*)rec->c0c)[1];
                    if (s->f2c - rec->f10 >= key) {
                        U32(s->p50, 0x44) = (unsigned long)-10000;
                        ((SNL_VS*)lbl_8054E004)->s4(s->p50);
                        s->p50 = 0;
                    }
                } else if (s->f2c >= rec->f10) {
                    U32(s->p50, 0x44) = (unsigned long)-10000;
                    ((SNL_VS*)lbl_8054E004)->s4(s->p50);
                    s->p50 = 0;
                }
            }
            if (s->p5c) {
                long v3 = ((SNL*)self)->i_GetVolume(s->f2c - rec->f28, rec->f2c, rec->c24, 0);
                s->u64 = (unsigned long)v3;
                U32(s->p5c, 0x78) = U32(s->p5c, 0x78) + (unsigned long)v3;
            }
            if (!s->p50) {
                if (rec->c24) {
                    float key = U32(rec, 0x2c) != 0 ? rec->f2c : ((float*)rec->c24)[1];
                    if (s->f2c - rec->f28 > key && !s->p50) {
                        s->u44 = s->u48;
                        s->u48 = 0xffffffff;
                        s->p50 = s->p5c;
                        s->p54 = s->p60;
                        s->p5c = 0;
                        s->p60 = 0;
                        s->u28 = 1;
                    }
                } else if (s->f2c > rec->f28) {
                    s->u44 = s->u48;
                    s->u48 = 0xffffffff;
                    s->p50 = s->p5c;
                    s->p54 = s->p60;
                    s->p5c = 0;
                    s->p60 = 0;
                    s->u28 = 1;
                }
            }
            break;
        }
        }
        if (s->p5c) ((SNL_VS*)s->p5c)->s8(self + 0x98);
        if (s->p50) ((SNL_VS*)s->p50)->s8(self + 0x98);
        if (s->p68) ((SNL_VS*)s->p68)->s8(self + 0x98);
        if (s->p80) ((SNL_VS*)s->p80)->s8(self + 0x98);
        if (s->p8c) ((SNL_VS*)s->p8c)->s8(self + 0x98);
    }
}

// ---- SNL start request (fn_8015FF68) ---------------------------------------------------------------------------------
// Starts the link entry selected by key. Entry (SNL_LinkD::entries[idx]): +0 sound, +4 second sound (paired loop),
// +0xc key of the entry chained after it. With a sound: state 0 / 4 starts it at once (slots +0x50 / +0x54, state 1);
// state 1 / 5 queues it as the next track (slots +0x5c / +0x60) synchronised on the trigger clock and cross-faded
// with the current one (state 2 when the clock is still before the trigger, else 3); state 2 / 3 (already fading)
// moves the fading pair to the fade-out slots +0x80 / +0x84, computes the fade-out / fade-in rates and restarts
// on the chained entry (state 5). Without a sound only the bookkeeping is done (and the +0x68 one-shot is started).
// Returns the instance started (or 0).
struct SNL_Entry {
    void* snd;
    void* snd2;
    char p8[4];
    unsigned long next;
};
struct SNL_LinkD {
    char p0[4];
    unsigned long count;
    SNL_Entry** entries;
};
// Virtual shape of an SLib instance: slot 27 (vptr + 0x74) starts playback.
struct SLib_VI {
    virtual void i0();
    virtual void i1();
    virtual void i2();
    virtual void i3();
    virtual void i4();
    virtual void i5();
    virtual void i6();
    virtual void i7();
    virtual void i8();
    virtual void i9();
    virtual void i10();
    virtual void i11();
    virtual void i12();
    virtual void i13();
    virtual void i14();
    virtual void i15();
    virtual void i16();
    virtual void i17();
    virtual void i18();
    virtual void i19();
    virtual void i20();
    virtual void i21();
    virtual void i22();
    virtual void i23();
    virtual void i24();
    virtual void i25();
    virtual void i26();
    virtual void Play(long a, long b);
};
#define SNL_ENTRY(s, i) (((SNL_LinkD*)(s)->p24)->entries[(i)])
#define SNL_NEW(snd) ((SNL_VS*)lbl_8054E004)->s3((snd), 0x22, fn_8015F560, self, self)

extern "C" char* fn_8015FF68(char* self, unsigned long key) {
    SNL_D* s = (SNL_D*)self;
    SNL_Rec* rec;
    unsigned long idx;
    if (!s->p24) return 0;
    idx = ((SNL_Link*)s->p24)->pu_GetEntryIdx(key);
    if (idx >= ((SNL_LinkD*)s->p24)->count) return 0;
    if (SNL_ENTRY(s, idx)->snd) {
        switch (s->u28) {
        case 0:
        case 4:
            if (s->p50) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p50);
                s->p50 = 0;
                if (s->p54) {
                    ((SNL_VS*)lbl_8054E004)->s5(s->p54, 0);
                    s->p54 = 0;
                }
            }
            if (s->p5c) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p5c);
                s->p5c = 0;
                if (s->p60) {
                    ((SNL_VS*)lbl_8054E004)->s5(s->p60, 0);
                    s->p60 = 0;
                }
            }
            s->p50 = SNL_NEW(SNL_ENTRY(s, idx)->snd);
            s->u58 = 0;
            if (!s->p50) return 0;
            if (SNL_ENTRY(s, idx)->snd2) s->p54 = SNL_NEW(SNL_ENTRY(s, idx)->snd2);
            ((SLib_VI*)s->p50)->Play(1, 1);
            s->u44 = idx;
            s->f2c = 0.0f;
            s->p5c = 0;
            s->u48 = 0xffffffff;
            s->u28 = 1;
            return s->p50;
        case 1:
        case 5: {
            rec = (SNL_Rec*)fn_8015E7DC(s->p24, s->u44, idx);
            if (!rec) return 0;
            if (s->p5c) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p5c);
                s->p5c = 0;
                if (s->p60) {
                    ((SNL_VS*)lbl_8054E004)->s5(s->p60, 0);
                    s->p60 = 0;
                }
            }
            s->f2c = ((SNL*)self)->f_InitTriggerClock(rec);
            s->p5c = SNL_NEW(SNL_ENTRY(s, idx)->snd);
            s->u64 = 0;
            if (!s->p5c) return 0;
            if (SNL_ENTRY(s, idx)->snd2) s->p60 = SNL_NEW(SNL_ENTRY(s, idx)->snd2);
            ((SLib_VI*)s->p5c)->Play(1, 1);
            float t = rec->f28 - s->f2c;
            fn_801C6F48(s->p5c, t);
            if (s->p60) fn_801C6F48(s->p60, t);
            if (rec->snd3) {
                s->p68 = SNL_NEW(rec->snd3);
                if (s->p68) fn_801C6F48(s->p68, rec->f40 - s->f2c);
            }
            s->u48 = idx;
            if (s->p50) {
                long v1 = ((SNL*)self)->i_GetVolume(s->f2c - rec->f10, rec->f14, rec->c0c, 0);
                s->u58 = (unsigned long)v1;
                U32(s->p50, 0x78) += (unsigned long)v1;
                long v2 = ((SNL*)self)->i_GetVolume(s->f2c - rec->f34, rec->f38, rec->c30, 0);
                U32(s->p50, 0x94) += (unsigned long)v2;
                U32(s->p50, 0x98) += (unsigned long)v2;
                U32(s->p50, 0x9c) += (unsigned long)v2;
                U32(s->p50, 0xa0) += (unsigned long)v2;
            }
            long v3 = ((SNL*)self)->i_GetVolume(s->f2c - rec->f28, rec->f2c, rec->c24, 0);
            s->u64 = (unsigned long)v3;
            U32(s->p5c, 0x78) += (unsigned long)v3;
            if (s->f2c < 0.0f) s->u28 = 2;
            else s->u28 = 3;
            return s->p5c;
        }
        case 2:
        case 3: {
            if (s->p80) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p80);
                if (s->p84) ((SNL_VS*)lbl_8054E004)->s4(s->p84);
                s->p84 = 0;
                s->p80 = 0;
            }
            if (s->p8c && fn_801C828C(lbl_8054E004, s->p8c)) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p8c);
                s->p8c = 0;
            }
            unsigned long cur = s->u44;
            if (idx == cur) {
                s->p80 = s->p5c;
                s->u88 = s->u64;
                s->p84 = s->p60;
                s->p5c = 0;
                s->p60 = 0;
                s->u4c = s->u48;
                s->u48 = 0xffffffff;
            } else {
                s->p80 = s->p50;
                s->u88 = s->u58;
                s->p84 = s->p54;
                s->u4c = cur;
                s->p50 = s->p5c;
                s->u58 = s->u64;
                s->p54 = s->p60;
                s->u44 = s->u48;
                s->p5c = 0;
                s->p60 = 0;
                s->u48 = 0xffffffff;
            }
            s->p8c = s->p68;
            s->u94 = s->u70;
            s->p68 = 0;
            s->f34 = 0.0f;
            if (s->p80) {
                SNL_Rec* r = (SNL_Rec*)fn_8015E7DC(s->p24, s->u44, s->u4c);
                if (r && r->f1c) {
                    s->u78 = (unsigned long)(long)(0.5f + (float)(-10000 - (long)s->u88) / r->f1c);
                } else {
                    s->u78 = 0;
                }
            }
            s->f30 = 0.0f;
            if (s->p50) {
                SNL_Rec* r = (SNL_Rec*)fn_8015E7DC(s->p24, s->u44, s->u4c);
                if (r && r->f18) {
                    long v = (long)s->u58;
                    s->u74 = (unsigned long)v;
                    s->u7c = (unsigned long)-(long)(0.5f + (float)v / r->f18);
                } else {
                    s->u7c = 0;
                }
            }
            s->u28 = 5;
            return fn_8015FF68(self, SNL_ENTRY(s, idx)->next);
        }
        default:
            s->u28 = 0;
            return 0;
        }
    } else {
        switch (s->u28) {
        case 0:
            if (s->p50) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p50);
                s->p50 = 0;
                if (s->p54) {
                    ((SNL_VS*)lbl_8054E004)->s5(s->p54, 0);
                    s->p54 = 0;
                }
            }
            if (s->p5c) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p5c);
                s->p5c = 0;
                if (s->p60) {
                    ((SNL_VS*)lbl_8054E004)->s5(s->p60, 0);
                    s->p60 = 0;
                }
            }
            s->p50 = 0;
            s->p54 = 0;
            s->u58 = 0;
            s->u44 = idx;
            s->f2c = 0.0f;
            s->p5c = 0;
            s->u48 = 0xffffffff;
            s->u28 = 1;
            return 0;
        case 1:
        case 5: {
            rec = (SNL_Rec*)fn_8015E7DC(s->p24, s->u44, idx);
            if (!rec) return 0;
            s->f2c = ((SNL*)self)->f_InitTriggerClock(rec);
            if (s->p5c) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p5c);
                s->p5c = 0;
                if (s->p60) {
                    ((SNL_VS*)lbl_8054E004)->s5(s->p60, 0);
                    s->p60 = 0;
                }
            }
            s->p5c = 0;
            s->p60 = 0;
            s->u64 = 0;
            if (rec->snd3) {
                s->p68 = SNL_NEW(rec->snd3);
                if (s->p68) fn_801C6F48(s->p68, rec->f40 - s->f2c);
            }
            s->u48 = idx;
            if (s->p50) {
                long v1 = ((SNL*)self)->i_GetVolume(s->f2c - rec->f10, rec->f14, rec->c0c, 0);
                s->u58 = (unsigned long)v1;
                U32(s->p50, 0x78) += (unsigned long)v1;
                long v2 = ((SNL*)self)->i_GetVolume(s->f2c - rec->f34, rec->f38, rec->c30, 0);
                U32(s->p50, 0x94) += (unsigned long)v2;
                U32(s->p50, 0x98) += (unsigned long)v2;
                U32(s->p50, 0x9c) += (unsigned long)v2;
                U32(s->p50, 0xa0) += (unsigned long)v2;
            }
            if (s->f2c < 0.0f) s->u28 = 2;
            else s->u28 = 3;
            return s->p5c;
        }
        case 2:
        case 3: {
            if (s->p80) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p80);
                if (s->p84) ((SNL_VS*)lbl_8054E004)->s4(s->p84);
                s->p84 = 0;
                s->p80 = 0;
            }
            if (s->p8c) {
                ((SNL_VS*)lbl_8054E004)->s4(s->p8c);
                s->p8c = 0;
            }
            unsigned long cur = s->u44;
            if (idx == cur) {
                s->p80 = s->p5c;
                s->u88 = s->u64;
                s->p84 = s->p60;
                s->p5c = 0;
                s->p60 = 0;
                s->u4c = s->u48;
                s->u48 = 0xffffffff;
            } else {
                s->p80 = s->p50;
                s->u88 = s->u58;
                s->p84 = s->p54;
                s->u4c = cur;
                s->p50 = s->p5c;
                s->u58 = s->u64;
                s->p54 = s->p60;
                s->u44 = s->u48;
                s->p5c = 0;
                s->p60 = 0;
                s->u48 = 0xffffffff;
            }
            s->p8c = s->p68;
            s->u94 = s->u70;
            s->p68 = 0;
            s->f34 = 0.0f;
            if (s->p80) {
                SNL_Rec* r = (SNL_Rec*)fn_8015E7DC(s->p24, s->u44, s->u4c);
                if (r && r->f1c) {
                    s->u78 = (unsigned long)(long)(0.5f + (float)(-10000 - (long)s->u88) / r->f1c);
                } else {
                    s->u78 = 0;
                }
            }
            s->f30 = 0.0f;
            if (s->p50) {
                SNL_Rec* r = (SNL_Rec*)fn_8015E7DC(s->p24, s->u44, s->u4c);
                if (r && r->f18) {
                    long v = (long)s->u58;
                    s->u74 = (unsigned long)v;
                    s->u7c = (unsigned long)-(long)(0.5f + (float)v / r->f18);
                } else {
                    s->u7c = 0;
                }
            }
            s->u28 = 5;
            return fn_8015FF68(self, SNL_ENTRY(s, idx)->next);
        }
        default:
            s->u28 = 0;
            return 0;
        }
    }
}

// ---- SNL trigger clock ------------------------------------------------------------------------------------------------
// Trigger record (arg): +4 u16 type (1 = search the track's timeline, 2 = track base time), +6 u16 modulus, +8 key
// (0 = any), +0x28 / +0x40 float window bounds. Clock object (SNL +0x50): slot 6 = current time, slot 17 = the playing
// track, +0x10 enable word, +0x1e8 rate. Track: +0x4c count, +0x50 record base, +0x54 u16 index table, +0x64 base time.
// Record (0x14 bytes): +4 time, +0xc key, +0x10 value.

// Index of the first record of the track at or after time cur (-1 when cur is past the last one): branch-free
// binary search over the u16 index table.
inline __attribute__((always_inline)) long SLib_TrkFind(SLib_Trk* t, unsigned long cur) {
    long k = -1;
    unsigned long n = ((volatile SLib_Trk*)t)->count;  // the target re-reads the count here (a plain read is CSE'd with the loop bound)
    if (n != 0) {
        if (cur <= SLIB_REC(t, 0)->time) {
            k = 0;
        } else if (cur >= SLIB_REC(t, n - 1)->time) {
            k = -1;
        } else {
            unsigned long lo = 0;
            do {
                unsigned long mid = (n + lo) >> 1;
                unsigned long m = (unsigned long)((long)(SLIB_REC(t, mid)->time - cur) >> 31);
                lo = (mid & m) | (lo & ~m);
                n = (n & m) | (mid & ~m);
            } while (n - lo > 1);
            k = (long)n;
        }
    }
    return k;
}

// NONMATCHING: 99.3% logic verified; only register numbers differ (count/records base swapped in the binary search)
float SNL::f_InitTriggerClock(void* arg) {
    char* self = (char*)this;
    SNL_Trig* tr = (SNL_Trig*)arg;
    if (!PTR(self, 0x50)) return 0.0f;
    if (tr->type == 1) {
        unsigned long rate = U32(PTR(self, 0x50), 0x1e8);
        unsigned long r29 = 0;
        SLib_Trk* inst = (SLib_Trk*)((SLib_Clock*)PTR(self, 0x50))->Track();
        float fmin = (float)__fsel(tr->b - tr->a, tr->a, tr->b);
        if (inst && inst->count != 0) {
            unsigned long cur = ((SLib_Clock*)PTR(self, 0x50))->Time(0);
            long k = SLib_TrkFind(inst, cur);
            for (unsigned long j = (unsigned long)k; j < inst->count; j++) {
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
            if (U32(PTR(self, 0x50), 0x10) != 0) {
                for (unsigned long j = 0; j <= r29; j++) {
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
            }
        }
    } else if (tr->type == 2) {
        SLib_Trk* inst = (SLib_Trk*)((SLib_Clock*)PTR(self, 0x50))->Track();
        if (inst) {
            unsigned long rate = U32(PTR(self, 0x50), 0x1e8);
            U32(self, 0x40) = (unsigned long)inst;
            U32(self, 0x38) = inst->base;
            U32(self, 0x3c) = ((SLib_Clock*)PTR(self, 0x50))->Time(0);
            return -((float)(U32(self, 0x38) - U32(self, 0x3c)) / (float)rate);
        }
    }
    return 0.0f;
}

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

// ---- SKL::ApplyMorph ---------------------------------------------------------------------------------------------
// Morph table (SKL +0x20 geometry, +0x14): { count, defs[count] }; def (8 bytes) = { entry count, entries }; entry
// (0x50 bytes) = { u16 bone, u16 flags (1 translation, 2 rotation), translation +0x04, rotation Matrix44 +0x10 }.
// Pass 1 counts, per bone, how many active morph entries move / rotate it and resets a per-bone accumulator to the
// identity; pass 2 adds every weighted translation and blends every weighted rotation (weight / count, so several
// morphs touching one bone average); pass 3 applies the accumulators on top of each bone's init matrix.
struct MTH_tt_TrMatrix {
    MTH_tt_Matrix44 m;
    MTH_tt_Matrix44 rot;
    MTH_tt_Vector3 t;
    unsigned long flags;
};
extern MTH_tt_Matrix44 MTH_gt_Matrix44Identity;
void MTH_Matrix44Blend(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b, float t);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* t, const MTH_tt_Matrix44* b);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* d, const MTH_tt_Matrix44* r);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
extern "C" unsigned short fn_80120160(void* geo, unsigned short bone);

struct SKL_MorphEnt {
    unsigned short bone;
    unsigned short flags;
    MTH_tt_Vector3 t;
    MTH_tt_Matrix44 rot;
};
struct SKL_MorphDef {
    unsigned long n;
    SKL_MorphEnt* ents;
};
struct SKL_MorphTab {
    unsigned long count;
    SKL_MorphDef* defs;
};
struct SKL_MorphBuf {
    unsigned long ids[0x80];
    float w[0x80];
    unsigned long used;
    float factor;
};
struct SKL_Geo {
    char p0[0x14];
    SKL_MorphTab* morphs;
};
struct SKL_BoneInit {
    char p0[0xc];
    MTH_tt_TrMatrix* init;
};
struct OBJ {
    char p0[8];
    SKL_BoneInit* bi;
    void SetLocalMatrix(const MTH_tt_TrMatrix* m);
};
struct SKL_ {
    char p0[0x20];
    SKL_Geo* geo;
    char p1[0x14];
    SKL_MorphBuf* buf;
    char p2[0x10];
    unsigned short nbones;
    char p3[2];
    OBJ** bones;
};

// NONMATCHING: 99.8% logic verified; two callee-saved registers swapped (pass-1 entry / bones base)
void SKL::ApplyMorph() {
    SKL_* s = (SKL_*)this;
    MTH_tt_TrMatrix acc[0xff];
    OBJ* bones[0xff];
    unsigned char nt[0xff];
    unsigned char nr[0xff];
    MTH_tt_TrMatrix tr;
    MTH_tt_Matrix44 mr;
    MTH_tt_Matrix44 mb;
    MTH_tt_Vector3 v;
    SKL_MorphEnt* e;
    SKL_MorphDef* def;
    unsigned long j2;
    unsigned long k;
    unsigned long j;
    unsigned long k2;
    unsigned long i;
    SKL_MorphDef* def2;
    unsigned long found;
    if (!s->buf) return;
    found = 0;
    memset(nt, 0, 0xff);
    memset(nr, 0, 0xff);
    memset(bones, 0, 0x3fc);
    for (j = 0; j < 0x80; j++) {
        unsigned long id = s->buf->ids[j];
        if (id == 0xffffffff) continue;
        SKL_MorphTab* tab = s->geo->morphs;
        if (id >= tab->count) continue;
        k = 0;
        def = &tab->defs[id];
        if (def->n == 0) continue;
        found = 1;
        for (; k < def->n; k++) {
            e = &def->ents[k];
            if (!bones[e->bone]) {
                bones[e->bone] = e->bone >= s->nbones ? 0 : s->bones[e->bone];
                MTH_tt_TrMatrix* a = &acc[e->bone];
                memset(a, 0, 0x90);
                a->m.m[0][0] = a->m.m[1][1] = a->m.m[2][2] = a->m.m[3][3] =
                    a->rot.m[0][0] = a->rot.m[1][1] = a->rot.m[2][2] = a->rot.m[3][3] = 1.0f;
            }
            if (e->flags & 1) nt[e->bone]++;
            if (e->flags & 2) nr[e->bone]++;
        }
    }
    if (!found) return;
    for (j2 = 0; j2 < 0x80; j2++) {
        SKL_MorphBuf* buf = s->buf;
        unsigned long id = buf->ids[j2];
        if (id == 0xffffffff) continue;
        SKL_MorphTab* tab = s->geo->morphs;
        if (id >= tab->count) continue;
        float w = buf->factor * buf->w[j2];
        def2 = &tab->defs[id];
        for (k2 = 0; k2 < def2->n; k2++) {
            unsigned short b;
            unsigned short fl;
            SKL_MorphEnt* e2;
            e2 = &def2->ents[k2];
            b = e2->bone;
            fl = e2->flags;
            MTH_tt_TrMatrix* a = &acc[b];
            if (fl & 1) {
                register float sr = w / (float)nt[b];
                register const MTH_tt_Vector3* ra = &a->t;
                register const MTH_tt_Vector3* rb = &e2->t;
                register MTH_tt_Vector3* rd = &v;
                register float bz;
                register float az;
                register float bxy;
                register float axy;
                asm {
                    psq_l axy, 0(ra), 0, 0
                    psq_l bxy, 0(rb), 0, 0
                    lfs az, 8(ra)
                    lfs bz, 8(rb)
                    ps_madds0 axy, bxy, sr, axy
                    fmadds az, bz, sr, az
                    psq_st axy, 0(rd), 0, 0
                    stfs az, 8(rd)
                }
                {
                    register MTH_tt_Vector3* cd = &a->t;
                    register const MTH_tt_Vector3* cs = &v;
                    register float c;
                    asm { psq_l c, 0(cs), 0, 0; psq_st c, 0(cd), 0, 0; psq_l c, 8(cs), 1, 0; psq_st c, 8(cd), 1, 0 }
                }
            }
            if (fl & 2) {
                MTH_Matrix44Blend(&mr, &MTH_gt_Matrix44Identity, &e2->rot, w / (float)nr[b]);
                MTH_tt_Matrix44* r = &a->rot;
                MTH_Matrix33MulTr(&mb, r, (const MTH_tt_Vector3*)r->m[3], &mr);
                MTH_TrMatrixSetRotation(a, &mb);
            }
        }
    }
    for (i = 0; i < s->nbones; i++) {
        if (!bones[i]) continue;
        if (!(fn_80120160(s->geo, (unsigned short)i) & 2)) continue;
        MTH_TrMatrixMul(&tr, &acc[i], bones[i]->bi ? bones[i]->bi->init : 0);
        bones[i]->SetLocalMatrix(&tr);
    }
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
