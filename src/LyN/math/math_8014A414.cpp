// COB 2D triangle and plane helpers, engine functions 0x8014A414-0x8014A7C4 (packet D0272).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                                                     // engine heap
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

struct COB_tt_Q3node_;
struct COB_tt_Q3Ent { unsigned short lv; unsigned short v2; unsigned short* idx; };   // stride 0x08: level, count, index array
struct COB_tt_Q3leaf_ {
    MTH_tt_Vector3 a;                  // +0x00
    MTH_tt_Vector3 b;                  // +0x0C
    unsigned short n18;                // +0x18
    unsigned short n1A;                // +0x1A
    COB_tt_Q3Ent* list;                // +0x1C
};
struct COB_tt_Q3node_ {
    COB_tt_Q3node_* p0;                // +0x00
    COB_tt_Q3node_* p4;                // +0x04
    COB_tt_Q3leaf_* p8;                // +0x08
};
struct COB_tt_Q3_ { long count; COB_tt_Q3leaf_* arr; COB_tt_Q3node_* node; };     // count +0x00, leaves +0x04, root node +0x08

extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);                // out = in * s
extern "C" void fn_80017540(MTH_tt_Vector3* out, float x, float y, float z);
extern "C" float fn_80016250(float);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// Which side of the 2D line through b and c the point a is on; bit set per test.
long FacePlane2D(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c) {
    long r = 0;
    if (a->x > c->x) r |= 1;
    if (a->x < b->x) r |= 2;
    if (a->y > c->y) r |= 4;
    if (a->y < b->y) r |= 8;
    return r;
}

long Bevel2D2D(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c) {
    MTH_tt_Vector3 m, da, dc, db;
    MTH_Vec3Add(&m, c, b);
    fn_80015FD4(&m, &m, 0.5f);
    fn_80010CE0(&da, a, &m);
    fn_80010CE0(&dc, c, &m);
    fn_80010CE0(&db, b, &m);
    long r = 0;
    if (da.x + da.y > dc.x + dc.y) r |= 1;
    if (da.x - da.y > dc.x + dc.y) r |= 2;
    if (-da.x + da.y > dc.x + dc.y) r |= 4;
    if (-da.x - da.y > dc.x + dc.y) r |= 8;
    if (da.x > dc.x) r |= 0x30;
    if (-da.x > dc.x) r |= 0xc0;
    if (da.y > dc.y) r |= 0x300;
    if (-da.y > dc.y) r |= 0xc00;
    return r;
}

long CheckPoint2D(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, long flag, MTH_tt_Vector3* c, MTH_tt_Vector3* d) {
    MTH_tt_Vector3 p;
    p.x = t * (b->x - a->x) + a->x;
    p.y = t * (b->y - a->y) + a->y;
    return flag & FacePlane2D(&p, c, d);
}

long CheckLine2D(MTH_tt_Vector3* a, MTH_tt_Vector3* b, long flags, MTH_tt_Vector3* c, MTH_tt_Vector3* d) {
    if (flags & 1) {
        if (!CheckPoint2D(a, b, (-d->x + a->x) / (a->x - b->x), 0x3e, c, d)) return 1;
    }
    if (flags & 2) {
        if (!CheckPoint2D(a, b, (-c->x + a->x) / (a->x - b->x), 0x3d, c, d)) return 1;
    }
    if (flags & 4) {
        if (!CheckPoint2D(a, b, (-d->y + a->y) / (a->y - b->y), 0x3b, c, d)) return 1;
    }
    if (flags & 8) {
        if (!CheckPoint2D(a, b, (-c->y + a->y) / (a->y - b->y), 0x37, c, d)) return 1;
    }
    return 0;
}

float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" long fn_8001DA6C(MTH_tt_Vector3* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* n, unsigned long flag);

struct COB_tt_NavPos_ { short x, y; float z; };                                  // nav node position (x, y in 1/100 units)
struct COB_tt_NavNode_ {                                                            // 0x40 bytes
    COB_tt_NavPos_* pos;               // +0x00
    char p4[6];
    unsigned short u0A;                // +0x0A wall index
    char pC[0x12 - 0xC];
    unsigned short nLeaves;            // +0x12 Q3 leaves holding this node
    unsigned long flags;               // +0x14
    char p18[0x30 - 0x18];
    COB_tt_Q3leaf_** leaves;           // +0x30
    unsigned short counts[2];          // +0x34 silhouette point count per list
    void* pts[2];                      // +0x38 silhouette point lists
};
struct COB_tt_Layer { char p0[2]; unsigned short u2; };                             // +0x02 compared with the node wall index

struct COB {
    char p0[0x6E];
    unsigned short flags6E;            // +0x6E (bits 0-1: no leaf cleanup on node delete)
    COB_tt_Layer** layers;             // +0x70
    COB_tt_NavNode_* NavNodeGet(COB_tt_Layer* layer, unsigned short idx);
    void NavNodeSilhouettePosGet(COB_tt_Layer* layer, COB_tt_NavNode_* node, unsigned short i, unsigned short list, MTH_tt_Vector3* out);
    void Q3NavNodeAdd(COB_tt_Q3_* q3, unsigned short layer, unsigned short node);
    void Q3NavNodeDel(COB_tt_Q3_* q3, unsigned short layer, unsigned short node);
    long b_2DQ3TriangleTB(MTH_tt_Vector3* p1, MTH_tt_Vector3* p2, MTH_tt_Vector3* p3, MTH_tt_Vector3* p4, MTH_tt_Vector3* p5);
    void Q3_RecursiveNodeFree(COB_tt_Q3node_* n);
    void Q3BoxInsertNavNodeTriangle(COB_tt_NavNode_* nav, COB_tt_Q3node_* node, unsigned short a, unsigned short b, const MTH_tt_Vector3* p, const MTH_tt_Vector3* q);
};

