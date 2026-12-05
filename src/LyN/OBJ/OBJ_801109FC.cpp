// Engine OBJ hierarchy / child list / modifier functions of packet D0448, main.dol 0x801109FC-0x80111B5C.
// Hierarchy record OBJ_tt_Hierarchy (0x14 bytes, OBJ+0x08): f0 wanted father, f4 current father, f8 flags
// (0x10000 = local matrix locked, 0x20000 checked by HieReinit), fC local matrix (MTH_tt_TrMatrix), f10 = -1.
// OBJ+0x0C is a child list {OBJ** data; count}; OBJ+0x2C the modifier array (TOOarray): base, stride +0x30, count +0x38.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                                  // engine heap
extern void* lbl_8054DD84;                                        // ViD manager
extern void* lbl_8054E004;
extern long lbl_8054DE78;                                         // hierarchy recompute gate (0 = locked)
extern long lbl_8054DD80;
extern struct OBJ* lbl_804B28E8[4];                               // 4 "current object" slots
extern unsigned long lbl_804B2998[35];                            // callback scratch record (0x8C bytes)

extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" void fn_80025028(void* p);
extern "C" void fn_80025120(void* p);
extern "C" void fn_80025230(void* stack, void* value);
extern "C" void fn_80085184(void* m);
extern "C" void fn_80137B4C(void* vid, long a, void* h, long b, const char* s);
extern "C" void fn_8006F374();
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" long fn_80031E0C(void* p);
extern "C" void fn_80073898(struct OBJ* o, long v);
extern "C" void fn_801B7764(void* p, struct OBJ* o);
extern "C" void fn_8010FB3C(struct OBJ* o, struct MTH_tt_TrMatrix* m);
extern "C" struct MTH_tt_TrMatrix* fn_8006D108(struct OBJ* o, long, long);
unsigned long LOA_u32_GetRefCount(void* p);
void LOA_AddAddress(unsigned long type, void* p);
void MTH_TrMatrixInvert(struct MTH_tt_TrMatrix* dst, const struct MTH_tt_TrMatrix* src);
void MTH_TrMatrixMul(struct MTH_tt_TrMatrix* dst, const struct MTH_tt_TrMatrix* a, const struct MTH_tt_TrMatrix* b);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

struct MTH_tt_TrMatrix {
    char pad0[0x80];
    MTH_tt_Vector3 pos;                                           // 0x80
    unsigned long f8C;                                            // 0x8C
};

struct BV_BoundingVolume { void Release(); };
struct WOR;
struct ViD_tt_EngCallback_;
struct OBJ;
struct OBJ_tt_Hierarchy;

// Modifier record. Virtual slot i sits at vtable offset 8 + 4*i (slots 1, 3 and 48 are called here).
struct MDF {
    virtual void v0();
    virtual long v1();
    virtual void v2();
    virtual void v3(unsigned long, unsigned long);
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47();
    virtual void v48();
    void CallCallback(unsigned long id, void* data);
};

struct TOOarray { void* data; unsigned long stride; unsigned long x8; unsigned long count; };
struct OBJChildren { OBJ** data; unsigned long count; };

struct ViD {
    void RegRefDel(OBJ* o);
    void RegRefDel(MDF* m);
    void RegVariableTest(unsigned long a, unsigned long b);
    void OBJListRemove(OBJ* o);
    void RemoveObjectFromRayCastOptim(OBJ* o);
    void OBJScriptListSet(OBJ* o, unsigned long v);
    void ModifierListRemoveAt(TOOarray* list, unsigned long i);
    unsigned long u32_SearchApplyAbleObject(OBJ* o, unsigned long rank);
    void ResetApplyAble(OBJ* o, unsigned long idx);
    void SetApplyAble(OBJ* o);
};

