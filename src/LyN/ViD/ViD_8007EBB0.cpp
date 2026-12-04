// Script API: ViD (video / movie) natives and the MPLS movie launch.
// Each native pops its arguments from the script VM stack, calls the _C function and pushes/returns the pc.
// The original unit was built with data pooling on: the three literals share one base register.
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

// script VM stack (other file)
extern "C" long fn_8007E2C0();                       // pop long
extern "C" void fn_8007E434(long v);                 // push long

// SDK / engine helpers
extern "C" char* strcpy(char* dst, const char* src);
extern "C" void fn_802F2C00();
extern "C" void fn_8033B2B0();
extern "C" void fn_8033C330();
extern "C" void fn_8033C880();
extern "C" void fn_802D7700(long);
extern "C" void fn_802D7570();
extern "C" void fn_802D65B0();
extern "C" void fn_802C6430(char* dir, char* cmdline, void* p5, char* p6, long p7, ...);
extern "C" void fn_8038DBC8(long v);

// data (sda21 pointer, 8-byte .sdata2 block); the strings are the unit's pooled .rodata (lbl_80426D40)
extern char* lbl_8054DD28;
extern char lbl_8054F8B8[8];

void WII_LaunchMPLSMovieAndReset_C() {
    char cmdline[0x400];
    fn_802F2C00();
    fn_8033B2B0();
    fn_8033C330();
    fn_8033C880();
    fn_802D7700(1);
    fn_802D7570();
    fn_802D65B0();
    strcpy(cmdline, "/forcecmdline ");
    strcpy(cmdline + 14, lbl_8054DD28);
    fn_802C6430("/sys/mpls_movie/player.dol", cmdline, lbl_8054F8B8, "ASPECT_RATIO_AUTO", 0);
}

extern "C" char* fn_8007EC30(char* pc) {
    WII_LaunchMPLSMovieAndReset_C();
    return pc + 4;
}

extern "C" char* fn_8007EC60(char* pc) { return pc + 4; }

long ViD_IsRetailVersion_C() { return 1; }

extern "C" char* fn_8007EC70(char* pc) {
    fn_8007E434(1);
    return pc + 4;
}

void ViD_SetWiiIconsProhibited_C(long v) { fn_8038DBC8(v != 0); }

extern "C" char* fn_8007ECB0(char* pc) {
    ViD_SetWiiIconsProhibited_C(fn_8007E2C0());
    return pc + 4;
}
