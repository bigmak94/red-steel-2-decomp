// K3D AFX (post-effect) classes: AFX_S_OldMovie / AFX_S_CrossFade parameter setup, their ctor/dtor and
// u32_GetType constants, the GOM_skin per-object render-state update (0x802925D0) and the Matrix43 helpers.
// lbl_8054E178 = K3D_S (render root): +0x41C flags, +0x430 current GOM_skin block, +0x440 world matrix ptr,
// +0x350 view Matrix44, +0x428/+0x8E0 vertex buffer manager, +0x98/+0x9C float range.
#include "LyN/lyn.h"
#pragma pool_data on                // the parameter-name strings of SetParamsFromVars are pooled

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct MTH_tt_Vector4 { float x, y, z, w; };
struct MTH_tt_Matrix43 { float f[12]; };          // 4 rows x 3 floats (affine part of a Matrix44)
struct MTH_tt_TrMatrix;
struct K3D_S;
struct K3D_HLSL_tt_StoreVar;
struct AFX_S_OldMovie;

// Parameter table entry (stride 0x1C): name, value type (4 = float, 6 = vector3), value pointer, output pointer.
struct K3D_HLSL_tt_StoreVar {
    char* name;            // +0x00
    char p4;               // +0x04
    unsigned char type;    // +0x05
    char p6[6];            // +0x06
    void* value;           // +0x0C
    char p10[8];           // +0x10
    void* out;             // +0x18: address of the destination field, written when the flag is set
};

struct K3D_S {
    void SetWorldMatrix(const MTH_tt_TrMatrix* m);
};

extern K3D_S* lbl_8054E178;
extern float lbl_8054F060;                 // 0.0f
extern float lbl_805500B4;                 // 0.003125f (BlurFactor clamp)
extern char lbl_804A807C[];                // K3D heap
extern char __vt__15AFX_S_CrossFade[];

extern "C" long fn_8003C4D4(const char* a, const char* b);            // string equal (nonzero = equal)
extern "C" long fn_8003BD54(const void* a, const void* b, unsigned long n);   // memcmp-like (nonzero = differ)
extern "C" void fn_800403C4(void* heap, void* p);                    // K3D heap free
extern "C" void* __ct__14AFX_S_ExternalFv(void* self);
extern "C" void* __dt__14AFX_S_ExternalFv(void* self, short flag);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" long fn_80292550(void* self);
extern "C" void fn_802927A0(void* self, long arg);

void MTH_Vec4Scale(MTH_tt_Vector4* d, const MTH_tt_Vector4* s, float k);
void MTH_Vec4AddScaleEqual(MTH_tt_Vector4* d, const MTH_tt_Vector4* s, float k);
void MTH_Matrix43Copy(MTH_tt_Matrix43* d, const MTH_tt_Matrix44* s);
void MTH_Matrix43Scale(MTH_tt_Matrix43* d, const MTH_tt_Matrix43* s, float k);
void MTH_Matrix43AddScaleEqual(MTH_tt_Matrix43* d, const MTH_tt_Matrix43* s, float k);
void MTH_Matrix44InvertReal(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* s);
void MEM_M_clearmemDC(void* p, unsigned long n);
extern "C" void DCStoreRangeNoSync(void* p, unsigned long n);
extern "C" void PPCSync();

// Stitched-skin pieces used by fn_802927A0 (layouts as in math_802572BC.cpp).
struct K3D_VertexBuffer;
struct K3D_GizmosArray { void Compute(unsigned short n); };
struct K3D_VertexBufferManager_WII {
    void LockStorage(unsigned long size, unsigned long b, K3D_VertexBuffer* vb, void** out, bool c);
};
extern "C" K3D_VertexBuffer* fn_80276FD4(K3D_VertexBufferManager_WII* mgr);        // new vertex buffer
extern "C" void fn_80277034(K3D_VertexBufferManager_WII* mgr, K3D_VertexBuffer* vb); // free it
struct SKIN_stitch_ { float w[4]; unsigned char b[4]; };   // 0x14: four weights, four bone indices
class GOM_skin {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual bool b_Applyable() const;                      // vtable +0x2C
    void ComputeBonesMatrices(MTH_tt_Matrix43* out) const;
};

// ---- AFX_S_OldMovie::SetParamsFromVars(K3D_HLSL_tt_StoreVar*, unsigned long, unsigned long) ----
// Each entry is matched by name (a chain of compares); a matched entry stores its value into the effect
// block (float fields at +0x2C..+0x50, vector3s at +0x3C and +0x54) and, when the flag is set, hands the
// field address back through entry->out.
struct AFX_S_OldMovie {
    void SetParamsFromVars(K3D_HLSL_tt_StoreVar* arr, unsigned long count, unsigned long flag);
};

