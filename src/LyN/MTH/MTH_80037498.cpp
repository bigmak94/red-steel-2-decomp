// MTH 4x4 / 3x3 matrix helpers (main.dol 0x80037498-0x80038BA8, part of the original MTH_matrix44_WII.cpp, which
// continues in MTH_80038BA8.cpp): comparison, products, transposes, inverse, axis rotations, sin/cos, axis-angle,
// look-at frames and Euler matrices. Matrices are row-major (row vectors): m[i][j] at 0x10*i + 4*j.
// Several routines are hand-written paired-single assembly in the original (asm functions below); their
// comments give the exact math for a portable C version.
#include "LyN/lyn.h"

extern "C" float fn_80016250(float f);                                   // fabsf
#ifndef RS2_NATIVE
extern "C" float fn_80037CE0(float x);   // (sin x, cos x) pair in f1 for x in [0, 2pi) (asm, see below)
#endif
#ifdef RS2_NATIVE
void fn_80037CE0(float x, float* s, float* c);   // a paired-single result has no portable C type: two pointers
#endif
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);   // normalize
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void CosSin(float a, float* c, float* s);
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
bool MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);

// Compares the first 3x3 block (and optionally row 3 / column 3) with a tolerance.
bool MTH_b_Matrix44EqualEpsilon(const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b, float eps,
                                unsigned long row3, unsigned long col3) {
    if (!(fn_80016250(a->m[0][0] - b->m[0][0]) < eps && fn_80016250(a->m[0][1] - b->m[0][1]) < eps &&
          fn_80016250(a->m[0][2] - b->m[0][2]) < eps && fn_80016250(a->m[1][0] - b->m[1][0]) < eps &&
          fn_80016250(a->m[1][1] - b->m[1][1]) < eps && fn_80016250(a->m[1][2] - b->m[1][2]) < eps &&
          fn_80016250(a->m[2][0] - b->m[2][0]) < eps && fn_80016250(a->m[2][1] - b->m[2][1]) < eps &&
          fn_80016250(a->m[2][2] - b->m[2][2]) < eps)) {
        return false;
    }
    if (row3) {
        if (!(fn_80016250(a->m[3][0] - b->m[3][0]) < eps && fn_80016250(a->m[3][1] - b->m[3][1]) < eps &&
              fn_80016250(a->m[3][2] - b->m[3][2]) < eps)) {
            return false;
        }
    }
    if (col3) {
        if (!(fn_80016250(a->m[0][3] - b->m[0][3]) < eps && fn_80016250(a->m[1][3] - b->m[1][3]) < eps &&
              fn_80016250(a->m[2][3] - b->m[2][3]) < eps)) {
            return false;
        }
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

// out = inverse of the 3x3 block of in (identity when the determinant is exactly 0). Writes the 3x3 block only.
// Cofactors written inline (the compiler shares them between the determinant and the stores); every input is
// read before the first store, so out == in works.
#define I(i, j) in->m[i][j]
void MTH_Matrix44Invert33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in) {
    float det = I(0, 0) * (I(1, 1) * I(2, 2) - I(2, 1) * I(1, 2)) +
                I(0, 1) * (I(1, 2) * I(2, 0) - I(1, 0) * I(2, 2)) +
                I(0, 2) * (I(1, 0) * I(2, 1) - I(1, 1) * I(2, 0));
    if (det == 0.0f) {
        MTH_Matrix44SetIdentity(out);
        return;
    }
    float r = 1.0f / det;
    out->m[0][0] = r * (I(1, 1) * I(2, 2) - I(2, 1) * I(1, 2));
    out->m[0][1] = r * (I(0, 2) * I(2, 1) - I(0, 1) * I(2, 2));
    out->m[0][2] = r * (I(0, 1) * I(1, 2) - I(0, 2) * I(1, 1));
    out->m[1][0] = r * (I(1, 2) * I(2, 0) - I(1, 0) * I(2, 2));
    out->m[1][1] = r * (I(0, 0) * I(2, 2) - I(0, 2) * I(2, 0));
    out->m[1][2] = r * (I(0, 2) * I(1, 0) - I(0, 0) * I(1, 2));
    out->m[2][0] = r * (I(1, 0) * I(2, 1) - I(1, 1) * I(2, 0));
    out->m[2][1] = r * (I(0, 1) * I(2, 0) - I(0, 0) * I(2, 1));
    out->m[2][2] = r * (I(0, 0) * I(1, 1) - I(0, 1) * I(1, 0));
}
#undef I

// m = identity. Paired-single stores of the (1,0) / (0,1) / (0,0) pairs.
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m) {
    register float* _m = (float*)m;
    register float w = 1.0f;
    register float z = 0.0f;
    register float zw;
    asm {
        psq_st z, 0x8(_m), 0, 0
        ps_merge00 zw, z, w
        ps_merge00 w, w, z
        psq_st z, 0x18(_m), 0, 0
        psq_st w, 0x0(_m), 0, 0
        psq_st zw, 0x10(_m), 0, 0
        psq_st z, 0x20(_m), 0, 0
        psq_st w, 0x28(_m), 0, 0
        psq_st z, 0x30(_m), 0, 0
        psq_st zw, 0x38(_m), 0, 0
    }
}

// Hand-written paired-single routine: out[i][j] = in[j][i] for the 3x3 block (row 3 / column 3 untouched).
// Convention-neutral (the translation row 3 is not touched: this inverts a pure rotation only). out may alias in.
#ifndef RS2_NATIVE
asm void MTH_Matrix44Transp33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in) {
    nofralloc
    psq_l f0, 0x0(r4), 0, 0
    psq_l f1, 0x10(r4), 0, 0
    psq_l f2, 0x8(r4), 0, 0
    ps_merge00 f4, f0, f1
    psq_l f3, 0x18(r4), 0, 0
    ps_merge11 f1, f0, f1
    psq_l f0, 0x20(r4), 0, 0
    psq_st f4, 0x0(r3), 0, 0
    ps_merge00 f4, f2, f3
    psq_st f1, 0x10(r3), 0, 0
    ps_merge11 f1, f0, f0
    psq_l f2, 0x28(r4), 0, 0
    psq_st f4, 0x20(r3), 0, 0
    stfs f0, 0x8(r3)
    stfs f1, 0x18(r3)
    stfs f2, 0x28(r3)
    blr
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions (random data, also
// with output = input): identical.
void MTH_Matrix44Transp33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in) {
    float t[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            t[i][j] = in->m[j][i];
        }
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            out->m[i][j] = t[i][j];
        }
    }
}
#endif

