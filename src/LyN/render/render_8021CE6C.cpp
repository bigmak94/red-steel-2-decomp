// K3D_Scene portal and occluder bookkeeping, 0x8021CE6C-0x8021D2A0 (packet D0141).
// K3D_Scene: +0x04 sectors (TOOvector: data +0x04, count +0x08, max +0x0C), +0x10 root sector,
// +0x14 portals (data +0x14, count +0x18, max +0x1C), +0x20 occluders (data +0x20, count +0x24, max +0x28),
// +0x2C BSP root, +0x30 meshes, +0x3C render list. Layouts are shared with render_8021C100.cpp.
// K3D_Portal (0x48 bytes): +0x02 byte flag (set by fn_8021D220), +0x08 sector A, +0x0C sector B,
// +0x10 MTH_tt_Plane (normal + d), constructed by __ct__10K3D_PortalFRC15K3D_Portal_Desc.
// K3D_Sector: +0x0A mask byte, +0x10 bounding volume (bv + 4 is its reference point).
#include "LyN/lyn.h"

struct K3D_Sector;
struct K3D_SectorBV;
struct BV_BoundingVolume;
struct K3D_Portal;
struct K3D_FastOccluder;
struct K3D_SectorBSP_Node;
extern char lbl_804A807C[0x480];
struct K3D_SectorMesh;
struct K3D_RenderList;
struct BV_GraphicRegion;
struct K3D_BSPTraverseContext;
struct K3D_SectorBSP_Node;
struct K3D_GraphicInstance;
struct K3D_geometric;
struct MTH_tt_TrMatrix;

struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };   // 16 bytes
float MTH_f32_PlaneDistFromPoint(const MTH_tt_Plane* p, const MTH_tt_Vector3* v);

struct K3D_Portal_Desc {
    char pad00[8];
    unsigned short sectorA;       // +0x08
    unsigned short sectorB;       // +0x0A
};

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern char lbl_8045F0C8[0x10];                  // K3D_Scene vtable
extern float lbl_8054F060;                       // 0.0f

extern "C" void fn_800403C4(void* heap, void* p);                                   // heap free
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void* __ct__10K3D_PortalFRC15K3D_Portal_Desc(void* self, const K3D_Portal_Desc* d);
extern "C" void __dt__10K3D_PortalFv(void* self, long flag);
extern "C" void __dt__16K3D_FastOccluderFv(void* self, long flag);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void fn_80216FC8(void* vec, unsigned long n);                            // FastOccluder vector: set count
extern "C" void fn_8021CFC0(void* vec, unsigned long n);                            // Portal vector: set count
void MEM_M_PushExt(unsigned long n);
void MEM_M_PopExt();
template <class T>
void BAS_Swap(T& a, T& b);

// Vector with a delete-flag destructor: storage comes from the K3D heap.
template <class T, class U, int N>
struct TOOvector {
    T* data;                      // +0
    U count;                      // +4
    U maxSize;                    // +8
    bool SetMaxSize(unsigned long n);
};

// Heap allocation as the engine does it: flags come from the heap header at +0x24.
inline void* K3D_Alloc(unsigned long size) {
    void* h = fn_80007368(lbl_804A807C);
    return fn_800400DC(lbl_804A807C, size, *(unsigned long*)((char*)h + 0x24));
}

// Virtual slots of the engine objects: slot i sits at vtable offset 8 + 4*i (two header words, no RTTI).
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
    virtual void s09(void*);                 // +0x2C
    virtual void s10(void*, void*);          // +0x30
};

struct K3D_Sector {
    void* vptr00;
    unsigned long stamp04;        // +0x04 (last BSP pass stamp)
    unsigned short index;         // +0x08
    unsigned char mask0A;         // +0x0A
    char pad0B[5];
    K3D_SectorBV* bv;            // +0x10
};

struct K3D_SectorBV {
    float f_GetDistFromPoint(const MTH_tt_Vector3& p);
    void GetDistFromBV(const BV_BoundingVolume* bv, const MTH_tt_TrMatrix& m, float& a, float& b);
};