// The original TU's string pool (.rodata lbl_8042CEE0): the AFX parameter names of the neighbouring functions
// come first, the OldMovie names start at +0x104. Kept as one block so the pool offsets match.
static const char strpool_8042CEE0[0x170] = {
    0x42, 0x69, 0x67, 0x42, 0x6c, 0x75, 0x72, 0x46, 0x61, 0x63, 0x74, 0x6f, 0x72, 0x00, 0x00, 0x00,
    0x73, 0x68, 0x65, 0x6c, 0x6c, 0x6e, 0x75, 0x6d, 0x62, 0x65, 0x72, 0x00, 0x76, 0x63, 0x6f, 0x6c,
    0x6f, 0x72, 0x61, 0x64, 0x64, 0x00, 0x00, 0x00, 0x63, 0x6f, 0x6c, 0x6f, 0x72, 0x62, 0x72, 0x69,
    0x67, 0x68, 0x74, 0x6e, 0x65, 0x73, 0x73, 0x00, 0x66, 0x61, 0x63, 0x74, 0x6f, 0x72, 0x62, 0x72,
    0x69, 0x67, 0x68, 0x74, 0x6e, 0x65, 0x73, 0x73, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x63, 0x6f, 0x6c, 0x6f, 0x72, 0x73, 0x61, 0x74, 0x75, 0x72, 0x61, 0x74, 0x69, 0x6f, 0x6e, 0x00,
    0x66, 0x61, 0x63, 0x74, 0x6f, 0x72, 0x73, 0x61, 0x74, 0x75, 0x72, 0x61, 0x74, 0x69, 0x6f, 0x6e,
    0x00, 0x00, 0x00, 0x00, 0x63, 0x6f, 0x6c, 0x6f, 0x72, 0x63, 0x6f, 0x6e, 0x74, 0x72, 0x61, 0x73,
    0x74, 0x00, 0x00, 0x00, 0x66, 0x61, 0x63, 0x74, 0x6f, 0x72, 0x63, 0x6f, 0x6e, 0x74, 0x72, 0x61,
    0x73, 0x74, 0x00, 0x00, 0x63, 0x6f, 0x6c, 0x6f, 0x72, 0x61, 0x64, 0x64, 0x63, 0x6f, 0x65, 0x66,
    0x00, 0x00, 0x00, 0x00, 0x67, 0x6c, 0x6f, 0x77, 0x66, 0x61, 0x63, 0x74, 0x6f, 0x72, 0x00, 0x00,
    0x62, 0x69, 0x67, 0x62, 0x6c, 0x75, 0x72, 0x66, 0x61, 0x63, 0x74, 0x6f, 0x72, 0x00, 0x00, 0x00,
    0x6c, 0x69, 0x67, 0x68, 0x74, 0x64, 0x69, 0x72, 0x00, 0x00, 0x00, 0x00, 0x72, 0x65, 0x73, 0x69,
    0x7a, 0x65, 0x66, 0x61, 0x63, 0x74, 0x6f, 0x72, 0x00, 0x00, 0x00, 0x00, 0x62, 0x6c, 0x65, 0x6e,
    0x64, 0x66, 0x61, 0x63, 0x74, 0x6f, 0x72, 0x00, 0x6d, 0x75, 0x6c, 0x74, 0x69, 0x70, 0x6c, 0x69,
    0x63, 0x61, 0x74, 0x6f, 0x72, 0x00, 0x00, 0x00, 0x64, 0x69, 0x61, 0x6d, 0x65, 0x74, 0x65, 0x72,
    0x00, 0x00, 0x00, 0x00, 0x43, 0x69, 0x72, 0x63, 0x6c, 0x65, 0x52, 0x61, 0x74, 0x69, 0x6f, 0x00,
    0x42, 0x6c, 0x75, 0x72, 0x46, 0x61, 0x63, 0x74, 0x6f, 0x72, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x52, 0x65, 0x6d, 0x61, 0x6e, 0x65, 0x6e, 0x63, 0x65, 0x46, 0x61, 0x63, 0x74, 0x6f, 0x72, 0x00,
    0x43, 0x65, 0x6e, 0x74, 0x65, 0x72, 0x57, 0x69, 0x64, 0x74, 0x68, 0x00, 0x53, 0x61, 0x74, 0x75,
    0x72, 0x61, 0x74, 0x69, 0x6f, 0x6e, 0x00, 0x00, 0x43, 0x6f, 0x6e, 0x74, 0x72, 0x61, 0x73, 0x74,
    0x00, 0x00, 0x00, 0x00, 0x42, 0x72, 0x69, 0x67, 0x68, 0x74, 0x6e, 0x65, 0x73, 0x73, 0x00, 0x00,
    0x76, 0x42, 0x6f, 0x72, 0x64, 0x65, 0x72, 0x43, 0x6f, 0x6c, 0x6f, 0x72, 0x00, 0x00, 0x00, 0x00,
};
#define STRP(off) (sp + (off))

