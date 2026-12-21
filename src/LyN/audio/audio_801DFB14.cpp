// SLib config (sound library parameter table) readers of packet D0338: engine 0x801DFB14-0x801E0D68 (part of a larger TU).
#include "LyN/lyn.h"

class SLib {
public:
    long i_GetParameterFromConfig(const char* name, long def) const;
    float f_GetParameterFromConfig(const char* name, float def) const;
    unsigned long h_GetParameterFromConfig(const char* name, unsigned long def) const;
    void ReadConfig();
    void CreateRouting();
    void SetProjectOptions(unsigned long);
    void SetStreamMax(unsigned long);
    void SetMemorySize(unsigned long, unsigned long);
    unsigned long u_GetMemorySize(unsigned long) const;
};

struct BIG;
class SLib_sound_variable_file;
class SLib_sound_variable_manager {
public:
    void SetFile(SLib_sound_variable_file*);
};
void LOA_Resolve(BIG*, unsigned long);
long LOA_h_AddressSearchKey(const void*, unsigned long*);

extern "C" long fn_8002F8E4(const char*, long*);
unsigned long CFG_GetKey(const char*, unsigned long*);
const char* CFG_pz_GetPlatformString(unsigned long);
extern "C" int fn_8003C590(char*, const char*, ...);
extern "C" unsigned long fn_8002EAA4();
extern char lbl_804C0E10[0x68];
extern "C" void fn_801DFC68(SLib*, void*, unsigned long);
extern char lbl_8044FDA0[0x38];            // vtable of the 0x38-byte class at fn_801E039C
extern char lbl_804A807C[0x480];           // engine heap (fn_800403C4 = free)
extern "C" void fn_801BCF10(void*, unsigned short);
extern "C" void fn_801BCF34(void*, long);
extern "C" long fn_801BD030(void* self, void* data);
extern "C" void fn_800403C4(void*, void*);
extern "C" void AXFreeVoice(void*);

long SLib::i_GetParameterFromConfig(const char* name, long def) const {
    long v = 0;
    long r = fn_8002F8E4(name, &v);
    if (v != 0) {
        def = r;
    }
    return def;
}

float SLib::f_GetParameterFromConfig(const char* name, float def) const {
    long v = 0;
    long r = fn_8002F8E4(name, &v);
    if (v != 0) {
        return (float)(unsigned long)r;
    }
    return def;
}

unsigned long SLib::h_GetParameterFromConfig(const char* name, unsigned long def) const {
    unsigned long v = 0;
    unsigned long r = CFG_GetKey(name, &v);
    if (v != 0) {
        def = r;
    }
    return def;
}

void SLib::ReadConfig() {
    fn_801DFC68(this, lbl_804C0E10, fn_8002EAA4());
}

