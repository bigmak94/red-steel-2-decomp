// IO (Wii remote speaker, DPD pointer and IO_WiiPad init) engine functions, 0x80027090-0x80027C64.
// Speaker state: info[4] (stride 0x2C per wiimote channel): +0x20 countdown, +0x24 phase, +0x28 state
// (0 idle, 1 on requested, 2 playing, 3 start stream, 4 streaming, 5 off requested, 6 home-button muted).
#include "LyN/lyn.h"

struct OSAlarm { char pad[0x30]; };
struct OSContext;
typedef long long OSTime;
#define OS_BUS_CLOCK (*(unsigned long*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSNanosecondsToTicks(nsec) (((nsec) * (OS_TIMER_CLOCK / 125000)) / 8000)

struct SpkInfo_ {
    char pad0[0x20];
    volatile long fCount;     // +0x20 (volatile: re-read by the target, shared with the sound thread)
    long fPhase;              // +0x24
    volatile long fState;     // +0x28 (volatile: re-read by the target)
};

enum IO_SubSystem { IO_SubSystem_Any };

extern SpkInfo_ info[4];
extern unsigned char AudioBuffer[0x140];
extern OSAlarm SpeakerAlarm;
extern long lbl_8054DBE0;
extern long lbl_8054DBE8;
extern unsigned long lbl_8054DBA0;
extern unsigned long lbl_8054DBA4;
extern double lbl_8054DBD0;
extern unsigned char lbl_8054DC0C;

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);

extern "C" long fn_80028FD4(long pad, long flag);
extern "C" void fn_80028EB4(long pad, MTH_tt_Vector3* out, long flag);
extern "C" void fn_80029ED0(long pad, MTH_tt_Vector3* out);
extern "C" long fn_80028AC4(long pad, long button, long sub);
extern "C" void fn_8002AA28();
extern "C" void fn_8002AA30();
extern "C" void fn_80029724();
extern "C" void fn_802C2A30(OSAlarm* a);
extern "C" void* OSGetAlarmUserData(OSAlarm* a);
extern "C" void OSCreateAlarm(OSAlarm* a);
extern "C" OSTime OSGetTime();
extern "C" void OSSetPeriodicAlarm(OSAlarm* a, OSTime start, OSTime period, void (*handler)(OSAlarm*, OSContext*));
extern "C" long OSDisableInterrupts();
extern "C" void OSRestoreInterrupts(long level);
extern "C" long AXRmtGetSamples(long chan, void* dst, long n);
extern "C" void AXRmtAdvancePtr(long n);
extern "C" long WPADCanSendStreamData(long chan);
extern "C" void WENCGetEncodeData(void* enc, long flag, void* src, long n, void* out);
extern "C" void WPADSendStreamData(long chan, void* buf, unsigned short len);
extern "C" void WPADControlSpeaker(long chan, long cmd, void (*cb)(long, long));
extern "C" double fn_802A67C8(unsigned long long v);
extern "C" void fn_8036AA10(long chan, void (*cb)(long, long));
extern "C" void fn_802A5A10(void* p);
extern "C" void fn_8036AAF0(long chan, void (*cb)(long, long));
extern "C" void KPADSetControlMplsCallback(long chan, void (*cb)(long, long));
extern "C" unsigned char fn_802DC710();
extern "C" void fn_80029C7C(long, long);
extern "C" void fn_80029C8C(long, long);
extern "C" void fn_80029728(long, long);

void SpeakerTurnOn(int i);
void SpeakerTurnOff(int i);
void SpeakerProcessStart();
void SpeakerProcessStop();
void SpeakerOffCallback(long i, long unused);
void SpeakerPlayCallback(long i, long cb);
void SpeakerOnCallback(long i, long cb);
void SpeakerMuteOnCallback(long i, long cb);
void SpeakerMuteOffCallback(long i, long cb);
void SpeakerUpdate(OSAlarm* alarm, OSContext* ctx);

// Pointer output from the Wii remote DPD extension data: two vectors (+0x00 and +0x0C).
struct stWiimoteDPDExt {
    MTH_tt_Vector3 v0;        // +0x00
    MTH_tt_Vector3 v1;        // +0x0C
};

