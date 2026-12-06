// Magma handler packet D0738 (0x803FF630-0x804004F4 range): path/name normalisation of a handler that keeps a
// MgmString name at +4 (fn_803FF630 .. fn_803FFD04), the string helpers, the buffered stream class (vptr 0x8049E4B0:
// +4 buffer, +8 flag, +9 flag, +0xC offset, +0x10 size, +0x14 position, +0x18 sub-object) and two small
// wrappers of the class with vptr 0x8049E4D0 (sub-object at +4).
// Speed mode = default "magma" profile (no mode include): callee-saved registers are saved with separate stw.

struct MgmStr { unsigned long w0; unsigned long w1; char* w2; };   // MSL basic_string, 12 bytes
// short form: byte 0 = size (bit 7 clear), data at +1; heap form: bit 31 of w0 set, w1 = size, w2 = data
#define MS_HEAP(s) ((s)->w0 >> 31)
#define MS_SIZE(s) (MS_HEAP(s) ? (s)->w1 : (((unsigned char*)(s))[0] & 0x7f))
#define MS_DATA(s) (MS_HEAP(s) ? (s)->w2 : (((char*)(s)) + 1))

struct NameObj { void* vptr; MgmStr name; };      // name at +4

struct Ifc {                                       // sub-object of the stream (vtable slots 0..4 at 8+4*i)
    virtual void v0(long del); virtual unsigned char v1(); virtual void v2();
    virtual void v3(void* p, unsigned long n); virtual unsigned long v4();
};
struct IfcB {                                      // sub-object of the class 0x8049E4D0
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(long a, long b);               // vtable slot 0x18
};
struct PathSrc {                                   // object whose v3 returns the MgmString of a path
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual MgmStr* v3();                          // vtable slot 0x14
};
struct Stream : Ifc {                              // vptr 0x8049E4B0 (stored at +0 by the code)
    void* f4; unsigned char b8; unsigned char b9; unsigned long fC; unsigned long f10;
    unsigned long f14; Ifc* sub;
};
struct Obj4D0 { void* vptr; IfcB* sub; };         // vptr 0x8049E4D0, sub-object at +4

extern char lbl_8049E430[];                        // string table: "\\", "\\/", "..\\", "../", "/", ".", "mgm", ...
extern char lbl_8049E4B0[], lbl_8049E4D0[];       // vtables
extern "C" int stricmp(const char* a, const char* b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" unsigned long strlen(const char* s);
extern char* lbl_8054DA10;                         // pointer to the "\\" separator string
extern void* (*lbl_8054DA18)(unsigned long, long); // operator new hook of Magma
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)

extern "C" {
void fn_8039FB8C(MgmStr* s, const char* text);     // MgmString(const char*)
void* fn_8039A4D0(MgmStr* self, const MgmStr* src); // copy-assign
void fn_8039FB20(MgmStr* dst, MgmStr* src);        // copy 12-byte string object
void fn_8039AEE8(MgmStr* out, MgmStr* a, MgmStr* b); // out = a + b
void fn_803E34B8(MgmStr* out, MgmStr* s, const char* cs); // out = s + cs
void fn_8039A55C(MgmStr* self, unsigned long res); // reserve
void fn_80393778(MgmStr* self, unsigned long pos, unsigned long cnt, const char* first, const char* last,
                 unsigned char* c);                // replace(pos, cnt, [first, last))
void fn_8038F8CC(MgmStr* s, long del);             // ~MgmString
long fn_803E1514(MgmStr* self, const char* s, long pos);     // find
void fn_803E1570(MgmStr* self, unsigned long pos, unsigned long cnt, const char* s); // replace(pos, cnt, s)
const char* fn_803E128C(MgmStr* self);             // text after the last character found by fn_803E1514
long fn_802B8508(const void* a, const void* b, unsigned long n); // memcmp-like (0 = equal)
long fn_80400000(MgmStr* self, const char* pat, unsigned long pos, unsigned long plen);
void fn_803FFF6C(MgmStr* s, const char* a);
void fn_803FF9E4(NameObj* self);
void fn_803FFB64(MgmStr* out, const char* s, MgmStr* t);
long fn_803FFEE0(MgmStr* self, const char* pat, unsigned long pos);
long fn_803FFF3C(MgmStr* self, MgmStr* pat, unsigned long pos);
void fn_804007E8(void* self);                      // base constructor (class 0x8049E4D0)
void fn_80400800(void* self, long del);            // base destructor (class 0x8049E4D0)
}

