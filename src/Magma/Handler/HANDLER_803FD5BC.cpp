// Magma handler functions (packet D0733, 0x803FD5BC-0x803FE584, speed mode = default "magma" profile).
// The handlers read and write records through a reader object at this+0x20 (virtual calls; slot = (offset-8)/4).

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define RD(self) ((Ifc*)FLD(void*, (self), 0x20))

// Reader interface: every slot takes one pointer (the output) except 9/10 (two arguments).
struct Ifc {
    virtual Ifc* v0(void*); virtual Ifc* v1(void*); virtual Ifc* v2(void*); virtual Ifc* v3(void*);
    virtual Ifc* v4(void*); virtual Ifc* v5(void*); virtual Ifc* v6(void*); virtual Ifc* v7(void*);
    virtual Ifc* v8(void*); virtual Ifc* v9(void*, long); virtual Ifc* v10(void*, long);
    virtual Ifc* v11(void*); virtual Ifc* v12(void*); virtual Ifc* v13(void*); virtual Ifc* v14(void*);
    virtual Ifc* v15(void*); virtual Ifc* v16(void*); virtual Ifc* v17(void*); virtual Ifc* v18(void*);
    virtual Ifc* v19(void*); virtual Ifc* v20(void*); virtual Ifc* v21(void*); virtual Ifc* v22(void*);
    virtual Ifc* v23(void*); virtual Ifc* v24(void*); virtual Ifc* v25(void*); virtual Ifc* v26(void*);
    virtual Ifc* v27(void*); virtual Ifc* v28(void*); virtual Ifc* v29(void*); virtual Ifc* v30(void*);
    virtual Ifc* v31(void*); virtual Ifc* v32(void*); virtual Ifc* v33(void*); virtual Ifc* v34(void*);
    virtual Ifc* v35(void*); virtual Ifc* v36(void*); virtual Ifc* v37(void*); virtual Ifc* v38(void*);
    virtual Ifc* v39(void*); virtual Ifc* v40(void*); virtual Ifc* v41(void*); virtual Ifc* v42(void*);
    virtual Ifc* v43(void*); virtual Ifc* v44(void*); virtual Ifc* v45(void*); virtual Ifc* v46(void*);
    virtual Ifc* v47(void*); virtual Ifc* v48(void*); virtual Ifc* v49(void*); virtual Ifc* v50(void*);
    virtual Ifc* v51(void*); virtual Ifc* v52(void*); virtual Ifc* v53(void*); virtual Ifc* v54(void*);
    virtual Ifc* v55(void*); virtual Ifc* v56(void*);
};

// Interface for the slots that are called without an output pointer (they return an object).
struct IfcQ {
    virtual void* q0(); virtual void* q1(); virtual void* q2(); virtual void* q3();
    virtual void* q4(); virtual void* q5(); virtual void* q6();
};

struct MgmString { char buf[12]; };

extern "C" {
unsigned long fn_80402018(unsigned long);
long fn_803FDEBC(unsigned char);
long fn_803FDFB0(unsigned char);
void fn_803A8FF4(void*, unsigned long);
void fn_803F9750(void*, void*);
void fn_803EC748(void*, long, void*);
char* fn_803E11DC(const char*, ...);
void* fn_8039FB8C(MgmString*, const char*);
void* fn_803FEDFC(void*, MgmString*);
void fn_8038F8CC(MgmString*, long);
void fn_803AAD70(void*, void*);
void fn_803FF4BC(void*);
void* fn_803EA0CC(void);
void fn_803E0F08(void*, void*);
void* fn_803EABA4(void*, unsigned long);
void fn_803A00A8(void*, void*);
void* fn_803CE564(void*, void*, long);
void fn_803CE884(void*, void*);
void fn_803CE754(void*, void*);
void fn_803B30B0(void*, void*);
void fn_803E13AC(void*, void*);
void fn_8039A7C4(void*, long);
void fn_803A01E0(void*, void*);
unsigned long fn_803FE57C(unsigned char);
}

extern void (*lbl_8054DA1C)(void*);               // delete hook
extern void* (*lbl_8054DA18)(unsigned long, long); // allocator
extern char lbl_8049E39C[];                       // "%d" literal lives at +1
extern float lbl_805512F0;                        // 0.0f

// 0x803FD5BC: tail call of slot 38 with the same argument
extern "C" void fn_803FD5BC(Ifc* self, void* p) { self->v38(p); }

// 0x803FD5CC: two longs from the reader into p+0x8 and p+0x10
extern "C" void fn_803FD5CC(Ifc* self, void* p) {
    long a, b;
    RD(self)->v2(&a)->v2(&b);
    FLD(long, p, 0x8) = a;
    FLD(long, p, 0x10) = b;
}

