// K3D refraction and water renderers plus the WGL UV / depth-dark helpers, 0x8020CA78-0x8020EBE8
// (part of the renderer TU).
// lbl_8054E178 = K3D_S (render root): +0x41C render flags, +0x420/+0x424 feature flags, +0x430 current object,
// +0x440 view matrix pointer, +0x5BC fog state, +0x870/+0x874 viewport width/height, +0xD28 UV source,
// +0x1AF18 projection, +0x1AF58 position matrix, +0x1AF94 light-map desc pointer, +0x1AFB4 init flag,
// +0x1AFBC AFX_S slot table, +0x1AFD4 slot counter.
// lbl_8054E1C8 = render-state block (WGL_HW_States), +0x0 word, +0x1C4 dither flag, +0x1E8..0x1F0 z mode.
// Virtual calls go through local classes whose virtual slots sit at the binary's vtable offsets (8 + 4*index).
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

enum _GXTexCoordID { _GX_TEXCOORD_NONE = 0 };

struct K3D_RenderList { char p0[4]; void** items; unsigned long count; };
struct WGL_tt_2DBV_ { float xMin, xMax, yMin, yMax; };   // screen-space bounds
struct WGL_tt_Viewport_ { unsigned short x, y, w, h; };
struct AfxRefracParams { long a, b, c; unsigned short x, y, w, h; };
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

// Field-by-field copy of the render-state block (same layout and macro as render_8020B628.cpp: neither an
// inline function nor the implicit operator= gets inlined by this compiler, the target copies member-wise).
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

struct MTH_tt_TrMatrix;
struct K3D_material_atomic;
struct K3D_S {
    void SetWorldMatrix(const MTH_tt_TrMatrix* m);
    void RSFogged(unsigned long on);
    unsigned long AFX_u32_PerObjectGetTypeIdx(unsigned long slot);
    long AFX_b_PerObjectInit(unsigned long slot);
};
// Per-object AFX effect slot (K3D +0x1AFBC table). +0x10/+0x14 = screen width/height.
struct AFX_S_Water {
    virtual void v0();
    virtual void Render();         // vtable +0x0C
    virtual void v2();
    virtual void v3();
    virtual long b_IsValid();      // vtable +0x18
    virtual void Update();         // vtable +0x1C
    void RetrieveIndTexture();
    void RetrieveDiff();
    long b_Prepare();
};
struct K3D_renderer_WiiRefractionOnce {
    void DrawElement(unsigned long id, K3D_material_atomic* mat);
};

// Material element: +0x04 flags (bit 0 hidden), +0x14 flags (0x04000010 refraction, 0x00200000 water),
// +0x0A0 bit 31 = draw first, +0xF0/+0x100 refraction floats, +0x108 shininess block.
struct K3D_material_template {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Begin();          // vtable +0x1C
    virtual void End();            // vtable +0x20
    unsigned long flags;
    char p8[0xc];
    unsigned long flags14;
    char p18[0x88];
    unsigned long flagsA0;
    char pA4[0x4c];
    float f0F0;
    char pF4[0xc];
    float f100;
    char p104[4];
    unsigned char shin[0x10];
};
struct K3D_material_atomic {
    char p0[2];
    unsigned short count;          // 0x02
    char p4[8];
    K3D_material_template** elems; // 0x0C
};
// UV parameter block: word +0x00 (bit 2 = flag), mode +0x04, flags +0x05 (low nibble type, high nibble),
// +0x06 byte, count +0x07, items +0x08 (objects with a vptr at +0x0C).
struct K3D_material_tt_UVParams {
    unsigned long w00;
    unsigned char b04;
    unsigned char b05;
    unsigned char b06;
    unsigned char count;
    void* items[8];
};

// Per-object AFX slot of the render root (K3D +0x1AFBC table), re-read at each use.
#define K3D_AFX_SLOT(idx) (*(AFX_S_Water**)((char*)lbl_8054E178 + 0x1AFBC + (idx) * 4))

extern K3D_S* lbl_8054E178;
extern void* lbl_8054E1C8;
extern long lbl_8054E080;
extern char lbl_804A807C[0x480];
extern char __vt__26K3D_renderer_WiiRefraction[];
extern char __vt__21K3D_renderer_WiiWater[];
extern float lbl_8054F0DC;     // 0.5f
extern float lbl_8054DBB8;     // UV callback scale argument
extern float lbl_804C1530[16]; // 4x4 subsurface table

extern "C" void* fn_80076B78(unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8020F354(void* self, short del);
extern "C" void fn_8020F3C8(void* self, void* list);
extern "C" void fn_8020C3A4();
extern "C" void fn_802904E0(AfxRefracParams* prm);
extern "C" void fn_80290438(AfxRefracParams* prm);
extern "C" void fn_802905F0(AfxRefracParams* prm, float f);
extern "C" void AFX_Refract_End__FP15AfxRefracParams(AfxRefracParams* prm);
extern "C" long AFX_Refract_Start__FP15AfxRefracParamsb(AfxRefracParams* prm);
extern "C" void AFX_SaveRS__FP13WGL_HW_States(WGL_HW_States* rs);
extern "C" void AFX_RestoreRS__FP13WGL_HW_States(WGL_HW_States* rs);
extern "C" void fn_8029B568(void* k3d, void* mat);
extern "C" void fn_8029B41C(void* k3d, unsigned long id);
extern "C" long fn_80291F24(void* afx, void* a, void* b, unsigned short x, unsigned short y, unsigned short w,
                            unsigned short h);
extern "C" void fn_8033FC30(long en, long func, unsigned long upd);
extern "C" void fn_80267E68(void* k3d);
extern "C" void fn_80036CC0(void* dst, const void* src);             // copies 16 floats (a 4x4 matrix)
extern "C" void fn_80017540(void* out, float x, float y, float z);   // out = (x, y, z)
extern "C" void MTH_Matrix44SetIdentity__FP15MTH_tt_Matrix44(MTH_tt_Matrix44* m);
extern "C" void MTH_Matrix44Transp33__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(MTH_tt_Matrix44* dst,
                                                                          const MTH_tt_Matrix44* src);
extern "C" void MTH_Matrix44RealMul__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(
    MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
extern "C" float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const MTH_tt_Vector3* a,
                                                                             const MTH_tt_Vector3* b);
extern "C" long b_CopyGizmos2Matrix44__15K3D_GizmosArrayFUcP15MTH_tt_Matrix44(void* self, unsigned char idx,
                                                                            MTH_tt_Matrix44* m);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float s);
