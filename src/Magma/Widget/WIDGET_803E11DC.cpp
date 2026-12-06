// Magma widget TU (packet D0699), 0x803E11DC-0x803E2438, speed mode (default "magma" profile, no mode include).
// The speed code saves registers with separate stw/_savegpr (no stmw): the profile's -use_lmw_stmw on gives stmw,
// so the pragma turns it off for this file (see the report to the lead).
#pragma use_lmw_stmw off
// Debug printf into an 8 KB static buffer, MSL basic_string helpers (narrow and 16-bit, the shared Rep layout
// of CORE_8039A4A4.cpp: find_last_of, replace, assign), keyed lookups in a static table, the widget-list walks
// over the Magma manager vector and small object-copy wrappers.

// MSL basic_string (12 bytes, short-string optimisation), same layout as CORE_8039A4A4.cpp.
// long: w0 = cap | 0x80000000, w1 = size, w2 = data; short: byte0 = size, data at +1 (char) / +2 (16-bit).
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

struct Tag {
    unsigned char c;
};

// CodeWarrior va_list (MSL stdarg.h layout) filled by the __builtin_va_info intrinsic.
struct STD_va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
};
typedef STD_va_list_struct STD_va_list[1];

static inline const unsigned long& __min_ref(const unsigned long& a, const unsigned long& b) {
    return (b < a) ? b : a;
}

// keyed table entry {value, name} and group {count, entries} (19 groups at lbl_80448EA8)
struct KeyEnt { long val; const char* name; };

// virtual slot access: byte offset of the function inside the vtable (two header words before the first)
#define VFN(obj, off) (((void**)(*(void***)(obj)))[(off) / 4])

extern char lbl_80544978[];                        // 8 KB debug print buffer
extern char lbl_8049BC98[];                        // string table (literals at +0x10 / +0x12 / +0x1C)
extern char lbl_80448EA8[];                        // keyed table: {count, entries} groups of 8 bytes
extern unsigned long lbl_80551178;                 // sdata2 word passed to the vtable call of the source
extern unsigned char lbl_8054D990;                 // flag byte: wide assign path
extern char* lbl_8054EB10;                         // Magma manager singleton (widget vector at +0x80)
extern char __files[];                             // MSL file table (stderr at +0xA0)
extern unsigned short lbl_8054D992, lbl_8054D994;   // wide NUL constants
extern unsigned long lbl_80544948;                  // allocator tag
extern void* (*lbl_8054DA18)(unsigned long, unsigned long);   // allocator
extern void (*lbl_8054DA1C)(void*);                // delete hook

extern "C" {
int vsnprintf(char* s, unsigned long n, const char* fmt, void* ap);
int fprintf(void* stream, const char* fmt, ...);
void abort();
unsigned long strlen(const char* s);
int stricmp(const char* a, const char* b);
void* fn_80393778(Rep* self, unsigned long pos, unsigned long cnt, const void* first, const void* last, Tag* c);
void fn_8039A828(Rep* self, unsigned long n);
void fn_8039A55C(Rep* self, unsigned long res);
void fn_8039A7C4(Rep* self, long del);
void fn_8039A714(void* self, const void* src);
void fn_803B311C(void* self, const unsigned short* p);
void fn_803D6BA0(void* it, void* t);
void* fn_803D6B5C(void* it);
void fn_803DC7F0(void* w);
void* fn_803D6B4C(void* it);
long fn_803D6B74(void* it);
void* fn_803AA378(void* holder, long idx);
long fn_803AA370(void* holder);
void fn_803ADB0C(void** out, void* src, unsigned long idx);
void fn_80404504(unsigned long* key, const char* name);
void fn_8040117C(void* a, void* b);
void fn_803E32F4(void* self, void* dst, unsigned long x, unsigned long y);
void* fn_803AE1A4(void* a, void* b, void* c);
void* fn_803C9F64(void* a, void* b, void* c);
void* fn_803AE264(void* a, void* b);
void* fn_803AE30C(void* a, void* b);
void* fn_803D9354(void* w, void* b);
long fn_803C9FD0(void* a, void* b);
void fn_803E16B8(Rep* self, unsigned long pos, unsigned long n1, unsigned long n2, unsigned short c);
void fn_803B3364(unsigned short* dst, unsigned short* src, long n);
Rep* fn_803E15EC(Rep* self, const Rep* src, unsigned long pos, unsigned long n, const void* extra);
void fn_803E1D50(Rep* self, unsigned long pos1, unsigned long n1, const Rep* src, unsigned long pos2, unsigned long n2);
long fn_803E1CB0(Rep* self, const char* s, unsigned long pos, unsigned long n);
long fn_803E1514(Rep* self, const char* s, long pos);
Rep* fn_803E14A4(Rep* self, unsigned long n, unsigned short c);
}

