// Ubisoft Wii system layer: RVL_Anim (logo/splash fade and texture loader). Packet D0559 (whole TU), 0x8038CED0-0x8038DCE4.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

struct _GXTexObj;
struct TPLPalette;

extern "C" {
unsigned char SCGetLanguage();
unsigned char SCGetAspectRatio();
unsigned long VIGetTvFormat();
unsigned long OSGetTick();
unsigned long long OSGetTime();
long fn_8003C590(char*, const char*, ...);      // sprintf
char* fn_8003C134(char*, const char*);          // strcpy
void OSReport(const char*, ...);
void OSInitThreadQueue(void*);
long OSDisableInterrupts();
long OSRestoreInterrupts(long);
void fn_80073E84(long);
void* fn_8001CBD8(void*, unsigned long);
long fn_800249D0(void* stack, void (*fn)(void*), const char* name, void* arg, long prio, unsigned long stackSize, long flags);
void fn_800403C4(void* heap, void* p);
double fn_802A67C8(unsigned long long);
unsigned long fn_800FE9BC();
long IO_b_JOystickIsAnyButtonPressedButMask__FUl12IO_SubSystem(unsigned long, long);
void WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(long, long, long, long);
void GXLoadTexObj(_GXTexObj*, unsigned long);
void TPLGetGXTexObjFromPalette(TPLPalette*, _GXTexObj*, unsigned long);
void fn_8038CDA8();
void fn_8038CDB8();
void fn_8038CE0C(void*);
}

long STD_strcmp(const char*, const char*);
char* STD_strcat(char*, const char*);
extern char lbl_804A807C[];                      // engine heap
extern char lbl_80446E70[];                      // string/float table of this TU (required_, %s_%d.tpl ...)
extern char* lbl_80495EF8[4][3];                 // 3 name pointers per slot i
extern char* lbl_80495EE8[4];                     // 4 suffix pointers
extern unsigned long lbl_80495F78[4];
extern unsigned long lbl_8053F080[4];
extern unsigned long lbl_8054DCE8;
extern unsigned long lbl_8054D170;
extern void* lbl_8054DD98;
extern void* lbl_8054DD9C;
extern void* lbl_8054EB00;
extern void* lbl_8054EB04;
extern char* lbl_8054E178;
extern double lbl_8054DBD0;

class RVL_Tpl {
public:
    TPLPalette* pal;                              // 0x0
    unsigned char owned;                          // 0x4
    RVL_Tpl();
    long Init(char*, bool);
};

class RVL_Screen {
public:
    static void ScreenBegin(RVL_Tpl*, _GXTexObj*, int);
    static void ScreenDisplay(_GXTexObj*, unsigned char, unsigned long, unsigned long, unsigned long);
    static void PaintScreen(bool, float, float, float, float, unsigned char, unsigned char, unsigned char, unsigned char, bool);
};

// Object of fn_8038CED0 (r19): 0x118 bytes.
struct RVL_Anim {
    unsigned long u0;                             // 0x00 thread handle
    unsigned long u4;                             // 0x04 active
    unsigned long long tm;                        // 0x08 OSTime of the last step
    float f10, f14, f18;                          // 0x10 0x14 0x18
    unsigned long u1c;                            // 0x1c state
    RVL_Tpl tpl[5];                               // 0x20
    char tex[5][0x20];                            // 0x48 GXTexObj array
    _GXTexObj* p_e8;                              // 0xe8
    unsigned long u_ec[5];                        // 0xec.. (0xec+4*i: name compare; 0xf0+4*i: flags; 0xfc: index)
    unsigned long u100, u104, u108, u10c;         // 0x100 count sum, 0x104 index, 0x108, 0x10c
    unsigned long thq[2];                         // 0x110 OSThreadQueue
};

// lbl_8053EF80: four 0x40-byte slots (palette + GX texture + fade state).
struct RVL_Slot {
    enum { Idle, FadingIn, Holding, FadingOut };

    unsigned long startTick;                      // 0x00
    unsigned long lastTick;                       // 0x04
    long state;                                   // 0x08
    unsigned long requested;                      // 0x0c
    unsigned long suppressed;                     // 0x10
    TPLPalette* pal;                              // 0x14
    char tex[0x20];                               // 0x18 GXTexObj
    unsigned long holdMs;                         // 0x38
    unsigned long fadeMs;                         // 0x3c
};
extern RVL_Slot lbl_8053EF80[4];
extern "C" void fn_8038DB5C(long idx, unsigned long a, unsigned long b);
extern "C" void fn_8038D75C(long kind, unsigned char alpha);

