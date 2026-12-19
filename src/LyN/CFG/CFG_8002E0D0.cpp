// CFG / BIG file archive functions, main.dol 0x8002E0D0-0x8002EAA4: the TOOvector<Ul,Ul,0> ctor and deleting dtor,
// the reference-table readers (RefsReadFileHeaderAsync and its callback, pt_RefsReadFileTmpWPos), the BIG_S
// constructor/destructor and its file wrappers (create/open/read/write/seek/lock/unlock), the shortcut reader,
// and the platform name lookups (CFG_pz_GetPlatformString, fn_8002EA28).
// BIG_S: vptr at +0, the BIG virtual slots are at 0x08 + 4*index. vf28() returns a file record (BIG_Ret_):
// handle at +4, TmpBuffer* at +8.
#include "LyN/lyn.h"

struct i64_ {
    unsigned long hi;                  // +0
    unsigned long lo;                  // +4
    i64_& operator=(const i64_& o) { hi = o.hi; lo = o.lo; return *this; }   // __as__4i64_FRC4i64_ (0x8002B8E4)
};

struct BIG_tt_TmpBuffer_ {
    void* data;                        // +0
    unsigned long n4;                  // +4
    unsigned long cap;                 // +8
};

struct BIG_tt_FileHeader_ {
    unsigned long w0, w1, w2, w3, w4;  // +0x00 .. +0x10, big-endian words
    i64_ pos;                          // +0x14
    unsigned long w7;                  // +0x1C
};

struct BIG_Ret_ {
    unsigned long w0;                  // +0
    void* handle;                      // +4
    BIG_tt_TmpBuffer_* tb;             // +8
};

struct BIG_RefsAsync_ {                // lbl_804A57C0: state of the async reference read
    unsigned long count;               // +0 number of 12-byte entries
    unsigned long* entries;            // +4 destination buffer
    void (*cb)();                      // +8 user completion callback, called with no arguments
    unsigned long pad;                 // +0xC
};

extern "C" char lbl_804A807C[0x480];       // heap manager
extern "C" char lbl_80449A70[0x80];        // vtable of BIG_S
extern "C" const char* lbl_80449AF0[6];    // platform name table (5 names + NULL)
extern BIG_RefsAsync_ lbl_804A57C0;

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_802A5A10(void* p);
extern "C" void fn_8002B138(void* self);
extern "C" void __ct__3BIGFv(void* self);
extern "C" void* __dt__3BIGFv(void* self, short del);
extern "C" void fn_8003C134(char* dst, const char* src);
extern "C" void* fn_8003D040(const char* path);
extern "C" void* fn_8003D048(const char* path, unsigned long mode);
extern "C" void* fn_8003D1B4(char* path);
extern "C" void fn_8003D370(void* h);
extern "C" long fn_8003D550(void* h, void* dst, unsigned long n);
extern "C" long fn_8003DA60(void* h, i64_ pos, void* dst, unsigned long n, void* cb, void* st);
extern "C" long fn_8003DCE0(void* h, void* src, unsigned long n);
extern "C" i64_ fn_8003DD08(void* h, i64_ pos, unsigned long mode);
extern "C" void fn_8003DDC4(void* h, i64_ pos, unsigned long a, unsigned long b);
extern "C" void fn_8003DDCC(void* h, i64_ pos, unsigned long a);
extern "C" unsigned long fn_8003DDD4(unsigned long* p);
extern "C" long fn_8003DDD8(unsigned long* a, unsigned long* b);
extern "C" i64_ fn_8003DDA4(void* h);
extern "C" int fn_8003C0FC(const char* s);
int STD_strncmpi(const char* a, const char* b, int n);
void BAS_SetLastError(...);
i64_ i64_64Add32(i64_ a, unsigned long b);

class BIG {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual long v6(void* dst, unsigned long n, i64_ pos, void (*cb)(long, void*), void* state);  // slot 0x20
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void ReadFileHeader(const i64_ pos, BIG_tt_FileHeader_* hdr);   // slot 0x40
    virtual void vf15();
    virtual void vf16();
    virtual long vf17(void* hdr, unsigned long mode, void* buf); // slot 0x4C
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual BIG_Ret_* vf28();                                   // slot 0x78

    void Destroy();
    void InitBigAccessStructs();
    int b_RequestTmpBuf(BIG_tt_TmpBuffer_* tb, unsigned long n);
    int b_ReadFileShortcutPathPriv(BIG_tt_FileHeader_* hdr, void* dst);
    void* pt_RefsReadFileTmpWPos(const i64_ pos, unsigned long* outCount, unsigned long alloc);
    long RefsReadFileHeaderAsync(BIG_tt_FileHeader_* hdr, void* a, unsigned long b, const i64_ c, void* d);
};

