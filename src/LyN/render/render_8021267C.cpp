// K3D portal and sector-volume code at 0x8021267C-0x80213950: K3D_Portal (destructor, region/plane tests,
// occluder planes, traversal into the sector behind it), K3D_VisibilityManager::pt_ComputePolygonGraphRegion,
// the K3D_SectorBV family (AABox / OOBox / Convex bounding volumes: distance queries, ToAABox, ctors) and
// the K3D_Sector constructor.
#include "LyN/lyn.h"

struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };     // 16 bytes: normal + distance
struct MTH_tt_HVecBox { MTH_tt_Vector3 c; MTH_tt_Vector3 h; };   // center + half extents
struct MTH_tt_TrMatrix;

// Bounding volume of an object: kind word at +0, vptr at +4 (CodeWarrior puts the vptr after the data of the
// class that introduces it). Slots 6/7/8 (vtable +0x20/+0x24/+0x28) measure the volume against a sector
// box / oriented box / convex.
class BV_BoundingVolume {
public:
    unsigned long kind;                 // +0x00
    virtual void vf00() const; virtual void vf01() const; virtual void vf02() const;
    virtual void vf03() const; virtual void vf04() const; virtual void vf05() const;
    virtual void GetDistFromAABox(const MTH_tt_TrMatrix& m, const MTH_tt_Vector3& c, const MTH_tt_Vector3& h,
                                  float& a, float& b) const;
    virtual void GetDistFromOOBox(const MTH_tt_TrMatrix& m, const MTH_tt_Matrix44& o, const MTH_tt_Vector3& h,
                                  float& a, float& b) const;
    virtual void GetDistFromConvex(const MTH_tt_TrMatrix& m, unsigned long nPlanes, const MTH_tt_Plane* planes,
                                   unsigned long nVerts, const MTH_tt_Vector3* verts, float& a, float& b) const;
};

// Branch-free min/max (fsel + frsp). Macros: an inline function using __fsel is not inlined.
#define MTH_M_f32_Max(a, b) ((float)__fsel((a) - (b), (a), (b)))
#define MTH_M_f32_Min(a, b) ((float)__fsel((a) - (b), (b), (a)))

extern char lbl_804A807C[];             // K3D heap manager
extern char lbl_804C1A18[];             // global plane block (far plane at +0x40, float at +0xA4)
extern float lbl_8054E18C;              // float constant
struct K3D_VisibilityManager;
extern K3D_VisibilityManager* lbl_8054E090;   // visibility manager
extern char __vt__18K3D_SectorBV_AABox[];
extern char __vt__18K3D_SectorBV_OOBox[];
extern char __vt__19K3D_SectorBV_Convex[];

extern "C" void fn_800403C4(void* heap, void* p);                                  // free
extern "C" void* fn_80040290(void* heap, unsigned long size);                      // alloc (temporary)
extern "C" void fn_80040488(void* heap, void* p);                                  // free (temporary)
extern "C" void* fn_80007368(void* heap);                                          // heap query
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* where);         // alloc
extern "C" float fn_80016250(float x);                                             // fabsf
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);                 // out = in * s
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
float MTH_f32_PlaneDistFromPoint(const MTH_tt_Plane* pl, const MTH_tt_Vector3* p);
void MTH_PlaneInvert(MTH_tt_Plane* dst, const MTH_tt_Plane* src);
float INT_f_PointDistFromPolygon(MTH_tt_Vector3* p, unsigned int n, MTH_tt_Vector3* poly);
void MTH_ClipPolyWithConvexVolum(const MTH_tt_Vector3* in, unsigned short nin, const MTH_tt_Plane* planes,
                                 unsigned short nplanes, MTH_tt_Vector3* out, unsigned short* nout);
