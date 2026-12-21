// Engine GRP (group object) functions of packet D0381: engine 0x800B07CC-0x800B1290.
// GRP layout (raw offsets, 0x3C bytes): +0x00 vtable, +0x08 u16, +0x0A u16 (= 4 by the ctor),
// +0x18 OBJ* owner (set by spo_GetNewGRPInstance), +0x20 TOOarr* (ref-counted list via LOA, 0 = none),
// +0x24 TOOarr children (OBJ* elements), +0x38 unsigned long (flags, set by po_Duplicate).
// TOOarr: +0x0 data, +0x4 stride, +0xC count.
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix { char pad[0x90]; };   // 0x90 bytes (see MTH_TrMatrixInvert: Matrix44 at +0x40, vector at +0x80, flag +0x8C)
struct WOR;
struct LOA_tt_Ref { char p0[4]; unsigned long x4; OBJ* x8; };
struct TOOarr { void* data; unsigned long stride; unsigned long x8; unsigned long count; };

// Engine members used by the GRP functions (only what is called here).
struct OBJ {
    OBJ* po_Duplicate(unsigned long, MTH_tt_TrMatrix*, unsigned long, unsigned long);
    void Reinit();
    void SymmetrizeIfNeeded(unsigned long);
    void AfterReinitPass();
    void ChangeReference(OBJ*, OBJ*);
    void UpdateInheritApplyFlag();
    void UpdateInheritRenderFlag();
    void UpdateRenderState(unsigned char);
    void CleanIfOld(unsigned long);
    void UpdateWorld(WOR*);
};
struct ViD { void OBJListInsert(OBJ*); };
struct MDF { void ChangeControlRender(unsigned long); };

extern char lbl_804A807C[0x480];                 // engine heap
extern char lbl_8044AF00[];                      // vtable of GRP
extern void* lbl_8054DD84;                       // universe (ViD)
extern void* lbl_8054DD80;                       // LOA loader

extern "C" void fn_80120F20(void*);              // base ctor
extern "C" void fn_80120F5C(void*, unsigned long, unsigned long);   // base destroy
extern "C" void fn_801210A4(void*);
extern "C" void fn_8012107C(void*, void*, void*, unsigned long);
extern "C" void fn_80025028(void*);              // TOOarray ctor
extern "C" void fn_80025044(void*, long);        // TOOarray dtor
extern "C" void fn_80025094(void*, unsigned long, unsigned long, unsigned long);
extern "C" void fn_80025120(void*);
extern "C" void fn_800403C4(void*, void*);       // heap free
extern "C" void* fn_800400DC(void*, unsigned long, void*);
extern "C" unsigned long* fn_802CC540(long);
extern "C" MTH_tt_TrMatrix* fn_8006D108(void*, long, long);
extern "C" void fn_800B3400(void*);
extern "C" void fn_801117E4(void*, unsigned long, unsigned long);
extern "C" void fn_800B47EC(void*, void*);
extern "C" unsigned long fn_80113520(void*);
extern "C" void* fn_8003101C(void*, void*, unsigned long*, long, long, long);
extern "C" void* fn_801216E8(void*, void*, unsigned long);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" void fn_801217E8(void*, unsigned long);
extern "C" void fn_8002D720(void*, void*, unsigned long, unsigned long, unsigned long);
extern "C" void fn_8002DD9C(void*, void*, unsigned long, unsigned long);
extern "C" void fn_800312A4(unsigned long, void*, void*, void*, unsigned long);
extern "C" void fn_80113E74();
extern "C" void fn_800B3784();
extern "C" long fn_800B465C(void*, void*, long);
extern "C" long fn_800B3DCC(void*, void*, void*);
extern "C" void* __ct__3GRPFv(void*);

void LOA_AddRefToAddress(void*, long);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*);
void MTH_TrMatrixMul(MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*);

struct GRP {
    void* vt;                     // 0x00
    char p04[4];
    unsigned short x08;           // 0x08
    unsigned short x0A;           // 0x0A
    char p0C[0xC];
    OBJ* owner;                   // 0x18
    char p1C[4];
    TOOarr* refs;                 // 0x20
    TOOarr children;              // 0x24
    char p34[4];
    unsigned long x38;            // 0x38

