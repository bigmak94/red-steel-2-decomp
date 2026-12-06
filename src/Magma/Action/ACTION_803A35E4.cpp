// Magma action class kit (packet D0602, 0x803A35E4-0x803A387C). Speed mode = default "magma" profile (no extra header).
// Class-id getters, virtual forwarders (vtable slots 59/60 and a 25..32 switch), QueryInterface casts,
// static initialiser with class descriptor + registrar object, deleting destructor (pilot shape: ACTION_803A050C.cpp).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

// object of size 0x1c with a vtable pointer first (static instance, registered with a dtor)
struct Obj28 { void* vptr; char rest[0x18]; };

// virtual interface: only the used slots carry a real signature; slot n = offset (n*4 + 8)
struct Vt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual int v25(long);  virtual int v26(long);
    virtual int v27(void*); virtual int v28(void*); virtual int v29(void*); virtual int v30(void*);
    virtual int v31(void*); virtual int v32(void*);
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57();
    virtual void v58(); virtual int v59(void*); virtual int v60(void*);
};

extern unsigned long lbl_80550F38, lbl_80550F48, lbl_80550F58;   // class ids
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern char lbl_804983D0[], lbl_804983C4[], lbl_80498120[], lbl_804981FC[], lbl_804981E8[];   // class-name / vtable strings
extern ClassDesc lbl_8053F848;                    // static class descriptor
extern Obj28 lbl_8053F878;                        // static 0x1c-byte object of the TU
extern char lbl_8053F860[], lbl_8053F86C[];       // __register_global_object chain nodes
extern char lbl_8054D810, lbl_8054EBF8;           // descriptor id / pC targets (small data, @sda21)
extern void* lbl_8054EBFC;                        // registrar object (vptr only), static

extern "C" {
void fn_804008CC(void*, long);                    // base destructor of the 0x1c object
void fn_8040085C(void*, long, long, long, long);  // base constructor of the 0x1c object
void fn_804012AC(void*);                          // registrar base constructor
void fn_80402030(void*);                          // per-level registration step
void fn_804012E8(void*, long);                    // registrar base destructor
void fn_803A1AE8(void*, short);                   // registrar destructor (other TU)
int fn_803A216C(void*, Vt*, long, long*);         // default branch of the switch (other TU)
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803A387C(void* self, short del);         // deleting destructor (below)
}

// 0x803A35E4: class id getter
extern "C" unsigned long fn_803A35E4() { return lbl_80550F48; }

// 0x803A35EC: virtual forwarder, vtable slot 59 of the second argument with the first as argument
extern "C" int fn_803A35EC(void* a, Vt* obj) { return obj->v59(a); }

// 0x803A3608: empty function
extern "C" void fn_803A3608() {}

// 0x803A360C: virtual forwarder, vtable slot 60
extern "C" int fn_803A360C(void* a, Vt* obj) { return obj->v60(a); }

// 0x803A3628: switch on op (3..10) with virtual calls on obj; default tail-calls fn_803A216C
extern "C" int fn_803A3628(void* a, Vt* obj, long op, long* d) {
    switch (op) {
    case 3:  return obj->v25(*d);
    case 4:  return obj->v26(*d);
    case 5:  return obj->v27(d + 1);
    case 6:  return obj->v28(d + 1);
    case 7:  return obj->v29(d + 1);
    case 8:  return obj->v30(d + 1);
    case 9:  return obj->v31(d + 1);
    case 10: return obj->v32(d + 1);
    default: return fn_803A216C(a, obj, op, d);
    }
}

// 0x803A3710: class id getter
extern "C" unsigned long fn_803A3710() { return lbl_80550F58; }

// 0x803A3718 / 0x803A3744: QueryInterface by class id (self or 0)
extern "C" void* fn_803A3718(void* self, unsigned long id) {
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}
extern "C" void* fn_803A3744(void* self, unsigned long id) {
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A3770: class id constant
extern "C" unsigned long fn_803A3770() { return 0xb; }

// 0x803A3778: static initialiser (class descriptor + registrar object + static 0x1c object)
extern "C" void fn_803A3778() {
    lbl_8053F848.name = lbl_804983D0;
    ClassDesc* d = &lbl_8053F848;
    d->idptr = &lbl_8054D810;
    d->p8 = 0;
    d->pC = &lbl_8054EBF8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EBFC);
    lbl_8054EBFC = lbl_80498120; fn_80402030(&lbl_8054EBFC);
    lbl_8054EBFC = lbl_804981FC; fn_80402030(&lbl_8054EBFC);
    lbl_8054EBFC = lbl_804981E8; fn_80402030(&lbl_8054EBFC);
    __register_global_object(&lbl_8054EBFC, (void*)fn_803A1AE8, lbl_8053F860);
    fn_8040085C(&lbl_8053F878, 0x1c, 1, 0, 0);
    lbl_8053F878.vptr = lbl_804983C4;
    __register_global_object(&lbl_8053F878, (void*)fn_803A387C, lbl_8053F86C);
}

// 0x803A387C: scalar deleting destructor
extern "C" void* fn_803A387C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
