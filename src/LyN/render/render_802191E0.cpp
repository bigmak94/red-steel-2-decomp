// K3D sector KD-tree (K3D_Sector_KDTree) and its TOOkdtree / TOOkdLeaf containers, 0x802191E0-0x8021AC70
// (packet D0093).
// K3D_Sector_KDTree (derives K3D_Sector, vptr at +0): +0x24 HVecBox sector bounds (filled by bv->GetBox, vtable +0x10),
// +0x3C / +0x44 2D min/max of the sector, +0x4C TOOvector<K3D_Sector_KDTree_Leave> (sub-sector table),
// +0x58 whole-sector K3D_Sub_Sector*, +0x5C TOOkdtree (cell vector at +0, 2D bounds at +0x10/+0x18, split limits at +0x20..+0x28),
// +0x35C object counter (set to 10000000 by DoSectoPreprocess, reset to 0 by OptimizeTree).
// TOOkdNode: first word = split float (inner node, low 2 bits = axis 0..2) or leaf pointer | 3.
// TOOkdLeafInfo (0x14): min (+0), max (+8), TOOkdLeaf* (+0x10).
// K3D_Sector_KDTree_Leave (0x14): sub-sector (+0), min (+4), max (+0xC).
// TOOkdLeaf (0xC): data (+0), count (ushort +4), max (ushort +6), K3D_Sector_KDTree_Leave* (+8).
// K3D_GraphicInstance +0x1C: list of {K3D_Sector*, K3D_Object_Link_Surface*, next} per sector.
#include "LyN/lyn.h"

struct MTH_tt_Vector2 {
    float x, y;
    MTH_tt_Vector2& operator=(const MTH_tt_Vector2& v);   // out of line (__as__14MTH_tt_Vector2FRC14MTH_tt_Vector2)
};
struct MTH_tt_HVecBox { MTH_tt_Vector3 c; MTH_tt_Vector3 h; };
// 2D box {min.x, min.y, max.x, max.y} copied word by word (no operator= calls)
struct RawBox4 { float f[4]; };

struct K3D_Sub_Sector;
struct K3D_Sector;
struct K3D_Sector_KDTree_Leave;
struct K3D_GraphicInstance;
struct K3D_Object_Link_Surface;
struct K3D_FastOccluder;

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern "C" void fn_800403C4(void* heap, void* p);                                   // heap free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);              // realloc
extern "C" void* fn_80076B78(unsigned long size);                                   // K3D heap alloc (0x2C)
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void fn_8021A080(void* v, unsigned long n);                              // SetSize of TOOvector<P Surface, Us>

// Vector with a delete-flag destructor: storage comes from the K3D heap.
// The target zeroes most local vectors inline (no constructor call), but our compiler never inlines a
// constructor: the primary template therefore has no constructor (TOOV_ZERO), and only the
// TOOkdLeaf* vector, whose constructor IS called out of line in the target, is a full specialization below.
#define TOOV_ZERO(v) ((v).data = 0, (v).count = 0, (v).maxSize = 0)
template <class T, class U, int N>
class TOOvector {
public:
    T* data;                      // +0
    U count;                      // +4
    U maxSize;                    // +8 (ushort containers: +6)
    ~TOOvector();
    bool SetMaxSize(unsigned long n);
    void SetSize(unsigned long n);
    long x_Add(const T& v);
    long x_Find(const T& v);
    void push_back(const T& v);
    T& operator[](unsigned long i) { return data[i]; }
    U GetSize() const { return count; }
};

inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free (delete flag in dtors)

// Graphic object of an instance: one data word, then its vptr (+4).
struct K3D_GfxObject_ {
    long w0;
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void GetWorldBox(const char* matrix, MTH_tt_HVecBox* out);   // slot 15: world bounding box
};

struct K3D_SectorBV {
    virtual ~K3D_SectorBV();                               // +0x08
    virtual void vf01();                                   // +0x0C
    virtual void GetBox(MTH_tt_HVecBox* out);              // +0x10: sector bounds box
};

struct K3D_Portal;
struct K3D_Sector_Link {
    K3D_Sector* sector;           // +0
    K3D_Portal* portal;           // +4
};

struct K3D_Portal;
struct K3D_RenderListPool;
struct BV_GraphicRegion;

// Virtual interface (order from __vt__17K3D_Sector_KDTree; slot N at vtable offset 8 + 4*N).
class K3D_Sector {
public:
    virtual ~K3D_Sector();                                                               // 0x08
    virtual void DoSectoPreprocess();                                                    // 0x0C
    virtual K3D_Object_Link_Surface* po_AddObjectInstance(K3D_GraphicInstance* gi);      // 0x10
    virtual void RemoveObjectInstance(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* s);
    virtual void UpdateHierarchicalVisibility(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* s);
    virtual void SortInstances();
    virtual void UpdateInstanceSorting(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* s);
    virtual void UnlinkAllObjectInstance();                                              // 0x24
    virtual void AddOccluder(K3D_FastOccluder* occ);                                     // 0x28
    virtual void RemoveOccluder(K3D_FastOccluder* occ);                                  // 0x2C
    virtual void AddSectorLink(K3D_Sector* s, K3D_Portal* portal);                       // 0x30
    virtual void RemoveSectorLink(K3D_Sector* s);
    virtual void RemoveSectorLink(K3D_Portal* portal);
    virtual void GetAllGraphicInstances(K3D_RenderListPool* pool);
    virtual void ProcessVisibility(BV_GraphicRegion* region, unsigned long flags);
    virtual void ProcessFullVisibility(BV_GraphicRegion* region);
    char pad04[0xA];
    unsigned char bE;             // +0x0E
    unsigned char bF;             // +0x0F
    K3D_SectorBV* bv;             // +0x10
    char links[0xC];              // +0x14 TOOvector<K3D_Sector_Link>
};

