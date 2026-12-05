// PAR_subsystem model linking, render/update/generate set flags and vertex-buffer setup, 0x801A3B6C-0x801A4330
// (packet D0519, part of a larger TU). Subsystem fields are reached through char offsets from the asm:
// +0x1B8 set flags (1 render, 2 update, 4 generate), +0x1BC graphic object (vtable), +0x1D4 particle count,
// +0x1E4/+0x1F8 particle buffers (stride 0x160), +0x1FC/+0x200 live count/capacity, +0x214 K3D_PArticleModel*,
// +0x218 embedded K3D_PARticule_Elem, +0x248/+0x24C/+0x250 phase copy, +0x3F8 K3D_GraphicInstance*.
#include "LyN/lyn.h"

struct K3D_tt_Particule;
struct K3D_PArticleModel;
struct K3D_texture;
struct BV_BoundingVolume;
struct MTH_tt_TrMatrix;
struct MDF;
class K3D_VisualInstance;
class K3D_GraphicInstance;
class K3D_PARticule_Elem;

extern char lbl_804A807C[0x480];            // K3D heap
extern float lbl_8054DBB8;                  // frame step (dt)
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F078;                  // 1.0f
extern float lbl_8054F0DC;                  // 0.5f
extern float lbl_8054F1D8;                  // 3.0f (rsqrt Newton step)
extern MTH_tt_TrMatrix MTH_gt_TrMatrixIdentity;

typedef void (*PAR_NotifyFn)(long, long, void*);
extern PAR_NotifyFn lbl_8054DB30;           // optional notify callback (SetMaxPart)

// Generic virtual object (the 0x1BC graphic object, the model's 0x1B0 loader object). Slot k is at 8 + 4*k.
class PAR_VObj {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9(void* gi, long flag);
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17(unsigned long on);
};

class K3D_PArticleModel {
public:
    void SetNumPhase(unsigned long n, unsigned long fill);
};

class K3D_VisualInstance {
public:
    void ForceUseFirstRLI();
};

class K3D_GraphicInstance {
public:
    void SetMatrix(const MTH_tt_TrMatrix& m);
    void SetBV(BV_BoundingVolume* bv);
};

class K3D_PARticule_Elem {
public:
    void SetTexture(K3D_texture* t);
};

struct MDF {
    void FullUpdateGraphicInstances();
};

extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" unsigned long* fn_802CC540(long which);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" char* fn_8006D108(void* obj, long a, long b);
extern "C" void fn_801A28C0(void* self);
void LOA_AddRefToAddress(void* p, long n);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
extern "C" void fn_8022A8A8(void* p);
extern float lbl_8054F350;
extern "C" void fn_80267570(void* p);
extern char* lbl_8054E090;                  // scene root (scene at +0x10)
extern char* lbl_8054E178;                  // K3D root

// Graphic-instance object at 0x3F8 (vf1 = update with a BV, vf2 is reached through the sub-object at +4).
class PAR_GIObj {
public:
    virtual void vf0();
    virtual void vf1(void* bv);
};

// VIF visual (0x10 = second owned object, 0x14 = mesh object with a vtable).
struct VIF_tt_Visual_ {
    char p00[0x10];
    void* m10;
    void* m14;
};

struct VIF {
    void MeshList_Destroy(VIF_tt_Visual_* v);
    void MeshList_Reinit(VIF_tt_Visual_* v);
};

class K3D_VertexFormat;
class K3D_VertexFormatManager {
public:
    void ReleaseVertexFormat(K3D_VertexFormat* f);
    K3D_VertexFormat* GetVertexFormat(unsigned long key);
};

class K3D_Scene {
public:
    void RegisterInstanceVisibility(void* gi, const unsigned short* pc, unsigned short us);
};

