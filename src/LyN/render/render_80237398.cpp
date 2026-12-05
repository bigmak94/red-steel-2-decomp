// WGL_material_MultiLevelNfo TEV colour-component table and VTX colour TEV setup at 0x80237398-0x80237B30
// (packet D0131).
#include "LyN/lyn.h"

enum _GXTevColorArg { _GXTevColorArg_ };
enum _GXTevAlphaArg { _GXTevAlphaArg_ };
enum _GXChannelID { _GXChannelID_ };
enum _GXTevKColorSel { _GXTevKColorSel_ };
enum _GXTevKAlphaSel { _GXTevKAlphaSel_ };

extern void* lbl_8054E178;                 // K3D render root
extern unsigned char lbl_8054D1E8[8];      // 8 colour codes searched first
extern unsigned long lbl_8042C1E0[16];     // 16 slot values (copied to a local by KColorComponentSet)
extern float lbl_8054F1B0;                 // float scale
extern float lbl_8054F0DC;                 // float bias

extern "C" void GXSetTevKColorSel(long stage, long sel);
extern "C" void GXSetTevKAlphaSel(long stage, long sel);
extern "C" void fn_8033FCC0(long a, long b, long c, long d);
extern "C" void fn_8033F820(long a, long b, long c, long d, long e);
extern "C" void fn_8033F860(long a, long b, long c, long d, long e);
extern "C" void fn_8033F8A0(long a, long b, long c, long d, long e, long f);
extern "C" void fn_8033F900(long a, long b, long c, long d, long e, long f);

#define ROOT_PTR(off) (*(void**)((char*)lbl_8054E178 + (off)))

struct WGL_material_MultiLevelNfo {        // 0xC0 bytes: TEV stage state
    unsigned long stage;                   // +0x00 next TEV stage id
    char p04[0x4c];
    unsigned long f50;                     // +0x50 KColor selector
    unsigned long f54;                     // +0x54 KAlpha selector
    char p58[4];
    unsigned char colComp[16];             // +0x5C packed colour components (4 per nibble group)
    unsigned short h6c;                    // +0x6C slot bitmask
    unsigned short h6e;                    // +0x6E second bitmask
    char p70[0xb0 - 0x70];
    unsigned long mode;                    // +0xB0 colour mode (0 = off)
    char pb4[0xc0 - 0xb4];

    long KColorComponentFind(unsigned long* out, unsigned char c);
    void KColorComponentSet(unsigned long* out, unsigned char c);
    void KColorSet(_GXTevKColorSel& a, _GXTevKAlphaSel& b, unsigned long c, bool d);
};

struct WGL_VisInst_ {                      // root + 0x42c
    char p0[0x38];
    unsigned long mode;                    // +0x38
};

struct WGL_ColRoot_ {                      // root + 0x430
    char p0[0x10c];
    float f10c;
    float f110;
    unsigned long f114;
    float f118;
};

void WGL_VTXColorOneTEV(WGL_material_MultiLevelNfo& nfo, long idx, _GXTevColorArg ca, _GXTevAlphaArg a1,
                        _GXTevAlphaArg a2, _GXTevAlphaArg a3, _GXTevAlphaArg a4, _GXChannelID ch);

// NONMATCHING: 99.6% search loop: branch/register layout differs slightly
long WGL_material_MultiLevelNfo::KColorComponentFind(unsigned long* out, unsigned char c) {
    for (long i = 0; i < 8; i++) {
        if (c == lbl_8054D1E8[i]) {
            *out = i;
            return 1;
        }
    }
    for (long k = 0; k < 4; k++) {
        long sh = k * 4;
        if ((h6c & (1UL << sh)) && (((h6e == 0) ? 1UL : 0UL) & (1UL << sh)) && c == colComp[sh + 3]) {
            *out = k + 0x1c;
            return 1;
        }
        if ((h6c & (2UL << sh)) && (((h6e == 0) ? 1UL : 0UL) & (2UL << sh)) && c == colComp[sh + 2]) {
            *out = k + 0x18;
            return 1;
        }
        if ((h6c & (4UL << sh)) && (((h6e == 0) ? 1UL : 0UL) & (4UL << sh)) && c == colComp[sh + 1]) {
            *out = k + 0x14;
            return 1;
        }
        if ((h6c & (8UL << sh)) && (((h6e == 0) ? 1UL : 0UL) & (8UL << sh)) && c == colComp[sh]) {
            *out = k + 0x10;
            return 1;
        }
    }
    return 0;
}