// ---------------------------------------------------------------------------------------------
// NONMATCHING: 89.3% register allocation and loop strength reduction (original keeps the loop induction variables and table pointers in other registers); logic verified against the asm
extern "C" void fn_8038CED0(RVL_Anim* self) {
    char* base = lbl_80446E70;
    lbl_8054DCE8 = 0;
    unsigned long lang = SCGetLanguage();
    unsigned long sum = 0;
    unsigned long* t_c8 = (unsigned long*)(base + 0xc8);
    unsigned long* t_d8 = (unsigned long*)(base + 0xd8);
    for (unsigned long i = 0; i < 4; i++) {
        char buf[0x100];
        char tmp[0x100];
        fn_8003C134(buf, "/logos/");
        unsigned long idx;
        if (VIGetTvFormat() == 0) {
            if (lang == 0 || (unsigned long)(lang - 7) <= 2) {
                idx = 2;
            } else {
                idx = 0;
            }
        } else {
            idx = 1;
        }
        char* s = lbl_80495EF8[i][idx];
        self->u_ec[i] = STD_strcmp(s, "NO");
        if (self->u_ec[i] == 0) {
            sum += t_d8[i];
            continue;
        }
        STD_strcat(buf, lbl_80495EF8[i][idx]);
        STD_strcat(buf, lbl_80495EE8[i]);
        unsigned long cur;
        if (i == 0) {
            cur = fn_800FE9BC();
        } else {
            cur = lbl_8054D170;
        }
        switch (cur) {
        default:
            STD_strcat(buf, "en");
            break;
        case 12:
            STD_strcat(buf, "jp");
            break;
        case 3:
            STD_strcat(buf, "du");
            break;
        case 5:
            STD_strcat(buf, "de");
            break;
        case 0:
            STD_strcat(buf, "fr");
            break;
        case 7:
            STD_strcat(buf, "sp");
            break;
        case 6:
            STD_strcat(buf, "it");
            break;
        case 13:
            STD_strcat(buf, "sch");
            break;
        case 19:
            STD_strcat(buf, "ko");
            break;
        }
        STD_strcat(buf, "_MP");
        if (t_c8[i] != 0) {
            if (SCGetAspectRatio() & 0xff) {
                STD_strcat(buf, "_169");
            } else {
                STD_strcat(buf, "_43");
            }
        }
        unsigned long count = t_d8[i];
        for (unsigned long j = 0; j < count; j++) {
            fn_8003C590(tmp, base + 0x128, buf, j);
            if (self->tpl[sum].Init(tmp, false) < 0) {
                OSReport(base + 0x134, buf);
                return;
            }
            RVL_Screen::ScreenBegin(&self->tpl[sum], (_GXTexObj*)self->tex[sum], 0);
            sum++;
        }
    }
    lbl_8054DD98 = (void*)fn_8038CDA8;
    lbl_8054DD9C = (void*)fn_8038CDB8;
    self->f10 = -0.5f;
    self->f14 = -0.5f;
    self->f18 = 0.0f;
    self->p_e8 = (_GXTexObj*)self->tex;
    fn_80073E84(1);
    self->u108 = 0;
    OSInitThreadQueue(self->thq);
    lbl_8054EB00 = lbl_8054EB04;
    self->u4 = 1;
    void* th = fn_8001CBD8(lbl_804A807C, 100);
    if (th != 0) {
        th = (void*)fn_800249D0(th, fn_8038CE0C, base + 0x178, 0, 4, 0x2000, 1);
    }
    self->u0 = (unsigned long)th;
    self->u10c = 1;
}

// ---------------------------------------------------------------------------------------------
extern "C" void fn_8038D210(RVL_Anim* self) {
    fn_80073E84(0);
    lbl_8054DCE8 = 1;
    long e = OSDisableInterrupts();
    self->u4 = 0;
    OSRestoreInterrupts(e);
}

