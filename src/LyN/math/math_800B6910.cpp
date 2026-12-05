// 0x800B6910: registers two fields of the object at +0x20 and +0x24 with fn_80137B4C, using the
// universe (lbl_8054DD84) and the loader global (lbl_8054DD80) as its first two arguments.
#include "LyN/lyn.h"

extern void* lbl_8054DD80;                                     // resource loader global
extern void* lbl_8054DD84;                                     // universe

extern "C" void fn_80137B4C(void* u, void* g, void* slot, long c, long d);

extern "C" void fn_800B6910(char* self) {
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, self + 0x20, 0, 0);
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, self + 0x24, 0, 0);
}
