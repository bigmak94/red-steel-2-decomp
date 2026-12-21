// Engine OBJ modifier-list / ability-flag / matrix / box / ray-cast functions of packet D0450: main.dol 0x8011341C-0x80114AF0.
// Modifier list: TOOarray at OBJ+0x2c (data, stride, x8, count), per-type lookup cache at 0x40 (4 x {u16 type, s16 value}), cache count at 0x50.
// Modifier element (MDF): vtable @0, flags @4 (0x10 = to remove on merge, 0x08 = box filter), type u16 @0xA, owner OBJ* @0x18.
// Virtual calls go through classes with filler virtuals (MDFVt, MDFClass, ViDVt): slot N is at byte offset 8 + 4*N
// (CodeWarrior: lwz r12,0(r3); lwz r12,off(r12); bctrl; a cast function pointer would load the vptr into r4+).
// Universe ViD singleton = lbl_8054DD84; ViD member calls go through ((ViD*)lbl_8054DD84)->...

#include "LyN/lyn.h"

struct OBJ;
struct WOR;
struct MTH_tt_TrMatrix { char pad[0x90]; };                 // matrix block: translation at +0x80, init matrix at +0x90 of OBJ+0 block
struct MTH_tt_Box { MTH_tt_Vector3 a; MTH_tt_Vector3 min; MTH_tt_Vector3 max; };   // 0x24 bytes

struct OBJHie { OBJ* owner; };                              // hierarchy link: first word = owner OBJ*
struct TOOarray { void* data; unsigned long stride; unsigned long x8; unsigned long count; };

// Modifier element: a virtual object (vtable at 0) with flags at 4, a type at 0xA and an owner OBJ* at 0x18.
// Virtual slot N is at byte offset 8 + 4*N; unused slots are fillers so the called ones land on the right offsets.
#define MDF_F(n) virtual void f##n();
struct MDFVt {
    MDF_F(0) MDF_F(1) MDF_F(2)
    virtual void Release(unsigned long a, unsigned long b);          // 0x14
    MDF_F(4) MDF_F(5) MDF_F(6)
    virtual unsigned long GetAbleFlags();                            // 0x24
    MDF_F(8) MDF_F(9) MDF_F(10) MDF_F(11) MDF_F(12) MDF_F(13) MDF_F(14) MDF_F(15) MDF_F(16) MDF_F(17) MDF_F(18)
    virtual unsigned long Symmetrize(unsigned long a, unsigned long b);   // 0x54
    MDF_F(20) MDF_F(21) MDF_F(22) MDF_F(23) MDF_F(24) MDF_F(25) MDF_F(26) MDF_F(27)
    virtual long RayCast(void* a, void* b, void* rc);                // 0x78
    virtual long RayCastMat(void* a, void* b, void* c, void* m);     // 0x7C
    MDF_F(30) MDF_F(31) MDF_F(32) MDF_F(33) MDF_F(34) MDF_F(35) MDF_F(36) MDF_F(37) MDF_F(38) MDF_F(39)
    MDF_F(40) MDF_F(41) MDF_F(42) MDF_F(43) MDF_F(44) MDF_F(45) MDF_F(46) MDF_F(47) MDF_F(48)
    virtual long GetOOBox(void* box);                                // 0xCC
    virtual long GetAABox(void* box, unsigned long flag);            // 0xD0
    MDF_F(51)
    virtual void AfterLoading();                                     // 0xD8
    virtual void AfterLoadingPass2();                                // 0xDC
    virtual void ComputingPass();                                    // 0xE0
    virtual void AfterReinitPass();                                  // 0xE4
    virtual void CleanGeometricData();                               // 0xE8
    virtual void CleanIfOld(unsigned long a);                        // 0xEC
    virtual void UpdateWorld(void* w);                               // 0xF0
};
struct MDF : MDFVt {
    unsigned long f4;                                       // 0x04
    char p8[2];
    unsigned short type;                                    // 0x0A
    char pc[0x0c];
    OBJ* owner;                                             // 0x18
};

// Modifier class descriptor (registry entry +0x18): its slot 0xD4 loads a modifier of this class from the loader table.
#define MDF_F10(n) MDF_F(n##0) MDF_F(n##1) MDF_F(n##2) MDF_F(n##3) MDF_F(n##4) MDF_F(n##5) MDF_F(n##6) MDF_F(n##7) MDF_F(n##8) MDF_F(n##9)
struct MDFClass {
    MDF_F(0) MDF_F(1) MDF_F(2) MDF_F(3) MDF_F(4) MDF_F(5) MDF_F(6) MDF_F(7) MDF_F(8) MDF_F(9)
    MDF_F10(1) MDF_F10(2) MDF_F10(3) MDF_F10(4)
    MDF_F(50)
    virtual long Load(OBJ* o, void* data, char* slot);               // 0xD4
};

