// Script API: IO (joystick MotionPlus state / speeds / rotation / zero-play natives and their _C functions),
// 0x800800A0-0x8008059C. Natives pop their arguments last first, call the _C function (or the input layer
// directly) and return pc + 4. Matrix and vector results are pushed onto the script VM stack.
#include "LyN/lyn.h"

// script VM stack (IO_8007ECEC.cpp, IO_8007F18C.cpp, IO_8008059C.cpp)
extern "C" long fn_8007E2C0();                          // pop long
extern "C" float fn_8007F238();                         // pop float
extern "C" void fn_8007E434(long v);                    // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);         // push vector
extern "C" void fn_8007F298(float f);                   // push float
extern "C" void fn_8008059C(MTH_tt_Vector3* out);       // pop vector (IO_8008059C.cpp)
extern "C" void fn_80036CC0(void* dst, void* src);      // 4x4 matrix copy (other file)
extern char* lbl_8054DE18;                              // VM stack data
extern char** lbl_8054DE1C;                             // VM stack: pointer per slot
extern long lbl_8054DE20;                               // VM stack: byte offset of the top
extern long lbl_8054DE24;                               // VM stack: slot count

// input layer (IO_80029728.cpp, IO_80029ED0.cpp)
extern "C" void fn_80029D38(long pad);
extern "C" long fn_80029D98(long pad);
extern "C" void fn_80029DE8(long pad, MTH_tt_Vector3* out);
extern "C" void fn_80029E5C(long pad, MTH_tt_Vector3* out);
extern "C" void fn_80029ED0(long pad, MTH_tt_Vector3* out);
extern "C" void fn_80029F80(long pad);
extern "C" void fn_80029FD4(long pad, long flag);
extern "C" long fn_8002A04C(long pad);
extern "C" float fn_8002A0B0(long pad);
extern "C" void fn_8002A108(long pad, float v);
extern "C" void fn_8002A160(long pad);
extern "C" void fn_8002A1A8(long pad, long flag);
extern "C" long fn_8002A1AC(long pad);
extern "C" void fn_8002A1B4(long pad, MTH_tt_Vector3* out);
extern "C" void fn_8002A1C8(long pad, MTH_tt_Vector3* v);

// 3x3 row-major -> 4x4 homogeneous matrix (the paired-single loads are the target's own code)
extern "C" void fn_80080200(MTH_tt_Matrix44* m, float* s);
// pushes a 4x4 matrix onto the script VM stack; defined after its callers (out of address order)
extern "C" void fn_80080290(MTH_tt_Matrix44* m);

extern "C" char* fn_800800A0(char* pc) {
    fn_80029D38(fn_8007E2C0());
    return pc + 4;
}

long IO_JoystickMotionPlusStateGet_C(long pad) { return fn_80029D98(pad); }

extern "C" char* fn_800800D8(char* pc) {
    fn_8007E434(IO_JoystickMotionPlusStateGet_C(fn_8007E2C0()));
    return pc + 4;
}

void IO_JoystickMotionPlusSpeedsGet_C(long pad, MTH_tt_Vector3* out) { fn_80029DE8(pad, out); }

