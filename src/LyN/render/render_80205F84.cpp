// K3D_renderer_FillShadow (shadow fill pass), WGL blend mode, WiiGlow / WiiRefraction / OcclusionSilhouette
// constructors and the WGL display-list index helpers (0x80205F84-0x80208A38, part of the renderer TU).
// Shadow stack entries are 0x78 bytes (K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_, see render_80204BF8.cpp).
#include "LyN/lyn.h"

enum _GXBlendMode { _GX_BM_NONE_ = 0, _GX_BM_BLEND_ = 1, _GX_BM_LOGIC_ = 2, _GX_BM_SUBTRACT_ = 3 };
enum _GXBlendFactor { _GX_BF_ZERO_ = 0 };
enum _GXLogicOp { _GX_LO_CLEAR_ = 0 };
enum _GXAttr { _GX_VA_NULL_ = 0, GX_VA_POS = 9, GX_VA_NRM = 10, GX_VA_CLR0 = 11, GX_VA_CLR1 = 12, GX_VA_TEX0 = 13, GX_VA_TEX1 = 14 };
enum _GXAttrType { _GX_NONE_ = 0, GX_DIRECT = 1, GX_INDEX8 = 2, GX_INDEX16 = 3 };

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
// Paired-single vector copy through a compiler-allocated temporary (the lyn.h macro hard-codes f0, which keeps the
// allocator off f0 for the whole function).
#define VCOPY(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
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
        char pad04[0x30];           // 0x04..0x33: position, box
        MTH_tt_Vector3 dir;         // 0x34 projection direction (filled by ComputeShadows)
        char pad40[0x24];           // 0x40..0x63: U/V vectors, scales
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

// Virtual slots of the renderer (this) and of the K3D_S root through real classes (slot N is at +8+4*N).
struct FSRP_ {
    virtual void r0(); virtual void r1(); virtual void r2(); virtual void r3(); virtual void r4(); virtual void r5();
    virtual void StartPass(); virtual void EndPass();
};
struct K3DSVT_ {
    virtual void r0(); virtual void r1(); virtual void r2(); virtual void r3(); virtual void r4(); virtual void r5();
    virtual void r6(); virtual void SetFlags(long a, long b);
    virtual void r8(); virtual void r9(); virtual void r10(); virtual void r11(); virtual void r12(); virtual void r13();
    virtual void r14(); virtual void r15(); virtual void r16(); virtual void r17(); virtual void r18(); virtual void r19();
    virtual void r20(); virtual void r21(); virtual void r22(); virtual void r23(); virtual void r24(); virtual void r25();
    virtual void r26(); virtual void r27(); virtual void r28(); virtual void r29(); virtual void r30(); virtual void r31();
    virtual void r32(); virtual void r33(); virtual void r34(); virtual void r35(); virtual void r36(); virtual void r37();
    virtual void r38(); virtual void SetViewport(long a, long b, long c, long d, long e);
};
// The locals are declared up front, in this order, because the allocator follows it (98.8% against 98.3% with block-local
// declarations).
// NONMATCHING: 98.8% register allocation of the loop variables (target: e, end, first, this, ctx get r31..r27; here this
// and ctx are above first/end)
void K3D_renderer_FillShadow::RenderPass(K3D_RenderList* list) {
    if (OFF(long, list, 8) == 0) return;
    OFF(void*, lbl_8054E178, 0x104) = this;
    ComputeShadows(list);
    K3D_SdwStack_* st;
    void* ctx;
    long first;
    long w;
    K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_* end;
    long x;
    long y;
    K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_* e;
    void* kk;
    st = (K3D_SdwStack_*)lbl_8054E078;
    if (st != 0 && st->count != 0) {
        e = st->entries;
        end = (K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_*)((char*)e + st->count * 0x78);
        first = 1;
        for (; e < end; e = (K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_*)((char*)e + 0x78)) {
            if ((OFF(unsigned long, e->obj, 0xd0) & 8) == 0) continue;
            MTH_tt_Matrix44 ortho;
            MTH_tt_Matrix44 view;
            if (first != 0) {
                MTH_Matrix44OrthoOffCenterLH__FP15MTH_tt_Matrix44ffffff(&ortho, lbl_8054F080, lbl_8054F078,
                                                                        lbl_8054F078, lbl_8054F080, lbl_8054F060,
                                                                        lbl_8054F078);
                ((FSRP_*)this)->StartPass();
                first = 0;
            }
            ctx = fn_80283130(lbl_8054E178);
            fn_8028331C(ctx, OFF(long, lbl_8054E178, 0x5c8), OFF(long, lbl_8054E178, 0x5cc), lbl_8054D1E0,
                        lbl_8054D1E0, lbl_8054F060, lbl_8054F078);
            GetShadowTarget__24K3D_renderer_BasicShadowFUlP5K3D_S(e->w74, lbl_8054E178);
            fn_802833BC(ctx, 0, ((unsigned long*)lbl_8054E178)[e->w74 + 0x1ABCC / 4], 0, 0, lbl_8054E178);
            ((K3D_RenderContext*)ctx)->SetProj(ortho, ortho);
            ComputeShadowMatrix(e, view);
            ((K3D_RenderContext*)ctx)->SetView(view);
            fn_8028329C(lbl_8054E178);
            ((K3DSVT_*)lbl_8054E178)->SetFlags(0x10, 0);
            x = OFF(long, lbl_8054E178, 0x5c8);
            y = OFF(long, lbl_8054E178, 0x5cc);
            w = lbl_8054D1E0;
            ((K3DSVT_*)lbl_8054E178)->SetViewport(x + 2, y + 2, x + w - 2, y + w - 2, x);
            fn_8020B098(this, OFF(float, e->obj, 0x134));
            Render__18K3D_ShadowInstanceFv(e->obj);
            kk = lbl_8054E178;
            fn_80283304(kk);
            fn_80283260(kk);
        }
        if (first == 0) ((FSRP_*)this)->EndPass();
    }
}

// The 0.0f arguments must be literals: an extern float label may alias the stores and blocks scheduling.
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
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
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
void WGL_SetBlendMode(enum _GXBlendMode m, enum _GXBlendFactor s, enum _GXBlendFactor d, enum _GXLogicOp op) {
    WGL_BlendSt_* R = (WGL_BlendSt_*)lbl_8054E1C8;
    if (R->force == 0 && R->mode == m) {
        if (m == 1 && R->src == s && R->dst == d) return;
        if (m == 2 && R->op == op) return;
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
void K3D_renderer_FillShadow::ComputeShadowMatrix(const K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_* node,
                                                  MTH_tt_Matrix44& out) {
    char* n = (char*)node;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    fn_80015FD4((float*)&a, (const float*)(n + 0x40), (2.0f * OFF(float, n, 0x58)) * OFF(float, OFF(void*, n, 0), 0x124));
    float negV = -OFF(float, n, 0x5c);
    fn_80015FD4((float*)&b, (const float*)(n + 0x4C), 2.0f * negV * OFF(float, OFF(void*, n, 0), 0x120));
    float* o = &out.m[0][0];
    o[0x00 / 4] = a.x;
    o[0x10 / 4] = a.y;
    o[0x20 / 4] = a.z;
    o[0x04 / 4] = b.x;
    o[0x14 / 4] = b.y;
    o[0x24 / 4] = b.z;
    o[0x28 / 4] = 0.0f;
    o[0x18 / 4] = 0.0f;
    o[0x08 / 4] = 0.0f;
    o[0x30 / 4] = -MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&a, (const MTH_tt_Vector3*)(n + 4));
    float d2 = -MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&b, (const MTH_tt_Vector3*)(n + 4));
    o[0x34 / 4] = d2;
    o[0x38 / 4] = 0.0f;
    o[0x2c / 4] = 0.0f;
    o[0x1c / 4] = 0.0f;
    o[0x0c / 4] = 0.0f;
    o[0x3c / 4] = 1.0f;
}