class PAR_subsystem {
public:
    void ApplyAlways();
    void UpdateRenderState(unsigned long flag, unsigned char unused);
    void UpdateInternalMatrix();
    void* po_UpdateBVChange(BV_BoundingVolume* bv);
    void ComputeVertexFormat();
    void AllocParticles(K3D_PArticleModel* model);
    void LinkParticleModel(K3D_PArticleModel* model);
    void UnlinkParticleModel();
    void InitGeomVisualInstance();
    void CheckGeomVisualInstance();
    void SetMaxPart(unsigned long a, unsigned long b) const;
    void SetNumPhase(unsigned long n, unsigned long fill);
    void SetConstraintId(unsigned long id, unsigned long flag);
    void AddTransfert(K3D_tt_Particule* p, MTH_tt_Vector3* b);
    void RenderSet(unsigned long on);
    void UpdateSet(unsigned long on);
    void GenerateSet(unsigned long on);
    void SetVBRenderParticule();
    void SetVBRenderTrace();
};

// ---- 0x801A3B6C: AllocParticles(K3D_PArticleModel*)
// NONMATCHING: 81% register and stack-slot order of the heap pool lookup differs (logic and calls verified)
void PAR_subsystem::AllocParticles(K3D_PArticleModel* model) {
    char* s = (char*)this;
    unsigned long size = *(unsigned long*)((char*)model + 0x244) * 0x154;
    if (size == 0) {
        fn_800403C4(lbl_804A807C, *(void**)(s + 0x1E4));
        *(void**)(s + 0x1E4) = 0;
    } else if (*(unsigned long*)(s + 0x1D4) != 0) {
        *(void**)(s + 0x1E4) = fn_800404E8(lbl_804A807C, *(void**)(s + 0x1E4), size);
    } else {
        unsigned long* t = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long k = 0;
        if (t) {
            k = *(unsigned long*)((char*)t + (*(unsigned long*)(heap + 0x388) << 2));
        }
        void* pool = *(void**)(heap + k * 0x2C + 0x3C);
        *(void**)(s + 0x1E4) = fn_800400DC(lbl_804A807C, size, pool);
    }
    *(unsigned long*)(s + 0x1D4) = *(unsigned long*)(*(char**)(s + 0x214) + 0x244);
    *(void**)(s + 0x248) = *(void**)(s + 0x1E4);
}

// ---- 0x801A3C44: LinkParticleModel(K3D_PArticleModel*)
void PAR_subsystem::LinkParticleModel(K3D_PArticleModel* model) {
    char* s = (char*)this;
    char* m = (char*)model;
    if (model == 0) return;
    if (model != *(K3D_PArticleModel**)(s + 0x214)) {
        UnlinkParticleModel();
        PAR_VObj* o = *(PAR_VObj**)(m + 0x1B0);
        if (o) {
            o->vf9(*(void**)(s + 0x3F8), 1);
        }
        LOA_AddRefToAddress(model, 1);
        *(K3D_PArticleModel**)(s + 0x214) = model;
        InitGeomVisualInstance();
        ((MDF*)*(void**)(s + 0x1BC))->FullUpdateGraphicInstances();
    }
    char* mod = *(char**)(s + 0x214);
    *(unsigned long*)(s + 0x224) = *(unsigned long*)(mod + 0x0);
    *(unsigned long*)(s + 0x240) = *(unsigned long*)(mod + 0x18);
    *(unsigned long*)(s + 0x22C) = *(unsigned long*)(mod + 0x8);
    *(unsigned long*)(s + 0x230) = *(unsigned long*)(mod + 0xC);
    *(float*)(s + 0x234) = *(float*)(mod + 0x10);
    ((K3D_PARticule_Elem*)(s + 0x218))->SetTexture(*(K3D_texture**)(mod + 0x4));
    mod = *(char**)(s + 0x214);
    if (*(unsigned long*)(s + 0x24C) != *(unsigned long*)(mod + 0x248)) {
        *(void**)(s + 0x250) = fn_800404E8(lbl_804A807C, *(void**)(s + 0x250), *(unsigned long*)(mod + 0x248) << 3);
        *(unsigned long*)(s + 0x24C) = *(unsigned long*)(*(char**)(s + 0x214) + 0x248);
        memset_generic(*(void**)(s + 0x250), 0, *(unsigned long*)(*(char**)(s + 0x214) + 0x248) << 3);
    }
    fn_801A28C0(this);
}

