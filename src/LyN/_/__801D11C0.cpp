// Sound library (SLib) prefetch / wave-buffer helpers of the LyN engine, functions 0x801D11C0-0x801D2F3C (part).
// Packet D0520. SLib_io_file is the prefetch state block at the start of an SLib_wave object (fields 0x00-0x37),
// the wave fields (0x38-0x6C) are the same object. Device slots are virtual: vtable offset = 8 + 4 * index.
#include "LyN/lyn.h"

class SLib_io_file;
class SLib_wave;
class SLib_io_dev;
class SLib_prefetch_tt_Desc;
class SLib_wave_obj;

extern char lbl_804A807C[0x480];          // engine heap (K3D heap manager)
extern char lbl_8042AE20[];               // prefetch lock object
extern void* lbl_8054E004;                // SLib manager object

extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80024D28(void* a, void* b, long c, long d);
extern "C" void fn_80024D30(void* p);
extern "C" long fn_802733E8();
extern "C" long long fn_8002B628(void* a, long b);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_8002D720(void* a, void* p, unsigned long b, long c, long d);
long BIG_b_IsBinaryData();
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* user);
extern "C" void fn_801D26F4(SLib_io_file* w);
extern "C" void fn_801D26A0(SLib_io_file* w);
extern "C" long fn_801D2DA0();

class SLib_io_dev {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual long s20(void* buf, long size, long mode, long x);
    virtual void s21(void* buf);
    virtual void v20();
    virtual long s21b(void* buf, void* dst, unsigned long off, unsigned long n, long zero);   // offset 0x5C
    virtual long s22(void* buf, void* dst, unsigned long off, unsigned long n, void* f38, long zero);
    virtual void s23(void* buf, void* dst, unsigned long off, unsigned long n, long a, long b, long c);
    virtual void s26(void* buf);
};

class SLib_prefetch_tt_Desc {
public:
    void Destroy();
    void FreeStorage();
    char p0[0x18];
    long f18;                              // +0x18 state (same slot the io file uses)
};

class SLib_wave_obj {
public:
    virtual void d0(long deleting);
    virtual void d1();
    virtual void d2();
    virtual unsigned long d3();            // vtable offset 0x14: data size
    virtual long d4(long a, void* buf, long size, long c);   // offset 0x18
    virtual void* d5(void* h);             // offset 0x1C: open the stream
    virtual void d6(void* dst, void* src, unsigned long n, unsigned long idx);  // offset 0x20: copy one chunk (idx = chunk/channel index)
    virtual void d7();
    virtual void d8(long a, long b);       // offset 0x28
    virtual void d9();                     // offset 0x2C
    long f4;
    unsigned long flags8;                  // +0x08 bit 0x8 selects the extra size
};

class SLib_io_file {
public:
    SLib_prefetch_tt_Desc* pt_PrefetchLock();
    void PrefetchUnlock();
    void PrefetchDestroy();
    void CancelAsync();
    unsigned long uReadAsyncWait(void* dst, unsigned long off, unsigned long len);

    SLib_io_dev* dev;                      // +0x00
    long f04;                              // +0x04
    long f08;                              // +0x08
    long f0c;                              // +0x0C
    long f10;                              // +0x10
    SLib_prefetch_tt_Desc* f14;            // +0x14
    unsigned long f18;                     // +0x18 prefetch state
    unsigned long f1c;                              // +0x1C
    char blk20[0x14];                      // +0x20 device buffer block (0x18 bytes, the last word is f34)
    long f34;                              // +0x34
    void* f38;                             // +0x38
};

class SLib_wave {
public:
    void ReleaseDataBuffer();
    unsigned long u32_GetDataBufferSize();
    void DemuxDataBuffer();
    char p0[0x38];
    long f38;                              // +0x38
    SLib_wave_obj* f3c;                    // +0x3C
    char p1[0x42 - 0x40];
    unsigned short h42;                    // +0x42 chunk count
    char p2[0x60 - 0x44];
    unsigned long f60;                     // +0x60 flags (0x2 = demux pending)
    char p3[0x68 - 0x64];
    unsigned long f68;                     // +0x68 data size
    void* f6c;                             // +0x6C data buffer
};

