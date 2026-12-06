// K3D_renderer_FillShadow (shadow fill pass), WGL blend mode, WiiGlow / WiiRefraction / OcclusionSilhouette
// constructors and the WGL display-list index helpers (0x80205F84-0x80208A38, part of the renderer TU).
// Shadow stack entries are 0x78 bytes (K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_, see render_80204BF8.cpp).
#include "LyN/lyn.h"

enum _GXBlendMode { _GX_BM_NONE_ = 0, _GX_BM_BLEND_ = 1, _GX_BM_LOGIC_ = 2, _GX_BM_SUBTRACT_ = 3 };
enum _GXBlendFactor { _GX_BF_ZERO_ = 0 };
enum _GXLogicOp { _GX_LO_CLEAR_ = 0 };
enum _GXAttr { _GX_VA_NULL_ = 0 };
enum _GXAttrType { _GX_NONE_ = 0 };

struct K3D_S;
struct K3D_RenderList;
struct K3D_material_atomic;
struct K3D_material_template;
struct K3D_IndexBufferSet;
struct K3D_IndexBufferElementParam;
struct K3D_DLContext;
struct WGL_IndexData;
struct K3D_ShadowInstance;

struct WGL_IdxObj_ { char pad[0xc]; unsigned long n; };     // +0xc: index size (1 = 8-bit, else 16-bit)
struct WGL_IndexData {
    void* obj[6];      // +0x00..0x14
    void* arr[6];      // +0x18..0x2c: index arrays (u8 or u16 depending on obj size)
    unsigned long ready;   // +0x30: set once WGL_GetIndexData has filled the slots
};

#define OFF(T, p, o) (*(T*)((char*)(p) + (o)))
// Virtual slot n is at vtable offset 4*n (the vptr is the first word of the object).
#define VSLOT(o, n) ((*(void***)(o))[n])

extern void* lbl_8054E178;                  // K3D_S render root
extern void* lbl_8054E078;                  // K3D_SdwStack_* current shadow stack
extern void* lbl_8054E1C8;                  // WGL render state (blend mode words at +0x98..+0xA4)
extern unsigned short lbl_8054D1E0;         // shadow map size (u16)
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F078;
extern float lbl_8054F07C;                  // 2.0f
extern float lbl_8054F080;                  // -1.0f
extern float lbl_8054F0DC;                  // 0.5f
extern float lbl_8054F368;                  // 1/255
extern double lbl_8054F058;                 // 2^52
extern double lbl_8054F068;                 // 2^52 + 2^31 (u32 -> float bias)
extern void* __vt__23K3D_renderer_FillShadow[];

extern "C" void fn_80006778(long mode, float a, float b, float c, float d);
extern "C" void GXSetBlendMode(enum _GXBlendMode m, enum _GXBlendFactor s, enum _GXBlendFactor d, enum _GXLogicOp op);
extern "C" void fn_8020B0D0(void* self);
void WGL_SetBlendMode(enum _GXBlendMode m, enum _GXBlendFactor s, enum _GXBlendFactor d, enum _GXLogicOp op);
extern "C" void fn_8029B41C(void* k3d, unsigned long id);
extern "C" void MTH_Matrix44OrthoOffCenterLH__FP15MTH_tt_Matrix44ffffff(MTH_tt_Matrix44* m, float l, float r, float b, float t, float n, float f);
extern "C" void* fn_80283130(void* k3d);
extern "C" void fn_8028331C(void* ctx, long x, long y, unsigned short w, unsigned short h, float f1, float f2);
extern "C" void fn_802833BC(void* ctx, long a, unsigned long v, long b, long c, void* k3d);
extern "C" void fn_8028329C(void* k3d);
extern "C" void fn_80283304(void* k3d);
extern "C" void fn_80283260(void* k3d);
extern "C" void fn_8020B098(void* self, float x);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const void* a, const void* b);
extern "C" void fn_8003A7FC(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);
extern "C" void fn_800BAF3C(MTH_tt_Vector3* v);
extern "C" void ABGR_U32_SquareComp__FPUlUc(unsigned long* p, unsigned char shift);
extern "C" void ABGR_U32_BlendComp__FPUlfUc(unsigned long* p, float f, unsigned char shift);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void Render__18K3D_ShadowInstanceFv(void* inst);
extern "C" void GetShadowTarget__24K3D_renderer_BasicShadowFUlP5K3D_S(unsigned long idx, void* k3d);

struct K3D_RenderContext {
    void SetProj(const MTH_tt_Matrix44& a, const MTH_tt_Matrix44& b);
    void SetView(const MTH_tt_Matrix44& m);
};

struct K3D_renderer_BasicShadow {
    // Shadow stack entry, 0x78 bytes.
    struct DD_tdst_ShadowStackNode_ {
        K3D_ShadowInstance* obj;    // 0x00 (flags +0xD0, float +0x134)
        char pad04[0x64 - 4];       // 0x04..0x63: position, box, vectors, scales
        float f64;                  // 0x64 intensity limit
        float f68;                  // 0x68 scale / intensity
        unsigned long w6c;          // 0x6C colour
        unsigned char b70;          // 0x70 priority
        unsigned long w74;          // 0x74 serial (index into the K3D_S table at +0x1ABCC)
    };
};

// Shadow stack header (lbl_8054E078): cap, count, entries.
struct K3D_SdwStack_ {
    unsigned long cap;              // 0x00
    unsigned long count;            // 0x04
    K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_* entries;   // 0x08
};

struct K3D_renderer {
    void StartGlobals();
};

struct K3D_renderer_FillShadow : K3D_renderer {
    struct SDW_PositionInfos { char p[0x58]; };
    void RenderPass(K3D_RenderList* list);
    void StartGlobals();
    void ComputeShadowMatrix(const K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_* node, MTH_tt_Matrix44& out);
    void DrawElement(unsigned long id, K3D_material_atomic* mat);
    void ComputeShadows(K3D_RenderList* list);
    void AddShadow(K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_* node, SDW_PositionInfos* pos);
};

// NONMATCHING: 91% register allocation of the loop-invariant loads
void K3D_renderer_FillShadow::RenderPass(K3D_RenderList* list) {
    if (OFF(long, list, 8) == 0) return;
    OFF(void*, lbl_8054E178, 0x104) = this;
    ComputeShadows(list);
    K3D_SdwStack_* st = (K3D_SdwStack_*)lbl_8054E078;
    if (st == 0 || st->count == 0) return;
    K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_* e = st->entries;
    K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_* end =
        (K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_*)((char*)e + st->count * 0x78);
    long first = 1;
    for (; e < end; e = (K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_*)((char*)e + 0x78)) {
        if ((OFF(unsigned long, e->obj, 0xd0) & 8) == 0) continue;
        MTH_tt_Matrix44 ortho;
        MTH_tt_Matrix44 view;
        if (first != 0) {
            MTH_Matrix44OrthoOffCenterLH__FP15MTH_tt_Matrix44ffffff(&ortho, lbl_8054F080, lbl_8054F078,
                                                                    lbl_8054F078, lbl_8054F080, lbl_8054F060,
                                                                    lbl_8054F078);
            ((void (*)(void*))VSLOT(this, 8))(this);
            first = 0;
        }
        void* ctx = fn_80283130(lbl_8054E178);
        fn_8028331C(ctx, OFF(long, lbl_8054E178, 0x5c8), OFF(long, lbl_8054E178, 0x5cc), lbl_8054D1E0,
                    lbl_8054D1E0, lbl_8054F060, lbl_8054F078);
        GetShadowTarget__24K3D_renderer_BasicShadowFUlP5K3D_S(e->w74, lbl_8054E178);
        fn_802833BC(ctx, 0, OFF(unsigned long, lbl_8054E178, e->w74 * 4 + 0x1ABCC), 0, 0, lbl_8054E178);
        ((K3D_RenderContext*)ctx)->SetProj(ortho, ortho);
        ComputeShadowMatrix(e, view);
        ((K3D_RenderContext*)ctx)->SetView(view);
        fn_8028329C(lbl_8054E178);
        ((void (*)(void*, long, long))VSLOT(lbl_8054E178, 9))(lbl_8054E178, 0x10, 0);
        long x = OFF(long, lbl_8054E178, 0x5c8);
        long y = OFF(long, lbl_8054E178, 0x5cc);
        long w = lbl_8054D1E0;
        ((void (*)(void*, long, long, long, long, long))VSLOT(lbl_8054E178, 41))(
            lbl_8054E178, x + 2, y + 2, x + w - 2, y + w - 2, x);
        fn_8020B098(this, OFF(float, e->obj, 0x134));
        Render__18K3D_ShadowInstanceFv(e->obj);
        fn_80283304(lbl_8054E178);
        fn_80283260(lbl_8054E178);
    }
    if (first == 0) ((void (*)(void*))VSLOT(this, 9))(this);
}

