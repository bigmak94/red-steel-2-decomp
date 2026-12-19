// AFX (post effects) EFB buffer manager, glow/refraction/water EFB copies and the big blur, 0x80287838-0x8028C900
// (packet D0133). All functions of the packet are written (see NONMATCHING notes).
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
extern "C" unsigned long fn_802A61DC(float);   // float -> unsigned (__cvt_fp2unsigned)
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
    char p5D0[0x870 - 0x5D0];
    unsigned long f870;          // colour-correction copy width
    unsigned long f874;          // colour-correction copy height
    char p878[0x890 - 0x878];
    unsigned long f890;          // destination alpha in use (depth blur variant B)
    char p894[0x1AD24 - 0x894];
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

extern "C" void AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(long, unsigned long, unsigned long, long, long, long);
extern "C" void AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(float, float, float, _GXColor, float, float, float, float);
extern "C" void AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(float, float, float, _GXColor, float, float);
extern "C" void fn_8033F820(long, long, long, long, long);
extern "C" void fn_8033F860(long, long, long, long, long);
extern "C" void fn_8033F8A0(long, long, long, long, long, long);
extern "C" void fn_8033F900(long, long, long, long, long, long);
// ---- AFX_S_DepthBlur (0x80287BEC): depth-of-field blur. Three variants chosen by globals:
//  A (lbl_8054D248 && !lbl_8054E198 && !lbl_8054D24C): depth mask drawn as two z-tested quads, masked 4-tap blur
//    of a half-res copy, `f24` passes from the near plane (f18) to the far plane (f1C);
//  B (lbl_8054D24C): same, but the z threshold is fed through a TEV KColor built from the 24-bit depth
//    (16777215 * -z, bytes swapped through swap table 1) against a Z24 copy of the depth buffer;
//  C (otherwise): plain z-tested full-res blur, radius shrinking by 0.75 per pass.
// Z of the quads: 0.1 * -|plane| - 0.9 (A/B) or -|plane| (C). Blur radius 2 * f20 / f0C, capped at 0.008. ----
extern "C" void fn_8020B190(long, long, long, long, long);
extern "C" void fn_8020B248(long);
extern "C" void fn_80231C6C(long, long, long);
extern "C" void GXSetTevSwapModeTable(long id, long r, long g, long b, long a);
extern "C" void GXSetTevKColor(long id, _GXColor c);
// The original reaches GXSetTevKColor through an inline wrapper: its by-value colour temporary then sits in the lowest
// stack slot of the caller (a direct call puts it first, above the other temporaries).
inline void AFX_SetTevKColor(long id, _GXColor c) { GXSetTevKColor(id, c); }
extern "C" void GXSetTevKColorSel(long stage, long sel);
extern "C" void GXSetTevKAlphaSel(long id, long sel);
extern "C" void WGL_SetAlphaUpdate__FUc(unsigned char);
extern "C" void WGL_SetColorUpdate__FUc(unsigned char);
extern "C" void AFX_PrepareBlending_Lite__F11_GXColorSrcUl(long, unsigned long);
extern "C" void AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(float, float, float, _GXColor, float, float, float, float);
extern "C" void AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(float, float, float, _GXColor, float, float);
extern "C" void fn_8020A71C(_GXColor* dst, const _GXColor* src);   // colour copy
extern "C" void fn_8033F820(long, long, long, long, long);
extern "C" void fn_8033F860(long, long, long, long, long);
extern "C" void fn_8033F8A0(long, long, long, long, long, long);
extern "C" void fn_8033F900(long, long, long, long, long, long);
extern long lbl_8054D248;            // depth blur variant A enabled
extern long lbl_8054D24C;            // depth blur variant B (depth KColor)
extern long lbl_8054E198;

extern _GXColor lbl_8054FFF0, lbl_8054FFF4, lbl_8054FFF8, lbl_8054FFFC, lbl_80550000, lbl_80550004, lbl_80550008,
    lbl_8055000C, lbl_80550010, lbl_80550014, lbl_80550018;   // white (0xFFFFFFFF) colour constants

struct AFX_S_DepthBlur : AFX_S {
    char p04[4];
    AFX_S_Buffers* f08;          // 0x08 buffer manager
    unsigned long f0C;           // 0x0C reference width (pixels)
    unsigned long f10;           // 0x10 depth copy width
    unsigned long f14;           // 0x14 depth copy height
    float f18;                   // 0x18 near plane
    float f1C;                   // 0x1C far plane
    float f20;                   // 0x20 blur size (pixels)
    unsigned long f24;           // 0x24 pass count (1..4, also selects the taps per pass)
    void Apply();
};

