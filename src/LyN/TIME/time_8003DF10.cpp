// BIG_S_P4 dynamic access and shadow archive helpers (main.dol 0x8003DF10-0x8003EF90): the qsort thunk,
// BIG_S_P4::b_ReadFilePriv / ReadFileHeader / Destroy, the DynAccess open/close/seek/priority functions,
// the lazy DynAccess manager (fn_8003E6DC) and the shadow lookup helpers. The BIG_S_P4 vtable is modelled
// with fillers so that every virtual call lands on the slot the asm uses (slot offset = 8 + 4*index).
// i64_ is passed BY VALUE to the virtual Seek (slot 0x28) and ReadFileHeader (slot 0x40) and to the handle
// functions fn_8003DD08 / fn_8003DA60: the caller copies it to a stack slot and passes its address.
// `i64_ pos; pos = i64_64Add32(...);` (assignment, not initialisation) reproduces the target's three copies.
#include "LyN/lyn.h"

struct i64_ { unsigned long hi; unsigned long lo; };
struct W2_ { unsigned long w[2]; };          // two-word unit: copied inline (2 loads, 2 stores)

struct BIG_tt_FileHeader_ {
    unsigned long w0, w1, w2, w3, w4;     // +0x00 .. +0x10
    i64_ pos;                             // +0x14
    unsigned long w7;                     // +0x1C
};

struct BIG_tt_DynAccess {
    i64_ pos;                             // +0x00 data position (hi, lo)
    unsigned long flags;                  // +0x08 header flags word (bit 0 = shortcut)
    unsigned long index;                  // +0x0C shadow slot, 0xFFFFFFFF = none
    unsigned long size;                   // +0x10 header w0 (stored size)
    unsigned long w14;                    // +0x14 header w1 (unpacked size)
};

struct BIG_Ret_ { void* a; void* h; };
extern "C" void fn_800403C4(void* heap, void* p);   // vf28 result: handle at +4
struct MEM_HeapInfo_ { unsigned long id; char pad[0x28]; };   // 0x2C bytes, one per thread
struct MEM_Mgr_ {
    char pad0[0x3c];
    MEM_HeapInfo_ heap[19];               // +0x3C per-thread heap ids
    char pad1[0x8];
    unsigned long tlsSlot;                // +0x388 thread-local slot of the thread index
};

extern MEM_Mgr_ lbl_804A807C;             // heap manager
extern void* lbl_8054DD08;                // DynAccess manager singleton
extern unsigned long lbl_8054D0F8;        // clamp for compressed sizes (-1 = off)

// Virtual table of the BIG_S_P4 family. Slot k sits at offset 8 + 4*k; only the slots used here are typed.
class BIG_VT {
public:
    virtual void vf0(long deleting);                    // 0x08 deleting destructor (shadow objects)
    virtual void vf1();                                 // 0x0C
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual long vf5(void* p, unsigned long n);         // 0x1C
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(i64_ pos, long mode);              // 0x28 seek (i64_ by value)
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(i64_ pos, void* hdr);             // 0x40 ReadFileHeader (i64_ by value)
    virtual void vf15();
    virtual void vf16();
    virtual long vf17(void* hdr, void* a, void* b);     // 0x4C read file from header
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
    virtual BIG_Ret_* vf28();                           // 0x78
    virtual void vf29();
    virtual long vf30(void* buf, void* a, void* b, unsigned long z);   // 0x80
    virtual long vf31(void* name, void* out, unsigned long z);         // 0x84
    virtual unsigned long vf32();                       // 0x88
};

class BIG {                                             // base-class members called non-virtually
public:
    void ReadFileHeader(i64_ pos, BIG_tt_FileHeader_* hdr);
    long b_ReadFileShortcutPathPriv(BIG_tt_FileHeader_* hdr, void* dst);
};

class BIG_S : public BIG_VT {                           // base class: only its destructor is called here
public:
    ~BIG_S();
};

class BIG_S_P4 : public BIG_S {
public:
    static void operator delete(void* p) { fn_800403C4(&lbl_804A807C, p); }
    char path[0x1974];                                  // +0x04 .. +0x1978
    BIG_VT* shadow[50];                                 // +0x1978 open shadow archives
    unsigned long count;                                // +0x1A40

