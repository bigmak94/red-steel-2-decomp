// K3D_Scene destructor, sector set-up and visibility registration, scene occluder helpers,
// 0x8021C100-0x8021CE6C (packet D0125). Layouts: K3D_Scene is the same object as in render_8021AC70.cpp:
// +0x04 sector vector (TOOvector: data +0x04, count +0x08, max +0x0C), +0x10 root sector, +0x14 portal vector,
// +0x20 occluder vector (data +0x20, count +0x24, max +0x28), +0x2C BSP root, +0x30 mesh vector, +0x3C render list.
// K3D_GraphicInstance: +0x08 flag word (bit 0x10000 = visible in this scene), +0x1C head of the link list
// (K3D_LinkNode {obj, data, next}). Sector: +0x08 index (ushort), +0x0A mask, +0x0C..+0x0F bytes, +0x10 bounds.
#include "LyN/lyn.h"

struct K3D_Sector;
struct K3D_SectorMesh;
struct K3D_Portal;
struct K3D_FastOccluder;
struct K3D_SectorBSP_Node;
struct K3D_Sector_Grid_Desc;
struct K3D_Sector_KDTree_Desc;
struct K3D_GraphicInstance;
struct K3D_RenderList;

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern char lbl_8045F0C8[0x10];                  // K3D_Scene vtable
extern float lbl_8054F060;                       // 0.0f

extern "C" void fn_800403C4(void* heap, void* p);                                   // heap free
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void* __ct__17K3D_Sector_SimpleFUs(void* self, unsigned short type);
extern "C" void* __ct__15K3D_Sector_GridFUsRC20K3D_Sector_Grid_Desc(void* self, unsigned short type, const K3D_Sector_Grid_Desc* d);
extern "C" void* __ct__17K3D_Sector_KDTreeFUsRC22K3D_Sector_KDTree_Desc(void* self, unsigned short type, const K3D_Sector_KDTree_Desc* d);
extern "C" void* __ct__16K3D_FastOccluderFRC21K3D_FastOccluder_Desc(void* self, const void* desc);
extern "C" void __dt__18K3D_SectorBSP_NodeFv(void* self, long flag);
extern "C" void __dt__16K3D_FastOccluderFv(void* self, long flag);
extern "C" void __dt__14K3D_RenderListFv(void* self, long flag);
extern "C" void Destroy__14K3D_RenderListFv(void* self);
extern "C" void fn_80216FC8(void* vec, unsigned long n);                            // TOOvector<P16K3D_FastOccluder>::SetSize
extern "C" void fn_8021CF54(void* scene);                                           // scene pre-release
void MEM_M_PushExt(unsigned long n);
void MEM_M_PopExt();

// Vector with a delete-flag destructor: storage comes from the K3D heap.
template <class T, class U, int N>
struct TOOvector {
    T* data;                      // +0
    U count;                      // +4
    U maxSize;                    // +8
    ~TOOvector();
    bool SetMaxSize(unsigned long n);
    long x_Add(const T& v);
};

inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free

// Heap allocation as the engine does it: flags come from the heap header at +0x24.
inline void* K3D_Alloc(unsigned long size) {
    void* h = fn_80007368(lbl_804A807C);
    return fn_800400DC(lbl_804A807C, size, *(unsigned long*)((char*)h + 0x24));
}

// Virtual slots of the engine objects: slot i sits at vtable offset 8 + 4*i (two header words, no RTTI).
// Method calls on this class compile to the same lwz r12 / lwz r12,off(r12) / bctrl sequence.
struct K3D_VObj {
    virtual void s00(long);                  // +0x08 (deleting destructor)
    virtual void s01();                      // +0x0C
    virtual void* s02(void*);                // +0x10
    virtual void s03(void*, void*);          // +0x14
    virtual void s04(void*, void*);          // +0x18
    virtual void s05();                      // +0x1C
    virtual void s06(void*, void*);          // +0x20
    virtual void s07();                      // +0x24
    virtual void s08(void*);                 // +0x28
    virtual void s09();                      // +0x2C
    virtual void s10(void*, unsigned long);  // +0x30
};