// NONMATCHING: 47% repeated global loads (r3 vs r4 and store/fmr interleave), logic verified
void K3D_renderer_FillShadow::StartGlobals() {
    K3D_renderer::StartGlobals();
    fn_8020B0D0(this);
    WGL_SetBlendMode(_GX_BM_NONE_, (enum _GXBlendFactor)4, (enum _GXBlendFactor)5, _GX_LO_CLEAR_);
    char* k = (char*)lbl_8054E178;
    OFF(unsigned long, k, 0x1AE30) = 0;
    OFF(unsigned long, k, 0x1AE28) = 1;
    k = (char*)lbl_8054E178;
    OFF(unsigned long, k, 0x1AE2C) = 0;
    OFF(unsigned long, k, 0x1AE28) = 1;
    fn_80006778(0, lbl_8054F060, lbl_8054F060, lbl_8054F060, lbl_8054F060);
}

struct WGL_BlendSt_ {
    long force;                 // 0x00
    char pad04[0x98 - 4];
    long mode;                  // 0x98
    long src;                   // 0x9C
    long dst;                   // 0xA0
    long op;                    // 0xA4
};

// Sets the GX blend state unless the cached copy (lbl_8054E1C8) already holds it. Mode 1 caches src/dst, mode 2 the op.
// NONMATCHING: 97% register allocation in the cached-state compare
void WGL_SetBlendMode(enum _GXBlendMode m, enum _GXBlendFactor s, enum _GXBlendFactor d, enum _GXLogicOp op) {
    WGL_BlendSt_* R = (WGL_BlendSt_*)lbl_8054E1C8;
    if (R->force == 0 && R->mode == m) {
        if (m == 1) {
            if (R->src == s && R->dst == d) return;
        } else if (m == 2) {
            if (R->op == op) return;
        }
    }
    GXSetBlendMode(m, s, d, op);
    R->mode = m;
    R->src = s;
    R->dst = d;
    R->op = op;
}

extern "C" void fn_80015FD4(float* out, const float* in, float s);
extern "C" float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// Projection matrix of one shadow: U and V axes scaled by the shadow's U/V scales and the object factors (+0x120/+0x124),
// translated so the shadow box origin maps to the centre of the shadow map.
// NONMATCHING: 93% fmuls operand order and f-register choice for the vector loads
void K3D_renderer_FillShadow::ComputeShadowMatrix(const K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_* node,
                                                  MTH_tt_Matrix44& out) {
    char* n = (char*)node;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    fn_80015FD4((float*)&a, (const float*)(n + 0x40), OFF(float, OFF(void*, n, 0), 0x124) * (lbl_8054F07C * OFF(float, n, 0x58)));
    float negV = -OFF(float, n, 0x5c);
    fn_80015FD4((float*)&b, (const float*)(n + 0x4C), lbl_8054F07C * negV * OFF(float, OFF(void*, n, 0), 0x120));
    float* o = &out.m[0][0];
    o[0x00 / 4] = a.x;
    o[0x10 / 4] = a.y;
    o[0x20 / 4] = a.z;
    o[0x04 / 4] = b.x;
    o[0x14 / 4] = b.y;
    o[0x24 / 4] = b.z;
    float z = lbl_8054F060;
    o[0x28 / 4] = z;
    o[0x18 / 4] = z;
    o[0x08 / 4] = z;
    o[0x30 / 4] = -MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&a, (const MTH_tt_Vector3*)(n + 4));
    float d2 = -MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&b, (const MTH_tt_Vector3*)(n + 4));
    z = lbl_8054F060;
    float one = lbl_8054F078;
    o[0x34 / 4] = d2;
    o[0x38 / 4] = z;
    o[0x2c / 4] = z;
    o[0x1c / 4] = z;
    o[0x0c / 4] = z;
    o[0x3c / 4] = one;
}

// NONMATCHING: 99% register allocation of the virtual call arguments
void K3D_renderer_FillShadow::DrawElement(unsigned long id, K3D_material_atomic* mat) {
    ((void (*)(void*, void*, long))VSLOT(this, 14))(this, mat, 0);
    OFF(unsigned long, lbl_8054E178, 0x458) = 0;
    fn_8029B41C(lbl_8054E178, id);
}

extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" unsigned long ABGR_u32_Interpol2Colors__FUlUlf(unsigned long a, unsigned long b, float t);
extern "C" void* memset(void* p, int c, unsigned long n);
extern unsigned long lbl_8054E07C;          // shadow serial counter (stops the fill at 16)

