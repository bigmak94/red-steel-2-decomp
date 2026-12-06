// Magma action class kits (packet D0598, 0x803A15D4-0x803A1CC0): class-id getters, QueryInterface-style casts,
// virtual forwarding stubs, deleting destructors with a per-class pool, and the static initialiser of the TU.
// Magma speed mode = the default "magma" profile (no extra header).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct Body { long a; short b; unsigned char c; long d; long e; };   // 0x10-byte default record
struct Holder { Body* p; Body body; };
struct Vt {                                        // virtual slot n sits at offset 8 + 4n
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(Body* a, Body* b); virtual void v39(Body* a, Body* b);
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61();
    virtual long v62(void* a); virtual long v63(void* a);
};

extern "C" {
void fn_803A1D68(void* self, long del);            // base-class destructor (not in this packet)
void fn_804012AC(void*);                           // registrar base constructor
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_80402030(void*);                           // per-level registration step
void fn_8040085C(void*, long, long, long, long);   // pool constructor
void fn_804008CC(void* self, long del);            // base-class destructor of 0x803A1BAC
long fn_80400FC8(void* pool, void* obj);           // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);           // pool: release obj
void fn_802A5A10(void* p);                         // operator delete
void fn_803A3368(long, void*, unsigned long, void*);
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803A1C18(void* self, short del);
void* fn_803A1BAC(void* self, short del);
}

extern unsigned long lbl_80550F38, lbl_80550F40, lbl_80550F48, lbl_80550F50, lbl_80550F58;   // class ids
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern char lbl_8054D7F8, lbl_8054EBD8;   // small data (sda21)
extern char lbl_80498210[], lbl_80498120[], lbl_804981FC[], lbl_804981E8[];
extern char lbl_804981D4[], lbl_804981C0[], lbl_804981B4[], lbl_8053F748[], lbl_8053F754[];
extern char lbl_8053F780[], lbl_8053F7F8[], lbl_8053F848[];
extern ClassDesc lbl_8053F730;                     // static class descriptor of this TU
extern void* lbl_8054EBDC;                         // registrar object (vptr only), static
struct Pool { void* vptr; unsigned char rest[0x1c]; };
extern Pool lbl_8053F760;                         // pool object (vptr stored after its constructor)
extern char lbl_8053F828[], lbl_8053F878[];        // pools of the two other classes

// 0x803A15D4: class id
extern "C" unsigned long fn_803A15D4() { return lbl_80550F50; }

// 0x803A15DC: tail call of virtual slot 0x100 on the second argument
extern "C" long fn_803A15DC(void* a, Vt* b) { return b->v62(a); }

// 0x803A15F8: empty virtual
extern "C" void fn_803A15F8() {}

// 0x803A15FC: tail call of virtual slot 0x104 on the second argument
extern "C" long fn_803A15FC(void* a, Vt* b) { return b->v63(a); }

// 0x803A1618: dispatch by selector (0xf / 0x10) to virtual slots 0xa0 / 0xa4 with a default record
extern "C" void fn_803A1618(long a, Vt* obj, unsigned long sel, Holder* h) {
    switch (sel) {
    case 0xf: {
        Body local;
        Body* p;
        if (h->p) {
            p = h->p;
        } else {
            local.a = 0; local.b = 0; local.c = 0xff; local.d = 0; local.e = 1;
            p = &local;
        }
        obj->v38(p, &h->body);
        break;
    }
    case 0x10: {
        Body local;
        Body* p;
        if (h->p) {
            p = h->p;
        } else {
            local.a = 0; local.b = 0; local.c = 0xff; local.d = 0; local.e = 1;
            p = &local;
        }
        obj->v39(p, &h->body);
        break;
    }
    default:
        fn_803A3368(a, obj, sel, h);
    }
}

// 0x803A16F4: class id
extern "C" unsigned long fn_803A16F4() { return lbl_80550F40; }