struct K3D_Portal {
    char pad00[2];
    unsigned char b02;            // +0x02
    char pad03[5];
    K3D_Sector* sectorA;          // +0x08
    K3D_Sector* sectorB;          // +0x0C
    MTH_tt_Plane plane;           // +0x10
};

extern "C" void fn_8021C36C(TOOvector<K3D_SectorMesh*, unsigned long, 0>* v, unsigned long n);

struct K3D_GraphicInstance {
    char pad00[8];
    unsigned long flags8;         // +0x08 (0x4000 = queued in the scene's 2D list)
};

// Render list: the 2D instance queue is a TOOvector at +4.
struct K3D_RenderList {
    void* vptr00;
    TOOvector<K3D_GraphicInstance*, unsigned long, 0> pending04;   // +0x04
    void Remove(K3D_GraphicInstance* gi);
};

// BSP node: +0 nonzero = leaf (+4 sector count, +8 sector array); zero = inner node (+4 front, +8 back, +0xC plane).
struct K3D_SectorBSP_Node {
    unsigned long leaf00;
    union { unsigned long count; K3D_SectorBSP_Node* front; } u04;
    union { K3D_Sector** sectors; K3D_SectorBSP_Node* back; } u08;
    MTH_tt_Plane plane;           // +0x0C
};

struct K3D_Scene {
    void* vptr;                                                  // +0x00
    TOOvector<K3D_Sector*, unsigned long, 0> sectors;            // +0x04
    K3D_Sector* root;                                            // +0x10
    TOOvector<K3D_Portal*, unsigned long, 0> portals;            // +0x14
    TOOvector<K3D_FastOccluder*, unsigned long, 0> occluders;    // +0x20
    K3D_SectorBSP_Node* bsp;                                     // +0x2C
    TOOvector<K3D_SectorMesh*, unsigned long, 0> meshes;         // +0x30
    K3D_RenderList* list;                                        // +0x3C

    void RemoveOccluder(K3D_FastOccluder* occ);
    void UpdatePortalSectors(K3D_Portal* portal, const K3D_Portal_Desc& desc);
    unsigned short u16_AddPortal(const K3D_Portal_Desc& desc);
    void LinkPortalToSector(K3D_Sector* sector, K3D_Portal* portal);
    void RayCastSectorMesh(K3D_BSPTraverseContext& ctx, K3D_geometric* geo, MTH_tt_TrMatrix& mat, const MTH_tt_Vector3& pos);
    void TestSectorMeshHash_Point(K3D_BSPTraverseContext& ctx);
    void TestSectorMeshHash_BV(K3D_BSPTraverseContext& ctx);
    void ComputeSectorListEnd(K3D_BSPTraverseContext& ctx);
    void ComputeSectorListFromBV(unsigned char flag, const MTH_tt_TrMatrix* tm, const BV_BoundingVolume* bv,
                                 unsigned long cap, unsigned short* out, unsigned long& count);
    void DelSectorHashMesh(K3D_geometric* g);
    void UnregisterInstance2D(K3D_GraphicInstance* gi);
    void ComputeSectorListFromPoint(unsigned char flag, const MTH_tt_Vector3& pt, unsigned long cap, unsigned short* out,
                                    unsigned long& count);
};

// ---- K3D_Scene::RemoveOccluder (8021CE6C) -------------------------------------------------------------
void K3D_Scene::RemoveOccluder(K3D_FastOccluder* occ) {
    for (unsigned long i = 0; i < sectors.count; i++) {
        K3D_Sector* s = (K3D_Sector*)sectors.data[i];
        if (s != 0) {
            ((K3D_VObj*)s)->s09(occ);
        }
    }
    if (occluders.count != 0) {
        K3D_FastOccluder** last = occluders.data + (occluders.count - 1);
        for (K3D_FastOccluder** p = occluders.data; p <= last; p++) {
            if (*p == occ) {
                if (p < last) {
                    *p = *last;
                }
                fn_80216FC8(&occluders, occluders.count - 1);
                break;
            }
        }
    }
    __dt__16K3D_FastOccluderFv(occ, 1);
}

