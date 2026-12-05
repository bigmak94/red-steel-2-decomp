// Packet D0224: ZON (zone) bind/unbind/destroy and CON (constraint) instance code, 80127D68..80128C7C.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];
extern unsigned long lbl_8054DD80;
extern unsigned long lbl_8054DD88;

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void fn_80251854(void* sub);
extern "C" void fn_802A5A10(unsigned long h);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_801210A4(void* self);
extern "C" void __ct__3CONFv(void* self);

// ---------------------------------------------------------------- ZON (zone)
class ZON_Zon;

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void* __ct__7ZON_ZonFUlUlP3OBJPv(void* self, unsigned long a, unsigned long b, OBJ* o, void* p);

struct ZON_Item {                        // object pointed to by ZON_tt_Area::objs8
    virtual void fv0();
    virtual void fv1();
    virtual void fv2();
    virtual void* fv3(unsigned long a);
};

struct ZON_tt_Area {                     // 0x18 bytes, one entry of an area list
    unsigned long key;                   // 0x00 (compared by pt_GetArea / pt_GetBind; becomes a pointer after Bind)
    char pad04[2];                       // 0x04..0x05
    unsigned short cnt6;                 // 0x06 (count of objs8)
    void** objs8;                        // 0x08 (ZON_Item pointers, cloned by po_Duplicate)
    unsigned long n;                     // 0x0C (count of entries in arr)
    unsigned long* arr;                  // 0x10 (keys, or resolved pointers while bound)
    char pad14[4];                       // 0x14..0x17
};

struct ZON_Rec {                         // 0x14 bytes, one record per layer (2 layers)
    unsigned long nA;                    // 0x00
    ZON_tt_Area* A;                      // 0x04
    unsigned long nB;                    // 0x08
    ZON_tt_Area* B;                      // 0x0C
    unsigned long bound;                 // 0x10 (1 while bound)
};

struct ZON_Sub {                         // object at ZON+0x30 (virtual)
    virtual void fv0();
    virtual void fv1();
    virtual void fv2();
    virtual void fv3();
    virtual void fv4();
    virtual void fv5();
    virtual void fv6();
    virtual void fv7();
    virtual void fv8();
    virtual void fv9();
    virtual void fv10(unsigned long a);
    char pad04[0x7c];                    // 0x04..0x7F
    unsigned long m80;                   // 0x80
};

class ZON_Zon {
public:
    void Destroy();
    static void Delete(ZON_tt_Area* a);
    ZON_tt_Area* pt_GetArea(unsigned long key, unsigned long layer);
    ZON_tt_Area* pt_GetBind(unsigned long key, unsigned long layer);
    void AfterLoading();
    void Bind();
    void Unbind();
    ZON_Zon* po_Duplicate(unsigned long a, OBJ* o, void* p);

    ZON_Rec recs[2];                     // 0x00..0x27
    unsigned long f28;                   // 0x28 (ctor argument, copied as b)
    unsigned long f2c;                   // 0x2C (ctor argument, copied as a)
    ZON_Sub* sub30;                      // 0x30
};

// NONMATCHING: 98% the free calls of each record are ordered differently (register allocation)
void ZON_Zon::Destroy() {
    for (unsigned long i = 0; i < 2; i++) {
        ZON_Rec* r = &recs[i];
        for (unsigned long k = 0; k < r->nA; k++) {
            Delete(&r->A[k]);
        }
        if (r->A != 0) {
            fn_800403C4(lbl_804A807C, r->A);
        }
        r->A = 0;
        for (unsigned long k = 0; k < r->nB; k++) {
            Delete(&r->B[k]);
        }
        if (r->B != 0) {
            fn_800403C4(lbl_804A807C, r->B);
        }
        r->B = 0;
    }
    if (sub30 != 0) {
        sub30->fv7();
    }
    sub30 = 0;
    fn_800403C4(lbl_804A807C, this);
}

ZON_tt_Area* ZON_Zon::pt_GetArea(unsigned long key, unsigned long layer) {
    ZON_Rec* r = &recs[layer];
    for (unsigned long k = 0; k < r->nA; k++) {
        if (r->A[k].key == key) {
            return &recs[layer].A[k];
        }
    }
    return 0;
}

ZON_tt_Area* ZON_Zon::pt_GetBind(unsigned long key, unsigned long layer) {
    ZON_Rec* r = &recs[layer];
    for (unsigned long k = 0; k < r->nB; k++) {
        if (r->B[k].key == key) {
            return &recs[layer].B[k];
        }
    }
    return 0;
}