// 0x803FD630: float at p+0x18, shorts at p+0x1c / p+0x1e
// NONMATCHING: 95.2% register allocation of the short/float stores
extern "C" void fn_803FD630(Ifc* self, void* p) {
    float f;
    short s2, s1;
    self->v27(p);
    s1 = 0; s2 = 0;
    RD(self)->v7(&f);
    RD(self)->v3(&s1);
    RD(self)->v3(&s2);
    FLD(float, p, 0x18) = f;
    FLD(short, p, 0x1c) = s1;
    FLD(short, p, 0x1e) = s2;
}

// 0x803FD6D8: two shorts into p+0x24 / p+0x26
extern "C" void fn_803FD6D8(Ifc* self, void* p) {
    self->v28(p);
    RD(self)->v3((char*)p + 0x24)->v3((char*)p + 0x26);
}

// 0x803FD748: two floats into p+0x2c / p+0x30
extern "C" void fn_803FD748(Ifc* self, void* p) {
    float a, b;
    self->v29(p);
    RD(self)->v7(&a)->v7(&b);
    FLD(float, p, 0x2c) = a;
    FLD(float, p, 0x30) = b;
}

// 0x803FD7C8: four shorts at p+0x24..p+0x2a
extern "C" void fn_803FD7C8(Ifc* self, void* p) {
    self->v28(p);
    RD(self)->v3((char*)p + 0x24)->v3((char*)p + 0x26)->v3((char*)p + 0x28)->v3((char*)p + 0x2a);
}

// 0x803FD860: float at p+0x30, short at p+0x34
extern "C" void fn_803FD860(Ifc* self, void* p) {
    float f;
    short s;
    self->v31(p);
    RD(self)->v7(&f)->v3(&s);
    FLD(float, p, 0x30) = f;
    FLD(short, p, 0x34) = s;
}

// 0x803FD8E0: word at p+0x44, float p+0x40, bytes p+0x48/0x49, shorts p+0x3c/0x3e
extern "C" void fn_803FD8E0(Ifc* self, void* p) {
    unsigned long w;
    unsigned short h;
    unsigned char c9, c8;
    short s12, s10;
    self->v32(p);
    RD(self)->v2(&w);
    FLD(unsigned long, p, 0x44) = w;
    RD(self)->v4(&h)->v5(&c9)->v5(&c8)->v3(&s12)->v3(&s10);
    FLD(float, p, 0x40) = (float)h;
    FLD(unsigned char, p, 0x48) = c9;
    FLD(unsigned char, p, 0x49) = c8;
    FLD(short, p, 0x3c) = s12;
    FLD(short, p, 0x3e) = s10;
}

union FlagByte {
    unsigned char c;
    struct { unsigned char a:1, b:1, c:1, rest:5; } bits;
};

// 0x803FD9EC: word p+0x54, bytes p+0x58/0x59, four floats p+0x30..0x3c, flag bits in p+0x40, four words p+0x44..
// NONMATCHING: 95.1% flag-byte read-modify-write and pointer loop register allocation
extern "C" void fn_803FD9EC(Ifc* self, void* p) {
    long x;
    unsigned char b12, b11, b10, b9, b8;
    float f20, f1c, f18, f14;
    long t;
    char* q;
    long i;
    FlagByte fl;
    unsigned char bt;
    self->v31(p);
    RD(self)->v2(&x)->v5(&b12)->v5(&b11);
    FLD(long, p, 0x54) = x;
    FLD(unsigned char, p, 0x58) = b12;
    FLD(unsigned char, p, 0x59) = b11;
    RD(self)->v7(&f20)->v7(&f1c)->v7(&f18)->v7(&f14);
    FLD(float, p, 0x38) = f20;
    FLD(float, p, 0x3c) = f1c;
    FLD(float, p, 0x30) = f18;
    FLD(float, p, 0x34) = f14;
    RD(self)->v8(&b10)->v8(&b9)->v8(&b8);
    bt = ((signed char)b10 == 1);
    fl.c = FLD(unsigned char, p, 0x40);
    fl.bits.a = bt;
    FLD(unsigned char, p, 0x40) = fl.c;
    bt = ((signed char)b9 == 1);
    fl.bits.b = bt;
    FLD(unsigned char, p, 0x40) = fl.c;
    bt = ((signed char)b8 == 1);
    fl.bits.c = bt;
    FLD(unsigned char, p, 0x40) = fl.c;
    q = (char*)p + 0x44;
    for (i = 0; i < 4; i++) {
        RD(self)->v2(&t);
        *(long*)q = t;
        q += 4;
    }
}

