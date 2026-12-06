// Magma widget TU at 0x803C8178 (packet D0662): field accessors, a scalar deleting destructor, singleton-style
// object creators, a flag setter, a short-rect compare/copy, and a flag-mask query. Magma speed mode = the default
// "magma" profile (no extra header).

struct Rect4 { short a, b, c, d; };                // 8 bytes at object +8

struct IUnk {                                      // virtual getter in slot 3 (offset 0x14)
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* Get(unsigned long id);
};

struct IByteSrc {                                  // virtual getter in slot 8 (offset 0x28)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
};

struct IRectSrc {                                  // virtual rect getter in slot 19 (offset 0x54)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void GetRect(short* out);
};

extern char lbl_80542300[0x1E4];                   // table of the TU (see WIDGET_803C87F4.cpp)
extern unsigned char lbl_8053F428[];               // singleton object (0xC bytes) of fn_803C81E4
extern unsigned char lbl_805424F0[0x1C];           // singleton object of fn_803C8F28 (sister TU)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497400[], lbl_8049A758[];
extern unsigned long lbl_805510E4, lbl_80551228;   // class ids
extern unsigned char lbl_8055128C;
extern void* (*lbl_8054DA18)(unsigned long, long); // operator new hook
extern void (*lbl_8054DA1C)(void*);                // operator delete hook

extern "C" {
void fn_802A5A10(void* p);                         // operator delete
void* fn_80400B98();                               // singleton object getter
unsigned long fn_8040326C(unsigned long, unsigned long);
void fn_803EFF80(void* self, long a);
long fn_80400FC8(void* self, void* obj);
void fn_80400E64(void* self, void* obj);
void fn_803C8874(void* self, void* out, void* src);
}

// 0x803C8178: returns the word at +4
extern "C" void* fn_803C8178(void* self) { return ((void**)self)[1]; }

// 0x803C8180: stores the word at +4
extern "C" void fn_803C8180(void* self, void* v) { ((void**)self)[1] = v; }