    GRP();
    ~GRP();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    static GRP* spo_GetNewGRPInstance(OBJ* owner, MDF* mdf);
    GRP* po_GetNewInstance(OBJ* owner, MDF* mdf);
    void Destroy(unsigned long, unsigned long);
    unsigned long u32_GetAbleFlags();
    OBJ* po_Duplicate(OBJ* parent, unsigned long flags, MDF* mdf);
    void Reinit();
    void AfterReinitPass();
    void ChangeReference(OBJ* oldo, OBJ* newo);
    void ChangeControlApply(unsigned long, unsigned long);
    void ChangeControlRender(unsigned long);
    void UpdateRenderState(unsigned char);
    void CleanIfOld(unsigned long);
    void UpdateWorld(WOR*);
    static GRP* p_Callback_LoadGRP(LOA_tt_Ref* ref);
    long Load(OBJ* obj, unsigned long a, void** pp);
};

static inline OBJ* GRP_Child(const GRP* g, unsigned long i) {
    return *(OBJ**)((char*)g->children.data + i * g->children.stride);
}

// ---- 0x800B07CC: GRP::GRP()
GRP::GRP() {
    fn_80120F20(this);
    vt = lbl_8044AF00;
    fn_80025028(&children);
    x0A = 4;
    refs = 0;
    x38 = 0;
}

// Calls the virtual slot 0x8 (deleting dtor) of an object: vptr loaded after the arguments, as the asm does.
struct GRP_VDel { virtual void del(short); };   // vtable slot 0x8 (deleting destructor)
static inline void GRP_VDelete(void* p) {
    ((GRP_VDel*)p)->del(1);
}

// ---- 0x800B0824: GRP::spo_GetNewGRPInstance(OBJ* owner, MDF* mdf) (static): reuses mdf, else pool-allocates
GRP* GRP::spo_GetNewGRPInstance(OBJ* owner, MDF* mdf) {
    GRP* g;
    if (mdf != 0) {
        g = (GRP*)mdf;
    } else {
        unsigned long* cur = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx = cur != 0 ? cur[*(unsigned long*)(heap + 0x388)] : 0;
        void* pool = *(void**)(heap + idx * 0x2C + 0x3C);
        g = (GRP*)fn_800400DC(heap, 0x3C, pool);
        if (g != 0) {
            g = (GRP*)__ct__3GRPFv(g);
        }
    }
    g->owner = owner;
    return g;
}

// ---- 0x800B08B8: GRP::po_GetNewInstance(OBJ* owner, MDF* mdf) (static)
GRP* GRP::po_GetNewInstance(OBJ* owner, MDF* mdf) {  // non-static: r3 is the unused this
    GRP* g = spo_GetNewGRPInstance(owner, mdf);
    fn_80025094(&g->children, 4, 1, 1);
    return g;
}

// ---- 0x800B0904: GRP::Destroy(unsigned long a1, unsigned long a2)
void GRP::Destroy(unsigned long a1, unsigned long a2) {
    if (a2 == 0 && refs != 0) {
        fn_800B3400(refs);
    }
    unsigned long n = children.count;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* c = GRP_Child(this, i);
        *(unsigned long*)((char*)c + 0x8C) = 0;
        unsigned short w = *(unsigned short*)((char*)owner + 0x76);
        if (w != 0) {
            *(unsigned short*)((char*)c + 0x76) = w;
        }
        fn_801117E4(c, a2, 0);
    }
    fn_80025120(&children);
    if (a2 == 0) {
        fn_80120F5C(this, a1, a2);
        if (a1 != 0 && this != 0) {
            GRP_VDelete(this);
        }
    }
}

// ---- 0x800B09E4: GRP::~GRP() (deleting form: flag > 0 frees the object)
GRP::~GRP() {
    fn_80025044(&children, -1);
}

// ---- 0x800B0A44: GRP::u32_GetAbleFlags()
unsigned long GRP::u32_GetAbleFlags() {
    if (refs != 0) {
        return 0;
    }
    unsigned long i;
    unsigned long flags = 0;
    unsigned long n = children.count;
    for (i = 0; i < n; i++) {
        OBJ* c = GRP_Child(this, i);
        if (c != 0) {
            flags |= fn_80113520(c);
        }
    }
    return flags;
}