// NONMATCHING: 98.7% register allocation around the GX calls
long WGL_InstanceVTXColorTEVSetting(WGL_material_MultiLevelNfo& nfo, _GXChannelID& ch, _GXTevColorArg& ca,
                                    _GXTevAlphaArg& aa) {
    WGL_VisInst_* vi = (WGL_VisInst_*)ROOT_PTR(0x42c);
    if (vi == 0) return 0;
    if (vi->mode == 1) return 0;
    nfo.f50 = 0;
    nfo.f54 = 0;
    nfo.KColorSet((_GXTevKColorSel&)nfo.f50, (_GXTevKAlphaSel&)nfo.f54, 0xffffffff, true);
    GXSetTevKColorSel(nfo.stage, nfo.f50);
    GXSetTevKAlphaSel(nfo.stage, nfo.f54);
    fn_8033FCC0(nfo.stage, 0xff, 0xff, (long)ch);
    fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 1);
    fn_8033F900(nfo.stage, 0, 0, 0, 1, 1);
    if (vi->mode == 2) {
        fn_8033F820(nfo.stage, 0xf, (long)ca, 0xe, 0xf);
        fn_8033F860(nfo.stage, 7, (long)aa, 6, 7);
    } else {
        fn_8033F820(nfo.stage, 0xf, (long)ca, 0xc, 0xe);
        fn_8033F860(nfo.stage, 7, 7, 7, 6);
    }
    nfo.stage = nfo.stage + 1;
    ca = (_GXTevColorArg)2;
    aa = (_GXTevAlphaArg)1;
    return 1;
}

// NONMATCHING: 91.5% float-to-int temporaries and case 3 scheduling
void WGL_VTXColorTEVSetting(WGL_material_MultiLevelNfo& nfo, _GXChannelID& ch, _GXTevColorArg& ca,
                            _GXTevAlphaArg& aa) {
    if (nfo.mode == 0) return;
    WGL_ColRoot_* cr = (WGL_ColRoot_*)ROOT_PTR(0x430);
    long v118 = (long)(lbl_8054F1B0 * cr->f118 + lbl_8054F0DC);
    long v10c = (long)(lbl_8054F1B0 * cr->f10c + lbl_8054F0DC);
    long v110 = (long)(lbl_8054F1B0 * cr->f110 + lbl_8054F0DC);
    long valid = 1;
    unsigned long kc = 7;
    nfo.f54 = 0;
    if (v118 != 0) {
        nfo.KColorComponentSet(&nfo.f54, (unsigned char)v118);
        kc = 6;
        GXSetTevKAlphaSel(nfo.stage, nfo.f54);
    }
    switch (nfo.mode) {
    case 1:
        if (cr->f114 != 0) v110 = v10c;
        WGL_VTXColorOneTEV(nfo, v110, (_GXTevColorArg)0xf, (_GXTevAlphaArg)5, (_GXTevAlphaArg)7,
                           (_GXTevAlphaArg)kc, (_GXTevAlphaArg)7, (_GXChannelID)4);
        break;
    case 2:
        WGL_VTXColorOneTEV(nfo, v110, (_GXTevColorArg)0xf, (_GXTevAlphaArg)7, (_GXTevAlphaArg)5,
                           (_GXTevAlphaArg)kc, (_GXTevAlphaArg)7, (_GXChannelID)4);
        break;
    case 3:
        WGL_VTXColorOneTEV(nfo, v10c, (_GXTevColorArg)0xf, (_GXTevAlphaArg)7, (_GXTevAlphaArg)7,
                           (_GXTevAlphaArg)7, (_GXTevAlphaArg)5, (_GXChannelID)4);
        if (v118 != 0) GXSetTevKAlphaSel(nfo.stage, nfo.f54);
        WGL_VTXColorOneTEV(nfo, v110, (_GXTevColorArg)2, (_GXTevAlphaArg)1, (_GXTevAlphaArg)5,
                           (_GXTevAlphaArg)kc, (_GXTevAlphaArg)7, (_GXChannelID)5);
        break;
    default:
        valid = 0;
        break;
    }
    ch = (_GXChannelID)0xff;
    if (valid) {
        ca = (_GXTevColorArg)2;
        aa = (_GXTevAlphaArg)1;
    } else {
        ca = (_GXTevColorArg)0xf;
        aa = (_GXTevAlphaArg)7;
    }
}

