// Script API: SCR modifier-me accessors and natives (0x800F0BFC - 0x800F0C84).
#include "LyN/lyn.h"

extern void* lbl_8054DDF0;                                       // script context; the per-main slots are at +0x23808 / +0x23810
extern "C" void fn_8007E434(long v);                             // VM push (long)

extern "C" char* fn_800F0BFC(char* pc) {                         // native: push the main object, return pc + 4
    fn_8007E434(*(long*)((char*)lbl_8054DDF0 + 0x23808));
    return pc + 4;
}

MDF* SCR_MdfMe_C() { return *(MDF**)((char*)lbl_8054DDF0 + 0x23810); }

extern "C" char* fn_800F0C48(char* pc) {                         // native: push the modifier-me, return pc + 4
    fn_8007E434(*(long*)((char*)lbl_8054DDF0 + 0x23810));
    return pc + 4;
}
