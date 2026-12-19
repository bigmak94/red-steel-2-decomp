// K3D texture flags/bound test, GX/WGL TEV and channel setters, simple-sprite and Wii simple-texture level ends,
// and the simple-sprite kind destructor at 0x80235220-0x8023534C, 0x80236D3C-0x80237394 (part of the renderer TU).
// K3D_texture: +0x00 flags word, +0x04 data pointer.
// K3D_S render-state block lbl_8054E1C8: +0xA9 texgen count byte.
#include "LyN/lyn.h"

class K3D_texture {
public:
    unsigned long bTestTextureFlags(unsigned long f) const;
    bool b_IsBound() const;
    unsigned long flags;     // +0x00
    void* data;              // +0x04
};

extern void* lbl_8054E1C8;
extern void* lbl_8054E178;
extern char lbl_804A807C[0x480];

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void fn_8033E060(long a, unsigned char b, long c, long d, long e, long f, long g);
extern "C" void fn_8033FCC0(long a, long b, long c, long d);
extern "C" void fn_8033F820(long a, long b, long c, long d, long e);
extern "C" void fn_8033F860(long a, long b, long c, long d, long e);
extern "C" void fn_8033F8A0(long a, long b, long c, long d, unsigned char e, long f);
extern "C" void fn_8033F900(long a, long b, long c, long d, unsigned char e, long f);
extern "C" void fn_8033C280(unsigned char n);
extern "C" void GXSetTevDirect(long stage);
extern "C" void WGL_SetNumIndStages__FUc(unsigned char n);
extern "C" void fn_800403C4(void* heap, void* p);

struct K3D_material_SimpleSprite {
    char p0[0x1a4];
    long f1A4;               // +0x1A4 indirect-stage count
    void EndLevel();
};

struct K3D_material_WiiMultiTex {
    void EndLevel();
};

struct K3D_material_WiiSimpleTex : K3D_material_WiiMultiTex {
    char p0[0x2c];
    long f2C;                // +0x2C indirect-stage count
    void EndLevel();
};

struct K3D_template_kind {
    ~K3D_template_kind();
};

struct K3D_SimpleSprite_kind : K3D_template_kind {
    ~K3D_SimpleSprite_kind();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

K3D_SimpleSprite_kind::~K3D_SimpleSprite_kind() {}

unsigned long K3D_texture::bTestTextureFlags(unsigned long f) const {
    return flags & f;
}

extern "C" void* fn_8023522C(void* dst, const void* src, unsigned long n) {
    return memcpy(dst, src, n);
}

bool K3D_texture::b_IsBound() const {
    return data != 0;
}

enum _GXChannelID { GX_CHANNEL_DUMMY_ };
struct _GXColor { unsigned char r, g, b, a; };
extern "C" void fn_8033DE70(long chan, _GXColor color);    // GXSetChanAmbColor (GXColor by value)
extern "C" void fn_8033DF50(long chan, _GXColor color);    // GXSetChanMatColor

void WGL_SetChanAmbColor(_GXChannelID chan, _GXColor color) {
    fn_8033DE70(chan, color);
}

extern "C" void fn_8023526C(long a, unsigned long b, long c, long d, long e, long f, long g) {
    fn_8033E060(a, b, c, d, e, f, g);
}

extern "C" void fn_80235274(long a, long b, long c, long d) {
    fn_8033FCC0(a, b, c, d);
}

extern "C" void fn_80235278(long a, long b, long c, long d, long e) {
    fn_8033F820(a, b, c, d, e);
}

extern "C" void fn_8023527C(long a, long b, long c, long d, long e) {
    fn_8033F860(a, b, c, d, e);
}

extern "C" void fn_80235280(long a, long b, long c, long d, unsigned long e, long f) {
    fn_8033F8A0(a, b, c, d, e, f);
}

extern "C" void fn_80235288(long a, long b, long c, long d, unsigned long e, long f) {
    fn_8033F900(a, b, c, d, e, f);
}

void WGL_SetNumTexGens(unsigned char n) {
    *((unsigned char*)lbl_8054E1C8 + 0xA9) = n;
    fn_8033C280(n);
}

void K3D_material_SimpleSprite::EndLevel() {
    if (f1A4 != 0) {
        WGL_SetNumIndStages__FUc(0);
        GXSetTevDirect(0);
        GXSetTevDirect(1);
        GXSetTevDirect(2);
        GXSetTevDirect(3);
    }
}

enum _GXTevKColorSel { GX_TEV_KCSEL_DUMMY_ };
enum _GXTevKAlphaSel { GX_TEV_KASEL_DUMMY_ };
enum _GXTevColorChan { GX_TEV_CHAN_DUMMY_ };
enum _GXTevColorArg { GX_TEV_CA_DUMMY_ };
enum _GXTevAlphaArg { GX_TEV_AA_DUMMY_ };
enum K3D_RS_AlphaBlend { K3D_RS_AB_DUMMY_ };
extern unsigned char lbl_8054D1E8[8];
extern unsigned long lbl_8054E080;
extern unsigned char lbl_8054E100[8];

struct WGL_material_MultiLevelNfo {
    void KColorSet(_GXTevKColorSel& sel, _GXTevKAlphaSel& asel, unsigned long arg, bool flag);
    void KColorSetC(_GXTevKColorSel& sel, unsigned long arg);
    unsigned long GetSwapModeTable(_GXTevColorChan chan, unsigned long arg);
    char p0[0x5c];
    unsigned char rec[4][4];
    unsigned short flags;    // +0x6C
};

class K3D_material_template;
class K3D_material_template_WiiBasicLevelDesc_;
class K3D_S {
public:
    void SetSampler(K3D_texture* tex, unsigned long unit);
    void RSBlend(K3D_RS_AlphaBlend mode);
    void RSDepthApplyAlways();
};
class K3D {
public:
    void CameraLinearDepthBias(float f);
};
class K3D_NamedObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual const char* GetName();
};

