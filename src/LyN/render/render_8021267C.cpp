// K3D portal and sector-volume code at 0x8021267C-0x80213950: K3D_Portal (destructor, region/plane tests,
// occluder planes, traversal into the sector behind it), K3D_VisibilityManager::pt_ComputePolygonGraphRegion,
// the K3D_SectorBV family (AABox / OOBox / Convex bounding volumes: distance queries, ToAABox, ctors) and
// the K3D_Sector constructor.
#include "LyN/lyn.h"

struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };     // 16 bytes: normal + distance
struct MTH_tt_HVecBox { MTH_tt_Vector3 c; MTH_tt_Vector3 h; };   // center + half extents
struct MTH_tt_TrMatrix;
struct BV_BoundingVolume;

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
    long type;                          // +0x10
    float f_GetDistFromPoint(const MTH_tt_Vector3& p);
    void GetDistFromBV(const BV_BoundingVolume* bv, const MTH_tt_TrMatrix& m, float& a, float& b);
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
    MTH_tt_Vector3 v38;                 // +0x38 unit axis 0
    char pad44[0x4];
    MTH_tt_Vector3 v48;                 // +0x48 unit axis 1
    char pad54[0x4];
    MTH_tt_Vector3 v58;                 // +0x58 unit axis 2
    char pad64[0x4];
    MTH_tt_Vector3 v68;                 // +0x68
    char pad74[0x4];
    MTH_tt_Vector3 v78;                 // +0x78 half extents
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

