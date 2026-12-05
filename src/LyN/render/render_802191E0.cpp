// K3D sector KD-tree (K3D_Sector_KDTree) and its TOOkdtree / TOOkdLeaf containers, 0x802191E0-0x8021AC70
// (packet D0093).
// K3D_Sector_KDTree (derives K3D_Sector, vptr at +0): +0x24 HVecBox sector bounds (filled by bv->vf04),
// +0x3C / +0x44 2D min/max of the sector, +0x4C TOOvector<K3D_Sector_KDTree_Leave> (sub-sector table),
// +0x58 whole-sector K3D_Sub_Sector*, +0x5C TOOkdtree (root node pointer at +0), +0x6C / +0x74 2D tree bounds,
// +0x35C object counter (set to 10000000 by DoSectoPreprocess, reset to 0 by OptimizeTree).
// TOOkdNode: first word = split float (inner node, low 2 bits = axis 0..2) or leaf pointer | 3.
// TOOkdLeafInfo (0x14): min (+0), max (+8), TOOkdLeaf* (+0x10).
// K3D_Sector_KDTree_Leave (0x14): sub-sector (+0), min (+4), max (+0xC).
// TOOkdLeaf (0xC): data (+0), count (ushort +4), max (ushort +6), K3D_Sector_KDTree_Leave* (+8).
// K3D_GraphicInstance +0x1C: list of {K3D_Sector*, K3D_Object_Link_Surface*, next} per sector.
// Not written: bTryToDivideLeafRecursively (0x8021A0C4), needs the TOOkdTreeCell pool and TOOkdBoundary sort.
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
extern "C" void* __ct__14K3D_Sub_SectorFv(void* self);                              // ctor, returns this
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void fn_8021A080(void* v, unsigned long n);                              // SetSize of TOOvector<P Surface, Us>

// Vector with a delete-flag destructor: storage comes from the K3D heap.
template <class T, class U, int N>
class TOOvector {
public:
    T* data;                      // +0
    U count;                      // +4
    U maxSize;                    // +8 (ushort containers: +6)
    TOOvector();
    ~TOOvector();
    bool SetMaxSize(unsigned long n);
    void SetSize(unsigned long n);
    long x_Add(const T& v);
    long x_Find(const T& v);
};

inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free (delete flag in dtors)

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
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09();
    virtual void vf10(K3D_FastOccluder* occ);              // slot 10: occluder add
    virtual void vf11();
    virtual void vf12(K3D_Sector* s, void* portal);        // slot 12: sector link add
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
    ~K3D_Sub_Sector();
    void AddObjectInstance(K3D_GraphicInstance* gi);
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
    TOOkdLeaf();
    void vAddValue(T* v);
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
    TOOkdNode* root;              // +0
    char pad04[0xC];
    ~TOOkdtree();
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
    char* obj4;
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
    MTH_tt_HVecBox box;                                                  // +0x24 sector bounds (from bv->vf04)
    MTH_tt_Vector2 minv;                                                 // +0x3C
    MTH_tt_Vector2 maxv;                                                 // +0x44
    TOOvector<K3D_Sector_KDTree_Leave, unsigned long, 0> leaves;         // +0x4C
    K3D_Sub_Sector* sub58;                                               // +0x58 whole-sector sub-sector
    TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4> tree;          // +0x5C
    MTH_tt_Vector2 treeMin;                                              // +0x6C
    MTH_tt_Vector2 treeMax;                                              // +0x74
    char pad7C[0x35C - 0x7C];
    unsigned long objCounter;                                            // +0x35C

    void ReleaseSubSectors();
    void UpdateSubSectorTable();
    void OptimizeTree();
    void DoSectoPreprocess();
    K3D_Object_Link_Surface* po_AddObjectInstance(K3D_GraphicInstance* gi);
    void ConvertBox3DToMinMax2D(MTH_tt_HVecBox& box, MTH_tt_Vector2& mn, MTH_tt_Vector2& mx);
};

