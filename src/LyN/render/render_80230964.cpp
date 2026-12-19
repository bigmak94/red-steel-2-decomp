// Render material state setters and WGL level helpers (0x80230964-0x80235220, packet D0132).
// lbl_8054E1C8 = WGL state block: 0xAB byte = IND stage count, 0xB0 / 0xF0 per-slot long tables, long at +0 = dirty flag.
#include "LyN/lyn.h"

enum K3D_RS_AlphaBlend { K3D_RS_AB_0 = 0, K3D_RS_AB_28 = 28 };
enum _GXChannelID { _GX_CHANNEL_NONE = 0 };
enum _GXTexCoordID { _GX_TEXCOORD_NONE = 0 };
enum _GXTevColorChan { _GX_CC_NONE = 0 };
enum _GXTevKColorSel { _GX_TKCS_NONE = 0 };
enum _GXTevKAlphaSel { _GX_TKAS_NONE = 0 };
struct K3D_material_tt_UVParams;
extern "C" void* fn_80076B78(unsigned long size);
enum _GXTevColorArg { _GX_TEVCOLORARG_NONE = 0 };
enum _GXTevAlphaArg { _GX_TEVALPHAARG_NONE = 0 };
struct _GXColor { unsigned char r, g, b, a; };

struct K3D_texture {
    char p0[4];
    unsigned long f04;                        // +0x04 sampler / bind key
    unsigned short s8;                        // +0x08 width
    unsigned short sA;                        // +0x0A height
    char p0c[4];
    unsigned char b10;
    unsigned char b11;                        // +0x11 address mode U
    unsigned char b12;                        // +0x12 address mode V
    long bTestTextureFlags(unsigned long f) const;
    long b_IsBound() const;
};
struct K3D_material_template_WiiBasicLevelDesc_ {   // 0x50 bytes
    char p00[3];
    unsigned char b03;                        // +0x03
    unsigned long f04;                        // +0x04 flags (bit 1 = 0x40000000, bit 13, bit 10, ...)
    char p08[0x28];                           // +0x08 UVParams set
    K3D_texture* f30;                         // +0x30 texture
    long f34;                                 // +0x34 level index
    long f38;                                 // +0x38 flag
    float f3c;                                // +0x3C scale
    float f40;                                // +0x40 scale
    unsigned char b44;                        // +0x44 blend mode
    unsigned char b45;                        // +0x45 alpha func
    unsigned char b46;                        // +0x46 alpha func
    char p47;
    K3D_texture* f48;                         // +0x48 texture
    K3D_texture* f4c;                         // +0x4C texture
};

struct WGL_material_MultiLevelNfo;
struct WGL_material_MultiLevelNfo {           // 0xC0 bytes, per level set (root + 0x1B000 list)
    unsigned long f00;
    unsigned long f04;                        // level counter
    unsigned long f08;                        // sampler counter
    unsigned long f0c;
    unsigned long f10;                        // flags
    unsigned long f14;
    unsigned long f18;
    unsigned long f1c;
    unsigned long f20;
    unsigned long f24;
    _GXColor c28;                             // +0x28 colour
    unsigned long f2c;
    unsigned long f30;
    unsigned long f34;
    unsigned long f38;
    unsigned long f3c;
    unsigned long f40;
    unsigned long f44;
    unsigned long f48;
    unsigned long f4c;
    char p50[0x8];
    unsigned long f58;
    unsigned long f5c;
    unsigned long f60;
    unsigned long f64;
    unsigned long f68;
    unsigned short f6c;
    char p6e[0x2];
    unsigned long f70;
    char p74[0xc];
    unsigned long f80;
    char p84[0xc];
    unsigned long f90;                        // table count
    char p94[0xc];
    unsigned long fa0;
    char pa4[0x8];
    unsigned long fac;                        // +0xAC blend mode copy
    long fb0;                                 // +0xB0 level counter (signed)
    char pb4[0xc];
    void KColorSetC(enum _GXTevKColorSel& sel, unsigned long c);
    void KColorSet(enum _GXTevKColorSel& c, enum _GXTevKAlphaSel& a, unsigned long c2, bool b);
    long GetSwapModeTable(enum _GXTevColorChan chan, unsigned long arg2);
};

extern void* lbl_8054E1C8;     // WGL state block
extern long lbl_8054D218;      // refraction level-set index
extern void* lbl_8054E178;     // render root (K3D_S)

extern "C" void fn_8020B190(long, unsigned char, long, long, unsigned char);
extern "C" void fn_8020B248(unsigned char);
extern "C" void fn_8033FB30(long, long, long);
extern "C" void GXSetNumIndStages(unsigned char n);
extern "C" void fn_8033DF50(long, void*);
extern "C" void fn_8033DE70(long, void*);
extern "C" void fn_8033E060(long, long, long, long, long, long, long);
void WGL_SetNumChans(unsigned char n);
unsigned long WGL_StartLevel_SetUV(const K3D_material_tt_UVParams* uv, enum _GXTexCoordID id, float a, float b);
long WGL_StartLevel_SetUVLightMap(enum _GXTexCoordID id);
extern float lbl_8054F060;
extern unsigned long lbl_8054FE44;
extern unsigned long lbl_8054FE48;
extern unsigned char lbl_8054E100;
#define ROOT_U32(off) (*(unsigned long*)((char*)lbl_8054E178 + (off)))
extern "C" void GXSetTexCoordGen2(long, long, long, long, unsigned char, long);

extern "C" void GXSetTevSwapModeTable(long, long, long, long, long);
extern "C" void fn_8033FCC0(long, long, long, long);
extern "C" void fn_8033F820(long, long, long, long, long);
extern "C" void fn_8033F860(long, long, long, long, long);
extern "C" void fn_8033F8A0(long, long, long, long, long, long);
extern "C" void fn_8033F900(long, long, long, long, long, long);

extern "C" void GXLoadTexObj(void* obj, long id);
extern "C" void GXSetTevOp(long stage, long mode);
extern "C" void GXSetTevColor(long reg, void* colour);
void WGL_DepthDark(enum _GXTexCoordID id, float a, float b);
unsigned long ABGR_u32_Mul(unsigned long c, float f);
extern float lbl_8054F368;
extern "C" void GXSetTevKColor(long reg, void* colour);
extern "C" void GXSetTevKColorSel(long stage, long sel);
extern "C" void GXSetTevKAlphaSel(long stage, long sel);
extern "C" long fn_802A61DC(float);
extern float lbl_8054FBC0;
extern "C" void fn_8021814C(unsigned char a);
extern "C" void fn_8033C280(unsigned char a, void* base);
void WGL_SetNumIndStages(unsigned char n);
#define ROOT_F32(off) (*(float*)((char*)lbl_8054E178 + (off)))

struct K3D_S {
    void RSAlphaFuncSet(unsigned char ref, unsigned char func);
    void SetSampler(K3D_texture* t, unsigned long unit);
    void SetSamplerBindAddressing(unsigned long key, unsigned char u, unsigned char v);
    void RSBlend(K3D_RS_AlphaBlend m);
    void RSDepthApplyAlways();
    void RSDepthFunc(long f);
};

struct K3D_material_template {
    static long BlendModeUsesZWriteByDefault(K3D_RS_AlphaBlend m);
    void UnapplyModifiers();
};

enum _GXBlendMode { _GX_BM_NONE_ = 0 };
enum _GXBlendFactor { _GX_BF_ZERO_ = 0 };
enum _GXLogicOp { _GX_LO_CLEAR_ = 0 };
void WGL_SetBlendMode(enum _GXBlendMode m, enum _GXBlendFactor s, enum _GXBlendFactor d, enum _GXLogicOp op);
extern "C" float fn_8027FF90(long a);
extern "C" float fn_8027FF98(long a);
extern "C" void fn_8033FE20(unsigned char n);   // GXSetNumTevStages
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80231C6C(long idx, long a, long b);
extern long lbl_8054E194;
extern long lbl_8054FE58;
extern long lbl_8054FE5C;
extern long lbl_8054FE60;
extern long lbl_8054FE64;
extern long lbl_8054FE68;
extern unsigned char lbl_8054E100;
extern "C" void GXSetTevKColor(long reg, void* colour);

struct K3D_material_WiiMultiTex {
    char p00[4];
    unsigned long f04;                        // +0x04 flags
    char p08[0x14];
    unsigned long nLevels;                    // +0x1C
    char* f20;                                // +0x20 K3D_material_template_WiiBasicLevelDesc_ x nLevels
    float f24;                                // +0x24
    void EndLevel();
};
struct K3D_RS_state_ {                        // root + 0x114
    char p00[0x5c];
    unsigned char b5C;
    unsigned char b5D;
    unsigned char b5E;
    unsigned char b5F;
    unsigned long f60;
    unsigned long f64;
};
struct K3D {
    void CameraLinearDepthBias(float f);
};