// NONMATCHING: 98% constant pool (lbl_8054F060 vs literal 0.0f) and register order of the flag/counter
int K3D_Portal::b_InGraphRegion(const BV_GraphicRegion* r) {
    const MTH_tt_Plane* p = r->planes;
    const MTH_tt_Plane* end = (const MTH_tt_Plane*)((char*)r->planes + r->count * 16);
    for (; p < end; p++) {
        float d = MTH_f32_PlaneDistFromPoint(p, &center);
        if (d > radius) return 0;
        if (d >= 0.0f) continue;
        {
            unsigned short i;
            int none = 1;
            for (i = 0; i < count; i++) {
                if (MTH_f32_PlaneDistFromPoint(p, &pts[i]) < 0.0f) {
                    none = 0;
                    break;
                }
            }
            if (none) return 0;
        }
    }
    const MTH_tt_Plane* e = (const MTH_tt_Plane*)(lbl_804C1A18 + 0x40);
    float t = -MTH_f32_PlaneDistFromPoint(e, &center);
    float f2 = t - lbl_8054E18C;
    if (f2 > radius) return 0;
    if (f2 < 0.0f) {
        unsigned short i;
        int inside = 1;
        for (i = 0; i < count; i++) {
            if (MTH_f32_PlaneDistFromPoint(e, &pts[i]) < 0.0f) {
                inside = 0;
                break;
            }
        }
        if (inside) return 0;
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

// NONMATCHING: 91% branch polarity of the d <= -radius test (cror vs ble)
int K3D_Portal::b_IsInsidePlane(const MTH_tt_Plane& pl) {
    float d = MTH_f32_PlaneDistFromPoint(&pl, &center);
    if (d > 0.0f) return 0;
    if (!(d > -radius)) return 1;
    if (!(d < 0.0f)) return 1;
    for (unsigned short i = 0; i < count; i++) {
        if (MTH_f32_PlaneDistFromPoint(&pl, &pts[i]) > 0.0f) return 0;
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

// NONMATCHING: 94% block layout of the flag setup and register allocation
void K3D_Portal::GoToSectorThroughPortal(const BV_GraphicRegion* region, K3D_Sector* sec,
                                         K3D_FastOccluder** occ, unsigned int nocc) {
    int in25 = 0;
    int in24 = 0;
    if (b02 == 0) return;
    if (b03 != 0) return;
    unsigned int diff;
    float d = MTH_f32_PlaneDistFromPoint(&plane10, &lbl_8054E090->pos228);
    if (sector == sec) {
        if (d < 0.0f) {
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
        if (d > 0.0f) {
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
    unsigned int nplanes = 0;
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
    if (cnt < 3) return;
    for (unsigned int i = 0; i < nocc; i++) {
        if (b_ComputeOccluderPlanes(occ[i], planes, nplanes)) return;
    }
    MTH_tt_Vector3* cur = polyA;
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


// NONMATCHING: 91% register allocation of the plane and vertex loops
BV_GraphicRegion* K3D_VisibilityManager::pt_ComputePolygonGraphRegion(const MTH_tt_Vector3* poly, unsigned long n,
                                                                     unsigned long flag) {
    BV_GraphicRegion* region = (BV_GraphicRegion*)p_PushVisiStack(0xc);
    region->count = (unsigned char)n;
    region->first = 0;
    region->planes = (MTH_tt_Plane*)p_PushVisiStack(n << 4);
    unsigned long bytes = n * 12;
    region->n2 = (unsigned char)n;
    region->verts = (MTH_tt_Vector3*)p_PushVisiStack(bytes);
    if (flag != 0) {
        MTH_tt_Vector3* dst = region->verts;
        const MTH_tt_Vector3* src = (const MTH_tt_Vector3*)((char*)poly + bytes - 12);
        for (unsigned long k = n; k != 0; k--) {
            MTH_tt_Vector3* d = dst;
            const MTH_tt_Vector3* s = src;
            dst++;
            src--;
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(d, s);
        }
    } else {
        memcpy(region->verts, poly, bytes);
    }
    const MTH_tt_Vector3* cur = region->verts;
    MTH_tt_Plane* pl = region->planes;
    const MTH_tt_Vector3* prev = (const MTH_tt_Vector3*)((char*)region->verts + bytes - 12);
    if (*(unsigned char*)(lbl_804C1A18 + 0xA0) == 0) {
        for (unsigned long k = n; k != 0; k--) {
            MTH_PlaneSetFrom3Points(pl, prev, &pos228, cur);
            prev = cur;
            pl++;
            cur++;
        }
    } else {
        const MTH_tt_Vector3* axis = (const MTH_tt_Vector3*)(lbl_804C1A18 + 0xD4);
        for (unsigned long k = n; k != 0; k--) {
            MTH_PlaneSetFrom2PointsAndAxis(pl, prev, cur, axis);
            prev = cur;
            pl++;
            cur++;
        }
    }
    return region;
}


// NONMATCHING: 43% dispatch layout (target uses a bare b trampoline per branch)
float K3D_SectorBV::f_GetDistFromPoint(const MTH_tt_Vector3& p) {
    if (type == 0) return ((K3D_SectorBV_AABox*)this)->f_GetDistFromPoint(p);
    if (type == 1) return ((K3D_SectorBV_OOBox*)this)->f_GetDistFromPoint(p);
    return ((K3D_SectorBV_Convex*)this)->f_GetDistFromPoint(p);
}

// NONMATCHING: 64% argument register layout of the virtual dispatch
void K3D_SectorBV::GetDistFromBV(const BV_BoundingVolume* bv, const MTH_tt_TrMatrix& m, float& a, float& b) {
    typedef void (*VfBox)(const void* self, const void* m, const void* p, const void* q, float* r);
    typedef void (*VfConvex)(const void* self, const void* m, unsigned short n1, const void* p1,
                             unsigned short n2, const void* p2, float* r, float* s);
    void** vt = *(void***)((char*)bv + 4);
    if (type == 0) {
        ((VfBox)vt[8])(bv, &m, &v4, &((K3D_SectorBV_AABox*)this)->v14, &a);
    } else if (type == 1) {
        ((VfBox)vt[9])(bv, &m, &((K3D_SectorBV_OOBox*)this)->v38, &((K3D_SectorBV_OOBox*)this)->v78, &a);
    } else {
        K3D_SectorBV_Convex* c = (K3D_SectorBV_Convex*)this;
        ((VfConvex)vt[10])(bv, &m, c->nPlanes, c->planes, c->nVerts, c->verts, &a, &b);
    }
}

// OOBox ctor (0x80212F4C, 288 bytes of paired-single matrix code): not attempted, missing.

// NONMATCHING: 95% fabs/add ordering
void K3D_SectorBV_OOBox::GetDistFromPlane(const MTH_tt_Plane& pl, float& a, float& b) {
    const MTH_tt_Vector3* n = &pl.n;
    float c = MTH_f32_Vec3DotProduct(n, &v4);
    float f30 = pl.d + c;
    float f31 = MTH_f32_Vec3DotProduct(n, &v14);
    f31 = fn_80016250(f31);
    f31 = f31 + fn_80016250(MTH_f32_Vec3DotProduct(n, &v20));
    f31 = f31 + fn_80016250(MTH_f32_Vec3DotProduct(n, &v2c));
    a = f30 + f31;
    b = f30 - f31;
}

// NONMATCHING: 81% max over three components compiled with branches
float K3D_SectorBV_OOBox::f_GetDistFromPoint(const MTH_tt_Vector3& p) {
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3 t;
    fn_80010CE0(&tmp, &v4, &p);
    t.x = MTH_f32_Vec3DotProduct(&tmp, &v38);
    t.y = MTH_f32_Vec3DotProduct(&tmp, &v48);
    t.z = MTH_f32_Vec3DotProduct(&tmp, &v58);
    t.x = fn_80016250(t.x);
    t.y = fn_80016250(t.y);
    t.z = fn_80016250(t.z);
    fn_80010CE0(&t, &t, &v78);
    float f2 = (t.x >= t.y) ? t.x : t.y;
    return (f2 >= t.z) ? f2 : t.z;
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

// NONMATCHING: 75% max over three components compiled with branches
float K3D_SectorBV_AABox::f_GetDistFromPoint(const MTH_tt_Vector3& p) {
    MTH_tt_Vector3 t;
    fn_80010CE0(&t, &v4, &p);
    t.x = fn_80016250(t.x);
    t.y = fn_80016250(t.y);
    t.z = fn_80016250(t.z);
    fn_80010CE0(&t, &t, &v14);
    float f2 = (t.x >= t.y) ? t.x : t.y;
    return (f2 >= t.z) ? f2 : t.z;
}

K3D_SectorBV_Convex::~K3D_SectorBV_Convex() {
    vptr = (void*)__vt__19K3D_SectorBV_Convex;
    if (planes != 0) fn_800403C4(lbl_804A807C, planes);
    if (verts != 0) fn_800403C4(lbl_804A807C, verts);
}

// NONMATCHING: 64% min/max uses branches, target uses fsel
void K3D_SectorBV_Convex::GetDistFromPlane(const MTH_tt_Plane& pl, float& a, float& b) {
    float f30 = pl.d + MTH_f32_Vec3DotProduct(&pl.n, &verts[0]);
    float f31 = f30;
    for (unsigned long i = 1; i < nVerts; i++) {
        float v = pl.d + MTH_f32_Vec3DotProduct(&pl.n, &verts[i]);
        f31 = (f31 - v >= 0.0f) ? v : f31;
        f30 = (v - f30 >= 0.0f) ? v : f30;
    }
    a = f30;
    b = f31;
}

// NONMATCHING: 63% plane max uses branches, target uses fsel
float K3D_SectorBV_Convex::f_GetDistFromPoint(const MTH_tt_Vector3& p) {
    float f31 = planes[0].d + MTH_f32_Vec3DotProduct(&planes[0].n, &p);
    for (unsigned long i = 1; i < nPlanes; i++) {
        float v = planes[i].d + MTH_f32_Vec3DotProduct(&planes[i].n, &p);
        f31 = (v - f31 >= 0.0f) ? v : f31;
    }
    return f31;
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

// NONMATCHING: 0% target min/max is paired-single (ps_sel) on the vertex loop, not reproduced
void K3D_SectorBV_Convex::ToAABox(MTH_tt_HVecBox& out) const {
    if (verts == 0) return;
    MTH_tt_Vector3 mn, mx;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&mn, verts);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&mx, &mn);
    for (unsigned long i = 1; i < nVerts; i++) {
        const MTH_tt_Vector3* v = &verts[i];
        mn.x = (mn.x - v->x >= 0.0f) ? v->x : mn.x;
        mn.y = (mn.y - v->y >= 0.0f) ? v->y : mn.y;
        mn.z = (mn.z - v->z >= 0.0f) ? v->z : mn.z;
        mx.x = (mx.x - v->x >= 0.0f) ? mx.x : v->x;
        mx.y = (mx.y - v->y >= 0.0f) ? mx.y : v->y;
        mx.z = (mx.z - v->z >= 0.0f) ? mx.z : v->z;
    }
    MTH_Vec3Add((MTH_tt_Vector3*)&out, &mn, &mx);
    fn_80015FD4((MTH_tt_Vector3*)&out, (MTH_tt_Vector3*)&out, 0.5f);
    fn_80010CE0(&out.h, &mx, (MTH_tt_Vector3*)&out);
}

// Convex ctor (0x80213358, 456 bytes: plane list from MTH_ConvertPointListToPolyhedron): not attempted, missing.

// NONMATCHING: 41% store order and register of the zero constant
K3D_Sector::K3D_Sector(unsigned short id) {
    w04 = 0;
    id08 = id;
    b0A = 1;
    b0B = 0;
    b0C = 0;
    b0D = 0;
    b0F = 0;
    w10 = 0;
    w14 = 0;
    w18 = 0;
    w1C = 0;
}
