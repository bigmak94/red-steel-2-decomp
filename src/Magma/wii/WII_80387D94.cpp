// Ubisoft Wii system layer: RVL_DvdError (DVD error screen thread, alarm), NAND buffer hooks. Packet D0552 (part 3), 0x80387D94-0x80388460.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

struct OSAlarm;
struct OSContext;
typedef void (*OSAlarmHandler)(OSAlarm*, OSContext*);
struct _GXColor { unsigned char r, g, b, a; };

extern "C" {
void fn_802CAED0(void* sema);                       // tail-called with the sema in r3 (r4/r5 pass through)
void fn_802CAE60(void* sema);
void fn_802C2A30(void* alarm);
void fn_80024D28(void* sema, const char* name, long zero, unsigned long flags);
void fn_80024D20(void* mutex);
void fn_80024D24(void* mutex);
void OSCreateAlarm(void* alarm);
void OSSetAlarm(void* alarm, long long tick, OSAlarmHandler handler);
unsigned long OSGetTick();
void* fn_802CC540(long);
long fn_800400DC(void* heap, long size, void* block);
long fn_800249D0(void* stack, void (*fn)(void*), const char* name, void* arg, long prio, unsigned long stackSize, long flags);
void fn_80387DA0(void* arg);
void fn_80387F30();
long fn_800224C8();
long DVDGetDriveStatus();
void fn_8038DC54();
void fn_8038DBC8(long);
void fn_8038DC10();
void fn_8038DC90();
void fn_8038CDBC(long);
void fn_80073E84(long);
void WPADControlMotor(long chan, long mode);
long fn_80272450(void* p);
long fn_802724AC(void* p);
void* fn_80272138(void* p);
void fn_80272228(void* p);
void fn_802D7700(long);
void fn_802D7570();
void fn_802D65B0();
void fn_80385F80();
long fn_803891BC(char* buf);
char* strcpy(char* dst, const char* src);
}
void IO_JOystickStopRumble();
void IO_Update();
void WGL_ClearXFBRq();
void WGL_WaitDrawSync();

extern char lbl_804A807C[0x480];                    // engine heap
extern char lbl_8052FBC0[0x10];                     // DvdError semaphore
extern char lbl_8052FBD0[0x30];                     // DvdError alarm
extern char lbl_8052FC00[0x40];                     // NAND text buffer
extern long lbl_8054EABC;                           // DvdError thread
extern long lbl_8054EAB8;
extern long lbl_8054EAC8;
extern void* lbl_8054EAD8;
extern void* lbl_8054EADC;
extern void* lbl_8054EAE0;
extern long lbl_8054DCE4;
extern long lbl_8054EA98;
extern long lbl_8054EA8C;
extern unsigned long lbl_8054EAC0;
extern unsigned char lbl_8054EAC4;
extern void* lbl_8054E128;
extern void* lbl_8054EB00;
extern char ncdMutex[0x10];
extern char ms_szGameName__12RVL_Messages[0x40];
extern const char* lbl_80495A94[];
extern const char* lbl_80495A78[];
extern const char* lbl_80495B04[];
extern const char* lbl_80495BC0[];
extern const char* lbl_80495AB0[];
extern const char* lbl_80495ACC[];
extern const char* lbl_80495AE8[];
extern unsigned long lbl_80550D88, lbl_80550D8C, lbl_80550D90, lbl_80550D94, lbl_80550D98, lbl_80550D9C;
extern unsigned long lbl_80550DA0;

class MEM_Manager_Concrete_WII {
public:
    void RegisterThread();
};

class RVL_Messages {
public:
    static unsigned long eGetLanguage();
};

class RVL_Screen {
public:
    static void PaintScreen(bool, float, float, float, float, unsigned char, unsigned char, unsigned char, unsigned char, bool);
    static void SwapBuffers(unsigned char, unsigned char, unsigned char);
    static void DrawMessage(_GXColor, char*, ...);
};

class K3D_S {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(long, long);                    // vtable slot 0x24
    void Render_BeginNonEngineScene();
    void BeforeNonEngineFrame();
    void LockDisplay();
    void UnlockDisplay();
};
extern K3D_S* lbl_8054E178;

class VObj {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8(long, long);                    // vtable slot 0x28
};
extern VObj* lbl_8054E004;

