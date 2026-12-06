// Magma timing-strategy TU (packet D0770, speed mode = default "magma" profile, no extra header).
// Static initialiser of the TimingStrategy class kit: class descriptor stores, one-level registrar object,
// __register_global_object. Same shape as the ActionCaller pilot (src/Magma/Action/ACTION_803A050C.cpp).
struct ClassDesc {                                 // static class descriptor (0x15 bytes, padded to 0x18)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_8054C7C0;                     // static class descriptor of TimingStrategy
extern char lbl_8049F6B0[];                        // class name string "TimingStrategy"
extern char lbl_8049F558[];                        // registrar vtable (per level)
extern void* lbl_8054F000;                         // registrar object (vptr only), static
extern char lbl_8054C7D8[];                        // __register_global_object chain node
extern "C" {
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_80411F48();                                // registrar destructor (registered below)
void* __register_global_object(void* obj, void* dtor, void* chain);
}

// 0x80412828: static initialiser of the TimingStrategy TU
extern "C" void fn_80412828() {
    ClassDesc* d = &lbl_8054C7C0;
    d->name = lbl_8049F6B0;
    d->idptr = 0;
    d->p8 = 0;
    d->pC = 0;
    d->b10 = 0; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054F000);
    lbl_8054F000 = lbl_8049F558; fn_80402030(&lbl_8054F000);
    __register_global_object(&lbl_8054F000, (void*)fn_80411F48, lbl_8054C7D8);
}
