// SLib (sound library) instance playback, LyN engine packet D0321 (0x801E614C-0x801E79A8): Mono/Post_UpdateChannel,
// SLib_instance_S Play/Stop/PrivPause/StreamKick/SetLoop/ShutDown, GetLpfBiquad, and the SLib_stream_S module
// init/shutdown, request list and constructor.
// Layout (SLib_instance_S): voice array (tt_Resource, stride 0x58) at +0x230, voice count (u16) at +0x1E0,
// flags at +0x8 (0x01000000 playing, 0x20000000 paused), state at +0x14, stream buffer at +0x234, stream cursor
// words at +0x20C/+0x218/+0x21C, stream busy flag at +0x238. SLib_stream_S adds +0x23C..+0x248.
// tt_Resource (voice): AX voice at +0, channel volumes +0xC/+0x10/+0x14, flags +0x4, LPF mode u16 +0x40,
// LPF key +0x3C, biquad (5 shorts) +0x42, rmt pointer +0x4C, +0x50 pause word.
#include "LyN/lyn.h"

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void AXSetVoiceState(void* voice, long state);
extern "C" void AXSetVoiceAdpcmLoop(void* voice, void* loop);
extern "C" void AXSetVoiceRmtOn(void* voice, long on);
extern "C" void MIXRmtSetVolumes(void* voice, long rmt, long a, long b, long c, long d, long e, long f, long g, long h);
extern "C" void OSCreateAlarm(void* alarm);
extern "C" void OSSetAlarm(void* alarm, unsigned long long tick, void (*handler)(void*, void*));
extern "C" unsigned long fn_801E0540(void* snd);
extern "C" unsigned long fn_801BD22C(void* src, unsigned char* dst, unsigned long off, unsigned long len, long mode, unsigned long flag);
extern "C" void fn_80371420(void* v, long w);
extern "C" void fn_80371470(void* v, long w);
extern "C" void fn_803714C0(void* v, long w);
extern "C" void fn_80371510(void* v, long w);
extern "C" void fn_80371690(void* v, long w);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long align);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, long kind);
extern "C" void fn_80024D18(void* m);
extern "C" void fn_80024D1C(void* m);
extern "C" void fn_80024D20(void* m);
extern "C" void fn_80024D24(void* m);
extern "C" void fn_80024C10(void* t, long a);
extern "C" void* fn_80024A9C(void* t, void* attr, void* stack, void* proc, const char* name, long a, long b, long c, long d);
extern "C" void fn_802CAE00(void* sem, long count);
extern "C" void fn_802CAE60(void* sem);
extern "C" void fn_801BCDBC();
extern "C" void fn_802CAED0(void* sem);
extern "C" void fn_802C2A30(void* sem);
extern "C" void fn_802AB9F8(void* dst, void* src, unsigned long n);
extern "C" long fn_802AE468(unsigned long v);
extern "C" void fn_801E778C(void* arg);
extern "C" void __ct__15SLib_instance_SFv(void* self);

extern char* lbl_8054E004;
extern void* lbl_8054DD80;
extern void* lbl_8054E038[2];
extern long lbl_8054E040;
extern long lbl_8054E044;
extern long lbl_8054E048;
extern long lbl_8054E04C;
extern void* lbl_8054E050;
extern void* lbl_8054E054;
extern long lbl_8054E058;
extern long lbl_8054E05C;
extern char lbl_804C1078[0x330];
extern char lbl_804C13A8[0x10];
extern char lbl_804C13B8[0x30];
extern char lbl_804A807C[0x480];
extern char lbl_80450088[0xb8];
extern char lbl_8054FCC0[5];
extern float lbl_8054F060;
extern float lbl_8054F078;
extern float lbl_8054FCBC;
extern float lbl_8054F098;

template <class T> inline T& FLD(const void* p, long off) { return *(T*)((char*)p + off); }
template <class T> void SLib_Clamp(T& v, T lo, T hi);

struct SLib_file;
class SLib_wave { public: unsigned long u32_GetDataBufferSize(); };
extern "C" unsigned long fn_801E7214(void* self, unsigned long n);
struct OSAlarm;
struct OSContext;
class MEM_Manager_Concrete_WII { public: void RegisterThread(); };

class SLib_buffer_history {
public:
    void Reset();
    void AddCluster(unsigned long a, unsigned long b, const SLib_file* f);
    void* pt_GetCluster(unsigned long n);
};

class SLib_aux_slot_S {
public:
    void RegisterSend(long n);
};