// NONMATCHING: 87.0% table copy and mode-search chain codegen
void WGL_material_MultiLevelNfo::KColorComponentSet(unsigned long* out, unsigned char c) {
    if (KColorComponentFind(out, c)) return;
    unsigned long tbl[16];
    for (long i = 0; i < 8; i++) {
        tbl[2 * i] = lbl_8042C1E0[2 * i];
        tbl[2 * i + 1] = lbl_8042C1E0[2 * i + 1];
    }
    long f = h6c;
    long s = 0;
    if ((f & 0x0e) != 0 && (f & 0x0e) != 0x0e) {
        s = 1;
    } else if ((f & 0xe0) != 0 && (f & 0xe0) != 0xe0) {
        s = 5;
    } else if ((f & 0xe00) != 0 && (f & 0xe00) != 0xe00) {
        s = 9;
    } else if ((f & 0xe000) != 0 && (f & 0xe000) != 0xe000) {
        s = 0xd;
    } else if ((f & 1) == 0) {
        s = 0;
    } else if ((f & 0x10) == 0) {
        s = 4;
    } else if ((f & 0x100) == 0) {
        s = 8;
    } else if ((f & 0x1000) == 0) {
        s = 0xc;
    }
    while ((f >> s) & 1) s++;
    colComp[(s & ~3) + (3 - (s & 3))] = c;
    *out = tbl[s];
    h6c = (unsigned short)(h6c | (1 << s));
}

// NONMATCHING: 96.2% GX call order and stage bookkeeping
void WGL_VTXColorOneTEV(WGL_material_MultiLevelNfo& nfo, long idx, _GXTevColorArg ca, _GXTevAlphaArg a1,
                        _GXTevAlphaArg a2, _GXTevAlphaArg a3, _GXTevAlphaArg a4, _GXChannelID ch) {
    long stage = nfo.stage;
    long sel = 0xf;
    nfo.f50 = 0;
    if (idx != 0) {
        nfo.KColorComponentSet(&nfo.f50, (unsigned char)idx);
        sel = 0xe;
        GXSetTevKColorSel(stage, nfo.f50);
    }
    fn_8033FCC0(stage, 0xff, 0xff, (long)ch);
    fn_8033F8A0(stage, 0, 0, 0, 1, 1);
    fn_8033F900(stage, 0, 0, 0, 1, 1);
    fn_8033F820(stage, 0xf, 0xa, sel, (long)ca);
    fn_8033F860(stage, (long)a1, (long)a2, (long)a3, (long)a4);
    nfo.stage = nfo.stage + 1;
}

// ---------------------------------------------------------------------------------------------------------------
// Fog / water / cartoon level setup (0x80239160-0x8023CF88)
// ---------------------------------------------------------------------------------------------------------------

extern "C" void fn_80340080(void* p);
extern "C" void fn_8020A71C(void* dst, void* src);
extern "C" void fn_8020C3A4();
extern "C" void fn_8033DDE0(void* obj, void* out);
extern "C" void fn_8033DE70(long a, void* p);
extern "C" void GXInitLightColor(void* lt, void* color);
extern "C" void GXLoadLightObjImm(void* lt, unsigned long id);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void PSMTXIdentity(float (*m)[4]);
extern "C" unsigned long GXGetTexBufferSize(unsigned short w, unsigned short h, unsigned long fmt, unsigned char mip,
                                            unsigned char lod);

extern void* lbl_8054E1C8;                 // render state block
extern unsigned long lbl_8054E10C;         // light count
extern unsigned long lbl_8054FE78;         // fog colour word (cartoon/water fog)
extern float lbl_8054FE90;                 // luminance weights
extern float lbl_8054FE94;
extern float lbl_8054FE98;
extern double lbl_8054F058;                // 2^52 (int to float trick)
extern float lbl_8054F078;                 // 1.0f
extern float lbl_8054F060;                 // 0.0f
extern float lbl_8054F1B0;