extern "C" void GXSetProjection(void* mtx, unsigned long type);
extern "C" void GXLoadPosMtxImm(void* mtx, unsigned long id);
extern "C" void GXLoadTexMtxImm(const void* mtx, unsigned long id, unsigned long type);
extern "C" void GXSetTexCoordGen2(unsigned long coord, unsigned long fn, unsigned long src, unsigned long mtx,
                                  unsigned long norm, unsigned long post);
extern "C" void GXSetDither(unsigned char on);
extern "C" void PSMTXIdentity(void* m);
extern "C" void PSMTXConcat(const void* a, const void* b, void* ab);
extern "C" void GXGetViewportv(float* vp);
extern "C" void GXGetProjectionv(float* pj);
extern "C" void PSMTXMultVec(const void* m, const MTH_tt_Vector3* src, MTH_tt_Vector3* dst);
extern "C" void fn_8033D240(unsigned long a);
extern "C" void fn_80340370(long a);
extern "C" void fn_803403A0(long a);
extern "C" void fn_80340410(long a);
extern "C" void fn_80340080(unsigned long* a);
extern "C" void fn_8020A71C(void* dst, unsigned long* src);
extern "C" void fn_80006778(unsigned long a, float b, float c, float d, float e);
extern "C" void fn_8033FBF0(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);
extern "C" void memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

void WGL_ComputeViewportFrom2DBV(WGL_tt_2DBV_* bv, WGL_tt_Viewport_* vp, float f);
extern "C" void fn_8020DD54(WGL_tt_2DBV_* bv);
long WGL_ComputeUVMtx(float (&m)[3][4], const K3D_material_tt_UVParams* p, float a, float b);
void WGL_ComputeUVPlanarMtx(const K3D_material_tt_UVParams* p, float (&out)[3][4], const float (*in)[3][4]);
extern "C" void fn_8020D69C(float (&m)[3][4], unsigned long flag);
void WGL_ComputeUVSubsurface(float (&m)[3][4]);

// ---------------------------------------------------------------------------------------------------------------
// Refraction "once" pass: draws the refraction effect over the visible objects of the render list.
// AFX_Refract_Start is called without setting r4 in the target: declared here with one parameter.
struct K3D_renderer_WiiRefractionOnceV {
    virtual void f0();
    virtual long IsVisible(void* obj);   // vtable +0x0C
};
extern "C" void fn_8020CA78(K3D_renderer_WiiRefractionOnceV* self, K3D_RenderList* list) {
    unsigned long n = list->count;
    AfxRefracParams prm;
    WGL_HW_States saved;
    prm.a = -1;
    prm.b = -1;
    prm.c = -1;
    FLD(unsigned long, lbl_8054E178, 0x41c) |= 0x100;
    AFX_SaveRS__FP13WGL_HW_States(&saved);
    WGL_tt_2DBV_ box;
    box.xMax = box.yMax = -3.40282205e+38f;
    box.xMin = box.yMin = 3.40282205e+38f;
    void* obj;
    for (unsigned long i = 0; i < n; i++) {
        obj = list->items[i];
        if (FLD(unsigned long, obj, 0xbc) == 0) continue;
        if (self->IsVisible(obj) == 0) continue;
        FLD(void*, lbl_8054E178, 0x430) = obj;
        lbl_8054E178->SetWorldMatrix((const MTH_tt_TrMatrix*)((char*)obj + 0x28));
        WGL_tt_2DBV_ bv;
        fn_8020DD54(&bv);
        if (box.xMax < bv.xMax) box.xMax = bv.xMax;
        if (box.yMax < bv.yMax) box.yMax = bv.yMax;
        if (box.xMin > bv.xMin) box.xMin = bv.xMin;
        if (box.yMin > bv.yMin) box.yMin = bv.yMin;
    }
    FLD(void*, lbl_8054E178, 0x430) = 0;
    WGL_tt_Viewport_ vp;
    WGL_ComputeViewportFrom2DBV(&box, &vp, 0.0f);
    prm.x = (vp.x + 1) & 0xFFFE;
    prm.y = (vp.y + 1) & 0xFFFE;
    prm.w = vp.w - (vp.w & 31) + 0x20;
    prm.h = vp.h - (vp.h & 31) + 0x20;
    if (prm.x < FLD(unsigned long, lbl_8054E178, 0x870) && prm.y < FLD(unsigned long, lbl_8054E178, 0x874) &&
        prm.w != 0 && prm.h != 0) {
        if (prm.x + prm.w > FLD(unsigned long, lbl_8054E178, 0x870))
            prm.w = FLD(unsigned long, lbl_8054E178, 0x870) - prm.x;
        if (prm.y + prm.h > FLD(unsigned long, lbl_8054E178, 0x874))
            prm.h = FLD(unsigned long, lbl_8054E178, 0x874) - prm.y;
        if (prm.w != 0 && prm.h != 0 && AFX_Refract_Start__FP15AfxRefracParamsb(&prm)) {
            fn_80290438(&prm);
            fn_8020F3C8(self, list);
            fn_8020C3A4();
            fn_802904E0(&prm);
            fn_802905F0(&prm, *(float*)((char*)self + 0x54));
            AFX_Refract_End__FP15AfxRefracParams(&prm);
            FLD(unsigned long, lbl_8054E178, 0x41c) &= ~0x100UL;
            AFX_RestoreRS__FP13WGL_HW_States(&saved);
            lbl_8054E080 = 1;
            fn_8020C3A4();
        }
    }
}