void MTH_PlaneSetFrom3Points(MTH_tt_Plane* pl, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
void MTH_PlaneSetFrom2PointsAndAxis(MTH_tt_Plane* pl, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_PlaneDistFromBoxSize(const MTH_tt_Plane* pl, const MTH_tt_Vector3* h);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Abs(MTH_tt_Vector3* out, const MTH_tt_Vector3* a);
void MTH_ConvertPointListToPolyhedron(MTH_tt_Vector3* outVerts, unsigned short* nOutVerts, unsigned short* faceIdx,
                                      unsigned short* nFaceIdx, unsigned short* faceCount, unsigned short* nFaces,
                                      const MTH_tt_Vector3* pts, unsigned short nPts, unsigned short maxFaces);
void MEM_M_PushExt(unsigned long);
void MEM_M_PopExt();

// Signed distance of a point to a plane (n.p + d), through the out-of-line dot product.
inline float MTH_f32_PlaneDist(const MTH_tt_Plane* pl, const MTH_tt_Vector3& p) { return pl->d + MTH_f32_Vec3DotProduct(&pl->n, &p); }

// K3D heap temporary allocation (freed with fn_80040488).
inline void* K3D_TmpAlloc(unsigned long size) { return fn_80040290(lbl_804A807C, size); }
// K3D heap allocation in the current memory context (heap query +0x24).
inline void* K3D_Alloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
}


struct BV_GraphicRegion {
    unsigned char count;                // +0x00 number of planes
    unsigned char first;                // +0x01 index of the first plane to clip with
    unsigned char n2;                   // +0x02 plane count (copy)
    char pad03;
    MTH_tt_Plane* planes;               // +0x04 planes, 16 bytes each
    MTH_tt_Vector3* verts;              // +0x08 polygon vertices
};

struct K3D_FastOccluder {
    char pad00[6];
    unsigned char b06;                  // +0x06 1 = always inside
    char pad07[0x1D];
    MTH_tt_Plane p24;                   // +0x24
    MTH_tt_Plane p34;                   // +0x34
    MTH_tt_Plane p44;                   // +0x44
    MTH_tt_Plane p54;                   // +0x54
};

// Sector: the portal traversal calls the virtual at vtable offset 0x40 (slot 14).
class K3D_Sector {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13();
    virtual void ProcessRegion(BV_GraphicRegion* r, unsigned long flag);
    unsigned long w04;                  // +0x04
    unsigned short id08;                // +0x08
    unsigned char b0A;                  // +0x0A
    unsigned char b0B;                  // +0x0B
    unsigned char b0C;                  // +0x0C
    unsigned char b0D;                  // +0x0D
    char pad0E;
    unsigned char b0F;                  // +0x0F
    unsigned long w10, w14, w18, w1C;   // +0x10..0x1F
    K3D_Sector(unsigned short id);
};

struct K3D_VisibilityManager {
    char pad0[0x228];
    MTH_tt_Vector3 pos228;              // +0x228 viewer point
    void* p_PushVisiStack(unsigned long size);
    BV_GraphicRegion* pt_ComputePolygonGraphRegion(const MTH_tt_Vector3* poly, unsigned long n, unsigned long flag);
};

// Bounding volumes: vptr at +0, box at +4 (center or min), type at +0x10 (0 AABox, 1 OOBox, 2 Convex).
class K3D_SectorBV {
public:
    void* vptr;                         // +0x00
    MTH_tt_Vector3 v4;                  // +0x04
    unsigned long type;                 // +0x10
    float f_GetDistFromPoint(const MTH_tt_Vector3& p);
    void GetDistFromBV(const BV_BoundingVolume* bv, const MTH_tt_TrMatrix& m, float& a, float& b);
};

// Virtual view of a sector volume (vtable: +0x08 destructor, +0x0C GetDistFromPlane, +0x10 ToAABox).
class K3D_SectorBV_VT {
public:
    virtual void Destroy();
    virtual void GetDistFromPlane(const MTH_tt_Plane& pl, float& a, float& b);
    virtual void ToAABox(MTH_tt_HVecBox& out) const;
};

class K3D_SectorBV_AABox : public K3D_SectorBV {
public:
    MTH_tt_Vector3 v14;                 // +0x14 half extents
    K3D_SectorBV_AABox(const MTH_tt_Vector3& a, const MTH_tt_Vector3& b);
    float f_GetDistFromPoint(const MTH_tt_Vector3& p);
    void GetDistFromPlane(const MTH_tt_Plane& pl, float& a, float& b);
    void ToAABox(MTH_tt_HVecBox& out) const;
};

class K3D_SectorBV_OOBox : public K3D_SectorBV {
public:
    MTH_tt_Vector3 v14;                 // +0x14 scaled axis 0 (half extent * axis)
    MTH_tt_Vector3 v20;                 // +0x20 scaled axis 1
    MTH_tt_Vector3 v2c;                 // +0x2c scaled axis 2
    MTH_tt_Matrix44 mat;                // +0x38 orientation (rows 0-2 = unit axes, row 3 = translation)
    MTH_tt_Vector3 v78;                 // +0x78 half extents
    K3D_SectorBV_OOBox(const MTH_tt_Matrix44& m, const MTH_tt_Vector3& center, const MTH_tt_Vector3& ext);
    float f_GetDistFromPoint(const MTH_tt_Vector3& p);
    void GetDistFromPlane(const MTH_tt_Plane& pl, float& a, float& b);
    void ToAABox(MTH_tt_HVecBox& out) const;
};

class K3D_SectorBV_Convex : public K3D_SectorBV {
public:
    unsigned short nPlanes;             // +0x14
    unsigned short nVerts;              // +0x16
    MTH_tt_Plane* planes;               // +0x18
    MTH_tt_Vector3* verts;              // +0x1C
    K3D_SectorBV_Convex(unsigned short n, const MTH_tt_Vector3* pts);
    ~K3D_SectorBV_Convex();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    float f_GetDistFromPoint(const MTH_tt_Vector3& p);
    void GetDistFromPlane(const MTH_tt_Plane& pl, float& a, float& b);
    void ToAABox(MTH_tt_HVecBox& out) const;
};

class K3D_Portal {
public:
    unsigned short count;               // +0x00 sample point count
    unsigned char b02;                  // +0x02 portal enabled
    unsigned char b03;                  // +0x03 traversal in progress
    MTH_tt_Vector3* pts;                // +0x04 sample points (12 bytes each)
    K3D_Sector* sector;                 // +0x08 sector behind the portal
    char pad0C[0x4];
    MTH_tt_Plane plane10;               // +0x10
    MTH_tt_Vector3 center;              // +0x20
    float radius;                       // +0x2C
    ~K3D_Portal();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    int b_InGraphRegion(const BV_GraphicRegion* r);
    int b_IsInsidePlane(const MTH_tt_Plane& pl);
    int b_ComputeOccluderPlanes(const K3D_FastOccluder* occ, MTH_tt_Plane* out, unsigned int& n);
    void GoToSectorThroughPortal(const BV_GraphicRegion* region, K3D_Sector* sector,
                                 K3D_FastOccluder** occ, unsigned int nocc);
};

K3D_Portal::~K3D_Portal() {
    fn_800403C4(lbl_804A807C, pts);
}

// Portal visible through a graphic region: rejected when its bounding sphere is fully outside one region plane
// or beyond the far plane; when the sphere center is outside but within the radius, rejected only if every sample
// point is outside too.
int K3D_Portal::b_InGraphRegion(const BV_GraphicRegion* r) {
    const MTH_tt_Plane* p = r->planes;
    const MTH_tt_Plane* end = (const MTH_tt_Plane*)((char*)r->planes + r->count * 16);
    for (; p < end; p++) {
        float d = MTH_f32_PlaneDistFromPoint(p, &center);
        if (d > radius) return 0;
        if (d >= 0.0f) {
            int out = 1;
            unsigned short i;
            for (i = 0; i < count; i++) {
                if (MTH_f32_PlaneDistFromPoint(p, &pts[i]) < 0.0f) {
                    out = 0;
                    break;
                }
            }
            if (out) return 0;
        }
    }
    p = (const MTH_tt_Plane*)(lbl_804C1A18 + 0x40);
    float f2 = -MTH_f32_PlaneDistFromPoint(p, &center);
    f2 -= lbl_8054E18C;
    if (f2 > radius) return 0;
    if (f2 >= 0.0f) {
        int out = 1;
        unsigned short i;
        for (i = 0; i < count; i++) {
            if (MTH_f32_PlaneDistFromPoint(p, &pts[i]) < 0.0f) {
                out = 0;
                break;
            }
        }
        if (out) return 0;
    }
    return 1;
}

// Paired-single dot product (ps_mul / ps_madd / ps_sum0) written as asm, returns d + n.p.
float MTH_f32_PlaneDistFromPoint(const MTH_tt_Plane* pl, const MTH_tt_Vector3* p) {
    register const MTH_tt_Plane* _pl = pl;
    register const MTH_tt_Vector3* _p = p;
    asm {
        psq_l f2, 0x4(_pl), 0, 0
        psq_l f1, 0x4(_p), 0, 0
        psq_l f3, 0x0(_pl), 0, 0
        ps_mul f2, f2, f1
        psq_l f1, 0x0(_p), 0, 0
        lfs f0, 0xc(_pl)
        ps_madd f1, f3, f1, f2
        ps_sum0 f1, f1, f2, f2
        fadds f1, f0, f1
    }
}

// Portal on the inner side of a plane: bounding sphere test, then every sample point when the sphere straddles it.
int K3D_Portal::b_IsInsidePlane(const MTH_tt_Plane& pl) {
    float d = MTH_f32_PlaneDistFromPoint(&pl, &center);
    if (d > 0.0f) return 0;
    if (d > -radius && d < 0.0f) {
        for (unsigned short i = 0; i < count; i++) {
            if (MTH_f32_PlaneDistFromPoint(&pl, &pts[i]) > 0.0f) return 0;
        }
    }
    return 1;
}


int K3D_Portal::b_ComputeOccluderPlanes(const K3D_FastOccluder* occ, MTH_tt_Plane* out, unsigned int& n) {
    if (b_IsInsidePlane(occ->p24)) {
        if (occ->b06 == 1) return 1;
        int a = b_IsInsidePlane(occ->p34);
        int b = b_IsInsidePlane(occ->p44);
        int c = b_IsInsidePlane(occ->p54);
        int ab = a && b;
        if (ab && c) return 1;
        if (ab) {
            unsigned int idx = n;
            n = idx + 1;
            MTH_PlaneInvert(&out[idx], &occ->p54);
        }
        if (c) {
            if (b) {
                unsigned int idx = n;
                n = idx + 1;
                MTH_PlaneInvert(&out[idx], &occ->p34);
            } else if (a) {
                unsigned int idx = n;
                n = idx + 1;
                MTH_PlaneInvert(&out[idx], &occ->p44);
            }
        }
    }
    return 0;
}


// Paired-single asm in the body (ps_neg on x,y; fneg on z and d), as in the target.
void MTH_PlaneInvert(MTH_tt_Plane* dst, const MTH_tt_Plane* src) {
    register MTH_tt_Plane* _d = dst;
    register const MTH_tt_Plane* _s = src;
    asm {
        psq_l f2, 0x0(_s), 0, 0
        lfs f1, 0x8(_s)
        lfs f0, 0xc(_s)
        ps_neg f2, f2
        fneg f1, f1
        fneg f0, f0
        psq_st f2, 0x0(_d), 0, 0
        stfs f1, 0x8(_d)
        stfs f0, 0xc(_d)
    }
}

// Recurse into the sector behind the portal: decide from the viewer's side of the portal plane whether the portal
// is crossed (viewer within 0.1 of the polygon) or very close, clip the portal polygon by the current region and the
// occluders, build the new region (vertex order reversed when the portal's own sector is not `sec`) and let the
// sector process it.
// NONMATCHING: 98.8% register allocation only (the side flag gets r26 instead of r31, parameters shifted by one)
void K3D_Portal::GoToSectorThroughPortal(const BV_GraphicRegion* region, K3D_Sector* sec,
                                         K3D_FastOccluder** occ, unsigned int nocc) {
    unsigned int diff;
    int in25 = 0;
    int in24 = 0;
    if (b02 == 0 || b03 != 0) return;    float d = MTH_f32_PlaneDistFromPoint(&plane10, &lbl_8054E090->pos228);
    if (sector == sec) {
        if (d >= 0.0f) {
            if (INT_f_PointDistFromPolygon(&lbl_8054E090->pos228, count, pts) > 0.1f) return;
            in24 = 1;
            in25 = 1;
        } else {
            if (d > -*(float*)(lbl_804C1A18 + 0xA4)) {
                in24 = 1;
                if (d > -0.001f) in25 = 1;
            }
        }
        diff = 0;
    } else {
        if (d <= 0.0f) {
            if (INT_f_PointDistFromPolygon(&lbl_8054E090->pos228, count, pts) > 0.1f) return;
            in24 = 1;
            in25 = 1;
        } else {
            if (d < *(float*)(lbl_804C1A18 + 0xA4)) {
                in24 = 1;
                if (d < 0.001f) in25 = 1;
            }
        }
        diff = 1;
    }
    if (!in24) {
        if (!b_InGraphRegion(region)) return;
    }
    unsigned short cnt;
    unsigned int nplanes;
    MTH_tt_Plane planes[25];
    MTH_tt_Vector3 polyA[100];
    MTH_tt_Vector3 polyB[100];
    if (in25) {
        cnt = count;
        memcpy(polyA, pts, count * 12);
    } else {
        unsigned char first = region->first;
        MTH_ClipPolyWithConvexVolum(pts, count, region->planes + first, region->count - first, polyA, &cnt);
    }
    MTH_tt_Vector3* cur = polyA;
    if (cnt < 3) return;
    nplanes = 0;
    for (unsigned int i = 0; i < nocc; i++) {
        if (b_ComputeOccluderPlanes(occ[i], planes, nplanes)) return;
    }
    if (nplanes != 0) {
        MTH_ClipPolyWithConvexVolum(polyA, cnt, planes, (unsigned short)nplanes, polyB, &cnt);
        cur = polyB;
    }
    if (cnt < 3) return;
    BV_GraphicRegion* res = lbl_8054E090->pt_ComputePolygonGraphRegion(cur, cnt, diff);
    b03 = 1;
    sec->ProcessRegion(res, 1);
    b03 = 0;
}


BV_GraphicRegion* K3D_VisibilityManager::pt_ComputePolygonGraphRegion(const MTH_tt_Vector3* poly, unsigned long n,
                                                                     unsigned long flag) {
    unsigned long bytes;
    MTH_tt_Vector3* cur;
    BV_GraphicRegion* region;
    MTH_tt_Plane* pl;
    const MTH_tt_Vector3* prev;
    region = (BV_GraphicRegion*)p_PushVisiStack(0xc);
    region->count = (unsigned char)n;
    region->first = 0;
    region->planes = (MTH_tt_Plane*)p_PushVisiStack(n << 4);
    bytes = n * 12;
    region->n2 = (unsigned char)n;
    region->verts = (MTH_tt_Vector3*)p_PushVisiStack(bytes);
    if (flag != 0) {
        const MTH_tt_Vector3* src = (const MTH_tt_Vector3*)((char*)poly + bytes - 12);
        MTH_tt_Vector3* dst = region->verts;
        unsigned long k = n;
        while (k-- != 0) {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(dst++, src--);
        }
    } else {
        memcpy(region->verts, poly, bytes);
    }
    cur = region->verts;
    pl = region->planes;
    prev = (const MTH_tt_Vector3*)((char*)cur + bytes - 12);
    if (*(unsigned char*)(lbl_804C1A18 + 0xA0) == 0) {
        while (n-- != 0) {
            MTH_PlaneSetFrom3Points(pl, prev, &pos228, cur);
            prev = cur;
            pl++;
            cur++;
        }
    } else {
        const MTH_tt_Vector3* axis = (const MTH_tt_Vector3*)(lbl_804C1A18 + 0xD4);
        while (n-- != 0) {
            MTH_PlaneSetFrom2PointsAndAxis(pl, prev, cur, axis);
            prev = cur;
            pl++;
            cur++;
        }
    }
    return region;
}


// Dispatch on the volume type; each case is a tail call.
float K3D_SectorBV::f_GetDistFromPoint(const MTH_tt_Vector3& p) {
    switch (type) {
    case 0: return ((K3D_SectorBV_AABox*)this)->f_GetDistFromPoint(p);
    case 1: return ((K3D_SectorBV_OOBox*)this)->f_GetDistFromPoint(p);
    default: return ((K3D_SectorBV_Convex*)this)->f_GetDistFromPoint(p);
    }
}

// Distance range [a, b] of an object volume to this sector volume (virtual call on the object volume).
void K3D_SectorBV::GetDistFromBV(const BV_BoundingVolume* bv, const MTH_tt_TrMatrix& m, float& a, float& b) {
    switch (type) {
    case 0:
        bv->GetDistFromAABox(m, v4, ((K3D_SectorBV_AABox*)this)->v14, a, b);
        return;
    case 1:
        bv->GetDistFromOOBox(m, ((K3D_SectorBV_OOBox*)this)->mat, ((K3D_SectorBV_OOBox*)this)->v78, a, b);
        return;
    default: {
        K3D_SectorBV_Convex* c = (K3D_SectorBV_Convex*)this;
        bv->GetDistFromConvex(m, c->nPlanes, c->planes, c->nVerts, c->verts, a, b);
        return;
    }
    }
}

// out = (v, 1) * m: point transform by a row-major 4x4 matrix (rows 0-2 rotation, row 3 translation).
// Hand-written paired-single asm with fixed registers.
#define MTH_M_Matrix44Vec3MulPoint(o, m, v) {                                                              \
    register MTH_tt_Vector3* _o = (o); register const MTH_tt_Matrix44* _m = (m);                            \
    register const MTH_tt_Vector3* _v = (v);                                                                \
    asm {                                                                                                   \
        psq_l f7, 0(_v), 0, 0; psq_l f6, 8(_v), 1, 0;                                                       \
        psq_l f3, 0(_m), 0, 0; psq_l f5, 0x20(_m), 0, 0; ps_muls0 f2, f3, f7;                               \
        psq_l f3, 0x10(_m), 0, 0; psq_l f0, 0x30(_m), 0, 0;                                                 \
        ps_madds1 f4, f3, f7, f2; ps_madds0 f2, f5, f6, f4; ps_add f4, f2, f0; psq_st f4, 0(_o), 0, 0;     \
        psq_l f4, 8(_m), 1, 0; psq_l f2, 0x18(_m), 1, 0; psq_l f0, 0x38(_m), 1, 0;                         \
        ps_merge00 f3, f4, f2; psq_l f2, 0x28(_m), 1, 0; ps_mul f4, f7, f3; ps_mul f3, f6, f2;             \
        ps_sum0 f2, f4, f2, f4; ps_add f2, f3, f2; ps_add f0, f2, f0; psq_st f0, 8(_o), 1, 0                \
    } }

