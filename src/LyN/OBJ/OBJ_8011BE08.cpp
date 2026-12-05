// Script API: OBJ bounding-box / world-mdf natives and wake-up list (0x8011BE08-0x8011C400).
#include "LyN/lyn.h"

struct MTH_tt_Box;

// Object: fields used here. 0x18 flags (0x10000000 = duplicate), 0x2c modifier array base, 0x30 stride,
// 0x38 modifier count, 0x80 world pointer assigned by OBJ_WorldAssign_C.
struct OBJ {
    char pad0[0x18];
    unsigned long f18;
    char pad1[0x10];
    char* f2c;
    unsigned long f30;
    char pad2[4];
    unsigned long f38;
    char pad3[0x44];
    void* f80;
    void GetOOBox(MTH_tt_Box* box);
};

// Oriented box as returned by OBJ::GetOOBox: three vectors (0x24 bytes).
struct OBJ_Box_ { MTH_tt_Vector3 v0, v1, v2; };

extern "C" OBJ* fn_800817F0();                                          // pop OBJ*
extern "C" long fn_8007E2C0();                                          // pop long
extern "C" float fn_8007F238();                                         // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();                               // pop vector*
extern "C" void fn_8007E434(long v);                                    // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                         // push vector
long OBJ_BVView3Dto2DRect_C(OBJ* obj, long, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" void fn_800FA548(void* m, long on);
extern "C" void* po_ModifierGetByType__3ViDFP8TOOarrayUsUl(void*, void*, unsigned short, unsigned long);
extern void* lbl_8054DD84;                                              // universe

extern "C" char* fn_8011BE08(char* pc) {
    OBJ* obj;
    long l;
    MTH_tt_Vector3* b;
    MTH_tt_Vector3* a;
    obj = fn_800817F0();
    a = fn_8007E678();
    b = fn_8007E678();
    l = fn_8007E2C0();
    fn_8007E434(OBJ_BVView3Dto2DRect_C(obj, l, b, a));
    return pc + 4;
}

void OBJ_BVMaxGet_C(OBJ* obj, MTH_tt_Vector3* out) {
    OBJ_Box_ box;
    obj->GetOOBox((MTH_tt_Box*)&box);
    MTH_M_VecCopy(out, &box.v2);
}

extern "C" char* fn_8011BEAC(char* pc) {
    MTH_tt_Vector3 v;
    OBJ_BVMaxGet_C(fn_800817F0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

void OBJ_BVMinGet_C(OBJ* obj, MTH_tt_Vector3* out) {
    OBJ_Box_ box;
    obj->GetOOBox((MTH_tt_Box*)&box);
    MTH_M_VecCopy(out, &box.v1);
}

extern "C" char* fn_8011BF30(char* pc) {
    MTH_tt_Vector3 v;
    OBJ_BVMinGet_C(fn_800817F0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_8011BF70(OBJ* obj, MTH_tt_Vector3* out) {
    OBJ_Box_ box;
    obj->GetOOBox((MTH_tt_Box*)&box);
    MTH_M_VecCopy(out, &box.v0);
}

extern "C" char* fn_8011BFB4(char* pc) {
    MTH_tt_Vector3 v;
    fn_8011BF70(fn_800817F0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_8011BFF4(OBJ* obj, MTH_tt_Vector3* out1, MTH_tt_Vector3* out2, MTH_tt_Vector3* out0) {
    OBJ_Box_ box;
    obj->GetOOBox((MTH_tt_Box*)&box);
    if (out0) MTH_M_VecCopy(out0, &box.v0);
    if (out1) MTH_M_VecCopy(out1, &box.v1);
    if (out2) MTH_M_VecCopy(out2, &box.v2);
}

extern "C" char* fn_8011C088(char* pc) {
    OBJ* obj;
    MTH_tt_Vector3* c;
    MTH_tt_Vector3* b;
    MTH_tt_Vector3* a;
    obj = fn_800817F0();
    a = fn_8007E678();
    b = fn_8007E678();
    c = fn_8007E678();
    fn_8011BFF4(obj, c, b, a);
    return pc + 4;
}

// NONMATCHING: 93.9% register allocation of the wake list (target keeps the universe base in r6 and reuses r4 for the count; tried 4 declaration/temporary orders)
void OBJ_WakeUpSet_C(OBJ* obj) {
    char* u = (char*)lbl_8054DD84;
    unsigned long* cnt = (unsigned long*)(u + 0x9C18);
    unsigned long n = *cnt;
    unsigned long m = n + 1;
    *(OBJ**)(u + 0x9B18 + n * 4) = obj;
    *cnt = m;
}

extern "C" char* fn_8011C108(char* pc) {
    OBJ_WakeUpSet_C(fn_800817F0());
    return pc + 4;
}

long OBJ_IsDuplicated_C(OBJ* obj) { return (obj->f18 & 0x10000000) != 0; }

extern "C" char* fn_8011C150(char* pc) {
    fn_8007E434(OBJ_IsDuplicated_C(fn_800817F0()));
    return pc + 4;
}

long OBJ_MdfByRankGet_C(OBJ* obj, long rank) {
    if (rank >= (long)obj->f38) return 0;
    return *(long*)(obj->f2c + rank * obj->f30);
}

extern "C" char* fn_8011C1BC(char* pc) {
    OBJ* obj = fn_800817F0();
    long rank = fn_8007E2C0();
    fn_8007E434(OBJ_MdfByRankGet_C(obj, rank));
    return pc + 4;
}

long OBJ_MdfCountGet_C(OBJ* obj) { return obj->f38; }

extern "C" char* fn_8011C20C(char* pc) {
    fn_8007E434(fn_800817F0()->f38);
    return pc + 4;
}

void OBJ_WorldAssign_C(OBJ* obj, long id) {
    char* u = (char*)lbl_8054DD84;
    unsigned long n = *(unsigned long*)(u + 0x10);
    for (unsigned long i = 0; i < n; i++) {
        void* w = *(void**)(u + 0x18 + i * 4);
        if (w && (unsigned long)id == *(unsigned long*)w) {
            obj->f80 = w;
            return;
        }
    }
}

extern "C" char* fn_8011C28C(char* pc) {
    long id = fn_8007E2C0();
    OBJ_WorldAssign_C(fn_800817F0(), id);
    return pc + 4;
}

extern "C" void fn_8011C2CC(OBJ* obj) {
    void* m = po_ModifierGetByType__3ViDFP8TOOarrayUsUl(lbl_8054DD84, (char*)obj + 0x2c, 6, 0);
    if (m) fn_800FA548(m, 1);
}

extern "C" char* fn_8011C310(char* pc) {
    fn_8011C2CC(fn_800817F0());
    return pc + 4;
}

extern "C" void fn_8011C344(OBJ* obj) {
    void* m = po_ModifierGetByType__3ViDFP8TOOarrayUsUl(lbl_8054DD84, (char*)obj + 0x2c, 6, 0);
    if (m) fn_800FA548(m, 0);
}

extern "C" char* fn_8011C388(char* pc) {
    fn_8011C344(fn_800817F0());
    return pc + 4;
}

extern "C" char* fn_8011C3BC(char* pc) {
    fn_800817F0();
    fn_8007F238();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}
