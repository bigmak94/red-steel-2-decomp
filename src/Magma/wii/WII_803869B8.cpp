// Ubisoft Wii system layer: HOME menu (RVL_Home) and the NAND/file helpers it uses. Packet D0551 (part 2),
// 0x803869B8-0x80387B1C. Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

struct HBMDataInfo {
    void* file0;              // 0x00 homeBtn(_LANG).arc
    void* file4;              // 0x04 SpeakerSe.arc
    void* file8;              // 0x08 home_nosave.csv
    void* fileC;              // 0x0C config.txt (length at 0x28)
    void* p10;                // 0x10 (InitHomeMenu argument)
    unsigned long p14;        // 0x14
    unsigned long p18;        // 0x18
    unsigned long lang1C;     // 0x1C
    unsigned long p20;        // 0x20
    unsigned long p24;        // 0x24
    unsigned long len28;      // 0x28
    unsigned long p2C;        // 0x2C
    float f30;                // 0x30
    float f34;                // 0x34
    float f38;                // 0x38
    unsigned long p3C;        // 0x3C
};

// Shadow copy of the GX state (WGL render state, lbl_8054E1C8): m00 != 0 forces every cached setter to re-send its state.
struct HW_ZTex { long op; long fmt; unsigned long bias; };
struct HW_State {
    long m00;                                 // 0x00 force flag
    unsigned char p04[0x08 - 4];
    long m08;                                 // 0x08
    unsigned char p0c[0x95 - 0x0C];
    unsigned char m95;                        // 0x95
    unsigned char p96[0xA8 - 0x96];
    unsigned char ma8, ma9, maa, mab;         // 0xA8..0xAB
    long mac;                                 // 0xAC
    unsigned char pb0[0x1D0 - 0xB0];
    long m1d0;                                // 0x1D0 fog type
    unsigned long m1d4;                       // 0x1D4 fog colour
    float m1d8, m1dc, m1e0, m1e4;             // 0x1D8..0x1E4 fog range
    HW_ZTex zt;                               // 0x1E8 Z-texture op / fmt / bias
    unsigned long m1f4, m1f8;                 // 0x1F4 copy-clear colour, 0x1F8 clear z
};
struct _GXColor { unsigned char r, g, b, a; };
struct ConData { unsigned long a; float b; float c; unsigned long d; };   // 0x10 bytes, 4 entries
struct K3D_S {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(long, long);
    void Render_BeginNonEngineScene();
    void BeforeNonEngineFrame();
    void DisplayBlackScreen(unsigned long);
    unsigned char p0[0x858];                  // after the vptr
    unsigned long u85c;                       // 0x85C
    unsigned char p1[0x874 - 0x860];
    unsigned long u874, u878, u87c;           // 0x874..0x87C
    unsigned char p2[0x884 - 0x880];
    unsigned long u884;                       // 0x884
    unsigned char p3[0x1AE44 - 0x888];
    unsigned short u1AE44, u1AE46;            // 0x1AE44 backbuffer width / height
    unsigned char p4[0x1AE88 - 0x1AE48];
    float f1AE88;                             // 0x1AE88
};
class Obj_e004 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(long, long);              // vtable slot 0x28
};
extern "C" {
void* fn_8003D048(const char*, long);
unsigned long long fn_8003DDA4(void* file);
void fn_8003D550(void* file, void* buf, unsigned long n);
void fn_8003D370(void* file);
void* fn_800401B0(void* heap, unsigned long n, long align, long type);
char* strcpy(char*, const char*);
char* strcat(char*, const char*);
int sprintf(char*, const char*, ...);
unsigned char SCGetLanguage();
unsigned char SCGetAspectRatio();
unsigned long VIGetTvFormat();
unsigned long OSGetTick();
unsigned long long OSGetTime();
double fn_802A67C8(unsigned long long);
void fn_80024D18(void* mutex);
void fn_8038D580(long);
void fn_8038D63C(long, void*);
void fn_8038D5BC(long, long);
void fn_8038DB5C(long, long, long);
void fn_8038D710(long, long);
long fn_8038D728(long);
void fn_8038D920(long);
void fn_8038DC54();
void fn_8038DC90();
void fn_8038DBC8(long);
long fn_80345130(void* info);
void fn_80345360(void* a, void* b, unsigned long n);
void fn_80345250();
long fn_80345280(void* p);
void fn_803453C0();
void fn_803453D0();
void fn_802D65B0();
void WGL_WaitDrawSync__Fv();
void WGL_HW_States_Init__Fv();
void WGL_ClearXFBRq__Fv();
void WGL_SetCurrentMtx__FUl(unsigned long);
void fn_8020A740(long, long, long);
void WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(long, long, long, long);
void fn_8033FCC0(long, long, long, long);
void GXSetTevOp(long, long);
void fn_8033C280(long, void*);
void fn_8033E060(long, long, long, long, long, long, long);
void fn_8033E030(long);
void fn_8033FE20(long);
void fn_80272228(void*);
long fn_80272450(void*);
long fn_802724AC(void*);
long fn_80272138(void*);
void fn_80385E30(long, long, long);
void fn_80385F80();
unsigned long fn_80028B1C(unsigned long, unsigned long, unsigned long);
void IO_JOystickStopRumble__Fv();
void HBMIsReassignedControllers();
long WPADProbe(long, unsigned long*);
long KPADRead(long, unsigned long*, long);

void SwapBuffers__10RVL_ScreenFUcUcUc(unsigned char, unsigned char, unsigned char);
void fn_80387408();
void fn_803871E4();
long fn_80387354(unsigned long);
void fn_803878F8(unsigned long);
void fn_80387A7C();
}
extern char lbl_80495A38[];               // "HomeButton2"
// File name literals of InitHomeButtonInfo (one string pool object, each literal aligned to 4):
// 0x00 "/homeBtn.arc", 0x10.. "/homeBtn_ENG|GER|FRA|SPA|ITA|NED.arc" (0x14 each), "/SpeakerSe.arc", "/config.txt", "/home_nosave.csv"
struct HomeSfx { char arc[0x10]; char lang[6][0x14]; char se[0x10]; char cfg[0xc]; char csv[0x14]; };
extern HomeSfx lbl_804461C0;
extern char lbl_80446278[];               // "/HomeButtonSe.arc"
extern char lbl_8044628C[];               // "%s/homeBtnIcon.tpl"
extern char lbl_804462A0[];               // "nand/save.tpl"
extern char lbl_8052F9E8[];               // mutex
extern HBMDataInfo hbmInfo;
extern ConData conData[4];
extern char lbl_804A807C[];               // engine heap
extern K3D_S* lbl_8054E178;               // K3D_S render root
extern Obj_e004* lbl_8054E004;
extern void* lbl_8054E128;
extern long lbl_8054EA98;                 // HOME menu open
extern long (*lbl_8054EA9C)();            // HOME menu query callback
extern long lbl_8054EAA0;                 // HBM callback (function pointer slot)
extern long lbl_8054EAA4;                 // HOME menu ready
extern long lbl_8054EAA8;                 // HOME menu prohibited
extern long lbl_8054EAAC;
extern void* lbl_8054EAB0;                // HBM sound data
extern void* lbl_8054EAB4;                // HBM info
extern unsigned long* lbl_8054EB00;
extern char sKpads[];                     // 0xF00 per pad
extern HW_State* lbl_8054E1C8;            // WGL shadow copy of the GX state (same block as the engine)
extern double lbl_8054DBD0;                // GX/draw state object (stb 0xa9, 0xaa ...)

