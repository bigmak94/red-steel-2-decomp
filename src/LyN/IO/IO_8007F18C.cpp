// Script API: IO (joystick accel / pointer natives and the script-VM float stack), 0x8007F18C-0x8007F684.
// Natives pop their arguments last first, call the engine function and push the result, then return pc + 4.
#include "LyN/lyn.h"                        // MTH_tt_Vector3

// script VM stack (IO_8007ECEC.cpp, other files)
extern "C" long fn_8007E2C0();                       // pop long
extern "C" void fn_8007E434(long v);                 // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);      // push vector

// script float stack: data base, entry table, data byte offset, entry count
extern char* lbl_8054DE18;
extern char** lbl_8054DE1C;
extern long lbl_8054DE20;
extern long lbl_8054DE24;

// stubs and small helpers in the engine (no-op or constant-returning)
extern "C" void fn_8002AA3C(MTH_tt_Vector3* v);
extern "C" void fn_8002AA60();
extern "C" void fn_8002AA6C();
extern "C" void fn_8002AA70();
extern "C" long fn_8002AA40();
extern "C" long fn_8002AA48();
extern "C" long fn_8002AA50();
extern "C" long fn_8002AA64();
extern "C" float fn_8002AA58();

// joystick vector getters (IO_80028C14.cpp / IO_80029728.cpp)
extern "C" long fn_80028D38(long pad, long stick);
extern "C" void fn_80028DA0(long pad, long stick, MTH_tt_Vector3* out);
extern "C" void fn_80028E18(long pad, long stick, MTH_tt_Vector3* out, long flag);
extern "C" void fn_80028EB4(long pad, MTH_tt_Vector3* out, long flag);
extern "C" void fn_80028F44(long pad, MTH_tt_Vector3* out, long flag);

extern "C" char* fn_8007F18C(char* pc) {
    MTH_tt_Vector3 v;
    fn_8002AA3C(&v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* fn_8007F1C8(char* pc) {
    MTH_tt_Vector3 v;
    fn_8002AA3C(&v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" float fn_8007F238();                      // pop float (SCR_Pop_f32)

extern "C" char* fn_8007F204(char* pc) {
    fn_8007F238();
    fn_8002AA60();
    return pc + 4;
}

extern "C" float fn_8007F238() {
    lbl_8054DE20 -= 4;
    lbl_8054DE24 -= 1;
    return *(float*)lbl_8054DE1C[lbl_8054DE24];
}

extern "C" void fn_8007F298(float f);                // push float (SCR_Push_CSTf32)

extern "C" char* fn_8007F264(char* pc) {
    fn_8007F298(fn_8002AA58());
    return pc + 4;
}

// NONMATCHING: 83% register allocation and load order of the script float stack push (logic verified)
extern "C" void fn_8007F298(float f) {
    *(float*)(lbl_8054DE18 + lbl_8054DE20) = f;
    long n = lbl_8054DE24;
    char* p = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE1C[n] = p;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 += 4;
}

extern "C" char* fn_8007F2D8(char* pc) {
    fn_8007E2C0();
    fn_8002AA6C();
    return pc + 4;
}

extern "C" char* fn_8007F30C(char* pc) {
    fn_8007E434(fn_8002AA64());
    return pc + 4;
}

extern "C" char* fn_8007F340(char* pc) {
    fn_8007E2C0();
    fn_8002AA70();
    return pc + 4;
}

extern "C" char* fn_8007F374(char* pc) {
    fn_8007E2C0();
    fn_8007E434(fn_8002AA40());
    return pc + 4;
}

extern "C" char* fn_8007F3AC(char* pc) {
    fn_8007E2C0();
    fn_8007E434(fn_8002AA48());
    return pc + 4;
}

extern "C" char* fn_8007F3E4(char* pc) {
    fn_8007E2C0();
    fn_8007E434(fn_8002AA50());
    return pc + 4;
}

extern "C" char* fn_8007F41C(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_8007E434(fn_80028D38(a, b) != 0);
    return pc + 4;
}

extern "C" char* fn_8007F468(char* pc) {
    MTH_tt_Vector3 v;
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_80028DA0(a, b, &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* fn_8007F4B4(char* pc) {
    MTH_tt_Vector3 v;
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_80028DA0(a, b, &v);
    fn_8007F080(&v);
    return pc + 4;
}

// IO_JoystickAccelGet_C__FllP14MTH_tt_Vector3
void IO_JoystickAccelGet_C(long pad, long stick, MTH_tt_Vector3* out) {
    fn_80028E18(pad, stick, out, 1);
}

extern "C" char* fn_8007F508(char* pc) {
    MTH_tt_Vector3 v;
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_80028E18(a, b, &v, 1);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* fn_8007F558(char* pc) {
    MTH_tt_Vector3 v;
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_80028E18(a, b, &v, 1);
    fn_8007F080(&v);
    return pc + 4;
}

// IO_JoystickPointerGet_C__FlP14MTH_tt_Vector3
void IO_JoystickPointerGet_C(long pad, MTH_tt_Vector3* out) {
    fn_80028EB4(pad, out, 1);
}

extern "C" char* fn_8007F5B0(char* pc) {
    MTH_tt_Vector3 v;
    long a = fn_8007E2C0();
    fn_80028EB4(a, &v, 1);
    fn_8007F080(&v);
    return pc + 4;
}

// IO_JoystickExtPointerGet_C__FlP14MTH_tt_Vector3
void IO_JoystickExtPointerGet_C(long pad, MTH_tt_Vector3* out) {
    fn_80028F44(pad, out, 1);
}

extern "C" char* fn_8007F5FC(char* pc) {
    MTH_tt_Vector3 v;
    long a = fn_8007E2C0();
    fn_80028F44(a, &v, 1);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* fn_8007F640(char* pc) {
    MTH_tt_Vector3 v;
    long a = fn_8007E2C0();
    fn_80028EB4(a, &v, 1);
    fn_8007F080(&v);
    return pc + 4;
}