// NONMATCHING: 99.3% n/c callee-saved pair (r30/r31) swapped; frame, slots and calls match (logic verified)
// ---- 0x800B0AC0: GRP::po_Duplicate(OBJ* parent, unsigned long flags, MDF* mdf)
struct GRP_VNew {   // dummy class with filler virtuals up to the slot 0x6C (= 8 + 4 * 25): po_GetNewInstance
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual GRP* f25(OBJ*, MDF*);
};
OBJ* GRP::po_Duplicate(OBJ* parent, unsigned long flags, MDF* mdf) {
    GRP* n = ((GRP_VNew*)this)->f25(parent, mdf);
    n->refs = refs;
    n->x38 = flags;
    if (refs != 0) {
        LOA_AddRefToAddress(refs, 1);
    }
    for (unsigned long i = 0; i < children.count; i++) {
        OBJ* c = GRP_Child(this, i);
        if (c != 0) {
            MTH_tt_TrMatrix m1;
            MTH_tt_TrMatrix m0;
            MTH_TrMatrixInvert(&m1, fn_8006D108(owner, 1, 1));
            MTH_TrMatrixMul(&m0, fn_8006D108(c, 1, 1), &m1);
            MTH_TrMatrixMul(&m1, &m0, fn_8006D108(parent, 1, 1));
            OBJ* nc = c->po_Duplicate(flags, &m1, 0, 0);
            ((ViD*)lbl_8054DD84)->OBJListInsert(nc);
            fn_800B47EC(n, nc);
        }
    }
    fn_8012107C(this, parent, n, flags);
    return (OBJ*)n;
}

// NONMATCHING: 98.4% loop registers: target has i=r31 n=r30 c=r29, ours c=r31 i=r29 (logic verified)
// ---- 0x800B0C00: GRP::Reinit()
void GRP::Reinit() {
    fn_801210A4(this);
    unsigned long n = children.count;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* c = GRP_Child(this, i);
        if (c != 0) {
            c->Reinit();
            c->SymmetrizeIfNeeded(*(unsigned long*)((char*)owner + 0x14));
        }
    }
}

// ---- 0x800B0C74: GRP::AfterReinitPass()
void GRP::AfterReinitPass() {
    unsigned long i;
    unsigned long n = children.count;
    for (i = 0; i < n; i++) {
        OBJ* c = GRP_Child(this, i);
        if (c != 0) {
            c->AfterReinitPass();
        }
    }
}

// ---- 0x800B0CD0: GRP::ChangeReference(OBJ* oldo, OBJ* newo)
void GRP::ChangeReference(OBJ* oldo, OBJ* newo) {
    if (refs != 0) {
        for (unsigned long i = 0; i < refs->count; i++) {
            unsigned long* e = (unsigned long*)((char*)refs->data + i * refs->stride);
            if (*e == (unsigned long)oldo) {
                *e = (unsigned long)newo;
            }
        }
    } else {
        for (unsigned long i = 0; i < children.count; i++) {
            OBJ* c = GRP_Child(this, i);
            if (c != 0) {
                c->ChangeReference(oldo, newo);
            }
        }
    }
}

// ---- 0x800B0D84-0x800B0D94: one-instruction stubs of the engine (kept as unnamed functions)
extern "C" void fn_800B0D84() {}
extern "C" void fn_800B0D88() {}
extern "C" long fn_800B0D8C() { return 0; }
extern "C" long fn_800B0D94() { return 0; }

// ---- 0x800B0D9C: GRP::ChangeControlApply(unsigned long, unsigned long a2)
void GRP::ChangeControlApply(unsigned long, unsigned long a2) {
    if (a2 == 0) {
        for (unsigned long i = 0; i < children.count; i++) {
            OBJ* c = GRP_Child(this, i);
            if (c != 0) {
                c->UpdateInheritApplyFlag();
            }
        }
    }
}

// ---- 0x800B0E00: GRP::ChangeControlRender(unsigned long a)
void GRP::ChangeControlRender(unsigned long a) {
    ((MDF*)this)->ChangeControlRender(a);
    for (unsigned long i = 0; i < children.count; i++) {
        OBJ* c = GRP_Child(this, i);
        if (c != 0) {
            c->UpdateInheritRenderFlag();
        }
    }
}

