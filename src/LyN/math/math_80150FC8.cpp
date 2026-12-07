// COB navigation zones, wall ray casts and bounding-volume collision entry points, engine functions
// 0x80150FC8-0x80155168 (packet D0301, part of a larger TU).
#include "LyN/lyn.h"

// MTH_M_VecCopy with an allocated paired-single register (the fixed-f0 form keeps f0 out of the function).
#define COB_M_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }

struct COB_tt_Vector3 { short x; short y; float z; };   // 8 bytes, layer point
struct MTH_tt_TrMatrix { char m[0x80]; MTH_tt_Vector3 t; char pad[4]; };   // t at +0x80 (translation)
struct COB_tt_GameMaterial;
// Ray-cast hit record (shared head of INT_tt_RayCast / ViD_tt_RayCast).
struct INT_tt_RayCast {
    MTH_tt_Vector3 hit;                // +0x00 hit point
    MTH_tt_Vector3 n;                  // +0x0C normal
    MTH_tt_Vector3 n2;                 // +0x18 normal copy
    float t;                           // +0x24 distance along the ray
    long f28;                          // +0x28 (-1 = no element)
};
struct COB_tt_GameMaterialList_ { COB_tt_GameMaterial* entries; unsigned long count; };
struct MTH_tt_Matrix44;
struct COB_tt_NavPair_ { unsigned short a; unsigned short b; };                  // 4 bytes
struct COB_tt_NavRow_ {                                                            // row record
    unsigned short n0;                 // +0x00 count of list A
    char p2[2];
    unsigned short n4;                 // +0x04 count of list B
    char p6[6];
    COB_tt_NavPair_* a;                // +0x0C
    COB_tt_NavPair_* b;                // +0x10
};
struct COB_tt_NavIdx_ { char p0[4]; COB_tt_NavRow_** rows; };                    // layer+0x78, stride 8
struct COB_tt_NavEnt_ { short x; short y; float z; };                             // 8 bytes
struct COB_tt_NavWall_ {               // stride 0x24, layer+0x94 array
    unsigned short u0;                 // +0x00 count
    char p2[4];
    unsigned short u6;                 // +0x06 (COB u8 > 5)
    unsigned long u08;                 // +0x08 (COB u8 > 4)
    unsigned short* list;              // +0x0C u16 list (count entries)
    char p10[4];
    unsigned long* blk;                // +0x14 block: (count>>5)+1 words, then the float list
    float* fl;                         // +0x18 float list (count entries)
    COB_tt_Vector3* ent;               // +0x1C (COB u8 >= 9) wall points, stride 8
    char p20[4];
};
struct COB_tt_Layer {
    char p0[2];
    unsigned short u2;                 // +0x02 base index of the triangle records
    char p4[0x74];
    COB_tt_NavIdx_* idx;               // +0x78
    char p7C[0x94 - 0x7C];
    COB_tt_NavWall_* walls;            // +0x94
    char* tris;                        // +0x98 triangle records, stride 0x304
};
// Navigation node (0x40 bytes): position, owning wall / point, flags and the packed triangle it lies in.
struct COB_tt_NavNode_ {
    COB_tt_Vector3* p0;                // +0x00 position
    char p4[6];
    unsigned short u0A;                // +0x0A wall index
    unsigned short u0C;                // +0x0C point index on that wall
    char p0E[6];
    unsigned long u14;                 // +0x14 flags (1 = free node: the ray goes straight along x)
    unsigned long u18;                 // +0x18 packed triangle (low byte = element, then index << 8)
};
// Dynamic wall record (layer +0x98, stride 0x304), indexed by wall - layer->u2.
struct COB_tt_DynWall_ {
    char p0[0xE0];
    MTH_tt_Vector3 vE0;                // +0x0E0 facing axis (object space)
    char pEC[0x13C - 0xEC];
    unsigned long u13C;                // +0x13C flags (2 = off, 0x40 = one-sided, 0x4000 = door)
    unsigned long u140;                // +0x140 material mask
};
// Ponderation table (lbl_804B2AF0): per-material weights and masks of the navigation.
struct COB_tt_PondTbl_ {
    char p0[4];
    unsigned long u4;                  // +0x04 required material mask (-1 = none)
    unsigned long u8;                  // +0x08 blocking material mask
    char pC[0x1C - 0xC];
    float f1C[256];                    // +0x1C material weight: 0 = forbidden
    char p41C[0x4BC - 0x41C];
    unsigned long u4BC;                // +0x4BC extra blocking mask (flag 8)
    char p4C0[0x4E8 - 0x4C0];
};

// Zone tables: COB +0x24 -> struct with the index table at +0x6C (stride 8, rows pointer at +4, stride 0x1C).
struct COB_tt_ZoneElem_ { char p0[0x12]; unsigned short u12; char p14[8]; };   // stride 0x1C, u12 = record index
struct COB_tt_ZoneIdx_ { char p0[4]; COB_tt_ZoneElem_* rows; };                // stride 8
struct COB_tt_ZoneSet_ { char p0[0x6C]; COB_tt_ZoneIdx_* idx; };
struct COB_tt_ZoneRec_ {               // stride 0xE4
    unsigned short u0;                 // +0x00
    unsigned short u2;                 // +0x02 (count of the u16 list at +0xA0)
    unsigned long flags4;              // +0x04 zone flags (masked by lbl_8054DF1C)
    float f8[32];                      // +0x08 (filled with 1.0f on load)
    char p88[0x0C];                    // +0x88 sub-block (fn_8002CE84)
    char p94[0x0C];                    // +0x94 sub-block (fn_8002CE84)
    unsigned short* pA0;               // +0xA0 u16 list (u2 entries)
    char name[0xE4 - 0xA4];            // +0xA4 "Zone %d"
};
struct COB_tt_ZoneList_ { unsigned short count; unsigned short cap; COB_tt_ZoneRec_* recs; };   // +0x78 of COB

extern unsigned long lbl_8054DF1C;                  // zone flag mask (1 << bit)
extern char* lbl_8054DF20;                          // owner of the game-material list at +0x38
extern void* lbl_8054DD84;                          // universe (ViD singleton)

extern "C" void* fn_8006D108(void* obj, long a, long b);                  // object -> MTH_tt_TrMatrix / K3D_geometric
extern "C" long fn_8006C518(void* universe, void* mat);
extern "C" unsigned short fn_8002CC1C(unsigned char** s, long a, long b);   // read a value from the zone stream
extern "C" void fn_8002CE84(void* dst, unsigned char** s, long a, long b);
extern "C" short fn_8002CD98(unsigned char** s, long a, long b);
extern "C" float fn_8002CE54(unsigned char** s, long a, long b);
extern "C" unsigned long fn_8002CCDC(unsigned char** s, long a, long b, long c);
extern "C" void* fn_8001CBD8(void* heap, long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" int fn_8003C590(char* dst, const char* fmt, ...);
extern char lbl_804A807C[];                         // heap (an address, not a pointer variable)
extern float lbl_8054F078;                          // 1.0f
extern unsigned short lbl_8054DE98;                 // key compared with COB +0x3C

void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* m);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

class K3D_geometric {
public:
    long b_CollisionAgainstBox(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_TrMatrix* m, unsigned long f);
    long b_CollisionAgainstSphere(MTH_tt_Vector3* c, float r, unsigned long f);
    long b_CollisionAgainstTriangle(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, unsigned long f);
    long bComputeBV(MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d, unsigned long f);
    unsigned long GMatID(unsigned long a, unsigned long b, unsigned long c);
    long b_RayCast(MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, struct INT_tt_RayCast* rc, unsigned long* p0, unsigned long* p1, unsigned long* p2, unsigned long* p3, unsigned long (*f0)(unsigned long), unsigned long (*f1)(unsigned long), unsigned long flags, float r);
};

class COB {
public:
    char p0[4];
    unsigned long u4;                  // +0x04 flags (bit 0x2 = active, bit 0x01000000 = disabled)
    unsigned short u8;                 // +0x08
    char p0A[0x18 - 0x0A];
    void* p18;                         // +0x18 K3D object (flags word at +0x14)
    char p1C[0x24 - 0x1C];
    void* p24;                         // +0x24 matrix / zone block
    char p28[0x34 - 0x28];
    COB_tt_GameMaterialList_* p34;     // +0x34 material list (searched by GMatID)
    COB_tt_GameMaterialList_* p38;     // +0x38 material list
    unsigned short u3c;                // +0x3C
    char p3E[0x40 - 0x3E];
    unsigned long u40;                 // +0x40 flag mask
    char p44[0x4C - 0x44];
    float f4C;                         // +0x4C capsule radius
    float f50;                         // +0x50 capsule height
    MTH_tt_Vector3 v54;                // +0x54 capsule centre (object space)
    unsigned long u60;                 // +0x60 capsule enable
    char p64[0x78 - 0x64];
    COB_tt_ZoneList_* p78;             // +0x78 zone list

    long NavWallRayCast(COB_tt_Layer* layer, COB_tt_Vector3* p1, unsigned long tri1, unsigned short w1,
                        unsigned short i1, COB_tt_Vector3* p2, unsigned long tri2, unsigned short w2,
                        unsigned short i2, unsigned short skip, unsigned short only, unsigned long flags);
    long NavWallRayCast2(COB_tt_Layer* layer, COB_tt_NavNode_* from, COB_tt_NavNode_* to, unsigned long flags);
    long NavTriGet(COB_tt_Vector3* p, float tol, unsigned long& a, unsigned long& b);
    void NavNextTriGet(unsigned long& a, unsigned long& b, float f, MTH_tt_Vector3* c, MTH_tt_Vector3* d,
                       float& e, MTH_tt_Vector3* g);
    COB_tt_NavWall_* NavWallGet(COB_tt_Layer* layer, unsigned short idx);
    COB_tt_NavWall_* NavWallBitCheck(COB_tt_Layer* layer, unsigned short idx, unsigned short bit);
    void NavWallBitReset(COB_tt_Layer* layer);
    long NavWallIntersection(COB_tt_NavWall_* wall, unsigned short idx, COB_tt_Vector3* a, COB_tt_Vector3* b,
                             unsigned long flags, float& ta, float& tb, COB_tt_Vector3* out);
    long NavWallIntersection(COB_tt_NavWall_* wall, unsigned short idx, COB_tt_Vector3* a, COB_tt_Vector3* b,
                             unsigned long flags);
    static COB_tt_GameMaterial* pt_SearchGameMaterial(COB_tt_GameMaterialList_* list, unsigned long key);
    void NavZoneFlagReset();
    void NavZoneListDestroy();
    void NavZoneListLoad(unsigned char** s);
    long b_COBCapsuleRayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, struct INT_tt_RayCast* rc);
    long b_RayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, struct ViD_tt_RayCast* rc, float r);
    void NavWallLoad(unsigned char** s, COB_tt_Layer* layer);
    unsigned short NavWallAdd(COB_tt_Layer* layer, unsigned short idx);
    void NavRoutingDataCompute(unsigned long a);
    long b_CollisionAgainstBox(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_TrMatrix* m);
    long b_CollisionAgainstSphere(MTH_tt_Vector3* c, float r, MTH_tt_TrMatrix* m);
    long b_CollisionAgainstTriangle(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_TrMatrix* m);
    long bComputeBV(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d);
};

