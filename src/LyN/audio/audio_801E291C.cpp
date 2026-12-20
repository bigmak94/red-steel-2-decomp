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
extern "C" void fn_801F97F8(void*);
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
extern "C" char* fn_801D2068(void* wave, unsigned long* outSize);   // returns the wave data address
extern "C" void AXSetVoiceAdpcmLoop(void*, void*);
extern "C" void* fn_801E36DC(void* self, void* wave);
extern "C" long fn_801E39FC(void* self);
extern "C" unsigned long fn_801E3C48(void* self);
extern "C" void fn_801E3C98(void* self, unsigned long arg);

struct SLib_wave_ {
    char p0[0x3C];
    void* reader;               // 0x3C stream reader object (vtable slot 0x24 = read)
    unsigned short format;      // 0x40 0x5050 = GameCube DSP-ADPCM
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

// 0x58-byte voice resource record (SLib_instance_S::tt_Resource) of a stream instance
struct SLibVoiceRes_ {
    void* voice;                // 0x00 AX voice
    char p04[0x2C - 0x04];
    unsigned short loopSet;     // 0x2C
    unsigned short any;         // 0x2E
    unsigned long addr;         // 0x30
    char p34[0x50 - 0x34];
    unsigned long state;        // 0x50
    unsigned long pos;          // 0x54
};
// SLib_buffer_history (8 bytes): one per ring block, records where the block's data came from
struct SLib_file;
struct SLib_buffer_history {
    char p0[8];
    void Reset();
    void AddCluster(unsigned long, unsigned long, const SLib_file*);
};
// stream file (SLib_file view): +8 = wave
struct SLibFile_ {
    char p0[8];
    SLib_wave_* wave;           // 0x08
};
// one cluster of a stream play list: a file part, or silence (file 0, size != 0), or the end (both 0)
struct SLibCluster_ {
    SLibFile_* file;            // 0x00
    unsigned long size;         // 0x04 bytes, all channels
};
// ring buffer of a stream instance (DSP side)
struct SLibRing_ {
    unsigned long alloc;        // 0x00 != 0 once allocated
    char p04[0x08 - 0x04];
    volatile unsigned long wpos; // 0x08 write position (samples per channel)
    char p0c[0x10 - 0x0C];
    volatile unsigned long end; // 0x10 != 0: end of stream reached (bit 31 = end position set)
    long remain;                // 0x14 samples still to play after the end
    char p18[0x1C - 0x18];
    unsigned long base;         // 0x1C buffer address of channel 0
    SLib_buffer_history* hist;  // 0x20 one entry per block
};
// stream instance (SLib_instance_S / SLib_buffer_S view)
struct SLibStream_ {
    void* vt;                   // 0x00
    char p04[0x08 - 0x04];
    unsigned long flags;        // 0x08 bit 0x20000000 = voices paused
    SLibFile_* file;            // 0x0C
    unsigned long count;        // 0x10
    char p14[0x1E0 - 0x14];
    unsigned short nch;         // 0x1E0
    char p1e2[0x1FC - 0x1E2];
    SLibCluster_* lists[2];     // 0x1FC two play lists (double-buffered)
    unsigned long nclusters[2]; // 0x204
    unsigned long cur;          // 0x20C current play list
    void* stream;               // 0x210
    char p214[0x218 - 0x214];
    volatile unsigned long cluster; // 0x218 current cluster of the list
    volatile unsigned long cpos; // 0x21C position in the cluster (samples per channel)
    char p220[0x230 - 0x220];
    SLibVoiceRes_* voices;      // 0x230
    SLibRing_* ring;            // 0x234
};

// vtable view for fn_801E31A8: slot 0x14 is index 3 (slot of index i is at 8 + 4*i)
struct SLibVtInit_ { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(unsigned long a); };

// 0x801E31A8: pause (on != 0: read back HW params, release the AX voices, set flag 0x20000000) or resume
// (clear the flag, re-sync the play position, re-assign the voices and send the params) a stream instance.
extern "C" void fn_801E31A8(void* self_, long on) {
    SLibStream_* self = (SLibStream_*)self_;
    // one counter per loop, declared in this order (any, resume, pause 1, pause 2): that is what gives the target registers
    unsigned short any;
    unsigned long i_play;
    unsigned long i_get;
    unsigned long i_rel;
    if (on != 0 && (self->flags & 0x20000000) != 0) {
        return;
    }
    if (on == 0 && (self->flags & 0x20000000) == 0) {
        return;
    }
    if (on != 0) {
        SLibVoiceRes_* v = self->voices;
        if (v->voice != 0) {
            v->state = FLD<unsigned short>(v->voice, 0x38);
        } else {
            v->state = 0;
        }
        for (i_get = 0; i_get < self->nch; i_get++) {
            if (self->voices[i_get].voice != 0) {
                AXSetVoiceState(self->voices[i_get].voice, 0);
                GetParametersFromHW__15SLib_instance_SFPQ215SLib_instance_S11tt_Resource(&self->voices[i_get]);
            }
        }
        self->voices->pos = 0;
        if (self->voices->voice != 0) {
            self->voices->pos = fn_801E0540(self->voices->voice);
        }
        for (i_rel = 0; i_rel < self->nch; i_rel++) {
            SLib_Ax_ReleaseVoice__FPQ215SLib_instance_S11tt_Resource(&self->voices[i_rel]);
        }
        self->flags |= 0x20000000;
    } else {
        self->flags &= ~0x20000000;
        fn_801E2488(self, self->voices->pos);
        any = self->count != 0 ? 1 : 0;
        for (i_play = 0; i_play < self->nch; i_play++) {
            self->voices[i_play].any = any;
            SLib_Ax_AssignVoice__FPQ215SLib_instance_S11tt_Resource(&self->voices[i_play]);
            if (self->voices[i_play].voice == 0) {
                fn_801E7258(self, 2);
                return;
            }
            SendParametersToHW__15SLib_instance_SFPQ215SLib_instance_S11tt_Resource(&self->voices[i_play]);
        }
        if (self->voices->state == 1) {
            ((SLibVtInit_*)self)->s3(self->count);
        }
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
// NONMATCHING: 97.6% logic verified against the asm; registers match, only the `li` that zeroes the interleave offset is scheduled before the result copy instead of after
extern "C" unsigned long uDecode__21SLib_codec_ngcadpcm_SFUlPUcUlUl(void* self, unsigned long offset, unsigned char* dst, unsigned long count, unsigned long flag) {
    unsigned long o, blk;
    unsigned short ch;
    unsigned long stride;
    unsigned char* tmp;
    unsigned long done = 0;
    SLib_wave_* w;
    unsigned long total;
    if (VIGetDimmingCount() != 0) {
        w = FLD<SLib_wave_*>(self, 4);
        total = w->size;
        ch = w->ch;
        stride = count / ch;
        if (offset < total) {
            if (count + offset >= total) {
                count = total - offset;
            }
            if (count != 0) {
                blk = ch * 8;
                offset = w->base + (offset / blk) * (ch * 8);
                if (flag != 0) {
                    done = fn_801BCE94(self, dst, offset, count);
                } else {
                    tmp = (unsigned char*)pGetTempBuffer__10SLib_codecFv();
                    o = 0;
                    while (count > done) {
                        unsigned long got = fn_801BCE94(self, tmp, offset, blk);
                        offset += got;
                        done += got;
                        unsigned long c;
                        unsigned char* s;
                        unsigned char* d;
                        d = dst + o;
                        s = tmp;
                        c = 0;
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
    DCFlushRange(dst, count);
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
extern "C" long fn_801E392C(void* self, unsigned long arg1, void* arg2, unsigned long arg3) {
    if (arg2 == 0 || arg3 == 0) {
        return 0;
    }
    if (VIGetDimmingCount() != 0) {
        if ((FLD<unsigned long>(self, 8) & 1) != 0) {
            fn_80024D20((char*)self + 0x2C);
        }
        arg1 >>= 1;
        arg1 /= FLD<SLib_wave_*>(self, 4)->ch;
        fn_801E3C98(self, arg1);
        arg3 = fn_801E3CE0(self, arg2, arg3);
        if ((FLD<unsigned long>(self, 8) & 1) != 0) {
            fn_80024D24((char*)self + 0x2C);
        }
    } else {
        memset(arg2, 0, arg3);
    }
    return arg3;
}

struct FnTab_ { void* f[4]; };
// 0x28-byte channel record of the DSP-ADPCM stream codec
struct SLibChanRec_ {
    unsigned long data;         // 0x00 address of the channel's ADPCM header
    unsigned long size;         // 0x04 read from the stream (byte-swapped)
    void* buf;                  // 0x08 0x2BE-byte decoder state
    char p0c[0x10 - 0x0C];
    unsigned long long pos;     // 0x10
    unsigned long dirty;        // 0x18
    char p1c[0x24 - 0x1C];
    void* owner;                // 0x24
};
struct SLibCodecDsp_ {
    void* vt;                   // 0x00
    SLib_wave_* wave;           // 0x04
    unsigned long flags;        // 0x08
    unsigned long stride;       // 0x0C
    unsigned long count;        // 0x10
    SLibChanRec_* chans;        // 0x14
};
inline unsigned long SLibSwap32(unsigned long v) { return __lwbrx(&v, 0); }

// 0x801E39FC: reads the channel table of a stream (byte-swapped words) and allocates the 0x2BE-byte
// channel buffers; on failure frees what was made and returns 0.
extern "C" long fn_801E39FC(void* self_) {
    SLibCodecDsp_* self = (SLibCodecDsp_*)self_;
    unsigned long i;
    long ok;
    unsigned long pos;
    unsigned long tab;
    SLib_wave_* wave = self->wave;
    FnTab_ src;
    src.f[0] = (void*)fn_801E3EB4;
    src.f[1] = (void*)fn_801E3FB8;
    src.f[2] = (void*)fn_801E4090;
    src.f[3] = (void*)fn_801E4088;
    unsigned long base = wave->base;
    unsigned long r = fn_801D2788(wave, &self->stride, base, 4);
    self->stride = SLibSwap32(self->stride);
    if (r != 4) {
        return 0;
    }
    pos = base + r;
    i = 0;
    tab = self->wave->base;
    tab += 4;
    tab += self->count * 4;
    while (i < self->count) {
        self->chans[i].owner = self;
        unsigned long n = fn_801D2788(self->wave, &self->chans[i].size, pos, 4);
        self->chans[i].size = SLibSwap32(self->chans[i].size);
        if (n != 4) {
            ok = 0;
            break;
        }
        pos += n;
        self->chans[i].data = tab + self->stride * i;
        self->chans[i].buf = fn_8001CBD8(lbl_804A807C, 0x2BE);
        memset(self->chans[i].buf, 0, 0x2BE);
        FnTab_ tbl = src;
        if (fn_801F9934(&self->chans[i], self->chans[i].buf, 0, 0, &tbl) != 0) {
            ok = 0;
            fn_800403C4(lbl_804A807C, self->chans[i].buf);
            self->chans[i].buf = 0;
            break;
        }
        i++;
        ok = 1;
    }
    if (ok == 0) {
        do {
            if (self->chans[i].buf != 0) {
                fn_801F97F8(self->chans[i].buf);
                fn_800403C4(lbl_804A807C, self->chans[i].buf);
            }
            self->chans[i].buf = 0;
        } while (i-- != 0);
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

// 0x801E3C98: set the 0x28-byte channel records: 64-bit position = arg, dirty = 1.
struct SLibChan_ { char p0[0x10]; unsigned long long pos; unsigned long dirty; char p1c[0x28 - 0x1C]; };
extern "C" void fn_801E3C98(void* self, unsigned long arg) {
    for (unsigned long i = 0; i < FLD<unsigned long>(self, 0x10); i++) {
        FLD<SLibChan_*>(self, 0x14)[i].pos = arg;
        FLD<SLibChan_*>(self, 0x14)[i].dirty = 1;
    }
}

// 0x801E291C: stream refill (called from the audio frame). Measures how far the DSP play cursor is ahead of
// the ring write position; when at least one block (vtable +0xA8) is free it fills the next block: zeroes
// it after the end of the stream, else gathers the data of the play-list clusters (memory copy for resident
// waves, reader vtable +0x24 for streamed ones, silence clusters, end marker) into a temp buffer, demuxes
// it per channel into the ring (split in two at the ring end, ring length = vtable +0xA4) and re-arms the
// ADPCM loop context of every voice. Ring fields read by the DSP callback are volatile.
struct AdpcmLoop_ { short pred; short yn1; short yn2; };

// vtable views of the codec: the vtable slot of virtual index i is at 8 + 4*i (0xA4 = index 39, 0xA8 = 40, 0x24 = 7)
struct SLibVtRing_ { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual unsigned long s39(); virtual unsigned long s40(); };
struct SLibVtRead_ { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(void* a, unsigned long b, void* c); };

static inline unsigned long VRing(void* o) { return ((SLibVtRing_*)o)->s39(); }
static inline unsigned long VBlk(void* o) { return ((SLibVtRing_*)o)->s40(); }

// NONMATCHING: 97.5% logic verified block by block (every call, argument, field, branch); only the register
// coloring differs (target keeps self in r23 and the block length in r31, we get r31/r26) plus one scheduled cmplwi.
// Also `bl fn_802A61DC` in the target is `__cvt_fp2unsigned` here (runtime helper not yet named): [OK] is out of reach
// until that symbol is renamed.
extern "C" void fn_801E291C(void* self_) {
    unsigned long len;
    unsigned long dst1;
    unsigned long dst2;
    unsigned long len1;
    unsigned long len2;
    unsigned long done;
    unsigned char* tmp;
    unsigned long pass;
    SLibStream_* self = (SLibStream_*)self_;
    if (self->stream == 0) {
        return;
    }
    if (self->ring->alloc == 0) {
        return;
    }
    unsigned long play;
    if (self->voices->voice != 0) {
        play = fn_801E0540(self->voices->voice);
    } else if ((self->flags & 0x20000000) != 0) {
        play = self->voices->pos;
    } else {
        return;
    }
    float diff;
    SLibRing_* r = self->ring;
    if (r->wpos <= play) {
        diff = (float)play - (float)r->wpos;
    } else {
        float wrap = (float)VRing(self) - (float)self->ring->wpos;
        diff = (float)play + wrap;
    }
    unsigned long avail = diff;
    if (avail < VBlk(self)) {
        return;
    }
    len = VBlk(self);
    r = self->ring;
    unsigned long blk = r->wpos / VBlk(self);
    r->hist[blk].Reset();
    r = self->ring;
    if (r->wpos + len > VRing(self)) {
        SLibRing_* r2 = self->ring;
        dst1 = r2->base + r->wpos;
        r = r2;
        len1 = (VRing(self) - r2->wpos) & ~7;
        dst2 = r2->base;
        len2 = (len - len1) & ~7;
        len = len1 + len2;
    } else {
        len1 = len;
        dst2 = 0;
        len2 = 0;
        dst1 = self->ring->base + r->wpos;
    }
    unsigned long i;
    if (r->end != 0) {
        for (i = 0; i < self->nch; i++) {
            memset((void*)dst1, 0, len1);
            if (len2 != 0) {
                memset((void*)dst2, 0, len2);
            }
            dst1 += VRing(self);
            dst2 += VRing(self);
        }
        if (self->voices->loopSet == 0) {
            for (i = 0; i < self->nch; i++) {
                AdpcmLoop_ L;
                L.pred = *(unsigned char*)(0x80000000UL + ((self->voices[i].addr - 2) >> 1));
                L.yn1 = 0;
                L.yn2 = 0;
                if (self->voices[i].voice != 0) {
                    AXSetVoiceAdpcmLoop(self->voices[i].voice, &L);
                }
            }
        }
        self->ring->hist[blk].AddCluster(0, 0, 0);
        r = self->ring;
        r->wpos = (r->wpos + len) % VRing(self);
        return;
    }
    tmp = (unsigned char*)fn_80040290(lbl_804A807C, len * self->nch);
    memset(tmp, 0, len * self->nch);
    done = 0;
    pass = 0;
    do {
        while (self->cluster < self->nclusters[self->cur]) {
            SLibCluster_* list = self->lists[self->cur];
            if (list[self->cluster].file != 0) {
                unsigned long nch = self->nch;
                unsigned long n = list[self->cluster].size / nch;
                if (self->cpos < n) {
                    unsigned long cnt = len - done;
                    SLibFile_* f = list[self->cluster].file;
                    unsigned long rest = n - self->cpos;
                    if (rest < cnt) {
                        cnt = rest;
                    }
                    if ((f->wave->flags & 2) != 0) {
                        char* src = fn_801D2068(f->wave, 0) + self->cpos * nch;
                        memcpy(tmp + done * self->nch, src, cnt * self->nch);
                    } else {
                        char* src = fn_801D2068(f->wave, 0) + self->cpos;
                        ((SLibVtRead_*)f->wave->reader)->s7(tmp + done * self->nch, cnt * self->nch, src);
                    }
                    self->ring->hist[blk].AddCluster(done, self->cpos >> 1, (const SLib_file*)f);
                    done += cnt;
                    self->cpos += cnt;
                }
            } else if (list[self->cluster].size != 0) {
                unsigned long n = list[self->cluster].size / self->nch;
                if (self->file->wave->format == 0x5050) {
                    n = ((n >> 1) * 8) / 14;
                }
                n &= ~7;
                if (self->cpos < n) {
                    unsigned long cnt = len - done;
                    unsigned long rest = n - self->cpos;
                    if (rest < cnt) {
                        cnt = rest;
                    }
                    self->cpos += cnt;
                    self->ring->hist[blk].AddCluster(done, 0, 0);
                    done += cnt;
                }
            } else {
                unsigned long pp;
                if ((self->flags & 0x20000000) != 0) {
                    pp = self->voices->pos;
                } else {
                    pp = fn_801E0540(self->voices->voice);
                }
                self->ring->end = done + self->ring->wpos;
                SLibRing_* r3 = self->ring;
                float left;
                if (pp < r3->end) {
                    left = (float)r3->end - (float)pp;
                } else {
                    left = (float)VRing(self) - ((float)pp - (float)r3->end);
                }
                r3->remain = left;
                self->ring->end = pp | 0x80000000;
                self->ring->hist[blk].AddCluster(done, 0, 0);
                done = len;
            }
            if (done >= len) {
                break;
            }
            self->cluster++;
            self->cpos = 0;
        }
        if (done >= len) {
            break;
        }
        pass++;
        self->cluster = 0;
        self->cur = 1 - self->cur;
    } while (pass < 2);
    for (i = 0; i < self->nch; i++) {
        if (len1 != 0) {
            SLib_DemuxChannel__FPUcPUcUlUlUlUl((unsigned char*)dst1, tmp, len1, i, self->nch, self->file->wave->format == 0x5050 ? 8 : 2);
            DCFlushRange((void*)dst1, len1);
            if (len2 != 0) {
                SLib_DemuxChannel__FPUcPUcUlUlUlUl((unsigned char*)dst2, tmp + len1 * self->nch, len2, i, self->nch, self->file->wave->format == 0x5050 ? 8 : 2);
                DCFlushRange((void*)dst2, len2);
            }
        }
        dst1 += VRing(self);
        dst2 += VRing(self);
    }
    fn_80040488(lbl_804A807C, tmp);
    if (self->voices->loopSet == 0) {
        for (i = 0; i < self->nch; i++) {
            AdpcmLoop_ L;
            L.pred = *(unsigned char*)(0x80000000UL + ((self->voices[i].addr - 2) >> 1));
            L.yn1 = 0;
            L.yn2 = 0;
            if (self->voices[i].voice != 0) {
                AXSetVoiceAdpcmLoop(self->voices[i].voice, &L);
            }
        }
    }
    r = self->ring;
    r->wpos = (r->wpos + len) % VRing(self);
}
