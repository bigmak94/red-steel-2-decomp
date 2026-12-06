// SLib buffer / PCM codec helpers of packet D0309: engine 0x801E3CE0-0x801E467C (sound library: buffer channels,
// codec_pcm, AX/AI init, stream seek).
// Layouts: SLib_buffer (obj): +4 total length, +0x10 channel count, +0x14 channel record array (stride 0x28),
// +0x1C read position, +0x24 codec. Channel record: +8 voice ptr, +0x10/+0x14 params, +0x18 dirty flag,
// +0x20 sub-block. SLib_codec: +0 vptr, +4 wave, +8 flags. SLib_wave: +0x42 channels (u16), +0x58 data size,
// +0x5C data base, +0x60 flags.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // engine heap
extern char lbl_8044FF78[];                      // vtable of the 0x801E4338 object
extern char __vt__16SLib_codec_pcm_S[];          // vtable of SLib_codec_pcm_S
extern void* lbl_8054E030;                       // channel update hook (sda21)

extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_800400DC(void*, unsigned long, void*);
extern "C" void* fn_800401B0(void*, unsigned long, unsigned long, void*);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" long fn_801D2788(void*, void*, unsigned long, unsigned long);
extern "C" long fn_801BCE94(void*, void*, unsigned long, unsigned long);
extern "C" void fn_801FA780(void*, void*, unsigned long, unsigned long);
extern "C" long fn_801FAC10(void*, void*, unsigned long, long, long, long, void*);
extern "C" void fn_801F97F8(void*);
extern "C" long fn_801BDC70(void*);
extern "C" char* fn_801BD6A4(char*);
extern "C" void fn_801B711C(void*, unsigned long);
extern "C" long fn_801B7750(void*, long);
extern "C" void __ct__10SLib_codecFP9SLib_wave(void*, void*);
extern "C" void* __dt__10SLib_codecFv(void*, short);
extern "C" unsigned long VIGetDimmingCount();
extern "C" void DCFlushRange(void*, unsigned long);
extern "C" void fn_802F4440(long);
extern "C" void fn_8036FD40(long);
extern "C" void fn_8036FC00();
extern "C" void fn_8036FD20();
extern "C" void fn_802F2C00();
extern "C" void fn_802F4460(long);
extern "C" void fn_801E46E0(char*);
extern "C" void fn_801E46E4();
extern "C" void fn_803716E0();
extern "C" void fn_801E463C();
extern "C" void AIInit(void*);
extern "C" void AXInit();
extern "C" void AXFXSetHooks(void*, void*);
extern "C" void AXRegisterCallback(void*);
extern "C" unsigned char SCGetSoundMode();

void SLib_pcmMux(short* dst, unsigned long a, short* src, unsigned long b, unsigned long c);
void SLib_pcmDemuxChannel(short* dst, short* src, unsigned long a, unsigned long ch, unsigned long n);

struct SLib_wave_ {
    char p0[0x42];
    unsigned short ch;          // 0x42
    char p44[0x58 - 0x44];
    unsigned long size;         // 0x58
    unsigned long base;         // 0x5C
    unsigned long flags;        // 0x60
};

struct SLib_codec_ {
    void* vt;                   // 0x00
    SLib_wave_* wave;           // 0x04
    unsigned long flags;        // 0x08
};

struct SLib_bufent_ {
    char p0[8];
    void* ptr;                  // 0x08 voice
    unsigned long u10;          // 0x10
    unsigned long u14;          // 0x14
    unsigned long flag18;       // 0x18
    char rest[0x28 - 0x1C];
};

struct SLib_sub_ {
    char p0[0xC];
    unsigned long blk;          // 0x0C
    unsigned long stride;       // 0x10
};

struct SLib {
    static void Destroy();
};

class SLib_instance_S {
public:
    class tt_Resource;
    static void ModuleInit();
    static void StreamingProc(class SLib_S* s);
    static void Mono_UpdateChannel(tt_Resource* r, long l, unsigned long ul, float a, float b, const long* c, const long* d);
    static void Stereo_UpdateChannel(tt_Resource* r, long l, unsigned long ul, float a, float b, const long* c, const long* d);
    static void DPL2_UpdateChannel(tt_Resource* r, long l, unsigned long ul, float a, float b, const long* c, const long* d);
};