// Collects the shadows of the list entries that need a fill shadow (flags 0x4 / 0x100000 / 0x200000 / 0x400000 / 0x3)
// into the shadow stack through AddShadow. A shadow's node (K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_)
// is filled on the stack: object, intensity limit (+0x64), scale (+0x68), colour (+0x6C).
// The chain stops once the object asks for a single shadow (+0xD0 bit 8) and the counter is below 16.
// NONMATCHING: 64% chain logic follows the m2c flow; the E-loop and switch layout differ
void K3D_renderer_FillShadow::ComputeShadows(K3D_RenderList* list) {
    typedef K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_ Node;
    unsigned long count = OFF(unsigned long, list, 8);
    SDW_PositionInfos pos;
    Node node;
    MTH_tt_Vector3 vec;
    memset(&pos, 0, 0x58);
    float one = lbl_8054F078;
    float zero = lbl_8054F060;
    for (unsigned long i = 0; i < count; i++) {
        void* obj = ((void**)OFF(void*, list, 4))[i];
        unsigned long flags = OFF(unsigned long, obj, 0xd0);
        if ((flags & 8) != 0) {
            void* t = OFF(void*, obj, 0xb8);
            if (!((t == 0 || OFF(long, t, 0xc0) != 0) && lbl_8054E07C < 0x10)) continue;
        } else {
            void* t2 = OFF(void*, obj, 0x11c);
            if (!(t2 != 0 && OFF(long, t2, 4) != 0)) continue;
        }
        if (zero == OFF(float, obj, 0x120) || zero == OFF(float, obj, 0x124)) continue;
        if (OFF(float, obj, 0x130) == zero) continue;
        bool stop = false;
        // A: flag 0x4, always a straight-down projection
        if ((flags & 4) != 0) {
            node.obj = (K3D_ShadowInstance*)obj;
            node.f64 = OFF(float, obj, 0x130);
            node.f68 = one;
            node.w6c = (flags & 0x01000000) != 0 ? OFF(unsigned long, obj, 0x138) : 0;
            fn_80017540(&vec, zero, zero, lbl_8054F080);
            AddShadow(&node, &pos);
            stop = (flags & 8) != 0 && lbl_8054E07C < 0x10;
        }
        // B, C, D: flags 0x100000 / 0x200000 / 0x400000 (same body, 0x800000 flips the vector)
        unsigned long bits[3] = {0x100000, 0x200000, 0x400000};
        for (int k = 0; k < 3 && !stop; k++) {
            if ((flags & bits[k]) == 0) continue;
            node.obj = (K3D_ShadowInstance*)obj;
            node.f64 = OFF(float, obj, 0x130);
            node.f68 = one;
            node.w6c = (flags & 0x01000000) != 0 ? OFF(unsigned long, obj, 0x138) : 0;
            if ((flags & 0x800000) != 0) fn_800BAF3C(&vec);
            AddShadow(&node, &pos);
            stop = (flags & 8) != 0 && lbl_8054E07C < 0x10;
        }
        // E: flags 0x3, search the shadow-caster table (K3D_S +0x8E8) for a matching entry
        if (!stop && (flags & 3) != 0) {
            char* k3d = (char*)lbl_8054E178;
            char* tab = (char*)OFF(void*, k3d, 0x8E8);
            unsigned long idx = OFF(unsigned long, tab, 0x400);
            unsigned char b26 = (unsigned char)(OFF(unsigned char, k3d, 0xC2) | ~OFF(unsigned char, k3d, 0xC1));
            while (idx != 0) {
                idx--;
                void* e = ((void**)OFF(void*, tab, 0x3FC))[idx];
                unsigned long link = OFF(unsigned long, obj, 0x154);
                if (link != 0) {
                    if (link != (unsigned long)((char*)e + 0xB8)) continue;
                } else {
                    unsigned char c4 = OFF(unsigned char, e, 0xC4);
                    if (!((c4 & OFF(unsigned char, k3d, 0xBD)) == 0 && (OFF(unsigned char, obj, 0x14D) & (c4 & b26)) != 0))
                        continue;
                }
                node.obj = (K3D_ShadowInstance*)obj;
                node.f64 = OFF(float, obj, 0x130);
                node.f68 = one;
                node.w6c = (flags & 0x01000000) != 0 ? OFF(unsigned long, obj, 0x138) : 0;
                unsigned char bc = OFF(unsigned char, e, 0xBC);
                if ((bc & 0x40) != 0 && (bc & 1) != 0) {
                    switch (OFF(unsigned char, e, 0xB8)) {
                    case 0:
                        if ((flags & 1) != 0) {
                            void* r20 = OFF(void*, e, 0xD0);
                            fn_80010CE0(&vec, (char*)e + 0xA8, (char*)obj + 0x108);
                            float f1 = PSVECMag(&vec);
                            if (f1 < OFF(float, r20, 0x1C)) {
                                if (f1 > zero) {
                                    float t = f1 / OFF(float, r20, 0xC);
                                    node.f68 = t;
                                    node.w6c = ABGR_u32_Interpol2Colors__FUlUlf(node.w6c, 0, t);
                                    node.f68 = one - node.f68 * node.f68;
                                }
                                float f0 = OFF(float, r20, 0xC) - f1;
                                if (node.f64 > f0) node.f64 = f0;
                                fn_8003A7FC(&vec, &vec);
                                fn_80033584(&vec, &vec);
                                if ((flags & 0x800000) != 0) fn_800BAF3C(&vec);
                                AddShadow(&node, &pos);
                                node.f68 = one;
                            }
                        }
                        break;
                    case 4:
                        if ((flags & 1) != 0) {
                            void* r20 = OFF(void*, e, 0xD0);
                            fn_80010CE0(&vec, (char*)e + 0xA8, (char*)obj + 0x108);
                            float f1 = PSVECMag(&vec);
                            float f2 = OFF(float, r20, 0x1C);
                            if (f1 < f2) {
                                float f0b = OFF(float, r20, 0xC);
                                if (f1 > f0b) node.w6c = ABGR_u32_Interpol2Colors__FUlUlf(node.w6c, 0, (f1 - f0b) / (f2 - f0b));
                                float f0c = OFF(float, r20, 0x1C) - f1;
                                if (node.f64 > f0c) node.f64 = f0c;
                                fn_80010CE0(&vec, (char*)e + 0xA8, (char*)obj + 0x108);
                                fn_8003A7FC(&vec, &vec);
                                fn_80033584(&vec, &vec);
                                if ((flags & 0x800000) != 0) fn_800BAF3C(&vec);
                                AddShadow(&node, &pos);
                            }
                        }
                        break;
                    case 2:
                        if ((flags & 2) != 0) {
                            fn_80033584(&vec, &vec);
                            if ((flags & 0x800000) != 0) fn_800BAF3C(&vec);
                            AddShadow(&node, &pos);
                        }
                        break;
                    }
                }
                if ((flags & 8) != 0 && lbl_8054E07C < 0x10) break;
            }
        }
    }
}

extern "C" void MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Vec3Rotate__FP14MTH_tt_Vector3PC14MTH_tt_Vector3fPC14MTH_tt_Vector3(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float angle, const MTH_tt_Vector3* axis);
extern "C" long MTH_b_Vec3NullEpsilon__FPC14MTH_tt_Vector3f(const MTH_tt_Vector3* v, float eps);
extern "C" float MTH_f32_Vec3Angle__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* axis);
extern "C" float f32_Sqrt__Ff(float x);
extern "C" float fn_800D65D8(float x);
extern "C" void fn_80015A34(void* box, long flag);
extern "C" void __ct__8BV_AABoxFRC10MTH_tt_Box(void* box, const void* src);
extern "C" long b_InVisiRegion__8BV_AABoxCFRC15MTH_tt_TrMatrixRC19BV_VisibilityRegionfRC12MTH_tt_Planef(void* box, const void* trm, long region, const void* plane, const void* tr, float f, float g);
extern "C" void GetDistFromPlane__8BV_AABoxCFRC15MTH_tt_TrMatrixRC12MTH_tt_PlaneRfRf(void* box, const void* trm, const void* plane, float* a, float* b);
extern "C" void AddShadowNode__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(void* node);
extern float lbl_8054E18C;
extern long lbl_8054E190;
extern void* lbl_8054E090;
extern float lbl_8054F0DC;
extern float lbl_8054F158;
extern float lbl_8054F200;
extern float lbl_8054F238;
extern float lbl_8054F3CC;
extern float lbl_8054F3D4;
extern double lbl_8054F090;
extern double lbl_8054F340;
extern char lbl_804C1A18[];

#define fn_80015FD4_V(o, i, s) fn_80015FD4((float*)(o), (const float*)(i), (s))
#define FVEC(p, off) (*(MTH_tt_Vector3*)((char*)(p) + (off)))
#define FFLT(p, off) (*(float*)((char*)(p) + (off)))
#define FMIN(a, b) ((a) < (b) ? (a) : (b))
#define FMAX(a, b) ((a) > (b) ? (a) : (b))