// ---- 0x801A3D5C: UpdateInternalMatrix()
// NONMATCHING: 66% paired-single math written as plain float math (logic verified)
// Paired-single math in the original (ps_muls0/ps_madds1/ps_sum0 chain); written as plain float math: logic
// verified (row vector this+0x84..0x8C times the object matrix plus its translation, stored at this+0x114).
void PAR_subsystem::UpdateInternalMatrix() {
    char* s = (char*)this;
    if (*(unsigned long*)(s + 0x1B8) & 0x100) {
        if (s + 0x94 != s + 0x4) memcpy(s + 0x94, s + 0x4, 0x90);
        float* P = (float*)fn_8006D108(*(void**)(*(char**)(s + 0x1BC) + 0x18), 1, 1);
        float t0 = *(float*)(s + 0x84);
        float t1 = *(float*)(s + 0x88);
        float t2 = *(float*)(s + 0x8C);
        *(float*)(s + 0x114) = t0 * P[0] + t1 * P[4] + t2 * P[8] + P[32];
        *(float*)(s + 0x118) = t0 * P[1] + t1 * P[5] + t2 * P[9] + P[33];
        *(float*)(s + 0x11C) = t0 * P[2] + t1 * P[6] + t2 * P[10] + P[34];
    } else {
        MTH_TrMatrixMul((MTH_tt_TrMatrix*)(s + 0x94), (MTH_tt_TrMatrix*)(s + 0x4), (MTH_tt_TrMatrix*)fn_8006D108(*(void**)(*(char**)(s + 0x1BC) + 0x18), 1, 1));
    }
}

// ---- 0x801A3E4C: SetMaxPart(unsigned long, unsigned long) const
void PAR_subsystem::SetMaxPart(unsigned long a, unsigned long b) const {
    char* s = (char*)this;
    char* mod = *(char**)(s + 0x214);
    if (mod) {
        *(unsigned long*)(mod + 0x244) = (a < 0x2710) ? a : 0x2710;
        if (lbl_8054DB30) {
            lbl_8054DB30(3, 0, *(void**)(s + 0x214));
        }
        if (b) {
            ((PAR_VObj*)*(void**)(s + 0x1BC))->vf4();
        }
    }
}

// ---- 0x801A3ED4: SetNumPhase(unsigned long, unsigned long)
void PAR_subsystem::SetNumPhase(unsigned long n, unsigned long fill) {
    char* s = (char*)this;
    K3D_PArticleModel* mod = *(K3D_PArticleModel**)(s + 0x214);
    if (mod) {
        mod->SetNumPhase(n, fill);
        ((PAR_VObj*)*(void**)(s + 0x1BC))->vf4();
    }
}

// ---- 0x801A3F24: SetConstraintId(unsigned long, unsigned long)
// NONMATCHING: 98% final register choice in the clear branch differs (logic verified)
void PAR_subsystem::SetConstraintId(unsigned long id, unsigned long flag) {
    char* s = (char*)this;
    char* mod = *(char**)(s + 0x214);
    if (!mod) return;
    mod += id * 0x44;
    *(unsigned long*)(mod + 0x2B0) = flag;
    if (flag) {
        mod = *(char**)(s + 0x214);
        unsigned long bit = (unsigned long)1 << (id + 0x18);
        *(unsigned long*)(mod + 0x240) |= bit;
    } else {
        mod = *(char**)(s + 0x214);
        unsigned long bit = (unsigned long)1 << (id + 0x18);
        bit = ~bit;
        *(unsigned long*)(mod + 0x240) &= bit;
    }
}