extern MTH_tt_Vector3* lbl_8054DF0C;                                                // vertex array base
extern unsigned short lbl_8054DEFA;                                                 // global leaf registry count
extern unsigned short lbl_8054DEFC;                                                 // global leaf registry capacity
extern COB_tt_Q3leaf_** lbl_8054DF04;                                                        // global leaf registry (pointers)
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
// Engine heap wrappers (inline: keeps the result store in each branch of an alloc/realloc choice).
inline void* COB_Realloc(void* p, unsigned long n) { return fn_800404E8(lbl_804A807C, p, n); }
inline void* COB_Alloc(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }

// Quad-vs-triangle 2D overlap test of the COB Q3 nav code: tests the triangle p1 p2 p3 against the edge p4 p5.
// NONMATCHING: 100% size-exact, the two early-reject ANDs are in a different operand order
long COB::b_2DQ3TriangleTB(MTH_tt_Vector3* p1, MTH_tt_Vector3* p2, MTH_tt_Vector3* p3, MTH_tt_Vector3* p4, MTH_tt_Vector3* p5) {
    long r24 = FacePlane2D(p1, p4, p5);
    if (r24 == 0) return 1;
    long r25 = FacePlane2D(p2, p4, p5);
    if (r25 == 0) return 1;
    long r26 = FacePlane2D(p3, p4, p5);
    if (r26 == 0) return 1;
    if ((r26 & r24 & r25) != 0) return 0;

    r24 |= Bevel2D2D(p1, p4, p5) << 8;
    r25 |= Bevel2D2D(p2, p4, p5) << 8;
    r26 |= Bevel2D2D(p3, p4, p5) << 8;
    if ((r26 & (r24 & r25)) != 0) return 0;

    if ((r24 & r25) == 0) {
        if (CheckLine2D(p1, p2, r24 | r25, p4, p5)) return 1;
    }
    if ((r24 & r26) == 0) {
        if (CheckLine2D(p1, p3, r24 | r26, p4, p5)) return 1;
    }
    if ((r25 & r26) == 0) {
        if (CheckLine2D(p2, p3, r25 | r26, p4, p5)) return 1;
    }

    MTH_tt_Vector3 v68, v5c, v50, n44, v38, v2c, v20, v14, v8;
    fn_80010CE0(&v68, p2, p1);
    fn_80010CE0(&v5c, p3, p1);
    fn_80010CE0(&v50, p3, p2);
    MTH_Vec3CrossProduct(&n44, &v68, &v5c);

    // A: segment p4-p5 against the plane of p1 p2 p3
    v38.x = p4->x; v38.y = p4->y; v38.z = p4->z;
    v2c.x = p5->x; v2c.y = p5->y; v2c.z = p5->z;
    fn_80010CE0(&v20, p1, &v38);
    fn_80010CE0(&v14, &v2c, &v38);
    float d14 = MTH_f32_Vec3DotProduct(&v14, &n44);
    float t = MTH_f32_Vec3DotProduct(&v20, &n44) / d14;
    fn_80015FD4(&v8, &v14, t);
    MTH_Vec3Add(&v8, &v8, &v38);
    if (fn_8001DA6C(&v8, p1, p2, p3, &n44, 0)) return 1;

    // B: same with x/y components of p4 and p5 exchanged
    v38.x = p4->x; v38.y = p5->y; v38.z = p4->z;
    v2c.x = p5->x; v2c.y = p4->y; v2c.z = p5->z;
    fn_80010CE0(&v20, p1, &v38);
    fn_80010CE0(&v14, &v2c, &v38);
    d14 = MTH_f32_Vec3DotProduct(&v14, &n44);
    t = MTH_f32_Vec3DotProduct(&v20, &n44) / d14;
    fn_80015FD4(&v8, &v14, t);
    MTH_Vec3Add(&v8, &v8, &v38);
    if (fn_8001DA6C(&v8, p1, p2, p3, &n44, 0)) return 1;

    // C
    v38.x = p5->x; v38.y = p5->y; v38.z = p4->z;
    v2c.x = p4->x; v2c.y = p4->y; v2c.z = p5->z;
    fn_80010CE0(&v20, p1, &v38);
    fn_80010CE0(&v14, &v2c, &v38);
    d14 = MTH_f32_Vec3DotProduct(&v14, &n44);
    t = MTH_f32_Vec3DotProduct(&v20, &n44) / d14;
    fn_80015FD4(&v8, &v14, t);
    MTH_Vec3Add(&v8, &v8, &v38);
    if (fn_8001DA6C(&v8, p1, p2, p3, &n44, 0)) return 1;

    // D: last test, the result is returned as a bool
    v38.x = p5->x; v38.y = p4->y; v38.z = p4->z;
    v2c.x = p4->x; v2c.y = p5->y; v2c.z = p5->z;
    fn_80010CE0(&v20, p1, &v38);
    fn_80010CE0(&v14, &v2c, &v38);
    d14 = MTH_f32_Vec3DotProduct(&v14, &n44);
    t = MTH_f32_Vec3DotProduct(&v20, &n44) / d14;
    fn_80015FD4(&v8, &v14, t);
    MTH_Vec3Add(&v8, &v8, &v38);
    return fn_8001DA6C(&v8, p1, p2, p3, &n44, 0) != 0;
}

extern "C" long fn_8014ACAC(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c) {
    long r = 0;
    if (a->x > c->x) r |= 1;
    if (a->x < b->x) r |= 2;
    if (a->y > c->y) r |= 4;
    if (a->y < b->y) r |= 8;
    if (a->z > c->z) r |= 0x10;
    if (a->z < b->z) r |= 0x20;
    return r;
}