// ---- fn_8021CF54 (8021CF54): scene portal release -----------------------------------------------------
extern "C" void fn_8021CF54(K3D_Scene* scene) {
    for (unsigned long i = 0; i < scene->portals.count; i++) {
        K3D_Portal* p = scene->portals.data[i];
        if (p != 0) {
            __dt__10K3D_PortalFv(p, 1);
        }
    }
    fn_8021CFC0(&scene->portals, 0);
}

// ---- fn_8021CFC0 (8021CFC0): TOOvector<P10K3D_Portal>::SetSize-like helper ---------------------------
// Defined after its callers so that it is not inlined into them (the target calls it out of line).
extern "C" void fn_8021CFC0(void* vec, unsigned long n) {
    TOOvector<K3D_Portal*, unsigned long, 0>* v = (TOOvector<K3D_Portal*, unsigned long, 0>*)vec;
    if (n > v->maxSize) {
        v->SetMaxSize(n);
    }
    v->count = n;
}

// ---- K3D_Scene::UpdatePortalSectors (8021D000) --------------------------------------------------------
void K3D_Scene::UpdatePortalSectors(K3D_Portal* portal, const K3D_Portal_Desc& desc) {
    portal->sectorA = sectors.data[desc.sectorA];
    portal->sectorB = sectors.data[desc.sectorB];
    if (portal->sectorA != 0 && portal->sectorB != 0) {
        if (portal->sectorA->mask0A >= portal->sectorB->mask0A) {
            if (portal->sectorA->bv != 0) {
                if (MTH_f32_PlaneDistFromPoint(&portal->plane, (const MTH_tt_Vector3*)((char*)portal->sectorA->bv + 4)) < lbl_8054F060) {
                    BAS_Swap<K3D_Sector*>(portal->sectorA, portal->sectorB);
                }
            }
        } else {
            if (portal->sectorB->bv != 0) {
                if (MTH_f32_PlaneDistFromPoint(&portal->plane, (const MTH_tt_Vector3*)((char*)portal->sectorB->bv + 4)) > lbl_8054F060) {
                    BAS_Swap<K3D_Sector*>(portal->sectorA, portal->sectorB);
                }
            }
        }
        LinkPortalToSector(portal->sectorA, portal);
        LinkPortalToSector(portal->sectorB, portal);
    }
}

// ---- BAS_Swap<K3D_Sector*> (8021D100) -----------------------------------------------------------------
template <class T>
void BAS_Swap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

// ---- K3D_Scene::u16_AddPortal (8021D114) --------------------------------------------------------------
unsigned short K3D_Scene::u16_AddPortal(const K3D_Portal_Desc& desc) {
    unsigned short index = (unsigned short)portals.count;
    MEM_M_PushExt(1);
    void* p = K3D_Alloc(0x48);
    if (p != 0) {
        p = __ct__10K3D_PortalFRC15K3D_Portal_Desc(p, &desc);
    }
    K3D_Portal* portal = (K3D_Portal*)p;
    bool ok;
    if (portals.data == 0 || portals.count == portals.maxSize) {
        unsigned long m = portals.maxSize;
        unsigned long a = ((m * 3) >> 1) + 4;
        unsigned long b = m << 1;
        if (a > b) {
            a = b;
        }
        if (a < 4) {
            a = 4;
        }
        ok = portals.SetMaxSize(a);
    } else {
        ok = true;
    }
    if (ok) {
        portals.data[portals.count] = portal;
        fn_8021CFC0(&portals, portals.count + 1);
    }
    MEM_M_PopExt();
    UpdatePortalSectors(portal, desc);
    return index;
}

// ---- fn_8021D220 (8021D220): set the flag byte of a portal -------------------------------------------
extern "C" void fn_8021D220(K3D_Scene* scene, unsigned long index, unsigned long v) {
    scene->portals.data[(unsigned short)index]->b02 = (unsigned char)v;
}

