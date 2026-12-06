// AFX effect routines (render 8028C900-80290EDC): AFX_S_Water (RetrieveDiff, Apply, FB_FreeAll),
// AFX_S_OcclusionSilhouette::Apply, AFX_S_OldMovie::FB_FreeAll, the AFX_PrepareBlending family, AFX_DrawQuad_*
// screen/viewport quads, AFX_BigBlur, AFX refraction start/end and screen/indirect copies, AFX_S_PerObject
// viewport computation (fn_80290D20) and AFX_S_External::u32_LockBuffer.
// Layouts follow the asm (char padding, real offsets). Buffer slot lists: count word followed by an array of
// unsigned long slot indices, each released through fn_8028797C (AFX_S_Buffers slot free).
// Struct arguments of 4 bytes (_GXColor) are passed by address in CodeWarrior's ABI: callers pass a copy.
#include "LyN/lyn.h"

#pragma pool_data on

enum _GXTexFmt { _GX_TexFmt_Unused = 0 };
enum _GXColorSrc { _GX_SRC_REG_ = 0 };
enum _GXTevMode { _GX_TEV_MODE_ = 0 };
enum _GXBlendFactor { _GX_BF_ = 0 };
enum _GXBlendMode { _GX_BM_ = 0 };
enum _GXLogicOp { _GX_LO_ = 0 };
enum _GXAttr { _GX_AT_ = 0 };
enum _GXAttrType { _GX_AT_TYPE_ = 0 };
struct _GXColor { unsigned char r, g, b, a; };

struct AFX_S_Buffers {
    void FB_CopyEFB(unsigned long, unsigned char, unsigned long, _GXTexFmt, unsigned long, unsigned long);
    void FB_CopyEFB_VP(unsigned long, unsigned short, unsigned short, unsigned short, unsigned short,
                       unsigned long, unsigned long, _GXTexFmt, unsigned long, unsigned long, unsigned long);
};

