// WGL_material_MultiLevelNfo TEV colour-component table and VTX colour TEV setup at 0x80237398-0x80237B30
// (packet D0131).
#include "LyN/lyn.h"

enum _GXTevColorArg { _GXTevColorArg_ };
enum _GXTevAlphaArg { _GXTevAlphaArg_ };
enum _GXChannelID { _GXChannelID_ };
enum _GXTevKColorSel { _GXTevKColorSel_ };
enum _GXTevKAlphaSel { _GXTevKAlphaSel_ };
enum _GXTevColorChan { _GXTevColorChan_ };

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

struct WGL_material_MultiLevelNfo {        // 0xC0 bytes: TEV stage state (one lives at K3D_S + 0x1B000)
    unsigned long stage;                   // +0x00 next TEV stage id
    unsigned long f04;                     // +0x04 texgen counter
    unsigned long f08;                     // +0x08 sampler counter
    unsigned long f0c;                     // +0x0C indirect stage counter
    unsigned long f10;                     // +0x10 flags
    unsigned long f14;                     // +0x14
    unsigned long f18;                     // +0x18
    unsigned long f1c;                     // +0x1C
    unsigned long f20;                     // +0x20 light-map pass
    unsigned long f24;                     // +0x24
    unsigned long c28;                     // +0x28 colour (RGBA word)
    unsigned long f2c;                     // +0x2C current channel (_GXChannelID)
    unsigned long f30;                     // +0x30 current colour arg (_GXTevColorArg)
    unsigned long f34;                     // +0x34 current alpha arg (_GXTevAlphaArg)
    unsigned long f38;                     // +0x38 texcoord of the second texture
    unsigned long f3c;                     // +0x3C sampler of the second texture
    unsigned long f40;                     // +0x40 light-map texcoord
    unsigned long f44;                     // +0x44 light-map sampler
    unsigned long f48;                     // +0x48
    unsigned long f4c;                     // +0x4C swap mode
    unsigned long f50;                     // +0x50 KColor selector
    unsigned long f54;                     // +0x54 KAlpha selector
    unsigned long f58;                     // +0x58 depth-dark texcoord
    union {
        unsigned char colComp[16];         // +0x5C packed colour components (4 per nibble group)
        unsigned long kcol[4];             // +0x5C the 4 TEV K colours
    };
    unsigned short h6c;                    // +0x6C slot bitmask
    unsigned short h6e;                    // +0x6E second bitmask
    unsigned long f70[4];                  // +0x70 texcoord per level
    unsigned long f80[4];                  // +0x80 manual texcoord scale per level
    unsigned long f90[4];                  // +0x90
    char pa0[0xac - 0xa0];
    long fac;                              // +0xAC blend mode copy
    long mode;                             // +0xB0 colour mode (0 = off)
    char pb4[0xc0 - 0xb4];

