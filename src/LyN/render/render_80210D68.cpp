// K3D visibility manager, occluder and portal setup at 0x80210D68-0x80212680 (packet D0150):
// SetFullSectorVisibility / IncVisiDrawCount / TraverseSectorVisibility on K3D_VisibilityManager,
// K3D_GraphicInstance::CheckCleanIfOld, the K3D_FastOccluder ctor/dtor/plane and region tests,
// 2D plane helpers (MTH_Vec2NormalizeEqual, ComputeVertPlaneFrom2Points) and the occluder sort.
#include "LyN/lyn.h"

struct MTH_tt_Vector2 { float x, y; };
struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };             // 16 bytes: normal + distance
struct MTH_tt_HVecBox { MTH_tt_Vector3 c; MTH_tt_Vector3 h; };  // center + half extents
struct BV_GraphicRegion;                                        // count +0, first +1, planes +4 (16 each)
struct K3D_Sector;
struct K3D_Portal;
struct K3D_RenderListPool;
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
extern float lbl_8054F8F8;                       // z offset of the clip quad

extern "C" void fn_800403C4(void* heap, void* p);                                   // free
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

struct K3D_VisibilityManager {
    char pad00[0x10];
    K3D_SceneSectors_* scene;         // +0x10
    unsigned long stampA;             // +0x14 (not touched by this packet)
    char pad18[0x4];
    unsigned long drawStamp;          // +0x1C incremented by IncVisiDrawCount
    unsigned long stampB;             // +0x20 occluder pass stamp
    char pad24[0x20C - 0x24];         // +0x24 frustum (copied into lbl_804C1A18)
    unsigned long* p20C;              // +0x20C pointer to the value at +0x21C
    unsigned long v21C;               // +0x21C
    char pad220[0x27C - 0x220];
    K3D_OccEntry* occTable;           // +0x27C per-object-id occluder lists (8 bytes each)
    char pad280[0x284 - 0x280];
    K3D_Sector_Link* visList;         // +0x284 visible {sector, portal} list
    unsigned short visCount;          // +0x288
    char pad28A[0x2A8 - 0x28A];
    unsigned long p2A8;               // +0x2A8

    void* p_PushVisiStack(unsigned long size);
    void SetFullSectorVisibility();
    void IncVisiDrawCount();
    void TraverseSectorVisibility();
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
            VCALL(s, 0x44, void (*)(K3D_Sector*, unsigned long))(s, *p20C);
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
        VCALL(e->sector, 0x40, void (*)(K3D_Sector*, K3D_Portal*, long))(e->sector, e->portal, 1);
    }
}

// NOT WRITTEN (packet D0150): K3D_VisibilityManager::ComputeSectorVisibility at 0x80210E34 (908 bytes).

// NOT WRITTEN (packet D0150): K3D_VisibilityManager::ComputeObjectVisibility at 0x80211230 (464 bytes).

struct K3D_GraphicInstance {
    void* vptr;                       // +0x00
    char pad04[0x8];
    unsigned long stamp0C;            // +0x0C last-visible stamp (0 = not visible)

    void CheckCleanIfOld(unsigned long now, unsigned long& cleaned);
};

