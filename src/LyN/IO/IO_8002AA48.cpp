// IO (BIG file archive) functions, 0x8002AA48-0x8002B8B0: small stubs of the IO mouse layer, the BIG shortcut
// and bigfile readers (b_ReadFileShortcutPathPriv, b_ReadFilePriv), the heap-backed read helper fn_8002ACD8,
// the BIG constructor/destructor, Open/Destroy, the TmpBuffer helpers and ReadHeader (big-endian TOC).
// Layout (BIG instance): +0 vptr, +0x404 flags, +0x408 IO_Set tree, +0x40C 0x14D8-byte TOC read by ReadHeader,
// +0x18E4 table of 0x54-byte entries, +0x18EC/+0x18F0 heap arrays, +0x18F4/+0x1900 TmpBuffers,
// +0x190C index into lbl_8054DD10 (slot allocator), +0x1910 table of 0x14-byte records, +0x1974 open flag.
#include "LyN/lyn.h"

struct i64_ {
    unsigned long hi;                  // +0
    unsigned long lo;                  // +4
    i64_& operator=(const i64_& o);
};

struct BIG_tt_FileHeader_ {
    unsigned long w0, w1, w2, w3, w4;  // +0x00 .. +0x10, big-endian words
    i64_ pos;                          // +0x14
    unsigned long w7;                  // +0x1C
};

struct BIG_tt_TmpBuffer_ {
    void* data;                        // +0
    unsigned long n4;                  // +4
    unsigned long cap;                 // +8
};

struct BIG_Access_ {
    unsigned long w0;                  // +0
    unsigned long w4;                  // +4
    BIG_tt_TmpBuffer_* rd;             // +8  ms_BufRead__3BIG
    BIG_tt_TmpBuffer_* wr;             // +C  ms_BufWrite__3BIG
    BIG_tt_TmpBuffer_* b10;            // +10 lbl_804A7FE8
};

extern "C" char lbl_804A807C[0x480];   // heap manager
extern "C" char ms_BufRead__3BIG[0x3C];
extern "C" char ms_BufWrite__3BIG[0x3C];
extern "C" char lbl_804A7FE8[0x40];
extern unsigned long lbl_8054D0F8;
extern unsigned long lbl_8054DC18;     // open mode override
extern unsigned long lbl_8054DC20;     // open count
extern void* lbl_8054DD10;             // slot allocator table

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* fn_8006798C(unsigned long size);
extern "C" void fn_8006799C(void* p);
extern "C" void fn_80024D20(void* t);
extern "C" void fn_80024D24(void* t);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" char* fn_8003C0F4(const char* s, int c);
extern "C" void fn_802A5A10(void* p);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80025044(void* arr, long a);
extern "C" void fn_80025120(void* arr);
extern "C" void* fn_80025884(void* o);
extern "C" long fn_800258C0(void* o, long stride, long cap, long dyn);
extern "C" void* fn_80025A9C(void* o, unsigned long key, long* idxOut);
extern "C" void* fn_80025B18(void* o, unsigned long key, void* payload);
i64_ STD_Endns(i64_ v);
int STD_strcmpi(const char* a, const char* b);
int STD_strncmpi(const char* a, const char* b, int n);
void BAS_SetLastError(...);
void LZO1X_Decompress(unsigned char* src, unsigned long srcLen, unsigned char* dst, unsigned long* outLen);

class BIG {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual long v3(char* path, unsigned long mode);                    // slot 0x14
    virtual void v4();                                                  // slot 0x18
    virtual long v5(void* dst, unsigned long n);                        // slot 0x1C
    virtual void v6();
    virtual void v7();
    virtual long Seek(i64_* pos, long mode);                            // slot 0x28
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void ReadFileHeader(i64_ pos, BIG_tt_FileHeader_* hdr);      // slot 0x40
    virtual void v15();
    virtual long v16(BIG_tt_FileHeader_* hdr, void* a, void* b);        // slot 0x48
    virtual long b_ReadFilePriv(BIG_tt_FileHeader_* hdr, void* a, void* b); // slot 0x4C
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual BIG_Access_* GetAccess();                                   // slot 0x78

