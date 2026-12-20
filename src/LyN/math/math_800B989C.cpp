// Engine: LG (light object of the LG module) and LG_model (its entry table), 0x800B989C-0x800BA914 (packet D0253).
// LG object (0x2C bytes, heap lbl_804A807C): +0x00 vptr (lbl_8044B350), +0x04 flags (0x80 set at construction and in
//   AfterLoading), +0x08 u16, +0x0A u16 (0x1F at construction), +0x18 owner OBJ*, +0x20 LG_model*, +0x24 OBJ* (second
//   reference), +0x28 K3D_GizmosArray* (0x238 bytes, built by ApplyAlways).
// LG_model (0x10 bytes): +0x00 u16, +0x02 u16 (bit 0 = resolved in AfterLoading), +0x04 count, +0x08 LG_Ent[count],
//   +0x0C u32 (1 when loaded by fn_800BA1F0). LG_Ent (8 bytes): +0x00 OBJ* (p0), +0x04 u32 (n4, gizmo index; reset to 0
//   when >= 0x100 in ApplyAlways).
// OBJ flags word (+0x18 of an OBJ): 0x10000000 guards the release/ref-count calls, 0x20000000 disables ApplyAlways.
// Same layout and callback pattern as the GZ class (CAM/CAM_800B4938.cpp).
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;
struct LOA_tt_Ref { char p0[4]; void* f4; OBJ* f8; };
struct OBJ_ { char p0[0x18]; unsigned long flags18; char p1c[0x44]; unsigned long f60; };   // local view of OBJ fields
struct K3D_GizmosArray {                                // 0x238 bytes, see ApplyAlways
    void SetGizmosNumber(unsigned long n);
    void ResetIndex();
};
struct OBJ { void SetGizmo(K3D_GizmosArray* g, MDF* m); };

extern char lbl_8044B350[];                             // LG vtable
extern char lbl_804A807C[0x480];                        // heap manager
extern void* lbl_8054DD80;                              // resource loader
extern void* lbl_8054DD84;                              // resource loader (second)

extern "C" void* __ct__15K3D_GizmosArrayFv(void* self);
extern "C" void* __dt__15K3D_GizmosArrayFv(void* self, short del);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80120F20(void* self);                                  // base constructor
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b); // base destroy
extern "C" void fn_8012107C(void* self, void* owner, void* node, unsigned long a);
extern "C" void fn_801217E8(void* node, void* cur);
extern "C" long fn_801216E8(void* node, long cur, void* src);
extern "C" long fn_8003101C(void* loader, void* src, long* out, long x, long y, long z);
extern "C" unsigned long fn_8002CCDC(long* s, long kind, long a, long b);
extern "C" void fn_8002DD9C(void* dst, long* s, long kind, long n);
extern "C" void fn_800312A4(unsigned long id, void* slot, void* cb, void* ctx, long flags);
extern "C" void fn_80137B4C(void* a, void* b, void* c, long d, long e);
extern "C" long fn_80031E0C(void* p);
extern "C" void fn_801117E4(void* p, long a, long b);
extern "C" void* fn_8006D108(void* o, long a, long b);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* memset(void* dst, int c, unsigned long n);
void Priv_ReadDOEf32(float* f, void** s, unsigned char k, const char* n);
void LOA_AddRefToAddress(void* p, long n);
long LOA_u32_GetRefCount(void* p);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* o, const MTH_tt_TrMatrix* i);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* b, const MTH_tt_Matrix44* c);
extern "C" void fn_800BA048(MTH_tt_Matrix44* dst, const void* src);

struct LG_Ent { void* p0; unsigned long n4; };

struct LG_model {
    unsigned short h00;
    unsigned short h02;
    unsigned long count04;
    LG_Ent* entries08;
    unsigned long u0C;

    void Destroy();
    void ReleaseContent();
    void CopyContentFrom(LG_model* src);
    void AfterLoading();
    char* pc_LoadDataFromBuffer(char* buf);
};

struct LG {
    void* vptr;                 // +0x00
    unsigned long flags04;      // +0x04
    unsigned short h08;         // +0x08
    unsigned short u0A;         // +0x0A
    char p0C[0xC];
    OBJ* f18;                   // +0x18 owner
    char p1C[4];
    LG_model* f20;              // +0x20
    OBJ* f24;                   // +0x24
    K3D_GizmosArray* f28;       // +0x28