// NONMATCHING: 99.7% only the last block (no depth buffer) differs, in the registers of colorUpd, the buffer products
// and the hoisted 0x7F/0x55/0x3F/0 constants; logic verified block by block (float -> unsigned goes through the runtime
// helper fn_802A61DC = __cvt_fp2unsigned)
void AFX_S_DepthBlur::Apply() {
    if (lbl_8054D248 != 0 && lbl_8054E198 == 0 && lbl_8054D24C == 0) {
        unsigned char pass;
        unsigned char i;
        unsigned long passes = f24;
        unsigned long buf[3];
        for (i = 0; i < 3; i++) {
            if ((buf[i] = fn_80287638(f08, 1, lbl_8054E178->f5C0, lbl_8054E178->f5C4, 6)) == 0xFFFFFFFF) {
                while (i != 0) {
                    i--;
                    fn_8028797C(f08, buf[i]);
                }
                return;
            }
        }
        unsigned long full[1];
        for (i = 0; i < 1; i++) {
            if ((full[i] = fn_80287638(f08, 0, lbl_8054E178->f5C0, lbl_8054E178->f5C4, 6)) == 0xFFFFFFFF) {
                while (i != 0) {
                    i--;
                    fn_8028797C(f08, full[i]);
                }
                for (i = 0; i < 3; i++) fn_8028797C(f08, buf[i]);
                return;
            }
        }
        float zfar = f1C;
        if (zfar > 0.0f) zfar = -zfar;
        float znear = f18;
        if (znear > 0.0f) znear = -znear;
        zfar = 0.1f * zfar + -0.9f;
        float z = 0.1f * znear + -0.9f;
        if (z > zfar) {
            for (i = 0; i < 3; i++) fn_8028797C(f08, buf[i]);
            fn_8028797C(f08, full[0]);
            return;
        }
        float zstep = (zfar - z) / (float)passes;
        float r = 2.0f * f20 / (float)f0C;
        if (r > 0.008) r = 0.008f;
        float rpass = r;
        float rstep = (r - 0.0015625f) / (float)(passes - 1);
        if (r <= 0.0015625f) {
            for (i = 0; i < 3; i++) fn_8028797C(f08, buf[i]);
            fn_8028797C(f08, full[0]);
            return;
        }
        f08->FB_CopyEFB(buf[0], 2, 0, (enum _GXTexFmt)6, 0, 0);
        f08->FB_CopyEFB(buf[1], 2, 0, (enum _GXTexFmt)6, 0, 0);
        f08->FB_CopyEFB(full[0], 0, 0, (enum _GXTexFmt)6, 0, 0);
        AFX_PrepareBlending_Lite__F11_GXColorSrcUl(0, 1);
        GXSetCopyFilter(0, lbl_8054E178->f1AE5A, 0, lbl_8054E178->f1AE72);
        for (pass = 0; pass < passes; pass++) {
            if (2.0f * r <= 0.0015625f) break;
            fn_8020B190(7, 0, 0, 7, 0);
            WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
            WGL_SetVtxDesc((enum _GXAttr)13, (enum _GXAttrType)0);
            GXSetTevOp(0, 4);
            fn_8020A740(1, 3, 0);
            _GXColor c0 = lbl_8054FFFC;
            AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(z, 1.0f, 1.0f, c0, 0.0f, 0.0f);
            fn_8020A740(1, 6, 0);
            _GXColor c1 = {0, 0, 0, 0};
            AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(z, 1.0f, 1.0f, c1, 0.0f, 0.0f);
            f08->FB_CopyEFB(buf[2], 2, 0, (enum _GXTexFmt)6, 0, 0);
            fn_8021814C(2);
            fn_8033F820(0, 8, 0xC, 8, 0xF);
            fn_8033F8A0(0, 0xD, 0, 0, 1, 1);
            fn_8033F860(0, 4, 7, 7, 7);
            fn_8033F900(0, 0, 0, 0, 1, 1);
            fn_8033FCC0(1, 0, 1, 4);
            fn_8033F820(1, 2, 0xC, 8, 0xF);
            fn_8033F8A0(1, 0xD, 0, 0, 1, 0);
            fn_8033F860(1, 1, 7, 7, 7);
            fn_8033F900(1, 0, 0, 0, 1, 0);
            WGL_SetVtxDesc((enum _GXAttr)13, (enum _GXAttrType)1);
            fn_8020A740(0, 7, 0);
            GXLoadTexObj((char*)f08 + buf[2] * 0x28 + 0x10, 0);
            GXLoadTexObj((char*)f08 + buf[1] * 0x28 + 0x10, 1);
            _GXColor c2 = {0, 0, 0, 0};
            AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c2, -0.5f, -0.5f, 0.5f, 0.5f);
            f08->FB_CopyEFB(buf[1], 2, 1, (enum _GXTexFmt)6, 0, 0);
            fn_8021814C(1);
            GXSetTevOp(0, 3);
            GXLoadTexObj((char*)f08 + buf[0] * 0x28 + 0x10, 0);
            _GXColor c3 = lbl_80550000;
            AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c3, -0.5f, -0.5f, 0.5f, 0.5f);
            WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 4, 5, 5);
            WGL_SetVtxDesc((enum _GXAttr)13, (enum _GXAttrType)1);
            GXSetTevKAlphaSel(0, 0);
            fn_8033F820(0, 8, 0xF, 0xF, 0xF);
            fn_8033F8A0(0, 0, 0, 0, 1, 0);
            fn_8033F860(0, 6, 7, 5, 7);
            fn_8033F900(0, 0xC, 0, 0, 1, 0);
            fn_8020B190(4, 0, 0, 7, 0);
            unsigned char k;
            unsigned long taps;
            switch (f24) {
            case 1:
                taps = 4;
                break;
            case 2:
                taps = 2;
                break;
            case 3:
                if (pass == 2) taps = 2;
                else taps = 1;
                break;
            case 4:
                taps = 1;
                break;
            }
            for (k = 0; k < taps; k++) {
                GXLoadTexObj((char*)f08 + buf[1] * 0x28 + 0x10, 0);
                _GXColor c;
                _GXColor w = lbl_8054FFF0;
                fn_8020A71C(&c, &w);
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c, -r - 0.5f, -0.5f, 0.5f, 0.5f);
                c.a = 0x7F;
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c, -0.5f, r - 0.5f, 0.5f, 0.5f);
                c.a = 0x55;
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c, r - 0.5f, -0.5f, 0.5f, 0.5f);
                c.a = 0x3F;
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c, -0.5f, -r - 0.5f, 0.5f, 0.5f);
                f08->FB_CopyEFB(buf[1], 2, 1, (enum _GXTexFmt)6, 0, 0);
                r *= 0.5f;
                if (2.0f * r < 0.0015625f) break;
            }
            fn_8021814C(1);
            lbl_8054E1C8[0xA9] = 1;
            fn_8033C280(1);
            GXSetTevOp(0, 3);
            fn_8020B190(7, 0, 0, 7, 0);
            WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
            GXLoadTexObj((char*)f08 + buf[1] * 0x28 + 0x10, 0);
            _GXColor c4 = lbl_80550004;
            AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c4, 0.0f, 0.0f, 1.0f, 1.0f);
            fn_8020A740(1, 6, 0);
            GXLoadTexObj((char*)f08 + full[0] * 0x28 + 0x10, 0);
            _GXColor c5 = lbl_80550008;
            AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c5, 0.0f, 0.0f, 1.0f, 1.0f);
            if (pass < passes - 1) {
                f08->FB_CopyEFB(buf[1], 2, 0, (enum _GXTexFmt)6, 0, 0);
                rpass -= rstep;
                r = rpass;
                z = zfar - zstep * (float)(passes - 1 - (pass + 1));
            }
        }
        GXSetCopyFilter(lbl_8054E178->f1AE59, lbl_8054E178->f1AE5A, 1, lbl_8054E178->f1AE72);
        for (i = 0; i < 3; i++) fn_8028797C(f08, buf[i]);
        fn_8028797C(f08, full[0]);
        return;
    }
    if (lbl_8054D24C != 0) {
        unsigned char pass;
        unsigned char i;
        unsigned long passes = f24;
        unsigned char k;
        if (lbl_8054E178->f890 != 0) WGL_SetAlphaUpdate__FUc(1);
        unsigned long buf[2];
        for (i = 0; i < 2; i++) {
            if ((buf[i] = fn_80287638(f08, 1, lbl_8054E178->f5C0, lbl_8054E178->f5C4, 6)) == 0xFFFFFFFF) {
                while (i != 0) {
                    i--;
                    fn_8028797C(f08, buf[i]);
                }
                return;
            }
        }
        unsigned long full[1];
        for (i = 0; i < 1; i++) {
            if ((full[i] = fn_80287638(f08, 0, lbl_8054E178->f5C0, lbl_8054E178->f5C4, 6)) == 0xFFFFFFFF) {
                while (i != 0) {
                    i--;
                    fn_8028797C(f08, full[i]);
                }
                for (i = 0; i < 2; i++) fn_8028797C(f08, buf[i]);
                return;
            }
        }
        unsigned long depth = fn_80287638(f08, 1, f10, f14, 6);
        if (depth == 0xFFFFFFFF) {
            for (i = 0; i < 2; i++) fn_8028797C(f08, buf[i]);
            fn_8028797C(f08, full[0]);
            return;
        }
        float zfar = f1C;
        if (zfar > 0.0f) zfar = -zfar;
        float znear = f18;
        if (znear > 0.0f) znear = -znear;
        zfar = 0.1f * zfar + -0.9f;
        float z = 0.1f * znear + -0.9f;
        if (z > zfar) {
            for (i = 0; i < 2; i++) fn_8028797C(f08, buf[i]);
            fn_8028797C(f08, full[0]);
            fn_8028797C(f08, depth);
            return;
        }
        float zstep = (zfar - z) / (float)passes;
        float r = 2.0f * f20 / (float)f0C;
        if (r > 0.008) r = 0.008f;
        float rpass = r;
        float rstep = (r - 0.0015625f) / (float)(passes - 1);
        if (r <= 0.0015625f) {
            for (i = 0; i < 2; i++) fn_8028797C(f08, buf[i]);
            fn_8028797C(f08, full[0]);
            fn_8028797C(f08, depth);
            return;
        }
        f08->FB_CopyEFB(buf[0], 2, 0, (enum _GXTexFmt)6, 0, 0);
        f08->FB_CopyEFB(full[0], 0, 0, (enum _GXTexFmt)6, 0, 0);
        f08->FB_CopyEFB(depth, 2, 0, (enum _GXTexFmt)0x16, 0, 0);
        AFX_PrepareBlending_Lite__F11_GXColorSrcUl(0, 1);
        fn_8020A740(0, 7, 0);
        GXSetCopyFilter(0, lbl_8054E178->f1AE5A, 0, lbl_8054E178->f1AE72);
        for (pass = 0; pass < passes; pass++) {
            if (2.0f * r <= 0.0015625f) break;
            fn_8020B190(7, 0, 0, 7, 0);
            fn_8021814C(2);
            WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
            unsigned long d = fn_802A61DC(16777215.0f * -z) << 8;
            unsigned long kc = ((d & 0xFF00) << 16) | (((d & 0xFF000000) >> 16) | (d & 0xFF0000));
            GXSetTevSwapModeTable(1, 2, 1, 0, 3);
            fn_80231C6C(0, 0, 1);
            fn_8033FCC0(1, 0, 1, 0xFF);
            AFX_SetTevKColor(0, *(_GXColor*)&kc);
            GXSetTevKAlphaSel(0, 0);
            GXSetTevKColorSel(1, 0xC);
            GXSetTevKAlphaSel(1, 0);
            fn_8033F820(0, 0xF, 0xF, 0xF, 8);
            fn_8033F8A0(0, 0, 0, 0, 1, 0);
            fn_8033F860(0, 7, 7, 7, 6);
            fn_8033F900(0, 0, 0, 0, 1, 0);
            fn_8033F820(1, 0, 0xE, 8, 0xF);
            fn_8033F8A0(1, 0xC, 0, 0, 1, 0);
            fn_8033F860(1, 7, 7, 6, 7);
            fn_8033F900(1, 0xC, 0, 0, 1, 0);
            GXLoadTexObj((char*)f08 + depth * 0x28 + 0x10, 0);
            GXLoadTexObj((char*)f08 + buf[pass != 0] * 0x28 + 0x10, 1);
            if (lbl_8054E178->f890 != 0) WGL_SetColorUpdate__FUc(0);
            _GXColor c2 = {0, 0, 0, 0};
            AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, c2, -0.5f, -0.5f, 0.5f, 0.5f);
            if (lbl_8054E178->f890 != 0) WGL_SetColorUpdate__FUc(1);
            fn_80231C6C(0, 0, 0);
            f08->FB_CopyEFB(buf[1], 2, 1, (enum _GXTexFmt)6, 0, 0);
            fn_8021814C(1);
            GXSetTevOp(0, 3);
            GXLoadTexObj((char*)f08 + buf[0] * 0x28 + 0x10, 0);
            _GXColor c3 = lbl_8055000C;
            AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, c3, -0.5f, -0.5f, 0.5f, 0.5f);
            WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 4, 5, 5);
            WGL_SetVtxDesc((enum _GXAttr)13, (enum _GXAttrType)1);
            GXSetTevKAlphaSel(0, 0);
            fn_8033F820(0, 8, 0xF, 0xF, 0xF);
            fn_8033F8A0(0, 0, 0, 0, 1, 0);
            if (lbl_8054E178->f890 != 0) {
                fn_8033F860(0, 4, 7, 5, 7);
                fn_8033F900(0, 0xE, 0, 0, 1, 0);
            } else {
                fn_8033F860(0, 6, 7, 5, 7);
                fn_8033F900(0, 0xC, 0, 0, 1, 0);
            }
            fn_8020B190(4, 0, 0, 7, 0);
            unsigned long taps;
            switch (f24) {
            case 1:
                taps = 4;
                break;
            case 2:
                taps = 2;
                break;
            case 3:
                if (pass == 2) taps = 2;
                else taps = 1;
                break;
            case 4:
                taps = 1;
                break;
            }
            for (k = 0; k < taps; k++) {
                GXLoadTexObj((char*)f08 + buf[1] * 0x28 + 0x10, 0);
                _GXColor c;
                _GXColor w = lbl_8054FFF4;
                fn_8020A71C(&c, &w);
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, c, -r - 0.5f, -0.5f, 0.5f, 0.5f);
                c.a = 0x7F;
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, c, -0.5f, r - 0.5f, 0.5f, 0.5f);
                c.a = 0x55;
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, c, r - 0.5f, -0.5f, 0.5f, 0.5f);
                c.a = 0x3F;
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, c, -0.5f, -r - 0.5f, 0.5f, 0.5f);
                f08->FB_CopyEFB(buf[1], 2, 1, (enum _GXTexFmt)6, 0, 0);
                r *= 0.5f;
                if (2.0f * r < 0.0015625f) break;
            }
            if (pass < passes - 1) {
                rpass -= rstep;
                r = rpass;
                z = zfar - zstep * (float)(passes - 1 - (pass + 1));
            }
        }
        GXSetCopyFilter(lbl_8054E178->f1AE59, lbl_8054E178->f1AE5A, 1, lbl_8054E178->f1AE72);
        GXSetTevOp(0, 3);
        fn_8020B190(7, 0, 0, 7, 0);
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
        GXLoadTexObj((char*)f08 + buf[1] * 0x28 + 0x10, 0);
        _GXColor c4 = lbl_80550010;
        AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, c4, 0.0f, 0.0f, 1.0f, 1.0f);
        fn_8020A740(1, 6, 0);
        GXLoadTexObj((char*)f08 + full[0] * 0x28 + 0x10, 0);
        _GXColor c5 = lbl_80550014;
        AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c5, 0.0f, 0.0f, 1.0f, 1.0f);
        for (i = 0; i < 2; i++) fn_8028797C(f08, buf[i]);
        fn_8028797C(f08, full[0]);
        fn_8028797C(f08, depth);
        return;
    }
    {
        unsigned char colorUpd;
        unsigned char pass;
        unsigned long passes;
        unsigned char alphaUpd;
        unsigned long buf[2];
        unsigned char i;
        passes = f24;
        alphaUpd = ((unsigned char*)lbl_8054E1C8)[0x131];
        colorUpd = ((unsigned char*)lbl_8054E1C8)[0x130];
        for (i = 0; i < 2; i++) {
            if ((buf[i] = fn_80287638(f08, 0, lbl_8054E178->f5C0, lbl_8054E178->f5C4, 6)) == 0xFFFFFFFF) {
                while (i != 0) {
                    i--;
                    fn_8028797C(f08, buf[i]);
                }
                return;
            }
        }
        float zfar = f1C;
        if (zfar > 0.0f) zfar = -zfar;
        float z = f18;
        if (z > 0.0f) z = -z;
        if (z > zfar) {
            for (i = 0; i < 2; i++) fn_8028797C(f08, buf[i]);
            return;
        }
        float zstep = (zfar - z) / (float)passes;
        float r = 2.0f * f20 / (float)f0C;
        if (r > 0.008) r = 0.008f;
        float rpass = r;
        f08->FB_CopyEFB(buf[0], 0, 0, (enum _GXTexFmt)6, 0, 0);
        AFX_PrepareBlending_Lite__F11_GXColorSrcUl(0, 1);
        GXSetCopyFilter(0, lbl_8054E178->f1AE5A, 0, lbl_8054E178->f1AE72);
        for (pass = 0; pass < passes; pass++) {
            fn_8020B190(7, 0, 0, 7, 0);
            WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 1, 0, 5);
            WGL_SetVtxDesc((enum _GXAttr)13, (enum _GXAttrType)0);
            GXSetTevOp(0, 4);
            fn_8020A740(1, 6, 0);
            _GXColor c1 = {0, 0, 0, 0};
            AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(z, 1.0f, 1.0f, c1, 0.0f, 0.0f);
            f08->FB_CopyEFB(buf[1], 0, 0, (enum _GXTexFmt)6, 0, 0);
            WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 4, 5, 5);
            WGL_SetVtxDesc((enum _GXAttr)13, (enum _GXAttrType)1);
            fn_8020A740(1, 3, 0);
            GXSetTevKAlphaSel(0, 0);
            fn_8033F820(0, 8, 0xF, 0xF, 0xF);
            fn_8033F8A0(0, 0, 0, 0, 1, 0);
            fn_8033F860(0, 6, 7, 5, 7);
            fn_8033F900(0, 0xC, 0, 0, 1, 0);
            fn_8020B190(4, 0, 0, 7, 0);
            fn_8020B248(0);
            while (r > 0.0015625f) {
                GXLoadTexObj((char*)f08 + buf[1] * 0x28 + 0x10, 0);
                _GXColor c;
                _GXColor w = lbl_8054FFF8;
                fn_8020A71C(&c, &w);
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c, -r, 0.0f, 1.0f, 1.0f);
                c.a = 0x7F;
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c, 0.0f, r, 1.0f, 1.0f);
                c.a = 0x55;
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c, r, 0.0f, 1.0f, 1.0f);
                c.a = 0x3F;
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c, 0.0f, -r, 1.0f, 1.0f);
                f08->FB_CopyEFB(buf[1], 0, 0, (enum _GXTexFmt)6, 0, 0);
                r *= 0.5f;
            }
            GXSetTevOp(0, 3);
            fn_8020A740(1, 6, 0);
            GXLoadTexObj((char*)f08 + buf[0] * 0x28 + 0x10, 0);
            _GXColor c5 = lbl_80550018;
            AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(z, 1.0f, 1.0f, c5, 0.0f, 0.0f, 1.0f, 1.0f);
            rpass *= 0.75f;
            z += zstep;
            r = rpass;
        }
        GXSetCopyFilter(lbl_8054E178->f1AE59, lbl_8054E178->f1AE5A, 1, lbl_8054E178->f1AE72);
        for (i = 0; i < 2; i++) fn_8028797C(f08, buf[i]);
        WGL_SetAlphaUpdate__FUc(alphaUpd);
        WGL_SetColorUpdate__FUc(colorUpd);
    }
}

