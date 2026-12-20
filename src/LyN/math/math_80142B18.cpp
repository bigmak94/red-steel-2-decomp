// COB navigation: path pool, wall building (Minkowski sum, wall info), triangle walks and wall/link lists, engine
// functions 0x80142B18-0x80145F30 (packet D0289, part of a larger TU).
// Path pool lbl_804B2AC8: u0 active count, u2 record high-water mark, u4 active list head, u6 active list tail,
// u8 free list head, u14 (u32) = 3, u20 (u32) = 2, p24 record array (stride 0x58). Record: +0x00 owner COB, +0x0C layer
// index, +0x0E/+0x12 node indices, +0x10 first link, +0x14 next, +0x16 prev, +0x18 free-next / count, +0x24 flags
// (0x1 valid, 0x2 built, 0x8 free), +0x40 node index list (heap block), +0x44 link index list, +0x48 start point.
// Collision geometry (COB +0x24, K3D_geometric): +0x28 vertices, +0x60 triangle sets (0x18: +0x8 vertex index triples,
// +0xC face normals), +0x6C adjacency (8: +0x4 records of 0x1C = 3 neighbour triangles + 3 neighbour sets).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                     // engine heap
extern "C" void fn_800403C4(void* heap, void* p);
extern unsigned long lbl_8054DEB8;                   // path pool initialised flag
extern "C" void* fn_800404E8(void* heap, void* old, unsigned long size);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);

struct COB_tt_TriList_ {                             // triangle link list (u16 entries), 0x18 bytes
    unsigned short u0;
    unsigned short u2;
    unsigned short u4;
    unsigned short u6;
    unsigned short u8;                               // +0x08 count
    unsigned short uA;                               // +0x0A capacity
    unsigned long uC;
    unsigned long u10;
    unsigned short* p14;                             // +0x14 entries
};
struct COB_tt_TriEntry_ { char p0[4]; COB_tt_TriList_** p4; };   // 8 bytes
struct COB_tt_Vector3 { short x; short y; float z; };   // 8 bytes, layer point (x, y in 0.01 units)
struct COB_tt_NavNode_ {                             // 0x40-byte silhouette node (layer +0x7C)
    COB_tt_Vector3* pv;                              // +0x00 wall point
    char p4[0x06];
    unsigned short uA;                               // +0x0A wall index
    unsigned short uC;                               // +0x0C point index in the wall
    char pE[0x06];
    unsigned long flags14;                           // +0x14
    unsigned long u18;                               // +0x18 packed triangle (set | tri << 8)
    SCR* p1C;                                        // +0x1C
    char p20[0x20];
};
struct COB_tt_DynWall_ {                             // dynamic wall record (layer +0x98), 0x304 bytes
    char p0[0x150];
    unsigned short u150;                             // +0x150 node count
    unsigned short u152;                             // +0x152 triangle key count
    unsigned short u154;                             // +0x154 triangle key capacity
    char p156[0x17C - 0x156];
    unsigned long* p17C;                             // +0x17C triangle keys (set | tri << 8)
    char p180[0x1E0 - 0x180];
    unsigned long bits[1];                           // +0x1E0 wall bit array
    unsigned short u1E4[18];                         // +0x1E4 node indices
    unsigned short idx[18];                          // +0x208 wall point source indices
    float len[18];                                   // +0x22C wall edge lengths
    COB_tt_Vector3 pts[18];                          // +0x274 wall points
};
struct COB_tt_Layer {
    unsigned short u0;                               // +0x00 layer id
    unsigned short u2;                               // +0x02 static wall count
    char p4[0x08];
    unsigned short u0C;                              // +0x0C node count
    unsigned short u0E;                              // +0x0E node capacity
    char p10[0x78 - 0x10];
    COB_tt_TriEntry_* p78;                           // +0x78 tri table
    COB_tt_NavNode_* p7C;                            // +0x7C nodes (0x40 bytes)
    char p80[0x98 - 0x80];
    COB_tt_DynWall_* p98;                            // +0x98 dynamic walls
};
struct COB_tt_Q3ent_ { unsigned short id; unsigned short node; };
struct COB_tt_Q3node_ { char p0[0x18]; unsigned short u18; char p1A[0x02]; COB_tt_Q3ent_* p1C; };
struct COB_tt_Q3root_ { char p0[0x08]; COB_tt_Q3node_* p8; };
struct COB_tt_RecEnt_ { void* owner; unsigned short layer; unsigned short node; };   // 8-byte path/node records
extern unsigned short lbl_8054DEEC;
extern unsigned short lbl_8054DEEE;
extern unsigned short* lbl_8054DEF0;
extern unsigned long lbl_8054DEA8;
extern unsigned long lbl_8054DEAC;
extern unsigned long lbl_8054DEA0;
extern COB_tt_RecEnt_* lbl_8054DEB0;
extern float lbl_8054F158;
extern "C" void fn_80146E74(COB* self, COB_tt_Layer* layer, COB_tt_Vector3* v, unsigned long* a, unsigned long* b);
struct COB_tt_Path_ {                                // 0x58 bytes
    void* layer;                                     // +0x00 (a COB_tt_Layer*)
    char p04[0x08];
    unsigned short u0C;                              // +0x0C
    unsigned short u0E;                              // +0x0E
    unsigned short u10;                              // +0x10 first link
    unsigned short u12;                              // +0x12
    unsigned short u14;                              // +0x14 next in the active list
    unsigned short u16;                              // +0x16 prev in the active list
    unsigned short u18;                              // +0x18 next in the free list (node count while active)
    char p1A[0x0A];
    unsigned long flags24;                           // +0x24 (0x1 = valid, 0x8 = free)
    char p28[0x0C];
    unsigned long p34;                               // +0x34 (must be 0 to be read)
    char p38[0x08];
    unsigned short* p40;                             // +0x40 node index list (heap block)
    unsigned short* p44;                             // +0x44 link index list
    COB_tt_Vector3 v48;                              // +0x48 start point
    char p50[0x08];
};
struct COB_tt_PathPool_ {
    unsigned short u0;                               // +0x00 active count
    unsigned short u2;                               // +0x02 high-water mark
    unsigned short u4;                               // +0x04 active list head
    unsigned short u6;                               // +0x06 active list tail
    unsigned short u8;                               // +0x08 free list head
    char pA[0x02];
    unsigned long u0C;                               // +0x0C
    unsigned long u10;                               // +0x10
    unsigned long u14;                               // +0x14
    char p18[0x08];
    unsigned long u20;                               // +0x20
    COB_tt_Path_* p24;                               // +0x24 records
};
extern COB_tt_PathPool_ lbl_804B2AC8;


struct COB_tt_NavRef_ { char p0[0x14]; unsigned long u14; };   // +0x14 value passed to the ray cast
struct COB_tt_WallEnt_ { unsigned short c; unsigned short d; };    // 4-byte entry of a wall list
struct COB_tt_WallList_ {                            // 0x18 bytes, list A (flags & 0x81) and list B
    unsigned short u0;                               // +0x00 count B
    unsigned short u2;
    unsigned short u4;                               // +0x04 count A
    unsigned short u6;                               // +0x06 capacity A
    unsigned long u8;
    COB_tt_WallEnt_* pC;                             // +0x0C entries B
    COB_tt_WallEnt_* p10;                            // +0x10 entries A
    char p14[0x04];
};
struct COB_tt_Wall_ {                                // 0x24-byte wall record
    unsigned short u0;                               // +0x00 point count
    unsigned short u2;                               // +0x02 cut count
    unsigned short u4;                               // +0x04 cut capacity
    char p6[0x02];
    unsigned long flags8;                            // +0x08 (0x10, 0x100 = open wall)
    unsigned short* p0C;                             // +0x0C source index of each point
    unsigned short* p10;                             // +0x10 cuts
    unsigned long* p14;                              // +0x14 bit array
    float* p18;                                      // +0x18 edge lengths
    COB_tt_Vector3* pts;                             // +0x1C points
    MTH_tt_Vector3* p20;                             // +0x20 source points
};
struct COB_tt_NavLink_ {                             // 0x28-byte link record
    unsigned short u0;                               // +0x00 node A
    unsigned short u2;                               // +0x02 node B
    unsigned short u4;                               // +0x04 cut count
    unsigned short u6;                               // +0x06 cut capacity
    unsigned short u8;                               // +0x08 point count
    char pA[0x02];
    unsigned long flagsC;                            // +0x0C (0x4 = precomputed length, 0x8 = blocked)
    char p10[0x08];
    float f18;                                       // +0x18 length
    unsigned short* p1C;                             // +0x1C cuts
    unsigned long* p20;                              // +0x20 triangle per point (set | tri << 8)
    MTH_tt_Vector3* p24;                             // +0x24 points
};
extern "C" void* memset(void* d, int c, unsigned long n);
struct MTH_tt_TrMatrix { char pad[0x90]; };
struct ViD_tt_RayCast { char p0[0x24]; float dist; char p28[0x24]; unsigned long u4C; unsigned long u50; char p54[0x08]; };   // 0x5C bytes
class ViD { public: void InitRayCast(ViD_tt_RayCast* ray, unsigned long mask, MTH_tt_Vector3* from, unsigned long flags); };
struct INT_tt_RayCast;
class K3D_geometric {
public:
    long b_RayCast(MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, INT_tt_RayCast* r,
                   unsigned long* p1, unsigned long* p2, unsigned long* p3, unsigned long* p4,
                   unsigned long (*f1)(unsigned long), unsigned long (*f2)(unsigned long), unsigned long u, float f);
    unsigned short GMatID(unsigned long a, unsigned long b, unsigned long c);
};
extern void* lbl_8054DD84;
extern float lbl_8054FB30;
extern "C" void fn_80085184(void* m);

