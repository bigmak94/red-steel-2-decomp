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
extern "C" void fn_8021814C(unsigned char);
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

// ---- AFX_S_OldMovie (slot list count at 0x18, slots at 0x1c, effect parameters 0x2c..0x5c) ----
class AFX_S_OldMovie : public AFX_S_Base {
public:
    void FB_FreeAll();
    unsigned long n18;                      // 0x18 slot count
    unsigned long s1c[4];                   // 0x1c slot indices
    float vigPow;                           // 0x2c vignette shape (fn_8028D2CC 3rd argument)
    float blur;                             // 0x30 blur amount (> 0: AFX_BigBlur pass)
    float fade;                             // 0x34 fade (alpha of K color 1)
    float vig;                              // 0x38 vignette amount (> 0: vignette pass)
    float col1[3];                          // 0x3c tint 1 (x0.1 into K color 2)
    float scale[3];                         // 0x48 per-channel scale (1.0 = unchanged)
    float col2[3];                          // 0x54 tint 2 (x0.1 into K color 3, only with vignette)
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

// WGL_HW_States: shadow copy of the GX state (0x1FC bytes), lbl_8054E1C8 (same layout as render_80292FCC.cpp).
struct HWS_A9 { unsigned long v[9]; };
struct HWS_A20 { long v[20]; };
struct HWS_A16 { long v[16]; };
struct HWS_A26 { unsigned long v[26]; };
struct HWS_S13 { unsigned short v[13]; };
struct WGL_HW_States {
    unsigned long m00;              // force flag
    unsigned char m04;
    long m08;
    unsigned char m0c;
    HWS_A9 a10;
    HWS_A20 a34;                    // vertex descriptors
    long m84;
    unsigned char m88;
    long m8c;
    long m90;
    unsigned char m94;
    unsigned char m95;
    long m98, m9c, ma0, ma4;        // blend mode
    unsigned char ma8, ma9, maa, mab;
    long mac;
    HWS_A16 ab0;
    HWS_A16 af0;
    unsigned char m130;             // color update
    unsigned char m131;             // alpha update
    HWS_A26 a134;
    HWS_S13 a19c;
    unsigned long m1b8, m1bc, m1c0;
    unsigned char m1c4;
    long m1c8;
    unsigned char m1cc, m1cd;
    unsigned long m1d0;
    unsigned long m1d4;             // fog color
    float m1d8, m1dc, m1e0, m1e4;
    long m1e8, m1ec;
    unsigned long m1f0, m1f4, m1f8;
    void Apply(unsigned long flags);
};
// Field-by-field copy of the render-state block (as in render_80292FCC.cpp).
#define HWS_COPY(d, src) do {     (d)->m00 = (src)->m00; (d)->m04 = (src)->m04; (d)->m08 = (src)->m08; (d)->m0c = (src)->m0c;     (d)->a10 = (src)->a10; (d)->a34 = (src)->a34;     (d)->m84 = (src)->m84; (d)->m88 = (src)->m88; (d)->m8c = (src)->m8c; (d)->m90 = (src)->m90;     (d)->m94 = (src)->m94; (d)->m95 = (src)->m95;     (d)->m98 = (src)->m98; (d)->m9c = (src)->m9c; (d)->ma0 = (src)->ma0; (d)->ma4 = (src)->ma4;     (d)->ma8 = (src)->ma8; (d)->ma9 = (src)->ma9; (d)->maa = (src)->maa; (d)->mab = (src)->mab;     (d)->mac = (src)->mac; (d)->ab0 = (src)->ab0; (d)->af0 = (src)->af0;     (d)->m130 = (src)->m130; (d)->m131 = (src)->m131; (d)->a134 = (src)->a134; (d)->a19c = (src)->a19c;     (d)->m1b8 = (src)->m1b8; (d)->m1bc = (src)->m1bc; (d)->m1c0 = (src)->m1c0; (d)->m1c4 = (src)->m1c4;     (d)->m1c8 = (src)->m1c8; (d)->m1cc = (src)->m1cc; (d)->m1cd = (src)->m1cd; (d)->m1d0 = (src)->m1d0;     (d)->m1d4 = (src)->m1d4; (d)->m1d8 = (src)->m1d8; (d)->m1dc = (src)->m1dc; (d)->m1e0 = (src)->m1e0;     (d)->m1e4 = (src)->m1e4; (d)->m1e8 = (src)->m1e8; (d)->m1ec = (src)->m1ec; (d)->m1f0 = (src)->m1f0;     (d)->m1f4 = (src)->m1f4; (d)->m1f8 = (src)->m1f8; } while (0)

// ---- AFX_S_CrossFade (8 buffer-slot lock flags at 0x18, fade alpha at 0x38) ----
class AFX_S_CrossFade {
public:
    void Apply();
    void* vt;                               // 0x00
    char p04[4];
    AFX_S_Buffers* buf;                     // 0x08
    char p0c[0xc];
    unsigned long slot[8];                  // 0x18
    float alpha;                            // 0x38
};

extern "C" void fn_80340080(unsigned long* fogColor);
extern "C" void fn_8020A71C(void* dst, unsigned long* src);
extern "C" float fn_8027FF90(void*);
extern "C" float fn_8027FF98(void*);
extern void* lbl_8054E194;
extern float* lbl_8054E218;                 // fog parameters (+4 start, +8 end)
extern _GXColor lbl_8055006C;
void AFX_DrawQuad_Screen(float, float, _GXColor, float, float, float, float);
// Cached render-state setters (inlined; they send GX state only when it changed or m00 forces it).
extern "C" void fn_803403A0(unsigned char);
extern "C" void fn_8033FBF0(long, unsigned char, long, long, unsigned char);
extern "C" void fn_80340410(unsigned char);
extern "C" void fn_8033FE50(long type, float startz, float endz, float nearz, float farz, _GXColor color);   // GXSetFog
extern "C" void memset_generic(void* p, int c, unsigned long n);
extern _GXColor lbl_80550088;
#define HWS_INLINE inline __attribute__((always_inline))
HWS_INLINE void HWS_SetAlphaUpdate(unsigned char v) {
    WGL_HW_States* R = (WGL_HW_States*)lbl_8054E1C8;
    if (R->m131 != v || R->m00 != 0) {
        fn_803403A0(v);
        R->m131 = v;
    }
}
HWS_INLINE void HWS_SetFog(long type, float a, float b, float c, float d) {
    WGL_HW_States* R = (WGL_HW_States*)lbl_8054E1C8;
    unsigned long col = R->m1d4;
    if (R->m1d0 != type || R->m1d8 != a || R->m1dc != b || R->m1e0 != c || R->m1e4 != d || R->m1d4 != col ||
        R->m00 != 0) {
        fn_8033FE50(type, a, b, c, d, *(_GXColor*)&col);
        R->m1d0 = type;
        R->m1d8 = a;
        R->m1dc = b;
        R->m1e0 = c;
        R->m1e4 = d;
        fn_8020A71C(&R->m1d4, &col);
    }
}
HWS_INLINE void HWS_Set84(long a, unsigned char b, long c, long d, unsigned char e) {
    WGL_HW_States* R = (WGL_HW_States*)lbl_8054E1C8;
    if (R->m84 != a || R->m88 != b || R->m8c != c || R->m90 != d || R->m94 != e || R->m00 != 0) {
        fn_8033FBF0(a, b, c, d, e);
        R->m84 = a;
        R->m88 = b;
        R->m8c = c;
        R->m90 = d;
        R->m94 = e;
    }
}
HWS_INLINE void HWS_Set95(unsigned char v) {
    WGL_HW_States* R = (WGL_HW_States*)lbl_8054E1C8;
    if (R->m95 != v || R->m00 != 0) {
        R->m95 = v;
        fn_80340410(v);
    }
}
// K3D_S::RSFogged inlined: linear fog (mode 2) over [p[1], p[2]] from lbl_8054E218, off (0) when far <= near.
inline __attribute__((always_inline)) void K3D_RSFogged(unsigned long on) {
    if (on != 0) {
        float* p = lbl_8054E218;
        long mode = 2;
        float d = p[2] - p[1];
        if (d <= 0.0f) mode = 0;
        float a = fn_8027FF98(lbl_8054E194);
        float b = fn_8027FF90(lbl_8054E194);
        fn_80006778(mode, p[1], p[2], b, a);
    } else {
        fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}
// Cached fog-color setter of the render-state block (sends the color only when it changed or m00 forces it).
inline __attribute__((always_inline)) void WGL_SetFogColorCached(unsigned long fc) {
    WGL_HW_States* fs = (WGL_HW_States*)lbl_8054E1C8;
    if (fs->m1d4 != fc || fs->m00 != 0) {
        unsigned long t = fc;
        fn_80340080(&t);
        fn_8020A71C(&fs->m1d4, &fc);
    }
}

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

#define GX_WG_F32 (*(volatile float*)0xCC008000)
#define GX_WG_U8 (*(volatile unsigned char*)0xCC008000)
inline __attribute__((always_inline)) void GXPosition3f32(float x, float y, float z) {
    GX_WG_F32 = x;
    GX_WG_F32 = y;
    GX_WG_F32 = z;
}
inline __attribute__((always_inline)) void GXColor4u8(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    GX_WG_U8 = r;
    GX_WG_U8 = g;
    GX_WG_U8 = b;
    GX_WG_U8 = a;
}

// NONMATCHING: 99.1% f-register choice of the aspect-scaled y term
extern "C" void fn_8028D1D0(AFX_VP_* s, float a, float b, float c, float d, float e) {
    float u = a / (float)s->w10;
    float v = b / (float)s->h14;
    float x = 2.0f * u - 1.0f;
    float y = 2.0f * v - 1.0f;
    float t = y * (e * ((float)s->h14 / (float)s->w10));
    float var = d + -((c * (x * x + t * t)) - 1.0f);
    if (var < 0.0f) {
        var = 0.0f;
    } else if (var > 1.0f) {
        var = 1.0f;
    }
    unsigned char col = (unsigned char)(0xFF - (int)(255.0f * var));
    GXPosition3f32(2.0f * u - 1.0f, 2.0f * v - 1.0f, -0.5f);
    GXColor4u8(col, col, col, col);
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

// Old-movie effect (R4: AFX_S_OldMovie::Apply): locks a screen copy (+ a blur copy when blur > 0, + a vignette
// copy when vig > 0; on failure every slot is released), renders the blur/vignette sources, then builds a TEV chain:
// texture, blur mix, per-channel scale (K color 0, swap tables for red), fade (K color 1 alpha), vignette,
// two tints (K colors 2/3) and draws the screen copy back through it.
extern "C" void fn_80231C6C(unsigned long stage, unsigned long ras, unsigned long tex);   // GXSetTevSwapMode
extern "C" void GXSetTevSwapModeTable(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
void AFX_DrawQuad_Screen_Z(float, float, float, _GXColor, float, float, float, float);
void AFX_BigBlur(float f, unsigned long idx, unsigned long);
// NONMATCHING: 98.6% register allocation: the target keeps the zero used for k/scaled/clr in r24 (later the
// stage counter) and numbers the flag registers differently; logic and stack layout verified
extern "C" void fn_8028D538(AFX_S_OldMovie* self) {
    _GXColor k = {0, 0, 0, 0};
    _GXColor k0;
    long scaled = 0;
    unsigned long sw0 = 0xFFFFFFFF;
    unsigned long sw1 = 0xFFFFFFFF;
    if (1.0f != self->scale[0] || 1.0f != self->scale[1] || 1.0f != self->scale[2]) {
        scaled = 1;
    }
    long blur = self->blur > 0.0f;
    unsigned long tex[5] = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF};
    long vig = self->vig > 0.0f;
    long tint2 = 0;
    if (vig && (self->col2[0] > 0.0f || self->col2[1] > 0.0f || self->col2[2] > 0.0f)) {
        tint2 = 1;
    }
    long fade = self->fade > 0.0f;
    long tint1 = 0;
    if (self->col1[0] > 0.0f || self->col1[1] > 0.0f || self->col1[2] > 0.0f) {
        tint1 = 1;
    }
    long copy = 1;
    long any = 0;
    if (blur || fade || tint1 || scaled) {
        any = 1;
    }
    if (!any) {
        copy = 0;
    }
    long draw = 0;
    if (copy || vig || tint2) {
        draw = 1;
    }
    self->n18 = 0;
    unsigned long r = fn_80287638(self->buf, 0, (unsigned short)*(unsigned long*)(lbl_8054E178 + 0x5C0),
                                  (unsigned short)*(unsigned long*)(lbl_8054E178 + 0x5C4), (_GXTexFmt)6);
    self->s1c[0] = r;
    if (r == 0xFFFFFFFF) {
        return;
    }
    self->n18++;
    if (blur) {
        r = fn_80287638(self->buf, 1, (unsigned short)*(unsigned long*)(lbl_8054E178 + 0x5C0),
                        (unsigned short)*(unsigned long*)(lbl_8054E178 + 0x5C4), (_GXTexFmt)6);
        self->s1c[self->n18] = r;
        if (r == 0xFFFFFFFF) {
            for (unsigned long i = 0; i < self->n18; i++) {
                fn_8028797C(self->buf, self->s1c[i]);
            }
            self->n18 = 0;
            return;
        }
        tex[1] = self->s1c[self->n18++];
    }
    if (vig) {
        r = fn_80287638(self->buf, 1, (unsigned short)self->x10, (unsigned short)self->x14, (_GXTexFmt)1);
        self->s1c[self->n18] = r;
        if (r == 0xFFFFFFFF) {
            for (unsigned long i = 0; i < self->n18; i++) {
                fn_8028797C(self->buf, self->s1c[i]);
            }
            self->n18 = 0;
            return;
        }
        tex[2] = self->s1c[self->n18++];
    }
    GXSetCopyFilter(0, lbl_8054E178 + 0x1AE5A, 0, lbl_8054E178 + 0x1AE72);
    unsigned long clr = 0;
    fn_802182C8(&clr, 0xFFFFFF);
    AFX_PrepareBlending_Minimal((_GXColorSrc)0, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    WGL_SetNumIndStages(0);
    fn_8020A740(0, 7, 0);
    if (draw) {
        self->buf->FB_CopyEFB(self->s1c[0], 0, 0, (_GXTexFmt)6, 0, 0);
    }
    if (blur) {
        AFX_BigBlur(self->blur, 0xFFFFFFFF, self->w0c);
        self->buf->FB_CopyEFB(tex[1], 2, 0, (_GXTexFmt)6, 1, 0);
    }
    if (vig) {
        fn_8028D2CC((AFX_VP_*)self, 1.0f, self->vig, self->vigPow);
        self->buf->FB_CopyEFB(tex[2], 2, 0, (_GXTexFmt)0x28, 0, 0);
    }
    WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xB, (_GXAttrType)0);
    WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)1, (_GXBlendFactor)0, (_GXLogicOp)5);
    char* rs = lbl_8054E1C8;
    *(unsigned char*)(rs + 0xA9) = 2;
    fn_8033C280(2, rs);
    GXSetTexCoordGen2(1, 1, 4, 0x3C, 0, 0x7D);
    fn_8033FCC0(0, 0, 0, 0xFF);
    fn_8033F820(0, 0xF, 0xF, 0xF, 8);
    fn_8033F8A0(0, 0, 0, 0, 1, 2);
    fn_8033F860(0, 7, 7, 7, 7);
    fn_8033F900(0, 0, 0, 0, 1, 0);
    long stage = 1;
    if (blur) {
        fn_8033FCC0(1, 1, 2, 0xFF);
        fn_8033F820(1, 0xF, 0xF, 0xF, 8);
        fn_8033F8A0(1, 0, 0, 0, 1, 3);
        fn_8033F860(1, 7, 7, 7, 7);
        fn_8033F900(1, 0, 0, 0, 1, 0);
        stage = 2;
    }
    long in = 4;
    if (scaled) {
        *(unsigned long*)&k0 = 0;
        if (1.0f != self->scale[0]) {
            GXSetTevSwapModeTable(1, 0, 0, 0, 3);
            float d = self->scale[0] - 1.0f;
            if (d < 0.0f) {
                k0.r = (unsigned char)(255.0f * (1.0f + d));
                fn_8033FCC0(stage, 0, 0, 0xFF);
                fn_80231C6C(stage, 0, 1);
                sw0 = stage;
                GXSetTevKColorSel(stage, 0x10);
                fn_8033F820(stage, 8, 4, 0xE, 0xF);
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F860(stage, 7, 7, 7, 7);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                stage++;
            } else {
                k0.r = (unsigned char)(255.0f * d);
                fn_8033FCC0(stage, 0, 0, 0xFF);
                fn_80231C6C(stage, 0, 1);
                sw0 = stage;
                fn_8033F820(stage, 8, 0xC, 0xF, 4);
                fn_8033F8A0(stage, 1, 0, 0, 1, 0);
                fn_8033F860(stage, 7, 7, 7, 7);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                fn_8033FCC0(stage + 1, 0, 0, 0xFF);
                fn_80231C6C(stage + 1, 0, 1);
                sw1 = stage + 1;
                GXSetTevKColorSel(sw1, 0x10);
                fn_8033F820(sw1, 0xF, 0, 0xE, 4);
                fn_8033F8A0(sw1, 0, 0, 0, 1, 0);
                fn_8033F860(sw1, 7, 7, 7, 7);
                fn_8033F900(sw1, 0, 0, 0, 1, 0);
                stage += 2;
            }
            in = 0;
        }
        if (1.0f != self->scale[1]) {
            fn_8033FCC0(stage, 0xFF, 0xFF, 0xFF);
            float d = self->scale[1] - 1.0f;
            if (d > 0.0f) {
                k0.g = (unsigned char)(255.0f * d);
                GXSetTevKColorSel(stage, 0x14);
                fn_8033F820(stage, 0xF, in, 0xE, in);
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F860(stage, 7, 7, 7, 7);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
            } else {
                k0.g = (unsigned char)(255.0f * -d);
                GXSetTevKColorSel(stage, 0x14);
                fn_8033F820(stage, in, 0xD, 0xE, 0xF);
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F860(stage, 7, 7, 7, 7);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
            }
            stage++;
            in = 0;
        }
        if (1.0f != self->scale[2]) {
            float d = self->scale[2] - 1.0f;
            if (d > 0.0f) {
                k0.b = (unsigned char)(255.0f * d);
                fn_8033FCC0(stage, 0xFF, 0xFF, 0xFF);
                GXSetTevKColorSel(stage, 0x18);
                fn_8033F820(stage, 0xF, 0xC, 0xE, in);
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F860(stage, 7, 7, 7, 7);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                stage++;
            } else {
                k0.b = (unsigned char)(255.0f * -d);
                fn_8033FCC0(stage, 0xFF, 0xFF, 0xFF);
                GXSetTevKColorSel(stage, 0x18);
                fn_8033F820(stage, 0xF, 0xC, 0xE, in);
                fn_8033F8A0(stage, 1, 0, 0, 1, 0);
                fn_8033F860(stage, 7, 7, 7, 7);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                stage++;
            }
            in = 0;
        }
        _GXColor c0 = k0;
        GXSetTevKColor(0, &c0);
        if (vig) {
            fn_8033FCC0(stage, 1, 3, 0xFF);
            fn_8033F820(stage, 0, 4, 8, 0xF);
            fn_8033F8A0(stage, 0, 0, 0, 1, 0);
            fn_8033F860(stage, 7, 7, 7, 7);
            fn_8033F900(stage, 0, 0, 0, 1, 0);
            stage++;
        }
    }
    if (fade) {
        k.a = (unsigned char)(255.0f * self->fade);
        _GXColor c1 = k;
        GXSetTevKColor(1, &c1);
        GXSetTevKColorSel(stage, 0x1D);
        fn_8033FCC0(stage, 0xFF, 0xFF, 0xFF);
        long hb = 0;
        if (blur) {
            hb = 1;
        }
        fn_8033F820(stage, 0xF, 0xE, hb ? 6 : 4, in);
        fn_8033F8A0(stage, 0, 0, 0, 1, 0);
        fn_8033F860(stage, 7, 7, 7, 7);
        fn_8033F900(stage, 0, 0, 0, 1, 0);
        in = 0;
        stage++;
    }
    if (blur && vig) {
        fn_8033FCC0(stage, 1, 3, 0xFF);
        fn_8033F820(stage, in, 6, 8, 0xF);
        fn_8033F8A0(stage, 0, 0, 0, 1, 0);
        fn_8033F860(stage, 7, 7, 7, 7);
        fn_8033F900(stage, 0, 0, 0, 1, 0);
        in = 0;
        stage++;
    }
    if (vig) {
        fn_8033FCC0(stage, 1, 3, 0xFF);
        fn_8033F820(stage, 0xF, 0xC, 8, in);
        fn_8033F8A0(stage, 1, 0, 0, 1, 0);
        fn_8033F860(stage, 7, 7, 7, 7);
        fn_8033F900(stage, 0, 0, 0, 1, 0);
        in = 0;
        stage++;
    }
    if (tint1) {
        k.a = 0x19;
        k.r = (unsigned char)(255.0f * (0.1f * self->col1[0]));
        k.g = (unsigned char)(255.0f * (0.1f * self->col1[1]));
        k.b = (unsigned char)(255.0f * (0.1f * self->col1[2]));
        _GXColor c2 = k;
        GXSetTevKColor(2, &c2);
        GXSetTevKColorSel(stage, 0xE);
        fn_8033FCC0(stage, 1, vig ? 3 : 0xFF, 0xFF);
        fn_8033F820(stage, 0xE, 0xF, vig ? 8 : 0xF, in);
        fn_8033F8A0(stage, 0, 0, 0, 1, 0);
        fn_8033F860(stage, 7, 7, 7, 7);
        fn_8033F900(stage, 0, 0, 0, 1, 0);
        in = 0;
        stage++;
    }
    if (tint2) {
        k.a = 0x19;
        k.r = (unsigned char)(255.0f * (0.1f * self->col2[0]));
        k.g = (unsigned char)(255.0f * (0.1f * self->col2[1]));
        k.b = (unsigned char)(255.0f * (0.1f * self->col2[2]));
        _GXColor c3 = k;
        GXSetTevKColor(3, &c3);
        GXSetTevKColorSel(stage, 0xF);
        fn_8033FCC0(stage, 1, 3, 0xFF);
        fn_8033F820(stage, 0xF, 0xE, 8, in);
        fn_8033F8A0(stage, 0, 0, 0, 1, 0);
        fn_8033F860(stage, 7, 7, 7, 7);
        fn_8033F900(stage, 0, 0, 0, 1, 0);
        stage++;
    }
    fn_8021814C((unsigned char)stage);
    GXLoadTexObj((char*)self->buf + self->s1c[0] * 0x28 + 0x10, 0);
    if (blur) {
        GXLoadTexObj((char*)self->buf + tex[1] * 0x28 + 0x10, 2);
    }
    if (vig) {
        GXLoadTexObj((char*)self->buf + tex[2] * 0x28 + 0x10, 3);
    }
    if (draw) {
        _GXColor black = {0, 0, 0, 0};
        AFX_DrawQuad_Screen_Z(-0.5f, 1.0f, 1.0f, black, 0.0f, 0.0f, 1.0f, 1.0f);
    }
    GXSetCopyFilter(*(unsigned char*)(lbl_8054E178 + 0x1AE59), lbl_8054E178 + 0x1AE5A, 1, lbl_8054E178 + 0x1AE72);
    if (sw0 != 0xFFFFFFFF) {
        fn_80231C6C(sw0, 0, 0);
    }
    if (sw1 != 0xFFFFFFFF) {
        fn_80231C6C(sw1, 0, 0);
    }
    self->vf6();
}

void AFX_S_OldMovie::FB_FreeAll() {
    for (unsigned long i = 0; i < n18; i++) {
        fn_8028797C(buf, s1c[i]);
    }
}

// Cross-fade: draws the first locked buffer slot over the screen with alpha 255 * fade, inside a saved/restored
// render-state block, then restores the fog color and the fog range (K3D_S::RSFogged inlined).
void AFX_S_CrossFade::Apply() {
    _GXColor col = lbl_8055006C;
    unsigned long idx;
    unsigned long i;
    for (i = 0; i < 8; i++) {
        if (slot[i] != 0) {
            idx = i;
            break;
        }
    }
    if (i == 8) {
        return;
    }
    WGL_HW_States saved;
    WGL_HW_States* cur = (WGL_HW_States*)lbl_8054E1C8;
    HWS_COPY(&saved, cur);
    fn_8020AD6C(0);
    WGL_SetColorUpdate(1);
    WGL_SetAlphaUpdate(0);
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_8020B190(7, 0, 1, 0, 0);
    fn_8020B248(0);
    AFX_PrepareBlending((_GXColorSrc)0, 1, 0, (_GXTevMode)0, (_GXBlendFactor)4, (_GXBlendFactor)5);
    col.a = (unsigned char)(255.0f * alpha);
    GXLoadTexObj((char*)buf + idx * 0x28 + 0x10, 0);
    AFX_DrawQuad_Screen(1.0f, 1.0f, col, 0.0f, 0.0f, 1.0f, 1.0f);
    saved.Apply(1);
    WGL_SetFogColorCached(*(unsigned long*)(lbl_8054E178 + 0x1AE0C));
    K3D_RSFogged(*(unsigned long*)(lbl_8054E178 + 0x5BC));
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

// Radial (zoom) blur centred on (cx, cy): 11 passes at most, each re-copies the EFB and draws it again scaled
// by z (repeated square roots of sqrt(1 + amount)) with alpha 255 / (1 + w). lbl_8054D268 selects the variant
// that works through a cleared full-screen copy (positions mapped with *0.5 - 0.5, z -0.5) over the direct one.
float f32_Sqrt(float x);
extern "C" float fn_80016250(float x);         // fabsf
extern unsigned long lbl_8054D268;
extern _GXColor lbl_80550078;               // {255, 255, 255, 255}
extern _GXColor lbl_8055007C;               // {255, 255, 255, 255}
// Textured screen quad (x0,y0)-(x1,y1) at z -0.5 with UV 0..1 and a constant color (inlined in the blur loops).
inline __attribute__((always_inline)) void AFX_DrawQuadUV(float x0, float y0, float x1, float y1, _GXColor c) {
    fn_8033DF50(4, (unsigned long*)&c);
    GXBegin(0x80, 3, 4);
    GX_WG_F32 = x0; GX_WG_F32 = y0; GX_WG_F32 = -0.5f; GX_WG_F32 = 0.0f; GX_WG_F32 = 0.0f;
    GX_WG_F32 = x1; GX_WG_F32 = y0; GX_WG_F32 = -0.5f; GX_WG_F32 = 1.0f; GX_WG_F32 = 0.0f;
    GX_WG_F32 = x1; GX_WG_F32 = y1; GX_WG_F32 = -0.5f; GX_WG_F32 = 1.0f; GX_WG_F32 = 1.0f;
    GX_WG_F32 = x0; GX_WG_F32 = y1; GX_WG_F32 = -0.5f; GX_WG_F32 = 0.0f; GX_WG_F32 = 1.0f;
}
#define AFX_MAX(a, b) ((float)__fsel((a) - (b), (a), (b)))
// NONMATCHING: 98.5% callee-saved f-register assignment and stack slot order of the loop color copies
void AFX_RadialBlur(float amount, float b, float cx, float cy) {
    if (lbl_8054D268 != 0) {
        long n = 11;
        _GXColor col = {0xFF, 0xFF, 0xFF, 0xFF};
        if (amount <= -1.0f || b <= 0.0f) {
            return;
        }
        unsigned long tmp = fn_80287638(RB(), 1, (unsigned short)*(unsigned long*)(lbl_8054E178 + 0x5C0),
                                        (unsigned short)*(unsigned long*)(lbl_8054E178 + 0x5C4), (_GXTexFmt)6);
        if (tmp == 0xFFFFFFFF) {
            return;
        }
        float sa = f32_Sqrt(1.0f + amount);
        float sb = (b > 1.0f) ? 1.0f : 1.0f / f32_Sqrt(b);
        float z = f32_Sqrt(sa);
        float w = f32_Sqrt(sb);
        float e0 = fn_80016250((1.0f + cx) * (z - 1.0f));
        float e1 = fn_80016250((cx - 1.0f) * (z - 1.0f));
        float e2 = fn_80016250((1.0f + cy) * (z - 1.0f));
        float e3 = fn_80016250((cy - 1.0f) * (z - 1.0f));
        float ey = AFX_MAX(e2, e3);
        float ex = AFX_MAX(e0, e1);
        float m = AFX_MAX(ey, ex);
        AFX_PrepareBlending((_GXColorSrc)0, 1, 0, (_GXTevMode)0, (_GXBlendFactor)4, (_GXBlendFactor)5);
        RB()->FB_CopyEFB(tmp, 2, 0, (_GXTexFmt)6, 0, 0);
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)1, (_GXBlendFactor)0, (_GXLogicOp)5);
        GXSetTevOp(0, 4);
        WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)0);
        _GXColor black = {0, 0, 0, 0};
        AFX_DrawQuad_Screen_Z_NoTex(-0.5f, 1.0f, 1.0f, black, 0.0f, 0.0f);
        GXSetTevOp(0, 3);
        WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)1);
        GXLoadTexObj((char*)RB() + tmp * 0x28 + 0x10, 0);
        AFX_DrawQuad_Screen(1.0f, 1.0f, lbl_80550078, -0.5f, -0.5f, 0.5f, 0.5f);
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)4, (_GXBlendFactor)5, (_GXLogicOp)5);
        GXSetTevOp(0, 0);
        while (n-- != 0 && m > 0.0015625f) {
            RB()->FB_CopyEFB(tmp, 2, 1, (_GXTexFmt)6, 0, 0);
            z = f32_Sqrt(z);
            w = f32_Sqrt(w);
            col.a = (unsigned char)(255.0f * (1.0f / (1.0f + w)));
            float x0 = (-1.0f - cx) * z + cx;
            float x1 = (1.0f - cx) * z + cx;
            float y0 = (-1.0f - cy) * z + cy;
            float y1 = (1.0f - cy) * z + cy;
            x0 *= 0.5f;
            x1 *= 0.5f;
            y0 *= 0.5f;
            y1 *= 0.5f;
            x0 -= 0.5f;
            x1 -= 0.5f;
            y0 -= 0.5f;
            y1 -= 0.5f;
            GXLoadTexObj((char*)RB() + tmp * 0x28 + 0x10, 0);
            AFX_DrawQuadUV(x0, y0, x1, y1, col);
        }
        RB()->FB_CopyEFB(tmp, 2, 1, (_GXTexFmt)6, 0, 0);
        GXLoadTexObj((char*)RB() + tmp * 0x28 + 0x10, 0);
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)1, (_GXBlendFactor)0, (_GXLogicOp)5);
        GXSetTevOp(0, 3);
        AFX_DrawQuad_Screen(1.0f, 1.0f, lbl_8055007C, 0.0f, 0.0f, 1.0f, 1.0f);
        fn_8028797C(RB(), tmp);
    } else {
        long n = 11;
        _GXColor col = {0xFF, 0xFF, 0xFF, 0xFF};
        if (amount <= -1.0f || b <= 0.0f) {
            return;
        }
        unsigned long tmp = fn_80287638(RB(), 0, (unsigned short)*(unsigned long*)(lbl_8054E178 + 0x5C0),
                                        (unsigned short)*(unsigned long*)(lbl_8054E178 + 0x5C4), (_GXTexFmt)6);
        if (tmp == 0xFFFFFFFF) {
            return;
        }
        float sa = f32_Sqrt(1.0f + amount);
        float sb = (b > 1.0f) ? 1.0f : 1.0f / f32_Sqrt(b);
        float z = f32_Sqrt(sa);
        float w = f32_Sqrt(sb);
        float e0 = fn_80016250((1.0f + cx) * (z - 1.0f));
        float e1 = fn_80016250((cx - 1.0f) * (z - 1.0f));
        float e2 = fn_80016250((1.0f + cy) * (z - 1.0f));
        float e3 = fn_80016250((cy - 1.0f) * (z - 1.0f));
        float ey = AFX_MAX(e2, e3);
        float ex = AFX_MAX(e0, e1);
        float m = AFX_MAX(ey, ex);
        AFX_PrepareBlending((_GXColorSrc)0, 1, 0, (_GXTevMode)0, (_GXBlendFactor)4, (_GXBlendFactor)5);
        while (n-- != 0 && m > 0.0015625f) {
            RB()->FB_CopyEFB(tmp, 0, 0, (_GXTexFmt)6, 0, 0);
            z = f32_Sqrt(z);
            w = f32_Sqrt(w);
            col.a = (unsigned char)(255.0f * (1.0f / (1.0f + w)));
            float x0 = (-1.0f - cx) * z + cx;
            float x1 = (1.0f - cx) * z + cx;
            float y0 = (-1.0f - cy) * z + cy;
            float y1 = (1.0f - cy) * z + cy;
            GXLoadTexObj((char*)RB() + tmp * 0x28 + 0x10, 0);
            AFX_DrawQuadUV(x0, y0, x1, y1, col);
        }
        fn_8028797C(RB(), tmp);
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

// Refraction apply (R4: AFX_Refract_Apply): resets the cached render state (alpha update off, fog off, two
// cached TEV/fog-range setters), then draws the screen copy (slot s0) through a 3-stage indirect warp driven by
// s4/s8 over the rectangle 0x0c..0x12, with an indirect matrix scaled by f.
extern "C" void fn_802905F0(AfxRefracParams* p, float f) {
    GXInvalidateTexAll();
    float ky = f * ((float)*(unsigned long*)(lbl_8054E178 + 0x870) / (float)*(unsigned long*)(lbl_8054E178 + 0x874));
    float kx = f * ((float)*(unsigned long*)(lbl_8054E178 + 0x870) / 256.0f);
    float mtx[2][3] = {{0.0f, kx, 0.0f}, {ky, 0.0f, 0.0f}};
    GXSetProjection(lbl_8054E178 + 0x1AD24, 1);
    GXLoadPosMtxImm(lbl_8054E178 + 0x1AD64, 0);
    fn_8020AD6C(0);
    WGL_SetColorUpdate(1);
    HWS_SetAlphaUpdate(0);
    HWS_SetFog(0, 0.0f, 0.0f, 0.0f, 0.0f);
    HWS_Set84(7, 0, 1, 7, 0);
    HWS_Set95(0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    char* rs = lbl_8054E1C8;
    *(unsigned char*)(rs + 0xA9) = 1;
    fn_8033C280(1, rs);
    WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)1, (_GXBlendFactor)0, (_GXLogicOp)5);
    WGL_SetNumChans(0);
    fn_8033E060(4, 0, 0, 0, 0, 0, 2);
    memset(lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((_GXAttr)9, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)1);
    fn_8020A740(0, 7, 0);
    fn_8021814C(3);
    WGL_SetNumIndStages(1);
    fn_8033FCC0(0, 0, 0, 0xFF);
    fn_8033FCC0(1, 0, 2, 0xFF);
    fn_8033FCC0(2, 0, 0, 0xFF);
    GXSetIndTexOrder(0, 0, 1);
    fn_8033F820(0, 0xF, 0xF, 0xF, 8);
    fn_8033F8A0(0, 0, 0, 0, 1, 1);
    fn_8033F860(0, 7, 7, 7, 4);
    fn_8033F900(0, 0, 0, 0, 1, 1);
    GXSetTevKAlphaSel(1, 0);
    fn_8033F820(1, 8, 0xD, 0xC, 0);
    fn_8033F8A0(1, 0, 0, 0, 1, 0);
    fn_8033F860(1, 4, 7, 6, 7);
    fn_8033F900(1, 0xD, 0, 0, 1, 0);
    fn_8033F820(2, 2, 8, 1, 0xF);
    fn_8033F8A0(2, 0, 0, 0, 1, 0);
    fn_8033F860(2, 7, 7, 7, 7);
    fn_8033F900(2, 0, 0, 0, 1, 0);
    GXSetIndTexMtx(1, &mtx[0][0], 1);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetTevIndWarp(0, 0, 1, 0, 1);
    GXSetTevIndWarp(1, 0, 1, 0, 1);
    GXLoadTexObj((char*)RB() + p->s0 * 0x28 + 0x10, 0);
    GXLoadTexObj((char*)RB() + p->s4 * 0x28 + 0x10, 1);
    GXLoadTexObj((char*)RB() + p->s8 * 0x28 + 0x10, 2);
    char* K = lbl_8054E178;
    float sw = 2.0f * (float)p->a10 / (float)*(unsigned long*)(K + 0x870);
    float sh = 2.0f * (float)p->a12 / (float)*(unsigned long*)(K + 0x874);
    float x = 2.0f * ((float)p->a0c / (float)*(unsigned long*)(K + 0x870) - 0.5f);
    float y = 2.0f * ((float)p->a0e / (float)*(unsigned long*)(K + 0x874) - 0.5f);
    AFX_DrawQuad_VP_Z(x, y, 0.0f, 1.0f, 1.0f, lbl_80550088, sw, sh);
    WGL_SetNumIndStages(0);
    memset_generic(mtx, 0, sizeof(mtx));
    GXSetIndTexMtx(1, &mtx[0][0], 1);
    GXSetTevDirect(0);
    GXSetTevDirect(1);
    GXSetProjection(lbl_8054E178 + 0x1AF18, 0);
    GXLoadPosMtxImm(lbl_8054E178 + 0x1AF58, 0);
}

