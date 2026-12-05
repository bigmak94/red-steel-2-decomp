// LRP blend and duplicate helpers, then the LRP load callback and the AnimSnap (EVE) event code, 0x801AFA94-0x801B09D0.
// LRP instance: vptr at +0x00, flags at +0x04 (0x20000/0x40000/0x80000/0x100000 gate the apply blocks), owner OBJ at +0x18,
// sub-object (K3D_tt_RenderParams) at +0x24, float at +0x28, words at +0x2C..+0x38, byte at +0x3C.
// LRPBlendStruct: four MTH_tt_Vector4 at +0x00/+0x10/+0x20/+0x30/+0x40, scalars at +0x54..+0x110, 8 floats at +0x110.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct MTH_tt_Vector4 { float x, y, z, w; };
struct MTH_tt_TrMatrix;
struct LRPBlendStruct;
struct K3D_tt_RenderParams;
struct ABGRf_;
struct TOOarray;
struct LOA_tt_Ref;
struct EVE_tt_ListTracks;
struct EVE_tt_Track;
struct EVE_tt_ListParams;
struct EVE_tt_Param;
struct K3D_HLSL_Instance;
class LRP;

extern void* lbl_8054DD84;          // universe
extern void* lbl_8054DD80;          // loader
extern void* lbl_8054E178;          // K3D renderer (K3D_S)

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" float fn_80085FD0(float a, float b, float t);
unsigned long ABGR_u32_Interpol2ColorsLerp(unsigned long a, unsigned long b, float t);
void ABGR_SetABGR(ABGRf_* dst, unsigned long c);
extern "C" void fn_8012107C(void* self, void* owner, void* nw, unsigned long u);
extern "C" void fn_801210A4(void* self);
extern "C" float fn_8010B35C(void* m, const MTH_tt_Vector3* v, long z);
extern "C" void* fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" void* fn_8006D108(void* ob, long a, long b);
extern "C" void* fn_8003101C(void* loader, void* src, unsigned long* out, long x, long y, long z);
extern "C" long fn_800312A4(unsigned long id, void** ref, LRP* (*cb)(LOA_tt_Ref*), void* ob, long z);
extern "C" void* fn_801216E8(void* lrp, void* cur, void* ref);
extern "C" void fn_801217E8(void* lrp, void* ref);
extern "C" void fn_80137728(void* universe, void* sub, void* cur, unsigned long* cnt);
extern "C" void fn_80137B4C(void* universe, void* a, void* p, long b, long c);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" unsigned short fn_8002CC1C(void* cursor, long kind, long flags);
extern "C" unsigned char fn_8002C964(void* cursor, long kind, long flags);
extern "C" float fn_8002CE54(void* cursor, long kind, long flags);
extern "C" char* fn_80196688(EVE_tt_Track* tr, unsigned short idx);
extern "C" char* fn_8018A2FC(EVE_tt_Track* tr, unsigned long idx, unsigned long* a, unsigned short* b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
void MTH_TrMatrixOrthonormalize(MTH_tt_TrMatrix* m);
void MTH_Vec4AddScaleEqual(MTH_tt_Vector4* d, const MTH_tt_Vector4* a, float s);
void MTH_Vec4ScaleEqual(MTH_tt_Vector4* v, float s);
void MTH_Vec4SetNull(MTH_tt_Vector4* v);

class ViD {
public:
    void* po_ModifierGetByType(TOOarray* arr, unsigned short type, unsigned long u);
};

struct OBJ {
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
    static const MTH_tt_TrMatrix* pt_GetMatrixInit();
};

class K3D_S {
public:
    void AFX_Destroy(K3D_HLSL_Instance* h);
};

struct K3D_HLSL_Instance {
    void Destroy();
};

// Virtual slot 0x6C (index 25 after the two header words) is the duplicate/instance factory; slot 0x08 is the deleting dtor.
class LRP {
public:
    virtual void vf0(short flag);
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual LRP* vf25(OBJ* owner, MDF* mdf);

    static LRP* spo_GetNewLRPInstance(OBJ* owner, MDF* mdf);
    LRP* po_Duplicate(OBJ* owner, unsigned long u, MDF* mdf);
    void Register(unsigned long arg);
    long Load(OBJ* owner, unsigned long id, void** ref);
    float ComputeLRPFactor(const MTH_tt_Vector3* v);
    void ApplyBRP(LRPBlendStruct* out, float s) const;
    static void InitBRP(LRPBlendStruct* b, const K3D_tt_RenderParams* src);
    static void MulBRP(LRPBlendStruct* b, float* w);
    static void BlendRenderParameters(K3D_tt_RenderParams* a, const K3D_tt_RenderParams* b, float* w);
};

class EVE {
public:
    static char* AnimSnapEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                         unsigned long* a, unsigned short* b);
    static void AnimSnapTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr);
    static void AnimSnapEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                   EVE_tt_ListParams* params, EVE_tt_Param* p, float f);
    static void AnimSnapEvent_BeforePlay(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_ListParams* params,
                                         EVE_tt_Param* p);
    static void AFXEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
};