// ---------------------------------------------------------------------------------------------
#pragma push
#pragma opt_common_subs off
// NONMATCHING: 86.2% table indexing, frame advance loop and unused final ScreenDisplay argument.
extern "C" void fn_8038D258(RVL_Anim* self) {
    struct SplashTables {
        char pathsAndFlags[0xd8];
        unsigned long frameCounts[4];
        unsigned long nextFrame[4];
        float frameDuration[4];
        float skipDelay[4];
        float duration[4];
    };
    const SplashTables* tables = (const SplashTables*)lbl_80446E70;
    if (self->u108 != 0) {
        return;
    }
    unsigned long idx = self->u104;
    float frameDuration = tables->frameDuration[idx];
    float skipDelay = tables->skipDelay[idx];
    float duration = tables->duration[idx];
    unsigned long long now = OSGetTime();
    float dt = (float)(lbl_8054DBD0 * fn_802A67C8(now - self->tm));
    self->tm = now;
    float elapsed = self->f10 + dt;
    float frameTime = self->f14 + dt;
    float fadeTime = self->f18 + dt;
    self->f10 = elapsed;
    self->f14 = frameTime;
    self->f18 = fadeTime;
    if (self->u1c == 0) {
        if (elapsed > duration || (elapsed > skipDelay && IO_b_JOystickIsAnyButtonPressedButMask__FUl12IO_SubSystem(0x40000, 1) != 0)) {
            self->u1c = 1;
            self->f18 = 0.0f;
        }
    }
    unsigned long frameCount = tables->frameCounts[self->u104];
    if (frameCount > 1) {
        if (self->u1c == 0 && self->f14 > frameDuration) {
            self->f14 = 0.0f;
            unsigned long nextFrame = tables->nextFrame[self->u_ec[4]];
            self->u_ec[4] = nextFrame;
            self->p_e8 = (_GXTexObj*)self->tex[nextFrame];
        }
    }
    if (self->u1c != 0 && self->f18 > 0.51) {
        while (self->u_ec[self->u104 + 1] == 0 && self->u104 + 1 < 4) {
            self->u100 += tables->frameCounts[self->u104++];
        }
        if (self->u104 + 1 >= 4) {
            fn_8038D210(self);
            return;
        }
        self->u100 += tables->frameCounts[self->u104++];
        self->u_ec[4] = self->u100;
        self->p_e8 = (_GXTexObj*)self->tex[self->u100];
        self->f14 = -0.5f;
        self->f10 = -0.5f;
        if (self->u104 == 1) {
            fn_8038DB5C(0, 0, 0);
        }
        self->u1c = 0;
    }
    unsigned char alpha = 0xff;
    if (self->u1c != 0) {
        float value = 255.0f * (1.0f - self->f18 / 0.5f);
        bool inRange = value >= 0.0f && value < 256.0f;
        alpha = inRange ? (unsigned char)value : 0;
    } else if (self->f10 < 0.0f) {
        alpha = (unsigned char)(255.0f * ((0.5f + self->f10) / 0.5f));
    }
    RVL_Screen::ScreenDisplay(self->p_e8, alpha, 0, 0, 0);
}
#pragma pop

// ---------------------------------------------------------------------------------------------
extern "C" void fn_8038D580(long idx) {
    lbl_8053EF80[idx].pal = 0;
    lbl_8053EF80[idx].state = RVL_Slot::Idle;
    lbl_8053EF80[idx].requested = 0;
    lbl_8053EF80[idx].holdMs = 1000;
    lbl_8053EF80[idx].fadeMs = 250;
    lbl_8053EF80[idx].suppressed = 1;
}

extern "C" void fn_8038D5BC(long idx, unsigned long holdMs) {
    lbl_8053EF80[idx].pal = 0;
    lbl_8053EF80[idx].state = RVL_Slot::Idle;
    lbl_8053EF80[idx].requested = 0;
    lbl_8053EF80[idx].holdMs = holdMs;
    lbl_8053EF80[idx].fadeMs = 250;
    lbl_8053EF80[idx].suppressed = 1;
}

extern "C" void fn_8038D5F4(long idx, unsigned long holdMs, unsigned long fadeMs) {
    lbl_8053EF80[idx].pal = 0;
    lbl_8053EF80[idx].state = RVL_Slot::Idle;
    lbl_8053EF80[idx].requested = 0;
    lbl_8053EF80[idx].holdMs = holdMs;
    lbl_8053EF80[idx].suppressed = lbl_80495F78[idx] != 0;
    lbl_8053EF80[idx].fadeMs = fadeMs;
}

extern "C" void fn_8038D63C(long idx, char* name) {
    if (lbl_8053EF80[idx].pal == 0) {
        RVL_Tpl t;
        t.Init(name, false);
        lbl_8053EF80[idx].pal = t.pal;
    }
    TPLGetGXTexObjFromPalette(lbl_8053EF80[idx].pal, (_GXTexObj*)lbl_8053EF80[idx].tex, 0);
}

extern "C" void fn_8038D6BC(long idx) {
    RVL_Slot* s = &lbl_8053EF80[idx];
    if (s->pal != 0) {
        fn_800403C4(lbl_804A807C, s->pal);
        s->pal = 0;
    }
}

extern "C" void fn_8038D710(long idx, unsigned long v) {
    lbl_8053EF80[idx].requested = v;
}

extern "C" long fn_8038D728(long idx) {
    long active = 1;
    if (lbl_8053EF80[idx].requested == 0 && lbl_8053EF80[idx].state == RVL_Slot::Idle) active = 0;
    return active;
}

