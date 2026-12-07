// K3D visibility manager at 0x8020F728-0x80210D68: far frustum plane, ctor/dtor, object and surface link
// lists, scene list, graph-region copies, the visibility frustum (ComputeFrustum), the camera visibility region
// and the sector / sub-sector visibility lists.
// K3D_VisibilityManager layout: vptr +0x00, TOOvector<K3D_Scene*> +0x04 (data/count/max), current scene +0x10,
// object links +0x14, surface links +0x18, frustum A +0x24, frustum B +0x118, saved region ptr +0x20C,
// BV_VisibilityRegion A +0x210 / B +0x21C, special camera matrix +0x234, visi stack base/top +0x274/+0x278,
// sub-sector list +0x27C/+0x280, sector list +0x284/+0x288, flags +0x28C, far culling dist +0x2A4,
// current scene index +0x2C0.
// K3D_S (lbl_8054E178): view matrix +0x210, render matrix +0x6FC, a float at +0x19DD4 (clip limit).
#include "LyN/lyn.h"

#pragma pool_data on

#define MTH_M_f32_Max(a, b) ((float)__fsel((a) - (b), (a), (b)))
#define MTH_M_f32_Min(a, b) ((float)__fsel((a) - (b), (b), (a)))
#define MF(m, off) (*(const float*)((const char*)(m) + (off)))

struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };     // 16 bytes: normal + distance
struct MTH_tt_Vector4 { float x, y, z, w; };

struct BV_GraphicRegion {
    unsigned char count;                // +0x00 number of planes
    unsigned char first;                // +0x01
    unsigned char n2;                   // +0x02 vertex count
    char pad03;
    MTH_tt_Plane* planes;               // +0x04 planes, 16 bytes each
    MTH_tt_Vector3* verts;              // +0x08 polygon vertices
};

// Region holder: the graph region pointer, then two words (w4 = 0, b8 = 0 on creation).
struct BV_VisibilityRegion {
    BV_GraphicRegion* g;                // +0x00
    unsigned long w4;                   // +0x04
    unsigned char b8;                   // +0x08
};

// Frustum matrix: its operator= copies the 64 bytes with eight paired-single loads then eight stores (inline asm);
// the compiler-generated K3D_Frustum::operator= inlines it.
struct K3D_FrustumMatrix : MTH_tt_Matrix44 {
    K3D_FrustumMatrix& operator=(const K3D_FrustumMatrix& s) {
        register float a7, a6, a5, a4, a3, a2, a1, a0;
        register const K3D_FrustumMatrix* src = &s;
        register K3D_FrustumMatrix* dst = this;
        asm {
            psq_l a7, 0x0(src), 0, 0
            psq_l a6, 0x8(src), 0, 0
            psq_l a5, 0x10(src), 0, 0
            psq_l a4, 0x18(src), 0, 0
            psq_l a3, 0x20(src), 0, 0
            psq_l a2, 0x28(src), 0, 0
            psq_l a1, 0x30(src), 0, 0
            psq_l a0, 0x38(src), 0, 0
            psq_st a7, 0x0(dst), 0, 0
            psq_st a6, 0x8(dst), 0, 0
            psq_st a5, 0x10(dst), 0, 0
            psq_st a4, 0x18(dst), 0, 0
            psq_st a3, 0x20(dst), 0, 0
            psq_st a2, 0x28(dst), 0, 0
            psq_st a1, 0x30(dst), 0, 0
            psq_st a0, 0x38(dst), 0, 0
        }
        return *this;
    }
};

// Visibility frustum (0xF4 bytes): six planes, camera direction plane, four near corners, near/far/size, matrix.
// No array members: the compiler-generated operator= copies member by member (loads all, then stores all).
struct K3D_Frustum {
    MTH_tt_Plane pl0;                   // +0x00 left
    MTH_tt_Plane pl1;                   // +0x10 right
    MTH_tt_Plane pl2;                   // +0x20 top
    MTH_tt_Plane pl3;                   // +0x30 bottom
    MTH_tt_Plane pl4;                   // +0x40 near
    MTH_tt_Plane pl5;                   // +0x50 far
    MTH_tt_Plane dir;                   // +0x60 normalized xy direction of the near plane, d = -dot(dir, eye)
    MTH_tt_Vector3 c0;                  // +0x70 near corners (-w,h) (w,h) (w,-h) (-w,-h)
    MTH_tt_Vector3 c1;                  // +0x7C
    MTH_tt_Vector3 c2;                  // +0x88
    MTH_tt_Vector3 c3;                  // +0x94
    unsigned char orthoFlag;            // +0xA0 1 = orthographic branch
    unsigned char persFlag;             // +0xA1 1 = perspective branch
    float nearZ;                        // +0xA4
    float farZ;                         // +0xA8
    float w;                            // +0xAC
    float h;                            // +0xB0
    K3D_FrustumMatrix m;                // +0xB4 inverse (ortho) of the view matrix
};

