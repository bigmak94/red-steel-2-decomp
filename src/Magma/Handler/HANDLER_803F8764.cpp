// Magma "Handler" TU, packet D0724 (speed mode = default "magma" profile, no include).
// 0x803F8764-0x803F8AAC: constructor with two vtables, deleting destructor, small getters, QueryInterface pair,
// virtual forwarder with swapped arguments, static initialiser (class descriptor + four-level registrar),
// registrar destructors (3 and 4 levels), thunk into the deleting destructor.

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern char lbl_8049DD10[];                        // vtable of the class (second vtable at +0x44)
extern char lbl_8049DD98[];                        // class name string
extern char lbl_8049DD80[], lbl_8049DD68[];        // registrar levels
extern char lbl_80497EA0[], lbl_80498DE8[];        // registrar levels
extern char lbl_8054D9D0;                          // idptr of the class descriptor
extern char lbl_8054EED8;                          // pC of the class descriptor
extern char lbl_80549490[];                        // address-only object (returned by two getters)
extern ClassDesc lbl_80549418;                     // static class descriptor of the class
extern char lbl_80549430[];                        // __register_global_object chain node
extern void* lbl_8054EEDC;                         // registrar object (vptr only), static
extern unsigned long lbl_805512A0, lbl_805512B8;   // class ids
extern unsigned long lbl_80550FC0, lbl_80550FA8;   // class ids
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)

extern "C" {
void fn_803F8ECC(void* self, long flag);           // base-class constructor
void fn_803F8EF0(void* self, long del);            // base-class destructor
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803F87A8(void* self, short del);          // deleting destructor, defined below
void* fn_803F8A0C(void* self, short del);          // registrar destructor, defined below
}

// virtual slots: the forwarder at 0x803F8824 calls slot 44 (0xB8 = 2 header words + 44 * 4)
struct Slot44 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void* v44(void* a);
};

struct TwoVptr { void* vptr0; void* vptr1; };

// 0x803F8764: constructor (base ctor, then the primary and the secondary vtable)
extern "C" void* fn_803F8764(void* self, long flag) {
    fn_803F8ECC(self, flag);
    TwoVptr* t = (TwoVptr*)self;
    t->vptr0 = lbl_8049DD10;
    t->vptr1 = lbl_8049DD10 + 0x44;
    return self;
}

// 0x803F87A8: scalar deleting destructor
extern "C" void* fn_803F87A8(void* self, short del) {
    if (self) {
        fn_803F8EF0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F8814 / 0x803F881C: class-id style getters without a value (return 0)
extern "C" void* fn_803F8814() { return 0; }
extern "C" void* fn_803F881C() { return 0; }

// 0x803F8824 / 0x803F8840: forwarder, virtual slot 44 of the second argument with the first argument as parameter
extern "C" void* fn_803F8824(void* a, void* b) { return ((Slot44*)b)->v44(a); }
extern "C" void* fn_803F8840(void* a, void* b) { return ((Slot44*)b)->v44(a); }

// 0x803F885C: empty function
extern "C" void fn_803F885C() {}

// 0x803F8860: class id getter
extern "C" unsigned long fn_803F8860() { return lbl_805512A0; }

// 0x803F8868 / 0x803F88A0: QueryInterface by class id (this or 0)
extern "C" void* fn_803F8868(void* self, unsigned long id) {
    if (id == lbl_805512A0) return self;
    if (id == lbl_805512B8) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803F88A0(void* self, unsigned long id) {
    if (id == lbl_805512A0) return self;
    if (id == lbl_805512B8) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803F88D8: static initialiser of the TU (class descriptor + four-level registrar object)
extern "C" void fn_803F88D8() {
    ClassDesc* d = &lbl_80549418;
    d->name = lbl_8049DD98;
    d->idptr = &lbl_8054D9D0;
    d->p8 = 0;
    d->pC = &lbl_8054EED8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EEDC);
    lbl_8054EEDC = lbl_80497EA0; fn_80402030(&lbl_8054EEDC);
    lbl_8054EEDC = lbl_80498DE8; fn_80402030(&lbl_8054EEDC);
    lbl_8054EEDC = lbl_8049DD80; fn_80402030(&lbl_8054EEDC);
    lbl_8054EEDC = lbl_8049DD68; fn_80402030(&lbl_8054EEDC);
    __register_global_object(&lbl_8054EEDC, (void*)fn_803F8A0C, lbl_80549430);
}

// 0x803F89A8: deleting destructor of a three-level registrar (one null check per level)
extern "C" void* fn_803F89A8(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                fn_804012E8(self, 0);
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F8A0C: destructor of the four-level registrar object (used by the static initialiser)
extern "C" void* fn_803F8A0C(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    fn_804012E8(self, 0);
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F8A74 / 0x803F8A80: address of a static object
extern "C" void* fn_803F8A74() { return &lbl_80549490; }
extern "C" void* fn_803F8A80() { return &lbl_80549490; }

// 0x803F8A8C / 0x803F8A98: address of the static class descriptor
extern "C" void* fn_803F8A8C() { return &lbl_80549418; }
extern "C" void* fn_803F8A98() { return &lbl_80549418; }

// 0x803F8AA4: thunk, deleting destructor of the second base (this - 4); the del word is passed on unchanged
// (a short parameter or a plain call would add extsh; the cast keeps the original argument word)
#pragma dont_inline on
extern "C" void* fn_803F8AA4(void* self, long del) { return ((void* (*)(void*, long))fn_803F87A8)((char*)self - 4, del); }
#pragma dont_inline off
