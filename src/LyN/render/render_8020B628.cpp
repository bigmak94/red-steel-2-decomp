// K3D glow and refraction renderers (0x8020B628-0x8020CA78, part of the renderer TU).
// lbl_8054E178 = K3D_S (video/render root), lbl_8054E1C8 = current render-state block (WGL_HW_States, 0x1FC bytes).
// Per-object effect slots (AFX_S*): K3D_S + 0x1AFBC + 4*idx (init flag +0x1AFB4, counter +0x1AFD4).
// Virtual calls go through dummy classes (AFX_S, K3D_material_template, K3D_rendererVT): slot offset = 8 + 4*index.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct K3D_RenderList;
struct WGL_tt_2DBV_ { float minX, minY, maxX, maxY; };
struct WGL_tt_Viewport_ { unsigned short x, y, w, h; };

// Post-effect object (vtable: +0x0C Apply, +0x18 b_Render, +0x1C Update).
struct AFX_S {
    virtual void v0();
    virtual void Apply();
    virtual void v2();
    virtual void v3();
    virtual long b_Render();
    virtual void Update();
    char pad04[0xc];
    unsigned long m10;
    unsigned long m14;
};

struct AFX_S_Glow : AFX_S {
    long b_Prepare();
    void ApplyNoBlur();
};

struct AFX_S_Refraction : AFX_S {
    long b_Prepare();
};

struct K3D_S {
    char pad0[0x1AFBC];
    AFX_S* afx[6];                  // 0x1AFBC
    void RSFogged(unsigned long on);
    unsigned long AFX_u32_PerObjectGetTypeIdx(unsigned long slot);
    long AFX_b_PerObjectInit(unsigned long slot);
};

// Material element (vtable: +0x1C Draw, +0x20 Restore).
struct K3D_material_sub {
    char pad0[4];
    unsigned long glowTexture : 1;  // 0x04 bit 31
    unsigned long : 31;
};
struct K3D_material_template {
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void t4();
    virtual void Draw();
    virtual void Restore();
    unsigned long flags;            // 0x04 bit 0: hidden
    char pad08[0xc];
    unsigned long flags14;          // 0x14 0x20 glow, 0x04000010 refraction
    char pad18[8];
    K3D_material_sub* sub;          // 0x20
    char pad24[0xec];
    float refraction;               // 0x110
};
struct K3D_material_atomic {
    char pad0[2];
    unsigned short count;           // 0x02
    char pad4[8];
    K3D_material_template** elems;  // 0x0C
};

struct WGL_HW_States;

struct K3D_renderer {
    char pad0[0x54];
    float glowScale;                // 0x54
    float glowParam;                // 0x58
    unsigned long afxIdx;           // 0x5C
    char pad60[0x50];
    long fullScreen;                // 0xB0
    long hasGlow;                   // 0xB4
    void EndObject();
};

// Renderer virtual slots used here (+0x3C DrawElementNormal, +0x40 DrawElementGlowTexture, +0x48 End).
struct K3D_rendererVT {
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual void r10();
    virtual void r11();
    virtual void r12();
    virtual void DrawNormal(unsigned long id, K3D_material_atomic* mat);
    virtual void DrawGlowTexture(unsigned long id, K3D_material_atomic* mat);
    virtual void r15();
    virtual void End();
};

struct K3D_renderer_WiiGlow : K3D_renderer {
    void StartObject();
    void EndObject();
    void RedrawElement(unsigned long id, K3D_material_atomic* mat);
    void DrawElementWithGlowTexture(unsigned long id, K3D_material_atomic* mat, K3D_material_template* tmpl);
    void DrawElement(unsigned long id, K3D_material_atomic* mat);
    unsigned long u32_PrepareGlow();
    void GlowViewport();
};

struct K3D_renderer_WiiRefraction : K3D_renderer {
    void StartObject();
    void RenderPass(K3D_RenderList* list);
    void DrawElement(unsigned long id, K3D_material_atomic* mat);
    unsigned long u32_PrepareRefractionElement(float f);
    void RefracElement(unsigned long idx);
};

extern K3D_S* lbl_8054E178;
extern void* lbl_8054E1C8;
extern void* lbl_8054E194;
extern float* lbl_8054E218;
extern long lbl_8054E080;
extern long lbl_8054D1F0;
extern long lbl_8054D1F8;
extern char lbl_804A807C[0x480];
extern char __vt__20K3D_renderer_WiiGlow[];