// Duplicate: a new instance from the virtual factory, then the field-by-field copy of the sub-object and the scalars.
// NONMATCHING: 69.7% copy loops: lwzu/stwu shape and register allocation differ; logic follows asm
LRP* LRP::po_Duplicate(OBJ* owner, unsigned long u, MDF* mdf) {
    LRP* nw = this->vf25(owner, mdf);
    fn_8012107C(this, owner, nw, u);
    char* d = (char*)FLD(void*, nw, 0x24);
    char* s = (char*)FLD(void*, this, 0x24);
    FLD(unsigned char, d, 0) = FLD(unsigned char, s, 0);
    FLD(unsigned char, d, 1) = FLD(unsigned char, s, 1);
    FLD(unsigned char, d, 2) = FLD(unsigned char, s, 2);
    FLD(unsigned char, d, 3) = FLD(unsigned char, s, 3);
    FLD(unsigned long, d, 4) = FLD(unsigned long, s, 4);
    FLD(unsigned long, d, 8) = FLD(unsigned long, s, 8);
    FLD(unsigned long, d, 0xC) = FLD(unsigned long, s, 0xC);
    FLD(unsigned long, d, 0x10) = FLD(unsigned long, s, 0x10);
    {
        unsigned long* ps = (unsigned long*)(s + 0x10);
        unsigned long* pd = (unsigned long*)(d + 0x10);
        for (int i = 0; i < 4; i++) {
            unsigned long x = ps[1];
            unsigned long y = *(ps += 2);
            pd[1] = x;
            *(pd += 2) = y;
        }
        pd[1] = ps[1];
    }
    {
        unsigned long* ps = (unsigned long*)(s + 0x34);
        unsigned long* pd = (unsigned long*)(d + 0x34);
        for (int i = 0; i < 7; i++) {
            unsigned long x = ps[1];
            unsigned long y = *(ps += 2);
            pd[1] = x;
            *(pd += 2) = y;
        }
        pd[1] = ps[1];
    }
    FLD(unsigned long, d, 0x74) = FLD(unsigned long, s, 0x74);
    FLD(unsigned long, d, 0x78) = FLD(unsigned long, s, 0x78);
    FLD(unsigned long, d, 0x7C) = FLD(unsigned long, s, 0x7C);
    FLD(unsigned long, d, 0x80) = FLD(unsigned long, s, 0x80);
    {
        unsigned long* ps = (unsigned long*)(s + 0x80);
        unsigned long* pd = (unsigned long*)(d + 0x80);
        for (int i = 0; i < 7; i++) {
            unsigned long x = ps[1];
            unsigned long y = *(ps += 2);
            pd[1] = x;
            *(pd += 2) = y;
        }
    }
    FLD(unsigned long, d, 0xBC) = FLD(unsigned long, s, 0xBC);
    {
        unsigned long* ps = (unsigned long*)(s + 0xBC);
        unsigned long* pd = (unsigned long*)(d + 0xBC);
        for (int i = 0; i < 4; i++) {
            unsigned long x = ps[1];
            unsigned long y = *(ps += 2);
            pd[1] = x;
            *(pd += 2) = y;
        }
    }
    FLD(unsigned char, d, 0xE0) = FLD(unsigned char, s, 0xE0);
    FLD(unsigned char, d, 0xE1) = FLD(unsigned char, s, 0xE1);
    FLD(float, nw, 0x28) = FLD(float, this, 0x28);
    memcpy((char*)nw + 0x2C, (char*)this + 0x2C, 0x10);
    FLD(unsigned char, nw, 0x3C) = FLD(unsigned char, this, 0x3C);
    return nw;
}