// Renderer vtable as a real class (the vptr is loaded into r12 only through a virtual call): slot 12 = +0x38.
struct FSVT_ {
    virtual void r0(); virtual void r1(); virtual void r2(); virtual void r3(); virtual void r4(); virtual void r5();
    virtual void r6(); virtual void r7(); virtual void r8(); virtual void r9(); virtual void r10(); virtual void r11();
    virtual void Draw(K3D_material_atomic* mat, long z);
};
void K3D_renderer_FillShadow::DrawElement(unsigned long id, K3D_material_atomic* mat) {
    ((FSVT_*)this)->Draw(mat, 0);
    OFF(unsigned long, lbl_8054E178, 0x458) = 0;
    fn_8029B41C(lbl_8054E178, id);
}

extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" unsigned long ABGR_u32_Interpol2Colors__FUlUlf(unsigned long a, unsigned long b, float t);
extern "C" void* memset(void* p, int c, unsigned long n);
extern unsigned long lbl_8054E07C;          // shadow serial counter (stops the fill at 16)

// Collects the shadows of the list entries into the shadow stack through AddShadow. Per object: flag 0x4 = straight
// down, 0x100000/0x200000/0x400000 = the object's fixed directions at +0xD8/+0xE8/+0xF8 (0x800000 negates), flags 0x3 =
// one shadow per light of the K3D_S light table (+0x8E8: count +0x400, array +0x3FC) whose light (+0xB8 in the table
// entry: type byte, flags word +0xBC, mask byte +0xC4, range record +0xD0) reaches the object; omni (type 0) and spot
// (type 4) lights fade the shadow with distance, directional (type 2) lights use their direction (+0x78).
// Objects with flag 0x8 stop adding shadows once the global shadow counter (lbl_8054E07C) reaches 16.
// NONMATCHING: 98.7% register allocation only (hoisted 1.0f/0.0f/&node.dir get the lowest saved registers)
void K3D_renderer_FillShadow::ComputeShadows(K3D_RenderList* list) {
    typedef K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_ Node;
    unsigned long count = OFF(unsigned long, list, 8);
    SDW_PositionInfos pos;
    Node node;
    memset(&pos, 0, 0x58);
    for (unsigned long i = 0; i < count; i++) {
        char* obj = (char*)((void**)OFF(void*, list, 4))[i];
        if ((OFF(unsigned long, obj, 0xd0) & 8) != 0) {
            void* t = OFF(void*, obj, 0xb8);
            if (t != 0 && OFF(long, t, 0xc0) == 0) continue;
            if (lbl_8054E07C >= 0x10) continue;
        } else {
            void* t2 = OFF(void*, obj, 0x11c);
            if (t2 == 0 || OFF(long, t2, 4) == 0) continue;
        }
        if (0.0f == OFF(float, obj, 0x120)) continue;
        if (0.0f == OFF(float, obj, 0x124)) continue;
        if (OFF(float, obj, 0x130) <= 0.0f) continue;
        if ((OFF(unsigned long, obj, 0xd0) & 4) != 0) {
            node.obj = (K3D_ShadowInstance*)obj;
            node.f64 = OFF(float, obj, 0x130);
            node.f68 = 1.0f;
            node.w6c = (OFF(unsigned long, obj, 0xd0) & 0x01000000) != 0 ? OFF(unsigned long, obj, 0x138) : 0;
            fn_80017540(&node.dir, 0.0f, 0.0f, -1.0f);
            AddShadow(&node, &pos);
            if ((OFF(unsigned long, obj, 0xd0) & 8) != 0 && lbl_8054E07C >= 0x10) continue;
        }
        if ((OFF(unsigned long, obj, 0xd0) & 0x100000) != 0) {
            node.obj = (K3D_ShadowInstance*)obj;
            node.f64 = OFF(float, obj, 0x130);
            node.f68 = 1.0f;
            node.w6c = (OFF(unsigned long, obj, 0xd0) & 0x01000000) != 0 ? OFF(unsigned long, obj, 0x138) : 0;
            VCOPY(&node.dir, (MTH_tt_Vector3*)(obj + 0xd8));
            if ((OFF(unsigned long, obj, 0xd0) & 0x800000) != 0) fn_800BAF3C(&node.dir);
            AddShadow(&node, &pos);
            if ((OFF(unsigned long, obj, 0xd0) & 8) != 0 && lbl_8054E07C >= 0x10) continue;
        }
        if ((OFF(unsigned long, obj, 0xd0) & 0x200000) != 0) {
            node.obj = (K3D_ShadowInstance*)obj;
            node.f64 = OFF(float, obj, 0x130);
            node.f68 = 1.0f;
            node.w6c = (OFF(unsigned long, obj, 0xd0) & 0x01000000) != 0 ? OFF(unsigned long, obj, 0x138) : 0;
            VCOPY(&node.dir, (MTH_tt_Vector3*)(obj + 0xe8));
            if ((OFF(unsigned long, obj, 0xd0) & 0x800000) != 0) fn_800BAF3C(&node.dir);
            AddShadow(&node, &pos);
            if ((OFF(unsigned long, obj, 0xd0) & 8) != 0 && lbl_8054E07C >= 0x10) continue;
        }
        if ((OFF(unsigned long, obj, 0xd0) & 0x400000) != 0) {
            node.obj = (K3D_ShadowInstance*)obj;
            node.f64 = OFF(float, obj, 0x130);
            node.f68 = 1.0f;
            node.w6c = (OFF(unsigned long, obj, 0xd0) & 0x01000000) != 0 ? OFF(unsigned long, obj, 0x138) : 0;
            VCOPY(&node.dir, (MTH_tt_Vector3*)(obj + 0xf8));
            if ((OFF(unsigned long, obj, 0xd0) & 0x800000) != 0) fn_800BAF3C(&node.dir);
            AddShadow(&node, &pos);
            if ((OFF(unsigned long, obj, 0xd0) & 8) != 0 && lbl_8054E07C >= 0x10) continue;
        }
        if ((OFF(unsigned long, obj, 0xd0) & 3) == 0) continue;
        char* k3d = (char*)lbl_8054E178;
        unsigned long idx = OFF(unsigned long, OFF(char*, k3d, 0x8E8), 0x400);
        unsigned char mask = (unsigned char)(OFF(unsigned char, k3d, 0xC2) | ~OFF(unsigned char, k3d, 0xC1));
        while (idx-- != 0) {
            char* e = ((char**)OFF(char*, OFF(char*, lbl_8054E178, 0x8E8), 0x3FC))[idx];
            unsigned long link = OFF(unsigned long, obj, 0x154);
            if (link != 0) {
                if (link != (unsigned long)(e + 0xB8)) continue;
            } else {
                unsigned char c4 = OFF(unsigned char, e, 0xC4);
                if ((c4 & OFF(unsigned char, lbl_8054E178, 0xBD)) != 0) continue;
                if ((OFF(unsigned char, obj, 0x14D) & (c4 & mask)) == 0) continue;
            }
            node.obj = (K3D_ShadowInstance*)obj;
            node.f64 = OFF(float, obj, 0x130);
            node.f68 = 1.0f;
            node.w6c = (OFF(unsigned long, obj, 0xd0) & 0x01000000) != 0 ? OFF(unsigned long, obj, 0x138) : 0;
            if ((OFF(unsigned long, e, 0xBC) & 0x40) != 0 && (OFF(unsigned long, e, 0xBC) & 1) != 0) {
                switch (OFF(unsigned char, e, 0xB8)) {
                case 0:
                    if ((OFF(unsigned long, obj, 0xd0) & 1) != 0) {
                        char* lt = OFF(char*, e, 0xD0);
                        fn_80010CE0(&node.dir, e + 0xA8, obj + 0x108);
                        float d = PSVECMag(&node.dir);
                        if (d < OFF(float, lt, 0x1C)) {
                            if (d > 0.0f) {
                                node.f68 = d / OFF(float, lt, 0xC);
                                node.w6c = ABGR_u32_Interpol2Colors__FUlUlf(node.w6c, 0, node.f68);
                                float sq = node.f68 * node.f68;
                                node.f68 = 1.0f - sq;
                            }
                            float lim = OFF(float, lt, 0xC) - d;
                            if (node.f64 > lim) node.f64 = lim;
                            fn_8003A7FC(&node.dir, &node.dir);
                            fn_80033584(&node.dir, &node.dir);
                            if ((OFF(unsigned long, obj, 0xd0) & 0x800000) != 0) fn_800BAF3C(&node.dir);
                            AddShadow(&node, &pos);
                            node.f68 = 1.0f;
                        }
                    }
                    break;
                case 4:
                    if ((OFF(unsigned long, obj, 0xd0) & 1) != 0) {
                        char* lt = OFF(char*, e, 0xD0);
                        fn_80010CE0(&node.dir, e + 0xA8, obj + 0x108);
                        float d = PSVECMag(&node.dir);
                        if (d < OFF(float, lt, 0x1C)) {
                            if (d > OFF(float, lt, 0xC))
                                node.w6c = ABGR_u32_Interpol2Colors__FUlUlf(node.w6c, 0, (d - OFF(float, lt, 0xC)) / (OFF(float, lt, 0x1C) - OFF(float, lt, 0xC)));
                            float lim = OFF(float, lt, 0x1C) - d;
                            if (node.f64 > lim) node.f64 = lim;
                            fn_80010CE0(&node.dir, e + 0xA8, obj + 0x108);
                            fn_8003A7FC(&node.dir, &node.dir);
                            fn_80033584(&node.dir, &node.dir);
                            if ((OFF(unsigned long, obj, 0xd0) & 0x800000) != 0) fn_800BAF3C(&node.dir);
                            AddShadow(&node, &pos);
                        }
                    }
                    break;
                case 2:
                    if ((OFF(unsigned long, obj, 0xd0) & 2) != 0) {
                        VCOPY(&node.dir, (MTH_tt_Vector3*)(e + 0x78));
                        fn_80033584(&node.dir, &node.dir);
                        if ((OFF(unsigned long, obj, 0xd0) & 0x800000) != 0) fn_800BAF3C(&node.dir);
                        AddShadow(&node, &pos);
                    }
                    break;
                }
            }
            if ((OFF(unsigned long, obj, 0xd0) & 8) != 0 && lbl_8054E07C >= 0x10) break;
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
extern "C" float fn_800D65D8(float x);       // fast reciprocal (fres), 0 for 0
extern "C" void fn_80015A34(void* box, long flag);    // BV_AABox destructor
extern "C" void __ct__8BV_AABoxFRC10MTH_tt_Box(void* box, const void* src);
extern "C" long b_InVisiRegion__8BV_AABoxCFRC15MTH_tt_TrMatrixRC19BV_VisibilityRegionfRC12MTH_tt_Planef(const void* box, const void* trm, const void* region, float f, const void* plane, float g);
extern "C" void GetDistFromPlane__8BV_AABoxCFRC15MTH_tt_TrMatrixRC12MTH_tt_PlaneRfRf(const void* box, const void* trm, const void* plane, float* a, float* b);
extern "C" void AddShadowNode__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(void* node);
extern float lbl_8054E18C;                  // shadow visibility distance
extern void* lbl_8054E190;                  // current BV_VisibilityRegion
extern void* lbl_8054E090;                  // render options (+0x28C bit 3: clamp to the object's +0x20 distance)
extern char lbl_804C1A18[];                 // +0x40: main plane (MTH_tt_Plane)
#define VSCALE(o, i, s) fn_80015FD4((float*)(o), (const float*)(i), (s))
// Two-register paired-single vector copy (both loads before both stores).
#define VCOPY2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _q, _p;     asm { psq_l _p, 0(_s), 0, 0; psq_l _q, 8(_s), 1, 0; psq_st _p, 0(_d), 0, 0; psq_st _q, 8(_d), 1, 0 } }

// Full field view of a shadow stack node (K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_, 0x78 bytes).
struct SdwNode_ {
    char* obj;                  // 0x00 K3D_ShadowInstance
    MTH_tt_Vector3 pos;         // 0x04 shadow box centre (MTH_tt_Box: centre, min, max)
    MTH_tt_Vector3 min;         // 0x10
    MTH_tt_Vector3 max;         // 0x1C
    MTH_tt_Vector3 w;           // 0x28 depth axis
    MTH_tt_Vector3 dir;         // 0x34 projection direction
    MTH_tt_Vector3 u;           // 0x40 U axis (normalised)
    MTH_tt_Vector3 v;           // 0x4C V axis (normalised)
    float invU;                 // 0x58
    float invV;                 // 0x5C
    float invDist;              // 0x60
    float dist;                 // 0x64 projection distance
    float f68;
    unsigned long color;        // 0x6C ABGR
    unsigned char prio;         // 0x70
    unsigned long serial;       // 0x74
};
// Per-object cache (K3D_renderer_FillShadow::SDW_PositionInfos, 0x58 bytes), rebuilt when the object changes.
struct SdwPos_ {
    char* obj;                  // 0x00
    MTH_tt_Vector3 scale;       // 0x04 (1,1,1) or the extent
    MTH_tt_Vector3 extent;      // 0x10 bounding box size
    MTH_tt_Vector3 center;      // 0x1C bounding box centre + object offsets
    MTH_tt_Vector3 a28;         // 0x28 frame axes (modes 3..5)
    MTH_tt_Vector3 a34;         // 0x34
    MTH_tt_Vector3 a40;         // 0x40
    float sU;                   // 0x4C object scales (+0x120..+0x128) times the extent
    float sV;                   // 0x50
    float sW;                   // 0x54
};
// Bounds frame returned by the object's visual (+0xD4, vptr at +4, slot 11).
struct SdwFrame_ { MTH_tt_Vector3 c; MTH_tt_Vector3 min; MTH_tt_Vector3 max; };
struct SdwVisBase_ { long w0; };
struct SdwVis_ : SdwVisBase_ {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10();
    virtual void GetFrame(SdwFrame_* out);
};
#define SOBJ (N->obj)
#define SVEC(o) ((const MTH_tt_Vector3*)(SOBJ + (o)))

// Adds one shadow of N->obj to the shadow stack: builds the per-object cache in P (bounds, offsets, frame axes) when the
// object changes, derives the U/V/W axes of the shadow volume from the projection direction (N->dir) and the object's
// shadow mode (+0x148: 0..2 axis-aligned, 3..5 full frame, 6 vertical cylinder; +0xD0 0x800 flips, 0x400 rotates 90
// degrees), grows the node box over the 8 volume corners, then culls it against the visibility region, fades it with
// the distance window K3D_S +0xD4..+0xD8 and pushes it (AddShadowNode). Colour: 0x80000 squares the channels and uses
// priority 0x11, otherwise the colour is inverted with priority 6.
void K3D_renderer_FillShadow::AddShadow(K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_* node, SDW_PositionInfos* pos) {
    SdwFrame_ frame;
    char box[0x28];
    MTH_tt_Vector3 offs;
    MTH_tt_Vector3 V;
    MTH_tt_Vector3 U;
    MTH_tt_Vector3 axis;
    MTH_tt_Vector3 ref;
    MTH_tt_Vector3 corner;
    MTH_tt_Vector3 nU;
    MTH_tt_Vector3 nV;
    MTH_tt_Vector3 diff;
    float a;
    float b;
    SdwNode_* N = (SdwNode_*)node;
    SdwPos_* P = (SdwPos_*)pos;
    float sU;
    float sV;
    float fade;

    if (P->obj != N->obj) {
        P->obj = N->obj;
        ((SdwVis_*)OFF(void*, SOBJ, 0xD4))->GetFrame(&frame);
        fn_80010CE0(&P->extent, &frame.max, &frame.min);
        if (OFF(void*, SOBJ, 0x11C) != 0 && (OFF(unsigned long, SOBJ, 0xD0) & 8) == 0)
            fn_80017540(&P->scale, 1.0f, 1.0f, 1.0f);
        else
            VCOPY2(&P->scale, &P->extent);
        {
            // Inline MTH vector lerp (t = 0.5): centre of the bounds.
            register float t = 0.5f;
            register const MTH_tt_Vector3* la;
            register const MTH_tt_Vector3* lb;
            lb = &frame.max;
            la = &frame.min;
            if (t < 0.0f) {
                VCOPY(&P->center, la);
            } else if (t > 1.0f) {
                VCOPY(&P->center, lb);
            } else {
                register float u = 1.0f - t;
                register float az, pa, pb, pr;
                register MTH_tt_Vector3* lo = &P->center;
                asm {
                    psq_l pa, 0(la), 0, 0
                    lfs az, 8(la)
                    psq_l pb, 0(lb), 0, 0
                    ps_muls0 pr, pa, u
                    lfs pa, 8(lb)
                    fmuls u, az, u
                    ps_madds0 az, pb, t, pr
                    fmadds u, pa, t, u
                    psq_st az, 0(lo), 0, 0
                    stfs u, 8(lo)
                }
            }
        }
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&P->center, &P->center, SVEC(0xD8), OFF(float, SOBJ, 0x13C));
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&P->center, &P->center, SVEC(0xE8), OFF(float, SOBJ, 0x140));
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&P->center, &P->center, SVEC(0xF8), OFF(float, SOBJ, 0x144));
        fn_80017540((MTH_tt_Vector3*)&P->sU, OFF(float, SOBJ, 0x120), OFF(float, SOBJ, 0x124), OFF(float, SOBJ, 0x128));
        switch (OFF(unsigned long, SOBJ, 0x148)) {
        case 3:
            P->sU *= P->scale.x;
            P->sV *= P->scale.y;
            VCOPY(&P->a34, SVEC(0xD8));
            VCOPY(&P->a28, SVEC(0xE8));
            VCOPY(&P->a40, SVEC(0xF8));
            break;
        case 4:
            P->sU *= P->scale.x;
            P->sV *= P->scale.z;
            VCOPY(&P->a34, SVEC(0xD8));
            VCOPY(&P->a28, SVEC(0xF8));
            VCOPY(&P->a40, SVEC(0xE8));
            break;
        case 5:
            P->sU *= P->scale.y;
            P->sV *= P->scale.z;
            VCOPY(&P->a34, SVEC(0xE8));
            VCOPY(&P->a28, SVEC(0xF8));
            VCOPY(&P->a40, SVEC(0xD8));
            break;
        case 0:
            P->sU *= P->scale.x;
            VCOPY(&P->a34, SVEC(0xD8));
            break;
        case 1:
            P->sU *= P->scale.y;
            VCOPY(&P->a34, SVEC(0xE8));
            break;
        case 2:
            P->sU *= P->scale.z;
            VCOPY(&P->a34, SVEC(0xF8));
            break;
        }
    }

    VCOPY(&N->pos, &P->center);
    sU = P->sU;
    sV = P->sV;
    switch (OFF(unsigned long, SOBJ, 0x148)) {
    case 3:
    case 4:
    case 5:
        U = P->a28;
        V = P->a34;
        N->w = P->a40;
        if (MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&N->w, &N->dir) < 0.0f)
            fn_8003A7FC(&N->w, &N->w);
        switch (OFF(unsigned long, SOBJ, 0x148)) {
        case 3: offs = N->w; break;
        case 4: offs = V; break;
        case 5: offs = U; break;
        }
        fn_80010CE0(&diff, &N->dir, &N->w);
        if (MTH_b_Vec3NullEpsilon__FPC14MTH_tt_Vector3f(&diff, 0.0001f) == 0) {
            MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&axis, &N->dir, &N->w);
            if (MTH_b_Vec3NullEpsilon__FPC14MTH_tt_Vector3f(&axis, 0.0001f) == 0) {
                fade = MTH_f32_Vec3Angle__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&N->dir, &N->w, &axis);
                if (fade) {
                    MTH_Vec3Rotate__FP14MTH_tt_Vector3PC14MTH_tt_Vector3fPC14MTH_tt_Vector3(&U, &U, fade, &axis);
                    MTH_Vec3Rotate__FP14MTH_tt_Vector3PC14MTH_tt_Vector3fPC14MTH_tt_Vector3(&V, &V, fade, &axis);
                    MTH_Vec3Rotate__FP14MTH_tt_Vector3PC14MTH_tt_Vector3fPC14MTH_tt_Vector3(&N->w, &N->w, fade, &axis);
                }
            }
        }
        break;
    case 0: {
        V = P->a34;
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&U, &V, &N->dir);
        fn_80033584(&U, &U);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&N->w, &V, &U);
        float d = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(SVEC(0xE8), &U);
        if (d < 0.0f) d = -d;
        sV *= d * P->scale.y + (1.0f - d) * P->scale.z;
        break;
    }
    case 1: {
        V = P->a34;
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&U, &V, &N->dir);
        fn_80033584(&U, &U);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&N->w, &V, &U);
        float d = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(SVEC(0xD8), &U);
        if (d < 0.0f) d = -d;
        sV *= d * P->scale.x + (1.0f - d) * P->scale.z;
        break;
    }
    case 2: {
        V = P->a34;
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&U, &V, &N->dir);
        fn_80033584(&U, &U);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&N->w, &V, &U);
        float d = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(SVEC(0xD8), &U);
        if (d < 0.0f) d = -d;
        sV *= d * P->scale.x + (1.0f - d) * P->scale.y;
        break;
    }
    case 6: {
        offs = N->dir;
        if (offs.z < 0.0f) offs.z = -offs.z;
        fade = f32_Sqrt__Ff(P->scale.x * P->scale.x + P->scale.y * P->scale.y);
        sV *= fade;
        sU *= offs.z * fade + P->scale.z * f32_Sqrt__Ff(1.0f - offs.z * offs.z);
        fn_80033584(&ref, SVEC(0xF8));
        float d = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&ref, &N->dir);
        if (d < 0.999f && d > -0.999f)
            MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&U, SVEC(0xF8), &N->dir);
        else
            MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&U, SVEC(0xD8), &N->dir);
        fn_80033584(&U, &U);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&V, &U, &N->dir);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&N->w, &U, &V);
        break;
    }
    }

    if ((OFF(unsigned long, SOBJ, 0xD0) & 0x800) != 0) {
        fn_8003A7FC(&V, &V);
        fn_8003A7FC(&U, &U);
    }
    if ((OFF(unsigned long, SOBJ, 0xD0) & 0x400) != 0) {
        VCOPY2(&offs, &V);
        fn_8003A7FC(&V, &U);
        VCOPY2(&U, &offs);
        float t = sV;
        sV = sU;
        sU = t;
    }
    MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&V, &V, &N->dir, -MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&V, &N->dir));
    MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&U, &U, &N->dir, -MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&U, &N->dir));
    VSCALE(&V, &V, sU);
    VSCALE(&U, &U, sV);
    if (MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&N->w, &N->dir) < 0.0f)
        fn_8003A7FC(&N->w, &N->w);
    if ((OFF(unsigned long, SOBJ, 0xD0) & 0x20000000) != 0) {
        fn_80010CE0(&N->min, &N->pos, &P->extent);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&N->max, &N->pos, &P->extent);
    } else {
        fn_80017540(&N->min, 3.402822e38f, 3.402822e38f, 3.402822e38f);
        fn_80017540(&N->max, -3.402822e38f, -3.402822e38f, -3.402822e38f);
    }
    VSCALE(&offs, &N->dir, N->dist);

    // The eight corners of the shadow volume (centre +/- U +/- V +/- W), each also pushed along the projection
    // offset; the node box (+0x10/+0x1C) is grown to contain them.
    for (long k = 8; k-- != 0;) {
        corner = N->pos;
        if ((k & 1) != 0) MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&corner, &corner, &U);
        else fn_80010CE0(&corner, &corner, &U);
        if ((k & 2) != 0) MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&corner, &corner, &V);
        else fn_80010CE0(&corner, &corner, &V);
        if ((k & 4) != 0) MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&corner, &corner, &N->w);
        else fn_80010CE0(&corner, &corner, &N->w);
        if (offs.x < 0.0f) {
            N->min.x = (float)__fsel(corner.x + offs.x - N->min.x, N->min.x, corner.x + offs.x);
            N->max.x = (float)__fsel(N->max.x - corner.x, N->max.x, corner.x);
        } else {
            N->min.x = (float)__fsel(corner.x - N->min.x, N->min.x, corner.x);
            N->max.x = (float)__fsel(N->max.x - (corner.x + offs.x), N->max.x, corner.x + offs.x);
        }
        if (offs.y < 0.0f) {
            N->min.y = (float)__fsel(corner.y + offs.y - N->min.y, N->min.y, corner.y + offs.y);
            N->max.y = (float)__fsel(N->max.y - corner.y, N->max.y, corner.y);
        } else {
            N->min.y = (float)__fsel(corner.y - N->min.y, N->min.y, corner.y);
            N->max.y = (float)__fsel(N->max.y - (corner.y + offs.y), N->max.y, corner.y + offs.y);
        }
        if (offs.z < 0.0f) {
            N->min.z = (float)__fsel(corner.z + offs.z - N->min.z, N->min.z, corner.z + offs.z);
            N->max.z = (float)__fsel(N->max.z - corner.z, N->max.z, corner.z);
        } else {
            N->min.z = (float)__fsel(corner.z - N->min.z, N->min.z, corner.z);
            N->max.z = (float)__fsel(N->max.z - (corner.z + offs.z), N->max.z, corner.z + offs.z);
        }
    }

    VSCALE(&offs, &N->dir, -OFF(float, SOBJ, 0x12C));
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&N->pos, &N->pos, &offs);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&N->min, &N->min, &offs);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&N->max, &N->max, &offs);

    __ct__8BV_AABoxFRC10MTH_tt_Box(box, &N->pos);
    float vis = lbl_8054E18C;
    if ((OFF(unsigned long, lbl_8054E090, 0x28C) & 8) != 0)
        vis = (float)__fsel(OFF(float, SOBJ, 0x20) - vis, vis, OFF(float, SOBJ, 0x20));
    if (b_InVisiRegion__8BV_AABoxCFRC15MTH_tt_TrMatrixRC19BV_VisibilityRegionfRC12MTH_tt_Planef(
            box, SOBJ + 0x28, lbl_8054E190, vis, lbl_804C1A18 + 0x40, OFF(float, lbl_8054E178, 0x1ABC8)) != 0) {
        // Distance fade between K3D_S +0xD4 (near) and +0xD8 (far) along the main plane.
        fade = 1.0f;
        if ((OFF(float, lbl_8054E178, 0xD8) || OFF(float, lbl_8054E178, 0xD4)) &&
            OFF(float, lbl_8054E178, 0xD8) >= OFF(float, lbl_8054E178, 0xD4)) {
            GetDistFromPlane__8BV_AABoxCFRC15MTH_tt_TrMatrixRC12MTH_tt_PlaneRfRf(box, SOBJ + 0x28, lbl_804C1A18 + 0x40, &a, &b);
            a = -a;
            if (a > OFF(float, lbl_8054E178, 0xD4)) {
                if (a < OFF(float, lbl_8054E178, 0xD8)) {
                    float one = 1.0f;
                    float t = one + (OFF(float, lbl_8054E178, 0xD4) - a) / (OFF(float, lbl_8054E178, 0xD8) - OFF(float, lbl_8054E178, 0xD4));
                    double cd = __fsel(-t, 0.0, t);
                    float c = cd;
                    fade = (float)__fsel(c - one, 1.0, c);
                } else {
                    fade = 0.0f;
                }
            }
        }
        if (fade > 0.0f) {
            fn_80033584(&nU, &U);
            fn_80033584(&nV, &V);
            float k = 0.5f * MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&nU, &nV);
            VSCALE(&offs, &nV, k * PSVECMag(&U));
            VSCALE(&nV, &nU, k * PSVECMag(&V));
            fn_80010CE0(&N->u, &U, &offs);
            fn_80010CE0(&N->v, &V, &nV);
            double inv;
            inv = N->invV = fn_800D65D8(PSVECMag(&N->v));
            VSCALE(&N->v, &N->v, inv);
            inv = N->invU = fn_800D65D8(PSVECMag(&N->u));
            VSCALE(&N->u, &N->u, inv);
            N->invDist = fn_800D65D8(N->dist);
            if ((OFF(unsigned long, SOBJ, 0xD0) & 0x80000) != 0) {
                N->prio = 0x11;
                ABGR_U32_SquareComp__FPUlUc(&N->color, 0x18);
                ABGR_U32_SquareComp__FPUlUc(&N->color, 0x10);
                ABGR_U32_SquareComp__FPUlUc(&N->color, 8);
            } else {
                N->prio = 6;
                N->color ^= 0xFFFFFF00;
            }
            if (fade < 1.0f) {
                if (N->dist > 1.0f) fade = 1.0f + (fade - 1.0f) / N->dist;
                ABGR_U32_BlendComp__FPUlfUc(&N->color, fade, 0x18);
                ABGR_U32_BlendComp__FPUlfUc(&N->color, fade, 0x10);
                ABGR_U32_BlendComp__FPUlfUc(&N->color, fade, 8);
            }
            N->color = (N->color & 0xFFFFFF00) | 0xFF;
            AddShadowNode__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(N);
        }
    }
    fn_80015A34(box, -1);
}

