// Magma "IScrollable" class kit (packet D0642): static initialiser, class-descriptor getters, registrar
// destructor. Magma speed mode = the default "magma" profile (no extra header). Same shape as ACTION_803A050C.cpp.
struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_80540EE0;                    // static class descriptor of IScrollable
extern char lbl_80499AA0[];                       // class name string "IScrollable"
extern char lbl_8054D8D0;                         // idptr block (class id word)
extern char lbl_8054ECE8;                         // pC block
extern void* lbl_8054ECEC;                        // registrar object (vptr only), static
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_80499A88[];   // registration vtables
extern char lbl_80540EF8[];                       // __register_global_object chain node

extern "C" {
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803B7208(void* self, short del);          // registrar destructor (defined below)
}

// 0x803B7138: static initialiser of the IScrollable TU (class descriptor + four-level registrar object)
extern "C" void fn_803B7138() {
    ClassDesc* d = &lbl_80540EE0;
    d->name = lbl_80499AA0;
    d->idptr = &lbl_8054D8D0;
    d->p8 = 0;
    d->pC = &lbl_8054ECE8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054ECEC);
    lbl_8054ECEC = lbl_80497EA0; fn_80402030(&lbl_8054ECEC);
    lbl_8054ECEC = lbl_80498DE8; fn_80402030(&lbl_8054ECEC);
    lbl_8054ECEC = lbl_8049A838; fn_80402030(&lbl_8054ECEC);
    lbl_8054ECEC = lbl_80499A88; fn_80402030(&lbl_8054ECEC);
    __register_global_object(&lbl_8054ECEC, (void*)fn_803B7208, lbl_80540EF8);
}

// 0x803B7208: destructor of the registrar object (four inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803B7208(void* self, short del) {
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

// 0x803B7270 / 0x803B727C: address of the static class descriptor
extern "C" void* fn_803B7270() { return &lbl_80540EE0; }
extern "C" void* fn_803B727C() { return &lbl_80540EE0; }
