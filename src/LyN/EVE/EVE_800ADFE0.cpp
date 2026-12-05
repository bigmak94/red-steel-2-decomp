// Event (EVE) objects, packet D0365: constructor, instance factory, Destroy/Reinit, duplication, Apply and the
// global apply list (lbl_804AC598 / lbl_804AC998), and the LOA load callbacks.
#include "LyN/lyn.h"

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_80193BA8(void* p);
extern "C" void fn_80193CDC(void* sub, void* ptr, long one, void* arr);
extern "C" void fn_80193D5C(void* sub, void* ptr, long flag);
extern "C" void fn_801944E0(void* owner, void* sub, void* ptr, long flag);
extern "C" void fn_80188828(void* ptr, void* sub, long one, float t);
extern "C" void fn_80137B4C(void* a, void* b, void* c, long d, long e);
extern "C" void fn_801217E8(void* node, unsigned long n);
extern "C" void* fn_801216E8(void* node, void* cur, unsigned long n);
extern "C" void* fn_8003101C(void* loader, void* ref, unsigned long* out, long a, long b, long c);
extern "C" unsigned long fn_8002CCDC(void** cur, long kind, long a, long b);
extern "C" float fn_8002CE54(void** cur, long kind, long a);
extern "C" void fn_8002D720(void* dst, void** cur, long size, long kind, long flags);
extern "C" void fn_8002DD9C(void* dst, void** cur, long n, long k);
extern "C" void fn_800312A4(unsigned long id, void* slot, void* (*cb)(struct LOA_tt_Ref*), void* ctx, long flags);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);

extern char lbl_804A807C[0x480];           // engine heap (alloc fn_8001CBD8, free fn_800403C4)
extern char lbl_8044AD10[];                // EVE vtable
extern void* lbl_8054DD80;                 // loader
extern void* lbl_8054DD84;                 // loader universe
extern float lbl_8054DBB8;                 // frame step
extern unsigned long lbl_8054DDDC;         // count of entries in the apply list
struct EVE;
extern EVE* lbl_8054DF98;                  // EVE currently applied (Apply)

struct LOA_tt_Ref { char pad0[4]; unsigned long n4; struct OBJ* obj8; };
struct OBJ;
struct MDF;
struct EVE_tt_ListTracks;

// 0x24-byte apply slot: EVE+0x28 (embedded) and lbl_804AC998[] (global list).
struct EVE_SubItem { char pad0[6]; unsigned short flags6; unsigned long v8; char pad1[0x10]; };   // 0x1C each
struct EVE_Sub {
    char pad0[6];
    unsigned short flags6;
    unsigned long count8;
    EVE_SubItem* items;                    // 0xC
    char pad10[0x24 - 0x10];
};

// Source list handed to fn_800AE500: 0x20-byte entries, flags at +0xA.
struct EVE_Entry20 { char pad0[0xa]; unsigned short flagsA; char pad1[0x20 - 0xc]; };
struct EVE_Src { EVE_Entry20* items; unsigned long count; };

// (EVE+0x24) loaded track resource: flags at +8, pointer at +0x28.
struct EVE_Trl_ { char pad0[8]; unsigned long flags8; char pad1[0x1c]; struct EVE_tt_ObjArray* p28; };

// Label records (EVE+0x4C, stride 8).
struct EVE_LabelRec { float fl0; unsigned long label4; };

class EVE_tt_ObjArray {
public:
    void EmptyContent();
    void CopyContent(EVE_tt_ObjArray* src);
    unsigned long count;                   // 0
    void* items;                           // 4 (4-byte entries)
};

class EVE {
public:
    virtual ~EVE();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();  virtual void vf5();
    virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();  virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void* vf25(void* a, void* b);

    void Destroy(unsigned long a, unsigned long b);
    void Reinit();
    EVE* po_Duplicate(OBJ* o, unsigned long flags, MDF* m);
    EVE_LabelRec* pt_SearchLabel(unsigned long label);
    void Apply();
    static void ApplyEffects();
    long Load(OBJ* obj, unsigned long n, void** p);
    static void* p_Callback_LoadEVE(LOA_tt_Ref* arg0);
    static void* p_Callback_LoadTrl(LOA_tt_Ref* arg0);
    static void AfterLoadingTrl(EVE_tt_ListTracks* t);
    void AfterLoading();