// 4x4 matrix copy, two paired-single loads/stores per row.
#define MTH_M_Matrix44Copy(d, s) {                                                                          \
    register MTH_tt_Matrix44* _d = (d); register const MTH_tt_Matrix44* _s = (s);                          \
    asm {                                                                                                   \
        psq_l f1, 0x00(_s), 0, 0; psq_l f0, 0x08(_s), 0, 0; psq_st f0, 0x08(_d), 0, 0; psq_st f1, 0x00(_d), 0, 0; \
        psq_l f1, 0x10(_s), 0, 0; psq_l f0, 0x18(_s), 0, 0; psq_st f0, 0x18(_d), 0, 0; psq_st f1, 0x10(_d), 0, 0; \
        psq_l f1, 0x20(_s), 0, 0; psq_l f0, 0x28(_s), 0, 0; psq_st f0, 0x28(_d), 0, 0; psq_st f1, 0x20(_d), 0, 0; \
        psq_l f1, 0x30(_s), 0, 0; psq_l f0, 0x38(_s), 0, 0; psq_st f0, 0x38(_d), 0, 0; psq_st f1, 0x30(_d), 0, 0  \
    } }

// NONMATCHING: 80.5% logic and every asm instruction match; the target interleaves the vptr/type stores, the
// saved-register moves and the ext.x load into the asm sequence (asm kept in order, C scheduled around it), which
// neither optimizewithasm on (asm reordered) nor off (C not interleaved) reproduces. Also tried (D0074 follow-up):
// register-float operands, one asm block per instruction, GCC-style __asm__ (volatile or not), #pragma volatileasm,
// always_inline wrappers, scheduling pragmas, stores moved after the transform: none keeps the asm order AND interleaves C.
#pragma optimizewithasm off
// Oriented box from a placement matrix, a local center and half extents: world center, scaled axes, matrix copy.
K3D_SectorBV_OOBox::K3D_SectorBV_OOBox(const MTH_tt_Matrix44& m, const MTH_tt_Vector3& center,
                                       const MTH_tt_Vector3& ext) {
    vptr = (void*)__vt__18K3D_SectorBV_OOBox;
    type = 1;
    MTH_M_Matrix44Vec3MulPoint(&v4, &m, &center);
    fn_80015FD4(&v14, (const MTH_tt_Vector3*)m.m[0], ext.x);
    fn_80015FD4(&v20, (const MTH_tt_Vector3*)m.m[1], ext.y);
    fn_80015FD4(&v2c, (const MTH_tt_Vector3*)m.m[2], ext.z);
    MTH_M_Matrix44Copy(&mat, &m);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&v78, &ext);
}
#pragma optimizewithasm reset

