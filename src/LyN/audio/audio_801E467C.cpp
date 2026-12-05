// SLib sound library: SLib_instance_S (resources, stream list, channel updates), engine 0x801E467C-0x801E614C (packet D0319).
// Layout: SLib_instance_S derives SLib_instance (vtable only, slot 8+4*i). tt_Resource is 0x58 bytes, RMT resource 0x30 bytes.
#include "LyN/lyn.h"

class SLib;
class SLib_S;
class SLib_file;
class SLib_instance;
class SLib_instance_S;

struct SLib_strm_ {                       // SLib_instance_S+0x234: stream state
    long state;                           // 0x00
    unsigned long u4;                     // 0x04
    char p8[4];
    long unkC;                            // 0x0C
    long unk10;                           // 0x10
    long unk14;                           // 0x14
    char p18[4];
    unsigned long unk1C;                  // 0x1C
};

struct SLib_snd_ {                        // SLib_dat_+0x08
    char p0[0x40];
    unsigned short unk40;
    char p42[2];
    unsigned long unk44;
};
struct SLib_dat_ {                        // SLib_instance_S+0x0C
    char p0[4];
    unsigned short unk4;
    char p6[2];
    SLib_snd_* unk8;
};

struct SLib_voice_ {                      // AX voice (only the fields read here)
    char p0[0x38];
    unsigned short unk38;
    char p3A[0x68];
    unsigned short unkA2;
    char pA4[0x2A];
    unsigned short unkCE;
    unsigned short unkD0;
    char pD2[0x18];
    unsigned short unkEA;
    char pEC[8];
    unsigned short unkF4;
    unsigned short unkF6;
    unsigned short unkF8;
    unsigned short unkFA;
    unsigned short unkFC;
    char pFE[0x3E];
    unsigned short unk13C;
    char p13E[8];
    unsigned short unk146;
    unsigned short unk148;
    unsigned short unk14A;
    unsigned short unk14C;
    unsigned short unk14E;
};

// RMT (mixer) resource, pointed to by tt_Resource.unk4C (0x30 bytes)
struct SLib_rmt_ {
    unsigned long unk0;                   // pre/post-fader bit mask
    long fader[4];                        // 0x04
    long aux[4];                          // 0x14
    unsigned short iir[6];                // 0x24 (iir[0] = filter type, iir[1..5] = coefficients)
};

struct SLib_entry_ {                      // SLib_instance_S+0x224, stride 0xB8
    long unk0;                            // resource index
    unsigned long unk4;                   // flags
    long unk8;
    char pC[4];
    float unk10;
    char p14[0xC];
    float unk20;
    char p24[0x34];
    long unk58[5];                        // copied into the update block (0x14 bytes)
    char p6C[0x4C];
};

extern char lbl_804A807C[0x480];          // engine heap (fn_800403C4 = free)
extern void* lbl_804C0E78[0x80];          // active stream list
extern char lbl_804C13A8[];               // stream service object
extern long lbl_8054E028;                 // initialised flag
extern unsigned long lbl_8054E02C;        // stream count
extern char lbl_8044FFD0[];               // vtable of SLib_instance_S
extern void (*lbl_8054E030)(void*, long, long, long*, long*, float, float);
extern float lbl_8054F078;
extern float lbl_8054F0DC;
extern float lbl_8054F258;
extern float lbl_8054F270;
extern float lbl_8054FCB0;
extern float lbl_8054FCB4;
extern float lbl_8054FCB8;

