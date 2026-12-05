// K3D sector KD-tree: object instance management, occluder and sector-link registration, visibility
// processing, and the K3D_Scene constructor, 0x8021AC70-0x8021C100 (packet D0110).
// Layouts are shared with render_802191E0.cpp (K3D_Sector_KDTree, TOOkdtree, TOOkdLeaf) and
// render_8021267C.cpp (BV_GraphicRegion, MTH_tt_Plane). K3D_Sector_KDTree: +0x5C TOOkdtree (root at +0),
// +0x58 whole-sector sub-sector, +0x4C leaves (K3D_Sector_KDTree_Leave, 0x14 each: sub, min, max),
// +0x6C / +0x74 2D tree bounds, +0x35C object counter (OptimizeTree when > 10000).
// K3D_Sub_Sector: +0x00 instance list, +0x0C occluder list, +0x18 sector-link list (8-byte {sector, portal}),
// +0x28 ushort occluder count (passed to AddObjectOccluders).
// K3D_VisibilityManager: +0x18 free list of K3D_Object_Link_Surface, +0x1C / +0x20 pass stamps.
#include "LyN/lyn.h"

struct MTH_tt_Vector2 {
    float x, y;
    MTH_tt_Vector2& operator=(const MTH_tt_Vector2& v);   // out of line (__as__14MTH_tt_Vector2FRC14MTH_tt_Vector2)
};
struct MTH_tt_HVecBox { MTH_tt_Vector3 c; MTH_tt_Vector3 h; };
struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };     // 16 bytes
template <class V> struct TOOkdAABB { V min; V max; };
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);

struct BV_GraphicRegion;
struct K3D_Sub_Sector;
struct K3D_Sector;
struct K3D_Portal;
struct K3D_SectorMesh;
struct K3D_GraphicInstance;
struct K3D_Object_Link_Surface;
struct K3D_FastOccluder;
struct K3D_RenderListPool;

struct K3D_Portal {
    void GoToSectorThroughPortal(BV_GraphicRegion* r, K3D_Sector* s, K3D_FastOccluder** occs, unsigned int n);
};

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern char lbl_804C1A18[0xF8];                  // occluder cull settings (byte at +0xA1 enables occluders)
extern char lbl_8045F0C8[0x10];                  // K3D_Scene vtable
extern char __vt__21K3D_RenderList_Sorted[];
extern char __vt__26K3D_RenderList_BackToFront[];
extern float lbl_8054F0DC;                       // 0.5f
extern float lbl_8054F060;                       // 0.0f
extern float lbl_8054F078;                       // 1.0f  (K3D_RenderList_Sorted key)
extern float lbl_8054F080;                       // -1.0f (K3D_RenderList_BackToFront key)
extern "C" void fn_800403C4(void* heap, void* p);                                   // heap free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);              // realloc
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" float fn_80016250(float);                                                // fabs
extern "C" void fn_802AB9F8(void* dst, const void* src, unsigned long n);           // memmove
extern "C" void fn_8021A080(void* v, unsigned long n);                              // SetSize of TOOvector<P Surface, Us>
extern "C" void fn_80217008(K3D_Sub_Sector* sub, K3D_FastOccluder* occ);            // sub-sector occluder removal
extern "C" void __ct__14K3D_RenderListFv(void* self);
void MEM_M_PushExt(unsigned long n);
void MEM_M_PopExt();

// Vector with a delete-flag destructor: storage comes from the K3D heap.
template <class T, class U, int N>
class TOOvector {
public:
    T* data;                      // +0
    U count;                      // +4
    U maxSize;                    // +8
    TOOvector();
    ~TOOvector();
    bool SetMaxSize(unsigned long n);
    void SetSize(unsigned long n);
    long x_Add(const T& v);
    long x_Find(const T& v);
};

inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free

struct K3D_SectorBV {
    virtual ~K3D_SectorBV();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04(MTH_tt_HVecBox* out);                // sector bounds box
};

struct K3D_Sector_Link {
    K3D_Sector* sector;           // +0
    void* portal;                 // +4 (K3D_Portal*)
};