struct A9 { unsigned long v[9]; };
struct A20 { unsigned long v[20]; };
struct A16 { unsigned long v[16]; };
struct A26 { unsigned long v[26]; };
struct S13 { unsigned short v[13]; };
// Shadow copy of the GX state (lbl_8054E1C8): m00 != 0 forces every setter to re-send its state.
struct WGL_HW_States {
    unsigned long m00;              // force flag
    unsigned char m04;
    unsigned long m08;
    unsigned char m0c;
    A9 a10;
    A20 a34;
    long m84;                       // 0x84..0x94: blend mode (fn_8033FBF0)
    unsigned char m88;
    long m8c;
    long m90;
    unsigned char m94;
    unsigned char m95;              // fn_80340410
    unsigned long m98;
    unsigned long m9c;
    unsigned long ma0;
    unsigned long ma4;
    unsigned char ma8;
    unsigned char ma9;
    unsigned char maa;
    unsigned char mab;
    unsigned long mac;              // fn_8033D240
    A16 ab0;                        // tev swap mode ras_sel per stage
    A16 af0;                        // tev swap mode tex_sel per stage
    unsigned char m130;             // fn_80340370
    unsigned char m131;             // fn_803403A0
    A26 a134;
    S13 a19c;
    unsigned long m1b8;
    unsigned long m1bc;
    unsigned long m1c0;
    unsigned char m1c4;
    unsigned long m1c8;
    unsigned char m1cc;
    unsigned char m1cd;
    unsigned long m1d0;
    unsigned long m1d4;             // fog color (GXColor)
    float m1d8, m1dc, m1e0, m1e4;
    long m1e8;                      // z mode: compare enable
    long m1ec;                      // z mode: func
    unsigned long m1f0;             // z mode: update enable
    unsigned long m1f4, m1f8;
    void Apply(unsigned long on);
};

// Field-by-field copy of the render-state block: written out in GlowViewport and AFX_SaveRS
// (neither an inline function nor the implicit operator= gets inlined by this compiler).
#define HWS_COPY(d, src) \
    do { \
        (d)->m00 = (src)->m00; \
        (d)->m04 = (src)->m04; \
        (d)->m08 = (src)->m08; \
        (d)->m0c = (src)->m0c; \
        (d)->a10 = (src)->a10; \
        (d)->a34 = (src)->a34; \
        (d)->m84 = (src)->m84; \
        (d)->m88 = (src)->m88; \
        (d)->m8c = (src)->m8c; \
        (d)->m90 = (src)->m90; \
        (d)->m94 = (src)->m94; \
        (d)->m95 = (src)->m95; \
        (d)->m98 = (src)->m98; \
        (d)->m9c = (src)->m9c; \
        (d)->ma0 = (src)->ma0; \
        (d)->ma4 = (src)->ma4; \
        (d)->ma8 = (src)->ma8; \
        (d)->ma9 = (src)->ma9; \
        (d)->maa = (src)->maa; \
        (d)->mab = (src)->mab; \
        (d)->mac = (src)->mac; \
        (d)->ab0 = (src)->ab0; \
        (d)->af0 = (src)->af0; \
        (d)->m130 = (src)->m130; \
        (d)->m131 = (src)->m131; \
        (d)->a134 = (src)->a134; \
        (d)->a19c = (src)->a19c; \
        (d)->m1b8 = (src)->m1b8; \
        (d)->m1bc = (src)->m1bc; \
        (d)->m1c0 = (src)->m1c0; \
        (d)->m1c4 = (src)->m1c4; \
        (d)->m1c8 = (src)->m1c8; \
        (d)->m1cc = (src)->m1cc; \
        (d)->m1cd = (src)->m1cd; \
        (d)->m1d0 = (src)->m1d0; \
        (d)->m1d4 = (src)->m1d4; \
        (d)->m1d8 = (src)->m1d8; \
        (d)->m1dc = (src)->m1dc; \
        (d)->m1e0 = (src)->m1e0; \
        (d)->m1e4 = (src)->m1e4; \
        (d)->m1e8 = (src)->m1e8; \
        (d)->m1ec = (src)->m1ec; \
        (d)->m1f0 = (src)->m1f0; \
        (d)->m1f4 = (src)->m1f4; \
        (d)->m1f8 = (src)->m1f8; \
    } while (0)

inline AFX_S* K3D_AFX(unsigned long idx) { return lbl_8054E178->afx[idx]; }

