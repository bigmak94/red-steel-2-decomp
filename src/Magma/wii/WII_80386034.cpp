// Ubisoft Wii system layer: RVL_Screen (2D screen drawing over GX). Packet D0551 (part 1), 0x80386034-0x803868FC.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

struct _GXTexObj;
struct _GXTlutObj;
struct _GXColor { unsigned char r, g, b, a; };

extern "C" {
void GXLoadTexObj(_GXTexObj*, unsigned long);
void fn_802969A8(void* k3d);                 // K3D_S frame helper (4-byte stub)
void fn_80296C2C(void* k3d);                 // K3D_S frame helper (4-byte stub)
void fn_8038D920(long);
void fn_8020A71C(void* dst, void* src);      // 4-byte copy (the _GXColor assignment)
}
extern "C" {
void GXGetProjectionv(float* p);
void GXGetViewportv(float* p);
void GXGetVtxDescv(void* list);
void GXGetCullMode(unsigned long* mode);
void GXSetCurrentMtx(unsigned long id);
void GXSetVtxDescv(void* list);
void GXSetProjectionv(float* p);
void GXSetTexCoordGen2(long, long, long, long, long, long);
void GXSetTevDirect(long);
void GXBegin(long prim, long vtxfmt, long nverts);
void fn_8033FB30(long, long, long);
void fn_80006778(long, float, float, float, float);
void fn_8033FBF0(long, long, long, long, long);
void fn_8020AD6C(long);
void fn_8020A740(long, long, long);
void fn_80340370(long);
void fn_803403A0(long);
void fn_8033E030(long);
void fn_8033E060(long, long, long, long, long, long, long);
void fn_8033FE20(long);
void fn_8033FCC0(long, long, long, long);
void GXSetTevOp(long, long);
void fn_8033C280(long, void*);
void PSMTXIdentity(float m[3][4]);
void GXLoadPosMtxImm(float m[3][4], unsigned long id);
void C_MTXOrtho(float m[4][4], float t, float b, float l, float r, float n, float f);
void GXSetProjection(float m[4][4], unsigned long type);
void GXSetViewport(float x, float y, float w, float h, float nearz, float farz);
void GXSetScissor(unsigned long x, unsigned long y, unsigned long w, unsigned long h);
void GXSetVtxAttrFmt(long vtxfmt, long attr, long cnt, long type, long frac);
void GXClearVtxDesc();
void WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(long, long);
void* memset(void*, int, unsigned long);
}
extern unsigned char attr_list[];
extern float lbl_8054F258;
extern unsigned char* lbl_8054E1C8;
extern "C" {

void GXGetProjectionv(float* p);
void GXGetViewportv(float* p);
void GXGetVtxDescv(void* list);
void GXGetCullMode(unsigned long* mode);
void GXSetCurrentMtx(unsigned long id);
void GXSetVtxDescv(void* list);
void GXSetTexCoordGen2(long, long, long, long, long, long);
void GXSetTevDirect(long);
void GXBegin(long prim, long vtxfmt, long nverts);
void fn_8033FB30(long, long, long);
void fn_80006778(long, float, float, float, float);
void fn_8033FBF0(long, long, long, long, long);
void fn_8020AD6C(long);
void fn_8020A740(long, long, long);
void fn_80340370(long);
void fn_803403A0(long);
void fn_8033E030(long);
void fn_8033E060(long, long, long, long, long, long, long);
void fn_8033FE20(long);
void fn_8033FCC0(long, long, long, long);
void GXSetTevOp(long, long);
void fn_8033C280(long, void*);
}
extern unsigned char attr_list[];
extern float lbl_8054F258;
// CodeWarrior va_list (MSL stdarg.h layout) filled by __builtin_va_info (as in src/LyN/BVO/BVO_80176688.cpp).
struct STD_va_list_struct { char gpr; char fpr; char reserved[2]; char* input_arg_area; char* reg_save_area; };
typedef STD_va_list_struct STD_va_list[1];
extern "C" int vsprintf(char* s, const char* fmt, STD_va_list_struct* ap);

// K3D_S render root (lbl_8054E178): only the fields this TU uses.
class K3D_S {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();                        // vtable slot 0x20
    void Render_BeginNonEngineScene();
    void BeforeNonEngineFrame();
    void OSFontPrintErrorMsg(const char*);
    unsigned char p0[0x858];                  // after the vptr
    unsigned long u85c;                       // 0x85C
    unsigned char p1[0x19FE4];
    unsigned short u1AE44;                    // 0x1AE44 (width)
    unsigned short u1AE46;                    // 0x1AE46 (height)
};
extern K3D_S* lbl_8054E178;
struct EB00_ { unsigned char p[0x104]; unsigned long u104; };
extern EB00_* lbl_8054EB00;

class RVL_Tpl {
public:
    void InitTexture(unsigned int, _GXTexObj*, _GXTlutObj*);
    void Release();
};