// Vtable view: the mode setter is virtual slot 15 (offset 0x44 = 8 + 4 * 15).
class SLib_vt_disp_ {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void SetMode(long m);
};

class SLib_codec_pcm_S {
public:
    unsigned long uGetSampleCount();
    unsigned long u_GetDataBufferSize();
};

class SLib_buffer_S {
public:
    long u_GetSampleSeek(unsigned long v);
};

// Channel buffer: fills each channel's voice with its share of the data, then mixes the channels into dst.
// NONMATCHING: 90.6% register allocation and block layout of the channel loop
extern "C" unsigned long fn_801E3CE0(char* self, short* dst, unsigned long size) {
    char* ents = *(char**)(self + 0x14);
    if (ents == 0 || *(void**)(ents + 8) == 0) {
        return 0;
    }
    char* buf = (char*)fn_8001CBD8(lbl_804A807C, size);
    memset(buf, 0, size);
    unsigned long count = *(unsigned long*)(self + 0x10);
    unsigned long step = size / count;
    unsigned long produced = 0;
    unsigned long zero = 0;
    char* chan = buf;
    unsigned long off = 0;
    for (unsigned long i = 0; i < count; i++, off += 0x28) {
        if (*(unsigned long*)(*(char**)(self + 0x14) + off + 0x18) != 0) {
            *(unsigned long*)(*(char**)(self + 0x14) + off + 0x18) = zero;
            SLib_bufent_* e = (SLib_bufent_*)(*(char**)(self + 0x14) + off);
            fn_801FA780(e->ptr, e, e->u10, e->u14);
        }
        unsigned long pos = 0;
        for (;;) {
            SLib_bufent_* e = (SLib_bufent_*)(*(char**)(self + 0x14) + off);
            long ret = fn_801FAC10(e->ptr, chan + pos, step - pos, 0, 2, 1, (char*)e + 0x20);
            if (ret != -3) {
                if (ret <= 0) {
                    break;
                }
                pos += ret;
            }
            if (!(step > pos)) {
                break;
            }
        }
        produced += pos;
        chan += step;
    }
    SLib_pcmMux(dst, step * count, (short*)buf, step * count, count);
    fn_800403C4(lbl_804A807C, buf);
    return produced;
}

// NONMATCHING: 92.2% register allocation (zero store kept in a register)
extern "C" void fn_801E3E2C(char* self) {
    unsigned long zero = 0;
    unsigned long i = 0;
    unsigned long off = 0;
    while (i < *(unsigned long*)(self + 0x10)) {
        if (*(void**)(*(char**)(self + 0x14) + off + 8) != 0) {
            fn_801F97F8(*(void**)(*(char**)(self + 0x14) + off + 8));
            fn_800403C4(lbl_804A807C, *(void**)(*(char**)(self + 0x14) + off + 8));
        }
        i++;
        *(void**)(*(char**)(self + 0x14) + off + 8) = (void*)zero;
        off += 0x28;
    }
}

// Streams up to maxn blocks of step bytes from the source (base, total, position, codec) into dst.
// NONMATCHING: 97.4% register allocation in the block loop
extern "C" unsigned long fn_801E3EB4(char* dst, unsigned long step, unsigned long maxn, char* o) {
    unsigned long total = *(unsigned long*)(o + 4);
    unsigned long pos = *(unsigned long*)(o + 0x1C);
    SLib_sub_* sub = *(SLib_sub_**)(o + 0x24);
    unsigned long n = 0;
    if (total <= pos) {
        return 0;
    }
    unsigned long blk = sub->blk;
    unsigned long q = pos / blk;
    unsigned long rem = pos - q * blk;
    unsigned long cnt = (total - pos) / step;
    unsigned long left = blk - rem;
    unsigned long off = rem + sub->stride * (q * blk);
    if (cnt < maxn) {
        maxn = cnt;
    }
    unsigned long remain = maxn * step;
    while (remain >= left) {
        long ret = fn_801BCE94(sub, dst, *(unsigned long*)o + off, left);
        left = sub->blk;
        q += 1;
        n += ret;
        dst += ret;
        remain -= ret;
        off = sub->stride * (q * sub->blk);
        if (ret == 0) {
            break;
        }
    }
    if (remain != 0) {
        n += fn_801BCE94(sub, dst, *(unsigned long*)o + off, remain);
    }
    *(unsigned long*)(o + 0x1C) += n;
    return n / step;
}