// ---- AFX_S_ColorCorrection (0x80289618): colour filter, contrast, brightness and saturation passes ----
extern "C" void AFX_PrepareBlending_Lite__F11_GXColorSrcUl(long, unsigned long);

struct AFX_S_ColorCorrection : AFX_S {
    char p04[4];
    AFX_S_Buffers* f08;          // 0x08 buffer manager
    char p0C[0x18 - 0x0C];
    float f18;                   // 0x18 saturation
    float f1C;                   // 0x1C contrast
    float f20;                   // 0x20 brightness
    float f24;                   // 0x24 saturation factor
    float f28;                   // 0x28 contrast factor
    float f2C;                   // 0x2C brightness factor
    float f30[3];                // 0x30 filter colour (b, g, r)
    float f3C;                   // 0x3C filter strength
    void Apply();
};

// Colour correction: the float -> unsigned conversion is the runtime helper fn_802A61DC (= __cvt_fp2unsigned), called
// by name so the symbol matches; on PC it is a plain (unsigned long) cast.
void AFX_S_ColorCorrection::Apply() {
    unsigned long idx2;
    unsigned long idx;
    float sat = f18 * f24;
    float bright = f20 * f2C;
    float contrast = f1C * f28;
    _GXColor col = {0xFF, 0xFF, 0xFF, 0xFF};
    if (0.0f != f3C) {
        float c[3];
        _GXColor fc;
        c[0] = f30[0] * f3C;
        if (c[0] > 1.0f) c[0] = 1.0f;
        c[1] = f30[1] * f3C;
        if (c[1] > 1.0f) c[1] = 1.0f;
        c[2] = f30[2] * f3C;
        if (c[2] > 1.0f) c[2] = 1.0f;
        if (c[0] < 0.0f || c[1] < 0.0f || c[2] < 0.0f) {
            float mn;
            if (c[0] < c[1]) {
                mn = c[0];
            } else {
                mn = c[2];
                if (c[1] < c[2]) mn = c[1];
            }
            c[0] -= mn;
            c[1] -= mn;
            c[2] -= mn;
        }
        fc.b = 255.0f * c[0];
        fc.g = 255.0f * c[1];
        fc.r = 255.0f * c[2];
        fc.a = f3C < 1.0f ? (unsigned char)(int)(255.0f * f3C) : (unsigned char)0xFF;
        AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(0, 0, 0, 4, 1, 5);
        AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(0.0f, 1.0f, 1.0f, fc, 0.0f, 0.0f);
    }
    if (1.0f != contrast) {
        idx = fn_80287638(f08, 0, lbl_8054E178->f870, lbl_8054E178->f874, 1);
        if (idx != 0xFFFFFFFF) {
            f08->FB_CopyEFB(idx, 1, 0, (enum _GXTexFmt)0x28, 0, 0);
            AFX_PrepareBlending_Lite__F11_GXColorSrcUl(0, 1);
            fn_8020A740(0, 7, 0);
            contrast -= 1.0f;
            if (contrast < 0.0f) {
                col.a = 255.0f * -contrast;
                WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 4, 5, 5);
                fn_8033F820(0, 8, 0xC, 0xF, 0xF);
                fn_8033F8A0(0, 0, 0, 0, 1, 0);
                fn_8033F860(0, 7, 7, 7, 5);
                fn_8033F900(0, 0, 0, 0, 1, 0);
                GXLoadTexObj((char*)f08 + idx * 0x28 + 0x10, 0);
                AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, col, 0.0f, 0.0f, 1.0f, 1.0f);
            } else {
                col.a = 255.0f * contrast;
                idx2 = fn_80287638(f08, 0, lbl_8054E178->f5C0, lbl_8054E178->f5C4, 6);
                if (idx2 != 0xFFFFFFFF) {
                    f08->FB_CopyEFB(idx2, 0, 0, (enum _GXTexFmt)6, 0, 0);
                    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
                    fn_8021814C(4);
                    fn_8033FCC0(0, 0, 0, 4);
                    fn_8033FCC0(1, 0, 1, 4);
                    fn_8033FCC0(2, 0, 1, 4);
                    fn_8033FCC0(3, 0, 0, 4);
                    fn_8033F820(0, 8, 0xC, 0xF, 0xF);
                    fn_8033F8A0(0, 0, 0, 0, 1, 0);
                    fn_8033F860(0, 7, 7, 7, 5);
                    fn_8033F900(0, 0, 0, 0, 1, 0);
                    fn_8033F820(1, 8, 0xC, 0xF, 0);
                    fn_8033F8A0(1, 1, 0, 0, 1, 0);
                    fn_8033F860(1, 7, 7, 7, 0);
                    fn_8033F900(1, 0, 0, 0, 1, 0);
                    fn_8033F820(2, 0xF, 0, 1, 0xF);
                    fn_8033F8A0(2, 0, 0, 0, 1, 0);
                    fn_8033F860(2, 7, 7, 7, 0);
                    fn_8033F900(2, 0, 0, 0, 1, 0);
                    fn_8033F820(3, 0xF, 0, 0xC, 8);
                    fn_8033F8A0(3, 0, 0, 0, 1, 0);
                    fn_8033F860(3, 7, 7, 7, 0);
                    fn_8033F900(3, 0, 0, 0, 1, 0);
                    GXLoadTexObj((char*)f08 + idx2 * 0x28 + 0x10, 0);
                    GXLoadTexObj((char*)f08 + idx * 0x28 + 0x10, 1);
                    AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, col, 0.0f, 0.0f, 1.0f, 1.0f);
                    fn_8028797C(f08, idx2);
                }
            }
            fn_8028797C(f08, idx);
        }
    }
    AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(0, 0, 0, 4, 4, 5);
    if (1.0f != bright) {
        bright -= 1.0f;
        if (bright > 0.0f) {
            while (bright > 0.0f) {
                unsigned long v = fn_802A61DC(255.0f * bright);
                if (v > 0xFF) v = 0xFF;
                col.r = col.g = col.b = v;
                col.a = 0;
                WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 2, 1, 5);
                AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(0.0f, 1.0f, 1.0f, col, 0.0f, 0.0f);
                bright -= 1.0f;
                if (bright > 2.0f) bright = 2.0f;
            }
        } else {
            float t = -bright;
            if (t > 1.0f) t = 1.0f;
            col.r = col.g = col.b = 0x7F;
            col.a = 255.0f * t;
            WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 4, 5, 5);
            AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(0.0f, 1.0f, 1.0f, col, 0.0f, 0.0f);
        }
    }
    if (1.0f != sat) {
        sat -= 1.0f;
        long neg = 0;
        if (sat < 0.0f) {
            sat = -sat;
            neg = 1;
        }
        if (sat > 1.0f) sat = 1.0f;
        if (neg) {
            WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 3, 0, 5);
            _GXColor w = {0xFF, 0xFF, 0xFF, 0xFF};
            AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(0.0f, 1.0f, 1.0f, w, 0.0f, 0.0f);
        }
        col.r = col.g = col.b = 255.0f * sat;
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 1, 1, 5);
        AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(0.0f, 1.0f, 1.0f, col, 0.0f, 0.0f);
        if (neg) {
            WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 3, 0, 5);
            _GXColor w = {0xFF, 0xFF, 0xFF, 0xFF};
            AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(0.0f, 1.0f, 1.0f, w, 0.0f, 0.0f);
        }
    }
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