    ~BIG_S_P4();
    void Destroy();
    long b_ReadFilePriv(BIG_tt_FileHeader_* hdr, void* a, void* b);
    void ReadFileHeader(i64_ pos, BIG_tt_FileHeader_* hdr);
    long b_OpenDynAccess(BIG_tt_DynAccess* da, unsigned long a, unsigned long b, BIG_tt_FileHeader_* hdr);
    void CloseDynAccess(BIG_tt_DynAccess* da);
    void ChangePrioDynAccess(unsigned long prio, BIG_tt_DynAccess* da);
    void CancelDynAccessAsyncNoWait(BIG_tt_DynAccess* da);
    void SeekDynAccess(BIG_tt_DynAccess* da, unsigned long pos);
    long Shadow_b_ReadFile(const char* name, void* a, void* b, unsigned long c);
    long Shadow_b_ReadFileHeader(const char* name, BIG_tt_FileHeader_* hdr, unsigned long c);
    unsigned long Shadow_h_GetKeyFromLink(const char* name);
    void Shadow_GetLink(unsigned long link, const char* a, const char* b, char* out);
    unsigned long Shadow_u32_GetShadowBFIndex(const char* name, unsigned long);
    void Shadow_TranslateLink(unsigned long link, const char* name, char* out);
};

extern "C" void qsort(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*));
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long heapId);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void fn_8002E548(void* self);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void __construct_array(void* p, void* ctor, void* dtor, unsigned long size, unsigned long n);
int LZO1X_Decompress(unsigned char* src, unsigned long srclen, unsigned char* dst, unsigned long* dstlen);
extern "C" void fn_8003C590(char* out, const char* fmt, ...);
extern "C" char* fn_8003C0F4(const char* s, int c);
extern "C" char* fn_8003C0BC(const char* s, int c);
extern "C" char* fn_8003C134(char* dst, const char* src);
unsigned long STD_atox(const char* s);
extern "C" void fn_8003CF90(void* h, unsigned char prio);
extern "C" void fn_8003DCA8(void* h);
extern "C" void fn_8003DD08(void* h, i64_ pos, unsigned long mode);
extern "C" long fn_8003DA60(void* h, i64_ pos, void* dst, unsigned long n, void* cb, void* state);
extern "C" long fn_8003D6D8(void* h, void* buf, unsigned long size, void* cb);
extern "C" long fn_80066734(void* mgr, void* obj, void* dst, unsigned long lo, unsigned long off, unsigned long n, unsigned long skip);
extern "C" long fn_80066990(void* mgr, BIG_tt_DynAccess* da, void* obj, void* dst, unsigned long lo, unsigned long off, unsigned long n, void* cb, void* state, unsigned long skip);
extern "C" long fn_800668C0(void* mgr, BIG_tt_DynAccess* da, void* obj, void* dst, unsigned long lo, unsigned long off, unsigned long n, void* cb, unsigned long skip);
extern "C" unsigned long fn_8002CCDC(void** cur, unsigned char mode, const char* name, const char* type);
extern "C" void fn_8002D81C(unsigned char* dst, void** cur, long size, unsigned char mode, const char* name);
extern "C" i64_ fn_8002B628(void* obj, unsigned long key);
extern "C" void* fn_8003E6DC();
extern "C" void* fn_8003E804(void* p, short flag);
extern "C" void fn_8003E7F0(void* p);
extern "C" void fn_8003EC70();
extern "C" void* memset(void* p, int c, unsigned long n);
i64_ i64_64Add32(i64_ v, unsigned long n);
long BIG_b_IsBinaryData();
void BAS_SetLastError(...);

// ---- 0x8003DF10: thin wrapper over the C library qsort (tail call) ----
extern "C" void fn_8003DF10(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*)) {
    qsort(base, n, size, cmp);
}