// ---- K3D_Scene::LinkPortalToSector (8021D23C) ---------------------------------------------------------
void K3D_Scene::LinkPortalToSector(K3D_Sector* sector, K3D_Portal* portal) {
    K3D_Sector* other = (portal->sectorA == sector) ? portal->sectorB : portal->sectorA;
    ((K3D_VObj*)sector)->s10(other, portal);
}

// ---- K3D_Scene::RayCastSectorMesh (8021D268) ----------------------------------------------------------
// BSP traversal context (also used by the TraverseBSP / TestSectorMeshHash functions):
// +0x00 sector mask byte, +0x04 query pointer, +0x08 pointer, +0x10 list capacity, +0x14 sector-link list
// ({sector, extra} 8-byte entries), +0x18 list count, +0x1C pass stamp (sector +0x04 holds the last stamp).
struct K3D_SectorLink {
    K3D_Sector* sector;           // +0
    unsigned long extra;          // +4
};

struct K3D_BSPTraverseContext {
    unsigned char mask00;         // +0x00
    char pad01[3];
    void* p04;                    // +0x04
    void* p08;                    // +0x08
    unsigned long cap0C;          // +0x0C (capacity of the sector-index list)
    unsigned long cap10;          // +0x10 (capacity of the sector-link list)
    K3D_SectorLink* list14;       // +0x14
    unsigned long count18;        // +0x18
    unsigned long stamp1C;        // +0x1C
    unsigned short* list20;       // +0x20 (sector indices)
};

struct K3D_VisibilityManager {
    char pad00[0x1C];
    unsigned long stampA;         // +0x1C
};
extern K3D_VisibilityManager* lbl_8054E090;
extern char lbl_804C1470[0x50];                  // static link buffer for small lists (10 entries)
extern "C" void* fn_80040290(void* heap, unsigned long size);                       // heap alloc
extern "C" void fn_80040488(void* heap, void* p);                                   // heap free

struct INT_tt_RayCast {
    char pad00[0x24];
    float tmax24;                 // +0x24 (set to 10000 by RayCastSectorMesh)
    char pad28[0x30 - 0x28];
};

struct MTH_tt_TrMatrix;
struct K3D_geometric {
    int b_RayCast(MTH_tt_TrMatrix* m, MTH_tt_Vector3* origin, MTH_tt_Vector3* dir, INT_tt_RayCast* rc,
                  unsigned long* o1, unsigned long* o2, unsigned long* o3, unsigned long* o4,
                  unsigned long (*f1)(unsigned long), unsigned long (*f2)(unsigned long), unsigned long u, float t);
    unsigned long GMatID(unsigned long a, unsigned long b, unsigned long c);
};

struct K3D_SectorMesh {
    char pad00[0x90];
    K3D_geometric* geo;           // +0x90
};

// NONMATCHING: 90.8% logic matches; register allocation differs and the float argument is reloaded
void K3D_Scene::RayCastSectorMesh(K3D_BSPTraverseContext& ctx, K3D_geometric* geo, MTH_tt_TrMatrix& mat,
                                  const MTH_tt_Vector3& pos) {
    MTH_tt_Vector3 dir;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = -1.0f;
    INT_tt_RayCast rc;
    memset(&rc, 0, 0x30);
    rc.tmax24 = 10000.0f;
    unsigned long o1;
    unsigned long o2;
    unsigned long o3 = 0xFFFFFFFF;
    unsigned long o4 = 0xFFFFFFFF;
    if (geo->b_RayCast(&mat, (MTH_tt_Vector3*)&pos, &dir, &rc, &o1, &o2, &o3, &o4, 0, 0, 0, -1.0f) == 0) {
        return;
    }
    unsigned long matId = geo->GMatID(0, o1, o2) & 0xFFFF;
    K3D_Sector* sector = sectors.data[matId];
    if (matId != 0 && sector != 0 && sector->stamp04 != ctx.stamp1C && (ctx.mask00 & sector->mask0A) != 0) {
        if (ctx.count18 < ctx.cap10) {
            sector->stamp04 = ctx.stamp1C;
            ctx.list14[ctx.count18].sector = sector;
            ctx.list14[ctx.count18].extra = 0;
            ctx.count18++;
        }
    }
}

