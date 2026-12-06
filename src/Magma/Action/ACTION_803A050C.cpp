// Magma "ActionCaller" class kit (pilot packet D0595): class-id getters, QueryInterface-style casts, deleting
// destructor, factory, static initialiser. Magma speed mode = the default "magma" profile (no extra header).
struct MgmString { char buf[12]; };

extern unsigned long lbl_80550F20, lbl_80550F30, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern char lbl_80498068[];                       // class name string "ActionCaller"
struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_8053F6B8;                    // static class descriptor of ActionCaller

extern "C" {
void* fn_8039F9C0(void* self, short del);         // base-class deleting destructor
void MgmString_ctor(MgmString*, const char*);      // placeholder name, see fn_8039FB8C
void* fn_8039FB8C(MgmString*, const char*);        // MgmString::MgmString(const char*)
void fn_80405DA4(void* self, MgmString* name, void** out);
void fn_8038F8CC(MgmString*, long);                // MgmString::~MgmString
}

// 0x803A050C: returns the class id of ActionCaller
extern "C" unsigned long fn_803A050C() { return lbl_80550F20; }

struct Base { virtual ~Base(); };
// 0x803A0514: scalar deleting destructor
extern "C" void* fn_803A0514(void* self, short del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

struct Created {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void Release(long a, long b);   // slot 0x44
};
// 0x803A0580: factory for the class' default instance (the result is always dropped: returns 0)
// NONMATCHING: 93.6% the original builds the MgmString with a real constructor call (name literal evaluated before `this`);
// the out-of-line string ctor has no C++ name, so only the argument order differs
extern "C" void* fn_803A0580(void* self) {
    Created* created = 0;
    MgmString name;
    fn_8039FB8C(&name, lbl_80498068);
    fn_80405DA4(self, &name, (void**)&created);
    fn_8038F8CC(&name, 0);
    if (created) created->Release(1, 0);
    return 0;
}

// 0x803A0604: class id of the parent class
extern "C" unsigned long fn_803A0604() { return lbl_80550F30; }

// 0x803A060C / 0x803A065C: QueryInterface by class id (this or 0)
extern "C" void* fn_803A060C(void* self, unsigned long id) {
    if (id == lbl_80550F30) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803A065C(void* self, unsigned long id) {
    if (id == lbl_80550F30) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803A0818 / 0x803A0824: address of the static class descriptor
extern "C" void* fn_803A0818() { return &lbl_8053F6B8; }
extern "C" void* fn_803A0824() { return &lbl_8053F6B8; }

// ---- 0x803A06AC: static initialiser of the ActionCaller TU (class descriptor + six-level registrar object)
extern char lbl_8053F6D0[];                        // __register_global_object chain node
extern void* lbl_8054EBCC;                         // registrar object (vptr only), static
extern char lbl_8054D7F0, lbl_8054EBC8;
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497E70[], lbl_80498050[];
extern "C" {
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void* fn_803A07A8(void* self, short del);
void fn_804012E8(void* self, long del);               // registrar base destructor
void fn_802A5A10(void* p);                             // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
}
extern "C" void fn_803A06AC() {
    ClassDesc* d = &lbl_8053F6B8;
    d->name = lbl_80498068 + 0x67;
    d->idptr = &lbl_8054D7F0;
    d->p8 = 0;
    d->pC = &lbl_8054EBC8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EBCC);
    lbl_8054EBCC = lbl_80497EA0; fn_80402030(&lbl_8054EBCC);
    lbl_8054EBCC = lbl_80498DE8; fn_80402030(&lbl_8054EBCC);
    lbl_8054EBCC = lbl_8049B1A8; fn_80402030(&lbl_8054EBCC);
    lbl_8054EBCC = lbl_80497E88; fn_80402030(&lbl_8054EBCC);
    lbl_8054EBCC = lbl_80497E70; fn_80402030(&lbl_8054EBCC);
    lbl_8054EBCC = lbl_80498050; fn_80402030(&lbl_8054EBCC);
    __register_global_object(&lbl_8054EBCC, (void*)fn_803A07A8, lbl_8053F6D0);
}

// ---- 0x803A07A8: destructor of the registrar object (six inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803A07A8(void* self, short del) {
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
