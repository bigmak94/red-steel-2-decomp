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
    virtual void d5();
    virtual void d6(void* dst, void* src, unsigned long n);  // offset 0x20: copy one chunk
    virtual void d7();
    virtual void d8(long a, long b);       // offset 0x28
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

// NONMATCHING: 77.8% logic written from the asm block by block; stack layout and register allocation differ, lwbrx byte swap is open-coded
// 801D11C0 (3488 bytes): the wave file loader. RIFF/WAVE chunk walk: fmt (+ extensible GUID -> pitchshifter
// table), fact, cue (+ LIST/adtl labl/ltxt), data. Reads go through fn_8002CCDC (u32 LE), fn_8002CC1C (u16 LE),
// fn_8002C964 (u8) on the stream handle; DD9C / Priv_ReadDOEu16 / Priv_ReadDOEu8 with dst 0 skip 4 / 2 / 1 bytes.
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
extern char lbl_804BFDB0[0x60];

#define WLD_RD32() ((unsigned long)fn_8002CCDC(&h, 2, 0, 0))
#define WLD_RD16() (fn_8002CC1C(&h, 2, 0))
#define WLD_RD8() (fn_8002C964(&h, 2, 0))
#define WLD_SKIP(n) fn_8002D720(0, &h, (n), 1, 0)
#define WLD_SKIP4() fn_8002DD9C(0, &h, 1, 0)
#define WLD_SKIP2() Priv_ReadDOEu16(0, &h, 1, 0)
#define WLD_SKIP1() Priv_ReadDOEu8(0, &h, 1, 0)
#define WLD_FAIL() do { fn_80025044(sa, 0); return 0; } while (0)
#define WLD_U32(off) (*(unsigned long*)(w + (off)))
#define WLD_U16(off) (*(unsigned short*)(w + (off)))
#define WLD_CUE(i) (*(char**)(w + 0x50) + (i) * 0x14)
#define WLD_BLOAD(off) (((SLib_aux_pitchshifter*)(void*)&hdr)->b_Load(*(SLib_bridge::LOA::tt_File*)(lbl_804BFDB0 + (off))))