    char pad04[4];                         // 0x04..0x07
    unsigned short u08;                    // 0x08 (load header, >= 3 / > 1 select the tables below)
    unsigned short u0a;                    // 0x0A (13 after the constructor, checked by fn_800AE6B0)
    char pad0c[0xc];                       // 0x0C..0x17
    void* owner18;                         // 0x18 (OBJ, set by fn_800AE050)
    char pad1c[4];                         // 0x1C..0x1F
    EVE_tt_ObjArray* f20;                  // 0x20
    EVE_Trl_* f24;                         // 0x24 (LOA track resource)
    EVE_Sub sub28;                         // 0x28..0x4B
    EVE_LabelRec* f4c;                     // 0x4C (8-byte records)
    unsigned long f50;                     // 0x50 (count of f4c)
    unsigned long f54;                     // 0x54 (count of f58)
    void* f58;                             // 0x58 (4-byte entries)
};

// ---- fn_800ADFE0: constructor (returns this) -------------------------------------------------
extern "C" EVE* fn_800ADFE0(EVE* self) {
    fn_80120F20(self);
    *(void**)self = lbl_8044AD10;
    self->u0a = 0xd;
    self->f24 = 0;
    memset(&self->sub28, 0, 0x24);
    self->f4c = 0;
    self->f50 = 0;
    self->f54 = 0;
    self->f58 = 0;
    self->f20 = 0;
    return self;
}

// ---- fn_800AE050: instance factory (allocate + construct if mdf is 0, then owner store) ------
// NONMATCHING: 95% branch layout (target jumps to the alloc block with beq and joins with b); logic verified
extern "C" EVE* fn_800AE050(OBJ* obj, EVE* e) {
    if (e == 0) {
        e = (EVE*)fn_8001CBD8(lbl_804A807C, 0x5c);
        if (e != 0) {
            e = fn_800ADFE0(e);
        }
    }
    e->owner18 = obj;
    return e;
}

extern "C" EVE* fn_800AE0B0(void* unused, OBJ* obj, EVE* e) {
    return fn_800AE050(obj, e);
}

// ---- EVE::Destroy -----------------------------------------------------------------------------
void EVE::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        fn_80120F5C(this, a, b);
        if (f24 != 0) {
            fn_80193D5C(&sub28, f24, 1);
            fn_80193BA8(f24);
        }
        if (f4c != 0) {
            fn_800403C4(lbl_804A807C, f4c);
        }
        if (f58 != 0) {
            fn_800403C4(lbl_804A807C, f58);
        }
        if (f20 != 0) {
            f20->EmptyContent();
            fn_800403C4(lbl_804A807C, f20);
        }
        if (a != 0) {
            delete this;
        }
    }
}

// ---- EVE_tt_ObjArray::EmptyContent ------------------------------------------------------------
void EVE_tt_ObjArray::EmptyContent() {
    count = 0;
    fn_800403C4(lbl_804A807C, items);
    items = 0;
}

// ---- EVE::~EVE (deleting variant comes from operator delete) ---------------------------------
EVE::~EVE() {
}

// ---- EVE::Reinit ------------------------------------------------------------------------------
void EVE::Reinit() {
    fn_801210A4(this);
    if (f24 != 0) {
        fn_801944E0(owner18, &sub28, f24, 0);
    }
}

