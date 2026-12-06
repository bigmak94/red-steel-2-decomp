// MTH 4x4 / 3x3 matrix helpers (main.dol 0x80037498-0x800387A8, part of a larger TU): comparison, products,
// transposes, inverse and axis rotations. Matrices are row-major: m[i][j] at 0x10*i + 4*j.
#include "LyN/lyn.h"

extern "C" float fn_80016250(float f);                                   // fabsf
extern "C" void fn_80037CE0(float x, float* s, float* c);                // sin/cos of x in [0, 2pi) (see below)
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);   // normalize
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void CosSin(float a, float* c, float* s);
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
bool MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);

// Compares the first 3x3 block (and optionally row 3 / column 3) with a tolerance.
// NONMATCHING: 79.3% branch layout of the nine-entry compare chain and register order differ (logic verified)
bool MTH_b_Matrix44EqualEpsilon(const MTH_tt_Matrix44* a,
                                                                              const MTH_tt_Matrix44* b,
                                                                              float eps, unsigned long row3,
                                                                              unsigned long col3) {
    if (!(fn_80016250(a->m[0][0] - b->m[0][0]) < eps)) return false;
    if (!(fn_80016250(a->m[0][1] - b->m[0][1]) < eps)) return false;
    if (!(fn_80016250(a->m[0][2] - b->m[0][2]) < eps)) return false;
    if (!(fn_80016250(a->m[1][0] - b->m[1][0]) < eps)) return false;
    if (!(fn_80016250(a->m[1][1] - b->m[1][1]) < eps)) return false;
    if (!(fn_80016250(a->m[1][2] - b->m[1][2]) < eps)) return false;
    if (!(fn_80016250(a->m[2][0] - b->m[2][0]) < eps)) return false;
    if (!(fn_80016250(a->m[2][1] - b->m[2][1]) < eps)) return false;
    if (!(fn_80016250(a->m[2][2] - b->m[2][2]) < eps)) return false;
    if (row3) {
        if (!(fn_80016250(a->m[3][0] - b->m[3][0]) < eps)) return false;
        if (!(fn_80016250(a->m[3][1] - b->m[3][1]) < eps)) return false;
        if (!(fn_80016250(a->m[3][2] - b->m[3][2]) < eps)) return false;
    }
    if (col3) {
        if (!(fn_80016250(a->m[0][3] - b->m[0][3]) < eps)) return false;
        if (!(fn_80016250(a->m[1][3] - b->m[1][3]) < eps)) return false;
        if (!(fn_80016250(a->m[2][3] - b->m[2][3]) < eps)) return false;
    }
    return true;
}

// out = a * transpose(b), 3x3 block only: out[i][j] = dot(row i of a, row j of b)
void MTH_Matrix44MulTransp33(
    MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    out->m[0][0] = a->m[0][0] * b->m[0][0] + a->m[0][1] * b->m[0][1] + a->m[0][2] * b->m[0][2];
    out->m[0][1] = a->m[0][0] * b->m[1][0] + a->m[0][1] * b->m[1][1] + a->m[0][2] * b->m[1][2];
    out->m[0][2] = a->m[0][0] * b->m[2][0] + a->m[0][1] * b->m[2][1] + a->m[0][2] * b->m[2][2];
    out->m[1][0] = a->m[1][0] * b->m[0][0] + a->m[1][1] * b->m[0][1] + a->m[1][2] * b->m[0][2];
    out->m[1][1] = a->m[1][0] * b->m[1][0] + a->m[1][1] * b->m[1][1] + a->m[1][2] * b->m[1][2];
    out->m[1][2] = a->m[1][0] * b->m[2][0] + a->m[1][1] * b->m[2][1] + a->m[1][2] * b->m[2][2];
    out->m[2][0] = a->m[2][0] * b->m[0][0] + a->m[2][1] * b->m[0][1] + a->m[2][2] * b->m[0][2];
    out->m[2][1] = a->m[2][0] * b->m[1][0] + a->m[2][1] * b->m[1][1] + a->m[2][2] * b->m[1][2];
    out->m[2][2] = a->m[2][0] * b->m[2][0] + a->m[2][1] * b->m[2][1] + a->m[2][2] * b->m[2][2];
}