// NONMATCHING: 48% logic drafted from the m2c output (paired-single box code, 0x400 swap, BV_AABox size) and not verified against the asm
void K3D_renderer_FillShadow::AddShadow(K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_* n, SDW_PositionInfos* pos) {
    char* nb = (char*)n;
    char* pb = (char*)pos;
    void* obj = n->obj;
    MTH_tt_Vector3 sp10, sp1C, sp28, sp34, sp40, sp4C, sp58, sp64, sp70;
    MTH_tt_Vector3 spB4, spC0;
    char spA8[0x20];
    float f31, f30;

    if (OFF(void*, pb, 0) != obj) {
        // cache of the per-object frame in pos
        OFF(void*, pb, 0) = obj;
        void* d4 = OFF(void*, obj, 0xD4);
        void* sub = OFF(void*, d4, 4);
        ((void (*)(void*, void*))VSLOT(sub, 13))(d4, spA8);
        spB4 = FVEC(spA8, 0);
        spC0 = FVEC(spA8, 0x10);
        fn_80010CE0((MTH_tt_Vector3*)(pb + 0x10), &spC0, &spB4);
        if (OFF(unsigned long, obj, 0x11C) != 0 && (OFF(unsigned long, obj, 0xd0) & 8) == 0)
            fn_80017540((MTH_tt_Vector3*)(pb + 4), lbl_8054F078, lbl_8054F078, lbl_8054F078);
        if (!(lbl_8054F0DC < lbl_8054F060 || lbl_8054F0DC > lbl_8054F078))
            FFLT(pb, 0x24) = spC0.z * lbl_8054F0DC + spB4.z * (lbl_8054F078 - lbl_8054F0DC);
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)(pb + 0x1C), (MTH_tt_Vector3*)(pb + 0x1C), (const MTH_tt_Vector3*)((char*)obj + 0xD8), OFF(float, obj, 0x13C));
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)(pb + 0x1C), (MTH_tt_Vector3*)(pb + 0x1C), (const MTH_tt_Vector3*)((char*)obj + 0xE8), OFF(float, obj, 0x140));
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)(pb + 0x1C), (MTH_tt_Vector3*)(pb + 0x1C), (const MTH_tt_Vector3*)((char*)obj + 0xF8), OFF(float, obj, 0x144));
        fn_80017540((MTH_tt_Vector3*)(pb + 0x4C), OFF(float, obj, 0x120), OFF(float, obj, 0x124), OFF(float, obj, 0x128));
        switch (OFF(unsigned long, obj, 0x148)) {
        case 3: FFLT(pb, 0x4C) *= FFLT(pb, 4); FFLT(pb, 0x50) *= FFLT(pb, 8); break;
        case 4: FFLT(pb, 0x4C) *= FFLT(pb, 4); FFLT(pb, 0x50) *= FFLT(pb, 0xC); break;
        case 5: FFLT(pb, 0x4C) *= FFLT(pb, 8); FFLT(pb, 0x50) *= FFLT(pb, 0xC); break;
        case 0: FFLT(pb, 0x4C) *= FFLT(pb, 4); break;
        case 1: FFLT(pb, 0x4C) *= FFLT(pb, 8); break;
        case 2: FFLT(pb, 0x4C) *= FFLT(pb, 0xC); break;
        }
    }

    unsigned long mode = OFF(unsigned long, obj, 0x148);
    f31 = FFLT(pb, 0x4C);
    f30 = FFLT(pb, 0x50);
    if ((unsigned long)(mode - 3) > 2) {
        // modes 0, 1, 2 and 6: projection axis from the node's v34 rotated in the object frame
        if (mode == 0 || mode == 1 || mode == 2) {
            sp64 = FVEC(pb, 0x34);
            MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp58, &sp64, (MTH_tt_Vector3*)(nb + 0x34));
            fn_80033584(&sp58, &sp58);
            MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)(nb + 0x28), &sp64, &sp58);
            float v = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(
                (const MTH_tt_Vector3*)((char*)obj + (mode == 0 ? 0xE8 : 0xD8)), &sp58);
            if (v < lbl_8054F060) v = -v;
            if (mode == 0) f30 *= (v * FFLT(pb, 8)) + ((lbl_8054F078 - v) * FFLT(pb, 0xC));
            else if (mode == 1) f30 *= (v * FFLT(pb, 4)) + ((lbl_8054F078 - v) * FFLT(pb, 0xC));
            else f30 *= (v * FFLT(pb, 4)) + ((lbl_8054F078 - v) * FFLT(pb, 8));
        } else if (mode == 6) {
            sp70 = FVEC(nb, 0x34);
            if (sp70.z < lbl_8054F060) sp70.z = -sp70.z;
            float t1 = f32_Sqrt__Ff((FFLT(pb, 4) * FFLT(pb, 4)) + (FFLT(pb, 8) * FFLT(pb, 8)));
            f30 *= t1;
            float t2 = FFLT(pb, 0xC) * f32_Sqrt__Ff(lbl_8054F078 - (sp70.z * sp70.z));
            f31 *= (sp70.z * t1) + t2;
            fn_80015FD4_V(&sp40, (const MTH_tt_Vector3*)((char*)obj + 0xF8), t2);
            float d = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp40, (const MTH_tt_Vector3*)(nb + 0x34));
            if (d < lbl_8054F3CC && d > lbl_8054F3D4)
                MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp58, (const MTH_tt_Vector3*)((char*)obj + 0xF8), (const MTH_tt_Vector3*)(nb + 0x34));
            else
                MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp58, (const MTH_tt_Vector3*)((char*)obj + 0xD8), (const MTH_tt_Vector3*)(nb + 0x34));
            fn_80033584(&sp58, &sp58);
            MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp64, &sp58, (const MTH_tt_Vector3*)(nb + 0x34));
            MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)(nb + 0x28), &sp58, &sp64);
        }
    } else {
        // modes 3, 4, 5: the frame comes from the pos cache (v28 / v34 / v40 as the axes)
        sp58 = FVEC(pb, 0x28);
        sp64 = FVEC(pb, 0x34);
        *(MTH_tt_Vector3*)(nb + 0x28) = FVEC(pb, 0x40);
        if (MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)(nb + 0x28), (MTH_tt_Vector3*)(nb + 0x34)) < lbl_8054F060)
            fn_8003A7FC((MTH_tt_Vector3*)(nb + 0x28), (MTH_tt_Vector3*)(nb + 0x28));
        if (mode == 3) sp70 = *(MTH_tt_Vector3*)(nb + 0x28);
        else if (mode == 4) sp70 = sp64;
        else if (mode == 5) sp70 = sp58;
        fn_80010CE0(&sp10, (MTH_tt_Vector3*)(nb + 0x34), (MTH_tt_Vector3*)(nb + 0x28));
        if (MTH_b_Vec3NullEpsilon__FPC14MTH_tt_Vector3f(&sp10, lbl_8054F238) == 0) {
            MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp4C, (MTH_tt_Vector3*)(nb + 0x34), (MTH_tt_Vector3*)(nb + 0x28));
            if (MTH_b_Vec3NullEpsilon__FPC14MTH_tt_Vector3f(&sp4C, lbl_8054F238) == 0) {
                float ang = MTH_f32_Vec3Angle__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)(nb + 0x34), (MTH_tt_Vector3*)(nb + 0x28), &sp4C);
                if (ang != lbl_8054F060) {
                    MTH_Vec3Rotate__FP14MTH_tt_Vector3PC14MTH_tt_Vector3fPC14MTH_tt_Vector3(&sp58, &sp58, ang, &sp4C);
                    MTH_Vec3Rotate__FP14MTH_tt_Vector3PC14MTH_tt_Vector3fPC14MTH_tt_Vector3(&sp64, &sp64, ang, &sp4C);
                    MTH_Vec3Rotate__FP14MTH_tt_Vector3PC14MTH_tt_Vector3fPC14MTH_tt_Vector3((MTH_tt_Vector3*)(nb + 0x28), (MTH_tt_Vector3*)(nb + 0x28), ang, &sp4C);
                }
            }
        }
    }

    if ((OFF(unsigned long, obj, 0xd0) & 0x800) != 0) {
        fn_8003A7FC(&sp64, &sp64);
        fn_8003A7FC(&sp58, &sp58);
    }
    if ((OFF(unsigned long, obj, 0xd0) & 0x400) != 0) {
        float tmp = f30;
        f30 = f31;
        f31 = tmp;
    }
    {
        float d64 = -MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp64, (MTH_tt_Vector3*)(nb + 0x34));
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&sp64, &sp64, (MTH_tt_Vector3*)(nb + 0x34), d64);
        float d58 = -MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp58, (MTH_tt_Vector3*)(nb + 0x34));
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&sp58, &sp58, (MTH_tt_Vector3*)(nb + 0x34), d58);
    }
    fn_80015FD4_V(&sp64, &sp64, f31);
    fn_80015FD4_V(&sp58, &sp58, f30);
    if (MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)(nb + 0x28), (MTH_tt_Vector3*)(nb + 0x34)) < lbl_8054F060)
        fn_8003A7FC((MTH_tt_Vector3*)(nb + 0x28), (MTH_tt_Vector3*)(nb + 0x28));
    if ((OFF(unsigned long, obj, 0xd0) & 0x20000000) != 0) {
        fn_80010CE0((MTH_tt_Vector3*)(nb + 0x10), (MTH_tt_Vector3*)(nb + 4), (MTH_tt_Vector3*)(pb + 0x10));
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)(nb + 0x1C), (MTH_tt_Vector3*)(nb + 4), (MTH_tt_Vector3*)(pb + 0x10));
    } else {
        fn_80017540((MTH_tt_Vector3*)(nb + 0x10), lbl_8054F158, lbl_8054F158, lbl_8054F158);
        fn_80017540((MTH_tt_Vector3*)(nb + 0x1C), lbl_8054F200, lbl_8054F200, lbl_8054F200);
    }
    fn_80015FD4_V(&sp70, (MTH_tt_Vector3*)(nb + 0x34), FFLT(nb, 0x64));

    // the eight corners of the box, each extended by the projection offsets
    for (int k = 7; k >= 0; k--) {
        sp34 = FVEC(nb, 4);
        if ((k & 1) != 0) MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp34, &sp34, &sp58);
        else fn_80010CE0(&sp34, &sp34, &sp58);
        if ((k & 2) != 0) MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp34, &sp34, &sp64);
        else fn_80010CE0(&sp34, &sp34, &sp64);
        if ((k & 4) != 0) MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp34, &sp34, (MTH_tt_Vector3*)(nb + 0x28));
        else fn_80010CE0(&sp34, &sp34, (MTH_tt_Vector3*)(nb + 0x28));
        float* o = &sp70.x;
        float* v = &sp34.x;
        for (int c = 0; c < 3; c++) {
            float lo = FFLT(nb, 0x10 + 4 * c);
            float hi = FFLT(nb, 0x1C + 4 * c);
            if (o[c] < lbl_8054F060) {
                lo = FMIN(lo, v[c] + o[c]);
                hi = FMAX(hi, v[c]);
            } else {
                lo = FMIN(lo, v[c]);
                hi = FMAX(hi, v[c] + o[c]);
            }
            FFLT(nb, 0x10 + 4 * c) = lo;
            FFLT(nb, 0x1C + 4 * c) = hi;
        }
    }

    fn_80015FD4_V(&sp70, (MTH_tt_Vector3*)(nb + 0x34), -OFF(float, obj, 0x12C));
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)(nb + 4), (MTH_tt_Vector3*)(nb + 4), &sp70);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)(nb + 0x10), (MTH_tt_Vector3*)(nb + 0x10), &sp70);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)(nb + 0x1C), (MTH_tt_Vector3*)(nb + 0x1C), &sp70);

    char box[0x40];
    __ct__8BV_AABoxFRC10MTH_tt_Box(box, nb + 4);
    float vis = lbl_8054E18C;
    if ((OFF(unsigned long, lbl_8054E090, 0x28C) & 8) != 0)
        vis = FMIN(vis, OFF(float, obj, 0x20));
    if (b_InVisiRegion__8BV_AABoxCFRC15MTH_tt_TrMatrixRC19BV_VisibilityRegionfRC12MTH_tt_Planef(
            box, (char*)obj + 0x28, lbl_8054E190, lbl_804C1A18 + 0x40, obj, vis, OFF(float, lbl_8054E178, 0x1ABC8)) != 0) {
        float f29 = lbl_8054F078;
        float d8 = OFF(float, lbl_8054E178, 0xD8);
        float d4 = OFF(float, lbl_8054E178, 0xD4);
        if (d8 != lbl_8054F060 || d4 != lbl_8054F060) {
            if (d8 == d4) {
                float a = 0.0f, b = 0.0f;
                GetDistFromPlane__8BV_AABoxCFRC15MTH_tt_TrMatrixRC12MTH_tt_PlaneRfRf(box, (char*)obj + 0x28, lbl_804C1A18 + 0x40, &a, &b);
                a = -a;
                if (a > d4 && a < d8) {
                    float t = lbl_8054F078 + ((d4 - a) / (d8 - d4));
                    float c = (-t >= 0.0f) ? (float)lbl_8054F340 : t;
                    f29 = ((c - lbl_8054F078) >= 0.0f) ? (float)lbl_8054F090 : c;
                } else {
                    f29 = lbl_8054F060;
                }
            }
        }
        if (f29 > lbl_8054F060) {
            MTH_tt_Vector3 n58, n64;
            fn_80033584(&n58, &sp58);
            fn_80033584(&n64, &sp64);
            float k30 = lbl_8054F0DC * MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&n58, &n64);
            fn_80015FD4_V(&sp70, &n64, k30 * PSVECMag(&sp58));
            fn_80015FD4_V(&n64, &n58, k30 * PSVECMag(&sp64));
            fn_80010CE0((MTH_tt_Vector3*)(nb + 0x40), &sp58, &sp70);
            fn_80010CE0((MTH_tt_Vector3*)(nb + 0x4C), &sp64, &n64);
            float m1 = PSVECMag((MTH_tt_Vector3*)(nb + 0x4C));
            float r1 = fn_800D65D8(m1);
            OFF(float, nb, 0x5C) = r1;
            fn_80015FD4_V((MTH_tt_Vector3*)(nb + 0x4C), (MTH_tt_Vector3*)(nb + 0x4C), r1);
            float m2 = PSVECMag((MTH_tt_Vector3*)(nb + 0x40));
            float r2 = fn_800D65D8(m2);
            OFF(float, nb, 0x58) = r2;
            fn_80015FD4_V((MTH_tt_Vector3*)(nb + 0x40), (MTH_tt_Vector3*)(nb + 0x40), r2);
            OFF(float, nb, 0x60) = fn_800D65D8(FFLT(nb, 0x64));
            if ((OFF(unsigned long, obj, 0xd0) & 0x80000) != 0) {
                OFF(unsigned char, nb, 0x70) = 0x11;
                ABGR_U32_SquareComp__FPUlUc((unsigned long*)(nb + 0x6C), 0x18);
                ABGR_U32_SquareComp__FPUlUc((unsigned long*)(nb + 0x6C), 0x10);
                ABGR_U32_SquareComp__FPUlUc((unsigned long*)(nb + 0x6C), 8);
            } else {
                OFF(unsigned char, nb, 0x70) = 6;
                OFF(unsigned long, nb, 0x6C) = OFF(unsigned long, nb, 0x6C) ^ 0xFFFFFF00;
            }
            if (f29 < lbl_8054F078) {
                float f64 = FFLT(nb, 0x64);
                if (f64 > lbl_8054F078) f29 = lbl_8054F078 + ((f29 - lbl_8054F078) / f64);
                ABGR_U32_BlendComp__FPUlfUc((unsigned long*)(nb + 0x6C), f29, 0x18);
                ABGR_U32_BlendComp__FPUlfUc((unsigned long*)(nb + 0x6C), f29, 0x10);
                ABGR_U32_BlendComp__FPUlfUc((unsigned long*)(nb + 0x6C), f29, 8);
            }
            OFF(unsigned long, nb, 0x6C) = (OFF(unsigned long, nb, 0x6C) & 0xFFFFFF00) | 0xFF;
            AddShadowNode__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(nb);
        }
    }
    fn_80015A34(box, -1);
}

