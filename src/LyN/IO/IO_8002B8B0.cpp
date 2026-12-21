// IO (BIG file archive / stream engine) functions, 0x8002B8B0-0x8002CC1C: big-endian header and
// key helpers (STD_Endns, BIG_Endns), BIG::ReadFileHeader and its async variant, the BIG stream
// position and throttle globals, the TOOvector<Ul> table loader, and the buffered Priv_Read* helpers.
// BIG::ReadFatFiles walks the FAT blocks (12-byte BIG_tt_FatDesc_ at BIG +0x18EC) and converts the 0xC8-byte
// disc file records into 0x54-byte BIG_tt_File_ entries (BIG +0x18E4), 0x200 records per read.
// fn_8002C1A4 is the packed-stream (LZO1X) block loader used by the buffered reader (fn_8002C4E8/C710/C82C).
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

struct BIG_tt_FatDesc_ {               // 12 bytes, one per FAT block (big-endian on disc)
    unsigned long n;                   // +0 files in this block
    i64_ next;                         // +4 position of the next block
};

struct BIG_tt_File_ {                  // 0x54 bytes, in-memory file entry (BIG +0x18E4)
    char name[0x40];                   // +0x00
    unsigned long f40;                 // +0x40
    unsigned long key;                 // +0x44
    i64_ pos;                          // +0x48 (hi == 0xFFFFFFFF: no data)
    unsigned short f50;                // +0x50
};

struct BIG_tt_DiskFile_ {              // 0xC8 bytes, file entry as stored in the FAT (big-endian)
    char name[0x58];                   // +0x00 (0x40 used)
    unsigned long f58;                 // +0x58
    char pad5C[0x64 - 0x5C];
    unsigned long key;                 // +0x64
    i64_ pos;                          // +0x68
    unsigned short f70;                // +0x70
    char pad72[0xC8 - 0x72];
};

class TOOsarray {
public:
    void SetFastMode(unsigned long mode);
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
    void Seek2(i64_ pos, long mode) { Seek(&pos, mode); }
    void v6b(void* dst, unsigned long n, i64_ pos, void (*cb)(long, void*), void* state) { v6(dst, n, &pos, cb, state); }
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
    void ReadFatFiles();
    void ReadFileHeader(i64_ pos, BIG_tt_FileHeader_* hdr);
    void b_ReadFileHeaderAsync(i64_ pos, BIG_tt_FileHeader_* hdr, void* cb);

    char pad004[0x408 - 0x4];
    TOOsarray* f408;                   // +0x408 key -> file index set
    char pad40C[0x418 - 0x40C];
    unsigned long f418;                // +0x418 number of FAT blocks
    char pad41C[0x420 - 0x41C];
    i64_ f420;                         // +0x420 position of the first FAT block
    char pad428[0x438 - 0x428];
    unsigned long f438;                // +0x438 number of files
    char pad43C[0x18E4 - 0x43C];
    BIG_tt_File_* f18E4;               // +0x18E4 file entries
    char pad18E8[0x18EC - 0x18E8];
    BIG_tt_FatDesc_* f18EC;            // +0x18EC FAT block descriptors
};

template <class T, class U, int N>
class TOOvector {
public:
    bool SetMaxSize(unsigned long n);
    T* data;                           // +0x00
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
extern unsigned long lbl_8054DC78;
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

extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" char* fn_8003C164(char* d, const char* s, unsigned long n);   // strncpy
extern "C" void fn_8002B620(BIG* self, unsigned long key, i64_* pos);
extern "C" void fn_802AB9F8(void* dst, void* src, unsigned long n);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_8002C0E4(TOOvector<unsigned long, unsigned long, 0>* v, unsigned long n);
extern "C" i64_ fn_8002B628(BIG* self, unsigned long v);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long a);
extern "C" void fn_8002C1A4(unsigned long dst, unsigned long skip, unsigned long init);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void LZO1X_Decompress(unsigned char* src, unsigned long srcLen, unsigned char* dst, unsigned long* outLen);
extern "C" void fn_8002C710(unsigned long n);
extern "C" void fn_8002CA14(void* dst, unsigned long size);


inline unsigned long STD_Endns32(unsigned long v) {
    return __lwbrx(&v, 0);
}

i64_ STD_Endns(i64_ v) {
    i64_ r = v;
    r.hi = STD_Endns32(r.hi);
    r.lo = STD_Endns32(r.lo);
    return r;
}