class RVL_Screen {
public:
    static void PaintScreen(bool, float, float, float, float, unsigned char, unsigned char, unsigned char, unsigned char, bool);
    static void SwapBuffers(unsigned char, unsigned char, unsigned char);
    static void ScreenBegin(RVL_Tpl*, _GXTexObj*, int);
    static void ScreenDisplay(_GXTexObj*, unsigned char, unsigned long, unsigned long, unsigned long);
    static void ScreenDisplay(_GXTexObj*, _GXColor, unsigned long, unsigned long, unsigned long);
    static void DrawMessage(_GXColor, char*, ...);
};

void RVL_Screen::PaintScreen(bool useTex, float x0, float y0, float x1, float y1,
                             unsigned char c0, unsigned char c1, unsigned char c2, unsigned char c3, bool flagZ) {
    float proj[7];
    float vp[6];
    unsigned long cull;
    float m88[3][4];
    float m48[4][4];
    GXGetProjectionv(proj);
    GXGetViewportv(vp);
    GXGetVtxDescv(attr_list);
    GXGetCullMode(&cull);
    PSMTXIdentity(m88);
    float h = (float)(unsigned long)lbl_8054E178->u1AE46;
    float w = (float)(unsigned long)lbl_8054E178->u1AE44;
    C_MTXOrtho(m48, 0.0f, h, 0.0f, w, 0.0f, lbl_8054F258);
    GXLoadPosMtxImm(m88, 0);
    unsigned char* K = lbl_8054E1C8;
    if (*(unsigned long*)(K + 0x1b8) != 0 || *(unsigned long*)K != 0) {
        GXSetCurrentMtx(0);
        *(unsigned long*)(K + 0x1b8) = 0;
    }
    GXSetProjection(m48, 1);
    unsigned long hk = *(unsigned long*)((char*)lbl_8054E178 + 0x874);
    GXSetViewport(0.0f, 0.0f, (float)(unsigned long)lbl_8054E178->u1AE44, (float)hk, 0.0f, 1.0f);
    GXSetScissor(0, 0, lbl_8054E178->u1AE44, hk);
    fn_8020AD6C(0);
    fn_8020A740(0, 3, 0);
    if (*(unsigned char*)(lbl_8054E1C8 + 0xa8) != 1 || *(unsigned long*)lbl_8054E1C8 != 0) {
        *(unsigned char*)(lbl_8054E1C8 + 0xa8) = 1;
        fn_8033E030(1);
    }
    fn_8033E060(4, 0, 0, 1, 0, 0, 2);
    if (*(unsigned char*)(lbl_8054E1C8 + 0x130) != 1 || *(unsigned long*)lbl_8054E1C8 != 0) {
        fn_80340370(1);
        *(unsigned char*)(lbl_8054E1C8 + 0x130) = 1;
    }
    if (*(unsigned char*)(lbl_8054E1C8 + 0x131) != 1 || *(unsigned long*)lbl_8054E1C8 != 0) {
        fn_803403A0(1);
        *(unsigned char*)(lbl_8054E1C8 + 0x131) = 1;
    }
    for (long i = 0; i < 8; i++) {
        unsigned long off = i * 4;
        if (*(unsigned long*)(lbl_8054E1C8 + 0xb0 + off) != 0 || *(unsigned long*)(lbl_8054E1C8 + 0xf0 + off) != 0 ||
            *(unsigned long*)lbl_8054E1C8 != 0) {
            *(unsigned long*)(lbl_8054E1C8 + 0xb0 + off) = 0;
            *(unsigned long*)(lbl_8054E1C8 + 0xf0 + off) = 0;
            fn_8033FB30(i, *(long*)(lbl_8054E1C8 + 0xb0 + off), *(long*)(lbl_8054E1C8 + 0xf0 + off));
        }
        GXSetTevDirect(i);
    }
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    K = lbl_8054E1C8;
    if (*(unsigned long*)(K + 0x84) != 7 || *(unsigned char*)(K + 0x88) != 0 ||
        *(unsigned long*)(K + 0x8c) != 1 || *(unsigned long*)(K + 0x90) != 0 ||
        *(unsigned char*)(K + 0x94) != 0 || *(unsigned long*)K != 0) {
        fn_8033FBF0(7, 0, 1, 0, 0);
        *(unsigned long*)(K + 0x84) = 7;
        *(unsigned char*)(K + 0x88) = 0;
        *(unsigned long*)(K + 0x8c) = 1;
        *(unsigned long*)(K + 0x90) = 0;
        *(unsigned char*)(K + 0x94) = 0;
    }
    if (flagZ) {
        if (*(unsigned char*)(lbl_8054E1C8 + 0xaa) != 1 || *(unsigned long*)lbl_8054E1C8 != 0) {
            *(unsigned char*)(lbl_8054E1C8 + 0xaa) = 1;
            fn_8033FE20(1);
        }
    }
    if (useTex) {
        GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
        fn_8033FCC0(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        *(unsigned char*)(lbl_8054E1C8 + 0xa9) = 1;
        fn_8033C280(1, lbl_8054E1C8);
    } else {
        fn_8033FCC0(0, 0xff, 0xff, 4);
        GXSetTevOp(0, 4);
        *(unsigned char*)(lbl_8054E1C8 + 0xa9) = 0;
        fn_8033C280(0, lbl_8054E1C8);
    }
    memset(lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(9, 1);
    WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(0xb, 1);
    if (useTex) WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(0xd, 1);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xb, 1, 5, 0);
    if (useTex) GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);
    GXBegin(0x80, 0, 4);
    volatile unsigned char* fifob = (volatile unsigned char*)0xCC008000;
    *(volatile float*)0xCC008000 = x0;
    *(volatile float*)0xCC008000 = y0;
    fifob[0] = c0; fifob[0] = c1; fifob[0] = c2; fifob[0] = c3;
    if (useTex) { *(volatile float*)0xCC008000 = 0.0f; *(volatile float*)0xCC008000 = 0.0f; }
    *(volatile float*)0xCC008000 = x1;
    *(volatile float*)0xCC008000 = y0;
    fifob[0] = c0; fifob[0] = c1; fifob[0] = c2; fifob[0] = c3;
    if (useTex) { *(volatile float*)0xCC008000 = 1.0f; *(volatile float*)0xCC008000 = 0.0f; }
    *(volatile float*)0xCC008000 = x1;
    *(volatile float*)0xCC008000 = y1;
    fifob[0] = c0; fifob[0] = c1; fifob[0] = c2; fifob[0] = c3;
    if (useTex) { *(volatile float*)0xCC008000 = 1.0f; *(volatile float*)0xCC008000 = 1.0f; }
    *(volatile float*)0xCC008000 = x0;
    *(volatile float*)0xCC008000 = y1;
    fifob[0] = c0; fifob[0] = c1; fifob[0] = c2; fifob[0] = c3;
    if (useTex) { *(volatile float*)0xCC008000 = 0.0f; *(volatile float*)0xCC008000 = 1.0f; }
    GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
    GXSetProjectionv(proj);
    fn_8020AD6C((long)cull);
    fn_8020A740(1, 3, 1);
    GXSetVtxDescv(attr_list);
    if (!flagZ || useTex) {
        *(unsigned char*)(lbl_8054E1C8 + 0xa9) = 1;
        fn_8033C280(1, lbl_8054E1C8);
    }
}

