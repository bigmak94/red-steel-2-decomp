// Script API: OBJ rotation / matrix natives, OBJ custom-bit and sector natives (0x80119E08-0x8011A82C).
#include "LyN/lyn.h"

// Vector copy through f1/f0 (the target loads the first pair into f1 for both copies in this function).
#define OBJ_M_VecCopyF1(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); asm { psq_l f1, 0(_s), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f1, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0 } }

struct MTH_tt_TrMatrix {                          // world matrix block (0x90 bytes), see OBJ_801193D8.cpp
    char pad0[0x80];
    MTH_tt_Vector3 pos;                           // 0x80 translation
    unsigned long flags;                          // 0x8C
};

struct OBJ_Link {                                 // holder at OBJ+0x8
    char pad0[8];
    unsigned long flags;                          // 0x08
    MTH_tt_TrMatrix* mat;                         // 0x0C
};

struct OBJ_Sub {                                  // record at OBJ+0x84
    char pad0[4];
    unsigned long f4;                             // 0x04 flags
};

struct OBJ {
    char pad0[8];
    OBJ_Link* link;                               // 0x08
    char pad1[8];
    unsigned long f14;                            // 0x14 state flags
    unsigned long f18;                            // 0x18
    char pad2[8];
    unsigned long custom;                         // 0x24 custom bits (OBJ_CustomBits*)
    char pad3[0x3C];
    unsigned short s64[16];                       // 0x64 sector list (OBJ_SectoGet_C)
    OBJ_Sub* sub84;                               // 0x84
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
    void SetMatrixTranslation(const MTH_tt_Vector3* v, unsigned long a, unsigned long b);
};

