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
#define BVVT(p) (*(void***)((char*)(void*)(p) + 4))        // BV vptr at +4

struct OBJ {
    void* po_ModifierGetAt(unsigned long i);
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long start);
};
struct MDF;
struct LIG;
struct LOA_tt_Ref { char pad0[4]; unsigned long size; OBJ* obj; };      // +4 size, +8 OBJ*
struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24
struct BV_BoundingVolume;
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
    void SetBV(BV_BoundingVolume* bv);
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
extern "C" void* __ct__8BV_OOBoxFv(void* self);
extern "C" void* __ct__9BV_SphereFv(void* self);
extern "C" void* __ct__10BV_PyramidFv(void* self);
extern "C" void* __ct__11BV_InfiniteFv(void* self);
extern "C" void* fn_800B8378(unsigned long size);
extern "C" void* fn_800B8548(unsigned long size);
extern "C" void fn_800B7884(void* self);
extern "C" void fn_800B7A34(void* self);
extern "C" void fn_8026B814(void* p);
extern "C" void fn_8026BB98(void* p, long handle);
extern "C" void fn_801109FC(void* obj, long a, long b);
extern "C" long fn_801216E8(void* gbv, long handle, unsigned long size);
extern "C" void fn_801217E8(void* gbv, unsigned long size);
extern "C" long fn_8003101C(void* res, LOA_tt_Ref* ref, unsigned long* out, unsigned long a, unsigned long b, long c);
extern "C" void fn_800312A4(unsigned long, void**, LIG* (*cb)(LOA_tt_Ref*), OBJ*, long);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

