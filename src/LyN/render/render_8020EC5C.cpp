// K3D renderer base, occlusion silhouette renderer and visibility-manager frustum planes at 0x8020EC5C-0x8020F728
// (part of the renderer TU).
// K3D_S (render root) = lbl_8054E178: +0x41C render flags, +0x870/+0x874 viewport words, +0x1AF18 projection matrix,
// +0x1AF58 position matrix, +0x1AFB4 init flag, +0x1AFBC per-object slot table, +0x1AFD4 slot counter.
// lbl_8054E1C8 = render-state block (WGL_HW_States layout).
#include "LyN/lyn.h"

struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };     // 16 bytes: normal + distance
struct WGL_tt_2DBV_ { float minX, minY, maxX, maxY; };
struct WGL_tt_Viewport_ { unsigned short x, y, w, h; };
struct WGL_HW_States { unsigned char w[0x200]; };   // 0x200: the EndObject frame leaves exactly 0x200 bytes
struct K3D_material_atomic;
struct K3D_RenderList;
struct K3D_VisualInstance { char p0[0xc4]; unsigned long mask; };

struct K3D_S {
    unsigned long AFX_u32_PerObjectGetTypeIdx(unsigned long slot);
    long AFX_b_PerObjectInit(unsigned long slot);
};

struct AFX_S_OcclusionSilhouette {
    char p00[0x10];
    unsigned long f10;
    unsigned long f14;
    char p18[0x1c];
    long f34;
    void Apply();
};

extern K3D_S* lbl_8054E178;
extern void* lbl_8054E1C8;
extern char lbl_804A807C[0x480];
extern char lbl_8045EE58[];
extern char __vt__32K3D_renderer_OcclusionSilhouette[];
extern char __vt__30K3D_renderer_WiiRefractionOnce[];
extern float lbl_8054F060;      // 0.0f

extern "C" void* fn_80076B78(unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* __ct__18K3D_renderer_BasicFv(void* self);
extern "C" void* __dt__18K3D_renderer_BasicFv(void* self, short del);
extern "C" void StartObject__18K3D_renderer_BasicFv(void* self);
extern "C" void EndObject__12K3D_rendererFv(void* self);
extern "C" void* __ct__30K3D_renderer_BasicTransparencyFv(void* self);
extern "C" void* __ct__23K3D_renderer_FillShadowFv(void* self);
extern "C" void* __ct__24K3D_renderer_ApplyShadowFv(void* self);
extern "C" void* __ct__20K3D_renderer_WiiGlowFv(void* self);
extern "C" void* __ct__21K3D_renderer_WiiWaterFv(void* self);
extern "C" void* __ct__26K3D_renderer_WiiRefractionFv(void* self);
extern "C" void* __ct__32K3D_renderer_OcclusionSilhouetteFv(void* self);
extern "C" void* fn_80217728(void* self);
extern "C" void fn_8006A830(void* sub, unsigned char* init, const char* name);   // feature flag init
struct F4Byte_ { unsigned char v; char pad[3]; };   // flag default, passed by address in a 4-byte slot
extern "C" void fn_8020DD54(WGL_tt_2DBV_* bv);
extern "C" void fn_802920E4(void* obj, unsigned short x, unsigned short y, unsigned short w, unsigned short h);
extern "C" void fn_802836B0(void* k3d, void* list);
extern "C" void fn_8029B41C(void* k3d, unsigned long id);
extern "C" void fn_803403A0(long v);
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float s);
extern "C" void AFX_SaveRS__FP13WGL_HW_States(void* rs);
extern "C" void AFX_RestoreRS__FP13WGL_HW_States(void* rs);
extern "C" void GXSetProjection(void* mtx, unsigned long type);
extern "C" void GXLoadPosMtxImm(void* mtx, unsigned long id);
extern "C" void CameraLinearDepthBias__3K3DFf(void* k3d, float f);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void WGL_ComputeViewportFrom2DBV(WGL_tt_2DBV_* bv, WGL_tt_Viewport_* vp, float f);
void MTH_PlaneNormalyzeEqual(MTH_tt_Plane* p);
extern "C" void* fn_8020F354(void* self, short del);
extern "C" void fn_8020F3C8(void* self, void* list);

// Virtual dispatch view of a renderer: slot i is at vtable offset 8 + 4*i.
// 0 (0x08) deleting dtor, 4 (0x18) Destroy, 6 (0x20) render-list pass hook, 7 (0x24) post-pass hook,
// 12 (0x38) per-material draw.
struct K3D_rendererV {
    virtual void Delete(long flags);    // deleting destructor
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Destroy();
    virtual void v5();
    virtual void PassBegin(void* list);
    virtual void PassEnd();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void DrawMaterial(K3D_material_atomic* mat, void* tmpl);
};

