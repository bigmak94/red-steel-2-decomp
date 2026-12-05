// IO (BIG file archive / stream engine) functions, 0x8002B8B0-0x8002CC1C: big-endian header and
// key helpers (STD_Endns, BIG_Endns), BIG::ReadFileHeader and its async variant, the BIG stream
// position and throttle globals, the TOOvector<Ul> table loader, and the buffered Priv_Read* helpers.
// Streams: lbl_8054DC34 = reader mode (0 = read the cursor memory directly, non-zero = fn_8002CA14
// copies from the live buffer). lbl_8054DC54 = cursor, lbl_8054DC50 = buffer base, lbl_8054DC80 = position.
#include "LyN/lyn.h"

struct i64_ {
    unsigned long hi;                  // +0
    unsigned long lo;                  // +4
    i64_& operator=(const i64_& o);
};

i64_& i64_::operator=(const i64_& o) {
    hi = o.hi;
    lo = o.lo;
    return *this;
}

struct BIG_tt_FileHeader_ {
    unsigned long w0, w1, w2, w3, w4;  // +0x00 .. +0x10, big-endian words
    i64_ pos;                          // +0x14
    unsigned long w7;                  // +0x1C
};

struct BIG_AsyncCB_ {
    BIG_tt_FileHeader_* hdr;           // +0 header being read
    void* cb;                          // +4 completion callback (void(*)())
};

class BIG {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void* dst, unsigned long n);                       // slot 0x1C
    virtual void v6(void* dst, unsigned long n, i64_* pos,
                    void (*cb)(long, void*), void* state);             // slot 0x20
    virtual void v7();
    virtual void Seek(i64_* pos, long mode);                           // slot 0x28
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18(void* p, unsigned long a, unsigned long b, unsigned long c);   // slot 0x50
    virtual void v19(void* p);                                         // slot 0x54
    virtual void v20();
    virtual void v21(void* tbl, unsigned char* dst, unsigned long off,
                     unsigned long avail, unsigned long len);          // slot 0x5C
    void ReadFileHeader(i64_ pos, BIG_tt_FileHeader_* hdr);
    void b_ReadFileHeaderAsync(i64_ pos, BIG_tt_FileHeader_* hdr, void* cb);
};

template <class T, class U, int N>
class TOOvector {
public:
    bool SetMaxSize(unsigned long n);
    void* data;                        // +0x00
    unsigned long count;               // +0x04
    unsigned long max;                 // +0x08
};

extern unsigned long lbl_8054DC34;     // reader mode
extern unsigned long lbl_8054DC30;     // reader mode argument for fn_8002BE1C
extern unsigned long lbl_8054DC68;
extern unsigned long lbl_8054DC38;
extern unsigned long lbl_8054DC44;
extern unsigned long lbl_8054DC40;
extern unsigned long lbl_8054DC48;
extern unsigned long lbl_8054DC4C;
extern unsigned long lbl_8054DC5C;
extern unsigned long lbl_8054DC70;
extern unsigned long lbl_8054DC74;
extern unsigned long lbl_8054DC7C;
extern unsigned long lbl_8054DC80;     // stream position
extern unsigned long lbl_8054D0E8;     // buffer size
extern unsigned long lbl_8054DC6C;     // alternate buffer size (used when lbl_8054DC60 is set)
extern unsigned long lbl_8054DC60;     // flag: alternate (streamed) buffer
extern unsigned char* lbl_8054DC50;    // buffer base
extern unsigned char* lbl_8054DC54;    // cursor
extern unsigned long* lbl_8054DC64;    // big-endian table: [0] = count, [1..] = entries
extern BIG* lbl_8054DC3C;              // feed object (virtual slot 0x5C)
extern BIG_AsyncCB_ lbl_8054DC28;      // async header state
typedef void (*BIG_ThrottleFn)(void);
extern BIG_ThrottleFn lbl_8054DC58;    // throttle callback
extern char lbl_804A5790[0x100];       // BIG stream context
extern TOOvector<unsigned long, unsigned long, 0> lbl_804A57B4;   // table of big-endian words
extern char lbl_804A807C[0x480];       // heap manager

