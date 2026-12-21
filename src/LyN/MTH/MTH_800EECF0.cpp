// Script API: MTH 4x4 matrix sight/banking/blend/transform functions (_C), Avg helpers and their script-VM natives. Packet D0259.
#include "LyN/lyn.h"

extern "C" float fn_8007F238();                                     // VM pop (float)
extern "C" void fn_8007F298(float f);                               // VM push (float)
extern "C" MTH_tt_Vector3* fn_8007E678();                           // VM pop (vector pointer)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                     // VM push (vector)
extern "C" void fn_8007E434(long v);                                // VM push (long)
extern "C" MTH_tt_Matrix44* fn_800EB850();                          // VM pop (matrix pointer)
extern "C" void fn_80080290(MTH_tt_Matrix44* m);                    // VM push (matrix, 64 bytes)
extern "C" void fn_800EECDC(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);   // copy 12 bytes (defined in MTH_800EE7BC.cpp)
extern "C" void fn_800EC5CC(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t);  // vector blend
extern "C" long fn_8001DA6C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
long INT_b_TriangleAABBox(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_Matrix44Blend(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b, float t);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* dst, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* src);

extern "C" char* fn_800EECF0(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    MTH_tt_Matrix44* m = fn_800EB850();
    fn_800EECDC((MTH_tt_Vector3*)m, v);
    return pc + 4;
}

void MTH_M44SightGet_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* out) {
    register MTH_tt_Matrix44* _m = m;
    register MTH_tt_Vector3* _o = out;
    asm { psq_l f0, 0x10(_m), 0, 0; psq_st f0, 0(_o), 0, 0; psq_l f0, 0x18(_m), 1, 0; psq_st f0, 8(_o), 1, 0 }
}

