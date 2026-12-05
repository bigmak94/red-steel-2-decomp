// COB navigation path pool and mesh helpers, engine functions 0x80142B18-0x80145F30 (packet D0289, part of a larger TU).
// Path pool lbl_804B2AC8: u0 active count, u2 record high-water mark, u4 active list head, u6 active list tail,
// u8 free list head, u14 (u32) = 3, u20 (u32) = 2, p24 record array (stride 0x58). Record: +0x00 layer, +0x0C/+0x0E/+0x12
// node indices, +0x14 next, +0x16 prev, +0x18 free-next, +0x24 flags (0x8 = free), +0x40 heap block, +0x44 count.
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
struct COB_tt_Layer { char p0[0x78]; COB_tt_TriEntry_* p78; };   // only the field used here
struct COB_tt_Path_ {                                // 0x58 bytes
    void* layer;                                     // +0x00 (a COB_tt_Layer*)
    char p04[0x08];
    unsigned short u0C;                              // +0x0C
    unsigned short u0E;                              // +0x0E
    char p10[0x02];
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
    unsigned long p44;                               // +0x44
    char p48[0x10];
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

struct COB_tt_Vector3 { short x; short y; float z; };   // 8 bytes, layer point (x, y in 0.01 units)

struct COB {
    char p0[0x70];
    COB_tt_Layer** p70;                              // +0x70 layer table indexed by the path's u0C
    static void NavPathDel(unsigned short idx);
    static void NavPathDel(COB* self);
    static void NavPathDataInit();
    void NavNodeDel(COB_tt_Layer* layer, unsigned short node);
    void TriangleNavLinkAdd(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c);
    void TriangleNavLinkDel(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c);
    void NavNextTriGet(unsigned long& a, unsigned long& b, float f, MTH_tt_Vector3* c, MTH_tt_Vector3* d,
                       float& e, MTH_tt_Vector3* g);
    void NavTriGet(MTH_tt_Vector3* p, float f, unsigned long& a, unsigned long& b);
    void NavTriGet(COB_tt_Vector3* p, float f, unsigned long& a, unsigned long& b);
};

void COB_Vec3Copy(COB_tt_Vector3* dst, const MTH_tt_Vector3* src);
void COB_Vec3Copy(MTH_tt_Vector3* dst, const COB_tt_Vector3* src);
void COB_Vec3Add(COB_tt_Vector3* out, const COB_tt_Vector3* a, const MTH_tt_Vector3* b);
int COB_Vec3Intersection(const COB_tt_Vector3* a, const COB_tt_Vector3* b, const COB_tt_Vector3* c,
                         const COB_tt_Vector3* d, COB_tt_Vector3* out);
float COB_f32_Vec3SqrNorm(const COB_tt_Vector3* v);
extern "C" float fn_80032FAC(float x);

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

// NONMATCHING: 99.9% stack vector slots assigned one register off
// Next triangle along a path, then the copies of the two wall points it returns (engine 0x801430D8).
extern "C" void fn_801430D8(COB* self, unsigned long* a, unsigned long* b, float f, COB_tt_Vector3* d,
                            COB_tt_Vector3* e, float* g, COB_tt_Vector3* h) {
    MTH_tt_Vector3 v8, v14, v20;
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

// Layer point a plus a float vector b scaled by 100.
void COB_Vec3Add(COB_tt_Vector3* out, const COB_tt_Vector3* a, const MTH_tt_Vector3* b) {
    out->x = a->x + (short)(b->x * 100.0f);
    out->y = a->y + (short)(b->y * 100.0f);
    out->z = b->z * 100.0f + a->z;
}

// NONMATCHING: 79.5% register allocation of the coordinate temporaries and the float tail schedule differ
// Intersection of segment a-b with segment c-d in layer units (16-bit x, y); z interpolates the first point.
int COB_Vec3Intersection(const COB_tt_Vector3* a, const COB_tt_Vector3* b, const COB_tt_Vector3* c,
                         const COB_tt_Vector3* d, COB_tt_Vector3* out) {
    short ax = a->x;
    short bx = b->x;
    short cx = c->x;
    short dx = d->x;
    int ex = bx - ax;
    int fx = cx - dx;
    short lo1, hi1;
    if (ex < 0) {
        lo1 = bx;
        hi1 = ax;
    } else {
        lo1 = ax;
        hi1 = bx;
    }
    if (fx > 0) {
        if (hi1 < dx || cx < lo1) {
            return 0;
        }
    } else {
        if (hi1 < cx || dx < lo1) {
            return 0;
        }
    }
    short ay = a->y;
    short by = b->y;
    short cy = c->y;
    short dy = d->y;
    int ey = by - ay;
    int fy = cy - dy;
    short lo2, hi2;
    if (ey < 0) {
        lo2 = by;
        hi2 = ay;
    } else {
        lo2 = ay;
        hi2 = by;
    }
    if (fy > 0) {
        if (hi2 < dy || cy < lo2) {
            return 0;
        }
    } else {
        if (hi2 < cy || dy < lo2) {
            return 0;
        }
    }
    int den = ey * fx - ex * fy;
    if (den == 0) {
        return 0;
    }
    int acx = ax - cx;
    int acy = ay - cy;
    int tn = fy * acx - fx * acy;
    if (den > 0) {
        if (tn < 0 || tn > den) {
            return 0;
        }
    } else {
        if (tn > 0 || tn < den) {
            return 0;
        }
    }
    int un = ex * acy - ey * acx;
    if (den > 0) {
        if (un < 0 || un > den) {
            return 0;
        }
    } else {
        if (un > 0 || un < den) {
            return 0;
        }
    }
    int tx = tn * ex;
    int hx;
    if ((tx >= 0 && den >= 0) || (tx < 0 && den < 0)) {
        hx = den / 2;
    } else {
        hx = -den / 2;
    }
    out->x = (short)(ax + (short)((tx + hx) / den));
    int ty = tn * ey;
    int hy;
    if ((ty >= 0 && den >= 0) || (ty < 0 && den < 0)) {
        hy = den / 2;
    } else {
        hy = -den / 2;
    }
    out->y = (short)(ay + (short)((ty + hy) / den));
    float t = ((float)((out->x - ax) * ex) + (float)((out->y - ay) * ey)) /
              ((float)(ex * ex) + (float)(ey * ey));
    float za = a->z;
    out->z = (t >= 0.0f) ? ((t - 1.0f >= 0.0f) ? za : ((1.0f - t) * za + za * t)) : za;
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

// NONMATCHING: 94.9% one extra stack word, count reloaded after the store in the target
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
        t->uA = t->uA + 0x14;
        if (t->p14 != 0) {
            t->p14 = (unsigned short*)fn_800404E8(lbl_804A807C, t->p14, t->uA * 2);
        } else {
            t->p14 = (unsigned short*)fn_8001CBD8(lbl_804A807C, t->uA * 2);
        }
    }
    t->p14[t->u8] = c;
    ++t->u8;
}

// NONMATCHING: 92.4% loop register allocation (target uses the reverse counter layout)
// Removes c from the triangle link list (a, b) of the layer (searching from the end), then shrinks the block.
void COB::TriangleNavLinkDel(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c) {
    COB_tt_TriList_* t = layer->p78[a].p4[b];
    if (t != 0) {
        long k = (long)t->u8 - 1;
        if (k >= 0) {
            for (unsigned long n = k + 1; n != 0; n--) {
                if (c == t->p14[k]) {
                    t->u8 = (unsigned short)(t->u8 - 1);
                    t->p14[k] = t->p14[t->u8];
                    break;
                }
                k--;
            }
        }
        if ((long)t->u8 < ((long)t->uA >> 1)) {
            t->uA = (unsigned short)((((long)t->u8 / 20) + 1) * 20);
            t->p14 = (unsigned short*)fn_800404E8(lbl_804A807C, t->p14, t->uA * 2);
        }
    }
}

// Same search from a layer point: converts it to a float vector, then uses the MTH overload (engine 0x801457E8).
void COB::NavTriGet(COB_tt_Vector3* p, float f, unsigned long& a, unsigned long& b) {
    MTH_tt_Vector3 v;
    COB_Vec3Copy(&v, p);
    NavTriGet(&v, f, a, b);
}

// NONMATCHING: 98.3% loop register allocation
// Copies the node index list of a valid path record into out[] (32-bit words); the last word is the record's u0E.
extern "C" unsigned long fn_801459BC(unsigned long idx, unsigned long* out) {
    COB_tt_Path_* r = &lbl_804B2AC8.p24[idx];
    if ((r->flags24 & 1) != 0 && r->p34 == 0) {
        long i = 0;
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

// Not written yet (packet D0289): NavNextTriGet, NavBuildWallInfo, NavEdgeConvex, NavMinkowski_Sum, TriangleWallAdd,
// TriangleWallDel, NavCutterDel, NavCutterAdd, fn_801452B8, fn_801455B0, NavTriGet(MTH_tt_Vector3*), fn_80145844, fn_80145A40.
