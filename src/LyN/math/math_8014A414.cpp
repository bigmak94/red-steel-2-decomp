// COB 2D triangle and plane helpers, engine functions 0x8014A414-0x8014A7C4 (packet D0272).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                                                     // engine heap
extern "C" void fn_800403C4(void* heap, void* p);

struct COB_tt_Q3node_;
struct COB_tt_Q3leaf_ {
    MTH_tt_Vector3 a;                  // +0x00
    MTH_tt_Vector3 b;                  // +0x0C
    unsigned short n18;                // +0x18
    unsigned short n1A;                // +0x1A
    unsigned short* list;              // +0x1C
};
struct COB_tt_Q3node_ {
    COB_tt_Q3node_* p0;                // +0x00
    COB_tt_Q3node_* p4;                // +0x04
    COB_tt_Q3leaf_* p8;                // +0x08
};

extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);                // out = in * s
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

struct COB {
    long b_2DQ3TriangleTB(MTH_tt_Vector3* p1, MTH_tt_Vector3* p2, MTH_tt_Vector3* p3, MTH_tt_Vector3* p4, MTH_tt_Vector3* p5);
    void Q3_RecursiveNodeFree(COB_tt_Q3node_* n);
};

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

struct COB_tt_Q3Count { COB_tt_Q3Count* c0; COB_tt_Q3Count* c4; long n8; };

// Adds delta to the count of every node of a binary tree (children at +4 first, then +0).
extern "C" void fn_8014BFA8(void* self, COB_tt_Q3Count* n, long delta) {
    if (n) {
        if (n->c4) fn_8014BFA8(self, n->c4, delta);
        if (n->c0) fn_8014BFA8(self, n->c0, delta);
        n->n8 += delta;
    }
}

struct COB_tt_Q3Ent { char p0[2]; unsigned short v2; char p4[4]; };                 // stride 0x08
struct COB_tt_Q3List { char p0[0x18]; unsigned short count; char p1[0x1c - 0x1a]; COB_tt_Q3Ent* ents; };

extern "C" long fn_8014CAFC(void* self, COB_tt_Q3List* q);
extern "C" void fn_8014BB98(void* self, COB_tt_Q3leaf_* leaf, COB_tt_Q3node_* n, void* b);
extern "C" void fn_8014C148(void* self, void* a, COB_tt_Q3node_* n, void* b);

// Q3 tree walk: leaves with more than 10 entries are split (fn_8014C148), then both children are visited.
// NONMATCHING: 98.5% same calls and branches, register allocation differs
extern "C" void fn_8014CA58(void* self, void* a, COB_tt_Q3node_* n, void* b) {
    if (n) {
        fn_8014BB98(self, n->p8, n, b);
        if (fn_8014CAFC(self, (COB_tt_Q3List*)n->p8) > 10) {
            fn_8014C148(self, a, n, b);
            if (n->p4) fn_8014CA58(self, a, n->p4, b);
        }
        if (n->p0) fn_8014CA58(self, a, n->p0, b);
    }
}

// Sum of the u16 field at +2 of every entry of a list.
// NONMATCHING: 52% size differs (loop shape), logic checked against the asm
extern "C" long fn_8014CAFC(void* self, COB_tt_Q3List* q) {
    long sum = 0;
    for (unsigned short k = 0; k < q->count; k++) {
        sum += *(unsigned short*)((char*)q->ents + k * 8 + 2);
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

struct COB_tt_Q3Root { long count; COB_tt_Q3leaf_* arr; };                        // count +0x00, leaves +0x04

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
