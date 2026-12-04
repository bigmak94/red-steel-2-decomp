// Script API: CAM view-list cursor (universe+0x713C index into the list at universe+0x7130) and its natives.
#include "LyN/lyn.h"

struct UNI_ { char pad0[0x7130]; unsigned long* list; unsigned long count; unsigned long pad7138; unsigned long index; };

extern void* lbl_8054DD84;                                   // universe
extern "C" void fn_8007E434(long v);                         // VM push (long)

extern "C" long fn_800828F0() {
    ((UNI_*)lbl_8054DD84)->index = 0;
    UNI_* u = (UNI_*)lbl_8054DD84;
    if (u->count != 0) return u->list[0];
    return 0;
}

extern "C" char* fn_80082920(char* pc) {
    fn_8007E434(fn_800828F0());
    return pc + 4;
}

// NONMATCHING: 96.8% register allocation (index and count registers swapped)
extern "C" long fn_80082954() {
    UNI_* u = (UNI_*)lbl_8054DD84;
    unsigned long i = u->index + 1;
    u->index = i;
    u = (UNI_*)lbl_8054DD84;
    if (i < u->count) return u->list[i];
    return 0;
}

extern "C" char* fn_8008298C(char* pc) {
    fn_8007E434(fn_80082954());
    return pc + 4;
}
