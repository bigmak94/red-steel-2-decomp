// Script API: IO (keyboard / joystick) _C functions and their script-VM natives.
// Each native pops its arguments from the script VM stack (last argument first), calls the _C function
// (which the compiler inlines here because it is defined just above) and pushes the result.
#include "LyN/lyn.h"

// script VM stack (other file)
extern "C" long fn_8007E2C0();                       // pop long
extern "C" void fn_8007E434(long v);                 // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);      // push vector (later in this TU)

// input layer (IO module)
extern "C" long fn_8002AA10(unsigned char key);
extern "C" long fn_8002AA18(unsigned char key);
extern "C" long fn_8002AA20(unsigned char key);
extern "C" long fn_80028A20(long pad, long);
extern "C" long fn_80028AC4(long pad, long button, long);
extern "C" long fn_80028B1C(long pad, long button, long);
extern "C" long fn_80028B98(long pad, long button, long);
extern "C" void fn_80028C14(long, long);
extern "C" void fn_80028CC4(long, long);
extern "C" void fn_80028CC8(long, long, long);
extern "C" void fn_80028C24(long pad, long stick, MTH_tt_Vector3* out, long);
extern "C" void fn_8002AA38(MTH_tt_Vector3* out);

long IO_KeyboardKeyPressed_C(long key) { return fn_8002AA10(key); }

extern "C" char* fn_8007ECF4(char* pc) { fn_8007E434(IO_KeyboardKeyPressed_C(fn_8007E2C0())); return pc + 4; }
extern "C" char* fn_8007ED30(char* pc) { fn_8007E434(fn_8002AA18(fn_8007E2C0())); return pc + 4; }
extern "C" char* fn_8007ED6C(char* pc) { fn_8007E434(fn_8002AA20(fn_8007E2C0())); return pc + 4; }

long IO_JoystickHere_C(long pad) { return fn_80028A20(pad, 0); }

extern "C" char* fn_8007EDB0(char* pc) { fn_8007E434(IO_JoystickHere_C(fn_8007E2C0())); return pc + 4; }

long IO_JoystickButtonPressed_C(long pad, long button) { return fn_80028AC4(pad, button, 1); }

extern "C" char* fn_8007EDF4(char* pc) {
    long button = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_8007E434(IO_JoystickButtonPressed_C(pad, button));
    return pc + 4;
}

long IO_JoystickButtonJustPressed_C(long pad, long button) { return fn_80028B1C(pad, button, 1); }

extern "C" char* fn_8007EE44(char* pc) {
    long button = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_8007E434(IO_JoystickButtonJustPressed_C(pad, button));
    return pc + 4;
}

extern "C" char* fn_8007EE8C(char* pc) { fn_8007E434(fn_80028AC4(fn_8007E2C0(), -1, 1)); return pc + 4; }

extern "C" char* fn_8007EECC(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_80028C14(a, b);
    return pc + 4;
}

long IO_JoystickButtonJustReleased_C(long pad, long button) { return fn_80028B98(pad, button, 1); }

extern "C" char* fn_8007EF14(char* pc) {
    long button = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_8007E434(IO_JoystickButtonJustReleased_C(pad, button));
    return pc + 4;
}

extern "C" char* fn_8007EF5C(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_80028CC4(a, b);
    return pc + 4;
}

extern "C" char* fn_8007EF9C(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_80028CC4(a, b);
    return pc + 4;
}

extern "C" char* fn_8007EFDC(char* pc) {
    long a, b, c;           // declaration order decides the registers (a=r29.. here)
    c = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_80028CC8(a, b, c);
    return pc + 4;
}

void IO_JoystickStickGet_C(long pad, long stick, MTH_tt_Vector3* out) { fn_80028C24(pad, stick, out, 1); }

extern "C" char* fn_8007F030(char* pc) {
    MTH_tt_Vector3 v;
    long stick = fn_8007E2C0();
    long pad = fn_8007E2C0();
    IO_JoystickStickGet_C(pad, stick, &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* lbl_8054DE18;      // VM stack data
extern "C" char** lbl_8054DE1C;     // VM stack: pointer per slot
extern "C" long lbl_8054DE20;       // VM stack: byte offset of the top
extern "C" long lbl_8054DE24;       // VM stack: slot count
// NONMATCHING: 98.7% the scheduler issues the two psq_l in the other order (offset 8 first)
extern "C" void fn_8007F080(MTH_tt_Vector3* v) {
    register MTH_tt_Vector3* dst = (MTH_tt_Vector3*)(lbl_8054DE18 + lbl_8054DE20);
    register MTH_tt_Vector3* src = v;
    asm {
        psq_l f1, 0(src), 0, 0
        psq_l f0, 8(src), 1, 0
        psq_st f1, 0(dst), 0, 0
        psq_st f0, 8(dst), 1, 0
    }
    lbl_8054DE1C[lbl_8054DE24++] = (char*)dst;
    lbl_8054DE20 += 12;
}

extern "C" char* fn_8007F0C4(char* pc) {
    MTH_tt_Vector3 v;
    long stick = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_80028C24(pad, stick, &v, 1);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* fn_8007F114(char* pc) {
    MTH_tt_Vector3 v;
    fn_8002AA38(&v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* fn_8007F150(char* pc) {
    MTH_tt_Vector3 v;
    fn_8002AA38(&v);
    fn_8007F080(&v);
    return pc + 4;
}