// Distance range of the oriented box to a plane: center distance +- projected half extents.
void K3D_SectorBV_OOBox::GetDistFromPlane(const MTH_tt_Plane& pl, float& a, float& b) {
    float d = MTH_f32_PlaneDist(&pl, v4);
    float s = fn_80016250(MTH_f32_Vec3DotProduct(&pl.n, &v14));
    s += fn_80016250(MTH_f32_Vec3DotProduct(&pl.n, &v20));
    s += fn_80016250(MTH_f32_Vec3DotProduct(&pl.n, &v2c));
    a = d + s;
    b = d - s;
}

// Distance from a point to the box: largest per-axis excess over the half extents (negative inside).
float K3D_SectorBV_OOBox::f_GetDistFromPoint(const MTH_tt_Vector3& p) {
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3 t;
    fn_80010CE0(&tmp, &v4, &p);
    t.x = MTH_f32_Vec3DotProduct(&tmp, (const MTH_tt_Vector3*)mat.m[0]);
    t.y = MTH_f32_Vec3DotProduct(&tmp, (const MTH_tt_Vector3*)mat.m[1]);
    t.z = MTH_f32_Vec3DotProduct(&tmp, (const MTH_tt_Vector3*)mat.m[2]);
    t.x = fn_80016250(t.x);
    t.y = fn_80016250(t.y);
    t.z = fn_80016250(t.z);
    fn_80010CE0(&t, &t, &v78);
    float m = MTH_M_f32_Max(t.x, t.y);
    return MTH_M_f32_Max(m, t.z);
}

