// Magma "ActionExecuterPage" class kit (packet D0604, 0x803A3D50-0x803A4148): virtual forwarders, class-id getters,
// QueryInterface-style casts, deleting destructors (base dtor, pool lbl_8053F918 or delete hook), registrar destructors,
// the static initialiser of the TU. Magma speed mode = the default "magma" profile (no include).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct Pool { void* vptr; unsigned char rest[0x1c]; };   // pool object (vptr stored after its constructor)
struct H3 { char pad[0x18]; void* f18; void* pad1c; void* f20; };
struct Vt {                                        // virtual slot n sits at offset 8 + 4n
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(void* a); virtual void v23(void* a); virtual void v24(void* a);
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual long v61(void* a); virtual long v62(void* a);
};

extern "C" {
void fn_803A1D68(void* self, long del);            // base-class destructor (not in this packet)
void fn_804008CC(void* self, long del);            // base-class destructor of 0x803A405C
long fn_80400FC8(void* pool, void* obj);           // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);           // pool: release obj
void fn_804012AC(void*);                           // registrar base constructor
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_80402030(void*);                           // per-level registration step
void fn_8040085C(void*, long, long, long, long);   // pool constructor
void fn_802A5A10(void* p);                         // operator delete
void fn_803A3628(void* a, Vt* obj, unsigned long sel, H3* h);   // default branch of 0x803A3D8C (tail call)
void* __register_global_object(void* obj, void* dtor, void* chain);
}

extern unsigned long lbl_80550F68, lbl_80550F58, lbl_80550F48, lbl_80550F38;   // class ids
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern char lbl_804984FC[], lbl_804984DC[], lbl_80498120[], lbl_804981FC[], lbl_804981E8[], lbl_804984E8[];
extern char lbl_8054D820, lbl_8054EC08, lbl_8053F900[], lbl_8053F90C[];
extern ClassDesc lbl_8053F8E8;                     // static class descriptor of this TU
extern void* lbl_8054EC0C;                         // registrar object (vptr only), static
extern Pool lbl_8053F918;                          // pool object of the class (vptr stored after its constructor)

// 0x803A3D50: tail call of virtual slot 0xfc on the second argument
extern "C" long fn_803A3D50(void* a, Vt* b) { return b->v61(a); }

// 0x803A3D6C: empty virtual
extern "C" void fn_803A3D6C() {}

// 0x803A3D70: tail call of virtual slot 0x100 on the second argument
extern "C" long fn_803A3D70(void* a, Vt* b) { return b->v62(a); }

// 0x803A3D8C: dispatch by selector 0xb..0xf to virtual slots 20..24, default to fn_803A3628 (tail calls)
extern "C" void fn_803A3D8C(void* a, Vt* obj, unsigned long sel, H3* h) {
    switch (sel) {
    case 0xb: obj->v20(); break;
    case 0xc: obj->v21(); break;
    case 0xd: obj->v22(h->f18); break;
    case 0xe: obj->v23(h->f18); break;
    case 0xf: obj->v24(h->f20); break;
    default:
        fn_803A3628(a, obj, sel, h);
    }
}

// 0x803A3E2C: class id
extern "C" unsigned long fn_803A3E2C() { return lbl_80550F68; }

// 0x803A3E34: QueryInterface by class id (this or 0)
extern "C" void* fn_803A3E34(void* self, unsigned long id) {
    if (id == lbl_80550F68) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A3E6C: same class-id compare chain as 0x803A3E34
extern "C" void* fn_803A3E6C(void* self, unsigned long id) {
    if (id == lbl_80550F68) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A3EA4: scalar deleting destructor, base fn_803A1D68, pool lbl_8053F918
extern "C" void* fn_803A3EA4(void* self, short del) {
    if (self) {
        if (self) fn_803A1D68(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(&lbl_8053F918, self)) fn_80400E64(&lbl_8053F918, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803A3F3C: class id
extern "C" unsigned long fn_803A3F3C() { return 0x10; }

// 0x803A3F44: static initialiser (class descriptor, registrar object with four levels, pool object)
extern "C" void* fn_803A405C(void* self, short del);
extern "C" void* fn_803A40C8(void* self, short del);
extern "C" void fn_803A3F44() {
    ClassDesc* d = &lbl_8053F8E8;
    d->name = lbl_804984FC;
    d->idptr = &lbl_8054D820;
    d->p8 = 0;
    d->pC = &lbl_8054EC08;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC0C);
    lbl_8054EC0C = lbl_80498120; fn_80402030(&lbl_8054EC0C);
    lbl_8054EC0C = lbl_804981FC; fn_80402030(&lbl_8054EC0C);
    lbl_8054EC0C = lbl_804981E8; fn_80402030(&lbl_8054EC0C);
    lbl_8054EC0C = lbl_804984E8; fn_80402030(&lbl_8054EC0C);
    __register_global_object(&lbl_8054EC0C, (void*)fn_803A40C8, lbl_8053F900);
    fn_8040085C(&lbl_8053F918, 0x1c, 1, 0, 0);
    lbl_8053F918.vptr = lbl_804984DC;
    __register_global_object(&lbl_8053F918, (void*)fn_803A405C, lbl_8053F90C);
}

// 0x803A405C: scalar deleting destructor, base fn_804008CC, delete hook
extern "C" void* fn_803A405C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A40C8: registrar destructor (4 nested null checks), operator delete when del > 0
extern "C" void* fn_803A40C8(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) fn_804012E8(self, 0); } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A4130 / 0x803A413C: address of the static class descriptor
extern "C" void* fn_803A4130() { return &lbl_8053F8E8; }
extern "C" void* fn_803A413C() { return &lbl_8053F8E8; }
