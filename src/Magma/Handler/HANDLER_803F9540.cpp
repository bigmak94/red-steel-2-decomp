// Magma "TextScrollerPageHandler" class kit (packet D0729, speed mode = default "magma" profile, no include).
// 0x803F9540-0x803F96C8: class-id getter, static initialiser (class descriptor + six-level registrar object),
// registrar destructor, and two address-of-descriptor helpers.

struct ClassDesc {                                 // static class descriptor (0x15 bytes, padded to 0x18)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern unsigned long lbl_805512C0;                 // class id of TextScrollerPageHandler (getter fn_803F9540)
extern ClassDesc lbl_80549530;                     // static class descriptor
extern char lbl_8049DF50[];                        // class name string "TextScrollerPageHandler"
extern char lbl_8054DA08;                          // descriptor id object (address only)
extern char lbl_8054EF10;                          // descriptor pC object (address only)
extern void* lbl_8054EF14;                         // registrar object (vptr only), static
extern char lbl_80549548[];                        // __register_global_object chain node
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049DD80[], lbl_8049DD68[], lbl_8049DEA8[], lbl_8049DF38[];

extern "C" {
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803F9640(void* self, short del);          // registrar destructor (defined below)
}

// 0x803F9540: returns the class id of TextScrollerPageHandler
extern "C" unsigned long fn_803F9540() { return lbl_805512C0; }

// 0x803F9548: static initialiser of the TU (class descriptor + six-level registrar object)
extern "C" void fn_803F9548() {
    ClassDesc* d = &lbl_80549530;
    d->name = lbl_8049DF50;
    d->idptr = &lbl_8054DA08;
    d->p8 = 0;
    d->pC = &lbl_8054EF10;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EF14);
    lbl_8054EF14 = lbl_80497EA0; fn_80402030(&lbl_8054EF14);
    lbl_8054EF14 = lbl_80498DE8; fn_80402030(&lbl_8054EF14);
    lbl_8054EF14 = lbl_8049DD80; fn_80402030(&lbl_8054EF14);
    lbl_8054EF14 = lbl_8049DD68; fn_80402030(&lbl_8054EF14);
    lbl_8054EF14 = lbl_8049DEA8; fn_80402030(&lbl_8054EF14);
    lbl_8054EF14 = lbl_8049DF38; fn_80402030(&lbl_8054EF14);
    __register_global_object(&lbl_8054EF14, (void*)fn_803F9640, lbl_80549548);
}

// 0x803F9640: destructor of the registrar object (six inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803F9640(void* self, short del) {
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

// 0x803F96B0 / 0x803F96BC: address of the static class descriptor
extern "C" ClassDesc* fn_803F96B0() { return &lbl_80549530; }
extern "C" ClassDesc* fn_803F96BC() { return &lbl_80549530; }
