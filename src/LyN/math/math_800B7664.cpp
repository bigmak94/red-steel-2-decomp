// LIG (light) parameter clamps, bounding-volume update, render state, display matrix, resource load and
// accessors, engine functions 0x800B7664-0x800B8C50 (packet D0303, part of a larger TU).
// Layout (from the asm, same as math_800B6A40.cpp): vptr +0x00, flags +0x04, owner +0x18, K3D_GraphicInstance
// +0x20 (bounding volume pointer at +0x24), byte kind +0xD8, flags word +0xDC, parameter block +0xF0,
// other light +0xF4. Virtual slots are written as vtable indexes (slot k at 4*k), as in ACT_801852A0.cpp.
#include "LyN/lyn.h"

#define LW(p, off) (*(unsigned long*)((char*)(p) + (off)))
#define LP(p, off) (*(void**)((char*)(p) + (off)))
#define LF(p, off) (*(float*)((char*)(p) + (off)))
#define LB(p, off) (*(unsigned char*)((char*)(p) + (off)))
#define VT_OF(p) (*(void***)(void*)(p))                    // vptr at +0

struct OBJ {
    void* po_ModifierGetAt(unsigned long i);
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long start);
};
struct MDF;
struct LIG;
struct LOA_tt_Ref { char pad0[4]; unsigned long size; OBJ* obj; };      // +4 size, +8 OBJ*
struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24
class BV_BoundingVolume;
struct BV_OOBox;
struct BV_Sphere;
struct BV_Pyramid;
struct BV_Infinite;
struct K3D_tt_LightOmni_;
struct K3D_tt_LightDirectAttenuate_;
struct K3D_tt_LightMultiDirectAttenuate;
struct K3D_tt_LightSpot_;
struct K3D_tt_LightBoxDir_;
struct K3D_tt_LightBoxEnv_;
struct K3D_tt_LightSphereEnv_;
struct K3D_tt_LightSun_;
struct K3D_tt_LightDepthDark_;
struct K3D_tt_LightModifier_;

class K3D_GraphicInstance {
public:
    virtual void vf0();
    virtual void SetBV(BV_BoundingVolume* bv);       // slot +0x0C
};
class K3D_Scene {
public:
    void RegisterInstanceVisibility(K3D_GraphicInstance* inst, const unsigned short* ids, unsigned short count);
};
struct K3D_Engine_ { char pad[0x10]; K3D_Scene* scene; };
extern K3D_Engine_* lbl_8054E090;

// BV pools: a page is TOOdynpool<T>::PoolHeader (freeHead, n, used, items); BVPool_ is the TOOvector of pages.
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long n;          // 0x04 items in the page
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
    };
};
struct BVPool_ {
    void** data;                  // 0x00
    unsigned long count;          // 0x04
    unsigned long max;            // 0x08
    unsigned long n;              // 0x0C items per new page
    unsigned long align;          // 0x10
    inline __attribute__((always_inline)) void* At(unsigned long i) { return data[i]; }
};
struct BVPage { unsigned long freeHead; unsigned long n; unsigned long used; char* items; };   // TOOdynpool<T>::PoolHeader fields
extern BVPool_* lbl_8054DB40;     // BV_Infinite pool (stride 0x10)
extern BVPool_* lbl_8054DB48;     // BV_OOBox pool (stride 0x28)
extern BVPool_* lbl_8054DB50;     // BV_Pyramid pool (stride 0x1C)
extern BVPool_* lbl_8054DB58;     // BV_Sphere pool (stride 0x20)
extern char lbl_804A807C[0x480];  // engine heap
extern void* lbl_8054DD80;        // resource loader

extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* owner);
extern "C" long fn_800179D0(void* pool, unsigned long n);
extern "C" long fn_8001AD70(void* pool, unsigned long n);
extern "C" long fn_8001707C(void* pool, unsigned long n);
extern "C" long fn_80019304(void* pool, unsigned long n);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);
extern "C" void* fn_800B8378(unsigned long size);
extern "C" void* fn_800B8548(unsigned long size);
extern "C" void fn_800B7884(void* self);
struct LIG_;
extern "C" void fn_800B7A34(LIG_* self);
extern "C" void fn_8026B814(void* p);
extern "C" void fn_8026BB98(void* p, long handle);
extern "C" void fn_801109FC(void* obj, long a, long b);
extern "C" long fn_801216E8(void* gbv, long handle, unsigned long size);
extern "C" void fn_801217E8(void* gbv, unsigned long size);
extern "C" long fn_8003101C(void* res, LOA_tt_Ref* ref, unsigned long* out, unsigned long a, unsigned long b, long c);
extern "C" void fn_800312A4(unsigned long, void**, LIG* (*cb)(LOA_tt_Ref*), OBJ*, long);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);