K3D_SectorBV_AABox::K3D_SectorBV_AABox(const MTH_tt_Vector3& a, const MTH_tt_Vector3& b) {
    vptr = (void*)__vt__18K3D_SectorBV_AABox;
    type = 0;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&v4, &a);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&v14, &b);
}

void K3D_SectorBV_AABox::GetDistFromPlane(const MTH_tt_Plane& pl, float& a, float& b) {
    float c = MTH_f32_Vec3DotProduct(&pl.n, &v4);
    float f31 = pl.d + c;
    float size = MTH_f32_PlaneDistFromBoxSize(&pl, &v14);
    a = f31 + size;
    b = f31 - size;
}

// Distance from a point to the box: largest per-axis excess over the half extents (negative inside).
float K3D_SectorBV_AABox::f_GetDistFromPoint(const MTH_tt_Vector3& p) {
    MTH_tt_Vector3 t;
    fn_80010CE0(&t, &v4, &p);
    t.x = fn_80016250(t.x);
    t.y = fn_80016250(t.y);
    t.z = fn_80016250(t.z);
    fn_80010CE0(&t, &t, &v14);
    float m = MTH_M_f32_Max(t.x, t.y);
    return MTH_M_f32_Max(m, t.z);
}

// Convex hull of a point list: hull vertices + one plane per face (from 3 face vertices), center from the bounds.
K3D_SectorBV_Convex::K3D_SectorBV_Convex(unsigned short n, const MTH_tt_Vector3* pts) {
    vptr = (void*)__vt__19K3D_SectorBV_Convex;
    type = 2;
    MTH_tt_Vector3* hull = (MTH_tt_Vector3*)K3D_TmpAlloc(n * 12);
    unsigned short* faceIdx = (unsigned short*)K3D_TmpAlloc(2000);
    unsigned short* faceCount = (unsigned short*)K3D_TmpAlloc(0x40);
    unsigned short nFaceIdx;
    MTH_ConvertPointListToPolyhedron(hull, &nVerts, faceIdx, &nFaceIdx, faceCount, &nPlanes, pts, n, 0x20);
    MEM_M_PushExt(1);
    verts = (MTH_tt_Vector3*)K3D_Alloc(nVerts * 12);
    memcpy(verts, hull, nVerts * 12);
    planes = (MTH_tt_Plane*)K3D_Alloc(nPlanes * 16);
    unsigned short* f = faceIdx;
    for (unsigned long i = 0; i < nPlanes; i++) {
        MTH_PlaneSetFrom3Points(&planes[i], &verts[f[0]], &verts[f[2]], &verts[f[1]]);
        f += faceCount[i];
    }
    MTH_tt_HVecBox box;
    ((K3D_SectorBV_VT*)this)->ToAABox(box);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&v4, &box.c);
    MEM_M_PopExt();
    fn_80040488(lbl_804A807C, hull);
    fn_80040488(lbl_804A807C, faceIdx);
    fn_80040488(lbl_804A807C, faceCount);
}

