// IO (Wii remote / KPAD layer) engine functions, 0x80027C64-0x80028C14 (packet D0058).
// Pad slot (stride 0x1580, base lbl_8054DBF0): +0x00 buttons, +0x04 buttons of the previous frame,
// +0x08 KPAD/WPAD channel handle, +0x188 DPD state, +0x18C DPD request, +0x198 pose (4 or 5 = active),
// +0x19C active flag, +0x1A0 zero, +0x258 16 samples of three floats (stride 0xF0, read by fn_80027F60 at +0
// and fn_80027FC0 at +0xC), +0x10AC mode (1 = connected), +0x10B0 value, +0x10C0 motor running,
// +0x1518/+0x1519 flags, +0x1520 alarm, +0x1570 callback flag.
#include "LyN/lyn.h"

struct Vec2 {
    float x;
    float y;
    Vec2& operator=(const Vec2& v);
};

class IO_WiiPad {
public:
    void Init(int index);
    void StopMotor(unsigned long flags);
    void StartNunchuckConnection();

    long buttons;                     // +0x00
    long buttonsPrev;                 // +0x04
    long handle;                      // +0x08
    char pad0c[0x188 - 0x0c];
    unsigned long dpdState;           // +0x188
    unsigned long dpdWant;            // +0x18C
    char pad190[0x198 - 0x190];
    long pose;                        // +0x198
    long active;                      // +0x19C
    long zero1a0;                     // +0x1A0
    char pad1a4[0x10ac - 0x1a4];      // +0x258: sample ring (see header)
    long mode;                        // +0x10AC
    long value10b0;                   // +0x10B0
    char pad10b4[0x10c0 - 0x10b4];
    unsigned char motorOn;            // +0x10C0
    char pad10c1[0x1518 - 0x10c1];
    unsigned char flag1518;           // +0x1518
    unsigned char flag1519;           // +0x1519
    char pad151a[0x1520 - 0x151a];
    char alarm[0x1570 - 0x1520];      // +0x1520 OSAlarm
    unsigned char flag1570;           // +0x1570
    char pad1571[0x1580 - 0x1571];
};

extern char* lbl_8054DBF0;            // base of the pad-slot array (pointer, sda21)
extern unsigned char lbl_8054DC00;    // flag set by fn_80027E60
extern long lbl_8054DC04;             // set by IO_WiiPad::StartNunchuckConnection
extern char IO_JoyMutex[0x18];        // OSMutex
extern char lbl_804A807C[];           // heap used by WPADalloc32 / WPADfree32
extern char lbl_80423F48[0x14];       // "nand/BatteryLow.tpl" style resource name (passed to fn_8038D63C)
extern float lbl_8054F298;            // 0.0625f

// SDK and engine functions
extern "C" void KPADInit();
extern "C" void KPADEnableDPD(long chan);
extern "C" void KPADDisableDPD(long chan);
extern "C" void WPADDisconnect(long chan);
extern "C" long WPADIsDpdEnabled(long chan);
extern "C" void WPADControlMotor(long chan, long on);
extern "C" void OSSetAlarmUserData(void* alarm, void* data);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, long flag);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" char* __construct_new_array(char* block, void (*ctor)(void*), void (*dtor)(void*), long size, long count);
extern "C" void __dt__9IO_WiiPadFv(void* self);
extern "C" void fn_80027908(void* self);
extern "C" void fn_802C2A30(void* alarm);
extern "C" void fn_802C9720(void* mutex);
extern "C" void fn_802C9760(void* mutex);
extern "C" void fn_802C9840(void* mutex);
extern "C" void fn_802DC6A0(void* alloc, void* free);
extern "C" void fn_8002770C(long chan);
extern "C" void fn_8038D5BC(long a, long b);
extern "C" void fn_8038D63C(long a, void* name);
extern "C" void fn_8038D920(long a);
extern "C" unsigned char fn_8036AC40(long handle);
extern "C" void fn_80028020(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);
extern "C" long fn_80028A94(long* pad);
void SpeakerTurnOff(int chan);
void SpeakerProcessStart();

inline IO_WiiPad* IO_PadSlot(long pad) {
    return (IO_WiiPad*)(lbl_8054DBF0 + pad * 0x1580);
}