// Wall hit list and triangle walk lists of the navigation ray casts.
extern unsigned short lbl_8054DEBC;                 // wall bit-reset list count
extern unsigned short lbl_8054DEC4;                 // walls hit: count
extern unsigned short lbl_8054DEC6;                 // walls hit: capacity
extern unsigned short* lbl_8054DEC8;                // walls hit (u16 wall indices)
extern unsigned short lbl_8054DED0;                 // triangles walked: count
extern unsigned short lbl_8054DED2;                 // triangles walked: capacity
extern unsigned long* lbl_8054DED4;                 // triangles walked (packed)
extern MTH_tt_Vector3* lbl_8054DED8;                // entry point in each walked triangle
extern long lbl_8054DF10;                           // side of the last NavWallIntersection hit
extern unsigned short lbl_8054D190;                 // ray-cast hit: point index
extern float lbl_8054DECC;                          // ray-cast hit: distance
extern COB_tt_Vector3 lbl_8054DEE0;                 // ray-cast hit: position
extern COB_tt_PondTbl_ lbl_804B2AF0;
extern "C" void* fn_800404E8(void* heap, void* old, unsigned long size);   // heap realloc
void COB_Vec3Copy(MTH_tt_Vector3* d, const COB_tt_Vector3* s);
void COB_Vec3Copy(COB_tt_Vector3* d, const COB_tt_Vector3* s);
void COB_Vec3Sub(COB_tt_Vector3* d, const COB_tt_Vector3* a, const COB_tt_Vector3* b);
void COB_Vec3Add(COB_tt_Vector3* out, const COB_tt_Vector3* a, const COB_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b

// NONMATCHING: 96.9% register/spill choices (list-grow count/capacity registers, dynFlag reload, one merged store); logic verified
// 80150FC8: walks the navigation triangles from p1 to p2 (packed start triangle tri1, or found with NavTriGet)
// and tests the walls of each triangle. Returns 1 when a wall blocks the segment (or the walk leaves the mesh),
// 0 when p2's triangle tri2 is reached. w1/i1 and w2/i2 are the wall points the ends sit on (their two edges are
// ignored), skip is a wall to ignore, only (if not 0xFFFF) the only wall tested. flags: 2 = skip the first wall
// list, 4 = material masks of dynamic walls, 8 = extra blocking mask, 0x10 = one-sided dynamic walls.
long COB::NavWallRayCast(COB_tt_Layer* layer, COB_tt_Vector3* p1, unsigned long tri1, unsigned short w1,
                         unsigned short i1, COB_tt_Vector3* p2, unsigned long tri2, unsigned short w2,
                         unsigned short i2, unsigned short skip, unsigned short only, unsigned long flags) {
    unsigned long noList;
    unsigned long useMask;
    unsigned long oneSided;
    unsigned long dynFlag;
    unsigned long pa;
    unsigned long pb;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    MTH_tt_Vector3 v;
    MTH_tt_Vector3 dir;
    MTH_tt_Vector3 entry;
    unsigned long ta;
    unsigned long tb;
    float e;
    unsigned long ppa;
    unsigned long ppb;
    unsigned long mask;
    long ret;
    COB_tt_NavRow_* row;
    COB_tt_NavWall_* w;
    unsigned short j;
    unsigned short wi;
    unsigned short pi;
    unsigned short n;
    COB_Vec3Copy(&a, p1);
    COB_Vec3Copy(&b, p2);
    fn_80010CE0(&dir, &b, &a);
    lbl_8054DEC4 = 0;
    lbl_8054DED0 = 0;
    lbl_8054DEBC = 0;
    if (tri1 != 0xFFFFFFFF) {
        ta = (unsigned char)tri1;
        tb = tri1 >> 8;
    } else if (NavTriGet(p1, 3.4028235e38f, ta, tb) == 0) {
        return 1;
    }
    if (lbl_8054DED0 + 1 > lbl_8054DED2) {
        lbl_8054DED2 = (unsigned short)(lbl_8054DED2 + 10);
        if (lbl_8054DED4 != 0) {
            lbl_8054DED4 = (unsigned long*)fn_800404E8(lbl_804A807C, lbl_8054DED4, lbl_8054DED2 * 4);
            lbl_8054DED8 = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, lbl_8054DED8, lbl_8054DED2 * 0xC);
        } else {
            lbl_8054DED4 = (unsigned long*)fn_8001CBD8(lbl_804A807C, lbl_8054DED2 * 4);
            lbl_8054DED8 = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, lbl_8054DED2 * 0xC);
        }
    }
    lbl_8054DED4[lbl_8054DED0] = (unsigned char)ta | (tb << 8);
    COB_Vec3Copy(&lbl_8054DED8[lbl_8054DED0], p1);
    dynFlag = flags & 8;
    pa = 0xFFFFFFFF;
    lbl_8054DED0++;
    pb = 0xFFFFFFFF;
    mask = lbl_804B2AF0.u8;
    ret = 1;
    if (dynFlag) {
        mask |= lbl_804B2AF0.u4BC;
    }
    noList = flags & 2;
    useMask = flags & 4;
    oneSided = flags & 0x10;
    while (lbl_8054DED0 < 0x400) {
        row = layer->idx[ta].rows[tb];
        if (row != 0) {
            if (noList == 0) {
                for (j = 0; j < row->n0; j++) {
                    wi = row->a[j].a;
                    pi = row->a[j].b;
                    w = NavWallBitCheck(layer, wi, pi);
                    if (w == 0) continue;
                    n = w->u0;
                    if (wi == w1) {
                        if (pi == i1) continue;
                        if (pi == (i1 + n - 1) % n) continue;
                    }
                    if (wi == w2) {
                        if (pi == i2) continue;
                        if (pi == (i2 + n - 1) % n) continue;
                    }
                    if (NavWallIntersection(w, pi, p1, p2, flags)) goto done;
                }
            }
            for (j = 0; j < row->n4; j++) {
                wi = row->b[j].a;
                pi = row->b[j].b;
                w = NavWallBitCheck(layer, wi, pi);
                if (w == 0) continue;
                if (w->u08 & 8) continue;
                if (only != 0xFFFF && wi != only) continue;
                if (wi == skip) continue;
                n = w->u0;
                if (wi == w1) {
                    if (pi == i1) continue;
                    if (pi == (i1 + n - 1) % n) continue;
                }
                if (wi == w2) {
                    if (pi == i2) continue;
                    if (pi == (i2 + n - 1) % n) continue;
                }
                if (NavWallIntersection(w, pi, p1, p2, flags) == 0) continue;
                w->u08 |= 8;
                if (lbl_8054DEC4 + 1 > lbl_8054DEC6) {
                    lbl_8054DEC6 = (unsigned short)(lbl_8054DEC6 + 10);
                    if (lbl_8054DEC8 != 0) {
                        lbl_8054DEC8 = (unsigned short*)fn_800404E8(lbl_804A807C, lbl_8054DEC8, lbl_8054DEC6 * 2);
                    } else {
                        lbl_8054DEC8 = (unsigned short*)fn_8001CBD8(lbl_804A807C, lbl_8054DEC6 * 2);
                    }
                }
                lbl_8054DEC8[lbl_8054DEC4++] = wi;
                if (w->u08 & 1) {
                    COB_tt_DynWall_* dyn = (COB_tt_DynWall_*)(layer->tris + (wi - layer->u2) * 0x304);
                    unsigned long fl = dyn->u13C;
                    if (fl & 2) continue;
                    if ((fl & 0x4000) && (w1 == 0xFFFF || w1 >= layer->u2) && (w2 == 0xFFFF || w2 >= layer->u2)) {
                        goto done;
                    }
                    if (useMask) {
                        if (fl & 0x4000) goto done;
                        if (dyn->u140 & mask) goto done;
                        if (lbl_804B2AF0.u4 != 0xFFFFFFFF && (dyn->u140 & lbl_804B2AF0.u4) == 0) goto done;
                    }
                    if (oneSided && (fl & 0x40)) {
                        MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)fn_8006D108(p18, 1, 1), &dyn->vE0);
                        if (MTH_f32_Vec3DotProduct(&dir, &v) < 0.0f) goto done;
                    }
                } else {
                    float c = lbl_804B2AF0.f1C[w->u6];
                    if (c == 0.0f) goto done;
                    if (dynFlag && c > 1.0) goto done;
                }
            }
        }
        if (tri2 != 0xFFFFFFFF && tri2 == ((unsigned char)ta | (tb << 8))) {
            ret = 0;
            goto done;
        }
        ppa = pa;
        pa = ta;
        ppb = pb;
        pb = tb;
        NavNextTriGet(ta, tb, 1.0001f, &a, &b, e, &entry);
        if (ta == 0xFFFFFFFF) goto done;
        if (ta == pa && tb == pb) {
            if (only != 0xFFFF) {
                ret = 0;
            } else if (tri2 == 0xFFFFFFFF) {
                ret = 0;
            } else if (tri2 == ((unsigned char)ta | (tb << 8))) {
                ret = 0;
            }
            goto done;
        }
        if (ta == ppa && tb == ppb) {
            if (only != 0xFFFF) {
                ret = 0;
            } else if (tri2 == 0xFFFFFFFF) {
                ret = 0;
            } else if (tri2 == ((unsigned char)ta | (tb << 8))) {
                ret = 0;
            }
            goto done;
        }
        if (lbl_8054DED0 + 1 > lbl_8054DED2) {
            lbl_8054DED2 = (unsigned short)(lbl_8054DED2 + 10);
            if (lbl_8054DED4 != 0) {
                lbl_8054DED4 = (unsigned long*)fn_800404E8(lbl_804A807C, lbl_8054DED4, lbl_8054DED2 * 4);
                lbl_8054DED8 = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, lbl_8054DED8, lbl_8054DED2 * 0xC);
            } else {
                lbl_8054DED4 = (unsigned long*)fn_8001CBD8(lbl_804A807C, lbl_8054DED2 * 4);
                lbl_8054DED8 = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, lbl_8054DED2 * 0xC);
            }
        }
        lbl_8054DED4[lbl_8054DED0] = (unsigned char)ta | (tb << 8);
        COB_M_VecCopy(&lbl_8054DED8[lbl_8054DED0], &entry);
        lbl_8054DED0++;
    }
done:
    NavWallBitReset(layer);
    return ret;
}

