// SLib aux slot (sound library) functions of packet D0320: SLib_aux_slot_S::Apply / SetFxVolume / SetFxType /
// Private_SetFx<T> / BlendSetFx / RegisterSend / FreeAXFX and SLib_buffer_S ctor / dtor / stream helpers.
// Layout (SLib_aux_slot_S): mode (long) at +4, short type at +0x10C, short mode at +0x10E, flags at +0x62C,
// fade counter at +0x628, send counter at +0x630. Fx parameters are floats at +0x114..+0x154.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // engine heap
extern "C" void fn_800403C4(void* heap, void* p);

extern "C" void AXSetVoiceCurrentAddr(void* voice, unsigned long addr);
extern "C" unsigned long fn_801D2068(void* wave, ...);
extern "C" void fn_801E2488(void* self, unsigned long arg);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long align);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long flags);
extern "C" void* __construct_new_array(void* base, void* ctor, void* dtor, unsigned long size, unsigned long count);
extern "C" void __ct__19SLib_buffer_historyFv(void* self);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void DCFlushRange(void* p, unsigned long n);
extern "C" void AXSetVoiceAdpcmLoop(void* voice, short* loop);
extern "C" void AddCluster__19SLib_buffer_historyFUlUlPC9SLib_file(void* h, unsigned long a, unsigned long b, void* f, unsigned long c);
extern "C" void SLib_DemuxChannel__FPUcPUcUlUlUlUl(unsigned char* dst, unsigned char* src, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
extern "C" unsigned long fn_802A61DC(float f);
extern "C" long fn_801E7214(void* self, unsigned long v, float f);
extern "C" unsigned long fn_801E0540(long h);
extern "C" void* pt_GetCluster__19SLib_buffer_historyFUl(void* h, unsigned long a);
extern "C" void SLib_Ax_AssignVoice__FPQ215SLib_instance_S11tt_Resource(void* el);
extern "C" void AXSetVoiceState(void* voice, long state);
extern "C" void AXSetVoiceLoop(void* voice, unsigned short loop);
extern "C" void fn_801E7258(void* self, long flag);
template <class T> inline T& FLD(void* p, long o) { return *(T*)((char*)p + o); }


typedef void (*SLib_fx_fn)(void*, void*, void*);
extern SLib_fx_fn lbl_8044FDD8[];
extern "C" long fn_802F4450();
extern "C" void CopySettings__15SLib_aux_slot_SFP17AXFX_REVERBHI_EXPPCQ210AXFX_cache8t_reverb(void*, void*);
extern "C" void CopySettings__15SLib_aux_slot_SFP22AXFX_REVERBHI_EXP_DPL2PC17AXFX_REVERBHI_EXP(void*, void*);
extern "C" void CopySettings__15SLib_aux_slot_SFP14AXFX_DELAY_EXPPCQ210AXFX_cache7t_delay(void*, void*);
extern "C" void CopySettings__15SLib_aux_slot_SFP19AXFX_DELAY_EXP_DPL2PC14AXFX_DELAY_EXP(void*, void*);
extern "C" void CopySettings__15SLib_aux_slot_SFP15AXFX_CHORUS_EXPPCQ210AXFX_cache8t_chorus(void*, void*);
extern "C" void CopySettings__15SLib_aux_slot_SFP20AXFX_CHORUS_EXP_DPL2PC15AXFX_CHORUS_EXP(void*, void*);
extern "C" void AXFXReverbHiExpInit(void*);
extern "C" void AXFXReverbHiExpInitDpl2(void*);
extern "C" void AXFXReverbHiExpSettings(void*);
extern "C" void AXFXReverbHiExpSettingsDpl2(void*);
extern "C" void AXFXReverbHiExpSettingsUpdate(void*);
extern "C" void AXFXReverbHiExpSettingsUpdateDpl2(void*);
extern "C" void AXFXChorusExpInit(void*);
extern "C" void AXFXChorusExpInitDpl2(void*);
extern "C" void AXFXChorusExpSettings(void*);
extern "C" void AXFXChorusExpSettingsDpl2(void*);
extern "C" void fn_802F86F0(void*);
extern "C" void fn_802F89C0(void*);
extern "C" void fn_802F8B50(void*);
extern "C" void fn_802F9190(void*);
extern "C" void fn_802F93C0(void*);
extern "C" void fn_802F94F0(void*);
extern "C" void fn_802F9DC0(void*);
extern "C" void fn_802FAA20(void*);
extern "C" void AXFXReverbHiExpCallback();
extern "C" void AXFXReverbHiExpCallbackDpl2();
extern "C" void fn_802F8D10();
extern "C" void fn_802F9650();
extern "C" void fn_802FA000();
extern "C" void fn_802FAC60();

struct SLib;
struct SLib_aux { char pad[4]; unsigned long type; };     // type id at +4 (SLib_aux_base layout)
struct SLib_aux_chorus; struct SLib_aux_echo; struct SLib_aux_reverb;

struct SLib { static float fGetfVolFromiVol(long v); };
template <class T> void SLib_Clamp(T& v, T lo, T hi);

// Temporary fx object of the Private_SetFx copies: vtable slot 4 (+0x18) is the parameter mix.
class SLib_fx_vt {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Mix(const void* a, const void* b, float wa, float wb);
};

class SLib_aux_slot {
public:
    void Apply(const SLib* s);
    char pad[4];
};

class SLib_aux_slot_S : public SLib_aux_slot {
public:
    void Apply(const SLib* s);
    void SetFxVolume(long iVol);
    void SetFxType(long type);
    template <class T> void Private_SetFx(const T* a, const T* b, float f);
    void BlendSetFx(const SLib_aux* a, const SLib_aux* b, float f);
    void RegisterSend(long n);
    void FreeAXFX(long type, long mode);
    float& F(long o) { return *(float*)((char*)this + o); }
    long& L(long o) { return *(long*)((char*)this + o); }
    unsigned long& UL(long o) { return *(unsigned long*)((char*)this + o); }
    short& S(long o) { return *(short*)((char*)this + o); }
};

// SLib_instance_S: vtable slots 0..35 are unnamed here (only the slot offsets matter); base of SLib_buffer_S.
class SLib_instance_S {
public:
    SLib_instance_S();
    ~SLib_instance_S();
    void ShutDown() const;
    void Play(unsigned long a);
    void SetFrequency(long f) const;
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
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
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32(unsigned long);
    virtual void vf33();
    virtual void vf34(unsigned long);
    virtual void vf35(unsigned long);
};

class SLib_buffer_history {
public:
    void Destroy();
    void Reset();
    long b_Create(unsigned long n);
};

struct SLib_file;
class SLib_wave {
public:
    unsigned long u32_GetDataBufferSize();
};

class SLib_buffer_S : public SLib_instance_S {
public:
    SLib_buffer_S();
    ~SLib_buffer_S();
    virtual void vf36();                 // +0x98
    virtual void vf37();
    virtual void vf38();
    virtual unsigned long vf39();        // +0x9C
    virtual unsigned long vf40();
    virtual unsigned long u_GetStreamSegmentCount();  // +0xAC
    void DestroyStream();
    long b_CreateStream(SLib* s, const SLib_file* f);
    unsigned long u_GetStreamBufferSize() const;
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct SLib_stream_ { char p0[0x1C]; void* buf; void* hist; };   // SLib_buffer_S::+0x234

inline SLib_stream_* SLib_StreamGet(const void* self) { return *(SLib_stream_**)((char*)self + 0x234); }

struct SLib_glob { char pad[0x9e8]; unsigned long flags; };
extern SLib_glob* lbl_8054E004;
extern void (*lbl_8044FDE4[])(unsigned short);   // per-mode setter table (fn_802F44A0 ...)

extern "C" long fn_802F4450();           // AXGetMode
extern "C" void fn_801E135C(void* self);         // FlushSettings
extern "C" void fn_801B7D80(void* a, long b);    // aux base dtor (delete flag)
extern "C" float fn_80016250(float x);           // fabsf
extern "C" void* fn_801D4E68(void* p);           // SLib_aux_chorus ctor (vptr at +0)
extern "C" void* fn_801BA4E4(void* p);           // SLib_aux_reverb ctor
extern "C" void* __ct__13SLib_aux_echoFv(void* self);
extern "C" void AXFXReverbHiExpShutdownDpl2(void* p);
extern "C" void AXFXReverbHiExpShutdown(void* p);
extern "C" void fn_802FABD0(void* p);
extern "C" void fn_802F9F70(void* p);
extern "C" void fn_802F95C0(void* p);
extern "C" void fn_802F8C60(void* p);

void SLib_aux_slot_S::Apply(const SLib* s) {
    if (L(4) == 0) {
        SLib_aux_slot::Apply(s);
    } else if (L(4) == 1) {
        SLib_aux_slot::Apply(s);
    } else if (L(4) == 2) {
        if ((unsigned long)fn_802F4450() != 2) SLib_aux_slot::Apply(s);
    } else {
        return;
    }
    if (lbl_8054E004->flags & 0x40) {
        if (L(0x630) != 0) L(0x628) = 30;
        if (L(0x628) > 0) {
            L(0x628) = L(0x628) - 1;
        } else {
            fn_801E135C(this);
        }
        L(0x630) = 0;
    } else {
        fn_801E135C(this);
    }
}

void SLib_aux_slot_S::SetFxVolume(long iVol) {
    if (L(4) == 2 && (unsigned long)fn_802F4450() == 2) return;
    float f = SLib::fGetfVolFromiVol(iVol);
    long v = (long)(f * 32768.0f + 0.5f);
    if (v > 0x8000) v = 0x8000;
    lbl_8044FDE4[L(4)]((unsigned short)v);
}

// NONMATCHING: 99% compare operand order of the 0x10C/0x10E test is reversed
void SLib_aux_slot_S::SetFxType(long type) {
    long m = fn_802F4450();
    if (m == 2 && L(4) == 2) return;
    if (!(S(0x10C) == type && S(0x10E) == m)) {
        S(0x10C) = (short)type;
        S(0x10E) = (short)m;
        L(0x62C) |= 1;
    }
}


template <> void SLib_aux_slot_S::Private_SetFx<SLib_aux_chorus>(const SLib_aux_chorus* a, const SLib_aux_chorus* b, float t) {
    char* s = (char*)this;
    char tmp[0x40];
    fn_801D4E68(tmp);
    ((SLib_fx_vt*)tmp)->Mix(a, b, 1.0f - t, t);
    *(float*)(s + 0x150) = *(float*)(tmp + 0x38);
    *(float*)(s + 0x14C) = *(float*)(tmp + 0x34);
    *(float*)(s + 0x154) = *(float*)(tmp + 0x3C);
    *(float*)(s + 0x148) = *(float*)(tmp + 0x30);
    SLib_Clamp<float>(*(float*)(s + 0x150), 0.1f, 2.0f);
    SLib_Clamp<float>(*(float*)(s + 0x14C), 0.0f, 1.0f);
    SLib_Clamp<float>(*(float*)(s + 0x154), 0.0f, 0.99f);
    SLib_Clamp<float>(*(float*)(s + 0x148), 0.1f, 50.0f);
    L(0x62C) |= 2;
    fn_801B7D80(tmp, 0);
}

template <> void SLib_aux_slot_S::Private_SetFx<SLib_aux_echo>(const SLib_aux_echo* a, const SLib_aux_echo* b, float t) {
    char* s = (char*)this;
    char tmp[0xE0];
    __ct__13SLib_aux_echoFv(tmp);
    ((SLib_fx_vt*)tmp)->Mix(a, b, 1.0f - t, t);
    *(float*)(s + 0x13C) = *(float*)(tmp + 0x30);
    *(float*)(s + 0x144) = *(float*)(tmp + 0x38);
    *(float*)(s + 0x140) = *(float*)(tmp + 0x34);
    SLib_Clamp<float>(*(float*)(s + 0x13C), 0.04f, 5000.0f);
    SLib_Clamp<float>(*(float*)(s + 0x144), 0.0f, 1.0f);
    SLib_Clamp<float>(*(float*)(s + 0x140), 0.0f, 0.99f);
    SLib_Clamp<float>(*(float*)(s + 0x138), 1.5f * *(float*)(s + 0x13C), 3.0f * *(float*)(s + 0x13C));
    SLib_Clamp<float>(*(float*)(s + 0x138), 0.04f, 5000.0f);
    SLib_Clamp<float>(*(float*)(s + 0x13C), 0.04f, 0.99f * *(float*)(s + 0x138));
    if (fn_80016250(*(float*)(s + 0x450) - *(float*)(s + 0x138)) > 0.001f) L(0x62C) |= 4;
    L(0x62C) |= 2;
    fn_801B7D80(tmp, 0);
}

template <> void SLib_aux_slot_S::Private_SetFx<SLib_aux_reverb>(const SLib_aux_reverb* a, const SLib_aux_reverb* b, float t) {
    char* s = (char*)this;
    char tmp[0x130];
    fn_801BA4E4(tmp);
    ((SLib_fx_vt*)tmp)->Mix(a, b, 1.0f - t, t);
    *(float*)(s + 0x118) = *(float*)(tmp + 0x90);
    *(float*)(s + 0x120) = *(float*)(tmp + 0x98);
    *(float*)(s + 0x128) = *(float*)(tmp + 0xA0);
    *(float*)(s + 0x130) = *(float*)(tmp + 0xA8);
    *(float*)(s + 0x134) = *(float*)(tmp + 0xAC);
    *(float*)(s + 0x12C) = *(float*)(tmp + 0xA4);
    *(long*)(s + 0x110) = *(long*)(tmp + 0x88);
    *(long*)(s + 0x11C) = *(long*)(tmp + 0x94);
    *(float*)(s + 0x124) = *(float*)(tmp + 0x9C);
    SLib_Clamp<float>(*(float*)(s + 0x120), 0.0f, 20.0f);
    SLib_Clamp<float>(*(float*)(s + 0x128), 0.0f, 1.0f);
    SLib_Clamp<float>(*(float*)(s + 0x130), 0.0f, 1.0f);
    SLib_Clamp<float>(*(float*)(s + 0x134), 0.0f, 1.0f);
    SLib_Clamp<float>(*(float*)(s + 0x12C), 0.0f, 1.0f);
    SLib_Clamp<unsigned long>(*(unsigned long*)(s + 0x110), 0, 7);
    SLib_Clamp<unsigned long>(*(unsigned long*)(s + 0x11C), 0, 5);
    SLib_Clamp<float>(*(float*)(s + 0x124), 0.0f, 1.0f);
    SLib_Clamp<float>(*(float*)(s + 0x118), 0.0f, *(float*)(s + 0x114));
    if (fn_80016250(*(float*)(s + 0x26C) - *(float*)(s + 0x114)) > 0.001f) L(0x62C) |= 4;
    L(0x62C) |= 2;
    fn_801B7D80(tmp, 0);
}

void SLib_aux_slot_S::BlendSetFx(const SLib_aux* a, const SLib_aux* b, float f) {
    if (a->type == 0) {
        Private_SetFx((const SLib_aux_echo*)a, (const SLib_aux_echo*)b, f);
    } else if (a->type == 1) {
        Private_SetFx((const SLib_aux_reverb*)a, (const SLib_aux_reverb*)b, f);
    } else if (a->type == 6) {
        Private_SetFx((const SLib_aux_chorus*)a, (const SLib_aux_chorus*)b, f);
    }
}

// NONMATCHING: 95% switch lowered as if-chains; 28 bytes longer
extern "C" void fn_801E135C(void* self) {
    char* t = (char*)self;
    if (FLD<long>(t, 0x62C) == 0) return;
    {
        short sw_ = (short)(FLD<short>(t, 0x10C));
        if (sw_ == 1) {
            CopySettings__15SLib_aux_slot_SFP17AXFX_REVERBHI_EXPPCQ210AXFX_cache8t_reverb(t + 0x158, t + 0x110);
            CopySettings__15SLib_aux_slot_SFP22AXFX_REVERBHI_EXP_DPL2PC17AXFX_REVERBHI_EXP(t + 0x2A0, t + 0x158);
        }
        else if (sw_ == 0) {
            CopySettings__15SLib_aux_slot_SFP14AXFX_DELAY_EXPPCQ210AXFX_cache7t_delay(t + 0x418, t + 0x138);
            CopySettings__15SLib_aux_slot_SFP19AXFX_DELAY_EXP_DPL2PC14AXFX_DELAY_EXP(t + 0x470, t + 0x418);
        }
        else if (sw_ == 6) {
            CopySettings__15SLib_aux_slot_SFP15AXFX_CHORUS_EXPPCQ210AXFX_cache8t_chorus(t + 0x4D0, t + 0x148);
            CopySettings__15SLib_aux_slot_SFP20AXFX_CHORUS_EXP_DPL2PC15AXFX_CHORUS_EXP(t + 0x570, t + 0x4D0);
        }
    }
    long m = fn_802F4450();
    if ((short)m != FLD<short>(t, 0x10E)) {
        FLD<short>(t, 0x10E) = (short)m;
        FLD<long>(t, 0x62C) |= 1;
    }
    if (FLD<short>(t, 0x10E) == 2) {
        {
            short sw_ = (short)(FLD<short>(t, 0x10C));
            if (sw_ == 1) {
                if (FLD<long>(t, 0x62C) & 1) {
                    AXFXReverbHiExpInitDpl2(t + 0x2A0);
                    lbl_8044FDD8[FLD<long>(t, 4)]((void*)AXFXReverbHiExpCallbackDpl2, t + 0x2A0, (void*)AXFXReverbHiExpCallbackDpl2);
                } else if (FLD<long>(t, 0x62C) & 4) {
                    AXFXReverbHiExpSettingsDpl2(t + 0x2A0);
                } else if (FLD<long>(t, 0x62C) & 2) {
                    AXFXReverbHiExpSettingsUpdateDpl2(t + 0x2A0);
                }
            }
            else if (sw_ == 6) {
                if (FLD<long>(t, 0x62C) & 1) {
                    AXFXChorusExpInitDpl2(t + 0x570);
                    lbl_8044FDD8[FLD<long>(t, 4)]((void*)fn_802FAC60, t + 0x570, (void*)fn_802FAC60);
                } else if (FLD<long>(t, 0x62C) & 4) {
                    AXFXChorusExpSettingsDpl2(t + 0x570);
                } else if (FLD<long>(t, 0x62C) & 2) {
                    fn_802FAA20(t + 0x570);
                }
            }
            else if (sw_ == 0) {
                if (FLD<long>(t, 0x62C) & 1) {
                    fn_802F9190(t + 0x470);
                    lbl_8044FDD8[FLD<long>(t, 4)]((void*)fn_802F9650, t + 0x470, (void*)fn_802F9650);
                } else if (FLD<long>(t, 0x62C) & 4) {
                    fn_802F93C0(t + 0x470);
                } else if (FLD<long>(t, 0x62C) & 2) {
                    fn_802F94F0(t + 0x470);
                }
            }
            else {
                lbl_8044FDD8[FLD<long>(t, 4)]((void*)0, (void*)0, (void*)lbl_8044FDD8);
            }
        }
    } else {
        {
            short sw_ = (short)(FLD<short>(t, 0x10C));
            if (sw_ == 1) {
                if (FLD<long>(t, 0x62C) & 1) {
                    AXFXReverbHiExpInit(t + 0x158);
                    lbl_8044FDD8[FLD<long>(t, 4)]((void*)AXFXReverbHiExpCallback, t + 0x158, (void*)AXFXReverbHiExpCallback);
                } else if (FLD<long>(t, 0x62C) & 4) {
                    AXFXReverbHiExpSettings(t + 0x158);
                } else if (FLD<long>(t, 0x62C) & 2) {
                    AXFXReverbHiExpSettingsUpdate(t + 0x158);
                }
            }
            else if (sw_ == 6) {
                if (FLD<long>(t, 0x62C) & 1) {
                    AXFXChorusExpInit(t + 0x4D0);
                    lbl_8044FDD8[FLD<long>(t, 4)]((void*)fn_802FA000, t + 0x4D0, (void*)fn_802FA000);
                } else if (FLD<long>(t, 0x62C) & 4) {
                    AXFXChorusExpSettings(t + 0x4D0);
                } else if (FLD<long>(t, 0x62C) & 2) {
                    fn_802F9DC0(t + 0x4D0);
                }
            }
            else if (sw_ == 0) {
                if (FLD<long>(t, 0x62C) & 1) {
                    fn_802F86F0(t + 0x418);
                    lbl_8044FDD8[FLD<long>(t, 4)]((void*)fn_802F8D10, t + 0x418, (void*)fn_802F8D10);
                } else if (FLD<long>(t, 0x62C) & 4) {
                    fn_802F89C0(t + 0x418);
                } else if (FLD<long>(t, 0x62C) & 2) {
                    fn_802F8B50(t + 0x418);
                }
            }
            else {
                lbl_8044FDD8[FLD<long>(t, 4)]((void*)0, (void*)0, (void*)lbl_8044FDD8);
            }
        }
    }
    if (FLD<short>(t, 0x10C) != FLD<short>(t, 0x624) || FLD<short>(t, 0x10E) != FLD<short>(t, 0x626)) {
        ((SLib_aux_slot_S*)self)->FreeAXFX(FLD<short>(t, 0x626), FLD<short>(t, 0x626));
        FLD<short>(t, 0x624) = FLD<short>(t, 0x10C);
        FLD<short>(t, 0x626) = FLD<short>(t, 0x10E);
    }
    FLD<long>(t, 0x62C) = 0;
}

void SLib_aux_slot_S::RegisterSend(long n) {
    if (n > -1000) L(0x630) = L(0x630) + 1;
}

void SLib_aux_slot_S::FreeAXFX(long type, long mode) {
    if (type == 1) {
        if (mode == 2) AXFXReverbHiExpShutdownDpl2((char*)this + 0x2A0);
        else AXFXReverbHiExpShutdown((char*)this + 0x158);
    } else if (type == 6) {
        if (mode == 2) fn_802FABD0((char*)this + 0x570);
        else fn_802F9F70((char*)this + 0x4D0);
    } else if (type == 0) {
        if (mode == 2) fn_802F95C0((char*)this + 0x470);
        else fn_802F8C60((char*)this + 0x418);
    }
}

// NONMATCHING: 99% only the vtable symbol name differs (lbl_8044FE18 in target)
SLib_buffer_S::SLib_buffer_S() {
}

// NONMATCHING: 99% only the vtable symbol name differs in the deleting path
SLib_buffer_S::~SLib_buffer_S() {
    ShutDown();
    if (*(long*)((char*)this + 0x210) != 0) vf36();
    if (*(void**)((char*)this + 0x234) != 0) DestroyStream();
}

// NONMATCHING: 92% register allocation (target keeps this in r29, loop counters in r27/r28, base lis in r28); logic verified
long SLib_buffer_S::b_CreateStream(SLib* s, const SLib_file* f) {
    void* info = fn_80007368(lbl_804A807C);
    FLD<void*>(this, 0x234) = fn_800400DC(lbl_804A807C, 0x24, FLD<unsigned long>(info, 0x24));
    memset(FLD<void*>(this, 0x234), 0, 0x24);
    unsigned long m = FLD<unsigned short>(this, 0x1E0);
    unsigned long n = m * vf39();
    void* info2 = fn_80007368(lbl_804A807C);
    void* buf = fn_800401B0(lbl_804A807C, n, 0x20, FLD<unsigned long>(info2, 0x24));
    FLD<void*>(SLib_StreamGet(this), 0x1C) = buf;
    memset(FLD<void*>(SLib_StreamGet(this), 0x1C), 0, m * vf39());
    unsigned long cnt = u_GetStreamSegmentCount();
    void* info3 = fn_80007368(lbl_804A807C);
    void* arr = fn_800400DC(lbl_804A807C, cnt * 8 + 0x10, FLD<unsigned long>(info3, 0x24));
    void* hist = __construct_new_array(arr, (void*)__ct__19SLib_buffer_historyFv, 0, 8, cnt);
    FLD<void*>(SLib_StreamGet(this), 0x20) = hist;
    unsigned long i = 0;
    unsigned long off = 0;
    while (i < u_GetStreamSegmentCount()) {
        if (((SLib_buffer_history*)(FLD<char*>(SLib_StreamGet(this), 0x20) + off))->b_Create(0x40) == 0) break;
        i++;
        off += 8;
    }
    char* base = FLD<char*>(SLib_StreamGet(this), 0x1C);
    unsigned long sz = vf39();
    char* voices = FLD<char*>(this, 0x230);
    unsigned long r30 = 0;
    unsigned long r31 = 0;
    if (FLD<short>(voices, 0x2C) == 0xA) {
        sz = sz >> 1;
        r30 = ((unsigned long)base + 0x80000000) >> 1;
        r31 = r30 + sz - 1;
    } else if (FLD<short>(voices, 0x2C) == 0) {
        sz = sz << 1;
        unsigned long t = ((unsigned long)base + 0x80000000) << 1;
        r31 = t + sz - 1;
        r30 = t + 2;
    }
    unsigned long k = 0;
    unsigned long eoff = 0;
    for (; k < FLD<unsigned short>(this, 0x1E0); k++) {
        char* el = FLD<char*>(this, 0x230) + eoff;
        FLD<unsigned short>(el, 0x2E) = 1;
        FLD<unsigned long>(FLD<char*>(this, 0x230) + eoff, 0x30) = r30;
        FLD<unsigned long>(FLD<char*>(this, 0x230) + eoff, 0x34) = r31;
        r31 += sz;
        FLD<unsigned long>(FLD<char*>(this, 0x230) + eoff, 0x38) = r30;
        r30 += sz;
        eoff += 0x58;
    }
    ((SLib_instance_S*)this)->vf32(0);
    SetFrequency(FLD<long>(this, 0xD4));
    fn_801E2488(this, 0);
    return 1;
}

unsigned long SLib_buffer_S::u_GetStreamBufferSize() const {
    return 0x10000 - 0x6100;
}

extern "C" unsigned long fn_801E1B70() {
    return 3;
}

// NONMATCHING: 97% loop body register allocation; 4 bytes longer
void SLib_buffer_S::DestroyStream() {
    if (SLib_StreamGet(this)->buf) fn_800403C4(lbl_804A807C, SLib_StreamGet(this)->buf);
    SLib_StreamGet(this)->buf = 0;
    if (SLib_StreamGet(this)->hist != 0) {
        unsigned long off = 0;
        for (unsigned long i = 0; i < u_GetStreamSegmentCount(); i++) {
            ((SLib_buffer_history*)((char*)SLib_StreamGet(this)->hist + off))->Destroy();
            off += 8;
        }
        if (SLib_StreamGet(this)->hist != 0) fn_800403C4(lbl_804A807C, (char*)SLib_StreamGet(this)->hist - 0x10);
    }
    SLib_StreamGet(this)->hist = 0;
    if (SLib_StreamGet(this) != 0) fn_800403C4(lbl_804A807C, SLib_StreamGet(this));
    *(SLib_stream_**)((char*)this + 0x234) = 0;
}

// NONMATCHING: 78% register allocation and loop layout (target keeps filled in r27, obj in r26); logic checked block by block against the asm, 0x5050 path included
extern "C" void fn_801E1C60(void* self) {
    char* t = (char*)self;
    if (FLD<long>(t, 0x210) != 0 && FLD<char*>(t, 0x234) != 0) {
    unsigned long filled = 0;
    unsigned short n = FLD<unsigned short>(t, 0x1E0);
    char* buf = (char*)fn_80040290(lbl_804A807C, ((SLib_buffer_S*)t)->vf39() * n);
    memset(buf, 0, ((SLib_buffer_S*)t)->vf39() * FLD<unsigned short>(t, 0x1E0));
    FLD<unsigned long>(t, 0x21C) = 0;
    FLD<unsigned long>(t, 0x20C) = 0;
    while (FLD<unsigned long>(t, 0x20C) < 2) {
        FLD<unsigned long>(t, 0x218) = 0;
        unsigned long idx = FLD<unsigned long>(t, 0x20C);
        while (FLD<unsigned long>(t, 0x218) < FLD<unsigned long>(t, 0x204 + idx * 4)) {
            FLD<unsigned long>(t, 0x21C) = 0;
            idx = FLD<unsigned long>(t, 0x20C);
            char* arr = FLD<char*>(t, 0x1FC + idx * 4);
            unsigned long i = FLD<unsigned long>(t, 0x218);
            if (FLD<void*>(arr, i * 8) != 0) {
                char* obj = FLD<char*>(arr, i * 8);
                unsigned long size = FLD<unsigned long>(arr, i * 8 + 4);
                unsigned long cap = size / FLD<unsigned short>(t, 0x1E0);
                unsigned long room = ((SLib_buffer_S*)t)->vf39() - filled;
                if (cap < room) room = cap;
                FLD<unsigned long>(t, 0x21C) = room;
                if (FLD<unsigned long>(FLD<char*>(obj, 0x8), 0x60) & 2) {
                    unsigned long cnt = FLD<unsigned long>(t, 0x21C);
                    unsigned long nb = cnt * FLD<unsigned short>(t, 0x1E0);
                    memcpy(buf + filled * FLD<unsigned short>(t, 0x1E0), (const void*)fn_801D2068(0, cnt), nb);
                } else {
                    char* dec = FLD<char*>(FLD<char*>(obj, 0x8), 0x3C);
                    char* vp = *(char**)dec;
                    unsigned long nb = FLD<unsigned long>(t, 0x21C) * FLD<unsigned short>(t, 0x1E0);
                    ((void (*)(void*, void*, unsigned long, unsigned long))(*(void**)(vp + 0x24)))(dec, buf + filled * FLD<unsigned short>(t, 0x1E0), nb, fn_801D2068(0));
                }
                unsigned long q = filled / ((SLib_buffer_S*)t)->vf40();
                unsigned long per2 = ((SLib_buffer_S*)t)->vf40();
                AddCluster__19SLib_buffer_historyFUlUlPC9SLib_file(FLD<char*>(FLD<char*>(t, 0x234), 0x20) + q * 8, filled % per2, 0, obj, (filled / per2) * per2);
                filled += FLD<unsigned long>(t, 0x21C);
            } else if (FLD<unsigned long>(arr, i * 8 + 4) != 0) {
                unsigned long q = filled / ((SLib_buffer_S*)t)->vf40();
                unsigned long per2 = ((SLib_buffer_S*)t)->vf40();
                AddCluster__19SLib_buffer_historyFUlUlPC9SLib_file(FLD<char*>(FLD<char*>(t, 0x234), 0x20) + q * 8, filled % per2, 0, 0, (filled / per2) * per2);
                unsigned long sz = FLD<unsigned long>(arr, i * 8 + 4) / FLD<unsigned short>(t, 0x1E0);
                if (FLD<unsigned short>(FLD<char*>(FLD<char*>(t, 0xC), 0x8), 0x40) == 0x5050) {
                    sz = ((sz >> 1) * 8) / 14;
                }
                unsigned long room = ((SLib_buffer_S*)t)->vf39() - filled;
                if (sz < room) room = sz;
                FLD<unsigned long>(t, 0x21C) = room & 0xFFFFFFF8;
                filled += FLD<unsigned long>(t, 0x21C);
            } else {
                unsigned long q = filled / ((SLib_buffer_S*)t)->vf40();
                unsigned long per2 = ((SLib_buffer_S*)t)->vf40();
                AddCluster__19SLib_buffer_historyFUlUlPC9SLib_file(FLD<char*>(FLD<char*>(t, 0x234), 0x20) + q * 8, filled % per2, 0, 0, (filled / per2) * per2);
                FLD<unsigned long>(FLD<char*>(t, 0x234), 0x14) = filled;
                FLD<unsigned long>(FLD<char*>(t, 0x234), 0x10) = 0x80000000;
                filled = ((SLib_buffer_S*)t)->vf39();
            }
            if (filled < ((SLib_buffer_S*)t)->vf39()) {
                FLD<unsigned long>(t, 0x218) = FLD<unsigned long>(t, 0x218) + 1;
                continue;
            }
            break;
        }
        if (filled < ((SLib_buffer_S*)t)->vf39()) {
            FLD<unsigned long>(t, 0x20C) = FLD<unsigned long>(t, 0x20C) + 1;
            continue;
        }
        break;
    }
    if (FLD<unsigned long>(t, 0x20C) > 1) FLD<unsigned long>(t, 0x20C) = 0;
    for (unsigned long ch = 0; ch < FLD<unsigned short>(t, 0x1E0); ch++) {
        unsigned long lanes = 2;
        if (FLD<unsigned short>(FLD<char*>(FLD<char*>(t, 0xC), 0x8), 0x40) == 0x5050) lanes = 8;
        unsigned long off = ch * ((SLib_buffer_S*)t)->vf39();
        SLib_DemuxChannel__FPUcPUcUlUlUlUl((unsigned char*)FLD<char*>(FLD<char*>(t, 0x234), 0x1C) + off, (unsigned char*)buf, filled, ch, FLD<unsigned short>(t, 0x1E0), lanes);
    }
    DCFlushRange(FLD<void*>(FLD<char*>(t, 0x234), 0x1C), FLD<unsigned short>(t, 0x1E0) * ((SLib_buffer_S*)t)->vf39());
    fn_80040488(lbl_804A807C, buf);
    FLD<unsigned long>(FLD<char*>(t, 0x234), 0x8) = 0;
    if (FLD<long>(FLD<char*>(t, 0x230), 0x2C) == 0) {
        unsigned long off = 0;
        unsigned long v = 0;
        while (v < FLD<unsigned short>(t, 0x1E0)) {
            char* el = FLD<char*>(t, 0x230) + off;
            if (FLD<void*>(el, 0) != 0) {
                short loop[3];
                loop[0] = *(short*)(0x80000000 + ((unsigned long)(FLD<unsigned long>(el, 0x30) - 2) >> 1));
                loop[1] = 0;
                loop[2] = 0;
                AXSetVoiceAdpcmLoop(FLD<void*>(FLD<char*>(t, 0x230), off), loop);
            }
            v++;
            off += 0x58;
        }
    }
    }
}

extern "C" unsigned long fn_801E2180(void* self, unsigned long n) {
    return 0x3500;
}



// NONMATCHING: 97% one extra instruction in the reset loop
extern "C" void fn_801E2188(void* self, long flag) {
    if (FLD<char*>(self, 0x234) == 0) {
        fn_801E2488(self, 0);
        return;
    }
    FLD<unsigned long>(FLD<char*>(self, 0x234), 0x14) = 0;
    unsigned long i = 0;
    unsigned long off = 0;
    FLD<unsigned long>(FLD<char*>(self, 0x234), 0x10) = 0;
    FLD<unsigned long>(FLD<char*>(self, 0x234), 0x8) = 0;
    FLD<unsigned long>(FLD<char*>(self, 0x234), 0x4) = 0;
    FLD<unsigned long>(FLD<char*>(self, 0x234), 0xC) = 0;
    FLD<unsigned long>(self, 0x21C) = 0;
    FLD<unsigned long>(self, 0x20C) = 0;
    for (; i < ((SLib_buffer_S*)self)->u_GetStreamSegmentCount(); i++) {
        ((SLib_buffer_history*)(FLD<char*>(FLD<char*>(self, 0x234), 0x20) + off))->Reset();
        off += 8;
    }
    ((SLib_buffer_S*)self)->SetFrequency(FLD<long>(self, 0xD4));
    fn_801E2488(self, 0);
    if (flag != 0) fn_801E1C60(self);
}

extern "C" void fn_801E2260(void* self, unsigned long arg) {
    ((SLib_buffer_S*)self)->Play(arg);
    ((SLib_instance_S*)self)->vf34(arg);
}


// NONMATCHING: 91% register allocation of the voice loop counters
extern "C" void fn_801E22A8(void* self) {
    unsigned long i = 0;
    unsigned long off = 0;
    if (FLD<unsigned long>(self, 0x8) & 0x20000000) {
        FLD<long>(FLD<char*>(self, 0x230), 0x50) = 1;
        if (FLD<char*>(self, 0x234) != 0) {
            FLD<long>(self, 0x10) = 1;
            ((SLib_instance_S*)self)->vf35(1);
        }
        return;
    }
    if (FLD<char*>(self, 0x234) != 0) {
        unsigned short n = FLD<unsigned short>(self, 0x1E0);
        i = 0;
        off = 0;
        for (; i < n; i++, off += 0x58) {
            if (FLD<void*>(FLD<char*>(self, 0x230), off) == 0) {
                SLib_Ax_AssignVoice__FPQ215SLib_instance_S11tt_Resource(FLD<char*>(self, 0x230) + off);
            }
            if (FLD<void*>(FLD<char*>(self, 0x230), off) == 0) {
                fn_801E7258(self, 1);
                return;
            }
        }
        for (i = 0, off = 0; i < n; i++, off += 0x58) {
            AXSetVoiceState(FLD<void*>(FLD<char*>(self, 0x230), off), 1);
        }
        ((SLib_instance_S*)self)->vf35(1);
        return;
    }
    unsigned long n = FLD<unsigned short>(self, 0x1E0);
    i = 0;
    off = 0;
    unsigned long loop = FLD<long>(self, 0x10) != 0;
    for (; i < n; i++, off += 0x58) {
        char* el = FLD<char*>(self, 0x230) + off;
        if (loop != FLD<unsigned short>(el, 0x2E)) {
            FLD<unsigned short>(el, 0x2E) = (unsigned short)loop;
            if (FLD<void*>(el, 0) != 0) {
                AXSetVoiceLoop(FLD<void*>(el, 0), FLD<unsigned short>(el, 0x2E));
            }
        }
        if (FLD<void*>(FLD<char*>(self, 0x230), off) == 0) {
            SLib_Ax_AssignVoice__FPQ215SLib_instance_S11tt_Resource(FLD<char*>(self, 0x230) + off);
        }
        if (FLD<void*>(FLD<char*>(self, 0x230), off) == 0) {
            fn_801E7258(self, 0);
            return;
        }
    }
    for (i = 0, off = 0; i < n; i++, off += 0x58) {
        AXSetVoiceState(FLD<void*>(FLD<char*>(self, 0x230), off), 1);
    }
}

// NONMATCHING: 91% register allocation in the voice loop; 4 bytes longer
extern "C" void fn_801E2488(void* self, unsigned long arg) {
    unsigned short n = FLD<unsigned short>(self, 0x1E0);
    unsigned long tmp;
    unsigned long base;
    if (FLD<char*>(self, 0x234) != 0) {
        base = FLD<unsigned long>(FLD<char*>(self, 0x234), 0x1C);
        tmp = ((SLib_buffer_S*)self)->vf39();
    } else {
        base = fn_801D2068(FLD<char*>(FLD<char*>(self, 0xC), 0x8), (long*)&tmp);
        tmp = tmp / n;
    }
    char* voices = FLD<char*>(self, 0x230);
    unsigned long hi = base + 0x80000000;
    unsigned long addr;
    if (FLD<unsigned short>(voices, 0x2C) == 0xA) {
        tmp = tmp >> 1;
        addr = arg >> 1;
        hi = hi >> 1;
    } else {
        addr = ((arg >> 3) << 4) + 2;
        tmp = tmp << 1;
        hi = hi << 1;
    }
    addr = addr + hi;
    unsigned long c = 0;
    unsigned long roff = 0;
    for (; c < n; c++) {
        char* el = FLD<char*>(self, 0x230) + roff;
        FLD<unsigned long>(el, 0x38) = addr;
        if (FLD<void*>(FLD<char*>(self, 0x230), roff) != 0) {
            AXSetVoiceCurrentAddr(FLD<void*>(FLD<char*>(self, 0x230), roff), FLD<unsigned long>(FLD<char*>(self, 0x230) + roff, 0x38));
        }
        addr += tmp;
        roff += 0x58;
    }
    if (FLD<unsigned long>(self, 0x8) & 0x20000000) {
        FLD<unsigned long>(FLD<char*>(self, 0x230), 0x54) = arg;
    }
}

extern "C" unsigned long fn_801E25A8(void* self) {
    if (FLD<char*>(self, 0x234) != 0) {
        return ((SLib_buffer_S*)self)->vf39();
    }
    char* w = FLD<char*>(self, 0xC);
    if (w != 0) {
        char* wv = FLD<char*>(w, 0x8);
        if (wv != 0) {
            unsigned long d = FLD<unsigned short>(self, 0x1E0);
            return ((SLib_wave*)wv)->u32_GetDataBufferSize() / d;
        }
    }
    return 0;
}

// NONMATCHING: 95% float conversion store order and hist reload in the fall-through path; logic verified
extern "C" long fn_801E261C(void* self, long arg1) {
    unsigned long var = 0;
    if (FLD<long>(self, 0x210) == 0) {
        char* st = FLD<char*>(self, 0x230);
        if (FLD<unsigned long>(st, 0) != 0) {
            var = fn_801E0540((long)FLD<unsigned long>(st, 0));
        } else if (FLD<unsigned long>(self, 0x8) & 0x20000000) {
            var = FLD<unsigned long>(st, 0x54);
        }
        return ((long (*)(void*, unsigned long))fn_801E7214)(self, var);
    }
    if (arg1 != 0) {
        char* st = FLD<char*>(self, 0x230);
        if (FLD<unsigned long>(st, 0) != 0) {
            var = fn_801E0540((long)FLD<unsigned long>(st, 0));
        } else if (FLD<unsigned long>(self, 0x8) & 0x20000000) {
            var = FLD<unsigned long>(st, 0x54);
        }
        char* hist = FLD<char*>(self, 0x234);
        float f1;
        if (FLD<unsigned long>(hist, 0x4) <= var) {
            float fv = (float)var;
            float fh = (float)FLD<unsigned long>(hist, 0x4);
            f1 = fv - fh;
        } else {
            float f2 = (float)((SLib_buffer_S*)self)->vf39();
            f1 = (float)var + (f2 - (float)FLD<unsigned long>(hist, 0x4));
        }
        FLD<long>(hist, 0xC) = FLD<long>(hist, 0xC) + (long)((0.5f * f1) + 0.5f);
        FLD<unsigned long>(FLD<char*>(self, 0x234), 0x4) = var;
        return ((long (*)(void*, unsigned long))fn_801E7214)(self, FLD<long>(FLD<char*>(self, 0x234), 0xC) * 2);
    }
    char* st = FLD<char*>(self, 0x230);
    if (FLD<unsigned long>(st, 0) != 0) {
        var = fn_801E0540((long)FLD<unsigned long>(st, 0));
    } else if (FLD<unsigned long>(self, 0x8) & 0x20000000) {
        var = FLD<unsigned long>(st, 0x54);
    }
    unsigned long idx = var / ((SLib_buffer_S*)self)->vf40();
    unsigned long rem = var % ((SLib_buffer_S*)self)->vf40();
    void* cl = pt_GetCluster__19SLib_buffer_historyFUl(FLD<char*>(FLD<char*>(self, 0x234), 0x20) + idx * 8, rem);
    if (cl != 0) {
        return (long)FLD<unsigned long>(cl, 0x4) + ((long (*)(void*, unsigned long))fn_801E7214)(self, rem - FLD<unsigned short>(cl, 0x8));
    }
    return -1;
}

// NONMATCHING: 92% float scheduling of the upper clamp
extern "C" void fn_801E285C(void* self, float v) {
    if (FLD<long>(self, 0x210) == 0) {
        char* w = FLD<char*>(FLD<char*>(self, 0xC), 0x8);
        unsigned long n64 = FLD<unsigned long>(w, 0x64);
        unsigned long n44 = FLD<unsigned long>(w, 0x44);
        float top = (float)n64 / (float)n44;
        if (v < 0.0f) {
            v = 0.0f;
        } else if (v > top) {
            v = top;
        }
        unsigned long t = FLD<unsigned long>(w, 0x44);
        fn_801E2488(self, fn_802A61DC(v * (float)t));
    }
}
