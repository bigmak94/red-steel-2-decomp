// SLib codec / channel helpers of packet D0323: engine 0x801E291C-0x801E3CE0 (sound library: stream
// set-up, codec factory, ngcadpcm codec, channel record fill).
// Layouts: SLib_codec: +0 vptr, +4 wave, +8 flags (bit 0x20000000 = voices active, bit 1 = lock, bit 2 =
// stream), +0x10 channel count (u32), +0x14 channel records (stride 0x28), +0x2C lock object.
// SLib_codec_ngcadpcm_S: codec at +0x230 holds a voice record array (stride 0x58, +0x2E u16 flag,
// +0x50/+0x54 status words). SLib_wave: +0x42 channels (u16), +0x58 data size, +0x5C data base, +0x60 flags,
// +0x68 mux parameter.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // engine heap
extern char lbl_8044FF08[];                      // vtable of the codec_pcm-family object (0x38 bytes)
extern char __vt__21SLib_codec_ngcadpcm_S[];     // vtable of SLib_codec_ngcadpcm_S (0x38 bytes)

template <class T> inline T& FLD(void* p, long o) { return *(T*)((char*)p + o); }

extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void* fn_80076B78(unsigned long);
extern "C" void fn_80024D18(void*);
extern "C" void fn_80024D1C(void*);
extern "C" void fn_80024D20(void*);
extern "C" void fn_80024D24(void*);
extern "C" void fn_801D24D0(void*);
extern "C" void fn_801E3E2C(void*);
extern "C" long fn_801E3CE0(void*, void*, unsigned long);
extern "C" unsigned long fn_801E0540(void*);
extern "C" void fn_801E2488(void*, unsigned long);
extern "C" void fn_801E7258(void*, long);
extern "C" void fn_801F97F8();
extern "C" unsigned long long fn_801F9998(void*, long);
extern "C" unsigned long fn_801F9934(void*, void*, unsigned long, unsigned long, void*);
extern "C" unsigned long fn_801D2788(void*, void*, unsigned long, unsigned long);
extern "C" void fn_801E3EB4();
extern "C" void fn_801E3FB8();
extern "C" void fn_801E4088();
extern "C" void fn_801E4090();
extern "C" unsigned long fn_801BCE94(void*, void*, unsigned long, unsigned long);
extern "C" unsigned long VIGetDimmingCount();
extern "C" void DCFlushRange(void*, unsigned long);
extern "C" void* pGetTempBuffer__10SLib_codecFv();
extern "C" void AXSetVoiceState(void*, long);
extern "C" void SLib_Ax_AssignVoice__FPQ215SLib_instance_S11tt_Resource(void*);
extern "C" void SLib_Ax_ReleaseVoice__FPQ215SLib_instance_S11tt_Resource(void*);
extern "C" void GetParametersFromHW__15SLib_instance_SFPQ215SLib_instance_S11tt_Resource(void*);
extern "C" void SendParametersToHW__15SLib_instance_SFPQ215SLib_instance_S11tt_Resource(void*);
extern "C" void QueueSet__13SLib_instanceFUlUlPQ213SLib_instance12tt_QueueItem(void*, unsigned long, unsigned long, void*);
extern "C" void b_CreateStream__13SLib_buffer_SFP4SLibPC9SLib_file(void*, void*, void*);
extern "C" void __ct__10SLib_codecFP9SLib_wave(void*, void*);
extern "C" void* __dt__10SLib_codecFv(void*, short);
extern "C" void SetMode__10SLib_codecFUlUl(void*, unsigned long, unsigned long);
extern "C" void* __ct__16SLib_codec_pcm_SFP9SLib_wave(void*, void*);
extern "C" void* __ct__21SLib_codec_ngcadpcm_SFP9SLib_wave(void*, void*);
extern "C" void SLib_DemuxChannel__FPUcPUcUlUlUlUl(unsigned char*, unsigned char*, unsigned long, unsigned long, unsigned long, unsigned long);
extern "C" void SLib_Mux__FPUcUlPUcUlUlUl(unsigned char*, unsigned long, unsigned char*, unsigned long, unsigned long, unsigned long);