// NONMATCHING: 99.8% register swap of the second-pass loop counters; logic verified
// 801517D8: nearest wall hit on the segment from node `from` to node `to` (to = 0: a point along the wall the
// node sits on, flags 1 = next point, 2 = mirrored direction). The hit (wall, point, distance, position) goes to
// lbl_8054DEC8[0] / lbl_8054D190 / lbl_8054DECC / lbl_8054DEE0. Returns 1 when a wall is hit from the front.
long COB::NavWallRayCast2(COB_tt_Layer* layer, COB_tt_NavNode_* from, COB_tt_NavNode_* to, unsigned long flags) {
    COB_tt_Vector3 p0;
    COB_tt_Vector3 p1;
    COB_tt_Vector3 d;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    MTH_tt_Vector3 entry;
    unsigned long ta;
    unsigned long tb;
    float e;
    float t;
    float best;
    unsigned long pa;
    unsigned long pb;
    unsigned long ppa;
    unsigned long ppb;
    long hit;
    long side;
    unsigned short i;
    unsigned short j;
    unsigned short wi;
    unsigned short pi;
    COB_tt_NavRow_* row;
    COB_tt_NavWall_* w;
    lbl_8054DEC4 = 0;
    if (lbl_8054DEC4 + 1 > lbl_8054DEC6) {
        if (lbl_8054DEC6 != 0) {
            lbl_8054DEC6 = (unsigned short)(lbl_8054DEC6 + 10);
            lbl_8054DEC8 = (unsigned short*)fn_800404E8(lbl_804A807C, lbl_8054DEC8, lbl_8054DEC6 * 2);
        } else {
            lbl_8054DEC6 = (unsigned short)(lbl_8054DEC6 + 10);
            lbl_8054DEC8 = (unsigned short*)fn_8001CBD8(lbl_804A807C, lbl_8054DEC6 * 2);
        }
    }
    lbl_8054DED0 = 0;
    COB_Vec3Copy(&p0, from->p0);
    if (to != 0) {
        COB_Vec3Copy(&p1, to->p0);
        if (flags & 2) {
            COB_Vec3Sub(&d, &p0, &p1);
            COB_Vec3Add(&p1, &p0, &d);
        }
    } else if (from->u14 & 1) {
        COB_Vec3Copy(&p1, &p0);
        if (flags & 2) {
            p1.x = 0x1CA0;
        } else {
            p1.x = -0x1CA0;
        }
    } else {
        w = NavWallGet(layer, from->u0A);
        unsigned short k;
        if (flags & 1) {
            k = (from->u0C + 1) % w->u0;
        } else {
            k = (w->u0 + from->u0C - 1) % w->u0;
        }
        COB_Vec3Copy(&p1, &w->ent[k]);
        if (flags & 2) {
            COB_Vec3Sub(&d, &p0, &p1);
            COB_Vec3Add(&p1, &p0, &d);
        }
    }
    if (to != 0) {
        ta = (unsigned char)to->u18;
        tb = to->u18 >> 8;
    } else {
        ta = (unsigned char)from->u18;
        tb = from->u18 >> 8;
    }
    lbl_8054DED0 = 0;
    COB_Vec3Copy(&a, &p0);
    COB_Vec3Copy(&b, &p1);
    pa = 0xFFFFFFFF;
    pb = 0xFFFFFFFF;
    while (lbl_8054DED0 < 0x400) {
        if (lbl_8054DED0 + 1 > lbl_8054DED2) {
            lbl_8054DED2 = (unsigned short)(lbl_8054DED2 + 10);
            if (lbl_8054DED4 != 0) {
                lbl_8054DED4 = (unsigned long*)fn_800404E8(lbl_804A807C, lbl_8054DED4, lbl_8054DED2 * 4);
                lbl_8054DED8 = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, lbl_8054DED8, lbl_8054DED2 * 0xC);
            } else {
                lbl_8054DED4 = (unsigned long*)fn_8001CBD8(lbl_804A807C, lbl_8054DED2 * 4);
                lbl_8054DED8 = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, lbl_8054DED2 * 0xC);
            }
        }
        ppa = pa;
        ppb = pb;
        lbl_8054DED4[lbl_8054DED0] = (unsigned char)ta | (tb << 8);
        lbl_8054DED0++;
        pa = ta;
        pb = tb;
        NavNextTriGet(ta, tb, 3.4028235e38f, &a, &b, e, &entry);
        if (ta == 0xFFFFFFFF) break;
        if (ta == pa && tb == pb) break;
        if (ta == ppa && tb == ppb) break;
    }
    best = 3.4028235e38f;
    hit = 0;
    side = 0;
    for (i = 0; i < lbl_8054DED0; i++) {
        ta = (unsigned char)lbl_8054DED4[i];
        tb = lbl_8054DED4[i] >> 8;
        row = layer->idx[ta].rows[tb];
        if (row == 0) continue;
        for (j = 0; j < row->n0; j++) {
            wi = row->a[j].a;
            pi = row->a[j].b;
            w = NavWallBitCheck(layer, wi, pi);
            if (w == 0) continue;
            if (NavWallIntersection(w, pi, &p0, &p1, 0x20, e, t, &d) == 0) continue;
            if (t > best) continue;
            best = t;
            side = lbl_8054DF10;
            hit = 1;
            COB_Vec3Copy(&lbl_8054DEE0, &d);
            lbl_8054DEC8[0] = wi;
            lbl_8054D190 = pi;
            lbl_8054DECC = e;
        }
    }
    NavWallBitReset(layer);
    return side ? 0 : hit;
}

inline void* p18_(COB* c) { return c->p18; }
inline void* p24_(COB* c) { return c->p24; }

// 80151C88: out = a + b for the packed 8-byte points (x, y as shorts, z as float).
void COB_Vec3Add(COB_tt_Vector3* out, const COB_tt_Vector3* a, const COB_tt_Vector3* b) {
    out->x = (short)(a->x + b->x);
    out->y = (short)(a->y + b->y);
    out->z = a->z + b->z;
}

// Collision geometry (COB +0x24): vertices, and per element the triangles and their normals.
struct COB_tt_GeoTri_ { unsigned short v[3]; char p6[6]; };                      // 0xC: vertex indices
struct COB_tt_GeoTriSet_ { char p0[8]; COB_tt_GeoTri_* tris; MTH_tt_Vector3* normals; char p10[8]; };   // 0x18
struct COB_tt_Geo_ {
    char p0[0x28];
    MTH_tt_Vector3* verts;             // +0x28
    char p2C[0x60 - 0x2C];
    COB_tt_GeoTriSet_* sets;           // +0x60
};
extern COB* lbl_8054DEE8;                           // COB of the last world-space wall ray cast
void COB_Vec3Copy(COB_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void fn_801430D8(COB* self, unsigned long* a, unsigned long* b, float f, COB_tt_Vector3* d,
                            COB_tt_Vector3* e, float* g, COB_tt_Vector3* h);

// NONMATCHING: 99.0% register coloring (dynFlag gets r31 instead of r24) and one fcmpu operand order; logic verified
// 80151CC4: world-space ray cast from `from` to `to` against the navigation walls of a layer. *tri is the start
// triangle (packed, -1 = look it up; set to -1 when `from` is off the mesh, which counts as a hit). The nearest
// hit goes to lbl_8054DEE0 (layer coordinates); then the triangles are walked again from the start towards the
// hit and its height is put back on the triangle plane. Returns 1 on a hit.
extern "C" long fn_80151CC4(COB* self, COB_tt_Layer* layer, MTH_tt_Vector3* from, unsigned long* tri,
                            MTH_tt_Vector3* to, unsigned long flags) {
    MTH_tt_TrMatrix inv;
    MTH_tt_Vector3 la;
    MTH_tt_Vector3 lb;
    MTH_tt_Vector3 entry;
    MTH_tt_Vector3 v;
    COB_tt_Vector3 p0;
    COB_tt_Vector3 p1;
    COB_tt_Vector3 d;
    unsigned long ta;
    unsigned long tb;
    float e;
    float t;
    unsigned long startA;
    unsigned long startB;
    unsigned long pa;
    unsigned long pb;
    unsigned long ppa;
    unsigned long ppb;
    unsigned long dynFlag;
    long hit;
    unsigned long mask;
    float best;
    unsigned short i;
    unsigned short j;
    unsigned short wi;
    unsigned short pi;
    COB_tt_NavRow_* row;
    COB_tt_NavWall_* w;
    lbl_8054DEE8 = self;
    MTH_TrMatrixInvert(&inv, (MTH_tt_TrMatrix*)fn_8006D108(p18_(self), 1, 1));
    MTH_Matrix44Vec3Transform(&la, (const MTH_tt_Matrix44*)&inv, from);
    MTH_Vec3AddEqual(&la, &inv.t);
    MTH_Matrix44Vec3Transform(&lb, (const MTH_tt_Matrix44*)&inv, to);
    MTH_Vec3AddEqual(&lb, &inv.t);
    COB_Vec3Copy(&p0, &la);
    COB_Vec3Copy(&p1, &lb);
    COB_Vec3Copy(&lbl_8054DEE0, &p1);
    lbl_8054DEC4 = 0;
    lbl_8054DED0 = 0;
    lbl_8054DEBC = 0;
    if (*tri != 0xFFFFFFFF) {
        ta = (unsigned char)*tri;
        tb = *tri >> 8;
    } else if (self->NavTriGet(&p0, 3.4028235e38f, ta, tb) == 0) {
        *tri = 0xFFFFFFFF;
        return 1;
    } else {
        *tri = (unsigned char)ta | (tb << 8);
    }
    dynFlag = flags & 8;
    best = 1.0f;
    startA = ta;
    startB = tb;
    hit = 0;
    mask = lbl_804B2AF0.u8;
    if (dynFlag) {
        mask |= lbl_804B2AF0.u4BC;
    }
    lbl_8054DED0 = 0;
    pa = 0xFFFFFFFF;
    pb = 0xFFFFFFFF;
    while (lbl_8054DED0 < 0x400) {
        if (lbl_8054DED0 + 1 > lbl_8054DED2) {
            lbl_8054DED2 = (unsigned short)(lbl_8054DED2 + 10);
            if (lbl_8054DED4 != 0) {
                lbl_8054DED4 = (unsigned long*)fn_800404E8(lbl_804A807C, lbl_8054DED4, lbl_8054DED2 * 4);
                lbl_8054DED8 = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, lbl_8054DED8, lbl_8054DED2 * 0xC);
            } else {
                lbl_8054DED4 = (unsigned long*)fn_8001CBD8(lbl_804A807C, lbl_8054DED2 * 4);
                lbl_8054DED8 = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, lbl_8054DED2 * 0xC);
            }
        }
        ppa = pa;
        ppb = pb;
        lbl_8054DED4[lbl_8054DED0++] = (unsigned char)ta | (tb << 8);
        pa = ta;
        pb = tb;
        self->NavNextTriGet(ta, tb, 1.0001f, &la, &lb, t, &entry);
        if (ta == 0xFFFFFFFF) {
            best = t;
            hit = 1;
            COB_Vec3Copy(&lbl_8054DEE0, &entry);
            break;
        }
        if (ta == pa && tb == pb) break;
        if (ta == ppa && tb == ppb) {
            best = t;
            hit = 1;
            COB_Vec3Copy(&lbl_8054DEE0, &entry);
            break;
        }
    }
    for (i = 0; i < lbl_8054DED0; i++) {
        ta = (unsigned char)lbl_8054DED4[i];
        tb = lbl_8054DED4[i] >> 8;
        row = layer->idx[ta].rows[tb];
        if (row == 0) continue;
        for (j = 0; j < row->n0; j++) {
            pi = row->a[j].b;
            w = self->NavWallBitCheck(layer, row->a[j].a, pi);
            if (w == 0) continue;
            if (self->NavWallIntersection(w, pi, &p0, &p1, flags, e, t, &d) == 0) continue;
            if (t > best) continue;
            best = t;
            hit = 1;
            COB_Vec3Copy(&lbl_8054DEE0, &d);
        }
        for (j = 0; j < row->n4; j++) {
            wi = row->b[j].a;
            pi = row->b[j].b;
            w = self->NavWallBitCheck(layer, wi, pi);
            if (w == 0) continue;
            if (w->u08 & 2) continue;
            if (self->NavWallIntersection(w, pi, &p0, &p1, flags, e, t, &d) == 0) continue;
            if (t > best) continue;
            if (w->u08 & 1) {
                COB_tt_DynWall_* dyn = (COB_tt_DynWall_*)(layer->tris + (wi - layer->u2) * 0x304);
                if ((dyn->u140 & mask) == 0 &&
                    (lbl_804B2AF0.u4 == 0xFFFFFFFF || (dyn->u140 & lbl_804B2AF0.u4) != 0)) {
                    continue;
                }
                if (w->u08 & 0x40) {
                    // one-sided: hit only from the back (note: d is overwritten with the ray direction)
                    COB_Vec3Sub(&d, &p1, &p0);
                    COB_Vec3Copy(&entry, &d);
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)fn_8006D108(p18_(self), 1, 1), &dyn->vE0);
                    if (MTH_f32_Vec3DotProduct(&entry, &v) > 0.0f) continue;
                }
            } else {
                float c = lbl_804B2AF0.f1C[w->u6];
                if (c == 0.0f) goto record;
                if (dynFlag == 0 || c <= 1.0f) continue;
            }
        record:
            best = t;
            hit = 1;
            COB_Vec3Copy(&lbl_8054DEE0, &d);
        }
    }
    self->NavWallBitReset(layer);
    ta = startA;
    tb = startB;
    pa = 0xFFFFFFFF;
    pb = 0xFFFFFFFF;
    for (;;) {
        ppa = pa;
        ppb = pb;
        pa = ta;
        pb = tb;
        fn_801430D8(self, &ta, &tb, 1.0000001f, &p0, &lbl_8054DEE0, &e, &d);
        if (ta == 0xFFFFFFFF) {
            hit = 1;
            break;
        }
        if (ta == pa && tb == pb) break;
        if (ta == ppa && tb == ppb) {
            hit = 1;
            break;
        }
    }
    if (ta != 0xFFFFFFFF) {
        COB_Vec3Copy(&v, &lbl_8054DEE0);
        COB_tt_Geo_* geo = (COB_tt_Geo_*)p24_(self);
        fn_80010CE0(&entry, &geo->verts[geo->sets[ta].tris[tb].v[0]], &v);
        e = MTH_f32_Vec3DotProduct(&entry, &((COB_tt_Geo_*)p24_(self))->sets[ta].normals[tb]);
        lbl_8054DEE0.z = 100.0f * (e / ((COB_tt_Geo_*)p24_(self))->sets[ta].normals[tb].z) + lbl_8054DEE0.z;
    }
    return hit;
}