inline unsigned short STD_Endns16(unsigned short v) {
    return __lhbrx(&v, 0);
}

// The nested helper and the by-value i64_ wrapper only reproduce the target's stack-slot order.
inline unsigned long STD_Endns32b(unsigned long v) {
    return STD_Endns32(v);
}

inline void STD_EndnsTo64(i64_& d, i64_ s) {
    d = STD_Endns(s);
}

// Locals are declared up front in this order to get the target's register allocation.
void BIG::ReadFatFiles() {
    unsigned long n;
    BIG_tt_File_* dst;
    BIG_tt_DiskFile_* src;
    unsigned long fat;
    unsigned long first;
    unsigned long done;
    unsigned long total;
    unsigned long remaining;
    BIG_tt_DiskFile_* buf;
    BIG_tt_File_* e;
    unsigned long i;
    unsigned long chunk;
    i64_ pos;

    buf = (BIG_tt_DiskFile_*)fn_800400DC(lbl_804A807C, 0x200 * sizeof(BIG_tt_DiskFile_), 1);
    memset(buf, 0, 0x200 * sizeof(BIG_tt_DiskFile_));
    f408->SetFastMode(1);
    first = 0;
    fat = 0;
    pos = f420;
    remaining = f438;
    total = 0;
    while (fat < f418) {
        i64_ p = pos;
        Seek(&p, 1);
        v5(&f18EC[fat], sizeof(BIG_tt_FatDesc_));
        BIG_tt_FatDesc_* d = &f18EC[fat];
        d->n = STD_Endns32(d->n);
        STD_EndnsTo64(d->next, d->next);
        n = f18EC[fat].n;
        if (remaining < n) {
            n = remaining;
        }
        for (done = 0; done < n; done += chunk) {
            chunk = n - done > 0x200 ? 0x200 : n - done;
            v5(buf, chunk * sizeof(BIG_tt_DiskFile_));
            e = &f18E4[first + done];
            for (i = 0; i < chunk; i++) {
                src = &buf[i];
                dst = &e[i];
                fn_8003C164(dst->name, src->name, 0x40);
                dst->name[0x3F] = 0;
                dst->f40 = STD_Endns32b(src->f58);
                dst->key = STD_Endns32(src->key);
                STD_EndnsTo64(dst->pos, src->pos);
                dst->f50 = STD_Endns16(src->f70);
            }
        }
        total += f18EC[fat].n;
        remaining -= f18EC[fat].n;
        if (total > f438) {
            total = f438;
        }
        for (unsigned long j = first; j < total; j++) {
            if (f18E4[j].pos.hi != 0xFFFFFFFF) {
                i64_ q = f18E4[j].pos;
                fn_8002B620(this, f18E4[j].key, &q);
            }
        }
        first += f18EC[fat].n;
        pos = f18EC[fat++].next;
    }
    f408->SetFastMode(0);
    fn_800403C4(lbl_804A807C, buf);
}

void BIG_Endns(BIG_tt_FileHeader_& h);

void BIG::ReadFileHeader(const i64_ pos, BIG_tt_FileHeader_* hdr) {
    i64_ p = pos;
    Seek(&p, 1);
    v5(hdr, 0x20);
    BIG_Endns(*hdr);
}

// Four explicit temporaries declared in reverse order give the target's stack slots; the last two
// fields use the inline helper.
void BIG_Endns(BIG_tt_FileHeader_& h) {
    unsigned long t3, t2, t1, t0;
    t0 = h.w0;
    h.w0 = __lwbrx(&t0, 0);
    t1 = h.w1;
    h.w1 = __lwbrx(&t1, 0);
    t2 = h.w2;
    h.w2 = __lwbrx(&t2, 0);
    t3 = h.w3;
    h.w3 = __lwbrx(&t3, 0);
    h.w4 = STD_Endns32(h.w4);
    h.pos = STD_Endns(h.pos);
    h.w7 = STD_Endns32(h.w7);
}

void ReadFileHeaderAsyncCB(long, void* p) {
    BIG_AsyncCB_* s = (BIG_AsyncCB_*)p;
    BIG_Endns(*s->hdr);
    ((void (*)())s->cb)();
}