// out = inverse of the 3x3 block of m (identity when the determinant is 0). Writes the 3x3 block only.
// NONMATCHING: 74.6% logic verified (cofactors, det, 1/det scaling); load order and register allocation differ
void MTH_Matrix44Invert33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in) {
    float m00 = in->m[0][0], m01 = in->m[0][1], m02 = in->m[0][2];
    float m10 = in->m[1][0], m11 = in->m[1][1], m12 = in->m[1][2];
    float m20 = in->m[2][0], m21 = in->m[2][1], m22 = in->m[2][2];
    float c00 = m11 * m22 - m21 * m12;
    float c01 = m12 * m20 - m10 * m22;
    float c02 = m10 * m21 - m11 * m20;
    float det = m00 * c00 + m01 * c01;
    det = m02 * c02 + det;
    if (det == 0.0f) {
        MTH_Matrix44SetIdentity(out);
        return;
    }
    float c10 = m02 * m21 - m01 * m22;
    float c11 = m00 * m22 - m02 * m20;
    float c12 = m01 * m20 - m00 * m21;
    float c20 = m01 * m12 - m02 * m11;
    float c21 = m02 * m10 - m00 * m12;
    float c22 = m00 * m11 - m01 * m10;
    float r = 1.0f / det;
    out->m[0][0] = r * c00;
    out->m[0][1] = r * c10;
    out->m[0][2] = r * c20;
    out->m[1][0] = r * c01;
    out->m[1][1] = r * c11;
    out->m[1][2] = r * c21;
    out->m[2][0] = r * c02;
    out->m[2][1] = r * c12;
    out->m[2][2] = r * c22;
}

// NONMATCHING: 6.2% target stores identity with paired-single psq_st; values verified
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m) {
    m->m[0][0] = 1.0f; m->m[0][1] = 0.0f; m->m[0][2] = 0.0f; m->m[0][3] = 0.0f;
    m->m[1][0] = 0.0f; m->m[1][1] = 1.0f; m->m[1][2] = 0.0f; m->m[1][3] = 0.0f;
    m->m[2][0] = 0.0f; m->m[2][1] = 0.0f; m->m[2][2] = 1.0f; m->m[2][3] = 0.0f;
    m->m[3][0] = 0.0f; m->m[3][1] = 0.0f; m->m[3][2] = 0.0f; m->m[3][3] = 1.0f;
}

// out = transpose of the 3x3 block of in
// NONMATCHING: 41.4% target uses paired-single merges for the transpose; logic verified (out = transpose of the 3x3 block)
void MTH_Matrix44Transp33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in) {
    float a00 = in->m[0][0], a01 = in->m[0][1], a02 = in->m[0][2];
    float a10 = in->m[1][0], a11 = in->m[1][1], a12 = in->m[1][2];
    float a20 = in->m[2][0], a21 = in->m[2][1], a22 = in->m[2][2];
    out->m[0][0] = a00; out->m[0][1] = a10; out->m[0][2] = a20;
    out->m[1][0] = a01; out->m[1][1] = a11; out->m[1][2] = a21;
    out->m[2][0] = a02; out->m[2][1] = a12; out->m[2][2] = a22;
}

// out = a * b (full 4x4)
// NONMATCHING: 18.2% target is hand-written paired-single (ps_muls0/ps_madds1 row sums); C form has the same sums
void MTH_Matrix44RealMul(
    MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            out->m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j] +
                           a->m[i][3] * b->m[3][j];
        }
    }
}

// out = a * b on the 3x3 block only
// NONMATCHING: 25.9% target is hand-written paired-single (ps_mul/ps_sum); C form has the same sums
void MTH_Matrix44Mul33(
    MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            out->m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j];
        }
    }
}

// Rotation helpers. Pattern A: p' = p*c - q*s, q' = p*s + q*c. Pattern B: p' = p*c + q*s, q' = q*c - p*s.
static inline void MTH_Rot2A(float* p, float* q, float c, float s) {
    float P = *p, Q = *q;
    *p = P * c - Q * s;
    *q = P * s + Q * c;
}

static inline void MTH_Rot2B(float* p, float* q, float c, float s) {
    float P = *p, Q = *q;
    *p = P * c + Q * s;
    *q = Q * c - P * s;
}