// ---- K3D_Scene::TestSectorMeshHash_Point (8021D3C4) ---------------------------------------------------
void K3D_Scene::TestSectorMeshHash_Point(K3D_BSPTraverseContext& ctx) {
    for (unsigned long i = 0; i < meshes.count; i++) {
        K3D_SectorMesh* m = (K3D_SectorMesh*)meshes.data[i];
        RayCastSectorMesh(ctx, m->geo, *(MTH_tt_TrMatrix*)m, *(const MTH_tt_Vector3*)ctx.p04);
    }
}

// ---- K3D_Scene::TestSectorMeshHash_BV (8021D42C) ------------------------------------------------------
// The query object (ctx +4) keeps its vtable pointer at +4 (slot 15 fills a box: centre, then half extents).
struct K3D_BSPQueryObj {
    char pad00[4];
    void** vt04;
};
typedef void (*K3D_BoxFn)(void* self, void* a, float* out);
typedef void (*K3D_SplitFn)(void* self, void* a, MTH_tt_Plane* p, float* o1, float* o2);

// NONMATCHING: 91.0% box sampling order matches; register allocation and frame size differ
void K3D_Scene::TestSectorMeshHash_BV(K3D_BSPTraverseContext& ctx) {
    float box[6];
    K3D_BSPQueryObj* q = (K3D_BSPQueryObj*)ctx.p04;
    ((K3D_BoxFn)q->vt04[17])(q, ctx.p08, box);
    for (unsigned long i = 0; i < meshes.count; i++) {
        K3D_SectorMesh* m = (K3D_SectorMesh*)meshes.data[i];
        K3D_geometric* geo = m->geo;
        RayCastSectorMesh(ctx, geo, *(MTH_tt_TrMatrix*)m, *(const MTH_tt_Vector3*)box);
        float pt[3];
        if (box[3] > 2.0f) {
            pt[0] = box[0] + box[3];
            pt[1] = box[1];
            pt[2] = box[2];
            RayCastSectorMesh(ctx, geo, *(MTH_tt_TrMatrix*)m, *(const MTH_tt_Vector3*)pt);
            pt[0] = box[0] - box[3];
            RayCastSectorMesh(ctx, geo, *(MTH_tt_TrMatrix*)m, *(const MTH_tt_Vector3*)pt);
        }
        if (box[4] > 2.0f) {
            pt[0] = box[0];
            pt[1] = box[1] + box[4];
            RayCastSectorMesh(ctx, geo, *(MTH_tt_TrMatrix*)m, *(const MTH_tt_Vector3*)pt);
            pt[1] = box[1] - box[4];
            RayCastSectorMesh(ctx, geo, *(MTH_tt_TrMatrix*)m, *(const MTH_tt_Vector3*)pt);
        }
    }
}

// ---- TraverseBSP_Point (8021D5A8) ---------------------------------------------------------------------
// NONMATCHING: 87.5% leaf-first layout matches; frame size and register allocation differ
void TraverseBSP_Point(const K3D_SectorBSP_Node* node, K3D_BSPTraverseContext& ctx) {
    if (node->leaf00 != 0) {
        unsigned long n = node->u04.count;
        for (unsigned long i = 0; i < n; i++) {
            K3D_Sector* s = node->u08.sectors[i];
            if (s->stamp04 != ctx.stamp1C && (s->mask0A & ctx.mask00) != 0) {
                s->stamp04 = ctx.stamp1C;
                if (s->bv->f_GetDistFromPoint(*(const MTH_tt_Vector3*)ctx.p04) < lbl_8054F060) {
                    if (ctx.count18 >= ctx.cap10) {
                        return;
                    }
                    ctx.list14[ctx.count18].sector = s;
                    ctx.list14[ctx.count18].extra = 1;
                    ctx.count18++;
                }
            }
        }
    } else {
        float d = MTH_f32_PlaneDistFromPoint(&node->plane, (const MTH_tt_Vector3*)ctx.p04);
        if (d >= lbl_8054F060) {
            TraverseBSP_Point(node->u04.front, ctx);
        } else {
            TraverseBSP_Point(node->u08.back, ctx);
        }
    }
}