class RVL_Home {
public:
    static void InitHomeButtonInfo(HBMDataInfo*);
    static void InitSound(void*);
    static void HomeMenuOpen();
    static void ProcessHomeMenu();
    static unsigned long HomeMenu(unsigned long);
    static long bIsAnyHomeJustPressed();
};

// ---- 0x803869B8 ----
// Reads a whole file into a 32-byte aligned heap block (size rounded up to 32); optionally returns the file length.
// (declaration order of the locals decides the register assignment: pad, buf, l, sz, f)
void* ReadFile(const char* name, unsigned long* len) {
    unsigned long pad;
    void* buf;
    unsigned long long l;
    unsigned long sz;
    void* f;
    f = fn_8003D048(name, 0);
    if (f == 0) return 0;
    l = fn_8003DDA4(f);
    sz = ((unsigned long*)&l)[1];
    pad = sz;
    if ((sz & 31) != 0) pad = sz + (32 - (sz & 31));
    buf = fn_800401B0(lbl_804A807C, pad, 32, 2);
    fn_8003D550(f, buf, pad);
    fn_8003D370(f);
    if (len) *len = sz;
    return buf;
}

// ---- 0x80386A68 ----
// Layout scale of the HOME button (HBM): 1.3684211 (16:9 widescreen) or 1.0 (4:3) horizontally, 1.0 or 1.2 (60 Hz check
// against K3D_S+0x1AE88 == 60.0f) as the frame scale.
void SetAdjustValue(HBMDataInfo* p) {
    if (SCGetAspectRatio() != 1) {
        p->f34 = 1.0f;
        p->f38 = 1.0f;
    } else {
        p->f34 = 1.3684211f;
        p->f38 = 1.0f;
    }
    if (60.0f == lbl_8054E178->f1AE88) {
        p->f30 = 1.0f;
    } else {
        p->f30 = 1.2f;
    }
}