void WGL_material_StartLevelRenderStates(const K3D_material_template* t, WGL_material_MultiLevelNfo& m);
void WGL_material_StartLevelRenderStates(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& m);
void WGL_VTXColorTEVSetting(WGL_material_MultiLevelNfo& m, _GXChannelID& ch, _GXTevColorArg& ca, _GXTevAlphaArg& aa);
void WGL_InstanceVTXColorTEVSetting(WGL_material_MultiLevelNfo& m, _GXChannelID& ch, _GXTevColorArg& ca, _GXTevAlphaArg& aa);

extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void fn_8033FE20(unsigned char n);   // GXSetNumTevStages
extern "C" void fn_80231C6C(long stage, long a, unsigned long b);
extern "C" unsigned long fn_802A61DC(float f);
extern "C" void WGL_SetNumChans__FUc(unsigned char n);
extern "C" long STD_strcmp__FPCcPCc(const char* a, const char* b);
extern "C" unsigned long u32_Log2__FUl(unsigned long v);
extern "C" void SetRenderStatesForBinkTexture(void* p);
extern "C" unsigned long WGL_StartLevel_SetUV__FPC24K3D_material_tt_UVParams13_GXTexCoordIDff(const void* uv, long id, float a, float b);
extern "C" long WGL_StartLevel_SetUVLightMap__F13_GXTexCoordID(long id);
extern "C" void WGL_DepthDark__F13_GXTexCoordIDff(long id, float a, float b);
extern "C" unsigned long ABGR_u32_Mul__FUlf(unsigned long c, float f);
extern "C" void GXSetTevKColorSel(long stage, long sel);
extern "C" void GXSetTevKAlphaSel(long stage, long sel);
extern "C" void GXSetTevOp(long stage, long op);
extern "C" void GXSetTevColor(long id, _GXColor color);
extern "C" void GXSetTevKColor(long id, _GXColor color);
extern "C" void GXSetTevIndirect(long stage, long ind, long fmt, long bias, long mtx, long wraps, long wrapt, unsigned char addprev, long utclod, long alpha);
extern "C" void GXSetIndTexOrder(long ind, long coord, long map);
extern "C" void GXSetIndTexCoordScale(long ind, long su, long sv);
extern "C" void GXSetIndTexMtx(long id, void* m, long exp);
extern "C" void GXSetTexCoordScaleManually(long coord, long enable, long s, long t);
extern "C" void GXLoadTexObj(void* obj, long map);

// Level-descriptor flags word (+0x04), MSB first.
struct WGL_DescBits {
    unsigned b31 : 1;
    unsigned tex0 : 1;     // texture 0 (+0x48) enabled
    unsigned b29 : 1;
    unsigned b28 : 1;
    unsigned b27 : 1;
    unsigned b26 : 1;
    unsigned b25 : 1;
    unsigned b24 : 1;
    unsigned b23 : 1;
    unsigned b22 : 1;
    unsigned b21 : 1;      // texture 1 (+0x4C) enabled
    unsigned b20 : 1;
    unsigned b19 : 1;
    unsigned b18 : 1;      // skip the texture stages
    unsigned swap1 : 2;    // swap mode of texture 1
    unsigned b15 : 1;
    unsigned b14 : 1;
    unsigned swap0 : 2;    // swap mode of texture 0
    unsigned rest : 12;
};