extern "C" void fn_801C50C4();
extern "C" void fn_801C4968();
extern "C" void fn_801C4B94(void*, long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_8001CBD8(void*, long);
extern "C" void* __construct_new_array(void* base, void* ctor, void* dtor, unsigned long size, unsigned long count);
extern "C" void fn_802CAED0(void*);
extern "C" void fn_801E7498();
extern "C" unsigned long fn_801E0540();
extern "C" long fn_802733E8();
extern "C" long fn_801D2068(void*, unsigned long*);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void MIXRmtSetVolumes(void* voice, long rmt, long a, long b, long c, long d, long e, long f, long g, long h);
extern "C" void MIXRmtSetFader(void*, unsigned long, long);
extern "C" void MIXRmtSetAux(void*, unsigned long, long);
extern "C" void MIXRmtAuxPreFader(void*, unsigned long);
extern "C" void MIXRmtAuxPostFader(void*, unsigned long);
extern "C" long MIXRmtAuxIsPostFader(void*, unsigned long);
extern "C" long MIXRmtGetAux(void*, unsigned long);
extern "C" long fn_80372F70(void*, unsigned long);
extern "C" void AXSetVoiceSrcRatio(void*, float);
extern "C" void AXSetVoiceCurrentAddr(void*, long);
extern "C" void AXSetVoiceRmtOn(void*, long);
extern "C" void AXSetVoiceRmtIIR(void*, unsigned short*);
extern "C" void AXSetVoiceRmtIIRCoefs(void*, ...);
extern "C" void AXSetVoiceBiquad(unsigned short*);
extern "C" void AXSetVoiceBiquadCoefs(unsigned short, unsigned short, unsigned short, unsigned short, unsigned short);
extern "C" void Speaker_SignalUser(long);
extern "C" void fn_80371420(void*, long);
extern "C" void fn_80371470(void*, long);
extern "C" void fn_803714C0(void*, long);
extern "C" void fn_80371510(void*, long);
extern "C" void fn_80371570(void*, long);
extern "C" void fn_80371600(void*, long);
extern "C" void fn_80371690(void*, long);
extern "C" long fn_80371450(void*);
extern "C" long fn_803714A0(void*);
extern "C" long fn_803714F0(void*);
extern "C" long fn_80371540(void*);
extern "C" long fn_803715E0(void*);
extern "C" long fn_80371670(void*);
extern "C" long fn_803716C0(void*);
template <class T> void SLib_Clamp(T&, T, T);

// Virtual-call views: slot at 8 + 4*i, one declaration per slot (never defined here)
class SLib {
public:
    virtual void v_08(); virtual void v_0C(); virtual void v_10(); virtual void v_14();
    virtual void v_18(); virtual void v_1C(); virtual void v_20(); virtual void v_24();
    virtual void v_28(); virtual void v_2C(); virtual void v_30(); virtual void v_34();
    virtual void v_38(); virtual void v_3C(); virtual void v_40(); virtual void v_44();
    virtual void v_48();
};

class SLib_stream_S {
public:
    static void ModuleInit();
    static void ModuleReInit();
};

class SLib_instance {
public:
    virtual void v_08(); virtual void v_0C(); virtual void v_10(); virtual void v_14();
    virtual void v_18(); virtual void v_1C(); virtual void v_20(); virtual void v_24();
    virtual void v_28(); virtual void v_2C(); virtual void v_30(); virtual void v_34();
    virtual void v_38(); virtual void v_3C(); virtual void v_40(); virtual void v_44();
    virtual void v_48(); virtual void v_4C(); virtual void v_50(); virtual void v_54();
    virtual void v_58(); virtual void v_5C(); virtual void v_60(); virtual void v_64();
    virtual void v_68(); virtual void v_6C(); virtual void v_70(); virtual void v_74();
    virtual void v_78(); virtual void v_7C(); virtual void v_80(); virtual void v_84();
    virtual void v_88(); virtual void v_8C(); virtual void v_90(); virtual void v_94();
    virtual void v_98(); virtual void v_9C(); virtual unsigned long v_A0(); virtual unsigned long v_A4();
    virtual void v_A8(); virtual void v_AC(); virtual unsigned long v_B0(); virtual void v_B4();

    void UpdateOutput(const SLib*);
    void CalcVolume(long*, long, long);
    void CalcPan(float*, float, float, float);
    unsigned long u_GetAverageDataRate() const;
};

class SLib_instance_S : public SLib_instance {
public:
    struct tt_Resource {                  // 0x58 bytes, array at +0x230
        void* unk0;                       // voice
        unsigned long unk4;               // dirty flags
        long unk8;
        long unkC;
        long unk10;
        long unk14;
        long unk18;
        long unk1C;
        long unk20;
        unsigned long unk24;
        float unk28;
        unsigned short unk2C;
        unsigned short unk2E;
        unsigned long unk30;
        unsigned long unk34;
        unsigned long unk38;
        unsigned long unk3C;
        unsigned short unk40;
        unsigned short unk42;
        unsigned short unk44;
        unsigned short unk46;
        unsigned short unk48;
        unsigned short unk4A;
        SLib_rmt_* unk4C;                 // RMT resource
        unsigned long unk50;              // stream state
        unsigned long unk54;              // stream position
    };

    static void ModuleInit();
    static void StreamingProc(SLib_S*);
    void StreamRegister(unsigned long);
    void StreamUnregister();
    long b_PrivCreate(SLib*, const SLib_file*);
    static void NewRmtResource(tt_Resource*);
    static void DeleteRmtResource(tt_Resource*);
    static void GetParametersFromHW(tt_Resource*);
    static void SendParametersToHW(tt_Resource*);
    static void SetRmtVolume(tt_Resource*, const long*);
    static void SetRmtAuxSend(tt_Resource*, const long*);
    static void SetRmtFilter(tt_Resource*, unsigned long);
    static void SetVolume(tt_Resource*, long);
    static void SetPan(tt_Resource*, float);
    static void SetSPan(tt_Resource*, float);
    void SetFrequency(long) const;
    void UpdateCurrData(const SLib*);
    static void Post_UpdateChannel(tt_Resource*, long, unsigned long, const long*, const long*);
    static void DPL2_UpdateChannel(tt_Resource*, long, unsigned long, float, float, const long*, const long*);
    static void Stereo_UpdateChannel(tt_Resource*, long, unsigned long, float, float, const long*, const long*);

    // members at their engine offsets (the vtable pointer sits at 0x00 in SLib_instance)
    struct SLib_mix_ {
        char p0[0x9D4];
        float f9D4;
    }* unk4;
    unsigned long unk8;
    SLib_dat_* unkC;
    long unk10;
    char p14[0xC];
    char p20[0x14];
    long unk34[3];
    char p40[4];
    long unk44;
    char p48[0x14];
    long unk5C[3];
    char p68[4];
    float unk6C;
    float unk70;
    float unk74;
    long unk78;
    long unk7C;
    char p80[0x14];
    long unk94[3];
    char pA0[4];
    float unkA4;
    float unkA8;
    float unkAC;
    float unkB0;
    float unkB4;
    char pB8[0x1C];
    unsigned long unkD4;
    char pD8[0x108];
    unsigned short unk1E0;
    char p1E2[0x2E];
    long unk210;
    char p214[0xC];
    unsigned long unk220;
    char* unk224;
    char p228[8];
    tt_Resource* unk230;
    SLib_strm_* unk234;
    long unk238;
};

void SLib_Ax_ReleaseVoice(SLib_instance_S::tt_Resource*);

// ---- 0x801E467C / 0x801E468C: virtual tail calls (slots 0x3C and 0x38)
extern "C" void fn_801E467C(void* arg0) { ((SLib_instance*)arg0)->v_3C(); }
extern "C" void fn_801E468C(void* arg0) { ((SLib_instance*)arg0)->v_38(); }

// ---- 0x801E469C
void SLib_instance_S::ModuleInit() {
    memset(lbl_804C0E78, 0, 0x200);
    lbl_8054E02C = 0;
    SLib_stream_S::ModuleInit();
    lbl_8054E028 = 1;
}

extern "C" void fn_801E46E0() { SLib_stream_S::ModuleReInit(); }
extern "C" void fn_801E46E4() { fn_801E7498(); }

// ---- 0x801E46E8
void SLib_instance_S::StreamingProc(SLib_S*) {
    if (lbl_8054E028 != 0) {
        for (unsigned long i = 0; i < lbl_8054E02C; i++) {
            ((SLib_instance*)lbl_804C0E78[i])->v_9C();
        }
        fn_802CAED0(lbl_804C13A8);
    }
}

// ---- 0x801E4760
// NONMATCHING: 97.8% register allocation in the stream-slot store
void SLib_instance_S::StreamRegister(unsigned long arg1) {
    SLib_strm_* st = unk234;
    if (st->state == 0 && arg1 == 1 && unk210 != 0) {
        unsigned long n = lbl_8054E02C + 1;
        if (n < 0x80) {
            lbl_804C0E78[lbl_8054E02C] = this;
            lbl_8054E02C = n;
            st->state = (long)arg1;
        }
    }
}

// ---- 0x801E47B0
// NONMATCHING: 94.1% loop reads the count into CTR (bdnz) differently; block order differs
void SLib_instance_S::StreamUnregister() {
    SLib_strm_* st = unk234;
    if (st == 0) return;
    if (st->state == 0) return;
    if ((unsigned long)st->state != 1) return;
    unsigned long count = lbl_8054E02C;
    for (unsigned long i = 0; i < count; i++) {
        if (lbl_804C0E78[i] == this) {
            lbl_804C0E78[i] = lbl_804C0E78[count - 1];
            lbl_804C0E78[count - 1] = 0;
            lbl_8054E02C -= 1;
            unk234->state = 0;
            return;
        }
    }
}

// ---- 0x801E483C
extern "C" void* __ct__15SLib_instance_SFv(void* arg0) {
    fn_801C4968();
    *(void**)arg0 = lbl_8044FFD0;
    ((SLib_instance_S*)arg0)->unk230 = 0;
    ((SLib_instance_S*)arg0)->unk234 = 0;
    ((SLib_instance_S*)arg0)->unk238 = 0;
    return arg0;
}

// ---- 0x801E4888
extern "C" void* __dt__15SLib_instance_SFv(void* arg0, short arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = lbl_8044FFD0;
        SLib_instance_S* self = (SLib_instance_S*)arg0;
        if (self->unk230 != 0) {
            unsigned short count = (self->unkC != 0) ? self->unk1E0 : 0;
            unsigned long i = 0;
            long off = 0;
            while (i < count) {
                SLib_Ax_ReleaseVoice((SLib_instance_S::tt_Resource*)((char*)self->unk230 + off));
                if (((SLib_instance_S::tt_Resource*)((char*)self->unk230 + off))->unk4C != 0) {
                    SLib_instance_S::DeleteRmtResource((SLib_instance_S::tt_Resource*)((char*)self->unk230 + off));
                }
                i += 1;
                off += 0x58;
            }
            if (self->unk230 != 0) {
                fn_800403C4(lbl_804A807C, (char*)self->unk230 - 0x10);
            }
        }
        self->unk230 = 0;
        fn_801C4B94(arg0, 0);
        if (arg1 > 0) {
            fn_800403C4(lbl_804A807C, arg0);
        }
    }
    return arg0;
}