// Rotation about the global X axis: mixes columns 1 and 2 of every row.
// NONMATCHING: 36.9% unrolled rows, logic verified (Rot2A on columns 1/2 with c = first CosSin output); fmuls/fmadds order differs
void MTH_Matrix44RotateAroundGlobalXAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    CosSin(angle, &c, &s);
    MTH_Rot2A(&m->m[0][1], &m->m[0][2], c, s);
    MTH_Rot2A(&m->m[1][1], &m->m[1][2], c, s);
    MTH_Rot2A(&m->m[2][1], &m->m[2][2], c, s);
}

// Cos and sin of a (any sign): cos stored through the first pointer, sin through the second.
// NONMATCHING: 0.0% target calls fn_80037CE0 for a pair in f1 and clamps each lane with ps_sel; C version has the same clamps through pointers (logic verified against the asm)
void CosSin(float a, float* c, float* s) {
    float fs, fc;
    if (a >= 0.0f) {
        fn_80037CE0(a, &fs, &fc);
        float t = (fs + 1.0f) >= 0.0f ? fs : -1.0f;
        float u = t - 1.0f;
        *s = (u >= 0.0f) ? 1.0f : t;
        t = (fc + 1.0f) >= 0.0f ? fc : -1.0f;
        u = t - 1.0f;
        *c = (u >= 0.0f) ? 1.0f : t;
    } else {
        fn_80037CE0(-a, &fs, &fc);
        float t = (fs + 1.0f) >= 0.0f ? fs : -1.0f;
        float u = t - 1.0f;
        *s = -((u >= 0.0f) ? 1.0f : t);
        t = (fc + 1.0f) >= 0.0f ? fc : -1.0f;
        u = t - 1.0f;
        *c = (u >= 0.0f) ? 1.0f : t;
    }
}

// sin and cos of x in [0, 2pi) with the reduction to [0, pi/2] (the original returns the pair in f1,
// here through the out pointers).
// NONMATCHING: 3.7% target is paired-single polynomial returning the (sin, cos) pair in f1; C returns through pointers (ABI differs); logic verified
void fn_80037CE0(float x, float* s, float* c) {
    const float pi = 3.14159274f, halfPi = 1.57079637f, threeHalfPi = 4.71238899f;
    float y, ms, mc;
    if (x > pi) {
        if (x > threeHalfPi) {
            y = halfPi - (x - threeHalfPi);
            ms = -1.0f;
            mc = 1.0f;
        } else {
            y = x - pi;
            ms = -1.0f;
            mc = -1.0f;
        }
    } else if (x > halfPi) {
        y = halfPi - (x - halfPi);
        ms = 1.0f;
        mc = -1.0f;
    } else {
        y = x;
        ms = 1.0f;
        mc = 1.0f;
    }
    float x2 = y * y;
    float ps = -2.3900000201138027e-08f;
    float pc = -2.605000020139414e-07f;
    ps = ps * x2 + 2.7526000394573202e-06f;
    pc = pc * x2 + 2.476090048730839e-05f;
    ps = ps * x2 - 0.00019840900495182723f;
    pc = pc * x2 - 0.001388839678838849f;
    ps = ps * x2 + 0.008333331905305386f;
    pc = pc * x2 + 0.04166664183139801f;
    ps = ps * x2 - 0.1666666716337204f;
    pc = pc * x2 - 0.5f;
    ps = ps * x2 + 1.0f;
    pc = pc * x2 + 1.0f;
    *s = (ps * y) * ms;
    *c = pc * mc;
}

// Rotation about the global Y axis: mixes columns 0 and 2 of every row.
// NONMATCHING: 36.9% unrolled rows, logic verified (Rot2B on columns 0/2); fmuls/fmadds order differs
void MTH_Matrix44RotateAroundGlobalYAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    CosSin(angle, &c, &s);
    MTH_Rot2B(&m->m[0][0], &m->m[0][2], c, s);
    MTH_Rot2B(&m->m[1][0], &m->m[1][2], c, s);
    MTH_Rot2B(&m->m[2][0], &m->m[2][2], c, s);
}

// Rotation about the global Z axis: mixes columns 0 and 1 of every row.
// NONMATCHING: 36.9% unrolled rows, logic verified (Rot2A on columns 0/1); fmuls/fmadds order differs
void MTH_Matrix44RotateAroundGlobalZAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    CosSin(angle, &c, &s);
    MTH_Rot2A(&m->m[0][0], &m->m[0][1], c, s);
    MTH_Rot2A(&m->m[1][0], &m->m[1][1], c, s);
    MTH_Rot2A(&m->m[2][0], &m->m[2][1], c, s);
}

