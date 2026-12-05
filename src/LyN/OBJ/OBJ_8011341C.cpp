// Engine OBJ modifier-list / ability-flag / matrix / box / ray-cast functions of packet D0450: main.dol 0x8011341C-0x80114AF0.
// Modifier list: TOOarray at OBJ+0x2c (data, stride, x8, count), per-type lookup cache at 0x40 (4 x {u16 type, s16 value}), cache count at 0x50.
// Modifier element (MDF): vtable @0, flags @4 (0x10 = to remove on merge, 0x08 = box filter), type u16 @0xA, owner OBJ* @0x18.
// Virtual slots are read as VSlot(obj, off) = vtable[off] (CodeWarrior: lwz r12,0(r3); lwz r12,off(r12); bctrl).
// Universe ViD singleton = lbl_8054DD84; ViD member calls go through ((ViD*)lbl_8054DD84)->...

#include "LyN/lyn.h"

struct OBJ;
struct WOR;
struct MTH_tt_TrMatrix { char pad[0x90]; };                 // matrix block: translation at +0x80, init matrix at +0x90 of OBJ+0 block
struct MTH_tt_Box { MTH_tt_Vector3 a; MTH_tt_Vector3 min; MTH_tt_Vector3 max; };   // 0x24 bytes

struct OBJHie { OBJ* owner; };                              // hierarchy link: first word = owner OBJ*
struct TOOarray { void* data; unsigned long stride; unsigned long x8; unsigned long count; };

// Modifier element: a virtual object (vtable at 0) with flags at 4, a type at 0xA and an owner OBJ* at 0x18.
struct MDF {
    void* vt;                                               // 0x00
    unsigned long f4;                                       // 0x04
    char p8[2];
    unsigned short type;                                    // 0x0A
    char pc[0x0c];
    OBJ* owner;                                             // 0x18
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
struct ViD {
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

// Vtable slot of obj at byte offset off (vptr at 0, slot at vptr + off).
inline void* VSlot(const void* obj, unsigned long off) { return *(void**)((char*)*(void* const*)obj + off); }

struct OBJ {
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

// NONMATCHING: 98.1% register allocation of the loop and result
extern "C" unsigned long fn_80113520(OBJ* o) {
    unsigned long r = 0;
    unsigned long n = o->mods.count;
    unsigned long i;
    for (i = 0; i < n; i++) {
        MDF* m = o->Elem(i);
        if (m) r |= ((unsigned long (*)(void*))VSlot(m, 0x24))(m);
    }
    return r;
}

// NONMATCHING: 95.3% loop counter / temp register allocation
void OBJ::DelMergeModifiers() {
    unsigned long i;
    unsigned long changed = 0;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m && (m->f4 & 0x10)) {
            ((ViD*)lbl_8054DD84)->ModifierListRemoveAt(&mods, i);
            ((void (*)(void*, unsigned long, unsigned long))VSlot(m, 0x14))(m, 1, 0);
            i--;
            changed = 1;
        }
    }
    if (changed) RecomputeAbleFlags();
}

// NONMATCHING: 95.2% loop counter register allocation
unsigned long OBJ::u32_ModifierGetCountByType(unsigned short type) {
    unsigned long n = 0;
    unsigned long i;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m && m->type == type) n++;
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

// NONMATCHING: 99.7% register allocation
MTH_tt_TrMatrix* OBJ::pt_GetMatrixOld() {
    if (flags & 0x100) return (MTH_tt_TrMatrix*)mat0;
    if (flags & 0x80) return (MTH_tt_TrMatrix*)(mat0 + 0x120);
    return (MTH_tt_TrMatrix*)(mat0 + 0x90);
}

extern "C" void* fn_80113AA4(OBJ* o) {
    return o->f80 ? *(void**)o->f80 : 0;
}

// NONMATCHING: 98.7% scheduling of the scale constant and the vtable load
void OBJ::GetOOBox(MTH_tt_Box* out) {
    MTH_tt_Box tmp;
    fn_80017540(&out->min, 3.4028220e38f, 3.4028220e38f, 3.4028220e38f);
    fn_80017540(&out->max, -3.4028220e38f, -3.4028220e38f, -3.4028220e38f);
    unsigned long found = 0;
    unsigned long i;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m) {
            if (((long (*)(void*, MTH_tt_Box*))VSlot(m, 0xcc))(m, &tmp)) {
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
        register MTH_tt_Vector3* _o = o;
        register float _k = 0.5f;
        asm {
            psq_l f1, 0(_o), 0, 0;
            psq_l f2, 8(_o), 1, 0;
            ps_muls0 f1, f1, _k;
            ps_muls0 f0, f2, _k;
            psq_st f1, 0(_o), 0, 0;
            psq_st f0, 8(_o), 1, 0;
        }
    }
}

// NONMATCHING: 95.8% translation add: two extra address moves
void OBJ::GetAABox(MTH_tt_Box* out, unsigned long flag) {
    MTH_tt_Box tmp;
    fn_80017540(&out->min, 3.4028220e38f, 3.4028220e38f, 3.4028220e38f);
    fn_80017540(&out->max, -3.4028220e38f, -3.4028220e38f, -3.4028220e38f);
    unsigned long i;
    unsigned long found = 0;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m && (flag == 0 || (m->f4 & 0x8))) {
            if (((long (*)(void*, MTH_tt_Box*, unsigned long))VSlot(m, 0xd0))(m, &tmp, flag)) {
                MTH_ComputeMinMaxBox(out, &tmp);
                found = 1;
            }
        }
    }
    if (!found) {
        fn_80017540(&out->min, -0.1f, -0.1f, -0.1f);
        MTH_Vec3Add(&out->min, &out->min, (MTH_tt_Vector3*)(fn_8006D108(this, 1, 1) + 0x80));
        fn_80017540(&out->max, 0.1f, 0.1f, 0.1f);
        MTH_Vec3Add(&out->max, &out->max, (MTH_tt_Vector3*)(fn_8006D108(this, 1, 1) + 0x80));
    }
}

