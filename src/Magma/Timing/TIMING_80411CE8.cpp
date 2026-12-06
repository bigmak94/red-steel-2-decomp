// Magma timing strategy class kit (packet D0766, speed mode = default "magma" profile, no extra header).
// Virtual slots: obj->v15 at 0x44, v16 at 0x48, v71 at 0x124, v72 at 0x128 (slot = (offset - 8) / 4).
// Fields of the timing object: 0x44 word, 0x48 word, 0x4c flag byte.

struct Timed {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual long v15(long a, long b);
    virtual long v16(long a, long b);
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61();
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual long v71(void* a);
    virtual long v72(void* a);
    char pad[0x40];
    unsigned long w44;
    unsigned long w48;
    unsigned char b4c;
};

struct Out { unsigned long a; unsigned long b; unsigned char c; };

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern unsigned long lbl_80551448, lbl_80551468;
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern ClassDesc lbl_8054C720;                     // class descriptor of the timing class
extern char lbl_8049F56C[], lbl_8049F558[], lbl_8049F544[];
extern char lbl_8054C7C0[], lbl_8054C738[];
extern char lbl_8054DA90, lbl_8054EFE0;            // small data objects (only their addresses are used)
extern void* lbl_8054EFE4;                         // registrar object (vptr only), static

extern "C" {
long fn_803C9874(long, long, long, long);
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_80411FA4(void* self, short del);
}

// 0x80411CE8: class id getter
extern "C" unsigned long fn_80411CE8() { return lbl_80551468; }

// 0x80411CF0: tail call of virtual 15 on the second argument
extern "C" long fn_80411CF0(void* x, Timed* obj, long arg) { return obj->v15(arg, 0); }

// 0x80411D0C: tail call of fn_803C9874 when the fourth argument is set, else 0
// NONMATCHING: 71% the original sets r3 = 0 before the test (li above cmpwi); the return-0 path is laid out differently
extern "C" long fn_80411D0C(void* x, long a, long b, long c, long d) {
    return d ? fn_803C9874(a, b, c, d) : 0;
}

// 0x80411D30: tail call of virtual 16 on the second argument
extern "C" long fn_80411D30(void* x, Timed* obj, long y, long arg) { return obj->v16(arg, 1); }

// 0x80411D4C: copies the timing fields to out; calls virtual 16 first when the flag is set
extern "C" long fn_80411D4C(void* x, Out* out, Timed* obj, long z, long arg) {
    long r = 0;
    if (obj->b4c) r = obj->v16(arg, 1);
    out->a = obj->w44;
    out->b = obj->w48;
    out->c = obj->b4c;
    return r;
}

// 0x80411DC4 / 0x80411DE0: virtual 71 / 72 with the first argument
extern "C" long fn_80411DC4(void* x, Timed* obj) { return obj->v71(x); }
extern "C" long fn_80411DE0(void* x, Timed* obj) { return obj->v72(x); }

// 0x80411DFC: empty function
extern "C" void fn_80411DFC() {}

// 0x80411E00: deleting destructor (no base destructor), calls the delete hook when del > 0
extern "C" void* fn_80411E00(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80411E50: class id getter
extern "C" unsigned long fn_80411E50() { return lbl_80551448; }

// 0x80411E58 / 0x80411E78: QueryInterface by class id (this or 0)
extern "C" void* fn_80411E58(void* self, unsigned long id) {
    if (id == lbl_80551448) return self;
    if (id == lbl_80551468) return self;
    return 0;
}
extern "C" void* fn_80411E78(void* self, unsigned long id) {
    if (id == lbl_80551448) return self;
    if (id == lbl_80551468) return self;
    return 0;
}

// 0x80411E98: returns 1
extern "C" long fn_80411E98() { return 1; }

// 0x80411EA0: static initialiser (class descriptor + two-level registrar object)
extern "C" void fn_80411EA0() {
    ClassDesc* d = &lbl_8054C720;
    d->name = lbl_8049F56C;
    d->idptr = &lbl_8054DA90;
    d->p8 = 0;
    d->pC = &lbl_8054EFE0;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EFE4);
    lbl_8054EFE4 = lbl_8049F558; fn_80402030(&lbl_8054EFE4);
    lbl_8054EFE4 = lbl_8049F544; fn_80402030(&lbl_8054EFE4);
    __register_global_object(&lbl_8054EFE4, (void*)fn_80411FA4, lbl_8054C738);
}

// 0x80411F48: destructor of the registrar object (base destructor, delete when del > 0)
extern "C" void* fn_80411F48(void* self, short del) {
    if (self) {
        fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80411FA4: destructor of the registrar object (inner null check kept as in the original)
extern "C" void* fn_80411FA4(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80412004 / 0x80412010: address of the registrar chain data
extern "C" void* fn_80412004() { return lbl_8054C7C0; }
extern "C" void* fn_80412010() { return lbl_8054C7C0; }

// 0x8041201C / 0x80412028: address of the class descriptor
extern "C" void* fn_8041201C() { return &lbl_8054C720; }
extern "C" void* fn_80412028() { return &lbl_8054C720; }
