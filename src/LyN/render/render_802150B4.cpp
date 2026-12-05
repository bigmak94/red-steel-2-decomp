// K3D_Sector_Grid (uniform 2D grid of sub-sectors over a sector's bounding box) at 0x802150B4-0x80216684:
// constructor / destructor, grid preprocessing, world-to-cell conversion, instance and occluder bookkeeping in
// the sub-sectors, and the grid visibility pass (ProcessVisibility).
// Grid layout: K3D_Sector base (vptr +0, bv at +0x10, links at +0x14), sub-sector pointer array at +0x20,
// cell size +0x24/+0x28 (desc), fixed-cell flag +0x2C, sector box +0x30 (c.xyz, h.xyz), cell size +0x48/+0x4C,
// inverse cell size +0x50/+0x54, half cell +0x58/+0x5C, 2D bounds +0x60..+0x6C (minX,minY,maxX,maxY),
// cell counts +0x70 (nx) / +0x74 (ny), sub-sector count +0x78.
#include "LyN/lyn.h"

struct MTH_tt_Vector2 {
    float x, y;
    void operator=(const MTH_tt_Vector2& o);      // __as__14MTH_tt_Vector2FRC14MTH_tt_Vector2
};
struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };                // 16 bytes: normal + distance
struct MTH_tt_HVecBox { MTH_tt_Vector3 c; MTH_tt_Vector3 h; };     // centre + half extents

struct BV_GraphicRegion {
    unsigned char count;                // +0x00 number of planes
    unsigned char first;                // +0x01 index of the first plane to clip with
    unsigned char n2;                   // +0x02 vertex count
    char pad03;
    MTH_tt_Plane* planes;               // +0x04
    MTH_tt_Vector3* verts;              // +0x08
};

struct K3D_FastOccluder {
    char pad00[0x0C];
    MTH_tt_HVecBox box;                 // +0x0C bounding box (6 words copied by value)
    char pad24[0x40];
};

struct K3D_Sector;
struct K3D_Sub_Sector;
struct K3D_Portal;
struct K3D_RenderListPool;
struct K3D_GraphicInstance {
    char pad00[4];
    struct K3D_Object* obj;             // +0x04 object with the box virtual (slot 17)
    char pad08[0xA0 - 8];
    MTH_tt_Vector3 pos;                 // +0xA8 position (fallback when there is no object)
};
struct K3D_Object_Link_Surface {
    MTH_tt_Vector2 mn;                  // +0x00 min (also the free-list next pointer while unused)
    MTH_tt_Vector2 mx;                  // +0x08 max
};

struct K3D_Object {
    unsigned long hdr00;                // +0x00
    void** vt;                          // +0x04 vtable pointer (dispatch goes through it)
};

// Visibility manager: free list of link surfaces at +0x18, occluder pass stamp at +0x20.
struct K3D_VisibilityManager {
    char pad00[0x18];
    void* freeLinks;                    // +0x18
    unsigned long pad1C;
    unsigned long stamp20;              // +0x20
    void AllocManyObjectLinkSurfaces(unsigned short n);
    void AddVisibleSubSector(K3D_Sub_Sector* s, BV_GraphicRegion* r);
    void AddObjectOccluders(unsigned int id, K3D_FastOccluder** occs, unsigned int n);
    void PostProcessOccluders(K3D_FastOccluder** occs, unsigned int& n);
};
extern K3D_VisibilityManager* lbl_8054E090;

extern char lbl_804A807C[0x480];          // K3D heap manager
extern unsigned char lbl_804C1A18[0xF8];  // occluder cull settings (byte at +0xA1 enables occluder collection)
extern long lbl_8054D208;                 // candidate sub-sector capacity (1000)