// Wii remote (IO_WiiPad) object layout, from the Init and destructor below.
class IO_WiiPad {
public:
    long f00;                  // 0x00
    long f04;                  // 0x04
    long chan;                 // 0x08 wiimote channel
    long map[16];              // 0x0C, indexed by log2 of the report bit
    char p0[0x8C - 0x4C];
    long f8c;                  // 0x8C
    char p1[0x98 - 0x90];
    char region98[0xF0];       // 0x98, zeroed
    long f188;                 // 0x188
    long f18c;                 // 0x18C
    char p2[0x194 - 0x190];
    unsigned char b194;        // 0x194
    unsigned char b195;        // 0x195
    unsigned char b196;        // 0x196
    char p3[0x198 - 0x197];
    long f198;                 // 0x198
    long f19c;                 // 0x19C
    long f1a0;                 // 0x1A0
    char p2b[0x1A8 - 0x1A4];
    char region1a8[0xF00];     // 0x1A8, zeroed
    char p2c[0x10AC - 0x10A8];
    long f10ac;                // 0x10AC
    char region10b0[0x14];     // 0x10B0, zeroed
    float f10c4[6];            // 0x10C4..0x10D8
    char p4[0x1518 - 0x10DC];
    unsigned char b1518;       // 0x1518
    unsigned char b1519;       // 0x1519
    char p5[0x1520 - 0x151A];
    OSAlarm alarm;             // 0x1520
    void* userPtr;             // 0x1550
    char p5b[0x1558 - 0x1554];
    char region1558[0x18];     // 0x1558, zeroed
    unsigned char b1570;       // 0x1570
    char p6[0x1574 - 0x1571];
    float f1574;               // 0x1574
    unsigned char b1578;       // 0x1578

    void Init(int v);
    ~IO_WiiPad();
    static void operator delete(void* p) { fn_802A5A10(p); }
};

// Computes the pointer position for a pad from the DPD basis (useBasis) or the plain sensor vector.
// The x/y copy of basis[2] into `a` is the engine's paired-single vector set (ps_merge00 + psq_st, then a plain
// store of z); the locals are declared in the target's register order (k, bz, a.z, k2, prevZ, az2).
void IO_JOystickWiimoteComputeExtensivePointer(stWiimoteDPDExt* out, long pad, unsigned long useBasis) {
    MTH_tt_Vector3 b;
    MTH_tt_Vector3 basis[3];
    long ok = fn_80028FD4(pad, 1) == 2;
    fn_80028EB4(pad, &b, 1);
    if (useBasis) {
        fn_80029ED0(pad, basis);
        float k;
        float bz;
        float k2;
        float prevZ;
        float az2;
        MTH_tt_Vector3 a;
        {
            register MTH_tt_Vector3* dp = &a;
            register float fx, fy;
            float fz;
            fy = basis[2].y;
            fx = basis[2].x;
            fz = basis[2].z;
            asm { ps_merge00 fx, fx, fy
                  psq_st fx, 0(dp), 0, 0 }
            dp->z = fz;
        }
        if (ok && (bz = b.z) > 0.0f && a.z > 0.0f) {
            out->v0.z = bz;
            k = 8.0f * bz;
            out->v0.x = b.x + (k * a.x) / a.z;
            out->v0.y = b.y + (k * a.y) / a.z;
            out->v1.x = b.x;
            out->v1.y = b.y;
            out->v1.z = bz;
        } else if ((az2 = a.z) > 0.0f) {
            prevZ = out->v0.z;
            out->v1.z = prevZ;
            k2 = -8.0f * prevZ;
            out->v1.x = out->v0.x + (k2 * a.x) / az2;
            out->v1.y = out->v0.y + (k2 * a.y) / az2;
        } else {
            out->v1.z = -1.0f;
        }
    } else {
        if (ok) {
            out->v1.x = b.x;
            out->v1.y = b.y;
            out->v1.z = b.z;
        }
    }
}

// Re-initialises the input layer after a reset.
void IO_Reinit() {
    lbl_8054DBE0 = 0;
    fn_8002AA28();
    fn_80029724();
    fn_8002AA30();
}

// Returns 1 when any of the 10 pads has a button of the mask pressed (the mask is inverted).
long IO_b_JOystickIsAnyButtonPressedButMask(unsigned long mask, IO_SubSystem sub) {
    long button = ~mask;
    for (long pad = 0; pad < 10; pad++) {
        if (fn_80028AC4(pad, button, sub)) return 1;
    }
    return 0;
}

// Speaker countdown used by the sound signal (wiimote channel i).
void Speaker_SignalUser(long i) {
    info[i].fCount = 8;
}

