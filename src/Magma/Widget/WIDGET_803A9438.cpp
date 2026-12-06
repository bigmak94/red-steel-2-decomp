// Magma "DisplayConfiguration" class kit (packet D0618, whole TU, speed mode = the default "magma" profile).
// Class kit shape as in the verified pilot src/Magma/Action/ACTION_803A050C.cpp.

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_8053FB18;                    // static class descriptor of DisplayConfiguration (0x18 bytes)
extern char lbl_80498D88[];                       // class name string "DisplayConfiguration"
extern unsigned long lbl_8054D870;                // class id (idptr)
extern unsigned long lbl_8054EC60;                // class id of the parent (pC)
extern char* lbl_8054EB10;                        // global singleton pointer (manager object)

struct Entry {                                    // element with an id at +8 (vector element of the manager)
    char pad[4]; unsigned long a; unsigned long id; char rest[0x40];
};

extern "C" {
void fn_804012AC(void*);                          // registrar base constructor
void fn_804012E8(void* self, long del);           // registrar base destructor
void fn_80402030(void*);                          // per-level registration step
void fn_802A5A10(void* p);                        // operator delete
void* fn_803AA4A8(void* vec, unsigned long* key); // vector search by id (element or 0)
void* fn_803AE11C(void* obj, unsigned long* key); // search of obj's list by id (element or 0)
void* __register_global_object(void* obj, void* dtor, void* chain);
}

// 0x803A9438: no-op (empty virtual slot)
extern "C" void fn_803A9438() {}

// 0x803A943C: copy the two id words (+4, +8) of a 12-byte entry
extern "C" void fn_803A943C(Entry* dst, const Entry* src) {
    dst->a = src->a;
    dst->id = src->id;
}

// 0x803A9450: resolve an id pair. *outA = the entry (p itself if p->id matches, else the manager's lookup),
// *outB = the result of fn_803AE11C for the second id. Returns 0/1 (see the asm: stored *outB is a boolean value).
// NONMATCHING: 96.4% register/store order of the id copy (the original copies the id after the *outA test)
extern "C" long fn_803A9450(Entry* self, void** outA, void** outB, Entry* p) {
    *outA = 0;
    *outB = 0;
    unsigned long id = self->a;
    if (id == 0) return 1;
    if (id == p->id) {
        *outA = p;
    } else {
        unsigned long key = id;
        *outA = fn_803AA4A8(lbl_8054EB10 + 0x80, &key);
    }
    if (*outA == 0) return 0;
    if (self->id == 0) return 1;
    unsigned long key2 = self->id;
    void* r = *outA ? fn_803AE11C(*outA, &key2) : 0;
    *outB = r;
    return r != 0;
}

// 0x803A952C: static initialiser of the DisplayConfiguration TU (class descriptor + five-level registrar object)
extern void* lbl_8054EC64;                        // registrar object (vptr only), static
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80498D70[];
extern char lbl_8053FB30[];                       // __register_global_object chain node
extern "C" void* fn_803A9610(void* self, short del);

extern "C" void fn_803A952C() {
    ClassDesc* d = &lbl_8053FB18;
    d->name = lbl_80498D88;
    d->idptr = &lbl_8054D870;
    d->p8 = 0;
    d->pC = &lbl_8054EC60;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC64);
    lbl_8054EC64 = lbl_80497EA0; fn_80402030(&lbl_8054EC64);
    lbl_8054EC64 = lbl_80498DE8; fn_80402030(&lbl_8054EC64);
    lbl_8054EC64 = lbl_8049B1A8; fn_80402030(&lbl_8054EC64);
    lbl_8054EC64 = lbl_80497E88; fn_80402030(&lbl_8054EC64);
    lbl_8054EC64 = lbl_80498D70; fn_80402030(&lbl_8054EC64);
    __register_global_object(&lbl_8054EC64, (void*)fn_803A9610, lbl_8053FB30);
}

// 0x803A9610: destructor of the registrar object (five inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803A9610(void* self, short del) {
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

// 0x803A967C / 0x803A9688: address of the static class descriptor
extern "C" void* fn_803A967C() { return &lbl_8053FB18; }
extern "C" void* fn_803A9688() { return &lbl_8053FB18; }