// Drops a stale instance (not seen for more than 0x12C stamps): vslot 0x18 with 0, then clears the stamp.
void K3D_GraphicInstance::CheckCleanIfOld(unsigned long now, unsigned long& cleaned) {
    if (stamp0C != 0 && (now - stamp0C) > 0x12C) {
        VCALL(this, 0x18, void (*)(K3D_GraphicInstance*, unsigned long))(this, 0);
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

// NOT WRITTEN (packet D0150): K3D_FastOccluder::SetFromDesc at 0x8021146C (488 bytes, ps_sel box loop).

struct K3D_FastOccluder_Desc {
    char pad00[6];
    unsigned short count;             // +6
    unsigned short* idx;              // +8
};

// Occluder: first word = heap buffer, +6 flag (1 = always inside), +0x64 score, +0x68 back link.
struct K3D_FastOccluder {
    void* buf;                        // +0x00
    char pad04[2];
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
    int b_IsOccluded(K3D_FastOccluder* occ);
    int ComputeInitialScore();
    int ComputeOcclusionVolume();
    int ComputeFinalScore();
    void CheckOccluderNbrPlane();
};

// ---- K3D_FastOccluder ------------------------------------------------------------------------------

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
    float dd = far->d + MTH_f32_Vec3DotProduct(&far->n, &box.c);
    float t = MTH_M_f32_Min(f6C, lbl_8054E18C);
    float s = dd + t;
    if (s < lbl_8054F060) {
        float dist = MTH_f32_PlaneDistFromBoxSize(far, &box.h);
        if (s < -dist) return 0;
    }
    const unsigned char* base = (const unsigned char*)r;
    unsigned char first = base[1];
    unsigned char count = base[0];
    const char* planes = *(char* const*)(base + 4);
    const MTH_tt_Plane* pl = (const MTH_tt_Plane*)(planes + first * 0x10);
    const MTH_tt_Plane* end = (const MTH_tt_Plane*)((const char*)pl + (count - first) * 0x10);
    for (; pl < end; pl++) {
        float v = pl->d + MTH_f32_Vec3DotProduct(&pl->n, &box.c);
        if (v > lbl_8054F060) {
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
int K3D_FastOccluder::b_IsOccluded(K3D_FastOccluder* occ) {
    if (!b_IsInsidePlane(occ->p24)) return 0;
    if (!b_IsInsidePlane(occ->p34)) return 0;
    if (!b_IsInsidePlane(occ->p44)) return 0;
    return b_IsInsidePlane(occ->p54) != 0;
}

// Plane from a 2D edge: normal (dy, -dx, 0) normalized in xy, d = -dot(n, a).
void ComputeVertPlaneFrom2Points(MTH_tt_Plane* pl, const MTH_tt_Vector2* a, const MTH_tt_Vector2* b) {
    MTH_tt_Vector2 t;
    register const MTH_tt_Vector2* pa = a;
    register const MTH_tt_Vector2* pb = b;
    register MTH_tt_Vector2* pt = &t;
    asm { psq_l f2, 0(pb), 0, 0; psq_l f1, 0(pa), 0, 0; ps_sub f2, f2, f1; psq_st f2, 0(pt), 0, 0 }
    pl->n.z = lbl_8054F060;
    pl->n.x = t.y;
    pl->n.y = -t.x;
    MTH_Vec2NormalizeEqual((MTH_tt_Vector2*)pl);
    pl->d = -MTH_f32_Vec2DotProduct((const MTH_tt_Vector2*)pl, a);
}

void MTH_Vec2NormalizeEqual(MTH_tt_Vector2* v) {
    float len = MTH_f32_Vec2Norm(v);
    if (lbl_8054F060 == len) {
        float z = lbl_8054F060;
        v->x = z;
        v->y = z;
    } else {
        register float r = fn_800D65D8(len);
        register MTH_tt_Vector2* p = v;
        asm { psq_l f0, 0(p), 0, 0; ps_muls0 f0, f0, r; psq_st f0, 0(p), 0, 0 }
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

// NOT WRITTEN (packet D0150): K3D_FastOccluder::ComputeOcclusionVolume at 0x80211AE8 (856 bytes); PostProcessOccluders calls it.

// Screen-space area of the clipped occluder quad: the four corners (v70, v7C, v7C - z, v70 - z) are clipped
// against the 5 cull planes, projected through the render root matrix (rows +0x310..+0x34C, w divide) and the
// triangle fan areas (Heron) are summed into f64.
int K3D_FastOccluder::ComputeFinalScore() {
    MTH_tt_Vector3 pts[4];
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pts[0], &v70);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pts[1], &v7C);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pts[2], &v7C);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pts[3], &v70);
    pts[2].z -= lbl_8054F8F8;
    pts[3].z -= lbl_8054F8F8;
    MTH_tt_Vector3 clip[16];
    unsigned short nout = 0;
    MTH_ClipPolyWithConvexVolum(pts, 4, (const MTH_tt_Plane*)lbl_804C1A18, 5, clip, &nout);
    if (nout < 3) return 0;
    struct Q4 { float x, y, z, w; };
    Q4 q[16];
    char* M = lbl_8054E178;
    for (unsigned long i = 0; i < nout; i++) {
        float x = clip[i].x, y = clip[i].y, z = clip[i].z;
        float w = *(float*)(M + 0x34C) + (*(float*)(M + 0x33C) * z + (*(float*)(M + 0x31C) * x + *(float*)(M + 0x32C) * y));
        float r = fn_800D65D8(w);
        q[i].x = (*(float*)(M + 0x340) + (*(float*)(M + 0x330) * z + (*(float*)(M + 0x310) * x + *(float*)(M + 0x320) * y))) * r;
        q[i].y = (*(float*)(M + 0x344) + (*(float*)(M + 0x334) * z + (*(float*)(M + 0x314) * x + *(float*)(M + 0x324) * y))) * r;
        q[i].z = (*(float*)(M + 0x348) + (*(float*)(M + 0x338) * z + (*(float*)(M + 0x318) * x + *(float*)(M + 0x328) * y))) * r;
        q[i].w = lbl_8054F078;
    }
    f64 = lbl_8054F060;
    for (unsigned long k = 0; k < nout - 2; k++) {
        const MTH_tt_Vector2* a = (const MTH_tt_Vector2*)&q[k];
        const MTH_tt_Vector2* b = (const MTH_tt_Vector2*)&q[k + 1];
        const MTH_tt_Vector2* c = (const MTH_tt_Vector2*)&q[k + 2];
        float ab = MTH_f32_Vec2Distance(a, b);
        float bc = MTH_f32_Vec2Distance(b, c);
        float ac = MTH_f32_Vec2Distance(a, c);
        float s = lbl_8054F0DC * (ac + (ab + bc));
        f64 = f64 + f32_Sqrt__Ff((s - ac) * (s * (s - ab) * (s - bc)));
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
void K3D_VisibilityManager::PostProcessOccluders(K3D_FastOccluder** occs, unsigned int& nOcc) {
    unsigned long n = nOcc;
    unsigned long j = 0;
    while (n > j) {
        if (occs[j]->ComputeOcclusionVolume() == 0) {
            fn_802AB9F8(&occs[j], &occs[j + 1], (n - j - 1) * 4);
            n -= 1;
        } else {
            j += 1;
        }
    }
    unsigned long lim = n < 3 ? n : 3;
    for (unsigned long i = 0; i < lim; i++) {
        K3D_FastOccluder* occI = occs[i];
        unsigned long k = i + 1;
        while (n > k) {
            if (occs[k]->b_IsOccluded(occI) != 0) {
                fn_802AB9F8(&occs[k], &occs[k + 1], (n - k - 1) * 4);
                n -= 1;
                lim = n < 3 ? n : 3;
            } else {
                k += 1;
            }
        }
    }
    j = 0;
    while (n > j) {
        if (occs[j]->ComputeFinalScore() == 0) {
            fn_802AB9F8(&occs[j], &occs[j + 1], (n - j - 1) * 4);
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
void K3D_VisibilityManager::AddObjectOccluders(unsigned int id, K3D_FastOccluder** occs, unsigned int mask) {
    if (mask == 0) return;
    K3D_OccEntry* ent = &occTable[id];
    unsigned char n = lbl_8045EEA8[mask];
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

// NOT WRITTEN (packet D0150): K3D_Portal::SetFromDesc at 0x802123E0 (612 bytes).

// ---- K3D_Portal (0x48 bytes) -------------------------------------------------------------------------

struct K3D_Portal_Desc {
    char pad00[8];
    unsigned short sectorA;           // +0x08
    unsigned short sectorB;           // +0x0A
};

struct K3D_Portal {
    unsigned short count;             // +0x00
    unsigned char b02;                // +0x02
    unsigned char b03;                // +0x03
    void* pts;                        // +0x04 sample points
    char pad08[0x48 - 0x08];

    K3D_Portal(const K3D_Portal_Desc& d);
    void SetFromDesc(const K3D_Portal_Desc& d);
};

K3D_Portal::K3D_Portal(const K3D_Portal_Desc& d) {
    pts = 0;
    SetFromDesc(d);
}