struct K3D_Sector_KDTree_Leave {
    K3D_Sub_Sector* sub;          // +0
    MTH_tt_Vector2 min;           // +4
    MTH_tt_Vector2 max;           // +0xC
};

struct K3D_Sub_Sector {
    TOOvector<K3D_GraphicInstance*, unsigned long, 0> inst;         // +0x00
    TOOvector<K3D_FastOccluder*, unsigned long, 0> occluders;       // +0x0C
    TOOvector<K3D_Sector_Link, unsigned long, 0> links;             // +0x18
    char pad24[8];
    K3D_Sub_Sector();
    ~K3D_Sub_Sector();
    static void* operator new(unsigned long size) { return fn_80076B78(size); }
    void AddObjectInstance(K3D_GraphicInstance* gi);
};

struct TOOkdNode {
    unsigned long w0;             // split float with the axis in the low 2 bits, or leaf pointer | 3
};

// A cell holds a 3-level subtree: nodes 0..2 are inner nodes whose children are nodes 2i+1, 2i+2 of the same
// cell; the children of nodes 3..6 are the two first nodes of a pair of child cells. hdr: bits 0-3 = which of
// nodes 3..6 have child cells, bits 4-31 = index of the first child cell pair (pairs are stored in bit order).
struct TOOkdTreeCell {
    TOOkdNode nodes[7];           // +0
    unsigned long hdr;            // +0x1C
};

// Split candidate of TOOkdtree::bTryToDivideLeafRecursively: coordinate and value index * 2 (+1 = max side).
struct TOOkdBoundary {
    float pos;                    // +0
    unsigned long id;             // +4
};
struct TOOBoundaryComparator { unsigned char b; };   // one (unused) byte, zeroed by the caller
// The cell vector (alignment 32) has its own SetSize elsewhere: declared only, never instantiated here.
template <> void TOOvector<TOOkdTreeCell, unsigned long, 32>::SetSize(unsigned long n);
namespace std {
template <class It, class Cmp> void sort(It first, It last, Cmp comp);
}
template <int N> unsigned long MTH_CountBits(unsigned long v);
extern "C" void fn_80078FC4(TOOvector<TOOkdBoundary, unsigned long, 0>* v, unsigned long n);   // SetSize
extern "C" float fn_80016250(float x);                                                      // fabsf
extern "C" void* fn_802AB9F8(void* dst, const void* src, unsigned long n);                  // memmove

template <class T, int N>
struct TOOkdLeaf {
    T** data;                     // +0
    unsigned short count;         // +4
    unsigned short maxSize;       // +6
    K3D_Sector_KDTree_Leave* ref; // +8
    static void* operator new(unsigned long size) { return fn_80076B78(size); }
    TOOkdLeaf();
    ~TOOkdLeaf();
    void vAddValue(T* v);
};

template <class T, int N>
class TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0> {
public:
    TOOkdLeaf<T, N>** data;       // +0
    unsigned long count;          // +4
    unsigned long maxSize;        // +8
    TOOvector();
    ~TOOvector();
    bool SetMaxSize(unsigned long n);
    void SetSize(unsigned long n);
    long x_Add(TOOkdLeaf<T, N>* const& v);
};

template <class T, class V, int N>
struct TOOkdLeafInfo {
    V min;                        // +0
    V max;                        // +8
    TOOkdLeaf<T, N>* leaf;        // +0x10
};

template <class T, class V, int N>
class TOOkdtree {
public:
    // +0: TOOvector<TOOkdTreeCell, unsigned long, 32> of node cells; the first node of cell 0 is the root.
    union {
        TOOkdNode* root;          // +0
        TOOkdTreeCell* cells;     // +0
    };
    unsigned long cellCount;      // +4
    unsigned long cellMax;        // +8
    char pad0C[4];
    V min;                        // +0x10 tree bounds
    V max;                        // +0x18
    long minSplitScore;           // +0x20 a split must leave at least this many values on its smaller side
    unsigned long maxLeafValues;  // +0x24 leaves with fewer values are not divided
    float minExtent;              // +0x28 boxes thinner than this on an axis are not split on it
    TOOvector<TOOkdTreeCell, unsigned long, 32>& CellVec() { return *(TOOvector<TOOkdTreeCell, unsigned long, 32>*)this; }
    TOOkdTreeCell& CellAt(unsigned long i) { return cells[i]; }
    ~TOOkdtree();
    unsigned long uNodeAddressToIndex(const TOOkdNode* node);   // (cell index << 8) | node index in the cell
    void DestroyTree();
    void Init();
    unsigned long uGetNodeLeafNb(const TOOkdNode* node);
    void ComputeChildPointers(const TOOkdNode* node, TOOkdNode** c0, TOOkdNode** c1);
    void AddToTree(TOOkdNode* node, T* surf, const V* mn, const V* mx);
    void AddToTree(TOOkdNode* node, T* surf, const V* mn, const V* mx,
                   TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>& leaves);
    void ComputeAABBIntersectionNode(const TOOkdNode* node, TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>& leaves,
                                     const V* mn, const V* mx);
    bool bTryToDivideLeafRecursively(TOOkdNode* node, V mn, V mx);
};