void* WPADalloc32(unsigned long size) { return fn_800401B0(lbl_804A807C, size, 0x20, 0x12); }

long WPADfree32(void* p) {
    fn_800403C4(lbl_804A807C, p);
    return 1;
}

extern "C" void fn_80027C64(IO_WiiPad* self) {
    SpeakerTurnOff(self->handle);
    fn_8002770C(self->handle);
    self->StopMotor(0);
    WPADDisconnect(self->handle);
}

extern "C" void fn_80027CF8() { fn_8038D920(2); }

void WPADGetInfo_Callback(long chan, long event) {
    switch (event) {
    case 0:
        IO_PadSlot(chan)->flag1570 = 1;
        break;
    case -1:
        IO_PadSlot(chan)->flag1570 = 0;
        break;
    }
}

void IO_WiiPad::StopMotor(unsigned long flags) {
    if (flags != 0 || this->motorOn != 0) {
        fn_802C9760(IO_JoyMutex);
        WPADControlMotor(this->handle, 0);
        fn_802C9840(IO_JoyMutex);
    }
    this->value10b0 = 0;
    this->motorOn = 0;
}

extern "C" void fn_80027DAC(IO_WiiPad* self) {
    if (self->dpdWant != self->dpdState && self->mode == 1) {
        if (self->dpdWant != 0) {
            KPADEnableDPD(self->handle);
        } else {
            KPADDisableDPD(self->handle);
        }
        self->dpdState = WPADIsDpdEnabled(self->handle);
    }
}

extern "C" void fn_80027E18(IO_WiiPad* self, long mode) {
    if (mode == 1) {
        self->dpdState = WPADIsDpdEnabled(self->handle);
    } else {
        self->dpdState = 2;
    }
}

extern "C" void fn_80027EA0(IO_WiiPad* self);

extern "C" void fn_80027E60(IO_WiiPad* self, unsigned char kind) {
    if (!lbl_8054DC00) {
        lbl_8054DC00 = 1;
    }
    if (kind == 1) {
        self->pose = 4;
    } else if (kind == 2) {
        self->pose = 5;
    }
    fn_80027EA0(self);
}

extern "C" void fn_80027EA0(IO_WiiPad* self) {
    self->zero1a0 = 0;
    self->active = 1;
    fn_802C2A30(self->alarm);
    OSSetAlarmUserData(self->alarm, 0);
    self->flag1518 = 0;
    self->flag1519 = 0;
}

extern "C" long fn_80027EF4(IO_WiiPad* self) {
    unsigned char s;
    if (!lbl_8054DC00) return 0;
    s = fn_8036AC40(self->handle);
    if (s == 0) return 0;
    if (s == 4) return 1;
    return s == 5 ? 2 : 0;
}

// NONMATCHING: 91% register allocation of the 16-sample sum (constant hoisted into f2/f1 instead of f3)
extern "C" void fn_80027F60(IO_WiiPad* self, MTH_tt_Vector3* out) {
    long k;
    float c = lbl_8054F298;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    for (k = 0; k < 16; k++) {
        MTH_tt_Vector3* s = (MTH_tt_Vector3*)((char*)self + 0x258 + k * 0xF0);
        out->x += s->x * c;
        out->y += s->y * c;
        out->z += s->z * c;
    }
}

// NONMATCHING: 91% register allocation of the 16-sample sum (constant hoisted into f2/f1 instead of f3)
extern "C" void fn_80027FC0(IO_WiiPad* self, MTH_tt_Vector3* out) {
    long k;
    float c = lbl_8054F298;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    for (k = 0; k < 16; k++) {
        MTH_tt_Vector3* s = (MTH_tt_Vector3*)((char*)self + 0x264 + k * 0xF0);
        out->x += s->x * c;
        out->y += s->y * c;
        out->z += s->z * c;
    }
}

