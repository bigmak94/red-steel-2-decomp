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

// ---- AFX_S_OldMovie::SetParamsFromVars(K3D_HLSL_tt_StoreVar*, unsigned long, unsigned long) ----
// Each entry is matched by name (a chain of compares); a matched entry stores its value into the effect
// block (float fields at +0x2C..+0x50, vector3s at +0x3C and +0x54) and, when the flag is set, hands the
// field address back through entry->out.
struct AFX_S_OldMovie {
    void SetParamsFromVars(K3D_HLSL_tt_StoreVar* arr, unsigned long count, unsigned long flag);
};

// NONMATCHING: 95% the parameter-name pool is laid out by this TU (target addresses the table at 0x104..0x160 of one block)
void AFX_S_OldMovie::SetParamsFromVars(K3D_HLSL_tt_StoreVar* arr, unsigned long count, unsigned long flag) {
    if (arr == 0) return;
    char* self = (char*)this;
    float clampMax = lbl_805500B4;
    for (unsigned long i = 0; i < count; i++) {
        K3D_HLSL_tt_StoreVar* e = &arr[i];
        if (e->type == 4) {
            if (fn_8003C4D4(e->name, "CircleRatio")) {
                FLD(float, self, 0x2C) = *(float*)e->value;
                if (flag) e->out = self + 0x2C;
            } else if (fn_8003C4D4(e->name, "BlurFactor")) {
                FLD(float, self, 0x30) = *(float*)e->value;
                if (flag) e->out = self + 0x30;
                if (FLD(float, self, 0x30) > clampMax) FLD(float, self, 0x30) = clampMax;
            } else if (fn_8003C4D4(e->name, "RemanenceFactor")) {
                FLD(float, self, 0x34) = *(float*)e->value;
                if (flag) e->out = self + 0x34;
            } else if (fn_8003C4D4(e->name, "CenterWidth")) {
                FLD(float, self, 0x38) = *(float*)e->value;
                if (flag) e->out = self + 0x38;
            } else if (fn_8003C4D4(e->name, "Saturation")) {
                FLD(float, self, 0x48) = *(float*)e->value;
                if (flag) e->out = self + 0x48;
            } else if (fn_8003C4D4(e->name, "Contrast")) {
                FLD(float, self, 0x4C) = *(float*)e->value;
                if (flag) e->out = self + 0x4C;
            } else if (fn_8003C4D4(e->name, "Brightness")) {
                FLD(float, self, 0x50) = *(float*)e->value;
                if (flag) e->out = self + 0x50;
            }
        } else if (e->type == 6) {
            if (fn_8003C4D4(e->name, "vBorderColor")) {
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)(self + 0x54), (const MTH_tt_Vector3*)e->value);
                if (flag) e->out = self + 0x54;
            } else if (fn_8003C4D4(e->name, "Color")) {
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)(self + 0x3C), (const MTH_tt_Vector3*)e->value);
                if (flag) e->out = self + 0x3C;
            }
        }
    }
}

// ---- AFX_S_CrossFade: ctor, deleting dtor ----
// NONMATCHING: 76% vptr store and return-value register order
extern "C" void* __ct__15AFX_S_CrossFadeFv(void* self) {
    __ct__14AFX_S_ExternalFv(self);
    float z = lbl_8054F060;
    FLD(void*, self, 0x00) = __vt__15AFX_S_CrossFade;
    FLD(float, self, 0x38) = z;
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
// NONMATCHING: 92% register choice for the vtable call and the boolean return
extern "C" long fn_80292550(void* self) {
    void* blk;
    K3D_S* root = lbl_8054E178;
    blk = FLD(void*, root, 0x430);
    if (blk != 0) {
        if (FLD(unsigned long, blk, 0x10) & 0x400000) return 1;
        if (FLD(float, root, 0x98) > FLD(float, root, 0x9C)) return 1;
        long r = ((long (*)(void*))((*(void***)self)[11]))(self);
        if (r == 0) return 1;
        return 0;
    }
    return 0;
}

// Per-object K3D_S update for a GOM_skin: copy the world matrix into the render root and, when the
// object's flags allow it, rebuild its bone set (fn_802927A0).
// NONMATCHING: 99% one register choice in the final call sequence
extern "C" void fn_802925D0(void* self) {
    void* blk = FLD(void*, lbl_8054E178, 0x430);
    void* tr = FLD(void*, blk, 0xF0);
    if (tr == 0) return;
    FLD(void*, lbl_8054E178, 0x440) = (char*)tr + 8;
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

// fn_802927A0 (0x802927A0-0x80292FCC, 2092 bytes): not written. GOM_skin bone-matrix blend into the write-gather
// vertex buffers (locks two K3D_VertexBufferManager storages, builds per-bone Matrix43s with the 0x30 stride,
// blends up to 0x10 / 0x20 vertices per pass with paired-single math and DCStoreRange flushes).
