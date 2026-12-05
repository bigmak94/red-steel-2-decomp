// LOO module (packet D0373): main.dol 0x800BB8CC-0x800BB8E8. Tail call into the loader universe with +0x24 of the argument.
#include "LyN/lyn.h"

extern void* lbl_8054DD80;                                   // loader data universe
extern void* lbl_8054DD84;                                   // loader universe

extern "C" long fn_80137B4C(void* universe, void* ld, void* p, long a, long b);

extern "C" long fn_800BB8CC(void* x) {
    return fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (char*)x + 0x24, 0, 0);
}
