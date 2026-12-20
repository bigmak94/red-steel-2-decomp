// COB navigation layer setup, dynamic wall/data updates, layer destruction and link lookup, engine functions
// 0x8013A7C0-0x8013E1C4 (packet D0299).
#include "LyN/lyn.h"

extern "C" void* memset(void* p, int c, unsigned long n);

struct OBJ_Mat_ { char p0[0x80]; MTH_tt_Vector3 pos; };   // object matrix, position at +0x80
struct OBJ {                           // OBJ members used here (lyn.h keeps OBJ opaque)
    struct OBJ_Mat_* pt_GetMatrixOld();
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long index);
    char p00[0x2C];
    void** p2C;                        // +0x2C modifier table
    unsigned long u30;                 // +0x30 table stride
};

struct COB_tt_NavRec_ {                // 0x24-byte wall record of COB_tt_Layer +0x94
    char p0[0x06];
    unsigned short u06;                // +0x06 material id of a material wall
    unsigned long u08;                 // +0x08 flags (0x80 = material wall)
    char p0C[0x20 - 0x0C];
    unsigned long f20;
};
struct COB_tt_Blk_ { unsigned short u0; char p2[2]; void* p4; }; // COB +0x64
struct COB_tt_Grp_ { unsigned short count; char p2[2]; void* p4; }; // COB +0x78, p4 = 0xE4-byte records
struct COB_tt_Mat_ { unsigned short id; char p2[0xE4 - 2]; };
struct COB_tt_Vector3 { short x; short y; float z; };   // 8 bytes, layer point (x, y in 0.01 units)
struct COB_tt_NavNode_ {                 // 0x40-byte silhouette node (COB_tt_Layer +0x7C)
    COB_tt_Vector3* p0;
    char p4[0x0A - 0x04];
    unsigned short u0A;
    unsigned short u0C;
    char p0E[0x14 - 0x0E];
    unsigned long u14;                 // +0x14 flags (0x10 = external node)
    unsigned long u18;
    char p1C[0x40 - 0x1C];
};

struct COB_tt_NavLink_ {              // 0x28 bytes
    unsigned short u0;                 // +0x00 node index A
    unsigned short u2;                 // +0x02 node index B
    char p4[0x0C - 0x04];
    unsigned long flags;               // +0x0C 0x04 = locked, 0x20 = visited by the wall cut pass
    char p10[0x28 - 0x10];
};
struct COB_tt_NavWall_;

struct COB_tt_Ent_ {                   // element of a layer entry list
    char p0[0x08];
    unsigned short u08;                // +0x08 link count (p14)
    char p0A[0x0C - 0x0A];
    void* p0C;
    void* p10;
    void* p14;
};

// 8-byte record of COB_tt_Layer +0x78: a list of element records, freed by NavLayerDestroy.
struct COB_tt_EntList_ {
    unsigned long count;
    COB_tt_Ent_** list;
};

// COB_tt_Layer (navigation layer), 0x9C bytes. Offsets as used by this range.
struct COB_tt_Layer {
    unsigned short u00;                // +0x00 (set by NavLayerLoad)
    unsigned short u02;                // +0x02 wall/entry count (0 = nothing to free)
    char p04[0x08 - 0x04];
    unsigned short u08;                // +0x08 wall count (loop bound of NavDynWallUpdate)
    unsigned short u0A;                // +0x0A (set to 0xFFFF by NavLayerInit)
    unsigned short u0C;                // +0x0C node count
    char p0E[0x14 - 0x0E];
    unsigned short u14;                // +0x14 (0xFFFF)
    char p16[0x1A - 0x16];
    unsigned short u1A;                // +0x1A (0xFFFF)
    unsigned short u1C;                // +0x1C static link count
    char p1E[0x24 - 0x1E];
    unsigned short u24;                // +0x24 (0xFFFF)
    char p26[0x2A - 0x26];
    unsigned short u2A;                // +0x2A (0xFFFF)
    unsigned long u2C[8];              // +0x2C
    unsigned long u4C[8];              // +0x4C
    float f6C;                         // +0x6C
    float f70;                         // +0x70
    unsigned long u74;                 // +0x74 entry count
    COB_tt_EntList_* p78;              // +0x78 entry table (8-byte records)
    COB_tt_NavNode_* p7C;              // +0x7C node records (0x40 bytes)
    char p80[0x88 - 0x80];
    COB_tt_NavLink_* p88;             // +0x88 static link array
    COB_tt_NavLink_* p8C;             // +0x8C dyn link array
    char p90[0x94 - 0x90];
    COB_tt_NavRec_* p94;               // +0x94 records (0x24 bytes), count = u02
    struct COB_tt_DynWall_* p98;       // +0x98 dynamic walls (0x304 bytes each)
};

// Dynamic wall record (COB_tt_Layer +0x98), 0x304 bytes.
struct COB_tt_DynWall_ {
    char p0[0x13C];
    unsigned long f13C;                // +0x13C flags (0x4000 = cut links are deleted)
    char p140[0x150 - 0x140];
    unsigned short u150;               // +0x150 node count (u1E4)
    unsigned short u152;               // +0x152 entry count (p17C)
    char p154[0x158 - 0x154];
    char wall[0x17C - 0x158];          // +0x158 COB_tt_NavWall_
    unsigned long* p17C;               // +0x17C entry ids (elem | index << 8)
    char p180[0x1E4 - 0x180];
    unsigned short u1E4[(0x304 - 0x1E4) / 2]; // +0x1E4 wall node indices
};

// COB object: only the fields and methods used by this range.
struct LOA_tt_Ref;
class COB;
struct K3D_geometric {
    char p0[0x20];
    unsigned long flags20;             // +0x20
    char p24[0x28 - 0x24];
    unsigned long f28;                 // +0x28
    char p2C[0x5C - 0x2C];
    unsigned long u5C;                 // +0x5C record count
    void* p60;                         // +0x60 records of 0x18 bytes, count at +0
    char p64[0x6C - 0x64];
    unsigned long u6C;                 // +0x6C pointer to 8-byte records (0 = proximity not computed yet)
    char p70[0x80 - 0x70];
    unsigned long u80;                 // +0x80 per-triangle material ids (8-byte records per element, 0 = none)
    // +0x28 (f28) is the vertex array (MTH_tt_Vector3*) for the navigation build
    void ProximityComputeFast();
    unsigned long GMatID(unsigned long a, unsigned long b, unsigned long c);
};

// Geometric element record (K3D_geometric +0x60, 0x18 bytes) and triangle adjacency (K3D_geometric +0x6C).
struct K3D_GeoElem_ {
    unsigned long count;               // +0x00 triangle count
    char p4[0x08 - 0x04];
    unsigned short* tri;               // +0x08 triangles, 6 ushorts (0xC bytes) each, vertex indices first
    MTH_tt_Vector3* normals;           // +0x0C one normal per triangle
    char p10[0x18 - 0x10];
};
struct K3D_GeoAdj_ {                   // 0x1C bytes per triangle
    unsigned long tri[3];              // +0x00 neighbour triangle of edge k (-1 = none)
    unsigned short elem[3];            // +0x0C neighbour element of edge k
    unsigned short mat;                // +0x12 material index
    char p14[0x1C - 0x14];
};
struct K3D_GeoAdjList_ { char p0[4]; K3D_GeoAdj_* adj; };   // 8 bytes per element
struct COB_tt_Ref_ { char p0[0x20]; unsigned long flags20; };   // +0x20 flags of the l28 record
struct COB_tt_Owner_ { char p0[0x54]; void* p54; };             // OBJ +0x80 record, +0x54 owning COB
struct COB_tt_ObjCob_ { char p0[0x80]; COB_tt_Owner_* p80; };

extern OBJ* lbl_8054DD84;             // universe (ViD singleton)
extern char lbl_804A807C[0x480];       // engine heap

extern "C" void fn_801109FC(void* obj, long a, long b);

struct SnP_Reference {
    void* p0;                          // +0x00 owning OBJ
    void* p4;                          // +0x04 owning COB
    void SetPosOffset(const MTH_tt_Vector3* v);
    void SetOldPosOffset(const MTH_tt_Vector3* v);
};
struct SnP {
    SnP_Reference* po_GetFreeReference();
    void DestroyRef(SnP_Reference* ref, unsigned long flag);
};
struct SnP_Manager {
    static SnP_Manager* po_GetManager();
    SnP* po_GetSnP(unsigned long idx) const;
};
struct ViD {
    static long b_OBJCanApply(OBJ* universe, unsigned char* obj);
};
struct MDF;
struct K3D_visual { static void* p_Callback_LoadVisual(LOA_tt_Ref* ref); };
struct COB_virt_ { virtual void vDelete(unsigned long flag); };   // slot 0 (vtable +8)

inline MTH_tt_Vector3* OBJ_OldPos(OBJ* o) { return &o->pt_GetMatrixOld()->pos; }

