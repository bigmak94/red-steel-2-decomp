// Script/loader: GZ::Load (0x800B557C). Hands the id and out-pointer to the generic resource-bind helper
// fn_800312A4 with the callback p_Callback_LoadGZ (0x800B52EC) and returns 1.
#include "LyN/lyn.h"

extern "C" void fn_800312A4(void* a, void* b, void* fn, void* c, long d);
extern "C" void p_Callback_LoadGZ__2GZFP10LOA_tt_Ref();

class GZ {
public:
    long Load(OBJ* obj, unsigned long id, void** out);
};

long GZ::Load(OBJ* obj, unsigned long id, void** out) {
    fn_800312A4((void*)id, (void*)out, (void*)p_Callback_LoadGZ__2GZFP10LOA_tt_Ref, (void*)obj, 0);
    return 1;
}