K3D_SectorBV_Convex::~K3D_SectorBV_Convex() {
    vptr = (void*)__vt__19K3D_SectorBV_Convex;
    if (planes != 0) fn_800403C4(lbl_804A807C, planes);
    if (verts != 0) fn_800403C4(lbl_804A807C, verts);
}

// Signed distance range of the convex hull vertices to a plane: a = max, b = min.
void K3D_SectorBV_Convex::GetDistFromPlane(const MTH_tt_Plane& pl, float& a, float& b) {
    float mn, mx;
    mx = pl.d + MTH_f32_Vec3DotProduct(&pl.n, &verts[0]);
    mn = mx;
    for (unsigned long i = 1; i < nVerts; i++) {
        float v = pl.d + MTH_f32_Vec3DotProduct(&pl.n, &verts[i]);
        mn = MTH_M_f32_Min(mn, v);
        mx = MTH_M_f32_Max(v, mx);
    }
    a = mx;
    b = mn;
}

// Distance from a point to the convex volume: largest signed distance to its face planes.
float K3D_SectorBV_Convex::f_GetDistFromPoint(const MTH_tt_Vector3& p) {
    float d = MTH_f32_PlaneDist(planes, p);
    for (unsigned long i = 1; i < nPlanes; i++) {
        float v = MTH_f32_PlaneDist(&planes[i], p);
        d = MTH_M_f32_Max(v, d);
    }
    return d;
}

