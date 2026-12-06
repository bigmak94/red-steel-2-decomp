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
extern char lbl_8042AE30[];                // SND config key strings ("SND_XtraReroute[Out%d][%s]" at +0x190)
extern "C" void fn_801DFC68(SLib*, void*, unsigned long);
extern char lbl_8044FDA0[0x38];            // vtable of the 0x38-byte class at fn_801E039C
extern char lbl_804A807C[0x480];           // engine heap (fn_800403C4 = free)
extern "C" void fn_801BCF10(void*, unsigned short);
extern "C" void fn_801BCF34(void*, long);
extern "C" long fn_801BD030(void*);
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

// NONMATCHING: 95% loop/base register allocation (target keeps the table base in r30 and the byte offset in r31)
extern "C" void fn_801DFC68(SLib* self, void* outp, unsigned long plat) {
    char sp8[0x40];
    char* out = (char*)outp;
    char* k = lbl_8042AE30;
    *(float*)(out + 0x0) = 0.01f * self->f_GetParameterFromConfig(k + 0x0, 100.0f);
    *(float*)(out + 0x4) = 0.01f * self->f_GetParameterFromConfig(k + 0xc, 100.0f);
    *(float*)(out + 0x8) = 0.01f * self->f_GetParameterFromConfig(k + 0x18, 100.0f);
    *(long*)(out + 0xc) = self->i_GetParameterFromConfig(k + 0x28, 0);
    *(long*)(out + 0x58) = self->i_GetParameterFromConfig(k + 0x3c, 0x320);
    *(long*)(out + 0x5c) = self->i_GetParameterFromConfig(k + 0x54, 0x14);
    *(float*)(out + 0x60) = 0.01f * self->f_GetParameterFromConfig(k + 0x74, 1000.0f);
    *(unsigned long*)(out + 0x14) = self->h_GetParameterFromConfig(k + 0x84, 0);
    *(unsigned long*)(out + 0x10) = self->h_GetParameterFromConfig(k + 0x98, 0);
    *(unsigned long*)(out + 0x18) = self->h_GetParameterFromConfig(k + 0xa8, 0);
    *(unsigned long*)(out + 0x34) = self->h_GetParameterFromConfig(k + 0xc0, 0);
    *(unsigned long*)(out + 0x1c) = self->h_GetParameterFromConfig(k + 0xd0, 0);
    *(unsigned long*)(out + 0x20) = self->h_GetParameterFromConfig(k + 0xf0, 0);
    *(unsigned long*)(out + 0x24) = self->h_GetParameterFromConfig(k + 0x110, 0);
    *(unsigned long*)(out + 0x28) = self->h_GetParameterFromConfig(k + 0x130, 0);
    *(unsigned long*)(out + 0x2c) = self->h_GetParameterFromConfig(k + 0x150, 0);
    *(unsigned long*)(out + 0x30) = self->h_GetParameterFromConfig(k + 0x170, 0);
    long off = 4;
    unsigned long idx = 1;
    do {
        fn_8003C590(sp8, k + 0x190, idx, CFG_pz_GetPlatformString(plat));
        long v = self->i_GetParameterFromConfig(sp8, -1);
        idx += 1;
        *(long*)(out + off + 0x38) = v;
        off += 4;
    } while (idx <= 4);
    fn_8003C590(sp8, k + 0x1ac, CFG_pz_GetPlatformString(plat));
    *(long*)(out + 0x4c) = self->i_GetParameterFromConfig(sp8, 8);
    fn_8003C590(sp8, k + 0x1c0, CFG_pz_GetPlatformString(plat));
    *(long*)(out + 0x50) = self->i_GetParameterFromConfig(sp8, 0xa00000);
    fn_8003C590(sp8, k + 0x1dc, CFG_pz_GetPlatformString(plat));
    *(long*)(out + 0x54) = self->i_GetParameterFromConfig(sp8, 0x400000);
}


extern "C" unsigned long fn_801E0378(char* self, unsigned long a, unsigned long b);