typedef TOOkdLeaf<K3D_Object_Link_Surface, 4> KdLeaf_;
typedef TOOkdLeafInfo<K3D_Object_Link_Surface, MTH_tt_Vector2, 4> KdLeafInfo_;
typedef TOOvector<KdLeaf_*, unsigned long, 0> KdLeafPtrVec_;
typedef TOOvector<KdLeafInfo_, unsigned long, 0> KdLeafInfoVec_;
typedef TOOvector<K3D_Object_Link_Surface*, unsigned short, 0> SurfPtrVecS_;
typedef TOOvector<K3D_GraphicInstance*, unsigned long, 0> GraphicInstVec_;
typedef TOOvector<K3D_FastOccluder*, unsigned long, 0> OccVec_;
typedef TOOvector<K3D_Sector_Link, unsigned long, 0> LinkVec_;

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

// NONMATCHING: 91.0% register allocation of the leaf loop (the target keeps the leaf base pointer in another register)
void K3D_Sector_KDTree::UpdateSubSectorTable() {
    // the info vector is zeroed inline in the target (no constructor call): raw storage, typed view below
    struct InfoRaw { KdLeafInfo_* data; unsigned long count; unsigned long maxSize; } infoRaw;
    infoRaw.data = 0;
    infoRaw.count = 0;
    infoRaw.maxSize = 0;
    KdLeafInfoVec_* info = (KdLeafInfoVec_*)&infoRaw;
    unsigned long n = tree.uGetNodeLeafNb(tree.root);
    while (leaves.count < n) {
        if (leaves.data == 0 || leaves.count == leaves.maxSize) {
            unsigned long m = leaves.maxSize * 3 / 2 + 4;
            unsigned long lim = leaves.maxSize * 2;
            if (m > lim) m = lim;
            if (m < 4) m = 4;
            leaves.SetMaxSize(m);
        }
        leaves.SetSize(leaves.count + 1);
        unsigned long idx = leaves.count - 1;
        K3D_Sector_KDTree_Leave* base = leaves.data;
        K3D_Sub_Sector* s = (K3D_Sub_Sector*)fn_80076B78(0x2C);
        if (s) s = (K3D_Sub_Sector*)__ct__14K3D_Sub_SectorFv(s);
        base[idx].sub = s;
    }
    fn_80219644(info, 0);
    MTH_tt_Vector2 box[2];
    box[0] = treeMin;
    box[1] = treeMax;
    fn_80219684(&tree, info, tree.root, (const RawBox4*)box);
    for (unsigned long i = 0; i < info->count; i++) {
        leaves.data[i].min = info->data[i].min;
        leaves.data[i].max = info->data[i].max;
        info->data[i].leaf->ref = &leaves.data[i];
    }
    K3D_Sub_Sector* whole = (K3D_Sub_Sector*)fn_80076B78(0x2C);
    if (whole) whole = (K3D_Sub_Sector*)__ct__14K3D_Sub_SectorFv(whole);
    sub58 = whole;
    info->~TOOvector();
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
    unsigned long nb = uGetNodeLeafNb(b);
    return uGetNodeLeafNb(a) + nb;
}

// fn_80219644: SetSize of the TOOkdLeafInfo vector (unnamed in the target)
extern "C" void fn_80219644(KdLeafInfoVec_* v, unsigned long n) {
    if (n > v->maxSize) v->SetMaxSize(n);
    v->count = n;
}

