// Script API: MTH vector functions (_C) and their script-VM natives. Pilot: only some functions done.
#include "LyN/lyn.h"

extern "C" int fn_800A30AC(float f);                                  // float is finite / valid
extern "C" void fn_80033584(MTH_tt_Vector3* out, MTH_tt_Vector3* in);  // normalize
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, MTH_tt_Vector3* in, float s);  // scale
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                       // zero vector
extern "C" float PSVECMag(const MTH_tt_Vector3* v);                   // SDK vector length
extern "C" MTH_tt_Vector3* fn_8007E678();                             // VM pop (vector pointer)
extern "C" float fn_8007F238();                                       // VM pop (float)
extern "C" void fn_8007F298(float f);                                 // VM push (float)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                       // VM push (vector)
extern "C" void fn_8007E434(long v);                                  // VM push (long)
long MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);
void MTH_Vec3ProjSegmentOnPlan(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    register MTH_tt_Vector3* _a = a;
    register MTH_tt_Vector3* _b = b;
    register float r;
    asm {
        psq_l f1, 0x4(_a), 0, 0
        psq_l f0, 0x4(_b), 0, 0
        psq_l f2, 0x0(_a), 0, 0
        ps_mul f1, f1, f0
        psq_l f0, 0x0(_b), 0, 0
        ps_madd f0, f2, f0, f1
        ps_sum0 r, f0, f1, f1
    }
    return r;
}

extern "C" char* fn_800EC07C(char* pc) {
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    b = fn_8007E678();
    a = fn_8007E678();
    fn_8007F298(MTH_VecDotProduct_C(a, b));
    return pc + 4;
}

void MTH_VecCrossProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* out) {
    register MTH_tt_Vector3* _a = a;
    register const MTH_tt_Vector3* _b = b;
    register MTH_tt_Vector3* _o = out;
    asm {
        psq_l f4, 0x0(_b), 0, 0
        lfs f0, 0x8(_a)
        psq_l f5, 0x0(_a), 0, 0
        ps_merge10 f1, f4, f4
        ps_mul f2, f4, f0
        lfs f3, 0x8(_b)
        ps_muls0 f0, f4, f5
        ps_msub f2, f5, f3, f2
        ps_msub f0, f5, f1, f0
        ps_merge11 f4, f2, f2
        ps_merge01 f5, f2, f0
        psq_st f4, 0x0(_o), 1, 0
        ps_neg f5, f5
        psq_st f5, 0x4(_o), 0, 0
    }
}

extern "C" char* fn_800EC0FC(char* pc) {
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    b = fn_8007E678();
    a = fn_8007E678();
    MTH_VecCrossProduct_C(a, b, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

float MTH_VecNorm_C(MTH_tt_Vector3* v) {
    return PSVECMag(v);
}

extern "C" char* fn_800EC14C(char* pc) {
    float n = MTH_VecNorm_C(fn_8007E678());
    if (n == 0.0f) n = -0.0f;
    fn_8007F298(n);
    return pc + 4;
}

void MTH_VecNormalize_C(MTH_tt_Vector3* in, MTH_tt_Vector3* out) {
    fn_80033584(out, in);
}

extern "C" char* fn_800EC1A4(char* pc) {
    MTH_tt_Vector3 tmp;
    MTH_VecNormalize_C(fn_8007E678(), &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

void MTH_VecSetNormalize_C(MTH_tt_Vector3* v) {
    fn_80033584(v, v);
}

extern "C" char* fn_800EC1F0(char* pc) {
    MTH_VecSetNormalize_C(fn_8007E678());
    return pc + 4;
}

extern "C" char* fn_800EC228(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    v->z = 0.0f;
    v->z = 0.0f;
    MTH_VecSetNormalize_C(v);
    return pc + 4;
}

long MTH_VecNull_C(MTH_tt_Vector3* v) {
    long r = 0;
    if ((*(unsigned long*)&v->x & 0x7FFFFFFF) == 0) {
        if ((*(unsigned long*)&v->y & 0x7FFFFFFF) == 0) {
            if ((*(unsigned long*)&v->z & 0x7FFFFFFF) == 0) r = 1;
        }
    }
    return r;
}

extern "C" char* fn_800EC2AC(char* pc) {
    fn_8007E434(MTH_VecNull_C(fn_8007E678()));
    return pc + 4;
}

long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v) {
    return MTH_b_Vec3NullEpsilon(v, 0.0001f);
}

extern "C" char* fn_800EC2EC(char* pc) {
    fn_8007E434(MTH_VecNullEpsilon_C(fn_8007E678()));
    return pc + 4;
}

long MTH_VecNullToler_C(MTH_tt_Vector3* v, float eps) {
    return MTH_b_Vec3NullEpsilon(v, eps);
}

extern "C" char* fn_800EC32C(char* pc) {
    float eps = fn_8007F238();
    fn_8007E434(MTH_VecNullToler_C(fn_8007E678(), eps));
    return pc + 4;
}

long MTH_VecIsValid_C(MTH_tt_Vector3* v) {
    if (!v || !fn_800A30AC(v->x) || !fn_800A30AC(v->y) || !fn_800A30AC(v->z)) return 0;
    return 1;
}

extern "C" char* fn_800EC3E4(char* pc) {
    fn_8007E434(MTH_VecIsValid_C(fn_8007E678()));
    return pc + 4;
}

void MTH_VecSetNorm_C(MTH_tt_Vector3* v, float norm) {
    fn_80033584(v, v);
    fn_80015FD4(v, v, norm);
}

extern "C" char* fn_800EC468(char* pc) {
    float norm = fn_8007F238();
    MTH_VecSetNorm_C(fn_8007E678(), norm);
    return pc + 4;
}

void MTH_VecSetNull_C(MTH_tt_Vector3* v) {
    fn_8001594C(v);
}

extern "C" char* fn_800EC4C8(char* pc) {
    fn_8001594C(fn_8007E678());
    return pc + 4;
}

void MTH_VecProjSegmentOnPlan_C(MTH_tt_Vector3* p1, MTH_tt_Vector3* p2, MTH_tt_Vector3* p3) {
    MTH_Vec3ProjSegmentOnPlan(p3, p1, p2);
}

extern "C" char* fn_800EC514(char* pc) {
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3* b;
    MTH_tt_Vector3* c;
    c = fn_8007E678();
    b = fn_8007E678();
    MTH_Vec3ProjSegmentOnPlan(&tmp, b, c);
    fn_8007F080(&tmp);
    return pc + 4;
}
