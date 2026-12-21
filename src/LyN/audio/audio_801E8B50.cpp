// SLib sound library: prefetch dtor, instance pause/unpause groups, curve state machine, file factory and unregister,
// engine 0x801E8B50-0x801E9DA4 (packet D0324).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];            // engine heap (fn_8001CBD8 = alloc, fn_800403C4 = free, fn_800404E8 = realloc)
extern void* lbl_8054E004;                  // SLib singleton
extern void* lbl_8054DD80;                  // LOA resource handle for curve loads

struct MTH_tt_Curve;
struct LOA_tt_Ref;
struct BIG;
struct SLib_tt_SoundBank;
struct SLib_instance;

extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_800404E8(void*, void*, unsigned long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* fn_80076B78(unsigned long);
extern "C" void* fn_80097208(void*, unsigned long);
extern "C" long fn_80031E0C(void*);
extern "C" void fn_800312A4(void*, void*, void (*)(LOA_tt_Ref*), void*, long);
extern "C" void* fn_801E039C(void*, long);
extern "C" void* fn_801CF26C(void*);
extern "C" void* fn_801CAF9C(void*);
extern "C" void* fn_801DA710(void*);
extern "C" void* __ct__8SLib_micFv(void*);
extern "C" void* fn_801EA2DC(void*);
extern "C" void* fn_801C88E8(void* lib, void* file, unsigned long flags, unsigned long a, unsigned long b, void* c);
extern "C" void fn_801C8C1C(void*, void*);
extern "C" void fn_801B7610(void*, long);
extern "C" void fn_801E8EE8(void*, unsigned long, unsigned long);
extern "C" void fn_801E9080(void*, unsigned long, unsigned long);
struct SLib_file;
extern "C" void* fn_801E98B0(SLib_file*);
extern "C" void fn_801E9C3C(void*, void*);
extern "C" void fn_801E91C4(void*, unsigned long);
extern "C" void fn_801E939C(void*, unsigned long);

float MTH_f32_CurveInterpolate(const MTH_tt_Curve*, float);
void MTH_CurveDestroyFile(MTH_tt_Curve*);
void LOA_Resolve(BIG*, unsigned long);
void MTH_p_Callback_CurveLoad(LOA_tt_Ref*);

// Named C++ classes of the SLib module (only the members these functions use).
class SLib_prefetch {
public:
    virtual ~SLib_prefetch();
    unsigned long u_GetPendingRequestCount() const;
};

class SLib_prefetch_S : public SLib_prefetch {
public:
    virtual ~SLib_prefetch_S();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

class SLib {
public:
    void RegisterOneFile(const struct SLib_file*);
    void UnregisterOneFile(const struct SLib_file*);
    void SoundBankDestroy(SLib_tt_SoundBank*);
};

// Pointer-to-list object with virtual size() (slot 0xc) and get(i) (slot 0x10).
class SLib_list {
public:
    virtual void l08();                           // slot 0x08
    virtual unsigned long size();                 // slot 0x0c
    virtual SLib_instance* get(unsigned long);    // slot 0x10
};

template <unsigned N>
class SLib_ilist : public SLib_list {
public:
    SLib_instance* items[N];   // +4
    unsigned long count;       // +4 + 4N
};

// Instance: virtual slots are used at byte offsets 0x08, 0x0c, 0x18, 0x4c, 0x60, 0x70 (4*k in code).
class SLib_instance {
public:
    virtual void v08(long flags);                 // 0x08 deleting dtor
    virtual long v0c(unsigned long mask);         // 0x0c
    virtual void v10();
    virtual void v14();
    virtual void v18();                           // 0x18
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();                           // 0x4c
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual long v60();                           // 0x60
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();                           // 0x70

    enum te_InstanceState { te_InstanceState_0 = 0, te_InstanceState_2 = 2 };
    void Pause(unsigned long);
    void Unpause(unsigned long);
    void RqState(te_InstanceState);

    char p4[4];
    unsigned long flags;      // 0x08
    void* file;               // 0x0c
    char p10[8];
    unsigned long x18;        // 0x18
    long x1c;                 // 0x1c
    char p20[0x13c - 0x20];
    unsigned long x13c;       // 0x13c (manager pointer / compared with SLib+0x9a4)
    char p140[0x194 - 0x140];
    float f194;               // 0x194
    char p198[0x228 - 0x198];
    long x228;
    long x22c;
};

// Manager object at SLib_instance+0x13c: slot 0x3c.
class SLib_mgr {
public:
    virtual void m08();
    virtual void m0c();
    virtual void m10();
    virtual void m14();
    virtual void m18();
    virtual void m1c();
    virtual void m20();
    virtual void m24();
    virtual void m28();
    virtual void m2c();
    virtual void m30();
    virtual void m34();
    virtual void m38();
    virtual void m3c(SLib_instance*);         // 0x3c
};

struct SLib_file_data {            // non-polymorphic head of SLib_file: u16 at +4, kind at +8
    char p0[4];
    unsigned short u4;
    unsigned short p6;
    unsigned long kind8;
};

class SLib_file : public SLib_file_data {   // vptr at +0xc (after the base data)
public:
    virtual void Delete(long);            // slot 0x08: deleting destructor (called with 1)
    virtual long Check(SLib_file*);       // slot 0x0c
};

// The SLib singleton (lbl_8054E004). Lists are embedded objects: vtable at +8, items at +0xc, count after them.
struct SLib_g {
    char p0[8];
    SLib_ilist<0x200> listA;      // 0x008 (items 0x00c, count 0x80c)
    SLib_ilist<0x40> listC;       // 0x810 (items 0x814, count 0x914)
    SLib_ilist<0x20> listB;       // 0x918 (items 0x91c, count 0x99c)
    unsigned long w9a0;           // 0x9a0
    unsigned long x9a4;           // 0x9a4
    char p9a8[0x9d0 - 0x9a8];
    float dt9d0;                  // 0x9d0 (frame delta)
    char p9d4[4];
    unsigned long w9d8;           // 0x9d8 (state bits: 0x01000000<<n, 0x08000000<<n, 0x04000000 etc.)
    char p9dc[0x9f8 - 0x9dc];
    unsigned long x9f8;           // 0x9f8
    char p9fc[4];
    unsigned long a00;            // 0xa00 (divisor for the percent)
    struct { void* a; void* b; } pr[3];   // 0xa04 (a), 0xa08 (b): curves per channel
    float f1c[3];                 // 0xa1c
    long i28[3];                  // 0xa28
    char pa34[0xa68 - 0xa34];
    void* prefetch;               // 0xa68 (SLib_prefetch*)
};

struct SLib_curve_ { char p0[4]; float end; };   // curve: end time (float) at +4

// ---------------------------------------------------------------------------------------------

SLib_prefetch_S::~SLib_prefetch_S() {}

extern "C" void* fn_801E8BAC(unsigned long count, unsigned long size) {
    unsigned long total = count * size;
    void* p = fn_8001CBD8(lbl_804A807C, total);
    if (p != 0) memset(p, 0, total);
    return p;
}

extern "C" void* fn_801E8C00(unsigned long size) {
    void* p = fn_8001CBD8(lbl_804A807C, size);
    if (p != 0) memset(p, 0, size);
    return p;
}

extern "C" void* fn_801E8C54(void* a, unsigned long b) {
    return fn_800404E8(lbl_804A807C, a, b);
}

extern "C" void fn_801E8C68(void* p) {
    fn_800403C4(lbl_804A807C, p);
}

extern "C" void fn_801E8C78(void*, SLib_instance* o, long flag) {
    unsigned long f = o->flags;
    o->x228 = 0;
    f |= 0x10000000UL;
    o->x22c = 0;
    o->flags = f;
    if (flag != 0) {
        o->RqState(SLib_instance::te_InstanceState_2);
    } else {
        o->v18();
    }
}

extern "C" void fn_801E8CB8(void*, SLib_instance* o) {
    o->x228 = 0;
    o->x22c = 0;
    o->v70();
}

extern "C" void* fn_801E8CD8(void* lib, void* file, unsigned long flags, unsigned long a, unsigned long b, void* c) {
    return fn_801C88E8(lib, file, flags, a, b, c);
}

extern "C" void fn_801E8CDC(void* a, void* b) {
    fn_801E9C3C(a, b);
}

extern "C" void fn_801E8CE0(void* a, void* b) {
    ((SLib*)a)->SoundBankDestroy((SLib_tt_SoundBank*)b);
}

extern "C" void fn_801E8CE4(void* p, unsigned long idx, long val) {
    SLib_g* self = (SLib_g*)p;
    switch (idx) {
    case 0: fn_801E91C4(p, 0); break;
    case 1: fn_801E939C(p, 0); break;
    case 2: fn_801E91C4(p, 1); break;
    case 3: fn_801E939C(p, 1); break;
    case 4: fn_801E91C4(p, 2); break;
    case 5: fn_801E939C(p, 2); break;
    case 6:
        self->x9a4 = val;
        fn_801E8EE8(p, 2, 0);
        break;
    case 7:
        self->x9a4 = 0;
        fn_801E9080(p, 2, 0);
        break;
    case 8: fn_801E8EE8(p, 0x100, 0); break;
    case 9: fn_801E9080(p, 0x100, 0); break;
    case 10: fn_801E8EE8(p, 0x20, 0); break;
    case 11: fn_801E9080(p, 0x20, 0); break;
    case 12: fn_801E8EE8(p, 0x40, 0); break;
    case 13: fn_801E9080(p, 0x40, 0); break;
    case 14: fn_801E8EE8(p, 0x80, 0); break;
    case 15: fn_801E9080(p, 0x80, 0); break;
    case 16: self->x9f8 = 1; break;
    }
}

extern "C" void fn_801E8DC4(void* o) {
    ((SLib_instance*)o)->v4c();
}

extern "C" unsigned long fn_801E8DD4(void* p) {
    SLib_g* self = (SLib_g*)p;
    SLib_g* g = (SLib_g*)lbl_8054E004;
    SLib_list* list = (SLib_list*)&g->listA;
    long pending = 0;
    for (unsigned long k = 0; k < list->size(); k++) {
        SLib_instance* o = list->get(k);
        SLib_file* f = (SLib_file*)o->file;
        if (f->u4 == 2) {
            long r;
            if (o->x1c != 0) {
                r = 4;
            } else if (o->f194) {
                r = 1;
            } else if (o->x18 == 1) {
                r = 1;
            } else {
                r = o->v60();
            }
            if (r != 0) pending++;
        }
    }
    unsigned long n = (unsigned long)(pending + (long)((SLib_prefetch*)self->prefetch)->u_GetPendingRequestCount());
    return (n * 100) / self->a00;
}

extern "C" void fn_801E8EE8(void* p, unsigned long mask, unsigned long filt) {
    SLib_g* self = (SLib_g*)p;
    self->w9a0 |= mask;
    for (unsigned long i = 0; i < self->listA.count; i++) {
        SLib_instance* o = self->listA.items[i];
        if (filt == 0 || (o->flags & filt)) {
            if (!(o->flags & 0x04000000UL)) {
                if (mask != 2 || o->x13c != ((SLib_g*)lbl_8054E004)->x9a4) {
                    o->Pause(mask);
                }
            }
        }
    }
    for (unsigned long i = 0; i < self->listB.count; i++) {
        SLib_instance* o = self->listB.items[i];
        if (filt == 0 || (o->flags & filt)) {
            if (!(o->flags & 0x04000000UL)) {
                if (mask != 2 || o->x13c != ((SLib_g*)lbl_8054E004)->x9a4) {
                    o->Pause(mask);
                }
            }
        }
    }
    for (unsigned long i = 0; i < self->listC.count; i++) {
        SLib_instance* o = self->listC.items[i];
        if (filt == 0 || (o->flags & filt)) {
            if (!(o->flags & 0x04000000UL)) {
                if (mask != 2 || o->x13c != ((SLib_g*)lbl_8054E004)->x9a4) {
                    o->Pause(mask);
                }
            }
        }
    }
}

extern "C" void fn_801E9080(void* p, unsigned long mask, unsigned long filt) {
    SLib_g* self = (SLib_g*)p;
    self->w9a0 &= ~mask;
    for (unsigned long i = 0; i < self->listA.count; i++) {
        SLib_instance* o = self->listA.items[i];
        if (filt == 0 || (o->flags & filt)) {
            if (!(o->flags & 0x04000000UL)) {
                o->Unpause(mask);
            }
        }
    }
    for (unsigned long i = 0; i < self->listB.count; i++) {
        SLib_instance* o = self->listB.items[i];
        if (filt == 0 || (o->flags & filt)) {
            if (!(o->flags & 0x04000000UL)) {
                o->Unpause(mask);
            }
        }
    }
    for (unsigned long i = 0; i < self->listC.count; i++) {
        SLib_instance* o = self->listC.items[i];
        if (filt == 0 || (o->flags & filt)) {
            if (!(o->flags & 0x04000000UL)) {
                o->Unpause(mask);
            }
        }
    }
}

// NONMATCHING: 98.1% every register matches; the only difference is the scheduling of `slw r31` (bit31): the target puts it
// before the two parameter copies (mr r30,r3 / mr r26,r4), we put it after them (the float constants differ by label name only)
extern "C" void fn_801E91C4(void* p, unsigned long n) {
    SLib_g* self = (SLib_g*)p;
    unsigned long bit28 = 0x08000000UL << n;
    unsigned long bit31;
    self->f1c[n] = 0.0f;
    bit31 = 4UL << n;
    if (bit28 != 0) {
        SLib_curve_* curve = (SLib_curve_*)self->pr[n].b;
        if (curve != 0) {
            long pct = (long)(100.0f * MTH_f32_CurveInterpolate((const MTH_tt_Curve*)curve, self->f1c[n]) + 0.5f);
            while (self->i28[n] < pct) {
                self->f1c[n] += 0.016f;
                if (self->f1c[n] > curve->end) break;
                pct = (long)(100.0f * MTH_f32_CurveInterpolate((const MTH_tt_Curve*)curve, self->f1c[n]) + 0.5f);
            }
        }
    }
    self->w9d8 = (self->w9d8 | ((0x01000000UL << n) & 0xFF000000UL)) & ~(bit28 & 0xFF000000UL);
    for (unsigned long k = 0; k < 3; k++) {
        SLib_list* list = (SLib_list*)fn_80097208(p, k);
        for (unsigned long j = 0; j < list->size(); j++) {
            SLib_instance* o = list->get(j);
            if (o->flags & 0x04000000UL) continue;
            if (o->v0c(bit31)) {
                o->flags |= bit31;
            }
        }
    }
}

extern "C" void fn_801E939C(void* p, unsigned long n) {
    SLib_g* self = (SLib_g*)p;
    unsigned long bit29 = 0x01000000UL << n;
    self->f1c[n] = 0.0f;
    if (bit29 != 0) {
        SLib_curve_* curve = (SLib_curve_*)self->pr[n].a;
        if (curve != 0) {
            long pct = (long)(100.0f * MTH_f32_CurveInterpolate((const MTH_tt_Curve*)curve, self->f1c[n]) + 0.5f);
            while (self->i28[n] > pct) {
                self->f1c[n] += 0.016f;
                if (self->f1c[n] > curve->end) break;
                pct = (long)(100.0f * MTH_f32_CurveInterpolate((const MTH_tt_Curve*)curve, self->f1c[n]) + 0.5f);
            }
        }
    }
    self->w9d8 = (self->w9d8 | ((0x08000000UL << n) & 0xFF000000UL)) & ~(bit29 & 0xFF000000UL);
    fn_801E9080(p, 4UL << n, 4UL << n);
}

// Per channel n: fade-in curve (pr[n].b, bit 0x01000000<<n) or fade-out curve (pr[n].a, bit 0x08000000<<n) advanced by
// the SLib frame delta; i28[n] = curve percent (rounded), -10000 / 0 without a curve.
// Locals are declared at function scope in this order (one variable per role) and ch1/ch2 view the channel slot as an
// SLib_g shifted by 4*n (f1c[0] / i28[0] of that view): that is what reproduces the target registers.
extern "C" void fn_801E94E4(void* p) {
    SLib_g* self = (SLib_g*)p;
    SLib_curve_* curve1;
    unsigned long bitX;
    SLib_curve_* curve2;
    unsigned long clr;
    unsigned long bitY;
    SLib_g* ch2;
    unsigned long n;
    unsigned long k;
    SLib_list* list;
    unsigned long j;
    SLib_instance* o;
    SLib_g* ch1;
    for (n = 0; n < 3; n++) {
        bitX = (0x01000000UL << n) & 0xFF000000UL;
        if (self->w9d8 & bitX) {
            ch1 = (SLib_g*)((char*)self + n * 4);
            curve1 = (SLib_curve_*)self->pr[n].b;
            ch1->f1c[0] += ((SLib_g*)lbl_8054E004)->dt9d0;
            if (curve1 == 0 || ch1->f1c[0] >= curve1->end) {
                ch1->f1c[0] = (curve1 != 0) ? curve1->end : 1.0f;
                fn_801E8EE8(p, 4UL << n, 4UL << n);
                self->w9d8 &= ~bitX;
            }
            if (curve1 != 0) {
                ch1->i28[0] = (long)(100.0f * MTH_f32_CurveInterpolate((const MTH_tt_Curve*)curve1, ch1->f1c[0]) + 0.5f);
            } else {
                ch1->i28[0] = -10000;
            }
        } else {
            bitY = (0x08000000UL << n) & 0xFF000000UL;
            if (self->w9d8 & bitY) {
                ch2 = (SLib_g*)((char*)self + n * 4);
                curve2 = (SLib_curve_*)self->pr[n].a;
                ch2->f1c[0] += ((SLib_g*)lbl_8054E004)->dt9d0;
                if (curve2 == 0 || ch2->f1c[0] >= curve2->end) {
                    ch2->f1c[0] = (curve2 != 0) ? curve2->end : 0.0f;
                    clr = ~(4UL << n);
                    for (k = 0; k < 3; k++) {
                        list = (SLib_list*)fn_80097208(p, k);
                        for (j = 0; j < list->size(); j++) {
                            o = list->get(j);
                            o->flags &= clr;
                        }
                    }
                    self->w9d8 &= ~bitY;
                }
                if (curve2 != 0) {
                    ch2->i28[0] = (long)(100.0f * MTH_f32_CurveInterpolate((const MTH_tt_Curve*)curve2, ch2->f1c[0]) + 0.5f);
                } else {
                    ch2->i28[0] = 0;
                }
            }
        }
    }
}

extern "C" void fn_801E974C(void* p, void* ctx, unsigned long idx) {
    SLib_g* self = (SLib_g*)p;
    if (idx > 2) return;
    void** slot = &self->pr[idx].b;
    if (*slot != 0) MTH_CurveDestroyFile((MTH_tt_Curve*)*slot);
    *slot = 0;
    fn_800312A4(ctx, slot, MTH_p_Callback_CurveLoad, lbl_8054DD80, 0);
    LOA_Resolve((BIG*)lbl_8054DD80, 0);
}

extern "C" void fn_801E97C8(void* p, void* ctx, unsigned long idx) {
    SLib_g* self = (SLib_g*)p;
    if (idx > 2) return;
    void** slot = &self->pr[idx].a;
    if (*slot != 0) MTH_CurveDestroyFile((MTH_tt_Curve*)*slot);
    *slot = 0;
    fn_800312A4(ctx, slot, MTH_p_Callback_CurveLoad, lbl_8054DD80, 0);
    LOA_Resolve((BIG*)lbl_8054DD80, 0);
}

extern "C" void* fn_801E9844(void* p, unsigned long idx) {
    return ((SLib_g*)p)->pr[idx].b;
}

extern "C" void* fn_801E9854(void* p, unsigned long idx) {
    return ((SLib_g*)p)->pr[idx].a;
}

// State flags of the top byte of +0x9d8: set then clear, both masked to 0xFF000000.
inline void SLib_StateFlagsSet(SLib_g* g, unsigned long set, unsigned long clr) {
    g->w9d8 |= set & 0xFF000000UL;
    g->w9d8 &= ~(clr & 0xFF000000UL);
}

// Creates and registers a file object (fn_801E98B0) with state bit 0x80000000 raised during the call; returns it.
extern "C" void* fn_801E9864(void* a) {
    SLib_StateFlagsSet((SLib_g*)lbl_8054E004, 0x80000000UL, 0);
    void* result = fn_801E98B0((SLib_file*)a);
    SLib_StateFlagsSet((SLib_g*)lbl_8054E004, 0, 0x80000000UL);
    return result;
}

// Factory: builds the object for file->kind (1,2,5,3,7,6,8), checks it with the file, registers it.
// Every kind carries its own copy of the check (one block per kind, in this if-chain order).
extern "C" void* fn_801E98B0(SLib_file* file) {
    SLib_file* o;
    void* result = 0;
    unsigned long kind = file->kind8;
    if (kind == 1) {
        o = (SLib_file*)fn_80076B78(0x10);
        if (o != 0) o = (SLib_file*)(fn_801E039C(o, 1));
        if (o->Check(file) != 0) {
            result = o;
        } else if (o != 0) {
            o->Delete(1);
        }
    } else if (kind == 2) {
        o = (SLib_file*)fn_80076B78(0x10);
        if (o != 0) o = (SLib_file*)(fn_801E039C(o, 2));
        if (o->Check(file) != 0) {
            result = o;
        } else if (o != 0) {
            o->Delete(1);
        }
    } else if (kind == 5) {
        o = (SLib_file*)fn_80076B78(0x44);
        if (o != 0) o = (SLib_file*)(fn_801CF26C(o));
        if (o->Check(file) != 0) {
            result = o;
        } else if (o != 0) {
            o->Delete(1);
        }
    } else if (kind == 3) {
        o = (SLib_file*)fn_80076B78(0x144);
        if (o != 0) o = (SLib_file*)(fn_801CAF9C(o));
        if (o->Check(file) != 0) {
            result = o;
        } else if (o != 0) {
            o->Delete(1);
        }
    } else if (kind == 7) {
        o = (SLib_file*)fn_80076B78(0x38);
        if (o != 0) o = (SLib_file*)(fn_801DA710(o));
        if (o->Check(file) != 0) {
            result = o;
        } else if (o != 0) {
            o->Delete(1);
        }
    } else if (kind == 6) {
        o = (SLib_file*)fn_80076B78(0x24);
        if (o != 0) o = (SLib_file*)(__ct__8SLib_micFv(o));
        if (o->Check(file) != 0) {
            result = o;
        } else if (o != 0) {
            o->Delete(1);
        }
    } else if (kind == 8) {
        o = (SLib_file*)fn_80076B78(0x18);
        if (o != 0) o = (SLib_file*)(fn_801EA2DC(o));
        if (o->Check(file) != 0) {
            result = o;
        } else if (o != 0) {
            o->Delete(1);
        }
    } else {
        return 0;
    }
    if (result != 0) {
        ((SLib*)lbl_8054E004)->RegisterOneFile((const SLib_file*)result);
    } else {
        if (result != 0) ((SLib_file*)result)->Delete(1);
        result = 0;
    }
    return result;
}

extern "C" void fn_801E9C3C(void* self, void* fp) {
    if (fp == 0) return;
    SLib_file* file = (SLib_file*)fp;
    if (fn_80031E0C(file) == 0) return;
    ((SLib*)self)->UnregisterOneFile(file);
    fn_801B7610(self, 1);
    unsigned long i;
    for (unsigned long r30 = 0; r30 < 3; r30++) {
        SLib_g* g = (SLib_g*)lbl_8054E004;
        SLib_list* list;
        switch (r30) {
        case 1: list = (SLib_list*)&g->listB; break;
        case 2: list = (SLib_list*)&g->listC; break;
        case 0: list = (SLib_list*)&g->listA; break;
        default: list = 0; break;
        }
        for (i = 0; i < list->size(); i++) {
            SLib_instance* o = list->get(i);
            if (o->file == (void*)file) {
                if (o->flags & 2) {
                    ((SLib_mgr*)o->x13c)->m3c(o);
                }
                o->v70();
            }
        }
    }
    fn_801B7610(self, 1);
    if (file->u4 == 2) {
        SLib_g* g = (SLib_g*)lbl_8054E004;
        fn_801C8C1C(g->prefetch, file);
    }
    if (file != 0) {
        file->Delete(1);
    }
}