// 801D1F60
class SLib_bridge {
public:
    class LOA {
    public:
        class tt_File;
    };
};
class SLib_aux_pitchshifter {
public:
    long b_Load(SLib_bridge::LOA::tt_File& f);
    unsigned long a0;                      // +0x00
    unsigned short h4;                     // +0x04
    unsigned short h6;                     // +0x06
    unsigned char b8, b9, bA, bB, bC, bD, bE, bF;
};

extern "C" unsigned long fn_8002CCDC(void* cur, long kind, long flags, long pad);
extern "C" unsigned short fn_8002CC1C(void* cur, long kind, long flags);
extern "C" unsigned char fn_8002C964(void* cur, long kind, long flags);
extern "C" void fn_8002DD9C(void* dst, void* cur, long n, long mode);
void Priv_ReadDOEu16(unsigned short* d, void** cur, unsigned char n, const char* m);
void Priv_ReadDOEu8(unsigned char* d, void** cur, unsigned char n, const char* m);
extern "C" void fn_80025884(void* sa);
extern "C" void fn_80025044(void* sa, long flags);
extern "C" void fn_80025120(void* sa);
extern "C" void fn_800258C0(void* sa, long a, long b, long c);
extern "C" void fn_80025B18(void* sa, unsigned long key, void* idx);
extern "C" void SetFastMode__9TOOsarrayFUl(void* sa, unsigned long on);
extern "C" void* fn_8003101C(void* loader, void* ref, unsigned long* size, long a, long b, long c);
extern "C" void* __construct_new_array(void* mem, void* ctor, void* dtor, unsigned long size, unsigned long count);
extern "C" void* fn_801E3394(unsigned short kind, void* w);
extern "C" void fn_801D2534(SLib_io_file* self, SLib_io_dev* a, long b);
extern "C" long fn_801D258C(SLib_io_file* self, long mode);
extern "C" void fn_801D2F3C(void* p, unsigned long a, short b, short c, unsigned char d, unsigned char e,
                            unsigned char f, unsigned char g, unsigned char h, unsigned char i,
                            unsigned char j, unsigned char k);
// 16-byte GUID (WAVE_FORMAT_EXTENSIBLE sub-format); the constructor body is the out-of-line filler fn_801D2F3C (SND TU)
struct SLib_GUID {
    SLib_GUID(unsigned long a, short b, short c, unsigned char d, unsigned char e, unsigned char f, unsigned char g,
              unsigned char h, unsigned char i, unsigned char j, unsigned char k) {
        fn_801D2F3C(this, a, b, c, d, e, f, g, h, i, j, k);
    }
    unsigned long f0;
    unsigned short h4, h6;
    unsigned char b8[8];
};
#pragma pool_data on
static SLib_GUID s_GuidPCM = SLib_GUID(1, 0, 0x10, 0x80, 0, 0, 0xAA, 0, 0x38, 0x9B, 0x71);
static SLib_GUID s_GuidFloat = SLib_GUID(3, 0, 0x10, 0x80, 0, 0, 0xAA, 0, 0x38, 0x9B, 0x71);
static SLib_GUID s_Guid3156 = SLib_GUID(0x3156, 0, 0x10, 0x80, 0, 0, 0xAA, 0, 0x38, 0x9B, 0x71);
static SLib_GUID s_Guid5050 = SLib_GUID(0x5050, 0, 0x10, 0x80, 0, 0, 0xAA, 0, 0x38, 0x9B, 0x71);
static SLib_GUID s_Guid5051 = SLib_GUID(0x5051, 0, 0x10, 0x80, 0, 0, 0xAA, 0, 0x38, 0x9B, 0x71);
static SLib_GUID s_Guid166 = SLib_GUID(0x166, 0, 0x10, 0x80, 0, 0, 0xAA, 0, 0x38, 0x9B, 0x71);

#define WLD_RD32() ((unsigned long)fn_8002CCDC(&h, 2, 0, 0))
#define WLD_RD16() (fn_8002CC1C(&h, 2, 0))
#define WLD_RD8() (fn_8002C964(&h, 2, 0))
#define WLD_SKIP(n) fn_8002D720(0, &h, (n), 1, 0)
#define WLD_SKIP4() fn_8002DD9C(0, &h, 1, 0)
#define WLD_SKIP2() Priv_ReadDOEu16(0, &h, 1, 0)
#define WLD_SKIP1() Priv_ReadDOEu8(0, &h, 1, 0)
#define WLD_FAIL() do { fn_80025044(sa, 0); return 0; } while (0)
#define WLD_BLOADG(g) (hdr.b_Load(*(SLib_bridge::LOA::tt_File*)&(g)))

