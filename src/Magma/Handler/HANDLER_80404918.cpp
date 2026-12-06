// Magma handler/text layout (packet D0745): 0x80404918-0x80405B9C, speed mode (default "magma" profile).
// Strings: Magma wide strings (MSL basic_string<wchar_t> layout): byte 0 bit 7 = heap flag; SSO length =
// byte0 & 0x7f with the data at +2; heap length at +4 and heap pointer at +8.

extern void* lbl_8054EB28;                    // global text state: count at +0xa4, colour stack at +0xa8, viewport shorts +0x9c/+0x9e
extern void* lbl_8054EB10;                    // global object with a callback pointer at +0x9c
extern void (*lbl_8054DA1C)(void*);           // Magma delete hook
extern float lbl_80551368;                    // float constant
extern char lbl_8049E660[];                   // literal table ("..." at +0, " " at +4)
extern char lbl_8049E6C0[];                   // vtable of the class built by fn_8040593C / fn_80405980
extern char lbl_8054A7D8[];                   // subobject of the global object (fn_80400FC8 / fn_80400E64)

#define WS_HEAP(s) ((*(unsigned long*)(s)) >> 31)
#define WS_LEN(s) (!WS_HEAP(s) ? (((unsigned char*)(s))[0] & 0x7f) : *(long*)((unsigned char*)(s) + 4))
#define WS_DATA(s) (!WS_HEAP(s) ? (unsigned short*)((unsigned char*)(s) + 2) : *(unsigned short**)((unsigned char*)(s) + 8))
#define VFN(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))

// break-candidate record of the word wrap (fn_80404F70)
struct Brk {
    short s0;           // +0
    short s2;           // +2
    unsigned char b4;   // +4
    short s6;           // +6
    unsigned char b8;   // +8
};

extern "C" {
void fn_8039A7C4(void* self, long del);         // wide string destructor
void fn_803E1308(void* str, const char* lit);   // string constructor from a literal
void fn_803B311C(void* dst, const unsigned short* src);
void fn_803B32AC(void* self, short pos, long len, const unsigned short* text);
long fn_803D05EC(void* self);
long fn_803D0608(void* self, long del);
long fn_803D06B4(void* self);
long fn_80400FC8(void* self, void* p);
void fn_80400E64(void* self, void* p);
long fn_8040472C(float f, short s);
long fn_80404648(unsigned short ch);
void fn_80404504(void* dst, const void* src);
long fn_80405C04(void* self, void* key, long* out);
long fn_80406188(void* self);
void* fn_804075EC(void* self, const void* key);
long fn_803E16B8(void* self, long pos, long a, long b, long c);
long fn_80405760(unsigned char* self, long a4, long a5, short a6, short a7);
long fn_8040586C(unsigned char* self, long a4, long a5);
long fn_80405B04(void* self, void* key, long* out);
}

// 0x80404918: colour stack push: copies the top RGBA entry and multiplies it by the argument colour (x / 255)
// NONMATCHING: 82.6% colour multiply order and reloads of the global differ
extern "C" void fn_80404918(unsigned char* c) {
    unsigned char* g = (unsigned char*)lbl_8054EB28;
    unsigned char n;
    g[0xa4]++;
    n = g[0xa4];
    *(unsigned int*)(g + 0xa8 + 4 * n) = *(unsigned int*)(g + 0xa8 + 4 * (n - 1));
    {
        unsigned char* e = g + 4 * n;
        e[0xab] = (unsigned char)((unsigned)(e[0xab] * c[3]) / 255u);
        e[0xaa] = (unsigned char)((unsigned)(e[0xaa] * c[2]) / 255u);
        e[0xa9] = (unsigned char)((unsigned)(e[0xa9] * c[1]) / 255u);
        e[0xa8] = (unsigned char)((unsigned)(e[0xa8] * c[0]) / 255u);
    }
    g[0xa4]--;
}

// 0x804049E4: draws one glyph run through the object's virtual slot 0x54 (up to two calls)
// NONMATCHING: 79.7% argument/data reload order of the two draw calls differs
extern "C" void fn_804049E4(unsigned char* self, void* obj, unsigned char* st, long a6, long a7, long a8,
                            long a9, short a10, short s0, short s1, short s2, short s3) {
    typedef void (*Draw)(void* o, unsigned short* p, long a, long b, long c, long d, long e, long f, float g);
    if (st[0x10] || st[0x11]) {
        ((Draw)VFN(obj, 0x54))(obj, WS_DATA(self) + s2, (long)a10 + (signed char)st[0x10],
                               s0 - (signed char)st[0x11], a7, a8, a9, (long)(s3 - s2), (float)s1);
    }
    ((Draw)VFN(obj, 0x54))(obj, WS_DATA(self) + s2, a10, s0, a6, a8, a9, (long)(s3 - s2), (float)s1);
}