// Rotation about the local X axis: mixes rows 1 and 2 of every column.
// NONMATCHING: 36.9% unrolled columns, logic verified (Rot2B on rows 1/2); fmuls/fmadds order differs
void MTH_Matrix44RotateAroundLocalXAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    CosSin(angle, &c, &s);
    MTH_Rot2B(&m->m[1][0], &m->m[2][0], c, s);
    MTH_Rot2B(&m->m[1][1], &m->m[2][1], c, s);
    MTH_Rot2B(&m->m[1][2], &m->m[2][2], c, s);
}

// Rotation about the local Y axis: mixes rows 0 and 2 of every column.
// NONMATCHING: 36.9% unrolled columns, logic verified (Rot2A on rows 0/2); fmuls/fmadds order differs
void MTH_Matrix44RotateAroundLocalYAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    CosSin(angle, &c, &s);
    MTH_Rot2A(&m->m[0][0], &m->m[2][0], c, s);
    MTH_Rot2A(&m->m[0][1], &m->m[2][1], c, s);
    MTH_Rot2A(&m->m[0][2], &m->m[2][2], c, s);
}

// Rotation about the local Z axis: mixes rows 0 and 1 of every column.
// NONMATCHING: 36.9% unrolled columns, logic verified (Rot2B on rows 0/1); fmuls/fmadds order differs
void MTH_Matrix44RotateAroundLocalZAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    CosSin(angle, &c, &s);
    MTH_Rot2B(&m->m[0][0], &m->m[1][0], c, s);
    MTH_Rot2B(&m->m[0][1], &m->m[1][1], c, s);
    MTH_Rot2B(&m->m[0][2], &m->m[1][2], c, s);
}

// sin(x) for any x in [-inf, 2pi): reduced to [0, pi/2] with the sign of the quadrant (same branches as
// the original). Horner in y^2 with the sin coefficients, then y * P(y^2).
// NONMATCHING: 19.1% sin reduction and Horner coefficients verified against the asm; branch layout and constant loads differ
extern "C" float fn_8003834C(float x) {
    const float pi = 3.14159274f, halfPi = 1.57079637f, threeHalfPi = 4.71238899f;
    float y;
    bool neg = false;
    if (x > pi) {
        if (x >= threeHalfPi) {
            y = halfPi - (x - threeHalfPi);
        } else {
            y = x - pi;
        }
        neg = true;
    } else if (x > halfPi) {
        y = halfPi - (x - halfPi);
    } else {
        y = x;
    }
    float y2 = y * y;
    float p = -2.3900000201138027e-08f;
    p = p * y2 + 2.7526000394573202e-06f;
    p = p * y2 - 0.00019840900495182723f;
    p = p * y2 + 0.008333331905305386f;
    p = p * y2 - 0.1666666716337204f;
    p = p * y2 + 1.0f;
    float r = p * y;
    if (neg) r = -r;
    return r;
}

// sin(x) for any x: odd extension of fn_8003834C.
extern "C" float fn_80038310(float x) {
    if (x < 0.0f) {
        return -fn_8003834C(-x);
    }
    return fn_8003834C(x);
}

// cos(x): even, reduced to [0, pi/2]. Returned as double (the caller converts with frsp).
// NONMATCHING: 19.8% cos reduction and coefficients verified against the asm; branch layout and constant loads differ
extern "C" double fn_80038438(float x) {
    const float pi = 3.14159274f, halfPi = 1.57079637f, threeHalfPi = 4.71238899f;
    if (x < 0.0f) {
        x = -x;
    }
    float y;
    bool neg = false;
    if (x > pi) {
        if (x >= threeHalfPi) {
            y = halfPi - (x - threeHalfPi);
        } else {
            y = x - pi;
            neg = true;
        }
    } else if (x > halfPi) {
        y = halfPi - (x - halfPi);
        neg = true;
    } else {
        y = x;
    }
    float y2 = y * y;
    float p = -2.605000020139414e-07f;
    p = p * y2 + 2.476090048730839e-05f;
    p = p * y2 - 0.001388839678838849f;
    p = p * y2 + 0.04166664183139801f;
    p = p * y2 - 0.5f;
    p = p * y2 + 1.0f;
    if (neg) p = -p;
    return p;
}

void MTH_Matrix44SetExtra(MTH_tt_Matrix44* m);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);

