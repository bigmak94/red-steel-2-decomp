// pscheck selftest: copy of MTH_Vec3BlendRotate (src/LyN/MTH/MTH_8003A620.cpp), one of the two functions
// GitHub issue #5 names.
// Shapes: an asm block in the MIDDLE of a long C++ function that calls nine other functions (the harness
// gives both versions the same deterministic stand-ins for them, built from the prototypes below), a
// vector-copy MACRO with asm that is used three times (its alternative is a second #define), physical
// registers, ps_sum0 with two different source registers, and the CodeWarrior intrinsic __fsel in C code.
#include "LyN/lyn.h"

extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);      // normalise
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);  // out = in * s
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3Angle(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* ref);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);       // v = (x, y, z)
extern "C" void fn_800381D8(MTH_tt_Matrix44* m, const MTH_tt_Vector3* axis, float angle);  // rotation matrix about axis
int MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);

// Vector copy through f1 (first pair) and f0 (second pair), the register order of the engine's copies in this function.
#ifdef __MWERKS__
#define BR_VEC_COPY(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); asm { psq_l f1, 0(_s), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f1, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0 } }
#else
// PORT NOTE: plain C form of the paired-single macro above (tools/pscheck).
#define BR_VEC_COPY(d, s) { MTH_tt_Vector3 _t = *(s); *(d) = _t; }
#endif

// Blend of the directions a and b by t (clamped to [0, 1]): the direction turns by t of the angle between them and
// the length interpolates between |a| and |b|. Null inputs pass the other one through.
void MTH_Vec3BlendRotate(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t) {
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    int done = 0;
    if (MTH_b_Vec3NullEpsilon(a, 0.0000001f)) {
        BR_VEC_COPY(out, b);
        done = 1;
    }
    if (MTH_b_Vec3NullEpsilon(b, 0.0000001f)) {
        BR_VEC_COPY(out, a);
        done = 1;
    }
    if (!done) {
        MTH_tt_Vector3 tmp;
        MTH_Vec3CrossProduct(&tmp, a, b);
        if (MTH_b_Vec3NullEpsilon(&tmp, 0.00001f)) {
            if (MTH_f32_Vec3DotProduct(a, b) > 0.0f) {
                BR_VEC_COPY(out, a);
                done = 1;
            } else {
                fn_80017540(&tmp, 0.0f, a->z, -a->y);
                if (MTH_b_Vec3NullEpsilon(&tmp, 0.001f)) {
                    fn_80017540(&tmp, -a->z, 0.0f, a->x);
                }
            }
        }
        if (!done) {
            fn_80033584(&tmp, &tmp);
            float ang = t * MTH_f32_Vec3Angle(a, b, &tmp);
            MTH_tt_Matrix44 m;
            fn_800381D8(&m, &tmp, ang);
#ifdef __MWERKS__
            register const MTH_tt_Vector3* av = a;
            register MTH_tt_Vector3* ov = out;
            register const float* mp = &m.m[0][0];
            asm {
                psq_l f4, 0(av), 0, 0
                psq_l f1, 0(mp), 0, 0
                psq_l f3, 8(av), 1, 0
                ps_muls0 f0, f1, f4
                psq_l f1, 0x10(mp), 0, 0
                ps_madds1 f2, f1, f4, f0
                psq_l f1, 0x20(mp), 0, 0
                ps_madds0 f0, f1, f3, f2
                psq_st f0, 0(ov), 0, 0
                psq_l f2, 8(mp), 1, 0
                psq_l f0, 0x18(mp), 1, 0
                ps_merge00 f1, f2, f0
                psq_l f0, 0x28(mp), 1, 0
                ps_mul f2, f4, f1
                ps_mul f1, f3, f0
                ps_sum0 f0, f2, f0, f2
                ps_add f0, f1, f0
                psq_st f0, 8(ov), 1, 0
            }
#else
            // PORT NOTE: plain C form of the paired-single code above (tools/pscheck): out = a * m (3x3).
            float ax = a->x, ay = a->y, az = a->z;
            out->x = m.m[0][0] * ax + m.m[1][0] * ay + m.m[2][0] * az;
            out->y = m.m[0][1] * ax + m.m[1][1] * ay + m.m[2][1] * az;
            out->z = m.m[0][2] * ax + m.m[1][2] * ay + m.m[2][2] * az;
#endif
        }
    }
    float la = PSVECMag(a);
    float lb = PSVECMag(b);
    if (!MTH_b_Vec3NullEpsilon(out, 0.0000001f)) {
        float x = (float)__fsel(t - 1.0f, lb, (1.0f - t) * la + lb * t);
        float len = (float)__fsel(t, x, la);
        fn_80033584(out, out);
        fn_80015FD4(out, out, len);
    } else {
        fn_80017540(out, 0.0f, 0.0f, 0.0f);
    }
}