struct WLD_Cue {
    unsigned long id;                    // +0x00 cue point id
    unsigned long pos;                   // +0x04 sample position
    unsigned long len;                   // +0x08 ltxt length
    unsigned long name;                  // +0x0C 4-char label (lower case, byte swapped)
    unsigned long num;                   // +0x10 label number (up to 4 digits)
};
struct WLD_Wave {
    char p0[0x10];
    unsigned long f10;                   // +0x10 data end offset
    char p1[0x1C - 0x14];
    unsigned long f1c;                   // +0x1C io state
    char p2[0x3C - 0x20];
    SLib_wave_obj* obj;                  // +0x3C codec object
    unsigned short tag;                  // +0x40 format tag
    unsigned short ch;                   // +0x42 channels
    unsigned long rate;                  // +0x44
    unsigned long mask;                  // +0x48 channel mask
    unsigned long ncue;                  // +0x4C
    WLD_Cue* cues;                       // +0x50
    unsigned short* idx;                 // +0x54 cue index table
    unsigned long dataSize;              // +0x58
    unsigned long dataPos;               // +0x5C
    unsigned long flags;                 // +0x60
    unsigned long fact;                  // +0x64
};
inline unsigned long SLibSwap32(unsigned long v) { return __lwbrx(&v, 0); }
inline void* WLD_Alloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
}

