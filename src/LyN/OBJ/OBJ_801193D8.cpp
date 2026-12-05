// Script API: OBJ scale and rotation natives and their _C helpers (0x801193D8-0x80119E08).
#include "LyN/lyn.h"

// Vector copy through f1/f0 (the restore paths of the global and local-axis rotations load with f1 first).
#define OBJ_M_VecCopyF1(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); asm { psq_l f1, 0(_s), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f1, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0 } }

struct BV_BoundingVolume;
extern long lbl_8054DF80;                                               // scale switch (0 = use 1.0)
extern float lbl_8054DF8C;                                              // scale value when the switch is set

// World matrix block of an object: 0x40-0x7F a 4x4 (horizon/sight/banking), 0x80 translation, 0x8C flags.
struct MTH_tt_TrMatrix {
    char pad0[0x80];
    MTH_tt_Vector3 pos;
    unsigned long flags;      // 0x8C: bit 0 = force the scale/rotate path
};

// Holder linked from an object at +0x8: flags at +0x8 (0x10000 = skip), world matrix pointer at +0xC.
struct OBJ_Link {
    char pad0[8];
    unsigned long flags;      // 0x08
    MTH_tt_TrMatrix* mat;     // 0x0C
};

struct OBJ {
    char pad0[8];
    OBJ_Link* link;           // 0x08
    char pad1[8];
    unsigned long f14;        // 0x14: state flags (0x800 = transform changed)
    unsigned long f18;        // 0x18: pending update flag, bit 0
    char pad2[0x0E];
    unsigned char b2A;        // 0x2A: byte field
    void SetMatrixScale(const MTH_tt_Matrix44* m, unsigned long a, unsigned long b);
    void SetLocalMatrixTranslation(const MTH_tt_Vector3* v);
    void UpdateBVChange(BV_BoundingVolume* bv);
};

extern "C" OBJ* fn_800817F0();                                          // pop OBJ*
extern "C" long fn_8007E2C0();                                          // pop long
extern "C" float fn_8007F238();                                         // pop float
extern "C" MTH_tt_TrMatrix* fn_8006D108(OBJ* obj, long, long);          // world matrix of an object
extern "C" void fn_80036CC0(void* dst, void* src);                      // 4x4 copy, 64 bytes
extern "C" float fn_800ECD38(float x, float period);                    // wrap angle into one period
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);   // normalise
extern "C" void fn_8010FF28(OBJ* obj, const MTH_tt_Matrix44* m, unsigned long a, unsigned long b);
extern "C" void fn_800381D8(MTH_tt_Matrix44* m, const MTH_tt_Vector3* axis, float angle);
extern "C" float fn_80119824();
extern "C" void fn_801198A8(OBJ* obj, float x, float y, float z);
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
void MTH_Matrix44RotateAroundLocalXAxis(MTH_tt_Matrix44* m, float a);
void MTH_Matrix44RotateAroundLocalYAxis(MTH_tt_Matrix44* m, float a);
void MTH_Matrix44RotateAroundLocalZAxis(MTH_tt_Matrix44* m, float a);
void MTH_Matrix44RotateAroundGlobalXAxis(MTH_tt_Matrix44* m, float a);
void MTH_Matrix44RotateAroundGlobalYAxis(MTH_tt_Matrix44* m, float a);
void MTH_Matrix44RotateAroundGlobalZAxis(MTH_tt_Matrix44* m, float a);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* b, const MTH_tt_Matrix44* c);

// NONMATCHING: 98.1% branch layout of the identity-skip tests (target ends them with bne + b)
void OBJ_ScaleSet_C(OBJ* obj, float x, float y, float z) {
    OBJ_Link* link = obj->link;
    unsigned long has = 0;
    MTH_tt_Vector3 saved;
    if (link && !(link->flags & 0x10000)) has = 1;
    if (has) MTH_M_VecCopy(&saved, &link->mat->pos);
    MTH_tt_TrMatrix* world = fn_8006D108(obj, 1, 1);
    if (!(world->flags & 1)) {
        if (x == 0.0f && y == 0.0f && z == 0.0f) return;
        if (x == 1.0f && y == 1.0f && z == 1.0f) return;
    }
    MTH_tt_Matrix44 m;
    MTH_Matrix44SetIdentity(&m);
    m.m[0][0] = x;
    m.m[1][1] = y;
    m.m[2][2] = z;
    obj->SetMatrixScale(&m, 1, 1);
    if (has) obj->SetLocalMatrixTranslation(&saved);
}