struct COB_tt_GeoTri_ { unsigned short v[3]; char p6[0x06]; };        // 0xC: vertex indices
struct COB_tt_GeoAdj_ { unsigned long tri[3]; unsigned short sub[3]; char p12[0x0A]; };   // 0x1C: neighbour per edge
struct COB_tt_GeoTriSet_ { char p0[0x08]; COB_tt_GeoTri_* tris; MTH_tt_Vector3* normals; char p10[0x08]; };   // 0x18
struct COB_tt_GeoAdjSet_ { char p0[0x04]; COB_tt_GeoAdj_* adj; };                     // 0x8
struct COB_tt_Geo_ {                                 // collision geometry (COB +0x24)
    char p0[0x28];
    MTH_tt_Vector3* verts;                           // +0x28 vertices
    char p2C[0x60 - 0x2C];
    COB_tt_GeoTriSet_* sets;                         // +0x60 triangle sets
    char p64[0x6C - 0x64];
    COB_tt_GeoAdjSet_* adj;                          // +0x6C adjacency per set
};
extern "C" float fn_80016250(float x);               // fabsf
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* v, float k);              // out = v * k
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

struct COB {
    char p0[0x18];
    COB_tt_NavRef_* p18;                             // +0x18
    char p1C[0x08];
    K3D_geometric* p24;                              // +0x24 geometry for the ray casts
    char p28[0x70 - 0x28];
    COB_tt_Layer** p70;                              // +0x70 layer table indexed by the path's u0C
    COB_tt_Q3root_* p74;                             // +0x74
    static void NavPathDel(unsigned short idx);
    static void NavPathDel(COB* self);
    static void NavPathDataInit();
    void NavNodeDel(COB_tt_Layer* layer, unsigned short node);
    void TriangleNavLinkAdd(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c);
    void TriangleNavLinkDel(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c);
    void NavNextTriGet(unsigned long& a, unsigned long& b, float f, MTH_tt_Vector3* c, MTH_tt_Vector3* d,
                       float& e, MTH_tt_Vector3* g);
    unsigned long NavTriangleIsValid(unsigned long a, unsigned long b);
    long NavBuildWallInfo(COB_tt_Layer* layer, unsigned short idx, float f, SCR* scr);
    long NavEdgeConvex(unsigned long a, unsigned long b, unsigned long v0, unsigned long v1, unsigned long v2);
    long NavMinkowski_Sum(COB_tt_Layer* layer, unsigned short idx, unsigned short nshape, COB_tt_Vector3* shape,
                          unsigned short npts, MTH_tt_Vector3* pts, unsigned short* order, unsigned long* tris);
    void NavWallDel(COB_tt_Layer* layer, unsigned short idx);
    unsigned short NavNodeAdd(COB_tt_Layer* layer, COB_tt_Vector3* v, unsigned long a, unsigned long b, unsigned short w,
                              unsigned short p, unsigned long flags, SCR* scr, unsigned short n);
    long NavTriGet(MTH_tt_Vector3* p, float f, unsigned long& a, unsigned long& b);
    void NavTriGet(COB_tt_Vector3* p, float f, unsigned long& a, unsigned long& b);
    COB_tt_Wall_* NavWallGet(COB_tt_Layer* layer, unsigned short idx);
    COB_tt_NavNode_* NavNodeGet(COB_tt_Layer* layer, unsigned short idx);
    int NavWallRayCast(COB_tt_Layer* layer, COB_tt_Vector3* from, unsigned long m, unsigned short p, unsigned short q,
                       COB_tt_Vector3* v, unsigned long w, unsigned short x, unsigned short y, unsigned short z,
                       unsigned short t, unsigned long f);
    int NavNodeInSilhouetteZone(COB_tt_Layer* layer, COB_tt_NavNode_* n, COB_tt_Vector3* v);
    int NavNodeInSilhouetteZone(COB_tt_Layer* layer, COB_tt_NavNode_* n, COB_tt_Vector3* v, unsigned short u);
    COB_tt_Q3node_* NavRecursiveQ3BoxGet(COB_tt_Q3node_* n, MTH_tt_Vector3* v);
    COB_tt_NavLink_* NavLinkGet(COB_tt_Layer* layer, unsigned short idx);
    void NavCutterDel(COB_tt_Layer* layer, unsigned short a, unsigned short b);
    void NavCutterAdd(COB_tt_Layer* layer, unsigned short a, unsigned short b);
    void TriangleWallAdd(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c, unsigned short d);
    void TriangleWallDel(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c);
};

void COB_Vec3Copy(COB_tt_Vector3* dst, const MTH_tt_Vector3* src);
void COB_Vec3Copy(MTH_tt_Vector3* dst, const COB_tt_Vector3* src);
void COB_Vec3Add(COB_tt_Vector3* out, const COB_tt_Vector3* a, const MTH_tt_Vector3* b);
int COB_Vec3Intersection(const COB_tt_Vector3* a, const COB_tt_Vector3* b, const COB_tt_Vector3* c,
                         const COB_tt_Vector3* d, COB_tt_Vector3* out);
float COB_f32_Vec3SqrNorm(const COB_tt_Vector3* v);
void COB_Vec3Sub(COB_tt_Vector3* out, const COB_tt_Vector3* a, const COB_tt_Vector3* b);
void COB_Vec3Copy(COB_tt_Vector3* dst, const COB_tt_Vector3* src);
float COB_f32_Vec3Norm(const COB_tt_Vector3* v);
extern "C" void* fn_80040290(void* heap, unsigned long size);   // temporary allocation
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void* fn_8006D108(void* key, long a, long b);
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
// Paired-single vector copy that loads both halves before storing (the scheduler may move code between them).
#define COB_M_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b;     register float _a; asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }
extern "C" float fn_80032FAC(float x);
// Paired-single vector copy through one scratch register (the compiler picks it, f0 stays available for its own floats).
#define COB_M_VecCopy1(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
inline void* COB_Alloc(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }
inline void* COB_Realloc(void* p, unsigned long n) { return fn_800404E8(lbl_804A807C, p, n); }

// Frees one path record: unlinks it from the active list, pushes it on the free list.
void COB::NavPathDel(unsigned short idx) {
    if (lbl_8054DEB8 != 0 && idx < lbl_804B2AC8.u2) {
        COB_tt_Path_* r = &lbl_804B2AC8.p24[idx];
        if ((r->flags24 & 0x8) == 0) {
            COB_tt_Layer* lay = ((COB*)r->layer)->p70[r->u0C];
            if (r->u0E != 0xFFFF) {
                ((COB*)r->layer)->NavNodeDel(lay, r->u0E);
            }
            if (r->u12 != 0xFFFF) {
                ((COB*)r->layer)->NavNodeDel(lay, r->u12);
            }
            fn_800403C4(lbl_804A807C, r->p40);
            r->p40 = 0;
            r->p44 = 0;
            r->u18 = lbl_804B2AC8.u8;
            lbl_804B2AC8.u8 = idx;
            if (lbl_804B2AC8.u4 == idx) {
                lbl_804B2AC8.u4 = r->u14;
            }
            if (lbl_804B2AC8.u6 == idx) {
                lbl_804B2AC8.u6 = r->u16;
            }
            if (r->u16 != 0xFFFF) {
                lbl_804B2AC8.p24[r->u16].u14 = r->u14;
            }
            if (r->u14 != 0xFFFF) {
                lbl_804B2AC8.p24[r->u14].u16 = r->u16;
            }
            r->u14 = 0xFFFF;
            r->u16 = 0xFFFF;
            --lbl_804B2AC8.u0;
            r->flags24 = 8;
        }
    }
}