extern "C" char* fn_800EED44(char* pc) {
    MTH_tt_Vector3 v;
    MTH_M44SightGet_C(fn_800EB850(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

void MTH_M44SightSet_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* v) {
    register MTH_tt_Matrix44* _m = m;
    register const MTH_tt_Vector3* _v = v;
    asm { psq_l f0, 0(_v), 0, 0; psq_st f0, 0x10(_m), 0, 0; psq_l f0, 8(_v), 1, 0; psq_st f0, 0x18(_m), 1, 0 }
}

extern "C" char* fn_800EED98(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    MTH_M44SightSet_C(fn_800EB850(), v);
    return pc + 4;
}

void MTH_M44BankingGet_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* out) {
    register MTH_tt_Matrix44* _m = m;
    register MTH_tt_Vector3* _o = out;
    asm { psq_l f0, 0x20(_m), 0, 0; psq_st f0, 0(_o), 0, 0; psq_l f0, 0x28(_m), 1, 0; psq_st f0, 8(_o), 1, 0 }
}

extern "C" char* fn_800EEDEC(char* pc) {
    MTH_tt_Vector3 v;
    MTH_M44BankingGet_C(fn_800EB850(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

void MTH_M44BankingSet_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* v) {
    register MTH_tt_Matrix44* _m = m;
    register const MTH_tt_Vector3* _v = v;
    asm { psq_l f0, 0(_v), 0, 0; psq_st f0, 0x20(_m), 0, 0; psq_l f0, 8(_v), 1, 0; psq_st f0, 0x28(_m), 1, 0 }
}

extern "C" char* fn_800EEE40(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    MTH_M44BankingSet_C(fn_800EB850(), v);
    return pc + 4;
}

void MTH_M44Blend_C(MTH_tt_Matrix44* a, MTH_tt_Matrix44* b, float t, MTH_tt_Matrix44* out) {
    MTH_Matrix44Blend(out, a, b, t);
    fn_800EC5CC((MTH_tt_Vector3*)out->m[3], (MTH_tt_Vector3*)a->m[3], (MTH_tt_Vector3*)b->m[3], t);
}

extern "C" char* fn_800EEEE0(char* pc) {
    float t = fn_8007F238();
    MTH_tt_Matrix44* y;
    MTH_tt_Matrix44* x;
    x = fn_800EB850();
    y = fn_800EB850();
    MTH_tt_Matrix44 m;
    MTH_M44Blend_C(y, x, t, &m);
    fn_80080290(&m);
    return pc + 4;
}

void MTH_M44TransformVector_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* in, MTH_tt_Vector3* out) {
    MTH_Matrix44Vec3Transform(out, m, in);
}

extern "C" char* fn_800EEF74(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    MTH_tt_Matrix44* m = fn_800EB850();
    MTH_tt_Vector3 out;
    MTH_Matrix44Vec3Transform(&out, m, v);
    fn_8007F080(&out);
    return pc + 4;
}

// Hand-written paired-single routine (whole-function asm, nofralloc, no compiler prologue): out = v * M + M.row3.
// Convention: row vector on the left, rows of 0x10 bytes, translation in row 3; column 3 is not read (no w divide).
// out may alias v.
#ifndef RS2_NATIVE
asm void MTH_M44TransformVertex_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* v, MTH_tt_Vector3* out) {
    nofralloc
    psq_l f6, 0x0(r4), 0, 0
    psq_l f2, 0x0(r3), 0, 0
    psq_l f4, 0x20(r3), 0, 0
    ps_muls0 f1, f2, f6
    psq_l f2, 0x10(r3), 0, 0
    psq_l f5, 0x8(r4), 1, 0
    psq_l f0, 0x30(r3), 0, 0
    ps_madds1 f3, f2, f6, f1
    ps_madds0 f1, f4, f5, f3
    ps_add f3, f1, f0
    psq_st f3, 0x0(r5), 0, 0
    psq_l f3, 0x8(r3), 1, 0
    psq_l f1, 0x18(r3), 1, 0
    psq_l f0, 0x38(r3), 1, 0
    ps_merge00 f2, f3, f1
    psq_l f1, 0x28(r3), 1, 0
    ps_mul f3, f6, f2
    ps_mul f2, f5, f1
    ps_sum0 f1, f3, f1, f3
    ps_add f1, f2, f1
    ps_add f0, f1, f0
    psq_st f0, 0x8(r5), 1, 0
    blr
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions (random inputs, also
// with the output equal to an input): bit-identical when compiled with fused multiply-add; without it at most 3e-7
// off for inputs in [-1, 1].
void MTH_M44TransformVertex_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* v, MTH_tt_Vector3* out) {
    float x = v->x, y = v->y, z = v->z;
    float rx = x * m->m[0][0];
    rx = y * m->m[1][0] + rx;
    rx = z * m->m[2][0] + rx;
    float ry = x * m->m[0][1];
    ry = y * m->m[1][1] + ry;
    ry = z * m->m[2][1] + ry;
    float p0 = x * m->m[0][2];
    float p1 = y * m->m[1][2];
    float p2 = z * m->m[2][2];
    out->x = rx + m->m[3][0];
    out->y = ry + m->m[3][1];
    out->z = (p2 + (p0 + p1)) + m->m[3][2];
}
#endif

extern "C" char* fn_800EF020(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    MTH_tt_Matrix44* m = fn_800EB850();
    MTH_tt_Vector3 out;
    MTH_M44TransformVertex_C(m, v, &out);
    fn_8007F080(&out);
    return pc + 4;
}

extern "C" char* fn_800EF06C(char* pc) {
    MTH_tt_Vector3* p5;
    MTH_tt_Vector3* p4;
    MTH_tt_Vector3* p3;
    MTH_tt_Vector3* p2;
    MTH_tt_Vector3* p1;
    p1 = fn_8007E678();
    p2 = fn_8007E678();
    p3 = fn_8007E678();
    p4 = fn_8007E678();
    p5 = fn_8007E678();
    fn_8007E434(INT_b_TriangleAABBox(p5, p4, p3, p2, p1));
    return pc + 4;
}

extern "C" char* fn_800EF0D4(char* pc) {
    MTH_tt_Vector3* p5;
    MTH_tt_Vector3* p4;
    MTH_tt_Vector3* p3;
    MTH_tt_Vector3* p2;
    MTH_tt_Vector3* p1;
    p1 = fn_8007E678();
    p2 = fn_8007E678();
    p3 = fn_8007E678();
    p4 = fn_8007E678();
    p5 = fn_8007E678();
    MTH_tt_Vector3 out;
    fn_8007E434(fn_8001DA6C(p5, p4, p3, p2, p1, &out));
    return pc + 4;
}

void MTH_AvgInit_C(MTH_tt_Vector3* v, float a) {
    v->x = a;
    v->y = a;
    v->z = 0.0f;
}

extern "C" char* fn_800EF154(char* pc) {
    float a = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    MTH_AvgInit_C(v, a);
    return pc + 4;
}

// MTH_AvgUpdate_C returns the new average (f1 at return); the caller pushes it.
float MTH_AvgUpdate_C(MTH_tt_Vector3* v, float a, float b, float c) {
    float y0 = v->y;
    float x0 = v->x;
    float m = (float)__fsel(c - a, c, a);     // m = (c - a >= 0) ? c : a
    v->y = b;
    v->x = (x0 * (m - a) + 0.5f * (v->z * (y0 - x0) + a * (y0 + b))) / m;
    v->z = a;
    return v->x;
}

extern "C" char* fn_800EF1E8(char* pc) {
    float p3;
    float p2;
    float p1;
    p1 = fn_8007F238();
    p2 = fn_8007F238();
    p3 = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    fn_8007F298(MTH_AvgUpdate_C(v, p3, p2, p1));
    return pc + 4;
}