// ---- EVE::po_Duplicate ------------------------------------------------------------------------
// NONMATCHING: 96% register allocation (target keeps 8 GPRs live) and one extra reload of dst->f20; logic verified
EVE* EVE::po_Duplicate(OBJ* o, unsigned long flags, MDF* m) {
    EVE* dst = (EVE*)vf25(o, m);
    dst->f24 = f24;
    if (f24 != 0) {
        LOA_AddRefToAddress__FPvl(f24, 1);
    }
    dst->f20 = (EVE_tt_ObjArray*)fn_8001CBD8(lbl_804A807C, 8);
    dst->f20->count = 0;
    dst->f20->items = 0;
    EVE_tt_ObjArray* src = f20;
    EVE_tt_ObjArray* d = dst->f20;
    if (src == 0) {
        d->EmptyContent();
        d->count = 0;
        d->items = 0;
    } else {
        unsigned long n = src->count;
        if (n != d->count) {
            d->count = n;
            d->items = fn_800404E8(lbl_804A807C, d->items, n * 4);
        }
        memcpy(d->items, src->items, n * 4);
    }
    fn_80193CDC(&dst->sub28, dst->f24, 1, dst->f20);
    if (f4c != 0) {
        dst->f4c = (EVE_LabelRec*)fn_8001CBD8(lbl_804A807C, f50 * 8);
        dst->f50 = f50;
        memcpy(dst->f4c, f4c, f50 * 8);
    }
    fn_8012107C(this, o, dst, flags);
    return dst;
}

// ---- EVE::pt_SearchLabel ----------------------------------------------------------------------
EVE_LabelRec* EVE::pt_SearchLabel(unsigned long label) {
    for (unsigned long i = 0; i < f50; i++) {
        if (label == f4c[i].label4) {
            return &f4c[i];
        }
    }
    return 0;
}

// ---- EVE::Apply -------------------------------------------------------------------------------
void EVE::Apply() {
    if (f24 == 0) {
        return;
    }
    lbl_8054DF98 = this;
    fn_80188828(f24, &sub28, 1, lbl_8054DBB8);
}

// ---- EVE::ApplyEffects (static: works on the global apply list) --------------------------------
extern void* lbl_804AC598[0x100];
extern EVE_Sub lbl_804AC998[0x100];

void EVE::ApplyEffects() {
    for (unsigned long i = 0; i < lbl_8054DDDC; i++) {
        fn_80188828(lbl_804AC598[i], &lbl_804AC998[i], 1, lbl_8054DBB8);
        EVE_Sub* sub = &lbl_804AC998[i];
        if (sub->items == 0 || (sub->items->flags6 & 1) == 0) {
            fn_80193D5C(sub, lbl_804AC598[i], 1);
            fn_80193BA8(lbl_804AC598[i]);
            lbl_8054DDDC = lbl_8054DDDC - 1;
            lbl_804AC598[i] = lbl_804AC598[lbl_8054DDDC];
            memcpy(sub, &lbl_804AC998[lbl_8054DDDC], 0x24);
        }
    }
}

// ---- fn_800AE500: add a source list to the apply list ----------------------------------------
extern "C" long fn_800AE500(long owner, EVE_Src* src) {
    if (lbl_8054DDDC == 0x100) {
        return 0x100;
    }
    for (unsigned long i = 0; i < src->count; i++) {
        src->items[i].flagsA |= 0x100;
        src->items[i].flagsA = (unsigned short)(src->items[i].flagsA & 0xFFFFFDFF);
    }
    LOA_AddRefToAddress__FPvl(src, 1);
    lbl_804AC598[lbl_8054DDDC] = src;
    fn_80193CDC(&lbl_804AC998[lbl_8054DDDC], src, 1, 0);
    fn_801944E0((void*)owner, &lbl_804AC998[lbl_8054DDDC], src, 1);
    unsigned long n = lbl_8054DDDC + 1;
    lbl_8054DDDC = n;
    return n - 1;
}

// ---- fn_800AE5F8: set a long in one item of an apply slot -------------------------------------
extern "C" void fn_800AE5F8(unsigned long idx, unsigned long item, long v) {
    if (idx < lbl_8054DDDC) {
        EVE_Sub* sub = &lbl_804AC998[idx];
        if (item < sub->count8) {
            sub->items[item].v8 = v;
        }
    }
}

// ---- fn_800AE634: release every apply slot ----------------------------------------------------
extern "C" void fn_800AE634() {
    for (unsigned long i = 0; i < lbl_8054DDDC; i++) {
        fn_80193D5C(&lbl_804AC998[i], lbl_804AC598[i], 1);
        fn_80193BA8(lbl_804AC598[i]);
    }
    lbl_8054DDDC = 0;
}