// By-value position wrappers (Seek2/v6b) reproduce the target's temporaries; the plain `i64_ p = pos` form does not.
void BIG::b_ReadFileHeaderAsync(const i64_ pos, BIG_tt_FileHeader_* hdr, void* cb) {
    lbl_8054DC28.hdr = hdr;
    lbl_8054DC28.cb = cb;
    Seek2(pos, 1);
    v6b(hdr, 0x20, pos, ReadFileHeaderAsyncCB, &lbl_8054DC28);
}

bool BIG_b_IsBinaryData() {
    return lbl_8054DC34 != 0;
}

extern "C" unsigned long fn_8002BE14() {
    return lbl_8054DC80;
}

extern "C" unsigned long fn_8002BE1C(unsigned long v, unsigned long sub, unsigned long mode) {
    switch (mode) {
    case 5:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFBDFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFBEFFFFF;
        case 3: return (v | 0xFFF00000) & 0xFBFFFFFF;
        }
        break;
    case 7:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFADFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFAEFFFFF;
        case 3: return (v | 0xFFF00000) & 0xFAFFFFFF;
        }
        break;
    case 4:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFCDFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFCEFFFFF;
        case 3: return (v | 0xFFF00000) & 0xFCFFFFFF;
        }
        break;
    case 6:
        return v;
    case 3:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFDDFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFDEFFFFF;
        case 3: return (v | 0xFFF00000) & 0xFDFFFFFF;
        }
        break;
    case 2:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFEDFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFEEFFFFF;
        case 3: return (v | 0xFFF00000) & 0xFEFFFFFF;
        }
        break;
    case 1:
        switch (sub) {
        case 2: return (v | 0xFFF00000) & 0xFFDFFFFF;
        case 1: return (v | 0xFFF00000) & 0xFFEFFFFF;
        case 3: return v | 0xFFF00000;
        }
        break;
    }
    return 0;
}