struct OBJ_tt_Hierarchy {
    OBJ* f0;                                                      // 0x00 wanted father
    OBJ* f4;                                                      // 0x04 current father
    unsigned long f8;                                             // 0x08 flags
    MTH_tt_TrMatrix* fC;                                          // 0x0C local matrix
    long f10;                                                     // 0x10 (-1 at creation)
    void CopyTo(OBJ_tt_Hierarchy& dst);
};

struct OBJ {
    unsigned long f00;                                            // 0x00 heap block
    unsigned char b04;                                            // 0x04
    char pad05[3];
    OBJ_tt_Hierarchy* hie;                                        // 0x08
    OBJChildren* children;                                        // 0x0C
    unsigned long f10;                                            // 0x10 (bits 0x555 cleared by the hierarchy computes)
    unsigned long f14;                                            // 0x14 state flags (0x80, 0x80000, 0x02000000 ...)
    unsigned long f18;                                            // 0x18 lifecycle flags (0x2 dying, 0x08000000 dirty hierarchy, 0x10000000 duplicate)
    unsigned long f1C;                                            // 0x1C
    unsigned long f20;                                            // 0x20
    char pad24[4];
    unsigned char b28;                                            // 0x28 apply rank
    unsigned char b29;                                            // 0x29
    unsigned char b2A;                                            // 0x2A
    char pad2B;
    TOOarray mods;                                                // 0x2C modifier array
    char pad3C[4];
    struct { unsigned short a, b; } sp40[4];                      // 0x40 (all 0xFFFF)
    unsigned long f50;                                            // 0x50
    unsigned long f54;                                            // 0x54
    unsigned long f58;                                            // 0x58
    unsigned long f5C;                                            // 0x5C
    unsigned long f60;                                            // 0x60 type word (top byte 2 is special)
    unsigned char b64[0x10];                                      // 0x64
    unsigned char b74;                                            // 0x74
    unsigned char b75;                                            // 0x75
    unsigned short h76;                                           // 0x76
    unsigned char b78;                                            // 0x78 (0xFF)
    unsigned char b79;                                            // 0x79
    unsigned short h7A;                                           // 0x7A
    unsigned short h7C;                                           // 0x7C
    void* f80;                                                    // 0x80 world
    void* f84;                                                    // 0x84 heap block (first word cleared by ResetContent)
    void* f88;                                                    // 0x88
    unsigned long f8C;                                            // 0x8C
    BV_BoundingVolume* bv90;                                      // 0x90
    unsigned long f94;                                            // 0x94
    void* f98;                                                    // 0x98 heap block

    OBJ();
    void HieUnvalidateChildren(unsigned long a, unsigned long b);
    void HieComputeLocalWithGlobal();
    void HieComputeLocalTranslationWithGlobal();
    void HieCreate(OBJ* a, OBJ* b, unsigned long c);
    void ReallocateHierarchy();
    void HieDestroy(unsigned long a, unsigned long c);
    void HieSetFather(OBJ* father);
    void HieReinit();
    void HieChangeReference(OBJ* a, OBJ* b);
    void HieAfterLoading();
    void HieDuplicate(OBJ_tt_Hierarchy* src);
    unsigned long* pu32_HieLoad(unsigned long* p);
    void ChildAdd(OBJ* child);
    void ChildDel(OBJ* child);
    void ChildDestroy(unsigned long a);
    void AllocMatrixInit(unsigned long a);
    void SetMatrixInit(const MTH_tt_TrMatrix* m);
    void MarkDisplayMatrixChange(unsigned long a);
    void DirtyPos();
    void HieComputeGlobalWithLocal();
    MTH_tt_TrMatrix* pt_GetMatrixInit();
    void ResetApplyRenderModifiers(unsigned long a);
    void UpdateWorld(WOR* w);
    void CallCallback(unsigned long id, void* data);
    void ChangeApplyRank(ViD_tt_EngCallback_* cb, void* p);
    void ResetContent();
    void SetDying();
    void Detach();
};

