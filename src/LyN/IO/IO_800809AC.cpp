// Script API: IO (joystick MotionPlus calibration / revise parameters, sensor bar, pad float setter) _C functions
// and their script-VM natives, 0x800809AC-0x80080D58 (rest of the IO TU that starts at 0x8007ECEC).
// Natives pop their arguments last first, call the _C function (inlined: defined just above) and push the result.
#include "LyN/lyn.h"

// script VM stack (IO_8007ECEC.cpp, other files)
extern "C" long fn_8007E2C0();                       // pop long
extern "C" float fn_8007F238();                      // pop float
extern "C" void fn_8007E434(long v);                 // push long
extern "C" void fn_8007F298(float f);                // push float

// input layer (IO_8002A698.cpp)
extern "C" long fn_8002A698(long pad);
extern "C" float fn_8002A6FC(long pad);
extern "C" void fn_8002A754(long pad, float v);
extern "C" void fn_8002A7AC(long pad);
extern "C" void fn_8002A7F4();
extern "C" void fn_8002A7F8(long pad);
extern "C" float fn_8002A840(long pad);
extern "C" void fn_8002A890(long pad);
extern "C" void fn_8002A8D8(long pad, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
extern "C" void fn_8002A988(long pad, MTH_tt_Vector3* v);
extern "C" long fn_8002A9E8();
extern "C" void fn_8002A9F0(long flag, float v);

extern "C" void fn_8008059C(MTH_tt_Vector3* out);    // zero a vector (other file)
extern "C" long fn_8026FFF8(long);                   // (other file, result ignored by the native)
extern "C" void fn_80080BD4(long pad, float x, float y, float z);   // defined below its caller

extern unsigned char lbl_8054DAE0;                   // 1-byte flag (sda21)
extern long lbl_8054DAE4;                            // 4-byte value (sda21)

extern "C" char* fn_800809AC(char* pc) { fn_8007E434(fn_8002A698(fn_8007E2C0())); return pc + 4; }
extern "C" char* fn_800809E4(char* pc) { fn_8007F298(fn_8002A6FC(fn_8007E2C0())); return pc + 4; }

void IO_JoystickMotionPlusDpdReviseParamSet_C(long pad, float v) { fn_8002A754(pad, v); }

extern "C" char* fn_80080A20(char* pc) {
    float v = fn_8007F238();
    long pad = fn_8007E2C0();
    IO_JoystickMotionPlusDpdReviseParamSet_C(pad, v);
    return pc + 4;
}

extern "C" char* fn_80080A68(char* pc) { fn_8002A7AC(fn_8007E2C0()); return pc + 4; }
extern "C" char* fn_80080A9C(char* pc) { fn_8007E2C0(); fn_8002A7F4(); return pc + 4; }

void IO_JoystickMotionPlusStartCalibration_C(long pad) { fn_8002A7F8(pad); }
extern "C" char* fn_80080AD4(char* pc) { fn_8002A7F8(fn_8007E2C0()); return pc + 4; }

float IO_JoystickMotionPlusWorkCalibration_C(long pad) { return fn_8002A840(pad); }
extern "C" char* fn_80080B0C(char* pc) {
    fn_8007F298(IO_JoystickMotionPlusWorkCalibration_C(fn_8007E2C0()));
    return pc + 4;
}

void IO_JoystickMotionPlusStopCalibration_C(long pad) { fn_8002A890(pad); }
extern "C" char* fn_80080B48(char* pc) { fn_8002A890(fn_8007E2C0()); return pc + 4; }

extern "C" char* fn_80080B7C(char* pc) {
    MTH_tt_Vector3 c, b, a;
    fn_8008059C(&a);
    fn_8008059C(&b);
    fn_8008059C(&c);
    long pad = fn_8007E2C0();
    fn_8002A8D8(pad, &c, &b, &a);
    return pc + 4;
}

// Called (bl) by fn_80080C04 in the target: defined after its caller so the compiler does not inline it there.
extern "C" char* fn_80080C04(char* pc) {
    float x, y, z;
    long pad;
    z = fn_8007F238();
    y = fn_8007F238();
    x = fn_8007F238();
    pad = fn_8007E2C0();
    fn_80080BD4(pad, x, y, z);
    return pc + 4;
}

extern "C" void fn_80080BD4(long pad, float x, float y, float z) {
    MTH_tt_Vector3 v;
    register float fx = x;
    register float fy = y;
    register double xy;
    register MTH_tt_Vector3* dst = &v;
    asm { ps_merge00 xy, fx, fy }
    v.z = z;
    asm { psq_st xy, 0(dst), 0, 0 }
    fn_8002A988(pad, &v);
}

unsigned char IO_JoystickSensorBarPositionGet_C() { return fn_8002A9E8(); }
extern "C" char* fn_80080C90(char* pc) { fn_8007E434(IO_JoystickSensorBarPositionGet_C()); return pc + 4; }

extern "C" char* fn_80080CC8(char* pc) {
    float v = fn_8007F238();
    long flag = fn_8007E2C0();
    fn_8002A9F0(flag, v);
    return pc + 4;
}

extern "C" char* fn_80080D10(char* pc) { lbl_8054DAE0 = 0; lbl_8054DAE4 = 0; return pc + 4; }
extern "C" char* fn_80080D24(char* pc) { fn_8026FFF8(fn_8007E2C0()); return pc + 4; }