struct K3D_Sector {
    virtual ~K3D_Sector();        // slot 0 (deleting destructor, +0x08)
    char pad04[4];                // +0x04 (vptr at +0 is the first word of the vtable pointer)
    unsigned short index;         // +0x08
    unsigned char mask0A;         // +0x0A
    char pad0B;                   // +0x0B
    unsigned char bC;             // +0x0C
    unsigned char bD;             // +0x0D
    unsigned char bE;             // +0x0E
    unsigned char bF;             // +0x0F
    void* bv;                     // +0x10
    void SetSectorBV_OOBox(const MTH_tt_Matrix44& m, const MTH_tt_Vector3& a, const MTH_tt_Vector3& b);
    void SetSectorBV_AABox(const MTH_tt_Vector3& a, const MTH_tt_Vector3& b);
    void SetSectorBV_Convex(unsigned short n, const MTH_tt_Vector3* pts);
};

struct K3D_LinkNode {
    void* obj;                    // +0 (K3D_Sector* or a sector-like object)
    void* data;                   // +4
    K3D_LinkNode* next;           // +8
};

struct K3D_GraphicInstance {
    char pad00[4];
    char* obj4;                   // +4
    unsigned long flags8;         // +8 (0x10000 = visible in the scene)
    char pad0C[0x10];
    K3D_LinkNode* head;           // +0x1C
};

struct K3D_FastOccluder {
    char pad00[0x68];
    void** back;                  // +0x68
};

struct K3D_FastOccluder_Desc {
    char pad00[6];
    unsigned short count;         // +6
    unsigned short* idx;          // +8
};

struct K3D_VisibilityManager {
    char pad00[0x14];
    K3D_LinkNode* freeList;       // +0x14
    K3D_LinkNode* po_GetFreeObjLink();
    void AllocManyObjectLinks(unsigned short n);
    void ComputeSectorBSP(K3D_SectorBSP_Node*& root, unsigned long n, K3D_Sector** arr);
};
extern K3D_VisibilityManager* lbl_8054E090;

struct K3D_Scene {
    void* vptr;                                                  // +0x00
    TOOvector<K3D_Sector*, unsigned long, 0> sectors;            // +0x04
    K3D_Sector* root;                                            // +0x10
    TOOvector<K3D_Portal*, unsigned long, 0> portals;            // +0x14
    TOOvector<K3D_FastOccluder*, unsigned long, 0> occluders;    // +0x20
    K3D_SectorBSP_Node* bsp;                                     // +0x2C
    TOOvector<K3D_SectorMesh*, unsigned long, 0> meshes;         // +0x30
    K3D_RenderList* list;                                        // +0x3C

    ~K3D_Scene();
    void ReleaseSectors();
    void SetNbrSectors(unsigned long n);
    void SetSectorTypeSimple(unsigned long idx);
    void SetSectorTypeGrid(unsigned long idx, const K3D_Sector_Grid_Desc& d);
    void SetSectorTypeKDTree(unsigned long idx, const K3D_Sector_KDTree_Desc& d);
    void SetSectorVis(unsigned long idx, const unsigned long* arr, unsigned long n);
    void SetSectorMask(unsigned long idx, unsigned char v);
    void SetSectorOcclPerInst(unsigned long idx, unsigned long v);
    void SetSectorBVUsage(unsigned long idx, unsigned long a, unsigned long b);
    void SetSectorBV_OOBox(unsigned long idx, const MTH_tt_Matrix44& m, const MTH_tt_Vector3& a, const MTH_tt_Vector3& b);
    void SetSectorBV_AABox(unsigned long idx, const MTH_tt_Vector3& a, const MTH_tt_Vector3& b);
    void SetSectorBV_Convex(unsigned long idx, unsigned short n, const MTH_tt_Vector3* pts);
    void SetSectorInvisible(unsigned long idx, unsigned long v);
    void UpdateInstanceSorting(K3D_GraphicInstance* gi);
    void RegisterInstanceVisibility(K3D_GraphicInstance* gi, const unsigned short* ids, unsigned short n);
    void UpdateHierarchicalVisibility(K3D_GraphicInstance* gi);
    void DoSectoPreprocess();
    void ReleaseOccluders();
};