// Ray-cast record (ViD_tt_RayCast) as used by b_RayCast.
struct ViD_tt_RayCast {
    char p0[0x2c];
    unsigned long f2c;                                      // 0x2C flags (bit 0 = first hit only)
    unsigned long f30;                                      // 0x30
    unsigned long f34;                                      // 0x34
    char p38[0x0c];
    MDF* f44;                                               // 0x44 previous hit
    MDF* f48;                                               // 0x48 cached candidate
    unsigned long f4c;                                      // 0x4C
    unsigned long f50;                                      // 0x50
    unsigned long f54;                                      // 0x54
    unsigned long f58;                                      // 0x58
};

// The ViD universe (lbl_8054DD84): member calls are direct (bl ViD::...).
struct ViDVt {
    MDF_F(0) MDF_F(1) MDF_F(2) MDF_F(3) MDF_F(4) MDF_F(5) MDF_F(6)
    virtual void v24(unsigned long a);                                // 0x24
};
struct ViD : ViDVt {
    void ModifierListRemoveAt(TOOarray* arr, unsigned long idx);
    unsigned long u32_ModifierFindByType(TOOarray* arr, unsigned short type, unsigned long key);
    unsigned long u32_SearchApplyAbleObject(OBJ* o, unsigned long p);
    void ResetApplyAble(OBJ* o, unsigned long idx);
    void SetApplyAble(OBJ* o);
    unsigned long u32_SearchApplyAlwaysAbleObject(OBJ* o, unsigned long p);
    void ResetApplyAlwaysAble(OBJ* o, unsigned long idx);
    void SetApplyAlwaysAble(OBJ* o);
    unsigned long u32_SearchRenderVPAbleObject(OBJ* o);
    void ResetRenderVPAble(OBJ* o, unsigned long idx);
    void SetRenderVPAble(OBJ* o);
    void AddToListDirty(OBJ* o);
    void AddObjectToRayCastOptim(OBJ* o);
    void RemoveObjectFromRayCastOptim(OBJ* o);
    long b_TestFilterModifier(void* m);
    void OBJScriptListSet(OBJ* o, unsigned long v);
};

extern char* lbl_8054DD84;                                  // ViD universe

extern "C" char* fn_8006D108(void* desc, long a, long b);    // object matrix block (+0x80 translation, +0x90 init matrix)
extern "C" MTH_tt_Vector3* fn_80017540(void* v, float x, float y, float z);
extern "C" void fn_80114CE0(OBJ* o);
void MTH_Vec3Add(MTH_tt_Vector3*, const MTH_tt_Vector3*, const MTH_tt_Vector3*);
void MTH_TrMatrixMul(MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*);
void MTH_ComputeMinMaxBox(MTH_tt_Box*, MTH_tt_Box*);

struct OBJMat { char pad[0x80]; MTH_tt_Vector3 pos; };         // object matrix block: translation at +0x80

struct OBJ {
    OBJ();
    static inline void* operator new(unsigned long size);   // TOOdynpool<OBJ>::po_Alloc (lbl_8054DD94)
    char* mat0;                                             // 0x00 matrix block
    char p04[4];
    OBJHie* hie8;                                           // 0x08
    char p0c[8];
    unsigned long flags;                                    // 0x14 ability flags
    unsigned long f18;                                      // 0x18 load flags (0x40000000 = after-loading done)
    char p1c[0x0c];
    unsigned char b28;                                      // 0x28
    unsigned char b29;                                      // 0x29
    char p2a[2];
    TOOarray mods;                                          // 0x2C modifier list
    char p3c[4];
    struct Cache { unsigned short type; short val; } cache[4];   // 0x40 lookup cache
    unsigned long ncache;                                   // 0x50
    char p54[0x21];
    unsigned char b75;                                      // 0x75
    char p76[0x0a];
    void* f80;                                              // 0x80 world link (WOR*)
    void* f84;                                              // 0x84 parent holder (first word = owner OBJ*)
    char p88[0x0c];
    void* f94;                                              // 0x94

    MDF* Elem(unsigned long i) { return *(MDF**)((char*)mods.data + i * mods.stride); }