class K3D_Sector {
public:
    virtual ~K3D_Sector();                                 // slot 0
    char pad04[8];                                         // +0x04
    unsigned char bC;             // +0x0C
    unsigned char bD;             // +0x0D
    unsigned char bE;             // +0x0E
    unsigned char bF;             // +0x0F
    K3D_SectorBV* bv;             // +0x10
    TOOvector<K3D_Sector_Link, unsigned long, 0> links;   // +0x14

    void AddDirectSectorLink(K3D_Sector* s);
    void RemoveDirectSectorLink(K3D_Sector* s);
    void ProcessDirectSectorLinks(BV_GraphicRegion* r);
    void ComputeRegionPolygon(MTH_tt_Vector3* verts, unsigned int& n, BV_GraphicRegion* r);
    void ComputePolygonPlanes(MTH_tt_Plane* planes, MTH_tt_Vector3* verts, unsigned int n);
    BV_GraphicRegion* pt_ApplyOccluders(BV_GraphicRegion* r, MTH_tt_HVecBox& box, K3D_FastOccluder** occs,
                                        unsigned int nOcc, unsigned int& outFlag);
    BV_GraphicRegion* pt_OptimizeGraphRegionForSubSector(BV_GraphicRegion* r, MTH_tt_HVecBox& box);
};

struct K3D_Sector_KDTree_Leave {
    K3D_Sub_Sector* sub;          // +0
    MTH_tt_Vector2 min;           // +4
    MTH_tt_Vector2 max;           // +0xC
};

struct K3D_Sub_Sector {
    TOOvector<K3D_GraphicInstance*, unsigned long, 0> inst;          // +0x00
    TOOvector<K3D_FastOccluder*, unsigned long, 0> occluders;        // +0x0C
    TOOvector<K3D_Sector_Link, unsigned long, 0> links;              // +0x18
    char pad24[4];
    unsigned short s28;                                               // +0x28 occluder count
    char pad2A[2];
    void AddObjectInstance(K3D_GraphicInstance* gi);
    void RemoveObjectInstance(K3D_GraphicInstance* gi);
    void UnlinkAllObjectInstance();
    void UpdateInstanceSorting(K3D_GraphicInstance* gi);
    void SortInstances();
    void GetAllGraphicInstances(K3D_RenderListPool* p);
    void AddOccluder(K3D_FastOccluder* occ);
    void AddSectorLink(K3D_Sector* s, K3D_Portal* p);
    void RemoveSectorLink(K3D_Sector* s);
    void RemoveSectorLink(K3D_Portal* p);
    void ComputeOccluders(BV_GraphicRegion* r, K3D_FastOccluder** occs, unsigned int& n);
};

struct TOOkdNode {
    unsigned long w0;             // split float with the axis in the low 2 bits, or leaf pointer | 3
};

template <class T, int N>
struct TOOkdLeaf {
    T** data;                     // +0
    unsigned short count;         // +4
    unsigned short maxSize;       // +6
    K3D_Sector_KDTree_Leave* ref; // +8
};

template <class T, class V, int N>
class TOOkdtree {
public:
    TOOkdNode* root;              // +0
    char pad04[0xC];
    void ComputeChildPointers(const TOOkdNode* node, TOOkdNode** c0, TOOkdNode** c1);
    void AddToTree(TOOkdNode* node, T* surf, const V* mn, const V* mx,
                   TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>& leaves);
    void ComputeAABBIntersectionNode(const TOOkdNode* node, TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>& leaves,
                                     const V* mn, const V* mx);
    void RemoveFromTree(TOOkdNode* node, T* surf, const V* mn, const V* mx,
                        TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>& leaves);
    void ComputePolyIntersectionNode(const TOOkdNode* node, TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>& leaves,
                                     const MTH_tt_Plane* planes, unsigned int n, TOOkdAABB<V>& box);
};

struct K3D_Object_Link_Surface {
    MTH_tt_Vector2 min;           // +0
    MTH_tt_Vector2 max;           // +8
    K3D_GraphicInstance* inst;    // +0x10
};