struct LIG {
    void CheckParamsOmniRT(K3D_tt_LightOmni_* p);
    void CheckParamsDirectAttenuate(K3D_tt_LightDirectAttenuate_* p);
    void CheckParamsMultiDirectAttenuate(K3D_tt_LightMultiDirectAttenuate* p);
    void CheckParamsSpot(K3D_tt_LightSpot_* p);
    void CheckParamsBoxDir(K3D_tt_LightBoxDir_* p);
    void CheckParamsBoxEnv(K3D_tt_LightBoxEnv_* p);
    void CheckParamsSphereEnv(K3D_tt_LightSphereEnv_* p);
    void CheckParamsSunLight(K3D_tt_LightSun_* p);
    void CheckParamsDepthDarkLight(K3D_tt_LightDepthDark_* p);
    void CheckParamsModifierLight(K3D_tt_LightModifier_* p);
    BV_BoundingVolume* po_UpdateBVChange(BV_BoundingVolume* bv);
    long b_GetOOBox(MTH_tt_Box* box);
    long b_GetAABox(MTH_tt_Box* box, unsigned long ul);
    void UpdateVIIIfLightModifierBoundedToOBJ();
    static LIG* p_Callback_LoadLIG(LOA_tt_Ref* loa);
    long Load(OBJ* obj, unsigned long ul, void** pp);
    void AfterLoading();
    static LIG* spo_GetNewLIGInstance(OBJ* obj, MDF* mdf);
};

// ---- 0x800B7664: void LIG::CheckParamsSunLight(K3D_tt_LightSun_*): clamps the sun parameters.
void LIG::CheckParamsSunLight(K3D_tt_LightSun_* p) {
    float* f = (float*)p;
    unsigned char* b = (unsigned char*)p;
    if (f[0] < 50.0f) f[0] = 50.0f;
    if (f[0] > 1000.0f) f[0] = 1000.0f;
    if (f[1] < 2.0f) f[1] = 2.0f;
    if (f[1] > 5.0f) f[1] = 5.0f;
    if (b[0x21] < 4) b[0x21] = 4;
    if (b[0x21] > 6) b[0x21] = 6;
    if (f[2] > -10.0f) f[2] = -10.0f;
    if (f[3] > -10.0f) f[3] = -10.0f;
    if (f[4] > -10.0f) f[4] = -10.0f;
    if (f[5] < 10.0f) f[5] = 10.0f;
    if (f[6] < 10.0f) f[6] = 10.0f;
    if (f[7] < 10.0f) f[7] = 10.0f;
}

// ---- 0x800B7758: void LIG::CheckParamsDepthDarkLight(K3D_tt_LightDepthDark_*)
void LIG::CheckParamsDepthDarkLight(K3D_tt_LightDepthDark_* p) {
    float* f = (float*)p;
    if (f[15] > f[14]) f[14] = f[15];
}

// ---- 0x800B7770: void LIG::CheckParamsModifierLight(K3D_tt_LightModifier_*)
// Flag bit 0x4 at +0x6D. Kind 0 (sphere): radius +0x10 and +0x20 clamped to >= 0 (and +0x10 = max of both when
// flagged). Box kind: flagged = union of the box +0x30..+0x44 with the box +0x54..+0x68 (ps_sub + ps_sel = per-lane
// max for the high corner +0x3C, min for the low corner +0x30), otherwise the 9 words +0x24 are copied to +0x48.
// The asm block uses register variables; their declaration order decides the f-register colouring.
void LIG::CheckParamsModifierLight(K3D_tt_LightModifier_* p) {
    float* f = (float*)p;
    unsigned long* w = (unsigned long*)p;
    unsigned char* b = (unsigned char*)p;
    if (w[0] == 0) {
        if ((b[0x6d] & 4) != 0) {
            f[8] = (float)__fsel(f[8], f[8], 0.0);
            f[4] = (float)__fsel(f[8] - f[4], f[8], f[4]);
        } else {
            float c = f[4];
            c = (float)__fsel(c, c, 0.0);
            f[4] = c;
            f[8] = c;
        }
        return;
    }
    if ((b[0x6d] & 4) != 0) {
        register float* _p = f;
        register float d1, b1, a1, d0, b0, a0, d3, b3, a3, d2, b2, a2;
        asm {
            psq_l a0, 0x3c(_p), 0, 0
            psq_l b0, 0x60(_p), 0, 0
            ps_sub d0, a0, b0
            ps_sel d0, d0, a0, b0
            psq_st d0, 0x3c(_p), 0, 0
            psq_l a1, 0x44(_p), 1, 0
            psq_l b1, 0x68(_p), 1, 0
            ps_sub d1, a1, b1
            ps_sel d1, d1, a1, b1
            psq_st d1, 0x44(_p), 1, 0
            psq_l a2, 0x30(_p), 0, 0
            psq_l b2, 0x54(_p), 0, 0
            ps_sub d2, a2, b2
            ps_sel d2, d2, b2, a2
            psq_st d2, 0x30(_p), 0, 0
            psq_l a3, 0x38(_p), 1, 0
            psq_l b3, 0x5c(_p), 1, 0
            ps_sub d3, a3, b3
            ps_sel d3, d3, b3, a3
            psq_st d3, 0x38(_p), 1, 0
        }
    } else {
        // 0x24..0x44 (9 words) copied to 0x48..0x68
        w[18] = w[9];
        w[19] = w[10];
        w[20] = w[11];
        w[21] = w[12];
        w[22] = w[13];
        w[23] = w[14];
        w[24] = w[15];
        w[25] = w[16];
        w[26] = w[17];
    }
}