    void DelMergeModifiers();
    unsigned long u32_ModifierGetCountByType(unsigned short type);
    unsigned long RecomputeAbleFlags();
    void DirtyPos();
    void UpdateInheritApplyFlag();
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long key);
    MTH_tt_TrMatrix* pt_GetMatrixInit();
    MTH_tt_TrMatrix* pt_GetGlobalMatrixInit(MTH_tt_TrMatrix* out);
    MTH_tt_TrMatrix* pt_GetMatrixOld();
    void GetOOBox(MTH_tt_Box* out);
    void GetAABox(MTH_tt_Box* out, unsigned long flag);
    void CleanGeometricData();
    void CleanIfOld(unsigned long a);
    void UpdateWorld(WOR* w);
    unsigned long SymmetrizeIfNeeded(unsigned long a);
    void HieAfterLoading();
    void AfterLoading();
    void ComputingPass();
    void AfterLoadingPass2();
    void AfterReinitPass();
    long b_RayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* rc, float f);
    void AllocMatrix(MTH_tt_TrMatrix* m);
    unsigned long* pu32_HieLoad(unsigned long* cur);
};

extern "C" unsigned long fn_80113520(OBJ* o) {
    unsigned long i;
    unsigned long n = o->mods.count;
    unsigned long r = 0;
    for (i = 0; i < n; i++) {
        MDF* m = o->Elem(i);
        if (m) r |= m->GetAbleFlags();
    }
    return r;
}

void OBJ::DelMergeModifiers() {
    unsigned long i;
    unsigned long changed = 0;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m && (m->f4 & 0x10)) {
            ((ViD*)lbl_8054DD84)->ModifierListRemoveAt(&mods, i);
            m->Release(1, 0);
            i--;
            changed = 1;
        }
    }
    if (changed) RecomputeAbleFlags();
}

unsigned long OBJ::u32_ModifierGetCountByType(unsigned short type) {
    unsigned long i;
    unsigned long n = 0;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m && type == m->type) n++;
    }
    return n;
}

unsigned long OBJ::RecomputeAbleFlags() {
    unsigned long r31 = fn_80113520(this);
    void* holder = f84;
    void* owner = holder ? *(void**)holder : 0;
    if (owner) {
        if (r31 & 0x10) flags |= 0x1; else flags &= ~0x1UL;
        if (r31 & 0x20) flags |= 0x2; else flags &= ~0x2UL;
        if (r31 & 0x80) flags |= 0x400000; else flags &= ~0x400000UL;
        if (r31 & 0x40) flags |= 0x2000000; else flags &= ~0x2000000UL;
        OBJ* p = f84 ? *(OBJ**)f84 : 0;
        return p->RecomputeAbleFlags();
    }
    if ((flags & 0x1) && !(r31 & 0x10)) {
        unsigned long idx = ((ViD*)lbl_8054DD84)->u32_SearchApplyAbleObject(this, b28);
        if (idx != 0xFFFFFFFFUL) ((ViD*)lbl_8054DD84)->ResetApplyAble(this, idx);
        else flags &= ~0x1UL;
    } else if (!(flags & 0x1) && (r31 & 0x10)) {
        flags |= 0x1;
        flags |= 0xC;
        UpdateInheritApplyFlag();
        ((ViD*)lbl_8054DD84)->SetApplyAble(this);
    }
    if ((flags & 0x2) && !(r31 & 0x20)) flags &= ~0x2UL;
    else if (!(flags & 0x2) && (r31 & 0x20)) flags |= 0x2;
    if ((flags & 0x2000000) && !(r31 & 0x40)) flags &= ~0x2000000UL;
    else if (!(flags & 0x2000000) && (r31 & 0x40)) flags |= 0x2000000;
    if ((flags & 0x400000) && !(r31 & 0x80)) {
        unsigned long idx = ((ViD*)lbl_8054DD84)->u32_SearchApplyAlwaysAbleObject(this, b29);
        if (idx != 0xFFFFFFFFUL) ((ViD*)lbl_8054DD84)->ResetApplyAlwaysAble(this, idx);
        else flags &= ~0x400000UL;
    } else if (!(flags & 0x400000) && (r31 & 0x80)) {
        flags |= 0x400000;
        ((ViD*)lbl_8054DD84)->SetApplyAlwaysAble(this);
    }
    if ((flags & 0x2000) && !(r31 & 0x400)) {
        unsigned long idx = ((ViD*)lbl_8054DD84)->u32_SearchRenderVPAbleObject(this);
        if (idx != 0xFFFFFFFFUL) ((ViD*)lbl_8054DD84)->ResetRenderVPAble(this, idx);
        else flags &= ~0x2000UL;
    } else if (!(flags & 0x2000) && (r31 & 0x400)) {
        flags |= 0x2000;
        ((ViD*)lbl_8054DD84)->SetRenderVPAble(this);
    }
    return r31;
}