// ---------------------------------------------------------------------------------------------------------------
extern "C" long fn_8020EC5C() { return 1; }        // b_InitHlsl (occlusion silhouette)
extern "C" void fn_8020EC64() { }                  // PrepareObject

inline AFX_S_OcclusionSilhouette* OS_AFX(unsigned long idx) {
    return *(AFX_S_OcclusionSilhouette**)((char*)lbl_8054E178 + 0x1AFBC + idx * 4);
}

struct K3D_renderer_OcclusionSilhouette {
    void StartObject();
    void EndObject();
};

void K3D_renderer_OcclusionSilhouette::StartObject() {
    StartObject__18K3D_renderer_BasicFv(this);
    if (*(long*)((char*)lbl_8054E178 + 0x1AFB4) == 0) return;
    unsigned long idx = lbl_8054E178->AFX_u32_PerObjectGetTypeIdx(12);
    if (idx == 0xffffffff) {
        if (lbl_8054E178->AFX_b_PerObjectInit(12) == 0) return;
        idx = (*(unsigned long*)((char*)lbl_8054E178 + 0x1AFD4))++;
    }
    AFX_S_OcclusionSilhouette* o = OS_AFX(idx);
    o->f10 = *(unsigned long*)((char*)lbl_8054E178 + 0x870);
    o->f14 = *(unsigned long*)((char*)lbl_8054E178 + 0x874);
    WGL_tt_2DBV_ bv;
    WGL_tt_Viewport_ vp;
    fn_8020DD54(&bv);
    WGL_ComputeViewportFrom2DBV(&bv, &vp, 0.0f);
    AFX_S_OcclusionSilhouette* obj = OS_AFX(idx);
    fn_802920E4(obj, vp.x >= 2 ? vp.x - 2 : 0, vp.y >= 2 ? vp.y - 2 : 0, vp.w + 4, vp.h + 4);
    WGL_HW_States rs;
    AFX_SaveRS__FP13WGL_HW_States(&rs);
    obj->f34 = 0;
    obj->Apply();
    GXSetProjection((char*)lbl_8054E178 + 0x1AF18, 0);
    GXLoadPosMtxImm((char*)lbl_8054E178 + 0x1AF58, 0);
    AFX_RestoreRS__FP13WGL_HW_States(&rs);
    unsigned char* st = (unsigned char*)lbl_8054E1C8;
    if (!(st[0x131] == 1 && *(long*)st == 0)) {
        fn_803403A0(1);
        st[0x131] = 1;
    }
}

void K3D_renderer_OcclusionSilhouette::EndObject() {
    EndObject__12K3D_rendererFv(this);
    unsigned long idx = lbl_8054E178->AFX_u32_PerObjectGetTypeIdx(12);
    if (idx == 0xffffffff) return;
    AFX_S_OcclusionSilhouette* obj = OS_AFX(idx);
    WGL_HW_States rs;
    AFX_SaveRS__FP13WGL_HW_States(&rs);
    obj->f34 = 1;
    obj->Apply();
    GXSetProjection((char*)lbl_8054E178 + 0x1AF18, 0);
    GXLoadPosMtxImm((char*)lbl_8054E178 + 0x1AF58, 0);
    AFX_RestoreRS__FP13WGL_HW_States(&rs);
}

