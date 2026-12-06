// Magma widget class kits, packet D0697 (0x803E0464-0x803E0D1C, whole TU), speed mode (default "magma" profile).
// The static initialiser 0x803E08A4 registers the class descriptors, the registrar (4 levels), two member objects
// (0x1C and 0x28-entry tables) and the 0x3A-word zeroed Big object at lbl_80544720.

struct ClassDesc {                                  // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct Tri { unsigned long a, b, c; };               // 12-byte block copied by the initialiser
struct Ent28 {                                       // 0x28-byte entry of lbl_805446D0
    void* vt; long w4; long w8; Tri ta; Tri tb; unsigned char b24; char pad[3];
};
struct Obj1C { void* vt; unsigned long rest[6]; };   // 0x1C-byte object (lbl_805446B0)
struct Obj28 { void* vt; unsigned long w4; unsigned char b8; unsigned char pad[0x13]; };  // lbl_8053F284
struct Big { void* vt; void* f4; unsigned long w8; unsigned long wC; unsigned long rest[0x1D0 / 4];
             unsigned char b1E0, b1E1, b1E2; };

// virtual-slot views: slot k is the word at 8 + 4k (CodeWarrior vtables have two header words)
struct VS8 {                                         // slot 8 (offset 0x28): returns a name
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual const char* v8();
};
struct VS53 {                                        // slot 53 (offset 0xDC): takes one argument
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52();
    virtual void* v53(void*);
};

struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);