struct K3D_Object_Link_Surface {
    MTH_tt_Vector2 min;           // +0 (the pool free-list next pointer lives here while pooled)
    MTH_tt_Vector2 max;           // +8
    K3D_GraphicInstance* inst;    // +0x10
};

// K3D_VisibilityManager: +0x18 free list of K3D_Object_Link_Surface.
struct K3D_VisibilityManager {
    char pad00[0x18];
    K3D_Object_Link_Surface* freeList;
    void AllocManyObjectLinkSurfaces(unsigned short n);
};
extern K3D_VisibilityManager* lbl_8054E090;

// Per-sector entry of a graphic instance (+0x1C list): sector, its surface, next.
struct GI_SectorEntry {
    K3D_Sector* sector;           // +0
    K3D_Object_Link_Surface* surf;// +4
    GI_SectorEntry* next;         // +8
};

// K3D_GraphicInstance: +4 object pointer (the object's vtable pointer sits at +4 of it), +0x1C sector list,
// +0x28 matrix, +0xA8 position.
struct K3D_GraphicInstance {
    char pad00[4];
    K3D_GfxObject_* obj;          // +0x04
    char pad08[0x14];
    GI_SectorEntry* list1C;
    char pad20[8];
    char mat28[0x80];
    MTH_tt_Vector3 pos;           // +0xA8
};

class K3D_Sector_KDTree : public K3D_Sector {
public:
    virtual ~K3D_Sector_KDTree();
    char pad20[4];                                                       // +0x20
    MTH_tt_HVecBox box;                                                  // +0x24 sector bounds (from bv->GetBox)
    MTH_tt_Vector2 minv;                                                 // +0x3C
    MTH_tt_Vector2 maxv;                                                 // +0x44
    TOOvector<K3D_Sector_KDTree_Leave, unsigned long, 0> leaves;         // +0x4C
    K3D_Sub_Sector* sub58;                                               // +0x58 whole-sector sub-sector
    TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4> tree;          // +0x5C
    char pad88[0x35C - 0x88];
    unsigned long objCounter;                                            // +0x35C

    virtual void DoSectoPreprocess();
    virtual K3D_Object_Link_Surface* po_AddObjectInstance(K3D_GraphicInstance* gi);
    virtual void RemoveObjectInstance(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* s);
    virtual void UpdateHierarchicalVisibility(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* s);
    virtual void SortInstances();
    virtual void UpdateInstanceSorting(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* s);
    virtual void UnlinkAllObjectInstance();
    virtual void AddOccluder(K3D_FastOccluder* occ);
    virtual void RemoveOccluder(K3D_FastOccluder* occ);
    virtual void AddSectorLink(K3D_Sector* s, K3D_Portal* portal);
    virtual void RemoveSectorLink(K3D_Sector* s);
    virtual void RemoveSectorLink(K3D_Portal* portal);
    virtual void GetAllGraphicInstances(K3D_RenderListPool* pool);
    virtual void ProcessVisibility(BV_GraphicRegion* region, unsigned long flags);
    virtual void ProcessFullVisibility(BV_GraphicRegion* region);
    void ReleaseSubSectors();
    void UpdateSubSectorTable();
    void OptimizeTree();
    void ConvertBox3DToMinMax2D(MTH_tt_HVecBox box, MTH_tt_Vector2& mn, MTH_tt_Vector2& mx);
};

typedef TOOkdLeaf<K3D_Object_Link_Surface, 4> KdLeaf_;
typedef TOOkdLeafInfo<K3D_Object_Link_Surface, MTH_tt_Vector2, 4> KdLeafInfo_;
typedef TOOvector<KdLeaf_*, unsigned long, 0> KdLeafPtrVec_;
typedef TOOvector<KdLeafInfo_, unsigned long, 0> KdLeafInfoVec_;
typedef TOOvector<K3D_Object_Link_Surface*, unsigned short, 0> SurfPtrVecS_;
typedef TOOvector<K3D_GraphicInstance*, unsigned long, 0> GraphicInstVec_;
typedef TOOvector<K3D_FastOccluder*, unsigned long, 0> OccVec_;
typedef TOOvector<K3D_Sector_Link, unsigned long, 0> LinkVec_;

// The vector constructor is inlined for every type but TOOkdLeaf*, which the target calls out of line
// (explicit specialization, defined at 0x80219E08 below).

extern "C" void fn_80219644(KdLeafInfoVec_* v, unsigned long n);
extern "C" void fn_80219684(TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4>* tree, KdLeafInfoVec_* info,
                            TOOkdNode* node, const RawBox4* box);

// ---- TOOkdLeaf ctor (80218 -> 802191E0) ---------------------------------------------------------------

template <class T, int N>
TOOkdLeaf<T, N>::TOOkdLeaf() {
    data = 0;
    count = 0;
    maxSize = 0;
}