// 0x803E11DC: debug printf into lbl_80544978 (vsnprintf, last byte cleared)
extern "C" void fn_803E11DC(const char* fmt, ...) {
    STD_va_list ap;
    __builtin_va_info(&ap);
    vsnprintf(lbl_80544978, 0x2000, fmt, &ap[0]);
    lbl_80544978[0x1fff] = 0;
}

// 0x803E1284: tail call of 0x803E15EC (the source is passed a second time)
extern "C" Rep* fn_803E1284(Rep* self, const Rep* src, unsigned long pos, unsigned long n) {
    return fn_803E15EC(self, src, pos, n, src);
}

// 0x803E128C: pointer to the text after the last character found by fn_803E1514 (or a default)
extern "C" const char* fn_803E128C(Rep* self) {
    unsigned long i = fn_803E1514(self, lbl_8049BC98 + 0x10, -1);
    if (i == 0xFFFFFFFF) return lbl_8049BC98 + 0x12;
    char* data;
    if ((self->w0 >> 31) == 0) { data = (char*)self + 1; } else { data = (char*)self->w2; }
    return data + i + 1;
}

// 0x803E1308: wide string assign from a narrow C string (each byte widened to 16 bits)
// NONMATCHING: 90.0% loop register allocation (offset and base pointer)
extern "C" void fn_803E1308(Rep* self, const char* s) {
    unsigned long n = strlen(s);
    fn_803E14A4(self, n, 0);
    unsigned long off = 0;
    char* short_data = (char*)self + 2;
    for (unsigned long i = 0; i < n; i++) {
        char ch = s[i];
        unsigned short c = (unsigned char)ch;
        char* base;
        if (!(self->w0 >> 31)) {
            base = short_data;
        } else {
            base = (char*)self->w2;
        }
        *(unsigned short*)(base + off) = c;
        off += 2;
    }
}

// 0x803E13AC: wide string from a 16-bit C string (copy through a temporary)
// NONMATCHING: 91.1% loop register allocation in the 16-bit copy
extern "C" void fn_803E13AC(Rep* out, const unsigned short* s) {
    if (lbl_8054D990) {
        Rep t;
        fn_803B311C(&t, s);
        fn_8039A714(out, &t);
        fn_8039A7C4(&t, 0);
    } else {
        unsigned long n = 0;
        for (const unsigned short* p = s; *p; p++) n++;
        Rep t;
        fn_803E14A4(&t, n, 0);
        unsigned long off = 0;
        char* short_data = (char*)&t + 2;
        for (unsigned long i = 0; i < n; i++) {
            unsigned short c = s[i];
            char* base;
            if (!(t.w0 >> 31)) {
                base = short_data;
            } else {
                base = (char*)t.w2;
            }
            *(unsigned short*)(base + off) = c;
            off += 2;
        }
        fn_8039A714(out, &t);
        fn_8039A7C4(&t, 0);
    }
}

// 0x803E14A4: assign(n copies of c) (clear, reserve, replace)
extern "C" Rep* fn_803E14A4(Rep* self, unsigned long n, unsigned short c) {
    self->w0 = 0;
    self->w1 = 0;
    self->w2 = 0;
    fn_8039A828(self, n);
    fn_803E16B8(self, 0, 0, n, c);
    return self;
}