// NONMATCHING: 99.6% vtable load scheduling
void OBJ::CleanGeometricData() {
    unsigned long i;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m) ((void (*)(void*))VSlot(m, 0xe8))(m);
    }
}

// NONMATCHING: 99.6% vtable load scheduling
void OBJ::CleanIfOld(unsigned long a) {
    unsigned long i;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m) ((void (*)(void*, unsigned long))VSlot(m, 0xec))(m, a);
    }
}

// NONMATCHING: 99.7% vtable load scheduling
void OBJ::UpdateWorld(WOR* w) {
    unsigned long i;
    for (i = 0; i < mods.count; i++) {
        MDF* m = Elem(i);
        if (m) ((void (*)(void*, WOR*))VSlot(m, 0xf0))(m, w);
    }
    f80 = (void*)w;
}

// Loader callback (R4: OBJ::p_Callback_LoadObject): reads one object record from the loader ref, takes a node
// from the OBJ pool, fills the ability/flags words, the read cursor fields, the modifier list and the matrix.
struct LOA_tt_Ref { char p0[4]; unsigned long size; OBJ* obj; };    // +4 size, +8 OBJ*
struct OBJPool {                                        // lbl_8054DD94: block table of OBJ nodes
    unsigned long** blocks;                             // +0x00
    unsigned long count;                                // +0x04
    unsigned long cap;                                  // +0x08
    unsigned long perBlock;                             // +0x0C entries per block (0x9C bytes each)
    unsigned long align;                                // +0x10
};
struct OBJHeapHdr { unsigned long slot[8]; long top; unsigned long pool; };   // heap header: +0x20 top, +0x24 pool id
#define U8AT(p, o) (*(unsigned char*)((char*)(p) + (o)))
#define U16AT(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(void**)((char*)(p) + (o)))

extern char lbl_804A807C[0x480];                        // engine heap
extern void* lbl_8054DD80;                              // loader
extern void* lbl_8054DD94;                              // OBJ pool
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
extern "C" void* __ct__3OBJFv(void* self);

