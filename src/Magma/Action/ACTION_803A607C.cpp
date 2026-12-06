// Magma action class kit (packet D0612, whole TU): static initialiser (class descriptor + six-level registrar
// object), registrar destructor, and two address getters of the class descriptor. Same shape as the pilot
// src/Magma/Action/ACTION_803A050C.cpp. Magma speed mode = the default "magma" profile (no extra header).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_8053FAA0;                    // static class descriptor of this class
extern char lbl_80498BB0[];                       // class name string
extern char lbl_8054D858;                         // id pointer of this class
extern char lbl_8054EC40;                         // class descriptor pC target
extern char lbl_8053FAB8[];                       // __register_global_object chain node
extern void* lbl_8054EC44;                        // registrar object (vptr only), static
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497E70[], lbl_80498B98[];

extern "C" {
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803A6174(void* self, short del);          // registrar destructor (defined below)
}

// ---- 0x803A607C: static initialiser of the TU (class descriptor + six-level registrar object)
extern "C" void fn_803A607C() {
    ClassDesc* d = &lbl_8053FAA0;
    d->name = lbl_80498BB0;
    d->idptr = &lbl_8054D858;
    d->p8 = 0;
    d->pC = &lbl_8054EC40;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC44);
    lbl_8054EC44 = lbl_80497EA0; fn_80402030(&lbl_8054EC44);
    lbl_8054EC44 = lbl_80498DE8; fn_80402030(&lbl_8054EC44);
    lbl_8054EC44 = lbl_8049B1A8; fn_80402030(&lbl_8054EC44);
    lbl_8054EC44 = lbl_80497E88; fn_80402030(&lbl_8054EC44);
    lbl_8054EC44 = lbl_80497E70; fn_80402030(&lbl_8054EC44);
    lbl_8054EC44 = lbl_80498B98; fn_80402030(&lbl_8054EC44);
    __register_global_object(&lbl_8054EC44, (void*)fn_803A6174, lbl_8053FAB8);
}

// ---- 0x803A6174: destructor of the registrar object (six inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803A6174(void* self, short del) {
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

// ---- 0x803A61E4 / 0x803A61F0: address of the static class descriptor
extern "C" void* fn_803A61E4() { return &lbl_8053FAA0; }
extern "C" void* fn_803A61F0() { return &lbl_8053FAA0; }