extern "C" OBJ* fn_800817F0();                    // pop OBJ* (script object argument)
extern "C" OBJ* fn_80090490();                    // pop OBJ* (second object)
extern "C" long fn_8007E2C0();                    // pop long
extern "C" float fn_8007F238();                   // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();         // pop vector*
extern "C" void fn_8008059C(MTH_tt_Vector3* v);   // pop vector value from the temp stack
extern "C" void fn_8007E434(long v);              // push long
extern "C" MTH_tt_TrMatrix* fn_8006D108(OBJ* obj, long, long);   // world matrix of an object
extern "C" void fn_8010FF28(OBJ* obj, const MTH_tt_Matrix44* m, unsigned long a, unsigned long b);
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);     // normalise
extern "C" void fn_80010CE0(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // dst = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src, float s);               // dst = src * s
extern "C" float fn_800D65D8(float x);            // reciprocal (fres), 0 for 0
extern "C" void fn_80038654(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" double fn_802B8444(double x);          // asin (tail-jumps to fn_802B4174)
extern "C" float fn_8003834C(float x);            // sin (odd)
extern "C" void fn_80085184(MTH_tt_TrMatrix* m);  // init a TrMatrix (memset 0x90 + unit diagonals)
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44MakeRotUsingX(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44MakeRotUsingZ(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* t, const MTH_tt_Matrix44* m);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
void MTH_TrMatrixOrthonormalize(MTH_tt_TrMatrix* t);
void OBJ_RotateAroundLocalAxis_C(OBJ* obj, MTH_tt_Vector3* axis, float angle);
void OBJ_CustomBitsSet_C(OBJ* obj, long set, long clear);
long OBJ_CustomBitsGet_C(OBJ* obj);
long OBJ_CustomBitsTest_C(OBJ* obj, long mask);
unsigned short OBJ_SectoGet_C(OBJ* obj, long idx);
extern "C" void fn_8011A5F8(OBJ* obj, unsigned long set, unsigned long clear);

extern "C" char* fn_80119E08(char* pc) {
    OBJ* obj = fn_800817F0();
    float angle = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    OBJ_RotateAroundLocalAxis_C(obj, v, angle);
    return pc + 4;
}

// Rotate the vector b - a (negated when neg) into a 4x4 by the axis selector, apply it to a, then restore a's
// saved translation (link->mat->pos) when the object has a link.
// NONMATCHING: 99.8% z negation loads into f2 (target f0)
extern "C" void fn_80119E60(OBJ* a, OBJ* b, long axis, long neg, MTH_tt_Vector3* v) {
    MTH_tt_Vector3 saved;
    unsigned long has = a->link != 0;
    if (has) OBJ_M_VecCopyF1(&saved, &a->link->mat->pos);
    fn_8006D108(a, 1, 1);
    MTH_tt_Vector3* pa = &fn_8006D108(a, 1, 1)->pos;
    MTH_tt_Vector3* pb = &fn_8006D108(b, 1, 1)->pos;
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, pb, pa);
    if (neg) {
        register MTH_tt_Vector3* _p = &d;
        asm { psq_l f1, 0(_p), 0, 0; ps_neg f1, f1; psq_st f1, 0(_p), 0, 0 }
        d.z = -d.z;
    }
    MTH_tt_Matrix44 m;
    switch (axis) {
    case 0:
        MTH_Matrix44MakeRotUsingX(&m, &d, v);
        break;
    case 1:
        fn_80038654(&m, &d, v);
        break;
    case 2:
        MTH_Matrix44MakeRotUsingZ(&m, &d, v);
        break;
    }
    fn_8010FF28(a, &m, 1, 1);
    if (has) OBJ_M_VecCopyF1(&a->link->mat->pos, &saved);
}

extern "C" char* fn_80119FC0(char* pc) {
    OBJ* a = fn_800817F0();
    long p2;
    long p1;
    MTH_tt_Vector3* v;
    v = fn_8007E678();
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    OBJ* b = fn_80090490();
    fn_80119E60(a, b, p2, p1, v);
    return pc + 4;
}

extern "C" char* fn_8011A028(char* pc) {
    OBJ* a = fn_800817F0();
    OBJ* b = fn_80090490();
    MTH_tt_Vector3* p = &fn_8006D108(b, 1, 1)->pos;
    a->SetMatrixTranslation(p, 1, 1);
    return pc + 4;
}

void OBJ_RejoinAndOrient_C(OBJ* a, OBJ* b) {
    a->SetMatrix(fn_8006D108(b, 1, 1), 1, 1);
}

extern "C" char* fn_8011A0CC(char* pc) {
    OBJ* a = fn_800817F0();
    OBJ* b = fn_80090490();
    a->SetMatrix(fn_8006D108(b, 1, 1), 1, 1);
    return pc + 4;
}

// cos polynomial in y^2 (cos series to y^10, last coefficients fitted), used by fn_8011A124.
#define FN_8011A124_COSPOLY(y2) ((((((-0.0000002605f) * (y2) + 0.0000247609f) * (y2) - 0.0013888397f) * (y2) + 0.04166664f) * (y2) - 0.5f) * (y2) + 1.0f)

// Slerp-like object rotation: the rotation of angle asin(|n2 x n1|) * t (or the full angle when t >= 0.98) about
// the axis n2 x n1 of the normalised vectors a and b, applied to obj's world matrix, then orthonormalised.
// NONMATCHING: 58.2% the cross product and normalisation are scalar float here (target uses paired-single ps_* ops);
// the branch structure and the matrix element formulas match the asm (logic verified block by block); the
// remaining diff is register/stack layout and the paired-single cross product
extern "C" void fn_8011A124(OBJ* obj, float t, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_tt_Vector3 n1, n2;
    fn_80033584(&n1, a);
    fn_80033584(&n2, b);
    float c = MTH_f32_Vec3DotProduct(&n1, &n2);
    MTH_tt_Vector3 axis;
    axis.x = n2.y * n1.z - n2.z * n1.y;
    axis.y = n2.z * n1.x - n2.x * n1.z;
    axis.z = n2.x * n1.y - n2.y * n1.x;
    float s = PSVECMag(&axis);
    if (s < 0.0000001f) return;
    if (s > 1.0f) s = 1.0f;
    if (t < 0.98f) {
        float th = (float)fn_802B8444((double)s) * t;
        fn_80015FD4(&axis, &axis, fn_800D65D8(s));
        float sn = (th < 0.0f) ? -fn_8003834C(-th) : fn_8003834C(th);
        float x = th < 0.0f ? -th : th;
        if (x <= 1.5707964f) {
            c = FN_8011A124_COSPOLY(x * x);
        } else if (x <= 3.1415927f) {
            float y = 1.5707964f - (x - 1.5707964f);
            c = -FN_8011A124_COSPOLY(y * y);
        } else if (x < 4.712389f) {
            float y = x - 3.1415927f;
            c = -FN_8011A124_COSPOLY(y * y);
        } else {
            float y = 1.5707964f - (x - 4.712389f);
            c = FN_8011A124_COSPOLY(y * y);
        }
        s = sn;
        fn_80015FD4(&axis, &axis, s);
    }
    MTH_tt_Vector3 k;
    fn_80015FD4(&k, &axis, fn_800D65D8(s));
    MTH_tt_Vector3 v8;
    fn_80015FD4(&v8, &k, 1.0f - c);
    float kx = k.x, ky = k.y, kz = k.z;
    MTH_tt_Matrix44 r;
    float xky = v8.x * ky;                        // shared products (not fused into the sums)
    float zkx = v8.z * kx;
    float ykz = v8.y * kz;
    r.m[0][0] = v8.x * kx + c;
    r.m[0][1] = xky - axis.z;
    r.m[0][2] = zkx + axis.y;
    r.m[1][0] = xky + axis.z;
    r.m[1][1] = v8.y * ky + c;
    r.m[1][2] = ykz - axis.x;
    r.m[2][0] = zkx - axis.y;
    r.m[2][1] = ykz + axis.x;
    r.m[2][2] = v8.z * kz + c;
    MTH_tt_TrMatrix tm;
    fn_80085184(&tm);
    MTH_TrMatrixSetRotation(&tm, &r);
    MTH_tt_TrMatrix out;
    MTH_TrMatrixMul(&out, &tm, fn_8006D108(obj, 1, 1));
    MTH_TrMatrixOrthonormalize(&out);
    obj->SetMatrix(&out, 1, 1);
}

extern "C" char* fn_8011A47C(char* pc) {
    OBJ* obj = fn_800817F0();
    float t = fn_8007F238();
    MTH_tt_Vector3 v14, v8;
    fn_8008059C(&v8);
    fn_8008059C(&v14);
    fn_8011A124(obj, t, &v14, &v8);
    return pc + 4;
}

extern "C" char* fn_8011A4E4(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v14, v8;
    fn_8008059C(&v8);
    fn_8008059C(&v14);
    fn_8011A124(obj, 1.0f, &v14, &v8);
    return pc + 4;
}

// NONMATCHING: 98.3% the or result takes r6 (target r4)
void OBJ_CustomBitsSet_C(OBJ* obj, long set, long clear) {
    unsigned long o = obj->custom;
    o = o | set;
    obj->custom = o & ~clear;
}

extern "C" char* fn_8011A55C(char* pc) {
    OBJ* obj = fn_800817F0();
    long clear = fn_8007E2C0();
    long set = fn_8007E2C0();
    obj->custom |= set;
    obj->custom &= ~clear;
    return pc + 4;
}

long OBJ_CustomBitsGet_C(OBJ* obj) {
    return obj->custom;
}

extern "C" char* fn_8011A5C0(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(OBJ_CustomBitsGet_C(obj));
    return pc + 4;
}

// Sets/clears bits in the sub-record at OBJ+0x84 (no-op when the record is absent).
// NONMATCHING: 81.7% ~clear is folded into andc (target keeps a separate nor)
extern "C" void fn_8011A5F8(OBJ* obj, unsigned long set, unsigned long clear) {
    OBJ_Sub* s = obj->sub84;
    if (!s) return;
    unsigned long nc = ~clear;
    s->f4 = s->f4 | set;
    OBJ_Sub* t = obj->sub84;
    t->f4 = t->f4 & nc;
}

extern "C" char* fn_8011A628(char* pc) {
    long clear;
    OBJ* obj = fn_800817F0();
    clear = fn_8007E2C0();
    long set = fn_8007E2C0();
    fn_8011A5F8(obj, set, clear);
    return pc + 4;
}

extern "C" char* fn_8011A678(char* pc) {
    OBJ* obj = fn_800817F0();
    OBJ_Sub* s = obj->sub84;
    fn_8007E434(s ? s->f4 : 0);
    return pc + 4;
}

extern "C" char* fn_8011A6D8(char* pc) {
    OBJ* obj = fn_800817F0();
    long mask = fn_8007E2C0();
    fn_8007E434(OBJ_CustomBitsTest_C(obj, mask));
    return pc + 4;
}

// Defined after its caller (fn_8011A6D8 calls it out of line; as a straight-line function it would be inlined).
long OBJ_CustomBitsTest_C(OBJ* obj, long mask) {
    return (obj->custom & mask) != 0;
}

extern "C" char* fn_8011A720(char* pc) {
    OBJ* obj = fn_800817F0();
    long v = fn_8007E2C0();
    obj->custom ^= v;
    return pc + 4;
}

extern "C" char* fn_8011A764(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(obj->f18);
    return pc + 4;
}

extern "C" char* fn_8011A79C(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(obj->f14);
    return pc + 4;
}

unsigned short OBJ_SectoGet_C(OBJ* obj, long idx) {
    return obj->s64[idx];
}

extern "C" char* fn_8011A7E4(char* pc) {
    OBJ* obj = fn_800817F0();
    long idx = fn_8007E2C0();
    fn_8007E434(OBJ_SectoGet_C(obj, idx));
    return pc + 4;
}

extern "C" char* fn_8011A82C(char* pc) {
    fn_800817F0();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}