// ---- K3D_Sector_KDTree dtor and ReleaseSubSectors -------------------------------------------------------

K3D_Sector_KDTree::~K3D_Sector_KDTree() {
    ReleaseSubSectors();
}

void K3D_Sector_KDTree::ReleaseSubSectors() {
    tree.DestroyTree();
    tree.Init();
    for (unsigned long i = 0; i < leaves.count; i++) {
        delete leaves.data[i].sub;
    }
    leaves.SetSize(0);
    if (sub58) {
        delete sub58;
        sub58 = 0;
    }
}

// ---- TOOvector members (generic; only the in-list instances are emitted by the packet) -----------------

template <class T, class U, int N>
void TOOvector<T, U, N>::SetSize(unsigned long n) {
    if (n > maxSize) SetMaxSize(n);
    count = n;
}

// ---- K3D_Sector_KDTree::UpdateSubSectorTable ------------------------------------------------------------

// The loop condition reads the count through GetSize(): an inline accessor read is not CSE'd with the later
// count loads, which reproduces the target's reload.
void K3D_Sector_KDTree::UpdateSubSectorTable() {
    KdLeafInfoVec_ info;
    TOOV_ZERO(info);
    unsigned long n = tree.uGetNodeLeafNb(tree.root);
    while (leaves.GetSize() < n) {
        if (leaves.data == 0 || leaves.count == leaves.maxSize) {
            unsigned long m = leaves.maxSize * 3 / 2 + 4;
            unsigned long lim = leaves.maxSize * 2;
            if (m > lim) m = lim;
            if (m < 4) m = 4;
            leaves.SetMaxSize(m);
        }
        leaves.SetSize(leaves.count + 1);
        K3D_Sector_KDTree_Leave& e = leaves[leaves.count - 1];
        e.sub = new K3D_Sub_Sector;
    }
    fn_80219644(&info, 0);
    MTH_tt_Vector2 box[2];
    box[0] = tree.min;
    box[1] = tree.max;
    fn_80219684(&tree, &info, tree.root, (const RawBox4*)box);
    for (unsigned long i = 0; i < info.count; i++) {
        leaves.data[i].min = info.data[i].min;
        leaves.data[i].max = info.data[i].max;
        info.data[i].leaf->ref = &leaves.data[i];
    }
    sub58 = new K3D_Sub_Sector;
}

// ---- TOOvector<TOOkdLeafInfo> dtor and SetMaxSize -------------------------------------------------------

template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template <class T, class U, int N>
bool TOOvector<T, U, N>::SetMaxSize(unsigned long n) {
    if (n != maxSize) {
        if (count > n) count = n;
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) return false;
        data = p;
        maxSize = n;
    }
    return true;
}

// ---- TOOkdtree::uGetNodeLeafNb --------------------------------------------------------------------------

template <class T, class V, int N>
unsigned long TOOkdtree<T, V, N>::uGetNodeLeafNb(const TOOkdNode* node) {
    if ((node->w0 & 3) == 3) return 1;
    TOOkdNode* a;
    TOOkdNode* b;
    ComputeChildPointers(node, &a, &b);
    return uGetNodeLeafNb(a) + uGetNodeLeafNb(b);
}

// fn_80219644: SetSize of the TOOkdLeafInfo vector (unnamed in the target)
extern "C" void fn_80219644(KdLeafInfoVec_* v, unsigned long n) {
    if (n > v->maxSize) v->SetMaxSize(n);
    v->count = n;
}

// fn_80219684: collects the leaves under a node whose box is clipped at the split plane (recursive)
// NONMATCHING: 94.4% instruction scheduling of the two child box copies (logic verified); the word-by-word
// copy of the first child box is only there to get closer to the target's load/store order.
extern "C" void fn_80219684(TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4>* tree, KdLeafInfoVec_* info,
                            TOOkdNode* node, const RawBox4* box) {
    unsigned long w = node->w0;
    unsigned long axis = w & 3;
    if (axis == 3) {
        KdLeaf_* leaf = (KdLeaf_*)(w & ~3UL);
        RawBox4 copy = *box;
        bool ok;
        if (info->data == 0 || info->count == info->maxSize) {
            unsigned long m = info->maxSize * 3 / 2 + 4;
            unsigned long lim = info->maxSize * 2;
            if (m > lim) m = lim;
            if (m < 4) m = 4;
            ok = info->SetMaxSize(m);
        } else {
            ok = true;
        }
        if (ok) {
            KdLeafInfo_* e = &info->data[info->count];
            *(RawBox4*)e = copy;
            e->leaf = leaf;
            fn_80219644(info, info->count + 1);
        }
        return;
    }
    TOOkdNode* a;
    TOOkdNode* b;
    tree->ComputeChildPointers(node, &a, &b);
    RawBox4 b2;
    ((unsigned long*)&b2)[1] = ((const unsigned long*)box)[1];
    float split = *(float*)node;
    ((unsigned long*)&b2)[0] = ((const unsigned long*)box)[0];
    ((unsigned long*)&b2)[3] = ((const unsigned long*)box)[3];
    ((unsigned long*)&b2)[2] = ((const unsigned long*)box)[2];
    RawBox4 b1 = *box;
    float* p2 = &b2.f[2];
    p2[axis] = split;                            // child a: max[axis] = split
    b1.f[axis] = split;                          // child b: min[axis] = split
    fn_80219684(tree, info, a, &b2);
    fn_80219684(tree, info, b, &b1);
}