    void Destroy(unsigned long a, unsigned long b);
    LG* po_Duplicate(OBJ* o, unsigned long a, MDF* m);
    void ChangeReference(OBJ* p1, OBJ* p2);
    void ApplyAlways();
    LG* po_GetNewInstance(OBJ* o, MDF* m);
    static LG* spo_GetNewLGInstance(OBJ* o, MDF* m);
    void AfterLoading();
    long Load(OBJ* o, unsigned long id, void** slot);
    static LG* p_Callback_LoadLG(LOA_tt_Ref* ref);
};

// Virtual dispatch view of an LG: slot N sits at vtable +8 + 4*N (two header words before the first virtual).
// Slot 0 (+8) is called with a long argument; slot 25 (+0x6C) is po_GetNewInstance.
class LG_Virt {
public:
    virtual void v0(long arg);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual LG* v25(OBJ* o, MDF* m);
};

static inline void LG_VCall0(LG* self, long arg) {
    ((LG_Virt*)self)->v0(arg);
}

// ---- LG_model ----

extern "C" LG_model* __ct__8LG_modelFv(LG_model* self) {
    self->h00 = 0;
    self->h02 = 0;
    self->count04 = 0;
    self->entries08 = 0;
    self->u0C = 0;
    return self;
}

void LG_model::Destroy() {
    if (u0C == 0 || fn_80031E0C(this) != 0) {
        ReleaseContent();
        fn_800403C4(lbl_804A807C, this);
    }
}

void LG_model::ReleaseContent() {
    if (entries08 != 0) {
        if (h02 & 1) {
            for (unsigned long i = 0; i < count04; i++) {
                void* p = entries08[i].p0;
                if (p != 0 && !(((OBJ_*)p)->flags18 & 0x10000000)) fn_801117E4(p, 0, 0);
                entries08[i].p0 = 0;
            }
        }
        fn_800403C4(lbl_804A807C, entries08);
        entries08 = 0;
    }
}

void LG_model::CopyContentFrom(LG_model* src) {
    u0C = src->u0C;
    h00 = src->h00;
    h02 = src->h02;
    count04 = src->count04;
    if (count04 != 0) {
        entries08 = (LG_Ent*)fn_8001CBD8(lbl_804A807C, src->count04 << 3);
        memcpy(entries08, src->entries08, count04 << 3);
        for (unsigned long i = 0; i < count04; i++) {
            void* p = entries08[i].p0;
            if (p != 0 && !(((OBJ_*)p)->flags18 & 0x10000000)) LOA_AddRefToAddress(p, 1);
        }
    } else {
        entries08 = 0;
    }
}

// ---- LG object: construction, factories, destruction ----

// NONMATCHING: 90.3% constant stores scheduled differently (the target materialises 0x1F and 0x80 first)
extern "C" LG* __ct__2LGFv(LG* self) {
    fn_80120F20(self);
    self->vptr = lbl_8044B350;
    self->flags04 |= 0x80;
    self->u0A = 0x1f;
    self->f20 = 0;
    self->f28 = 0;
    self->f24 = 0;
    return self;
}

LG* LG::spo_GetNewLGInstance(OBJ* o, MDF* m) {
    LG* p;
    if (m != 0) {
        p = (LG*)m;
    } else {
        p = (LG*)fn_8001CBD8(lbl_804A807C, 0x2c);
        if (p != 0) p = __ct__2LGFv(p);
    }
    p->f18 = o;
    return p;
}

LG* LG::po_GetNewInstance(OBJ* o, MDF* m) {
    return spo_GetNewLGInstance(o, m);
}

void LG::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        fn_80120F5C(this, a, b);
        if (f24 == f18) f24 = 0;
        if (f24 != 0 && !(((OBJ_*)f24)->flags18 & 0x10000000)) fn_801117E4(f24, 0, 0);
        f24 = 0;
        if (f20 != 0) {
            f20->Destroy();
            f20 = 0;
        }
        if (f28 != 0) __dt__15K3D_GizmosArrayFv(f28, 1);
        if (a != 0 && this != 0) LG_VCall0(this, 1);
    }
}