// K3D_VisibilityManager: +0x18 free list of K3D_Object_Link_Surface, +0x1C / +0x20 pass stamps.
struct K3D_VisibilityManager {
    char pad00[0x18];
    K3D_Object_Link_Surface* freeList;
    unsigned long stampA;         // +0x1C
    unsigned long stampB;         // +0x20
    void AddVisibleSubSector(K3D_Sub_Sector* sub, BV_GraphicRegion* r);
    void PostProcessOccluders(K3D_FastOccluder** occs, unsigned int& n);
    void AddObjectOccluders(unsigned int n, K3D_FastOccluder** occs, unsigned int count);
};
extern K3D_VisibilityManager* lbl_8054E090;

// K3D_GraphicInstance: +4 object pointer (its vtable pointer sits at +4 of the object), +0x28 matrix, +0xA8 position.
struct K3D_GraphicInstance {
    char pad00[4];
    char* obj4;
    char pad08[0x20];
    char mat28[0x80];
    MTH_tt_Vector3 pos;           // +0xA8
};

struct K3D_FastOccluder {
    char pad00[0xC];
    MTH_tt_HVecBox box;           // +0x0C
};

class K3D_Sector_KDTree : public K3D_Sector {
public:
    virtual ~K3D_Sector_KDTree();
    char pad20[4];                                                       // +0x20
    MTH_tt_HVecBox box;                                                  // +0x24 sector bounds
    MTH_tt_Vector2 minv;                                                 // +0x3C
    MTH_tt_Vector2 maxv;                                                 // +0x44
    TOOvector<K3D_Sector_KDTree_Leave, unsigned long, 0> leaves;         // +0x4C
    K3D_Sub_Sector* sub58;                                               // +0x58 whole-sector sub-sector
    TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4> tree;          // +0x5C
    MTH_tt_Vector2 treeMin;                                              // +0x6C
    MTH_tt_Vector2 treeMax;                                              // +0x74
    char pad7C[0x35C - 0x7C];
    unsigned long objCounter;                                            // +0x35C

    void OptimizeTree();
    void ReleaseSubSectors();
    void UpdateSubSectorTable();
    void RemoveObjectInstance(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* surf);
    void UnlinkAllObjectInstance();
    void UpdateHierarchicalVisibility(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* surf);
    void UpdateInstanceSorting(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* surf);
    void ConvertBox3DToMinMax2D(MTH_tt_HVecBox box, MTH_tt_Vector2& mn, MTH_tt_Vector2& mx);
    void AddOccluder(K3D_FastOccluder* occ);
    void RemoveOccluder(K3D_FastOccluder* occ);
    void AddSectorLink(K3D_Sector* s, K3D_Portal* p);
    void RemoveSectorLink(K3D_Sector* s);
    void RemoveSectorLink(K3D_Portal* p);
    void GetAllGraphicInstances(K3D_RenderListPool* p);
    void SortInstances();
    void ProcessVisibility(BV_GraphicRegion* r, unsigned long flag);
    void ProcessFullVisibility(BV_GraphicRegion* r);
};

typedef TOOkdLeaf<K3D_Object_Link_Surface, 4> KdLeaf_;
typedef TOOvector<KdLeaf_*, unsigned long, 0> KdLeafPtrVec_;

struct K3D_RenderList {
    virtual ~K3D_RenderList();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
};
struct K3D_RenderList_Sorted : K3D_RenderList {
    virtual ~K3D_RenderList_Sorted();
};

struct K3D_Scene {
    void* vptr;
    unsigned long w[14];          // +0x04 .. +0x38 (zeroed by the constructor)
    K3D_RenderList_Sorted* list;  // +0x3C
    K3D_Scene();
    void SetNbrSectors(unsigned long n);
};

