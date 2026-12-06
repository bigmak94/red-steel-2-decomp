// Magma widget packet D0651 (0x803BC62C-0x803BF174), speed mode (default "magma" profile, no include).
// Widget field access: W_* macros read a field at a byte offset of the widget object (real offsets).
#define W_L(p, o)  (*(long*)((char*)(p) + (o)))
#define W_S(p, o)  (*(short*)((char*)(p) + (o)))
#define W_UC(p, o) (*(unsigned char*)((char*)(p) + (o)))
#define W_F(p, o)  (*(float*)((char*)(p) + (o)))
#define W_P(p, o)  (*(void**)((char*)(p) + (o)))

// Virtual view: slot k is the word at byte offset 8 + 4k (two CodeWarrior vtable header words).
struct VSlots {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(void*);
    virtual void s10(); virtual void s11(); virtual void* s12(void*);
};

extern "C" {
void fn_803C7B8C(void*);                          // widget base constructor
void fn_803C811C(void*, void*);                   // widget base copy
void fn_803A8E98(void*);                          // sub-object constructor (Widget class)
void fn_803A1D40(void*);                          // zeroes 12 bytes
void fn_803C1C98(void*, long);
void fn_803C0228(void*, long);
void fn_803C0450(void*, long);
void fn_803C0678(void*, long);
void fn_803C07A4(void*, long);
void fn_803BCE34(void*, float);
void fn_803BD0E8(void*, long);
float fn_803BEDB8(void*, void*);
long fn_803BFDF0(void*, void*);
void fn_803BF188(void*, void*);
long fn_803BFA84(void*, void*);
long fn_803C1C78(void*, unsigned char*);
void fn_803C7FF8();
void fn_803C8010();
void fn_803A00FC(void**, long, void*);
long fn_803C0920(void*, long, void*);
void fn_803C7FE8();
long fn_803D5B9C(void**, void*);
void fn_803C9874(long, long, long);
void fn_803E3CE0(void*);
void fn_803E3DBC(void*);
void fn_803BF1BC(void*);
void fn_803C8020(void*);
}

// Virtual view with slots 0..25 (slot k = offset 8 + 4k)
struct VBig {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual long s17();
    virtual void s18();
    virtual void s19(void*, long);
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual long s23(void*);
    virtual void s24();
    virtual void s25(void*, long);
};

extern "C" {
void fn_803C8000(void*);
void fn_803BEC18(void*, void*, unsigned char*, long);
void fn_803BECD0(void*, void*, unsigned char*, long, long);
long fn_803C1C78(void*, unsigned char*);
void fn_803C1C88(void*, unsigned char*, long);
void fn_803C01D4(void*, long);
}
extern char lbl_80499FA0[], lbl_8049A060[];
extern void* lbl_8054EB28;
extern void* lbl_8054EB38;
extern void (*lbl_8054DA1C)(void*);
extern float lbl_805510A0;
extern double lbl_80551098;

// 0x803BC62C: widget constructor (primary base at +0, second base at +0x14, four sub-objects, flags)
// NONMATCHING: 78.6% sub-object addresses recomputed in place (CSE keeps them in registers), prologue saves 4 regs
extern "C" void* fn_803BC62C(void* self) {
    fn_803C7B8C(self);
    W_P(self, 0x00) = lbl_80499FA0;
    W_P(self, 0x14) = lbl_8049A060;
    W_L(self, 0x24) = 0;
    W_L(self, 0x28) = -1;
    W_UC(self, 0x2C) = 1;
    W_L(self, 0x30) = 0;
    W_L(self, 0x34) = -1;
    W_UC(self, 0x38) = 1;
    W_L(self, 0x3C) = 0;
    W_L(self, 0x40) = -1;
    W_UC(self, 0x44) = 1;
    W_L(self, 0x48) = 0;
    W_L(self, 0x4C) = -1;
    W_UC(self, 0x50) = 1;
    fn_803A8E98((char*)self + 0x54);
    fn_803A8E98((char*)self + 0x70);
    fn_803A8E98((char*)self + 0x8C);
    fn_803A8E98((char*)self + 0xA8);
    fn_803A1D40((char*)self + 0xC4);
    W_L(self, 0xD0) = 0;
    W_L(self, 0xD4) = 10;
    W_F(self, 0xD8) = lbl_805510A0;
    W_L(self, 0xDC) = 0;
    W_UC(self, 0xE0) = 0xFF;
    W_UC(self, 0xE1) = 0xFF;
    W_S(self, 0x108) = 0;
    W_S(self, 0x10A) = 0;
    W_L(self, 0x10C) = 0;
    W_S(self, 0x110) = 0;
    W_S(self, 0x112) = 0;
    W_S(self, 0x114) = 0;
    W_S(self, 0x116) = 0;
    W_S(self, 0x118) = 0;
    W_S(self, 0x11A) = 0;
    W_S(self, 0x11C) = 0;
    W_S(self, 0x11E) = 0;
    W_S(self, 0x120) = 0;
    W_S(self, 0x122) = 0;
    W_S(self, 0x124) = 0;
    W_S(self, 0x126) = 0;
    W_S(self, 0x128) = 0;
    W_S(self, 0x12A) = 0;
    W_S(self, 0x12C) = 0;
    W_S(self, 0x12E) = 0;
    W_UC(self, 0x130) = (unsigned char)((W_UC(self, 0x130) & 0x7F) | 0x40 | 0x20 | 0x10);
    W_L(self, 0x18) = 0;
    W_UC(self, 0x1C) = (unsigned char)(W_UC(self, 0x1C) & 0x7F);
    W_L(self, 0x20) = 0;
    fn_803C1C98((char*)self + 0xE4, 0);
    W_UC(self, 0xE1) = 8;
    W_UC(self, 0xE0) = 8;
    ((VSlots*)((char*)self + 0x54))->s9(self);
    ((VSlots*)((char*)self + 0x70))->s9(self);
    ((VSlots*)((char*)self + 0x8C))->s9(self);
    ((VSlots*)((char*)self + 0xA8))->s9(self);
    return self;
}

