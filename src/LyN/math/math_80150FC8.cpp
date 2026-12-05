// COB navigation zones, wall ray casts and bounding-volume collision entry points, engine functions
// 0x80150FC8-0x80155168 (packet D0301, part of a larger TU).
#include "LyN/lyn.h"

struct COB_tt_Vector3 { short x; short y; float z; };   // 8 bytes, layer point
struct MTH_tt_TrMatrix { char m[0x80]; MTH_tt_Vector3 t; char pad[4]; };   // t at +0x80 (translation)
struct COB_tt_GameMaterial;
struct COB_tt_GameMaterialList_ { COB_tt_GameMaterial* entries; unsigned long count; };
struct MTH_tt_Matrix44;
struct COB_tt_Layer;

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
extern "C" unsigned long fn_8002CC1C(unsigned char** s, long a, long b);   // read a value from the zone stream
extern "C" void fn_8002CE84(void* dst, unsigned char** s, long a, long b);
extern "C" unsigned long fn_8002CCDC(unsigned char** s, long a, long b, long c);
extern "C" void* fn_8001CBD8(void* heap, long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" int fn_8003C590(char* dst, const char* fmt, ...);
extern char lbl_804A807C[];                         // heap (an address, not a pointer variable)
extern float lbl_8054F078;                          // 1.0f

void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* m);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

class K3D_geometric {
public:
    long b_CollisionAgainstBox(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_TrMatrix* m, unsigned long f);
    long b_CollisionAgainstSphere(MTH_tt_Vector3* c, float r, unsigned long f);
    long b_CollisionAgainstTriangle(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, unsigned long f);
    long bComputeBV(MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d, unsigned long f);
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
    char p28[0x78 - 0x28];
    COB_tt_ZoneList_* p78;             // +0x78 zone list

    static COB_tt_GameMaterial* pt_SearchGameMaterial(COB_tt_GameMaterialList_* list, unsigned long key);
    void NavZoneFlagReset();
    void NavZoneListDestroy();
    void NavZoneListLoad(unsigned char** s);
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

// NONMATCHING: 80% n kept as unsigned long (clrlwi per use in the target), 12 bytes longer; logic verified
// 80152840: read the zone table from the stream (the zone list is only replaced when the count is non zero).
void COB::NavZoneListLoad(unsigned char** s) {
    unsigned long n = fn_8002CC1C(s, 2, 0);
    if ((unsigned short)n == 0) return;
    COB_tt_ZoneList_* zl = (COB_tt_ZoneList_*)fn_8001CBD8(lbl_804A807C, 8);
    p78 = zl;
    zl->count = (unsigned short)n;
    zl->cap = (unsigned short)n;
    zl->recs = (COB_tt_ZoneRec_*)fn_8001CBD8(lbl_804A807C, n * 0xE4);
    memset(zl->recs, 0, 4);
    float one = lbl_8054F078;
    for (unsigned short i = 0; i < (unsigned short)n; i++) {
        p78->recs[i].u0 = (unsigned short)fn_8002CC1C(s, 2, 0);
        p78->recs[i].u2 = (unsigned short)fn_8002CC1C(s, 2, 0);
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
            for (unsigned short k = 0; k < p78->recs[i].u2; k++) {
                p78->recs[i].pA0[k] = (unsigned short)fn_8002CC1C(s, 2, 0);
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