// ---- BIG_S_P4::b_ReadFilePriv (0x8003DF14) ----
long BIG_S_P4::b_ReadFilePriv(BIG_tt_FileHeader_* hdr, void* a, void* b) {
    char buf[0x400];
    if (hdr->w3 & 1) {
        if (!((BIG*)this)->b_ReadFileShortcutPathPriv(hdr, buf)) {
            return 0;
        }
        return this->vf30(buf, a, b, 0);
    }
    if (a == 0) {
        i64_ pos;
        pos.hi = 0;
        pos.lo = hdr->w0;
        this->vf8(pos, 4);
    } else if (hdr->w0 < hdr->w1) {
        void* tmp = fn_80040290(&lbl_804A807C, hdr->w0);
        if (!tmp) {
            return 0;
        }
        if (!this->vf5(tmp, hdr->w0)) {
            fn_80040488(&lbl_804A807C, tmp);
            return 0;
        }
        unsigned long out;
        LZO1X_Decompress((unsigned char*)tmp, hdr->w0, (unsigned char*)a, &out);
        fn_80040488(&lbl_804A807C, tmp);
    } else {
        if (lbl_8054D0F8 != 0xFFFFFFFF && hdr->w0 > lbl_8054D0F8) {
            hdr->w0 = lbl_8054D0F8;
        }
        if (!this->vf5(a, hdr->w0)) {
            return 0;
        }
    }
    if (b != 0) {
        return this->vf5(b, hdr->w2);
    }
    return 1;
}

// ---- BIG_S_P4::ReadFileHeader (0x8003E0D8) ----
// A shortcut file takes its unpacked size (w1) from the header of the target file (vf31 fills a whole
// 0x20-byte header), then the read position is moved past the 0x20-byte header.
// `const i64_ pos` keeps the by-value copy stores in the target's order (hi before lo).
void BIG_S_P4::ReadFileHeader(const i64_ pos, BIG_tt_FileHeader_* hdr) {
    ((BIG*)this)->ReadFileHeader(pos, hdr);
    if (hdr->w3 & 1) {
        char name[0x400];
        BIG_tt_FileHeader_ target;
        if (((BIG*)this)->b_ReadFileShortcutPathPriv(hdr, name) && this->vf31(name, &target, 0) && target.w1 != hdr->w1) {
            hdr->w1 = target.w1;
        }
        this->vf8(i64_64Add32(pos, 0x20), 1);
    }
}

// ---- BIG_S_P4::Destroy (0x8003E1C4) ----
void BIG_S_P4::Destroy() {
    fn_8002E548(this);
    for (unsigned long i = 0; i < count; i++) {
        if (shadow[i]) {
            shadow[i]->vf1();                           // close
            if (shadow[i]) {
                shadow[i]->vf0(1);                      // delete (deleting destructor)
            }
        }
    }
    count = 0;
}

// ---- BIG_S_P4::~BIG_S_P4 (0x8003E258): empty body; the compiler emits the BIG_S base dtor call and the
// class operator delete (K3D heap free) for the deleting flag, without a vptr store ----
BIG_S_P4::~BIG_S_P4() {
}

