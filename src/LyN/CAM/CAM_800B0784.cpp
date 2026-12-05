// GG (game object) loader entry, 0x800B0784. Calls the generic resource-bind helper with the
// loader callback fn_800B06B4 and returns 1.
// The fourth argument register (r6) is forwarded unchanged, but the symbol's signature has only
// three parameters, so it is read from r6 directly.
#include "LyN/lyn.h"

extern "C" void fn_800312A4(void* a, void* b, void* fn, long c, long d);
extern "C" void* fn_800B06B4(void* src);

class GG {
public:
    static long Load(OBJ* obj, unsigned long id, void** out);
};

long GG::Load(OBJ* obj, unsigned long id, void** out) {
    register unsigned long a4;
    asm { mr a4, r6 }
    fn_800312A4(out, (void*)a4, (void*)fn_800B06B4, (long)id, 0);
    return 1;
}