// ---- K3D_Sector_KDTree::RemoveObjectInstance (8021AC70) ------------------------------------------------
void K3D_Sector_KDTree::RemoveObjectInstance(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* surf) {
    KdLeafPtrVec_ leaves;
    leaves.SetSize(0);
    tree.RemoveFromTree(tree.root, surf, &surf->min, &surf->max, leaves);
    if (leaves.count != 0) {
        for (unsigned long i = 0; i < leaves.count; i++) {
            leaves.data[i]->ref->sub->RemoveObjectInstance(gi);
        }
    } else {
        sub58->RemoveObjectInstance(gi);
    }
    K3D_VisibilityManager* vis = lbl_8054E090;
    *(K3D_Object_Link_Surface**)surf = vis->freeList;
    vis->freeList = surf;
    objCounter++;
}

// ---- TOOkdtree<K3D_Object_Link_Surface,Vector2,4>::RemoveFromTree (8021AD4C) ---------------------------
// NONMATCHING: 89.9% leaf-data loop and branch layout of the inner-node tests
template <>
void TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4>::RemoveFromTree(TOOkdNode* node, K3D_Object_Link_Surface* surf,
                                                                          const MTH_tt_Vector2* mn, const MTH_tt_Vector2* mx,
                                                                          KdLeafPtrVec_& leaves) {
    unsigned long axis = node->w0 & 3;
    if (axis == 3) {
        KdLeaf_* leaf = (KdLeaf_*)(node->w0 & ~3UL);
        if (leaf->count != 0) {
            K3D_Object_Link_Surface** p = leaf->data;
            K3D_Object_Link_Surface** last = leaf->data + (leaf->count - 1);
            for (unsigned long i = 0; i < leaf->count; i++, p++) {
                if (*p == surf) {
                    if (p < last) *p = *last;
                    fn_8021A080(leaf, leaf->count - 1);
                    break;
                }
            }
        }
        leaves.x_Add(leaf);
        return;
    }
    float split = *(float*)&node->w0;
    float lo = ((const float*)mn)[axis];
    float hi = ((const float*)mx)[axis];
    bool goLeft = split > lo;
    bool goRight = split < hi;
    TOOkdNode* c0;
    TOOkdNode* c1;
    ComputeChildPointers(node, &c0, &c1);
    if (goLeft) RemoveFromTree(c0, surf, mn, mx, leaves);
    if (goRight) RemoveFromTree(c1, surf, mn, mx, leaves);
}

// ---- K3D_Sector_KDTree::UpdateHierarchicalVisibility (8021AE98) ----------------------------------------
// NONMATCHING: 84.9% register and stack allocation; the 0x20/0x38 box copy and the leaf-list loops are as in the asm
void K3D_Sector_KDTree::UpdateHierarchicalVisibility(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* surf) {
    KdLeafPtrVec_ oldLeaves;
    KdLeafPtrVec_ newLeaves;
    if (bv == 0) return;
    oldLeaves.SetSize(0);
    tree.RemoveFromTree(tree.root, surf, &surf->min, &surf->max, oldLeaves);
    if (gi->obj4 != 0) {
        char* obj = gi->obj4;
        void* vt = *(void**)(obj + 4);
        typedef void (*BoxFn)(void* self, void* mat, MTH_tt_HVecBox* out);
        MTH_tt_HVecBox b;
        ((BoxFn)(*(void**)((char*)vt + 0x44)))(obj, gi->mat28, &b);
        MTH_tt_HVecBox copy = b;
        ConvertBox3DToMinMax2D(copy, surf->min, surf->max);
    } else {
        MTH_tt_Vector3 tp;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&tp, &gi->pos);
        surf->min.x = tp.x;
        surf->min.y = tp.y;
        surf->max = surf->min;
    }
    newLeaves.SetSize(0);
    tree.AddToTree(tree.root, surf, &surf->min, &surf->max, newLeaves);
    // leaves that are in both lists are dropped from both
    unsigned long i = 0;
    while (i < newLeaves.count) {
        bool found = false;
        for (unsigned long j = 0; j < oldLeaves.count; j++) {
            if (oldLeaves.data[j] == newLeaves.data[i]) {
                if (j < oldLeaves.count - 1) oldLeaves.data[j] = oldLeaves.data[oldLeaves.count - 1];
                oldLeaves.SetSize(oldLeaves.count - 1);
                found = true;
                break;
            }
        }
        if (found) {
            fn_802AB9F8(&newLeaves.data[i], &newLeaves.data[i + 1], (newLeaves.count - i - 1) * 4);
            newLeaves.SetSize(newLeaves.count - 1);
        } else {
            i++;
        }
    }
    for (unsigned long k = 0; k < oldLeaves.count; k++) {
        oldLeaves.data[k]->ref->sub->RemoveObjectInstance(gi);
    }
    for (unsigned long k = 0; k < newLeaves.count; k++) {
        newLeaves.data[k]->ref->sub->AddObjectInstance(gi);
    }
    objCounter++;
}

