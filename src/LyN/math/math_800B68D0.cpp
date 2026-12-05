// 0x800B68D0: forwards its arguments to the 5-argument loader helper fn_800312A4 with the
// callback fn_800B67BC and returns 1. The first argument register (r3) is not used.
#include "LyN/lyn.h"

extern "C" void fn_800312A4(void* a, void* b, void (*cb)(), long c, long d);
extern "C" void fn_800B67BC();

extern "C" long fn_800B68D0(void* a1, long a2, void* a3, void* a4) {
    fn_800312A4(a3, a4, fn_800B67BC, a2, 0);
    return 1;
}