// Position update: mode 0 sets pos = lo, 1 adds lo, 2 sets pos = total + lo. Returns -1 when pos is past total.
// NONMATCHING: 95.4% the 64-bit delta sign test of modes 1/2 is reproduced; the zero high word is re-materialised per arm (r4 not r8)
extern "C" long fn_801E3FB8(char* self, unsigned long, long long delta, long mode) {
    unsigned long lo = (unsigned long)delta;
    switch (mode) {
    case 0:
        *(unsigned long*)(self + 0x1C) = lo;
        break;
    case 1:
        if (delta < 0) {
            unsigned long long t = *(unsigned long*)(self + 0x1C);
            t += delta;
            *(unsigned long*)(self + 0x1C) = (unsigned long)t;
        } else {
            *(unsigned long*)(self + 0x1C) += lo;
        }
        break;
    case 2:
        if (delta < 0) {
            unsigned long long t = *(unsigned long*)(self + 4);
            t += delta;
            *(unsigned long*)(self + 0x1C) = (unsigned long)t;
        } else {
            *(unsigned long*)(self + 0x1C) = *(unsigned long*)(self + 4) + lo;
        }
        break;
    default:
        return -1;
    }
    unsigned long pos = *(unsigned long*)(self + 0x1C);
    unsigned long total = *(unsigned long*)(self + 4);
    return (pos > total) ? -1 : 0;
}

extern "C" unsigned long fn_801E4088(char* self) {
    return *(unsigned long*)(self + 0x1C);
}

extern "C" long fn_801E4090(char* self) {
    *(unsigned long*)(self + 0x1C) = 0;
    *(unsigned long*)(self + 0x14) = 0;
    *(unsigned long*)(self + 0x10) = 0;
    *(unsigned long*)(self + 0x18) = 0;
    return 0;
}

// Size of the buffer block: 0x48 header + per channel a 0x28 record and 0x2BE of data.
// (Accumulating into a local with the field read twice keeps the two mulli; a single read folds them.)
extern "C" unsigned long fn_801E40AC(char* self) {
    unsigned long size = 0x48;
    size += *(unsigned long*)(self + 0x10) * 0x28;
    size += *(unsigned long*)(self + 0x10) * 0x2BE;
    return size;
}

extern "C" long fn_801E40C4(void*) {
    return 2;
}

extern "C" void* __ct__16SLib_codec_pcm_SFP9SLib_wave(void* self, void* w) {
    __ct__10SLib_codecFP9SLib_wave(self, w);
    *(void**)self = (void*)__vt__16SLib_codec_pcm_S;
    return self;
}