void OBJ::DirtyPos() {
    ((ViD*)lbl_8054DD84)->AddToListDirty(this);
}

unsigned long OBJ::u32_ModifierFindByType(unsigned short type, unsigned long key) {
    if (key == 0xFFFFFFFFUL) {
        unsigned long i;
        for (i = 0; i < ncache; i++) {
            if (cache[i].type == type) return cache[i].val;
        }
        unsigned long r = ((ViD*)lbl_8054DD84)->u32_ModifierFindByType(&mods, type, key);
        if (ncache < 4) {
            cache[ncache].type = type;
            cache[ncache].val = (short)r;
            ncache++;
        }
        return r;
    }
    return ((ViD*)lbl_8054DD84)->u32_ModifierFindByType(&mods, type, key);
}

MTH_tt_TrMatrix* OBJ::pt_GetMatrixInit() {
    if (flags & 0x80) return (MTH_tt_TrMatrix*)(mat0 + 0x90);
    return (MTH_tt_TrMatrix*)mat0;
}

MTH_tt_TrMatrix* OBJ::pt_GetGlobalMatrixInit(MTH_tt_TrMatrix* out) {
    if (!(flags & 0x80)) return (MTH_tt_TrMatrix*)mat0;
    OBJHie* h = hie8;
    if (!h || !h->owner) return (MTH_tt_TrMatrix*)(mat0 + 0x90);
    OBJ* owner = h->owner;
    MTH_tt_TrMatrix tmp;
    MTH_tt_TrMatrix* p = owner->pt_GetGlobalMatrixInit(&tmp);
    MTH_TrMatrixMul(out, (MTH_tt_TrMatrix*)(mat0 + 0x90), p);
    return out;
}

MTH_tt_TrMatrix* OBJ::pt_GetMatrixOld() {
    if (!(flags & 0x100)) return (MTH_tt_TrMatrix*)mat0;
    if (flags & 0x80) return (MTH_tt_TrMatrix*)(mat0 + 0x120);
    return (MTH_tt_TrMatrix*)(mat0 + 0x90);
}

extern "C" void* fn_80113AA4(OBJ* o) {
    return o->f80 ? *(void**)o->f80 : 0;
}

void OBJ::GetOOBox(MTH_tt_Box* out) {
    MTH_tt_Box tmp;
    fn_80017540(&out->min, 3.4028220e38f, 3.4028220e38f, 3.4028220e38f);
    fn_80017540(&out->max, -3.4028220e38f, -3.4028220e38f, -3.4028220e38f);
    unsigned long i;
    unsigned long found = 0;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m) {
            if (m->GetOOBox(&tmp)) {
                MTH_ComputeMinMaxBox(out, &tmp);
                found = 1;
            }
        }
    }
    if (!found) {
        fn_80017540(&out->min, -0.2f, -0.2f, -0.2f);
        fn_80017540(&out->max, 0.2f, 0.2f, 0.2f);
    } else {
        MTH_Vec3Add(&out->a, &out->min, &out->max);
        MTH_tt_Vector3* o = &out->a;
        // Hand-written paired-single scale in the original; plain C: out->a.x *= 0.5f; out->a.y *= 0.5f; out->a.z *= 0.5f;
        register MTH_tt_Vector3* _o = o;
        register float _k = 0.5f;
        register float _a;
        register float _b;
        asm {
            psq_l _a, 0(_o), 0, 0
            psq_l _b, 8(_o), 1, 0
            ps_muls0 _a, _a, _k
            ps_muls0 _k, _b, _k
            psq_st _a, 0(_o), 0, 0
            psq_st _k, 8(_o), 1, 0
        }
    }
}

// World translation of the object (the +0x80 add sticks to the call result only through this accessor).
inline MTH_tt_Vector3* OBJ_WorldPos(OBJ* o) { return &((OBJMat*)fn_8006D108(o, 1, 1))->pos; }