extern "C" void fn_8021C32C(TOOvector<K3D_Sector*, unsigned long, 0>* v, unsigned long n);
extern "C" void fn_8021C36C(TOOvector<K3D_SectorMesh*, unsigned long, 0>* v, unsigned long n);
extern "C" void fn_8021CD28(K3D_Scene* scene, const K3D_FastOccluder_Desc* desc, void** out);

// ---- K3D_Scene::~K3D_Scene (8021C100) -----------------------------------------------------------------
K3D_Scene::~K3D_Scene() {
    vptr = lbl_8045F0C8;
    ReleaseSectors();
    fn_8021CF54(this);
    ReleaseOccluders();
    Destroy__14K3D_RenderListFv(list);
    if (list != 0) {
        ((K3D_VObj*)list)->s00(1);
    }
}

// ---- K3D_RenderList_BackToFront::~K3D_RenderList_BackToFront (8021C1CC) -------------------------------
struct K3D_RenderList {
    virtual void vf04();                                      // slot 0x08 (destructor)
    ~K3D_RenderList();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};
// The real chain is BackToFront : Sorted : RenderList; Sorted's destructor is inlined (calls ~K3D_RenderList directly).
struct K3D_RenderList_Sorted : K3D_RenderList {
};
struct K3D_RenderList_BackToFront : K3D_RenderList_Sorted {
    ~K3D_RenderList_BackToFront();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};
K3D_RenderList_BackToFront::~K3D_RenderList_BackToFront() {
}

// ---- K3D_Scene::ReleaseSectors (8021C22C) -------------------------------------------------------------
void K3D_Scene::ReleaseSectors() {
    if (bsp != 0) {
        __dt__18K3D_SectorBSP_NodeFv(bsp, 1);
        bsp = 0;
    }
    for (unsigned long i = 0; i < sectors.count; i++) {
        K3D_Sector* s = sectors.data[i];
        if (s != 0) {
            ((K3D_VObj*)s)->s07();
            if (s != 0) {
                ((K3D_VObj*)s)->s00(1);
            }
        }
    }
    fn_8021C32C(&sectors, 0);
    root = 0;
    for (unsigned long i = 0; i < meshes.count; i++) {
        fn_800403C4(lbl_804A807C, meshes.data[i]);
    }
    fn_8021C36C(&meshes, 0);
}

// ---- TOOvector<P10K3D_Sector,Ul,0>::SetSize-like helper (8021C32C) ------------------------------------
extern "C" void fn_8021C32C(TOOvector<K3D_Sector*, unsigned long, 0>* v, unsigned long n) {
    if (n > v->maxSize) {
        v->SetMaxSize(n);
    }
    v->count = n;
}

// ---- TOOvector<P14K3D_SectorMesh,Ul,0>::SetSize-like helper (8021C36C) -------------------------------
extern "C" void fn_8021C36C(TOOvector<K3D_SectorMesh*, unsigned long, 0>* v, unsigned long n) {
    if (n > v->maxSize) {
        v->SetMaxSize(n);
    }
    v->count = n;
}

// ---- K3D_Scene::SetNbrSectors (8021C3AC) --------------------------------------------------------------
void K3D_Scene::SetNbrSectors(unsigned long n) {
    ReleaseSectors();
    fn_8021CF54(this);
    ReleaseOccluders();
    MEM_M_PushExt(1);
    void* p = K3D_Alloc(0x4C);
    if (p != 0) {
        p = __ct__17K3D_Sector_SimpleFUs(p, 0);
    }
    root = (K3D_Sector*)p;
    sectors.x_Add(root);
    for (unsigned long i = 1; i < n; i++) {
        K3D_Sector* z = 0;
        sectors.x_Add(z);
    }
    MEM_M_PopExt();
}