// Squares one 8-bit channel of an ABGR word (c*c/255 + 0.5), keeping the other channels.
// (c is signed here: c * c converts through the signed int -> float path)
extern "C" void ABGR_U32_SquareComp__FPUlUc(unsigned long* p, unsigned char shift) {
    unsigned long v;
    unsigned long mask;
    long c;
    mask = 0xff << shift;
    v = *p;
    c = (v & mask) >> shift;
    c &= 0xff;
    unsigned long r = (long)(lbl_8054F368 * (float)(c * c) + lbl_8054F0DC);
    *p = (v & ~mask) | ((r & 0xff) << shift);
}

// Scales one 8-bit channel of an ABGR word by f (+0.5 rounding), keeping the other channels.
extern "C" void ABGR_U32_BlendComp__FPUlfUc(unsigned long* p, float f, unsigned char shift) {
    unsigned long v;
    unsigned long mask;
    unsigned long c;
    mask = 0xff << shift;
    v = *p;
    c = (v & mask) >> shift;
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

// Virtual slot 4 (+0x18) is called through a real class: only a virtual call reloads the vptr just stored.
struct FSDT_ { virtual void r0(); virtual void r1(); virtual void r2(); virtual void r3(); virtual void v4(); };
extern "C" void* __dt__23K3D_renderer_FillShadowFv(void* self, short del) {
    if (self != 0) {
        OFF(void*, self, 0) = (void*)__vt__23K3D_renderer_FillShadow;
        ((FSDT_*)self)->v4();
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

extern "C" void* __ct__26K3D_renderer_WiiRefractionFv(void* self) {
    __ct__12K3D_rendererFUl(self, 0xffffffff);
    OFF(void*, self, 0) = (void*)__vt__26K3D_renderer_WiiRefraction;
    OFF(unsigned char, self, 0x45) = 0;
    OFF(unsigned char, self, 0x46) = 0;
    OFF(unsigned long, self, 0x14) = 0x4000010;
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

// GX write-gather pipe (0xCC008000): byte and halfword writes (SDK GXWGFifo and its inline GXPosition helpers).
typedef union { unsigned char u8; unsigned short u16; unsigned long u32; float f32; } PPCWGPipe_;
#define GXWGFifo_ (*(volatile PPCWGPipe_*)0xCC008000)
static inline void GXPosition1x8(unsigned char x) { GXWGFifo_.u8 = x; }
static inline void GXPosition1x16(unsigned short x) { GXWGFifo_.u16 = x; }
#define WGL_PIPE8(v) (*(volatile unsigned char*)0xCC008000 = (unsigned char)(v))
#define WGL_PIPE16(v) (*(volatile unsigned short*)0xCC008000 = (unsigned short)(v))
// One attribute value: a single byte when its size is 1, else a halfword.
#define WGL_EMIT(sz, ptr) do { unsigned long e1_ = ((sz) == 1); if (e1_ != 0) WGL_PIPE8(*(const unsigned char*)(ptr)); if (e1_ == 0) WGL_PIPE16(*(const unsigned short*)(ptr)); } while (0)

// Writes one vertex of a display list (or the padding byte when pad is set) to the GX pipe; flags select the
// attributes emitted, ep->+4 selects the ones that advance the read pointer.
extern "C" void fn_80207CD4(unsigned char* base, unsigned long i, unsigned long flags, const K3D_IndexBufferSet* set,
                            const K3D_IndexBufferElementParam* ep, unsigned long stride, unsigned long unused,
                            unsigned long pad) {
    unsigned long fl2 = *(const unsigned long*)((const char*)ep + 4);
    const unsigned char* p = base + stride * i;
    WGL_EMIT(fn_8027635C(set), p);
    p += fn_8027635C(set);
    if ((flags & 0x20) != 0) {
        if (fn_802763C4(set) == 1) WGL_PIPE8(*(const unsigned char*)(p));
        else WGL_PIPE16(*(const unsigned short*)(p));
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

// One index slot: a byte when the slot's index size (obj +0xC) is 1, else a halfword (tested twice on the boolean).
#define WGL_SLOT_EMIT(d_, s_, k_) do { unsigned long b8_ = (((const WGL_IdxObj_*)(d_)->obj[s_])->n == 1);     if (b8_ != 0) GXPosition1x8(((const unsigned char*)(d_)->arr[s_])[k_]);     if (b8_ == 0) GXPosition1x16(((const unsigned short*)(d_)->arr[s_])[k_]); } while (0)

// Sends vertex j of sub-strip i: k = j + the strip's first index (u16 table of the element parameter, stride 4),
// then the index of every enabled attribute (flags 0x20/0x8/0x10/0x2/0x4 -> slots 1..5). When slot 1 is disabled and
// pad is set, a zero byte is sent instead.
// The R4 name has five parameters but this build takes a sixth (pad, r8; the only caller passes 0), so the function
// is defined under its mangled symbol with extern "C".
extern "C" void SendSubStripVtxData__FUiUiUlRC13WGL_IndexDataPC27K3D_IndexBufferElementParam(
    unsigned int i, unsigned int j, unsigned long flags, const WGL_IndexData* d, const K3D_IndexBufferElementParam* ep,
    unsigned long pad) {
    unsigned int k = j + *(const unsigned short*)((const char*)ep->tbl + i * 4);   // unsigned int, not long
    WGL_SLOT_EMIT(d, 0, k);
    if ((flags & 0x20) != 0) {
        if (((const WGL_IdxObj_*)d->obj[1])->n == 1) GXPosition1x8(((const unsigned char*)d->arr[1])[k]);
        else GXPosition1x16(((const unsigned short*)d->arr[1])[k]);
    } else if (pad != 0) {
        GXPosition1x8(0);
    }
    if ((flags & 0x8) != 0) WGL_SLOT_EMIT(d, 2, k);
    if ((flags & 0x10) != 0) WGL_SLOT_EMIT(d, 3, k);
    if ((flags & 0x2) != 0) {
        WGL_SLOT_EMIT(d, 4, k);
        if ((flags & 0x4) != 0) WGL_SLOT_EMIT(d, 5, k);
    }
}

// Matrix index of vertex j of primitive i: the base comes from the u16 table of the element parameter.
unsigned long GetMtxIdx(unsigned int i, unsigned int j, const WGL_IndexData& d, const K3D_IndexBufferElementParam* p) {
    unsigned int k = j + *(const unsigned short*)((const char*)p->tbl + i * 4);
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
// Static vertex buffer of K3D_VertexBufferManager_WII: size +0x14, start address +0x28.
struct WGL_StaticVB_ { char pad00[0x14]; unsigned long size; char pad18[0x28 - 0x18]; void* start; };
extern "C" void fn_80208A24(void* unused, WGL_StaticVB_* s, unsigned long* out);

// Draws one WGL level group (entry arg0 of the K3D_S index-buffer set +0x410, 0x10 bytes: +4 u16 first index, +6 u16
// vertex count, +8 u16 strip count, +0xA built flag, +0xC strip table). Type 4 writes the raw index stream straight to
// the GX pipe. Other types with a cache (set +0x14 top byte) build a display-list cache entry (0x40 bytes: +8 vertex
// descriptor list, +0xC primitive list, two static vertex buffers) on first use, then call both lists.
// Locals are declared up front in this order on purpose: the first declared gets the highest saved register. The
// GX enum ternaries must stay enum-typed (an int ternary 0xB/0xC or 2/3 compiles branch-free).
// Dead variables are reused as scratch, like the original does (it puts the allocation of the type-4 bit tests and
// of the strip counters where the target has it): arg0 = type-4 vertex index / non-strip vertex count / display-list
// tail, isType4 = strip count, hasIdx = vertex count of one strip, bytes = vertex counter of one strip, prim = vertex
// counter of the non-strip branch (every one of them is dead there: the type-4 branch returns, bytes/hasIdx/isType4/prim
// are not read after the strip block).
// NONMATCHING: 99.9% only the type-4 loop counter and its hoisted `var26 & 4` test swap r4/r5
void WGL_DrawLevel_Generic(unsigned long arg0) {
    long isType4;
    long hasIdx;
    unsigned long bytes;
    long built;
    char* cache;
    unsigned long var26;
    char* set;
    char* K;
    char* ent;
    unsigned long saved;
    unsigned long prim;
    unsigned short type;
    WGL_IndexData d;
    unsigned long listAddr2;
    unsigned long listAddr;
    unsigned int i;
    K = (char*)lbl_8054E178;
    set = (char*)OFF(void*, K, 0x410);
    if (set == 0) return;
    ent = (char*)OFF(void*, set, 8) + arg0 * 0x10;
    var26 = OFF(unsigned long, K, 0x424);
    if (OFF(unsigned short, ent, 6) == 0) return;
    type = OFF(unsigned short, set, 0x12);
    saved = *(unsigned long*)lbl_8054E1C8;
    if (type == 1) {
        prim = 0x98;
    } else {
        prim = 0x90;
        if (type == 3) prim = 0x80;
    }
    memset(&d, 0, 0x34);
    hasIdx = OFF(unsigned short, set, 0x10) != 0;
    ((K3D_VertexBufferManager_WII*)OFF(void*, K, 0x8E0))->FlushCache();
    cache = 0;
    built = 0;
    isType4 = (type == 4);
    if (!isType4 && (OFF(unsigned long, set, 0x14) >> 24) != 0) {
        if (hasIdx) {
            WGL_GetIndexData((K3D_S*)K, &d, OFF(unsigned short, ent, 4));
            var26 |= 0x3E;
            if (d.arr[1] == 0) var26 &= ~0x20;
            if (d.obj[2] == 0) var26 &= ~0x8;
            if (d.obj[3] == 0) var26 &= ~0x10;
            if (d.obj[4] == 0) var26 &= ~0x2;
            if (d.obj[5] == 0) var26 &= ~0x4;
        }
        if (hasIdx && fn_80276B70(set, arg0) == 0) {
            fn_80276BB0(set, arg0);
            cache = 0;
        } else {
            cache = (char*)fn_80276AB8(set, arg0);
        }
        if (cache == 0) {
            built = 1;
            bytes = fn_8027635C((const K3D_IndexBufferSet*)set);
            if ((var26 & 0x20) != 0) bytes += fn_802763C4((const K3D_IndexBufferSet*)set);
            if ((var26 & 8) != 0) bytes += fn_8027642C((const K3D_IndexBufferSet*)set);
            if ((var26 & 0x10) != 0) bytes += fn_80276494((const K3D_IndexBufferSet*)set);
            if ((var26 & 2) != 0) bytes += fn_802764FC((const K3D_IndexBufferSet*)set);
            if ((var26 & 4) != 0) bytes += fn_80276564((const K3D_IndexBufferSet*)set);
            bytes *= OFF(unsigned short, ent, 6);
            bytes = (bytes + 0x5F) & ~0x1F;
            cache = (char*)fn_80276B1C(set, 0, var26, arg0, 0x40, bytes);
            OFF(void*, cache, 8) = CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(OFF(void*, lbl_8054E178, 0x8E0), 0x40, 0);
        }
    }

    if (isType4) {
        memset((char*)lbl_8054E1C8 + 0x34, 0, 0x50);
        GXClearVtxDesc();
        WGL_SetVtxDesc(GX_VA_POS, GX_INDEX16);
        if ((var26 & 0x20) != 0) WGL_SetVtxDesc(GX_VA_NRM, GX_INDEX16);
        if ((var26 & 8) != 0) WGL_SetVtxDesc(GX_VA_CLR0, GX_INDEX16);
        if ((var26 & 0x10) != 0) WGL_SetVtxDesc((var26 & 8) != 0 ? GX_VA_CLR1 : GX_VA_CLR0, GX_INDEX16);
        if ((var26 & 2) != 0) {
            WGL_SetVtxDesc(GX_VA_TEX0, GX_INDEX16);
            if ((var26 & 4) != 0) WGL_SetVtxDesc(GX_VA_TEX1, GX_INDEX16);
        }
        arg0 = OFF(unsigned short, ent, 4);
        GXBegin(prim, 6, OFF(unsigned short, ent, 6));
        for (int i = 0; i < OFF(unsigned short, ent, 6); i++) {
            GXPosition1x16(arg0);
            if ((var26 & 0x20) != 0) GXPosition1x16(arg0);
            if ((var26 & 8) != 0) GXPosition1x16(arg0);
            if ((var26 & 0x10) != 0) GXPosition1x16(arg0);
            if ((var26 & 2) != 0) {
                GXPosition1x16(arg0);
                if ((var26 & 4) != 0) GXPosition1x16(arg0);
            }
            arg0++;
        }
        return;
    }

    if (built != 0 && cache != 0) {
        *(unsigned long*)lbl_8054E1C8 = 1;
        fn_80208A24(OFF(void*, K, 0x8E0), (WGL_StaticVB_*)OFF(void*, cache, 8), &listAddr);
        GXBeginDisplayList((void*)listAddr, OFF(unsigned long, OFF(void*, cache, 8), 0x14));
    }
    if (built != 0 || cache == 0) {
        memset((char*)lbl_8054E1C8 + 0x34, 0, 0x50);
        GXClearVtxDesc();
        WGL_SetVtxDesc(GX_VA_POS, fn_8027635C((const K3D_IndexBufferSet*)set) == 1 ? GX_INDEX8 : GX_INDEX16);
        if ((var26 & 0x20) != 0) WGL_SetVtxDesc(GX_VA_NRM, fn_802763C4((const K3D_IndexBufferSet*)set) == 1 ? GX_INDEX8 : GX_INDEX16);
        if ((var26 & 8) != 0) WGL_SetVtxDesc(GX_VA_CLR0, fn_8027642C((const K3D_IndexBufferSet*)set) == 1 ? GX_INDEX8 : GX_INDEX16);
        if ((var26 & 0x10) != 0)
            WGL_SetVtxDesc((var26 & 8) != 0 ? GX_VA_CLR1 : GX_VA_CLR0, fn_80276494((const K3D_IndexBufferSet*)set) == 1 ? GX_INDEX8 : GX_INDEX16);
        if ((var26 & 2) != 0) {
            WGL_SetVtxDesc(GX_VA_TEX0, fn_802764FC((const K3D_IndexBufferSet*)set) == 1 ? GX_INDEX8 : GX_INDEX16);
            if ((var26 & 4) != 0) WGL_SetVtxDesc(GX_VA_TEX1, fn_80276564((const K3D_IndexBufferSet*)set) == 1 ? GX_INDEX8 : GX_INDEX16);
        }
    }
    if (built != 0 && cache != 0) {
        fn_80277294(OFF(void*, K, 0x8E0), OFF(void*, cache, 8), GXEndDisplayList());
        fn_802C38E0(OFF(void*, OFF(void*, cache, 8), 0x28), OFF(unsigned long, OFF(void*, cache, 8), 0x14));
        OFF(void*, cache, 0xC) = CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(OFF(void*, lbl_8054E178, 0x8E0), bytes, 0);
        fn_80208A24(OFF(void*, K, 0x8E0), (WGL_StaticVB_*)OFF(void*, cache, 0xC), &listAddr2);
        GXBeginDisplayList((void*)listAddr2, OFF(unsigned long, OFF(void*, cache, 0xC), 0x14));
    }
    if (built != 0 || cache == 0) {
        if (hasIdx) WGL_GetIndexData((K3D_S*)K, &d, OFF(unsigned short, ent, 4));
        else DrawLevel_CalcVertexStride(OFF(unsigned long, fn_80276AB8(set, arg0), 4), (const K3D_IndexBufferSet*)set);
        isType4 = OFF(unsigned short, ent, 8);
        if (isType4 != 0) {
            for (i = 0; i < (unsigned long)isType4; i++) {
                GXBegin(prim, 6, OFF(unsigned short, OFF(char*, ent, 0xC) + i * 4, 2));
                hasIdx = OFF(unsigned short, OFF(char*, ent, 0xC) + i * 4, 2);
                for (bytes = 0; (unsigned long)bytes < (unsigned long)hasIdx; bytes++)
                    SendSubStripVtxData__FUiUiUlRC13WGL_IndexDataPC27K3D_IndexBufferElementParam(
                        i, bytes, var26, &d, (const K3D_IndexBufferElementParam*)ent, 0);
            }
        } else {
            GXBegin(prim, 6, OFF(unsigned short, ent, 6));
            arg0 = OFF(unsigned short, ent, 6);
            for (prim = 0; (unsigned long)prim < (unsigned long)arg0; prim++) SendIBVtxData__FUiUlRC13WGL_IndexData(prim, var26, d);
        }
    }
    if (built != 0 && cache != 0) {
        arg0 = GXEndDisplayList();
        OFF(unsigned char, ent, 0xA) = 1;
        fn_80276680(set);
        fn_80277294(OFF(void*, K, 0x8E0), OFF(void*, cache, 0xC), arg0);
        fn_802C38E0(OFF(void*, OFF(void*, cache, 0xC), 0x28), OFF(unsigned long, OFF(void*, cache, 0xC), 0x14));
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
// (the store address is written base + 0x34 + off so it is not CSE'd with the load's base + off)
void WGL_SetVtxDesc(enum _GXAttr attr, enum _GXAttrType type) {
    long off = attr * 4;
    char* base = (char*)lbl_8054E1C8;
    if (OFF(long, base + off, 0x34) != type || OFF(long, base, 0) != 0) {
        GXSetVtxDesc(attr, type);
        *(long*)(base + 0x34 + off) = type;
    }
}

// Returns the buffer's start address and invalidates the buffer from the data cache.
extern "C" void fn_80208A24(void* unused, WGL_StaticVB_* s, unsigned long* out) {
    *out = (unsigned long)s->start;
    DCInvalidateRange(s->start, s->size);
}