// ---- 0x801A3F88: AddTransfert(K3D_tt_Particule*, MTH_tt_Vector3*)
// NONMATCHING: 88% record address recomputed per use; paired-single normalize schedule differs (logic verified)
void PAR_subsystem::AddTransfert(K3D_tt_Particule* p, MTH_tt_Vector3* b) {
    char* s = (char*)this;
    char* obj = *(char**)(s + 0x1BC);
    if (!(*(unsigned long*)(obj + 0x4) & 2)) return;
    if (*(unsigned long*)(s + 0x1FC) == *(unsigned long*)(s + 0x200)) {
        *(unsigned long*)(s + 0x200) += 0x32;
        *(void**)(s + 0x1F8) = fn_800404E8(lbl_804A807C, *(void**)(s + 0x1F8), *(unsigned long*)(s + 0x200) * 0x160);
    }
    memcpy(*(char**)(s + 0x1F8) + *(unsigned long*)(s + 0x1FC) * 0x160, p, 0x154);
    *(float*)((char*)p + 0x150) = *(float*)((char*)p + 0x150) + lbl_8054DBB8;
    if (b) {
        register MTH_tt_Vector3* _b = b;
        register char* _rec = *(char**)(s + 0x1F8) + *(unsigned long*)(s + 0x1FC) * 0x160;
        register float t;
        register float l2;
        register float c05;
        register float c3;
        register float r;
        register float zero = lbl_8054F060;
        asm {
            psq_l f1, 0(_b), 0, 0
            ps_mul f1, f1, f1
            lfs f2, 8(_b)
            ps_madd f2, f2, f2, f1
            ps_sum0 l2, f2, f1, f1
        }
        if (zero != l2) {
            c05 = 0.5f;
            c3 = lbl_8054F1D8;
            asm {
                frsqrte r, l2
                fmuls f2, r, r
                fmuls r, r, c05
                fnmsubs f2, f2, l2, c3
                fmuls r, f2, r
                psq_l t, 0(_b), 0, 0
                ps_muls0 t, t, r
                psq_st t, 0x154(_rec), 0, 0
                psq_l t, 8(_b), 1, 0
                ps_muls0 t, t, r
                psq_st t, 0x15C(_rec), 1, 0
            }
        } else {
            *(float*)(*(char**)(s + 0x1F8) + *(unsigned long*)(s + 0x1FC) * 0x160 + 0x15C) = zero;
            *(float*)(*(char**)(s + 0x1F8) + *(unsigned long*)(s + 0x1FC) * 0x160 + 0x158) = zero;
            *(float*)(*(char**)(s + 0x1F8) + *(unsigned long*)(s + 0x1FC) * 0x160 + 0x154) = zero;
        }
    } else {
        register char* _rec2 = *(char**)(s + 0x1F8) + *(unsigned long*)(s + 0x1FC) * 0x160;
        register float z;
        register float zz;
        z = lbl_8054F060;
        asm {
            ps_merge00 zz, z, z
            psq_st zz, 0x154(_rec2), 0, 0
        }
        *(float*)(*(char**)(s + 0x1F8) + *(unsigned long*)(s + 0x1FC) * 0x160 + 0x15C) = lbl_8054F078;
    }
    *(unsigned long*)(*(char**)(s + 0x1F8) + *(unsigned long*)(s + 0x1FC) * 0x160 + 0x12C) = 0;
    *(unsigned long*)(s + 0x1FC) += 1;
}

