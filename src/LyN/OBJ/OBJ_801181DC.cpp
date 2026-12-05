// Script API: OBJ position / orientation natives and their _C functions (0x801181DC-0x801189F4).
#include "LyN/lyn.h"

// World matrix of an object (0x90 bytes): init/current horizon, sight, banking vectors, translation.
struct MTH_tt_TrMatrix {
    char pad0[0x40];  MTH_tt_Vector3 horizon;
    char pad1[4];     MTH_tt_Vector3 sight;
    char pad2[4];     MTH_tt_Vector3 banking;
    char pad3[0x14];  MTH_tt_Vector3 pos;
    char pad4[4];
};

struct OBJ {
    char pad0[0x14];
    unsigned long f14;               // bit 0x800: object wants its matrix re-applied (see f18)
    unsigned long f18;               // bit 0x1: dirty flag
    char pad1[0x10];
    char* modBase;                   // 0x2C: modifier array
    unsigned long modStride;         // 0x30
    void SetMatrixTranslation(const MTH_tt_Vector3* v, unsigned long a, unsigned long b);
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
    void SetMatrixOld(const MTH_tt_TrMatrix* m);
    MTH_tt_TrMatrix* pt_GetMatrixInit();
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long dflt);
};

extern "C" void* memcpy(void*, const void*, unsigned long);
extern float lbl_8054DBB8;                                              // frame step (time delta)
extern "C" OBJ* fn_800817F0();                                          // pop OBJ*
extern "C" void fn_8008059C(MTH_tt_Vector3* out);                       // pop vector into out
extern "C" MTH_tt_Vector3* fn_8007E678();                               // pop vector*
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                         // push vector
extern "C" MTH_tt_TrMatrix* fn_8006D108(OBJ* obj, long, long);          // world matrix of an object
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b);   // out = a - b
extern "C" float fn_800D65D8(float x);                                  // safe reciprocal (0 for 0)
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);     // out = in * s
void OBJ_local_PosSet_C(OBJ* obj, MTH_tt_Vector3* v);
void MTH_TrMatrixMakeRotUsingX(MTH_tt_TrMatrix* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixMakeRotUsingY(MTH_tt_TrMatrix* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixMakeRotUsingZ(MTH_tt_TrMatrix* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

extern "C" char* fn_801181DC(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    fn_8008059C(&v);
    OBJ_local_PosSet_C(obj, &v);
    return pc + 4;
}

void OBJ_PosSet_C(OBJ* obj, MTH_tt_Vector3* v) {
    obj->SetMatrixTranslation(v, 1, 1);
    if (obj->f14 & 0x800) obj->f18 |= 1;
}

extern "C" char* fn_80118274(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    fn_8008059C(&v);
    OBJ_PosSet_C(obj, &v);
    return pc + 4;
}

void OBJ_PosSetCut_C(OBJ* obj, MTH_tt_Vector3* v) {
    MTH_tt_TrMatrix m;
    MTH_tt_TrMatrix* src = fn_8006D108(obj, 1, 1);
    if ((void*)&m != (void*)src) memcpy(&m, src, 0x90);
    MTH_M_VecCopy(&m.pos, v);
    obj->SetMatrix(&m, 1, 1);
    obj->SetMatrixOld(&m);
    if (obj->f14 & 0x800) obj->f18 |= 1;
}

extern "C" char* fn_80118368(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    fn_8008059C(&v);
    OBJ_PosSetCut_C(obj, &v);
    return pc + 4;
}

// NONMATCHING: 95.6% fast-path argument setup (matrix pointer copied via r5 before +0x80, 4 bytes)
void OBJ_PosSetDyn_C(OBJ* obj, MTH_tt_Vector3* v) {
    char* mod = 0;
    unsigned long idx = obj->u32_ModifierFindByType(0x15, 0xFFFFFFFF);
    if (idx != 0xFFFFFFFF) mod = *(char**)(obj->modBase + idx * obj->modStride);
    if (mod) {
        MTH_tt_Vector3 d;
        fn_80010CE0(&d, v, &fn_8006D108(obj, 1, 1)->pos);
        float s = fn_800D65D8(lbl_8054DBB8);
        fn_80015FD4(&d, &d, s);
        MTH_M_VecCopy((MTH_tt_Vector3*)(mod + 0x310), &d);
    } else {
        MTH_tt_TrMatrix m;
        MTH_tt_TrMatrix* src = fn_8006D108(obj, 1, 1);
        if ((void*)&m != (void*)src) memcpy(&m, src, 0x90);
        MTH_M_VecCopy(&m.pos, v);
        obj->SetMatrix(&m, 1, 1);
        if (obj->f14 & 0x800) obj->f18 |= 1;
    }
}

extern "C" char* fn_801184D4(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    fn_8008059C(&v);
    OBJ_PosSetDyn_C(obj, &v);
    return pc + 4;
}

void OBJ_HorizonGet_C(OBJ* obj, MTH_tt_Vector3* out) {
    MTH_tt_TrMatrix* m = fn_8006D108(obj, 1, 1);
    MTH_M_VecCopy(out, &m->horizon);
}

extern "C" char* fn_80118560(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    OBJ_HorizonGet_C(obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

void OBJ_SightGet_C(OBJ* obj, MTH_tt_Vector3* out) {
    MTH_tt_TrMatrix* m = fn_8006D108(obj, 1, 1);
    MTH_M_VecCopy(out, &m->sight);
}

extern "C" char* fn_801185E4(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    OBJ_SightGet_C(obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

void OBJ_BankingGet_C(OBJ* obj, MTH_tt_Vector3* out) {
    MTH_tt_TrMatrix* m = fn_8006D108(obj, 1, 1);
    MTH_M_VecCopy(out, &m->banking);
}

extern "C" char* fn_80118668(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    OBJ_BankingGet_C(obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_801186A8(OBJ* obj, MTH_tt_Vector3* out) {
    MTH_tt_TrMatrix* m = obj->pt_GetMatrixInit();
    MTH_M_VecCopy(out, &m->horizon);
}

extern "C" char* fn_801186E4(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    fn_801186A8(obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_80118724(OBJ* obj, MTH_tt_Vector3* out) {
    MTH_tt_TrMatrix* m = obj->pt_GetMatrixInit();
    MTH_M_VecCopy(out, &m->sight);
}

extern "C" char* fn_80118760(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    fn_80118724(obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_801187A0(OBJ* obj, MTH_tt_Vector3* out) {
    MTH_tt_TrMatrix* m = obj->pt_GetMatrixInit();
    MTH_M_VecCopy(out, &m->banking);
}

extern "C" char* fn_801187DC(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    fn_801187A0(obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

void OBJ_HorizonSet_C(OBJ* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_tt_TrMatrix m;
    MTH_tt_TrMatrix* src = fn_8006D108(obj, 1, 1);
    if ((void*)&m != (void*)src) memcpy(&m, src, 0x90);
    MTH_TrMatrixMakeRotUsingX(&m, a, b);
    obj->SetMatrix(&m, 1, 1);
    if (obj->f14 & 0x800) obj->f18 |= 1;
}

extern "C" char* fn_801188B4(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* a = fn_8007E678();
    OBJ_HorizonSet_C(obj, a, b);
    return pc + 4;
}

void OBJ_SightSet_C(OBJ* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_tt_TrMatrix m;
    MTH_tt_TrMatrix* src = fn_8006D108(obj, 1, 1);
    if ((void*)&m != (void*)src) memcpy(&m, src, 0x90);
    MTH_TrMatrixMakeRotUsingY(&m, a, b);
    obj->SetMatrix(&m, 1, 1);
    if (obj->f14 & 0x800) obj->f18 |= 1;
}

extern "C" char* fn_8011899C(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* a = fn_8007E678();
    OBJ_SightSet_C(obj, a, b);
    return pc + 4;
}

void OBJ_BankingSet_C(OBJ* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_tt_TrMatrix m;
    MTH_tt_TrMatrix* src = fn_8006D108(obj, 1, 1);
    if ((void*)&m != (void*)src) memcpy(&m, src, 0x90);
    MTH_TrMatrixMakeRotUsingZ(&m, a, b);
    obj->SetMatrix(&m, 1, 1);
    if (obj->f14 & 0x800) obj->f18 |= 1;
}
