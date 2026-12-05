// Script API: MTH vector and float helpers (rotate, distance, round, trig, script natives). Packet D0179.
#include "LyN/lyn.h"                                   // MTH_tt_Vector3, MTH_M_VecCopy

extern "C" MTH_tt_Vector3* fn_8007E678();              // VM pop (vector pointer)
extern "C" float fn_8007F238();                        // VM pop (float)
extern "C" void fn_8007F298(float f);                  // VM push (float)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);        // VM push (vector)
extern "C" void fn_8007E434(long v);                   // VM push (long)
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b);   // out = a - b
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);       // dot(v, v)
extern "C" float PSVECMag(MTH_tt_Vector3* v);          // SDK vector length
extern "C" float fn_80016250(float f);                 // fabsf
extern "C" float fn_800D65D8(float f);                 // 1/f, 0 when f == 0
extern "C" long fn_800A30AC(float f);
extern "C" float fn_8003834C(float f);                 // sin core
extern "C" double fn_802B8440(double x);               // acos (tail call)
extern "C" double fn_802B8444(double x);               // asin (tail call)
extern "C" double fn_802B75C4(double x);               // atan
extern "C" double tan(double x);
extern "C" float fn_800ECD38(float x, float period);
extern "C" void fn_800ECE44(MTH_tt_Vector3* v, float step);
float f32_Limit(float x, float lo, float hi);
float f32_Round(float a, float b);
void MTH_Vec3Rotate(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src, float angle, const MTH_tt_Vector3* axis);
void MTH_Vec3InCone(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, MTH_tt_Vector3* b, float angle);

void MTH_VecRotate_C(MTH_tt_Vector3* v, float angle, MTH_tt_Vector3* axis, MTH_tt_Vector3* out) {
    MTH_Vec3Rotate(out, v, fn_800ECD38(angle, 6.2831855f), axis);
}

// Wraps x into (0, period): returns the remainder when it is strictly inside, else 0.
extern "C" float fn_800ECD38(float x, float period) {
    long n = (long)(x / period);
    n = (x >= 0.0f) ? n : n - 1;
    float r = x - period * (float)n;
    if (r <= 0.0f || r >= period) return 0.0f;
    return r;
}

// VM pointer-stack pop (the body of fn_8007E678) written out: the target inlines it at the third pop here.
extern long lbl_8054DE20;
extern long lbl_8054DE24;
extern MTH_tt_Vector3** lbl_8054DE1C;

// NONMATCHING: 99% register allocation of the axis and v locals (logic verified)
// The VM pointer pop (body of fn_8007E678) is written out: the target inlines it at the third pop.
extern "C" char* fn_800ECDAC(char* pc) {
    MTH_tt_Vector3 out;
    MTH_tt_Vector3 v;
    MTH_tt_Vector3* axis;
    float angle;
    axis = fn_8007E678();
    angle = fn_8007F238();
    long sp = lbl_8054DE20;
    lbl_8054DE20 = sp - 12;
    long c = lbl_8054DE24 - 1;
    MTH_tt_Vector3** base = lbl_8054DE1C;
    lbl_8054DE24 = c;
    MTH_M_VecCopy(&v, base[c]);
    MTH_Vec3Rotate(&out, &v, fn_800ECD38(angle, 6.2831855f), axis);
    fn_8007F080(&out);
    return pc + 4;
}

extern "C" void fn_800ECE44(MTH_tt_Vector3* v, float step) {
    v->x = f32_Round(v->x, step);
    v->y = f32_Round(v->y, step);
    v->z = f32_Round(v->z, step);
}

// Rounds a to a multiple of b (half-step rule with 0.5 threshold), keeping the sign of a.
float f32_Round(float a, float b) {
    float x = fn_80016250(a);
    long n = (long)(x * fn_800D65D8(b));
    float rem;
    float m;
    m = (float)n * b;
    rem = x - m;
    if (rem > 0.5f * b) m = m + b;
    float neg = -m;
    return (float)__fsel(a, m, neg);
}

extern "C" char* fn_800ECF78(char* pc) {
    float step = fn_8007F238();
    fn_800ECE44(fn_8007E678(), step);
    return pc + 4;
}

extern "C" char* fn_800ECFC0(char* pc) {
    float angle = fn_8007F238();
    MTH_tt_Vector3* p1 = fn_8007E678();
    MTH_tt_Vector3* p2 = fn_8007E678();
    MTH_tt_Vector3 out;
    MTH_Vec3InCone(&out, p2, p1, fn_800ECD38(angle, 6.2831855f));
    fn_8007F080(&out);
    return pc + 4;
}

float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, a, b);
    return PSVECMag(&d);
}