// Effect block fields written by SetParamsFromVars (offsets verified from the asm).
struct AFX_OldMovie_ {
    char pad00[0x2C];
    float circleRatio;                // +0x2C
    float blurFactor;                 // +0x30
    float remanenceFactor;            // +0x34
    float centerWidth;                // +0x38
    MTH_tt_Vector3 color;             // +0x3C
    float saturation;                 // +0x48
    float contrast;                   // +0x4C
    float brightness;                 // +0x50
    MTH_tt_Vector3 borderColor;       // +0x54
};

void AFX_S_OldMovie::SetParamsFromVars(K3D_HLSL_tt_StoreVar* arr, unsigned long count, unsigned long flag) {
    const char* sp = strpool_8042CEE0;
    if (arr == 0) return;
    AFX_OldMovie_* self = (AFX_OldMovie_*)this;
    K3D_HLSL_tt_StoreVar* e;
    unsigned long i;
    for (i = 0; i < count; i++) {
        e = &arr[i];
        if (e->type == 4) {
            if (fn_8003C4D4(e->name, STRP(0x104))) {
                self->circleRatio = *(float*)e->value;
                if (flag) e->out = &self->circleRatio;
            } else if (fn_8003C4D4(e->name, STRP(0x110))) {
                self->blurFactor = *(float*)e->value;
                if (flag) e->out = &self->blurFactor;
                if (self->blurFactor > 0.003125f) self->blurFactor = 0.003125f;
            } else if (fn_8003C4D4(e->name, STRP(0x120))) {
                self->remanenceFactor = *(float*)e->value;
                if (flag) e->out = &self->remanenceFactor;
            } else if (fn_8003C4D4(e->name, STRP(0x130))) {
                self->centerWidth = *(float*)e->value;
                if (flag) e->out = &self->centerWidth;
            } else if (fn_8003C4D4(e->name, STRP(0x13c))) {
                self->saturation = *(float*)e->value;
                if (flag) e->out = &self->saturation;
            } else if (fn_8003C4D4(e->name, STRP(0x148))) {
                self->contrast = *(float*)e->value;
                if (flag) e->out = &self->contrast;
            } else if (fn_8003C4D4(e->name, STRP(0x154))) {
                self->brightness = *(float*)e->value;
                if (flag) e->out = &self->brightness;
            }
        }
        if (e->type == 6) {
            if (fn_8003C4D4(e->name, STRP(0x160))) {
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&self->borderColor, (const MTH_tt_Vector3*)e->value);
                if (flag) e->out = &self->borderColor;
            } else if (fn_8003C4D4(e->name, "Color")) {
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&self->color, (const MTH_tt_Vector3*)e->value);
                if (flag) e->out = &self->color;
            }
        }
    }
}

// ---- AFX_S_CrossFade: ctor, deleting dtor ----
extern "C" void* __ct__15AFX_S_CrossFadeFv(void* self) {
    __ct__14AFX_S_ExternalFv(self);
    FLD(void*, self, 0x00) = __vt__15AFX_S_CrossFade;
    FLD(float, self, 0x38) = 0.0f;
    return self;
}