// Reads the SND_* sound settings of the config file (per-platform keys get the platform suffix) into `out`.
#pragma push
#pragma pool_data on
extern "C" void fn_801DFC68(SLib* self, void* outp, unsigned long plat) {
    char key[0x40];
    char* out = (char*)outp;
    *(float*)(out + 0x0) = 0.01f * self->f_GetParameterFromConfig("SND_Rolloff", 100.0f);
    *(float*)(out + 0x4) = 0.01f * self->f_GetParameterFromConfig("SND_Doppler", 100.0f);
    *(float*)(out + 0x8) = 0.01f * self->f_GetParameterFromConfig("SND_Surround", 100.0f);
    *(long*)(out + 0xc) = self->i_GetParameterFromConfig("SND_ProjectOptions", 0);
    *(long*)(out + 0x58) = self->i_GetParameterFromConfig("SND_OcclusionInitFreq", 0x320);
    *(long*)(out + 0x5c) = self->i_GetParameterFromConfig("SND_OcclusionInitUpdatePeriod", 0x14);
    *(float*)(out + 0x60) = 0.01f * self->f_GetParameterFromConfig("SND_MicAccMax", 1000.0f);
    *(unsigned long*)(out + 0x14) = self->h_GetParameterFromConfig("SND_SceneMix", 0);
    *(unsigned long*)(out + 0x10) = self->h_GetParameterFromConfig("SND_MicroConfig", 0);
    *(unsigned long*)(out + 0x18) = self->h_GetParameterFromConfig("SND_SoundVariablesFile", 0);
    *(unsigned long*)(out + 0x34) = self->h_GetParameterFromConfig("SND_Category", 0);
    *(unsigned long*)(out + 0x1c) = self->h_GetParameterFromConfig("SND_FadeInCurve[Pauselevel0]", 0);
    *(unsigned long*)(out + 0x20) = self->h_GetParameterFromConfig("SND_FadeOutCurve[Pauselevel0]", 0);
    *(unsigned long*)(out + 0x24) = self->h_GetParameterFromConfig("SND_FadeInCurve[Pauselevel1]", 0);
    *(unsigned long*)(out + 0x28) = self->h_GetParameterFromConfig("SND_FadeOutCurve[Pauselevel1]", 0);
    *(unsigned long*)(out + 0x2c) = self->h_GetParameterFromConfig("SND_FadeInCurve[Pauselevel2]", 0);
    *(unsigned long*)(out + 0x30) = self->h_GetParameterFromConfig("SND_FadeOutCurve[Pauselevel2]", 0);
    for (unsigned long i = 1; i <= 4; i++) {
        fn_8003C590(key, "SND_XtraReroute[Out%d][%s]", i, CFG_pz_GetPlatformString(plat));
        ((long*)(out + 0x38))[i] = self->i_GetParameterFromConfig(key, -1);
    }
    fn_8003C590(key, "SND_MaxStream[%s]", CFG_pz_GetPlatformString(plat));
    *(long*)(out + 0x4c) = self->i_GetParameterFromConfig(key, 8);
    fn_8003C590(key, "SND_MemorySize[Total][%s]", CFG_pz_GetPlatformString(plat));
    *(long*)(out + 0x50) = self->i_GetParameterFromConfig(key, 0xa00000);
    fn_8003C590(key, "SND_MemorySize[Prefetch][%s]", CFG_pz_GetPlatformString(plat));
    *(long*)(out + 0x54) = self->i_GetParameterFromConfig(key, 0x400000);
}
#pragma pop
// The config block filled by fn_801DFC68 (SLib::ReadConfig) and applied by fn_801DFEF8.
struct SLib_config_ {
    float rolloff;                      // 0x00  SND_Rolloff / 100
    float doppler;                      // 0x04  SND_Doppler / 100
    float surround;                     // 0x08  SND_Surround / 100
    unsigned long projectOptions;       // 0x0C
    unsigned long microConfig;          // 0x10  key
    unsigned long sceneMix;             // 0x14  key
    unsigned long soundVariablesFile;   // 0x18  key
    unsigned long fadeCurve[6];         // 0x1C  keys: fade-in/fade-out curve for pause levels 0, 1, 2
    unsigned long category;             // 0x34  key
    unsigned long xtraReroute[5];                // 0x38  [1..4] = output reroute per extra output, -1 = none
    unsigned long maxStream;                   // 0x4C
    unsigned long memorySize[2];                 // 0x50  total, prefetch
    long occlusionInitFreq;             // 0x58
    long occlusionInitUpdatePeriod;     // 0x5C
    float micAccMax;                    // 0x60  SND_MicAccMax / 100
    long pad64;
};
#define CFG_ (*(SLib_config_*)lbl_804C0E10)
extern "C" unsigned long fn_801E0378(char* self, unsigned long a, unsigned long b);

extern long lbl_8054DD80;                  // universe / BIG pointer
extern long lbl_8054E060;                  // loaded-config handle
extern unsigned long lbl_8054E068;         // config key the handle was loaded for
extern "C" void fn_801EBD2C();
extern "C" void fn_801E98B0();
extern "C" long fn_800312A4(unsigned long, long*, void*, long, long);
extern "C" void fn_801EC0EC();
extern "C" void fn_801EBFD0();
extern "C" void fn_801E9C3C(void* slib, void* file);           // unregisters a sound file
extern "C" long fn_801E9844(void*, long);                      // fade-out curve of a pause level (+0xA08 + 8*level)
extern "C" long fn_801E9854(void*, long);                      // fade-in curve of a pause level (+0xA04 + 8*level)
extern "C" void fn_801E974C(void*, unsigned long, long);       // (re)loads the fade-out curve of a level from a key
extern "C" void fn_801E97C8(void*, unsigned long, long);       // (re)loads the fade-in curve of a level from a key
extern "C" void fn_801D0FD8(unsigned long);

class SLib_v_ {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18();                 // 0x50: called after the stream count changed while streams exist
    virtual void v19(unsigned long out); // 0x54: applies the reroute of an extra output
};

