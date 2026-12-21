// Magma handler packet D0738 (0x803FF630-0x804004F4 range): path/name normalisation of a handler that keeps a
// MgmString name at +4 (fn_803FF630 .. fn_803FFD04), the string helpers, the buffered stream class (vptr 0x8049E4B0:
// +4 buffer, +8 flag, +9 flag, +0xC offset, +0x10 size, +0x14 position, +0x18 sub-object) and two small
// wrappers of the class with vptr 0x8049E4D0 (sub-object at +4).
// Speed mode = default "magma" profile (no mode include). The functions of this TU save registers with separate stw /
// _savegpr_N (not stmw) and have no loop alignment nops (func_align 4), hence the two pragmas.
#pragma use_lmw_stmw off
#pragma function_align 4

extern "C" int stricmp(const char* a, const char* b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" unsigned long strlen(const char* s);

// MSL basic_string tag type: the iterator tags derive from each other, so Tag() is NOT zero-initialised; the compiler
// copies an uninitialised stack byte (lbz/stb pair) into the by-value argument of the range replace.
struct Tag0 {};
struct Tag : Tag0 {};
struct Str;
extern "C" void* fn_80393778(Str* self, unsigned long pos, unsigned long n1, const char* j1, const char* j2, Tag tag);

// MSL basic_string, 12 bytes, short-string optimisation (same layout as src/Magma/Core/CORE_8039A4A4.cpp):
// short form: byte 0 = size (bit 7 clear), data at +1; long form: bit 31 of w0 set, w1 = size, w2 = data.
// The members are the inline MSL ones (their inline nesting decides the stack slot order of the Tag temporaries).
struct Str {
    union {
        struct { unsigned char isLong : 1; unsigned char size : 7; } sf;
        unsigned long w0;
    };
    unsigned long w1;
    char* w2;
    bool is_long() const { return w0 >> 31; }
    unsigned long size() const { return !is_long() ? (((unsigned char*)this)[0] & 0x7f) : w1; }
    const char* data() const { return !is_long() ? (const char*)this + 1 : w2; }
    char& operator[](unsigned long i) { return (!is_long() ? (char*)this + 1 : w2)[i]; }
    void clear() {
        if (!is_long()) { ((char*)this)[1] = 0; sf.size = 0; }
        else { w2[0] = 0; w1 = 0; }
    }
    // range replace with the iterator tag created here (do_replace = fn_80393778)
    Str& replace(unsigned long pos, unsigned long n1, const char* j1, const char* j2) {
        return *(Str*)fn_80393778(this, pos, n1, j1, j2, Tag());
    }
    Str& erase(unsigned long pos, unsigned long n) { return replace(pos, n, (const char*)0, (const char*)0); }
    // replace(pos, n1, s): the tag is created first (arguments are evaluated right to left), then strlen
    Str& replace(unsigned long pos, unsigned long n1, const char* s) {
        return *(Str*)fn_80393778(this, pos, n1, s, s + strlen(s), Tag());
    }
    Str& assign(const char* s) { return replace(0, size(), s); }
};

struct NameObj { void* vptr; Str name; };         // name at +4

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
    virtual Str* v3();                             // vtable slot 0x14
};
struct Stream : Ifc {                              // vptr 0x8049E4B0 (stored at +0 by the code)
    void* f4; unsigned char b8; unsigned char b9; unsigned long fC; unsigned long f10;
    unsigned long f14; Ifc* sub;
};
struct Obj4D0 { void* vptr; IfcB* sub; };         // vptr 0x8049E4D0, sub-object at +4

extern char lbl_8049E430[];                        // string table: "\", "\/", "..\", "../", "/", ".", "mgm", ...
extern char lbl_8049E4B0[], lbl_8049E4D0[];       // vtables
extern char* lbl_8054DA10;                         // pointer to the "\" separator string
extern void* (*lbl_8054DA18)(unsigned long, long); // operator new hook of Magma
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)

extern "C" {
void fn_8039FB8C(Str* s, const char* text);        // MgmString(const char*) (out-of-line constructor)
void fn_8039A4D0(Str* self, const Str* src);       // copy constructor
void fn_8039FB20(Str* dst, Str* src);              // operator=
void fn_8039AEE8(Str* out, Str* a, Str* b);        // out = a + b
void fn_803E34B8(Str* out, Str* s, const char* cs); // out = s + cs
void fn_8039A55C(Str* self, unsigned long res);    // reserve
void fn_8038F8CC(Str* s, long del);                // ~MgmString
unsigned long fn_803E1514(Str* self, const char* s, unsigned long pos);     // find_last_of(chars, pos)
void fn_803E1570(Str* self, unsigned long pos, unsigned long cnt, const char* s); // replace(pos, cnt, s)
const char* fn_803E128C(Str* self);                // text after the last character found by fn_803E1514
long fn_802B8508(const void* a, const void* b, unsigned long n); // memcmp-like (0 = equal)
long fn_80400000(Str* self, const char* pat, unsigned long pos, unsigned long plen);
void fn_803FFF6C(Str* s, const char* a);
void fn_803FF9E4(NameObj* self);
void fn_803FFB64(Str* out, const char* s, Str* t);
long fn_803FFEE0(Str* self, const char* pat, unsigned long pos);
long fn_803FFF3C(Str* self, Str* pat, unsigned long pos);
void fn_804007E8(void* self);                      // base constructor (class 0x8049E4D0)
void fn_80400800(void* self, long del);            // base destructor (class 0x8049E4D0)
}