extern "C" void* __dt__15AFX_S_CrossFadeFv(void* self, short flag) {
    if (self != 0) {
        __dt__14AFX_S_ExternalFv(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- Trivial virtual overrides (empty bodies in the binary) ----
extern "C" void fn_802924E0() {}                 // AFX_S::FB_FreeAll()
extern "C" void fn_802924E4() {}                 // AFX_S::ComputeRenderability()
extern "C" void fn_802924E8() {}                 // AFX_S_External::SetParamsFromVars(...)

// AFX_S_*::u32_GetType(): effect type id.
extern "C" unsigned long fn_802924EC() { return 0x0B; }   // AFX_S_CrossFade
extern "C" unsigned long fn_802924F4() { return 0x0C; }   // AFX_S_OcclusionSilhouette
extern "C" unsigned long fn_802924FC() { return 0x09; }   // AFX_S_Water
extern "C" unsigned long fn_80292504() { return 0x08; }   // AFX_S_Refraction
extern "C" unsigned long fn_8029250C() { return 0x06; }   // AFX_S_Glow
extern "C" unsigned long fn_80292514() { return 0x0A; }   // AFX_S_OldMovie
extern "C" unsigned long fn_8029251C() { return 0x07; }   // AFX_S_Aspi
extern "C" unsigned long fn_80292524() { return 0x05; }   // AFX_S_GodRay
extern "C" unsigned long fn_8029252C() { return 0x04; }   // AFX_S_Remanence
extern "C" unsigned long fn_80292534() { return 0x03; }   // AFX_S_ColorCorrection
extern "C" unsigned long fn_8029253C() { return 0x02; }   // AFX_S_DepthBlur
extern "C" unsigned long fn_80292544() { return 0x01; }   // AFX_S_BigBlur

extern "C" void fn_8029254C() {}                 // AFX_S_External::Apply()

// GOM_skin::b_StitchSoft() const: false when the render root has no current block, the block is not
// flagged, or the range test (+0x98 > +0x9C) holds; true only when the object's virtual 0x2C says "no".
extern "C" long fn_80292550(void* self) {
    void* blk;
    char* root = (char*)lbl_8054E178;
    blk = FLD(void*, root, 0x430);
    if (blk != 0) {
        if (FLD(unsigned long, blk, 0x10) & 0x400000) return 1;
        if (FLD(float, root, 0x98) > FLD(float, root, 0x9C)) return 1;
        if (!((GOM_skin*)self)->b_Applyable()) return 1;
    }
    return 0;
}

// Per-object K3D_S update for a GOM_skin: copy the world matrix into the render root and, when the
// object's flags allow it, rebuild its bone set (fn_802927A0).
extern "C" void fn_802925D0(void* self) {
    void* blk = FLD(void*, lbl_8054E178, 0x430);
    if (FLD(void*, blk, 0xF0) == 0) return;
    FLD(void*, lbl_8054E178, 0x440) = (char*)FLD(void*, blk, 0xF0) + 8;
    lbl_8054E178->SetWorldMatrix((const MTH_tt_TrMatrix*)((char*)FLD(void*, blk, 0xF0) + 8));
    unsigned long flags = FLD(unsigned long, self, 0x04);
    if (!(flags & 0x2)) return;
    if (flags & 0x10000) FLD(unsigned long, lbl_8054E178, 0x41C) |= 0x08000000;
    MTH_tt_Matrix43 m43;
    FLD(unsigned long, lbl_8054E178, 0x1AFA4) = FLD(unsigned long, self, 0x30);
    MTH_Matrix43Copy(&m43, (const MTH_tt_Matrix44*)((char*)lbl_8054E178 + 0x350));
    if (fn_8003BD54(&m43, (char*)self + 0x34, 0x30) == 0) return;
    if (fn_80292550(self) != 0) return;
    fn_802927A0(self, 1);
}

// ---- Matrix helpers (named; kept after their callers in address order) ----
// Affine part of a Matrix44 (the first three columns of each of the four rows), paired-single copy.
void MTH_Matrix43Copy(MTH_tt_Matrix43* d, const MTH_tt_Matrix44* s) {
    register const float* _s = (const float*)s;
    register float* _d = (float*)d;
    register float b, a, e, c, h, g, j, i;
    asm {
        psq_l a, 0x0(_s), 0, 0
        psq_l b, 0x8(_s), 1, 0
        psq_l c, 0x10(_s), 0, 0
        psq_l e, 0x18(_s), 1, 0
        psq_l g, 0x20(_s), 0, 0
        psq_l h, 0x28(_s), 1, 0
        psq_l i, 0x30(_s), 0, 0
        psq_l j, 0x38(_s), 1, 0
        psq_st a, 0x0(_d), 0, 0
        psq_st b, 0x8(_d), 1, 0
        psq_st c, 0xc(_d), 0, 0
        psq_st e, 0x14(_d), 1, 0
        psq_st g, 0x18(_d), 0, 0
        psq_st h, 0x20(_d), 1, 0
        psq_st i, 0x24(_d), 0, 0
        psq_st j, 0x2c(_d), 1, 0
    }
}

void MTH_Matrix43Scale(MTH_tt_Matrix43* d, const MTH_tt_Matrix43* s, float k) {
    MTH_Vec4Scale((MTH_tt_Vector4*)d->f, (const MTH_tt_Vector4*)s->f, k);
    MTH_Vec4Scale((MTH_tt_Vector4*)(d->f + 4), (const MTH_tt_Vector4*)(s->f + 4), k);
    MTH_Vec4Scale((MTH_tt_Vector4*)(d->f + 8), (const MTH_tt_Vector4*)(s->f + 8), k);
}

void MTH_Matrix43AddScaleEqual(MTH_tt_Matrix43* d, const MTH_tt_Matrix43* s, float k) {
    MTH_Vec4AddScaleEqual((MTH_tt_Vector4*)d->f, (const MTH_tt_Vector4*)s->f, k);
    MTH_Vec4AddScaleEqual((MTH_tt_Vector4*)(d->f + 4), (const MTH_tt_Vector4*)(s->f + 4), k);
    MTH_Vec4AddScaleEqual((MTH_tt_Vector4*)(d->f + 8), (const MTH_tt_Vector4*)(s->f + 8), k);
}

// ---- 0x802927A0: GOM_skin stitch update for the GPU path ----
// Bone matrices are computed into the locked L2 cache (0xE0000000). For each stitch entry the weighted blend of
// its bone matrices (Matrix43) is multiplied by the view matrix and written transposed into a GX 3x4 position
// matrix (rows 1 and 2 negated) in a write-gather vertex buffer (blk+0x160 normals 3x3 / blk+0x15C positions),
// batches of 16 (with normals) or 32 (without) flushed with DCStoreRangeNoSync.
#define LC_BONES ((const MTH_tt_Matrix43*)0xE0000000)
#define MTH_M_Min(a, b) ((a) < (b) ? (a) : (b))
struct GX_Mtx34 { float m[12]; };
struct GX_Mtx33 { float m[9]; };

// 0x30-byte Matrix43 copy into self+0x34 (paired singles).
#define SKIN_M_Copy43To34(d, s) {                                                               \
    register char* _d = (char*)(d); register const float* _s = (s);                             \
    asm {                                                                                       \
        psq_l f0, 0x0(_s), 0, 0; psq_l f1, 0x8(_s), 0, 0; psq_st f1, 0x3c(_d), 0, 0; psq_st f0, 0x34(_d), 0, 0; \
        psq_l f0, 0x10(_s), 0, 0; psq_l f1, 0x18(_s), 0, 0; psq_st f1, 0x4c(_d), 0, 0; psq_st f0, 0x44(_d), 0, 0; \
        psq_l f0, 0x20(_s), 0, 0; psq_l f1, 0x28(_s), 0, 0; psq_st f1, 0x5c(_d), 0, 0; psq_st f0, 0x54(_d), 0, 0  \
    } }

// 4x4 transpose (paired singles).
#define MTH_M_Matrix44Transpose(d, s) {                                                         \
    register float* _d = (float*)(d); register const float* _s = (const float*)(s);              \
    asm {                                                                                       \
        psq_l f5, 0x0(_s), 0, 0; psq_l f4, 0x10(_s), 0, 0; psq_l f3, 0x8(_s), 0, 0;              \
        ps_merge00 f1, f5, f4; psq_l f2, 0x18(_s), 0, 0; ps_merge11 f0, f5, f4;                  \
        psq_l f5, 0x20(_s), 0, 0; psq_st f1, 0x0(_d), 0, 0; ps_merge00 f1, f3, f2;              \
        psq_st f0, 0x10(_d), 0, 0; ps_merge11 f0, f3, f2; psq_l f4, 0x30(_s), 0, 0;              \
        psq_st f1, 0x20(_d), 0, 0; ps_merge00 f1, f5, f4; psq_l f3, 0x28(_s), 0, 0;              \
        psq_st f0, 0x30(_d), 0, 0; ps_merge11 f0, f5, f4; psq_l f2, 0x38(_s), 0, 0;              \
        psq_st f1, 0x8(_d), 0, 0; ps_merge00 f1, f3, f2; psq_st f0, 0x18(_d), 0, 0;              \
        ps_merge11 f0, f3, f2; psq_st f1, 0x28(_d), 0, 0; psq_st f0, 0x38(_d), 0, 0              \
    } }

// o (GX 3x4) = transpose(a * v) with rows 1 and 2 negated; n (3x3) = transpose(a33 * c33), rows 1, 2 negated.
#define SKIN_M_PosNrm(o, n, a, v, c) {                                                          \
    register float* _n = (n); register float* _o = (o);                                         \
    register const float* _a = (a); register const float* _v = (v); register const float* _c = (c); \
    asm {                                                                                       \
        psq_l f1, 0x0(_a), 0, 0; psq_l f2, 0x8(_a), 0, 0; psq_l f3, 0x10(_a), 0, 0;              \
        ps_merge01 f0, f1, f2; psq_l f6, 0x0(_v), 0, 0; psq_l f12, 0x0(_c), 0, 0;                \
        ps_merge10 f1, f1, f3; ps_merge01 f2, f2, f3; psq_l f7, 0x8(_v), 0, 0;                   \
        ps_muls0 f3, f0, f6; psq_l f13, 0x8(_c), 0, 0; ps_muls0 f4, f0, f12;                     \
        psq_l f9, 0x18(_v), 0, 0; psq_l f8, 0x10(_v), 0, 0; ps_madds1 f3, f1, f7, f3;            \
        psq_l f10, 0x20(_v), 0, 0; ps_madds1 f4, f1, f13, f4; psq_l f29, 0x18(_c), 0, 0;         \
        psq_l f11, 0x28(_v), 0, 0; ps_madds0 f3, f2, f9, f3; psq_l f30, 0x10(_c), 0, 0;          \
        psq_l f28, 0x20(_c), 0, 0; ps_madds0 f4, f2, f29, f4;                                    \
        psq_st f3, 0x0(_o), 0, 0; ps_muls1 f3, f0, f6; psq_st f4, 0x0(_n), 0, 0;                 \
        ps_muls1 f4, f0, f12; ps_madds0 f3, f1, f8, f3; ps_madds0 f4, f1, f30, f4;               \
        ps_madds1 f3, f2, f9, f3; ps_madds1 f4, f2, f29, f4; ps_neg f3, f3;                      \
        psq_st f3, 0x10(_o), 0, 0; ps_neg f4, f4; ps_muls0 f3, f0, f7;                           \
        psq_st f4, 0xc(_n), 0, 0; ps_muls0 f4, f0, f13; ps_madds1 f3, f1, f8, f3;                \
        ps_madds1 f4, f1, f30, f4; ps_madds0 f3, f2, f10, f3; ps_madds0 f4, f2, f28, f4;         \
        ps_neg f3, f3; ps_neg f4, f4; psq_st f3, 0x20(_o), 0, 0; psq_st f4, 0x18(_n), 0, 0;      \
        psq_l f1, 0x18(_a), 0, 0; psq_l f2, 0x20(_a), 0, 0; psq_l f3, 0x28(_a), 0, 0;            \
        ps_merge01 f0, f1, f2; ps_merge10 f1, f1, f3; ps_merge01 f2, f2, f3;                     \
        ps_muls0 f3, f0, f6; ps_muls0 f4, f0, f12; ps_madds1 f3, f1, f7, f3;                     \
        ps_madds1 f4, f1, f13, f4; ps_madds0 f3, f2, f9, f3; ps_madds0 f4, f2, f29, f4;          \
        ps_add f5, f3, f10; ps_merge01 f3, f3, f5; psq_st f3, 0x8(_o), 0, 0;                     \
        ps_muls1 f3, f0, f6; psq_st f4, 0x8(_n), 1, 0; ps_muls1 f4, f0, f12;                     \
        ps_madds0 f3, f1, f8, f3; ps_madds0 f4, f1, f30, f4; ps_madds1 f3, f2, f9, f3;           \
        ps_madds1 f4, f2, f29, f4; ps_sum1 f3, f11, f3, f3; ps_neg f4, f4; ps_neg f3, f3;        \
        psq_st f3, 0x18(_o), 0, 0; ps_muls0 f3, f0, f7; psq_st f4, 0x14(_n), 1, 0;               \
        ps_muls0 f4, f0, f13; ps_madds1 f3, f1, f8, f3; ps_madds1 f4, f1, f30, f4;               \
        ps_madds0 f3, f2, f10, f3; ps_madds0 f4, f2, f28, f4; ps_add f5, f3, f11;                \
        ps_neg f4, f4; ps_merge01 f3, f3, f5; ps_neg f3, f3;                                     \
        psq_st f3, 0x28(_o), 0, 0; psq_st f4, 0x20(_n), 1, 0                                     \
    } }