class SLib_instance {
public:
    void Play(unsigned long a);
    void Stop();
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(float f);
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual long vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32(long on);
    virtual void vf33();
    virtual void vf34(long v);
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual unsigned long vf39();
    virtual unsigned long vf40() const;
};

class SLib_instance_S : public SLib_instance {
public:
    struct tt_Resource;
    void Play(unsigned long a);
    void PrivPause(unsigned long a);
    void PrivUnpause(unsigned long a);
    long u_PrivIsRunning() const;
    long u_PrivIsPlaying();
    static void GetLpfBiquad(unsigned long key, unsigned short* out);
    const void* po_GetWAV() const;
    void Stop();
    void StreamKick();
    long b_StreamWriteNextSegment(unsigned char* dst, unsigned long n, unsigned long flag, unsigned long unused);
    void SetLoop() const;
    void ShutDown() const;
    static void SetVolume(tt_Resource* r, long v);
    static void SetPan(tt_Resource* r, float p);
    static void SetSPan(tt_Resource* r, float p);
    static void SetRmtVolume(tt_Resource* r, const long* p);
    static void SetRmtAuxSend(tt_Resource* r, const long* p);
    static void SetRmtFilter(tt_Resource* r, unsigned long f);
    static void Mono_UpdateChannel(tt_Resource* r, long v, unsigned long h, float f1, float f2, const long* p, const long* q);
    static void Post_UpdateChannel(tt_Resource* r, long v, unsigned long h, const long* p, const long* q);
};

void SLib_Ax_ReleaseVoice(SLib_instance_S::tt_Resource* p);

class SLib_stream_S : public SLib_instance_S {
public:
    void RegisterRequest();
    void UnregisterRequest();
    static void ModuleInit();
    static void ModuleReInit();
    static void** apo_SwapRequestList(unsigned long* out);
    static void TimeOutAlarmHandler(OSAlarm* a, OSContext* c);
    static long b_HasValidAccess(SLib_stream_S* s);
};

// ---------------------------------------------------------------------------------------------------------------
// Mono_UpdateChannel / Post_UpdateChannel
// ---------------------------------------------------------------------------------------------------------------

void SLib_instance_S::Mono_UpdateChannel(tt_Resource* r, long v, unsigned long h, float f1, float f2, const long* p, const long* q) {
    SetVolume(r, v);
    SetPan(r, lbl_8054F060);
    SetSPan(r, lbl_8054F078);
    Post_UpdateChannel(r, v, h, p, q);
}

