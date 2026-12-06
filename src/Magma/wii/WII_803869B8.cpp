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

struct ConData { unsigned long a; float b; float c; unsigned long d; };   // 0x10 bytes, 4 entries
struct K3D_S {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(long, long);
    void Render_BeginNonEngineScene();
    void BeforeNonEngineFrame();
    void DisplayBlackScreen(unsigned long);
    unsigned char p0[0x858];                  // after the vptr
    unsigned long u85c;                       // 0x85C
    unsigned char p1[0x1AE88 - 0x860];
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
void fn_80272228();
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
extern char lbl_804461C0[];               // suffix table: 0x0 "/homeBtn.arc", 0x10 "_ENG", 0x24 "_GER", ...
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
extern char* lbl_8054E1C8;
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
// NONMATCHING: 98.5% register allocation of f/buf/sz
void* ReadFile(const char* name, unsigned long* len) {
    void* f = fn_8003D048(name, 0);
    if (f == 0) return 0;
    unsigned long long l = fn_8003DDA4(f);
    unsigned long sz = ((unsigned long*)&l)[1];
    unsigned long a = sz & 31;
    unsigned long pad = sz;
    if (a != 0) pad = sz + (32 - a);
    void* buf = fn_800401B0(lbl_804A807C, pad, 32, 2);
    fn_8003D550(f, buf, pad);
    fn_8003D370(f);
    if (len) *len = sz;
    return buf;
}

// ---- 0x80386A68 ----
// NONMATCHING: 92.4% codegen differs (float constant loads/branches not analysed)
void SetAdjustValue(HBMDataInfo* p) {
    if (SCGetAspectRatio() == 1) {
        p->f34 = 1.3684211f;
        p->f38 = 1.0f;
    } else {
        p->f34 = 1.0f;
        p->f38 = 1.0f;
    }
    if (60.0f == lbl_8054E178->f1AE88) {
        p->f30 = 1.0f;
    } else {
        p->f30 = 1.2f;
    }
}

// ---- 0x80386AEC ----
// NONMATCHING: 97.9% float constants are anonymous pool entries (lfs @55 vs lbl_80550D30), case 0 suffix add
// NONMATCHING: 82.0% codegen differs (language strcat chain as a switch; the compare-chain form was worse, 63%)
void RVL_Home::InitHomeButtonInfo(HBMDataInfo* d) {
    char buf[0x40];
    const char* sfx = lbl_804461C0;
    strcpy(buf, lbl_80495A38);
    unsigned char lang = SCGetLanguage();
    d->lang1C = lang;
    switch (lang) {
    case 0: strcat(buf, sfx + 0x0); break;
    case 1: strcat(buf, sfx + 0x10); break;
    case 2: strcat(buf, sfx + 0x24); break;
    case 3: strcat(buf, sfx + 0x38); break;
    case 4: strcat(buf, sfx + 0x4c); break;
    case 5: strcat(buf, sfx + 0x60); break;
    case 6: strcat(buf, sfx + 0x74); break;
    default:
        d->lang1C = 0;
        strcat(buf, sfx + 0x0);
        break;
    }
    d->file0 = ReadFile(buf, 0);
    strcpy(buf, lbl_80495A38);
    strcat(buf, sfx + 0x88);
    d->file4 = ReadFile(buf, 0);
    strcpy(buf, lbl_80495A38);
    strcat(buf, sfx + 0x98);
    d->fileC = ReadFile(buf, &d->len28);
    strcpy(buf, lbl_80495A38);
    strcat(buf, sfx + 0xa4);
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
// NONMATCHING: 99.8% codegen differs (not analysed)
void RVL_Home::InitSound(void* p) {
    char buf[0x20];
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
// NONMATCHING: 85.0% KPAD record copy (struct assign, tail split 20/14/2 words matches the loops); register allocation and
// the position of the conData[i].a store differ, the frame is 0x40 bytes smaller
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
    unsigned long t2[14];
    unsigned long t3[2];
};
extern "C" void fn_80386FA4() {
    unsigned long probe = 0;
    KPADRec kp[16];
    long i;
    unsigned long sub = 0;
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
                KPADRec* dst = (KPADRec*)(sKpads + sub);
                conData[i].a = (unsigned long)dst;
                *dst = kp[0];
            }
        } else {
            conData[i].a = 0;
            conData[i].b = 0.0f;
            conData[i].c = 0.0f;
            conData[i].d = 0xfd;
        }
        sub += 0xf00;
    }
}

