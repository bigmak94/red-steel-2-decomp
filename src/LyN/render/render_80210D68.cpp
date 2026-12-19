// K3D visibility manager, occluder and portal setup at 0x80210D68-0x80212680 (packet D0150):
// SetFullSectorVisibility / IncVisiDrawCount / TraverseSectorVisibility on K3D_VisibilityManager,
// K3D_GraphicInstance::CheckCleanIfOld, the K3D_FastOccluder ctor/dtor/plane and region tests,
// 2D plane helpers (MTH_Vec2NormalizeEqual, ComputeVertPlaneFrom2Points) and the occluder sort.
#include "LyN/lyn.h"

struct MTH_tt_Vector2 { float x, y; };
struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };             // 16 bytes: normal + distance
struct MTH_tt_HVecBox { MTH_tt_Vector3 c; MTH_tt_Vector3 h; };  // center + half extents
struct BV_GraphicRegion;                                        // count +0, first +1, planes +4 (16 each)
struct K3D_Portal;
struct K3D_Sector {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void Traverse(K3D_Portal* portal, long flag);   // +0x40
    virtual void Clear(unsigned long stamp);                // +0x44
};
struct K3D_Portal;
struct K3D_SubSectorVisibility;
struct K3D_Frustum;
struct K3D_FastOccluder;

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern unsigned char lbl_804C1A18[0xF8];         // occluder cull settings / global plane block (planes at +0x40, +0x60)
extern float lbl_8054E18C;                       // float constant
extern float lbl_8054F060;                       // 0.0f
extern unsigned long* lbl_8054E190;              // last visibility stamp pointer (set by SetFullSectorVisibility)
extern char* lbl_8054E178;                       // K3D render root (matrix fields at +0x310..+0x34C)
extern float lbl_8054F078;                       // 1.0f (w of projected points)
extern float lbl_8054F0DC;                       // 0.5f (Heron semi-perimeter factor)
extern float lbl_8054F238;                       // polygon conversion tolerance
extern float lbl_8054F8FC;                       // radius scale of the occluder box
extern float lbl_8054F07C;                       // occluder projection search start (min)
extern float lbl_8054F080;                       // 1.0f-style offset of the edge side test
extern float lbl_8054F240;                       // occluder projection search start (max)
extern float lbl_8054FE00;                       // axis search start (min)
extern float lbl_8054FE04;                       // axis search start (max)
extern float lbl_8054F8F8;                       // z offset of the clip quad

