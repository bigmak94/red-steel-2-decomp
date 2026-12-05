// GBV (background video) resource load entry, engine 0x80185D90 (packet D0352).
#include "LyN/lyn.h"

struct OBJ;
struct LOA_tt_Ref;
struct GBV { static void p_Callback_LoadGBV(LOA_tt_Ref* r); long Load(OBJ* obj, unsigned long ul, void** pp); };

extern "C" void fn_800312A4(unsigned long, void**, void (*)(LOA_tt_Ref*), OBJ*, long);

// ---- 0x80185D90: GBV::Load(OBJ*, unsigned long, void**), this unused
long GBV::Load(OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, &GBV::p_Callback_LoadGBV, obj, 0);
    return 1;
}