// ---- K3D_Sector_KDTree::OptimizeTree ----------------------------------------------------------------------

// NONMATCHING: 98.8% register numbering in the gather loop (the target gives the source-element base r31 and
// the loop counters r28-r30; logic verified block by block). The vector appends and the duplicate searches are
// written out: the target inlines them (x_Add/x_Find/SetSize of these three vector types never exist out of line).
void K3D_Sector_KDTree::OptimizeTree() {
    GraphicInstVec_ insts;
    OccVec_ occs;
    LinkVec_ links;
    TOOV_ZERO(insts);
    TOOV_ZERO(occs);
    TOOV_ZERO(links);
    KdLeafPtrVec_ lf;
    objCounter = 0;
    // 1. gather the instances, occluders and links of every sub-sector (the leaves, then the whole-sector
    //    one), each only once
    for (unsigned long i = 0; i <= leaves.count; i++) {
        K3D_Sub_Sector* sub = (i < leaves.count) ? leaves.data[i].sub : sub58;
        for (unsigned long j = 0; j < sub->inst.count; j++) {
            K3D_GraphicInstance* const& v = sub->inst.data[j];
            K3D_GraphicInstance** end = insts.data + insts.count;
            for (K3D_GraphicInstance** p = insts.data; p < end; p++) {
                if (*p == v) goto nextInst;
            }
            {
                bool ok;
                if (insts.data == 0 || insts.count == insts.maxSize) {
                    unsigned long m = insts.maxSize * 3 / 2 + 4;
                    unsigned long lim = insts.maxSize * 2;
                    if (m > lim) m = lim;
                    if (m < 4) m = 4;
                    ok = insts.SetMaxSize(m);
                } else {
                    ok = true;
                }
                if (ok) {
                    insts.data[insts.count] = v;
                    unsigned long n = insts.count + 1;
                    if (n > insts.maxSize) insts.SetMaxSize(n);
                    insts.count = n;
                }
            }
        nextInst:;
        }
        for (unsigned long j = 0; j < sub->occluders.count; j++) {
            K3D_FastOccluder* const& v = sub->occluders.data[j];
            K3D_FastOccluder** end = occs.data + occs.count;
            for (K3D_FastOccluder** p = occs.data; p < end; p++) {
                if (*p == v) goto nextOcc;
            }
            {
                bool ok;
                if (occs.data == 0 || occs.count == occs.maxSize) {
                    unsigned long m = occs.maxSize * 3 / 2 + 4;
                    unsigned long lim = occs.maxSize * 2;
                    if (m > lim) m = lim;
                    if (m < 4) m = 4;
                    ok = occs.SetMaxSize(m);
                } else {
                    ok = true;
                }
                if (ok) {
                    occs.data[occs.count] = v;
                    unsigned long n = occs.count + 1;
                    if (n > occs.maxSize) occs.SetMaxSize(n);
                    occs.count = n;
                }
            }
        nextOcc:;
        }
        for (unsigned long j = 0; j < sub->links.count; j++) {
            const K3D_Sector_Link& lk = sub->links.data[j];
            K3D_Sector_Link* end = links.data + links.count;
            for (K3D_Sector_Link* p = links.data; p < end; p++) {
                bool eq = p->sector == lk.sector && p->portal == lk.portal;
                if (eq) goto nextLink;
            }
            {
                bool ok;
                if (links.data == 0 || links.count == links.maxSize) {
                    unsigned long m = links.maxSize * 3 / 2 + 4;
                    unsigned long lim = links.maxSize * 2;
                    if (m > lim) m = lim;
                    if (m < 4) m = 4;
                    ok = links.SetMaxSize(m);
                } else {
                    ok = true;
                }
                if (ok) {
                    K3D_Sector_Link* d = &links.data[links.count];
                    d->sector = lk.sector;
                    d->portal = lk.portal;
                    unsigned long n = links.count + 1;
                    if (n > links.maxSize) links.SetMaxSize(n);
                    links.count = n;
                }
            }
        nextLink:;
        }
    }
    // 2. release the sub-sectors, re-insert the surface of every instance into the tree and split it again
    ReleaseSubSectors();
    for (unsigned long i = 0; i < insts.count; i++) {
        K3D_Object_Link_Surface* surf = 0;
        for (GI_SectorEntry* e = insts.data[i]->list1C; e; e = e->next) {
            if (e->sector == this) {
                surf = e->surf;
                break;
            }
        }
        tree.AddToTree(tree.root, surf, &surf->min, &surf->max);
    }
    tree.bTryToDivideLeafRecursively(tree.root, tree.min, tree.max);
    UpdateSubSectorTable();
    // 3. put every instance back into the sub-sectors its surface overlaps (or the whole-sector one)
    for (unsigned long i = 0; i < insts.count; i++) {
        K3D_Object_Link_Surface* surf = 0;
        for (GI_SectorEntry* e = insts.data[i]->list1C; e; e = e->next) {
            if (e->sector == this) {
                surf = e->surf;
                break;
            }
        }
        lf.SetSize(0);
        tree.ComputeAABBIntersectionNode(tree.root, lf, &surf->min, &surf->max);
        if (lf.count != 0) {
            for (unsigned long k = 0; k < lf.count; k++) {
                K3D_Sector_KDTree_Leave* ref = lf.data[k]->ref;
                ref->sub->inst.x_Find(insts.data[i]);
                ref->sub->AddObjectInstance(insts.data[i]);
            }
        } else {
            sub58->AddObjectInstance(insts.data[i]);
        }
    }
    // 4. re-add the occluders and the sector links through the virtual interface
    for (unsigned long i = 0; i < occs.count; i++) {
        AddOccluder(occs.data[i]);
    }
    for (unsigned long i = 0; i < links.count; i++) {
        AddSectorLink(links.data[i].sector, links.data[i].portal);
    }
}

