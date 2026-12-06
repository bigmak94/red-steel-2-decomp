// Magma core, packet D0583 (0x8039BF7C-0x8039C70C): constructor / deleting destructor pairs of small Magma classes.
// Constructor: base constructor fn_8040085C(this, 0xc, a, b, c), then the vtable store, returns this.
// Destructor: base destructor fn_804008CC(this, 0), then the Magma delete hook when del > 0.
// Flags mode: core (-O4,s + peephole + scheduling).
#include "mgm_mode_core.h"

extern "C" {
void fn_8040085C(void* self, long kind, long a, long b, long c);   // base constructor (3 user arguments)
void fn_804008CC(void* self, long del);                             // base destructor
}
extern void (*lbl_8054DA1C)(void*);                                 // Magma delete hook (called through a pointer)

extern char lbl_804975A0[];                                         // vtables (slot 0x08 = the deleting destructor)
extern char lbl_804975D0[];
extern char lbl_80497600[];
extern char lbl_80497630[];
extern char lbl_80497660[];
extern char lbl_80497690[];
extern char lbl_804976C0[];
extern char lbl_804976F0[];
extern char lbl_80497720[];
extern char lbl_80497750[];
extern char lbl_80497520[];
extern char lbl_8049752C[];

// 0x8039BF7C: constructor
extern "C" void* fn_8039BF7C(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_804975A0;
    return self;
}

// 0x8039BFCC: scalar deleting destructor
extern "C" void* fn_8039BFCC(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C02C: constructor
extern "C" void* fn_8039C02C(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_804975D0;
    return self;
}

// 0x8039C07C: scalar deleting destructor
extern "C" void* fn_8039C07C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C0DC: constructor
extern "C" void* fn_8039C0DC(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_80497600;
    return self;
}

// 0x8039C12C: scalar deleting destructor
extern "C" void* fn_8039C12C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C18C: constructor
extern "C" void* fn_8039C18C(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_80497630;
    return self;
}

// 0x8039C1DC: scalar deleting destructor
extern "C" void* fn_8039C1DC(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C23C: constructor
extern "C" void* fn_8039C23C(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_80497660;
    return self;
}

// 0x8039C28C: scalar deleting destructor
extern "C" void* fn_8039C28C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C2EC: constructor
extern "C" void* fn_8039C2EC(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_80497690;
    return self;
}

// 0x8039C33C: scalar deleting destructor
extern "C" void* fn_8039C33C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C39C: constructor
extern "C" void* fn_8039C39C(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_804976C0;
    return self;
}

// 0x8039C3EC: scalar deleting destructor
extern "C" void* fn_8039C3EC(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C44C: constructor
extern "C" void* fn_8039C44C(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_804976F0;
    return self;
}

// 0x8039C49C: scalar deleting destructor
extern "C" void* fn_8039C49C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C4FC: constructor
extern "C" void* fn_8039C4FC(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_80497720;
    return self;
}

// 0x8039C54C: scalar deleting destructor
extern "C" void* fn_8039C54C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C5AC: constructor
extern "C" void* fn_8039C5AC(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_80497750;
    return self;
}

// 0x8039C5FC: scalar deleting destructor
extern "C" void* fn_8039C5FC(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C65C: constructor
extern "C" void* fn_8039C65C(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_80497520;
    return self;
}

// 0x8039C6AC: scalar deleting destructor
extern "C" void* fn_8039C6AC(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039C70C: constructor
extern "C" void* fn_8039C70C(void* self, long a, long b, long c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(char**)self = lbl_8049752C;
    return self;
}