// Frees every active path that belongs to this layer; the pool itself is released when the last path goes.
void COB::NavPathDel(COB* self) {
    if (lbl_804B2AC8.u0 != 0) {
        unsigned short i = lbl_804B2AC8.u4;
        while (i != 0xFFFF) {
            COB_tt_Path_* r = &lbl_804B2AC8.p24[i];
            unsigned short next = r->u14;
            if (r->layer == (void*)self) {
                COB::NavPathDel(i);
            }
            i = next;
        }
        if (lbl_804B2AC8.u0 == 0) {
            fn_800403C4(lbl_804A807C, lbl_804B2AC8.p24);
            lbl_8054DEB8 = 0;
            COB::NavPathDataInit();
        }
    }
}

// Resets the path pool (first use): all lists empty, the record table is allocated later.
void COB::NavPathDataInit() {
    if (lbl_8054DEB8 != 0) {
        return;
    }
    lbl_8054DEB8 = 1;
    lbl_804B2AC8.u4 = 0xFFFF;
    lbl_804B2AC8.u6 = 0xFFFF;
    lbl_804B2AC8.u8 = 0xFFFF;
    lbl_804B2AC8.u0 = 0;
    lbl_804B2AC8.u2 = 0;
    lbl_804B2AC8.p24 = 0;
    lbl_804B2AC8.u14 = 3;
    lbl_804B2AC8.u20 = 2;
    lbl_804B2AC8.u0C = 0;
    lbl_804B2AC8.u10 = 0;
}

// NONMATCHING: 96.8% float register allocation of the edge temporaries (logic verified)
// Next triangle crossed by the segment c -> d inside triangle (a, b) of the collision geometry: for each edge of the
// triangle, the 2D intersection parameter along the edge (t in [0, 1]) and along c -> d (e <= f); the hit point goes
// to g (g = d when no edge is crossed) and (a, b) becomes the neighbour across that edge, or -1 if it is not valid.
void COB::NavNextTriGet(unsigned long& a, unsigned long& b, float f, MTH_tt_Vector3* c, MTH_tt_Vector3* d,
                        float& e, MTH_tt_Vector3* g) {
    unsigned long i;
    float dx;
    float dy;
    COB_tt_GeoAdj_* adj;
    COB_tt_GeoTri_* tri;
    MTH_tt_Vector3* p;
    MTH_tt_Vector3* q;
    float px;
    float ey;
    float ex;
    float den;
    float inv;
    float py;
    float t;
    COB_M_VecCopy1(g, d);
    i = 0;
    dx = d->x - c->x;
    dy = d->y - c->y;
    tri = &((COB_tt_Geo_*)p24)->sets[a].tris[b];
    adj = &((COB_tt_Geo_*)p24)->adj[a].adj[b];
    do {
        switch ((unsigned short)i) {
        case 0:
            p = &((COB_tt_Geo_*)p24)->verts[tri->v[0]];
            q = &((COB_tt_Geo_*)p24)->verts[tri->v[1]];
            break;
        case 1:
            p = &((COB_tt_Geo_*)p24)->verts[tri->v[1]];
            q = &((COB_tt_Geo_*)p24)->verts[tri->v[2]];
            break;
        default:
            p = &((COB_tt_Geo_*)p24)->verts[tri->v[2]];
            q = &((COB_tt_Geo_*)p24)->verts[tri->v[0]];
            break;
        }
        px = p->x - c->x;
        py = p->y - c->y;
        ex = q->x - p->x;
        ey = q->y - p->y;
        den = dy * ex - ey * dx;
        if (den > 0.0 || fn_80016250(den) < 1e-7f) {
            continue;
        }
        inv = 1.0f / den;
        t = dx * py - dy * px;
        t *= inv;
        if (t < 0.0f || t > 1.0f) {
            continue;
        }
        e = ex * py - ey * px;
        e *= inv;
        if (e > f) {
            continue;
        }
        fn_80010CE0(g, q, p);
        fn_80015FD4(g, g, t);
        MTH_Vec3Add(g, g, p);
        if (NavTriangleIsValid(adj->sub[(unsigned short)i], adj->tri[(unsigned short)i]) != 0) {
            a = adj->sub[(unsigned short)i];
            b = adj->tri[(unsigned short)i];
        } else {
            a = -1;
            b = -1;
        }
        return;
    } while (++i < 3);
}

// Next triangle along a path, then the copies of the two wall points it returns (engine 0x801430D8).
extern "C" void fn_801430D8(COB* self, unsigned long* a, unsigned long* b, float f, COB_tt_Vector3* d,
                            COB_tt_Vector3* e, float* g, COB_tt_Vector3* h) {
    MTH_tt_Vector3 v20, v14, v8;
    COB_Vec3Copy(&v20, d);
    COB_Vec3Copy(&v14, e);
    self->NavNextTriGet(*a, *b, f, &v20, &v14, *g, &v8);
    COB_Vec3Copy(h, &v8);
}

// Layer point to float vector, scaled by 100 (the layer stores 0.01 units).
void COB_Vec3Copy(COB_tt_Vector3* dst, const MTH_tt_Vector3* src) {
    dst->x = (short)(src->x * 100.0f);
    dst->y = (short)(src->y * 100.0f);
    dst->z = src->z * 100.0f;
}