unsigned long* OBJ_ScaleSet(unsigned long* pc) {
    OBJ* obj = fn_800817F0();
    float x, y, z;
    z = fn_8007F238();
    y = fn_8007F238();
    x = fn_8007F238();
    OBJ_ScaleSet_C(obj, x, y, z);
    return pc + 1;
}

extern "C" char* fn_80119594(char* pc) {
    OBJ* obj = fn_800817F0();
    float s = fn_8007F238();
    OBJ_ScaleSet_C(obj, s, s, s);
    return pc + 4;
}

extern "C" char* fn_801195DC(char* pc) {
    OBJ* obj = fn_800817F0();
    obj->UpdateBVChange(0);
    return pc + 4;
}

extern "C" char* fn_80119614(char* pc) {
    fn_800817F0();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_80119648(char* pc) {
    OBJ* obj = fn_800817F0();
    long v = fn_8007E2C0();
    obj->b2A = (unsigned char)v;
    return pc + 4;
}

// NONMATCHING: 99.3% zero tests load the 0.0f constant into f1 instead of f0 (register only)
void OBJ_RotateLocal_C(OBJ* obj, float x, float y, float z) {
    float s = fn_80119824();
    x *= s;
    y *= s;
    z *= s;
    OBJ_Link* link = obj->link;
    unsigned long has = link != 0;
    MTH_tt_Vector3 saved;
    if (has) MTH_M_VecCopy(&saved, &link->mat->pos);
    MTH_tt_TrMatrix* world = fn_8006D108(obj, 1, 1);
    MTH_tt_Matrix44 m;
    fn_80036CC0(&m, (char*)world + 0x40);
    if (x != 0.0f) MTH_Matrix44RotateAroundLocalXAxis(&m, fn_800ECD38(x, 6.2831855f));
    if (y != 0.0f) MTH_Matrix44RotateAroundLocalYAxis(&m, fn_800ECD38(y, 6.2831855f));
    if (z != 0.0f) MTH_Matrix44RotateAroundLocalZAxis(&m, fn_800ECD38(z, 6.2831855f));
    fn_80033584((MTH_tt_Vector3*)&m.m[0][0], (MTH_tt_Vector3*)&m.m[0][0]);
    fn_80033584((MTH_tt_Vector3*)&m.m[1][0], (MTH_tt_Vector3*)&m.m[1][0]);
    fn_80033584((MTH_tt_Vector3*)&m.m[2][0], (MTH_tt_Vector3*)&m.m[2][0]);
    fn_8010FF28(obj, &m, 1, 1);
    if (has) obj->SetLocalMatrixTranslation(&saved);
    if (obj->f14 & 0x800) obj->f18 |= 1;
}

unsigned long* OBJ_RotateLocal(unsigned long* pc) {
    OBJ* obj = fn_800817F0();
    float x, y, z;
    z = fn_8007F238();
    y = fn_8007F238();
    x = fn_8007F238();
    OBJ_RotateLocal_C(obj, x, y, z);
    return pc + 1;
}

// NONMATCHING: 97.4% restore copy register order (f1/f0) and stack temporaries differ
extern "C" void fn_801198A8(OBJ* obj, float x, float y, float z) {
    float s = fn_80119824();
    x *= s;
    y *= s;
    z *= s;
    OBJ_Link* link = obj->link;
    unsigned long has = link != 0;
    MTH_tt_Vector3 saved;
    if (has) MTH_M_VecCopy(&saved, &link->mat->pos);
    MTH_tt_TrMatrix* world = fn_8006D108(obj, 1, 1);
    MTH_tt_Matrix44 m;
    fn_80036CC0(&m, (char*)world + 0x40);
    if (x != 0.0f) MTH_Matrix44RotateAroundGlobalXAxis(&m, fn_800ECD38(x, 6.2831855f));
    if (y != 0.0f) MTH_Matrix44RotateAroundGlobalYAxis(&m, fn_800ECD38(y, 6.2831855f));
    if (z != 0.0f) MTH_Matrix44RotateAroundGlobalZAxis(&m, fn_800ECD38(z, 6.2831855f));
    fn_80033584((MTH_tt_Vector3*)&m.m[0][0], (MTH_tt_Vector3*)&m.m[0][0]);
    fn_80033584((MTH_tt_Vector3*)&m.m[1][0], (MTH_tt_Vector3*)&m.m[1][0]);
    fn_80033584((MTH_tt_Vector3*)&m.m[2][0], (MTH_tt_Vector3*)&m.m[2][0]);
    fn_8010FF28(obj, &m, 1, 1);
    if (has) OBJ_M_VecCopyF1(&obj->link->mat->pos, &saved);
    if (obj->f14 & 0x800) obj->f18 |= 1;
}

unsigned long* OBJ_RotateGlobal(unsigned long* pc) {
    OBJ* obj = fn_800817F0();
    float x, y, z;
    z = fn_8007F238();
    y = fn_8007F238();
    x = fn_8007F238();
    fn_801198A8(obj, x, y, z);
    return pc + 1;
}

void OBJ_RotateLocalX_C(OBJ* obj, float x) { OBJ_RotateLocal_C(obj, x, 0.0f, 0.0f); }

extern "C" char* fn_80119AC8(char* pc) {
    OBJ* obj = fn_800817F0();
    float x = fn_8007F238();
    OBJ_RotateLocal_C(obj, x, 0.0f, 0.0f);
    return pc + 4;
}

void OBJ_RotateLocalY_C(OBJ* obj, float y) { OBJ_RotateLocal_C(obj, 0.0f, y, 0.0f); }

extern "C" char* fn_80119B28(char* pc) {
    OBJ* obj = fn_800817F0();
    float y = fn_8007F238();
    OBJ_RotateLocal_C(obj, 0.0f, y, 0.0f);
    return pc + 4;
}

void OBJ_RotateLocalZ_C(OBJ* obj, float z) { OBJ_RotateLocal_C(obj, 0.0f, 0.0f, z); }

unsigned long* OBJ_RotateLocalZ(unsigned long* pc) {
    OBJ* obj = fn_800817F0();
    float z = fn_8007F238();
    OBJ_RotateLocal_C(obj, 0.0f, 0.0f, z);
    return pc + 1;
}

void OBJ_RotateGlobalX_C(OBJ* obj, float x) { fn_801198A8(obj, x, 0.0f, 0.0f); }

extern "C" char* fn_80119BEC(char* pc) {
    OBJ* obj = fn_800817F0();
    float x = fn_8007F238();
    fn_801198A8(obj, x, 0.0f, 0.0f);
    return pc + 4;
}

void OBJ_RotateGlobalY_C(OBJ* obj, float y) { fn_801198A8(obj, 0.0f, y, 0.0f); }

unsigned long* OBJ_RotateGlobalY(unsigned long* pc) {
    OBJ* obj = fn_800817F0();
    float y = fn_8007F238();
    fn_801198A8(obj, 0.0f, y, 0.0f);
    return pc + 1;
}

void OBJ_RotateGlobalZ_C(OBJ* obj, float z) { fn_801198A8(obj, 0.0f, 0.0f, z); }

extern "C" char* fn_80119CB0(char* pc) {
    OBJ* obj = fn_800817F0();
    float z = fn_8007F238();
    fn_801198A8(obj, 0.0f, 0.0f, z);
    return pc + 4;
}

// NONMATCHING: 96.7% stack temporary placement and matrix-copy load order
void OBJ_RotateAroundLocalAxis_C(OBJ* obj, MTH_tt_Vector3* axis, float angle) {
    angle *= fn_80119824();
    OBJ_Link* link = obj->link;
    unsigned long has = link != 0;
    MTH_tt_Vector3 saved;
    if (has) MTH_M_VecCopy(&saved, &link->mat->pos);
    MTH_tt_TrMatrix* world = fn_8006D108(obj, 1, 1);
    MTH_tt_Matrix44 rot;
    fn_800381D8(&rot, axis, fn_800ECD38(angle, 6.2831855f));
    MTH_tt_Matrix44 m;
    fn_80036CC0(&m, (char*)world + 0x40);
    MTH_tt_Matrix44 out;
    MTH_Matrix33MulTr(&out, &rot, (MTH_tt_Vector3*)((char*)&rot + 0x30), &m);
    fn_8010FF28(obj, &out, 1, 1);
    if (has) OBJ_M_VecCopyF1(&obj->link->mat->pos, &saved);
}

// 0x80119824: defined after its callers (out of address order) so they call it instead of inlining it.
extern "C" float fn_80119824() {
    return lbl_8054DF80 ? lbl_8054DF8C : 1.0f;
}