void AFX_S_Remanence::Apply() {
    _GXColor col = lbl_80550038;
    unsigned long idx = fn_80287638(f08, 0, lbl_8054E178->f5C0, lbl_8054E178->f5C4, 6);
    if (idx == 0xFFFFFFFF) return;
    GXSetCopyFilter(0, lbl_8054E178->f1AE5A, 0, lbl_8054E178->f1AE72);
    WGL_SetColorUpdate__FUc(1);
    f08->FB_CopyEFB(idx, 0, 0, (enum _GXTexFmt)6, 0, 0);
    AFX_BigBlur__FfUlUl(f1C, 0xFFFFFFFF, f0C);
    AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(0, 1, 0, 3, 1, 4);
    col.a = lbl_8054F1B0 * f18;
    AFX_SetTevKColor(0, col);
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

// ---- AFX_S_GodRay (0x8028A118): radial blur from the light's screen position, faded by its view angle ----
extern "C" float fn_802A2B3C(void* cam);                 // camera vertical fov (radians)
extern "C" float* fn_802A2B8C(void* cam);                // camera view matrix (rows of 0x10 bytes)
extern void* lbl_8054E194;                              // basic camera
extern "C" double tan(double);
extern "C" void fn_8020A71C(_GXColor* dst, const _GXColor* src);   // colour copy
extern "C" void AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(float, float, float, _GXColor, float, float);
extern "C" void AFX_RadialBlur__Fffff(float, float, float, float);
extern "C" void AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(long, unsigned long, unsigned long, long, long, long);
extern "C" void AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(float, float, float, _GXColor, float, float, float, float);

struct AFX_S_GodRay : AFX_S {
    char p04[4];
    AFX_S_Buffers* f08;          // 0x08 buffer manager
    unsigned long f0C;           // 0x0C ray length reference (pixels)
    char p10[8];
    MTH_tt_Vector3 f18;          // 0x18 light direction (world)
    char p24[4];
    float f28;                   // 0x28 ray length
    float f2C;                   // 0x2C intensity (clamped to [0,1] in place)
    float f30;                   // 0x30 alpha factor (clamped locally)
    void Apply();
};

// NONMATCHING: 99.2% register allocation only: `this`/idx and half/sx/sy take swapped GPRs/FPRs (logic verified)
void AFX_S_GodRay::Apply() {
    float sy, half, len, inten, alpha, sx;
    _GXColor col = {0, 0, 0, 0xFF};
    half = 0.5f;
    len = f28 / (half * (float)f0C);
    alpha = f30;
    if (alpha < 0.0f) alpha = 0.0f;
    else if (alpha > 1.0f) alpha = 1.0f;
    inten = f2C;
    if (inten < 0.0f) f2C = 0.0f;
    else if (inten > 1.0f) f2C = 1.0f;
    unsigned long idx = fn_80287638(f08, 0, lbl_8054E178->f5C0, lbl_8054E178->f5C4, 6);
    if (idx == 0xFFFFFFFF) return;
    float fov = fn_802A2B3C(lbl_8054E194);
    fov *= 0.5f;
    sx = 1.0f / (float)tan(fov);
    float* m = fn_802A2B8C(lbl_8054E194);
    MTH_tt_Vector3 v;
    {
        register MTH_tt_Vector3* _o = &v;
        register float* _m = m;
        register MTH_tt_Vector3* _v = &f18;
        register float b, a, g, c, d, e, vz, vxy;
        asm {
            psq_l vxy, 0(_v), 0, 0
            psq_l a, 0(_m), 0, 0
            psq_l vz, 8(_v), 1, 0
            ps_muls0 b, a, vxy
            psq_l a, 0x10(_m), 0, 0
            psq_l c, 0x18(_m), 1, 0
            ps_madds1 d, a, vxy, b
            psq_l a, 0x20(_m), 0, 0
            ps_madds0 b, a, vz, d
            psq_l d, 0x8(_m), 1, 0
            ps_merge00 e, d, c
            psq_st b, 0(_o), 0, 0
            psq_l c, 0x28(_m), 1, 0
            ps_mul d, vxy, e
            ps_mul e, vz, c
            ps_sum0 d, d, c, d
            ps_add g, e, d
            psq_st g, 8(_o), 1, 0
        }
    }
    float s0 = sx;
    sx = s0 * v.x / v.z;
    sy = s0 * v.y / v.z;
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
    float z = v.z;
    len = z * (len * (2.0f + z));
    if (len > 0.0f) {
        f08->FB_CopyEFB(idx, 0, 0, (enum _GXTexFmt)6, 0, 0);
        AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(0, 0, 1, 4, 4, 5);
        AFX_DrawQuad_Screen_Z_NoTex__Ffff8_GXColorff(-0.9999f, 1.0f, 1.0f, col, 0.0f, 0.0f);
        AFX_RadialBlur__Fffff(v.z > 0.0f ? len : -len, half, sx, sy);
        GXLoadTexObj((char*)f08 + idx * 0x28 + 0x10, 0);
        AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(0, 1, 0, 0, 1, 4);
        if (len >= 3.0f) {
            unsigned char a8;
            float fa = 255.0f * inten * alpha;
            if (fa > 255.0f) a8 = 0xFF;
            else a8 = fa;
            _GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
            fn_8020A71C(&col, &white);
            col.a = a8;
            AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, col, 0.0f, 0.0f, 1.0f, 1.0f);
        } else {
            unsigned char a8;
            float fa = alpha * (255.0f * (inten * (len / 3.0f)));
            if (fa > 255.0f) a8 = 0xFF;
            else a8 = fa;
            _GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
            fn_8020A71C(&col, &white);
            col.a = a8;
            AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(0.0f, 1.0f, 1.0f, col, 0.0f, 0.0f, 1.0f, 1.0f);
            AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(0, 1, 0, 0, 4, 1);
            fn_8020A740(1, 3, 0);
            a8 = (alpha * (255.0f * (inten * (1.0f - len / 3.0f))));
            col.a = a8;
            AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(-0.9999f, 1.0f, 1.0f, col, 0.0f, 0.0f, 1.0f, 1.0f);
        }
    } else {
        f08->FB_CopyEFB(idx, 0, 0, (enum _GXTexFmt)6, 0, 0);
        GXLoadTexObj((char*)f08 + idx * 0x28 + 0x10, 0);
        AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(0, 1, 0, 0, 1, 1);
        fn_8020A740(1, 3, 0);
        _GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
        fn_8020A71C(&col, &white);
        AFX_DrawQuad_Screen_Z__Ffff8_GXColorffff(-0.9999f, 1.0f, 1.0f, col, 0.0f, 0.0f, 1.0f, 1.0f);
    }
    AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(0, 1, 0, 3, 1, 0);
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
    unsigned long Slot(unsigned long i) { return f34[i]; }
    void ApplyNoBlur();
    void FB_FreeAll();
};