// The last (float) argument of both b_RayCast calls is never set in the original: the call just passes the f1 that the
// preceding COB_Vec3Copy call left behind. CodeWarrior only reproduces that when the copy is called through a float-returning
// alias of its mangled symbol; other compilers get a plain copy and a dummy 0.0f.
#ifdef __MWERKS__
extern "C" float COB_Vec3Copy__FP14MTH_tt_Vector3PC14COB_tt_Vector3(MTH_tt_Vector3* dst, const COB_tt_Vector3* src);
#define COB_Vec3CopyStale(d, s) COB_Vec3Copy__FP14MTH_tt_Vector3PC14COB_tt_Vector3(d, s)
#else
inline float COB_Vec3CopyStale(MTH_tt_Vector3* d, const COB_tt_Vector3* s) { COB_Vec3Copy(d, s); return 0.0f; }
#endif
// Builds the wall info of wall idx of the layer: finds the first wall point standing on a valid triangle (ray cast
// down from 0.1 above), then walks every wall edge: each point is snapped onto its triangle plane (z), convex corners
// become silhouette nodes (in the dynamic wall record, or appended to the layer node table), and the edge is walked
// across the triangles it crosses, registering the wall in each triangle's wall list. Always returns 1.
long COB::NavBuildWallInfo(COB_tt_Layer* layer, unsigned short idx, float f, SCR* scr) {
    COB_tt_Wall_* w;
    unsigned short start;
    long found;
    unsigned short i;
    unsigned short k;
    unsigned long prevA;
    unsigned short next;
    unsigned short prev;
    unsigned long ppA;
    unsigned long prevB;
    unsigned long ppB;
    COB_tt_DynWall_* dyn;
    w = NavWallGet(layer, idx);
    if (idx >= layer->u2) {
        dyn = &layer->p98[idx - layer->u2];
    } else {
        dyn = 0;
    }
    MTH_tt_TrMatrix m;
    ViD_tt_RayCast ray;
    MTH_tt_Vector3 pos;
    MTH_tt_Vector3 v;
    MTH_tt_Vector3 g;
    MTH_tt_Vector3 dir;
    COB_tt_Vector3 e1, e2;
    unsigned long ta, tb;
    float e;
    float unused;
    fn_80085184(&m);
    ((ViD*)lbl_8054DD84)->InitRayCast(&ray, 0, 0, 1);
    prevB = 0xFFFFFFFF;
    dir.x = 0.0f;
    prevA = 0xFFFFFFFF;
    found = 0;
    start = 0;
    dir.y = 0.0f;
    i = 0;
    dir.z = -1.0f;
    ray.dist = f;
    ta = 0xFFFFFFFF;
    tb = 0xFFFFFFFF;
    for (; i < w->u0; i++) {
        unused = COB_Vec3CopyStale(&pos, &w->pts[i]);
        ray.dist = f;
        pos.z += 0.1f;
        found = p24->b_RayCast(&m, &pos, &dir, (INT_tt_RayCast*)&ray, &ta, &tb, &ray.u4C, &ray.u50, 0, 0, p18->u14, unused);
        if (found != 0 && NavTriangleIsValid(ta, tb) != 0) {
            start = i;
            break;
        }
        found = 0;
    }
    if (found == 0) {
        return 1;
    }
    for (k = 0; k < w->u0; k++) {
        prev = (start + w->u0 - 1) % w->u0;
        next = (start + 1) % w->u0;
        if (tb == 0xFFFFFFFF) {
            unused = COB_Vec3CopyStale(&pos, &w->pts[start]);
            ray.dist = f;
            pos.z += 0.1f;
            if (p24->b_RayCast(&m, &pos, &dir, (INT_tt_RayCast*)&ray, &ta, &tb, &ray.u4C, &ray.u50, 0, 0, p18->u14, unused) == 0 ||
                NavTriangleIsValid(ta, tb) == 0) {
                if (prevB != 0xFFFFFFFF) {
                    COB_Vec3Copy(&v, &w->pts[start]);
                    fn_80010CE0(&pos, &((COB_tt_Geo_*)p24)->verts[((COB_tt_Geo_*)p24)->sets[prevA].tris[prevB].v[0]], &v);
                    e = MTH_f32_Vec3DotProduct(&pos, &((COB_tt_Geo_*)p24)->sets[prevA].normals[prevB]);
                    e = e / ((COB_tt_Geo_*)p24)->sets[prevA].normals[prevB].z;
                    w->pts[start].z = 100.0f * e + w->pts[start].z;
                }
                goto next_point;
            }
            if ((w->flags8 & 0x100) == 0 || prev != w->u0 - 1) {
                TriangleWallAdd(layer, ta, tb, idx, prev);
            }
        }
        COB_Vec3Copy(&v, &w->pts[start]);
        fn_80010CE0(&pos, &((COB_tt_Geo_*)p24)->verts[((COB_tt_Geo_*)p24)->sets[ta].tris[tb].v[0]], &v);
        e = MTH_f32_Vec3DotProduct(&pos, &((COB_tt_Geo_*)p24)->sets[ta].normals[tb]);
        e = e / ((COB_tt_Geo_*)p24)->sets[ta].normals[tb].z;
        w->pts[start].z = 100.0f * e + w->pts[start].z;
        if ((w->flags8 & 0x10) == 0 && ((w->flags8 & 0x100) == 0 || (start != 0 && start != w->u0 - 1))) {
            COB_Vec3Sub(&e1, &w->pts[next], &w->pts[start]);
            COB_Vec3Sub(&e2, &w->pts[start], &w->pts[prev]);
            if (e1.x * -e2.y + e1.y * e2.x < 0) {
                if (dyn != 0) {
                    if (dyn->u150 < 0x12) {
                        unsigned short node = NavNodeAdd(layer, &w->pts[start], ta, tb, idx, start, 0x10, scr, 0xFFFF);
                        dyn->u1E4[dyn->u150++] = node;
                    }
                } else {
                    if ((long)layer->u0C + 1 > (long)layer->u0E) {
                        unsigned short& cap = layer->u0E;
                        cap = cap + 500;
                        if (layer->p7C != 0) {
                            layer->p7C = (COB_tt_NavNode_*)fn_800404E8(lbl_804A807C, layer->p7C, cap << 6);
                        } else {
                            layer->p7C = (COB_tt_NavNode_*)fn_8001CBD8(lbl_804A807C, cap << 6);
                        }
                        memset(&layer->p7C[layer->u0C], 0, (cap - layer->u0C) << 6);
                    }
                    layer->p7C[layer->u0C].pv = &w->pts[start];
                    layer->p7C[layer->u0C].u18 = (unsigned char)ta | (tb << 8);
                    layer->p7C[layer->u0C].uA = idx;
                    layer->p7C[layer->u0C].uC = start;
                    layer->p7C[layer->u0C].p1C = scr;
                    layer->u0C++;
                }
            }
        }
        if ((w->flags8 & 0x100) == 0 || start != w->u0 - 1) {
            ppA = 0xFFFFFFFE;
            ppB = 0xFFFFFFFE;
            prevA = 0xFFFFFFFF;
            prevB = 0xFFFFFFFF;
            while (ta != 0xFFFFFFFF && (ta != prevA || tb != prevB) && (ta != ppA || tb != ppB)) {
                if (dyn != 0) {
                    unsigned long key = (unsigned char)ta | (tb << 8);
                    unsigned short n = dyn->u152;
                    unsigned short j;
                    unsigned long jj;
                    for (j = 0, jj = 0; jj < n; jj++, j++) {
                        if (key == dyn->p17C[j]) {
                            break;
                        }
                    }
                    if (j == n) {
                        if ((long)n + 1 > (long)dyn->u154) {
                            unsigned short& cap = dyn->u154;
                            cap = cap + 10;
                            if (dyn->p17C != 0) {
                                dyn->p17C = (unsigned long*)fn_800404E8(lbl_804A807C, dyn->p17C, cap * 4);
                            } else {
                                dyn->p17C = (unsigned long*)fn_8001CBD8(lbl_804A807C, cap * 4);
                            }
                        }
                        dyn->p17C[dyn->u152++] = key;
                    }
                }
                TriangleWallAdd(layer, ta, tb, idx, start);
                ppA = prevA;
                ppB = prevB;
                prevA = ta;
                prevB = tb;
                COB_Vec3Copy(&pos, &w->pts[start]);
                COB_Vec3Copy(&v, &w->pts[next]);
                NavNextTriGet(ta, tb, 1.0000001f, &pos, &v, e, &g);
            }
        }
    next_point:
        start = (start + 1) % w->u0;
    }
    return 1;
}

// NONMATCHING: 99.6% register allocation of the walk variables (3 of the callee-saved registers rotated)
// Tells whether the corner v0 -> v1 -> v2 of the collision mesh is convex as seen from the triangle (a, b): a
// clockwise turn (cross z < 0) is convex at once; otherwise the triangles around v1 are walked (through the edges
// that touch v1) until one contains v2, and the turn against the last edge decides. Returns 0 when the walk loops.
long COB::NavEdgeConvex(unsigned long a, unsigned long b, unsigned long v0, unsigned long v1, unsigned long v2) {
    MTH_tt_Vector3 e1;
    MTH_tt_Vector3 e2;
    MTH_tt_Vector3 cross;
    fn_80010CE0(&e1, &((COB_tt_Geo_*)p24)->verts[v1], &((COB_tt_Geo_*)p24)->verts[v0]);
    fn_80010CE0(&e2, &((COB_tt_Geo_*)p24)->verts[v2], &((COB_tt_Geo_*)p24)->verts[v1]);
    MTH_Vec3CrossProduct(&cross, &e1, &e2);
    if (cross.z < 0.0f) {
        return 1;
    }
    unsigned long j;
    unsigned long startA;
    long more;
    unsigned short na;
    unsigned long nb;
    unsigned long startB;
    unsigned long prevB;
    unsigned long prevA;
    COB_tt_GeoAdj_* adj;
    COB_tt_GeoTri_* tri;
    int k;
    COB_tt_Geo_* geo;
    unsigned short o;
    startB = 0xFFFFFFFF;
    startA = 0xFFFFFFFF;
    prevA = 0xFFFFFFFF;
    prevB = 0xFFFFFFFF;
    more = 1;
    while (more) {
        more = 0;
        if (startA == 0xFFFFFFFF) {
            startB = b;
            startA = a;
        } else if (a == startA && b == startB) {
            return 0;
        }
        geo = (COB_tt_Geo_*)p24;
        tri = &geo->sets[a].tris[b];
        for (k = 0; k < 3; k++) {
            if (v2 == tri->v[k]) {
                fn_80010CE0(&e2, &geo->verts[v2], &geo->verts[v1]);
                MTH_Vec3CrossProduct(&cross, &e1, &e2);
                return cross.z < 0.0f;
            }
        }
        adj = &geo->adj[a].adj[b];
        for (j = 0; j < 3; j++) {
            nb = adj->tri[j];
            na = adj->sub[j];
            if (NavTriangleIsValid(na, nb) != 0 && (nb != prevB || na != prevA)) {
                switch (j) {
                case 0:
                    o = tri->v[0];
                    if (o == v1) {
                        o = tri->v[1];
                    } else if (tri->v[1] != v1) {
                        continue;
                    }
                    break;
                case 1:
                    o = tri->v[1];
                    if (o == v1) {
                        o = tri->v[2];
                    } else if (tri->v[2] != v1) {
                        continue;
                    }
                    break;
                default:
                    o = tri->v[2];
                    if (o == v1) {
                        o = tri->v[0];
                    } else if (tri->v[0] != v1) {
                        continue;
                    }
                    break;
                }
                fn_80010CE0(&e2, &((COB_tt_Geo_*)p24)->verts[o], &((COB_tt_Geo_*)p24)->verts[v1]);
                MTH_Vec3CrossProduct(&cross, &e1, &e2);
                if (cross.z < 0.0f) {
                    return 1;
                }
                prevA = a;
                prevB = b;
                a = na;
                b = nb;
                more = 1;
                break;
            }
        }
    }
    return 1;
}