extern "C" void fn_802AB9F8(void* dst, void* src, unsigned long n);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_8002C0E4(TOOvector<unsigned long, unsigned long, 0>* v, unsigned long n);
extern "C" i64_ fn_8002B628(BIG* self, unsigned long v);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long a);
extern "C" void fn_8002C1A4(unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_8002C710(unsigned long n);
extern "C" void fn_8002CA14(void* dst, unsigned long size);

// NONMATCHING: 76% argument copy and word order differ
i64_ STD_Endns(i64_ v) {
    unsigned long hi = v.hi;
    i64_ r;
    r.hi = __lwbrx(&hi, 0);
    unsigned long lo = v.lo;
    r.lo = __lwbrx(&lo, 0);
    return r;
}

void BIG_Endns(BIG_tt_FileHeader_& h);

// NONMATCHING: 99% register allocation of the position copy
void BIG::ReadFileHeader(i64_ pos, BIG_tt_FileHeader_* hdr) {
    i64_ p = pos;
    Seek(&p, 1);
    v5(hdr, 0x20);
    BIG_Endns(*hdr);
}

// NONMATCHING: 84% field temporaries and frame layout differ (stmw vs stw r31)
void BIG_Endns(BIG_tt_FileHeader_& h) {
    unsigned long t;
    t = h.w0;
    h.w0 = __lwbrx(&t, 0);
    t = h.w1;
    h.w1 = __lwbrx(&t, 0);
    t = h.w2;
    h.w2 = __lwbrx(&t, 0);
    t = h.w3;
    h.w3 = __lwbrx(&t, 0);
    t = h.w4;
    h.w4 = __lwbrx(&t, 0);
    h.pos = STD_Endns(h.pos);
    t = h.w7;
    h.w7 = __lwbrx(&t, 0);
}

void ReadFileHeaderAsyncCB(long, void* p) {
    BIG_AsyncCB_* s = (BIG_AsyncCB_*)p;
    BIG_Endns(*s->hdr);
    ((void (*)())s->cb)();
}

// NONMATCHING: 81% argument copies scheduled differently
void BIG::b_ReadFileHeaderAsync(i64_ pos, BIG_tt_FileHeader_* hdr, void* cb) {
    lbl_8054DC28.hdr = hdr;
    lbl_8054DC28.cb = cb;
    i64_ p = pos;
    Seek(&p, 1);
    i64_ q = pos;
    v6(hdr, 0x20, &q, ReadFileHeaderAsyncCB, &lbl_8054DC28);
}

bool BIG_b_IsBinaryData() {
    return lbl_8054DC34 != 0;
}

extern "C" unsigned long fn_8002BE14() {
    return lbl_8054DC80;
}

// NONMATCHING: 91% mode/sub switch lowered differently; mask ops match
extern "C" unsigned long fn_8002BE1C(unsigned long v, unsigned long sub, unsigned long mode) {
    switch (mode) {
    case 5:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFBDFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFBEFFFFF;
        case 3: return (v | 0xFFF00000) & 0xFBFFFFFF;
        }
        return 0;
    case 7:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFADFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFAEFFFFF;
        case 3: return (v | 0xFFF00000) & 0xFAFFFFFF;
        }
        return 0;
    case 4:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFCDFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFCEFFFFF;
        case 3: return (v | 0xFFF00000) & 0xFCFFFFFF;
        }
        return 0;
    case 6:
        return v;
    case 3:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFDDFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFDEFFFFF;
        case 3: return (v | 0xFFF00000) & 0xFDFFFFFF;
        }
        return 0;
    case 2:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFEDFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFEEFFFFF;
        case 3: return (v | 0xFFF00000) & 0xFEFFFFFF;
        }
        return 0;
    case 1:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFFDFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFFEFFFFF;
        case 3: return v | 0xFFF00000;
        }
        return 0;
    }
    return 0;
}

// NONMATCHING: 94% loop induction (byte offset vs index) differs
extern "C" void fn_8002C038() {
    unsigned long tmp = lbl_8054DC64[0];
    unsigned long n = __lwbrx(&tmp, 0);
    unsigned long bytes = (n + 1) << 2;
    fn_8002C0E4(&lbl_804A57B4, n);
    unsigned long off = 0;
    for (unsigned long i = 0; i < n; i++) {
        unsigned long t = lbl_8054DC64[i + 1];
        *(unsigned long*)((char*)lbl_804A57B4.data + off) = __lwbrx(&t, 0);
        off += 4;
    }
    lbl_8054DC70 -= bytes;
    lbl_8054DC74 += bytes;
}

extern "C" void fn_8002C0E4(TOOvector<unsigned long, unsigned long, 0>* v, unsigned long n) {
    if (n > v->max) {
        v->SetMaxSize(n);
    }
    v->count = n;
}

