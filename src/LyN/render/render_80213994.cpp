// K3D sector code at 0x80213994-0x80215068: K3D_Sector bounding volumes (OOBox / AABox / Convex), direct
// sector links (TOOvector<K3D_Sector_Link> at +0x14), BSP node ownership, polygon and plane construction,
// region/occluder clipping, plus K3D_VisibilityManager::ComputeBestBSPDirPlane.
// Containers: TOOvector {data, count, maxSize} at +0/+4/+8; K3D_Sector: bv at +0x10, flags at +0x0E/+0x0F.
#include "LyN/lyn.h"

struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };     // 16 bytes: normal + distance
struct MTH_tt_HVecBox { MTH_tt_Vector3 c; MTH_tt_Vector3 h; };

struct BV_GraphicRegion {
    unsigned char count;                // +0x00 number of planes
    unsigned char first;                // +0x01 index of the first plane to clip with
    unsigned char n2;                   // +0x02 vertex count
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

struct K3D_Sector;
struct K3D_VisibilityManager;

void MTH_PlaneInvert(MTH_tt_Plane* dst, const MTH_tt_Plane* src);
void MTH_ClipPolyWithConvexVolum(const MTH_tt_Vector3* in, unsigned short nin, const MTH_tt_Plane* planes,
                                 unsigned short nplanes, MTH_tt_Vector3* out, unsigned short* nout);
extern "C" int fn_8003BD54(const void* a, const void* b, unsigned long n);

// Global plane / cull settings block (sibling: render_8021267C.cpp uses the same label).
struct K3D_CullSettings {
    char pad00[0xA0];
    unsigned char flagA0;               // +0xA0 0 = direction-scaled path
    char padA1[0x3];
    float fA4;                          // +0xA4
    float fA8;                          // +0xA8
    char padAC[0x28];
    MTH_tt_Vector3 vD4;                 // +0xD4 reference direction
    char padE0[0x4];
    MTH_tt_Vector3 vE4;                 // +0xE4 reference point
};

struct K3D_HeapMgr { char pad00[0x24]; unsigned long flags24; };

extern char lbl_804A807C[0x480];        // K3D heap manager
extern K3D_CullSettings lbl_804C1A18;   // global plane / cull settings block
extern K3D_VisibilityManager* lbl_8054E090;

extern "C" void fn_800403C4(void* heap, void* p);                                   // free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);              // realloc
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);  // alloc
extern "C" K3D_HeapMgr* fn_80007368(void* heap);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void qsort(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*));
extern "C" void fn_80015FD4(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src, float s);   // vector scale
extern "C" void fn_80010CE0(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);  // a - b
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                                       // zero vector
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" float fn_800D65D8(float x);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" MTH_tt_Plane* __as__12MTH_tt_PlaneFRC12MTH_tt_Plane(MTH_tt_Plane* d, const MTH_tt_Plane* s);
extern "C" void* __ct__18K3D_SectorBV_AABoxFRC14MTH_tt_Vector3RC14MTH_tt_Vector3(void* self, const MTH_tt_Vector3* c, const MTH_tt_Vector3* h);
extern "C" void* __ct__19K3D_SectorBV_ConvexFUsPC14MTH_tt_Vector3(void* self, unsigned short n, const MTH_tt_Vector3* pts);
extern "C" void* __ct__18K3D_SectorBV_OOBoxFRC15MTH_tt_Matrix44RC14MTH_tt_Vector3RC14MTH_tt_Vector3(void* self, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* c, const MTH_tt_Vector3* h);

void MEM_M_PushExt(unsigned long size);
void MEM_M_PopExt();
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_PlaneDistFromBoxSize(const MTH_tt_Plane* pl, const MTH_tt_Vector3* h);
void MTH_PlaneSetFrom2PointsAndAxis(MTH_tt_Plane* pl, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* axis);
void MTH_ConvertPointListToPolygon(MTH_tt_Vector3* out, unsigned short* nout, const MTH_tt_Vector3* pts, unsigned short n, float eps);