extern "C" void fn_8028797C(AFX_S_Buffers* buffers, unsigned long idx);   // release buffer slot idx
extern "C" void fn_8033C330();
extern "C" float __fabsf(float);
extern "C" void fn_8033F820(long, long, long, long, long);
extern "C" void fn_8033F860(long, long, long, long, long);
extern "C" void fn_8033F8A0(long, long, long, long, long, long);
extern "C" void fn_8033F900(long, long, long, long, long, long);
extern "C" void GXSetTevKAlphaSel(unsigned long, unsigned long);
extern "C" void GXSetTevKColorSel(unsigned long, unsigned long);
extern "C" void GXSetTevKColor(unsigned long, void*);
extern "C" void GXSetTevDirect(unsigned long);
extern "C" void GXSetTevIndWarp(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
extern "C" void GXSetIndTexOrder(unsigned long, unsigned long, unsigned long);
extern "C" void GXSetIndTexCoordScale(unsigned long, unsigned long, unsigned long);
extern "C" void GXSetIndTexMtx(unsigned long, float*, long);
extern "C" void GXLoadTexObj(void*, unsigned long);
extern "C" void GXInvalidateTexAll();
extern "C" void GXClearVtxDesc();
extern "C" void GXSetTexCoordGen2(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
extern "C" void fn_8033E060(long, long, long, long, long, long, long);
extern "C" void fn_8033C280(long, void*);
void AFX_DrawQuad_VP_Z(float, float, float, float, float, _GXColor, float, float);                                             // called after the EFB copy
extern "C" unsigned long fn_80287638(AFX_S_Buffers* buffers, unsigned long a, unsigned short b, unsigned short c, _GXTexFmt fmt);
extern "C" void fn_802182C8(void* p, unsigned long n);

// Refraction parameter block: three buffer slots (s0 = screen copy, s4, s8) and a 4-short rectangle at 0x0c.
struct AfxRefracParams {
    unsigned long s0, s4, s8;               // 0x00 0x04 0x08
    unsigned short a0c, a0e, a10, a12;      // 0x0c..0x13
};

extern "C" void fn_8020AD6C(long);
extern "C" void fn_80006778(long, float, float, float, float);
extern "C" void fn_8020B190(long, long, long, long, long);
extern "C" void fn_8020B248(long);
extern "C" void fn_8020A740(long, long, long);
extern "C" void fn_8021814C(long);
extern "C" void fn_8033C280(long, void*);
extern "C" void fn_8033DF50(long, unsigned long*);
extern "C" void fn_8033E060(long, long, long, long, long, long, long);
extern "C" void fn_8033FCC0(long, long, long, long);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void GXBegin(unsigned long prim, unsigned long vtxfmt, unsigned long nverts);
extern "C" void GXSetProjection(void* mtx, unsigned long type);
extern "C" void GXLoadPosMtxImm(void* mtx, unsigned long id);
extern "C" void GXSetTevOp(unsigned long stage, unsigned long mode);
extern "C" void GXSetCopyFilter(unsigned long aa, void* pattern, unsigned long vf, void* vfilter);
extern "C" void GXSetTexCopyDst(unsigned short w, unsigned short h, unsigned long fmt, unsigned long mip);
extern "C" void GXSetTexCopySrc(unsigned short l, unsigned short t, unsigned short w, unsigned short h);
extern "C" void GXCopyTex(void* dest, unsigned long clear);
extern "C" void GXPixModeSync();
extern "C" void GXClearVtxDesc();
extern "C" void GXSetTexCoordGen2(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
void WGL_Position3f32(float, float, float);
void WGL_SetColorUpdate(unsigned char);
void WGL_SetAlphaUpdate(unsigned char);
void WGL_SetNumChans(unsigned char);
void WGL_SetNumIndStages(unsigned char);
void WGL_SetVtxDesc(_GXAttr, _GXAttrType);
void WGL_SetBlendMode(_GXBlendMode, _GXBlendFactor, _GXBlendFactor, _GXLogicOp);
void AFX_PrepareBlending(_GXColorSrc, unsigned long, unsigned long, _GXTevMode, _GXBlendFactor, _GXBlendFactor);
void AFX_PrepareBlending_Lite(_GXColorSrc, unsigned long);
void AFX_PrepareBlending_Minimal(_GXColorSrc, unsigned long);

extern unsigned long lbl_80550064;
extern unsigned long lbl_80550068;
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F07C;
extern float lbl_8054F1C8;
extern char* lbl_8054E178;                  // render root (K3D_S*): +0x1AD24 projection, +0x1AD64 pos matrix, +0x1AFA8 buffers
extern char* lbl_8054E1C8;
extern unsigned long lbl_80550084;
extern float lbl_8054F0DC;
extern float lbl_8054FDF0;
extern float lbl_80550054;
extern _GXColor lbl_80550070;
extern "C" void PSMTXTrans(float* m, float x, float y, float z);
extern "C" void GXLoadTexMtxImm(float* m, unsigned long id, unsigned long type);

extern float lbl_8054F1B4;
extern _GXColor lbl_80550060;
extern unsigned long lbl_8054D264;
extern float lbl_8054F078;
extern float lbl_8054F1B0;
// Render-root buffer manager (lbl_8054E178 + 0x1AFA8).
inline AFX_S_Buffers* RB() { return *(AFX_S_Buffers**)(lbl_8054E178 + 0x1AFA8); }                  // RSState_ block: +0x34 vtx desc (0x50 bytes), +0xA9 flag

// ---- AFX_S base (virtual slots: 0 dtor, 1 Apply, 2 SetParamsFromVars, 3..6 vf3..vf6) ----
struct K3D_HLSL_tt_StoreVar;
class AFX_S_Base {
public:
    virtual ~AFX_S_Base();
    virtual void Apply() = 0;
    virtual void SetParamsFromVars(K3D_HLSL_tt_StoreVar* table, unsigned long n, unsigned long bind) = 0;
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    unsigned long x04;                      // 0x04
    AFX_S_Buffers* buf;                     // 0x08
    unsigned long w0c, x10, x14;            // 0x0c 0x10 0x14
};

// ---- AFX_S_Water (EFB copy for refraction/diff, slot list at 0x34/0x38, texture ids at 0x38..0x44) ----
class AFX_S_Water : public AFX_S_Base {
public:
    void RetrieveDiff();
    void FB_FreeAll();
    void Apply();
    unsigned short h18, h1a, h1c, h1e;      // 0x18..0x1f (EFB copy rectangle)
    float f20, f24, f28, f2c;               // 0x20..0x2f
    char p30[4];
    unsigned long n34;                      // 0x34 slot count
    unsigned long s38[4];                   // 0x38..0x47 slot indices / texture ids (s38[3] = 0x44)
    unsigned long f48;                      // 0x48 copy enable
    float f4c;                              // 0x4c
    char p50[0xc];
    float f5c, f60;                         // 0x5c 0x60
};

// ---- AFX_S_OcclusionSilhouette (quad rectangle x/y/w/h at 0x20..0x2c, mode at 0x34) ----
class AFX_S_OcclusionSilhouette {
public:
    void Apply();
    void* vt;                               // 0x00
    char p04[4];
    AFX_S_Buffers* buf;                     // 0x08
    char p0c[0x20 - 0x0c];
    float x, y, w, h;                       // 0x20 0x24 0x28 0x2c
    char p30[4];
    unsigned long mode;                     // 0x34
};

// ---- AFX_S_OldMovie (slot list count at 0x18, slots at 0x1c) ----
class AFX_S_OldMovie {
public:
    void FB_FreeAll();
    void* vt;                               // 0x00
    char p04[4];
    AFX_S_Buffers* buf;                     // 0x08
    char p0c[0x18 - 0x0c];
    unsigned long n18;                      // 0x18 slot count
    unsigned long s1c[1];                   // 0x1c slot indices
};

// ---- AFX_S_External (buffer wrapper, 8 lock flags at 0x18) ----
class AFX_S_External {
public:
    void u32_LockBuffer(unsigned long, unsigned short, unsigned short, _GXTexFmt);
    void* vt;                               // 0x00
    char p04[4];
    AFX_S_Buffers* buffers;                 // 0x08
    char p0c[0xc];
    unsigned long slot[8];                  // 0x18
};

// Per-object viewport block (AFX_S_PerObject layout): size and flag words, rectangle shorts, float scale/offset.
struct AFX_VP_ {
    char p00[0x10];
    unsigned long w10;                      // 0x10 render-target width
    unsigned long h14;                      // 0x14 render-target height
    unsigned short q18, q1a, q1c, q1e;      // 0x18..0x1f rectangle x, y, w, h
    float f20, f24, f28, f2c;               // 0x20..0x2f UV offset / scale
    unsigned long x30;                      // 0x30 valid flag
};

void AFX_S_Water::RetrieveDiff() {
    if (f48) {
        buf->FB_CopyEFB_VP(s38[3], h18, h1a, h1c, h1e, 0, 0, (_GXTexFmt)0x28, 0, 0, 0);
        fn_8033C330();
    }
}

// NONMATCHING: 90% TEV stage and indirect setup order; target has a 0x60 frame (extra double temps) vs our 0x50
void AFX_S_Water::Apply() {
    float mtx[6] = {0, 0, 0, 0, 0, 0};
    int r30 = !(f5c >= lbl_8054F060);
    GXInvalidateTexAll();
    float wf = (float)x10;
    float cx = lbl_8054F0DC * (f4c * (wf * lbl_8054F1B4));
    float cy = lbl_8054F0DC * (f4c * (wf / (float)x14));
    mtx[2] = cx;
    mtx[5] = cy;
    GXSetProjection(lbl_8054E178 + 0x1AD24, 1);
    GXLoadPosMtxImm(lbl_8054E178 + 0x1AD64, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    *(unsigned char*)(lbl_8054E1C8 + 0xA9) = 1;
    fn_8033C280(1, lbl_8054E1C8);
    WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)1, (_GXBlendFactor)0, (_GXLogicOp)5);
    WGL_SetNumChans(0);
    fn_8033E060(4, 0, 0, 0, 0, 0, 2);
    memset(lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((_GXAttr)9, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)1);
    fn_8020A740(0, 7, 0);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetIndTexOrder(0, 0, 1);
    fn_8033FCC0(0, 0, 0, 0xFF);
    fn_8033F820(0, 0xF, 0xF, 0xF, 8);
    fn_8033F8A0(0, 0, 0, 0, 1, 1);
    fn_8033F860(0, 7, 7, 7, 4);
    fn_8033F900(0, 0, 0, 0, 1, 1);
    fn_8033FCC0(1, 0, 2, 0xFF);
    GXSetTevKAlphaSel(1, 0);
    fn_8033F820(1, 8, 0xD, 0xC, 0);
    fn_8033F8A0(1, 0, 0, 0, 1, 0);
    fn_8033F860(1, 7, 7, 6, 7);
    fn_8033F900(1, 8, 0, 0, 1, 0);
    fn_8033FCC0(2, 0, 0, 0xFF);
    fn_8033F820(2, 2, 8, 1, 0xF);
    fn_8033F8A0(2, 0, 0, 0, 1, 0);
    fn_8033F860(2, 7, 7, 7, 7);
    fn_8033F900(2, 0, 0, 0, 1, 0);
    long stage = 3;
    if (f48 != 0) {
        GXSetTevKColorSel(3, 0x1C);
        fn_8033FCC0(3, 0, 3, 0xFF);
        fn_8033F820(3, 0xF, 8, 0xE, 0xF);
        fn_8033F8A0(3, 0, 0, 2, 1, 1);
        fn_8033F860(3, 7, 7, 7, 0);
        fn_8033F900(3, 0, 0, 0, 1, 1);
        GXSetTevKColorSel(4, 0x1D);
        fn_8033FCC0(4, 0, 3, 0xFF);
        fn_8033F820(4, 8, 0xE, 2, 0xF);
        fn_8033F8A0(4, 8, 0, 0, 1, 1);
        fn_8033F860(4, 7, 7, 7, 0);
        fn_8033F900(4, 0, 0, 0, 1, 1);
        GXSetTevKColorSel(5, 4);
        fn_8033FCC0(5, 0, 2, 0xFF);
        fn_8033F820(5, 2, 0xF, 8, 0);
        fn_8033F8A0(5, r30 != 0, 0, 0, 1, 0);
        fn_8033F860(5, 7, 7, 7, 0);
        fn_8033F900(5, 0, 0, 0, 1, 0);
        stage = 6;
    }
    float ab = __fabsf(f5c);
    unsigned long c14 = 0;
    ((unsigned char*)&c14)[3] = (unsigned char)(lbl_8054F1B0 * ab);
    unsigned long c0 = c14;
    GXSetTevKColor(0, &c0);
    unsigned long c1 = c14;
    ((unsigned char*)&c1)[3] = (unsigned char)(lbl_8054F1B0 * f60);
    GXSetTevKColor(1, &c1);
    GXSetIndTexMtx(3, mtx, 1);
    GXSetTevIndWarp(0, 0, 1, 0, 3);
    GXSetTevIndWarp(1, 0, 1, 0, 3);
    fn_8021814C(stage);
    WGL_SetNumIndStages(1);
    GXLoadTexObj((char*)buf + s38[0] * 0x28 + 0x10, 0);
    GXLoadTexObj((char*)buf + s38[1] * 0x28 + 0x10, 1);
    GXLoadTexObj((char*)buf + s38[2] * 0x28 + 0x10, 2);
    if (f48 != 0) {
        GXLoadTexObj((char*)buf + s38[3] * 0x28 + 0x10, 3);
    }
    AFX_DrawQuad_VP_Z(f20, f24, lbl_8054F060, lbl_8054F078, lbl_8054F078, lbl_80550060, f28, f2c);
    WGL_SetNumIndStages(0);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetTevDirect(0);
    GXSetTevDirect(1);
    vf6();
}

void AFX_S_Water::FB_FreeAll() {
    for (unsigned long i = 0; i < n34; i++) {
        fn_8028797C(buf, s38[i]);
    }
}

void AFX_S_OcclusionSilhouette::Apply() {
    unsigned long v31 = lbl_80550064;
    unsigned long v30 = lbl_80550068;
    if (mode == 0) {
        AFX_PrepareBlending((_GXColorSrc)0, 0, 0, (_GXTevMode)4, (_GXBlendFactor)1, (_GXBlendFactor)0);
        WGL_SetColorUpdate(0);
        WGL_SetAlphaUpdate(1);
        unsigned long t = v31;
        fn_8033DF50(4, &t);
    } else {
        AFX_PrepareBlending((_GXColorSrc)0, 0, 0, (_GXTevMode)4, (_GXBlendFactor)6, (_GXBlendFactor)7);
        WGL_SetColorUpdate(1);
        WGL_SetAlphaUpdate(0);
        unsigned long t = v30;
        fn_8033DF50(4, &t);
    }
    fn_8020AD6C(0);
    fn_80006778(0, lbl_8054F060, lbl_8054F060, lbl_8054F060, lbl_8054F060);
    fn_8020B190(7, 0, 1, 7, 0);
    fn_8020B248(0);
    GXBegin(0x80, 3, 4);
    WGL_Position3f32(x, y, lbl_8054F060);
    WGL_Position3f32(x + w, y, lbl_8054F060);
    WGL_Position3f32(x + w, y + h, lbl_8054F060);
    WGL_Position3f32(x, y + h, lbl_8054F060);
}

// NONMATCHING: 82% FIFO store scheduling and coordinate recompute; target keeps an extra 16 bytes of setup
extern "C" void fn_8028D1D0(AFX_VP_* s, float a, float b, float c, float d, float e) {
    unsigned long w = s->w10;
    unsigned long h = s->h14;
    float u = a / (float)w;
    float v = b / (float)h;
    float fx = lbl_8054F07C * u - lbl_8054F078;
    float fy = lbl_8054F07C * v - lbl_8054F078;
    float t = (lbl_8054F07C * v - lbl_8054F078) * (e * ((float)h / (float)w));
    float var = d + -((c * (fx * fx + t * t)) - lbl_8054F078);
    if (var < lbl_8054F060) {
        var = lbl_8054F060;
    } else if (var > lbl_8054F078) {
        var = lbl_8054F078;
    }
    *(volatile float*)0xCC008000 = fx;
    *(volatile float*)0xCC008000 = fy;
    unsigned char col = (unsigned char)(0xFF - (int)(lbl_8054F1B0 * var));
    *(volatile float*)0xCC008000 = lbl_8054F1C8;
    *(volatile unsigned char*)0xCC008000 = col;
    *(volatile unsigned char*)0xCC008000 = col;
    *(volatile unsigned char*)0xCC008000 = col;
    *(volatile unsigned char*)0xCC008000 = col;
}

// NONMATCHING: 92% grid loop register allocation and branch layout
extern "C" void fn_8028D2CC(AFX_VP_* s, float a, float b, float c) {
    if (!(a <= lbl_8054F060)) {
        AFX_PrepareBlending((_GXColorSrc)1, 0, 0, (_GXTevMode)4, (_GXBlendFactor)4, (_GXBlendFactor)5);
        fn_8021814C(1);
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
        WGL_SetVtxDesc((_GXAttr)0xB, (_GXAttrType)1);
        WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)0);
        fn_8020A740(0, 7, 0);
        WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)1, (_GXBlendFactor)0, (_GXLogicOp)5);
        unsigned long n = lbl_8054D264;
        float sx = (float)s->w10 / (float)n;
        float sy = (float)s->h14 / (float)n;
        GXBegin(0x80, 3, (4 * n * n) & 0xFFFF);
        float x = lbl_8054F060;
        for (unsigned long i = n; i != 0; i--) {
            float y = lbl_8054F060;
            for (unsigned long k = lbl_8054D264; k != 0; k--) {
                fn_8028D1D0(s, x, y, a, b, c);
                fn_8028D1D0(s, x + sx, y, a, b, c);
                fn_8028D1D0(s, x + sx, y + sy, a, b, c);
                fn_8028D1D0(s, x, y + sy, a, b, c);
                y += sy;
            }
            x += sx;
        }
    }
}