enum _GXFogType { _GX_FOG_NONE = 0 };
struct WGL_HW_States {
    long f00;
    char p04[0x1cc];
    long f1d0;
    unsigned char b1d4, b1d5, b1d6, b1d7;     // +0x1D4 fog colour bytes
    float f1d8, f1dc, f1e0, f1e4;
    void SetFog(enum _GXFogType type, float a, float b, float c, float d, unsigned long color);
};
extern "C" void fn_8033FE50(long, void*, float, float, float, float);
extern "C" void fn_80226EE0(void* d);
extern "C" void fn_80234B1C(long a, long b, long c, long d, unsigned char e, long f);
extern "C" void fn_8023522C(void* dst, const void* src, long n);
extern "C" void fn_8023526C(long, long, long, long, long, long, long);
extern "C" void fn_80235274(long, long, long, long);
extern "C" void fn_80235278(long, long, long, long, long);
extern "C" void fn_8023527C(long, long, long, long, long);
extern "C" void fn_80235280(long, long, long, long, long, long);
extern "C" void fn_80235288(long, long, long, long, long, long);
extern "C" void fn_8023101C(const void* a, void* b, const void* c, unsigned long d);
extern "C" void SetRenderStatesForBinkTexture(void* p);
long STD_strcmp(const char* a, const char* b);
void WGL_SetChanAmbColor(enum _GXChannelID id, _GXColor c);
void WGL_SetNumTexGens(unsigned char n);
void WGL_material_MultiLevelNfoInit(WGL_material_MultiLevelNfo& nfo, const K3D_material_template_WiiBasicLevelDesc_* desc);
void WGL_material_StartLevelRenderStates(const K3D_material_template* t, WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelRenderStates(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelChanels(WGL_material_MultiLevelNfo& nfo);
void WGL_material_ApplyIndirectTexture(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo, const K3D_material_template_WiiBasicLevelDesc_* base);
void WGL_material_StartLevelSetTextures(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelTEVDiffuseLighting(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelDepthDark(WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelEndDesc(WGL_material_MultiLevelNfo& nfo);
extern char lbl_8042C1C0[];
extern "C" void GXLoadTexMtxImm(float* mtx, unsigned long id, unsigned long type, float unused);
extern "C" void GXSetTexCoordGen2(long, long, long, long, unsigned char, long);
extern float lbl_8054F078;
extern float lbl_8054F1B0;
extern float lbl_8054F080;

extern "C" void GXSetIndTexOrder(long, long, long);
extern "C" void GXSetIndTexMtx(long, float*, long);
extern "C" void GXSetTevIndirect(long stage, long ind, long fmt, long bias, long mtx, long wrapS, long wrapT, unsigned char addPrev, unsigned char utcLod, long alphaSel);
extern "C" void GXSetTexCoordScaleManually(unsigned long coord, unsigned char enable, unsigned short us, unsigned short vs);
extern "C" long u32_Log2__FUl(unsigned long v);
extern float lbl_8054FE4C;
extern double lbl_8054F058;
extern long lbl_8054FE50;

struct K3D_material_SimpleSprite {
    char p00[0x38];
    unsigned long f38;                        // +0x38 extra pass flag
    char p3c[0x130 - 0x3c];
    char arr130[0x3c];                        // +0x130 UVParams source
    K3D_texture* f16c;                        // +0x16C texture
    void* f170;                               // +0x170 texture (second)
    unsigned long f174;                       // +0x174 flag bit 0
    unsigned long f178;                       // +0x178 flag bit 0
    float f17c;
    float f180;
    float f184;
    float f188;
    float f18c;                               // +0x18C colour scale
    unsigned long f190;                       // +0x190 blend byte
    unsigned char b194;
    unsigned char b195;
    char p196[0x19c - 0x196];
    unsigned long f19c;                       // +0x19C UV matrix flag
    long f1a0;                                // +0x1A0 user UV mode (0..5)
    long f1a4;                                // +0x1A4 Bink result
    void ComputeUserUVMatrix();
    void StartLevel();
};
extern "C" void GXSetTevDirect(unsigned long stage);
extern "C" void GXSetIndTexCoordScale(unsigned long coord, unsigned long sx, unsigned long sy);
extern "C" void GXSetTexCoordScaleManually(unsigned long coord, unsigned char enable, unsigned short us, unsigned short vs);

struct K3D_material_WiiRefraction {
    char p000[0xc4];
    char uv0c4[0x3c];                         // +0xC4 UVParams (WGL_StartLevel_SetUV argument)
    K3D_texture* f100;                        // +0x100
    unsigned long f104;                       // +0x104
    char p108[0x4];
    unsigned long f10c;                       // +0x10C
    float f110;                               // +0x110
    char p114[0xc];
    unsigned long f120;                       // +0x120
    unsigned long f124;                       // +0x124
    char p128[0x8];
    unsigned long f130;                       // +0x130
    float f134;                               // +0x134
    float f138;                               // +0x138
    void EndLevel();
    void StartLevel();
};

void WGL_VTXColorTEVSetting(WGL_material_MultiLevelNfo& nfo, enum _GXChannelID& a, enum _GXTevColorArg& b, enum _GXTevAlphaArg& c);















extern long lbl_8054E080;
void WGL_InstanceVTXColorTEVSetting(WGL_material_MultiLevelNfo& nfo, enum _GXChannelID& a, enum _GXTevColorArg& b, enum _GXTevAlphaArg& c);
extern "C" void GXSetTevKAlphaSel(long reg, long sel);
extern "C" void GXSetTevKColorSel(long reg, long sel);
extern "C" void fn_8033F820(long, long, long, long, long);

void K3D_S::RSAlphaFuncSet(unsigned char ref, unsigned char func) {
    switch (ref) {
    case 1:
        fn_8020B190(4, func, 0, 7, 0);
        fn_8020B248(0);
        return;
    case 2:
        fn_8020B190(1, func, 0, 7, 0);
        fn_8020B248(0);
        return;
    case 3:
        fn_8020B190(2, func, 0, 7, 0);
        fn_8020B248(0);
        return;
    default:
        fn_8020B190(7, 0, 1, 7, 0);
        fn_8020B248(1);
        return;
    }
}

long K3D_material_template::BlendModeUsesZWriteByDefault(K3D_RS_AlphaBlend m) {
    long r = 0;
    if ((unsigned long)m <= 0x1C && (((unsigned long)1 << m) & 0x14600001) != 0) {
        r = 1;
    }
    return r;
}

// NONMATCHING: 99% register allocation (target keeps nfo in r31 and the constant 1 in r30)
void WGL_material_StartLevelChanels(WGL_material_MultiLevelNfo& nfo) {
    long flag = 0;
    if (nfo.f14 != 0) {
        if (nfo.f18 != 0) {
            flag = 1;
        }
    }
    if (flag == 0) {
        nfo.fb0 = 0;
        switch (*(long*)((char*)lbl_8054E178 + 0x4D8)) {
        case 5:
            nfo.fb0 = 1;
        case 3:
            nfo.fb0++;
        case 2:
            nfo.fb0++;
        case 1:
            if (ROOT_U32(0x424) & 0x8) {
                nfo.f10 |= 0x8;
            }
            if (ROOT_U32(0x424) & 0x10) {
                nfo.f10 |= 0x10;
            }
            break;
        default:
            goto B30;
        }
    }
B30:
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
        unsigned long t18 = lbl_8054FE44;
        fn_8033DF50(4, &t18);
        unsigned long m = nfo.f10 & 0x18;
        unsigned long col = 0;
        nfo.f24 = m != 0;
        ((_GXColor*)&col)->r = nfo.c28.r;
        ((_GXColor*)&col)->g = nfo.c28.g;
        ((_GXColor*)&col)->b = nfo.c28.b;
        unsigned long t14 = col;
        fn_8033DE70(4, &t14);
        long r29 = (nfo.f10 & 0x18) != 0;
        fn_8033E060(2, 0, 0, r29, 0, 0, 2);
        long r9 = 2;
        if (lbl_8054E100 != 0) {
            r9 = 1;
        }
        fn_8033E060(0, 1, r29, 0, ROOT_U32(0x1B2C0), nfo.f48, r9);
        if (ROOT_U32(0x1B2C4) != 0) {
            WGL_SetNumChans(2);
            unsigned long t10 = lbl_8054FE48;
            fn_8033DF50(5, &t10);
            unsigned long t0c = 0;
            fn_8033DE70(5, &t0c);
            fn_8033E060(3, 0, 0, 0, 0, 2, 1);
            fn_8033E060(1, 1, 0, 0, ROOT_U32(0x1B2C4), 2, 1);
        } else {
            WGL_SetNumChans(1);
        }
        nfo.f10 |= 0x20;
        return;
    }
    ROOT_U32(0x1B2C8) = 0;
    nfo.f24 = 1;
    long r29 = 1;
    if ((unsigned long)(nfo.fb0 - 1) > 1) {
        if (nfo.fb0 != 3) {
            goto DA8;
        }
        fn_8033E060(5, 0, 0, 1, 0, 0, 2);
        r29 = 2;
    }
    fn_8033E060(4, 0, 0, 1, 0, 0, 2);
    WGL_SetNumChans(r29);
    return;
DA8:
    if ((nfo.f10 & 0x18) != 0) {
        fn_8033E060(4, 0, 0, 1, 0, 0, 2);
        WGL_SetNumChans(1);
    } else {
        nfo.f24 = 0;
        unsigned long t08 = *(unsigned long*)&nfo.c28;
        fn_8033DF50(4, &t08);
        fn_8033E060(4, 0, 0, 0, 0, 0, 2);
        WGL_SetNumChans(1);
    }
}

void WGL_material_StartLevelSetTextures(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo) {
    unsigned long f04 = d.f04;
    long r29 = (f04 >> 30) & 1;
    if (r29 != 0 || ((f04 >> 18) & 1) != 0) {
        if (r29 != 0) {
            ((K3D_S*)lbl_8054E178)->SetSampler(d.f48, 0);
            nfo.f08 = nfo.f08 + 1;
        }
        float z = 0.0f;
        unsigned long u = WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)((const char*)&d + 8), (enum _GXTexCoordID)0, z, z);
        nfo.f10 |= u;
        nfo.f38 = 0;
        nfo.f70 = 0;
        nfo.f04 = nfo.f04 + 1;
    }
    if (((d.f04 >> 18) & 1) == 0 && ((d.f04 >> 21) & 1) != 0) {
        ((K3D_S*)lbl_8054E178)->SetSampler(d.f4c, nfo.f08);
        nfo.f3c = nfo.f08;
        nfo.f08 = nfo.f08 + 1;
        if (r29 == 0 || (d.f48 != 0 && (d.f48->s8 != d.f4c->s8 || d.f48->sA != d.f4c->sA))) {
            nfo.f38 = nfo.f04;
            float z = 0.0f;
            nfo.f10 |= WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)((const char*)&d + 8), (enum _GXTexCoordID)nfo.f04, z, z);
            nfo.f04 = nfo.f04 + 1;
        }
    }
    if (nfo.f20 != 0) {
        if (WGL_StartLevel_SetUVLightMap((enum _GXTexCoordID)nfo.f04) != 0) {
            nfo.f04 = nfo.f04 + 1;
        }
        unsigned long p = *(unsigned long*)((char*)lbl_8054E178 + 0x430);
        ((K3D_S*)lbl_8054E178)->SetSampler((K3D_texture*)*(unsigned long*)(p + 0xF4), nfo.f08);
        unsigned long a = nfo.f08;
        unsigned long b = nfo.f04;
        unsigned long c = a + 1;
        nfo.f44 = a;
        nfo.f40 = b - 1;
        nfo.f08 = c;
    }
}

void WGL_material_StartLevelTEVDiffuseLighting(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo) {
    nfo.f00 = 0;
    nfo.fac = d.b44;
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x1B2C8) != 0) {
        return;
    }
    WGL_VTXColorTEVSetting(nfo, *(enum _GXChannelID*)&nfo.f2c, *(enum _GXTevColorArg*)&nfo.f30, *(enum _GXTevAlphaArg*)&nfo.f34);
}