// Three-plane (xy, xz, yz) version of Bevel2D2D: the bevel side bits of a point against the edge b c.
extern "C" long fn_8014AD30(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c) {
    MTH_tt_Vector3 m, da, dc, db;
    MTH_Vec3Add(&m, c, b);
    fn_80015FD4(&m, &m, 0.5f);
    fn_80010CE0(&da, a, &m);
    fn_80010CE0(&dc, c, &m);
    fn_80010CE0(&db, b, &m);
    long r = 0;
    if (da.x + da.y > dc.x + dc.y) r |= 1;
    if (da.x - da.y > dc.x + dc.y) r |= 2;
    if (-da.x + da.y > dc.x + dc.y) r |= 4;
    if (-da.x - da.y > dc.x + dc.y) r |= 8;
    if (da.x + da.z > dc.x + dc.z) r |= 0x10;
    if (da.x - da.z > dc.x + dc.z) r |= 0x20;
    if (-da.x + da.z > dc.x + dc.z) r |= 0x40;
    if (-da.x - da.z > dc.x + dc.z) r |= 0x80;
    if (da.y + da.z > dc.y + dc.z) r |= 0x100;
    if (da.y - da.z > dc.y + dc.z) r |= 0x200;
    if (-da.y + da.z > dc.y + dc.z) r |= 0x400;
    if (-da.y - da.z > dc.y + dc.z) r |= 0x800;
    return r;
}

// 3D bevel: one bit per sign octant of the point's offset from the edge midpoint (sums of the three coordinates).
extern "C" long fn_8014AF84(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c) {
    MTH_tt_Vector3 m, da, dc, db;
    fn_80010CE0(&m, c, b);
    fn_80015FD4(&m, &m, 0.5f);
    MTH_Vec3Add(&m, &m, b);
    fn_80010CE0(&da, a, &m);
    fn_80010CE0(&dc, c, &m);
    fn_80010CE0(&db, b, &m);
    long r = 0;
    if (da.z + (da.x + da.y) > dc.z + (dc.x + dc.y)) r |= 1;
    if ((da.x + da.y) - da.z > dc.z + (dc.x + dc.y)) r |= 2;
    if (da.z + (da.x - da.y) > dc.z + (dc.x + dc.y)) r |= 4;
    if ((da.x - da.y) - da.z > dc.z + (dc.x + dc.y)) r |= 8;
    if (da.z + (-da.x + da.y) > dc.z + (dc.x + dc.y)) r |= 0x10;
    if ((-da.x + da.y) - da.z > dc.z + (dc.x + dc.y)) r |= 0x20;
    if (da.z + (-da.x - da.y) > dc.z + (dc.x + dc.y)) r |= 0x40;
    if ((-da.x - da.y) - da.z > dc.z + (dc.x + dc.y)) r |= 0x80;
    return r;
}

extern "C" long fn_8014B1D0(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, long flag, MTH_tt_Vector3* c, MTH_tt_Vector3* d) {
    MTH_tt_Vector3 p;
    p.x = t * (b->x - a->x) + a->x;
    p.y = t * (b->y - a->y) + a->y;
    p.z = t * (b->z - a->z) + a->z;
    return flag & fn_8014ACAC(&p, c, d);
}

// 3D version of CheckLine2D: six edge-plane tests (x, y and z), flags 0x3e..0x1f.
extern "C" long fn_8014B248(MTH_tt_Vector3* a, MTH_tt_Vector3* b, long flags, MTH_tt_Vector3* c, MTH_tt_Vector3* d) {
    if (flags & 1) {
        if (!fn_8014B1D0(a, b, (-d->x + a->x) / (a->x - b->x), 0x3e, c, d)) return 1;
    }
    if (flags & 2) {
        if (!fn_8014B1D0(a, b, (-c->x + a->x) / (a->x - b->x), 0x3d, c, d)) return 1;
    }
    if (flags & 4) {
        if (!fn_8014B1D0(a, b, (-d->y + a->y) / (a->y - b->y), 0x3b, c, d)) return 1;
    }
    if (flags & 8) {
        if (!fn_8014B1D0(a, b, (-c->y + a->y) / (a->y - b->y), 0x37, c, d)) return 1;
    }
    if (flags & 0x10) {
        if (!fn_8014B1D0(a, b, (-d->z + a->z) / (a->z - b->z), 0x2f, c, d)) return 1;
    }
    if (flags & 0x20) {
        if (!fn_8014B1D0(a, b, (-c->z + a->z) / (a->z - b->z), 0x1f, c, d)) return 1;
    }
    return 0;
}

