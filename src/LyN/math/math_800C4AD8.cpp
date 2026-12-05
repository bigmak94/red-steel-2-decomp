// OCC::Load (0x800C4AD8, packet D0193). Hands the id and out-pointer to the generic resource-bind helper
// fn_800312A4 with the callback OCC::p_Callback_LoadOCC and returns 1.
#include "LyN/lyn.h"

struct LOA_tt_Ref;

extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(), void* a, long b);

class OCC {
public:
    long Load(OBJ* obj, unsigned long id, void** out);
    static void p_Callback_LoadOCC(LOA_tt_Ref* ref);
};

long OCC::Load(OBJ* obj, unsigned long id, void** out) {
    fn_800312A4(id, out, (void (*)())&OCC::p_Callback_LoadOCC, obj, 0);
    return 1;
}