void AFX_S_OldMovie::FB_FreeAll() {
    for (unsigned long i = 0; i < n18; i++) {
        fn_8028797C(buf, s1c[i]);
    }
}

void AFX_PrepareBlending(_GXColorSrc arg0, unsigned long arg1, unsigned long arg2, _GXTevMode arg3,
                         _GXBlendFactor arg4, _GXBlendFactor arg5) {
    GXSetProjection(lbl_8054E178 + 0x1AD24, 1);
    GXLoadPosMtxImm(lbl_8054E178 + 0x1AD64, 0);
    WGL_SetNumChans(1);
    if (arg1 != 0) {
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        char* rs = lbl_8054E1C8;
        *(unsigned char*)(rs + 0xA9) = 1;
        fn_8033C280(1, rs);
    } else {
        char* rs = lbl_8054E1C8;
        *(unsigned char*)(rs + 0xA9) = 0;
        fn_8033C280(0, rs);
    }
    fn_8021814C(1);
    WGL_SetNumIndStages(0);
    if (arg1 != 0) {
        fn_8033FCC0(0, 0, 0, 4);
    } else {
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
    }
    GXSetTevOp(0, arg3);
    WGL_SetBlendMode((_GXBlendMode)1, arg4, arg5, (_GXLogicOp)5);
    memset(lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((_GXAttr)9, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xA, (_GXAttrType)0);
    WGL_SetVtxDesc((_GXAttr)0xB, (_GXAttrType)(arg0 - 1 == 0));
    WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)(arg1 != 0));
    fn_8033E060(4, 0, arg0, arg0, 0, 0, 2);
    if (arg2 != 0) {
        fn_8020A740(1, 6, 0);
    } else {
        fn_8020A740(0, 7, 0);
    }
}

