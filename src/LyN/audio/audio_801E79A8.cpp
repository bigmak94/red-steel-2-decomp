// SLib sound library: SLib_stream_S (stream setup, ring-buffer update, playback control, seek) and SLib_prefetch_S
// (prefetch callbacks and request state), engine 0x801E79A8-0x801E8B50 (packet D0325).
// SLib_stream_S adds to SLib_instance_S: +0x210 flag, +0x230 voice array (tt_Resource, stride 0x58, voice AX pointer
// at +0, u16 +0x2C / +0x38), +0x234 stream block (0x24 bytes: +0x04/+0x08/+0x0C/+0x10/+0x14/+0x18 cursor words,
// +0x1C sample buffer, +0x20 SLib_buffer_history array, stride 8, count = v_AC), +0x238 busy flag, +0x23C segment
// size, +0x240 pending count, +0x244 last stream write result, +0x248 start-pending flag, +0x24C stream lock.
#include "LyN/lyn.h"

template <class T> inline T& FLD(const void* p, long off) { return *(T*)((char*)p + off); }

extern char lbl_804A807C[0x480];            // engine heap (fn_800403C4 = free, fn_800400DC = alloc)
extern char lbl_80450088[0xb8];             // vtable of SLib_stream_S
extern long lbl_8054E058;                   // stream-destructor counter
extern "C" char __vt__15SLib_prefetch_S[];  // vtable of SLib_prefetch_S

class SLib;
class SLib_file;
class SLib_prefetch_tt_Desc;
class SLib_io_file;
class BIG_tt_DynAccess;

extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long align);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, long kind);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void fn_80024D1C(void* m);
extern "C" void fn_80024D18(void* m);
extern "C" void fn_80024D20(void* m);
extern "C" void fn_80024D24(void* m);
extern "C" void* __construct_new_array(void* block, void* ctor, long dtor, unsigned long size, unsigned long count);
extern "C" void __ct__19SLib_buffer_historyFv(void* self);
extern "C" void* __dt__15SLib_instance_SFv(void* self, short flag);
extern "C" void fn_801C5938(void* self);
extern "C" void fn_801C8B20(void* self, unsigned long a, unsigned long b);
extern "C" unsigned long fn_801E0540(void* voice);
extern "C" unsigned long fn_801E7214(void* self, unsigned long n);
extern "C" void fn_801E7258(void* self, long flag);
extern "C" void fn_801D2B64(void* io, unsigned long xc, unsigned long x5c, void* x8, void (*cb)(long, void*), void* ctx);
extern "C" long fn_801D2DA0();
extern "C" void fn_801E8278(void* self, unsigned long arg);
extern "C" void AXSetVoiceState(void* voice, long state);
extern "C" void AXSetVoiceCurrentAddr(void* voice, long addr);
extern "C" void DCFlushRange(void* p, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" unsigned long fn_802A61DC(float f);   // float -> unsigned (__cvt_fp2unsigned)
extern "C" long b_StreamWriteNextSegment__15SLib_instance_SFPUcUlUlUl(void* self, unsigned char* dst, unsigned long n, unsigned long flag);

class SLib_buffer_history {
public:
    void Reset();
    void Destroy();
    long b_Create(unsigned long n);
    void* pt_GetCluster(unsigned long n);
};

class SLib_io_file {
public:
    void CancelAsync();
};

class BIG_S_P4 {
public:
    long ChangePrioDynAccess(unsigned long, BIG_tt_DynAccess*);
};

// Virtual slots of SLib_instance, named by byte offset (slot at 8 + 4*index). Only the ones used here have a signature.
class SLib_instance {
public:
    void Stop();
    virtual void v_08(); virtual void v_0C(); virtual void v_10(); virtual void v_14();
    virtual void v_18(); virtual void v_1C(); virtual void v_20(); virtual void v_24();
    virtual void v_28(); virtual void v_2C(); virtual void v_30(); virtual void v_34();
    virtual void v_38(); virtual void v_3C(); virtual void v_40(); virtual void v_44();
    virtual void v_48(); virtual void v_4C(); virtual void v_50(); virtual void v_54();
    virtual void v_58(); virtual void v_5C(); virtual void v_60(); virtual void v_64();
    virtual void v_68(); virtual void v_6C(); virtual void v_70(); virtual void v_74();
    virtual void v_78(); virtual void v_7C(); virtual void v_80(); virtual void v_84();
    virtual void v_88(long on); virtual void v_8C(); virtual void v_90(long v); virtual void v_94();
    virtual void v_98(); virtual void v_9C(); virtual unsigned long v_A0(); virtual unsigned long v_A4();
    virtual unsigned long v_A8(); virtual unsigned long v_AC();
};

class SLib_instance_S : public SLib_instance {
public:
    struct tt_Resource;
    void Play(unsigned long a);
    void ShutDown() const;
    void SetLoop() const;
    long b_PrivCreate(SLib* sl, const SLib_file* f);
};

void SLib_Ax_AssignVoice(SLib_instance_S::tt_Resource* r);

class SLib_stream_S : public SLib_instance_S {
public:
    void RegisterRequest();
    void UnregisterRequest();
    void Destroy();
    void StreamLock();
    void StreamUnlock();
    void Play(unsigned long a);
    void PrivPlay(unsigned long a);
    void SetTimeSeek(float f);
    long u_PrivIsRunning() const;
    void Stop();
    long b_PrivCreate(SLib* sl, const SLib_file* f);
    static long b_HasValidAccess(SLib_stream_S* s);
    long b_ReadyToBeDeleted() const;
};

class SLib_prefetch {
public:
    void Update();
    void CancelRequest(const SLib_prefetch_tt_Desc* d);
    void SignalRequestDone(SLib_prefetch_tt_Desc* d, unsigned long ok);
};

class SLib_prefetch_S : public SLib_prefetch {
public:
    void Update();
    void CancelRequest(const SLib_prefetch_tt_Desc* d);
    static void Callback(long r, void* self);
};

void SLib_DemuxChannel(unsigned char* dst, unsigned char* src, unsigned long n, unsigned long chan, unsigned long nch, unsigned long fmt);

inline SLib_buffer_history* SLib_HistAt(void* self, unsigned long i) {
    return (SLib_buffer_history*)((char*)FLD<void*>(FLD<void*>(self, 0x234), 0x20) + i * 8);
}

// ---------------------------------------------------------------------------------------------------------------
// Stream destructor (deleting form: flag > 0 frees the object)
// ---------------------------------------------------------------------------------------------------------------

// NONMATCHING: 93.6% busy-wait loop and vptr store scheduling differ, 4 bytes short
extern "C" void* __dt__13SLib_stream_SFv(void* self, short flag) {
    if (self == 0) return self;
    FLD<long>(self, 0x238) = 1;
    long pending = FLD<long>(self, 0x240);
    *(void**)self = (void*)lbl_80450088;
    if (pending > 0) lbl_8054E058 = lbl_8054E058 + 1;
    ((SLib_instance_S*)self)->ShutDown();
    ((SLib_stream_S*)self)->UnregisterRequest();
    while (FLD<long>(self, 0x240) > 0) FLD<long>(self, 0x238) = 1;
    fn_80024D1C((char*)self + 0x24C);
    void* s = FLD<void*>(self, 0x234);
    if (FLD<void*>(s, 0x1C) != 0) fn_800403C4(lbl_804A807C, FLD<void*>(s, 0x1C));
    FLD<void*>(s, 0x1C) = 0;
    if (FLD<void*>(s, 0x20) != 0) {
        for (unsigned long i = 0; i < ((SLib_instance*)self)->v_AC(); i++) {
            SLib_HistAt(self, i)->Destroy();
        }
        if (FLD<void*>(FLD<void*>(self, 0x234), 0x20) != 0) {
            fn_800403C4(lbl_804A807C, (char*)FLD<void*>(FLD<void*>(self, 0x234), 0x20) - 0x10);
        }
        FLD<void*>(FLD<void*>(self, 0x234), 0x20) = 0;
    }
    s = FLD<void*>(self, 0x234);
    if (s != 0) fn_800403C4(lbl_804A807C, s);
    FLD<void*>(self, 0x234) = 0;
    __dt__15SLib_instance_SFv(self, 0);
    if (flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" long fn_801E7B24() { return 3; }

// ---------------------------------------------------------------------------------------------------------------
// Stream creation from a sound file
// ---------------------------------------------------------------------------------------------------------------

// NONMATCHING: 92.1% same size; register allocation of the buffer-history loop differs
long SLib_stream_S::b_PrivCreate(SLib* sl, const SLib_file* f) {
    void* snd = FLD<void*>(f, 0x8);
    if (snd == 0) return 0;
    FLD<unsigned short>(this, 0x1E0) = FLD<unsigned short>(snd, 0x42);
    void* hi = fn_80007368(lbl_804A807C);
    FLD<void*>(this, 0x234) = fn_800400DC(lbl_804A807C, 0x24, FLD<unsigned long>(hi, 0x24));
    memset(FLD<void*>(this, 0x234), 0, 0x24);
    unsigned short cnt = FLD<unsigned short>(this, 0x1E0);
    unsigned long n = cnt * ((SLib_instance*)this)->v_A4();
    hi = fn_80007368(lbl_804A807C);
    FLD<void*>(FLD<void*>(this, 0x234), 0x1C) = fn_800401B0(lbl_804A807C, n, 0x20, FLD<long>(hi, 0x24));
    unsigned short cnt2 = FLD<unsigned short>(this, 0x1E0);
    memset(FLD<void*>(FLD<void*>(this, 0x234), 0x1C), 0, cnt2 * ((SLib_instance*)this)->v_A4());
    unsigned long count = ((SLib_instance*)this)->v_AC();
    hi = fn_80007368(lbl_804A807C);
    void* arr = fn_800400DC(lbl_804A807C, count * 8 + 0x10, FLD<unsigned long>(hi, 0x24));
    FLD<void*>(FLD<void*>(this, 0x234), 0x20) =
        __construct_new_array(arr, (void*)__ct__19SLib_buffer_historyFv, 0, 8, count);
    unsigned long i = 0;
    for (; i < ((SLib_instance*)this)->v_AC(); i++) {
        if (SLib_HistAt(this, i)->b_Create(0x40) == 0) break;
    }
    fn_80024D18((char*)this + 0x24C);
    if (SLib_instance_S::b_PrivCreate(sl, f) == 0) return 0;
    ((SLib_instance*)this)->v_88(1);
    return 1;
}

extern "C" long fn_801E7CF8() { return 0x10000 - 0x6100; }

// ---------------------------------------------------------------------------------------------------------------
// Destroy / reset / lock
// ---------------------------------------------------------------------------------------------------------------

void SLib_stream_S::Destroy() {
    FLD<long>(this, 0x238) = 1;
    fn_801C5938(this);
    UnregisterRequest();
}

extern "C" void fn_801E7D40(void* self) {
    ((SLib_instance*)self)->v_80();
    FLD<long>(self, 0x21C) = 0;
    FLD<long>(self, 0x218) = 0;
    FLD<long>(self, 0x10) = 0;
    FLD<long>(self, 0x248) = 0;
    FLD<long>(self, 0x20C) = 0;
    FLD<long>(self, 0x244) = 0;
    for (unsigned long i = 0; i < ((SLib_instance*)self)->v_AC(); i++) {
        SLib_HistAt(self, i)->Reset();
    }
    fn_801E8278(self, 0);
    ((SLib_instance*)self)->v_84();
}

void SLib_stream_S::StreamLock() {
    if (FLD<void*>(this, 0x234) == 0) return;
    fn_80024D20((char*)this + 0x24C);
}

void SLib_stream_S::StreamUnlock() {
    if (FLD<void*>(this, 0x234) == 0) return;
    fn_80024D24((char*)this + 0x24C);
}

// ---------------------------------------------------------------------------------------------------------------
// Playback control
// ---------------------------------------------------------------------------------------------------------------

void SLib_stream_S::Play(unsigned long a) {
    SLib_instance_S::Play(a);
    ((SLib_instance*)this)->v_90((long)a);
}

void SLib_stream_S::PrivPlay(unsigned long) {
    if (FLD<long>(this, 0x1C) != 0) return;
    for (unsigned long i = 0; i < FLD<unsigned short>(this, 0x1E0); i++) {
        void* voice = (char*)FLD<void*>(this, 0x230) + i * 0x58;
        if (FLD<void*>(voice, 0) == 0) SLib_Ax_AssignVoice((SLib_instance_S::tt_Resource*)voice);
        if (FLD<void*>(FLD<void*>(this, 0x230), i * 0x58) == 0) {
            fn_801E7258(this, 3);
            return;
        }
    }
    if (FLD<long>(this, 0x244) != 0) {
        for (unsigned long i = 0; i < FLD<unsigned short>(this, 0x1E0); i++) {
            AXSetVoiceState(FLD<void*>(FLD<void*>(this, 0x230), i * 0x58), 1);
        }
    } else {
        if (FLD<long>(this, 0x248) == 0) FLD<long>(this, 0x248) = 1;
    }
    RegisterRequest();
}

// NONMATCHING: 98.4% ratio operand registers and fmuls destination differ (logic verified)
void SLib_stream_S::SetTimeSeek(float f) {
    void* snd = FLD<void*>(FLD<void*>(this, 0xC), 0x8);
    float ratio = (float)FLD<unsigned long>(snd, 0x64) / (float)FLD<unsigned long>(snd, 0x44);
    float t = f;
    if (f < 0.0f) {
        t = 0.0f;
    } else {
        if (f > ratio) t = ratio;
    }
    unsigned short i;
    unsigned long vflag;
    void* ax0 = FLD<void*>(FLD<void*>(this, 0x230), 0);
    if (ax0 != 0) vflag = FLD<unsigned short>(ax0, 0x38);
    else vflag = 0;
    for (i = 0; i < FLD<unsigned short>(this, 0x1E0); i++) {
        void* ax = FLD<void*>(FLD<void*>(this, 0x230), i * 0x58);
        if (ax != 0) AXSetVoiceState(ax, 0);
    }
    float rate = (float)FLD<unsigned long>(FLD<void*>(FLD<void*>(this, 0xC), 0x8), 0x44);
    t = t * rate;
    unsigned long pos = fn_802A61DC(t);
    ((SLib_instance*)this)->v_80();
    fn_801E8278(this, pos);
    ((SLib_instance*)this)->v_84();
    if (vflag == 1) {
        for (unsigned short i = 0; i < FLD<unsigned short>(this, 0x1E0); i++) {
            void* ax = FLD<void*>(FLD<void*>(this, 0x230), i * 0x58);
            if (ax != 0) AXSetVoiceState(ax, 1);
        }
    }
    RegisterRequest();
}

// NONMATCHING: 93.8% stream pointer reloads in the seek branch differ (logic verified)
extern "C" long fn_801E8100(void* self, long seek) {
    SLib_instance* si = (SLib_instance*)self;
    if (seek != 0) {
        void* voices = FLD<void*>(self, 0x230);
        if (voices != 0) {
            void* ax0 = FLD<void*>(voices, 0);
            if (ax0 != 0) {
                unsigned long t = fn_801E0540(ax0);
                if (FLD<unsigned long>(FLD<void*>(self, 0x234), 0x4) <= t) {
                    FLD<unsigned long>(FLD<void*>(self, 0x234), 0xC) += (t - FLD<unsigned long>(FLD<void*>(self, 0x234), 0x4)) >> 1;
                } else {
                    unsigned long add = (t + (si->v_A4() - FLD<unsigned long>(FLD<void*>(self, 0x234), 0x4))) >> 1;
                    FLD<unsigned long>(FLD<void*>(self, 0x234), 0xC) += add;
                }
                FLD<unsigned long>(FLD<void*>(self, 0x234), 0x4) = t;
            }
        }
        void* stream2 = FLD<void*>(self, 0x234);
        unsigned long pos = (FLD<unsigned long>(self, 0x23C) + FLD<unsigned long>(stream2, 0xC)) * 2;
        return (long)fn_801E7214(self, pos);
    }
    void* voices0 = FLD<void*>(self, 0x230);
    if (voices0 != 0) {
        void* ax0 = FLD<void*>(voices0, 0);
        if (ax0 != 0) {
            unsigned long t = fn_801E0540(ax0);
            unsigned long idx = t / si->v_A8();
            unsigned long n2 = si->v_A8();
            unsigned long q = t / n2;
            unsigned long rem = t - q * n2;
            void* cl = SLib_HistAt(self, idx)->pt_GetCluster(rem);
            if (cl != 0) {
                long r = (long)fn_801E7214(self, rem - FLD<unsigned short>(cl, 0x8));
                return r + FLD<long>(cl, 0x4);
            }
        }
    }
    return -1;
}

extern "C" long fn_801E8270() { return 0x3500; }

// ---------------------------------------------------------------------------------------------------------------
// Stream buffer (re)fill: ring-buffer wrap, demux of each channel, flush
// ---------------------------------------------------------------------------------------------------------------

// NONMATCHING: 95.5% register allocation of the demux loop differs (logic verified)
extern "C" void fn_801E8278(void* self, unsigned long arg) {
    FLD<unsigned long>(FLD<void*>(self, 0x234), 0x14) = 0;
    FLD<unsigned long>(FLD<void*>(self, 0x234), 0x10) = 0;
    FLD<unsigned long>(FLD<void*>(self, 0x234), 0x8) = 0;
    FLD<unsigned long>(FLD<void*>(self, 0x234), 0x4) = 0;
    FLD<unsigned long>(FLD<void*>(self, 0x234), 0xC) = 0;
    FLD<unsigned long>(FLD<void*>(self, 0x234), 0x18) = 0;
    if (FLD<long>(self, 0x210) != 0) {
        FLD<unsigned long>(self, 0x23C) = 0;
    } else {
        switch (FLD<unsigned short>(FLD<void*>(self, 0x230), 0x2C)) {
        case 0:
            FLD<unsigned long>(FLD<void*>(self, 0x234), 0x18) = ((arg & 0x7FFFFFFF) / 14) * 8;
            break;
        case 0xA:
            FLD<unsigned long>(FLD<void*>(self, 0x234), 0x18) = arg << 1;
            break;
        case 0x19:
            FLD<unsigned long>(FLD<void*>(self, 0x234), 0x18) = arg;
            break;
        }
        FLD<unsigned long>(self, 0x23C) = FLD<unsigned long>(FLD<void*>(self, 0x234), 0x18) >> 1;
    }
    unsigned short cnt = FLD<unsigned short>(self, 0x1E0);
    unsigned long bytes = ((SLib_instance*)self)->v_A4() * cnt;
    void* dst = fn_80040290(lbl_804A807C, bytes);
    if (dst != 0) {
        unsigned long seg = ((SLib_instance*)self)->v_A8();
        FLD<long>(self, 0x244) = b_StreamWriteNextSegment__15SLib_instance_SFPUcUlUlUl(self, (unsigned char*)dst, seg, 1);
        unsigned char* buf = (unsigned char*)FLD<void*>(FLD<void*>(self, 0x234), 0x1C);
        unsigned short cnt2 = FLD<unsigned short>(self, 0x1E0);
        memset(FLD<void*>(FLD<void*>(self, 0x234), 0x1C), 0, cnt2 * ((SLib_instance*)self)->v_A4());
        for (unsigned long i = 0; i < FLD<unsigned short>(self, 0x1E0); i++) {
            void* voice = (char*)FLD<void*>(self, 0x230) + i * 0x58;
            FLD<unsigned long>(voice, 0x38) = FLD<unsigned long>(voice, 0x30);
            void* ax = FLD<void*>(FLD<void*>(self, 0x230), i * 0x58);
            if (ax != 0) AXSetVoiceCurrentAddr(ax, FLD<long>(voice, 0x38));
            unsigned long fmt = 2;
            if (FLD<unsigned short>(FLD<void*>(FLD<void*>(self, 0xC), 0x8), 0x40) == 0x5050) fmt = 8;
            unsigned long n = ((SLib_instance*)self)->v_A8();
            SLib_DemuxChannel(buf, (unsigned char*)dst, n, i, FLD<unsigned short>(self, 0x1E0), fmt);
            buf += ((SLib_instance*)self)->v_A4();
        }
        DCFlushRange(FLD<void*>(FLD<void*>(self, 0x234), 0x1C), cnt2 * ((SLib_instance*)self)->v_A4());
        fn_80040488(lbl_804A807C, dst);
    }
    ((SLib_instance_S*)self)->SetLoop();
}

// NONMATCHING: 94.1% register allocation of the ring-buffer locals and the demux loop differs (logic verified)
extern "C" void fn_801E84D0(void* self) {
    SLib_instance* si = (SLib_instance*)self;
    if (FLD<long>(self, 0x238) != 0) return;
    if (FLD<long>(self, 0x248) == 0) {
        void* ax0 = FLD<void*>(FLD<void*>(self, 0x230), 0);
        if (ax0 == 0) return;
        unsigned long t = fn_801E0540(ax0);
        void* stream = FLD<void*>(self, 0x234);
        unsigned long pos;
        if (FLD<unsigned long>(stream, 0x8) <= t) {
            pos = t - FLD<unsigned long>(FLD<void*>(self, 0x234), 0x8);
        } else {
            pos = t + (si->v_A4() - FLD<unsigned long>(FLD<void*>(self, 0x234), 0x8));
        }
        if (pos < si->v_A8()) {
            if (FLD<unsigned short>(FLD<void*>(FLD<void*>(self, 0x230), 0), 0x38) == 0) return;
            ((SLib_stream_S*)self)->RegisterRequest();
            return;
        }
    } else {
        si->v_A8();
    }
    unsigned long n28 = si->v_A8();
    unsigned short cnt = FLD<unsigned short>(self, 0x1E0);
    void* stream = FLD<void*>(self, 0x234);
    unsigned char* dst;
    unsigned long r30 = FLD<unsigned long>(stream, 0x8);
    dst = (unsigned char*)fn_80040290(lbl_804A807C, n28 * cnt);
    si->v_80();
    if (FLD<long>(self, 0x238) == 0) {
        FLD<long>(self, 0x244) = b_StreamWriteNextSegment__15SLib_instance_SFPUcUlUlUl(self, dst, n28, 0);
    }
    si->v_84();
    if (FLD<long>(self, 0x238) == 0) {
        unsigned long ring = si->v_A4();
        unsigned long seg = si->v_A8();
        unsigned char* dst2;
        unsigned char* buf2;
        unsigned long len1;
        unsigned long len2;
        if (r30 + seg > ring) {
            dst2 = (unsigned char*)FLD<void*>(FLD<void*>(self, 0x234), 0x1C) + r30;
            len1 = si->v_A4() - r30;
            buf2 = (unsigned char*)FLD<void*>(FLD<void*>(self, 0x234), 0x1C);
            len2 = si->v_A8() - len1;
        } else {
            dst2 = (unsigned char*)FLD<void*>(FLD<void*>(self, 0x234), 0x1C) + r30;
            len1 = si->v_A8();
            buf2 = 0;
            len2 = 0;
        }
        for (unsigned long i = 0; i < FLD<unsigned short>(self, 0x1E0); i++) {
            if (FLD<long>(self, 0x238) != 0) break;
            unsigned long fmt = 2;
            if (FLD<unsigned short>(FLD<void*>(FLD<void*>(self, 0xC), 0x8), 0x40) == 0x5050) fmt = 8;
            SLib_DemuxChannel(dst2, dst, len1, i, FLD<unsigned short>(self, 0x1E0), fmt);
            DCFlushRange(dst2, len1);
            if (FLD<long>(self, 0x238) != 0) break;
            if (len2 != 0) {
                unsigned long fmt2 = 2;
                if (FLD<unsigned short>(FLD<void*>(FLD<void*>(self, 0xC), 0x8), 0x40) == 0x5050) fmt2 = 8;
                unsigned short c = FLD<unsigned short>(self, 0x1E0);
                SLib_DemuxChannel(buf2, dst + len1 * c, len2, i, c, fmt2);
                DCFlushRange(buf2, len2);
            }
            dst2 += si->v_A4();
            buf2 += si->v_A4();
        }
        if (r30 == 0) ((SLib_instance_S*)self)->SetLoop();
        void* ax1 = FLD<void*>(FLD<void*>(self, 0x230), 0);
        if (ax1 != 0 && FLD<unsigned short>(ax1, 0x38) != 0) ((SLib_stream_S*)self)->RegisterRequest();
    }
    fn_80040488(lbl_804A807C, dst);
    if (FLD<long>(self, 0x248) != 0 && FLD<long>(self, 0x238) == 0) {
        FLD<long>(self, 0x248) = 0;
        si->v_90(FLD<long>(self, 0x10));
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Queries and stop
// ---------------------------------------------------------------------------------------------------------------

long SLib_stream_S::u_PrivIsRunning() const {
    if (FLD<long>(this, 0x248) != 0) return 1;
    void* voices = FLD<void*>(this, 0x230);
    if (voices == 0) return 0;
    void* ax = FLD<void*>(voices, 0);
    if (ax == 0) return 0;
    return FLD<unsigned short>(ax, 0x38) != 0 ? 3 : 0;
}

void SLib_stream_S::Stop() {
    FLD<long>(this, 0x248) = 0;
    SLib_instance::Stop();
    for (unsigned long i = 0; i < FLD<unsigned short>(this, 0x1E0); i++) {
        void* ax = FLD<void*>(FLD<void*>(this, 0x230), i * 0x58);
        if (ax != 0) AXSetVoiceState(ax, 0);
    }
    ((SLib_instance*)this)->v_98();
    ((SLib_instance*)this)->v_88(1);
}

long SLib_stream_S::b_HasValidAccess(SLib_stream_S* s) {
    void* snd = FLD<void*>(FLD<void*>(s, 0xC), 0x8);
    return ((BIG_S_P4*)FLD<void*>(snd, 0))->ChangePrioDynAccess(1, (BIG_tt_DynAccess*)((char*)snd + 0x20));
}

// true when the signed field at 0x240 is <= 0 (CW emits cntlzw + rlwnm for a signed "<= 0" test)
long SLib_stream_S::b_ReadyToBeDeleted() const {
    return FLD<long>(this, 0x240) <= 0;
}

extern "C" unsigned long fn_801E8964(void* self) {
    return ((SLib_instance*)self)->v_A4();
}

extern "C" long fn_801E8974() { return 1; }

// ---------------------------------------------------------------------------------------------------------------
// SLib_prefetch_S
// ---------------------------------------------------------------------------------------------------------------

extern "C" void* __ct__15SLib_prefetch_SFv(void* self) {
    fn_801C8B20(self, 0x400000, 0x6000);
    *(void**)self = (void*)__vt__15SLib_prefetch_S;
    FLD<long>(self, 0x30) = 0;
    return self;
}

// NONMATCHING: 99.1% branch layout of the sign test
void SLib_prefetch_S::Callback(long r, void* self) {
    if (r < 0) {
        FLD<long>(self, 0x30) = 4;
    } else {
        FLD<long>(self, 0x30) = 3;
    }
}

// NONMATCHING: 92.4% 8 bytes short: argument scheduling of the CancelAsync path
void SLib_prefetch_S::CancelRequest(const SLib_prefetch_tt_Desc* d) {
    if (FLD<void*>(this, 0x10) != 0 && FLD<const void*>(this, 0x10) == (const void*)d) {
        if (FLD<long>(this, 0x30) == 2) {
            void* cur = FLD<void*>(this, 0x10);
            SLib_io_file* io = (SLib_io_file*)FLD<void*>(FLD<void*>(cur, 0x10), 0x8);
            io->CancelAsync();
        }
        FLD<long>(this, 0x30) = 0;
    }
    SLib_prefetch::CancelRequest(d);
}

// NONMATCHING: 97.5% argument reload order of the fn_801D2B64 call differs (logic verified)
void SLib_prefetch_S::Update() {
    SLib_prefetch::Update();
    switch (FLD<long>(this, 0x30)) {
    case 0: {
        if (FLD<void*>(this, 0x10) == 0) return;
        if (fn_801D2DA0() == 0) return;
        fn_801D2B64(FLD<void*>(FLD<void*>(*(void* volatile*)((char*)this + 0x10), 0x10), 0x8),
                    FLD<unsigned long>(*(void* volatile*)((char*)this + 0x10), 0xC),
                    FLD<unsigned long>(FLD<void*>(FLD<void*>(*(void* volatile*)((char*)this + 0x10), 0x10), 0x8), 0x5C),
                    FLD<void*>(*(void* volatile*)((char*)this + 0x10), 0x8),
                    SLib_prefetch_S::Callback, this);
        FLD<long>(this, 0x30) = 2;
        return;
    }
    case 2:
        return;
    case 3:
        SignalRequestDone((SLib_prefetch_tt_Desc*)FLD<void*>(this, 0x10), 1);
        FLD<long>(this, 0x30) = 0;
        return;
    case 4:
        SignalRequestDone((SLib_prefetch_tt_Desc*)FLD<void*>(this, 0x10), 0);
        FLD<long>(this, 0x30) = 0;
        return;
    default:
        FLD<long>(this, 0x30) = 0;
        return;
    }
}