// ---- TraverseBSP_BV (8021D6E8) ------------------------------------------------------------------------
// NONMATCHING: 90.1% leaf-first layout matches; the virtual split call shapes differ in registers
void TraverseBSP_BV(const K3D_SectorBSP_Node* node, K3D_BSPTraverseContext& ctx) {
    if (node->leaf00 != 0) {
        unsigned long n = node->u04.count;
        for (unsigned long i = 0; i < n; i++) {
            K3D_Sector* s = node->u08.sectors[i];
            if (s->stamp04 != ctx.stamp1C && (s->mask0A & ctx.mask00) != 0) {
                s->stamp04 = ctx.stamp1C;
                float d1;
                float d2;
                s->bv->GetDistFromBV((const BV_BoundingVolume*)ctx.p04, *(const MTH_tt_TrMatrix*)ctx.p08, d1, d2);
                if (d1 < lbl_8054F060) {
                    if (ctx.count18 >= ctx.cap10) {
                        return;
                    }
                    ctx.list14[ctx.count18].sector = s;
                    ctx.list14[ctx.count18].extra = (d2 <= lbl_8054F060) ? 1 : 0;
                    ctx.count18++;
                }
            }
        }
    } else {
        K3D_BSPQueryObj* q = (K3D_BSPQueryObj*)ctx.p04;
        float o1;
        float o2;
        ((K3D_SplitFn)q->vt04[7])(q, ctx.p08, (MTH_tt_Plane*)&node->plane, &o1, &o2);
        if (o1 > lbl_8054F060) {
            TraverseBSP_BV(node->u04.front, ctx);
        }
        if (o2 < lbl_8054F060) {
            TraverseBSP_BV(node->u08.back, ctx);
        }
    }
}

// ---- K3D_Scene::ComputeSectorListEnd (8021D864) -------------------------------------------------------
// NONMATCHING: 79.5% compaction loop matches; the target keeps the count in registers and is 8 bytes shorter
void K3D_Scene::ComputeSectorListEnd(K3D_BSPTraverseContext& ctx) {
    unsigned long n = ctx.count18;
    ctx.count18 = 0;
    for (unsigned long i = 0; i < n; i++) {
        K3D_SectorLink* e = &ctx.list14[i];
        K3D_Sector* s = e->sector;
        if (s->mask0A > 1) {
            if (e->extra != 0) {
                unsigned long cnt2 = ctx.count18;
                ctx.count18 = 0;
                unsigned char m = s->mask0A;
                for (unsigned long k = 0; k < cnt2; k++) {
                    unsigned short idx = ctx.list20[k];
                    K3D_Sector* s2 = sectors.data[idx];
                    if (s2->mask0A >= m) {
                        ctx.list20[ctx.count18] = idx;
                        ctx.count18++;
                    }
                }
            }
            if (ctx.count18 < ctx.cap0C) {
                ctx.list20[ctx.count18] = s->index;
                ctx.count18++;
            }
        } else if (s->mask0A == 1) {
            if (ctx.count18 < ctx.cap0C) {
                ctx.list20[ctx.count18] = s->index;
                ctx.count18++;
            }
        }
    }
}

// ---- ComputeSectorListFromBV (8021D978) ---------------------------------------------------------------
// NONMATCHING: 96.5% logic exact; the stamp is read in a different order by the register allocator
void K3D_Scene::ComputeSectorListFromBV(unsigned char flag, const MTH_tt_TrMatrix* tm, const BV_BoundingVolume* bv,
                                        unsigned long cap, unsigned short* out, unsigned long& count) {
    K3D_BSPTraverseContext ctx;
    lbl_8054E090->stampA++;
    ctx.mask00 = flag;
    ctx.p04 = (void*)bv;
    ctx.p08 = (void*)tm;
    ctx.cap0C = cap;
    ctx.cap10 = cap * 2;
    ctx.count18 = 0;
    if (cap > 10) {
        ctx.list14 = (K3D_SectorLink*)fn_80040290(lbl_804A807C, ctx.cap10 * 8);
    } else {
        ctx.list14 = (K3D_SectorLink*)lbl_804C1470;
    }
    ctx.stamp1C = lbl_8054E090->stampA;
    ctx.list20 = out;
    if (bsp != 0) {
        TraverseBSP_BV(bsp, ctx);
    }
    if (meshes.count != 0) {
        TestSectorMeshHash_BV(ctx);
    }
    ComputeSectorListEnd(ctx);
    count = ctx.count18;
    if (cap > 10) {
        fn_80040488(lbl_804A807C, ctx.list14);
    }
}