// ---- fn_800AE6B0: the EVE applied last, if it is of type 0xD -----------------------------------
extern "C" EVE* fn_800AE6B0() {
    if (lbl_8054DF98 == 0 || lbl_8054DF98->u0a != 0xd) {
        return 0;
    }
    return lbl_8054DF98;
}

// ---- EVE::p_Callback_LoadEVE (LOA load callback) ----------------------------------------------
// NONMATCHING: 98% register allocation in the loops (target counter in r25) and one extra reload of e->f20
void* EVE::p_Callback_LoadEVE(LOA_tt_Ref* arg0) {
    void* cur;
    unsigned long sz;
    cur = fn_8003101C(lbl_8054DD80, arg0, &sz, 0, 0, -1);
    if (cur == 0) {
        return 0;
    }
    EVE* e = fn_800AE050(arg0->obj8, 0);
    cur = fn_801216E8(e, cur, arg0->n4);
    if (cur == 0) {
        if (e != 0) {
            delete e;
        }
        return 0;
    }
    unsigned long id = fn_8002CCDC(&cur, 2, 0, 0);
    if (id != 0) {
        fn_800312A4(id, &e->f24, p_Callback_LoadTrl, 0, 0);
    }
    e->f50 = fn_8002CCDC(&cur, 2, 0, 0);
    if (e->f50 != 0) {
        e->f4c = (EVE_LabelRec*)fn_8001CBD8(lbl_804A807C, e->f50 * 8);
        for (unsigned long i = 0; i < e->f50; i++) {
            e->f4c[i].fl0 = fn_8002CE54(&cur, 2, 0);
            e->f4c[i].label4 = fn_8002CCDC(&cur, 2, 0, 0);
            fn_8002D720(0, &cur, 0x20, 1, 0);
            fn_8002DD9C(0, &cur, 1, 0);
        }
    }
    e->f20 = (EVE_tt_ObjArray*)fn_8001CBD8(lbl_804A807C, 8);
    e->f20->count = 0;
    e->f20->items = 0;
    if (e->u08 >= 3) {
        unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
        for (unsigned long i = 0; i < n; i++) {
            unsigned long v = fn_8002CCDC(&cur, 2, 0, 0);
            EVE_tt_ObjArray* a = e->f20;
            a->count = a->count + 1;
            a->items = fn_800404E8(lbl_804A807C, a->items, a->count * 4);
            ((unsigned long*)a->items)[a->count - 1] = v;
        }
    }
    if (e->u08 > 1) {
        e->f54 = fn_8002CCDC(&cur, 2, 0, 0);
        e->f58 = fn_8001CBD8(lbl_804A807C, e->f54 * 4);
        for (unsigned long i = 0; i < e->f54; i++) {
            ((unsigned long*)e->f58)[i] = fn_8002CCDC(&cur, 2, 0, 0);
        }
    }
    fn_801217E8(e, arg0->n4);
    return e;
}

// ---- EVE::Load (static) -----------------------------------------------------------------------
long EVE::Load(OBJ* obj, unsigned long n, void** p) {   // non-static: r3 (this) is unused
    fn_800312A4(n, p, p_Callback_LoadEVE, obj, 0);
    return 1;
}

// ---- EVE::AfterLoading ------------------------------------------------------------------------
void EVE::AfterLoading() {
    if (f24 != 0) {
        AfterLoadingTrl((EVE_tt_ListTracks*)f24);
        if (u08 >= 3) {
            if (f20->count != 0) {
                for (unsigned long i = 0; i < f20->count; i++) {
                    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (char*)f20->items + i * 4, 0, 0);
                }
            } else {
                if ((f24->flags8 & 0x20) != 0 && f24->p28 != 0) {
                    f20->CopyContent(f24->p28);
                }
            }
        } else {
            if ((f24->flags8 & 0x20) != 0 && f24->p28 != 0) {
                f20->CopyContent(f24->p28);
            }
        }
        fn_80193CDC(&sub28, f24, 1, f20);
        for (unsigned long i = 0; i < f54; i++) {
            fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (char*)f58 + i * 4, 0, 0);
        }
    }
}
