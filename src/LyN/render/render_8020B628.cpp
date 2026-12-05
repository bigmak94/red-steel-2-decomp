// K3D glow and refraction renderers (0x8020B628-0x8020CA78, part of the renderer TU).
// lbl_8054E178 = K3D_S (video/render root), lbl_8054E1C8 = render-state block (WGL_HW_States layout, 0x1FC bytes).
// Per-object slots: K3D_S + 0x1AFBC + 4*idx (init flag +0x1AFB4, counter +0x1AFD4).
// VCV0/VCL0/VCUP: virtual call through the vtable slot at offset X (index X/4 in the void* array).
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
typedef void (*VFnV)(void*);
typedef long (*VFnL)(void*);
typedef void (*VFnVUP)(void*, unsigned long, void*);
#define VCV0(o, n) (((VFnV)((*(void***)(o))[n]))(o))
#define VCL0(o, n) (((VFnL)((*(void***)(o))[n]))(o))
#define VCUP(o, n) ((VFnVUP)((*(void***)(o))[n]))

struct K3D_material_atomic;
struct K3D_material_template;
struct K3D_RenderList;
struct WGL_tt_2DBV;
struct WGL_tt_Viewport;

struct K3D_S {
    void RSFogged(unsigned long on);
    unsigned long AFX_u32_PerObjectGetTypeIdx(unsigned long slot);
    long AFX_b_PerObjectInit(unsigned long slot);
};

struct WGL_HW_States {
    unsigned long w[0x208 / 4];
    void Apply(unsigned long on);
};

struct AFX_S_Glow {
    long b_Prepare();
    void ApplyNoBlur();
};

struct AFX_S_Refraction {
    long b_Prepare();
};

struct K3D_renderer {
    void EndObject();
};

struct K3D_renderer_WiiGlow : K3D_renderer {
    void StartObject();
    void EndObject();
    void RedrawElement(unsigned long id, K3D_material_atomic* mat);
    void DrawElementWithGlowTexture(unsigned long id, K3D_material_atomic* mat, K3D_material_template* tmpl);
    void DrawElement(unsigned long id, K3D_material_atomic* mat);
    long u32_PrepareGlow();
    void GlowViewport();
};

