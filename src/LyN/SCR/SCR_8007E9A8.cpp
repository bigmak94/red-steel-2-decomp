// Script API: SCR (script VM natives, 0x8007E9A8-0x8007EBB0). Whole TU.
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                                // pop long
extern "C" void fn_8007E434(long v);                          // push long
extern "C" void fn_80385E30(long a, long b, unsigned long c); // SDK call, 3 integer args
extern "C" char* OSGetAppGamename();
extern "C" unsigned long OSGetResetCode();

// Script-API stubs: the target body is a bare blr.
void SCR_int2string_C(long) {}
void SCR_int2wstring_C(long) {}
void SCR_wstring2int_C(unsigned short*) {}

// Natives: pop/push passthrough, return pc + 4.
extern "C" char* fn_8007E9AC(char* pc) {
    fn_8007E434(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_8007E9E0(char* pc) {
    fn_8007E434(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_8007EA18(char* pc) {
    fn_8007E434(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_8007EA50(char* pc) {
    fn_8007E434(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_8007EA84(char* pc) {
    fn_8007E434((unsigned char)*(unsigned long*)OSGetAppGamename());
    return pc + 4;
}

extern "C" char* fn_8007EAC0(char* pc) {
    fn_8007E434(OSGetResetCode());
    return pc + 4;
}

extern "C" char* fn_8007EAF4(char* pc) {
    unsigned long v = fn_8007E2C0();
    fn_80385E30(0, 0, v & 0x1FFFFFFF);
    return pc + 4;
}

extern "C" char* fn_8007EB38(char* pc) {
    fn_80385E30(0, 0, 0);
    return pc + 4;
}

extern "C" char* fn_8007EB74(char* pc) {
    fn_80385E30(1, 0, 0);
    return pc + 4;
}
