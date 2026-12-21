// ANI (animation tracks) and DST (design structs) of the TBL module, engine 0x8009AF74-0x8009BFC4 (packet D0421).
#include "LyN/lyn.h"

struct LOA_tt_Ref { char p0[4]; unsigned long f4; OBJ* f8; };
struct EVE_tt_ListTracks;
struct EVE_tt_ListParams;
struct ViD_tt_Stock_;
struct MTH_tt_TrMatrix { char m[0x90]; };
struct OBJ { void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b); };

// Shared engine state (see the TBL file of packet D0367 for the same globals).
extern char lbl_804A807C[0x480];                  // engine heap
extern void* lbl_8054DD84;                        // universe
extern void* lbl_8054DD80;                        // LOA loader
extern long lbl_8054DE40;                         // TBL enable flag
extern float lbl_8054DBB8;                        // animation step (runtime value)
extern char lbl_8044AA28[0x40];                   // DST vtable

struct ANI {
    void* vt00;                          // 0x00
    unsigned long flags04;               // 0x04: bit 0x80000 / 0x10000 / 0x20000 / 0x40000 read by Update
    unsigned short s08;                  // 0x08: number of stored fields (>= 2 / >= 3 gates)
    unsigned short s0a;                  // 0x0A
    char p0c[0x0c];
    OBJ* owner18;                        // 0x18
    char p1c[0x04];
    void* a20[3];                        // 0x20: three slots, each has a record at rec2c
    char rec2c[0x6c];                    // 0x2C: 3 records of 0x24
    void* a98[3];                        // 0x98
    char rec_a4[0x6c];                   // 0xA4: 3 records of 0x24
    void* p110;                          // 0x110
    unsigned long u114;                  // 0x114
    char p118[0x90];                     // 0x118: float block (memset in Reinit)
    unsigned long u1a8;                  // 0x1A8: current slot index for a20
    unsigned long u1ac;                  // 0x1AC: current slot index for a98
    float f1b0, f1b4, f1b8, f1bc, f1c0;  // 0x1B0..0x1C0
    unsigned long u1c4, u1c8, u1cc, u1d0;

    static ANI* spo_GetNewANIInstance(OBJ* o, MDF* m);
    static void ToolsDestroyAll(unsigned long n, EVE_tt_ListTracks** t, EVE_tt_ListParams* p, unsigned long b);
    static void* p_Callback_LoadANI(LOA_tt_Ref* r);
    void Destroy(unsigned long a, unsigned long b, unsigned long c);
    void Destroy(unsigned long a, unsigned long b);
    long Load(OBJ* o, unsigned long u, void** pp);
};

// Design struct: 0xAC bytes, the stock block (0x8C bytes at 0x20) is copied by po_Duplicate.
struct DST {
    void* vt00;                          // 0x00
    char p04[0x04];
    unsigned short s08;                  // 0x08: count (0 = short record)
    unsigned short s0a;                  // 0x0A: set to 1 by the constructor
    char p0c[0x0c];
    OBJ* owner18;                        // 0x18
    char p1c[0x04];
    unsigned long u20, u24, u28, u2c, u30;
    float f34, f38, f3c, f40, f44;
    unsigned long u48, u4c, u50, u54, u58;
    char p5c[0x14];
    MTH_tt_Vector3 v70, v7c, v88, v94, va0;

    static DST* spo_GetNewDSTInstance(OBJ* o, MDF* m);
    static void* p_Callback_LoadDesignStruct(LOA_tt_Ref* r);
    DST* po_GetNewInstance(OBJ* o, MDF* m);
    void Destroy(unsigned long a, unsigned long b);
    DST* po_Duplicate(OBJ* o, unsigned long u, MDF* m);
    void AfterLoading();
    long Load(OBJ* o, unsigned long u, void** pp);
};