// Per-frame speaker stream pump (OSAlarm handler, every 6.67 ms): pulls 40 PCM samples per remote from
// the AX remote mixer, ADPCM-encodes and streams them; mutes the speaker when the countdown expires.
void SpeakerUpdate(OSAlarm* alarm, OSContext* ctx) {
    long level;
    unsigned char enc[0x18];
    long i;
    long played = 0;
    long n;
    long half;
    for (i = 0; i < 4; i++) {
        n = AXRmtGetSamples(i, AudioBuffer + i * 0x50, 0x28);
        if (n > 0) {
            half = (n + 1) / 2;
            played = 1;
            if (info[i].fState > 0) {
                level = OSDisableInterrupts();
                if (WPADCanSendStreamData(i)) {
                    long flag = 1;
                    switch (info[i].fState) {
                    case 3:
                        info[i].fState = 4;
                        flag = 0;
                        info[i].fPhase = 0;
                    case 4:
                        WENCGetEncodeData(&info[i], flag, AudioBuffer + i * 0x50, n, enc);
                        WPADSendStreamData(i, enc, (unsigned short)half);
                        break;
                    }
                }
                OSRestoreInterrupts(level);
            }
        }
        if (info[i].fCount != 0) info[i].fCount--;
        if (info[i].fState == 4) {
            if (info[i].fPhase == 0) {
                if (info[i].fCount == 0) {
                    info[i].fPhase = 1;
                    WPADControlSpeaker(i, 2, SpeakerMuteOnCallback);
                }
            } else if ((unsigned long)info[i].fPhase == 2) {
                if (info[i].fCount != 0) {
                    info[i].fPhase = 1;
                    WPADControlSpeaker(i, 3, SpeakerMuteOffCallback);
                }
            }
        }
    }
    if (played) AXRmtAdvancePtr(0x28);
}

// Starts the periodic speaker alarm (only when no channel is in the home-button state).
void SpeakerProcessStart() {
    if (lbl_8054DBE8 != 0) return;
    for (long i = 0; i < 4; i++) {
        if (info[i].fState == 6) return;
        info[i].fCount = 0;
        info[i].fPhase = 0;
    }
    OSCreateAlarm(&SpeakerAlarm);
    OSSetPeriodicAlarm(&SpeakerAlarm, OSGetTime(), OSNanosecondsToTicks(6666667), SpeakerUpdate);
    lbl_8054DBE8 = 1;
}

// Cancels the speaker alarm when every channel is idle or muted.
void SpeakerProcessStop() {
    if (lbl_8054DBE8 == 0) return;
    for (long i = 0; i < 4; i++) {
        if (info[i].fState == 0) continue;
        if (info[i].fState != 6) return;
    }
    fn_802C2A30(&SpeakerAlarm);
    lbl_8054DBE8 = 0;
}

// Home button pressed: mute every active channel.
void SpeakerHomeButtonStart() {
    for (long i = 0; i < 4; i++) {
        if (info[i].fState > 0) {
            info[i].fState = 6;
            info[i].fPhase = 0;
            WPADControlSpeaker(i, 0, SpeakerOffCallback);
        }
    }
    SpeakerProcessStop();
}

// Home button released: restore the muted channels.
void SpeakerHomeButtonFinish() {
    for (long i = 0; i < 4; i++) {
        if (info[i].fState == 6) {
            info[i].fState = 0;
            SpeakerTurnOn(i);
        }
    }
    SpeakerProcessStart();
}

void SpeakerTurnOn(int i) {
    SpkInfo_* s = &info[i];
    if (s->fState != 0) return;
    s->fState = 1;
    s->fPhase = 0;
    WPADControlSpeaker(i, 1, SpeakerOnCallback);
}

void SpeakerTurnOff(int i) {
    SpkInfo_* s = &info[i];
    if (s->fState <= 0) return;
    s->fState = 5;
    s->fPhase = 0;
    WPADControlSpeaker(i, 0, SpeakerOffCallback);
}

// Busy-waits until the channel state is 0.
extern "C" void fn_8002770C(long i) {
    volatile long* st = &info[i].fState;
    while (*st != 0) {
    }
}

// Channel command: cmd 0 turns the speaker on again, cmd -1 turns it off.
extern "C" void fn_8002772C(long i, long cmd) {
    if (cmd == 0) {
        if (info[i].fState != 6) {
            info[i].fState = 0;
            SpeakerTurnOn(i);
            SpeakerProcessStart();
        }
    } else if (cmd == -1) {
        if (info[i].fState != 6) {
            info[i].fState = 0;
            SpeakerTurnOff(i);
        }
    }
}

void SpeakerOffCallback(long i, long unused) {
    if (info[i].fState != 5) return;
    info[i].fState = 0;
}