extern "C" LG* __dt__2LGFv(LG* self, short del) {
    if (self != 0 && (long)del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

LG* LG::po_Duplicate(OBJ* o, unsigned long a, MDF* m) {
    LG* node = ((LG_Virt*)this)->v25(o, m);
    fn_8012107C(this, o, node, a);
    node->f20 = f20;
    if (f20 != 0) {
        if (f20->u0C == 0) {
            LG_model* nm = (LG_model*)fn_8001CBD8(lbl_804A807C, 0x10);
            if (nm != 0) nm = __ct__8LG_modelFv(nm);
            node->f20 = nm;
            node->f20->CopyContentFrom(f20);
        } else {
            LOA_AddRefToAddress(f20, 1);
        }
    }
    node->f24 = f24;
    if (f24 != 0 && !(((OBJ_*)f24)->flags18 & 0x10000000)) LOA_AddRefToAddress(f24, 1);
    return node;
}

void LG::ChangeReference(OBJ* p1, OBJ* p2) {
    if (f24 == p1) {
        if (f24 != 0 && !(((OBJ_*)f24)->flags18 & 0x10000000)) fn_801117E4(f24, 0, 0);
        f24 = p2;
        if (p2 != 0 && !(((OBJ_*)p2)->flags18 & 0x10000000)) LOA_AddRefToAddress(p2, 1);
    }
    if (f20 != 0) {
        for (unsigned long i = 0; i < f20->count04; i++) {
            LG_Ent* e = &f20->entries08[i];
            if (e->p0 == p1) {
                e->p0 = p2;
                if (p2 != 0 && !(((OBJ_*)p2)->flags18 & 0x10000000)) LOA_AddRefToAddress(p2, 1);
                if (p1 != 0 && !(((OBJ_*)p1)->flags18 & 0x10000000)) {
                    fn_801117E4(p1, 0, 0);
                    if (LOA_u32_GetRefCount(p1) == 0) return;
                }
            }
        }
    }
}

// ---- per-frame: rebuild the gizmo set of the owner ----

// NONMATCHING: 92.2% register allocation of the loop and gizmo pointers (logic verified against the asm)
void LG::ApplyAlways() {
    OBJ* base0 = f18;
    if (((OBJ_*)base0)->flags18 & 0x20000000) return;
    LG_model* m = f20;
    if (m == 0) return;
    if (m->entries08 == 0) return;
    if (f28 == 0) {
        void* p = fn_8001CBD8(lbl_804A807C, 0x238);
        if (p != 0) p = __ct__15K3D_GizmosArrayFv(p);
        f28 = (K3D_GizmosArray*)p;
    }
    OBJ* base = f24;
    if (base == 0) base = f18;
    *(short*)f28 = 3;
    *(short*)((char*)f28 + 2) = 3;
    f28->SetGizmosNumber(f20->count04);
    f28->ResetIndex();
    void* mat = fn_8006D108(base, 1, 1);
    if ((char*)f28 + 8 != mat) memcpy((char*)f28 + 8, mat, 0x90);
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)((char*)f28 + 0x98), (const MTH_tt_TrMatrix*)((char*)f28 + 8));
    MTH_tt_Matrix44 inv;
    fn_800BA048(&inv, (char*)f28 + 0x98);
    for (unsigned long i = 0; i < f20->count04; i++) {
        if (f20->entries08[i].n4 >= 0x100) f20->entries08[i].n4 = 0;
        if (f20->entries08[i].p0 != 0) {
            *((unsigned char*)f28 + f20->entries08[i].n4 + 0x128) = (unsigned char)i;
            MTH_tt_Matrix44 child;
            fn_800BA048(&child, fn_8006D108(f20->entries08[i].p0, 1, 1));
            char* out = *(char**)((char*)f28 + 0x22c) + i * 0x40;
            MTH_Matrix33MulTr((MTH_tt_Matrix44*)out, &child, (const MTH_tt_Vector3*)&child.m[3][0], &inv);
        }
    }
    f18->SetGizmo(f28, (MDF*)this);
}

// ---- matrix conversion: TrMatrix (3x4 rows + translation at +0x80) to a 4x4 with w = 1 ----