// NONMATCHING: 99.8% register allocation only (second loop index r27 vs r28; config base r4/r5 in the routing block)
// Applies the config block read by SLib::ReadConfig to the sound library (reloads files and curves whose key changed).
extern "C" void fn_801DFEF8(SLib* self) {
    char* s = (char*)self;
    *(float*)(s + 0x9e0) = CFG_.doppler;
    *(float*)(s + 0x9dc) = CFG_.rolloff;
    *(float*)(s + 0x9e4) = CFG_.surround;
    *(float*)(s + 0x9ec) = CFG_.micAccMax;
    if (CFG_.projectOptions != *(unsigned long*)(s + 0x9e8)) {
        self->SetProjectOptions(CFG_.projectOptions);
    }
    if (lbl_8054E060 == 0 || lbl_8054E068 != CFG_.category) {
        fn_801EC0EC();
        lbl_8054E068 = CFG_.category;
        fn_800312A4(CFG_.category, &lbl_8054E060, (void*)fn_801EBD2C, lbl_8054DD80, 0);
        LOA_Resolve((BIG*)lbl_8054DD80, 0);
        fn_801EBFD0();
    }
    if (CFG_.sceneMix != *(unsigned long*)(*(char**)(s + 0xa3c) + 0x2650) || CFG_.microConfig != *(unsigned long*)(*(char**)(s + 0xa3c) + 0x2654)) {
        *(unsigned long*)(*(char**)(s + 0xa3c) + 0x2654) = CFG_.microConfig;
        *(unsigned long*)(*(char**)(s + 0xa3c) + 0x2650) = CFG_.sceneMix;
        self->CreateRouting();
    }
    unsigned long* file = *(unsigned long**)(s + 0x9c8);
    if (file == 0 || *file != CFG_.soundVariablesFile) {
        fn_801E9C3C(self, file);
        *(unsigned long*)(s + 0x9c8) = 0;
        fn_800312A4(CFG_.soundVariablesFile, (long*)(s + 0x9c8), (void*)fn_801E98B0, 8, 0);
        LOA_Resolve((BIG*)lbl_8054DD80, 0);
        ((SLib_sound_variable_manager*)*(char**)(s + 0x9cc))->SetFile((SLib_sound_variable_file*)*(char**)(s + 0x9c8));
    }
    unsigned long keys[6];             // resource keys of the curves currently loaded
    unsigned long i;
    unsigned long k;
    long in0;
    long out0;
    long in1;
    long out1;
    long in2;
    long out2;
    for (i = 0; i < 6; i++) keys[i] = 0;
    in0 = fn_801E9854(self, 0);
    out0 = fn_801E9844(self, 0);
    in1 = fn_801E9854(self, 1);
    out1 = fn_801E9844(self, 1);
    in2 = fn_801E9854(self, 2);
    out2 = fn_801E9844(self, 2);
    if (in0 != 0) keys[0] = LOA_h_AddressSearchKey((const void*)in0, 0);
    if (out0 != 0) keys[1] = LOA_h_AddressSearchKey((const void*)out0, 0);
    if (in1 != 0) keys[2] = LOA_h_AddressSearchKey((const void*)in1, 0);
    if (out1 != 0) keys[3] = LOA_h_AddressSearchKey((const void*)out1, 0);
    if (in2 != 0) keys[4] = LOA_h_AddressSearchKey((const void*)in2, 0);
    if (out2 != 0) keys[5] = LOA_h_AddressSearchKey((const void*)out2, 0);
    for (i = 0; i < 6; i++) {
        if (keys[i] != CFG_.fadeCurve[i]) {
            if (i == 0) {
                fn_801E97C8(self, CFG_.fadeCurve[i], 0);
            } else if (i == 2) {
                fn_801E97C8(self, CFG_.fadeCurve[i], 1);
            } else if (i == 4) {
                fn_801E97C8(self, CFG_.fadeCurve[i], 2);
            } else if (i == 1) {
                fn_801E974C(self, CFG_.fadeCurve[i], 0);
            } else if (i == 3) {
                fn_801E974C(self, CFG_.fadeCurve[i], 1);
            } else if (i == 5) {
                fn_801E974C(self, CFG_.fadeCurve[i], 2);
            }
        }
    }
    for (k = 1; k <= 4; k++) {
        if (CFG_.xtraReroute[k] != *(unsigned long*)(s + 0xa40 + k * 4)) {
            ((SLib_v_*)self)->v19(k);
        }
    }
    if (CFG_.maxStream != *(unsigned long*)(s + 0xa00)) {
        self->SetStreamMax(CFG_.maxStream);
        if (*(unsigned long*)(s + 0x9fc) != 0) {
            ((SLib_v_*)self)->v18();
        }
    }
    fn_801D0FD8(*(unsigned long*)(s + 0xa00));
    if (CFG_.memorySize[0] != self->u_GetMemorySize(0)) {
        self->SetMemorySize(0, CFG_.memorySize[0]);
    }
    if (CFG_.memorySize[1] != self->u_GetMemorySize(1)) {
        self->SetMemorySize(1, CFG_.memorySize[1]);
    }
    fn_801E0378(s, 0, (unsigned long)&CFG_.occlusionInitFreq);
    fn_801E0378(s, 2, (unsigned long)&CFG_.occlusionInitUpdatePeriod);
}