// ---- 0x801A40F8: InitGeomVisualInstance()
void PAR_subsystem::InitGeomVisualInstance() {
    char* s = (char*)this;
    if (*(void**)(s + 0x3F8) && *(void**)(s + 0x214)) {
        ((K3D_VisualInstance*)*(void**)(s + 0x3F8))->ForceUseFirstRLI();
        ((K3D_GraphicInstance*)*(void**)(s + 0x3F8))->SetMatrix(MTH_gt_TrMatrixIdentity);
        ((K3D_GraphicInstance*)*(void**)(s + 0x3F8))->SetBV(*(BV_BoundingVolume**)(*(char**)(s + 0x1BC) + 0x8C));
        *(unsigned long*)(*(char**)(s + 0x3F8) + 0xC0) = *(unsigned long*)*(char**)(s + 0x214);
        *(unsigned char*)(*(char**)(s + 0x3F8) + 0xCD) = *(unsigned char*)(*(char**)(s + 0x1BC) + 0x155);
        *(unsigned char*)(*(char**)(s + 0x3F8) + 0xD2) = *(unsigned char*)(*(char**)(s + 0x1BC) + 0x15A);
        *(unsigned long*)(*(char**)(s + 0x3F8) + 0x14) = *(unsigned long*)(*(char**)(s + 0x214) + 0x18);
        *(unsigned long*)(*(char**)(s + 0x3F8) + 0xC0) = *(unsigned long*)*(char**)(s + 0x214);
    }
}

// ---- 0x801A41B0: RenderSet(unsigned long)
void PAR_subsystem::RenderSet(unsigned long on) {
    char* s = (char*)this;
    if (on) {
        if (*(unsigned long*)(s + 0x1B8) & 1) return;
        *(unsigned long*)(s + 0x1B8) |= 1;
    } else {
        if (!(*(unsigned long*)(s + 0x1B8) & 1)) return;
        *(unsigned long*)(s + 0x1B8) &= ~(unsigned long)1;
    }
    ((PAR_VObj*)*(void**)(s + 0x1BC))->vf17(2);
}

// ---- 0x801A4208: UpdateSet(unsigned long)
void PAR_subsystem::UpdateSet(unsigned long on) {
    char* s = (char*)this;
    if (on) {
        if (*(unsigned long*)(s + 0x1B8) & 2) return;
        *(unsigned long*)(s + 0x1B8) |= 2;
    } else {
        if (!(*(unsigned long*)(s + 0x1B8) & 2)) return;
        *(unsigned long*)(s + 0x1B8) &= ~(unsigned long)2;
    }
}

// ---- 0x801A4248: GenerateSet(unsigned long)
void PAR_subsystem::GenerateSet(unsigned long on) {
    char* s = (char*)this;
    if (on) {
        if (!(*(unsigned long*)(s + 0x1B8) & 4)) {
            CheckGeomVisualInstance();
            *(unsigned long*)(s + 0x1B8) |= 4;
        }
    } else {
        if (*(unsigned long*)(s + 0x1B8) & 4) {
            *(unsigned long*)(s + 0x1B8) &= ~(unsigned long)4;
        }
    }
}


// ---- 0x801A42B4: SetVBRenderParticule()
void PAR_subsystem::SetVBRenderParticule() {
    char* s = (char*)this;
    char* mod = *(char**)(s + 0x214);
    if (mod) {
        if (*(unsigned long*)(mod + 0x248) == 1) {
            *(unsigned short*)(*(char**)(s + 0x250) + 2) = (unsigned short)*(unsigned long*)(s + 0x1DC);
        }
        char* obj = *(char**)(s + 0x1BC);
        *(float*)(s + 0x284) = *(float*)(obj + 0x54);
        *(unsigned long*)(s + 0x288) = *(unsigned long*)(obj + 0x58);
        *(unsigned long*)(s + 0x27C) = *(unsigned long*)(s + 0x1D8);
        *(unsigned long*)(s + 0x278) = *(unsigned long*)(s + 0x1DC);
        *(unsigned short*)(s + 0x23E) = *(unsigned short*)(s + 0x1E2);
        *(char**)(s + 0x280) = fn_8006D108(*(void**)(obj + 0x18), 1, 1);
    }
}