extern "C" void fn_80028020(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

extern "C" void fn_8002803C() {
    fn_802C9720(IO_JoyMutex);
    fn_802C9760(IO_JoyMutex);
    fn_802DC6A0((void*)WPADalloc32, (void*)WPADfree32);
    KPADInit();
    {
        char* block = (char*)fn_800400DC(lbl_804A807C, 0x5610, 0x12);
        lbl_8054DBF0 = __construct_new_array(block, fn_80027908, __dt__9IO_WiiPadFv, 0x1580, 4);
    }
    for (long i = 0; i < 4; i++) {
        IO_PadSlot(i)->Init(i);
    }
    fn_802C9840(IO_JoyMutex);
    SpeakerProcessStart();
}

void IO_WiiPad::StartNunchuckConnection() {
    fn_8038D5BC(2, 0xfa0);
    fn_8038D63C(2, lbl_80423F48);
    lbl_8054DC04 = 1;
}

// Per-frame KPAD read (fn_80028138). Per pad slot: KPADRead into the sample buffer at +0x1A8 (stride 0xF0,
// up to 16 samples), OR of the buttons, best-sample pick (confidence byte +0x206 vs +0xF6), the MotionPlus
// alarm / state machine (+0x198/+0x19C, alarm at +0x1520), DPD and extension status, the rumble timer and the
// extension pointer. Logic follows the asm; the register and branch layout is not matched yet.
#define IO_AT(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" long KPADRead(long chan, void* buf, long count);
extern "C" void KPADReadEx(long chan, void* buf, long count, long* err);
extern "C" void KPADGetUnifiedWpadStatus(long chan, void* buf, long count);
extern "C" long WPADProbe(long chan, unsigned long* type);
extern "C" void WPADGetInfoAsync(long chan, void* info, void (*cb)(long, long));
extern "C" void KPADSetMplsWorkarea();
extern "C" unsigned long fn_8036AD80();
extern "C" void fn_8036AC10(long chan, long v);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" unsigned long OSDisableInterrupts();
extern "C" void OSRestoreInterrupts(unsigned long level);
extern "C" void* OSGetAlarmUserData(void* alarm);
extern "C" void OSSetAlarm(void* alarm, unsigned long long tick, void (*handler)());
extern "C" float fn_800279B0();
extern "C" long fn_80024D34();
extern "C" void fn_8038D710(long a, long b);
extern "C" void fn_802C9760(void* mutex);
extern "C" void fn_802C9840(void* mutex);
extern "C" void fn_802C2A30(void* alarm);
extern "C" void OSSetAlarmUserData(void* alarm, void* data);
extern "C" void WPADControlMotor(long chan, long on);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, long flag);
extern "C" void fn_80027DAC(IO_WiiPad* self);
extern "C" void fn_8036AC10(long chan, long v);
void ResetMPLSCallbackStatusBuf();
struct stWiimoteDPDExt;
void IO_JOystickWiimoteComputeExtensivePointer(stWiimoteDPDExt* dpd, long chan, unsigned long flag);

extern long lbl_8054DBF4;               // MPLS work area (pointer, written by fn_8036AD80 / fn_800401B0)
extern unsigned char lbl_8054D0E0;      // rumble / DPD level
extern float lbl_8054DC08;              // timestamp
extern long lbl_8054EA98;
extern long lbl_8054EAB8;
extern float lbl_8054F218;
extern float lbl_8054F29C;
extern float lbl_8054F2A0;
extern float lbl_8054F078;

// arm the MotionPlus alarm of a slot: kind is stored at +0x1554 and passed back through the alarm user data;
// the period is (bus clock >> 2) / 1000 * 200 ticks (bus clock word at 0x800000F8)
#define IO_ARM_MPLS(s, kind) do { \
    IO_AT(long, (s), 0x1554) = (kind); \
    OSSetAlarmUserData((s) + 0x1520, (s) + 0x1550); \
    OSSetAlarm((s) + 0x1520, (unsigned long long)((((*(volatile unsigned long*)0x800000F8) >> 2) / 1000U) * 0xC8), \
               ResetMPLSCallbackStatusBuf); \
} while (0)