extern "C" void fn_801AFC3C(void* self) { fn_801210A4(self); }
extern "C" void fn_801AFC40(void* self) { }
extern "C" void fn_801AFC44(void* self) { }

// Forwarder-like: returns the blend factor of the LRP at point v (0 when inactive, 1 when the distance is below zero).
// NONMATCHING: 96.1% one instruction short in the sqrt/branch layout
float LRP::ComputeLRPFactor(const MTH_tt_Vector3* v) {
    void* owner = FLD(void*, this, 0x18);
    if (owner == 0 || (FLD(unsigned long, this, 4) & 0xFF1E0002) == 0) return 0.0f;
    void* m = ((ViD*)lbl_8054DD84)->po_ModifierGetByType((TOOarray*)((char*)owner + 0x2C), 0x13, FLD(unsigned char, this, 0x3C));
    if (m == 0) return 0.0f;
    float d = fn_8010B35C(m, v, 0);
    if (d <= 0.0f) return 1.0f;
    float t = FLD(float, this, 0x28);
    if (t <= 0.0f) return 0.0f;
    float len = 0.0f;
    if (d > 0.0f) {
        register float s = d;
        register float r;
        asm { frsqrte r, s }
        len = d * ((3.0f - r * r * d) * (0.5f * r));
    }
    if (len > t) return 0.0f;
    return 1.0f - len / t;
}

// NONMATCHING: 98.9% register allocation of the temporary vector
void LRP::ApplyBRP(LRPBlendStruct* out, float s) const {
    char* o = (char*)out;
    if (FLD(unsigned long, this, 4) & 0x20000) {
        MTH_tt_Vector4 c;
        ABGR_SetABGR((ABGRf_*)&c, FLD(unsigned long, FLD(void*, this, 0x24), 8));
        MTH_Vec4AddScaleEqual((MTH_tt_Vector4*)o, &c, s);
        ABGR_SetABGR((ABGRf_*)&c, FLD(unsigned long, FLD(void*, this, 0x24), 0xC));
        MTH_Vec4AddScaleEqual((MTH_tt_Vector4*)(o + 0x10), &c, s);
        ABGR_SetABGR((ABGRf_*)&c, FLD(unsigned long, FLD(void*, this, 0x24), 4));
        MTH_Vec4AddScaleEqual((MTH_tt_Vector4*)(o + 0x20), &c, s);
        ABGR_SetABGR((ABGRf_*)&c, FLD(unsigned long, FLD(void*, this, 0x24), 0x10));
        MTH_Vec4AddScaleEqual((MTH_tt_Vector4*)(o + 0x40), &c, s);
    }
    if (FLD(unsigned long, this, 4) & 0x40000) {
        if (1.0f == s) FLD(unsigned long, o, 0x88) = FLD(unsigned long, FLD(void*, this, 0x24), 0x38);
        FLD(float, o, 0x8C) = FLD(float, FLD(void*, this, 0x24), 0x3C) * s + FLD(float, o, 0x8C);
        FLD(float, o, 0x90) = FLD(float, FLD(void*, this, 0x24), 0x40) * s + FLD(float, o, 0x90);
        FLD(float, o, 0x98) = FLD(float, FLD(void*, this, 0x24), 0x48) * s + FLD(float, o, 0x98);
        MTH_tt_Vector4 c;
        ABGR_SetABGR((ABGRf_*)&c, FLD(unsigned long, FLD(void*, this, 0x24), 0x44));
        MTH_Vec4AddScaleEqual((MTH_tt_Vector4*)(o + 0x30), &c, s);
    }
    if (FLD(unsigned long, this, 4) & 0x80000) {
        if (1.0f == s) FLD(unsigned long, o, 0xC8) = FLD(unsigned long, FLD(void*, this, 0x24), 0x78);
        FLD(float, o, 0xCC) = FLD(float, FLD(void*, this, 0x24), 0x7C) * s + FLD(float, o, 0xCC);
        FLD(float, o, 0xD0) = FLD(float, FLD(void*, this, 0x24), 0x80) * s + FLD(float, o, 0xD0);
    }
    if (FLD(unsigned long, this, 4) & 0x100000) {
        FLD(float, o, 0x64) = FLD(float, FLD(void*, this, 0x24), 0x14) * s + FLD(float, o, 0x64);
        FLD(float, o, 0x70) = FLD(float, FLD(void*, this, 0x24), 0x20) * s + FLD(float, o, 0x70);
    }
    for (int i = 0; i < 8; i++) {
        if (FLD(unsigned long, this, 4) & (0x100u << i)) {
            FLD(float, o, 0x110 + i * 4) = s * FLD(float, FLD(void*, this, 0x24), 0xC0 + i * 4) + FLD(float, o, 0x110 + i * 4);
        }
    }
}