// ---- 0x80386AEC ----
// Loads the HOME button resources (language archive, speaker SE archive, config.txt, home_nosave.csv) from "HomeButton2/..."
// and sets the layout adjust values (4:3 / 16:9 scale 1.3684211, TV format scale 1.2 for 50 Hz).
// NONMATCHING: 97.9% for the default / language 0 file name the target computes `addi r4,r30,0` (the pooled string base + 0 is
// not folded) where we get `mr r4,r30`, with the argument registers set in the other order; float constants are anonymous
// pool entries (@N) instead of lbl_80550D30 / lbl_8054F078 / lbl_8054FA40 (same values)
void RVL_Home::InitHomeButtonInfo(HBMDataInfo* d) {
    char buf[0x40];
    const HomeSfx* sfx = &lbl_804461C0;
    strcpy(buf, lbl_80495A38);
    unsigned char lang = SCGetLanguage();
    d->lang1C = lang;
    switch (lang) {
    case 0: strcat(buf, sfx->arc); break;
    case 1: strcat(buf, sfx->lang[0]); break;
    case 2: strcat(buf, sfx->lang[1]); break;
    case 3: strcat(buf, sfx->lang[2]); break;
    case 4: strcat(buf, sfx->lang[3]); break;
    case 5: strcat(buf, sfx->lang[4]); break;
    case 6: strcat(buf, sfx->lang[5]); break;
    default:
        d->lang1C = 0;
        strcat(buf, sfx->arc);
        break;
    }
    d->file0 = ReadFile(buf, 0);
    strcpy(buf, lbl_80495A38);
    strcat(buf, sfx->se);
    d->file4 = ReadFile(buf, 0);
    strcpy(buf, lbl_80495A38);
    strcat(buf, sfx->cfg);
    d->fileC = ReadFile(buf, &d->len28);
    strcpy(buf, lbl_80495A38);
    strcat(buf, sfx->csv);
    d->file8 = ReadFile(buf, 0);
    d->p14 = 0;
    d->p18 = 1;
    d->p20 = 0;
    d->f34 = 1.3684211f;
    d->f38 = 1.0f;
    if (VIGetTvFormat() == 1) {
        d->f30 = 1.2f;
    } else {
        d->f30 = 1.0f;
    }
    SetAdjustValue(d);
}