// 0x80404B4C: mode 0 -> 0, mode 1 -> (b - a) / 2, else b - a
extern "C" short fn_80404B4C(long mode, short a, short b) {
    if (mode == 0) return 0;
    if (mode == 1) return (short)((b - a) / 2);
    return (short)(b - a);
}

// 0x80404B90: (short)(c + fn_8040472C((float)a, b))
// NONMATCHING: 99.5% logic transcribed from asm, not exact
extern "C" short fn_80404B90(void* self, short a, short b, long c) {
    long r = fn_8040472C((float)a, b);
    return (short)(c + r);
}

// 0x80404BE8: clip test of a string run against the viewport; writes *out (1 = visible)
// NONMATCHING: 69.2% clip branch layout and register use differ
extern "C" long fn_80404BE8(unsigned char* s, short a, long b, long c, short d, short e, short f, short h,
                            unsigned char* out) {
    short len = (short)WS_LEN(s);
    if (len <= h) {
        *out = 0;
        return 0;
    }
    if (b != 0) {
        short vy = *(short*)((char*)lbl_8054EB28 + 0x9e);
        if (a < (short)(d + (vy - e))) {
            *out = 0;
            return 0;
        }
    }
    *out = 1;
    if (b == 0 || c != 0) return 1;
    {
        short vy = *(short*)((char*)lbl_8054EB28 + 0x9e);
        long r6 = 0;
        if (!(a > (short)(vy - f))) {
            if (!(a < (short)(d + (vy - e)))) r6 = 1;
        }
        return r6 ? 1 : 0;
    }
}

// 0x80404CF0: scan a run of glyphs: accumulates the object's width callback (slot 0x58) and stops at a
// wrap point (writes a marker through fn_803B32AC); returns 1
// NONMATCHING: 99.3% vtable load and constant placement differ (logic exact)
extern "C" long fn_80404CF0(unsigned char* self, void* obj, float f1, float f2, long a5, short* cursor, short limit) {
    typedef long (*Meas)(void* o, void* p);
    unsigned char tmp20[12], tmp14[12];
    long acc = 0;
    long x0;
    long m;
    fn_803E1308(tmp20, lbl_8049E660);
    fn_803B311C(tmp14, WS_DATA(tmp20));
    m = ((Meas)(*(void***)obj)[0x5c / 4])(obj, tmp14);
    x0 = a5 - (long)(f1 * (float)m);
    fn_8039A7C4(tmp14, 0);
    fn_8039A7C4(tmp20, 0);
    long len;
    short c;
    while (*cursor < limit) {
        acc += ((Meas)(*(void***)obj)[0x58 / 4])(obj, self);
        len = WS_LEN(self);
        c = *cursor;
        if (c == len - 1) x0 = a5;
        {
            float p = (float)acc * f1;
            float q = (float)(c + 3) * f2;
            float x = p + q;
            if (x > (float)x0 || (short)WS_DATA(self)[c] == 0x0a) {
                unsigned char tmp8[12];
                fn_803E1308(tmp8, lbl_8049E660);
                fn_803B32AC(self, *cursor, WS_LEN(self), WS_DATA(tmp8));
                fn_8039A7C4(tmp8, 0);
                return 1;
            }
        }
        (*cursor)++;
    }
    return 1;
}

