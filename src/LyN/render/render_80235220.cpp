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
extern "C" void fn_8033DE70(long chan, void* color);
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

void WGL_SetChanAmbColor(_GXChannelID chan, _GXColor color) {
    _GXColor local = color;
    fn_8033DE70(chan, &local);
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
extern long lbl_8054E080;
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
extern "C" void fn_8033DF50(long chan, void* color);
extern "C" void fn_8033FE20();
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
extern "C" void GXSetTevColor(long id, void* color);
extern "C" void GXSetTevKColor(long id, void* color);
extern "C" void GXSetTevIndirect(long stage, long ind, long fmt, long bias, long mtx, long wraps, long wrapt, unsigned char addprev, long utclod, long alpha);
extern "C" void GXSetIndTexOrder(long ind, long coord, long map);
extern "C" void GXSetIndTexCoordScale(long ind, long su, long sv);
extern "C" void GXSetIndTexMtx(long id, void* m, long exp);
extern "C" void GXSetTexCoordScaleManually(long coord, long enable, long s, long t);
extern "C" void GXLoadTexObj(void* obj, long map);

// NONMATCHING: 88.1% logic traced block by block from the asm; remaining diff is register/stack allocation,
// the Bink string literal pool and the frame size (6560 vs 6640 bytes)
// fn_8023534C (0x8023534C-0x80236D38): K3D_material_WiiSimpleTex::StartLevelBasic, name inferred (R4).
// r3 = self. State block = WGL_material_MultiLevelNfo at K3D_S+0x1B000 (asm r31); self+0x20 = desc (asm r16).
// Counters kept in the state block: +0x00 stage, +0x04 / +0x08 / +0x0C tex, sampler, indirect counts.
extern "C" void fn_8023534C(char* self) {
#define SW(o) (*(unsigned long*)(sb + (o)))
#define DW(o) (*(unsigned long*)(d + (o)))
#define KW(o) (*(unsigned long*)((char*)lbl_8054E178 + (o)))
#define FL16(o) (*(unsigned short*)(sb + (o)))
    char* sb = (char*)lbl_8054E178 + 0x1B000;
    char* d = *(char**)(self + 0x20);
    WGL_material_MultiLevelNfo& mat = *(WGL_material_MultiLevelNfo*)sb;
    unsigned long t24, t28, t2c, st, w4, w4b, m430, fl, tmp34, tmp38, tmp3c, tmp40, tmp44, tmp20;
    unsigned long t10, t14, t18, t1c, tmp08, tmp0c, cnt, sel4, sw, r9v, b0, r3x, e, v16, v18, v19, stg, r7v, w6, b5, bb, w8;
    unsigned long r16v, r17, r18, r19, r20, r21, r22, r23, r25;
    unsigned long k, tmp74, idx, r26, q25, q3, q4, r27, r28, r29, g25;
    char* tp;
    char* ent;
    char* p5;
    float h8f, hAf, f0v, f1v, f3v, xs, ys, fv, f31;
    float mtx[6];
    char* p48;
    char* p4c;
    char* p30;
    char* p8e4;
    char* p430;
    char* dd;
    char* k1c8;
    unsigned char bt;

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

    if ((DW(4) & 0x40200000u) == 0) goto L546C;
    p48 = *(char**)(d + 0x48);
    if (p48 == 0) goto L546C;
    if ((*(unsigned long*)p48 & 0x8u) == 0) goto L546C;
    dd = *(char**)(*(char**)(p48 + 0x30));
    if (STD_strcmp__FPCcPCc(((K3D_NamedObj*)dd)->GetName(), "Bink Player") != 0) goto L546C;
    WGL_material_StartLevelRenderStates((const K3D_material_template*)self, mat);
    WGL_material_StartLevelRenderStates(*(const K3D_material_template_WiiBasicLevelDesc_*)d, mat);
    *(unsigned long*)(self + 0x2C) = 1;
    SetRenderStatesForBinkTexture(*(char**)(*(char**)(*(char**)(d + 0x48) + 0x30)) + 0x64);
    return;

L546C:
    SW(0x1C) = (*(unsigned long*)(self + 0x28) >> 27) & 1;
    ((K3D*)lbl_8054E178)->CameraLinearDepthBias(*(float*)(self + 0x24));
    WGL_material_StartLevelRenderStates((const K3D_material_template*)self, mat);
    WGL_material_StartLevelRenderStates(*(const K3D_material_template_WiiBasicLevelDesc_*)d, mat);
    if (SW(0x14) != 0 && SW(0x18) != 0) goto L5564;
    SW(0xB0) = 0;
    k = KW(0x4D8);
    if (k == 5) {
        SW(0xB0) += 3;
    } else if (k == 3) {
        SW(0xB0) += 2;
    } else if (k == 2) {
        SW(0xB0) += 1;
    } else if (k != 1) {
        goto L5564;
    }
    if ((KW(0x424) & 0x8) != 0) SW(0x10) |= 0x8;
    if ((KW(0x424) & 0x10) != 0) SW(0x10) |= 0x10;

L5564:
    m430 = KW(0x430);
    if (m430 != 0 && *(unsigned long*)(m430 + 0xF4) != 0 && (KW(0x418) & 0x200) != 0 && (KW(0x424) & 0x4) != 0) {
        SW(0x20) = 1;
    } else {
        SW(0x20) = 0;
    }
    if (SW(0x14) != 0) goto L5758;
    if (KW(0x1B2C0) == 0 && KW(0x1B2C4) == 0) goto L5758;

    // L55E0
    KW(0x1B2C8) = 1;
    tmp34 = 0xFFFFFFFFu;
    fn_8033DF50(4, &tmp34);
    SW(0x24) = ((SW(0x10) & 0x18) != 0);
    tmp38 = ((unsigned long)(unsigned char)sb[0x28] << 24) | ((unsigned long)(unsigned char)sb[0x29] << 16) |
            ((unsigned long)(unsigned char)sb[0x2A] << 8);
    fn_8033DE70(4, &tmp38);
    r16v = (SW(0x10) & 0x18) != 0;
    fn_8033E060(2, 0, 0, r16v, 0, 0, 2);
    r9v = (lbl_8054E100[0] != 0) ? 1 : 2;
    fn_8033E060(0, 1, r16v, 0, KW(0x1B2C0), SW(0x48), r9v);
    if (KW(0x1B2C4) != 0) {
        WGL_SetNumChans__FUc(2);
        tmp3c = 0xFFFFFFFFu;
        fn_8033DF50(5, &tmp3c);
        tmp40 = 0;
        fn_8033DE70(5, &tmp40);
        fn_8033E060(3, 0, 0, 0, 0, 2, 1);
        fn_8033E060(1, 1, 0, 0, KW(0x1B2C4), 2, 1);
    } else {
        WGL_SetNumChans__FUc(1);
    }
    SW(0x10) |= 0x20;
    goto L5858;

L5758:
    KW(0x1B2C8) = 0;
    SW(0x24) = 1;
    r16v = 1;
    b0 = SW(0xB0);
    if ((b0 - 1) <= 1) goto L57B0;
    if (b0 != 3) goto L57DC;
    fn_8033E060(5, 0, 0, 1, 0, 0, 2);
    r16v = 2;

L57B0:
    fn_8033E060(4, 0, 0, 1, 0, 0, 2);
    WGL_SetNumChans__FUc((unsigned char)r16v);
    goto L5858;

L57DC:
    if ((SW(0x10) & 0x18) != 0) {
        fn_8033E060(4, 0, 0, 1, 0, 0, 2);
        WGL_SetNumChans__FUc(1);
        goto L5858;
    }
    SW(0x24) = 0;
    tmp44 = SW(0x28);
    fn_8033DF50(4, &tmp44);
    fn_8033E060(4, 0, 0, 0, 0, 0, 2);
    WGL_SetNumChans__FUc(1);

L5858:
    if ((DW(4) & 0x40200000u) != 0) goto L5878;
    if (SW(0x20) == 0) goto L59F8;

L5878:
    w4 = DW(4);
    r17 = (w4 >> 30) & 1;
    if (r17 == 0 && ((w4 >> 18) & 1) == 0) goto L58F0;
    if (r17 != 0) {
        ((K3D_S*)lbl_8054E178)->SetSampler((K3D_texture*)*(char**)(d + 0x48), 0);
        SW(8) += 1;
    }
    // L58B8
    fv = 0.0f;
    SW(0x10) |= WGL_StartLevel_SetUV__FPC24K3D_material_tt_UVParams13_GXTexCoordIDff(d + 8, 0, fv, fv);
    SW(0x38) = 0;
    SW(0x70) = 0;
    SW(4) += 1;

L58F0:
    w4b = DW(4);
    if (((w4b >> 18) & 1) != 0) goto L599C;
    if (((w4b >> 21) & 1) == 0) goto L599C;
    ((K3D_S*)lbl_8054E178)->SetSampler((K3D_texture*)*(char**)(d + 0x4C), SW(8));
    SW(0x3C) = SW(8);
    SW(8) += 1;
    if (r17 == 0) goto L5968;
    p48 = *(char**)(d + 0x48);
    if (p48 == 0) goto L599C;
    p4c = *(char**)(d + 0x4C);
    if (*(unsigned short*)(p48 + 8) != *(unsigned short*)(p4c + 8)) goto L5968;
    if (*(unsigned short*)(p48 + 0xA) == *(unsigned short*)(p4c + 0xA)) goto L599C;

L5968:
    SW(0x38) = SW(4);
    fv = 0.0f;
    SW(0x10) |= WGL_StartLevel_SetUV__FPC24K3D_material_tt_UVParams13_GXTexCoordIDff(d + 8, SW(0x38), fv, fv);
    SW(4) += 1;

L599C:
    if (SW(0x20) == 0) goto L59F8;
    if (WGL_StartLevel_SetUVLightMap__F13_GXTexCoordID(SW(4)) != 0) SW(4) += 1;
    p430 = *(char**)((char*)lbl_8054E178 + 0x430);
    ((K3D_S*)lbl_8054E178)->SetSampler((K3D_texture*)*(char**)(p430 + 0xF4), SW(8));
    SW(0x40) = SW(4) - 1;
    SW(0x44) = SW(8);
    SW(8) += 1;

L59F8:
    dd = *(char**)(self + 0x20);
    SW(0) = 0;
    SW(0xAC) = (unsigned char)dd[0x44];
    if (KW(0x1B2C8) == 0) {
        WGL_VTXColorTEVSetting(mat, *(_GXChannelID*)(sb + 0x2C), *(_GXTevColorArg*)(sb + 0x30), *(_GXTevAlphaArg*)(sb + 0x34));
    }

    // L8A34
    st = SW(0);
    w6 = DW(0);
    b5 = (unsigned char)d[3];
    r19 = DW(4) & 0x20000000u;
    r20 = DW(4) & 0x10000000u;
    t24 = SW(0x2C);
    r7v = (w6 & ~0xFFul) + 0x100;
    r22 = (r7v != 0);
    t28 = SW(0x30);
    r23 = ((b5 - 0xFF) != 0);
    t2c = SW(0x34);
    r25 = SW(0x28);
    bb = (unsigned char)d[0x44];
    r18 = (bb == 0x1A);
    r17 = (bb == 0x1C);
    SW(0x90) = 1;
    SW(0x94) = 4;
    SW(0x98) = 4;
    SW(0x9C) = 4;
    SW(0x4C) = 0;
    r21 = (DW(4) >> 30) & 1;
    if (lbl_8054E080 != 0) {
        for (cnt = 0; cnt < 16; cnt++) {
            fn_80231C6C((long)cnt, 0, 0);
        }
        lbl_8054E080 = 0;
    }

    // L5B0C
    if (SW(0x24) == 0) goto L5C94;
    if ((r25 & ~0xFFul) == 0) goto L5C94;
    SW(0x68) = r25;
    FL16(0x6C) = (unsigned short)(FL16(0x6C) | 0xF000);
    GXSetTevKColorSel(st, 0xF);
    fn_8033FCC0(st, 0xFF, 0xFF, t24);
    fn_8033F820(st, 0xF, 0xC, 0xE, t28);
    fn_8033F860(st, 7, 7, 7, t2c);
    fn_8033F8A0(st, 0, 0, 0, 1, 1);
    fn_8033F900(st, 0, 0, 0, 1, 1);
    SW(0) += 1;
    st = SW(0);
    if (KW(0x1B2C8) != 0 && KW(0x1B2C4) != 0) {
        fn_8033FCC0(st, 0xFF, 0xFF, 5);
        fn_8033F820(st, 0xF, 0xC, 0xA, 2);
        fn_8033F860(st, 7, 7, 7, 1);
        fn_8033F8A0(st, 1, 0, 0, 1, 1);
        fn_8033F900(st, 0, 0, 0, 1, 1);
        SW(0) += 1;
        st = SW(0);
    }
    goto L5C78;

L5C94:
    if (KW(0x1B2C8) == 0 || KW(0x1B2C4) == 0) goto L5DFC;
    if (t24 != 4) goto L5D58;
    fn_8033FCC0(st, 0xFF, 0xFF, t24);
    fn_8033F820(st, 0xF, 0xF, 0xF, t28);
    fn_8033F860(st, 7, 7, 7, t2c);
    fn_8033F8A0(st, 0, 0, 0, 1, 1);
    fn_8033F900(st, 0, 0, 0, 1, 1);
    SW(0) += 1;
    st = SW(0);
    t28 = 2;
    t2c = 1;

L5D58:
    fn_8033FCC0(st, 0xFF, 0xFF, 5);
    fn_8033F820(st, 0xF, 0xC, 0xA, t28);
    fn_8033F860(st, 7, 7, 7, t2c);
    fn_8033F8A0(st, 1, 0, 0, 1, 1);
    fn_8033F900(st, 0, 0, 0, 1, 1);
    SW(0) += 1;
    st = SW(0);
    t24 = 0xFF;
    t28 = 2;
    t2c = 1;
    goto L5DFC;

L5C78:
    t24 = 0xFF;
    t28 = 2;
    t2c = 1;

L5DFC:
    p8e4 = *(char**)((char*)lbl_8054E178 + 0x8E4);
    if (*(unsigned long*)(p8e4 + 0x18) != 0) {
        WGL_InstanceVTXColorTEVSetting(mat, *(_GXChannelID*)&t24, *(_GXTevColorArg*)&t28, *(_GXTevAlphaArg*)&t2c);
        st = SW(0);
    }

    // L5E28
    SW(0x64) = DW(0);
    FL16(0x6C) = (unsigned short)(FL16(0x6C) | 0xF00);
    GXSetTevKAlphaSel(st, 0x1E);
    GXSetTevKColorSel(st, 0xE);
    SW(0x2C) = t24;
    SW(0x30) = t28;
    SW(0x34) = t2c;
    if (r19 != 0) t28 = 0xE;
    if (r20 != 0) t2c = 6;
    if (SW(0x20) == 0) goto L5F90;
    fn_8033F820(st, 0xF, 8, 0xC, t28);
    fn_8033F860(st, 7, 7, 7, t2c);
    fn_8033FCC0(st, SW(0x40), SW(0x44), t24);
    fn_8033F8A0(st, 0, 0, 0, 1, 1);
    fn_8033F900(st, 0, 0, 0, 1, 1);
    t24 = 0xFF;
    t28 = 2;
    t2c = 1;
    SW(0x10) |= 6;
    SW(0) += 1;
    st = SW(0);
    r22 = (r22 != 0 && r19 == 0) ? 1 : 0;
    r23 = (r23 != 0 && r20 == 0) ? 1 : 0;
    SW(0x2C) = t24;
    SW(0x30) = t28;
    SW(0x34) = t2c;

L5F90:
    w4 = DW(4);
    if (((w4 >> 18) & 1) != 0) goto L6800;
    if (((w4 >> 23) & 1) == 0) goto L6138;
    fn_8033FCC0(st, SW(0x38), SW(0x3C), t24);
    fn_8033F820(st, 0xF, t28, 0xC, 0xF);
    if (((w4 >> 26) & 1) != 0) {
        fn_8033F860(st, t2c, 7, 4, 7);
    } else {
        fn_8033F860(st, 7, t2c, 4, 7);
    }
    fn_8033F8A0(st, 0, 0, 0, 1, 0);
    fn_8033F900(st, 0, 0, 0, 1, 0);
    p4c = *(char**)(d + 0x4C);
    r3x = (w4 >> 16) & 3;
    if ((unsigned char)p4c[0x10] == 0x1B) r3x = 2;
    SW(0x4C) = r3x;
    if (DW(0x4C) == 0 || r3x == 0) goto L60E4;
    if (r3x == 3) {
        sel4 = 0;
    } else if (r3x == 2) {
        sel4 = 1;
    } else {
        sel4 = 2;
    }
    sw = mat.GetSwapModeTable((_GXTevColorChan)sel4, 1);
    fn_80231C6C(st, 0, sw);
    if (!(lbl_8054E080 >= (long)(st + 1))) lbl_8054E080 = (long)(st + 1);

L60E4:
    r22 = (r22 != 0 && r19 == 0) ? 1 : 0;
    r23 = (r23 != 0 && r20 == 0) ? 1 : 0;
    SW(0) += 1;
    st = SW(0);
    t24 = 0xFF;
    t28 = 0;
    t2c = 0;

L6138:
    if (r21 == 0) goto L654C;
    e = (DW(4) >> 12) & 3;
    if (e != 0) {
        if (e == 3) {
            sel4 = 0;
        } else if (e == 2) {
            sel4 = 1;
        } else {
            sel4 = 2;
        }
        sw = mat.GetSwapModeTable((_GXTevColorChan)sel4, 0);
        fn_80231C6C(st, 0, sw);
        if (!(lbl_8054E080 >= (long)(st + 1))) lbl_8054E080 = (long)(st + 1);
    }

    // L61AC (block F)
    if (DW(0x30) == 0) goto L63A4;
    p48 = *(char**)(d + 0x48);
    f0v = (float)*(unsigned short*)(p48 + 8);
    f1v = (float)*(unsigned short*)(p48 + 0xA);
    f3v = f0v * 0.001953125f;
    xs = *(float*)(d + 0x3C) * f3v;
    ys = *(float*)(d + 0x40) * (f1v * 0.001953125f);
    mtx[0] = 0.0f;
    mtx[1] = 0.0f;
    mtx[2] = xs;
    mtx[3] = 0.0f;
    mtx[4] = ys;
    mtx[5] = 0.0f;
    r28 = SW(8);
    p30 = *(char**)(d + 0x30);
    ((K3D_S*)lbl_8054E178)->SetSampler((K3D_texture*)p30, r28);
    SW(8) += 1;
    idx = DW(0x34);
    r29 = SW(0xC);
    ent = d + idx * 0x50;
    r27 = SW(0x70 + idx * 4);
    tp = 0;
    q25 = 0;
    if (((*(unsigned long*)(ent + 4)) >> 18 & 1) == 0) {
        tp = *(char**)(ent + 0x48);
        if (tp == 0) tp = *(char**)(ent + 0x4C);
    }
    r26 = 0;
    if (tp == 0) {
        p30 = *(char**)(d + 0x30);
        GXSetTexCoordScaleManually(r27, 1, *(unsigned short*)(p30 + 8), *(unsigned short*)(p30 + 0xA));
        SW(0x80 + idx * 4) = 1;
    } else {
        p5 = *(char**)(d + 0x30);
        q3 = (unsigned long)((long)*(unsigned short*)(tp + 8) / (long)*(unsigned short*)(p5 + 8));
        q4 = (unsigned long)((long)*(unsigned short*)(tp + 0xA) / (long)*(unsigned short*)(p5 + 0xA));
        r26 = (q3 > 1) ? u32_Log2__FUl(q3) : 0;
        q25 = (q4 > 1) ? u32_Log2__FUl(q4) : 0;
    }
    GXSetIndTexOrder(r29, r27, r28);
    GXSetIndTexCoordScale(r29, r26, q25);
    GXSetIndTexMtx(1, mtx, 1);
    GXSetTevIndirect(SW(0), r29, 0, 7, 1, 0, 0, (DW(0x38) != 0), 0, 0);
    SW(0xC) += 1;

    // L63A4 (block G)
L63A4:
    p48 = *(char**)(d + 0x48);
    r3x = 0;
    if (p48 != 0 && (unsigned char)p48[0x10] != 0x11) r3x = 1;
    g25 = (r3x != 0) ? 8 : 0xC;
    fn_8033FCC0(st, 0, 0, t24);
    if (((DW(4) >> 25) & 1) != 0) {
        fn_8033F820(st, t28, 0xF, g25, 0xF);
    } else {
        fn_8033F820(st, 0xF, t28, g25, 0xF);
    }
    w4 = DW(4);
    if (((w4 >> 24) & 1) != 0) {
        fn_8033F860(st, 7, 7, 7, SW(0x34));
    } else if (((w4 >> 23) & 1) != 0) {
        fn_8033F860(st, 7, 7, 7, t2c);
    } else if (((w4 >> 27) & 1) != 0) {
        fn_8033F860(st, t2c, 7, 4, 7);
    } else {
        fn_8033F860(st, 7, t2c, 4, 7);
    }
    fn_8033F8A0(st, 0, 0, r18, 1, 0);
    fn_8033F900(st, 0, 0, r17, 1, 0);
    r22 = (r22 != 0 && r19 == 0) ? 1 : 0;
    r23 = (r23 != 0 && r20 == 0) ? 1 : 0;
    SW(0) += 1;
    st = SW(0);
    t24 = 0xFF;
    t28 = 0;
    t2c = 0;

L654C:
    if (r22 != 0) goto L6574;
    if (r23 != 0) goto L6574;
    if (r21 != 0) goto L66A8;
    if (((DW(4) >> 23) & 1) != 0) goto L66A8;

L6574:
    GXSetTevKAlphaSel(st, 0x1E);
    GXSetTevKColorSel(st, 0xE);
    fn_8033FCC0(st, 0xFF, 0xFF, t24);
    if (r22 == 0) {
        fn_8033F820(st, 0xF, 0xF, 0xF, t28);
    } else if (r19 != 0) {
        fn_8033F820(st, 0xF, 0xF, 0xF, 0xE);
    } else {
        fn_8033F820(st, 0xF, t28, 0xE, 0xF);
    }
    if (r23 == 0) {
        fn_8033F860(st, 7, 7, 7, t2c);
    } else if (r20 != 0) {
        fn_8033F860(st, 7, 7, 7, 6);
    } else {
        fn_8033F860(st, 7, t2c, 6, 7);
    }
    fn_8033F8A0(st, 0, 0, 0, 1, 0);
    fn_8033F900(st, 0, 0, 0, 1, 0);
    SW(0) += 1;
    st = SW(0);

L66A8:
    if (SW(0x1C) == 0) goto L6800;
    if (((DW(4) >> 23) & 1) == 0) goto L6800;
    GXSetTevKAlphaSel(st, 0x1E);
    fn_8033FCC0(st, 0xFF, 0xFF, t24);
    fn_8033F820(st, 0xF, 0xF, 0xF, t28);
    fn_8033F860(st, 7, t2c, 6, 7);
    fn_8033F8A0(st, 0, 0, 0, 1, 0);
    fn_8033F900(st, 0, 0, 0, 1, 0);
    SW(0) += 1;
    v16 = SW(0);
    t24 = 0xFF;
    t28 = 0;
    t2c = 0;
    if (r20 != 0) goto L6800;
    fn_8033FCC0(v16, 0xFF, 0xFF, SW(0x2C));
    fn_8033F820(v16, 0xF, 0xF, 0xF, 0);
    fn_8033F860(v16, 7, SW(0x34), 0, 7);
    fn_8033F8A0(v16, 0, 0, 0, 1, 0);
    fn_8033F900(v16, 0, 0, 0, 1, 0);
    SW(0) += 1;

L6800:
    if (KW(0xDC) != 0) {
        fn_8033F8A0((long)SW(0) - 1, 0, 0, 1, 1, 0);
    }
    if (SW(0) != 0) goto L6864;
    SW(0) = 1;
    fn_8033FCC0(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);

L6864:
    f1v = *(float*)((char*)lbl_8054E178 + 0x98);
    fv = *(float*)((char*)lbl_8054E178 + 0x9C);
    if (!(f1v > fv)) goto L69A4;
    v19 = SW(8);
    v16 = KW(0xA0);
    v18 = SW(4);
    GXLoadTexObj(*(void**)((char*)lbl_8054E178 + 0x1ADF8), v19);
    WGL_DepthDark__F13_GXTexCoordIDff((long)v18, f1v, fv);
    SW(0x58) = SW(4);
    if (SW(0xAC) == 2) {
        r17 = v16 & 0xFF;
        tmp74 = r17;
        v16 = v16 & ~0xFFul;
        f1v = (float)r17 * 0.003921569f;
        ABGR_u32_Mul__FUlf(v16, f1v);
        v16 |= r17;
    }
    tmp20 = v16;
    GXSetTevColor(3, &tmp20);
    stg = SW(0);
    fn_8033FCC0(stg, v18, v19, 0xFF);
    fn_8033F820(stg, 6, 0, 8, 0xF);
    fn_8033F860(stg, 7, 7, 7, 0);
    fn_8033F8A0(stg, 0, 0, 0, 1, 0);
    fn_8033F900(stg, 0, 0, 0, 1, 0);
    SW(0) += 1;
    SW(4) += 1;
    SW(8) += 1;

L69A4:
    p430 = *(char**)((char*)lbl_8054E178 + 0x430);
    if (p430 == 0) goto L6C04;
    if (*(unsigned long*)(p430 + 0xE0) == 0) goto L6C04;
    f31 = *(float*)(p430 + 0xE4);
    if (0.0f == f31) goto L6C04;
    r17 = SW(0);
    fn_8033FCC0((long)r17, 0xFF, 0xFF, 0xFF);
    bt = (unsigned char)d[0x44];
    if (bt == 0x0B || bt == 0x0F) goto L6A00;
    if (bt != 0x0F) goto L6A84;

L6A00:
    fv = 7.0f * f31;
    sw = fn_802A61DC(fv);
    GXSetTevKColorSel(r17, (long)sw);
    fn_8033F820(r17, 0xF, 0, 0xC, 0xE);
    fn_8033F860(r17, 7, 7, 7, 0);
    fn_8033F8A0(r17, 0, 0, 0, 1, 0);
    fn_8033F900(r17, 0, 0, 0, 1, 0);
    goto L6BF8;

L6A84:
    if (((unsigned long)(bt - 5) & 0xFF) > 1) goto L6B18;
    fv = 7.0f * f31;
    sw = fn_802A61DC(fv);
    GXSetTevKColorSel(r17, (long)(7 - sw));
    fn_8033F820(r17, 0xF, 0, 0xE, 0xF);
    fn_8033F860(r17, 7, 7, 7, 0);
    fn_8033F8A0(r17, 0, 0, 0, 1, 0);
    fn_8033F900(r17, 0, 0, 0, 1, 0);
    goto L6BF8;

L6B18:
    ((K3D_S*)lbl_8054E178)->RSBlend((K3D_RS_AlphaBlend)1);
    KW(0x1AE30) = 0;
    KW(0x1AE28) = 1;
    ((K3D_S*)lbl_8054E178)->RSDepthApplyAlways();
    fv = 7.0f * f31;
    sw = fn_802A61DC(fv);
    GXSetTevKAlphaSel(r17, (long)(7 - sw));
    fn_8033F820(r17, 0xF, 0xF, 0xF, 0);
    if (d[0x44] == 0 && d[0x45] == 0) {
        fn_8033F860(r17, 7, 7, 7, 6);
    } else {
        fn_8033F860(r17, 7, 0, 6, 7);
    }
    fn_8033F8A0(r17, 0, 0, 0, 1, 0);
    fn_8033F900(r17, 0, 0, 0, 1, 0);

L6BF8:
    SW(0) += 1;

L6C04:
    if (SW(0) != 0) goto L6C38;
    SW(0) = 1;
    fn_8033FCC0(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);

L6C38:
    fl = SW(0x10);
    KW(0x424) &= (fl | ~0x3Eul);
    KW(0x424) &= 0xF0000FFFul;
    KW(0x424) |= (fl & 0x0FFFF000ul);
    k1c8 = (char*)lbl_8054E1C8;
    if ((unsigned char)k1c8[0xAA] != (unsigned char)SW(0) || *(unsigned long*)k1c8 != 0) {
        k1c8[0xAA] = (char)(unsigned char)SW(0);
        fn_8033FE20();
    }
    WGL_SetNumTexGens((unsigned char)SW(4));
    WGL_SetNumIndStages__FUc((unsigned char)SW(0xC));
    t10 = SW(0x5C);
    GXSetTevKColor(0, &t10);
    t14 = SW(0x60);
    GXSetTevKColor(1, &t14);
    t18 = SW(0x64);
    GXSetTevKColor(2, &t18);
    t1c = SW(0x68);
    GXSetTevKColor(3, &t1c);
    return;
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

// KColorSetC: the TEV konst-color table of WGL_material_MultiLevelNfo: four 4-byte stage records at +0x5C
// (color/alpha bytes c0, c1, c2 of the constant selection), stage flags word at +0x6C (0xE per stage).
// NONMATCHING: 85.7% logic traced from the asm (all branches and calls match); register and layout differences
// KColorSet (0x80236D9C): constant-colour / alpha selection. Argument bytes c0..c3 (MSB first) from the
// spilled word; c0 and c3 select konst-colour and alpha slots, c0..c2 a record of 4 stages at +0x5C.
void WGL_material_MultiLevelNfo::KColorSet(_GXTevKColorSel& sel, _GXTevKAlphaSel& asel, unsigned long arg, bool flag) {
    unsigned long word = arg;
    unsigned char* bytes = (unsigned char*)&word;
    unsigned char c0 = bytes[0];
    unsigned char c1 = bytes[1];
    unsigned char c2 = bytes[2];
    unsigned char c3 = bytes[3];
    long found = 0;
    long afound = 0;
    long r12 = 0;
    long r31 = 0;

    if (!flag) {
        if (c0 == c2 && c0 == c1) {
            for (long i = 0; i < 8; i++) {
                if (c0 == lbl_8054D1E8[i]) {
                    sel = (_GXTevKColorSel)i;
                    found = 1;
                    break;
                }
            }
        }
        for (long i = 0; i < 8; i++) {
            if (c3 == lbl_8054D1E8[i]) {
                asel = (_GXTevKAlphaSel)i;
                afound = 1;
                break;
            }
        }
        if (!found) {
            for (long k = 0; k < 4; k++) {
                unsigned long sh = k * 4;
                if (c0 == rec[k][0] || !(flags & (8u << sh))) {
                    if (c1 == rec[k][1] || !(flags & (4u << sh))) {
                        if (c2 == rec[k][2] || !(flags & (2u << sh))) {
                            found = 1;
                            unsigned long mask = 0xEu << sh;
                            if (mask != (mask & flags)) {
                                r31 = k + 1;
                            }
                            sel = (_GXTevKColorSel)(k + 0xC);
                            break;
                        }
                    }
                }
            }
        }
        if (!afound) {
            for (long j = 0; j < 4; j++) {
                unsigned long bit = 1u << (j * 4);
                if (!(flags & bit) || c3 == rec[j][3]) {
                    afound = 1;
                    if (!(flags & bit)) {
                        r12 = j + 1;
                    }
                    asel = (_GXTevKAlphaSel)(j + 0x1C);
                    break;
                }
            }
        }
        if (found && afound && r12 == 0 && r31 == 0) {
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
        rec[idx][0] = c0;
        rec[idx][1] = c1;
        rec[idx][2] = c2;
        rec[idx][3] = c3;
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
        r12 = idx + 1;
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
        r31 = idx + 1;
    }
    if (r12 != 0) {
        long idx = r12 - 1;
        rec[idx][3] = c3;
        flags = (unsigned short)(flags | (1 << (idx * 4)));
    }
    if (r31 != 0) {
        long idx = r31 - 1;
        rec[idx][0] = c0;
        rec[idx][1] = c1;
        rec[idx][2] = c2;
        flags = (unsigned short)(flags | (0xE << (idx * 4)));
    }
}

// NONMATCHING: 85.7% logic verified; the target re-reads the spilled argument bytes per use (register pressure differs)
void WGL_material_MultiLevelNfo::KColorSetC(_GXTevKColorSel& sel, unsigned long arg) {
    unsigned long word = arg;
    unsigned char* bytes = (unsigned char*)&word;   // the argument is spilled and read back bytewise
    unsigned char c2 = bytes[2];
    unsigned char c0 = bytes[0];
    unsigned char c1 = bytes[1];
    long found = 0;
    long r7 = 0;

    if (c0 == c2 && c0 == c1) {
        for (long i = 0; i < 8; i++) {
            if (c0 == lbl_8054D1E8[i]) {
                sel = (_GXTevKColorSel)i;
                found = 1;
                break;
            }
        }
    }
    if (!found) {
        long r5 = 0;
        for (long k = 0; k < 4; k++) {
            unsigned long sh = k * 4;
            if (c0 == rec[k][0] || !(flags & (8u << sh))) {
                if (c1 == rec[k][1] || !(flags & (4u << sh))) {
                    if (c2 == rec[k][2] || !(flags & (2u << sh))) {
                        found = 1;
                        unsigned long mask = 0xEu << sh;
                        if (mask != (mask & flags)) {
                            r7 = r5 + 1;
                        }
                        sel = (_GXTevKColorSel)(r5 + 0xC);
                        break;
                    }
                }
            }
            r5++;
        }
    }
    if (!found || r7 != 0) {
        if (!found) {
            long r8;
            if ((flags & 0xE) == 0) {
                r8 = 0;
            } else if ((flags & 0xE0) == 0) {
                r8 = 1;
            } else if ((flags & 0xE00) == 0) {
                r8 = 2;
            } else if ((flags & 0xE000) == 0) {
                r8 = 3;
            } else {
                r8 = c0;
            }
            sel = (_GXTevKColorSel)(r8 + 0xC);
            r7 = r8 + 1;
        }
        if (r7 != 0) {
            long idx = r7 - 1;
            rec[idx][0] = c0;
            rec[idx][1] = c1;
            rec[idx][2] = c2;
            flags = (unsigned short)(flags | (0xE << (idx * 4)));
        }
    }
}