// ---- 0x801A4344: SetVBRenderTrace()
void PAR_subsystem::SetVBRenderTrace() {
    char* s = (char*)this;
    char* mod = *(char**)(s + 0x214);
    if (mod && *(void**)(mod + 0x24C) != 0) {
        if (*(unsigned long*)(mod + 0x248) == 1) {
            *(unsigned short*)(*(char**)(s + 0x250) + 2) = (unsigned short)*(unsigned long*)(s + 0x1DC);
        }
        char* obj = *(char**)(s + 0x1BC);
        *(float*)(s + 0x284) = *(float*)(obj + 0x54);
        *(unsigned long*)(s + 0x27C) = *(unsigned long*)(s + 0x1D8);
        *(unsigned long*)(s + 0x278) = *(unsigned long*)(s + 0x1DC);
        *(unsigned short*)(s + 0x23E) = *(unsigned short*)(s + 0x1E2);
        *(char**)(s + 0x280) = fn_8006D108(*(void**)(obj + 0x18), 1, 1);
    }
}

// 0x801A43D8 RenderMeta (888 bytes, metaball render path with CMetaballs): not attempted in this pass.

// ---- 0x801A4750: SetOrientSpeed(unsigned long, MTH_tt_Vector3*, MTH_tt_Matrix44*)
// NONMATCHING: 87% stack slots for the basis vectors differ (logic and column mapping verified)
// Builds an orthonormal basis from v: a = normalize(v), b = normalize(a x up), c = normalize(a x b), up = (0,1,0).
// Mode 11: columns (b, a, c); 12: (a, c, b); 13: (b, c, a). Other modes write nothing.
void SetOrientSpeed(unsigned long mode, MTH_tt_Vector3* v, MTH_tt_Matrix44* m) {
    MTH_tt_Vector3 up;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    MTH_M_VecCopy(&a, v);
    MTH_Vec3NormalizeEqual(&a);
    MTH_Vec3CrossProduct(&b, &a, &up);
    MTH_Vec3NormalizeEqual(&b);
    MTH_Vec3CrossProduct(&up, &a, &b);
    MTH_Vec3NormalizeEqual(&up);
    float* f = (float*)m;
    switch (mode) {
    case 11:
        f[0] = b.x; f[4] = b.y; f[8] = b.z;
        f[1] = a.x; f[5] = a.y; f[9] = a.z;
        f[2] = up.x; f[6] = up.y; f[10] = up.z;
        return;
    case 12:
        f[0] = a.x; f[4] = a.y; f[8] = a.z;
        f[1] = up.x; f[5] = up.y; f[9] = up.z;
        f[2] = b.x; f[6] = b.y; f[10] = b.z;
        return;
    case 13:
        f[0] = b.x; f[4] = b.y; f[8] = b.z;
        f[1] = up.x; f[5] = up.y; f[9] = up.z;
        f[2] = a.x; f[6] = a.y; f[10] = a.z;
        return;
    }
}

// ---- 0x801A48E4: SetRotateAngle(unsigned long, float, float, float, float, float, float, MTH_tt_Matrix44*)
// NONMATCHING: 92% FP register spills and the store order of the 3x3 part differ (logic verified)
// Three rotation angles A, B, C (f1..f3, scaled by 2*pi and reduced by OptCosSin_0_2pi) with a mode bit each
// (0x200, 0x400, 0x800; unset = identity cos 1 / sin 0); D, E, F (f4..f6) are the scale factors of the 3x3 part.
extern "C" float fn_800ECD38(float x, float two_pi);
void OptCosSin_0_2pi(float angle, float* c, float* s);
void SetRotateAngle(unsigned long mode, float fa, float fb, float fc, float fd, float fe, float ff, MTH_tt_Matrix44* m) {
    float o1, o2;
    float cA, sA, cB, sB, cC, sC;
    float ang = fn_800ECD38(fa, lbl_8054F350);
    OptCosSin_0_2pi(ang, &o1, &o2);
    cA = (mode & 0x200) ? o1 : lbl_8054F078;
    sA = (mode & 0x200) ? o2 : lbl_8054F060;
    ang = fn_800ECD38(fb, lbl_8054F350);
    OptCosSin_0_2pi(ang, &o1, &o2);
    cB = (mode & 0x400) ? o1 : lbl_8054F078;
    sB = (mode & 0x400) ? o2 : lbl_8054F060;
    ang = fn_800ECD38(fc, lbl_8054F350);
    OptCosSin_0_2pi(ang, &o1, &o2);
    cC = (mode & 0x800) ? o1 : lbl_8054F078;
    sC = (mode & 0x800) ? o2 : lbl_8054F060;
    float t3 = -sA * sB;
    float t3b = -cA * sB;
    float* f = (float*)m;
    f[4] = fd * (cB * sC);
    f[0] = fd * (cB * cC);
    f[1] = fe * (cC * t3 - cA * sC);
    f[5] = fe * (sC * t3 + cA * cC);
    f[9] = fe * (sA * cB);
    f[10] = ff * (cA * cB);
    f[8] = sB * fd;
    f[2] = ff * (cC * t3b + sA * sC);
    f[6] = ff * (sC * t3b - sA * cC);
}

