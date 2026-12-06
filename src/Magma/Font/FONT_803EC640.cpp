// Magma "Font" class kit (packet D0709, 0x803EC640-0x803EC8C4), speed mode (default "magma" profile).
// Class with vtable lbl_8049C7B8 (secondary vtable at +0xC, count at +0x10), a deleting destructor,
// a forwarding thunk through virtual slot 48, a QueryInterface pair, the class descriptor "Font"
// and its static initialiser (registrar object lbl_8054EE04 with four levels).

struct FontObj {
    void* vt;                                   // 0x00: vtable lbl_8049C7B8
    char p4[8];                                 // 0x04: base-class subobject (fn_803D05EC)
    void* subvt;                                // 0x0C: secondary vtable (lbl_8049C7B8 + 0x44)
    long count;                                 // 0x10
    unsigned char b14, b15, b16, b17, b18;      // 0x14-0x18
};

// Class descriptor (0x15 bytes): name, id pointer, two words, five flag bytes.
struct ClassDesc {
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

// Record read by fn_803EC748: five bytes at 0x14-0x18 of the object.
struct FontRec { char p0[0x14]; unsigned char sum, b, c, d, e; };

// Virtual interface with slot 48 (offset 0xC8 = 8 + 4*48) = forwarder target of fn_803EC70C / fn_803EC728.
struct VtIface {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void* v48(void* x);
};

extern char lbl_8049C7B8[];                     // vtable of FontObj (secondary at +0x44)
extern char lbl_8049C81C[];                     // "Font"
extern ClassDesc lbl_805475A0;                  // static class descriptor of Font
extern char lbl_8054D9A0, lbl_8054EE00;         // class descriptor id pointer / pC value (sda21)
extern void* lbl_8054EE04;                      // registrar object (vptr only), static
extern char lbl_805475B8[];                     // __register_global_object chain node
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_8049C790[];
extern unsigned long lbl_805511E8, lbl_80551150, lbl_80550FC0, lbl_80550FA8;   // class ids
extern void (*lbl_8054DA1C)(void*);             // Magma delete hook (called through a pointer)

extern "C" {
void fn_803D05EC(void* self);                   // base constructor
void* fn_803D0608(void* self, long del);        // base destructor
void fn_804012AC(void*);                        // registrar base constructor
void fn_80402030(void*);                        // per-level registration step
void fn_803EC53C(void*, short);                 // registrar destructor (not in this packet)
void* __register_global_object(void* obj, void* dtor, void* chain);
}

// 0x803EC640: constructor (returns this)
extern "C" void* fn_803EC640(void* self) {
    FontObj* o = (FontObj*)self;
    fn_803D05EC(self);
    o->count = 0;
    o->vt = lbl_8049C7B8;
    o->subvt = lbl_8049C7B8 + 0x44;
    o->b14 = 0; o->b15 = 0; o->b16 = 0; o->b17 = 0; o->b18 = 0;
    return self;
}

// 0x803EC8BC: thunk to the primary deleting destructor (secondary base at +0xC). Written before 0x803EC6A0 (out of
// address order) so the destructor is not inlined into it.
// The caller's second argument (r4) passes through untouched: the thunk takes it as unsigned long and calls the
// destructor through a function-pointer cast (the compiler still emits a direct `b`); no extsh.
extern "C" void* fn_803EC6A0(void* self, short del);
extern "C" void* fn_803EC8BC(char* self, unsigned long del) { return ((void* (*)(void*, unsigned long))fn_803EC6A0)(self - 0xc, del); }

// 0x803EC6A0: scalar deleting destructor
extern "C" void* fn_803EC6A0(void* self, short del) {
    if (self) {
        fn_803D0608(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803EC70C / 0x803EC728: forwarders, tail call slot 48 of the second argument with the first
extern "C" void* fn_803EC70C(void* x, VtIface* y) { return y->v48(x); }
extern "C" void* fn_803EC728(void* x, VtIface* y) { return y->v48(x); }

// 0x803EC744: empty function
extern "C" void fn_803EC744() {}

// 0x803EC748: copies five bytes of the input record into the object (the first is the byte sum)
// NONMATCHING: 99.1% the two byte loads are scheduled in the other order (same registers)
extern "C" void fn_803EC748(void* self, unsigned long x, unsigned char* p) {
    FontRec* r = (FontRec*)self;
    unsigned char p3 = p[3];
    unsigned char p2 = p[2];
    r->sum = (unsigned char)(x + p3 + p2);
    r->b = p[0];
    r->c = p[1];
    r->d = p2;
    r->e = p3;
}

// 0x803EC77C / 0x803EC7B4: QueryInterface by class id (this or 0)
extern "C" void* fn_803EC77C(void* self, unsigned long id) {
    if (id == lbl_805511E8) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803EC7B4(void* self, unsigned long id) {
    if (id == lbl_805511E8) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803EC7EC: static initialiser of the Font class (descriptor + registrar object with four levels)
extern "C" void fn_803EC7EC() {
    ClassDesc* d = &lbl_805475A0;
    d->name = lbl_8049C81C;
    d->idptr = &lbl_8054D9A0;
    d->p8 = 0;
    d->pC = &lbl_8054EE00;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EE04);
    lbl_8054EE04 = lbl_80497EA0; fn_80402030(&lbl_8054EE04);
    lbl_8054EE04 = lbl_80498DE8; fn_80402030(&lbl_8054EE04);
    lbl_8054EE04 = lbl_8049B1A8; fn_80402030(&lbl_8054EE04);
    lbl_8054EE04 = lbl_8049C790; fn_80402030(&lbl_8054EE04);
    __register_global_object(&lbl_8054EE04, (void*)fn_803EC53C, lbl_805475B8);
}