// ---- 0x800B7884: void LIG::CheckParams(): clamps the parameter block by light kind (jump table on +0xD8).
// The light header sits at +0xDC (its parameter block pointer at +0x14); the other light (+0xF4), when set, gets
// the same clamp on its block (+0x14); kinds 10 and 11 copy one word from this block into the other light's block
// afterwards (the block pointer is read again after the second check, as in the original).
// NONMATCHING: 96.5% logic verified, jump table and block order follow the asm; the original keeps the header
// address (self + 0xDC) in a saved register (one `addi r31`), we fold it into every load
struct LSub_ { char pad[0x14]; void* p14; void* p18; };
extern "C" void fn_800B7884(void* self_) {
    LIG* self = (LIG*)self_;
    unsigned char kind = LB(self, 0xD8);
    void* other = LP(self, 0xF4);
    LSub_* l = (LSub_*)((char*)self + 0xDC);
    switch (kind) {
    case 0:
        self->CheckParamsOmniRT((K3D_tt_LightOmni_*)l->p14);
        if (other != 0) self->CheckParamsOmniRT((K3D_tt_LightOmni_*)LP(other, 0x14));
        break;
    case 3:
        self->CheckParamsDirectAttenuate((K3D_tt_LightDirectAttenuate_*)l->p14);
        if (other != 0) self->CheckParamsDirectAttenuate((K3D_tt_LightDirectAttenuate_*)LP(other, 0x14));
        break;
    case 12:
        self->CheckParamsMultiDirectAttenuate((K3D_tt_LightMultiDirectAttenuate*)l->p14);
        if (other != 0) self->CheckParamsMultiDirectAttenuate((K3D_tt_LightMultiDirectAttenuate*)LP(other, 0x14));
        break;
    case 4:
        self->CheckParamsSpot((K3D_tt_LightSpot_*)l->p14);
        if (other != 0) self->CheckParamsSpot((K3D_tt_LightSpot_*)LP(other, 0x14));
        break;
    case 5:
        self->CheckParamsBoxDir((K3D_tt_LightBoxDir_*)l->p14);
        if (other != 0) self->CheckParamsBoxDir((K3D_tt_LightBoxDir_*)LP(other, 0x14));
        break;
    case 6:
        self->CheckParamsBoxEnv((K3D_tt_LightBoxEnv_*)l->p14);
        if (other != 0) self->CheckParamsBoxEnv((K3D_tt_LightBoxEnv_*)LP(other, 0x14));
        break;
    case 7:
        self->CheckParamsSphereEnv((K3D_tt_LightSphereEnv_*)l->p14);
        if (other != 0) self->CheckParamsSphereEnv((K3D_tt_LightSphereEnv_*)LP(other, 0x14));
        break;
    case 9:
        self->CheckParamsSunLight((K3D_tt_LightSun_*)l->p14);
        if (other != 0) self->CheckParamsSunLight((K3D_tt_LightSun_*)LP(other, 0x14));
        break;
    case 10:
        self->CheckParamsDepthDarkLight((K3D_tt_LightDepthDark_*)l->p14);
        if (other != 0) {
            self->CheckParamsDepthDarkLight((K3D_tt_LightDepthDark_*)LP(other, 0x14));
            *(unsigned long*)LP(other, 0x14) = *(unsigned long*)l->p14;
        }
        break;
    case 11:
        self->CheckParamsModifierLight((K3D_tt_LightModifier_*)l->p14);
        if (other != 0) {
            self->CheckParamsModifierLight((K3D_tt_LightModifier_*)LP(other, 0x14));
            *(unsigned long*)LP(other, 0x14) = *(unsigned long*)l->p14;
        }
        break;
    default:
        break;
    }
}