// NONMATCHING: 97.1% register allocation (logic verified block by block)
// Builds wall idx of the layer as the Minkowski sum of the path pts (npts points, optionally reordered by order[],
// closed when order[] starts and ends on the same point) with the convex shape (nshape points): for every edge the
// shape point farthest along the edge normal is kept, the corners between two edges get the shape points in between
// (only on convex corners, NavEdgeConvex on tris[]), and self-intersections of the outline are cut away. Dynamic walls
// (idx >= layer->u2) use the fixed 18-point buffers of their record. Returns 0 when a closed wall degenerates.
long COB::NavMinkowski_Sum(COB_tt_Layer* layer, unsigned short idx, unsigned short nshape, COB_tt_Vector3* shape,
                           unsigned short npts, MTH_tt_Vector3* pts, unsigned short* order, unsigned long* tris) {
    COB_tt_Vector3 d;
    COB_tt_Vector3 tmp;
    COB_tt_Vector3 e;
    COB_tt_Wall_* w = NavWallGet(layer, idx);
    unsigned short* best = (unsigned short*)fn_80040290(lbl_804A807C, npts * 2);
    long closed = 1;
    if (order != 0) {
        long same = order[0] == order[npts - 1];
        if (same) {
            npts = npts - 1;
        }
        if (!same) {
            closed = 0;
        }
    }
    w->u0 = 0;
    unsigned short cap = npts;
    long maxd = 0;
    long convex = 1;
    COB_tt_DynWall_* dyn;
    if (idx >= layer->u2) {
        dyn = &layer->p98[idx - layer->u2];
        w->pts = dyn->pts;
        w->p0C = dyn->idx;
        w->p18 = dyn->len;
        w->p14 = dyn->bits;
    } else {
        dyn = 0;
        w->p0C = (unsigned short*)fn_8001CBD8(lbl_804A807C, npts * 2);
        w->pts = (COB_tt_Vector3*)fn_8001CBD8(lbl_804A807C, npts * 8);
    }
    w->p20 = pts;
    if (closed == 0) {
        w->flags8 |= 0x100;
    }
    unsigned short i;
    for (i = 0; i < npts; i++) {
        unsigned short a = i;
        unsigned short b = (i + 1) % npts;
        if (order != 0) {
            a = order[i];
            b = order[b];
        }
        d.z = 100.0f * (pts[b].z - pts[a].z);
        d.y = (short)(100.0f * (pts[b].y - pts[a].y));
        d.x = (short)(100.0f * (pts[b].x - pts[a].x));
        long nx = -d.y;
        long ny = d.x;
        for (unsigned short k = 0; k < nshape; k++) {
            long dot = nx * shape[k].x + ny * shape[k].y;
            if (k == 0 || dot > maxd) {
                maxd = dot;
                best[i] = k;
            }
        }
    }
    if (closed == 0) {
        best[npts - 1] = best[npts - 2];
    }
    unsigned long last = 0xFFFFFFFF;
    long count = 0;
    if (closed != 0) {
        unsigned short k = best[npts - 1];
        while (k != best[0]) {
            count++;
            if (dyn == 0 && w->u0 + 1 > cap) {
                cap = (unsigned short)(cap + 10);
                w->p0C = (unsigned short*)fn_800404E8(lbl_804A807C, w->p0C, cap * 2);
                w->pts = (COB_tt_Vector3*)fn_800404E8(lbl_804A807C, w->pts, cap * 8);
            }
            if (order != 0) {
                w->p0C[w->u0] = order[0];
                COB_Vec3Add(&w->pts[w->u0], &shape[k], &pts[order[0]]);
            } else {
                w->p0C[w->u0] = 0;
                COB_Vec3Add(&w->pts[w->u0], &shape[k], &pts[0]);
            }
            w->u0++;
            k = (k + 1) % nshape;
        }
    }
    unsigned short n = npts;
    for (i = 0; i < n; i++) {
        unsigned short a = i;
        unsigned short k = best[i];
        unsigned short next = (i + 1) % n;
        unsigned short b = next;
        unsigned short c = (i + 2) % n;
        if (order != 0) {
            a = order[i];
            b = order[b];
            c = order[c];
        }
        if (dyn != 0) {
            if (w->u0 == 0x12) {
                break;
            }
        } else if (w->u0 + 1 > cap) {
            cap = (unsigned short)(cap + 10);
            w->p0C = (unsigned short*)fn_800404E8(lbl_804A807C, w->p0C, cap * 2);
            w->pts = (COB_tt_Vector3*)fn_800404E8(lbl_804A807C, w->pts, cap * 8);
        }
        w->p0C[w->u0] = a;
        COB_Vec3Add(&w->pts[w->u0], &shape[k], &pts[a]);
        w->u0++;
        if (last != 0xFFFFFFFF && w->u0 > last + 2) {
            for (long j = (long)last; j >= 1; j--) {
                if (COB_Vec3Intersection(&w->pts[w->u0 - 2], &w->pts[w->u0 - 1], &w->pts[j - 1], &w->pts[j], &tmp) != 0) {
                    COB_Vec3Copy(&w->pts[j], &tmp);
                    COB_Vec3Copy(&w->pts[j + 1], &w->pts[w->u0 - 1]);
                    last = 0xFFFFFFFF;
                    w->p0C[j + 1] = a;
                    w->u0 = (unsigned short)j + 2;
                    break;
                }
            }
        }
        if (closed == 0 && i == n - 1) {
            break;
        }
        if (tris != 0) {
            convex = NavEdgeConvex((unsigned char)tris[i], tris[i] >> 8, a, b, c);
        } else {
            convex = 1;
        }
        if (convex != 0 && i == n - 1) {
            break;
        }
        long flag = 0;
        while (k != best[next]) {
            if (i == n - 1) {
                break;
            }
            if (convex == 0) {
                flag = 1;
            }
            if (dyn != 0) {
                if (w->u0 == 0x12) {
                    break;
                }
            } else if (w->u0 + 1 > cap) {
                cap = (unsigned short)(cap + 10);
                w->p0C = (unsigned short*)fn_800404E8(lbl_804A807C, w->p0C, cap * 2);
                w->pts = (COB_tt_Vector3*)fn_800404E8(lbl_804A807C, w->pts, cap * 8);
            }
            w->p0C[w->u0] = b;
            COB_Vec3Add(&w->pts[w->u0], &shape[k], &pts[b]);
            w->u0++;
            if (last != 0xFFFFFFFF && w->u0 > last + 2) {
                for (long j = (long)last; j >= 1; j--) {
                    if (COB_Vec3Intersection(&w->pts[w->u0 - 2], &w->pts[w->u0 - 1], &w->pts[j - 1], &w->pts[j], &tmp) !=
                        0) {
                        COB_Vec3Copy(&w->pts[j], &tmp);
                        COB_Vec3Copy(&w->pts[j + 1], &w->pts[w->u0 - 1]);
                        last = 0xFFFFFFFF;
                        w->p0C[j + 1] = a;
                        w->u0 = (unsigned short)j + 2;
                        break;
                    }
                }
            }
            k = (k + 1) % nshape;
        }
        if (flag != 0) {
            last = w->u0 - 1;
        }
    }
    if (closed != 0 && last != 0xFFFFFFFF) {
        for (long j = last; j > count + 1; j--) {
            if (j < w->u0 - 1 &&
                COB_Vec3Intersection(&w->pts[0], &w->pts[w->u0 - 1], &w->pts[j - 1], &w->pts[j], &tmp) != 0) {
                COB_Vec3Copy(&w->pts[j], &tmp);
                w->u0 = (unsigned short)j + 1;
                break;
            }
        }
    }
    if (closed != 0 && convex == 0) {
        long j = w->u0 - 3;
        if (count + 1 <= j) {
            j = count + 1;
        }
        for (; j >= 0; j--) {
            if (COB_Vec3Intersection(&w->pts[0], &w->pts[w->u0 - 1], &w->pts[j], &w->pts[j + 1], &tmp) != 0) {
                COB_Vec3Copy(&w->pts[j], &tmp);
                break;
            }
        }
        while (j > 0 && w->u0 != 0) {
            j--;
            w->u0--;
            COB_Vec3Copy(&w->pts[j], &w->pts[w->u0]);
            w->p0C[j] = w->p0C[w->u0];
        }
    }
    fn_80040488(lbl_804A807C, best);
    if (closed != 0 && w->u0 < 3) {
        NavWallDel(layer, idx);
        return 0;
    }
    if (dyn == 0) {
        unsigned short words = (unsigned short)(w->u0 >> 5) + 1;
        w->p14 = (unsigned long*)fn_8001CBD8(lbl_804A807C, (words + w->u0) * 4);
        w->p18 = (float*)(w->p14 + words);
    }
    for (i = 0; i < w->u0; i++) {
        COB_Vec3Sub(&e, &w->pts[(i + 1) % w->u0], &w->pts[i]);
        e.z = 0.0f;
        w->p18[i] = 0.01f * COB_f32_Vec3Norm(&e);
    }
    return 1;
}

