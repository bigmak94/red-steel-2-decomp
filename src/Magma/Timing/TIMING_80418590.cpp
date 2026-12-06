// Magma timing TU, packet D0782 (speed mode = default "magma" profile, no extra header).
// VObj: vptr, virtual slot N is at vptr+(8+4N). Ref objects: vptr (slot 0 = release(del)), rc at +4.
// Key (0x10 bytes): {ref; a; b; c}, passed as the second argument of slot 73.
struct RefObj { virtual void release(long del); long rc; };
struct Key { RefObj* ref; long a; long b; unsigned char c; };
struct VObj {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56(void* a);
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73(void* k, void* ev);
    virtual void s74(void* a);
};

// vtable slot of an object by byte offset (offset 0xNN = slot (0xNN-8)/4), called with (a, b)
#define VFN2(o, off) (*(void (**)(void*, void*))((char*)*(void**)(o) + (off)))

extern char lbl_8054EE20;                          // Magma lookup table (small data, @sda21)
extern void* lbl_8054EB10;                         // global object with a callback at +0x9c

extern "C" {
void fn_803F3404(RefObj** out, long idx, void* tbl);   // lookup: out = refcounted object
void fn_803B1364(void** out, void* a, long* b);
}

// refcount copy / release
static inline void rc_inc(RefObj* p) { if (p) p->rc++; }
static inline void rc_dec(RefObj* p) { if (p) { if (p->rc <= 1) { if (p) p->release(1); } else p->rc--; } }

extern "C" {

// NONMATCHING: 99.5% the vtable slot 42 of arg1 is called through a function pointer; the target loads it from the argument register directly
void fn_80418590(VObj* self, void* arg1) {
    void* sp8;
    self->s6();
    void (*f)(void*, void*) = *(void (**)(void*, void*))((char*)*(void**)arg1 + 0xb0);
    f(&sp8, arg1);
    self->s74(&sp8);
}

// four key blocks, each with its own temporaries
void fn_80418604(VObj* self, void* arg1) {
    char* base = (char*)arg1;
    if (*(long*)(base + 0x5c) != 0) {
        Key k;
        RefObj* t;
        fn_803F3404(&t, 0x59, &lbl_8054EE20);
        k.ref = t; rc_inc(k.ref);
        rc_dec(t);
        k.a = 0x59; k.b = -1; k.c = 0;
        self->s73(base + 0x54, &k);
        if (&k.ref != 0) rc_dec(k.ref);
    }
    if (*(long*)(base + 0x78) != 0) {
        Key k;
        RefObj* t;
        fn_803F3404(&t, 0x5B, &lbl_8054EE20);
        k.ref = t; rc_inc(k.ref);
        rc_dec(t);
        k.a = 0x5B; k.b = -1; k.c = 0;
        self->s73(base + 0x70, &k);
        if (&k.ref != 0) rc_dec(k.ref);
    }
    if (*(long*)(base + 0x94) != 0) {
        Key k;
        RefObj* t;
        fn_803F3404(&t, 0x5D, &lbl_8054EE20);
        k.ref = t; rc_inc(k.ref);
        rc_dec(t);
        k.a = 0x5D; k.b = -1; k.c = 0;
        self->s73(base + 0x8c, &k);
        if (&k.ref != 0) rc_dec(k.ref);
    }
    if (*(long*)(base + 0xb0) != 0) {
        Key k;
        RefObj* t;
        fn_803F3404(&t, 0x5F, &lbl_8054EE20);
        k.ref = t; rc_inc(k.ref);
        rc_dec(t);
        k.a = 0x5F; k.b = -1; k.c = 0;
        self->s73(base + 0xa8, &k);
        if (&k.ref != 0) rc_dec(k.ref);
    }
}

// NONMATCHING: 93.3% loop over the long array at +0x18 (count at +0x1C) then one key at +0x14; the target keeps the key address and the loop index in different registers and uses a 0x60 frame
void fn_804189F8(VObj* self, void* arg1) {
    char* base = (char*)arg1;
    long i;
    Key k;
    RefObj* t;
    self->s56(arg1);
    for (i = 0; i < *(long*)(base + 0x1c); i++) {
        long key = ((long*)*(char**)(base + 0x18))[i];
        fn_803F3404(&t, 0, &lbl_8054EE20);
        k.ref = t; rc_inc(k.ref);
        rc_dec(t);
        k.a = 0; k.b = -1; k.c = 0;
        self->s73((void*)key, &k);
        if (&k.ref != 0) rc_dec(k.ref);
    }
    fn_803F3404(&t, 0, &lbl_8054EE20);
    k.ref = t; rc_inc(k.ref);
    rc_dec(t);
    k.a = 0; k.b = -1; k.c = 0;
    self->s73((void*)*(long*)(base + 0x14), &k);
    if (&k.ref != 0) rc_dec(k.ref);
}

void fn_80418C74(VObj* self, void* arg1) {
    void* g = lbl_8054EB10;
    void (*cb)(void*) = *(void (**)(void*))((char*)g + 0x9c);
    if (cb != 0) cb(g);
    Key k;
    RefObj* t;
    fn_803F3404(&t, 0, &lbl_8054EE20);
    k.ref = t; rc_inc(k.ref);
    rc_dec(t);
    k.a = 0; k.b = -1; k.c = 0;
    self->s73((void*)*(long*)((char*)arg1 + 0x14), &k);
    if (&k.ref != 0) rc_dec(k.ref);
    self->s56(arg1);
}

void fn_80418E48(VObj* self, void* arg1) {
    char* base = (char*)arg1;
    void* sp10;
    long zero;
    RefObj* t;
    if (*(long*)(base + 0x2c) != 0) {
        Key k;
        fn_803F3404(&t, 0x55, &lbl_8054EE20);
        k.ref = t; rc_inc(k.ref);
        rc_dec(t);
        k.a = 0x55; k.b = -1; k.c = 0;
        self->s73(base + 0x24, &k);
        if (&k.ref != 0) rc_dec(k.ref);
    }
    zero = 0;
    fn_803B1364(&sp10, arg1, &zero);
    self->s74(&sp10);
}

// Virtual thunks: tail call of one slot with the same argument.
void fn_80418C34(VObj* self) { self->s25(); }
void fn_80418C44(VObj* self) { self->s36(); }
void fn_80418C54(VObj* self) { self->s36(); }
void fn_80418C64(VObj* self) { self->s38(); }
void fn_80418DB8(VObj* self) { self->s19(); }
void fn_80418DC8(VObj* self) { self->s19(); }
void fn_80418DD8(VObj* self) { self->s19(); }
void fn_80418DE8(VObj* self) { self->s19(); }
void fn_80418DF8(VObj* self) { self->s13(); }
void fn_80418E08(VObj* self) { self->s13(); }
void fn_80418E18(VObj* self) { self->s14(); }
void fn_80418E28(VObj* self) { self->s15(); }
void fn_80418E38(VObj* self) { self->s16(); }
void fn_80418F9C(VObj* self) { self->s27(); }
void fn_80418FAC(VObj* self) { self->s28(); }
void fn_80418FBC(VObj* self) { self->s29(); }
void fn_80418FCC(VObj* self) { self->s28(); }
void fn_80418FDC(VObj* self) { self->s31(); }
void fn_80418FEC(VObj* self) { self->s31(); }
void fn_80418FFC(VObj* self) { self->s31(); }

}
