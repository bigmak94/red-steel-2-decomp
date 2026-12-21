// K3D_VisualInstance render-mask / RLI / light functions (main.dol 0x80266CB8-0x80267E8C, packet D0233).
#include "LyN/lyn.h"

struct K3D_VisualInstance;
struct K3D_geo_;
struct K3D_VertexBuffer;
struct RLI_set_;
struct BV_BoundingVolume;
struct BV_Sphere;
struct K3D_GraphicInstance;
struct K3D_LightInstance;
struct WII_tt_LightAttn_ { char p[0x18]; };   // size inferred from the stack frame (0x14-0x1C all match)
struct K3D_Scene;
struct MTH_tt_TrMatrix;
struct MTH_tt_Matrix44;
struct K3D_VertexFormat;
struct K3D_VertexFormatManager;
struct K3D_geometric_tt_SortingPlane_;

// Dummy vtables: a virtual slot N sits at offset 8 + 4*N (the first two header words are not virtuals).
struct K3D_material_ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Attach(K3D_VisualInstance* vi);                                 // slot 4 (+0x18)
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual unsigned char GetKind();                                             // slot 8 (+0x28)
    virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16();
    virtual unsigned long ComputeMask(K3D_VisualInstance* vi, K3D_geo_* geo);   // slot 17 (+0x4C)
    char pm4[0x10];
    BV_BoundingVolume* bvOut;                                                    // +0x14
};

struct K3D_visual_ {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual RLI_set_* GetRLISet(K3D_VisualInstance* vi);                          // slot 3 (+0x14)
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void Clean();                                                         // slot 13 (+0x3C)
};

struct BV_Head { unsigned long h0; };
struct BV_BoundingVolume : BV_Head {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void TransformPos(void* pos, void* matrix);                           // slot 4 (+0x18)
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15();
    virtual void GetSphere(void* matrix, void* out);                              // slot 16 (+0x48)
    char p4[4];
    unsigned long refs;                                                           // +0x0C
    void Release();
};

struct K3D_geo_ { char p0[8]; unsigned long id; };   // id at +0x08, compared with K3D_VisualInstance::geoId

// RLI set (returned by K3D_visual::GetRLISet): count at +0x44, entries (0x14 each) at +0x48.
struct RLI_key_ { long key; char p4[0x10]; };
struct RLI_set_ { char p0[0x44]; unsigned long count; RLI_key_* entries; };

struct BV_Sphere {
    char p0[0x10];
    MTH_tt_Vector3 center;                                      // +0x10
    float radius;                                               // +0x1C
    BV_Sphere();
    ~BV_Sphere();
};

struct K3D_Scene { void UpdateInstanceSorting(K3D_GraphicInstance* inst); };
struct K3D_GraphicInstance { void Duplicate(const K3D_GraphicInstance& src); };
struct K3D_VertexFormatManager { void SetVertexFormat(K3D_VertexFormat** dst, K3D_VertexFormat* fmt); };
struct K3D_Engine_ { char p0[0x10]; K3D_Scene* scene; };      // +0x10 scene
extern K3D_Engine_* lbl_8054E090;

float MTH_f32_TrMatrixGetMaxScaleDiag(const MTH_tt_TrMatrix* m);

struct K3D_VertexBuffer_Holder { char p0[0x10]; K3D_VertexBuffer* vb; };   // +0x10 vertex buffer

struct K3D_VertexBufferManager_WII { void DestroyStatic(K3D_VertexBuffer* vb); };