// Squares one 8-bit channel of an ABGR word (c*c/255 + 0.5), keeping the other channels.
// NONMATCHING: 95% constant pool order in the square term
extern "C" void ABGR_U32_SquareComp__FPUlUc(unsigned long* p, unsigned char shift) {
    unsigned long mask = 0xff << shift;
    unsigned long v = *p;
    unsigned long c = (v & mask) >> shift;
    c &= 0xff;
    unsigned long r = (long)(lbl_8054F368 * (float)(c * c) + lbl_8054F0DC);
    *p = (v & ~mask) | ((r & 0xff) << shift);
}

// Scales one 8-bit channel of an ABGR word by f (+0.5 rounding), keeping the other channels.
// NONMATCHING: 99% register allocation
extern "C" void ABGR_U32_BlendComp__FPUlfUc(unsigned long* p, float f, unsigned char shift) {
    unsigned long mask = 0xff << shift;
    unsigned long v = *p;
    unsigned long c = (v & mask) >> shift;
    c &= 0xff;
    unsigned long r = (long)(f * (float)c + lbl_8054F0DC);
    *p = (v & ~mask) | ((r & 0xff) << shift);
}

extern char lbl_804A807C[0x480];            // K3D heap manager
extern void* __vt__24K3D_renderer_BasicShadow[];
extern void* __vt__20K3D_renderer_WiiGlow[];
extern void* __vt__26K3D_renderer_WiiRefraction[];
extern void* __vt__21K3D_renderer_WiiWater[];
extern void* __vt__32K3D_renderer_OcclusionSilhouette[];
extern "C" void __ct__12K3D_rendererFUl(void* self, unsigned long mask);
extern "C" void* __ct__18K3D_renderer_BasicFv(void* self);
extern "C" void* __dt__24K3D_renderer_BasicShadowFv(void* self, short del);
extern "C" void fn_800403C4(void* heap, void* p);