extern "C" unsigned long fn_802A61DC(float);
extern "C" void* fn_80040290(void*, unsigned long);
extern "C" void fn_80040488(void*, void*);
extern "C" void* fn_801D2068(unsigned long);
extern "C" void AXSetVoiceAdpcmLoop(void*, void*);
extern "C" void AddCluster__19SLib_buffer_historyFUlUlPC9SLib_file(void*, unsigned long, unsigned long, void*);
extern "C" void Reset__19SLib_buffer_historyFv(void*, unsigned long);
extern "C" void* fn_801E36DC(void* self, void* wave);
extern "C" long fn_801E39FC(void* self);
extern "C" unsigned long fn_801E3C48(void* self);
extern "C" void fn_801E3C98(void* self, unsigned long arg);

struct SLib_wave_ {
    char p0[0x42];
    unsigned short ch;          // 0x42
    char p44[0x58 - 0x44];
    unsigned long size;         // 0x58
    unsigned long base;         // 0x5C
    unsigned long flags;        // 0x60
    char p64[0x68 - 0x64];
    unsigned long mux;          // 0x68
};

// 0x801E3148: queue a set-up request; creates the stream first when the codec record is empty.
extern "C" void fn_801E3148(void* self, unsigned long a, unsigned long b, void* c) {
    if (FLD<void*>(self, 0x210) == 0) {
        b_CreateStream__13SLib_buffer_SFP4SLibPC9SLib_file(self, FLD<void*>(self, 4), FLD<void*>(self, 0xC));
    }
    QueueSet__13SLib_instanceFUlUlPQ213SLib_instance12tt_QueueItem(self, a, b, c);
}

// vtable view for fn_801E31A8: slot 0x14 is index 3 (slot of index i is at 8 + 4*i)
struct SLibVtInit_ { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(unsigned long a); };

// 0x801E31A8: switch the voices of a codec on (arg != 0) or off, bit 0x20000000 of flags = active.
// NONMATCHING: 89.5% logic checked against the asm; field reloads around the on/off loops and register use differ
extern "C" void fn_801E31A8(void* self, long on) {
    if (on != 0) {
        if ((FLD<unsigned long>(self, 8) & 0x20000000) != 0) {
            return;
        }
    } else {
        if ((FLD<unsigned long>(self, 8) & 0x20000000) == 0) {
            return;
        }
    }
    if (on != 0) {
        char* arr = FLD<char*>(self, 0x230);
        if (FLD<void*>(arr, 0) != 0) {
            FLD<unsigned long>(arr, 0x50) = FLD<unsigned short>(FLD<void*>(arr, 0), 0x38);
        } else {
            FLD<unsigned long>(arr, 0x50) = 0;
        }
        unsigned long i = 0;
        long off = 0;
        for (; i < FLD<unsigned short>(self, 0x1E0); i++, off += 0x58) {
            void* voice = FLD<void*>(FLD<char*>(self, 0x230), off);
            if (voice != 0) {
                AXSetVoiceState(voice, 0);
                GetParametersFromHW__15SLib_instance_SFPQ215SLib_instance_S11tt_Resource(FLD<char*>(self, 0x230) + off);
            }
        }
        FLD<unsigned long>(FLD<char*>(self, 0x230), 0x54) = 0;
        if (FLD<void*>(FLD<char*>(self, 0x230), 0) != 0) {
            FLD<unsigned long>(FLD<char*>(self, 0x230), 0x54) = fn_801E0540(FLD<void*>(FLD<char*>(self, 0x230), 0));
        }
        i = 0;
        off = 0;
        for (; i < FLD<unsigned short>(self, 0x1E0); i++, off += 0x58) {
            SLib_Ax_ReleaseVoice__FPQ215SLib_instance_S11tt_Resource(FLD<char*>(self, 0x230) + off);
        }
        FLD<unsigned long>(self, 8) = FLD<unsigned long>(self, 8) | 0x20000000;
        return;
    }
    FLD<unsigned long>(self, 8) = FLD<unsigned long>(self, 8) & ~0x20000000;
    fn_801E2488(self, FLD<unsigned long>(FLD<char*>(self, 0x230), 0x54));
    unsigned short any = FLD<unsigned long>(self, 0x10) != 0;
    unsigned long i = 0;
    long off = 0;
    for (; i < FLD<unsigned short>(self, 0x1E0); i++, off += 0x58) {
        FLD<unsigned short>(FLD<char*>(self, 0x230), off + 0x2E) = any;
        SLib_Ax_AssignVoice__FPQ215SLib_instance_S11tt_Resource(FLD<char*>(self, 0x230) + off);
        if (FLD<void*>(FLD<char*>(self, 0x230), off) == 0) {
            fn_801E7258(self, 2);
            return;
        }
        SendParametersToHW__15SLib_instance_SFPQ215SLib_instance_S11tt_Resource(FLD<char*>(self, 0x230) + off);
    }
    if (FLD<unsigned long>(FLD<char*>(self, 0x230), 0x50) == 1) {
        ((SLibVtInit_*)self)->s3(FLD<unsigned long>(self, 0x10));
    }
}