extern ClassDesc lbl_80544680;                       // class descriptor (0x803E0814 / 0x803E0820)
extern Big lbl_80544720;                             // zeroed object (0x803E0670 / 0x803E067C)
extern Obj1C lbl_805446B0;                           // 0x1C object with a delete-hook destructor
extern Ent28 lbl_805446D0[2];                        // two entries, 0x28 apart
extern Obj28 lbl_8053F284;                           // singleton-able object
extern Tri lbl_8042DF28, lbl_8049BB18, lbl_8049BB0C;
extern char lbl_8049BAA0[], lbl_8049BB00[], lbl_8049BB50[], lbl_8049BB24[], lbl_8049BB30[], lbl_8049CAC8[];
extern char lbl_80497488[], lbl_8049C9E0[], lbl_804970F4[], lbl_804974C0[], lbl_80497468[], lbl_804974D0[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_8049BAE8[];
extern char lbl_80544698[], lbl_805446A4[], lbl_80544904[], lbl_80544910[], lbl_80549184[];
extern char lbl_8054D980, lbl_8054EDC8;
extern void* lbl_8054EDCC;                           // registrar object (vptr only), sda21
extern void* lbl_8054EB48;                           // second registrar object, sda21
extern signed char lbl_8054EB8D, lbl_8054EB9F;       // one-time init guards
extern void (*lbl_8054DA1C)(void*);                  // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook
extern unsigned long lbl_805511A8, lbl_80551150, lbl_80550FC0, lbl_80550FA8;

extern "C" {
void fn_803D05EC(void* self);                        // base constructor (first base)
void fn_803D0608(void* self, long del);              // base destructor
void fn_8039A7C4(void* self, long del);              // base destructor of the subobject
void fn_8039A714(void* self, void* other);           // subobject constructor
long fn_80400FC8(void* table, void* key);            // lookup in lbl_805446B0
void fn_80400E64(void* table, void* key);            // remove from lbl_805446B0
void* fn_80400B98(void* singleton);                  // singleton accessor
void fn_804008CC(void* self, long del);              // base destructor
void fn_803F0E08(void* a, void* b);
void fn_803B30B0(void* self, const char* name);
void fn_804012AC(void*);                             // registrar base constructor
void fn_80402030(void*);                             // per-level registration step
void fn_804012E8(void* self, long del);              // registrar base destructor
void fn_802A5A10(void* p);                           // operator delete
void fn_8040085C(void* obj, long size, long a, long b, void* c);
void fn_8039BD0C(void*, long);
void fn_8039C98C(void*, long);
void* __register_global_object(void* obj, void* dtor, void* chain);
long __ptmf_test(void* p);
}

// 0x803E0464: constructor of a two-base class (first base, then two vtable words, three zero words)
extern "C" void* fn_803E0464(void* self) {
    fn_803D05EC(self);
    *(void**)self = lbl_8049BAA0;
    *(void**)((char*)self + 0xC) = lbl_8049BB00;
    *(unsigned long*)((char*)self + 0x10) = 0;
    *(unsigned long*)((char*)self + 0x14) = 0;
    *(unsigned long*)((char*)self + 0x18) = 0;
    return self;
}

// 0x803E04BC: scalar deleting destructor with a subobject at +4
extern "C" void* fn_803E04BC(void* self, short del) {
    if (self) {
        if ((char*)self + 4) fn_8039A7C4((char*)self + 4, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// NONMATCHING: 99.8% register choice of the first subobject test (target reuses r3, this build uses r0)
// 0x803E0534: scalar deleting destructor with subobjects at +0xC/+0x10, then a base destructor, then a
// table removal (or the delete hook)
extern "C" void* fn_803E0534(void* self, short del) {
    if (self) {
        if ((char*)self + 0xC) {
            if ((char*)self + 0x10) fn_8039A7C4((char*)self + 0x10, 0);
        }
        fn_803D0608(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(&lbl_805446B0, self)) fn_80400E64(&lbl_805446B0, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803E05EC: swaps its two arguments and tail-calls virtual slot 53 of the second one
extern "C" void* fn_803E05EC(void* a, VS53* b) { return b->v53(a); }

// 0x803E0608: empty (vtable entry)
extern "C" void fn_803E0608() {}

// 0x803E060C: same as 0x803E05EC
extern "C" void* fn_803E060C(void* a, VS53* b) { return b->v53(a); }

// 0x803E0628: empty (vtable entry)
extern "C" void fn_803E0628() {}

// 0x803E062C: deleting destructor without a base (operator delete when del > 0)
extern "C" void* fn_803E062C(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803E0670 / 0x803E067C: address of the zeroed Big object
extern "C" void* fn_803E0670() { return &lbl_80544720; }
extern "C" void* fn_803E067C() { return &lbl_80544720; }

// 0x803E0688: factory: reuses the singleton when its flag is set, otherwise allocates 0x14 bytes through the
// Magma new hook; constructs the object, stores it in *out and bumps its reference count
extern "C" void fn_803E0688(void** out, char* arg) {
    char* p;
    if (lbl_8053F284.b8 != 0) p = (char*)fn_80400B98(&lbl_8053F284);
    else p = (char*)lbl_8054DA18(0x14, 0);
    if (p != 0) {
        *(void**)p = lbl_80497488;
        *(unsigned long*)(p + 4) = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_804970F4;
        fn_8039A714(p + 8, arg + 0x10);
    }
    *out = p;
    if (p != 0) *(unsigned long*)(p + 4) += 1;
}

// NONMATCHING: 95.0% register allocation around the default-name test (target computes self+0x10 into r3 before the test)
// 0x803E0754: calls v8() on the argument, then sets the text of self+0x10 (default name when null)
extern "C" void fn_803E0754(char* self, VS8* arg) {
    const char* s = arg->v8();
    fn_803B30B0(self + 0x10, s ? s : lbl_80549184);
}

// 0x803E07AC: scalar deleting destructor with a four-level registrar base (the registrar dtor of this TU)
extern "C" void* fn_803E07AC(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) fn_804012E8(self, 0); } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803E0814 / 0x803E0820: address of the class descriptor lbl_80544680
extern "C" void* fn_803E0814() { return &lbl_80544680; }
extern "C" void* fn_803E0820() { return &lbl_80544680; }

// 0x803E082C: class-id global
extern "C" unsigned long fn_803E082C() { return lbl_805511A8; }

// 0x803E0834 / 0x803E086C: QueryInterface by class id (this or 0)
extern "C" void* fn_803E0834(void* self, unsigned long id) {
    if (id == lbl_805511A8) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803E086C(void* self, unsigned long id) {
    if (id == lbl_805511A8) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

extern "C" void* fn_803E0BC8(void* self, short del);

// NONMATCHING: 91.9% initialiser (logic verified): the entry table and the Tri copies get different base registers,
// the zero loop is a bdnz loop in the original (every loop form tried keeps a subi/bne or unrolls), the vtable value is
// held in r7, and the name argument of the second object is evaluated after the other arguments
// ---- 0x803E08A4: static initialiser of the widget TU (descriptor, registrar, objects, table, guards)
static inline void copy_tri_ptr(Tri* d, const Tri* s) {
    const unsigned long* w = (const unsigned long*)s;
    unsigned long a = w[0];
    unsigned long b = w[1];
    d->a = a;
    d->b = b;
    unsigned long c = w[2];
    d->c = c;
}

extern "C" void fn_803E08A4() {
    lbl_80544680.name = lbl_8049BB50 + 0x73;
    lbl_80544680.idptr = &lbl_8054D980;
    lbl_80544680.p8 = 0;
    lbl_80544680.pC = &lbl_8054EDC8;
    lbl_80544680.b10 = 1; lbl_80544680.b11 = 0; lbl_80544680.b12 = 0; lbl_80544680.b13 = 0; lbl_80544680.b14 = 0;
    fn_804012AC(&lbl_8054EDCC);
    lbl_8054EDCC = lbl_80497EA0; fn_80402030(&lbl_8054EDCC);
    lbl_8054EDCC = lbl_80498DE8; fn_80402030(&lbl_8054EDCC);
    lbl_8054EDCC = lbl_8049B1A8; fn_80402030(&lbl_8054EDCC);
    lbl_8054EDCC = lbl_8049BAE8; fn_80402030(&lbl_8054EDCC);
    __register_global_object(&lbl_8054EDCC, (void*)fn_803E07AC, lbl_80544698);

    fn_8040085C(&lbl_805446B0, 0x1C, 1, 0, 0);
    lbl_805446B0.vt = lbl_8049BB24;
    __register_global_object(&lbl_805446B0, (void*)fn_803E0BC8, lbl_805446A4);

    Ent28* e = lbl_805446D0;
    void* vt = lbl_8049BB30;
    e->vt = vt;
    e->w4 = 0;
    e->w8 = 0;
    {
        const Tri* src = &lbl_8042DF28;
        unsigned long a = src->a;
        unsigned long b = src->b;
        e->ta.a = a;
        e->ta.b = b;
        unsigned long c = src->c;
        e->ta.c = c;
        e->tb.a = a;
        e->tb.b = b;
        e->tb.c = c;
    }
    e->b24 = 0;
    e[1].vt = vt;
    e[1].w4 = 0x15;
    e[1].w8 = 2;
    copy_tri_ptr(&e[1].ta, &lbl_8049BB18);
    copy_tri_ptr(&e[1].tb, &lbl_8049BB0C);
    e[1].b24 = 0;

    Big* bp = &lbl_80544720;
    bp->f4 = 0;
    bp->w8 = 0;
    bp->wC = 0;
    bp->vt = lbl_8049CAC8;
    {
        char* p = (char*)bp + 0xC;
        char* end = p + 0x3A * 8;
        do {
            *(unsigned long*)(p + 4) = 0;
            p += 8;
            *(unsigned long*)p = 0;
        } while (p != end);
    }
    lbl_80544720.b1E0 = 0;
    lbl_80544720.b1E1 = 0;
    lbl_80544720.b1E2 = 0;
    {
        unsigned long i = 0;
        Ent28* a = lbl_805446D0;
        Ent28* b = lbl_805446D0;
        do {
            if (a->w4 != 0) fn_803F0E08(bp, b);
            a++;
            b++;
            i++;
        } while (i < 2);
    }
    if (lbl_8054EB8D == 0) {
        void* nm = lbl_8049BB50 + 0x82;
        fn_8040085C(&lbl_8053F284, 0x14, 0, 0x20, nm);
        lbl_8053F284.vt = lbl_804974C0;
        __register_global_object(&lbl_8053F284, (void*)fn_8039BD0C, lbl_80544904);
        lbl_8054EB8D = 1;
    }
    if (lbl_8054EB9F == 0) {
        fn_804012AC(&lbl_8054EB48);
        lbl_8054EB48 = lbl_80497468; fn_80402030(&lbl_8054EB48);
        lbl_8054EB48 = lbl_804974D0; fn_80402030(&lbl_8054EB48);
        __register_global_object(&lbl_8054EB48, (void*)fn_8039C98C, lbl_80544910);
        lbl_8054EB9F = 1;
    }
}

// 0x803E0BC8: scalar deleting destructor (base destructor, then the delete hook when del > 0)
extern "C" void* fn_803E0BC8(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803E0C34: word at +4
extern "C" void* fn_803E0C34(void* self) { return *(void**)((char*)self + 4); }

// NONMATCHING: 92.6% register allocation of the flag merge (target keeps the word at +8 in r3, the OR in r0)
// 0x803E0C3C: word at +8 | 0x10 if the pmf at +0x18 is set | 0x08 if the pmf at +0xC is set
extern "C" unsigned long fn_803E0C3C(void* self) {
    long m1 = (__ptmf_test((char*)self + 0x18) != 0 ? -1 : 0) & 0x10;
    long m2 = (__ptmf_test((char*)self + 0xC) != 0 ? -1 : 0) & 0x08;
    long m = m2 | m1;
    unsigned long w = *(unsigned long*)((char*)self + 8);
    return w | m;
}

// 0x803E0CA8: byte at +0x24
extern "C" unsigned char fn_803E0CA8(void* self) { return ((unsigned char*)self)[0x24]; }

// NONMATCHING: 99% the original calls runtime thunk fn_802A61B4 (the 4-byte-pmf helper), this build calls __ptmf_scall
// 0x803E0CB0: calls the pmf stored at holder+0xC on self with (a, b)
extern "C" void fn_803E0CB0(PMF_Target* self, void* holder, long a, long b) {
    (self->*(*(PMF*)((char*)holder + 0xC)))(a, b);
}

// 0x803E0CE4: calls the pmf stored at holder+0x18 on self with (a, b)
extern "C" void fn_803E0CE4(void* holder, PMF_Target* self, long a, long b) {
    (self->*(*(PMF*)((char*)holder + 0x18)))(a, b);
}
