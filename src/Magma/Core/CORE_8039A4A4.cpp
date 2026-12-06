#include "mgm_mode_core.h"

// MSL basic_string (12 bytes, short-string optimisation): char (11 short chars) and the 16-bit wchar_t
// copy (5 short chars). Layout: docs/msl_cpp.md; reserve/do_replace follow include/std/string_members.h.
// long: w0 = cap | 0x80000000, w1 = size, w2 = data; short: byte0 = size (bit 7 clear), data at +1 (char) / +2 (16-bit).
struct Rep {
    union {
        struct {
            unsigned long isLong : 1;
            unsigned long cap : 31;
        } f;
        struct {
            unsigned char isLong : 1;
            unsigned char size : 7;
        } sf;
        unsigned long w0;
    };
    unsigned long w1;
    void* w2;
};
static inline const unsigned long& __min_ref(const unsigned long& a, const unsigned long& b) {
    return (b < a) ? b : a;
}
struct Tag {
    unsigned char c;
};

extern "C" void fn_802A5A10(void* p);
extern "C" void* fn_80400B98(void* pool);
extern "C" void* (*lbl_8054DA18)(unsigned long, unsigned long);
extern "C" void (*lbl_8054DA1C)(void*);
extern "C" unsigned short lbl_8054D7D8;
extern "C" unsigned short lbl_8054D7DA;
extern "C" char lbl_804487CC[];
extern "C" char lbl_804487F0[];
extern "C" char lbl_8044880C[];
extern "C" char __files[];
extern "C" unsigned char lbl_8053F444[0x1C];
extern "C" unsigned char lbl_8053F428[0x1C];
extern "C" unsigned char lbl_8053F40C[0x1C];
extern "C" unsigned char lbl_8053F3F0[0x1C];
extern "C" unsigned char lbl_8053F3D4[0x1C];
extern "C" unsigned char lbl_8053F3B8[0x1C];
extern "C" unsigned char lbl_8053F39C[0x1C];
extern "C" int fprintf(void* f, const char* fmt, ...);
extern "C" void abort(void);
extern "C" void* memmove(void* d, const void* s, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" int memcmp(const void* a, const void* b, unsigned long n);
extern "C" int fn_802B1A30(const unsigned short* a, const unsigned short* b, unsigned long n);
extern "C" void* fn_802B19F8(void* d, const void* s, unsigned long n);
extern "C" void* fn_802B1A00(void* d, const void* s, unsigned long n);
extern "C" void fn_803933D8(void* s);
extern "C" Rep* fn_80393778(Rep* self, unsigned long pos, unsigned long n1, const char* j1, const char* j2, Tag tag);
// NONMATCHING: 85.4% data pointer kept in r6 instead of r0
extern "C" void fn_8039A6DC(const Rep* s, char** data, unsigned long* size);
// NONMATCHING: 85.4% data pointer kept in r6 instead of r0
extern "C" void fn_8039A9B8(const Rep* s, unsigned short** data, unsigned long* size);
// NONMATCHING: 96.5% argument order of the error call; stack slot placement
extern "C" void fn_8039A55C(Rep* self, unsigned long res);
// NONMATCHING: 93.4% stack slot placement; size of the rounding path
extern "C" void fn_8039A828(Rep* self, unsigned long res);
// NONMATCHING: 85.6% in-place branch register allocation; tag temporaries
extern "C" Rep* fn_8039A9F0(Rep* self, unsigned long pos, unsigned long n1, const unsigned short* j1, const unsigned short* j2, Tag tag);
extern "C" void fn_8039A7A4(Rep* s);
extern "C" Rep* fn_8039A7C4(Rep* self, int del);
// NONMATCHING: 48.8% branch layout of the size getter (bne vs beq)
extern "C" unsigned long fn_8039B060(const Rep* s);
// NONMATCHING: 48.8% branch layout of the size getter (bne vs beq)
extern "C" unsigned long fn_8039B080(const Rep* s);

// ---- char ----
extern "C" void** fn_8039A4A4(Rep* s) {
    return &s->w2;
}

extern "C" void fn_8039A4AC(Rep* s, const Rep* v) {
    s->w2 = (void*)v->w0;
}

extern "C" int fn_8039A4B8(const Rep* s, const Rep* v) {
    return s->w2 == (void*)v->w0;
}

// NONMATCHING: 99.9% register allocation of the copy
extern "C" Rep* fn_8039A4D0(Rep* self, const Rep* src) {
    unsigned long w0 = src->w0;
    if (!(w0 >> 31)) {
        self->w0 = w0;
        self->w1 = src->w1;
        self->w2 = src->w2;
    } else {
        fn_803933D8(self);
        fn_8039A55C(self, src->w1);
        Tag tag;
        fn_80393778(self, 0, 0, (const char*)src->w2, (const char*)src->w2 + src->w1, tag);
    }
    return self;
}

extern "C" void fn_8039A55C(Rep* self, unsigned long res_arg) {
    if (res_arg > 0x7FFFFFFE) {
        fprintf(__files + 0xa0, lbl_804487CC);
        abort();
    }
    unsigned long was_long = self->f.isLong;
    unsigned long sz;
    unsigned long cap;
    if (!was_long) {
        cap = 11;
        sz = self->sf.size;
    } else {
        cap = self->f.cap;
        sz = self->w1;
    }
    if (res_arg < sz) {
        res_arg = sz;
    }
    res_arg = (res_arg + 1 <= 11) ? 11 : ((res_arg + 16) & ~15UL);
    if (res_arg != cap) {
        char* new_data;
        char* p;
        unsigned long now_long;
        if (res_arg == 11) {
            now_long = 0;
            new_data = (char*)self + 1;
            p = (char*)self->w2;
        } else {
            if (res_arg > cap) {
                new_data = (char*)lbl_8054DA18(res_arg, 0);
            } else {
                new_data = (char*)lbl_8054DA18(res_arg, 0);
                if (new_data == 0) {
                    return;
                }
            }
            now_long = 1;
            p = was_long ? (char*)self->w2 : (char*)self + 1;
        }
        memmove(new_data, p, sz);
        new_data[sz] = 0;
        if (was_long) {
            lbl_8054DA1C(p);
        }
        self->f.isLong = now_long;
        if (!now_long) {
            self->sf.size = sz;
        } else {
            self->f.cap = res_arg;
            self->w2 = new_data;
            self->w1 = sz;
        }
    }
}

extern "C" void fn_8039A6DC(const Rep* s, char** data, unsigned long* size) {
    if (!s->f.isLong) {
        *data = (char*)s + 1;
        *size = s->sf.size;
    } else {
        *data = (char*)s->w2;
        *size = s->w1;
    }
}

// NONMATCHING: 96.2% stack slot placement of the operands
extern "C" Rep* fn_8039AEE8(Rep* self, const Rep* a, const Rep* b) {
    fn_803933D8(self);
    unsigned long sa;
    char* da;
    fn_8039A6DC(a, &da, &sa);
    unsigned long sb;
    char* db;
    fn_8039A6DC(b, &db, &sb);
    fn_8039A55C(self, sa + sb);
    unsigned long sa2 = sa;
    char* db2 = db;
    unsigned long sb2 = sb;
    Tag t1;
    fn_80393778(self, 0, 0, da, da + sa2, t1);
    Tag t2;
    return fn_80393778(self, sa2, 0, db2, db2 + sb2, t2);
}

// NONMATCHING: 87.8% min() temporaries and stack slot placement
extern "C" int fn_8039ADDC(const Rep* a, const Rep* b) {
    unsigned long nb = fn_8039B080(b);
    unsigned long na = fn_8039B080(a);
    int r = (na == nb);
    if (r) {
        unsigned long sb;
        char* db;
        fn_8039A6DC(b, &db, &sb);
        unsigned long sbt = sb;
        unsigned long sa = fn_8039B080(a);
        unsigned long sa2;
        char* da;
        fn_8039A6DC(a, &da, &sa2);
        unsigned long t2 = sa2;
        unsigned long n = __min_ref(sa, t2);
        unsigned long nt = n;
        int c = memcmp(da, db, __min_ref(sbt, nt));
        if (c == 0) {
            c = (nt < sbt) ? -1 : (nt != sbt);
        }
        r = (c == 0);
    }
    return r;
}

extern "C" Rep* fn_8039A7C4(Rep* self, int del) {
    if (self) {
        if (self->f.isLong) {
            lbl_8054DA1C(self->w2);
        }
        if (del > 0) {
            fn_802A5A10(self);
        }
    }
    return self;
}

extern "C" unsigned long fn_8039B060(const Rep* s) {
    if (s->f.isLong) {
        return s->w1;
    }
    return s->sf.size;
}

extern "C" unsigned long fn_8039B080(const Rep* s) {
    if (s->f.isLong) {
        return s->w1;
    }
    return s->sf.size;
}

// ---- 16-bit (wchar_t) ----
// NONMATCHING: 99.9% register allocation of the copy
extern "C" Rep* fn_8039A714(Rep* self, const Rep* src) {
    unsigned long w0 = src->w0;
    if (!(w0 >> 31)) {
        self->w0 = w0;
        self->w1 = src->w1;
        self->w2 = src->w2;
    } else {
        fn_8039A7A4(self);
        fn_8039A828(self, src->w1);
        Tag tag;
        fn_8039A9F0(self, 0, 0, (const unsigned short*)src->w2, (const unsigned short*)src->w2 + src->w1, tag);
    }
    return self;
}

extern "C" void fn_8039A7A4(Rep* s) {
    unsigned long* w = (unsigned long*)s;
    for (int i = 0; i < 3; i++) {
        w[i] = 0;
    }
}

extern "C" void fn_8039A828(Rep* self, unsigned long res_arg) {
    if (res_arg > 0x7FFFFFFE) {
        fprintf(__files + 0xa0, lbl_804487CC);
        abort();
    }
    unsigned long was_long = self->f.isLong;
    unsigned long sz;
    unsigned long cap;
    if (!was_long) {
        cap = 5;
        sz = self->sf.size;
    } else {
        cap = self->f.cap;
        sz = self->w1;
    }
    if (res_arg < sz) {
        res_arg = sz;
    }
    res_arg = (res_arg + 1 <= 5) ? 5 : ((res_arg + 8) & ~7UL);
    if (res_arg != cap) {
        unsigned short* new_data;
        unsigned short* p;
        unsigned long now_long;
        if (res_arg == 5) {
            now_long = 0;
            new_data = (unsigned short*)((char*)self + 2);
            p = (unsigned short*)self->w2;
        } else {
            if (res_arg > cap) {
                new_data = (unsigned short*)lbl_8054DA18(res_arg * 2, 0);
            } else {
                new_data = (unsigned short*)lbl_8054DA18(res_arg * 2, 0);
                if (new_data == 0) {
                    return;
                }
            }
            now_long = 1;
            p = was_long ? (unsigned short*)self->w2 : (unsigned short*)((char*)self + 2);
        }
        memmove(new_data, p, sz * 2);
        new_data[sz] = 0;
        if (was_long) {
            lbl_8054DA1C(p);
        }
        self->f.isLong = now_long;
        if (!now_long) {
            self->sf.size = sz;
        } else {
            self->f.cap = res_arg;
            self->w2 = new_data;
            self->w1 = sz;
        }
    }
}

extern "C" void fn_8039A9B8(const Rep* s, unsigned short** data, unsigned long* size) {
    if (!s->f.isLong) {
        *data = (unsigned short*)((char*)s + 2);
        *size = s->sf.size;
    } else {
        *data = (unsigned short*)s->w2;
        *size = s->w1;
    }
}

extern "C" Rep* fn_8039A9F0(Rep* self, unsigned long pos, unsigned long n1, const unsigned short* j1, const unsigned short* j2, Tag tag) {
    unsigned long was_long = self->f.isLong;
    unsigned short* p;
    unsigned long sz;
    unsigned long cap;
    if (!was_long) {
        p = (unsigned short*)((char*)self + 2);
        cap = 5;
        sz = self->sf.size;
    } else {
        p = (unsigned short*)self->w2;
        cap = self->f.cap;
        sz = self->w1;
    }
    if (pos > sz) {
        fprintf(__files + 0xa0, lbl_804487F0);
        abort();
    }
    unsigned long rem = sz - pos;
    unsigned long rlen = (rem < n1) ? rem : n1;
    unsigned long n2 = j2 - j1;
    if (n2 > 0x7FFFFFFE || sz - rlen > 0x7FFFFFFE - n2) {
        fprintf(__files + 0xa0, lbl_8044880C);
        abort();
    }
    unsigned long new_sz = n2 + (sz - rlen);
    unsigned long tail = sz - (pos + rlen);
    if (new_sz >= cap) {
        cap = (cap + 7) & ~7UL;
        while (cap < new_sz + 1) {
            cap = (cap * 2 + 7) & ~7UL;
        }
        unsigned short* nd = (unsigned short*)lbl_8054DA18(cap * 2, 0);
        if (pos != 0) {
            fn_802B19F8(nd, p, pos);
        }
        unsigned short* d = nd + pos;
        memmove(d, j1, ((const char*)j2 - (const char*)j1) / 2 * 2);
        if (tail != 0) {
            fn_802B19F8(d + n2, p + pos + rlen, tail);
        }
        nd[new_sz] = lbl_8054D7D8;
        if (was_long) {
            lbl_8054DA1C(p);
        } else {
            self->f.isLong = 1;
        }
        self->f.cap = cap;
        self->w2 = nd;
        self->w1 = new_sz;
    } else {
        Rep tmp;
        fn_8039A7A4(&tmp);
        if (tail != 0 && p + pos + n2 < j2 && j2 <= p + sz) {
            unsigned long tsz = fn_8039B060(&tmp);
            Tag t;
            fn_8039A9F0(&tmp, 0, tsz, j1, j2, t);
            unsigned short* t1;
            unsigned long junk;
            fn_8039A9B8(&tmp, &t1, &junk);
            j1 = t1;
        }
        if (tail != 0) {
            fn_802B1A00(p + pos + n2, p + pos + rlen, tail);
        }
        fn_802B1A00(p + pos, j1, n2);
        p[new_sz] = lbl_8054D7DA;
        if (!was_long) {
            self->sf.size = new_sz;
        } else {
            self->w1 = new_sz;
        }
        fn_8039A7C4(&tmp, -1);
    }
    return self;
}

// NONMATCHING: 87.8% min() temporaries and stack slot placement
extern "C" int fn_8039ACD0(const Rep* a, const Rep* b) {
    unsigned long nb = fn_8039B060(b);
    unsigned long na = fn_8039B060(a);
    int r = (na == nb);
    if (r) {
        unsigned long sb;
        unsigned short* db;
        fn_8039A9B8(b, &db, &sb);
        unsigned long sbt = sb;
        unsigned long sa = fn_8039B060(a);
        unsigned long sa2;
        unsigned short* da;
        fn_8039A9B8(a, &da, &sa2);
        unsigned long t2 = sa2;
        unsigned long n = __min_ref(sa, t2);
        unsigned long nt = n;
        int c = fn_802B1A30(da, db, __min_ref(sbt, nt));
        if (c == 0) {
            c = (nt < sbt) ? -1 : (nt != sbt);
        }
        r = (c == 0);
    }
    return r;
}

// NONMATCHING: 96.1% stack slot placement of the operands
extern "C" Rep* fn_8039AFA0(Rep* self, const Rep* a, const Rep* b) {
    fn_8039A7A4(self);
    unsigned long sa;
    unsigned short* da;
    fn_8039A9B8(a, &da, &sa);
    unsigned long sb;
    unsigned short* db;
    fn_8039A9B8(b, &db, &sb);
    fn_8039A828(self, sa + sb);
    unsigned long sa2 = sa;
    unsigned short* db2 = db;
    unsigned long sb2 = sb;
    Tag t1;
    fn_8039A9F0(self, 0, 0, da, da + sa2, t1);
    Tag t2;
    return fn_8039A9F0(self, sa2, 0, db2, db2 + sb2, t2);
}

// ---- class-specific operator new over a fixed-size pool (flag at +8), else the Magma allocator ----
extern "C" void* fn_8039B0A0(unsigned long sz) {
    if (lbl_8053F444[8]) {
        return fn_80400B98(lbl_8053F444);
    }
    return lbl_8054DA18(sz, 0);
}

extern "C" void* fn_8039B0CC(unsigned long sz) {
    if (lbl_8053F428[8]) {
        return fn_80400B98(lbl_8053F428);
    }
    return lbl_8054DA18(sz, 0);
}

extern "C" void* fn_8039B0F8(unsigned long sz) {
    if (lbl_8053F40C[8]) {
        return fn_80400B98(lbl_8053F40C);
    }
    return lbl_8054DA18(sz, 0);
}

extern "C" void* fn_8039B124(unsigned long sz) {
    if (lbl_8053F3F0[8]) {
        return fn_80400B98(lbl_8053F3F0);
    }
    return lbl_8054DA18(sz, 0);
}

extern "C" void* fn_8039B150(unsigned long sz) {
    if (lbl_8053F3D4[8]) {
        return fn_80400B98(lbl_8053F3D4);
    }
    return lbl_8054DA18(sz, 0);
}

extern "C" void* fn_8039B17C(unsigned long sz) {
    if (lbl_8053F3B8[8]) {
        return fn_80400B98(lbl_8053F3B8);
    }
    return lbl_8054DA18(sz, 0);
}

extern "C" void* fn_8039B1A8(unsigned long sz) {
    if (lbl_8053F39C[8]) {
        return fn_80400B98(lbl_8053F39C);
    }
    return lbl_8054DA18(sz, 0);
}