// ---- AFX_S_Glow::BlurViewport (0x8028A648): 4-tap cross blur, radius halved per pass from min(f44, 0.0125) ----
extern "C" void GXSetTevKColorSel(long stage, long sel);
extern "C" void WGL_SetNumIndStages__FUc(unsigned char n);
extern "C" void PSMTXTrans(float (*m)[4], float x, float y, float z);
extern "C" void GXLoadTexMtxImm(float (*m)[4], long id, long type);
extern _GXColor lbl_80550050;    // 0xFFFFFFFF

void AFX_S_Glow::BlurViewport() {
    float d = f44;
    unsigned long first = 1;
    fn_8021814C(4);
    lbl_8054E1C8[0xA9] = 4;
    fn_8033C280(4);
    WGL_SetNumIndStages__FUc(0);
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
    GXSetTevKAlphaSel(2, 5);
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
    if (d > 0.0125f) d = 0.0125f;
    while (d > 0.0015625f) {
        float m0[3][4];
        float m1[3][4];
        float m2[3][4];
        float m3[3][4];
        PSMTXTrans(m0, d, 0.0f, 0.0f);
        PSMTXTrans(m1, 0.0f, -d, 0.0f);
        PSMTXTrans(m2, -d, 0.0f, 0.0f);
        PSMTXTrans(m3, 0.0f, d, 0.0f);
        GXLoadTexMtxImm(m0, 0x1E, 1);
        GXLoadTexMtxImm(m1, 0x21, 1);
        GXLoadTexMtxImm(m2, 0x24, 1);
        GXLoadTexMtxImm(m3, 0x27, 1);
        f08->FB_CopyEFB_VP(f34[first ? 2 : 1], f18, f1A, f1C, f1E, 2, first == 0, (enum _GXTexFmt)6, 0, 1, 0);
        GXLoadTexObj((char*)f08 + f34[first ? 2 : 1] * 0x28 + 0x10, 0);
        d *= 0.5f;
        if (first == 0 && d <= 0.0015625f) {  // last pass: blend in the unblurred copy
            fn_8021814C(6);
            lbl_8054E1C8[0xA9] = 5;
            fn_8033C280(5);
            GXSetTexCoordGen2(4, 1, 4, 0x3C, 0, 0x7D);
            GXLoadTexObj((char*)f08 + f34[2] * 0x28 + 0x10, 4);
            GXSetTevKAlphaSel(4, 0);
            fn_8033FCC0(4, 4, 4, 0xFF);
            fn_8033F820(4, 8, 0, 0xF, 0xF);
            fn_8033F8A0(4, 0, 0, 0, 1, 2);
            fn_8033F860(4, 4, 0, 6, 7);
            fn_8033F900(4, 0xC, 0, 0, 1, 2);
            fn_8033FCC0(5, 4, 4, 0xFF);
            fn_8033F820(5, 0, 8, 5, 0xF);
            fn_8033F8A0(5, 0, 0, 0, 1, 0);
            fn_8033F860(5, 7, 7, 7, 7);
            fn_8033F900(5, 0, 0, 0, 1, 0);
        }
        _GXColor col = lbl_80550050;
        AFX_DrawQuad_VP_Z__Ffffff8_GXColorff(qx, qy, 0.0f, 1.0f, 1.0f, col, 0.5f * qw, 0.5f * qh);
        first = 0;
    }
}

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

