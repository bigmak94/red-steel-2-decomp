// COB navigation zones, wall ray casts and bounding-volume collision entry points, engine functions
// 0x80150FC8-0x80155168 (packet D0301, part of a larger TU).
#include "LyN/lyn.h"

struct COB_tt_Vector3 { short x; short y; float z; };   // 8 bytes, layer point
struct MTH_tt_TrMatrix { char m[0x80]; MTH_tt_Vector3 t; char pad[4]; };   // t at +0x80 (translation)
struct COB_tt_GameMaterial;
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
    COB_tt_NavEnt_* ent;               // +0x1C (COB u8 >= 9) entries, stride 8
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
    char p44[0x60 - 0x44];
    unsigned long u60;                 // +0x60 capsule enable
    char p64[0x78 - 0x64];
    COB_tt_ZoneList_* p78;             // +0x78 zone list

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

// 80151C88: out = a + b for the packed 8-byte points (x, y as shorts, z as float).
void COB_Vec3Add(COB_tt_Vector3* out, const COB_tt_Vector3* a, const COB_tt_Vector3* b) {
    out->x = (short)(a->x + b->x);
    out->y = (short)(a->y + b->y);
    out->z = a->z + b->z;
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
                w->ent = (COB_tt_NavEnt_*)fn_8001CBD8(lbl_804A807C, w->u0 * 8);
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
extern "C" long fn_80152A80(unsigned long a) { return 1; }

// 80152A88: game-material test of the key a in the library owned by lbl_8054DF20.
extern "C" long fn_80152A88(unsigned long a) {
    COB_tt_GameMaterialList_* list = *(COB_tt_GameMaterialList_**)(lbl_8054DF20 + 0x38);
    if (list == 0) return 1;
    COB_tt_GameMaterial* mat = COB::pt_SearchGameMaterial(list, a);
    if (mat == 0) return 1;
    return fn_8006C518(lbl_8054DD84, mat) != 0;
}

// NONMATCHING: 82% register assignment and the universe-table flag tests (logic verified against the asm)
// 80153068: ray cast against this COB (K3D geometry plus the optional capsule test); fills the hit record rc.
struct RC_ { char p0[0x28]; long f28; char p2C[4]; long f30; long f34; long f38; long f3C; unsigned long f40; COB* f44; unsigned long f48; long f4C; long f50; long f54; long f58; };
long COB::b_RayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* rcp, float r) {
    RC_* rc = (RC_*)rcp;
    if ((*(unsigned long*)((char*)p18 + 0x14) & 0x400) == 0) return 0;
    if (((u4 & 0x2) | (u4 & 0x40000)) == 0) return 0;
    if (u4 & 0x10000) return 0;
    if (u3c != lbl_8054DE98) return 0;
    if (p24 == 0) return 0;
    char* uni = (char*)lbl_8054DD84;
    unsigned long cnt = *(unsigned long*)(uni + 0x7798);
    for (unsigned long i = 0; i < cnt; i++) {
        unsigned long t = *(unsigned long*)(uni + 0x7648 + i * 0x14);
        unsigned long m = *(unsigned long*)(uni + 0x764C + i * 0x14);
        if (t == 0x10004) {
            if ((u40 & m) == 0) return 0;
            goto check_hit;
        }
        if (t == 0x20004) {
check_hit:
            if (u40 & m) return 0;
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
    unsigned long pfA = (*(unsigned long*)(uni + 0x7790) == 0) ? (unsigned long)fn_80152A80 : 0;
    unsigned long pfB = (*(unsigned long*)(uni + 0x7794) == 0) ? (unsigned long)fn_80152A88 : 0;
    lbl_8054DF20 = (char*)rc;
    float junk;                                   // the target passes whatever is in f1 here
    long r31 = ((K3D_geometric*)p24)->b_RayCast((MTH_tt_TrMatrix*)mat, a, b, (INT_tt_RayCast*)rcp, (unsigned long*)&rc->f30, (unsigned long*)&rc->f34, (unsigned long*)&rc->f4C, (unsigned long*)&rc->f50, (unsigned long (*)(unsigned long))pfA, (unsigned long (*)(unsigned long))pfB, *(unsigned long*)((char*)p18 + 0x14), junk);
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
        return r31;
    }
    rc->f38 = saved38;
    rc->f3C = saved3C;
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
