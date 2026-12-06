// AFX (post effects) EFB buffer manager, glow/refraction/water EFB copies and the big blur, 0x80287838-0x8028C900
// (packet D0133). Not written yet: Apply of AFX_S_DepthBlur, AFX_S_ColorCorrection, AFX_S_GodRay (ps_* math),
// AFX_S_Glow::BlurViewport, AFX_S_Aspi (UpdateIndirectTex) and fn_8028B8C4 (AFX_S_Aspi::Apply).
// AFX_S_Buffers: lives at lbl_8054E178->f1AFA8 (K3D_S +0x1AFA8). Eight 0x28-byte texture entries (dst pointer at +0x34,
// used flag at +0x30), the bump allocator at +0x150 (base), +0x154 (initialised), +0x158 (offset), +0x15C (live count).
// The arena is 0x2D0000 bytes long.
#include "LyN/lyn.h"

enum _GXTexFmt { _GX_TF_DEFAULT = 0 };
struct _GXColor { unsigned char r, g, b, a; };

extern "C" void GXSetCopyFilter(unsigned char aa, unsigned char (*pattern)[2], unsigned char vf, unsigned char* vfilter);
extern "C" void GXSetTexCopySrc(unsigned short left, unsigned short top, unsigned short w, unsigned short h);
extern "C" void GXSetTexCopyDst(unsigned short w, unsigned short h, unsigned long fmt, unsigned char mipmap);
extern "C" void GXCopyTex(void* dst, unsigned char clear);
extern "C" void GXPixModeSync();
extern "C" void GXInvalidateTexAll();
class AFX_S_Buffers;
extern "C" void fn_8028797C(AFX_S_Buffers* mgr, unsigned long idx);
extern "C" void fn_8033C880();
extern "C" void fn_8033C330();
extern "C" void fn_802182C8(unsigned long* clr, unsigned long z);
extern "C" long fn_80287638(AFX_S_Buffers* mgr, long halve, unsigned short w, unsigned short h, long fmt);
extern "C" void fn_8020A740(unsigned char, long, unsigned char);
extern "C" void fn_8033E060(long, long, long, long, long, long, long);
extern "C" void fn_8033FCC0(long, long, long, long);
extern "C" void fn_8033C280(long n);
extern "C" void fn_8021814C(long);
extern "C" void GXSetProjection(float (*m)[4], long type);
extern "C" void GXLoadPosMtxImm(float (*m)[4], unsigned long id);
extern "C" void GXClearVtxDesc();
extern "C" void GXSetTexCoordGen2(long a, long b, long c, long d, long e, long f);
extern "C" void GXSetTevOp(long id, long mode);
extern "C" void GXLoadTexObj(void* texobj, long map);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void AFX_DrawQuad_VP_Z__Ffffff8_GXColorff(float x, float y, float z, float u, float v, struct _GXColor c,
                                                     float w, float h);
extern "C" void WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(int mode, int src,
                                                                                            int dst, int op);
void WGL_SetNumChans(unsigned char n);
enum _GXAttr { _GX_ATTR_UNUSED_ = 0 };
enum _GXAttrType { _GX_ATTR_TYPE_UNUSED_ = 0 };
void WGL_SetVtxDesc(enum _GXAttr attr, enum _GXAttrType type);
extern "C" void AFX_BigBlur__FfUlUl(float strength, unsigned long a, unsigned long b);

struct K3D_S_ {
    char p000[0x5C0];
    unsigned long f5C0;          // viewport width
    unsigned long f5C4;          // viewport height
    unsigned long f5C8;          // viewport x
    unsigned long f5CC;          // viewport y
    char p5D0[0x1AD24 - 0x5D0];
    float f1AD24[4][4];          // projection matrix (GXSetProjection)
    float f1AD64[3][4];          // position matrix (GXLoadPosMtxImm)
    char p1AD94[0x1AE59 - 0x1AD94];
    unsigned char f1AE59;        // copy filter: anti-aliasing flag
    unsigned char f1AE5A[12][2]; // copy filter: sample pattern
    unsigned char f1AE72[7];     // copy filter: vertical filter
    char p1AE79[0x1AFA8 - 0x1AE79];
    struct AFX_S_Buffers* f1AFA8;
};