extern "C" void fn_800403C4(void* heap, void* p);                                   // free
extern "C" void* fn_800400DC(void* heap, unsigned long size, int flag);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_802CC540(unsigned long a);
unsigned short MTH_u16_ClipPolyWithPlane(const MTH_tt_Plane* pl, const MTH_tt_Vector3* in, unsigned short nin, MTH_tt_Vector3* out);
void ComputeVertPlaneFrom2Points(MTH_tt_Plane* pl, const MTH_tt_Vector2* a, const MTH_tt_Vector2* b);
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float s);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Min(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_PlaneSetFrom3Points(MTH_tt_Plane* pl, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
void MTH_ConvertPointListToPolygon(MTH_tt_Vector3* out, unsigned short* nout, const MTH_tt_Vector3* in, unsigned short nin, float eps);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" float fn_800D65D8(float x);                                              // reciprocal (fres)
extern "C" float f32_Sqrt__Ff(float x);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" K3D_Frustum* __as__11K3D_FrustumFRC11K3D_Frustum(K3D_Frustum* d, const K3D_Frustum* s);
float MTH_f32_PlaneDistFromBoxSize(const MTH_tt_Plane* pl, const MTH_tt_Vector3* h);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec2NormalizeEqual(MTH_tt_Vector2* v);
float MTH_f32_Vec2Norm(const MTH_tt_Vector2* v);
float MTH_f32_Vec2DotProduct(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b);
float MTH_f32_Vec2Distance(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
void MTH_ClipPolyWithConvexVolum(const MTH_tt_Vector3* in, unsigned short nin, const MTH_tt_Plane* planes,
                                 unsigned short nplanes, MTH_tt_Vector3* out, unsigned short* nout);

// Branch-free min (fsel). A macro: an inline function using __fsel is not inlined.
#define MTH_M_f32_Min(a, b) ((float)__fsel((a) - (b), (b), (a)))

// Sector list of the scene: data at +4, count at +8 (TOOvector layout).
struct K3D_SceneSectors_ {
    char pad00[4];
    K3D_Sector** sectors;             // +0x04
    unsigned long count;              // +0x08
    char pad0C[4];
    void* root;                       // +0x10 root node, traversed through its vtable +0x40
};

// Root node of the scene: virtual slot +0x40 runs the traversal with the current region.
struct K3D_SceneRoot_ {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void Traverse(void* region, long flag);  // +0x40
};

// {sector, portal} pair stored in the visible-sector list.
struct K3D_Sector_Link {
    K3D_Sector* sector;               // +0
    K3D_Portal* portal;               // +4
};

// Virtual call through a raw vtable offset (CodeWarrior: vtable word index = offset / 4).
#define VCALL(obj, off, T) ((T)((*(void***)(obj))[(off) / 4]))

// Object occluder record (12 bytes, stacked in the visibility stack): plane count, planes pointer.
struct K3D_OccRec {
    unsigned char nPlanes;            // +0
    unsigned char flag1;              // +1 (always 1)
    unsigned char b2;                 // +2 (always 0)
    char pad3;
    void* planes;                     // +4 copy of the occluder planes (16 bytes each)
    unsigned long zero8;              // +8 (always 0)
};
struct K3D_OccList {
    char pad00[4];
    K3D_OccRec* recs;                 // +4
    unsigned char count;              // +8
};
struct K3D_OccEntry {
    char pad00[4];
    K3D_OccList* list;                // +4
};
extern unsigned char lbl_8045EEA8[0x10];   // popcount-like table indexed by the 2-bit occluder mask

extern "C" void fn_802AB9F8(void* dst, const void* src, unsigned long n);             // memmove
extern "C" void fn_8003DF10(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*));
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
int OccluderSortFn(const void* pa, const void* pb);

// Graphic object of an instance: its vtable word sits at +4 (after a 4-byte non-polymorphic base).
struct K3D_GraphicObjectBase_ { char pad00[4]; };
struct K3D_GraphicObject_ : K3D_GraphicObjectBase_ {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual int b_IsVisible(void* box, unsigned long mask, void* farPlane, char* root2, float maxDist, float f2); // +0x2C
};

struct K3D_GraphicInstance {
    virtual void v08();
    virtual void v0C();
    virtual void Prepare();                         // vtable +0x10
    virtual void SetVisibleStamp(unsigned long s);  // vtable +0x14
    virtual void Clean(unsigned long a);            // vtable +0x18
    K3D_GraphicObject_* sub4;         // +0x04 graphic object (vtable word at its +4)
    char pad08[0x4];
    unsigned long stamp0C;            // +0x0C last-visible stamp (0 = not visible)
    unsigned long flags10;            // +0x10 pool flags
    unsigned long flags14;            // +0x14 bit 21 = always accepted
    unsigned long stamp18;            // +0x18 visibility pass stamp
    char pad1C[0x4];
    float f20;                        // +0x20 clamp value
    char pad24[0x4];                  // +0x28 box passed by address

    void CheckCleanIfOld(unsigned long now, unsigned long& cleaned);
};

struct K3D_RenderListPool {
    virtual void v08();
    virtual void v0C();
    virtual void Add(K3D_GraphicInstance* gi);      // vtable +0x10
    unsigned long mask;               // +0x04 accepted instance flags
};

struct K3D_Sub_Sector {
    void SearchInstanceThresholdCull(float dist, K3D_GraphicInstance**& out, unsigned long& count);
};

struct K3D_SubSectorVisibility {
    K3D_Sub_Sector* sub;              // +0x00
    unsigned long mask;               // +0x04
};

struct K3D_VisibilityManager {
    char pad00[0x10];
    K3D_SceneSectors_* scene;         // +0x10
    unsigned long stampA;             // +0x14 (not touched by this packet)
    char pad18[0x4];
    unsigned long drawStamp;          // +0x1C incremented by IncVisiDrawCount
    unsigned long stampB;             // +0x20 occluder pass stamp
    char pad24[0x20C - 0x24];         // +0x24 frustum (copied into lbl_804C1A18)
    unsigned long* p20C;              // +0x20C pointer to the value at +0x21C
    char pad210[0x21C - 0x210];
    unsigned long v21C;               // +0x21C
    char pad220[0x27C - 0x220];
    K3D_OccEntry* occTable;           // +0x27C per-object-id occluder lists (8 bytes each)
    unsigned short occCount;          // +0x280
    char pad282[0x284 - 0x282];
    K3D_Sector_Link* visList;         // +0x284 visible {sector, portal} list
    unsigned short visCount;          // +0x288
    char pad28A[0x28C - 0x28A];
    unsigned long flags28C;           // +0x28C (bit 3: clamp the object's +0x20 value to the cull distance)
    char pad290[0x2A4 - 0x290];
    float farDist2A4;                 // +0x2A4 far culling distance (threshold of the sub-sector cull)
    unsigned long p2A8;               // +0x2A8

    void* p_PushVisiStack(unsigned long size);
    void SetFullSectorVisibility();
    void IncVisiDrawCount();
    void TraverseSectorVisibility();
    void ComputeSectorVisibility();
    void ComputeObjectVisibility(K3D_RenderListPool* pool, K3D_SubSectorVisibility* sv);
    void AddVisibleSector(K3D_Sector* sec, BV_GraphicRegion* region);
    void UpdateFarCullingDist();
    void AddObjectOccluders(unsigned int id, K3D_FastOccluder** occs, unsigned int mask);
    void PostProcessOccluders(K3D_FastOccluder** occs, unsigned int& n);
};

void K3D_VisibilityManager::SetFullSectorVisibility() {
    p2A8 = 0;
    p20C = (unsigned long*)((char*)this + 0x21C);
    IncVisiDrawCount();
    for (unsigned short i = 0; i < scene->count; i++) {
        K3D_Sector* s = scene->sectors[i];
        if (s != 0) {
            s->Clear(*p20C);
        }
    }
    __as__11K3D_FrustumFRC11K3D_Frustum((K3D_Frustum*)lbl_804C1A18, (const K3D_Frustum*)((char*)this + 0x24));
    UpdateFarCullingDist();
    lbl_8054E190 = p20C;
}

// Visibility stamp: 0 is reserved, so a wrap to 0 restarts at 1.
void K3D_VisibilityManager::IncVisiDrawCount() {
    unsigned long v = drawStamp + 1;
    drawStamp = v;
    if (v != 0) return;
    drawStamp = 1;
}

// Walks the visible {sector, portal} list and runs each sector's traversal (virtual slot 0x40).
void K3D_VisibilityManager::TraverseSectorVisibility() {
    for (unsigned short i = 0; i < visCount; i++) {
        K3D_Sector_Link* e = &visList[i];
        e->sector->Traverse(e->portal, 1);
    }
}

// Scene and bounding-volume helpers (declarations only; the static spheres live in lbl_804C1410).
struct BV_BoundingVolume;
struct MTH_tt_TrMatrix;
struct BV_Sphere {
    char pad00[0x20];
    void Build(const MTH_tt_Vector3& c, float r);
};
struct K3D_Scene {
    void ComputeSectorListFromPoint(unsigned char id, const MTH_tt_Vector3& p, unsigned long maxCount,
                                    unsigned short* out, unsigned long& count);
    void ComputeSectorListFromBV(unsigned char id, const MTH_tt_TrMatrix* m, const BV_BoundingVolume* bv,
                                 unsigned long maxCount, unsigned short* out, unsigned long& count);
};
extern "C" void __ct__9BV_SphereFv(void* self);
extern "C" void __dt__9BV_SphereFv(void* self);
extern "C" int __register_global_object(void* obj, void (*dtor)(void*), void* handle);
extern char lbl_804C1410[0x50];                 // two static BV_Sphere objects (+0x10, +0x40) with handles
extern signed char lbl_8054E094;                // construction guard of the first sphere
extern signed char lbl_8054E095;                // construction guard of the second sphere
extern float lbl_8054F320;                      // radius of the first sphere (rest query)
extern float lbl_8054F4D0;                      // radius of the second sphere (sector of the first hit)
extern char MTH_gt_TrMatrixIdentity[0x40];

// Function statics of ComputeSectorVisibility (two BV_Sphere objects with their destructor-chain handles).
struct K3D_VisStatics_ {
    char handle1[0x10];               // +0x00
    char sphere1[0x20];               // +0x10 rest-query sphere
    char handle2[0x10];               // +0x30
    char sphere2[0x20];               // +0x40 sphere around the first hit sector
};

// Sector pass: the flag bits pick the view (bit 0 enables the sector pass, bit 1 the point / frustum set,
// bit 2 the far frustum set). The sector list comes from a point query (or a sphere query when that is empty),
// the sphere query results are filtered by sector byte +0xA, then every listed sector is added to the visible set.
// NONMATCHING: 99% the target addresses the first destructor handle as `addi r5,r31,0` (pooled statics), ours `mr`
void K3D_VisibilityManager::ComputeSectorVisibility() {
    K3D_VisStatics_* st = (K3D_VisStatics_*)lbl_804C1410;
    char* self = (char*)this;
    unsigned long F = flags28C;
    if ((F & 1) != 0) {
        if ((F & 2) != 0) {
            p20C = (unsigned long*)(self + 0x210);
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)(self + 0x228), (const MTH_tt_Vector3*)(self + 0x264));
            __as__11K3D_FrustumFRC11K3D_Frustum((K3D_Frustum*)lbl_804C1A18, (const K3D_Frustum*)(self + 0x118));
        } else {
            p20C = (unsigned long*)(self + 0x21C);
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)(self + 0x228), (const MTH_tt_Vector3*)(lbl_8054E178 + 0x280));
            __as__11K3D_FrustumFRC11K3D_Frustum((K3D_Frustum*)lbl_804C1A18, (const K3D_Frustum*)(self + 0x24));
        }
        UpdateFarCullingDist();
        ((K3D_Scene*)scene)->ComputeSectorListFromPoint(0xff, *(const MTH_tt_Vector3*)(self + 0x228), 10,
                                                         (unsigned short*)(self + 0x2AC), p2A8);
        if (p2A8 == 0) {
            if (lbl_8054E094 == 0) {
                __ct__9BV_SphereFv(st->sphere1);
                __register_global_object(st->sphere1, __dt__9BV_SphereFv, st->handle1);
                lbl_8054E094 = 1;
            }
            ((BV_Sphere*)(st->sphere1))->Build(*(const MTH_tt_Vector3*)(self + 0x228), lbl_8054F320);
            ((K3D_Scene*)scene)->ComputeSectorListFromBV(0xff, (const MTH_tt_TrMatrix*)MTH_gt_TrMatrixIdentity,
                                                          (const BV_BoundingVolume*)(st->sphere1), 10,
                                                          (unsigned short*)(self + 0x2AC), p2A8);
            if (p2A8 == 0) {
                SetFullSectorVisibility();
                return;
            }
        } else {
            if (lbl_8054E095 == 0) {
                __ct__9BV_SphereFv(st->sphere2);
                __register_global_object(st->sphere2, __dt__9BV_SphereFv, st->handle2);
                lbl_8054E095 = 1;
            }
            unsigned char lim = *((unsigned char*)scene->sectors[*(unsigned short*)(self + 0x2AC)] + 0xA);
            ((BV_Sphere*)(st->sphere2))->Build(*(const MTH_tt_Vector3*)(self + 0x228), lbl_8054F4D0);
            unsigned short tmp[10];
            unsigned long tcount;
            ((K3D_Scene*)scene)->ComputeSectorListFromBV(0xff, (const MTH_tt_TrMatrix*)MTH_gt_TrMatrixIdentity,
                                                          (const BV_BoundingVolume*)(st->sphere2), 10, tmp, tcount);
            unsigned long total = tcount;
            tcount = 0;
            for (unsigned long j = 0; j < total; j++) {
                if (*((unsigned char*)scene->sectors[tmp[j]] + 0xA) > lim) {
                    tmp[tcount++] = tmp[j];
                }
            }
            if (tcount != 0) {
                p2A8 = tcount;
                memcpy(self + 0x2AC, tmp, tcount * 2);
            }
        }
        for (unsigned long i = 0; i < p2A8; i++) {
            AddVisibleSector(scene->sectors[((unsigned short*)(self + 0x2AC))[i]], (BV_GraphicRegion*)*p20C);
        }
        IncVisiDrawCount();
        TraverseSectorVisibility();
        if ((flags28C & 4) != 0) {
            p20C = (unsigned long*)(self + 0x210);
            __as__11K3D_FrustumFRC11K3D_Frustum((K3D_Frustum*)lbl_804C1A18, (const K3D_Frustum*)(self + 0x118));
        } else {
            p20C = (unsigned long*)(self + 0x21C);
            __as__11K3D_FrustumFRC11K3D_Frustum((K3D_Frustum*)lbl_804C1A18, (const K3D_Frustum*)(self + 0x24));
        }
        UpdateFarCullingDist();
        if (((flags28C & 4) != 0 && (flags28C & 2) == 0) || ((flags28C & 4) == 0 && (flags28C & 2) != 0)) {
            for (unsigned short k = 0; k < occCount; k++) {
                occTable[k].list = (K3D_OccList*)p20C;
            }
        }
        ((K3D_SceneRoot_*)((K3D_SceneSectors_*)scene)->root)->Traverse((void*)*p20C, 0);
        lbl_8054E190 = p20C;
    } else {
        SetFullSectorVisibility();
    }
}