    long KColorComponentFind(unsigned long* out, unsigned char c);
    void KColorComponentSet(unsigned long* out, unsigned char c);
    void KColorSet(_GXTevKColorSel& a, _GXTevKAlphaSel& b, unsigned long c, bool d);
    void KColorSetC(_GXTevKColorSel& a, unsigned long c);
    long GetSwapModeTable(enum _GXTevColorChan chan, unsigned long arg2);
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

// NONMATCHING: 93.0% float-to-int temporaries and case 3 scheduling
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

// NONMATCHING: 90.5% table copy (pointer-biased) and mode-search chain codegen
void WGL_material_MultiLevelNfo::KColorComponentSet(unsigned long* out, unsigned char c) {
    if (KColorComponentFind(out, c)) return;
    unsigned long tbl[16];
unsigned long* sp = lbl_8042C1E0 - 1;
    unsigned long* dp = tbl - 1;
    for (long i = 0; i < 8; i++) {
        unsigned long a = sp[1];
        sp += 2;
        unsigned long b = sp[0];
        dp[1] = a;
        dp += 2;
        dp[0] = b;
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

struct _GXColor { unsigned char r, g, b, a; };
extern "C" void fn_80340080(_GXColor c);                // GXSetFogColor
extern "C" void fn_8020A71C(void* dst, void* src);
extern "C" void fn_8020C3A4();
struct GXLightObj { char p[0x40]; };
extern "C" void fn_8033DDE0(GXLightObj* obj, _GXColor* out);       // GXGetLightColor
extern "C" void fn_8033DE70(long chan, _GXColor c);                 // GXSetChanAmbColor
extern "C" void GXInitLightColor(GXLightObj* lt, _GXColor color);
extern "C" void GXLoadLightObjImm(GXLightObj* lt, unsigned long id);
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
extern unsigned long lbl_8054FE7C;        // TEV K colour word
extern float lbl_8054FDE0;
extern unsigned long lbl_8054FE80;
extern "C" void GXSetTevOp(long stage, long op);

enum K3D_RS_AlphaBlend { K3D_RS_AlphaBlend_ };
extern "C" void WGL_SetFogColor__F8_GXColor(_GXColor c);
struct K3D_material_tt_UVParams;
extern "C" void WGL_ComputeUVMtx__FRA3_A4_fPC24K3D_material_tt_UVParamsff(float (&m)[3][4],
                                                                          const K3D_material_tt_UVParams* p, float a,
                                                                          float b);

struct K3D_texture {
    char p0[8];
    unsigned short w;                      // +0x08 width
    unsigned short h;                      // +0x0A height
    char p0c[4];
    unsigned char fmt;                     // +0x10 format
};

struct K3D_material_template_WiiBasicLevelDesc_ {   // 0x50 bytes
    unsigned long color;                   // +0x00 RGBA (byte 3 = alpha)
    unsigned long flags;                   // +0x04
    char uv[0x28];                         // +0x08 K3D_material_tt_UVParams
    K3D_texture* indTex;                   // +0x30 indirect texture
    long indLevel;                         // +0x34 level whose texcoord the indirect stage uses
    long indAddPrev;                       // +0x38
    float indScaleU;                       // +0x3C
    float indScaleV;                       // +0x40
    unsigned char blend;                   // +0x44 K3D_RS_AlphaBlend
    unsigned char alphaRef;                // +0x45
    unsigned char alphaFunc;               // +0x46
    char p47;
    K3D_texture* tex0;                     // +0x48
    K3D_texture* tex1;                     // +0x4C
};

#define ROOT_U32(off) (*(unsigned long*)((char*)lbl_8054E178 + (off)))
#define ROOT_F32(off) (*(float*)((char*)lbl_8054E178 + (off)))

extern long lbl_8054E080;                  // highest TEV stage using a swap table + 1
extern float lbl_8054FE4C;
extern float lbl_8054F368;
extern "C" void fn_8020B190(long, unsigned char, long, long, unsigned char);
extern "C" void fn_8020B248(unsigned char);
extern "C" void fn_80231C6C(long idx, long a, long b);
extern "C" void GXSetIndTexOrder(long, long, long);
extern "C" void GXSetIndTexCoordScale(long, long, long);
extern "C" void GXSetIndTexMtx(long, float*, long);
extern "C" void GXSetTevIndirect(long stage, long ind, long fmt, long bias, long mtx, long ws, long wt,
                                 unsigned char addPrev, unsigned char utcLod, long alphaSel);
extern "C" void GXSetTexCoordScaleManually(unsigned long coord, unsigned char enable, unsigned short us,
                                           unsigned short vs);
extern "C" void GXSetNumIndStages(unsigned char n);
extern "C" void GXLoadTexObj(void* obj, long id);
extern "C" void GXSetTevColor(long reg, void* colour);
unsigned long u32_Log2(unsigned long v);
unsigned long ABGR_u32_Mul(unsigned long c, float f);
void WGL_SetColorUpdate(unsigned char v);
void WGL_SetAlphaUpdate(unsigned char v);
enum _GXTexCoordID { _GXTexCoordID_ };
void WGL_DepthDark(_GXTexCoordID id, float a, float b);
long WGL_StartLevel_SetUVLightMap(_GXTexCoordID id);
enum _GXBlendMode { _GXBlendMode_ };
enum _GXBlendFactor { _GXBlendFactor_ };
enum _GXLogicOp { _GXLogicOp_ };
void WGL_material_MultiLevelNfoInit(WGL_material_MultiLevelNfo& nfo, const K3D_material_template_WiiBasicLevelDesc_* d);
void WGL_material_StartLevelChanels(WGL_material_MultiLevelNfo& nfo);
unsigned long WGL_StartLevel_SetUV(const K3D_material_tt_UVParams* uv, _GXTexCoordID id, float a, float b);
void WGL_SetBlendMode(_GXBlendMode m, _GXBlendFactor s, _GXBlendFactor d, _GXLogicOp op);
extern "C" void GXSetTevKColor(long id, void* color);
extern "C" void fn_8021814C(unsigned char stage);
extern "C" void fn_8033C280(unsigned char n, void* p);
extern "C" void fn_80006778(long a, float b, float c, float d, float e);

struct K3D_S {
    char p0[0x5bc];
    unsigned long state;                   // +0x5BC fog state
    char p5c0[0x1ae28 - 0x5c0];
    unsigned long depthDirty;              // +0x1AE28
    unsigned long depthCompare;            // +0x1AE2C
    unsigned long depthWrite;              // +0x1AE30
    long depthFunc;                        // +0x1AE34 GX compare function
    char p1ae38[0x1b0c0 - 0x1ae38];
    GXLightObj lights[8];                  // +0x1B0C0
    void RSFog(K3D_RS_AlphaBlend mode);
    void SetSampler(K3D_texture* tex, unsigned long n);
    void RSDepthApplyAlways();
    void RSDepthFunc(long f);
};

// Inlined K3D_S::RSZWriteSet / RSZCompareSet (depth state, applied later by RSDepthApplyAlways).
#define K3D_RSZWriteSet(v)                                                                                             {                                                                                                                      K3D_S* kz_ = (K3D_S*)lbl_8054E178;                                                                                 kz_->depthWrite = (v);                                                                                             kz_->depthDirty = 1;                                                                                           }
#define K3D_RSZCompareSet(v)                                                                                           {                                                                                                                      K3D_S* kz_ = (K3D_S*)lbl_8054E178;                                                                                 kz_->depthCompare = (v);                                                                                           kz_->depthDirty = 1;                                                                                           }

struct K3D_SF {
    void TexConvertRGBATileToUntile(void* dst, const void* src, unsigned short a, unsigned short b);
    void TexConvertRGBAUntileToTile(void* dst, const void* src, unsigned short a, unsigned short b);
};

struct K3D_material_WiiWater {
    char p00[4];
    unsigned long f04;                     // +0x04 material flags (bit 2: depth func)
    char p08[0x9c - 0x08];
    K3D_material_template_WiiBasicLevelDesc_ desc;   // +0x9C level description of the water texture pass
    void StartLevel();
    void StartLevelForWaterTexture();
    void StartLevelForRefraction();
    void StartLevelForFakeShininess();
};

struct K3D_material_WiiMultiTex {
    void EndLevel();
};

struct K3D_material_WiiCartoon {
    char p00[4];
    unsigned long f04;                     // +0x04 material flags (bit 2: depth func)
    char p08[0x20 - 0x08];
    K3D_material_template_WiiBasicLevelDesc_* desc;   // +0x20 level description
    char p24[0x2c - 0x24];
    unsigned long arr2c[8];                // +0x2C per-light colour words
    unsigned long f4c;                     // +0x4C
    void ComputeLightsColorsForCartoon(unsigned long v);
    void StartLevelBasic();
    void EndLevel();
};

// WGL render-state cache (lbl_8054E1C8): every cached setter re-sends its state when `force` is set.
struct WGL_StateCache_ {
    long force;                            // +0x00
    unsigned char zEnable;                 // +0x04
    char p05[3];
    long zFunc;                            // +0x08
    unsigned char zUpdate;                 // +0x0C
    char p0d[0x84 - 0x0d];
    long acComp0;                          // +0x84 alpha compare
    unsigned char acRef0;                  // +0x88
    char p89[3];
    long acOp;                             // +0x8C
    long acComp1;                          // +0x90
    unsigned char acRef1;                  // +0x94
    unsigned char zCompLoc;                // +0x95
    char p96[2];
    long blendMode;                        // +0x98
    long blendSrc;                         // +0x9C
    long blendDst;                         // +0xA0
    long blendOp;                          // +0xA4
    unsigned char numChans;                // +0xA8
    unsigned char numTexGens;              // +0xA9
    unsigned char numTevStages;            // +0xAA
    unsigned char numIndStages;            // +0xAB
    char pac[4];
    long swapRas[16];                      // +0xB0
    long swapTex[16];                      // +0xF0
    unsigned char colorUpdate;             // +0x130
    unsigned char alphaUpdate;             // +0x131
    char p132[0x1d4 - 0x132];
    _GXColor fogColor;                     // +0x1D4
};
#define WGL_SC ((WGL_StateCache_*)lbl_8054E1C8)

extern unsigned long lbl_8054FE9C;         // fog colour of blend mode 11 (white)
extern unsigned long lbl_8054FEA0;         // material colour (white)
extern unsigned long lbl_8054FEA4;         // second material colour (white)
extern unsigned char lbl_8054E100;
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_8033FBF0(long a, unsigned char b, long c, long d, unsigned char e);   // GXSetAlphaCompare
extern "C" void fn_80340410(unsigned char v);                                           // GXSetZCompLoc
extern "C" void GXSetBlendMode(long m, long s, long d, long op);
extern "C" void GXSetZMode(unsigned char enable, long func, unsigned char update);
extern "C" void fn_80340370(unsigned char v);                                           // GXSetColorUpdate
extern "C" void fn_803403A0(unsigned char v);                                           // GXSetAlphaUpdate
extern "C" void fn_8033DF50(long chan, _GXColor c);                                     // GXSetChanMatColor
extern "C" void fn_8033E060(long, long, long, long, long, long, long);                  // GXSetChanCtrl
extern "C" void fn_8033E030(unsigned char n);                                           // GXSetNumChans
extern "C" void fn_8033FE20(unsigned char n);                                           // GXSetNumTevStages
extern "C" void fn_8033FB30(long stage, long ras, long tex);                            // GXSetTevSwapMode
extern "C" void GXSetTevSwapModeTable(long id, long r, long g, long b, long a);
extern "C" void GXSetTexCoordGen2(long, long, long, long, unsigned char, long);
extern "C" unsigned long fn_802A61DC(float f);                                           // __cvt_fp2unsigned

// Inlined WGL cache setters (fn_8020A71C, fn_8020B190, fn_8020B248, fn_8020A740, WGL_SetColorUpdate, ...),
// written as macros: the compiler does not inline functions into a caller this large.
#define Ct_CopyColor(dst, src)                                                                                     \
    {                                                                                                              \
        unsigned char* d_ = (dst);                                                                                 \
        const unsigned char* s_ = (src);                                                                           \
        d_[0] = s_[0];                                                                                             \
        d_[1] = s_[1];                                                                                             \
        d_[2] = s_[2];                                                                                             \
        d_[3] = s_[3];                                                                                             \
    }
#define Ct_AlphaCompare(a, b, c, d, e)                                                                             \
    {                                                                                                              \
        WGL_StateCache_* R_ = WGL_SC;                                                                              \
        if (R_->acComp0 != (a) || R_->acRef0 != (b) || R_->acOp != (c) || R_->acComp1 != (d) ||                    \
            R_->acRef1 != (e) || R_->force != 0) {                                                                 \
            fn_8033FBF0(a, b, c, d, e);                                                                            \
            R_->acComp0 = (a);                                                                                     \
            R_->acRef0 = (b);                                                                                      \
            R_->acOp = (c);                                                                                        \
            R_->acComp1 = (d);                                                                                     \
            R_->acRef1 = (e);                                                                                      \
        }                                                                                                          \
    }
#define Ct_ZCompLoc(v)                                                                                             \
    {                                                                                                              \
        WGL_StateCache_* R_ = WGL_SC;                                                                              \
        if (R_->zCompLoc != (v) || R_->force != 0) {                                                               \
            R_->zCompLoc = (v);                                                                                    \
            fn_80340410(v);                                                                                        \
        }                                                                                                          \
    }
#define Ct_Blend1(s, d)                                                                                            \
    {                                                                                                              \
        WGL_StateCache_* R_ = WGL_SC;                                                                              \
        if (R_->force != 0 || R_->blendMode != 1 || R_->blendSrc != (s) || R_->blendDst != (d)) {                  \
            GXSetBlendMode(1, s, d, 0);                                                                            \
            R_->blendMode = 1;                                                                                     \
            R_->blendSrc = (s);                                                                                    \
            R_->blendDst = (d);                                                                                    \
            R_->blendOp = 0;                                                                                       \
        }                                                                                                          \
    }
#define Ct_ZMode(enable, func, update)                                                                             \
    {                                                                                                              \
        WGL_StateCache_* R_ = WGL_SC;                                                                              \
        if ((enable) != R_->zEnable || (update) != R_->zUpdate || (func) != R_->zFunc || R_->force != 0) {         \
            GXSetZMode(enable, func, update);                                                                      \
            R_->zEnable = (enable);                                                                                \
            R_->zUpdate = (update);                                                                                \
            R_->zFunc = (func);                                                                                    \
        }                                                                                                          \
    }
#define Ct_DepthApply()                                                                                            \
    {                                                                                                              \
        K3D_S* k_ = (K3D_S*)lbl_8054E178;                                                                          \
        if (k_->depthCompare == 0 && k_->depthWrite != 0) {                                                        \
            Ct_ZMode(1, 7, 1);                                                                                     \
        } else {                                                                                                   \
            unsigned char en_;                                                                                     \
            unsigned char up_;                                                                                     \
            long fn_;                                                                                              \
            up_ = k_->depthWrite != 0;                                                                             \
            fn_ = k_->depthFunc;                                                                                   \
            en_ = k_->depthCompare != 0;                                                                           \
            Ct_ZMode(en_, fn_, up_);                                                                               \
        }                                                                                                          \
        k_->depthDirty = 0;                                                                                        \
    }
#define Ct_SetFogColor(cval)                                                                                       \
    {                                                                                                              \
        _GXColor c_ = (cval);                                                                                      \
        WGL_StateCache_* R_ = WGL_SC;                                                                              \
        if (*(unsigned long*)&R_->fogColor != *(unsigned long*)&c_ || R_->force != 0) {                            \
            fn_80340080(c_);                                                                                       \
            Ct_CopyColor((unsigned char*)&R_->fogColor, (unsigned char*)&c_);                                      \
        }                                                                                                          \
    }
#define Ct_ColorUpdate(val)                                                                                        \
    {                                                                                                              \
        unsigned char v_ = (val);                                                                                  \
        WGL_StateCache_* R_ = WGL_SC;                                                                              \
        if (R_->colorUpdate != (unsigned char)(val) || R_->force != 0) {                                           \
            fn_80340370(v_);                                                                                       \
            R_->colorUpdate = v_;                                                                                  \
        }                                                                                                          \
    }
#define Ct_AlphaUpdate(val)                                                                                        \
    {                                                                                                              \
        unsigned char v_ = (val);                                                                                  \
        WGL_StateCache_* R_ = WGL_SC;                                                                              \
        if (R_->alphaUpdate != (unsigned char)(val) || R_->force != 0) {                                           \
            fn_803403A0(v_);                                                                                       \
            R_->alphaUpdate = v_;                                                                                  \
        }                                                                                                          \
    }
#define Ct_NumChans(val)                                                                                           \
    {                                                                                                              \
        unsigned char n_ = (val);                                                                                  \
        WGL_StateCache_* R_ = WGL_SC;                                                                              \
        if (R_->numChans != n_ || R_->force != 0) {                                                                \
            R_->numChans = n_;                                                                                     \
            fn_8033E030(n_);                                                                                       \
        }                                                                                                          \
    }
#define Ct_TevSwapMode(stg, ras, tex)                                                                              \
    {                                                                                                              \
        WGL_StateCache_* R_ = WGL_SC;                                                                              \
        if (R_->swapRas[stg] != (ras) || R_->swapTex[stg] != (tex) || R_->force != 0) {                            \
            R_->swapRas[stg] = (ras);                                                                              \
            R_->swapTex[stg] = (tex);                                                                              \
            fn_8033FB30(stg, R_->swapRas[stg], R_->swapTex[stg]);                                                  \
        }                                                                                                          \
    }


// NONMATCHING: 99.3% register allocation of the inlined zwrite test and a few load/store scheduling spots; logic verified
// StartLevelForWaterTexture: the generic one-level WGL material setup (render states, textures, TEV blend
// description, depth darkening, end description) applied to the water's own level description at +0x9C,
// forced to blend mode 1 (alpha blend). The WGL helpers defined earlier in the original TU are inlined.
void K3D_material_WiiWater::StartLevelForWaterTexture() {
    unsigned long ind;
    unsigned long unit;
    unsigned long coord;
    unsigned long lx;
    unsigned long ly;
    K3D_texture* ref;
    unsigned long c28;
    unsigned long stage;
    long doAlpha;
    long doColor;
    unsigned long has0;
    unsigned long kAlphaOnly;
    unsigned long kColorOnly;
    long sub26;
    long sub28;
    unsigned long has0t;
    float sc[2];
    unsigned long c474;
    unsigned long c478;
    unsigned long c0;
    _GXTevAlphaArg aa;
    _GXTevColorArg ca;
    _GXChannelID ch;
    unsigned long tc;
    unsigned long k3;
    unsigned long k2;
    unsigned long k1;
    unsigned long k0;
    WGL_material_MultiLevelNfo& nfo = *(WGL_material_MultiLevelNfo*)((char*)lbl_8054E178 + 0x1B000);
    WGL_material_MultiLevelNfoInit(nfo, &desc);
    desc.blend = 1;
    // WGL_material_StartLevelRenderStates
    ((K3D_S*)lbl_8054E178)->RSDepthFunc(((f04 & 4) != 0) + 2);
    c0 = 0;
    fn_8020A71C(&nfo.c28, &c0);
    if (ROOT_U32(0x418) & 0x80) {
        if (ROOT_U32(0x418) & 0x100) {
            c478 = (ROOT_U32(0x478) & ~0xffUL) | 0xff;
            fn_8020A71C(&nfo.c28, &c478);
        } else {
            c474 = (ROOT_U32(0x474) & ~0xffUL) | 0xff;
            fn_8020A71C(&nfo.c28, &c474);
        }
    }
    {
        unsigned char func = desc.alphaFunc;
        switch (desc.alphaRef) {
        case 1:
            fn_8020B190(4, func, 0, 7, 0);
            fn_8020B248(0);
            break;
        case 2:
            fn_8020B190(1, func, 0, 7, 0);
            fn_8020B248(0);
            break;
        case 3:
            fn_8020B190(2, func, 0, 7, 0);
            fn_8020B248(0);
            break;
        default:
            fn_8020B190(7, 0, 1, 7, 0);
            fn_8020B248(1);
            break;
        }
    }
    switch (desc.blend) {
    case 1:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)4, (_GXBlendFactor)5, (_GXLogicOp)0);
        break;
    case 2:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)1, (_GXBlendFactor)5, (_GXLogicOp)0);
        break;
    case 5:
    case 27:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)1, (_GXBlendFactor)1, (_GXLogicOp)0);
        break;
    case 14:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)4, (_GXBlendFactor)1, (_GXLogicOp)0);
        break;
    case 6:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)0, (_GXBlendFactor)3, (_GXLogicOp)0);
        break;
    case 11:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)0, (_GXBlendFactor)2, (_GXLogicOp)0);
        break;
    case 12:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)0, (_GXBlendFactor)4, (_GXLogicOp)0);
        break;
    case 13:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)0, (_GXBlendFactor)5, (_GXLogicOp)0);
        break;
    case 7:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)5, (_GXBlendFactor)4, (_GXLogicOp)0);
        break;
    case 8:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)1, (_GXBlendFactor)4, (_GXLogicOp)0);
        break;
    case 17:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)1, (_GXBlendFactor)3, (_GXLogicOp)0);
        break;
    case 3:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)6, (_GXBlendFactor)7, (_GXLogicOp)0);
        break;
    default:
        WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)4, (_GXBlendFactor)5, (_GXLogicOp)0);
        break;
    }
    {
        unsigned long zw;
        if ((desc.flags >> 20) & 1) {
            zw = 1;
        } else if ((desc.flags >> 19) & 1) {
            zw = 0;
        } else {
            zw = 0;
            if ((unsigned long)desc.blend <= 0x1C && (((unsigned long)1 << desc.blend) & 0x14600001) != 0) zw = 1;
        }
        K3D_RSZWriteSet(zw);
    }
    {
        unsigned long zc = 0;
        if (((desc.flags >> 14) & 1) && (ROOT_U32(0x418) & 0x4000)) zc = 1;
        K3D_RSZCompareSet(zc);
    }
    ((K3D_S*)lbl_8054E178)->RSFog((K3D_RS_AlphaBlend)desc.blend);
    ((K3D_S*)lbl_8054E178)->RSDepthApplyAlways();
    WGL_SetColorUpdate(desc.blend != 0x16);
    WGL_SetAlphaUpdate(desc.blend != 0x15);
    WGL_material_StartLevelChanels(nfo);
    // WGL_material_StartLevelSetTextures
    if ((desc.flags & 0x40200000) != 0 || nfo.f20 != 0) {
        has0t = (desc.flags >> 30) & 1;
        if (has0t != 0 || ((desc.flags >> 18) & 1) != 0) {
            if (has0t != 0) {
                ((K3D_S*)lbl_8054E178)->SetSampler(desc.tex0, 0);
                nfo.f08++;
            }
            nfo.f10 |= WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)desc.uv, (_GXTexCoordID)0, lbl_8054F060,
                                            lbl_8054F060);
            nfo.f38 = 0;
            nfo.f70[0] = 0;
            nfo.f04++;
        }
        if (((desc.flags >> 18) & 1) == 0 && ((desc.flags >> 21) & 1) != 0) {
            ((K3D_S*)lbl_8054E178)->SetSampler(desc.tex1, nfo.f08);
            nfo.f3c = nfo.f08;
            nfo.f08++;
            if (has0t == 0 || (desc.tex0 != 0 && (desc.tex0->w != desc.tex1->w || desc.tex0->h != desc.tex1->h))) {
                nfo.f38 = nfo.f04;
                nfo.f10 |= WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)desc.uv, (_GXTexCoordID)nfo.f38,
                                                lbl_8054F060, lbl_8054F060);
                nfo.f04++;
            }
        }
        if (nfo.f20 != 0) {
            if (WGL_StartLevel_SetUVLightMap((_GXTexCoordID)nfo.f04) != 0) nfo.f04++;
            ((K3D_S*)lbl_8054E178)->SetSampler(*(K3D_texture**)(ROOT_U32(0x430) + 0xF4), nfo.f08);
            nfo.f40 = nfo.f04 - 1;
            nfo.f44 = nfo.f08;
            nfo.f08++;
        }
    }
    // WGL_material_StartLevelTEVDiffuseLighting
    nfo.stage = 0;
    nfo.fac = desc.blend;
    if (ROOT_U32(0x1B2C8) == 0) {
        WGL_VTXColorTEVSetting(nfo, *(_GXChannelID*)&nfo.f2c, *(_GXTevColorArg*)&nfo.f30,
                               *(_GXTevAlphaArg*)&nfo.f34);
    }
    // TEV blend description
    {
        doColor = (desc.color & 0xFFFFFF00) != 0xFFFFFF00;
        unsigned long fl = desc.flags;
        doAlpha = ((unsigned char*)&desc.color)[3] != 0xFF;
        stage = nfo.stage;
        ch = (_GXChannelID)nfo.f2c;
        ca = (_GXTevColorArg)nfo.f30;
        aa = (_GXTevAlphaArg)nfo.f34;
        kColorOnly = fl & 0x20000000;
        kAlphaOnly = fl & 0x10000000;
        has0 = (fl >> 30) & 1;
        unsigned char bl = desc.blend;
        c28 = nfo.c28;
        nfo.f90[0] = 1;
        sub26 = bl == 0x1A;
        sub28 = bl == 0x1C;
        for (long i = 1; i < 4; i++) nfo.f90[i] = 4;
        nfo.f4c = 0;
        fn_8020C3A4();
        if (nfo.f24 != 0 && (c28 & 0xFFFFFF00) != 0) {
            nfo.kcol[3] = c28;
            nfo.h6c |= 0xF000;
            GXSetTevKColorSel(stage, 0xF);
            fn_8033FCC0(stage, 0xFF, 0xFF, ch);
            fn_8033F820(stage, 0xF, 0xC, 0xE, ca);
            fn_8033F860(stage, 7, 7, 7, aa);
            fn_8033F8A0(stage, 0, 0, 0, 1, 1);
            fn_8033F900(stage, 0, 0, 0, 1, 1);
            nfo.stage++;
            stage = nfo.stage;
            if (ROOT_U32(0x1B2C8) != 0 && ROOT_U32(0x1B2C4) != 0) {
                fn_8033FCC0(stage, 0xFF, 0xFF, 5);
                fn_8033F820(stage, 0xF, 0xC, 0xA, 2);
                fn_8033F860(stage, 7, 7, 7, 1);
                fn_8033F8A0(stage, 1, 0, 0, 1, 1);
                fn_8033F900(stage, 0, 0, 0, 1, 1);
                nfo.stage++;
                stage = nfo.stage;
            }
            ch = (_GXChannelID)0xFF;
            ca = (_GXTevColorArg)2;
            aa = (_GXTevAlphaArg)1;
        } else if (ROOT_U32(0x1B2C8) != 0 && ROOT_U32(0x1B2C4) != 0) {
            if (ch == 4) {
                fn_8033FCC0(stage, 0xFF, 0xFF, ch);
                fn_8033F820(stage, 0xF, 0xF, 0xF, ca);
                fn_8033F860(stage, 7, 7, 7, aa);
                fn_8033F8A0(stage, 0, 0, 0, 1, 1);
                fn_8033F900(stage, 0, 0, 0, 1, 1);
                nfo.stage++;
                stage = nfo.stage;
                ca = (_GXTevColorArg)2;
                aa = (_GXTevAlphaArg)1;
            }
            fn_8033FCC0(stage, 0xFF, 0xFF, 5);
            fn_8033F820(stage, 0xF, 0xC, 0xA, ca);
            fn_8033F860(stage, 7, 7, 7, aa);
            fn_8033F8A0(stage, 1, 0, 0, 1, 1);
            fn_8033F900(stage, 0, 0, 0, 1, 1);
            nfo.stage++;
            stage = nfo.stage;
            ch = (_GXChannelID)0xFF;
            ca = (_GXTevColorArg)2;
            aa = (_GXTevAlphaArg)1;
        }
        if (*(long*)(ROOT_U32(0x8E4) + 0x18) != 0) {
            WGL_InstanceVTXColorTEVSetting(nfo, ch, ca, aa);
            stage = nfo.stage;
        }
        nfo.kcol[2] = desc.color;
        nfo.h6c |= 0xF00;
        GXSetTevKAlphaSel(stage, 0x1E);
        GXSetTevKColorSel(stage, 0xE);
        nfo.f2c = ch;
        nfo.f30 = ca;
        nfo.f34 = aa;
        if (kColorOnly != 0) ca = (_GXTevColorArg)0xE;
        if (kAlphaOnly != 0) aa = (_GXTevAlphaArg)6;
        if (nfo.f20 != 0) {
            fn_8033F820(stage, 0xF, 8, 0xC, ca);
            fn_8033F860(stage, 7, 7, 7, aa);
            fn_8033FCC0(stage, nfo.f40, nfo.f44, ch);
            fn_8033F8A0(stage, 0, 0, 0, 1, 1);
            fn_8033F900(stage, 0, 0, 0, 1, 1);
            ch = (_GXChannelID)0xFF;
            ca = (_GXTevColorArg)2;
            aa = (_GXTevAlphaArg)1;
            nfo.f10 |= 6;
            nfo.stage++;
            stage = nfo.stage;
            doColor = doColor && kColorOnly == 0;
            doAlpha = doAlpha && kAlphaOnly == 0;
            nfo.f2c = ch;
            nfo.f30 = ca;
            nfo.f34 = aa;
        }
        if (((desc.flags >> 18) & 1) == 0) {
            if (((desc.flags >> 23) & 1) != 0) {
                fn_8033FCC0(stage, nfo.f38, nfo.f3c, ch);
                fn_8033F820(stage, 0xF, ca, 0xC, 0xF);
                if (((desc.flags >> 26) & 1) != 0) {
                    fn_8033F860(stage, aa, 7, 4, 7);
                } else {
                    fn_8033F860(stage, 7, aa, 4, 7);
                }
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                long swap = (desc.flags >> 16) & 3;
                if (desc.tex1->fmt == 0x1B) swap = 2;
                nfo.f4c = swap;
                if (desc.tex1 != 0 && swap != 0) {
                    long chan;
                    switch (swap) {
                    case 3:
                        chan = 0;
                        break;
                    case 2:
                        chan = 1;
                        break;
                    default:
                        chan = 2;
                        break;
                    }
                    fn_80231C6C(stage, 0, nfo.GetSwapModeTable((_GXTevColorChan)chan, 1));
                    unsigned long n = lbl_8054E080;
                    if (n < stage + 1) n = stage + 1;
                    lbl_8054E080 = n;
                }
                doColor = doColor && kColorOnly == 0;
                doAlpha = doAlpha && kAlphaOnly == 0;
                nfo.stage++;
                stage = nfo.stage;
                ch = (_GXChannelID)0xFF;
                ca = (_GXTevColorArg)0;
                aa = (_GXTevAlphaArg)0;
            }
            if (has0 != 0) {
                long chan;
                switch ((long)((desc.flags >> 12) & 3)) {
                case 0:
                    goto noSwap;
                case 3:
                    chan = 0;
                    break;
                case 2:
                    chan = 1;
                    break;
                default:
                    chan = 2;
                    break;
                }
                fn_80231C6C(stage, 0, nfo.GetSwapModeTable((_GXTevColorChan)chan, 0));
                {
                    unsigned long n = lbl_8054E080;
                    if (n < stage + 1) n = stage + 1;
                    lbl_8054E080 = n;
                }
            noSwap:
                if (desc.indTex != 0) {
                    // WGL_material_ApplyIndirectTexture
                    sc[0] = desc.indScaleU * ((float)desc.tex0->w * lbl_8054FE4C);
                    sc[1] = desc.indScaleV * ((float)desc.tex0->h * lbl_8054FE4C);
                    ref = 0;
                    float mtx[2][3] = {{0.0f, 0.0f, sc[0]}, {0.0f, sc[1], 0.0f}};
                    unit = nfo.f08;
                    ((K3D_S*)lbl_8054E178)->SetSampler(desc.indTex, unit);
                    nfo.f08++;
                    ind = nfo.f0c;
                    const K3D_material_template_WiiBasicLevelDesc_* b = &(&desc)[desc.indLevel];
                    coord = nfo.f70[desc.indLevel];
                    if (((b->flags >> 18) & 1) == 0) {
                        ref = b->tex0;
                        if (ref == 0) ref = b->tex1;
                    }
                    if (ref == 0) {
                        lx = 0;
                        ly = 0;
                        GXSetTexCoordScaleManually(coord, 1, desc.indTex->w, desc.indTex->h);
                        nfo.f80[desc.indLevel] = 1;
                    } else {
                        long dw = ref->w / desc.indTex->w;
                        long dh = ref->h / desc.indTex->h;
                        lx = ((unsigned long)dw > 1) ? u32_Log2(dw) : 0;
                        ly = ((unsigned long)dh > 1) ? u32_Log2(dh) : 0;
                    }
                    GXSetIndTexOrder(ind, coord, unit);
                    GXSetIndTexCoordScale(ind, lx, ly);
                    GXSetIndTexMtx(1, &mtx[0][0], 1);
                    GXSetTevIndirect(nfo.stage, ind, 0, 7, 1, 0, 0, desc.indAddPrev != 0, 0, 0);
                    nfo.f0c++;
                }
                K3D_texture* t0 = desc.tex0;
                long isTex = 0;
                if (t0 != 0 && t0->fmt != 0x11) isTex = 1;
                long arg = 0xC;
                if (isTex != 0) arg = 8;
                fn_8033FCC0(stage, 0, 0, ch);
                if (((desc.flags >> 25) & 1) != 0) {
                    fn_8033F820(stage, ca, 0xF, arg, 0xF);
                } else {
                    fn_8033F820(stage, 0xF, ca, arg, 0xF);
                }
                if (((desc.flags >> 24) & 1) != 0) {
                    fn_8033F860(stage, 7, 7, 7, nfo.f34);
                } else if (((desc.flags >> 23) & 1) != 0) {
                    fn_8033F860(stage, 7, 7, 7, aa);
                } else if (((desc.flags >> 27) & 1) != 0) {
                    fn_8033F860(stage, aa, 7, 4, 7);
                } else {
                    fn_8033F860(stage, 7, aa, 4, 7);
                }
                fn_8033F8A0(stage, 0, 0, sub26, 1, 0);
                fn_8033F900(stage, 0, 0, sub28, 1, 0);
                doColor = doColor && kColorOnly == 0;
                doAlpha = doAlpha && kAlphaOnly == 0;
                nfo.stage++;
                stage = nfo.stage;
                ch = (_GXChannelID)0xFF;
                ca = (_GXTevColorArg)0;
                aa = (_GXTevAlphaArg)0;
            }
            if (doColor != 0 || doAlpha != 0 || (has0 == 0 && ((desc.flags >> 23) & 1) == 0)) {
                GXSetTevKAlphaSel(stage, 0x1E);
                GXSetTevKColorSel(stage, 0xE);
                fn_8033FCC0(stage, 0xFF, 0xFF, ch);
                if (doColor == 0) {
                    fn_8033F820(stage, 0xF, 0xF, 0xF, ca);
                } else if (kColorOnly != 0) {
                    fn_8033F820(stage, 0xF, 0xF, 0xF, 0xE);
                } else {
                    fn_8033F820(stage, 0xF, ca, 0xE, 0xF);
                }
                if (doAlpha == 0) {
                    fn_8033F860(stage, 7, 7, 7, aa);
                } else if (kAlphaOnly != 0) {
                    fn_8033F860(stage, 7, 7, 7, 6);
                } else {
                    fn_8033F860(stage, 7, aa, 6, 7);
                }
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                nfo.stage++;
                stage = nfo.stage;
            }
            if (nfo.f1c != 0 && ((desc.flags >> 23) & 1) != 0) {
                GXSetTevKAlphaSel(stage, 0x1E);
                fn_8033FCC0(stage, 0xFF, 0xFF, ch);
                fn_8033F820(stage, 0xF, 0xF, 0xF, ca);
                fn_8033F860(stage, 7, aa, 6, 7);
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                nfo.stage++;
                unsigned long st2 = nfo.stage;
                ch = (_GXChannelID)0xFF;
                ca = (_GXTevColorArg)0;
                aa = (_GXTevAlphaArg)0;
                if (kAlphaOnly == 0) {
                    fn_8033FCC0(nfo.stage, 0xFF, 0xFF, nfo.f2c);
                    fn_8033F820(nfo.stage, 0xF, 0xF, 0xF, 0);
                    fn_8033F860(nfo.stage, 7, nfo.f34, 0, 7);
                    fn_8033F8A0(st2, 0, 0, 0, 1, 0);
                    fn_8033F900(st2, 0, 0, 0, 1, 0);
                    nfo.stage++;
                }
            }
        }
    }
    // WGL_material_StartLevelDepthDark
    if (nfo.stage == 0) {
        nfo.stage = 1;
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    if (ROOT_F32(0x98) > ROOT_F32(0x9C)) {
        unsigned long lo;
        unsigned long fid;
        unsigned long rid;
        unsigned long colour = ROOT_U32(0xA0);
        rid = nfo.f08;
        fid = nfo.f04;
        GXLoadTexObj(*(void**)((char*)lbl_8054E178 + 0x1ADF8), rid);
        WGL_DepthDark((_GXTexCoordID)fid, ROOT_F32(0x98), ROOT_F32(0x9C));
        nfo.f58 = nfo.f04;
        if (nfo.fac == 2) {
            lo = colour & 0xFF;
            ABGR_u32_Mul(colour & 0xFFFFFF00, (float)lo * lbl_8054F368);
            colour = (colour & 0xFFFFFF00) | lo;
        }
        tc = colour;
        GXSetTevColor(3, &tc);
        long st = nfo.stage;
        fn_8033FCC0(st, fid, rid, 0xFF);
        fn_8033F820(st, 6, 0, 8, 0xF);
        fn_8033F860(st, 7, 7, 7, 0);
        fn_8033F8A0(st, 0, 0, 0, 1, 0);
        fn_8033F900(st, 0, 0, 0, 1, 0);
        nfo.stage++;
        nfo.f04++;
        nfo.f08++;
    }
    // WGL_material_StartLevelEndDesc
    if (nfo.stage == 0) {
        nfo.stage = 1;
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    ROOT_U32(0x424) &= ~(~nfo.f10 & 0x3E);
    ROOT_U32(0x424) &= 0xF0000FFF;
    ROOT_U32(0x424) |= nfo.f10 & 0x0FFFF000;
    fn_8021814C((unsigned char)nfo.stage);
    {
        unsigned long n = nfo.f04;
        void* base = lbl_8054E1C8;
        *(unsigned char*)((char*)base + 0xA9) = (unsigned char)n;
        fn_8033C280((unsigned char)n, base);
    }
    {
        unsigned char n = (unsigned char)nfo.f0c;
        char* R = (char*)lbl_8054E1C8;
        if (*(unsigned char*)(R + 0xAB) != n || *(long*)R != 0) {
            *(unsigned char*)(R + 0xAB) = n;
            GXSetNumIndStages(n);
        }
    }
    {
        k0 = nfo.kcol[0];
        GXSetTevKColor(0, &k0);
        k1 = nfo.kcol[1];
        GXSetTevKColor(1, &k1);
        k2 = nfo.kcol[2];
        GXSetTevKColor(2, &k2);
        k3 = nfo.kcol[3];
        GXSetTevKColor(3, &k3);
    }
    WGL_SetColorUpdate(1);
    WGL_SetAlphaUpdate(1);
    ((K3D_S*)lbl_8054E178)->RSFog((K3D_RS_AlphaBlend)1);
    K3D_RSZWriteSet(0);
    K3D_RSZCompareSet(1);
    ((K3D_S*)lbl_8054E178)->RSDepthFunc(2);
    if (ROOT_U32(0x1AE28) != 0) ((K3D_S*)lbl_8054E178)->RSDepthApplyAlways();
}

// NONMATCHING: 99.6% fog colour block layout (stack slot order)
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
        fn_80340080(*(_GXColor*)&c8);
        fn_8020A71C(R + 0x1d4, &c8);
        return;
    }
    case 5: case 6: case 16: case 17: {
        if (st == 3) return;
        state = 3;
        _GXColor black = {0, 0, 0, 0};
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


// NONMATCHING: 93.7% stack frame placement (nfo at 0x40 in the original) and register allocation
void K3D_material_WiiWater::StartLevelForRefraction() {
    char* self = (char*)this;
    WGL_material_MultiLevelNfo nfo __attribute__((aligned(32)));
    _GXChannelID ch = (_GXChannelID)4;
    _GXTevColorArg ca = (_GXTevColorArg)0xA;
    _GXTevAlphaArg aa = (_GXTevAlphaArg)5;
    unsigned long c0 = lbl_8054FE7C;
    WGL_material_MultiLevelNfoInit(nfo, 0);
    nfo.f18 = 0;
    if (((*(unsigned long*)(self + 0xEC) >> 29) & 1) != 0 && ((*(unsigned long*)(self + 0xEC) >> 28) & 1) != 0) nfo.f18 = 1;
    nfo.f14 = 1;
    WGL_material_StartLevelChanels(nfo);
    if ((*(unsigned long*)(self + 0xEC) >> 31) != 0 && *(unsigned long*)(self + 0x94) != 0) {
        ((K3D_S*)lbl_8054E178)->SetSampler(*(K3D_texture**)(self + 0x94), 0);
    }
    if (((*(unsigned long*)(self + 0xEC) >> 30) & 1) != 0 && *(unsigned long*)(self + 0x98) != 0) {
        ((K3D_S*)lbl_8054E178)->SetSampler(*(K3D_texture**)(self + 0x98), 1);
    }
    if (*(unsigned long*)(self + 0xE8) != 0) {
        ((K3D_S*)lbl_8054E178)->SetSampler(*(K3D_texture**)(self + 0xE8), 2);
    }
    WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)(self + 0x1C), (_GXTexCoordID)0, lbl_8054F060, lbl_8054F060);
    WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)(self + 0x58), (_GXTexCoordID)1, lbl_8054F060, lbl_8054F060);
    WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)(self + 0xA4), (_GXTexCoordID)2, lbl_8054F060, lbl_8054F060);
    nfo.f04 += 3;
    WGL_VTXColorTEVSetting(nfo, ch, ca, aa);
    switch ((long)aa) {
    case 5:
        ca = (_GXTevColorArg)0xB;
        break;
    case 7:
        ca = (_GXTevColorArg)0xF;
        break;
    case 1:
        ca = (_GXTevColorArg)3;
        break;
    default:
        ca = (_GXTevColorArg)0xC;
        break;
    }
    unsigned long c24 = c0;
    GXSetTevKColor(0, &c24);
    signed char tv = (signed char)(lbl_8054F1B0 * *(float*)(self + 0x100));
    _GXColor t34;
    t34.r = (unsigned char)tv;
    t34.g = (unsigned char)tv;
    _GXColor t20 = t34;
    GXSetTevKColor(1, &t20);
    WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)1, (_GXBlendFactor)0, (_GXLogicOp)5);
    fn_8033FCC0(nfo.stage, 0, 0, 0xFF);
    GXSetTevKColorSel(nfo.stage, 0xC);
    fn_8033F820(nfo.stage, 0xF, 8, 0xE, 0xF);
    fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 0);
    fn_8033F860(nfo.stage, 7, 7, 7, 4);
    fn_8033F900(nfo.stage, 0, 0, 0, 1, 0);
    nfo.stage += 1;
    if (tv != 0) {
        fn_8033FCC0(nfo.stage, 1, 1, 0xFF);
        GXSetTevKColorSel(nfo.stage, 0xD);
        fn_8033F820(nfo.stage, 0, 8, 0xE, 0xF);
        fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 0);
        fn_8033F860(nfo.stage, 7, 7, 7, 0);
        fn_8033F900(nfo.stage, 0, 0, 0, 1, 0);
        nfo.stage += 1;
    }
    if (nfo.f18 == 0) {
        fn_8033FCC0(nfo.stage, 0, 0, (long)ch);
        GXSetTevKColorSel(nfo.stage, 4);
        fn_8033F860(nfo.stage, 7, 7, 7, (long)aa);
        fn_8033F820(nfo.stage, 0xE, 0, (long)ca, 0xF);
        fn_8033F900(nfo.stage, 0, 0, 0, 1, 0);
        fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 0);
        nfo.stage += 1;
    }
    if (*(unsigned long*)(self + 0x104) != 0) {
        fn_8033FCC0(nfo.stage, 2, 2, 0xFF);
        GXSetTevKColorSel(nfo.stage, 4);
        fn_8033F860(nfo.stage, 7, 7, 7, 7);
        fn_8033F820(nfo.stage, 0xE, 0, 9, 0xF);
        fn_8033F900(nfo.stage, 0, 0, 0, 1, 0);
        fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 0);
        nfo.stage += 1;
    }
    *(unsigned char*)((char*)lbl_8054E1C8 + 0xA9) = (unsigned char)nfo.f04;
    fn_8033C280((unsigned char)nfo.f04, lbl_8054E1C8);
    fn_8021814C((unsigned char)nfo.stage);
    fn_80006778(0, lbl_8054F060, lbl_8054F060, lbl_8054F060, lbl_8054F060);
}