// NONMATCHING: 91% register allocation and block layout (output 60 bytes larger)
extern "C" void fn_8023101C(const void* a, void* b, const void* c, unsigned long mode) {
    K3D_material_template_WiiBasicLevelDesc_* D = (K3D_material_template_WiiBasicLevelDesc_*)a;
    WGL_material_MultiLevelNfo* N = (WGL_material_MultiLevelNfo*)b;
    K3D_material_template_WiiBasicLevelDesc_* base = (K3D_material_template_WiiBasicLevelDesc_*)c;
    unsigned long var24 = N->f00;
    long sp1C = N->f2c;
    long sp18 = N->f30;
    long sp14 = N->f34;
    long var26 = ((*(unsigned long*)D & 0xFFFFFF00UL) + 0x100UL) != 0;
    unsigned long temp8 = D->f04;
    unsigned char temp9 = D->b44;
    N->f90 = 1;
    long var25 = (D->b03 - 0xFF) != 0;
    unsigned long temp23 = *(unsigned long*)&N->c28;
    unsigned long temp29 = temp8 & 0x20000000UL;
    unsigned long temp28 = temp8 & 0x10000000UL;
    unsigned long temp27 = (temp8 >> 0x1E) & 1;
    long temp31 = (temp9 - 0x1A) == 0;
    long temp30 = (temp9 - 0x1C) == 0;
    for (unsigned long k = 4; k < 0x10; k += 4) {
        *(unsigned long*)((char*)N + 0x90 + k) = 4;
    }
    N->f4c = 0;
    if (lbl_8054E080 != 0) {
        for (unsigned long i = 0; i < 0x10; i++) {
            fn_80231C6C(i, 0, 0);
        }
        lbl_8054E080 = 0;
    }
    if (N->f24 != 0 && (temp23 & 0xFFFFFF00UL) != 0) {
        long sp10 = 0xF;
        if (mode != 0) {
            N->f68 = temp23;
            N->f6c = (unsigned short)(N->f6c | 0xF000);
        } else {
            N->KColorSetC(*(enum _GXTevKColorSel*)&sp10, temp23);
        }
        GXSetTevKColorSel(var24, sp10);
        fn_8033FCC0(var24, 0xFF, 0xFF, sp1C);
        fn_8033F820(var24, 0xF, 0xC, 0xE, sp18);
        fn_8033F860(var24, 7, 7, 7, sp14);
        fn_8033F8A0(var24, 0, 0, 0, 1, 1);
        fn_8033F900(var24, 0, 0, 0, 1, 1);
        var24 = N->f00 + 1;
        N->f00 = var24;
        if (ROOT_U32(0x1B2C8) != 0 && ROOT_U32(0x1B2C4) != 0) {
            fn_8033FCC0(var24, 0xFF, 0xFF, 5);
            fn_8033F820(var24, 0xF, 0xC, 0xA, 2);
            fn_8033F860(var24, 7, 7, 7, 1);
            fn_8033F8A0(var24, 1, 0, 0, 1, 1);
            fn_8033F900(var24, 0, 0, 0, 1, 1);
            var24 = N->f00 + 1;
            N->f00 = var24;
        }
        sp1C = 0xFF;
        sp18 = 2;
        sp14 = 1;
    } else if (ROOT_U32(0x1B2C8) != 0 && ROOT_U32(0x1B2C4) != 0) {
        if (sp1C == 4) {
            fn_8033FCC0(var24, 0xFF, 0xFF, 0);
            fn_8033F820(var24, 0xF, 0xF, 0xF, sp18);
            fn_8033F860(var24, 7, 7, 7, sp14);
            fn_8033F8A0(var24, 0, 0, 0, 1, 1);
            fn_8033F900(var24, 0, 0, 0, 1, 1);
            var24 = N->f00 + 1;
            N->f00 = var24;
            sp18 = 2;
            sp14 = 1;
        }
        fn_8033FCC0(var24, 0xFF, 0xFF, 5);
        fn_8033F820(var24, 0xF, 0xC, 0xA, sp18);
        fn_8033F860(var24, 7, 7, 7, sp14);
        fn_8033F8A0(var24, 1, 0, 0, 1, 1);
        fn_8033F900(var24, 0, 0, 0, 1, 1);
        var24 = N->f00 + 1;
        N->f00 = var24;
        sp1C = 0xFF;
        sp18 = 2;
        sp14 = 1;
    }
    if (*(long*)(*(char**)((char*)lbl_8054E178 + 0x8E4) + 0x18) != 0) {
        WGL_InstanceVTXColorTEVSetting(*N, *(enum _GXChannelID*)&sp1C, *(enum _GXTevColorArg*)&sp18, *(enum _GXTevAlphaArg*)&sp14);
        var24 = N->f00;
    }
    long spC = 0xE;
    long sp8 = 0x1E;
    if (mode != 0) {
        N->f64 = *(unsigned long*)D;
        N->f6c = (unsigned short)(N->f6c | 0xF00);
    } else {
        N->KColorSet(*(enum _GXTevKColorSel*)&spC, *(enum _GXTevKAlphaSel*)&sp8, 0, false);
    }
    GXSetTevKAlphaSel(var24, sp8);
    GXSetTevKColorSel(var24, spC);
    N->f2c = sp1C;
    N->f30 = sp18;
    N->f34 = sp14;
    if (temp29 != 0) {
        sp18 = 0xE;
    }
    if (temp28 != 0) {
        sp14 = 6;
    }
    if (N->f20 != 0) {
        fn_8033F820(var24, 0xF, 8, 0xC, sp18);
        fn_8033F860(var24, 7, 7, 7, sp14);
        fn_8033FCC0(var24, N->f40, N->f44, sp1C);
        fn_8033F8A0(var24, 0, 0, 0, 1, 1);
        fn_8033F900(var24, 0, 0, 0, 1, 1);
        sp1C = 0xFF;
        long cr0a = var26 == 0;
        var26 = 0;
        sp18 = 2;
        sp14 = 1;
        N->f10 = N->f10 | 6;
        var24 = N->f00 + 1;
        N->f00 = var24;
        if (cr0a == 0 && temp29 == 0) {
            var26 = 1;
        }
        long cr0b = var25 == 0;
        var25 = 0;
        if (cr0b == 0 && temp28 == 0) {
            var25 = 1;
        }
        N->f2c = sp1C;
        N->f30 = sp18;
        N->f34 = sp14;
    }
    unsigned long temp3 = D->f04;
    if (((temp3 >> 0x12) & 1) == 0) {
        if (((temp3 >> 0x17) & 1) != 0) {
            fn_8033FCC0(var24, N->f38, N->f3c, sp1C);
            fn_8033F820(var24, 0xF, sp18, 0xC, 0xF);
            if (((D->f04 >> 0x1A) & 1) != 0) {
                fn_8033F860(var24, sp14, 7, 4, 7);
            } else {
                fn_8033F860(var24, 7, sp14, 4, 7);
            }
            fn_8033F8A0(var24, 0, 0, 0, 1, 0);
            fn_8033F900(var24, 0, 0, 0, 1, 0);
            unsigned long var3_2 = (D->f04 >> 0x10) & 3;
            if (D->f4c->b10 == 0x1B) {
                var3_2 = 2;
            }
            N->f4c = var3_2;
            if (D->f4c != 0 && var3_2 != 0) {
                long var4;
                switch (var3_2) {
                case 3:
                    var4 = 0;
                    break;
                case 2:
                    var4 = 1;
                    break;
                default:
                    var4 = 2;
                    break;
                }
                fn_80231C6C(var24, 0, N->GetSwapModeTable((enum _GXTevColorChan)var4, 1));
                long v = lbl_8054E080;
                unsigned long t0 = var24 + 1;
                if ((unsigned long)v < t0) {
                    v = (long)t0;
                }
                lbl_8054E080 = v;
            }
            long cr0c = var26 == 0;
            var26 = 0;
            if (cr0c == 0 && temp29 == 0) {
                var26 = 1;
            }
            long cr0d = var25 == 0;
            var25 = 0;
            if (cr0d == 0 && temp28 == 0) {
                var25 = 1;
            }
            var24 = N->f00 + 1;
            N->f00 = var24;
            sp1C = 0xFF;
            sp18 = 0;
            sp14 = 0;
        }
        if (temp27 != 0) {
            unsigned long t0b = (D->f04 >> 0xC) & 3;
            long var4b = 0;
            switch (t0b) {
            case 0:
                break;
            case 3:
                var4b = 0;
block_70:
                fn_80231C6C(var24, 0, N->GetSwapModeTable((enum _GXTevColorChan)var4b, 0));
                {
                    long v2 = lbl_8054E080;
                    unsigned long t1 = var24 + 1;
                    if ((unsigned long)v2 < t1) {
                        v2 = (long)t1;
                    }
                    lbl_8054E080 = v2;
                }
                break;
            case 2:
                var4b = 1;
                goto block_70;
            default:
                var4b = 2;
                goto block_70;
            }
            if (D->f30 != 0) {
                WGL_material_ApplyIndirectTexture(*D, *N, base);
            }
            K3D_texture* t48 = D->f48;
            long var3_5 = 0;
            if (t48 != 0 && t48->b10 != 0x11) {
                var3_5 = 1;
            }
            long var21 = 0xC;
            if (var3_5 != 0) {
                var21 = 8;
            }
            fn_8033FCC0(var24, 0, 0, sp1C);
            if (((D->f04 >> 0x19) & 1) != 0) {
                fn_8033F820(var24, sp18, 0xF, var21, 0xF);
            } else {
                fn_8033F820(var24, 0xF, sp18, var21, 0xF);
            }
            unsigned long temp3_2 = D->f04;
            if (((temp3_2 >> 0x18) & 1) != 0) {
                fn_8033F860(var24, 7, 7, 7, N->f34);
            } else if (((temp3_2 >> 0x17) & 1) != 0) {
                fn_8033F860(var24, 7, 7, 7, sp14);
            } else if (((temp3_2 >> 0x1B) & 1) != 0) {
                fn_8033F860(var24, sp14, 7, 4, 7);
            } else {
                fn_8033F860(var24, 7, sp14, 4, 7);
            }
            fn_8033F8A0(var24, 0, 0, temp31, 1, 0);
            fn_8033F900(var24, 0, 0, temp30, 1, 0);
            long cr0e = var26 == 0;
            var26 = 0;
            if (cr0e == 0 && temp29 == 0) {
                var26 = 1;
            }
            long cr0f = var25 == 0;
            var25 = 0;
            if (cr0f == 0 && temp28 == 0) {
                var25 = 1;
            }
            var24 = N->f00 + 1;
            N->f00 = var24;
            sp1C = 0xFF;
            sp18 = 0;
            sp14 = 0;
        }
        if (var26 != 0 || var25 != 0 || (temp27 == 0 && ((D->f04 >> 0x17) & 1) == 0)) {
            GXSetTevKAlphaSel(var24, sp8);
            GXSetTevKColorSel(var24, spC);
            fn_8033FCC0(var24, 0xFF, 0xFF, sp1C);
            if (var26 == 0) {
                fn_8033F820(var24, 0xF, 0xF, 0xF, sp18);
            } else if (temp29 != 0) {
                fn_8033F820(var24, 0xF, 0xF, 0xF, 0xE);
            } else {
                fn_8033F820(var24, 0xF, sp18, 0xE, 0xF);
            }
            if (var25 == 0) {
                fn_8033F860(var24, 7, 7, 7, sp14);
            } else if (temp28 != 0) {
                fn_8033F860(var24, 7, 7, 7, 6);
            } else {
                fn_8033F860(var24, 7, sp14, 6, 7);
            }
            fn_8033F8A0(var24, 0, 0, 0, 1, 0);
            fn_8033F900(var24, 0, 0, 0, 1, 0);
            var24 = N->f00 + 1;
            N->f00 = var24;
        }
        if (N->f1c != 0 && ((D->f04 >> 0x17) & 1) != 0) {
            GXSetTevKAlphaSel(var24, sp8);
            fn_8033FCC0(var24, 0xFF, 0xFF, sp1C);
            fn_8033F820(var24, 0xF, 0xF, 0xF, sp18);
            fn_8033F860(var24, 7, sp14, 6, 7);
            fn_8033F8A0(var24, 0, 0, 0, 1, 0);
            fn_8033F900(var24, 0, 0, 0, 1, 0);
            unsigned long temp18 = N->f00 + 1;
            N->f00 = temp18;
            sp1C = 0xFF;
            sp18 = 0;
            sp14 = 0;
            if (temp28 == 0) {
                fn_8033FCC0(temp18, 0xFF, 0xFF, N->f2c);
                fn_8033F820(N->f00, 0xF, 0xF, 0xF, 0);
                fn_8033F860(N->f00, 7, N->f34, 0, 7);
                fn_8033F8A0(temp18, 0, 0, 0, 1, 0);
                fn_8033F900(temp18, 0, 0, 0, 1, 0);
                N->f00 = N->f00 + 1;
            }
        }
    }
}