void SpeakerPlayCallback(long i, long cb) {
    if (cb != 0) return;
    if (info[i].fState != 2) return;
    info[i].fState = 3;
    memset_generic(&info[i], 0, 0x20);
}

void SpeakerOnCallback(long i, long cb) {
    if (cb != 0) return;
    if (info[i].fState != 1) return;
    info[i].fState = 2;
    info[i].fPhase = 0;
    WPADControlSpeaker(i, 4, SpeakerPlayCallback);
}

void SpeakerMuteOnCallback(long i, long cb) {
    if (cb != 0) return;
    if (info[i].fState != 4) return;
    if ((unsigned long)info[i].fPhase != 1) return;
    info[i].fPhase = 2;
}

void SpeakerMuteOffCallback(long i, long cb) {
    if (cb != 0) return;
    if (info[i].fState != 4) return;
    if ((unsigned long)info[i].fPhase != 1) return;
    info[i].fPhase = 0;
}

// Destination record stored in the OSAlarm user data: *dst = value.
struct MPLSCallbackBuf_ {
    long* dst;
    long value;
};

void ResetMPLSCallbackStatusBuf() {
    OSAlarm* alarm;
    MPLSCallbackBuf_* b = (MPLSCallbackBuf_*)OSGetAlarmUserData(alarm);
    if (b != 0) *b->dst = b->value;
}

// Object-size-independent: log2 of a single set bit (cntlzw based).
long MTH_PowerOfTwo(unsigned long v) {
    register unsigned long a = v;
    register unsigned long n;
    asm {
        cntlzw n, a
    }
    return 31 - n;
}

// Returns the time since the stored reference point as seconds (float).
extern "C" float fn_800279B0() {
    unsigned long hi = lbl_8054DBA0;
    unsigned long lo = lbl_8054DBA4;
    unsigned long long now = OSGetTime();
    unsigned long long prev = ((unsigned long long)hi << 32) | lo;
    double t = fn_802A67C8(now - prev);
    return (float)(lbl_8054DBD0 * t);
}

// Second pad object initialiser step: clears the pad state and returns the object.
extern "C" IO_WiiPad* fn_80027908(IO_WiiPad* p) {
    p->f8c = 1;
    p->f19c = 1;
    p->f10ac = 0;
    p->b1570 = 1;
    memset(p->region98, 0, 0xF0);
    memset(p->region1a8, 0, 0xF00);
    memset(p->region10b0, 0, 0x14);
    memset(p->region1558, 0, 0x18);
    OSCreateAlarm(&p->alarm);
    p->userPtr = &p->f1a0;
    p->f1574 = fn_800279B0();
    p->f18c = 1;
    p->f188 = 3;
    return p;
}

// The class operator delete is the engine's plain free (fn_802A5A10), called when the flags argument is > 0.
IO_WiiPad::~IO_WiiPad() {
    fn_8036AA10(chan, 0);
}

void IO_WiiPad::Init(int v) {
    chan = v;
    f00 = 0;
    f04 = 0;
    map[MTH_PowerOfTwo(1)] = 0x8000;
    map[MTH_PowerOfTwo(2)] = 0x2000;
    map[MTH_PowerOfTwo(4)] = 0x4000;
    map[MTH_PowerOfTwo(8)] = 0x1000;
    map[MTH_PowerOfTwo(0x10)] = 0x200;
    map[MTH_PowerOfTwo(0x100)] = 8;
    map[MTH_PowerOfTwo(0x200)] = 4;
    map[MTH_PowerOfTwo(0x400)] = 2;
    map[MTH_PowerOfTwo(0x800)] = 1;
    map[MTH_PowerOfTwo(0x1000)] = 0x100;
    map[MTH_PowerOfTwo(0x8000)] = 0x40000;
    map[MTH_PowerOfTwo(0x2000)] = 0x40;
    map[MTH_PowerOfTwo(0x4000)] = 0x80;
    KPADSetControlMplsCallback(chan, fn_80029C8C);
    fn_8036AAF0(chan, fn_80029C7C);
    fn_8036AA10(chan, fn_80029728);
    b194 = (unsigned char)(v == 0);
    b195 = 0;
    f198 = 0;
    b196 = 0;
    f1a0 = 0;
    b1518 = 0;
    b1519 = 0;
    f10c4[2] = 0.0f;
    f10c4[0] = 0.0f;
    f10c4[1] = 0.0f;
    f10c4[3] = 0.0f;
    f10c4[4] = 0.0f;
    f10c4[5] = 0.0f;
    lbl_8054DC0C = fn_802DC710();
    b1578 = 1;
}