// ---- 0x801E497C
// NONMATCHING: 95.3% float constants and temp order in the per-voice init; register allocation
long SLib_instance_S::b_PrivCreate(SLib*, const SLib_file*) {
    SLib_dat_* d = unkC;
    SLib_snd_* snd = d->unk8;
    if (snd == 0) return 0;
    unsigned long var17 = 0xA;
    unsigned short n = unk1E0;
    if (snd->unk40 == 0x5050) var17 = 0;
    unsigned long sp8;
    unsigned long var19;
    unsigned long var0;
    if (d->unk4 == 1) {
        var19 = (unsigned long)fn_801D2068(snd, &sp8) + 0x80000000;
        var0 = sp8 / n;
    } else {
        var0 = 0x9F00;
        sp8 = 0x9F00;
        var19 = unk234->unk1C + 0x80000000;
    }
    unsigned long var19_2;
    long var18;
    if (var17 == 0xA) {
        unsigned long t0 = var0 >> 1;
        var19_2 = var19 >> 1;
        sp8 = t0;
        var18 = (long)((var19_2 + t0) - 1);
    } else {
        unsigned long t0 = var0 * 2;
        unsigned long t19 = var19 * 2;
        sp8 = t0;
        var18 = (long)((t19 + t0) - 1);
        var19_2 = t19 + 2;
    }
    unk230 = (tt_Resource*)__construct_new_array(fn_8001CBD8(lbl_804A807C, (n * 0x58) + 0x10), 0, 0, 0x58, n);
    unsigned long var20 = 0;
    long off = 0;
    float f30 = lbl_8054FCB4;
    float f31 = lbl_8054FCB0;
    while (var20 < n) {
        ((tt_Resource*)((char*)unk230 + off))->unk0 = 0;
        ((tt_Resource*)((char*)unk230 + off))->unk4 = 0x1FF;
        ((tt_Resource*)((char*)unk230 + off))->unk8 = 0;
        ((tt_Resource*)((char*)unk230 + off))->unkC = -0x388;
        ((tt_Resource*)((char*)unk230 + off))->unk10 = -0x388;
        ((tt_Resource*)((char*)unk230 + off))->unk14 = -0x388;
        ((tt_Resource*)((char*)unk230 + off))->unk18 = 0x40;
        ((tt_Resource*)((char*)unk230 + off))->unk1C = 0x7F;
        ((tt_Resource*)((char*)unk230 + off))->unk20 = -0x388;
        ((tt_Resource*)((char*)unk230 + off))->unk2C = (unsigned short)var17;
        unsigned long t4 = unkC->unk4 - 1;
        ((tt_Resource*)((char*)unk230 + off))->unk2E = (unsigned short)(t4 != 0);
        ((tt_Resource*)((char*)unk230 + off))->unk30 = var19_2;
        ((tt_Resource*)((char*)unk230 + off))->unk34 = (unsigned long)var18;
        ((tt_Resource*)((char*)unk230 + off))->unk38 = var19_2;
        unsigned long v24 = (unsigned long)(f31 * ((float)unkC->unk8->unk44 / f30));
        var20 += 1;
        ((tt_Resource*)((char*)unk230 + off))->unk24 = v24;
        ((tt_Resource*)((char*)unk230 + off))->unk28 = (float)((float)unkC->unk8->unk44 / f30);
        ((tt_Resource*)((char*)unk230 + off))->unk40 = 0;
        ((tt_Resource*)((char*)unk230 + off))->unk42 = 0x35;
        ((tt_Resource*)((char*)unk230 + off))->unk44 = 0x69;
        ((tt_Resource*)((char*)unk230 + off))->unk46 = 0x35;
        ((tt_Resource*)((char*)unk230 + off))->unk48 = 0x76C7;
        ((tt_Resource*)((char*)unk230 + off))->unk4A = 0xC85A;
        ((tt_Resource*)((char*)unk230 + off))->unk3C = 0;
        ((tt_Resource*)((char*)unk230 + off))->unk4C = 0;
        var19_2 += sp8;
        var18 += sp8;
        off += 0x58;
    }
    return 1;
}

