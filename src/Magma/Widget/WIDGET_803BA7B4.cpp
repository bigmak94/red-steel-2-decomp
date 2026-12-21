// Magma widget class kit (packet D0647, speed mode = default "magma" profile, no extra header).
// Constructor with vptr, virtual forwarding thunks, class-id getter and QueryInterface chains, two deleting
// destructors (one through the Magma delete hook, one with a registry check), registrar destructor, static
// initialiser with a class descriptor and two registrations, and the descriptor accessors.

struct ClassDesc {                                 // static class descriptor (0x15 bytes, sizeof 0x18)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct MgmVirt {                                   // dispatch object: slot 10 is used (0x30 = 8 + 4*10)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10(void* a);
};

extern unsigned long lbl_80551060, lbl_805510E0, lbl_80550FC0, lbl_80550FA8;   // class ids
extern char lbl_80499C38[], lbl_80499D08[], lbl_80499CE0[], lbl_80497EA0[], lbl_80498DE8[];
extern char lbl_8049A838[], lbl_80499CF0[];
extern char lbl_8054D8E0, lbl_8054ECF8;
extern void* lbl_8054ECFC;                         // registrar object (vptr only), static
extern ClassDesc lbl_805411A8;                     // static class descriptor of this class
extern void* lbl_805411D8[];                       // static registry object (0x14 bytes)
extern char lbl_805411C0[], lbl_805411CC[];        // __register_global_object chain nodes
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)

extern "C" {
void* fn_803C7B8C(void*);                          // base constructor
void fn_803C7BBC(void*, long);                     // base destructor
void* fn_803C811C(void*, void*);                          // tail-called helper
long fn_80400FC8(void*, void*);                    // registry lookup (nonzero = found)
void fn_80400E64(void*, void*);                    // registry erase
void fn_804008CC(void*, long);                     // base destructor of the registry object
void fn_804012E8(void*, long);                     // registrar base destructor
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_8040085C(void*, long, long, long, long);   // registry constructor (size 0x14)
void fn_802A5A10(void*);                           // operator delete
void* __register_global_object(void*, void*, void*);
void* fn_803BAA54(void*, short);                   // deleting destructor of the registry object (below)
void* fn_803BAAC0(void*, short);                   // registrar destructor (below)
}

// 0x803BA7B4: constructor (base constructor, then the vptr)
extern "C" void* fn_803BA7B4(void* self) {
    fn_803C7B8C(self);
    *(void**)self = lbl_80499C38;
    return self;
}

// 0x803BA7F0: thunk (tail call)
extern "C" void* fn_803BA7F0(void* a, void* b) { return fn_803C811C(a, b); }

// 0x803BA7F4 / 0x803BA810: virtual forwarding, b->v10(a) (identical code)
extern "C" void* fn_803BA7F4(void* a, MgmVirt* b) { return b->v10(a); }
extern "C" void* fn_803BA810(void* a, MgmVirt* b) { return b->v10(a); }

// 0x803BA82C: scalar deleting destructor (base destructor, then the registry check or the Magma delete hook)
extern "C" void* fn_803BA82C(void* self, short del) {
    if (self) {
        fn_803C7BBC(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_805411D8, self)) fn_80400E64(lbl_805411D8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803BA8C0: class id of this class
extern "C" unsigned long fn_803BA8C0() { return lbl_80551060; }

// 0x803BA8C8 / 0x803BA900: QueryInterface by class id (this or 0), four ids
extern "C" void* fn_803BA8C8(void* self, unsigned long id) {
    if (id == lbl_80551060) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803BA900(void* self, unsigned long id) {
    if (id == lbl_80551060) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803BA938: empty function
extern "C" void fn_803BA938() {}

// 0x803BA93C: static initialiser (class descriptor, registrar object with four levels, registry object)
extern "C" void fn_803BA93C() {
    ClassDesc* d = &lbl_805411A8;
    d->name = lbl_80499D08;
    d->idptr = &lbl_8054D8E0;
    d->p8 = 0;
    d->pC = &lbl_8054ECF8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054ECFC);
    lbl_8054ECFC = lbl_80497EA0; fn_80402030(&lbl_8054ECFC);
    lbl_8054ECFC = lbl_80498DE8; fn_80402030(&lbl_8054ECFC);
    lbl_8054ECFC = lbl_8049A838; fn_80402030(&lbl_8054ECFC);
    lbl_8054ECFC = lbl_80499CF0; fn_80402030(&lbl_8054ECFC);
    __register_global_object(&lbl_8054ECFC, (void*)fn_803BAAC0, lbl_805411C0);
    fn_8040085C(lbl_805411D8, 0x14, 1, 0, 0);
    lbl_805411D8[0] = lbl_80499CE0;
    __register_global_object(lbl_805411D8, (void*)fn_803BAA54, lbl_805411CC);
}

// 0x803BAA54: deleting destructor of the registry object (base destructor fn_804008CC, delete hook)
extern "C" void* fn_803BAA54(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803BAAC0: destructor of the registrar object (four nested null checks around the base destructor)
extern "C" void* fn_803BAAC0(void* self, short del) {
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

// 0x803BAB28 / 0x803BAB34: address of the static class descriptor
extern "C" void* fn_803BAB28() { return &lbl_805411A8; }
extern "C" void* fn_803BAB34() { return &lbl_805411A8; }
