// CAM view-table init: clears two universe words, then flags the 5 camera views (view 0 gets 0x800, others 0x880).
#include "LyN/lyn.h"

struct UNI_ { char pad0[0x85D8]; unsigned long a85D8; unsigned long a85DC; };

extern "C" void fn_80082A28(void* universe) {
    UNI_* u = (UNI_*)universe;
    u->a85D8 = 0;
    u->a85DC = 0;
    for (long n = 0; n < 5; n++) {
        unsigned long* flags = (unsigned long*)((char*)universe + 0x7850 + n * 0xA4);
        *flags = 0x800;
        if (n != 0) *flags |= 0x80;
    }
}