struct K3D_S {                                                  // render root (lbl_8054E178)
    char p000[0xFC];
    unsigned long f0FC;                                         // +0xFC
    unsigned long f100;                                         // +0x100
    char p104[0x218 - 0x104];
    float f218;                                                 // +0x218
    char p21c[0x228 - 0x21C];
    float f228;                                                 // +0x228
    char p22c[0x238 - 0x22C];
    float f238;                                                 // +0x238
    char p23c[0x248 - 0x23C];
    float f248;                                                 // +0x248
    char p24c[0x8E0 - 0x24C];
    K3D_VertexBufferManager_WII* vbm;                           // +0x8E0
    char p8e4[0xD30 - 0x8E4];
    float fD30;                                                 // +0xD30
    char pd34[0x19E58 - 0xD34];
    K3D_VertexFormatManager* vfm;                               // +0x19E58
    char pe5c[0x19E68 - 0x19E5C];
    unsigned long n19E68;                                       // +0x19E68
    char pe6c[0x1AAB8 - 0x19E6C];
    unsigned long nAAB8;                                        // +0x1AAB8
    char paabc[0x1B2C0 - 0x1AABC];
    unsigned long nB2C0;                                        // +0x1B2C0
    unsigned long nB2C4;                                        // +0x1B2C4
    void LIG_SetNoLight();
    void LIG_SetSpotWiiHW(K3D_LightInstance* light);
};
extern K3D_S* lbl_8054E178;

// RLI table entry (8 bytes): object pointer and a key.
struct RLI_entry { void* obj; unsigned long key; };
struct RLI_obj { char p0[0x10]; unsigned long u10; };

struct K3D_VisualInstance {
    virtual void vf0(long flag);                                                 // slot 0
    virtual void vf1();                                                          // slot 1
    virtual void vf2();                                                          // slot 2 (+0x10)
    BV_BoundingVolume* bv;                  // +0x04
    unsigned long flags;                    // +0x08
    unsigned long frame;                    // +0x0C
    unsigned long renderMask;               // +0x10
    char p14[0x0C];
    float cullDist;                         // +0x20
    float f24;                              // +0x24
    char tr28[0xA8 - 0x28];                 // +0x28 world TrMatrix
    MTH_tt_Vector3 vA8;                     // +0xA8
    unsigned long fB4;                      // +0xB4
    K3D_material_* mat;                     // +0xB8
    K3D_visual_* visual;                    // +0xBC
    K3D_geo_* geo;                          // +0xC0
    unsigned long c4flags;                  // +0xC4
    unsigned long geoId;                    // +0xC8
    unsigned char a_cc;                     // +0xCC
    unsigned char a_cd;                     // +0xCD
    unsigned char a_ce;                     // +0xCE
    unsigned char a_cf;                     // +0xCF
    char pd0[0xD2 - 0xD0];
    unsigned char a_d2;                     // +0xD2
    unsigned char d3;                       // +0xD3
    unsigned short us_d4;                   // +0xD4
    unsigned short s0d6;                    // +0xD6
    float fD8;                              // +0xD8
    float factor;                           // +0xDC
    unsigned long e0;                       // +0xE0
    char pe4[0xE8 - 0xE4];
    float fE8;                              // +0xE8
    float fEC;                              // +0xEC
    char pf0[0xF4 - 0xF0];
    unsigned long f4;                       // +0xF4
    K3D_geometric_tt_SortingPlane_* sortPlane;   // +0xF8
    long rliSel[2];                         // +0xFC, +0x100
    long rliIdx[2];                         // +0x104, +0x108
    float rliFrac[2];                       // +0x10C, +0x110
    unsigned long flag114;                  // +0x114
    float rli_118;                          // +0x118
    char p11c[0x12C - 0x11C];
    unsigned long flag12c;                  // +0x12C
    char p130[0x148 - 0x130];
    K3D_VertexFormat* vf148;                // +0x148
    unsigned long z14c[7];                  // +0x14C..+0x164
    char p168[4];
    K3D_VertexBuffer_Holder* holder;        // +0x16C
    unsigned long f170;                     // +0x170
    char p174[4];
    RLI_entry* rli;                         // +0x178
    unsigned long rliCount;                 // +0x17C

    void Preprocess(unsigned long frame);
    void MatrixPreprocess();
    void UpdateInternalDrawMask();
    void UpdateRLI();
    void UpdateBVChange(BV_BoundingVolume* bv);
    void Duplicate(const K3D_VisualInstance& src);
    void GetSortInfo(MTH_tt_Vector3& pos, float& outDist, K3D_geometric_tt_SortingPlane_*& outPlane) const;
    void CreateSortingPlane(K3D_geometric_tt_SortingPlane_* plane);
    void ComputeCullDistanceFromFactor();
    void CalculateSubsurfaceTexgenMatrix(float scale, float falloff, unsigned long useCenter, const MTH_tt_Vector3* dir,
                                         unsigned char* outAlpha) const;
    void CleanIfOld(unsigned long frame);
    void DestroyAllDynamicVB();
    void InvalidateAllColorVertexBuffer();
    void ForceUseFirstRLI();
    void ForceUseNoRLI();
    void SetOneRLI(long index);
};

