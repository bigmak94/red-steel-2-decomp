// Magma "Handler" class kit, first TU of packet D0726 (speed mode = default "magma" profile, no include).
// 0x803F8D78-0x803F8E84: empty function, static initialiser (class descriptor + registrar with four levels),
// class-id getter, deleting destructor. The registrar destructor has one nested null check per registration level.
struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern char lbl_8049DE40[];                        // class name string
extern char lbl_8054D9E0;                          // class id object
extern char lbl_8054EEE8;                          // pC of the descriptor
extern void* lbl_8054EEEC;                         // registrar object (vptr only), static
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049DD80[], lbl_8049DE28[];   // registrar levels
extern char lbl_80549480[];                        // __register_global_object chain node
extern ClassDesc lbl_80549468;                     // static class descriptor of the class
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)

extern "C" {
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803F8E4C(void* self, short del);          // registrar destructor, defined below
}

// 0x803F8D78: empty function
extern "C" void fn_803F8D78() {}

// 0x803F8D7C: static initialiser of the TU (class descriptor + four-level registrar object)
extern "C" void fn_803F8D7C() {
    ClassDesc* d = &lbl_80549468;
    d->name = lbl_8049DE40;
    d->idptr = &lbl_8054D9E0;
    d->p8 = 0;
    d->pC = &lbl_8054EEE8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EEEC);
    lbl_8054EEEC = lbl_80497EA0; fn_80402030(&lbl_8054EEEC);
    lbl_8054EEEC = lbl_80498DE8; fn_80402030(&lbl_8054EEEC);
    lbl_8054EEEC = lbl_8049DD80; fn_80402030(&lbl_8054EEEC);
    lbl_8054EEEC = lbl_8049DE28; fn_80402030(&lbl_8054EEEC);
    __register_global_object(&lbl_8054EEEC, (void*)fn_803F8E4C, lbl_80549480);
}

// 0x803F8E4C: destructor of the registrar object (four levels: one null check per registration)
extern "C" void* fn_803F8E4C(void* self, short del) {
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

// 0x803F8EB4 / 0x803F8EC0: address of the static class descriptor
extern "C" void* fn_803F8EB4() { return &lbl_80549468; }
extern "C" void* fn_803F8EC0() { return &lbl_80549468; }