void AFX_PrepareBlending_Lite(_GXColorSrc arg0, unsigned long arg1) {
    GXSetProjection(lbl_8054E178 + 0x1AD24, 1);
    GXLoadPosMtxImm(lbl_8054E178 + 0x1AD64, 0);
    WGL_SetNumChans(1);
    if (arg1 != 0) {
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        char* rs = lbl_8054E1C8;
        *(unsigned char*)(rs + 0xA9) = 1;
        fn_8033C280(1, rs);
    } else {
        char* rs = lbl_8054E1C8;
        *(unsigned char*)(rs + 0xA9) = 0;
        fn_8033C280(0, rs);
    }
    fn_8021814C(1);
    WGL_SetNumIndStages(0);
    if (arg1 != 0) {
        fn_8033FCC0(0, 0, 0, 4);
    } else {
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
    }
    memset(lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((_GXAttr)9, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xA, (_GXAttrType)0);
    WGL_SetVtxDesc((_GXAttr)0xB, (_GXAttrType)(arg0 - 1 == 0));
    WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)(arg1 != 0));
    fn_8033E060(4, 0, arg0, arg0, 0, 0, 2);
}

void AFX_PrepareBlending_Minimal(_GXColorSrc arg0, unsigned long arg1) {
    GXSetProjection(lbl_8054E178 + 0x1AD24, 1);
    GXLoadPosMtxImm(lbl_8054E178 + 0x1AD64, 0);
    WGL_SetNumChans(1);
    memset(lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((_GXAttr)9, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xA, (_GXAttrType)0);
    WGL_SetVtxDesc((_GXAttr)0xB, (_GXAttrType)(arg0 - 1 == 0));
    WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)(arg1 != 0));
    fn_8033E060(4, 0, arg0, arg0, 0, 0, 2);
}