// float -> unsigned char assigned directly (no int temporary): no clrlwi before the stb.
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
    col.a = lbl_8054F1B0 * f40;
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

// ---- AFX_S_Aspi (0x8028B394): "aspiration" distortion; a 448x448 indirect (offset) texture rebuilt once and drawn
// rotating/scaling around the screen point (320, 240) ----
extern "C" float fn_80038438(float x);                  // cos
extern "C" float fn_8003834C(float x);                  // sin (x >= 0)
extern "C" double fn_802B8454(double x);                // log
extern "C" void DCFlushRange(void* p, unsigned long n);
extern "C" void PSMTXIdentity(float (*m)[4]);
extern "C" void PSMTXRotRad(float (*m)[4], char axis, float rad);
extern "C" void PSMTXConcat(float (*a)[4], float (*b)[4], float (*ab)[4]);
extern "C" void PSMTXScale(float (*m)[4], float x, float y, float z);
extern "C" void GXSetIndTexMtx(long id, float (*m)[3], long scale);
extern "C" void GXSetTevIndWarp(long a, long b, long c, long d, long e);
extern "C" void GXSetIndTexOrder(long a, long b, long c);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern unsigned char lbl_8054E19C;   // indirect texture profile (0..3)
extern long lbl_8054E1A0;            // indirect texture built
extern float lbl_8054E1A4;           // rotation x (degrees)
extern float lbl_8054E1A8;           // rotation y (degrees)
extern float lbl_8054E1AC;           // rotation z (degrees), decremented by lbl_8054E1BC each frame
extern float lbl_8054E1B0;           // translation
extern float lbl_8054E1B4;
extern float lbl_8054E1B8;
extern float lbl_8054E1BC;           // z rotation speed
extern unsigned long lbl_8054E1C0;   // frame counter (pulse)
extern float lbl_8054D250;           // UpdateIndirectTex arguments (unused by it)
extern float lbl_8054D254;
extern float lbl_8054D258;
extern float lbl_8054D25C;
extern unsigned char lbl_8054D260;   // offset strength (0x7F)