// 0x80404F70: word wrap of one run. Break candidates are kept in rec (s0 = start, s2/s6 = positions, b4 = last
// flag); writes the soft-break marker 1 into the string; returns 0 on a newline, else 1
// NONMATCHING: 60.8% word-wrap loop: register allocation and data-read layout differ (logic checked block by block)
extern "C" long fn_80404F70(unsigned char* self, Brk* rec, void* obj, long a6, long a7, short a8, short* cursor,
                            short a10, float f1, float f2) {
    typedef long (*Meas)(void* o, unsigned char* s);
    short start = *cursor;
    short limit = a10;
    long acc = 0;
    if (a7 == 0) {
        if (rec->b4) {
            rec->s2 = rec->s6;
            rec->b4 = 0;
        }
    }
    while (*cursor < limit) {
        short idx = *cursor;
        float x;
        if ((long)WS_DATA(self)[idx] == 0x0a) {
            (*cursor)++;
            return 0;
        }
        if ((long)WS_DATA(self)[idx] == 0x0d) {
            (*cursor)++;
            continue;
        }
        acc += ((Meas)(*(void***)obj)[0x58 / 4])(obj, self);
        x = (float)acc * f1 + (float)(*cursor - start) * f2;
        if (!(x > (float)a6)) {
            if (fn_80404648(WS_DATA(self)[idx])) {
                rec->s0 = *cursor;
                rec->s2 = rec->s6;
                rec->b4 = ((short)(limit - 1) - *cursor) == 0;
            }
            (*cursor)++;
            continue;
        }
        if (idx == a8) {
            (*cursor)++;
            continue;
        }
        {
            long r24 = -1;
            long r0 = 1;
            long r25 = 0;
            if ((long)WS_DATA(self)[idx] == 0x20) {
                r24 = idx;
                r25 = ((short)(a10 - idx)) == 0;
                if (a7 == 0) {
                    r24 = idx + 1;
                    r0 = 0;
                }
            } else {
                short s0 = rec->s0;
                if (s0 > a8) {
                    r24 = s0;
                    r25 = rec->b4;
                    rec->s6 = rec->s2;
                    if ((long)WS_DATA(self)[s0] == 0x20 && a7 != 0) {
                        // r0 stays 1
                    } else {
                        r0 = 0;
                        r24 = s0 + 1;
                    }
                } else if (idx > a8) {
                    r24 = idx;
                    r0 = 0;
                    r25 = ((short)(a10 - idx)) == 0;
                }
            }
            if (r0 == 0) {
                fn_803E16B8(self, (short)r24, 0, 1, 1);
                rec->b8 = 1;
            } else {
                WS_DATA(self)[(short)r24] = 1;
            }
            *cursor = (short)(r24 + 1);
            return r25;
        }
    }
    return 1;
}

// 0x804052F8: draws the characters of a run; 0x0a / 0x01 end the run (CASE), other glyphs advance the pen
// NONMATCHING: 71.2% draw loop: float accumulators and tail layout differ (not fully decoded)
extern "C" long fn_804052F8(unsigned char* self, void* obj, float f1, float f2, long a5, short a6, short* a7,
                            short* a8, short* a9, short a10, short start, short end) {
    typedef long (*Ext)(void* o, unsigned char* s, long i);
    long acc = 0;
    float K = lbl_80551368;
    short i;
    for (i = start; i < end; i++) {
        unsigned short* data = WS_DATA(self);
        if (data[i] == 0x0a || data[i] == 0x01) {
            long count = fn_8040586C(self, a10, (long)(short)(i - 1));
            long acc2 = acc;
            float x;
            if ((short)count > 0) {
                unsigned char tmp14[12], tmp8[12];
                long w;
                fn_803E1308(tmp14, lbl_8049E660 + 4);
                fn_803B311C(tmp8, WS_DATA(tmp14));
                w = ((long(*)(void*, void*, long))VFN(obj, 0x58))(obj, tmp8, 0);
                acc2 = acc - count * w;
                fn_8039A7C4(tmp8, 0);
                fn_8039A7C4(tmp14, 0);
            }
            x = K + ((float)*a7 + f1 * (float)acc2) - (float)(count + 1) * f2;
            *a7 = (short)(int)x;
            *a8 = (short)(i - a10);
            if (a5 == 0) return 1;
            if (WS_DATA(self)[i] == 1) {
                *a9 = (short)fn_80405760(self, a6, *a7, a10, i);
            }
            return 1;
        }
        if (data[i] != 0x0d) {
            acc += ((Ext)VFN(obj, 0x58))(obj, self, i);
        }
        K = K + f2;
    }
    {
        float x = K + ((float)*a7 + f1 * (float)acc);
        *a7 = (short)(int)x;
        *a8 = (short)(end - a10);
        if (end == (short)WS_LEN(self)) {
            *a7 = (short)(*a7 - (int)f2);
            *a9 = 0;
            return 1;
        }
    }
    return 0;
}

// 0x804056B0: length of the run of printable characters (>= 0x20) starting at start
// NONMATCHING: 75.6% run-length loop index form differs
extern "C" short fn_804056B0(unsigned char* self, short start) {
    short i;
    for (i = start; WS_DATA(self)[i] >= 0x20; i++) {
    }
    return (short)(i - start);
}

// 0x80405708: virtual flag query (slot 0x60); returns the argument when it is nonzero, else the byte at +0x14
// NONMATCHING: 90.0% return-value handling differs
extern "C" long fn_80405708(unsigned char* self, long def) {
    typedef long (*Q)(void* o);
    if (((Q)VFN(self, 0x60))(self) == 0) return self[0x14];
    return def;
}

