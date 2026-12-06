// Magma action TU (packet D0603, speed mode = the default "magma" profile, no extra header).
// Class kit of one action class: thunks through a vtable, class-id getters, QueryInterface, deleting destructors,
// static initialiser with a five-level registrar, registrar destructor, class-descriptor accessors.

struct ClassDesc {                                  // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct Tmp {                                        // 16-byte local record used by fn_803A3924
    long a; short b; unsigned char c; long d; long e;
};

extern unsigned long lbl_80550F60, lbl_80550F50, lbl_80550F58, lbl_80550F48, lbl_80550F38;
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern ClassDesc lbl_8053F898;                     // static class descriptor of this class
extern char lbl_8054D818, lbl_8054EC00, lbl_8054D7F0;
extern void* lbl_8054EC04;                         // registrar object (vptr only), static
extern char lbl_80498464[], lbl_80498120[], lbl_804981FC[], lbl_804981E8[], lbl_804981D4[], lbl_80498450[];
extern char lbl_8053F8B0[], lbl_8053F8BC[], lbl_8053F8C8[], lbl_80498444[];

extern "C" {
void* fn_803A1D68(void* self, long del);            // base-class deleting destructor
void* fn_804008CC(void* self, long del);            // base-class destructor of the 8053F8C8 object
void* fn_804012E8(void* self, long del);            // registrar base destructor
long fn_80400FC8(void* reg, void* self);
void fn_80400E64(void* reg, void* self);
void fn_8040085C(void* reg, long a, long b, long c, long d);
void fn_804012AC(void* obj);                        // registrar base constructor
void fn_80402030(void* obj);                        // per-level registration step
void fn_802A5A10(void* p);                          // operator delete
void fn_803A3368(void* a, void* obj, unsigned long code, unsigned long* p);
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803A3CCC(void* self, short del);
void* fn_803A3C60(void* self, short del);
}

// Dummy class: slot n of the vtable is at offset 8 + 4*n (two header words). Only the used slots matter.
struct VObj {
    virtual long v0(void* a, void* b);
    virtual long v1(void* a, void* b);
    virtual long v2(void* a, void* b);
    virtual long v3(void* a, void* b);
    virtual long v4(void* a, void* b);
    virtual long v5(void* a, void* b);
    virtual long v6(void* a, void* b);
    virtual long v7(void* a, void* b);
    virtual long v8(void* a, void* b);
    virtual long v9(void* a, void* b);
    virtual long v10(void* a, void* b);
    virtual long v11(void* a, void* b);
    virtual long v12(void* a, void* b);
    virtual long v13(void* a, void* b);
    virtual long v14(void* a, void* b);
    virtual long v15(void* a, void* b);
    virtual long v16(void* a, void* b);
    virtual long v17(void* a, void* b);
    virtual long v18(void* a, void* b);
    virtual long v19(void* a, void* b);
    virtual long v20(void* a, void* b);
    virtual long v21(void* a, void* b);
    virtual long v22(void* a, void* b);
    virtual long v23(void* a, void* b);
    virtual long v24(void* a, void* b);
    virtual long v25(void* a, void* b);
    virtual long v26(void* a, void* b);
    virtual long v27(void* a, void* b);
    virtual long v28(void* a, void* b);
    virtual long v29(void* a, void* b);
    virtual long v30(void* a, void* b);
    virtual long v31(void* a, void* b);
    virtual long v32(void* a, void* b);
    virtual long v33(void* a, void* b);
    virtual long v34(void* a, void* b);
    virtual long v35(void* a, void* b);
    virtual long v36(void* a, void* b);
    virtual long v37(void* a, void* b);
    virtual long v38(void* a, void* b);
    virtual long v39(void* a, void* b);
    virtual long v40(void* a, void* b);
    virtual long v41(void* a, void* b);
    virtual long v42(void* a, void* b);
    virtual long v43(void* a, void* b);
    virtual long v44(void* a, void* b);
    virtual long v45(void* a, void* b);
    virtual long v46(void* a, void* b);
    virtual long v47(void* a, void* b);
    virtual long v48(void* a, void* b);
    virtual long v49(void* a, void* b);
    virtual long v50(void* a, void* b);
    virtual long v51(void* a, void* b);
    virtual long v52(void* a, void* b);
    virtual long v53(void* a, void* b);
    virtual long v54(void* a, void* b);
    virtual long v55(void* a, void* b);
    virtual long v56(void* a, void* b);
    virtual long v57(void* a, void* b);
    virtual long v58(void* a, void* b);
    virtual long v59(void* a, void* b);
    virtual long v60(void* a, void* b);
    virtual long v61(void* a, void* b);
    virtual long v62(void* a, void* b);
    virtual long v63(void* a);
    virtual long v64(void* a);
};