// ---- TOOvector<TOOkdLeaf*> ctor/dtor/SetMaxSize -----------------------------------------------------------

template <class T, int N>
TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>::TOOvector() {
    data = 0;
    count = 0;
    maxSize = 0;
}

template <class T, int N>
TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template <class T, int N>
bool TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>::SetMaxSize(unsigned long n) {
    if (n != maxSize) {
        if (count > n) count = n;
        TOOkdLeaf<T, N>** p = (TOOkdLeaf<T, N>**)fn_800404E8(lbl_804A807C, data, n * sizeof(TOOkdLeaf<T, N>*));
        if (n != 0 && p == 0) return false;
        data = p;
        maxSize = n;
    }
    return true;
}

// ---- TOOkdtree::AddToTree, TOOkdLeaf::vAddValue ---------------------------------------------------------

template <class T, class V, int N>
void TOOkdtree<T, V, N>::AddToTree(TOOkdNode* node, T* surf, const V* mn, const V* mx) {
    unsigned long w = node->w0;
    unsigned long axis = w & 3;
    if (axis == 3) {
        TOOkdLeaf<T, N>* leaf = (TOOkdLeaf<T, N>*)(w & ~3UL);
        leaf->vAddValue(surf);
        return;
    }
    float split = *(float*)node;
    bool ltMax;
    bool gtMin = split > ((const float*)mn)[axis];
    ltMax = split < ((const float*)mx)[axis];
    TOOkdNode* c0;
    TOOkdNode* c1;
    ComputeChildPointers(node, &c0, &c1);
    if (gtMin) AddToTree(c0, surf, mn, mx);
    if (ltMax) AddToTree(c1, surf, mn, mx);
}

template <class T, int N>
void TOOkdLeaf<T, N>::vAddValue(T* v) {
    bool ok;
    if (data == 0 || count == maxSize) {
        unsigned short m = (unsigned short)(maxSize * 3UL / 2 + 4);
        if (m > maxSize * 2) m = (unsigned short)(maxSize * 2);
        if (m < 4) m = 4;
        ok = ((TOOvector<T*, unsigned short, 0>*)this)->SetMaxSize(m);
    } else {
        ok = true;
    }
    if (ok) {
        data[count] = v;
        fn_8021A080((void*)this, count + 1);
    }
}

// fn_8021A080: SetSize of TOOvector<P Surface, unsigned short> (the leaf value vector)
extern "C" void fn_8021A080(void* v, unsigned long n) {
    SurfPtrVecS_* s = (SurfPtrVecS_*)v;
    if (n > s->maxSize) s->SetMaxSize(n);
    s->count = (unsigned short)n;
}

// ---- TOOkdtree::bTryToDivideLeafRecursively ----------------------------------------------------------------

