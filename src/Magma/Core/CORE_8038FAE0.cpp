// Magma core, packet D0562 (0x8038FAE0-0x8038FF10). Flags mode: core (-O4,s + peephole + scheduling).
#include "mgm_mode_core.h"

extern "C" {
void fn_803E5514(void* self, long del);                 // base destructor
void fn_803E5504(void* self);                           // base constructor
void fn_803F9DD8(void* self);                           // base constructor
void fn_804009EC(void* self, long a, long b);
void fn_8038FF70(void* self);
void fn_803F9F10(void* self);
}
extern void (*lbl_8054DA1C)(void*);                    // operator delete hook of Magma
extern char lbl_80496250[];                             // vtable of the class ctor at 8038FAE4
extern char lbl_80496268[];                             // vtable of the class ctor at 8038FE70
extern char lbl_8053F09C[0x1C];                         // global block (+8 = a byte flag)

// 0x8038FAE0: tail call
extern "C" void fn_8038FAE0(void* self) {
    fn_8038FF70(self);
}

// 0x8038FAE4: constructor, base ctor then vtable store
extern "C" void* fn_8038FAE4(void* self) {
    fn_803E5504(self);
    *(char**)self = lbl_80496250;
    return self;
}

// 0x8038FB20: deleting destructor (virtual slot 0x08 of lbl_80496250)
extern "C" void* fn_8038FB20(void* self, long del) {
    if (self) {
        fn_803E5514(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// NONMATCHING: 89% register allocation of the flag chain (logic verified)
// 0x8038FB80: switch on kind (compare chain), key compared with *v
extern "C" long fn_8038FB80(void* self, long kind, long* v) {
    switch (kind) {
    case 0: return *v == 0x26;
    case 1: return *v == 0x28;
    case 2: return *v == 0x25;
    case 3: return *v == 0x27;
    case 4: {
        long k = *v;
        long ret = 1;
        long d = 1, c = 1, b = 1, a = 1;
        a = (k == 0x100 || k == 0x200) ? 1 : 0;
        b = (a || k == 0x300) ? 1 : 0;
        c = (b || k == 0x600) ? 1 : 0;
        d = (c || k == 0x500) ? 1 : 0;
        if (d) return ret;
        if (k == 0xd) return ret;
        return 0;
    }
    case 5: return *v == 0x1b;
    default: return 0;
    }
}

// NONMATCHING: 81% register allocation of the flag chains and the jump-table label (logic verified)
// 0x8038FCA0: switch on kind (jump table), key compared with *v
extern "C" long fn_8038FCA0(void* self, unsigned long kind, long* v) {
    switch (kind) {
    case 0: return *v == 0x26;
    case 1: return *v == 0x28;
    case 2: return *v == 0x25;
    case 3: return *v == 0x27;
    case 4: return *v == 0x24;
    case 5: return *v == 0x23;
    case 6: {
        long k = *v;
        long ret = 1;
        long d = 1, c = 1, b = 1, a = 1;
        a = (k == 0x100 || k == 0x200) ? 1 : 0;
        b = (a || k == 0x300) ? 1 : 0;
        c = (b || k == 0x600) ? 1 : 0;
        d = (c || k == 0x500) ? 1 : 0;
        if (d) return ret;
        if (k == 0xd) return ret;
        return 0;
    }
    case 7: {
        long k = *v;
        long ret = 1;
        long g = 1, f = 1, e = 1, d = 1, c = 1, b = 1, a = 1;
        a = (k == 0x10a || k == 0x101) ? 1 : 0;
        b = (a || k == 0x20a) ? 1 : 0;
        c = (b || k == 0x201) ? 1 : 0;
        d = (c || k == 0x302) ? 1 : 0;
        e = (d || k == 0x601) ? 1 : 0;
        f = (e || k == 0x501) ? 1 : 0;
        if (f) return ret;
        if (k == 0x1b) return ret;
        return 0;
    }
    default: return 0;
    }
}

// 0x8038FE70: constructor, base ctor then vtable store
extern "C" void* fn_8038FE70(void* self) {
    fn_803F9DD8(self);
    *(char**)self = lbl_80496268;
    return self;
}

// 0x8038FEAC: tail call with a constant third argument
extern "C" void fn_8038FEAC(void* unused, long b) {
    fn_804009EC(lbl_8053F09C, b, 0);
}

// 0x8038FEBC: store a byte into the global block
extern "C" void fn_8038FEBC(void* unused, unsigned char v) {
    lbl_8053F09C[8] = v;
}

// 0x8038FECC: tail call
extern "C" void fn_8038FECC(void* self) {
    fn_803F9F10(self);
}

// 0x8038FED0-0x8038FF0C: empty virtual methods (blr)
extern "C" void fn_8038FED0(void) {}
extern "C" void fn_8038FED4(void) {}
extern "C" void fn_8038FED8(void) {}
extern "C" void fn_8038FEDC(void) {}
extern "C" void fn_8038FEE0(void) {}
extern "C" void fn_8038FEE4(void) {}
extern "C" void fn_8038FEE8(void) {}
extern "C" void fn_8038FEEC(void) {}
extern "C" void fn_8038FEF0(void) {}
extern "C" void fn_8038FEF4(void) {}
extern "C" void fn_8038FEF8(void) {}
extern "C" void fn_8038FEFC(void) {}
extern "C" void fn_8038FF00(void) {}
extern "C" void fn_8038FF04(void) {}
extern "C" void fn_8038FF08(void) {}
extern "C" void fn_8038FF0C(void) {}