// Rotation matrix about the unit axis of v by angle: quaternion (v * sin(angle/2), cos(angle/2)), then
// the 3x3 block, the identity extras (MTH_Matrix44SetExtra) and a zeroed translation row.
// NONMATCHING: 48.2% quaternion-to-matrix verified line by line against the asm; instruction order differs
extern "C" void fn_800381D8(MTH_tt_Matrix44* m, const MTH_tt_Vector3* axis, float angle) {
    float s = fn_80038310(0.5f * angle);
    float x = axis->x * s;
    float y = axis->y * s;
    float z = axis->z * s;
    float w = (float)fn_80038438(0.5f * angle);
    float kx = 2.0f * x, ky = 2.0f * y, kz = 2.0f * z;
    float xx = x * kx, yy = y * ky, zz = z * kz;
    float xy = x * ky, xz = x * kz, yz = y * kz;
    float wx = w * kx, wy = w * ky, wz = w * kz;
    m->m[0][0] = 1.0f - (yy + zz);
    m->m[0][1] = xy + wz;
    m->m[0][2] = xz - wy;
    m->m[1][0] = xy - wz;
    m->m[1][1] = 1.0f - (xx + zz);
    m->m[1][2] = yz + wx;
    m->m[2][0] = xz + wy;
    m->m[2][1] = yz - wx;
    m->m[2][2] = 1.0f - (xx + yy);
    MTH_Matrix44SetExtra(m);
    fn_8001594C((MTH_tt_Vector3*)&m->m[3][0]);
}

// True when every component of v is within eps of zero.
// NONMATCHING: 73.5% compare chain verified; branch layout differs
bool MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps) {
    if (!(fn_80016250(v->x) <= eps)) return false;
    if (!(fn_80016250(v->y) <= eps)) return false;
    if (!(fn_80016250(v->z) <= eps)) return false;
    return true;
}

// Builds m whose row 0 follows a and row 2 follows b (frame: X = a, rows 0/1/2 with the cross products).
// NONMATCHING: 58.8% frame construction verified call by call against the asm; temporaries and call order differ
void MTH_Matrix44MakeRotUsingX(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Vector3* r0 = (MTH_tt_Vector3*)&m->m[0][0];
    MTH_tt_Vector3* r1 = (MTH_tt_Vector3*)&m->m[1][0];
    MTH_tt_Vector3* r2 = (MTH_tt_Vector3*)&m->m[2][0];
    fn_80033584(r0, a);
    fn_80033584(r2, b);
    MTH_Vec3CrossProduct(r1, r2, r0);
    if (MTH_b_Vec3NullEpsilon(r1, 0.0000001f)) {
        r2->y = r2->y + 1.0f;
        MTH_Vec3CrossProduct(r1, r2, r0);
    }
    fn_80033584(r1, r1);
    MTH_Vec3CrossProduct(r2, r0, r1);
}

// Same frame as MakeRotUsingX with the cross products in the Y order.
// NONMATCHING: 61.0% frame construction verified call by call against the asm; temporaries differ
extern "C" void fn_80038654(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Vector3* r0 = (MTH_tt_Vector3*)&m->m[0][0];
    MTH_tt_Vector3* r1 = (MTH_tt_Vector3*)&m->m[1][0];
    MTH_tt_Vector3* r2 = (MTH_tt_Vector3*)&m->m[2][0];
    fn_80033584(r1, a);
    fn_80033584(r2, b);
    MTH_Vec3CrossProduct(r0, r1, r2);
    if (MTH_b_Vec3NullEpsilon(r0, 0.0000001f)) {
        r2->y = r2->y + 1.0f;
        MTH_Vec3CrossProduct(r0, r1, r2);
    }
    fn_80033584(r0, r0);
    MTH_Vec3CrossProduct(r2, r0, r1);
}

// Same frame with the roles of a and b swapped and the null fix on component x of row 1.
// NONMATCHING: 62.2% frame construction verified call by call against the asm; temporaries differ
void MTH_Matrix44MakeRotUsingZ(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Vector3* r0 = (MTH_tt_Vector3*)&m->m[0][0];
    MTH_tt_Vector3* r1 = (MTH_tt_Vector3*)&m->m[1][0];
    MTH_tt_Vector3* r2 = (MTH_tt_Vector3*)&m->m[2][0];
    fn_80033584(r1, b);
    fn_80033584(r2, a);
    MTH_Vec3CrossProduct(r0, r1, r2);
    if (MTH_b_Vec3NullEpsilon(r0, 0.0000001f)) {
        r1->x = r1->x + 1.0f;
        MTH_Vec3CrossProduct(r0, r1, r2);
    }
    fn_80033584(r0, r0);
    MTH_Vec3CrossProduct(r1, r2, r0);
}

