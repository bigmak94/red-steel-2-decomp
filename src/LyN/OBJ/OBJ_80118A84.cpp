// Script API: OBJ hierarchy (father / child), key, distance and orientation natives and their _C functions, packet D0470,
// main.dol 0x80118A84-0x80119380 (part of a larger TU).
#include "LyN/lyn.h"

// World transform (0x90 bytes): 4x4 at 0x00, rotation 4x4 at 0x40 (horizon / sight / banking), translation at 0x80,
// flags at 0x8C (bit 0 = force the scale/rotate path).
struct MTH_tt_TrMatrix {
    MTH_tt_Matrix44 m0;
    MTH_tt_Matrix44 m1;
    MTH_tt_Vector3 pos;
    unsigned long flags;
};

// Hierarchy link, OBJ+0x08 (father f4, first child f0, local transform).
struct OBJHie { OBJ* f0; OBJ* f4; unsigned long f8; MTH_tt_TrMatrix* local; };

// Holder linked from an object at +0x8: flags at +0x8, world matrix pointer at +0xC.
struct OBJ_Link { char pad0[8]; unsigned long flags; MTH_tt_TrMatrix* mat; };

struct OBJ {
    char pad0[8];
    union { OBJHie* hie; OBJ_Link* link; };          // 0x08
    char pad1[0x54];
    long f60;                                        // 0x60: key
    char pad2[0x20];
    long* f84;                                       // 0x84
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
    void HieCreate(OBJ* a, OBJ* b, unsigned long c);
    void HieSetFather(OBJ* father);
};

extern "C" OBJ* fn_800817F0();                                  // pop OBJ*
extern "C" OBJ* fn_80090490();                                  // pop OBJ* (second)
extern "C" long fn_8007E2C0();                                  // pop long
extern "C" MTH_tt_Vector3* fn_8007E678();                       // pop vector*
extern "C" float fn_8007F238();                                 // pop float
extern "C" void fn_8007E434(long v);                            // push long
extern "C" void fn_8007F298(float f);                           // push float
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" MTH_tt_TrMatrix* fn_8006D108(OBJ* obj, long, long);  // world matrix of an object
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b);   // out = a - b
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);                // squared norm
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" long fn_80113AA4(OBJ* obj);                          // object value at +0x80 (0 if none)
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);   // normalise
extern "C" void fn_80036CC0(void* dst, const void* src);        // 4x4 copy, 64 bytes
extern "C" void fn_80085184(MTH_tt_TrMatrix* m);                // TrMatrix identity
extern "C" float fn_80016250(float x);                          // fabs
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);   // vector set
void OBJ_BankingSet_C(OBJ* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* in);
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
void MTH_Matrix44Mul33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);

inline MTH_tt_Vector3* OBJ_WorldPos(OBJ* obj) { return &fn_8006D108(obj, 1, 1)->pos; }

extern "C" char* fn_80118A84(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3* a = fn_8007E678();
    MTH_tt_Vector3* b = fn_8007E678();
    OBJ_BankingSet_C(obj, b, a);
    return pc + 4;
}

extern "C" char* fn_80118AD4(char* pc) {
    fn_800817F0();
    fn_8007E2C0();
    return pc + 4;
}

void OBJ_HieSetFather_C(OBJ* obj, OBJ* father) {
    if (obj->hie == 0) obj->HieCreate(0, father, 0);
    else obj->HieSetFather(father);
}

extern "C" char* fn_80118B28(char* pc) {
    OBJ* obj = fn_800817F0();
    OBJ* father = fn_80090490();
    if (obj->hie == 0) obj->HieCreate(0, father, 0);
    else obj->HieSetFather(father);
    return pc + 4;
}

void OBJ_HieResetFather_C(OBJ* obj) {
    if (obj->hie != 0) obj->HieSetFather(0);
}

extern "C" char* fn_80118BA8(char* pc) {
    OBJ* obj = fn_800817F0();
    if (obj->hie != 0) obj->HieSetFather(0);
    return pc + 4;
}

OBJ* OBJ_HieGetFather_C(OBJ* obj) {
    if (obj->hie != 0) return obj->hie->f4;
    return 0;
}

extern "C" char* fn_80118C08(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434((long)OBJ_HieGetFather_C(obj));
    return pc + 4;
}

extern "C" OBJ* fn_80118C40(OBJ* obj) {
    if (obj->hie != 0) return obj->hie->f0;
    return 0;
}

extern "C" char* fn_80118C5C(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434((long)fn_80118C40(obj));
    return pc + 4;
}

extern "C" char* fn_80118C94(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(obj->f84 ? *obj->f84 : 0);
    return pc + 4;
}

extern "C" char* fn_80118CE0(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(obj->f60);
    return pc + 4;
}

long OBJ_KeyGet_C(OBJ* obj) { return obj->f60; }

extern "C" char* fn_80118D20(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(obj->f60);
    return pc + 4;
}

long OBJ_WorldKeyGet_C(OBJ* obj) { return fn_80113AA4(obj); }

extern "C" char* fn_80118D5C(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(OBJ_WorldKeyGet_C(obj));
    return pc + 4;
}

float OBJ_Dist_C(OBJ* a, OBJ* b) {
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, OBJ_WorldPos(a), OBJ_WorldPos(b));
    return PSVECMag(&d);
}