    BIG();
    ~BIG();
    void ReadFatFiles();
    void DestroyFat();
    void Destroy();
    void DestroyTmpBuf(BIG_tt_TmpBuffer_* b);
    void DestroyAllTmpBuf();
    long b_RequestTmpBuf(BIG_tt_TmpBuffer_* b, unsigned long n);
    long b_Open(char* path, unsigned long mode, unsigned long flag);
    void ReadHeader();
    void InitBigAccessStructs();
    long b_ReadFileShortcutPathPriv(BIG_tt_FileHeader_* hdr, void* dst);

    char pad004[0x400];
    unsigned long f404;
    void* f408;                        // IO_Set tree
    unsigned long f40C, f410, f414, f418, f41C;
    i64_ f420;
    i64_ f428;
    unsigned long f430, f434, f438, f43C, f440, f444;
    i64_ f448;
    unsigned long f450, f454, f458, f45C;
    char pad460[0x18E4 - 0x460];
    void* f18E4;                       // table of 0x54-byte entries
    void* f18E8;
    void* f18EC;
    void* f18F0;
    BIG_tt_TmpBuffer_ f18F4;
    BIG_tt_TmpBuffer_ f1900;
    void* f190C;                       // slot index (4 bytes)
    char pad1910[0x1974 - 0x1910];
    unsigned long f1974;
};

extern "C" long fn_8002AA48() { return 0; }
extern "C" long fn_8002AA50() { return 0; }
extern "C" float fn_8002AA58() { return 0.0f; }
extern "C" void fn_8002AA60() {}
extern "C" long fn_8002AA64() { return 0; }
extern "C" void fn_8002AA6C() {}
extern "C" void fn_8002AA70(void* p) {}

long BIG::b_ReadFileShortcutPathPriv(BIG_tt_FileHeader_* hdr, void* dst) {
    unsigned long tmp;
    if (hdr->w0 < 0x400) {
        fn_800068C0("[BIGfile]ERR1220: The shortcut $k%x has not the correct size. Please execute a check shortcut.",
                    *(unsigned long*)((char*)f18E4 + hdr->w7 * 0x54 + 0x44));
        if (!b_RequestTmpBuf(&f18F4, hdr->w0)) return 0;
        if (!v5(f18F4.data, hdr->w0)) return 0;
        LZO1X_Decompress((unsigned char*)f18F4.data, hdr->w0, (unsigned char*)dst, &tmp);
    } else {
        if (!v5(dst, hdr->w0)) return 0;
    }
    return 1;
}

// NONMATCHING: 94% the target loads hdr->w0 at entry and builds the Seek position twice (0x10 and 0x18 temps)
long BIG::b_ReadFilePriv(BIG_tt_FileHeader_* hdr, void* a, void* b) {
    unsigned long tmp;
    if (hdr->w3 & 1) return v16(hdr, a, b);
    if (a == 0) {
        i64_ p;
        p.hi = 0;
        p.lo = hdr->w0;
        Seek(&p, 4);
    } else if (hdr->w0 < hdr->w1) {
        void* buf = fn_80040290(lbl_804A807C, hdr->w0);
        if (!buf) return 0;
        if (!v5(buf, hdr->w0)) {
            fn_80040488(lbl_804A807C, buf);
            return 0;
        }
        LZO1X_Decompress((unsigned char*)buf, hdr->w0, (unsigned char*)a, &tmp);
        fn_80040488(lbl_804A807C, buf);
    } else {
        if (!v5(a, hdr->w0)) return 0;
    }
    if (b != 0) return v5(b, hdr->w2);
    return 1;
}

// BIG::p_ReadFileTmpWPos in Rabbids 4: reads the file header at pos, clamps the uncompressed size (w1) to
// lbl_8054D0F8, reads the file into a heap block (useAlloc) or the shared read TmpBuffer, appends a 0 byte.
extern "C" void* fn_8002ACD8(BIG* self, const i64_ pos, unsigned long* outSize, unsigned long useAlloc, unsigned long heapIdx) {
    BIG_tt_FileHeader_ hdr;
    void* buf;
    self->ReadFileHeader(pos, &hdr);
    unsigned long n = lbl_8054D0F8;
    if (n > hdr.w1) n = hdr.w1;
    hdr.w1 = n;
    if (outSize) *outSize = hdr.w1;
    if (useAlloc) {
        if (heapIdx) {
            buf = fn_80040290(lbl_804A807C, hdr.w1 + 1);
        } else {
            unsigned long size = hdr.w1 + 1;
            unsigned long* tab = fn_802CC540(0);
            char* heap = lbl_804A807C;
            unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
            buf = fn_800400DC(heap, size, *(void**)(heap + idx * 0x2c + 0x3c));
        }
        if (!buf) return 0;
    } else {
        if (!self->b_RequestTmpBuf(self->GetAccess()->rd, hdr.w1 + 1)) return 0;
        buf = self->GetAccess()->rd->data;
    }
    if (!self->b_ReadFilePriv(&hdr, buf, 0)) {
        if (useAlloc) {
            if (heapIdx) fn_80040488(lbl_804A807C, buf);
            else fn_800403C4(lbl_804A807C, buf);
        }
        return 0;
    }
    ((char*)buf)[hdr.w1] = 0;
    return buf;
}