// ---- 0x80386CD8 ----
void RVL_Home::InitSound(void* p) {
    char buf[0x40];
    strcpy(buf, lbl_80495A38);
    strcat(buf, lbl_80446278);
    if (lbl_8054EAB0 == 0) {
        lbl_8054EAB0 = ReadFile(buf, 0);
    }
    if (lbl_8054EAB4 == 0) {
        lbl_8054EAB4 = p;
    }
}

// ---- 0x80386FA4 (inferred: RVL_Home::HomeMenuUpdatePad()) ----
// HBM controller update: for each of the 4 channels probe the Wiimote (WPADProbe); when it is connected (or absent, -2)
// read the KPAD sample ring (KPADRead(chan, buf, 16)) and publish conData[chan] = { &sKpads[chan][0], x, y, type }
// with the newest KPADStatus (0xF0 bytes) copied to the persistent ring row; a disconnected channel is reset to
// { 0, 0.0f, 0.0f, 0xFD }. The device type is kept only for the core/nunchuk/classic types (0, 1, 5, 6), else 0xFD.
// KPADRec = KPADStatus: hold/trig/release, acc (3 words), acc_value/acc_speed (floats 0x18/0x1C), pos, vec, speed (0x30),
// horizon, hori_vec, hori_speed/dist/dist_vec/dist_speed (0x44-0x50), acc_vertical, dev_type..data_format (0x5C-0x5F),
// ex_status (0x50 bytes at 0x60), the 0x40-byte tail (15 words + 1) is copied by two mtctr loops like the target.
// NONMATCHING: 88.5% the target does NOT strength-reduce conData[i] in the copy path (slwi r0,r27,4 / stwx a-store kept in
// r0, copy temp in r4, destination re-computed after the loops) but does in the reset path (r25 += 0x10); every source form
// tried (pointer locals, index casts, order of the stores, inline helper, continue) gets r25 everywhere
struct KPADRec {
    unsigned long w00, w04, w08, w0c, w10, w14;
    float f18, f1c;
    unsigned long w20, w24, w28, w2c;
    float f30;
    unsigned long w34, w38, w3c, w40;
    float f44, f48, f4c, f50;
    unsigned long w54, w58;
    unsigned char b5c, b5d, b5e, b5f;
    unsigned long t1[20];
    unsigned long t2[15];
    unsigned long t3[1];
};
typedef KPADRec KRow[16];
#define LK ((KRow*)sKpads)
extern "C" void fn_80386FA4() {
    unsigned long probe;
    KPADRec kp[16];
    long i;
    for (i = 0; i < 4; i++) {
        long r3 = WPADProbe(i, &probe);
        if (r3 == 0 || r3 == -2) {
            long n = KPADRead(i, (unsigned long*)kp, 0x10);
            if (n != 0) {
                if (probe <= 1 || (probe - 5) <= 1) {
                    conData[i].d = probe;
                } else {
                    conData[i].d = 0xfd;
                }
                LK[i][0] = kp[0];
                conData[i].a = (unsigned long)&LK[i][0];
            }
        } else {
            conData[i].a = 0;
            conData[i].b = 0.0f;
            conData[i].c = 0.0f;
            conData[i].d = 0xfd;
        }
    }
}

// ---- 0x80386D4C (inferred: RVL_Home::InitHomeMenu(void*, void*, char*)) ----
extern "C" void fn_80386D4C(void* a, void* b, char* name) {
    char buf[0x40];
    RVL_Home::InitHomeButtonInfo(&hbmInfo);
    hbmInfo.p10 = a;
    hbmInfo.p2C = 0x80000;
    hbmInfo.p3C = 0;
    fn_80024D18(lbl_8052F9E8);
    strcpy(lbl_80495A38, name);
    sprintf(buf, lbl_8044628C, lbl_80495A38);
    fn_8038D580(0);
    fn_8038D63C(0, buf);
    fn_8038D5BC(1, 0x1f4);
    fn_8038D63C(1, lbl_804462A0);
    fn_8038DB5C(1, 0, 0);
    if (b != 0) {
        RVL_Home::InitSound(b);
    }
    fn_80345130(&hbmInfo);
    lbl_8054EAA4 = 1;
}