// Object pass: asks the sub-sector for the instances inside the cull distance, then for each one not yet
// visited in this pass (stamp18 != drawStamp) and in the pool mask: tests it (sub-object vcall, slot 0x2C),
// or accepts it when flags14 bit 21 is set; accepted instances are stamped, re-stamped in the pool
// (slot 0x14) and added to the render list (pool slot 0x10). Rejected ones age through CheckCleanIfOld.
void K3D_VisibilityManager::ComputeObjectVisibility(K3D_RenderListPool* pool, K3D_SubSectorVisibility* sv) {
    unsigned long flags = sv->mask;
    unsigned long mask = pool->mask | 0x01000000;
    unsigned long stampNow = *(unsigned long*)(lbl_8054E178 + 0xD2C);
    K3D_GraphicInstance** it;
    K3D_GraphicInstance** end;
    K3D_GraphicInstance* obj;
    void* farPlane = lbl_804C1A18 + 0x40;
    float v31 = lbl_8054E18C;
    K3D_GraphicInstance** objs;
    unsigned long cnt;
    sv->sub->SearchInstanceThresholdCull(farDist2A4, objs, cnt);
    it = objs;
    end = objs + cnt;
    unsigned long sp8 = 0;
    while (it < end) {
        obj = *it;
        it++;
        obj->Prepare();
        if ((obj->flags10 & mask) != 0 && obj->stamp18 != drawStamp) {
            if ((flags28C & 8) != 0) {
                v31 = MTH_M_f32_Min(obj->f20, lbl_8054E18C);
            }
            unsigned long f14 = obj->flags14;
            K3D_GraphicObject_* g = obj->sub4;
            if ((f14 & 0x200000) != 0 ||
                g->b_IsVisible((char*)obj + 0x28, flags, farPlane, lbl_8054E178 + 0x20000, v31,
                                       *(float*)(lbl_8054E178 + 0x1ABC8)) != 0) {
                obj->stamp18 = drawStamp;
                if (stampNow != obj->stamp0C) {
                    obj->SetVisibleStamp(stampNow);
                }
                pool->Add(obj);
            } else if (sp8 < 0xA) {
                obj->CheckCleanIfOld(stampNow, sp8);
            }
        } else if (sp8 < 0xA) {
            obj->CheckCleanIfOld(stampNow, sp8);
        }
    }
}