// 0x801A4B1C fn_801A4B1C (1244 bytes, per-subsystem matrix and orientation update): not attempted in this pass.

// ---- 0x801A4FF8: ApplyAlways()
// NONMATCHING: 99.7% last-instruction scheduling only (logic verified)
void PAR_subsystem::ApplyAlways() {
    char* s = (char*)this;
    char* mod = *(char**)(s + 0x214);
    if (mod) {
        *(unsigned long*)(s + 0x240) = *(unsigned long*)(mod + 0x18);
        char* gi = *(char**)(s + 0x3F8);
        if (gi) {
            *(unsigned long*)(gi + 0x14) = *(unsigned long*)(mod + 0x18);
            MTH_tt_Vector3 pos;
            MTH_tt_Vector3 a;
            MTH_tt_Vector3 b;
            MTH_Vec3Add(&a, (MTH_tt_Vector3*)(s + 0x114), (MTH_tt_Vector3*)(*(char**)(s + 0x1BC) + 0x38));
            MTH_Vec3Add(&b, (MTH_tt_Vector3*)(s + 0x114), (MTH_tt_Vector3*)(*(char**)(s + 0x1BC) + 0x44));
            void* sub = *(void**)(*(char**)(s + 0x3F8) + 0x4);
            (*(void (**)(void*, MTH_tt_Vector3*))((char*)*(void**)((char*)sub + 0x4) + 0x10))(sub, &pos);
            ((PAR_GIObj*)*(void**)(s + 0x3F8))->vf1(0);
        }
    }
}

// ---- 0x801A50A4: UpdateRenderState(unsigned long, unsigned char)
// NONMATCHING: 94% register order around the visibility call differs (logic verified)
void PAR_subsystem::UpdateRenderState(unsigned long flag, unsigned char unused) {
    char* s = (char*)this;
    if (flag && (*(unsigned long*)(s + 0x1B8) & 1)) {
        *(unsigned long*)(s + 0x264) = 1;
        char* gi = *(char**)(s + 0x3F8);
        if (!gi) return;
        if (!*(unsigned long*)(gi + 0xB8)) return;
        char* obj = *(char**)(s + 0x1BC);
        K3D_Scene* sc = *(K3D_Scene**)(lbl_8054E090 + 0x10);
        sc->RegisterInstanceVisibility(gi, (const unsigned short*)(*(char**)(obj + 0x18) + 0x64), (unsigned short)*(unsigned char*)(obj + 0x74));
    } else {
        *(unsigned long*)(s + 0x264) = 0;
        char* gi = *(char**)(s + 0x3F8);
        if (!gi) return;
        if (!*(unsigned long*)(gi + 0xB8)) return;
        K3D_Scene* sc = *(K3D_Scene**)(lbl_8054E090 + 0x10);
        sc->RegisterInstanceVisibility(gi, 0, 0);
    }
}