extern "C" void fn_800403C4(void* heap, void* p);                                   // free
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);                       // alloc
extern "C" float fn_800D65D8(float x);                                              // reciprocal (fres)
extern "C" float fn_80016250(float x);                                              // fabs
extern "C" unsigned long fn_802A61DC(float f);                                      // float -> unsigned
extern "C" int fn_8003BD54(const void* a, const void* b, unsigned long n);          // memcmp
extern "C" void fn_80217008(K3D_Sub_Sector* s, K3D_FastOccluder* occ);
extern "C" long i32_Limit__Flll(long v, long lo, long hi);
extern "C" double floor(double x);
extern "C" void __dt__14K3D_Sub_SectorFv(K3D_Sub_Sector* self, long flag);       // deleting dtor
extern "C" void __ct__14K3D_Sub_SectorFv(K3D_Sub_Sector* self);                 // ctor (defined below)
extern "C" void __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);

// {sector, portal} pair stored in the sub-sector link vectors.
struct K3D_Sector_Link {
    K3D_Sector* sector;                 // +0
    K3D_Portal* portal;                 // +4
};

struct K3D_SubVec {                     // TOOvector layout {data, count, maxSize}
    void* data;
    unsigned long count;
    unsigned long maxSize;
};

struct K3D_Sub_Sector {
    K3D_SubVec inst;                    // +0x00 instances
    K3D_SubVec occluders;               // +0x0C
    K3D_SubVec links;                   // +0x18 sector links
    unsigned long w24;                  // +0x24
    unsigned short s28;                 // +0x28
    void AddObjectInstance(K3D_GraphicInstance* gi);
    void RemoveObjectInstance(K3D_GraphicInstance* gi);
    void UnlinkAllObjectInstance();
    void UpdateInstanceSorting(K3D_GraphicInstance* gi);
    void SortInstances();
    void GetAllGraphicInstances(K3D_RenderListPool* pool);
    void AddOccluder(K3D_FastOccluder* occ);
    void ComputeOccluders(BV_GraphicRegion* r, K3D_FastOccluder** out, unsigned int& n);
    void AddSectorLink(K3D_Sector* sector, K3D_Portal* portal);
    void RemoveSectorLink(K3D_Sector* sector);
    void RemoveSectorLink(K3D_Portal* portal);
};

struct K3D_Portal {
    void GoToSectorThroughPortal(const BV_GraphicRegion* r, K3D_Sector* s, K3D_FastOccluder** occs, unsigned int n);
};

// Bounding volume: a virtual dtor takes two vtable words (0x00 complete, 0x04 deleting), so the axis-aligned
// box query at 0x10 is the third virtual after the dtor.
struct K3D_SectorBV {
    virtual ~K3D_SectorBV() {}
    virtual void vf01();
    virtual void vf02();
    virtual void GetAABox(MTH_tt_HVecBox& out);
};
struct K3D_SectorBV_AABox : K3D_SectorBV {
    virtual ~K3D_SectorBV_AABox();
};

struct K3D_Sector {
    virtual ~K3D_Sector();
    char pad04[0x7];
    unsigned char b0B;                  // +0x0B
    unsigned char b0C;                  // +0x0C
    unsigned char bD;                   // +0x0D
    unsigned char bE;                   // +0x0E
    unsigned char bF;                   // +0x0F
    K3D_SectorBV* bv;                   // +0x10
    char pad14[0xC];                    // +0x14 direct sector links
    K3D_Sector(unsigned short id);
    void ComputeRegionPolygon(MTH_tt_Vector3* out, unsigned int& n, BV_GraphicRegion* r);
    void ComputePolygonPlanes(MTH_tt_Plane* planes, MTH_tt_Vector3* pts, unsigned int n);
    void ProcessDirectSectorLinks(BV_GraphicRegion* r);
    void AddDirectSectorLink(K3D_Sector* s);
    void RemoveDirectSectorLink(K3D_Sector* s);
    BV_GraphicRegion* pt_OptimizeGraphRegionForSubSector(BV_GraphicRegion* r, MTH_tt_HVecBox& box);
    BV_GraphicRegion* pt_ApplyOccluders(BV_GraphicRegion* region, MTH_tt_HVecBox& box, K3D_FastOccluder** occs, unsigned int nocc, unsigned int& outN);
};