extern "C" void fn_800BA048(MTH_tt_Matrix44* dst, const void* src) {
    register float* _d = (float*)dst;
    register const float* _s = (const float*)src;
    asm {
        psq_l f1, 0x0(_s), 0, 0
        psq_l f3, 0x10(_s), 0, 0
        ps_sub f0, f1, f1
        psq_l f2, 0x8(_s), 1, 0
        psq_l f4, 0x18(_s), 1, 0
        psq_l f6, 0x28(_s), 1, 0
        ps_merge00 f2, f2, f0
        psq_l f5, 0x20(_s), 0, 0
        ps_merge00 f4, f4, f0
        psq_l f7, 0x80(_s), 0, 0
        ps_merge00 f0, f6, f0
        psq_l f6, 0x88(_s), 1, 0
        psq_st f1, 0x0(_d), 0, 0
        psq_st f2, 0x8(_d), 0, 0
        psq_st f3, 0x10(_d), 0, 0
        psq_st f4, 0x18(_d), 0, 0
        psq_st f5, 0x20(_d), 0, 0
        psq_st f0, 0x28(_d), 0, 0
        psq_st f7, 0x30(_d), 0, 0
        psq_st f6, 0x38(_d), 0, 0
    }
}

extern "C" unsigned long fn_800BA09C() {
    return 0x80;
}

// ---- LG_model: stream loader ----

char* LG_model::pc_LoadDataFromBuffer(char* buf) {
    long cur = (long)buf;
    fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002DD9C(0, &cur, 1, 0);
    unsigned long count = fn_8002CCDC(&cur, 2, 0, 0);
    count04 = count;
    if (count != 0) {
        entries08 = (LG_Ent*)fn_8001CBD8(lbl_804A807C, count << 3);
        for (unsigned long i = 0; i < count04; i++) {
            entries08[i].n4 = fn_8002CCDC(&cur, 2, 0, 0);
            entries08[i].p0 = (void*)fn_8002CCDC(&cur, 2, 0, 0);
            fn_8002DD9C(0, &cur, 1, 0);
            Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
            fn_8002DD9C(0, &cur, 1, 0);
            Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
            Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
        }
    }
    return (char*)cur;
}

// Resource callback for one LG_model slot: loads the model from the slot's loader.
extern "C" LG_model* fn_800BA1F0(void** slot) {
    LG_model* m;
    long h;
    long cur = fn_8003101C(*slot, slot, &h, 0, 0, -1);
    if (cur == 0) return 0;
    m = (LG_model*)fn_8001CBD8(lbl_804A807C, 0x10);
    if (m != 0) m = __ct__8LG_modelFv(m);
    m->pc_LoadDataFromBuffer((char*)cur);
    m->u0C = 1;
    m->h02 = (unsigned short)(m->h02 & ~1);
    return m;
}

// ---- LG_model: after loading ----

void LG_model::AfterLoading() {
    if (h02 & 1) return;
    h02 = (unsigned short)(h02 | 1);
    for (unsigned long i = 0; i < count04; i++) {
        fn_80137B4C(lbl_8054DD84, lbl_8054DD80, &entries08[i], 0, 0);
        void* p = entries08[i].p0;
        if (p != 0 && !(((OBJ_*)p)->flags18 & 0x10000000)) LOA_AddRefToAddress(p, 1);
    }
}

// ---- resource load callback ----