// Drops a stale instance (not seen for more than 0x12C stamps): vslot 0x18 with 0, then clears the stamp.
void K3D_GraphicInstance::CheckCleanIfOld(unsigned long now, unsigned long& cleaned) {
    if (stamp0C != 0 && (now - stamp0C) > 0x12C) {
        Clean(0);
        stamp0C = 0;
        cleaned += 1;
    }
}

float MTH_f32_Vec2Norm(const MTH_tt_Vector2* v) {
    register float sum;
    register const MTH_tt_Vector2* p = v;
    asm { psq_l f0, 0(p), 0, 0; ps_mul f0, f0, f0; ps_sum0 sum, f0, f0, f0 }
    return f32_Sqrt__Ff(sum);
}

struct K3D_FastOccluder_Desc {
    const MTH_tt_Vector3* points;     // +0
    unsigned short count;             // +4
};

// Occluder: first word = heap buffer, +6 flag (1 = always inside), +0x64 score, +0x68 back link.
struct K3D_FastOccluder {
    void* buf;                        // +0x00 point block (count * 12 bytes)
    unsigned short count;             // +0x04
    unsigned char b06;                // +0x06 1 = always inside
    char pad07[0x1];
    unsigned long stamp08;            // +0x08
    MTH_tt_HVecBox box;               // +0x0C bounding box
    MTH_tt_Plane p24;                 // +0x24
    MTH_tt_Plane p34;                 // +0x34
    MTH_tt_Plane p44;                 // +0x44
    MTH_tt_Plane p54;                 // +0x54
    float f64;                        // +0x64 score
    void** back;                      // +0x68 back link (set to 0 on destruction)
    float f6C;                        // +0x6C
    MTH_tt_Vector3 v70;               // +0x70 extreme point (min side)
    MTH_tt_Vector3 v7C;               // +0x7C extreme point (max side)

    K3D_FastOccluder(const K3D_FastOccluder_Desc& d);
    ~K3D_FastOccluder();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    void SetFromDesc(const K3D_FastOccluder_Desc& d);
    int b_InGraphRegion(const BV_GraphicRegion* r);
    int b_IsInsidePlane(MTH_tt_Plane& pl);
    bool b_IsOccluded(K3D_FastOccluder* occ);
    int ComputeInitialScore();
    int ComputeOcclusionVolume();
    int ComputeFinalScore();
    void CheckOccluderNbrPlane();
};

// ---- K3D_FastOccluder ------------------------------------------------------------------------------