// 0x803E1514: find_last_of(s, pos) with the length of s
extern "C" long fn_803E1514(Rep* self, const char* s, long pos) {
    return fn_803E1CB0(self, s, pos, strlen(s));
}

// 0x803E1570: replace the range of a wide string with the narrow C string s (tag by value)
// NONMATCHING: 99.7% register allocation of the tag copy
extern "C" void fn_803E1570(Rep* self, unsigned long pos, unsigned long cnt, const char* s, Tag tag) {
    Tag t = tag;
    unsigned long len = strlen(s);
    fn_80393778(self, pos, cnt, s, s + len, &t);
}

// 0x803E15EC: assign(src, pos, n) of a narrow string (substring copy)
extern "C" Rep* fn_803E15EC(Rep* self, const Rep* src, unsigned long pos, unsigned long n, const void* extra) {
    self->w0 = 0;
    self->w1 = 0;
    self->w2 = 0;
    unsigned long len;
    if ((src->w0 >> 31) == 0) {
        len = src->sf.size;
    } else {
        len = src->w1;
    }
    unsigned long count;
    if (pos <= len) {
        unsigned long rem = len - pos;
        count = __min_ref(n, rem);
    } else {
        count = 0;
    }
    fn_8039A55C(self, count);
    fn_803E1D50(self, 0, 0, src, pos, n);
    return self;
}

// 0x803E16B8: MSL basic_string<wchar_t>::replace(pos, n1, n2 copies of c) on the 16-bit Rep (do_replace)
// NONMATCHING: 59.0% the original's 8x-unrolled copy loops keep a mr/addi pointer temporary per copy (~400 bytes more code); pointer-folded loops here (same logic)
// (same logic: range checks, grow to the next 8-aligned capacity with the allocator lbl_8054DA18, prefix/fill/tail
// copies, free the old block through lbl_8054DA1C, in-place memmove fn_803B3364 otherwise)
extern "C" void fn_803E16B8(Rep* self, unsigned long pos, unsigned long n1, unsigned long n2, unsigned short c) {
    bool isLong = (self->w0 >> 31) != 0;
    unsigned short* data;
    unsigned long len;
    unsigned long cap;
    if (!isLong) {
        data = (unsigned short*)((char*)self + 2);
        len = self->sf.size;
        cap = 5;
    } else {
        data = (unsigned short*)self->w2;
        len = self->w1;
        cap = self->w0 & 0x7FFFFFFF;
    }
    if (pos > len) {
        const char* fmt = lbl_8049BC98 + 0x1C;
        fprintf((void*)(__files + 0xa0), fmt);
        abort();
    }
    unsigned long rlen = len - pos;
    unsigned long m1 = (rlen < n1) ? rlen : n1;
    if (n2 > 0x7FFFFFFE || (len - m1) > 0x7FFFFFFE - n2) {
        const char* fmt2 = lbl_8049BC98 + 0x37;
        fprintf((void*)(__files + 0xa0), fmt2);
        abort();
    }
    unsigned long newlen = len - m1 + n2;
    unsigned long tail = len - (pos + m1);
    if (newlen >= cap) {
        unsigned long newcap = (cap + 7) & ~7UL;
        while (newcap < newlen + 1) newcap = (newcap * 2 + 7) & ~7UL;
        unsigned short* nd = (unsigned short*)lbl_8054DA18(newcap * 2, lbl_80544948);
        unsigned short* d = nd;
        unsigned short* sp = data;
        for (unsigned long i = 0; i < pos; i++) *d++ = *sp++;
        for (unsigned long i = 0; i < n2; i++) *d++ = c;
        sp = data + pos + m1;
        for (unsigned long i = 0; i < tail; i++) *d++ = *sp++;
        nd[newlen] = lbl_8054D992;
        if (isLong) {
            lbl_8054DA1C(data);
        } else {
            self->w0 |= 0x80000000;
        }
        self->w2 = nd;
        self->w1 = newlen;
        self->w0 = (self->w0 & ~0x7FFFFFFF) | (newcap & 0x7FFFFFFF);
    } else {
        if (tail != 0) fn_803B3364(data + pos + n2, data + pos + m1, tail);
        for (unsigned long i = 0; i < n2; i++) data[pos + i] = c;
        data[newlen] = lbl_8054D994;
        if (!isLong) {
            unsigned char* b0 = (unsigned char*)self;
            *b0 = (unsigned char)((*b0 & 0x80) | (newlen & 0x7F));
        } else {
            self->w1 = newlen;
        }
    }
}

