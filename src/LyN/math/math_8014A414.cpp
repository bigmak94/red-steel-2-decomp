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
struct COB_tt_Q3Root { long count; COB_tt_Q3leaf_* arr; COB_tt_Q3node_* node; };     // count +0x00, leaves +0x04, root node +0x08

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

struct COB_tt_NavNode_ { char p0[0x34]; unsigned short counts[2]; };                // counts[k] at +0x34

struct COB {
    long b_2DQ3TriangleTB(MTH_tt_Vector3* p1, MTH_tt_Vector3* p2, MTH_tt_Vector3* p3, MTH_tt_Vector3* p4, MTH_tt_Vector3* p5);
    void Q3_RecursiveNodeFree(COB_tt_Q3node_* n);
    void Q3BoxInsertNavNodeTriangle(COB_tt_NavNode_* nav, COB_tt_Q3node_* node, unsigned short a, unsigned short b, const MTH_tt_Vector3* p, const MTH_tt_Vector3* q);
};

extern MTH_tt_Vector3* lbl_8054DF0C;                                                // vertex array base
extern unsigned short lbl_8054DEFA;                                                 // global leaf registry count
extern unsigned short lbl_8054DEFC;                                                 // global leaf registry capacity
extern void* lbl_8054DF04;                                                          // global leaf registry (pointers)
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);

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

// Recomputes the box (leaf a, b) of a Q3 node from the leaves of its p4 child and of the p0 chain after it.
// NONMATCHING: 85% same logic, paired-single copy scheduling and the loop rotation differ
extern "C" void fn_8014BA24(void* self, COB_tt_Q3node_* n) {
    if (n->p4 && n->p4->p8) fn_8014BA24(self, n->p4);
    if (n->p0 && n->p0->p8) fn_8014BA24(self, n->p0);
    if (n && n->p8 && n->p8->n18 != 0) return;
    COB_tt_Q3node_* c = n->p4;
    if (c == 0) return;
    COB_tt_Q3leaf_* src = c->p8;
    if (src == 0) return;
    COB_tt_Q3leaf_* dst = n->p8;
    MTH_M_VecCopy(&dst->a, &src->a);
    MTH_M_VecCopy(&dst->b, &src->b);
    MTH_tt_Vector3 as, bs;
    for (COB_tt_Q3node_* q = c->p0; q && q->p8; q = q->p0) {
        COB_tt_Q3leaf_* s = q->p8;
        MTH_M_VecCopy(&bs, &s->b);
        MTH_M_VecCopy(&as, &s->a);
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
// NONMATCHING: 95% same calls and branches, register allocation of the loops differs
extern "C" void fn_8014BE64(void* self, COB_tt_Q3Root* q) {
    for (long i = 0; i < q->count; i++) {
        COB_tt_Q3leaf_* leaf = q->arr + i;
        for (long j = leaf->n18 - 1; j >= 0; j--) {
            if (leaf->list[j].v2 == 0) {
                leaf->n18 = leaf->n18 - 1;
                if (j != leaf->n18) memcpy(&leaf->list[j], &leaf->list[leaf->n18], 8);
            }
        }
        if (leaf->n18 == 0) {
            fn_800403C4(lbl_804A807C, leaf->list);
            leaf->list = 0;
        } else {
            unsigned short cnt = leaf->n18;
            leaf->n1A = cnt;
            leaf->list = (COB_tt_Q3Ent*)fn_800404E8(lbl_804A807C, leaf->list, cnt * 8);
        }
    }
    for (long k = 0; k < q->count; k++) fn_8014BB98(self, q->arr + k);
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
extern "C" void fn_8014C148(void* self, void* a, COB_tt_Q3node_* n, void* b);

// Q3 tree walk: leaves with more than 10 entries are split (fn_8014C148), then both children are visited.
// NONMATCHING: 98.5% same calls and branches, register allocation differs
extern "C" void fn_8014CA58(void* self, void* a, COB_tt_Q3node_* n, void* b) {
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

// Inserts the pair (a, b) into the leaves under node whose box a..b the two quads p[k] q[k] overlap and whose
// fan triangles (vertex 0, m, m+1) hit the leaf box; recurses on p4 (when a hit happened) and always on p0.
// NONMATCHING: 74% same calls and branches, fsel/register order and the loop layout differ
void COB::Q3BoxInsertNavNodeTriangle(COB_tt_NavNode_* nav, COB_tt_Q3node_* node, unsigned short a, unsigned short b, const MTH_tt_Vector3* p, const MTH_tt_Vector3* q) {
    COB_tt_Q3leaf_* leaf = node->p8;
    long found = 0;
    for (unsigned long k = 0; k < 2; k++) {
        float mnx = (float)__fsel(leaf->b.x - q[k].x, q[k].x, leaf->b.x);
        float mny = (float)__fsel(leaf->b.y - q[k].y, q[k].y, leaf->b.y);
        float mxx = (float)__fsel(p[k].x - leaf->a.x, p[k].x, leaf->a.x);
        float mxy = (float)__fsel(p[k].y - leaf->a.y, p[k].y, leaf->a.y);
        if ((mnx - mxx) * (mny - mxy) > 0.0f) {
            unsigned short base = 1;
            if (k != 0) base = nav->counts[0] + 1;
            for (long i = 0; i < (long)nav->counts[k] - 1; i++) {
                unsigned long m = base + i;
                if (b_2DQ3TriangleTB(lbl_8054DF0C, lbl_8054DF0C + m, lbl_8054DF0C + (m + 1), &leaf->a, &leaf->b)) {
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
            unsigned short* pr = (unsigned short*)leaf->list;
            long dup = 0;
            if (cnt != 0) {
                if (pr[2 * (cnt - 1) + 1] == b && pr[2 * (cnt - 1)] == a) dup = 1;
            }
            if (!dup) {
                if (cnt + 1 > leaf->n1A) {
                    leaf->n1A = leaf->n1A + 5;
                    if (leaf->list) leaf->list = (COB_tt_Q3Ent*)fn_800404E8(lbl_804A807C, leaf->list, leaf->n1A * 4);
                    else leaf->list = (COB_tt_Q3Ent*)fn_8001CBD8(lbl_804A807C, leaf->n1A * 4);
                }
                pr = (unsigned short*)leaf->list;
                pr[2 * cnt] = a;
                pr[2 * cnt + 1] = b;
                leaf->n18 = leaf->n18 + 1;
                unsigned short gcount = lbl_8054DEFA;
                if (gcount + 1 > lbl_8054DEFC) {
                    lbl_8054DEFC = lbl_8054DEFC + 10;
                    if (lbl_8054DF04) lbl_8054DF04 = fn_800404E8(lbl_804A807C, lbl_8054DF04, lbl_8054DEFC * 4);
                    else lbl_8054DF04 = fn_8001CBD8(lbl_804A807C, lbl_8054DEFC * 4);
                }
                ((COB_tt_Q3leaf_**)lbl_8054DF04)[gcount] = leaf;
                lbl_8054DEFA = gcount + 1;
            }
        }
    }
    if (node->p0) Q3BoxInsertNavNodeTriangle(nav, node->p0, a, b, p, q);
}

// Frees the list of every Q3 leaf (list entries at stride 8, pointer at +4) and clears the leaf.
// NONMATCHING: 98.6% register allocation of the leaf loop
extern "C" void fn_8014D2E4(void* self, COB_tt_Q3Root* q) {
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