// Calls the optional callback at +0xA38 with (a, b); returns 0 when none is installed.
extern "C" unsigned long fn_801E0378(char* self, unsigned long a, unsigned long b) {
    unsigned long (*cb)(unsigned long, unsigned long) = *(unsigned long (**)(unsigned long, unsigned long))(self + 0xa38);
    unsigned long r = 0;
    if (cb != 0) {
        r = cb(a, b);
    }
    return r;
}

extern "C" void* fn_801E039C(void* self, unsigned short id) {
    fn_801BCF10(self, id);
    *(char**)((char*)self + 0xc) = lbl_8044FDA0;
    return self;
}

class SLib_vt2_ {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(long a, long b);
};

struct SLib_ch_ { char pad[0x3c]; SLib_vt2_* obj; };

extern "C" long fn_801E03DC(char* self, void* data) {
    if (fn_801BD030(self, data) != 0 && *(unsigned short*)(self + 4) == 2) {
        SLib_ch_* ch = *(SLib_ch_**)(self + 8);
        ch->obj->f8(2, 0);
    }
    return 1;
}

class SLib_wave {
public:
    void DemuxDataBuffer();
    void ReleaseDataBuffer();
};
extern "C" unsigned long fn_801D2068(void* wave, unsigned long* outSize);   // loads the wave data, returns its address
extern "C" long fn_801BD434(void*);

// Data-buffer readiness of a sound resource: flag 0x2 at +6 = already demuxed; type 1 (+4) = wave resource.
extern "C" long fn_801E0440(char* self) {
    if ((*(unsigned short*)(self + 6) & 2) == 0) {
        if (*(unsigned short*)(self + 4) == 1) {
            SLib_wave* w = *(SLib_wave**)(self + 8);
            unsigned long size;
            if (w != 0 && fn_801D2068(w, &size) != 0) {
                if (size != 0) {
                    *(unsigned short*)(self + 6) |= 2;
                    (*(SLib_wave**)(self + 8))->DemuxDataBuffer();
                    return 1;
                }
                (*(SLib_wave**)(self + 8))->ReleaseDataBuffer();
                return 0;
            }
        } else {
            return fn_801BD434(self);
        }
    }
    return 0;
}

extern "C" void* fn_801E04E4(void* p, short n) {
    if (p != 0) {
        fn_801BCF34(p, 0);
        if (n > 0) {
            fn_800403C4(lbl_804A807C, p);
        }
    }
    return p;
}

extern "C" unsigned long fn_801E0540(char* self) {
    if (self == 0) {
        return 0;
    }
    unsigned short mode = *(unsigned short*)(self + 0x98);
    long x = *(long*)(self + 0x9a);
    long y = *(long*)(self + 0xa2);
    switch (mode) {
    case 0:
        return (unsigned long)(y - x) >> 1;
    case 10:
        return (y - x) * 2;
    case 25:
        return y - x;
    default:
        return 0;
    }
}

struct SLib_instance_S { struct tt_Resource { void* voice; }; };

extern "C" void SLib_Ax_DropCallback__FPv(void* p) {
    *(unsigned long*)*(char**)((char*)p + 0x14) = 0;
}

extern "C" void SLib_Ax_ReleaseVoice__FPQ215SLib_instance_S11tt_Resource(SLib_instance_S::tt_Resource* r) {
    if (r->voice != 0) {
        AXFreeVoice(r->voice);
        r->voice = 0;
    }
}

// ---- SLib_Ax_AssignVoice: AX voice setup for an SLib resource (the AX structs are built on the stack) ----
extern "C" void* AXAcquireVoice(unsigned long priority, void (*callback)(void*), void* ctx);
extern "C" void AXSetVoiceAddr(void* vpb, void* addr);
extern "C" void AXSetVoiceAdpcm(void* vpb, void* adpcm);
extern "C" void AXSetVoiceAdpcmLoop(void* vpb, void* loop);
extern "C" void AXSetVoiceBiquad(void* vpb, void* biquad);
extern "C" void AXSetVoiceRmtIIR(void* vpb, void* iir);
extern "C" void AXSetVoiceRmtOn(void* vpb, unsigned long on);
extern "C" void AXSetVoiceSrc(void* vpb, void* src);
extern "C" void AXSetVoiceSrcType(void* vpb, unsigned long type);
extern "C" void AXSetVoiceType(void* vpb, unsigned short type);
struct SLib_adpcm_coefs_ { unsigned short c[16]; };
extern "C" void MIXRmtSetVolumes(void* vpb, long v0, long v1, long v2, long v3, long v4, long v5, long v6, long v7, long v8);
extern "C" void fn_8036FD50(void*, unsigned long, long, long, long, long, long, long, long);
extern "C" void SLib_Ax_DropCallback__FPv(void*);
extern char lbl_8042B030[0x20];            // default ADPCM coefficient table (16 halfwords)