// 0x803BC808: scalar deleting part (no base destructor): calls the delete hook when del > 0
extern "C" void* fn_803BC808(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803BCA4C: copy assignment (base copy, then the copied fields)
// NONMATCHING: 86.1% bit copy of flag 0x80 emitted as rlwimi in the original, not as and/or
extern "C" void fn_803BCA4C(void* self, void* src) {
    fn_803C811C(self, src);
    W_L(self, 0x20) = W_L(src, 0x20);
    W_L(self, 0x18) = W_L(src, 0x18);
    unsigned long sbit = W_UC(src, 0x1C);
    unsigned long dbits = W_UC(self, 0x1C);
    dbits = (dbits & ~0x80) | (((sbit >> 7) & 1) << 7);
    W_UC(self, 0x1C) = (unsigned char)dbits;
    W_L(self, 0xD0) = W_L(src, 0xD0);
    W_L(self, 0xD4) = W_L(src, 0xD4);
    W_F(self, 0xD8) = W_F(src, 0xD8);
    W_L(self, 0x10C) = W_L(src, 0x10C);
}

// 0x803BCAC8: thunk, calls virtual slot 12 of the second argument with the first
extern "C" void* fn_803BCAC8(void* a, void* b) { return ((VSlots*)b)->s12(a); }

// 0x803BCAE4: empty virtual body
extern "C" void fn_803BCAE4() {}

// 0x803BCAE8: thunk, same as fn_803BCAC8
extern "C" void* fn_803BCAE8(void* a, void* b) { return ((VSlots*)b)->s12(a); }

// 0x803BCB04: range/value setter: keeps the value inside [lo, hi] (two bounds at +0xD0/+0xD4), updates the state
// NONMATCHING: 85.9% clamp/state logic reconstructed from the asm; float compare layout differs
extern "C" void fn_803BCB04(void* self, long lo, long hi) {
    unsigned char mode = W_UC(self, 0x1C) & 0x80;
    long x = (long)(W_F(self, 0xD8) + *(float*)((char*)&lbl_805510A0 + 4));
    long r31;
    long r30;
    if (mode) r31 = x < W_L(self, 0xD4);
    else r31 = W_F(self, 0xD8) < (float)W_L(self, 0xD4);
    if (mode) r30 = x < W_L(self, 0xD0);
    else r30 = W_F(self, 0xD8) > (float)W_L(self, 0xD0);
    W_L(self, 0xD0) = lo;
    W_L(self, 0xD4) = hi;
    unsigned long d = hi - lo;
    W_UC(self, 0x130) = (unsigned char)((W_UC(self, 0x130) & ~0x40) | ((((-d) & ~d) >> 31) << 6));
    if (W_F(self, 0xD8) > (float)hi) fn_803BD0E8(self, hi);
    else if (W_F(self, 0xD8) < (float)lo) fn_803BD0E8(self, lo);
    long cur;
    if (W_UC(self, 0x1C) & 0x80) cur = (long)(W_F(self, 0xD8) + *(float*)((char*)&lbl_805510A0 + 4)) < W_L(self, 0xD4);
    else cur = W_F(self, 0xD8) < (float)W_L(self, 0xD4);
    if (!(cur && r31)) {
        long st = W_L(self, 0x10C);
        if ((st == 1 && W_L(self, 0x18) == 0) || (st == 0 && W_L(self, 0x18) == 1)) fn_803C0228(self, 1);
        else fn_803C0450(self, 1);
    }
    long cur2;
    if (W_UC(self, 0x1C) & 0x80) cur2 = (long)(W_F(self, 0xD8) + *(float*)((char*)&lbl_805510A0 + 4)) < W_L(self, 0xD0);
    else cur2 = W_F(self, 0xD8) > (float)W_L(self, 0xD0);
    if (!(cur2 && r30)) {
        long st = W_L(self, 0x10C);
        if ((st == 1 && W_L(self, 0x18) == 0) || (st == 0 && W_L(self, 0x18) == 1)) fn_803C0450(self, 1);
        else fn_803C0228(self, 1);
    }
    fn_803C0678(self, 1);
}

// 0x803BCE34: value setter (returns early when unchanged), updates the state flags
// NONMATCHING: 87.2% setter logic reconstructed from the asm; float compare layout differs
extern "C" void fn_803BCE34(void* self, float v) {
    if (W_F(self, 0xD8) == v) return;
    unsigned char mode = W_UC(self, 0x1C) & 0x80;
    long r6;
    long r31;
    if (mode) r6 = (long)(W_F(self, 0xD8) + *(float*)((char*)&lbl_805510A0 + 4)) < W_L(self, 0xD4);
    else r6 = W_F(self, 0xD8) < (float)W_L(self, 0xD4);
    if (mode) r31 = (long)(W_F(self, 0xD8) + *(float*)((char*)&lbl_805510A0 + 4)) < W_L(self, 0xD0);
    else r31 = W_F(self, 0xD8) > (float)W_L(self, 0xD0);
    W_F(self, 0xD8) = v;
    long cur;
    if (W_UC(self, 0x1C) & 0x80) cur = (long)(v + *(float*)((char*)&lbl_805510A0 + 4)) < W_L(self, 0xD4);
    else cur = v < (float)W_L(self, 0xD4);
    if (!(cur && r6)) {
        long st = W_L(self, 0x10C);
        if ((st == 1 && W_L(self, 0x18) == 0) || (st == 0 && W_L(self, 0x18) == 1)) fn_803C0228(self, 1);
        else fn_803C0450(self, 1);
    }
    long cur2;
    if (W_UC(self, 0x1C) & 0x80) cur2 = (long)(v + *(float*)((char*)&lbl_805510A0 + 4)) < W_L(self, 0xD0);
    else cur2 = v > (float)W_L(self, 0xD0);
    if (!(cur2 && r31)) {
        long st = W_L(self, 0x10C);
        if ((st == 1 && W_L(self, 0x18) == 0) || (st == 0 && W_L(self, 0x18) == 1)) fn_803C0450(self, 1);
        else fn_803C0228(self, 1);
    }
}

// 0x803BD0E8: integer setter (converts to float)
extern "C" void fn_803BD0E8(void* self, long v) { fn_803BCE34(self, (float)v); }

// 0x803BEA44: fn_803C8020(self); fn_803BEC18(self, a, &b->byte8, 0); returns 1
extern "C" long fn_803BEA44(void* self, void* a, void* b) {
    fn_803C8020(self);
    unsigned char t = W_UC(b, 8);
    fn_803BEC18(self, a, &t, 0);
    return 1;
}

// 0x803BEAA8: resets the four sub-states to 0
extern "C" void fn_803BEAA8(void* self) {
    fn_803C07A4(self, 0);
    fn_803C0228(self, 0);
    fn_803C0450(self, 0);
    fn_803C0678(self, 0);
}

// 0x803BEAFC: refreshes the 0x80/0x40 flags of the widget from the other object and dispatches state changes
// NONMATCHING: 77.2% flag re-check order and vcall argument layout differ
extern "C" void fn_803BEAFC(void* self, void* other) {
    unsigned long old80 = (W_UC(self, 0x130) >> 7) & 1;
    unsigned long old40 = (W_UC(self, 0x130) >> 6) & 1;
    long r28 = 0;
    unsigned char tmp = 0xFF;
    long r3 = ((VBig*)other)->s23(&tmp);
    W_UC(self, 0x130) = (unsigned char)((W_UC(self, 0x130) & ~0x80) | ((r3 & 1) << 7));
    long r31 = 0;
    if (((VBig*)other)->s17() != 0) {
        if (W_L(self, 0xD4) - W_L(self, 0xD0) > 0) r31 = 1;
    }
    W_UC(self, 0x130) = (unsigned char)((W_UC(self, 0x130) & ~0x40) | (r31 << 6));
    if (((W_UC(self, 0x130) >> 7) & 1) != old80) {
        fn_803C0678(self, 1);
        r28 = 1;
    }
    if (((W_UC(self, 0x130) >> 6) & 1) != old40) {
        fn_803C07A4(self, 1);
        fn_803C0228(self, 1);
        fn_803C0450(self, 1);
        if (r28 == 0) fn_803C0678(self, 1);
    }
}

// 0x803BEC18: stores the byte value at p into the value table at +0xE4 and notifies the other object
// NONMATCHING: 87.5% stack temporaries and vcall argument order differ slightly
extern "C" void fn_803BEC18(void* self, void* a, unsigned char* p, long q) {
    unsigned char t1 = *p;
    long r31 = fn_803C1C78((char*)self + 0xE4, &t1);
    unsigned char t2 = *p;
    fn_803C1C88((char*)self + 0xE4, &t2, q);
    if (q != r31) {
        fn_803C01D4(self, r31);
        fn_803C01D4(self, q);
    }
    unsigned char t3 = *p;
    ((VBig*)a)->s25(&t3, q != 0);
}

// 0x803BECD0: sets the value at +0xDC (notifies on change) and stores one of two bytes into +0xE0/+0xE1
// NONMATCHING: 80.7% select of the byte source (stack constant vs argument) lays out differently
extern "C" void fn_803BECD0(void* self, void* other, unsigned char* p, long c, long d) {
    long old = W_L(self, 0xDC);
    W_L(self, 0xDC) = c;
    if (c != old) {
        fn_803C01D4(self, old);
        fn_803C01D4(self, W_L(self, 0xDC));
    }
    if (d == 1) {
        unsigned char t = 8;
        unsigned char* src = (c == 0) ? &t : p;
        W_UC(self, 0xE1) = *src;
    } else if (d == 0) {
        unsigned char t = 8;
        unsigned char* src = (c == 0) ? &t : p;
        W_UC(self, 0xE0) = *src;
    }
    unsigned char t4 = *p;
    ((VBig*)other)->s19(&t4, c != 0);
}

// 0x803BE788: checks the flag word at b and updates the widget's pending state; returns 1 when the change applies
// NONMATCHING: 85.8% branch layout of the state test differs
extern "C" long fn_803BE788(void* self, void* a, void* b, void* c) {
    fn_803C8000(self);
    if ((W_L(b, 0) & 1) == 0) return 0;
    long r27 = 0;
    long r26 = 0;
    long r25 = 0;
    if ((W_UC(c, 0x12) & 0x80) == 0) {
        unsigned char tb = W_UC(b, 8);
        long v = fn_803C1C78((char*)self + 0xE4, &tb);
        if (W_L(self, 0xDC) == v) r25 = 1;
    }
    if (r25 && W_L(self, 0xDC) != 0) r26 = 1;
    if (r26 && W_UC(self, 0xE0) == W_UC(b, 8)) r27 = 1;
    if (r27) W_UC(c, 0x12) = (unsigned char)(W_UC(c, 0x12) | 0x08);
    unsigned char t = W_UC(b, 8);
    fn_803BECD0(self, a, &t, 0, 0);
    W_S(self, 0x10A) = 0;
    W_S(self, 0x108) = 0;
    return 1;
}

struct VZero { virtual void s0(long); };
struct VMisc {
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4();
    virtual void m5(); virtual void m6(); virtual long m7(void*, long, long, long); virtual void m8();
    virtual void m9(); virtual void m10(); virtual void m11(); virtual void m12(); virtual void m13();
    virtual void m14(); virtual void m15(); virtual void m16(); virtual void m17(); virtual void m18();
    virtual void m19(); virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23();
    virtual void m24(); virtual void m25(); virtual void m26(); virtual void m27(); virtual void m28();
    virtual void m29(); virtual void m30(); virtual void m31(); virtual void m32();
};
extern "C" {
void fn_803A0DE0(void*, long);
void fn_803A969C(void*, long);
void fn_803C7BBC(void*, long);
long fn_80400FC8(void*, void*);
void fn_80400E64(void*, void*);
long fn_803C0920(void*, long, void*);
void fn_803C7FF0();
}
extern char lbl_80498CC8[], lbl_80541580[];

// 0x803BC858: scalar deleting destructor of the widget (sub-objects first, base, then the delete hook)
// NONMATCHING: 96.8% sub-object cleanup order; redundant null tests folded
extern "C" void* fn_803BC858(void* self, short del) {
    if (self) {
        if ((char*)self + 0xC4) fn_803A0DE0((char*)self + 0xC4, 0);
        char* s;
        s = (char*)self + 0xA8;
        if (s) {
            W_P(self, 0xA8) = lbl_80498CC8;
            if (W_P(s, 0x14)) ((VZero*)W_P(s, 0x14))->s0(1);
            W_P(s, 0x14) = 0;
            fn_803A969C(s, 0);
        }
        s = (char*)self + 0x8C;
        if (s) {
            W_P(self, 0x8C) = lbl_80498CC8;
            if (W_P(s, 0x14)) ((VZero*)W_P(s, 0x14))->s0(1);
            W_P(s, 0x14) = 0;
            fn_803A969C(s, 0);
        }
        s = (char*)self + 0x70;
        if (s) {
            W_P(self, 0x70) = lbl_80498CC8;
            if (W_P(s, 0x14)) ((VZero*)W_P(s, 0x14))->s0(1);
            W_P(s, 0x14) = 0;
            fn_803A969C(s, 0);
        }
        s = (char*)self + 0x54;
        if (s) {
            W_P(self, 0x54) = lbl_80498CC8;
            if (W_P(s, 0x14)) ((VZero*)W_P(s, 0x14))->s0(1);
            W_P(s, 0x14) = 0;
            fn_803A969C(s, 0);
        }
        fn_803C7BBC(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80541580, self) != 0) fn_80400E64(lbl_80541580, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803BE268: checks two state bits of the object at a2 and forwards to the virtual at a1
// NONMATCHING: 86.9% branch layout of the two state tests differs
extern "C" long fn_803BE268(void* self, void* a1, void* a2, void* a3) {
    fn_803C7FF0();
    long r31 = fn_803C0920(self, 6, a2);
    long r3 = fn_803C0920(self, 7, a2);
    if (r31 != 0 || r3 != 0) {
        W_UC(a3, 0x12) = (unsigned char)((W_UC(a3, 0x12) & ~0x40) | 0x10);
        unsigned char t = W_UC(a2, 6);
        fn_803BECD0(self, a1, &t, 0, 1);
        if (((W_UC(a3, 0x12) >> 7) & 1) == 0) {
            if (r31 != 0) ((VMisc*)a1)->m31();
            else ((VMisc*)a1)->m32();
        }
        return 1;
    }
    return 0;
}

// 0x803BD6F8: ORs the results of up to four sub-object visits (vslot 7), returns 0/1
// NONMATCHING: 90.4% or-chain of the four sub-object visits laid out differently
extern "C" long fn_803BD6F8(void* self, long a1, long a2, long a3) {
    long r31 = 1;
    if (W_P(self, 0x5C) != 0) {
        r31 = (((VMisc*)W_P(self, 0x58))->m7(self, a1, a2, a3) | 1) != 0;
    }
    if (W_P(self, 0xB0) != 0) {
        r31 = (r31 | ((VMisc*)W_P(self, 0xAC))->m7((char*)self + 0x48, a1, a2, a3)) != 0;
    }
    if (W_P(self, 0x94) != 0) {
        r31 = (r31 | ((VMisc*)W_P(self, 0x90))->m7((char*)self + 0x3C, a1, a2, a3)) != 0;
    }
    if (W_P(self, 0x78) != 0) {
        r31 = (r31 | ((VMisc*)W_P(self, 0x74))->m7((char*)self + 0x30, a1, a2, a3)) != 0;
    }
    return r31;
}

struct VPt2 {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(short*);
    virtual void s19(); virtual void s20();
    virtual void s21(short*, long);
};

// 0x803BEDB8: maps the pointer position (pt, two shorts) to a value between +0xD0 and +0xD4 (mode 0x10C selects the axis)
// NONMATCHING: 87.7% position mapping; argument register for the first vcall differs
extern "C" float fn_803BEDB8(void* self, void* pt) {
    VPt2* sub = (VPt2*)W_P(self, 8);
    long d0 = W_L(self, 0xD0);
    long len = W_L(self, 0xD4) - d0;
    short p[2];
    short q[2];
    p[0] = W_S(pt, 0);
    p[1] = W_S(pt, 2);
    sub->s21(p, d0);
    q[0] = 0;
    q[1] = 0;
    sub->s18(q);
    p[0] = (short)(p[0] + q[0]);
    p[1] = (short)(p[1] + q[1]);
    if (W_L(self, 0x10C) == 0) {
        short t = (short)(W_S(self, 0x122) - W_S(self, 0x120));
        long half = W_L(self, 0x20) + (((unsigned long)(long)t >> 31) + t >> 1);
        short r7 = W_S(self, 0x128);
        if (p[0] < (long)(r7 + half)) {
            return W_L(self, 0x18) == 0 ? (float)d0 : (float)W_L(self, 0xD4);
        }
        short r5 = W_S(self, 0x12A);
        if (p[0] > (long)(r5 - half)) {
            return W_L(self, 0x18) == 0 ? (float)W_L(self, 0xD4) : (float)d0;
        }
        float f1 = ((float)((p[0] - r7) - half) * (float)len) / (float)((short)(r5 - r7) - (half * 2));
        if (W_L(self, 0x18) == 1) return (float)d0 + ((float)len - f1);
        return f1 + (float)d0;
    }
    short t2 = (short)(W_S(self, 0x126) - W_S(self, 0x124));
    long half2 = W_L(self, 0x20) + (((unsigned long)(long)t2 >> 31) + t2 >> 1);
    short r7b = W_S(self, 0x12C);
    if (p[1] < (long)(r7b + half2)) {
        return W_L(self, 0x18) == 0 ? (float)W_L(self, 0xD4) : (float)d0;
    }
    short r6 = W_S(self, 0x12E);
    if (p[1] > (long)(r6 - half2)) {
        return W_L(self, 0x18) == 0 ? (float)d0 : (float)W_L(self, 0xD4);
    }
    float f2 = ((float)((p[1] - r7b) - half2) * (float)len) / (float)((short)(r6 - r7b) - (half2 * 2));
    if (W_L(self, 0x18) == 0) return (float)d0 + ((float)len - f2);
    return f2 + (float)d0;
}

// 0x803BE89C: checks the pointer/shape event at a2 against the widget state and forwards it (sets 0x12 bit 4 on change)
// NONMATCHING: 50.7% event record layout on the stack (fields at +0x14..+0x44) not reproduced; logic from asm
extern "C" long fn_803BE89C(void* self, void** arg1, void* arg2, void* arg3) {
    fn_803C8010();
    long var = fn_803BFDF0(self, (char*)arg2 + 4);
    if (W_UC(self, 0xE0) == W_UC(arg2, 8)) {
        long c = W_L(self, 0xDC);
        if (var != c) var = 0;
        if (c == 3) {
            float before = *(float*)((char*)&lbl_805510A0 + 4) + W_F(self, 0xD8);
            long r25 = (long)before;
            long dx = (long)(short)(W_S(arg2, 4) - W_S(self, 0x108));
            fn_803BF188(self, &dx);
            float after = *(float*)((char*)&lbl_805510A0 + 4) + W_F(self, 0xD8);
            if (r25 != (long)after) {
                unsigned long ev[13];
                for (int i = 0; i < 13; i++) ev[i] = 0;
                ev[5] = (unsigned long)-1;
                ev[3] = 0xFF;
                ev[1] = W_L(arg2, 0);
                ev[2] = (unsigned long)W_S(arg2, 4);
                ev[3] = W_UC(arg2, 8);
                ev[4] = W_L(arg2, 0xC);
                fn_803A00FC(arg1, 0xF, ev);
                ((VMisc*)*arg1)->m31();
                W_UC(arg3, 0x12) = (unsigned char)(W_UC(arg3, 0x12) | 4);
            }
        }
    }
    unsigned char t = W_UC(arg2, 8);
    fn_803BEC18(self, arg1, &t, var);
    return 1;
}

// 0x803BE368: switch on the state of the value table entry, then forwards the event like fn_803BE89C
// NONMATCHING: 62.9% switch over the table state (jump table) and event record layout differ
extern "C" long fn_803BE368(void* self, void** arg1, void* arg2, void* arg3) {
    fn_803C7FF8();
    if ((W_L(arg2, 0) & 1) == 0) return 0;
    if (W_UC(self, 0xE0) < 8) return 1;
    unsigned char spC = W_UC(arg2, 8);
    long r3 = fn_803C1C78((char*)self + 0xE4, &spC);
    long var30 = r3;
    long r31 = (long)(*(float*)((char*)&lbl_805510A0 + 4) + W_F(self, 0xD8));
    float c4 = *(float*)((char*)&lbl_805510A0 + 4);
    float c8 = *(float*)((char*)&lbl_805510A0 + 8);
    switch (r3) {
    case 1:
        if ((W_L(self, 0x10C) == 1 && W_L(self, 0x18) == 0) || (W_L(self, 0x10C) == 0 && W_L(self, 0x18) == 1)) {
            float v = c8 + W_F(self, 0xD8);
            if (!(v < (float)W_L(self, 0xD4))) v = (float)W_L(self, 0xD4);
            fn_803BCE34(self, v);
        } else {
            float v = W_F(self, 0xD8) - c8;
            if (!(v > (float)W_L(self, 0xD0))) v = (float)W_L(self, 0xD0);
            fn_803BCE34(self, v);
        }
        break;
    case 2:
        if ((W_L(self, 0x10C) == 1 && W_L(self, 0x18) == 0) || (W_L(self, 0x10C) == 0 && W_L(self, 0x18) == 1)) {
            float v = W_F(self, 0xD8) - c8;
            if (!(v > (float)W_L(self, 0xD0))) v = (float)W_L(self, 0xD0);
            fn_803BCE34(self, v);
        } else {
            float v = c8 + W_F(self, 0xD8);
            if (!(v < (float)W_L(self, 0xD4))) v = (float)W_L(self, 0xD4);
            fn_803BCE34(self, v);
        }
        break;
    case 3: {
        long v = fn_803BFA84(self, (char*)arg2 + 4);
        W_S(self, 0x108) = (short)v;
        W_S(self, 0x10A) = 0;
        break;
    }
    case 4:
        if ((W_UC(self, 0x130) >> 4) & 1) {
            fn_803BF188(self, (char*)arg2 + 4);
            var30 = 3;
        } else {
            float f2 = W_F(self, 0xD8);
            if (fn_803BEDB8(self, (char*)arg2 + 4) < f2) {
                float v = f2 - c8;
                if (!(v > (float)W_L(self, 0xD0))) v = (float)W_L(self, 0xD0);
                fn_803BCE34(self, v);
            } else {
                float v = c8 + f2;
                if (!(v < (float)W_L(self, 0xD4))) v = (float)W_L(self, 0xD4);
                fn_803BCE34(self, v);
            }
        }
        break;
    }
    if (r31 != (long)(*(float*)((char*)&lbl_805510A0 + 4) + W_F(self, 0xD8))) {
        unsigned long ev[13];
        for (int i = 0; i < 13; i++) ev[i] = 0;
        ev[5] = (unsigned long)-1;
        ev[3] = 0xFF;
        ev[1] = W_L(arg2, 0);
        ev[2] = (unsigned long)W_S(arg2, 4);
        ev[3] = W_UC(arg2, 8);
        ev[4] = W_L(arg2, 0xC);
        fn_803A00FC(arg1, 0xF, ev);
        ((VMisc*)*arg1)->m31();
        W_UC(arg3, 0x12) = (unsigned char)(W_UC(arg3, 0x12) | 4);
    }
    unsigned char t = W_UC(arg2, 8);
    fn_803BECD0(self, arg1, &t, var30, 0);
    return 1;
}

struct VGX {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(void*);
    virtual void s5(float, float, float); virtual void s6(void*, float, float, float);
    virtual void s7(float, float, float, float); virtual void s8(); virtual void s9();
};

// NONMATCHING (see notes): BD124 is a GX draw routine (matrix push, sprite quad, colour fade); the matrix argument order
// and the colour-channel stack values (unkspA/B/9, uninitialised in the draft) are not reproduced
// 0x803BD124: draws the sub-widgets (four sprites at +0x54/+0x70/+0x8C/+0xA8 when present) with the current colour
// NONMATCHING: 76.4% GX draw routine: matrix argument order and colour stack values (uninitialised in the draft) approximated
extern "C" void fn_803BD124(void* self) {
    long var4 = 0;
    unsigned char b10 = W_UC(W_P(self, 8), 0x10);
    if (b10 == 0 && W_L(lbl_8054EB28, 0x18C) == 0) var4 = 1;
    if (var4 == 0) {
        fn_803BF1BC(self);
        if ((W_UC(self, 0x130) >> 5) & 1) {
            fn_803C0228(self, 1);
            fn_803C0450(self, 1);
            W_UC(self, 0x130) = (unsigned char)(W_UC(self, 0x130) & ~0x20);
        }
        char* sub = (char*)W_P(self, 8);
        VGX* g = (VGX*)lbl_8054EB38;
        g->s3();
        g->s5(W_S(sub, 0x24), W_S(sub, 0x26), *(float*)((char*)&lbl_805510A0 + 0));
        float f18 = W_F(sub, 0x18);
        if (f18 > *(float*)((char*)&lbl_805510A0 + 0xC) || f18 < -*(float*)((char*)&lbl_805510A0 + 0xC)) {
            g->s7(W_S(sub, 0x1C), W_S(sub, 0x1E), *(float*)((char*)&lbl_805510A0 + 0), f18);
        }
        float f3 = W_F(sub, 0x2C);
        float hi = *(float*)((char*)&lbl_805510A0 + 8) + *(float*)((char*)&lbl_805510A0 + 0xC);
        float lo = *(float*)((char*)&lbl_805510A0 + 8) - *(float*)((char*)&lbl_805510A0 + 0xC);
        if (f3 > hi || f3 < lo || W_F(sub, 0x30) > hi || W_F(sub, 0x30) < lo) {
            g->s6((void*)((char*)&lbl_805510A0), W_F(sub, 0x2C), W_F(sub, 0x30), *(float*)((char*)&lbl_805510A0 + 8));
        }
        W_UC(lbl_8054EB28, 0xA4) = (unsigned char)(W_UC(lbl_8054EB28, 0xA4) + 1);
        unsigned char t = W_UC(lbl_8054EB28, 0xA4);
        W_L((char*)lbl_8054EB28 + t * 4, 0xA8) = W_L((char*)lbl_8054EB28 + (t - 1) * 4, 0xA8);
        unsigned char sp8 = W_UC(W_P(self, 8), 0x10);
        char* col = (char*)lbl_8054EB28 + W_UC(lbl_8054EB28, 0xA4) * 4;
        col[0xB] = (unsigned char)((col[0xB] * 0xFF) / 255);
        col[0xA] = (unsigned char)((col[0xA] * 0xFF) / 255);
        col[0x9] = (unsigned char)((col[0x9] * 0xFF) / 255);
        col[0x8] = (unsigned char)((col[0x8] * (unsigned char)sp8) / 255);
        void* subs[4] = { W_P(self, 0x5C), W_P(self, 0x78), W_P(self, 0xB0), W_P(self, 0x94) };
        long offs[4] = { 0x24, 0x30, 0x48, 0x3C };
        long cx[4] = { 0x110, 0x118, 0x128, 0x120 };
        long cy[4] = { 0x114, 0x11C, 0x12C, 0x124 };
        (void)cx; (void)cy; (void)offs;
        if (W_P(self, 0x5C) != 0) {
            fn_803C9874(W_L(self, 0x24), 0, 0);
            short x = W_S(self, 0x110), y = W_S(self, 0x114);
            g->s3();
            g->s5((float)(x - W_S(sub, 0x24)), (float)(y - W_S(sub, 0x26)), *(float*)((char*)&lbl_805510A0 + 0));
            fn_803E3CE0(lbl_8054EB28);
            ((VBig*)W_P(self, 0x5C))->s17();
            fn_803E3DBC(lbl_8054EB28);
            g->s4(0);
        }
        if (W_P(self, 0x78) != 0) {
            fn_803C9874(W_L(self, 0x30), 0, 0);
            short x = W_S(self, 0x118), y = W_S(self, 0x11C);
            g->s3();
            g->s5((float)(x - W_S(sub, 0x24)), (float)(y - W_S(sub, 0x26)), *(float*)((char*)&lbl_805510A0 + 0));
            fn_803E3CE0(lbl_8054EB28);
            ((VBig*)W_P(self, 0x78))->s17();
            fn_803E3DBC(lbl_8054EB28);
            g->s4(0);
        }
        if (W_P(self, 0xB0) != 0) {
            fn_803C9874(W_L(self, 0x48), 0, 0);
            short x = W_S(self, 0x128), y = W_S(self, 0x12C);
            g->s3();
            g->s5((float)(x - W_S(sub, 0x24)), (float)(y - W_S(sub, 0x26)), *(float*)((char*)&lbl_805510A0 + 0));
            fn_803E3CE0(lbl_8054EB28);
            ((VBig*)W_P(self, 0xB0))->s17();
            fn_803E3DBC(lbl_8054EB28);
            g->s4(0);
        }
        if (W_P(self, 0x94) != 0 && ((W_UC(self, 0x130) >> 6) & 1)) {
            fn_803C9874(W_L(self, 0x3C), 0, 0);
            short x = W_S(self, 0x120), y = W_S(self, 0x124);
            g->s3();
            g->s5((float)(x - W_S(sub, 0x24)), (float)(y - W_S(sub, 0x26)), *(float*)((char*)&lbl_805510A0 + 0));
            fn_803E3CE0(lbl_8054EB28);
            ((VBig*)W_P(self, 0x94))->s17();
            fn_803E3DBC(lbl_8054EB28);
            g->s4(0);
        }
        W_UC(lbl_8054EB28, 0xA4) = (unsigned char)(W_UC(lbl_8054EB28, 0xA4) - 1);
        g->s4(lbl_8054EB28);
        (void)subs;
    }
}

// Slider helpers (shared by the 0x803BD83C event dispatcher): mode 0x80 of +0x1C selects the rounded/int test
static long sl_incOK(void* s) {
    if (W_UC(s, 0x1C) & 0x80) return (long)(W_F(s, 0xD8) + *(float*)((char*)&lbl_805510A0 + 4)) < W_L(s, 0xD4);
    return W_F(s, 0xD8) < (float)W_L(s, 0xD4);
}
static long sl_decOK(void* s) {
    if (W_UC(s, 0x1C) & 0x80) return W_L(s, 0xD0) < (long)(W_F(s, 0xD8) + *(float*)((char*)&lbl_805510A0 + 4));
    return W_F(s, 0xD8) > (float)W_L(s, 0xD0);
}
static void sl_incSet(void* s) {
    float v = W_F(s, 0xD8) + *(float*)((char*)&lbl_805510A0 + 8);
    if (!(v < (float)W_L(s, 0xD4))) v = (float)W_L(s, 0xD4);
    fn_803BCE34(s, v);
}
static void sl_decSet(void* s) {
    float v = W_F(s, 0xD8) - *(float*)((char*)&lbl_805510A0 + 8);
    if (!(v > (float)W_L(s, 0xD0))) v = (float)W_L(s, 0xD0);
    fn_803BCE34(s, v);
}
// one of the four step cases: first pair (c10, f18=0), second pair (c10, f18=1) with the opposite direction
static void sl_step(void* s, void* a3, long c10, int firstInc, long unkC) {
    int done = 0;
    if (W_L(s, 0x10C) == c10 && W_L(s, 0x18) == 0 && (firstInc ? sl_incOK(s) : sl_decOK(s))) {
        if (firstInc) sl_incSet(s); else sl_decSet(s);
        done = 1;
    }
    if (!done) {
        if (W_L(s, 0x10C) == c10 && W_L(s, 0x18) == 1 && (firstInc ? sl_decOK(s) : sl_incOK(s))) {
            if (firstInc) sl_decSet(s); else sl_incSet(s);
        } else {
            W_L(a3, 0xC) = unkC;
            W_UC(a3, 0x12) = (unsigned char)(W_UC(a3, 0x12) | 0x20);
        }
    }
}

// 0x803BD83C: input event dispatcher of the slider (sets the value for the matching event kind 0..7)
// NONMATCHING: 29.3% goto-based dispatch of the draft rebuilt as helpers; the original inlines the helper bodies
extern "C" long fn_803BD83C(void* self, void** arg1, void* arg2, void* arg3) {
    fn_803C7FE8();
    float c8 = *(float*)((char*)&lbl_805510A0 + 8);
    float cur = *(float*)((char*)&lbl_805510A0 + 4) + W_F(self, 0xD8);
    long temp30 = (long)cur;
    long r29 = 1;
    if (fn_803C0920(self, 0, arg2) != 0) {
        sl_step(self, arg3, 1, 1, 0);
    } else if (fn_803C0920(self, 1, arg2) != 0) {
        sl_step(self, arg3, 1, 0, 1);
    } else if (fn_803C0920(self, 2, arg2) != 0) {
        sl_step(self, arg3, 0, 0, 2);
    } else if (fn_803C0920(self, 3, arg2) != 0) {
        sl_step(self, arg3, 0, 1, 3);
    } else if (fn_803C0920(self, 4, arg2) != 0) {
        long c10 = W_L(self, 0x10C);
        if ((c10 == 1 && W_L(self, 0x18) == 0) || (c10 == 0 && W_L(self, 0x18) == 1)) fn_803BCE34(self, (float)W_L(self, 0xD4));
        else fn_803BCE34(self, (float)W_L(self, 0xD0));
    } else if (fn_803C0920(self, 5, arg2) != 0) {
        long c10 = W_L(self, 0x10C);
        if ((c10 == 1 && W_L(self, 0x18) == 0) || (c10 == 0 && W_L(self, 0x18) == 1)) fn_803BCE34(self, (float)W_L(self, 0xD0));
        else fn_803BCE34(self, (float)W_L(self, 0xD4));
    } else if (fn_803C0920(self, 6, arg2) != 0 || fn_803C0920(self, 7, arg2) != 0) {
        ((VMisc*)*arg1)->m8();
        if (fn_803D5B9C(arg1, arg2) != 0) {
            W_UC(arg3, 0x12) = (unsigned char)((W_UC(arg3, 0x12) | 0x40) | 0x10);
            unsigned char t = W_UC(arg2, 6);
            fn_803BECD0(self, arg1, &t, 3, 1);
        }
    } else {
        r29 = 0;
    }
    if (temp30 != (long)(*(float*)((char*)&lbl_805510A0 + 4) + W_F(self, 0xD8))) {
        unsigned long ev[13];
        for (int i = 0; i < 13; i++) ev[i] = 0;
        ev[5] = 0;
        ev[3] = 0xFF;
        ev[1] = W_L(arg2, 0);
        ev[2] = (unsigned long)W_S(arg2, 4);
        ev[3] = W_UC(arg2, 8);
        ev[4] = W_L(arg2, 0xC);
        void* spC = arg2;
        fn_803A00FC(arg1, 0xF, &spC);
        ((VMisc*)*arg1)->m31();
        W_UC(arg3, 0x12) = (unsigned char)(W_UC(arg3, 0x12) | 4);
    }
    (void)c8;
    return r29;
}