extern K3D_S_* lbl_8054E178;     // K3D render root
extern char* lbl_8054E1C8;
extern unsigned long lbl_8055005C;
extern float lbl_8054FDF0;        // RSState_ block (vertex descriptor at +0x34, flag at +0xA9)

class AFX_S_Buffers {
public:
    char p000[0x150];
    unsigned long f150;          // +0x150 arena base (0 = not created)
    unsigned long f154;          // +0x154 locked flag
    unsigned long f158;          // +0x158 bump offset
    unsigned long f15c;          // +0x15C live allocation count

    void FB_FreeAll();
    unsigned char* FB_pu8_Lock(unsigned long size);
    void FB_Unlock();
    void* FB_pAlloc(unsigned long size);
    long FB_bFree(void* p);
    void FB_CopyEFB(unsigned long idx, unsigned char clear, unsigned long a, enum _GXTexFmt fmt, unsigned long b,
                    unsigned long c);
    void FB_CopyEFB_VP(unsigned long a, unsigned short b, unsigned short c, unsigned short d, unsigned short e,
                       unsigned long f, unsigned long g, enum _GXTexFmt fmt, unsigned long h, unsigned long i,
                       unsigned long j);
};

// Post-effect base (vptr only here; the derived classes place their own fields after it).
struct AFX_S {
    virtual void v0();
    virtual void Apply();
    virtual void v2();
    virtual void v3();
    virtual long b_Render();
    virtual void Update();
    virtual void v6();
};

struct AFX_S_BigBlur : AFX_S {
    void Apply();
    char p04[8];
    unsigned long f0C;           // +0x0C
    char p10[8];
    float f18;                   // +0x18
};

unsigned char* AFX_S_Buffers::FB_pu8_Lock(unsigned long size) {
    if (f150 == 0) return 0;
    if (size > 0x2D0000) return 0;
    if (f154 != 0) return 0;
    for (unsigned long i = 0; i < 8; i++) {
        if (*(unsigned short*)((char*)this + i * 0x28 + 0x30) != 0) return 0;
    }
    fn_8033C880();
    f154 = 1;
    f158 = size;
    f15c = 1;
    return (unsigned char*)f150;
}

void AFX_S_Buffers::FB_Unlock() {
    f154 = 0;
    f158 = 0;
    f15c = 0;
}

void* AFX_S_Buffers::FB_pAlloc(unsigned long size) {
    if (f154 == 0) return 0;
    unsigned long off, n;
    off = f158;
    n = off + size;
    if (n > 0x2D0000) return 0;
    void* p = (char*)f150 + off;
    f158 = n;
    f15c = f15c + 1;
    return p;
}

long AFX_S_Buffers::FB_bFree(void* p) {
    if ((unsigned long)p >= f150 && (unsigned long)p < f150 + 0x2D0000) {
        f15c = f15c - 1;
        return 1;
    }
    return 0;
}

void AFX_S_Buffers::FB_CopyEFB(unsigned long idx, unsigned char clear, unsigned long a, enum _GXTexFmt fmt,
                               unsigned long b, unsigned long c) {
    FB_CopyEFB_VP(idx, (unsigned short)lbl_8054E178->f5C8, (unsigned short)lbl_8054E178->f5CC,
                  (unsigned short)lbl_8054E178->f5C0, (unsigned short)lbl_8054E178->f5C4, clear, a, fmt, b, c, 0);
}

void AFX_S_BigBlur::Apply() {
    AFX_BigBlur__FfUlUl(f18, 0xFFFFFFFF, f0C);
}

// ---- AFX_S_Remanence (0x80289F24): glow-tinted feedback of the previous frame over the EFB ----
extern "C" void GXSetTevKColor(long id, _GXColor c);
extern "C" void GXSetTevKAlphaSel(long id, long sel);
extern "C" void fn_8033F820(long, long, long, long, long);
extern "C" void fn_8033F860(long, long, long, long, long);
extern "C" void fn_8033F8A0(long, long, long, long, long, long);
extern "C" void fn_8033F900(long, long, long, long, long, long);
extern "C" void WGL_SetColorUpdate__FUc(unsigned char);
extern "C" void AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(long, unsigned long, unsigned long, long, long, long);
extern "C" void AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(float, float, float, _GXColor, float, float, float, float);
extern _GXColor lbl_80550038;    // 0xFFFFFFFF: white, alpha replaced by the glow factor
extern float lbl_8054F1B0;       // 255.0f