extern long lbl_8054DD80;                  // universe / BIG pointer
extern long lbl_8054E060;                  // loaded-config handle
extern unsigned long lbl_8054E068;         // config key the handle was loaded for
extern "C" void fn_801EBD2C();
extern "C" void fn_801E98B0();
extern "C" long fn_800312A4(unsigned long, long*, void*, long, long);
extern "C" void fn_801EC0EC();
extern "C" void fn_801EBFD0();
extern "C" void fn_801E9C3C(void*);
extern "C" long fn_801E9844(void*, long);
extern "C" long fn_801E9854(void*, long);
extern "C" void fn_801E974C(void*, long);
extern "C" void fn_801E97C8(void*, long);
extern "C" void fn_801D0FD8(unsigned long);

// NONMATCHING: 97% register allocation of the six LOA_h_AddressSearchKey results and the loop index differs (logic verified)
extern "C" void fn_801DFEF8(SLib* self) {
    char* s = (char*)self;
    *(float*)(s + 0x9e0) = *(float*)(lbl_804C0E10 + 0x4);
    *(float*)(s + 0x9dc) = *(float*)(lbl_804C0E10 + 0x0);
    *(float*)(s + 0x9e4) = *(float*)(lbl_804C0E10 + 0x8);
    *(float*)(s + 0x9ec) = *(float*)(lbl_804C0E10 + 0x60);
    if (*(unsigned long*)(lbl_804C0E10 + 0xc) != *(unsigned long*)(s + 0x9e8)) {
        self->SetProjectOptions(*(unsigned long*)(lbl_804C0E10 + 0xc));
    }
    if (lbl_8054E060 == 0 || lbl_8054E068 != *(unsigned long*)(lbl_804C0E10 + 0x34)) {
        fn_801EC0EC();
        lbl_8054E068 = *(unsigned long*)(lbl_804C0E10 + 0x34);
        fn_800312A4(*(unsigned long*)(lbl_804C0E10 + 0x34), &lbl_8054E060, (void*)fn_801EBD2C, lbl_8054DD80, 0);
        LOA_Resolve((BIG*)lbl_8054DD80, 0);
        fn_801EBFD0();
    }
    char* a3c = *(char**)(s + 0xa3c);
    if (*(unsigned long*)(lbl_804C0E10 + 0x14) != *(unsigned long*)(a3c + 0x2650) || *(unsigned long*)(lbl_804C0E10 + 0x10) != *(unsigned long*)(a3c + 0x2654)) {
        *(unsigned long*)(a3c + 0x2654) = *(unsigned long*)(lbl_804C0E10 + 0x10);
        a3c = *(char**)(s + 0xa3c);
        *(unsigned long*)(a3c + 0x2650) = *(unsigned long*)(lbl_804C0E10 + 0x14);
        self->CreateRouting();
    }
    unsigned long* h9c8 = *(unsigned long**)(s + 0x9c8);
    if (h9c8 == 0 || *h9c8 != *(unsigned long*)(lbl_804C0E10 + 0x18)) {
        fn_801E9C3C(self);
        *(unsigned long*)(s + 0x9c8) = 0;
        fn_800312A4(*(unsigned long*)(lbl_804C0E10 + 0x18), (long*)(s + 0x9c8), (void*)fn_801E98B0, 8, 0);
        LOA_Resolve((BIG*)lbl_8054DD80, 0);
        ((SLib_sound_variable_manager*)*(char**)(s + 0x9cc))->SetFile((SLib_sound_variable_file*)*(char**)(s + 0x9c8));
    }
    unsigned long sp[6];
    for (int i = 0; i < 6; i++) {
        sp[i] = 0;
    }
    long r27 = fn_801E9854(self, 0);
    long r28 = fn_801E9844(self, 0);
    long r29 = fn_801E9854(self, 1);
    long r30 = fn_801E9844(self, 1);
    long r26 = fn_801E9854(self, 2);
    long r25 = fn_801E9844(self, 2);
    if (r27 != 0) {
        sp[0] = LOA_h_AddressSearchKey((const void*)r27, 0);
    }
    if (r28 != 0) {
        sp[1] = LOA_h_AddressSearchKey((const void*)r28, 0);
    }
    if (r29 != 0) {
        sp[2] = LOA_h_AddressSearchKey((const void*)r29, 0);
    }
    if (r30 != 0) {
        sp[3] = LOA_h_AddressSearchKey((const void*)r30, 0);
    }
    if (r26 != 0) {
        sp[4] = LOA_h_AddressSearchKey((const void*)r26, 0);
    }
    if (r25 != 0) {
        sp[5] = LOA_h_AddressSearchKey((const void*)r25, 0);
    }
    unsigned long idx = 0;
    do {
        if (sp[idx] != *(unsigned long*)(lbl_804C0E10 + 0x1c + idx * 4)) {
            if (idx == 0) {
                fn_801E97C8(self, 0);
            } else if (idx == 2) {
                fn_801E97C8(self, 1);
            } else if (idx == 4) {
                fn_801E97C8(self, 2);
            } else if (idx == 1) {
                fn_801E974C(self, 0);
            } else if (idx == 3) {
                fn_801E974C(self, 1);
            } else if (idx == 5) {
                fn_801E974C(self, 2);
            }
        }
        idx += 1;
    } while (idx < 6);
    long k = 1;
    do {
        if (*(unsigned long*)(lbl_804C0E10 + 0x38 + k * 4) != *(unsigned long*)(s + 0xa40 + k * 4)) {
            void (*fp)(void*, long) = *(void (**)(void*, long))(*(char**)s + 0x54);
            fp(self, k);
        }
        k += 1;
    } while (k <= 4);
    if (*(unsigned long*)(lbl_804C0E10 + 0x4c) != *(unsigned long*)(s + 0xa00)) {
        self->SetStreamMax(*(unsigned long*)(lbl_804C0E10 + 0x4c));
        if (*(unsigned long*)(s + 0x9fc) != 0) {
            void (*fp)(void*) = *(void (**)(void*))(*(char**)s + 0x50);
            fp(self);
        }
    }
    fn_801D0FD8(*(unsigned long*)(s + 0xa00));
    unsigned long m0 = *(unsigned long*)(lbl_804C0E10 + 0x50);
    if (m0 != self->u_GetMemorySize(0)) {
        self->SetMemorySize(0, m0);
    }
    unsigned long m1 = *(unsigned long*)(lbl_804C0E10 + 0x54);
    if (m1 != self->u_GetMemorySize(1)) {
        self->SetMemorySize(1, m1);
    }
    fn_801E0378(s, 0, (unsigned long)(lbl_804C0E10 + 0x58));
    fn_801E0378(s, 2, (unsigned long)(lbl_804C0E10 + 0x5c));
}