struct K3D_HeapMgr { unsigned long stk[8]; long top20; unsigned long flags24; };

struct K3D_Scene { virtual ~K3D_Scene(); };
struct K3D_Sector;
struct K3D_RenderListPool { virtual ~K3D_RenderListPool(); virtual void vf1(); };

struct K3D_Sub_Sector {
    char pad00[0x24];
    unsigned long w24;                  // +0x24
    unsigned short h28;                 // +0x28
    void GetAllGraphicInstances(K3D_RenderListPool* pool);
};

struct K3D_SubSectorVisibility { K3D_Sub_Sector* sub; BV_VisibilityRegion* vis; };   // 8 bytes
struct K3D_SectorVisibility { K3D_Sector* sector; BV_GraphicRegion* region; };        // 8 bytes
struct K3D_ObjLink { unsigned long a; unsigned long b; K3D_ObjLink* next; };           // 12 bytes
struct K3D_SurfLink { K3D_SurfLink* next; char pad04[0x10]; };                         // 20 bytes

// Vector with a delete-flag destructor: the element storage comes from the K3D heap.
template <class T, class U, int N>
struct TOOvector {
    T* data;                      // +0
    unsigned long count;          // +4
    unsigned long maxSize;        // +8
    ~TOOvector();
    int SetMaxSize(U n);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free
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

struct K3D_VisibilityManager {
    K3D_VisibilityManager();
    virtual ~K3D_VisibilityManager();
    void operator delete(void* p);                      // K3D heap free

    TOOvector<K3D_Scene*, unsigned long, 0> scenes;     // +0x04
    K3D_Scene* curScene;                                // +0x10
    K3D_ObjLink* objLinks;                              // +0x14
    K3D_SurfLink* surfLinks;                            // +0x18
    unsigned long w1c;                                  // +0x1C
    unsigned long w20;                                  // +0x20
    K3D_Frustum frA;                                    // +0x24
    K3D_Frustum frB;                                    // +0x118
    BV_VisibilityRegion* savedRegion;                   // +0x20C
    BV_VisibilityRegion regA;                           // +0x210
    BV_VisibilityRegion regB;                           // +0x21C
    char pad228[0x0C];                                  // +0x228
    MTH_tt_Matrix44 camSpecial;                         // +0x234
    void* visiStackBase;                                // +0x274
    void* visiStackTop;                                 // +0x278
    K3D_SubSectorVisibility* subs;                      // +0x27C
    unsigned short subCount;                            // +0x280
    K3D_SectorVisibility* secs;                         // +0x284
    unsigned short secCount;                            // +0x288
    unsigned short w28a;                                // +0x28A
    unsigned long flags;                                // +0x28C
    char pad290[0x14];
    float farCull;                                      // +0x2A4
    char pad2A8[0x18];
    unsigned short curIdx;                              // +0x2C0

