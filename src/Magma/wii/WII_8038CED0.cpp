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
    unsigned long u00;                            // 0x00 start tick
    unsigned long u04;                            // 0x04 last tick
    long u08;                                     // 0x08 state
    unsigned long u0c;                            // 0x0c request
    unsigned long u10;                            // 0x10 active
    TPLPalette* pal;                              // 0x14
    char tex[0x20];                               // 0x18 GXTexObj
    unsigned long u38;                            // 0x38
    unsigned long u3c;                            // 0x3c
};
extern RVL_Slot lbl_8053EF80[4];
extern "C" void fn_8038DB5C(long idx, unsigned long a, unsigned long b);
// NONMATCHING: 98.8% float register order
extern "C" void fn_8038D75C(long kind, unsigned long alpha);

// ---------------------------------------------------------------------------------------------
// NONMATCHING: 88.4% register allocation and loop strength reduction (original keeps the loop induction variables and table pointers in other registers); logic verified against the asm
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
        STD_strcat(buf, s);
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
// NONMATCHING: 80.1% register allocation of the table base and fade loop (original keeps six callee-saved registers); logic verified block by block
extern "C" void fn_8038D258(RVL_Anim* self) {
    char* base = lbl_80446E70;
    if (self->u108 != 0) {
        return;
    }
    unsigned long idx = self->u104;
    float f31 = ((float*)(base + 0xf8))[idx];
    float f30 = ((float*)(base + 0x108))[idx];
    float f29 = ((float*)(base + 0x118))[idx];
    unsigned long long now = OSGetTime();
    float dt = (float)(lbl_8054DBD0 * fn_802A67C8(now - self->tm));
    self->tm = now;
    float f2 = self->f10 + dt;
    float f1 = self->f14 + dt;
    float f0 = self->f18 + dt;
    self->f10 = f2;
    self->f14 = f1;
    self->f18 = f0;
    if (self->u1c == 0) {
        if (f2 > f29 || (f2 > f30 && IO_b_JOystickIsAnyButtonPressedButMask__FUl12IO_SubSystem(0x40000, 1) != 0)) {
            self->u1c = 1;
            self->f18 = 0.0f;
        }
    }
    unsigned long cnt = ((unsigned long*)(base + 0xd8))[self->u104];
    if (cnt > 1) {
        if (self->u1c == 0 && self->f14 > f31) {
            self->f14 = 0.0f;
            unsigned long nfc = ((unsigned long*)(base + 0xe8))[self->u_ec[4]];
            self->u_ec[4] = nfc;
            self->p_e8 = (_GXTexObj*)(((char*)self) + (nfc << 5) + 0x48);
        }
    }
    if (self->u1c != 0 && self->f18 > 0.51) {
        unsigned long n = self->u104;
        while (self->u_ec[n + 1] == 0 && n + 1 < 4) {
            self->u104 = n + 1;
            self->u100 += ((unsigned long*)(base + 0xd8))[n];
            n = self->u104;
        }
        if (n + 1 >= 4) {
            fn_8038D210(self);
            return;
        }
        unsigned long c = ((unsigned long*)(base + 0xd8))[n];
        unsigned long e = self->u100;
        self->u100 = e + c;
        unsigned long n2 = self->u104 + 1;
        self->u_ec[4] = self->u100;
        self->p_e8 = (_GXTexObj*)(((char*)self) + (self->u100 << 5) + 0x48);
        self->u104 = n2;
        self->f14 = -0.5f;
        self->f10 = -0.5f;
        if (n2 == 1) {
            fn_8038DB5C(0, 0, 0);
        }
        self->u1c = 0;
    }
    if (self->u1c != 0) {
        float r = self->f18 / 0.5f;
        float g = 1.0f - r;
        float h = 255.0f * g;
        unsigned long alpha = 0;
        if (!(h >= 0.0f)) {
            if (h < 256.0f) {
                alpha = (unsigned long)(int)h & 0xff;
            }
        }
        RVL_Screen::ScreenDisplay((_GXTexObj*)self->p_e8, alpha, 0, 0, 0);
    } else {
        unsigned long alpha = 0xff;
        float f = self->f10;
        if (f < 0.0f) {
            alpha = (unsigned long)(int)(255.0f * ((0.5f + f) / 0.5f));
        }
        RVL_Screen::ScreenDisplay((_GXTexObj*)self->p_e8, alpha, 0, 0, 0);
    }
}

// ---------------------------------------------------------------------------------------------
// NONMATCHING: 95.7% register allocation of the slot pointer
extern "C" void fn_8038D580(long idx) {
    unsigned long z = 0;
    RVL_Slot* s = (RVL_Slot*)((char*)lbl_8053EF80 + (idx << 6));
    s->pal = (TPLPalette*)z;
    s->u08 = z;
    s->u0c = z;
    s->u38 = 1000;
    s->u3c = 250;
    s->u10 = 1;
}

// NONMATCHING: 94.6% register allocation of the slot pointer
extern "C" void fn_8038D5BC(long idx, unsigned long a) {
    RVL_Slot* s = &lbl_8053EF80[idx];
    s->pal = 0;
    s->u08 = 0;
    s->u0c = 0;
    s->u38 = a;
    s->u3c = 250;
    s->u10 = 1;
}

// NONMATCHING: 95.8% register allocation and store order
extern "C" void fn_8038D5F4(long idx, unsigned long a, unsigned long b) {
    unsigned long z = 0;
    RVL_Slot* s = (RVL_Slot*)((char*)lbl_8053EF80 + (idx << 6));
    s->pal = (TPLPalette*)z;
    s->u08 = z;
    s->u0c = z;
    s->u38 = a;
    s->u10 = lbl_80495F78[idx] != 0;
    s->u3c = b;
}

