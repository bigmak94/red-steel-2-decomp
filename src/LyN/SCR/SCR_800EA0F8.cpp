// SCR: two script-VM natives (0x800EA0F8-0x800EA134). Each returns pc + 4 (the 4-byte operand is skipped).
// The first pushes a long 0 and does not pop anything; the second only skips its operand.
#include "LyN/lyn.h"

extern "C" void fn_8007E434(long v);              // push long

extern "C" char* fn_800EA0F8(char* pc) {
    fn_8007E434(0);
    return pc + 4;
}

extern "C" char* fn_800EA12C(char* pc) {
    return pc + 4;
}