// Hand-written paired-single routine: out = a * b (full 4x4, row vectors):
//   out[i][j] = a[i][0]*b[0][j] + a[i][1]*b[1][j] + a[i][2]*b[2][j] + a[i][3]*b[3][j]
// Columns 0-1 of every row first, then columns 2-3. out may be a or b (every input is loaded before its overwrite).
// Convention: row vectors, translation in row 3, v * out = (v * a) * b: a is applied first, then b. All 16 entries
// take part (Mul33, Matrix33MulTr and Matrix43Mul ignore column 3): ComputeFrustum builds view * projection with it.
#ifndef RS2_NATIVE
asm void MTH_Matrix44RealMul(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    nofralloc
    psq_l f0, 0x0(r4), 0, 0
    psq_l f2, 0x0(r5), 0, 0
    ps_muls0 f6, f2, f0
    psq_l f3, 0x10(r5), 0, 0
    psq_l f4, 0x20(r5), 0, 0
    ps_madds1 f6, f3, f0, f6
    psq_l f1, 0x8(r4), 0, 0
    psq_l f5, 0x30(r5), 0, 0
    ps_madds0 f6, f4, f1, f6
    psq_l f0, 0x10(r4), 0, 0
    ps_madds1 f6, f5, f1, f6
    psq_l f1, 0x18(r4), 0, 0
    ps_muls0 f8, f2, f0
    ps_madds1 f8, f3, f0, f8
    psq_l f0, 0x20(r4), 0, 0
    ps_madds0 f8, f4, f1, f8
    ps_madds1 f8, f5, f1, f8
    psq_l f1, 0x28(r4), 0, 0
    ps_muls0 f10, f2, f0
    ps_madds1 f10, f3, f0, f10
    psq_l f0, 0x30(r4), 0, 0
    ps_madds0 f10, f4, f1, f10
    ps_madds1 f10, f5, f1, f10
    psq_l f1, 0x38(r4), 0, 0
    ps_muls0 f12, f2, f0
    psq_l f2, 0x8(r5), 0, 0
    ps_madds1 f12, f3, f0, f12
    psq_l f0, 0x0(r4), 0, 0
    ps_madds0 f12, f4, f1, f12
    psq_l f3, 0x18(r5), 0, 0
    ps_madds1 f12, f5, f1, f12
    psq_l f1, 0x8(r4), 0, 0
    ps_muls0 f7, f2, f0
    psq_l f4, 0x28(r5), 0, 0
    ps_madds1 f7, f3, f0, f7
    psq_l f5, 0x38(r5), 0, 0
    ps_madds0 f7, f4, f1, f7
    psq_l f0, 0x10(r4), 0, 0
    ps_madds1 f7, f5, f1, f7
    psq_l f1, 0x18(r4), 0, 0
    ps_muls0 f9, f2, f0
    psq_st f6, 0x0(r3), 0, 0
    ps_madds1 f9, f3, f0, f9
    psq_l f0, 0x20(r4), 0, 0
    ps_madds0 f9, f4, f1, f9
    psq_st f8, 0x10(r3), 0, 0
    ps_madds1 f9, f5, f1, f9
    psq_l f1, 0x28(r4), 0, 0
    ps_muls0 f11, f2, f0
    psq_st f10, 0x20(r3), 0, 0
    ps_madds1 f11, f3, f0, f11
    psq_l f0, 0x30(r4), 0, 0
    ps_madds0 f11, f4, f1, f11
    psq_st f12, 0x30(r3), 0, 0
    ps_madds1 f11, f5, f1, f11
    psq_l f1, 0x38(r4), 0, 0
    ps_muls0 f13, f2, f0
    psq_st f7, 0x8(r3), 0, 0
    ps_madds1 f13, f3, f0, f13
    psq_st f9, 0x18(r3), 0, 0
    ps_madds0 f13, f4, f1, f13
    psq_st f11, 0x28(r3), 0, 0
    ps_madds1 f13, f5, f1, f13
    psq_st f13, 0x38(r3), 0, 0
    blr
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions (random inputs, also
// with the output equal to an input): bit-identical when compiled with fused multiply-add; without it at most 3e-7
// off for inputs in [-1, 1].
void MTH_Matrix44RealMul(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    MTH_tt_Matrix44 k = *b;
    for (int i = 0; i < 4; i++) {
        float a0 = a->m[i][0], a1 = a->m[i][1], a2 = a->m[i][2], a3 = a->m[i][3];
        for (int j = 0; j < 4; j++) {
            float r = a0 * k.m[0][j];
            r = a1 * k.m[1][j] + r;
            r = a2 * k.m[2][j] + r;
            r = a3 * k.m[3][j] + r;
            out->m[i][j] = r;
        }
    }
}
#endif

// Hand-written paired-single routine: out = a * b on the 3x3 block only (row 3 / column 3 of out untouched):
//   out[i][j] = a[i][0]*b[0][j] + a[i][1]*b[1][j] + a[i][2]*b[2][j]
// Columns 0-1 with ps_muls/ps_madds, column 2 as a dot product (ps_mul + ps_sum). out may be a or b.
// Convention: row vectors, v * out = (v * a) * b: rotation a first, then b. The translations (row 3) are ignored.
#ifndef RS2_NATIVE
asm void MTH_Matrix44Mul33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    nofralloc
    psq_l f0, 0x0(r4), 0, 0
    psq_l f6, 0x0(r5), 0, 0
    psq_l f8, 0x10(r5), 0, 0
    ps_muls0 f12, f6, f0
    psq_l f1, 0x8(r4), 1, 0
    ps_madds1 f12, f8, f0, f12
    psq_l f10, 0x20(r5), 0, 0
    ps_madds0 f12, f10, f1, f12
    psq_l f7, 0x8(r5), 1, 0
    psq_l f9, 0x18(r5), 1, 0
    psq_st f12, 0x0(r3), 0, 0
    ps_merge00 f9, f7, f9
    psq_l f11, 0x28(r5), 1, 0
    ps_mul f12, f0, f9
    ps_mul f13, f1, f11
    psq_l f2, 0x10(r4), 0, 0
    ps_sum1 f12, f13, f12, f12
    psq_l f3, 0x18(r4), 1, 0
    ps_sum0 f13, f12, f12, f12
    psq_st f13, 0x8(r3), 1, 0
    ps_muls0 f12, f6, f2
    psq_l f4, 0x20(r4), 0, 0
    ps_madds1 f13, f8, f2, f12
    psq_l f5, 0x28(r4), 1, 0
    ps_madds0 f7, f10, f3, f13
    ps_mul f12, f2, f9
    ps_mul f13, f3, f11
    psq_st f7, 0x10(r3), 0, 0
    ps_sum1 f12, f13, f12, f12
    ps_sum0 f13, f12, f12, f12
    psq_st f13, 0x18(r3), 1, 0
    ps_muls0 f12, f6, f4
    ps_madds1 f13, f8, f4, f12
    ps_madds0 f7, f10, f5, f13
    psq_st f7, 0x20(r3), 0, 0
    ps_mul f12, f4, f9
    ps_mul f13, f5, f11
    ps_sum1 f12, f13, f12, f12
    ps_sum0 f13, f12, f12, f12
    psq_st f13, 0x28(r3), 1, 0
    blr
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions (random inputs, also
// with the output equal to an input): bit-identical when compiled with fused multiply-add; without it at most 3e-7
// off for inputs in [-1, 1].
// (x, y, z) * k for a row vector and a 3x3 block, in the operation order of the asm: columns 0-1 are chained
// multiply-adds, column 2 is a sum of three separately rounded products.
static inline void MTH_N_RowMul33(float* out, float x, float y, float z, const float k[3][3]) {
    for (int j = 0; j < 2; j++) {
        float r = x * k[0][j];
        r = y * k[1][j] + r;
        r = z * k[2][j] + r;
        out[j] = r;
    }
    float p0 = x * k[0][2];
    float p1 = y * k[1][2];
    float p2 = z * k[2][2];
    out[2] = p0 + (p2 + p1);
}

void MTH_Matrix44Mul33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    float k[3][3];
    for (int r = 0; r < 3; r++) {
        for (int j = 0; j < 3; j++) {
            k[r][j] = b->m[r][j];
        }
    }
    for (int i = 0; i < 3; i++) {
        MTH_N_RowMul33(out->m[i], a->m[i][0], a->m[i][1], a->m[i][2], k);
    }
}
#endif

// Rotation about the global X axis: mixes columns 1 and 2 of every row (p' = p*c - q*s, q' = p*s + q*c).
void MTH_Matrix44RotateAroundGlobalXAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    float q2, q1, q0, p2, p1, p0;
    CosSin(angle, &c, &s);
    q0 = m->m[0][2]; p0 = m->m[0][1];
    q1 = m->m[1][2]; p1 = m->m[1][1];
    q2 = m->m[2][2]; p2 = m->m[2][1];
    m->m[0][1] = p0 * c - q0 * s;
    m->m[0][2] = p0 * s + q0 * c;
    m->m[1][1] = p1 * c - q1 * s;
    m->m[1][2] = p1 * s + q1 * c;
    m->m[2][1] = p2 * c - q2 * s;
    m->m[2][2] = p2 * s + q2 * c;
}

// Cos and sin of a (any sign): cos stored through the first pointer, sin through the second. The pair
// (sin, cos) of |a| comes from fn_80037CE0 in f1; each lane is clamped to [-1, 1] with ps_sel (the {-1, -1}
// pair at lbl_8054F370), and sin is negated for a negative angle.
extern const float lbl_8054F370[2];
#ifndef RS2_NATIVE
void CosSin(float a, float* c, float* s) {
    register float* pc = c;
    register float* ps = s;
    register const float* k = lbl_8054F370;
    register float x, t, lim, absl;
    if (a >= 0.0f) {
        x = a;
        asm { ps_merge00 x, x, x }
        x = fn_80037CE0(x);
        asm {
            psq_l lim, 0x0(k), 0, 0
            ps_sub t, x, lim
            ps_abs absl, lim
            ps_sel t, t, x, lim
            ps_sub x, t, absl
            ps_sel t, x, absl, t
            psq_st t, 0x0(ps), 1, 0
            ps_merge10 x, t, t
            psq_st x, 0x0(pc), 1, 0
        }
    } else {
        x = a;
        asm {
            ps_merge00 x, x, x
            ps_neg x, x
        }
        x = fn_80037CE0(x);
        asm {
            psq_l lim, 0x0(k), 0, 0
            ps_sub t, x, lim
            ps_abs absl, lim
            ps_sel t, t, x, lim
            ps_sub x, t, absl
            ps_sel t, x, absl, t
            ps_neg t, t
            psq_st t, 0x0(ps), 1, 0
            ps_neg t, t
            ps_merge10 x, t, t
            psq_st x, 0x0(pc), 1, 0
        }
    }
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions on [0, 2pi]: bit-identical with fused
// multiply-add, at most 1.2e-7 off without it. Valid for |a| < 2pi (no range reduction).
void CosSin(float a, float* c, float* s) {
    float sv, cv;
    fn_80037CE0(a >= 0.0f ? a : -a, &sv, &cv);
    if (!(sv >= -1.0f)) sv = -1.0f;
    if (sv >= 1.0f) sv = 1.0f;
    if (!(cv >= -1.0f)) cv = -1.0f;
    if (cv >= 1.0f) cv = 1.0f;
    *s = a >= 0.0f ? sv : -sv;
    *c = cv;
}
#endif

// Hand-written paired-single routine: x (both lanes, 0 <= x < 2pi) -> (sin x, cos x) in f1. The angle is
// reduced to y in [0, pi/2] and the result lanes are multiplied by the quadrant signs:
//   x <= pi/2:          y = x,               (sin, cos) = ( S(y),  C(y))
//   pi/2 < x <= pi:     y = pi/2 - (x-pi/2), (sin, cos) = ( S(y), -C(y))
//   pi < x <= 3pi/2:    y = x - pi,          (sin, cos) = (-S(y), -C(y))
//   x > 3pi/2:          y = pi/2 - (x-3pi/2),(sin, cos) = (-S(y),  C(y))
// with S(y) = y*(1 - y2/6 + y2^2/120 - ...), C(y) = 1 - y2/2 + y2^2/24 - ... (y2 = y*y), both Horner
// polynomials evaluated in the two lanes at once (coefficient pairs at lbl_8054F390..lbl_8054F3B0).
extern const float lbl_8054F378[2];   // { 1, -1}
extern const float lbl_8054F380[2];   // {-1,  1}
extern const float lbl_8054F388[2];   // {pi, pi/2}
extern const float lbl_8054F390[2];   // {-2.39e-8, -2.605e-7}
extern const float lbl_8054F398[2];   // {2.7526e-6, 2.47609e-5}
extern const float lbl_8054F3A0[2];   // {1.98409e-4, 1.38884e-3}
extern const float lbl_8054F3A8[2];   // {8.33333e-3, 4.16666e-2}
extern const float lbl_8054F3B0[2];   // {1/6, 1/2}
extern const float lbl_8054F3B8;      // 1
extern const float lbl_8054F3BC;      // -1
extern const float lbl_8054F3C0;      // pi
extern const float lbl_8054F3C4;      // pi/2
extern const float lbl_8054F3C8;      // 3pi/2
#ifndef RS2_NATIVE
extern "C" asm float fn_80037CE0(float x) {
    nofralloc
    la r3, lbl_8054F388(r2)
    la r4, lbl_8054F390(r2)
    psq_l f0, 0x0(r3), 0, 0
    la r3, lbl_8054F398(r2)
    la r5, lbl_8054F3A0(r2)
    la r6, lbl_8054F3A8(r2)
    la r8, lbl_8054F3B0(r2)
    ps_cmpu0 cr0, f1, f0
    psq_l f2, 0x0(r4), 0, 0
    psq_l f3, 0x0(r3), 0, 0
    psq_l f4, 0x0(r5), 0, 0
    psq_l f5, 0x0(r6), 0, 0
    psq_l f6, 0x0(r8), 0, 0
    lfs f7, lbl_8054F3B8(r2)
    bgt above_pi
    ps_cmpu1 cr1, f1, f0
    bgt cr1, above_half_pi
    ps_mul f0, f1, f1
    ps_madd f2, f2, f0, f3
    ps_msub f2, f2, f0, f4
    ps_madd f2, f2, f0, f5
    ps_msub f2, f2, f0, f6
    ps_madd f0, f2, f0, f7
    ps_mul f2, f0, f1
    ps_merge01 f2, f2, f0
    b done
above_half_pi:
    lfs f0, lbl_8054F3C4(r2)
    la r7, lbl_8054F378(r2)
    ps_sub f1, f1, f0
    ps_sub f1, f0, f1
    ps_mul f0, f1, f1
    ps_madd f2, f2, f0, f3
    psq_l f3, 0x0(r7), 0, 0
    ps_msub f2, f2, f0, f4
    ps_madd f2, f2, f0, f5
    ps_msub f2, f2, f0, f6
    ps_madd f0, f2, f0, f7
    ps_mul f2, f0, f1
    ps_merge01 f2, f2, f0
    ps_mul f2, f2, f3
    b done
above_pi:
    lfs f0, lbl_8054F3C8(r2)
    ps_cmpu0 cr0, f1, f0
    bgt above_3half_pi
    lfs f0, lbl_8054F3C0(r2)
    ps_sub f1, f1, f0
    ps_mul f0, f1, f1
    ps_madd f2, f2, f0, f3
    lfs f3, lbl_8054F3BC(r2)
    ps_msub f2, f2, f0, f4
    ps_madd f2, f2, f0, f5
    ps_msub f2, f2, f0, f6
    ps_madd f0, f2, f0, f7
    ps_mul f2, f0, f1
    ps_merge01 f2, f2, f0
    ps_mul f2, f2, f3
    b done
above_3half_pi:
    ps_sub f1, f1, f0
    lfs f0, lbl_8054F3C4(r2)
    la r7, lbl_8054F380(r2)
    ps_sub f1, f0, f1
    ps_mul f0, f1, f1
    ps_madd f2, f2, f0, f3
    psq_l f3, 0x0(r7), 0, 0
    ps_msub f2, f2, f0, f4
    ps_madd f2, f2, f0, f5
    ps_msub f2, f2, f0, f6
    ps_madd f0, f2, f0, f7
    ps_mul f2, f0, f1
    ps_merge01 f2, f2, f0
    ps_mul f2, f2, f3
done:
    ps_mr f1, f2
    blr
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions on [0, 2pi]: bit-identical with fused
// multiply-add, at most 1.2e-7 off without it. Error to the true sine / cosine: 1.9e-7.
// S(y) / y and C(y) as polynomials in t = y * y, shared by the three sin / cos routines of this file (the asm
// versions use the same coefficients in the same order).
static inline float MTH_N_SinPoly(float t) {
    float p = -2.39e-8f * t + 2.7526e-6f;
    p = p * t - 1.98409e-4f;
    p = p * t + 8.333332e-3f;
    p = p * t - 0.16666667f;
    return p * t + 1.0f;
}

static inline float MTH_N_CosPoly(float t) {
    float p = -2.605e-7f * t + 2.47609e-5f;
    p = p * t - 1.3888397e-3f;
    p = p * t + 4.166664e-2f;
    p = p * t - 0.5f;
    return p * t + 1.0f;
}

// The pair comes back through two pointers. The function has C++ linkage on purpose: a caller still written for
// the paired-single f1 convention fails to link instead of reading a wrong value.
void fn_80037CE0(float x, float* s, float* c) {
    float y, signS, signC;
    if (x > 3.1415927f) {
        signS = -1.0f;
        if (x > 4.712389f) {
            y = 1.5707964f - (x - 4.712389f);
            signC = 1.0f;
        } else {
            y = x - 3.1415927f;
            signC = -1.0f;
        }
    } else {
        signS = 1.0f;
        if (x > 1.5707964f) {
            y = 1.5707964f - (x - 1.5707964f);
            signC = -1.0f;
        } else {
            y = x;
            signC = 1.0f;
        }
    }
    float t = y * y;
    *s = MTH_N_SinPoly(t) * y * signS;
    *c = MTH_N_CosPoly(t) * signC;
}
#endif

// Rotation about the global Y axis: mixes columns 0 and 2 of every row (p' = p*c + q*s, q' = q*c - p*s).
void MTH_Matrix44RotateAroundGlobalYAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    float q2, q1, q0, p2, p1, p0;
    CosSin(angle, &c, &s);
    q0 = m->m[0][2]; p0 = m->m[0][0];
    q1 = m->m[1][2]; p1 = m->m[1][0];
    q2 = m->m[2][2]; p2 = m->m[2][0];
    m->m[0][0] = p0 * c + q0 * s;
    m->m[0][2] = q0 * c - p0 * s;
    m->m[1][0] = p1 * c + q1 * s;
    m->m[1][2] = q1 * c - p1 * s;
    m->m[2][0] = p2 * c + q2 * s;
    m->m[2][2] = q2 * c - p2 * s;
}

// Rotation about the global Z axis: mixes columns 0 and 1 of every row (p' = p*c - q*s, q' = p*s + q*c).
void MTH_Matrix44RotateAroundGlobalZAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    float q2, q1, q0, p2, p1, p0;
    CosSin(angle, &c, &s);
    q0 = m->m[0][1]; p0 = m->m[0][0];
    q1 = m->m[1][1]; p1 = m->m[1][0];
    q2 = m->m[2][1]; p2 = m->m[2][0];
    m->m[0][0] = p0 * c - q0 * s;
    m->m[0][1] = p0 * s + q0 * c;
    m->m[1][0] = p1 * c - q1 * s;
    m->m[1][1] = p1 * s + q1 * c;
    m->m[2][0] = p2 * c - q2 * s;
    m->m[2][1] = p2 * s + q2 * c;
}

// Rotation about the local X axis: mixes rows 1 and 2 of every column (p' = p*c + q*s, q' = q*c - p*s).
void MTH_Matrix44RotateAroundLocalXAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    float q2, q1, q0, p2, p1, p0;
    CosSin(angle, &c, &s);
    q0 = m->m[2][0]; p0 = m->m[1][0];
    q1 = m->m[2][1]; p1 = m->m[1][1];
    q2 = m->m[2][2]; p2 = m->m[1][2];
    m->m[1][0] = p0 * c + q0 * s;
    m->m[2][0] = q0 * c - p0 * s;
    m->m[1][1] = p1 * c + q1 * s;
    m->m[2][1] = q1 * c - p1 * s;
    m->m[1][2] = p2 * c + q2 * s;
    m->m[2][2] = q2 * c - p2 * s;
}