// ---- BIG_S_P4::b_OpenDynAccess (0x8003E2B4) ----
// Opens a file of the archive (or of a shadow archive when the file is a shortcut) for direct access:
// da->pos = data position (header + 0x20), flags/sizes from the header. In binary-data mode the
// flags, size and shadow name come from the binary stream instead.
long BIG_S_P4::b_OpenDynAccess(BIG_tt_DynAccess* da, unsigned long key, unsigned long binary, BIG_tt_FileHeader_* hdr) {
    i64_ pos;
    BIG_tt_FileHeader_ h;
    char path[0x400];
    char link[0x400];
    memset(da, 0, sizeof(BIG_tt_DynAccess));
    da->index = 0xFFFFFFFF;
    if (!binary || !BIG_b_IsBinaryData()) {
        pos = fn_8002B628(this, key);
        if (pos.hi == 0xFFFFFFFF) {
            BAS_SetLastError("Unknown key");
            return 0;
        }
        if (hdr) {
            *(W2_*)&h.w0 = *(W2_*)&hdr->w0;
            *(W2_*)&h.w2 = *(W2_*)&hdr->w2;
            h.w4 = hdr->w4;
            *(W2_*)&h.pos = *(W2_*)&hdr->pos;
            h.w7 = hdr->w7;
        } else {
            this->vf14(pos, &h);
        }
        unsigned long flags = h.w3;
        da->flags = flags;
        da->size = h.w0;
        da->w14 = h.w1;
        if (flags & 1) {
            if (!((BIG*)this)->b_ReadFileShortcutPathPriv(&h, path)) {
                return 0;
            }
            Shadow_TranslateLink(key, path, link);
            da->index = Shadow_u32_GetShadowBFIndex(link, 0);
            if (da->index != 0xFFFFFFFF) {
                pos = fn_8002B628(shadow[da->index], key);
                if (pos.hi == 0xFFFFFFFF) {
                    BAS_SetLastError("Unknown key");
                    return 0;
                }
            } else {
                return 0;
            }
        }
    }
    if (binary) {
        if (BIG_b_IsBinaryData()) {
            void* cur = 0;
            char name[0x20];
            da->flags = fn_8002CCDC(&cur, 2, 0, 0);
            da->w14 = fn_8002CCDC(&cur, 2, 0, 0);
            fn_8002D81C((unsigned char*)name, &cur, 0x20, 2, 0);
            da->index = Shadow_u32_GetShadowBFIndex(name, 0);
            pos = fn_8002B628(shadow[da->index], key);
        }
        if (pos.hi == 0xFFFFFFFF) {
            da->pos.hi = pos.hi;
            da->pos.lo = pos.lo;
            BAS_SetLastError("Unknown key");
            return 0;
        }
    }
    pos = i64_64Add32(pos, 0x20);
    da->pos = pos;
    return 1;
}

// ---- BIG_S_P4::CloseDynAccess (0x8003E598) ----
void BIG_S_P4::CloseDynAccess(BIG_tt_DynAccess* da) {
    memset(da, 0, 0x18);
    da->index = -1;
}

// ---- fn_8003E5D8: DynAccess synchronous read (BIG_S_P4 member, this in r3) ----
// The DynAccess manager serves the read from its cache when it can; otherwise seek + direct read.
extern "C" long fn_8003E5D8(BIG_S_P4* self, BIG_tt_DynAccess* da, void* dst, unsigned long off, unsigned long n, unsigned long skip) {
    BIG_VT* obj = (da->index != 0xFFFFFFFF) ? self->shadow[da->index] : (BIG_VT*)self;
    void* mgr = fn_8003E6DC();
    if (fn_80066734(mgr, obj, dst, da->pos.lo, off, n, skip)) {
        return 1;
    }
    if (skip != 0) {
        dst = (char*)dst + skip;
    }
    i64_ pos;
    pos = i64_64Add32(da->pos, off);
    obj->vf8(pos, 1);
    return obj->vf5(dst, n);
}

// ---- fn_8003E6DC: lazy DynAccess manager singleton (0x368 bytes, allocated in the calling thread's heap) ----
extern "C" void* fn_8003E6DC() {
    if (lbl_8054DD08 == 0) {
        unsigned long* tls = fn_802CC540(0);
        unsigned long slot = tls ? tls[lbl_804A807C.tlsSlot] : 0;
        char* obj = (char*)fn_800400DC(&lbl_804A807C, 0x368, lbl_804A807C.heap[slot].id);
        if (obj) {
            fn_8003E7F0(obj + 0x320);
            __construct_array(obj + 0x32c, (void*)fn_8003E7F0, (void*)fn_8003E804, 0xc, 3);
            *(unsigned long*)(obj + 0x20) = 0x00080000;
            *(unsigned long*)(obj + 0x24) = 0;
            *(unsigned long*)(obj + 0x28) = 0;
            *(unsigned long*)(obj + 0x1bc) = 0;
            *(unsigned long*)(obj + 0x1c0) = 0;
            *(unsigned long*)(obj + 0x1c4) = 0;
            *(unsigned long*)(obj + 0x1cc) = 0;
            *(unsigned long*)(obj + 0x2c) = 0;
            *(unsigned long*)(obj + 0x1d0) = 0;
            *(unsigned long*)(obj + 0xc0) = 0;
            *(unsigned long*)(obj + 0x1d4) = 0;
            *(unsigned long*)(obj + 0x1a0) = 0;
            *(unsigned long*)(obj + 0x1a4) = 0;
            *(unsigned long*)(obj + 0x1a8) = 0;
            *(unsigned long*)(obj + 0x1ac) = 0;
            *(unsigned long*)(obj + 0x1b0) = 0;
            *(unsigned long*)(obj + 0x0) = 0;
            *(unsigned long*)(obj + 0x350) = 0;
            *(unsigned long*)(obj + 0x354) = 0;
            *(unsigned long*)(obj + 0x358) = 0;
            *(unsigned long*)(obj + 0x35c) = 0;
            *(float*)(obj + 0x360) = 0.0f;
        }
        lbl_8054DD08 = obj;
    }
    return lbl_8054DD08;
}

