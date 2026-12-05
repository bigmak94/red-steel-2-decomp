// Script API: MTH float functions (_C) and their script-VM natives.
#include "LyN/lyn.h"

extern "C" float fn_8007F238();                 // VM pop (float)
extern "C" void fn_8007F298(float f);           // VM push (float)
extern "C" double fn_802B75C4(double x);        // libm-style double -> double (clamped input)
extern "C" double fn_802B8448(double a, double b);
extern "C" double fn_802B844C(double x);
extern "C" double fn_802B8454(double x);
extern "C" double fn_802B845C(double a, double b);
extern "C" double fn_802B8348(double x);
extern "C" float fn_80016250(float x);          // fabs
extern "C" float fn_80032FAC(float f);          // 1/sqrt
extern "C" int fn_802AE468();                   // rand()
float f32_Limit(float v, float lo, float hi);

float MTH_FloatATan2_C(float a, float b);
float MTH_FloatExp_C(float f);
float MTH_FloatLn_C(float f);
float MTH_FloatPow_C(float a, float b);
float MTH_FloatAbs_C(float f);
float MTH_FloatSign_C(float f);
float MTH_FloatSqrt_C(float f);
float MTH_FloatBlend_C(float a, float b, float t);
float MTH_FloatRand_C(float lo, float hi);
float MTH_FloatLimit_C(float v, float lo, float hi);
float MTH_FloatMin_C(float a, float b);
float MTH_FloatMax_C(float a, float b);

extern "C" char* fn_800ED5C4(char* pc) {
    float x = fn_8007F238();
    fn_8007F298((float)fn_802B75C4(f32_Limit(x, -1.0f, 1.0f)));
    return pc + 4;
}

float MTH_FloatATan2_C(float a, float b) {
    return fn_802B8448(a, b);
}

extern "C" char* fn_800ED630(char* pc) {
    float b = fn_8007F238();
    float a = fn_8007F238();
    fn_8007F298(MTH_FloatATan2_C(a, b));
    return pc + 4;
}

float MTH_FloatExp_C(float f) {
    return fn_802B844C(f);
}

extern "C" char* fn_800ED6B0(char* pc) {
    float x = fn_8007F238();
    fn_8007F298(MTH_FloatExp_C(x));
    return pc + 4;
}

float MTH_FloatLn_C(float f) {
    return fn_802B8454(f);
}

extern "C" char* fn_800ED710(char* pc) {
    float x = fn_8007F238();
    fn_8007F298(MTH_FloatLn_C(x));
    return pc + 4;
}

extern "C" char* fn_800ED74C(char* pc) {
    float x = fn_8007F238();
    fn_8007F298((float)fn_802B8348(x));
    return pc + 4;
}

float MTH_FloatPow_C(float a, float b) {
    return fn_802B845C(a, b);
}

extern "C" char* fn_800ED7AC(char* pc) {
    float b = fn_8007F238();
    float a = fn_8007F238();
    fn_8007F298(MTH_FloatPow_C(a, b));
    return pc + 4;
}

float MTH_FloatAbs_C(float f) {
    return fn_80016250(f);
}

extern "C" char* fn_800ED80C(char* pc) {
    float x = fn_8007F238();
    fn_8007F298(MTH_FloatAbs_C(x));
    return pc + 4;
}

extern "C" char* fn_800ED854(char* pc) {
    float x = fn_8007F238();
    fn_8007F298(MTH_FloatSign_C(x));
    return pc + 4;
}

// Defined after its caller on purpose: the original calls it out of line (bl).
// NONMATCHING: 0% target is fsel (branchless) with no frsp; the ternary compiles to a branch (logic verified)
float MTH_FloatSign_C(float f) {
    return f >= 0.0f ? 1.0f : -1.0f;
}

extern "C" char* fn_800ED8D8(char* pc) {
    float x = fn_8007F238();
    fn_8007F298(MTH_FloatSqrt_C(x));
    return pc + 4;
}

// Defined after its caller on purpose: the original calls it out of line (bl).
float MTH_FloatSqrt_C(float f) {
    float r = 0.0f;
    if (f > 0.0f) r = f * fn_80032FAC(f);
    return r;
}

extern "C" char* fn_800ED938(char* pc) {
    float a, b, t;
    t = fn_8007F238();
    b = fn_8007F238();
    a = fn_8007F238();
    fn_8007F298(MTH_FloatBlend_C(a, b, t));
    return pc + 4;
}

// Defined after its caller on purpose: the original calls it out of line (bl).
// NONMATCHING: 19% target uses fsel for the t>=1 and t>=0 tests and a frsp; ours uses branches (logic verified)
float MTH_FloatBlend_C(float a, float b, float t) {
    float r = (1.0f - t) * a + b * t;
    float r1 = t >= 1.0f ? b : r;
    return t >= 0.0f ? r1 : a;
}

extern "C" char* fn_800EDA14(char* pc) {
    float hi = fn_8007F238();
    float lo = fn_8007F238();
    fn_8007F298(MTH_FloatRand_C(lo, hi));
    return pc + 4;
}

// Defined after its caller on purpose: the original calls it out of line (bl).
float MTH_FloatRand_C(float lo, float hi) {
    float r = (float)fn_802AE468() / 32767.0f;
    return r * (hi - lo) + lo;
}

float MTH_FloatLimit_C(float v, float lo, float hi) {
    return f32_Limit(v, lo, hi);
}

extern "C" char* fn_800EDA64(char* pc) {
    float v, lo, hi;
    hi = fn_8007F238();
    lo = fn_8007F238();
    v = fn_8007F238();
    fn_8007F298(MTH_FloatLimit_C(v, lo, hi));
    return pc + 4;
}

// NONMATCHING: 0% target is fsel on (b-a) with a frsp; ours is a branch (logic verified)
float MTH_FloatMin_C(float a, float b) {
    return (b - a) >= 0.0f ? a : b;
}

// NONMATCHING: 77% the inlined Min is a branch here (see MTH_FloatMin_C), target uses fsel (logic verified)
extern "C" char* fn_800EDAD4(char* pc) {
    float b = fn_8007F238();
    float a = fn_8007F238();
    fn_8007F298(MTH_FloatMin_C(a, b));
    return pc + 4;
}

// NONMATCHING: 0% target is fsel on (a-b) with a frsp; ours is a branch (logic verified)
float MTH_FloatMax_C(float a, float b) {
    return (a - b) >= 0.0f ? a : b;
}