// NONMATCHING: 100.0% instructions identical; only the NAME of the pooled GUID block differs (the target calls it lbl_804BFDB0,
// ours is the compiler's section symbol), the same symbol-table case as __sinit_\SLib_wave_load_cpp below. Logic verified block by block.
// 801D11C0 (3488 bytes): the wave file loader. RIFF/WAVE chunk walk: fmt (+ extensible GUID -> format tag),
// fact, cue, LIST/adtl labl/ltxt, data. Reads go through fn_8002CCDC (u32 LE), fn_8002CC1C (u16 LE),
// fn_8002C964 (u8) on the stream handle; DD9C / Priv_ReadDOEu16 / Priv_ReadDOEu8 with dst 0 skip 4 / 2 / 1 bytes.
// Unknown chunks in the main loop are NOT skipped (only their 8-byte header is consumed).
extern "C" long fn_801D11C0(SLib_wave* arg0, void* arg1, long arg2, unsigned long arg3) {
    void* h;                             // sp14: stream handle
    unsigned long idx;                   // sp10: cue index (address passed to fn_80025B18)
    unsigned long sizeOut;               // sp0C
    char sa[0x20];                       // sp50: TOOsarray (fn_80025884): +0 data, +4 stride, +0xC count
    SLib_aux_pitchshifter hdr;           // sp28: sub-format GUID
    struct { void* a; long b; unsigned long c, d, e; } ref;   // sp38
    unsigned long dg[4];                 // sp18: label digits
    WLD_Wave* w;
    unsigned long pos;
    unsigned long sz;
    long loop;
    unsigned long id;
    unsigned char* p;
    unsigned char* d;
    unsigned long n, k;
    long c;

    hdr.a0 = 0;
    hdr.h4 = 0;
    hdr.h6 = 0;
    hdr.b8 = 0;
    hdr.b9 = 0;
    hdr.bA = 0;
    hdr.bB = 0;
    hdr.bC = 0;
    hdr.bD = 0;
    hdr.bE = 0;
    hdr.bF = 0;
    unsigned char buf[0x400] = {0};      // sp70: label scratch
    fn_80025884(sa);
    w = (WLD_Wave*)arg0;                 // assigned here (not at the declaration) to get the target's prologue order
    sizeOut = 0;
    ref.b = arg2;
    ref.e = 0;
    ref.a = arg1;
    ref.d = 0;
    ref.c = 0;
    h = fn_8003101C(arg1, &ref, &sizeOut, 0, 0, 0x19000);
    if (h == 0) WLD_FAIL();
    if (sizeOut == 0) WLD_FAIL();

    // RIFF <size> WAVE
    id = WLD_RD32();
    WLD_RD32();
    if (id != 0x46464952) WLD_FAIL();
    id = WLD_RD32();
    pos = 0xC;
    if (id != 0x45564157) WLD_FAIL();

    // chunks up to "fmt "
    for (;;) {
        if (pos > 0x19000) WLD_FAIL();
        if (WLD_RD32() == 0x20746D66) {
            sz = WLD_RD32();
            break;
        }
        sz = WLD_RD32();
        pos += 8;
        WLD_SKIP(sz);
        pos += sz;
    }
    if (sz < 0xE) WLD_FAIL();
    w->tag = WLD_RD16();
    w->ch = WLD_RD16();
    w->rate = WLD_RD32();
    WLD_SKIP4();
    WLD_SKIP2();
    sz -= 0xE;
    pos += 0x16;
    if (w->ch > 1) w->flags |= 1;

    switch (w->tag) {
    case 0x5050:
    case 0x5051:
    case 1:
    case 0x3156:
    case 0x166:
        break;
    case 0xFFFE:
        WLD_SKIP2();
        WLD_SKIP2();
        WLD_SKIP2();
        w->mask = WLD_RD32();
        hdr.a0 = WLD_RD32();
        hdr.h4 = WLD_RD16();
        hdr.h6 = WLD_RD16();
        fn_8002D720(&hdr.b8, &h, 8, 2, 0);
        pos += 0x1A;
        sz -= 0x1A;
        if (WLD_BLOADG(s_GuidPCM)) {
            w->tag = 1;
        } else if (WLD_BLOADG(s_Guid3156)) {
            w->tag = 0x3156;
        } else if (WLD_BLOADG(s_Guid5050)) {
            w->tag = 0x5050;
        } else if (WLD_BLOADG(s_Guid166)) {
            w->tag = 0x166;
        } else if (WLD_BLOADG(s_Guid5051)) {
            w->tag = 0x5051;
        } else {
            WLD_FAIL();
        }
        break;
    default:
        WLD_FAIL();
    }
    if (sz != 0) {
        WLD_SKIP(sz);
        pos += sz;
    }

    loop = 1;
    while (loop) {
        if (pos & 1) {
            WLD_SKIP1();
            pos++;
        }
        if (pos > 0x19000) WLD_FAIL();
        id = WLD_RD32();
        sz = WLD_RD32();
        pos += 8;
        if (id == 0x74636166) {                      // "fact"
            if (sz >= 8) {
                w->fact = WLD_RD32();
                WLD_RD32();
                pos += 8;
                WLD_SKIP(sz - 8);
                pos = pos + (sz - 8);
            }
        } else if (id == 0x20657563) {               // "cue "
            id = WLD_RD32();
            w->ncue = id;
            pos += 4;
            sz -= 4;
            w->cues = (WLD_Cue*)__construct_new_array(WLD_Alloc(id * 0x14 + 0x10), 0, 0, 0x14, id);
            memset(w->cues, 0, w->ncue * 0x14);
            for (idx = 0; idx < w->ncue; idx++) {
                w->cues[idx].id = WLD_RD32();
                w->cues[idx].pos = WLD_RD32();
                WLD_SKIP4();
                WLD_SKIP4();
                WLD_SKIP4();
                WLD_SKIP4();
                pos += 0x18;
                sz -= 0x18;
            }
            if (sz != 0) {
                WLD_SKIP(sz);
                pos += sz;
            }
        } else if (id == 0x5453494C) {               // "LIST"
            id = WLD_RD32();
            pos += 4;
            if (sz - 4 != 0 && id != 0x6C746461) {   // not "adtl": skip the list
                WLD_SKIP(sz - 4);
                pos = pos + sz - 4;
            }
        } else if (id == 0x6C62616C) {               // "labl"
            if (w->ncue == 0) WLD_FAIL();
            id = WLD_RD32();
            pos += 4;
            sz -= 4;
            for (idx = 0; idx < w->ncue; idx++) {
                if (id == w->cues[idx].id) break;
            }
            if (idx == w->ncue) WLD_FAIL();
            w->cues[idx].name = 0;
            w->cues[idx].num = 0;
            memset(buf, 0, 0x400);
            p = buf;
            do {
                *p = WLD_RD8();
                pos++;
                sz--;
            } while (*p++ != 0);
            if (sz != 0) {
                WLD_SKIP(sz);
                pos += sz;
            }
            d = (unsigned char*)&w->cues[idx].name;
            for (n = 0; n < 4; n++) {
                c = buf[n];
                if ('A' <= c && 'Z' >= c) {
                    *d++ = c + 0x20;
                } else if ('a' <= c && 'z' >= c) {
                    *d++ = c;
                } else {
                    break;
                }
            }
            w->cues[idx].name = SLibSwap32(w->cues[idx].name);
            p = buf + n;
            dg[0] = dg[1] = dg[2] = dg[3] = 0;
            for (k = 0; k < 4; k++, p++) {
                c = *p;
                if ('0' > c || '9' < c) break;
                dg[k] = c - '0';
            }
            switch (k) {
            case 0:
                w->cues[idx].num = 0;
                break;
            case 1:
                w->cues[idx].num = dg[0];
                break;
            case 2:
                w->cues[idx].num = dg[0] * 10 + dg[1];
                break;
            case 3:
                w->cues[idx].num = dg[0] * 100 + dg[1] * 10 + dg[2];
                break;
            case 4:
                w->cues[idx].num = dg[0] * 1000 + dg[1] * 100 + dg[2] * 10 + dg[3];
                break;
            }
        } else if (id == 0x7478746C) {               // "ltxt"
            if (w->ncue == 0) WLD_FAIL();
            id = WLD_RD32();
            for (idx = 0; idx < w->ncue; idx++) {
                if (id == w->cues[idx].id) break;
            }
            if (idx == w->ncue) WLD_FAIL();
            w->cues[idx].len = WLD_RD32();
            pos += 8;
            if (sz - 8 != 0) {
                WLD_SKIP(sz - 8);
                pos = pos + sz - 8;
            }
        } else if (id == 0x61746164) {               // "data"
            w->dataSize = sz;
            w->dataPos = pos;
            fn_801D2534((SLib_io_file*)w, (SLib_io_dev*)arg1, arg2);
            w->f10 = w->dataPos + w->dataSize;
            if (BIG_b_IsBinaryData()) {
                if (arg3 == 1) {
                    w->f1c = 2;
                } else if (fn_801D258C((SLib_io_file*)w, arg3) == 0) {
                    WLD_FAIL();
                }
            } else if (fn_801D258C((SLib_io_file*)w, arg3) == 0) {
                WLD_FAIL();
            }
            w->obj = (SLib_wave_obj*)fn_801E3394(w->tag, w);
            if (w->obj != 0) {
                h = w->obj->d5(h);
                if (h != 0) {
                    w->obj->d9();
                } else {
                    if (w->obj != 0) w->obj->d0(1);
                    w->obj = 0;
                }
            }
            if (w->obj != 0) {
                loop = 0;
            } else {
                WLD_FAIL();
            }
        }
    }

    // cue table -> sorted index list
    w->idx = 0;
    if (w->ncue != 0) {
        fn_800258C0(sa, 4, 0x64, 1);
        SetFastMode__9TOOsarrayFUl(sa, 1);
        for (idx = 0; idx < w->ncue; idx++) {
            fn_80025B18(sa, w->cues[idx].pos, &idx);
        }
        SetFastMode__9TOOsarrayFUl(sa, 0);
        if (*(unsigned long*)(sa + 0xC) != 0) {
            w->idx = (unsigned short*)WLD_Alloc(w->ncue * 2);
            for (idx = 0; idx < w->ncue; idx++) {
                w->idx[idx] = *(unsigned long*)(*(char**)sa + idx * *(unsigned long*)(sa + 4) + 4);
            }
        }
        fn_80025120(sa);
    }
    fn_80025044(sa, 0);
    return 1;
}

