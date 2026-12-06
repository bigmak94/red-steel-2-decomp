// Magma "ActionPopPage" class kit (packet D0609): constructor, deleting destructor, virtual-call helper,
// class-id getter, QueryInterface-style casts, static initialiser, registrar destructor, descriptor getters.
// Magma speed mode = the default "magma" profile (no extra header).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct Mgr {                                       // global manager object, virtual slot 9 = offset 0x2c
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void* v9();
};

extern "C" {
void fn_8039F97C(void* self);                      // base-class constructor
void* fn_8039F9C0(void* self, short del);          // base-class deleting destructor
void* fn_804061E4(void* self, long zero);
void fn_803E5EB0(void* o, long a, signed char b, long c);
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803A5404(void* self, short del);          // registrar destructor (defined below)
}

extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern char lbl_80498878[];                       // vtable of this class
extern char lbl_80498948[];                       // class name string "ActionPopPage"
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497E70[], lbl_80498930[];
extern char lbl_8054D848;                         // class identifier pointer target
extern char lbl_8054EC30;                         // class descriptor pC target
extern void* lbl_8054EC34;                        // registrar object (vptr only), static
extern char lbl_8053FA40[];                       // __register_global_object chain node
extern ClassDesc lbl_8053FA28;                    // static class descriptor of ActionPopPage
extern Mgr* lbl_8054EB10;                         // global manager pointer
extern unsigned long lbl_80550F90, lbl_80550F20, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;

// 0x803A5158: constructor (base constructor, then the vtable pointer)
extern "C" void* fn_803A5158(void* self) {
    fn_8039F97C(self);
    *(void**)self = lbl_80498878;
    return self;
}

// 0x803A5194: scalar deleting destructor
extern "C" void* fn_803A5194(void* self, short del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A5200: virtual call on the global manager, then a flag update on the object (returns 0)
struct Obj10 { char pad[0x10]; long b10; };
extern "C" void* fn_803A5200(void* self) {
    Obj10* o = (Obj10*)fn_804061E4(self, 0);
    void* m = lbl_8054EB10->v9();
    fn_803E5EB0(m, 0, (signed char)o->b10, 0);
    return 0;
}

// 0x803A525C: pointer to the secondary base (this + 4)
extern "C" void* fn_803A525C(void* self) { return (char*)self + 4; }

// 0x803A5264: class id of ActionPopPage
extern "C" unsigned long fn_803A5264() { return lbl_80550F90; }

// 0x803A526C: QueryInterface by class id (this or 0)
extern "C" void* fn_803A526C(void* self, unsigned long id) {
    if (id == lbl_80550F90) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803A52BC: QueryInterface by class id (same chain, second secondary base)
extern "C" void* fn_803A52BC(void* self, unsigned long id) {
    if (id == lbl_80550F90) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// ---- 0x803A530C: static initialiser of the ActionPopPage TU (class descriptor + six-level registrar object)
extern "C" void fn_803A530C() {
    lbl_8053FA28.name = lbl_80498948;
    ClassDesc* d = &lbl_8053FA28;
    d->idptr = &lbl_8054D848;
    d->p8 = 0;
    d->pC = &lbl_8054EC30;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC34);
    lbl_8054EC34 = lbl_80497EA0; fn_80402030(&lbl_8054EC34);
    lbl_8054EC34 = lbl_80498DE8; fn_80402030(&lbl_8054EC34);
    lbl_8054EC34 = lbl_8049B1A8; fn_80402030(&lbl_8054EC34);
    lbl_8054EC34 = lbl_80497E88; fn_80402030(&lbl_8054EC34);
    lbl_8054EC34 = lbl_80497E70; fn_80402030(&lbl_8054EC34);
    lbl_8054EC34 = lbl_80498930; fn_80402030(&lbl_8054EC34);
    __register_global_object(&lbl_8054EC34, (void*)fn_803A5404, lbl_8053FA40);
}

// ---- 0x803A5404: destructor of the registrar object (six inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803A5404(void* self, short del) {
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

// 0x803A5474 / 0x803A5480: address of the static class descriptor
extern "C" void* fn_803A5474() { return &lbl_8053FA28; }
extern "C" void* fn_803A5480() { return &lbl_8053FA28; }
