// Script API: EVE (event / cut-scene tracks). Pilot: only some functions done.
#include "LyN/lyn.h"

struct EVE_Track { char pad[6]; unsigned short flags; char pad2[0x1c - 8]; };
struct EVE_Data { long x0; unsigned long trackCount; };
struct EVE_ { char pad[0x24]; EVE_Data* data; char x28[0x34 - 0x28]; EVE_Track* tracks; };
extern "C" void fn_80196B88(EVE_Data*, unsigned long);
extern "C" void fn_80196F4C(EVE_Data*, void*, unsigned long, long, long);

void EVE_PlayAll_C(EVE* eve) {
    EVE_* e = (EVE_*)eve;
    for (unsigned long i = 0; i < e->data->trackCount; i++) e->tracks[i].flags |= 1;
}

void EVE_SetEndAll_C(EVE* eve, long all) {
    EVE_* e = (EVE_*)eve;
    for (unsigned long i = 0; i < e->data->trackCount; i++) {
        if (!all || (e->tracks[i].flags & 1)) {
            fn_80196B88(e->data, i);
            fn_80196F4C(e->data, e->x28, i, 1, 0);
        }
    }
}
