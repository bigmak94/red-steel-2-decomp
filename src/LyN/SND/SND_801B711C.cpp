// SND (sound library) instance pass, 0x801B711C-0x801B7AEC: per-frame update of the three SLib instance tables,
// their qsort, the instance list helpers and the free-list. SLib keeps three instance pointer tables:
// (+0x0C, count +0x80C), (+0x814, count +0x914), (+0x91C, count +0x99C).
#include "LyN/lyn.h"

struct SLib;
struct SLibMixer { virtual void vf0(); virtual void vf1(); };

struct SLib_instance {
    enum te_InstanceState { te_InstanceState_0, te_InstanceState_1 };
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11(SLib* s);
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual int vf20();
    virtual void vf21();
    virtual long vf22();
    char pad0[0x4];
    unsigned long x8;
    char* x0c;
    long x10;
    char pad1[0x4];
    unsigned long x18;
    long x1c;
    char pad2[0x13c - 0x20];
    void* x13c;
    void* x140;
    void* x144;
    char pad3[0x194 - 0x148];
    float x194;
    short x198;
    short x19a;
    void InitDynParams();
    void RqState(te_InstanceState s);
    void ResolveRqState();
    void I_Destroy();
};

struct SLib {
    char pad0[0x80c];
    unsigned long x80c;
    char pad1[0x914 - 0x810];
    unsigned long x914;
    char pad2[0x99c - 0x918];
    unsigned long x99c;
    char pad3[0x9d0 - 0x9a0];
    float x9d0;
    float x9d4;
    unsigned long x9d8;
    char pad4[0x9f0 - 0x9dc];
    void* x9f0;
    char pad5[0xa3c - 0x9f4];
    void* xa3c;
    char pad6[0xa68 - 0xa40];
    SLibMixer* xa68;
};

struct SND_0c { char pad0[6]; unsigned short h6; };

struct SND_Node {
    void* obj;
    SND_Node* next;
};

extern "C" void fn_801C837C(SLib* s, void* obj);
extern "C" char* fn_8006D108(void* o, long a, long b);
extern "C" void fn_80036CC0(void* dst, void* src);
extern "C" void fn_801C9B34(void* xa3c, SLib* self);
extern "C" void fn_801CA2DC(void* xa3c, SLib* self);
extern "C" void fn_8003DF10(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*));
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" long fn_801B7A9C(SLib_instance* p);
extern "C" void fn_801B7610(SLib* self, long force);
extern "C" void fn_801B74E4(SLib* self);
extern "C" void fn_801E94E4(SLib* self);
extern "C" float fn_800279B0();
extern "C" unsigned long long OSGetTime();
extern char lbl_804A807C[0x480];
extern long lbl_8054E00C;
extern void* lbl_8054E008;
extern long lbl_8054E010;
extern long lbl_8054D1B8;
extern unsigned long long lbl_8054DFE8;   // OSTime of the previous update (two 32-bit halves in the symbol table)
extern double lbl_8054DBD0;
extern float lbl_8054DBB8;

// SND instance pass: time delta, per-instance state update over the three tables, then sort, list and free passes.
// EQUIVALENT: only the u64->double helper differs by name (the target calls fn_802A67C8, we emit __cvt_ull_dbl).
extern "C" void fn_801B711C(SLib* self, unsigned long mode) {
    unsigned long long t = OSGetTime();
    if (lbl_8054D1B8 != 0) {
        lbl_8054D1B8 = 0;
        self->x9d4 = 0.016666668f;
    } else {
        unsigned long long diff = t - lbl_8054DFE8;
        self->x9d4 = (float)(lbl_8054DBD0 * (double)diff);
    }
    lbl_8054DFE8 = t;
    self->x9d0 = lbl_8054DBB8;
    self->x9d8 = (self->x9d8 & 0xFFFFFFF0) | (mode & 0xF);
    fn_801C9B34(self->xa3c, self);
    float now = fn_800279B0();
    {
        SLib_instance* p;
        for (unsigned long i = 0; i < self->x99c; i++) {
            p = *(SLib_instance**)((char*)self + 0x91c + i * 4);
            if (((p->x18 == 4) | p->x1c) == 0) {
                if (p->x194 && p->x194 <= now) {
                    p->x194 = 0.0f;
                    p->RqState((SLib_instance::te_InstanceState)1);
                }
                if (!(p->x8 & 0x04000000)) {
                    p->vf11(self);
                }
                p->ResolveRqState();
                if (p->x8 & 0x10000000) {
                    if (fn_801B7A9C(p) == 0) {
                        p->I_Destroy();
                    }
                }
            }
        }
    }
    now = fn_800279B0();
    {
        SLib_instance* p;
        for (unsigned long i = 0; i < self->x914; i++) {
            p = *(SLib_instance**)((char*)self + 0x814 + i * 4);
            if (((p->x18 == 4) | p->x1c) == 0) {
                if (p->x194 && p->x194 <= now) {
                    p->x194 = 0.0f;
                    p->RqState((SLib_instance::te_InstanceState)1);
                }
                if (!(p->x8 & 0x04000000)) {
                    p->vf11(self);
                }
                p->ResolveRqState();
                if (p->x8 & 0x10000000) {
                    if (fn_801B7A9C(p) == 0) {
                        p->I_Destroy();
                    }
                }
            }
        }
    }
    fn_801CA2DC(self->xa3c, self);
    now = fn_800279B0();
    {
        SLib_instance* p;
        for (unsigned long i = 0; i < self->x80c; i++) {
            p = *(SLib_instance**)((char*)self + 0xc + i * 4);
            if (((p->x18 == 4) | p->x1c) == 0) {
                if (p->x194 && p->x194 <= now) {
                    p->x194 = 0.0f;
                    p->RqState((SLib_instance::te_InstanceState)1);
                }
                if (!(p->x8 & 0x04000000)) {
                    p->vf11(self);
                }
                p->ResolveRqState();
                if (p->x8 & 0x10000000) {
                    if (fn_801B7A9C(p) == 0) {
                        p->I_Destroy();
                    }
                }
            }
        }
    }
    fn_801B7610(self, 0);
    if (lbl_8054E010 != 0) {
        fn_801B74E4(self);
    }
    fn_801E94E4(self);
    self->xa68->vf1();
}