    void* p_PushVisiStack(unsigned long size);
    void GetFrustumPlaneLeft(const MTH_tt_Matrix44* m, MTH_tt_Plane* out);
    void GetFrustumPlaneRight(const MTH_tt_Matrix44* m, MTH_tt_Plane* out);
    void GetFrustumPlaneTop(const MTH_tt_Matrix44* m, MTH_tt_Plane* out);
    void GetFrustumPlaneBottom(const MTH_tt_Matrix44* m, MTH_tt_Plane* out);
    void GetFrustumPlaneNear(const MTH_tt_Matrix44* m, MTH_tt_Plane* out);
    void GetFrustumPlaneFar(const MTH_tt_Matrix44* m, MTH_tt_Plane* out);
    void Clean();
    int u_CreateNewScene();
    void SetCurrentScene(unsigned int idx);
    void AllocManyObjectLinks(unsigned short n);
    void AllocManyObjectLinkSurfaces(unsigned short n);
    void DuplicateGraphRegion(BV_GraphicRegion& dst, const BV_GraphicRegion& src);
    void CopyGraphRegion(BV_GraphicRegion& dst, const BV_GraphicRegion& src);
    void ComputeVisibility(K3D_RenderListPool* pool);
    void SetSpecialCamera(const MTH_tt_Matrix44* m);
    void ComputeFrustum(const MTH_tt_Matrix44* m, K3D_Frustum* fr);
    void ComputeCameraVisibilityRegion();
    void ComputeCameraVisibilityRegion(BV_VisibilityRegion* vr, K3D_Frustum* fr);
    void AddVisibleSector(K3D_Sector* s, BV_GraphicRegion* r);
    void AddVisibleSubSector(K3D_Sub_Sector* sub, BV_GraphicRegion* r);
    void UpdateFarCullingDist();
    void ComputeSectorVisibility();
    void ComputeObjectVisibility(K3D_RenderListPool* pool, K3D_SubSectorVisibility* e);
};

// K3D_S float at +0x19DD4 (clip limit used by the frustum corner search) and matrices.
struct K3D_S;
extern K3D_S* lbl_8054E178;
#define K3D_S_FLOAT(off) (*(const float*)((const char*)lbl_8054E178 + (off)))
#define K3D_S_MAT(off) ((const MTH_tt_Matrix44*)((const char*)lbl_8054E178 + (off)))

extern char lbl_804A807C[0x480];        // K3D heap manager
extern K3D_Frustum lbl_804C1A18;        // global cull frustum
extern K3D_VisibilityManager* lbl_8054E090;
extern float lbl_8054F060;              // 0.0f
extern float lbl_8054F078;              // 1.0f
extern float lbl_8054F080;              // -1.0f
extern float lbl_8054FDF8;              // 1.05f
extern float lbl_8054E18C;              // saved far culling distance
extern unsigned long lbl_8054D200;      // visi stack size (config)
extern unsigned long lbl_8054D204;      // max visible sectors (config)
extern unsigned long lbl_8054D208;      // max visible sub sectors (config)

extern "C" K3D_HeapMgr* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" unsigned long fn_8002F8E4(const char* name, unsigned long* found);       // config value
extern "C" void fn_80283310(void* k3d);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);        // vector set
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float s);                          // vector scale
extern "C" float fn_80016250(float f);                                            // fabs
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" MTH_tt_Plane* __as__12MTH_tt_PlaneFRC12MTH_tt_Plane(MTH_tt_Plane* d, const MTH_tt_Plane* s);
extern "C" K3D_Frustum* __as__11K3D_FrustumFRC11K3D_Frustum(K3D_Frustum* d, const K3D_Frustum* s);
extern "C" void* __ct__9K3D_SceneFv(void* self);