// ---- 0x80386E38 ----
void RVL_Home::HomeMenuOpen() {
    if (lbl_8054EAA4 == 0) return;
    if (lbl_8054EAA8 != 0) return;
    if (fn_8038D728(0) != 0) return;
    lbl_8054EA98 = 1;
    lbl_8054E004->v8(10, 0);
    unsigned long* r31 = lbl_8054E128 ? (unsigned long*)lbl_8054E128 : *(unsigned long**)((char*)lbl_8054E178 + 0x19E50);
    if (r31 != 0 && (fn_80272450(r31) != 0 || fn_802724AC(r31) != 0)) {
        lbl_8054EAAC = fn_80272138(r31);
    } else {
        lbl_8054EAAC = 0;
    }
    IO_JOystickStopRumble__Fv();
    if (lbl_8054EA9C != 0) {
        if (lbl_8054EA9C() == 0) {
            lbl_8054EA98 = 0;
            return;
        }
    }
    lbl_8054E178->DisplayBlackScreen(2);
    fn_80345360(lbl_8054EAB0, lbl_8054EAB4, 0x18700);
    for (unsigned long i = 0; i < 4; i++) {
        conData[i].a = 0;
        conData[i].b = 0.0f;
        conData[i].c = 0.0f;
        conData[i].d = 0xfd;
    }
    fn_80386FA4();
    fn_80345250();
    WGL_WaitDrawSync__Fv();
    fn_802D65B0();
    WGL_HW_States_Init__Fv();
    WGL_ClearXFBRq__Fv();
}