// Allocation through the K3D heap (flags come from the manager at +0x24).
inline void* K3D_Alloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, fn_80007368(lbl_804A807C)->flags24);
}

inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free (delete flag in dtors)

// Vector with a delete-flag destructor: the element storage comes from the K3D heap.
template <class T, class U, int N>
struct TOOvector {
    T* data;                      // +0
    unsigned long count;          // +4
    unsigned long maxSize;        // +8
    ~TOOvector();
    int SetMaxSize(U n);
};

template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) count = n;
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) return 0;
        data = p;
        maxSize = n;
    }
    return 1;
}

// {sector, portal} pair, 8 bytes.
struct K3D_Sector_Link {
    K3D_Sector* sector;           // +0
    void* portal;                 // +4 (K3D_Portal*)
    K3D_Sector_Link();
    ~K3D_Sector_Link();
};

// Bounding volume base: vtable slot 0 = deleting dtor, slot 1 = plane range query.
struct K3D_SectorBV {
    virtual ~K3D_SectorBV();
    virtual void vf01(const MTH_tt_Plane* pl, float* lo, float* hi);
};

struct K3D_SectorBV_OOBox {
    ~K3D_SectorBV_OOBox();
};

struct K3D_SectorBSP_Node {
    unsigned long kind;           // +0 0 = inner node (children at +4/+8), else leaf
    union {
        K3D_SectorBSP_Node* child4;   // +4 inner: front child
        unsigned long count4;         // +4 leaf: sector count
    };
    void* p8;                     // +8 inner: back child (pointer slot), leaf: sector list buffer
    MTH_tt_Plane plane;           // +0xC inner: split plane
    K3D_SectorBSP_Node();
    ~K3D_SectorBSP_Node();
};

extern MTH_tt_Vector3 lbl_8042B780[5];   // 5 base split directions

class K3D_Sector {
public:
    virtual ~K3D_Sector();                          // slot 0
    virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13();
    virtual void ProcessRegion(BV_GraphicRegion* r, unsigned long flag);   // slot 14

    char pad04[0xA];
    unsigned char bE;             // +0x0E
    unsigned char bF;             // +0x0F
    K3D_SectorBV* bv;             // +0x10
    TOOvector<K3D_Sector_Link, unsigned long, 0> links;   // +0x14

    void SetSectorBV_OOBox(const MTH_tt_Matrix44& m, const MTH_tt_Vector3& mn, const MTH_tt_Vector3& mx);
    void SetSectorBV_AABox(const MTH_tt_Vector3& mn, const MTH_tt_Vector3& mx);
    void SetSectorBV_Convex(unsigned short n, const MTH_tt_Vector3* pts);
    BV_GraphicRegion* pt_OptimizeGraphRegionForSector(BV_GraphicRegion* r);
    void ProcessDirectSectorLinks(BV_GraphicRegion* r);
    void AddDirectSectorLink(K3D_Sector* s);
    void RemoveDirectSectorLink(K3D_Sector* s);
    void ComputeRegionPolygon(MTH_tt_Vector3* out, unsigned int& n, BV_GraphicRegion* r);
    void ComputePolygonPlanes(MTH_tt_Plane* planes, MTH_tt_Vector3* pts, unsigned int n);
    BV_GraphicRegion* pt_ApplyOccluders(BV_GraphicRegion* region, MTH_tt_HVecBox& box, K3D_FastOccluder** occs, unsigned int nocc, unsigned int& outN);
    int b_IsInsidePlane(MTH_tt_Plane& pl, MTH_tt_HVecBox& box);
    BV_GraphicRegion* pt_OptimizeGraphRegionForSubSector(BV_GraphicRegion* r, MTH_tt_HVecBox& box);
};

struct K3D_VisibilityManager {
    void* p_PushVisiStack(unsigned long size);
    BV_GraphicRegion* pt_ComputePolygonGraphRegion(const MTH_tt_Vector3* poly, unsigned long n, unsigned long flag);
    void ComputeBestBSPDirPlane(MTH_tt_Vector3& dir, unsigned long n, K3D_Sector** sectors, MTH_tt_Plane& plane, float& outF);
    void ComputeSectorBSP(K3D_SectorBSP_Node*& node, unsigned long n, K3D_Sector** sectors);
};