void MTH_Matrix44RealMul(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
void MTH_Matrix44InvertOrtho(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* s);
void MTH_Matrix44InvertReal(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* s);
void MTH_Matrix44VertexRealTransform(MTH_tt_Vector4* d, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3AddScale(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
void MTH_Vec3Min(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Max(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_PlaneNormalyzeEqual(MTH_tt_Plane* p);
void ComputeFrustumPoint(const MTH_tt_Matrix44& m, float a, float b, float c, MTH_tt_Vector3& out);

inline void K3D_VisibilityManager::operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

// Heap allocation with the current heap flags (K3D heap manager at lbl_804A807C).
inline void* K3D_HeapAlloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, fn_80007368(lbl_804A807C)->flags24);
}

// ---- far frustum plane ----------------------------------------------------------------------------------------

void K3D_VisibilityManager::GetFrustumPlaneFar(const MTH_tt_Matrix44* m, MTH_tt_Plane* out) {
    out->n.x = -(MF(m, 0xc) - MF(m, 0x8));
    out->n.y = -(MF(m, 0x1c) - MF(m, 0x18));
    out->n.z = -(MF(m, 0x2c) - MF(m, 0x28));
    out->d = -(MF(m, 0x3c) - MF(m, 0x38));
    MTH_PlaneNormalyzeEqual(out);
}

// ---- K3D_VisibilityManager: ctor / dtor ----------------------------------------------------------------------

// The 0.0f must be a literal (read-only constant): an extern float label cannot be hoisted above the vptr store.
K3D_VisibilityManager::K3D_VisibilityManager() {
    scenes.data = 0;
    scenes.count = 0;
    scenes.maxSize = 0;
    w1c = 0;
    w20 = 0;
    objLinks = 0;
    surfLinks = 0;
    savedRegion = 0;
    visiStackBase = 0;
    visiStackTop = 0;
    subCount = 0;
    secCount = 0;
    secs = 0;
    subs = 0;
    farCull = 0.0f;
    w28a = 0;
    flags = 9;

    regA.g = (BV_GraphicRegion*)K3D_HeapAlloc(0xc);
    regA.g->planes = (MTH_tt_Plane*)K3D_HeapAlloc(0x60);
    regA.g->verts = (MTH_tt_Vector3*)K3D_HeapAlloc(0x30);
    regA.g->count = 0;
    regA.g->n2 = 0;
    regA.g->first = 1;

    regB.g = (BV_GraphicRegion*)K3D_HeapAlloc(0xc);
    regB.g->planes = (MTH_tt_Plane*)K3D_HeapAlloc(0x60);
    regB.g->verts = (MTH_tt_Vector3*)K3D_HeapAlloc(0x30);
    regB.g->count = 0;
    regB.g->n2 = 0;
    regB.g->first = 1;

    SetCurrentScene(u_CreateNewScene());
}

K3D_VisibilityManager::~K3D_VisibilityManager() {
    fn_800403C4(lbl_804A807C, visiStackBase);
    fn_800403C4(lbl_804A807C, secs);
    fn_800403C4(lbl_804A807C, subs);
    for (unsigned long i = 0; i < scenes.count; i++) {
        delete scenes.data[i];
    }
    fn_800403C4(lbl_804A807C, regA.g->verts);
    fn_800403C4(lbl_804A807C, regA.g->planes);
    fn_800403C4(lbl_804A807C, regA.g);
    fn_800403C4(lbl_804A807C, regB.g->verts);
    fn_800403C4(lbl_804A807C, regB.g->planes);
    fn_800403C4(lbl_804A807C, regB.g);
    Clean();
}

// ---- object / surface link lists -------------------------------------------------------------------------------

void K3D_VisibilityManager::Clean() {
    while (objLinks) {
        K3D_ObjLink* n = objLinks;
        K3D_ObjLink* nx = n->next;
        fn_800403C4(lbl_804A807C, n);
        objLinks = nx;
    }
    while (surfLinks) {
        K3D_SurfLink* n = surfLinks;
        K3D_SurfLink* nx = n->next;
        fn_800403C4(lbl_804A807C, n);
        surfLinks = nx;
    }
}

// ---- scenes ----------------------------------------------------------------------------------------------------

int K3D_VisibilityManager::u_CreateNewScene() {
    K3D_Scene* s = (K3D_Scene*)K3D_HeapAlloc(0x40);
    if (s) s = (K3D_Scene*)__ct__9K3D_SceneFv(s);
    int ok;
    if (scenes.data == 0 || scenes.count == scenes.maxSize) {
        unsigned long n = (scenes.maxSize * 3) / 2 + 4;
        unsigned long lim = scenes.maxSize * 2;
        if (n > lim) n = lim;
        if (n < 4) n = 4;
        ok = scenes.SetMaxSize(n);
    } else {
        ok = 1;
    }
    if (ok == 0) return -1;
    scenes.data[scenes.count] = s;
    unsigned long nc = scenes.count + 1;
    if (nc > scenes.maxSize) scenes.SetMaxSize(nc);
    scenes.count = nc;
    return (int)(nc - 1);
}

void K3D_VisibilityManager::SetCurrentScene(unsigned int idx) {
    curIdx = (unsigned short)idx;
    curScene = scenes.data[idx];
}

// Pushes the heap flags on the K3D heap stack (flags = 1) while the links are allocated with it.
void K3D_VisibilityManager::AllocManyObjectLinks(unsigned short n) {
    K3D_HeapMgr* h = fn_80007368(lbl_804A807C);
    h->flags24 = 1;
    long t = h->top20 + 1;
    h->top20 = t;
    h->stk[t] = 1;
    for (unsigned long i = 0; i < n; i++) {
        K3D_ObjLink* p = (K3D_ObjLink*)fn_800400DC(lbl_804A807C, 0xc, fn_80007368(lbl_804A807C)->flags24);
        p->a = 0;
        p->b = 0;
        p->next = objLinks;
        objLinks = p;
    }
    h = fn_80007368(lbl_804A807C);
    t = h->top20;
    if (t == 0) {
        h->flags24 = 0;
        h->top20 = -1;
    } else {
        t -= 1;
        h->top20 = t;
        h->flags24 = h->stk[t];
    }
}

void K3D_VisibilityManager::AllocManyObjectLinkSurfaces(unsigned short n) {
    for (unsigned long i = 0; i < n; i++) {
        K3D_SurfLink* p = (K3D_SurfLink*)K3D_HeapAlloc(0x14);
        p->next = surfLinks;
        surfLinks = p;
    }
}

// ---- graph regions and the visi stack -------------------------------------------------------------------------

void K3D_VisibilityManager::DuplicateGraphRegion(BV_GraphicRegion& dst, const BV_GraphicRegion& src) {
    dst.count = src.count;
    dst.first = src.first;
    dst.n2 = src.n2;
    dst.planes = (MTH_tt_Plane*)p_PushVisiStack(src.count << 4);
    memcpy(dst.planes, src.planes, dst.count << 4);
    dst.verts = (MTH_tt_Vector3*)p_PushVisiStack(dst.n2 * 12);
    memcpy(dst.verts, src.verts, dst.n2 * 12);
}

void K3D_VisibilityManager::CopyGraphRegion(BV_GraphicRegion& dst, const BV_GraphicRegion& src) {
    dst.count = src.count;
    dst.first = src.first;
    dst.n2 = src.n2;
    memcpy(dst.planes, src.planes, src.count << 4);
    memcpy(dst.verts, src.verts, dst.n2 * 12);
}

// ---- visibility pass --------------------------------------------------------------------------------------------

void K3D_VisibilityManager::ComputeVisibility(K3D_RenderListPool* pool) {
    BV_GraphicRegion tr;
    K3D_Frustum tf;
    float savedFar = 0.0f;
    BV_VisibilityRegion* vr = 0;
    fn_80283310(lbl_8054E178);
    pool->vf1();
    if (visiStackBase == 0) {
        unsigned long found;
        unsigned long v = fn_8002F8E4("SECTO_VisibilityStackSize", &found);
        if (found) lbl_8054D200 = v;
        v = fn_8002F8E4("SECTO_MaxVisibleSector", &found);
        if (found) lbl_8054D204 = v;
        v = fn_8002F8E4("SECTO_MaxSubVisibleSector", &found);
        if (found) lbl_8054D208 = v;
        visiStackBase = fn_800400DC(lbl_804A807C, lbl_8054D200, 1);
        secs = (K3D_SectorVisibility*)fn_800400DC(lbl_804A807C, lbl_8054D204 << 3, 1);
        subs = (K3D_SubSectorVisibility*)fn_800400DC(lbl_804A807C, lbl_8054D208 << 3, 1);
    }
    subCount = 0;
    secCount = 0;
    visiStackTop = visiStackBase;
    if (flags & 0x10) {
        __as__11K3D_FrustumFRC11K3D_Frustum(&tf, &lbl_804C1A18);
        vr = savedRegion;
        DuplicateGraphRegion(tr, *vr->g);
        savedFar = lbl_8054E18C;
    }
    ComputeCameraVisibilityRegion();
    ComputeSectorVisibility();
    if (flags & 0x20) {
        for (unsigned short i = 0; i < subCount; i++) {
            K3D_SubSectorVisibility* e = &subs[i];
            if (e) {
                if (e->sub) e->sub->GetAllGraphicInstances(pool);
            }
        }
    } else {
        for (unsigned short i = 0; i < subCount; i++) {
            ComputeObjectVisibility(pool, &subs[i]);
        }
    }
    if (flags & 0x10) {
        __as__11K3D_FrustumFRC11K3D_Frustum(&lbl_804C1A18, &tf);
        savedRegion = vr;
        CopyGraphRegion(*vr->g, tr);
        lbl_8054E18C = savedFar;
    }
}

// Compiler-generated memberwise copy (inlined with always_inline; pragmas must still be active when the next
// top-level declaration is parsed, hence the re-declaration).
#pragma push
#pragma always_inline on
extern "C" K3D_Frustum* __as__11K3D_FrustumFRC11K3D_Frustum(K3D_Frustum* d, const K3D_Frustum* s) {
    *d = *s;
    return d;
}
extern "C" K3D_Frustum* __as__11K3D_FrustumFRC11K3D_Frustum(K3D_Frustum* d, const K3D_Frustum* s);
#pragma pop

void K3D_VisibilityManager::SetSpecialCamera(const MTH_tt_Matrix44* m) {
    register float a0, a1, a2, a3, a4, a5, a6, a7;
    register const float* src = (const float*)m;
    register char* dst = (char*)this + 0x234;
    asm {
        psq_l a7, 0x0(src), 0, 0
        psq_l a6, 0x8(src), 0, 0
        psq_l a5, 0x10(src), 0, 0
        psq_l a4, 0x18(src), 0, 0
        psq_l a3, 0x20(src), 0, 0
        psq_l a2, 0x28(src), 0, 0
        psq_l a1, 0x30(src), 0, 0
        psq_l a0, 0x38(src), 0, 0
        psq_st a7, 0x0(dst), 0, 0
        psq_st a6, 0x8(dst), 0, 0
        psq_st a5, 0x10(dst), 0, 0
        psq_st a4, 0x18(dst), 0, 0
        psq_st a3, 0x20(dst), 0, 0
        psq_st a2, 0x28(dst), 0, 0
        psq_st a1, 0x30(dst), 0, 0
        psq_st a0, 0x38(dst), 0, 0
    }
}

// ---- visibility frustum --------------------------------------------------------------------------------------

void ComputeFrustumPoint(const MTH_tt_Matrix44& m, float a, float b, float c, MTH_tt_Vector3& out) {
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out, (const MTH_tt_Vector3*)&m.m[3][0]);
    MTH_Vec3AddScale(&out, &out, (const MTH_tt_Vector3*)&m.m[0][0], a);
    MTH_Vec3AddScale(&out, &out, (const MTH_tt_Vector3*)&m.m[1][0], b);
    MTH_Vec3AddScale(&out, &out, (const MTH_tt_Vector3*)&m.m[2][0], c);
}

// NONMATCHING: 98.6% callee-saved GPR permutation (this/ks/persp/loop index) and volatile FPR temps in the projection
// branches; every call, constant, branch, stack slot and saved FPR matches; logic verified block by block
// Visibility frustum of a view matrix: the six clip planes of view * projection (K3D_S render matrix +0x6FC), the
// inverse view matrix, the xy camera direction plane and the four near corners. With an affine projection (no w
// term in x/y) the near distance and half extents come straight from the projection terms (perspective or
// orthographic); otherwise the eight clip-cube corners are transformed back and their bounds are used.
void K3D_VisibilityManager::ComputeFrustum(const MTH_tt_Matrix44* mat, K3D_Frustum* fr) {
    MTH_tt_Vector3 pts[8];
    MTH_tt_Matrix44 tm;
    MTH_tt_Matrix44 inv;
    MTH_tt_Vector3 t;
    MTH_tt_Vector3 mnN, mxN, mnF, mxF;
    MTH_tt_Vector4 v4;
    const MTH_tt_Matrix44* ks = K3D_S_MAT(0x6fc);
    int ortho, persp;
    float f27, f26, f28, f31;

    MTH_Matrix44RealMul(&tm, mat, ks);
    MTH_Matrix44InvertOrtho(&fr->m, mat);
    GetFrustumPlaneLeft(&tm, &fr->pl0);
    GetFrustumPlaneRight(&tm, &fr->pl1);
    GetFrustumPlaneTop(&tm, &fr->pl2);
    GetFrustumPlaneBottom(&tm, &fr->pl3);
    GetFrustumPlaneNear(&tm, &fr->pl4);
    GetFrustumPlaneFar(&tm, &fr->pl5);

    // camera direction: near plane normal in xy, normalized
    t.x = fr->pl4.n.x;
    t.y = fr->pl4.n.y;
    t.z = 0.0f;
    float mag = PSVECMag(&t);
    float z = 0.0f;
    if (mag != z) {
        fn_800865BC(&t, (0.0f == mag) ? 0.0f : (float)__fres(mag));
    } else {
        fn_80017540(&t, 1.0f, 0.0f, 0.0f);
    }
    {
        register MTH_tt_Vector3* a = &t;
        register MTH_tt_Plane* p = &fr->dir;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&p->n, a);
        register const float* b = &fr->m.m[3][0];
        register float d, e, f;
        asm {
            psq_l e, 4(a), 0, 0
            psq_l f, 4(b), 0, 0
            psq_l d, 0(a), 0, 0
            ps_mul e, e, f
            psq_l f, 0(b), 0, 0
            ps_madd f, d, f, e
            ps_sum0 d, f, e, e
        }
        p->d = -d;
    }

    if (0.0f == ks->m[0][3] && 0.0f == ks->m[1][3]) {
        ortho = (0.0f == ks->m[2][3]);
        persp = !ortho;
        if (persp) {
            f31 = -ks->m[3][2] / ks->m[2][2];
            float r = f31 * (-ks->m[2][2] / (1.0f - ks->m[2][2]));
            f26 = f31 / ks->m[0][0];
            f28 = f31 / ks->m[1][1];
            f27 = MTH_M_f32_Min(K3D_S_FLOAT(0x19DD4), r);
        } else {
            f31 = -ks->m[3][2] / ks->m[2][2];
            f26 = 1.0f / ks->m[0][0];
            f28 = 1.0f / ks->m[1][1];
            f27 = MTH_M_f32_Min(K3D_S_FLOAT(0x19DD4), (ks->m[2][2] * f31 + 1.0f) / ks->m[2][2]);
        }
    } else {
        // general projection: transform the eight clip-cube corners back to view space
        ortho = 0;
        persp = 0;
        MTH_Matrix44InvertReal(&inv, ks);
        fn_80017540(&pts[0], -1.0f, 1.0f, 0.0f);
        fn_80017540(&pts[1], 1.0f, 1.0f, 0.0f);
        fn_80017540(&pts[2], 1.0f, -1.0f, 0.0f);
        fn_80017540(&pts[3], -1.0f, -1.0f, 0.0f);
        fn_80017540(&pts[4], -1.0f, 1.0f, 1.0f);
        fn_80017540(&pts[5], 1.0f, 1.0f, 1.0f);
        fn_80017540(&pts[6], 1.0f, -1.0f, 1.0f);
        fn_80017540(&pts[7], -1.0f, -1.0f, 1.0f);

        MTH_Matrix44VertexRealTransform(&v4, &inv, &pts[0]);
        fn_800865BC((MTH_tt_Vector3*)&v4, 1.0f / v4.w);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&mnN, __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&mxN, (const MTH_tt_Vector3*)&v4));
        for (unsigned long i = 1; i < 4; i++) {
            MTH_Matrix44VertexRealTransform(&v4, &inv, &pts[i]);
            fn_800865BC((MTH_tt_Vector3*)&v4, 1.0f / v4.w);
            MTH_Vec3Min(&mnN, &mnN, (const MTH_tt_Vector3*)&v4);
            MTH_Vec3Max(&mxN, &mxN, (const MTH_tt_Vector3*)&v4);
        }
        MTH_Matrix44VertexRealTransform(&v4, &inv, &pts[4]);
        fn_800865BC((MTH_tt_Vector3*)&v4, 1.0f / v4.w);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&mnF, __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&mxF, (const MTH_tt_Vector3*)&v4));
        for (unsigned long i = 5; i < 8; i++) {
            MTH_Matrix44VertexRealTransform(&v4, &inv, &pts[i]);
            fn_800865BC((MTH_tt_Vector3*)&v4, 1.0f / v4.w);
            MTH_Vec3Min(&mnF, &mnF, (const MTH_tt_Vector3*)&v4);
            MTH_Vec3Max(&mxF, &mxF, (const MTH_tt_Vector3*)&v4);
        }
        f27 = MTH_M_f32_Min(K3D_S_FLOAT(0x19DD4), mxF.z);
        f31 = mnN.z;
        f26 = MTH_M_f32_Max(fn_80016250(mnN.x), fn_80016250(mxN.x));
        f28 = MTH_M_f32_Max(fn_80016250(mnN.y), fn_80016250(mxN.y));
    }

    ComputeFrustumPoint(fr->m, -f26, f28, f31, fr->c0);
    ComputeFrustumPoint(fr->m, f26, f28, f31, fr->c1);
    ComputeFrustumPoint(fr->m, f26, -f28, f31, fr->c2);
    ComputeFrustumPoint(fr->m, -f26, -f28, f31, fr->c3);
    fr->orthoFlag = ortho;
    fr->persFlag = persp;
    fr->nearZ = f31;
    fr->farZ = f27;
    fr->w = f26;
    fr->h = f28;
}