// NONMATCHING: 90.9% stack frame placement and register allocation (colour byte kept in a register)
void K3D_material_WiiWater::StartLevelForFakeShininess() {
    char* self = (char*)this;
    WGL_material_MultiLevelNfo nfo __attribute__((aligned(32)));
    _GXChannelID ch = (_GXChannelID)4;
    _GXTevColorArg ca = (_GXTevColorArg)0xA;
    _GXTevAlphaArg aa = (_GXTevAlphaArg)5;
    float f31 = lbl_8054FDE0 * *(float*)(self + 0x108);
    unsigned long kword = lbl_8054FE80;
    WGL_material_MultiLevelNfoInit(nfo, 0);
    nfo.f18 = 0;
    if (((*(unsigned long*)(self + 0xEC) >> 29) & 1) != 0 && ((*(unsigned long*)(self + 0xEC) >> 28) & 1) != 0) nfo.f18 = 1;
    nfo.f14 = 1;
    WGL_material_StartLevelChanels(nfo);
    *(unsigned long*)((char*)lbl_8054E178 + 0x1AE2C) = 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x1AE28) = 1;
    *(unsigned long*)((char*)lbl_8054E178 + 0x1AE30) = 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x1AE28) = 1;
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x1AE28) != 0) {
        ((K3D_S*)lbl_8054E178)->RSDepthApplyAlways();
    }
    _GXColor kc = *(_GXColor*)&kword;
    unsigned char tv = (unsigned char)(long)(lbl_8054F1B0 * *(float*)(self + 0x100));
    kc.a = tv;
    _GXColor k2 = kc;
    GXSetTevKColor(0, &k2);
    WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)(self + 0x1C), (_GXTexCoordID)0, lbl_8054F060, lbl_8054F060);
    WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)(self + 0x1C), (_GXTexCoordID)1, f31, f31);
    WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)(self + 0xA4), (_GXTexCoordID)2, lbl_8054F060, lbl_8054F060);
    nfo.f04 = 3;
    if (tv != 0) {
        WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)(self + 0x58), (_GXTexCoordID)3, lbl_8054F060, lbl_8054F060);
        WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)(self + 0x58), (_GXTexCoordID)4, f31, f31);
        nfo.f04 += 2;
    }
    WGL_VTXColorTEVSetting(nfo, ch, ca, aa);
    switch ((long)aa) {
    case 5:
        ca = (_GXTevColorArg)0xB;
        break;
    case 7:
        ca = (_GXTevColorArg)0xF;
        break;
    case 1:
        ca = (_GXTevColorArg)3;
        break;
    default:
        ca = (_GXTevColorArg)0xC;
        break;
    }
    WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)1, (_GXBlendFactor)0, (_GXLogicOp)5);
    fn_8033FCC0(nfo.stage, 0, 0, 0xFF);
    fn_8033F820(nfo.stage, 0xF, 0xF, 0xF, 8);
    fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 1);
    fn_8033F860(nfo.stage, 7, 7, 7, 7);
    fn_8033F900(nfo.stage, 0, 0, 0, 1, 1);
    nfo.stage += 1;
    if (tv != 0) {
        fn_8033FCC0(nfo.stage, 1, 0, 0xFF);
        GXSetTevKColorSel(nfo.stage, 0x1C);
        fn_8033F820(nfo.stage, 2, 8, 0xE, 0xF);
        fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 1);
        fn_8033F860(nfo.stage, 7, 7, 7, 7);
        fn_8033F900(nfo.stage, 0, 0, 0, 1, 1);
        nfo.stage += 1;
    }
    fn_8033FCC0(nfo.stage, 1, 0, 0xFF);
    GXSetTevOp(nfo.stage, 3);
    nfo.stage += 1;
    if (tv != 0) {
        fn_8033FCC0(nfo.stage, 1, 0, 0xFF);
        GXSetTevKColorSel(nfo.stage, 0x1C);
        fn_8033F820(nfo.stage, 0, 8, 0xE, 0xF);
        fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 0);
        fn_8033F860(nfo.stage, 7, 7, 7, 7);
        fn_8033F900(nfo.stage, 0, 0, 0, 1, 0);
        nfo.stage += 1;
    }
    GXSetTevKAlphaSel(nfo.stage, 0);
    fn_8033FCC0(nfo.stage, 0xFF, 0xFF, 0xFF);
    fn_8033F820(nfo.stage, 0xF, 0xC, 0, 2);
    fn_8033F8A0(nfo.stage, 1, 0, 0, 1, 0);
    fn_8033F860(nfo.stage, 7, 7, 7, 6);
    fn_8033F900(nfo.stage, 0, 0, 0, 1, 0);
    nfo.stage += 1;
    if (nfo.f18 == 0) {
        fn_8033FCC0(0, 0, 0, (long)ch);
        GXSetTevKColorSel(nfo.stage, 4);
        fn_8033F820(nfo.stage, 0xF, 0, (long)ca, 0xF);
        fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 0);
        fn_8033F860(nfo.stage, 7, 7, 7, (long)aa);
        fn_8033F900(nfo.stage, 0, 0, 0, 1, 0);
        nfo.stage += 1;
    }
    if (*(unsigned long*)(self + 0x104) != 0) {
        fn_8033FCC0(nfo.stage, 2, 2, 0xFF);
        GXSetTevKColorSel(nfo.stage, 4);
        fn_8033F860(nfo.stage, 7, 7, 7, 7);
        fn_8033F820(nfo.stage, 0xF, 0, 9, 0xF);
        fn_8033F900(nfo.stage, 0, 0, 0, 1, 0);
        fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 0);
        nfo.stage += 1;
    }
    WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)1, (_GXBlendFactor)0, (_GXLogicOp)5);
    *(unsigned char*)((char*)lbl_8054E1C8 + 0xA9) = (unsigned char)nfo.f04;
    fn_8033C280((unsigned char)nfo.f04, lbl_8054E1C8);
    fn_8021814C((unsigned char)nfo.stage);
}