class COB {
public:
    long RegisterToSnPIfApplyable();
    void AfterLoading();
    void ProcessGeom();
    void NavAfterLoading();
    void NavDataDestroy(unsigned long a, unsigned long b);
    void NavPonderationSet(unsigned short a, unsigned long b);
    long NavNodeInSilhouetteZone(COB_tt_Layer* layer, COB_tt_NavNode_* node, COB_tt_Vector3* v);
    long NavWallRayCast(COB_tt_Layer* layer, COB_tt_Vector3* a, unsigned long b, unsigned short c, unsigned short d,
                        COB_tt_Vector3* e, unsigned long f, unsigned short g, unsigned short h,
                        unsigned short i, unsigned short j, unsigned long k);
    void NavNodeBuildSilhouette(COB_tt_Layer* layer, unsigned short idx);
    void NavLayerLoad(unsigned char** s, COB_tt_Layer*& layer);
    void ElemDataLoad(unsigned char** s, COB_tt_Layer* layer);
    void NavWallLoad(unsigned char** s, COB_tt_Layer* layer);
    void NavNodeLoad(unsigned char** s, COB_tt_Layer* layer);
    void NavLinkLoad(unsigned char** s, COB_tt_Layer* layer);
    void NavRoutingDataCompute(unsigned long a);
    long Load(OBJ* obj, unsigned long id, void** pp);
    static void* p_Callback_LoadCOB(LOA_tt_Ref* ref);
    static COB* spo_GetNewCOBInstance(OBJ* obj, MDF* mdf);
    void SetCobType(unsigned short type, unsigned long flag);
    void NavDataLoad(unsigned char** s);
    void NavLayerInit(COB_tt_Layer* layer);
    void NavDynWallUpdate(unsigned short idx);
    void NavDynWallUpdate();
    void NavDynWallUpdate(COB_tt_Layer* layer, unsigned short idx);
    void NavDynDataDel(unsigned long flag);
    void NavLayerDestroy(unsigned short idx, unsigned long flag);
    void NavZoneFlagReset();
    static void NavPathDel(COB* self);
    void NavPathInvalidate();
    void NavDynWallDel(COB_tt_Layer* layer);
    void NavDynWallInvalidate(COB_tt_Layer* layer);
    void NavNodeExternalDel(COB_tt_Layer* layer);
    void NavNodeExternalInvalidate(COB_tt_Layer* layer);
    void NavLinkExternalDel(COB_tt_Layer* layer);
    void NavNodeDynDel(COB_tt_Layer* layer);
    void NavLinkDynDel(COB_tt_Layer* layer);
    void NavWallDel(COB_tt_Layer* layer);
    void NavLinkStaticDel(COB_tt_Layer* layer);
    void NavNodeStaticDel(COB_tt_Layer* layer);
    COB_tt_NavLink_* NavLinkGet(COB_tt_Layer* layer, unsigned short idx);
    long NavTriangleIsValid(unsigned long elem, unsigned long tri);
    COB_tt_NavNode_* NavNodeGet(COB_tt_Layer* layer, unsigned short idx);
    void NavNodeBufferAdd(COB_tt_Layer* layer, unsigned short idx);
    void NavLinkAdd(COB_tt_Layer* layer, unsigned short a, unsigned short b, unsigned long flags, unsigned long c,
                    float f, SCR* scr);
    long NavWallCutLink(COB_tt_Layer* layer, COB_tt_NavWall_* wall, COB_tt_NavLink_* link);
    void NavLinkDel(COB_tt_Layer* layer, unsigned short idx);
    void NavPathLinkDel(unsigned short layer, unsigned short link);
    void NavCutterAdd(COB_tt_Layer* layer, unsigned short wall, unsigned short link);
    void NavDynWallPathCheck(COB_tt_Layer* layer, unsigned short idx);
    unsigned short NavWallAdd(COB_tt_Layer* layer, unsigned short n);
    long NavMinkowski_Sum(COB_tt_Layer* layer, unsigned short wall, unsigned short n, COB_tt_Vector3* shape,
                          unsigned short count, MTH_tt_Vector3* verts, unsigned short* idx, unsigned long* ids);
    long NavBuildWallInfo(COB_tt_Layer* layer, unsigned short wall, float f, SCR* scr);
    char p00[0x04];
    unsigned long f04;                 // +0x04 flags (0x700000 set by p_Callback_LoadCOB)
    unsigned short u08;                // +0x08 loaded field count
    unsigned short u0A;                // +0x0A
    char p0C[0x18 - 0x0C];
    OBJ* obj;                          // +0x18
    char p1C[0x4];
    SnP_Reference* ref;               // +0x20
    K3D_geometric* shape;              // +0x24
    void* l28;                         // +0x28
    char p2C[0x34 - 0x2C];
    void* p34;                         // +0x34 resource slot
    void* p38;                         // +0x38 resource slot
    unsigned short u3C;                // +0x3C
    unsigned short u3E;                // +0x3E
    char p40[0x44 - 0x40];
    unsigned long p44;                 // +0x44
    unsigned long p48;                 // +0x48
    float f4C;                         // +0x4C
    float f50;                         // +0x50
    MTH_tt_Vector3 v54;                // +0x54
    unsigned long p60;                 // +0x60
    COB_tt_Blk_* p64;                  // +0x64
    char p68[0x6C - 0x68];
    unsigned short u6C;                // +0x6C layer count
    COB_tt_Layer** p70;                // +0x70 layer table
    char p74[0x78 - 0x74];
    COB_tt_Grp_* p78;                  // +0x78
};

extern "C" long fn_800312A4(unsigned long id, void** pp, void* (*cb)(LOA_tt_Ref*), OBJ* obj, long flag);
extern "C" void* fn_8003101C(void* loader, LOA_tt_Ref* ref, unsigned long* size, long a, long b, long c);
extern "C" void* fn_801216E8(void* self, void* cur, unsigned long p);
extern "C" void fn_801217E8(void* self, unsigned long size);
extern "C" unsigned long fn_8002CCDC(void* cur, long kind, long flags, long extra);
extern "C" float fn_8002CE54(void* cur, long kind, long flags);
extern "C" void fn_8002CE84(void* dst, void* cur, long kind, long flags);
extern "C" unsigned long fn_8002CD98(void* cur, long kind, long flags);
extern "C" unsigned short fn_8002CC1C(void* cur, long kind, long flags);
extern "C" void fn_8002DD9C(void* obj, void* cur, long kind, long flags);
extern "C" void* fn_801396AC(LOA_tt_Ref* ref);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);     // realloc
extern "C" void fn_800279B0();
extern "C" void fn_8013E99C(COB* self, COB_tt_Layer* layer, unsigned short i, unsigned short j, unsigned long flags, unsigned long a, unsigned long b, float f);
extern void* lbl_8054DD80;             // resource loader

extern "C" void fn_80033584(MTH_tt_Vector3* dst, MTH_tt_Vector3* src);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern float lbl_8054F060;

// Mesh reaper state (gs_MeshReaper, lbl_804AC478 as the mode-0 instance), 0x5C bytes.
struct MeshReaper_ {
    MTH_tt_Vector3 v0;                 // +0x00 reached position
    MTH_tt_Vector3 v0C;                // +0x0C normal of the last triangle (world)
    MTH_tt_Vector3 v18;                // +0x18 normal of the triangle beyond the stop edge (world)
    char p24[0x28 - 0x24];
    long i28;
    char p2C[0x30 - 0x2C];
    unsigned long u30;                 // +0x30 element
    unsigned long u34;                 // +0x34 triangle
    char p38[0x44 - 0x38];
    COB* p44;                          // +0x44 hit COB
    char p48[0x54 - 0x48];
    unsigned long u54;                 // +0x54 edge data from COB_b_GetEdgeConnectedTriangle
    unsigned long u58;
};
struct MeshReaperParams_ {
    unsigned long u00;                 // +0x00 result when stopped at an element change
    unsigned long u04;                 // +0x04 stop at an element change
    unsigned long u08;                 // +0x08 result when stopped on a walkable triangle
    unsigned long u0C;                 // +0x0C stop on a walkable triangle
    unsigned long u10;                 // +0x10 result when stopped on a non-walkable triangle
    unsigned long u14;                 // +0x14 stop on a non-walkable triangle
    unsigned long u18;                 // +0x18 result when stopped at a material change (first id)
    unsigned long u1C;                 // +0x1C stop at a material change (first id)
    unsigned long u20;                 // +0x20 result when stopped at a material change (second id)
    unsigned long u24;                 // +0x24 stop at a material change (second id)
    char p28[0x2C - 0x28];
    float f2C;                         // +0x2C max normal z (slope test)
    unsigned long u30;                 // +0x30 result when stopped at a crease
    float f34;                         // +0x34 min dot of two adjacent triangle normals
    unsigned long u38;                 // +0x38 result when the distance limit is reached
    float f3C;                         // +0x3C distance limit (0 = none)
    unsigned long u40;                 // +0x40 result when the height limit is reached
    float f44;                         // +0x44 height limit (0 = none)
    char p48[0x4C - 0x48];
    float f4C;                         // +0x4C min normal z
    unsigned long u50;
    unsigned long u54;                 // +0x54 max number of triangles crossed
};
extern MeshReaper_ gs_MeshReaper;
extern MeshReaperParams_ gs_MeshReaperParams;
extern char lbl_804AC478[0x5C];
extern float lbl_8054F080;
extern float lbl_8054F0DC;

struct DYN_Report_ { COB* p0; MTH_tt_Vector3 v4; char p10[0xC8 - 0x10]; unsigned long uC8; unsigned long uCC; };
struct DYN { char p0[0x2C4]; float f2C4; DYN_Report_* pt_GetReport(unsigned long a, unsigned long b); };


struct K3D_geometric_tt_IT_ { unsigned short v[3]; unsigned short uv[3]; };   // 0xC-byte triangle
struct MTH_tt_TrMatrix { char p0[0x80]; MTH_tt_Vector3 t; char p8C[0x90 - 0x8C]; };
extern "C" MTH_tt_TrMatrix* fn_8006D108(OBJ* obj, long a, long b);
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* d, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddEqual(MTH_tt_Vector3* d, const MTH_tt_Vector3* v);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // d = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float k);                   // d = s * k
extern "C" float fn_8001B77C(const MTH_tt_Vector3* v);                                                // squared length
extern "C" float fn_80016250(float f);                                                                 // fabs
long COB_Mesh_FindEdgeABInFollowDirection(const MTH_tt_Vector3* pos, const MTH_tt_Vector3* dir,
                                          const MTH_tt_Vector3* up, unsigned short i0, unsigned short i1,
                                          unsigned short i2, MTH_tt_Vector3** pa, MTH_tt_Vector3** pb,
                                          MTH_tt_Vector3** pc, unsigned long ea, unsigned long eb, float* t,
                                          unsigned long* edge, unsigned char first);
long COB_b_GetEdgeConnectedTriangle(unsigned long* elem, unsigned long* tri, unsigned long edge, OBJ* obj,
                                    K3D_geometric* shape, unsigned long* nElem, unsigned long* nTri,
                                    K3D_geometric_tt_IT_** it, unsigned long* a, unsigned long* b);

// Local point of the object to world (object matrix rotation + translation).
inline void NL_ObjLocalToWorld(OBJ* obj, MTH_tt_Vector3* d, const MTH_tt_Vector3* s) {
    MTH_tt_TrMatrix* m = fn_8006D108(obj, 1, 1);
    MTH_TrMatrixVec3Transform(d, m, s);
    MTH_Vec3AddEqual(d, &m->t);
}

// Paired-single vector copy through allocated registers (MTH_M_VecCopy uses f0 only).
#define NL_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s);     register float _b, _a; asm { psq_l _a, 0(_s), 0, 0; psq_st _a, 0(_d), 0, 0; psq_l _b, 8(_s), 1, 0;     psq_st _b, 8(_d), 1, 0 } }