// NONMATCHING: 98% register allocation (target loads the table base into r7 and the index*4 into r8)
extern "C" void fn_80231C6C(long idx, long a, long b) {
    char* R = (char*)lbl_8054E1C8;
    if (((long*)(R + 0xb0))[idx] == a && ((long*)(R + 0xf0))[idx] == b && *(long*)R == 0) {
        return;
    }
    ((long*)(R + 0xb0))[idx] = a;
    ((long*)(R + 0xf0))[idx] = b;
    fn_8033FB30(idx, ((long*)(R + 0xb0))[idx], ((long*)(R + 0xf0))[idx]);
}

// NONMATCHING: 92% register allocation (count re-read from memory matches, register choice differs)
long WGL_material_MultiLevelNfo::GetSwapModeTable(enum _GXTevColorChan chan, unsigned long arg2) {
    char* R = (char*)this;
    long count = *(long*)(R + 0x90);
    for (long i = 1; i < count; i++) {
        if (*(long*)(R + 0x90 + i * 4) == (long)chan && *(unsigned long*)(R + 0x9C + i * 4) == arg2) {
            return i;
        }
    }
    if (arg2 != 0) {
        GXSetTevSwapModeTable(*(long*)(R + 0x90), 0, 1, 2, (long)chan);
    } else {
        GXSetTevSwapModeTable(*(long*)(R + 0x90), (long)chan, (long)chan, (long)chan, 3);
    }
    *(long*)(R + 0x94 + (*(long*)(R + 0x90) - 1) * 4) = (long)chan;
    *(unsigned long*)(R + 0xA0 + (*(long*)(R + 0x90) - 1) * 4) = arg2;
    long ret = *(long*)(R + 0x90);
    *(long*)(R + 0x90) = ret + 1;
    return ret;
}

// NONMATCHING: 99% scratch-register choice for the d.f34 index products (logic, stack layout and saved registers match)
void WGL_material_ApplyIndirectTexture(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo, const K3D_material_template_WiiBasicLevelDesc_* base) {
    unsigned long ord;
    unsigned long unit;
    unsigned long sel;
    K3D_texture* sub = 0;
    long ly;
    long lx;
    float s[2];
    K3D_texture* tex = d.f48;
    s[0] = d.f3c * ((float)tex->s8 * lbl_8054FE4C);
    s[1] = d.f40 * ((float)tex->sA * lbl_8054FE4C);
    float mt[2][3] = { { 0.0f, 0.0f, s[0] }, { 0.0f, s[1], 0.0f } };
    unit = nfo.f08;
    ((K3D_S*)lbl_8054E178)->SetSampler(d.f30, unit);
    nfo.f08 = nfo.f08 + 1;
    ord = nfo.f0c;
    sel = *(unsigned long*)((char*)&nfo + 0x70 + d.f34 * 4);
    const K3D_material_template_WiiBasicLevelDesc_* b = &base[d.f34];
    if (((b->f04 >> 18) & 1) == 0) {
        sub = b->f48;
        if (sub == 0) {
            sub = b->f4c;
        }
    }
    if (sub == 0) {
        lx = 0;
        ly = 0;
        GXSetTexCoordScaleManually(sel, 1, d.f30->s8, d.f30->sA);
        *(unsigned long*)((char*)&nfo + 0x80 + d.f34 * 4) = 1;
    } else {
        long dw = sub->s8 / d.f30->s8;
        long dh = sub->sA / d.f30->sA;
        lx = ((unsigned long)dw > 1) ? u32_Log2__FUl(dw) : 0;
        ly = ((unsigned long)dh > 1) ? u32_Log2__FUl(dh) : 0;
    }
    GXSetIndTexOrder(ord, sel, unit);
    GXSetIndTexCoordScale(ord, lx, ly);
    GXSetIndTexMtx(1, &mt[0][0], 1);
    GXSetTevIndirect(nfo.f00, ord, 0, 7, 1, 0, 0, (unsigned char)(d.f38 != 0), 0, 0);
    nfo.f0c = nfo.f0c + 1;
}