extern "C" char* fn_800ED078(char* pc) {
    MTH_tt_Vector3* x = fn_8007E678();
    MTH_tt_Vector3* y = fn_8007E678();
    fn_8007F298(MTH_VecDistance_C(y, x));
    return pc + 4;
}

float MTH_VecSqrDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, a, b);
    return fn_8001B77C(&d);
}

extern "C" char* fn_800ED100(char* pc) {
    MTH_tt_Vector3* x = fn_8007E678();
    MTH_tt_Vector3* y = fn_8007E678();
    fn_8007F298(MTH_VecSqrDistance_C(y, x));
    return pc + 4;
}

long MTH_FloatNullEpsilon_C(float f) {
    return fn_80016250(f) <= 0.0001f;
}

extern "C" char* fn_800ED188(char* pc) {
    fn_8007E434(MTH_FloatNullEpsilon_C(fn_8007F238()));
    return pc + 4;
}

extern "C" char* fn_800ED1D4(char* pc) {
    fn_8007E434(fn_800A30AC(fn_8007F238()));
    return pc + 4;
}

long MTH_FloatNullToler_C(float a, float b) {
    float fb = fn_80016250(b);
    float fa = fn_80016250(a);
    return fa <= fb;
}

extern "C" char* fn_800ED260(char* pc) {
    float a = fn_8007F238();
    float b = fn_8007F238();
    float fa = fn_80016250(a);
    float fb = fn_80016250(b);
    fn_8007E434(fb <= fa);
    return pc + 4;
}

extern "C" char* fn_800ED2D4(char* pc) {
    float angle = fn_8007F238();
    fn_8007F298((float)tan(fn_800ECD38(angle, 6.2831855f)));
    return pc + 4;
}

float MTH_FloatSin_C(float a) {
    float r = fn_800ECD38(a, 6.2831855f);
    if (r < 0.0f) return -fn_8003834C(-r);
    return fn_8003834C(r);
}

extern "C" char* fn_800ED35C(char* pc) {
    float a = fn_8007F238();
    fn_8007F298(MTH_FloatSin_C(a));
    return pc + 4;
}

// Engine fast cosine: angle wrapped to [0, 2pi), folded by quadrant onto a Taylor-style polynomial in x^2 on
// [0, pi/2]. The original keeps the accumulator r in one register (no live-range splitting): opt_lifetimes off.
// NONMATCHING: 98.0% FPR numbering of the k constants and x (logic verified block by block)
#pragma push
#pragma opt_lifetimes off
float MTH_FloatCos_C(float a) {
    float r, t, x, k1, k2, k5, k3, k4, u;
    t = fn_800ECD38(a, 6.2831855f);
    x = t; if (x < 0.0f) x = -x;
    r = -0.0000002605f; k1 = 0.0000247609f; k2 = 0.0013888397f; k3 = 0.04166664f; k4 = 0.5f; k5 = 1.0f;
    if (x <= 3.1415927f) {
      if (x <= 1.5707964f) {
        u = x * x; r = r * u + k1; r = r * u - k2; r = r * u + k3; r = r * u - k4; r = r * u + k5;
      } else {
        u = 1.5707964f - (x - 1.5707964f); u = u * u; r = r * u + k1; r = r * u - k2; r = r * u + k3; r = r * u - k4; r = r * u + k5; r = -r;
      }
    } else if (x < 4.712389f) {
        u = x - 3.1415927f; u = u * u; r = r * u + k1; r = r * u - k2; r = r * u + k3; r = r * u - k4; r = r * u + k5; r = -r;
    } else {
        u = 1.5707964f - (x - 4.712389f); u = u * u; r = r * u + k1; r = r * u - k2; r = r * u + k3; r = r * u - k4; r = r * u + k5;
    }
    return r;
}
#pragma pop

extern "C" char* fn_800ED49C(char* pc) {
    fn_8007F298(MTH_FloatCos_C(fn_8007F238()));
    return pc + 4;
}

extern "C" char* fn_800ED4D4(char* pc) {
    float a = fn_8007F238();
    fn_8007F298((float)fn_802B8444(f32_Limit(a, -1.0f, 1.0f)));
    return pc + 4;
}

float MTH_FloatACos_C(float a) {
    return (float)fn_802B8440(f32_Limit(a, -1.0f, 1.0f));
}

extern "C" char* fn_800ED54C(char* pc) {
    float a = fn_8007F238();
    fn_8007F298((float)fn_802B8440(f32_Limit(a, -1.0f, 1.0f)));
    return pc + 4;
}

float MTH_FloatATan_C(float a) {
    return (float)fn_802B75C4(f32_Limit(a, -1.0f, 1.0f));
}
