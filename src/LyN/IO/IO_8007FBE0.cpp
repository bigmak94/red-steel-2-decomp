// Script API: IO (joystick extension, MotionPlus, home button and per-pad setters) _C functions and their
// script-VM natives, 0x8007FBE0-0x800800A0. Natives pop their arguments last first, call the _C function
// (inlined when it is defined just above) and push the result.
#include "LyN/lyn.h"

// script VM stack (IO_8007ECEC.cpp, other files)
extern "C" long fn_8007E2C0();                       // pop long
extern "C" float fn_8007F238();                      // pop float
extern "C" void fn_8007E434(long v);                 // push long
extern "C" void fn_8007F298(float f);                // push float

// input layer (IO_80029728.cpp, IO_80028C14.cpp, IO_8003C134 = strcpy in render_801A7CF0.cpp)
extern "C" void fn_80029994(long pad, unsigned long value);
extern "C" void fn_800299E8(long pad, unsigned long value);
extern "C" void fn_80029A3C(long pad, unsigned long value);
extern "C" void fn_80029A94(long pad, long value);
extern "C" void fn_80029AEC(long on);
extern "C" long fn_800296D4(long pad);
extern "C" void fn_80029CE4(long pad, unsigned long value);
extern "C" void fn_80029D38(long pad);
extern "C" char* fn_8003C134(char* dst, const char* src);   // strcpy
char* STD_strcat(char* dst, const char* src);               // SDK strcat (named)

extern "C" char* fn_8007FBE0(char* pc) {
    unsigned long value = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_80029994(pad, value);
    return pc + 4;
}

extern "C" char* fn_8007FC20(char* pc) {
    unsigned long value = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_800299E8(pad, value);
    return pc + 4;
}

extern "C" char* fn_8007FC60(char* pc) {
    unsigned long value = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_80029A3C(pad, value);
    return pc + 4;
}

extern "C" char* fn_8007FCA0(char* pc) {
    long value = fn_8007E2C0();
    long pad = fn_8007E2C0();
    fn_80029A94(pad, value);
    return pc + 4;
}

void IO_JoystickEnableHomeButton_C(long on) { fn_80029AEC(on); }

extern "C" char* fn_8007FCE4(char* pc) {
    IO_JoystickEnableHomeButton_C(fn_8007E2C0());
    return pc + 4;
}

long IO_JoystickExtensionGet_C(long pad) { return fn_800296D4(pad); }

extern "C" char* fn_8007FD1C(char* pc) {
    fn_8007E434(IO_JoystickExtensionGet_C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_8007FD54(char* pc) {
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

extern "C" char* fn_8007FD8C(char* pc) {
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

// Builds an fopen-style mode string into a local buffer: "r" / "a+" / "w+" from (a, b), then "t" or "b" from c.
// The buffer is not used afterwards; the function returns 0. The first argument is not read.
extern "C" long fn_8007FDC4(long unused, long a, long b, long c) {
    char mode[0x10];
    if (a != 0) fn_8003C134(mode, "r");
    else if (b != 0) fn_8003C134(mode, "a+");
    else fn_8003C134(mode, "w+");
    if (c != 0) STD_strcat(mode, "t");
    else STD_strcat(mode, "b");
    return 0;
}

extern "C" char* fn_8007FE50(char* pc) {
    long c = fn_8007E2C0();
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    long unused = fn_8007E2C0();
    fn_8007E434(fn_8007FDC4(unused, a, b, c));
    return pc + 4;
}

extern "C" char* fn_8007FEAC(char* pc) {
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_8007FEDC(char* pc) {
    fn_8007E2C0();
    fn_8007E434(-1);
    return pc + 4;
}

extern "C" char* fn_8007FF14(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_8007FF48(char* pc) {
    fn_8007E2C0();
    fn_8007E434(-1);
    return pc + 4;
}

extern "C" char* fn_8007FF80(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_8007FFB4(char* pc) {
    fn_8007E2C0();
    fn_8007F298(-1.0f);
    return pc + 4;
}

extern "C" char* fn_8007FFEC(char* pc) {
    fn_8007F238();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_80080020(char* pc) {
    fn_8007E2C0();
    fn_8007E434(1);
    return pc + 4;
}

void IO_JoystickMotionPlusStart_C(long pad, long value) { fn_80029CE4(pad, value); }

extern "C" char* fn_8008005C(char* pc) {
    long value = fn_8007E2C0();
    long pad = fn_8007E2C0();
    IO_JoystickMotionPlusStart_C(pad, value);
    return pc + 4;
}

void IO_JoystickMotionPlusStop_C(long pad) { fn_80029D38(pad); }