// 0x803FF630: name.assign(a); normalise
extern "C" void fn_803FF630(NameObj* self, const char* a) {
    fn_803FFF6C(&self->name, a);
    fn_803FF9E4(self);
}

// 0x803FF668: resolve path b relative to the directory of a->v3(); the result is stored in self->name
// NONMATCHING: 54% frame/temporary order; uninitialised frame bytes copied as fill char
extern "C" void fn_803FF668(NameObj* self, PathSrc* a, const char* b) {
    MgmStr s68, s5c;
    unsigned char c18, c10, c8;
    unsigned char ch;
    fn_8039A4D0(&s68, a->v3());
    fn_8039FB8C(&s5c, b);
    fn_8039FB20(&self->name, &s5c);
    long pos = fn_803E1514(&s68, lbl_8049E430 + 2, -1);
    unsigned long n = MS_SIZE(&s68);
    if (pos != -1) {
        c18 = ch;
        fn_80393778(&s68, pos, n - pos, 0, 0, &c18);
    }
    for (;;) {
        if (MS_SIZE(&s5c) <= 2) break;
        if (fn_802B8508(MS_DATA(&s5c), lbl_8049E430 + 5, 3) != 0 &&
            fn_802B8508(MS_DATA(&s5c), lbl_8049E430 + 9, 3) != 0) break;
        pos = fn_803E1514(&s68, lbl_8049E430 + 2, -1);
        if (pos == -1) {
            ((unsigned char*)&s68)[1] = 0;
            ((unsigned char*)&s68)[0] &= 0x80;
        } else {
            unsigned long n = MS_SIZE(&s68);
            c10 = ch;
            fn_80393778(&s68, pos, n - pos, 0, 0, &c10);
        }
        c8 = ch;
        fn_80393778(&s5c, 0, 3, 0, 0, &c8);
    }
    if (MS_SIZE(&s5c) != 0) {
        char c0 = MS_DATA(&s5c)[0];
        if (c0 != '\\' && c0 != '/') {
            MgmStr t38, t2c, t20;
            fn_803E34B8(&t38, &s68, lbl_8054DA10);
            fn_8039AEE8(&t2c, &t38, &s5c);
            fn_8039A4D0(&t20, &t2c);
            fn_8039FB20(&self->name, &t20);
            fn_8038F8CC(&t20, 0);
            fn_8038F8CC(&t2c, -1);
            fn_8038F8CC(&t38, -1);
        } else {
            MgmStr t50, t44;
            fn_8039AEE8(&t50, &s68, &s5c);
            fn_8039A4D0(&t44, &t50);
            fn_8039FB20(&self->name, &t44);
            fn_8038F8CC(&t44, 0);
            fn_8038F8CC(&t50, -1);
        }
    } else {
        fn_8039FB20(&self->name, &s5c);
    }
    fn_803FF9E4(self);
    fn_8038F8CC(&s5c, 0);
    fn_8038F8CC(&s68, 0);
}

// 0x803FF9E4: replace every '/' of the name by '\', then remove the "\.\\" pieces
// NONMATCHING: 71% frame layout of the string temporaries, self kept in r30 not r29
extern "C" void fn_803FF9E4(NameObj* self) {
    MgmStr s40, t34, s28, t1c, t10;
    unsigned char src, c8;
    fn_8039FB8C(&s40, lbl_8049E430 + 0xd);
    long pos = fn_803FFEE0(&self->name, MS_DATA(&s40), 0);
    while (pos != -1) {
        fn_803E1570(&self->name, pos, strlen(MS_DATA(&s40)), lbl_8054DA10);
        pos = fn_803FFEE0(&self->name, MS_DATA(&s40), 0);
    }
    fn_8039FB8C(&s28, lbl_8049E430 + 0xf);
    fn_803FFB64(&t1c, lbl_8054DA10, &s28);
    fn_803E34B8(&t10, &t1c, lbl_8054DA10);
    fn_8039A4D0(&t34, &t10);
    fn_8038F8CC(&t10, -1);
    fn_8038F8CC(&t1c, -1);
    fn_8038F8CC(&s28, 0);
    unsigned char c = src;
    pos = fn_803FFF3C(&self->name, &t34, 0);
    while (pos != -1) {
        c8 = c;
        fn_80393778(&self->name, pos, 2, 0, 0, &c8);
        pos = fn_803FFF3C(&self->name, &t34, 0);
    }
    fn_8038F8CC(&t34, 0);
    fn_8038F8CC(&s40, 0);
}

