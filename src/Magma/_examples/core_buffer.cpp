// VERIFIED examples (100%) from the Magma core, flags mode: core (-O4,s + peephole). Pilot probes, 0x8038DCE4-0x8038DDA0:
// a heap-backed buffer object (ctor / deleting dtor / free). Packet piece CORE_8038DCE4.
#include "mgm_mode_core.h"
extern char lbl_804A807C[];
extern "C" void* fn_80040290(void* heap, unsigned long n);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void fn_800403C4(void* heap, void* p);

struct Buf {
    long a; void* p; long n; long pad; long owned;
};
extern "C" Buf* fn_8038DCE4(Buf* self, long a, long n) {
    self->a = a;
    self->owned = 1;
    self->n = n;
    self->p = fn_80040290(lbl_804A807C, n);
    return self;
}
extern "C" Buf* fn_8038DD34(Buf* self, long d) {
    if (self) {
        if (self->owned) fn_80040488(lbl_804A807C, self->p);
        if (d > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}
extern "C" void fn_8038DDA0(Buf* self) {
    if (self->owned) {
        fn_80040488(lbl_804A807C, self->p);
        self->p = 0;
        self->owned = 0;
    }
}