struct AFX_S_Remanence : AFX_S {
    char p04[4];
    AFX_S_Buffers* f08;          // 0x08 buffer manager
    unsigned long f0C;           // 0x0C (passed to AFX_BigBlur)
    char p10[8];
    float f18;                   // 0x18 glowfactor
    float f1C;                   // 0x1C bigblurfactor
    void Apply();
};

// NONMATCHING: 99% color temp copy: target keeps two stack copies, alpha byte masked with an extra clrlwi
void AFX_S_Remanence::Apply() {
    _GXColor col = lbl_80550038;
    unsigned long idx = fn_80287638(f08, 0, lbl_8054E178->f5C0, lbl_8054E178->f5C4, 6);
    if (idx == 0xFFFFFFFF) return;
    GXSetCopyFilter(0, lbl_8054E178->f1AE5A, 0, lbl_8054E178->f1AE72);
    WGL_SetColorUpdate__FUc(1);
    f08->FB_CopyEFB(idx, 0, 0, (enum _GXTexFmt)6, 0, 0);
    AFX_BigBlur__FfUlUl(f1C, 0xFFFFFFFF, f0C);
    AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(0, 1, 0, 3, 1, 4);
    col.a = (unsigned char)(int)(lbl_8054F1B0 * f18);
    GXSetTevKColor(0, col);
    GXSetTevKAlphaSel(0, 0x1C);
    fn_8033F820(0, 0xF, 8, 0xC, 0xF);
    fn_8033F8A0(0, 0, 0, 0, 1, 0);
    fn_8033F860(0, 7, 6, 6, 7);
    fn_8033F900(0, 0, 0, 0, 1, 0);
    GXLoadTexObj((char*)f08 + idx * 0x28 + 0x10, 0);
    AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, col, 0.0f, 0.0f, 1.0f, 1.0f);
    GXSetCopyFilter(lbl_8054E178->f1AE59, lbl_8054E178->f1AE5A, 1, lbl_8054E178->f1AE72);
    fn_8028797C(f08, idx);
}

// ---- AFX_S_Glow (quad x/y/w/h at 0x20..0x2C, buffer manager at 0x08, three slot indices at 0x34..0x3C) ----
struct AFX_S_Glow : AFX_S {
    char p04[4];
    AFX_S_Buffers* f08;          // 0x08 buffer manager
    char p0C[0x18 - 0x0C];
    unsigned short f18, f1A, f1C, f1E;   // 0x18..0x1F EFB copy rectangle
    float qx, qy, qw, qh;        // 0x20..0x2C quad
    char p30[0x34 - 0x30];
    unsigned long f34[3];        // 0x34..0x3F slot indices
    float f40, f44;              // 0x40 glow strength, 0x44 blur threshold
    long b_Prepare();
    void Apply();
    void BlurViewport();
    void ApplyNoBlur();
    void FB_FreeAll();
};

long AFX_S_Glow::b_Prepare() {
    f08->FB_FreeAll();
    f34[0] = fn_80287638(f08, 0, f1C, f1E, 6);
    if (f34[0] == 0xFFFFFFFF) return 0;
    f34[1] = fn_80287638(f08, 1, f1C, f1E, 6);
    if (f34[1] == 0xFFFFFFFF) {
        fn_8028797C(f08, f34[0]);
        return 0;
    }
    f34[2] = fn_80287638(f08, 1, f1C, f1E, 6);
    if (f34[2] == 0xFFFFFFFF) {
        fn_8028797C(f08, f34[0]);
        fn_8028797C(f08, f34[1]);
        return 0;
    }
    GXSetCopyFilter(0, lbl_8054E178->f1AE5A, 0, lbl_8054E178->f1AE72);
    fn_8020A740(0, 7, 0);
    unsigned long tmp = 0;
    fn_802182C8(&tmp, 0xFFFFFF);
    f08->FB_CopyEFB_VP(f34[0], f18, f1A, f1C, f1E, 0, 0, (enum _GXTexFmt)6, 1, 1, 0);
    return 1;
}

