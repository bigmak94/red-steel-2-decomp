// Magma core (packet D0585, flags mode core): deleting destructors of a registrar class, its constructors
// (vtable store + registration step) and small getters/initialisers of the same TU.
#include "mgm_mode_core.h"

extern "C" {
void fn_8039C8B0(void* self);                      // base-class constructor
void fn_80402030(void* self);                      // per-level registration step
void fn_804012E8(void* self, long del);            // base-class destructor
void fn_802A5A10(void* p);                         // operator delete
void* fn_8039B38C(unsigned long size);             // allocation / lookup of 0x14
void fn_80397B24(void* obj, void* p);
void* fn_8039B360(unsigned long size);
void fn_803978C0(void* obj, void* p);
void* fn_80398B50(void* self, long del);           // tail-called deleting destructor
}

extern char lbl_804976A0[], lbl_804976D0[], lbl_80497700[], lbl_80497730[], lbl_80497760[];
extern char lbl_80497780[], lbl_804977A0[], lbl_804977C0[];
extern char lbl_8053F460[];
extern char lbl_8054916C[], lbl_80549184[];

// 0x8039CE4C: deleting destructor (base destructor, then delete when del > 0)
extern "C" void* fn_8039CE4C(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039CEA0: constructor (base constructor, vtable, registration)
extern "C" void* fn_8039CEA0(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_804976A0;
    fn_80402030(self);
    return self;
}

// 0x8039CEE4: deleting destructor
extern "C" void* fn_8039CEE4(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039CF38: constructor
extern "C" void* fn_8039CF38(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_804976D0;
    fn_80402030(self);
    return self;
}

// 0x8039CF7C: deleting destructor
extern "C" void* fn_8039CF7C(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039CFD0: constructor
extern "C" void* fn_8039CFD0(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_80497700;
    fn_80402030(self);
    return self;
}

// 0x8039D014: deleting destructor
extern "C" void* fn_8039D014(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039D068: constructor
extern "C" void* fn_8039D068(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_80497730;
    fn_80402030(self);
    return self;
}

// 0x8039D0AC: deleting destructor
extern "C" void* fn_8039D0AC(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039D100: constructor
extern "C" void* fn_8039D100(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_80497760;
    fn_80402030(self);
    return self;
}

// 0x8039D144: deleting destructor
extern "C" void* fn_8039D144(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039D198: constructor
extern "C" void* fn_8039D198(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_80497780;
    fn_80402030(self);
    return self;
}

// 0x8039D1DC: deleting destructor
extern "C" void* fn_8039D1DC(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039D230: constructor
extern "C" void* fn_8039D230(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_804977A0;
    fn_80402030(self);
    return self;
}

// 0x8039D274: deleting destructor
extern "C" void* fn_8039D274(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039D2C8: constructor
extern "C" void* fn_8039D2C8(void** self) {
    fn_8039C8B0(self);
    *self = (void*)lbl_804977C0;
    fn_80402030(self);
    return self;
}

// 0x8039D30C: deleting destructor
extern "C" void* fn_8039D30C(void* self, long del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039D360: one-time allocation of 0x14 bytes, then the object's init step
extern "C" void fn_8039D360() {
    void* obj = fn_8039B38C(0x14);
    if (obj != 0) {
        fn_80397B24(obj, lbl_8054916C);
    }
}

// 0x8039D398: returns 0
extern "C" void* fn_8039D398() { return 0; }

// 0x8039D3A0: tail call of the deleting destructor of the base class
extern "C" void* fn_8039D3A0(void* self, long del) { return fn_80398B50(self, del); }

// 0x8039D3A4 / 0x8039D3B0: address of the static object
extern "C" void* fn_8039D3A4() { return lbl_8053F460; }
extern "C" void* fn_8039D3B0() { return lbl_8053F460; }

// 0x8039D3BC: allocate 0x14 bytes and initialise it from lbl_80549184
extern "C" void fn_8039D3BC() {
    void* p = fn_8039B360(0x14);
    if (p) fn_803978C0(p, lbl_80549184);
}