// ---- TOOvector<K3D_Sector_Link> / SetSectorBV ---------------------------------------------------------

K3D_Sector::~K3D_Sector() {
    if (bv) delete bv;
}

// NONMATCHING: 74.9% frame layout and register allocation (matrix copy and row normalise order)
void K3D_Sector::SetSectorBV_OOBox(const MTH_tt_Matrix44& m, const MTH_tt_Vector3& mn, const MTH_tt_Vector3& mx) {
    MEM_M_PushExt(1);
    if (bv) delete bv;
    float mag[3];
    MTH_tt_Vector3 h;
    MTH_tt_Vector3 c;
    MTH_Vec3Add(&c, &mn, &mx);
    fn_80015FD4(&c, &c, 0.5f);
    fn_80010CE0(&h, &mx, &c);
    mag[0] = PSVECMag((const MTH_tt_Vector3*)m.m[0]);
    mag[1] = PSVECMag((const MTH_tt_Vector3*)m.m[1]);
    mag[2] = PSVECMag((const MTH_tt_Vector3*)m.m[2]);
    h.x = h.x * mag[0];
    h.y = h.y * mag[1];
    h.z = h.z * mag[2];
    MTH_tt_Matrix44 mm = m;
    fn_80015FD4((MTH_tt_Vector3*)mm.m[0], (MTH_tt_Vector3*)mm.m[0], fn_800D65D8(mag[0]));
    fn_80015FD4((MTH_tt_Vector3*)mm.m[1], (MTH_tt_Vector3*)mm.m[1], fn_800D65D8(mag[1]));
    fn_80015FD4((MTH_tt_Vector3*)mm.m[2], (MTH_tt_Vector3*)mm.m[2], fn_800D65D8(mag[2]));
    void* mem = K3D_Alloc(0x84);
    if (mem) mem = __ct__18K3D_SectorBV_OOBoxFRC15MTH_tt_Matrix44RC14MTH_tt_Vector3RC14MTH_tt_Vector3(mem, &mm, &c, &h);
    bv = (K3D_SectorBV*)mem;
    MEM_M_PopExt();
}

void K3D_Sector::SetSectorBV_AABox(const MTH_tt_Vector3& mn, const MTH_tt_Vector3& mx) {
    MEM_M_PushExt(1);
    if (bv) delete bv;
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 h;
    MTH_Vec3Add(&c, &mn, &mx);
    fn_80015FD4(&c, &c, 0.5f);
    fn_80010CE0(&h, &mx, &c);
    void* mem = K3D_Alloc(0x20);
    if (mem) mem = __ct__18K3D_SectorBV_AABoxFRC14MTH_tt_Vector3RC14MTH_tt_Vector3(mem, &c, &h);
    bv = (K3D_SectorBV*)mem;
    MEM_M_PopExt();
}

void K3D_Sector::SetSectorBV_Convex(unsigned short n, const MTH_tt_Vector3* pts) {
    MEM_M_PushExt(1);
    if (bv) delete bv;
    void* mem = K3D_Alloc(0x20);
    if (mem) mem = __ct__19K3D_SectorBV_ConvexFUsPC14MTH_tt_Vector3(mem, n, pts);
    bv = (K3D_SectorBV*)mem;
    MEM_M_PopExt();
}

// ---- region optimisation ------------------------------------------------------------------------------