// ---- K3D_Sector_KDTree::UnlinkAllObjectInstance (8021B154) ---------------------------------------------
void K3D_Sector_KDTree::UnlinkAllObjectInstance() {
    for (unsigned long i = 0; i < leaves.count; i++) {
        leaves.data[i].sub->UnlinkAllObjectInstance();
    }
    sub58->UnlinkAllObjectInstance();
    ReleaseSubSectors();
    UpdateSubSectorTable();
}

// ---- K3D_Sector_KDTree::UpdateInstanceSorting (8021B1C0) -----------------------------------------------
void K3D_Sector_KDTree::UpdateInstanceSorting(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* surf) {
    KdLeafPtrVec_ hit;
    hit.SetSize(0);
    tree.ComputeAABBIntersectionNode(tree.root, hit, &surf->min, &surf->max);
    if (hit.count != 0) {
        for (unsigned long i = 0; i < hit.count; i++) {
            hit.data[i]->ref->sub->UpdateInstanceSorting(gi);
        }
    } else {
        sub58->UpdateInstanceSorting(gi);
    }
}

// ---- K3D_Sector_KDTree::ConvertBox3DToMinMax2D (8021B27C) ----------------------------------------------
// NONMATCHING: 95.3% register allocation of the four sums (target keeps the 0.99 products in f4/f5)
void K3D_Sector_KDTree::ConvertBox3DToMinMax2D(MTH_tt_HVecBox box, MTH_tt_Vector2& mn, MTH_tt_Vector2& mx) {
    float ex = 0.99f * box.h.x;
    float ey = 0.99f * box.h.y;
    float cx = box.c.x;
    float cy = box.c.y;
    mn.x = cx - ex;
    mn.y = cy - ey;
    mx.x = cx + ex;
    mx.y = cy + ey;
}

// ---- K3D_Sector_KDTree::AddOccluder (8021B2BC) ---------------------------------------------------------
void K3D_Sector_KDTree::AddOccluder(K3D_FastOccluder* occ) {
    KdLeafPtrVec_ hit;
    MTH_tt_Vector2 mn;
    MTH_tt_Vector2 mx;
    ConvertBox3DToMinMax2D(occ->box, mn, mx);
    hit.SetSize(0);
    tree.ComputeAABBIntersectionNode(tree.root, hit, &mn, &mx);
    if (hit.count != 0) {
        for (unsigned long i = 0; i < hit.count; i++) {
            hit.data[i]->ref->sub->AddOccluder(occ);
        }
    } else {
        sub58->AddOccluder(occ);
    }
}

// ---- K3D_Sector_KDTree::RemoveOccluder (8021B3AC) ------------------------------------------------------
void K3D_Sector_KDTree::RemoveOccluder(K3D_FastOccluder* occ) {
    for (unsigned long i = 0; i < leaves.count; i++) {
        fn_80217008(leaves.data[i].sub, occ);
    }
    fn_80217008(sub58, occ);
}

// ---- K3D_Sector_KDTree::AddSectorLink (8021B414) -------------------------------------------------------
void K3D_Sector_KDTree::AddSectorLink(K3D_Sector* s, K3D_Portal* p) {
    KdLeafPtrVec_ hit;
    if (p != 0) {
        MTH_tt_HVecBox pb = *(MTH_tt_HVecBox*)((char*)p + 0x30);
        MTH_tt_Vector2 mn;
        MTH_tt_Vector2 mx;
        ConvertBox3DToMinMax2D(pb, mn, mx);
        hit.SetSize(0);
        tree.ComputeAABBIntersectionNode(tree.root, hit, &mn, &mx);
        if (hit.count != 0) {
            for (unsigned long i = 0; i < hit.count; i++) {
                hit.data[i]->ref->sub->AddSectorLink(s, p);
            }
        } else {
            sub58->AddSectorLink(s, p);
        }
    } else {
        AddDirectSectorLink(s);
    }
}