// Acquires an AX voice for a resource and programs it (addressing, ADPCM state, sample-rate converter, optional
// biquad and Wii-remote speaker output). The default coefficient block is copied as a struct (lwz/lwzu loop).
extern "C" void SLib_Ax_AssignVoice__FPQ215SLib_instance_S11tt_Resource(SLib_instance_S::tt_Resource* res) {
    char* r = (char*)res;
    void* v = AXAcquireVoice(0xF, SLib_Ax_DropCallback__FPv, res);
    *(void**)r = v;
    if (v == 0) {
        return;
    }
    fn_8036FD50(v, 7, *(long*)(r + 0x8), *(long*)(r + 0xc), *(long*)(r + 0x10), *(long*)(r + 0x14), *(long*)(r + 0x18), *(long*)(r + 0x1c), *(long*)(r + 0x20));

    unsigned short addr[8];                // AXPBADDR: loopFlag, format, loop hi/lo, end hi/lo, cur hi/lo
    addr[0] = *(unsigned short*)(r + 0x2e);
    addr[1] = *(unsigned short*)(r + 0x2c);
    addr[2] = (unsigned short)(*(unsigned long*)(r + 0x30) >> 16);
    addr[3] = (unsigned short)*(unsigned long*)(r + 0x30);
    addr[4] = (unsigned short)(*(unsigned long*)(r + 0x34) >> 16);
    addr[5] = (unsigned short)*(unsigned long*)(r + 0x34);
    addr[6] = (unsigned short)(*(unsigned long*)(r + 0x38) >> 16);
    addr[7] = (unsigned short)*(unsigned long*)(r + 0x38);
    if (*(unsigned short*)(r + 0x2c) == 0) {
        SLib_adpcm_coefs_ coef = *(const SLib_adpcm_coefs_*)lbl_8042B030;
        unsigned short adpcm[20];          // AXPBADPCM: coef[16], gain, pred_scale, yn1, yn2
        adpcm[0] = coef.c[0];
        adpcm[1] = coef.c[1];
        adpcm[2] = coef.c[2];
        adpcm[3] = coef.c[3];
        adpcm[4] = coef.c[4];
        adpcm[5] = coef.c[5];
        adpcm[6] = coef.c[6];
        adpcm[7] = coef.c[7];
        adpcm[8] = coef.c[8];
        adpcm[9] = coef.c[9];
        adpcm[10] = coef.c[10];
        adpcm[11] = coef.c[11];
        adpcm[12] = coef.c[12];
        adpcm[13] = coef.c[13];
        adpcm[14] = coef.c[14];
        adpcm[15] = coef.c[15];
        adpcm[16] = 0;
        // predictor/scale = header byte of the first frame (sample address in nibbles -> cached byte address)
        adpcm[17] = *(unsigned char*)(0x80000000u + ((*(unsigned long*)(r + 0x30) - 2) >> 1));
        adpcm[18] = 0;
        adpcm[19] = 0;
        AXSetVoiceType(v, 1);
        AXSetVoiceAdpcm(v, adpcm);
        unsigned short loop[3];           // AXPBADPCMLOOP
        loop[0] = adpcm[17];
        loop[1] = 0;
        loop[2] = 0;
        AXSetVoiceAdpcmLoop(v, loop);
    }
    AXSetVoiceAddr(v, addr);

    unsigned long a24 = *(unsigned long*)(r + 0x24);
    unsigned short src[7];                // AXPBSRC: ratio hi/lo, cur frac, last samples[4]
    src[0] = (unsigned short)(a24 >> 16);
    src[1] = (unsigned short)a24;
    src[2] = 0;
    src[3] = 0;
    src[4] = 0;
    src[5] = 0;
    src[6] = 0;
    AXSetVoiceSrcType(v, 1);
    AXSetVoiceSrc(v, src);

    if (*(unsigned short*)(r + 0x40) != 0) {
        unsigned short bq[10];            // AXPBBIQUAD
        bq[0] = *(unsigned short*)(r + 0x40);
        bq[1] = 0;
        bq[2] = 0;
        bq[3] = 0;
        bq[4] = 0;
        bq[5] = *(unsigned short*)(r + 0x42);
        bq[6] = *(unsigned short*)(r + 0x44);
        bq[7] = *(unsigned short*)(r + 0x46);
        bq[8] = *(unsigned short*)(r + 0x48);
        bq[9] = *(unsigned short*)(r + 0x4a);
        AXSetVoiceBiquad(*(void**)r, bq);
    }
    if (*(void**)(r + 0x4c) != 0) {
        AXSetVoiceRmtOn(v, 1);
        char* rmt = *(char**)(r + 0x4c);
        MIXRmtSetVolumes(v, *(long*)(rmt + 0), *(long*)(rmt + 4), *(long*)(rmt + 8), *(long*)(rmt + 0xc), *(long*)(rmt + 0x10), *(long*)(rmt + 0x14), *(long*)(rmt + 0x18), *(long*)(rmt + 0x1c), *(long*)(rmt + 0x20));
        rmt = *(char**)(r + 0x4c);
        if (*(unsigned short*)(rmt + 0x24) != 0) {
            unsigned short iir[10];       // AXPBRMTIIR
            iir[0] = 0;
            iir[0] = *(unsigned short*)(rmt + 0x24);
            iir[1] = 0;
            iir[2] = 0;
            iir[3] = 0;
            iir[4] = 0;
            iir[5] = *(unsigned short*)(rmt + 0x26);
            iir[6] = *(unsigned short*)(rmt + 0x28);
            iir[7] = *(unsigned short*)(rmt + 0x2a);
            iir[8] = *(unsigned short*)(rmt + 0x2c);
            iir[9] = *(unsigned short*)(rmt + 0x2e);
            AXSetVoiceRmtIIR(*(void**)r, iir);
        }
    }
}