// NONMATCHING: 94.2% register allocation (this/region/loop counters)
BV_GraphicRegion* K3D_Sector::pt_OptimizeGraphRegionForSector(BV_GraphicRegion* r) {
    if (bv == 0) return r;
    unsigned char cnt = r->count;
    MTH_tt_Plane* planes = r->planes;
    unsigned long mask = 0;
    unsigned long nonneg = 0;
    for (unsigned long i = 0; i < cnt; i++) {
        float lo;
        float hi;
        bv->vf01(&planes[i], &lo, &hi);
        if (hi > 0.0f) return 0;
        if (lo < 0.0f) {
            mask |= 1 << i;
        } else {
            nonneg++;
        }
    }
    if (mask == 0) return r;
    BV_GraphicRegion* nr = (BV_GraphicRegion*)lbl_8054E090->p_PushVisiStack(12);
    nr->count = (unsigned char)nonneg;
    nr->first = 0;
    nr->n2 = r->n2;
    nr->verts = r->verts;
    for (unsigned long j = 0; j < r->first; j++) {
        if (!(mask & (1 << j))) nr->first++;
    }
    nr->planes = (MTH_tt_Plane*)lbl_8054E090->p_PushVisiStack(nonneg << 4);
    unsigned long k = 0;
    for (unsigned long i = 0; i < cnt; i++) {
        if (!(mask & (1 << i))) {
            __as__12MTH_tt_PlaneFRC12MTH_tt_Plane(&nr->planes[k], &planes[i]);
            k++;
        }
    }
    return nr;
}

// NONMATCHING: 89.0% register allocation; reference branch layout differs
void K3D_Sector::ProcessDirectSectorLinks(BV_GraphicRegion* region) {
    for (unsigned long i = 0; i < links.count; i++) {
        if (links.data[i].sector->bF != 0) continue;
        BV_GraphicRegion* r;
        if (links.data[i].sector->bE != 0) {
            r = region;
        } else {
            r = links.data[i].sector->pt_OptimizeGraphRegionForSector(region);
        }
        if (r) links.data[i].sector->ProcessRegion(r, 0);
    }
}

// ---- direct sector links --------------------------------------------------------------------------------

extern "C" void fn_80214148(TOOvector<K3D_Sector_Link, unsigned long, 0>* v, unsigned long n) {
    if (n > v->maxSize) v->SetMaxSize(n);
    v->count = n;
}

struct K3D_Link_Pod { K3D_Sector* sector; void* portal; };   // same 8-byte layout as K3D_Sector_Link, no ctor

// NONMATCHING: 69.7% the target keeps the link on the stack (struct temp) and holds the result in r3
void K3D_Sector::AddDirectSectorLink(K3D_Sector* s) {
    K3D_Link_Pod tmp;
    tmp.sector = s;
    tmp.portal = 0;
    int ok = 1;
    if (links.data == 0 || links.count == links.maxSize) {
        unsigned long n = (links.maxSize * 3 >> 1) + 4;
        if (n > links.maxSize * 2) n = links.maxSize * 2;
        if (n < 4) n = 4;
        ok = links.SetMaxSize(n);
    }
    if (ok) {
        links.data[links.count].sector = tmp.sector;
        links.data[links.count].portal = tmp.portal;
        fn_80214148(&links, links.count + 1);
    }
}

// NONMATCHING: 97.0% one instruction short (loop tail layout)
void K3D_Sector::RemoveDirectSectorLink(K3D_Sector* s) {
    unsigned long i = 0;
    while (i < links.count) {
        if (links.data[i].sector == s) {
            if (i != links.count - 1) memcpy(&links.data[i], &links.data[links.count - 1], 8);
            fn_80214148(&links, links.count - 1);
        } else {
            i++;
        }
    }
}

// ---- K3D_Sector_Link / K3D_SectorBSP_Node ---------------------------------------------------------------

K3D_Sector_Link::K3D_Sector_Link() {
    sector = 0;
    portal = 0;
}

K3D_Sector_Link::~K3D_Sector_Link() {
}

K3D_SectorBSP_Node::K3D_SectorBSP_Node() {
    kind = 0;
    child4 = 0;
    p8 = 0;
}

K3D_SectorBSP_Node::~K3D_SectorBSP_Node() {
    if (kind == 0) {
        if (child4) delete child4;
        if (p8) delete (K3D_SectorBSP_Node*)p8;
    } else {
        fn_800403C4(lbl_804A807C, p8);
    }
}

// ---- sort and best plane --------------------------------------------------------------------------------