// Copies the descriptor points into a heap block (the heap slot comes from the table at heap+0x388), converts
// them to a polygon, then builds the box: the paired-single min/max over the points (sp14 = min, sp8 = max),
// centre = (min + max) / 2 after lowering the min z by 1000, half extents = max - centre, and the
// 2D radius of the extents scaled by 10 into +0x6C.
void K3D_FastOccluder::SetFromDesc(const K3D_FastOccluder_Desc& d) {
    if (buf != 0) {
        fn_800403C4(lbl_804A807C, buf);
        buf = 0;
    }
    stamp08 = 0;
    unsigned long sz = d.count * 12;
    unsigned long* cur = (unsigned long*)fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long sel;
    if (cur != 0) {
        sel = cur[*(unsigned long*)(heap + 0x388)];
    } else {
        sel = 0;
    }
    buf = fn_800400DC(heap, sz, *(int*)(heap + sel * 0x2c + 0x3c));
    MTH_ConvertPointListToPolygon((MTH_tt_Vector3*)buf, &count, d.points, d.count, 0.0001f);
    if (count != d.count) {
        buf = fn_800404E8(lbl_804A807C, buf, count * 12);
    }
    MTH_tt_Vector3 sp14;
    MTH_tt_Vector3 sp8;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&sp14, __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&sp8, (const MTH_tt_Vector3*)buf));
    register float* lo;
    register float* hi;
    unsigned short n = count;
    for (unsigned short i = 0; i < n; i++) {
        lo = (float*)&sp14;
        hi = (float*)&sp8;
        register const float* p = (const float*)((char*)buf + i * 12);
        {
            register float d1, b1, a1, d0, b0, a0;
            asm {
                psq_l a0, 0(lo), 0, 0
                psq_l a1, 8(lo), 1, 0
                psq_l b0, 0(p), 0, 0
                psq_l b1, 8(p), 1, 0
                ps_sub d0, a0, b0
                ps_sub d1, a1, b1
                ps_sel d0, d0, b0, a0
                ps_sel d1, d1, b1, a1
                psq_st d0, 0(lo), 0, 0
                psq_st d1, 8(lo), 1, 0
            }
        }
        {
            register float d1, b1, d0, b0, a1, a0;
            asm {
                psq_l a0, 0(hi), 0, 0
                psq_l a1, 8(hi), 1, 0
                psq_l b0, 0(p), 0, 0
                psq_l b1, 8(p), 1, 0
                ps_sub d0, a0, b0
                ps_sub d1, a1, b1
                ps_sel d0, d0, a0, b0
                ps_sel d1, d1, a1, b1
                psq_st d0, 0(hi), 0, 0
                psq_st d1, 8(hi), 1, 0
            }
        }
    }
    sp14.z = sp14.z - 1000.0f;
    MTH_Vec3Add(&box.c, &sp14, &sp8);
    register float* c = (float*)&box.c;
    register float half = 0.5f;
    register float c0, c1, r1;
    asm {
        psq_l c0, 0(c), 0, 0
        psq_l c1, 8(c), 1, 0
        ps_muls0 c0, c0, half
        ps_muls0 r1, c1, half
        psq_st c0, 0(c), 0, 0
        psq_st r1, 8(c), 1, 0
    }
    fn_80010CE0(&box.h, &sp8, &box.c);
    f6C = 10.0f * MTH_f32_Vec2Norm((const MTH_tt_Vector2*)&box.h);
}

K3D_FastOccluder::K3D_FastOccluder(const K3D_FastOccluder_Desc& d) {
    buf = 0;
    SetFromDesc(d);
}

K3D_FastOccluder::~K3D_FastOccluder() {
    if (back) {
        *back = 0;
        back = 0;
    }
    fn_800403C4(lbl_804A807C, buf);
}

// Region test: the far plane (lbl_804C1A18 + 0x40) first, then the region planes [first, count).
int K3D_FastOccluder::b_InGraphRegion(const BV_GraphicRegion* r) {
    const MTH_tt_Plane* far = (const MTH_tt_Plane*)(lbl_804C1A18 + 0x40);
    float v;
    float dd = far->d + MTH_f32_Vec3DotProduct(&far->n, &box.c);
    v = dd + MTH_M_f32_Min(f6C, lbl_8054E18C);
    if (v < 0.0f) {
        float dist = MTH_f32_PlaneDistFromBoxSize(far, &box.h);
        if (v < -dist) return 0;
    }
    const unsigned char* base = (const unsigned char*)r;
    unsigned char first = base[1];
    unsigned char count = base[0];
    const char* planes = *(char* const*)(base + 4);
    const MTH_tt_Plane* pl = (const MTH_tt_Plane*)(planes + first * 0x10);
    const MTH_tt_Plane* end = (const MTH_tt_Plane*)((const char*)pl + (count - first) * 0x10);
    for (; pl < end; pl++) {
        v = pl->d + MTH_f32_Vec3DotProduct(&pl->n, &box.c);
        if (v > 0.0f) {
            float dist = MTH_f32_PlaneDistFromBoxSize(pl, &box.h);
            if (v > dist) return 0;
        }
    }
    return 1;
}

// Plane-box test of the box against one plane: (d + n . c + |h . n|) < 0 means inside.
int K3D_FastOccluder::b_IsInsidePlane(MTH_tt_Plane& pl) {
    float s = pl.d + MTH_f32_Vec3DotProduct(&pl.n, &box.c);
    float r = MTH_f32_PlaneDistFromBoxSize(&pl, &box.h);
    return (s + r) < lbl_8054F060;
}

// True when all four occluder planes of occ contain this occluder's box.
bool K3D_FastOccluder::b_IsOccluded(K3D_FastOccluder* occ) {
    if (!b_IsInsidePlane(occ->p24)) return false;
    if (!b_IsInsidePlane(occ->p34)) return false;
    if (!b_IsInsidePlane(occ->p44)) return false;
    bool r = b_IsInsidePlane(occ->p54);
    return r;
}

// Plane from a 2D edge: normal (dy, -dx, 0) normalized in xy, d = -dot(n, a).
void ComputeVertPlaneFrom2Points(MTH_tt_Plane* pl, const MTH_tt_Vector2* a, const MTH_tt_Vector2* b) {
    MTH_tt_Vector2 t;
    register const MTH_tt_Vector2* pa = a;
    register const MTH_tt_Vector2* pb = b;
    register MTH_tt_Vector2* pt = &t;
    register float va, vb;
    asm { psq_l vb, 0(pb), 0, 0; psq_l va, 0(pa), 0, 0; ps_sub vb, vb, va; psq_st vb, 0(pt), 0, 0 }
    pl->n.z = 0.0f;
    pl->n.x = t.y;
    pl->n.y = -t.x;
    MTH_Vec2NormalizeEqual((MTH_tt_Vector2*)pl);
    pl->d = -MTH_f32_Vec2DotProduct((const MTH_tt_Vector2*)pl, a);
}