extern "C" long fn_801D11C0(SLib_wave* arg0, void* arg1, long arg2, unsigned long arg3) {
    char* w = (char*)arg0;
    char sa[0x14];                       // TOOsarray (fn_80025884): +0 data, +4 stride, +0xC flag
    unsigned char buf[0x400];            // sp70: string scratch
    void* h = 0;                         // sp14: stream handle
    struct { unsigned long f0; unsigned short h4; unsigned short h6; unsigned char b8[8]; } hdr;   // sp28..sp37
    struct { void* a; long b; unsigned long c, d, e; } ref;                                         // sp38..sp4C
    unsigned long sizeOut = 0;           // spC
    unsigned long sp10 = 0;              // loop index
    unsigned long dg[4];                 // sp18..sp24: digits
    unsigned long pos = 0xC;             // r31: file offset
    unsigned long left = 0;              // r17: bytes left in the chunk
    unsigned long sz = 0;
    unsigned long cid, cnt, cue, i;
    long loop = 1;                       // r30
    unsigned char* p;
    unsigned long k, n;
    unsigned long old;

    memset(buf, 0, 0x400);
    hdr.f0 = 0;
    hdr.h4 = 0;
    hdr.h6 = 0;
    memset(hdr.b8, 0, 8);
    ref.a = arg1;
    ref.b = arg2;
    ref.c = 0;
    ref.d = 0;
    ref.e = 0;
    fn_80025884(sa);
    h = fn_8003101C(arg1, &ref, &sizeOut, 0, 0, 0x19000);
    if (h == 0) WLD_FAIL();
    if (sizeOut == 0) WLD_FAIL();

    // RIFF <size> WAVE
    {
        unsigned long riff = WLD_RD32();
        WLD_RD32();
        if (riff - 0x46460000UL != 0x4952UL) WLD_FAIL();
        if (WLD_RD32() - 0x45560000UL != 0x4157UL) WLD_FAIL();
    }
    pos = 0xC;

    // chunks up to fmt
    for (;;) {
        if (pos > 0x19000) WLD_FAIL();
        cid = WLD_RD32();
        if (cid - 0x20740000UL == 0x6D66UL) {       // "fmt "
            sz = WLD_RD32();
            break;
        }
        sz = WLD_RD32();
        pos += 8;
        WLD_SKIP(sz);
        pos += sz;
    }
    if (sz < 0xE) WLD_FAIL();
    WLD_U16(0x40) = WLD_RD16();
    WLD_U16(0x42) = WLD_RD16();
    WLD_U32(0x44) = WLD_RD32();
    WLD_SKIP4();
    WLD_SKIP2();
    pos += 0x16;
    left = sz - 0xE;
    if (WLD_U16(0x42) > 1) WLD_U32(0x60) |= 1;

    {
        unsigned short fmt = WLD_U16(0x40);
        if (fmt == 0x5050 || fmt == 0x5051 || fmt == 1 || fmt == 0x3156 || fmt == 0x166) {
            // plain format: nothing more to read
        } else if (fmt == 0xFFFE) {
            WLD_SKIP2();
            WLD_SKIP2();
            WLD_SKIP2();
            WLD_U32(0x48) = WLD_RD32();
            hdr.f0 = WLD_RD32();
            hdr.h4 = WLD_RD16();
            hdr.h6 = WLD_RD16();
            fn_8002D720(hdr.b8, &h, 8, 2, 0);
            pos += 0x1A;
            left -= 0x1A;
            if (WLD_BLOAD(0x00)) {
                WLD_U16(0x40) = 1;
            } else if (WLD_BLOAD(0x20)) {
                WLD_U16(0x40) = 0x3156;
            } else if (WLD_BLOAD(0x30)) {
                WLD_U16(0x40) = 0x5050;
            } else if (WLD_BLOAD(0x50)) {
                WLD_U16(0x40) = 0x166;
            } else if (WLD_BLOAD(0x40)) {
                WLD_U16(0x40) = 0x5051;
            } else {
                WLD_FAIL();
            }
        } else {
            WLD_FAIL();
        }
    }
    if (left != 0) {
        WLD_SKIP(left);
        pos += left;
    }

    // main chunk loop
    while (loop) {
        if (pos & 1) {
            WLD_SKIP1();
            pos += 1;
        }
        if (pos > 0x19000) WLD_FAIL();
        cid = WLD_RD32();
        sz = WLD_RD32();
        pos += 8;

        if (cid == 0x74636166UL) {                  // "fact"
            if (sz < 8) continue;
            WLD_U32(0x64) = WLD_RD32();
            WLD_RD32();
            pos += 8;
            WLD_SKIP(sz - 8);
            pos = pos + sz - 8;
            continue;
        }
        if (cid == 0x20657563UL) {                  // "cue "
            cnt = WLD_RD32();
            WLD_U32(0x4C) = cnt;
            pos += 4;
            left = sz - 4;
            {
                void* heap = fn_80007368(lbl_804A807C);
                void* mem = fn_800400DC(lbl_804A807C, cnt * 0x14 + 0x10, *(void**)((char*)heap + 0x24));
                void* arr = __construct_new_array(mem, 0, 0, 0x14, cnt);
                WLD_U32(0x50) = (unsigned long)arr;
                memset(arr, 0, cnt * 0x14);
            }
            sp10 = 0;
            while (sp10 < WLD_U32(0x4C)) {
                char* e = WLD_CUE(sp10);
                *(unsigned long*)(e + 0x0) = WLD_RD32();
                *(unsigned long*)(e + 0x4) = WLD_RD32();
                WLD_SKIP4();
                WLD_SKIP4();
                WLD_SKIP4();
                WLD_SKIP4();
                pos += 0x18;
                left -= 0x18;
                sp10 = sp10 + 1;
            }
            if (left != 0) {
                WLD_SKIP(left);
                pos += left;
            }
            continue;
        }
        if (cid == 0x5453494CUL) {                  // "LIST"
            unsigned long ltype = WLD_RD32();
            pos += 4;
            if (sz != 4 && ltype != 0x6C746461UL) {  // not "adtl": skip the body
                WLD_SKIP(sz - 4);
                pos = pos + sz - 4;
            }
            continue;
        }
        if (cid == 0x6C62616CUL) {                  // "labl"
            if (WLD_U32(0x4C) == 0) WLD_FAIL();
            cue = WLD_RD32();
            pos += 4;
            left = sz - 4;
            cnt = WLD_U32(0x4C);
            sp10 = 0;
            while (sp10 < cnt && cue != *(unsigned long*)WLD_CUE(sp10)) sp10 = sp10 + 1;
            if (sp10 == cnt) WLD_FAIL();
            *(unsigned long*)(WLD_CUE(sp10) + 0xC) = 0;
            *(unsigned long*)(WLD_CUE(sp10) + 0x10) = 0;
            memset(buf, 0, 0x400);
            k = 0;
            do {
                unsigned char c = WLD_RD8();
                buf[k] = c;
                k++;
                pos += 1;
                left -= 1;
                if (c == 0) break;
            } while (1);
            if (left != 0) {
                WLD_SKIP(left);
                pos += left;
            }
            {
                char* e = WLD_CUE(sp10);
                unsigned char* d = (unsigned char*)(e + 0xC);
                n = 0;
                for (k = 0; k < 4; k++) {
                    unsigned char c = buf[k];
                    if (c >= 'A' && c <= 'Z') {
                        *d++ = c + 0x20;
                    } else if (c >= 'a' && c <= 'z') {
                        *d++ = c;
                    } else {
                        break;
                    }
                    n++;
                }
                old = *(unsigned long*)(e + 0xC);
                *(unsigned long*)(e + 0xC) = ((old & 0xFF) << 24) | ((old & 0xFF00) << 8) |
                                             ((old >> 8) & 0xFF00) | (old >> 24);
            }
            dg[0] = dg[1] = dg[2] = dg[3] = 0;
            p = buf + n;
            k = 0;
            for (i = 0; i < 4; i++) {
                unsigned char c = *p;
                if (c < '0' || c > '9') break;
                dg[k] = c - '0';
                k++;
                p++;
            }
            {
                char* e = WLD_CUE(sp10);
                switch (k) {
                case 0:
                    *(unsigned long*)(e + 0x10) = 0;
                    break;
                case 1:
                    *(unsigned long*)(e + 0x10) = dg[0];
                    break;
                case 2:
                    *(unsigned long*)(e + 0x10) = dg[1] + dg[0] * 10;
                    break;
                case 3:
                    *(unsigned long*)(e + 0x10) = dg[1] * 10 + dg[2] + dg[0] * 100;
                    break;
                case 4:
                    *(unsigned long*)(e + 0x10) = dg[3] + dg[2] * 10 + dg[0] * 1000 + dg[1] * 100;
                    break;
                }
            }
            continue;
        }
        if (cid == 0x7478746CUL) {                  // "ltxt"
            if (WLD_U32(0x4C) == 0) WLD_FAIL();
            cue = WLD_RD32();
            cnt = WLD_U32(0x4C);
            sp10 = 0;
            while (sp10 < cnt && cue != *(unsigned long*)WLD_CUE(sp10)) sp10 = sp10 + 1;
            if (sp10 == cnt) WLD_FAIL();
            *(unsigned long*)(WLD_CUE(sp10) + 0x8) = WLD_RD32();
            pos += 8;
            if (sz - 8 != 0) {
                WLD_SKIP(sz - 8);
                pos = pos + sz - 8;
            }
            continue;
        }
        if (cid == 0x61746164UL) {                  // "data"
            WLD_U32(0x58) = sz;
            WLD_U32(0x5C) = pos;
            fn_801D2534((SLib_io_file*)arg0, (SLib_io_dev*)arg1, arg2);
            WLD_U32(0x10) = WLD_U32(0x5C) + WLD_U32(0x58);
            if (BIG_b_IsBinaryData() && arg3 == 1) {
                WLD_U32(0x1C) = 2;
            } else if (fn_801D258C((SLib_io_file*)arg0, arg3) == 0) {
                WLD_FAIL();
            }
            {
                void* obj = fn_801E3394(WLD_U16(0x40), arg0);
                WLD_U32(0x3C) = (unsigned long)obj;
                if (obj != 0) {
                    void** vt = *(void***)obj;
                    h = ((void* (*)(void*, void*))vt[7])(obj, h);
                    if (h != 0) {
                        void* o2 = (void*)WLD_U32(0x3C);
                        ((void (*)(void*))(*(void***)o2)[11])(o2);
                    } else {
                        void* o3 = (void*)WLD_U32(0x3C);
                        if (o3 != 0) ((void (*)(void*, long))(*(void***)o3)[2])(o3, 1);
                        WLD_U32(0x3C) = 0;
                    }
                }
                if (WLD_U32(0x3C) == 0) WLD_FAIL();
            }
            loop = 0;
            continue;
        }
        // any other chunk: not consumed (the header is already counted)
    }

    // finish: cue table -> index list
    WLD_U32(0x54) = 0;
    cnt = WLD_U32(0x4C);
    if (cnt != 0) {
        fn_800258C0(sa, 4, 0x64, 1);
        SetFastMode__9TOOsarrayFUl(sa, 1);
        sp10 = 0;
        i = 0;
        while (i < cnt) {
            fn_80025B18(sa, *(unsigned long*)(WLD_CUE(i) + 0x4), &sp10);
            i = sp10 + 1;
            sp10 = i;
        }
        SetFastMode__9TOOsarrayFUl(sa, 0);
        if (*(unsigned long*)(sa + 0xC) != 0) {
            void* heap = fn_80007368(lbl_804A807C);
            WLD_U32(0x54) = (unsigned long)fn_800400DC(lbl_804A807C, cnt * 2, *(void**)((char*)heap + 0x24));
            i = 0;
            while (i < cnt) {
                unsigned long stride = *(unsigned long*)(sa + 0x4);
                char* data = *(char**)sa;
                unsigned long v = *(unsigned long*)(data + i * stride + 0x4);
                ((unsigned short*)WLD_U32(0x54))[i] = (unsigned short)v;
                sp10 = i + 1;
                i = sp10;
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

// NONMATCHING: 99.8% loop index register (clrlwi/mullw on r0 instead of r7)
// 801D2180
void SLib_wave::DemuxDataBuffer() {
    if (this->f6c == 0) return;
    if ((this->f60 & 2) == 0) return;
    unsigned long n = this->f68;
    char* buf = (char*)fn_800401B0(lbl_804A807C, n, 0x20, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
    unsigned long chunk = this->f68 / this->h42;
    for (unsigned short i = 0; i < this->h42; i++) {
        this->f3c->d6(buf + i * chunk, this->f6c, chunk);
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

// NONMATCHING: 92% the (n > 4 ? a8 : 0) flag is a subic/subfe/andc sequence in the target; the compiler emits subfc/and instead
// 801D2300
extern "C" unsigned long fn_801D2300(SLib_wave* self, void* buf, unsigned long a5, unsigned long a6, long a7, unsigned long a8) {
    unsigned long n = (*(unsigned long*)((char*)lbl_8054E004 + 0x9D8)) & 0xF;
    unsigned long cnt = self->h42;
    unsigned long p30 = a5 * cnt;
    unsigned long t = (n > 4) ? a8 : 0;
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

// NONMATCHING: 97.8% register allocation of copied/total and the dst+copied address
// 801D2788
extern "C" unsigned long fn_801D2788(SLib_io_file* self, void* dst, unsigned long off, unsigned long len) {
    if (dst == 0 || len == 0) return 0;
    if (self->f1c != 1 && self->f1c != 2) return 0;
    if (off > self->f10) return 0;
    unsigned long n = len;
    unsigned long total = 0;
    unsigned long copied = 0;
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
            if (total != 0) total = n;
        }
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

// NONMATCHING: 90.7% register allocation of the copy counters (logic verified)
// 801D2A04
unsigned long SLib_io_file::uReadAsyncWait(void* dst, unsigned long off, unsigned long len) {
    if (this->f1c != 1) return 0;
    if (dst == 0 || len == 0) return -1;
    if (this->f1c != 1) return -1;
    if (off > this->f10) return -1;
    unsigned long n = len;
    if (off + len > this->f10) n = this->f10 - off;
    unsigned long r25 = 0;
    unsigned long copied = 0;
    unsigned long wait = 0;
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
            r25 = copied;
        }
        this->PrefetchUnlock();
    }
    if (n > copied) {
        n = n - copied;
        wait = this->dev->s22(this->blk20, (char*)dst + copied, off + copied, n, this->f38, 0);
        if (wait != 0) r25 = r25 + n;
    }
    if (r25 < len) memset((char*)dst + wait, 0, len - wait);
    return r25;
}

// NONMATCHING: 82.6% register allocation of the argument copies before the virtual call
// 801D2B64
extern "C" long fn_801D2B64(SLib_io_file* self, void* dst, unsigned long off, unsigned long len, long a7, long a8) {
    long p8 = a8;
    long p7 = a7;
    unsigned long l = len;
    unsigned long o = off;
    if (self->f1c != 1) return 0;
    if (dst == 0 || l == 0) return -1;
    if (o > self->f10) return -1;
    unsigned long n = l;
    if (o + l > self->f10) n = self->f10 - o;
    self->dev->s23(self->blk20, dst, o, n, p7, p8, 0);
    return 0;
}

// 801D2C1C
void SLib_io_file::CancelAsync() {
    this->dev->s26(this->blk20);
}

// NONMATCHING: 72.3% block layout of the prefetch-state branches (the store block sits between the state-1 return and the descriptor path)
// 801D2C38
SLib_prefetch_tt_Desc* SLib_io_file::pt_PrefetchLock() {
    unsigned long s = this->f18;
    this->f18 = 1;
    if ((unsigned long)(s - 2) <= 1) {
        this->f18 = s;
        return 0;
    } else if (s == 1) {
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


// 801D2DC8 is the static initializer of this unit (__sinit_\SLib_wave_load_cpp, 372 bytes): six calls of
// fn_801D2F3C (the 16-byte record filler of SND) on the 0x60-byte table lbl_804BFDB0.
extern char lbl_804BFDB0[0x60];
extern "C" void fn_801D2F3C(void* p, unsigned long a, short b, short c, unsigned char d, unsigned char e,
                            unsigned char f, unsigned char g, unsigned char h, unsigned char i,
                            unsigned char j, unsigned char k);
// NONMATCHING: 92% the compiler generates the real initializer (__sinit_\SLib_wave_load_cpp) from global objects; written as a plain function (fn_801D2DC8) with the same six calls
extern "C" void fn_801D2DC8() {
    char* base = lbl_804BFDB0;
    unsigned long zero = 0;
    unsigned long s38 = 0x38;
    unsigned long s9b = 0x9B;
    unsigned long s71 = 0x71;
    fn_801D2F3C(base + 0x00, 1, 0, 0x10, 0x80, 0, 0, 0xAA, zero, s38, s9b, s71);
    fn_801D2F3C(base + 0x10, 3, 0, 0x10, 0x80, 0, 0, 0xAA, zero, s38, s9b, s71);
    fn_801D2F3C(base + 0x20, 0x3156, 0, 0x10, 0x80, 0, 0, 0xAA, zero, s38, s9b, s71);
    fn_801D2F3C(base + 0x30, 0x5050, 0, 0x10, 0x80, 0, 0, 0xAA, zero, s38, s9b, s71);
    fn_801D2F3C(base + 0x40, 0x5051, 0, 0x10, 0x80, 0, 0, 0xAA, zero, s38, s9b, s71);
    fn_801D2F3C(base + 0x50, 0x166, 0, 0x10, 0x80, 0, 0, 0xAA, zero, s38, s9b, s71);
}