// ---- SLib_aux_slot (sound library aux effect slot) ----
// The AX effect structs (Wii SDK axfx): only the user parameters and the bus/gain words are named; the rest
// is the effect's internal state. Each effect exists as cached parameters (AXFX_cache::t_*), as the stereo
// "EXP" effect and as its Dolby Pro Logic II variant; CopySettings copies the user parameters along that chain.
struct AXFX_BUS;
struct AXFX_REVERBHI_EXP {
    char state[0x110];
    unsigned long earlyMode;            // 0x110
    float preDelayTimeMax;              // 0x114
    float preDelayTime;                 // 0x118
    unsigned long fusedMode;            // 0x11C
    float fusedTime;                    // 0x120
    float coloration;                   // 0x124
    float damping;                      // 0x128
    float crosstalk;                    // 0x12C
    float earlyGain;                    // 0x130
    float fusedGain;                    // 0x134
    AXFX_BUS* busIn;                    // 0x138
    AXFX_BUS* busOut;                   // 0x13C
    float outGain;                      // 0x140
    float sendGain;                     // 0x144
};
struct AXFX_REVERBHI_EXP_DPL2 {
    char state[0x140];
    unsigned long earlyMode;            // 0x140
    float preDelayTimeMax;
    float preDelayTime;
    unsigned long fusedMode;
    float fusedTime;
    float coloration;
    float damping;
    float crosstalk;
    float earlyGain;
    float fusedGain;
    AXFX_BUS* busIn;                    // 0x168
    AXFX_BUS* busOut;
    float outGain;                      // 0x170
    float sendGain;
};
struct AXFX_DELAY_EXP {
    char state[0x38];
    float maxDelay;                     // 0x38
    float delay;
    float feedback;
    float lpf;
    AXFX_BUS* busIn;                    // 0x48
    AXFX_BUS* busOut;
    float outGain;                      // 0x50
    float sendGain;
};
struct AXFX_DELAY_EXP_DPL2 {
    char state[0x40];
    float maxDelay;                     // 0x40
    float delay;
    float feedback;
    float lpf;
    AXFX_BUS* busIn;                    // 0x50
    AXFX_BUS* busOut;
    float outGain;                      // 0x58
    float sendGain;
};
struct AXFX_CHORUS_EXP {
    char state[0x80];
    float delayTime;                    // 0x80
    float depth;
    float rate;
    float feedback;
    AXFX_BUS* busIn;                    // 0x90
    AXFX_BUS* busOut;
    float outGain;                      // 0x98
    float sendGain;
};
struct AXFX_CHORUS_EXP_DPL2 {
    char state[0x94];
    float delayTime;                    // 0x94
    float depth;
    float rate;
    float feedback;
    AXFX_BUS* busIn;                    // 0xA4
    AXFX_BUS* busOut;
    float outGain;                      // 0xAC
    float sendGain;
};
class AXFX_cache {
public:
    class t_reverb {
    public:
        unsigned long earlyMode;
        float preDelayTimeMax;
        float preDelayTime;
        unsigned long fusedMode;
        float fusedTime;
        float coloration;
        float damping;
        float crosstalk;
        float earlyGain;
        float fusedGain;
    };
    class t_delay {
    public:
        float maxDelay;
        float delay;
        float feedback;
        float lpf;
    };
    class t_chorus {
    public:
        float delayTime;
        float depth;
        float rate;
        float feedback;
    };
};