// ---- 0x801E4C9C
void SLib_instance_S::NewRmtResource(tt_Resource* r) {
    SLib_rmt_* p = (SLib_rmt_*)fn_8001CBD8(lbl_804A807C, 0x30);
    r->unk4C = p;
    p->unk0 = 1;
    r->unk4C->fader[0] = -0x388;
    r->unk4C->fader[1] = -0x388;
    r->unk4C->fader[2] = -0x388;
    r->unk4C->fader[3] = -0x388;
    r->unk4C->aux[0] = -0x388;
    r->unk4C->aux[1] = -0x388;
    r->unk4C->aux[2] = -0x388;
    r->unk4C->aux[3] = -0x388;
    r->unk4C->iir[0] = 0;
    r->unk4C->iir[1] = 0xC59;
    r->unk4C->iir[2] = 0x18B3;
    r->unk4C->iir[3] = 0xC59;
    r->unk4C->iir[4] = 0x1EEE;
    r->unk4C->iir[5] = 0xECBF;
    r->unk4 = r->unk4 | 0x80000;
}

// ---- 0x801E4D78
void SLib_instance_S::DeleteRmtResource(tt_Resource* r) {
    fn_800403C4(lbl_804A807C, r->unk4C);
    r->unk4 = r->unk4 | 0x80000;
}