struct K3D_renderer_WiiRefraction {
    void StartObject();
    void RenderPass(K3D_RenderList* list);
    void DrawElement(unsigned long id, K3D_material_atomic* mat);
    long u32_PrepareRefractionElement(float f);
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

extern "C" {
void fn_8033FC30(long, long, unsigned long);
void fn_8033FBF0(long, long, long, long, long);
void fn_8033FB30(long, long, long);
void fn_8033D240(long);
void fn_80340080(void*);
void fn_80340370(long);
void fn_803403A0(long);
void fn_80340410(unsigned long);
void fn_80267E68();
void fn_80006778(long, float, float, float, float);
float fn_8027FF98(void*);
float fn_8027FF90(void*);
void fn_8020A71C(void*, void*);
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

void WGL_ComputeViewportFrom2DBV(WGL_tt_2DBV* bv, WGL_tt_Viewport* vp, float f);
void AFX_SaveRS(WGL_HW_States* s);
void AFX_RestoreRS(WGL_HW_States* s);

// ---- K3D_S::RSFogged(unsigned long): fog range from lbl_8054E218 ----
// NONMATCHING: 97.5% float branch layout and constant reuse differ
void K3D_S::RSFogged(unsigned long on) {
    if (on != 0) {
        float* p = lbl_8054E218;
        long mode = 2;
        float d = p[2] - p[1];
        if (d > 0.0f) mode = 0;
        float a = fn_8027FF98(lbl_8054E194);
        float b = fn_8027FF90(lbl_8054E194);
        fn_80006778(mode, p[1], p[2], b, a);
    } else {
        fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}

// ---- per-object slot helper: flush of state through the object at slot idx ----
// NONMATCHING: 83.7% slot index compare and vtable-call register order
extern "C" void fn_8020B7C8(char* self) {
    unsigned long idx = FLD(unsigned long, self, 0x5c);
    if (idx != 0xffffffffu) {
        void* o = FLD(void*, lbl_8054E178, 0x1AFBC + idx * 4);
        if (VCL0(o, 6) != 0) {
            if (lbl_8054D1F0 != 0) VCV0(self, 18);
        }
    }
}

extern "C" long fn_8020B850() {
    return 1;
}

// ---- K3D_renderer_WiiGlow ----
// NONMATCHING: 93.1% target has dead self-compare branches (not reproduced); slot register order
void K3D_renderer_WiiGlow::StartObject() {
    unsigned long on = 0;
    if ((FLD(unsigned long, lbl_8054E178, 0x418) & 0x10) != 0 && FLD(long, lbl_8054E178, 0x5bc) != 0) on = 1;
    lbl_8054E178->RSFogged(on);
    unsigned long c;
    unsigned long b;
    char* st;
    long a;
    st = (char*)lbl_8054E1C8;
    a = FLD(long, st, 0x1e8);
    c = FLD(unsigned long, st, 0x1f0);
    b = FLD(unsigned long, st, 0x1ec);
    if (a != 0 || c != c || b != b || FLD(long, st, 0) != 0) {
        fn_8033FC30(0, b, c);
        FLD(long, st, 0x1e8) = 0;
        FLD(unsigned long, st, 0x1ec) = b;
        FLD(unsigned long, st, 0x1f0) = c;
    }
    FLD(long, lbl_8054E178, 0x4d8) = 0;
    if (FLD(long, lbl_8054E178, 0x430) != 0) fn_80267E68();
    if (FLD(long, this, 0xb0) == 0) {
        FLD(long, this, 0xb4) = 0;
        fn_8020B588(this);
    }
}

extern "C" void fn_8020B7C8(char* self);

void K3D_renderer_WiiGlow::EndObject() {
    K3D_renderer::EndObject();
    if (FLD(long, this, 0xb0) == 0) fn_8020B7C8((char*)this);
}

// NONMATCHING: 86.1% loop-body register allocation
void K3D_renderer_WiiGlow::RedrawElement(unsigned long id, K3D_material_atomic* mat) {
    if (mat == 0) return;
    for (unsigned long i = 0, off = 0; i < FLD(unsigned short, mat, 2); i++, off += 4) {
        char* e = *(char**)((char*)FLD(void*, mat, 0xc) + off);
        if (e != 0 && (FLD(unsigned long, e, 4) & 1) == 0 && (FLD(unsigned long, e, 0x14) & 0x20) == 0) {
            FLD(unsigned long, lbl_8054E178, 0x424) = FLD(unsigned long, lbl_8054E178, 0x420);
            fn_8029B568(lbl_8054E178, mat);
            VCV0(e, 7);
            fn_8029B41C(lbl_8054E178, id);
        }
    }
}

// NONMATCHING: 91.8% register allocation of id/template
void K3D_renderer_WiiGlow::DrawElementWithGlowTexture(unsigned long id, K3D_material_atomic* mat, K3D_material_template* tmpl) {
    FLD(unsigned long, lbl_8054E178, 0x424) = FLD(unsigned long, lbl_8054E178, 0x420);
    fn_8029B568(lbl_8054E178, mat);
    VCV0(tmpl, 7);
    fn_8029B41C(lbl_8054E178, id);
}

// NONMATCHING: 89.0% loop body register allocation and vtable-call layout
void K3D_renderer_WiiGlow::DrawElement(unsigned long id, K3D_material_atomic* mat) {
    unsigned long idx = FLD(unsigned long, this, 0x5c);
    if (idx == 0xffffffffu) return;
    void* o = FLD(void*, lbl_8054E178, 0x1AFBC + idx * 4);
    if (VCL0(o, 6) == 0) return;
    if (mat == 0) return;
    unsigned long n = FLD(unsigned short, mat, 2);
    for (unsigned long i = 0; i < n; i++) {
        char* e = ((char**)FLD(void*, mat, 0xc))[i];
        if (e == 0) continue;
        if (FLD(unsigned long, e, 4) & 1) continue;
        if ((FLD(unsigned long, e, 0x14) & 0x20) == 0) continue;
        FLD(long, this, 0xb4) = 1;
        char* sub = FLD(char*, e, 0x20);
        if (FLD(unsigned long, sub, 4) & 0x80000000u) {
            VCUP(this, 16)(this, id, mat);
        } else {
            VCUP(this, 15)(this, id, mat);
        }
        return;
    }
}

// NONMATCHING: 90.3% viewport/clamp block layout
long K3D_renderer_WiiGlow::u32_PrepareGlow() {
    long ok = 0;
    if (FLD(long, lbl_8054E178, 0x1AFB4) == 0) return -1;
    unsigned long idx = lbl_8054E178->AFX_u32_PerObjectGetTypeIdx(6);
    if (idx == 0xffffffffu) {
        if (lbl_8054E178->AFX_b_PerObjectInit(6) == 0) return -1;
        idx = FLD(unsigned long, lbl_8054E178, 0x1AFD4);
        FLD(unsigned long, lbl_8054E178, 0x1AFD4) = idx + 1;
    }
    void* obj = FLD(void*, lbl_8054E178, 0x1AFBC + idx * 4);
    FLD(unsigned long, obj, 0x10) = FLD(unsigned long, lbl_8054E178, 0x5c0);
    FLD(unsigned long, obj, 0x14) = FLD(unsigned long, lbl_8054E178, 0x5c4);
    char bv[0x20];
    unsigned short vp[4];
    if (FLD(long, this, 0xb0) == 0) {
        fn_8020DD54(bv);
        WGL_ComputeViewportFrom2DBV((WGL_tt_2DBV*)bv, (WGL_tt_Viewport*)vp, FLD(float, this, 0x54));
    } else {
        vp[0] = (unsigned short)FLD(unsigned long, lbl_8054E178, 0x5c8);
        vp[1] = (unsigned short)FLD(unsigned long, lbl_8054E178, 0x5cc);
        vp[2] = (unsigned short)FLD(unsigned long, lbl_8054E178, 0x5c0);
        vp[3] = (unsigned short)FLD(unsigned long, lbl_8054E178, 0x5c4);
    }
    fn_80291B40(obj, vp[0], vp[1], vp[2], vp[3]);
    fn_80291B54(obj, FLD(float, this, 0x54));
    fn_80291B88(obj, FLD(float, this, 0x58));
    VCV0(obj, 7);
    if (VCL0(obj, 6) != 0) {
        ok = ((AFX_S_Glow*)obj)->b_Prepare();
    }
    if (ok == 0) return -1;
    return (long)idx;
}

extern "C" long fn_8020BC78(char* self) {
    return FLD(long, self, 0x30);
}

// NONMATCHING: 48.1% target inlines the state-block copy field by field (about 400 bytes); AFX_SaveRS is called instead
void K3D_renderer_WiiGlow::GlowViewport() {
    void* obj = FLD(void*, lbl_8054E178, 0x1AFBC + FLD(unsigned long, this, 0x5c) * 4);
    WGL_HW_States saved;
    AFX_SaveRS(&saved);
    char* st = (char*)lbl_8054E1C8;
    if (FLD(long, st, 0xac) != 0 || FLD(long, st, 0) != 0) {
        FLD(long, st, 0xac) = 0;
        fn_8033D240(0);
    }
    st = (char*)lbl_8054E1C8;
    if (FLD(unsigned char, st, 0x130) != 1 || FLD(long, st, 0) != 0) {
        fn_80340370(1);
        FLD(unsigned char, st, 0x130) = 1;
    }
    if (FLD(unsigned char, st, 0x131) != 0 || FLD(long, st, 0) != 0) {
        fn_803403A0(0);
        FLD(unsigned char, st, 0x131) = 0;
    }
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    if (FLD(long, st, 0x84) != 7 || FLD(unsigned char, st, 0x88) != 0 || FLD(long, st, 0x8c) != 1 ||
        FLD(long, st, 0x90) != 7 || FLD(unsigned char, st, 0x94) != 0 || FLD(long, st, 0) != 0) {
        fn_8033FBF0(7, 0, 1, 7, 0);
        FLD(long, st, 0x84) = 7;
        FLD(unsigned char, st, 0x88) = 0;
        FLD(long, st, 0x8c) = 1;
        FLD(long, st, 0x90) = 7;
        FLD(unsigned char, st, 0x94) = 0;
    }
    if (FLD(unsigned char, st, 0x95) != 0 || FLD(long, st, 0) != 0) {
        FLD(unsigned char, st, 0x95) = 0;
        fn_80340410(0);
    }
    if (FLD(long, this, 0xb0) != 0 || FLD(long, this, 0xb4) != 0) {
        VCV0(obj, 3);
    } else {
        ((AFX_S_Glow*)obj)->ApplyNoBlur();
    }
    GXSetProjection((char*)lbl_8054E178 + 0x1AF18, 0);
    GXLoadPosMtxImm((char*)lbl_8054E178 + 0x1AF58, 0);
    saved.Apply(1);
    unsigned long v = FLD(unsigned long, lbl_8054E178, 0x1AE0C);
    unsigned long a = v;
    st = (char*)lbl_8054E1C8;
    if (FLD(unsigned long, st, 0x1d4) != v || FLD(long, st, 0) != 0) {
        unsigned long b = v;
        fn_80340080(&b);
        fn_8020A71C((char*)st + 0x1d4, &a);
    }
    lbl_8054E178->RSFogged(FLD(unsigned long, lbl_8054E178, 0x5bc));
}

// Deleting destructor (vptr store, virtual slot 6, state flush, optional heap free).
// NONMATCHING: 94.5% deleting-dtor flag handling layout
extern "C" void* __dt__20K3D_renderer_WiiGlowFv(char* self, short del) {
    if (self != 0) {
        *(void**)self = __vt__20K3D_renderer_WiiGlow;
        VCV0(self, 6);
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

// NONMATCHING: 91.8% target has dead self-compare branches (not reproduced)
void K3D_renderer_WiiRefraction::StartObject() {
    unsigned long on = 0;
    if ((FLD(unsigned long, lbl_8054E178, 0x418) & 0x10) != 0 && FLD(long, lbl_8054E178, 0x5bc) != 0) on = 1;
    lbl_8054E178->RSFogged(on);
    unsigned long c;
    unsigned long b;
    char* st;
    long a;
    st = (char*)lbl_8054E1C8;
    a = FLD(long, st, 0x1e8);
    c = FLD(unsigned long, st, 0x1f0);
    b = FLD(unsigned long, st, 0x1ec);
    if (a != 0 || c != c || b != b || FLD(long, st, 0) != 0) {
        fn_8033FC30(0, b, c);
        FLD(long, st, 0x1e8) = 0;
        FLD(unsigned long, st, 0x1ec) = b;
        FLD(unsigned long, st, 0x1f0) = c;
    }
    FLD(long, lbl_8054E178, 0x4d8) = 0;
    if (FLD(long, lbl_8054E178, 0x430) != 0) fn_80267E68();
}

extern "C" void fn_8020C248() {
}

void K3D_renderer_WiiRefraction::RenderPass(K3D_RenderList* list) {
    FLD(unsigned long, lbl_8054E178, 0x41c) |= 0x100;
    fn_8020F3C8(this, list);
    FLD(unsigned long, lbl_8054E178, 0x41c) &= ~0x100ul;
}

// NONMATCHING: 81.1% loop body register allocation and extra reload
void K3D_renderer_WiiRefraction::DrawElement(unsigned long id, K3D_material_atomic* mat) {
    if (mat == 0) return;
    unsigned long n = FLD(unsigned short, mat, 2);
    for (unsigned long i = 0; i < n; i++) {
        char* e = ((char**)FLD(void*, mat, 0xc))[i];
        if (e != 0 && (FLD(unsigned long, e, 4) & 1) == 0 && (FLD(unsigned long, e, 0x14) & 0x04000010) != 0) {
            float f = FLD(float, e, 0x110);
            long idx = this->u32_PrepareRefractionElement(f);
            if (idx == -1) return;
            FLD(unsigned long, lbl_8054E178, 0x424) = FLD(unsigned long, lbl_8054E178, 0x420);
            fn_8029B568(lbl_8054E178, mat);
            VCV0(e, 7);
            fn_8029B41C(lbl_8054E178, id);
            fn_8020C3A4();
            VCV0(e, 8);
            if (lbl_8054D1F8 != 0) this->RefracElement((unsigned long)idx);
        }
    }
}

// NONMATCHING: 88.3% loop register numbering
extern "C" void fn_8020C3A4() {
    if (lbl_8054E080 != 0) {
        unsigned long off = 0;
        for (unsigned long i = 0; i < 0x10; i++) {
            char* st = (char*)lbl_8054E1C8;
            if (FLD(long, st, 0xb0 + off) != 0 || FLD(long, st, 0xf0 + off) != 0 || FLD(long, st, 0) != 0) {
                FLD(long, st, 0xb0 + off) = 0;
                FLD(long, st, 0xf0 + off) = 0;
                fn_8033FB30((long)i, FLD(long, st, 0xb0 + off), FLD(long, st, 0xf0 + off));
            }
            off += 4;
        }
        lbl_8054E080 = 0;
    }
}

// NONMATCHING: 79.4% viewport clamp and projection argument order
long K3D_renderer_WiiRefraction::u32_PrepareRefractionElement(float f) {
    long ok = 0;
    if (FLD(long, lbl_8054E178, 0x1AFB4) == 0) return -1;
    unsigned long idx = lbl_8054E178->AFX_u32_PerObjectGetTypeIdx(8);
    if (idx == 0xffffffffu) {
        if (lbl_8054E178->AFX_b_PerObjectInit(8) == 0) return -1;
        idx = FLD(unsigned long, lbl_8054E178, 0x1AFD4);
        FLD(unsigned long, lbl_8054E178, 0x1AFD4) = idx + 1;
    }
    void* obj = FLD(void*, lbl_8054E178, 0x1AFBC + idx * 4);
    FLD(unsigned long, obj, 0x10) = FLD(unsigned long, lbl_8054E178, 0x870);
    FLD(unsigned long, obj, 0x14) = FLD(unsigned long, lbl_8054E178, 0x874);
    char bv[0x20];
    unsigned short vp[4];
    fn_8020DD54(bv);
    WGL_ComputeViewportFrom2DBV((WGL_tt_2DBV*)bv, (WGL_tt_Viewport*)vp, 0.0f);
    unsigned short x = (unsigned short)(vp[0] >= 2 ? vp[0] - 2 : 0);
    unsigned short y = (unsigned short)(vp[1] >= 2 ? vp[1] - 2 : 0);
    fn_80291DEC(obj, x, y, (unsigned short)(vp[2] + 4), (unsigned short)(vp[3] + 4), f);
    VCV0(obj, 7);
    if (VCL0(obj, 6) != 0) {
        ok = ((AFX_S_Refraction*)obj)->b_Prepare();
    }
    if (ok == 0) return -1;
    return (long)idx;
}

// NONMATCHING: 95.7% register allocation of saved state
void K3D_renderer_WiiRefraction::RefracElement(unsigned long idx) {
    void* obj = FLD(void*, lbl_8054E178, 0x1AFBC + idx * 4);
    WGL_HW_States saved;
    AFX_SaveRS(&saved);
    char* st = (char*)lbl_8054E1C8;
    if (FLD(long, st, 0xac) != 0 || FLD(long, st, 0) != 0) {
        FLD(long, st, 0xac) = 0;
        fn_8033D240(0);
    }
    st = (char*)lbl_8054E1C8;
    if (FLD(unsigned char, st, 0x130) != 1 || FLD(long, st, 0) != 0) {
        fn_80340370(1);
        FLD(unsigned char, st, 0x130) = 1;
    }
    st = (char*)lbl_8054E1C8;
    if (FLD(unsigned char, st, 0x131) != 0 || FLD(long, st, 0) != 0) {
        fn_803403A0(0);
        FLD(unsigned char, st, 0x131) = 0;
    }
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    st = (char*)lbl_8054E1C8;
    if (FLD(long, st, 0x84) != 7 || FLD(unsigned char, st, 0x88) != 0 || FLD(long, st, 0x8c) != 1 ||
        FLD(long, st, 0x90) != 7 || FLD(unsigned char, st, 0x94) != 0 || FLD(long, st, 0) != 0) {
        fn_8033FBF0(7, 0, 1, 7, 0);
        FLD(long, st, 0x84) = 7;
        FLD(unsigned char, st, 0x88) = 0;
        FLD(long, st, 0x8c) = 1;
        FLD(long, st, 0x90) = 7;
        FLD(unsigned char, st, 0x94) = 0;
    }
    st = (char*)lbl_8054E1C8;
    if (FLD(unsigned char, st, 0x95) != 0 || FLD(long, st, 0) != 0) {
        FLD(unsigned char, st, 0x95) = 0;
        fn_80340410(0);
    }
    VCV0(obj, 3);
    GXSetProjection((char*)lbl_8054E178 + 0x1AF18, 0);
    GXLoadPosMtxImm((char*)lbl_8054E178 + 0x1AF58, 0);
    AFX_RestoreRS(&saved);
}

// ---- WGL_HW_States save / restore (render-state block <-> saved copy) ----
// NONMATCHING: 4.7% target copies the state block field by field (552 bytes); word-copy loop here
void AFX_SaveRS(WGL_HW_States* s) {
    unsigned long* d = (unsigned long*)s;
    unsigned long* src = (unsigned long*)lbl_8054E1C8;
    for (long i = 0; i < 0x7f; i++) d[i] = src[i];
}

// NONMATCHING: 94.4% frame layout of the two temporaries
void AFX_RestoreRS(WGL_HW_States* s) {
    s->Apply(1);
    char* st = (char*)lbl_8054E1C8;
    unsigned long a = FLD(unsigned long, lbl_8054E178, 0x1AE0C);
    if (FLD(unsigned long, st, 0x1d4) != a || FLD(long, st, 0) != 0) {
        unsigned long b = a;
        fn_80340080(&b);
        fn_8020A71C((char*)st + 0x1d4, &a);
    }
    lbl_8054E178->RSFogged(FLD(unsigned long, lbl_8054E178, 0x5bc));
}