struct K3D_Sector_Grid_Desc {
    float cellW;                        // +0
    float cellH;                        // +4
    long fixedCell;                     // +8
};

struct K3D_Sector_Grid : K3D_Sector {
    K3D_Sub_Sector** subs;              // +0x20 sub-sector pointers, row-major (y * nx + x)
    float cellW0;                       // +0x24 requested cell size
    float cellH0;                       // +0x28
    long fixedCell;                     // +0x2C
    MTH_tt_HVecBox box;                 // +0x30 sector box
    float cellW;                        // +0x48
    float cellH;                        // +0x4C
    float invW;                         // +0x50 1 / cellW
    float invH;                         // +0x54 1 / cellH
    float halfW;                        // +0x58
    float halfH;                        // +0x5C
    float minX;                         // +0x60
    float minY;                         // +0x64
    float maxX;                         // +0x68
    float maxY;                         // +0x6C
    long nx;                            // +0x70
    long ny;                            // +0x74
    unsigned long count;                // +0x78

    K3D_Sector_Grid(unsigned short id, const K3D_Sector_Grid_Desc& d);
    virtual ~K3D_Sector_Grid();
    void ReleaseSubSectors();
    void DoSectoPreprocess();
    void ConvertWorldToSec(const MTH_tt_Vector2& p, int* out);
    void ConvertBox3DToMinMax2D(MTH_tt_HVecBox box, MTH_tt_Vector2& mn, MTH_tt_Vector2& mx);
    K3D_Object_Link_Surface* po_AddObjectInstance(K3D_GraphicInstance* gi);
    void RemoveObjectInstance(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* link);
    void UpdateHierarchicalVisibility(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* link);
    void UnlinkAllObjectInstance();
    void UpdateInstanceSorting(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* link);
    void AddOccluder(K3D_FastOccluder* occ);
    void RemoveOccluder(K3D_FastOccluder* occ);
    void AddSectorLink(K3D_Sector* sector, K3D_Portal* portal);
    void RemoveSectorLink(K3D_Sector* sector);
    void RemoveSectorLink(K3D_Portal* portal);
    void GetAllGraphicInstances(K3D_RenderListPool* pool);
    void SortInstances();
    void ComputeMinMaxPolygon(int* lo, int* hi, MTH_tt_Vector3* pts, unsigned int n);
    void ProcessVisibility(BV_GraphicRegion* r, unsigned long flag);
    void ProcessFullVisibility(BV_GraphicRegion* r);
    void ComputeSubSectorBV(MTH_tt_HVecBox& out, int ix, int iy);
};

// Branch-free min/max (fsel + frsp). Macros: an inline function using __fsel is not inlined.
#define MTH_M_f32_Max(a, b) ((float)__fsel((a) - (b), (a), (b)))
#define MTH_M_f32_Min(a, b) ((float)__fsel((a) - (b), (b), (a)))

// ---- destructors ---------------------------------------------------------------------------------------

inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free (delete flag in dtors)

K3D_SectorBV_AABox::~K3D_SectorBV_AABox() {
}

// NONMATCHING: 98.9% f3/f4 swapped for the two loaded cell sizes; logic verified
K3D_Sector_Grid::K3D_Sector_Grid(unsigned short id, const K3D_Sector_Grid_Desc& d) : K3D_Sector(id) {
    float w = d.cellW;
    float h = d.cellH;
    b0B = 1;
    fixedCell = d.fixedCell;
    count = 0;
    subs = 0;
    cellW0 = (float)__fsel(w - 1.0f, w, 1.0);    // max(cellW, 1), branch-free
    cellH0 = (float)__fsel(h - 1.0f, h, 1.0);
}