class RVL_DvdError {
public:
    static void TimeOutAlarmHandler(OSAlarm* alarm, OSContext* ctx);
    static void InitDvdError();
};

// Alarm handler: release the DvdError semaphore (the alarm and context pass through unchanged).
void RVL_DvdError::TimeOutAlarmHandler(OSAlarm* alarm, OSContext* ctx) {
    fn_802CAED0(lbl_8052FBC0);
}

// NONMATCHING: 97.6% register allocation of the GQR constants and the heap pointer (r0 vs r3/r4)
// DvdError thread: GQRs for paired-single loads/stores, then wait on the semaphore, run the error screen, re-arm the 50 ms alarm.
extern "C" void fn_80387DA0(void* arg) {
    char* base = lbl_804A807C;
    ((MEM_Manager_Concrete_WII*)base)->RegisterThread();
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
    for (;;) {
        fn_802CAE60(lbl_8052FBC0);
        fn_802C2A30(lbl_8052FBD0);
        fn_80387F30();
        unsigned long ms = (*(unsigned long*)0x800000F8 >> 2) / 1000;
        OSSetAlarm(lbl_8052FBD0, (long long)(ms * 50), RVL_DvdError::TimeOutAlarmHandler);
    }
}

// Creates the DvdError semaphore, thread and alarm (alarm period 200 ms).
void RVL_DvdError::InitDvdError() {
    fn_80024D28(lbl_8052FBC0, "DvdErrorSema", 0, 0xA2C2A);
    OSCreateAlarm(lbl_8052FBD0);
    void* cur = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx = cur != 0 ? *(unsigned long*)((char*)cur + (*(unsigned long*)(heap + 0x388) << 2)) : 0;
    void* block = *(void**)(heap + idx * 0x2c + 0x3c);
    long thread = fn_800400DC(heap, 100, block);
    if (thread != 0) thread = fn_800249D0((void*)thread, fn_80387DA0, "DvdError", 0, 5, 0x2000, 0);
    lbl_8054EABC = thread;
    unsigned long ms = (*(unsigned long*)0x800000F8 >> 2) / 1000;
    OSSetAlarm(lbl_8052FBD0, (long long)(ms * 200), RVL_DvdError::TimeOutAlarmHandler);
}