// Rotation about the local Y axis: mixes rows 0 and 2 of every column (p' = p*c - q*s, q' = p*s + q*c).
void MTH_Matrix44RotateAroundLocalYAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    float q2, q1, q0, p2, p1, p0;
    CosSin(angle, &c, &s);
    q0 = m->m[2][0]; p0 = m->m[0][0];
    q1 = m->m[2][1]; p1 = m->m[0][1];
    q2 = m->m[2][2]; p2 = m->m[0][2];
    m->m[0][0] = p0 * c - q0 * s;
    m->m[2][0] = q0 * c + p0 * s;
    m->m[0][1] = p1 * c - q1 * s;
    m->m[2][1] = q1 * c + p1 * s;
    m->m[0][2] = p2 * c - q2 * s;
    m->m[2][2] = q2 * c + p2 * s;
}

// Rotation about the local Z axis: mixes rows 0 and 1 of every column (p' = p*c + q*s, q' = q*c - p*s).
void MTH_Matrix44RotateAroundLocalZAxis(MTH_tt_Matrix44* m, float angle) {
    float c, s;
    float q2, q1, q0, p2, p1, p0;
    CosSin(angle, &c, &s);
    q0 = m->m[1][0]; p0 = m->m[0][0];
    q1 = m->m[1][1]; p1 = m->m[0][1];
    q2 = m->m[1][2]; p2 = m->m[0][2];
    m->m[0][0] = p0 * c + q0 * s;
    m->m[1][0] = q0 * c - p0 * s;
    m->m[0][1] = p1 * c + q1 * s;
    m->m[1][1] = q1 * c - p1 * s;
    m->m[0][2] = p2 * c + q2 * s;
    m->m[1][2] = q2 * c - p2 * s;
}




