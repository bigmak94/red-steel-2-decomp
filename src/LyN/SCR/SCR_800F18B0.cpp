// Script API: SCR. Pilot: only some functions done.
#include "LyN/lyn.h"

struct SCR_Lib { char pad[0xc]; unsigned long key; };
struct SCR_LibBlock { SCR_LibBlock* next; char pad[0x20 - 4]; SCR_Lib** libs; unsigned long count; };
struct SCR_ { char pad[0x24]; SCR_LibBlock* blocks; };

long SCR_HasLib_C(SCR* scr, unsigned long key) {
    for (SCR_LibBlock* b = ((SCR_*)scr)->blocks; b; b = b->next) {
        for (unsigned long i = 0; i < b->count; i++) {
            SCR_Lib* l = b->libs[i];
            if (l && key == l->key) return 1;
        }
    }
    return 0;
}