// 0x803E1CB0: find_last_of(s, pos, n) over a narrow string (returns -1 if absent)
// NONMATCHING: 95.0% two extra nops at the loop heads
extern "C" long fn_803E1CB0(Rep* self, const char* s, unsigned long pos, unsigned long n) {
    unsigned long len;
    char* data;
    if (!(self->w0 >> 31)) {
        data = (char*)self + 1;
        len = self->sf.size;
    } else {
        data = (char*)self->w2;
        len = self->w1;
    }
    if (len != 0 && n != 0) {
        unsigned long last = len - 1;
        if (pos > last) pos = last;
        char* p = data + pos + 1;
        while (p > data) {
            p--;
            const char* q = s;
            for (unsigned long k = 0; k < n; k++, q++) {
                if (*p == *q) return (long)(p - data);
            }
        }
    }
    return -1;
}

// 0x803E1D50: replace(pos1, n1, src, pos2, n2) of a narrow string
// NONMATCHING: 96.2% fprintf argument order and tag copy placement
extern "C" void fn_803E1D50(Rep* self, unsigned long pos1, unsigned long n1, const Rep* src, unsigned long pos2, unsigned long n2) {
    unsigned long len;
    char* data;
    if (!(src->w0 >> 31)) {
        data = (char*)src + 1;
        len = src->sf.size;
    } else {
        data = (char*)src->w2;
        len = src->w1;
    }
    if (pos2 > len) {
        fprintf((void*)(__files + 0xa0), lbl_8049BC98 + 0x1c);
        abort();
    }
    char* first = data + pos2;
    unsigned long rem = len - pos2;
    n2 = __min_ref(n2, rem);
    Tag tag2;
    Tag tag = tag2;
    fn_80393778(self, pos1, n1, first, first + n2, &tag);
}

// 0x803E1E30: iterate the child list of a holder and release each element
extern "C" void fn_803E1E30(void* self) {
    unsigned char it[8];
    fn_803D6BA0(it, self);
    while (!fn_803D6B74(it)) {
        fn_803DC7F0(fn_803D6B5C(it));
        fn_803D6B4C(it);
    }
}

// 0x803E1E80: the first widget of the manager vector (or self) that the object o reports
// NONMATCHING: 99.4% register allocation in the vector walk
extern "C" void* fn_803E1E80(void* self, void* o) {
    if (self) {
        if (((void* (*)(void*))VFN(o, 0x28))(o) == self) return self;
    }
    char* h = lbl_8054EB10 + 0x80;
    for (long i = 0; i < fn_803AA370(h); i++) {
        void* p = fn_803AA378(h, i);
        if (p != self) {
            if (((void* (*)(void*))VFN(o, 0x28))(o) == p) return p;
        }
    }
    return 0;
}