// ---- TOOvector<P10K3D_Sector,Ul,0>::x_Add (8021C460) --------------------------------------------------
// Grow policy: min(max*3/2+4, max*2), at least 4; returns the new index or -1 when SetMaxSize fails. Byte-exact.
template <>
long TOOvector<K3D_Sector*, unsigned long, 0>::x_Add(K3D_Sector* const& v) {
    bool ok;
    if (data == 0 || count == maxSize) {
        unsigned long a = ((maxSize * 3) >> 1) + 4;
        unsigned long b = maxSize << 1;
        if (a > b) {
            a = b;
        }
        if (a < 4) {
            a = 4;
        }
        ok = SetMaxSize(a);
    } else {
        ok = true;
    }
    if (!ok) {
        return -1;
    }
    data[count] = v;
    fn_8021C32C(this, count + 1);
    return (long)(count - 1);
}

// ---- K3D_Scene::SetSectorTypeSimple (8021C520) --------------------------------------------------------
void K3D_Scene::SetSectorTypeSimple(unsigned long idx) {
    K3D_Sector* old = sectors.data[idx];
    if (old != 0) {
        delete old;
    }
    MEM_M_PushExt(1);
    void* p = K3D_Alloc(0x4C);
    if (p != 0) {
        p = __ct__17K3D_Sector_SimpleFUs(p, (unsigned short)idx);
    }
    sectors.data[idx] = (K3D_Sector*)p;
    MEM_M_PopExt();
}

// ---- K3D_Scene::SetSectorTypeGrid (8021C5BC) ----------------------------------------------------------
void K3D_Scene::SetSectorTypeGrid(unsigned long idx, const K3D_Sector_Grid_Desc& d) {
    K3D_Sector* old = sectors.data[idx];
    if (old != 0) {
        delete old;
    }
    void* p = K3D_Alloc(0x7C);
    if (p != 0) {
        p = __ct__15K3D_Sector_GridFUsRC20K3D_Sector_Grid_Desc(p, (unsigned short)idx, &d);
    }
    sectors.data[idx] = (K3D_Sector*)p;
}

// ---- K3D_Scene::SetSectorTypeKDTree (8021C654) --------------------------------------------------------
void K3D_Scene::SetSectorTypeKDTree(unsigned long idx, const K3D_Sector_KDTree_Desc& d) {
    K3D_Sector* old = sectors.data[idx];
    if (old != 0) {
        delete old;
    }
    void* p = K3D_Alloc(0x360);
    if (p != 0) {
        p = __ct__17K3D_Sector_KDTreeFUsRC22K3D_Sector_KDTree_Desc(p, (unsigned short)idx, &d);
    }
    sectors.data[idx] = (K3D_Sector*)p;
}

// ---- K3D_Scene::SetSectorVis (8021C6EC) ---------------------------------------------------------------
void K3D_Scene::SetSectorVis(unsigned long idx, const unsigned long* arr, unsigned long n) {
    K3D_Sector* s = sectors.data[(unsigned short)idx];
    if (s == 0) {
        return;
    }
    for (unsigned long i = 0; i < n; i++) {
        unsigned short id = (unsigned short)arr[i];
        if (id != 0 && id != idx && id < sectors.count) {
            K3D_Sector* t = sectors.data[id];
            if (t != 0) {
                ((K3D_VObj*)s)->s10(t, 0);
            }
        }
    }
}

// ---- K3D_Scene::SetSectorMask (8021C7A4) --------------------------------------------------------------
void K3D_Scene::SetSectorMask(unsigned long idx, unsigned char v) {
    K3D_Sector* s = sectors.data[(unsigned short)idx];
    if (s != 0) {
        s->mask0A = v;
    }
}

// ---- K3D_Scene::SetSectorOcclPerInst (8021C7C4) ------------------------------------------------------
void K3D_Scene::SetSectorOcclPerInst(unsigned long idx, unsigned long v) {
    K3D_Sector* s = sectors.data[(unsigned short)idx];
    if (s != 0) {
        s->bC = (unsigned char)v;
    }
}