// ---- 0x803871E4 (inferred: RVL_Home::HomeMenuClose()) ----
extern "C" void fn_803871E4() {
    fn_8038DC90();
    WGL_SetCurrentMtx__FUl(0);
    fn_8020A740(1, 3, 1);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
    fn_8033FCC0(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    HW_State* hw = lbl_8054E1C8;
    hw->ma9 = 1;
    fn_8033C280(1, hw);
    fn_8033E060(4, 0, 1, 1, 0, 0, 2);
    if (lbl_8054EAA0 != 0) {
        HBMIsReassignedControllers();
        ((void (*)())lbl_8054EAA0)();
    }
    fn_803453C0();
    unsigned long* r3 = lbl_8054E128 ? (unsigned long*)lbl_8054E128 : *(unsigned long**)((char*)lbl_8054E178 + 0x19E50);
    if (r3 != 0 && lbl_8054EAAC != 0) {
        lbl_8054EAAC = 0;
        fn_80272228(r3);
    }
    WGL_ClearXFBRq__Fv();
    lbl_8054E004->v8(11, 0);
    lbl_8054E178->Render_BeginNonEngineScene();
    lbl_8054E178->v7(0x80, 0);
    lbl_8054E178->BeforeNonEngineFrame();
    WGL_ClearXFBRq__Fv();
    SwapBuffers__10RVL_ScreenFUcUcUc(1, 1, 0);
    WGL_WaitDrawSync__Fv();
    fn_802D65B0();
    WGL_HW_States_Init__Fv();
    lbl_8054EA98 = 0;
}

// ---- 0x80387354 (inferred: RVL_Home::HomeMenuUpdate(unsigned long)) ----
extern "C" long fn_80387354(unsigned long p) {
    long ret = 0;
    fn_80386FA4();
    long r31 = fn_80345280(conData);
    fn_803453D0();
    if (r31 == 0) {
        ret = 1;
    } else if (r31 == 1) {
        fn_80385E30(1, 1, 0);
    } else if (r31 == 2) {
        if (p != 0) {
            fn_80385E30(1, 0, 0);
        } else {
            fn_80385E30(0, 0, 0);
        }
    }
    if (ret != 0) {
        fn_803871E4();
    }
    return lbl_8054EA98;
}

// ---- 0x80387408 (inferred: RVL_Home::HomeMenuRender()) ----
// The GX/render state sequence is the engine's inlined cached setters (see src/LyN/render: fn_802182C8 copy-clear,
// fn_8020AD6C, fn_8020B248, WGL_SetNumChans, the Z-texture cache with its unfolded self-compares, GXSetFog cache).
// 2D setup of the HOME menu: ortho 832x456 (16:9) or 608x456 (4:3), near 0, far 500.
extern "C" {
void GXGetProjectionv(float* p);
void GXSetProjectionv(float* p);
void PSMTXIdentity(float m[3][4]);
void GXLoadPosMtxImm(float m[3][4], unsigned long id);
void GXInvalidateVtxCache();
void GXInvalidateTexAll();
void WGL_SetColorUpdate__FUc(unsigned char);
void WGL_SetAlphaUpdate__FUc(unsigned char);
void GXSetCopyClear(void* color, unsigned long z);
void GXSetViewport(float x, float y, float w, float h, float nearz, float farz);
void GXSetScissor(unsigned long x, unsigned long y, unsigned long w, unsigned long h);
void C_MTXOrtho(float* m, float t, float b, float l, float r, float n, float f);
void GXSetProjection(float* m, unsigned long type);
void fn_803452F0(long);
void fn_8033D240(long);
void fn_80340410(long);
void fn_8033FC30(long, long, unsigned long);
void fn_8033FE50(long type, float startz, float endz, float nearz, float farz, _GXColor color);
void fn_803452C0();
void GXClearVtxDesc();
void GXSetVtxAttrFmt(long vtxfmt, long attr, long cnt, long type, long frac);
void WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(long, long);
void* memset(void*, int, unsigned long);
void fn_8020A71C(void* dst, void* src);
void fn_802969A8(void* k3d);
void fn_80296C2C(void* k3d);
}
extern float lbl_8054F060;                // 0.0f
extern float lbl_8054F078;                // 1.0f
extern float lbl_8054FC48;                // 500.0f
extern float lbl_80550D34;                // 228.0f
extern float lbl_80550D38;                // -228.0f
extern float lbl_80550D3C;                // -416.0f
extern float lbl_80550D40;                // 416.0f
extern float lbl_80550D44;                // -304.0f
extern float lbl_80550D48;                // 304.0f
inline void HWS_SetCopyClear(unsigned long* clr, unsigned long z) {
    unsigned long a = *clr;
    unsigned long c12 = a;
    HW_State* rs = lbl_8054E1C8;
    if (a != rs->m1f4 || z != rs->m1f8) {
        unsigned long c8 = a;
        GXSetCopyClear(&c8, z);
        fn_8020A71C(&rs->m1f4, &c12);
        rs->m1f8 = z;
    }
}
inline void HWS_SetAC(long v) {
    HW_State* R = lbl_8054E1C8;
    if (R->mac == v && R->m00 == 0) return;
    R->mac = v;
    fn_8033D240(v);
}
inline void HWS_Set95(unsigned char v) {
    HW_State* R = lbl_8054E1C8;
    if (R->m95 == v && R->m00 == 0) return;
    R->m95 = v;
    fn_80340410(v);
}
inline void HWS_SetZTex(long op, long fmt, unsigned long bias) {
    HW_State* R = lbl_8054E1C8;
    if (R->zt.op != op || R->zt.bias != bias || R->zt.fmt != fmt || R->m00 != 0) {
        fn_8033FC30(op, fmt, bias);
        R->zt.op = op;
        R->zt.fmt = fmt;
        R->zt.bias = bias;
    }
}
inline void HWS_SetNumChans(unsigned char n) {
    HW_State* R = lbl_8054E1C8;
    if (R->ma8 != n || R->m00 != 0) {
        R->ma8 = n;
        fn_8033E030(n);
    }
}
inline void HWS_SetFog(long type, float a, float b, float c, float d, _GXColor* col) {
    HW_State* R = lbl_8054E1C8;
    if (R->m1d0 != type || R->m1d8 != a || R->m1dc != b || R->m1e0 != c || R->m1e4 != d ||
        R->m1d4 != *(unsigned long*)col || R->m00 != 0) {
        fn_8033FE50(type, a, b, c, d, *col);
        R->m1d0 = type;
        R->m1d8 = a;
        R->m1dc = b;
        R->m1e0 = c;
        R->m1e4 = d;
        fn_8020A71C(&R->m1d4, col);
    }
}
// NONMATCHING: 99.0% the copy-clear colour compare is `cmplw r31,r3` in the target (colour kept in a register) but folds to
// `cmpwi r0,0` here, the colour/fog locals sit at other stack slots (white 0x8 / fog copy 0xc / c12 0x10 / c8 0x14 in the
// target), and the float constants are anonymous pool entries (same values)
extern "C" void fn_80387408() {
    _GXColor white;
    float proj[8];
    float mtx[3][4];
    float m78[16];
    float m38[16];
    GXGetProjectionv(proj);
    WGL_HW_States_Init__Fv();
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, 3);
    lbl_8054E178->Render_BeginNonEngineScene();
    lbl_8054E178->v7(0x80, 0);
    lbl_8054E178->BeforeNonEngineFrame();
    lbl_8054E178->u874 = lbl_8054E178->u884;
    lbl_8054E178->u878 = 0;
    lbl_8054E178->u87c = 0;
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
    WGL_SetColorUpdate__FUc(1);
    WGL_SetAlphaUpdate__FUc(1);
    unsigned long clr = 0;
    HWS_SetCopyClear(&clr, 0xFFFFFF);
    float vh = (float)lbl_8054E178->u1AE46;
    float vw = (float)lbl_8054E178->u1AE44;
    GXSetViewport(lbl_8054F060, lbl_8054F060, vw, vh, lbl_8054F060, lbl_8054F078);
    GXSetScissor(0, 0, lbl_8054E178->u1AE44, lbl_8054E178->u1AE46);
    SetAdjustValue(&hbmInfo);
    if (SCGetAspectRatio() == 1) {
        C_MTXOrtho(m78, lbl_80550D34, lbl_80550D38, lbl_80550D3C, lbl_80550D40, lbl_8054F060, lbl_8054FC48);
        GXSetProjection(m78, 1);
        fn_803452F0(1);
    } else {
        C_MTXOrtho(m38, lbl_80550D34, lbl_80550D38, lbl_80550D44, lbl_80550D48, lbl_8054F060, lbl_8054FC48);
        GXSetProjection(m38, 1);
        fn_803452F0(0);
    }
    WGL_SetColorUpdate__FUc(1);
    WGL_SetAlphaUpdate__FUc(0);
    HWS_SetAC(0);
    fn_8020A740(0, lbl_8054E1C8->m08, 0);
    HWS_Set95(1);
    {
        HW_State* RS = lbl_8054E1C8;
        HWS_SetZTex(0, RS->zt.fmt, RS->zt.bias);
    }
    memset((char*)lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(4, 9, 0, 4, 0);
    GXSetVtxAttrFmt(4, 0xb, 0, 1, 0);
    WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(9, 1);
    WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(0xb, 1);
    HWS_SetNumChans(1);
    {
        HW_State* R = lbl_8054E1C8;
        R->ma9 = 0;
        fn_8033C280(0, R);
    }
    {
        HW_State* R = lbl_8054E1C8;
        if (!(R->maa == 1 && R->m00 == 0)) {
            R->maa = 1;
            fn_8033FE20(1);
        }
    }
    fn_8033FCC0(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 0, 0, 0);
    fn_8020A740(1, 3, 1);
    WGL_SetCurrentMtx__FUl(3);
    *(unsigned long*)&white = 0xffffffff;
    HWS_SetFog(0, 0.0f, 1.0f, 0.0f, 1.0f, &white);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 0, 0, 0);
    fn_8020A740(1, 3, 1);
    WGL_SetCurrentMtx__FUl(3);
    fn_803452C0();
    fn_802969A8(lbl_8054E178);
    lbl_8054E178->v6();
    fn_80296C2C(lbl_8054E178);
    WGL_HW_States_Init__Fv();
    GXSetProjectionv(proj);
}