// 3D version of b_2DQ3TriangleTB (the first argument is the unused this pointer, r3).
// NONMATCHING: 99.9% same code, AND operand order in the early-reject tests
extern "C" long fn_8014B45C(void* self, MTH_tt_Vector3* p1, MTH_tt_Vector3* p2, MTH_tt_Vector3* p3, MTH_tt_Vector3* p4, MTH_tt_Vector3* p5) {
    long q1 = fn_8014ACAC(p1, p4, p5);
    if (q1 == 0) return 1;
    long q2 = fn_8014ACAC(p2, p4, p5);
    if (q2 == 0) return 1;
    long q3 = fn_8014ACAC(p3, p4, p5);
    if (q3 == 0) return 1;
    if ((q3 & q1 & q2) != 0) return 0;

    q1 |= fn_8014AD30(p1, p4, p5) << 8;
    q2 |= fn_8014AD30(p2, p4, p5) << 8;
    q3 |= fn_8014AD30(p3, p4, p5) << 8;
    if ((q3 & q1 & q2) != 0) return 0;

    q1 |= fn_8014AF84(p1, p4, p5) << 24;
    q2 |= fn_8014AF84(p2, p4, p5) << 24;
    q3 |= fn_8014AF84(p3, p4, p5) << 24;
    if ((q3 & (q1 & q2)) != 0) return 0;

    if ((q1 & q2) == 0) {
        if (fn_8014B248(p1, p2, q1 | q2, p4, p5)) return 1;
    }
    if ((q1 & q3) == 0) {
        if (fn_8014B248(p1, p3, q1 | q3, p4, p5)) return 1;
    }
    if ((q2 & q3) == 0) {
        if (fn_8014B248(p2, p3, q2 | q3, p4, p5)) return 1;
    }

    MTH_tt_Vector3 v68, v5c, v50, n44, v38, v2c, v20, v14, v8;
    fn_80010CE0(&v68, p2, p1);
    fn_80010CE0(&v5c, p3, p1);
    fn_80010CE0(&v50, p3, p2);
    MTH_Vec3CrossProduct(&n44, &v68, &v5c);

    // A: segment p4-p5 against the plane of p1 p2 p3
    v38.x = p4->x; v38.y = p4->y; v38.z = p4->z;
    v2c.x = p5->x; v2c.y = p5->y; v2c.z = p5->z;
    fn_80010CE0(&v20, p1, &v38);
    fn_80010CE0(&v14, &v2c, &v38);
    float d14 = MTH_f32_Vec3DotProduct(&v14, &n44);
    float t = MTH_f32_Vec3DotProduct(&v20, &n44) / d14;
    fn_80015FD4(&v8, &v14, t);
    MTH_Vec3Add(&v8, &v8, &v38);
    if (fn_8001DA6C(&v8, p1, p2, p3, &n44, 0)) return 1;

    // B: same with x/y components of p4 and p5 exchanged
    v38.x = p4->x; v38.y = p5->y; v38.z = p4->z;
    v2c.x = p5->x; v2c.y = p4->y; v2c.z = p5->z;
    fn_80010CE0(&v20, p1, &v38);
    fn_80010CE0(&v14, &v2c, &v38);
    d14 = MTH_f32_Vec3DotProduct(&v14, &n44);
    t = MTH_f32_Vec3DotProduct(&v20, &n44) / d14;
    fn_80015FD4(&v8, &v14, t);
    MTH_Vec3Add(&v8, &v8, &v38);
    if (fn_8001DA6C(&v8, p1, p2, p3, &n44, 0)) return 1;

    // C
    v38.x = p5->x; v38.y = p5->y; v38.z = p4->z;
    v2c.x = p4->x; v2c.y = p4->y; v2c.z = p5->z;
    fn_80010CE0(&v20, p1, &v38);
    fn_80010CE0(&v14, &v2c, &v38);
    d14 = MTH_f32_Vec3DotProduct(&v14, &n44);
    t = MTH_f32_Vec3DotProduct(&v20, &n44) / d14;
    fn_80015FD4(&v8, &v14, t);
    MTH_Vec3Add(&v8, &v8, &v38);
    if (fn_8001DA6C(&v8, p1, p2, p3, &n44, 0)) return 1;

    // D: last test, the result is returned as a bool
    v38.x = p5->x; v38.y = p4->y; v38.z = p4->z;
    v2c.x = p4->x; v2c.y = p5->y; v2c.z = p5->z;
    fn_80010CE0(&v20, p1, &v38);
    fn_80010CE0(&v14, &v2c, &v38);
    d14 = MTH_f32_Vec3DotProduct(&v14, &n44);
    t = MTH_f32_Vec3DotProduct(&v20, &n44) / d14;
    fn_80015FD4(&v8, &v14, t);
    MTH_Vec3Add(&v8, &v8, &v38);
    return fn_8001DA6C(&v8, p1, p2, p3, &n44, 0) != 0;
}

struct COB_tt_NavTri { unsigned short a, b, c; char pad[6]; };                    // stride 0x0c
struct COB_tt_NavLevel { char p0[8]; COB_tt_NavTri* tris; char p1[0xc]; };      // stride 0x18
struct COB_tt_NavData { char p0[0x28]; char* base; char p1[0x60 - 0x2c]; COB_tt_NavLevel* levels; };

// Three vertex pointers of triangle j of level i (vertex records of stride 0x0c at the data base).
// NONMATCHING: 98.3% register allocation of the three loads
extern "C" void fn_8014B9A4(void* self, unsigned long i, unsigned long j, char** o1, char** o2, char** o3) {
    COB_tt_NavData* d = *(COB_tt_NavData**)((char*)self + 0x24);
    *o1 = d->base + (d->levels[i].tris)[j].a * 12;
    d = *(COB_tt_NavData**)((char*)self + 0x24);
    *o2 = d->base + (d->levels[i].tris)[j].b * 12;
    d = *(COB_tt_NavData**)((char*)self + 0x24);
    *o3 = d->base + (d->levels[i].tris)[j].c * 12;
}

// Paired-single vector copy through two allocated float registers (the compiler schedules it with the code around).
#define COB_M_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t, _u;     asm { psq_l _t, 0(_s), 0, 0; psq_l _u, 8(_s), 1, 0; psq_st _t, 0(_d), 0, 0; psq_st _u, 8(_d), 1, 0 } }

#define COB_M_VecCopy1(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }

// Recomputes the box (leaf a, b) of a Q3 node from the leaves of its p4 child and of the p0 chain after it.
// NONMATCHING: 97.8% same code and order, register allocation of the loop (float temps f1/f0 vs f2/f1)
extern "C" void fn_8014BA24(void* self, COB_tt_Q3node_* n) {
    if (n->p4 && n->p4->p8) fn_8014BA24(self, n->p4);
    if (n->p0 && n->p0->p8) fn_8014BA24(self, n->p0);
    if (n && n->p8 && n->p8->n18 != 0) return;
    COB_tt_Q3node_* q = n->p4;
    if (q == 0) return;
    COB_tt_Q3leaf_* s = q->p8;
    if (s == 0) return;
    MTH_tt_Vector3 as, bs;
    COB_tt_Q3leaf_* d = n->p8;
    MTH_M_VecCopy(&d->a, &s->a);
    MTH_M_VecCopy(&d->b, &s->b);
    while ((q = q->p0) != 0 && (s = q->p8) != 0) {
        COB_M_VecCopy2(&as, &s->a);
        MTH_M_VecCopy(&bs, &s->b);
        if (bs.x > n->p8->b.x) n->p8->b.x = bs.x;
        if (bs.y > n->p8->b.y) n->p8->b.y = bs.y;
        if (as.x < n->p8->a.x) n->p8->a.x = as.x;
        if (as.y < n->p8->a.y) n->p8->a.y = as.y;
    }
}

