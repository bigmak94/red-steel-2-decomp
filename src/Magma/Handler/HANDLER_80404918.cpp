// Magma handler/text layout (packet D0745): 0x80404918-0x80405B9C, speed mode (default "magma" profile).
// Strings: Magma wide strings (MSL basic_string<wchar_t> layout): byte 0 bit 7 = heap flag; SSO length =
// byte0 & 0x7f with the data at +2; heap length at +4 and heap pointer at +8.

extern void* lbl_8054EB28;                    // global text state: count at +0xa4, colour stack at +0xa8, viewport shorts +0x9c/+0x9e
extern void* lbl_8054EB10;                    // global object with a callback pointer at +0x9c
extern void (*lbl_8054DA1C)(void*);           // Magma delete hook
extern char lbl_8049E660[];                   // literal table ("..." at +0, " " at +4)
extern char lbl_8049E6C0[];                   // vtable of the class built by fn_8040593C / fn_80405980
extern char lbl_8054A7D8[];                   // subobject of the global object (fn_80400FC8 / fn_80400E64)

#define WS_HEAP(s) ((*(unsigned long*)(s)) >> 31)
#define WS_LEN(s) (!WS_HEAP(s) ? (((unsigned char*)(s))[0] & 0x7f) : *(long*)((unsigned char*)(s) + 4))
#define WS_DATA(s) (!WS_HEAP(s) ? (unsigned short*)((unsigned char*)(s) + 2) : *(unsigned short**)((unsigned char*)(s) + 8))

// break-candidate record of the word wrap (fn_80404F70)
struct Brk {
    short s0;           // +0 position of the last break candidate
    short s2;           // +2
    bool b4;            // +4 candidate is the last character of the line
    short s6;           // +6
    bool b8;            // +8 a soft break was inserted
};

// text object with the width callbacks (vtable slot 0x58 = v20: width of the string, 0x5c = v21)
struct MgmTextObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual long Width(unsigned char* s);
    virtual long Width2(void* s);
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
long fn_8040472C(void* self, float f, short s);
long fn_80404648(unsigned short ch);
void fn_80404504(void* dst, const void* src);
long fn_80405C04(void* self, void* key, long* out);
long fn_80406188(void* self, void* key);
void* fn_804075EC(void* self, const void* key);
long fn_803E16B8(void* self, long pos, long a, long b, long c);
short fn_80405760(unsigned char* self, long a4, long a5, short a6, short a7);
short fn_8040586C(unsigned char* self, short a4, short a5);
long fn_80405B04(void* self, void* key, long* out);
}

// 0x80404918: colour stack push: copies the top RGBA entry and multiplies it by the argument colour (x / 255)
struct MgmCol { union { unsigned int w; struct { unsigned char r, g, b, a; }; }; };
struct MgmTextState { char pad[0xa4]; unsigned char n; char pad2[3]; MgmCol col[1]; };   // colour stack at +0xa8, depth at +0xa4
extern "C" void fn_80404918(unsigned char* c) {
    MgmTextState* t = (MgmTextState*)lbl_8054EB28;
    t->n++;
    t->col[t->n] = t->col[t->n - 1];
    {
        MgmCol* e = &((MgmTextState*)lbl_8054EB28)->col[((MgmTextState*)lbl_8054EB28)->n];
        e->a = (unsigned char)((unsigned)(e->a * c[3]) / 255u);
        e->b = (unsigned char)((unsigned)(e->b * c[2]) / 255u);
        e->g = (unsigned char)((unsigned)(e->g * c[1]) / 255u);
        e->r = (unsigned char)((unsigned)(e->r * c[0]) / 255u);
    }
    ((MgmTextState*)lbl_8054EB28)->n--;
}