// NONMATCHING: 93.1% register allocation and branch layout of the pool find loop and free-list init; logic verified
extern "C" void* fn_80113E74(LOA_tt_Ref* ref) {
    unsigned long version;
    OBJ* obj;
    void* spC;                                          // read cursor
    unsigned long sp8;                                  // modifier entry count (second fn_8003101C out)
    MTH_tt_TrMatrix sp10;
    char msg[0x200];
    unsigned long i;
    unsigned long k;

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

    // Find a free node in an existing block.
    OBJPool* pool = (OBJPool*)lbl_8054DD94;
    char* elem = 0;
    for (k = 0; k < pool->count; k++) {
        elem = (char*)fn_8011326C(pool->blocks[k]);
        if (elem) break;
    }
    if (!elem) {
        unsigned long align = pool->align;
        unsigned long rem = 0x10 % align;
        unsigned long pad = rem ? align - rem : 0;
        unsigned long hdr = pad + 0x10;
        unsigned long size = hdr + pool->perBlock * 0x9C;
        char* block = (char*)fn_800401B0(lbl_804A807C, size, align, U32AT(fn_80007368(lbl_804A807C), 0x24));
        if (block) {
            U32AT(block, 0x0) = 0;
            U32AT(block, 0x4) = pool->perBlock;
            U32AT(block, 0x8) = 0;
            char* data = block + hdr;
            PTRAT(block, 0xC) = data ? data : block + 0x10;
            char* d = (char*)PTRAT(block, 0xC);
            unsigned long n = pool->perBlock;
            unsigned long ctr = n - 1;
            if (ctr > 0) {
                unsigned long m = 0;
                do {
                    U32AT(d, 0) = m + 1;
                    d += 0x9C;
                    m++;
                } while (--ctr != 0);
            }
            U32AT(d, 0) = (unsigned long)-1;
        }
        int ok;
        if (pool->blocks == 0 || pool->count == pool->cap) {
            unsigned long newcap = ((pool->cap * 3) >> 1) + 4;
            if (newcap > pool->cap * 2) newcap = pool->cap * 2;
            if (newcap < 4) newcap = 4;
            ok = fn_8006F374(pool, newcap);
        } else {
            ok = 1;
        }
        if (ok) {
            pool->blocks[pool->count] = (unsigned long*)block;
            unsigned long nc = pool->count + 1;
            if (nc > pool->cap) fn_8006F374(pool, nc);
            pool->count = nc;
        }
        elem = (char*)fn_8011326C(pool->blocks[pool->count - 1]);
    }
    obj = (OBJ*)elem;
    if (elem) obj = (OBJ*)__ct__3OBJFv(elem);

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
            unsigned long off = 0;
            for (j = 0; j < U8AT(obj, 0x79); j++) {
                short v = Priv_Readi16__FPPvUcPCc(&spC, 2, 0);
                *(short*)((char*)PTRAT(obj, 0x98) + off) = v;
                off += 2;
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
        unsigned long c = 0;
        unsigned long off = 0;
        do {
            unsigned short v = fn_8002CC1C(&spC, 2, 0);
            U16AT(obj, 0x64 + off) = v;
            c++;
            off += 2;
        } while (c < 8);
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
    char* ent = (char*)fn_8003101C(lbl_8054DD80, ref, &sp8, 1, 0, -1);
    unsigned long off = 0;
    for (i = 0; i < sp8; i++) {
        if (!(U32AT(ent + off, 4) & 0x10000000)) {
            void* reg = fn_80025A9C(ViD_go_Modifiers, (unsigned short)U32AT(ent + off, 8), 0);
            if (!reg) reg = fn_80025A9C(ViD_go_Modifiers, 0x11, 0);
            void* h = PTRAT(reg, 0x18);
            char* slot = (char*)obj->mods.data + accepted * obj->mods.stride;
            if (((long (*)(void*, OBJ*, void*, char*))VSlot(h, 0xd4))(h, obj, PTRAT(ent + off, 0), slot)) accepted++;
        }
        off += 0xC;
    }
    obj->mods.count = accepted;
    U32AT(obj, 0x60) = ref->size;
    return obj;
}

extern "C" long fn_801145C8(OBJ*, unsigned long, void**) {
    return 1;
}

// NONMATCHING: 98.6% register allocation of the flag accumulator
unsigned long OBJ::SymmetrizeIfNeeded(unsigned long a) {
    unsigned long flag = 1;
    unsigned long n = mods.count;
    unsigned long i;
    for (i = 0; i < n; i++) {
        MDF* m = Elem(i);
        if (m) flag &= ((unsigned long (*)(void*, unsigned long, unsigned long))VSlot(m, 0x54))(m, a, flags);
    }
    ((ViD*)lbl_8054DD84)->RemoveObjectFromRayCastOptim(this);
    ((ViD*)lbl_8054DD84)->AddObjectToRayCastOptim(this);
    return flag;
}

// NONMATCHING: 98.9% loop register allocation
void OBJ::AfterLoading() {
    if (!(f18 & 0x40000000)) {
        f18 |= 0x40000000;
        ((void (*)(void*, unsigned long))VSlot(lbl_8054DD84, 0x24))(lbl_8054DD84, 0);
        HieAfterLoading();
        unsigned long n = mods.count;
        unsigned long i = 0;
        while (n > i) {
            MDF* m = Elem(i);
            if (!m) {
                ((ViD*)lbl_8054DD84)->ModifierListRemoveAt(&mods, i);
                n--;
            } else {
                ((void (*)(void*))VSlot(m, 0xd8))(m);
                i++;
            }
        }
        if (mods.count && !(flags & 0x10000) && !f94) fn_80114CE0(this);
    }
}

// NONMATCHING: 98.3% loop register allocation
void OBJ::ComputingPass() {
    unsigned long n = mods.count;
    unsigned long i;
    for (i = 0; i < n; i++) {
        MDF* m = Elem(i);
        if (m) ((void (*)(void*))VSlot(m, 0xe0))(m);
    }
}

// NONMATCHING: 98.3% loop register allocation
void OBJ::AfterLoadingPass2() {
    unsigned long n = mods.count;
    unsigned long i;
    for (i = 0; i < n; i++) {
        MDF* m = Elem(i);
        if (m) ((void (*)(void*))VSlot(m, 0xdc))(m);
    }
}

// NONMATCHING: 98.3% loop register allocation
void OBJ::AfterReinitPass() {
    unsigned long n = mods.count;
    unsigned long i;
    for (i = 0; i < n; i++) {
        MDF* m = Elem(i);
        if (m) ((void (*)(void*))VSlot(m, 0xe4))(m);
    }
}

// NONMATCHING: 93.6% vtable load scheduling and the register of the rc fields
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
        if (((long (*)(void*, MTH_tt_Vector3*, MTH_tt_Vector3*, ViD_tt_RayCast*))VSlot(c3, 0x78))(c3, a, b, rc)) {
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
        unsigned long n = mods.count;
        unsigned long i;
        for (i = 0; i < n; i++) {
            MDF* e = Elem(i);
            if (e && ((ViD*)lbl_8054DD84)->b_TestFilterModifier(e)) {
                if (((long (*)(void*, MTH_tt_Vector3*, MTH_tt_Vector3*, ViD_tt_RayCast*))VSlot(e, 0x78))(e, a, b, rc)) {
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

// NONMATCHING: 90.4% register allocation and vtable load order after the matrix call
extern "C" long fn_80114A30(OBJ* o, void* a, void* b, void* c) {
    unsigned long n = o->mods.count;
    unsigned long i;
    for (i = 0; i < n; i++) {
        MDF* e = o->Elem(i);
        if (e && ((ViD*)lbl_8054DD84)->b_TestFilterModifier(e)) {
            char* m = fn_8006D108(o, 1, 1);
            if (((long (*)(void*, void*, void*, void*, char*))VSlot(e, 0x7c))(e, a, b, c, m)) return 1;
        }
    }
    return 0;
}