// Inline MTH_Vec2Normalize shape: the outer `!= 0` test guards an inner `== 0` test (both zero paths kept).
void MTH_Vec2NormalizeEqual(MTH_tt_Vector2* v) {
    float len = MTH_f32_Vec2Norm(v);
    if (0.0f != len) {
        if (0.0f == len) {
            v->x = 0.0f;
            v->y = 0.0f;
        } else {
            register float r = fn_800D65D8(len);
            register MTH_tt_Vector2* p = v;
            register float t;
            asm { psq_l t, 0(p), 0, 0; ps_muls0 t, t, r; psq_st t, 0(p), 0, 0 }
        }
    } else {
        v->x = 0.0f;
        v->y = 0.0f;
    }
}

float MTH_f32_Vec2DotProduct(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b) {
    return a->x * b->x + a->y * b->y;
}

// Initial score from the plane at lbl_804C1A18 + 0x60: reject when the box is beyond the plane, else
// store the (non-positive) distance of the box corner.
int K3D_FastOccluder::ComputeInitialScore() {
    const MTH_tt_Plane* pl = (const MTH_tt_Plane*)(lbl_804C1A18 + 0x60);
    float s = pl->d + MTH_f32_Vec3DotProduct(&pl->n, &box.c);
    float dist = MTH_f32_PlaneDistFromBoxSize(pl, &box.h);
    if (s > dist) return 0;
    float v = s + dist;
    f64 = (float)__fsel(-v, v, 0.0);
    return 1;
}

// Occluder volume: the occluder points (clipped against the plane at lbl+0x60 when the score is 0) are compared
// with the eye point lbl+0xE4. 2D mode (lbl+0xA0 == 0): each point direction is ranked by its angle around the
// normalised view direction lbl+0xD4 (1 - cos on one side, cos - 1 on the other) and the extreme points (+0x70,
// +0x7C) give the side planes; 3D mode: extremes along the axis lbl+0xC4, side planes through point + lbl+0xD4.
// The float constants must be literals (extern labels block their hoisting out of the loop).
// Occluder volume: the occluder points (clipped against the plane at lbl+0x60 when the score is 0) are compared
// with the eye point lbl+0xE4. 2D mode (lbl+0xA0 == 0): each point direction is ranked by its angle around the
// normalised view direction lbl+0xD4 (1 - cos on one side, cos - 1 on the other) and the extreme points (+0x70,
// +0x7C) give the side planes; 3D mode: extremes along the axis lbl+0xC4, side planes through point + lbl+0xD4.
// The float constants must be literals (extern labels block their hoisting out of the loop).
// Occluder volume: the occluder points (clipped against the plane at lbl+0x60 when the score is 0) are compared
// with the eye point lbl+0xE4. 2D mode (lbl+0xA0 == 0): each point direction is ranked by its angle around the
// normalised view direction lbl+0xD4 (1 - cos on one side, cos - 1 on the other) and the extreme points (+0x70,
// +0x7C) give the side planes; 3D mode: extremes along the ((const MTH_tt_Vector3*)(lbl_804C1A18 + 0xC4)) lbl+0xC4, side planes through point + lbl+0xD4.
// The float constants must be literals (extern labels block their hoisting out of the loop).
// Occluder volume: the occluder points (clipped against the plane at lbl+0x60 when the score is 0) are compared
// with the eye point lbl+0xE4. 2D mode (lbl+0xA0 == 0): each point direction is ranked by its angle around the
// normalised view direction lbl+0xD4 (1 - cos on one side, cos - 1 on the other) and the extreme points (+0x70,
// +0x7C) give the side planes; 3D mode: extremes along the axis lbl+0xC4, side planes through point + lbl+0xD4.
// The float constants must be literals (extern labels block their hoisting out of the loop).
// NONMATCHING: 97.6% register allocation only (logic verified block by block)
int K3D_FastOccluder::ComputeOcclusionVolume() {
    MTH_tt_Vector3 clipOut[100];
    const MTH_tt_Vector3* axis = (const MTH_tt_Vector3*)(lbl_804C1A18 + 0xC4);
    unsigned long n;
    const MTH_tt_Vector3* p0 = (const MTH_tt_Vector3*)(lbl_804C1A18 + 0xE4);
    const MTH_tt_Vector3* edge = (const MTH_tt_Vector3*)(lbl_804C1A18 + 0xD4);
    MTH_tt_Vector3* pts;
    if (0.0f == f64) {
        n = MTH_u16_ClipPolyWithPlane((const MTH_tt_Plane*)(lbl_804C1A18 + 0x60), (const MTH_tt_Vector3*)buf, count, clipOut);
        if (n < 2) return 0;
        pts = clipOut;
    } else {
        n = count;
        pts = (MTH_tt_Vector3*)buf;
    }
    if (lbl_804C1A18[0xA0] == 0) {
        MTH_tt_Vector2 nrm;
        MTH_tt_Vector2 perp;
        MTH_tt_Vector2 d;
        {
            register MTH_tt_Vector2* pn = &nrm;
            register const MTH_tt_Vector3* pe = edge;
            float len = MTH_f32_Vec2Norm((const MTH_tt_Vector2*)pe);
            if (0.0f != len) {
                register float inv = 1.0f / len;
                register float t;
                asm { psq_l t, 0(pe), 0, 0; ps_muls0 t, t, inv; psq_st t, 0(pn), 0, 0 }
            } else {
                nrm.x = 0.0f;
                nrm.y = 0.0f;
            }
        }
        perp.x = nrm.y;
        perp.y = -nrm.x;
        float fmin = 2.0f;
        float fmax = -2.0f;
        for (unsigned long i = 0; i < n; i++) {
            register const MTH_tt_Vector3* pt = &pts[i];
            {
                register const MTH_tt_Vector3* pp = p0;
                register MTH_tt_Vector2* pd = &d;
                register float a, b;
                asm { psq_l a, 0(pp), 0, 0; psq_l b, 0(pt), 0, 0; ps_sub b, b, a; psq_st b, 0(pd), 0, 0 }
            }
            MTH_Vec2NormalizeEqual(&d);
            float f;
            if (MTH_f32_Vec2DotProduct(&d, &perp) >= 0.0f) {
                f = 1.0f - MTH_f32_Vec2DotProduct(&d, &nrm);
            } else {
                f = -1.0f + MTH_f32_Vec2DotProduct(&d, &nrm);
            }
            if (f < fmin) {
                fmin = f;
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&v70, pt);
            }
            if (f > fmax) {
                fmax = f;
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&v7C, pt);
            }
        }
        ComputeVertPlaneFrom2Points(&p34, (const MTH_tt_Vector2*)&v70, (const MTH_tt_Vector2*)p0);
        ComputeVertPlaneFrom2Points(&p44, (const MTH_tt_Vector2*)p0, (const MTH_tt_Vector2*)&v7C);
        ComputeVertPlaneFrom2Points(&p24, (const MTH_tt_Vector2*)&v70, (const MTH_tt_Vector2*)&v7C);
        MTH_PlaneSetFrom3Points(&p54, &v70, p0, &v7C);
    } else {
        float fmin = 1000000000.0f;
        float fmax = -1000000000.0f;
        MTH_tt_Vector3 diff;
        for (unsigned long i = 0; i < n; i++) {
            const MTH_tt_Vector3* pt = &pts[i];
            fn_80010CE0(&diff, pt, p0);
            float t = MTH_f32_Vec3DotProduct(&diff, axis);
            if (t < fmin) {
                fmin = t;
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&v70, pt);
            }
            if (t > fmax) {
                fmax = t;
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&v7C, pt);
            }
        }
        MTH_tt_Vector3 sp2C;
        MTH_tt_Vector3 sp20;
        MTH_Vec3Add(&sp2C, &v70, edge);
        MTH_Vec3Add(&sp20, &v7C, edge);
        ComputeVertPlaneFrom2Points(&p34, (const MTH_tt_Vector2*)&v70, (const MTH_tt_Vector2*)&sp2C);
        ComputeVertPlaneFrom2Points(&p44, (const MTH_tt_Vector2*)&sp20, (const MTH_tt_Vector2*)&v7C);
        ComputeVertPlaneFrom2Points(&p24, (const MTH_tt_Vector2*)&v70, (const MTH_tt_Vector2*)&v7C);
        MTH_PlaneSetFrom3Points(&p54, &v70, &sp2C, &v7C);
    }
    b06 = 4;
    return 1;
}