// NONMATCHING: 94.8% vertex math register allocation (f-register order)
void AFX_DrawQuad_Screen(float x, float y, _GXColor c, float d, float e, float a5, float a6) {
    _GXColor cc = c;
    fn_8033DF50(4, (unsigned long*)&cc);
    float X = lbl_8054F07C * (x * d);
    float Y = lbl_8054F07C * (y * e);
    GXBegin(0x80, 3, 4);
    float xm = X - x, xp = X + x, ym = Y - y, yp = Y + y;
    float px0 = a5 * xm, py0 = a6 * ym;
    float px1 = a5 * xp, py1 = a6 * yp;
    *(volatile float*)0xCC008000 = px0;
    *(volatile float*)0xCC008000 = py0;
    *(volatile float*)0xCC008000 = lbl_8054F1C8;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = px1;
    *(volatile float*)0xCC008000 = py0;
    *(volatile float*)0xCC008000 = lbl_8054F1C8;
    *(volatile float*)0xCC008000 = x;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = px1;
    *(volatile float*)0xCC008000 = py1;
    *(volatile float*)0xCC008000 = lbl_8054F1C8;
    *(volatile float*)0xCC008000 = x;
    *(volatile float*)0xCC008000 = y;
    *(volatile float*)0xCC008000 = px0;
    *(volatile float*)0xCC008000 = py1;
    *(volatile float*)0xCC008000 = lbl_8054F1C8;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = y;
}

