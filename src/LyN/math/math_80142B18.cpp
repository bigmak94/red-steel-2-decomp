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
struct COB_tt_Layer { unsigned short u0; char p2[0x76]; COB_tt_TriEntry_* p78; };   // +0x00 layer id, +0x78 tri table
struct COB_tt_Vector3;
struct COB_tt_NavNode_ { COB_tt_Vector3* pv; char p4[0x06]; unsigned short uA; unsigned short uC; char pE[0x06];
                         unsigned long flags14; unsigned long u18; };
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
struct COB_tt_Wall_ {                                // wall record: count +2, cap +4, flags +8, entries +0x10
    char p0[0x02];
    unsigned short u2;
    unsigned short u4;
    char p6[0x02];
    unsigned long flags8;
    char p0C[0x04];
    unsigned short* p10;
};
struct COB_tt_NavLink_ {                             // link record: count +4, cap +6, entries +0x1C
    char p0[0x04];
    unsigned short u4;
    unsigned short u6;
    char p8[0x14];
    unsigned short* p1C;
};
extern "C" void* memset(void* d, int c, unsigned long n);
struct MTH_tt_TrMatrix { char pad[0x90]; };
struct ViD_tt_RayCast { char p0[0x24]; float dist; char p28[0x34]; };   // 0x5C bytes, dist at +0x24
class ViD { public: void InitRayCast(ViD_tt_RayCast* ray, unsigned long mask, MTH_tt_Vector3* from, unsigned long flags); };
struct INT_tt_RayCast;
class K3D_geometric {
public:
    long b_RayCast(MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, INT_tt_RayCast* r,
                   unsigned long* p1, unsigned long* p2, unsigned long* p3, unsigned long* p4,
                   unsigned long (*f1)(unsigned long), unsigned long (*f2)(unsigned long), unsigned long u, float f);
};
extern void* lbl_8054DD84;
extern float lbl_8054FB30;
extern "C" void fn_80085184(void* m);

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

// NONMATCHING: 97.9% one extra stack word, entry store order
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
            t->u6 = t->u6 + 0xA;
            if (t->p10 != 0) {
                t->p10 = (COB_tt_WallEnt_*)fn_800404E8(lbl_804A807C, t->p10, t->u6 * 4);
            } else {
                t->p10 = (COB_tt_WallEnt_*)fn_8001CBD8(lbl_804A807C, t->u6 * 4);
            }
        }
        t->p10[t->u4].c = c;
        t->p10[t->u4].d = d;
        t->u4 = t->u4 + 1;
        return;
    }
    if (t->u0 != 0) {
        t->pC = (COB_tt_WallEnt_*)fn_800404E8(lbl_804A807C, t->pC, (t->u0 + 1) * 4);
    } else {
        t->pC = (COB_tt_WallEnt_*)fn_8001CBD8(lbl_804A807C, (t->u0 + 1) * 4);
    }
    t->pC[t->u0].c = c;
    t->pC[t->u0].d = d;
    t->u0 = t->u0 + 1;
}