// 0x803A38E8: thunk, virtual call slot 0x104 of the second argument (first argument passed on)
extern "C" long fn_803A38E8(void* a, void* obj) {
    return ((VObj*)obj)->v63(a);
}

// 0x803A3904: empty virtual
extern "C" void fn_803A3904() {}

// 0x803A3908: thunk, virtual call slot 0x108 of the second argument
extern "C" long fn_803A3908(void* a, void* obj) {
    return ((VObj*)obj)->v64(a);
}

// 0x803A3924: dispatch on code (0xf / 0x10), default goes to fn_803A3368
extern "C" void fn_803A3924(void* a, void* obj, unsigned long code, unsigned long* p) {
    switch (code) {
    case 0xf: {
        void* x;
        if (*p != 0) {
            x = (void*)*p;
        } else {
            Tmp t;
            t.a = 0; t.b = 0; t.c = 0xff; t.d = 0; t.e = 1;
            x = &t;
        }
        ((VObj*)obj)->v41(x, (char*)p + 4);
        break;
    }
    case 0x10: {
        void* x;
        if (*p != 0) {
            x = (void*)*p;
        } else {
            Tmp t;
            t.a = 0; t.b = 0; t.c = 0xff; t.d = 0; t.e = 1;
            x = &t;
        }
        ((VObj*)obj)->v42(x, (char*)p + 4);
        break;
    }
    default:
        fn_803A3368(a, obj, code, p);
    }
}

// 0x803A3A00: class id getter
extern "C" unsigned long fn_803A3A00() { return lbl_80550F60; }

// 0x803A3A08 / 0x803A3A4C: QueryInterface by class id (this or 0)
extern "C" void* fn_803A3A08(void* self, unsigned long id) {
    if (id == lbl_80550F60) return self;
    if (id == lbl_80550F50) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}
extern "C" void* fn_803A3A4C(void* self, unsigned long id) {
    if (id == lbl_80550F60) return self;
    if (id == lbl_80550F50) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A3A90: scalar deleting destructor (registry removal through fn_80400FC8 / fn_80400E64)
extern "C" void* fn_803A3A90(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                fn_803A1D68(self, 0);
            }
        }
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F8C8, self)) fn_80400E64(lbl_8053F8C8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803A3B2C: class id of the parent class
extern "C" unsigned long fn_803A3B2C() { return 0x11; }

// 0x803A3B34: static initialiser (class descriptor + five-level registrar object, and the 8053F8C8 object)
extern "C" void fn_803A3B34() {
    ClassDesc* d = &lbl_8053F898;
    d->name = lbl_80498464;
    d->idptr = &lbl_8054D818;
    d->p8 = 0;
    d->pC = &lbl_8054EC00;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC04);
    lbl_8054EC04 = lbl_80498120; fn_80402030(&lbl_8054EC04);
    lbl_8054EC04 = lbl_804981FC; fn_80402030(&lbl_8054EC04);
    lbl_8054EC04 = lbl_804981E8; fn_80402030(&lbl_8054EC04);
    lbl_8054EC04 = lbl_804981D4; fn_80402030(&lbl_8054EC04);
    lbl_8054EC04 = lbl_80498450; fn_80402030(&lbl_8054EC04);
    __register_global_object(&lbl_8054EC04, (void*)fn_803A3CCC, lbl_8053F8B0);
    fn_8040085C(lbl_8053F8C8, 0x1c, 1, 0, 0);
    *(void**)lbl_8053F8C8 = lbl_80498444;
    __register_global_object(lbl_8053F8C8, (void*)fn_803A3C60, lbl_8053F8BC);
}

// 0x803A3C60: scalar deleting destructor of the 8053F8C8 object
extern "C" void* fn_803A3C60(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A3CCC: destructor of the registrar object (five levels of null checks around the base dtor)
extern "C" void* fn_803A3CCC(void* self, short del) {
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

// 0x803A3D38 / 0x803A3D44: address of the static class descriptor
extern "C" ClassDesc* fn_803A3D38() { return &lbl_8053F898; }
extern "C" ClassDesc* fn_803A3D44() { return &lbl_8053F898; }