enum K3D_RS_AlphaBlend { K3D_RS_AlphaBlend_ };
struct _GXColor { unsigned char r, g, b, a; };
extern "C" void WGL_SetFogColor__F8_GXColor(_GXColor c);
struct K3D_material_tt_UVParams;
extern "C" void WGL_ComputeUVMtx__FRA3_A4_fPC24K3D_material_tt_UVParamsff(float (&m)[3][4],
                                                                          const K3D_material_tt_UVParams* p, float a,
                                                                          float b);

struct K3D_S {
    char p0[0x5bc];
    unsigned long state;                   // +0x5BC fog state
    void RSFog(K3D_RS_AlphaBlend mode);
};

struct K3D_SF {
    void TexConvertRGBATileToUntile(void* dst, const void* src, unsigned short a, unsigned short b);
    void TexConvertRGBAUntileToTile(void* dst, const void* src, unsigned short a, unsigned short b);
};

struct K3D_material_WiiWater {
    void StartLevel();
    void StartLevelForWaterTexture();
    void StartLevelForRefraction();
    void StartLevelForFakeShininess();
};

struct K3D_material_WiiMultiTex {
    void EndLevel();
};

struct K3D_material_WiiCartoon {
    char p0[0x2c];
    unsigned long arr2c[8];                // +0x2C per-light colour words
    unsigned long f4c;                     // +0x4C
    void ComputeLightsColorsForCartoon(unsigned long v);
    void EndLevel();
};

// Not attempted: StartLevelForWaterTexture__21K3D_material_WiiWaterFv at 0x80237B30 (5680 bytes).
// NONMATCHING: 88.9% fog-colour block layout and stack temporaries
void K3D_S::RSFog(K3D_RS_AlphaBlend mode) {
    unsigned long st = state;
    if ((st & 1) == 0) return;
    switch ((unsigned long)mode) {
    case 0: case 1: case 2: case 3: case 4: case 7: case 8: case 9: case 10: case 14: {
        if (st == 1) return;
        state = 1;
        unsigned long c8 = *(unsigned long*)((char*)this + 0x1AE0C);
        char* R = (char*)lbl_8054E1C8;
        if (*(unsigned long*)(R + 0x1d4) == c8 && *(unsigned long*)R == 0) return;
        unsigned long c12 = c8;
        fn_80340080(&c12);
        fn_8020A71C(R + 0x1d4, &c8);
        return;
    }
    case 5: case 6: case 16: case 17: {
        if (st == 3) return;
        state = 3;
        _GXColor black;
        black.r = 0; black.g = 0; black.b = 0; black.a = 0;
        WGL_SetFogColor__F8_GXColor(black);
        return;
    }
    case 11: {
        if (st == 5) return;
        state = 5;
        _GXColor c;
        *(unsigned long*)&c = lbl_8054FE78;
        WGL_SetFogColor__F8_GXColor(c);
        return;
    }
    default:
        return;
    }
}

// Not attempted: StartLevelForRefraction at 0x8023924C (1208 bytes) and StartLevelForFakeShininess at 0x80239704 (1552 bytes).
// NONMATCHING: 68.6% switch layout and fn_8020C3A4 call order
void K3D_material_WiiWater::StartLevel() {
    char* root = (char*)lbl_8054E178;
    char* m = *(char**)(root + 0x11c);
    fn_8020C3A4();
    unsigned long mode = *(unsigned long*)(m + 0x68);
    if (mode == 0) {
        StartLevelForWaterTexture();
    } else if (mode == 1) {
        StartLevelForRefraction();
    } else if (mode == 2) {
        StartLevelForFakeShininess();
    }
}

// NONMATCHING: 98.8% tail-call wrapper, register copies only
extern "C" void fn_80239D88(void* unused, void* a, const void* b, unsigned long c, unsigned long d) {
    ((K3D_SF*)lbl_8054E178)->TexConvertRGBATileToUntile(a, b, (unsigned short)c, (unsigned short)d);
}