// NONMATCHING: 91% register allocation and branch layout of the alarm switch; logic verified against the asm
extern "C" void fn_80028138() {
    long n;
    long off = 0;
    char* s;
    unsigned long irq;
    unsigned long probe;
    long probeRet;
    long spC;
    long m;
    long i;
    long j;
    unsigned short v6;
    long k;
    float f26 = 0.0f;
    float f28 = lbl_8054F29C;
    float f30 = lbl_8054F218;
    float f31 = lbl_8054F078;
    float f29 = lbl_8054F2A0;
    float f27;

    if (fn_80024D34() != 0) {
        fn_802C9760(IO_JoyMutex);
    }
    for (n = 0; n < 4; n++, off += 0x1580) {
        s = lbl_8054DBF0 + off;
        irq = OSDisableInterrupts();
        IO_AT(long, s, 0x94) = KPADRead(IO_AT(long, s, 0x08), s + 0x1A8, 0x10);
        if (IO_AT(long, s, 0x94) != 0) {
            memcpy(s + 0x98, s + 0x1A8, 0xF0);
            if (IO_AT(long, s, 0x94) > 1) {
                for (i = 0, j = 0; i < IO_AT(long, s, 0x94); i++, j += 0xF0) {
                    char* sm = s + j;
                    IO_AT(long, s, 0x98) |= IO_AT(long, sm, 0x1A8);
                    if ((signed char)IO_AT(unsigned char, sm, 0x206) > (signed char)IO_AT(unsigned char, s, 0xF6)) {
                        IO_AT(Vec2, s, 0xB8) = IO_AT(Vec2, sm, 0x1C8);
                        IO_AT(Vec2, s, 0xC0) = IO_AT(Vec2, sm, 0x1D0);
                        IO_AT(float, s, 0xC8) = IO_AT(float, sm, 0x1D8);
                        IO_AT(Vec2, s, 0xCC) = IO_AT(Vec2, sm, 0x1DC);
                        IO_AT(Vec2, s, 0xD4) = IO_AT(Vec2, sm, 0x1E4);
                        IO_AT(float, s, 0xDC) = IO_AT(float, sm, 0x1EC);
                        IO_AT(float, s, 0xE0) = IO_AT(float, sm, 0x1F0);
                        IO_AT(float, s, 0xE4) = IO_AT(float, sm, 0x1F4);
                        IO_AT(float, s, 0xE8) = IO_AT(float, sm, 0x1F8);
                        IO_AT(unsigned char, s, 0xF6) = IO_AT(unsigned char, sm, 0x206);
                    }
                }
            }
        }

        if (IO_AT(unsigned char, s, 0x194) != 0 && IO_AT(long, s, 0x10AC) == 2) {
            if (fn_800279B0() > IO_AT(float, s, 0x10A8)) {
                IO_AT(long, s, 0x10AC) = 1;
                IO_AT(float, s, 0x10A8) = f26;
            }
        }

        if (IO_AT(unsigned char, s, 0x194) != 0 && IO_AT(long, s, 0x10AC) == 1) {
            if (IO_AT(long, s, 0x19C) != 1) {
                long st = IO_AT(long, s, 0x198);
                if (st != 0 && st != IO_AT(long, s, 0x19C)) {
                    if (OSGetAlarmUserData(s + 0x1520) == 0) {
                        switch (IO_AT(long, s, 0x198)) {
                        case 2:
                            if (IO_AT(long, s, 0x19C) != 5) IO_ARM_MPLS(s, 1);
                            break;
                        case 3:
                            IO_ARM_MPLS(s, 2);
                            break;
                        case 4:
                            if (IO_AT(long, s, 0x19C) != 5) IO_ARM_MPLS(s, 3);
                            break;
                        case 5:
                            IO_ARM_MPLS(s, 4);
                            break;
                        }
                    }
                } else {
                    if (OSGetAlarmUserData(s + 0x1520) != 0) {
                        fn_802C2A30(s + 0x1520);
                        OSSetAlarmUserData(s + 0x1520, 0);
                    }
                    IO_AT(long, s, 0x1A0) = 0;
                }
            } else {
                probeRet = WPADProbe(IO_AT(long, s, 0x08), &probe);
                if (probeRet == -2) {
                    IO_AT(long, s, 0x19C) = 1;
                } else if (probeRet == 0) {
                    switch (probe) {
                    case 1:
                        IO_AT(long, s, 0x19C) = 2;
                        break;
                    case 5:
                        IO_AT(long, s, 0x19C) = 4;
                        break;
                    case 6:
                        IO_AT(long, s, 0x19C) = 5;
                        break;
                    case 0:
                        IO_AT(long, s, 0x19C) = 0;
                        break;
                    default:
                        IO_AT(long, s, 0x19C) = 1;
                        break;
                    }
                } else {
                    IO_AT(long, s, 0x19C) = 0;
                }
            }
        } else {
            IO_AT(long, s, 0x1A0) = 0;
        }

        if (IO_AT(unsigned char, s, 0x194) != 0) {
            f27 = fn_800279B0();
            if (IO_AT(unsigned char, s, 0x10C0) == 0) {
                if (f27 - IO_AT(float, s, 0x1574) >= f28) {
                    WPADGetInfoAsync(IO_AT(long, s, 0x08), s + 0x1558, WPADGetInfo_Callback);
                    IO_AT(float, s, 0x1574) = f27;
                }
            }
        }

        if (IO_AT(unsigned char, s, 0x194) != 0 && IO_AT(unsigned char, s, 0x195) != 0 && IO_AT(long, s, 0x10AC) == 0) {
            IO_AT(unsigned char, s, 0x196) = 1;
        } else {
            IO_AT(unsigned char, s, 0x196) = 0;
        }

        m = IO_AT(long, s, 0x19C);
        if (m == 2) {
            if (IO_AT(long, s, 0x198) == 5 && IO_AT(unsigned char, s, 0x1519) == 0) {
                IO_AT(unsigned char, s, 0x1518) = 0;
                IO_AT(unsigned char, s, 0x1519) = 1;
                fn_8036AC10(IO_AT(long, s, 0x08), 5);
                if (lbl_8054DBF4 == 0) {
                    lbl_8054DBF4 = (long)fn_800401B0(lbl_804A807C, fn_8036AD80(), 0x20, 0x12);
                    KPADSetMplsWorkarea();
                }
            }
        } else if (m == 0 || m == 3) {
            if (IO_AT(long, s, 0x198) == 4 && IO_AT(unsigned char, s, 0x1519) == 0) {
                IO_AT(unsigned char, s, 0x1518) = 0;
                IO_AT(unsigned char, s, 0x1519) = 1;
                fn_8036AC10(IO_AT(long, s, 0x08), 4);
                if (lbl_8054DBF4 == 0) {
                    lbl_8054DBF4 = (long)fn_800401B0(lbl_804A807C, fn_8036AD80(), 0x20, 0x12);
                    KPADSetMplsWorkarea();
                }
                IO_AT(long, s, 0x19C) = 1;
            }
        }

        if (lbl_8054DC00 != 0 && IO_AT(unsigned char, s, 0x1518) != 0) {
            spC = 0;
            KPADGetUnifiedWpadStatus(IO_AT(long, s, 0x08), s + 0x1118, IO_AT(long, s, 0x94));
            m = IO_AT(long, s, 0x19C);
            if (m == 4) {
                KPADReadEx(IO_AT(long, s, 0x08), s + 0x1A8, IO_AT(long, s, 0x94), &spC);
                IO_AT(unsigned char, s, 0x1519) = 0;
            } else if (m == 5) {
                KPADReadEx(IO_AT(long, s, 0x08), s + 0x1A8, IO_AT(long, s, 0x94), &spC);
                IO_AT(unsigned char, s, 0x1519) = 0;
            }
        }
        OSRestoreInterrupts(irq);

        if (lbl_8054DC04 != 0) {
            if (lbl_8054DC04 == 1) {
                if (IO_AT(long, s, 0x10AC) == 1 && IO_AT(unsigned char, s, 0x156C) != 0) {
                    lbl_8054DC04 = 2;
                    lbl_8054DC08 = fn_800279B0();
                }
            } else if (IO_AT(unsigned char, s, 0x194) != 0) {
                if (lbl_8054DC04 == 2) {
                    if (IO_AT(long, s, 0x10AC) == 0) {
                        lbl_8054D0E0 = 2;
                    } else {
                        unsigned char a = IO_AT(unsigned char, s, 0x156C);
                        if (a < lbl_8054D0E0) lbl_8054D0E0 = a;
                    }
                    if (lbl_8054D0E0 <= 1) {
                        if (fn_800279B0() - lbl_8054DC08 > f29) {
                            lbl_8054DC08 = fn_800279B0();
                            fn_8038D710(2, 1);
                            lbl_8054DC04 = 3;
                        }
                    } else {
                        lbl_8054DC08 = fn_800279B0();
                        fn_8038D710(2, 0);
                    }
                } else if (lbl_8054DC04 == 3) {
                    if (fn_800279B0() - lbl_8054DC08 > f30) {
                        lbl_8054DC08 = fn_800279B0();
                        lbl_8054D0E0 = 4;
                        lbl_8054DC04 = 2;
                        fn_8038D710(2, 0);
                    } else if (fn_800279B0() - lbl_8054DC08 > f31) {
                        fn_8038D710(2, 0);
                    }
                }
            }
        }

        if (fn_800279B0() - IO_AT(float, s, 0x10B8) >= IO_AT(float, s, 0x10B4)) {
            IO_AT(long, s, 0x10B0) = 0;
        }

        if (IO_AT(long, s, 0x10B0) == 0 || lbl_8054EA98 != 0 || lbl_8054EAB8 != 0) {
            ((IO_WiiPad*)s)->StopMotor(0);
        } else {
            IO_AT(unsigned long, s, 0x10BC) = IO_AT(unsigned long, s, 0x10BC) + 1;
            if (IO_AT(unsigned long, s, 0x10BC) % IO_AT(unsigned long, s, 0x10B0) != 0) {
                ((IO_WiiPad*)s)->StopMotor(0);
            } else {
                if (IO_AT(unsigned char, s, 0x10C0) == 0) {
                    fn_802C9760(IO_JoyMutex);
                    WPADControlMotor(IO_AT(long, s, 0x08), 1);
                    fn_802C9840(IO_JoyMutex);
                }
                IO_AT(unsigned char, s, 0x10C0) = 1;
            }
        }

        IO_AT(long, s, 0x04) = IO_AT(long, s, 0x00);
        IO_AT(long, s, 0x00) = 0;
        v6 = (unsigned short)IO_AT(long, s, 0x98);
        k = 0;
        if (IO_AT(long, s, 0x10AC) == 1) {
            while (v6 != 0) {
                if (v6 & 1) IO_AT(long, s, 0x00) |= IO_AT(long, s, k + 0xC);
                v6 >>= 1;
                k += 4;
            }
        }

        fn_80027DAC((IO_WiiPad*)s);
        IO_JOystickWiimoteComputeExtensivePointer((stWiimoteDPDExt*)(s + 0x10C4), IO_AT(long, s, 0x08), lbl_8054DC00);
    }
    if (fn_80024D34() != 0) {
        fn_802C9840(IO_JoyMutex);
    }
}