void MTH_Matrix44VertexRealTransform(MTH_tt_Vector4* d, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v) {
    d->x = m->m[0][0] * v->x + m->m[1][0] * v->y + m->m[2][0] * v->z + m->m[3][0];
    d->y = m->m[0][1] * v->x + m->m[1][1] * v->y + m->m[2][1] * v->z + m->m[3][1];
    d->z = m->m[0][2] * v->x + m->m[1][2] * v->y + m->m[2][2] * v->z + m->m[3][2];
    d->w = m->m[0][3] * v->x + m->m[1][3] * v->y + m->m[2][3] * v->z + m->m[3][3];
}

// ---- camera visibility regions ----------------------------------------------------------------------------------

void K3D_VisibilityManager::ComputeCameraVisibilityRegion() {
    ComputeFrustum(K3D_S_MAT(0x210), &frA);
    ComputeCameraVisibilityRegion(&regB, &frA);
    if (flags & 0x6) {
        MTH_tt_Matrix44 tm;
        MTH_Matrix44InvertOrtho(&tm, &camSpecial);
        ComputeFrustum(&tm, &frB);
        ComputeCameraVisibilityRegion(&regA, &frB);
    }
}

void K3D_VisibilityManager::ComputeCameraVisibilityRegion(BV_VisibilityRegion* vr, K3D_Frustum* fr) {
    vr->w4 = 0;
    BV_GraphicRegion* g = vr->g;
    vr->b8 = 0;
    g->count = 5;
    __as__12MTH_tt_PlaneFRC12MTH_tt_Plane(&g->planes[0], &fr->pl4);
    __as__12MTH_tt_PlaneFRC12MTH_tt_Plane(&g->planes[1], &fr->pl0);
    __as__12MTH_tt_PlaneFRC12MTH_tt_Plane(&g->planes[2], &fr->pl1);
    __as__12MTH_tt_PlaneFRC12MTH_tt_Plane(&g->planes[3], &fr->pl2);
    __as__12MTH_tt_PlaneFRC12MTH_tt_Plane(&g->planes[4], &fr->pl3);
    g->n2 = 4;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&g->verts[0], &fr->c0);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&g->verts[1], &fr->c1);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&g->verts[2], &fr->c2);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&g->verts[3], &fr->c3);
}