// ---- 0x803878F8 (inferred: RVL_Home::HomeMenuLoop(unsigned long)) ----
// HOME menu main loop: runs until the menu closes; each pass updates (HomeMenuUpdate) and renders (HomeMenuRender) then
// waits until at least 1/60 s of OS time (lbl_8054DBD0 = seconds per tick, double) has elapsed since the pass started.
extern "C" void fn_803878F8(unsigned long p) {
    while (lbl_8054EA98 != 0) {
        unsigned long long t0 = OSGetTime();
        if (fn_80387354(p) != 0) {
            fn_80387408();
        }
        fn_80385F80();
        float el;
        do {
            unsigned long long now = OSGetTime();
            el = (float)(lbl_8054DBD0 * fn_802A67C8(now - t0));
        } while (el < 0.016666668f);
    }
}

// ---- 0x80387998 ----
void RVL_Home::ProcessHomeMenu() {
    if (lbl_8054EA98 != 0) return;
    unsigned long i = 0;
    while (i < 4) {
        if (fn_80028B1C(i, 0x40000, 1) != 0) break;
        i++;
    }
    if (i < 4) {
        WGL_WaitDrawSync__Fv();
        fn_802D65B0();
        HomeMenu(0);
    }
}

// ---- 0x80387A08 ----
unsigned long RVL_Home::HomeMenu(unsigned long p) {
    unsigned long start = OSGetTick() / ((*(unsigned long*)0x800000F8 >> 2) / 1000);
    fn_8038DC54();
    fn_8038DBC8(1);
    HomeMenuOpen();
    fn_803878F8(p);
    return OSGetTick() / ((*(unsigned long*)0x800000F8 >> 2) / 1000) - start;
}