void MTH_Vec4AddScaleEqual(MTH_tt_Vector4* d, const MTH_tt_Vector4* a, float s) {
    register MTH_tt_Vector4* pd = d;
    register const MTH_tt_Vector4* pa = a;
    register float k = s;
    asm {
        psq_l f0, 0(pd), 0, 0
        psq_l f2, 0(pa), 0, 0
        psq_l f3, 8(pd), 0, 0
        psq_l f4, 8(pa), 0, 0
        ps_madds0 f0, f2, k, f0
        ps_madds0 f3, f4, k, f3
        psq_st f0, 0(pd), 0, 0
        psq_st f3, 8(pd), 0, 0
    }
}

// Multiply the LRP blend structure by the weights (4 weight slots + 8 channel weights).
// NONMATCHING: 95.4% scalar multiply register allocation and order
void LRP::MulBRP(LRPBlendStruct* b, float* w) {
    char* p = (char*)b;
    MTH_Vec4ScaleEqual((MTH_tt_Vector4*)p, w[0]);
    MTH_Vec4ScaleEqual((MTH_tt_Vector4*)(p + 0x10), w[0]);
    MTH_Vec4ScaleEqual((MTH_tt_Vector4*)(p + 0x20), w[0]);
    MTH_Vec4ScaleEqual((MTH_tt_Vector4*)(p + 0x40), w[0]);
    MTH_Vec4ScaleEqual((MTH_tt_Vector4*)(p + 0x30), w[1]);
    FLD(float, p, 0x8C) = FLD(float, p, 0x8C) * w[1];
    FLD(float, p, 0x90) = FLD(float, p, 0x90) * w[1];
    FLD(float, p, 0x98) = FLD(float, p, 0x98) * w[1];
    FLD(float, p, 0xCC) = FLD(float, p, 0xCC) * w[2];
    FLD(float, p, 0xD0) = FLD(float, p, 0xD0) * w[2];
    FLD(float, p, 0x64) = FLD(float, p, 0x64) * w[3];
    FLD(float, p, 0x70) = FLD(float, p, 0x70) * w[3];
    for (int i = 0; i < 8; i++) {
        FLD(float, p, 0x110 + i * 4) = FLD(float, p, 0x110 + i * 4) * w[4 + i];
    }
}

void MTH_Vec4ScaleEqual(MTH_tt_Vector4* v, float s) {
    register MTH_tt_Vector4* p = v;
    register float k = s;
    asm {
        psq_l f0, 0(p), 0, 0
        psq_l f2, 8(p), 0, 0
        ps_muls0 f0, f0, k
        ps_muls0 f2, f2, k
        psq_st f0, 0(p), 0, 0
        psq_st f2, 8(p), 0, 0
    }
}

