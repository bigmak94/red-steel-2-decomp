// Magma "MGM:Font" TU (packet D0713, 0x803EFF80-0x803F042C): deleting destructors, the static initialiser of the
// font registrars and the reference-counted font factory. Speed mode = default "magma" profile (no extra header).

struct MgmFontNode {                               // 0x15-byte node (lbl_80547618, lbl_80547668)
    void* p0; void* p4; unsigned long p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct MgmPtr8 { void* p0; unsigned long p4; };    // 8-byte object (lbl_8054EE20)

extern char lbl_8049CA78[], lbl_8049CA14[], lbl_8049CA20[], lbl_8049CA58[];   // string / table block, vtables
extern char lbl_80497468[], lbl_80497488[], lbl_8049C9E0[];                   // vtables
extern char lbl_80547630[], lbl_80547680[], lbl_8054763C[];                   // __register_global_object chains
extern char lbl_80547648[0x1c];                    // allocator object (flag byte at +8, pointer at +0)
extern MgmFontNode lbl_80547618, lbl_80547668;
extern MgmPtr8 lbl_8054EE20;
extern void* lbl_8054EE18;                         // registrar object (vptr only)
extern void* lbl_8054EE2C;                         // registrar object (vptr only)
extern char lbl_8054EE28, lbl_8054D9B8;            // address-only data (small data)
extern signed char lbl_8054EE30, lbl_8054EE31;     // "already registered" flags
extern void* lbl_80551228;                         // 4-byte global
extern void* lbl_8055122C;                         // 4-byte global
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook (size, flags)

extern "C" {
void* fn_80400B98(void* alloc);                    // allocator: new (flag byte at +8 of lbl_80547648)
long fn_80400FC8(void* alloc, void* obj);
void fn_80400E64(void* alloc, void* obj);
void fn_8040085C(void* alloc, long a, long b, long c, char* name);
void fn_804012AC(void* self);                      // registrar base constructor
void fn_80402030(void* self);                      // registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_804008CC(void* self, long del);            // font base destructor
void fn_802A5A10(void* p);                         // operator delete
void fn_80398B6C();                                // destructor of lbl_8054EE18's registrar
void* __register_global_object(void* obj, void* dtor, void* chain);
}
extern "C" void* fn_803F0208(void* self, short del);
extern "C" void* fn_803F0268(void* self, short del);

// 0x803EFF80: scalar deleting destructor (no base class call)
extern "C" void* fn_803EFF80(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803EFFD0: deleting destructor of a font with a pooled allocation
extern "C" void* fn_803EFFD0(void* self, short del) {
    if (self) {
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80547648, self) != 0) fn_80400E64(lbl_80547648, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803F0054: returns the global id
extern "C" void* fn_803F0054() { return lbl_80551228; }

// 0x803F005C: empty
extern "C" void fn_803F005C() {}

// NONMATCHING: 96.3% the target computes the name argument (lbl_8049CA78+0xE) before the allocator address; the
// register allocation of the two argument materialisations differs, the logic is identical
// 0x803F0060: static initialiser of the MGM:Font TU (registrars, allocator, font node, chain objects)
extern "C" void fn_803F0060() {
    lbl_80547618.p0 = lbl_8049CA78;
    lbl_80547618.p4 = 0;
    lbl_80547618.p8 = 0;
    lbl_80547618.pC = 0;
    lbl_80547618.b10 = 0;
    lbl_80547618.b11 = 0;
    lbl_80547618.b12 = 0;
    lbl_80547618.b13 = 0;
    lbl_80547618.b14 = 0;
    fn_804012AC(&lbl_8054EE18);
    lbl_8054EE18 = lbl_80497468;
    fn_80402030(&lbl_8054EE18);
    __register_global_object(&lbl_8054EE18, (void*)fn_80398B6C, lbl_80547630);
    lbl_8054EE20.p4 = 0;
    lbl_8054EE20.p0 = lbl_8049CA20;
    if (lbl_8054EE30 == 0) {
        char* name = lbl_8049CA78 + 0xE;
        fn_8040085C((void*)lbl_80547648, 8, 0, 0x20, name);
        *(void**)lbl_80547648 = lbl_8049CA14;
        __register_global_object(lbl_80547648, (void*)fn_803F0268, lbl_8054763C);
        lbl_8054EE30 = 1;
    }
    lbl_80547668.p0 = lbl_8049CA78 + 0x39;
    lbl_80547668.p4 = &lbl_8054D9B8;
    lbl_80547668.p8 = 0;
    lbl_80547668.pC = &lbl_8054EE28;
    lbl_80547668.b10 = 1;
    lbl_80547668.b11 = 0;
    lbl_80547668.b12 = 0;
    lbl_80547668.b13 = 0;
    lbl_80547668.b14 = 0;
    if (lbl_8054EE31 == 0) {
        fn_804012AC(&lbl_8054EE2C);
        lbl_8054EE2C = lbl_80497468;
        fn_80402030(&lbl_8054EE2C);
        lbl_8054EE2C = lbl_8049CA58;
        fn_80402030(&lbl_8054EE2C);
        __register_global_object(&lbl_8054EE2C, (void*)fn_803F0208, lbl_80547680);
        lbl_8054EE31 = 1;
    }
}

// 0x803F0208: destructor of the second registrar object (two levels)
extern "C" void* fn_803F0208(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F0268: scalar deleting destructor of the font class (base destructor + delete hook)
extern "C" void* fn_803F0268(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F02D4: allocate a font object and set its class chain (result dropped)
extern "C" void fn_803F02D4() {
    void* p;
    if (((unsigned char*)lbl_80547648)[8] != 0) p = fn_80400B98(lbl_80547648);
    else p = lbl_8054DA18(8, 0);
    if (p) {
        *(void**)p = lbl_80497488;
        *(unsigned long*)((char*)p + 4) = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_8049CA20;
    }
}

// 0x803F0354 / 0x803F0360: address of the node
extern "C" void* fn_803F0354() { return &lbl_80547668; }
extern "C" void* fn_803F0360() { return &lbl_80547668; }

// 0x803F036C / 0x803F0378: null
extern "C" void* fn_803F036C() { return 0; }
extern "C" void* fn_803F0378() { return 0; }

// 0x803F0374: empty
extern "C" void fn_803F0374() {}

// 0x803F0380: returns the global id
extern "C" void* fn_803F0380() { return lbl_8055122C; }

// 0x803F0388: create a font object, store it in *out and take a reference (refcount at +4)
extern "C" void fn_803F0388(void** out) {
    void* p;
    if (((unsigned char*)lbl_80547648)[8] != 0) p = fn_80400B98(lbl_80547648);
    else p = lbl_8054DA18(8, 0);
    if (p) {
        *(void**)p = lbl_80497488;
        *(unsigned long*)((char*)p + 4) = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_8049CA20;
    }
    *out = p;
    if (p) *(unsigned long*)((char*)p + 4) += 1;
}