// ---- K3D_Sector_KDTree::RemoveSectorLink(K3D_Sector*) (8021B528) ---------------------------------------
void K3D_Sector_KDTree::RemoveSectorLink(K3D_Sector* s) {
    RemoveDirectSectorLink(s);
    for (unsigned long i = 0; i < leaves.count; i++) {
        leaves.data[i].sub->RemoveSectorLink(s);
    }
    sub58->RemoveSectorLink(s);
}

// ---- K3D_Sector_KDTree::RemoveSectorLink(K3D_Portal*) (8021B594) ---------------------------------------
void K3D_Sector_KDTree::RemoveSectorLink(K3D_Portal* p) {
    for (unsigned long i = 0; i < leaves.count; i++) {
        leaves.data[i].sub->RemoveSectorLink(p);
    }
    sub58->RemoveSectorLink(p);
}

// ---- K3D_Sector_KDTree::GetAllGraphicInstances (8021B5FC) ----------------------------------------------
void K3D_Sector_KDTree::GetAllGraphicInstances(K3D_RenderListPool* p) {
    for (unsigned long i = 0; i < leaves.count; i++) {
        leaves.data[i].sub->GetAllGraphicInstances(p);
    }
    sub58->GetAllGraphicInstances(p);
}

// ---- K3D_Sector_KDTree::SortInstances (8021B664) -------------------------------------------------------
void K3D_Sector_KDTree::SortInstances() {
    for (unsigned long i = 0; i < leaves.count; i++) {
        leaves.data[i].sub->SortInstances();
    }
    sub58->SortInstances();
}

// ---- K3D_Sector_KDTree::ProcessVisibility (8021B6C0) ---------------------------------------------------
// NONMATCHING: 69.8% frame layout (928 vs 884 bytes), occluder/portal array allocation and the link-dedupe loop
void K3D_Sector_KDTree::ProcessVisibility(BV_GraphicRegion* r, unsigned long flag) {
    KdLeafPtrVec_ hit;
    unsigned int nOcc = 0;
    if (objCounter > 10000) OptimizeTree();
    K3D_VisibilityManager* vis = lbl_8054E090;
    if (++vis->stampB == 0) vis->stampB = 1;

    MTH_tt_Vector3 verts[64];
    MTH_tt_Plane planes[32];
    K3D_FastOccluder* occs[26];
    unsigned int nVerts;
    ComputeRegionPolygon(verts, nVerts, r);
    if (nVerts < 2) return;

    ComputePolygonPlanes(planes, verts, nVerts);
    MTH_tt_Vector2 bmin;
    MTH_tt_Vector2 bmax;
    bmin = treeMin;
    bmax = treeMax;
    TOOkdAABB<MTH_tt_Vector2> aabb;
    aabb.min = bmin;
    aabb.max = bmax;
    hit.SetSize(0);
    tree.ComputePolyIntersectionNode(tree.root, hit, planes, nVerts, aabb);

    if (lbl_804C1A18[0xA1] != 0) {
        for (unsigned long i = 0; i < hit.count; i++) {
            hit.data[i]->ref->sub->ComputeOccluders(r, occs, nOcc);
        }
        vis->PostProcessOccluders(occs, nOcc);
    }

    K3D_Portal* portals[32];
    K3D_Sector* sectors[32];
    unsigned long nP = 0;
    for (unsigned long i = 0; i < hit.count; i++) {
        KdLeaf_* leaf = hit.data[i];
        K3D_Sector_KDTree_Leave* ref = leaf->ref;
        MTH_tt_Vector2 center;
        MTH_tt_Vector2 half;
        center.x = (ref->min.x + ref->max.x) * 0.5f;
        center.y = (ref->min.y + ref->max.y) * 0.5f;
        half.x = ref->max.x - center.x;
        half.y = ref->max.y - center.y;
        MTH_tt_HVecBox b3;
        b3.c.x = center.x;
        b3.c.y = center.y;
        b3.c.z = box.c.z;
        b3.h.x = half.x;
        b3.h.y = half.y;
        b3.h.z = box.h.z;

        BV_GraphicRegion* reg;
        unsigned int local8;
        if (nOcc != 0) {
            reg = pt_ApplyOccluders(r, b3, occs, nOcc, local8);
        } else {
            local8 = 0;
            reg = r;
        }
        if (reg == 0) continue;
        K3D_Sub_Sector* sub = ref->sub;
        BV_GraphicRegion* reg2 = pt_OptimizeGraphRegionForSubSector(reg, b3);
        if (reg2 == 0) continue;
        vis->AddVisibleSubSector(sub, reg2);
        if (bC != 0 && local8 != 0) {
            vis->AddObjectOccluders(sub->s28, occs, local8);
        }
        for (unsigned long k = 0; k < sub->links.count; k++) {
            K3D_Sector_Link link = sub->links.data[k];
            K3D_Sector* s = link.sector;
            if (s->bF == 0) {
                K3D_Portal* portal = (K3D_Portal*)link.portal;
                unsigned long m = 0;
                for (; m < nP; m++) {
                    if (portals[m] == portal) break;
                }
                if (m == nP) {
                    portals[nP] = portal;
                    sectors[nP] = s;
                    nP++;
                }
            }
        }
    }
    for (unsigned long i = 0; i < nP; i++) {
        portals[i]->GoToSectorThroughPortal(r, sectors[i], occs, nOcc);
    }
    if (flag != 0) {
        ProcessDirectSectorLinks(r);
    }
}