extern "C" char* fn_80080114(char* pc) {
    MTH_tt_Vector3 v;
    IO_JoystickMotionPlusSpeedsGet_C(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* fn_80080154(char* pc) {
    MTH_tt_Vector3 v;
    fn_80029E5C(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

void IO_JoystickMotionPlusRotationGetM44_C(long pad, MTH_tt_Matrix44* m) {
    float r[9];
    fn_80029ED0(pad, (MTH_tt_Vector3*)r);
    r[2] = -r[2];
    r[5] = -r[5];
    r[6] = -r[6];
    r[7] = -r[7];
    fn_80080200(m, r);
}

// 3x3 (9 floats from fn_80029ED0) -> 4x4 matrix; hand-written paired-single asm function (never inlined).
// Convention: s holds three consecutive rows and they stay rows (m[i][j] = s[3*i + j], no transpose); column 3 and
// the translation row 3 are set to (0, 0, 0, 1). m may alias s.
#ifndef RS2_NATIVE
extern "C" asm void fn_80080200(MTH_tt_Matrix44* m, float* s) {
    nofralloc
    psq_l f1, 0x0(r4), 0, 0
    psq_l f3, 0xc(r4), 0, 0
    ps_sub f0, f1, f1
    psq_l f2, 0x8(r4), 1, 0
    psq_l f4, 0x14(r4), 1, 0
    psq_l f6, 0x20(r4), 1, 0
    ps_merge00 f2, f2, f0
    psq_st f1, 0x0(r3), 0, 0
    ps_merge00 f1, f6, f0
    psq_l f5, 0x18(r4), 0, 0
    ps_merge00 f4, f4, f0
    psq_st f2, 0x8(r3), 0, 0
    ps_merge01 f6, f0, f6
    psq_st f3, 0x10(r3), 0, 0
    psq_st f4, 0x18(r3), 0, 0
    psq_st f5, 0x20(r3), 0, 0
    psq_st f1, 0x28(r3), 0, 0
    psq_st f0, 0x30(r3), 0, 0
    psq_st f6, 0x38(r3), 0, 0
    blr
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions (random data, also
// with output = input): identical.
extern "C" void fn_80080200(MTH_tt_Matrix44* m, float* s) {
    float t[9];
    for (int n = 0; n < 9; n++) {
        t[n] = s[n];
    }
    for (int i = 0; i < 3; i++) {
        m->m[i][0] = t[3 * i];
        m->m[i][1] = t[3 * i + 1];
        m->m[i][2] = t[3 * i + 2];
        m->m[i][3] = 0.0f;
    }
    m->m[3][0] = 0.0f;
    m->m[3][1] = 0.0f;
    m->m[3][2] = 0.0f;
    m->m[3][3] = 1.0f;
}
#endif

extern "C" char* fn_80080250(char* pc) {
    MTH_tt_Matrix44 m;
    IO_JoystickMotionPlusRotationGetM44_C(fn_8007E2C0(), &m);
    fn_80080290(&m);
    return pc + 4;
}

extern "C" char* fn_800802F0(char* pc) {
    MTH_tt_Matrix44 m;
    float r[9];
    fn_80029ED0(fn_8007E2C0(), (MTH_tt_Vector3*)r);
    fn_80080200(&m, r);
    fn_80080290(&m);
    return pc + 4;
}

// Defined after its callers fn_80080250 / fn_800802F0 (bl in the target, not inlined there).
extern "C" void fn_80080290(MTH_tt_Matrix44* m) {
    fn_80036CC0(lbl_8054DE18 + lbl_8054DE20, m);
    lbl_8054DE1C[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE20 += 0x40;
}

extern "C" char* fn_8008033C(char* pc) {
    fn_80029F80(fn_8007E2C0());
    return pc + 4;
}

void IO_JoystickMotionPlusZeroPlayEnable_C(long pad, long flag) { fn_80029FD4(pad, flag); }

extern "C" char* fn_80080374(char* pc) {
    long flag = fn_8007E2C0();
    long pad = fn_8007E2C0();
    IO_JoystickMotionPlusZeroPlayEnable_C(pad, flag);
    return pc + 4;
}

long IO_JoystickMotionPlusZeroPlayIsEnable_C(long pad) { return fn_8002A04C(pad); }

extern "C" char* fn_800803B8(char* pc) {
    fn_8007E434(IO_JoystickMotionPlusZeroPlayIsEnable_C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_800803F0(char* pc) {
    fn_8007F298(fn_8002A0B0(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_80080428(char* pc) {
    float v = fn_8007F238();
    long pad = fn_8007E2C0();
    fn_8002A108(pad, v);
    return pc + 4;
}

extern "C" char* fn_80080470(char* pc) {
    fn_8002A160(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800804A4(char* pc) {
    long flag = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_8002A1A8(pad, flag);
    return pc + 4;
}

extern "C" char* fn_800804E4(char* pc) {
    fn_8007E434(fn_8002A1AC(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_8008051C(char* pc) {
    MTH_tt_Vector3 v;
    fn_8002A1B4(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* fn_8008055C(char* pc) {
    MTH_tt_Vector3 v;
    fn_8008059C(&v);
    fn_8002A1C8(fn_8007E2C0(), &v);
    return pc + 4;
}
