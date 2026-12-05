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

// NONMATCHING: 91% paired-single dataflow verified, register allocation and scheduling differ
void MTH_M44TransformVertex_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* v, MTH_tt_Vector3* out) {
    register MTH_tt_Matrix44* _m = m;
    register const MTH_tt_Vector3* _v = v;
    register MTH_tt_Vector3* _o = out;
    register float a6, a2, a4, a1, b2, a5, a0, a3, c1, d3, e3, e1, e0, w2, g1, h3, h2, i1, j1, k0;
    asm {
        psq_l a6, 0(_v), 0, 0
        psq_l a2, 0(_m), 0, 0
        psq_l a4, 0x20(_m), 0, 0
        ps_muls0 a1, a2, a6
        psq_l b2, 0x10(_m), 0, 0
        psq_l a5, 8(_v), 1, 0
        psq_l a0, 0x30(_m), 0, 0
        ps_madds1 a3, b2, a6, a1
        ps_madds0 c1, a4, a5, a3
        ps_add d3, c1, a0
        psq_st d3, 0(_o), 0, 0
        psq_l e3, 8(_m), 1, 0
        psq_l e1, 0x18(_m), 1, 0
        psq_l e0, 0x38(_m), 1, 0
        ps_merge00 w2, e3, e1
        psq_l g1, 0x28(_m), 1, 0
        ps_mul h3, a6, w2
        ps_mul h2, a5, g1
        ps_sum0 i1, h3, g1, h3
        ps_add j1, h2, i1
        ps_add k0, j1, e0
        psq_st k0, 8(_o), 1, 0
    }
}

extern "C" char* fn_800EF020(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    MTH_tt_Matrix44* m = fn_800EB850();
    MTH_tt_Vector3 out;
    MTH_M44TransformVertex_C(m, v, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// NONMATCHING: 98% register allocation of the five pops differs
extern "C" char* fn_800EF06C(char* pc) {
    MTH_tt_Vector3* p1 = fn_8007E678();
    MTH_tt_Vector3* p2 = fn_8007E678();
    MTH_tt_Vector3* p3 = fn_8007E678();
    MTH_tt_Vector3* p4 = fn_8007E678();
    MTH_tt_Vector3* p5 = fn_8007E678();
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

// NONMATCHING: 51% target selects with fsel from a single-precision compare and schedules stores differently
// MTH_AvgUpdate_C returns the new average (f1 at return); the caller pushes it.
float MTH_AvgUpdate_C(MTH_tt_Vector3* v, float a, float b, float c) {
    float x0 = v->x;
    float y0 = v->y;
    float z0 = v->z;
    register double rd = c - a;
    register double rc = c;
    register double ra = a;
    register double rm;
    asm { fsel rm, rd, rc, ra }     // m = (c - a >= 0) ? c : a (fsel on doubles, then frsp)
    float m = (float)rm;
    v->y = b;
    float ab = a * (y0 + b);
    v->z = a;
    float t = z0 * (y0 - x0) + ab;
    float r = x0 * (m - a) + 0.5f * t;
    v->x = r / m;
    return v->x;
}

// NONMATCHING: 99% register allocation of the three float pops differs
extern "C" char* fn_800EF1E8(char* pc) {
    float p1 = fn_8007F238();
    float p2 = fn_8007F238();
    float p3 = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    fn_8007F298(MTH_AvgUpdate_C(v, p3, p2, p1));
    return pc + 4;
}
