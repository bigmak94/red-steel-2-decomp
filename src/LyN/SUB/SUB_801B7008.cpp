// SND (sound library) instance update, 0x801B7008. The SLib object keeps three pointer tables of SLib_instance
// (at +0x0C / count +0x80C, at +0x814 / count +0x914, at +0x91C / count +0x99C) and a mode word at +0x9D8.
#include "LyN/lyn.h"

struct SLib_instance {
    char pad0[0x18];
    unsigned long x18;
    long x1c;
    void InitDynParams();
};

struct SLib {
    char pad0[0x9d8];
    unsigned long x9d8;
};

extern "C" void fn_801CA230(void* p, SLib* self);

// NONMATCHING: 99.9% register order of the loop counters (CSE of count reloads)
extern "C" void fn_801B7008(SLib* self, unsigned long mode) {
    unsigned long flags = self->x9d8;
    self->x9d8 = (flags & 0xFFFFFFF0) | (mode & 0xF);
    fn_801CA230(*(void**)((char*)self + 0xa3c), self);
    for (unsigned long off = 0, i = 0; i < *(unsigned long*)((char*)self + 0x99c); i++, off += 4) {
        SLib_instance* p = *(SLib_instance**)((char*)self + 0x91c + off);
        if (p->x1c == 0 && p->x18 != 4) {
            p->InitDynParams();
        }
    }
    for (unsigned long i = 0, off = 0; i < *(unsigned long*)((char*)self + 0x914); i++, off += 4) {
        SLib_instance* p = *(SLib_instance**)((char*)self + 0x814 + off);
        if (p->x1c == 0 && p->x18 != 4) {
            p->InitDynParams();
        }
    }
    for (unsigned long i = 0, off = 0; i < *(unsigned long*)((char*)self + 0x80c); i++, off += 4) {
        SLib_instance* p = *(SLib_instance**)((char*)self + 0xc + off);
        if (p->x1c == 0 && p->x18 != 4) {
            p->InitDynParams();
        }
    }
}