class SLib_aux_slot {
public:
    char base[0x10c];                   // vptr at 0, fx type at +4 (constructed by fn_801BB39C)
    void Destroy();
    bool b_Create(const SLib*, long);
};

class SLib_aux_slot_S : public SLib_aux_slot {
public:
    short fxA;                          // 0x10C  AXFX ids currently allocated (-1 = none)
    short fxB;                          // 0x10E
    AXFX_cache::t_reverb reverb;        // 0x110
    AXFX_cache::t_delay delay;          // 0x138
    AXFX_cache::t_chorus chorus;        // 0x148
    AXFX_REVERBHI_EXP reverbExp;        // 0x158
    AXFX_REVERBHI_EXP_DPL2 reverbDpl2;  // 0x2A0
    AXFX_DELAY_EXP delayExp;            // 0x418
    AXFX_DELAY_EXP_DPL2 delayDpl2;      // 0x470
    AXFX_CHORUS_EXP chorusExp;          // 0x4D0
    AXFX_CHORUS_EXP_DPL2 chorusDpl2;    // 0x570
    short fxA2;                         // 0x624
    short fxB2;                         // 0x626
    long w628;
    long w62c;
    long w630;

    SLib_aux_slot_S();
    void Destroy();
    bool b_Create(const SLib*, long);
    void PrivDestroy();
    void FreeAXFX(long, long);
    static void CopySettings(AXFX_REVERBHI_EXP_DPL2*, const AXFX_REVERBHI_EXP*);
    static void CopySettings(AXFX_DELAY_EXP_DPL2*, const AXFX_DELAY_EXP*);
    static void CopySettings(AXFX_CHORUS_EXP_DPL2*, const AXFX_CHORUS_EXP*);
    static void CopySettings(AXFX_REVERBHI_EXP*, const AXFX_cache::t_reverb*);
    static void CopySettings(AXFX_DELAY_EXP*, const AXFX_cache::t_delay*);
    static void CopySettings(AXFX_CHORUS_EXP*, const AXFX_cache::t_chorus*);
};

void SLib_aux_slot_S::CopySettings(AXFX_REVERBHI_EXP_DPL2* dst, const AXFX_REVERBHI_EXP* src) {
    dst->earlyMode = src->earlyMode;
    dst->preDelayTimeMax = src->preDelayTimeMax;
    dst->preDelayTime = src->preDelayTime;
    dst->fusedMode = src->fusedMode;
    dst->fusedTime = src->fusedTime;
    dst->coloration = src->coloration;
    dst->damping = src->damping;
    dst->crosstalk = src->crosstalk;
    dst->earlyGain = src->earlyGain;
    dst->fusedGain = src->fusedGain;
}

void SLib_aux_slot_S::CopySettings(AXFX_DELAY_EXP_DPL2* dst, const AXFX_DELAY_EXP* src) {
    dst->maxDelay = src->maxDelay;
    dst->delay = src->delay;
    dst->feedback = src->feedback;
    dst->lpf = src->lpf;
}

void SLib_aux_slot_S::CopySettings(AXFX_CHORUS_EXP_DPL2* dst, const AXFX_CHORUS_EXP* src) {
    dst->delayTime = src->delayTime;
    dst->depth = src->depth;
    dst->rate = src->rate;
    dst->feedback = src->feedback;
}

void SLib_aux_slot_S::CopySettings(AXFX_REVERBHI_EXP* dst, const AXFX_cache::t_reverb* src) {
    dst->earlyMode = src->earlyMode;
    dst->preDelayTimeMax = src->preDelayTimeMax;
    dst->preDelayTime = src->preDelayTime;
    dst->fusedMode = src->fusedMode;
    dst->fusedTime = src->fusedTime;
    dst->coloration = src->coloration;
    dst->damping = src->damping;
    dst->crosstalk = src->crosstalk;
    dst->earlyGain = src->earlyGain;
    dst->fusedGain = src->fusedGain;
}

void SLib_aux_slot_S::CopySettings(AXFX_DELAY_EXP* dst, const AXFX_cache::t_delay* src) {
    dst->maxDelay = src->maxDelay;
    dst->delay = src->delay;
    dst->feedback = src->feedback;
    dst->lpf = src->lpf;
}

void SLib_aux_slot_S::CopySettings(AXFX_CHORUS_EXP* dst, const AXFX_cache::t_chorus* src) {
    dst->delayTime = src->delayTime;
    dst->depth = src->depth;
    dst->rate = src->rate;
    dst->feedback = src->feedback;
}