extern "C" MTH_tt_Plane* __as__12MTH_tt_PlaneFRC12MTH_tt_Plane(MTH_tt_Plane* d, const MTH_tt_Plane* s) {
    *d = *s;
    return d;
}

// ---- sector / sub-sector visibility lists -------------------------------------------------------------------------

void K3D_VisibilityManager::AddVisibleSector(K3D_Sector* s, BV_GraphicRegion* r) {
    unsigned long mx = lbl_8054D204;
    if (secCount < mx) {
        K3D_SectorVisibility* e = &secs[secCount++];
        e->sector = s;
        e->region = r;
    } else {
        fn_8006D598("[K3D]WAR1501: Max Visible Sector reached. (max = %d)\n", mx);
    }
}

void K3D_VisibilityManager::AddVisibleSubSector(K3D_Sub_Sector* sub, BV_GraphicRegion* r) {
    unsigned long mx = lbl_8054D208;
    if (subCount < mx) {
        sub->w24 = w1c;
        sub->h28 = subCount;
        BV_VisibilityRegion* v = (BV_VisibilityRegion*)p_PushVisiStack(0xc);
        v->g = r;
        v->w4 = 0;
        v->b8 = 0;
        K3D_SubSectorVisibility* e = &subs[subCount++];
        e->sub = sub;
        e->vis = v;
    } else {
        fn_8006D598("[K3D]WAR1502: Max Visible Sub Sector reached. (max = %d)\n", mx);
    }
}

// NONMATCHING: 99.4% fmuls operand order (min * 1.05f); logic verified
void K3D_VisibilityManager::UpdateFarCullingDist() {
    lbl_8054E18C = MTH_M_f32_Min(K3D_S_FLOAT(0x19DD4), -(lbl_804C1A18.pl5.d + lbl_804C1A18.pl4.d)) * lbl_8054FDF8;
}

// Defined after its callers: AddVisibleSubSector calls it out of line in the original (not inlined).
void* K3D_VisibilityManager::p_PushVisiStack(unsigned long size) {
    char* top = (char*)visiStackTop;
    visiStackTop = top + size;
    return top;
}