// Recomputes the x/y box of a Q3 leaf from the triangles of its entries (clamps the leaf box to it), widening flat axes.
extern "C" void fn_8014BB98(void* self, COB_tt_Q3leaf_* leaf) {
    if (leaf == 0) return;
    if (leaf->n18 == 0) return;
    MTH_tt_Vector3 mn, mx;
    fn_80017540(&mn, 1000000.0f, 1000000.0f, 1000000.0f);
    fn_80017540(&mx, -1000000.0f, -1000000.0f, -1000000.0f);
    for (unsigned long i = 0; i < leaf->n18; i++) {
        COB_tt_Q3Ent* e = leaf->list + i;
        for (unsigned long k = 0; k < e->v2; k++) {
            char* p1;
            char* p2;
            char* p3;
            fn_8014B9A4(self, e->lv, e->idx[k], &p1, &p2, &p3);
            MTH_tt_Vector3* v = (MTH_tt_Vector3*)p1;
            if (v->x > mx.x) mx.x = v->x;
            if (v->x < mn.x) mn.x = v->x;
            if (v->y > mx.y) mx.y = v->y;
            if (v->y < mn.y) mn.y = v->y;
            v = (MTH_tt_Vector3*)p2;
            if (v->x > mx.x) mx.x = v->x;
            if (v->x < mn.x) mn.x = v->x;
            if (v->y > mx.y) mx.y = v->y;
            if (v->y < mn.y) mn.y = v->y;
            v = (MTH_tt_Vector3*)p3;
            if (v->x > mx.x) mx.x = v->x;
            if (v->x < mn.x) mn.x = v->x;
            if (v->y > mx.y) mx.y = v->y;
            if (v->y < mn.y) mn.y = v->y;
        }
    }
    if (leaf->a.x < mn.x) leaf->a.x = mn.x;
    if (leaf->b.x > mx.x) leaf->b.x = mx.x;
    if (leaf->a.y < mn.y) leaf->a.y = mn.y;
    if (leaf->b.y > mx.y) leaf->b.y = mx.y;
    if (fn_80016250(leaf->a.x - leaf->b.x) < 0.0001f) {
        leaf->b.x += 0.01f;
        leaf->a.x -= 0.01f;
    }
    if (fn_80016250(leaf->a.y - leaf->b.y) < 0.0001f) {
        leaf->b.y += 0.01f;
        leaf->a.y -= 0.01f;
    }
    if (fn_80016250(leaf->a.z - leaf->b.z) < 0.0001f) {
        leaf->b.z += 0.01f;
        leaf->a.z -= 0.01f;
    }
}

extern "C" long fn_8014C014(void* self, COB_tt_Q3node_* n);

// Q3 root rebuild: drops the empty entries of every leaf (swap with the last one), reallocates the entry arrays,
// then refreshes every leaf box and both trees.
extern "C" void fn_8014BE64(void* self, COB_tt_Q3_* q) {
    COB_tt_Q3leaf_* leaf;
    long i;
    long k;
    long j;
    for (i = 0; i < q->count; i++) {
        leaf = q->arr + i;
        for (j = leaf->n18 - 1; j >= 0; j--) {
            if (leaf->list[j].v2 == 0) {
                leaf->n18--;
                if (j != leaf->n18) memcpy(&leaf->list[j], &leaf->list[leaf->n18], 8);
            }
        }
        if (leaf->n18 == 0) {
            fn_800403C4(lbl_804A807C, leaf->list);
            leaf->list = 0;
        } else {
            leaf->n1A = leaf->n18;
            leaf->list = (COB_tt_Q3Ent*)fn_800404E8(lbl_804A807C, leaf->list, leaf->n18 * 8);
        }
    }
    for (k = 0; k < q->count; k++) fn_8014BB98(self, q->arr + k);
    fn_8014BA24(self, q->node);
    fn_8014C014(self, q->node);
}

struct COB_tt_Q3Count { COB_tt_Q3Count* c0; COB_tt_Q3Count* c4; long n8; };

// Adds delta to the count of every node of a binary tree (children at +4 first, then +0).
extern "C" void fn_8014BFA8(void* self, COB_tt_Q3Count* n, long delta) {
    if (n) {
        if (n->c4) fn_8014BFA8(self, n->c4, delta);
        if (n->c0) fn_8014BFA8(self, n->c0, delta);
        n->n8 += delta;
    }
}

// Collapses empty leaf-less children of a Q3 node (memcpy the grandchild up, or drop the child), then recurses.
extern "C" long fn_8014C014(void* self, COB_tt_Q3node_* n) {
    COB_tt_Q3node_* c = n->p4;
    if (c && c->p4 == 0 && c->p8->n18 == 0) {
        COB_tt_Q3node_* g = c->p0;
        if (g) {
            memcpy(c, g, 12);
            fn_800403C4(lbl_804A807C, g);
        } else {
            fn_800403C4(lbl_804A807C, c);
            n->p4 = 0;
        }
    }
    c = n->p0;
    if (c && c->p4 == 0 && c->p8->n18 == 0) {
        COB_tt_Q3node_* g = c->p0;
        if (g) {
            memcpy(c, g, 12);
            fn_800403C4(lbl_804A807C, g);
        } else {
            fn_800403C4(lbl_804A807C, c);
            n->p0 = 0;
        }
    }
    if (n->p4) fn_8014C014(self, n->p4);
    if (n->p0) fn_8014C014(self, n->p0);
    return 1;
}

struct COB_tt_Q3List { char p0[0x18]; unsigned short count; char p1[0x1c - 0x1a]; COB_tt_Q3Ent* ents; };

extern "C" long fn_8014CAFC(void* self, COB_tt_Q3List* q);

extern float lbl_8054DF00;                                                          // minimum split extent (set by the Q3 build)
extern "C" void* fn_80040290(void* heap, unsigned long size);                       // temporary (stack) allocation
extern "C" void fn_80040488(void* heap, void* p);                                   // temporary free
extern "C" void* memset(void* d, int c, unsigned long n);