// NONMATCHING: 99.7% register allocation of the zero stores
void LRP::InitBRP(LRPBlendStruct* b, const K3D_tt_RenderParams* src) {
    char* p = (char*)b;
    const char* s = (const char*)src;
    MTH_Vec4SetNull((MTH_tt_Vector4*)p);
    FLD(unsigned long, p, 0x58) = 0;
    MTH_Vec4SetNull((MTH_tt_Vector4*)(p + 0x10));
    FLD(unsigned long, p, 0x5C) = 0;
    MTH_Vec4SetNull((MTH_tt_Vector4*)(p + 0x20));
    FLD(unsigned long, p, 0x54) = 0;
    MTH_Vec4SetNull((MTH_tt_Vector4*)(p + 0x30));
    FLD(unsigned long, p, 0x94) = 0;
    MTH_Vec4SetNull((MTH_tt_Vector4*)(p + 0x40));
    FLD(unsigned long, p, 0x60) = 0;
    FLD(unsigned long, p, 0x88) = FLD(unsigned long, s, 0x38);
    FLD(float, p, 0x8C) = 0.0f;
    FLD(float, p, 0x90) = 0.0f;
    FLD(float, p, 0x98) = 0.0f;
    FLD(unsigned long, p, 0xC8) = FLD(unsigned long, s, 0x78);
    FLD(float, p, 0xCC) = 0.0f;
    FLD(float, p, 0xD0) = 0.0f;
    FLD(float, p, 0x64) = 0.0f;
    FLD(float, p, 0x70) = 0.0f;
    for (int i = 0; i < 8; i++) {
        FLD(float, p, 0x110 + i * 4) = 0.0f;
    }
}

void MTH_Vec4SetNull(MTH_tt_Vector4* v) {
    float z = 0.0f;
    v->w = z;
    v->z = z;
    v->y = z;
    v->x = z;
}

// Blend the render parameters a towards b with the weights w (w[0..3] per group, w[4..11] per channel).
// NONMATCHING: 91.6% lerp call order and register allocation in the channel loop
void LRP::BlendRenderParameters(K3D_tt_RenderParams* a, const K3D_tt_RenderParams* b, float* w) {
    char* pa = (char*)a;
    const char* pb = (const char*)b;
    FLD(unsigned long, pa, 8) = ABGR_u32_Interpol2ColorsLerp(FLD(unsigned long, pa, 8), FLD(unsigned long, pb, 8), w[0]);
    FLD(unsigned long, pa, 0xC) = ABGR_u32_Interpol2ColorsLerp(FLD(unsigned long, pa, 0xC), FLD(unsigned long, pb, 0xC), w[0]);
    FLD(unsigned long, pa, 4) = ABGR_u32_Interpol2ColorsLerp(FLD(unsigned long, pa, 4), FLD(unsigned long, pb, 4), w[0]);
    FLD(unsigned long, pa, 0x38) = FLD(unsigned long, pb, 0x38);
    FLD(float, pa, 0x3C) = fn_80085FD0(FLD(float, pa, 0x3C), FLD(float, pb, 0x3C), w[1]);
    FLD(float, pa, 0x40) = fn_80085FD0(FLD(float, pa, 0x40), FLD(float, pb, 0x40), w[1]);
    FLD(float, pa, 0x48) = fn_80085FD0(FLD(float, pa, 0x48), FLD(float, pb, 0x48), w[1]);
    FLD(unsigned long, pa, 0x44) = ABGR_u32_Interpol2ColorsLerp(FLD(unsigned long, pa, 0x44), FLD(unsigned long, pb, 0x44), w[1]);
    FLD(unsigned long, pa, 0x78) = FLD(unsigned long, pb, 0x78);
    FLD(float, pa, 0x7C) = fn_80085FD0(FLD(float, pa, 0x7C), FLD(float, pb, 0x7C), w[2]);
    FLD(float, pa, 0x80) = fn_80085FD0(FLD(float, pa, 0x80), FLD(float, pb, 0x80), w[2]);
    FLD(float, pa, 0x14) = fn_80085FD0(FLD(float, pa, 0x14), FLD(float, pb, 0x14), w[3]);
    FLD(float, pa, 0x20) = fn_80085FD0(FLD(float, pa, 0x20), FLD(float, pb, 0x20), w[3]);
    for (int i = 0; i < 8; i++) {
        FLD(float, pa, 0xC0 + i * 4) = fn_80085FD0(FLD(float, pa, 0xC0 + i * 4), FLD(float, pb, 0xC0 + i * 4), w[4 + i]);
    }
    FLD(unsigned char, pa, 0xE0) = FLD(unsigned char, pa, 0xE0) | FLD(unsigned char, pb, 0xE0);
    FLD(unsigned char, pa, 0xE1) = FLD(unsigned char, pa, 0xE1) | FLD(unsigned char, pb, 0xE1);
}