// ---- 0x80386D4C (inferred: RVL_Home::InitHomeMenu(void*, void*, char*)) ----
// NONMATCHING: 99.9% codegen differs (not analysed)
extern "C" void fn_80386D4C(void* a, void* b, char* name) {
    char buf[0x20];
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
// NONMATCHING: 98.7% codegen differs (not analysed)
void RVL_Home::HomeMenuOpen() {
    if (lbl_8054EAA4 == 0) return;
    if (lbl_8054EAA8 != 0) return;
    if (fn_8038D728(0) != 0) return;
    lbl_8054EA98 = 1;
    lbl_8054E004->v8(10, 0);
    unsigned long* r31 = (unsigned long*)lbl_8054E128;
    if (r31 == 0) {
        r31 = *(unsigned long**)((char*)lbl_8054E178 + 0x19E50);
    }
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
// NONMATCHING: 97.5% codegen differs (not analysed)
extern "C" void fn_803871E4() {
    fn_8038DC90();
    WGL_SetCurrentMtx__FUl(0);
    fn_8020A740(1, 3, 1);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
    fn_8033FCC0(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    lbl_8054E1C8[0xa9] = 1;
    fn_8033C280(1, lbl_8054E1C8);
    fn_8033E060(4, 0, 1, 1, 0, 0, 2);
    if (lbl_8054EAA0 != 0) {
        HBMIsReassignedControllers();
        ((void (*)())lbl_8054EAA0)();
    }
    fn_803453C0();
    unsigned long* r3 = (unsigned long*)lbl_8054E128;
    if (r3 == 0) {
        r3 = *(unsigned long**)((char*)lbl_8054E178 + 0x19E50);
    }
    if (r3 != 0 && lbl_8054EAAC != 0) {
        lbl_8054EAAC = 0;
        fn_80272228();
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
// NONMATCHING: draft from the asm: the GX/render call sequence and the flag ladder are reconstructed; register allocation and
// the float constant pool differ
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
void C_MTXOrtho(float m[4][4], float t, float b, float l, float r, float n, float f);
void GXSetProjection(float m[4][4], unsigned long type);
void fn_803452F0(long);
void fn_8033D240(long);
void fn_80340410(long);
void fn_8033FC30(long, long, long);
void fn_8033FE50(long, void*, float, float, float, float);
void fn_803452C0();
void GXClearVtxDesc();
void GXSetVtxAttrFmt(long vtxfmt, long attr, long cnt, long type, long frac);
void WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(long, long);
void* memset(void*, int, unsigned long);
void fn_8020A71C(void* dst, void* src);
void fn_802969A8(void* k3d);
void fn_80296C2C(void* k3d);
}
extern "C" void fn_80387408() {
    float proj[8];
    float mtx[3][4];
    float m78[4][4];
    float m38[4][4];
    unsigned long c8, c10, c14, cC;
    GXGetProjectionv(proj);
    WGL_HW_States_Init__Fv();
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, 3);
    lbl_8054E178->Render_BeginNonEngineScene();
    lbl_8054E178->v7(0x80, 0);
    lbl_8054E178->BeforeNonEngineFrame();
    *(unsigned long*)((char*)lbl_8054E178 + 0x874) = *(unsigned long*)((char*)lbl_8054E178 + 0x884);
    *(unsigned long*)((char*)lbl_8054E178 + 0x878) = 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x87c) = 0;
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
    WGL_SetColorUpdate__FUc(1);
    WGL_SetAlphaUpdate__FUc(1);
    unsigned long zero = 0;
    c10 = 0;
    if (*(unsigned long*)(lbl_8054E1C8 + 0x1f4) == 0 && *(unsigned long*)(lbl_8054E1C8 + 0x1f8) == 0xffffff) {
    } else {
        unsigned long one = 0x1000000;
        c14 = 0;
        GXSetCopyClear(&c14, one - 1);
        fn_8020A71C(lbl_8054E1C8 + 0x1f4, &c10);
        *(unsigned long*)(lbl_8054E1C8 + 0x1f8) = one - 1;
    }
    unsigned short wA = *(unsigned short*)((char*)lbl_8054E178 + 0x1AE44);
    unsigned short wB = *(unsigned short*)((char*)lbl_8054E178 + 0x1AE46);
    GXSetViewport(0.0f, 0.0f, (float)wA, (float)wB, 0.0f, 1.0f);
    GXSetScissor(0, 0, wA, wB);
    SetAdjustValue(&hbmInfo);
    if ((unsigned char)SCGetAspectRatio() == 1) {
        C_MTXOrtho(m78, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        GXSetProjection(m78, 1);
        fn_803452F0(1);
    } else {
        C_MTXOrtho(m38, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        GXSetProjection(m38, 1);
        fn_803452F0(0);
    }
    WGL_SetColorUpdate__FUc(1);
    WGL_SetAlphaUpdate__FUc(0);
    if (*(unsigned long*)(lbl_8054E1C8 + 0xac) != 0 || *(unsigned long*)lbl_8054E1C8 != 0) {
        *(unsigned long*)(lbl_8054E1C8 + 0xac) = 0;
        fn_8033D240(0);
    }
    fn_8020A740(0, *(long*)(lbl_8054E1C8 + 8), 0);
    if (*(unsigned char*)(lbl_8054E1C8 + 0x95) != 1 || *(unsigned long*)lbl_8054E1C8 != 0) {
        *(unsigned char*)(lbl_8054E1C8 + 0x95) = 1;
        fn_80340410(1);
    }
    if (*(unsigned long*)(lbl_8054E1C8 + 0x1e8) != 0 || *(unsigned long*)lbl_8054E1C8 != 0) {
        fn_8033FC30(0, *(long*)(lbl_8054E1C8 + 0x1ec), *(long*)(lbl_8054E1C8 + 0x1f0));
        *(unsigned long*)(lbl_8054E1C8 + 0x1e8) = 0;
        *(unsigned long*)(lbl_8054E1C8 + 0x1ec) = *(unsigned long*)(lbl_8054E1C8 + 0x1ec);
        *(unsigned long*)(lbl_8054E1C8 + 0x1f0) = *(unsigned long*)(lbl_8054E1C8 + 0x1f0);
    }
    memset(lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(4, 9, 0, 4, 0);
    GXSetVtxAttrFmt(4, 0xb, 0, 1, 0);
    WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(9, 1);
    WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(0xb, 1);
    if (*(unsigned char*)(lbl_8054E1C8 + 0xa8) != 1 || *(unsigned long*)lbl_8054E1C8 != 0) {
        *(unsigned char*)(lbl_8054E1C8 + 0xa8) = 1;
        fn_8033E030(1);
    }
    *(unsigned char*)(lbl_8054E1C8 + 0xa9) = 0;
    fn_8033C280(0, lbl_8054E1C8);
    if (*(unsigned char*)(lbl_8054E1C8 + 0xaa) != 1 || *(unsigned long*)lbl_8054E1C8 != 0) {
        *(unsigned char*)(lbl_8054E1C8 + 0xaa) = 1;
        fn_8033FE20(1);
    }
    fn_8033FCC0(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 0, 0, 0);
    fn_8020A740(1, 3, 1);
    WGL_SetCurrentMtx__FUl(3);
    c8 = 0xffffffff;
    cC = 0xffffffff;
    if (*(unsigned long*)(lbl_8054E1C8 + 0x1d0) == 0 && *(float*)(lbl_8054E1C8 + 0x1d8) == 0.0f &&
        *(float*)(lbl_8054E1C8 + 0x1dc) == 1.0f && *(float*)(lbl_8054E1C8 + 0x1e0) == 0.0f &&
        *(float*)(lbl_8054E1C8 + 0x1e4) == 1.0f && *(unsigned long*)(lbl_8054E1C8 + 0x1d4) == 0xffffffff &&
        *(unsigned long*)lbl_8054E1C8 == 0) {
    } else {
        fn_8033FE50(0, &cC, 0.0f, 1.0f, 0.0f, 1.0f);
        *(unsigned long*)(lbl_8054E1C8 + 0x1d0) = 0;
        *(float*)(lbl_8054E1C8 + 0x1d8) = 0.0f;
        *(float*)(lbl_8054E1C8 + 0x1dc) = 1.0f;
        *(float*)(lbl_8054E1C8 + 0x1e0) = 0.0f;
        *(float*)(lbl_8054E1C8 + 0x1e4) = 1.0f;
        fn_8020A71C(lbl_8054E1C8 + 0x1d4, &c8);
    }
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
// NONMATCHING: 94.9% codegen differs (not analysed)
extern "C" void fn_803878F8(unsigned long p) {
    float limit = 0.0f;   // lbl_8054F26C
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
        } while (el < limit);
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
// NONMATCHING: 53.2% codegen differs in the prohibited-state condition chain (not analysed)
extern "C" void fn_80387A7C() {
    if (lbl_8054EA98 != 0) return;
    if (lbl_8054EAA8 == 0 || RVL_Home::bIsAnyHomeJustPressed() == 0) {
        if (fn_8038D728(0) == 0) return;
    }
    unsigned long open = 0;
    unsigned long* u = lbl_8054EB00;
    if (u == 0 || u[0x104 / 4] >= 1) open = 1;
    if (open == 1) {
        long h = RVL_Home::bIsAnyHomeJustPressed();
        fn_8038D710(0, h);
        fn_8038D920(0);
    }
}

// ---- 0x80387B1C ----
// NONMATCHING: 96.8% codegen differs (not analysed)
long RVL_Home::bIsAnyHomeJustPressed() {
    long any = 0;
    for (unsigned long i = 0; i < 4; i++) {
        long r = fn_80028B1C(i, 0x40000, 1);
        r = any | r;
        any = (r != 0);
    }
    return any;
}