// NONMATCHING: 94% register assignment of the loop counters and the wall/entry temporaries; logic verified
// 801523D0: read the wall records of a layer (each wall is appended with NavWallAdd).
void COB::NavWallLoad(unsigned char** s, COB_tt_Layer* layer) {
    unsigned long n = fn_8002CC1C(s, 2, 0);
    unsigned short i;
    for (i = 0; i < (unsigned short)n; i++) {
        unsigned short idx = NavWallAdd(layer, (unsigned short)n);
        COB_tt_NavWall_* w = layer->walls + idx;
        if (u8 > 4) {
            w->u08 = fn_8002CCDC(s, 2, 0, 0);
        }
        if (u8 > 5) {
            w->u6 = fn_8002CC1C(s, 2, 0);
        }
        w->u0 = fn_8002CC1C(s, 2, 0);
        if (w->u0 != 0) {
            w->list = (unsigned short*)fn_8001CBD8(lbl_804A807C, w->u0 * 2);
            unsigned short cnt = w->u0;
            unsigned short blkWords = (unsigned short)((cnt >> 5) + 1);
            w->blk = (unsigned long*)fn_8001CBD8(lbl_804A807C, (blkWords + cnt) * 4);
            w->fl = (float*)(w->blk + blkWords);
            unsigned short k;
            for (k = 0; k < w->u0; k++) {
                w->list[k] = fn_8002CC1C(s, 2, 0);
            }
            for (k = 0; k < w->u0; k++) {
                w->fl[k] = fn_8002CE54(s, 2, 0);
            }
            if (u8 < 9) {
                for (k = 0; k < w->u0; k++) {
                    char tmp[8];
                    fn_8002CE84(tmp, s, 2, 0);
                }
            } else {
                w->ent = (COB_tt_Vector3*)fn_8001CBD8(lbl_804A807C, w->u0 * 8);
                for (k = 0; k < w->u0; k++) {
                    w->ent[k].x = (short)fn_8002CD98(s, 2, 0);
                    w->ent[k].y = (short)fn_8002CD98(s, 2, 0);
                    w->ent[k].z = fn_8002CE54(s, 2, 0);
                }
            }
        }
        if (u8 < 0x13) {
            unsigned long m = fn_8002CC1C(s, 2, 0);
            unsigned short j;
            for (j = 0; j < (unsigned short)m; j++) {
                fn_8002CC1C(s, 2, 0);
            }
        }
        if (u8 < 0x16) {
            unsigned long m = fn_8002CC1C(s, 2, 0);
            unsigned short j;
            for (j = 0; j < (unsigned short)m; j++) {
                fn_8002CCDC(s, 2, 0, 0);
            }
        }
    }
}

// 801526DC: zone flag of (set a, record b): mask & record flags.
extern "C" unsigned long fn_801526DC(COB* self, unsigned long a, unsigned long b) {
    COB_tt_ZoneList_* list = self->p78;
    if (list) {
        COB_tt_ZoneSet_* set = (COB_tt_ZoneSet_*)self->p24;
        COB_tt_ZoneIdx_* ent = &set->idx[a];
        COB_tt_ZoneElem_* el = &ent->rows[b];
        COB_tt_ZoneRec_* rec = &list->recs[el->u12];
        return lbl_8054DF1C & rec->flags4;
    }
    return 0;
}

// 8015272C: zone flag of a packed byte index (0xFFFFFFFF = always set).
extern "C" unsigned long fn_8015272C(COB* self, unsigned long a) {
    if (a + 0x10000 == 0xFFFF) return 1;   // addis r0,r4,1 ; cmplwi 0xffff
    return fn_801526DC(self, a & 0xFF, a >> 8);
}

// 80152754
void COB::NavZoneFlagReset() {
    if (p78 == 0) return;
    for (unsigned short i = 0; i < p78->count; i++) {
        p78->recs[i].flags4 = 0;
    }
}

// 8015279C
void COB::NavZoneListDestroy() {
    if (p78) {
        for (unsigned short i = 0; i < p78->count; i++) {
            if (p78->recs[i].u2 != 0) {
                fn_800403C4(lbl_804A807C, p78->recs[i].pA0);
            }
        }
        fn_800403C4(lbl_804A807C, p78->recs);
        fn_800403C4(lbl_804A807C, p78);
        p78 = 0;
    }
}

// NONMATCHING: 93% register assignment (target keeps the count in r23 and reloads the clrlwi per use); logic verified
// 80152840: read the zone table from the stream (the zone list is only replaced when the count is non zero).
void COB::NavZoneListLoad(unsigned char** s) {
    unsigned long n = fn_8002CC1C(s, 2, 0);
    unsigned long i, k;
    if ((unsigned short)n == 0) return;
    COB_tt_ZoneList_* zl = (COB_tt_ZoneList_*)fn_8001CBD8(lbl_804A807C, 8);
    p78 = zl;
    zl->count = n;
    p78->cap = n;
    p78->recs = (COB_tt_ZoneRec_*)fn_8001CBD8(lbl_804A807C, (unsigned short)n * 0xE4);
    memset(p78->recs, 0, 4);
    float one = lbl_8054F078;
    for (i = 0; i < (unsigned short)n; i++) {
        p78->recs[i].u0 = fn_8002CC1C(s, 2, 0);
        p78->recs[i].u2 = fn_8002CC1C(s, 2, 0);
        fn_8002CE84(p78->recs[i].p88, s, 2, 0);
        fn_8002CE84(p78->recs[i].p94, s, 2, 0);
        if (u8 <= 0xE) {
            fn_8002CCDC(s, 2, 0, 0);
        }
        fn_8003C590(p78->recs[i].name, "Zone %d", i);
        for (unsigned long j = 0; j < 0x20; j++) {
            p78->recs[i].f8[j] = one;
        }
        if (p78->recs[i].u2 != 0) {
            p78->recs[i].pA0 = (unsigned short*)fn_8001CBD8(lbl_804A807C, p78->recs[i].u2 * 2);
            for (k = 0; k < p78->recs[i].u2; k++) {
                p78->recs[i].pA0[k] = fn_8002CC1C(s, 2, 0);
            }
        }
    }
}

// 80152A80: no-op test, always set.
extern "C" unsigned long fn_80152A80(unsigned long a) { return 1; }

// 80152A88: game-material test of the key a in the library owned by lbl_8054DF20.
extern "C" unsigned long fn_80152A88(unsigned long a) {
    COB_tt_GameMaterialList_* list = *(COB_tt_GameMaterialList_**)(lbl_8054DF20 + 0x38);
    if (list == 0) return 1;
    COB_tt_GameMaterial* mat = COB::pt_SearchGameMaterial(list, a);
    if (mat == 0) return 1;
    return fn_8006C518(lbl_8054DD84, mat) != 0;
}

extern MTH_tt_Vector3 lbl_80424200;                 // (0, 0, 1)
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
float f32_Sqrt(float f);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);               // out = in * s

// NONMATCHING: 99.5% register swap of the argument a and the upright flag; logic verified
// 80152AE8: ray (a, direction b) against the vertical capsule of this COB (radius +0x4C, height +0x50,
// centre +0x54 in object space, axes flipped by the K3D flags 0x10000000/0x20000000/0x40000000).
// Fills hit point, normal (twice), t and -1 at +0x28 of rc; works in object space unless the object is upright.
long COB::b_COBCapsuleRayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, INT_tt_RayCast* rc) {
    MTH_tt_TrMatrix inv;
    MTH_tt_Vector3 axis;
    MTH_tt_Vector3 d;
    MTH_tt_Vector3 x;
    MTH_tt_Vector3 h;
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 o;
    MTH_tt_Vector3 dir;
    MTH_tt_Vector3 n;
    unsigned long upright;
    float k;
    float half;
    float f;
    float tFar;
    COB_M_VecCopy(&axis, &v54);
    if (*(unsigned long*)((char*)p18 + 0x14) & 0x10000000) axis.x = -axis.x;
    if (*(unsigned long*)((char*)p18 + 0x14) & 0x20000000) axis.y = -axis.y;
    if (*(unsigned long*)((char*)p18 + 0x14) & 0x40000000) axis.z = -axis.z;
    upright = MTH_f32_Vec3DotProduct(&lbl_80424200, (MTH_tt_Vector3*)((char*)fn_8006D108(p18, 1, 1) + 0x60)) > 0.996f;
    if (upright == 1) {
        o = *a;
        dir = *b;
        MTH_tt_TrMatrix* m = (MTH_tt_TrMatrix*)fn_8006D108(p18, 1, 1);
        MTH_Matrix44Vec3Transform(&c, (const MTH_tt_Matrix44*)m, &axis);
        MTH_Vec3AddEqual(&c, &m->t);
    } else {
        MTH_TrMatrixInvert(&inv, (MTH_tt_TrMatrix*)fn_8006D108(p18, 1, 1));
        MTH_Matrix44Vec3Transform(&o, (const MTH_tt_Matrix44*)&inv, a);
        MTH_Vec3AddEqual(&o, &inv.t);
        MTH_Matrix44Vec3Transform(&dir, (const MTH_tt_Matrix44*)&inv, b);
        c = axis;
    }
    fn_80010CE0(&d, &c, &o);
    half = f50 / 2.0f + f4C;
    if (0.0f == dir.x && 0.0f == dir.y) {
        // vertical ray: hits the cap
        f = dir.z * d.z;
        if (f < 0.0f) return 0;
        d.z = 0.0f;
        if (PSVECMag(&d) > f4C) return 0;
        rc->t = f - half;
        if (rc->t < 0.0f) rc->t = 0.0f;
        fn_80015FD4(&rc->hit, &dir, rc->t);
        MTH_Vec3AddEqual(&rc->hit, &o);
        c.z -= dir.z * f50 / 2.0f;
        fn_80010CE0(&n, &rc->hit, &c);
        long isNull = 0;
        if ((*(unsigned long*)&n.x & 0x7FFFFFFF) == 0 && (*(unsigned long*)&n.y & 0x7FFFFFFF) == 0 &&
            (*(unsigned long*)&n.z & 0x7FFFFFFF) == 0) {
            isNull = 1;
        }
        if (isNull == 0) {
            MTH_Vec3NormalizeEqual(&n);
        } else {
            register MTH_tt_Vector3* src = &dir;
            register MTH_tt_Vector3* dst = &n;
            register float z, xy;
            asm {
                lfs z, 8(src)
                psq_l xy, 0(src), 0, 0
                fneg z, z
                ps_neg xy, xy
                stfs z, 8(dst)
                psq_st xy, 0(dst), 0, 0
            }
        }
    } else {
        {
            register MTH_tt_Vector3* src = &dir;
            register MTH_tt_Vector3* dst = &h;
            register float z, xy;
            asm {
                psq_l z, 8(src), 1, 0
                psq_st z, 8(dst), 1, 0
                psq_l xy, 0(src), 0, 0
                psq_st xy, 0(dst), 0, 0
            }
        }
        h.z = 0.0f;
        d.z = 0.0f;
        float len = PSVECMag(&h);
        k = dir.z / len;
        fn_80015FD4(&h, &h, 1.0f / len);
        {
            register MTH_tt_Vector3* pa = &d;
            register MTH_tt_Vector3* pb = &h;
            register MTH_tt_Vector3* po = &x;
            register float bz, a_yx, t0, a_z, axy, bxy;
            asm {
                psq_l axy, 0(pa), 0, 0
                lfs bz, 8(pb)
                psq_l bxy, 0(pb), 0, 0
                ps_merge10 a_yx, axy, axy
                ps_mul t0, axy, bz
                lfs a_z, 8(pa)
                ps_muls0 bz, axy, bxy
                ps_msub t0, bxy, a_z, t0
                ps_msub bz, bxy, a_yx, bz
                ps_merge11 axy, t0, t0
                ps_merge01 bxy, t0, bz
                psq_st axy, 0(po), 1, 0
                ps_neg bxy, bxy
                psq_st bxy, 4(po), 0, 0
            }
        }
        float dist = PSVECMag(&x);
        if (dist > f4C) return 0;
        f = MTH_f32_Vec3DotProduct(&d, &h);
        float s = f32_Sqrt(f4C * f4C - dist * dist);
        if (f < -s) return 0;
        tFar = f + s;
        f = f - s;
        long hitFar = 0;
        float zFar = k * tFar + o.z;
        float zNear = k * f + o.z;
        if (zFar > c.z - half && zFar < c.z + half) hitFar = 1;
        long hitNear = 0;
        if (f > 0.0f && zNear > c.z - half && zNear < c.z + half) hitNear = 1;
        float scale = f32_Sqrt(k * k + 1.0f);
        if (hitNear) {
            rc->t = f * scale;
        } else if (hitFar) {
            rc->t = tFar * scale;
        } else {
            return 0;
        }
        fn_80015FD4(&rc->hit, &dir, rc->t);
        MTH_Vec3AddEqual(&rc->hit, &o);
        fn_80010CE0(&n, &rc->hit, &c);
        if (1.0f != n.z && -1.0f != n.z) {
            n.z = 0.0f;
            MTH_Vec3NormalizeEqual(&n);
        }
    }
    if (upright == 0) {
        MTH_tt_TrMatrix* m = (MTH_tt_TrMatrix*)fn_8006D108(p18, 1, 1);
        MTH_Matrix44Vec3Transform(&rc->hit, (const MTH_tt_Matrix44*)m, &rc->hit);
        MTH_Vec3AddEqual(&rc->hit, &m->t);
        MTH_Matrix44Vec3Transform(&rc->n, (const MTH_tt_Matrix44*)fn_8006D108(p18, 1, 1), &n);
    } else {
        COB_M_VecCopy(&rc->n, &n);
    }
    rc->n2 = rc->n;
    rc->f28 = -1;
    return 1;
}