// ---- BV pool allocation inlined by UpdateBV (TOOdynpool<T>::po_Alloc): first page with a free item, otherwise a
// new page (header 0x10 + alignment pad + n items, free list 0,1,..,n-1,-1) is pushed on the page vector.
// The original inlines these value-returning helpers with branches, which needs always_inline here.
#define BV_INLINE inline __attribute__((always_inline))
// (No nested inline calls inside: CodeWarrior does not inline calls made inside an always_inline function
// that has branches. The pool's resize function comes in as a pointer and becomes a direct call.)
template <class T> BV_INLINE void* BVPoolAlloc(BVPool_* pool, unsigned long stride, long (*grow)(void*, unsigned long)) {
    unsigned long i;
    for (i = 0; i < pool->count; i++) {
        void* item = ((typename TOOdynpool<T>::PoolHeader*)pool->data[i])->po_AllocItem();
        if (item != 0) {
            return item;
        }
    }
    unsigned long align = pool->align;
    unsigned long rem = 0x10 % align;
    unsigned long pad = (rem != 0) ? align - rem : 0;
    unsigned long hdr = pad + 0x10;
    unsigned long bytes = hdr + pool->n * stride;
    char* page = (char*)fn_800401B0(lbl_804A807C, bytes, align, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
    if (page != 0) {
        // PoolHeader(n, items) constructed in place (placement new tests the page for 0)
        BVPage* ph = (BVPage*)page;
        unsigned long n = pool->n;
        char* mem = page + hdr;
        ph->freeHead = 0;
        ph->n = n;
        ph->used = 0;
        if (mem != 0) {
            ph->items = mem;
        } else {
            ph->items = (char*)(ph + 1);
        }
        unsigned long k;
        char* it = ph->items;
        for (k = 0; k < n - 1; k++) {
            *(unsigned long*)it = k + 1;
            it += stride;
        }
        *(long*)it = -1;
    }
    long ok;
    if (pool->data == 0 || pool->count == pool->max) {
        unsigned long mx = pool->max;
        unsigned long nc = ((mx * 3) >> 1) + 4;
        if (nc > mx * 2) {
            nc = mx * 2;
        }
        if (nc < 4) {
            nc = 4;
        }
        ok = grow(pool, nc);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pool->data[pool->count] = page;
        unsigned long c = pool->count + 1;
        if (c > pool->max) {
            grow(pool, c);
        }
        pool->count = c;
    }
    unsigned long last = pool->count - 1;
    return ((typename TOOdynpool<T>::PoolHeader*)pool->data[last])->po_AllocItem();
}

// Same allocation as BVPoolAlloc, compiled as a standalone function (the pool's own operator new, fn_800B8378 and
// fn_800B8548): the locals are declared up front in the allocator's colouring order (align, i, c, bytes, hdr, mem, it).
template <class T> BV_INLINE void* BVPoolAllocS(BVPool_* pool, unsigned long stride, long (*grow)(void*, unsigned long)) {
    unsigned long align;
    unsigned long i;
    unsigned long c;
    unsigned long bytes;
    unsigned long hdr;
    char* mem;
    char* it;
    for (i = 0; i < pool->count; i++) {
        void* item = ((typename TOOdynpool<T>::PoolHeader*)pool->data[i])->po_AllocItem();
        if (item != 0) {
            return item;
        }
    }
    align = pool->align;
    unsigned long rem = 0x10 % align;
    unsigned long pad = (rem != 0) ? align - rem : 0;
    hdr = pad + 0x10;
    bytes = hdr + pool->n * stride;
    char* page = (char*)fn_800401B0(lbl_804A807C, bytes, align, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
    if (page != 0) {
        BVPage* ph = (BVPage*)page;
        unsigned long n = pool->n;
        mem = page + hdr;
        ph->freeHead = 0;
        ph->n = n;
        ph->used = 0;
        if (mem != 0) {
            ph->items = mem;
        } else {
            ph->items = (char*)(ph + 1);
        }
        unsigned long k;
        it = ph->items;
        for (k = 0; k < n - 1; k++) {
            *(unsigned long*)it = k + 1;
            it += stride;
        }
        *(long*)it = -1;
    }
    long ok;
    if (pool->data == 0 || pool->count == pool->max) {
        unsigned long mx = pool->max;
        unsigned long nc = ((mx * 3) >> 1) + 4;
        if (nc > mx * 2) {
            nc = mx * 2;
        }
        if (nc < 4) {
            nc = 4;
        }
        ok = grow(pool, nc);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pool->data[pool->count] = page;
        c = pool->count + 1;
        if (c > pool->max) {
            grow(pool, c);
        }
        pool->count = c;
    }
    unsigned long last = pool->count - 1;
    return ((typename TOOdynpool<T>::PoolHeader*)pool->data[last])->po_AllocItem();
}

// Bounding volumes: kind word +0x00 (0 sphere, 1 OOBox, 3 pyramid, 4 infinite), vptr +0x04, references +0x0C.
// CodeWarrior puts the vptr after the first data member, as here. Slot +0x10 takes a MTH_tt_Box.
class BV_BoundingVolume {
public:
    unsigned long type;           // 0x00
    virtual void vf0();
    virtual void vf1();
    virtual void SetBox(MTH_tt_Box* box);          // +0x10
    virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void GetOOBox(MTH_tt_Box* box);        // +0x34
    virtual void vf12(); virtual void vf13();
    virtual void GetAABox(void* matrix, MTH_tt_Box* box);   // +0x40
    char pad8[4];
    unsigned long refs;           // 0x0C
};
class BV_Sphere : public BV_BoundingVolume {
public:
    char pad10[0x10];
    BV_Sphere();
    static void* operator new(unsigned long size) { return fn_800B8548(size); }
    void Build(const MTH_tt_Vector3& c, float r);
};
class BV_OOBox : public BV_BoundingVolume {
public:
    char pad10[0x18];
    BV_OOBox();
    static void* operator new(unsigned long size) { return fn_800B8378(size); }
    void Build(const MTH_tt_Vector3& a, const MTH_tt_Vector3& b);
};
class BV_Pyramid : public BV_BoundingVolume {
public:
    char pad10[0xC];
    BV_Pyramid();
    static void* operator new(unsigned long) { return BVPoolAlloc<BV_Pyramid>(lbl_8054DB50, 0x1C, fn_80019304); }
    void Build(float a, float b);
};
class BV_Infinite : public BV_BoundingVolume {
public:
    BV_Infinite();
    static void* operator new(unsigned long) { return BVPoolAlloc<BV_Infinite>(lbl_8054DB40, 0x10, fn_8001707C); }
};

// Kind 10 reads its block through a ternary on kind == 11 (both arms load +0xF0; the member access keeps the
// compiler from merging them, as in the original).
struct LIG_ModWrap_ { char dd[0x40]; };
struct LIG_ {
    char pad0[0x20];
    K3D_GraphicInstance inst;     // 0x20
    BV_BoundingVolume* bv;        // 0x24
    char pad28[0xD8 - 0x28];
    unsigned char kind;           // 0xD8
    char padD9[0xF0 - 0xD9];
    char* params;                 // 0xF0
};

// Reuse the current volume when its kind word matches, otherwise install a new one (SetBV takes a reference).
#define LIG_M_GetBV(T, bvar, self, typ)                                    \
    bvar = (T*)(self)->bv;                                                  \
    if (bvar == 0 || bvar->type != (typ)) {                                 \
        bvar = new T;                                                       \
        (self)->inst.K3D_GraphicInstance::SetBV(bvar);                       \
        bvar->refs--;                                                       \
    }

#define MTH_M_VecSetZero(v) { register MTH_tt_Vector3* _v = (v); register float _z = 0.0f; _v->z = _z;     \
    asm { ps_merge00 _z, _z, _z; psq_st _z, 0(_v), 0, 0 } }

// ---- 0x800B7A34: void LIG::UpdateBV() (fn_800B7A34): rebuilds the bounding volume for the light kind.
// Kinds 1 and 8 keep the volume; 2/13 infinite; 4 pyramid; 0/3/12/7 sphere of radius +0x1C around the origin;
// 10/11 sphere (+0x10) or OOBox; 5/6/9 an OOBox from a box built from the parameter block (virtual slot +0x10).
// Case bodies are in the asm's block order (jump table); the identical sphere cases are separate bodies.
// NONMATCHING: 98.5% logic verified block by block, callee-saved register colouring differs (self r29 vs r28)
extern "C" void fn_800B7A34(LIG_* self) {
    MTH_tt_Box box;
    char* sub;
    unsigned char kind = self->kind;
    switch (kind) {
    case 9: {
        sub = self->params;
        BV_OOBox* bv;
        box.hi = *(MTH_tt_Vector3*)(sub + 0x14);
        box.lo = *(MTH_tt_Vector3*)(sub + 0x08);
        MTH_M_VecSetZero(&box.center);
        LIG_M_GetBV(BV_OOBox, bv, self, 1);
        bv->SetBox(&box);
        break;
    }
    case 2:
    case 13: {
        BV_Infinite* bv = (BV_Infinite*)self->bv;
        if (bv != 0 && bv->type == 4) {
            break;
        }
        bv = new BV_Infinite;
        self->inst.K3D_GraphicInstance::SetBV(bv);
        bv->refs--;
        break;
    }
    case 4: {
        BV_Pyramid* bv;
        bv = (BV_Pyramid*)self->bv;
        sub = self->params;
        if (bv == 0 || bv->type != 3) {
            bv = new BV_Pyramid;
            self->inst.K3D_GraphicInstance::SetBV(bv);
            bv->refs--;
        }
        bv->Build(*(float*)(sub + 0x1C), *(float*)(sub + 0x24));
        break;
    }
    case 0: {
        sub = self->params;
        BV_Sphere* bv;
        fn_8001594C(&box.center);
        LIG_M_GetBV(BV_Sphere, bv, self, 0);
        bv->Build(box.center, *(float*)(sub + 0x1C));
        break;
    }
    case 3:
    case 12: {
        sub = self->params;
        BV_Sphere* bv;
        fn_8001594C(&box.center);
        LIG_M_GetBV(BV_Sphere, bv, self, 0);
        bv->Build(box.center, *(float*)(sub + 0x1C));
        break;
    }
    case 7: {
        sub = self->params;
        BV_Sphere* bv;
        fn_8001594C(&box.center);
        LIG_M_GetBV(BV_Sphere, bv, self, 0);
        bv->Build(box.center, *(float*)(sub + 0x1C));
        break;
    }
    case 11: {
        sub = self->params;
        if (*(unsigned long*)sub == 0) {
            BV_Sphere* bv;
            fn_8001594C(&box.center);
            LIG_M_GetBV(BV_Sphere, bv, self, 0);
            bv->Build(box.center, *(float*)(sub + 0x10));
        } else {
            BV_OOBox* bv;
            LIG_M_GetBV(BV_OOBox, bv, self, 1);
            bv->Build(*(MTH_tt_Vector3*)(sub + 0x30), *(MTH_tt_Vector3*)(sub + 0x3C));
        }
        break;
    }
    case 10: {
        sub = (kind == 11) ? ((LIG_ModWrap_*)self->params)->dd : self->params;
        if (*(unsigned long*)sub == 0) {
            BV_Sphere* bv;
            fn_8001594C(&box.center);
            LIG_M_GetBV(BV_Sphere, bv, self, 0);
            bv->Build(box.center, *(float*)(sub + 0x10));
        } else {
            BV_OOBox* bv;
            LIG_M_GetBV(BV_OOBox, bv, self, 1);
            bv->Build(*(MTH_tt_Vector3*)(sub + 0x20), *(MTH_tt_Vector3*)(sub + 0x2C));
        }
        break;
    }
    case 5: {
        sub = self->params;
        BV_OOBox* bv;
        box.center.x = 0.0f;
        box.center.y = *(float*)(sub + 0x10);
        box.center.z = 0.0f;
        {
            register MTH_tt_Vector3* _c = &box.center;
            register MTH_tt_Vector3* _h = &box.hi;
            register MTH_tt_Vector3* _l = &box.lo;
            register char* _e = sub + 0x0C;
            register float cxy, cz, t;
            asm {
                psq_l cxy, 0(_c), 0, 0
                psq_l cz, 8(_c), 1, 0
                psq_l t, 0(_e), 0, 0
                ps_add t, cxy, t
                psq_st t, 0(_h), 0, 0
                psq_l t, 8(_e), 1, 0
                ps_add t, cz, t
                psq_st t, 8(_h), 1, 0
                psq_l t, 0(_e), 0, 0
                ps_sub t, cxy, t
                psq_st t, 0(_l), 0, 0
                psq_l t, 8(_e), 1, 0
                ps_sub t, cz, t
                psq_st t, 8(_l), 1, 0
            }
        }
        LIG_M_GetBV(BV_OOBox, bv, self, 1);
        bv->SetBox(&box);
        break;
    }
    case 6: {
        sub = self->params;
        BV_OOBox* bv;
        {
            register MTH_tt_Vector3* _h = &box.hi;
            register MTH_tt_Vector3* _l = &box.lo;
            register char* _e = sub + 0x0C;
            register float xy, n;
            asm {
                psq_l xy, 0(_e), 0, 0
                psq_st xy, 0(_h), 0, 0
                ps_neg n, xy
                psq_l xy, 8(_e), 1, 0
                psq_st xy, 8(_h), 1, 0
                psq_st n, 0(_l), 0, 0
            }
            box.lo.z = -box.hi.z;
        }
        LIG_M_GetBV(BV_OOBox, bv, self, 1);
        bv->SetBox(&box);
        break;
    }
    default:
        break;
    }
}

// ---- 0x800B8378: BV_OOBox pool allocation (raw item; the caller runs the constructor). Size argument unused.
extern "C" void* fn_800B8378(unsigned long size) {
    return BVPoolAllocS<BV_OOBox>(lbl_8054DB48, 0x28, fn_800179D0);
}

// ---- 0x800B8548: BV_Sphere pool allocation (raw item; the caller runs the constructor). Size argument unused.
extern "C" void* fn_800B8548(unsigned long size) {
    return BVPoolAllocS<BV_Sphere>(lbl_8054DB58, 0x20, fn_8001AD70);
}

// Vtable of the light (vptr at +0): slot +0x5C (index 21) is the refresh called by UpdateRenderState.
class LIGVirt_ {
public:
    virtual ~LIGVirt_();         // +0x08 (deleting destructor)
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void Refresh();     // +0x5C
};

// ---- 0x800B8718: void LIG::UpdateRenderState(): visibility registration (the argument is unused).
extern "C" void fn_800B8718(void* self_) {
    LIG* self = (LIG*)self_;
    unsigned long on = 0;
    if ((LW(LP(self, 0x18), 0x18) & 0x1000) != 0 && (LW(self, 0x04) & 0x8) != 0 && (LW(self, 0xDC) & 1) != 0) {
        on = 1;
    }
    ((LIGVirt_*)self)->Refresh();
    if (LB(self, 0xD9) != 0) {
        on = 0;
    }
    if (on != 0) {
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)((char*)self + 0x20),
                                                        (const unsigned short*)((char*)LP(self, 0x18) + 0x64),
                                                        (unsigned short)LB(LP(self, 0x18), 0x74));
    } else {
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)((char*)self + 0x20), 0, 0);
    }
}

