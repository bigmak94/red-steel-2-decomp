// Magma widget TU (packet D0678), 0x803D089C-0x803D0F24, speed mode (default "magma" profile, no mode include).
// Pool-or-new object helpers over lbl_805439A8 (pool at +8), a 2-entry table with a static initialiser,
// class-id getters and QueryInterface chains, deleting destructors, a zeroing helper and two address getters.

struct Tri { unsigned long a, b, c; };                 // 12-byte block copied by the initialiser

struct Ent28 {                                          // 0x28-byte table entry at lbl_80543768
    void* vt; unsigned long w4; unsigned long w8; Tri ta; Tri tb; unsigned char b24; char pad[3];
};

struct Blk18 {                                          // 0x18-byte static block at lbl_80543740
    void* vt; void* p4; unsigned long w8; void* p12;
    unsigned char b16, b17, b18, b19, b20;
};

struct MgrBase {                                        // virtual slots: slot n is at offset 8 + 4n
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* v3(unsigned long id);                 // slot 3 (offset 0x14)
};

extern "C" {
void fn_804012AC(void*);                                // registrar base constructor
void fn_80402030(void*);                                // per-level registration step
void fn_804012E8(void*, long);                          // registrar base destructor
void fn_802A5A10(void*);                                // operator delete
void fn_804008CC(void*, long);                          // base destructor of the 0xc-byte class
void fn_8040085C(void*, long, long, long, void*);        // pool constructor helper
void fn_803F0E08(void*, void*);                         // table insert (table, row)
void* fn_80400B98(void*);                               // pool allocator (new)
void* fn_8039FDCC(void*, short);                        // destructor of the lbl_8054ED8C registrar
void* fn_803D0D20(void*, short);                        // deleting destructor (registrar of lbl_8054ED90)
void* fn_803D0D80(void*, short);                        // deleting destructor (pool class)
long __ptmf_test(void* p);
void __register_global_object(void* obj, void* dtor, void* chain);
}

extern void* (*lbl_8054DA18)(unsigned long, long);     // Magma operator new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                    // Magma operator delete hook (called through a pointer)

extern char lbl_805439A8[0x1c];                        // pool object (vptr at +0, flag byte at +8)
extern char lbl_8049B1CC[], lbl_8049C9E0[], lbl_8049B130[], lbl_80497488[];   // vtables
extern char lbl_8049B218[], lbl_8049B1F8[], lbl_8049CAC8[], lbl_8049B1D8[], lbl_80497468[];
extern char lbl_8049B1A8[], lbl_80497EA0[], lbl_80498DE8[], lbl_80497E88[];
extern char lbl_8054D948[8], lbl_8054ED88[4];
extern Blk18 lbl_80543740;
extern Ent28 lbl_80543768[2];
extern char lbl_805437B8[0x1e4];
extern char lbl_805439D0[0x18];
extern char lbl_8054399C[0xc], lbl_805439C4[0xc], lbl_80543758[0x10];
extern Tri lbl_8042DF28, lbl_8049B1C0;
extern void* lbl_8054ED8C;                             // registrar objects (vptr only)
extern void* lbl_8054ED90;
extern signed char lbl_8054ED94, lbl_8054ED95;
extern unsigned long lbl_8054EE70;
extern unsigned long lbl_80551154, lbl_80551228, lbl_80551150, lbl_80550FC0, lbl_80550FA8;

// 0x803D089C: empty function
extern "C" void fn_803D089C() {}

// 0x803D08A0: *out = a pool-or-new 0xc-byte object (three vtables, +8 copied from src); the result gets a reference
extern "C" void fn_803D08A0(void** out, void* src) {
    void* p;
    if (((unsigned char*)lbl_805439A8)[8]) p = fn_80400B98(lbl_805439A8);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        *(void**)p = lbl_80497488;
        ((unsigned long*)p)[1] = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_8049B130;
        ((unsigned long*)p)[2] = ((unsigned long*)src)[2];
    }
    *out = p;
    if (p) ((unsigned long*)p)[1]++;
}

// 0x803D0958: other->v3(lbl_80551154) (or 0 for a null other), then compare the +8 words
extern "C" int fn_803D0958(void* self, void* other) {
    void* r = other ? ((MgrBase*)other)->v3(lbl_80551154) : 0;
    return r == 0 ? 0 : (((unsigned long*)r)[2] == ((unsigned long*)self)[2]);
}

