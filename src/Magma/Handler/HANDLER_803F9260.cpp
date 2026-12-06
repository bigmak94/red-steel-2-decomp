// Magma handler class kit (packet D0728, speed mode = default "magma" profile, no include).
// 0x803F9260-0x803F934C: class-id getter, static initialiser (class descriptor + five-step registrar object),
// registrar destructor.

struct ClassDesc {                                 // static class descriptor (0x15 bytes, padded to 0x18)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern unsigned long lbl_805512A8;                 // class id of this handler (getter fn_803F9260)
extern ClassDesc lbl_805494E0;                     // static class descriptor
extern char lbl_8049DEE8[];                        // class name string
extern char lbl_8054D9F8;                          // descriptor id object (address only)
extern char lbl_8054EF00;                          // descriptor pC object (address only)
extern void* lbl_8054EF04;                         // registrar object (vptr only), static
extern char lbl_805494F8[];                        // __register_global_object chain node
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049DD80[], lbl_8049DE00[], lbl_8049DED0[];

extern "C" {
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803F934C(void* self, short del);          // registrar destructor (defined below)
}

// 0x803F9260: returns the class id of this handler
extern "C" unsigned long fn_803F9260() { return lbl_805512A8; }

// 0x803F9268: static initialiser of the TU (class descriptor + five-level registrar object)
extern "C" void fn_803F9268() {
    ClassDesc* d = &lbl_805494E0;
    d->name = lbl_8049DEE8;
    d->idptr = &lbl_8054D9F8;
    d->p8 = 0;
    d->pC = &lbl_8054EF00;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EF04);
    lbl_8054EF04 = lbl_80497EA0; fn_80402030(&lbl_8054EF04);
    lbl_8054EF04 = lbl_80498DE8; fn_80402030(&lbl_8054EF04);
    lbl_8054EF04 = lbl_8049DD80; fn_80402030(&lbl_8054EF04);
    lbl_8054EF04 = lbl_8049DE00; fn_80402030(&lbl_8054EF04);
    lbl_8054EF04 = lbl_8049DED0; fn_80402030(&lbl_8054EF04);
    __register_global_object(&lbl_8054EF04, (void*)fn_803F934C, lbl_805494F8);
}

// 0x803F934C: destructor of the registrar object (five inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803F934C(void* self, short del) {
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

// 0x803F93B8 / 0x803F93C4: address of the static class descriptor
extern "C" ClassDesc* fn_803F93B8() { return &lbl_805494E0; }
extern "C" ClassDesc* fn_803F93C4() { return &lbl_805494E0; }