void K3D_renderer_WiiRefractionOnce::DrawElement(unsigned long id, K3D_material_atomic* mat) {
    if (mat == 0) return;
    for (unsigned long i = 0; i < mat->count; i++) {
        K3D_material_template* t = mat->elems[i];
        if (!(t->flags & 1) && t && (t->flags14 & 0x04000010)) {
            FLD(unsigned long, lbl_8054E178, 0x424) = FLD(unsigned long, lbl_8054E178, 0x420);
            fn_8029B568(lbl_8054E178, mat);
            t->Begin();
            fn_8029B41C(lbl_8054E178, id);
            t->End();
        }
    }
}

struct K3D_rendererDtorV {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Destroy();        // vtable +0x18
};
// Deleting destructor of the refraction renderer (vptr store, virtual slot 0x18, base dtor, optional free).
extern "C" void* __dt__26K3D_renderer_WiiRefractionFv(void* self, short del) {
    if (self != 0) {
        *(void**)self = __vt__26K3D_renderer_WiiRefraction;
        ((K3D_rendererDtorV*)self)->Destroy();
        fn_8020F354(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void* __dt__30K3D_renderer_WiiRefractionOnceFv(void* self, short del) {
    if (self != 0) {
        __dt__26K3D_renderer_WiiRefractionFv(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// UV modifier objects: vptr at +0x0C (after 0xC bytes of base data), slot +0x14 = Apply(uvsource, 2x4 matrix, scale).
struct K3D_UVModifierBase { char p0[0xc]; };
struct K3D_UVModifier : K3D_UVModifierBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Apply(void* src, float (*m)[4], float scale);   // vtable +0x14
};
long WGL_ComputeUVMtx(float (&m)[3][4], const K3D_material_tt_UVParams* p, float a, float b) {
    if (p->count != 0) {
        float e[2][4] = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}};
        for (unsigned long i = 0; i < p->count; i++) {
            float sc = lbl_8054DBB8;
            void* src = FLD(void*, lbl_8054E178, 0xd28);
            ((K3D_UVModifier*)p->items[i])->Apply(src, e, sc);
        }
        m[0][0] = e[0][0];
        m[0][1] = e[0][1];
        m[0][2] = 0.0f;
        m[0][3] = e[0][3] + a;
        m[1][0] = e[1][0];
        m[1][1] = e[1][1];
        m[1][2] = 0.0f;
        m[1][3] = e[1][3] + b;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = 1.0f;
        m[2][3] = 0.0f;
        return 1;
    }
    if (a != 0.0f || b != 0.0f) {
        PSMTXIdentity(m);
        m[0][3] = a;
        m[1][3] = b;
        return 1;
    }
    return 0;
}

// Planar UV matrix. Low nibble of b05 = source of the 4x4 working matrix D: 1 / 2 = K3D +0x2D0 / +0x350;
// 3 = transposed 3x3 of the current object's gizmo b06 with translation -T * R (identity if there is none);
// 4 = K3D +0x150 with [0][0] / [1][1] halved (combined with `in` when given), times K3D +0x350.
// 0 = no source: fixed axis pairs. The high nibble picks the projection plane: 0x00 YZ, 0x10 XZ, 0x20 XY,
// 0x30 the isometric pair (U = (1,-1,0)/sqrt2, V = (-1,-1,1)/sqrt3). Types 5-15 read D / v uninitialised,
// as the original does.
// o = v * m (row vector times the 3x3). A macro: functions containing asm get no inlined calls.
#define WGL_M_Vec3MulMat33(o, v, mm)                                                    {                                                                                       (o)->x = (mm)->m[0][0] * (v)->x + (mm)->m[1][0] * (v)->y + (mm)->m[2][0] * (v)->z;         (o)->y = (mm)->m[0][1] * (v)->x + (mm)->m[1][1] * (v)->y + (mm)->m[2][1] * (v)->z;         (o)->z = (mm)->m[0][2] * (v)->x + (mm)->m[1][2] * (v)->y + (mm)->m[2][2] * (v)->z;     }
// NONMATCHING: 99.5% one missing duplicate branch after the type-0 0x30 block; logic verified block by block
void WGL_ComputeUVPlanarMtx(const K3D_material_tt_UVParams* p, float (&out)[3][4], const float (*in)[3][4]) {
    MTH_tt_Matrix44 D;
    MTH_tt_Matrix44 M;
    MTH_tt_Matrix44 T;
    MTH_tt_Vector3 v;
    MTH_tt_Vector3 R0;
    MTH_tt_Vector3 R1;
    MTH_tt_Vector3 A;
    MTH_tt_Vector3 B;
    MTH_tt_Vector3 d;              // the two plane offsets (x, y)
    FLD(unsigned long, lbl_8054E178, 0x41c) |= 1;
    int type = p->b05 & 0xF;
    if (type == 0) {
        int hi = p->b05 & 0xF0;
        if (hi == 0) {
            out[0][0] = 0.0f; out[0][1] = 1.0f; out[0][2] = 0.0f; out[0][3] = 0.0f;
            out[1][0] = 0.0f; out[1][1] = 0.0f; out[1][2] = 1.0f; out[1][3] = 0.0f;
            out[2][0] = 0.0f; out[2][1] = 0.0f; out[2][2] = 0.0f; out[2][3] = 0.0f;
        } else if (hi == 0x10) {
            out[0][0] = 1.0f; out[0][1] = 0.0f; out[0][2] = 0.0f; out[0][3] = 0.0f;
            out[1][0] = 0.0f; out[1][1] = 0.0f; out[1][2] = 1.0f; out[1][3] = 0.0f;
            out[2][0] = 0.0f; out[2][1] = 0.0f; out[2][2] = 0.0f; out[2][3] = 0.0f;
        } else if (hi == 0x20) {
            out[0][0] = 1.0f; out[0][1] = 0.0f; out[0][2] = 0.0f; out[0][3] = 0.0f;
            out[1][0] = 0.0f; out[1][1] = 1.0f; out[1][2] = 0.0f; out[1][3] = 0.0f;
            out[2][0] = 0.0f; out[2][1] = 0.0f; out[2][2] = 0.0f; out[2][3] = 0.0f;
        } else if (hi == 0x30) {
            fn_80017540(&R0, 0.70710677f, -0.70710677f, 0.0f);
            fn_80017540(&R1, -0.57735026f, -0.57735026f, 0.57735026f);
            out[0][0] = R0.x; out[0][1] = R0.y; out[0][2] = R0.z; out[0][3] = 0.0f;
            out[1][0] = R1.x; out[1][1] = R1.y; out[1][2] = R1.z; out[1][3] = 0.0f;
            out[2][0] = 0.0f; out[2][1] = 0.0f; out[2][2] = 0.0f; out[2][3] = 0.0f;
        } else {
            return;
        }
    } else {
    if (type == 3) {
        void* G = FLD(void*, FLD(void*, lbl_8054E178, 0x430), 0xf0);
        if (G != 0) {
            if (b_CopyGizmos2Matrix44__15K3D_GizmosArrayFUcP15MTH_tt_Matrix44(G, p->b06, &M)) {
                D.m[0][3] = 0.0f;
                D.m[1][3] = 0.0f;
                D.m[2][3] = 0.0f;
                D.m[3][3] = 1.0f;
                MTH_Matrix44Transp33__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(&D, &M);
                // D.trans = -M.trans * D (row vector times the 3x3)
                register float* m = &D.m[0][0];
                register const float* tr = &M.m[3][0];
                register float* dt = &D.m[3][0];
                register float f0_, f1_, f2_, f3_, f4_, f5_;
                D.m[3][2] = -M.m[3][2];
                asm {
                    psq_l f1_, 0(tr), 0, 0
                    ps_neg f5_, f1_
                    psq_l f1_, 0(m), 0, 0
                    psq_l f2_, 0x18(m), 1, 0
                    ps_muls0 f3_, f1_, f5_
                    psq_l f1_, 0x10(m), 0, 0
                    psq_l f4_, 8(dt), 1, 0
                    ps_madds1 f0_, f1_, f5_, f3_
                    psq_l f1_, 0x20(m), 0, 0
                    ps_madds0 f3_, f1_, f4_, f0_
                    psq_l f0_, 8(m), 1, 0
                    ps_merge00 f1_, f0_, f2_
                    psq_l f2_, 0x28(m), 1, 0
                    psq_st f3_, 0(dt), 0, 0
                    ps_mul f0_, f5_, f1_
                    ps_mul f1_, f4_, f2_
                    ps_sum0 f0_, f0_, f2_, f0_
                    ps_add f0_, f1_, f0_
                    psq_st f0_, 8(dt), 1, 0
                }
            } else {
                MTH_Matrix44SetIdentity__FP15MTH_tt_Matrix44(&D);
            }
        } else {
            MTH_Matrix44SetIdentity__FP15MTH_tt_Matrix44(&D);
        }
        v = *(MTH_tt_Vector3*)&D.m[3][0];
    } else if (type == 1) {
        fn_80036CC0(&D, (const char*)lbl_8054E178 + 0x2d0);
        {
            register MTH_tt_Vector3* _d = &v;
            register const MTH_tt_Vector3* _s = (MTH_tt_Vector3*)&D.m[3][0];
            register float z, xy;
            asm {
                psq_l xy, 0(_s), 0, 0
                psq_l z, 8(_s), 1, 0
                psq_st xy, 0(_d), 0, 0
                psq_st z, 8(_d), 1, 0
            }
        }
    } else if (type == 2) {
        fn_80036CC0(&D, (const char*)lbl_8054E178 + 0x350);
        v = *(MTH_tt_Vector3*)&D.m[3][0];
    } else if (type == 4) {
        fn_80036CC0(&T, (const char*)lbl_8054E178 + 0x150);
        T.m[0][0] = T.m[0][0] * lbl_8054F0DC;
        T.m[1][1] = T.m[1][1] * lbl_8054F0DC;
        if (in != 0) {
            float s0 = T.m[0][0];
            float s1 = T.m[1][1];
            T.m[0][0] = s0 * (*in)[0][0];
            T.m[0][1] = s0 * (*in)[1][0];
            T.m[0][2] = s0 * (*in)[2][0];
            T.m[1][0] = s1 * (*in)[0][1];
            T.m[1][1] = s1 * (*in)[1][1];
            T.m[1][2] = s1 * (*in)[2][1];
            T.m[2][0] = T.m[2][0] + (*in)[0][3];
            T.m[2][1] = T.m[2][1] + (*in)[1][3];
        }
        MTH_Matrix44RealMul__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(
            &D, (const MTH_tt_Matrix44*)((const char*)lbl_8054E178 + 0x350), &T);
        v = *(MTH_tt_Vector3*)&D.m[3][0];
    }

    int hi = p->b05 & 0xF0;
    if (hi == 0) {
        out[0][0] = D.m[0][1]; out[0][1] = D.m[1][1]; out[0][2] = D.m[2][1]; out[0][3] = v.y;
        out[1][0] = D.m[0][2]; out[1][1] = D.m[1][2]; out[1][2] = D.m[2][2]; out[1][3] = v.z;
        out[2][0] = D.m[0][0]; out[2][1] = D.m[1][0]; out[2][2] = D.m[2][0]; out[2][3] = v.x;
    } else if (hi == 0x10) {
        out[0][0] = D.m[0][0]; out[0][1] = D.m[1][0]; out[0][2] = D.m[2][0]; out[0][3] = v.x;
        out[1][0] = D.m[0][2]; out[1][1] = D.m[1][2]; out[1][2] = D.m[2][2]; out[1][3] = v.z;
        out[2][0] = D.m[0][1]; out[2][1] = D.m[1][1]; out[2][2] = D.m[2][1]; out[2][3] = v.y;
    } else if (hi == 0x20) {
        out[0][0] = D.m[0][0]; out[0][1] = D.m[1][0]; out[0][2] = D.m[2][0]; out[0][3] = v.x;
        out[1][0] = D.m[0][1]; out[1][1] = D.m[1][1]; out[1][2] = D.m[2][1]; out[1][3] = v.y;
        out[2][0] = D.m[0][2]; out[2][1] = D.m[1][2]; out[2][2] = D.m[2][2]; out[2][3] = v.z;
    } else if (hi == 0x30) {
        fn_80017540(&A, 0.70710677f, -0.70710677f, 0.0f);
        fn_80017540(&B, -0.57735026f, -0.57735026f, 0.57735026f);
        d.x = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&A, &v);
        d.y = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&B, &v);
        MTH_Matrix44Transp33__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(&M, &D);
        WGL_M_Vec3MulMat33(&R0, &A, &M);
        WGL_M_Vec3MulMat33(&R1, &B, &M);
        out[0][0] = R0.x; out[0][1] = R0.y; out[0][2] = R0.z; out[0][3] = d.x;
        out[1][0] = R1.x; out[1][1] = R1.y; out[1][2] = R1.z; out[1][3] = d.y;
        out[2][0] = 0.0f; out[2][1] = 0.0f; out[2][2] = 0.0f; out[2][3] = 0.0f;
    }
    }
}

extern "C" void fn_8020D69C(float (&m)[3][4], unsigned long flag) {
    float t[4][4];
    fn_80036CC0(t, (const char*)lbl_8054E178 + 0x350);
    MTH_tt_Vector3 A, B;
    if (flag) {
        A.x = t[0][0];
        A.y = t[1][0];
        A.z = t[2][0];
        B.x = t[0][1];
        B.y = t[1][1];
        B.z = t[2][1];
        fn_800865BC(&A, 0.5f / PSVECMag(&A));
        fn_800865BC(&B, 0.5f / PSVECMag(&B));
    } else {
        A.x = 0.5f * t[0][0];
        A.y = 0.5f * t[1][0];
        A.z = 0.5f * t[2][0];
        B.x = 0.5f * t[0][1];
        B.y = 0.5f * t[1][1];
        B.z = 0.5f * t[2][1];
    }
    FLD(unsigned long, lbl_8054E178, 0x41c) |= 1;
    m[0][0] = A.x;
    m[0][1] = A.y;
    m[0][2] = A.z;
    m[0][3] = 0.5f;
    m[1][0] = B.x;
    m[1][1] = B.y;
    m[1][2] = B.z;
    m[1][3] = 0.5f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 0.0f;
    m[2][3] = 0.0f;
}

void WGL_ComputeUVSubsurface(float (&m)[3][4]) {
    FLD(unsigned long, lbl_8054E178, 0x41c) |= 1;
    m[0][0] = lbl_804C1530[0];
    m[0][1] = lbl_804C1530[4];
    m[0][2] = lbl_804C1530[8];
    m[0][3] = lbl_804C1530[12];
    m[1][0] = lbl_804C1530[1];
    m[1][1] = lbl_804C1530[5];
    m[1][2] = lbl_804C1530[9];
    m[1][3] = lbl_804C1530[13];
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 0.0f;
    m[2][3] = 0.0f;
}

unsigned long WGL_StartLevel_SetUV(const K3D_material_tt_UVParams* p, _GXTexCoordID id, float a, float b);

// Texture-coordinate generation for one UV channel. b04 = mode: 1 planar, 2 environment (chrome; projected
// through a post matrix when K3D +0x424 bit 9 is set), 3 light map (when +0x424 bit 2) or zeroed, 4 subsurface,
// other = plain UVs. The UV animation matrix (WGL_ComputeUVMtx) is concatenated in front when present.
// Returns flags for the caller (bit 0 subsurface, 0x20 chrome, 2 plain, 6 light map, 0x1000 << id projected chrome).
unsigned long WGL_StartLevel_SetUV(const K3D_material_tt_UVParams* p, _GXTexCoordID id, float a, float b) {
    float t[3][4];
    float m1[3][4];
    float m3[3][4];
    unsigned long gen = 1;      // GX_TG_MTX2x4 / MTX3x4
    unsigned long mtxType = 1;
    long post = 0x7d;           // GX_PTIDENTITY
    long texMtx = 0x3c;         // GX_IDENTITY
    long uv;
    unsigned long flags = 0;
    unsigned long src = 4;      // GX_TG_TEX0
    uv = WGL_ComputeUVMtx(m1, p, a, b) != 0;
    unsigned long ID = (unsigned long)id;
    switch (p->b04) {
    case 1:
        WGL_ComputeUVPlanarMtx(p, t, (const float(*)[3][4])(uv ? (unsigned long)&m1 : 0));
        src = 0;
        texMtx = ID * 3 + 0x1e;
        if ((p->b05 & 0xF) == 4) {
            gen = 0;
            mtxType = 0;
            uv = 0;
        }
        break;
    case 2:
        if (FLD(unsigned long, lbl_8054E178, 0x424) & 0x200) {
            t[0][0] = 0.5f; t[0][1] = 0.0f; t[0][2] = 0.0f; t[0][3] = 0.5f;
            t[1][0] = 0.0f; t[1][1] = 0.5f; t[1][2] = 0.0f; t[1][3] = 0.5f;
            t[2][0] = 0.0f; t[2][1] = 0.0f; t[2][2] = 1.0f; t[2][3] = 0.0f;
            flags |= (0x1000UL << ID) & 0xFF000;
            post = ID * 3 + 0x40;
        } else {
            fn_8020D69C(t, (p->w00 & 4) != 0);
            texMtx = ID * 3 + 0x1e;
        }
        flags |= 0x20;
        src = 1;
        break;
    case 4:
        WGL_ComputeUVSubsurface(t);
        flags |= 1;
        src = 0;
        texMtx = ID * 3 + 0x1e;
        break;
    case 3:
        if (FLD(unsigned long, lbl_8054E178, 0x424) & 4) {
            flags |= 6;
            src = 5;
            FLD(unsigned long, lbl_8054E178, 0x41c) &= ~1UL;
        } else {
            src = 0;
            texMtx = ID * 3 + 0x1e;
            memset(t, 0, 0x30);
        }
        break;
    default:
        flags |= 2;
        FLD(unsigned long, lbl_8054E178, 0x41c) &= ~1UL;
        break;
    }
    if (FLD(unsigned long, lbl_8054E178, 0x424) & 0x200) {
        if (uv) {
            if (post != 0x7d) {
                PSMTXConcat(m1, t, m3);
                GXLoadTexMtxImm(m3, post, 0);
            } else {
                post = ID * 3 + 0x40;
                GXLoadTexMtxImm(m1, post, 0);
            }
        } else if (post != 0x7d) {
            GXLoadTexMtxImm(t, post, 0);
        }
        if (texMtx != 0x3c) GXLoadTexMtxImm(t, texMtx, mtxType);
    } else if (uv) {
        if (texMtx != 0x3c) {
            PSMTXConcat(m1, t, m3);
            GXLoadTexMtxImm(m3, texMtx, mtxType);
        } else {
            texMtx = ID * 3 + 0x1e;
            GXLoadTexMtxImm(m1, texMtx, mtxType);
        }
    } else if (texMtx != 0x3c) {
        GXLoadTexMtxImm(t, texMtx, mtxType);
    }
    GXSetTexCoordGen2(ID, gen, src, texMtx, 0, post);
    return flags;
}

long WGL_StartLevel_SetUVLightMap(_GXTexCoordID id) {
    long ok;
    if (FLD(unsigned long, lbl_8054E178, 0x424) & 4) {
        void* p = FLD(void*, lbl_8054E178, 0x1AF94);
        unsigned long v = p ? FLD(unsigned long, p, 0x14) : 0;
        ok = v != 0;
    } else {
        ok = 0;
    }
    if (ok) {
        GXSetTexCoordGen2((unsigned long)id, 1, 5, 0x3c, 0, 0x7d);
        return 1;
    }
    return 0;
}

void WGL_DepthDark(_GXTexCoordID id, float a, float b) {
    unsigned long m2, m1;
    unsigned long ID = (unsigned long)id;
    float t1[3][4];
    float t2[3][4];
    a *= -1.0f;
    b *= -1.0f;
    m2 = ID * 3 + 0x1e;
    m1 = ID * 3 + 0x40;
    float d = a - b;
    float inv = d == 0.0f ? 0.0f : (float)__fres(d);
    t1[0][0] = 0.0f;
    t1[0][1] = 0.0f;
    t1[0][2] = 0.0f;
    t1[0][3] = 0.0f;
    t1[1][0] = 0.0f;
    t1[1][1] = 0.0f;
    t1[1][2] = inv;
    t1[1][3] = -b * inv;
    t1[2][0] = 0.0f;
    t1[2][1] = 0.0f;
    t1[2][2] = 0.0f;
    t1[2][3] = 1.0f;
    float* M = (float*)FLD(void*, lbl_8054E178, 0x440);
    t2[0][0] = M[0];
    t2[1][0] = -M[1];
    t2[2][0] = -M[2];
    t2[0][3] = M[32];
    t2[0][1] = M[4];
    t2[1][1] = -M[5];
    t2[2][1] = -M[6];
    t2[1][3] = -M[33];
    t2[0][2] = M[8];
    t2[1][2] = -M[9];
    t2[2][2] = -M[10];
    t2[2][3] = -M[34];
    GXLoadTexMtxImm(t1, m1, 0);
    GXLoadTexMtxImm(t2, m2, 0);
    GXSetTexCoordGen2(ID, 0, 0, m2, 0, m1);
}

// Screen bounds of the current object: 8 corners of its local box (min at +0x0C, max at +0x18 of the block the
// object's graphic returns through vtable +0x34), transformed by the position matrix (K3D +0x1AF58) and projected
// with GXGetProjectionv (type 0 = perspective) and the viewport. An object crossing the camera plane (view z >= 0)
// gets the whole screen.
struct K3D_BoundsBlock { float p0[3]; MTH_tt_Vector3 min; MTH_tt_Vector3 max; float p24; };
struct K3D_GraphicBase { char p0[4]; };
struct K3D_GraphicV : K3D_GraphicBase {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void GetBounds(K3D_BoundsBlock* out);   // vtable +0x34
};
struct WGL_tt_Vec2_ { float x, y; };
extern "C" void fn_8020DD54(WGL_tt_2DBV_* bv) {
    K3D_BoundsBlock M;
    float V[6];
    float P[7];
    MTH_tt_Vector3 src;
    MTH_tt_Vector3 dst;
    MTH_tt_Vector3 clip;
    WGL_tt_Vec2_ s;
    FLD(K3D_GraphicV*, FLD(void*, lbl_8054E178, 0x430), 4)->GetBounds(&M);
    GXGetViewportv(V);
    float hw = V[2] * lbl_8054F0DC;
    float hh = V[3] * lbl_8054F0DC;
    float cx = V[2] * lbl_8054F0DC + V[0];
    float cy = V[3] * lbl_8054F0DC + V[1];
    GXGetProjectionv(P);
    bv->yMax = 1.17549435e-38f;
    bv->xMax = 1.17549435e-38f;
    bv->yMin = 3.40282347e+38f;
    bv->xMin = 3.40282347e+38f;
    for (unsigned long i = 0; i < 8; i++) {
        src.x = (i & 1) ? M.max.x : M.min.x;
        if (i & 2) src.y = M.max.y;
        else src.y = M.min.y;
        if (i & 4) src.z = M.max.z;
        else src.z = M.min.z;
        PSMTXMultVec((char*)lbl_8054E178 + 0x1AF58, &src, &dst);
        float z = dst.z;
        if (z >= 0.0f) {
            float fh = (float)FLD(unsigned long, lbl_8054E178, 0x874);
            bv->yMin = 0.0f;
            bv->yMax = fh;
            float fw = (float)FLD(unsigned long, lbl_8054E178, 0x870);
            bv->xMin = 0.0f;
            bv->xMax = fw;
            return;
        }
        if (P[0] == 0.0f) {
            clip.x = dst.x * P[1] + z * P[2];
            clip.y = dst.y * P[3] + z * P[4];
            clip.z = -z;
        } else {
            clip.x = dst.x * P[1] + P[2];
            clip.z = 1.0f;
            clip.y = dst.y * P[3] + P[4];
        }
        if (clip.z == 0.0f) {
            clip.x = 0.0f;
            clip.y = 0.0f;
        } else {
            clip.x = clip.x / clip.z;
            clip.y = clip.y / clip.z;
        }
        s.x = clip.x * hw + cx;
        s.y = cy - clip.y * hh;
        if (s.x > bv->xMax) bv->xMax = s.x;
        if (s.x < bv->xMin) bv->xMin = s.x;
        if (s.y > bv->yMax) bv->yMax = s.y;
        if (s.y < bv->yMin) bv->yMin = s.y;
    }
}

// Clips the 2D bounds to the screen (W = K3D +0x870, H = K3D +0x874) and writes the viewport rectangle, grown by
// the margin f (a fraction of the screen size) on each side. Bounds fully covering an axis give the whole axis;
// a negative min keeps origin 0 and widens the extent by the margin on one side only.
#define WGL_SCREEN_W ((float)FLD(unsigned long, lbl_8054E178, 0x870))
#define WGL_SCREEN_H ((float)FLD(unsigned long, lbl_8054E178, 0x874))
void WGL_ComputeViewportFrom2DBV(WGL_tt_2DBV_* bv, WGL_tt_Viewport_* vp, float f) {
    float w, h;
    vp->x = 0;
    vp->y = 0;
    if (bv->xMax > WGL_SCREEN_W && bv->xMin < 0.0f) {
        w = WGL_SCREEN_W;
    } else if (bv->xMin < 0.0f) {
        w = 2.0f * (f * WGL_SCREEN_W) + bv->xMax;
    } else {
        float x0 = bv->xMin;
        w = 2.0f * (f * WGL_SCREEN_W) + (bv->xMax - x0);
        bv->xMin = x0 - f * WGL_SCREEN_W;
        vp->x = bv->xMin > 0.0f ? (unsigned short)(int)bv->xMin : (unsigned short)0;
    }
    if (w < 0.0f) w = 0.0f;
    else if (w > WGL_SCREEN_W) w = WGL_SCREEN_W;

    if (bv->yMax > WGL_SCREEN_H && bv->yMin < 0.0f) {
        h = WGL_SCREEN_H;
    } else if (bv->yMin < 0.0f) {
        h = 2.0f * (f * WGL_SCREEN_H) + bv->yMax;
    } else {
        float y0 = bv->yMin;
        h = 2.0f * (f * WGL_SCREEN_H) + (bv->yMax - y0);
        bv->yMin = y0 - f * WGL_SCREEN_H;
        vp->y = bv->yMin > 0.0f ? (unsigned short)(int)bv->yMin : (unsigned short)0;
    }
    if (h < 0.0f) h = 0.0f;
    else if (h > WGL_SCREEN_H) h = WGL_SCREEN_H;
    vp->w = w;
    vp->h = h;
}

// ---------------------------------------------------------------------------------------------------------------
extern "C" long fn_8020E2C8() { return 1; }     // b_Init
extern "C" long fn_8020E2D0() { return 1; }     // b_InitHlsl
extern "C" void fn_8020E2D8() { }               // StartGlobals

struct K3D_renderer_WiiWater {
    struct WiiWater_RefractionParams_ { float a, b; };
    struct WiiWater_ShininessParams_ { unsigned char d[0x10]; };
    void StartObject();
    void RenderPass(K3D_RenderList* list);
    void DrawElement(unsigned long id, K3D_material_atomic* mat);
    unsigned long u32_PrepareWiiWaterElement(WiiWater_RefractionParams_* a, WiiWater_ShininessParams_* b);
    void RefracElement(unsigned long idx);
};

// Cached GXSetZTexture setter (state +0x1E8 op, +0x1EC fmt, +0x1F0 bias): the original inlines it with the arguments
// read back from the cache through a const reference, which keeps the self-compares and gives its register order.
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

// Fog on when the fog feature (K3D +0x418 bit 4) and the fog state are set; z compare off (z func / update kept).
void K3D_renderer_WiiWater::StartObject() {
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

extern "C" void fn_8020E3A0() { }               // RestoreGlobals

void K3D_renderer_WiiWater::RenderPass(K3D_RenderList* list) {
    if (list->count != 0) fn_8020F3C8(this, list);
}

void WGL_SetDither(unsigned char on) {
    void* st = lbl_8054E1C8;
    if (FLD(unsigned char, st, 0x1c4) != on || FLD(unsigned long, st, 0) != 0) {
        GXSetDither(on);
        FLD(unsigned char, st, 0x1c4) = on;
    }
}

void K3D_renderer_WiiWater::DrawElement(unsigned long id, K3D_material_atomic* mat) {
    if (mat == 0) return;
    unsigned char saved = FLD(unsigned char, lbl_8054E1C8, 0x1c4);
    for (unsigned long i = 0; i < mat->count; i++) {
        K3D_material_template* t = mat->elems[i];
        if (!t || (t->flags & 1) || !(t->flags14 & 0x00200000)) continue;
        WiiWater_RefractionParams_ A = {t->f0F0, t->f100};
        WiiWater_ShininessParams_ B;
        memcpy(B.d, t->shin, 0x10);
        fn_8029B568(lbl_8054E178, mat);
        FLD(unsigned long, this, 0x68) = 0;
        if ((t->flagsA0 >> 31) != 0) {
            t->Begin();
            fn_8029B41C(lbl_8054E178, id);
        }
        unsigned long idx = u32_PrepareWiiWaterElement(&A, &B);
        if (idx == 0xffffffff) break;
        unsigned char dither = FLD(unsigned char, lbl_8054E1C8, 0x1c4);
        WGL_SetDither(0);
        FLD(unsigned long, this, 0x68) = 1;
        t->Begin();
        fn_8029B41C(lbl_8054E178, id);
        fn_8020C3A4();
        K3D_AFX_SLOT(idx)->RetrieveIndTexture();
        if (*(float*)&B >= 0.0015625f) {
            FLD(unsigned long, this, 0x68) = 2;
            t->Begin();
            fn_8029B41C(lbl_8054E178, id);
            fn_8020C3A4();
            K3D_AFX_SLOT(idx)->RetrieveDiff();
        }
        RefracElement(idx);
        WGL_SetDither(dither);
        break;
    }
    WGL_SetDither(saved);
}

unsigned long K3D_renderer_WiiWater::u32_PrepareWiiWaterElement(WiiWater_RefractionParams_* a,
                                                                WiiWater_ShininessParams_* b) {
    unsigned long idx;
    long prep = 0;
    if (FLD(unsigned long, lbl_8054E178, 0x1AFB4) == 0) return 0xffffffff;
    idx = lbl_8054E178->AFX_u32_PerObjectGetTypeIdx(9);
    if (idx == 0xffffffff) {
        if (lbl_8054E178->AFX_b_PerObjectInit(9) == 0) return 0xffffffff;
        idx = FLD(unsigned long, lbl_8054E178, 0x1AFD4)++;
    }
    AFX_S_Water* s = K3D_AFX_SLOT(idx);
    FLD(unsigned long, s, 0x10) = FLD(unsigned long, lbl_8054E178, 0x870);
    FLD(unsigned long, s, 0x14) = FLD(unsigned long, lbl_8054E178, 0x874);
    WGL_tt_2DBV_ bv;
    WGL_tt_Viewport_ vp;
    fn_8020DD54(&bv);
    WGL_ComputeViewportFrom2DBV(&bv, &vp, 0.0f);
    AFX_S_Water* o = K3D_AFX_SLOT(idx);
    fn_80291F24(o, a, b, vp.x >= 2 ? vp.x - 2 : 0, vp.y >= 2 ? vp.y - 2 : 0, vp.w + 4, vp.h + 4);
    o->Update();
    if (o->b_IsValid()) prep = K3D_AFX_SLOT(idx)->b_Prepare();
    if (prep == 0) return 0xffffffff;
    return idx;
}

// Refraction element: snapshot of the render state, forced states for the refraction draw through the object's
// effect slot, then the snapshot is re-applied and the fog colour / fog state restored.
void K3D_renderer_WiiWater::RefracElement(unsigned long idx) {
    AFX_S_Water* afx = K3D_AFX_SLOT(idx);
    WGL_HW_States* st;
    WGL_HW_States snap;
    st = (WGL_HW_States*)lbl_8054E1C8;
    HWS_COPY(&snap, st);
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
    afx->Render();
    GXSetProjection((char*)lbl_8054E178 + 0x1AF18, 0);
    GXLoadPosMtxImm((char*)lbl_8054E178 + 0x1AF58, 0);
    snap.Apply(1);
    unsigned long fog = FLD(unsigned long, lbl_8054E178, 0x1AE0C);
    WGL_HW_States* fs = (WGL_HW_States*)lbl_8054E1C8;
    if (fs->m1d4 != fog || fs->m00 != 0) {
        unsigned long tmp = fog;
        fn_80340080(&tmp);
        fn_8020A71C(&fs->m1d4, &fog);
    }
    lbl_8054E178->RSFogged(FLD(unsigned long, lbl_8054E178, 0x5bc));
}

extern "C" void fn_8020EBDC() { }               // Destroy

// Deleting destructor of the water renderer.
extern "C" void* __dt__21K3D_renderer_WiiWaterFv(void* self, short del) {
    if (self != 0) {
        *(void**)self = __vt__21K3D_renderer_WiiWater;
        ((K3D_rendererDtorV*)self)->Destroy();
        fn_8020F354(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}