// NONMATCHING: 95.9% register allocation and size computation
extern "C" void fn_80239D98(void* unused, unsigned char* desc, const void* src, unsigned long lod, unsigned long a7,
                            unsigned long a8) {
    unsigned long w = (unsigned short)(*(unsigned short*)(desc + 0xe) + 1);
    unsigned long h = (unsigned short)(*(unsigned short*)(desc + 0x10) + 1);
    unsigned long size = GXGetTexBufferSize((unsigned short)w, (unsigned short)h, 6, 1, (unsigned char)lod);
    unsigned char* dst = *(unsigned char**)(desc + 4) + ((size >> 2) << 2);
    ((K3D_SF*)lbl_8054E178)->TexConvertRGBAUntileToTile(dst, src, (unsigned short)a7, (unsigned short)a8);
}

// NONMATCHING: 86.9% UV matrix copy order and stack layout
extern "C" void fn_80239E18(void* unused, float* out, const K3D_material_tt_UVParams* uvp) {
    float m[3][4];
    PSMTXIdentity(m);
    WGL_ComputeUVMtx__FRA3_A4_fPC24K3D_material_tt_UVParamsff(m, uvp, lbl_8054F060, lbl_8054F060);
    out[0] = m[0][0];
    out[1] = m[1][0];
    out[2] = m[2][0];
    out[3] = lbl_8054F078;
    out[4] = m[0][1];
    out[5] = m[1][1];
    out[6] = m[2][1];
    out[7] = lbl_8054F078;
    out[8] = m[0][2];
    out[9] = m[1][2];
    out[10] = m[2][2];
    out[11] = lbl_8054F078;
    out[12] = m[0][3];
    out[13] = m[1][3];
    out[14] = m[2][3];
    out[15] = lbl_8054F078;
}

// NONMATCHING: 61.6% float/int conversion trick (lfd 2^52) not reproduced
void K3D_material_WiiCartoon::ComputeLightsColorsForCartoon(unsigned long v) {
    unsigned long i = 0;
    for (unsigned long off = 0; i < lbl_8054E10C; i++, off += 0x40) {
        unsigned char tmp[4];
        char* obj = (char*)lbl_8054E178 + 0x1B0C0 + off;
        fn_8033DDE0(obj, tmp);
        memcpy((char*)this + 0x2c + i * 4, tmp, 4);
        unsigned char r = tmp[0], g = tmp[1], b = tmp[2];
        float fg = (float)(unsigned long)g;
        float fr = (float)(unsigned long)r;
        float fb = (float)(unsigned long)b;
        float lum = lbl_8054FE94 * fr + lbl_8054FE98 * fg + lbl_8054FE90 * fb;
        unsigned char cv = (unsigned char)((long)lum + 0x10);
        unsigned char col[4] = {cv, 0, 0, 0};
        GXInitLightColor(obj, col);
        GXLoadLightObjImm(obj, 1UL << i);
    }
    f4c = v;
    float s = lbl_8054F1B0 * *(float*)((char*)lbl_8054E178 + 0xb8);
    unsigned char lv = (unsigned char)(long)s;
    unsigned char col8[4] = {lv, 0, 0, 0};
    fn_8033DE70(4, col8);
}

// Not attempted: StartLevelBasic__23K3D_material_WiiCartoonFv at 0x8023A0C8 (11792 bytes).
// NONMATCHING: 80.9% light loop codegen and colour temporary
void K3D_material_WiiCartoon::EndLevel() {
    ((K3D_material_WiiMultiTex*)this)->EndLevel();
    unsigned long i = 0;
    for (unsigned long off = 0; i < lbl_8054E10C; i++, off += 0x40) {
        unsigned long tmp = arr2c[i];
        char* obj = (char*)lbl_8054E178 + 0x1B0C0 + off;
        GXInitLightColor(obj, &tmp);
        GXLoadLightObjImm(obj, 1UL << i);
    }
    unsigned long t = f4c;
    fn_8033DE70(4, &t);
}

// Not attempted: fn_8023CF8C at 0x8023CF8C (17788 bytes, R4 hint K3D_material_WiiCartoonMultiTex::StartLevelBasic).