// 0x804049E4: draws one glyph run through the object's virtual slot 0x54 (up to two calls: the first with the
// shadow offset st->dx / st->dy when it is nonzero)
struct MgmDrawStyle { char pad[0x10]; unsigned char dx, dy; };
struct MgmDrawObj {   // virtual slot 0x54 = v19
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void Draw(unsigned short* p, long x, long y, long c, long d, long e, float g, long len);
};
extern "C" void fn_804049E4(unsigned char* self, MgmDrawObj* obj, MgmDrawStyle* st, long a6, long a7, long a8,
                            long a9, short a10, short s0, short s1, short s2, short s3) {
    bool sh = (signed char)st->dx != 0 || (signed char)st->dy != 0;
    if (sh) {
        long dx, dy;
        dy = (signed char)st->dy;
        dx = (signed char)st->dx;
        obj->Draw(WS_DATA(self) + s2, (long)a10 + dx, s0 - dy, a7, a8, a9, (float)s1, (long)(s3 - s2));
    }
    obj->Draw(WS_DATA(self) + s2, a10, s0, a6, a8, a9, (float)s1, (long)(s3 - s2));
}

// 0x80404B4C: mode 0 -> 0, mode 1 -> (b - a) / 2, else b - a
extern "C" short fn_80404B4C(long mode, short a, short b) {
    if (mode == 0) return 0;
    if (mode == 1) return (short)((b - a) / 2);
    return (short)(b - a);
}

// 0x80404B90: (short)(c + fn_8040472C(self, (float)a, b))
extern "C" short fn_80404B90(void* self, short a, short b, long c) {
    long r = fn_8040472C(self, (float)a, b);
    return (short)(c + r);
}

// 0x80404BE8: clip test of a string run against the viewport; writes *out (1 = visible)
struct MgmViewport { char pad[0x9e]; short vy; };
extern "C" long fn_80404BE8(unsigned char* s, short a, long b, long c, short d, short e, short f, short h,
                            unsigned char* out) {
    short len = (short)WS_LEN(s);
    if (len <= h) {
        *out = 0;
        return 0;
    }
    if (b != 0 && a < d + (((MgmViewport*)lbl_8054EB28)->vy - e)) {
        *out = 0;
        return 0;
    }
    *out = 1;
    long r3 = 1;
    long r0 = 0;
    if (b == 0 || c != 0) r0 = 1;
    if (r0 == 0) {
        long r6 = 0;
        short vy = ((MgmViewport*)lbl_8054EB28)->vy;
        if (a <= vy - f && a >= d + (vy - e)) r6 = 1;
        if (r6 == 0) r3 = 0;
    }
    return r3;
}