// ---- 0x801E4DBC
// NONMATCHING: 95.4% voice-field copies order differs; 744 vs 740 bytes
void SLib_instance_S::GetParametersFromHW(tt_Resource* r) {
    void* v = r->unk0;
    if (v == 0) return;
    if ((r->unk4 & 0x40) == 0) r->unk20 = fn_803716C0(v);
    if ((r->unk4 & 1) == 0) r->unk8 = fn_80371450(r->unk0);
    if ((r->unk4 & 0x10) == 0) r->unk18 = fn_803715E0(r->unk0);
    if ((r->unk4 & 0x20) == 0) r->unk1C = fn_80371670(r->unk0);
    if ((r->unk4 & 2) == 0) r->unkC = fn_803714A0(r->unk0);
    if ((r->unk4 & 4) == 0) r->unk10 = fn_803714F0(r->unk0);
    if ((r->unk4 & 8) == 0) r->unk14 = fn_80371540(r->unk0);
    if ((r->unk4 & 0x80) == 0) {
        SLib_voice_* vc = (SLib_voice_*)r->unk0;
        unsigned long t0 = (unsigned long)vc->unkCE << (vc->unkD0 + 0x10);
        r->unk24 = t0;
        r->unk28 = (float)t0 / lbl_8054FCB4;
    }
    if ((r->unk4 & 0x100000) == 0) {
        SLib_voice_* vc = (SLib_voice_*)r->unk0;
        long v0 = (vc != 0) ? vc->unkA2 : 0;
        r->unk38 = v0;
    }
    if ((r->unk4 & 0x100) == 0) {
        SLib_voice_* vc = (SLib_voice_*)r->unk0;
        r->unk40 = vc->unkEA;
        r->unk42 = vc->unkF4;
        r->unk44 = vc->unkF6;
        r->unk46 = vc->unkF8;
        r->unk48 = vc->unkFA;
        r->unk4A = vc->unkFC;
    }
    if (r->unk4C != 0 && (r->unk4 & 0x80000) == 0) {
        unsigned long i = 0;
        do {
            if ((r->unk4 & (0x400 << i)) == 0) {
                r->unk4C->fader[i] = fn_80372F70(r->unk0, i);
            }
            if ((r->unk4 & (0x4000 << i)) == 0) {
                r->unk4C->aux[i] = MIXRmtGetAux(r->unk0, i);
            }
            if ((r->unk4 & 0x200) != 0) {
                long bit = 1 << i;
                if (MIXRmtAuxIsPostFader(r->unk0, i) != 0) {
                    r->unk4C->unk0 &= ~bit;
                } else {
                    r->unk4C->unk0 |= bit;
                }
            }
            i += 1;
        } while (i < 4U);
        if ((r->unk4 & 0x40000) == 0) {
            SLib_voice_* vc = (SLib_voice_*)r->unk0;
            r->unk40 = vc->unk13C;
            r->unk42 = vc->unk146;
            r->unk44 = vc->unk148;
            r->unk46 = vc->unk14A;
            r->unk48 = vc->unk14C;
            r->unk4A = vc->unk14E;
        }
    }
}

// ---- 0x801E50A0
// NONMATCHING: 95.7% register allocation of the aux loop and biquad block
void SLib_instance_S::SendParametersToHW(tt_Resource* r) {
    void* v = r->unk0;
    if (v == 0) return;
    if ((r->unk4 & 0x40) != 0) fn_80371690(v, r->unk20);
    if ((r->unk4 & 1) != 0) fn_80371420(r->unk0, r->unk8);
    if ((r->unk4 & 0x10) != 0) fn_80371570(r->unk0, r->unk18);
    if ((r->unk4 & 0x20) != 0) fn_80371600(r->unk0, r->unk1C);
    if ((r->unk4 & 2) != 0) fn_80371470(r->unk0, r->unkC);
    if ((r->unk4 & 4) != 0) fn_803714C0(r->unk0, r->unk10);
    if ((r->unk4 & 8) != 0) fn_80371510(r->unk0, r->unk14);
    if ((r->unk4 & 0x80) != 0) AXSetVoiceSrcRatio(r->unk0, r->unk28);
    if ((r->unk4 & 0x100000) != 0) AXSetVoiceCurrentAddr(r->unk0, r->unk38);
    if ((r->unk4 & 0x100) != 0) {
        unsigned short t40 = r->unk40;
        if (t40 != ((SLib_voice_*)v)->unkEA) {
            struct {
                unsigned short a;
                short b, c, d, e;
                unsigned short f, g, h, i, j;
            } blk;
            blk.a = t40;
            blk.b = 0;
            blk.c = 0;
            blk.d = 0;
            blk.e = 0;
            blk.f = r->unk42;
            blk.g = r->unk44;
            blk.h = r->unk46;
            blk.i = r->unk48;
            blk.j = r->unk4A;
            AXSetVoiceBiquad((unsigned short*)&blk);
        } else if (t40 != 0) {
            AXSetVoiceBiquadCoefs(r->unk42, r->unk44, r->unk46, r->unk48, r->unk4A);
        }
    }
    if ((r->unk4 & 0x80000) != 0) {
        if (r->unk4C != 0) {
            AXSetVoiceRmtOn(r->unk0, 1);
            SLib_rmt_* rm = r->unk4C;
            MIXRmtSetVolumes(r->unk0, rm->unk0, rm->fader[0], rm->fader[1], rm->fader[2], rm->fader[3], rm->aux[0], rm->aux[1], rm->aux[2], rm->aux[3]);
            if (rm->iir[0] != 0) {
                unsigned short blk[10];
                blk[0] = 0;
                blk[0] = rm->iir[0];
                blk[1] = 0;
                blk[2] = 0;
                blk[3] = 0;
                blk[4] = 0;
                blk[5] = rm->iir[1];
                blk[6] = rm->iir[2];
                blk[7] = rm->iir[3];
                blk[8] = rm->iir[4];
                blk[9] = rm->iir[5];
                AXSetVoiceRmtIIR(r->unk0, blk);
            }
        } else {
            AXSetVoiceRmtOn(r->unk0, 0);
        }
    } else if (r->unk4C != 0) {
        unsigned long i = 0;
        do {
            if ((r->unk4 & 0x200) != 0) {
                if ((r->unk4C->unk0 & (1 << i)) != 0) {
                    MIXRmtAuxPreFader(r->unk0, i);
                } else {
                    MIXRmtAuxPostFader(r->unk0, i);
                }
            }
            if ((r->unk4 & (0x400 << i)) != 0) {
                MIXRmtSetFader(r->unk0, i, r->unk4C->fader[i]);
            }
            if ((r->unk4 & (0x4000 << i)) != 0) {
                MIXRmtSetAux(r->unk0, i, r->unk4C->aux[i]);
            }
            i += 1;
        } while (i < 4U);
        if ((r->unk4 & 0x40000) != 0) {
            SLib_rmt_* rm = r->unk4C;
            if (rm->iir[0] != ((SLib_voice_*)v)->unk13C) {
                unsigned short blk[10];
                blk[0] = 0;
                blk[0] = rm->iir[0];
                blk[1] = 0;
                blk[2] = 0;
                blk[3] = 0;
                blk[4] = 0;
                blk[5] = rm->iir[1];
                blk[6] = rm->iir[2];
                blk[7] = rm->iir[3];
                blk[8] = rm->iir[4];
                blk[9] = rm->iir[5];
                AXSetVoiceRmtIIR(r->unk0, blk);
            } else {
                AXSetVoiceRmtIIRCoefs(r->unk0, rm->iir[1], rm->iir[2], rm->iir[3], rm->iir[4], rm->iir[5]);
            }
        }
    }
    r->unk4 = 0;
}