struct AFX_S_Aspi : AFX_S {
    char p04[4];
    AFX_S_Buffers* f08;          // 0x08 buffer manager
    char p0C[4];
    unsigned long f10;           // 0x10 screen width
    unsigned long f14;           // 0x14 screen height
    char p18[8];
    unsigned short f20;          // 0x20 indirect texture size
    unsigned short f22;          // 0x22
    unsigned char* f24;          // 0x24 indirect texture texels (IA8: dx, dy)
    unsigned short f28;          // 0x28 centre x
    unsigned short f2A;          // 0x2A centre y
    char p2C[4];
    unsigned long f30;           // 0x30 indirect texture slot (-1 = none)
    void UpdateIndirectTex(float, float, float, float, unsigned char strength);
};

// NONMATCHING: 98.3% register allocation only (c/cin GPRs and the float constant/`a` registers; logic verified)
void AFX_S_Aspi::UpdateIndirectTex(float, float, float, float, unsigned char strength) {
    unsigned long c; unsigned long n; long cin; unsigned long inner; unsigned long bx, by, i, j, x, y; unsigned char* p;
    register float c05, c3;
    float a;
    c = (unsigned short)(f20 >> 1);
    n = (unsigned long)f20 >> 2;
    cin = c - 0x40;
    inner = 0x40;
    p = f24;
    for (by = 0; by < n; by++) {
        for (bx = 0; bx < n; bx++) {
            for (j = 0; j < 4; j++) {
                y = j + by * 4;
                for (i = 0; i < 4; i++) {
                    x = i + bx * 4;
                    if (x == c && y == c) {
                        p += 2;
                        continue;
                    }
                    float dx = (float)x - (float)c;
                    float dy = (float)y - (float)c;
                    float d2 = dx * dx + dy * dy;
                    float dist;
                    if (d2 > 0.0f) {
                        register float x2 = d2;
                        register float r, t, d;
                        c05 = 0.5f;
                        c3 = 3.0f;
                        asm {
                            frsqrte r, x2
                            fmuls t, r, r
                            fmuls r, r, c05
                            fnmsubs t, t, x2, c3
                            fmuls r, t, r
                            fmuls d, x2, r
                        }
                        dist = d;
                    } else {
                        dist = 0.0f;
                    }
                    if (dist > (float)c) {
                        p[1] = 0x80;
                        p[0] = 0x80;
                        p += 2;
                        continue;
                    }
                    float nx = dx / dist;
                    float ny = dy / dist;
                    float k;
                    switch (lbl_8054E19C) {
                    case 0:
                        k = 0.1f * (0.5f * (1.0f - fn_80038438(3.1415927f * (2.0f * dist) / (float)c)));
                        break;
                    case 1:
                        k = fn_80038438(3.1415927f * (4.0f * dist) / (float)c);
                        break;
                    case 2: {
                        a = (float)fn_802B8454(0.1f * (float)c + 1.0f) / (10.0f + (float)c);
                        k = -10.0f * ((float)fn_802B8454(0.1f * dist + 1.0f) / (10.0f + dist) - a);
                        if (k > 0.0f) k = -k;
                        break;
                    }
                    case 3:
                        if (dist > (float)inner) {
                            a = (float)fn_802B8454(0.1f * (float)cin + 1.0f) /
                                      (10.0f + (float)cin);
                            k = -10.0f * ((float)fn_802B8454(0.1f * (dist - (float)inner) + 1.0f) /
                                              (10.0f + (dist - (float)inner)) - a);
                        } else {
                            k = 0.1f * (0.5f * (1.0f - fn_80038438(3.1415927f * (2.0f * dist) / (float)inner)));
                        }
                        break;
                    default: {
                        a = (float)fn_802B8454(0.1f * (float)c + 1.0f) / (10.0f + (float)c);
                        k = -10.0f * ((float)fn_802B8454(0.1f * dist + 1.0f) / (10.0f + dist) - a);
                        break;
                    }
                    }
                    long ox = k * ((float)strength * nx);
                    long oy = k * ((float)strength * ny);
                    if (x < f20 && y < f20) {
                        p[0] = (unsigned char)(ox + 0x80);
                        p[1] = (unsigned char)(oy + 0x80);
                    }
                    p += 2;
                }
            }
        }
    }
    DCFlushRange(f24, f20 * f20 * 2);
}

