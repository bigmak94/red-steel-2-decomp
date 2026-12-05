// BIG_S_P4 dynamic access and shadow archive helpers (main.dol 0x8003DF10-0x8003EF90): the qsort thunk,
// BIG_S_P4::b_ReadFilePriv / ReadFileHeader / Destroy, the DynAccess open/close/seek/priority functions,
// the lazy DynAccess manager (fn_8003E6DC) and the shadow lookup helpers. The BIG_S_P4 vtable is modelled
// with fillers so that every virtual call lands on the slot the asm uses (slot offset = 8 + 4*index).
#include "LyN/lyn.h"

struct i64_ { unsigned long hi; unsigned long lo; };

struct BIG_tt_FileHeader_ {
    unsigned long w0, w1, w2, w3, w4;     // +0x00 .. +0x10
    i64_ pos;                             // +0x14
    unsigned long w7;                     // +0x1C
};

struct BIG_tt_DynAccess {
    unsigned long w0;                     // +0x00 (i64 hi with w4)
    unsigned long w4;                     // +0x04
    unsigned long w8;                     // +0x08 header flags word
    long index;                           // +0x0C shadow slot, -1 = none
    unsigned long w10;                    // +0x10
    unsigned long w14;                    // +0x14
};

struct BIG_Ret_ { void* a; void* h; };   // vf28 result: handle at +4
struct MEM_Mgr_ { char pad[0x388]; unsigned long tlsSlot; };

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
    virtual void vf8(i64_* pos, long mode);             // 0x28 seek
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(i64_* pos, void* p);              // 0x40
    virtual void vf15();
    virtual void vf16();
    virtual void vf17(void* p, void* a, void* b);       // 0x4C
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

class BIG_S_P4 : public BIG_VT {
public:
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
    long Shadow_u32_GetShadowBFIndex(const char* name, unsigned long);
    void Shadow_TranslateLink(unsigned long link, const char* name, char* out);
};

extern "C" void qsort(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*));
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void fn_8002E548();
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void __construct_array(void* p, void* ctor, void* dtor, unsigned long size, unsigned long n);
extern "C" int LZO1X_Decompress(void* src, unsigned long srclen, void* dst, unsigned long* dstlen);
extern "C" void fn_8003C590(char* out, const char* fmt, ...);
extern "C" char* fn_8003C0F4(const char* s, int c);
extern "C" char* fn_8003C0BC(const char* s, int c);
extern "C" char* fn_8003C134(char* dst, const char* src);
extern "C" unsigned long STD_atox(const char* s);
extern "C" void fn_8003CF90(void* h, unsigned char prio);
extern "C" void fn_8003DCA8(void* h);
extern "C" void fn_8003DD08(void* h, void* p, unsigned long mode);
extern "C" long fn_8003DA60(void* h, void* p, void* a, unsigned long c, unsigned long d, unsigned long e);
extern "C" long fn_8003D6D8(void* h, void* buf, unsigned long size, void* cookie);
extern "C" long fn_80066734(void* mgr, void* obj, void* a, unsigned long w4, unsigned long b, unsigned long c, unsigned long d);
extern "C" long fn_80066990(void* mgr, BIG_tt_DynAccess* da, void* obj, void* a, unsigned long w4, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
extern "C" long fn_800668C0(void* mgr, BIG_tt_DynAccess* da, void* obj, void* a, unsigned long w4, unsigned long b, unsigned long c, void* d, unsigned long e);
extern "C" i64_ fn_8002B628(void* obj, unsigned long key);
// NONMATCHING: 84.3% the TLS slot lookup and the constructor array are right; field-store order differs
extern "C" void* fn_8003E6DC();
// NONMATCHING: 85.4% the object choice and the manager call are right; the final vtable calls and frame differ
extern "C" long fn_8003E5D8(BIG_S_P4* self, BIG_tt_DynAccess* da, void* a, unsigned long b, unsigned long c, unsigned long d);
extern "C" void* fn_8003E804(void* p, short flag);
extern "C" void fn_8003E7F0(void* p);
// NONMATCHING: 78.8% the lookup logic matches; the return path differs
extern "C" BIG_VT* fn_8003EC50(BIG_S_P4* self, BIG_tt_DynAccess* da);
extern "C" void fn_8003EC70();
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
i64_ i64_64Add32(i64_ v, unsigned long n);
long BIG_b_IsBinaryData();
void BAS_SetLastError(...);

// ---- 0x8003DF10: thin wrapper over the C library qsort (tail call) ----
extern "C" void fn_8003DF10(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*)) {
    qsort(base, n, size, cmp);
}