// NONMATCHING: 99.2% register allocation of the callback locals (control flow matches)
LG* LG::p_Callback_LoadLG(LOA_tt_Ref* ref) {
    long cur;
    long h;
    cur = fn_8003101C(lbl_8054DD80, ref, &h, 0, 0, -1);
    if (cur == 0) return 0;
    LG* node = spo_GetNewLGInstance(ref->f8, 0);
    cur = fn_801216E8(node, cur, ref->f4);
    if (cur == 0) {
        if (node != 0) LG_VCall0(node, 1);
        return 0;
    }
    unsigned long kind;
    unsigned long last;
    last = fn_8002CCDC(&cur, 2, 0, 0);
    kind = node->h08;
    if (kind == 0) {
        if (last + 0x3F220000UL == 0x6660UL) {
            kind = fn_8002CCDC(&cur, 2, 0, 0);
            last = fn_8002CCDC(&cur, 2, 0, 0);
        } else {
            kind = 0;
        }
    }
    node->f24 = (OBJ*)last;
    if (kind == 0) {
        LG_model* m = (LG_model*)fn_8001CBD8(lbl_804A807C, 0x10);
        if (m != 0) m = __ct__8LG_modelFv(m);
        node->f20 = m;
        node->f20->count04 = fn_8002CCDC(&cur, 2, 0, 0);
        if (node->f20->count04 != 0) {
            node->f20->entries08 = (LG_Ent*)fn_8001CBD8(lbl_804A807C, node->f20->count04 << 3);
            memset(node->f20->entries08, 0, node->f20->count04 << 3);
            for (unsigned long i = 0; i < node->f20->count04; i++) {
                node->f20->entries08[i].p0 = (void*)fn_8002CCDC(&cur, 2, 0, 0);
                node->f20->entries08[i].n4 = fn_8002CCDC(&cur, 2, 0, 0);
            }
        }
    } else if (kind == 1) {
        LG_model* m = (LG_model*)fn_8001CBD8(lbl_804A807C, 0x10);
        if (m != 0) m = __ct__8LG_modelFv(m);
        node->f20 = m;
        node->f20->count04 = fn_8002CCDC(&cur, 2, 0, 0);
        if (node->f20->count04 != 0) {
            node->f20->entries08 = (LG_Ent*)fn_8001CBD8(lbl_804A807C, node->f20->count04 << 3);
            memset(node->f20->entries08, 0, node->f20->count04 << 3);
            for (unsigned long i = 0; i < node->f20->count04; i++) {
                node->f20->entries08[i].n4 = fn_8002CCDC(&cur, 2, 0, 0);
                node->f20->entries08[i].p0 = (void*)fn_8002CCDC(&cur, 2, 0, 0);
                fn_8002DD9C(0, &cur, 1, 0);
            }
        }
    } else if (kind == 2) {
        LG_model* m = (LG_model*)fn_8001CBD8(lbl_804A807C, 0x10);
        if (m != 0) m = __ct__8LG_modelFv(m);
        node->f20 = m;
        node->f20->count04 = fn_8002CCDC(&cur, 2, 0, 0);
        if (node->f20->count04 != 0) {
            node->f20->entries08 = (LG_Ent*)fn_8001CBD8(lbl_804A807C, node->f20->count04 << 3);
            for (unsigned long i = 0; i < node->f20->count04; i++) {
                node->f20->entries08[i].n4 = fn_8002CCDC(&cur, 2, 0, 0);
                node->f20->entries08[i].p0 = (void*)fn_8002CCDC(&cur, 2, 0, 0);
                fn_8002DD9C(0, &cur, 1, 0);
                Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
                fn_8002DD9C(0, &cur, 1, 0);
                Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
                Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
            }
        }
    } else if (kind - 3 <= 1) {
        unsigned long id = fn_8002CCDC(&cur, 2, 0, 0);
        if (id != 0) {
            fn_800312A4(id, &node->f20, (void*)fn_800BA1F0, 0, 0);
        } else {
            LG_model* m = (LG_model*)fn_8001CBD8(lbl_804A807C, 0x10);
            if (m != 0) m = __ct__8LG_modelFv(m);
            node->f20 = m;
            cur = (long)node->f20->pc_LoadDataFromBuffer((char*)cur);
        }
    }
    fn_801217E8(node, ref->f4);
    return node;
}

long LG::Load(OBJ* o, unsigned long id, void** slot) {
    fn_800312A4(id, slot, (void*)p_Callback_LoadLG, o, 0);
    return 1;
}

// ---- LG: after loading ----

void LG::AfterLoading() {
    flags04 |= 0x80;
    if (f24 == (OBJ*)((OBJ_*)f18)->f60) {
        f24 = 0;
    } else {
        fn_80137B4C(lbl_8054DD84, lbl_8054DD80, &f24, 0, 0);
    }
    if (f20 != 0) {
        f20->AfterLoading();
        for (unsigned long i = 0; i < f20->count04; i++) {
            void* p = f20->entries08[i].p0;
            if (p != 0 && p == (void*)f18) {
                if (!(((OBJ_*)p)->flags18 & 0x10000000)) fn_80031E0C(p);
                f20->entries08[i].p0 = 0;
            }
        }
    }
}