int BestDirSortSecDist(const void* a, const void* b) {
    float fa = *(const float*)a;
    float fb = *(const float*)b;
    if (fa > fb) return 1;
    return -(fa < fb);
}

// NONMATCHING: 89.7% qsort result and median block layout (20 bytes short)
void K3D_VisibilityManager::ComputeBestBSPDirPlane(MTH_tt_Vector3& dir, unsigned long n, K3D_Sector** sectors, MTH_tt_Plane& plane, float& outF) {
    float* a = (float*)K3D_Alloc(n * 4);
    float* b = (float*)K3D_Alloc(n * 4);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&plane.n, &dir);
    plane.d = 0.0f;
    for (unsigned long i = 0; i < n; i++) {
        float tA;
        float tB;
        sectors[i]->bv->vf01(&plane, &tB, &tA);
        a[i] = tA;
        b[i] = tB;
    }
    qsort(a, n, 4, BestDirSortSecDist);
    qsort(b, n, 4, BestDirSortSecDist);
    float lo;
    float hi;
    if (n & 1) {
        lo = a[n >> 1];
        hi = b[n >> 1];
    } else {
        lo = 0.5f * (a[n >> 1] + a[(n >> 1) + 1]);
        hi = 0.5f * (b[n >> 1] + b[(n >> 1) + 1]);
    }
    float mid = 0.5f * (lo + hi);
    plane.d = -mid;
    int k = (int)n - 1;
    for (; k >= 0; k--) {
        if (b[k] < mid) break;
    }
    unsigned long cnt = 0;
    for (unsigned long i = 0; i < n; i++) {
        if (a[i] > mid) break;
        cnt++;
    }
    int v = (int)(n - cnt) + k + 1;
    outF = 0.5f * (float)v;
    fn_800403C4(lbl_804A807C, a);
    fn_800403C4(lbl_804A807C, b);
}

// ---- BSP build (K3D_VisibilityManager) ----------------------------------------------------------------

// NONMATCHING: 74.5% frsqrte normalise written as asm approximation; node ctor done by field init (target calls __ct__18K3D_SectorBSP_NodeFv)
void K3D_VisibilityManager::ComputeSectorBSP(K3D_SectorBSP_Node*& node, unsigned long n, K3D_Sector** sectors) {
    MEM_M_PushExt(1);
    MTH_tt_Vector3 dirs[5];
    for (unsigned long d = 0; d < 5; d++) {
        dirs[d] = lbl_8042B780[d];
    }
    float best = 0.0f;
    float outF = 0.0f;
    MTH_tt_Plane bestPlane;
    bestPlane.n.x = 0.0f;
    bestPlane.n.y = 0.0f;
    bestPlane.n.z = 0.0f;
    bestPlane.d = 0.0f;
    for (unsigned long d = 0; d < 5; d++) {
        MTH_tt_Vector3 nd;
        float len2 = MTH_f32_Vec3DotProduct(&dirs[d], &dirs[d]);
        if (len2 == 0.0f) {
            fn_8001594C(&nd);
        } else {
            register float x = len2;
            register float y;
            asm { frsqrte y, x }
            float inv = (y * 0.5f) * (3.0f - (y * y) * x);
            fn_80015FD4(&nd, &dirs[d], inv);
        }
        MTH_tt_Plane tp;
        ComputeBestBSPDirPlane(nd, n, sectors, tp, outF);
        if (outF > best) {
            best = outF;
            bestPlane = tp;
        }
    }
    K3D_SectorBSP_Node* made = (K3D_SectorBSP_Node*)K3D_Alloc(0x1c);
    node = made;
    if (best < 4.0f) {
        node->kind = 1;
        node->count4 = n;
        node->p8 = K3D_Alloc(n * 4);
        memcpy(node->p8, sectors, n * 4);
    } else {
        node->kind = 0;
        node->child4 = 0;
        node->p8 = 0;
        __as__12MTH_tt_PlaneFRC12MTH_tt_Plane(&node->plane, &bestPlane);
        K3D_Sector** list = (K3D_Sector**)K3D_Alloc(n * 4);
        unsigned long k = 0;
        for (unsigned long i = 0; i < n; i++) {
            float tA;
            float tB;
            sectors[i]->bv->vf01(&bestPlane, &tB, &tA);
            if (tB > 0.0f) {
                list[k++] = sectors[i];
            }
        }
        if (k != 0) {
            MEM_M_PopExt();
            ComputeSectorBSP(node->child4, k, list);
            MEM_M_PushExt(1);
        }
        k = 0;
        for (unsigned long i = 0; i < n; i++) {
            float tA;
            float tB;
            sectors[i]->bv->vf01(&bestPlane, &tB, &tA);
            if (tA < 0.0f) {
                list[k++] = sectors[i];
            }
        }
        if (k != 0) {
            MEM_M_PopExt();
            ComputeSectorBSP(*(K3D_SectorBSP_Node**)&node->p8, k, list);
            MEM_M_PushExt(1);
        }
        fn_800403C4(lbl_804A807C, list);
    }
    MEM_M_PopExt();
}