void AFX_Refract_End(AfxRefracParams* p) {
    fn_8028797C(RB(), p->s0);
    p->s0 = 0xFFFFFFFF;
    fn_8028797C(RB(), p->s4);
    p->s4 = 0xFFFFFFFF;
    fn_8028797C(RB(), p->s8);
    p->s8 = 0xFFFFFFFF;
}

// NONMATCHING: 99.5% register choice (r0/r4) for the rectangle width/height reloads
extern "C" void fn_80290D20(AFX_VP_* self, unsigned short a1, unsigned short a2, unsigned short a3, unsigned short a4) {
    if (a1 >= self->w10 || a2 >= self->h14 || a3 == 0 || a4 == 0) {
        self->x30 = 0;
        return;
    }
    self->x30 = 1;
    self->q18 = (a1 + 1) & 0xFFFE;
    self->q1a = (a2 + 1) & 0xFFFE;
    self->q1c = a3 - (a3 & 0x1F) + 0x20;
    self->q1e = a4 - (a4 & 0x1F) + 0x20;
    if ((unsigned long)(self->q18 + self->q1c) > self->w10) {
        self->q1c = (unsigned short)(self->w10 - self->q18);
    }
    if ((unsigned long)(self->q1a + self->q1e) > self->h14) {
        self->q1e = (unsigned short)(self->h14 - self->q1a);
    }
    if (self->q1c == 0 || self->q1e == 0) {
        self->x30 = 0;
        return;
    }
    float sw = 2.0f * (float)self->q1c / (float)self->w10;
    float sh = 2.0f * (float)self->q1e / (float)self->h14;
    float ox = 2.0f * ((float)self->q18 / (float)self->w10 - 0.5f);
    float oy = 2.0f * ((float)self->q1a / (float)self->h14 - 0.5f);
    self->f28 = sw;
    self->f2c = sh;
    self->f20 = ox;
    self->f24 = oy;
}

// NONMATCHING: 99.0% register choice for the lock store (li/add registers swapped)
void AFX_S_External::u32_LockBuffer(unsigned long a, unsigned short b, unsigned short c, _GXTexFmt fmt) {
    unsigned long i = fn_80287638(buffers, a, b, c, fmt);
    if (i != 0xFFFFFFFF) {
        slot[i] = 1;
    }
}