// NONMATCHING: 99.8% scheduling only (logic verified)
// ---- 0x801A5134: UpdateDisplayMatrix (unnamed in the symbol table)
extern "C" void fn_801A5134(void* self) {
    PAR_subsystem* ps = (PAR_subsystem*)self;
    char* s = (char*)self;
    ps->UpdateInternalMatrix();
    if (*(unsigned long*)(s + 0x1B8) & 0x200) {
        if (s + 0x320 != s + 0x94) memcpy(s + 0x320, s + 0x94, 0x90);
        float inv[0x90 / 4];
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, (MTH_tt_TrMatrix*)(s + 0x94));
        if (s + 0x290 != (char*)inv) memcpy(s + 0x290, inv, 0x90);
        if (*(void**)(s + 0x3F8)) {
            ((K3D_GraphicInstance*)*(void**)(s + 0x3F8))->SetMatrix(*(MTH_tt_TrMatrix*)(s + 0x94));
        }
    } else {
        if (s + 0x320 != (char*)&MTH_gt_TrMatrixIdentity) memcpy(s + 0x320, &MTH_gt_TrMatrixIdentity, 0x90);
        if (s + 0x290 != (char*)&MTH_gt_TrMatrixIdentity) memcpy(s + 0x290, &MTH_gt_TrMatrixIdentity, 0x90);
        if (*(void**)(s + 0x3F8)) {
            ((K3D_GraphicInstance*)*(void**)(s + 0x3F8))->SetMatrix(MTH_gt_TrMatrixIdentity);
        }
    }
}

// ---- 0x801A5214: po_UpdateBVChange(BV_BoundingVolume*)
void* PAR_subsystem::po_UpdateBVChange(BV_BoundingVolume* bv) {
    char* s = (char*)this;
    char* gi = *(char**)(s + 0x3F8);
    if (gi) {
        ((PAR_GIObj*)gi)->vf1(bv);
        return *(void**)(*(char**)(s + 0x3F8) + 0x4);
    }
    return 0;
}

// ---- 0x801A526C: ComputeVertexFormat()
// NONMATCHING: 98.5% register order of the format lookup differs (logic verified)
void PAR_subsystem::ComputeVertexFormat() {
    char* s = (char*)this;
    if (*(void**)(s + 0x214) && *(void**)(s + 0x3F8)) {
        K3D_VertexFormatManager* mgr = *(K3D_VertexFormatManager**)(lbl_8054E178 + 0x19E58);
        mgr->ReleaseVertexFormat((K3D_VertexFormat*)*(void**)(*(char**)(s + 0x3F8) + 0x148));
        *(void**)(*(char**)(s + 0x3F8) + 0x148) = 0;
        if (*(void**)(*(char**)(s + 0x3F8) + 0xB8)) {
            unsigned long key = (*(unsigned long (**)(void*))(*(char**)(*(char**)(s + 0x3F8) + 0xB8)))(0);
            mgr = *(K3D_VertexFormatManager**)(lbl_8054E178 + 0x19E58);
            *(K3D_VertexFormat**)(*(char**)(s + 0x3F8) + 0x148) = mgr->GetVertexFormat(key);
        }
    }
}

// ---- 0x801A5308: VIF::MeshList_Destroy(VIF_tt_Visual_*)
// NONMATCHING: 97% stack slot and branch layout differ (logic verified)
void VIF::MeshList_Destroy(VIF_tt_Visual_* v) {
    if (v->m14) {
        if (*(void**)((char*)v->m14 + 0xC0)) fn_8022A8A8(*(void**)((char*)v->m14 + 0xC0));
        if (v->m14) ((PAR_VObj*)v->m14)->vf0();
        v->m14 = 0;
    }
    if (v->m10) {
        ((PAR_VObj*)v->m10)->vf7();
        v->m10 = 0;
    }
}

// ---- 0x801A5398: VIF::MeshList_Reinit(VIF_tt_Visual_*)
void VIF::MeshList_Reinit(VIF_tt_Visual_* v) {
    if (v->m14) fn_80267570(v->m14);
}