// ---- polygon construction (K3D_Sector) ----------------------------------------------------------------

// NONMATCHING: 66.9% stack layout of the 66-vertex buffer and register allocation
void K3D_Sector::ComputeRegionPolygon(MTH_tt_Vector3* out, unsigned int& n, BV_GraphicRegion* r) {
    unsigned short nOut;
    MTH_tt_Vector3 tmpC;
    MTH_tt_Vector3 tmp18;
    MTH_tt_Vector3 buf[66];
    unsigned long n2 = r->n2;
    memcpy(buf, r->verts, n2 * 12);
    if (lbl_804C1A18.flagA0 == 0) {
        for (unsigned long i = 0; i < n2; i++) {
            fn_80010CE0(&tmp18, &buf[i], &lbl_804C1A18.vE4);
            float d = MTH_f32_Vec3DotProduct(&tmp18, &lbl_804C1A18.vD4);
            fn_80015FD4(&tmp18, &tmp18, lbl_804C1A18.fA8 / d);
            MTH_Vec3Add(&buf[n2 + i], &tmp18, &lbl_804C1A18.vE4);
        }
    } else {
        fn_80015FD4(&tmpC, &lbl_804C1A18.vD4, lbl_804C1A18.fA8 - lbl_804C1A18.fA4);
        for (unsigned long i = 0; i < n2; i++) {
            MTH_Vec3Add(&buf[n2 + i], &buf[i], &tmpC);
        }
    }
    unsigned long cnt2 = n2 * 2;
    for (unsigned long j = 0; j < cnt2; j++) {
        buf[j].z = 0.0f;
    }
    MTH_ConvertPointListToPolygon(out, &nOut, buf, (unsigned short)cnt2, 0.25f);
    n = nOut;
}

// NONMATCHING: 85.4% negation of the plane written as four scalar stores (target uses ps_neg)
void K3D_Sector::ComputePolygonPlanes(MTH_tt_Plane* planes, MTH_tt_Vector3* pts, unsigned int n) {
    MTH_tt_Vector3 up;
    MTH_tt_Vector3 c;
    fn_8001594C(&c);
    for (unsigned long i = 0; i < n; i++) {
        MTH_Vec3Add(&c, &c, &pts[i]);
    }
    fn_80015FD4(&c, &c, 1.0f / (float)n);
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    for (unsigned long i = 0; i < n; i++) {
        unsigned long j = (i + 1) % n;
        MTH_PlaneSetFrom2PointsAndAxis(&planes[i], &pts[i], &pts[j], &up);
        float s = MTH_f32_Vec3DotProduct((const MTH_tt_Vector3*)&planes[i], &c) + planes[i].d;
        if (s > 0.0f) {
            planes[i].n.x = -planes[i].n.x;
            planes[i].n.y = -planes[i].n.y;
            planes[i].n.z = -planes[i].n.z;
            planes[i].d = -planes[i].d;
        }
    }
}

