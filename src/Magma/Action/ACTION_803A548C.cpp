// Magma action class kit (packet D0610, speed mode = the default "magma" profile, no extra header).
// Class kit shape as in the pilot ACTION_803A050C.cpp: constructor, deleting destructor, class-id getters,
// QueryInterface-style casts, static class descriptor, static initialiser and registrar destructor.
struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_8053FA50;                    // static class descriptor of this class
extern char lbl_8053FA68[];                       // __register_global_object chain node
extern char lbl_80498958[];                       // vtable of this class
extern char lbl_80498A28[];                       // class name string
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern unsigned long lbl_805510E8, lbl_80550F28, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern unsigned long lbl_80550F98, lbl_80550F20, lbl_80551158;
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497E70[], lbl_80498A10[];
extern char lbl_8054D850, lbl_8054EC38;           // descriptor pointers (address only)
extern void* lbl_8054EC3C;                        // registrar object (vptr only), static

// virtual interface used by the body (slot 1 at 0xC, slot 9 at 0x2C: (offset - 8) / 4)
struct MgmIface {
    virtual void v0();
    virtual void* v1(unsigned long a);
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8();
    virtual void* v9();
};
extern MgmIface* lbl_8054EB10;

extern "C" {
void fn_8039F97C(void*);                          // base-class constructor
void* fn_8039F9C0(void* self, short del);         // base-class deleting destructor
void* fn_804061E4(void* self, long index);        // component accessor
void* fn_803AA90C(void* p);
void fn_803E5B94(void* self, void* a, unsigned char b, signed char c);   // member: this = v9() result
unsigned long fn_803E8188();
void fn_803D4AB4(void* a, unsigned char* p);
void fn_804012AC(void*);                          // registrar base constructor
void fn_80402030(void*);                          // per-level registration step
void fn_804012E8(void* self, long del);           // registrar base destructor
void fn_802A5A10(void* p);                        // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803A5834(void* self, short del);         // registrar destructor (defined below)
}

// 0x803A548C: constructor (base constructor, then the vptr)
extern "C" void* fn_803A548C(void** self) {
    fn_8039F97C(self);
    *self = lbl_80498958;
    return self;
}

// 0x803A54C8: scalar deleting destructor
extern "C" void* fn_803A54C8(void* self, short del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A5534: calls through the component chain (no return value; returns 0)
extern "C" void* fn_803A5534(void* self) {
    void* r30;
    void* a = fn_803AA90C(*(void**)((char*)fn_804061E4(self, 0) + 0x10));
    if (a) {
        r30 = ((MgmIface*)a)->v1(lbl_80551158);
    } else {
        r30 = 0;
    }
    if (r30) {
        unsigned char b = *(unsigned char*)((char*)fn_804061E4(self, 1) + 0x10);
        void* p = fn_804061E4(self, 2);
        fn_803E5B94(lbl_8054EB10->v9(), r30, b, (signed char)*(long*)((char*)p + 0x10));
        if (*(unsigned char*)((char*)fn_804061E4(self, 3) + 0x10)) {
            lbl_8054EB10->v9();
            unsigned char t = (unsigned char)(fn_803E8188() >> 24);
            fn_803D4AB4(r30, &t);
        }
    }
    return 0;
}

// 0x803A5644: QueryInterface by class id (this or 0)
extern "C" void* fn_803A5644(void* self, unsigned long id) {
    if (id == lbl_805510E8) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803A5694: class id of this class
extern "C" unsigned long fn_803A5694() { return lbl_80550F98; }

// 0x803A569C / 0x803A56EC: QueryInterface by class id (this or 0)
extern "C" void* fn_803A569C(void* self, unsigned long id) {
    if (id == lbl_80550F98) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803A56EC(void* self, unsigned long id) {
    if (id == lbl_80550F98) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// ---- 0x803A573C: static initialiser of the TU (class descriptor + six-level registrar object)
extern "C" void fn_803A573C() {
    ClassDesc* d = &lbl_8053FA50;
    d->name = lbl_80498A28;
    d->idptr = &lbl_8054D850;
    d->p8 = 0;
    d->pC = &lbl_8054EC38;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC3C);
    lbl_8054EC3C = lbl_80497EA0; fn_80402030(&lbl_8054EC3C);
    lbl_8054EC3C = lbl_80498DE8; fn_80402030(&lbl_8054EC3C);
    lbl_8054EC3C = lbl_8049B1A8; fn_80402030(&lbl_8054EC3C);
    lbl_8054EC3C = lbl_80497E88; fn_80402030(&lbl_8054EC3C);
    lbl_8054EC3C = lbl_80497E70; fn_80402030(&lbl_8054EC3C);
    lbl_8054EC3C = lbl_80498A10; fn_80402030(&lbl_8054EC3C);
    __register_global_object(&lbl_8054EC3C, (void*)fn_803A5834, lbl_8053FA68);
}

// ---- 0x803A5834: destructor of the registrar object (six inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803A5834(void* self, short del) {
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

// 0x803A58A4 / 0x803A58B0: address of the static class descriptor
extern "C" void* fn_803A58A4() { return &lbl_8053FA50; }
extern "C" void* fn_803A58B0() { return &lbl_8053FA50; }
