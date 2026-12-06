// Magma widget group, packet D0690 (0x803D9E38-0x803DA66C), speed mode (default "magma" profile, no include).
// A widget with two embedded sub-objects (0x34, 0x38), four flag bytes (0x3C-0x3F) and a top-bit flag (0x40):
// its constructor and deleting destructor, a vtable-slot dispatcher pair, flag getters and setters that forward
// to helpers over the flag bytes, and bit-count loops over the flag bytes.

struct Bits8 { unsigned char top : 1; unsigned char rest : 7; };   // first field = MSB

// virtual slot k is the word at byte offset 8 + 4k (CodeWarrior vtables have two header words)
struct VI {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void* s8();
    virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual long s15(void* p);
    virtual void s16();
    virtual long s17();
    virtual void s18(); virtual void s19();
    virtual long s20(void* p);
    virtual void s21(); virtual void s22();
    virtual long s23(void* p);
    virtual void s24(); virtual void s25();
    virtual long s26(void* p);
    virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual long s36(void* a);
    virtual void s37(void* a);
};

struct WIDG_D690 {
    void* vt;                  // 0x00
    char p04[0x10];
    void* f14;                 // 0x14: sub-object with a slot-37 handler
    char p18[0x18];
    void* f30;                 // 0x30: owned object (deleted with fn_803DD418 + hook)
    void* w34;                 // 0x34: sub-object (ctor fn_803B7D50, dtor fn_803B7CD4)
    void* w38;                 // 0x38: sub-object (ctor fn_803B7DD8, dtor fn_803B7D5C)
    unsigned char b3c, b3d, b3e, b3f;
    Bits8 b40;
};

extern "C" {
void fn_803D8888(WIDG_D690* self);                       // base constructor
void fn_803D8914(WIDG_D690* self, long del);             // base destructor
void fn_803B7D50(void* p);
void fn_803B7DD8(void* p);
void fn_803B7CD4(void* p);
void fn_803B7D5C(void* p);
void fn_803DD418(void* p, long del);
long fn_80400FC8(void* table, void* obj);
void fn_80400E64(void* table, void* obj);
void* fn_803D4C30(void* obj, unsigned char* v);
void fn_803D4BE4(void* obj, unsigned char* v, void* self, long flag);
void fn_803D62A4(void* obj, void* self, void* p);
void fn_803DC940(void* self, unsigned char* flag, unsigned char* v);
void fn_803DC980(void* self, unsigned char* flag, unsigned char* v, long x);
}

extern char lbl_8049B6C8[];                              // vtable of WIDG_D690
extern void* lbl_80551178;                               // global pointer (value returned by fn_803D9E38)
extern char lbl_80544278[];                              // 0x20-byte table object
extern void (*lbl_8054DA1C)(void*);                      // Magma delete hook (called through a pointer)

// 0x803D9E38: returns the global pointer
extern "C" void* fn_803D9E38() { return lbl_80551178; }

// 0x803D9E40: constructor (returns this)
extern "C" WIDG_D690* fn_803D9E40(WIDG_D690* self) {
    fn_803D8888(self);
    self->vt = lbl_8049B6C8;
    self->f30 = 0;
    char* q = (char*)&self->w34;
    fn_803B7D50(q);
    fn_803B7DD8(q + 4);
    self->b3c = 0xff;
    self->b3d = 0;
    self->b3e = 0;
    self->b3f = 0;
    self->b40.top = 1;
    return self;
}