void ZON_Zon::AfterLoading() {
    Bind();
    if (sub30 != 0) {
        sub30->fv10(lbl_8054DD80);
        if (sub30->m80 == 0) {
            fn_80251854(sub30);
        }
    }
}

extern "C" void fn_80127F68(void* self) {
}

// NONMATCHING: 98% the last store of each record copy is scheduled differently
ZON_Zon* ZON_Zon::po_Duplicate(unsigned long a, OBJ* o, void* p) {
    ZON_Zon* dst = (ZON_Zon*)fn_8001CBD8(lbl_804A807C, 0xC4);
    if (dst != 0) {
        dst = (ZON_Zon*)__ct__7ZON_ZonFUlUlP3OBJPv(dst, f2c, f28, o, p);
    }
    dst->sub30 = sub30;
    LOA_AddRefToAddress__FPvl(sub30, 1);
    Unbind();
    for (unsigned long i = 0; i < 2; i++) {
        dst->recs[i].nB = recs[i].nB;
        if (recs[i].nB != 0) {
            dst->recs[i].B = (ZON_tt_Area*)fn_8001CBD8(lbl_804A807C, recs[i].nB * 0x18);
            memcpy(dst->recs[i].B, recs[i].B, recs[i].nB * 0x18);
            for (unsigned long k = 0; k < recs[i].nB; k++) {
                dst->recs[i].B[k].arr = 0;
                dst->recs[i].B[k].n = 0;
                if (recs[i].B[k].cnt6 != 0) {
                    dst->recs[i].B[k].objs8 = (void**)fn_8001CBD8(lbl_804A807C, recs[i].B[k].cnt6 * 4);
                    for (unsigned long j = 0; j < recs[i].B[k].cnt6; j++) {
                        dst->recs[i].B[k].objs8[j] = ((ZON_Item*)recs[i].B[k].objs8[j])->fv3(a);
                    }
                }
            }
        }
        dst->recs[i].nA = recs[i].nA;
        if (recs[i].nA != 0) {
            dst->recs[i].A = (ZON_tt_Area*)fn_8001CBD8(lbl_804A807C, recs[i].nA * 0x18);
            memcpy(dst->recs[i].A, recs[i].A, recs[i].nA * 0x18);
        }
    }
    Bind();
    dst->Bind();
    return dst;
}

// NONMATCHING: 98% register allocation of the two count/pointer loops differs
void ZON_Zon::Bind() {
    for (unsigned long layer = 0; layer < 2; layer++) {
        ZON_Rec* r = &recs[layer];
        if (r->bound != 0) {
            continue;
        }
        for (unsigned long k = 0; k < r->nA; k++) {
            unsigned long cnt = (r->B != 0) ? r->A[k].n : 0;
            unsigned long m = 0;
            for (unsigned long j = 0; j < cnt; j++) {
                r->A[k].arr[m] = (unsigned long)pt_GetBind(r->A[k].arr[j], layer);
                if (r->A[k].arr[m] != 0) {
                    m++;
                }
            }
            r->A[k].n = m;
        }
        for (unsigned long k = 0; k < r->nB; k++) {
            unsigned long cnt = (r->A != 0) ? r->B[k].n : 0;
            unsigned long m = 0;
            for (unsigned long j = 0; j < cnt; j++) {
                r->B[k].arr[m] = (unsigned long)pt_GetArea(r->B[k].arr[j], layer);
                if (r->B[k].arr[m] != 0) {
                    m++;
                }
            }
            r->B[k].n = m;
        }
        r->bound = 1;
    }
}

void ZON_Zon::Unbind() {
    for (unsigned long i = 0; i < 2; i++) {
        ZON_Rec* r = &recs[i];
        if (r->bound == 0) {
            continue;
        }
        for (unsigned long k = 0; k < r->nA; k++) {
            for (unsigned long j = 0; j < r->A[k].n; j++) {
                r->A[k].arr[j] = *(unsigned long*)r->A[k].arr[j];
            }
        }
        for (unsigned long k = 0; k < r->nB; k++) {
            for (unsigned long j = 0; j < r->B[k].n; j++) {
                if (r->B[k].arr[j] != 0) {
                    r->B[k].arr[j] = *(unsigned long*)r->B[k].arr[j];
                } else {
                    r->B[k].arr[j] = (unsigned long)-1;
                }
            }
        }
        r->bound = 0;
    }
}

extern "C" void* fn_80128430(void* self) {
    return (char*)self + 0x34;
}

