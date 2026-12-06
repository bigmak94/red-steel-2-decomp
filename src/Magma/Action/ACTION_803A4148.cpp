// Magma action class kit (pilot packet D0605, 0x803A4148-0x803A4508): virtual forwarders, class-id getters,
// QueryInterface-style casts, deleting destructors with the pool / delete hook, and the static initialiser of the TU.
// Magma speed mode = the default "magma" profile (no extra header).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct Pool { void* vptr; unsigned char rest[0x1c]; };   // pool object (0x20 bytes), vptr stored after its constructor
struct Vt {                                        // virtual slot n sits at offset 8 + 4n
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual long v37(unsigned long, unsigned long, unsigned long, void*); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual long v64(void*); virtual long v65(void*);
};

extern "C" {
void fn_803A1D68(void* self, long del);            // base-class deleting destructor (ACTION_803A1CC0)
void fn_804012AC(void*);                           // registrar base constructor
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_80402030(void*);                           // per-level registration step
void fn_8040085C(void*, long, long, long, long);   // pool constructor
void fn_804008CC(void* self, long del);            // base-class destructor of the pool-less object
long fn_80400FC8(void* pool, void* obj);           // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);           // pool: release obj
void fn_802A5A10(void* p);                         // operator delete
long fn_803A3368(void* a, void* obj, unsigned long code, unsigned long* p);   // dispatcher (ACTION_803A3324)
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803A4418(void* self, short del);
void* fn_803A4484(void* self, short del);
}

extern unsigned long lbl_80550F70, lbl_80550F50, lbl_80550F58, lbl_80550F48, lbl_80550F38;   // class ids
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern char lbl_8054D828, lbl_8054EC10;            // small data (address only)
extern char lbl_8049858C[], lbl_8049856C[], lbl_80498120[], lbl_804981FC[], lbl_804981E8[], lbl_804981D4[], lbl_80498578[];
extern char lbl_8053F950[], lbl_8053F95C[];
extern ClassDesc lbl_8053F938;                     // static class descriptor of this TU
extern void* lbl_8054EC14;                         // registrar object (vptr only), static
extern Pool lbl_8053F968;                          // pool object of the class (vptr stored after its constructor)

// 0x803A4148: virtual slot 64 on the second argument, the first argument passed through
extern "C" long fn_803A4148(void* a, Vt* b) { return b->v64(a); }

// 0x803A4164: empty virtual
extern "C" void fn_803A4164() {}

// 0x803A4168: virtual slot 65 on the second argument, the first argument passed through
extern "C" long fn_803A4168(void* a, Vt* b) { return b->v65(a); }

// 0x803A4184: virtual slot 37 on the second argument with four fields of the context, else dispatch on the code
extern "C" long fn_803A4184(void* a, void* obj, unsigned long code, unsigned long* p) {
    if (code == 0xf) return ((Vt*)obj)->v37(p[9], p[10], p[11], p + 12);
    return fn_803A3368(a, obj, code, p);
}

// 0x803A41B8: class id
extern "C" unsigned long fn_803A41B8() { return lbl_80550F70; }

// 0x803A41C0: QueryInterface by class id (this or 0)
extern "C" void* fn_803A41C0(void* self, unsigned long id) {
    if (id == lbl_80550F70) return self;
    if (id == lbl_80550F50) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A4204: QueryInterface by class id (this or 0), same chain again
extern "C" void* fn_803A4204(void* self, unsigned long id) {
    if (id == lbl_80550F70) return self;
    if (id == lbl_80550F50) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A4248: scalar deleting destructor (three null checks around the base destructor, pool or delete hook)
extern "C" void* fn_803A4248(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                fn_803A1D68(self, 0);
            }
        }
        if (del > 0 && self) {
            if (fn_80400FC8(&lbl_8053F968, self)) fn_80400E64(&lbl_8053F968, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803A42E4: constant (class-kit value, object size)
extern "C" long fn_803A42E4() { return 0x10; }

// ---- 0x803A42EC: static initialiser of the TU (class descriptor + five-level registrar + pool object)
extern "C" void fn_803A42EC() {
    ClassDesc* d = &lbl_8053F938;
    d->name = lbl_8049858C;
    d->idptr = &lbl_8054D828;
    d->p8 = 0;
    d->pC = &lbl_8054EC10;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC14);
    lbl_8054EC14 = lbl_80498120; fn_80402030(&lbl_8054EC14);
    lbl_8054EC14 = lbl_804981FC; fn_80402030(&lbl_8054EC14);
    lbl_8054EC14 = lbl_804981E8; fn_80402030(&lbl_8054EC14);
    lbl_8054EC14 = lbl_804981D4; fn_80402030(&lbl_8054EC14);
    lbl_8054EC14 = lbl_80498578; fn_80402030(&lbl_8054EC14);
    __register_global_object(&lbl_8054EC14, (void*)fn_803A4484, lbl_8053F950);
    fn_8040085C(&lbl_8053F968, 0x1c, 1, 0, 0);
    lbl_8053F968.vptr = lbl_8049856C;
    __register_global_object(&lbl_8053F968, (void*)fn_803A4418, lbl_8053F95C);
}

// 0x803A4418: deleting destructor (base destructor fn_804008CC, delete through the Magma hook)
extern "C" void* fn_803A4418(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A4484: destructor of the registrar object (five nested null checks around the base destructor)
extern "C" void* fn_803A4484(void* self, short del) {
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

// 0x803A44F0 / 0x803A44FC: address of the static class descriptor
extern "C" ClassDesc* fn_803A44F0() { return &lbl_8053F938; }
extern "C" ClassDesc* fn_803A44FC() { return &lbl_8053F938; }