void K3D_Sector_Grid::ReleaseSubSectors() {
    for (unsigned long i = 0; i < count; i++) {
        __dt__14K3D_Sub_SectorFv(subs[i], 1);
    }
    subs = 0;
    count = 0;
}

K3D_Sector_Grid::~K3D_Sector_Grid() {
    ReleaseSubSectors();
}

// ---- grid preprocessing --------------------------------------------------------------------------------

// NONMATCHING: 95.5% register allocation (grid pointer kept in r31, heap address in r28); logic verified
void K3D_Sector_Grid::DoSectoPreprocess() {
    ReleaseSubSectors();
    if (bv) {
        bv->GetAABox(box);
        float c0 = box.c.x;
        minX = c0 - box.h.x;
        maxX = c0 + box.h.x;
        minY = box.c.y - box.h.y;
        maxY = box.c.y + box.h.y;
        if (fixedCell != 0) {
            float invCW = fn_800D65D8(cellW0);
            float invCH = fn_800D65D8(cellH0);
            minX = cellW0 * (float)floor((double)(minX + 0.01f) * (double)invCW);
            minY = cellH0 * (float)floor((double)(minY + 0.01f) * (double)invCH);
            maxX = cellW0 * (float)floor((double)invCW * (double)((maxX + cellW0) - 0.01f));
            maxY = cellH0 * (float)floor((double)invCH * (double)((maxY + cellH0) - 0.01f));
        }
        unsigned long cx = fn_802A61DC(0.5f + (maxX - minX) / cellW0);
        nx = (cx > 1) ? cx : 1;
        unsigned long cy = fn_802A61DC(0.5f + (maxY - minY) / cellH0);
        ny = (cy > 1) ? cy : 1;
        if (fixedCell != 0) {
            cellW = cellW0;
            cellH = cellH0;
        } else {
            cellW = (maxX - minX) / (float)nx;
            cellH = (maxY - minY) / (float)ny;
        }
        invW = fn_800D65D8(cellW);
        invH = fn_800D65D8(cellH);
        halfW = 0.5f * cellW;
        halfH = 0.5f * cellH;
        count = nx * ny;
        subs = (K3D_Sub_Sector**)fn_8001CBD8(lbl_804A807C, count * 4);
        for (unsigned long i = 0; i < count; i++) {
            K3D_Sub_Sector* s = (K3D_Sub_Sector*)fn_8001CBD8(lbl_804A807C, 0x2C);
            if (s) {
                __ct__14K3D_Sub_SectorFv(s);
            }
            subs[i] = s;
        }
    }
}

// ---- world <-> cell helpers ----------------------------------------------------------------------------

void K3D_Sector_Grid::ConvertWorldToSec(const MTH_tt_Vector2& p, int* out) {
    MTH_tt_Vector2 v;
    v.x = invW * (p.x - minX);
    v.y = invH * (p.y - minY);
    out[0] = (int)i32_Limit__Flll((long)v.x, 0, nx - 1);
    out[1] = (int)i32_Limit__Flll((long)v.y, 0, ny - 1);
}

// NONMATCHING: 95.6% store scheduling of the four 2D bounds
void K3D_Sector_Grid::ConvertBox3DToMinMax2D(MTH_tt_HVecBox box, MTH_tt_Vector2& mn, MTH_tt_Vector2& mx) {
    float ex = 0.99f * box.h.x;
    float ey = 0.99f * box.h.y;
    float cx = box.c.x;
    float cy = box.c.y;
    float x0 = cx - ex;
    float y0 = cy - ey;
    mn.x = x0;
    float x1 = cx + ex;
    float y1 = cy + ey;
    mn.y = y0;
    mx.x = x1;
    mx.y = y1;
}

// ---- instance bookkeeping ------------------------------------------------------------------------------