// 80153068: ray cast against this COB (K3D geometry plus the optional capsule test); fills the hit record rc.
// The universe filter loop has a missing break (filter type 0x10004 rejects every COB), and the K3D call gets no
// radius (f1 is left over from fn_8006D108); both reproduced as in the original.
// Universe (lbl_8054DD84) ray-cast filters: count at +0x7798, records of 0x14 bytes at +0x7648.
struct COB_Filter_ { unsigned long type; unsigned long mask; char p8[0x0C]; };
struct COB_Uni_ {
    char p0[0x7648];
    COB_Filter_ filters[(0x7790 - 0x7648) / 0x14];
    char p7788[0x7790 - 0x7648 - ((0x7790 - 0x7648) / 0x14) * 0x14];
    unsigned long u7790;               // +0x7790 material test off (else fn_80152A80)
    unsigned long u7794;               // +0x7794 game-material test on (fn_80152A88)
    unsigned long nFilter;             // +0x7798
};
extern "C" long b_RayCast__13K3D_geometricFP15MTH_tt_TrMatrixP14MTH_tt_Vector3P14MTH_tt_Vector3P14INT_tt_RayCastPUlPUlPUlPUlPFUl_UlPFUl_UlUlf(
    K3D_geometric* g, MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, INT_tt_RayCast* rc, unsigned long* p0,
    unsigned long* p1, unsigned long* p2, unsigned long* p3, unsigned long (*f0)(unsigned long),
    unsigned long (*f1)(unsigned long), unsigned long flags);
#define K3D_b_RayCast_NoRadius b_RayCast__13K3D_geometricFP15MTH_tt_TrMatrixP14MTH_tt_Vector3P14MTH_tt_Vector3P14INT_tt_RayCastPUlPUlPUlPUlPFUl_UlPFUl_UlUlf
struct RC_ { char p0[0x28]; long f28; char p2C[4]; long f30; long f34; long f38; long f3C; unsigned long f40; COB* f44; unsigned long f48; long f4C; long f50; long f54; long f58; };
long COB::b_RayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* rcp, float r) {
    RC_* rc = (RC_*)rcp;
    long r31;
    if ((*(unsigned long*)((char*)p18 + 0x14) & 0x400) == 0) return 0;
    if (((u4 & 0x2) | (u4 & 0x40000)) == 0) return 0;
    if (u4 & 0x10000) return 0;
    if (u3c != lbl_8054DE98) return 0;
    if (p24 == 0) return 0;
    for (unsigned long i = 0; i < ((COB_Uni_*)lbl_8054DD84)->nFilter; i++) {
        COB_Filter_* flt = &((COB_Uni_*)lbl_8054DD84)->filters[i];
        switch (flt->type) {
        case 0x10004:
            if ((u40 & flt->mask) == 0) return 0;
            // (falls through: the original has no break here, so type 0x10004 always rejects)
        case 0x20004:
            if (u40 & flt->mask) return 0;
        }
    }
    if (rc->f48 != (unsigned long)this) {
        rc->f48 = 0;
        rc->f4C = -1;
        rc->f50 = -1;
        rc->f54 = -1;
        rc->f58 = -1;
    }
    char* mat = (char*)fn_8006D108(p18, 1, 1);
    long saved38 = rc->f38;
    long saved3C = rc->f3C;
    rc->f38 = (long)p34;
    rc->f3C = (long)p38;
    lbl_8054DF20 = (char*)rc;
    unsigned long pfB = ((COB_Uni_*)lbl_8054DD84)->u7794 != 0 ? (unsigned long)fn_80152A88 : 0;
    unsigned long pfA = ((COB_Uni_*)lbl_8054DD84)->u7790 != 0 ? (unsigned long)fn_80152A80 : 0;
    // The original passes no radius: K3D_geometric::b_RayCast receives whatever is left in f1 (called through
    // its symbol without the float argument to reproduce this).
    r31 = K3D_b_RayCast_NoRadius((K3D_geometric*)p24, (MTH_tt_TrMatrix*)mat, a, b, (INT_tt_RayCast*)rcp, (unsigned long*)&rc->f30, (unsigned long*)&rc->f34, (unsigned long*)&rc->f4C, (unsigned long*)&rc->f50,
        (unsigned long (*)(unsigned long))pfA, (unsigned long (*)(unsigned long))pfB, *(unsigned long*)((char*)p18 + 0x14));
    if (u60 != 0) {
        r31 |= b_COBCapsuleRayCast(a, b, (INT_tt_RayCast*)rcp);
    }
    if (r31 != 0) {
        rc->f44 = this;
        rc->f28 = -1;
        char* tbl = *(char**)((char*)p24 + 0x60);
        if (tbl != 0) {
            rc->f40 = *(unsigned short*)(tbl + rc->f30 * 0x18 + 4);
        } else {
            rc->f40 = -1;
        }
        rc->f38 = 0;
        if (p34 != 0) {
            rc->f38 = (long)pt_SearchGameMaterial(p34, (unsigned short)((K3D_geometric*)p24)->GMatID(0, rc->f30, rc->f34));
        }
        rc->f3C = 0;
        if (p38 != 0) {
            rc->f3C = (long)pt_SearchGameMaterial(p38, (unsigned short)((K3D_geometric*)p24)->GMatID(1, rc->f30, rc->f34));
        }
    } else {
        rc->f38 = saved38;
        rc->f3C = saved3C;
    }
    return r31;
}

// 80153340
long COB::bComputeBV(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d) {
    if (p24 == 0) return 0;
    return ((K3D_geometric*)p24)->bComputeBV((MTH_tt_TrMatrix*)fn_8006D108(p18, 1, 1), a, b, c, d, *(unsigned long*)((char*)p18 + 0x14));
}

// 801533C0
long COB::b_CollisionAgainstTriangle(MTH_tt_Vector3* p1, MTH_tt_Vector3* p2, MTH_tt_Vector3* p3, MTH_tt_TrMatrix* m) {
    if (p24 == 0) return 0;
    if ((u4 & 0x2) == 0) return 0;
    if (u4 & 0x01000000) return 0;
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, m);
    MTH_tt_Vector3 a, b, c;
    MTH_Matrix44Vec3Transform(&a, (const MTH_tt_Matrix44*)&inv, p1);
    MTH_Vec3AddEqual(&a, &inv.t);
    MTH_Matrix44Vec3Transform(&b, (const MTH_tt_Matrix44*)&inv, p2);
    MTH_Vec3AddEqual(&b, &inv.t);
    MTH_Matrix44Vec3Transform(&c, (const MTH_tt_Matrix44*)&inv, p3);
    MTH_Vec3AddEqual(&c, &inv.t);
    K3D_geometric* g = (K3D_geometric*)p24;
    return g->b_CollisionAgainstTriangle(&a, &b, &c, *(unsigned long*)((char*)p18 + 0x14));
}

// 801534B0
long COB::b_CollisionAgainstSphere(MTH_tt_Vector3* center, float r, MTH_tt_TrMatrix* m) {
    if (p24 == 0) return 0;
    if ((u4 & 0x2) == 0) return 0;
    if (u4 & 0x01000000) return 0;
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, m);
    MTH_tt_Vector3 c;
    MTH_Matrix44Vec3Transform(&c, (const MTH_tt_Matrix44*)&inv, center);
    MTH_Vec3AddEqual(&c, &inv.t);
    K3D_geometric* g = (K3D_geometric*)p24;
    return g->b_CollisionAgainstSphere(&c, r, *(unsigned long*)((char*)p18 + 0x14));
}

// 80153568
long COB::b_CollisionAgainstBox(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_TrMatrix* m) {
    if (p24 == 0) return 0;
    if ((u4 & 0x2) == 0) return 0;
    if (u4 & 0x01000000) return 0;
    K3D_geometric* g = (K3D_geometric*)p24;
    return g->b_CollisionAgainstBox(a, b, m, *(unsigned long*)((char*)p18 + 0x14));
}