// NONMATCHING: 98% one stack reload of the channel temp (register allocation)
void SLib_instance_S::Post_UpdateChannel(tt_Resource* r, long v, unsigned long h, const long* p, const long* q) {
    char* rec = (char*)r;
    long t;
#define POST_CHANNEL(i, FN) { \
        if (q[i] <= -10000) { t = -904; } else { t = q[i] / 10; SLib_Clamp<long>(t, -904, 60); \
            ((SLib_aux_slot_S*)FLD<void*>(lbl_8054E004, 0xa54 + 4 * (i)))->RegisterSend(q[i]); } \
        { long cur_ = FLD<long>(rec, 0xc + 4 * (i)); if (cur_ != t) { void* voice_ = FLD<void*>(rec, 0); \
            FLD<long>(rec, 0xc + 4 * (i)) = t; \
            if (voice_) FN(voice_, t); else FLD<unsigned long>(rec, 4) |= (2u << (i)); } } }
    POST_CHANNEL(0, fn_80371470);
    POST_CHANNEL(1, fn_803714C0);
    POST_CHANNEL(2, fn_80371510);
    if (h != 0) {
        if (FLD<unsigned short>(rec, 0x40) != 2) {
            FLD<unsigned short>(rec, 0x40) = 2;
            FLD<unsigned long>(rec, 4) |= 0x100;
        }
        if (h != FLD<unsigned long>(rec, 0x3c)) {
            FLD<unsigned long>(rec, 0x3c) = h;
            GetLpfBiquad(h, (unsigned short*)(rec + 0x42));
            FLD<unsigned long>(rec, 4) |= 0x100;
        }
    } else if (FLD<unsigned short>(rec, 0x40) != 0) {
        unsigned long f = FLD<unsigned long>(rec, 4);
        FLD<unsigned short>(rec, 0x40) = 0;
        FLD<unsigned long>(rec, 4) = f | 0x100;
    }
    if (FLD<void*>(rec, 0x4c)) {
        SetRmtVolume(r, p + 1);
        SetRmtAuxSend(r, 0);
        SetRmtFilter(r, 0);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Play / PrivPause / PrivUnpause / PrivIsRunning / PrivIsPlaying
// ---------------------------------------------------------------------------------------------------------------

void SLib_instance_S::Play(unsigned long a) {
    SLib_instance::Play(a);
    if (FLD<void*>(this, 0x230) && (FLD<unsigned long>(this, 8) & 0x01000000)) {
        void* w = FLD<void*>(this, 0xc);
        void* snd = FLD<void*>(w, 8);
        unsigned long x = FLD<unsigned long>(snd, 0x64);
        unsigned long y = FLD<unsigned long>(snd, 0x44);
        float ratio = (float)x / (float)y;
        long v = fn_802AE468(x);
        float t = (float)v / lbl_8054F098;
        float k = lbl_8054FCBC * ratio - lbl_8054F060;
        vf5(t * k + lbl_8054F060);
        FLD<unsigned long>(this, 8) &= ~0x01000000u;
    }
}

void SLib_instance_S::PrivPause(unsigned long a) {
    for (unsigned long i = 0; i < FLD<unsigned short>(this, 0x1e0); i++) {
        void* vox = FLD<void*>(FLD<void*>(this, 0x230), 0x58 * i);
        if (vox) AXSetVoiceState(vox, 0);
    }
    if (FLD<unsigned long>(this, 8) & 0x20000000) {
        FLD<long>(FLD<void*>(this, 0x230), 0x50) = 0;
    }
    vf36();
}

void SLib_instance_S::PrivUnpause(unsigned long a) {
    vf34(FLD<long>(this, 0x10));
}

long SLib_instance_S::u_PrivIsRunning() const {
    void* vox = FLD<void*>(this, 0x230);
    unsigned long r5 = 0;
    if (!vox) return 0;
    if (FLD<unsigned long>(this, 8) & 0x20000000) {
        r5 = FLD<unsigned long>(vox, 0x50);
    } else {
        void* v0 = FLD<void*>(vox, 0);
        if (v0) r5 = FLD<unsigned short>(v0, 0x38);
    }
    return r5 != 0 ? 3 : 0;
}

long SLib_instance_S::u_PrivIsPlaying() {
    return vf22();
}

// ---------------------------------------------------------------------------------------------------------------
// GetLpfBiquad: binary search of the 24-entry LPF table (key at +0xC, 5 shorts at +0..+8) for the key.
// ---------------------------------------------------------------------------------------------------------------

struct SLib_lpf_row { unsigned short s[5]; unsigned short pad; unsigned long key; };
extern SLib_lpf_row lbl_8042B050[24];

// NONMATCHING: 95% final row address register and store order differ
void SLib_instance_S::GetLpfBiquad(unsigned long key, unsigned short* out) {
    long lo = 0;
    long hi = 0x17;
    if (key >= 15000) {
        lo = 0x17;
    } else if (key <= 0x50) {
        lo = 0;
    } else {
        while (hi - lo > 1) {
            long mid = (hi + lo) / 2;
            if (lbl_8042B050[mid].key < key) lo = mid;
            else hi = mid;
        }
        if ((key - lbl_8042B050[lo].key) > (lbl_8042B050[hi].key - key)) {
            lo = hi;
        }
    }
    SLib_lpf_row* row = lbl_8042B050 + lo;
    unsigned short a = lbl_8042B050[lo].s[0];
    unsigned short b = row->s[1];
    unsigned short c = row->s[2];
    unsigned short d = row->s[3];
    unsigned short e = row->s[4];
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
    out[4] = e;
}

// ---------------------------------------------------------------------------------------------------------------
// po_GetWAV
// ---------------------------------------------------------------------------------------------------------------

// NONMATCHING: 83% early-return shape and r30 temp (register allocation) differ
const void* SLib_instance_S::po_GetWAV() const {
    const void* r = 0;
    if (FLD<long>(this, 0x210) != 0) {
        void* vox = FLD<void*>(this, 0x230);
        if (vox && FLD<void*>(vox, 0)) {
            unsigned long total = fn_801E0540(FLD<void*>(vox, 0));
            unsigned long idx = total / vf40();
            unsigned long unit2 = vf40();
            unsigned long rem = total - (total / unit2) * unit2;
            SLib_buffer_history* hist = (SLib_buffer_history*)((char*)FLD<void*>(FLD<void*>(this, 0x234), 0x20) + idx * 8);
            void* c = hist->pt_GetCluster(rem);
            if (c && FLD<void*>(c, 0)) r = FLD<void*>(FLD<void*>(c, 0), 8);
        }
    } else {
        r = FLD<void*>(FLD<void*>(this, 0xc), 8);
    }
    return r;
}

// ---------------------------------------------------------------------------------------------------------------
// Stop / StreamKick
// ---------------------------------------------------------------------------------------------------------------

void SLib_instance_S::Stop() {
    if (FLD<long>(this, 0x14) == 2) return;
    SLib_instance::Stop();
    for (unsigned long i = 0; i < FLD<unsigned short>(this, 0x1e0); i++) {
        void* vox = FLD<void*>(FLD<void*>(this, 0x230), 0x58 * i);
        if (vox) AXSetVoiceState(vox, 0);
    }
    vf36();
    vf32(1);
    if (FLD<unsigned long>(this, 8) & 0x20000000) {
        FLD<long>(FLD<void*>(this, 0x230), 0x50) = 0;
    }
}

void SLib_instance_S::StreamKick() {
    vf30();
    if (FLD<void*>(FLD<void*>(this, 0x230), 0)) {
        unsigned long snd = fn_801E0540(FLD<void*>(FLD<void*>(this, 0x230), 0));
        unsigned long unit = vf40();
        FLD<unsigned long>(FLD<void*>(this, 0x234), 8) = snd / unit;
        FLD<unsigned long>(FLD<void*>(this, 0x234), 8) += 2;
        unsigned long m = vf40();
        FLD<unsigned long>(FLD<void*>(this, 0x234), 8) *= m;
        unsigned long m2 = vf39();
        unsigned long cur = FLD<unsigned long>(FLD<void*>(this, 0x234), 8);
        FLD<unsigned long>(FLD<void*>(this, 0x234), 8) = cur - (cur / m2) * m2;
    }
    vf31();
}

// ---------------------------------------------------------------------------------------------------------------
// b_StreamWriteNextSegment: fills dst with n bytes of stream data from the cluster history. Transcribed from the
// asm control flow with labels named after the asm (logic follows the asm; not compiler-matched).
#define HIST_AT(b) ((SLib_buffer_history*)((char*)FLD<void*>((b), 0x20) + r31))

// NONMATCHING: 85% goto transcription of the asm flow; register allocation and the float conversions differ
long SLib_instance_S::b_StreamWriteNextSegment(unsigned char* dst, unsigned long n, unsigned long flag, unsigned long unused) {
    char* self = (char*)this;
    char* buf;
    char* r16 = 0;
    char* r17 = 0;
    char* ent;
    unsigned long r15, r18 = 0, r19 = 0, r20 = 0, r25, r26, r27, r28, r29, r30 = 0, r31;
    unsigned long pos, cnt, len, fr, rem, off, res, total, ps, f3;
    float f;
    unsigned long b10;

    if (FLD<long>(self, 0x238) != 0) return 0;
    r29 = 0;
    buf = (char*)FLD<void*>(self, 0x234);
    r31 = (FLD<unsigned long>(buf, 8) / vf40()) << 3;
    r28 = FLD<unsigned long>(self, 0x218);
    r27 = FLD<unsigned long>(self, 0x21c);
    r26 = FLD<unsigned long>(self, 0x20c);
    r25 = FLD<unsigned long>(buf, 0x18);
    HIST_AT(buf)->Reset();
    memset(dst, 0, n * FLD<unsigned short>(self, 0x1e0));
    buf = (char*)FLD<void*>(self, 0x234);
    if (FLD<unsigned long>(buf, 0x10) != 0) {
        HIST_AT(buf)->AddCluster(0, 0, 0);
        ps = vf39();
        buf = (char*)FLD<void*>(self, 0x234);
        FLD<unsigned long>(buf, 8) = (FLD<unsigned long>(buf, 8) + n) % ps;
        return 1;
    }
    if (FLD<long>(self, 0x210) == 0) goto L_6D24;
    r30 = 0;
    r18 = 0xe;
L_6A60:
    r17 = self + r26 * 4;
    r20 = r28 * 8;
    goto L_6CC8;

L_6A70:
    if (FLD<long>(self, 0x238) != 0) return 0;
    ent = (char*)FLD<void*>(r17, 0x1fc) + r20;
    r16 = (char*)FLD<void*>(ent, 0);
    if (r16 == 0) goto L_6B50;
    cnt = FLD<unsigned short>(self, 0x1e0);
    fr = FLD<unsigned long>(ent, 4) / cnt;
    if (r27 >= fr) goto L_6CA0;
    r15 = n - r29;
    rem = fr - r27;
    if (rem < r15) r15 = rem;
    off = r29 * cnt;
    r19 = fn_801BD22C(r16, dst + off, r27, r15, 1, flag);
    if (flag != 0 && r19 < r15) {
        memset(dst, 0, n);
        buf = (char*)FLD<void*>(self, 0x234);
        HIST_AT(buf)->Reset();
        return 0;
    }
    res = fn_801E7214(self, r27);
    buf = (char*)FLD<void*>(self, 0x234);
    HIST_AT(buf)->AddCluster(r29, res, (const SLib_file*)r16);
    r27 += r19;
    r29 += r19;
    goto L_6CA0;

L_6B50:
    len = FLD<unsigned long>(ent, 4);
    if (len == 0) goto L_6BCC;
    cnt = FLD<unsigned short>(self, 0x1e0);
    fr = len / cnt;
    if (FLD<unsigned short>(FLD<void*>(FLD<void*>(self, 0xc), 8), 0x40) == 0x5050) {
        fr = ((fr >> 1) / 0xe) << 3;
    }
    fr &= ~7ul;
    if (r27 >= fr) goto L_6CA0;
    r15 = n - r29;
    rem = fr - r27;
    if (rem < r15) r15 = rem;
    buf = (char*)FLD<void*>(self, 0x234);
    HIST_AT(buf)->AddCluster(r29, 0, 0);
    r27 += r15;
    r29 += r15;
    goto L_6CA0;

L_6BCC:
    r19 = fn_801E0540(FLD<void*>(FLD<void*>(self, 0x230), 0));
    buf = (char*)FLD<void*>(self, 0x234);
    FLD<unsigned long>(buf, 0x10) = FLD<unsigned long>(buf, 8) + r29;
    b10 = FLD<unsigned long>(buf, 0x10);
    if (r19 < b10) {
        f = (float)b10 - (float)r19;
    } else {
        f = (float)vf39() - ((float)r19 - (float)b10);
    }
    FLD<long>(buf, 0x14) = (long)f;
    FLD<unsigned long>(buf, 0x10) = r19 | 0x80000000ul;
    HIST_AT(buf)->AddCluster(r29, 0, 0);
    r29 = n;

L_6CA0:
    if (FLD<long>(self, 0x238) != 0) return 0;
    if (r29 < n) {
        r28++;
        r20 += 8;
        r27 = 0;
    } else {
        goto L_6CD4;
    }
L_6CC8:
    if (r28 < FLD<unsigned long>(r17, 0x204)) goto L_6A70;
L_6CD4:
    if (r29 < n) {
        r26 = 1 - r26;
        r30++;
        r28 = 0;
        if (r30 < 2) goto L_6A60;
    }
L_6CF0:
    goto L_7004;

L_6D24:
    if (FLD<long>(self, 0x238) != 0) return 0;
    r17 = 0;
    cnt = FLD<unsigned short>(self, 0x1e0);
    r19 = 0;
    total = ((SLib_wave*)FLD<void*>(FLD<void*>(self, 0xc), 8))->u32_GetDataBufferSize() / cnt;
    if (r25 + n < total) goto L_6EDC;
    pos = r25;
    r18 = total - r25;
    if (FLD<unsigned long>(self, 0x10) != 0) {
        r19 = n - r18;
        r25 = r19;
        res = fn_801E7214(self, pos);
        buf = (char*)FLD<void*>(self, 0x234);
        HIST_AT(buf)->AddCluster(0, res, (const SLib_file*)FLD<void*>(self, 0xc));
        res = fn_801E7214(self, 0);
        buf = (char*)FLD<void*>(self, 0x234);
        HIST_AT(buf)->AddCluster(r18, res, (const SLib_file*)FLD<void*>(self, 0xc));
        goto L_6F10;
    }
    r25 += r18;
    r20 = fn_801E0540(FLD<void*>(FLD<void*>(self, 0x230), 0));
    buf = (char*)FLD<void*>(self, 0x234);
    FLD<unsigned long>(buf, 0x10) = r18 + FLD<unsigned long>(buf, 8);
    b10 = FLD<unsigned long>(buf, 0x10);
    if (r20 > b10) {
        f = (float)vf39() - ((float)r20 - (float)b10);
    } else {
        f = (float)b10 - (float)r20;
    }
    FLD<long>(buf, 0x14) = (long)f;
    FLD<unsigned long>(buf, 0x10) = r20 | 0x80000000ul;
    res = fn_801E7214(self, pos);
    buf = (char*)FLD<void*>(self, 0x234);
    HIST_AT(buf)->AddCluster(0, res, (const SLib_file*)FLD<void*>(self, 0xc));
    buf = (char*)FLD<void*>(self, 0x234);
    HIST_AT(buf)->AddCluster(r18, 0, 0);
    goto L_6F10;

L_6EDC:
    pos = r25;
    r18 = n;
    r25 += n;
    res = fn_801E7214(self, pos);
    buf = (char*)FLD<void*>(self, 0x234);
    HIST_AT(buf)->AddCluster(0, res, (const SLib_file*)FLD<void*>(self, 0xc));

L_6F10:
    if (FLD<long>(self, 0x238) != 0) return 0;
    f3 = fn_801BD22C(FLD<void*>(self, 0xc), dst, pos, r18, 1, flag);
    if (flag != 0 && f3 < r18) {
        memset(dst, 0, n);
        buf = (char*)FLD<void*>(self, 0x234);
        HIST_AT(buf)->Reset();
        buf = (char*)FLD<void*>(self, 0x234);
        FLD<unsigned long>(buf, 0x14) = 0;
        buf = (char*)FLD<void*>(self, 0x234);
        FLD<unsigned long>(buf, 0x10) = 0;
        return 0;
    }
    if (r19 != 0) {
        if (FLD<long>(self, 0x238) != 0) return 0;
        cnt = FLD<unsigned short>(self, 0x1e0);
        f3 = fn_801BD22C(FLD<void*>(self, 0xc), dst + r18 * cnt, 0, r19, 1, flag);
        if (flag != 0 && f3 < r19) {
            memset(dst, 0, n);
            buf = (char*)FLD<void*>(self, 0x234);
            HIST_AT(buf)->Reset();
            return 0;
        }
    }

L_7004:
    buf = (char*)FLD<void*>(self, 0x234);
    ps = vf39();
    buf = (char*)FLD<void*>(self, 0x234);
    FLD<unsigned long>(buf, 8) = (FLD<unsigned long>(buf, 8) + n) % ps;

    FLD<unsigned long>(self, 0x218) = r28;
    buf = (char*)FLD<void*>(self, 0x234);
    FLD<unsigned long>(self, 0x21c) = r27;
    FLD<unsigned long>(self, 0x20c) = r26;
    FLD<unsigned long>(buf, 0x18) = r25;
    return 1;
}

// ---------------------------------------------------------------------------------------------------------------
// SetLoop / ShutDown
// ---------------------------------------------------------------------------------------------------------------

// NONMATCHING: 94% register allocation of the loop differs
void SLib_instance_S::SetLoop() const {
    void* base = FLD<void*>(this, 0x230);
    if (FLD<long>(base, 0) == 0) return;
    if (FLD<unsigned short>(base, 0x2c) != 0) return;
    unsigned long off = 0;
    for (unsigned long i = 0; i < FLD<unsigned short>(this, 0x1e0); i++) {
        unsigned long end = FLD<unsigned long>(FLD<void*>(this, 0x230), off + 0x30);
        unsigned long addr = ((end - 2) >> 1) + 0x80000000u;
        unsigned short loop[3];
        loop[0] = *(unsigned char*)addr;
        loop[1] = 0;
        loop[2] = 0;
        void* vox = FLD<void*>(FLD<void*>(this, 0x230), off);
        if (vox) AXSetVoiceAdpcmLoop(vox, loop);
        off += 0x58;
    }
}

// NONMATCHING: 99% loop counter registers (i/off) swapped
void SLib_instance_S::ShutDown() const {
    if (!FLD<void*>(this, 0x230)) return;
    unsigned long off = 0;
    for (unsigned long i = 0; i < FLD<unsigned short>(this, 0x1e0); i++) {
        char* rec = (char*)FLD<void*>(this, 0x230) + off;
        if (FLD<void*>(rec, 0)) {
            fn_80371690(FLD<void*>(rec, 0), -904);
            fn_80371420(FLD<void*>(rec, 0), -904);
            fn_80371470(FLD<void*>(rec, 0), -904);
            fn_803714C0(FLD<void*>(rec, 0), -904);
            fn_80371510(FLD<void*>(rec, 0), -904);
            void* rmt = FLD<void*>(rec, 0x4c);
            if (rmt) {
                MIXRmtSetVolumes(FLD<void*>(rec, 0), FLD<long>(rmt, 0), -904, -904, -904, -904, -904, -904, -904, -904);
                AXSetVoiceRmtOn(FLD<void*>(rec, 0), 0);
            }
            AXSetVoiceState(FLD<void*>(rec, 0), 0);
        }
        off += 0x58;
    }
}

// ---------------------------------------------------------------------------------------------------------------
// fn_801E7214 / fn_801E7258
// ---------------------------------------------------------------------------------------------------------------

extern "C" unsigned long fn_801E7214(void* self, unsigned long n) {
    unsigned short m = FLD<unsigned short>(FLD<void*>(self, 0x230), 0x2c);
    if (m == 0) return ((n >> 3) * 14) & 0x7fffffff;
    if (m == 0xa) return n >> 1;
    return m == 0x19 ? n : 0;
}

extern "C" void fn_801E7258(void* self) {
    SLib_instance_S* s = (SLib_instance_S*)self;
    s->vf4();
    for (unsigned long i = 0; i < FLD<unsigned short>(self, 0x1e0); i++) {
        SLib_Ax_ReleaseVoice((SLib_instance_S::tt_Resource*)((char*)FLD<void*>(self, 0x230) + 0x58 * i));
    }
}

// ---------------------------------------------------------------------------------------------------------------
// SLib_stream_S module init / reinit / request list
// ---------------------------------------------------------------------------------------------------------------

// NONMATCHING: 76% allocation sequence and thread-create branch layout differ
// NONMATCHING: 89% size temp / heap reload ordering differs
void SLib_stream_S::ModuleInit() {
    lbl_8054E038[0] = 0;
    lbl_8054E038[1] = 0;
    lbl_8054E058 = 0;
    char* base = lbl_804C1078;
    OSCreateAlarm(base + 0x340);
    fn_80024D18(base);
    long n = FLD<long>(lbl_8054E004, 0xa00) * 2;
    lbl_8054E044 = n;
    unsigned long size = n * 4;
    void* p0 = fn_800400DC(lbl_804A807C, size, FLD<unsigned long>(fn_80007368(lbl_804A807C), 0x24));
    lbl_8054E038[0] = p0;
    memset(p0, 0, lbl_8054E044 * 4);
    void* p1 = fn_800400DC(lbl_804A807C, lbl_8054E044 * 4, FLD<unsigned long>(fn_80007368(lbl_804A807C), 0x24));
    lbl_8054E038[1] = p1;
    memset(p1, 0, lbl_8054E044 * 4);
    lbl_8054E054 = fn_800401B0(lbl_804A807C, 0xa000, 0x20, 0x11);
    fn_802CAE00(base + 0x330, -1);
    void* thr = fn_800400DC(lbl_804A807C, 0x64, FLD<unsigned long>(fn_80007368(lbl_804A807C), 0x24));
    if (thr) {
        thr = fn_80024A9C(thr, base + 0x18, lbl_8054E054, (void*)fn_801E778C, lbl_8054FCC0, 0, 8, 0xa000, 0);
    }
    lbl_8054E050 = thr;
    lbl_8054E04C = 1;
}

void SLib_stream_S::ModuleReInit() {
    if (lbl_8054E04C == 0) return;
    lbl_8054E044 = FLD<long>(lbl_8054E004, 0xa00) * 2;
    lbl_8054E038[0] = fn_800404E8(lbl_804A807C, lbl_8054E038[0], lbl_8054E044 * 4);
    memset(lbl_8054E038[0], 0, lbl_8054E044 * 4);
    lbl_8054E038[1] = fn_800404E8(lbl_804A807C, lbl_8054E038[1], lbl_8054E044 * 4);
    memset(lbl_8054E038[1], 0, lbl_8054E044 * 4);
}

extern "C" void fn_801E7498() {
    if (lbl_8054E04C == 0) return;
    fn_802C2A30(lbl_804C13B8);
    fn_800403C4(lbl_804A807C, lbl_8054E038[0]);
    lbl_8054E038[0] = 0;
    fn_800403C4(lbl_804A807C, lbl_8054E038[1]);
    lbl_8054E038[1] = 0;
    fn_80024D1C(lbl_804C1078);
    if (lbl_8054E050) {
        fn_80024C10(lbl_8054E050, 1);
        lbl_8054E050 = 0;
    }
    if (lbl_8054E054) {
        fn_800403C4(lbl_804A807C, lbl_8054E054);
    }
    lbl_8054E054 = 0;
    lbl_8054E04C = 0;
}

// NONMATCHING: 96% register allocation differs
void** SLib_stream_S::apo_SwapRequestList(unsigned long* out) {
    fn_80024D20(lbl_804C1078);
    *out = lbl_8054E048;
    long nw = 1 - lbl_8054E040;
    lbl_8054E040 = nw;
    lbl_8054E048 = 0;
    memset(lbl_8054E038[nw], 0, lbl_8054E044 * 4);
    fn_80024D24(lbl_804C1078);
    return (void**)lbl_8054E038[1 - nw];
}

// NONMATCHING: 86% list scan loop layout and register use differ
void SLib_stream_S::RegisterRequest() {
    if (FLD<long>(this, 0x238) != 0) return;
    if ((unsigned long)lbl_8054E048 >= FLD<unsigned long>(lbl_8054E004, 0xa00)) return;
    fn_80024D20(lbl_804C1078);
    unsigned long cnt = lbl_8054E048;
    void** list = (void**)lbl_8054E038[lbl_8054E040];
    for (unsigned long i = 0; i < cnt; i++) {
        if (list[i] == this) {
            fn_80024D24(lbl_804C1078);
            return;
        }
    }
    list[cnt] = this;
    lbl_8054E048 = cnt + 1;
    FLD<long>(this, 0x240) += 1;
    fn_80024D24(lbl_804C1078);
}

// NONMATCHING: 99% loop counter/stack allocation differs
void SLib_stream_S::UnregisterRequest() {
    fn_80024D20(lbl_804C1078);
    unsigned long cnt = lbl_8054E048;
    void** list = (void**)lbl_8054E038[lbl_8054E040];
    for (unsigned long i = 0; i < cnt; i++) {
        if (list[i] == this) {
            FLD<long>(this, 0x240) -= 1;
            void** l = (void**)lbl_8054E038[lbl_8054E040];
            fn_802AB9F8(&l[i], &l[i + 1], (lbl_8054E048 - 1 - i) * 4);
            lbl_8054E048 = lbl_8054E048 - 1;
            ((void**)lbl_8054E038[lbl_8054E040])[lbl_8054E048] = 0;
            break;
        }
    }
    fn_80024D24(lbl_804C1078);
}

void SLib_stream_S::TimeOutAlarmHandler(OSAlarm* a, OSContext* c) {
    fn_802CAED0(lbl_804C13A8);
}

// NONMATCHING: 92% loop shape and register allocation of the thread body differ
extern "C" void fn_801E778C(void* arg) {
    char* base = lbl_804C1078;
    ((MEM_Manager_Concrete_WII*)lbl_804A807C)->RegisterThread();
    {
        register unsigned long q2 = 4;
        q2 |= 0x00040000;
        asm { mtspr GQR2, q2 }
        register unsigned long q3 = 5;
        q3 |= 0x00050000;
        asm { mtspr GQR3, q3 }
        register unsigned long q4 = 6;
        q4 |= 0x00060000;
        asm { mtspr GQR4, q4 }
        register unsigned long q5 = 7;
        q5 |= 0x00070000;
        asm { mtspr GQR5, q5 }
        register unsigned long q6 = 0x0F070F07;
        asm { mtspr GQR6, q6 }
    }
    if (lbl_8054E05C == 0) fn_801BCDBC();
    for (;;) {
        do {
            fn_802CAE60(base + 0x330);
        } while (lbl_8054E04C == 0);
        fn_802C2A30(base + 0x340);
        unsigned long count = 0;
        void** list = SLib_stream_S::apo_SwapRequestList(&count);
        if (count != 0) {
            if (lbl_8054E05C == 0) {
                lbl_8054E05C = 1;
                ((SLib_instance*)lbl_8054DD80)->vf26();
                SLib_stream_S::b_HasValidAccess((SLib_stream_S*)list[0]);
            }
            for (unsigned long j = 0; j < count;) {
                SLib_stream_S* s = (SLib_stream_S*)list[j];
                if (s) {
                    ((SLib_instance*)s)->vf37();
                    fn_80024D20(base);
                    FLD<long>(s, 0x240) -= 1;
                    list[j] = 0;
                    fn_80024D24(base);
                }
                j++;
                if (lbl_8054E058 != 0) {
                    lbl_8054E058 = 0;
                    for (unsigned long k = j; k < count; k++) {
                        SLib_stream_S* t = (SLib_stream_S*)list[k];
                        if (FLD<long>(t, 0x238) != 0) {
                            fn_80024D20(base);
                            FLD<long>(t, 0x240) -= 1;
                            list[k] = 0;
                            fn_80024D24(base);
                        }
                    }
                }
            }
        }
        unsigned long ticks = ((*(unsigned long*)0x800000F8) >> 2) / 1000 * 100;
        OSSetAlarm(base + 0x340, (unsigned long long)ticks, (void (*)(void*, void*))SLib_stream_S::TimeOutAlarmHandler);
    }
}

// fn_801E7958: SLib_stream_S constructor body (inferred name SLib_stream_S::SLib_stream_S()).
// NONMATCHING: 93% store order around the vptr differs
extern "C" void fn_801E7958(void* self) {
    __ct__15SLib_instance_SFv(self);
    FLD<void*>(self, 0x23c) = 0;
    FLD<void*>(self, 0x240) = 0;
    FLD<void*>(self, 0x244) = 0;
    *(void**)self = (void*)lbl_80450088;
    FLD<void*>(self, 0x248) = 0;
}