void OBJ::GetAABox(MTH_tt_Box* out, unsigned long flag) {
    MTH_tt_Box tmp;
    fn_80017540(&out->min, 3.4028220e38f, 3.4028220e38f, 3.4028220e38f);
    fn_80017540(&out->max, -3.4028220e38f, -3.4028220e38f, -3.4028220e38f);
    unsigned long i;
    unsigned long found = 0;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m && (flag == 0 || (m->f4 & 0x8))) {
            if (m->GetAABox(&tmp, flag)) {
                MTH_ComputeMinMaxBox(out, &tmp);
                found = 1;
            }
        }
    }
    if (!found) {
        fn_80017540(&out->min, -0.1f, -0.1f, -0.1f);
        MTH_Vec3Add(&out->min, &out->min, OBJ_WorldPos(this));
        fn_80017540(&out->max, 0.1f, 0.1f, 0.1f);
        MTH_Vec3Add(&out->max, &out->max, OBJ_WorldPos(this));
    }
}

void OBJ::CleanGeometricData() {
    unsigned long i;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m) m->CleanGeometricData();
    }
}

void OBJ::CleanIfOld(unsigned long a) {
    unsigned long i;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m) m->CleanIfOld(a);
    }
}

void OBJ::UpdateWorld(WOR* w) {
    unsigned long i;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m) m->UpdateWorld(w);
    }
    f80 = (void*)w;
}

// Loader callback (R4: OBJ::p_Callback_LoadObject): reads one object record from the loader ref, takes a node
// from the OBJ pool, fills the ability/flags words, the read cursor fields, the modifier list and the matrix.
struct LOA_tt_Ref { char p0[4]; unsigned long size; OBJ* obj; };    // +4 size, +8 OBJ*
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long capacity;   // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
        inline PoolHeader(T* buf, unsigned long cnt);       // builds the free list 0, 1, .., cnt-1, -1
        static void* operator new(unsigned long, void* p) { return p; }
        inline bool b_FreeItem(T* p);                       // false when p is not in this page
    };
    PoolHeader** pages;       // 0x00
    unsigned long count;      // 0x04
    unsigned long capacity;   // 0x08
    unsigned long perPage;    // 0x0C
    unsigned long align;      // 0x10
    inline T* po_Alloc();     // operator new of the pooled class
    inline void FreeItem(T* p);   // operator delete of the pooled class
};
typedef TOOdynpool<OBJ> OBJPool;                        // lbl_8054DD94: OBJ nodes, 0x9C bytes each
struct OBJHeapHdr { unsigned long slot[8]; long top; unsigned long pool; };   // heap header: +0x20 top, +0x24 pool id
#define U8AT(p, o) (*(unsigned char*)((char*)(p) + (o)))
#define U16AT(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(void**)((char*)(p) + (o)))

extern char lbl_804A807C[0x480];                        // engine heap
extern void* lbl_8054DD80;                              // loader
extern OBJPool* lbl_8054DD94;                           // OBJ pool
extern char ViD_go_Modifiers[];                         // modifier class registry
extern "C" void* fn_80007368(void* heap);               // heap header (+0x24 = pool id)
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long pool);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long pool);
extern "C" long fn_8006F374(void* pool, unsigned long newcap);   // pool grow
extern "C" void* fn_8011326C(void* block);              // take a free entry of a block
extern "C" void* fn_8003101C(void* loader, LOA_tt_Ref* ref, unsigned long* out, long a, long b, long c);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" unsigned short fn_8002CC1C(void* cursor, long kind, long flags);
extern "C" unsigned char fn_8002C964(void* cursor, long kind, long flags);
extern "C" void fn_8002DD9C(void* dst, void* cursor, unsigned char mode, const char* name);
extern "C" void fn_8002D1D0(void* out, void* cursor, unsigned char mode, const char* name);
extern "C" void fn_8002D720(void* dst, void* cursor, unsigned long n, long mode, long name);
extern "C" long fn_80025094(void* p, unsigned long elem, unsigned long count, long grow);
extern "C" void* fn_80025A9C(void* reg, unsigned long key, unsigned long zero);
extern "C" void Priv_ReadDOEu8__FPUcPPvUcPCc(unsigned char* dst, void* cursor, unsigned char mode, const char* name);
extern "C" void Priv_ReadDOEf32__FPfPPvUcPCc(float* dst, void* cursor, unsigned char mode, const char* name);
extern "C" short Priv_Readi16__FPPvUcPCc(void* cursor, unsigned char mode, const char* name);
extern "C" int fn_8003C590(char* buf, const char* fmt, ...);   // sprintf
extern "C" void fn_800068C0(const char* fmt, ...);             // debug print
extern "C" void* memset(void* d, long c, unsigned long n);

