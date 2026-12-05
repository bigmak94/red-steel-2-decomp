// Script API: IO (joystick sensors, rumble, pointer samples) _C functions and their script-VM natives,
// 0x8007F684-0x8007FBE0. Each native pops its arguments from the script VM stack (last argument first),
// calls the _C function (inlined when it is defined just above) and pushes the result (or a vector).
#include "LyN/lyn.h"

// script VM stack (IO_8007ECEC.cpp, other files)
extern "C" long fn_8007E2C0();                       // pop long
extern "C" float fn_8007F238();                      // pop float
extern "C" void fn_8007E434(long v);                 // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);      // push vector (later in this TU)

// input layer (IO_80028C14.cpp, IO_80029728.cpp, IO_80029ED0.cpp)
extern "C" long fn_80028FD4(long pad, long flag);
extern "C" long fn_80029054(long pad, long flag);
extern "C" long fn_80029658(long pad);
extern "C" long fn_80029660(long pad);
extern "C" void fn_80029114(long pad, MTH_tt_Vector3* out, long flag);
extern "C" long fn_80029D98(long pad);
extern "C" void fn_80029ED0(long pad, MTH_tt_Vector3* out);
extern "C" void fn_80029180(long pad, float a, long flag, float b);
extern "C" void fn_8002923C(long pad, float a, long kind, float b);
extern "C" long fn_80029300(long pad);
extern "C" void fn_8002934C(long pad, long idx, long flag, MTH_tt_Vector3* out, long one);
extern "C" void fn_8002940C(long pad, long idx, long flag, MTH_tt_Vector3* out, long one);
extern "C" void fn_800294C0(long pad, long idx, MTH_tt_Vector3* out, long one);
extern "C" long fn_80029578(long pad, long idx, long flag);
extern "C" void fn_80029720(long pad, long value);
extern "C" float sqrtf(float x);

long IO_JoystickDPDValidGet_C(long pad) { return fn_80028FD4(pad, 1); }

extern "C" char* fn_8007F68C(char* pc) {
    fn_8007E434(IO_JoystickDPDValidGet_C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_8007F6C8(char* pc) {
    fn_8007E434(fn_80029054(fn_8007E2C0(), 1));
    return pc + 4;
}

extern "C" char* fn_8007F704(char* pc) {
    fn_8007E434(fn_80029660(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_8007F73C(char* pc) {
    fn_8007E434(fn_80029054(fn_8007E2C0(), 1));
    return pc + 4;
}

extern "C" char* fn_8007F778(char* pc) {
    MTH_tt_Vector3 v;
    fn_80029114(fn_8007E2C0(), &v, 1);
    fn_8007F080(&v);
    return pc + 4;
}

// Perpendicular of the pad's second basis vector in the XY plane, normalised; (1, 0) when it is zero.
// Pads that are not active (or have no sample) give the non-active vector from fn_80029114.
// The square root is the engine's inline one (frsqrte + one Newton step, 0 for a non-positive argument);
// the Newton step is an asm block, its register variables declared in the order r, rr, half, three.
extern "C" void fn_8007F7BC(long pad, MTH_tt_Vector3* out) {
    if (fn_80029D98(pad) != 0) {
        MTH_tt_Vector3 basis[3];
        fn_80029ED0(pad, basis);
        if (basis[1].x != 0.0f || basis[1].y != 0.0f) {
            register float len2 = basis[1].x * basis[1].x + basis[1].y * basis[1].y;
            register float len = 0.0f;
            if (len2 > 0.0f) {
                register float r;
                register float rr;
                register float half = 0.5f;
                register float three = 3.0f;
                asm {
                    frsqrte r, len2
                    fmuls rr, r, r
                    fmuls r, r, half
                    fnmsubs rr, rr, len2, three
                    fmuls r, rr, r
                    fmuls len, len2, r
                }
            }
            float inv = 1.0f / len;
            out->x = basis[1].y * inv;
            out->y = -basis[1].x * inv;
        } else {
            out->x = 1.0f;
            out->y = 0.0f;
        }
    } else {
        fn_80029114(pad, out, 1);
    }
    out->z = 0.0f;
}

extern "C" char* fn_8007F8B0(char* pc) {
    MTH_tt_Vector3 v;
    fn_8007F7BC(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

void IO_JoystickRumbleSet_C(long pad, long flag, float a, float b) { fn_80029180(pad, a, flag, b); }

extern "C" char* fn_8007F8F4(char* pc) {
    float a;
    float b;
    b = fn_8007F238();
    a = fn_8007F238();
    long flag = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_80029180(pad, a, flag, b);
    return pc + 4;
}

void IO_JoystickWiimoteSensibilitySet_C(long pad, long flag, float a, float b) { fn_8002923C(pad, a, flag, b); }

extern "C" char* fn_8007F960(char* pc) {
    float b = fn_8007F238();
    float a = fn_8007F238();
    long flag = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_8002923C(pad, a, flag, b);
    return pc + 4;
}

long IO_JoystickSampleNumberGet_C(long pad) { return fn_80029300(pad); }

extern "C" char* fn_8007F9CC(char* pc) {
    fn_8007E434(IO_JoystickSampleNumberGet_C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_8007FA04(char* pc) {
    MTH_tt_Vector3 v;
    long c = fn_8007E2C0();
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_8002934C(a, b, c, &v, 1);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* fn_8007FA60(char* pc) {
    MTH_tt_Vector3 v;
    long c = fn_8007E2C0();
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_8002940C(a, b, c, &v, 1);
    fn_8007F080(&v);
    return pc + 4;
}

void IO_JoystickPointerSampleGet_C(long pad, long idx, MTH_tt_Vector3* out) { fn_800294C0(pad, idx, out, 1); }

extern "C" char* fn_8007FAC4(char* pc) {
    MTH_tt_Vector3 v;
    long idx = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_800294C0(pad, idx, &v, 1);
    fn_8007F080(&v);
    return pc + 4;
}

long IO_JoystickPointerStateSampleGet_C(long pad, long idx) { return fn_80029578(pad, idx, 1); }

extern "C" char* fn_8007FB1C(char* pc) {
    long idx = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_8007E434(IO_JoystickPointerStateSampleGet_C(pad, idx));
    return pc + 4;
}

long IO_JoystickTypeGet_C(long pad) { return fn_80029658(pad); }

extern "C" char* fn_8007FB68(char* pc) {
    fn_8007E434(IO_JoystickTypeGet_C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_8007FBA0(char* pc) {
    long value = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_80029720(pad, value);
    return pc + 4;
}
