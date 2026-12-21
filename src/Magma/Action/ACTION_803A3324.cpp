// Magma action class kit (pilot packet D0601): class-id getters, QueryInterface-style casts, virtual dispatch
// wrappers, a switch-dispatched virtual call, static initialiser (class descriptor + registrar object), deleting
// destructor. Magma speed mode = the default "magma" profile (no extra header).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern unsigned long lbl_80550F58, lbl_80550F50, lbl_80550F48, lbl_80550F38;
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern char lbl_80498330[];                       // class name string
extern char lbl_8054D808;                         // idptr of the class descriptor
extern char lbl_8054EBF0;                         // pC of the class descriptor
extern ClassDesc lbl_8053F7F8;                    // static class descriptor
extern void* lbl_8054EBF4;                        // registrar object (vptr only), static
extern char lbl_80498120[], lbl_804981FC[], lbl_804981E8[], lbl_804981D4[];
extern char lbl_8053F810[], lbl_8053F81C[];       // __register_global_object chain nodes
struct Obj2 { void* vptr; char pad[0x18]; };      // second static object (0x1c bytes)
extern Obj2 lbl_8053F828;
extern char lbl_80498324[];                       // vtable of the second object

// Virtual slots 0..63 (vcall offset = 8 + 4*index); only the slots used below have real signatures.
struct VObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual long v33(void*, unsigned long);
    virtual long v34(void*, unsigned long);
    virtual long v35(void*, unsigned long);
    virtual long v36(void*, unsigned long);
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual long v60(void*);
    virtual long v61(void*);
    virtual void v62();
    virtual void v63();
};

extern "C" {
void* fn_804008CC(void* self, short del);         // base-class destructor
void fn_804012AC(void*);                          // registrar base constructor
void fn_80402030(void*);                          // per-level registration step
void* fn_803A1A80(void* self, short del);         // registrar destructor (outside this packet)
void* fn_803A3578(void* self, short del);         // deleting destructor of the second object
void fn_8040085C(void*, long, long, long, long);  // constructor of the second static object
long fn_803A3628(void* a, void* obj, unsigned long code, void* data);   // jump-table dispatcher (outside this packet)
void* __register_global_object(void* obj, void* dtor, void* chain);
}

// 0x803A3324: returns the class id
extern "C" unsigned long fn_803A3324() { return lbl_80550F58; }

// 0x803A332C: virtual call (slot 0xf8) on the second argument, the first argument passed through
extern "C" long fn_803A332C(void* a, void* b) {
    return ((VObj*)b)->v60(a);
}

// 0x803A3348: empty virtual (no body)
extern "C" void fn_803A3348() {}

// 0x803A334C: virtual call (slot 0xfc) on the second argument, the first argument passed through
extern "C" long fn_803A334C(void* a, void* b) {
    return ((VObj*)b)->v61(a);
}

// 0x803A3368: dispatch on the code (11..14) to four virtual calls, others go to fn_803A3628
extern "C" long fn_803A3368(void* a, void* obj, unsigned long code, void* data) {
    switch (code) {
    case 0xb: return ((VObj*)obj)->v33(obj, code);
    case 0xc: return ((VObj*)obj)->v34(obj, code);
    case 0xd: return ((VObj*)obj)->v35(obj, code);
    case 0xe: return ((VObj*)obj)->v36(obj, code);
    default:  return fn_803A3628(a, obj, code, data);
    }
}

// 0x803A33E0: class id of the parent class
extern "C" unsigned long fn_803A33E0() { return lbl_80550F50; }

// 0x803A33E8 / 0x803A3420: QueryInterface by class id (this or 0)
extern "C" void* fn_803A33E8(void* self, unsigned long id) {
    if (id == lbl_80550F50) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}
extern "C" void* fn_803A3420(void* self, unsigned long id) {
    if (id == lbl_80550F50) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A3458: constant (class-kit value)
extern "C" long fn_803A3458() { return 0xf; }

// ---- 0x803A3460: static initialiser of the TU (class descriptor + registrar object + second static object)
extern "C" void fn_803A3460() {
    ClassDesc* d = &lbl_8053F7F8;
    d->name = lbl_80498330;
    d->idptr = &lbl_8054D808;
    d->p8 = 0;
    d->pC = &lbl_8054EBF0;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EBF4);
    lbl_8054EBF4 = lbl_80498120; fn_80402030(&lbl_8054EBF4);
    lbl_8054EBF4 = lbl_804981FC; fn_80402030(&lbl_8054EBF4);
    lbl_8054EBF4 = lbl_804981E8; fn_80402030(&lbl_8054EBF4);
    lbl_8054EBF4 = lbl_804981D4; fn_80402030(&lbl_8054EBF4);
    __register_global_object(&lbl_8054EBF4, (void*)fn_803A1A80, lbl_8053F810);
    fn_8040085C(&lbl_8053F828, 0x1c, 1, 0, 0);
    lbl_8053F828.vptr = lbl_80498324;
    __register_global_object(&lbl_8053F828, (void*)fn_803A3578, lbl_8053F81C);
}

// ---- 0x803A3578: scalar deleting destructor of the second static object
extern "C" void* fn_803A3578(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