// NONMATCHING: 92.2% loop body scheduled differently (target keeps the ctr loop shape)
// Removes every entry with first value c from the wall list of the triangle (a, b) (engine 0x80144D28).
void COB::TriangleWallDel(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c) {
    COB_tt_WallList_* t = (COB_tt_WallList_*)layer->p78[a].p4[b];
    if (t != 0) {
        COB_tt_Wall_* w = NavWallGet(layer, c);
        if ((w->flags8 & 1) != 0) {
            long k = (long)t->u4 - 1;
            if (k >= 0) {
                for (unsigned long n = k + 1; n != 0; n--) {
                    if (c == t->p10[k].c) {
                        t->u4 = t->u4 - 1;
                        t->p10[k].c = t->p10[t->u4].c;
                        t->p10[k].d = t->p10[t->u4].d;
                    }
                    k--;
                }
            }
        } else {
            long k = (long)t->u0 - 1;
            if (k >= 0) {
                for (unsigned long n = k + 1; n != 0; n--) {
                    if (c == t->pC[k].c) {
                        t->u0 = t->u0 - 1;
                        t->pC[k].c = t->pC[t->u0].c;
                        t->pC[k].d = t->pC[t->u0].d;
                    }
                    k--;
                }
            }
        }
    }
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

// NONMATCHING: 99.4% stack slot order of the ray record and the -1 stores
// NONMATCHING: 86.7% loop shape of the two searches (target reuses the wall pointer across the link loop)
// Removes the cut a from the link list of b (searching from the end), and the cut b from the wall list of a (engine 0x8014506C).
void COB::NavCutterDel(COB_tt_Layer* layer, unsigned short a, unsigned short b) {
    COB_tt_Wall_* w = NavWallGet(layer, a);
    COB_tt_NavLink_* l = NavLinkGet(layer, b);
    long k = (long)l->u4 - 1;
    if (k >= 0) {
        for (unsigned long n = k + 1; n != 0; n--) {
            if (a == l->p1C[k]) {
                l->u4 = l->u4 - 1;
                l->p1C[k] = l->p1C[l->u4];
                break;
            }
            k--;
        }
    }
    k = (long)w->u2 - 1;
    if (k >= 0) {
        for (unsigned long n = k + 1; n != 0; n--) {
            if (b == w->p10[k]) {
                w->u2 = w->u2 - 1;
                w->p10[k] = w->p10[w->u2];
                break;
            }
            k--;
        }
    }
}

// NONMATCHING: 92.3% grow branch and store order
// Appends the cut a to the link list of b and the cut b to the wall list of a (engine 0x80145174).
void COB::NavCutterAdd(COB_tt_Layer* layer, unsigned short a, unsigned short b) {
    COB_tt_Wall_* w = NavWallGet(layer, a);
    COB_tt_NavLink_* l = NavLinkGet(layer, b);
    if ((long)l->u4 + 1 > (long)l->u6) {
        l->u6 = l->u6 + 0xA;
        if (l->p1C != 0) {
            l->p1C = (unsigned short*)fn_800404E8(lbl_804A807C, l->p1C, l->u6 * 2);
        } else {
            l->p1C = (unsigned short*)fn_8001CBD8(lbl_804A807C, l->u6 * 2);
        }
    }
    l->p1C[l->u4] = a;
    l->u4 = l->u4 + 1;
    if ((long)w->u2 + 1 > (long)w->u4) {
        w->u4 = w->u4 + 0x14;
        if (w->p10 != 0) {
            w->p10 = (unsigned short*)fn_800404E8(lbl_804A807C, w->p10, w->u4 * 2);
        } else {
            w->p10 = (unsigned short*)fn_8001CBD8(lbl_804A807C, w->u4 * 2);
        }
    }
    w->p10[w->u2] = b;
    w->u2 = w->u2 + 1;
}

// NONMATCHING: 92.3% block order of the two append paths (4 bytes of extra code)
// Collects the node indices of the silhouette nodes around pt that the layer's path must cut (engine 0x801452B8).
extern "C" void fn_801452B8(COB* self, COB_tt_Layer* layer, COB_tt_NavNode_* prev, COB_tt_Vector3* pt) {
    MTH_tt_Vector3 q;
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
                        self->NavNodeInSilhouetteZone(layer, n, pt, (unsigned short)(ok - 1)) != 0) {
                        if ((long)lbl_8054DEEC + 1 > (long)lbl_8054DEEE) {
                            lbl_8054DEEE = lbl_8054DEEE + 0xA;
                            if (lbl_8054DEF0 != 0) {
                                lbl_8054DEF0 = (unsigned short*)fn_800404E8(lbl_804A807C, lbl_8054DEF0, lbl_8054DEEE * 2);
                            } else {
                                lbl_8054DEF0 = (unsigned short*)fn_8001CBD8(lbl_804A807C, lbl_8054DEEE * 2);
                            }
                        }
                        lbl_8054DEF0[lbl_8054DEEC] = e->node;
                        lbl_8054DEEC = lbl_8054DEEC + 1;
                    }
                }
            }
        }
    }
    for (unsigned long k = lbl_8054DEA8; k != lbl_8054DEAC; k = (k + 1) % lbl_8054DEA0) {
        COB_tt_RecEnt_* r = &lbl_8054DEB0[k];
        if (r->owner == (void*)self && r->layer == layer->u0) {
            COB_tt_NavNode_* n = self->NavNodeGet(layer, r->node);
            if ((n->flags14 & 1) == 0) {
                if (self->NavNodeInSilhouetteZone(layer, n, pt) == 0) {
                    continue;
                }
            }
            if (prev == 0 || prev->uA == 0xFFFF || self->NavNodeInSilhouetteZone(layer, prev, n->pv) != 0) {
                if ((long)lbl_8054DEEC + 1 > (long)lbl_8054DEEE) {
                    lbl_8054DEEE = lbl_8054DEEE + 0xA;
                    if (lbl_8054DEF0 != 0) {
                        lbl_8054DEF0 = (unsigned short*)fn_800404E8(lbl_804A807C, lbl_8054DEF0, lbl_8054DEEE * 2);
                    } else {
                        lbl_8054DEF0 = (unsigned short*)fn_8001CBD8(lbl_804A807C, lbl_8054DEEE * 2);
                    }
                }
                lbl_8054DEF0[lbl_8054DEEC] = r->node;
                lbl_8054DEEC = lbl_8054DEEC + 1;
            }
        }
    }
}