// NONMATCHING: 95% register allocation and block layout of the per-blend-mode stage calls (logic checked against the asm: same 148 calls in order, same arguments)
void WGL_material_StartLevelTEVBlendDesc(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo, const K3D_material_template_WiiBasicLevelDesc_* base, unsigned long stage) {
    unsigned long f04 = d.f04;
    if ((f04 & 0x80000000) == 0) {
        return;
    }
    unsigned long s = nfo.f00;                // current TEV stage (r31)
    unsigned long r29 = nfo.f04;
    unsigned long r28 = nfo.f08;
    unsigned long r27 = nfo.f3c;
    unsigned long r26 = nfo.f38;
    unsigned long A = 0;                      // r25
    unsigned long B = 0;                      // r24
    enum _GXTevKColorSel kc;
    enum _GXTevKAlphaSel ka;
    bool r30 = false;
    if (f04 & 0x40000000) {
        if (!(f04 & 0x40000) && d.f30 != 0 && d.f38 != 0) {
            r30 = true;
        }
    }
    if (r30) {
        unsigned long t = nfo.f00;
        GXSetTevKAlphaSel(t, 0);
        fn_8033F820(t, 0xf, 0xf, 0xc, 0);
        fn_8033F860(t, 7, 7, 6, 0);
        fn_8033F8A0(t, 0, 0, 0, 1, 0);
        fn_8033F900(t, 0, 0, 0, 1, 0);
        fn_8033FCC0(t, *(unsigned long*)((char*)&nfo + 0x70 + (d.f38 - 1) * 4), r28, 0xff);
        s = nfo.f00 + 1;
        nfo.f00 = s;
    }
    if ((d.f04 & 0x40000000) || (d.f04 & 0x40000)) {
        float z = 0.0f;
        unsigned long u = WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)((const char*)&d + 8), (enum _GXTexCoordID)r29, z, z);
        nfo.f10 |= u;
        *(unsigned long*)((char*)&nfo + 0x70 + stage * 4) = r29;
        nfo.f04 = nfo.f04 + 1;
        if (d.f04 & 0x40000) {
            return;
        }
        nfo.f38 = r29;
    }
    {
        const unsigned char* pb = (const unsigned char*)&d;
        unsigned char kb[4];
        kb[0] = pb[0];
        kb[1] = pb[1];
        kb[2] = pb[2];
        kb[3] = pb[3];
        unsigned long word = *(unsigned long*)kb;
        kc = _GX_TKCS_NONE;
        ka = _GX_TKAS_NONE;
        A = 0xe;
        B = 0xe;
        stage = 6;
        nfo.KColorSet(kc, ka, word, false);
        GXSetTevKAlphaSel(s, ka);
        GXSetTevKColorSel(s, kc);
    }
    if (d.f48 != 0 && (d.f04 & 0x40000000)) {
        ((K3D_S*)lbl_8054E178)->SetSampler(d.f48, nfo.f08);
        nfo.f08 = nfo.f08 + 1;
    }
    if ((d.f04 & 0x80000000) && d.f4c != 0 && (d.f04 & 0x200000)) {
        ((K3D_S*)lbl_8054E178)->SetSampler(d.f4c, nfo.f08);
        nfo.f3c = nfo.f08;
        nfo.f08 = nfo.f08 + 1;
    }
    bool p1 = false;
    bool p2 = false;
    if ((d.f04 & 0x200000) && !r30) {
        if (d.f4c != 0) {
            p1 = true;
        } else if (d.f04 & 0x400000) {
            p2 = true;
        }
    }
    if (p1 || p2) {
        if (p1) {
            if (!(d.f04 & 0x40000000) || d.f48 == 0) {
                nfo.f38 = r29;
                float z = 0.0f;
                unsigned long u = WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)((const char*)&d + 8), (enum _GXTexCoordID)r29, z, z);
                nfo.f10 |= u;
                nfo.f04 = nfo.f04 + 1;
            } else if (!(d.f48->s8 == d.f4c->s8 && d.f48->sA == d.f4c->sA)) {
                nfo.f38 = r29 + 1;
                float z = 0.0f;
                unsigned long u = WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)((const char*)&d + 8), (enum _GXTexCoordID)(r29 + 1), z, z);
                nfo.f10 |= u;
                nfo.f04 = nfo.f04 + 1;
            }
            unsigned long mode = (d.f04 >> 16) & 3;
            if (d.f4c->b10 == 0x1b) {
                mode = 2;
            }
            nfo.f4c = mode;
            if ((d.f04 & 0x800000) && !(d.f04 & 0x400000) && mode != 0) {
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
                long idx = nfo.GetSwapModeTable((enum _GXTevColorChan)chan, 1);
                fn_80231C6C(s, 0, idx);
                unsigned long m = lbl_8054E080;
                if (m < s + 1) {
                    m = s + 1;
                }
                lbl_8054E080 = m;
            }
        }
        // block H
        bool h480 = false;
        if (d.f04 & 0x800000) {
            fn_8033FCC0(s, nfo.f38, nfo.f3c, 0xff);
            h480 = true;
        } else if (d.f04 & 0x400000) {
            fn_8033FCC0(s, r26, r27, 0xff);
            if (nfo.f4c != 0) {
                long chan;
                switch (nfo.f4c) {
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
                long idx = nfo.GetSwapModeTable((enum _GXTevColorChan)chan, 1);
                fn_80231C6C(s, 0, idx);
                unsigned long m = lbl_8054E080;
                if (m < s + 1) {
                    m = s + 1;
                }
                lbl_8054E080 = m;
            }
            h480 = true;
        }
        if (h480) {
            fn_8033F820(s, 0xf, 0xe, 0xc, 0xf);
            if (d.f04 & 0x4000000) {
                fn_8033F860(s, 6, 7, 4, 7);
            } else {
                fn_8033F860(s, 7, 6, 4, 7);
            }
            fn_8033F8A0(s, 0, 0, 0, 1, 2);
            fn_8033F900(s, 0, 0, 0, 1, 2);
            A = 4;
            B = 5;
            stage = 2;
            s = nfo.f00 + 1;
            nfo.f00 = s;
        }
    } else {
        if (d.f04 & 0x8000) {
            stage = 0;
        } else {
            nfo.f4c = 0;
        }
    }
    // L80232550: indirect / swap-table block (bit 1)
    if (d.f04 & 0x40000000) {
        if (d.f30 != 0) {
            WGL_material_ApplyIndirectTexture(d, nfo, base);
        }
        unsigned long m2 = (d.f04 >> 12) & 3;
        if (m2 != 0) {
            long chan;
            switch (m2) {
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
            long idx = nfo.GetSwapModeTable((enum _GXTevColorChan)chan, 0);
            fn_80231C6C(s, 0, idx);
            unsigned long m = lbl_8054E080;
            if (m < s + 1) {
                m = s + 1;
            }
            lbl_8054E080 = m;
        }
        unsigned long w22 = (d.f48 != 0 && d.f48->b10 != 0x11) ? 8 : 0xc;
        fn_8033FCC0(s, r29, r28, nfo.f2c);
        if (d.f04 & 0x2000000) {
            fn_8033F820(s, A, 0xf, w22, 0xf);
        } else {
            fn_8033F820(s, 0xf, A, w22, 0xf);
        }
        if (d.f04 & 0x1000000) {
            fn_8033F860(s, 7, 7, 7, nfo.f34);
        } else if (d.f04 & 0x800000) {
            fn_8033F860(s, 7, 7, 7, stage);
        } else if (d.f04 & 0x8000000) {
            fn_8033F860(s, stage, 7, 4, 7);
        } else {
            fn_8033F860(s, 7, stage, 4, 7);
        }
        fn_8033F8A0(s, 0, 0, 0, 1, 2);
        fn_8033F900(s, 0, 0, 0, 1, 2);
        A = 4;
        B = 5;
        stage = 2;
        s = nfo.f00 + 1;
        nfo.f00 = s;
    }
    // L80232754
    if (!((d.f04 & 0x20000000) && (d.f04 & 0x10000000))) {
        fn_8033FCC0(s, 0xff, 0xff, nfo.f2c);
        if (d.f04 & 0x20000000) {
            fn_8033F820(s, 0xf, 0xf, 0xf, A);
        } else {
            fn_8033F820(s, 0xf, A, nfo.f30, 0xf);
        }
        if (d.f04 & 0x10000000) {
            fn_8033F860(s, 7, 7, 7, stage);
        } else {
            fn_8033F860(s, 7, stage, nfo.f34, 7);
        }
        fn_8033F8A0(s, 0, 0, 0, 1, 2);
        fn_8033F900(s, 0, 0, 0, 1, 2);
        A = 4;
        B = 5;
        stage = 2;
        s = nfo.f00 + 1;
        nfo.f00 = s;
    }
    // L8023285C
    if (nfo.f1c != 0 && (d.f04 & 0x800000)) {
        GXSetTevKAlphaSel(s, ka);
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, 0xf, 0xf, A);
        fn_8033F860(s, 7, stage, 6, 7);
        fn_8033F8A0(s, 0, 0, 0, 1, 2);
        fn_8033F900(s, 0, 0, 0, 1, 2);
        A = 4;
        B = 5;
        stage = 2;
        s = nfo.f00 + 1;
        nfo.f00 = s;
        if (!(d.f04 & 0x10000000)) {
            fn_8033FCC0(s, 0xff, 0xff, nfo.f2c);
            fn_8033F820(s, 0xf, 0xf, 0xf, 4);
            fn_8033F860(s, 7, nfo.f34, 2, 7);
            fn_8033F8A0(s, 0, 0, 0, 1, 2);
            fn_8033F900(s, 0, 0, 0, 1, 2);
            s = nfo.f00 + 1;
            nfo.f00 = s;
        }
    }
    // L802329B0
    if (B == 0xe) {
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, 0xf, 0xc, A);
        fn_8033F860(s, 7, 7, 7, stage);
        fn_8033F8A0(s, 0, 0, 0, 1, 2);
        fn_8033F900(s, 0, 0, 0, 1, 2);
        A = 4;
        B = 5;
        stage = 2;
        s = nfo.f00 + 1;
        nfo.f00 = s;
    }
    // switch on the blend mode (jump table, cases 0..30); bodies in address order
    switch (d.b44) {
    case 1:   // 80232A70
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0, A, B, 0xf);
        fn_8033F860(s, 0, 7, stage, stage);
        fn_8033F8A0(s, 0, 0, 0, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 7:   // 80232AFC
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, A, 0, B, 0xf);
        fn_8033F860(s, stage, 0, stage, 7);
        fn_8033F8A0(s, 0, 0, 0, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 14:  // 80232B88
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, A, B, 0);
        fn_8033F860(s, stage, 7, 7, 0);
        fn_8033F8A0(s, 0, 0, 0, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 12:  // 80232C14
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, 0, B, 0xf);
        fn_8033F860(s, 7, 0, stage, 7);
        fn_8033F8A0(s, 0, 0, 0, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 29:  // 80232CA0 (two stages)
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, 0, A, 0xf);
        fn_8033F860(s, 7, 7, 7, stage);
        fn_8033F8A0(s, 0, 0, 0, 1, 2);
        fn_8033F900(s, 0, 0, 0, 1, 2);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0, A, B, 0xf);
        fn_8033F860(s, 7, 0, stage, 7);
        fn_8033F8A0(s, 0, 0, 0, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 30:  // 80232DB4 (two stages)
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, 0, A, 0xf);
        fn_8033F860(s, 7, 7, 7, stage);
        fn_8033F8A0(s, 0, 0, 1, 1, 2);
        fn_8033F900(s, 0, 0, 0, 1, 2);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0, A, B, 0xf);
        fn_8033F860(s, 7, 0, stage, 7);
        fn_8033F8A0(s, 0, 0, 0, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 11:  // 80232EC8
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, 0, A, 0xf);
        fn_8033F860(s, 7, 0, stage, 7);
        fn_8033F8A0(s, 0, 0, 0, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 15:  // 80232F54
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, 0, A, 0xf);
        fn_8033F860(s, 7, 0, stage, 7);
        fn_8033F8A0(s, 0, 0, 1, 1, 0);
        fn_8033F900(s, 0, 0, 1, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 5:   // 80232FE0
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, 0xc, A, 0);
        fn_8033F860(s, stage, 7, 7, 0);
        fn_8033F8A0(s, 0, 0, 0, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 6:   // 8023306C
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, 0xc, A, 0);
        fn_8033F860(s, stage, 7, 7, 0);
        fn_8033F8A0(s, 1, 0, 0, 1, 0);
        fn_8033F900(s, 1, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 2:   // 802330F8
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0, 0xf, B, A);
        fn_8033F860(s, 0, 7, stage, stage);
        fn_8033F8A0(s, 0, 0, 0, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 3:   // 80233184
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0, A, 1, 0xf);
        fn_8033F860(s, 7, 7, 7, 0);
        fn_8033F8A0(s, 0, 0, 0, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 4:   // 80233210
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, A, 1, 0);
        fn_8033F860(s, 7, 7, 7, 0);
        fn_8033F8A0(s, 0, 0, 0, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 25:  // 8023329C
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xf, A, 1, 0);
        fn_8033F860(s, 7, 7, 7, 0);
        fn_8033F8A0(s, 0, 0, 1, 1, 0);
        fn_8033F900(s, 0, 0, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    case 27:  // 80233328
        GXSetTevKAlphaSel(s, 0);
        fn_8033FCC0(s, 0xff, 0xff, 0xff);
        fn_8033F820(s, 0xc, 0xf, A, 0);
        fn_8033F860(s, 6, 7, stage, 0);
        fn_8033F8A0(s, 1, 1, 0, 1, 0);
        fn_8033F900(s, 1, 1, 0, 1, 0);
        s = nfo.f00 + 1;
        nfo.f00 = s;
        break;
    default:  // 0, 8-10, 13, 16-24, 26, 28: no body (end)
        break;
    }
}

void WGL_material_Mul2X(WGL_material_MultiLevelNfo& nfo, bool b) {
    if (ROOT_U32(0xDC) != 0) {
        if (b) {
            long v = nfo.f00;
            fn_8033FCC0(v, 0xFF, 0xFF, 0xFF);
            fn_8033F820(v, 0xF, 0xF, 0xF, 0);
            fn_8033F860(v, 7, 7, 7, 0);
            fn_8033F8A0(v, 0, 0, 1, 1, 0);
            fn_8033F900(v, 0, 0, 0, 1, 0);
            nfo.f00 = nfo.f00 + 1;
            return;
        }
        fn_8033F8A0(nfo.f00 - 1, 0, 0, 1, 1, 0);
    }
}

