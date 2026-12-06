// Magma widget class kit (packet D0637): virtual forwarder, deleting destructors, QueryInterface-style casts,
// class-id getters, static initialiser with a six-level registrar. Speed mode = the default "magma" profile.

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_80540AB8;                     // static class descriptor of this widget class
extern char lbl_80540AE8[0x78];                    // pool object (0x78 bytes, vtable word at +0)
extern char lbl_80540AD0[], lbl_80540ADC[];        // __register_global_object chain nodes
extern void* lbl_8054ECC4;                         // registrar object (vptr only), static
extern char lbl_8054D8B8, lbl_8054ECC0;            // small data: address only
extern void* lbl_8054ECC8;                         // object pointer (forwarder target)
extern char lbl_804997C0[];                        // class name string
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_80499458[], lbl_804996B0[], lbl_804997A8[];
extern char lbl_80499798[];                        // vtable of the pool object
extern unsigned long lbl_80551020, lbl_80551018, lbl_80550FF8, lbl_805510E0, lbl_80550FC0, lbl_80550FA8;
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)

extern "C" {
void* fn_803B0A14(void* self, long del);           // base-class destructor of this class
void* fn_803B2344(void* self, long del);           // base-class method (tail call)
long fn_80400FC8(void* pool, void* obj);           // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);           // pool: release obj
void* fn_804008CC(void* self, long del);           // base destructor of the pool class
void fn_8040085C(void* obj, long size, long count, long ctor, long dtor);   // array constructor
void fn_804012AC(void* self);                      // registrar base constructor
void fn_80402030(void* self);                      // per-level registration step
void* fn_804012E8(void* self, long del);           // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803B4D30(void* self, short del);
void* fn_803B4D9C(void* self, short del);
}

struct VObj { virtual void v0(); virtual void v1(); virtual void v2(); };

// 0x803B4A70: forwards to virtual slot 0x10 of lbl_8054ECC8 (tail call)
extern "C" void fn_803B4A70() {
    ((VObj*)lbl_8054ECC8)->v2();
}

// 0x803B4A84: scalar deleting destructor (base destructor fn_803B0A14, delete through the Magma hook)
extern "C" void* fn_803B4A84(void* self, short del) {
    if (self) {
        if (self) fn_803B0A14(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80540AE8, self)) fn_80400E64(lbl_80540AE8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803B4B1C: class id getter
extern "C" unsigned long fn_803B4B1C() { return lbl_80551020; }

// 0x803B4B24: QueryInterface by class id (this or 0)
extern "C" void* fn_803B4B24(void* self, unsigned long id) {
    if (id == lbl_80551020) return self;
    if (id == lbl_80551018) return self;
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803B4B74: same QueryInterface (second class copy)
extern "C" void* fn_803B4B74(void* self, unsigned long id) {
    if (id == lbl_80551020) return self;
    if (id == lbl_80551018) return self;
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803B4BC4: returns 0
extern "C" void* fn_803B4BC4() { return 0; }

// 0x803B4BCC: forwards to fn_803B2344 with del = 0 (tail call)
extern "C" void* fn_803B4BCC(void* self) { return fn_803B2344(self, 0); }

// 0x803B4BD4: returns 0
extern "C" void* fn_803B4BD4() { return 0; }

// 0x803B4BDC: clears the word at +0x64
extern "C" void fn_803B4BDC(void* self) { *(unsigned long*)((char*)self + 0x64) = 0; }

// 0x803B4BE8: returns 0
extern "C" void* fn_803B4BE8() { return 0; }

// ---- 0x803B4BF0: static initialiser of this TU (class descriptor + six-level registrar + pool object)
extern "C" void fn_803B4BF0() {
    ClassDesc* d = &lbl_80540AB8;
    d->name = lbl_804997C0;
    d->idptr = &lbl_8054D8B8;
    d->p8 = 0;
    d->pC = &lbl_8054ECC0;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054ECC4);
    lbl_8054ECC4 = lbl_80497EA0; fn_80402030(&lbl_8054ECC4);
    lbl_8054ECC4 = lbl_80498DE8; fn_80402030(&lbl_8054ECC4);
    lbl_8054ECC4 = lbl_8049A838; fn_80402030(&lbl_8054ECC4);
    lbl_8054ECC4 = lbl_80499458; fn_80402030(&lbl_8054ECC4);
    lbl_8054ECC4 = lbl_804996B0; fn_80402030(&lbl_8054ECC4);
    lbl_8054ECC4 = lbl_804997A8; fn_80402030(&lbl_8054ECC4);
    __register_global_object(&lbl_8054ECC4, (void*)fn_803B4D9C, lbl_80540AD0);
    fn_8040085C(lbl_80540AE8, 0x78, 1, 0, 0);
    *(char**)lbl_80540AE8 = lbl_80499798;
    __register_global_object(lbl_80540AE8, (void*)fn_803B4D30, lbl_80540ADC);
}

// 0x803B4D30: scalar deleting destructor of the pool object
extern "C" void* fn_803B4D30(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803B4D9C: destructor of the registrar object (six inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803B4D9C(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    if (self) {
                        if (self) {
                            fn_804012E8(self, 0);
                        }
                    }
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803B4E0C / 0x803B4E18: address of the static class descriptor
extern "C" void* fn_803B4E0C() { return &lbl_80540AB8; }
extern "C" void* fn_803B4E18() { return &lbl_80540AB8; }