// Skeleton (only what the bone-list code reads).
struct BoneTbl { char* base0; unsigned long stride4; };
struct SKL {
    char p00[0x20];
    BoneTbl* t20;                        // 0x20
    char p24[0x58];
    void* s7c[5];                        // 0x7C: five slot blocks
    unsigned long u32_GetBoneRank(OBJ* o) const;
};
// Slot block: u0 cleared, u4 bit 31 cleared on every update.
struct SlotHdr { unsigned long u0; unsigned long u4; };
// Bone index list: count at 0, u16 items from 8.
struct BoneList { unsigned long n0; char p4[4]; unsigned short items[1]; };
// Table at d+0x6C: five list pointers at +0x10.
struct TrkTbl { char p0[0x10]; BoneList* lists[5]; };
// Event record (b): 0x20 stride, type byte at 0xC, flags at 8 of the header.
struct BDesc { char* elems0; unsigned long count4; unsigned long flags8; char pc[0x0c]; float f18; };

extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, OBJ* o, void* n, unsigned long u);
extern "C" void fn_801210A4(void* self);
extern "C" void* fn_801216E8(void* inst, void* buf, unsigned long p);
extern "C" void fn_801217E8(void* inst, unsigned long p);
extern "C" void* fn_8003101C(void* loader, LOA_tt_Ref* ref, unsigned long* info, long a, long b, long c);
extern "C" void fn_800312A4(unsigned long, void**, void* (*)(LOA_tt_Ref*), OBJ*, long);
extern "C" unsigned long fn_8002CCDC(void* cur, long kind, long flags, long extra);
extern "C" float fn_8002CE54(void* cur, long kind, long flags);
extern "C" void fn_8002CE84(void* dst, void* cur, long kind, long flags);
extern "C" void* fn_80076DE4(void* universe, void* p, unsigned long a, unsigned long b);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* sel);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long* fn_802CC540(long which);
extern "C" void fn_8009AC98(void* self, unsigned long idx, void* p);
extern "C" void fn_8009ACC4(void* self, unsigned long idx, void* p);
extern "C" void fn_8009AF30(void* self);
extern "C" void fn_800FA7F4(void* p);
extern "C" float fn_80188C50(void* a, void* rec, float f, unsigned long bit, void* p110, void* p118, unsigned long z);
extern "C" void fn_80187408(void* a, void* rec);
extern "C" void fn_80189494(void* m, OBJ* o, void* p118, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_80193D5C(void* p, void* q, long flag);
extern "C" void fn_80193CDC(void* p, void* q, long a, long b);
extern "C" void fn_801944E0(void* a, void* c, void* b, long flag);
extern "C" void fn_80193BA8(void* p);
extern "C" float fn_80196B88(void* b, long z);
extern "C" void fn_80137B4C(void* u, void* l, void* slot, unsigned long a, unsigned long b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* dst, int c, unsigned long n);
void LOA_AddRefToAddress(void* p, long n);
struct ViD { static void ChangeReferenceStock(ViD_tt_Stock_* s, OBJ* a, OBJ* b); };
struct EVE { static void* p_Callback_LoadTrl(LOA_tt_Ref* r); };
extern "C" ANI* __ct__3ANIFv(ANI* self);

// Virtual calls on ANI/DST objects: vptr at +0, deleting destructor at vtable +0x08, po_GetNewInstance at +0x6C.
struct TblVirt {
    virtual void Del(long flag);
    virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6();
    virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12();
    virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18();
    virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual void* NewInstance(OBJ* o, MDF* m);
};

// ---- 0x8009AF74: ANI::Reinit()
extern "C" void fn_8009AF74(ANI* self) {
    fn_801210A4(self);
    fn_8009AF30(self);
    for (unsigned long i = 0; i < 3; i++) fn_8009AC98(self, i, self->a20[i]);
    for (unsigned long i = 0; i < 3; i++) fn_8009ACC4(self, i, self->a98[i]);
    self->u1a8 = 0;
    self->u1ac = 0;
    memset(self->p118, 0, 0x90);
    *(float*)((char*)self + 0x194) = 1.0f;
    *(float*)((char*)self + 0x180) = 1.0f;
    *(float*)((char*)self + 0x16c) = 1.0f;
    *(float*)((char*)self + 0x158) = 1.0f;
    *(float*)((char*)self + 0x154) = 1.0f;
    *(float*)((char*)self + 0x140) = 1.0f;
    *(float*)((char*)self + 0x12c) = 1.0f;
    *(float*)((char*)self + 0x118) = 1.0f;
}

// ---- 0x8009B048: ANI::po_Duplicate(OBJ*, unsigned long, MDF*)
extern "C" ANI* fn_8009B048(ANI* self, OBJ* o, unsigned long u, MDF* m) {
    ANI* n;
    unsigned long i;
    n = (ANI*)((TblVirt*)self)->NewInstance(o, m);
    fn_8012107C(self, o, n, u);
    for (i = 0; i < 3; i++) {
        n->a20[i] = self->a20[i];
        if (self->a20[i] != 0) LOA_AddRefToAddress(self->a20[i], 1);
    }
    for (i = 0; i < 3; i++) {
        n->a98[i] = self->a98[i];
        if (self->a98[i] != 0) LOA_AddRefToAddress(self->a98[i], 1);
    }
    n->p110 = 0;
    n->u114 = self->u114;
    n->u1a8 = self->u1a8;
    n->u1ac = self->u1ac;
    return n;
}

// ---- 0x8009B140: update of the a20 slots (dt = step), then SetMatrix when dt != 0
// NONMATCHING: 98.9% saved-register numbering (self/bit/divisor-3 are r29/r30/r28, target r30/r28/r29)
extern "C" void fn_8009B140(ANI* self, float dt) {
    if (self->a20[self->u1a8] == 0 || self->p110 == 0) return;
    unsigned long count;
    unsigned long bit;
    float cur;
    bit = (self->flags04 & 0x80000) ? 0x80 : 0;
    cur = dt;
    count = 0;
    while (count < 3) {
        float r = fn_80188C50(self->a20[self->u1a8], self->rec2c + self->u1a8 * 0x24, cur, bit, self->p110, self->p118, 0);
        cur = r;
        if (r <= 1e-7f) break;
        do {
            count++;
            self->u1a8 = (self->u1a8 + 1) % 3;
        } while (self->a20[self->u1a8] == 0);
        fn_80187408(self->a20[self->u1a8], self->rec2c + self->u1a8 * 0x24);
    }
    unsigned long fl = self->flags04;
    MTH_tt_TrMatrix m;
    fn_80189494(&m, self->owner18, self->p118, fl & 0x10000, fl & 0x20000, fl & 0x40000);
    if (dt != 0.0f) self->owner18->SetMatrix(&m, 1, 1);
}

// ---- 0x8009B2CC: update of the a98 slots (PlayMorph)
extern "C" void fn_8009B2CC(ANI* self, float dt) {
    if (self->a98[self->u1ac] == 0) return;
    float cur = dt;
    unsigned long count = 0;
    while (count < 3) {
        float r = fn_80188C50(self->a98[self->u1ac], self->rec_a4 + self->u1ac * 0x24, cur, 0, 0, 0, 0);
        cur = r;
        if (r <= 1e-7f) break;
        do {
            count++;
            self->u1ac = (self->u1ac + 1) % 3;
        } while (self->a98[self->u1ac] == 0);
        fn_80187408(self->a98[self->u1ac], self->rec_a4 + self->u1ac * 0x24);
    }
}

// ---- 0x8009B3DC: ANI::Apply()
extern "C" void fn_8009B3DC(ANI* self) {
    if (self->p110 != 0) fn_800FA7F4(self->p110);
    float dt = lbl_8054DBB8;
    fn_8009B140(self, dt);
    fn_8009B2CC(self, dt);
}

// ---- 0x8009B448: MDF::AfterLoading() (empty)
extern "C" void fn_8009B448() {
}

// ---- 0x8009B44C: ANI::u32_GetAbleFlags()
extern "C" unsigned long fn_8009B44C() {
    return 0x10;
}

// ---- 0x8009B454: ANI::Destroy(unsigned long, unsigned long)
void ANI::Destroy(unsigned long a, unsigned long b) {
    Destroy(a, 1, b);
}

// ---- 0x8009B460: ANI::p_Callback_LoadANI(LOA_tt_Ref*)
void* ANI::p_Callback_LoadANI(LOA_tt_Ref* r) {
    char* cur;
    unsigned long info;
    cur = (char*)fn_8003101C(lbl_8054DD80, r, &info, 0, 0, -1);
    if (cur == 0) return 0;
    ANI* a;
    unsigned long k;
    a = spo_GetNewANIInstance(r->f8, 0);
    cur = (char*)fn_801216E8(a, cur, r->f4);
    if (cur == 0) {
        if (a != 0) ((TblVirt*)a)->Del(1);
        return 0;
    }
    for (k = 0; k < 3; k++) {
        a->a20[k] = 0;
        unsigned long x = fn_8002CCDC(&cur, 2, 0, 0);
        if (x != 0) fn_800312A4(x, &a->a20[k], &EVE::p_Callback_LoadTrl, 0, 0);
    }
    if (a->s08 >= 3) {
        for (k = 0; k < 3; k++) {
            a->a98[k] = 0;
            unsigned long x = fn_8002CCDC(&cur, 2, 0, 0);
            if (x != 0) fn_800312A4(x, &a->a98[k], &EVE::p_Callback_LoadTrl, 0, 0);
        }
    }
    a->u114 = fn_8002CCDC(&cur, 2, 0, 0);
    if (a->s08 >= 2) {
        a->f1b0 = fn_8002CE54(&cur, 2, 0);
        a->f1b4 = fn_8002CE54(&cur, 2, 0);
        a->f1b8 = fn_8002CE54(&cur, 2, 0);
        a->f1bc = fn_8002CE54(&cur, 2, 0);
        a->f1c0 = fn_8002CE54(&cur, 2, 0);
        a->u1c4 = fn_8002CCDC(&cur, 2, 0, 0);
        a->u1c8 = fn_8002CCDC(&cur, 2, 0, 0);
        a->u1cc = fn_8002CCDC(&cur, 2, 0, 0);
        a->u1d0 = fn_8002CCDC(&cur, 2, 0, 0);
    }
    fn_801217E8(a, r->f4);
    return a;
}

// ---- 0x8009B6C4: ANI::Load(OBJ*, unsigned long, void**)
long ANI::Load(OBJ* o, unsigned long u, void** pp) {
    fn_800312A4(u, pp, &ANI::p_Callback_LoadANI, o, 0);
    return 1;
}

// ---- 0x8009B704: builds the bone-list tables of a skeleton entry (b = new record, out = previous record slot)
// NONMATCHING: 99% r5/r6 swap of the list pointer and the u16 index in the two list appends; target keeps a clrlwi after the bone-slot clamp; logic verified
extern "C" void fn_8009B704(void* a, BDesc* b, void** out, char* c, SKL* d) {
    if (*out != 0) fn_80193D5C(c, *out, 1);
    *out = b;
    if (b == 0) return;
    fn_80193CDC(c, b, 1, 0);
    fn_801944E0(a, c, b, 1);
    if (b->flags8 & 0x10) return;
    unsigned long i;
    TrkTbl* t;
    if (d != 0 && lbl_8054DE40 != 0) {
        for (unsigned long k = 0; k < 5; k++) {
            if (d->s7c[k] == 0) {
                unsigned long* ctx = fn_802CC540(0);
                unsigned long idx = ctx ? ctx[*(unsigned long*)(lbl_804A807C + 0x388)] : 0;
                void* sel = *(void**)(lbl_804A807C + 0x3c + idx * 0x2c);
                d->s7c[k] = fn_800400DC(lbl_804A807C, 0x200, sel);
            }
            ((SlotHdr*)d->s7c[k])->u4 &= 0x7fffffff;
            ((SlotHdr*)d->s7c[k])->u0 = 0;
        }
        t = (TrkTbl*)((char*)d + 0x6c);
    } else {
        t = 0;
    }
    for (i = 0; i < b->count4; i++) {
        char* el = b->elems0 + i * 0x20;
        unsigned char ty = (unsigned char)el[0x0c];
        if ((unsigned char)(ty + 0xfe) > 2) {
            if (t != 0) {
                BoneList* l = *(BoneList**)((char*)t + 0x10);
                l->items[l->n0++] = (unsigned short)i;
            }
        } else {
            char* ent = *(char**)(c + 0x0c) + i * 0x1c;
            if (t != 0) {
                OBJ* o = *(OBJ**)(ent + 8);
                if (o != 0) {
                    unsigned long bone = d->u32_GetBoneRank(o);
                    if (bone != 0xFFFFFFFF) {
                        BoneTbl* tb = d->t20;
                        unsigned short sub = *(unsigned short*)(tb->base0 + bone * tb->stride4 + 6);
                        if (sub > 4) sub = 0;
                        BoneList* l = *(BoneList**)((char*)t + 0x10 + sub * 4);
                        l->items[l->n0++] = (unsigned short)i;
                    }
                }
            }
        }
    }
    b->f18 = fn_80196B88(b, 0);
    if (d == 0) return;
    if (t == 0) return;
    for (unsigned long k = 0; k < 5; k++) {
        if (d->s7c[k] != 0) {
            BoneList* l = *(BoneList**)((char*)t + 0x10 + k * 4);
            unsigned long cnt = l->n0;
            *(unsigned short*)((char*)l + 8 + cnt * 2) = 0xFFFF;
        }
    }
}

// ---- 0x8009B99C: ANI::ToolsDestroyAll(unsigned long, EVE_tt_ListTracks**, EVE_tt_ListParams*, unsigned long)
void ANI::ToolsDestroyAll(unsigned long n, EVE_tt_ListTracks** t, EVE_tt_ListParams* p, unsigned long b) {
    for (unsigned long i = 0; i < n; i++) {
        if (t[i] != 0) {
            fn_80193D5C((char*)p + i * 0x24, t[i], 1);
            if (b != 0) fn_80193BA8(t[i]);
            else t[i] = 0;
        }
    }
}

// ---- 0x8009BA28: DST::DST()
extern "C" DST* __ct__3DSTFv(DST* self) {
    fn_80120F20(self);
    self->vt00 = (void*)lbl_8044AA28;
    self->s0a = 1;
    memset((char*)self + 0x20, 0, 0x8c);
    return self;
}

// ---- 0x8009BA7C: DST::spo_GetNewDSTInstance(OBJ*, MDF*), static
DST* DST::spo_GetNewDSTInstance(OBJ* o, MDF* m) {
    DST* a;
    if (m != 0) {
        a = (DST*)m;
    } else {
        unsigned long* ctx = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx = ctx ? ctx[*(unsigned long*)(heap + 0x388)] : 0;
        void* sel = *(void**)(heap + 0x3c + idx * 0x2c);
        a = (DST*)fn_800400DC(heap, 0xac, sel);
        if (a != 0) a = __ct__3DSTFv(a);
    }
    a->owner18 = o;
    return a;
}

// ---- 0x8009BB10: DST::po_GetNewInstance(OBJ*, MDF*), this unused
DST* DST::po_GetNewInstance(OBJ* o, MDF* m) {
    return spo_GetNewDSTInstance(o, m);
}

// ---- 0x8009BB1C: DST::Destroy(unsigned long, unsigned long)
void DST::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) return;
    fn_80120F5C(this, a, b);
    if (a != 0 && this != 0) {
        ((TblVirt*)this)->Del(1);
    }
}