// 801535BC: registers the 110 COB script natives in the native table lbl_804B2904: one {fn, key, flags}
// record per native, key = kind (+0x0A of the module) + (N << 16); 0x3E9..0x3ED are global keyword fields.
struct COB_NReg_ { void (*fn)(); unsigned long key; unsigned long flags; };
struct COB_Module_ { char p0[0x0A]; unsigned short kind; };
extern char lbl_804B2904[0x28];                    // script native table
extern "C" void fn_80025B18(void* table, unsigned long key, void* rec);   // register native
void SCR_eval_TYPE_gmat(unsigned long* p);
void SCR_eval_KEYWORD_field(unsigned long* p);
extern "C" char* fn_80154C28(char* pc);
extern "C" char* fn_80154CF8(char* pc);
extern "C" char* fn_80154DD8(char* pc);
extern "C" char* fn_80154EC8(char* pc);
extern "C" char* fn_80154FA8(char* pc);
extern "C" char* fn_80155098(char* pc);
extern "C" char* fn_80159F3C(char* pc);
extern "C" char* fn_80159F74(char* pc);
extern "C" char* fn_8015A05C(char* pc);
extern "C" char* fn_80155DD8(char* pc);
extern "C" char* fn_8015601C(char* pc);
extern "C" char* fn_80156298(char* pc);
extern "C" char* fn_80156398(char* pc);
extern "C" char* fn_8015647C(char* pc);
extern "C" char* fn_80155558(char* pc);
extern "C" char* fn_80156B9C(char* pc);
extern "C" char* fn_80156DB0(char* pc);
extern "C" char* fn_80156E94(char* pc);
extern "C" char* fn_80156F78(char* pc);
extern "C" char* fn_80156CD0(char* pc);
extern "C" char* fn_801573E4(char* pc);
extern "C" char* fn_80157220(char* pc);
extern "C" char* fn_801574EC(char* pc);
extern "C" char* fn_80155930(char* pc);
extern "C" char* fn_801578D8(char* pc);
extern "C" char* fn_801577E8(char* pc);
extern "C" char* fn_80157650(char* pc);
extern "C" char* fn_80157BE0(char* pc);
extern "C" char* fn_80155C0C(char* pc);
extern "C" char* fn_80155D0C(char* pc);
extern "C" char* fn_80155168(char* pc);
extern "C" char* fn_8015525C(char* pc);
extern "C" char* fn_80155B18(char* pc);
extern "C" char* fn_80155368(char* pc);
extern "C" char* fn_80155710(char* pc);
extern "C" char* fn_80156564(char* pc);
extern "C" char* fn_801568F4(char* pc);
extern "C" char* fn_80156810(char* pc);
extern "C" char* fn_801566E0(char* pc);
extern "C" char* fn_801569D4(char* pc);
extern "C" char* fn_80156A14(char* pc);
extern "C" char* fn_8015705C(char* pc);
extern "C" char* fn_80156B0C(char* pc);
extern "C" char* fn_80156AD0(char* pc);
extern "C" char* fn_801579C4(char* pc);
extern "C" char* fn_80157098(char* pc);
extern "C" char* fn_80156A54(char* pc);
extern "C" char* fn_80156B54(char* pc);
extern "C" char* fn_80156A94(char* pc);
extern "C" char* fn_801583C8(char* pc);
extern "C" char* fn_801579FC(char* pc);
extern "C" char* fn_80158154(char* pc);
extern "C" char* fn_8015864C(char* pc);
extern "C" char* fn_80157A8C(char* pc);
extern "C" char* fn_80157B8C(char* pc);
extern "C" char* fn_801582C8(char* pc);
extern "C" char* fn_8015A14C(char* pc);
extern "C" char* fn_801581DC(char* pc);
extern "C" char* fn_80159B8C(char* pc);
extern "C" char* fn_8015951C(char* pc);
extern "C" char* fn_80159468(char* pc);
extern "C" char* fn_801595E4(char* pc);
extern "C" char* fn_80159688(char* pc);
extern "C" char* fn_80159AFC(char* pc);
extern "C" char* fn_8015977C(char* pc);
extern "C" char* fn_80159838(char* pc);
extern "C" char* fn_80159B4C(char* pc);
extern "C" char* fn_80159938(char* pc);
extern "C" char* fn_801599FC(char* pc);
extern "C" char* fn_80157A58(char* pc);
extern "C" char* fn_80157CC8(char* pc);
extern "C" char* fn_80157F64(char* pc);
extern "C" char* fn_80158F0C(char* pc);
extern "C" char* fn_80157E80(char* pc);
extern "C" char* fn_80157F10(char* pc);
extern "C" char* fn_80157D9C(char* pc);
extern "C" char* fn_80157E2C(char* pc);
extern "C" char* fn_801589B0(char* pc);
extern "C" char* fn_80158A10(char* pc);
extern "C" char* fn_80158A9C(char* pc);
extern "C" char* fn_80159058(char* pc);
extern "C" char* fn_80158770(char* pc);
extern "C" char* fn_801592D8(char* pc);
extern "C" char* fn_8015892C(char* pc);
extern "C" char* fn_80158854(char* pc);
extern "C" char* fn_80159348(char* pc);
extern "C" char* fn_8015923C(char* pc);
extern "C" char* fn_801591B8(char* pc);
extern "C" char* fn_80159CEC(char* pc);
extern "C" char* fn_80159E98(char* pc);
extern "C" char* fn_80158AF0(char* pc);
extern "C" char* fn_80158CB4(char* pc);
extern "C" char* fn_80158BD0(char* pc);
extern "C" char* fn_80158D8C(char* pc);
extern "C" char* fn_80158E0C(char* pc);
extern "C" char* fn_80158EB8(char* pc);
extern "C" char* fn_80158434(char* pc);
extern "C" char* fn_80158CF8(char* pc);
extern "C" char* fn_80158DD4(char* pc);
extern "C" char* fn_80158B84(char* pc);
extern "C" char* fn_80158C1C(char* pc);
extern "C" char* fn_80158C68(char* pc);
extern "C" char* fn_80158E5C(char* pc);
extern "C" char* fn_80158B3C(char* pc);
extern "C" void fn_801535BC(void* self) {
    COB_NReg_ r000, r001, r002, r003, r004, r005, r006, r007;
    COB_NReg_ r008, r009, r010, r011, r012, r013, r014, r015;
    COB_NReg_ r016, r017, r018, r019, r020, r021, r022, r023;
    COB_NReg_ r024, r025, r026, r027, r028, r029, r030, r031;
    COB_NReg_ r032, r033, r034, r035, r036, r037, r038, r039;
    COB_NReg_ r040, r041, r042, r043, r044, r045, r046, r047;
    COB_NReg_ r048, r049, r050, r051, r052, r053, r054, r055;
    COB_NReg_ r056, r057, r058, r059, r060, r061, r062, r063;
    COB_NReg_ r064, r065, r066, r067, r068, r069, r070, r071;
    COB_NReg_ r072, r073, r074, r075, r076, r077, r078, r079;
    COB_NReg_ r080, r081, r082, r083, r084, r085, r086, r087;
    COB_NReg_ r088, r089, r090, r091, r092, r093, r094, r095;
    COB_NReg_ r096, r097, r098, r099, r100, r101, r102, r103;
    COB_NReg_ r104, r105, r106, r107, r108, r109;
    memset(&r000, 0, 0xC);
    r000.fn = (void (*)())&SCR_eval_TYPE_gmat;
    r000.key = ((COB_Module_*)self)->kind + 0x3e80000;
    r000.flags = 16;
    fn_80025B18(lbl_804B2904, r000.key, &r000);
    memset(&r001, 0, 0xC);
    r001.fn = (void (*)())&SCR_eval_KEYWORD_field;
    r001.key = 0xFFFF + 0x3E90000;
    fn_80025B18(lbl_804B2904, r001.key, &r001);
    memset(&r002, 0, 0xC);
    r002.fn = (void (*)())&SCR_eval_KEYWORD_field;
    r002.key = 0xFFFF + 0x3EA0000;
    fn_80025B18(lbl_804B2904, r002.key, &r002);
    memset(&r003, 0, 0xC);
    r003.fn = (void (*)())&SCR_eval_KEYWORD_field;
    r003.key = 0xFFFF + 0x3EB0000;
    fn_80025B18(lbl_804B2904, r003.key, &r003);
    memset(&r004, 0, 0xC);
    r004.fn = (void (*)())&SCR_eval_KEYWORD_field;
    r004.key = 0xFFFF + 0x3EC0000;
    fn_80025B18(lbl_804B2904, r004.key, &r004);
    memset(&r005, 0, 0xC);
    r005.fn = (void (*)())&SCR_eval_KEYWORD_field;
    r005.key = 0xFFFF + 0x3ED0000;
    fn_80025B18(lbl_804B2904, r005.key, &r005);
    memset(&r006, 0, 0xC);
    r006.fn = (void (*)())&fn_80154CF8;
    r006.key = ((COB_Module_*)self)->kind + 0x10000;
    fn_80025B18(lbl_804B2904, r006.key, &r006);
    memset(&r007, 0, 0xC);
    r007.fn = (void (*)())&fn_80154DD8;
    r007.key = ((COB_Module_*)self)->kind + 0x30000;
    fn_80025B18(lbl_804B2904, r007.key, &r007);
    memset(&r008, 0, 0xC);
    r008.fn = (void (*)())&fn_80154EC8;
    r008.key = ((COB_Module_*)self)->kind + 0x40000;
    fn_80025B18(lbl_804B2904, r008.key, &r008);
    memset(&r009, 0, 0xC);
    r009.fn = (void (*)())&fn_80154FA8;
    r009.key = ((COB_Module_*)self)->kind + 0x50000;
    fn_80025B18(lbl_804B2904, r009.key, &r009);
    memset(&r010, 0, 0xC);
    r010.fn = (void (*)())&fn_80154C28;
    r010.key = ((COB_Module_*)self)->kind + 0x60000;
    fn_80025B18(lbl_804B2904, r010.key, &r010);
    memset(&r011, 0, 0xC);
    r011.fn = (void (*)())&fn_80159F3C;
    r011.key = ((COB_Module_*)self)->kind + 0xa0000;
    fn_80025B18(lbl_804B2904, r011.key, &r011);
    memset(&r012, 0, 0xC);
    r012.fn = (void (*)())&fn_80159F74;
    r012.key = ((COB_Module_*)self)->kind + 0xb0000;
    fn_80025B18(lbl_804B2904, r012.key, &r012);
    memset(&r013, 0, 0xC);
    r013.fn = (void (*)())&fn_8015A05C;
    r013.key = ((COB_Module_*)self)->kind + 0xc0000;
    fn_80025B18(lbl_804B2904, r013.key, &r013);
    memset(&r014, 0, 0xC);
    r014.fn = (void (*)())&fn_80155DD8;
    r014.key = ((COB_Module_*)self)->kind + 0x780000;
    fn_80025B18(lbl_804B2904, r014.key, &r014);
    memset(&r015, 0, 0xC);
    r015.fn = (void (*)())&fn_8015601C;
    r015.key = ((COB_Module_*)self)->kind + 0x790000;
    fn_80025B18(lbl_804B2904, r015.key, &r015);
    memset(&r016, 0, 0xC);
    r016.fn = (void (*)())&fn_80156298;
    r016.key = ((COB_Module_*)self)->kind + 0x7a0000;
    fn_80025B18(lbl_804B2904, r016.key, &r016);
    memset(&r017, 0, 0xC);
    r017.fn = (void (*)())&fn_80156398;
    r017.key = ((COB_Module_*)self)->kind + 0x7b0000;
    fn_80025B18(lbl_804B2904, r017.key, &r017);
    memset(&r018, 0, 0xC);
    r018.fn = (void (*)())&fn_8015647C;
    r018.key = ((COB_Module_*)self)->kind + 0x7c0000;
    fn_80025B18(lbl_804B2904, r018.key, &r018);
    memset(&r019, 0, 0xC);
    r019.fn = (void (*)())&fn_80155558;
    r019.key = ((COB_Module_*)self)->kind + 0x7d0000;
    fn_80025B18(lbl_804B2904, r019.key, &r019);
    memset(&r020, 0, 0xC);
    r020.fn = (void (*)())&fn_80156B9C;
    r020.key = ((COB_Module_*)self)->kind + 0x7e0000;
    fn_80025B18(lbl_804B2904, r020.key, &r020);
    memset(&r021, 0, 0xC);
    r021.fn = (void (*)())&fn_80156DB0;
    r021.key = ((COB_Module_*)self)->kind + 0x7f0000;
    fn_80025B18(lbl_804B2904, r021.key, &r021);
    memset(&r022, 0, 0xC);
    r022.fn = (void (*)())&fn_80156E94;
    r022.key = ((COB_Module_*)self)->kind + 0x800000;
    fn_80025B18(lbl_804B2904, r022.key, &r022);
    memset(&r023, 0, 0xC);
    r023.fn = (void (*)())&fn_80156F78;
    r023.key = ((COB_Module_*)self)->kind + 0x810000;
    fn_80025B18(lbl_804B2904, r023.key, &r023);
    memset(&r024, 0, 0xC);
    r024.fn = (void (*)())&fn_80156CD0;
    r024.key = ((COB_Module_*)self)->kind + 0x820000;
    fn_80025B18(lbl_804B2904, r024.key, &r024);
    memset(&r025, 0, 0xC);
    r025.fn = (void (*)())&fn_801573E4;
    r025.key = ((COB_Module_*)self)->kind + 0x830000;
    fn_80025B18(lbl_804B2904, r025.key, &r025);
    memset(&r026, 0, 0xC);
    r026.fn = (void (*)())&fn_80157220;
    r026.key = ((COB_Module_*)self)->kind + 0x840000;
    fn_80025B18(lbl_804B2904, r026.key, &r026);
    memset(&r027, 0, 0xC);
    r027.fn = (void (*)())&fn_801574EC;
    r027.key = ((COB_Module_*)self)->kind + 0x850000;
    fn_80025B18(lbl_804B2904, r027.key, &r027);
    memset(&r028, 0, 0xC);
    r028.fn = (void (*)())&fn_80155930;
    r028.key = ((COB_Module_*)self)->kind + 0x860000;
    fn_80025B18(lbl_804B2904, r028.key, &r028);
    memset(&r029, 0, 0xC);
    r029.fn = (void (*)())&fn_801578D8;
    r029.key = ((COB_Module_*)self)->kind + 0x870000;
    fn_80025B18(lbl_804B2904, r029.key, &r029);
    memset(&r030, 0, 0xC);
    r030.fn = (void (*)())&fn_801577E8;
    r030.key = ((COB_Module_*)self)->kind + 0x880000;
    fn_80025B18(lbl_804B2904, r030.key, &r030);
    memset(&r031, 0, 0xC);
    r031.fn = (void (*)())&fn_80157650;
    r031.key = ((COB_Module_*)self)->kind + 0x8a0000;
    fn_80025B18(lbl_804B2904, r031.key, &r031);
    memset(&r032, 0, 0xC);
    r032.fn = (void (*)())&fn_80157BE0;
    r032.key = ((COB_Module_*)self)->kind + 0x8b0000;
    fn_80025B18(lbl_804B2904, r032.key, &r032);
    memset(&r033, 0, 0xC);
    r033.fn = (void (*)())&fn_80155C0C;
    r033.key = ((COB_Module_*)self)->kind + 0x8c0000;
    fn_80025B18(lbl_804B2904, r033.key, &r033);
    memset(&r034, 0, 0xC);
    r034.fn = (void (*)())&fn_80155D0C;
    r034.key = ((COB_Module_*)self)->kind + 0x8d0000;
    fn_80025B18(lbl_804B2904, r034.key, &r034);
    memset(&r035, 0, 0xC);
    r035.fn = (void (*)())&fn_80155098;
    r035.key = ((COB_Module_*)self)->kind + 0x8e0000;
    fn_80025B18(lbl_804B2904, r035.key, &r035);
    memset(&r036, 0, 0xC);
    r036.fn = (void (*)())&fn_80155168;
    r036.key = ((COB_Module_*)self)->kind + 0x8f0000;
    fn_80025B18(lbl_804B2904, r036.key, &r036);
    memset(&r037, 0, 0xC);
    r037.fn = (void (*)())&fn_8015525C;
    r037.key = ((COB_Module_*)self)->kind + 0x900000;
    fn_80025B18(lbl_804B2904, r037.key, &r037);
    memset(&r038, 0, 0xC);
    r038.fn = (void (*)())&fn_80155B18;
    r038.key = ((COB_Module_*)self)->kind + 0x910000;
    fn_80025B18(lbl_804B2904, r038.key, &r038);
    memset(&r039, 0, 0xC);
    r039.fn = (void (*)())&fn_80155368;
    r039.key = ((COB_Module_*)self)->kind + 0x920000;
    fn_80025B18(lbl_804B2904, r039.key, &r039);
    memset(&r040, 0, 0xC);
    r040.fn = (void (*)())&fn_80155710;
    r040.key = ((COB_Module_*)self)->kind + 0x930000;
    fn_80025B18(lbl_804B2904, r040.key, &r040);
    memset(&r041, 0, 0xC);
    r041.fn = (void (*)())&fn_80156564;
    r041.key = ((COB_Module_*)self)->kind + 0x940000;
    fn_80025B18(lbl_804B2904, r041.key, &r041);
    memset(&r042, 0, 0xC);
    r042.fn = (void (*)())&fn_801568F4;
    r042.key = ((COB_Module_*)self)->kind + 0x950000;
    fn_80025B18(lbl_804B2904, r042.key, &r042);
    memset(&r043, 0, 0xC);
    r043.fn = (void (*)())&fn_80156810;
    r043.key = ((COB_Module_*)self)->kind + 0x960000;
    fn_80025B18(lbl_804B2904, r043.key, &r043);
    memset(&r044, 0, 0xC);
    r044.fn = (void (*)())&fn_801566E0;
    r044.key = ((COB_Module_*)self)->kind + 0x970000;
    fn_80025B18(lbl_804B2904, r044.key, &r044);
    memset(&r045, 0, 0xC);
    r045.fn = (void (*)())&fn_801569D4;
    r045.key = ((COB_Module_*)self)->kind + 0xc80000;
    fn_80025B18(lbl_804B2904, r045.key, &r045);
    memset(&r046, 0, 0xC);
    r046.fn = (void (*)())&fn_80156A14;
    r046.key = ((COB_Module_*)self)->kind + 0xc90000;
    fn_80025B18(lbl_804B2904, r046.key, &r046);
    memset(&r047, 0, 0xC);
    r047.fn = (void (*)())&fn_8015705C;
    r047.key = ((COB_Module_*)self)->kind + 0xca0000;
    fn_80025B18(lbl_804B2904, r047.key, &r047);
    memset(&r048, 0, 0xC);
    r048.fn = (void (*)())&fn_80156B0C;
    r048.key = ((COB_Module_*)self)->kind + 0xcb0000;
    fn_80025B18(lbl_804B2904, r048.key, &r048);
    memset(&r049, 0, 0xC);
    r049.fn = (void (*)())&fn_80156AD0;
    r049.key = ((COB_Module_*)self)->kind + 0xcc0000;
    fn_80025B18(lbl_804B2904, r049.key, &r049);
    memset(&r050, 0, 0xC);
    r050.fn = (void (*)())&fn_801579C4;
    r050.key = ((COB_Module_*)self)->kind + 0xcd0000;
    fn_80025B18(lbl_804B2904, r050.key, &r050);
    memset(&r051, 0, 0xC);
    r051.fn = (void (*)())&fn_80157098;
    r051.key = ((COB_Module_*)self)->kind + 0xce0000;
    fn_80025B18(lbl_804B2904, r051.key, &r051);
    memset(&r052, 0, 0xC);
    r052.fn = (void (*)())&fn_80156A54;
    r052.key = ((COB_Module_*)self)->kind + 0xcf0000;
    fn_80025B18(lbl_804B2904, r052.key, &r052);
    memset(&r053, 0, 0xC);
    r053.fn = (void (*)())&fn_80156B54;
    r053.key = ((COB_Module_*)self)->kind + 0xd00000;
    fn_80025B18(lbl_804B2904, r053.key, &r053);
    memset(&r054, 0, 0xC);
    r054.fn = (void (*)())&fn_80156A94;
    r054.key = ((COB_Module_*)self)->kind + 0xd10000;
    fn_80025B18(lbl_804B2904, r054.key, &r054);
    memset(&r055, 0, 0xC);
    r055.fn = (void (*)())&fn_801583C8;
    r055.key = ((COB_Module_*)self)->kind + 0xd20000;
    fn_80025B18(lbl_804B2904, r055.key, &r055);
    memset(&r056, 0, 0xC);
    r056.fn = (void (*)())&fn_801579FC;
    r056.key = ((COB_Module_*)self)->kind + 0xfa0000;
    fn_80025B18(lbl_804B2904, r056.key, &r056);
    memset(&r057, 0, 0xC);
    r057.fn = (void (*)())&fn_80158154;
    r057.key = ((COB_Module_*)self)->kind + 0xfb0000;
    fn_80025B18(lbl_804B2904, r057.key, &r057);
    memset(&r058, 0, 0xC);
    r058.fn = (void (*)())&fn_8015864C;
    r058.key = ((COB_Module_*)self)->kind + 0xfc0000;
    fn_80025B18(lbl_804B2904, r058.key, &r058);
    memset(&r059, 0, 0xC);
    r059.fn = (void (*)())&fn_80157A8C;
    r059.key = ((COB_Module_*)self)->kind + 0xfd0000;
    fn_80025B18(lbl_804B2904, r059.key, &r059);
    memset(&r060, 0, 0xC);
    r060.fn = (void (*)())&fn_80157B8C;
    r060.key = ((COB_Module_*)self)->kind + 0xfe0000;
    fn_80025B18(lbl_804B2904, r060.key, &r060);
    memset(&r061, 0, 0xC);
    r061.fn = (void (*)())&fn_801582C8;
    r061.key = ((COB_Module_*)self)->kind + 0xff0000;
    fn_80025B18(lbl_804B2904, r061.key, &r061);
    memset(&r062, 0, 0xC);
    r062.fn = (void (*)())&fn_8015A14C;
    r062.key = ((COB_Module_*)self)->kind + 0x1000000;
    fn_80025B18(lbl_804B2904, r062.key, &r062);
    memset(&r063, 0, 0xC);
    r063.fn = (void (*)())&fn_801581DC;
    r063.key = ((COB_Module_*)self)->kind + 0x1010000;
    fn_80025B18(lbl_804B2904, r063.key, &r063);
    memset(&r064, 0, 0xC);
    r064.fn = (void (*)())&fn_80159B8C;
    r064.key = ((COB_Module_*)self)->kind + 0x1020000;
    fn_80025B18(lbl_804B2904, r064.key, &r064);
    memset(&r065, 0, 0xC);
    r065.fn = (void (*)())&fn_8015951C;
    r065.key = ((COB_Module_*)self)->kind + 0x1030000;
    fn_80025B18(lbl_804B2904, r065.key, &r065);
    memset(&r066, 0, 0xC);
    r066.fn = (void (*)())&fn_80159468;
    r066.key = ((COB_Module_*)self)->kind + 0x1040000;
    fn_80025B18(lbl_804B2904, r066.key, &r066);
    memset(&r067, 0, 0xC);
    r067.fn = (void (*)())&fn_801595E4;
    r067.key = ((COB_Module_*)self)->kind + 0x1050000;
    fn_80025B18(lbl_804B2904, r067.key, &r067);
    memset(&r068, 0, 0xC);
    r068.fn = (void (*)())&fn_80159688;
    r068.key = ((COB_Module_*)self)->kind + 0x1060000;
    fn_80025B18(lbl_804B2904, r068.key, &r068);
    memset(&r069, 0, 0xC);
    r069.fn = (void (*)())&fn_80159AFC;
    r069.key = ((COB_Module_*)self)->kind + 0x1070000;
    fn_80025B18(lbl_804B2904, r069.key, &r069);
    memset(&r070, 0, 0xC);
    r070.fn = (void (*)())&fn_8015977C;
    r070.key = ((COB_Module_*)self)->kind + 0x1080000;
    fn_80025B18(lbl_804B2904, r070.key, &r070);
    memset(&r071, 0, 0xC);
    r071.fn = (void (*)())&fn_80159838;
    r071.key = ((COB_Module_*)self)->kind + 0x1090000;
    fn_80025B18(lbl_804B2904, r071.key, &r071);
    memset(&r072, 0, 0xC);
    r072.fn = (void (*)())&fn_80159B4C;
    r072.key = ((COB_Module_*)self)->kind + 0x10a0000;
    fn_80025B18(lbl_804B2904, r072.key, &r072);
    memset(&r073, 0, 0xC);
    r073.fn = (void (*)())&fn_80159938;
    r073.key = ((COB_Module_*)self)->kind + 0x10b0000;
    fn_80025B18(lbl_804B2904, r073.key, &r073);
    memset(&r074, 0, 0xC);
    r074.fn = (void (*)())&fn_801599FC;
    r074.key = ((COB_Module_*)self)->kind + 0x10c0000;
    fn_80025B18(lbl_804B2904, r074.key, &r074);
    memset(&r075, 0, 0xC);
    r075.fn = (void (*)())&fn_80157A58;
    r075.key = ((COB_Module_*)self)->kind + 0x10d0000;
    fn_80025B18(lbl_804B2904, r075.key, &r075);
    memset(&r076, 0, 0xC);
    r076.fn = (void (*)())&fn_80157CC8;
    r076.key = ((COB_Module_*)self)->kind + 0x12c0000;
    fn_80025B18(lbl_804B2904, r076.key, &r076);
    memset(&r077, 0, 0xC);
    r077.fn = (void (*)())&fn_80157F64;
    r077.key = ((COB_Module_*)self)->kind + 0x12d0000;
    fn_80025B18(lbl_804B2904, r077.key, &r077);
    memset(&r078, 0, 0xC);
    r078.fn = (void (*)())&fn_80158F0C;
    r078.key = ((COB_Module_*)self)->kind + 0x12e0000;
    fn_80025B18(lbl_804B2904, r078.key, &r078);
    memset(&r079, 0, 0xC);
    r079.fn = (void (*)())&fn_80157E80;
    r079.key = ((COB_Module_*)self)->kind + 0x12f0000;
    fn_80025B18(lbl_804B2904, r079.key, &r079);
    memset(&r080, 0, 0xC);
    r080.fn = (void (*)())&fn_80157F10;
    r080.key = ((COB_Module_*)self)->kind + 0x1310000;
    fn_80025B18(lbl_804B2904, r080.key, &r080);
    memset(&r081, 0, 0xC);
    r081.fn = (void (*)())&fn_80157D9C;
    r081.key = ((COB_Module_*)self)->kind + 0x1320000;
    fn_80025B18(lbl_804B2904, r081.key, &r081);
    memset(&r082, 0, 0xC);
    r082.fn = (void (*)())&fn_80157E2C;
    r082.key = ((COB_Module_*)self)->kind + 0x1330000;
    fn_80025B18(lbl_804B2904, r082.key, &r082);
    memset(&r083, 0, 0xC);
    r083.fn = (void (*)())&fn_801589B0;
    r083.key = ((COB_Module_*)self)->kind + 0x1340000;
    fn_80025B18(lbl_804B2904, r083.key, &r083);
    memset(&r084, 0, 0xC);
    r084.fn = (void (*)())&fn_80158A10;
    r084.key = ((COB_Module_*)self)->kind + 0x1350000;
    fn_80025B18(lbl_804B2904, r084.key, &r084);
    memset(&r085, 0, 0xC);
    r085.fn = (void (*)())&fn_80158A9C;
    r085.key = ((COB_Module_*)self)->kind + 0x1360000;
    fn_80025B18(lbl_804B2904, r085.key, &r085);
    memset(&r086, 0, 0xC);
    r086.fn = (void (*)())&fn_80159058;
    r086.key = ((COB_Module_*)self)->kind + 0x15e0000;
    fn_80025B18(lbl_804B2904, r086.key, &r086);
    memset(&r087, 0, 0xC);
    r087.fn = (void (*)())&fn_80158770;
    r087.key = ((COB_Module_*)self)->kind + 0x15f0000;
    fn_80025B18(lbl_804B2904, r087.key, &r087);
    memset(&r088, 0, 0xC);
    r088.fn = (void (*)())&fn_801592D8;
    r088.key = ((COB_Module_*)self)->kind + 0x1600000;
    fn_80025B18(lbl_804B2904, r088.key, &r088);
    memset(&r089, 0, 0xC);
    r089.fn = (void (*)())&fn_8015892C;
    r089.key = ((COB_Module_*)self)->kind + 0x1610000;
    fn_80025B18(lbl_804B2904, r089.key, &r089);
    memset(&r090, 0, 0xC);
    r090.fn = (void (*)())&fn_80158854;
    r090.key = ((COB_Module_*)self)->kind + 0x1620000;
    fn_80025B18(lbl_804B2904, r090.key, &r090);
    memset(&r091, 0, 0xC);
    r091.fn = (void (*)())&fn_80159348;
    r091.key = ((COB_Module_*)self)->kind + 0x1630000;
    fn_80025B18(lbl_804B2904, r091.key, &r091);
    memset(&r092, 0, 0xC);
    r092.fn = (void (*)())&fn_8015923C;
    r092.key = ((COB_Module_*)self)->kind + 0x1640000;
    fn_80025B18(lbl_804B2904, r092.key, &r092);
    memset(&r093, 0, 0xC);
    r093.fn = (void (*)())&fn_801591B8;
    r093.key = ((COB_Module_*)self)->kind + 0x1650000;
    fn_80025B18(lbl_804B2904, r093.key, &r093);
    memset(&r094, 0, 0xC);
    r094.fn = (void (*)())&fn_80159CEC;
    r094.key = ((COB_Module_*)self)->kind + 0x1900000;
    fn_80025B18(lbl_804B2904, r094.key, &r094);
    memset(&r095, 0, 0xC);
    r095.fn = (void (*)())&fn_80159E98;
    r095.key = ((COB_Module_*)self)->kind + 0x1910000;
    fn_80025B18(lbl_804B2904, r095.key, &r095);
    memset(&r096, 0, 0xC);
    r096.fn = (void (*)())&fn_80158AF0;
    r096.key = ((COB_Module_*)self)->kind + 0x1f40000;
    fn_80025B18(lbl_804B2904, r096.key, &r096);
    memset(&r097, 0, 0xC);
    r097.fn = (void (*)())&fn_80158CB4;
    r097.key = ((COB_Module_*)self)->kind + 0x1f50000;
    fn_80025B18(lbl_804B2904, r097.key, &r097);
    memset(&r098, 0, 0xC);
    r098.fn = (void (*)())&fn_80158BD0;
    r098.key = ((COB_Module_*)self)->kind + 0x1f60000;
    fn_80025B18(lbl_804B2904, r098.key, &r098);
    memset(&r099, 0, 0xC);
    r099.fn = (void (*)())&fn_80158D8C;
    r099.key = ((COB_Module_*)self)->kind + 0x1f70000;
    fn_80025B18(lbl_804B2904, r099.key, &r099);
    memset(&r100, 0, 0xC);
    r100.fn = (void (*)())&fn_80158E0C;
    r100.key = ((COB_Module_*)self)->kind + 0x1f80000;
    fn_80025B18(lbl_804B2904, r100.key, &r100);
    memset(&r101, 0, 0xC);
    r101.fn = (void (*)())&fn_80158EB8;
    r101.key = ((COB_Module_*)self)->kind + 0x1fa0000;
    fn_80025B18(lbl_804B2904, r101.key, &r101);
    memset(&r102, 0, 0xC);
    r102.fn = (void (*)())&fn_80158434;
    r102.key = ((COB_Module_*)self)->kind + 0x1fb0000;
    fn_80025B18(lbl_804B2904, r102.key, &r102);
    memset(&r103, 0, 0xC);
    r103.fn = (void (*)())&fn_80158CF8;
    r103.key = ((COB_Module_*)self)->kind + 0x1fc0000;
    fn_80025B18(lbl_804B2904, r103.key, &r103);
    memset(&r104, 0, 0xC);
    r104.fn = (void (*)())&fn_80158DD4;
    r104.key = ((COB_Module_*)self)->kind + 0x1fd0000;
    fn_80025B18(lbl_804B2904, r104.key, &r104);
    memset(&r105, 0, 0xC);
    r105.fn = (void (*)())&fn_80158B84;
    r105.key = ((COB_Module_*)self)->kind + 0x1fe0000;
    fn_80025B18(lbl_804B2904, r105.key, &r105);
    memset(&r106, 0, 0xC);
    r106.fn = (void (*)())&fn_80158C1C;
    r106.key = ((COB_Module_*)self)->kind + 0x1ff0000;
    fn_80025B18(lbl_804B2904, r106.key, &r106);
    memset(&r107, 0, 0xC);
    r107.fn = (void (*)())&fn_80158C68;
    r107.key = ((COB_Module_*)self)->kind + 0x2000000;
    fn_80025B18(lbl_804B2904, r107.key, &r107);
    memset(&r108, 0, 0xC);
    r108.fn = (void (*)())&fn_80158E5C;
    r108.key = ((COB_Module_*)self)->kind + 0x2010000;
    fn_80025B18(lbl_804B2904, r108.key, &r108);
    memset(&r109, 0, 0xC);
    r109.fn = (void (*)())&fn_80158B3C;
    r109.key = ((COB_Module_*)self)->kind + 0x2030000;
    fn_80025B18(lbl_804B2904, r109.key, &r109);
}