extern "C" void* __dt__16SLib_codec_pcm_SFv(void* self, short del) {
    if (self != 0) {
        __dt__10SLib_codecFv(self, 0);
        if (del > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

unsigned long SLib_codec_pcm_S::uGetSampleCount() {
    SLib_wave_* w = ((SLib_codec_*)this)->wave;
    return w->size / (w->ch * 2);
}

unsigned long SLib_codec_pcm_S::u_GetDataBufferSize() {
    return ((SLib_codec_*)this)->wave->size;
}

// Reads one block of the wave into buf (decoded through the codec), with byte swap and cache flush.
// NONMATCHING: 96.9% the n > 0 test is emitted as cmpwi/beq at the top (target: cmplwi/ble after the ctr setup)
extern "C" unsigned long fn_801E4188(SLib_codec_* self, unsigned long off, char* buf, unsigned long size, long flag) {
    unsigned long n = off;
    if (VIGetDimmingCount() != 0) {
        if (flag != 0 || self->wave->ch == 1) {
            n = fn_801D2788(self->wave, buf, off + self->wave->base, size);
        } else {
            unsigned long* tbl = fn_802CC540(0);
            unsigned long k;
            char* heap = lbl_804A807C;
            if (tbl != 0) {
                k = *(unsigned long*)((char*)tbl + *(unsigned long*)(heap + 0x388) * 4);
            } else {
                k = 0;
            }
            void* owner = *(void**)(heap + k * 0x2c + 0x3c);
            char* tmp = (char*)fn_800400DC(lbl_804A807C, size, owner);
            n = fn_801D2788(self->wave, tmp, off + self->wave->base, size);
            if (n != 0) {
                unsigned short i;
                for (i = 0; i < self->wave->ch; i++) {
                    unsigned long per = size / self->wave->ch;
                    SLib_pcmDemuxChannel((short*)(buf + per), (short*)tmp, per, i, self->wave->ch);
                }
            }
            fn_800403C4(lbl_804A807C, tmp);
        }
        char* p = buf;
        unsigned long cnt = (n + 1) >> 1;
        if (n > 0) {
            for (; cnt != 0; cnt--) {
                char t = p[0];
                p[0] = p[1];
                p[1] = t;
                p += 2;
            }
        }
        DCFlushRange(buf, n);
        if (flag == 0) {
            self->wave->flags &= ~2UL;
        }
    } else {
        memset(buf, 0, size);
        n = size;
    }
    return n;
}

extern "C" long fn_801E4328(void*) {
    return 12;
}

extern "C" long fn_801E4330(void*) {
    return 2;
}

extern "C" char* fn_801E4338(char* self) {
    fn_801BD6A4(self);
    *(void**)self = (void*)lbl_8044FF78;
    return self;
}

// AXFX alloc hook: 32-byte aligned block owned by the table entry chosen by the mode word.
extern "C" void* fn_801E4374(unsigned long size) {
    unsigned long n = (size + 0x1F) & ~0x1FUL;
    unsigned long* tbl = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long k;
    if (tbl != 0) {
        k = *(unsigned long*)((char*)tbl + *(unsigned long*)(heap + 0x388) * 4);
    } else {
        k = 0;
    }
    void* owner = *(void**)(heap + k * 0x2c + 0x3c);
    return fn_800401B0(heap, n, 0x20, owner);
}

extern "C" void fn_801E43E8(void* p) {
    fn_800403C4(lbl_804A807C, p);
}

extern "C" long fn_801E43F8(char* self) {
    if (fn_801BDC70(self) == 0) {
        return 0;
    }
    AIInit(0);
    AXInit();
    fn_8036FC00();
    SLib_instance_S::ModuleInit();
    fn_802F4460(0);
    AXFXSetHooks((void*)fn_801E4374, (void*)fn_801E43E8);
    AXRegisterCallback((void*)fn_801E463C);
    unsigned char mode = SCGetSoundMode();
    SLib_vt_disp_* d = (SLib_vt_disp_*)self;
    if (mode == 0) {
        d->SetMode(0);
    } else if (mode == 1) {
        d->SetMode(1);
    } else if (mode == 2) {
        d->SetMode(3);
    } else {
        d->SetMode(1);
    }
    *(unsigned long*)(self + 4) = 1;
    return 1;
}

extern "C" void fn_801E4508() {
    SLib::Destroy();
    fn_8036FD20();
    fn_802F2C00();
    fn_801E46E4();
}

long SLib_buffer_S::u_GetSampleSeek(unsigned long v) {
    v &= 0x7FFFFFFF;
    switch (v) {
    case 0:
        fn_802F4440(0);
        fn_8036FD40(0);
        lbl_8054E030 = (void*)&SLib_instance_S::Mono_UpdateChannel;
        return fn_801B7750(this, 0);
    case 1:
    case 2:
        fn_802F4440(0);
        fn_8036FD40(1);
        lbl_8054E030 = (void*)&SLib_instance_S::Stereo_UpdateChannel;
        return fn_801B7750(this, 1);
    case 3:
    case 4:
    case 5:
        fn_802F4440(2);
        fn_8036FD40(3);
        lbl_8054E030 = (void*)&SLib_instance_S::DPL2_UpdateChannel;
        return fn_801B7750(this, 4);
    default:
        return -1;
    }
}

extern "C" void fn_801E4608(char* self, unsigned long mode) {
    fn_801B711C(self, mode);
    SLib_instance_S::StreamingProc((class SLib_S*)self);
}

extern "C" void fn_801E463C() {
    fn_803716E0();
}

extern "C" void fn_801E4640(char* self) {
    fn_801E46E0(self);
    *(unsigned long*)(self + 0x9FC) = 0;
}

extern "C" long fn_801E4674(char* self) {
    return *(long*)(self + 0x9A8);
}