// ---- ComputeSectorListFromPoint (8021DA70) ------------------------------------------------------------
// NONMATCHING: 96.4% logic exact; register allocation differs
void K3D_Scene::ComputeSectorListFromPoint(unsigned char flag, const MTH_tt_Vector3& pt, unsigned long cap,
                                           unsigned short* out, unsigned long& count) {
    K3D_BSPTraverseContext ctx;
    lbl_8054E090->stampA++;
    ctx.mask00 = flag;
    ctx.p04 = (void*)&pt;
    ctx.cap0C = cap;
    ctx.cap10 = cap * 2;
    ctx.count18 = 0;
    if (cap > 10) {
        ctx.list14 = (K3D_SectorLink*)fn_80040290(lbl_804A807C, ctx.cap10 * 8);
    } else {
        ctx.list14 = (K3D_SectorLink*)lbl_804C1470;
    }
    ctx.stamp1C = lbl_8054E090->stampA;
    ctx.list20 = out;
    if (bsp != 0) {
        TraverseBSP_Point(bsp, ctx);
    }
    if (meshes.count != 0) {
        TestSectorMeshHash_Point(ctx);
    }
    ComputeSectorListEnd(ctx);
    count = ctx.count18;
    if (cap > 10) {
        fn_80040488(lbl_804A807C, ctx.list14);
    }
}

// ---- fn_8021DB64 (8021DB64): add a sector hash mesh (copy of the matrix block, geometry at +0x90) -------
extern "C" void fn_8021DB64(K3D_Scene* self, K3D_geometric* g, const MTH_tt_TrMatrix* m) {
    K3D_SectorMesh* mesh = (K3D_SectorMesh*)K3D_Alloc(0x94);
    mesh->geo = g;
    memcpy(mesh, m, 0x90);
    bool ok;
    if (self->meshes.data == 0 || self->meshes.count == self->meshes.maxSize) {
        unsigned long m2 = self->meshes.maxSize;
        unsigned long a = ((m2 * 3) >> 1) + 4;
        unsigned long b = m2 << 1;
        if (a > b) {
            a = b;
        }
        if (a < 4) {
            a = 4;
        }
        ok = self->meshes.SetMaxSize(a);
    } else {
        ok = true;
    }
    if (ok) {
        self->meshes.data[self->meshes.count] = mesh;
        fn_8021C36C(&self->meshes, self->meshes.count + 1);
    }
}

// ---- K3D_Scene::DelSectorHashMesh (8021DC48) ----------------------------------------------------------
// NONMATCHING: 97.4% logic exact; one extra load of the count in the target
void K3D_Scene::DelSectorHashMesh(K3D_geometric* g) {
    unsigned long i = 0;
    while (i < meshes.count) {
        K3D_SectorMesh* m = meshes.data[i];
        if (m->geo == g) {
            unsigned long last = meshes.count - 1;
            if (i != last) {
                memcpy(&meshes.data[i], &meshes.data[last], 4);
            }
            fn_8021C36C(&meshes, meshes.count - 1);
            fn_800403C4(lbl_804A807C, m);
        } else {
            i++;
        }
    }
}