// ---- BIG_S_P4::b_ReadFilePriv (0x8003DF14) ----
// NONMATCHING: 92.9% the vtable-call sequence and LZO branch match; the local buffer size and register allocation differ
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
        this->vf8(&pos, 4);
    } else if (hdr->w0 < hdr->w1) {
        void* tmp = fn_80040290(&lbl_804A807C, hdr->w0);
        if (!tmp) {
            return 0;
        }
        if (!this->vf5(tmp, hdr->w0)) {
            fn_80040488(&lbl_804A807C, tmp);
            return 0;
        }
        unsigned long out = 0;
        LZO1X_Decompress(tmp, hdr->w0, a, &out);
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
// NONMATCHING: 93.2% logic matches; frame layout and the local copy differ
void BIG_S_P4::ReadFileHeader(i64_ pos, BIG_tt_FileHeader_* hdr) {
    i64_ base = pos;
    ((BIG*)this)->ReadFileHeader(base, hdr);
    if (hdr->w3 & 1) {
        char name[0x20];
        if (((BIG*)this)->b_ReadFileShortcutPathPriv(hdr, name)) {
            i64_ got;
            got.hi = 0;
            got.lo = 0;
            if (this->vf31(name, &got, 0) && got.lo != hdr->w1) {
                hdr->w1 = got.lo;
            }
        }
        i64_ p = i64_64Add32(pos, 0x20);
        this->vf8(&p, 1);
    }
}

// ---- BIG_S_P4::Destroy (0x8003E1C4) ----
// NONMATCHING: 99.9% register allocation differs
void BIG_S_P4::Destroy() {
    fn_8002E548();
    for (unsigned long i = 0; i < count; i++) {
        BIG_VT* s = shadow[i];
        if (s) {
            s->vf1();
        }
        s = shadow[i];
        if (s) {
            s->vf0(1);
        }
    }
    count = 0;
}

// ---- BIG_S_P4::~BIG_S_P4 (0x8003E258): base dtor and delete flag are not modelled ----
// NONMATCHING: 66.3% the base BIG_S destructor call and the deleting-flag branch are not expressed
BIG_S_P4::~BIG_S_P4() {
    fn_800403C4(&lbl_804A807C, this);
}

// ---- BIG_S_P4::b_OpenDynAccess (0x8003E2B4) ----
// NONMATCHING: 55.1% the open path (binary check, shortcut, shadow lookup, index) is approximated; the header copy and the seek are missing
long BIG_S_P4::b_OpenDynAccess(BIG_tt_DynAccess* da, unsigned long a, unsigned long b, BIG_tt_FileHeader_* hdr) {
    memset(da, 0, 0x18);
    da->index = -1;
    if (b != 0 && BIG_b_IsBinaryData()) {
        // binary data path: header comes from the caller
    }
    i64_ key = fn_8002B628(this, a);
    if (key.hi == 0xFFFFFFFF) {
        BAS_SetLastError("Unknown key");
        return 0;
    }
    BIG_tt_FileHeader_ h;
    if (hdr) {
        h.w0 = hdr->w0;
        h.w1 = hdr->w1;
        h.w2 = hdr->w2;
        h.w3 = hdr->w3;
        h.w4 = hdr->w4;
        h.pos = hdr->pos;
        h.w7 = hdr->w7;
    } else {
        this->vf14(&key, &h);
    }
    da->w8 = h.w3;
    da->w10 = h.w0;
    da->w14 = h.w1;
    if (h.w3 & 1) {
        char path[0x20];
        if (!((BIG*)this)->b_ReadFileShortcutPathPriv(&h, path)) {
            return 0;
        }
        unsigned long link = 0;
        this->Shadow_TranslateLink(a, path, (char*)&link);
        long idx = this->Shadow_u32_GetShadowBFIndex((const char*)&link, 0);
        da->index = idx;
        if (idx == -1) {
            return 0;
        }
        i64_ k2 = fn_8002B628(this->shadow[idx], a);
        if (k2.hi == 0xFFFFFFFF) {
            BAS_SetLastError("Unknown key");
            return 0;
        }
    }
    if (b != 0) {
        i64_ off = i64_64Add32(key, 0);
        da->w8 = off.hi;
    }
    return 1;
}

// ---- BIG_S_P4::CloseDynAccess (0x8003E598) ----
void BIG_S_P4::CloseDynAccess(BIG_tt_DynAccess* da) {
    memset(da, 0, 0x18);
    da->index = -1;
}

// ---- fn_8003E5D8: DynAccess read through the manager (free function, this in r3) ----
// NONMATCHING: 85.4% the object choice and the manager call are right; the final vtable calls and frame differ
extern "C" long fn_8003E5D8(BIG_S_P4* self, BIG_tt_DynAccess* da, void* a, unsigned long b, unsigned long c, unsigned long d) {
    BIG_VT* obj = (da->index != -1) ? self->shadow[da->index] : (BIG_VT*)self;
    void* mgr = fn_8003E6DC();
    if (fn_80066734(mgr, obj, a, da->w4, b, c, d)) {
        return 1;
    }
    if (d != 0) {
        a = (char*)a + d;
    }
    i64_ pos = i64_64Add32(*(i64_*)&da->w0, b);
    obj->vf8(&pos, 1);
    obj->vf5(a, c);
    return 0;
}

// ---- fn_8003E6DC: lazy DynAccess manager singleton (0x368 bytes, per-thread heap slot) ----
// NONMATCHING: 84.3% the TLS slot lookup and the constructor array are right; field-store order differs
extern "C" void* fn_8003E6DC() {
    if (lbl_8054DD08 == 0) {
        unsigned long* t = fn_802CC540(0);
        unsigned long k = 0;
        if (t) {
            k = t[lbl_804A807C.tlsSlot];
        }
        char* base = (char*)&lbl_804A807C;
        void* user = *(void**)(base + k * 0x2c + 0x3c);
        char* obj = (char*)fn_800400DC(&lbl_804A807C, 0x368, user);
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
// NONMATCHING: 92.9% the shadow choice and handle call match; the call site ordering differs
void BIG_S_P4::ChangePrioDynAccess(unsigned long prio, BIG_tt_DynAccess* da) {
    BIG_VT* obj = (da->index != -1) ? shadow[da->index] : (BIG_VT*)this;
    BIG_Ret_* r = obj->vf28();
    fn_8003CF90(r->h, (unsigned char)prio);
}

// ---- fn_8003E900: DynAccess async read (free function) ----
// NONMATCHING: 89.3% the manager call and the two handle calls are kept; the argument pack is simplified
extern "C" long fn_8003E900(BIG_S_P4* self, BIG_tt_DynAccess* da, void* a, unsigned long b, unsigned long c, void* d, unsigned long e) {
    BIG_VT* obj = (da->index != -1) ? self->shadow[da->index] : (BIG_VT*)self;
    void* mgr = fn_8003E6DC();
    if (fn_800668C0(mgr, da, obj, a, da->w4, b, c, d, e)) {
        return 1;
    }
    if (e != 0) {
        a = (char*)a + e;
    }
    i64_ pos = i64_64Add32(*(i64_*)&da->w0, b);
    BIG_Ret_* r = obj->vf28();
    fn_8003DD08(r->h, &pos, 1);
    r = obj->vf28();
    return fn_8003D6D8(r->h, a, c, d);
}

// ---- fn_8003EA24: DynAccess read with an extra offset (free function) ----
// NONMATCHING: 85.4% the manager call and the seek are kept; the final handle call is simplified
extern "C" long fn_8003EA24(BIG_S_P4* self, BIG_tt_DynAccess* da, void* a, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f) {
    BIG_VT* obj = (da->index != -1) ? self->shadow[da->index] : (BIG_VT*)self;
    void* mgr = fn_8003E6DC();
    if (fn_80066990(mgr, da, obj, a, da->w4, b, c, d, e, f)) {
        return 1;
    }
    if (f != 0) {
        a = (char*)a + f;
    }
    i64_ pos = i64_64Add32(*(i64_*)&da->w0, b);
    BIG_Ret_* r = obj->vf28();
    fn_8003DD08(r->h, &pos, 1);
    r = obj->vf28();
    return fn_8003DA60(r->h, &pos, a, c, d, e);
}

// ---- BIG_S_P4::CancelDynAccessAsyncNoWait (0x8003EB68) ----
// NONMATCHING: 91.5% the handle call matches; the frame is larger than the target
void BIG_S_P4::CancelDynAccessAsyncNoWait(BIG_tt_DynAccess* da) {
    BIG_VT* obj = (da->index != -1) ? shadow[da->index] : (BIG_VT*)this;
    BIG_Ret_* r = obj->vf28();
    fn_8003DCA8(r->h);
}

// ---- BIG_S_P4::SeekDynAccess (0x8003EBB8) ----
// NONMATCHING: 77.6% the shadow choice and vtable seek match; the 64-bit add is simplified
void BIG_S_P4::SeekDynAccess(BIG_tt_DynAccess* da, unsigned long pos) {
    BIG_VT* obj = (da->index != -1) ? shadow[da->index] : (BIG_VT*)this;
    i64_ p = i64_64Add32(*(i64_*)&da->w0, pos);
    obj->vf8(&p, 1);
}

// ---- fn_8003EC50: DynAccess object lookup (free function) ----
// NONMATCHING: 78.8% the lookup logic matches; the return path differs
extern "C" BIG_VT* fn_8003EC50(BIG_S_P4* self, BIG_tt_DynAccess* da) {
    if (da->index == -1) {
        return (BIG_VT*)self;
    }
    return self->shadow[da->index];
}

// ---- fn_8003EC70: pure virtual stub body (blr) ----
extern "C" void fn_8003EC70() {
}

// ---- BIG_S_P4::Shadow_b_ReadFile (0x8003EC74) ----
// NONMATCHING: 90.3% the lookup and vtable calls match; the frame layout differs
long BIG_S_P4::Shadow_b_ReadFile(const char* name, void* a, void* b, unsigned long c) {
    unsigned long link = this->vf32();
    if (!link) {
        return 0;
    }
    char path[0x20];
    long idx;
    if (c == 0) {
        this->Shadow_TranslateLink(link, name, path);
        idx = this->Shadow_u32_GetShadowBFIndex(path, 0);
    } else {
        idx = this->Shadow_u32_GetShadowBFIndex(name, 0);
    }
    if (idx == -1) {
        return 0;
    }
    i64_ pos = fn_8002B628(shadow[idx], link);
    if (pos.hi == 0xFFFFFFFF) {
        return 0;
    }
    i64_ tmp;
    shadow[idx]->vf14(&pos, &tmp);
    shadow[idx]->vf17(&tmp, a, b);
    return 1;
}

// ---- BIG_S_P4::Shadow_b_ReadFileHeader (0x8003EDA0) ----
// NONMATCHING: 92.3% the name split and the header read match; the TranslateLink fallback is simplified
long BIG_S_P4::Shadow_b_ReadFileHeader(const char* name, BIG_tt_FileHeader_* hdr, unsigned long c) {
    char buf[0x20];
    char* p = fn_8003C0F4(name, '/');
    if (!p) {
        return 0;
    }
    char tmp[0x20];
    fn_8003C134(tmp, p + 1);
    char* dot = fn_8003C0BC(tmp, '.');
    if (dot) {
        *dot = 0;
    }
    unsigned long key = STD_atox(tmp);
    if (!key) {
        return 0;
    }
    long idx;
    if (c == 0) {
        this->Shadow_TranslateLink(key, name, buf);
        idx = this->Shadow_u32_GetShadowBFIndex(buf, 0);
    } else {
        idx = this->Shadow_u32_GetShadowBFIndex(name, 0);
    }
    if (idx == -1) {
        return 0;
    }
    i64_ pos = fn_8002B628(shadow[idx], key);
    if (pos.hi == 0xFFFFFFFF) {
        return 0;
    }
    shadow[idx]->vf14(&pos, hdr);
    return 1;
}

// ---- BIG_S_P4::Shadow_h_GetKeyFromLink (0x8003EEEC) ----
// NONMATCHING: 99.7% register allocation differs
unsigned long BIG_S_P4::Shadow_h_GetKeyFromLink(const char* name) {
    char* p = fn_8003C0F4(name, '/');
    if (!p) {
        return 0;
    }
    char tmp[0x20];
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