// ---------------------------------------------------------------------------------------------
#pragma push
#pragma opt_lifetimes off
extern "C" void fn_8038D75C(long kind, unsigned char alpha) {
    float top, bottom, left, right, size;
    top = 50.0f;
    size = 56.0f;
    if (kind == 3) {
        top = 360.0f;
        left = 530.0f;
    } else {
        left = (10.0f + size) * (float)kind + top;
    }
    bottom = top + size;
    right = left + size;
    if (kind != 3) {
        char* g = lbl_8054E178;
        float ratio = (float)*(unsigned short*)((g + 0x20000) - 0x51BA) / (float)*(unsigned long*)(g + 0x874);
        top = top * ratio;
        bottom = bottom * ratio;
        if (SCGetAspectRatio() == 1) {
            left = left / 1.3684211f;
            right = right / 1.3684211f;
        }
    } else {
        float xDivisor = 1.334375f;
        float yDivisor = 1.0714285f;
        right = left + size / xDivisor;
        bottom = top + size / yDivisor;
    }
    GXLoadTexObj((_GXTexObj*)lbl_8053EF80[kind].tex, 0);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 4, 5, 5);
    RVL_Screen::PaintScreen(true, top, bottom, left, right, 0xff, 0xff, 0xff, alpha, true);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
}
#pragma pop

// ---------------------------------------------------------------------------------------------
static inline void resetSlotTimer(long idx) {
    lbl_8053EF80[idx].startTick = OSGetTick();
    lbl_8053EF80[idx].lastTick = lbl_8053EF80[idx].startTick;
}

static inline unsigned long slotElapsedMs(long idx) {
    unsigned long ticksPerMs = (*(unsigned long*)0x800000F8 >> 2) / 1000;
    // Convert each tick count separately to preserve rounding at millisecond boundaries.
    return (lbl_8053EF80[idx].lastTick / ticksPerMs) - (lbl_8053EF80[idx].startTick / ticksPerMs);
}

extern "C" void fn_8038D920(long idx) {
    if (lbl_8053EF80[idx].suppressed != 0) {
        return;
    }
    if (lbl_8053EF80[idx].pal == 0) {
        return;
    }
    if (lbl_8053EF80[idx].state == RVL_Slot::Idle) {
        if (lbl_8053EF80[idx].requested == 0) {
            return;
        }
        resetSlotTimer(idx);
        lbl_8053EF80[idx].state = RVL_Slot::FadingIn;
    }
    unsigned long elapsedMs = slotElapsedMs(idx);
    float opacity = 1.0f;
    if (lbl_8053EF80[idx].state == RVL_Slot::FadingIn) {
        if (elapsedMs < lbl_8053EF80[idx].fadeMs) {
            opacity = (float)elapsedMs / (float)lbl_8053EF80[idx].fadeMs;
        } else {
            lbl_8053EF80[idx].state = RVL_Slot::Holding;
        }
    }
    if (lbl_8053EF80[idx].state == RVL_Slot::Holding) {
        opacity = 1.0f;
        if (elapsedMs > lbl_8053EF80[idx].holdMs + lbl_8053EF80[idx].fadeMs && lbl_8053EF80[idx].requested == 0) {
            lbl_8053EF80[idx].state = RVL_Slot::FadingOut;
            resetSlotTimer(idx);
            elapsedMs = slotElapsedMs(idx);
        }
    }
    if (lbl_8053EF80[idx].state == RVL_Slot::FadingOut) {
        if (elapsedMs < lbl_8053EF80[idx].fadeMs) {
            opacity = 1.0f - (float)elapsedMs / (float)lbl_8053EF80[idx].fadeMs;
        } else {
            lbl_8053EF80[idx].state = RVL_Slot::Idle;
            opacity = 0.0f;
        }
    }

    fn_8038D75C(idx, (unsigned char)(255.0f * opacity));
    if (lbl_8053EF80[idx].state != RVL_Slot::Idle) {
        lbl_8053EF80[idx].lastTick = OSGetTick();
    }
}

// ---------------------------------------------------------------------------------------------
extern "C" void fn_8038DB5C(long idx, unsigned long a, unsigned long b) {
    if (lbl_80495F78[idx] == 0 && b == 0) {
        lbl_8053EF80[idx].suppressed = 0;
        return;
    }
    lbl_8053EF80[idx].suppressed = a;
    if (a == 0) {
        return;
    }
    lbl_8053EF80[idx].state = RVL_Slot::Idle;
    lbl_8053EF80[idx].startTick = 0;
    lbl_8053EF80[idx].lastTick = 0;
}

extern "C" void fn_8038DBC8(unsigned long a) {
    for (long i = 0; i < 4; i++) {
        fn_8038DB5C(i, a, 0);
    }
}

extern "C" void fn_8038DC10() {
    for (long i = 0; i < 4; i++) {
        fn_8038DB5C(i, 1, 1);
    }
}

extern "C" void fn_8038DC54() {
    for (long k = 0; k < 4; k++) {
        lbl_8053F080[k] = lbl_8053EF80[k].suppressed;
    }
}

extern "C" void fn_8038DC90() {
    for (long i = 0; i < 4; i++) {
        fn_8038DB5C(i, lbl_8053F080[i], 0);
    }
}