// Screen-space area of the occluder quad: the corners v70, v7C, v7C - z1000, v70 - z1000 are clipped against the
// 5 cull planes (lbl_804C1A18), projected through the render root matrix (rows at K3D+0x310..+0x34C, divided by
// w via the reciprocal fn_800D65D8) and the triangle-strip areas (Heron) are summed into f64.
int K3D_FastOccluder::ComputeFinalScore() {
    MTH_tt_Vector3 pts[4];
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pts[0], &v70);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pts[1], &v7C);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pts[2], &v7C);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pts[3], &v70);
    pts[2].z -= 1000.0f;
    pts[3].z -= 1000.0f;
    struct Q4 { float x, y, z, w; };
    MTH_tt_Vector3 clip[16];
    Q4 q[16];
    unsigned short nout;
    MTH_ClipPolyWithConvexVolum(pts, 4, (const MTH_tt_Plane*)lbl_804C1A18, 5, clip, &nout);
    unsigned long i;
    unsigned long n = nout;
    if (n < 3) return 0;
    for (i = 0; i < n; i++) {
        const float* M = (const float*)(lbl_8054E178 + 0x310);
        q[i].x = M[12] + (M[8] * clip[i].z + (M[0] * clip[i].x + M[4] * clip[i].y));
        q[i].y = M[13] + (M[9] * clip[i].z + (M[1] * clip[i].x + M[5] * clip[i].y));
        q[i].z = M[14] + (M[10] * clip[i].z + (M[2] * clip[i].x + M[6] * clip[i].y));
        q[i].w = M[15] + (M[11] * clip[i].z + (M[3] * clip[i].x + M[7] * clip[i].y));
        float r = fn_800D65D8(q[i].w);
        q[i].x *= r;
        q[i].y *= r;
        q[i].z *= r;
        q[i].w = 1.0f;
    }
    f64 = 0.0f;
    for (i = 0; i < n - 2; i++) {
        const MTH_tt_Vector2* a = (const MTH_tt_Vector2*)&q[i];
        const MTH_tt_Vector2* b = (const MTH_tt_Vector2*)&q[i + 1];
        const MTH_tt_Vector2* c = (const MTH_tt_Vector2*)&q[i + 2];
        float ab = MTH_f32_Vec2Distance(a, b);
        float bc = MTH_f32_Vec2Distance(b, c);
        float ac = MTH_f32_Vec2Distance(a, c);
        float s = 0.5f * (ac + (ab + bc));
        f64 += f32_Sqrt__Ff((s - ac) * (s * (s - ab) * (s - bc)));
    }
    return 1;
}

void K3D_FastOccluder::CheckOccluderNbrPlane() {
    if (f64 > 3.999f) b06 = 1;
}

int OccluderSortFn(const void* pa, const void* pb) {
    const K3D_FastOccluder* a = *(K3D_FastOccluder* const*)pa;
    const K3D_FastOccluder* b = *(K3D_FastOccluder* const*)pb;
    if (a->f64 < b->f64) return 1;
    return -(a->f64 > b->f64);
}