// 0x801E3388: empty leaf (returns nothing).
extern "C" void fn_801E3388() {
}

// 0x801E338C: returns 0.
extern "C" long fn_801E338C() {
    return 0;
}

// 0x801E3394: codec factory. type 1 = codec_pcm, 0x3156 = ADPCM variant (0x48 bytes), 0x5050 = ngcadpcm.
extern "C" void* fn_801E3394(long type, void* wave) {
    void* r;
    switch (type) {
    case 1:
        r = fn_80076B78(0xc);
        if (r != 0) {
            r = __ct__16SLib_codec_pcm_SFP9SLib_wave(r, wave);
        }
        break;
    case 0x3156:
        r = fn_80076B78(0x48);
        if (r != 0) {
            r = fn_801E36DC(r, wave);
        }
        break;
    case 0x5050:
        r = fn_80076B78(0xc);
        if (r != 0) {
            r = __ct__21SLib_codec_ngcadpcm_SFP9SLib_wave(r, wave);
        }
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

// 0x801E3430: SLib_codec_ngcadpcm_S::SLib_codec_ngcadpcm_S(SLib_wave*)
extern "C" void* __ct__21SLib_codec_ngcadpcm_SFP9SLib_wave(void* self, void* wave) {
    __ct__10SLib_codecFP9SLib_wave(self, wave);
    *(void**)self = __vt__21SLib_codec_ngcadpcm_S;
    return self;
}

// 0x801E346C: SLib_codec_ngcadpcm_S::~SLib_codec_ngcadpcm_S()
extern "C" void* __dt__21SLib_codec_ngcadpcm_SFv(void* self, short flags) {
    if (self != 0) {
        __dt__10SLib_codecFv(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// 0x801E34C8: SLib_codec_ngcadpcm_S::SetMode(unsigned long, unsigned long)
extern "C" void SetMode__21SLib_codec_ngcadpcm_SFUlUl(void* self, unsigned long mode, unsigned long b) {
    SetMode__10SLib_codecFUlUl(self, mode, b);
    if (mode & 2) {
        fn_801D24D0(FLD<void*>(self, 4));
    }
}

// 0x801E350C: SLib_codec_ngcadpcm_S::uGetSampleCount()
extern "C" unsigned long uGetSampleCount__21SLib_codec_ngcadpcm_SFv(void* self) {
    SLib_wave_* w = FLD<SLib_wave_*>(self, 4);
    return ((w->size / w->ch) >> 3) * 14;
}

// 0x801E3528: SLib_codec_ngcadpcm_S::u_GetDataBufferSize()
extern "C" unsigned long u_GetDataBufferSize__21SLib_codec_ngcadpcm_SFv(void* self) {
    SLib_wave_* w = FLD<SLib_wave_*>(self, 4);
    return w->size;
}

// 0x801E3534: SLib_codec_ngcadpcm_S::uDecode(unsigned long offset, unsigned char* dst, unsigned long count, unsigned long flag)
// NONMATCHING: 93.9% logic verified against the asm; register assignment of the parameters differs
extern "C" unsigned long uDecode__21SLib_codec_ngcadpcm_SFUlPUcUlUl(void* self, unsigned long offset, unsigned char* dst, unsigned long count, unsigned long flag) {
    unsigned long done = 0;
    unsigned long n = count;
    if (VIGetDimmingCount() != 0) {
        SLib_wave_* w = FLD<SLib_wave_*>(self, 4);
        unsigned short ch = w->ch;
        unsigned long total = w->size;
        unsigned long stride = count / ch;
        if (offset < total) {
            if (offset + count >= total) {
                n = total - offset;
            }
            if (n != 0) {
                unsigned long blk = ch * 8;
                unsigned char* src = (unsigned char*)w->base + (offset / blk) * blk;
                if (flag != 0) {
                    done = fn_801BCE94(self, dst, (unsigned long)src, n);
                } else {
                    unsigned char* tmp = (unsigned char*)pGetTempBuffer__10SLib_codecFv();
                    unsigned long o = 0;
                    while (n > done) {
                        unsigned long got = fn_801BCE94(self, tmp, (unsigned long)src, blk);
                        src += got;
                        done += got;
                        unsigned char* d = dst + o;
                        unsigned char* s = tmp;
                        unsigned long c = 0;
                        do {
                            *(unsigned long*)d = *(unsigned long*)s;
                            *(unsigned long*)(d + 4) = *(unsigned long*)(s + 4);
                            d += stride;
                            s += 8;
                            c++;
                        } while (c < ch);
                        o += 8;
                    }
                    SLib_wave_* w2 = FLD<SLib_wave_*>(self, 4);
                    w2->flags = w2->flags & 0xFFFFFFFD;
                }
            }
        }
    } else {
        memset(dst, 0, count);
        done = count;
    }
    DCFlushRange(dst, n);
    return done;
}

// 0x801E3684: SLib_codec_ngcadpcm_S::DemuxChannel(unsigned char*, unsigned char*, unsigned long, unsigned long)
extern "C" void DemuxChannel__21SLib_codec_ngcadpcm_SFPUcPUcUlUl(void* self, unsigned char* dst, unsigned char* src, unsigned long a, unsigned long b) {
    SLib_wave_* w = FLD<SLib_wave_*>(self, 4);
    SLib_DemuxChannel__FPUcPUcUlUlUlUl(dst, src, a, b, w->ch, 8);
}

// 0x801E36A8: SLib_codec_ngcadpcm_S::Mux(unsigned char*, unsigned long, unsigned char*)
extern "C" void Mux__21SLib_codec_ngcadpcm_SFPUcUlPUc(void* self, unsigned char* dst, unsigned long n, unsigned char* src) {
    SLib_wave_* w = FLD<SLib_wave_*>(self, 4);
    SLib_Mux__FPUcUlPUcUlUlUl(dst, n, src, w->mux, w->ch, 8);
}

// 0x801E36CC: returns 12.
extern "C" long fn_801E36CC() {
    return 12;
}

// 0x801E36D4: returns 28.
extern "C" long fn_801E36D4() {
    return 28;
}

// 0x801E36DC: constructor of the 0x48-byte codec (channel records allocated from the engine heap).
extern "C" void* fn_801E36DC(void* self, void* wave) {
    __ct__10SLib_codecFP9SLib_wave(self, wave);
    FLD<void*>(self, 0) = lbl_8044FF08;
    FLD<unsigned long>(self, 0x10) = FLD<unsigned short>(wave, 0x42);
    FLD<void*>(self, 0x14) = fn_8001CBD8(lbl_804A807C, FLD<unsigned long>(self, 0x10) * 0x28);
    memset(FLD<void*>(self, 0x14), 0, FLD<unsigned long>(self, 0x10) * 0x28);
    fn_801E39FC(self);
    return self;
}

// 0x801E3750: destructor of the lock-based codec; frees channel records and the object when flagged.
extern "C" void* fn_801E3750(void* self, short flags) {
    if (self != 0) {
        FLD<void*>(self, 0) = lbl_8044FF08;
        fn_801E3E2C(self);
        if ((FLD<unsigned long>(self, 8) & 1) != 0) {
            fn_80024D1C((char*)self + 0x2C);
        }
        if (FLD<void*>(self, 0x14) != 0) {
            fn_800403C4(lbl_804A807C, FLD<void*>(self, 0x14));
        }
        FLD<void*>(self, 0x14) = 0;
        __dt__10SLib_codecFv(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// 0x801E37F8: set the codec mode and the lock / stream bits.
extern "C" void fn_801E37F8(void* self, unsigned long mode, unsigned long b) {
    SetMode__10SLib_codecFUlUl(self, mode, b);
    if ((mode & 1) != 0) {
        fn_80024D18((char*)self + 0x2C);
    }
    if ((mode & 2) != 0) {
        fn_801D24D0(FLD<void*>(self, 4));
    }
}

// 0x801E3850: returns the channel count of the codec under the lock.
extern "C" unsigned long fn_801E3850(void* self) {
    if ((FLD<unsigned long>(self, 8) & 1) != 0) {
        fn_80024D20((char*)self + 0x2C);
    }
    unsigned long r31 = fn_801E3C48(self);
    if ((FLD<unsigned long>(self, 8) & 1) != 0) {
        fn_80024D24((char*)self + 0x2C);
    }
    return r31;
}

// 0x801E38B8: returns ch * (channel count * 2) under the lock.
extern "C" unsigned long fn_801E38B8(void* self) {
    if ((FLD<unsigned long>(self, 8) & 1) != 0) {
        fn_80024D20((char*)self + 0x2C);
    }
    unsigned long r31 = FLD<SLib_wave_*>(self, 4)->ch * (fn_801E3C48(self) * 2);
    if ((FLD<unsigned long>(self, 8) & 1) != 0) {
        fn_80024D24((char*)self + 0x2C);
    }
    return r31;
}

// 0x801E392C: fill the channel records and run the decoder; zero output when the dimming count is set.
// NONMATCHING: 97.0% constant/temp ordering in the size computation differs
extern "C" long fn_801E392C(void* self, unsigned long arg1, void* arg2, unsigned long arg3) {
    unsigned long var = arg3;
    if (arg2 == 0 || arg3 == 0) {
        return 0;
    }
    if (VIGetDimmingCount() != 0) {
        if ((FLD<unsigned long>(self, 8) & 1) != 0) {
            fn_80024D20((char*)self + 0x2C);
        }
        fn_801E3C98(self, (arg1 >> 1) / FLD<SLib_wave_*>(self, 4)->ch);
        var = fn_801E3CE0(self, arg2, var);
        if ((FLD<unsigned long>(self, 8) & 1) != 0) {
            fn_80024D24((char*)self + 0x2C);
        }
    } else {
        memset(arg2, 0, var);
    }
    return var;
}

struct FnTab_ { void* f[4]; };

// 0x801E39FC: reads the channel table of a stream (byte-swapped words) and allocates the 0x2BE-byte
// channel buffers; on failure frees what was made and returns 0.
// NONMATCHING: 83.0% logic verified; register allocation, frame size (0x70 vs 0x60) and scheduling differ
extern "C" long fn_801E39FC(void* self) {
    void* wave = FLD<void*>(self, 4);
    FnTab_ src;
    src.f[0] = (void*)fn_801E3EB4;
    src.f[1] = (void*)fn_801E3FB8;
    src.f[2] = (void*)fn_801E4090;
    src.f[3] = (void*)fn_801E4088;
    unsigned long base = FLD<unsigned long>(wave, 0x5C);
    unsigned long r = fn_801D2788(wave, (char*)self + 0xC, base, 4);
    {
        unsigned long t = FLD<unsigned long>(self, 0xC);
        FLD<unsigned long>(self, 0xC) = __lwbrx(&t, 0);
    }
    if (r != 4) {
        return 0;
    }
    unsigned long pos = base + r;
    unsigned long tab = FLD<unsigned long>(FLD<void*>(self, 4), 0x5C) + 4 + FLD<unsigned long>(self, 0x10) * 4;
    unsigned long i = 0;
    long off = 0;
    long ok;
    while (i < FLD<unsigned long>(self, 0x10)) {
        FLD<void*>(FLD<char*>(self, 0x14) + off, 0x24) = self;
        unsigned long n = fn_801D2788(FLD<void*>(self, 4), FLD<char*>(self, 0x14) + off + 4, pos, 4);
        {
            unsigned long t = FLD<unsigned long>(FLD<char*>(self, 0x14) + off, 4);
            FLD<unsigned long>(FLD<char*>(self, 0x14) + off, 4) = __lwbrx(&t, 0);
        }
        if (n != 4) {
            ok = 0;
            break;
        }
        pos += n;
        FLD<unsigned long>(FLD<char*>(self, 0x14) + off, 0) = tab + FLD<unsigned long>(self, 0xC) * i;
        FLD<void*>(FLD<char*>(self, 0x14) + off, 8) = fn_8001CBD8(lbl_804A807C, 0x2BE);
        memset(FLD<void*>(FLD<char*>(self, 0x14) + off, 8), 0, 0x2BE);
        FnTab_ tbl = src;
        if (fn_801F9934(FLD<char*>(self, 0x14) + off, FLD<void*>(FLD<char*>(self, 0x14) + off, 8), 0, 0, &tbl) != 0) {
            ok = 0;
            fn_800403C4(lbl_804A807C, FLD<void*>(FLD<char*>(self, 0x14) + off, 8));
            FLD<void*>(FLD<char*>(self, 0x14) + off, 8) = 0;
            break;
        }
        i++;
        off += 0x28;
        ok = 1;
    }
    if (ok == 0) {
        unsigned long k = i;
        long o = (long)(k * 0x28);
        do {
            char* rec = FLD<char*>(self, 0x14) + o;
            if (FLD<void*>(rec, 8) != 0) {
                fn_801F97F8();
                fn_800403C4(lbl_804A807C, FLD<void*>(rec, 8));
            }
            FLD<void*>(rec, 8) = 0;
            o -= 0x28;
        } while (k-- != 0);
    }
    return ok != 0;
}

// 0x801E3C48: returns the first word of the channel's 64-bit state, or 0.
extern "C" unsigned long fn_801E3C48(void* self) {
    void* p = FLD<void*>(self, 0x14);
    if (p == 0 || FLD<void*>(p, 8) == 0) {
        return 0;
    }
    union { unsigned long long v; unsigned long w[2]; } u;
    u.v = fn_801F9998(FLD<void*>(p, 8), -1);
    return u.w[1];
}

// 0x801E3C98: set the 0x28-byte channel records (arg, state 0, dirty 1).
// NONMATCHING: 85.2% record fill loop: logic verified; register allocation of offset/counter/state differs
extern "C" void fn_801E3C98(void* self, unsigned long arg) {
    long off = 0;
    unsigned long i = 0;
    unsigned long state = 0;
    while (i < FLD<unsigned long>(self, 0x10)) {
        char* rec = FLD<char*>(self, 0x14) + off;
        i++;
        FLD<unsigned long>(rec, 0x14) = arg;
        FLD<unsigned long>(rec, 0x10) = state;
        FLD<unsigned long>(FLD<char*>(self, 0x14) + off, 0x18) = 1;
        off += 0x28;
    }
}

// 0x801E291C: stream refill. Works out the write position from the play cursor, zero-fills or decodes
// the next block of every channel into a temp buffer, demuxes it into the ring buffer and advances it.
// Vtable slots used on the codec: +0xA4 = ring length (1 or 2 args), +0xA8 = block size, +0x24 (on the
// stream object at +8 of the cluster file) = read callback.
struct AdpcmLoop_ { short pred; short yn1; short yn2; };

// vtable views of the codec: the vtable slot of virtual index i is at 8 + 4*i (0xA4 = index 39, 0xA8 = 40, 0x24 = 7)
struct SLibVtRing_ { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual unsigned long s39(); virtual unsigned long s40(); };
struct SLibVtRingArg_ { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual unsigned long s39(unsigned long a); };
struct SLibVtRead_ { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(void* a, unsigned long b, void* c); };

static inline unsigned long VRing(void* o) { return ((SLibVtRing_*)o)->s39(); }
static inline unsigned long VBlk(void* o) { return ((SLibVtRing_*)o)->s40(); }
static inline unsigned long VRingAt(void* o, unsigned long a) { return ((SLibVtRingArg_*)o)->s39(a); }

// NONMATCHING: 83.2% logic checked block by block against the asm; register allocation (self kept in r31, not r23) and float op order differ
extern "C" void fn_801E291C(void* self) {
    if (FLD<void*>(self, 0x210) == 0 || FLD<unsigned long>(FLD<void*>(self, 0x234), 0) == 0) {
        return;
    }
    unsigned long v17;
    unsigned long t0 = FLD<unsigned long>(FLD<void*>(self, 0x230), 0);
    if (t0 != 0) {
        v17 = fn_801E0540((void*)t0);
    } else {
        if ((FLD<unsigned long>(self, 8) & 0x20000000) == 0) {
            return;
        }
        v17 = FLD<unsigned long>(FLD<void*>(self, 0x230), 0x54);
    }
    unsigned long o8 = FLD<unsigned long>(FLD<void*>(self, 0x234), 8);
    float f1;
    if (o8 <= v17) {
        f1 = (float)v17 - (float)o8;
    } else {
        float ring = (float)VRing(self);
        f1 = (float)v17 + (ring - (float)o8);
    }
    unsigned long pos = fn_802A61DC(f1);
    if (pos < VBlk(self)) {
        return;
    }
    unsigned long var31 = VBlk(self);
    void* o = FLD<void*>(self, 0x234);
    unsigned long idx19 = (FLD<unsigned long>(o, 8) / VBlk(self)) * 8;
    Reset__19SLib_buffer_historyFv((char*)FLD<void*>(self, 0x234) + 0x20 + idx19, FLD<unsigned long>(o, 8));
    o = FLD<void*>(self, 0x234);
    unsigned long var30, var29, var28, var27;
    if ((unsigned long)(FLD<unsigned long>(o, 8) + var31) > VRing(self)) {
        unsigned long p1c = FLD<unsigned long>(o, 0x1C);
        var30 = p1c + FLD<unsigned long>(o, 8);
        var29 = p1c;
        var28 = (VRingAt(self, p1c) - FLD<unsigned long>(o, 8)) & 0xFFFFFFF8;
        var27 = (var31 - var28) & 0xFFFFFFF8;
        var31 = var28 + var27;
    } else {
        var28 = var31;
        var29 = 0;
        var27 = 0;
        var30 = FLD<unsigned long>(o, 0x1C) + FLD<unsigned long>(o, 8);
    }
    if (FLD<unsigned long>(o, 0x10) != 0) {
        for (unsigned long i = 0; i < FLD<unsigned short>(self, 0x1E0); i++) {
            memset((void*)var30, 0, var28);
            if (var27 != 0) {
                memset((void*)var29, 0, var27);
            }
            var30 += VRing(self);
            var29 += VRing(self);
        }
        if (FLD<unsigned short>(FLD<void*>(self, 0x230), 0x2C) == 0) {
            unsigned long i = 0;
            long rec = 0;
            for (; i < FLD<unsigned short>(self, 0x1E0); i++, rec += 0x58) {
                char* r = (char*)FLD<void*>(self, 0x230) + rec;
                AdpcmLoop_ L;
                L.pred = (short)*(unsigned char*)(0x80000000UL + ((FLD<unsigned long>(r, 0x30) - 2) >> 1));
                L.yn1 = 0;
                L.yn2 = 0;
                if (FLD<void*>(r, 0) != 0) {
                    AXSetVoiceAdpcmLoop(FLD<void*>(r, 0), &L);
                }
            }
        }
        AddCluster__19SLib_buffer_historyFUlUlPC9SLib_file(FLD<char*>(FLD<void*>(self, 0x234), 0x20) + idx19, 0, 0, 0);
        o = FLD<void*>(self, 0x234);
        FLD<unsigned long>(o, 8) = (FLD<unsigned long>(o, 8) + var31) % VRing(self);
        return;
    }
    void* tmp = fn_80040290(lbl_804A807C, var31 * FLD<unsigned short>(self, 0x1E0));
    memset(tmp, 0, var31 * FLD<unsigned short>(self, 0x1E0));
    unsigned long var26 = 0;
    unsigned long var24 = 0;
loop_52:
    if (FLD<unsigned long>(self, 0x218) < FLD<unsigned long>(self, FLD<unsigned long>(self, 0x20C) * 4 + 0x204)) {
        char* slot = (char*)FLD<void*>(self, FLD<unsigned long>(self, 0x20C) * 4 + 0x1FC);
        char* entry = slot + FLD<unsigned long>(self, 0x218) * 8;
        if (FLD<void*>(entry, 0) != 0) {
            unsigned long temp5 = FLD<unsigned long>(entry, 4) / FLD<unsigned short>(self, 0x1E0);
            if (FLD<unsigned long>(self, 0x21C) < temp5) {
                unsigned long v21 = var31 - var26;
                unsigned long t03 = temp5 - FLD<unsigned long>(self, 0x21C);
                void* f = FLD<void*>(entry, 0);
                if (t03 < v21) {
                    v21 = t03;
                }
                if ((FLD<unsigned long>(FLD<void*>(f, 8), 0x60) & 2) != 0) {
                    memcpy((char*)tmp + var26 * FLD<unsigned short>(self, 0x1E0),
                           (char*)fn_801D2068(0) + FLD<unsigned long>(self, 0x21C) * FLD<unsigned short>(self, 0x1E0),
                           v21 * FLD<unsigned short>(self, 0x1E0));
                } else {
                    void* o3c = FLD<void*>(FLD<void*>(f, 8), 0x3C);
                    ((SLibVtRead_*)o3c)->s7((char*)tmp + var26 * FLD<unsigned short>(self, 0x1E0),
                        v21 * FLD<unsigned short>(self, 0x1E0), (char*)fn_801D2068(0) + FLD<unsigned long>(self, 0x21C));
                }
                AddCluster__19SLib_buffer_historyFUlUlPC9SLib_file(FLD<char*>(FLD<void*>(self, 0x234), 0x20) + idx19,
                    var26, FLD<unsigned long>(self, 0x21C) >> 1, f);
                var26 += v21;
                FLD<unsigned long>(self, 0x21C) = FLD<unsigned long>(self, 0x21C) + v21;
            }
        } else if (FLD<unsigned long>(entry, 4) != 0) {
            unsigned long var3 = FLD<unsigned long>(entry, 4) / FLD<unsigned short>(self, 0x1E0);
            if (FLD<unsigned short>(FLD<void*>(FLD<void*>(self, 0xC), 8), 0x40) == 0x5050) {
                var3 = ((var3 >> 1) * 8) / 14;
            }
            unsigned long t3 = var3 & 0xFFFFFFF8;
            if (FLD<unsigned long>(self, 0x21C) < t3) {
                unsigned long v18 = var31 - var26;
                unsigned long t0b = t3 - FLD<unsigned long>(self, 0x21C);
                if (t0b < v18) {
                    v18 = t0b;
                }
                FLD<unsigned long>(self, 0x21C) = FLD<unsigned long>(self, 0x21C) + v18;
                AddCluster__19SLib_buffer_historyFUlUlPC9SLib_file(FLD<char*>(FLD<void*>(self, 0x234), 0x20) + idx19, var26, 0, 0);
                var26 += v18;
            }
        } else {
            unsigned long v21b;
            if ((FLD<unsigned long>(self, 8) & 0x20000000) != 0) {
                v21b = FLD<unsigned long>(FLD<void*>(self, 0x230), 0x54);
            } else {
                v21b = fn_801E0540(FLD<void*>(FLD<void*>(self, 0x230), 0));
            }
            void* o2 = FLD<void*>(self, 0x234);
            FLD<unsigned long>(o2, 0x10) = var26 + FLD<unsigned long>(o2, 8);
            float v0;
            if (v21b < FLD<unsigned long>(o2, 0x10)) {
                v0 = (float)FLD<unsigned long>(o2, 0x10) - (float)v21b;
            } else {
                v0 = (float)VRing(self) - ((float)v21b - (float)FLD<unsigned long>(o2, 0x10));
            }
            FLD<long>(o2, 0x14) = (long)v0;
            FLD<unsigned long>(FLD<void*>(self, 0x234), 0x10) = v21b | 0x80000000;
            AddCluster__19SLib_buffer_historyFUlUlPC9SLib_file(FLD<char*>(FLD<void*>(self, 0x234), 0x20) + idx19, var26, 0, 0);
            var26 = var31;
        }
        if (var26 < var31) {
            FLD<unsigned long>(self, 0x218) = FLD<unsigned long>(self, 0x218) + 1;
            FLD<unsigned long>(self, 0x21C) = 0;
            goto loop_52;
        }
    }
    if (var26 < var31) {
        var24 += 1;
        FLD<unsigned long>(self, 0x218) = 0;
        FLD<long>(self, 0x20C) = 1 - FLD<long>(self, 0x20C);
        if (var24 < 2) {
            goto loop_52;
        }
    }
    for (unsigned long i = 0; i < FLD<unsigned short>(self, 0x1E0); i++) {
        if (var28 != 0) {
            unsigned long w = (FLD<unsigned short>(FLD<void*>(FLD<void*>(self, 0xC), 8), 0x40) == 0x5050) ? 8 : 2;
            SLib_DemuxChannel__FPUcPUcUlUlUlUl((unsigned char*)var30, (unsigned char*)tmp, var28, i, FLD<unsigned short>(self, 0x1E0), w);
            DCFlushRange((void*)var30, var28);
            if (var27 != 0) {
                unsigned long w2 = (FLD<unsigned short>(FLD<void*>(FLD<void*>(self, 0xC), 8), 0x40) == 0x5050) ? 8 : 2;
                SLib_DemuxChannel__FPUcPUcUlUlUlUl((unsigned char*)var29, (unsigned char*)tmp + var28 * FLD<unsigned short>(self, 0x1E0), var27, i, FLD<unsigned short>(self, 0x1E0), w2);
                DCFlushRange((void*)var29, var27);
            }
        }
        var30 += VRing(self);
        var29 += VRing(self);
    }
    fn_80040488(lbl_804A807C, tmp);
    if (FLD<unsigned short>(FLD<void*>(self, 0x230), 0x2C) == 0) {
        unsigned long i = 0;
        long rec = 0;
        for (; i < FLD<unsigned short>(self, 0x1E0); i++, rec += 0x58) {
            char* r = (char*)FLD<void*>(self, 0x230) + rec;
            AdpcmLoop_ L;
            L.pred = (short)*(unsigned char*)(0x80000000UL + ((FLD<unsigned long>(r, 0x30) - 2) >> 1));
            L.yn1 = 0;
            L.yn2 = 0;
            if (FLD<void*>(r, 0) != 0) {
                AXSetVoiceAdpcmLoop(FLD<void*>(r, 0), &L);
            }
        }
    }
    o = FLD<void*>(self, 0x234);
    FLD<unsigned long>(o, 8) = (FLD<unsigned long>(o, 8) + var31) % VRing(self);
}