// NONMATCHING: 99% only the vtable symbol name differs (__vt__3BIG for lbl_804499F0)
BIG::BIG() {
    memset(&f18F4, 0, 0xc);
    memset(&f1900, 0, 0xc);
    memset(pad004, 0, 0x400);
    memset(&f40C, 0, 0x14d8);
    memset(&f40C, 0, 0x14d8);
    f408 = 0;
    f18E4 = 0;
    f18E8 = 0;
    f18EC = 0;
    f18F0 = 0;
    f1974 = 0;
    f190C = 0;
    f404 = 0;
}

// NONMATCHING: 98% register allocation; the implicit delete calls __dl__FPv where the target calls fn_802A5A10
BIG::~BIG() {
    if (f190C) {
        void* tbl = lbl_8054DD10;
        unsigned long idx = *(unsigned long*)f190C;
        fn_80024D20(tbl);
        *(unsigned long*)((char*)tbl + idx * 4 + 0x18) = 0;
        fn_80024D24(tbl);
        if (f190C) fn_8006799C(f190C);
        f190C = 0;
    }
}

// NONMATCHING: 99% register allocation of the slot index and the table pointer
void BIG::InitBigAccessStructs() {
    unsigned long* slot = (unsigned long*)fn_8006798C(4);
    f190C = slot;
    unsigned long idx = (unsigned long)-1;
    void* tbl = lbl_8054DD10;
    fn_80024D20(tbl);
    for (unsigned long i = 0; i < 0x14; i++) {
        if (*(unsigned long*)((char*)tbl + 0x18 + i * 4) == 0) {
            *(unsigned long*)((char*)tbl + 0x18 + i * 4) = 1;
            idx = i;
            break;
        }
    }
    fn_80024D24(tbl);
    *slot = idx;
    for (unsigned long k = 0; k < 5; k++) {
        *(unsigned long*)((char*)this + 0x1910 + k * 0x14) = 0;
        *(unsigned long*)((char*)this + 0x1914 + k * 0x14) = 0;
    }
    if (lbl_8054DC20 == 0) {
        memset_generic(ms_BufRead__3BIG, 0, 0xc);
        memset_generic(ms_BufWrite__3BIG, 0, 0xc);
        memset_generic(lbl_804A7FE8, 0, 0xc);
    }
    BIG_Access_* acc = GetAccess();
    acc->w0 = 1;
    acc->rd = (BIG_tt_TmpBuffer_*)ms_BufRead__3BIG;
    acc->wr = (BIG_tt_TmpBuffer_*)ms_BufWrite__3BIG;
    acc->b10 = (BIG_tt_TmpBuffer_*)lbl_804A7FE8;
}

extern "C" void fn_8002B138(BIG* self) {
    if (lbl_8054DC20 == 0) {
        BIG_Access_* acc = self->GetAccess();
        self->DestroyTmpBuf(acc->rd);
        self->DestroyTmpBuf(acc->wr);
        self->DestroyTmpBuf(acc->b10);
    }
}

long BIG::b_Open(char* path, unsigned long mode, unsigned long flag) {
    unsigned long m = mode;
    if (lbl_8054DC18) m = 1;
    f1974 = flag;
    if (!v3(path, m)) return 0;
    lbl_8054DC20 = lbl_8054DC20 + 1;
    ReadHeader();
    if (f40C != 0x454241) {
        BAS_SetLastError("This is not a valid bigfile");
        v4();
        return 0;
    }
    void* tree = fn_8001CBD8(lbl_804A807C, 0x1c);
    if (tree) tree = fn_80025884(tree);
    f408 = tree;
    fn_800258C0(f408, 8, f430, 1);
    f18E4 = fn_8001CBD8(lbl_804A807C, 0x54 * f430);
    memset(f18E4, 0, 0x54 * f430);
    f18EC = fn_8001CBD8(lbl_804A807C, 0xc * f418);
    f18F0 = fn_8001CBD8(lbl_804A807C, 0xc * f41C);
    ReadFatFiles();
    DestroyFat();
    char* dot = fn_8003C0F4(path, '.');
    if (dot) {
        if (STD_strcmpi(dot, ".bf") == 0) {
            char* sep = fn_8003C0F4(path, 0x5c);
            char* name = sep ? sep + 1 : path;
            if (STD_strncmpi(name, "RGH", 3) == 0) f404 = f404 | 1;
        }
    }
    return 1;
}