// ---- 0x80387A7C (inferred: RVL_Home::HomeMenuHandleProhibited()) ----
// NONMATCHING: 99.9% only the first branch differs: `ble` instead of `beq` after the materialised (lbl != 0) flag
// (a `pr == 0` / `pr != 0` test is folded into a direct compare by the compiler, `pr > 0` keeps the flag; no source form found
// that gives the signed `cmpwi r0,0; beq` exactly)
extern "C" void fn_80387A7C() {
    if (lbl_8054EA98 != 0) return;
    long pr = lbl_8054EAA8 != 0;
    if (!(pr > 0 && RVL_Home::bIsAnyHomeJustPressed() != 0)) {
        if (fn_8038D728(0) == 0) return;
    }
    unsigned long open = 0;
    unsigned long* u = lbl_8054EB00;
    if (u != 0) {
        if (u[0x104 / 4] >= 1) open = 1;
    } else {
        open = 1;
    }
    if (open == 1) {
        long h = RVL_Home::bIsAnyHomeJustPressed();
        fn_8038D710(0, h);
        fn_8038D920(0);
    }
}

// ---- 0x80387B1C ----
long RVL_Home::bIsAnyHomeJustPressed() {
    long any = 0;
    for (long i = 0; i < 4; i++) {
        long r = fn_80028B1C(i, 0x40000, 1);
        any = ((any | r) != 0);
    }
    return any;
}