// Single compiler-allocated temp (the hard-coded f0 of MTH_M_VecCopy keeps the compiler's own floats out of f0).
#define NL_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
void MTH_Vec3Copy(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
void COB_Mesh_BarycentricData(const MTH_tt_Vector3* pos, MTH_tt_Vector3* ax, MTH_tt_Vector3* ay, MTH_tt_Vector3* n,
                              MTH_tt_Vector3* a2, MTH_tt_Vector3* b2, MTH_tt_Vector3* c2, MTH_tt_Vector3** pa,
                              MTH_tt_Vector3** pb, MTH_tt_Vector3** pc, MTH_tt_Vector3* p, MTH_tt_Vector3* d,
                              const MTH_tt_Vector3* v1, const MTH_tt_Vector3* v2);
void COB_ComputeAlphaBeta(MTH_tt_Vector3* edge, MTH_tt_Vector3* org, MTH_tt_Vector3* p, MTH_tt_Vector3* d,
                          float* beta, float* alpha, unsigned long flags);

// Edge choice: the larger alpha wins, the smaller one when the alphas were flipped (all behind) after the
// first step.
#define COB_EDGE_BETTER(x, y) ((flip && !first) ? ((x) < (y)) : ((x) > (y)))

// Finds the edge of triangle (i0, i1, i2) = (*pa, *pb, *pc) crossed when moving from pos along the plane of dir
// and up, skipping the entry edge (ea, eb). Returns 1 with *edge = 0 (AB), 1 (AC: *pb = *pc) or 2 (BC: *pa = *pb,
// *pb = *pc) and *t = position on the edge; 0 with *edge = -1 when no edge is crossed.
long COB_Mesh_FindEdgeABInFollowDirection(const MTH_tt_Vector3* pos, const MTH_tt_Vector3* dir,
                                          const MTH_tt_Vector3* up, unsigned short i0, unsigned short i1,
                                          unsigned short i2, MTH_tt_Vector3** pa, MTH_tt_Vector3** pb,
                                          MTH_tt_Vector3** pc, unsigned long ea, unsigned long eb, float* t,
                                          unsigned long* edge, unsigned char first) {
    MTH_tt_Vector3 e0;
    MTH_tt_Vector3 e1;
    MTH_tt_Vector3 A2;
    MTH_tt_Vector3 B2;
    MTH_tt_Vector3 C2;
    MTH_tt_Vector3 e2;
    MTH_tt_Vector3 ax;
    MTH_tt_Vector3 ay;
    MTH_tt_Vector3 nrm;
    MTH_tt_Vector3 p;
    MTH_tt_Vector3 d;
    MTH_tt_Vector3 q;
    float b0;
    float b1;
    float b2;
    float a0;
    float a1;
    float a2;
    const MTH_tt_Vector3* v1;
    long flip;
    float dd;
    float dz;
    if (edge != 0) {
        *edge = 0;
    }
    fn_80010CE0(&e0, *pb, *pa);
    fn_80010CE0(&e1, *pc, *pa);
    fn_80010CE0(&e2, *pc, *pb);
    MTH_Vec3CrossProduct(&nrm, &e0, &e1);
    fn_80033584(&ax, &e0);
    MTH_Vec3NormalizeEqual(&nrm);
    dd = fn_80016250(MTH_f32_Vec3DotProduct(&nrm, dir));
    if (fn_80016250(MTH_f32_Vec3DotProduct(&nrm, up)) < dd) {
        v1 = up;
    } else {
        v1 = dir;
        dir = up;
    }
    COB_Mesh_BarycentricData(pos, &ax, &ay, &nrm, &A2, &B2, &C2, pa, pb, pc, &p, &d, v1, dir);
    if (fn_80016250(MTH_f32_Vec3DotProduct(&nrm, dir)) < 0.001) {
        MTH_Vec3Copy(&p, &d);
        MTH_Vec3NormalizeEqual(&p);
    } else {
        dz = d.z;
        fn_80015FD4(&q, &d, (A2.z - p.z) / dz);
        MTH_Vec3AddEqual(&q, &p);
        MTH_Vec3Copy(&p, &q);
        MTH_Vec3NormalizeEqual(&p);
    }
    fn_80010CE0(&e0, &B2, &A2);
    fn_80010CE0(&e1, &C2, &A2);
    fn_80010CE0(&e2, &C2, &B2);
    a0 = -100000.0f;
    a1 = -100000.0f;
    a2 = -100000.0f;
    b0 = 0.0f;
    b1 = 0.0f;
    b2 = 0.0f;
    if (!((ea == i0 && eb == i1) || (ea == i1 && eb == i0))) {
        COB_ComputeAlphaBeta(&e0, &A2, &p, 0, &b0, &a0, 0);
    }
    if (!((ea == i0 && eb == i2) || (ea == i2 && eb == i0))) {
        COB_ComputeAlphaBeta(&e1, &A2, &p, 0, &b1, &a1, 0);
    }
    if (!((ea == i2 && eb == i1) || (ea == i1 && eb == i2))) {
        COB_ComputeAlphaBeta(&e2, &B2, &p, 0, &b2, &a2, 0);
    }
    if (-100000.0f == a0 && -100000.0f == a1 && -100000.0f == a2) {
        if (edge != 0) {
            *edge = -1;
        }
        if (t != 0) {
            *t = 0.0f;
        }
        return 0;
    }
    flip = 0;
    if (a0 < 0.0f && a1 < 0.0f && a2 < 0.0f) {
        if (-100000.0f != a0) {
            a0 *= -1.0f;
        }
        if (-100000.0f != a1) {
            a1 *= -1.0f;
        }
        if (-100000.0f != a2) {
            a2 *= -1.0f;
        }
        flip = 1;
    }
    if (a0 >= 0.0f && (a1 <= 0.0f || COB_EDGE_BETTER(a0, a1)) && (a2 <= 0.0f || COB_EDGE_BETTER(a0, a2))) {
        if (t != 0) {
            *t = b0;
        }
        return 1;
    }
    if (a1 >= 0.0f && (a0 <= 0.0f || COB_EDGE_BETTER(a1, a0)) && (a2 <= 0.0f || COB_EDGE_BETTER(a1, a2))) {
        if (edge != 0) {
            *edge |= 1;
        }
        *pb = *pc;
        if (t != 0) {
            *t = b1;
        }
        return 1;
    }
    if (a2 >= 0.0f && (a0 <= 0.0f || COB_EDGE_BETTER(a2, a0)) && (a1 <= 0.0f || COB_EDGE_BETTER(a2, a1))) {
        if (edge != 0) {
            *edge |= 2;
        }
        *pa = *pb;
        *pb = *pc;
        if (t != 0) {
            *t = b2;
        }
        return 1;
    }
    if (edge != 0) {
        *edge = -1;
    }
    if (t != 0) {
        *t = 0.0f;
    }
    return 0;
}

struct K3D_GeoMat_ { unsigned short m0; unsigned short m1; };          // per-triangle material ids
struct K3D_GeoMatList_ { char p0[4]; K3D_GeoMat_* mats; };              // 8 bytes per element

// NONMATCHING: 97.8% register allocation; logic verified. The loop is written with gotos and a second copy of
// the "next neighbour" latch: the target has that tail duplicated (a for/do loop gives one copy or a ctr loop).
// Crosses edge `edge` (0 = v0v1, 1 = v0v2, 2 = v1v2) of triangle (*elem, *tri): finds the adjacent triangle
// sharing both edge vertices and applies the reaper stop rules (element change, material ids, crease angle,
// slope). Moves *elem/*tri/*it to it and returns 1; returns 1 without moving when a rule stops with a non-zero
// result, 0 when a rule stops with a zero result or there is no neighbour (*elem = *tri = -1).
long COB_b_GetEdgeConnectedTriangle(unsigned long* elem, unsigned long* tri, unsigned long edge, OBJ* obj,
                                    K3D_geometric* shape, unsigned long* nElem, unsigned long* nTri,
                                    K3D_geometric_tt_IT_** it, unsigned long* ea, unsigned long* eb) {
    MTH_tt_Vector3 wn;
    MTH_tt_Vector3 vz;
    K3D_geometric_tt_IT_* cur;
    K3D_geometric_tt_IT_* nxt;
    K3D_GeoMat_* matB;
    MTH_tt_Vector3* n0;
    MTH_tt_Vector3* n1;
    K3D_GeoMat_* matA;
    K3D_GeoAdj_* adj;
    K3D_GeoElem_* el;
    K3D_GeoMatList_* ml;
    unsigned long e;
    unsigned long t;
    unsigned long k;
    unsigned long ne;
    unsigned long nt;
    unsigned short a;
    unsigned short b;
    unsigned short v0;
    unsigned short v1;
    unsigned short v2;
    long stop;
    long out;
    float d;
    if (it == 0 || *elem == -1 || *tri == -1) {
        return 0;
    }
    *it = 0;
    e = *elem;
    t = *tri;
    el = (K3D_GeoElem_*)shape->p60;
    ml = (K3D_GeoMatList_*)shape->u80;
    cur = (K3D_geometric_tt_IT_*)el[e].tri + t;
    if (ml != 0) {
        matA = &ml[e].mats[t];
    } else {
        matA = 0;
    }
    n0 = &el[e].normals[t];
    stop = 0;
    switch (edge) {
    case 0:
        a = cur->v[0];
        b = cur->v[1];
        break;
    case 1:
        a = cur->v[0];
        b = cur->v[2];
        break;
    case 2:
        a = cur->v[1];
        b = cur->v[2];
        break;
    default:
        return 0;
    }
    adj = &((K3D_GeoAdjList_*)shape->u6C)[e].adj[t];
    k = 0;
loop:
    nt = adj->tri[k];
    ne = adj->elem[k];
    if (ne != 0xFFFF && nt != -1) {
        goto found;
    }
    if (++k <= 2) {
        goto loop;
    }
    *elem = -1;
    *tri = -1;
    if (nElem != 0) {
        *nElem = -1;
    }
    if (nTri != 0) {
        *nTri = -1;
    }
    return 0;
found:
    nxt = (K3D_geometric_tt_IT_*)el[ne].tri + nt;
    if (ml != 0) {
        matB = &ml[ne].mats[nt];
    } else {
        matB = 0;
    }
    v0 = nxt->v[0];
    v1 = nxt->v[1];
    v2 = nxt->v[2];
    if (!(v0 == a || v1 == a || v2 == a)) {
        goto next2;
    }
    if (!(v0 == b || v1 == b || v2 == b)) {
        goto next2;
    }
    *ea = a;
    *eb = b;
    if (gs_MeshReaperParams.u04 != 0 && ne != *elem) {
        *elem = -1;
        *tri = -1;
        if (nElem != 0) {
            *nElem = ne;
        }
        if (nTri != 0) {
            *nTri = nt;
        }
        if (gs_MeshReaperParams.u00 == 0) {
            return 0;
        }
        stop = 1;
    }
    if (gs_MeshReaperParams.u1C != 0 && matA != 0 && matB != 0 && matA->m0 != matB->m0) {
        *elem = -1;
        *tri = -1;
        if (nElem != 0) {
            *nElem = ne;
        }
        if (nTri != 0) {
            *nTri = nt;
        }
        if (gs_MeshReaperParams.u18 == 0) {
            return 0;
        }
        stop = 1;
    }
    if (gs_MeshReaperParams.u24 != 0 && matA != 0 && matB != 0 && matA->m1 != matB->m1) {
        *elem = -1;
        *tri = -1;
        if (nElem != 0) {
            *nElem = ne;
        }
        if (nTri != 0) {
            *nTri = nt;
        }
        if (gs_MeshReaperParams.u20 == 0) {
            return 0;
        }
        stop = 1;
    }
    n1 = &((K3D_GeoElem_*)shape->p60)[ne].normals[nt];
    if (MTH_f32_Vec3DotProduct(n0, n1) < gs_MeshReaperParams.f34) {
        if (nElem != 0) {
            *nElem = ne;
        }
        if (nTri != 0) {
            *nTri = nt;
        }
        if (gs_MeshReaperParams.u30 == 0) {
            return 0;
        }
        stop = 1;
    }
    MTH_TrMatrixVec3Transform(&wn, fn_8006D108(obj, 1, 1), n1);
    fn_80017540(&vz, 0.0f, 0.0f, 1.0f);
    d = MTH_f32_Vec3DotProduct(&vz, &wn);
    out = 0;
    if (d > gs_MeshReaperParams.f2C || d < gs_MeshReaperParams.f4C) {
        out = 1;
    }
    if (gs_MeshReaperParams.u14 != 0 && out != 0) {
        if (nElem != 0) {
            *nElem = ne;
        }
        if (nTri != 0) {
            *nTri = nt;
        }
        if (gs_MeshReaperParams.u10 == 0) {
            return 0;
        }
        stop = 1;
    }
    if (gs_MeshReaperParams.u0C != 0 && out == 0) {
        if (nElem != 0) {
            *nElem = ne;
        }
        if (nTri != 0) {
            *nTri = nt;
        }
        if (gs_MeshReaperParams.u08 == 0) {
            return 0;
        }
        stop = 1;
    }
    if (stop != 0) {
        return 1;
    }
    *elem = ne;
    *tri = nt;
    *it = nxt;
    return 1;

next2:
    if (++k <= 2) {
        goto loop;
    }
    *elem = -1;
    *tri = -1;
    if (nElem != 0) {
        *nElem = -1;
    }
    if (nTri != 0) {
        *nTri = -1;
    }
    return 0;
}

// NONMATCHING: 98.2% scheduling of the entry vector copy and register allocation; logic verified
// Mesh reaper walk: from pos on triangle (elem, tri) of the shape, follows dir across the mesh triangle by
// triangle (COB_Mesh_FindEdgeABInFollowDirection / COB_b_GetEdgeConnectedTriangle) until a slope, distance or
// height limit of gs_MeshReaperParams stops it, and stores the result in gs_MeshReaper.
extern "C" long fn_8013B44C(OBJ* obj, MTH_tt_Vector3* pos, MTH_tt_Vector3* dir, MTH_tt_Vector3* up,
                            K3D_geometric* shape, unsigned long elem, unsigned long tri) {
    MTH_tt_Vector3 start;
    MTH_tt_Vector3 dv;
    MTH_tt_Vector3 cur;
    MTH_tt_Vector3 e1;
    MTH_tt_Vector3 e2;
    MTH_tt_Vector3 n;
    MTH_tt_Vector3 vz;
    MTH_tt_Vector3 A;
    MTH_tt_Vector3 B;
    MTH_tt_Vector3 C;
    MTH_tt_Vector3 sv;
    MTH_tt_Vector3 tn;
    MTH_tt_Vector3 f1;
    MTH_tt_Vector3 f2;
    MTH_tt_Vector3 n2;
    K3D_geometric_tt_IT_* it;
    MTH_tt_Vector3* pa;
    MTH_tt_Vector3* pb;
    MTH_tt_Vector3* pc;
    unsigned long nTri;
    unsigned long nElem;
    unsigned long ea;
    unsigned long eb;
    float t;
    unsigned long edge;
    K3D_geometric_tt_IT_* last;
    long stop;
    long ret;
    unsigned short ia;
    unsigned short ib;
    unsigned char step;
    MTH_tt_Vector3* verts;
    MTH_tt_TrMatrix* m;
    long out;
    float d;
    NL_VecCopy(&cur, pos);
    if (shape == 0) {
        return 0;
    }
    if (shape->u6C == 0) {
        shape->ProximityComputeFast();
    }
    it = (K3D_geometric_tt_IT_*)((K3D_GeoElem_*)shape->p60)[elem].tri + tri;
    last = 0;
    stop = 0;
    if (gs_MeshReaperParams.u14 != 0 || gs_MeshReaperParams.u0C != 0) {
        MTH_TrMatrixVec3Transform(&tn, fn_8006D108(obj, 1, 1), &((K3D_GeoElem_*)shape->p60)[elem].normals[tri]);
        fn_80017540(&vz, 0.0f, 0.0f, 1.0f);
        d = MTH_f32_Vec3DotProduct(&vz, &tn);
        out = 0;
        if (d > gs_MeshReaperParams.f2C || d < gs_MeshReaperParams.f4C) {
            out = 1;
        }
        if (out != 0 && gs_MeshReaperParams.u14 != 0) {
            NL_VecCopy(&gs_MeshReaper.v0, &cur);
            NL_VecCopy(&gs_MeshReaper.v0C, &tn);
            NL_VecCopy(&gs_MeshReaper.v18, &tn);
            gs_MeshReaper.u30 = elem;
            gs_MeshReaper.u34 = tri;
            if (gs_MeshReaperParams.u10 == 0) {
                return 0;
            }
            stop = 1;
        }
        if (out == 0 && gs_MeshReaperParams.u0C != 0) {
            NL_VecCopy(&gs_MeshReaper.v0, &cur);
            NL_VecCopy(&gs_MeshReaper.v0C, &tn);
            NL_VecCopy(&gs_MeshReaper.v18, &tn);
            gs_MeshReaper.u30 = elem;
            gs_MeshReaper.u34 = tri;
            if (gs_MeshReaperParams.u08 == 0) {
                return 0;
            }
            stop = 1;
        }
    }
    if (stop != 0) {
        return 1;
    }
    NL_VecCopy(&start, &cur);
    ia = 0xFFFF;
    ib = ia;
    step = 0;
    ret = 1;
    verts = (MTH_tt_Vector3*)shape->f28;
    nElem = -1;
    nTri = -1;
    ea = -1;
    eb = -1;
    do {
        if (gs_MeshReaperParams.f3C > 0.0f) {
            fn_80010CE0(&dv, &cur, &start);
            if (fn_8001B77C(&dv) > gs_MeshReaperParams.f3C * gs_MeshReaperParams.f3C) {
                ret = gs_MeshReaperParams.u38;
                it = 0;
                if (ret == 0) {
                    break;
                }
                stop = 1;
            }
        }
        if (gs_MeshReaperParams.f44 > 0.0f) {
            fn_80010CE0(&dv, &cur, &start);
            if (fn_80016250(dv.z) > gs_MeshReaperParams.f44) {
                it = 0;
                ret = gs_MeshReaperParams.u40;
                break;
            }
        }
        if (stop != 0) {
            break;
        }
        NL_VecCopy(&sv, &cur);
        NL_ObjLocalToWorld(obj, &A, &verts[it->v[0]]);
        NL_ObjLocalToWorld(obj, &B, &verts[it->v[1]]);
        NL_ObjLocalToWorld(obj, &C, &verts[it->v[2]]);
        pa = &A;
        pb = &B;
        pc = &C;
        fn_80010CE0(&e1, pb, pa);
        fn_80010CE0(&e2, pc, pa);
        MTH_Vec3CrossProduct(&n, &e1, &e2);
        fn_80033584(&n, &n);
        if (COB_Mesh_FindEdgeABInFollowDirection(&cur, dir, up, it->v[0], it->v[1], it->v[2], &pa, &pb, &pc,
                                                 ia, ib, &t, &edge, step) != 0) {
            if (edge & 0x80000000) {
                ia = 0xFFFF;
                ib = ia;
            } else {
                switch (edge & 0xFF) {
                case 0:
                    ia = it->v[0];
                    ib = it->v[1];
                    break;
                case 1:
                    ia = it->v[0];
                    ib = it->v[2];
                    break;
                case 2:
                    ia = it->v[1];
                    ib = it->v[2];
                    break;
                }
            }
            fn_80010CE0(&e1, pb, pa);
            fn_80015FD4(&cur, &e1, t);
            MTH_Vec3AddEqual(&cur, pa);
            last = it;
            switch (edge & 0xFF) {
            case 0:
                pa = &verts[last->v[0]];
                pb = &verts[last->v[1]];
                break;
            case 1:
                pa = &verts[last->v[0]];
                pb = &verts[last->v[2]];
                break;
            case 2:
                pa = &verts[last->v[1]];
                pb = &verts[last->v[2]];
                break;
            }
            if (gs_MeshReaperParams.f3C > 0.0f) {
                fn_80010CE0(&dv, &cur, &start);
                if (fn_8001B77C(&dv) > gs_MeshReaperParams.f3C * gs_MeshReaperParams.f3C) {
                    ret = gs_MeshReaperParams.u38;
                    it = 0;
                    if (ret == 0) {
                        break;
                    }
                    stop = 1;
                }
            }
            if (gs_MeshReaperParams.f44 > 0.0f) {
                fn_80010CE0(&dv, &cur, &start);
                if (fn_80016250(dv.z) > gs_MeshReaperParams.f44) {
                    ret = gs_MeshReaperParams.u40;
                    it = 0;
                    if (ret == 0) {
                        break;
                    }
                    stop = 1;
                }
            }
            ret = COB_b_GetEdgeConnectedTriangle(&elem, &tri, (unsigned char)edge, obj, shape, &nElem, &nTri, &it,
                                                 &ea, &eb);
            if (ret != 0 && stop != 0) {
                it = 0;
            }
        } else {
            it = 0;
        }
        step++;
        if (step == gs_MeshReaperParams.u54 - 1) {
            it = 0;
        }
        if (it == 0) {
            break;
        }
    } while (step < gs_MeshReaperParams.u54);
    if (it == 0 && last != 0) {
        pa = &verts[last->v[0]];
        pb = &verts[last->v[1]];
        pc = &verts[last->v[2]];
        fn_80010CE0(&f1, pb, pa);
        fn_80010CE0(&f2, pc, pa);
        MTH_Vec3CrossProduct(&n2, &f1, &f2);
        fn_80033584(&n2, &n2);
        MTH_TrMatrixVec3Transform(&gs_MeshReaper.v0C, fn_8006D108(obj, 1, 1), &n2);
        if (nElem != -1 && nTri != -1) {
            MTH_TrMatrixVec3Transform(&gs_MeshReaper.v18, fn_8006D108(obj, 1, 1),
                                      &((K3D_GeoElem_*)shape->p60)[nElem].normals[nTri]);
            gs_MeshReaper.u30 = nElem;
            gs_MeshReaper.u34 = nTri;
            gs_MeshReaper.u54 = ea;
            gs_MeshReaper.u58 = eb;
        } else {
            fn_80017540(&gs_MeshReaper.v18, 0.0f, 0.0f, 0.0f);
            gs_MeshReaper.u30 = elem;
            gs_MeshReaper.u34 = tri;
            gs_MeshReaper.u54 = -1;
            gs_MeshReaper.u58 = -1;
        }
        NL_VecCopy(&gs_MeshReaper.v0, &cur);
    } else {
        NL_VecCopy(&gs_MeshReaper.v0, &cur);
        fn_80017540(&gs_MeshReaper.v0C, 0.0f, 0.0f, 0.0f);
        fn_80017540(&gs_MeshReaper.v18, 0.0f, 0.0f, 0.0f);
        gs_MeshReaper.u30 = -1;
        gs_MeshReaper.u34 = -1;
        gs_MeshReaper.u54 = -1;
        gs_MeshReaper.u58 = -1;
        return 0;
    }
    return ret;
}


// Finds the mesh-reaper modifier of the object, updates the reaper parameters and starts a COB query.
extern "C" long fn_8013BD20(OBJ* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, unsigned long mode) {
    DYN* mod;
    DYN_Report_* rec;
    COB* cob;
    OBJ* owner;
    K3D_geometric* shape;
    unsigned long uC8;
    unsigned long uCC;
    unsigned long idx;
    unsigned long u;
    float f;
    if (mode != 1 && mode != 2) {
        return 0;
    }
    idx = obj->u32_ModifierFindByType(0x15, -1);
    if (idx != -1) {
        mod = (DYN*)*(void**)((char*)obj->p2C + idx * obj->u30);
    } else {
        mod = 0;
    }
    if (mod == 0) {
        return 0;
    }
    f = gs_MeshReaperParams.f2C;
    gs_MeshReaperParams.f2C = (-1.0f == f) ? (mod != 0 ? mod->f2C4 : 0.5f) : f;
    u = gs_MeshReaperParams.u50;
    u = (u == -1) ? 0 : u;
    if (mode == 1) {
        rec = mod->pt_GetReport(u, 2);
    } else {
        rec = mod->pt_GetReport(u, 1);
    }
    if (rec == 0 || rec->p0 == 0) {
        return 0;
    }
    NL_VecCopyR(a, &rec->v4);
    cob = rec->p0;
    owner = cob->obj;
    uC8 = rec->uC8;
    uCC = rec->uCC;
    shape = cob->shape;
    gs_MeshReaper.p44 = cob;
    gs_MeshReaper.i28 = -1;
    if (owner == 0) {
        return 0;
    }
    if (shape == 0 || uCC >= shape->u5C || uC8 >= *(unsigned long*)((char*)shape->p60 + uCC * 0x18)) {
        return 0;
    }
    return fn_8013B44C(owner, a, b, c, shape, uCC, uC8);
}

// Mesh-reaper query for mode 0 (lbl_804AC478) or 4 (gs_MeshReaper); other modes return 0.
extern "C" long fn_8013BEC4(void* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, unsigned long mode) {
    MeshReaper_* r;
    COB* cob;
    OBJ* owner;
    K3D_geometric* shape;
    unsigned long u30;
    unsigned long u34;
    float f;
    switch (mode) {
    default:
        return 0;
    case 0:
        r = (MeshReaper_*)lbl_804AC478;
        break;
    case 4:
        r = &gs_MeshReaper;
        break;
    }
    if (r->p44 == 0) {
        return 0;
    }
    f = gs_MeshReaperParams.f2C;
    gs_MeshReaperParams.f2C = (-1.0f == f) ? 0.5f : f;
    NL_VecCopyR(a, &r->v0);
    cob = r->p44;
    u34 = r->u34;
    owner = cob->obj;
    u30 = r->u30;
    gs_MeshReaper.p44 = cob;
    shape = 0;
    if ((long)cob->u0A == 0x14) {
        gs_MeshReaper.i28 = -1;
        shape = cob->shape;
    }
    if (owner == 0) {
        return 0;
    }
    if (shape == 0 || u30 >= shape->u5C || u34 >= *(unsigned long*)((char*)shape->p60 + u30 * 0x18)) {
        return 0;
    }
    return fn_8013B44C(owner, a, b, c, shape, u30, u34);
}

// Mesh-reaper query dispatcher: copies the two input vectors, clears the output and runs the query of the mode.
extern "C" long fn_8013BFBC(OBJ* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, unsigned long mode) {
    MTH_tt_Vector3 sp14;
    MTH_tt_Vector3 sp8;
    long ret;
    fn_80033584(&sp14, b);
    fn_80033584(&sp8, c);
    fn_80017540(a, lbl_8054F060, lbl_8054F060, lbl_8054F060);
    ret = 0;
    switch (mode) {
    case 0:
    case 4:
        ret = fn_8013BEC4(obj, a, &sp14, &sp8, mode);
        break;
    case 1:
    case 2:
        ret = fn_8013BD20(obj, a, &sp14, &sp8, mode);
        break;
    case 3:
        ret = 0;
        break;
    }
    return ret;
}

extern "C" long fn_8013C08C() { return 1; }
extern "C" unsigned long fn_8013C094() { return 0x4050; }

// Load callback (LOA): reads the COB record stream of a loaded resource into a new COB instance.
void* COB::p_Callback_LoadCOB(LOA_tt_Ref* ref) {
    unsigned char* cur;
    unsigned long size;
    COB* self;
    unsigned long id;
    cur = (unsigned char*)fn_8003101C(lbl_8054DD80, ref, &size, 0, 0, -1);
    if (cur == 0) {
        return 0;
    }
    self = spo_GetNewCOBInstance((OBJ*)((unsigned long*)ref)[2], 0);
    cur = (unsigned char*)fn_801216E8(self, cur, ((unsigned long*)ref)[1]);
    if (cur == 0) {
        if (self != 0) {
            ((COB_virt_*)self)->vDelete(1);
        }
        return 0;
    }
    if (self->u08 >= 1) {
        fn_8002CCDC(&cur, 2, 0, 0);
    }
    id = fn_8002CCDC(&cur, 2, 0, 0);
    self->shape = 0;
    if (id != 0) {
        fn_800312A4(id, (void**)&self->shape, K3D_visual::p_Callback_LoadVisual, 0, 0);
    }
    if (self->u08 >= 0x19) {
        self->p60 = fn_8002CCDC(&cur, 2, 0, 0);
        if (self->p60 != 0) {
            self->f4C = fn_8002CE54(&cur, 2, 0);
            self->f50 = fn_8002CE54(&cur, 2, 0);
            fn_8002CE84(&self->v54, &cur, 2, 0);
            self->p44 = fn_8002CD98(&cur, 2, 0);
            self->p48 = fn_8002CD98(&cur, 2, 0);
        }
    }
    if (self->u08 >= 0x1a) {
        fn_8002DD9C(0, &cur, 1, 0);
    } else {
        self->l28 = 0;
    }
    if (self->u08 < 0x1b) {
        self->f04 |= 0x100000;
        self->f04 |= 0x200000;
        self->f04 |= 0x400000;
    }
    id = fn_8002CCDC(&cur, 2, 0, 0);
    if (id != 0) {
        fn_800312A4(id, &self->p34, fn_801396AC, 0, 0);
    }
    if (self->u08 >= 3) {
        id = fn_8002CCDC(&cur, 2, 0, 0);
        if (id != 0) {
            fn_800312A4(id, &self->p38, fn_801396AC, 0, 0);
        }
    }
    if (self->u08 >= 2) {
        self->u3C = fn_8002CC1C(&cur, 2, 0);
        self->u3E = fn_8002CC1C(&cur, 2, 0);
    } else {
        self->u3C = 0;
        self->u3E = 0;
    }
    self->SetCobType(self->u3C, 0);
    if (self->u08 >= 4) {
        self->NavDataLoad(&cur);
    }
    fn_801217E8(self, ((unsigned long*)ref)[1]);
    return self;
}

// Starts loading the COB data of an object: the callback is COB::p_Callback_LoadCOB.
long COB::Load(OBJ* obj, unsigned long id, void** pp) {
    fn_800312A4(id, pp, p_Callback_LoadCOB, obj, 0);
    return 1;
}


// NONMATCHING: 98.2% register allocation (target keeps result and obj in separate saved registers r29/r30, 252 bytes vs 256); logic verified
// Registers the object with the SnP sweep-and-prune manager when it is applyable, otherwise releases its reference.
long COB::RegisterToSnPIfApplyable() {
    long can;
    OBJ* o;
    unsigned long result;
    result = 0;
    can = ViD::b_OBJCanApply(lbl_8054DD84, (unsigned char*)obj);
    if (can != 0 && ref == 0) {
        ref = SnP_Manager::po_GetManager()->po_GetSnP(0)->po_GetFreeReference();
        o = obj;
        if (*(unsigned long*)((char*)o + 0x18) & 0x08000000) {
            fn_801109FC(o, 1, 1);
        }
        ref->SetPosOffset((const MTH_tt_Vector3*)(*(char**)o + 0x80));
        ref->SetOldPosOffset(OBJ_OldPos(obj));
        ref->p0 = obj;
        ref->p4 = this;
        result = 1;
    }
    if (can == 0 && ref != 0) {
        SnP_Manager::po_GetManager()->po_GetSnP(0)->DestroyRef(ref, 0);
        ref = 0;
    }
    return result;
}

// Finishes loading: registration, geometry processing and navigation setup.
void COB::AfterLoading() {
    RegisterToSnPIfApplyable();
    if (u3C == 1) {
        COB_tt_Owner_* owner = ((COB_tt_ObjCob_*)obj)->p80;
        if (owner->p54 == 0 || owner->p54 == this) {
            owner->p54 = this;
        }
    }
    if (u3C == 0) {
        if (shape != 0 && shape->u6C == 0) {
            shape->ProximityComputeFast();
        }
    }
    ProcessGeom();
    if (shape != 0) {
        shape->flags20 |= 0x10;
    }
    if (l28 != 0) {
        ((COB_tt_Ref_*)l28)->flags20 |= 0x10;
    }
    NavAfterLoading();
}

// NONMATCHING: 99.8% register of the block-offset accumulator (r30, target r29); logic verified
// Builds the navigation layer records from the shape and the COB block/group tables.
void COB::NavAfterLoading() {
    unsigned long size;
    unsigned long k;
    unsigned long j;
    unsigned long i;
    unsigned short acc;
    if (shape == 0) {
        return;
    }
    if (shape->u6C == 0) {
        shape->ProximityComputeFast();
    }
    if (u3C != 2) {
        NavDataDestroy(1, 1);
        return;
    }
    for (k = 0; k < u6C; k++) {
        for (j = 0; j < p70[k]->u02; j++) {
            p70[k]->p94[j].f20 = shape->f28;
        }
    }
    if (p64 != 0) {
        unsigned long* tbl;
        unsigned long idx;
        char* heap;
        acc = 0;
        size = shape->u5C << 1;
        tbl = fn_802CC540(0);
        heap = lbl_804A807C;
        idx = (tbl != 0) ? tbl[*(unsigned long*)(heap + 0x388)] : 0;
        p64->p4 = fn_800400DC(heap, size, *(void**)(heap + idx * 0x2c + 0x3c));
        for (k = 0; k < shape->u5C; k++) {
            *(unsigned short*)((char*)p64->p4 + k * 2) = acc;
            acc = (unsigned short)(acc + *(unsigned long*)((char*)shape->p60 + k * 0x18));
        }
        if (p64->u0 != acc) {
            NavRoutingDataCompute(1);
        }
    }
    if (p78 != 0) {
        for (i = 0; i < shape->u5C; i++) {
            for (unsigned long j = 0; j < ((K3D_GeoElem_*)shape->p60)[i].count; j++) {
                for (k = 0; k < p78->count; k++) {
                    if (((COB_tt_Mat_*)p78->p4 + k)->id == (unsigned short)shape->GMatID(1, i, j)) {
                        ((K3D_GeoAdjList_*)shape->u6C)[i].adj[j].mat = (unsigned short)k;
                    }
                }
            }
        }
    }
}

// Clears a navigation layer and sets its index fields to 0xFFFF (no entry).
void COB::NavLayerInit(COB_tt_Layer* layer) {
    memset(layer, 0, 0x9c);
    unsigned short none = 0xFFFF;
    layer->u0A = none;
    layer->u14 = none;
    layer->u1A = none;
    layer->u24 = none;
    layer->u2A = none;
}

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8013EE88(COB* self, COB_tt_Layer* layer);
extern unsigned long lbl_8054DEA4;
extern unsigned long lbl_8054DEA8;
extern unsigned long lbl_8054DEAC;

// Deletes all dynamic navigation data of every layer. flag != 0 deletes, otherwise invalidates.
void COB::NavDynDataDel(unsigned long flag) {
    unsigned short i;
    COB_tt_Layer* layer;
    NavZoneFlagReset();
    if (flag != 0) {
        NavPathDel(this);
    } else {
        NavPathInvalidate();
    }
    lbl_8054DEA4 = 0;
    i = 0;
    lbl_8054DEA8 = 0;
    lbl_8054DEAC = 0;
    while (i < u6C) {
        layer = p70[i];
        if (flag != 0) {
            NavDynWallDel(layer);
            NavNodeExternalDel(layer);
            NavLinkExternalDel(layer);
        } else {
            NavDynWallInvalidate(layer);
            NavNodeExternalInvalidate(layer);
            fn_8013EE88(this, layer);
        }
        NavNodeDynDel(layer);
        NavLinkDynDel(layer);
        i++;
    }
}

// Frees one navigation layer: wall, static links and nodes, then its entry lists; frees the record if flag != 0.
void COB::NavLayerDestroy(unsigned short idx, unsigned long flag) {
    unsigned long i;
    unsigned long j;
    COB_tt_Layer* layer;
    layer = p70[idx];
    if (layer->u02 != 0) {
        NavWallDel(layer);
        NavLinkStaticDel(layer);
        NavNodeStaticDel(layer);
        for (i = 0; i < layer->u74; i++) {
            for (j = 0; j < layer->p78[i].count; j++) {
                COB_tt_Ent_* e = layer->p78[i].list[j];
                if (e != 0) {
                    if (e->p0C != 0) {
                        fn_800403C4(lbl_804A807C, e->p0C);
                    }
                    if (layer->p78[i].list[j]->p10 != 0) {
                        fn_800403C4(lbl_804A807C, layer->p78[i].list[j]->p10);
                    }
                    if (layer->p78[i].list[j]->p14 != 0) {
                        fn_800403C4(lbl_804A807C, layer->p78[i].list[j]->p14);
                    }
                    fn_800403C4(lbl_804A807C, layer->p78[i].list[j]);
                }
            }
            fn_800403C4(lbl_804A807C, layer->p78[i].list);
        }
        fn_800403C4(lbl_804A807C, layer->p78);
        layer->p78 = 0;
        layer->u74 = 0;
        if (flag != 0) {
            fn_800403C4(lbl_804A807C, layer);
        }
    }
}

// Updates every dynamic wall of every layer. Defined before the ushort overload on purpose: the target
// calls it out of line from the ushort version and this one is the caller.
void COB::NavDynWallUpdate() {
    for (unsigned short i = 0; i < u6C; i++) {
        NavDynWallUpdate(i);
    }
}

void COB::NavDynWallUpdate(unsigned short idx) {
    unsigned short i;
    COB_tt_Layer* layer;
    layer = p70[idx];
    for (i = 0; i < layer->u08; i++) {
        NavDynWallUpdate(layer, i);
    }
}

// Builds the silhouette pairs of every node of a layer (two-node tests, wall ray casts).
extern "C" void fn_8013CB4C(COB* self, COB_tt_Layer* layer) {
    unsigned short i;
    unsigned short j;
    unsigned long bits;
    unsigned long c;
    COB_tt_NavNode_* ni;
    COB_tt_NavNode_* nj;
    fn_800279B0();
    self->NavPonderationSet(layer->u00, 1);
    for (i = 0; i < layer->u0C; i++) {
        ni = &layer->p7C[i];
        for (j = i + 1; j < layer->u0C; j++) {
            nj = &layer->p7C[j];
            bits = 0;
            c = self->NavNodeInSilhouetteZone(layer, ni, nj->p0);
            if (c == 0) {
                continue;
            }
            if (c == 2) {
                bits |= 1;
            }
            c = self->NavNodeInSilhouetteZone(layer, nj, ni->p0);
            if (c == 0) {
                continue;
            }
            if (c == 2) {
                bits |= 2;
            }
            if (self->NavWallRayCast(layer, ni->p0, ni->u18, ni->u0A, ni->u0C,
                                     nj->p0, nj->u18, nj->u0A, nj->u0C, 0xFFFF, 0xFFFF, 0x80) == 0) {
                fn_8013E99C(self, layer, i, j, bits, 0, 0, 0.0f);
            }
        }
        self->NavNodeBuildSilhouette(layer, i);
    }
}

extern unsigned short lbl_8054DEEC;   // pending wall-node buffer: count
extern unsigned short lbl_8054DEEE;   // capacity
extern unsigned short* lbl_8054DEF0;  // node indices
extern "C" void fn_801452B8(COB* self, COB_tt_Layer* layer, COB_tt_NavNode_* node, COB_tt_Vector3* pos);

// NONMATCHING: 96.9% register allocation (target keeps 0x80 in r18, one more saved register); logic verified
// Inserts dynamic wall idx of a layer in the navigation graph: links every wall node to the visible nodes
// (wall ray cast + silhouette tests), adds the nodes to the node buffer, then cuts or deletes the links crossed
// by the wall in every entry it covers, and checks the paths.
extern "C" void fn_8013CCD0(COB* self, COB_tt_Layer* layer, unsigned short idx) {
    COB_tt_DynWall_* wall;
    COB_tt_NavWall_* nw;
    unsigned short wallId;
    unsigned short i;
    unsigned short j;
    unsigned short* pi;
    COB_tt_NavNode_* ni;
    COB_tt_NavNode_* nj;
    COB_tt_NavNode_* na;
    COB_tt_NavNode_* nb;
    COB_tt_NavLink_* link;
    COB_tt_Ent_* ent;
    unsigned long id;
    unsigned long flags;
    unsigned long bits;
    unsigned long c;
    unsigned short li;
    long del;
    wall = &layer->p98[idx];
    nw = (COB_tt_NavWall_*)wall->wall;
    wallId = idx + layer->u02;
    for (i = 0; i < wall->u150; i++) {
        pi = &wall->u1E4[i];
        ni = self->NavNodeGet(layer, *pi);
        fn_801452B8(self, layer, ni, ni->p0);
        if (lbl_8054DEEC + 2 > lbl_8054DEEE) {
            lbl_8054DEEE = lbl_8054DEEE + 10;
            unsigned short* np;
            if (lbl_8054DEF0 != 0) {
                np = (unsigned short*)fn_800404E8(lbl_804A807C, lbl_8054DEF0, lbl_8054DEEE * 2);
                lbl_8054DEF0 = np;
            } else {
                np = (unsigned short*)fn_8001CBD8(lbl_804A807C, lbl_8054DEEE * 2);
                lbl_8054DEF0 = np;
            }
        }
        lbl_8054DEF0[lbl_8054DEEC++] = wall->u1E4[(i + 1) % wall->u150];
        lbl_8054DEF0[lbl_8054DEEC++] = wall->u1E4[(i + wall->u150 - 1) % wall->u150];
        for (j = 0; j < lbl_8054DEEC; j++) {
            nj = self->NavNodeGet(layer, lbl_8054DEF0[j]);
            flags = 0x80 | 2;
            if (nj->u14 & 0x10) {
                flags = 0x80;
            }
            if (self->NavWallRayCast(layer, ni->p0, ni->u18, ni->u0A, ni->u0C, nj->p0, nj->u18, nj->u0A, nj->u0C,
                                     wallId, 0xFFFF, flags) != 0) {
                continue;
            }
            bits = 0;
            c = self->NavNodeInSilhouetteZone(layer, ni, nj->p0);
            if (c == 0) {
                continue;
            }
            if (c == 2) {
                bits |= 1;
            }
            if (nj->u0A != 0xFFFF) {
                c = self->NavNodeInSilhouetteZone(layer, nj, ni->p0);
                if (c == 0) {
                    continue;
                }
                if (c == 2) {
                    bits |= 2;
                }
            }
            self->NavLinkAdd(layer, *pi, lbl_8054DEF0[j], bits, 0, 0.0f, 0);
        }
    }
    for (i = 0; i < wall->u150; i++) {
        self->NavNodeBufferAdd(layer, wall->u1E4[i]);
    }
    for (i = 0; i < wall->u152; i++) {
        id = wall->p17C[i];
        ent = layer->p78[(unsigned char)id].list[id >> 8];
        if (ent == 0) {
            continue;
        }
        for (j = 0; j < ent->u08; j++) {
            li = ((unsigned short*)ent->p14)[j];
            link = self->NavLinkGet(layer, li);
            if (link->flags & 0x20) {
                continue;
            }
            link->flags |= 0x20;
            if (link->flags & 0x4) {
                continue;
            }
            na = self->NavNodeGet(layer, link->u0);
            if (na->u0A == wallId) {
                continue;
            }
            nb = self->NavNodeGet(layer, link->u2);
            if (nb->u0A == wallId) {
                continue;
            }
            if (self->NavWallCutLink(layer, nw, link) == 0) {
                continue;
            }
            del = 1;
            if ((wall->f13C & 0x4000) == 0) {
                del = 0;
            } else if (li < layer->u1C) {
                del = 0;
            } else if ((na->u14 & 0x10) || (nb->u14 & 0x10)) {
                if (na->u0A != 0xFFFF && na->u0A < layer->u02) {
                    del = 0;
                } else if (nb->u0A != 0xFFFF && nb->u0A < layer->u02) {
                    del = 0;
                }
            }
            if (del != 0) {
                self->NavLinkDel(layer, li);
                self->NavPathLinkDel(layer->u00, li);
            } else {
                self->NavCutterAdd(layer, wallId, li);
            }
        }
    }
    for (i = 0; i < wall->u152; i++) {
        id = wall->p17C[i];
        ent = layer->p78[(unsigned char)id].list[id >> 8];
        if (ent == 0) {
            continue;
        }
        for (j = 0; j < ent->u08; j++) {
            self->NavLinkGet(layer, ((unsigned short*)ent->p14)[j])->flags &= ~0x20;
        }
    }
    self->NavDynWallPathCheck(layer, idx);
}


extern "C" long fn_80142268(COB* self, unsigned long elem, unsigned long tri, MTH_tt_Vector3* n);
extern "C" long fn_8014232C(COB* self, COB_tt_Layer* layer, unsigned long elem, unsigned long tri, MTH_tt_Vector3* n);

// NONMATCHING: 99.8% stack slots of two spilled temporaries swapped; logic verified
// Collects the border edges of the walkable triangles: every edge of a valid triangle whose neighbour is not
// walkable (or not walkable in the layer) is appended as a vertex pair to *verts, with (tri << 8 | elem) in *ids.
// The two arrays grow by 400 entries.
extern "C" void fn_8013D23C(COB* self, COB_tt_Layer* layer, unsigned short* count, unsigned short* cap,
                            unsigned short** verts, unsigned long** ids) {
    unsigned long i;
    unsigned long j;
    unsigned long k;
    unsigned long e8;
    K3D_GeoAdj_* adj;
    unsigned long id;
    unsigned short* tri;
    *count = 0;
    if (*cap == 0) {
        *cap = 400;
        *verts = (unsigned short*)fn_8001CBD8(lbl_804A807C, 400 * 2);
        *ids = (unsigned long*)fn_8001CBD8(lbl_804A807C, *cap * 4);
    }
    for (i = 0; i < self->shape->u5C; i++) {
        e8 = (unsigned char)i;
        for (j = 0; j < ((K3D_GeoElem_*)self->shape->p60)[i].count; j++) {
            if (self->NavTriangleIsValid(i, j) == 0) {
                continue;
            }
            id = (j << 8) | e8;
            adj = &((K3D_GeoAdjList_*)self->shape->u6C)[i].adj[j];
            tri = &((K3D_GeoElem_*)self->shape->p60)[i].tri[j * 6];
            for (k = 0; k < 3; k++) {
                if (fn_80142268(self, adj->elem[k], adj->tri[k], &((K3D_GeoElem_*)self->shape->p60)[i].normals[j]) == 0 &&
                    (layer == 0 ||
                     fn_8014232C(self, layer, adj->elem[k], adj->tri[k], &((K3D_GeoElem_*)self->shape->p60)[i].normals[j]) != 0)) {
                    long need = *count + 2;
                    if (need > *cap) {
                        *cap = *cap + 400;
                        *verts = (unsigned short*)fn_800404E8(lbl_804A807C, *verts, *cap * 2);
                        *ids = (unsigned long*)fn_800404E8(lbl_804A807C, *ids, *cap * 4);
                    }
                    (*ids)[*count] = id;
                    (*verts)[(*count)++] = tri[k];
                    (*ids)[*count] = (*ids)[*count - 1];
                    (*verts)[(*count)++] = tri[(k + 1) % 3];
                }
            }
        }
    }
}

// NONMATCHING: 98.8% register numbering of the vertex temp and the id temp (r4/r0 swapped); logic verified
// Chains the border edges collected by fn_8013D23C (vertex pairs v[2e], v[2e+1], edge id per entry) into
// polylines, in place: each loop is a run of vertices, ids[p] = id of the edge p -> p+1. An edge starting at the
// chain end is appended; with close != 0 an edge ending at the chain start is prepended; otherwise a new chain
// starts. (*loops)[l] = first vertex of chain l, (*loops)[*nLoops] = end; the table grows by 50.
extern "C" void fn_8013D4D8(COB* self, unsigned short n, unsigned short* v, unsigned long* ids,
                            unsigned short* nLoops, unsigned short* cap, unsigned short** loops, long close) {
    unsigned short tv;
    long i;
    unsigned short k;
    unsigned long j;
    unsigned short w;
    unsigned long tid;
    if (*cap == 0) {
        *cap = 50;
        *loops = (unsigned short*)fn_8001CBD8(lbl_804A807C, 50 * 2);
    }
    *nLoops = 1;
    w = 2;
    (*loops)[0] = 0;
    for (i = 1; i < n - 2; i = (unsigned short)(i + 2)) {
        for (j = (unsigned short)(i + 1); j < n; j = (unsigned short)(j + 2)) {
            tv = v[j];
            if (v[w - 1] == tv) {
                tv = v[j + 1];
                v[j] = v[i + 1];
                v[j + 1] = v[i + 2];
                v[w] = tv;
                tid = ids[j + 1];
                ids[j] = ids[i + 1];
                ids[j + 1] = ids[i + 2];
                ids[w - 1] = tid;
                w++;
                break;
            }
            if (close != 0 && v[j + 1] == v[(*loops)[*nLoops - 1]]) {
                tid = ids[j];
                v[j] = v[i + 1];
                ids[j] = ids[i + 1];
                v[j + 1] = v[i + 2];
                ids[j + 1] = ids[i + 2];
                for (k = w; k > (*loops)[*nLoops - 1]; k--) {
                    v[k] = v[k - 1];
                    ids[k] = ids[k - 1];
                }
                v[k] = tv;
                w++;
                ids[k] = tid;
                break;
            }
        }
        if (j == n) {
            if (*nLoops + 1 > *cap) {
                *cap = *cap + 50;
                *loops = (unsigned short*)fn_800404E8(lbl_804A807C, *loops, *cap * 2);
            }
            (*loops)[(*nLoops)++] = w;
            v[w] = v[i + 1];
            ids[w++] = ids[i + 1];
            v[w] = v[i + 2];
            ids[w++] = ids[i + 2];
        }
    }
    (*loops)[*nLoops] = w;
}

// Ponderation table (lbl_804B2AF0): per-material weights and the material masks of the navigation build.
struct COB_tt_PondTbl_ {
    char p0[0x1C];
    float f1C[256];                    // +0x1C material weight: 0 = forbidden, 1 = free, else weighted
    unsigned long u41C[8];             // +0x41C materials currently walkable (bit per material)
    char p43C[0x4C0 - 0x43C];
    float f4C0;                        // +0x4C0 minimum walkable normal z (slope)
};
extern COB_tt_PondTbl_ lbl_804B2AF0;
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8014D394(COB* self, long a);
extern "C" void fn_80141C68(COB* self, COB_tt_Layer* layer);
extern "C" void fn_8013EF44(COB* self, COB_tt_Layer* layer);

// OptCosSin_0_2pi constants (paired-single sin/cos on [0, 2pi), see ViD_801320F8.cpp).
static const float sNL_Sgn1[2] = {1.0f, -1.0f};
static const float sNL_Sgn2[2] = {-1.0f, 1.0f};
static const float sNL_Lim[2] = {3.1415927f, 1.5707964f};
static const float sNL_Hi[2] = {0.00761f, 0.03705f};
static const float sNL_Lo[2] = {0.16605f, 0.4967f};
static const float sNL_One = 1.0f;
static const float sNL_MOne = -1.0f;
static const float sNL_Pi = 3.1415927f;
static const float sNL_HalfPi = 1.5707964f;
static const float sNL_3HalfPi = 4.712389f;

// NONMATCHING: 98.8% sin/cos asm block: target keeps the angle in f1 and the doubled angle in f8 (ours reuses f1), loop counter regs; logic verified block by block
// Builds (idx == 0xFFFF: finds or creates) the navigation layer for the current slope limit and actor radius:
// material masks from the ponderation table, walls from the border edges of the walkable triangles grown by an
// octagon of the radius (Minkowski sum), one pass for all walkable materials then one per weighted material,
// then silhouettes, links and dynamic walls. Returns the layer index, or -1 when nothing is walkable.
extern "C" long fn_8013D7A4(COB* self, unsigned short idx, float radius) {
    unsigned short count;
    unsigned short cap;
    unsigned short nLoops;
    unsigned short loopCap;
    unsigned short* verts;
    unsigned short* loops;
    unsigned long* ids;
    unsigned long hiMask[8];
    unsigned long loMask[8];
    COB_tt_Vector3 oct[8];
    unsigned short i;
    unsigned short l;
    COB_tt_Layer* layer;
    unsigned short mat;
    unsigned short b;
    unsigned short k;
    unsigned short w;
    unsigned short pass;
    long failed;
    long q;
    float f;
    if (self->shape->u6C == 0) {
        self->shape->ProximityComputeFast();
    }
    failed = 0;
    fn_800279B0();
    if (idx != 0xFFFF) {
        layer = self->p70[idx];
        radius = layer->f70;
        for (k = 0; k < 8; k++) {
            hiMask[k] = self->p70[idx]->u2C[k];
            loMask[k] = self->p70[idx]->u4C[k];
        }
        self->NavPonderationSet(idx, 1);
        self->NavLayerDestroy(idx, 0);
    } else {
        if (lbl_804B2AF0.f4C0 < 0.017f) {
            lbl_804B2AF0.f4C0 = 0.017f;
        }
        for (k = 0; k < 8; k++) {
            hiMask[k] = 0;
            loMask[k] = 0;
            for (b = 0; b < 32; b++) {
                f = lbl_804B2AF0.f1C[k * 32 + b];
                if (!f) {
                    hiMask[k] |= 1 << b;
                } else if (1.0f != f) {
                    loMask[k] |= 1 << b;
                }
            }
        }
        for (i = 0; i < self->u6C; i++) {
            if (lbl_804B2AF0.f4C0 == self->p70[i]->f6C && radius == self->p70[i]->f70) {
                for (k = 0; k < 8; k++) {
                    if (hiMask[k] != self->p70[i]->u2C[k]) {
                        break;
                    }
                }
                if (k == 8) {
                    return i;
                }
            }
        }
    }
    count = 0;
    cap = 0;
    verts = 0;
    ids = 0;
    fn_8013D23C(self, 0, &count, &cap, &verts, &ids);
    if (count == 0) {
        fn_800403C4(lbl_804A807C, verts);
        fn_800403C4(lbl_804A807C, ids);
        return -1;
    }
    fn_8014D394(self, 0);
    if (idx == 0xFFFF) {
        if (self->u6C != 0) {
            self->p70 = (COB_tt_Layer**)fn_800404E8(lbl_804A807C, self->p70, (self->u6C + 1) * 4);
        } else {
            self->p70 = (COB_tt_Layer**)fn_8001CBD8(lbl_804A807C, (self->u6C + 1) * 4);
        }
        idx = self->u6C++;
        self->p70[idx] = (COB_tt_Layer*)fn_8001CBD8(lbl_804A807C, 0x9c);
        layer = self->p70[idx];
        self->NavLayerInit(layer);
        layer->u00 = idx;
        layer->f6C = lbl_804B2AF0.f4C0;
        layer->f70 = radius;
        for (k = 0; k < 8; k++) {
            layer->u2C[k] = hiMask[k];
            layer->u4C[k] = loMask[k];
        }
    } else {
        layer = self->p70[idx];
    }
    layer->u74 = self->shape->u5C;
    layer->p78 = (COB_tt_EntList_*)fn_8001CBD8(lbl_804A807C, layer->u74 * 8);
    for (k = 0; k < self->shape->u5C; k++) {
        layer->p78[k].count = ((K3D_GeoElem_*)self->shape->p60)[k].count;
        layer->p78[k].list = (COB_tt_Ent_**)fn_8001CBD8(lbl_804A807C, layer->p78[k].count * 4);
        memset(layer->p78[k].list, 0, layer->p78[k].count * 4);
    }
    // octagon of the actor radius, in 0.01 units
    {
        register const float* pa = sNL_Lim;
        register const float* pb = sNL_Hi;
        register const float* pc = sNL_Lo;
        for (k = 0; k < 8; k++) {
            register float x = (float)k * 0.7853982f;
            register double hi, lo, pr, xx;
            float sn, co;
            asm {
                ps_merge00 xx, x, x
                psq_l pr, 0(pa), 0, 0
                psq_l hi, 0(pb), 0, 0
                psq_l lo, 0(pc), 0, 0
                lfs f31, sNL_One
                ps_cmpu0 cr0, xx, pr
                bgt gt_pi
                ps_cmpu1 cr1, xx, pr
                bgt cr1, gt_halfpi
                ps_mul pr, xx, xx
                ps_msub hi, hi, pr, lo
                ps_madd pr, hi, pr, f31
                ps_mul hi, pr, xx
                ps_merge01 hi, hi, pr
                b done
            gt_halfpi:
                lfs pr, sNL_HalfPi
                la r7, sNL_Sgn1
                ps_sub xx, xx, pr
                ps_sub xx, pr, xx
                ps_mul pr, xx, xx
                ps_msub hi, hi, pr, lo
                psq_l lo, 0(r7), 0, 0
                ps_madd pr, hi, pr, f31
                ps_mul hi, pr, xx
                ps_merge01 hi, hi, pr
                ps_mul hi, hi, lo
                b done
            gt_pi:
                lfs pr, sNL_3HalfPi
                ps_cmpu0 cr0, xx, pr
                bgt gt_3halfpi
                lfs pr, sNL_Pi
                ps_sub xx, xx, pr
                ps_mul pr, xx, xx
                ps_msub hi, hi, pr, lo
                lfs lo, sNL_MOne
                ps_madd pr, hi, pr, f31
                ps_mul hi, pr, xx
                ps_merge01 hi, hi, pr
                ps_mul hi, hi, lo
                b done
            gt_3halfpi:
                ps_sub xx, xx, pr
                lfs pr, sNL_HalfPi
                la r7, sNL_Sgn2
                ps_sub xx, pr, xx
                ps_mul pr, xx, xx
                ps_msub hi, hi, pr, lo
                psq_l lo, 0(r7), 0, 0
                ps_madd pr, hi, pr, f31
                ps_mul hi, pr, xx
                ps_merge01 hi, hi, pr
                ps_mul hi, hi, lo
            done:
                ps_merge10 xx, hi, hi
            }
            sn = hi;
            co = xx;
            oct[k].x = (short)(long)(100.0f * (co * radius));
            oct[k].y = (short)(long)(100.0f * (-sn * radius));
            oct[k].z = 0.0f;
        }
    }
    nLoops = 0;
    loopCap = 0;
    loops = 0;
    mat = 0xFFFF;
    pass = 0;
    while (mat == 0xFFFF || mat < 0x100) {
        fn_8013D4D8(self, count, verts, ids, &nLoops, &loopCap, &loops, pass);
        if (nLoops != 0) {
            for (l = 0; l < nLoops; l++) {
                count = loops[l + 1] - loops[l];
                w = self->NavWallAdd(layer, 10);
                if (mat != 0xFFFF) {
                    layer->p94[w].u08 |= 0x80;
                    layer->p94[w].u06 = mat;
                }
                if (self->NavMinkowski_Sum(layer, w, 8, oct, count, (MTH_tt_Vector3*)self->shape->f28,
                                           verts + loops[l], ids + loops[l]) != 0 &&
                    self->NavBuildWallInfo(layer, w, 0.3f, 0) == 0) {
                    failed = 1;
                    break;
                }
            }
        }
        if (mat != 0xFFFF) {
            q = mat >> 5;
            lbl_804B2AF0.u41C[q] &= ~(1 << (mat - q * 32));
        }
        for (mat++; mat < 0x100; mat++) {
            q = mat >> 5;
            if ((1 << (mat - q * 32)) & loMask[q]) {
                lbl_804B2AF0.u41C[q] |= 1 << (mat - q * 32);
                fn_8013D23C(self, layer, &count, &cap, &verts, &ids);
                if (count != 0) {
                    break;
                }
            }
        }
        pass++;
    }
    if (failed == 0) {
        fn_8013CB4C(self, layer);
    }
    fn_800403C4(lbl_804A807C, ids);
    fn_800403C4(lbl_804A807C, verts);
    fn_800403C4(lbl_804A807C, loops);
    fn_80141C68(self, layer);
    fn_8013EF44(self, layer);
    self->NavDynWallUpdate(idx);
    return idx;
}

// Reads one navigation layer record from the COB stream into a newly allocated layer.
void COB::NavLayerLoad(unsigned char** s, COB_tt_Layer*& layer) {
    unsigned long k;
    unsigned long k2;
    layer = (COB_tt_Layer*)fn_8001CBD8(lbl_804A807C, 0x9c);
    NavLayerInit(layer);
    layer->u00 = fn_8002CC1C(s, 2, 0);
    for (k = 0; k < 8; k++) {
        layer->u2C[k] = fn_8002CCDC(s, 2, 0, 0);
        layer->u4C[k] = 0;
    }
    if (u08 > 4) {
        for (k2 = 0; k2 < 8; k2++) {
            layer->u4C[k2] = fn_8002CCDC(s, 2, 0, 0);
            if (u08 < 6) {
                layer->u4C[k2] = 0;
            }
        }
    }
    layer->f6C = fn_8002CE54(s, 2, 0);
    if (layer->f6C < 0.017f) {
        layer->f6C = 0.017f;
    }
    layer->f70 = fn_8002CE54(s, 2, 0);
    ElemDataLoad(s, layer);
    NavWallLoad(s, layer);
    NavNodeLoad(s, layer);
    NavLinkLoad(s, layer);
}

// Static link lookup: index below u1C is a static link, the rest are dynamic links.
COB_tt_NavLink_* COB::NavLinkGet(COB_tt_Layer* layer, unsigned short idx) {
    if (idx < layer->u1C) {
        return &layer->p88[idx];
    }
    return &layer->p8C[idx - layer->u1C];
}