// Layer point a plus a float vector b scaled by 100.
void COB_Vec3Add(COB_tt_Vector3* out, const COB_tt_Vector3* a, const MTH_tt_Vector3* b) {
    out->x = a->x + (short)(b->x * 100.0f);
    out->y = a->y + (short)(b->y * 100.0f);
    out->z = b->z * 100.0f + a->z;
}

// Intersection of segment a-b with segment c-d in layer units (16-bit x, y, rounded to nearest); out->z is a "lerp"
// of a->z with itself (always a->z; probably meant b->z in the original).
int COB_Vec3Intersection(const COB_tt_Vector3* a, const COB_tt_Vector3* b, const COB_tt_Vector3* c,
                         const COB_tt_Vector3* d, COB_tt_Vector3* out) {
    short hiY;
    short loY;
    short hiX;
    short loX;
    int ex;
    int fx;
    int ey;
    int fy;
    int acx;
    int den;
    int acy;
    int tn;
    int un;
    int tx;
    int ty;
    int hx;
    int hy;
    ex = b->x - a->x;
    fx = c->x - d->x;
    if (ex < 0) {
        loX = b->x;
        hiX = a->x;
    } else {
        loX = a->x;
        hiX = b->x;
    }
    if (fx > 0) {
        if (hiX < d->x || c->x < loX) {
            return 0;
        }
    } else {
        if (hiX < c->x || d->x < loX) {
            return 0;
        }
    }
    ey = b->y - a->y;
    fy = c->y - d->y;
    if (ey < 0) {
        loY = b->y;
        hiY = a->y;
    } else {
        loY = a->y;
        hiY = b->y;
    }
    if (fy > 0) {
        if (hiY < d->y || c->y < loY) {
            return 0;
        }
    } else {
        if (hiY < c->y || d->y < loY) {
            return 0;
        }
    }
    den = ey * fx - ex * fy;
    if (den == 0) {
        return 0;
    }
    acx = a->x - c->x;
    acy = a->y - c->y;
    tn = fy * acx - fx * acy;
    if (den > 0) {
        if (tn < 0 || tn > den) {
            return 0;
        }
    } else {
        if (tn > 0 || tn < den) {
            return 0;
        }
    }
    un = ex * acy - ey * acx;
    if (den > 0) {
        if (un < 0 || un > den) {
            return 0;
        }
    } else {
        if (un > 0 || un < den) {
            return 0;
        }
    }
    tx = tn * ex;
    if ((tx >= 0 && den >= 0) || (tx < 0 && den < 0)) {
        hx = den / 2;
    } else {
        hx = -den / 2;
    }
    out->x = a->x + (short)((tx + hx) / den);
    ty = tn * ey;
    if ((ty >= 0 && den >= 0) || (ty < 0 && den < 0)) {
        hy = den / 2;
    } else {
        hy = -den / 2;
    }
    out->y = a->y + (short)((ty + hy) / den);
    int nx = out->x - a->x;
    int ny = out->y - a->y;
    float t = ((float)(nx * ex) + (float)(ny * ey)) / ((float)(ex * ex) + (float)(ey * ey));
    float za = a->z;
    out->z = (float)__fsel(t, (float)__fsel(t - 1.0f, za, (1.0f - t) * za + za * t), za);
    return 1;
}

// Length of a layer point: sqrt(sq) computed as sq * rsqrt(sq), 0 for a zero vector.
float COB_f32_Vec3Norm(const COB_tt_Vector3* v) {
    float sq = COB_f32_Vec3SqrNorm(v);
    float r = 0.0f;
    if (sq > 0.0f) {
        r = sq * fn_80032FAC(sq);
    }
    return r;
}

// Adds the pair (c, d) to the wall list of the triangle (a, b): list A when the wall has flags 0x81, else list B (engine 0x80144B7C).
void COB::TriangleWallAdd(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c, unsigned short d) {
    COB_tt_WallList_* t = (COB_tt_WallList_*)layer->p78[a].p4[b];
    if (t == 0) {
        t = (COB_tt_WallList_*)fn_8001CBD8(lbl_804A807C, 0x18);
        memset(t, 0, 0x18);
        layer->p78[a].p4[b] = (COB_tt_TriList_*)t;
    }
    COB_tt_Wall_* w = NavWallGet(layer, c);
    if ((w->flags8 & 0x81) != 0) {
        if ((long)t->u4 + 1 > (long)t->u6) {
            unsigned short& cap = t->u6;
            cap = cap + 0xA;
            if (t->p10 != 0) {
                t->p10 = (COB_tt_WallEnt_*)fn_800404E8(lbl_804A807C, t->p10, cap * 4);
            } else {
                t->p10 = (COB_tt_WallEnt_*)fn_8001CBD8(lbl_804A807C, cap * 4);
            }
        }
        t->p10[t->u4].c = c;
        t->p10[t->u4].d = d;
        t->u4++;
        return;
    }
    if (t->u0 != 0) {
        t->pC = (COB_tt_WallEnt_*)fn_800404E8(lbl_804A807C, t->pC, (t->u0 + 1) * 4);
    } else {
        t->pC = (COB_tt_WallEnt_*)fn_8001CBD8(lbl_804A807C, (t->u0 + 1) * 4);
    }
    t->pC[t->u0].c = c;
    t->pC[t->u0].d = d;
    t->u0++;
}

// Removes every entry with first value c from the wall list of the triangle (a, b) (engine 0x80144D28).
void COB::TriangleWallDel(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c) {
    COB_tt_WallList_* t = (COB_tt_WallList_*)layer->p78[a].p4[b];
    if (t != 0) {
        COB_tt_Wall_* w = NavWallGet(layer, c);
        if ((w->flags8 & 1) != 0) {
            for (long k = t->u4 - 1; k >= 0; k--) {
                if (c == t->p10[k].c) {
                    t->u4--;
                    t->p10[k].c = t->p10[t->u4].c;
                    t->p10[k].d = t->p10[t->u4].d;
                }
            }
        } else {
            for (long k = t->u0 - 1; k >= 0; k--) {
                if (c == t->pC[k].c) {
                    t->u0--;
                    t->pC[k].c = t->pC[t->u0].c;
                    t->pC[k].d = t->pC[t->u0].d;
                }
            }
        }
    }
}