extern "C" char* fn_80118DF8(char* pc) {
    OBJ* a = fn_800817F0();
    OBJ* b = fn_80090490();
    fn_8007F298(OBJ_Dist_C(a, b));
    return pc + 4;
}

float OBJ_SqrDist_C(OBJ* a, OBJ* b) {
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, OBJ_WorldPos(a), OBJ_WorldPos(b));
    return fn_8001B77C(&d);
}

extern "C" char* fn_80118ED0(char* pc) {
    OBJ* a = fn_800817F0();
    OBJ* b = fn_80090490();
    MTH_tt_Vector3* pa = OBJ_WorldPos(a);
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, pa, OBJ_WorldPos(b));
    fn_8007F298(fn_8001B77C(&d));
    return pc + 4;
}

float OBJ_SqrHorzDist_C(OBJ* a, OBJ* b);

// The target calls OBJ_SqrHorzDist_C out of line: it is defined after its caller (see the guide, pitfalls).
extern "C" char* fn_80118FC0(char* pc) {
    OBJ* a = fn_800817F0();
    OBJ* b = fn_80090490();
    fn_8007F298(OBJ_SqrHorzDist_C(a, b));
    return pc + 4;
}

float OBJ_SqrHorzDist_C(OBJ* a, OBJ* b) {
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, OBJ_WorldPos(a), OBJ_WorldPos(b));
    d.z = 0.0f;
    return fn_8001B77C(&d);
}

// Vector copy through f1/f0 like the original (paired-single copy; plain C: *d = *s).
#define OBJ_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b, _a; asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }

// Orientation from a direction v and a blend s (1 = keep the current frame, 0 = orthogonalise fully): builds an
// orthonormal 3x3 basis (columns) with Gram-Schmidt against the inverse-transformed direction, then sets the object's
// rotation and keeps its translation (saved from the link's matrix before SetMatrix).
extern "C" void fn_80119008(OBJ* obj, MTH_tt_Vector3* v, float s) {
    MTH_tt_Vector3 t, n, e, savedPos;
    float dd;
    long hasLink = obj->link != 0;
    if (hasLink) OBJ_VecCopy(&savedPos, &obj->link->mat->pos);
    fn_80033584(&n, v);
    MTH_tt_TrMatrix m;
    MTH_tt_TrMatrix* w = fn_8006D108(obj, 1, 1);
    if (&m != w) memcpy(&m, w, 0x90);
    m.flags &= 0xFFFFFFFE;
    fn_80036CC0(&m.m0, &m.m1);
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, &m);
    MTH_Matrix44Vec3Transform(&t, &inv.m1, &n);
    MTH_tt_Matrix44 basis;
    MTH_Matrix44SetIdentity(&basis);

    fn_80017540(&e, 1.0f, 0.0f, 0.0f);
    dd = MTH_f32_Vec3DotProduct(&t, &t);
    {
        float q = MTH_f32_Vec3DotProduct(&e, &t) / dd;
        MTH_Vec3AddScaleEqual(&e, &t, q * (s - 1.0f));
    }
    basis.m[0][0] = e.x;
    basis.m[1][0] = e.y;
    basis.m[2][0] = e.z;

    fn_80017540(&e, 0.0f, 1.0f, 0.0f);
    dd = MTH_f32_Vec3DotProduct(&t, &t);
    {
        float q = MTH_f32_Vec3DotProduct(&e, &t) / dd;
        MTH_Vec3AddScaleEqual(&e, &t, q * (s - 1.0f));
    }
    basis.m[0][1] = e.x;
    basis.m[1][1] = e.y;
    basis.m[2][1] = e.z;

    fn_80017540(&e, 0.0f, 0.0f, 1.0f);
    dd = MTH_f32_Vec3DotProduct(&t, &t);
    {
        float q = MTH_f32_Vec3DotProduct(&e, &t) / dd;
        MTH_Vec3AddScaleEqual(&e, &t, q * (s - 1.0f));
    }
    basis.m[0][2] = e.x;
    basis.m[1][2] = e.y;
    basis.m[2][2] = e.z;

    MTH_tt_TrMatrix nm;
    fn_80085184(&nm);
    if (fn_80016250(basis.m[0][0] - 1.0f) < 0.0001f &&
        fn_80016250(basis.m[1][1] - 1.0f) < 0.0001f &&
        fn_80016250(basis.m[2][2] - 1.0f) < 0.0001f &&
        fn_80016250(basis.m[0][1]) < 0.0001f &&
        fn_80016250(basis.m[0][2]) < 0.0001f &&
        fn_80016250(basis.m[1][0]) < 0.0001f &&
        fn_80016250(basis.m[1][2]) < 0.0001f &&
        fn_80016250(basis.m[2][0]) < 0.0001f &&
        fn_80016250(basis.m[2][1]) < 0.0001f) {
        fn_80036CC0(&nm.m0, &nm.m1);
        nm.flags &= 0xFFFFFFFE;
    } else {
        MTH_Matrix44Mul33(&nm.m0, &basis, &nm.m1);
        nm.flags |= 1;
    }
    MTH_tt_TrMatrix out;
    MTH_TrMatrixMul(&out, &nm, &m);
    obj->SetMatrix(&out, 1, 1);
    if (hasLink) OBJ_VecCopy(&obj->link->mat->pos, &savedPos);
}

extern "C" char* fn_80119380(char* pc) {
    OBJ* obj = fn_800817F0();
    float s = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    fn_80119008(obj, v, s);
    return pc + 4;
}