// ---- fn_8003E7F0 / fn_8003E804: element constructor and destructor for the 3-element array ----
extern "C" void fn_8003E7F0(void* p) {
    unsigned long* w = (unsigned long*)p;
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
}

extern "C" void* fn_8003E804(void* p, short flag) {
    unsigned long* w = (unsigned long*)p;
    if (p) {
        if (w[2]) {
            if (w[1]) {
                w[1] = 0;
            }
            w[0] = (unsigned long)fn_800404E8(&lbl_804A807C, (void*)w[0], 0);
            w[2] = 0;
        }
        w[0] = 0;
        if (flag > 0) {
            fn_800403C4(&lbl_804A807C, p);
        }
    }
    return p;
}

// ---- BIG_S_P4::ChangePrioDynAccess (0x8003E8A0) ----
void BIG_S_P4::ChangePrioDynAccess(unsigned long prio, BIG_tt_DynAccess* da) {
    BIG_VT* obj = (da->index != -1) ? shadow[da->index] : (BIG_VT*)this;
    BIG_Ret_* r = obj->vf28();
    fn_8003CF90(r->h, (unsigned char)prio);
}

// ---- fn_8003E900: DynAccess async read (BIG_S_P4 member, this in r3; R4: b_ReadDynAccessAsyncNoWait) ----
extern "C" long fn_8003E900(BIG_S_P4* self, BIG_tt_DynAccess* da, void* dst, unsigned long off, unsigned long n, void* cb, unsigned long skip) {
    BIG_VT* obj = (da->index != 0xFFFFFFFF) ? self->shadow[da->index] : (BIG_VT*)self;
    void* mgr = fn_8003E6DC();
    if (fn_800668C0(mgr, da, obj, dst, da->pos.lo, off, n, cb, skip)) {
        return 1;
    }
    if (skip != 0) {
        dst = (char*)dst + skip;
    }
    i64_ pos;
    pos = i64_64Add32(da->pos, off);
    fn_8003DD08(obj->vf28()->h, pos, 1);
    return fn_8003D6D8(obj->vf28()->h, dst, n, cb);
}

// ---- fn_8003EA24: DynAccess async read at a position, with callback (BIG_S_P4 member, this in r3) ----
extern "C" long fn_8003EA24(BIG_S_P4* self, BIG_tt_DynAccess* da, void* dst, unsigned long off, unsigned long n, void* cb, void* state, unsigned long skip) {
    BIG_VT* obj = (da->index != 0xFFFFFFFF) ? self->shadow[da->index] : (BIG_VT*)self;
    void* mgr = fn_8003E6DC();
    if (fn_80066990(mgr, da, obj, dst, da->pos.lo, off, n, cb, state, skip)) {
        return 1;
    }
    if (skip != 0) {
        dst = (char*)dst + skip;
    }
    i64_ pos;
    pos = i64_64Add32(da->pos, off);
    fn_8003DD08(obj->vf28()->h, pos, 1);
    return fn_8003DA60(obj->vf28()->h, pos, dst, n, cb, state);
}

// ---- BIG_S_P4::CancelDynAccessAsyncNoWait (0x8003EB68) ----
void BIG_S_P4::CancelDynAccessAsyncNoWait(BIG_tt_DynAccess* da) {
    BIG_VT* obj = (da->index != -1) ? shadow[da->index] : (BIG_VT*)this;
    BIG_Ret_* r = obj->vf28();
    fn_8003DCA8(r->h);
}