// Appends c to the triangle link list (a, b) of the layer, creating the list and growing it by 20 entries when full.
void COB::TriangleNavLinkAdd(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c) {
    COB_tt_TriList_* t = layer->p78[a].p4[b];
    if (t == 0) {
        t = (COB_tt_TriList_*)fn_8001CBD8(lbl_804A807C, 0x18);
        layer->p78[a].p4[b] = t;
        t->u2 = 0;
        t->u0 = 0;
        t->uC = 0;
        t->u6 = 0;
        t->u4 = 0;
        t->u10 = 0;
        t->uA = 0;
        t->u8 = 0;
        t->p14 = 0;
    }
    if ((long)t->u8 + 1 > (long)t->uA) {
        unsigned short& cap = t->uA;
        cap = cap + 0x14;
        if (t->p14 != 0) {
            t->p14 = (unsigned short*)fn_800404E8(lbl_804A807C, t->p14, cap * 2);
        } else {
            t->p14 = (unsigned short*)fn_8001CBD8(lbl_804A807C, cap * 2);
        }
    }
    t->p14[t->u8++] = c;
}

// Removes c from the triangle link list (a, b) of the layer (searching from the end), then shrinks the block.
void COB::TriangleNavLinkDel(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c) {
    COB_tt_TriList_* t = layer->p78[a].p4[b];
    if (t != 0) {
        for (long k = t->u8 - 1; k >= 0; k--) {
            if (c == t->p14[k]) {
                t->u8--;
                t->p14[k] = t->p14[t->u8];
                break;
            }
        }
        if ((long)t->u8 < ((long)t->uA >> 1)) {
            t->uA = (unsigned short)((((long)t->u8 / 20) + 1) * 20);
            t->p14 = (unsigned short*)fn_800404E8(lbl_804A807C, t->p14, t->uA * 2);
        }
    }
}

// Removes the cut a from the link list of b (searching from the end), and the cut b from the wall list of a (engine 0x8014506C).
void COB::NavCutterDel(COB_tt_Layer* layer, unsigned short a, unsigned short b) {
    COB_tt_Wall_* w = NavWallGet(layer, a);
    COB_tt_NavLink_* l = NavLinkGet(layer, b);
    for (long k = l->u4 - 1; k >= 0; k--) {
        if (a == l->p1C[k]) {
            l->u4--;
            l->p1C[k] = l->p1C[l->u4];
            break;
        }
    }
    for (long k = w->u2 - 1; k >= 0; k--) {
        if (b == w->p10[k]) {
            w->u2--;
            w->p10[k] = w->p10[w->u2];
            break;
        }
    }
}

// Appends the cut a to the link list of b and the cut b to the wall list of a (engine 0x80145174).
void COB::NavCutterAdd(COB_tt_Layer* layer, unsigned short a, unsigned short b) {
    COB_tt_Wall_* w = NavWallGet(layer, a);
    COB_tt_NavLink_* l = NavLinkGet(layer, b);
    if ((long)l->u4 + 1 > (long)l->u6) {
        unsigned short& cap = l->u6;
        cap = cap + 0xA;
        if (l->p1C != 0) {
            l->p1C = (unsigned short*)fn_800404E8(lbl_804A807C, l->p1C, cap * 2);
        } else {
            l->p1C = (unsigned short*)fn_8001CBD8(lbl_804A807C, cap * 2);
        }
    }
    l->p1C[l->u4++] = a;
    if ((long)w->u2 + 1 > (long)w->u4) {
        unsigned short& cap = w->u4;
        cap = cap + 0x14;
        if (w->p10 != 0) {
            w->p10 = (unsigned short*)fn_800404E8(lbl_804A807C, w->p10, cap * 2);
        } else {
            w->p10 = (unsigned short*)fn_8001CBD8(lbl_804A807C, cap * 2);
        }
    }
    w->p10[w->u2++] = b;
}

// NONMATCHING: 98.8% scratch order of the ok copy and one callee-saved register of the second loop
// Collects the node indices of the silhouette nodes around pt that the layer's path must cut (engine 0x801452B8).
extern "C" void fn_801452B8(COB* self, COB_tt_Layer* layer, COB_tt_NavNode_* prev, COB_tt_Vector3* pt) {
    MTH_tt_Vector3 q;
    unsigned long k;
    unsigned short node;
    lbl_8054DEEC = 0;
    COB_Vec3Copy(&q, pt);
    q.z = lbl_8054F158;
    COB_tt_Q3node_* box = self->NavRecursiveQ3BoxGet(self->p74->p8, &q);
    if (box != 0) {
        for (unsigned short i = 0; i < box->u18; i++) {
            COB_tt_Q3ent_* e = &box->p1C[i];
            if (e->id == layer->u0) {
                COB_tt_NavNode_* n = self->NavNodeGet(layer, e->node);
                int ok;
                if ((n->flags14 & 1) != 0) {
                    ok = 1;
                } else {
                    ok = self->NavNodeInSilhouetteZone(layer, n, pt);
                }
                if (ok != 0) {
                    if ((prev == 0 || prev->uA == 0xFFFF || self->NavNodeInSilhouetteZone(layer, prev, n->pv) != 0) &&
                        self->NavNodeInSilhouetteZone(layer, n, pt, (unsigned short)((unsigned short)ok - 1)) != 0) {
                        if ((long)lbl_8054DEEC + 1 > (long)lbl_8054DEEE) {
                            unsigned short& cap = lbl_8054DEEE;
                            cap = cap + 0xA;
                            if (lbl_8054DEF0 != 0) {
                                lbl_8054DEF0 = (unsigned short*)COB_Realloc(lbl_8054DEF0, cap * 2);
                            } else {
                                lbl_8054DEF0 = (unsigned short*)COB_Alloc(cap * 2);
                            }
                        }
                        lbl_8054DEF0[lbl_8054DEEC++] = e->node;
                    }
                }
            }
        }
    }
    for (k = lbl_8054DEA8; k != lbl_8054DEAC; k = (k + 1) % lbl_8054DEA0) {
        COB_tt_RecEnt_* r = &lbl_8054DEB0[k];
        if (r->owner == (void*)self && layer->u0 == r->layer) {
            node = r->node;
            COB_tt_NavNode_* n = self->NavNodeGet(layer, node);
            if ((n->flags14 & 1) == 0) {
                if (self->NavNodeInSilhouetteZone(layer, n, pt) == 0) {
                    continue;
                }
            }
            if (prev == 0 || prev->uA == 0xFFFF || self->NavNodeInSilhouetteZone(layer, prev, n->pv) != 0) {
                if ((long)lbl_8054DEEC + 1 > (long)lbl_8054DEEE) {
                    unsigned short& cap = lbl_8054DEEE;
                    cap = cap + 0xA;
                    if (lbl_8054DEF0 != 0) {
                        lbl_8054DEF0 = (unsigned short*)COB_Realloc(lbl_8054DEF0, cap * 2);
                    } else {
                        lbl_8054DEF0 = (unsigned short*)COB_Alloc(cap * 2);
                    }
                }
                lbl_8054DEF0[lbl_8054DEEC++] = node;
            }
        }
    }
}

// Collects the nodes around pt that the wall ray cast does not block (engine 0x801455B0); returns the count written to out.
extern "C" unsigned long fn_801455B0(COB* self, COB_tt_Layer* layer, unsigned long packed, const MTH_tt_Vector3* pt,
                                     unsigned long maxn, unsigned long* out) {
    unsigned long i;
    unsigned long flags = 0xD;
    unsigned long n = 0;
    COB_tt_Vector3 v;
    unsigned long lo, hi;
    flags |= 0x30;
    COB_Vec3Copy(&v, pt);
    lo = (unsigned char)packed;
    hi = packed >> 8;
    fn_80146E74(self, layer, &v, &lo, &hi);
    fn_801452B8(self, layer, 0, &v);
    for (i = 0; i < lbl_8054DEEC; i++) {
        unsigned short idx = lbl_8054DEF0[i];
        COB_tt_NavNode_* node = self->NavNodeGet(layer, idx);
        flags = (node->flags14 & 0x10) != 0 ? (flags & 0xFFFFFFFD) : (flags | 2);
        if (self->NavWallRayCast(layer, &v, packed, 0xFFFF, 0xFFFF, node->pv, node->u18, node->uA, node->uC,
                                 0xFFFF, 0xFFFF, flags) == 0) {
            out[n++] = idx;
            if (n == maxn) {
                break;
            }
        }
    }
    return n;
}