// NONMATCHING: 95% register allocation around the base destructor call
extern "C" void* __dt__23K3D_renderer_FillShadowFv(void* self, short del) {
    if (self != 0) {
        OFF(void*, self, 0) = (void*)__vt__23K3D_renderer_FillShadow;
        ((void (*)(void*))VSLOT(self, 6))(self);
        __dt__24K3D_renderer_BasicShadowFv(self, 0);
        if (del > 0) fn_800403C4((void*)lbl_804A807C, self);
    }
    return self;
}

extern "C" void* __ct__20K3D_renderer_WiiGlowFv(void* self) {
    __ct__12K3D_rendererFUl(self, 0xffffffff);
    OFF(void*, self, 0) = (void*)__vt__20K3D_renderer_WiiGlow;
    OFF(unsigned char, self, 0x45) = 0;
    OFF(unsigned char, self, 0x46) = 0;
    OFF(unsigned char, self, 0x47) = 0;
    OFF(unsigned long, self, 0x14) = 0x20;
    OFF(long, self, 0x8) = 1;
    OFF(long, self, 0xc) = 1;
    OFF(unsigned long, self, 0x10) = 0x64801002;
    OFF(long, self, 0xa0) = 0;
    OFF(long, self, 0xa4) = 0;
    OFF(long, self, 0xa8) = 0;
    OFF(long, self, 0xac) = 0;
    OFF(long, self, 0xb0) = 0;
    OFF(long, self, 0xb4) = 0;
    return self;
}

// unnamed (R4 inferred: K3D_renderer_WiiGlow::SetGlobalGlow(unsigned long))
extern "C" void fn_80207A84(void* self, unsigned long v) {
    OFF(unsigned long, self, 0xb0) = v;
}

// NONMATCHING: 100% bytes differ, same logic
extern "C" void* __ct__26K3D_renderer_WiiRefractionFv(void* self) {
    __ct__12K3D_rendererFUl(self, 0xffffffff);
    OFF(void*, self, 0) = (void*)__vt__26K3D_renderer_WiiRefraction;
    OFF(unsigned char, self, 0x45) = 0;
    OFF(unsigned char, self, 0x46) = 0;
    OFF(unsigned long, self, 0x14) = 0x400010;
    OFF(long, self, 0x8) = 1;
    OFF(long, self, 0xc) = 1;
    OFF(unsigned long, self, 0x10) = 0x64801002;
    return self;
}

extern "C" void* __ct__21K3D_renderer_WiiWaterFv(void* self) {
    __ct__12K3D_rendererFUl(self, 0xffffffff);
    OFF(void*, self, 0) = (void*)__vt__21K3D_renderer_WiiWater;
    OFF(unsigned char, self, 0x45) = 0;
    OFF(unsigned char, self, 0x46) = 0;
    OFF(unsigned char, self, 0x47) = 0;
    OFF(unsigned char, self, 0x48) = 0;
    OFF(unsigned char, self, 0x49) = 0;
    OFF(unsigned long, self, 0x14) = 0x200000;
    OFF(long, self, 0x8) = 1;
    OFF(long, self, 0xc) = 1;
    OFF(unsigned long, self, 0x10) = 0x64801002;
    return self;
}

extern "C" void* __ct__32K3D_renderer_OcclusionSilhouetteFv(void* self) {
    __ct__18K3D_renderer_BasicFv(self);
    OFF(void*, self, 0) = (void*)__vt__32K3D_renderer_OcclusionSilhouette;
    OFF(unsigned char, self, 0x50) = 0;
    OFF(unsigned long, self, 0x14) = 0x100;
    OFF(long, self, 0x8) = 1;
    OFF(long, self, 0xc) = 1;
    OFF(unsigned long, self, 0x10) = 0x64801002;
    return self;
}

struct K3D_IndexBufferSet;
struct K3D_DLContext;
struct K3D_IndexBufferElementParam { char p0[0xc]; unsigned short* tbl; };   // +0xc: table pointer

extern "C" unsigned long fn_8027635C(const K3D_IndexBufferSet* set);
extern "C" unsigned long fn_802763C4(const K3D_IndexBufferSet* set);
extern "C" unsigned long fn_8027642C(const K3D_IndexBufferSet* set);
extern "C" unsigned long fn_80276494(const K3D_IndexBufferSet* set);
extern "C" unsigned long fn_802764FC(const K3D_IndexBufferSet* set);
extern "C" unsigned long fn_80276564(const K3D_IndexBufferSet* set);

// Vertex size of one display-list vertex from the attribute flags (0x20 / 0x8 / 0x10 / 0x2 / 0x4 bits).
unsigned long DrawLevel_CalcVertexStride(unsigned long flags, const K3D_IndexBufferSet* set) {
    unsigned long size = fn_8027635C(set);
    if ((flags & 0x20) != 0) size += fn_802763C4(set);
    if ((flags & 0x8) != 0) size += fn_8027642C(set);
    if ((flags & 0x10) != 0) size += fn_80276494(set);
    if ((flags & 0x2) != 0) {
        size += fn_802764FC(set);
        if ((flags & 0x4) != 0) size += fn_80276564(set);
    }
    return size;
}

// Index of one vertex in a display list: 8-bit when the component count (flags) is 1, else 16-bit.
unsigned long GetMtxIdxFromDL(const unsigned char* dl, unsigned int i, const K3D_IndexBufferSet* set,
                              const K3D_DLContext* ctx, unsigned long stride,
                              const K3D_IndexBufferElementParam* p) {
    unsigned long off = stride * i;
    if (fn_8027635C(set) == 1) return dl[off];
    return *(const unsigned short*)(dl + off);
}

// GX write-gather pipe (0xCC008000): byte and halfword writes.
#define WGL_PIPE8(v) (*(volatile unsigned char*)0xCC008000 = (unsigned char)(v))
#define WGL_PIPE16(v) (*(volatile unsigned short*)0xCC008000 = (unsigned short)(v))
// One attribute value: a single byte when its size is 1, else a halfword.
#define WGL_EMIT(sz, ptr) do { unsigned long e1_ = ((sz) == 1); if (e1_ != 0) WGL_PIPE8(*(const unsigned char*)(ptr));     else WGL_PIPE16(*(const unsigned short*)(ptr)); } while (0)