// NONMATCHING: 98.0% register allocation in the link setup and instance loop
K3D_Object_Link_Surface* K3D_Sector_Grid::po_AddObjectInstance(K3D_GraphicInstance* gi) {
    if (!bv) return 0;
    K3D_VisibilityManager* vis = lbl_8054E090;
    if (!vis->freeLinks) {
        vis->AllocManyObjectLinkSurfaces(0x100);
    }
    K3D_Object_Link_Surface* link = (K3D_Object_Link_Surface*)vis->freeLinks;
    vis->freeLinks = *(void**)link;
    if (gi->obj) {
        MTH_tt_HVecBox b;
        void (*fn)(K3D_Object*, const void*, MTH_tt_HVecBox*) = (void (*)(K3D_Object*, const void*, MTH_tt_HVecBox*))gi->obj->vt[17];
        fn(gi->obj, (char*)gi + 0x28, &b);
        ConvertBox3DToMinMax2D(b, link->mn, link->mx);
    } else {
        MTH_tt_Vector3 p;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&p, &gi->pos);
        link->mn.x = p.x;
        link->mn.y = p.y;
        link->mx = link->mn;
    }
    int lo[2];
    int hi[2];
    ConvertWorldToSec(link->mn, lo);
    ConvertWorldToSec(link->mx, hi);
    for (int y = lo[1]; y <= hi[1]; y++) {
        for (int x = lo[0]; x <= hi[0]; x++) {
            subs[y * nx + x]->AddObjectInstance(gi);
        }
    }
    return link;
}

// NONMATCHING: 98.8% register allocation
void K3D_Sector_Grid::RemoveObjectInstance(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* link) {
    int lo[2];
    int hi[2];
    ConvertWorldToSec(link->mn, lo);
    ConvertWorldToSec(link->mx, hi);
    for (int y = lo[1]; y <= hi[1]; y++) {
        for (int x = lo[0]; x <= hi[0]; x++) {
            subs[y * nx + x]->RemoveObjectInstance(gi);
        }
    }
    K3D_VisibilityManager* vis = lbl_8054E090;
    *(void**)link = vis->freeLinks;
    vis->freeLinks = link;
}

// NONMATCHING: 99.2% register allocation
void K3D_Sector_Grid::UpdateHierarchicalVisibility(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* link) {
    if (!bv) return;
    int oldLo[2];
    int oldHi[2];
    ConvertWorldToSec(link->mn, oldLo);
    ConvertWorldToSec(link->mx, oldHi);
    if (gi->obj) {
        MTH_tt_HVecBox b;
        void (*fn)(K3D_Object*, const void*, MTH_tt_HVecBox*) = (void (*)(K3D_Object*, const void*, MTH_tt_HVecBox*))gi->obj->vt[17];
        fn(gi->obj, (char*)gi + 0x28, &b);
        ConvertBox3DToMinMax2D(b, link->mn, link->mx);
    } else {
        MTH_tt_Vector3 p;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&p, &gi->pos);
        link->mn.x = p.x;
        link->mn.y = p.y;
        link->mx = link->mn;
    }
    int newLo[2];
    int newHi[2];
    ConvertWorldToSec(link->mn, newLo);
    ConvertWorldToSec(link->mx, newHi);
    if (fn_8003BD54(newLo, oldLo, 8) != 0 || fn_8003BD54(newHi, oldHi, 8) != 0) {
        for (int y = oldLo[1]; y <= oldHi[1]; y++) {
            for (int x = oldLo[0]; x <= oldHi[0]; x++) {
                subs[y * nx + x]->RemoveObjectInstance(gi);
            }
        }
        for (int y = newLo[1]; y <= newHi[1]; y++) {
            for (int x = newLo[0]; x <= newHi[0]; x++) {
                subs[y * nx + x]->AddObjectInstance(gi);
            }
        }
    }
}

