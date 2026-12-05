// Sound library (SLib) prefetch / wave-buffer helpers of the LyN engine, functions 0x801D11C0-0x801D2F3C (part).
// Packet D0520. SLib_io_file is the prefetch state block at the start of an SLib_wave object (fields 0x00-0x37),
// the wave fields (0x38-0x6C) are the same object. Device slots are virtual: vtable offset = 8 + 4 * index.
// fn_801D11C0 (3488 bytes, the wave file loader: RIFF-style chunk walk) is not written in this pass.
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

// NONMATCHING: 86.8% the (n >= 5 && a8 != 0) flag is a subfic/subfe/andc sequence in the target; register order differs
// 801D2300
extern "C" unsigned long fn_801D2300(SLib_wave* self, void* buf, unsigned long a5, unsigned long a6, long a7, unsigned long a8) {
    unsigned long n = (*(unsigned long*)((char*)lbl_8054E004 + 0x9D8)) & 0xF;
    unsigned long cnt = self->h42;
    unsigned long p30 = a5 * cnt;
    unsigned long t = (n > 4) ? a8 : 0;
    unsigned long flag = t ? 4 : 0;
    self->f3c->d8(flag, 0);
    unsigned long p28 = a6 * cnt;
    if (fn_801D2DA0()) {
        p28 = self->f3c->d4(p30, buf, p28, a7);
    } else {
        memset(buf, 0, p28);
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

// NONMATCHING: 94.8% register allocation of copied/total and the dst+copied address
// 801D2788
extern "C" unsigned long fn_801D2788(SLib_io_file* self, void* dst, unsigned long off, unsigned long len) {
    if (dst == 0 || len == 0) return 0;
    if (self->f1c != 1 && self->f1c != 2) return 0;
    if (off > self->f10) return 0;
    unsigned long n = len;
    if (off + len > self->f10) n = self->f10 - off;
    unsigned long total = 0;
    unsigned long copied = 0;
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
            if (self->dev->s21b(self->blk20, (char*)dst + copied, off + copied, n, 0) != 0) total = n;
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
    if (self->f1c != 1) return 0;
    if (dst == 0 || len == 0) return -1;
    if (off > self->f10) return -1;
    unsigned long n = len;
    if (off + len > self->f10) n = self->f10 - off;
    self->dev->s23(self->blk20, dst, off, n, a7, a8, 0);
    return 0;
}

// 801D2C1C
void SLib_io_file::CancelAsync() {
    this->dev->s26(this->blk20);
}

// NONMATCHING: 72.5% block layout of the prefetch-state branches (the store block sits between the state-1 return and the descriptor path)
// 801D2C38
SLib_prefetch_tt_Desc* SLib_io_file::pt_PrefetchLock() {
    unsigned long s = this->f18;
    this->f18 = 1;
    if ((unsigned long)(s - 2) > 1) {
        if (s == 1) return 0;
        SLib_prefetch_tt_Desc* d = this->f14;
        if (d != 0) return d;
        this->f18 = 0;
        return 0;
    }
    this->f18 = s;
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


// 801D2DC8 is the static initializer of this unit (__sinit_\SLib_wave_load_cpp, 372 bytes). The compiler names it
// after the source file, so it is not written here. Its body is six calls of
//   fn_801D2F3C(lbl_804BFDB0 + off, id, 0, 0x10, 0x80, 0, 0, 0xAA, 0, 0x38, 0x9B, 0x71)
// with (off, id) = (0x00, 1), (0x10, 3), (0x20, 0x3156), (0x30, 0x5050), (0x40, 0x5051), (0x50, 0x166).