class BIG_S : public BIG {
public:
    long b_IOCreateBigFile(char* path);
    long b_IOOpenBigFile(char* path, unsigned long mode);
    void IOCloseBigFile();
    long b_IOReadBigFile(void* dst, unsigned long n);
    long b_IOReadBigFileAsync(void* dst, unsigned long n, const i64_ pos, void* cb, void* state);
    long b_IOWriteBigFile(void* src, unsigned long n);
    i64_ i64_IOSeekBigFile(const i64_ pos, unsigned long mode);
    void b_IOLockBigFile(const i64_ pos, unsigned long a, unsigned long b);
    void b_IOUnlockBigFile(const i64_ pos, unsigned long a);
    long i32_IOCompareTime64BigFile(unsigned long* a, unsigned long* b);
    i64_ i64_IOGetFileLength();
    long b_ReadFileShortcutPriv(BIG_tt_FileHeader_* hdr, void* dst, void* unused);
};

// TOOvector<T, U, N>: dynamic array {data, count, max}; storage comes from the K3D heap lbl_804A807C.
template <class T, class U, int N>
struct TOOvector {
    T* data;                           // +0x00
    U count;                           // +0x04
    U max;                             // +0x08
    TOOvector();
    ~TOOvector();
    bool SetMaxSize(U n);              // 0x8002C124, another TU
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// ---- 0x8002E0D0 TOOvector<Ul,Ul,0>::TOOvector ----
template <class T, class U, int N>
TOOvector<T, U, N>::TOOvector() {
    data = 0;
    count = 0;
    max = 0;
}

// ---- 0x8002E0E4 TOOvector<Ul,Ul,0>::~TOOvector (deleting when the flag is > 0) ----
template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

// explicit instantiations: nothing in this file uses the vector, the members are emitted here for their callers
template TOOvector<unsigned long, unsigned long, 0>::TOOvector();
template TOOvector<unsigned long, unsigned long, 0>::~TOOvector();


// pt_RefsReadFileTmpWPos: reads the file header (slot 0x40, ReadFileHeader; w2 = size of the reference table),
// then the reference table itself (12-byte entries) into a heap block (alloc != 0) or the archive's temp buffer,
// and byte-swaps it. Returns the buffer (zero-filled when the table is empty), or 0 on failure.
void* BIG::pt_RefsReadFileTmpWPos(const i64_ pos, unsigned long* outCount, unsigned long alloc) {
    unsigned long bytes;
    void* buf;
    unsigned long n;
    BIG_tt_FileHeader_ info;
    ReadFileHeader(pos, &info);
    n = info.w2 / 12;
    if (outCount != 0) {
        *outCount = n;
    }
    bytes = 12;
    if (info.w2 != 0) {
        bytes = info.w2;
    }
    if (alloc != 0) {
        unsigned long* t = fn_802CC540(0);
        char* heap = lbl_804A807C;
        buf = fn_800400DC(heap, bytes, *(void**)(heap + (t != 0 ? t[*(unsigned long*)(heap + 0x388)] : 0) * 0x2c + 0x3c));
        if (buf == 0) {
            return 0;
        }
    } else {
        BIG_Ret_* r = vf28();
        if (!b_RequestTmpBuf(r->tb, bytes)) {
            return 0;
        }
        r = vf28();
        buf = r->tb->data;
    }
    if (info.w2 == 0) {
        memset(buf, 0, bytes);
        return buf;
    }
    if (!vf17(&info, 0, buf)) {
        return 0;
    }
    unsigned long* e = (unsigned long*)buf;
    for (unsigned long i = 0; i < n; i++) {
        unsigned long t0, t1, t2;
        t0 = e[0];
        e[0] = __lwbrx(&t0, 0);
        t1 = e[1];
        e[1] = __lwbrx(&t1, 0);
        t2 = e[2];
        e[2] = __lwbrx(&t2, 0);
        e += 3;
    }
    return buf;
}

// Completion callback of RefsReadFileHeaderAsync: byte-swaps the entries, then calls the user callback with NO
// arguments (the target leaves r3 = &t2: the callback is a plain void(*)(), as in ReadFileHeaderAsyncCB).
void RefsReadFileHeaderAsyncCB(long arg, void* st) {
    BIG_RefsAsync_* s = (BIG_RefsAsync_*)st;
    unsigned long* e = s->entries;
    for (unsigned long i = 0; i < s->count; i++) {
        unsigned long t0, t1, t2;
        t0 = e[0];
        e[0] = __lwbrx(&t0, 0);
        t1 = e[1];
        e[1] = __lwbrx(&t1, 0);
        t2 = e[2];
        e[2] = __lwbrx(&t2, 0);
        e += 3;
    }
    s->cb();
}

// Starts the async read of a file's reference table: the table (hdr->w2 bytes, 12-byte entries) sits after the
// 0x20-byte file header and the hdr->w0 data bytes; the callback byte-swaps it and calls d().
// The i64_ parameter is const (hi-then-lo copy order, loads hoisted above the state stores), yet the original
// writes the two sums back into the parameter's memory: a const_cast reference reproduces that.
long BIG::RefsReadFileHeaderAsync(BIG_tt_FileHeader_* hdr, void* a, unsigned long b, const i64_ c, void* d) {
    if (hdr->w2 == 0) {
        return 0;
    }
    if (b < hdr->w2) {
        return 0;
    }
    lbl_804A57C0.count = hdr->w2 / 12;
    lbl_804A57C0.entries = (unsigned long*)a;
    lbl_804A57C0.cb = (void (*)())d;
    i64_& p = const_cast<i64_&>(c);
    p = i64_64Add32(c, 0x20);
    p = i64_64Add32(p, hdr->w0);
    if (a != 0) {
        return v6(a, hdr->w2, p, RefsReadFileHeaderAsyncCB, &lbl_804A57C0);
    }
    return 0;
}

extern "C" void* __ct__5BIG_SFv(void* self) {
    __ct__3BIGFv(self);
    *(void**)self = (void*)lbl_80449A70;
    return self;
}

extern "C" void* __dt__5BIG_SFv(void* self, short del) {
    if (self != 0) {
        __dt__3BIGFv(self, 0);
        if (del > 0) {
            fn_802A5A10(self);
        }
    }
    return self;
}

extern "C" void fn_8002E548(void* self) {
    ((BIG*)self)->Destroy();
}

long BIG_S::b_IOCreateBigFile(char* path) {
    InitBigAccessStructs();
    fn_8003C134((char*)this + 4, path);
    void* h = fn_8003D040(path);
    vf28()->handle = h;
    return vf28()->handle != 0;
}

long BIG_S::b_IOOpenBigFile(char* path, unsigned long mode) {
    InitBigAccessStructs();
    fn_8003C134((char*)this + 4, path);
    void* h = fn_8003D048(path, mode);
    vf28()->handle = h;
    return vf28()->handle != 0;
}

void BIG_S::IOCloseBigFile() {
    fn_8002B138(this);
    if (vf28()->handle != 0) {
        fn_8003D370(vf28()->handle);
        vf28()->handle = 0;
    }
}

long BIG_S::b_IOReadBigFile(void* dst, unsigned long n) {
    return fn_8003D550(vf28()->handle, dst, n);
}

// The by-value i64_ parameter is const in the original: that gives the target's hi-then-lo copy order.
long BIG_S::b_IOReadBigFileAsync(void* dst, unsigned long n, const i64_ pos, void* cb, void* state) {
    return fn_8003DA60(vf28()->handle, pos, dst, n, cb, state);
}

long BIG_S::b_IOWriteBigFile(void* src, unsigned long n) {
    return fn_8003DCE0(vf28()->handle, src, n);
}

// The by-value i64_ parameter is const in the original: that gives the target's hi-then-lo copy order.
i64_ BIG_S::i64_IOSeekBigFile(const i64_ pos, unsigned long mode) {
    return fn_8003DD08(vf28()->handle, pos, mode);
}

// The by-value i64_ parameter is const in the original: that gives the target's hi-then-lo copy order.
void BIG_S::b_IOLockBigFile(const i64_ pos, unsigned long a, unsigned long b) {
    fn_8003DDC4(vf28()->handle, pos, a, b);
}

// The by-value i64_ parameter is const in the original: that gives the target's hi-then-lo copy order.
void BIG_S::b_IOUnlockBigFile(const i64_ pos, unsigned long a) {
    fn_8003DDCC(vf28()->handle, pos, a);
}

extern "C" unsigned long fn_8002E8F0(void* self, unsigned long* p) {
    return fn_8003DDD4(p);
}

long BIG_S::i32_IOCompareTime64BigFile(unsigned long* a, unsigned long* b) {
    return fn_8003DDD8(a, b);
}

i64_ BIG_S::i64_IOGetFileLength() {
    return fn_8003DDA4(vf28()->handle);
}

// Shortcut file: reads the target path, opens it and reads hdr->w1 bytes of references into dst.
long BIG_S::b_ReadFileShortcutPriv(BIG_tt_FileHeader_* hdr, void* dst, void* unused) {
    char path[0x400];
    path[0] = 0;
    if (hdr->w0 != 0) {
        if (!b_ReadFileShortcutPathPriv(hdr, path)) {
            return 0;
        }
        void* h = fn_8003D1B4(path);
        if (h == 0) {
            return 0;
        }
        if (dst == 0) {
            BAS_SetLastError("Can't read references of a shortcut file");
            fn_8003D370(h);
            return 0;
        }
        if (fn_8003D550(h, dst, hdr->w1) == 0) {
            fn_8003D370(h);
            return 0;
        }
        fn_8003D370(h);
    }
    return 1;
}

const char* CFG_pz_GetPlatformString(unsigned long idx) {
    if (idx < 5) {
        return lbl_80449AF0[idx];
    }
    return "Unknown";
}

extern "C" long fn_8002EA28(const char* s) {
    if (s != 0) {
        for (unsigned long i = 0; i < 5; i++) {
            if (STD_strncmpi(s, lbl_80449AF0[i], fn_8003C0FC(lbl_80449AF0[i])) == 0) {
                return i;
            }
        }
    }
    return -1;
}