void K3D_SectorBV_AABox::ToAABox(MTH_tt_HVecBox& out) const {
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)&out, &v4);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.h, &v14);
}

void K3D_SectorBV_OOBox::ToAABox(MTH_tt_HVecBox& out) const {
    MTH_tt_Vector3 t1, t2, t3;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.c, &v4);
    MTH_Vec3Abs(&t1, &v14);
    MTH_Vec3Abs(&t2, &v20);
    MTH_Vec3Abs(&t3, &v2c);
    MTH_Vec3Add(&out.h, &t1, &t2);
    MTH_Vec3Add(&out.h, &out.h, &t3);
}

void MTH_Vec3Abs(MTH_tt_Vector3* out, const MTH_tt_Vector3* a) {
    out->x = fn_80016250(a->x);
    out->y = fn_80016250(a->y);
    out->z = fn_80016250(a->z);
}

// Component-wise min / max of two vectors: paired-single asm (ps_sub + ps_sel) with fixed registers.
#define MTH_M_Vec3Min(d, a, b) {                                                                            \
    register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _a = (a);                             \
    register const MTH_tt_Vector3* _b = (b);                                                                \
    asm {                                                                                                   \
        psq_l f5, 0(_a), 0, 0; psq_l f2, 8(_a), 1, 0; psq_l f4, 0(_b), 0, 0; psq_l f1, 8(_b), 1, 0;       \
        ps_sub f3, f5, f4; ps_sub f0, f2, f1; ps_sel f3, f3, f4, f5; ps_sel f0, f0, f1, f2;                \
        psq_st f3, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0                                                      \
    } }