// fn_80219684: collects the leaves under a node whose box is clipped at the split plane (recursive)
// NONMATCHING: 81.3% register allocation and the order of the two child box copies
extern "C" void fn_80219684(TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4>* tree, KdLeafInfoVec_* info,
                            TOOkdNode* node, const RawBox4* box) {
    unsigned long w = node->w0;
    unsigned long axis = w & 3;
    if (axis == 3) {
        KdLeaf_* leaf = (KdLeaf_*)(w & ~3UL);
        RawBox4 copy = *box;
        bool ok = true;
        if (info->data == 0 || info->count == info->maxSize) {
            unsigned long m = info->maxSize * 3 / 2 + 4;
            unsigned long lim = info->maxSize * 2;
            if (m > lim) m = lim;
            if (m < 4) m = 4;
            ok = info->SetMaxSize(m);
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
    float split = *(float*)node;
    RawBox4 b1 = *box;
    RawBox4 b2 = *box;
    b2.f[2 + axis] = split;                      // child a: max[axis] = split
    b1.f[axis] = split;                          // child b: min[axis] = split
    fn_80219684(tree, info, a, &b2);
    fn_80219684(tree, info, b, &b1);
}

// ---- K3D_Sector_KDTree::OptimizeTree ----------------------------------------------------------------------

// NONMATCHING: 56.9% the target inlines the vector dedupe/append/grow loops and the local vector zeroing; here they are calls
void K3D_Sector_KDTree::OptimizeTree() {
    GraphicInstVec_ insts;
    OccVec_ occs;
    LinkVec_ links;
    KdLeafPtrVec_ lf;
    objCounter = 0;
    // 1. gather the instances, occluders and links of every sub-sector (leaves, then the whole-sector one)
    for (unsigned long i = 0; i <= leaves.count; i++) {
        K3D_Sub_Sector* sub = (i < leaves.count) ? leaves.data[i].sub : sub58;
        for (unsigned long j = 0; j < sub->inst.count; j++) {
            K3D_GraphicInstance* gi = sub->inst.data[j];
            unsigned long k = 0;
            while (k < insts.count && insts.data[k] != gi) k++;
            if (k == insts.count) insts.x_Add(gi);
        }
        for (unsigned long j = 0; j < sub->occluders.count; j++) {
            K3D_FastOccluder* occ = sub->occluders.data[j];
            unsigned long k = 0;
            while (k < occs.count && occs.data[k] != occ) k++;
            if (k == occs.count) occs.x_Add(occ);
        }
        for (unsigned long j = 0; j < sub->links.count; j++) {
            K3D_Sector_Link lk = sub->links.data[j];
            unsigned long k = 0;
            while (k < links.count && !(links.data[k].sector == lk.sector && links.data[k].portal == lk.portal)) k++;
            if (k == links.count) links.x_Add(lk);
        }
    }
    // 2. release the sub-sectors and re-insert the surfaces of the instances into the tree
    ReleaseSubSectors();
    for (unsigned long i = 0; i < insts.count; i++) {
        GI_SectorEntry* e = insts.data[i]->list1C;
        K3D_Object_Link_Surface* surf = 0;
        for (; e; e = e->next) {
            if (e->sector == this) {
                surf = e->surf;
                break;
            }
        }
        tree.AddToTree(tree.root, surf, &surf->min, &surf->max);
    }
    tree.bTryToDivideLeafRecursively(tree.root, treeMin, treeMax);
    UpdateSubSectorTable();
    // 3. put every instance back into the sub-sectors its surface overlaps
    for (unsigned long i = 0; i < insts.count; i++) {
        K3D_GraphicInstance* gi = insts.data[i];
        GI_SectorEntry* e = gi->list1C;
        K3D_Object_Link_Surface* surf = 0;
        for (; e; e = e->next) {
            if (e->sector == this) {
                surf = e->surf;
                break;
            }
        }
        lf.SetSize(0);
        tree.ComputeAABBIntersectionNode(tree.root, lf, &surf->min, &surf->max);
        if (lf.count != 0) {
            for (unsigned long k = 0; k < lf.count; k++) {
                K3D_Sub_Sector* sub = lf.data[k]->ref->sub;
                sub->inst.x_Find(insts.data[i]);
                sub->AddObjectInstance(gi);
            }
        } else {
            sub58->AddObjectInstance(gi);
        }
    }
    // 4. re-add the occluders and sector links through the virtual interface
    for (unsigned long i = 0; i < occs.count; i++) {
        vf10(occs.data[i]);
    }
    for (unsigned long i = 0; i < links.count; i++) {
        vf12(links.data[i].sector, links.data[i].portal);
    }
}

// ---- TOOkdLeaf ctor/vAddValue and the kd-tree AddToTree -------------------------------------------------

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
    bool gtMin = split > ((const float*)mn)[axis];
    bool ltMax = split < ((const float*)mx)[axis];
    TOOkdNode* c0;
    TOOkdNode* c1;
    ComputeChildPointers(node, &c0, &c1);
    if (gtMin) AddToTree(c0, surf, mn, mx);
    if (ltMax) AddToTree(c1, surf, mn, mx);
}

template <class T, int N>
void TOOkdLeaf<T, N>::vAddValue(T* v) {
    bool ok = true;
    if (data == 0 || count == maxSize) {
        unsigned short m = (unsigned short)(maxSize * 3 / 2 + 4);
        if ((long)m > (long)(maxSize * 2)) m = (unsigned short)(maxSize * 2);
        if (m < 4) m = 4;
        ok = ((TOOvector<T*, unsigned short, 0>*)this)->SetMaxSize(m);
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

// ---- TOOvector<P kdLeaf> ctor/dtor/SetMaxSize (generic) ----------------------------------------------

template <class T, class U, int N>
TOOvector<T, U, N>::TOOvector() {
    data = 0;
    count = 0;
    maxSize = 0;
}

template <class T, class U, int N>
long TOOvector<T, U, N>::x_Add(const T& v) {
    bool ok = true;
    if (data == 0 || count == maxSize) {
        unsigned long m = maxSize * 3 / 2 + 4;
        unsigned long lim = maxSize * 2;
        if (m > lim) m = lim;
        if (m < 4) m = 4;
        ok = SetMaxSize(m);
    }
    if (!ok) return -1;
    data[count] = v;
    SetSize(count + 1);
    return count - 1;
}

template <class T, class U, int N>
long TOOvector<T, U, N>::x_Find(const T& v) {
    for (unsigned long i = 0; i < count; i++) {
        if (data[i] == v) return i;
    }
    return -1;
}

// ---- TOOkdtree::ComputeAABBIntersectionNode -------------------------------------------------------------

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
    bool gtMin = split > ((const float*)mn)[axis];
    bool ltMax = split < ((const float*)mx)[axis];
    TOOkdNode* c0;
    TOOkdNode* c1;
    ComputeChildPointers(node, &c0, &c1);
    if (gtMin) ComputeAABBIntersectionNode(c0, leaves, mn, mx);
    if (ltMax) ComputeAABBIntersectionNode(c1, leaves, mn, mx);
}

// ---- K3D_Sector_KDTree::DoSectoPreprocess ---------------------------------------------------------------

void K3D_Sector_KDTree::DoSectoPreprocess() {
    ReleaseSubSectors();
    if (bv) {
        bv->vf04(&box);
        minv.x = box.c.x - box.h.x;
        minv.y = box.c.y - box.h.y;
        maxv.x = box.c.x + box.h.x;
        maxv.y = box.c.y + box.h.y;
        treeMin = minv;
        treeMax = maxv;
        UpdateSubSectorTable();
        objCounter = 10000000;
    }
}

// ---- K3D_Sector_KDTree::po_AddObjectInstance -------------------------------------------------------------

// NONMATCHING: 98.3% register allocation in the object-box setup
K3D_Object_Link_Surface* K3D_Sector_KDTree::po_AddObjectInstance(K3D_GraphicInstance* gi) {
    KdLeafPtrVec_ tmp;
    if (!bv) return 0;
    K3D_VisibilityManager* vm = lbl_8054E090;
    if (vm->freeList == 0) vm->AllocManyObjectLinkSurfaces(0x100);
    K3D_Object_Link_Surface* surf = vm->freeList;
    vm->freeList = *(K3D_Object_Link_Surface**)surf;
    if (gi->obj4) {
        typedef void (*VfBox)(void* self, const void* in, void* out);
        void* vt = *(void**)(gi->obj4 + 4);
        VfBox f = (VfBox)(((void**)vt)[17]);
        MTH_tt_HVecBox src;
        f(gi->obj4, gi->mat28, &src);
        MTH_tt_HVecBox b = src;
        ConvertBox3DToMinMax2D(b, surf->min, surf->max);
    } else {
        MTH_tt_Vector3 p;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&p, &gi->pos);
        surf->min.x = p.x;
        surf->min.y = p.y;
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
        TOOkdLeaf<T, N>* p = leaf;
        leaves.x_Add(p);
        return;
    }
    float split = *(float*)node;
    bool gtMin = split > ((const float*)mn)[axis];
    bool ltMax = split < ((const float*)mx)[axis];
    TOOkdNode* c0;
    TOOkdNode* c1;
    ComputeChildPointers(node, &c0, &c1);
    if (gtMin) AddToTree(c0, surf, mn, mx, leaves);
    if (ltMax) AddToTree(c1, surf, mn, mx, leaves);
}