// 0x80404CF0: scan a run of glyphs: accumulates the object's width callback (slot 0x58) and stops at a
// wrap point (writes a marker through fn_803B32AC); returns 1
// NONMATCHING: 99.9% same instructions; the loop-head load of *cursor uses r0 instead of r5
extern "C" long fn_80404CF0(unsigned char* self, MgmTextObj* obj, float f1, float f2, long a5, short* cursor, short limit) {
    unsigned char tmp20[12], tmp14[12];
    long acc = 0;
    long x0;
    long m;
    fn_803E1308(tmp20, lbl_8049E660);
    fn_803B311C(tmp14, WS_DATA(tmp20));
    m = obj->Width2(tmp14);
    x0 = a5 - (long)(f1 * (float)m);
    fn_8039A7C4(tmp14, 0);
    fn_8039A7C4(tmp20, 0);
    while (*cursor < limit) {
        acc += obj->Width(self);
        long len = WS_LEN(self);
        short c = *cursor;
        if (c == len - 1) x0 = a5;
        {
            float p = (float)acc * f1;
            float q = (float)(c + 3) * f2;
            float x = p + q;
            if (x > (float)x0 || (long)WS_DATA(self)[c] == 0x0a) {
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

// 0x80404F70: word wrap of one run. Break candidates are kept in rec (s0 = last candidate, s2/s6 = positions,
// b4 = candidate is last in line); a soft break (marker 1, or an inserted line) is written into the string;
// returns 0 on a newline, 1 when the run ended, else the "break was the last character" flag
extern "C" long fn_80404F70(unsigned char* self, Brk* rec, MgmTextObj* obj, float f1, float f2, long a6, long a7,
                            short a8, short* cursor, short a10) {
    short start = *cursor;
    long acc = 0;
    if (a7 == 0) {
        if (rec->b4) {
            rec->s2 = rec->s6;
            rec->b4 = 0;
        }
    }
    while (*cursor < a10) {
        if ((long)WS_DATA(self)[(unsigned long)*cursor] == 0x0a) {   // index types differ: the shifts are not shared
            (*cursor)++;
            return 0;
        }
        if ((long)WS_DATA(self)[*cursor] != 0x0d) {
            acc += obj->Width(self);
            short cur = *cursor;
            float p = (float)acc * f1;
            float q = f2 * (float)(cur - start);
            float x = p + q;
            if (x > (float)a6) {
                if (cur == a8) {
                    (*cursor)++;
                    continue;
                }
                long pos = -1;
                long mode = 1;
                long ret = 0;
                if ((long)WS_DATA(self)[cur] == 0x20) {
                    pos = cur;
                    ret = (cur == a10);
                    if (a7 == 0) {
                        pos = cur + 1;
                        mode = 0;
                    }
                } else if (rec->s0 > a8) {
                    pos = rec->s0;
                    ret = rec->b4;
                    rec->s6 = rec->s2;
                    if ((long)WS_DATA(self)[pos] == 0x20 && a7 != 0) {
                        // mode stays 1: marker character
                    } else {
                        mode = 0;
                        pos = pos + 1;
                    }
                } else if (cur > a8) {
                    pos = cur;
                    mode = 0;
                    ret = (cur == a10);
                }
                if (mode != 0) {
                    WS_DATA(self)[(short)pos] = 1;
                } else {
                    fn_803E16B8(self, (short)pos, 0, 1, 1);
                    rec->b8 = 1;
                }
                *cursor = (short)(pos + 1);
                return ret;
            } else {
                if (fn_80404648(WS_DATA(self)[cur])) {
                    short c2 = *cursor;
                    rec->s0 = c2;
                    rec->s2 = rec->s6;
                    rec->b4 = (c2 == a10 - 1);
                }
            }
        }
        (*cursor)++;
    }
    return 1;
}

// 0x804052F8: measures the characters [start, end) of a run: every printable character adds its width (virtual
// slot 0x58, acc) and f2 to the pen offset K; 0x0a / 0x01 end the run (the trailing spaces before it are taken back
// via fn_8040586C); writes the resulting pen x to *a7 and the length to *a8; a 0x01 marker asks fn_80405760 for the
// justification gap (*a9). Returns 1 when the run ended (marker/newline or the end of the string), else 0.
// NONMATCHING: 99.2% same instructions; only the float registers differ (f30/f31 for f2/K, f1/f2 for temporaries)
struct MgmTextObjX {   // like MgmTextObj but slot 0x58 takes the character index
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual long Width(void* s, long i);
};
extern "C" long fn_804052F8(unsigned char* self, MgmTextObjX* obj, float f1, float f2, long a5, short a6,
                            short* a7, short* a8, short* a9, short a10, short start, short end) {
    float K = 0.0f;
    long acc = 0;
    short i;
    for (i = start; i < end; i++) {
        if ((long)WS_DATA(self)[(unsigned long)i] == 0x0a || WS_DATA(self)[(unsigned long)i] == 0x01) {
            short count = fn_8040586C(self, a10, (short)(i - 1));
            float x;
            if (count > 0) {
                unsigned char tmp14[12], tmp8[12];
                long w;
                long acc2;
                fn_803E1308(tmp14, lbl_8049E660 + 4);
                fn_803B311C(tmp8, WS_DATA(tmp14));
                w = obj->Width(tmp8, 0);
                acc2 = acc - count * w;
                float p = f1 * (float)acc2;
                float q = (float)*a7 + p;
                float r = K + q;
                float t = (float)(count + 1) * f2;
                x = r - t;
                fn_8039A7C4(tmp8, 0);
                fn_8039A7C4(tmp14, 0);
            } else {
                float a = (float)*a7;
                float p = (float)acc * f1;
                float q = a + p;
                float r = K + q;
                float t = (float)(count + 1) * f2;
                x = r - t;
            }
            *a7 = (short)x;
            *a8 = (short)(i - a10);
            if (a5 != 0) {
                if (WS_DATA(self)[(unsigned long)i] == 1) {
                    *a9 = fn_80405760(self, a6, *a7, a10, i);
                }
            }
            return 1;
        }
        if ((long)WS_DATA(self)[(unsigned long)i] != 0x0d) {
            acc += obj->Width(self, i);
            K += f2;
        }
    }
    {
        float a = (float)*a7;
        float p = (float)acc * f1;
        float q = a + p;
        float x = K + q;
        *a7 = (short)x;
        *a8 = (short)(i - a10);
        if (i == WS_LEN(self)) {
            *a7 = (short)(*a7 - (int)f2);
            *a9 = 0;
            return 1;
        }
    }
    return 0;
}

// 0x804056B0: length of the run of printable characters (>= 0x20) starting at start
extern "C" short fn_804056B0(unsigned char* self, short start) {
    short i;
    for (i = start; WS_DATA(self)[(unsigned long)i] >= 0x20; i++) {
    }
    return (short)(i - start);
}

// 0x80405708: virtual flag query (slot 0x60 = v22); returns the argument when the query is nonzero, else the byte at +0x14
struct MgmFlagObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual long Flag();
    char pad[0x10];
    unsigned char b14;
};
extern "C" long fn_80405708(MgmFlagObj* self, long def) {
    return self->Flag() ? def : self->b14;
}

// 0x80405760: average pixel gap per space: (a4 - a5) / (spaces in [a6, a7) minus the trailing run of spaces);
// returns 0 when the first character is a line break or there is no space
extern "C" short fn_80405760(unsigned char* self, long a4, long a5, short a6, short a7) {
    short ret = 0;
    if ((long)WS_DATA(self)[(unsigned long)a6] == 0x0a) {
        ret = 0;
    } else {
        float span = (float)(a4 - a5);
        short count = 0;
        short run = 0;
        long i;
        for (i = a6; i < a7; i++) {
            if ((long)WS_DATA(self)[(unsigned long)i] == 0x20) {
                count++;
                run++;
            } else {
                run = 0;
            }
        }
        if (count > 0) ret = (short)(span / (float)(count - run));
    }
    return ret;
}

// 0x8040586C: number of spaces (0x20) found backwards from a5 down to a4
extern "C" short fn_8040586C(unsigned char* self, short a4, short a5) {
    short count = 0;
    long i = a5;
    while (i >= a4 && (long)WS_DATA(self)[(unsigned long)i] == 0x20) {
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

// 0x80405980: deleting destructor (callback at the global object, member virtual call (slot 0x8 = v0), pool release)
struct MgmMember { virtual void Release(long a); };
extern "C" void* fn_80405980(void* self, short del) {
    if (self) {
        typedef void (*Cb)(void*);
        Cb cb;
        MgmMember* member;
        *(void**)self = lbl_8049E6C0;
        cb = *(Cb*)((char*)lbl_8054EB10 + 0x9c);
        if (cb) cb(lbl_8054EB10);
        member = *(MgmMember**)((char*)self + 0xc);
        if (member) member->Release(1);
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

// 0x80405A5C / 0x80405A78: tail calls of virtual slot 0x14 (v3) of the second argument with the arguments swapped
struct MgmSwapObj {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual long Do(void* x);
};
extern "C" long fn_80405A5C(void* a, MgmSwapObj* b) {
    return b->Do(a);
}
extern "C" long fn_80405A78(void* a, MgmSwapObj* b) {
    return b->Do(a);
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

// 0x80405B04: lookup of the key in the table at self+0xc (after the contains-test fn_80406188); stores the value
// at *out when the entry has type 2
extern "C" long fn_80405B04(void* self, void* key, long* out) {
    if (fn_80406188(self, key)) {
        void* found;
        if (*(void**)((char*)self + 0xc) == 0) {
            found = 0;
        } else {
            unsigned long kword = *(unsigned long*)key;
            found = fn_804075EC(*(void**)((char*)self + 0xc), &kword);
        }
        if (found && *(long*)((char*)found + 4) == 2) {
            *out = *(long*)((char*)found + 8);
            return 1;
        }
    }
    return 0;
}

// 0x80405B9C: as fn_80405A9C, forwarding the converted key to fn_80405C04
extern "C" long fn_80405B9C(void* self, unsigned char* s, long* out) {
    unsigned char tmp[12];
    fn_80404504(tmp, !WS_HEAP(s) ? (void*)(s + 1) : *(void**)(s + 8));
    return fn_80405C04(self, tmp, out);
}