// Splits the leaf of Q3 node n into 2, 4 or 8 children along the axes given by *mode (bit 0 z, bit 1 y, bit 2 x;
// chosen from the leaf box proportions when mode is null): appends the new leaves to the root's leaf array, links
// them as the p4 chain of n, keeps in each child entry only the triangles that hit its box, then empties n's leaf.
extern "C" long fn_8014C148(void* self, COB_tt_Q3_* q, COB_tt_Q3node_* n, unsigned long* pmode) {
    MTH_tt_Vector3 na, nb, d;
    COB_tt_Q3leaf_* src;
    COB_tt_Q3leaf_* nl;
    COB_tt_Q3Ent* ne;
    unsigned long k;
    unsigned long e;
    unsigned long j;
    unsigned long cnt;
    unsigned long mode;
    unsigned short m;
    unsigned short* tmp;
    long idx;
    idx = n->p8 - q->arr;
    fn_80010CE0(&d, &n->p8->b, &n->p8->a);
    if (pmode) {
        mode = *pmode;
    } else {
        mode = 0;
        if (d.z > 1.5f * d.x || d.z > 1.5f * d.y) mode = d.z > 1000000.0f;
        if (d.y > 1.5f * d.x || d.y > 1.5f * d.z) mode |= d.y > lbl_8054DF00 ? 2 : 0;
        if (d.x > 1.5f * d.y || d.x > 1.5 * d.z) mode |= d.x > lbl_8054DF00 ? 4 : 0;
        if (mode == 0) {
            mode |= d.z > 1000000.0f;
            mode |= d.y > lbl_8054DF00 ? 2 : 0;
            mode |= d.x > lbl_8054DF00 ? 4 : 0;
        }
    }
    switch ((long)mode) {
    case 7:
        cnt = 8;
        break;
    case 3:
    case 5:
    case 6:
        cnt = 4;
        break;
    case 1:
    case 2:
    case 4:
        cnt = 2;
        break;
    case 0:
        return 0;
    default:
        cnt = 0;
        break;
    }
    tmp = (unsigned short*)fn_80040290(lbl_804A807C, 0x1FFFE);
    q->count += cnt;
    if ((unsigned long)q->count % 50 <= cnt) {
        long delta = -(long)q->arr;
        q->arr = (COB_tt_Q3leaf_*)fn_800404E8(lbl_804A807C, q->arr, (q->count + 50) * 32);
        delta += (long)q->arr;
        fn_8014BFA8(self, (COB_tt_Q3Count*)q->node, delta);
    }
    src = q->arr + idx;
    fn_80015FD4(&d, &d, 0.5f);
    for (k = 0; k < cnt; k++) {
        COB_tt_Q3node_* c = n->p4;
        COB_tt_Q3node_* nn;
        if (c == 0) {
            nn = n->p4 = (COB_tt_Q3node_*)fn_8001CBD8(lbl_804A807C, 12);
            nn->p0 = 0;
            nn->p4 = 0;
            nn->p8 = 0;
        } else {
            while (c->p0) c = c->p0;
            c->p0 = (COB_tt_Q3node_*)fn_8001CBD8(lbl_804A807C, 12);
            nn = c->p0;
            nn->p0 = 0;
            nn->p4 = 0;
            nn->p8 = 0;
        }
        if (mode == 7) {
            na.z = (k & 4) ? src->a.z : src->a.z + d.z;
            nb.z = (k & 4) ? src->b.z - d.z : src->b.z;
            na.y = (k & 2) ? src->a.y : src->a.y + d.y;
            nb.y = (k & 2) ? src->b.y - d.y : src->b.y;
            na.x = (k & 1) ? src->a.x : src->a.x + d.x;
            nb.x = (k & 1) ? src->b.x - d.x : src->b.x;
        }
        if (mode == 6) {
            na.z = src->a.z;
            nb.z = src->b.z;
            na.y = (k & 1) ? src->a.y : src->a.y + d.y;
            nb.y = (k & 1) ? src->b.y - d.y : src->b.y;
            na.x = (k & 2) ? src->a.x : src->a.x + d.x;
            nb.x = (k & 2) ? src->b.x - d.x : src->b.x;
        }
        if (mode == 5) {
            na.z = (k & 2) ? src->a.z : src->a.z + d.z;
            nb.z = (k & 2) ? src->b.z - d.z : src->b.z;
            na.y = src->a.y;
            nb.y = src->b.y;
            na.x = (k & 1) ? src->a.x : src->a.x + d.x;
            nb.x = (k & 1) ? src->b.x - d.x : src->b.x;
        }
        if (mode == 3) {
            na.z = (k & 1) ? src->a.z : src->a.z + d.z;
            nb.z = (k & 1) ? src->b.z - d.z : src->b.z;
            na.y = (k & 2) ? src->a.y : src->a.y + d.y;
            nb.y = (k & 2) ? src->b.y - d.y : src->b.y;
            na.x = src->a.x;
            nb.x = src->b.x;
        }
        if (mode == 1) {
            na.z = (k & 1) ? src->a.z : src->a.z + d.z;
            nb.z = (k & 1) ? src->b.z - d.z : src->b.z;
            na.y = src->a.y;
            nb.y = src->b.y;
            na.x = src->a.x;
            nb.x = src->b.x;
        }
        if (mode == 2) {
            na.z = src->a.z;
            nb.z = src->b.z;
            na.y = (k & 1) ? src->a.y : src->a.y + d.y;
            nb.y = (k & 1) ? src->b.y - d.y : src->b.y;
            na.x = src->a.x;
            nb.x = src->b.x;
        }
        if (mode == 4) {
            na.z = src->a.z;
            nb.z = src->b.z;
            na.y = src->a.y;
            nb.y = src->b.y;
            na.x = (k & 1) ? src->a.x : src->a.x + d.x;
            nb.x = (k & 1) ? src->b.x - d.x : src->b.x;
        }
        nl = q->arr + q->count - cnt + k;
        nn->p8 = nl;
        COB_M_VecCopy1(&nl->a, &na);
        COB_M_VecCopy1(&nl->b, &nb);
        nl->n18 = src->n18;
        nl->n1A = src->n18;
        nl->list = (COB_tt_Q3Ent*)fn_8001CBD8(lbl_804A807C, nl->n1A * 8);
        memset(nl->list, 0, nl->n18 * 8);
        for (e = 0; e < src->n18; e++) {
            ne = nl->list + e;
            m = 0;
            ne->lv = src->list[e].lv;
            ne->v2 = 0;
            for (j = 0; j < src->list[e].v2; j++) {
                char* p1;
                char* p2;
                char* p3;
                fn_8014B9A4(self, ne->lv, src->list[e].idx[j], &p1, &p2, &p3);
                if (fn_8014B45C(self, (MTH_tt_Vector3*)p1, (MTH_tt_Vector3*)p2, (MTH_tt_Vector3*)p3, &na, &nb)) {
                    tmp[m++] = src->list[e].idx[j];
                }
            }
            if (m != 0) {
                ne->v2 = m;
                ne->idx = (unsigned short*)fn_8001CBD8(lbl_804A807C, m * 2);
                memcpy(ne->idx, tmp, m * 2);
            }
        }
    }
    fn_80040488(lbl_804A807C, tmp);
    for (e = 0; e < n->p8->n18; e++) {
        if (n->p8->list[e].idx) fn_800403C4(lbl_804A807C, n->p8->list[e].idx);
    }
    if (n->p8->list) fn_800403C4(lbl_804A807C, n->p8->list);
    n->p8->list = 0;
    n->p8->n18 = 0;
    return 1;
}