template <class T, class U, int N>
// UNVERIFIED: template member; the checker has no target symbol for it
bool TOOvector<T, U, N>::SetMaxSize(unsigned long n) {
    if (n == max) {
        return true;
    }
    if (count > n) {
        count = n;
    }
    void* p = fn_800404E8(&lbl_804A807C, data, n * 4);
    if (n != 0 && p == 0) {
        return false;
    }
    data = p;
    max = n;
    return true;
}

// NONMATCHING: 99% register swap in one branch
extern "C" unsigned long fn_8002C4E8(BIG* self, unsigned long x, unsigned long mode) {
    unsigned long v1 = 0;
    lbl_8054DC38 = x;
    lbl_8054DC3C = self;
    lbl_8054DC80 = 0;
    if (lbl_8054DC30 != 0) {
        v1 = fn_8002BE1C(x, lbl_8054DC30, mode);
        i64_ key = fn_8002B628(self, v1);
        if (key.hi != 0xFFFFFFFF) {
            self->v18(lbl_804A5790, v1, 0, 0);
            if ((*(unsigned long*)(lbl_804A5790 + 8) & 4) != 0) {
                lbl_8054DC60 = 1;
                lbl_8054DC68 = 0;
                lbl_8054DC44 = *(unsigned long*)(lbl_804A5790 + 0x10);
                lbl_8054DC7C = *(unsigned long*)(lbl_804A5790 + 0x14);
            } else {
                lbl_8054DC60 = 0;
                lbl_8054DC44 = *(unsigned long*)(lbl_804A5790 + 0x14);
                lbl_8054DC7C = *(unsigned long*)(lbl_804A5790 + 0x14);
            }
            if (lbl_8054DC50 == 0) {
                unsigned long size = lbl_8054D0E8;
                unsigned long* h = (unsigned long*)fn_80007368(lbl_804A807C);
                lbl_8054DC50 = (unsigned char*)fn_800401B0(lbl_804A807C, size, 0x20, h[9]);
            }
            if (lbl_8054DC60 != 0) {
                fn_8002C1A4(0, 0, 1);
            } else {
                unsigned long m = lbl_8054D0E8 > lbl_8054DC44 ? lbl_8054DC44 : lbl_8054D0E8;
                self->v21(lbl_804A5790, lbl_8054DC50, 0, m, 0);
                lbl_8054DC40 = lbl_8054D0E8 > lbl_8054DC44 ? lbl_8054DC44 : lbl_8054D0E8;
            }
            lbl_8054DC54 = lbl_8054DC50;
            lbl_8054DC34 = lbl_8054DC30;
        }
    }
    lbl_8054DC5C = 0x4000;
    return v1;
}

extern "C" long fn_8002C690(BIG* self) {
    self->v19(lbl_804A5790);
    lbl_8054DC80 = 0;
    lbl_8054DC48 = 0;
    lbl_8054DC4C = 0;
    lbl_8054DC40 = 0;
    lbl_8054DC54 = 0;
    lbl_8054DC34 = 0;
    lbl_8054DC38 = 0;
    return -1;
}

BIG_ThrottleFn BIG_SetThrottleCallback(BIG_ThrottleFn cb) {
    BIG_ThrottleFn old = lbl_8054DC58;
    lbl_8054DC58 = cb;
    return old;
}

void BIG_Throttle() {
    if (lbl_8054DC58 != 0) {
        lbl_8054DC58();
    }
}

// NONMATCHING: 99% register allocation (r30/r31)
extern "C" void fn_8002C710(unsigned long n) {
    unsigned long limit = (lbl_8054DC60 != 0) ? lbl_8054DC6C : lbl_8054D0E8;
    unsigned long off = (unsigned long)(lbl_8054DC54 - lbl_8054DC50);
    if (n + off > limit) {
        unsigned long len = limit - off;
        unsigned long avail = lbl_8054DC7C - lbl_8054DC40;
        unsigned long m = lbl_8054D0E8 - len;
        if (m < avail) {
            avail = m;
        }
        fn_802AB9F8(lbl_8054DC50, lbl_8054DC54, len);
        if (lbl_8054DC60 != 0) {
            fn_8002C1A4(len, 0, 0);
        } else {
            lbl_8054DC3C->v21(lbl_804A5790, lbl_8054DC50, lbl_8054DC40, avail, len);
            lbl_8054DC40 += avail;
        }
        lbl_8054DC54 = lbl_8054DC50;
    }
    unsigned long used = (unsigned long)(lbl_8054DC54 - lbl_8054DC50);
    unsigned long cur = lbl_8054DC40 + used;
    if (cur > lbl_8054DC5C) {
        lbl_8054DC5C = (cur & ~0x3FFFu) + 0x4000;
        if (lbl_8054DC58 != 0) {
            lbl_8054DC58();
        }
    }
}

