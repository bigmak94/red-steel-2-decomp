// Magma font/object block (packet D0708, speed mode = default "magma" profile).
// Pattern: allocate through Magma's allocator hook (size, 0), init the block, return it or nothing;
// class-kit shapes (QueryInterface chains, deleting destructors, registrar object) as in ACTION_803A050C.cpp.

extern "C" {
void* fn_8040009C(void* p, void* x);                 // init-and-return helper of a fresh block
void fn_803ED8DC(void* p);                           // constructor of the 0x444-byte object
void fn_803CDC70(void* p);                           // constructor of the 0x14-byte object
void fn_803F87A8(void* self, long del);              // base-class destructor
void fn_804012AC(void* p);                           // registrar base constructor
void fn_804012E8(void* self, long del);              // registrar base destructor
void fn_80402030(void* p);                           // per-level registration step
void fn_802A5A10(void* p);                           // operator delete
void fn_803E2984(void* p, long n);                   // local-stack helper (pops n entries)
void* __register_global_object(void* obj, void* dtor, void* chain);
}

extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma allocator hook (size, 0)
extern void (*lbl_8054DA1C)(void*);                              // Magma delete hook (through a pointer)

extern unsigned long lbl_805511E8, lbl_805511F8, lbl_805511E0;
extern unsigned long lbl_805512C0, lbl_805512A0, lbl_805512B8, lbl_80550FC0, lbl_80550FA8;
extern unsigned long lbl_8054EDF8;
extern char lbl_8054D998[8];
extern char lbl_804960F8[], lbl_8049E410[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_8049C790[], lbl_8049C778[];
extern char lbl_8049C7A8[];
extern char lbl_80547590[16], lbl_805475A0[24];
extern void* lbl_8054EDFC;                           // registrar object (vptr only)

struct ClassDesc {                                    // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_80547578;

// Local work block of fn_803EC1E0 (at r1+8): a small stack of 4-byte entries (count at +0x44).
struct Work {
    unsigned long a;
    void* b;
    unsigned long stack[15];
    long count;
    long c;
    long d;
    long e;
    long f;
};
struct VDisp {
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
    virtual long v57();
    virtual long v58();
};


struct VObj2 {                                     // slot 2 = byte offset 0x10
    virtual void v0();
    virtual void v1();
    virtual void* v2(void* a);
};

// ---- 0x803EC0E4: zero the first three words of the block
extern "C" void fn_803EC0E4(void* p) {
    unsigned long* q = (unsigned long*)p;
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
}

// ---- 0x803EC0F8: allocate 0x1c, set up from (self, arg) through virtual slot 0x10, return the block or 0
extern "C" void* fn_803EC0F8(void* self, void* arg) {
    void* p = lbl_8054DA18(0x1c, 0);
    if (p) {
        void* r = ((VObj2*)self)->v2(arg);
        p = fn_8040009C(p, r);
    }
    return p;
}

// ---- 0x803EC180: allocate 0x10, vtable + zero the words after it
extern "C" void fn_803EC180() {
    void** p = (void**)lbl_8054DA18(0x10, 0);
    if (p) {
        p[0] = lbl_804960F8;
        p[0] = lbl_8049E410;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
    }
}

// ---- 0x803EC1E0: work stack seeded with arg; pops entries, dispatches two tokens to virtual slots 0xec / 0xf0
// NONMATCHING: 91.2% register assignment of the token pointers and the loop count (r29/r31 swapped, count reloaded into r0)
extern "C" long fn_803EC1E0(void* self, void* arg) {
    Work w;
    w.a = lbl_805511E8;
    w.b = arg;
    w.c = 1;
    w.d = -1;
    w.stack[0] = (unsigned long)arg;
    w.count = 1;
    unsigned long* base = w.stack;
    unsigned long ta = lbl_805511F8;
    unsigned long tb = lbl_805511E0;
    while (w.count != 0) {
        unsigned long item = base[w.count - 1];
        if (item == ta) return ((VDisp*)self)->v57();
        if (item == tb) return ((VDisp*)self)->v58();
        fn_803E2984(&w, 1);
    }
    return 0;
}

// ---- 0x803EC2C4: allocate 0x444, construct
extern "C" void fn_803EC2C4() {
    void* p = lbl_8054DA18(0x444, 0);
    if (p) fn_803ED8DC(p);
}

// ---- 0x803EC300: returns 0
extern "C" void* fn_803EC300() { return 0; }

// ---- 0x803EC308: allocate 0x14, construct
extern "C" void fn_803EC308() {
    void* p = lbl_8054DA18(0x14, 0);
    if (p) fn_803CDC70(p);
}

// ---- 0x803EC344: class id
extern "C" unsigned long fn_803EC344() { return lbl_805512C0; }

// ---- 0x803EC34C: QueryInterface by class id (self or 0)
extern "C" void* fn_803EC34C(void* self, unsigned long id) {
    if (id == lbl_805512C0) return self;
    if (id == lbl_805512A0) return self;
    if (id == lbl_805512B8) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// ---- 0x803EC390: the same QueryInterface chain (second copy in this TU)
extern "C" void* fn_803EC390(void* self, unsigned long id) {
    if (id == lbl_805512C0) return self;
    if (id == lbl_805512A0) return self;
    if (id == lbl_805512B8) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

extern "C" void* fn_803EC3D4(void* self, short del);
// ---- 0x803EC440: deleting destructor of the secondary base (this - 4), a tail call in the original
// NONMATCHING: 50% the original passes `del` through without the extsh; the compiler extends the short argument
extern "C" void* fn_803EC440(void* self, short del) {
    return fn_803EC3D4((char*)self - 4, del);
}

// ---- 0x803EC3D4: scalar deleting destructor (base call, then delete hook)
extern "C" void* fn_803EC3D4(void* self, short del) {
    if (self) {
        fn_803F87A8(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x803EC448: class id
extern "C" unsigned long fn_803EC448() { return lbl_805511E8; }

// ---- 0x803EC450 / 0x803EC454: empty functions
extern "C" void fn_803EC450() {}
extern "C" void fn_803EC454() {}

// ---- 0x803EC458: static initialiser (class descriptor + five-level registrar object)
extern "C" void* fn_803EC5A4(void* self, short del);
extern "C" void fn_803EC458() {
    ClassDesc* d = &lbl_80547578;
    d->name = lbl_8049C7A8;
    d->idptr = lbl_8054D998;
    d->p8 = 0;
    d->pC = &lbl_8054EDF8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EDFC);
    lbl_8054EDFC = lbl_80497EA0; fn_80402030(&lbl_8054EDFC);
    lbl_8054EDFC = lbl_80498DE8; fn_80402030(&lbl_8054EDFC);
    lbl_8054EDFC = lbl_8049B1A8; fn_80402030(&lbl_8054EDFC);
    lbl_8054EDFC = lbl_8049C790; fn_80402030(&lbl_8054EDFC);
    lbl_8054EDFC = lbl_8049C778; fn_80402030(&lbl_8054EDFC);
    __register_global_object(&lbl_8054EDFC, (void*)fn_803EC5A4, lbl_80547590);
}

// ---- 0x803EC53C: deleting destructor, four-level registrar-style chain
extern "C" void* fn_803EC53C(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) fn_804012E8(self, 0);
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// ---- 0x803EC5A4: registrar destructor, five levels around the base destructor
extern "C" void* fn_803EC5A4(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    if (self) fn_804012E8(self, 0);
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// ---- 0x803EC610 / 0x803EC61C: address of a static block
extern "C" void* fn_803EC610() { return lbl_805475A0; }
extern "C" void* fn_803EC61C() { return lbl_805475A0; }

// ---- 0x803EC628 / 0x803EC634: address of the static class descriptor
extern "C" void* fn_803EC628() { return &lbl_80547578; }
extern "C" void* fn_803EC634() { return &lbl_80547578; }