// Q3 tree walk: leaves with more than 10 entries are split (fn_8014C148), then both children are visited.
// NONMATCHING: 98.5% same calls and branches, register allocation differs
extern "C" void fn_8014CA58(void* self, COB_tt_Q3_* a, COB_tt_Q3node_* n, unsigned long* b) {
    if (n) {
        fn_8014BB98(self, n->p8);
        if (fn_8014CAFC(self, (COB_tt_Q3List*)n->p8) > 10) {
            fn_8014C148(self, a, n, b);
            if (n->p4) fn_8014CA58(self, a, n->p4, b);
        }
        if (n->p0) fn_8014CA58(self, a, n->p0, b);
    }
}

// Sum of the u16 field at +2 of every entry of a list.
extern "C" long fn_8014CAFC(void* self, COB_tt_Q3List* q) {
    long sum = 0;
    unsigned long n = q->count;
    for (unsigned long k = 0; k < n; k++) {
        sum += q->ents[k].v2;
    }
    return sum;
}

// Frees a Q3 node and its children (children at +4 first, then +0) to the engine heap.
void COB::Q3_RecursiveNodeFree(COB_tt_Q3node_* n) {
    if (n) {
        if (n->p4) Q3_RecursiveNodeFree(n->p4);
        if (n->p0) Q3_RecursiveNodeFree(n->p0);
        fn_800403C4(lbl_804A807C, n);
    }
}

struct COB_tt_Q3Pair { unsigned short a, b; };                                    // nav leaf entry (stride 4)

// Inserts the pair (a, b) into the leaves under node whose box overlaps one of the two rectangles p[k]..q[k] and
// whose fan triangles (vertex 0, m, m+1 of nav strip k) hit the leaf box; recurses on p4 (when a hit happened) and
// always on p0. Every inserted leaf is also appended to the global leaf registry.
// NONMATCHING: 99.8% same code; the global registry count/capacity are loaded into r3/r5 instead of r4/r3
void COB::Q3BoxInsertNavNodeTriangle(COB_tt_NavNode_* nav, COB_tt_Q3node_* node, unsigned short a, unsigned short b, const MTH_tt_Vector3* p, const MTH_tt_Vector3* q) {
    long found;
    unsigned short k;
    unsigned short base;
    long i;
    COB_tt_Q3leaf_* leaf;
    leaf = node->p8;
    found = 0;
    for (k = 0; k < 2; k++) {
        if (((float)__fsel(leaf->b.x - q[k].x, q[k].x, leaf->b.x) - (float)__fsel(p[k].x - leaf->a.x, p[k].x, leaf->a.x)) *
            ((float)__fsel(leaf->b.y - q[k].y, q[k].y, leaf->b.y) - (float)__fsel(p[k].y - leaf->a.y, p[k].y, leaf->a.y)) > 0.0f) {
            base = k ? nav->counts[0] + 1 : 1;
            for (i = 0; i < nav->counts[k] - 1; i++) {
                if (b_2DQ3TriangleTB(lbl_8054DF0C, lbl_8054DF0C + (i + base), lbl_8054DF0C + (i + base + 1), &leaf->a, &leaf->b)) {
                    found = 1;
                    break;
                }
            }
        }
        if (found) break;
    }
    if (found) {
        if (node->p4) {
            Q3BoxInsertNavNodeTriangle(nav, node->p4, a, b, p, q);
        } else {
            unsigned short cnt = leaf->n18;
            if (cnt == 0 || b != ((COB_tt_Q3Pair*)leaf->list)[cnt - 1].b || a != ((COB_tt_Q3Pair*)leaf->list)[cnt - 1].a) {
                if (cnt + 1 > leaf->n1A) {
                    leaf->n1A = (unsigned short)(leaf->n1A + 5);
                    if (leaf->list) leaf->list = (COB_tt_Q3Ent*)fn_800404E8(lbl_804A807C, leaf->list, leaf->n1A * 4);
                    else leaf->list = (COB_tt_Q3Ent*)fn_8001CBD8(lbl_804A807C, leaf->n1A * 4);
                }
                ((COB_tt_Q3Pair*)leaf->list)[leaf->n18].a = a;
                ((COB_tt_Q3Pair*)leaf->list)[leaf->n18].b = b;
                leaf->n18++;
                if (lbl_8054DEFA + 1 > lbl_8054DEFC) {
                    lbl_8054DEFC = (unsigned short)(lbl_8054DEFC + 10);
                    if (lbl_8054DF04) lbl_8054DF04 = (COB_tt_Q3leaf_**)COB_Realloc(lbl_8054DF04, lbl_8054DEFC * 4);
                    else lbl_8054DF04 = (COB_tt_Q3leaf_**)COB_Alloc(lbl_8054DEFC * 4);
                }
                lbl_8054DF04[lbl_8054DEFA++] = leaf;
            }
        }
    }
    if (node->p0) Q3BoxInsertNavNodeTriangle(nav, node->p0, a, b, p, q);
}