void K3D_Sector_Grid::UnlinkAllObjectInstance() {
    for (unsigned long i = 0; i < count; i++) {
        subs[i]->UnlinkAllObjectInstance();
    }
}

// NONMATCHING: 98.7% register allocation
void K3D_Sector_Grid::UpdateInstanceSorting(K3D_GraphicInstance* gi, K3D_Object_Link_Surface* link) {
    int lo[2];
    int hi[2];
    ConvertWorldToSec(link->mn, lo);
    ConvertWorldToSec(link->mx, hi);
    for (int y = lo[1]; y <= hi[1]; y++) {
        for (int x = lo[0]; x <= hi[0]; x++) {
            subs[y * nx + x]->UpdateInstanceSorting(gi);
        }
    }
}

// ---- occluders and sector links ------------------------------------------------------------------------

// NONMATCHING: 99.1% register allocation
void K3D_Sector_Grid::AddOccluder(K3D_FastOccluder* occ) {
    MTH_tt_HVecBox b = occ->box;
    int lo[2];
    int hi[2];
    MTH_tt_Vector2 mn;
    MTH_tt_Vector2 mx;
    ConvertBox3DToMinMax2D(b, mn, mx);
    ConvertWorldToSec(mn, lo);
    ConvertWorldToSec(mx, hi);
    for (int y = lo[1]; y <= hi[1]; y++) {
        for (int x = lo[0]; x <= hi[0]; x++) {
            subs[y * nx + x]->AddOccluder(occ);
        }
    }
}

void K3D_Sector_Grid::RemoveOccluder(K3D_FastOccluder* occ) {
    for (unsigned long i = 0; i < count; i++) {
        fn_80217008(subs[i], occ);
    }
}

// NONMATCHING: 92.0% register allocation and loop layout
void K3D_Sector_Grid::AddSectorLink(K3D_Sector* sector, K3D_Portal* portal) {
    if (portal == 0) {
        AddDirectSectorLink(sector);
        return;
    }
    MTH_tt_HVecBox b = *(MTH_tt_HVecBox*)((char*)portal + 0x30);
    MTH_tt_Vector2 mn;
    MTH_tt_Vector2 mx;
    ConvertBox3DToMinMax2D(b, mn, mx);
    int lo[2];
    int hi[2];
    ConvertWorldToSec(mn, lo);
    ConvertWorldToSec(mx, hi);
    for (int y = lo[1]; y <= hi[1]; y++) {
        for (int x = lo[0]; x <= hi[0]; x++) {
            subs[y * nx + x]->AddSectorLink(sector, portal);
        }
    }
}

void K3D_Sector_Grid::RemoveSectorLink(K3D_Sector* sector) {
    RemoveDirectSectorLink(sector);
    for (unsigned long i = 0; i < count; i++) {
        subs[i]->RemoveSectorLink(sector);
    }
}

void K3D_Sector_Grid::RemoveSectorLink(K3D_Portal* portal) {
    for (unsigned long i = 0; i < count; i++) {
        subs[i]->RemoveSectorLink(portal);
    }
}

void K3D_Sector_Grid::GetAllGraphicInstances(K3D_RenderListPool* pool) {
    for (unsigned long i = 0; i < count; i++) {
        subs[i]->GetAllGraphicInstances(pool);
    }
}

void K3D_Sector_Grid::SortInstances() {
    for (unsigned long i = 0; i < count; i++) {
        subs[i]->SortInstances();
    }
}

// ---- polygon bounds ------------------------------------------------------------------------------------

void K3D_Sector_Grid::ComputeMinMaxPolygon(int* lo, int* hi, MTH_tt_Vector3* pts, unsigned int n) {
    MTH_tt_Vector2 mn;
    MTH_tt_Vector2 mx;
    mn.x = pts[0].x;
    mn.y = pts[0].y;
    mx.x = pts[0].x;
    mx.y = pts[0].y;
    for (unsigned int i = 1; i < n; i++) {
        MTH_tt_Vector3& p = pts[i];
        mn.x = MTH_M_f32_Min(p.x, mn.x);
        mn.y = MTH_M_f32_Min(p.y, mn.y);
        mx.x = MTH_M_f32_Max(mx.x, p.x);
        mx.y = MTH_M_f32_Max(mx.y, p.y);
    }
    ConvertWorldToSec(mn, lo);
    ConvertWorldToSec(mx, hi);
}

