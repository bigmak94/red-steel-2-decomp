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