// 0x801109FC: recursive validation of the father chain (flag 0x08000000 = hierarchy must be recomputed).
// NONMATCHING: 92% extra 8 bytes: the h==0 and father==0 exits are two blocks, the target shares one fresh-reload exit
extern "C" void fn_801109FC(OBJ* o, unsigned long a, unsigned long b) {
    unsigned long f18 = o->f18;
    if (!(f18 & 0x08000000)) return;
    OBJ_tt_Hierarchy* h = o->hie;
    if (h == 0) {
        o->f18 &= ~0x08000000;
        return;
    }
    OBJ* father = h->f4;
    if (father == 0) {
        o->f18 &= ~0x08000000;
        return;
    }
    if ((h->f8 & 0x10000) && lbl_8054DE78 == 0) {
        o->f18 = f18 & ~0x08000000;
        return;
    }
    if (father == o) {
        o->f18 &= ~0x08000000;
        return;
    }
    fn_801109FC(father, 0, 0);
    o->f18 &= ~0x08000000;
    if (b == 0 || a != 0) o->HieComputeGlobalWithLocal();
}

// NONMATCHING: 96% child-loop register assignment (data pointer r30 / count r31) and loop-test placement
void OBJ::HieUnvalidateChildren(unsigned long a, unsigned long b) {
    if (a == 0) {
        if (f18 & 0x08000000) return;
        MarkDisplayMatrixChange(b);
        f18 |= 0x08000000;
    }
    OBJChildren* ch = children;
    if (ch == 0) return;
    unsigned long n = ch->count;
    OBJ** p = ch->data;
    while (n != 0) {
        if ((*p)->f14 & 0x02000000) (*p)->DirtyPos();
        if (lbl_8054DE78 != 0 || !((*p)->hie->f8 & 0x10000)) (*p)->HieUnvalidateChildren(0, b);
        p++;
        n--;
    }
}

void OBJ::HieComputeLocalWithGlobal() {
    OBJ_tt_Hierarchy* h = hie;
    f10 &= 0xFFFFFAAA;
    if (h == 0) return;
    if (h->f4 == 0) return;
    if ((h->f8 & 0x10000) && lbl_8054DE78 == 0) return;
    MTH_tt_TrMatrix tmp;
    MTH_TrMatrixInvert(&tmp, fn_8006D108(h->f4, 1, 1));
    h = hie;
    MTH_TrMatrixMul(h->fC, fn_8006D108(this, 0, 1), &tmp);
}

void OBJ::HieComputeLocalTranslationWithGlobal() {
    f10 &= 0xFFFFFAAA;
    OBJ_tt_Hierarchy* h = hie;
    if (h == 0) return;
    if (h->f4 == 0) return;
    if ((h->f8 & 0x10000) && lbl_8054DE78 == 0) return;
    MTH_tt_TrMatrix tmp;
    MTH_TrMatrixInvert(&tmp, fn_8006D108(h->f4, 1, 1));
    MTH_TrMatrixInvert(&tmp, fn_8006D108(hie->f4, 1, 1));
    h = hie;
    MTH_tt_TrMatrix* loc = fn_8006D108(this, 0, 1);
    MTH_Matrix44Vec3Transform(&h->fC->pos, (const MTH_tt_Matrix44*)&tmp, &loc->pos);
    MTH_Vec3AddEqual(&hie->fC->pos, &tmp.pos);
    h = hie;
    unsigned long x = fn_8006D108(this, 0, 1)->f8C;
    h->fC->f8C = tmp.f8C | x;
}

void OBJ::HieCreate(OBJ* a, OBJ* b, unsigned long c) {
    hie = (OBJ_tt_Hierarchy*)fn_800400DC(lbl_804A807C, 0x14, 1);
    memset(hie, 0, 0x14);
    hie->f10 = -1;
    hie->fC = (MTH_tt_TrMatrix*)fn_800400DC(lbl_804A807C, 0x90, 1);
    if (c) hie->f0 = a;
    hie->f4 = b;
    HieComputeLocalWithGlobal();
    if (c) {
        if (!(f14 & 0x80)) AllocMatrixInit(1);
        SetMatrixInit(fn_8006D108(this, 1, 1));
    }
    if (hie->f4 != 0) hie->f4->ChildAdd(this);
}