void K3D_material_WiiWater::StartLevel() {
    char* root = (char*)lbl_8054E178;
    char* m = *(char**)(root + 0x11c);
    fn_8020C3A4();
    unsigned long mode = *(unsigned long*)(m + 0x68);
    switch (mode) {
    case 0:
        StartLevelForWaterTexture();
        break;
    case 1:
        StartLevelForRefraction();
        break;
    case 2:
        StartLevelForFakeShininess();
        break;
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

extern "C" void fn_80239E18(void* unused, float* out, const K3D_material_tt_UVParams* uvp) {
    float m[3][4];
    PSMTXIdentity(m);
    WGL_ComputeUVMtx__FRA3_A4_fPC24K3D_material_tt_UVParamsff(m, uvp, lbl_8054F060, lbl_8054F060);
    out[0] = m[0][0];
    float one = lbl_8054F078;
    out[1] = m[1][0];
    out[2] = m[2][0];
    out[3] = one;
    out[4] = m[0][1];
    out[5] = m[1][1];
    out[6] = m[2][1];
    out[7] = one;
    out[8] = m[0][2];
    out[9] = m[1][2];
    out[10] = m[2][2];
    out[11] = one;
    out[12] = m[0][3];
    out[13] = m[1][3];
    out[14] = m[2][3];
    out[15] = one;
}

// NONMATCHING: 93.8% register allocation of the hoisted zero/induction registers; logic verified
// Cartoon lighting: keep each light's colour in arr2c, replace it by a pure-red luminance code
// (0.x*b + 0.x*r + 0.x*g + 16) that the cartoon TEV stages use as a ramp index, and put the ambient
// intensity (root+0xB8, scaled by lbl_8054F1B0) in the red channel of the ambient colour.
void K3D_material_WiiCartoon::ComputeLightsColorsForCartoon(unsigned long v) {
    _GXColor c;
    for (unsigned long i = 0; i < lbl_8054E10C; i++) {
        fn_8033DDE0(&((K3D_S*)lbl_8054E178)->lights[i], &c);
        memcpy(&arr2c[i], &c, 4);
        float lum = 0.504f * (float)c.g + 0.257f * (float)c.r + 0.098f * (float)c.b;
        c.g = 0;
        c.b = c.a = 0;
        c.r = (unsigned char)((long)lum + 0x10);
        GXInitLightColor(&((K3D_S*)lbl_8054E178)->lights[i], c);
        GXLoadLightObjImm(&((K3D_S*)lbl_8054E178)->lights[i], i ? (1UL << i) : 1UL);
    }
    f4c = v;
    c.b = 0;
    c.g = 0;
    c.r = (unsigned char)(long)(255.0f * *(float*)((char*)lbl_8054E178 + 0xb8));
    fn_8033DE70(4, c);
}

// Inlined WGL_material_MultiLevelNfo::GetSwapModeTable(chan, alpha) + fn_80231C6C(stage, 0, table) and the
// lbl_8054E080 high-water mark update.
#define Ct_SwapTable(chanv, alpha, stg, lbl)                                                                       \
    {                                                                                                              \
        long tbl_;                                                                                                 \
        long i_;                                                                                                   \
        for (i_ = 1; i_ < (long)nfo.f90[0]; i_++) {                                                                \
            if ((chanv) == (long)nfo.f90[i_] && *(unsigned long*)((char*)&nfo + 0x9C + i_ * 4) == (alpha)) {      \
                tbl_ = i_;                                                                                         \
                goto lbl;                                                                                          \
            }                                                                                                      \
        }                                                                                                          \
        if (alpha) {                                                                                               \
            GXSetTevSwapModeTable(nfo.f90[0], 0, 1, 2, chanv);                                                     \
        } else {                                                                                                   \
            GXSetTevSwapModeTable(nfo.f90[0], chanv, chanv, chanv, 3);                                             \
        }                                                                                                          \
        *(long*)((char*)&nfo + 0x94 + (nfo.f90[0] - 1) * 4) = (chanv);                                             \
        *(unsigned long*)((char*)&nfo + 0xA0 + (nfo.f90[0] - 1) * 4) = (alpha);                                    \
        tbl_ = nfo.f90[0];                                                                                         \
        nfo.f90[0] = tbl_ + 1;                                                                                     \
    lbl:                                                                                                           \
        Ct_TevSwapMode(stg, 0, tbl_);                                                                              \
        unsigned long n2_ = lbl_8054E080;                                                                          \
        if (n2_ < (stg) + 1) n2_ = (stg) + 1;                                                                      \
        lbl_8054E080 = n2_;                                                                                        \
    }

// Same, as written in WGL_material_StartLevelTEVBlendDesc (slot = count).
#define Ct_SwapTableL(chanv, alpha, stg, lbl)                                                                       \
    {                                                                                                              \
        long tbl_;                                                                                                 \
        long i_;                                                                                                   \
        for (i_ = 1; i_ < (long)nfo.f90[0]; i_++) {                                                                \
            if ((chanv) == (long)nfo.f90[i_] && *(unsigned long*)((char*)&nfo + 0x9C + i_ * 4) == (alpha)) {      \
                tbl_ = i_;                                                                                         \
                goto lbl;                                                                                          \
            }                                                                                                      \
        }                                                                                                          \
        if (alpha) {                                                                                               \
            GXSetTevSwapModeTable(nfo.f90[0], 0, 1, 2, chanv);                                                     \
        } else {                                                                                                   \
            GXSetTevSwapModeTable(nfo.f90[0], chanv, chanv, chanv, 3);                                             \
        }                                                                                                          \
        *(long*)((char*)&nfo + 0x90 + nfo.f90[0] * 4) = (chanv);                                                \
        *(unsigned long*)((char*)&nfo + 0x9C + nfo.f90[0] * 4) = (alpha);                                       \
        tbl_ = nfo.f90[0];                                                                                         \
        nfo.f90[0] = tbl_ + 1;                                                                                     \
    lbl:                                                                                                           \
        Ct_TevSwapMode(stg, 0, tbl_);                                                                              \
        unsigned long n2_ = lbl_8054E080;                                                                          \
        if (n2_ < (stg) + 1) n2_ = (stg) + 1;                                                                      \
        lbl_8054E080 = n2_;                                                                                        \
    }

// Inlined WGL_material_ApplyIndirectTexture(d, nfo, base).
#define Ct_IndirectTexture(dd, base)                                                                               \
    {                                                                                                              \
        unsigned long ind_;                                                                                        \
        unsigned long unit_;                                                                                       \
        unsigned long coord_;                                                                                      \
        unsigned long lx_;                                                                                         \
        unsigned long ly_;                                                                                         \
        K3D_texture* ref_;                                                                                         \
        float sc_[2];                                                                                              \
        sc_[0] = (dd)->indScaleU * ((float)(dd)->tex0->w * 0.001953125f);                                          \
        sc_[1] = (dd)->indScaleV * ((float)(dd)->tex0->h * 0.001953125f);                                          \
        ref_ = 0;                                                                                                  \
        float mtx_[2][3] = {{0.0f, 0.0f, sc_[0]}, {0.0f, sc_[1], 0.0f}};                                           \
        unit_ = nfo.f08;                                                                                           \
        ((K3D_S*)lbl_8054E178)->SetSampler((dd)->indTex, unit_);                                                   \
        nfo.f08++;                                                                                                 \
        ind_ = nfo.f0c;                                                                                            \
        const K3D_material_template_WiiBasicLevelDesc_* b_ = &(base)[(dd)->indLevel];                              \
        coord_ = nfo.f70[(dd)->indLevel];                                                                          \
        if (((b_->flags >> 18) & 1) == 0) {                                                                        \
            ref_ = b_->tex0;                                                                                       \
            if (ref_ == 0) ref_ = b_->tex1;                                                                        \
        }                                                                                                          \
        if (ref_ == 0) {                                                                                           \
            lx_ = 0;                                                                                               \
            ly_ = 0;                                                                                               \
            GXSetTexCoordScaleManually(coord_, 1, (dd)->indTex->w, (dd)->indTex->h);                               \
            nfo.f80[(dd)->indLevel] = 1;                                                                           \
        } else {                                                                                                   \
            long dw_ = ref_->w / (dd)->indTex->w;                                                                  \
            long dh_ = ref_->h / (dd)->indTex->h;                                                                  \
            lx_ = ((unsigned long)dw_ > 1) ? u32_Log2(dw_) : 0;                                                    \
            ly_ = ((unsigned long)dh_ > 1) ? u32_Log2(dh_) : 0;                                                    \
        }                                                                                                          \
        GXSetIndTexOrder(ind_, coord_, unit_);                                                                     \
        GXSetIndTexCoordScale(ind_, lx_, ly_);                                                                     \
        GXSetIndTexMtx(1, &mtx_[0][0], 1);                                                                         \
        GXSetTevIndirect(nfo.stage, ind_, 0, 7, 1, 0, 0, (dd)->indAddPrev != 0, 0, 0);                             \
        nfo.f0c++;                                                                                                 \
    }

struct K3D {
    void CameraLinearDepthBias(float f);
};

// R4: K3D_material_WiiCartoonMultiTex (levels at +0x20, like K3D_material_WiiMultiTex).
struct K3D_material_WiiCartoonMultiTex_ {
    char p00[4];
    unsigned long f04;                     // +0x04 material flags (bit 2: depth func)
    char p08[0x1c - 0x08];
    unsigned long nLevels;                 // +0x1C
    K3D_material_template_WiiBasicLevelDesc_* levels;   // +0x20
    float depthBias;                       // +0x24
    unsigned long f28;                     // +0x28 flags (bit 27: extra alpha stage)
};

// NONMATCHING: 98.1% register allocation and stack slot order of the inlined helpers; logic verified block by block
// StartLevelBasic of the cartoon material: the generic one-level WGL setup with every helper inlined
// (MultiLevelNfoInit, StartLevelRenderStates for the template and the level, StartLevelChanels,
// ComputeLightsColorsForCartoon, StartLevelSetTextures, the TEV blend description, Mul2X, DepthDark,
// the fade stage of fn_80233668 and StartLevelEndDesc). Without a light map the diffuse lighting is
// replaced by a 2-stage cartoon ramp: texture lookup of the red luminance code written by
// ComputeLightsColorsForCartoon (texgen from COLOR0, sampler root+0x1AE00), modulated by K colours.
void K3D_material_WiiCartoon::StartLevelBasic() {
    unsigned long c474;
    unsigned long c478;
    unsigned long c0;
    WGL_material_MultiLevelNfo& nfo = *(WGL_material_MultiLevelNfo*)((char*)lbl_8054E178 + 0x1B000);
    // WGL_material_MultiLevelNfoInit(nfo, desc)
    {
        K3D_material_template_WiiBasicLevelDesc_* d = desc;
        memset(&nfo, 0, 0xC0);
        nfo.f2c = 4;
        nfo.f30 = 0xA;
        nfo.f34 = 5;
        if (d != 0) {
            nfo.f14 = (d->flags >> 29) & 1;
            nfo.f18 = (d->flags >> 28) & 1;
        }
        nfo.f48 = 2;
    }
    nfo.f48 = 1;
    // WGL_material_StartLevelRenderStates(template, nfo)
    {
        K3D_S* k = (K3D_S*)lbl_8054E178;
        switch (((f04 & 4) != 0) + 2) {
        case 0:
            k->depthFunc = 7;
            break;
        case 1:
            k->depthFunc = 6;
            break;
        case 2:
            k->depthFunc = 3;
            break;
        case 3:
            k->depthFunc = 2;
            break;
        case 4:
            k->depthFunc = 4;
            break;
        case 5:
            k->depthFunc = 1;
            break;
        }
        k->depthDirty = 1;
    }
    c0 = 0;
    Ct_CopyColor((unsigned char*)&nfo.c28, (unsigned char*)&c0);
    if (ROOT_U32(0x418) & 0x80) {
        if (ROOT_U32(0x418) & 0x100) {
            c478 = (ROOT_U32(0x478) & ~0xffUL) | 0xff;
            Ct_CopyColor((unsigned char*)&nfo.c28, (unsigned char*)&c478);
        } else {
            c474 = (ROOT_U32(0x474) & ~0xffUL) | 0xff;
            Ct_CopyColor((unsigned char*)&nfo.c28, (unsigned char*)&c474);
        }
    }
    // WGL_material_StartLevelRenderStates(level, nfo)
    {
        K3D_material_template_WiiBasicLevelDesc_* d = desc;
        unsigned char func = d->alphaFunc;
        switch (d->alphaRef) {
        case 1:
            Ct_AlphaCompare(4, func, 0, 7, 0);
            Ct_ZCompLoc(0);
            break;
        case 2:
            Ct_AlphaCompare(1, func, 0, 7, 0);
            Ct_ZCompLoc(0);
            break;
        case 3:
            Ct_AlphaCompare(2, func, 0, 7, 0);
            Ct_ZCompLoc(0);
            break;
        default:
            Ct_AlphaCompare(7, 0, 1, 7, 0);
            Ct_ZCompLoc(1);
            break;
        }
        switch (d->blend) {
        case 1:
            Ct_Blend1(4, 5);
            break;
        case 2:
            Ct_Blend1(1, 5);
            break;
        case 5:
        case 27:
            Ct_Blend1(1, 1);
            break;
        case 14:
            Ct_Blend1(4, 1);
            break;
        case 6:
            Ct_Blend1(0, 3);
            break;
        case 11:
            Ct_Blend1(0, 2);
            break;
        case 12:
            Ct_Blend1(0, 4);
            break;
        case 13:
            Ct_Blend1(0, 5);
            break;
        case 7:
            Ct_Blend1(5, 4);
            break;
        case 8:
            Ct_Blend1(1, 4);
            break;
        case 17:
            Ct_Blend1(1, 3);
            break;
        case 3:
            Ct_Blend1(6, 7);
            break;
        default: {
            WGL_StateCache_* R = WGL_SC;
            GXSetBlendMode(0, 4, 5, 0);
            R->blendMode = 0;
            R->blendSrc = 4;
            R->blendDst = 5;
            R->blendOp = 0;
            break;
        }
        }
        {
            unsigned long zw;
            if ((d->flags >> 20) & 1) {
                zw = 1;
            } else if ((d->flags >> 19) & 1) {
                zw = 0;
            } else {
                zw = 0;
                if ((unsigned long)d->blend <= 0x1C && (((unsigned long)1 << d->blend) & 0x14600001) != 0) zw = 1;
            }
            K3D_RSZWriteSet(zw);
        }
        {
            unsigned long zc = 0;
            if (((d->flags >> 14) & 1) && (ROOT_U32(0x418) & 0x4000)) zc = 1;
            K3D_RSZCompareSet(zc);
        }
        {
            K3D_S* k = (K3D_S*)lbl_8054E178;
            unsigned char m = d->blend;
            unsigned long st = k->state;
            if (st & 1) {
                switch (m) {
                case 0: case 1: case 2: case 3: case 4: case 7: case 8: case 9: case 10: case 14:
                    if (st != 1) {
                        k->state = 1;
                        Ct_SetFogColor(*(_GXColor*)((char*)k + 0x1AE0C));
                    }
                    break;
                case 5: case 6: case 16: case 17:
                    if (st != 3) {
                        k->state = 3;
                        _GXColor black = {0, 0, 0, 0};
                        Ct_SetFogColor(black);
                    }
                    break;
                case 11:
                    if (st != 5) {
                        k->state = 5;
                        Ct_SetFogColor(*(_GXColor*)&lbl_8054FE9C);
                    }
                    break;
                }
            }
        }
        Ct_DepthApply();
        Ct_ColorUpdate(d->blend != 0x16);
        Ct_AlphaUpdate(d->blend != 0x15);
    }
    // WGL_material_StartLevelChanels(nfo)
    {
        long flag = 0;
        if (nfo.f14 != 0 && nfo.f18 != 0) flag = 1;
        if (flag == 0) {
            nfo.mode = 0;
            switch ((long)ROOT_U32(0x4D8)) {
            case 5:
                nfo.mode++;
            case 3:
                nfo.mode++;
            case 2:
                nfo.mode++;
            case 1:
                if (ROOT_U32(0x424) & 0x8) nfo.f10 |= 0x8;
                if (ROOT_U32(0x424) & 0x10) nfo.f10 |= 0x10;
                break;
            }
        }
        {
            unsigned long p = ROOT_U32(0x430);
            if (p != 0 && *(unsigned long*)(p + 0xF4) != 0 && (ROOT_U32(0x418) & 0x200) && (ROOT_U32(0x424) & 0x4)) {
                nfo.f20 = 1;
            } else {
                nfo.f20 = 0;
            }
        }
        if (nfo.f14 == 0 && (ROOT_U32(0x1B2C0) != 0 || ROOT_U32(0x1B2C4) != 0)) {
            ROOT_U32(0x1B2C8) = 1;
            fn_8033DF50(4, *(_GXColor*)&lbl_8054FEA0);
            _GXColor col;
            *(unsigned long*)&col = 0;
            nfo.f24 = (nfo.f10 & 0x18) != 0;
            col.r = ((_GXColor*)&nfo.c28)->r;
            col.g = ((_GXColor*)&nfo.c28)->g;
            col.b = ((_GXColor*)&nfo.c28)->b;
            fn_8033DE70(4, col);
            long amb = (nfo.f10 & 0x18) != 0;
            fn_8033E060(2, 0, 0, amb, 0, 0, 2);
            long attn = 2;
            if (lbl_8054E100 != 0) attn = 1;
            fn_8033E060(0, 1, amb, 0, ROOT_U32(0x1B2C0), nfo.f48, attn);
            if (ROOT_U32(0x1B2C4) != 0) {
                Ct_NumChans(2);
                fn_8033DF50(5, *(_GXColor*)&lbl_8054FEA4);
                _GXColor zero;
                *(unsigned long*)&zero = 0;
                fn_8033DE70(5, zero);
                fn_8033E060(3, 0, 0, 0, 0, 2, 1);
                fn_8033E060(1, 1, 0, 0, ROOT_U32(0x1B2C4), 2, 1);
            } else {
                Ct_NumChans(1);
            }
            nfo.f10 |= 0x20;
        } else {
            ROOT_U32(0x1B2C8) = 0;
            nfo.f24 = 1;
            long n = 1;
            if ((unsigned long)(nfo.mode - 1) <= 1) goto chan4;
            if (nfo.mode == 3) {
                fn_8033E060(5, 0, 0, 1, 0, 0, 2);
                n = 2;
            chan4:
                fn_8033E060(4, 0, 0, 1, 0, 0, 2);
                Ct_NumChans(n);
            } else if ((nfo.f10 & 0x18) != 0) {
                fn_8033E060(4, 0, 0, 1, 0, 0, 2);
                Ct_NumChans(1);
            } else {
                nfo.f24 = 0;
                fn_8033DF50(4, *(_GXColor*)&nfo.c28);
                fn_8033E060(4, 0, 0, 0, 0, 0, 2);
                Ct_NumChans(1);
            }
        }
    }
    // ComputeLightsColorsForCartoon(nfo.c28)
    {
        unsigned long v = nfo.c28;
        _GXColor c;
        for (unsigned long i = 0; i < lbl_8054E10C; i++) {
            fn_8033DDE0(&((K3D_S*)lbl_8054E178)->lights[i], &c);
            memcpy(&arr2c[i], &c, 4);
            float lum = 0.504f * (float)c.g + 0.257f * (float)c.r + 0.098f * (float)c.b;
            c.g = 0;
            c.a = 0;
            c.b = 0;
            c.r = (unsigned char)((long)lum + 0x10);
            GXInitLightColor(&((K3D_S*)lbl_8054E178)->lights[i], c);
            GXLoadLightObjImm(&((K3D_S*)lbl_8054E178)->lights[i], i ? (1UL << i) : 1UL);
        }
        f4c = v;
        c.b = 0;
        c.g = 0;
        c.r = (unsigned char)(long)(255.0f * ROOT_F32(0xb8));
        fn_8033DE70(4, c);
    }
    // WGL_material_StartLevelSetTextures(level, nfo)
    {
        K3D_material_template_WiiBasicLevelDesc_* d = desc;
        unsigned long has0t = (d->flags >> 30) & 1;
        if (has0t != 0 || ((d->flags >> 18) & 1) != 0) {
            if (has0t != 0) {
                ((K3D_S*)lbl_8054E178)->SetSampler(d->tex0, 0);
                nfo.f08++;
            }
            nfo.f10 |= WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)d->uv, (_GXTexCoordID)0, lbl_8054F060,
                                            lbl_8054F060);
            nfo.f38 = 0;
            nfo.f70[0] = 0;
            nfo.f04++;
        }
        if (((d->flags >> 18) & 1) == 0 && ((d->flags >> 21) & 1) != 0) {
            ((K3D_S*)lbl_8054E178)->SetSampler(d->tex1, nfo.f08);
            nfo.f3c = nfo.f08;
            nfo.f08++;
            if (has0t == 0 || (d->tex0 != 0 && (d->tex0->w != d->tex1->w || d->tex0->h != d->tex1->h))) {
                nfo.f38 = nfo.f04;
                nfo.f10 |= WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)d->uv, (_GXTexCoordID)nfo.f38,
                                                lbl_8054F060, lbl_8054F060);
                nfo.f04++;
            }
        }
        if (nfo.f20 != 0) {
            if (WGL_StartLevel_SetUVLightMap((_GXTexCoordID)nfo.f04) != 0) nfo.f04++;
            ((K3D_S*)lbl_8054E178)->SetSampler(*(K3D_texture**)(ROOT_U32(0x430) + 0xF4), nfo.f08);
            nfo.f40 = nfo.f04 - 1;
            nfo.f44 = nfo.f08;
            nfo.f08++;
        }
    }
    // cartoon ramp texture (indexed by the red channel of the lit vertex colour)
    if (nfo.f20 == 0) {
        GXSetTexCoordGen2(nfo.f04, 0xA, 0x13, 0x3C, 0, 0x7D);
        nfo.f04++;
        GXLoadTexObj(*(void**)((char*)lbl_8054E178 + 0x1AE00), nfo.f08);
        nfo.f08++;
    }
    {
        K3D_material_template_WiiBasicLevelDesc_* d = desc;
        _GXTevKColorSel ks0 = (_GXTevKColorSel)0xC;
        _GXTevKColorSel ks1 = (_GXTevKColorSel)0xD;
        if (nfo.f20 != 0) {
            // WGL_material_StartLevelTEVDiffuseLighting
            nfo.stage = 0;
            nfo.fac = d->blend;
            if (ROOT_U32(0x1B2C8) == 0) {
                WGL_VTXColorTEVSetting(nfo, *(_GXChannelID*)&nfo.f2c, *(_GXTevColorArg*)&nfo.f30,
                                       *(_GXTevAlphaArg*)&nfo.f34);
            }
        } else {
            nfo.stage = 0;
            nfo.fac = d->blend;
            nfo.f2c = 4;
            nfo.f30 = 0;
            nfo.f34 = 0;
            nfo.KColorSetC(ks0, ROOT_U32(0xA4));
            GXSetTevKColorSel(nfo.stage, ks0);
            fn_8033F820(nfo.stage, 0xF, 8, 0xE, 0xF);
            fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 0);
            fn_8033F860(nfo.stage, 7, 7, 7, 5);
            fn_8033F900(nfo.stage, 0, 0, 0, 1, 0);
            fn_8033FCC0(nfo.stage, nfo.f04 - 1, nfo.f08 - 1, 4);
            nfo.stage++;
            nfo.KColorSetC(ks1, nfo.c28);
            GXSetTevKColorSel(nfo.stage, ks1);
            fn_8033F820(nfo.stage, 0xE, 0xC, 0, 0xE);
            fn_8033F8A0(nfo.stage, 0, 0, 0, 1, 0);
            fn_8033F860(nfo.stage, 7, 7, 7, 0);
            fn_8033F900(nfo.stage, 0, 0, 0, 1, 0);
            fn_8033FCC0(nfo.stage, 0xFF, 0xFF, 0xFF);
            nfo.stage++;
        }
    }
    // TEV blend description of the level (fn_8023101C, mode != 0)
    {
        K3D_material_template_WiiBasicLevelDesc_* d = desc;
        unsigned long stage;
        long doAlpha;
        long doColor;
        unsigned long has0;
        unsigned long kAlphaOnly;
        unsigned long kColorOnly;
        long sub26;
        long sub28;
        unsigned long c28;
        _GXTevAlphaArg aa;
        _GXTevColorArg ca;
        _GXChannelID ch;
        doColor = (d->color & 0xFFFFFF00) != 0xFFFFFF00;
        unsigned long fl = d->flags;
        doAlpha = ((unsigned char*)&d->color)[3] != 0xFF;
        stage = nfo.stage;
        ch = (_GXChannelID)nfo.f2c;
        ca = (_GXTevColorArg)nfo.f30;
        aa = (_GXTevAlphaArg)nfo.f34;
        kColorOnly = fl & 0x20000000;
        kAlphaOnly = fl & 0x10000000;
        has0 = (fl >> 30) & 1;
        unsigned char bl = d->blend;
        c28 = nfo.c28;
        nfo.f90[0] = 1;
        sub26 = bl == 0x1A;
        sub28 = bl == 0x1C;
        for (long i = 1; i < 4; i++) nfo.f90[i] = 4;
        nfo.f4c = 0;
        if (lbl_8054E080 != 0) {
            for (unsigned long s = 0; s < 0x10; s++) Ct_TevSwapMode(s, 0, 0);
            lbl_8054E080 = 0;
        }
        if (nfo.f24 != 0 && (c28 & 0xFFFFFF00) != 0) {
            nfo.kcol[3] = c28;
            nfo.h6c |= 0xF000;
            GXSetTevKColorSel(stage, 0xF);
            fn_8033FCC0(stage, 0xFF, 0xFF, ch);
            fn_8033F820(stage, 0xF, 0xC, 0xE, ca);
            fn_8033F860(stage, 7, 7, 7, aa);
            fn_8033F8A0(stage, 0, 0, 0, 1, 1);
            fn_8033F900(stage, 0, 0, 0, 1, 1);
            nfo.stage++;
            stage = nfo.stage;
            if (ROOT_U32(0x1B2C8) != 0 && ROOT_U32(0x1B2C4) != 0) {
                fn_8033FCC0(stage, 0xFF, 0xFF, 5);
                fn_8033F820(stage, 0xF, 0xC, 0xA, 2);
                fn_8033F860(stage, 7, 7, 7, 1);
                fn_8033F8A0(stage, 1, 0, 0, 1, 1);
                fn_8033F900(stage, 0, 0, 0, 1, 1);
                nfo.stage++;
                stage = nfo.stage;
            }
            ch = (_GXChannelID)0xFF;
            ca = (_GXTevColorArg)2;
            aa = (_GXTevAlphaArg)1;
        } else if (ROOT_U32(0x1B2C8) != 0 && ROOT_U32(0x1B2C4) != 0) {
            if (ch == 4) {
                fn_8033FCC0(stage, 0xFF, 0xFF, ch);
                fn_8033F820(stage, 0xF, 0xF, 0xF, ca);
                fn_8033F860(stage, 7, 7, 7, aa);
                fn_8033F8A0(stage, 0, 0, 0, 1, 1);
                fn_8033F900(stage, 0, 0, 0, 1, 1);
                nfo.stage++;
                stage = nfo.stage;
                ca = (_GXTevColorArg)2;
                aa = (_GXTevAlphaArg)1;
            }
            fn_8033FCC0(stage, 0xFF, 0xFF, 5);
            fn_8033F820(stage, 0xF, 0xC, 0xA, ca);
            fn_8033F860(stage, 7, 7, 7, aa);
            fn_8033F8A0(stage, 1, 0, 0, 1, 1);
            fn_8033F900(stage, 0, 0, 0, 1, 1);
            nfo.stage++;
            stage = nfo.stage;
            ch = (_GXChannelID)0xFF;
            ca = (_GXTevColorArg)2;
            aa = (_GXTevAlphaArg)1;
        }
        if (*(long*)(ROOT_U32(0x8E4) + 0x18) != 0) {
            WGL_InstanceVTXColorTEVSetting(nfo, ch, ca, aa);
            stage = nfo.stage;
        }
        nfo.kcol[2] = d->color;
        nfo.h6c |= 0xF00;
        GXSetTevKAlphaSel(stage, 0x1E);
        GXSetTevKColorSel(stage, 0xE);
        nfo.f2c = ch;
        nfo.f30 = ca;
        nfo.f34 = aa;
        if (kColorOnly != 0) ca = (_GXTevColorArg)0xE;
        if (kAlphaOnly != 0) aa = (_GXTevAlphaArg)6;
        if (nfo.f20 != 0) {
            fn_8033F820(stage, 0xF, 8, 0xC, ca);
            fn_8033F860(stage, 7, 7, 7, aa);
            fn_8033FCC0(stage, nfo.f40, nfo.f44, ch);
            fn_8033F8A0(stage, 0, 0, 0, 1, 1);
            fn_8033F900(stage, 0, 0, 0, 1, 1);
            ch = (_GXChannelID)0xFF;
            ca = (_GXTevColorArg)2;
            aa = (_GXTevAlphaArg)1;
            nfo.f10 |= 6;
            nfo.stage++;
            stage = nfo.stage;
            doColor = doColor && kColorOnly == 0;
            doAlpha = doAlpha && kAlphaOnly == 0;
            nfo.f2c = ch;
            nfo.f30 = ca;
            nfo.f34 = aa;
        }
        if (((d->flags >> 18) & 1) == 0) {
            if (((d->flags >> 23) & 1) != 0) {
                fn_8033FCC0(stage, nfo.f38, nfo.f3c, ch);
                fn_8033F820(stage, 0xF, ca, 0xC, 0xF);
                if (((d->flags >> 26) & 1) != 0) {
                    fn_8033F860(stage, aa, 7, 4, 7);
                } else {
                    fn_8033F860(stage, 7, aa, 4, 7);
                }
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                long swap = (d->flags >> 16) & 3;
                if (d->tex1->fmt == 0x1B) swap = 2;
                nfo.f4c = swap;
                if (d->tex1 != 0 && swap != 0) {
                    long chan;
                    switch (swap) {
                    case 3:
                        chan = 0;
                        break;
                    case 2:
                        chan = 1;
                        break;
                    default:
                        chan = 2;
                        break;
                    }
                    // inlined GetSwapModeTable(chan, 1)
                    long tbl;
                    long i;
                    for (i = 1; i < (long)nfo.f90[0]; i++) {
                        if (chan == (long)nfo.f90[i] && *(unsigned long*)((char*)&nfo + 0x9C + i * 4) == 1) {
                            tbl = i;
                            goto found1;
                        }
                    }
                    GXSetTevSwapModeTable(nfo.f90[0], 0, 1, 2, chan);
                    *(long*)((char*)&nfo + 0x94 + (nfo.f90[0] - 1) * 4) = chan;
                    *(unsigned long*)((char*)&nfo + 0xA0 + (nfo.f90[0] - 1) * 4) = 1;
                    tbl = nfo.f90[0];
                    nfo.f90[0] = tbl + 1;
                found1:
                    Ct_TevSwapMode(stage, 0, tbl);
                    unsigned long n2 = lbl_8054E080;
                    if (n2 < stage + 1) n2 = stage + 1;
                    lbl_8054E080 = n2;
                }
                doColor = doColor && kColorOnly == 0;
                doAlpha = doAlpha && kAlphaOnly == 0;
                nfo.stage++;
                stage = nfo.stage;
                ch = (_GXChannelID)0xFF;
                ca = (_GXTevColorArg)0;
                aa = (_GXTevAlphaArg)0;
            }
            if (has0 != 0) {
                long chan;
                switch ((long)((d->flags >> 12) & 3)) {
                case 0:
                    goto noSwap;
                case 3:
                    chan = 0;
                    break;
                case 2:
                    chan = 1;
                    break;
                default:
                    chan = 2;
                    break;
                }
                {
                    // inlined GetSwapModeTable(chan, 0)
                    long tbl;
                    long i;
                    for (i = 1; i < (long)nfo.f90[0]; i++) {
                        if (chan == (long)nfo.f90[i] && *(unsigned long*)((char*)&nfo + 0x9C + i * 4) == 0) {
                            tbl = i;
                            goto found0;
                        }
                    }
                    GXSetTevSwapModeTable(nfo.f90[0], chan, chan, chan, 3);
                    *(long*)((char*)&nfo + 0x94 + (nfo.f90[0] - 1) * 4) = chan;
                    *(unsigned long*)((char*)&nfo + 0xA0 + (nfo.f90[0] - 1) * 4) = 0;
                    tbl = nfo.f90[0];
                    nfo.f90[0] = tbl + 1;
                found0:
                    Ct_TevSwapMode(stage, 0, tbl);
                    unsigned long n2 = lbl_8054E080;
                    if (n2 < stage + 1) n2 = stage + 1;
                    lbl_8054E080 = n2;
                }
            noSwap:
                if (d->indTex != 0) {
                    // WGL_material_ApplyIndirectTexture(level, nfo, level)
                    unsigned long ind;
                    unsigned long unit;
                    unsigned long coord;
                    unsigned long lx;
                    unsigned long ly;
                    K3D_texture* ref;
                    float sc[2];
                    sc[0] = d->indScaleU * ((float)d->tex0->w * lbl_8054FE4C);
                    sc[1] = d->indScaleV * ((float)d->tex0->h * lbl_8054FE4C);
                    ref = 0;
                    float mtx[2][3] = {{0.0f, 0.0f, sc[0]}, {0.0f, sc[1], 0.0f}};
                    unit = nfo.f08;
                    ((K3D_S*)lbl_8054E178)->SetSampler(d->indTex, unit);
                    nfo.f08++;
                    ind = nfo.f0c;
                    const K3D_material_template_WiiBasicLevelDesc_* b = &d[d->indLevel];
                    coord = nfo.f70[d->indLevel];
                    if (((b->flags >> 18) & 1) == 0) {
                        ref = b->tex0;
                        if (ref == 0) ref = b->tex1;
                    }
                    if (ref == 0) {
                        lx = 0;
                        ly = 0;
                        GXSetTexCoordScaleManually(coord, 1, d->indTex->w, d->indTex->h);
                        nfo.f80[d->indLevel] = 1;
                    } else {
                        long dw = ref->w / d->indTex->w;
                        long dh = ref->h / d->indTex->h;
                        lx = ((unsigned long)dw > 1) ? u32_Log2(dw) : 0;
                        ly = ((unsigned long)dh > 1) ? u32_Log2(dh) : 0;
                    }
                    GXSetIndTexOrder(ind, coord, unit);
                    GXSetIndTexCoordScale(ind, lx, ly);
                    GXSetIndTexMtx(1, &mtx[0][0], 1);
                    GXSetTevIndirect(nfo.stage, ind, 0, 7, 1, 0, 0, d->indAddPrev != 0, 0, 0);
                    nfo.f0c++;
                }
                K3D_texture* t0 = d->tex0;
                long isTex = 0;
                if (t0 != 0 && t0->fmt != 0x11) isTex = 1;
                long arg = 0xC;
                if (isTex != 0) arg = 8;
                fn_8033FCC0(stage, 0, 0, ch);
                if (((d->flags >> 25) & 1) != 0) {
                    fn_8033F820(stage, ca, 0xF, arg, 0xF);
                } else {
                    fn_8033F820(stage, 0xF, ca, arg, 0xF);
                }
                if (((d->flags >> 24) & 1) != 0) {
                    fn_8033F860(stage, 7, 7, 7, nfo.f34);
                } else if (((d->flags >> 23) & 1) != 0) {
                    fn_8033F860(stage, 7, 7, 7, aa);
                } else if (((d->flags >> 27) & 1) != 0) {
                    fn_8033F860(stage, aa, 7, 4, 7);
                } else {
                    fn_8033F860(stage, 7, aa, 4, 7);
                }
                fn_8033F8A0(stage, 0, 0, sub26, 1, 0);
                fn_8033F900(stage, 0, 0, sub28, 1, 0);
                doColor = doColor && kColorOnly == 0;
                doAlpha = doAlpha && kAlphaOnly == 0;
                nfo.stage++;
                stage = nfo.stage;
                ch = (_GXChannelID)0xFF;
                ca = (_GXTevColorArg)0;
                aa = (_GXTevAlphaArg)0;
            }
            if (doColor != 0 || doAlpha != 0 || (has0 == 0 && ((d->flags >> 23) & 1) == 0)) {
                GXSetTevKAlphaSel(stage, 0x1E);
                GXSetTevKColorSel(stage, 0xE);
                fn_8033FCC0(stage, 0xFF, 0xFF, ch);
                if (doColor == 0) {
                    fn_8033F820(stage, 0xF, 0xF, 0xF, ca);
                } else if (kColorOnly != 0) {
                    fn_8033F820(stage, 0xF, 0xF, 0xF, 0xE);
                } else {
                    fn_8033F820(stage, 0xF, ca, 0xE, 0xF);
                }
                if (doAlpha == 0) {
                    fn_8033F860(stage, 7, 7, 7, aa);
                } else if (kAlphaOnly != 0) {
                    fn_8033F860(stage, 7, 7, 7, 6);
                } else {
                    fn_8033F860(stage, 7, aa, 6, 7);
                }
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                nfo.stage++;
                stage = nfo.stage;
            }
            if (nfo.f1c != 0 && ((d->flags >> 23) & 1) != 0) {
                GXSetTevKAlphaSel(stage, 0x1E);
                fn_8033FCC0(stage, 0xFF, 0xFF, ch);
                fn_8033F820(stage, 0xF, 0xF, 0xF, ca);
                fn_8033F860(stage, 7, aa, 6, 7);
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                nfo.stage++;
                unsigned long st2 = nfo.stage;
                ch = (_GXChannelID)0xFF;
                ca = (_GXTevColorArg)0;
                aa = (_GXTevAlphaArg)0;
                if (kAlphaOnly == 0) {
                    fn_8033FCC0(nfo.stage, 0xFF, 0xFF, nfo.f2c);
                    fn_8033F820(nfo.stage, 0xF, 0xF, 0xF, 0);
                    fn_8033F860(nfo.stage, 7, nfo.f34, 0, 7);
                    fn_8033F8A0(st2, 0, 0, 0, 1, 0);
                    fn_8033F900(st2, 0, 0, 0, 1, 0);
                    nfo.stage++;
                }
            }
        }
    }
    // WGL_material_Mul2X(nfo, true)
    if (ROOT_U32(0xDC) != 0) {
        long v = nfo.stage;
        fn_8033FCC0(v, 0xFF, 0xFF, 0xFF);
        fn_8033F820(v, 0xF, 0xF, 0xF, 0);
        fn_8033F860(v, 7, 7, 7, 0);
        fn_8033F8A0(v, 0, 0, 1, 1, 0);
        fn_8033F900(v, 0, 0, 0, 1, 0);
        nfo.stage++;
    }
    // WGL_material_StartLevelDepthDark
    if (nfo.stage == 0) {
        nfo.stage = 1;
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    if (ROOT_F32(0x98) > ROOT_F32(0x9C)) {
        unsigned long lo;
        unsigned long fid;
        unsigned long rid;
        unsigned long colour = ROOT_U32(0xA0);
        rid = nfo.f08;
        fid = nfo.f04;
        GXLoadTexObj(*(void**)((char*)lbl_8054E178 + 0x1ADF8), rid);
        WGL_DepthDark((_GXTexCoordID)fid, ROOT_F32(0x98), ROOT_F32(0x9C));
        nfo.f58 = nfo.f04;
        if (nfo.fac == 2) {
            lo = colour & 0xFF;
            ABGR_u32_Mul(colour & 0xFFFFFF00, (float)lo * lbl_8054F368);
            colour = (colour & 0xFFFFFF00) | lo;
        }
        unsigned long tc = colour;
        GXSetTevColor(3, &tc);
        long st = nfo.stage;
        fn_8033FCC0(st, fid, rid, 0xFF);
        fn_8033F820(st, 6, 0, 8, 0xF);
        fn_8033F860(st, 7, 7, 7, 0);
        fn_8033F8A0(st, 0, 0, 0, 1, 0);
        fn_8033F900(st, 0, 0, 0, 1, 0);
        nfo.stage++;
        nfo.f04++;
        nfo.f08++;
    }
    // fn_80233668(level, nfo): fade stage driven by root+0x430 (+0xE0 enable, +0xE4 amount)
    {
        K3D_material_template_WiiBasicLevelDesc_* d = desc;
        void* p = *(void**)((char*)lbl_8054E178 + 0x430);
        if (p != 0 && *(unsigned long*)((char*)p + 0xE0) != 0) {
            float f31 = *(float*)((char*)p + 0xE4);
            if (0.0f != f31) {
                long st = nfo.stage;
                fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
                unsigned char t = d->blend;
                if (t == 0x0B || t == 0x0F) {
                    GXSetTevKColorSel(st, fn_802A61DC(7.0f * f31));
                    fn_8033F820(st, 0xF, 0, 0xC, 0xE);
                    fn_8033F860(st, 7, 7, 7, 0);
                    fn_8033F8A0(st, 0, 0, 0, 1, 0);
                    fn_8033F900(st, 0, 0, 0, 1, 0);
                } else if ((unsigned char)(t + 0xFB) <= 1) {
                    GXSetTevKColorSel(st, 7 - fn_802A61DC(7.0f * f31));
                    fn_8033F820(st, 0xF, 0, 0xE, 0xF);
                    fn_8033F860(st, 7, 7, 7, 0);
                    fn_8033F8A0(st, 0, 0, 0, 1, 0);
                    fn_8033F900(st, 0, 0, 0, 1, 0);
                } else {
                    Ct_Blend1(4, 5);
                    K3D_RSZWriteSet(0);
                    Ct_DepthApply();
                    GXSetTevKAlphaSel(st, 7 - fn_802A61DC(7.0f * f31));
                    fn_8033F820(st, 0xF, 0xF, 0xF, 0);
                    if (d->blend == 0 && d->alphaRef == 0) {
                        fn_8033F860(st, 7, 7, 7, 6);
                    } else {
                        fn_8033F860(st, 7, 0, 6, 7);
                    }
                    fn_8033F8A0(st, 0, 0, 0, 1, 0);
                    fn_8033F900(st, 0, 0, 0, 1, 0);
                }
                nfo.stage++;
            }
        }
    }
    // WGL_material_StartLevelEndDesc
    if (nfo.stage == 0) {
        nfo.stage = 1;
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    ROOT_U32(0x424) &= ~(~nfo.f10 & 0x3E);
    ROOT_U32(0x424) &= 0xF0000FFF;
    ROOT_U32(0x424) |= nfo.f10 & 0x0FFFF000;
    {
        unsigned char n = (unsigned char)nfo.stage;
        WGL_StateCache_* R = WGL_SC;
        if (R->numTevStages != n || R->force != 0) {
            R->numTevStages = n;
            fn_8033FE20(n);
        }
    }
    {
        unsigned long n = nfo.f04;
        void* base = lbl_8054E1C8;
        *(unsigned char*)((char*)base + 0xA9) = (unsigned char)n;
        fn_8033C280((unsigned char)n, base);
    }
    {
        unsigned char n = (unsigned char)nfo.f0c;
        WGL_StateCache_* R = WGL_SC;
        if (R->numIndStages != n || R->force != 0) {
            R->numIndStages = n;
            GXSetNumIndStages(n);
        }
    }
    {
        unsigned long k0 = nfo.kcol[0];
        GXSetTevKColor(0, &k0);
        unsigned long k1 = nfo.kcol[1];
        GXSetTevKColor(1, &k1);
        unsigned long k2 = nfo.kcol[2];
        GXSetTevKColor(2, &k2);
        unsigned long k3 = nfo.kcol[3];
        GXSetTevKColor(3, &k3);
    }
}

// NONMATCHING: 98.8% light loop register allocation (loop counter and offset order)
void K3D_material_WiiCartoon::EndLevel() {
    ((K3D_material_WiiMultiTex*)this)->EndLevel();
    unsigned long off = 0;
    unsigned long i = 0;
    for (; i < lbl_8054E10C; i++, off += 0x40) {
        GXInitLightColor((GXLightObj*)((char*)lbl_8054E178 + 0x1B0C0 + off), *(_GXColor*)&arr2c[i]);
        GXLoadLightObjImm((GXLightObj*)((char*)lbl_8054E178 + 0x1B0C0 + off), i ? (1UL << i) : 1UL);
    }
    fn_8033DE70(4, *(_GXColor*)&f4c);
}

// NONMATCHING: 97.5% register allocation, stack slot order and a few re-reads of the swap-table count; logic verified
// fn_8023CF8C (R4: K3D_material_WiiCartoonMultiTex::StartLevelBasic): K3D_material_WiiMultiTex::StartLevelBasic
// for the cartoon multi-texture material with every WGL helper inlined (render states, channels, textures, the
// level-0 TEV description fn_8023101C with mode 0, WGL_material_StartLevelTEVBlendDesc for the other levels,
// Mul2X, DepthDark, fn_80233668, EndDesc). Without a light map, TEV stages 0 and 1 are reserved before the
// level stages and filled at the end with the cartoon ramp (red luminance code -> ramp texture, K colour).
extern "C" void fn_8023CF8C(K3D_material_WiiCartoonMultiTex_* self) {
    unsigned long st;
    long aArg;
    long A;
    unsigned long smp0;
    unsigned long tc0;
    unsigned long s38;
    long useInd;
    unsigned long s3c;
    long B;
    unsigned long c474;
    unsigned long c478;
    unsigned long c0;
    WGL_material_MultiLevelNfo& nfo = *(WGL_material_MultiLevelNfo*)((char*)lbl_8054E178 + 0x1B000);
    // WGL_material_MultiLevelNfoInit(nfo, 0)
    memset(&nfo, 0, 0xC0);
    nfo.f2c = 4;
    nfo.f30 = 0xA;
    nfo.f34 = 5;
    nfo.f48 = 2;
    nfo.f1c = ((self->f28 >> 27) & 1) != 0;
    nfo.f14 = 1;
    nfo.f18 = 1;
    for (unsigned long i = 0; i < self->nLevels; i++) {
        nfo.f14 &= (self->levels[i].flags >> 29) & 1;
        nfo.f18 &= (self->levels[i].flags >> 28) & 1;
    }
    nfo.f48 = 1;
    ((K3D*)lbl_8054E178)->CameraLinearDepthBias(self->depthBias);
    // WGL_material_StartLevelRenderStates(template, nfo)
    {
        K3D_S* k = (K3D_S*)lbl_8054E178;
        switch (((self->f04 & 4) != 0) + 2) {
        case 0:
            k->depthFunc = 7;
            break;
        case 1:
            k->depthFunc = 6;
            break;
        case 2:
            k->depthFunc = 3;
            break;
        case 3:
            k->depthFunc = 2;
            break;
        case 4:
            k->depthFunc = 4;
            break;
        case 5:
            k->depthFunc = 1;
            break;
        }
        k->depthDirty = 1;
    }
    c0 = 0;
    Ct_CopyColor((unsigned char*)&nfo.c28, (unsigned char*)&c0);
    if (ROOT_U32(0x418) & 0x80) {
        if (ROOT_U32(0x418) & 0x100) {
            c478 = (ROOT_U32(0x478) & ~0xffUL) | 0xff;
            Ct_CopyColor((unsigned char*)&nfo.c28, (unsigned char*)&c478);
        } else {
            c474 = (ROOT_U32(0x474) & ~0xffUL) | 0xff;
            Ct_CopyColor((unsigned char*)&nfo.c28, (unsigned char*)&c474);
        }
    }
    // WGL_material_StartLevelRenderStates(level, nfo)
    {
        K3D_material_template_WiiBasicLevelDesc_* d = self->levels;
        unsigned char func = d->alphaFunc;
        switch (d->alphaRef) {
        case 1:
            Ct_AlphaCompare(4, func, 0, 7, 0);
            Ct_ZCompLoc(0);
            break;
        case 2:
            Ct_AlphaCompare(1, func, 0, 7, 0);
            Ct_ZCompLoc(0);
            break;
        case 3:
            Ct_AlphaCompare(2, func, 0, 7, 0);
            Ct_ZCompLoc(0);
            break;
        default:
            Ct_AlphaCompare(7, 0, 1, 7, 0);
            Ct_ZCompLoc(1);
            break;
        }
        switch (d->blend) {
        case 1:
            Ct_Blend1(4, 5);
            break;
        case 2:
            Ct_Blend1(1, 5);
            break;
        case 5:
        case 27:
            Ct_Blend1(1, 1);
            break;
        case 14:
            Ct_Blend1(4, 1);
            break;
        case 6:
            Ct_Blend1(0, 3);
            break;
        case 11:
            Ct_Blend1(0, 2);
            break;
        case 12:
            Ct_Blend1(0, 4);
            break;
        case 13:
            Ct_Blend1(0, 5);
            break;
        case 7:
            Ct_Blend1(5, 4);
            break;
        case 8:
            Ct_Blend1(1, 4);
            break;
        case 17:
            Ct_Blend1(1, 3);
            break;
        case 3:
            Ct_Blend1(6, 7);
            break;
        default: {
            WGL_StateCache_* R = WGL_SC;
            GXSetBlendMode(0, 4, 5, 0);
            R->blendMode = 0;
            R->blendSrc = 4;
            R->blendDst = 5;
            R->blendOp = 0;
            break;
        }
        }
        {
            unsigned long zw;
            if ((d->flags >> 20) & 1) {
                zw = 1;
            } else if ((d->flags >> 19) & 1) {
                zw = 0;
            } else {
                zw = 0;
                if ((unsigned long)d->blend <= 0x1C && (((unsigned long)1 << d->blend) & 0x14600001) != 0) zw = 1;
            }
            K3D_RSZWriteSet(zw);
        }
        {
            unsigned long zc = 0;
            if (((d->flags >> 14) & 1) && (ROOT_U32(0x418) & 0x4000)) zc = 1;
            K3D_RSZCompareSet(zc);
        }
        {
            K3D_S* k = (K3D_S*)lbl_8054E178;
            unsigned char m = d->blend;
            unsigned long st = k->state;
            if (st & 1) {
                switch (m) {
                case 0: case 1: case 2: case 3: case 4: case 7: case 8: case 9: case 10: case 14:
                    if (st != 1) {
                        k->state = 1;
                        Ct_SetFogColor(*(_GXColor*)((char*)k + 0x1AE0C));
                    }
                    break;
                case 5: case 6: case 16: case 17:
                    if (st != 3) {
                        k->state = 3;
                        _GXColor black = {0, 0, 0, 0};
                        Ct_SetFogColor(black);
                    }
                    break;
                case 11:
                    if (st != 5) {
                        k->state = 5;
                        Ct_SetFogColor(*(_GXColor*)&lbl_8054FE9C);
                    }
                    break;
                }
            }
        }
        Ct_DepthApply();
        Ct_ColorUpdate(d->blend != 0x16);
        Ct_AlphaUpdate(d->blend != 0x15);
    }
    // WGL_material_StartLevelChanels(nfo)
    {
        long flag = 0;
        if (nfo.f14 != 0 && nfo.f18 != 0) flag = 1;
        if (flag == 0) {
            nfo.mode = 0;
            switch ((long)ROOT_U32(0x4D8)) {
            case 5:
                nfo.mode++;
            case 3:
                nfo.mode++;
            case 2:
                nfo.mode++;
            case 1:
                if (ROOT_U32(0x424) & 0x8) nfo.f10 |= 0x8;
                if (ROOT_U32(0x424) & 0x10) nfo.f10 |= 0x10;
                break;
            }
        }
        {
            unsigned long p = ROOT_U32(0x430);
            if (p != 0 && *(unsigned long*)(p + 0xF4) != 0 && (ROOT_U32(0x418) & 0x200) && (ROOT_U32(0x424) & 0x4)) {
                nfo.f20 = 1;
            } else {
                nfo.f20 = 0;
            }
        }
        if (nfo.f14 == 0 && (ROOT_U32(0x1B2C0) != 0 || ROOT_U32(0x1B2C4) != 0)) {
            ROOT_U32(0x1B2C8) = 1;
            fn_8033DF50(4, *(_GXColor*)&lbl_8054FEA0);
            _GXColor col;
            *(unsigned long*)&col = 0;
            nfo.f24 = (nfo.f10 & 0x18) != 0;
            col.r = ((_GXColor*)&nfo.c28)->r;
            col.g = ((_GXColor*)&nfo.c28)->g;
            col.b = ((_GXColor*)&nfo.c28)->b;
            fn_8033DE70(4, col);
            long amb = (nfo.f10 & 0x18) != 0;
            fn_8033E060(2, 0, 0, amb, 0, 0, 2);
            long attn = 2;
            if (lbl_8054E100 != 0) attn = 1;
            fn_8033E060(0, 1, amb, 0, ROOT_U32(0x1B2C0), nfo.f48, attn);
            if (ROOT_U32(0x1B2C4) != 0) {
                Ct_NumChans(2);
                fn_8033DF50(5, *(_GXColor*)&lbl_8054FEA4);
                _GXColor zero;
                *(unsigned long*)&zero = 0;
                fn_8033DE70(5, zero);
                fn_8033E060(3, 0, 0, 0, 0, 2, 1);
                fn_8033E060(1, 1, 0, 0, ROOT_U32(0x1B2C4), 2, 1);
            } else {
                Ct_NumChans(1);
            }
            nfo.f10 |= 0x20;
        } else {
            ROOT_U32(0x1B2C8) = 0;
            nfo.f24 = 1;
            long n = 1;
            if ((unsigned long)(nfo.mode - 1) <= 1) goto chan4;
            if (nfo.mode == 3) {
                fn_8033E060(5, 0, 0, 1, 0, 0, 2);
                n = 2;
            chan4:
                fn_8033E060(4, 0, 0, 1, 0, 0, 2);
                Ct_NumChans(n);
            } else if ((nfo.f10 & 0x18) != 0) {
                fn_8033E060(4, 0, 0, 1, 0, 0, 2);
                Ct_NumChans(1);
            } else {
                nfo.f24 = 0;
                fn_8033DF50(4, *(_GXColor*)&nfo.c28);
                fn_8033E060(4, 0, 0, 0, 0, 0, 2);
                Ct_NumChans(1);
            }
        }
    }
    ((K3D_material_WiiCartoon*)self)->ComputeLightsColorsForCartoon(nfo.c28);
    // WGL_material_StartLevelSetTextures(level, nfo)
    {
        K3D_material_template_WiiBasicLevelDesc_* d = self->levels;
        unsigned long has0t = (d->flags >> 30) & 1;
        if (has0t != 0 || ((d->flags >> 18) & 1) != 0) {
            if (has0t != 0) {
                ((K3D_S*)lbl_8054E178)->SetSampler(d->tex0, 0);
                nfo.f08++;
            }
            nfo.f10 |= WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)d->uv, (_GXTexCoordID)0, lbl_8054F060,
                                            lbl_8054F060);
            nfo.f38 = 0;
            nfo.f70[0] = 0;
            nfo.f04++;
        }
        if (((d->flags >> 18) & 1) == 0 && ((d->flags >> 21) & 1) != 0) {
            ((K3D_S*)lbl_8054E178)->SetSampler(d->tex1, nfo.f08);
            nfo.f3c = nfo.f08;
            nfo.f08++;
            if (has0t == 0 || (d->tex0 != 0 && (d->tex0->w != d->tex1->w || d->tex0->h != d->tex1->h))) {
                nfo.f38 = nfo.f04;
                nfo.f10 |= WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)d->uv, (_GXTexCoordID)nfo.f38,
                                                lbl_8054F060, lbl_8054F060);
                nfo.f04++;
            }
        }
        if (nfo.f20 != 0) {
            if (WGL_StartLevel_SetUVLightMap((_GXTexCoordID)nfo.f04) != 0) nfo.f04++;
            ((K3D_S*)lbl_8054E178)->SetSampler(*(K3D_texture**)(ROOT_U32(0x430) + 0xF4), nfo.f08);
            nfo.f40 = nfo.f04 - 1;
            nfo.f44 = nfo.f08;
            nfo.f08++;
        }
    }
    {
        K3D_material_template_WiiBasicLevelDesc_* d = self->levels;
        if (nfo.f20 != 0) {
            // WGL_material_StartLevelTEVDiffuseLighting
            nfo.stage = 0;
            nfo.fac = d->blend;
            if (ROOT_U32(0x1B2C8) == 0) {
                WGL_VTXColorTEVSetting(nfo, *(_GXChannelID*)&nfo.f2c, *(_GXTevColorArg*)&nfo.f30,
                                       *(_GXTevAlphaArg*)&nfo.f34);
            }
        } else {
            // the 2 cartoon ramp stages are written after the levels
            nfo.stage = 0;
            nfo.fac = d->blend;
            nfo.f2c = 4;
            nfo.f30 = 2;
            nfo.f34 = 1;
            nfo.stage += 2;
        }
    }
    // TEV blend description of the level (fn_8023101C, mode 0)
    {
        K3D_material_template_WiiBasicLevelDesc_* d = self->levels;
        unsigned long stage;
        long doAlpha;
        long doColor;
        unsigned long has0;
        unsigned long kAlphaOnly;
        unsigned long kColorOnly;
        long sub26;
        long sub28;
        unsigned long c28;
        _GXTevAlphaArg aa;
        _GXTevColorArg ca;
        _GXChannelID ch;
        doColor = (d->color & 0xFFFFFF00) != 0xFFFFFF00;
        unsigned long fl = d->flags;
        doAlpha = ((unsigned char*)&d->color)[3] != 0xFF;
        stage = nfo.stage;
        ch = (_GXChannelID)nfo.f2c;
        ca = (_GXTevColorArg)nfo.f30;
        aa = (_GXTevAlphaArg)nfo.f34;
        kColorOnly = fl & 0x20000000;
        kAlphaOnly = fl & 0x10000000;
        has0 = (fl >> 30) & 1;
        unsigned char bl = d->blend;
        c28 = nfo.c28;
        nfo.f90[0] = 1;
        sub26 = bl == 0x1A;
        sub28 = bl == 0x1C;
        for (long i = 1; i < 4; i++) nfo.f90[i] = 4;
        nfo.f4c = 0;
        if (lbl_8054E080 != 0) {
            for (unsigned long s = 0; s < 0x10; s++) Ct_TevSwapMode(s, 0, 0);
            lbl_8054E080 = 0;
        }
        if (nfo.f24 != 0 && (c28 & 0xFFFFFF00) != 0) {
            _GXTevKColorSel kc28 = (_GXTevKColorSel)0xF;
            nfo.KColorSetC(kc28, c28);
            GXSetTevKColorSel(stage, kc28);
            fn_8033FCC0(stage, 0xFF, 0xFF, ch);
            fn_8033F820(stage, 0xF, 0xC, 0xE, ca);
            fn_8033F860(stage, 7, 7, 7, aa);
            fn_8033F8A0(stage, 0, 0, 0, 1, 1);
            fn_8033F900(stage, 0, 0, 0, 1, 1);
            nfo.stage++;
            stage = nfo.stage;
            if (ROOT_U32(0x1B2C8) != 0 && ROOT_U32(0x1B2C4) != 0) {
                fn_8033FCC0(stage, 0xFF, 0xFF, 5);
                fn_8033F820(stage, 0xF, 0xC, 0xA, 2);
                fn_8033F860(stage, 7, 7, 7, 1);
                fn_8033F8A0(stage, 1, 0, 0, 1, 1);
                fn_8033F900(stage, 0, 0, 0, 1, 1);
                nfo.stage++;
                stage = nfo.stage;
            }
            ch = (_GXChannelID)0xFF;
            ca = (_GXTevColorArg)2;
            aa = (_GXTevAlphaArg)1;
        } else if (ROOT_U32(0x1B2C8) != 0 && ROOT_U32(0x1B2C4) != 0) {
            if (ch == 4) {
                fn_8033FCC0(stage, 0xFF, 0xFF, ch);
                fn_8033F820(stage, 0xF, 0xF, 0xF, ca);
                fn_8033F860(stage, 7, 7, 7, aa);
                fn_8033F8A0(stage, 0, 0, 0, 1, 1);
                fn_8033F900(stage, 0, 0, 0, 1, 1);
                nfo.stage++;
                stage = nfo.stage;
                ca = (_GXTevColorArg)2;
                aa = (_GXTevAlphaArg)1;
            }
            fn_8033FCC0(stage, 0xFF, 0xFF, 5);
            fn_8033F820(stage, 0xF, 0xC, 0xA, ca);
            fn_8033F860(stage, 7, 7, 7, aa);
            fn_8033F8A0(stage, 1, 0, 0, 1, 1);
            fn_8033F900(stage, 0, 0, 0, 1, 1);
            nfo.stage++;
            stage = nfo.stage;
            ch = (_GXChannelID)0xFF;
            ca = (_GXTevColorArg)2;
            aa = (_GXTevAlphaArg)1;
        }
        if (*(long*)(ROOT_U32(0x8E4) + 0x18) != 0) {
            WGL_InstanceVTXColorTEVSetting(nfo, ch, ca, aa);
            stage = nfo.stage;
        }
        _GXTevKColorSel kc = (_GXTevKColorSel)0xE;
        _GXTevKAlphaSel ka = (_GXTevKAlphaSel)0x1E;
        nfo.KColorSet(kc, ka, d->color, false);
        GXSetTevKAlphaSel(stage, ka);
        GXSetTevKColorSel(stage, kc);
        nfo.f2c = ch;
        nfo.f30 = ca;
        nfo.f34 = aa;
        if (kColorOnly != 0) ca = (_GXTevColorArg)0xE;
        if (kAlphaOnly != 0) aa = (_GXTevAlphaArg)6;
        if (nfo.f20 != 0) {
            fn_8033F820(stage, 0xF, 8, 0xC, ca);
            fn_8033F860(stage, 7, 7, 7, aa);
            fn_8033FCC0(stage, nfo.f40, nfo.f44, ch);
            fn_8033F8A0(stage, 0, 0, 0, 1, 1);
            fn_8033F900(stage, 0, 0, 0, 1, 1);
            ch = (_GXChannelID)0xFF;
            ca = (_GXTevColorArg)2;
            aa = (_GXTevAlphaArg)1;
            nfo.f10 |= 6;
            nfo.stage++;
            stage = nfo.stage;
            doColor = doColor && kColorOnly == 0;
            doAlpha = doAlpha && kAlphaOnly == 0;
            nfo.f2c = ch;
            nfo.f30 = ca;
            nfo.f34 = aa;
        }
        if (((d->flags >> 18) & 1) == 0) {
            if (((d->flags >> 23) & 1) != 0) {
                fn_8033FCC0(stage, nfo.f38, nfo.f3c, ch);
                fn_8033F820(stage, 0xF, ca, 0xC, 0xF);
                if (((d->flags >> 26) & 1) != 0) {
                    fn_8033F860(stage, aa, 7, 4, 7);
                } else {
                    fn_8033F860(stage, 7, aa, 4, 7);
                }
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                long swap = (d->flags >> 16) & 3;
                if (d->tex1->fmt == 0x1B) swap = 2;
                nfo.f4c = swap;
                if (d->tex1 != 0 && swap != 0) {
                    long chan;
                    switch (swap) {
                    case 3:
                        chan = 0;
                        break;
                    case 2:
                        chan = 1;
                        break;
                    default:
                        chan = 2;
                        break;
                    }
                    // inlined GetSwapModeTable(chan, 1)
                    long tbl;
                    long i;
                    for (i = 1; i < (long)nfo.f90[0]; i++) {
                        if (chan == (long)nfo.f90[i] && *(unsigned long*)((char*)&nfo + 0x9C + i * 4) == 1) {
                            tbl = i;
                            goto found1;
                        }
                    }
                    GXSetTevSwapModeTable(nfo.f90[0], 0, 1, 2, chan);
                    *(long*)((char*)&nfo + 0x94 + (nfo.f90[0] - 1) * 4) = chan;
                    *(unsigned long*)((char*)&nfo + 0xA0 + (nfo.f90[0] - 1) * 4) = 1;
                    tbl = nfo.f90[0];
                    nfo.f90[0] = tbl + 1;
                found1:
                    Ct_TevSwapMode(stage, 0, tbl);
                    unsigned long n2 = lbl_8054E080;
                    if (n2 < stage + 1) n2 = stage + 1;
                    lbl_8054E080 = n2;
                }
                doColor = doColor && kColorOnly == 0;
                doAlpha = doAlpha && kAlphaOnly == 0;
                nfo.stage++;
                stage = nfo.stage;
                ch = (_GXChannelID)0xFF;
                ca = (_GXTevColorArg)0;
                aa = (_GXTevAlphaArg)0;
            }
            if (has0 != 0) {
                long chan;
                switch ((long)((d->flags >> 12) & 3)) {
                case 0:
                    goto noSwap;
                case 3:
                    chan = 0;
                    break;
                case 2:
                    chan = 1;
                    break;
                default:
                    chan = 2;
                    break;
                }
                {
                    // inlined GetSwapModeTable(chan, 0)
                    long tbl;
                    long i;
                    for (i = 1; i < (long)nfo.f90[0]; i++) {
                        if (chan == (long)nfo.f90[i] && *(unsigned long*)((char*)&nfo + 0x9C + i * 4) == 0) {
                            tbl = i;
                            goto found0;
                        }
                    }
                    GXSetTevSwapModeTable(nfo.f90[0], chan, chan, chan, 3);
                    *(long*)((char*)&nfo + 0x94 + (nfo.f90[0] - 1) * 4) = chan;
                    *(unsigned long*)((char*)&nfo + 0xA0 + (nfo.f90[0] - 1) * 4) = 0;
                    tbl = nfo.f90[0];
                    nfo.f90[0] = tbl + 1;
                found0:
                    Ct_TevSwapMode(stage, 0, tbl);
                    unsigned long n2 = lbl_8054E080;
                    if (n2 < stage + 1) n2 = stage + 1;
                    lbl_8054E080 = n2;
                }
            noSwap:
                if (d->indTex != 0) {
                    // WGL_material_ApplyIndirectTexture(level, nfo, level)
                    unsigned long ind;
                    unsigned long unit;
                    unsigned long coord;
                    unsigned long lx;
                    unsigned long ly;
                    K3D_texture* ref;
                    float sc[2];
                    sc[0] = d->indScaleU * ((float)d->tex0->w * lbl_8054FE4C);
                    sc[1] = d->indScaleV * ((float)d->tex0->h * lbl_8054FE4C);
                    ref = 0;
                    float mtx[2][3] = {{0.0f, 0.0f, sc[0]}, {0.0f, sc[1], 0.0f}};
                    unit = nfo.f08;
                    ((K3D_S*)lbl_8054E178)->SetSampler(d->indTex, unit);
                    nfo.f08++;
                    ind = nfo.f0c;
                    const K3D_material_template_WiiBasicLevelDesc_* b = &d[d->indLevel];
                    coord = nfo.f70[d->indLevel];
                    if (((b->flags >> 18) & 1) == 0) {
                        ref = b->tex0;
                        if (ref == 0) ref = b->tex1;
                    }
                    if (ref == 0) {
                        lx = 0;
                        ly = 0;
                        GXSetTexCoordScaleManually(coord, 1, d->indTex->w, d->indTex->h);
                        nfo.f80[d->indLevel] = 1;
                    } else {
                        long dw = ref->w / d->indTex->w;
                        long dh = ref->h / d->indTex->h;
                        lx = ((unsigned long)dw > 1) ? u32_Log2(dw) : 0;
                        ly = ((unsigned long)dh > 1) ? u32_Log2(dh) : 0;
                    }
                    GXSetIndTexOrder(ind, coord, unit);
                    GXSetIndTexCoordScale(ind, lx, ly);
                    GXSetIndTexMtx(1, &mtx[0][0], 1);
                    GXSetTevIndirect(nfo.stage, ind, 0, 7, 1, 0, 0, d->indAddPrev != 0, 0, 0);
                    nfo.f0c++;
                }
                K3D_texture* t0 = d->tex0;
                long isTex = 0;
                if (t0 != 0 && t0->fmt != 0x11) isTex = 1;
                long arg = 0xC;
                if (isTex != 0) arg = 8;
                fn_8033FCC0(stage, 0, 0, ch);
                if (((d->flags >> 25) & 1) != 0) {
                    fn_8033F820(stage, ca, 0xF, arg, 0xF);
                } else {
                    fn_8033F820(stage, 0xF, ca, arg, 0xF);
                }
                if (((d->flags >> 24) & 1) != 0) {
                    fn_8033F860(stage, 7, 7, 7, nfo.f34);
                } else if (((d->flags >> 23) & 1) != 0) {
                    fn_8033F860(stage, 7, 7, 7, aa);
                } else if (((d->flags >> 27) & 1) != 0) {
                    fn_8033F860(stage, aa, 7, 4, 7);
                } else {
                    fn_8033F860(stage, 7, aa, 4, 7);
                }
                fn_8033F8A0(stage, 0, 0, sub26, 1, 0);
                fn_8033F900(stage, 0, 0, sub28, 1, 0);
                doColor = doColor && kColorOnly == 0;
                doAlpha = doAlpha && kAlphaOnly == 0;
                nfo.stage++;
                stage = nfo.stage;
                ch = (_GXChannelID)0xFF;
                ca = (_GXTevColorArg)0;
                aa = (_GXTevAlphaArg)0;
            }
            if (doColor != 0 || doAlpha != 0 || (has0 == 0 && ((d->flags >> 23) & 1) == 0)) {
                GXSetTevKAlphaSel(stage, ka);
                GXSetTevKColorSel(stage, kc);
                fn_8033FCC0(stage, 0xFF, 0xFF, ch);
                if (doColor == 0) {
                    fn_8033F820(stage, 0xF, 0xF, 0xF, ca);
                } else if (kColorOnly != 0) {
                    fn_8033F820(stage, 0xF, 0xF, 0xF, 0xE);
                } else {
                    fn_8033F820(stage, 0xF, ca, 0xE, 0xF);
                }
                if (doAlpha == 0) {
                    fn_8033F860(stage, 7, 7, 7, aa);
                } else if (kAlphaOnly != 0) {
                    fn_8033F860(stage, 7, 7, 7, 6);
                } else {
                    fn_8033F860(stage, 7, aa, 6, 7);
                }
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                nfo.stage++;
                stage = nfo.stage;
            }
            if (nfo.f1c != 0 && ((d->flags >> 23) & 1) != 0) {
                GXSetTevKAlphaSel(stage, ka);
                fn_8033FCC0(stage, 0xFF, 0xFF, ch);
                fn_8033F820(stage, 0xF, 0xF, 0xF, ca);
                fn_8033F860(stage, 7, aa, 6, 7);
                fn_8033F8A0(stage, 0, 0, 0, 1, 0);
                fn_8033F900(stage, 0, 0, 0, 1, 0);
                nfo.stage++;
                unsigned long st2 = nfo.stage;
                ch = (_GXChannelID)0xFF;
                ca = (_GXTevColorArg)0;
                aa = (_GXTevAlphaArg)0;
                if (kAlphaOnly == 0) {
                    fn_8033FCC0(nfo.stage, 0xFF, 0xFF, nfo.f2c);
                    fn_8033F820(nfo.stage, 0xF, 0xF, 0xF, 0);
                    fn_8033F860(nfo.stage, 7, nfo.f34, 0, 7);
                    fn_8033F8A0(st2, 0, 0, 0, 1, 0);
                    fn_8033F900(st2, 0, 0, 0, 1, 0);
                    nfo.stage++;
                }
            }
        }
    }
    nfo.f30 = 2;
    nfo.f34 = 1;
    // WGL_material_StartLevelTEVBlendDesc(levels[lv], nfo, levels, lv) for the other levels
    for (unsigned long lv = 1; lv < self->nLevels; lv++) {
        const K3D_material_template_WiiBasicLevelDesc_* d = &self->levels[lv];
        _GXTevKColorSel kc;
        _GXTevKAlphaSel ka;
        if ((d->flags >> 31) == 0) continue;
        tc0 = nfo.f04;
        smp0 = nfo.f08;
        s3c = nfo.f3c;
        useInd = 0;
        s38 = nfo.f38;
        st = nfo.stage;
        if (((d->flags >> 30) & 1) && ((d->flags >> 18) & 1) == 0 && d->indTex != 0 && d->indAddPrev != 0) {
            useInd = 1;
        }
        if (useInd) {
            // the indirect offset comes from the texture of level indAddPrev - 1
            unsigned long t = nfo.stage;
            GXSetTevKAlphaSel(t, 0);
            fn_8033F820(t, 0xF, 0xF, 0xC, 0);
            fn_8033F860(t, 7, 7, 6, 0);
            fn_8033F8A0(t, 0, 0, 0, 1, 0);
            fn_8033F900(t, 0, 0, 0, 1, 0);
            fn_8033FCC0(t, nfo.f70[d->indAddPrev - 1], smp0, 0xFF);
            nfo.stage++;
            st = nfo.stage;
        }
        if (((d->flags >> 30) & 1) || ((d->flags >> 18) & 1)) {
            nfo.f10 |= WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)d->uv, (_GXTexCoordID)tc0, lbl_8054F060,
                                            lbl_8054F060);
            nfo.f70[lv] = tc0;
            nfo.f04++;
            if ((d->flags >> 18) & 1) continue;
            nfo.f38 = tc0;
        }
        {
            unsigned char kb[4];
            kb[0] = ((const unsigned char*)&d->color)[0];
            kb[1] = ((const unsigned char*)&d->color)[1];
            kb[2] = ((const unsigned char*)&d->color)[2];
            kb[3] = ((const unsigned char*)&d->color)[3];
            A = 0xE;
            B = 0xE;
            aArg = 6;
            kc = (_GXTevKColorSel)0;
            ka = (_GXTevKAlphaSel)0;
            nfo.KColorSet(kc, ka, *(unsigned long*)kb, false);
            GXSetTevKAlphaSel(st, ka);
            GXSetTevKColorSel(st, kc);
        }
        if (d->tex0 != 0 && ((d->flags >> 30) & 1)) {
            ((K3D_S*)lbl_8054E178)->SetSampler(d->tex0, nfo.f08);
            nfo.f08++;
        }
        if ((d->flags >> 31) && d->tex1 != 0 && ((d->flags >> 21) & 1)) {
            ((K3D_S*)lbl_8054E178)->SetSampler(d->tex1, nfo.f08);
            nfo.f3c = nfo.f08;
            nfo.f08++;
        }
        if ((d->tex1 != 0 || ((d->flags >> 22) & 1)) && ((d->flags >> 21) & 1) && !useInd) {
            if (d->tex1 != 0) {
                if (((d->flags >> 30) & 1) == 0 || d->tex0 == 0) {
                    nfo.f38 = tc0;
                    nfo.f10 |= WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)d->uv, (_GXTexCoordID)nfo.f38,
                                                    lbl_8054F060, lbl_8054F060);
                    nfo.f04++;
                } else if (!(d->tex0->w == d->tex1->w && d->tex0->h == d->tex1->h)) {
                    nfo.f38 = tc0 + 1;
                    nfo.f10 |= WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)d->uv, (_GXTexCoordID)nfo.f38,
                                                    lbl_8054F060, lbl_8054F060);
                    nfo.f04++;
                }
                long mode = (d->flags >> 16) & 3;
                if (d->tex1->fmt == 0x1B) mode = 2;
                nfo.f4c = mode;
                if (((d->flags >> 23) & 1) && ((d->flags >> 22) & 1) == 0 && mode != 0) {
                    long chan;
                    switch (mode) {
                    case 3:
                        chan = 0;
                        break;
                    case 2:
                        chan = 1;
                        break;
                    default:
                        chan = 2;
                        break;
                    }
                    Ct_SwapTableL(chan, 1, st, lvSwapA);
                }
            }
            if (((d->flags >> 23) & 1) || ((d->flags >> 22) & 1)) {
                if ((d->flags >> 23) & 1) {
                    fn_8033FCC0(st, nfo.f38, nfo.f3c, 0xFF);
                } else if ((d->flags >> 22) & 1) {
                    fn_8033FCC0(st, s38, s3c, 0xFF);
                    if (nfo.f4c != 0) {
                        long chan;
                        switch ((long)nfo.f4c) {
                        case 3:
                            chan = 0;
                            break;
                        case 2:
                            chan = 1;
                            break;
                        default:
                            chan = 2;
                            break;
                        }
                        Ct_SwapTableL(chan, 1, st, lvSwapB);
                    }
                }
                fn_8033F820(st, 0xF, 0xE, 0xC, 0xF);
                if ((d->flags >> 26) & 1) {
                    fn_8033F860(st, 6, 7, 4, 7);
                } else {
                    fn_8033F860(st, 7, 6, 4, 7);
                }
                fn_8033F8A0(st, 0, 0, 0, 1, 2);
                fn_8033F900(st, 0, 0, 0, 1, 2);
                A = 4;
                B = 5;
                aArg = 2;
                nfo.stage++;
                st = nfo.stage;
            }
        } else if ((d->flags >> 15) & 1) {
            aArg = 0;
        } else {
            nfo.f4c = 0;
        }
        if ((d->flags >> 30) & 1) {
            if (d->indTex != 0) Ct_IndirectTexture(d, self->levels);
            if ((d->flags >> 12) & 3) {
                long chan;
                switch ((long)((d->flags >> 12) & 3)) {
                case 3:
                    chan = 0;
                    break;
                case 2:
                    chan = 1;
                    break;
                default:
                    chan = 2;
                    break;
                }
                Ct_SwapTableL(chan, 0, st, lvSwapC);
            }
            K3D_texture* t0 = d->tex0;
            long isTex = 0;
            if (t0 != 0 && t0->fmt != 0x11) isTex = 1;
            unsigned long arg = 0xC;
            if (isTex != 0) arg = 8;
            fn_8033FCC0(st, tc0, smp0, nfo.f2c);
            if ((d->flags >> 25) & 1) {
                fn_8033F820(st, A, 0xF, arg, 0xF);
            } else {
                fn_8033F820(st, 0xF, A, arg, 0xF);
            }
            if ((d->flags >> 24) & 1) {
                fn_8033F860(st, 7, 7, 7, nfo.f34);
            } else if ((d->flags >> 23) & 1) {
                fn_8033F860(st, 7, 7, 7, aArg);
            } else if ((d->flags >> 27) & 1) {
                fn_8033F860(st, aArg, 7, 4, 7);
            } else {
                fn_8033F860(st, 7, aArg, 4, 7);
            }
            A = 4;
            B = 5;
            aArg = 2;
            fn_8033F8A0(st, 0, 0, 0, 1, 2);
            fn_8033F900(st, 0, 0, 0, 1, 2);
            nfo.stage++;
            st = nfo.stage;
        }
        if (((d->flags >> 29) & 1) == 0 || ((d->flags >> 28) & 1) == 0) {
            fn_8033FCC0(st, 0xFF, 0xFF, nfo.f2c);
            if ((d->flags >> 29) & 1) {
                fn_8033F820(st, 0xF, 0xF, 0xF, A);
            } else {
                fn_8033F820(st, 0xF, A, nfo.f30, 0xF);
            }
            if ((d->flags >> 28) & 1) {
                fn_8033F860(st, 7, 7, 7, aArg);
            } else {
                fn_8033F860(st, 7, aArg, nfo.f34, 7);
            }
            A = 4;
            B = 5;
            aArg = 2;
            fn_8033F8A0(st, 0, 0, 0, 1, 2);
            fn_8033F900(st, 0, 0, 0, 1, 2);
            nfo.stage++;
            st = nfo.stage;
        }
        if (nfo.f1c != 0 && ((d->flags >> 23) & 1)) {
            GXSetTevKAlphaSel(st, ka);
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, 0xF, 0xF, A);
            fn_8033F860(st, 7, aArg, 6, 7);
            fn_8033F8A0(st, 0, 0, 0, 1, 2);
            fn_8033F900(st, 0, 0, 0, 1, 2);
            A = 4;
            B = 5;
            aArg = 2;
            nfo.stage++;
            st = nfo.stage;
            if (((d->flags >> 28) & 1) == 0) {
                fn_8033FCC0(st, 0xFF, 0xFF, nfo.f2c);
                fn_8033F820(st, 0xF, 0xF, 0xF, 4);
                fn_8033F860(st, 7, nfo.f34, 2, 7);
                fn_8033F8A0(st, 0, 0, 0, 1, 2);
                fn_8033F900(st, 0, 0, 0, 1, 2);
                nfo.stage++;
                st = nfo.stage;
            }
        }
        if (B == 0xE) {
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, 0xF, 0xC, A);
            fn_8033F860(st, 7, 7, 7, aArg);
            fn_8033F8A0(st, 0, 0, 0, 1, 2);
            fn_8033F900(st, 0, 0, 0, 1, 2);
            A = 4;
            B = 5;
            aArg = 2;
            nfo.stage++;
            st = nfo.stage;
        }
        // blend of this level with the previous result (jump table on the blend mode)
        switch (d->blend) {
        case 1:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0, A, B, 0xF);
            fn_8033F860(st, 0, 7, aArg, aArg);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 7:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, A, 0, B, 0xF);
            fn_8033F860(st, aArg, 0, aArg, 7);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 14:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, A, B, 0);
            fn_8033F860(st, aArg, 7, 7, 0);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 12:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, 0, B, 0xF);
            fn_8033F860(st, 7, 0, aArg, 7);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 29:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, 0, A, 0xF);
            fn_8033F860(st, 7, 7, 7, aArg);
            fn_8033F8A0(st, 0, 0, 0, 1, 2);
            fn_8033F900(st, 0, 0, 0, 1, 2);
            nfo.stage++;
            st = nfo.stage;
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0, A, B, 0xF);
            fn_8033F860(st, 7, 0, aArg, 7);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 30:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, 0, A, 0xF);
            fn_8033F860(st, 7, 7, 7, aArg);
            fn_8033F8A0(st, 0, 0, 1, 1, 2);
            fn_8033F900(st, 0, 0, 0, 1, 2);
            nfo.stage++;
            st = nfo.stage;
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0, A, B, 0xF);
            fn_8033F860(st, 7, 0, aArg, 7);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 11:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, 0, A, 0xF);
            fn_8033F860(st, 7, 0, aArg, 7);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 15:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, 0, A, 0xF);
            fn_8033F860(st, 7, 0, aArg, 7);
            fn_8033F8A0(st, 0, 0, 1, 1, 0);
            fn_8033F900(st, 0, 0, 1, 1, 0);
            nfo.stage++;
            break;
        case 5:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, 0xC, A, 0);
            fn_8033F860(st, aArg, 7, 7, 0);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 6:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, 0xC, A, 0);
            fn_8033F860(st, aArg, 7, 7, 0);
            fn_8033F8A0(st, 1, 0, 0, 1, 0);
            fn_8033F900(st, 1, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 2:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0, 0xF, B, A);
            fn_8033F860(st, 0, 7, aArg, aArg);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 3:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0, A, 1, 0xF);
            fn_8033F860(st, 7, 7, 7, 0);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 4:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, A, 1, 0);
            fn_8033F860(st, 7, 7, 7, 0);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 25:
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xF, A, 1, 0);
            fn_8033F860(st, 7, 7, 7, 0);
            fn_8033F8A0(st, 0, 0, 1, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            nfo.stage++;
            break;
        case 27:
            GXSetTevKAlphaSel(st, 0);
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            fn_8033F820(st, 0xC, 0xF, A, 0);
            fn_8033F860(st, 6, 7, aArg, 0);
            fn_8033F8A0(st, 1, 1, 0, 1, 0);
            fn_8033F900(st, 1, 1, 0, 1, 0);
            nfo.stage++;
            break;
        }
    }
    // cartoon ramp texture (indexed by the red channel of the lit vertex colour)
    if (nfo.f20 == 0) {
        GXSetTexCoordGen2(nfo.f04, 0xA, 0x13, 0x3C, 0, 0x7D);
        nfo.f04++;
        GXLoadTexObj(*(void**)((char*)lbl_8054E178 + 0x1AE00), nfo.f08);
        nfo.f08++;
    }
    {
        K3D_material_template_WiiBasicLevelDesc_* d = self->levels;
        _GXTevKColorSel ks = (_GXTevKColorSel)0;
        if (nfo.f20 != 0) {
            // WGL_material_StartLevelTEVDiffuseLighting
            nfo.stage = 0;
            nfo.fac = d->blend;
            if (ROOT_U32(0x1B2C8) == 0) {
                WGL_VTXColorTEVSetting(nfo, *(_GXChannelID*)&nfo.f2c, *(_GXTevColorArg*)&nfo.f30,
                                       *(_GXTevAlphaArg*)&nfo.f34);
            }
        } else {
            // the 2 reserved stages: ramp lookup times the ramp colour (TEV register 3 = root+0xA4),
            // then modulation by the K colour built from the material colour nfo.c28
            unsigned long tc = ROOT_U32(0xA4);
            GXSetTevColor(3, &tc);
            fn_8033F820(0, 0xF, 8, 6, 0xF);
            fn_8033F8A0(0, 0, 0, 0, 1, 0);
            fn_8033F860(0, 7, 7, 7, 3);
            fn_8033F900(0, 0, 0, 0, 1, 0);
            fn_8033FCC0(0, nfo.f04 - 1, nfo.f08 - 1, 4);
            _GXTevKAlphaSel ka;
            nfo.KColorSet(ks, ka, nfo.c28, false);
            GXSetTevKColorSel(1, ks);
            fn_8033F820(1, 0xF, 0xE, 0xC, 0);
            fn_8033F8A0(1, 0, 0, 0, 1, 1);
            fn_8033F860(1, 7, 7, 7, 0);
            fn_8033F900(1, 0, 0, 0, 1, 1);
            fn_8033FCC0(1, 0xFF, 0xFF, 0xFF);
        }
    }
    // WGL_material_Mul2X(nfo, true)
    if (ROOT_U32(0xDC) != 0) {
        long v = nfo.stage;
        fn_8033FCC0(v, 0xFF, 0xFF, 0xFF);
        fn_8033F820(v, 0xF, 0xF, 0xF, 0);
        fn_8033F860(v, 7, 7, 7, 0);
        fn_8033F8A0(v, 0, 0, 1, 1, 0);
        fn_8033F900(v, 0, 0, 0, 1, 0);
        nfo.stage++;
    }
    // WGL_material_StartLevelDepthDark
    if (nfo.stage == 0) {
        nfo.stage = 1;
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    if (ROOT_F32(0x98) > ROOT_F32(0x9C)) {
        unsigned long lo;
        unsigned long fid;
        unsigned long rid;
        unsigned long colour = ROOT_U32(0xA0);
        rid = nfo.f08;
        fid = nfo.f04;
        GXLoadTexObj(*(void**)((char*)lbl_8054E178 + 0x1ADF8), rid);
        WGL_DepthDark((_GXTexCoordID)fid, ROOT_F32(0x98), ROOT_F32(0x9C));
        nfo.f58 = nfo.f04;
        if (nfo.fac == 2) {
            lo = colour & 0xFF;
            ABGR_u32_Mul(colour & 0xFFFFFF00, (float)lo * lbl_8054F368);
            colour = (colour & 0xFFFFFF00) | lo;
        }
        unsigned long tc = colour;
        GXSetTevColor(3, &tc);
        long st = nfo.stage;
        fn_8033FCC0(st, fid, rid, 0xFF);
        fn_8033F820(st, 6, 0, 8, 0xF);
        fn_8033F860(st, 7, 7, 7, 0);
        fn_8033F8A0(st, 0, 0, 0, 1, 0);
        fn_8033F900(st, 0, 0, 0, 1, 0);
        nfo.stage++;
        nfo.f04++;
        nfo.f08++;
    }
    // fn_80233668(level, nfo): fade stage driven by root+0x430 (+0xE0 enable, +0xE4 amount)
    {
        K3D_material_template_WiiBasicLevelDesc_* d = self->levels;
        void* p = *(void**)((char*)lbl_8054E178 + 0x430);
        if (p != 0 && *(unsigned long*)((char*)p + 0xE0) != 0) {
            float f31 = *(float*)((char*)p + 0xE4);
            if (0.0f != f31) {
                long st = nfo.stage;
                fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
                unsigned char t = d->blend;
                if (t == 0x0B || t == 0x0F) {
                    GXSetTevKColorSel(st, fn_802A61DC(7.0f * f31));
                    fn_8033F820(st, 0xF, 0, 0xC, 0xE);
                    fn_8033F860(st, 7, 7, 7, 0);
                    fn_8033F8A0(st, 0, 0, 0, 1, 0);
                    fn_8033F900(st, 0, 0, 0, 1, 0);
                } else if ((unsigned char)(t + 0xFB) <= 1) {
                    GXSetTevKColorSel(st, 7 - fn_802A61DC(7.0f * f31));
                    fn_8033F820(st, 0xF, 0, 0xE, 0xF);
                    fn_8033F860(st, 7, 7, 7, 0);
                    fn_8033F8A0(st, 0, 0, 0, 1, 0);
                    fn_8033F900(st, 0, 0, 0, 1, 0);
                } else {
                    Ct_Blend1(4, 5);
                    K3D_RSZWriteSet(0);
                    Ct_DepthApply();
                    GXSetTevKAlphaSel(st, 7 - fn_802A61DC(7.0f * f31));
                    fn_8033F820(st, 0xF, 0xF, 0xF, 0);
                    if (d->blend == 0 && d->alphaRef == 0) {
                        fn_8033F860(st, 7, 7, 7, 6);
                    } else {
                        fn_8033F860(st, 7, 0, 6, 7);
                    }
                    fn_8033F8A0(st, 0, 0, 0, 1, 0);
                    fn_8033F900(st, 0, 0, 0, 1, 0);
                }
                nfo.stage++;
            }
        }
    }
    // WGL_material_StartLevelEndDesc
    if (nfo.stage == 0) {
        nfo.stage = 1;
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    ROOT_U32(0x424) &= ~(~nfo.f10 & 0x3E);
    ROOT_U32(0x424) &= 0xF0000FFF;
    ROOT_U32(0x424) |= nfo.f10 & 0x0FFFF000;
    {
        unsigned char n = (unsigned char)nfo.stage;
        WGL_StateCache_* R = WGL_SC;
        if (R->numTevStages != n || R->force != 0) {
            R->numTevStages = n;
            fn_8033FE20(n);
        }
    }
    {
        unsigned long n = nfo.f04;
        void* base = lbl_8054E1C8;
        *(unsigned char*)((char*)base + 0xA9) = (unsigned char)n;
        fn_8033C280((unsigned char)n, base);
    }
    {
        unsigned char n = (unsigned char)nfo.f0c;
        WGL_StateCache_* R = WGL_SC;
        if (R->numIndStages != n || R->force != 0) {
            R->numIndStages = n;
            GXSetNumIndStages(n);
        }
    }
    {
        unsigned long k0 = nfo.kcol[0];
        GXSetTevKColor(0, &k0);
        unsigned long k1 = nfo.kcol[1];
        GXSetTevKColor(1, &k1);
        unsigned long k2 = nfo.kcol[2];
        GXSetTevKColor(2, &k2);
        unsigned long k3 = nfo.kcol[3];
        GXSetTevKColor(3, &k3);
    }
}