void MTH_Matrix44SetExtra(MTH_tt_Matrix44* m);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);
extern "C" float fn_80038310(float x);
extern "C" float fn_8003834C(float x);
extern "C" float fn_80038438(float x);

// Rotation matrix about the unit axis by angle (R4: MTH_Matrix44MakeRotAxisAngle): quaternion
// (axis * sin(angle/2), cos(angle/2)) on the stack, converted to the 3x3 block, then the identity extras
// (MTH_Matrix44SetExtra) and the translation row through fn_8001594C. The cos result goes through a float
// local first (the compiler then emits frsp f6,f1 + stfs f1 as in the target).
extern "C" void fn_800381D8(MTH_tt_Matrix44* m, const MTH_tt_Vector3* axis, float angle) {
    struct { float x, y, z, w; } q;
    float s = fn_80038310(0.5f * angle);
    q.x = axis->x * s;
    q.y = axis->y * s;
    q.z = axis->z * s;
    float c = fn_80038438(0.5f * angle);
    q.w = c;
    float kx = 2.0f * q.x, ky = 2.0f * q.y, kz = 2.0f * q.z;
    float wx = q.w * kx, wy = q.w * ky, wz = q.w * kz;
    float xx = q.x * kx, xy = q.x * ky, xz = q.x * kz;
    float yy = q.y * ky, yz = q.y * kz, zz = q.z * kz;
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

// sin(x) for any x: odd extension of fn_8003834C.
extern "C" float fn_80038310(float x) {
    if (x < 0.0f) {
        return -fn_8003834C(-x);
    }
    return fn_8003834C(x);
}

// Shared engine float constants (one copy each in .sdata2).
extern const float lbl_8054F060;   // 0
extern const float lbl_8054F078;   // 1
extern const float lbl_8054F0B0;   // -2.39e-8   (sin Horner coefficients, highest degree first)
extern const float lbl_8054F0B4;   // 2.7526e-6
extern const float lbl_8054F0B8;   // 1.98409e-4
extern const float lbl_8054F0BC;   // 8.333332e-3
extern const float lbl_8054F0C0;   // 1/6
extern const float lbl_8054F0CC;   // -2.605e-7  (cos Horner coefficients)
extern const float lbl_8054F0D0;   // 2.47609e-5
extern const float lbl_8054F0D4;   // 1.3888397e-3
extern const float lbl_8054F0D8;   // 4.166664e-2
extern const float lbl_8054F0DC;   // 0.5
extern const float lbl_8054F348;   // 3pi/2
extern const float lbl_8054F34C;   // pi
extern const float lbl_8054F354;   // pi/2

// Hand-written routine: sin(x) for 0 <= x < 2pi (fn_80038310 handles the sign). y in [0, pi/2]:
//   x <= pi/2: y = x;  x <= pi: y = pi/2 - (x - pi/2);  x < 3pi/2: y = x - pi (negated result);
//   else: y = pi/2 - (x - 3pi/2) (negated result).
// sin y = y * P(y*y), P(t) = 1 - t/6 + t^2*8.333332e-3 - t^3*1.98409e-4 + t^4*2.7526e-6 - t^5*2.39e-8.
#ifndef RS2_NATIVE
extern "C" asm float fn_8003834C(float x) {
    nofralloc
    lfs f2, lbl_8054F34C(r2)
    lfs f3, lbl_8054F0B0(r2)
    fcmpo cr0, f1, f2
    lfs f4, lbl_8054F0B4(r2)
    lfs f5, lbl_8054F0B8(r2)
    lfs f6, lbl_8054F0BC(r2)
    lfs f7, lbl_8054F0C0(r2)
    lfs f8, lbl_8054F078(r2)
    cror eq, lt, eq
    bne above_pi
    lfs f2, lbl_8054F354(r2)
    fcmpo cr0, f1, f2
    cror eq, lt, eq
    bne above_half_pi
    fmuls f0, f1, f1
    fmadds f3, f3, f0, f4
    fmsubs f3, f3, f0, f5
    fmadds f3, f3, f0, f6
    fmsubs f3, f3, f0, f7
    fmadds f3, f3, f0, f8
    fmuls f3, f3, f1
    fmr f1, f3
    blr
above_half_pi:
    fsubs f0, f1, f2
    fsubs f1, f2, f0
    fmuls f0, f1, f1
    fmadds f3, f3, f0, f4
    fmsubs f3, f3, f0, f5
    fmadds f3, f3, f0, f6
    fmsubs f3, f3, f0, f7
    fmadds f3, f3, f0, f8
    fmuls f3, f3, f1
    fmr f1, f3
    blr
above_pi:
    lfs f0, lbl_8054F348(r2)
    fcmpo cr0, f1, f0
    bge above_3half_pi
    fsubs f1, f1, f2
    fmuls f0, f1, f1
    fmadds f3, f3, f0, f4
    fmsubs f3, f3, f0, f5
    fmadds f3, f3, f0, f6
    fmsubs f3, f3, f0, f7
    fmadds f3, f3, f0, f8
    fmuls f3, f3, f1
    fneg f1, f3
    blr
above_3half_pi:
    fsubs f1, f1, f0
    lfs f0, lbl_8054F354(r2)
    fsubs f1, f0, f1
    fmuls f0, f1, f1
    fmadds f3, f3, f0, f4
    fmsubs f3, f3, f0, f5
    fmadds f3, f3, f0, f6
    fmsubs f3, f3, f0, f7
    fmadds f3, f3, f0, f8
    fmuls f3, f3, f1
    fneg f1, f3
    blr
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions on [0, 2pi]: bit-identical with fused
// multiply-add, at most 1.2e-7 off without it. Error to the true sine: 1.4e-7.
extern "C" float fn_8003834C(float x) {
    float y;
    if (x <= 3.1415927f) {
        y = x;
        if (!(x <= 1.5707964f)) {
            y = 1.5707964f - (x - 1.5707964f);
        }
        return MTH_N_SinPoly(y * y) * y;
    }
    if (x < 4.712389f) {
        y = x - 3.1415927f;
    } else {
        y = 1.5707964f - (x - 4.712389f);
    }
    return -(MTH_N_SinPoly(y * y) * y);
}
#endif

// Hand-written routine: cos(x) for any x (|x| taken first, valid for |x| < 2pi). y in [0, pi/2]:
//   |x| <= pi/2: y = |x|;  |x| <= pi: y = pi/2 - (|x| - pi/2) (negated);  |x| < 3pi/2: y = |x| - pi
//   (negated);  else y = pi/2 - (|x| - 3pi/2).
// cos y = Q(y*y), Q(t) = 1 - t/2 + t^2*4.166664e-2 - t^3*1.3888397e-3 + t^4*2.47609e-5 - t^5*2.605e-7.
#ifndef RS2_NATIVE
extern "C" asm float fn_80038438(float x) {
    nofralloc
    lfs f0, lbl_8054F060(r2)
    fcmpo cr0, f1, f0
    bge positive
    fneg f1, f1
positive:
    lfs f2, lbl_8054F34C(r2)
    lfs f8, lbl_8054F0CC(r2)
    fcmpo cr0, f1, f2
    lfs f7, lbl_8054F0D0(r2)
    lfs f6, lbl_8054F0D4(r2)
    lfs f5, lbl_8054F0D8(r2)
    lfs f4, lbl_8054F0DC(r2)
    lfs f3, lbl_8054F078(r2)
    cror eq, lt, eq
    bne above_pi
    lfs f2, lbl_8054F354(r2)
    fcmpo cr0, f1, f2
    cror eq, lt, eq
    bne above_half_pi
    fmuls f0, f1, f1
    fmadds f8, f8, f0, f7
    fmsubs f8, f8, f0, f6
    fmadds f8, f8, f0, f5
    fmsubs f8, f8, f0, f4
    fmadds f8, f8, f0, f3
    b done
above_half_pi:
    fsubs f0, f1, f2
    fsubs f0, f2, f0
    fmuls f0, f0, f0
    fmadds f8, f8, f0, f7
    fmsubs f8, f8, f0, f6
    fmadds f8, f8, f0, f5
    fmsubs f8, f8, f0, f4
    fmadds f8, f8, f0, f3
    fneg f8, f8
    b done
above_pi:
    lfs f0, lbl_8054F348(r2)
    fcmpo cr0, f1, f0
    bge above_3half_pi
    fsubs f0, f1, f2
    fmuls f0, f0, f0
    fmadds f8, f8, f0, f7
    fmsubs f8, f8, f0, f6
    fmadds f8, f8, f0, f5
    fmsubs f8, f8, f0, f4
    fmadds f8, f8, f0, f3
    fneg f8, f8
    b done
above_3half_pi:
    fsubs f1, f1, f0
    lfs f0, lbl_8054F354(r2)
    fsubs f0, f0, f1
    fmuls f0, f0, f0
    fmadds f8, f8, f0, f7
    fmsubs f8, f8, f0, f6
    fmadds f8, f8, f0, f5
    fmsubs f8, f8, f0, f4
    fmadds f8, f8, f0, f3
done:
    fmr f1, f8
    blr
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions on [0, 2pi]: bit-identical with fused
// multiply-add, at most 1.2e-7 off without it. Error to the true cosine: 1.9e-7.
extern "C" float fn_80038438(float x) {
    float y;
    if (x < 0.0f) {
        x = -x;
    }
    if (x <= 3.1415927f) {
        if (x <= 1.5707964f) {
            return MTH_N_CosPoly(x * x);
        }
        y = 1.5707964f - (x - 1.5707964f);
        return -MTH_N_CosPoly(y * y);
    }
    if (x < 4.712389f) {
        y = x - 3.1415927f;
        return -MTH_N_CosPoly(y * y);
    }
    y = 1.5707964f - (x - 4.712389f);
    return MTH_N_CosPoly(y * y);
}
#endif



#define MTH_ROW(m, i) ((MTH_tt_Vector3*)&(m)->m[i][0])

// Orthonormal frame with row 0 along a and row 2 near b: r0 = |a|, r2 = |b|, r1 = r2 x r0 (when r2 is
// parallel to r0, r2.y is bumped by 1 and the cross product redone), r1 normalized, r2 = r0 x r1.
// Rows 0-2 only (row 3 / column 3 untouched).
void MTH_Matrix44MakeRotUsingX(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    fn_80033584(MTH_ROW(m, 0), a);
    fn_80033584(MTH_ROW(m, 2), b);
    MTH_Vec3CrossProduct(MTH_ROW(m, 1), MTH_ROW(m, 2), MTH_ROW(m, 0));
    if (MTH_b_Vec3NullEpsilon(MTH_ROW(m, 1), 0.0000001f)) {
        m->m[2][1] += 1.0f;
        MTH_Vec3CrossProduct(MTH_ROW(m, 1), MTH_ROW(m, 2), MTH_ROW(m, 0));
    }
    fn_80033584(MTH_ROW(m, 1), MTH_ROW(m, 1));
    MTH_Vec3CrossProduct(MTH_ROW(m, 2), MTH_ROW(m, 0), MTH_ROW(m, 1));
}

// True when every component of v is within eps of zero.
bool MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps) {
    bool r = false;
    if (fn_80016250(v->x) <= eps && fn_80016250(v->y) <= eps && fn_80016250(v->z) <= eps) {
        r = true;
    }
    return r;
}

// Same frame with row 1 along a and row 2 near b: r1 = |a|, r2 = |b|, r0 = r1 x r2 (r2.y bumped when
// degenerate), r0 normalized, r2 = r0 x r1.
extern "C" void fn_80038654(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    fn_80033584(MTH_ROW(m, 1), a);
    fn_80033584(MTH_ROW(m, 2), b);
    MTH_Vec3CrossProduct(MTH_ROW(m, 0), MTH_ROW(m, 1), MTH_ROW(m, 2));
    if (MTH_b_Vec3NullEpsilon(MTH_ROW(m, 0), 0.0000001f)) {
        m->m[2][1] += 1.0f;
        MTH_Vec3CrossProduct(MTH_ROW(m, 0), MTH_ROW(m, 1), MTH_ROW(m, 2));
    }
    fn_80033584(MTH_ROW(m, 0), MTH_ROW(m, 0));
    MTH_Vec3CrossProduct(MTH_ROW(m, 2), MTH_ROW(m, 0), MTH_ROW(m, 1));
}

// Same frame with row 2 along a and row 1 near b: r1 = |b|, r2 = |a|, r0 = r1 x r2 (r1.x bumped when
// degenerate), r0 normalized, r1 = r2 x r0.
void MTH_Matrix44MakeRotUsingZ(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    fn_80033584(MTH_ROW(m, 1), b);
    fn_80033584(MTH_ROW(m, 2), a);
    MTH_Vec3CrossProduct(MTH_ROW(m, 0), MTH_ROW(m, 1), MTH_ROW(m, 2));
    if (MTH_b_Vec3NullEpsilon(MTH_ROW(m, 0), 0.0000001f)) {
        m->m[1][0] += 1.0f;
        MTH_Vec3CrossProduct(MTH_ROW(m, 0), MTH_ROW(m, 1), MTH_ROW(m, 2));
    }
    fn_80033584(MTH_ROW(m, 0), MTH_ROW(m, 0));
    MTH_Vec3CrossProduct(MTH_ROW(m, 1), MTH_ROW(m, 2), MTH_ROW(m, 0));
}

// The three Euler helpers are static members of a class 'Local' declared inside MTH_Matrix44MakeRotAngles in
// the original source (MTH_matrix44_WII.cpp, emitted after this function, see MTH_80038BA8.cpp). CodeWarrior
// names a local class Local$<counter><file>, which this file cannot reproduce, so they are called by their
// exact symbols. Arguments: (cos x, sin x, cos y, sin y, cos z, sin z, out).
#pragma dollar_identifiers on
extern "C" void ZYX__31Local$11679MTH_matrix44_WII_cppFffffffP15MTH_tt_Matrix44(float, float, float, float, float,
                                                                                 float, MTH_tt_Matrix44*);
extern "C" void XZY__31Local$11679MTH_matrix44_WII_cppFffffffP15MTH_tt_Matrix44(float, float, float, float, float,
                                                                                 float, MTH_tt_Matrix44*);
extern "C" void ZXY__31Local$11679MTH_matrix44_WII_cppFffffffP15MTH_tt_Matrix44(float, float, float, float, float,
                                                                                 float, MTH_tt_Matrix44*);
#define Local_ZYX ZYX__31Local$11679MTH_matrix44_WII_cppFffffffP15MTH_tt_Matrix44
#define Local_XZY XZY__31Local$11679MTH_matrix44_WII_cppFffffffP15MTH_tt_Matrix44
#define Local_ZXY ZXY__31Local$11679MTH_matrix44_WII_cppFffffffP15MTH_tt_Matrix44

// Euler-angle rotation matrix (3x3 block, then MTH_Matrix44SetExtra) from the angles of v (radians) in the
// order selected by 'order'. A component below 1e-7 in magnitude uses cos = 1, sin = 0 without calling the
// trig routines. Order 0 picks ZYX when y is within 0.001 of pi/2, XZY when z is, else ZXY (gimbal-lock
// avoidance); 1 = ZYX, 2 = XZY, 6 = ZXY; 3, 4 and 5 are written inline. The cases are in the original's
// source order (0, 1, 4, 2, 5, 3, 6), which sets both the compare chain and the block layout.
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
            Local_ZYX(cx, sx, cy, sy, cz, sz, m);
        } else if (fn_80016250(v->z - 1.5707964f) < 0.001f) {
            Local_XZY(cx, sx, cy, sy, cz, sz, m);
        } else {
            Local_ZXY(cx, sx, cy, sy, cz, sz, m);
        }
        break;
    case 1:
        Local_ZYX(cx, sx, cy, sy, cz, sz, m);
        break;
    case 4: {
        m->m[0][0] = cy * cz;
        m->m[0][1] = cz * (-sx * sy) + cx * sz;
        m->m[0][2] = cz * (cx * sy) + sx * sz;
        m->m[1][0] = -cy * sz;
        m->m[1][1] = sz * (sx * sy) + cx * cz;
        m->m[1][2] = sz * (-cx * sy) + sx * cz;
        m->m[2][0] = -sy;
        m->m[2][1] = -sx * cy;
        m->m[2][2] = cx * cy;
        break;
    }
    case 2:
        Local_XZY(cx, sx, cy, sy, cz, sz, m);
        break;
    case 5: {
        m->m[0][0] = cy * cz;
        m->m[0][1] = sz;
        m->m[0][2] = sy * cz;
        m->m[1][0] = cx * (-cy * sz) - sy * sx;
        m->m[1][1] = cx * cz;
        m->m[1][2] = cx * (-sy * sz) + cy * sx;
        m->m[2][0] = sx * (cy * sz) - sy * cx;
        m->m[2][1] = -cz * sx;
        m->m[2][2] = sx * (sy * sz) + cy * cx;
        break;
    }
    case 3: {
        m->m[0][0] = sz * (-sx * sy) + cy * cz;
        m->m[0][1] = cx * sz;
        m->m[0][2] = sz * (sx * cy) + sy * cz;
        m->m[1][0] = cz * (-sx * sy) - cy * sz;
        m->m[1][1] = cx * cz;
        m->m[1][2] = cz * (sx * cy) - sy * sz;
        m->m[2][0] = -cx * sy;
        m->m[2][1] = -sx;
        m->m[2][2] = cx * cy;
        break;
    }
    case 6:
        Local_ZXY(cx, sx, cy, sy, cz, sz, m);
        break;
    }
    MTH_Matrix44SetExtra(m);
}
#undef Local_ZYX
#undef Local_XZY
#undef Local_ZXY
#pragma dollar_identifiers off