extern "C" char __vt__15SLib_aux_slot_S[];
extern "C" void fn_801BB39C(void*);
extern "C" void* memset(void*, int, unsigned long);

SLib_aux_slot_S::SLib_aux_slot_S() {
    fn_801BB39C(this);                  // SLib_aux_slot base constructor
    *(void**)this = __vt__15SLib_aux_slot_S;
    fxA = -1;
    fxB = -1;
    fxA2 = -1;
    fxB2 = -1;
    w628 = 0;
    w62c = 0;
    w630 = 0;
    memset(&reverbExp, 0, 0x4cc);       // all six AX effect structs
    memset(&reverb, 0, 0x48);           // the three cached parameter sets

    // delay: 300 ms max, 100 ms, 50% feedback, 50% low-pass
    delay.delay = 100.0f;
    delay.maxDelay = 300.0f;
    delay.feedback = 0.5f;
    delay.lpf = 0.5f;
    CopySettings(&delayExp, &delay);
    delayExp.busIn = 0;
    delayExp.busOut = 0;
    delayExp.outGain = 1.0f;
    delayExp.sendGain = 0.0f;
    CopySettings(&delayDpl2, &delayExp);
    delayDpl2.busIn = 0;
    delayDpl2.busOut = 0;
    delayDpl2.outGain = delayExp.outGain;
    delayDpl2.sendGain = delayExp.sendGain;

    // chorus: 10 ms delay, depth/rate/feedback 0.5
    chorus.delayTime = 10.0f;
    chorus.depth = 0.5f;
    chorus.rate = 0.5f;
    chorus.feedback = 0.5f;
    CopySettings(&chorusExp, &chorus);
    chorusExp.busIn = 0;
    chorusExp.busOut = 0;
    chorusExp.outGain = 1.0f;
    chorusExp.sendGain = 0.0f;
    CopySettings(&chorusDpl2, &chorusExp);
    chorusDpl2.busIn = 0;
    chorusDpl2.busOut = 0;
    chorusDpl2.outGain = chorusExp.outGain;
    chorusDpl2.sendGain = chorusExp.sendGain;

    // reverb
    reverb.earlyMode = 3;
    reverb.preDelayTimeMax = 0.3f;
    reverb.preDelayTime = 0.02f;
    reverb.fusedMode = 3;
    reverb.fusedTime = 1.0f;
    reverb.coloration = 0.65f;
    reverb.damping = 0.4f;
    reverb.earlyGain = 0.3f;
    reverb.fusedGain = 0.5f;
    reverb.crosstalk = 0.6f;
    CopySettings(&reverbExp, &reverb);
    reverbExp.busIn = 0;
    reverbExp.busOut = 0;
    reverbExp.outGain = 1.0f;
    reverbExp.sendGain = 0.0f;
    CopySettings(&reverbDpl2, &reverbExp);
    reverbDpl2.busIn = 0;
    reverbDpl2.busOut = 0;
    reverbDpl2.outGain = reverbExp.outGain;
    reverbDpl2.sendGain = reverbExp.sendGain;
}

extern char lbl_8044FDE4[];                // per-mode function table, called as f(0, table)
extern char lbl_8044FDD8[];                // per-mode function table, called as f(0, 0, table)

bool SLib_aux_slot_S::b_Create(const SLib* s, long n) {
    if (n > 2) {
        return 0;
    }
    return SLib_aux_slot::b_Create(s, n) != 0;
}

void SLib_aux_slot_S::Destroy() {
    SLib_aux_slot::Destroy();
    PrivDestroy();
}

void SLib_aux_slot_S::PrivDestroy() {
    char* self = (char*)this;
    long mode = *(long*)(self + 4);
    if (mode > 2) {
        return;
    }
    if (mode < 0) {
        return;
    }
    ((void (*)(void*, void*))((void**)lbl_8044FDE4)[mode])(0, lbl_8044FDE4);
    mode = *(long*)(self + 4);
    ((void (*)(void*, void*, void*))((void**)lbl_8044FDD8)[mode])(0, 0, lbl_8044FDD8);
    FreeAXFX(*(short*)(self + 0x10c), *(short*)(self + 0x10e));
    if (*(short*)(self + 0x10c) != *(short*)(self + 0x624) || *(short*)(self + 0x10e) != *(short*)(self + 0x626)) {
        FreeAXFX(*(short*)(self + 0x624), *(short*)(self + 0x626));
    }
    *(short*)(self + 0x10c) = -1;
    *(short*)(self + 0x10e) = -1;
    *(short*)(self + 0x624) = -1;
    *(short*)(self + 0x626) = -1;
}