// 0x803FF630: name.assign(a); normalise
extern "C" void fn_803FF630(NameObj* self, const char* a) {
    fn_803FFF6C(&self->name, a);
    fn_803FF9E4(self);
}

// 0x803FF668: resolve path b relative to the directory of a->v3(); the result is stored in self->name.
// The directory (s68) is cut at its last separator, every leading "..\" or "../" of b removes one directory level,
// then b is appended (directly when it starts with a separator, else after the separator string).
// NONMATCHING: 99.7% only the callee-saved register numbers of self / literal base / base+5 differ (the compiler's
// loop-invariant hoists are replaced by the explicit locals sp / up1 / up2)
extern "C" void fn_803FF668(NameObj* self, PathSrc* a, const char* b) {
    Str s68;
    fn_8039A4D0(&s68, a->v3());
    Str s5c;
    fn_8039FB8C(&s5c, b);
    fn_8039FB20(&self->name, &s5c);
    unsigned long pos = fn_803E1514(&s68, lbl_8049E430 + 2, 0xFFFFFFFF);
    unsigned long n = s68.size();
    if (pos != 0xFFFFFFFF) {
        s68.erase(pos, n - pos);
    }
    const char* sp = (const char*)&s5c + 1;
    const char* up1 = lbl_8049E430 + 5;
    const char* up2;
    while (s5c.size() > 2 &&
           (fn_802B8508(!s5c.is_long() ? sp : s5c.w2, up1, 3) == 0 ||
            (up2 = lbl_8049E430 + 9, fn_802B8508(!s5c.is_long() ? sp : s5c.w2, up2, 3) == 0))) {
        pos = fn_803E1514(&s68, lbl_8049E430 + 2, 0xFFFFFFFF);
        unsigned long n2 = s68.size();
        if (pos == 0xFFFFFFFF) {
            s68.clear();
        } else {
            s68.erase(pos, n2 - pos);
        }
        s5c.erase(0, 3);
    }
    if (s5c.size() != 0) {
        if (s5c[0] == 0x5c || s5c[0] == 0x2f) {
            Str t50, t44;
            fn_8039AEE8(&t50, &s68, &s5c);
            fn_8039A4D0(&t44, &t50);
            fn_8039FB20(&self->name, &t44);
            fn_8038F8CC(&t44, 0);
            fn_8038F8CC(&t50, -1);
        } else {
            Str t38, t2c, t20;
            fn_803E34B8(&t38, &s68, lbl_8054DA10);
            fn_8039AEE8(&t2c, &t38, &s5c);
            fn_8039A4D0(&t20, &t2c);
            fn_8039FB20(&self->name, &t20);
            fn_8038F8CC(&t20, 0);
            fn_8038F8CC(&t2c, -1);
            fn_8038F8CC(&t38, -1);
        }
    } else {
        fn_8039FB20(&self->name, &s5c);
    }
    fn_803FF9E4(self);
    fn_8038F8CC(&s5c, 0);
    fn_8038F8CC(&s68, 0);
}

// 0x803FF9E4: replace every "/" of the name by the separator string, then remove the "<sep>.<sep>" pieces
// (find "<sep>.<sep>" and erase 2 characters at its position)
// NONMATCHING: 93.2% out-of-line MgmString constructor calls: the original evaluates the literal argument before
// `this` (a real constructor call), a plain extern "C" call materialises &local first
extern "C" void fn_803FF9E4(NameObj* self) {
    Str s40, t34, s28, t1c, t10;
    fn_8039FB8C(&s40, lbl_8049E430 + 0xd);
    unsigned long pos;
    while ((pos = fn_803FFEE0(&self->name, s40.data(), 0)) != 0xFFFFFFFF) {
        fn_803E1570(&self->name, pos, strlen(s40.data()), lbl_8054DA10);
    }
    fn_8039FB8C(&s28, lbl_8049E430 + 0xf);
    fn_803FFB64(&t1c, lbl_8054DA10, &s28);
    fn_803E34B8(&t10, &t1c, lbl_8054DA10);
    fn_8039A4D0(&t34, &t10);
    fn_8038F8CC(&t10, -1);
    fn_8038F8CC(&t1c, -1);
    fn_8038F8CC(&s28, 0);
    while ((pos = fn_803FFF3C(&self->name, &t34, 0)) != 0xFFFFFFFF) {
        self->name.erase(pos, 2);
    }
    fn_8038F8CC(&t34, 0);
    fn_8038F8CC(&s40, 0);
}

