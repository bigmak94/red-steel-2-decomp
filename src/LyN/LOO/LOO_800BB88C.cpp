// LOO module (packet D0373): main.dol 0x800BB88C-0x800BB8CC. Look-at modifier loader entry (LOO_800BB67C as callback).
#include "LyN/lyn.h"

struct OBJ;
struct LOA_tt_Ref;

extern "C" void fn_800312A4(unsigned long, void**, void (*)(LOA_tt_Ref*), OBJ*, long);
extern "C" void* fn_800BB67C(void* ld);

// this unused; same shape as GBV::Load (fn_800312A4 with the loader callback).
extern "C" long fn_800BB88C(void* self, OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, (void (*)(LOA_tt_Ref*))fn_800BB67C, obj, 0);
    return 1;
}
