// Magma widget class kit (packet D0648, speed mode = default "magma" profile, no extra header).
// Class-id getters, a double-dispatch pair, QueryInterface by class id, deleting destructors, a singleton
// getter and the static initialiser of the TU with two registrar objects.

// Class ids (4-byte values, small data)
extern unsigned long lbl_80551028, lbl_80551068, lbl_80551020, lbl_80551018;
extern unsigned long lbl_80550FF8, lbl_805510E0, lbl_80550FC0, lbl_80550FA8;

extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern char lbl_80499DF8[], lbl_80499DD0[], lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_80499458[];
extern char lbl_804996B0[], lbl_804997A8[], lbl_80499898[], lbl_80499DE0[];
extern char lbl_8054D8E8, lbl_8054ED00, lbl_8054121C[], lbl_80541210[];

// registrar object (vptr only, small data) and the singleton / container objects (big data)
extern void* lbl_8054ED04;
struct Singleton_805411F8 {                         // 0x15 bytes: vptr, two pointers, a count, five flags
    void* vptr; void* p4; unsigned long n8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern Singleton_805411F8 lbl_805411F8;
struct Container_80541228 { void* vptr; char pad[0x74]; };   // 0x78 bytes, vptr at 0
extern Container_80541228 lbl_80541228;

extern "C" {
void fn_803B0A14(void* self, long del);            // base-class destructor
void fn_804008CC(void* self, long del);            // base-class destructor (other class)
long fn_80400FC8(void* container, void* obj);      // container lookup (non-zero when found)
void fn_80400E64(void* container, void* obj);      // container remove
void fn_8040085C(void* obj, long size, long count, long ctor, long dtor);
void fn_804012AC(void* registrar);                 // registrar base constructor
void fn_80402030(void* registrar);                 // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803BAE64(void* self, short del);
void* fn_803BAED0(void* self, short del);
}

// Double-dispatch target: the virtual slot at 0x4c is index 17 (two header words)
struct Visitor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(void* arg);
};

// 0x803BAB40: class id getter
extern "C" unsigned long fn_803BAB40() { return lbl_80551028; }

// 0x803BAB48: tail call of virtual slot 17 of the second argument, first argument passed on
extern "C" void fn_803BAB48(void* a, Visitor* b) { b->v17(a); }

// 0x803BAB64: empty virtual default
extern "C" void fn_803BAB64() {}

// 0x803BAB68: same as fn_803BAB48
extern "C" void fn_803BAB68(void* a, Visitor* b) { b->v17(a); }

// 0x803BAB84: scalar deleting destructor; four nested null checks around the base destructor,
// then a container lookup decides between removing from the container and the delete hook
extern "C" void* fn_803BAB84(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    fn_803B0A14(self, 0);
                }
            }
        }
        if (del > 0 && self) {
            if (fn_80400FC8(&lbl_80541228, self)) fn_80400E64(&lbl_80541228, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803BAC24: class id getter
extern "C" unsigned long fn_803BAC24() { return lbl_80551068; }

// 0x803BAC2C / 0x803BAC94: QueryInterface by class id (this or 0)
extern "C" void* fn_803BAC2C(void* self, unsigned long id) {
    if (id == lbl_80551068) return self;
    if (id == lbl_80551028) return self;
    if (id == lbl_80551020) return self;
    if (id == lbl_80551018) return self;
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803BAC94(void* self, unsigned long id) {
    if (id == lbl_80551068) return self;
    if (id == lbl_80551028) return self;
    if (id == lbl_80551020) return self;
    if (id == lbl_80551018) return self;
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803BACFC: static initialiser of the TU (two singletons, registrar object with eight levels)
extern "C" void fn_803BACFC() {
    lbl_805411F8.vptr = lbl_80499DF8;
    lbl_805411F8.p4 = &lbl_8054D8E8;
    lbl_805411F8.n8 = 0;
    lbl_805411F8.pC = &lbl_8054ED00;
    lbl_805411F8.b10 = 1;
    lbl_805411F8.b11 = 0;
    lbl_805411F8.b12 = 0;
    lbl_805411F8.b13 = 0;
    lbl_805411F8.b14 = 0;
    fn_804012AC(&lbl_8054ED04);
    lbl_8054ED04 = lbl_80497EA0; fn_80402030(&lbl_8054ED04);
    lbl_8054ED04 = lbl_80498DE8; fn_80402030(&lbl_8054ED04);
    lbl_8054ED04 = lbl_8049A838; fn_80402030(&lbl_8054ED04);
    lbl_8054ED04 = lbl_80499458; fn_80402030(&lbl_8054ED04);
    lbl_8054ED04 = lbl_804996B0; fn_80402030(&lbl_8054ED04);
    lbl_8054ED04 = lbl_804997A8; fn_80402030(&lbl_8054ED04);
    lbl_8054ED04 = lbl_80499898; fn_80402030(&lbl_8054ED04);
    lbl_8054ED04 = lbl_80499DE0; fn_80402030(&lbl_8054ED04);
    __register_global_object(&lbl_8054ED04, (void*)fn_803BAED0, lbl_80541210);
    fn_8040085C(&lbl_80541228, 0x78, 1, 0, 0);
    lbl_80541228.vptr = lbl_80499DD0;
    __register_global_object(&lbl_80541228, (void*)fn_803BAE64, lbl_8054121C);
}

// 0x803BAE64: scalar deleting destructor (base destructor, then the delete hook)
extern "C" void* fn_803BAE64(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803BAED0: destructor of the registrar object (eight nested null checks around the base destructor)
extern "C" void* fn_803BAED0(void* self, short del) {
    if (self) {
        if (self) {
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
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803BAF48 / 0x803BAF54: address of the singleton
extern "C" void* fn_803BAF48() { return &lbl_805411F8; }
extern "C" void* fn_803BAF54() { return &lbl_805411F8; }