// Splits a leaf in two along the axis (x or y) that leaves the most values strictly on each side (sweep over
// the sorted min/max boundaries of its values), then recurses into both halves. Returns false when the leaf is
// too small or no split is good enough.
// NONMATCHING: 93.0% general-register numbering and the stack slot of the child box m (target 0x48, before the
// boundary temps); every call, constant, compare and store verified against the asm.
template <class T, class V, int N>
bool TOOkdtree<T, V, N>::bTryToDivideLeafRecursively(TOOkdNode* node, V mn, V mx) {
    // (locals declared up front in the target's register order)
    unsigned long idx;
    TOOkdLeaf<T, N>* leaf;
    unsigned long n;
    TOOkdLeaf<T, N>* l0;
    TOOkdLeaf<T, N>* l1;
    long bestScore;
    unsigned long j;
    unsigned long axis;
    unsigned long bestAxis;
    long right;
    unsigned long i;
    long left;
    long best;
    long score;
    float s;
    float split;
    float lo;
    float hi;
    float cur;
    float next;
    float gap;
    float vmax;
    leaf = (TOOkdLeaf<T, N>*)(node->w0 & ~3UL);
    n = leaf->count;
    if (n < maxLeafValues) return false;
    TOOvector<TOOkdBoundary, unsigned long, 0> bounds;
    TOOV_ZERO(bounds);
    bounds.SetMaxSize(n * 2);
    split = 0.0f;
    bestScore = 0;
    bestAxis = 0;
    for (axis = 0; axis < 2; axis++) {
        if (((float*)&mx)[axis] - ((float*)&mn)[axis] < minExtent) continue;
        fn_80078FC4(&bounds, 0);
        for (i = 0; i < n; i++) {
            T* v = leaf->data[i];
            s = ((float*)&v->max)[axis];
            TOOkdBoundary b0;
            b0.pos = ((float*)&v->min)[axis];
            b0.id = i * 2;
            bounds.push_back(b0);
            TOOkdBoundary b1;
            b1.pos = s;
            b1.id = i * 2 + 1;
            bounds.push_back(b1);
        }
        TOOBoundaryComparator cmp = {0};
        std::sort<TOOkdBoundary*, TOOBoundaryComparator&>(bounds.data, bounds.data + bounds.count, cmp);
        lo = 0.0f;
        hi = lo;
        right = n;
        best = 0;
        left = 0;
        for (j = 0; j < bounds.count; j++) {
            TOOkdBoundary* b = &bounds.data[j];
            unsigned long isMax = b->id & 1;
            if (isMax) left++;
            if (!isMax) right--;
            score = (left <= right) ? left : right;
            if (score > best) {
                next = b[1].pos;
                cur = b->pos;
                gap = next - cur;
                if (131072.0f * gap > fn_80016250(cur) + fn_80016250(next)) {
                    lo = cur;
                    best = score;
                    hi = next;
                }
            }
        }
        if (bestScore <= best) {
            split = 0.5f * (hi + lo);
            bestScore = best;
            bestAxis = axis;
        }
    }
    if (bestScore < minSplitScore) return false;

    // turn the leaf node into an inner node and share its values out between two new leaves
    *(float*)node = split;
    node->w0 = (node->w0 & ~3UL) | (bestAxis & 3);
    s = *(float*)node;
    l0 = new TOOkdLeaf<T, N>;
    l1 = new TOOkdLeaf<T, N>;
    for (i = 0; i < n; i++) {
        T* v = leaf->data[i];
        vmax = ((float*)&v->max)[bestAxis];
        if (((float*)&v->min)[bestAxis] <= s) l0->vAddValue(v);
        if (vmax >= s) l1->vAddValue(v);
    }
    delete leaf;

    // find (or allocate) the two child nodes
    idx = uNodeAddressToIndex(node);
    TOOkdNode* c0;
    TOOkdNode* c1;
    TOOkdNode* p0;
    TOOkdNode* p1;
    unsigned long id2 = uNodeAddressToIndex(node);
    unsigned long sub = (unsigned char)id2;
    if (sub < 3) {
        p0 = node + (sub + 1);
        p1 = p0 + 1;
    } else {
        unsigned long cell = id2 >> 8;
        unsigned long mask = CellAt(cell).hdr;
        unsigned long bit = 1 << (sub - 3);
        unsigned long first = (mask & ~0xFUL) >> 4;
        mask = (mask & 0xF) | bit;
        unsigned long pos;
        if (first == 0) {
            first = cellCount;
            CellVec().SetSize(first + 2);
            pos = first;
            CellAt(pos).hdr = 0;
            CellAt(pos + 1).hdr = 0;
        } else {
            unsigned long before = MTH_CountBits<4>(mask & (bit - 1));
            unsigned long oldCount = cellCount;
            pos = first + before * 2;
            CellVec().SetSize(oldCount + 2);
            fn_802AB9F8(&CellAt(pos) + 2, &CellAt(pos), (oldCount - pos) * sizeof(TOOkdTreeCell));
            CellAt(pos).hdr = 0;
            CellAt(pos + 1).hdr = 0;
            for (unsigned long c = 0; c < cellCount; c++) {
                unsigned long h = CellAt(c).hdr;
                unsigned long ch = (h & ~0xFUL) >> 4;
                if (ch >= pos) CellAt(c).hdr = (h & 0xF) | ((ch + 2) << 4);
            }
        }
        CellAt(cell).hdr = mask | (first << 4);
        p0 = CellAt(pos).nodes;
        p1 = CellAt(pos + 1).nodes;
    }
    c0 = p0;
    c1 = p1;
    c0->w0 = (unsigned long)l0 + 3;
    c1->w0 = (unsigned long)l1 + 3;
    V m = mx;
    ((float*)&m)[bestAxis] = s;
    bTryToDivideLeafRecursively(c0, mn, m);
    // the cell vector may have moved: recompute the children from the node index
    ComputeChildPointers(&cells[idx >> 8].nodes[idx & 0xFF], &c0, &c1);
    m.x = mn.x;
    m.y = mn.y;
    ((float*)&m)[bestAxis] = s;
    bTryToDivideLeafRecursively(c1, m, mx);
    return true;
}

// ---- TOOvector members (generic) --------------------------------------------------------------------

template <class T, class U, int N>
long TOOvector<T, U, N>::x_Add(const T& v) {
    bool ok;
    if (data == 0 || count == maxSize) {
        unsigned long m = maxSize * 3 / 2 + 4;
        unsigned long lim = maxSize * 2;
        if (m > lim) m = lim;
        if (m < 4) m = 4;
        ok = SetMaxSize(m);
    } else {
        ok = true;
    }
    if (!ok) return -1;
    data[count] = v;
    SetSize(count + 1);
    return count - 1;
}

template <class T, class U, int N>
long TOOvector<T, U, N>::x_Find(const T& v) {
    T* end = data + count;
    for (T* p = data; p < end; p++) {
        if (*p == v) return p - data;
    }
    return -1;
}