// ---- K3D_Scene::SetSectorBVUsage (8021C7E8) ----------------------------------------------------------
void K3D_Scene::SetSectorBVUsage(unsigned long idx, unsigned long a, unsigned long b) {
    K3D_Sector* s = sectors.data[(unsigned short)idx];
    if (s != 0) {
        s->bD = (unsigned char)a;
        s->bE = (unsigned char)b;
    }
}

// ---- K3D_Scene::SetSectorBV_OOBox (8021C814) ---------------------------------------------------------
void K3D_Scene::SetSectorBV_OOBox(unsigned long idx, const MTH_tt_Matrix44& m, const MTH_tt_Vector3& a, const MTH_tt_Vector3& b) {
    K3D_Sector* s = sectors.data[(unsigned short)idx];
    if (s != 0) {
        s->SetSectorBV_OOBox(m, a, b);
    }
}

// ---- K3D_Scene::SetSectorBV_AABox (8021C840) ---------------------------------------------------------
void K3D_Scene::SetSectorBV_AABox(unsigned long idx, const MTH_tt_Vector3& a, const MTH_tt_Vector3& b) {
    K3D_Sector* s = sectors.data[(unsigned short)idx];
    if (s != 0) {
        s->SetSectorBV_AABox(a, b);
    }
}

// ---- K3D_Scene::SetSectorBV_Convex (8021C868) --------------------------------------------------------
void K3D_Scene::SetSectorBV_Convex(unsigned long idx, unsigned short n, const MTH_tt_Vector3* pts) {
    K3D_Sector* s = sectors.data[(unsigned short)idx];
    if (s != 0) {
        s->SetSectorBV_Convex(n, pts);
    }
}

// ---- K3D_Scene::SetSectorInvisible (8021C890) --------------------------------------------------------
void K3D_Scene::SetSectorInvisible(unsigned long idx, unsigned long v) {
    K3D_Sector* s = sectors.data[(unsigned short)idx];
    if (s != 0) {
        *(unsigned char*)((char*)s + 0x0F) = (unsigned char)v;
    }
}

// ---- K3D_Scene::UpdateInstanceSorting (8021C8B4) -----------------------------------------------------
void K3D_Scene::UpdateInstanceSorting(K3D_GraphicInstance* gi) {
    for (K3D_LinkNode* node = gi->head; node != 0; node = node->next) {
        ((K3D_VObj*)node->obj)->s06(gi, node->data);
    }
}

// ---- K3D_Scene::RegisterInstanceVisibility (8021C90C) ------------------------------------------------
void K3D_Scene::RegisterInstanceVisibility(K3D_GraphicInstance* gi, const unsigned short* ids, unsigned short n) {
    K3D_LinkNode** pp = &gi->head;
    bool changed = false;
    K3D_LinkNode* node;
    while (n != 0 && (node = *pp) != 0) {
        K3D_Sector* obj = (K3D_Sector*)node->obj;
        if (obj->index != *ids) {
            break;
        }
        if (node->data != 0) {
            ((K3D_VObj*)obj)->s04(gi, node->data);
            changed = true;
        }
        pp = &node->next;
        n--;
        ids++;
    }
    node = *pp;
    while (node != 0) {
        ((K3D_VObj*)node->obj)->s03(gi, node->data);
        K3D_LinkNode* next = node->next;
        K3D_VisibilityManager* vis = lbl_8054E090;
        node->next = vis->freeList;
        vis->freeList = node;
        node = next;
    }
    *pp = 0;
        for (unsigned long i = 0; i < n; i++) {
        unsigned short idx = ids[i];
        if (idx < sectors.count) {
            K3D_Sector* t = sectors.data[idx];
            if (t != 0) {
                K3D_LinkNode* link = lbl_8054E090->po_GetFreeObjLink();
                link->data = ((K3D_VObj*)t)->s02(gi);
                link->obj = t;
                *pp = link;
                pp = &link->next;
            }
        }
    }
    if (n != 0 && gi->head == 0) {
        K3D_LinkNode* link = lbl_8054E090->po_GetFreeObjLink();
        link->data = ((K3D_VObj*)root)->s02(gi);
        link->obj = root;
        gi->head = link;
    }
    if (changed) {
        gi->flags8 |= 0x10000;
    } else {
        gi->flags8 &= ~0x10000UL;
    }
}