void OBJ::ReallocateHierarchy() {
    if (hie == 0) return;
    if ((unsigned long)hie > 0x90000000) {
        OBJ_tt_Hierarchy tmp;
        hie->CopyTo(tmp);
        fn_800403C4(lbl_804A807C, hie);
        hie = (OBJ_tt_Hierarchy*)fn_800400DC(lbl_804A807C, 0x14, 1);
        tmp.CopyTo(*hie);
    }
    if ((unsigned long)hie->fC > 0x90000000) {
        unsigned char tmp[0x90];
        memcpy(tmp, hie->fC, 0x90);
        fn_800403C4(lbl_804A807C, hie->fC);
        hie->fC = (MTH_tt_TrMatrix*)fn_800400DC(lbl_804A807C, 0x90, 1);
        memcpy(hie->fC, tmp, 0x90);
    }
}

void OBJ_tt_Hierarchy::CopyTo(OBJ_tt_Hierarchy& dst) {
    dst.f0 = f0;
    dst.f4 = f4;
    dst.f8 = f8;
    dst.fC = fC;
    dst.f10 = f10;
}

void OBJ::HieDestroy(unsigned long a, unsigned long c) {
    OBJ_tt_Hierarchy* h = hie;
    if (h == 0) return;
    if (a != 0 && h->f0 != 0) {
        MTH_tt_TrMatrix* fw = fn_8006D108(h->f0, 1, 1);
        MTH_tt_TrMatrix tmp;
        MTH_TrMatrixMul(&tmp, pt_GetMatrixInit(), fw);
        fn_8010FB3C(this, &tmp);
    }
    if (c != 0 && hie->f4 != 0) hie->f4->ChildDel(this);
    fn_800403C4(lbl_804A807C, hie->fC);
    fn_800403C4(lbl_804A807C, hie);
    hie = 0;
}

void OBJ::HieSetFather(OBJ* father) {
    if (father != 0) fn_801109FC(father, 1, 1);
    fn_801109FC(this, 1, 1);
    if (hie->f4 != 0) hie->f4->ChildDel(this);
    hie->f4 = father;
    if (hie->f4 != 0) hie->f4->ChildAdd(this);
    HieComputeLocalWithGlobal();
}

void OBJ::HieReinit() {
    if (hie == 0) return;
    if (hie->f4 != hie->f0) {
        if (hie->f4 != 0) hie->f4->ChildDel(this);
        if (hie->f0 != 0) hie->f0->ChildAdd(this);
    }
    if (!(hie->f8 & 0x20000)) hie->f8 &= ~0x10000;
    hie->f4 = hie->f0;
    HieComputeLocalWithGlobal();
}

void OBJ::HieChangeReference(OBJ* a, OBJ* b) {
    if (hie == 0) return;
    if (hie->f0 == a) hie->f0 = b;
    if (hie->f4 == a) {
        if (a != 0) a->ChildDel(this);
        hie->f4 = b;
        if (b != 0) b->ChildAdd(this);
    }
}

void OBJ::HieAfterLoading() {
    if (hie == 0) return;
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, hie, 0, "Hierarchy init father");
    hie->f4 = hie->f0;
    if (hie->f4 != 0) hie->f4->ChildAdd(this);
}

void OBJ::HieDuplicate(OBJ_tt_Hierarchy* src) {
    if (src == 0) return;
    HieCreate(0, 0, 1);
    hie->f0 = src->f0;
    hie->f4 = src->f4;
    if (hie->fC != src->fC) memcpy(hie->fC, src->fC, 0x90);
    hie->f8 = src->f8;
    if (hie->f4 != 0) hie->f4->ChildAdd(this);
}

