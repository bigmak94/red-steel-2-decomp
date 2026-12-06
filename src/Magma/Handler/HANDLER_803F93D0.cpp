// Magma handler class kit (packet D0728, speed mode = default "magma" profile, no include).
// 0x803F93D0-0x803F9534: class-id getter, static initialiser (class descriptor + five-step registrar object),
// registrar destructor, and two address-of-descriptor helpers.

struct ClassDesc {                                 // static class descriptor (0x15 bytes, padded to 0x18)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern unsigned long lbl_805512B0;                 // class id of this handler (getter fn_803F93D0)
extern ClassDesc lbl_80549508;                     // static class descriptor
extern char lbl_8049DF18[];                        // class name string
extern char lbl_8054DA00;                          // descriptor id object (address only)
extern char lbl_8054EF08;                          // descriptor pC object (address only)
extern void* lbl_8054EF0C;                         // registrar object (vptr only), static
extern char lbl_80549520[];                        // __register_global_object chain node
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049DD80[], lbl_8049DE28[], lbl_8049DF00[];

extern "C" {
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803F94BC(void* self, short del);          // registrar destructor (defined below)
}

// 0x803F93D0: returns the class id of this handler
extern "C" unsigned long fn_803F93D0() { return lbl_805512B0; }

// 0x803F93D8: static initialiser of the TU (class descriptor + five-level registrar object)
extern "C" void fn_803F93D8() {
    ClassDesc* d = &lbl_80549508;
    d->name = lbl_8049DF18;
    d->idptr = &lbl_8054DA00;
    d->p8 = 0;
    d->pC = &lbl_8054EF08;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EF0C);
    lbl_8054EF0C = lbl_80497EA0; fn_80402030(&lbl_8054EF0C);
    lbl_8054EF0C = lbl_80498DE8; fn_80402030(&lbl_8054EF0C);
    lbl_8054EF0C = lbl_8049DD80; fn_80402030(&lbl_8054EF0C);
    lbl_8054EF0C = lbl_8049DE28; fn_80402030(&lbl_8054EF0C);
    lbl_8054EF0C = lbl_8049DF00; fn_80402030(&lbl_8054EF0C);
    __register_global_object(&lbl_8054EF0C, (void*)fn_803F94BC, lbl_80549520);
}

// 0x803F94BC: destructor of the registrar object (five inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803F94BC(void* self, short del) {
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
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F9528 / 0x803F9534: address of the static class descriptor
extern "C" ClassDesc* fn_803F9528() { return &lbl_80549508; }
extern "C" ClassDesc* fn_803F9534() { return &lbl_80549508; }