extern "C" void PSMTXTrans(float (*m)[4], float x, float y, float z);
extern "C" void PSMTXScale(float (*m)[4], float x, float y, float z);
extern "C" void GXLoadTexMtxImm(float (*m)[4], long id, long type);
extern "C" void GXSetTexCoordGen2(long a, long b, long c, long d, long e, long f);
extern _GXColor lbl_80550058;    // white constant, alpha replaced by the glow strength

// NONMATCHING: 99% alpha byte of the colour is masked with an extra clrlwi (logic verified)
void AFX_S_Glow::Apply() {
    _GXColor col = lbl_80550058;
    GXSetProjection(lbl_8054E178->f1AD24, 1);
    GXLoadPosMtxImm(lbl_8054E178->f1AD64, 0);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
    memset(lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((enum _GXAttr)9, (enum _GXAttrType)1);
    WGL_SetVtxDesc((enum _GXAttr)10, (enum _GXAttrType)0);
    WGL_SetVtxDesc((enum _GXAttr)11, (enum _GXAttrType)0);
    WGL_SetVtxDesc((enum _GXAttr)13, (enum _GXAttrType)1);
    fn_8033E060(4, 0, 0, 0, 0, 0, 2);
    fn_8020A740(0, 7, 0);
    unsigned long big = f44 > lbl_8054FDF0;
    if (big) BlurViewport();
    f08->FB_CopyEFB_VP(f34[1], f18, f1A, f1C, f1E, 2, big, (enum _GXTexFmt)6, 0, 0, 0);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
    WGL_SetNumChans(1);
    fn_8021814C(2);
    lbl_8054E1C8[0xA9] = 2;
    fn_8033C280(2);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x3C, 0, 0x7D);
    fn_8033FCC0(0, 0, 0, 4);
    fn_8033FCC0(1, 1, 1, 0xFF);
    float tm[3][4];
    PSMTXTrans(tm, 0.0f, 0.0f, 0.0f);
    PSMTXScale(tm, 1.0f, 1.0f, 1.0f);
    GXLoadTexMtxImm(tm, 0x1E, 1);
    fn_8033F820(0, 0xF, 8, 0xC, 0xF);
    fn_8033F8A0(0, 0, 0, 0, 1, 0);
    fn_8033F860(0, 7, 7, 7, 5);
    fn_8033F900(0, 0, 0, 0, 1, 0);
    fn_8033F820(1, 0xF, 8, 1, 0);
    fn_8033F8A0(1, 0, 0, 0, 1, 0);
    fn_8033F860(1, 7, 7, 7, 0);
    fn_8033F900(1, 0, 0, 0, 1, 0);
    int alpha = (int)(lbl_8054F1B0 * f40);
    col.a = alpha;
    GXLoadTexObj((char*)f08 + f34[0] * 0x28 + 0x10, 0);
    GXLoadTexObj((char*)f08 + f34[1] * 0x28 + 0x10, 1);
    AFX_DrawQuad_VP_Z__Ffffff8_GXColorff(qx, qy, 0.0f, 1.0f, 1.0f, col, qw, qh);
    GXSetCopyFilter(lbl_8054E178->f1AE59, lbl_8054E178->f1AE5A, 1, lbl_8054E178->f1AE72);
    v6();
}