// Writes one vertex of a display list (or the padding byte when pad is set) to the GX pipe; flags select the
// attributes emitted, ep->+4 selects the ones that advance the read pointer.
// NONMATCHING: 91% size-compare boolean kept in r0 vs r4 and the trailing padding branch order
extern "C" void fn_80207CD4(unsigned char* base, unsigned long i, unsigned long flags, const K3D_IndexBufferSet* set,
                            const K3D_IndexBufferElementParam* ep, unsigned long stride, unsigned long unused,
                            unsigned long pad) {
    unsigned long fl2 = *(const unsigned long*)((const char*)ep + 4);
    const unsigned char* p = base + stride * i;
    WGL_EMIT(fn_8027635C(set), p);
    p += fn_8027635C(set);
    if ((flags & 0x20) != 0) {
        WGL_EMIT(fn_802763C4(set), p);
    } else if (pad != 0) {
        WGL_PIPE8(0);
    }
    if ((fl2 & 0x20) != 0) p += fn_802763C4(set);
    if ((flags & 0x8) != 0) WGL_EMIT(fn_8027642C(set), p);
    if ((fl2 & 0x8) != 0) p += fn_8027642C(set);
    if ((flags & 0x10) != 0) WGL_EMIT(fn_80276494(set), p);
    if ((fl2 & 0x10) != 0) p += fn_80276494(set);
    if ((flags & 0x2) != 0) {
        WGL_EMIT(fn_802764FC(set), p);
        if ((flags & 0x4) != 0) {
            unsigned long off = fn_802764FC(set);
            WGL_EMIT(fn_80276494(set), p + off);
        }
    }
}

// One index slot: a byte when the slot's index size (obj +0xC) is 1, else a halfword; k = base + j.
#define WGL_SLOT_EMIT(obj_, arr_, k_) do { if ((((const WGL_IdxObj_*)(obj_))->n - 1) == 0)     WGL_PIPE8(((const unsigned char*)(arr_))[k_]);     else WGL_PIPE16(((const unsigned short*)(arr_))[k_]); } while (0)

// NONMATCHING: 75% the caller passes a sixth argument (pad, r8 = 0 at the only call site) that the 5-arg mangled symbol lacks, so the trailing pad branch is omitted; register allocation of the slot loads differs
void SendSubStripVtxData(unsigned int i, unsigned int j, unsigned long flags, const WGL_IndexData& d,
                         const K3D_IndexBufferElementParam* ep) {
    unsigned long k = j + *(const unsigned short*)((const char*)ep->tbl + i * 4);
    WGL_SLOT_EMIT(d.obj[0], d.arr[0], k);
    if ((flags & 0x20) != 0) WGL_SLOT_EMIT(d.obj[1], d.arr[1], k);
    if ((flags & 0x8) != 0) WGL_SLOT_EMIT(d.obj[2], d.arr[2], k);
    if ((flags & 0x10) != 0) WGL_SLOT_EMIT(d.obj[3], d.arr[3], k);
    if ((flags & 0x2) != 0) WGL_SLOT_EMIT(d.obj[4], d.arr[4], k);
    if ((flags & 0x4) != 0) WGL_SLOT_EMIT(d.obj[5], d.arr[5], k);
}

// Matrix index of vertex j of primitive i: the base comes from the u16 table of the element parameter.
// NONMATCHING: 99% register allocation
unsigned long GetMtxIdx(unsigned int i, unsigned int j, const WGL_IndexData& d, const K3D_IndexBufferElementParam* p) {
    unsigned long base = *(const unsigned short*)((const char*)p->tbl + i * 4);
    unsigned long k = j + base;
    if (((const WGL_IdxObj_*)d.obj[0])->n == 1) return ((const unsigned char*)d.arr[0])[k];
    return ((const unsigned short*)d.arr[0])[k];
}

struct K3D_VertexBufferManager_WII { char pad[0x1c]; unsigned long dirty; void FlushCache(); };
void WGL_GetIndexData(K3D_S* k, WGL_IndexData* d, unsigned long idx);
void WGL_SetVtxDesc(enum _GXAttr attr, enum _GXAttrType type);
#define SETDESC(a, t) WGL_SetVtxDesc((enum _GXAttr)(a), (enum _GXAttrType)(t))

extern "C" void GXClearVtxDesc();
extern "C" void GXBegin(unsigned long prim, unsigned long vtxfmt, unsigned short nverts);
extern "C" void GXBeginDisplayList(void* list, unsigned long size);
extern "C" unsigned long GXEndDisplayList();
extern "C" void GXCallDisplayList(void* list, unsigned long size);
extern "C" void fn_80277294(void* mgr, void* vb, unsigned long size);
extern "C" void fn_802C38E0(void* p, unsigned long size);
extern "C" void fn_80276680(void* set);
extern "C" void* fn_80276AB8(void* set, unsigned long idx);
extern "C" long fn_80276B70(void* set, unsigned long idx);
extern "C" void fn_80276BB0(void* set, unsigned long idx);
extern "C" void* fn_80276B1C(void* set, long a, unsigned long flags, unsigned long idx, unsigned long c, unsigned long size);
extern "C" void* CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(void* mgr, unsigned long size, unsigned long kind);
extern "C" void SendIBVtxData__FUiUlRC13WGL_IndexData(unsigned long i, unsigned long flags, const WGL_IndexData& d);
extern "C" void fn_80208A24(void* unused, const char* s, unsigned long* out);

