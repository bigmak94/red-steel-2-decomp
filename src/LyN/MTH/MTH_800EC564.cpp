// Script API: MTH vector blend / ratio / object-matrix natives. Packet D0264.
#include "LyN/lyn.h"                                   // MTH_tt_Vector3, MTH_tt_Matrix44, OBJ, MTH_M_VecCopy

extern "C" MTH_tt_Vector3* fn_8007E678();              // VM pop (vector pointer)
extern "C" float fn_8007F238();                        // VM pop (float)
extern "C" void fn_8007F298(float f);                  // VM push (float)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);        // VM push (vector)
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);       // dot(v, v)
extern "C" double fn_802B8440(double x);               // acos
extern "C" char* fn_8006D108(void* desc, long a, long b);   // object matrix block (+0 world, +0x40 second matrix)
extern "C" void* fn_800817F0();                        // current object (script context)
extern float lbl_8054DBB8;                             // frame step (time delta)

void MTH_Vec3ProjSegmentOnSegment(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3BlendRotate(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
float MTH_f32_Vec3Cos(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3Angle(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
void MTH_Matrix44InvertOrtho(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in);
extern "C" void fn_800EC5CC(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t);

extern "C" char* fn_800EC564(char* pc) {
    MTH_tt_Vector3* c = fn_8007E678();
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3 tmp;
    MTH_Vec3ProjSegmentOnSegment(&tmp, b, c);
    fn_8007F080(&tmp);
    return pc + 4;
}

void MTH_VecBlend_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, MTH_tt_Vector3* out) {
    fn_800EC5CC(out, a, b, t);
}

extern "C" void fn_800EC5CC(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t) {
    register float* d = (float*)dst;
    register const float* pa = (const float*)a;
    register const float* pb = (const float*)b;
    register float tr = t;
    if (t < 0.0f) {
        register float q, p;
        asm {
            psq_l p, 0(pa), 0, 0
            psq_l q, 8(pa), 1, 0
            psq_st p, 0(d), 0, 0
            psq_st q, 8(d), 1, 0
        }
        return;
    }
    if (t > 1.0f) {
        register float q, p;
        asm {
            psq_l p, 0(pb), 0, 0
            psq_l q, 8(pb), 1, 0
            psq_st p, 0(d), 0, 0
            psq_st q, 8(d), 1, 0
        }
        return;
    }
    register float one = 1.0f;
    register float p, x, q, y, s1, r;
    asm {
        fsubs s1, one, tr
        psq_l p, 0(pa), 0, 0
        lfs x, 8(pa)
        psq_l q, 0(pb), 0, 0
        ps_muls0 p, p, s1
        lfs y, 8(pb)
        fmuls x, x, s1
        ps_madds0 p, q, tr, p
        fmadds r, y, tr, x
        psq_st p, 0(d), 0, 0
        stfs r, 8(d)
    }
}

extern "C" char* fn_800EC63C(char* pc) {
    float t = fn_8007F238();
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* a = fn_8007E678();
    MTH_tt_Vector3 tmp;
    MTH_VecBlend_C(a, b, t, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

extern "C" char* fn_800EC6A0(char* pc) {
    float t = fn_8007F238();
    MTH_tt_Vector3* v1 = fn_8007E678();
    MTH_tt_Vector3* v2 = fn_8007E678();
    MTH_VecBlend_C(v2, v1, t * lbl_8054DBB8, v2);
    return pc + 4;
}

void MTH_VecBlendRotate_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, MTH_tt_Vector3* out) {
    MTH_Vec3BlendRotate(out, a, b, t);
}

extern "C" char* fn_800EC728(char* pc) {
    float t = fn_8007F238();
    MTH_tt_Vector3* v1 = fn_8007E678();
    MTH_tt_Vector3* v2 = fn_8007E678();
    MTH_tt_Vector3 tmp;
    MTH_VecBlendRotate_C(v2, v1, t, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

extern "C" void fn_800EC78C(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src, float t) {
    MTH_tt_Vector3 tmp;
    MTH_Vec3BlendRotate(&tmp, dst, src, t * lbl_8054DBB8);
    // own copy block with a register float (MTH_M_VecCopy hard-codes f0 and keeps compiler floats out of it)
    register float* d = (float*)dst;
    register float* s = (float*)&tmp;
    register float v;
    asm {
        psq_l v, 0(s), 0, 0
        psq_st v, 0(d), 0, 0
        psq_l v, 8(s), 1, 0
        psq_st v, 8(d), 1, 0
    }
}

extern "C" char* fn_800EC7E0(char* pc) {
    float t = fn_8007F238();
    MTH_tt_Vector3* src = fn_8007E678();
    MTH_tt_Vector3* dst = fn_8007E678();
    fn_800EC78C(dst, src, t);
    return pc + 4;
}

float MTH_FloatRatioGet_C(float a, float b, float c) {
    float d = b - a;
    if (d > 0.0f) {
        return (c - a) / d;
    }
    return 0.0f;
}

extern "C" char* fn_800EC858(char* pc) {
    float b;
    float c;
    float a;
    c = fn_8007F238();
    b = fn_8007F238();
    a = fn_8007F238();
    fn_8007F298(MTH_FloatRatioGet_C(a, b, c));
    return pc + 4;
}

void MTH_VecLocalToGlobal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_Matrix44Vec3Transform(b, (const MTH_tt_Matrix44*)fn_8006D108(o, 1, 1), a);
}

extern "C" char* fn_800EC900(char* pc) {
    MTH_tt_Vector3* v;
    void* obj;
    obj = fn_800817F0();
    v = fn_8007E678();
    MTH_tt_Vector3 tmp;
    MTH_VecLocalToGlobal_C((OBJ*)obj, v, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

extern "C" char* fn_800EC964(char* pc) {
    MTH_tt_Vector3* v;
    void* obj;
    obj = fn_800817F0();
    v = fn_8007E678();
    MTH_tt_Vector3 tmp;
    char* m = fn_8006D108(obj, 1, 1) + 0x40;
    MTH_Matrix44Vec3Transform(&tmp, (const MTH_tt_Matrix44*)m, v);
    fn_8007F080(&tmp);
    return pc + 4;
}

void MTH_VecGlobalToLocal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_tt_Matrix44 inv;
    MTH_Matrix44InvertOrtho(&inv, (const MTH_tt_Matrix44*)fn_8006D108(o, 1, 1));
    MTH_Matrix44Vec3Transform(b, &inv, a);
}

void MTH_Matrix44InvertOrtho(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in) {
    register float* o = (float*)out;
    register const float* i = (const float*)in;
    register float* t;
    register float a0;
    register float one = 1.0f;
    register float z = 0.0f;
    register float a1, a3, a4, a5, a6, a7, a8;
    asm {
        psq_l a5, 0x30(i), 0, 0
        addi t, o, 0x30
        psq_l a7, 0x0(i), 0, 0
        psq_l a1, 0x10(i), 0, 0
        ps_neg a8, a5
        lfs a0, 0x38(i)
        ps_merge00 a4, a7, a1
        psq_l a6, 0x8(i), 0, 0
        ps_merge11 a3, a7, a1
        psq_l a7, 0x20(i), 0, 0
        fneg a0, a0
        psq_st a3, 0x10(o), 0, 0
        ps_merge11 a3, a7, a7
        psq_l a5, 0x18(i), 0, 0
        psq_st a4, 0x0(o), 0, 0
        ps_merge00 a4, a6, a5
        psq_l a6, 0x28(i), 0, 0
        stfs z, 0xc(o)
        stfs z, 0x1c(o)
        stfs z, 0x2c(o)
        stfs one, 0x3c(o)
        psq_st a4, 0x20(o), 0, 0
        stfs a7, 0x8(o)
        stfs a3, 0x18(o)
        stfs a6, 0x28(o)
        stfs a0, 0x38(o)
        psq_st a8, 0x0(t), 0, 0
    }
    MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)t, out, (MTH_tt_Vector3*)t);
}

extern "C" char* fn_800ECA9C(char* pc) {
    MTH_tt_Vector3* v;
    void* obj;
    obj = fn_800817F0();
    v = fn_8007E678();
    MTH_tt_Vector3 tmp;
    MTH_VecGlobalToLocal_C((OBJ*)obj, v, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

extern "C" char* fn_800ECB0C(char* pc) {
    MTH_tt_Vector3* v;
    void* obj;
    obj = fn_800817F0();
    v = fn_8007E678();
    MTH_tt_Matrix44 inv;
    MTH_tt_Vector3 tmp;
    char* m = fn_8006D108(obj, 1, 1) + 0x40;
    MTH_Matrix44InvertOrtho(&inv, (const MTH_tt_Matrix44*)m);
    MTH_Matrix44Vec3Transform(&tmp, &inv, v);
    fn_8007F080(&tmp);
    return pc + 4;
}

float MTH_VecSqrNorm_C(MTH_tt_Vector3* v) {
    return fn_8001B77C(v);
}

extern "C" char* fn_800ECB80(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    fn_8007F298(MTH_VecSqrNorm_C(v));
    return pc + 4;
}

extern "C" char* fn_800ECBB8(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    v->z = 0.0f;
    fn_8007F298(MTH_VecSqrNorm_C(v));
    return pc + 4;
}

float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c) {
    return MTH_f32_Vec3Angle(a, b, c);
}

extern "C" char* fn_800ECBFC(char* pc) {
    MTH_tt_Vector3* b;
    MTH_tt_Vector3* c;
    MTH_tt_Vector3* a;
    c = fn_8007E678();
    b = fn_8007E678();
    a = fn_8007E678();
    fn_8007F298(MTH_f32_Vec3Angle(a, b, c));
    return pc + 4;
}

float MTH_VecAbsAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    float c = MTH_f32_Vec3Cos(a, b);
    if (c >= 1.0f) {
        return 0.0f;
    }
    if (c <= -1.0f) {
        return 3.1415927f;
    }
    return (float)fn_802B8440(c);
}

extern "C" char* fn_800ECCA4(char* pc) {
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* a = fn_8007E678();
    fn_8007F298(MTH_VecAbsAngle_C(a, b));
    return pc + 4;
}