// NONMATCHING: 74.1% register allocation and extra-plane stack layout
BV_GraphicRegion* K3D_Sector::pt_ApplyOccluders(BV_GraphicRegion* region, MTH_tt_HVecBox& box, K3D_FastOccluder** occs, unsigned int nocc, unsigned int& outN) {
    unsigned short nOut;
    MTH_tt_Plane extra[25];
    MTH_tt_Vector3 poly[100];
    unsigned long mask = 0;
    unsigned long nExtra = 0;
    for (unsigned long i = 0; i < nocc; i++) {
        K3D_FastOccluder* occ = occs[i];
        if (!b_IsInsidePlane(occ->p24, box)) {
            if (i < 2) mask |= 1 << i;
            continue;
        }
        if (occ->b06 == 1) return 0;
        int in34 = b_IsInsidePlane(occ->p34, box);
        int in44 = b_IsInsidePlane(occ->p44, box);
        int in54 = b_IsInsidePlane(occ->p54, box);
        if (in34 && in44) {
            if (in54) return 0;
            MTH_PlaneInvert(&extra[nExtra], &occ->p54);
            nExtra++;
        } else if (in54) {
            if (in44) {
                MTH_PlaneInvert(&extra[nExtra], &occ->p34);
                nExtra++;
            } else if (in34) {
                MTH_PlaneInvert(&extra[nExtra], &occ->p44);
                nExtra++;
            } else {
                if (i < 2) mask |= 1 << i;
            }
        } else {
            if (i < 2) mask |= 1 << i;
        }
    }
    outN = mask;
    if (nExtra == 0) return region;
    MTH_ClipPolyWithConvexVolum(region->verts, region->n2, extra, (unsigned short)nExtra, poly, &nOut);
    if (nOut < 3) return 0;
    if (nOut == region->n2) {
        if (fn_8003BD54(region->verts, poly, nOut * 12) == 0) return region;
    }
    return lbl_8054E090->pt_ComputePolygonGraphRegion(poly, nOut, 0);
}

int K3D_Sector::b_IsInsidePlane(MTH_tt_Plane& pl, MTH_tt_HVecBox& box) {
    float s = MTH_f32_Vec3DotProduct((const MTH_tt_Vector3*)&pl, &box.c) + pl.d;
    float e = s + MTH_f32_PlaneDistFromBoxSize(&pl, &box.h);
    return e < 0.0f;
}

// NONMATCHING: 92.0% register allocation
BV_GraphicRegion* K3D_Sector::pt_OptimizeGraphRegionForSubSector(BV_GraphicRegion* r, MTH_tt_HVecBox& box) {
    unsigned char cnt = r->count;
    MTH_tt_Plane* planes = r->planes;
    unsigned long mask = 0;
    unsigned long nonneg = 0;
    for (unsigned long i = 0; i < cnt; i++) {
        float d = MTH_f32_Vec3DotProduct((const MTH_tt_Vector3*)&planes[i], &box.c) + planes[i].d;
        float s = MTH_f32_PlaneDistFromBoxSize(&planes[i], &box.h);
        float lo = d - s;
        float hi = d + s;
        if (lo > 0.0f) return 0;
        if (hi < 0.0f) {
            mask |= 1 << i;
        } else {
            nonneg++;
        }
    }
    if (mask == 0) return r;
    BV_GraphicRegion* nr = (BV_GraphicRegion*)lbl_8054E090->p_PushVisiStack(12);
    nr->count = (unsigned char)nonneg;
    nr->first = 0;
    nr->n2 = r->n2;
    nr->verts = r->verts;
    for (unsigned long j = 0; j < r->first; j++) {
        if (!(mask & (1 << j))) nr->first++;
    }
    nr->planes = (MTH_tt_Plane*)lbl_8054E090->p_PushVisiStack(nonneg << 4);
    unsigned long k = 0;
    for (unsigned long i = 0; i < cnt; i++) {
        if (!(mask & (1 << i))) {
            __as__12MTH_tt_PlaneFRC12MTH_tt_Plane(&nr->planes[k], &planes[i]);
            k++;
        }
    }
    return nr;
}

extern "C" void fn_80215060() {
}

K3D_SectorBV_OOBox::~K3D_SectorBV_OOBox() {
}