// Draws one WGL level group. Type 4 writes the raw index stream straight to the GX pipe. Other types build a cached
// display list (a 0x40-byte entry with two static vertex buffers) on the first use and then call it.
// NONMATCHING: 81% logic from the m2c draft; cache layout and index-slot masks not verified against the asm
void WGL_DrawLevel_Generic(unsigned long arg0) {
    char* K = (char*)lbl_8054E178;
    char* set = (char*)OFF(void*, K, 0x410);
    if (set == 0) return;
    char* ent = (char*)OFF(void*, set, 8) + arg0 * 0x10;
    if (OFF(unsigned short, ent, 6) == 0) return;
    unsigned long var26 = OFF(unsigned long, K, 0x424);
    unsigned short type = OFF(unsigned short, set, 0x12);
    unsigned long prim = 0x90;
    if (type == 1) prim = 0x98;
    else if (type == 3) prim = 0x80;
    unsigned long saved = *(unsigned long*)lbl_8054E1C8;
    WGL_IndexData d;
    memset(&d, 0, 0x34);
    long hasIdx = OFF(unsigned short, set, 0x10) != 0;
    ((K3D_VertexBufferManager_WII*)OFF(void*, K, 0x8E0))->FlushCache();
    char* cache = 0;
    long built = 0;
    unsigned long bytes = 0;
    bool isType4 = (type == 4);
    if (!isType4 && (OFF(unsigned long, set, 0x14) >> 24) != 0) {
        if (hasIdx) {
            WGL_GetIndexData((K3D_S*)K, &d, OFF(unsigned long, ent, 4));
            var26 |= 0x3E;
            if (d.arr[1] == 0) var26 &= 0xFFFFFFDF;
            if (d.obj[2] == 0) var26 &= 0xFFFFFFF7;
            if (d.obj[3] == 0) var26 &= 0xFFFFFFEF;
            if (d.obj[4] == 0) var26 &= 0xFFFFFFFD;
            if (d.obj[5] == 0) var26 &= 0xFFFFFFFB;
        }
        if (hasIdx && fn_80276B70(set, arg0) == 0) {
            fn_80276BB0(set, arg0);
            cache = 0;
        } else {
            cache = (char*)fn_80276AB8(set, arg0);
        }
        if (cache == 0) {
            built = 1;
            unsigned long sz = fn_8027635C((const K3D_IndexBufferSet*)set);
            if ((var26 & 0x20) != 0) sz += fn_802763C4((const K3D_IndexBufferSet*)set);
            if ((var26 & 8) != 0) sz += fn_8027642C((const K3D_IndexBufferSet*)set);
            if ((var26 & 0x10) != 0) sz += fn_80276494((const K3D_IndexBufferSet*)set);
            if ((var26 & 2) != 0) sz += fn_802764FC((const K3D_IndexBufferSet*)set);
            if ((var26 & 4) != 0) sz += fn_80276564((const K3D_IndexBufferSet*)set);
            bytes = ((sz * OFF(unsigned short, ent, 6)) + 0x5F) & 0xFFFFFFE0;
            cache = (char*)fn_80276B1C(set, 0, var26, arg0, 0x40, bytes);
            OFF(void*, cache, 8) = CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(OFF(void*, K, 0x8E0), 0x40, 0);
        }
    }

    if (isType4) {
        memset((char*)lbl_8054E1C8 + 0x34, 0, 0x50);
        GXClearVtxDesc();
        SETDESC(9, 3);
        if ((var26 & 0x20) != 0) SETDESC(0xA, 3);
        if ((var26 & 8) != 0) SETDESC(0xB, 3);
        if ((var26 & 0x10) != 0) SETDESC((var26 & 8) != 0 ? 0xC : 0xB, 3);
        if ((var26 & 2) != 0) {
            SETDESC(0xD, 3);
            if ((var26 & 4) != 0) SETDESC(0xE, 3);
        }
        unsigned short v20 = OFF(unsigned short, ent, 4);
        GXBegin(prim, 6, OFF(unsigned short, ent, 6));
        for (unsigned long i = 0; i < OFF(unsigned short, ent, 6); i++) {
            WGL_PIPE16(v20);
            if ((var26 & 0x20) != 0) WGL_PIPE16(v20);
            if ((var26 & 8) != 0) WGL_PIPE16(v20);
            if ((var26 & 0x10) != 0) WGL_PIPE16(v20);
            if ((var26 & 2) != 0) {
                WGL_PIPE16(v20);
                if ((var26 & 4) != 0) WGL_PIPE16(v20);
            }
            v20 += 1;
        }
        return;
    }

    if (built != 0 && cache != 0) {
        *(unsigned long*)lbl_8054E1C8 = 1;
        unsigned long listAddr = 0;
        fn_80208A24(OFF(void*, K, 0x8E0), (const char*)OFF(void*, cache, 8), &listAddr);
        GXBeginDisplayList((void*)listAddr, OFF(unsigned long, OFF(void*, cache, 8), 0x14));
    }
    if (built != 0 || cache == 0) {
        memset((char*)lbl_8054E1C8 + 0x34, 0, 0x50);
        GXClearVtxDesc();
        unsigned long f = (fn_8027635C((const K3D_IndexBufferSet*)set) == 1) ? 2 : 3;
        SETDESC(9, f);
        if ((var26 & 0x20) != 0) SETDESC(0xA, (fn_802763C4((const K3D_IndexBufferSet*)set) == 1) ? 2 : 3);
        if ((var26 & 8) != 0) SETDESC(0xB, (fn_8027642C((const K3D_IndexBufferSet*)set) == 1) ? 2 : 3);
        if ((var26 & 0x10) != 0)
            SETDESC((var26 & 8) != 0 ? 0xC : 0xB, (fn_80276494((const K3D_IndexBufferSet*)set) == 1) ? 2 : 3);
        if ((var26 & 2) != 0) {
            SETDESC(0xD, (fn_802764FC((const K3D_IndexBufferSet*)set) == 1) ? 2 : 3);
            if ((var26 & 4) != 0) SETDESC(0xE, (fn_80276564((const K3D_IndexBufferSet*)set) == 1) ? 2 : 3);
        }
    }
    if (built != 0 && cache != 0) {
        void* vb8 = OFF(void*, cache, 8);
        fn_80277294(OFF(void*, K, 0x8E0), vb8, GXEndDisplayList());
        fn_802C38E0(OFF(void*, vb8, 0x28), OFF(unsigned long, vb8, 0x14));
        OFF(void*, cache, 0xC) = CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(OFF(void*, K, 0x8E0), bytes, 0);
        unsigned long listAddr = 0;
        fn_80208A24(OFF(void*, K, 0x8E0), (const char*)OFF(void*, cache, 0xC), &listAddr);
        GXBeginDisplayList((void*)listAddr, OFF(unsigned long, OFF(void*, cache, 0xC), 0x14));
    }
    if (built != 0 || cache == 0) {
        if (hasIdx) WGL_GetIndexData((K3D_S*)K, &d, OFF(unsigned long, ent, 4));
        else DrawLevel_CalcVertexStride(OFF(unsigned long, fn_80276AB8(set, arg0), 4), (const K3D_IndexBufferSet*)set);
        unsigned short strips = OFF(unsigned short, ent, 8);
        if (strips != 0) {
            unsigned long i = 0;
            unsigned long off = 0;
            while (i < strips) {
                char* rec = (char*)OFF(void*, ent, 0xC) + off;
                GXBegin(prim, 6, OFF(unsigned short, rec, 2));
                unsigned long j = 0;
                while (j < OFF(unsigned short, rec, 2)) {
                    SendSubStripVtxData(i, j, var26, d, (const K3D_IndexBufferElementParam*)ent);
                    j++;
                }
                i++;
                off += 4;
            }
        } else {
            GXBegin(prim, 6, OFF(unsigned short, ent, 6));
            for (unsigned long k = 0; k < OFF(unsigned short, ent, 6); k++) SendIBVtxData__FUiUlRC13WGL_IndexData(k, var26, d);
        }
    }
    if (built != 0 && cache != 0) {
        unsigned long tail = GXEndDisplayList();
        OFF(unsigned char, ent, 0xA) = 1;
        fn_80276680(set);
        void* vbC = OFF(void*, cache, 0xC);
        fn_80277294(OFF(void*, K, 0x8E0), vbC, tail);
        fn_802C38E0(OFF(void*, vbC, 0x28), OFF(unsigned long, vbC, 0x14));
        *(unsigned long*)lbl_8054E1C8 = saved;
    }
    if (cache != 0 && OFF(unsigned long, OFF(void*, cache, 0xC), 0x14) != 0) {
        GXCallDisplayList(OFF(void*, OFF(void*, cache, 8), 0x28), OFF(unsigned long, OFF(void*, cache, 8), 0x14));
        GXCallDisplayList(OFF(void*, OFF(void*, cache, 0xC), 0x28), OFF(unsigned long, OFF(void*, cache, 0xC), 0x14));
    }
}


extern "C" void GXInvalidateVtxCache();
extern "C" void PPCSync();
extern "C" void GXSetVtxDesc(enum _GXAttr attr, enum _GXAttrType type);
extern "C" void DCInvalidateRange(void* p, unsigned long n);

void K3D_VertexBufferManager_WII::FlushCache() {
    if (dirty != 0) {
        GXInvalidateVtxCache();
        PPCSync();
    }
    dirty = 0;
}


// Fills the six index-array slots of d from the K3D index buffers (stride at +0xC, base at +0x14); once per d.
#define WGL_IDX_SLOT(i, off) do { void* o_ = OFF(void*, k, off); d->obj[i] = o_;     d->arr[i] = o_ != 0 ? (void*)(OFF(char*, o_, 0x14) + idx * OFF(unsigned long, o_, 0xc)) : 0; } while (0)

void WGL_GetIndexData(K3D_S* k, WGL_IndexData* d, unsigned long idx) {
    if (d->ready != 0) return;
    d->ready = 1;
    WGL_IDX_SLOT(0, 0x1AF8C);
    WGL_IDX_SLOT(1, 0x1AFA0);
    WGL_IDX_SLOT(2, 0x1AF98);
    WGL_IDX_SLOT(3, 0x1AF9C);
    WGL_IDX_SLOT(4, 0x1AF90);
    WGL_IDX_SLOT(5, 0x1AF94);
}

// Caches the vertex attribute format per attribute (lbl_8054E1C8 +0x34 + 4*attr); only sent when it changes or force is set.
// NONMATCHING: 99% register allocation of the cache compare
void WGL_SetVtxDesc(enum _GXAttr attr, enum _GXAttrType type) {
    long off = attr * 4;
    char* base = (char*)lbl_8054E1C8;
    if (OFF(long, base + off, 0x34) != type || OFF(long, base, 0) != 0) {
        GXSetVtxDesc(attr, type);
        OFF(long, base, off + 0x34) = type;
    }
}

// NONMATCHING: 77% tail call emitted, but the two loads of the start address are ordered differently
extern "C" void fn_80208A24(void* unused, const char* s, unsigned long* out) {
    *out = OFF(unsigned long, s, 0x28);
    return DCInvalidateRange((void*)OFF(unsigned long, s, 0x28), OFF(unsigned long, s, 0x14));
}