// ---- K3D_VisibilityManager::po_GetFreeObjLink (8021CAD4) ---------------------------------------------
K3D_LinkNode* K3D_VisibilityManager::po_GetFreeObjLink() {
    if (freeList == 0) {
        AllocManyObjectLinks(0x100);
    }
    K3D_LinkNode* node = freeList;
    freeList = node->next;
    node->next = 0;
    return node;
}

// ---- K3D_Scene::UpdateHierarchicalVisibility (8021CB24) ----------------------------------------------
void K3D_Scene::UpdateHierarchicalVisibility(K3D_GraphicInstance* gi) {
    for (K3D_LinkNode* node = gi->head; node != 0; node = node->next) {
        if (node->data != 0) {
            ((K3D_VObj*)node->obj)->s04(gi, node->data);
        }
    }
}

// ---- K3D_Scene::DoSectoPreprocess (8021CB84) ---------------------------------------------------------
void K3D_Scene::DoSectoPreprocess() {
    for (unsigned long i = 0; i < sectors.count; i++) {
        K3D_Sector* s = sectors.data[i];
        if (s != 0) {
            ((K3D_VObj*)s)->s01();
        }
    }
    if (bsp != 0) {
        __dt__18K3D_SectorBSP_NodeFv(bsp, 1);
        bsp = 0;
    }
    if (sectors.count > 1) {
        unsigned long m = sectors.count - 1;
        K3D_Sector** arr = (K3D_Sector**)K3D_Alloc(m * 4);
        unsigned long cnt = 0;
        for (unsigned long i = 0; i < m; i++) {
            K3D_Sector* s = sectors.data[i + 1];
            if (s != 0 && s->bv != 0 && s->bD == 0) {
                arr[cnt++] = s;
            }
        }
        if (cnt != 0) {
            lbl_8054E090->ComputeSectorBSP(bsp, cnt, arr);
        }
        fn_800403C4(lbl_804A807C, arr);
    }
}

// ---- K3D_Scene::ReleaseOccluders (8021CCBC) ----------------------------------------------------------
void K3D_Scene::ReleaseOccluders() {
    for (unsigned long i = 0; i < occluders.count; i++) {
        K3D_FastOccluder* o = (K3D_FastOccluder*)occluders.data[i];
        if (o != 0) {
            __dt__16K3D_FastOccluderFv(o, 1);
        }
    }
    fn_80216FC8(&occluders, 0);
}

// ---- fn_8021CD28 (8021CD28): new occluder from a desc, linked into the scene ------------------------
extern "C" void fn_8021CD28(K3D_Scene* scene, const K3D_FastOccluder_Desc* desc, void** out) {
    K3D_FastOccluder* occ = (K3D_FastOccluder*)K3D_Alloc(0x88);
    if (occ != 0) {
        occ = (K3D_FastOccluder*)__ct__16K3D_FastOccluderFRC21K3D_FastOccluder_Desc(occ, desc);
    }
    bool ok;
    if (scene->occluders.data == 0 || scene->occluders.count == scene->occluders.maxSize) {
        unsigned long m = scene->occluders.maxSize;
        unsigned long a = ((m * 3) >> 1) + 4;
        unsigned long b = m << 1;
        if (a > b) {
            a = b;
        }
        if (a < 4) {
            a = 4;
        }
        ok = scene->occluders.SetMaxSize(a);
    } else {
        ok = true;
    }
    if (ok) {
        scene->occluders.data[scene->occluders.count] = occ;
        fn_80216FC8(&scene->occluders, scene->occluders.count + 1);
    }
    for (unsigned short i = 0; i < desc->count; i++) {
        K3D_Sector* s = scene->sectors.data[desc->idx[i]];
        if (s != 0) {
            ((K3D_VObj*)s)->s08(occ);
        }
    }
    *(void***)((char*)occ + 0x68) = out;
    *out = occ;
}