// ---- 0x8009BB7C: DST::~DST() (deleting form)
extern "C" void* __dt__3DSTFv(void* self, short flag) {
    if (self != 0 && flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// ---- 0x8009BBCC: DST::po_Duplicate(OBJ*, unsigned long, MDF*)
DST* DST::po_Duplicate(OBJ* o, unsigned long u, MDF* m) {
    DST* n = (DST*)((TblVirt*)this)->NewInstance(o, m);
    memcpy((char*)n + 0x20, (char*)this + 0x20, 0x8c);
    fn_8012107C(this, o, n, u);
    return n;
}

// ---- 0x8009BC3C: DST::ChangeReference(OBJ*, OBJ*)
extern "C" void fn_8009BC3C(DST* self, OBJ* a, OBJ* b) {
    ViD::ChangeReferenceStock((ViD_tt_Stock_*)((char*)self + 0x20), a, b);
}

// ---- 0x8009BC44: DST::p_Callback_LoadDesignStruct(LOA_tt_Ref*)
void* DST::p_Callback_LoadDesignStruct(LOA_tt_Ref* r) {
    char* cur;
    unsigned long info;
    cur = (char*)fn_8003101C(lbl_8054DD80, r, &info, 0, 0, -1);
    if (cur == 0) return 0;
    DST* inst = spo_GetNewDSTInstance(r->f8, 0);
    cur = (char*)fn_801216E8(inst, cur, r->f4);
    if (cur == 0) {
        if (inst != 0) ((TblVirt*)inst)->Del(1);
        return 0;
    }
    inst->u20 = fn_8002CCDC(&cur, 2, 0, 0);
    inst->u24 = fn_8002CCDC(&cur, 2, 0, 0);
    inst->u28 = fn_8002CCDC(&cur, 2, 0, 0);
    if (inst->s08 != 0) {
        inst->u2c = fn_8002CCDC(&cur, 2, 0, 0);
        inst->u30 = fn_8002CCDC(&cur, 2, 0, 0);
    }
    inst->f34 = fn_8002CE54(&cur, 2, 0);
    inst->f38 = fn_8002CE54(&cur, 2, 0);
    inst->f3c = fn_8002CE54(&cur, 2, 0);
    if (inst->s08 != 0) {
        inst->f40 = fn_8002CE54(&cur, 2, 0);
        inst->f44 = fn_8002CE54(&cur, 2, 0);
    }
    inst->u48 = fn_8002CCDC(&cur, 2, 0, 0);
    inst->u4c = fn_8002CCDC(&cur, 2, 0, 0);
    inst->u50 = fn_8002CCDC(&cur, 2, 0, 0);
    if (inst->s08 != 0) {
        inst->u54 = fn_8002CCDC(&cur, 2, 0, 0);
        inst->u58 = fn_8002CCDC(&cur, 2, 0, 0);
    }
    fn_8002CE84(&inst->v70, &cur, 2, 0);
    fn_8002CE84(&inst->v7c, &cur, 2, 0);
    fn_8002CE84(&inst->v88, &cur, 2, 0);
    if (inst->s08 != 0) {
        fn_8002CE84(&inst->v94, &cur, 2, 0);
        fn_8002CE84(&inst->va0, &cur, 2, 0);
    }
    fn_801217E8(inst, r->f4);
    return inst;
}

// ---- 0x8009BEE4: DST::Load(OBJ*, unsigned long, void**)
long DST::Load(OBJ* o, unsigned long u, void** pp) {
    fn_800312A4(u, pp, &DST::p_Callback_LoadDesignStruct, o, 0);
    return 1;
}

// ---- 0x8009BF24: DST::AfterLoading()
void DST::AfterLoading() {
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (char*)this + 0x48, 0, 0);
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (char*)this + 0x4c, 0, 0);
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (char*)this + 0x50, 0, 0);
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (char*)this + 0x54, 0, 0);
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (char*)this + 0x58, 0, 0);
}