// NONMATCHING: 96.8% vertex math register allocation
void AFX_DrawQuad_Screen_Z(float z, float x, float y, _GXColor c, float d, float e, float a5, float a6) {
    _GXColor cc = c;
    fn_8033DF50(4, (unsigned long*)&cc);
    float X = lbl_8054F07C * (x * d);
    float Y = lbl_8054F07C * (y * e);
    GXBegin(0x80, 3, 4);
    float xm = X - x, xp = X + x, ym = Y - y, yp = Y + y;
    float px0 = a5 * xm, py0 = a6 * ym;
    float px1 = a5 * xp, py1 = a6 * yp;
    *(volatile float*)0xCC008000 = px0;
    *(volatile float*)0xCC008000 = py0;
    *(volatile float*)0xCC008000 = z;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = px1;
    *(volatile float*)0xCC008000 = py0;
    *(volatile float*)0xCC008000 = z;
    *(volatile float*)0xCC008000 = x;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = px1;
    *(volatile float*)0xCC008000 = py1;
    *(volatile float*)0xCC008000 = z;
    *(volatile float*)0xCC008000 = x;
    *(volatile float*)0xCC008000 = y;
    *(volatile float*)0xCC008000 = px0;
    *(volatile float*)0xCC008000 = py1;
    *(volatile float*)0xCC008000 = z;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = y;
}

void AFX_DrawQuad_VP_Z(float x, float y, float z, float w, float h, _GXColor c, float sw, float sh) {
    float ox = w * sw;
    float oy = h * sh;
    _GXColor cc = c;
    fn_8033DF50(4, (unsigned long*)&cc);
    GXBegin(0x80, 3, 4);
    *(volatile float*)0xCC008000 = x;
    *(volatile float*)0xCC008000 = y;
    *(volatile float*)0xCC008000 = z;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = x + ox;
    *(volatile float*)0xCC008000 = y;
    *(volatile float*)0xCC008000 = z;
    *(volatile float*)0xCC008000 = w;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = x + ox;
    *(volatile float*)0xCC008000 = y + oy;
    *(volatile float*)0xCC008000 = z;
    *(volatile float*)0xCC008000 = w;
    *(volatile float*)0xCC008000 = h;
    *(volatile float*)0xCC008000 = x;
    *(volatile float*)0xCC008000 = y + oy;
    *(volatile float*)0xCC008000 = z;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = h;
}

// NONMATCHING: 99.6% register allocation of the vertex math
void AFX_DrawQuad_Screen_Z_NoTex(float z, float x, float y, _GXColor c, float d, float e) {
    _GXColor cc = c;
    fn_8033DF50(4, (unsigned long*)&cc);
    float X = lbl_8054F07C * (x * d);
    float Y = lbl_8054F07C * (y * e);
    GXBegin(0x80, 3, 4);
    float xm = X - x, xp = X + x, ym = Y - y, yp = Y + y;
    *(volatile float*)0xCC008000 = xm;
    *(volatile float*)0xCC008000 = ym;
    *(volatile float*)0xCC008000 = z;
    *(volatile float*)0xCC008000 = xp;
    *(volatile float*)0xCC008000 = ym;
    *(volatile float*)0xCC008000 = z;
    *(volatile float*)0xCC008000 = xp;
    *(volatile float*)0xCC008000 = yp;
    *(volatile float*)0xCC008000 = z;
    *(volatile float*)0xCC008000 = xm;
    *(volatile float*)0xCC008000 = yp;
    *(volatile float*)0xCC008000 = z;
}