// 0x803D9ECC: deleting destructor
// NONMATCHING: 98.5% two extra branch copies in the p-branch (the source null checks) not reproduced
extern "C" WIDG_D690* fn_803D9ECC(WIDG_D690* self, short del) {
    if (self) {
        self->vt = lbl_8049B6C8;
        void* p = self->f30;
        if (p) {
            if (p) {
                fn_803DD418(p, 0);
                if (p) lbl_8054DA1C(p);
            }
        }
        self->f30 = 0;
        char* q = (char*)&self->w34;
        if (q) {
            if (q + 4) fn_803B7D5C(q + 4);
            if (q) {
                if (q) fn_803B7CD4(q);
            }
        }
        fn_803D8914(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80544278, self)) fn_80400E64(lbl_80544278, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803D9FE8: forwards to the object's slot 36 (tail call)
extern "C" long fn_803D9FE8(void* a, VI* b) { return b->s36(a); }

// 0x803DA004: empty function
extern "C" void fn_803DA004() {}

// 0x803DA008: same as fn_803D9FE8
extern "C" long fn_803DA008(void* a, VI* b) { return b->s36(a); }

// 0x803DA024: query over slots 17, 20, 26, 23
// NONMATCHING: 99.9% register/branch detail of the final conditional
extern "C" long fn_803DA024(WIDG_D690* self) {
    VI* v = (VI*)self;
    if (!v->s17()) return 2;
    unsigned char b14 = 0xff;
    if (v->s20(&b14)) return 1;
    unsigned char b10 = 0xff;
    if (v->s26(&b10)) {
        unsigned char bc = 0xff;
        return 4 + (v->s23(&bc) != 0);
    }
    unsigned char b8 = 0xff;
    return v->s23(&b8) != 0 ? 3 : 0;
}

// 0x803DA124: reads a flag byte, compares the helper result with self
extern "C" long fn_803DA124(WIDG_D690* self, unsigned char* p) {
    unsigned char b = *p;
    void* o = ((VI*)self)->s8();
    return fn_803D4C30(o, &b) == self;
}

// 0x803DA178: flag-dependent dispatch to fn_803D4BE4
// NONMATCHING: 99.9% register allocation of the byte temporaries
extern "C" void fn_803DA178(WIDG_D690* self, unsigned char* p, long flag) {
    VI* v = (VI*)self;
    if (flag) {
        unsigned char b = *p;
        fn_803D4BE4(v->s8(), &b, self, 1);
    } else {
        unsigned char c = *p;
        if (v->s15(&c)) {
            unsigned char b = *p;
            fn_803D4BE4(v->s8(), &b, 0, 1);
        }
    }
}

// 0x803DA230: returns the top flag bit of 0x40
extern "C" long fn_803DA230(WIDG_D690* self) { return self->b40.top; }

// 0x803DA23C: slot-8 object plus fn_803D62A4
extern "C" void fn_803DA23C(WIDG_D690* self, void* p) {
    void* o = ((VI*)self)->s8();
    fn_803D62A4(o, self, p);
}

// 0x803DA28C: sets the top flag bit and forwards to the sub-object's slot 37
// NONMATCHING: 92.5% the bit store is taken from the argument without the clrlwi the original does not emit
extern "C" void fn_803DA28C(WIDG_D690* self, unsigned long v) {
    if (self->b40.top == v) return;
    self->b40.top = v;
    VI* sub = (VI*)self->f14;
    sub->s37(self);
}

// 0x803DA2C4: flag byte 0x3D through fn_803DC940
extern "C" void fn_803DA2C4(WIDG_D690* self, unsigned char* p) {
    unsigned char b = *p;
    fn_803DC940(self, &self->b3d, &b);
}

// 0x803DA2F4: flag byte 0x3D through fn_803DC980
extern "C" void fn_803DA2F4(WIDG_D690* self, unsigned char* p, long v) {
    unsigned char b = *p;
    fn_803DC980(self, &self->b3d, &b, v);
}

// 0x803DA328: number of set bits of 0x3D
// NONMATCHING: 97.5% the count variable takes the other register (declaration order)
extern "C" long fn_803DA328(WIDG_D690* self) {
    long n = 0;
    unsigned long i;
    for (i = 0; i < 8; i++) {
        if (self->b3d & (1 << i)) n++;
    }
    return n;
}

// 0x803DA3FC: flag byte 0x3E through fn_803DC940
extern "C" void fn_803DA3FC(WIDG_D690* self, unsigned char* p) {
    unsigned char b = *p;
    fn_803DC940(self, &self->b3e, &b);
}

// 0x803DA42C: flag byte 0x3E through fn_803DC980
extern "C" void fn_803DA42C(WIDG_D690* self, unsigned char* p, long v) {
    unsigned char b = *p;
    fn_803DC980(self, &self->b3e, &b, v);
}

// 0x803DA460: number of set bits of 0x3E
// NONMATCHING: 97.5% the count variable takes the other register (declaration order)
extern "C" long fn_803DA460(WIDG_D690* self) {
    long n = 0;
    unsigned long i;
    for (i = 0; i < 8; i++) {
        if (self->b3e & (1 << i)) n++;
    }
    return n;
}

// 0x803DA534: flag byte 0x3F through fn_803DC940
extern "C" void fn_803DA534(WIDG_D690* self, unsigned char* p) {
    unsigned char b = *p;
    fn_803DC940(self, &self->b3f, &b);
}

// 0x803DA564: flag byte 0x3F through fn_803DC980
extern "C" void fn_803DA564(WIDG_D690* self, unsigned char* p, long v) {
    unsigned char b = *p;
    fn_803DC980(self, &self->b3f, &b, v);
}

// 0x803DA598: number of set bits of 0x3F
// NONMATCHING: 97.5% the count variable takes the other register (declaration order)
extern "C" long fn_803DA598(WIDG_D690* self) {
    long n = 0;
    unsigned long i;
    for (i = 0; i < 8; i++) {
        if (self->b3f & (1 << i)) n++;
    }
    return n;
}
