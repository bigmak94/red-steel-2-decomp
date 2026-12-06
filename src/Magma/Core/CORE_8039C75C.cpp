// Magma core, packet D0584 (0x8039C75C-0x8039CE4C): constructor / deleting destructor pairs of small Magma classes.
// Constructor: base constructor (fn_8039C8B0 or fn_804012AC chain, or fn_8040085C with 3 arguments), vtable store,
// registration step (fn_80402030), returns this. Destructor: base destructor (fn_804008CC or fn_804012E8),
// then delete (Magma hook lbl_8054DA1C, or operator delete) when del > 0.
// Flags mode: core (-O4,s + peephole + scheduling).
#include "mgm_mode_core.h"

extern "C" {
void fn_8040085C(void* self, long kind, long a, long b, long c);   // base constructor (3 user arguments)
void fn_804008CC(void* self, long del);                             // base destructor
void fn_804012AC(void* self);                                       // registrar base constructor
void fn_804012E8(void* self, long del);                             // registrar base destructor
void fn_80402030(void* self);                                       // per-level registration step
void fn_802A5A10(void* p);                                          // operator delete
void* fn_8039C8B0(void** self);                                     // registrar class constructor (base of the pairs below)
}
extern void (*lbl_8054DA1C)(void*);                                 // Magma delete hook (called through a pointer)

extern char lbl_80497468[], lbl_804974A0[], lbl_804974D0[], lbl_80497500[], lbl_80497538[], lbl_80497550[];
extern char lbl_80497580[], lbl_804975B0[], lbl_804975E0[], lbl_80497610[], lbl_80497640[], lbl_80497670[];

// 0x8039C75C: scalar deleting destructor (base destructor fn_804008CC, then the Magma delete hook)
extern "C" void* fn_8039C75C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C7BC: constructor (base fn_8040085C with size 0xc and three arguments)
extern "C" void* fn_8039C7BC(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_80497538;
    return self;
}

// 0x8039C80C: scalar deleting destructor
extern "C" void* fn_8039C80C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C86C: constructor
extern "C" void* fn_8039C86C(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_804974A0;
    fn_80402030(self);
    return self;
}

// 0x8039C8F4: deleting destructor (registrar base destructor, then operator delete)
extern "C" void* fn_8039C8F4(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039C948: constructor
extern "C" void* fn_8039C948(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_804974D0;
    fn_80402030(self);
    return self;
}

// 0x8039C98C: deleting destructor
extern "C" void* fn_8039C98C(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039C9E0: constructor
extern "C" void* fn_8039C9E0(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_80497500;
    fn_80402030(self);
    return self;
}

// 0x8039CA24: deleting destructor
extern "C" void* fn_8039CA24(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039CA78: constructor
extern "C" void* fn_8039CA78(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_80497550;
    fn_80402030(self);
    return self;
}

// 0x8039CABC: deleting destructor
extern "C" void* fn_8039CABC(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039CB10: constructor
extern "C" void* fn_8039CB10(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_80497580;
    fn_80402030(self);
    return self;
}

// 0x8039CB54: deleting destructor
extern "C" void* fn_8039CB54(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039CBA8: constructor
extern "C" void* fn_8039CBA8(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_804975B0;
    fn_80402030(self);
    return self;
}

// 0x8039CBEC: deleting destructor
extern "C" void* fn_8039CBEC(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039CC40: constructor
extern "C" void* fn_8039CC40(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_804975E0;
    fn_80402030(self);
    return self;
}

// 0x8039CC84: deleting destructor
extern "C" void* fn_8039CC84(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039CCD8: constructor
extern "C" void* fn_8039CCD8(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_80497610;
    fn_80402030(self);
    return self;
}

// 0x8039CD1C: deleting destructor
extern "C" void* fn_8039CD1C(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039CD70: constructor
extern "C" void* fn_8039CD70(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_80497640;
    fn_80402030(self);
    return self;
}

// 0x8039CDB4: deleting destructor
extern "C" void* fn_8039CDB4(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039CE08: constructor
extern "C" void* fn_8039CE08(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_80497670;
    fn_80402030(self);
    return self;
}

// Defined after its callers (0x8039C86C, 0x8039C948..0x8039CE08): otherwise -inline auto inlines it into them.
// 0x8039C8B0: constructor of the registrar class (base fn_804012AC)
extern "C" void* fn_8039C8B0(void** self) {
    fn_804012AC(self);
    *self = (void*)lbl_80497468;
    fn_80402030(self);
    return self;
}