#define MTH_M_Vec3Max(d, a, b) {                                                                            \
    register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _a = (a);                             \
    register const MTH_tt_Vector3* _b = (b);                                                                \
    asm {                                                                                                   \
        psq_l f7, 0(_a), 0, 0; psq_l f6, 8(_a), 1, 0; psq_l f3, 0(_b), 0, 0; psq_l f1, 8(_b), 1, 0;       \
        ps_sub f2, f7, f3; ps_sub f0, f6, f1; ps_sel f2, f2, f7, f3; ps_sel f0, f0, f6, f1;                \
        psq_st f2, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0                                                      \
    } }

// Axis-aligned bounds of the hull vertices, as center + half extents.
void K3D_SectorBV_Convex::ToAABox(MTH_tt_HVecBox& out) const {
    if (verts != 0) {
        MTH_tt_Vector3 mn, mx;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&mx, __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&mn, verts));
        for (unsigned long i = 1; i < nVerts; i++) {
            MTH_M_Vec3Min(&mn, &mn, &verts[i]);
            MTH_M_Vec3Max(&mx, &mx, &verts[i]);
        }
        MTH_Vec3Add(&out.c, &mn, &mx);
        fn_80015FD4(&out.c, &out.c, 0.5f);
        fn_80010CE0(&out.h, &mx, &out.c);
    }
}


K3D_Sector::K3D_Sector(unsigned short id) {
    w14 = 0;
    w18 = 0;
    w1C = 0;
    b0B = 0;
    w04 = 0;
    id08 = id;
    w10 = 0;
    b0A = 1;
    b0C = 0;
    b0D = 0;
    b0F = 0;
}