// ---- 0x800B0E60: GRP::UpdateRenderState(unsigned char a)
// Slot 0x5C (= 8 + 4 * 21) is a no-arg virtual (empty blr in the base, see ACT_80088D68.cpp vf21): r4 is not passed on.
struct GRP_VURS {   // dummy class with filler virtuals up to the slot
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21();
};
void GRP::UpdateRenderState(unsigned char a) {
    ((GRP_VURS*)this)->f21();
    if ((unsigned char)a == 2) {
        for (unsigned long i = 0; i < children.count; i++) {
            OBJ* c = GRP_Child(this, i);
            if (c != 0) {
                c->UpdateRenderState((unsigned char)a);
            }
        }
    }
}

// ---- 0x800B0EE0: GRP::CleanIfOld(unsigned long a)
void GRP::CleanIfOld(unsigned long a) {
    if (refs != 0) {
        for (unsigned long i = 0; i < refs->count; i++) {
            OBJ* c = *(OBJ**)((char*)refs->data + i * refs->stride);
            if (c != 0) {
                c->CleanIfOld(a);
            }
        }
    } else {
        for (unsigned long i = 0; i < children.count; i++) {
            OBJ* c = GRP_Child(this, i);
            if (c != 0) {
                c->CleanIfOld(a);
            }
        }
    }
}

// ---- 0x800B0F90: GRP::UpdateWorld(WOR* w)
void GRP::UpdateWorld(WOR* w) {
    if (refs != 0) {
        for (unsigned long i = 0; i < refs->count; i++) {
            OBJ* c = *(OBJ**)((char*)refs->data + i * refs->stride);
            if (c != 0) {
                c->UpdateWorld(w);
            }
        }
    } else {
        for (unsigned long i = 0; i < children.count; i++) {
            OBJ* c = GRP_Child(this, i);
            if (c != 0) {
                c->UpdateWorld(w);
            }
        }
    }
}

// ---- 0x800B1040: b_GetOOBox tail call into the engine box helper on the children array
extern "C" long fn_800B1040(GRP* self, void* box, long flag) {
    return fn_800B465C((char*)self + 0x24, box, flag);
}

// ---- 0x800B1048: b_GetOOBoxFromObjList tail call into the engine helper on the children array
extern "C" long fn_800B1048(GRP* self, void* list, void* box) {
    return fn_800B3DCC((char*)self + 0x24, list, box);
}

// ---- 0x800B1050: GRP::p_Callback_LoadGRP(LOA_tt_Ref* ref) (static LOA load callback)
GRP* GRP::p_Callback_LoadGRP(LOA_tt_Ref* ref) {
    void* cur;
    unsigned long cnt;
    unsigned long a;
    GRP* g;
    unsigned long i;
    cur = fn_8003101C(lbl_8054DD80, ref, &cnt, 0, 0, -1);
    if (cur == 0) {
        return 0;
    }
    g = spo_GetNewGRPInstance(ref->x8, 0);
    cur = fn_801216E8(g, cur, ref->x4);
    if (cur == 0) {
        if (g != 0) {
            GRP_VDelete(g);
        }
        return 0;
    }
    unsigned long v = fn_8002CCDC(&cur, 2, 0, 0);
    if (v != 0) {
        fn_800312A4(v, &g->refs, (void*)fn_800B3784, 0, 0);
    }
    if (g->x08 >= 1) {
        cnt = fn_8002CCDC(&cur, 2, 0, 0);
        if (cnt != 0) {
            fn_80025120(&g->children);
            fn_80025094(&g->children, 4, cnt, 1);
            for (i = 0; i < cnt; i++) {
                a = fn_8002CCDC(&cur, 2, 0, 0);
                fn_8002CCDC(&cur, 2, 0, 0);
                g->children.count = g->children.count + 1;
                void* elem = (char*)g->children.data + (g->children.count - 1) * g->children.stride;
                fn_800312A4(a, elem, (void*)fn_80113E74, ref->x8 != 0 ? *(void**)((char*)ref->x8 + 0x80) : 0, 0);
            }
        }
        fn_8002D720(0, &cur, 0x40, 3, 0);
        if (g->x08 >= 2) {
            fn_8002DD9C(0, &cur, 3, 0);
        }
    }
    fn_801217E8(g, ref->x4);
    return g;
}

// ---- 0x800B1250: GRP::Load(OBJ* obj, unsigned long a, void** pp)
long GRP::Load(OBJ* obj, unsigned long a, void** pp) {
    fn_800312A4(a, pp, (void*)GRP::p_Callback_LoadGRP, obj, 0);
    return 1;
}