// ---- K3D_Sector_KDTree::ProcessFullVisibility (8021BA58) -----------------------------------------------
void K3D_Sector_KDTree::ProcessFullVisibility(BV_GraphicRegion* r) {
    if (objCounter > 10000) OptimizeTree();
    for (unsigned long i = 0; i < leaves.count; i++) {
        lbl_8054E090->AddVisibleSubSector(leaves.data[i].sub, r);
    }
}

// ---- MTH_Vec2Add (8021BA34) ----------------------------------------------------------------------------
void MTH_Vec2Add(MTH_tt_Vector2* out, const MTH_tt_Vector2* a, const MTH_tt_Vector2* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
}

// ---- TOOkdtree<K3D_Object_Link_Surface,Vector2,4>::ComputePolyIntersectionNode (8021BAC8) --------------
// NONMATCHING: 76.2% box-child copies done through the struct (asm copies words) and the plane test order
template <>
void TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4>::ComputePolyIntersectionNode(
        const TOOkdNode* node, KdLeafPtrVec_& leaves, const MTH_tt_Plane* planes, unsigned int n,
        TOOkdAABB<MTH_tt_Vector2>& box) {
    unsigned long w = node->w0;
    unsigned long axis = w & 3;
    MTH_tt_Vector2 sum;
    MTH_Vec2Add(&sum, &box.min, &box.max);
    MTH_tt_Vector2 c;
    c.x = sum.x * lbl_8054F0DC;
    c.y = sum.y * lbl_8054F0DC;
    MTH_tt_Vector2 h;
    h.x = c.x - box.min.x;
    h.y = c.y - box.min.y;

    const MTH_tt_Plane* p = planes;
    const MTH_tt_Plane* end = planes + n;
    for (; p < end; p++) {
        float s = p->d + (p->n.x * c.x + p->n.y * c.y);
        if (s <= lbl_8054F060) continue;
        float r = fn_80016250(h.y * p->n.y);
        float rr = fn_80016250(h.x * p->n.x) + r;
        if (s > rr) break;
    }
    if (p < end) return;

    if (axis == 3) {
        KdLeaf_* leaf = (KdLeaf_*)(w & ~3UL);
        leaves.x_Add(leaf);
        return;
    }
    TOOkdNode* c0;
    TOOkdNode* c1;
    ComputeChildPointers(node, &c0, &c1);
    float split = *(const float*)node;
    TOOkdAABB<MTH_tt_Vector2> bA = box;   // child 1: min[axis] = split
    TOOkdAABB<MTH_tt_Vector2> bB = box;   // child 0: max[axis] = split
    ((float*)&bB.max)[axis] = split;
    ((float*)&bA.min)[axis] = split;
    ComputePolyIntersectionNode((const TOOkdNode*)c0, leaves, planes, n, bB);
    ComputePolyIntersectionNode((const TOOkdNode*)c1, leaves, planes, n, bA);
}