// 0x803A16FC: QueryInterface by class id (this or 0)
extern "C" void* fn_803A16FC(void* self, unsigned long id) {
    if (id == lbl_80550F40) return self;
    if (id == lbl_80550F50) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A1740: same class-id compare chain as 0x803A16FC
extern "C" void* fn_803A1740(void* self, unsigned long id) {
    if (id == lbl_80550F40) return self;
    if (id == lbl_80550F50) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A1784: scalar deleting destructor, base destructor (3 nested null checks), pool release or delete hook
extern "C" void* fn_803A1784(void* self, short del) {
    if (self) {
        if (self) { if (self) fn_803A1D68(self, 0); }
        if (del > 0 && self) {
            if (fn_80400FC8(&lbl_8053F760, self)) fn_80400E64(&lbl_8053F760, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803A1820: scalar deleting destructor, pool lbl_8053F878
extern "C" void* fn_803A1820(void* self, short del) {
    if (self) {
        fn_803A1D68(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(&lbl_8053F878, self)) fn_80400E64(&lbl_8053F878, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803A18B4: scalar deleting destructor, pool lbl_8053F828
extern "C" void* fn_803A18B4(void* self, short del) {
    if (self) {
        if (self) fn_803A1D68(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(&lbl_8053F828, self)) fn_80400E64(&lbl_8053F828, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803A194C: class id
extern "C" unsigned long fn_803A194C() { return 0x11; }

// 0x803A1954: static initialiser (class descriptor, registrar object with five levels, pool object)
extern "C" void fn_803A1954() {
    ClassDesc* d = &lbl_8053F730;
    d->name = lbl_80498210;
    d->idptr = &lbl_8054D7F8;
    d->p8 = 0;
    d->pC = &lbl_8054EBD8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EBDC);
    lbl_8054EBDC = lbl_80498120; fn_80402030(&lbl_8054EBDC);
    lbl_8054EBDC = lbl_804981FC; fn_80402030(&lbl_8054EBDC);
    lbl_8054EBDC = lbl_804981E8; fn_80402030(&lbl_8054EBDC);
    lbl_8054EBDC = lbl_804981D4; fn_80402030(&lbl_8054EBDC);
    lbl_8054EBDC = lbl_804981C0; fn_80402030(&lbl_8054EBDC);
    __register_global_object(&lbl_8054EBDC, (void*)fn_803A1C18, lbl_8053F748);
    fn_8040085C(&lbl_8053F760, 0x1c, 1, 0, 0);
    lbl_8053F760.vptr = lbl_804981B4;
    __register_global_object(&lbl_8053F760, (void*)fn_803A1BAC, lbl_8053F754);
}

// 0x803A1A80: registrar destructor (4 nested null checks), operator delete when del > 0
extern "C" void* fn_803A1A80(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) fn_804012E8(self, 0); } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A1AE8: registrar destructor (3 nested null checks)
extern "C" void* fn_803A1AE8(void* self, short del) {
    if (self) {
        if (self) { if (self) fn_804012E8(self, 0); }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A1B4C: registrar destructor (2 nested null checks)
extern "C" void* fn_803A1B4C(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A1BAC: scalar deleting destructor, base fn_804008CC, delete hook
extern "C" void* fn_803A1BAC(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A1C18: registrar destructor of the 0x803A1954 registrar (5 nested null checks)
extern "C" void* fn_803A1C18(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) { if (self) fn_804012E8(self, 0); } } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A1C84 / 0x803A1C90: address of the static descriptor lbl_8053F780
extern "C" void* fn_803A1C84() { return lbl_8053F780; }
extern "C" void* fn_803A1C90() { return lbl_8053F780; }

// 0x803A1C9C / 0x803A1CA8: address of the static descriptor lbl_8053F848
extern "C" void* fn_803A1C9C() { return lbl_8053F848; }
extern "C" void* fn_803A1CA8() { return lbl_8053F848; }

// 0x803A1CB4: address of the static descriptor lbl_8053F7F8
extern "C" void* fn_803A1CB4() { return lbl_8053F7F8; }