// o (GX 3x4) = transpose(a * v) with rows 1 and 2 negated.
#define SKIN_M_Pos(o, a, v) {                                                                   \
    register float* _o = (o); register const float* _a = (a); register const float* _v = (v);   \
    asm {                                                                                       \
        psq_l f1, 0x0(_a), 0, 0; psq_l f2, 0x8(_a), 0, 0; psq_l f3, 0x10(_a), 0, 0;              \
        ps_merge01 f0, f1, f2; psq_l f5, 0x0(_v), 0, 0; ps_merge10 f1, f1, f3;                   \
        psq_l f6, 0x8(_v), 0, 0; ps_merge01 f2, f2, f3; psq_l f8, 0x18(_v), 0, 0;                \
        ps_muls0 f3, f0, f5; psq_l f7, 0x10(_v), 0, 0; psq_l f9, 0x20(_v), 0, 0;                 \
        psq_l f10, 0x28(_v), 0, 0; ps_madds1 f3, f1, f6, f3; ps_madds0 f3, f2, f8, f3;           \
        psq_st f3, 0x0(_o), 0, 0; ps_muls1 f3, f0, f5; ps_madds0 f3, f1, f7, f3;                 \
        ps_madds1 f3, f2, f8, f3; ps_neg f3, f3; psq_st f3, 0x10(_o), 0, 0;                      \
        ps_muls0 f3, f0, f6; ps_madds1 f3, f1, f7, f3; ps_madds0 f3, f2, f9, f3;                 \
        ps_neg f3, f3; psq_st f3, 0x20(_o), 0, 0;                                                \
        psq_l f1, 0x18(_a), 0, 0; psq_l f2, 0x20(_a), 0, 0; psq_l f3, 0x28(_a), 0, 0;            \
        ps_merge01 f0, f1, f2; ps_merge10 f1, f1, f3; ps_merge01 f2, f2, f3;                     \
        ps_muls0 f3, f0, f5; ps_madds1 f3, f1, f6, f3; ps_madds0 f3, f2, f8, f3;                 \
        ps_add f4, f3, f9; ps_merge01 f3, f3, f4; psq_st f3, 0x8(_o), 0, 0;                      \
        ps_muls1 f3, f0, f5; ps_madds0 f3, f1, f7, f3; ps_madds1 f3, f2, f8, f3;                 \
        ps_sum1 f3, f10, f3, f3; ps_neg f3, f3; psq_st f3, 0x18(_o), 0, 0;                       \
        ps_muls0 f3, f0, f6; ps_madds1 f3, f1, f7, f3; ps_madds0 f3, f2, f9, f3;                 \
        ps_add f4, f3, f10; ps_merge01 f3, f3, f4; ps_neg f3, f3; psq_st f3, 0x28(_o), 0, 0      \
    } }

