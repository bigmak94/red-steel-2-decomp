// SND (sound library) instance update, 0x801B7008. The SLib object keeps three pointer tables of SLib_instance
// (array at +0x0C / count +0x80C, at +0x814 / count +0x914, at +0x91C / count +0x99C; indexed as real arrays) and a mode word at +0x9D8.
#include "LyN/lyn.h"

struct SLib_instance {
    char pad0[0x18];
    unsigned long x18;
    long x1c;
    void InitDynParams();
};

struct SLib {
    char pad0[0xc];
    SLib_instance* tbl0[0x200];     // 0x00C
    unsigned long n0;               // 0x80C
    long pad810;
    SLib_instance* tbl1[0x40];      // 0x814
    unsigned long n1;               // 0x914
    long pad918;
    SLib_instance* tbl2[0x20];      // 0x91C
    unsigned long n2;               // 0x99C
    char pad9a0[0x38];
    unsigned long x9d8;
};

extern "C" void fn_801CA230(void* p, SLib* self);

extern "C" void fn_801B7008(SLib* self, unsigned long mode) {
    unsigned long flags = self->x9d8;
    self->x9d8 = (flags & 0xFFFFFFF0) | (mode & 0xF);
    fn_801CA230(*(void**)((char*)self + 0xa3c), self);
    for (unsigned long i = 0; i < self->n2; i++) {
        SLib_instance* p = self->tbl2[i];
        if (p->x1c == 0 && p->x18 != 4) {
            p->InitDynParams();
        }
    }
    for (unsigned long i = 0; i < self->n1; i++) {
        SLib_instance* p = self->tbl1[i];
        if (p->x1c == 0 && p->x18 != 4) {
            p->InitDynParams();
        }
    }
    for (unsigned long i = 0; i < self->n0; i++) {
        SLib_instance* p = self->tbl0[i];
        if (p->x1c == 0 && p->x18 != 4) {
            p->InitDynParams();
        }
    }
}