// ---- 0x801E54AC
// NONMATCHING: 92.9% clamp and fader-update branch layout
void SLib_instance_S::SetRmtVolume(tt_Resource* r, const long* arr) {
    for (unsigned long i = 0; i < 4U; i++) {
        long sp8 = arr[i] / 10;
        SLib_Clamp<long>(sp8, -0x388, 0x3C);
        if (sp8 > -0x384) {
            Speaker_SignalUser(i);
        }
        SLib_rmt_* rm = r->unk4C;
        if (sp8 != rm->fader[i]) {
            rm->fader[i] = sp8;
            if (r->unk0 != 0) {
                MIXRmtSetFader(r->unk0, i, rm->fader[i]);
            } else {
                r->unk4 = r->unk4 | (0x400 << i);
            }
        }
    }
}

// ---- 0x801E5578
// NONMATCHING: 94.7% clamp and aux-update branch layout
void SLib_instance_S::SetRmtAuxSend(tt_Resource* r, const long* arr) {
    if (arr != 0) {
        for (unsigned long i = 0; i < 4U; i++) {
            long sp8 = arr[i] / 10;
            SLib_Clamp<long>(sp8, -0x388, 0x3C);
            SLib_rmt_* rm = r->unk4C;
            if (sp8 != rm->aux[i]) {
                rm->aux[i] = sp8;
                if (r->unk0 != 0) {
                    MIXRmtSetAux(r->unk0, i, rm->aux[i]);
                } else {
                    r->unk4 = r->unk4 | (0x4000 << i);
                }
            }
        }
    }
}

// ---- 0x801E5638
void SLib_instance_S::SetRmtFilter(tt_Resource* r, unsigned long arg1) {
    SLib_rmt_* rm = r->unk4C;
    if (rm->iir[0] != arg1) {
        rm->iir[0] = (unsigned short)arg1;
        void* v = r->unk0;
        if (v != 0) {
            SLib_rmt_* rm2 = r->unk4C;
            if (rm2->iir[0] != ((SLib_voice_*)v)->unk13C) {
                unsigned short blk[10];
                blk[0] = 0;
                blk[0] = rm2->iir[0];
                blk[1] = 0;
                blk[2] = 0;
                blk[3] = 0;
                blk[4] = 0;
                blk[5] = rm2->iir[1];
                blk[6] = rm2->iir[2];
                blk[7] = rm2->iir[3];
                blk[8] = rm2->iir[4];
                blk[9] = rm2->iir[5];
                AXSetVoiceRmtIIR(v, blk);
            } else {
                AXSetVoiceRmtIIRCoefs(v, rm2->iir[1], rm2->iir[2], rm2->iir[3], rm2->iir[4], rm2->iir[5]);
            }
        } else {
            r->unk4 = r->unk4 | 0x40000;
        }
    }
}

// ---- 0x801E5714
// NONMATCHING: 96.7% clamp call sequence
void SLib_instance_S::SetVolume(tt_Resource* r, long arg1) {
    long sp8 = arg1 / 10;
    SLib_Clamp<long>(sp8, -0x388, 0x3C);
    if (r->unk20 != sp8) {
        r->unk20 = sp8;
        if (r->unk0 != 0) {
            fn_80371690(r->unk0, sp8);
            return;
        }
        r->unk4 = r->unk4 | 0x40;
    }
}