// NONMATCHING: 99% register allocation
void WGL_material_StartLevelDepthDark(WGL_material_MultiLevelNfo& nfo) {
    if (nfo.f00 == 0) {
        nfo.f00 = 1;
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    if (ROOT_F32(0x98) > ROOT_F32(0x9C)) {
        unsigned long colour = ROOT_U32(0xA0);
        long st;
        unsigned long rid = nfo.f08;
        unsigned long fid = nfo.f04;
        GXLoadTexObj(*(void**)((char*)lbl_8054E178 + 0x1ADF8), rid);
        WGL_DepthDark((enum _GXTexCoordID)fid, ROOT_F32(0x98), ROOT_F32(0x9C));
        nfo.f58 = nfo.f04;
        if (nfo.fac == 2) {
            unsigned long lo = colour & 0xFF;
            float k = (float)lo * lbl_8054F368;
            ABGR_u32_Mul(colour & 0xFFFFFF00, k);
            colour = (colour & 0xFFFFFF00) | lo;
        }
        unsigned long sp8 = colour;
        GXSetTevColor(3, &sp8);
        st = nfo.f00;
        fn_8033FCC0(st, fid, rid, 0xFF);
        fn_8033F820(st, 6, 0, 8, 0xF);
        fn_8033F860(st, 7, 7, 7, 0);
        fn_8033F8A0(st, 0, 0, 0, 1, 0);
        fn_8033F900(st, 0, 0, 0, 1, 0);
        nfo.f00 = nfo.f00 + 1;
        nfo.f04 = nfo.f04 + 1;
        nfo.f08 = nfo.f08 + 1;
    }
}

// NONMATCHING: 98% float load order and register allocation
extern "C" void fn_80233668(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo) {
    void* p = *(void**)((char*)lbl_8054E178 + 0x430);
    if (p != 0 && *(unsigned long*)((char*)p + 0xE0) != 0) {
        float z = lbl_8054F060;
        float f31 = *(float*)((char*)p + 0xE4);
        if (z != f31) {
            long st = nfo.f00;
            fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
            unsigned char t = d.b44;
            if (t == 0x0B || t == 0x0F) {
                GXSetTevKColorSel(st, fn_802A61DC(lbl_8054FBC0 * f31));
                fn_8033F820(st, 0xF, 0, 0xC, 0xE);
                fn_8033F860(st, 7, 7, 7, 0);
                fn_8033F8A0(st, 0, 0, 0, 1, 0);
                fn_8033F900(st, 0, 0, 0, 1, 0);
            } else if ((unsigned char)(t + 0xFB) <= 1) {
                GXSetTevKColorSel(st, 7 - fn_802A61DC(lbl_8054FBC0 * f31));
                fn_8033F820(st, 0xF, 0, 0xE, 0xF);
                fn_8033F860(st, 7, 7, 7, 0);
                fn_8033F8A0(st, 0, 0, 0, 1, 0);
                fn_8033F900(st, 0, 0, 0, 1, 0);
            } else {
                ((K3D_S*)lbl_8054E178)->RSBlend((K3D_RS_AlphaBlend)1);
                ROOT_U32(0x1AE30) = 0;
                ROOT_U32(0x1AE28) = 1;
                ((K3D_S*)lbl_8054E178)->RSDepthApplyAlways();
                GXSetTevKAlphaSel(st, 7 - fn_802A61DC(lbl_8054FBC0 * f31));
                fn_8033F820(st, 0xF, 0xF, 0xF, 0);
                if (d.b44 == 0 && d.b45 == 0) {
                    fn_8033F860(st, 7, 7, 7, 6);
                } else {
                    fn_8033F860(st, 7, 0, 6, 7);
                }
                fn_8033F8A0(st, 0, 0, 0, 1, 0);
                fn_8033F900(st, 0, 0, 0, 1, 0);
            }
            nfo.f00 = nfo.f00 + 1;
        }
    }
}

void WGL_material_StartLevelEndDesc(WGL_material_MultiLevelNfo& nfo) {
    if (nfo.f00 == 0) {
        nfo.f00 = 1;
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    unsigned long t = nfo.f10;
    ROOT_U32(0x424) = ROOT_U32(0x424) & ~(~t & 0x3E);
    ROOT_U32(0x424) = ROOT_U32(0x424) & 0xF0000FFF;
    ROOT_U32(0x424) = ROOT_U32(0x424) | (nfo.f10 & 0x0FFFF000);
    fn_8021814C((unsigned char)nfo.f00);
    unsigned long f04 = nfo.f04;
    void* base = lbl_8054E1C8;
    *(unsigned char*)((char*)base + 0xA9) = (unsigned char)f04;
    fn_8033C280((unsigned char)f04, base);
    WGL_SetNumIndStages((unsigned char)nfo.f0c);
    unsigned long k0 = nfo.f5c;
    GXSetTevKColor(0, &k0);
    unsigned long k1 = nfo.f60;
    GXSetTevKColor(1, &k1);
    unsigned long k2 = nfo.f64;
    GXSetTevKColor(2, &k2);
    unsigned long k3 = nfo.f68;
    GXSetTevKColor(3, &k3);
}

void WGL_SetNumIndStages(unsigned char n) {
    char* R = (char*)lbl_8054E1C8;
    if (*(unsigned char*)(R + 0xab) == n && *(long*)R == 0) {
        return;
    }
    *(unsigned char*)(R + 0xab) = n;
    GXSetNumIndStages(n);
}

// NONMATCHING: 99% register allocation (r30/r31 swapped for c5D and the level offset; level index kept in a separate register by the target)
struct DescBits_ {                            // K3D_material_template_WiiBasicLevelDesc_::f04, one field per bit (b0 = MSB)
    unsigned long b0 : 1;
    unsigned long b1 : 1;
    unsigned long b2 : 1;
    unsigned long b3 : 1;
    unsigned long b4 : 1;
    unsigned long b5 : 1;
    unsigned long b6 : 1;
    unsigned long b7 : 1;
    unsigned long b8 : 1;
    unsigned long b9 : 1;
    unsigned long b10 : 1;
    unsigned long b11 : 1;
    unsigned long b12 : 1;
    unsigned long b13 : 1;
    unsigned long b14 : 1;
    unsigned long b15 : 1;
    unsigned long b16 : 1;
    unsigned long b17 : 1;
    unsigned long b18 : 1;
    unsigned long b19 : 1;
    unsigned long b20 : 1;
    unsigned long b21 : 1;
    unsigned long b22 : 1;
    unsigned long b23 : 1;
    unsigned long b24 : 1;
    unsigned long b25 : 1;
    unsigned long b26 : 1;
    unsigned long b27 : 1;
    unsigned long b28 : 1;
    unsigned long b29 : 1;
    unsigned long b30 : 1;
    unsigned long b31 : 1;
};
extern "C" void fn_80233A58(K3D_material_WiiMultiTex* self) {
    unsigned char c5D;
    long off;
    K3D_RS_state_* st = (K3D_RS_state_*)*(void**)((char*)lbl_8054E178 + 0x114);
    unsigned long c5C = st->b5C;
    unsigned long c5E = st->b5E;
    c5D = st->b5D;
    ((K3D_S*)lbl_8054E178)->RSDepthFunc(((self->f04 & 4) != 0) + 2);
    long v3;
    if (((DescBits_*)&((K3D_material_template_WiiBasicLevelDesc_*)self->f20)->f04)->b11) {
        v3 = 1;
    } else if (((DescBits_*)&((K3D_material_template_WiiBasicLevelDesc_*)self->f20)->f04)->b12) {
        v3 = 0;
    } else {
        v3 = K3D_material_template::BlendModeUsesZWriteByDefault((K3D_RS_AlphaBlend)((K3D_material_template_WiiBasicLevelDesc_*)self->f20)->b44);
    }
    {
        char* r = (char*)lbl_8054E178;
        *(unsigned long*)(r + 0x1AE30) = v3;
        *(unsigned long*)(r + 0x1AE28) = 1;
    }
    unsigned long f2c = 0;
    if (((DescBits_*)&((K3D_material_template_WiiBasicLevelDesc_*)self->f20)->f04)->b17 && (ROOT_U32(0x418) & 0x4000) != 0) {
        f2c = 1;
    }
    {
        char* r = (char*)lbl_8054E178;
        *(unsigned long*)(r + 0x1AE2C) = f2c;
        *(unsigned long*)(r + 0x1AE28) = 1;
    }
    ((K3D_S*)lbl_8054E178)->RSDepthApplyAlways();
    ROOT_U32(0x424) = ROOT_U32(0x424) & 0xF0000FFF;
    unsigned long n = self->nLevels;
    if (n != 0 && st->f64 != 0) {
        unsigned long r26 = c5C;
        long r25 = 0;
        long r24 = 0;
        long cnt = 0;
        for (unsigned long k = 0; k < n; k++) {
            if ((((K3D_material_template_WiiBasicLevelDesc_*)self->f20)[k].f04 >> 31) != 0) {
                break;
            }
            cnt++;
        }
#define LV (((K3D_material_template_WiiBasicLevelDesc_*)self->f20)[cnt])
#define LVB ((DescBits_*)&LV.f04)
        if (LV.b45 == 2) {
            fn_8020B190(1, LV.b46, 0, 4, 0);
            fn_8020B248(0);
        } else if (LV.b45 != 0) {
            ((K3D_S*)lbl_8054E178)->RSAlphaFuncSet(LV.b45, LV.b46);
        } else {
            fn_8020B190(4, 0, 0, 7, 0);
            fn_8020B248(0);
        }
        if (LVB->b10 && LVB->b8 && LV.f4c != 0) {
            ((K3D_S*)lbl_8054E178)->SetSampler(LV.f4c, c5D);
            r25 = 1;
            r24 = LVB->b5;
        } else if (LVB->b1 && LV.f48 != 0) {
            ((K3D_S*)lbl_8054E178)->SetSampler(LV.f48, c5D);
            r25 = 1;
            r24 = LVB->b4;
        }
        WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)((char*)&LV + 8), (enum _GXTexCoordID)r26, lbl_8054F060, lbl_8054F060);
        c5C = c5C + 1;
        unsigned long spC = lbl_8054FE50;
        ((unsigned char*)&spC)[3] = LV.b03;
        unsigned long sp8 = spC;
        GXSetTevColor(3, &sp8);
        if (r25 != 0) {
            fn_8033FCC0(c5E, r26, c5D, 0xFF);
            fn_8033F820(c5E, 0xF, 0xF, 0xF, 0);
            fn_8033F8A0(c5E, 0, 0, 0, 1, 0);
            if (r24 != 0) {
                fn_8033F860(c5E, 3, 7, 4, 7);
            } else {
                fn_8033F860(c5E, 7, 3, 4, 7);
            }
            fn_8033F900(c5E, 0, 0, 0, 1, 0);
            if (st->f60 != 0) {
                c5E = c5E + 1;
                fn_8033FCC0((unsigned char)c5E, 0xFF, 0xFF, 0xFF);
                fn_8033F820((unsigned char)c5E, 0xF, 0, 1, 0xF);
                fn_8033F8A0((unsigned char)c5E, 0, 0, 0, 1, 0);
                fn_8033F860((unsigned char)c5E, 7, 7, 7, 0);
                fn_8033F900((unsigned char)c5E, 0, 0, 0, 1, 0);
            }
        } else {
            fn_8033FCC0(c5E, r26, 0xFF, 0xFF);
            if (st->f60 != 0) {
                fn_8033F820(c5E, 0xF, 0, 7, 0xF);
            } else {
                fn_8033F820(c5E, 0xF, 0xF, 0xF, 0);
            }
            fn_8033F8A0(c5E, 0, 0, 0, 1, 0);
            fn_8033F860(c5E, 7, 7, 7, 3);
            fn_8033F900(c5E, 0, 0, 0, 1, 0);
        }
        c5E = c5E + 1;
    } else {
        fn_8020B190(4, 0, 0, 7, 0);
        fn_8020B248(0);
        fn_8033FCC0(c5E, 0xFF, 0xFF, 0xFF);
        GXSetTevKAlphaSel(c5E, 0x1C);
        fn_8033F820(c5E, 0, 0xF, 0xC, 0);
        fn_8033F8A0(c5E, 0, 0, 0, 1, 0);
        fn_8033F860(c5E, 7, 7, 6, 7);
        fn_8033F900(c5E, 0xC, 0, 0, 1, 0);
        c5E = c5E + 1;
    }
    ((K3D*)lbl_8054E178)->CameraLinearDepthBias(self->f24);
    void* w = lbl_8054E1C8;
    *((unsigned char*)w + 0xA9) = c5C;
    fn_8033C280(c5C, w);
    fn_8021814C((unsigned char)c5E);
}