// 0x803D09CC / 0x803D09EC: QueryInterface by id (this for lbl_80551154 / lbl_80551228, else 0)
extern "C" void* fn_803D09CC(void* self, unsigned long id) {
    if (id == lbl_80551154) return self;
    if (id == lbl_80551228) return self;
    return 0;
}
extern "C" void* fn_803D09EC(void* self, unsigned long id) {
    if (id == lbl_80551154) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803D0A0C: class id
extern "C" unsigned long fn_803D0A0C() { return lbl_80551154; }

// 0x803D0A14 / 0x803D0A20: address of the static block lbl_80543740
extern "C" void* fn_803D0A14() { return &lbl_80543740; }
extern "C" void* fn_803D0A20() { return &lbl_80543740; }

// 0x803D0A2C: class id
extern "C" unsigned long fn_803D0A2C() { return lbl_80551150; }

// 0x803D0A34: QueryInterface by class id (this or 0)
extern "C" void* fn_803D0A34(void* self, unsigned long id) {
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803D0A60: static initialiser of the TU (two static blocks, two registrars, a table, the pool class)
// NONMATCHING: 86% the 58-iteration zeroing loop is unrolled 2x (the original is a plain bdnz loop; every loop form tried unrolls), the table entry's Tri spill to the stack and the register order of the table pointers differ, and the pool argument is computed last
extern "C" void fn_803D0A60() {
    lbl_80543740.vt = lbl_8049B218;
    lbl_80543740.p4 = lbl_8054D948;
    lbl_80543740.w8 = 0;
    lbl_80543740.p12 = lbl_8054ED88;
    lbl_80543740.b16 = 1; lbl_80543740.b17 = 0; lbl_80543740.b18 = 0; lbl_80543740.b19 = 0; lbl_80543740.b20 = 0;

    fn_804012AC(&lbl_8054ED8C);
    lbl_8054ED8C = lbl_80497EA0; fn_80402030(&lbl_8054ED8C);
    lbl_8054ED8C = lbl_80498DE8; fn_80402030(&lbl_8054ED8C);
    lbl_8054ED8C = lbl_8049B1A8; fn_80402030(&lbl_8054ED8C);
    __register_global_object(&lbl_8054ED8C, (void*)fn_8039FDCC, lbl_80543758);

    Ent28* e = lbl_80543768;
    e->vt = lbl_8049B1F8;
    e->w4 = 0;
    e->w8 = 0;
    Tri t = lbl_8042DF28;
    unsigned long a = t.a;
    unsigned long b = t.b;
    e->ta.a = a;
    e->ta.b = b;
    unsigned long c = t.c;
    e->ta.c = c;
    e->tb.a = a;
    e->tb.b = b;
    e->tb.c = c;
    e->b24 = 0;
    Ent28* f = e + 1;
    f->vt = lbl_8049B1F8;
    f->w4 = 2;
    f->w8 = 0;
    f->ta = lbl_8049B1C0;
    f->tb.a = a;
    f->tb.b = b;
    f->tb.c = c;
    f->b24 = 0;

    char* blk = lbl_805437B8;
    unsigned long* q = (unsigned long*)blk;
    q[1] = 0; q[2] = 0; q[3] = 0;
    *(void**)blk = lbl_8049CAC8;
    char* p = blk + 0xc;
    int cnt = 58;
    while (cnt--) {
        *(unsigned long*)(p + 4) = 0;
        p += 8;
        *(unsigned long*)p = 0;
    }
    lbl_805437B8[0x1e0] = 0; lbl_805437B8[0x1e1] = 0; lbl_805437B8[0x1e2] = 0;
    Ent28* e2 = lbl_80543768;
    Ent28* g = e2;
    for (unsigned long i = 0; i < 2; i++) {
        if (e2->w4) fn_803F0E08(blk, g);
        e2++; g++;
    }

    if (!lbl_8054ED94) {
        fn_8040085C(lbl_805439A8, 12, 0, 0x20, lbl_8049B218 + 0xc);
        *(void**)lbl_805439A8 = lbl_8049B1CC;
        __register_global_object(lbl_805439A8, (void*)fn_803D0D80, lbl_8054399C);
        lbl_8054ED94 = 1;
    }

    if (!lbl_8054ED95) {
        fn_804012AC(&lbl_8054ED90);
        lbl_8054ED90 = lbl_80497468; fn_80402030(&lbl_8054ED90);
        lbl_8054ED90 = lbl_8049B1D8; fn_80402030(&lbl_8054ED90);
        __register_global_object(&lbl_8054ED90, (void*)fn_803D0D20, lbl_805439C4);
        lbl_8054ED95 = 1;
    }
}

// 0x803D0D20: deleting destructor of the lbl_8054ED90 registrar (two levels)
extern "C" void* fn_803D0D20(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803D0D80: deleting destructor (base destructor, then the delete hook)
extern "C" void* fn_803D0D80(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803D0DEC: word at +4
extern "C" void* fn_803D0DEC(void* self) { return ((void**)self)[1]; }

// NONMATCHING: 92.6% register allocation of the flag merge (the original keeps the word at +8 in r3, the OR in r0; same as WIDGET_803AD0CC)
// 0x803D0DF4: word at +8 | 0x10 if the pmf at +0x18 is set | 0x08 if the pmf at +0xC is set
extern "C" unsigned long fn_803D0DF4(void* self) {
    long m1 = (__ptmf_test((char*)self + 0x18) != 0 ? -1 : 0) & 0x10;
    long m2 = (__ptmf_test((char*)self + 0xC) != 0 ? -1 : 0) & 0x08;
    long m = m2 | m1;
    unsigned long w = ((unsigned long*)self)[2];
    return w | m;
}

// 0x803D0E60 / 0x803D0E6C: address of the static block lbl_805439D0
extern "C" void* fn_803D0E60() { return lbl_805439D0; }
extern "C" void* fn_803D0E6C() { return lbl_805439D0; }

// 0x803D0E78: zero three words
extern "C" void fn_803D0E78(void* self) {
    unsigned long* q = (unsigned long*)self;
    q[0] = 0; q[1] = 0; q[2] = 0;
}

// 0x803D0E8C: returns 0
extern "C" void* fn_803D0E8C() { return 0; }

// 0x803D0E94: pool-or-new 0xc-byte object (three vtables, +8 from lbl_8054EE70)
extern "C" void fn_803D0E94() {
    void* p;
    if (((unsigned char*)lbl_805439A8)[8]) p = fn_80400B98(lbl_805439A8);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        *(void**)p = lbl_80497488;
        ((unsigned long*)p)[1] = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_8049B130;
        ((unsigned long*)p)[2] = lbl_8054EE70;
    }
}

// 0x803D0F1C: byte at +0x24
extern "C" unsigned char fn_803D0F1C(void* self) { return ((unsigned char*)self)[0x24]; }
