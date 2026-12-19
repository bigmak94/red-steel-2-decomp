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

// NONMATCHING: 98.0% logic exact; the ctx pointer and the shared zero swap r30/r31
// Ray straight down (0, 0, -1) from pos; the hit triangle's material id is the sector index. The last (float)
// argument of b_RayCast is an uninitialised local in the original (no load of f1 before the call).
void K3D_Scene::RayCastSectorMesh(K3D_BSPTraverseContext& ctx, K3D_geometric* geo, MTH_tt_TrMatrix& mat,
                                  const MTH_tt_Vector3& pos) {
    MTH_tt_Vector3 dir;
    register float* d = (float*)&dir;
    register float z = 0.0f;
    register float m1 = -1.0f;
    float t;                      // never initialised: the target passes whatever f1 holds
    dir.z = m1;
    asm {
        ps_merge00 z, z, z
        psq_st z, 0(d), 0, 0
    }
    INT_tt_RayCast rc;
    memset(&rc, 0, 0x30);
    rc.tmax24 = 10000.0f;
    unsigned long o1;
    unsigned long o2;
    unsigned long o3;
    unsigned long o4;
    o4 = 0xFFFFFFFF;
    o3 = 0xFFFFFFFF;
    if (geo->b_RayCast(&mat, (MTH_tt_Vector3*)&pos, (MTH_tt_Vector3*)d, &rc, &o1, &o2, &o3, &o4, 0, 0, 0, t) == 0) {
        return;
    }
    unsigned long matId = geo->GMatID(0, o1, o2) & 0xFFFF;
    K3D_Sector* sector = sectors.data[matId];
    unsigned long stamp;
    if (matId != 0 && sector != 0 && sector->stamp04 != (stamp = ctx.stamp1C) && (sector->mask0A & ctx.mask00) != 0) {
        if (ctx.count18 < ctx.cap10) {
            sector->stamp04 = stamp;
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
struct K3D_QBase {
    long x00;
};
// Query bounding volume: vptr at +4 (behind one word of base data); slot 5 = split by plane, slot 15 = box.
struct K3D_BSPQuery : K3D_QBase {
    virtual void q00();
    virtual void q01();
    virtual void q02();
    virtual void q03();
    virtual void q04();
    virtual void SplitByPlane(void* m, MTH_tt_Plane* p, float* front, float* back);   // +0x1C
    virtual void q06();
    virtual void q07();
    virtual void q08();
    virtual void q09();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void GetBox(void* m, float* out);                                         // +0x44
};

void K3D_Scene::TestSectorMeshHash_BV(K3D_BSPTraverseContext& ctx) {
    float box[6];
    ((K3D_BSPQuery*)ctx.p04)->GetBox(ctx.p08, box);
    for (unsigned long i = 0; i < meshes.count; i++) {
        K3D_geometric* geo;
        K3D_SectorMesh* m = (K3D_SectorMesh*)meshes.data[i];
        geo = m->geo;
        RayCastSectorMesh(ctx, geo, *(MTH_tt_TrMatrix*)m, *(const MTH_tt_Vector3*)box);
        float pt[3];
        if (box[3] > 2.0f) {
            pt[1] = box[1];
            pt[2] = box[2];
            pt[0] = box[0] + box[3];
            RayCastSectorMesh(ctx, geo, *(MTH_tt_TrMatrix*)m, *(const MTH_tt_Vector3*)pt);
            pt[0] = box[0] - box[3];
            RayCastSectorMesh(ctx, geo, *(MTH_tt_TrMatrix*)m, *(const MTH_tt_Vector3*)pt);
        }
        if (box[4] > 2.0f) {
            pt[0] = box[0];
            pt[2] = box[2];
            pt[1] = box[1] + box[4];
            RayCastSectorMesh(ctx, geo, *(MTH_tt_TrMatrix*)m, *(const MTH_tt_Vector3*)pt);
            pt[1] = box[1] - box[4];
            RayCastSectorMesh(ctx, geo, *(MTH_tt_TrMatrix*)m, *(const MTH_tt_Vector3*)pt);
        }
    }
}

// ---- TraverseBSP_Point (8021D5A8) ---------------------------------------------------------------------
// NONMATCHING: 97.5% logic exact; the leaf loop constant and count registers are swapped
void TraverseBSP_Point(const K3D_SectorBSP_Node* node, K3D_BSPTraverseContext& ctx) {
    if (node->leaf00 != 0) {
        unsigned long i;
        unsigned long n = node->u04.count;
        float thr = lbl_8054F060;
        for (i = 0; i < n; i++) {
            K3D_Sector* s = node->u08.sectors[i];
            if (s->stamp04 != ctx.stamp1C && (s->mask0A & ctx.mask00) != 0) {
                s->stamp04 = ctx.stamp1C;
                if (s->bv->f_GetDistFromPoint(*(const MTH_tt_Vector3*)ctx.p04) < thr) {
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
        } else if (d < lbl_8054F060) {
            TraverseBSP_Point(node->u08.back, ctx);
        }
    }
}

// ---- TraverseBSP_BV (8021D6E8) ------------------------------------------------------------------------
// NONMATCHING: 97.9% logic exact; lbl_8054F060 is loaded into f31 one slot earlier than in the target
// GetDistFromBV fills (o1, o2): the sector is listed when o2 < 0 and flagged fully inside when o1 <= 0.
void TraverseBSP_BV(const K3D_SectorBSP_Node* node, K3D_BSPTraverseContext& ctx) {
    float o1;
    float o2;
    if (node->leaf00 != 0) {
        unsigned long i;
        unsigned long n = node->u04.count;
        float thr = lbl_8054F060;
        for (i = 0; i < n; i++) {
            K3D_Sector* s = node->u08.sectors[i];
            if (s->stamp04 != ctx.stamp1C && (s->mask0A & ctx.mask00) != 0) {
                s->stamp04 = ctx.stamp1C;
                s->bv->GetDistFromBV((const BV_BoundingVolume*)ctx.p04, *(const MTH_tt_TrMatrix*)ctx.p08, o1, o2);
                if (o2 < thr) {
                    if (ctx.count18 >= ctx.cap10) {
                        return;
                    }
                    ctx.list14[ctx.count18].sector = s;
                    ctx.list14[ctx.count18].extra = (o1 <= thr) ? 1 : 0;
                    ctx.count18++;
                }
            }
        }
    } else {
        ((K3D_BSPQuery*)ctx.p04)->SplitByPlane(ctx.p08, (MTH_tt_Plane*)&node->plane, &o1, &o2);
        if (o1 > lbl_8054F060) {
            TraverseBSP_BV(node->u04.front, ctx);
        }
        if (o2 < lbl_8054F060) {
            TraverseBSP_BV(node->u08.back, ctx);
        }
    }
}

// ---- K3D_Scene::ComputeSectorListEnd (8021D864) -------------------------------------------------------
// The level starts at 1 and is raised to the mask of each sector whose link has extra != 0; the list is then
// filtered to the sectors at or above that level.
void K3D_Scene::ComputeSectorListEnd(K3D_BSPTraverseContext& ctx) {
    unsigned long i = 0;
    unsigned long n = ctx.count18;
    unsigned char level = 1;
    ctx.count18 = 0;
    for (i = 0; i < n; i++) {
        K3D_Sector* s = ctx.list14[i].sector;
        if (s->mask0A > level) {
            if (ctx.list14[i].extra != 0) {
                unsigned long cnt2 = ctx.count18;
                ctx.count18 = 0;
                level = s->mask0A;
                for (unsigned long k = 0; k < cnt2; k++) {
                    if (sectors.data[ctx.list20[k]]->mask0A >= level) {
                        ctx.list20[ctx.count18++] = ctx.list20[k];
                    }
                }
            }
            if (ctx.count18 < ctx.cap0C) {
                ctx.list20[ctx.count18++] = s->index;
            }
        } else if (s->mask0A == level) {
            if (ctx.count18 < ctx.cap0C) {
                ctx.list20[ctx.count18++] = s->index;
            }
        }
    }
}

// ---- ComputeSectorListFromBV (8021D978) ---------------------------------------------------------------
void K3D_Scene::ComputeSectorListFromBV(unsigned char flag, const MTH_tt_TrMatrix* tm, const BV_BoundingVolume* bv,
                                        unsigned long cap, unsigned short* out, unsigned long& count) {
    K3D_BSPTraverseContext ctx;
    lbl_8054E090->stampA++;
    ctx.count18 = 0;
    ctx.mask00 = flag;
    ctx.p04 = (void*)bv;
    ctx.p08 = (void*)tm;
    ctx.cap0C = cap;
    ctx.cap10 = cap * 2;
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
void K3D_Scene::ComputeSectorListFromPoint(unsigned char flag, const MTH_tt_Vector3& pt, unsigned long cap,
                                           unsigned short* out, unsigned long& count) {
    K3D_BSPTraverseContext ctx;
    lbl_8054E090->stampA++;
    ctx.count18 = 0;
    ctx.mask00 = flag;
    ctx.p04 = (void*)&pt;
    ctx.cap0C = cap;
    ctx.cap10 = cap * 2;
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
extern "C" void fn_8021DCF0(K3D_Scene* self, K3D_GraphicInstance* gi) {
    if ((gi->flags8 & 0x4000) == 0) {
        K3D_RenderList* list = self->list;
        bool ok;
        if (list->pending04.data == 0 || list->pending04.count == list->pending04.maxSize) {
            unsigned long m = list->pending04.maxSize;
            unsigned long a = ((m * 3) >> 1) + 4;
            unsigned long b = m << 1;
            if (a > b) {
                a = b;
            }
            if (a < 4) {
                a = 4;
            }
            ok = list->pending04.SetMaxSize(a);
        } else {
            ok = true;
        }
        if (ok) {
            list->pending04.data[list->pending04.count] = gi;
            unsigned long n = list->pending04.count + 1;
            if (n > list->pending04.maxSize) {
                list->pending04.SetMaxSize(n);
            }
            list->pending04.count = n;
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

extern "C" int fn_8021DE18(K3D_Scene* self) {
    K3D_DispCfg* cfg = *(K3D_DispCfg**)((char*)self + 0x5C);
    short a = cfg->w08;
    lbl_8054E098 = a;
    short b = cfg->w0A;
    lbl_8054E09A = b;
    if (a != 0x200 || b != 0x200) {
        return 0;
    }
    float fa = (float)a;
    lbl_8054E09C = fa;
    float fb = (float)b;
    lbl_8054E0A0 = fb;
    lbl_8054E0A4 = fn_800D65D8(fa);
    lbl_8054E0A8 = fn_800D65D8(lbl_8054E0A0);
    return 1;
}

// ---- fn_8021DEB0 (8021DEB0): full-screen textured quad pass (GX state setup + one quad) ----------------------
// Shared GX state block at lbl_8054E1C8 (+0x34 scratch block of 0x50 bytes, +0xA9 flag, +0xAC/+0x1B8 matrix/tex
// dirty words, +0x1D0..+0x1E4 fog state: word flag, 4-byte colour, 4 floats).
struct R4_GXState {
    long w00;                             // +0x00
    char pad04[0xA9 - 4];
    unsigned char b_A9;                   // +0xA9
    char padAA[0xAC - 0xAA];
    long wAC;                             // +0xAC
    long wB0;                             // +0xB0
    char padB4[0xF0 - 0xB4];
    long wF0;                             // +0xF0
    char padF4[0x1B8 - 0xF4];
    long w1B8;                            // +0x1B8
    char pad1BC[0x1D0 - 0x1BC];
    long w1D0;                            // +0x1D0
    unsigned char c1D4[4];                // +0x1D4 (colour, copied byte by byte)
    float f1D8;
    float f1DC;
    float f1E0;
    float f1E4;
};
extern R4_GXState* lbl_8054E1C8;
extern short lbl_8054E098;
extern short lbl_8054E09A;
extern float lbl_8054F060;
extern float lbl_8054F260;
extern float lbl_8054F8FC;
extern float lbl_8054F080;
extern float lbl_8054F078;
extern "C" void fn_8033FE50(long type, unsigned long* col, float a, float b, float c, float d);
extern "C" void GXSetFogRangeAdj(long a, long b, long c);
extern "C" void C_MTXOrtho(float* m, float t, float b, float l, float r, float n, float f);
extern "C" void GXSetProjection(float* m, long type);
extern "C" void GXSetScissor(long x, long y, short w, short h);
extern "C" void GXSetViewport(float x, float y, float w, float h, float zmin, float zmax);
extern "C" void PSMTXIdentity(float* m);
extern "C" void GXLoadPosMtxImm(float* m, long id);
extern "C" void GXSetCurrentMtx(long id);
enum _GXBlendMode { _GX_BM_NONE_ = 0 };
enum _GXBlendFactor { _GX_BF_NONE_ = 0 };
enum _GXLogicOp { _GX_LO_NONE_ = 0 };
enum _GXAttr { _GX_ATTR_NONE_ = 0 };
enum _GXAttrType { _GX_ATTR_TYPE_NONE_ = 0 };
void WGL_SetBlendMode(_GXBlendMode a, _GXBlendFactor b, _GXBlendFactor c, _GXLogicOp d);
void WGL_SetColorUpdate(unsigned char on);
void WGL_SetVtxDesc(_GXAttr a, _GXAttrType t);
void WGL_SetNumChans(unsigned char n);
extern "C" void fn_8020B190(long a, long b, long c, long d, long e);
extern "C" void fn_8020B248(long a);
extern "C" void fn_8020A740(long a, long b, long c);
extern "C" void fn_8033D240(long a);
extern "C" void fn_8033C280(long a, void* st);
extern "C" void fn_8021814C(long a);
extern "C" void fn_8033FCC0(long a, long b, long c, long d);
extern "C" void fn_8033F820(long a, long b, long c, long d, long e);
extern "C" void fn_8033F860(long a, long b, long c, long d, long e);
extern "C" void fn_8033F8A0(long a, long b, long c, long d, long e, long f);
extern "C" void fn_8033F900(long a, long b, long c, long d, long e, long f);
extern "C" void GXSetTexCoordGen2(long a, long b, long c, long d, long e, long f);
extern "C" void GXSetVtxAttrFmt(long vtxfmt, long attr, long cnt, long type, long frac);
extern "C" void GXClearVtxDesc();
extern "C" void GXBegin(long prim, long fmt, long n);
extern "C" void GXGetTexObjLODAll(void* obj, long* minF, long* magF, float* minLod, float* maxLod, float* bias,
                                  unsigned char* biasClamp, unsigned char* doEdge, long* maxAniso);
extern "C" void GXInitTexObjLOD(void* obj, long minF, long magF, float minLod, float maxLod, float bias,
                                long biasClamp, long doEdge, long maxAniso);
extern "C" void GXLoadTexObj(void* obj, long id);

// NONMATCHING: 97.0% logic exact; the target keeps a 'x != x' test on the colour word and different register allocation
extern "C" void fn_8021DEB0(void* arg0, void* arg1) {
    float sp78[16];
    float sp38[16];
    long sp30;
    long sp2C;
    float sp28;
    float sp24;
    float sp20;
    long sp1C;
    unsigned long sp18;
    unsigned long sp14;
    unsigned char sp11;
    unsigned char sp10;
    void* texobj = 0;
    R4_GXState* st = lbl_8054E1C8;
    sp14 = *(unsigned long*)st->c1D4;
    if (st->w1D0 != 0 || st->f1D8 != lbl_8054F060 || st->f1DC != lbl_8054F060 || st->f1E0 != lbl_8054F060 ||
        st->f1E4 != lbl_8054F060 || sp14 != sp14 || st->w00 != 0) {
        sp18 = sp14;
        fn_8033FE50(0, &sp18, lbl_8054F060, lbl_8054F060, lbl_8054F060, lbl_8054F060);
        st->w1D0 = 0;
        float zero = lbl_8054F060;
        st->f1D8 = zero;
        st->f1DC = zero;
        st->f1E0 = zero;
        st->f1E4 = zero;
        unsigned char* src = (unsigned char*)&sp14;
        st->c1D4[0] = src[0];
        st->c1D4[1] = src[1];
        st->c1D4[2] = src[2];
        st->c1D4[3] = src[3];
    }
    GXSetFogRangeAdj(0, 0, 0);
    C_MTXOrtho(sp78, lbl_8054F080, lbl_8054F078, lbl_8054F080, lbl_8054F078, lbl_8054F260, lbl_8054F8FC);
    GXSetProjection(sp78, 1);
    GXSetScissor(0, 0, lbl_8054E098, lbl_8054E09A);
    float vh = (float)lbl_8054E09A;
    float vw = (float)lbl_8054E098;
    GXSetViewport(lbl_8054F060, lbl_8054F060, vw, vh, lbl_8054F060, lbl_8054F078);
    PSMTXIdentity(sp38);
    GXLoadPosMtxImm(sp38, 0);
    st = lbl_8054E1C8;
    if (st->w1B8 != 0 || st->w00 != 0) {
        GXSetCurrentMtx(0);
        st->w1B8 = 0;
    }
    WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)4, (_GXBlendFactor)5, (_GXLogicOp)0);
    fn_8020B190(7, 0, 1, 7, 0);
    WGL_SetColorUpdate(1);
    st = lbl_8054E1C8;
    if (st->wAC != 0 || st->w00 != 0) {
        st->wAC = 0;
        fn_8033D240(0);
    }
    fn_8020A740(0, 7, 1);
    fn_8020B248(0);
    WGL_SetDither(0);
    GXSetCopyFilter(0, 0, 0, 0);
    WGL_SetNumChans(0);
    if (arg1 != 0) {
        texobj = arg1;
        GXGetTexObjLODAll(arg1, &sp30, &sp2C, &sp28, &sp24, &sp20, &sp11, &sp10, &sp1C);
        GXInitTexObjLOD(arg1, 0, 0, lbl_8054F060, lbl_8054F060, lbl_8054F060, 0, 0, 0);
        GXLoadTexObj(arg1, 0);
    } else {
        char* a20 = *(char**)((char*)arg0 + 0x20);
        char* a48 = *(char**)(a20 + 0x48);
        if (a48 != 0 && *(long*)(a48 + 4) != 0) {
            texobj = *(void* volatile*)(a48 + 4);
            GXGetTexObjLODAll(texobj, &sp30, &sp2C, &sp28, &sp24, &sp20, &sp11, &sp10, &sp1C);
            GXInitTexObjLOD(texobj, 0, 0, lbl_8054F060, lbl_8054F060, lbl_8054F060, 0, 0, 0);
            GXLoadTexObj(texobj, 0);
        }
    }
    st = lbl_8054E1C8;
    st->b_A9 = 1;
    fn_8033C280(1, st);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    fn_8021814C(1);
    fn_8033FCC0(0, 0, 0, 0xFF);
    fn_8033F820(0, 0xF, 0xF, 0xF, 8);
    fn_8033F860(0, 7, 7, 7, 4);
    fn_8033F8A0(0, 0, 0, 0, 0, 0);
    fn_8033F900(0, 0, 0, 0, 0, 0);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 3, 0);
    memset((char*)lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((_GXAttr)9, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)1);
    GXBegin(0x80, 0, 4);
    *(volatile short*)0xCC008000 = -1;
    *(volatile short*)0xCC008000 = -1;
    *(volatile short*)0xCC008000 = -2;
    *(volatile short*)0xCC008000 = 0;
    *(volatile short*)0xCC008000 = 0;
    *(volatile short*)0xCC008000 = 1;
    *(volatile short*)0xCC008000 = -1;
    *(volatile short*)0xCC008000 = -2;
    *(volatile short*)0xCC008000 = 1;
    *(volatile short*)0xCC008000 = 0;
    *(volatile short*)0xCC008000 = 1;
    *(volatile short*)0xCC008000 = 1;
    *(volatile short*)0xCC008000 = -2;
    *(volatile short*)0xCC008000 = 1;
    *(volatile short*)0xCC008000 = 1;
    *(volatile short*)0xCC008000 = -1;
    *(volatile short*)0xCC008000 = 1;
    *(volatile short*)0xCC008000 = -2;
    *(volatile short*)0xCC008000 = 0;
    *(volatile short*)0xCC008000 = 1;
    if (texobj != 0) {
        GXInitTexObjLOD(texobj, sp30, sp2C, sp28, sp24, sp20, sp11, sp10, sp1C);
    }
}

// ---- fn_8021E3C0 (8021E3C0): second GX pass (textured quad with TEV konst colour) -------------------------
struct K3D_TexDesc {
    char pad00[8];
    unsigned short w08;           // +0x08
    unsigned short h0A;           // +0x0A
};
struct K3D_texture;
struct K3D_S {
    void SetSampler(K3D_texture* t, unsigned long idx);
};
struct K3D_E3Obj {
    char pad00[0x20];
    void* p20;                    // +0x20 (-> +0x48 texture descriptor)
    char pad24[0x3C - 0x24];
    float f3C;                    // +0x3C
    float f40;                    // +0x40
    char pad44[0x70 - 0x44];
    void* p70;                    // +0x70 (sampler texture)
    char pad74[0x7E - 0x74];
    unsigned short u7E;           // +0x7E
    unsigned short u80;           // +0x80
    char pad82[0xA0 - 0x82];
    float fA0;                    // +0xA0
    float fA4;                    // +0xA4
    float fA8;                    // +0xA8
    char padAC[0xB4 - 0xAC];
    void* pB4;                    // +0xB4 (image pointer)
};
extern K3D_S* lbl_8054E178;
extern char lbl_804C1510[0x20];   // GX texture object
extern float lbl_8054F1B0;        // 255.0f
extern float lbl_8054F058;        // unused double-bias label (see fmatch data)
struct GXColor4 { unsigned char r, g, b, a; };
extern "C" void fn_8033E060(long, long, long, long, long, long, long);
extern "C" void fn_8033DE70(long, void*);
extern "C" void fn_8033FB30(long, long, long);
extern "C" void fn_8020A740(long, long, long);
extern "C" void fn_8020B248(long);
extern "C" void fn_8020B190(long, long, long, long, long);
extern "C" void GXSetTevKColor(long id, GXColor4 c);
extern "C" void GXSetTevKColorSel(long id, long sel);
extern "C" void GXInitTexObj(void* obj, void* img, unsigned short w, unsigned short h, long fmt, long wrapS, long wrapT,
                             long mips);

// NONMATCHING: 98.7% logic exact; the colour bytes are stored with extra clrlwi and the register allocation differs
extern "C" void fn_8021E3C0(K3D_E3Obj* self) {
    fn_8021DEB0(self, 0);
    float sp18[16];
    C_MTXOrtho(sp18, lbl_8054F060, lbl_8054F078, lbl_8054F060, lbl_8054F078, lbl_8054F260, lbl_8054F8FC);
    GXSetProjection(sp18, 1);
    lbl_8054E178->SetSampler((K3D_texture*)self->p70, 0);
    self->f3C = fn_800D65D8((float)self->u7E);
    self->f40 = fn_800D65D8((float)self->u80);
    fn_8020A740(1, 1, 1);
    fn_8020B248(0);
    WGL_SetColorUpdate(1);
    fn_8020B190(7, 0, 1, 7, 0);
    WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)4, (_GXBlendFactor)5, (_GXLogicOp)0);
    WGL_SetDither(1);
    WGL_SetNumChans(0);
    fn_8033E060(4, 0, 0, 1, 0, 0, 2);
    fn_8033E060(5, 0, 0, 1, 0, 0, 2);
    unsigned long a0c;
    unsigned long a10;
    a10 = 0;
    fn_8033DE70(4, &a10);
    a0c = 0;
    fn_8033DE70(5, &a0c);
    R4_GXState* st = lbl_8054E1C8;
    if (st->wB0 != 0 || st->wF0 != 0 || st->w00 != 0) {
        st->wB0 = 0;
        st->wF0 = 0;
        fn_8033FB30(0, *(volatile long*)&st->wB0, *(volatile long*)&st->wF0);
    }
    GXColor4 col;
    col.a = 0xff;
    long r0 = (long)(lbl_8054F1B0 * self->fA0);
    long g0 = (long)(lbl_8054F1B0 * self->fA4);
    long b0 = (long)(lbl_8054F1B0 * self->fA8);
    col.r = r0;
    col.g = g0;
    col.b = b0;
    GXSetTevKColor(0, col);
    GXSetTevKColorSel(0, 0xC);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xE, 1, 4, 0);
    memset((char*)lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((_GXAttr)9, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xE, (_GXAttrType)1);
    if (self->pB4 != 0) {
        K3D_TexDesc* tex = *(K3D_TexDesc**)((char*)*(char**)((char*)self + 0x20) + 0x48);
        GXInitTexObj(lbl_804C1510, self->pB4, tex->w08, tex->h0A, 6, 0, 0, 0);
        GXInitTexObjLOD(lbl_804C1510, 0, 0, lbl_8054F060, lbl_8054F060, lbl_8054F060, 0, 0, 0);
        GXLoadTexObj(lbl_804C1510, 1);
        st = lbl_8054E1C8;
        st->b_A9 = 2;
        fn_8033C280(2, st);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        GXSetTexCoordGen2(1, 1, 5, 0x3C, 0, 0x7D);
        fn_8021814C(2);
        fn_8033FCC0(0, 0, 0, 0xFF);
        fn_8033F820(0, 0xF, 0xF, 0xF, 0xF);
        fn_8033F8A0(0, 0, 0, 0, 0, 0);
        fn_8033F860(0, 7, 7, 7, 4);
        fn_8033F900(0, 0, 0, 0, 0, 0);
        fn_8033FCC0(1, 1, 1, 0xFF);
        fn_8033F820(1, 0xF, 0xF, 0xF, 8);
        fn_8033F8A0(1, 0, 0, 0, 0, 0);
        fn_8033F860(1, 7, 7, 7, 0);
        fn_8033F900(1, 0, 0, 0, 0, 0);
    } else {
        fn_8021814C(1);
        fn_8033FCC0(0, 0, 0, 0xFF);
        fn_8033F820(0, 0xF, 0xE, 8, 0xF);
        fn_8033F8A0(0, 0, 0, 0, 1, 0);
        fn_8033F860(0, 7, 7, 7, 4);
        fn_8033F900(0, 0, 0, 0, 0, 0);
        st = lbl_8054E1C8;
        st->b_A9 = 1;
        fn_8033C280(1, st);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    }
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

// ---- fn_8021E970 (8021E970): outlined triangle plus up to three edge quads (GX vertex stream) -------------
// Vertex stream per vertex: pos (x, y, -1) via the write-gather pipe, uv0 = transformed point, uv1 = raw (x, y).
struct R4_E97Self {
    char pad00[0x3C];
    float f3C;                    // +0x3C (x scale of the transformed points)
    float f40;                    // +0x40 (y scale)
    char pad44[0x178 - 0x44];
    void* p178;                   // +0x178 (-> +0x04: float table, 8 bytes per entry)
};
struct R4_E97Obj {
    unsigned char f00;            // +0x00 bit 0x4 gates the edge quads
    unsigned char i01;            // +0x01 vertex index of edge endpoint
    unsigned char i02;            // +0x02
    unsigned char i03;            // +0x03
    char pad04[0x10 - 4];
    unsigned char f10;            // +0x10 edge 1-2 enable
    char pad11[0x20 - 0x11];
    unsigned char f20;            // +0x20 edge 2-3 enable
    char pad21[0x30 - 0x21];
    unsigned char f30;            // +0x30 edge 1-3 enable
    char pad31[0x34 - 0x31];
    void* p34;                    // +0x34 (-> u16 vertex indices at +6, +8, +0xA)
    float m38[6];                 // +0x38 2x3 transform used by fn_8021EFB0
};
struct R4_E97Pt { float x; float y; };
struct R4_E97Idx {
    char pad00[6];
    unsigned short v6;            // +0x06
    unsigned short v8;            // +0x08
    unsigned short vA;            // +0x0A
};
extern float lbl_8054E09C;
extern float lbl_8054E0A0;
extern float lbl_8054E0A4;
extern float lbl_8054E0A8;
extern float lbl_8054F080;
extern "C" void fn_8021EFB0(float* out, const float* px, const float* py, const float* m);
extern "C" void fn_8021F008(float x, float y);
void WGL_Position3f32(float x, float y, float z);

// One edge quad between vertices a and b (macro: the target expands it inline three times). The corners are
// declared in reverse order (c3y first) and the offsets re-read from the globals: that gives the target's f24-f31.
#define R4_E97EDGE(X, Y, T, ia, ib) { \
    unsigned char a = (ia); \
    unsigned char b = (ib); \
    float c3y, c3x, c2y, c2x, c1y, c1x, c0y, c0x; \
    c0x = (X)[a] - lbl_8054E0A4; \
    c0y = (Y)[a] - lbl_8054E0A8; \
    c1x = (X)[b] - lbl_8054E0A4; \
    c1y = (Y)[b] - lbl_8054E0A8; \
    c2x = lbl_8054E0A4 + (X)[b]; \
    c2y = lbl_8054E0A8 + (Y)[b]; \
    c3x = lbl_8054E0A4 + (X)[a]; \
    c3y = lbl_8054E0A8 + (Y)[a]; \
    GXBegin(0x80, 0, 4); \
    *(volatile float*)0xCC008000 = c0x; \
    *(volatile float*)0xCC008000 = c0y; \
    *(volatile float*)0xCC008000 = lbl_8054F080; \
    fn_8021F008((T)[a][0], (T)[a][1]); \
    fn_8021F008((X)[a], (Y)[a]); \
    *(volatile float*)0xCC008000 = c1x; \
    *(volatile float*)0xCC008000 = c1y; \
    *(volatile float*)0xCC008000 = lbl_8054F080; \
    fn_8021F008((T)[b][0], (T)[b][1]); \
    fn_8021F008((X)[b], (Y)[b]); \
    *(volatile float*)0xCC008000 = c2x; \
    *(volatile float*)0xCC008000 = c2y; \
    *(volatile float*)0xCC008000 = lbl_8054F080; \
    fn_8021F008((T)[b][0], (T)[b][1]); \
    fn_8021F008((X)[b], (Y)[b]); \
    *(volatile float*)0xCC008000 = c3x; \
    *(volatile float*)0xCC008000 = c3y; \
    *(volatile float*)0xCC008000 = lbl_8054F080; \
    fn_8021F008((T)[a][0], (T)[a][1]); \
    fn_8021F008((X)[a], (Y)[a]); \
}

// Vertex v: read the raw point, scale it into the transform's space and scale the result by the texture size.
#define R4_E97VTX(n, fld) { \
    X[n] = (*(R4_E97Pt**)((char*)self->p178 + 4))[((R4_E97Idx*)obj->p34)->fld].x; \
    Y[n] = (*(R4_E97Pt**)((char*)self->p178 + 4))[((R4_E97Idx*)obj->p34)->fld].y; \
    float px; \
    float py; \
    py = Y[n] * lbl_8054E0A0; \
    px = X[n] * lbl_8054E09C; \
    fn_8021EFB0(T[n], &px, &py, obj->m38); \
    T[n][0] *= self->f3C; \
    T[n][1] *= self->f40; \
}

extern "C" void fn_8021E970(void* selfp, void* objp) {
    R4_E97Self* self = (R4_E97Self*)selfp;
    R4_E97Obj* obj = (R4_E97Obj*)objp;
    float X[3];
    float Y[3];
    float T[3][2];
    R4_E97VTX(0, v6);
    R4_E97VTX(1, v8);
    R4_E97VTX(2, vA);
    // triangle
    GXBegin(0x90, 0, 3);
    *(volatile float*)0xCC008000 = X[0];
    *(volatile float*)0xCC008000 = Y[0];
    *(volatile float*)0xCC008000 = lbl_8054F080;
    fn_8021F008(T[0][0], T[0][1]);
    *(volatile float*)0xCC008000 = X[0];
    *(volatile float*)0xCC008000 = Y[0];
    WGL_Position3f32(X[1], Y[1], lbl_8054F080);
    fn_8021F008(T[1][0], T[1][1]);
    fn_8021F008(X[1], Y[1]);
    WGL_Position3f32(X[2], Y[2], lbl_8054F080);
    fn_8021F008(T[2][0], T[2][1]);
    fn_8021F008(X[2], Y[2]);
    if ((obj->f00 & 4) != 0) {
        if ((obj->f10 & 4) != 0) {
            R4_E97EDGE(X, Y, T, obj->i01, obj->i02);
        }
        if ((obj->f20 & 4) != 0) {
            R4_E97EDGE(X, Y, T, obj->i02, obj->i03);
        }
        if ((obj->f30 & 4) != 0) {
            R4_E97EDGE(X, Y, T, obj->i01, obj->i03);
        }
    }
}