// ---- visibility ----------------------------------------------------------------------------------------

// Grid visibility: clips the view region to a polygon, then walks the rows of cells it covers. For each plane
// of the polygon, the signed distance of the row's first cell centre (cArr, minus the cell's half extent along
// the normal) and its x step (aArr = 1/(-nx*cellW)) give the first/last cell column inside that plane.
// Non-empty cells are collected, culled by occluders, registered as visible sub-sectors and their portals
// are followed once each.
// NONMATCHING: 99.5% f5/f6 swapped for the cell-origin sums and one plane-normal y reload missing; logic verified
void K3D_Sector_Grid::ProcessVisibility(BV_GraphicRegion* r, unsigned long flag) {
    MTH_tt_Vector3 poly[64];
    MTH_tt_Plane planes[32];
    float cArr[32];                     // plane offset at the current row (positive = cell centre outside)
    float aArr[32];                     // 1 / (-nx * cellW), or 0 for planes parallel to x
    float bArr[32];                     // -ny * cellH: offset step per row
    K3D_FastOccluder* occs[26];
    K3D_Portal* portals[32];
    K3D_Sector* sectors[32];
    int lo[2];
    int hi[2];
    MTH_tt_Vector2 start;
    unsigned int n;
    unsigned int nocc = 0;
    unsigned int outN;
    unsigned long j;
    int xe;
    int xs;
    int y;
    unsigned long k = 0;
    unsigned long nPortal = 0;
    K3D_Sub_Sector** selSubs;
    MTH_tt_HVecBox* boxes;

    K3D_VisibilityManager* vis = lbl_8054E090;
    vis->stamp20++;
    if (vis->stamp20 == 0) {
        vis->stamp20 = 1;
    }
    ComputeRegionPolygon(poly, n, r);
    if (n < 2) return;
    ComputeMinMaxPolygon(lo, hi, poly, n);
    ComputePolygonPlanes(planes, poly, n);
    float oy = minY + halfH;
    float ox = minX + halfW;            // centre of cell (0, 0)
    start.x = (float)lo[0] * cellW + ox;
    start.y = (float)lo[1] * cellH + oy;
    for (unsigned int i = 0; i < n; i++) {
        if (!(fn_80016250(planes[i].n.x) < 1e-7f)) {
            aArr[i] = fn_800D65D8(cellW * -planes[i].n.x);
        } else {
            aArr[i] = 0.0f;
        }
        bArr[i] = cellH * -planes[i].n.y;
        cArr[i] = -(planes[i].d + (start.x * planes[i].n.x + start.y * planes[i].n.y))
                + (fn_80016250(halfW * planes[i].n.x) + fn_80016250(halfH * planes[i].n.y));
    }
    selSubs = (K3D_Sub_Sector**)fn_8001CBD8(lbl_804A807C, lbl_8054D208 * 4);
    boxes = (MTH_tt_HVecBox*)fn_8001CBD8(lbl_804A807C, lbl_8054D208 * 24);
    for (y = lo[1]; y <= hi[1]; y++) {
        int x0 = lo[0];
        xs = x0;
        xe = hi[0];
        for (unsigned int i = 0; i < n; i++) {
            float c = cArr[i];
            if (c < 0.0f) {
                if (aArr[i] > 0.0f) {
                    int v = x0 + (int)(0.9999f - c * aArr[i]);
                    xs = (xs >= v) ? xs : v;
                } else {
                    xs = xe + 1;        // the row is entirely outside this plane
                    break;
                }
            } else if (aArr[i] < 0.0f) {
                int v = x0 + (int)(-c * aArr[i]);
                xe = (xe <= v) ? xe : v;
            }
        }
        for (; xs <= xe; xs++) {
            K3D_Sub_Sector* s = subs[y * nx + xs];
            if (s->inst.count != 0) {
                selSubs[k] = s;
                ComputeSubSectorBV(boxes[k], xs, y);
                k++;
            }
        }
        for (unsigned int i = 0; i < n; i++) {
            cArr[i] += bArr[i];
        }
    }
    // the target frees both work arrays here and keeps reading them below (use after free, kept as-is)
    fn_800403C4(lbl_804A807C, selSubs);
    fn_800403C4(lbl_804A807C, boxes);
    if (lbl_804C1A18[0xA1] != 0) {
        for (unsigned long i = 0; i < k; i++) {
            selSubs[i]->ComputeOccluders(r, occs, nocc);
        }
        lbl_8054E090->PostProcessOccluders(occs, nocc);
    }
    for (j = 0; j < k; j++) {
        MTH_tt_HVecBox& box = boxes[j];
        BV_GraphicRegion* rr;
        if (nocc != 0) {
            rr = pt_ApplyOccluders(r, box, occs, nocc, outN);
        } else {
            outN = 0;
            rr = r;
        }
        if (rr == 0) continue;
        rr = pt_OptimizeGraphRegionForSubSector(rr, box);
        if (rr == 0) continue;
        K3D_Sub_Sector* s = selSubs[j];
        lbl_8054E090->AddVisibleSubSector(s, rr);
        if (b0C != 0 && outN != 0) {
            lbl_8054E090->AddObjectOccluders(s->s28, occs, outN);
        }
        for (unsigned long m = 0; m < s->links.count; m++) {
            K3D_Sector_Link& link = ((K3D_Sector_Link*)s->links.data)[m];
            if (link.sector->bF == 0) {
                K3D_Portal* portal = link.portal;
                unsigned long q;
                for (q = 0; q < nPortal; q++) {
                    if (portals[q] == portal) break;
                }
                if (q == nPortal) {
                    portals[nPortal] = portal;
                    sectors[nPortal] = link.sector;
                    nPortal++;
                }
            }
        }
    }
    for (unsigned long i = 0; i < nPortal; i++) {
        portals[i]->GoToSectorThroughPortal(r, sectors[i], occs, nocc);
    }
    if (flag != 0) {
        ProcessDirectSectorLinks(r);
    }
}