// NONMATCHING: 92.5% blur loop: trim/extra setup and register allocation of the step values
void AFX_BigBlur(float f, unsigned long idx, unsigned long) {
    unsigned long cur = idx;
    unsigned long first = 1;
    if (!(f <= lbl_8054F060)) {
        unsigned long tmp = fn_80287638(RB(), 1, (unsigned short)*(unsigned long*)(lbl_8054E178 + 0x5C0), (unsigned short)*(unsigned long*)(lbl_8054E178 + 0x5C4), (_GXTexFmt)6);
        if (tmp != 0xFFFFFFFF) {
            GXSetProjection(lbl_8054E178 + 0x1AD24, 1);
            GXLoadPosMtxImm(lbl_8054E178 + 0x1AD64, 0);
            WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)4, (_GXBlendFactor)5, (_GXLogicOp)5);
            fn_8020AD6C(0);
            WGL_SetColorUpdate(1);
            memset(lbl_8054E1C8 + 0x34, 0, 0x50);
            GXClearVtxDesc();
            WGL_SetVtxDesc((_GXAttr)9, (_GXAttrType)1);
            WGL_SetVtxDesc((_GXAttr)0xA, (_GXAttrType)0);
            WGL_SetVtxDesc((_GXAttr)0xB, (_GXAttrType)0);
            WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)1);
            fn_8033E060(4, 0, 0, 0, 0, 0, 2);
            fn_8020A740(0, 7, 0);
            fn_8021814C(4);
            *(unsigned char*)(lbl_8054E1C8 + 0xA9) = 4;
            fn_8033C280(4, lbl_8054E1C8);
            WGL_SetNumIndStages(0);
            WGL_SetNumChans(0);
            GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
            GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7D);
            GXSetTexCoordGen2(2, 1, 4, 0x24, 0, 0x7D);
            GXSetTexCoordGen2(3, 1, 4, 0x27, 0, 0x7D);
            fn_8033FCC0(0, 0, 0, 0xFF);
            fn_8033FCC0(1, 1, 0, 0xFF);
            fn_8033FCC0(2, 2, 0, 0xFF);
            fn_8033FCC0(3, 3, 0, 0xFF);
            GXSetTevKColorSel(1, 4);
            GXSetTevKColorSel(2, 5);
            GXSetTevKColorSel(3, 6);
            GXSetTevKAlphaSel(0, 0);
            GXSetTevKAlphaSel(1, 0);
            GXSetTevKAlphaSel(2, 0);
            GXSetTevKAlphaSel(3, 0);
            fn_8033F820(0, 0xF, 8, 0xC, 0xF);
            fn_8033F8A0(0, 0, 0, 0, 1, 0);
            fn_8033F860(0, 7, 7, 7, 6);
            fn_8033F900(0, 0, 0, 0, 1, 0);
            fn_8033F820(1, 0, 8, 0xE, 0xF);
            fn_8033F8A0(1, 0, 0, 0, 1, 0);
            fn_8033F860(1, 7, 7, 7, 6);
            fn_8033F900(1, 0, 0, 0, 1, 0);
            fn_8033F820(2, 0, 8, 0xE, 0xF);
            fn_8033F8A0(2, 0, 0, 0, 1, 0);
            fn_8033F860(2, 7, 7, 7, 6);
            fn_8033F900(2, 0, 0, 0, 1, 0);
            fn_8033F820(3, 0, 8, 0xE, 0xF);
            fn_8033F8A0(3, 0, 0, 0, 1, 0);
            fn_8033F860(3, 7, 7, 7, 6);
            fn_8033F900(3, 0, 0, 0, 1, 0);
            float step = f * lbl_8054F07C;
            if (step > lbl_80550054) {
                step = lbl_80550054;
            }
            float mul = lbl_8054F0DC;
            float lim = lbl_8054FDF0;
            for (;;) {
                if (!(step > lim)) {
                    break;
                }
                if (cur == 0xFFFFFFFF) {
                    RB()->FB_CopyEFB(tmp, 2, first == 0, (_GXTexFmt)6, 0, 1);
                }
                float m1[12], m2[12], m3[12], m4[12];
                PSMTXTrans(m1, step, lbl_8054F060, lbl_8054F060);
                PSMTXTrans(m2, lbl_8054F060, -step, lbl_8054F060);
                PSMTXTrans(m3, -step, lbl_8054F060, lbl_8054F060);
                PSMTXTrans(m4, lbl_8054F060, step, lbl_8054F060);
                GXLoadTexMtxImm(m1, 0x1E, 1);
                GXLoadTexMtxImm(m2, 0x21, 1);
                GXLoadTexMtxImm(m3, 0x24, 1);
                GXLoadTexMtxImm(m4, 0x27, 1);
                unsigned long sel = tmp;
                if (cur != 0xFFFFFFFF) {
                    sel = cur;
                }
                GXLoadTexObj((char*)RB() + sel * 0x28 + 0x10, 0);
                step *= mul;
                if (!(step == lim)) {
                    if (cur != 0xFFFFFFFF) {
                        _GXColor c = lbl_80550070;
                        AFX_DrawQuad_Screen(lbl_8054F078, lbl_8054F078, c, lbl_8054F060, lbl_8054F060, lbl_8054F078, lbl_8054F078);
                    } else {
                        _GXColor c = lbl_80550070;
                        AFX_DrawQuad_Screen(lbl_8054F078, lbl_8054F078, c, lbl_8054F1C8, lbl_8054F1C8, mul, mul);
                    }
                    first = 0;
                    cur = 0xFFFFFFFF;
                    continue;
                }
                break;
            }
            fn_8021814C(1);
            *(unsigned char*)(lbl_8054E1C8 + 0xA9) = 1;
            fn_8033C280(1, lbl_8054E1C8);
            GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
            _GXColor c2 = lbl_80550070;
            AFX_DrawQuad_Screen(lbl_8054F078, lbl_8054F078, c2, lbl_8054F060, lbl_8054F060, lbl_8054F078, lbl_8054F078);
            fn_8028797C(RB(), tmp);
        }
    }
}