extern "C" {
void fn_8033FC30(long, long, unsigned long);
void fn_8033FBF0(long, long, long, long, long);
void fn_8033FB30(long, long, long);
void fn_8033D240(long);
void fn_80340080(unsigned long* fogColor);
void fn_80340370(long);
void fn_803403A0(long);
void fn_80340410(unsigned long);
void fn_80267E68(void* k3d);
void fn_80006778(long, float, float, float, float);
float fn_8027FF98(void*);
float fn_8027FF90(void*);
void fn_8020A71C(void* dst, unsigned long* src);
void fn_8020B588(void*);
void fn_8020F3C8(void*, void*);
void fn_8020F354(void*, long);
void fn_800403C4(void*, void*);
void fn_8029B568(void*, void*);
void fn_8029B41C(void*, unsigned long);
void fn_8020DD54(void*);
void fn_8020C3A4();
void fn_80291B40(void*, unsigned short, unsigned short, unsigned short, unsigned short);
void fn_80291B54(void*, float);
void fn_80291B88(void*, float);
void fn_80291DEC(void*, unsigned short, unsigned short, unsigned short, unsigned short, float);
void GXSetProjection(void*, unsigned long);
void GXLoadPosMtxImm(void*, unsigned long);
}

// Cached GXSetZTexture setter (state +0x1E8 op, +0x1EC fmt, +0x1F0 bias): the original inlines it with the arguments
// read back from the cache through a const reference (keeps the self-compares, gives the register order).
struct WGL_ZTexState_ { long op; long fmt; unsigned long bias; };
inline __attribute__((always_inline)) void WGL_SetZTextureCached_(const WGL_ZTexState_& z) {
    WGL_HW_States* R = (WGL_HW_States*)lbl_8054E1C8;
    if (R->m1e8 != z.op || R->m1f0 != z.bias || R->m1ec != z.fmt || R->m00 != 0) {
        fn_8033FC30(z.op, z.fmt, z.bias);
        R->m1e8 = z.op;
        R->m1ec = z.fmt;
        R->m1f0 = z.bias;
    }
}

void WGL_ComputeViewportFrom2DBV(WGL_tt_2DBV_* bv, WGL_tt_Viewport_* vp, float f);
void AFX_SaveRS(WGL_HW_States* s);
void AFX_RestoreRS(WGL_HW_States* s);