// 0x803C8188: scalar deleting destructor (no base step)
extern "C" void* fn_803C8188(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803C81CC / 0x803C81D8: address of the TU table
extern "C" void* fn_803C81CC() { return lbl_80542300; }
extern "C" void* fn_803C81D8() { return lbl_80542300; }

// 0x803C81E4: out = new/singleton object (0xC bytes: vptr, refcount, flag from src+0x10 bit 7); refcount++ on result
extern "C" void fn_803C81E4(void** out, unsigned char* src) {
    void* o;
    if (lbl_8053F428[8] != 0) {
        o = fn_80400B98();
    } else {
        o = lbl_8054DA18(0xc, 0);
    }
    if (o) {
        unsigned long bit = (src[0x10] >> 7) & 1;
        void** w = (void**)o;
        w[0] = lbl_80497488;
        w[1] = 0;
        w[0] = lbl_8049C9E0;
        w[0] = lbl_80497400;
        ((unsigned char*)o)[8] = (unsigned char)bit;
    }
    *out = o;
    if (o) {
        unsigned long* rc = (unsigned long*)o;
        rc[1] = rc[1] + 1;
    }
}

// 0x803C82A0: out = new/singleton object (0x10 bytes) filled with a rect from src->GetRect(); refcount++ on result
extern "C" void fn_803C82A0(void** out, IRectSrc* src) {
    short tmp[4];
    tmp[0] = 0; tmp[1] = 0; tmp[2] = 0; tmp[3] = 0;
    src->GetRect(tmp);
    void* o;
    if (lbl_805424F0[8] != 0) {
        o = fn_80400B98();
    } else {
        o = lbl_8054DA18(0x10, 0);
    }
    if (o) {
        void** w = (void**)o;
        w[0] = lbl_80497488;
        w[1] = 0;
        w[0] = lbl_8049C9E0;
        w[0] = lbl_8049A758;
        short* s = (short*)o;
        s[4] = tmp[0]; s[5] = tmp[1]; s[6] = tmp[2]; s[7] = tmp[3];
    }
    *out = o;
    if (o) {
        unsigned long* rc = (unsigned long*)o;
        rc[1] = rc[1] + 1;
    }
}

struct FlagTop { unsigned char top : 1; unsigned char rest : 7; };

// 0x803C8390: flag bit 0x80 at +0x10 set from the byte that src->v8() points to (or lbl_8055128C if null)
extern "C" void fn_803C8390(unsigned char* self, IByteSrc* src) {
    unsigned char* p = (unsigned char*)src->v8();
    unsigned char v;
    if (p == 0) {
        v = lbl_8055128C;
    } else {
        v = *p;
    }
    ((FlagTop*)(self + 0x10))->top = v;
}

// 0x803C83EC: returns the word at +8
extern "C" void* fn_803C83EC(void* self) { return ((void**)self)[2]; }

// 0x803C83F4: mask m = fn_8040326C(arg[1], arg[2]); mode 1 sets it in self+0xC, modes 2 and 5 clear it
extern "C" void fn_803C83F4(unsigned long* self, unsigned long* arg, long mode) {
    if (self) {
        unsigned long m = fn_8040326C(arg[1], arg[2]);
        switch (mode) {
        case 1: self[3] |= m; break;
        case 2: self[3] &= ~m; break;
        case 5: self[3] &= ~m; break;
        }
    }
}

// NONMATCHING: 99.7% the original materialises the result 1 before the mask test (branch and register order differ)
// 0x803C8484: 0 if self is null or the mask is 0, 1 if the mask hits self+0xC, else 4
extern "C" long fn_803C8484(unsigned long* self, unsigned long* arg) {
    if (self) {
        unsigned long m = fn_8040326C(arg[1], arg[2]);
        if (m == 0) return 0;
        return (m & self[3]) ? 1 : 4;
    }
    return 0;
}

// 0x803C84F0: scalar deleting destructor (pool release via fn_80400FC8/fn_80400E64, else the delete hook)
extern "C" void* fn_803C84F0(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_805424F0, self)) {
                fn_80400E64(lbl_805424F0, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x803C8584: 1 if the four shorts at self+8 equal q[0..3], else 0
extern "C" long fn_803C8584(void* self, short* q) {
    short* s = (short*)self;
    long r = 0;
    if (s[4] == q[0] && s[5] == q[1] && s[6] == q[2] && s[7] == q[3]) r = 1;
    return r;
}

// 0x803C85D4: copies four shorts from src into dst+8
extern "C" void fn_803C85D4(void* dst, short* src) {
    short* d = (short*)dst;
    d[4] = src[0]; d[5] = src[1]; d[6] = src[2]; d[7] = src[3];
}

// 0x803C85F8: address of +8
extern "C" void* fn_803C85F8(void* self) { return (char*)self + 8; }

// 0x803C8600: class id (lbl_805510E4)
extern "C" unsigned long fn_803C8600() { return lbl_805510E4; }

// 0x803C8608: copies the rect of src into self+8 through a temporary (the first argument of fn_803C8874 is discarded)
extern "C" void fn_803C8608(void* self, void* src) {
    Rect4 tmp;
    fn_803C8874(&tmp, (char*)self + 8, src);
}

// 0x803C8638: out = new/singleton object (0x10 bytes) filled from the four shorts at src+8; refcount++ on result
extern "C" void fn_803C8638(void** out, short* src) {
    void* o;
    if (lbl_805424F0[8] != 0) {
        o = fn_80400B98();
    } else {
        o = lbl_8054DA18(0x10, 0);
    }
    if (o) {
        void** w = (void**)o;
        w[0] = lbl_80497488;
        w[1] = 0;
        w[0] = lbl_8049C9E0;
        w[0] = lbl_8049A758;
        short* s = (short*)o;
        s[4] = src[4]; s[5] = src[5]; s[6] = src[6]; s[7] = src[7];
    }
    *out = o;
    if (o) {
        unsigned long* rc = (unsigned long*)o;
        rc[1] = rc[1] + 1;
    }
}

// 0x803C8708: 1 if other->Get(lbl_805510E4) has the same four shorts at +8 as self, 0 otherwise
extern "C" long fn_803C8708(void* self, IUnk* other) {
    void* p = other ? other->Get(lbl_805510E4) : 0;
    if (p == 0) return 0;
    short* q = (short*)p;
    short* s = (short*)self;
    long r = 0;
    if (q[4] == s[4] && q[5] == s[5] && q[6] == s[6] && q[7] == s[7]) r = 1;
    return r;
}

// 0x803C87B4: self if id is lbl_805510E4 or lbl_80551228, else 0
extern "C" void* fn_803C87B4(void* self, unsigned long id) {
    if (id == lbl_805510E4) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803C87D4: same as fn_803C87B4 (second copy in the TU)
extern "C" void* fn_803C87D4(void* self, unsigned long id) {
    if (id == lbl_805510E4) return self;
    if (id == lbl_80551228) return self;
    return 0;
}