unsigned long* OBJ::pu32_HieLoad(unsigned long* p) {
    if (fn_8002CCDC(&p, 2, 0, 0) == 0) return p;
    HieCreate(0, 0, 1);
    OBJ_tt_Hierarchy* h = hie;
    h->f0 = (OBJ*)fn_8002CCDC(&p, 2, 0, 0);
    h = hie;
    h->f8 = fn_8002CCDC(&p, 2, 0, 0);
    fn_80085184(hie->fC);
    return p;
}

// NONMATCHING: 97% ViD flag branch layout (oris from a zero register) and the 0xFFFF pair constants
OBJ::OBJ() {
    fn_80025028(&mods);
    f1C = 0;
    f14 = 0xC7C;
    f18 = 0;
    f10 = 0;
    f88 = 0;
    if (*(unsigned long*)((char*)lbl_8054DD84 + 0x7140) != 0) f18 = 0;
    else f18 = 0x01000000;
    if (*(unsigned long*)((char*)lbl_8054DD84 + 0x7144) != 0) f18 &= ~0x02000000;
    else f18 |= 0x02000000;
    f80 = 0;
    f84 = 0;
    f8C = 0;
    f20 = 0;
    b28 = 0x20;
    b29 = 0x20;
    b04 = 0;
    b2A = 0;
    f54 = 0;
    f58 = 0;
    f5C = 0;
    hie = 0;
    children = 0;
    f00 = 0;
    h76 = 0;
    memset(b64, 0, 0x10);
    b74 = 0;
    for (int i = 0; i < 4; i++) {
        sp40[i].a = 0xFFFF;
        sp40[i].b = (unsigned short)-1;
    }
    f50 = 0;
    bv90 = 0;
    f94 = 0;
    b75 = 0;
    b78 = 0xFF;
    b79 = 0;
    f98 = 0;
    h7C = 0;
    h7A = 0;
}

extern "C" long fn_801114D4(OBJ* o) {
    unsigned long n = o->mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = *(MDF**)((char*)o->mods.data + i * o->mods.stride);
        if (m != 0 && m->v1() == 0) return 0;
    }
    return 1;
}

extern "C" void fn_80111550(OBJ* o) {
    unsigned long n = o->mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = *(MDF**)((char*)o->mods.data + i * o->mods.stride);
        if (m != 0) m->v48();
    }
}

void OBJ::CallCallback(unsigned long id, void* data) {
    unsigned long n = mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = *(MDF**)((char*)mods.data + i * mods.stride);
        if (m != 0) m->CallCallback(id, data);
    }
}

// The asm reads a callback record from r3 (obj at +8, rank at +0xC), so `this` is that record here.
struct ApplyCb_ { char pad0[8]; OBJ* obj; unsigned long rank; };

void OBJ::ChangeApplyRank(ViD_tt_EngCallback_* cb, void* p) {
    ApplyCb_* c = (ApplyCb_*)this;
    OBJ* obj = c->obj;
    unsigned char rank = (unsigned char)c->rank;
    if (obj->f18 & 0x20000000) {
        fn_8006D598("[OBJ]WAR5011: Change apply rank has no effect on a bone.\n");
        return;
    }
    unsigned long idx = ((ViD*)lbl_8054DD84)->u32_SearchApplyAbleObject(obj, obj->b28);
    if (idx == 0xFFFFFFFF) return;
    ((ViD*)lbl_8054DD84)->ResetApplyAble(obj, idx);
    obj->b28 = rank;
    ((ViD*)lbl_8054DD84)->SetApplyAble(obj);
}

void OBJ::ResetContent() {
    void* p = f84;
    f00 = 0;
    hie = 0;
    children = 0;
    f80 = 0;
    if (p != 0) *(unsigned long*)p = 0;
    f8C = 0;
    bv90 = 0;
    f94 = 0;
}