// Reads the block table from the staging buffer: [0] = count, then one packed size per block.
extern "C" void fn_8002C038() {
    unsigned long tmp = lbl_8054DC64[0];
    unsigned long n = __lwbrx(&tmp, 0);
    unsigned long bytes = (n + 1) << 2;
    fn_8002C0E4(&lbl_804A57B4, n);
    for (unsigned long i = 0; i < n; i++) {
        lbl_804A57B4.data[i] = STD_Endns32(*(unsigned long*)((char*)lbl_8054DC64 + (i + 1) * 4));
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
bool TOOvector<T, U, N>::SetMaxSize(unsigned long n) {
    if (n != max) {
        if (count > n) {
            count = n;
        }
        T* p = (T*)fn_800404E8(&lbl_804A807C, data, n * 4);
        if (n != 0 && p == 0) {
            return false;
        }
        data = p;
        max = n;
    }
    return true;
}

// NONMATCHING: 99.8% registers r3/r6 swapped in the whole-block skip branch
// Packed-stream block loader. The stream is a list of blocks of at most 0x3FFFC bytes whose packed sizes
// are in lbl_804A57B4 (0 = stored block). lbl_8054DC64 = staging buffer of packed data (lbl_8054D0E8 bytes),
// lbl_8054DC74 = read offset in it, lbl_8054DC70 = bytes left in it, lbl_8054DC78 = bytes fetched from the
// source (total lbl_8054DC44), lbl_8054DC68 = current block. Unpacks the current block to
// lbl_8054DC50 + dst, dropping its first `skip` bytes; init = start of stream (reads the block table first).
extern "C" void fn_8002C1A4(unsigned long dst, unsigned long skip, unsigned long init) {
    unsigned long outLen = 0;
    long packed = 1;
    if (init) {
        lbl_8054DC78 = 0;
        lbl_8054DC70 = 0;
        lbl_8054DC74 = 0;
        lbl_804A57B4.SetMaxSize(0x20);
        fn_8002C0E4(&lbl_804A57B4, 1);
        lbl_804A57B4.data[0] = lbl_8054DC44 > 0x3FFFC ? 0x3FFFC : lbl_8054DC44;
        if (lbl_8054DC64 == 0) {
            unsigned long size = lbl_8054D0E8;
            unsigned long* h = (unsigned long*)fn_80007368(lbl_804A807C);
            lbl_8054DC64 = (unsigned long*)fn_800401B0(lbl_804A807C, size, 0x20, h[9]);
        }
    } else {
        if (lbl_804A57B4.data[lbl_8054DC68] == 0) {
            packed = 0;
            unsigned long left = lbl_8054DC44 - lbl_8054DC78;
            lbl_804A57B4.data[lbl_8054DC68] = left < 0x3FFFC ? left : 0x3FFFC;
        }
        if (skip >= 0x3FFFC) {
            if (lbl_804A57B4.data[lbl_8054DC68] > lbl_8054DC70) {
                lbl_8054DC78 += lbl_804A57B4.data[lbl_8054DC68] - lbl_8054DC70;
                lbl_8054DC70 = 0;
                lbl_8054DC74 = 0;
            } else {
                lbl_8054DC70 -= lbl_804A57B4.data[lbl_8054DC68];
                lbl_8054DC74 += lbl_804A57B4.data[lbl_8054DC68];
            }
            lbl_8054DC68++;
            fn_8002C1A4(dst, skip - 0x3FFFC, 0);
            return;
        }
    }
    if (lbl_8054DC70 < lbl_804A57B4.data[lbl_8054DC68]) {
        if (lbl_8054DC70 != 0) {
            fn_802AB9F8(lbl_8054DC64, (unsigned char*)lbl_8054DC64 + lbl_8054DC74, lbl_8054DC70);
        }
        unsigned long n = 0x3FFFC - lbl_8054DC70;
        lbl_8054DC74 = 0;
        if (lbl_8054DC44 - lbl_8054DC78 < n) {
            n = lbl_8054DC44 - lbl_8054DC78;
        }
        lbl_8054DC3C->v21(lbl_804A5790, (unsigned char*)lbl_8054DC64, lbl_8054DC78, n, lbl_8054DC70);
        lbl_8054DC78 += n;
        lbl_8054DC70 += n;
    }
    if (init) {
        fn_8002C038();
        fn_8002C1A4(dst, skip, 0);
        return;
    }
    if (packed) {
        LZO1X_Decompress((unsigned char*)lbl_8054DC64 + lbl_8054DC74, lbl_804A57B4.data[lbl_8054DC68],
                         lbl_8054DC50 + dst, &outLen);
    } else {
        outLen = lbl_804A57B4.data[lbl_8054DC68];
        memcpy(lbl_8054DC50 + dst, (unsigned char*)lbl_8054DC64 + lbl_8054DC74, lbl_804A57B4.data[lbl_8054DC68]);
    }
    lbl_8054DC70 -= lbl_804A57B4.data[lbl_8054DC68];
    lbl_8054DC74 += lbl_804A57B4.data[lbl_8054DC68];
    if (skip != 0) {
        fn_802AB9F8(lbl_8054DC50, lbl_8054DC50 + skip, outLen - skip);
    }
    lbl_8054DC6C = outLen + dst - skip;
    lbl_8054DC40 += outLen - skip;
    lbl_8054DC68++;
}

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
                unsigned long m = lbl_8054D0E8 <= lbl_8054DC44 ? lbl_8054D0E8 : lbl_8054DC44;
                self->v21(lbl_804A5790, lbl_8054DC50, 0, m, 0);
                lbl_8054DC40 = lbl_8054D0E8 <= lbl_8054DC44 ? lbl_8054D0E8 : lbl_8054DC44;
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

// NONMATCHING: 99.4% register allocation (r7/r8 for the buffer base and offset); logic verified
extern "C" void fn_8002C710(unsigned long n) {
    unsigned long limit = (lbl_8054DC60 != 0) ? lbl_8054DC6C : lbl_8054D0E8;
    unsigned long off = (unsigned long)(lbl_8054DC54 - lbl_8054DC50);
    if (n + off > limit) {
        unsigned long avail;
        unsigned long len;
        len = limit - off;
        avail = lbl_8054DC7C - lbl_8054DC40;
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

// NONMATCHING: 98.7% register allocation (the asm trap makes CW keep temporaries in r29-r31)
extern "C" void fn_8002C82C(long n) {
    if (n == 0) {
        return;
    }
    lbl_8054DC80 += n;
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
            fn_8002C1A4(0, rem, 0);
        }
    } else {
        unsigned long rest = lbl_8054DC44 - lbl_8054DC40;
        rest = rest < lbl_8054D0E8 ? rest : lbl_8054D0E8;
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

short Priv_Readi16(void** cur, unsigned char mode, const char* name) {
    short v = 0;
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
        short* p = (short*)*cur;
        v = *p;
        *cur = (char*)p + 2;
    }
    return STD_Endns16(v);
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