// ---- 0x801E578C
// NONMATCHING: 97.3% float expression order in the pan computation
void SLib_instance_S::SetPan(tt_Resource* r, float farg0) {
    float t = lbl_8054FCB8 * (lbl_8054F078 + farg0);
    long sp8 = (long)((lbl_8054F0DC * t) + lbl_8054F0DC);
    SLib_Clamp<long>(sp8, 0, 0x7F);
    if (r->unk18 != sp8) {
        r->unk18 = sp8;
        if (r->unk0 != 0) {
            fn_80371570(r->unk0, sp8);
            return;
        }
        r->unk4 = r->unk4 | 0x10;
    }
}

// ---- 0x801E5820
// NONMATCHING: 97.3% float expression order in the pan computation
void SLib_instance_S::SetSPan(tt_Resource* r, float farg0) {
    float t = lbl_8054FCB8 * (lbl_8054F078 + farg0);
    long sp8 = (long)((lbl_8054F0DC * t) + lbl_8054F0DC);
    SLib_Clamp<long>(sp8, 0, 0x7F);
    if (r->unk1C != sp8) {
        r->unk1C = sp8;
        if (r->unk0 != 0) {
            fn_80371600(r->unk0, sp8);
            return;
        }
        r->unk4 = r->unk4 | 0x20;
    }
}

// ---- 0x801E58B4
// NONMATCHING: 96.7% register allocation of the loop counters and float constants
void SLib_instance_S::SetFrequency(long arg1) const {
    float fc = lbl_8054FCB4;
    float f2 = (float)arg1;
    unsigned long r30 = (unsigned long)(lbl_8054FCB0 * (f2 / fc));
    long off = 0;
    unsigned long i = 0;
    while (i < (unsigned short)unk1E0) {
        tt_Resource* e = (tt_Resource*)((char*)unk230 + off);
        if (r30 != e->unk24) {
            e->unk24 = r30;
            e->unk28 = (float)arg1 / fc;
            if (e->unk0 != 0) {
                AXSetVoiceSrcRatio(e->unk0, e->unk28);
            } else {
                e->unk4 = e->unk4 | 0x80;
            }
        }
        i += 1;
        off += 0x58;
    }
}