Vec2& Vec2::operator=(const Vec2& v) {
    x = v.x;
    y = v.y;
    return *this;
}

void IO_JOystickStopRumble() {
    for (long i = 0; i < 4; i++) {
        IO_PadSlot(i)->StopMotor(0);
    }
}

extern "C" long fn_80028A20(long pad, long flag) {
    if (!fn_80028A94(&pad)) return 0;
    if (flag != 0) return 0;
    return IO_PadSlot(pad)->mode == 1;
}

extern "C" long fn_80028AC4(long pad, long button) {
    if (!fn_80028A94(&pad)) return 0;
    return button & IO_PadSlot(pad)->buttons;
}

extern "C" long fn_80028B1C(long pad, long button) {
    IO_WiiPad* p;
    if (!fn_80028A94(&pad)) return 0;
    long r = 0;
    p = IO_PadSlot(pad);
    if (button & p->buttons) {
        if (!(button & p->buttonsPrev)) r = 1;
    }
    return r;
}

extern "C" long fn_80028B98(long pad, long button) {
    IO_WiiPad* p;
    if (!fn_80028A94(&pad)) return 0;
    long r = 0;
    p = IO_PadSlot(pad);
    if (!(button & p->buttons)) {
        if (button & p->buttonsPrev) r = 1;
    }
    return r;
}


// fn_80028A94 is defined after its callers (fn_80028A20, fn_80028AC4, fn_80028B1C, fn_80028B98), otherwise
// they inline it; the original code keeps it out of line.
extern "C" long fn_80028A94(long* pad) {
    long v = *pad % 10;
    long r = 0;
    *pad = v;
    if ((unsigned long)v <= 3) r = 1;
    return r;
}