// ---- BIG_S_P4::SeekDynAccess (0x8003EBB8) ----
void BIG_S_P4::SeekDynAccess(BIG_tt_DynAccess* da, unsigned long off) {
    BIG_VT* obj = (da->index != 0xFFFFFFFF) ? shadow[da->index] : (BIG_VT*)this;
    i64_ pos;
    pos = i64_64Add32(da->pos, off);
    obj->vf8(pos, 1);
}

// ---- fn_8003EC50: object serving a DynAccess (this archive or its shadow archive) ----
extern "C" BIG_VT* fn_8003EC50(BIG_S_P4* self, BIG_tt_DynAccess* da) {
    if (da->index == 0xFFFFFFFF) {
        return (BIG_VT*)self;
    }
    return self->shadow[da->index];
}

// ---- fn_8003EC70: pure virtual stub body (blr) ----
extern "C" void fn_8003EC70() {
}

// ---- BIG_S_P4::Shadow_b_ReadFile (0x8003EC74) ----
long BIG_S_P4::Shadow_b_ReadFile(const char* name, void* a, void* b, unsigned long c) {
    unsigned long link = this->vf32();
    if (!link) {
        return 0;
    }
    BIG_tt_FileHeader_ h;
    char path[0x40];
    unsigned long idx;
    if (c == 0) {
        this->Shadow_TranslateLink(link, name, path);
        idx = this->Shadow_u32_GetShadowBFIndex(path, 0);
    } else {
        idx = this->Shadow_u32_GetShadowBFIndex(name, 0);
    }
    if (idx == 0xFFFFFFFF) {
        return 0;
    }
    i64_ pos;
    pos = fn_8002B628(shadow[idx], link);
    if (pos.hi == 0xFFFFFFFF) {
        return 0;
    }
    shadow[idx]->vf14(pos, &h);
    return shadow[idx]->vf17(&h, a, b);
}

// ---- BIG_S_P4::Shadow_b_ReadFileHeader (0x8003EDA0) ----
long BIG_S_P4::Shadow_b_ReadFileHeader(const char* name, BIG_tt_FileHeader_* hdr, unsigned long c) {
    char tmp[0x40];
    char path[0x40];
    char* p = fn_8003C0F4(name, '/');
    if (!p) {
        return 0;
    }
    fn_8003C134(tmp, p + 1);
    char* dot = fn_8003C0BC(tmp, '.');
    if (dot) {
        *dot = 0;
    }
    unsigned long key = STD_atox(tmp);
    if (!key) {
        return 0;
    }
    unsigned long idx;
    if (c == 0) {
        this->Shadow_TranslateLink(key, name, path);
        idx = this->Shadow_u32_GetShadowBFIndex(path, 0);
    } else {
        idx = this->Shadow_u32_GetShadowBFIndex(name, 0);
    }
    if (idx == 0xFFFFFFFF) {
        return 0;
    }
    i64_ pos;
    pos = fn_8002B628(shadow[idx], key);
    if (pos.hi == 0xFFFFFFFF) {
        return 0;
    }
    shadow[idx]->vf14(pos, hdr);
    return 1;
}

// ---- BIG_S_P4::Shadow_h_GetKeyFromLink (0x8003EEEC) ----
unsigned long BIG_S_P4::Shadow_h_GetKeyFromLink(const char* name) {
    char* p = fn_8003C0F4(name, '/');
    if (!p) {
        return 0;
    }
    char tmp[0x40];
    fn_8003C134(tmp, p + 1);
    char* dot = fn_8003C0BC(tmp, '.');
    if (dot) {
        *dot = 0;
    }
    return STD_atox(tmp);
}

// ---- BIG_S_P4::Shadow_GetLink (0x8003EF58): formats "<$shadow$>/%02x/%02x/%08x.%s.%s" ----
void BIG_S_P4::Shadow_GetLink(unsigned long link, const char* a, const char* b, char* out) {
    if (!a) {
        return;
    }
    fn_8003C590(out, "<$shadow$>/%02x/%02x/%08x.%s.%s", link >> 24, link & 0xFF, link, a, b);
}