// Drops occluders that fail the volume / pair / score tests, sorts the rest and flags the best two.
// NONMATCHING: 96.0% register allocation only (target keeps the running count n in r31 above the parameters)
void K3D_VisibilityManager::PostProcessOccluders(K3D_FastOccluder** occs, unsigned int& nOcc) {
    unsigned long n = nOcc;
    unsigned long j = 0;
    while (j < n) {
        K3D_FastOccluder** p = &occs[j];
        if ((*p)->ComputeOcclusionVolume() == 0) {
            fn_802AB9F8(p, p + 1, (n - j - 1) * 4);
            n -= 1;
        } else {
            j += 1;
        }
    }
    unsigned long lim = n < 3 ? n : 3;
    for (unsigned long i = 0; i < lim; i++) {
        K3D_FastOccluder* occI = occs[i];
        unsigned long k = i + 1;
        while (k < n) {
            K3D_FastOccluder** p = &occs[k];
            if ((*p)->b_IsOccluded(occI) != 0) {
                fn_802AB9F8(p, p + 1, (n - k - 1) * 4);
                n -= 1;
                lim = n < 3 ? n : 3;
            } else {
                k += 1;
            }
        }
    }
    j = 0;
    while (j < n) {
        K3D_FastOccluder** p = &occs[j];
        if ((*p)->ComputeFinalScore() == 0) {
            fn_802AB9F8(p, p + 1, (n - j - 1) * 4);
            n -= 1;
        } else {
            j += 1;
        }
    }
    fn_8003DF10(occs, n, 4, &OccluderSortFn);
    unsigned long cap = n < 0xF ? n : 0xF;
    unsigned long two = cap < 2 ? cap : 2;
    for (unsigned long k = 0; k < two; k++) {
        occs[k]->CheckOccluderNbrPlane();
    }
    nOcc = cap;
}

// Copies the occluders selected by the 2-bit mask into a fresh record block for object id (sorted by id).
// NONMATCHING: 99.5% register allocation of the record loop differs (target: n r22, ent r23; ours r23, r24)
void K3D_VisibilityManager::AddObjectOccluders(unsigned int id, K3D_FastOccluder** occs, unsigned int mask) {
    if (mask == 0) return;
    unsigned char n = lbl_8045EEA8[mask];
    K3D_OccEntry* ent = &occTable[id];
    K3D_OccRec* rec = (K3D_OccRec*)p_PushVisiStack(n * 12);
    ent->list->recs = rec;
    ent->list->count = n;
    K3D_OccRec* r = rec;
    for (unsigned long i = 0; i < 2; i++) {
        if (mask & (1u << i)) {
            K3D_FastOccluder* o = occs[i];
            r->nPlanes = o->b06;
            r->planes = p_PushVisiStack(r->nPlanes * 16);
            memcpy(r->planes, (const char*)o + 0x24, r->nPlanes * 16);
            r->flag1 = 1;
            r->zero8 = 0;
            r->b2 = 0;
            r++;
        }
    }
}

// ---- K3D_Portal (0x48 bytes) -------------------------------------------------------------------------

struct K3D_Portal_Desc {
    unsigned short count;             // +0x00 number of sample points
    char pad02[0x2];
    const MTH_tt_Vector3* points;     // +0x04
    unsigned short sectorA;           // +0x08
    unsigned short sectorB;           // +0x0A
    unsigned long flag;               // +0x0C copied to b02 (low byte)
};

struct K3D_Portal {
    unsigned short count;             // +0x00
    unsigned char b02;                // +0x02
    unsigned char b03;                // +0x03
    MTH_tt_Vector3* pts;              // +0x04 sample points (12 bytes each)
    char pad08[0x8];
    MTH_tt_Plane plane;               // +0x10 plane through the first three points
    MTH_tt_Vector3 center;            // +0x20 mean of the points
    float radius;                     // +0x2C largest distance from the centre (clipped against the running value)
    MTH_tt_Vector3 box30;             // +0x30 midpoint of the two extreme points
    MTH_tt_Vector3 box3C;             // +0x3C offset of the second extreme point from box30

    K3D_Portal(const K3D_Portal_Desc& d);
    void SetFromDesc(const K3D_Portal_Desc& d);
};

// Copies the descriptor points into a heap block (shrunk when the polygon conversion drops points), then
// derives the plane of the first three points, the mean centre, the radius and the two extreme points.
void K3D_Portal::SetFromDesc(const K3D_Portal_Desc& d) {
    MTH_tt_Vector3 sp2C;
    MTH_tt_Vector3 sp20;
    MTH_tt_Vector3 sp14;
    MTH_tt_Vector3 sp8;
    unsigned short i;
    if (pts != 0) {
        fn_800403C4(lbl_804A807C, pts);
        pts = 0;
    }
    b02 = d.flag;
    b03 = 0;
    pts = (MTH_tt_Vector3*)fn_800400DC(lbl_804A807C, d.count * 0xC, 1);
    MTH_ConvertPointListToPolygon(pts, &count, d.points, d.count, 0.0001f);
    if (count != d.count) {
        pts = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, pts, count * 0xC);
    }
    MTH_PlaneSetFrom3Points(&plane, pts, pts + 1, pts + 2);
    float zero = 0.0f;
    center.z = zero;
    center.y = zero;
    center.x = zero;
    for (i = 0; i < count; i++) {
        MTH_Vec3Add(&center, &center, &pts[i]);
    }
    fn_800865BC(&center, 1.0f / (float)i);
    radius = 0.0f;
    for (i = 0; i < count; i++) {
        fn_80010CE0(&sp14, &pts[i], &center);
        float m1 = PSVECMag(&sp14);
        fn_80010CE0(&sp8, &pts[i], &center);
        float m2 = PSVECMag(&sp8);
        float cur = radius;
        radius = (float)__fsel(cur - m1, cur, m2);
    }
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&sp2C, __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&sp20, pts));
    for (i = 0; i < count; i++) {
        MTH_Vec3Min(&sp2C, &sp2C, &pts[i]);
        MTH_Vec3Min(&sp20, &sp20, &pts[i]);
    }
    MTH_Vec3Add(&box30, &sp2C, &sp20);
    fn_800865BC(&box30, 0.5f);
    fn_80010CE0(&box3C, &sp20, &box30);
}

K3D_Portal::K3D_Portal(const K3D_Portal_Desc& d) {
    pts = 0;
    SetFromDesc(d);
}