long SLib_aux_pitchshifter::b_Load(SLib_bridge::LOA::tt_File& f) {
    const SLib_aux_pitchshifter* o = (const SLib_aux_pitchshifter*)&f;
    if (this->a0 != o->a0) return 0;
    if (this->h4 != o->h4) return 0;
    if (this->h6 != o->h6) return 0;
    if (this->b8 != o->b8) return 0;
    if (this->b9 != o->b9) return 0;
    if (this->bA != o->bA) return 0;
    if (this->bB != o->bB) return 0;
    if (this->bC != o->bC) return 0;
    if (this->bD != o->bD) return 0;
    if (this->bE != o->bE) return 0;
    return this->bF == o->bF;
}

// 801D2068
extern "C" void* fn_801D2068(SLib_wave* w, unsigned long* out) {
    if (w->f6c == 0 && w->f3c != 0) {
        if (w->f60 & 1) w->f60 = w->f60 | 2;
        if (w->f3c->flags8 & 8) fn_801D26F4((SLib_io_file*)w);
        unsigned long n = w->f3c->d3();
        w->f68 = n;
        void* buf = fn_800401B0(lbl_804A807C, n, 0x20, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        w->f6c = buf;
        memset(buf, 0, w->f68);
        w->f3c->d4(0, w->f6c, w->f68, 0);
        if (w->f3c->flags8 & 8) fn_801D26A0((SLib_io_file*)w);
    }
    if (out != 0) *out = w->f68;
    return w->f6c;
}

// 801D2180
void SLib_wave::DemuxDataBuffer() {
    if (this->f6c == 0) return;
    if ((this->f60 & 2) == 0) return;
    unsigned long n = this->f68;
    char* buf = (char*)fn_800401B0(lbl_804A807C, n, 0x20, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
    unsigned long chunk = this->f68 / this->h42;
    for (unsigned short i = 0; i < this->h42; i++) {
        this->f3c->d6(buf + i * chunk, this->f6c, chunk, i);
    }
    this->ReleaseDataBuffer();
    this->f6c = buf;
    this->f60 = this->f60 & ~2u;
}

// 801D2254
unsigned long SLib_wave::u32_GetDataBufferSize() {
    SLib_wave_obj* o = this->f3c;
    if (o == 0) return 0;
    if (this->f68 == 0) this->f68 = o->d3();
    return this->f68;
}

// 801D22B8
void SLib_wave::ReleaseDataBuffer() {
    void* p = this->f6c;
    if (p != 0) fn_800403C4(lbl_804A807C, p);
    this->f6c = 0;
}

// 801D2300
extern "C" unsigned long fn_801D2300(SLib_wave* self, void* buf, unsigned long a5, unsigned long a6, long a7, unsigned long a8) {
    unsigned long n = (*(unsigned long*)((char*)lbl_8054E004 + 0x9D8)) & 0xF;
    unsigned long cnt = self->h42;
    unsigned long p30 = a5 * cnt;
    unsigned long t = (n == 4) ? 0 : a8;
    unsigned long flag = t ? 4 : 0;
    unsigned long p28 = a6 * cnt;
    self->f3c->d8(flag, 0);
    if (fn_801D2DA0()) {
        p28 = self->f3c->d4(p30, buf, p28, a7);
    } else {
        memset_generic(buf, 0, p28);
    }
    self->f3c->d8(0, flag);
    return p28 / cnt;
}

// 801D23E8
extern "C" void* fn_801D23E8(SLib_io_file* w) {
    w->dev = 0;
    w->f04 = 0;
    w->f08 = -1;
    w->f0c = -1;
    w->f10 = 0;
    w->f1c = 0;
    memset(w->blk20, 0, 0x18);
    w->f38 = 0;
    w->f14 = 0;
    w->f18 = 0;
    return w;
}

// 801D2450
extern "C" SLib_io_file* fn_801D2450(SLib_io_file* w, short flags);
extern "C" void fn_801D2618(SLib_io_file* w);
extern "C" SLib_io_file* fn_801D2450(SLib_io_file* w, short flags) {
    if (w != 0) {
        fn_801D2618(w);
        if (w->f38 != 0) {
            fn_80024D30(w->f38);
            fn_800403C4(lbl_804A807C, w->f38);
            w->f38 = 0;
        }
        if (flags > 0) fn_800403C4(lbl_804A807C, w);
    }
    return w;
}

// 801D24D0
extern "C" void fn_801D24D0(SLib_io_file* w) {
    void* e = fn_80007368(lbl_804A807C);
    w->f38 = fn_800400DC(lbl_804A807C, 0xC, *(void**)((char*)e + 0x24));
    fn_80024D28(w->f38, lbl_8042AE20, 0, 0xA2C2A);
}

// 801D2534
extern "C" void fn_801D2534(SLib_io_file* self, SLib_io_dev* a, long b) {
    self->dev = a;
    self->f04 = b;
    self->f10 = 0;
    struct { long hi; long lo; } t;
    *(long long*)&t = fn_8002B628(a, b);
    self->f08 = t.hi;
    self->f0c = t.lo;
}

// 801D258C
extern "C" long fn_801D258C(SLib_io_file* self, long mode) {
    if (self->f08 == -1) return 0;
    long r = self->dev->s20(self->blk20, self->f04, mode == 2, 0);
    if (r != 0) {
        self->f1c = 1;
        self->f10 = self->f34;
        return 1;
    }
    return 0;
}

// 801D2618
extern "C" void fn_801D2618(SLib_io_file* self) {
    if (self->dev != 0 && self->f1c == 1) self->dev->s21(self->blk20);
    self->f1c = 0;
    self->dev = 0;
    self->f04 = 0;
    self->f08 = -1;
    self->f0c = -1;
    self->f10 = 0;
    memset(self->blk20, 0, 0x18);
}

// 801D26A0
extern "C" void fn_801D26A0(SLib_io_file* self) {
    if (self->f1c == 1) {
        self->dev->s21(self->blk20);
        self->f1c = 3;
    }
}

// 801D26F4
extern "C" void fn_801D26F4(SLib_io_file* self) {
    switch (self->f1c) {
    case 0:
        fn_801D258C(self, 1);
        break;
    case 3: {
        long r = self->dev->s20(self->blk20, self->f04, 0, 0);
        if (r != 0) {
            self->f1c = 1;
            self->f10 = self->f34;
        } else {
            self->f1c = 0;
        }
        break;
    }
    }
}

// 801D2788
extern "C" unsigned long fn_801D2788(SLib_io_file* self, void* dst, unsigned long off, unsigned long len) {
    if (dst == 0 || len == 0) return 0;
    if (self->f1c != 1 && self->f1c != 2) return 0;
    if (off > self->f10) return 0;
    unsigned long n = len;
    unsigned long total;
    unsigned long copied;
    copied = 0;
    total = 0;
    if (off + len > self->f10) n = self->f10 - off;
    char* d = (char*)self->pt_PrefetchLock();
    if (d != 0) {
        char* o = *(char**)(d + 0x10);
        unsigned long dsz = *(unsigned long*)(d + 0x08);
        char* x = *(char**)(o + 0x08);
        unsigned long rel = off - *(unsigned long*)(x + 0x5C);
        if (dsz > rel) {
            copied = dsz - rel;
            if (copied > n) copied = n;
            memcpy(dst, *(char**)(d + 0x0C) + rel, copied);
        }
        self->PrefetchUnlock();
    }
    if (n > copied) {
        if (BIG_b_IsBinaryData()) {
            unsigned long tmp = 0;
            n = n - copied;
            total = n;
            fn_8002D720((char*)dst + copied, &tmp, n, 2, 0);
        } else {
            n = n - copied;
            total = self->dev->s21b(self->blk20, (char*)dst + copied, off + copied, n, 0);
        }
        if (total != 0) total = n;
    }
    total = total + copied;
    if (total < len) memset((char*)dst + total, 0, len - total);
    return total;
}

// 801D2914
extern "C" unsigned long fn_801D2914(SLib_io_file* self, void* dst, unsigned long off, unsigned long len) {
    if (self->f1c != 1) return 0;
    if (dst == 0 || len == 0) return 0;
    if (off > self->f10) return 0;
    unsigned long n = len;
    if (off + len > self->f10) n = self->f10 - off;
    char* d = (char*)self->pt_PrefetchLock();
    if (d != 0) {
    char* o = *(char**)(d + 0x10);
    unsigned long dsz = *(unsigned long*)(d + 0x08);
    char* x = *(char**)(o + 0x08);
    unsigned long rel = off - *(unsigned long*)(x + 0x5C);
    if (dsz > rel) {
        unsigned long m = dsz - rel;
        if (m > n) m = n;
        memcpy(dst, *(char**)(d + 0x0C) + rel, m);
        self->PrefetchUnlock();
        return m;
    }
    self->PrefetchUnlock();
    }
    return 0;
}

// 801D2A04: read len bytes at off (prefetch cache first, then the device). The tail clear uses the device read's return value
// (`wait`) as the offset, exactly as the original does (possible engine bug: it is not the copied byte count).
unsigned long SLib_io_file::uReadAsyncWait(void* dst, unsigned long off, unsigned long len) {
    unsigned long wait;
    unsigned long copied;
    unsigned long total;
    total = 0;
    if (this->f1c != 1) return 0;
    if (dst == 0 || len == 0) return -1;
    if (this->f1c != 1) return -1;
    if (off > this->f10) return -1;
    copied = 0;
    wait = 0;
    unsigned long n = (off + len > this->f10) ? this->f10 - off : len;
    SLib_prefetch_tt_Desc* d = this->pt_PrefetchLock();
    if (d != 0) {
        char* p = (char*)d;
        char* o = *(char**)(p + 0x10);
        unsigned long dsz = *(unsigned long*)(p + 0x08);
        char* x = *(char**)(o + 0x08);
        unsigned long rel = off - *(unsigned long*)(x + 0x5C);
        if (dsz > rel) {
            copied = dsz - rel;
            if (copied > n) copied = n;
            memcpy(dst, *(char**)(p + 0x0C) + rel, copied);
            total = copied;
        }
        this->PrefetchUnlock();
    }
    if (n > copied) {
        n = n - copied;
        wait = this->dev->s22(this->blk20, (char*)dst + copied, off + copied, n, this->f38, 0);
        if (wait != 0) total = total + n;
    }
    if (total < len) memset((char*)dst + wait, 0, len - wait);
    return total;
}

// 801D2B64: start an asynchronous read of len bytes at off (clamped to the data end)
extern "C" long fn_801D2B64(SLib_io_file* self, void* dst, unsigned long off, unsigned long len, long a7, long a8) {
    if (self->f1c != 1) return 0;
    if (dst == 0 || len == 0) return -1;
    if (off > self->f10) return -1;
    self->dev->s23(self->blk20, dst, off, (off + len > self->f10) ? self->f10 - off : len, a7, a8, 0);
    return 0;
}

// 801D2C1C
void SLib_io_file::CancelAsync() {
    this->dev->s26(this->blk20);
}

// 801D2C38
SLib_prefetch_tt_Desc* SLib_io_file::pt_PrefetchLock() {
    unsigned long s = this->f18;
    this->f18 = 1;
    switch (s) {
    case 1:
        return 0;
    case 2:
    case 3:
        this->f18 = s;
        return 0;
    }
    SLib_prefetch_tt_Desc* d = this->f14;
    if (d != 0) return d;
    this->f18 = 0;
    return 0;
}

// 801D2C90
void SLib_io_file::PrefetchUnlock() {
    switch (this->f18) {
    case 0:
        return;
    case 2: {
        SLib_prefetch_tt_Desc* d = this->f14;
        if (d != 0) d->Destroy();
        this->f14 = 0;
        break;
    }
    case 3: {
        SLib_prefetch_tt_Desc* d = this->f14;
        if (d != 0) d->FreeStorage();
        this->f14 = 0;
        break;
    }
    }
    this->f18 = 0;
}

// 801D2D18
void SLib_io_file::PrefetchDestroy() {
    switch (this->f18) {
    case 0: {
        SLib_prefetch_tt_Desc* d = this->f14;
        this->f18 = 1;
        if (d != 0) d->Destroy();
        this->f14 = 0;
        this->f18 = 0;
        break;
    }
    case 1:
        this->f18 = 2;
        break;
    case 3:
        this->f18 = 2;
        break;
    }
}

// 801D2DA0
extern "C" long fn_801D2DA0() {
    return fn_802733E8() == 0;
}


// 801D2DC8 __sinit_\SLib_wave_load_cpp is generated from the six pooled GUID objects defined above the wave loader
// (#pragma pool_data on: the target addresses them as one block, base + 0x10 * i).
// NONMATCHING: 99.2% symbol names only: the target calls the GUID constructor fn_801D2F3C (a weak copy kept in the
// SND unit) and names the pooled block lbl_804BFDB0; the instructions are identical