// 0x803FFB64: out = s + t (t is a MgmString)
// NONMATCHING: 90% register assignment of the path pointer and length
extern "C" void fn_803FFB64(MgmStr* out, const char* s, MgmStr* t) {
    volatile unsigned char src1, src2;
    unsigned char c1, c2;
    out->w0 = 0; out->w1 = 0; out->w2 = 0;
    unsigned long n = strlen(s);
    char* tdata;
    unsigned long tlen;
    if (!MS_HEAP(t)) {
        tdata = (char*)t + 1;
        tlen = ((unsigned char*)t)[0] & 0x7f;
    } else {
        tdata = t->w2;
        tlen = t->w1;
    }
    fn_8039A55C(out, n + tlen);
    c1 = src1;
    fn_80393778(out, 0, 0, s, s + n, &c1);
    c2 = src2;
    fn_80393778(out, n, 0, tdata, tdata + tlen, &c2);
}

// 0x803FFC30: extension code of the name: mgm 1, mgb 2, dds 3, tga 4, mft 6, else 0
// NONMATCHING: 85% stricmp chain register/branch layout
extern "C" long fn_803FFC30(NameObj* self) {
    long r = 0;
    const char* e = fn_803E128C(&self->name);
    if (stricmp(e, lbl_8049E430 + 0x11) == 0) r = 1;
    else if (stricmp(e, lbl_8049E430 + 0x15) == 0) r = 2;
    else if (stricmp(e, lbl_8049E430 + 0x19) == 0) r = 3;
    else if (stricmp(e, lbl_8049E430 + 0x1d) == 0) r = 4;
    else if (stricmp(e, lbl_8049E430 + 0x21) == 0) r = 6;
    return r;
}

// 0x803FFD04: true if the name equals the string b (case-insensitive, '\' and '/' equal)
// NONMATCHING: 60% loop shape of the separator compare
extern "C" long fn_803FFD04(NameObj* self, const char* b) {
    MgmStr tmp;
    long r = 1;
    fn_8039FB8C(&tmp, b);
    if (MS_SIZE(&tmp) != MS_SIZE(&self->name)) {
        r = 0;
    } else if (stricmp(MS_DATA(&tmp), MS_DATA(&self->name)) == 0) {
        r = 1;
    } else {
        unsigned long i = 0;
        const char* p = b;
        while (i < MS_SIZE(&self->name) && r != 0) {
            char bc = *p;
            if (bc != MS_DATA(&self->name)[i]) {
                char nc = MS_DATA(&self->name)[i];
                if (nc == '\\' || nc == '/') {
                    if (bc != '\\' && bc != '/') r = 0;
                } else {
                    r = 0;
                }
            }
            i++;
            p++;
        }
    }
    fn_8038F8CC(&tmp, 0);
    return r;
}

// 0x803FFEE0: find pat in self from pos
extern "C" long fn_803FFEE0(MgmStr* self, const char* pat, unsigned long pos) {
    unsigned long n = strlen(pat);
    return fn_80400000(self, pat, pos, n);
}

// 0x803FFF3C: find the string pat in self from pos
extern "C" long fn_803FFF3C(MgmStr* self, MgmStr* pat, unsigned long pos) {
    char* d;
    unsigned long n;
    if (!MS_HEAP(pat)) {
        d = (char*)pat + 1;
        n = ((unsigned char*)pat)[0] & 0x7f;
    } else {
        d = pat->w2;
        n = pat->w1;
    }
    return fn_80400000(self, d, pos, n);
}

// 0x803FFF6C: self.assign(a)
// NONMATCHING: 88% register/branch layout of the size test, stack byte
extern "C" void fn_803FFF6C(MgmStr* s, const char* a) {
    unsigned char c;
    volatile unsigned char src;
    unsigned long sz;
    if (MS_HEAP(s)) sz = s->w1; else sz = ((unsigned char*)s)[0] & 0x7f;
    c = src;
    unsigned long n = strlen(a);
    fn_80393778(s, 0, sz, a, a + n, &c);
}

// 0x803FFFF8: address of the name (+4)
extern "C" void* fn_803FFFF8(NameObj* self) {
    return &self->name;
}