// ---- script-VM natives on the COB context (see render_801ABEE8.cpp for the verified handle prologue) ----
extern void* lbl_8054DDF0;                          // VM context (head at +0x2380C, next at +0x23810)
extern void* lbl_8054DD84;                          // universe (ViD singleton)
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);
extern "C" long fn_8007E2C0();                      // pop long
extern "C" void fn_8007E434(long v);               // push long

// Resolve a packed handle at the head (bit 0 set) and pop the head: CUR = head, head = next.
#define COB_VM_TAKE(CUR) {     unsigned long v_ = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);     if (v_ & 1) {         if (v_ & 0x10000) {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         } else {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         }     }     CUR = *(char**)((char*)lbl_8054DDF0 + 0x2380c);     *(void**)((char*)lbl_8054DDF0 + 0x2380c) = *(void**)((char*)lbl_8054DDF0 + 0x23810); }

// 80154C28: push the u16 at +0x3C of the taken object.
extern "C" char* fn_80154C28(char* pc) {
    char* cur;
    COB_VM_TAKE(cur);
    fn_8007E434((long)*(unsigned short*)(cur + 0x3C));
    return pc + 4;
}

// 80154CF8: push the +0x10 word of the material found by key in the list at +0x34.
extern "C" char* fn_80154CF8(char* pc) {
    char* cur;
    COB_VM_TAKE(cur);
    long key = fn_8007E2C0();
    char* m = (char*)COB::pt_SearchGameMaterial(*(COB_tt_GameMaterialList_**)(cur + 0x34), key);
    fn_8007E434(*(long*)(m + 0x10));
    return pc + 4;
}

