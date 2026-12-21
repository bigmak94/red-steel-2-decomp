// Magma timing TU (packet D0767, speed mode = default "magma" profile, no extra header).
// Class kit of the NoTimingStrategy class (class id lbl_80551450, second id lbl_80551468), its static initialiser
// fn_8041215C, the registrar destructor fn_80412204 and the class descriptor lbl_8054C748. Virtual slot = (offset - 8) / 4.
struct ClassDesc {                                 // static class descriptor (0x15 bytes, 0x18 with padding)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_8054C748;                    // static class descriptor of the strategy class
extern char lbl_8049F5D8[];                       // class name string "NoTimingStrategy"
extern char lbl_8049F558[], lbl_8049F5C4[];       // registrar vtables (per level)
extern char lbl_8054DA98;                         // 8-byte static object, address stored in the descriptor
extern char lbl_8054EFE8;                         // address stored in the descriptor (pC)
extern void* lbl_8054EFEC;                        // registrar object (vptr only), static
extern char lbl_8054C760[];                       // __register_global_object chain node
extern unsigned long lbl_80551450, lbl_80551468;  // class ids (class id getter / QueryInterface)
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
struct TmObj {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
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
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70(void* a);
    virtual void v71(void* a);
};

extern "C" {
unsigned short fn_803C9874(void* self, unsigned long x, void* y, long z);
void fn_804012AC(void*);                          // registrar base constructor
void fn_80402030(void*);                          // per-level registration step
void fn_804012E8(void* self, long del);           // registrar base destructor
void fn_802A5A10(void* p);                        // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_80412204(void* self, short del);
}

// 0x80412034: returns 0
extern "C" long fn_80412034() { return 0; }

// NONMATCHING: 96.8% the target keeps a no-op `ori r3,r3,0` after the call where clrlwi is emitted (harmless: the callee
// returns 0 or 1); logic verified
// 0x8041203C: if (e == 0) return 0; return fn_803C9874(b, c, d, e) != 0;
extern "C" long fn_8041203C(void* a, void* b, unsigned long c, void* d, long e) {
    long r = 0;
    if (e != 0) {
        unsigned short t = fn_803C9874(b, c, d, e);
        r = t != 0;
    }
    return r;
}

// 0x80412088: obj->v70(a)  (arguments swapped, tail call)
extern "C" void fn_80412088(void* a, TmObj* obj) { obj->v70(a); }

// 0x804120A4: obj->v71(a)  (arguments swapped, tail call)
extern "C" void fn_804120A4(void* a, TmObj* obj) { obj->v71(a); }

// 0x804120C0: empty
extern "C" void fn_804120C0() {}

// 0x804120C4: scalar deleting destructor without a base call (delete hook through a pointer)
extern "C" void* fn_804120C4(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80412114: class id getter
extern "C" unsigned long fn_80412114() { return lbl_80551450; }

// 0x8041211C / 0x8041213C: QueryInterface by class id (this or 0)
extern "C" void* fn_8041211C(void* self, unsigned long id) {
    if (id == lbl_80551450) return self;
    if (id == lbl_80551468) return self;
    return 0;
}
extern "C" void* fn_8041213C(void* self, unsigned long id) {
    if (id == lbl_80551450) return self;
    if (id == lbl_80551468) return self;
    return 0;
}

// 0x8041215C: static initialiser (class descriptor + two-level registrar object)
extern "C" void fn_8041215C() {
    ClassDesc* d = &lbl_8054C748;
    d->name = lbl_8049F5D8;
    d->idptr = &lbl_8054DA98;
    d->p8 = 0;
    d->pC = &lbl_8054EFE8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EFEC);
    lbl_8054EFEC = lbl_8049F558; fn_80402030(&lbl_8054EFEC);
    lbl_8054EFEC = lbl_8049F5C4; fn_80402030(&lbl_8054EFEC);
    __register_global_object(&lbl_8054EFEC, (void*)fn_80412204, lbl_8054C760);
}

// 0x80412204: destructor of the registrar object (two levels: null checks + base dtor), then delete when del > 0
extern "C" void* fn_80412204(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80412264 / 0x80412270: address of the static class descriptor
extern "C" ClassDesc* fn_80412264() { return &lbl_8054C748; }
extern "C" ClassDesc* fn_80412270() { return &lbl_8054C748; }