// ---- K3D_S::RSFogged(unsigned long): fog range from lbl_8054E218 ----
// Fog off when far <= near (mode 0 = GX_FOG_NONE), else linear fog (2) over [p[1], p[2]].
void K3D_S::RSFogged(unsigned long on) {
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

// ---- K3D_renderer_WiiGlow::End (R4): flush the glow effect of this renderer ----
extern "C" void fn_8020B7C8(K3D_renderer_WiiGlow* self) {
    if (self->afxIdx == 0xffffffff || !K3D_AFX(self->afxIdx)->b_Render()) return;
    if (lbl_8054D1F0 != 0) ((K3D_rendererVT*)self)->End();
}

extern "C" long fn_8020B850() {
    return 1;
}

// ---- K3D_renderer_WiiGlow ----
void K3D_renderer_WiiGlow::StartObject() {
    unsigned long on = 0;
    if ((FLD(unsigned long, lbl_8054E178, 0x418) & 0x10) != 0 && FLD(long, lbl_8054E178, 0x5bc) != 0) on = 1;
    lbl_8054E178->RSFogged(on);
    {
        WGL_HW_States* R = (WGL_HW_States*)lbl_8054E1C8;
        WGL_ZTexState_ z;
        z.bias = R->m1f0;
        z.fmt = R->m1ec;
        z.op = 0;
        WGL_SetZTextureCached_(z);
    }
    FLD(long, lbl_8054E178, 0x4d8) = 0;
    if (FLD(long, lbl_8054E178, 0x430) != 0) fn_80267E68((void*)lbl_8054E178);
    if (fullScreen == 0) {
        hasGlow = 0;
        fn_8020B588(this);
    }
}

void K3D_renderer_WiiGlow::EndObject() {
    K3D_renderer::EndObject();
    if (fullScreen == 0) fn_8020B7C8(this);
}

// Draw one element with the current material (shared by the glow/refraction renderer methods).
#define K3D_DRAW_TEMPLATE(id, mat, e)     do {         FLD(unsigned long, lbl_8054E178, 0x424) = FLD(unsigned long, lbl_8054E178, 0x420);         fn_8029B568(lbl_8054E178, mat);         (e)->Draw();         fn_8029B41C(lbl_8054E178, id);     } while (0)

void K3D_renderer_WiiGlow::RedrawElement(unsigned long id, K3D_material_atomic* mat) {
    if (mat == 0) return;
    for (unsigned long i = 0; i < mat->count; i++) {
        K3D_material_template* e = mat->elems[i];
        if ((e->flags & 1) == 0 && e != 0 && (e->flags14 & 0x20) == 0) {
            K3D_DRAW_TEMPLATE(id, mat, e);
        }
    }
}

void K3D_renderer_WiiGlow::DrawElementWithGlowTexture(unsigned long id, K3D_material_atomic* mat, K3D_material_template* tmpl) {
    K3D_DRAW_TEMPLATE(id, mat, tmpl);
}

// NONMATCHING: 99.7% the element pointer gets r4 instead of r6 (logic verified)
void K3D_renderer_WiiGlow::DrawElement(unsigned long id, K3D_material_atomic* mat) {
    if (afxIdx == 0xffffffff || !K3D_AFX(afxIdx)->b_Render()) return;
    if (mat == 0) return;
    unsigned long n = mat->count;
    for (unsigned long i = 0; i < n; i++) {
        K3D_material_template* e = mat->elems[i];
        if (e != 0 && (e->flags & 1) == 0 && (e->flags14 & 0x20) != 0) {
            hasGlow = 1;
            if (!e->sub->glowTexture) {
                ((K3D_rendererVT*)this)->DrawNormal(id, mat);
            } else {
                ((K3D_rendererVT*)this)->DrawGlowTexture(id, mat);
            }
            return;
        }
    }
}

unsigned long K3D_renderer_WiiGlow::u32_PrepareGlow() {
    unsigned long idx;
    long ok = 0;
    if (FLD(long, lbl_8054E178, 0x1AFB4) == 0) return 0xffffffff;
    idx = lbl_8054E178->AFX_u32_PerObjectGetTypeIdx(6);
    if (idx == 0xffffffff) {
        if (lbl_8054E178->AFX_b_PerObjectInit(6) == 0) return 0xffffffff;
        idx = FLD(unsigned long, lbl_8054E178, 0x1AFD4);
        FLD(unsigned long, lbl_8054E178, 0x1AFD4) = idx + 1;
    }
    AFX_S* fx = K3D_AFX(idx);
    fx->m10 = FLD(unsigned long, lbl_8054E178, 0x5c0);
    fx->m14 = FLD(unsigned long, lbl_8054E178, 0x5c4);
    WGL_tt_2DBV_ bv;
    WGL_tt_Viewport_ vp;
    if (fullScreen == 0) {
        fn_8020DD54(&bv);
        WGL_ComputeViewportFrom2DBV(&bv, &vp, glowScale);
    } else {
        vp.x = (unsigned short)FLD(unsigned long, lbl_8054E178, 0x5c8);
        vp.y = (unsigned short)FLD(unsigned long, lbl_8054E178, 0x5cc);
        vp.w = (unsigned short)FLD(unsigned long, lbl_8054E178, 0x5c0);
        vp.h = (unsigned short)FLD(unsigned long, lbl_8054E178, 0x5c4);
    }
    fn_80291B40(fx, vp.x, vp.y, vp.w, vp.h);
    fn_80291B54(fx, glowScale);
    fn_80291B88(fx, glowParam);
    fx->Update();
    if (fx->b_Render()) {
        ok = ((AFX_S_Glow*)fx)->b_Prepare();
    }
    if (ok == 0) return 0xffffffff;
    return idx;
}

extern "C" long fn_8020BC78(char* self) {
    return FLD(long, self, 0x30);
}

void K3D_renderer_WiiGlow::GlowViewport() {
    AFX_S* fx = K3D_AFX(afxIdx);
    WGL_HW_States saved;
    WGL_HW_States* cur = (WGL_HW_States*)lbl_8054E1C8;
    HWS_COPY(&saved, cur);
    WGL_HW_States* st = (WGL_HW_States*)lbl_8054E1C8;
    if (st->mac != 0 || st->m00 != 0) {
        st->mac = 0;
        fn_8033D240(0);
    }
    st = (WGL_HW_States*)lbl_8054E1C8;
    if (st->m130 != 1 || st->m00 != 0) {
        fn_80340370(1);
        st->m130 = 1;
    }
    st = (WGL_HW_States*)lbl_8054E1C8;
    if (st->m131 != 0 || st->m00 != 0) {
        fn_803403A0(0);
        st->m131 = 0;
    }
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    st = (WGL_HW_States*)lbl_8054E1C8;
    if (st->m84 != 7 || st->m88 != 0 || st->m8c != 1 || st->m90 != 7 || st->m94 != 0 || st->m00 != 0) {
        fn_8033FBF0(7, 0, 1, 7, 0);
        st->m84 = 7;
        st->m88 = 0;
        st->m8c = 1;
        st->m90 = 7;
        st->m94 = 0;
    }
    st = (WGL_HW_States*)lbl_8054E1C8;
    if (st->m95 != 0 || st->m00 != 0) {
        st->m95 = 0;
        fn_80340410(0);
    }
    if (fullScreen != 0 || hasGlow != 0) {
        fx->Apply();
    } else {
        ((AFX_S_Glow*)fx)->ApplyNoBlur();
    }
    GXSetProjection((char*)lbl_8054E178 + 0x1AF18, 0);
    GXLoadPosMtxImm((char*)lbl_8054E178 + 0x1AF58, 0);
    saved.Apply(1);
    unsigned long a = FLD(unsigned long, lbl_8054E178, 0x1AE0C);
    WGL_HW_States* fs = (WGL_HW_States*)lbl_8054E1C8;
    if (fs->m1d4 != a || fs->m00 != 0) {
        unsigned long b = a;
        fn_80340080(&b);
        fn_8020A71C(&fs->m1d4, &a);
    }
    lbl_8054E178->RSFogged(FLD(unsigned long, lbl_8054E178, 0x5bc));
}

// Deleting destructor (vptr store, virtual slot 6, state flush, optional heap free).
extern "C" void* __dt__20K3D_renderer_WiiGlowFv(char* self, short del) {
    if (self != 0) {
        *(void**)self = __vt__20K3D_renderer_WiiGlow;
        ((K3D_rendererVT*)self)->r4();
        fn_8020F354(self, 0);
        if ((long)del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- K3D_renderer_WiiRefraction ----
extern "C" long fn_8020C16C() {
    return 1;
}

extern "C" void fn_8020C174() {
}

extern "C" long fn_8020C178() {
    return 1;
}

extern "C" void fn_8020C180() {
}

void K3D_renderer_WiiRefraction::StartObject() {
    unsigned long on = 0;
    if ((FLD(unsigned long, lbl_8054E178, 0x418) & 0x10) != 0 && FLD(long, lbl_8054E178, 0x5bc) != 0) on = 1;
    lbl_8054E178->RSFogged(on);
    {
        WGL_HW_States* R = (WGL_HW_States*)lbl_8054E1C8;
        WGL_ZTexState_ z;
        z.bias = R->m1f0;
        z.fmt = R->m1ec;
        z.op = 0;
        WGL_SetZTextureCached_(z);
    }
    FLD(long, lbl_8054E178, 0x4d8) = 0;
    if (FLD(long, lbl_8054E178, 0x430) != 0) fn_80267E68((void*)lbl_8054E178);
}

extern "C" void fn_8020C248() {
}

void K3D_renderer_WiiRefraction::RenderPass(K3D_RenderList* list) {
    FLD(unsigned long, lbl_8054E178, 0x41c) |= 0x100;
    fn_8020F3C8(this, list);
    FLD(unsigned long, lbl_8054E178, 0x41c) &= ~0x100ul;
}

void K3D_renderer_WiiRefraction::DrawElement(unsigned long id, K3D_material_atomic* mat) {
    if (mat == 0) return;
    for (unsigned long i = 0; i < mat->count; i++) {
        K3D_material_template* e = mat->elems[i];
        if ((e->flags & 1) == 0 && e != 0 && (e->flags14 & 0x04000010) != 0) {
            unsigned long idx = u32_PrepareRefractionElement(e->refraction);
            if (idx == 0xffffffff) return;
            FLD(unsigned long, lbl_8054E178, 0x424) = FLD(unsigned long, lbl_8054E178, 0x420);
            fn_8029B568(lbl_8054E178, mat);
            e->Draw();
            fn_8029B41C(lbl_8054E178, id);
            fn_8020C3A4();
            e->Restore();
            if (lbl_8054D1F8 != 0) RefracElement(idx);
        }
    }
}

// Reset the TEV swap mode of all 16 stages (R4: WGL_material_RestoreColorSwap).
extern "C" void fn_8020C3A4() {
    if (lbl_8054E080 != 0) {
        for (unsigned long i = 0; i < 0x10; i++) {
            long ras = 0;
            long tex = 0;
            WGL_HW_States* st = (WGL_HW_States*)lbl_8054E1C8;
            if (st->ab0.v[i] != ras || st->af0.v[i] != tex || st->m00 != 0) {
                st = (WGL_HW_States*)lbl_8054E1C8;
                st->ab0.v[i] = ras;
                st->af0.v[i] = tex;
                fn_8033FB30((long)i, st->ab0.v[i], st->af0.v[i]);
            }
        }
        lbl_8054E080 = 0;
    }
}

unsigned long K3D_renderer_WiiRefraction::u32_PrepareRefractionElement(float f) {
    unsigned long idx;
    long ok = 0;
    if (FLD(long, lbl_8054E178, 0x1AFB4) == 0) return 0xffffffff;
    idx = lbl_8054E178->AFX_u32_PerObjectGetTypeIdx(8);
    if (idx == 0xffffffff) {
        if (lbl_8054E178->AFX_b_PerObjectInit(8) == 0) return 0xffffffff;
        idx = FLD(unsigned long, lbl_8054E178, 0x1AFD4);
        FLD(unsigned long, lbl_8054E178, 0x1AFD4) = idx + 1;
    }
    AFX_S* o = K3D_AFX(idx);
    o->m10 = FLD(unsigned long, lbl_8054E178, 0x870);
    o->m14 = FLD(unsigned long, lbl_8054E178, 0x874);
    WGL_tt_2DBV_ bv;
    WGL_tt_Viewport_ vp;
    fn_8020DD54(&bv);
    WGL_ComputeViewportFrom2DBV(&bv, &vp, 0.0f);
    AFX_S* fx = K3D_AFX(idx);
    fn_80291DEC(fx, vp.x >= 2 ? vp.x - 2 : 0, vp.y >= 2 ? vp.y - 2 : 0, vp.w + 4, vp.h + 4, f);
    fx->Update();
    if (fx->b_Render()) {
        ok = ((AFX_S_Refraction*)K3D_AFX(idx))->b_Prepare();
    }
    if (ok == 0) return 0xffffffff;
    return idx;
}

void K3D_renderer_WiiRefraction::RefracElement(unsigned long idx) {
    AFX_S* fx = K3D_AFX(idx);
    WGL_HW_States saved;
    AFX_SaveRS(&saved);
    WGL_HW_States* st = (WGL_HW_States*)lbl_8054E1C8;
    if (st->mac != 0 || st->m00 != 0) {
        st->mac = 0;
        fn_8033D240(0);
    }
    st = (WGL_HW_States*)lbl_8054E1C8;
    if (st->m130 != 1 || st->m00 != 0) {
        fn_80340370(1);
        st->m130 = 1;
    }
    st = (WGL_HW_States*)lbl_8054E1C8;
    if (st->m131 != 0 || st->m00 != 0) {
        fn_803403A0(0);
        st->m131 = 0;
    }
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    st = (WGL_HW_States*)lbl_8054E1C8;
    if (st->m84 != 7 || st->m88 != 0 || st->m8c != 1 || st->m90 != 7 || st->m94 != 0 || st->m00 != 0) {
        fn_8033FBF0(7, 0, 1, 7, 0);
        st->m84 = 7;
        st->m88 = 0;
        st->m8c = 1;
        st->m90 = 7;
        st->m94 = 0;
    }
    st = (WGL_HW_States*)lbl_8054E1C8;
    if (st->m95 != 0 || st->m00 != 0) {
        st->m95 = 0;
        fn_80340410(0);
    }
    fx->Apply();
    GXSetProjection((char*)lbl_8054E178 + 0x1AF18, 0);
    GXLoadPosMtxImm((char*)lbl_8054E178 + 0x1AF58, 0);
    AFX_RestoreRS(&saved);
}

// ---- WGL_HW_States save / restore (render-state block <-> saved copy) ----
void AFX_SaveRS(WGL_HW_States* s) {
    WGL_HW_States* cur = (WGL_HW_States*)lbl_8054E1C8;
    HWS_COPY(s, cur);
}

void AFX_RestoreRS(WGL_HW_States* s) {
    unsigned long b;
    s->Apply(1);
    unsigned long a = FLD(unsigned long, lbl_8054E178, 0x1AE0C);
    WGL_HW_States* fs = (WGL_HW_States*)lbl_8054E1C8;
    if (fs->m1d4 != a || fs->m00 != 0) {
        b = a;
        fn_80340080(&b);
        fn_8020A71C(&fs->m1d4, &a);
    }
    lbl_8054E178->RSFogged(FLD(unsigned long, lbl_8054E178, 0x5bc));
}