// ---- fn_8021DCF0 (8021DCF0): queue an instance in the scene's 2D list (flag 0x4000) -------------------
// NONMATCHING: 95.6% logic exact; register allocation differs
extern "C" void fn_8021DCF0(K3D_Scene* self, K3D_GraphicInstance* gi) {
    if ((gi->flags8 & 0x4000) == 0) {
        K3D_RenderList* list = self->list;
        TOOvector<K3D_GraphicInstance*, unsigned long, 0>* v = &list->pending04;
        bool ok;
        if (v->data == 0 || v->count == v->maxSize) {
            unsigned long m = v->maxSize;
            unsigned long a = ((m * 3) >> 1) + 4;
            unsigned long b = m << 1;
            if (a > b) {
                a = b;
            }
            if (a < 4) {
                a = 4;
            }
            ok = v->SetMaxSize(a);
        } else {
            ok = true;
        }
        if (ok) {
            v->data[v->count] = gi;
            unsigned long n = v->count + 1;
            if (n > v->maxSize) {
                v->SetMaxSize(n);
            }
            v->count = n;
        }
        gi->flags8 |= 0x4000;
    }
}

// ---- K3D_Scene::UnregisterInstance2D (8021DDCC) -------------------------------------------------------
void K3D_Scene::UnregisterInstance2D(K3D_GraphicInstance* gi) {
    if ((gi->flags8 & 0x4000) != 0) {
        list->Remove(gi);
        gi->flags8 &= ~0x4000UL;
    }
}

// ---- fn_8021DE18 (8021DE18): latch the 0x200 x 0x200 display setup into the globals ---------------------
struct K3D_DispCfg {
    char pad00[8];
    short w08;                    // +0x08
    short w0A;                    // +0x0A
};
extern short lbl_8054E098;
extern short lbl_8054E09A;
extern float lbl_8054E09C;
extern float lbl_8054E0A0;
extern float lbl_8054E0A4;
extern float lbl_8054E0A8;
extern "C" float fn_800D65D8(float x);
extern "C" void GXSetCopyFilter(unsigned char a, const void* b, unsigned char c, const void* d);
extern "C" void GXSetTexCopyDst(unsigned short w, unsigned short h, unsigned long fmt, unsigned long mip);
extern "C" void GXSetTexCopySrc(unsigned short l, unsigned short t, unsigned short w, unsigned short h);
extern "C" void GXCopyTex(void* dst, unsigned long clear);
extern "C" void GXPixModeSync();
extern "C" void GXInvalidateTexAll();
extern "C" void* fn_8033E750(void* p);
void WGL_SetDither(unsigned char on);

// NONMATCHING: 88.9% logic exact; the target loads the second size before the first store
extern "C" int fn_8021DE18(K3D_Scene* self) {
    K3D_DispCfg* cfg = *(K3D_DispCfg**)((char*)self + 0x5C);
    short a = cfg->w08;
    lbl_8054E098 = a;
    short b = cfg->w0A;
    lbl_8054E09A = b;
    if (a == 0x200 && b == 0x200) {
        float fa = (float)a;
        lbl_8054E09C = fa;
        float fb = (float)b;
        lbl_8054E0A0 = fb;
        lbl_8054E0A4 = fn_800D65D8(fa);
        lbl_8054E0A8 = fn_800D65D8(lbl_8054E0A0);
        return 1;
    }
    return 0;
}

// ---- fn_8021E8E4 (8021E8E4): copy the framebuffer into the texture (GX copy setup) ----------------------
extern "C" void fn_8021E8E4(void* self) {
    GXSetCopyFilter(0, 0, 0, 0);
    GXSetTexCopyDst(lbl_8054E098, lbl_8054E09A, 6, 0);
    GXSetTexCopySrc(0, 0, lbl_8054E098, lbl_8054E09A);
    WGL_SetDither(0);
    void* t = *(void**)((char*)self + 0x20);
    t = *(void**)((char*)t + 0x48);
    t = *(void**)((char*)t + 4);
    GXCopyTex(fn_8033E750(t), 1);
    GXPixModeSync();
    GXInvalidateTexAll();
}

// Not attempted in this packet (GX render passes, 1296-1600 bytes each, heavy write-gather and texture setup):
// fn_8021DEB0, fn_8021E3C0, fn_8021E970.