// fn_8023534C (0x8023534C-0x80236D38): K3D_material_WiiSimpleTex::StartLevelBasic, name inferred (R4).
// r3 = self. State block = WGL_material_MultiLevelNfo at K3D_S+0x1B000 (asm r31); self+0x20 = desc (asm r16).
// Counters kept in the state block: +0x00 stage, +0x04 / +0x08 / +0x0C tex, sampler, indirect counts.
// Other state-block words: +0x10 flags (copied to K3D_S+0x424), +0x28 material colour, +0x2C/+0x30/+0x34
// vertex-colour channel / colour arg / alpha arg, +0x5C..+0x68 konst colours (+0x6C use mask), +0x70[4] and
// +0x80[4] indirect texcoords / manual-scale flags, +0xAC blend mode, +0xB0 extra channel count.
// NONMATCHING: 99.5% logic verified block by block (same size); left: the desc pointer is kept in r29 instead
// of r16 in two ranges (shifts the indirect-stage registers), the order of the GXColor stack slots, and the
// constant 1 is not kept in r29 for the light attenuation argument.
extern "C" void fn_8023534C(char* self) {
#define SW(o) (*(unsigned long*)(sb + (o)))
#define DW(o) (*(unsigned long*)(d + (o)))
#define KW(o) (*(unsigned long*)((char*)lbl_8054E178 + (o)))
#define FL16(o) (*(unsigned short*)(sb + (o)))
#define DESC (*(char**)(self + 0x20))
#define DB (*(WGL_DescBits*)(d + 4))
    char* sb;
    unsigned long ind, map, coord, i, kcol, st, bAlpha, bRGB, bTex0, bA, bR, b1A, b1C;
    unsigned long vtx, attn, tex0, n, sm, ch, idx, sS, sT, q, col, a, coordD, mapD;
    long both, hasTex, cb;
    unsigned char blend;
    char* ent;
    char* tp;
    char* p430;
    unsigned char* k1c8;
    unsigned char nst;
    float f;
    float s[2];
    _GXChannelID chan;
    _GXTevColorArg carg;
    _GXTevAlphaArg aarg;
    char* d;
    sb = (char*)lbl_8054E178 + 0x1B000;
    WGL_material_MultiLevelNfo& mat = *(WGL_material_MultiLevelNfo*)sb;
    d = DESC;

    memset(sb, 0, 0xC0);
    SW(0x2C) = 4;
    SW(0x30) = 10;
    SW(0x34) = 5;
    if (d != 0) {
        SW(0x14) = (DW(4) >> 29) & 1;
        SW(0x18) = (DW(4) >> 28) & 1;
    }
    SW(0x48) = 2;
    *(unsigned long*)(self + 0x2C) = 0;

    if ((*(unsigned long*)(DESC + 4) & 0x40200000u) != 0 && *(char**)(DESC + 0x48) != 0 &&
        (**(unsigned long**)(DESC + 0x48) & 0x8u) != 0 &&
        STD_strcmp__FPCcPCc(((K3D_NamedObj*)**(char***)(*(char**)(DESC + 0x48) + 0x30))->GetName(), "Bink Player") == 0) {
        WGL_material_StartLevelRenderStates((const K3D_material_template*)self, mat);
        WGL_material_StartLevelRenderStates(*(const K3D_material_template_WiiBasicLevelDesc_*)DESC, mat);
        *(unsigned long*)(self + 0x2C) = 1;
        SetRenderStatesForBinkTexture(**(char***)(*(char**)(DESC + 0x48) + 0x30) + 0x64);
        return;
    }

    SW(0x1C) = ((*(unsigned long*)(self + 0x28) >> 27) & 1) != 0;
    ((K3D*)lbl_8054E178)->CameraLinearDepthBias(*(float*)(self + 0x24));
    WGL_material_StartLevelRenderStates((const K3D_material_template*)self, mat);
    WGL_material_StartLevelRenderStates(*(const K3D_material_template_WiiBasicLevelDesc_*)DESC, mat);
    both = 0;
    if (SW(0x14) != 0 && SW(0x18) != 0) both = 1;
    if (!both) {
        SW(0xB0) = 0;
        switch ((long)KW(0x4D8)) {
        case 5:
            SW(0xB0)++;
        case 3:
            SW(0xB0)++;
        case 2:
            SW(0xB0)++;
        case 1:
            if ((KW(0x424) & 0x8) != 0) SW(0x10) |= 0x8;
            if ((KW(0x424) & 0x10) != 0) SW(0x10) |= 0x10;
            break;
        }
    }

    p430 = *(char**)((char*)lbl_8054E178 + 0x430);
    if (p430 != 0 && *(unsigned long*)(p430 + 0xF4) != 0 && (KW(0x418) & 0x200) != 0 && (KW(0x424) & 0x4) != 0) {
        SW(0x20) = 1;
    } else {
        SW(0x20) = 0;
    }

    if (SW(0x14) == 0 && (KW(0x1B2C0) != 0 || KW(0x1B2C4) != 0)) {
        KW(0x1B2C8) = 1;
        {
            _GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
            fn_8033DF50(4, white);
        }
        SW(0x24) = (SW(0x10) & 0x18) != 0;
        {
            _GXColor amb = {0, 0, 0, 0};
            amb.r = sb[0x28];
            amb.g = sb[0x29];
            amb.b = sb[0x2A];
            fn_8033DE70(4, amb);
        }
        vtx = (SW(0x10) & 0x18) != 0;
        fn_8033E060(2, 0, 0, vtx, 0, 0, 2);
        attn = 2;
        if (lbl_8054E100[0] != 0) attn = 1;
        fn_8033E060(0, 1, vtx, 0, KW(0x1B2C0), SW(0x48), attn);
        if (KW(0x1B2C4) != 0) {
            WGL_SetNumChans__FUc(2);
            {
                _GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                fn_8033DF50(5, white);
            }
            {
                _GXColor black = {0, 0, 0, 0};
                fn_8033DE70(5, black);
            }
            fn_8033E060(3, 0, 0, 0, 0, 2, 1);
            fn_8033E060(1, 1, 0, 0, KW(0x1B2C4), 2, 1);
        } else {
            WGL_SetNumChans__FUc(1);
        }
        SW(0x10) |= 0x20;
    } else {
        KW(0x1B2C8) = 0;
        SW(0x24) = 1;
        n = 1;
        if (SW(0xB0) - 1 <= 1) goto chan12;
        if ((long)SW(0xB0) == 3) {
            fn_8033E060(5, 0, 0, 1, 0, 0, 2);
            n = 2;
        chan12:
            fn_8033E060(4, 0, 0, 1, 0, 0, 2);
            WGL_SetNumChans__FUc((unsigned char)n);
        } else if ((SW(0x10) & 0x18) != 0) {
            fn_8033E060(4, 0, 0, 1, 0, 0, 2);
            WGL_SetNumChans__FUc(1);
        } else {
            SW(0x24) = 0;
            fn_8033DF50(4, *(_GXColor*)(sb + 0x28));
            fn_8033E060(4, 0, 0, 0, 0, 0, 2);
            WGL_SetNumChans__FUc(1);
        }
    }

    d = DESC;
    if ((DW(4) & 0x40200000u) != 0 || SW(0x20) != 0) {
        tex0 = DB.tex0;
        if (tex0 != 0 || DB.b18 != 0) {
            if (tex0 != 0) {
                ((K3D_S*)lbl_8054E178)->SetSampler(*(K3D_texture**)(d + 0x48), 0);
                SW(8)++;
            }
            SW(0x10) |= WGL_StartLevel_SetUV__FPC24K3D_material_tt_UVParams13_GXTexCoordIDff(d + 8, 0, 0.0f, 0.0f);
            SW(0x38) = 0;
            SW(0x70) = 0;
            SW(4)++;
        }
        if (DB.b18 == 0 && DB.b21 != 0) {
            ((K3D_S*)lbl_8054E178)->SetSampler(*(K3D_texture**)(d + 0x4C), SW(8));
            SW(0x3C) = SW(8);
            SW(8)++;
            if (tex0 == 0 ||
                (*(char**)(d + 0x48) != 0 &&
                 (*(unsigned short*)(*(char**)(d + 0x48) + 8) != *(unsigned short*)(*(char**)(d + 0x4C) + 8) ||
                  *(unsigned short*)(*(char**)(d + 0x48) + 0xA) != *(unsigned short*)(*(char**)(d + 0x4C) + 0xA)))) {
                SW(0x38) = SW(4);
                SW(0x10) |= WGL_StartLevel_SetUV__FPC24K3D_material_tt_UVParams13_GXTexCoordIDff(d + 8, SW(0x38), 0.0f, 0.0f);
                SW(4)++;
            }
        }
        if (SW(0x20) != 0) {
            if (WGL_StartLevel_SetUVLightMap__F13_GXTexCoordID(SW(4)) != 0) SW(4)++;
            ((K3D_S*)lbl_8054E178)->SetSampler(*(K3D_texture**)(*(char**)((char*)lbl_8054E178 + 0x430) + 0xF4), SW(8));
            SW(0x40) = SW(4) - 1;
            SW(0x44) = SW(8);
            SW(8)++;
        }
    }

    d = DESC;
    SW(0) = 0;
    SW(0xAC) = (unsigned char)d[0x44];
    if (KW(0x1B2C8) == 0) {
        WGL_VTXColorTEVSetting(mat, *(_GXChannelID*)(sb + 0x2C), *(_GXTevColorArg*)(sb + 0x30), *(_GXTevAlphaArg*)(sb + 0x34));
    }

    d = DESC;
    st = SW(0);
    bR = DW(4) & 0x20000000u;
    bRGB = (DW(0) & 0xFFFFFF00u) != 0xFFFFFF00u;
    bAlpha = (unsigned char)d[3] != 0xFF;
    bA = DW(4) & 0x10000000u;
    bTex0 = (DW(4) >> 30) & 1;
    chan = *(_GXChannelID*)(sb + 0x2C);
    carg = *(_GXTevColorArg*)(sb + 0x30);
    aarg = *(_GXTevAlphaArg*)(sb + 0x34);
    kcol = SW(0x28);
    b1A = (unsigned char)d[0x44] == 0x1A;
    b1C = (unsigned char)d[0x44] == 0x1C;
    SW(0x90) = 1;
    for (i = 1; i < 4; i++) {
        ((unsigned long*)(sb + 0x90))[i] = 4;
    }
    SW(0x4C) = 0;
    if (lbl_8054E080 != 0) {
        for (i = 0; i < 16; i++) {
            fn_80231C6C((long)i, 0, 0);
        }
        lbl_8054E080 = 0;
    }

    if (SW(0x24) != 0 && (kcol & 0xFFFFFF00u) != 0) {
        SW(0x68) = kcol;
        FL16(0x6C) |= 0xF000;
        GXSetTevKColorSel(st, 0xF);
        fn_8033FCC0(st, 0xFF, 0xFF, chan);
        fn_8033F820(st, 0xF, 0xC, 0xE, carg);
        fn_8033F860(st, 7, 7, 7, aarg);
        fn_8033F8A0(st, 0, 0, 0, 1, 1);
        fn_8033F900(st, 0, 0, 0, 1, 1);
        SW(0)++;
        st = SW(0);
        if (KW(0x1B2C8) != 0 && KW(0x1B2C4) != 0) {
            fn_8033FCC0(st, 0xFF, 0xFF, 5);
            fn_8033F820(st, 0xF, 0xC, 0xA, 2);
            fn_8033F860(st, 7, 7, 7, 1);
            fn_8033F8A0(st, 1, 0, 0, 1, 1);
            fn_8033F900(st, 0, 0, 0, 1, 1);
            SW(0)++;
            st = SW(0);
        }
        chan = (_GXChannelID)0xFF;
        carg = (_GXTevColorArg)2;
        aarg = (_GXTevAlphaArg)1;
    } else if (KW(0x1B2C8) != 0 && KW(0x1B2C4) != 0) {
        if (chan == 4) {
            fn_8033FCC0(st, 0xFF, 0xFF, chan);
            fn_8033F820(st, 0xF, 0xF, 0xF, carg);
            fn_8033F860(st, 7, 7, 7, aarg);
            fn_8033F8A0(st, 0, 0, 0, 1, 1);
            fn_8033F900(st, 0, 0, 0, 1, 1);
            SW(0)++;
            st = SW(0);
            carg = (_GXTevColorArg)2;
            aarg = (_GXTevAlphaArg)1;
        }
        fn_8033FCC0(st, 0xFF, 0xFF, 5);
        fn_8033F820(st, 0xF, 0xC, 0xA, carg);
        fn_8033F860(st, 7, 7, 7, aarg);
        fn_8033F8A0(st, 1, 0, 0, 1, 1);
        fn_8033F900(st, 0, 0, 0, 1, 1);
        SW(0)++;
        st = SW(0);
        chan = (_GXChannelID)0xFF;
        carg = (_GXTevColorArg)2;
        aarg = (_GXTevAlphaArg)1;
    }
    if (*(unsigned long*)(*(char**)((char*)lbl_8054E178 + 0x8E4) + 0x18) != 0) {
        WGL_InstanceVTXColorTEVSetting(mat, chan, carg, aarg);
        st = SW(0);
    }

    SW(0x64) = DW(0);
    FL16(0x6C) |= 0xF00;
    GXSetTevKAlphaSel(st, 0x1E);
    GXSetTevKColorSel(st, 0xE);
    SW(0x2C) = chan;
    SW(0x30) = carg;
    SW(0x34) = aarg;
    if (bR != 0) carg = (_GXTevColorArg)0xE;
    if (bA != 0) aarg = (_GXTevAlphaArg)6;
    if (SW(0x20) != 0) {
        fn_8033F820(st, 0xF, 8, 0xC, carg);
        fn_8033F860(st, 7, 7, 7, aarg);
        fn_8033FCC0(st, SW(0x40), SW(0x44), chan);
        fn_8033F8A0(st, 0, 0, 0, 1, 1);
        fn_8033F900(st, 0, 0, 0, 1, 1);
        chan = (_GXChannelID)0xFF;
        carg = (_GXTevColorArg)2;
        aarg = (_GXTevAlphaArg)1;
        SW(0x10) |= 6;
        SW(0)++;
        st = SW(0);
        bRGB = bRGB != 0 && bR == 0;
        bAlpha = bAlpha != 0 && bA == 0;
        SW(0x2C) = chan;
        SW(0x30) = carg;
        SW(0x34) = aarg;
    }

    if (DB.b18 == 0) {
        if (DB.b23 != 0) {
            fn_8033FCC0(st, SW(0x38), SW(0x3C), chan);
            fn_8033F820(st, 0xF, carg, 0xC, 0xF);
            if (DB.b26 != 0) {
                fn_8033F860(st, aarg, 7, 4, 7);
            } else {
                fn_8033F860(st, 7, aarg, 4, 7);
            }
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            sm = DB.swap1;
            if ((unsigned char)(*(char**)(d + 0x4C))[0x10] == 0x1B) sm = 2;
            SW(0x4C) = sm;
            if (DW(0x4C) != 0 && sm != 0) {
                switch ((long)sm) {
                case 3:
                    ch = 0;
                    break;
                case 2:
                    ch = 1;
                    break;
                default:
                    ch = 2;
                    break;
                }
                fn_80231C6C(st, 0, mat.GetSwapModeTable((_GXTevColorChan)ch, 1));
                lbl_8054E080 = (lbl_8054E080 < st + 1) ? st + 1 : lbl_8054E080;
            }
            bRGB = bRGB != 0 && bR == 0;
            bAlpha = bAlpha != 0 && bA == 0;
            SW(0)++;
            st = SW(0);
            chan = (_GXChannelID)0xFF;
            carg = (_GXTevColorArg)0;
            aarg = (_GXTevAlphaArg)0;
        }

        if (bTex0 != 0) {
            sm = DB.swap0;
            if (sm != 0) {
                switch ((long)sm) {
                case 3:
                    ch = 0;
                    break;
                case 2:
                    ch = 1;
                    break;
                default:
                    ch = 2;
                    break;
                }
                fn_80231C6C(st, 0, mat.GetSwapModeTable((_GXTevColorChan)ch, 0));
                lbl_8054E080 = (lbl_8054E080 < st + 1) ? st + 1 : lbl_8054E080;
            }

            if (DW(0x30) != 0) {
                tp = 0;
                s[0] = *(float*)(d + 0x3C) * ((float)*(unsigned short*)(*(char**)(d + 0x48) + 8) / 512.0f);
                s[1] = *(float*)(d + 0x40) * ((float)*(unsigned short*)(*(char**)(d + 0x48) + 0xA) / 512.0f);
                {
                    float mtx[2][3] = {{0.0f, 0.0f, s[0]}, {0.0f, s[1], 0.0f}};
                    map = SW(8);
                    ((K3D_S*)lbl_8054E178)->SetSampler(*(K3D_texture**)(d + 0x30), map);
                    SW(8)++;
                    idx = DW(0x34);
                    ind = SW(0xC);
                    ent = d + idx * 0x50;
                    coord = ((unsigned long*)(sb + 0x70))[idx];
                    if (((*(unsigned long*)(ent + 4) >> 18) & 1) == 0) {
                        tp = *(char**)(ent + 0x48);
                        if (tp == 0) tp = *(char**)(ent + 0x4C);
                    }
                    if (tp == 0) {
                        sS = 0;
                        sT = 0;
                        GXSetTexCoordScaleManually(coord, 1, *(unsigned short*)(*(char**)(d + 0x30) + 8),
                                                   *(unsigned short*)(*(char**)(d + 0x30) + 0xA));
                        ((unsigned long*)(sb + 0x80))[DW(0x34)] = 1;
                    } else {
                        q = (long)*(unsigned short*)(tp + 8) / (long)*(unsigned short*)(*(char**)(d + 0x30) + 8);
                        sT = (long)*(unsigned short*)(tp + 0xA) / (long)*(unsigned short*)(*(char**)(d + 0x30) + 0xA);
                        sS = (q > 1) ? u32_Log2__FUl(q) : 0;
                        sT = (sT > 1) ? u32_Log2__FUl(sT) : 0;
                    }
                    GXSetIndTexOrder(ind, coord, map);
                    GXSetIndTexCoordScale(ind, sS, sT);
                    GXSetIndTexMtx(1, mtx, 1);
                    GXSetTevIndirect(SW(0), ind, 0, 7, 1, 0, 0, DW(0x38) != 0, 0, 0);
                    SW(0xC)++;
                }
            }

            tp = *(char**)(d + 0x48);
            hasTex = 0;
            if (tp != 0 && (unsigned char)tp[0x10] != 0x11) hasTex = 1;
            cb = 0xC;
            if (hasTex != 0) cb = 8;
            fn_8033FCC0(st, 0, 0, chan);
            if (DB.b25 != 0) {
                fn_8033F820(st, carg, 0xF, cb, 0xF);
            } else {
                fn_8033F820(st, 0xF, carg, cb, 0xF);
            }
            if (DB.b24 != 0) {
                fn_8033F860(st, 7, 7, 7, SW(0x34));
            } else if (DB.b23 != 0) {
                fn_8033F860(st, 7, 7, 7, aarg);
            } else if (DB.b27 != 0) {
                fn_8033F860(st, aarg, 7, 4, 7);
            } else {
                fn_8033F860(st, 7, aarg, 4, 7);
            }
            fn_8033F8A0(st, 0, 0, b1A, 1, 0);
            fn_8033F900(st, 0, 0, b1C, 1, 0);
            bRGB = bRGB != 0 && bR == 0;
            bAlpha = bAlpha != 0 && bA == 0;
            SW(0)++;
            st = SW(0);
            chan = (_GXChannelID)0xFF;
            carg = (_GXTevColorArg)0;
            aarg = (_GXTevAlphaArg)0;
        }

        if (bRGB != 0 || bAlpha != 0 || (bTex0 == 0 && DB.b23 == 0)) {
            GXSetTevKAlphaSel(st, 0x1E);
            GXSetTevKColorSel(st, 0xE);
            fn_8033FCC0(st, 0xFF, 0xFF, chan);
            if (bRGB == 0) {
                fn_8033F820(st, 0xF, 0xF, 0xF, carg);
            } else if (bR != 0) {
                fn_8033F820(st, 0xF, 0xF, 0xF, 0xE);
            } else {
                fn_8033F820(st, 0xF, carg, 0xE, 0xF);
            }
            if (bAlpha == 0) {
                fn_8033F860(st, 7, 7, 7, aarg);
            } else if (bA != 0) {
                fn_8033F860(st, 7, 7, 7, 6);
            } else {
                fn_8033F860(st, 7, aarg, 6, 7);
            }
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            SW(0)++;
            st = SW(0);
        }

        if (SW(0x1C) != 0 && DB.b23 != 0) {
            GXSetTevKAlphaSel(st, 0x1E);
            fn_8033FCC0(st, 0xFF, 0xFF, chan);
            fn_8033F820(st, 0xF, 0xF, 0xF, carg);
            fn_8033F860(st, 7, aarg, 6, 7);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
            SW(0)++;
            st = SW(0);
            chan = (_GXChannelID)0xFF;
            carg = (_GXTevColorArg)0;
            aarg = (_GXTevAlphaArg)0;
            if (bA == 0) {
                fn_8033FCC0(SW(0), 0xFF, 0xFF, SW(0x2C));
                fn_8033F820(SW(0), 0xF, 0xF, 0xF, 0);
                fn_8033F860(SW(0), 7, SW(0x34), 0, 7);
                fn_8033F8A0(st, 0, 0, 0, 1, 0);
                fn_8033F900(st, 0, 0, 0, 1, 0);
                SW(0)++;
            }
        }
    }

    if (KW(0xDC) != 0) {
        fn_8033F8A0(SW(0) - 1, 0, 0, 1, 1, 0);
    }
    if (SW(0) == 0) {
        SW(0) = 1;
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }

    if (*(float*)((char*)lbl_8054E178 + 0x98) > *(float*)((char*)lbl_8054E178 + 0x9C)) {
        mapD = SW(8);
        col = KW(0xA0);
        coordD = SW(4);
        GXLoadTexObj(*(void**)((char*)lbl_8054E178 + 0x1ADF8), mapD);
        WGL_DepthDark__F13_GXTexCoordIDff(coordD, *(float*)((char*)lbl_8054E178 + 0x98), *(float*)((char*)lbl_8054E178 + 0x9C));
        SW(0x58) = SW(4);
        if ((long)SW(0xAC) == 2) {
            a = col & 0xFF;
            col &= 0xFFFFFF00u;
            ABGR_u32_Mul__FUlf(col, (float)a * 0.003921569f);
            col |= a;
        }
        GXSetTevColor(3, *(_GXColor*)&col);
        st = SW(0);
        fn_8033FCC0(st, coordD, mapD, 0xFF);
        fn_8033F820(st, 6, 0, 8, 0xF);
        fn_8033F860(st, 7, 7, 7, 0);
        fn_8033F8A0(st, 0, 0, 0, 1, 0);
        fn_8033F900(st, 0, 0, 0, 1, 0);
        SW(0)++;
        SW(4)++;
        SW(8)++;
    }

    d = DESC;
    p430 = *(char**)((char*)lbl_8054E178 + 0x430);
    if (p430 != 0 && *(unsigned long*)(p430 + 0xE0) != 0 && 0.0f != (f = *(float*)(p430 + 0xE4))) {
        st = SW(0);
        fn_8033FCC0(st, 0xFF, 0xFF, 0xFF);
        blend = (unsigned char)d[0x44];
        if (blend == 0x0B || blend == 0x0F) {
            GXSetTevKColorSel(st, (long)fn_802A61DC(7.0f * f));
            fn_8033F820(st, 0xF, 0, 0xC, 0xE);
            fn_8033F860(st, 7, 7, 7, 0);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
        } else if (blend == 5 || blend == 6) {
            GXSetTevKColorSel(st, (long)(7 - fn_802A61DC(7.0f * f)));
            fn_8033F820(st, 0xF, 0, 0xE, 0xF);
            fn_8033F860(st, 7, 7, 7, 0);
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
        } else {
            ((K3D_S*)lbl_8054E178)->RSBlend((K3D_RS_AlphaBlend)1);
            {
                char* k = (char*)lbl_8054E178;
                *(unsigned long*)(k + 0x1AE30) = 0;
                *(unsigned long*)(k + 0x1AE28) = 1;
            }
            ((K3D_S*)lbl_8054E178)->RSDepthApplyAlways();
            GXSetTevKAlphaSel(st, (long)(7 - fn_802A61DC(7.0f * f)));
            fn_8033F820(st, 0xF, 0xF, 0xF, 0);
            if ((unsigned char)d[0x44] == 0 && (unsigned char)d[0x45] == 0) {
                fn_8033F860(st, 7, 7, 7, 6);
            } else {
                fn_8033F860(st, 7, 0, 6, 7);
            }
            fn_8033F8A0(st, 0, 0, 0, 1, 0);
            fn_8033F900(st, 0, 0, 0, 1, 0);
        }
        SW(0)++;
    }

    if (SW(0) == 0) {
        SW(0) = 1;
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    KW(0x424) &= ~(~SW(0x10) & 0x3Eu);
    KW(0x424) &= 0xF0000FFFu;
    KW(0x424) |= SW(0x10) & 0x0FFFF000u;
    k1c8 = (unsigned char*)lbl_8054E1C8;
    nst = (unsigned char)SW(0);
    if (k1c8[0xAA] != nst || *(unsigned long*)k1c8 != 0) {
        k1c8[0xAA] = nst;
        fn_8033FE20(nst);
    }
    WGL_SetNumTexGens((unsigned char)SW(4));
    WGL_SetNumIndStages__FUc((unsigned char)SW(0xC));
    GXSetTevKColor(0, *(_GXColor*)(sb + 0x5C));
    GXSetTevKColor(1, *(_GXColor*)(sb + 0x60));
    GXSetTevKColor(2, *(_GXColor*)(sb + 0x64));
    GXSetTevKColor(3, *(_GXColor*)(sb + 0x68));
#undef SW
#undef DW
#undef KW
#undef FL16
#undef DESC
#undef DB
}

void K3D_material_WiiSimpleTex::EndLevel() {
    K3D_material_WiiMultiTex::EndLevel();
    if (f2C != 0) {
        WGL_SetNumIndStages__FUc(0);
        GXSetTevDirect(0);
        GXSetTevDirect(1);
        GXSetTevDirect(2);
        GXSetTevDirect(3);
    }
}

// KColorSet (0x80236D9C): constant-colour / alpha selection. Argument bytes c0..c3 (MSB first) read back from
// the spilled argument; c0 and c3 select konst-colour and alpha slots, c0..c2 a record of 4 stages at +0x5C
// (the TEV konst-colour table), stage use mask at +0x6C (0xE colour / 0x1 alpha per 4-bit stage nibble).
// NONMATCHING: 99.1% logic verified block by block; one lbz scheduled one slot earlier, and the c[3] byte / shift count swap r5/r6 in the alpha-slot store
void WGL_material_MultiLevelNfo::KColorSet(_GXTevKColorSel& sel, _GXTevKAlphaSel& asel, unsigned long arg, bool flag) {
    unsigned char* c = (unsigned char*)&arg;
    unsigned char r, g, b, a;
    long k;
    long afound = 0;
    long found = 0;
    long aslot = 0;
    long slot = 0;

    if (!flag) {
        if (c[0] == c[2] && c[0] == c[1]) {
            for (long i = 0; i < 8; i++) {
                if (c[0] == lbl_8054D1E8[i]) {
                    sel = (_GXTevKColorSel)i;
                    found = 1;
                    break;
                }
            }
        }
        a = c[3];
        for (long i = 0; i < 8; i++) {
            if (a == lbl_8054D1E8[i]) {
                asel = (_GXTevKAlphaSel)i;
                afound = 1;
                break;
            }
        }
        if (!found) {
            g = c[1];
            b = c[2];
            r = c[0];
            for (k = 0; k < 4; k++) {
                if ((r == rec[k][0] || !(flags & (8 << (k * 4)))) &&
                    (g == rec[k][1] || !(flags & (4 << (k * 4)))) &&
                    (b == rec[k][2] || !(flags & (2 << (k * 4))))) {
                    found = 1;
                    if ((0xE << (k * 4)) != ((0xE << (k * 4)) & flags)) {
                        slot = k + 1;
                    }
                    sel = (_GXTevKColorSel)(k + 0xC);
                    break;
                }
            }
        }
        if (!afound) {
            long used;
            for (long j = 0; j < 4; j++) {
                used = flags & (1 << (j * 4));
                if (!used || a == rec[j][3]) {
                    afound = 1;
                    if (!used) {
                        aslot = j + 1;
                    }
                    asel = (_GXTevKAlphaSel)(j + 0x1C);
                    break;
                }
            }
        }
        if (afound && found && aslot == 0 && slot == 0) {
            return;
        }
    }

    if (!afound && !found) {
        long idx = 3;
        if ((flags & 0xF) == 0) {
            idx = 0;
        } else if ((flags & 0xF0) == 0) {
            idx = 1;
        } else if ((flags & 0xF00) == 0) {
            idx = 2;
        } else if ((flags & 0xF000) == 0) {
            idx = 3;
        }
        rec[idx][0] = c[0];
        rec[idx][1] = c[1];
        rec[idx][2] = c[2];
        rec[idx][3] = c[3];
        asel = (_GXTevKAlphaSel)(idx + 0x1C);
        sel = (_GXTevKColorSel)(idx + 0xC);
        flags = (unsigned short)(flags | (0xF << (idx * 4)));
        return;
    }
    if (!afound) {
        long idx = 3;
        if ((flags & 0x1) == 0) {
            idx = 0;
        } else if ((flags & 0x10) == 0) {
            idx = 1;
        } else if ((flags & 0x100) == 0) {
            idx = 2;
        } else if ((flags & 0x1000) == 0) {
            idx = 3;
        }
        asel = (_GXTevKAlphaSel)(idx + 0x1C);
        aslot = idx + 1;
    }
    if (!found) {
        long idx = 3;
        if ((flags & 0xE) == 0) {
            idx = 0;
        } else if ((flags & 0xE0) == 0) {
            idx = 1;
        } else if ((flags & 0xE00) == 0) {
            idx = 2;
        } else if ((flags & 0xE000) == 0) {
            idx = 3;
        }
        sel = (_GXTevKColorSel)(idx + 0xC);
        slot = idx + 1;
    }
    if (aslot != 0) {
        long idx = aslot - 1;
        rec[idx][3] = c[3];
        flags = (unsigned short)(flags | (1 << (idx * 4)));
    }
    if (slot != 0) {
        long idx = slot - 1;
        rec[idx][0] = c[0];
        rec[idx][1] = c[1];
        rec[idx][2] = c[2];
        flags = (unsigned short)(flags | (0xE << (idx * 4)));
    }
}

// KColorSetC (0x802371A8): colour-only variant of KColorSet.
// NONMATCHING: 99.8% logic verified block by block; only the callee-saved numbers of g and the record pointer (r26/r28) are swapped.
// Engine quirk kept from the asm: when all four konst slots are taken, idx is never set (the target reuses the
// register holding c[0]), so the slot written is out of range - a PC port should clamp it.
void WGL_material_MultiLevelNfo::KColorSetC(_GXTevKColorSel& sel, unsigned long arg) {
    unsigned char* c = (unsigned char*)&arg;
    unsigned char c2 = c[2];
    long k;
    unsigned char b, g;
    long found = 0;
    long slot = 0;

    if (c[0] == c2 && c[0] == c[1]) {
        for (long i = 0; i < 8; i++) {
            if (c[0] == lbl_8054D1E8[i]) {
                sel = (_GXTevKColorSel)i;
                found = 1;
                break;
            }
        }
    }
    if (!found) {
        g = c[1];
        b = c[2];
        for (k = 0; k < 4; k++) {
            if ((c[0] == rec[k][0] || !(flags & (8 << (k * 4)))) &&
                (g == rec[k][1] || !(flags & (4 << (k * 4)))) &&
                (b == rec[k][2] || !(flags & (2 << (k * 4))))) {
                found = 1;
                if ((0xE << (k * 4)) != ((0xE << (k * 4)) & flags)) {
                    slot = k + 1;
                }
                sel = (_GXTevKColorSel)(k + 0xC);
                break;
            }
        }
    }
    if (!found || slot != 0) {
        if (!found) {
            long idx;   // left unset when all four slots are taken (target reuses the c[0] register)
            if ((flags & 0xE) == 0) {
                idx = 0;
            } else if ((flags & 0xE0) == 0) {
                idx = 1;
            } else if ((flags & 0xE00) == 0) {
                idx = 2;
            } else if ((flags & 0xE000) == 0) {
                idx = 3;
            }
            sel = (_GXTevKColorSel)(idx + 0xC);
            slot = idx + 1;
        }
        if (slot != 0) {
            long idx = slot - 1;
            rec[idx][0] = c[0];
            rec[idx][1] = c[1];
            rec[idx][2] = c2;
            flags = (unsigned short)(flags | (0xE << (idx * 4)));
        }
    }
}