// 0x80405760: fraction of a span over the count of spaces in a window (the window is cut at 0x0a)
// NONMATCHING: 85.9% window loop register allocation and early return layout differ
extern "C" long fn_80405760(unsigned char* self, long a4, long a5, short a6, short a7) {
    long count = 0;
    long run = 0;
    float span;
    short i;
    if ((long)WS_DATA(self)[a6] == 0x0a) return 0;
    span = (float)(a4 - a5);
    for (i = a6; i < a7; i++) {
        if ((long)WS_DATA(self)[i] == 0x20) {
            count++;
            run++;
        } else {
            run = 0;
        }
    }
    if ((short)count > 0) return (long)(span / (float)(count - run));
    return 0;
}

// 0x8040586C: number of spaces (0x20) found backwards from a5 down to a4
// NONMATCHING: 69.5% backward space scan loop shape differs
extern "C" long fn_8040586C(unsigned char* self, long a4, long a5) {
    short i = (short)a5;
    long count = 0;
    while (i >= (short)a4 && WS_DATA(self)[i] == 0x20) {
        count++;
        i--;
    }
    return count;
}

// 0x804058C8: 1 + number of line-break markers (0x0a) in a zero-terminated run
// NONMATCHING: 96.6% marker count loop: one extra nop from loop layout
extern "C" short fn_804058C8(unsigned char* self) {
    short n = 1;
    unsigned short* p;
    if (WS_LEN(self) != 0) {
        p = WS_DATA(self);
        while (*p != 0) {
            if ((long)*p == 0x0a) n = (short)(n + 1);
            p++;
        }
    }
    return n;
}

// 0x8040593C: constructor of the class (base constructor, vtable store, field zeroed)
extern "C" void* fn_8040593C(void* self) {
    fn_803D05EC(self);
    *(void**)self = lbl_8049E6C0;
    *(unsigned long*)((char*)self + 0xc) = 0;
    return self;
}

// 0x80405980: deleting destructor (callback at the global object, member virtual call, pool release)
// NONMATCHING: 99.8% delete hook branch order differs
extern "C" void* fn_80405980(void* self, short del) {
    if (self) {
        typedef void (*Cb)(void*);
        typedef void (*V)(void* o, long a);
        Cb cb;
        void* member;
        *(void**)self = lbl_8049E6C0;
        cb = *(Cb*)((char*)lbl_8054EB10 + 0x9c);
        if (cb) cb(lbl_8054EB10);
        member = *(void**)((char*)self + 0xc);
        if (member) ((V)VFN(member, 0x8))(member, 1);
        fn_803D0608(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8054A7D8, self))
                fn_80400E64(lbl_8054A7D8, self);
            else
                lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x80405A5C / 0x80405A78: tail calls of virtual slot 0x14 with the two arguments swapped
// NONMATCHING: 98.6% tail call register allocation differs
extern "C" long fn_80405A5C(void* a, void* b) {
    typedef long (*F)(void* o, void* x);
    void* vt = *(void**)b;
    F f = *(F*)((char*)vt + 0x14);
    return f(b, a);
}
// NONMATCHING: 98.6% tail call register allocation differs
extern "C" long fn_80405A78(void* a, void* b) {
    typedef long (*F)(void* o, void* x);
    return ((F)VFN(b, 0x14))(b, a);
}

// 0x80405A94: empty function
extern "C" void fn_80405A94() {
}

// 0x80405A98: tail call of fn_803D06B4
extern "C" long fn_80405A98(void* self) {
    return fn_803D06B4(self);
}

// 0x80405A9C: converts the byte string at s (SSO data at +1, heap at +8) and looks it up (fn_80405B04)
extern "C" long fn_80405A9C(void* self, unsigned char* s, long* out) {
    unsigned char tmp[12];
    fn_80404504(tmp, !WS_HEAP(s) ? (void*)(s + 1) : *(void**)(s + 8));
    return fn_80405B04(self, tmp, out);
}

// 0x80405B04: lookup of the key in the table at self+0xc; stores the value at *out when the entry has type 2
// NONMATCHING: 78.0% table lookup branch layout differs
extern "C" long fn_80405B04(void* self, void* key, long* out) {
    if (fn_80406188(self) == 0) return 0;
    if (*(void**)((char*)self + 0xc) == 0) return 0;
    {
        unsigned long kword = *(unsigned long*)key;
        void* found = fn_804075EC(*(void**)((char*)self + 0xc), &kword);
        if (found == 0) return 0;
        if (*(long*)((char*)found + 4) != 2) return 0;
        *out = *(long*)((char*)found + 8);
        return 1;
    }
}

// 0x80405B9C: as fn_80405A9C, forwarding the converted key to fn_80405C04
extern "C" long fn_80405B9C(void* self, unsigned char* s, long* out) {
    unsigned char tmp[12];
    fn_80404504(tmp, !WS_HEAP(s) ? (void*)(s + 1) : *(void**)(s + 8));
    return fn_80405C04(self, tmp, out);
}