// NONMATCHING: 98% register allocation
void K3D_material_WiiMultiTex::EndLevel() {
    char* N = (char*)lbl_8054E178 + 0x1B000;
    ((K3D_material_template*)this)->UnapplyModifiers();
    if (ROOT_U32(0x104) != ROOT_U32(0x114) && *(long*)(N + 0xC) != 0) {
        WGL_SetNumIndStages(0);
        for (unsigned long i = 0; i < *(unsigned long*)N; i++) {
            GXSetTevDirect(i);
        }
        for (unsigned long i = 0; i < *(unsigned long*)(N + 0xC); i++) {
            GXSetIndTexCoordScale(i, 0, 0);
        }
        unsigned long off = 0;
        for (unsigned long lv = 0; lv < this->nLevels; lv++) {
            if (*(long*)(N + 0x80 + off) != 0) {
                GXSetTexCoordScaleManually(*(unsigned long*)(N + 0x70 + off), 0, 0, 0);
            }
            off += 4;
        }
    }
}

// NONMATCHING: 98% register allocation (target keeps the constants 4/1 in r31 and the fog colour in r28) and fog argument load order
// Inline helper (no symbol of its own): GX TEV stage count cache at WGL state +0xAA.
inline __attribute__((always_inline)) void WGL_SetNumTevStages_(unsigned char n) {
    char* R = (char*)lbl_8054E1C8;
    if (*(unsigned char*)(R + 0xaa) == n && *(long*)R == 0) {
        return;
    }
    *(unsigned char*)(R + 0xaa) = n;
    fn_8033FE20(n);
}
extern "C" void fn_802340A4(K3D_material_WiiRefraction* self) {
    unsigned long colour = lbl_8054FE58;
    WGL_material_MultiLevelNfo* N = (WGL_material_MultiLevelNfo*)((char*)lbl_8054E178 + 0x1B000);
    long sp30 = 4;
    long sp2C = 0xA;
    long sp28 = 5;
    unsigned long t24;
    unsigned long t20;
    unsigned long t1c;
    unsigned long t14;
    unsigned long t18;
    unsigned long col;
    memset(N, 0, 0xC0);
    N->f2c = 4;
    N->f30 = 0xA;
    N->f34 = 5;
    N->f48 = 2;
    N->f18 = self->f120;
    N->f14 = 1;
    WGL_SetBlendMode((enum _GXBlendMode)1, (enum _GXBlendFactor)4, (enum _GXBlendFactor)5, (enum _GXLogicOp)0);
    long var3 = 0;
    if (N->f14 != 0 && N->f18 != 0) {
        var3 = 1;
    }
    if (var3 == 0) {
        N->fb0 = 0;
        switch (*(long*)((char*)lbl_8054E178 + 0x4D8)) {
        case 5:
            N->fb0 = N->fb0 + 1;
        case 3:
            N->fb0 = N->fb0 + 1;
        case 2:
            N->fb0 = N->fb0 + 1;
        case 1:
            if ((ROOT_U32(0x424) & 8) != 0) {
                N->f10 = N->f10 | 8;
            }
            if ((ROOT_U32(0x424) & 0x10) != 0) {
                N->f10 = N->f10 | 0x10;
            }
            break;
        }
    }
    void* p430 = (void*)ROOT_U32(0x430);
    if (p430 != 0 && *(unsigned long*)((char*)p430 + 0xF4) != 0 && (ROOT_U32(0x418) & 0x200) != 0 && (ROOT_U32(0x424) & 4) != 0) {
        N->f20 = 1;
    } else {
        N->f20 = 0;
    }
    if (N->f14 == 0 && (ROOT_U32(0x1B2C0) != 0 || ROOT_U32(0x1B2C4) != 0)) {
        ROOT_U32(0x1B2C8) = 1;
        t18 = lbl_8054FE64;
        fn_8033DF50(4, &t18);
        col = 0;
        N->f24 = (N->f10 & 0x18) != 0;
        ((_GXColor*)&col)->r = N->c28.r;
        ((_GXColor*)&col)->g = N->c28.g;
        ((_GXColor*)&col)->b = N->c28.b;
        t14 = col;
        fn_8033DE70(4, &t14);
        long r26 = (N->f10 & 0x18) != 0;
        fn_8033E060(2, 0, 0, r26, 0, 0, 2);
        long r9 = 2;
        if (lbl_8054E100 != 0) {
            r9 = 1;
        }
        fn_8033E060(0, 1, r26, 0, ROOT_U32(0x1B2C0), N->f48, r9);
        if (ROOT_U32(0x1B2C4) != 0) {
            WGL_SetNumChans(2);
            t1c = lbl_8054FE68;
            fn_8033DF50(5, &t1c);
            t20 = 0;
            fn_8033DE70(5, &t20);
            fn_8033E060(3, 0, 0, 0, 0, 2, 1);
            fn_8033E060(1, 1, 0, 0, ROOT_U32(0x1B2C4), 2, 1);
        } else {
            WGL_SetNumChans(1);
        }
        N->f10 = N->f10 | 0x20;
    } else {
        long var26 = 1;
        ROOT_U32(0x1B2C8) = 0;
        N->f24 = 1;
        switch (N->fb0) {
        case 3:
            fn_8033E060(5, 0, 0, 1, 0, 0, 2);
            var26 = 2;
        case 1:
        case 2:
            fn_8033E060(4, 0, 0, 1, 0, 0, 2);
            WGL_SetNumChans((unsigned char)var26);
            break;
        default:
            if ((N->f10 & 0x18) != 0) {
                fn_8033E060(4, 0, 0, 1, 0, 0, 2);
                WGL_SetNumChans(1);
            } else {
                N->f24 = 0;
                t24 = *(unsigned long*)&N->c28;
                fn_8033DF50(4, &t24);
                fn_8033E060(4, 0, 0, 0, 0, 0, 2);
                WGL_SetNumChans(1);
            }
            break;
        }
    }
    if (self->f104 != 0 && self->f100 != 0) {
        ((K3D_S*)lbl_8054E178)->SetSampler(self->f100, 0);
    }
    N->f10 = N->f10 | WGL_StartLevel_SetUV((const K3D_material_tt_UVParams*)self->uv0c4, (enum _GXTexCoordID)0, lbl_8054F060, lbl_8054F060);
    *(unsigned char*)((char*)lbl_8054E1C8 + 0xA9) = 1;
    fn_8033C280(1, lbl_8054E1C8);
    N->f04 = N->f04 + 1;
    WGL_VTXColorTEVSetting(*N, *(enum _GXChannelID*)&sp30, *(enum _GXTevColorArg*)&sp2C, *(enum _GXTevAlphaArg*)&sp28);
    switch (sp28) {
    case 5:
        sp2C = 0xB;
        break;
    case 7:
        sp2C = 0xF;
        break;
    case 1:
        sp2C = 3;
        break;
    default:
        sp2C = 0xC;
        break;
    }
    if (self->f120 != 0) {
        fn_8033FCC0(N->f00, 0, 0, 0xFF);
        if (self->f124 != 0) {
            fn_8033F860(N->f00, 7, 7, 7, 4);
        } else {
            fn_8033F860(N->f00, 7, 7, 7, 6);
        }
    } else {
        fn_8033FCC0(N->f00, 0, 0, sp30);
        if (self->f124 != 0) {
            fn_8033F860(N->f00, 7, 4, sp28, 7);
        } else {
            fn_8033F860(N->f00, 7, 7, 7, sp28);
        }
    }
    fn_8033F900(N->f00, 0, 0, 0, 1, 0);
    GXSetTevKColorSel(N->f00, 0xC);
    lbl_8054D218 = N->f00;
    if (self->f10c != 0) {
        float* tgt = (float*)((char*)ROOT_U32(0x124) + 0x54);
        *tgt = self->f110;
        unsigned long spC = lbl_8054FE5C;
        GXSetTevKColor(0, &spC);
        fn_8033F820(N->f00, 0xF, 8, 0xE, 0xF);
        fn_8033F8A0(N->f00, 0, 0, 0, 1, 0);
    } else {
        unsigned long sp8 = lbl_8054FE60;
        GXSetTevKColor(0, &sp8);
        fn_8033F820(N->f00, 0xF, 8, 0xE, 0xF);
        fn_8033F8A0(N->f00, 0, 0, 0, 1, 0);
    }
    GXSetTevSwapModeTable(3, 0, 1, 3, 2);
    fn_80231C6C(lbl_8054D218, 0, 3);
    N->f00 = N->f00 + 1;
    WGL_SetNumTevStages_(N->f00);
    if (self->f130 != 0 && self->f138 > self->f134) {
        float f31 = fn_8027FF98(lbl_8054E194);
        ((WGL_HW_States*)lbl_8054E1C8)->SetFog((enum _GXFogType)2, self->f134, self->f138, fn_8027FF90(lbl_8054E194), f31, colour);
        return;
    }
    ((WGL_HW_States*)lbl_8054E1C8)->SetFog((enum _GXFogType)0, lbl_8054F060, lbl_8054F078, lbl_8054F060, lbl_8054F078, *(unsigned long*)&((WGL_HW_States*)lbl_8054E1C8)->b1d4);
}