// 0x803E1F44: remove o from the list of self (or of the manager vector elements), releasing the nodes
// visited; returns the owner or 0
// NONMATCHING: 92.3% register allocation of the flag and loop counters
extern "C" void* fn_803E1F44(void* self, void* o) {
    if (self) {
        long found = 0;
        for (long i = 0; i < *(long*)((char*)self + 0x2c); i++) {
            void* tmp;
            fn_803ADB0C(&tmp, self, i);
            char* t = (char*)tmp;
            long same = (tmp == o);
            if (tmp) {
                long rc = *(long*)(t + 0x10);
                if (rc <= 1) {
                    char* sub = t + 0xc;
                    if (sub) ((void (*)(void*, long))VFN(sub, 0x8))(sub, 1);
                } else {
                    *(long*)(t + 0x10) = rc - 1;
                }
            }
            if (same) {
                found = 1;
                break;
            }
        }
        if (found) return self;
    }
    char* h = lbl_8054EB10 + 0x80;
    for (long k = 0; k < fn_803AA370(h); k++) {
        void* p = fn_803AA378(h, k);
        if (p != self) {
            long found2 = 0;
            for (long j = 0; j < *(long*)((char*)p + 0x2c); j++) {
                void* tmp;
                fn_803ADB0C(&tmp, p, j);
                char* t = (char*)tmp;
                long same = (tmp == o);
                if (tmp) {
                    long rc = *(long*)(t + 0x10);
                    if (rc <= 1) {
                        char* sub = t + 0xc;
                        ((void (*)(void*, long))VFN(sub, 0x8))(sub, 1);
                    } else {
                        *(long*)(t + 0x10) = rc - 1;
                    }
                }
                if (same) {
                    found2 = 1;
                    break;
                }
            }
            if (found2) return p;
        }
    }
    return 0;
}

// 0x803E20F8: same search as fn_803E1E80 (second copy of the TU's helper)
// NONMATCHING: 99.4% register allocation in the vector walk
extern "C" void* fn_803E20F8(void* self, void* o) {
    if (self) {
        if (((void* (*)(void*))VFN(o, 0x28))(o) == self) return self;
    }
    char* h = lbl_8054EB10 + 0x80;
    for (long i = 0; i < fn_803AA370(h); i++) {
        void* p = fn_803AA378(h, i);
        if (p != self) {
            if (((void* (*)(void*))VFN(o, 0x28))(o) == p) return p;
        }
    }
    return 0;
}

// 0x803E21BC: value of the entry named `name` in table group idx (-1 if absent)
// NONMATCHING: 96.9% register allocation in the table walk
extern "C" long fn_803E21BC(unsigned long idx, const char* name) {
    char* base = lbl_80448EA8;
    long n = *(long*)(base + idx * 8);
    KeyEnt* e = *(KeyEnt**)(base + idx * 8 + 4);
    for (long i = 0; i < n; i++, e++) {
        if (stricmp(name, e->name) == 0) return e->val;
    }
    return -1;
}

// 0x803E224C: tail call of 0x8040117C
extern "C" void fn_803E224C(void* a, void* b) {
    fn_8040117C(a, b);
}

// 0x803E2250: copy the key of the name held by self into dst+8
extern "C" void fn_803E2250(Rep* self, void* dst, unsigned long a, unsigned long b) {
    fn_803E32F4(self, dst, b, a);
    unsigned long key;
    const char* name;
    if ((self->w0 >> 31) == 0) { name = (const char*)self + 1; } else { name = (const char*)self->w2; }
    fn_80404504(&key, name);
    *(unsigned long*)((char*)dst + 8) = key;
}

// 0x803E22C0 / 0x803E22FC / 0x803E2338 / 0x803E2400: store the result of a three-argument lookup in *out
extern "C" void fn_803E22C0(void** out, void* a, void* b, void* c) {
    *out = fn_803AE1A4(a, b, c);
}

extern "C" void fn_803E22FC(void** out, void* a, void* b, void* c) {
    *out = fn_803C9F64(a, b, c);
}

extern "C" void fn_803E2338(void** out, void* a, void* b) {
    *out = fn_803AE264(a, b);
}

// 0x803E2370: the object's own lookup (vtable slot 0x10) or the static lookup
// NONMATCHING: 99.6% register allocation of the result
extern "C" void fn_803E2370(void** out, void* a, void* b) {
    void* r;
    if (a) {
        r = ((void* (*)(void*, unsigned long))VFN(a, 0x10))(a, lbl_80551178);
    } else {
        r = 0;
    }
    if (r) {
        *out = fn_803D9354(r, b);
    } else {
        *out = (void*)fn_803C9FD0(a, b);
    }
}

extern "C" void fn_803E2400(void** out, void* a, void* b) {
    *out = fn_803AE30C(a, b);
}