extern "C" void fn_8022F37C(void* obj);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void GXLoadLightObjImm(void* obj, unsigned long mask);
extern "C" void fn_8026954C(void* k3d);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, void* m, MTH_tt_Vector3* v);
extern "C" void fn_800BAF3C(void* p);
extern "C" void fn_80033584(void* out, void* in);
extern "C" void fn_80038654(void* out, void* a, void* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44MakeRotUsingX(MTH_tt_Matrix44* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44MakeRotUsingZ(MTH_tt_Matrix44* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* tr, const MTH_tt_Matrix44* m);
extern "C" void fn_802864F8(void* dst, void* src);
extern char lbl_804A807C[0x480];
extern unsigned long lbl_8054E10C;
extern char lbl_8054E0F8;
extern char lbl_8054E100;
extern float lbl_8054E0E8;
extern float lbl_8054F574;
extern char* lbl_8054E194;

// 0x80266CB8 (unnamed; R4: ComputeRenderMask)
extern "C" void fn_80266CB8(K3D_VisualInstance* self) {
    K3D_material_* mat = self->mat;
    self->renderMask = 0x2002;
    if (mat != 0) {
        unsigned long m = mat->ComputeMask(self, self->geo);
        self->renderMask = m;
        if (self->rliCount != 0) {
            self->renderMask = m | 0x80000000;
        }
        if (self->flag12c != 0) {
            self->renderMask |= 0x10000000;
        }
    }
}

// Copies a 64-byte matrix with 8 paired-single loads/stores (what the compiler emits for the struct copy).
#define MTH_M_Mat44Copy(d, s) { register char* _d = (char*)(d); register char* _s = (char*)(s); \
    register float a0, a1, a2, a3, a4, a5, a6, a7; \
    asm { psq_l a7, 0(_s), 0, 0; psq_l a6, 8(_s), 0, 0; psq_l a5, 0x10(_s), 0, 0; psq_l a4, 0x18(_s), 0, 0; \
          psq_l a3, 0x20(_s), 0, 0; psq_l a2, 0x28(_s), 0, 0; psq_l a1, 0x30(_s), 0, 0; psq_l a0, 0x38(_s), 0, 0; \
          psq_st a0, 0x38(_d), 0, 0; psq_st a7, 0(_d), 0, 0; psq_st a6, 8(_d), 0, 0; psq_st a5, 0x10(_d), 0, 0; \
          psq_st a4, 0x18(_d), 0, 0; psq_st a3, 0x20(_d), 0, 0; psq_st a2, 0x28(_d), 0, 0; psq_st a1, 0x30(_d), 0, 0 } }
#define MTH_R0(M_) ((MTH_tt_Vector3*)(M_).m[0])
#define MTH_R1(M_) ((MTH_tt_Vector3*)(M_).m[1])
#define MTH_R2(M_) ((MTH_tt_Vector3*)(M_).m[2])

// 0x80266D40
void K3D_VisualInstance::MatrixPreprocess() {
    MTH_tt_Vector3 v14;
    MTH_tt_Vector3 v8;
    MTH_tt_Matrix44 m20;
    if (flags & 0x10) {
        char* cam = lbl_8054E194;
        fn_80010CE0(&v14, cam + 0xBC, &vA8);
        MTH_M_VecCopy(&v8, (MTH_tt_Vector3*)(cam + 0x9C));
        if (flags & 0x200) {
            fn_800BAF3C(&v14);
        }
        if (flags & 0x20) {
            register char* s = (char*)this + 0x68;
            register MTH_tt_Vector3* d = (MTH_tt_Vector3*)&m20;
            asm {
                psq_l f7, 0x0(s), 0, 0
                psq_l f6, 0x8(s), 0, 0
                psq_l f5, 0x10(s), 0, 0
                psq_l f4, 0x18(s), 0, 0
                psq_l f3, 0x20(s), 0, 0
                psq_l f2, 0x28(s), 0, 0
                psq_l f1, 0x30(s), 0, 0
                psq_l f0, 0x38(s), 0, 0
                psq_st f0, 0x38(d), 0, 0
                psq_st f7, 0x0(d), 0, 0
                psq_st f6, 0x8(d), 0, 0
                psq_st f5, 0x10(d), 0, 0
                psq_st f4, 0x18(d), 0, 0
                psq_st f3, 0x20(d), 0, 0
                psq_st f2, 0x28(d), 0, 0
                psq_st f1, 0x30(d), 0, 0
            }
            if (flags & 0x80) {
                if (flags & 0x400) {
                    MTH_Vec3CrossProduct(MTH_R2(m20), d, &v14);
                    fn_80033584(MTH_R2(m20), MTH_R2(m20));
                } else {
                    MTH_Vec3CrossProduct(d, &v14, MTH_R2(m20));
                    fn_80033584(d, d);
                }
                MTH_Vec3CrossProduct(MTH_R1(m20), MTH_R2(m20), MTH_R0(m20));
            } else if (flags & 0x100) {
                if (flags & 0x400) {
                    MTH_Vec3CrossProduct(MTH_R1(m20), &v14, d);
                    fn_80033584(MTH_R1(m20), MTH_R1(m20));
                } else {
                    MTH_Vec3CrossProduct(d, MTH_R1(m20), &v14);
                    fn_80033584(d, d);
                }
                MTH_Vec3CrossProduct(MTH_R2(m20), MTH_R0(m20), MTH_R1(m20));
            } else {
                if (flags & 0x400) {
                    MTH_Vec3CrossProduct(MTH_R2(m20), &v14, MTH_R1(m20));
                    fn_80033584(MTH_R2(m20), MTH_R2(m20));
                } else {
                    MTH_Vec3CrossProduct(MTH_R1(m20), MTH_R2(m20), &v14);
                    fn_80033584(MTH_R1(m20), MTH_R1(m20));
                }
                MTH_Vec3CrossProduct(MTH_R0(m20), MTH_R1(m20), MTH_R2(m20));
            }
        } else {
            fn_800BAF3C(&v8);
            if (flags & 0x80) {
                fn_80038654(&m20, &v14, &v8);
            } else if (flags & 0x100) {
                MTH_Matrix44MakeRotUsingZ(&m20, &v14, &v8);
            } else {
                MTH_Matrix44MakeRotUsingX(&m20, &v14, &v8);
            }
        }
        MTH_TrMatrixSetRotation((MTH_tt_TrMatrix*)((char*)this + 0x28), &m20);
    }
    if (flags & 0x1000) {
        flags = flags & 0xFFFFEFFF;
        if (flags & 1) {
            fB4 = fB4 | 1;
            fn_800BAF3C((char*)this + 0x28);
        }
        if (flags & 2) {
            fB4 = fB4 | 1;
            fn_800BAF3C((char*)this + 0x38);
        }
        if (flags & 4) {
            fB4 = fB4 | 1;
            fn_800BAF3C((char*)this + 0x48);
        }
    }
}

// 0x80267028
void K3D_VisualInstance::Preprocess(unsigned long frame_) {
    frame = frame_;
    if (lbl_8054E178->nAAB8 <= 1) {
        f24 = lbl_8054E0E8;
    }
    s0d6 = -1;
    UpdateInternalDrawMask();
    if (flags & 0x17) {
        MatrixPreprocess();
    }
    if (mat != 0 && mat->GetKind() == 2) {
        mat->Attach(this);
    } else {
        visual = (K3D_visual_*)mat;
    }
    if (visual != 0) {
        UpdateRLI();
    }
    vf2();
    if (renderMask & 0x40000) {
        lbl_8054E178->f0FC = 1;
    }
    if (renderMask & 0x400) {
        lbl_8054E178->f100 = 1;
    }
}

// 0x80267148
void K3D_VisualInstance::CleanIfOld(unsigned long frame) {
    K3D_visual_* v = visual;
    if (v != 0) {
        v->Clean();
    }
    DestroyAllDynamicVB();
}

// 0x80267198 (unnamed; R4: UpdateRenderMask)
extern "C" void fn_80267198(K3D_VisualInstance* self) {
    K3D_material_* mat = self->mat;
    if (mat != 0) {
        K3D_geo_* g = self->geo;
        if (g != 0) {
            if (self->geoId != g->id) {
                self->renderMask = mat->ComputeMask(self, g);
                self->geoId = self->geo->id;
            }
        } else {
            self->renderMask = 0x2002;
        }
    } else {
        self->renderMask = 0;
    }
    if (self->rliCount != 0) {
        self->renderMask |= 0x80000000;
    }
    if (self->flag12c != 0) {
        self->renderMask |= 0x10000000;
    }
}

// 0x80267258
void K3D_VisualInstance::UpdateRLI() {
    RLI_set_* set = visual->GetRLISet(this);
    if (set == 0) {
        return;
    }
    if ((c4flags & 0x40) == 0) {
        rliIdx[0] = -1;
        rliIdx[1] = -1;
        return;
    }
    flag114 = 1;
    long i;
    long n = 0;
    for (i = 0; i < 2; i++) {
        long v = rliSel[i];
        if (v != 0) {
            if (v != -1) {
                if (v == -2) {
                    if ((((d3 & 1) != 0 && i == 0) || ((d3 & 0x10) != 0 && i == 1)) && rliFrac[i] != 0.0f) {
                        flag114 = (n == i);
                        rliIdx[n++] = -2;
                    }
                } else {
                    long k;
                    long found = 0;
                    for (k = 0; k < (long)set->count; k++) {
                        if (set->entries[k].key == rliSel[i]) {
                            found = 1;
                            if ((((d3 & 1) != 0 && i == 0) || ((d3 & 0x10) != 0 && i == 1)) && rliFrac[i] != 0.0f) {
                                flag114 = (n == i);
                                rliIdx[n++] = k;
                            }
                            break;
                        }
                    }
                    if (found == 0) {
                        rliSel[i] = -1;
                    }
                }
            }
        } else {
            rliSel[i] = -1;
        }
    }
    while (n < 2) {
        rliIdx[n++] = -1;
    }
}

// 0x80267458
void K3D_VisualInstance::SetOneRLI(long index) {
    rliFrac[0] = 1.0f;
    rliFrac[1] = 0.0f;
    rli_118 = 0.0f;
    rliSel[0] = index;
    rliSel[1] = -1;
}

// 0x8026747C
void K3D_VisualInstance::ForceUseFirstRLI() {
    rliFrac[0] = 1.0f;
    rliFrac[1] = 0.0f;
    rli_118 = 0.0f;
    rliSel[0] = 0;
    rliSel[1] = -1;
    rliIdx[0] = 0;
    rliIdx[1] = -1;
}

// 0x802674AC
void K3D_VisualInstance::ForceUseNoRLI() {
    rliFrac[0] = 1.0f;
    rliFrac[1] = 0.0f;
    rli_118 = 0.0f;
    rliSel[0] = -1;
    rliSel[1] = -1;
    rliIdx[0] = -1;
    rliIdx[1] = -1;
}

// 0x802674D8
void K3D_VisualInstance::InvalidateAllColorVertexBuffer() {
    if (holder != 0) {
        K3D_VertexBuffer* vb = holder->vb;
        if (vb != 0) {
            lbl_8054E178->vbm->DestroyStatic(vb);
            holder->vb = 0;
        }
    }
}

// The obj read goes through the raw byte offset (lwzx base,off) while the key uses the entry address.
// 0x80267530 (unnamed; R4: po_FindSubMatAnim(unsigned long) const)
extern "C" void* fn_80267530(K3D_VisualInstance* self, unsigned long key) {
    for (unsigned long i = 0; i < self->rliCount; i++) {
        if (key == self->rli[i].key) {
            return *(void**)((char*)self->rli + i * 8);
        }
    }
    return 0;
}

// 0x80267570 (unnamed)
extern "C" void fn_80267570(K3D_VisualInstance* self) {
    for (unsigned long i = 0; i < self->rliCount; i++) {
        ((RLI_obj*)self->rli[i].obj)->u10 = 0;
        fn_8022F37C(self->rli[i].obj);
        self->rli[i].obj = 0;
    }
    fn_800403C4(lbl_804A807C, self->rli);
    self->rli = 0;
    self->rliCount = 0;
    self->geoId = 0;
}

// 0x80267600
void K3D_VisualInstance::Duplicate(const K3D_VisualInstance& src) {
    ((K3D_GraphicInstance*)this)->Duplicate(*(const K3D_GraphicInstance*)&src);
    z14c[2] = 0;
    z14c[1] = 0;
    z14c[0] = 0;
    z14c[3] = 0;
    z14c[4] = 0;
    z14c[5] = 0;
    z14c[6] = 0;
    mat = src.mat;
    visual = src.visual;
    geo = src.geo;
    a_cc = src.a_cc;
    a_cd = src.a_cd;
    a_d2 = src.a_d2;
    a_ce = src.a_ce;
    a_cf = 0;
    us_d4 = src.us_d4;
    s0d6 = 0xFFFF;
    fD8 = src.fD8;
    factor = src.factor;
    e0 = src.e0;
    fE8 = src.fE8;
    fEC = src.fEC;
    f4 = 0;
    if (src.sortPlane != 0) {
        CreateSortingPlane(src.sortPlane);
    }
    rliIdx[0] = src.rliIdx[0];
    rliIdx[1] = src.rliIdx[1];
    rliFrac[0] = src.rliFrac[0];
    rliFrac[1] = src.rliFrac[1];
    d3 = src.d3;
    f170 = src.f170;
    rli_118 = src.rli_118;
    rliSel[0] = src.rliSel[0];
    rliSel[1] = src.rliSel[1];
    lbl_8054E178->vfm->SetVertexFormat(&vf148, src.vf148);
    rliCount = 0;
    rli = 0;
    fn_802864F8(&p11c, (void*)((const char*)&src + 0x11C));
}

// 0x80267760
void K3D_VisualInstance::UpdateBVChange(BV_BoundingVolume* bv_) {
    if (bv_ == 0 || bv_ == bv) {
        if (mat != 0) {
            if (bv != mat->bvOut) {
                if (bv != 0) {
                    bv->Release();
                }
                bv = mat->bvOut;
                if (bv != 0) {
                    bv->refs++;
                }
            }
        }
        if (lbl_8054E178->n19E68 != 0) {
            ComputeCullDistanceFromFactor();
        } else {
            cullDist = lbl_8054F574;
        }
    }
}

// 0x8026780C
void K3D_VisualInstance::GetSortInfo(MTH_tt_Vector3& pos, float& outDist, K3D_geometric_tt_SortingPlane_*& outPlane) const {
    K3D_S* root = lbl_8054E178;
    if (bv != 0) {
        bv->TransformPos(&pos, (void*)tr28);
    } else {
        pos.x = vA8.x;
        pos.y = vA8.y;
        pos.z = vA8.z;
    }
    outDist = root->f248 + (root->f238 * pos.z + (root->f218 * pos.x + root->f228 * pos.y));
    outDist += 5000.0f * (3.0f - (float)a_cd);
    outPlane = sortPlane;
}

extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern MTH_tt_Matrix44 lbl_804C1530;     // subsurface texgen matrix (read by render_8020CA78)
extern float lbl_8054D228;               // .sdata tunables: 0.5, 0.5, 1.0, 0.37
extern float lbl_8054D22C;
extern float lbl_8054D230;
extern float lbl_8054D234;

// NONMATCHING: 98.9% register allocation only: dir/outAlpha GPRs and scale/falloff/inv FPRs are colored in
// another order (instruction stream identical except one load swap); logic verified block by block.
// camPos is declared first on purpose (it shares a register with useCenter, as in the target).
// 0x802678F4
void K3D_VisualInstance::CalculateSubsurfaceTexgenMatrix(float scale, float falloff, unsigned long useCenter,
                                                         const MTH_tt_Vector3* dir, unsigned char* outAlpha) const {
    MTH_tt_Vector3* camPos;
    MTH_tt_Matrix44* m = &lbl_804C1530;
    BV_Sphere sphere;
    MTH_tt_Vector3 v68;
    MTH_tt_Vector3 v5c;
    MTH_tt_Vector3 v50;
    MTH_tt_Vector3 v44;
    MTH_tt_Vector3 v38;
    MTH_tt_Vector3 v2c;
    MTH_tt_Vector3 v20;
    MTH_tt_Vector3 v14;
    MTH_tt_Vector3 v8;
    if (bv == 0) {
        return;
    }
    bv->GetSphere((void*)tr28, &sphere);
    if (sphere.radius <= 0.0f) {
        return;
    }
    {
        register MTH_tt_Matrix44* _d = m;
        register const char* _s = (const char*)lbl_8054E178 + 0x350;
        register float fb, fa;
        asm {
            psq_l fa, 0x00(_s), 0, 0; psq_l fb, 0x08(_s), 0, 0; psq_st fb, 0x08(_d), 0, 0; psq_st fa, 0x00(_d), 0, 0
            psq_l fa, 0x10(_s), 0, 0; psq_l fb, 0x18(_s), 0, 0; psq_st fb, 0x18(_d), 0, 0; psq_st fa, 0x10(_d), 0, 0
            psq_l fa, 0x20(_s), 0, 0; psq_l fb, 0x28(_s), 0, 0; psq_st fb, 0x28(_d), 0, 0; psq_st fa, 0x20(_d), 0, 0
            psq_l fa, 0x30(_s), 0, 0; psq_l fb, 0x38(_s), 0, 0; psq_st fb, 0x38(_d), 0, 0; psq_st fa, 0x30(_d), 0, 0
        }
    }
    if (useCenter != 0) {
        register MTH_tt_Vector3* _d = &v68;
        register const MTH_tt_Vector3* _s = &sphere.center;
        register float z, xy;
        asm {
            psq_l xy, 0(_s), 0, 0; psq_l z, 8(_s), 1, 0; psq_st xy, 0(_d), 0, 0; psq_st z, 8(_d), 1, 0
        }
        *outAlpha = 0xFF;
    } else {
        camPos = (MTH_tt_Vector3*)((char*)lbl_8054E178 + 0x280);
        fn_80010CE0(&v38, &sphere.center, camPos);
        fn_80015FD4(&v20, dir, -lbl_8054D234 * sphere.radius);
        MTH_Vec3Add(&v14, &v38, &v20);
        if (MTH_f32_Vec3DotProduct(&v14, dir) >= 0.0f) {
            *outAlpha = 0;
            register MTH_tt_Matrix44* _d = m;
            register float b;
            register float zero = 0.0f;
            register float one = 1.0f;
            register float a;
            asm {
                ps_merge00 b, zero, one
                ps_merge00 a, one, zero
                psq_st zero, 0x8(_d), 0, 0
                psq_st a, 0x0(_d), 0, 0
                psq_st b, 0x10(_d), 0, 0
                psq_st zero, 0x18(_d), 0, 0
                psq_st zero, 0x20(_d), 0, 0
                psq_st a, 0x28(_d), 0, 0
                psq_st zero, 0x30(_d), 0, 0
                psq_st b, 0x38(_d), 0, 0
            }
            return;
        }
        fn_80033584(&v8, &v14);
        *outAlpha = -255.0f * MTH_f32_Vec3DotProduct(&v8, dir);
        fn_80015FD4(&v2c, dir, MTH_f32_Vec3DotProduct(&v38, dir));
        MTH_Vec3Add(&v68, camPos, &v2c);
        if (1.0f != falloff) {
            fn_80010CE0(&v50, &sphere.center, &v68);
            PSVECMag(&v50);
            float t = 1.0f + MTH_f32_Vec3DotProduct(&v8, dir);
            t = 1.0f - t;
            t = 1.0f - t * t;
            float k = t * (lbl_8054D230 - lbl_8054D22C) + lbl_8054D22C;
            fn_80015FD4(&v44, &v50, k * (1.0f - falloff));
            MTH_Vec3Add(&v68, &v68, &v44);
        }
        fn_80015FD4(&v44, dir, -lbl_8054D228 * sphere.radius);
        MTH_Vec3Add(&v68, &v68, &v44);
    }
    float inv = 1.0f / (sphere.radius * scale);
    {
        register MTH_tt_Vector3* _o = &v5c;
        register const char* _m = (const char*)lbl_8054E178 + 0x210;
        register const MTH_tt_Vector3* _v = &v68;
        register float A, vxy, vz, acc, fin, U, sum, c3, w3, w2, B;
        asm {
            psq_l vxy, 0(_v), 0, 0
            psq_l A, 0(_m), 0, 0
            psq_l vz, 8(_v), 1, 0
            ps_muls0 acc, A, vxy
            psq_l A, 0x10(_m), 0, 0
            ps_madds1 acc, A, vxy, acc
            psq_l w2, 0x20(_m), 0, 0
            ps_madds0 acc, w2, vz, acc
            psq_l w3, 0x30(_m), 0, 0
            ps_add acc, acc, w3
            psq_st acc, 0(_o), 0, 0
            psq_l acc, 8(_m), 1, 0
            psq_l B, 0x18(_m), 1, 0
            ps_merge00 A, acc, B
            psq_l B, 0x28(_m), 1, 0
            ps_mul acc, vxy, A
            ps_mul A, vz, B
            ps_sum0 sum, acc, B, acc
            ps_add U, A, sum
            psq_l c3, 0x38(_m), 1, 0
            ps_add fin, U, c3
            psq_st fin, 8(_o), 1, 0
        }
    }
    m->m[3][0] -= v5c.x;
    m->m[3][1] -= v5c.y;
    m->m[0][0] *= inv;
    m->m[0][1] *= inv;
    m->m[1][0] *= inv;
    m->m[1][1] *= inv;
    m->m[2][0] *= inv;
    m->m[2][1] *= inv;
    m->m[3][0] *= inv;
    m->m[3][1] *= inv;
    m->m[3][0] += 0.5f;
    m->m[3][1] += 0.5f;
}

// NONMATCHING: 98.8% only the compiler-generated names of the local static, its guard (lbl_8054E0F8) and dtor record differ
// 0x80267CF4
void K3D_VisualInstance::ComputeCullDistanceFromFactor() {
    static BV_Sphere sphere;
    if (bv != 0) {
        bv->GetSphere(tr28, &sphere);
        if (sphere.radius > 0.0f) {
            cullDist = factor * (lbl_8054E178->fD30 * sphere.radius * MTH_f32_TrMatrixGetMaxScaleDiag((const MTH_tt_TrMatrix*)tr28));
            lbl_8054E090->scene->UpdateInstanceSorting((K3D_GraphicInstance*)this);
        }
    }
}

// 0x80267DD4
void K3D_S::LIG_SetNoLight() {
    lbl_8054E10C = 0;
    lbl_8054E100 = 0;
    nB2C0 = 0;
    nB2C4 = 0;
}

// The repeated count test is in the original (the second beq reuses cr0); probably an inlined helper.
// 0x80267DF0
void ApplyHWLight() {
    if (lbl_8054E10C != 0) {
        char* p = (char*)lbl_8054E178 + 0x1B0C0;
        if (lbl_8054E10C != 0) {
            GXLoadLightObjImm(p, 1);
            for (unsigned long i = 1; i < lbl_8054E10C; i++) {
                p += 0x40;
                GXLoadLightObjImm(p, 1u << i);
            }
        }
    }
}

// 0x80267E68 (unnamed)
extern "C" void fn_80267E68(void* k3d) {   // callers hold lbl_8054E178 in r3
    fn_8026954C(k3d);
    ApplyHWLight();
}

void ComputeCommon(const K3D_LightInstance* light);
long InitLightColorAndPos(K3D_LightInstance* light, unsigned long flags);
void LIG_ComputeSpot_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* out);
void WII_ComputeAngleDist(K3D_LightInstance* light, const WII_tt_LightAttn_& attn);
extern "C" unsigned long fn_80268A4C(K3D_LightInstance* light);

// 0x80267E8C
void K3D_S::LIG_SetSpotWiiHW(K3D_LightInstance* light) {
    WII_tt_LightAttn_ attn;
    ComputeCommon(light);
    if (InitLightColorAndPos(light, fn_80268A4C(light)) == 0) {
        lbl_8054E10C -= 1;
        return;
    }
    LIG_ComputeSpot_Wii(light, &attn);
    WII_ComputeAngleDist(light, attn);
}
