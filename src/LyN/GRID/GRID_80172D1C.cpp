// GRID resource load entry (same shape as GBV::Load), engine 0x80172D1C (packet D0482).
#include "LyN/lyn.h"

struct OBJ;
struct LOA_tt_Ref;

extern "C" void fn_800312A4(unsigned long, void**, void (*)(LOA_tt_Ref*), OBJ*, long);
extern "C" void fn_80172A6C(LOA_tt_Ref*);                      // load callback

// ---- 0x80172D1C: first argument (this) unused
extern "C" long fn_80172D1C(void* self, OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, &fn_80172A6C, obj, 0);
    return 1;
}
