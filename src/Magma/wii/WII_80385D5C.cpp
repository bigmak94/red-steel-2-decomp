// Ubisoft Wii system layer: RVL_Reset (HOME menu / reset / power handling). Pilot packet D0550 (part 2),
// 0x80385D5C-0x80386034. Engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

struct OSMutex;
extern "C" {
void fn_80024D18(void* mutex);                    // OSInitMutex-like (ncdMutex)
void fn_802CCE60(void (*cb)());                   // OSSetPowerCallback
void fn_802CCD70(void (*cb)());                   // OSSetResetCallback
void fn_8033B2B0(); void fn_8033C330(); void fn_8033C880();
void fn_802D7700(long); void fn_802D7570(); void fn_802D65B0(); void fn_802D7690(void*);
void fn_802F2C00();
void fn_8003D8EC();
void WPADControlMotor(long chan, long cmd);
void OSReturnToMenu(); void OSShutdownSystem(); void OSRestart(unsigned long); void OSReturnToDataManager();
void OSSetSaveRegion(void*, void*);
long OSGetResetButtonState();
void* memcpy(void*, const void*, unsigned long);
}
void IO_JOystickStopRumble();                     // engine, IO_JOystickStopRumble__Fv
void WGL_WaitDrawSync();                          // engine, WGL_WaitDrawSync__Fv

extern char ncdMutex[];
extern long lbl_8054EA90;                         // reset system initialised
extern long lbl_8054EA7C;                         // reset in progress
extern long lbl_8054EA78, lbl_8054EA80, lbl_8054EA84, lbl_8054EA8C;
extern void (*lbl_8054EA88)();                    // user reset callback
extern void* lbl_8054E1E4;                        // saved memory image

class RVL_Reset {
public:
    static void Init();
    static void DefaultSystemPowerCallback();
    static void DefaultSystemResetCallback();
    static void QuitToDataManager();
};

void RVL_Reset::Init() {
    fn_80024D18(ncdMutex);
    fn_802CCE60(DefaultSystemPowerCallback);
    fn_802CCD70(DefaultSystemResetCallback);
    lbl_8054EA90 = 1;
}

void RVL_Reset::DefaultSystemPowerCallback() { lbl_8054EA84 = 1; }
void RVL_Reset::DefaultSystemResetCallback() { lbl_8054EA78 = 1; }

void RVL_Reset::QuitToDataManager() {
    IO_JOystickStopRumble();
    fn_802F2C00();
    fn_8033B2B0();
    fn_8033C330();
    fn_8033C880();
    fn_802D7700(1);
    fn_802D7570();
    fn_802D65B0();
    WPADControlMotor(0, 0);
    WPADControlMotor(1, 0);
    WPADControlMotor(2, 0);
    WPADControlMotor(3, 0);
    OSReturnToDataManager();
}

// 0x80385E30 (R4 name ResetSystem is only a guess): type 0 = restart, 1 = return to menu, 2 = shut down
extern "C" void fn_80385E30(unsigned long type, unsigned long unused, unsigned long arg) {
    if (lbl_8054EA7C == 0) {
        long soft = 0;
        if (type == 0 && arg == 0) soft = 1;
        lbl_8054EA7C = 1;
        if (lbl_8054EA88 != 0) lbl_8054EA88();
        IO_JOystickStopRumble();
        fn_8033B2B0();
        fn_8033C330();
        fn_8033C880();
        if (type != 0 || soft != 0) fn_802D7700(1);
        fn_802D7570();
        fn_802D65B0();
        fn_802F2C00();
        WPADControlMotor(0, 0);
        WPADControlMotor(1, 0);
        WPADControlMotor(2, 0);
        WPADControlMotor(3, 0);
        if (type == 1) {
            OSReturnToMenu();
            return;
        }
        if (type == 0) {
            if (soft == 0) {
                WGL_WaitDrawSync();
                fn_802D65B0();
                fn_802D65B0();
                memcpy((void*)0x80D00000, lbl_8054E1E4, 0xB3620);
                fn_802D7690((void*)0x80D00000);
                fn_802D7570();
                fn_802D65B0();
                OSSetSaveRegion((void*)0x80D00000, (void*)0x80DB3620);
            }
            if (soft != 0) arg = type;
            OSRestart(arg);
            return;
        }
        fn_8003D8EC();
        OSShutdownSystem();
    }
}

// 0x80385F80: polled every frame (R4: ProcessResetAndPower)
extern "C" void fn_80385F80() {
    if (lbl_8054EA7C == 0) {
        if (lbl_8054EA8C == 0 && lbl_8054EA84 != 0) fn_80385E30(2, 0, 0);
        long btn = OSGetResetButtonState();
        if (btn != 0 && lbl_8054EA80 == 0) lbl_8054EA80 = 1;
        if ((btn == 0 && lbl_8054EA80 != 0) || lbl_8054EA78 != 0) {
            lbl_8054EA78 = 1;
            if (lbl_8054EA8C == 0) fn_80385E30(0, 0, 0);
        }
    }
}