// qsort comparator for the instance tables: by the short at +0x198, then by address.
extern "C" int fn_801B74BC(const void* pa, const void* pb) {
    SLib_instance* a = *(SLib_instance**)pa;
    SLib_instance* b = *(SLib_instance**)pb;
    if (b->x198 == a->x198) {
        return (long)b - (long)a;
    }
    return b->x198 - a->x198;
}

extern "C" void fn_801B74E4(SLib* self) {
    for (unsigned long i = 0; i < self->x99c; i++) {
        SLib_instance* p = *(SLib_instance**)((char*)self + 0x91c + i * 4);
        short v = p->x19a;
        if (v != -1) {
            p->x198 = v;
            p->x19a = -1;
        }
    }
    fn_8003DF10((char*)self + 0x91c, self->x99c, 4, fn_801B74BC);
    for (unsigned long i = 0; i < self->x914; i++) {
        SLib_instance* p = *(SLib_instance**)((char*)self + 0x814 + i * 4);
        short v = p->x19a;
        if (v != -1) {
            p->x198 = v;
            p->x19a = -1;
        }
    }
    fn_8003DF10((char*)self + 0x814, self->x914, 4, fn_801B74BC);
    for (unsigned long i = 0; i < self->x80c; i++) {
        SLib_instance* p = *(SLib_instance**)((char*)self + 0xc + i * 4);
        short v = p->x19a;
        if (v != -1) {
            p->x198 = v;
            p->x19a = -1;
        }
    }
    fn_8003DF10((char*)self + 0xc, self->x80c, 4, fn_801B74BC);
    lbl_8054E010 = 0;
}

extern "C" void fn_801B7610(SLib* self, long force) {
    SND_Node* node = (SND_Node*)lbl_8054E008;
    SND_Node* prev = 0;
    while (node != 0) {
        if (force != 0 || ((SLib_instance*)node->obj)->vf20() != 0) {
            if (prev != 0) {
                prev->next = node->next;
            } else {
                lbl_8054E008 = node->next;
            }
            fn_801C837C(self, node->obj);
            SND_Node* dead = node;
            node = node->next;
            fn_800403C4(lbl_804A807C, dead);
        } else {
            prev = node;
            node = node->next;
        }
    }
}

extern "C" long fn_801B76BC() { return 1; }

extern "C" void fn_801B76C4(void* unused, void* obj) {
    if (lbl_8054E00C == 0) {
        void* prev = lbl_8054E008;
        unsigned long* t = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx = (t != 0) ? t[*(unsigned long*)(heap + 0x388)] : 0;
        void* user = *(void**)(heap + idx * 0x2c + 0x3c);
        lbl_8054E008 = fn_800400DC(heap, 8, user);
        ((SND_Node*)lbl_8054E008)->obj = obj;
        ((SND_Node*)lbl_8054E008)->next = (SND_Node*)prev;
    }
}

extern "C" long fn_801B7750(SLib* self, void* v) {
    self->x9f0 = v;
    return 0;
}

extern "C" void* fn_801B775C(SLib* self) { return self->x9f0; }