// ---------------------------------------------------------------- CON (constraint)
struct CON_Sub {                         // object at CON+0x24 (virtual)
    virtual void fv0();
    virtual void fv1();
    virtual void fv2();
    char pad04[0x14];                    // 0x04..0x17
    void* m18;                           // 0x18
    void* m1c;                           // 0x1C
    char pad20[0x6c];                    // 0x20..0x8B
    unsigned long m8c;                   // 0x8C
};

class CON {
public:
    CON();
    virtual ~CON();
    static CON* spo_GetNewCONInstance(OBJ* o, long which, MDF* m);
    CON* po_GetNewInstance(OBJ* a, MDF* b);
    void Destroy(unsigned long a, unsigned long b);
    CON* po_Duplicate(OBJ* o, unsigned long flags, MDF* m);
    void ChangeControlApply(unsigned long a, unsigned long b);
    void ChangeReference(OBJ* o, OBJ* n);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    unsigned long flags4;                // 0x04
    char pad08[2];                       // 0x08..0x09
    unsigned short u0a;                  // 0x0A (0x1A after the constructor)
    char pad0c[0xc];                     // 0x0C..0x17
    OBJ* obj18;                          // 0x18 (owner, set by spo_GetNewCONInstance)
    char pad1c[4];                       // 0x1C..0x1F
    unsigned long f20;                   // 0x20
    CON_Sub* sub24;                      // 0x24
};

// NONMATCHING: 61% base constructor fn_80120F20 is called after the vtable store (asm calls it first)
CON::CON() {
    fn_80120F20(this);
    u0a = 0x1a;
    sub24 = 0;
    flags4 |= 0x40000000;
}

CON::~CON() {
}

// NONMATCHING: 62% allocation path order and the constructor call differ; the third argument is used as an existing instance when non-null
CON* CON::spo_GetNewCONInstance(OBJ* o, long which, MDF* m) {
    CON* c = (CON*)m;
    if (m == 0) {
        unsigned long* t = fn_802CC540(0);
        unsigned long idx = 0;
        if (t != 0) {
            idx = t[*(unsigned long*)(lbl_804A807C + 0x388)];
        }
        void* user = *(void**)(lbl_804A807C + idx * 0x2c + 0x3c);
        c = (CON*)fn_800400DC(lbl_804A807C, 0x28, user);
        if (c != 0) {
            __ct__3CONFv(c);
        }
    }
    c->obj18 = o;
    c->sub24 = 0;
    return c;
}

CON* CON::po_GetNewInstance(OBJ* a, MDF* b) {
    return spo_GetNewCONInstance(a, 0, b);
}

// NONMATCHING: 96% an extra conditional branch of the deleting path (the target re-tests this)
void CON::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) {
        return;
    }
    if (lbl_8054DD88 == 1) {
        return;
    }
    fn_80120F5C(this, a, b);
    if (a != 0) {
        if (this != 0) {
            delete this;
        }
    }
}

extern "C" void fn_80128B0C(void* self) {
}

// NONMATCHING: 85% register allocation and the order of the flag/copy stores differ
CON* CON::po_Duplicate(OBJ* o, unsigned long flags, MDF* m) {
    CON* dst = spo_GetNewCONInstance(o, 1, m);
    dst->flags4 |= 0x40000000;
    dst->f20 = f20;
    fn_8012107C(this, o, dst, flags);
    return dst;
}

// NONMATCHING: 62% the final flag test (flags4 bit 0x40000000) is kept by the target but dropped here
void CON::ChangeControlApply(unsigned long a, unsigned long b) {
    if (b != 0) {
        if ((*(unsigned long*)((char*)obj18 + 0x14) & 0x400) == 0) {
            return;
        }
    }
    if (b == 0) {
        if ((*(unsigned long*)((char*)obj18 + 0x18) & 0x10000) != 0) {
            return;
        }
    }
    (void)((flags4 & 0x40000000) != 0);
}

void CON::ChangeReference(OBJ* o, OBJ* n) {
    CON_Sub* s = sub24;
    if (s != 0 && s->m18 == (void*)o) {
        s->m18 = (void*)n;
    }
    s = sub24;
    if (s == 0) {
        return;
    }
    if (s->m1c == (void*)o) {
        s->m1c = (void*)n;
    }
}

extern "C" void fn_80128C08(CON* self) {
    CON_Sub* s = self->sub24;
    if (s != 0) {
        if (s->m8c != 0) {
            fn_802A5A10(s->m8c);
            self->sub24->m8c = 0;
        }
        self->sub24->fv2();
    }
    fn_801210A4(self);
}

extern "C" void fn_80128C74(void* self) {
}

extern "C" void fn_80128C78(void* self) {
}