bool AFX_Refract_Start(AfxRefracParams* p, bool) {
    p->s0 = fn_80287638(RB(), 0, p->a10, p->a12, (_GXTexFmt)6);
    if (p->s0 == 0xFFFFFFFF) {
        return 0;
    }
    p->s4 = fn_80287638(RB(), 0, p->a10, p->a12, (_GXTexFmt)3);
    if (p->s4 == 0xFFFFFFFF) {
        fn_8028797C(RB(), p->s0);
        p->s0 = 0xFFFFFFFF;
        return 0;
    }
    p->s8 = fn_80287638(RB(), 0, p->a10, p->a12, (_GXTexFmt)1);
    if (p->s8 == 0xFFFFFFFF) {
        fn_8028797C(RB(), p->s0);
        p->s0 = 0xFFFFFFFF;
        fn_8028797C(RB(), p->s4);
        p->s4 = 0xFFFFFFFF;
        return 0;
    }
    return 1;
}

extern "C" void fn_80290438(AfxRefracParams* p) {
    fn_8020A740(0, 7, 0);
    unsigned long tmp = lbl_80550084;
    fn_802182C8(&tmp, 0xFFFFFF);
    RB()->FB_CopyEFB_VP(p->s0, p->a0c, p->a0e, p->a10, p->a12, 0, 0, (_GXTexFmt)6, 1, 1, 0);
    fn_8020A740(1, 3, 0);
}

extern "C" void fn_802904E0(AfxRefracParams* p) {
    fn_8020A740(0, 7, 0);
    unsigned long tmp = 0;
    fn_802182C8(&tmp, 0xFFFFFF);
    GXSetCopyFilter(0, 0, 0, 0);
    GXSetTexCopyDst(p->a10, p->a12, 0x2B, 0);
    GXSetTexCopySrc(p->a0c, p->a0e, p->a10, p->a12);
    GXCopyTex(*(void**)((char*)RB() + p->s4 * 0x28 + 0x34), 0);
    GXSetTexCopyDst(p->a10, p->a12, 0x2A, 0);
    GXCopyTex(*(void**)((char*)RB() + p->s8 * 0x28 + 0x34), 0);
    GXPixModeSync();
    GXSetCopyFilter(*(unsigned char*)(lbl_8054E178 + 0x1AE59), lbl_8054E178 + 0x1AE5A, 1, lbl_8054E178 + 0x1AE72);
    fn_8033C330();
}

void AFX_Refract_End(AfxRefracParams* p) {
    fn_8028797C(RB(), p->s0);
    p->s0 = 0xFFFFFFFF;
    fn_8028797C(RB(), p->s4);
    p->s4 = 0xFFFFFFFF;
    fn_8028797C(RB(), p->s8);
    p->s8 = 0xFFFFFFFF;
}

// NONMATCHING: 69.7% u32 to float conversions use a separate constant pool entry; extra 16 bytes
extern "C" void fn_80290D20(AFX_VP_* self, unsigned short a1, unsigned short a2, unsigned short a3, unsigned short a4) {
    if (a1 >= self->w10 || a2 >= self->h14 || a3 == 0 || a4 == 0) {
        self->x30 = 0;
        return;
    }
    self->x30 = 1;
    unsigned short x0 = (a1 + 1) & 0xFFFE;
    unsigned short y0 = (a2 + 1) & 0xFFFE;
    unsigned short wd = a3 - (a3 & 0x1F) + 0x20;
    unsigned short ht = a4 - (a4 & 0x1F) + 0x20;
    self->q18 = x0;
    self->q1a = y0;
    self->q1c = wd;
    self->q1e = ht;
    if ((unsigned long)(x0 + wd) > self->w10) {
        self->q1c = (unsigned short)(self->w10 - x0);
    }
    if ((unsigned long)(self->q1a + self->q1e) > self->h14) {
        self->q1e = (unsigned short)(self->h14 - self->q1a);
    }
    if (self->q1c == 0 || self->q1e == 0) {
        self->x30 = 0;
        return;
    }
    self->f28 = lbl_8054F07C * (float)self->q1c / (float)self->w10;
    self->f2c = lbl_8054F07C * (float)self->q1e / (float)self->h14;
    self->f20 = lbl_8054F07C * ((float)self->q18 / (float)self->w10 - lbl_8054F0DC);
    self->f24 = lbl_8054F07C * ((float)self->q1a / (float)self->h14 - lbl_8054F0DC);
}

// NONMATCHING: 99.0% register choice for the lock store (li/add registers swapped)
void AFX_S_External::u32_LockBuffer(unsigned long a, unsigned short b, unsigned short c, _GXTexFmt fmt) {
    unsigned long i = fn_80287638(buffers, a, b, c, fmt);
    if (i != 0xFFFFFFFF) {
        slot[i] = 1;
    }
}