// ---- K3D_Scene::K3D_Scene (8021BCDC) -------------------------------------------------------------------
// NONMATCHING: 56.2% render-list allocation sequence and the zeroing loop (asm stores each field)
K3D_Scene::K3D_Scene() {
    vptr = (void*)lbl_8045F0C8;
    for (int i = 0; i < 14; i++) w[i] = 0;
    SetNbrSectors(0);
    MEM_M_PushExt(1);
    void* hp = fn_80007368(lbl_804A807C);
    unsigned long fl = *(unsigned long*)((char*)hp + 0x24);
    K3D_RenderList_Sorted* rl = (K3D_RenderList_Sorted*)fn_800400DC(lbl_804A807C, 0x394, fl);
    if (rl != 0) {
        __ct__14K3D_RenderListFv(rl);
        *(void**)rl = (void*)__vt__21K3D_RenderList_Sorted;
        *(float*)((char*)rl + 0x14) = lbl_8054F078;
        *(unsigned long*)((char*)rl + 0x18) = 1;
        *(unsigned short*)((char*)rl + 0x38C) = 0xFFFF;
        *(unsigned short*)((char*)rl + 0x38E) = 0;
        *(void**)rl = (void*)__vt__26K3D_RenderList_BackToFront;
        *(float*)((char*)rl + 0x14) = lbl_8054F080;
    }
    list = rl;
    void** vt = *(void***)rl;
    ((void (*)(K3D_RenderList_Sorted*, unsigned long))vt[3])(rl, 0x10);
    MEM_M_PopExt();
}

// ---- K3D_RenderList_Sorted::~K3D_RenderList_Sorted (8021BDF8) ------------------------------------------
K3D_RenderList_Sorted::~K3D_RenderList_Sorted() {}

// ---- TOOvector<K3D_Sector*> (8021BE54, 8021BEB8) -------------------------------------------------------
template <>
TOOvector<K3D_Sector*, unsigned long, 0>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template <>
bool TOOvector<K3D_Sector*, unsigned long, 0>::SetMaxSize(unsigned long n) {
    if (n != maxSize) {
        if (count > n) count = n;
        void* p = fn_800404E8(lbl_804A807C, data, n * 4);
        if (n != 0 && p == 0) return false;
        data = (K3D_Sector**)p;
        maxSize = n;
    }
    return true;
}

// ---- TOOvector<K3D_Portal*> (8021BF38, 8021BF9C) -------------------------------------------------------
template <>
TOOvector<K3D_Portal*, unsigned long, 0>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template <>
bool TOOvector<K3D_Portal*, unsigned long, 0>::SetMaxSize(unsigned long n) {
    if (n != maxSize) {
        if (count > n) count = n;
        void* p = fn_800404E8(lbl_804A807C, data, n * 4);
        if (n != 0 && p == 0) return false;
        data = (K3D_Portal**)p;
        maxSize = n;
    }
    return true;
}

// ---- TOOvector<K3D_SectorMesh*> (8021C01C, 8021C080) ---------------------------------------------------
template <>
TOOvector<K3D_SectorMesh*, unsigned long, 0>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template <>
bool TOOvector<K3D_SectorMesh*, unsigned long, 0>::SetMaxSize(unsigned long n) {
    if (n != maxSize) {
        if (count > n) count = n;
        void* p = fn_800404E8(lbl_804A807C, data, n * 4);
        if (n != 0 && p == 0) return false;
        data = (K3D_SectorMesh**)p;
        maxSize = n;
    }
    return true;
}