// NONMATCHING: 99% loop index lives in r31 instead of r30 (register allocation)
void OBJ::SetDying() {
    if (f18 & 0x2) return;
    memset(lbl_804B2998, 0, 0x8C);
    lbl_804B2998[10] = (unsigned long)this;
    CallCallback(0xDFFFF, lbl_804B2998);
    ((ViD*)lbl_8054DD84)->RegVariableTest(1, (unsigned long)this);
    ((ViD*)lbl_8054DD84)->RegRefDel(this);
    for (unsigned long i = 0; i < mods.count; i++) {
        MDF* m = *(MDF**)((char*)mods.data + i * mods.stride);
        if (m != 0) {
            ((ViD*)lbl_8054DD84)->RegRefDel(m);
            m->v3(0, 1);
        }
    }
    f18 |= 2;
    if (h76 == 0) h76 = 8;
}

extern "C" void fn_801117E4(OBJ* o, unsigned long a, unsigned long b) {
    OBJ* local;
    if (a != 0 && b == 0 && (o->f14 & 0x80000)) {
        local = o;
        fn_80025230((char*)lbl_8054DD84 + 0x4174, &local);
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (lbl_804B28E8[i] == o) lbl_804B28E8[i] = 0;
    }
    ((ViD*)lbl_8054DD84)->RegRefDel(o);
    fn_801B7764(lbl_8054E004, o);
    if (b == 0) {
        unsigned long dup = o->f18 & 0x10000000;
        if (a != 0) {
            if (dup != 0 || LOA_u32_GetRefCount(o) == 1) o->SetDying();
        }
        if (dup == 0 && fn_80031E0C(o) == 0) {
            if (o->f80 != 0 && LOA_u32_GetRefCount(o->f80) == 0) o->UpdateWorld(0);
            return;
        }
        if (a != 0) {
            o->ResetApplyRenderModifiers(0);
            o->f80 = 0;
            ((ViD*)lbl_8054DD84)->OBJListRemove(o);
            local = o;
            fn_80025230((char*)lbl_8054DD84 + *(unsigned long*)((char*)lbl_8054DD84 + 0x410C) - 1, &local);
            return;
        }
        ((ViD*)lbl_8054DD84)->OBJListRemove(o);
    }
    if (o->bv90 != 0) o->bv90->Release();
    ((ViD*)lbl_8054DD84)->RemoveObjectFromRayCastOptim(o);
    ((ViD*)lbl_8054DD84)->OBJScriptListSet(o, 0);
    o->HieDestroy(0, 1);
    if (o->f84 != 0) {
        fn_800403C4(lbl_804A807C, o->f84);
        o->f84 = 0;
    }
    o->ChildDestroy(a);
    while (o->mods.count != 0) {
        MDF* m = *(MDF**)o->mods.data;
        if (m != 0) m->v3(1, 0);
        ((ViD*)lbl_8054DD84)->ModifierListRemoveAt(&o->mods, 0);
    }
    fn_80025120(&o->mods);
    fn_800403C4(lbl_804A807C, (void*)o->f00);
    fn_800403C4(lbl_804A807C, o->f98);
    if ((o->f60 >> 24) == 2) {
        o->ResetContent();
        LOA_AddAddress(o->f60, o);
        local = o;
        fn_80025230((char*)lbl_8054DD84 + 0x4188, &local);
    } else {
        fn_80073898(o, 1);
    }
}

struct MarkF_ { char pad0[4]; unsigned long f4; unsigned long f8; };

extern "C" void fn_80111A7C(MarkF_* s, unsigned long v) {
    if (v > s->f8) fn_8006F374();
    s->f4 = v;
}

void OBJ::Detach() {
    for (int i = 0; i < 4; i++) {
        if (lbl_804B28E8[i] == this) lbl_804B28E8[i] = 0;
    }
    unsigned long buf[35];
    memset(buf, 0, 0x8C);
    buf[10] = (unsigned long)this;
    CallCallback(0xFFFFF, buf);
    ResetApplyRenderModifiers(0);
    unsigned long saved = f14;
    ((ViD*)lbl_8054DD84)->OBJListRemove(this);
    f14 = saved;
}