// NONMATCHING: 98.9% off/slot pointer registers swapped (r30/r31); logic verified
extern "C" void fn_8038D63C(long idx, char* name) {
    unsigned long off = idx << 6;
    RVL_Slot* s = &lbl_8053EF80[idx];
    if (s->pal == 0) {
        RVL_Tpl t;
        t.Init(name, false);
        s->pal = t.pal;
    }
    TPLGetGXTexObjFromPalette(s->pal, (_GXTexObj*)((char*)lbl_8053EF80 + off + 0x18), 0);
}

extern "C" void fn_8038D6BC(long idx) {
    RVL_Slot* s = &lbl_8053EF80[idx];
    if (s->pal != 0) {
        fn_800403C4(lbl_804A807C, s->pal);
        s->pal = 0;
    }
}

extern "C" void fn_8038D710(long idx, unsigned long v) {
    lbl_8053EF80[idx].u0c = v;
}

// NONMATCHING: 94.8% branch layout of the two flag tests
extern "C" long fn_8038D728(long idx) {
    RVL_Slot* s = &lbl_8053EF80[idx];
    return (s->u0c != 0) || (s->u08 != 0);
}

// ---------------------------------------------------------------------------------------------
extern "C" void fn_8038D75C(long kind, unsigned long alpha) {
    float f31 = 50.0f;
    float f3 = 56.0f;
    float f29;
    if (kind == 3) {
        f31 = 360.0f;
        f29 = 530.0f;
    } else {
        f29 = (10.0f + f3) * (float)kind + f31;
    }
    float f30 = f31 + f3;
    float f28 = f29 + f3;
    if (kind != 3) {
        char* g = lbl_8054E178;
        float ratio = (float)*(unsigned short*)((g + 0x20000) - 0x51BA) / (float)*(unsigned long*)(g + 0x874);
        f31 = f31 * ratio;
        f30 = f30 * ratio;
        if (SCGetAspectRatio() == 1) {
            f29 = f29 / 1.3684211f;
            f28 = f28 / 1.3684211f;
        }
    } else {
        f28 = f29 + f3 / 1.334375f;
        f30 = f31 + f3 / 1.0714285f;
    }
    GXLoadTexObj((_GXTexObj*)lbl_8053EF80[kind].tex, 0);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 4, 5, 5);
    RVL_Screen::PaintScreen(true, f31, f30, f29, f28, 0xff, 0xff, 0xff, (unsigned char)alpha, true);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
}

// ---------------------------------------------------------------------------------------------
// NONMATCHING: 88.9% register allocation (original keeps six callee-saved registers and re-materialises the table base); logic verified block by block
extern "C" void fn_8038D920(long idx) {
    char* base = (char*)lbl_8053EF80;
    unsigned long off = idx << 6;
    RVL_Slot* s = (RVL_Slot*)(base + off);
    if (s->u10 != 0) {
        return;
    }
    if (s->pal == 0) {
        return;
    }
    if (s->u08 == 0) {
        if (s->u0c == 0) {
            return;
        }
        s->u00 = OSGetTick();
        s->u04 = s->u00;
        s->u08 = 1;
    }
    RVL_Slot* s2 = &lbl_8053EF80[idx];
    unsigned long tpm = (*(unsigned long*)0x800000F8 >> 2) / 1000;
    unsigned long el = (s2->u04 / tpm) - (s2->u00 / tpm);
    float f31 = 1.0f;
    if (s->u08 == 1) {
        if (el < s2->u3c) {
            f31 = (float)el / (float)s2->u3c;
        } else {
            s->u08 = 2;
        }
    }
    if (s->u08 == 2) {
        RVL_Slot* s3 = (RVL_Slot*)((char*)lbl_8053EF80 + off);
        f31 = 1.0f;
        if (el > s3->u38 + s3->u3c && s3->u0c == 0) {
            s->u08 = 3;
            s3->u00 = OSGetTick();
            s3->u04 = s3->u00;
            tpm = (*(unsigned long*)0x800000F8 >> 2) / 1000;
            el = (s3->u04 / tpm) - (s3->u00 / tpm);
        }
    }
    if (s->u08 == 3) {
        if (el < s2->u3c) {
            f31 = 1.0f - (float)el / (float)s2->u3c;
        } else {
            s->u08 = 0;
            f31 = 0.0f;
        }
    }
    float v = 255.0f * f31;
    fn_8038D75C(idx, (unsigned long)(int)v & 0xff);
    if (s->u08 != 0) {
        s2->u04 = OSGetTick();
    }
}

// ---------------------------------------------------------------------------------------------
extern "C" void fn_8038DB5C(long idx, unsigned long a, unsigned long b) {
    if (lbl_80495F78[idx] == 0 && b == 0) {
        lbl_8053EF80[idx].u10 = 0;
        return;
    }
    lbl_8053EF80[idx].u10 = a;
    if (a == 0) {
        return;
    }
    lbl_8053EF80[idx].u08 = 0;
    lbl_8053EF80[idx].u00 = 0;
    lbl_8053EF80[idx].u04 = 0;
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
        lbl_8053F080[k] = lbl_8053EF80[k].u10;
    }
}

extern "C" void fn_8038DC90() {
    for (long i = 0; i < 4; i++) {
        fn_8038DB5C(i, lbl_8053F080[i], 0);
    }
}