// ---- 0x800B87E4: BV_BoundingVolume* LIG::po_UpdateBVChange(BV_BoundingVolume*): returns the new bounding volume.
// K3D_GraphicInstance::SetBV is virtual (slot +0x0C): called through a pointer here (vtable call), directly on the member
// object elsewhere (qualified call).
BV_BoundingVolume* LIG::po_UpdateBVChange(BV_BoundingVolume* bv) {
    fn_800B7A34((LIG_*)this);
    ((K3D_GraphicInstance*)((char*)this + 0x20))->SetBV(bv);
    return (BV_BoundingVolume*)LP(this, 0x24);
}

// ---- 0x800B8830: void LIG::UpdateDisplayMatrix() (fn_800B8830): copies the owner's matrix and fixes the flags.
// The 64-byte move from +0x88 to +0x48 is eight paired-single pairs (psq_l all first, then psq_st) in an asm block.
extern "C" void fn_800B8830(void* self_) {
    LIG* self = (LIG*)self_;
    void* owner = LP(self, 0x18);
    if ((LW(owner, 0x18) & 0x08000000) != 0) {
        fn_801109FC(owner, 1, 1);
    }
    memcpy((char*)self + 0x48, LP(owner, 0x0), 0x90);
    LW(self, 0xD4) &= ~1ul;
    register char* _s = (char*)self;
    asm {
        psq_l f7, 0x88(_s), 0, 0
        psq_l f6, 0x90(_s), 0, 0
        psq_l f5, 0x98(_s), 0, 0
        psq_l f4, 0xa0(_s), 0, 0
        psq_l f3, 0xa8(_s), 0, 0
        psq_l f2, 0xb0(_s), 0, 0
        psq_l f1, 0xb8(_s), 0, 0
        psq_l f0, 0xc0(_s), 0, 0
        psq_st f7, 0x48(_s), 0, 0
        psq_st f6, 0x50(_s), 0, 0
        psq_st f5, 0x58(_s), 0, 0
        psq_st f4, 0x60(_s), 0, 0
        psq_st f3, 0x68(_s), 0, 0
        psq_st f2, 0x70(_s), 0, 0
        psq_st f1, 0x78(_s), 0, 0
        psq_st f0, 0x80(_s), 0, 0
    }
    LW(self, 0x28) |= 0x1000;
}