void RVL_Screen::SwapBuffers(unsigned char, unsigned char, unsigned char) {
    fn_802969A8(lbl_8054E178);
    lbl_8054E178->v6();
    fn_80296C2C(lbl_8054E178);
}

void RVL_Screen::ScreenBegin(RVL_Tpl* t, _GXTexObj* tex, int id) {
    t->InitTexture(id, tex, 0);
}

extern "C" void fn_803868F8(RVL_Tpl* t) {
    t->Release();
}

void RVL_Screen::ScreenDisplay(_GXTexObj* tex, unsigned char c, unsigned long a, unsigned long b, unsigned long d) {
    _GXColor col;
    col.r = c; col.g = c; col.b = c; col.a = c;
    ScreenDisplay(tex, col, a, b, d);
}

// NONMATCHING: 99.8% operand order of the fmuls for w * 0.125f
void RVL_Screen::ScreenDisplay(_GXTexObj* tex, _GXColor col, unsigned long a, unsigned long b, unsigned long c) {
    unsigned long wasOn = 0;
    if (lbl_8054EB00 == 0 || lbl_8054EB00->u104 < 1) wasOn = 1;
    unsigned long saved = 1;
    if (b == 0) {
        if (wasOn) {
            saved = lbl_8054E178->u85c;
            lbl_8054E178->u85c = 1;
        }
        lbl_8054E178->Render_BeginNonEngineScene();
        lbl_8054E178->BeforeNonEngineFrame();
    }
    GXLoadTexObj(tex, 0);
    float zero = 0.0f;
    float h = (float)lbl_8054E178->u1AE46;
    float w = (float)lbl_8054E178->u1AE44;
    float f3 = zero;
    if (a != 0) {
        PaintScreen(false, zero, h, zero, w, col.r, col.g, col.b, col.a, true);
        float d = w * 0.125f;
        f3 = zero + d;
        w = w - d;
    }
    PaintScreen(true, zero, h, f3, w, col.r, col.g, col.b, col.a, true);
    fn_8038D920(3);
    if (b == 0) {
        fn_802969A8(lbl_8054E178);
        lbl_8054E178->v6();
        fn_80296C2C(lbl_8054E178);
        if (wasOn) lbl_8054E178->u85c = saved;
    }
}

void RVL_Screen::DrawMessage(_GXColor col, char* fmt, ...) {
    char buf[0x100];
    STD_va_list ap;
    __builtin_va_info(&ap);
    vsprintf(buf, fmt, &ap[0]);
    _GXColor c2 = col;
    fn_8020A71C((char*)lbl_8054E178 + 0x1ADB8, &c2);
    lbl_8054E178->OSFontPrintErrorMsg(buf);
}