void K3D_Sector_Grid::ProcessFullVisibility(BV_GraphicRegion* r) {
    for (unsigned long i = 0; i < count; i++) {
        lbl_8054E090->AddVisibleSubSector(subs[i], r);
    }
}

void K3D_Sector_Grid::ComputeSubSectorBV(MTH_tt_HVecBox& out, int ix, int iy) {
    out.c.x = halfW + ((float)ix * cellW + minX);
    out.c.y = halfH + ((float)iy * cellH + minY);
    out.c.z = box.c.z;
    out.h.x = halfW;
    out.h.y = halfH;
    out.h.z = box.h.z;
}

// ---- sub-sector constructor (called from DoSectoPreprocess, defined after it) --------------------------

extern "C" void __ct__14K3D_Sub_SectorFv(K3D_Sub_Sector* self) {
    self->inst.data = 0;
    self->inst.count = 0;
    self->inst.maxSize = 0;
    self->occluders.data = 0;
    self->occluders.count = 0;
    self->occluders.maxSize = 0;
    self->links.data = 0;
    self->links.count = 0;
    self->links.maxSize = 0;
    self->w24 = 0;
    self->s28 = 0;
}

void MTH_tt_Vector2::operator=(const MTH_tt_Vector2& o) {
    x = o.x;
    y = o.y;
}