// NONMATCHING: 85.8% loop counters and stack layout (logic follows the asm)
// Collects the nodes around pt that the wall ray cast does not block (engine 0x801455B0); returns the count written to out.
extern "C" unsigned long fn_801455B0(COB* self, COB_tt_Layer* layer, unsigned long packed, const MTH_tt_Vector3* pt,
                                     unsigned long maxn, unsigned long* out) {
    unsigned long flags = 0xD | 0x30;
    unsigned long n = 0;
    COB_tt_Vector3 v;
    unsigned long lo, hi;
    COB_Vec3Copy(&v, pt);
    lo = (unsigned char)packed;
    hi = packed >> 8;
    fn_80146E74(self, layer, &v, &lo, &hi);
    fn_801452B8(self, layer, 0, &v);
    for (unsigned long i = 0; i < lbl_8054DEEC; i++) {
        unsigned short idx = lbl_8054DEF0[i];
        COB_tt_NavNode_* node = self->NavNodeGet(layer, idx);
        flags = (node->flags14 & 0x10) != 0 ? (flags & 0xFFFFFFFD) : (flags | 2);
        if (self->NavWallRayCast(layer, &v, packed, 0xFFFF, 0xFFFF, node->pv, node->u18, node->uA, node->uC,
                                 0xFFFF, 0xFFFF, flags) == 0) {
            out[n] = idx;
            n++;
            if (n == maxn) {
                return n;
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
    unsigned long u3, u4;
    fn_80085184(&m);
    ((ViD*)lbl_8054DD84)->InitRayCast(&ray, 0, 0, 1);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = -1.0f;
    ray.dist = f;
    a = -1;
    b = -1;
    return p24->b_RayCast(&m, p, &dir, (INT_tt_RayCast*)&ray, &a, &b, &u3, &u4, 0, 0, p18->u14, 0.0f);
}

// Same search from a layer point: converts it to a float vector, then uses the MTH overload (engine 0x801457E8).
void COB::NavTriGet(COB_tt_Vector3* p, float f, unsigned long& a, unsigned long& b) {
    MTH_tt_Vector3 v;
    COB_Vec3Copy(&v, p);
    NavTriGet(&v, f, a, b);
}

// NONMATCHING: 92.7% loop shape and the NavTriGet fallback order
// Walks the ray-cast chain from the packed start (lo byte a, next byte b) until it settles; falls back to a NavTriGet (engine 0x80145844).
extern "C" long fn_80145844(COB* self, MTH_tt_Vector3* d, unsigned long* arg2, MTH_tt_Vector3* c, float farg0) {
    MTH_tt_Vector3 g;
    float e;
    unsigned long a, b;
    unsigned long prevA = 0xFFFFFFFF;
    unsigned long prevB = 0xFFFFFFFF;
    unsigned long iter = 0;
    long found = 0;
    unsigned long v = *arg2;
    if (v != 0xFFFFFFFF) {
        b = v >> 8;
        a = (unsigned char)v;
        *arg2 = 0xFFFFFFFF;
        for (;;) {
            unsigned long t24 = prevA;
            unsigned long t23 = prevB;
            prevA = a;
            prevB = b;
            iter++;
            self->NavNextTriGet(a, b, lbl_8054FB30, c, d, e, &g);
            if (a == 0xFFFFFFFF) {
                break;
            }
            if (a == prevA && b == prevB) {
                *arg2 = (unsigned char)a | (b << 8);
                break;
            }
            if ((a != t24 || b != t23) && iter < 1000) {
                continue;
            }
            break;
        }
    }
    if (*arg2 == 0xFFFFFFFF) {
        found = 1;
        if (self->NavTriGet(d, farg0, a, b) != 0) {
            *arg2 = (unsigned char)a | (b << 8);
        }
    }
    return found;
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

// Not written yet (packet D0289): NavNextTriGet, NavBuildWallInfo, NavEdgeConvex, NavMinkowski_Sum, fn_80145A40.