// 0x803FDBD8: byte p+0x30, word p+0x34, four words p+0x38.., word p+0x48, bytes p+0x4c/0x4d
// NONMATCHING: 95.5% stack slot order of the byte locals
extern "C" void fn_803FDBD8(Ifc* self, void* p) {
    long w;
    long t;
    char* q;
    long i;
    unsigned long c;
    unsigned char c9, c8;
    unsigned char s;
    self->v31(p);
    RD(self)->v6(&s)->v2(&w);
    FLD(unsigned char, p, 0x30) = s;
    FLD(long, p, 0x34) = w;
    q = (char*)p + 0x38;
    for (i = 0; i < 4; i++) {
        RD(self)->v2(&t);
        *(long*)q = t;
        q += 4;
    }
    RD(self)->v2(&c);
    RD(self)->v5(&c9);
    RD(self)->v5(&c8);
    FLD(long, p, 0x48) = c;
    FLD(unsigned char, p, 0x4c) = c9;
    FLD(unsigned char, p, 0x4d) = c8;
}

// 0x803FDCF8: short p+0x18, word p+0x1c, pointer p+0x14->v4(self)
extern "C" void fn_803FDCF8(Ifc* self, void* p) {
    unsigned long a, b;
    self->v56(p);
    fn_803A01E0(p, p);
    RD(self)->v1(&a)->v1(&b);
    FLD(unsigned short, p, 0x18) = (unsigned short)a;
    FLD(long, p, 0x1c) = b;
    ((Ifc*)FLD(void*, p, 0x14))->v4(self);
}

// 0x803FDDA0
// NONMATCHING: 95.3% add operand order and flag-byte load order
extern "C" void fn_803FDDA0(Ifc* self, void* p) {
    unsigned char a, s9, s8;
    long c;
    FlagByte fl;
    unsigned char bt;
    RD(self)->v6(&a);
    fn_803A8FF4(p, fn_803FDEBC(FLD(unsigned char, self, 0x34 + a)));
    RD(self)->v2(&c);
    FLD(long, FLD(void*, p, 0x14), 4) = c;
    RD(self)->v8(&s9);
    if ((signed char)s9 != 0) {
        RD(self)->v2(&c);
        FLD(long, FLD(void*, p, 0x14), 8) = c;
    }
    RD(self)->v8(&s8);
    bt = ((signed char)s8 != 0);
    fl.c = FLD(unsigned char, p, 0x18);
    fl.bits.a = bt;
    FLD(unsigned char, p, 0x18) = fl.c;
    fn_803F9750(self, p);
}

// 0x803FDEBC: tail call of fn_80402018 (defined after its caller fn_803FDDA0, as in the original)
extern "C" long fn_803FDEBC(unsigned char a) { return fn_80402018(a); }

// 0x803FDEC4: count-prefixed list: count at v4, element index at v6, element list append through fn_803AAD70
// NONMATCHING: 99.7% compare operand order (cmplw)
extern "C" void fn_803FDEC4(Ifc* self, void* p) {
    unsigned short n;
    unsigned char b;
    long v;
    unsigned short i;
    long y;
    RD(self)->v4(&n);
    if (n) {
        RD(self)->v6(&b);
        FLD(long, p, 0x10) = fn_803FDFB0(FLD(unsigned char, self, b + 0x34));
        if (n > FLD(unsigned long, p, 0xc)) fn_803FF4BC((char*)p + 4);
        for (i = 0; i < n; i++) {
            RD(self)->v2(&v);
            y = v;
            fn_803AAD70(p, &y);
        }
    }
}

// 0x803FDFB0: tail call of fn_80402018 with the byte zero-extended (same shape as fn_803FDEBC)
extern "C" long fn_803FDFB0(unsigned char a) { return fn_80402018(a); }

// 0x803FDFB8: reset a byte buffer of the list (grow to max(n+1, 0x400)), fill it through the reader, rebuild the node list
extern "C" void fn_803FDFB8(Ifc* self, void* p) {
    long n;
    long m;
    char* buf;
    float a[4];
    ((IfcQ*)self)->q2();
    RD(self)->v2(&n);
    if (n != 0) {
        m = n + 1;
        if (m < 0x400) m = 0x400;
        if (m > FLD(long, self, 0x28)) {
            if (FLD(void*, self, 0x24)) lbl_8054DA1C(FLD(void*, self, 0x24));
            FLD(void*, self, 0x24) = lbl_8054DA18(m, 0);
            FLD(long, self, 0x28) = m;
        }
        FLD(unsigned char, self, 0x2c) = 0;
        buf = (char*)FLD(void*, self, 0x24);
        buf[n] = 0;
        RD(self)->v9(buf, n);
        fn_803CE884(p, fn_803CE564(FLD(void*, self, 0x10), buf, 1));
        FLD(unsigned char, self, 0x2c) = 1;
    }
    a[0] = lbl_805512F0;
    a[1] = lbl_805512F0;
    a[2] = lbl_805512F0;
    a[3] = lbl_805512F0;
    RD(self)->v7(&a[0])->v7(&a[1])->v7(&a[2])->v7(&a[3]);
    fn_803CE754(p, a);
}