// 0x80400000: position of pat (length plen) in self, searching from pos; -1 if absent
// NONMATCHING: 54% search loop layout (compiler puts the compare loop differently)
extern "C" long fn_80400000(MgmStr* self, const char* pat, unsigned long pos, unsigned long plen) {
    char* d;
    unsigned long size;
    if (!MS_HEAP(self)) {
        d = (char*)self + 1;
        size = ((unsigned char*)self)[0] & 0x7f;
    } else {
        d = self->w2;
        size = self->w1;
    }
    if (pos > size) return -1;
    unsigned long rem = size - pos;
    char* cur = d + pos;
    const char* end = pat + plen;
    unsigned long ctr = plen;
    goto head;
body:
    {
        char* a = cur;
        const char* b = pat;
        if (pat < end) {
            unsigned long k = ctr;
            do {
                if (*b != *a) goto miss;
                b++;
                a++;
            } while (--k);
        }
        return (long)(cur - d);
    }
miss:
    cur++;
    rem--;
head:
    if (rem >= plen) goto body;
    return -1;
}

// 0x8040009C: Stream constructor
extern "C" void fn_8040009C(Stream* self, Ifc* sub) {
    *(void**)self = lbl_8049E4B0;
    self->f4 = 0;
    self->b8 = 0;
    self->b9 = 0;
    self->fC = 0;
    self->f10 = 0;
    self->sub = sub;
}

// 0x804000C8: Stream scalar deleting destructor
extern "C" Stream* fn_804000C8(Stream* self, short del) {
    if (self) {
        *(void**)self = lbl_8049E4B0;
        if (self->b9) {
            self->v2();
        }
        if (self->sub) {
            self->sub->v0(1);
        }
        if (del > 0 && self) {
            lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x80400174: reset (sub->v1() as flag)
// NONMATCHING: 91% byte store order around the sub-object call
extern "C" unsigned char fn_80400174(Stream* self) {
    self->fC = 0;
    self->f10 = 0;
    self->f14 = 0;
    self->f4 = 0;
    self->b8 = 0;
    unsigned long x = self->sub->v1();
    self->b9 = (unsigned char)x;
    return (unsigned char)x;
}

// 0x804001D0: close (free buffer, sub->v2())
extern "C" void fn_804001D0(Stream* self) {
    self->fC = 0;
    self->f10 = 0;
    self->f14 = 0;
    self->b8 = 0;
    self->b9 = 0;
    if (self->f4) {
        lbl_8054DA1C(self->f4);
    }
    self->f4 = 0;
    self->sub->v2();
}

// 0x80400244: buffered write of n bytes from src
extern "C" void fn_80400244(Stream* self, void* src, unsigned long n) {
    unsigned long m = n;
    if (self->f10 == 0) {
        self->f10 = (unsigned long)self->sub->v4();
    }
    if (self->f10 == m) {
        self->sub->v3(src, m);
        self->f14 = self->f10;
        return;
    }
    if (self->b8 == 0) {
        self->f4 = lbl_8054DA18(self->f10, 0);
        self->sub->v3(self->f4, self->f10);
        self->b8 = 1;
        self->fC = 0;
    }
    unsigned long p = self->fC;
    if (p + m > self->f10) {
        m = self->f10 - p;
    }
    memcpy(src, (char*)self->f4 + p, m);
    self->fC = self->fC + m;
    self->f14 = self->f14 + m;
}

// 0x8040036C: size, cached from sub->v4()
// NONMATCHING: 86% branch layout of the cached size
extern "C" long fn_8040036C(Stream* self) {
    long v;
    if (self->f10 == 0) {
        v = self->sub->v4();
        self->f10 = v;
    } else {
        v = self->f10;
    }
    return v;
}

// 0x804003C4: class 0x8049E4D0 constructor
extern "C" Obj4D0* fn_804003C4(Obj4D0* self) {
    fn_804007E8(self);
    self->vptr = lbl_8049E4D0;
    return self;
}

// 0x80400400: class 0x8049E4D0 scalar deleting destructor
extern "C" Obj4D0* fn_80400400(Obj4D0* self, short del) {
    if (self) {
        fn_80400800(self, 0);
        if (del > 0 && self) {
            lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x8040046C: self->sub->v4(a, 4)
extern "C" Obj4D0* fn_8040046C(Obj4D0* self, long a) {
    self->sub->v4(a, 4);
    return self;
}

// 0x804004B0: self->sub->v4(a, 4)
extern "C" Obj4D0* fn_804004B0(Obj4D0* self, long a) {
    self->sub->v4(a, 4);
    return self;
}