// 80154DD8: push the +0x8 word of the material found by key in the list at +0x34, or 0 when not found.
extern "C" char* fn_80154DD8(char* pc) {
    char* cur;
    COB_VM_TAKE(cur);
    long key = fn_8007E2C0();
    char* m = (char*)COB::pt_SearchGameMaterial(*(COB_tt_GameMaterialList_**)(cur + 0x34), key);
    fn_8007E434(m != 0 ? *(long*)(m + 0x8) : 0);
    return pc + 4;
}

// 80154EC8: push the +0xC word of the material found by key in the list at +0x34.
extern "C" char* fn_80154EC8(char* pc) {
    char* cur;
    COB_VM_TAKE(cur);
    long key = fn_8007E2C0();
    char* m = (char*)COB::pt_SearchGameMaterial(*(COB_tt_GameMaterialList_**)(cur + 0x34), key);
    fn_8007E434(*(long*)(m + 0xC));
    return pc + 4;
}

// 80154FA8: push the +0x4 word of the material found by key in the list at +0x38, or 0 when not found.
extern "C" char* fn_80154FA8(char* pc) {
    char* cur;
    COB_VM_TAKE(cur);
    long key = fn_8007E2C0();
    char* m = (char*)COB::pt_SearchGameMaterial(*(COB_tt_GameMaterialList_**)(cur + 0x38), key);
    fn_8007E434(m != 0 ? *(long*)(m + 0x4) : 0);
    return pc + 4;
}

// 80155098: take the object and run its routing data computation (argument 0).
extern "C" char* fn_80155098(char* pc) {
    char* cur;
    COB_VM_TAKE(cur);
    ((COB*)cur)->NavRoutingDataCompute(0);
    return pc + 4;
}
