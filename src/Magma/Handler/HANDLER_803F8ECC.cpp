// Magma "Handler" class kit, second TU of packet D0726 (speed mode = default "magma" profile, no include).
// 0x803F8ECC-0x803F9048: constructor of a class with two vtables (second base at +4), deleting destructor,
// QueryInterface by class id (three ids), static initialiser (class descriptor + three-level registrar),
// and a secondary-base thunk (this - 4) to the deleting destructor.
struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct Obj2 {                                      // object: two vptrs (primary and second base), field at +8, flag at +0xc
    void* vptr0;
    void* vptr1;
    long zero;
    unsigned char flag;
};

extern char lbl_8049DE50[];                        // vtable of the class (primary base)
extern char lbl_8049DEA0[];                        // class name string
extern char lbl_8049DD80[], lbl_80497EA0[], lbl_80498DE8[];   // registrar levels
extern char lbl_8054D9E8;                          // class id object
extern char lbl_8054EEF0;                          // pC of the descriptor
extern void* lbl_8054EEF4;                         // registrar object (vptr only), static
extern char lbl_805494A8[];                        // __register_global_object chain node
extern ClassDesc lbl_80549490;                     // static class descriptor of the class
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern unsigned long lbl_805512B8, lbl_80550FC0, lbl_80550FA8;   // class ids of the QueryInterface

extern "C" {
void fn_803A969C(void* self, long del);            // base-class destructor
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803F89A8(void* self, short del);          // registrar destructor (other packet)
void* fn_803F8EF0(void* self, short del);          // deleting destructor, defined below
}

// 0x803F8ECC: constructor
extern "C" void fn_803F8ECC(Obj2* self, unsigned char flag) {
    self->zero = 0;
    self->vptr0 = lbl_8049DE50;
    self->vptr1 = lbl_8049DE50 + 0x44;
    self->flag = flag;
}

// 0x803F8EF0: scalar deleting destructor
extern "C" void* fn_803F8EF0(void* self, short del) {
    if (self) {
        fn_803A969C(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F8F5C: QueryInterface by class id (this or 0)
extern "C" void* fn_803F8F5C(void* self, unsigned long id) {
    if (id == lbl_805512B8) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803F8F88: static initialiser of the TU (class descriptor + three-level registrar object)
extern "C" void fn_803F8F88() {
    ClassDesc* d = &lbl_80549490;
    d->name = lbl_8049DEA0;
    d->idptr = &lbl_8054D9E8;
    d->p8 = 0;
    d->pC = &lbl_8054EEF0;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EEF4);
    lbl_8054EEF4 = lbl_80497EA0; fn_80402030(&lbl_8054EEF4);
    lbl_8054EEF4 = lbl_80498DE8; fn_80402030(&lbl_8054EEF4);
    lbl_8054EEF4 = lbl_8049DD80; fn_80402030(&lbl_8054EEF4);
    __register_global_object(&lbl_8054EEF4, (void*)fn_803F89A8, lbl_805494A8);
}

// 0x803F9044: thunk to the deleting destructor for the second base (this - 4). The call goes through a cast of the
// callee to (void*, long): a typed call would extend `del` (extsh) which the original does not do; the tail call stays `b`.
#pragma dont_inline on
extern "C" void* fn_803F9044(void* self, long del) {
    return ((void* (*)(void*, long))fn_803F8EF0)((char*)self - 4, del);
}
#pragma dont_inline reset