// NONMATCHING: 71% the target loads the 0 return value before the null test (scheduling); the logic (null callback -> 0, else tail call cb(a,b)) is verified
extern "C" unsigned long fn_801E0378(char* self, unsigned long a, unsigned long b) {
    unsigned long (*cb)(unsigned long, unsigned long) = *(unsigned long (**)(unsigned long, unsigned long))(self + 0xa38);
    if (cb != 0) return cb(a, b);
    return 0;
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

extern "C" long fn_801E03DC(char* self) {
    if (fn_801BD030(self) != 0 && *(unsigned short*)(self + 4) == 2) {
        SLib_ch_* ch = *(SLib_ch_**)(self + 8);
        ch->obj->f8(2, 0);
    }
    return 1;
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
extern "C" void AXSetVoiceType(void* vpb, unsigned long type, unsigned long addr, unsigned short a, unsigned short b, unsigned short c, unsigned short d, unsigned short e);
extern "C" void MIXRmtSetVolumes(void* vpb, long v0, long v1, long v2, long v3, long v4, long v5, long v6, long v7, long v8);
extern "C" void fn_8036FD50(void*, unsigned long, long, long, long, long, long, long, long);
extern "C" void SLib_Ax_DropCallback__FPv(void*);
extern char lbl_8042B030[0x20];            // default ADPCM coefficient table (16 halfwords)

// NONMATCHING: 97% the 8-word coef copy loop is scheduled differently (target pipelines lwz/lwzu); the 16 coef loads are reordered; logic verified against the asm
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
        unsigned short coef[16];          // AXPBADPCM: coef[16], gain, pred_scale, yn1, yn2
        for (int i = 0; i < 8; i++) {
            ((unsigned long*)coef)[i] = ((unsigned long*)lbl_8042B030)[i];
        }
        unsigned short adpcm[20];
        adpcm[0] = coef[0];
        adpcm[1] = coef[1];
        adpcm[2] = coef[2];
        adpcm[3] = coef[3];
        adpcm[4] = coef[4];
        adpcm[5] = coef[5];
        adpcm[6] = coef[6];
        adpcm[7] = coef[7];
        adpcm[8] = coef[8];
        adpcm[9] = coef[9];
        adpcm[10] = coef[10];
        adpcm[11] = coef[11];
        adpcm[12] = coef[12];
        adpcm[13] = coef[13];
        adpcm[14] = coef[14];
        adpcm[15] = coef[15];
        adpcm[16] = 0;
        unsigned long ptr = ((*(unsigned long*)(r + 0x30)) - 2) >> 1;
        adpcm[17] = *(unsigned char*)(0x80000000u + ptr);
        adpcm[18] = 0;
        adpcm[19] = 0;
        AXSetVoiceType(v, 1, 0x80000000u + ptr, coef[13], coef[12], coef[11], coef[10], coef[9]);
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
struct AXFX_REVERBHI_EXP_DPL2;
struct AXFX_REVERBHI_EXP;
struct AXFX_DELAY_EXP_DPL2;
struct AXFX_DELAY_EXP;
struct AXFX_CHORUS_EXP_DPL2;
struct AXFX_CHORUS_EXP;
class AXFX_cache { public: class t_reverb; class t_delay; class t_chorus; };

class SLib_aux_slot {
public:
    void Destroy();
    static bool b_Create(const SLib*, long);
};

class SLib_aux_slot_S : public SLib_aux_slot {
public:
    SLib_aux_slot_S();
    void Destroy();
    static bool b_Create(const SLib*, long);
    void PrivDestroy();
    void FreeAXFX(long, long);
    void CopySettings(AXFX_REVERBHI_EXP_DPL2*, const AXFX_REVERBHI_EXP*);
    void CopySettings(AXFX_DELAY_EXP_DPL2*, const AXFX_DELAY_EXP*);
    void CopySettings(AXFX_CHORUS_EXP_DPL2*, const AXFX_CHORUS_EXP*);
    void CopySettings(AXFX_REVERBHI_EXP*, const AXFX_cache::t_reverb*);
    void CopySettings(AXFX_DELAY_EXP*, const AXFX_cache::t_delay*);
    void CopySettings(AXFX_CHORUS_EXP*, const AXFX_cache::t_chorus*);
};

// NONMATCHING: 90% float/int load order and store scheduling differ (copy is exact in logic)
void SLib_aux_slot_S::CopySettings(AXFX_REVERBHI_EXP_DPL2* src, const AXFX_REVERBHI_EXP*) {
    char* s = (char*)src;
    char* d = (char*)this;
    long i110;
    long i11c;
    float v134;
    float v130;
    float v12c;
    float v128;
    float v124;
    float v120;
    float v118;
    float v114;
    i110 = *(long*)(s + 0x110);
    v114 = *(float*)(s + 0x114);
    v118 = *(float*)(s + 0x118);
    i11c = *(long*)(s + 0x11c);
    v120 = *(float*)(s + 0x120);
    v124 = *(float*)(s + 0x124);
    v128 = *(float*)(s + 0x128);
    v12c = *(float*)(s + 0x12c);
    v130 = *(float*)(s + 0x130);
    v134 = *(float*)(s + 0x134);
    *(long*)(d + 0x140) = i110;
    *(float*)(d + 0x144) = v114;
    *(float*)(d + 0x148) = v118;
    *(long*)(d + 0x14c) = i11c;
    *(float*)(d + 0x150) = v120;
    *(float*)(d + 0x154) = v124;
    *(float*)(d + 0x158) = v128;
    *(float*)(d + 0x15c) = v12c;
    *(float*)(d + 0x160) = v130;
    *(float*)(d + 0x164) = v134;
}

// NONMATCHING: 97% register assignment of the four float copies differs
void SLib_aux_slot_S::CopySettings(AXFX_DELAY_EXP_DPL2* src, const AXFX_DELAY_EXP*) {
    char* s = (char*)src;
    char* d = (char*)this;
    float v44;
    float v40;
    float v3c;
    float v38;
    v38 = *(float*)(s + 0x38);
    v3c = *(float*)(s + 0x3c);
    v40 = *(float*)(s + 0x40);
    v44 = *(float*)(s + 0x44);
    *(float*)(d + 0x40) = v38;
    *(float*)(d + 0x44) = v3c;
    *(float*)(d + 0x48) = v40;
    *(float*)(d + 0x4c) = v44;
}

// NONMATCHING: 97% register assignment of the four float copies differs
void SLib_aux_slot_S::CopySettings(AXFX_CHORUS_EXP_DPL2* src, const AXFX_CHORUS_EXP*) {
    char* s = (char*)src;
    char* d = (char*)this;
    float v8c;
    float v88;
    float v84;
    float v80;
    v80 = *(float*)(s + 0x80);
    v84 = *(float*)(s + 0x84);
    v88 = *(float*)(s + 0x88);
    v8c = *(float*)(s + 0x8c);
    *(float*)(d + 0x94) = v80;
    *(float*)(d + 0x98) = v84;
    *(float*)(d + 0x9c) = v88;
    *(float*)(d + 0xa0) = v8c;
}

// NONMATCHING: 90% float/int load order and store scheduling differ (copy is exact in logic)
void SLib_aux_slot_S::CopySettings(AXFX_REVERBHI_EXP* dst, const AXFX_cache::t_reverb*) {
    char* s = (char*)dst;
    char* d = (char*)this;
    long i0;
    long ic;
    float v24;
    float v20;
    float v1c;
    float v18;
    float v14;
    float v10;
    float v8;
    float v4;
    i0 = *(long*)(s + 0x0);
    v4 = *(float*)(s + 0x4);
    v8 = *(float*)(s + 0x8);
    ic = *(long*)(s + 0xc);
    v10 = *(float*)(s + 0x10);
    v14 = *(float*)(s + 0x14);
    v18 = *(float*)(s + 0x18);
    v1c = *(float*)(s + 0x1c);
    v20 = *(float*)(s + 0x20);
    v24 = *(float*)(s + 0x24);
    *(long*)(d + 0x110) = i0;
    *(float*)(d + 0x114) = v4;
    *(float*)(d + 0x118) = v8;
    *(long*)(d + 0x11c) = ic;
    *(float*)(d + 0x120) = v10;
    *(float*)(d + 0x124) = v14;
    *(float*)(d + 0x128) = v18;
    *(float*)(d + 0x12c) = v1c;
    *(float*)(d + 0x130) = v20;
    *(float*)(d + 0x134) = v24;
}

// NONMATCHING: 97% register assignment of the four float copies differs
void SLib_aux_slot_S::CopySettings(AXFX_DELAY_EXP* dst, const AXFX_cache::t_delay*) {
    char* s = (char*)dst;
    char* d = (char*)this;
    float vc;
    float v8;
    float v4;
    float v0;
    v0 = *(float*)(s + 0x0);
    v4 = *(float*)(s + 0x4);
    v8 = *(float*)(s + 0x8);
    vc = *(float*)(s + 0xc);
    *(float*)(d + 0x38) = v0;
    *(float*)(d + 0x3c) = v4;
    *(float*)(d + 0x40) = v8;
    *(float*)(d + 0x44) = vc;
}

// NONMATCHING: 97% register assignment of the four float copies differs
void SLib_aux_slot_S::CopySettings(AXFX_CHORUS_EXP* dst, const AXFX_cache::t_chorus*) {
    char* s = (char*)dst;
    char* d = (char*)this;
    float vc;
    float v8;
    float v4;
    float v0;
    v0 = *(float*)(s + 0x0);
    v4 = *(float*)(s + 0x4);
    v8 = *(float*)(s + 0x8);
    vc = *(float*)(s + 0xc);
    *(float*)(d + 0x80) = v0;
    *(float*)(d + 0x84) = v4;
    *(float*)(d + 0x88) = v8;
    *(float*)(d + 0x8c) = vc;
}

extern "C" char __vt__15SLib_aux_slot_S[];
extern "C" void fn_801BB39C(void*);
extern "C" void* memset(void*, int, unsigned long);

// NONMATCHING: 92% the unused second CopySettings argument is materialized as li r5,0; leftover -1 kept in a different register
SLib_aux_slot_S::SLib_aux_slot_S() {
    char* self = (char*)this;
    fn_801BB39C(self);
    *(short*)(self + 0x10c) = -1;
    *(void**)self = __vt__15SLib_aux_slot_S;
    *(short*)(self + 0x10e) = -1;
    *(short*)(self + 0x624) = -1;
    *(short*)(self + 0x626) = -1;
    *(long*)(self + 0x628) = 0;
    *(long*)(self + 0x62c) = 0;
    *(long*)(self + 0x630) = 0;
    memset(self + 0x158, 0, 0x4cc);
    memset(self + 0x110, 0, 0x48);
    *(float*)(self + 0x13c) = 100.0f;
    *(float*)(self + 0x138) = 300.0f;
    *(float*)(self + 0x140) = 0.5f;
    *(float*)(self + 0x144) = 0.5f;
    ((SLib_aux_slot_S*)(self + 0x418))->CopySettings((AXFX_DELAY_EXP*)(self + 0x138), 0);
    *(long*)(self + 0x460) = 0;
    *(long*)(self + 0x464) = 0;
    *(float*)(self + 0x468) = 1.0f;
    *(float*)(self + 0x46c) = 0.0f;
    ((SLib_aux_slot_S*)(self + 0x470))->CopySettings((AXFX_DELAY_EXP_DPL2*)(self + 0x418), 0);
    float f3 = *(float*)(self + 0x468);
    float f2 = *(float*)(self + 0x46c);
    *(long*)(self + 0x4c0) = 0;
    *(long*)(self + 0x4c4) = 0;
    *(float*)(self + 0x4c8) = f3;
    *(float*)(self + 0x4cc) = f2;
    *(float*)(self + 0x148) = 10.0f;
    *(float*)(self + 0x14c) = 0.5f;
    *(float*)(self + 0x150) = 0.5f;
    *(float*)(self + 0x154) = 0.5f;
    ((SLib_aux_slot_S*)(self + 0x4d0))->CopySettings((AXFX_CHORUS_EXP*)(self + 0x148), 0);
    *(long*)(self + 0x560) = 0;
    *(long*)(self + 0x564) = 0;
    *(float*)(self + 0x568) = 1.0f;
    *(float*)(self + 0x56c) = 0.0f;
    ((SLib_aux_slot_S*)(self + 0x570))->CopySettings((AXFX_CHORUS_EXP_DPL2*)(self + 0x4d0), 0);
    float f8 = *(float*)(self + 0x568);
    float f7 = *(float*)(self + 0x56c);
    *(long*)(self + 0x614) = 0;
    *(long*)(self + 0x618) = 0;
    *(float*)(self + 0x61c) = f8;
    *(float*)(self + 0x620) = f7;
    *(long*)(self + 0x110) = 3;
    *(float*)(self + 0x114) = 0.3f;
    *(float*)(self + 0x118) = 0.02f;
    *(long*)(self + 0x11c) = 3;
    *(float*)(self + 0x120) = 1.0f;
    *(float*)(self + 0x124) = 0.65f;
    *(float*)(self + 0x128) = 0.4f;
    *(float*)(self + 0x130) = 0.3f;
    *(float*)(self + 0x134) = 0.5f;
    *(float*)(self + 0x12c) = 0.6f;
    ((SLib_aux_slot_S*)(self + 0x158))->CopySettings((AXFX_REVERBHI_EXP*)(self + 0x110), 0);
    *(long*)(self + 0x290) = 0;
    *(long*)(self + 0x294) = 0;
    *(float*)(self + 0x298) = 1.0f;
    *(float*)(self + 0x29c) = 0.0f;
    ((SLib_aux_slot_S*)(self + 0x2a0))->CopySettings((AXFX_REVERBHI_EXP_DPL2*)(self + 0x158), 0);
    *(long*)(self + 0x408) = 0;
    *(long*)(self + 0x40c) = 0;
    *(float*)(self + 0x410) = *(float*)(self + 0x298);
    *(float*)(self + 0x414) = *(float*)(self + 0x29c);
}

extern char lbl_8044FDE4[];                // per-mode function table, called as f(0, table)
extern char lbl_8044FDD8[];                // per-mode function table, called as f(0, 0, table)

// NONMATCHING: 99% (last instruction scheduling)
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