// GX 3x4 copy with row 1 negated, translation column left at the cleared 0.
#define SKIN_M_CopyNegRow1(d, s) {                                                              \
    register float* _d = (d); register const float* _s = (s);                                   \
    asm {                                                                                       \
        psq_l f2, 0x10(_s), 0, 0; psq_l f3, 0x18(_s), 1, 0; psq_l f1, 0x8(_s), 1, 0;             \
        ps_neg f2, f2; psq_l f4, 0x20(_s), 0, 0; ps_neg f3, f3; psq_l f5, 0x28(_s), 1, 0;        \
        psq_l f0, 0x0(_s), 0, 0;                                                                 \
        psq_st f0, 0x0(_d), 0, 0; psq_st f1, 0x8(_d), 1, 0; psq_st f2, 0x10(_d), 0, 0;           \
        psq_st f3, 0x18(_d), 1, 0; psq_st f4, 0x20(_d), 0, 0; psq_st f5, 0x28(_d), 1, 0          \
    } }

// NONMATCHING: 97.7% logic verified block by block (every call, offset, loop bound and paired-single op); the
// remaining diffs are GPR coloring of the loop variables/hoisted stack addresses (blk/mats/k get high registers
// here, low ones in the original) and f31 instead of f0 as the temp of the 3x3 normal copy. `if (*w)` (not
// `0.0f != *w`) reproduces the original fcmpu operand order.
extern "C" void fn_802927A0(void* self, long) {
    GOM_skin* skin = (GOM_skin*)self;
    char* blk = FLD(char*, lbl_8054E178, 0x430);
    MTH_tt_Matrix43 view;
    MTH_tt_Matrix43 nrmM;
    MTH_tt_Matrix44 inv;
    MTH_tt_Matrix44 invT;
    MTH_tt_Matrix43 tmpA;
    MTH_tt_Matrix43 tmpB;
    void* matBuf;
    void* nrmBuf;
    void* buf08;
    unsigned long hasNrm;
    char* mats;

    if (!skin->b_Applyable()) return;
    hasNrm = (FLD(unsigned long, blk, 0x10) & 0x100000) != 0;
    if (FLD(K3D_GizmosArray*, blk, 0xF0) != 0) FLD(K3D_GizmosArray*, blk, 0xF0)->Compute(1);
    skin->ComputeBonesMatrices((MTH_tt_Matrix43*)LC_BONES);
    if (FLD(K3D_VertexBuffer*, blk, 0x15C) == 0) {
        FLD(K3D_VertexBuffer*, blk, 0x15C) = fn_80276FD4(FLD(K3D_VertexBufferManager_WII*, lbl_8054E178, 0x8E0));
        FLD(K3D_VertexBuffer*, blk, 0x160) = fn_80276FD4(FLD(K3D_VertexBufferManager_WII*, lbl_8054E178, 0x8E0));
    }
    unsigned long nsz = 0x24;
    if (FLD(unsigned long, self, 0x04) & 0x10000) nsz *= FLD(unsigned short, self, 0x2C);
    FLD(K3D_VertexBufferManager_WII*, lbl_8054E178, 0x8E0)->LockStorage(
        nsz, FLD(unsigned long, lbl_8054E178, 0x428), FLD(K3D_VertexBuffer*, blk, 0x160), &nrmBuf, 0);
    FLD(K3D_VertexBufferManager_WII*, lbl_8054E178, 0x8E0)->LockStorage(
        FLD(unsigned short, self, 0x2C) * 0x30, FLD(unsigned long, lbl_8054E178, 0x428),
        FLD(K3D_VertexBuffer*, blk, 0x15C), &matBuf, 0);
    mats = (char*)matBuf;
    FLD(void*, lbl_8054E178, 0x440) = FLD(char*, blk, 0xF0) + 8;
    FLD(unsigned long, lbl_8054E178, 0x1AFA4) = FLD(unsigned long, self, 0x30);
    lbl_8054E178->SetWorldMatrix((const MTH_tt_TrMatrix*)(FLD(char*, blk, 0xF0) + 8));
    MTH_Matrix43Copy(&view, (const MTH_tt_Matrix44*)((char*)lbl_8054E178 + 0x350));
    SKIN_M_Copy43To34(self, view.f);
    MTH_Matrix44InvertReal(&inv, (const MTH_tt_Matrix44*)((char*)lbl_8054E178 + 0x350));
    MTH_M_Matrix44Transpose(&invT, &inv);
    MTH_Matrix43Copy(&nrmM, &invT);

    if (FLD(unsigned long, self, 0x04) & 0x10000) {
        unsigned char nInf = FLD(unsigned char, self, 0x26);
        unsigned short n = FLD(unsigned short, self, 0x2C);
        GX_Mtx34* mOut = (GX_Mtx34*)mats;
        GX_Mtx33* nOut = (GX_Mtx33*)nrmBuf;
        SKIN_stitch_* e = FLD(SKIN_stitch_*, self, 0x28);
        unsigned long i = 0;
        char* nBatch = (char*)nrmBuf;
        char* mBatch = mats;
        FLD(unsigned long, lbl_8054E178, 0x41C) |= 0x08000000;
        while (i < n) {
            unsigned long k = 0x10;
            if (n - i < 0x10) k = n - i;
            MEM_M_clearmemDC(mBatch, k * 0x30);
            MEM_M_clearmemDC(nBatch, k * 0x24);
            for (k = 0; k < 0x10 && i < n; k++, i++, e++) {
                unsigned long j;
                unsigned char* b = &e->b[1];
                float* w = &e->w[1];
                MTH_Matrix43Scale(&tmpA, LC_BONES + e->b[0], e->w[0]);
                for (j = 1; j < nInf; j++, b++, w++) {
                    if (*w) MTH_Matrix43AddScaleEqual(&tmpA, LC_BONES + *b, *w);
                }
                SKIN_M_PosNrm((float*)mOut++, (float*)nOut++, tmpA.f, view.f, nrmM.f);
            }
            DCStoreRangeNoSync(mBatch, k * 0x30);
            DCStoreRangeNoSync(nBatch, k * 0x24);
            mBatch += 0x300;
            nBatch += 0x240;
        }
    } else {
        float* nm = (float*)nrmBuf;
        nm[0] = nrmM.f[0];
        nm[3] = -nrmM.f[1];
        nm[6] = -nrmM.f[2];
        nm[1] = nrmM.f[3];
        nm[4] = -nrmM.f[4];
        nm[7] = -nrmM.f[5];
        nm[2] = nrmM.f[6];
        nm[5] = -nrmM.f[7];
        nm[8] = -nrmM.f[8];
        DCStoreRangeNoSync(nrmBuf, 0x24);
        GX_Mtx34* mOut = (GX_Mtx34*)mats;
        unsigned long i = 0;
        unsigned char nInf = FLD(unsigned char, self, 0x26);
        unsigned short n = FLD(unsigned short, self, 0x2C);
        SKIN_stitch_* e = FLD(SKIN_stitch_*, self, 0x28);
        char* mBatch = mats;
        while (i < n) {
            unsigned long k;
            MEM_M_clearmemDC(mBatch, MTH_M_Min(n - i, 0x20) * 0x30);
            for (k = 0; k < 0x20 && i < n; k++, i++, e++) {
                unsigned long j;
                unsigned char* b = &e->b[1];
                float* w = &e->w[1];
                MTH_Matrix43Scale(&tmpB, LC_BONES + e->b[0], e->w[0]);
                for (j = 1; j < nInf; j++, b++, w++) {
                    if (*w) MTH_Matrix43AddScaleEqual(&tmpB, LC_BONES + *b, *w);
                }
                SKIN_M_Pos((float*)mOut++, tmpB.f, view.f);
            }
            DCStoreRangeNoSync(mBatch, k * 0x30);
            mBatch += 0x600;
        }
    }

    if (hasNrm) {
        PPCSync();
        if (FLD(K3D_VertexBuffer*, blk, 0x164) == 0) {
            FLD(K3D_VertexBuffer*, blk, 0x164) = fn_80276FD4(FLD(K3D_VertexBufferManager_WII*, lbl_8054E178, 0x8E0));
        }
        FLD(K3D_VertexBufferManager_WII*, lbl_8054E178, 0x8E0)->LockStorage(
            FLD(unsigned short, self, 0x2C) * 0x30, FLD(unsigned long, lbl_8054E178, 0x428),
            FLD(K3D_VertexBuffer*, blk, 0x164), &buf08, 0);
        unsigned short n = FLD(unsigned short, self, 0x2C);
        char* dst = (char*)buf08;
        unsigned long i = 0;
        while (i < n) {
            MEM_M_clearmemDC(dst, MTH_M_Min(n - i, 0x20) * 0x30);
            GX_Mtx34* d = (GX_Mtx34*)dst;
            unsigned long k;
            for (k = 0; k < 0x20 && i < n; k++, i++) {
                SKIN_M_CopyNegRow1((float*)d, (const float*)mats);
                mats += 0x30;
                d++;
            }
            DCStoreRangeNoSync(dst, k * 0x30);
            dst += 0x600;
        }
    } else if (FLD(K3D_VertexBuffer*, blk, 0x164) != 0) {
        fn_80277034(FLD(K3D_VertexBufferManager_WII*, lbl_8054E178, 0x8E0), FLD(K3D_VertexBuffer*, blk, 0x164));
        FLD(K3D_VertexBuffer*, blk, 0x164) = 0;
    }
    FLD(unsigned long, FLD(char*, lbl_8054E178, 0x8E0), 0x1C) = 1;
}