// 0x803FE140: two long reads through the reader (chained), a zeroed 4-byte block, fn_803EC748(p, a, block) and b stored at p+0x1c
extern "C" void fn_803FE140(Ifc* self, void* p) {
    long a, b;
    unsigned char c[4];
    RD(self)->v1(&a)->v1(&b);
    c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0;
    fn_803EC748(p, a, c);
    FLD(long, p, 0x1c) = b;
}

// 0x803FE1C0: builds a MgmString from the formatted id (lbl_8049E39C+1 = "%d"-style literal), looks it up, stores the result if non-null
// NONMATCHING: 94.4% load of the format argument scheduled before the literal address
extern "C" void fn_803FE1C0(Ifc* self, void* p) {
    MgmString s;
    void* r;
    const char* fmt;
    long v;
    ((IfcQ*)self)->q2();
    v = FLD(long, p, 8);
    fmt = lbl_8049E39C + 1;
    fn_8039FB8C(&s, fn_803E11DC(fmt, v));
    r = fn_803FEDFC(self, &s);
    fn_8038F8CC(&s, 0);
    if (r) FLD(void*, p, 0x10) = r;
}

// 0x803FE250: for each of the n entries of the reader: take a handle from fn_803EA0CC, let it visit self, and register it with fn_803E0F08
extern "C" void fn_803FE250(Ifc* self, void* arg) {
    long n;
    long i;
    void* o;
    ((IfcQ*)self)->q2();
    RD(self)->v1(&n);
    for (i = 0; i < n; i++) {
        o = ((IfcQ*)fn_803EA0CC())->q6();
        ((Ifc*)o)->v4(self);
        fn_803E0F08(arg, o);
    }
}

// 0x803FE30C: 16-bit variant of fn_803FDFB8 (buffer of shorts, size 2*(n+1), filled through the reader, then fn_803E13AC/fn_803B30B0)
extern "C" void fn_803FE30C(Ifc* self, void* p) {
    long n;
    long m;
    char* buf;
    MgmString tmp;
    ((IfcQ*)self)->q2();
    RD(self)->v2(&n);
    m = (n + 1) * 2;
    if (m < 0x400) m = 0x400;
    if (m > FLD(long, self, 0x28)) {
        if (FLD(void*, self, 0x24)) lbl_8054DA1C(FLD(void*, self, 0x24));
        FLD(void*, self, 0x24) = lbl_8054DA18(m, 0);
        FLD(long, self, 0x28) = m;
    }
    FLD(unsigned char, self, 0x2c) = 0;
    buf = (char*)FLD(void*, self, 0x24);
    *(short*)(buf + n * 2) = 0;
    RD(self)->v10(buf, n);
    fn_803E13AC(&tmp, buf);
    fn_803B30B0((char*)p + 0x10, &tmp);
    fn_8039A7C4(&tmp, 0);
    FLD(unsigned char, self, 0x2c) = 1;
}

// 0x803FE428: two longs from the reader into p+0 and p+4
extern "C" void fn_803FE428(Ifc* self, void* p) {
    long a, b;
    RD(self)->v2(&a);
    RD(self)->v2(&b);
    FLD(long, p, 0) = a;
    FLD(long, p, 4) = b;
}

// 0x803FE49C: tail virtual call of slot 3 with the same argument
extern "C" void fn_803FE49C(Ifc* self, void* p) { self->v3(p); }

// 0x803FE4AC: if a flag is set, look up the entry of the reader's index (byte table at +0x34) and visit it
// NONMATCHING: 99.8% add operand order
extern "C" void fn_803FE4AC(Ifc* self, void* p) {
    unsigned char b9, b8;
    unsigned long k;
    void* o;
    ((IfcQ*)self)->q3();
    RD(self)->v8(&b9);
    if ((signed char)b9 != 0) {
        RD(self)->v6(&b8);
        k = fn_803FE57C(FLD(unsigned char, self, b8 + 0x34));
        o = fn_803EABA4(fn_803EA0CC(), k);
        ((Ifc*)o)->v4(self);
        fn_803A00A8(p, o);
    }
}

// 0x803FE57C: tail call of fn_80402018 with the byte zero-extended
extern "C" unsigned long fn_803FE57C(unsigned char a) { return fn_80402018(a); }