// Ray cast down -z from a point (engine 0x8014570C): the hit triangle goes to a and b (-1 when there is none).
long COB::NavTriGet(MTH_tt_Vector3* p, float f, unsigned long& a, unsigned long& b) {
    MTH_tt_TrMatrix m;
    MTH_tt_Vector3 dir;
    ViD_tt_RayCast ray;
    fn_80085184(&m);
    ((ViD*)lbl_8054DD84)->InitRayCast(&ray, 0, 0, 1);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = -1.0f;
    ray.dist = f;
    a = -1;
    b = -1;
    return p24->b_RayCast(&m, p, &dir, (INT_tt_RayCast*)&ray, &a, &b, &ray.u4C, &ray.u50, 0, 0, p18->u14, 0.0f);
}

// Same search from a layer point: converts it to a float vector, then uses the MTH overload (engine 0x801457E8).
void COB::NavTriGet(COB_tt_Vector3* p, float f, unsigned long& a, unsigned long& b) {
    MTH_tt_Vector3 v;
    COB_Vec3Copy(&v, p);
    NavTriGet(&v, f, a, b);
}

// Walks the triangle chain of the collision mesh from the packed start triangle *tri (set | tri << 8) along c -> d
// (NavNextTriGet) until it settles, loops or runs 1000 steps; when no triangle is found, falls back to a ray cast down
// from d (NavTriGet, returns 1). *tri receives the final packed triangle (-1 if none) and c is moved to d (engine 0x80145844).
extern "C" long fn_80145844(COB* self, MTH_tt_Vector3* d, unsigned long* tri, MTH_tt_Vector3* c, float f) {
    MTH_tt_Vector3 g;
    unsigned long a;
    unsigned long b;
    float e;
    long found = 0;
    unsigned long prevA = 0xFFFFFFFF;
    unsigned long prevB = 0xFFFFFFFF;
    if (*tri != 0xFFFFFFFF) {
        a = (unsigned char)*tri;
        b = *tri >> 8;
        unsigned long ppA;
        unsigned long ppB;
        unsigned long iter = 0;
        *tri = 0xFFFFFFFF;
        do {
            ppA = prevA;
            ppB = prevB;
            prevA = a;
            prevB = b;
            iter++;
            self->NavNextTriGet(a, b, 1.0000001f, c, d, e, &g);
            if (a == 0xFFFFFFFF) {
                break;
            }
            if (a == prevA && b == prevB) {
                *tri = (unsigned char)a | (b << 8);
                break;
            }
            if (a == ppA && b == ppB) {
                break;
            }
        } while (iter < 1000);
    }
    if (*tri == 0xFFFFFFFF) {
        found = 1;
        if (self->NavTriGet(d, f, a, b) != 0) {
            *tri = (unsigned char)a | (b << 8);
        }
    }
    MTH_M_VecCopy(c, d);
    return found;
}

// Copies the node index list of a valid path record into out[] (32-bit words); the last word is the record's u0E.
extern "C" unsigned long fn_801459BC(unsigned long idx, unsigned long* out) {
    long i;
    COB_tt_Path_* r = &lbl_804B2AC8.p24[idx];
    if ((r->flags24 & 1) != 0 && r->p34 == 0) {
        i = 0;
        while (i < (long)r->u18 - 1) {
            unsigned short* p = r->p40;
            out[i] = p[i];
            i++;
        }
        out[r->u18 - 1] = r->u0E;
        return r->u18;
    }
    return 0;
}

// NONMATCHING: 99.4% spill store of the start pointer scheduled earlier
// Walks the valid path record idx from its start point along its links and records every point where the ground
// material (K3D_geometric::GMatID of the triangle under the path) changes: per entry the material, the previous and the
// new triangle, the distance along the path and the world position (layer point through the owner's matrix). Stops
// after max entries, when the path length exceeds maxDist or at a blocked link (flags 0x8). Returns the entry count.
extern "C" unsigned long fn_80145A40(unsigned long idx, unsigned long max, unsigned long* mats, unsigned long* from,
                                     unsigned long* to, float* dists, MTH_tt_Vector3* out, float maxDist) {
    MTH_tt_Vector3 d;
    MTH_tt_Vector3 start;
    MTH_tt_Vector3 np;
    MTH_tt_Vector3* p;
    MTH_tt_Vector3* base;
    COB_tt_Layer* layer;
    COB_tt_NavLink_* l;
    long i;
    unsigned short node;
    unsigned long mat;
    unsigned long tri;
    unsigned long n;
    COB_tt_Path_* r;
    MTH_tt_Vector3* prev;
    long k;
    unsigned long m2;
    if (max == 0) {
        return 0;
    }
    r = &lbl_804B2AC8.p24[idx];
    layer = ((COB*)r->layer)->p70[r->u0C];
    if (r->p34 != 0) {
        return 0;
    }
    if ((r->flags24 & 2) == 0) {
        return 0;
    }
    node = r->u0E;
    tri = ((COB*)r->layer)->NavNodeGet(layer, node)->u18;
    *from = tri;
    *to = tri;
    mat = ((COB*)r->layer)->p24->GMatID(0, (unsigned char)tri, tri >> 8);
    *mats = mat;
    float dist = 0.0f;
    *dists = dist;
    COB_Vec3Copy(&start, &r->v48);
    prev = &start;
    MTH_tt_TrMatrix* m = (MTH_tt_TrMatrix*)fn_8006D108(((COB*)r->layer)->p18, 1, 1);
    MTH_TrMatrixVec3Transform(out, m, prev);
    MTH_Vec3Add(out, out, (MTH_tt_Vector3*)((char*)m + 0x80));
    if ((n = 1) == max) {
        return 1;
    }
    base = prev;
    for (i = r->u18 - 2; i >= 0; i--) {
        l = ((COB*)r->layer)->NavLinkGet(layer, i == r->u18 - 2 ? r->u10 : r->p44[i]);
        if ((l->flagsC & 8) != 0) {
            break;
        }
        long rev;
        if (l->u0 == node) {
            node = l->u2;
            rev = 0;
        } else {
            rev = 1;
            node = l->u0;
        }
        if ((l->flagsC & 4) != 0) {
            dist += l->f18;
            continue;
        }
        if (rev != 0) {
            for (k = l->u8 - 2; k >= 0; k--) {
                fn_80010CE0(&d, &l->p24[k], prev);
                dist += PSVECMag(&d);
                unsigned long t = l->p20[k];
                prev = &l->p24[k];
                m2 = ((COB*)r->layer)->p24->GMatID(0, (unsigned char)t, t >> 8);
                if (m2 != mat) {
                    mats[n] = m2;
                    from[n] = tri;
                    to[n] = l->p20[k];
                    dists[n] = dist;
                    p = &l->p24[k];
                    MTH_tt_TrMatrix* mm = (MTH_tt_TrMatrix*)fn_8006D108(((COB*)r->layer)->p18, 1, 1);
                    MTH_tt_Vector3* o = &out[n];
                    MTH_TrMatrixVec3Transform(o, mm, p);
                    MTH_Vec3Add(o, o, (MTH_tt_Vector3*)((char*)mm + 0x80));
                    n++;
                    if (n == max) {
                        return n;
                    }
                    mat = m2;
                }
                tri = l->p20[k];
                if (dist > maxDist) {
                    return n;
                }
            }
        } else {
            for (k = 1; k < l->u8; k++) {
                fn_80010CE0(&d, &l->p24[k - 1], prev);
                dist += PSVECMag(&d);
                unsigned long t = l->p20[k];
                prev = &l->p24[k - 1];
                m2 = ((COB*)r->layer)->p24->GMatID(0, (unsigned char)t, t >> 8);
                if (m2 != mat) {
                    mats[n] = m2;
                    from[n] = tri;
                    to[n] = l->p20[k];
                    dists[n] = dist;
                    p = &l->p24[k - 1];
                    MTH_tt_TrMatrix* mm = (MTH_tt_TrMatrix*)fn_8006D108(((COB*)r->layer)->p18, 1, 1);
                    MTH_tt_Vector3* o = &out[n];
                    MTH_TrMatrixVec3Transform(o, mm, p);
                    MTH_Vec3Add(o, o, (MTH_tt_Vector3*)((char*)mm + 0x80));
                    n++;
                    if (n == max) {
                        return n;
                    }
                    mat = m2;
                }
                tri = l->p20[k];
                if (dist > maxDist) {
                    return n;
                }
            }
        }
        COB_Vec3Copy(&np, ((COB*)r->layer)->NavNodeGet(layer, node)->pv);
        fn_80010CE0(&d, &np, prev);
        dist += PSVECMag(&d);
        prev = base;
        COB_M_VecCopy2(prev, &np);
        if (dist > maxDist) {
            return n;
        }
    }
    return n;
}