// 0x803FFB64: out = s + t (operator+(const char*, const basic_string&)): out is cleared, reserved, then two range
// replaces (the second one on the result of the first)
extern "C" void fn_803FFB64(Str* out, const char* s, Str* t) {
    out->w0 = 0; out->w1 = 0; out->w2 = 0;
    unsigned long n = strlen(s);
    unsigned long sz;
    const char* p;
    if (!t->is_long()) {
        p = (const char*)t + 1;
        sz = ((unsigned char*)t)[0] & 0x7f;
    } else {
        p = t->w2;
        sz = t->w1;
    }
    fn_8039A55C(out, n + sz);
    out->replace(0, 0, s, s + n).replace(n, 0, p, p + sz);
}

// 0x803FFC30: extension code of the name: mgm 1, mgb 2, dds 3, tga 4, mft 6, else 0
// NONMATCHING: 97.1% the original passes (e, literal) to stricmp but materialises the literal before the copy of e
// (R-to-L); written here as stricmp(literal, e) (same result, the test is symmetric), which swaps the two registers; logic verified
extern "C" long fn_803FFC30(NameObj* self) {
    long r = 0;
    const char* e = fn_803E128C(&self->name);
    if (stricmp(lbl_8049E430 + 0x11, e) == 0) r = 1;
    else if (stricmp(lbl_8049E430 + 0x15, e) == 0) r = 2;
    else if (stricmp(lbl_8049E430 + 0x19, e) == 0) r = 3;
    else if (stricmp(lbl_8049E430 + 0x1d, e) == 0) r = 4;
    else if (stricmp(lbl_8049E430 + 0x21, e) == 0) r = 6;
    return r;
}

// 0x803FFD04: true if the name equals the string b (case-insensitive, '\' and '/' count as equal)
extern "C" long fn_803FFD04(NameObj* self, const char* b) {
    long r = 1;
    Str tmp;
    fn_8039FB8C(&tmp, b);
    if (tmp.size() != self->name.size()) {
        r = 0;
    } else if (stricmp(tmp.data(), self->name.data()) == 0) {
        r = 1;
    } else {
        long i = 0;
        const char* p = b;
        while (i < (long)self->name.size() && r != 0) {
            if (*p != self->name[i]) {
                if ((self->name[i] != 0x5c && self->name[i] != 0x2f) || (*p != 0x5c && *p != 0x2f)) r = 0;
            }
            i++;
            p++;
        }
    }
    fn_8038F8CC(&tmp, 0);
    return r;
}

// 0x803FFEE0: find pat in self from pos
extern "C" long fn_803FFEE0(Str* self, const char* pat, unsigned long pos) {
    unsigned long n = strlen(pat);
    return fn_80400000(self, pat, pos, n);
}

// 0x803FFF3C: find the string pat in self from pos
extern "C" long fn_803FFF3C(Str* self, Str* pat, unsigned long pos) {
    char* d;
    unsigned long n;
    if (!pat->is_long()) {
        d = (char*)pat + 1;
        n = ((unsigned char*)pat)[0] & 0x7f;
    } else {
        d = pat->w2;
        n = pat->w1;
    }
    return fn_80400000(self, d, pos, n);
}

// 0x803FFF6C: self.assign(a)
extern "C" void fn_803FFF6C(Str* s, const char* a) {
    s->assign(a);
}

// 0x803FFFF8: address of the name (+4)
extern "C" void* fn_803FFFF8(NameObj* self) {
    return &self->name;
}

// 0x80400000: position of pat (length plen) in self, searching from pos; -1 if absent
extern "C" long fn_80400000(Str* self, const char* pat, unsigned long pos, unsigned long plen) {
    char* d;
    unsigned long size;
    if (!self->is_long()) {
        d = (char*)self + 1;
        size = ((unsigned char*)self)[0] & 0x7f;
    } else {
        d = self->w2;
        size = self->w1;
    }
    if (pos <= size) {
        unsigned long rem = size - pos;
        const char* end = pat + plen;
        char* cur = d + pos;
        for (; rem >= plen; cur++, rem--) {
            char* s = cur;
            const char* q = pat;
            for (; q < end; q++, s++) {
                if (*q != *s) goto next;
            }
            return (long)(cur - d);
        next:;
        }
    }
    return -1;
}

// 0x8040009C: Stream constructor
extern "C" Stream* fn_8040009C(Stream* self, Ifc* sub) {
    *(void**)self = lbl_8049E4B0;
    self->f4 = 0;
    self->b8 = 0;
    self->b9 = 0;
    self->fC = 0;
    self->f10 = 0;
    self->sub = sub;
    return self;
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
extern "C" unsigned char fn_80400174(Stream* self) {
    self->fC = 0;
    self->f10 = 0;
    self->f14 = 0;
    self->f4 = 0;
    self->b8 = 0;
    self->b9 = self->sub->v1();
    return self->b9;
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
extern "C" long fn_8040036C(Stream* self) {
    return self->f10 ? self->f10 : (self->f10 = self->sub->v4());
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