extern unsigned short lbl_8054DF08;                                                 // vertex array capacity

// Registers nav node (layer, node) in the Q3 tree: builds its vertex fan (position + both silhouette lists) in the
// global vertex array, the bounding rectangle of each list, inserts it into the overlapping leaves and keeps the list
// of the leaves that received it in the node.
// NONMATCHING: 99.5% same code; the first vertex pointer and the copy destination swap registers (r8/r3)
void COB::Q3NavNodeAdd(COB_tt_Q3_* q3, unsigned short layer, unsigned short node) {
    unsigned short k;
    unsigned short i;
    unsigned short m;
    COB_tt_Layer* l;
    COB_tt_NavNode_* nav;
    l = layers[layer];
    nav = NavNodeGet(l, node);
    lbl_8054DEFA = 0;
    if (nav->counts[0] + nav->counts[1] + 1 > lbl_8054DF08) {
        lbl_8054DF08 = nav->counts[0] + nav->counts[1] + 1;
        if (lbl_8054DF0C) lbl_8054DF0C = (MTH_tt_Vector3*)COB_Realloc(lbl_8054DF0C, lbl_8054DF08 * 12);
        else lbl_8054DF0C = (MTH_tt_Vector3*)COB_Alloc(lbl_8054DF08 * 12);
    }
    MTH_tt_Vector3 mn[2], mx[2];
    COB_tt_NavPos_* pos = nav->pos;
    MTH_tt_Vector3* v0 = lbl_8054DF0C;
    v0->x = 0.01f * pos->x;
    v0->y = 0.01f * pos->y;
    v0->z = 0.01f * pos->z;
    COB_M_VecCopy1(&mn[0], lbl_8054DF0C);
    COB_M_VecCopy1(&mx[0], lbl_8054DF0C);
    COB_M_VecCopy1(&mn[1], lbl_8054DF0C);
    COB_M_VecCopy1(&mx[1], lbl_8054DF0C);
    m = 1;
    for (k = 0; k < 2; k++) {
        for (i = 0; i < nav->counts[k]; i++) {
            NavNodeSilhouettePosGet(layers[layer], nav, i, k, lbl_8054DF0C + m);
            MTH_tt_Vector3* v = lbl_8054DF0C + m;
            m++;
            mn[k].x = (float)__fsel(v->x - mn[k].x, mn[k].x, v->x);
            mn[k].y = (float)__fsel(v->y - mn[k].y, mn[k].y, v->y);
            mx[k].x = (float)__fsel(mx[k].x - v->x, mx[k].x, v->x);
            mx[k].y = (float)__fsel(mx[k].y - v->y, mx[k].y, v->y);
        }
    }
    Q3BoxInsertNavNodeTriangle(nav, q3->node, layer, node, mn, mx);
    if (lbl_8054DEFA != 0) {
        if ((nav->flags & 1) || nav->u0A >= l->u2) {
            nav->nLeaves = lbl_8054DEFA;
            nav->leaves = (COB_tt_Q3leaf_**)fn_8001CBD8(lbl_804A807C, lbl_8054DEFA * 4);
            memcpy(nav->leaves, lbl_8054DF04, lbl_8054DEFA * 4);
        }
    }
}

// Removes nav node (layer, node) from every Q3 leaf that holds it (swap with the last entry) and frees its lists.
void COB::Q3NavNodeDel(COB_tt_Q3_* q3, unsigned short layer, unsigned short node) {
    COB_tt_NavNode_* nav = NavNodeGet(layers[layer], node);
    if (nav->nLeaves != 0) {
        if ((flags6E & 3) == 0) {
            for (unsigned short i = 0; i < nav->nLeaves; i++) {
                long j;
                COB_tt_Q3leaf_* leaf = nav->leaves[i];
                for (j = leaf->n18 - 1; j >= 0; j--) {
                    COB_tt_Q3Pair* e = (COB_tt_Q3Pair*)leaf->list + j;
                    if (e->a == layer && e->b == node) {
                        leaf->n18--;
                        if (leaf->n18 != 0) memcpy(e, (COB_tt_Q3Pair*)leaf->list + leaf->n18, 4);
                        break;
                    }
                }
            }
        }
        fn_800403C4(lbl_804A807C, nav->leaves);
    }
    if (nav->counts[0] != 0) {
        fn_800403C4(lbl_804A807C, nav->pts[0]);
        nav->counts[0] = 0;
    }
    if (nav->counts[1] != 0) {
        fn_800403C4(lbl_804A807C, nav->pts[1]);
        nav->counts[1] = 0;
    }
}

// Frees the list of every Q3 leaf (list entries at stride 8, pointer at +4) and clears the leaf.
// NONMATCHING: 98.6% register allocation of the leaf loop
extern "C" void fn_8014D2E4(void* self, COB_tt_Q3_* q) {
    for (unsigned long i = 0; i < (unsigned long)q->count; i++) {
        COB_tt_Q3leaf_* leaf = q->arr + i;
        if (leaf->n18 != 0) {
            for (unsigned long k = 0; k < leaf->n18; k++) {
                fn_800403C4(lbl_804A807C, *(void**)((char*)leaf->list + k * 8 + 4));
            }
            fn_800403C4(lbl_804A807C, leaf->list);
            leaf->n18 = 0;
            leaf->n1A = 0;
            leaf->list = 0;
        }
    }
}