// Euler-angle rotation matrix from v (radians, x/y/z) in the order selected by 'order' (0..6, see the switch).
// The three helpers are the local-class functions Local$11679::ZYX/XZY/ZXY of MTH_80038BA8.cpp.
struct Local {
    static void ZXY(float, float, float, float, float, float, MTH_tt_Matrix44*);
    static void XZY(float, float, float, float, float, float, MTH_tt_Matrix44*);
    static void ZYX(float, float, float, float, float, float, MTH_tt_Matrix44*);
};

// NONMATCHING: 75.9% Euler matrix from m2c draft; case order and cos/sin selection verified against the asm; scheduling differs and the Local:: helper symbols are local-class names in MTH_80038BA8.cpp
void MTH_Matrix44MakeRotAngles(MTH_tt_Matrix44* m, const MTH_tt_Vector3* v, unsigned short order) {
    float cx, sx, cy, sy, cz, sz;
    if (fn_80016250(v->x) > 0.0000001f) {
        cx = fn_80038438(v->x);
        sx = fn_80038310(v->x);
    } else {
        cx = 1.0f;
        sx = 0.0f;
    }
    if (fn_80016250(v->y) > 0.0000001f) {
        cy = fn_80038438(v->y);
        sy = fn_80038310(v->y);
    } else {
        cy = 1.0f;
        sy = 0.0f;
    }
    if (fn_80016250(v->z) > 0.0000001f) {
        cz = fn_80038438(v->z);
        sz = fn_80038310(v->z);
    } else {
        cz = 1.0f;
        sz = 0.0f;
    }
    switch (order) {
    case 0:
        if (fn_80016250(v->y - 1.5707964f) < 0.001f) {
            Local::ZYX(cx, sx, cy, sy, cz, sz, m);
        } else if (fn_80016250(v->z - 1.5707964f) < 0.001f) {
            Local::XZY(cx, sx, cy, sy, cz, sz, m);
        } else {
            Local::ZXY(cx, sx, cy, sy, cz, sz, m);
        }
        break;
    case 1:
        Local::ZYX(cx, sx, cy, sy, cz, sz, m);
        break;
    case 2:
        Local::XZY(cx, sx, cy, sy, cz, sz, m);
        break;
    case 3:
        {
            float t = -sx * sy;
            float u = sx * cy;
            m->m[2][1] = -sx;
            m->m[0][1] = cx * sz;
            m->m[1][1] = cx * cz;
            m->m[0][0] = sz * t + cy * cz;
            m->m[1][0] = cz * t - cy * sz;
            m->m[2][0] = -cx * sy;
            m->m[2][2] = cx * cy;
            m->m[0][2] = sz * u + sy * cz;
            m->m[1][2] = cz * u - sy * sz;
        }
        break;
    case 4:
        {
            float t = -sx;
            m->m[0][0] = cy * cz;
            m->m[0][1] = cz * (t * sy) + cx * sz;
            m->m[0][2] = cz * (cx * sy) + sx * sz;
            m->m[1][0] = -cy * sz;
            m->m[2][0] = -sy;
            m->m[2][1] = t * cy;
            m->m[2][2] = cx * cy;
            m->m[1][1] = sz * (sx * sy) + cx * cz;
            m->m[1][2] = sz * (-cx * sy) + sx * cz;
        }
        break;
    case 5:
        m->m[0][1] = sz;
        m->m[0][0] = cy * cz;
        m->m[1][0] = cx * (-cy * sz) - sy * sx;
        m->m[1][2] = cx * (-sy * sz) + cy * sx;
        m->m[2][1] = -cz * sx;
        m->m[0][2] = sy * cz;
        m->m[1][1] = cx * cz;
        m->m[2][0] = sx * (cy * sz) - sy * cx;
        m->m[2][2] = sx * (sy * sz) + cy * cx;
        break;
    case 6:
        Local::ZXY(cx, sx, cy, sy, cz, sz, m);
        break;
    }
    MTH_Matrix44SetExtra(m);
}