void AFX_S_Glow::ApplyNoBlur() {
    GXSetProjection(lbl_8054E178->f1AD24, 1);
    GXLoadPosMtxImm(lbl_8054E178->f1AD64, 0);
    memset(lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((enum _GXAttr)9, (enum _GXAttrType)1);
    WGL_SetVtxDesc((enum _GXAttr)10, (enum _GXAttrType)0);
    WGL_SetVtxDesc((enum _GXAttr)11, (enum _GXAttrType)0);
    WGL_SetVtxDesc((enum _GXAttr)13, (enum _GXAttrType)1);
    fn_8033E060(4, 0, 0, 0, 0, 0, 2);
    fn_8020A740(0, 7, 0);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
    WGL_SetNumChans(0);
    fn_8021814C(1);
    *(unsigned char*)(lbl_8054E1C8 + 0xA9) = 1;
    fn_8033C280(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    fn_8033FCC0(0, 0, 0, 0xFF);
    GXSetTevOp(0, 3);
    GXLoadTexObj((char*)f08 + f34[0] * 0x28 + 0x10, 0);
    _GXColor col = {0, 0, 0, 0};
    AFX_DrawQuad_VP_Z__Ffffff8_GXColorff(qx, qy, 0.0f, 1.0f, 1.0f, col, qw, qh);
    GXSetCopyFilter(lbl_8054E178->f1AE59, lbl_8054E178->f1AE5A, 1, lbl_8054E178->f1AE72);
    v6();
}

void AFX_S_Glow::FB_FreeAll() {
    for (unsigned long i = 0; i < 3; i++) fn_8028797C(f08, f34[i]);
}

// ---- AFX_S_Refraction / AFX_S_Water: EFB copy of the refraction rectangle into two slots ----
struct AFX_S_Refraction : AFX_S {
    char p04[4];
    AFX_S_Buffers* f08;          // 0x08 buffer manager
    char p0C[0x10 - 0x0C];
    unsigned long f10;           // 0x10 (converted to float, numerator of the distortion ratio)
    unsigned long f14;           // 0x14 (denominator)
    unsigned short f18, f1A, f1C, f1E;
    float f20, f24, f28, f2C;    // 0x20..0x2C quad
    char p30[0x34 - 0x30];
    unsigned long f34;           // 0x34 slot count
    unsigned long f38;           // 0x38.. slot indices (f34 entries)
    unsigned long f3C;           // 0x3C slot index (first copy)
    unsigned long f40;           // 0x40 slot index (second copy)
    float f44;                   // 0x44 distortion factor
    unsigned long f48;           // 0x48 copy argument (tmp for the blend test)
    long b_Prepare();
    void RetreiveIndTexture();
    void Apply();
    void FB_FreeAll();
};

long AFX_S_Refraction::b_Prepare() {
    f34 = 0;
    f08->FB_FreeAll();
    unsigned long r;
    unsigned long n;
    r = fn_80287638(f08, 0, f1C, f1E, 6);
    n = f34;
    f34 = n + 1;
    (&f38)[n] = r;
    if (r == 0xFFFFFFFF) return 0;
    r = fn_80287638(f08, 0, f1C, f1E, 3);
    n = f34;
    f34 = n + 1;
    (&f38)[n] = r;
    if (r == 0xFFFFFFFF) {
        while (f34-- != 0) fn_8028797C(f08, (&f38)[f34]);
        return 0;
    }
    r = fn_80287638(f08, 0, f1C, f1E, 1);
    n = f34;
    f34 = n + 1;
    (&f38)[n] = r;
    if (r == 0xFFFFFFFF) {
        while (f34-- != 0) fn_8028797C(f08, (&f38)[f34]);
        return 0;
    }
    fn_8020A740(0, 7, 0);
    unsigned long tmp = f48;
    fn_802182C8(&tmp, 0xFFFFFF);
    f08->FB_CopyEFB_VP(f38, f18, f1A, f1C, f1E, 0, 0, (enum _GXTexFmt)6, 1, 1, 0);
    fn_8020A740(1, 3, 0);
    return 1;
}

void AFX_S_Refraction::RetreiveIndTexture() {
    fn_8020A740(0, 7, 0);
    unsigned long tmp = 0;
    fn_802182C8(&tmp, 0xFFFFFF);
    GXSetCopyFilter(0, 0, 0, 0);
    GXSetTexCopyDst(f1C, f1E, 0x2B, 0);
    GXSetTexCopySrc(f18, f1A, f1C, f1E);
    GXCopyTex(*(void**)((char*)f08 + f3C * 0x28 + 0x34), 0);
    GXSetTexCopyDst(f1C, f1E, 0x2A, 0);
    GXCopyTex(*(void**)((char*)f08 + f40 * 0x28 + 0x34), 0);
    GXPixModeSync();
    GXSetCopyFilter(lbl_8054E178->f1AE59, lbl_8054E178->f1AE5A, 1, lbl_8054E178->f1AE72);
    fn_8033C330();
}

extern "C" void GXSetIndTexMtx(long id, float (*m)[3], long scale);
extern "C" void GXSetIndTexCoordScale(long a, long b, long c);
extern "C" void GXSetTevIndWarp(long a, long b, long c, long d, long e);
extern "C" void GXSetTevDirect(long id);
extern "C" void GXSetIndTexOrder(long a, long b, long c);
extern "C" void WGL_SetNumIndStages__FUc(unsigned char n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void AFX_DrawQuad_VP_Z__Ffffff8_GXColorff(float, float, float, float, float, _GXColor, float, float);

// NONMATCHING: 97% register allocation of the distortion matrix and its zeroing loop (logic verified)
void AFX_S_Refraction::Apply() {
    GXInvalidateTexAll();
    float m[2][3];
    float ratio = f44 * ((float)f10 / (float)f14);
    float scale = f44 * (0.00390625f * (float)f10);
    unsigned long* zw = (unsigned long*)((char*)&m[0][0] - 4);
    for (unsigned long i = 0; i < 3; i++) {
        zw[1] = 0;
        *(zw += 2) = 0;
    }
    m[0][1] = scale;
    m[1][0] = ratio;
    RetreiveIndTexture();
    GXSetProjection(lbl_8054E178->f1AD24, 1);
    GXLoadPosMtxImm(lbl_8054E178->f1AD64, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    lbl_8054E1C8[0xA9] = 1;
    fn_8033C280(1);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
    WGL_SetNumChans(0);
    fn_8033E060(4, 0, 0, 0, 0, 0, 2);
    memset(lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((enum _GXAttr)9, (enum _GXAttrType)1);
    WGL_SetVtxDesc((enum _GXAttr)13, (enum _GXAttrType)1);
    fn_8020A740(0, 7, 0);
    fn_8021814C(3);
    WGL_SetNumIndStages__FUc(1);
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
    GXSetIndTexMtx(1, m, 1);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetTevIndWarp(0, 0, 1, 0, 1);
    GXSetTevIndWarp(1, 0, 1, 0, 1);
    GXLoadTexObj((char*)f08 + f38 * 0x28 + 0x10, 0);
    GXLoadTexObj((char*)f08 + f3C * 0x28 + 0x10, 1);
    GXLoadTexObj((char*)f08 + f40 * 0x28 + 0x10, 2);
    _GXColor col = *(_GXColor*)&f48;
    AFX_DrawQuad_VP_Z__Ffffff8_GXColorff(f20, f24, 0.0f, 1.0f, 1.0f, col, f28, f2C);
    WGL_SetNumIndStages__FUc(0);
    memset_generic(m, 0, 0x18);
    GXSetIndTexMtx(1, m, 1);
    GXSetTevDirect(0);
    GXSetTevDirect(1);
    v6();
}

void AFX_S_Refraction::FB_FreeAll() {
    for (unsigned long i = 0; i < f34; i++) fn_8028797C(f08, *(unsigned long*)((char*)this + 0x38 + i * 4));
}

// ---- AFX_S_Water (same EFB copy as the refraction, second copy optionally flushed) ----
class AFX_S_Water {
public:
    long b_Prepare();
    void RetrieveIndTexture();
    void* vt;                    // 0x00
    char p04[4];
    AFX_S_Buffers* f08;          // 0x08 buffer manager
    char p0C[0x18 - 0x0C];
    unsigned short f18, f1A, f1C, f1E;
    char p20[0x34 - 0x20];
    unsigned long f34;           // 0x34 slot count
    unsigned long f38;           // 0x38 slot index (entry 0)
    unsigned long f3C;           // 0x3C slot index (first copy)
    unsigned long f40;           // 0x40 slot index (second copy)
    char p44[0x48 - 0x44];
    unsigned long f48;           // 0x48 copy enable
};

long AFX_S_Water::b_Prepare() {
    f34 = 0;
    f08->FB_FreeAll();
    unsigned long r;
    unsigned long n;
    r = fn_80287638(f08, 0, f1C, f1E, 6);
    n = f34;
    f34 = n + 1;
    (&f38)[n] = r;
    if (r == 0xFFFFFFFF) {
        while (f34-- != 0) fn_8028797C(f08, (&f38)[f34]);
        return 0;
    }
    r = fn_80287638(f08, 0, f1C, f1E, 3);
    n = f34;
    f34 = n + 1;
    (&f38)[n] = r;
    if (r == 0xFFFFFFFF) {
        while (f34-- != 0) fn_8028797C(f08, (&f38)[f34]);
        return 0;
    }
    r = fn_80287638(f08, 0, f1C, f1E, 1);
    (&f38)[f34] = r;
    if (r == 0xFFFFFFFF) {
        while (f34-- != 0) fn_8028797C(f08, (&f38)[f34]);
        return 0;
    }
    n = f34;
    f34 = n + 1;
    if ((&f38)[n] != 0) {
        r = fn_80287638(f08, 0, f1C, f1E, 1);
        n = f34;
        f34 = n + 1;
        (&f38)[n] = r;
        if (r == 0xFFFFFFFF) {
            while (f34-- != 0) fn_8028797C(f08, (&f38)[f34]);
            return 0;
        }
    }
    fn_8020A740(0, 7, 0);
    unsigned long tmp = lbl_8055005C;
    fn_802182C8(&tmp, 0xFFFFFF);
    f08->FB_CopyEFB_VP(f38, f18, f1A, f1C, f1E, 0, 0, (enum _GXTexFmt)6, 1, 0, 0);
    fn_8020A740(1, 3, 0);
    return 1;
}

void AFX_S_Water::RetrieveIndTexture() {
    fn_8020A740(0, 7, 0);
    unsigned long tmp = 0;
    fn_802182C8(&tmp, 0xFFFFFF);
    GXSetCopyFilter(0, 0, 0, 0);
    GXSetTexCopyDst(f1C, f1E, 0x2B, 0);
    GXSetTexCopySrc(f18, f1A, f1C, f1E);
    GXCopyTex(*(void**)((char*)f08 + f3C * 0x28 + 0x34), 0);
    GXSetTexCopyDst(f1C, f1E, 0x2A, 0);
    GXCopyTex(*(void**)((char*)f08 + f40 * 0x28 + 0x34), f48 != 0);
    GXPixModeSync();
    GXSetCopyFilter(lbl_8054E178->f1AE59, lbl_8054E178->f1AE5A, 1, lbl_8054E178->f1AE72);
    fn_8033C330();
}

// Out of address order: called (bl) from AFX_S_Glow::b_Prepare and AFX_S_Buffers::FB_CopyEFB, so it must not be
// inlined into them (it is a separate function in the original).
// NONMATCHING: 98% register allocation of the 16-bit mask update (logic verified)
extern "C" void fn_8028797C(AFX_S_Buffers* mgr, unsigned long idx) {
    if (idx >= 8) return;
    unsigned short gi = (unsigned short)(idx >> 2);
    unsigned short* e = (unsigned short*)((char*)mgr + idx * 0x28);
    unsigned short* g = (unsigned short*)((char*)mgr + gi * 8);
    unsigned short ev = e[0x18];
    g[2] = (unsigned short)(g[2] & ~ev);
    e[0x18] = 0;
}

// Out of address order (see fn_8028797C above): inlined into b_Prepare if defined before it.
void AFX_S_Buffers::FB_CopyEFB_VP(unsigned long a, unsigned short b, unsigned short c, unsigned short d,
                                  unsigned short e, unsigned long f, unsigned long g, enum _GXTexFmt fmt,
                                  unsigned long h, unsigned long i, unsigned long j) {
    if (j == 0) GXSetCopyFilter(0, 0, 0, 0);
    switch (f) {
    case 2:
        GXSetTexCopyDst(d >> 1, e >> 1, fmt, g == 0);
        GXSetTexCopySrc(b, c, g != 0 ? d >> 1 : d, g != 0 ? e >> 1 : e);
        break;
    case 4:
        GXSetTexCopyDst(d >> 2, e >> 2, fmt, g == 0);
        GXSetTexCopySrc(b, c, g != 0 ? d >> 1 : d, g != 0 ? e >> 1 : e);
        break;
    default:
        GXSetTexCopyDst(d, e, fmt, 0);
        GXSetTexCopySrc(b, c, d, e);
        break;
    }
    GXCopyTex(*(void**)((char*)this + a * 0x28 + 0x34), (unsigned char)h);
    GXPixModeSync();
    if (i != 0) GXInvalidateTexAll();
    if (j == 0) GXSetCopyFilter(lbl_8054E178->f1AE59, lbl_8054E178->f1AE5A, 1, lbl_8054E178->f1AE72);
}