extern "C" void* __dt__32K3D_renderer_OcclusionSilhouetteFv(void* self, short del) {
    if (self) {
        *(void***)self = (void**)__vt__32K3D_renderer_OcclusionSilhouette;
        ((K3D_rendererV*)self)->Destroy();
        __dt__18K3D_renderer_BasicFv(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---------------------------------------------------------------------------------------------------------------
struct K3D {
    char p0[0x104];
    void* r104;
    void* r108;
    void* r10c;
    void* r110;
    void* r114;
    void* r118;
    void* r11c;
    void* r120;
    void* r124;
    void* r128;
    void* r12c;
    long Renderer_b_Create();
    void Renderer_Destroy();
};

#define K3D_DeleteObj(p) (((K3D_rendererV*)(p))->Delete(1))

long K3D::Renderer_b_Create() {
    void* p = fn_80076B78(0x50);
    if (p) p = __ct__18K3D_renderer_BasicFv(p);
    r108 = p;
    p = fn_80076B78(0x74);
    if (p) p = __ct__30K3D_renderer_BasicTransparencyFv(p);
    r10c = p;
    p = fn_80076B78(0x4c);
    if (p) p = __ct__23K3D_renderer_FillShadowFv(p);
    r110 = p;
    p = fn_80076B78(0x78);
    if (p) p = __ct__24K3D_renderer_ApplyShadowFv(p);
    r114 = p;
    p = fn_80076B78(0xb8);
    if (p) p = __ct__20K3D_renderer_WiiGlowFv(p);
    r118 = p;
    p = fn_80076B78(0x6c);
    if (p) p = __ct__21K3D_renderer_WiiWaterFv(p);
    r11c = p;
    p = fn_80076B78(0x54);
    if (p) p = __ct__26K3D_renderer_WiiRefractionFv(p);
    r120 = p;
    p = fn_80076B78(0x58);
    if (p) {
        __ct__26K3D_renderer_WiiRefractionFv(p);
        *(void***)p = (void**)__vt__30K3D_renderer_WiiRefractionOnce;
    }
    r124 = p;
    p = fn_80076B78(0x54);
    if (p) p = __ct__32K3D_renderer_OcclusionSilhouetteFv(p);
    r128 = p;
    p = fn_80076B78(0x68);
    if (p) p = fn_80217728(p);
    r12c = p;
    r104 = r108;
    return 1;
}

void K3D::Renderer_Destroy() {
    void* p;
    if (r10c) K3D_DeleteObj(r10c);
    p = r110; r10c = 0; if (p) K3D_DeleteObj(p);
    p = r114; r110 = 0; if (p) K3D_DeleteObj(p);
    p = r118; r114 = 0; if (p) K3D_DeleteObj(p);
    p = r11c; r118 = 0; if (p) K3D_DeleteObj(p);
    p = r120; r11c = 0; if (p) K3D_DeleteObj(p);
    p = r124; r120 = 0; if (p) K3D_DeleteObj(p);
    p = r128; r124 = 0; if (p) K3D_DeleteObj(p);
    p = r12c; r128 = 0; if (p) K3D_DeleteObj(p);
    p = r108; r12c = 0; if (p) K3D_DeleteObj(p);
    r108 = 0;
}

extern "C" void* fn_8020F354(void* self, short del);

extern "C" void* fn_8020F210(void* self, short del) {
    if (self) {
        fn_8020F354(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---------------------------------------------------------------------------------------------------------------
struct K3D_renderer {
    void* vptr;
    unsigned long f04;
    unsigned long f08;
    unsigned long f0c;
    unsigned long f10;
    long f14;
    unsigned long f18;
    unsigned long f1c;
    unsigned char f20;
    unsigned long f24;
    char p28[0x18];
    unsigned long f40;
    unsigned char f44;
    void StartGlobals();
    long b_CanRender(const K3D_VisualInstance* inst) const;
    void DrawElement(unsigned long id, K3D_material_atomic* mat);
    void EndObject();
};

// Feature flags USE_* (pooled string literals: one lis/addi base, then +0x10, +0x1c ...).
#pragma pool_data on
extern "C" void* __ct__12K3D_rendererFUl(void* self, unsigned long mask) {
    K3D_renderer* s = (K3D_renderer*)self;
    s->vptr = (void**)lbl_8045EE58;
    s->f04 = 0;
    s->f08 = 1;
    s->f0c = 1;
    s->f10 = 0;
    s->f14 = -1;
    s->f18 = 0;
    s->f1c = 1;
    s->f20 = 0xff;
    s->f24 = 0;
    F4Byte_ t0, t1, t2, t3, t4;
    t0.v = 0xfe;
    fn_8006A830(&s->p28[0], &t0.v, "USE_INSTANCING");
    t1.v = 0xfe;
    fn_8006A830(&s->p28[4], &t1.v, "USE_RLI1");
    t2.v = 0xfe;
    fn_8006A830(&s->p28[8], &t2.v, "USE_RLI2");
    t3.v = 0xfe;
    fn_8006A830(&s->p28[12], &t3.v, "USE_GEOM0");
    t4.v = 0xfe;
    fn_8006A830(&s->p28[16], &t4.v, "USE_GEOM1");
    s->f40 = mask;
    s->f44 = 0;
    return self;
}
#pragma pool_data reset

extern "C" void* fn_8020F354(void* self, short del) {
    if (self) {
        *(void***)self = (void**)lbl_8045EE58;
        ((K3D_rendererV*)self)->Destroy();
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_8020F3C4() { }                  // K3D_renderer::Destroy (empty)

extern "C" void fn_8020F3C8(void* self, void* list) {
    *(void**)((char*)lbl_8054E178 + 0x104) = self;
    ((K3D_rendererV*)self)->PassBegin(list);
    fn_802836B0(lbl_8054E178, list);
    ((K3D_rendererV*)self)->PassEnd();
}

void K3D_renderer::StartGlobals() {
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x41c) & 0x100000) f08 |= 0x80000;
    else f08 &= ~0x80000u;
    f10 &= ~2u;
}

extern "C" void fn_8020F46C() { }                  // RestoreGlobals (empty)
extern "C" void fn_8020F470() { }                  // StartLevel (empty)

long K3D_renderer::b_CanRender(const K3D_VisualInstance* inst) const {
    unsigned long m = inst->mask;
    if ((f08 & m) != f08 || (m & f0c) == 0 || (m & f10) != 0) return 0;
    return 1;
}

void K3D_renderer::DrawElement(unsigned long id, K3D_material_atomic* mat) {
    void* a = *(void**)((char*)mat + 0xc);
    void* b = *(void**)a;
    unsigned long fl = *(unsigned long*)((char*)b + 4);
    if (fl & 1) return;
    ((K3D_rendererV*)this)->DrawMaterial(mat, b);
    fn_8029B41C(lbl_8054E178, id);
}

void K3D_renderer::EndObject() {
    CameraLinearDepthBias__3K3DFf(lbl_8054E178, lbl_8054F060);
}

extern "C" long fn_8020F528() { return 1; }        // b_Init (empty, returns 1)

// ---------------------------------------------------------------------------------------------------------------
struct K3D_VisibilityManager {
    void GetFrustumPlaneLeft(const MTH_tt_Matrix44* m, MTH_tt_Plane* out);
    void GetFrustumPlaneRight(const MTH_tt_Matrix44* m, MTH_tt_Plane* out);
    void GetFrustumPlaneTop(const MTH_tt_Matrix44* m, MTH_tt_Plane* out);
    void GetFrustumPlaneBottom(const MTH_tt_Matrix44* m, MTH_tt_Plane* out);
    void GetFrustumPlaneNear(const MTH_tt_Matrix44* m, MTH_tt_Plane* out);
};

#define MF(m, off) (*(const float*)((const char*)(m) + (off)))

void K3D_VisibilityManager::GetFrustumPlaneLeft(const MTH_tt_Matrix44* m, MTH_tt_Plane* out) {
    out->n.x = -(MF(m, 0xc) + MF(m, 0x0));
    out->n.y = -(MF(m, 0x1c) + MF(m, 0x10));
    out->n.z = -(MF(m, 0x2c) + MF(m, 0x20));
    out->d = -(MF(m, 0x3c) + MF(m, 0x30));
    MTH_PlaneNormalyzeEqual(out);
}

void MTH_PlaneNormalyzeEqual(MTH_tt_Plane* p) {
    float inv = 1.0f / PSVECMag(&p->n);
    fn_800865BC(&p->n, inv);
    p->d *= inv;
}

void K3D_VisibilityManager::GetFrustumPlaneRight(const MTH_tt_Matrix44* m, MTH_tt_Plane* out) {
    out->n.x = -(MF(m, 0xc) - MF(m, 0x0));
    out->n.y = -(MF(m, 0x1c) - MF(m, 0x10));
    out->n.z = -(MF(m, 0x2c) - MF(m, 0x20));
    out->d = -(MF(m, 0x3c) - MF(m, 0x30));
    MTH_PlaneNormalyzeEqual(out);
}

void K3D_VisibilityManager::GetFrustumPlaneTop(const MTH_tt_Matrix44* m, MTH_tt_Plane* out) {
    out->n.x = -(MF(m, 0xc) - MF(m, 0x4));
    out->n.y = -(MF(m, 0x1c) - MF(m, 0x14));
    out->n.z = -(MF(m, 0x2c) - MF(m, 0x24));
    out->d = -(MF(m, 0x3c) - MF(m, 0x34));
    MTH_PlaneNormalyzeEqual(out);
}

void K3D_VisibilityManager::GetFrustumPlaneBottom(const MTH_tt_Matrix44* m, MTH_tt_Plane* out) {
    out->n.x = -(MF(m, 0xc) + MF(m, 0x4));
    out->n.y = -(MF(m, 0x1c) + MF(m, 0x14));
    out->n.z = -(MF(m, 0x2c) + MF(m, 0x24));
    out->d = -(MF(m, 0x3c) + MF(m, 0x34));
    MTH_PlaneNormalyzeEqual(out);
}

void K3D_VisibilityManager::GetFrustumPlaneNear(const MTH_tt_Matrix44* m, MTH_tt_Plane* out) {
    out->n.x = -MF(m, 0x8);
    out->n.y = -MF(m, 0x18);
    out->n.z = -MF(m, 0x28);
    out->d = -MF(m, 0x38);
    MTH_PlaneNormalyzeEqual(out);
}