struct BV_Sphere { void Build(const MTH_tt_Vector3& c, float r); };
struct BV_Pyramid { void Build(float a, float b); };
struct BV_OOBox { void Build(const MTH_tt_Vector3& a, const MTH_tt_Vector3& b); };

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
    LIG* spo_GetNewLIGInstance(OBJ* obj, MDF* mdf);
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
// Flag bit 0x4 at +0x6D. The flagged path runs as paired-single lanes (ps_sub + ps_sel = max or min per lane),
// written as one asm block with the target's registers.
// NONMATCHING: 86% logic verified (all paths follow the asm), scalar register allocation and the paired-single
// scheduling differ
void LIG::CheckParamsModifierLight(K3D_tt_LightModifier_* p) {
    float* f = (float*)p;
    unsigned long* w = (unsigned long*)p;
    unsigned char* b = (unsigned char*)p;
    if (w[0] == 0) {
        if ((b[0x6d] & 4) != 0) {
            float c = f[4];
            float a = f[8];
            a = (float)__fsel(a, a, 0.0);
            f[8] = a;
            f[4] = (float)__fsel(a - c, a, c);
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
        asm {
            psq_l f5, 0x3c(_p), 0, 0
            psq_l f4, 0x60(_p), 0, 0
            psq_l f2, 0x44(_p), 1, 0
            psq_l f1, 0x68(_p), 1, 0
            ps_sub f3, f5, f4
            psq_l f8, 0x30(_p), 0, 0
            ps_sub f0, f2, f1
            psq_l f7, 0x54(_p), 0, 0
            ps_sel f3, f3, f5, f4
            psq_l f5, 0x38(_p), 1, 0
            ps_sub f6, f8, f7
            psq_l f4, 0x5c(_p), 1, 0
            ps_sel f0, f0, f2, f1
            psq_st f3, 0x3c(_p), 0, 0
            ps_sub f1, f5, f4
            ps_sel f6, f6, f7, f8
            psq_st f0, 0x44(_p), 1, 0
            ps_sel f1, f1, f4, f5
            psq_st f6, 0x30(_p), 0, 0
            psq_st f1, 0x38(_p), 1, 0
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
// The other light (+0xF4), when set, gets the same clamp on its block (+0x14); kinds 10 and 11 copy one word
// from this block into the other light's block afterwards.
// NONMATCHING: 94.5% logic verified, jump table and block order follow the asm, scheduling differs
extern "C" void fn_800B7884(void* self_) {
    void* sub;
    void* other;
    LIG* self = (LIG*)self_;
    unsigned char kind = LB(self, 0xD8);
    other = LP(self, 0xF4);
    switch (kind) {
    case 0:
        sub = LP(self, 0xF0);
        self->CheckParamsOmniRT((K3D_tt_LightOmni_*)sub);
        if (other != 0) self->CheckParamsOmniRT((K3D_tt_LightOmni_*)LP(other, 0x14));
        break;
    case 3:
        sub = LP(self, 0xF0);
        self->CheckParamsDirectAttenuate((K3D_tt_LightDirectAttenuate_*)sub);
        if (other != 0) self->CheckParamsDirectAttenuate((K3D_tt_LightDirectAttenuate_*)LP(other, 0x14));
        break;
    case 12:
        sub = LP(self, 0xF0);
        self->CheckParamsMultiDirectAttenuate((K3D_tt_LightMultiDirectAttenuate*)sub);
        if (other != 0) self->CheckParamsMultiDirectAttenuate((K3D_tt_LightMultiDirectAttenuate*)LP(other, 0x14));
        break;
    case 4:
        sub = LP(self, 0xF0);
        self->CheckParamsSpot((K3D_tt_LightSpot_*)sub);
        if (other != 0) self->CheckParamsSpot((K3D_tt_LightSpot_*)LP(other, 0x14));
        break;
    case 5:
        sub = LP(self, 0xF0);
        self->CheckParamsBoxDir((K3D_tt_LightBoxDir_*)sub);
        if (other != 0) self->CheckParamsBoxDir((K3D_tt_LightBoxDir_*)LP(other, 0x14));
        break;
    case 6:
        sub = LP(self, 0xF0);
        self->CheckParamsBoxEnv((K3D_tt_LightBoxEnv_*)sub);
        if (other != 0) self->CheckParamsBoxEnv((K3D_tt_LightBoxEnv_*)LP(other, 0x14));
        break;
    case 7:
        sub = LP(self, 0xF0);
        self->CheckParamsSphereEnv((K3D_tt_LightSphereEnv_*)sub);
        if (other != 0) self->CheckParamsSphereEnv((K3D_tt_LightSphereEnv_*)LP(other, 0x14));
        break;
    case 9:
        sub = LP(self, 0xF0);
        self->CheckParamsSunLight((K3D_tt_LightSun_*)sub);
        if (other != 0) self->CheckParamsSunLight((K3D_tt_LightSun_*)LP(other, 0x14));
        break;
    case 10:
        sub = LP(self, 0xF0);
        self->CheckParamsDepthDarkLight((K3D_tt_LightDepthDark_*)sub);
        if (other != 0) {
            self->CheckParamsDepthDarkLight((K3D_tt_LightDepthDark_*)LP(other, 0x14));
            *(unsigned long*)LP(other, 0x14) = *(unsigned long*)sub;
        }
        break;
    case 11:
        sub = LP(self, 0xF0);
        self->CheckParamsModifierLight((K3D_tt_LightModifier_*)sub);
        if (other != 0) {
            self->CheckParamsModifierLight((K3D_tt_LightModifier_*)LP(other, 0x14));
            *(unsigned long*)LP(other, 0x14) = *(unsigned long*)sub;
        }
        break;
    default:
        break;
    }
}

// ---- BV helpers used by UpdateBV. Each reuses the current bounding volume when its kind word matches, otherwise
// takes a new one, installs it in the instance (SetBV) and drops one reference (refs at +0x0C).
// Raw item of the Pyramid pool (the caller runs the constructor). Same page logic as fn_800B8378.
static void* BVRawPyramid() {
    BVPool_* pool = lbl_8054DB50;
    for (unsigned long i = 0; i < pool->count; i++) {
        void* item = ((TOOdynpool<BV_Pyramid>::PoolHeader*)pool->data[i])->po_AllocItem();
        if (item != 0) {
            return item;
        }
    }
    unsigned long align = pool->align;
    unsigned long rem = 0x10 % align;
    unsigned long pad = (rem != 0) ? align - rem : 0;
    unsigned long hdr = pad + 0x10;
    unsigned long bytes = hdr + pool->n * 28;
    char* page = (char*)fn_800401B0(lbl_804A807C, bytes, align, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
    if (page != 0) {
        BVPage* ph = (BVPage*)page;
        ph->freeHead = 0;
        ph->n = pool->n;
        ph->used = 0;
        char* items = page + hdr;
        ph->items = (items != 0) ? items : page + 0x10;
        char* it = ph->items;
        unsigned long cnt = pool->n - 1;
        for (unsigned long k = 0; k < cnt; k++) {
            *(unsigned long*)it = k + 1;
            it += 28;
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
        ok = fn_80019304(pool, nc);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pool->data[pool->count] = page;
        unsigned long c = pool->count + 1;
        if (c > pool->max) {
            fn_80019304(pool, c);
        }
        pool->count = c;
    }
    return ((TOOdynpool<BV_Pyramid>::PoolHeader*)pool->data[pool->count - 1])->po_AllocItem();
}

// Raw item of the Infinite pool (the caller runs the constructor). Same page logic as fn_800B8378.
static void* BVRawInfinite() {
    BVPool_* pool = lbl_8054DB40;
    for (unsigned long i = 0; i < pool->count; i++) {
        void* item = ((TOOdynpool<BV_Infinite>::PoolHeader*)pool->data[i])->po_AllocItem();
        if (item != 0) {
            return item;
        }
    }
    unsigned long align = pool->align;
    unsigned long rem = 0x10 % align;
    unsigned long pad = (rem != 0) ? align - rem : 0;
    unsigned long hdr = pad + 0x10;
    unsigned long bytes = hdr + pool->n * 16;
    char* page = (char*)fn_800401B0(lbl_804A807C, bytes, align, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
    if (page != 0) {
        BVPage* ph = (BVPage*)page;
        ph->freeHead = 0;
        ph->n = pool->n;
        ph->used = 0;
        char* items = page + hdr;
        ph->items = (items != 0) ? items : page + 0x10;
        char* it = ph->items;
        unsigned long cnt = pool->n - 1;
        for (unsigned long k = 0; k < cnt; k++) {
            *(unsigned long*)it = k + 1;
            it += 16;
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
        ok = fn_8001707C(pool, nc);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pool->data[pool->count] = page;
        unsigned long c = pool->count + 1;
        if (c > pool->max) {
            fn_8001707C(pool, c);
        }
        pool->count = c;
    }
    return ((TOOdynpool<BV_Infinite>::PoolHeader*)pool->data[pool->count - 1])->po_AllocItem();
}

static void* BVInstall(LIG* self, void* nb) {
    K3D_GraphicInstance* inst = (K3D_GraphicInstance*)((char*)self + 0x20);
    inst->SetBV((BV_BoundingVolume*)nb);
    LW(nb, 0x0C) = LW(nb, 0x0C) - 1;
    return nb;
}

static void* BVGetSphere(LIG* self) {
    void* bv = LP(self, 0x24);
    if (bv != 0 && LW(bv, 0) == 0) {
        return bv;
    }
    void* nb = fn_800B8548(0x20);
    if (nb != 0) {
        nb = __ct__9BV_SphereFv(nb);
    }
    return BVInstall(self, nb);
}

static void* BVGetOOBox(LIG* self) {
    void* bv = LP(self, 0x24);
    if (bv != 0 && LW(bv, 0) == 1) {
        return bv;
    }
    void* nb = fn_800B8378(0x28);
    if (nb != 0) {
        nb = __ct__8BV_OOBoxFv(nb);
    }
    return BVInstall(self, nb);
}

static void* BVGetPyramid(LIG* self) {
    void* bv = LP(self, 0x24);
    if (bv != 0 && LW(bv, 0) == 3) {
        return bv;
    }
    void* nb = BVRawPyramid();
    if (nb != 0) {
        nb = __ct__10BV_PyramidFv(nb);
    }
    return BVInstall(self, nb);
}

static void* BVGetInfinite(LIG* self) {
    void* nb = BVRawInfinite();
    if (nb != 0) {
        nb = __ct__11BV_InfiniteFv(nb);
    }
    return BVInstall(self, nb);
}

// ---- Sphere center/radius path shared by kinds 0, 3, 7, 10 and 11 (the asm repeats it per kind).
static void UpdateSphere(LIG* self, void* sub, float radius) {
    MTH_tt_Vector3 center;
    fn_8001594C(&center);
    void* bv = BVGetSphere(self);
    ((BV_Sphere*)bv)->Build(center, radius);
}

// ---- 0x800B7A34: void LIG::UpdateBV() (fn_800B7A34): rebuilds the bounding volume for the light kind.
// Kinds 1 and 8 keep the volume. The OOBox kinds (5, 6, 9, 10, 11) build a box from the parameter block and call
// the volume's virtual slot 4 with it.
// NONMATCHING: 13.8% logic verified (13 kinds, block order follows the jump table); the asm inlines the pool
// loops of the Infinite and Pyramid pools and calls __as__ for the vector copies, here they are helper calls and
// plain struct copies
extern "C" void fn_800B7A34(void* self_) {
    LIG* self = (LIG*)self_;
    unsigned char kind = LB(self, 0xD8);
    switch (kind) {
    case 9: {
        void* sub = LP(self, 0xF0);
        MTH_tt_Box box;
        box.center.x = 0.0f;
        box.center.y = 0.0f;
        box.center.z = 0.0f;
        box.lo = *(MTH_tt_Vector3*)((char*)sub + 0x08);
        box.hi = *(MTH_tt_Vector3*)((char*)sub + 0x14);
        void* bv = BVGetOOBox(self);
        ((void (*)(void*, void*))BVVT(bv)[4])(bv, &box);
        break;
    }
    case 2:
    case 13: {
        void* bv = LP(self, 0x24);
        if (bv != 0 && LW(bv, 0) == 4) {
            break;
        }
        BVGetInfinite(self);
        break;
    }
    case 4: {
        void* sub = LP(self, 0xF0);
        void* bv = BVGetPyramid(self);
        ((BV_Pyramid*)bv)->Build(LF(sub, 0x1C), LF(sub, 0x24));
        break;
    }
    case 0:
    case 3:
    case 12:
    case 7: {
        void* sub = LP(self, 0xF0);
        UpdateSphere(self, sub, LF(sub, 0x1C));
        break;
    }
    case 11: {
        void* sub = LP(self, 0xF0);
        if (LW(sub, 0) == 0) {
            UpdateSphere(self, sub, LF(sub, 0x10));
        } else {
            void* bv = BVGetOOBox(self);
            ((BV_OOBox*)bv)->Build(*(MTH_tt_Vector3*)((char*)sub + 0x30), *(MTH_tt_Vector3*)((char*)sub + 0x3C));
        }
        break;
    }
    case 10: {
        void* sub = LP(self, 0xF0);
        if (LW(sub, 0) == 0) {
            UpdateSphere(self, sub, LF(sub, 0x10));
        } else {
            void* bv = BVGetOOBox(self);
            ((BV_OOBox*)bv)->Build(*(MTH_tt_Vector3*)((char*)sub + 0x20), *(MTH_tt_Vector3*)((char*)sub + 0x2C));
        }
        break;
    }
    case 5: {
        void* sub = LP(self, 0xF0);
        float c = 0.0f;
        float s3 = LF(sub, 0x0C), s4 = LF(sub, 0x10), s5 = LF(sub, 0x14);
        MTH_tt_Box box;
        box.center.x = c;
        box.center.y = s4;
        box.center.z = c;
        box.hi.x = c + s3;
        box.hi.y = s4 + s4;
        box.hi.z = c + s5;
        box.lo.x = c - s3;
        box.lo.y = s4 - s4;
        box.lo.z = c - s5;
        void* bv = BVGetOOBox(self);
        ((void (*)(void*, void*))BVVT(bv)[4])(bv, &box);
        break;
    }
    case 6: {
        void* sub = LP(self, 0xF0);
        float s3 = LF(sub, 0x0C), s4 = LF(sub, 0x10), s5 = LF(sub, 0x14);
        MTH_tt_Box box;
        box.hi.x = s3;
        box.hi.y = s4;
        box.hi.z = s5;
        box.lo.x = -s3;
        box.lo.y = -s4;
        box.lo.z = -s5;
        void* bv = BVGetOOBox(self);
        ((void (*)(void*, void*))BVVT(bv)[4])(bv, &box);
        break;
    }
    default:
        break;
    }
}

// ---- 0x800B8378: BV_OOBox pool allocation (raw item; the caller runs the constructor). Size argument unused.
// NONMATCHING: 90.6% logic verified, block layout and register allocation of the pool loop differ
extern "C" void* fn_800B8378(unsigned long size) {
    BVPool_* pool = lbl_8054DB48;
    for (unsigned long i = 0; i < pool->count; i++) {
        void* item = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[i])->po_AllocItem();
        if (item != 0) {
            return item;
        }
    }
    unsigned long align = pool->align;
    unsigned long rem = 0x10 % align;
    unsigned long pad = (rem != 0) ? align - rem : 0;
    unsigned long hdr = pad + 0x10;
    unsigned long bytes = hdr + pool->n * 0x28;
    char* page = (char*)fn_800401B0(lbl_804A807C, bytes, align, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
    if (page != 0) {
        BVPage* ph = (BVPage*)page;
        ph->freeHead = 0;
        ph->n = pool->n;
        ph->used = 0;
        char* items = page + hdr;
        ph->items = (items != 0) ? items : page + 0x10;
        char* it = ph->items;
        unsigned long cnt = pool->n - 1;
        for (unsigned long k = 0; k < cnt; k++) {
            *(unsigned long*)it = k + 1;
            it += 0x28;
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
        ok = fn_800179D0(pool, nc);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pool->data[pool->count] = page;
        unsigned long c = pool->count + 1;
        if (c > pool->max) {
            fn_800179D0(pool, c);
        }
        pool->count = c;
    }
    return ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[pool->count - 1])->po_AllocItem();
}

// ---- 0x800B8548: BV_Sphere pool allocation (raw item; the caller runs the constructor). Size argument unused.
// NONMATCHING: 90.6% logic verified, block layout and register allocation of the pool loop differ
extern "C" void* fn_800B8548(unsigned long size) {
    BVPool_* pool = lbl_8054DB58;
    for (unsigned long i = 0; i < pool->count; i++) {
        void* item = ((TOOdynpool<BV_Sphere>::PoolHeader*)pool->data[i])->po_AllocItem();
        if (item != 0) {
            return item;
        }
    }
    unsigned long align = pool->align;
    unsigned long rem = 0x10 % align;
    unsigned long pad = (rem != 0) ? align - rem : 0;
    unsigned long hdr = pad + 0x10;
    unsigned long bytes = hdr + pool->n * 0x20;
    char* page = (char*)fn_800401B0(lbl_804A807C, bytes, align, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
    if (page != 0) {
        BVPage* ph = (BVPage*)page;
        ph->freeHead = 0;
        ph->n = pool->n;
        ph->used = 0;
        char* items = page + hdr;
        ph->items = (items != 0) ? items : page + 0x10;
        char* it = ph->items;
        unsigned long cnt = pool->n - 1;
        for (unsigned long k = 0; k < cnt; k++) {
            *(unsigned long*)it = k + 1;
            it += 0x20;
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
        ok = fn_8001AD70(pool, nc);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pool->data[pool->count] = page;
        unsigned long c = pool->count + 1;
        if (c > pool->max) {
            fn_8001AD70(pool, c);
        }
        pool->count = c;
    }
    return ((TOOdynpool<BV_Sphere>::PoolHeader*)pool->data[pool->count - 1])->po_AllocItem();
}

// ---- 0x800B8718: void LIG::UpdateRenderState(): visibility registration (the argument is unused).
// NONMATCHING: 96.0% register allocation of the flag tests
extern "C" void fn_800B8718(void* self_) {
    LIG* self = (LIG*)self_;
    unsigned long on = 0;
    if ((LW(LP(self, 0x18), 0x18) & 0x1000) != 0 && (LW(self, 0x04) & 0x8) != 0 && (LW(self, 0xDC) & 1) != 0) {
        on = 1;
    }
    ((void (*)(void*))VT_OF(self)[23])(self);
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
// NONMATCHING: 99.5% register allocation of the call sequence
BV_BoundingVolume* LIG::po_UpdateBVChange(BV_BoundingVolume* bv) {
    fn_800B7A34(this);
    void* inst = (char*)this + 0x20;
    ((void (*)(void*, void*))VT_OF(inst)[3])(inst, bv);
    return (BV_BoundingVolume*)LP(this, 0x24);
}

// ---- 0x800B8830: void LIG::UpdateDisplayMatrix() (fn_800B8830): copies the owner's matrix and fixes the flags.
// The 64-byte move from +0x88 to +0x48 is eight paired-single pairs (psq_l all first, then psq_st) in an asm block.
// NONMATCHING: 86.8% logic verified, the flag stores are scheduled around the paired-single block differently
extern "C" void fn_800B8830(void* self_) {
    LIG* self = (LIG*)self_;
    void* owner = LP(self, 0x18);
    if ((LW(owner, 0x18) & 0x08000000) != 0) {
        fn_801109FC(owner, 1, 1);
    }
    memcpy((char*)self + 0x48, LP(owner, 0x0), 0x90);
    unsigned long fl = LW(self, 0x28) | 0x1000;
    unsigned long d0 = LW(self, 0xD4) & ~1ul;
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
    LW(self, 0xD4) = d0;
    LW(self, 0x28) = fl;
}

// NONMATCHING: 99.4% vtable load scheduling
long LIG::b_GetOOBox(MTH_tt_Box* box) {
    void* bv = LP(this, 0x24);
    if (bv == 0) {
        return 0;
    }
    ((void (*)(void*, void*))BVVT(bv)[13])(bv, box);
    return 1;
}

// ---- 0x800B8930: long LIG::b_GetAABox(MTH_tt_Box*, unsigned long)
// NONMATCHING: 99.2% vtable load scheduling
long LIG::b_GetAABox(MTH_tt_Box* box, unsigned long ul) {
    if (ul != 0) {
        return 0;
    }
    void* bv = LP(this, 0x24);
    if (bv == 0) {
        return 0;
    }
    ((void (*)(void*, void*, void*))BVVT(bv)[16])(bv, (char*)this + 0x48, box);
    return 1;
}

// ---- 0x800B8990: void LIG::UpdateVIIIfLightModifierBoundedToOBJ(): links the modifiers of the owner to this instance.
// NONMATCHING: 98.4% logic verified, loop block layout differs
void LIG::UpdateVIIIfLightModifierBoundedToOBJ() {
    if (LB(this, 0xD8) == 0x0B && LW(LP(this, 0xF0), 0) == 0x64) {
        unsigned long idx = ((OBJ*)LP(this, 0x18))->u32_ModifierFindByType(3, 0xFFFFFFFF);
        while ((long)idx != -1) {
            void* m = ((OBJ*)LP(this, 0x18))->po_ModifierGetAt(idx);
            *(void**)((char*)m + 0x194) = (char*)this + 0x20;
            idx = ((OBJ*)LP(this, 0x18))->u32_ModifierFindByType(3, idx);
        }
        idx = ((OBJ*)LP(this, 0x18))->u32_ModifierFindByType(4, 0xFFFFFFFF);
        while ((long)idx != -1) {
            void* m = ((OBJ*)LP(this, 0x18))->po_ModifierGetAt(idx);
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
            idx = ((OBJ*)LP(this, 0x18))->u32_ModifierFindByType(4, idx);
        }
    }
}

// ---- 0x800B8AE0: void* OBJ::po_ModifierGetAt(unsigned long): element i of the modifier array (stride at +0x30).
void* OBJ::po_ModifierGetAt(unsigned long i) {
    return *(void**)((char*)LP(this, 0x2C) + i * LW(this, 0x30));
}

// ---- 0x800B8AF4: static LIG* LIG::p_Callback_LoadLIG(LOA_tt_Ref*): resource load callback. Returns the new LIG, or 0.
// NONMATCHING: 93.6% logic verified, register allocation of the failure branch differs
LIG* LIG::p_Callback_LoadLIG(LOA_tt_Ref* loa) {
    LIG* inst;
    unsigned long tmp;
    long total = fn_8003101C(lbl_8054DD80, loa, &tmp, 0, 0, -1);
    if (total == 0) {
        return 0;
    }
    inst = ((LIG*)loa->obj)->spo_GetNewLIGInstance(0, 0);
    long h = fn_801216E8(inst, total, loa->size);
    if (h == 0) {
        if (inst != 0) {
            ((void (*)(void*, long))VT_OF(inst)[2])(inst, 1);
        }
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
    fn_800B7A34(this);
    UpdateVIIIfLightModifierBoundedToOBJ();
}