extern "C" unsigned long fn_801B0310(void) { return 0x10; }

// Loader callback: create the LRP for the reference, read its stream (scalars, flags, optional sub-block) and register it.
// NONMATCHING: 95.0% stream read order and register allocation
extern "C" LRP* fn_801B0318(LOA_tt_Ref* ref) {
    unsigned long hdr;
    void* cur = fn_8003101C(lbl_8054DD80, ref, &hdr, 0, 0, -1);
    if (cur == 0) return 0;
    LRP* lrp = LRP::spo_GetNewLRPInstance(FLD(OBJ*, ref, 8), 0);
    cur = fn_801216E8(lrp, cur, FLD(void*, ref, 4));
    if (cur == 0) {
        if (lrp != 0) lrp->vf0(1);
        return 0;
    }
    unsigned long cnt = fn_8002CCDC(&cur, 2, 0, 0);
    FLD(float, lrp, 0x28) = fn_8002CE54(&cur, 2, 0);
    FLD(unsigned long, lrp, 0x2C) = fn_8002CCDC(&cur, 2, 0, 0);
    FLD(unsigned long, lrp, 0x30) = fn_8002CCDC(&cur, 2, 0, 0);
    FLD(unsigned long, lrp, 0x34) = fn_8002CCDC(&cur, 2, 0, 0);
    FLD(unsigned long, lrp, 0x38) = fn_8002CCDC(&cur, 2, 0, 0);
    FLD(unsigned char, lrp, 0x3C) = fn_8002C964(&cur, 2, 0);
    if (cnt < 1) {
        FLD(unsigned char, FLD(void*, lrp, 0x24), 0xE0) = fn_8002C964(&cur, 2, 0);
        FLD(unsigned char, FLD(void*, lrp, 0x24), 0xE1) = fn_8002C964(&cur, 2, 0);
    }
    fn_80137728(lbl_8054DD84, FLD(void*, lrp, 0x24), cur, &cnt);
    fn_801217E8(lrp, FLD(void*, ref, 4));
    return lrp;
}

long LRP::Load(OBJ* owner, unsigned long id, void** ref) {
    fn_800312A4(id, ref, fn_801B0318, owner, 0);
    return 1;
}

extern "C" void fn_801B0500(LRP* self) { self->Register(0); }

// Bone lookup: idx 0xFF gives the owner itself; otherwise entry idx of the table at +0x2C (0 when missing).
// NONMATCHING: 84.4% branch layout around the table lookup
extern "C" OBJ* fn_801B0508(OBJ* ob, unsigned short idx) {
    OBJ* r = ob;
    if (idx != 0xFF) {
        void* t = fn_80076DE4(lbl_8054DD84, (char*)r + 0x2C, 6, 0);
        r = 0;
        if (t != 0 && idx < FLD(unsigned short, t, 0x4C)) r = (OBJ*)FLD(void**, t, 0x50)[idx];
    }
    return r;
}

// Transform of an animated snap: the object's matrix (when it has a sub-block) is inverted and combined with base.
// NONMATCHING: 99.9% stack layout of the temporary matrices
extern "C" void fn_801B058C(MTH_tt_TrMatrix* a, MTH_tt_TrMatrix* out, OBJ* ob, MTH_tt_TrMatrix* base) {
    void* s = FLD(void*, ob, 0x84);
    unsigned long r0 = (s != 0) ? FLD(unsigned long, s, 0) : 0;
    if (r0 == 0) {
        if ((void*)out != (void*)base) memcpy(out, base, 0x90);
    } else {
        char tmp[0x90];
        char inv[0x90];
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, (const MTH_tt_TrMatrix*)fn_8006D108(ob, 1, 1));
        MTH_TrMatrixMul((MTH_tt_TrMatrix*)tmp, a, (const MTH_tt_TrMatrix*)inv);
        MTH_TrMatrixMul(out, (const MTH_tt_TrMatrix*)tmp, base);
    }
}

// NONMATCHING: 96.8% register allocation of the cursor
extern "C" char* fn_801B0634(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx, unsigned long* a, unsigned short* b) {
    char* cur = fn_8018A2FC(tr, idx, a, b);
    fn_8002CCDC(&cur, 2, 0, 0);
    if (FLD(unsigned long, lt, 0x14) >= 0xB) fn_8002CC1C(&cur, 2, 0);
    return cur;
}