void WGL_HW_States::SetFog(enum _GXFogType type, float a, float b, float c, float d, unsigned long color) {
    unsigned long spC;
    unsigned long sp8 = color;
    unsigned char* cb = (unsigned char*)&sp8;
    if (f1d0 != (long)type || f1d8 != a || f1dc != b || f1e0 != c || f1e4 != d || *(unsigned long*)&b1d4 != color || f00 != 0) {
        spC = color;
        fn_8033FE50((long)type, &spC, a, b, c, d);
        f1d0 = (long)type;
        f1d8 = a;
        f1dc = b;
        f1e0 = c;
        f1e4 = d;
        b1d4 = cb[0];
        b1d5 = cb[1];
        b1d6 = cb[2];
        b1d7 = cb[3];
    }
}

void K3D_material_WiiRefraction::EndLevel() {
    fn_80231C6C(lbl_8054D218, 0, 0);
}

extern "C" void fn_80234990() {
}

void K3D_material_SimpleSprite::ComputeUserUVMatrix() {
    float m[12];
    switch (f1a0) {
    case 0:
        m[0] = lbl_8054F078;
        m[1] = lbl_8054F060;
        m[3] = lbl_8054F060;
        m[4] = lbl_8054F060;
        m[5] = lbl_8054F078;
        m[7] = lbl_8054F060;
        break;
    case 1:
        m[0] = lbl_8054F060;
        m[1] = lbl_8054F080;
        m[3] = lbl_8054F078;
        m[4] = lbl_8054F078;
        m[5] = lbl_8054F060;
        m[7] = lbl_8054F060;
        break;
    case 2:
        m[0] = lbl_8054F060;
        m[1] = lbl_8054F078;
        m[3] = lbl_8054F060;
        m[4] = lbl_8054F080;
        m[5] = lbl_8054F060;
        m[7] = lbl_8054F078;
        break;
    case 3:
        m[0] = lbl_8054F080;
        m[1] = lbl_8054F060;
        m[3] = lbl_8054F078;
        m[4] = lbl_8054F060;
        m[5] = lbl_8054F080;
        m[7] = lbl_8054F078;
        break;
    case 4:
        m[0] = lbl_8054F078;
        m[1] = lbl_8054F060;
        m[3] = lbl_8054F060;
        m[4] = lbl_8054F060;
        m[5] = lbl_8054F080;
        m[7] = lbl_8054F078;
        break;
    case 5:
        m[0] = lbl_8054F080;
        m[1] = lbl_8054F060;
        m[3] = lbl_8054F078;
        m[4] = lbl_8054F060;
        m[5] = lbl_8054F078;
        m[7] = lbl_8054F060;
        break;
    }
    m[2] = lbl_8054F060;
    m[6] = lbl_8054F060;
    m[8] = lbl_8054F060;
    m[9] = lbl_8054F060;
    m[10] = lbl_8054F078;
    m[11] = lbl_8054F060;
    GXLoadTexMtxImm(m, 0x1E, 1, lbl_8054F060);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
}

struct DescFlags_ {                           // K3D_material_template_WiiBasicLevelDesc_::f04 as bitfields (MSB first)
    unsigned long b0 : 1;                     // 0x80000000
    unsigned long b1 : 1;                     // 0x40000000
    unsigned long b2 : 1;                     // 0x20000000
    unsigned long b3 : 1;                     // 0x10000000
    unsigned long p4 : 4;
    unsigned long b8 : 1;                     // 0x00800000
    unsigned long p9 : 1;
    unsigned long b10 : 1;                    // 0x00200000
    unsigned long p11 : 3;
    unsigned long m14 : 2;                    // 0x00030000
    unsigned long p16 : 2;
    unsigned long m18 : 2;                    // 0x00003000
    unsigned long p20 : 12;
};
struct SpriteTexSource_ {                     // object behind K3D_texture+0x30 (Bink movie source when named lbl_8042C1C0)
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual const char* GetClassName();      // vtable +0x14
};
inline __attribute__((always_inline)) unsigned char SpriteClampU8(float f) {
    return (f < 0.0f) ? (unsigned char)0 : ((f > 1.0f) ? (unsigned char)0xFF : (unsigned char)(long)(255.0f * f));
}

void K3D_material_SimpleSprite::StartLevel() {
    float col[4];
    K3D_material_template_WiiBasicLevelDesc_ d;
    unsigned char v31;
    unsigned char v30;
    unsigned char v29;
    unsigned char v28;
    WGL_material_MultiLevelNfo* N = (WGL_material_MultiLevelNfo*)((char*)lbl_8054E178 + 0x1B000);
    f1a4 = 0;
    if (f16c != 0 && f16c->bTestTextureFlags(8) != 0) {
        if (STD_strcmp((**(SpriteTexSource_***)((char*)f16c + 0x30))->GetClassName(), lbl_8042C1C0) == 0) {
            f1a4 = 1;
            SetRenderStatesForBinkTexture((char*)(*(void**)(*(void**)((char*)f16c + 0x30))) + 0x64);
            return;
        }
    }
    fn_80226EE0(&d);
    ROOT_U32(0x418) = ROOT_U32(0x418) & 0xFFFFFF7F;
    ROOT_U32(0x4D8) = 1;
    ROOT_U32(0x1B2C0) = 0;
    col[0] = f17c * f18c;
    col[1] = f180 * f18c;
    col[2] = f184 * f18c;
    col[3] = f188 * f18c;
    d.f48 = f16c;
    ((unsigned char*)&d)[0] = SpriteClampU8(col[0]);
    ((unsigned char*)&d)[1] = SpriteClampU8(col[1]);
    ((unsigned char*)&d)[2] = SpriteClampU8(col[2]);
    d.b03 = SpriteClampU8(col[3]);
    DescFlags_* fl = (DescFlags_*)&d.f04;
    if (f16c != 0 && f16c->bTestTextureFlags(0x2000) != 0) {
        fl->m14 = 2;
        fl->m18 = 1;
        d.f4c = f16c;
        fl->b8 = 1;
        fl->b10 = 1;
    } else {
        d.f4c = (K3D_texture*)f170;
        fl->b8 = f178;
        fl->b10 = fl->b8;
    }
    fl->b2 = 0;
    fl->b3 = 0;
    fn_8023522C((char*)&d + 8, arr130, 0x3C);
    d.b44 = (unsigned char)f190;
    d.b45 = 0;
    d.b46 = 0;
    fl->b0 = 1;
    fl->b1 = f174;
    if (fl->b1 != 0 && d.f48 != 0) {
        v31 = d.f48->b11;
        v30 = d.f48->b12;
        d.f48->b11 = b194;
        d.f48->b12 = b195;
        if (d.f48->b_IsBound() != 0) {
            ((K3D_S*)lbl_8054E178)->SetSamplerBindAddressing(d.f48->f04, d.f48->b11, d.f48->b12);
        }
    }
    if (fl->b10 != 0 && d.f4c != 0) {
        v29 = d.f4c->b11;
        v28 = d.f4c->b12;
        d.f4c->b11 = b194;
        d.f4c->b12 = b195;
        if (d.f4c->b_IsBound() != 0) {
            ((K3D_S*)lbl_8054E178)->SetSamplerBindAddressing(d.f4c->f04, d.f4c->b11, d.f4c->b12);
        }
    }
    WGL_material_MultiLevelNfoInit(*N, &d);
    WGL_material_StartLevelRenderStates((const K3D_material_template*)this, *N);
    WGL_material_StartLevelRenderStates(d, *N);
    WGL_material_StartLevelChanels(*N);
    WGL_material_StartLevelSetTextures(d, *N);
    WGL_material_StartLevelTEVDiffuseLighting(d, *N);
    fn_8023101C(&d, N, &d, 1);
    WGL_material_StartLevelDepthDark(*N);
    WGL_material_StartLevelEndDesc(*N);
    if (fl->b1 != 0 && d.f48 != 0) {
        d.f48->b11 = v31;
        d.f48->b12 = v30;
        if (d.f48->b_IsBound() != 0) {
            ((K3D_S*)lbl_8054E178)->SetSamplerBindAddressing(d.f48->f04, d.f48->b11, d.f48->b12);
        }
    }
    if (fl->b10 != 0 && d.f4c != 0) {
        d.f4c->b11 = v29;
        d.f4c->b12 = v28;
        if (d.f4c->b_IsBound() != 0) {
            ((K3D_S*)lbl_8054E178)->SetSamplerBindAddressing(d.f4c->f04, d.f4c->b11, d.f4c->b12);
        }
    }
    if (f19c != 0) {
        ComputeUserUVMatrix();
    }
    if (f38 != 0) {
        ROOT_U32(0x424) = ROOT_U32(0x424) | 4;
        WGL_SetNumTexGens(2);
        WGL_SetNumChans(2);
        fn_80234B1C(1, 1, 5, 0x1E, 0, 0x7D);
        _GXColor c4;
        *(unsigned long*)&c4 = 0;
        WGL_SetChanAmbColor((enum _GXChannelID)4, c4);
        _GXColor c5;
        *(unsigned long*)&c5 = 0;
        WGL_SetChanAmbColor((enum _GXChannelID)5, c5);
        fn_8023526C(4, 0, 0, 1, 0, 0, 2);
        fn_8023526C(5, 0, 0, 1, 0, 0, 2);
        fn_8021814C(3);
        fn_80235274(0, 0, 0, 5);
        fn_80235274(1, 1, 0, 5);
        fn_80235274(2, 0xFF, 0xFF, 4);
        fn_80235278(0, 8, 0xF, 0xF, 0xF);
        fn_80235280(0, 0, 0, 0, 1, 0);
        fn_8023527C(0, 7, 7, 7, 7);
        fn_80235288(0, 0, 0, 0, 1, 0);
        fn_80235278(1, 0, 8, 0xB, 0xF);
        fn_80235280(1, 0, 0, 0, 1, 0);
        fn_8023527C(1, 7, 7, 7, 7);
        fn_80235288(1, 0, 0, 0, 1, 0);
        fn_80235278(2, 0xF, 0, 0xA, 0xF);
        fn_80235280(2, 0, 0, 0, 1, 0);
        fn_8023527C(2, 7, 7, 7, 5);
        fn_80235288(2, 0, 0, 0, 1, 0);
    }
}

// Defined after its caller (StartLevel above calls it with bl, so it must not be inlined into it).
extern "C" void fn_80234B1C(long a, long b, long c, long d, unsigned char e, long f) {
    GXSetTexCoordGen2(a, b, c, d, e, f);
}