// ---- TOOvector<TOOkdLeaf*>::SetSize, TOOkdtree::ComputeAABBIntersectionNode, TOOvector<TOOkdLeaf*>::x_Add ----

template <class T, int N>
void TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>::SetSize(unsigned long n) {
    if (n > maxSize) SetMaxSize(n);
    count = n;
}

template <class T, class V, int N>
void TOOkdtree<T, V, N>::ComputeAABBIntersectionNode(const TOOkdNode* node,
                                                     TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>& leaves,
                                                     const V* mn, const V* mx) {
    unsigned long w = node->w0;
    unsigned long axis = w & 3;
    if (axis == 3) {
        TOOkdLeaf<T, N>* leaf = (TOOkdLeaf<T, N>*)(w & ~3UL);
        leaves.x_Add(leaf);
        return;
    }
    float split = *(const float*)node;
    bool ltMax;
    bool gtMin = split > ((const float*)mn)[axis];
    ltMax = split < ((const float*)mx)[axis];
    TOOkdNode* c0;
    TOOkdNode* c1;
    ComputeChildPointers(node, &c0, &c1);
    if (gtMin) ComputeAABBIntersectionNode(c0, leaves, mn, mx);
    if (ltMax) ComputeAABBIntersectionNode(c1, leaves, mn, mx);
}

template <class T, int N>
long TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>::x_Add(TOOkdLeaf<T, N>* const& v) {
    bool ok;
    if (data == 0 || count == maxSize) {
        unsigned long m = maxSize * 3 / 2 + 4;
        unsigned long lim = maxSize * 2;
        if (m > lim) m = lim;
        if (m < 4) m = 4;
        ok = SetMaxSize(m);
    } else {
        ok = true;
    }
    if (!ok) return -1;
    data[count] = v;
    SetSize(count + 1);
    return count - 1;
}

// ---- K3D_Sector_KDTree::DoSectoPreprocess ---------------------------------------------------------------

void K3D_Sector_KDTree::DoSectoPreprocess() {
    ReleaseSubSectors();
    if (bv) {
        bv->GetBox(&box);
        minv.x = box.c.x - box.h.x;
        minv.y = box.c.y - box.h.y;
        maxv.x = box.c.x + box.h.x;
        maxv.y = box.c.y + box.h.y;
        tree.min = minv;
        tree.max = maxv;
        UpdateSubSectorTable();
        objCounter = 10000000;
    }
}

// ---- K3D_Sector_KDTree::po_AddObjectInstance -------------------------------------------------------------

// NONMATCHING: 98.6% register numbering (target: this r31, manager r30, surface r29); logic verified
K3D_Object_Link_Surface* K3D_Sector_KDTree::po_AddObjectInstance(K3D_GraphicInstance* gi) {
    KdLeafPtrVec_ tmp;
    if (!bv) return 0;
    K3D_VisibilityManager* vm = lbl_8054E090;
    if (vm->freeList == 0) vm->AllocManyObjectLinkSurfaces(0x100);
    K3D_Object_Link_Surface* surf = vm->freeList;
    vm->freeList = *(K3D_Object_Link_Surface**)surf;
    MTH_tt_HVecBox b;
    if (gi->obj) {
        gi->obj->GetWorldBox(gi->mat28, &b);           // vtable slot 15 (+0x44)
        ConvertBox3DToMinMax2D(b, surf->min, surf->max);
    } else {
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&b.c, &gi->pos);
        surf->min.x = b.c.x;
        surf->min.y = b.c.y;
        surf->max = surf->min;
    }
    surf->inst = gi;
    tmp.SetSize(0);
    tree.AddToTree(tree.root, surf, &surf->min, &surf->max, tmp);
    if (tmp.count != 0) {
        for (unsigned long k = 0; k < tmp.count; k++) {
            K3D_Sector_KDTree_Leave* lref = tmp.data[k]->ref;
            lref->sub->inst.x_Find(gi);
            lref->sub->AddObjectInstance(gi);
        }
    } else {
        sub58->AddObjectInstance(gi);
    }
    objCounter++;
    return surf;
}

// ---- TOOkdtree::AddToTree (with the leaves output list) -----------------------------------------------

template <class T, class V, int N>
void TOOkdtree<T, V, N>::AddToTree(TOOkdNode* node, T* surf, const V* mn, const V* mx,
                                   TOOvector<TOOkdLeaf<T, N>*, unsigned long, 0>& leaves) {
    unsigned long w = node->w0;
    unsigned long axis = w & 3;
    if (axis == 3) {
        TOOkdLeaf<T, N>* leaf = (TOOkdLeaf<T, N>*)(w & ~3UL);
        leaf->vAddValue(surf);
        leaves.x_Add(leaf);
        return;
    }
    float split = *(float*)node;
    bool ltMax;
    bool gtMin = split > ((const float*)mn)[axis];
    ltMax = split < ((const float*)mx)[axis];
    TOOkdNode* c0;
    TOOkdNode* c1;
    ComputeChildPointers(node, &c0, &c1);
    if (gtMin) AddToTree(c0, surf, mn, mx, leaves);
    if (ltMax) AddToTree(c1, surf, mn, mx, leaves);
}