// ---- 0x800B88EC: long LIG::b_GetOOBox(MTH_tt_Box*)
long LIG::b_GetOOBox(MTH_tt_Box* box) {
    void* bv = LP(this, 0x24);
    if (bv == 0) {
        return 0;
    }
    ((BV_BoundingVolume*)bv)->GetOOBox(box);
    return 1;
}

// ---- 0x800B8930: long LIG::b_GetAABox(MTH_tt_Box*, unsigned long)
long LIG::b_GetAABox(MTH_tt_Box* box, unsigned long ul) {
    if (ul != 0) {
        return 0;
    }
    void* bv = LP(this, 0x24);
    if (bv == 0) {
        return 0;
    }
    ((BV_BoundingVolume*)bv)->GetAABox((char*)this + 0x48, box);
    return 1;
}

// ---- 0x800B8990: void LIG::UpdateVIIIfLightModifierBoundedToOBJ(): links the modifiers of the owner to this instance.
// NONMATCHING: 98.7% logic verified, the original has one extra `b` after the type test (beq BODY; b END)
void LIG::UpdateVIIIfLightModifierBoundedToOBJ() {
    if (LB(this, 0xD8) == 0x0B) {
        if (LW(LP(this, 0xF0), 0) == 0x64) {
            unsigned long idx1 = ((OBJ*)LP(this, 0x18))->u32_ModifierFindByType(3, 0xFFFFFFFF);
            while ((long)idx1 != -1) {
                void* m = ((OBJ*)LP(this, 0x18))->po_ModifierGetAt(idx1);
                *(void**)((char*)m + 0x194) = (char*)this + 0x20;
                idx1 = ((OBJ*)LP(this, 0x18))->u32_ModifierFindByType(3, idx1);
            }
            unsigned long idx2 = ((OBJ*)LP(this, 0x18))->u32_ModifierFindByType(4, 0xFFFFFFFF);
            while ((long)idx2 != -1) {
                void* m = ((OBJ*)LP(this, 0x18))->po_ModifierGetAt(idx2);
                for (unsigned long i = 0; i < LW(m, 0x30); i++) {
                    void* p = *(void**)((char*)LP(m, 0x24) + i * LW(m, 0x28));
                    if (p != 0) {
                        OBJ* po = (OBJ*)p;
                        unsigned long j = po->u32_ModifierFindByType(3, 0xFFFFFFFF);
                        while (j != 0xFFFFFFFF) {
                            void* q = *(void**)((char*)LP(p, 0x2C) + j * LW(p, 0x30));
                            *(void**)((char*)q + 0x194) = (char*)this + 0x20;
                            j = po->u32_ModifierFindByType(3, j);
                        }
                    }
                }
                idx2 = ((OBJ*)LP(this, 0x18))->u32_ModifierFindByType(4, idx2);
            }
        }
    }
}