// SLib_instance reference sweep: clears every instance's links (x144, x140, x13c) that point at `id`, in the three tables and
// in the voice records of the mixer (xa3c). The pointer local is declared before the loop counter (register order).
// NONMATCHING: 99.5% register numbers of the counter/pointer pair in the first loop
struct SND_Xf { char pad0[0x40]; char v40[0xc]; char pad1[0x80 - 0x4c]; char v80[0xc]; };
inline char* SND_Xf40(void* o) { return ((SND_Xf*)fn_8006D108(o, 1, 1))->v40; }
extern "C" void fn_801B7764(SLib* self, void* id) {
    char* b0 = (char*)self + 0x918;
    for (unsigned long i = 0; i < *(unsigned long*)(b0 + 0x84); i++) {
        SLib_instance* p = *(SLib_instance**)(b0 + 4 + i * 4);
        if (p == 0) continue;
        if (p->x144 == id) {
            MTH_M_VecCopy((MTH_tt_Vector3*)((char*)p + 0x148), (MTH_tt_Vector3*)(fn_8006D108(p->x144, 1, 1) + 0x80));
            p->x144 = 0;
        }
        if (p->x140 == id) {
            fn_80036CC0((char*)p + 0x154, SND_Xf40(p->x140));
            p->x140 = 0;
        }
        if (p->x13c == id) {
            p->x13c = 0;
            if (p->x10 != 0 || (p->x0c != 0 && (((SND_0c*)p->x0c)->h6 & 0x100))) {
                if (!(p->x8 & 0x04000000)) {
                    p->RqState((SLib_instance::te_InstanceState)2);
                }
            }
        }
    }
    char* b1 = (char*)self + 0x810;
    {
        SLib_instance* p;
        for (unsigned long i = 0; i < *(unsigned long*)(b1 + 0x104); i++) {
            p = *(SLib_instance**)(b1 + 4 + i * 4);
            if (p == 0) continue;
            if (p->x144 == id) {
                MTH_M_VecCopy((MTH_tt_Vector3*)((char*)p + 0x148), (MTH_tt_Vector3*)(fn_8006D108(p->x144, 1, 1) + 0x80));
                p->x144 = 0;
            }
            if (p->x140 == id) {
                fn_80036CC0((char*)p + 0x154, SND_Xf40(p->x140));
                p->x140 = 0;
            }
            if (p->x13c == id) {
                p->x13c = 0;
                if (p->x10 != 0 || (p->x0c != 0 && (((SND_0c*)p->x0c)->h6 & 0x100))) {
                    if (!(p->x8 & 0x04000000)) {
                        p->RqState((SLib_instance::te_InstanceState)2);
                    }
                }
            }
        }
    }
    char* b2 = (char*)self + 0x8;
    {
        SLib_instance* p;
        for (unsigned long i = 0; i < *(unsigned long*)(b2 + 0x804); i++) {
            p = *(SLib_instance**)(b2 + 4 + i * 4);
            if (p == 0) continue;
            if (p->x144 == id) {
                MTH_M_VecCopy((MTH_tt_Vector3*)((char*)p + 0x148), (MTH_tt_Vector3*)(fn_8006D108(p->x144, 1, 1) + 0x80));
                p->x144 = 0;
            }
            if (p->x140 == id) {
                fn_80036CC0((char*)p + 0x154, SND_Xf40(p->x140));
                p->x140 = 0;
            }
            if (p->x13c == id) {
                p->x13c = 0;
                if (p->x10 != 0 || (p->x0c != 0 && (((SND_0c*)p->x0c)->h6 & 0x100))) {
                    if (!(p->x8 & 0x04000000)) {
                        p->RqState((SLib_instance::te_InstanceState)2);
                    }
                }
            }
        }
    }
    if (self->xa3c != 0) {
        for (unsigned long i = 0; i < *(unsigned long*)((char*)self->xa3c + 0x2604); i++) {
            unsigned long idx = *(unsigned long*)((char*)self->xa3c + 0x2608 + i * 4);
            char* rec = (char*)self->xa3c + idx * 0xec;
            if (*(void**)(rec + 0x17d8) == id) {
                *(void**)(rec + 0x17d8) = 0;
                *(void**)(rec + 0x17dc) = 0;
                *(void**)(rec + 0x17e0) = 0;
            }
        }
    }
}

// NONMATCHING: 94.8% logic verified; only a dead trailing blr after the vf22 tail call (same as fn_801657A4)
extern "C" long fn_801B7A9C(SLib_instance* p) {
    if (p->x1c) return 4;
    else if (p->x194) return 1;
    else if (p->x18 == 1) return 1;
    else return p->vf22();
}