// ---- 0x801E59C4
// NONMATCHING: 89.8% register and stack-slot allocation in the entry loops (logic follows the asm)
void SLib_instance_S::UpdateCurrData(const SLib* arg1) {
    fn_801C50C4();
    UpdateOutput(arg1);
    ((SLib*)arg1)->v_48();
    if (unk230 != 0) {
        unsigned long f8 = unk8;
        long var24 = (f8 & 0x100) ? unk7C : 0;
        long var23;
        if ((f8 & 0x80000) != 0) {
            var23 = -0x2710;
        } else {
            long sp10;
            CalcVolume(&sp10, unk78, unk44);
            var23 = sp10;
        }
        float spC;
        float sp8;
        CalcPan(&spC, unkAC, unkA8, unk70);
        CalcPan(&sp8, unkB4, unkB0, unk74);
        float pL = spC;
        float pR = sp8;
        long temp22 = fn_802733E8() ? -0x4E20 : 0;
        long used[7];
        memset(used, 0, 0x1c);
        unsigned long var19 = 0;
        long var16 = 0;
        while (var19 < unk220) {
            if (((SLib_entry_*)(unk224 + var16))->unk4 != 0) {
                long temp20 = ((SLib_entry_*)(unk224 + var16))->unk0;
                used[temp20] = 1;
                long sp28[5];
                long var21 = temp20 * 0x58;
                if ((((SLib_entry_*)(unk224 + var16))->unk4 & 8) != 0) {
                    memcpy(sp28, (char*)(unk224 + var16) + 0x58, 0x14);
                    if (((tt_Resource*)((char*)unk230 + var21))->unk4C == 0) {
                        NewRmtResource((tt_Resource*)((char*)unk230 + var21));
                    }
                } else {
                    for (int k = 0; k < 5; k++) sp28[k] = -0x388;
                    if (((tt_Resource*)((char*)unk230 + var21))->unk4C != 0) {
                        DeleteRmtResource((tt_Resource*)((char*)unk230 + var21));
                    }
                    ((tt_Resource*)((char*)unk230 + var21))->unk4C = 0;
                }
                long sp18[3];
                if ((((SLib_entry_*)(unk224 + var16))->unk4 & 4) != 0) {
                    unsigned long c = 0;
                    long sp14;
                    do {
                        CalcVolume(&sp14, unk94[c], unk5C[c]);
                        if ((unk8 & (0x40000 >> c)) == 0) {
                            CalcVolume(&sp14, sp14, ((SLib_entry_*)(unk224 + var16))->unk8);
                        }
                        sp18[c] = sp14;
                        c += 1;
                    } while (c < 3U);
                } else {
                    memcpy(sp18, unk34, 0xC);
                }
                long var4 = ((((SLib_entry_*)(unk224 + var16))->unk4 & 4) != 0) ? ((SLib_entry_*)(unk224 + var16))->unk8 : var23;
                float var1 = ((((SLib_entry_*)(unk224 + var16))->unk4 & 1) != 0) ? ((SLib_entry_*)(unk224 + var16))->unk10 : pL;
                float var2 = ((((SLib_entry_*)(unk224 + var16))->unk4 & 2) != 0) ? ((SLib_entry_*)(unk224 + var16))->unk20 : pR;
                (*lbl_8054E030)((char*)unk230 + var21, var4 + temp22, var24, sp28, sp18, var1, var2);
                SLib_instance_S::SendParametersToHW((tt_Resource*)((char*)unk230 + var21));
            }
            var19 += 1;
            var16 += 0xB8;
        }
        unsigned long var20 = 0;
        unsigned long var17 = 0;
        while (var20 < (unsigned short)unk1E0) {
            if (used[var17] == 0) {
                long var19b = var20 * 0x58;
                if ((unk8 & 0x2000) != 0) {
                    if (((tt_Resource*)((char*)unk230 + var19b))->unk4C == 0) {
                        NewRmtResource((tt_Resource*)((char*)unk230 + var19b));
                    }
                } else {
                    if (((tt_Resource*)((char*)unk230 + var19b))->unk4C != 0) {
                        DeleteRmtResource((tt_Resource*)((char*)unk230 + var19b));
                    }
                }
                (*lbl_8054E030)((char*)unk230 + var19b, var23 + temp22, var24, (long*)((char*)this + 0x20), unk34, pL, pR);
                SLib_instance_S::SendParametersToHW((tt_Resource*)((char*)unk230 + var19b));
            }
            var20 += 1;
            var17 += 1;
        }
        float var3 = unk6C * unkA4;
        if (var3 < lbl_8054F270) {
            var3 = lbl_8054F270;
        } else if (var3 > lbl_8054F258) {
            var3 = lbl_8054F258;
        }
        float temp1 = (float)unkD4;
        SetFrequency((long)((temp1 * var3) + lbl_8054F0DC));
        if ((unk8 & 0x20000000) != 0) {
            tt_Resource* r0 = unk230;
            unsigned long t15 = v_B0();
            if (r0->unk50 == 1U) {
                unsigned long ta = (unsigned long)(lbl_8054FCB4 * r0->unk28);
                r0->unk54 = r0->unk54 + (unsigned long)((float)ta * unk4->f9D4);
                if (r0->unk54 >= t15) {
                    if (unk10 != 0) {
                        r0->unk54 = r0->unk54 % t15;
                    } else {
                        r0->unk50 = 0U;
                        r0->unk54 = t15 - 1;
                    }
                }
            }
        }
        tt_Resource* r1 = unk230;
        unsigned long var15_2 = 0;
        if (r1->unk0 != 0) {
            var15_2 = ((SLib_voice_*)r1->unk0)->unk38;
        } else if ((unk8 & 0x20000000) != 0) {
            var15_2 = r1->unk50;
        }
        if (var15_2 == 1 && v_A0() != 0) {
            u_GetAverageDataRate();
        }
        if (unk234 != 0) {
            tt_Resource* r2 = unk230;
            unsigned long var19_3 = 0;
            if (r2->unk0 != 0) {
                var19_3 = fn_801E0540();
            } else if ((unk8 & 0x20000000) != 0) {
                var19_3 = r2->unk54;
            }
            if (var15_2 == 1) {
                unsigned long var3_2;
                if (unk234->u4 <= var19_3) {
                    var3_2 = (var19_3 - unk234->u4) >> 1;
                } else {
                    var3_2 = (var19_3 + (v_A4() - unk234->u4)) >> 1;
                }
                unk234->unkC = unk234->unkC + var3_2;
                unk234->u4 = var19_3;
                if (unk234->unk10 != 0) {
                    unsigned long temp16 = unk234->unk10 & 0x7FFFFFFF;
                    unk234->unk10 = (long)(var19_3 | 0x80000000);
                    if (temp16 <= var19_3) {
                        unk234->unk14 = unk234->unk14 - (long)(var19_3 - temp16);
                    } else {
                        unk234->unk14 = unk234->unk14 - (long)(v_A4() - (temp16 - var19_3));
                    }
                    if (unk234->unk14 < 0) {
                        v_18();
                    }
                }
            }
        }
    }
}

// ---- 0x801E603C
void SLib_instance_S::DPL2_UpdateChannel(tt_Resource* r, long arg1, unsigned long arg2, float farg0, float farg1, const long* arg3, const long* arg4) {
    SetVolume(r, arg1);
    SetPan(r, farg0);
    SetSPan(r, farg1);
    Post_UpdateChannel(r, arg1, arg2, arg3, arg4);
}

// ---- 0x801E60C0
void SLib_instance_S::Stereo_UpdateChannel(tt_Resource* r, long arg1, unsigned long arg2, float farg0, float farg1, const long* arg3, const long* arg4) {
    SetVolume(r, arg1);
    SetPan(r, farg0);
    SetSPan(r, lbl_8054F078);
    Post_UpdateChannel(r, arg1, arg2, arg3, arg4);
}