// ---- 0x800B8AE0: void* OBJ::po_ModifierGetAt(unsigned long): element i of the modifier array (stride at +0x30).
void* OBJ::po_ModifierGetAt(unsigned long i) {
    return *(void**)((char*)LP(this, 0x2C) + i * LW(this, 0x30));
}

// ---- 0x800B8AF4: static LIG* LIG::p_Callback_LoadLIG(LOA_tt_Ref*): resource load callback. Returns the new LIG, or 0.
LIG* LIG::p_Callback_LoadLIG(LOA_tt_Ref* loa) {
    LIG* inst;
    unsigned long tmp;
    long total = fn_8003101C(lbl_8054DD80, loa, &tmp, 0, 0, -1);
    if (total == 0) {
        return 0;
    }
    inst = LIG::spo_GetNewLIGInstance(loa->obj, 0);
    long h = fn_801216E8(inst, total, loa->size);
    if (h == 0) {
        delete (LIGVirt_*)inst;
        return 0;
    }
    fn_8026BB98((char*)inst + 0xD8, h);
    fn_801217E8(inst, loa->size);
    return inst;
}

// ---- 0x800B8BB4: long LIG::Load(OBJ*, unsigned long, void**): queues the load with the callback above.
long LIG::Load(OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, &LIG::p_Callback_LoadLIG, obj, 0);
    return 1;
}

// ---- 0x800B8BF4: void LIG::AfterLoading(): merges the flags, then rebuilds the parameters, bounding volume and modifiers.
void LIG::AfterLoading() {
    char* d8 = (char*)this + 0xD8;
    unsigned long a = LW(this, 0x30);
    unsigned long b = *(unsigned long*)(d8 + 0x20);
    LW(this, 0x30) = a | b;
    fn_8026B814(d8);
    fn_800B7884(this);
    fn_800B7A34((LIG_*)this);
    UpdateVIIIfLightModifierBoundedToOBJ();
}