// NONMATCHING: 98.3% dead first store to the cursor and register allocation
char* EVE::AnimSnapEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                   unsigned long* a, unsigned short* b) {
    char* cur = fn_8018A2FC(tr, idx, a, b);
    char* rec = fn_80196688(tr, idx);
    FLD(unsigned long, rec, 4) = fn_8002CCDC(&cur, 2, 0, 0);
    FLD(unsigned short, rec, 8) = fn_8002CC1C(&cur, 2, 0);
    FLD(unsigned short, rec, 0xA) = fn_8002CC1C(&cur, 2, 0);
    if (FLD(unsigned long, lt, 0x14) >= 0x18) {
        FLD(unsigned short, rec, 0xC) = fn_8002CC1C(&cur, 2, 0);
        FLD(unsigned short, rec, 0xE) = fn_8002CC1C(&cur, 2, 0);
    } else {
        FLD(unsigned short, rec, 0xC) = 0xFF;
        FLD(unsigned short, rec, 0xE) = 0;
    }
    return cur;
}

// NONMATCHING: 95.8% loop shape (counted loop vs pointer update)
void EVE::AnimSnapTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr) {
    char* rec = (char*)FLD(void*, tr, 0);
    for (unsigned long i = 0; i < FLD(unsigned short, tr, 8); i++) {
        fn_80137B4C(lbl_8054DD84, lbl_8054DD80, rec + 4, 0, 0);
        rec += 0x10;
    }
}

// NONMATCHING: 96.3% register allocation of the three bone lookups
void EVE::AnimSnapEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                             EVE_tt_ListParams* params, EVE_tt_Param* p, float f) {
    char* rec = fn_80196688(tr, idx);
    if (FLD(void*, params, 0) == 0) return;
    if (FLD(void*, rec, 4) == 0) return;
    OBJ* b1 = fn_801B0508((OBJ*)FLD(void*, params, 0), FLD(unsigned short, rec, 8));
    OBJ* b2 = fn_801B0508((OBJ*)FLD(void*, params, 0), FLD(unsigned short, rec, 0xA));
    OBJ* b3 = fn_801B0508((OBJ*)FLD(void*, params, 0), FLD(unsigned short, rec, 0xC));
    if (b1 == 0 || b2 == 0) return;
    char a[0x90];
    void* m1 = fn_8006D108(b1, 1, 1);
    if ((void*)a != m1) memcpy(a, m1, 0x90);
    void* m3 = fn_8006D108(b3, 1, 1);
    char tmp[0x90];
    fn_801B058C((MTH_tt_TrMatrix*)m3, (MTH_tt_TrMatrix*)tmp, b2, (MTH_tt_TrMatrix*)a);
    MTH_TrMatrixOrthonormalize((MTH_tt_TrMatrix*)tmp);
    b3->SetMatrix((const MTH_tt_TrMatrix*)tmp, 1, 1);
}

// NONMATCHING: 95.8% loop shape and register allocation
void EVE::AnimSnapEvent_BeforePlay(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_ListParams* params, EVE_tt_Param* p) {
    for (unsigned long i = 0; i < FLD(unsigned short, tr, 8); i++) {
        char* rec = fn_80196688(tr, i);
        OBJ* bone = fn_801B0508((OBJ*)FLD(void*, params, 0), FLD(unsigned short, rec, 0xC));
        bone->SetMatrix(OBJ::pt_GetMatrixInit(), 1, 1);
    }
}

// NONMATCHING: 99.8% register allocation
void EVE::AFXEvent_Destroy(EVE_tt_Track* tr, unsigned short idx) {
    char* rec = (char*)FLD(void*, tr, 0) + (unsigned long)idx * 12;
    if (FLD(void*, rec, 4) != 0) {
        ((K3D_S*)lbl_8054E178)->AFX_Destroy((K3D_HLSL_Instance*)FLD(void*, rec, 4));
        ((K3D_HLSL_Instance*)FLD(void*, rec, 4))->Destroy();
        FLD(void*, rec, 4) = 0;
    }
}
