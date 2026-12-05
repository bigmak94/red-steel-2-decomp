// Script API: RAY (ray casts) natives and helpers, main.dol 0x80081690-0x80081C24.
#include "LyN/lyn.h"

struct ViD_tt_RayCast;
class ViD { public: void InitRayCast(ViD_tt_RayCast* ray, unsigned long mask, MTH_tt_Vector3* from, unsigned long flags); };
struct OBJ { void b_RayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* ray, float f); };

extern ViD* lbl_8054DD84;      // ViD universe
extern char* lbl_8054DDF0;     // OBJ pool (cursor pair at +0x23804 / +0x23808)

// last ray-cast result (lbl_804AC478, 0x5C bytes)
struct RAY_Hit {
    MTH_tt_Vector3 pos;        // 0x00
    MTH_tt_Vector3 normal;     // 0x0C
    char p18[0x10];            // 0x18
    long f28;                  // 0x28
    char p2c[4];               // 0x2C
    long f30;                  // 0x30
    char p34[0x40 - 0x34];     // 0x34
    long f40;                  // 0x40 material id
    long f44;                  // 0x44 hit header / object
    char p48[0x5C - 0x48];
};
extern RAY_Hit lbl_804AC478;
#define RAY_HIT ((ViD_tt_RayCast*)&lbl_804AC478)

// gs_MeshReaper (0x5C bytes)
struct RAY_Reaper {
    MTH_tt_Vector3 v0;         // 0x00
    MTH_tt_Vector3 vC;         // 0x0C
    MTH_tt_Vector3 v18;        // 0x18
    char p24[0x54 - 0x24];
    long f54;                  // 0x54
    long f58;                  // 0x58
};
extern RAY_Reaper gs_MeshReaper;

extern "C" long fn_8007E2C0();                                        // VM pop (long)
extern "C" float fn_8007F238();                                       // VM pop (float)
extern "C" MTH_tt_Vector3* fn_8007E678();                             // VM pop (vector pointer)
extern "C" void fn_8007E434(long v);                                  // VM push (long)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                       // VM push (vector)
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);
extern "C" void fn_8006C02C(void* universe);
extern "C" void fn_80077744(void* universe, MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* ray);
extern "C" long fn_800794FC(void* universe, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
extern "C" long fn_80079674(void* universe, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" long fn_800795B8(void* universe, MTH_tt_Vector3* a, float f);
extern "C" OBJ* fn_800817F0();

long RAY_CastWorld_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, long mask) {
    MTH_tt_Vector3 tmp;
    lbl_8054DD84->InitRayCast(RAY_HIT, mask, b, 1);
    fn_80033584(&tmp, b);
    fn_80077744(lbl_8054DD84, a, &tmp, RAY_HIT);
    fn_8006C02C(lbl_8054DD84);
    return lbl_804AC478.f44;
}

extern "C" char* fn_80081704(char* pc) {
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    long l;
    l = fn_8007E2C0();
    b = fn_8007E678();
    a = fn_8007E678();
    fn_8007E434(RAY_CastWorld_C(a, b, l));
    return pc + 4;
}

extern "C" char* fn_80081754(char* pc) {
    OBJ* obj;
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    long mask;
    obj = fn_800817F0();
    mask = fn_8007E2C0();
    b = fn_8007E678();
    a = fn_8007E678();
    MTH_tt_Vector3 tmp;
    lbl_8054DD84->InitRayCast(RAY_HIT, mask, b, 1);
    fn_80033584(&tmp, b);
    float f;
    obj->b_RayCast(a, &tmp, RAY_HIT, f);
    fn_8006C02C(lbl_8054DD84);
    fn_8007E434(lbl_804AC478.f44);
    return pc + 4;
}

extern "C" OBJ* fn_800817F0() {
    char* base = lbl_8054DDF0;
    OBJ* head = *(OBJ**)(base + 0x23804);
    *(OBJ**)(base + 0x23804) = *(OBJ**)(base + 0x23808);
    return head;
}

// NONMATCHING: 99.6% register allocation of the 3 popped vectors / result (logic verified)
extern "C" char* fn_80081808(char* pc) {
    MTH_tt_Vector3* p3;
    MTH_tt_Vector3* p2;
    MTH_tt_Vector3* p1;
    p1 = fn_8007E678();
    p2 = fn_8007E678();
    p3 = fn_8007E678();
    long r = fn_800794FC(lbl_8054DD84, p3, p2, p1);
    fn_8006C02C(lbl_8054DD84);
    fn_8007E434(r);
    return pc + 4;
}

extern "C" char* fn_80081870(char* pc) {
    float f = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    long r = fn_800795B8(lbl_8054DD84, v, f);
    fn_8006C02C(lbl_8054DD84);
    fn_8007E434(r);
    return pc + 4;
}

extern "C" char* fn_800818D4(char* pc) {
    MTH_tt_Vector3* p1 = fn_8007E678();
    MTH_tt_Vector3* p2 = fn_8007E678();
    long r = fn_80079674(lbl_8054DD84, p2, p1);
    fn_8006C02C(lbl_8054DD84);
    fn_8007E434(r);
    return pc + 4;
}

void RAY_PosGet_C(MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, &lbl_804AC478.pos);
}

extern "C" char* fn_8008194C(char* pc) {
    MTH_tt_Vector3 t;
    RAY_PosGet_C(&t);
    fn_8007F080(&t);
    return pc + 4;
}

void RAY_NormalGet_C(MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, &lbl_804AC478.normal);
}

extern "C" char* fn_800819A4(char* pc) {
    MTH_tt_Vector3 t;
    RAY_NormalGet_C(&t);
    fn_8007F080(&t);
    return pc + 4;
}

extern "C" void fn_800819E0(MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, &gs_MeshReaper.v0);
}

extern "C" char* fn_800819FC(char* pc) {
    MTH_tt_Vector3 t;
    fn_800819E0(&t);
    fn_8007F080(&t);
    return pc + 4;
}

extern "C" void fn_80081A38(MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, &gs_MeshReaper.vC);
}

extern "C" char* fn_80081A54(char* pc) {
    MTH_tt_Vector3 t;
    fn_80081A38(&t);
    fn_8007F080(&t);
    return pc + 4;
}

extern "C" void fn_80081A90(MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, &gs_MeshReaper.v18);
}

extern "C" char* fn_80081AAC(char* pc) {
    MTH_tt_Vector3 t;
    fn_80081A90(&t);
    fn_8007F080(&t);
    return pc + 4;
}

extern "C" char* fn_80081AE8(char* pc) {
    fn_8007E434(gs_MeshReaper.f58);
    return pc + 4;
}

extern "C" char* fn_80081B24(char* pc) {
    fn_8007E434(gs_MeshReaper.f54);
    return pc + 4;
}

extern "C" char* fn_80081B60(char* pc) {
    fn_8007E434(lbl_804AC478.f30);
    return pc + 4;
}

long RAY_MatIdGet_C() {
    return lbl_804AC478.f40;
}

extern "C" char* fn_80081BAC(char* pc) {
    fn_8007E434(lbl_804AC478.f40);
    return pc + 4;
}

extern "C" char* fn_80081BE8(char* pc) {
    fn_8007E434(lbl_804AC478.f28);
    return pc + 4;
}