// AFX_S_Aspi::Apply
// NONMATCHING: 98.0% the target keeps separate `li` copies of 0x140/0xF0 for the stores and the float conversions
// (8 bytes larger); everything else is register allocation (logic verified)
extern "C" void fn_8028B8C4(AFX_S_Aspi* self) {
    unsigned long sz = 0x1C0;
    unsigned long cx = 0x140;
    unsigned long cy = 0xF0;
    float x, y, w, h;
    float m[2][3] = {0};
    w = 2.0f * (float)sz / (float)self->f10;
    h = 2.0f * (float)sz / (float)self->f14;
    x = 2.0f * ((float)cx / (float)self->f10 - 0.5f);
    y = 2.0f * ((float)cy / (float)self->f14 - 0.5f);
    self->f20 = sz;
    self->f22 = 0;
    self->f28 = cx;
    self->f2A = cy;
    unsigned long idx = fn_80287638(self->f08, 0, 0x1C0, 0x1C0, 6);
    if (idx == 0xFFFFFFFF) return;
    if (self->f30 == 0xFFFFFFFF) {
        self->f30 = fn_80287638(self->f08, 0, 0x1C0, 0x1C0, 3);
        if (self->f30 == 0xFFFFFFFF) {
            fn_8028797C(self->f08, idx);
            return;
        }
        self->f24 = *(unsigned char**)((char*)self->f08 + self->f30 * 0x28 + 0x34);
    }
    if (lbl_8054E1A0 == 0) {
        self->UpdateIndirectTex(lbl_8054D250, lbl_8054D254, lbl_8054D258, lbl_8054D25C, lbl_8054D260);
        lbl_8054E1A0++;
    }
    self->f08->FB_CopyEFB_VP(idx, 0x60, 0x10, 0x1C0, 0x1C0, 0, 0, (enum _GXTexFmt)6, 0, 0, 0);
    AFX_PrepareBlending__F11_GXColorSrcUlUl10_GXTevMode14_GXBlendFactor14_GXBlendFactor(0, 1, 0, 3, 1, 0);
    fn_8021814C(1);
    WGL_SetNumIndStages__FUc(1);
    lbl_8054E1C8[0xA9] = 1;
    fn_8033C280(1);
    WGL_SetNumChans(0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetIndTexOrder(0, 0, 1);
    GXSetTevIndWarp(0, 0, 1, 0, 1);
    float a = 3.1415927f * (float)lbl_8054E1C0++ / 15.0f;
    float s;
    if (a < 0.0f) s = -fn_8003834C(-a);
    else s = fn_8003834C(a);
    float scale = 0.5f * (s - 1.0f);
    lbl_8054E1AC = lbl_8054E1AC - lbl_8054E1BC;
    if (0.0f == lbl_8054E1AC) lbl_8054E1AC = -1.0f;
    float r[3][4];
    float mt[3][4];
    PSMTXIdentity(mt);
    PSMTXRotRad(r, 'x', 0.017453292f * lbl_8054E1A4);
    PSMTXConcat(r, mt, mt);
    PSMTXRotRad(r, 'y', 0.017453292f * lbl_8054E1A8);
    PSMTXConcat(r, mt, mt);
    PSMTXRotRad(r, 'z', 0.017453292f * lbl_8054E1AC);
    PSMTXConcat(r, mt, mt);
    PSMTXTrans(r, lbl_8054E1B0, lbl_8054E1B4, lbl_8054E1B8);
    PSMTXConcat(r, mt, mt);
    PSMTXScale(r, scale, scale, scale);
    PSMTXConcat(r, mt, mt);
    m[0][0] = mt[0][0];
    m[0][1] = mt[0][1];
    m[0][2] = 0.0f;
    m[1][0] = mt[1][0];
    m[1][1] = mt[1][1];
    m[1][2] = 0.0f;
    GXSetIndTexMtx(1, m, 1);
    GXLoadTexObj((char*)self->f08 + idx * 0x28 + 0x10, 0);
    GXLoadTexObj((char*)self->f08 + self->f30 * 0x28 + 0x10, 1);
    _GXColor col = {0, 0, 0, 0};
    AFX_DrawQuad_VP_Z__Ffffff8_GXColorff(x - 0.5f * w, y - 0.5f * h, 0.0f, 1.0f, 1.0f, col, w, h);
    WGL_SetNumIndStages__FUc(0);
    memset_generic(m, 0, 0x18);
    GXSetIndTexMtx(1, m, 1);
    fn_8028797C(self->f08, idx);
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

// `float m[2][3] = {0}` declared after the two products gives the target stw/stwu zeroing loop; the scale product is
// accumulated in place (`k *= ...`) with the constant read from the shared float pool (a literal gives `fmuls` operands
// in the other order).
extern float lbl_8054F1B4;       // 0.00390625f
void AFX_S_Refraction::Apply() {
    GXInvalidateTexAll();
    float k = f44;
    float ratio = k * ((float)f10 / (float)f14);
    k *= ((float)f10 * lbl_8054F1B4);
    float m[2][3] = {0};
    m[0][1] = k;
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
extern "C" void fn_8028797C(AFX_S_Buffers* mgr, unsigned long idx) {
    unsigned short* g;   // declared first: this gives the target's add order (entry address before group address)
    if (idx >= 8) return;
    unsigned short gi = (unsigned short)(idx >> 2);
    unsigned short* e = (unsigned short*)((char*)mgr + idx * 0x28);
    g = (unsigned short*)((char*)mgr + gi * 8);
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