struct LoaderEnt { void* data; unsigned long flags; unsigned long key; };   // loader table entry (0xC bytes)

// TOOdynpool<T>::po_Alloc (the pooled class's operator new): an item from the first page with a free one, otherwise
// a new page (header padded to the pool alignment + perPage items) on the K3D heap, its PoolHeader constructed in
// place (free list 0, 1, .., n-1, -1) and appended to the page vector (grow x1.5+4, at most x2, at least 4).
// The original nests inline functions (heap wrapper, PoolHeader constructor in po_Alloc, po_Alloc in operator new);
// CodeWarrior inlines nested functions with branches/loops only inside an always_inline region, which covers the
// helpers and their caller. Locals are declared up front in the order the allocator needs; the constructor's
// first argument is the named local `buf` (an argument held in a named local of po_Alloc gives the original
// argument registers, r4 = buf / r5 = n). Same text in every unit (math_8025C6F0.cpp form): shared-header material.
#pragma push
#pragma always_inline on
inline void* K3D_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    return fn_800401B0(heap, size, align, *(unsigned long*)((char*)fn_80007368(heap) + 0x24));
}
template <> inline TOOdynpool<OBJ>::PoolHeader::PoolHeader(OBJ* buf, unsigned long cnt) {
    unsigned long k;
    char* it;
    freeHead = 0;
    capacity = cnt;
    used = 0;
    if (buf != 0) {
        items = (char*)buf;
    } else {
        items = (char*)(this + 1);
    }
    it = items;
    for (k = 0; k < cnt - 1; k++) {
        *(unsigned long*)it = k + 1;
        it += 0x9C;
    }
    *(long*)it = -1;
}
template <> inline OBJ* TOOdynpool<OBJ>::po_Alloc() {
    unsigned long al;
    unsigned long hdr;
    void* page;
    unsigned long size;
    unsigned long c;
    unsigned long i;
    unsigned long rem;
    OBJ* buf;
    PoolHeader* ph;
    unsigned long last;
    for (i = 0; i < count; i++) {
        OBJ* p = (OBJ*)fn_8011326C(pages[i]);
        if (p != 0) {
            return p;
        }
    }
    al = align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + perPage * 0x9C;
    page = K3D_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) PoolHeader(buf = (OBJ*)((char*)page + hdr), perPage);
    long ok;
    if (pages == 0 || count == capacity) {
        unsigned long want = (capacity * 3) / 2 + 4;
        if (want > capacity * 2) {
            want = capacity * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_8006F374(this, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pages[count] = ph;
        c = count + 1;
        if (c > capacity) {
            fn_8006F374(this, c);
        }
        count = c;
    }
    last = count - 1;
    return (OBJ*)fn_8011326C(pages[last]);
}
inline void* OBJ::operator new(unsigned long) {
    return lbl_8054DD94->po_Alloc();
}

// NONMATCHING: 99.9% pool part now exact (nested po_Alloc); only the saved register of the hie-index loop counter j
// and the modifier count cnt differ (r25 here, r24 in the target); logic verified
extern "C" void* fn_80113E74(LOA_tt_Ref* ref) {
    unsigned long version;
    OBJ* obj;
    void* spC;                                          // read cursor
    unsigned long sp8;                                  // modifier entry count (second fn_8003101C out)
    MTH_tt_TrMatrix sp10;
    char msg[0x200];
    unsigned long i;

    spC = fn_8003101C(lbl_8054DD80, ref, &sp8, 0, 0, -1);
    if (!spC) return 0;
    version = fn_8002CCDC(&spC, 2, 0, 0);
    if (version > 9) {
        fn_8003C590(msg, "[OBJ]ERR4009: Object with key $k%x has an invalid version number\n", ref->size);
        fn_800068C0(msg);
        return 0;
    }
    fn_8002CCDC(&spC, 2, 0, 0);

    // Push pool id 1 on the heap's pool stack.
    OBJHeapHdr* hh = (OBJHeapHdr*)fn_80007368(lbl_804A807C);
    hh->pool = 1;
    long top = hh->top + 1;
    hh->top = top;
    hh->slot[top] = 1;

    obj = new OBJ;

    // Pop the pool id.
    hh = (OBJHeapHdr*)fn_80007368(lbl_804A807C);
    if (hh->top == 0) {
        hh->pool = 0;
        hh->top = -1;
    } else {
        long top = hh->top - 1;
        hh->top = top;
        hh->pool = hh->slot[top];
    }

    obj->f80 = ref->obj;
    obj->flags = fn_8002CCDC(&spC, 2, 0, 0);
    obj->flags |= 0x400;
    obj->flags |= 0x40;
    obj->flags |= 0x800;
    obj->f18 = 0;
    if (U32AT(lbl_8054DD84, 0x7140) != 0) obj->f18 &= 0xFEFFFFFF;
    else obj->f18 |= 0x01000000;
    if (U32AT(lbl_8054DD84, 0x7144) != 0) obj->f18 &= 0xFDFFFFFF;
    else obj->f18 |= 0x02000000;

    unsigned long v24 = fn_8002CCDC(&spC, 2, 0, 0);
    U32AT(obj, 0x24) = v24;
    U32AT(obj, 0x20) = v24;
    fn_8002DD9C(0, &spC, 3, 0);
    Priv_ReadDOEu8__FPUcPPvUcPCc(0, &spC, 3, 0);
    if (version < 6) {
        fn_8002CCDC(&spC, 2, 0, 0);
        U8AT(obj, 0x75) = 0xFF;
    } else {
        U8AT(obj, 0x75) = fn_8002C964(&spC, 2, 0);
    }
    if (version >= 7) U8AT(obj, 0x78) = fn_8002C964(&spC, 2, 0);
    if (version >= 8) {
        U8AT(obj, 0x79) = fn_8002C964(&spC, 2, 0);
        if (U8AT(obj, 0x79) != 0) {
            PTRAT(obj, 0x98) = fn_800400DC(lbl_804A807C, U8AT(obj, 0x79) * 2, 1);
            unsigned long j;
            for (j = 0; j < U8AT(obj, 0x79); j++) {
                short v = Priv_Readi16__FPPvUcPCc(&spC, 2, 0);
                ((short*)PTRAT(obj, 0x98))[j] = v;
            }
        } else {
            PTRAT(obj, 0x98) = 0;
        }
    }
    if (version >= 9) {
        U16AT(obj, 0x7a) = fn_8002CC1C(&spC, 2, 0);
        ((ViD*)lbl_8054DD84)->OBJScriptListSet(obj, (unsigned long)U16AT(obj, 0x7a));
    }
    fn_8002DD9C(0, &spC, 1, 0);
    fn_8002DD9C(0, &spC, 1, 0);
    if (version >= 1) fn_8002DD9C(0, &spC, 1, 0);
    U8AT(obj, 0x28) = fn_8002C964(&spC, 2, 0);
    U8AT(obj, 0x29) = fn_8002C964(&spC, 2, 0);
    U8AT(obj, 0x4) = fn_8002C964(&spC, 2, 0);
    U8AT(obj, 0x2a) = fn_8002C964(&spC, 2, 0);
    if (version > 2) {
        fn_8002DD9C(0, &spC, 1, 0);
        fn_8002DD9C(0, &spC, 1, 0);
    }
    if (version > 3) Priv_ReadDOEf32__FPfPPvUcPCc(0, &spC, 1, 0);
    if (version > 1) {
        unsigned long c;
        for (c = 0; c < 8; c++) {
            unsigned short v = fn_8002CC1C(&spC, 2, 0);
            ((unsigned short*)((char*)obj + 0x64))[c] = v;
        }
    }
    fn_8002D720(0, &spC, 0x40, 3, 0);
    fn_8002D1D0(&sp10, &spC, 2, 0);
    obj->AllocMatrix(&sp10);
    spC = obj->pu32_HieLoad((unsigned long*)spC);
    unsigned long cnt = fn_8002CCDC(&spC, 2, 0, 0);
    if (!fn_80025094((char*)obj + 0x2c, 4, cnt, 1)) return 0;
    memset(obj->mods.data, 0, cnt * 4);
    obj->mods.count = cnt;

    // Modifier list: every entry of the loader table (flags bit 28 clear) is handed to its class.
    unsigned long accepted = 0;
    LoaderEnt* ent = (LoaderEnt*)fn_8003101C(lbl_8054DD80, ref, &sp8, 1, 0, -1);
    for (i = 0; i < sp8; i++) {
        if (!(ent[i].flags & 0x10000000)) {
            void* reg = fn_80025A9C(ViD_go_Modifiers, (unsigned short)ent[i].key, 0);
            reg = reg ? reg : fn_80025A9C(ViD_go_Modifiers, 0x11, 0);
            MDFClass* h = (MDFClass*)PTRAT(reg, 0x18);
            char* slot = (char*)obj->mods.data + accepted * obj->mods.stride;
            if (h->Load(obj, ent[i].data, slot)) accepted++;
        }
    }
    obj->mods.count = accepted;
    U32AT(obj, 0x60) = ref->size;
    return obj;
}
#pragma pop

extern "C" long fn_801145C8(OBJ*, unsigned long, void**) {
    return 1;
}

unsigned long OBJ::SymmetrizeIfNeeded(unsigned long a) {
    unsigned long i;
    unsigned long n = mods.count;
    unsigned long flag = 1;
    for (i = 0; i < n; i++) {
        MDF* m = Elem(i);
        if (m) flag &= m->Symmetrize(a, flags);
    }
    ((ViD*)lbl_8054DD84)->RemoveObjectFromRayCastOptim(this);
    ((ViD*)lbl_8054DD84)->AddObjectToRayCastOptim(this);
    return flag;
}

void OBJ::AfterLoading() {
    if (!(f18 & 0x40000000)) {
        f18 |= 0x40000000;
        ((ViD*)lbl_8054DD84)->v24(0);
        HieAfterLoading();
        unsigned long i;
        unsigned long n;
        n = mods.count;
        i = 0;
        while (i < n) {
            MDF* m = Elem(i);
            if (!m) {
                ((ViD*)lbl_8054DD84)->ModifierListRemoveAt(&mods, i);
                n--;
            } else {
                m->AfterLoading();
                i++;
            }
        }
        if (mods.count && !(flags & 0x10000) && !f94) fn_80114CE0(this);
    }
}

void OBJ::ComputingPass() {
    unsigned long i;
    unsigned long n = mods.count;
    for (i = 0; i < n; i++) {
        MDF* m = Elem(i);
        if (m) m->ComputingPass();
    }
}

void OBJ::AfterLoadingPass2() {
    unsigned long i;
    unsigned long n = mods.count;
    for (i = 0; i < n; i++) {
        MDF* m = Elem(i);
        if (m) m->AfterLoadingPass2();
    }
}

void OBJ::AfterReinitPass() {
    unsigned long i;
    unsigned long n = mods.count;
    for (i = 0; i < n; i++) {
        MDF* m = Elem(i);
        if (m) m->AfterReinitPass();
    }
}

long OBJ::b_RayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* rc, float) {
    MDF* cand = rc->f48;
    if (cand) {
        if (cand->owner != this) {
            rc->f48 = 0;
            rc->f4c = 0xFFFFFFFFUL;
            rc->f50 = 0xFFFFFFFFUL;
            rc->f54 = 0xFFFFFFFFUL;
            rc->f58 = 0xFFFFFFFFUL;
        }
    }
    long r31 = 0;
    MDF* c3 = rc->f48;
    if (c3) {
        if (c3->RayCast(a, b, rc)) {
            r31 = 1;
            rc->f44 = rc->f48;
            if (rc->f2c & 1) goto done;
        }
    }
    rc->f48 = 0;
    rc->f4c = 0xFFFFFFFFUL;
    rc->f50 = 0xFFFFFFFFUL;
    rc->f54 = 0xFFFFFFFFUL;
    rc->f58 = 0xFFFFFFFFUL;
    {
        unsigned long i;
        unsigned long n = mods.count;
        for (i = 0; i < n; i++) {
            MDF* e = Elem(i);
            if (e && ((ViD*)lbl_8054DD84)->b_TestFilterModifier(e)) {
                if (e->RayCast(a, b, rc)) {
                    r31 = 1;
                    if (rc->f2c & 1) goto done;
                }
            }
        }
    }
done:
    {
        MDF* hit = rc->f44;
        if (hit) {
            if (hit->owner->f18 & 0x10000000) goto end;
            if (hit->f4 & 0x10) goto end;
            if (hit->f4 & 0x100) goto end;
        }
        rc->f48 = hit;
        rc->f4c = rc->f30;
        rc->f50 = rc->f34;
    }
end:
    return r31;
}

// NONMATCHING: 99.4% saved-register numbering only (loop count r31 / element r30 swapped); same instruction stream
extern "C" long fn_80114A30(OBJ* o, void* a, void* b, void* c) {
    unsigned long n = o->mods.count;
    unsigned long i;
    for (i = 0; i < n; i++) {
        MDF* e = o->Elem(i);
        if (e && ((ViD*)lbl_8054DD84)->b_TestFilterModifier(e)) {
            char* m = fn_8006D108(o, 1, 1);
            if (e->RayCastMat(a, b, c, m)) return 1;
        }
    }
    return 0;
}