// NONMATCHING: 97% register allocation (r30/r31), CR save
extern "C" void fn_8002C82C(long n) {
    if (n == 0) {
        return;
    }
    unsigned long pos = lbl_8054DC80 + n;
    lbl_8054DC80 = pos;
    unsigned long limit = (lbl_8054DC60 != 0) ? lbl_8054DC6C : lbl_8054D0E8;
    unsigned long used = (unsigned long)(lbl_8054DC54 - lbl_8054DC50);
    limit -= used;
    if ((unsigned long)n < limit) {
        lbl_8054DC54 += n;
        return;
    }
    unsigned long rem = (unsigned long)n - limit;
    unsigned long cap = lbl_8054DC7C - lbl_8054DC40;
    if (cap < rem) {
        asm {
            trap
        }
    }
    lbl_8054DC40 += rem;
    if (lbl_8054DC60 != 0) {
        if (lbl_8054DC40 < lbl_8054DC7C) {
            fn_8002C1A4(rem, 0, 0);
        }
    } else {
        unsigned long rest = lbl_8054DC44 - lbl_8054DC40;
        if (rest >= lbl_8054D0E8) {
            rest = lbl_8054D0E8;
        }
        if (rest != 0) {
            lbl_8054DC3C->v21(lbl_804A5790, lbl_8054DC50, lbl_8054DC40, rest, 0);
            lbl_8054DC40 += rest;
        }
    }
    lbl_8054DC54 = lbl_8054DC50;
}

extern "C" unsigned char fn_8002C964(void** cur, unsigned char mode, const char* name) {
    unsigned char v = 0;
    if (mode == 1) {
        long f = 0;
        if (lbl_8054DC34 > 1) {
            f = 1;
        }
        if (f != 0) {
            return 0;
        }
    }
    if (mode == 3 && lbl_8054DC34 == 3) {
        return 0;
    }
    if (lbl_8054DC34 != 0) {
        fn_8002CA14(&v, 1);
    } else if (cur != 0) {
        unsigned char* p = (unsigned char*)*cur;
        v = *p;
        *cur = p + 1;
    }
    return v;
}

unsigned char Priv_Readi8(void** cur, unsigned char mode, const char* name) {
    unsigned char v = 0;
    if (mode == 1) {
        long f = 0;
        if (lbl_8054DC34 > 1) {
            f = 1;
        }
        if (f != 0) {
            return 0;
        }
    }
    if (mode == 3 && lbl_8054DC34 == 3) {
        return 0;
    }
    if (lbl_8054DC34 != 0) {
        fn_8002CA14(&v, 1);
    } else if (cur != 0) {
        unsigned char* p = (unsigned char*)*cur;
        v = *p;
        *cur = p + 1;
    }
    return v;
}

// NONMATCHING: 97% stack slot / register allocation of the 16-bit temporary
short Priv_Readi16(void** cur, unsigned char mode, const char* name) {
    unsigned short v = 0;
    unsigned short tmp;
    if (mode == 1) {
        long f = 0;
        if (lbl_8054DC34 > 1) {
            f = 1;
        }
        if (f != 0) {
            return 0;
        }
    }
    if (mode == 3 && lbl_8054DC34 == 3) {
        return 0;
    }
    if (lbl_8054DC34 != 0) {
        fn_8002CA14(&v, 2);
    } else if (cur != 0) {
        unsigned short* p = (unsigned short*)*cur;
        v = *p;
        *cur = (char*)p + 2;
    }
    tmp = v;
    return (short)__lhbrx(&tmp, 0);
}

// Defined after its callers (fn_8002C964, Priv_Readi8, Priv_Readi16): they call it out of line.
extern "C" void fn_8002CA14(void* dst, unsigned long size) {
    fn_8002C710(size);
    switch (size) {
    case 1:
        *(unsigned char*)dst = *lbl_8054DC54;
        break;
    case 2:
        *(unsigned short*)dst = *(unsigned short*)lbl_8054DC54;
        break;
    case 4:
        *(unsigned long*)dst = *(unsigned long*)lbl_8054DC54;
        break;
    }
    lbl_8054DC54 += size;
    lbl_8054DC80 += size;
}