void BAS_SetLastError(...) {}

void BIG::DestroyFat() {
    if (f18E4) fn_800403C4(lbl_804A807C, f18E4);
    if (f18E8) fn_800403C4(lbl_804A807C, f18E8);
    if (f18EC) fn_800403C4(lbl_804A807C, f18EC);
    if (f18F0) fn_800403C4(lbl_804A807C, f18F0);
    f18E4 = 0;
    f18E8 = 0;
    f18EC = 0;
    f18F0 = 0;
}

void BIG::Destroy() {
    v4();
    if (f408) {
        fn_80025120(f408);
        void* t = f408;
        if (t) {
            fn_80025044(t, 0);
            fn_800403C4(lbl_804A807C, t);
        }
        f408 = 0;
    }
    DestroyFat();
    lbl_8054DC20 = lbl_8054DC20 - 1;
    fn_8002B138(this);
    DestroyTmpBuf(&f18F4);
    DestroyTmpBuf(&f1900);
    f404 = 0;
}

long BIG::b_RequestTmpBuf(BIG_tt_TmpBuffer_* b, unsigned long n) {
    if (n > b->cap) {
        unsigned long size = n + 0x1000;
        b->cap = size;
        if (b->data == 0) {
            b->data = fn_8001CBD8(lbl_804A807C, size);
            if (!b->data) return 0;
        } else {
            void* p = fn_800404E8(lbl_804A807C, b->data, size);
            if (!p) return 0;
            b->data = p;
        }
    }
    return 1;
}

void BIG::DestroyTmpBuf(BIG_tt_TmpBuffer_* b) {
    void* d = b->data;
    b->n4 = 0;
    b->cap = 0;
    if (d) {
        fn_800403C4(lbl_804A807C, d);
        b->data = 0;
    }
}

void BIG::DestroyAllTmpBuf() {
    fn_8002B138(this);
    DestroyTmpBuf(&f18F4);
    DestroyTmpBuf(&f1900);
}

extern "C" void* fn_8002B620(BIG* self, unsigned long key, void* payload) {
    return fn_80025B18(self->f408, key, payload);
}

extern "C" i64_ fn_8002B628(BIG* self, unsigned long key) {
    i64_ def;
    def.lo = 0xffffffff;
    def.hi = 0xffffffff;
    void* p = fn_80025A9C(self->f408, key, 0);
    if (p) {
        i64_ r = *(i64_*)p;
        return r;
    }
    return def;
}

static inline void BIG_BeWord(unsigned long* p) {
    unsigned long t = *p;
    *p = __lwbrx(&t, 0);
}
// NONMATCHING: 98% the target keeps two zeroed i64 locals (0x80/0x84) that are not reproduced
void BIG::ReadHeader() {
    i64_ z;
    z.hi = 0;
    z.lo = 0;
    Seek(&z, 1);
    v5(&f40C, 0x14d8);
    BIG_BeWord(&f40C);
    BIG_BeWord(&f410);
    BIG_BeWord(&f414);
    BIG_BeWord(&f418);
    BIG_BeWord(&f41C);
    {
        i64_ t = f420;
        f420 = STD_Endns(t);
        i64_ u = f428;
        f428 = STD_Endns(u);
    }
    BIG_BeWord(&f430);
    BIG_BeWord(&f434);
    BIG_BeWord(&f438);
    BIG_BeWord(&f43C);
    BIG_BeWord(&f440);
    BIG_BeWord(&f444);
    {
        i64_ t = f448;
        f448 = STD_Endns(t);
    }
    BIG_BeWord(&f450);
    BIG_BeWord(&f454);
    BIG_BeWord(&f458);
    BIG_BeWord(&f45C);
}
