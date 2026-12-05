// Script API: IO (joystick MotionPlus dir / acc / dpd revise parameters) _C functions and their script-VM natives,
// plus the script-stack vector / matrix pops used by them, 0x8008059C-0x800809AC.
// Natives pop their arguments last first, call the _C function (inlined: defined just above) and return pc + 4.
#include "LyN/lyn.h"

// script VM stack (IO_8007ECEC.cpp, IO_8007F18C.cpp)
extern "C" long fn_8007E2C0();                       // pop long
extern "C" float fn_8007F238();                      // pop float
extern "C" void fn_8007E434(long v);                 // push long
extern "C" void fn_8007F298(float f);                // push float
extern "C" void fn_8007F080(MTH_tt_Vector3* v);      // push vector
extern char** lbl_8054DE1C;                          // VM stack: pointer per slot
extern long lbl_8054DE20;                            // VM stack: byte offset of the top
extern long lbl_8054DE24;                            // VM stack: slot count

// input layer (IO_80029ED0.cpp, IO_8002A698.cpp and others)
extern "C" void fn_8002A1CC(long pad);
extern "C" void fn_8002A1D0(long pad, long flag);
extern "C" long fn_8002A248(long pad);
extern "C" void fn_8002A304(long pad, float v);
extern "C" float fn_8002A2AC(long pad);
extern "C" void fn_8002A35C(long pad);
extern "C" void fn_8002A3A4(long pad, const float* src);
extern "C" void fn_8002A444(long pad, long flag);
extern "C" long fn_8002A4BC(long pad);
extern "C" void fn_8002A520(long pad, float* p);
extern "C" void fn_8002A57C(long pad, float* p);
extern "C" void fn_8002A5D8(long pad);
extern "C" void fn_8002A620(long pad, long flag);
extern "C" long fn_8002A698(long pad);

extern "C" void fn_80036CC0(void* dst, void* src);   // 4x4 matrix copy (other file)

// pop the top 12-byte vector of the script stack into out
extern "C" void fn_8008059C(MTH_tt_Vector3* out) {
    lbl_8054DE20 -= 12;
    lbl_8054DE24 -= 1;
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)lbl_8054DE1C[lbl_8054DE24]);
}

extern "C" char* fn_800805D4(char* pc) { fn_8002A1CC(fn_8007E2C0()); return pc + 4; }

void IO_JoystickMotionPlusDirReviseEnable_C(long pad, long flag) { fn_8002A1D0(pad, flag); }

extern "C" char* fn_8008060C(char* pc) {
    long pad = fn_8007E2C0();
    long flag = fn_8007E2C0();
    IO_JoystickMotionPlusDirReviseEnable_C(pad, flag);
    return pc + 4;
}

long IO_JoystickMotionPlusDirReviseIsEnable_C(long pad) { return fn_8002A248(pad); }

extern "C" char* fn_80080654(char* pc) {
    fn_8007E434(IO_JoystickMotionPlusDirReviseIsEnable_C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_8008068C(char* pc) { fn_8007F298(fn_8002A2AC(fn_8007E2C0())); return pc + 4; }

void IO_JoystickMotionPlusDirReviseParamSet_C(long pad, float v) { fn_8002A304(pad, v); }

extern "C" char* fn_800806C8(char* pc) {
    float v = fn_8007F238();
    long pad = fn_8007E2C0();
    IO_JoystickMotionPlusDirReviseParamSet_C(pad, v);
    return pc + 4;
}

extern "C" char* fn_80080710(char* pc) { fn_8002A35C(fn_8007E2C0()); return pc + 4; }

// Matrix pop + call of fn_80080744 (bl in the target): fn_80080744 is defined after this caller
// so the compiler does not inline it here.
extern "C" void fn_80080744(long pad, MTH_tt_Matrix44* m);

extern "C" char* fn_800807C8(char* pc) {
    MTH_tt_Matrix44 m;
    lbl_8054DE20 -= 0x40;
    lbl_8054DE24 -= 1;
    fn_80036CC0(&m, lbl_8054DE1C[lbl_8054DE24]);
    fn_80080744(fn_8007E2C0(), &m);
    return pc + 4;
}

// Builds a 3x3 from a 4x4 matrix (d = m0 m1 -m2 | m0 m4 -m5 | -m8 -m9 m10; slot 3 really loads m0, not m3,
// as the target does) and hands it to fn_8002A3A4. Out of address order on purpose: fn_800807C8 calls it (bl),
// so it is defined after its caller.
extern "C" void fn_80080744(long pad, MTH_tt_Matrix44* m) {
    float d[9];
    register float* s = (float*)m;
    register float* t = d;
    asm {
        psq_l f1, 0x8(s), 0, 0
        psq_l f4, 0x0(s), 0, 0
        psq_st f4, 0x0(t), 0, 0
        ps_merge00 f0, f1, f4
        psq_l f1, 0x10(s), 0, 0
        psq_st f1, 0x10(t), 0, 0
        psq_st f0, 0x8(t), 0, 0
        lfs f0, 0x14(t)
        psq_l f4, 0x28(s), 1, 0
        psq_l f1, 0x20(s), 0, 0
        fneg f2, f0
        psq_st f1, 0x18(t), 0, 0
        lfs f3, 0x8(t)
        lfs f1, 0x18(t)
        lfs f0, 0x1c(t)
        fneg f3, f3
        fneg f1, f1
        psq_st f4, 0x20(t), 1, 0
        fneg f0, f0
        stfs f3, 0x8(t)
        stfs f2, 0x14(t)
        stfs f1, 0x18(t)
        stfs f0, 0x1c(t)
    }
    fn_8002A3A4(pad, d);
}

void IO_JoystickMotionPlusAccReviseEnable_C(long pad, long flag) { fn_8002A444(pad, flag); }

extern "C" char* fn_80080830(char* pc) {
    long flag = fn_8007E2C0();
    long pad = fn_8007E2C0();
    IO_JoystickMotionPlusAccReviseEnable_C(pad, flag);
    return pc + 4;
}

long IO_JoystickMotionPlusAccReviseIsEnable_C(long pad) { return fn_8002A4BC(pad); }

extern "C" char* fn_80080874(char* pc) {
    fn_8007E434(IO_JoystickMotionPlusAccReviseIsEnable_C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_800808AC(char* pc) {
    MTH_tt_Vector3 v;
    long pad = fn_8007E2C0();
    fn_8002A520(pad, (float*)&v);
    fn_8007F080(&v);
    return pc + 4;
}

void IO_JoystickMotionPlusAccReviseParamSet_C(long pad, MTH_tt_Vector3* v) { fn_8002A57C(pad, (float*)v); }

extern "C" char* fn_800808F0(char* pc) {
    MTH_tt_Vector3 v;
    fn_8008059C(&v);
    long pad = fn_8007E2C0();
    IO_JoystickMotionPlusAccReviseParamSet_C(pad, &v);
    return pc + 4;
}

extern "C" char* fn_80080930(char* pc) { fn_8002A5D8(fn_8007E2C0()); return pc + 4; }

void IO_JoystickMotionPlusDpdReviseEnable_C(long pad, long flag) { fn_8002A620(pad, flag); }

extern "C" char* fn_80080968(char* pc) {
    long flag = fn_8007E2C0();
    long pad = fn_8007E2C0();
    IO_JoystickMotionPlusDpdReviseEnable_C(pad, flag);
    return pc + 4;
}

long IO_JoystickMotionPlusDpdReviseIsEnable_C(long pad) { return fn_8002A698(pad); }