// NONMATCHING: 50.8% DVD error state machine reconstructed from the asm (drive status, timed message rotation, switch on status+1); block order, frame size (1428 vs 1212 bytes) and registers differ
// DVD error screen: runs while the drive is not ready and the error flag is set.
extern "C" void fn_80387F30() {
    const char* r18 = 0;
    if (fn_800224C8() != 0) return;
    if (lbl_8054EA98 != 0) return;
    long status = DVDGetDriveStatus();
    long r15 = 3;
    for (;;) {
        if ((unsigned long)status <= 2) {
            if (lbl_8054DCE4 == 0) break;
            if (status == 0) break;
        }
        lbl_8054EAB8 = 1;
        fn_8038DC54();
        fn_8038DBC8(1);
        fn_80073E84(1);
        IO_JOystickStopRumble();
        WPADControlMotor(0, 0);
        WPADControlMotor(1, 0);
        WPADControlMotor(2, 0);
        WPADControlMotor(3, 0);
        lbl_8054E004->s8(8, 0);
        void* r21 = lbl_8054E128;
        if (r21 == 0) r21 = *(void**)((char*)lbl_8054E178 + 0x19E50);
        void* r19 = 0;
        if (r21 != 0 && (fn_80272450(r21) != 0 || fn_802724AC(r21) != 0)) r19 = fn_80272138(r21);
        if (lbl_8054EB00 != 0) fn_8038CDBC(1);
        r18 = 0;
        if (lbl_8054EAC4 == 0) {
            unsigned long t = OSGetTick();
            lbl_8054EAC4 = 1;
            lbl_8054EAC0 = t - ((*(unsigned long*)0x800000F8 >> 2) / 1000) * 301;
        }
        r15 = 3;
        fn_802D7700(0);
        fn_802D7570();
        lbl_8054E178->Render_BeginNonEngineScene();
        lbl_8054E178->v7(0x90, 0);
        lbl_8054E178->BeforeNonEngineFrame();
        WGL_ClearXFBRq();
        RVL_Screen::SwapBuffers(1, 1, 0);
        WGL_WaitDrawSync();
        fn_802D65B0();
        while (status != 0) {
            unsigned long t = OSGetTick();
            unsigned long ms = (*(unsigned long*)0x800000F8 >> 2) / 1000;
            if ((t - lbl_8054EAC0) / ms > 300) {
                r15++;
                lbl_8054EAC0 = t;
                if (r15 >= 4) r15 = 0;
            }
            lbl_8054E178->LockDisplay();
            RVL_Screen::PaintScreen(false, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0xff, true);
            lbl_8054E178->UnlockDisplay();
            _GXColor c;
            switch (status) {
            case -1:
                if (lbl_8054EA8C == 0) {
                    fn_80024D20(ncdMutex);
                    lbl_8054EA8C = lbl_8054EA8C + 1;
                    fn_80024D24(ncdMutex);
                }
                fn_8038DC10();
                r18 = lbl_80495AB0[RVL_Messages::eGetLanguage()];
                c = *(_GXColor*)&lbl_80550D88;
                RVL_Screen::DrawMessage(c, (char*)r18, ms_szGameName__12RVL_Messages);
                break;
            case 1:
                r18 = lbl_80495B04[RVL_Messages::eGetLanguage()];
                c = *(_GXColor*)&lbl_80550D98;
                RVL_Screen::DrawMessage(c, (char*)r18, lbl_80495BC0[r15]);
                break;
            case 2:
                if (r18 != 0) {
                    c = *(_GXColor*)&lbl_80550D9C;
                    RVL_Screen::DrawMessage(c, (char*)r18, ms_szGameName__12RVL_Messages);
                }
                break;
            case 4:
                r18 = lbl_80495A94[RVL_Messages::eGetLanguage()];
                c = *(_GXColor*)&lbl_80550D8C;
                RVL_Screen::DrawMessage(c, (char*)r18, ms_szGameName__12RVL_Messages);
                break;
            case 6:
                r18 = lbl_80495A78[RVL_Messages::eGetLanguage()];
                c = *(_GXColor*)&lbl_80550D90;
                RVL_Screen::DrawMessage(c, (char*)r18, ms_szGameName__12RVL_Messages);
                break;
            case 7:
            case 12:
                r18 = lbl_80495AE8[RVL_Messages::eGetLanguage()];
                c = *(_GXColor*)&lbl_80550DA0;
                RVL_Screen::DrawMessage(c, (char*)r18, ms_szGameName__12RVL_Messages);
                break;
            case 11:
                r18 = lbl_80495ACC[RVL_Messages::eGetLanguage()];
                c = *(_GXColor*)&lbl_80550D94;
                RVL_Screen::DrawMessage(c, (char*)r18, ms_szGameName__12RVL_Messages);
                break;
            default:
                break;
            }
            if (status != -1) IO_Update();
            status = DVDGetDriveStatus();
            if (status != -1) fn_80385F80();
        }
        WGL_ClearXFBRq();
        fn_80073E84(0);
        lbl_8054E004->s8(9, 0);
        if (r21 != 0 && r19 != 0) fn_80272228(r21);
        if (lbl_8054EB00 != 0) fn_8038CDBC(0);
        fn_8038DC90();
        lbl_8054DCE4 = 0;
        status = DVDGetDriveStatus();
        lbl_8054EAB8 = 0;
    }
}

// NAND helper: runs the one-time init (fn_803891BC on the text buffer), returns its result.
extern "C" long fn_803883EC() {
    typedef void* (*AllocFn)(unsigned long);
    long r;
    if (lbl_8054EAC8 == 0) {
        lbl_8054EAE0 = ((AllocFn)lbl_8054EAD8)(0x160);
        lbl_8054EAC8 = 1;
        r = fn_803891BC(lbl_8052FC00);
    } else {
        r = 0;
    }
    return r;
}

extern "C" void fn_80388444(void* p) {
    lbl_8054EAD8 = p;
}

extern "C" void fn_8038844C(void* p) {
    lbl_8054EADC = p;
}

extern "C" char* fn_80388454(char* dst) {
    return strcpy(dst, lbl_8052FC00);
}
