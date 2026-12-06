// K3D_PARticule (Reinit, Type, Render, DrawElements) and K3D_PArticleModel (Destroy, ClearParticleModel,
// DestroyPhaseContent, Reinit, SetAutoStopLoop/Count, SetNumPhase, patch_Convert*, AfterLoading) and the
// K3D_TRG render path at 0x8025E6AC-0x80261624. Packet D0290.
// K3D_PArticleModel: +0x0/+0x4 owned pointers, +0x14 BV-like object (vtable), +0x64 auto-stop loop (float),
//   +0x68 auto-stop count, +0xE4/+0xF4/+0xF8 floats, +0x1B0 object (vtable), +0x1CC..+0x1F8 MTH_tt_Curve*,
//   +0x244 count, +0x248 phase count, +0x24C phase table (0xE4 per phase).
// PAR phase (0xE4): colours c0C[8] and c2C[8] (unsigned long), curves at +0x64, +0x68, +0x6C..+0xB8, +0xD4..+0xE0.
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

struct MTH_tt_Curve;
struct MTH_tt_Vector4;
struct MTH_tt_TrMatrix;
class K3D_VisualInstance;
class K3D_renderer;
struct K3D_material {                       // only the offsets read here
    char p0[2];
    unsigned short n2;                      // +0x02
    K3D_material** arr4;                    // +0x04
    char p8[4];
    void* p0C;                              // +0x0C
    char p10[8];
    unsigned long m18;                      // +0x18
};
class K3D_VertexFormatManager;
class BV_BoundingVolume;
struct K3D_VertexFormat;
struct BIG_S;
struct LOA_tt_Ref;
struct PAR_tt_Phase;
struct PAR_ORIENTTYPE;
struct PAR_TYPE;
struct PAR_SHAPETYPE;
struct PAR_ORIENTSHAPE;

extern char lbl_804A807C[0x480];            // K3D heap
extern char* lbl_8054E178;                  // K3D root (char view, offsets from the asm)
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F078;                  // 1.0f
extern char __vt__13K3D_PARticule[];

#define R_PTR(off) (*(char**)(lbl_8054E178 + (off)))
#define R_U32(off) (*(unsigned long*)(lbl_8054E178 + (off)))
#define R_F32(off) (*(float*)(lbl_8054E178 + (off)))
#define R_PV(off) (*(void**)(lbl_8054E178 + (off)))
#define PH_CURVE(p, off) (*(MTH_tt_Curve**)((char*)(p) + (off)))

extern "C" int fn_80031E0C();
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_8022A8A8(void* p);
extern "C" void fn_8022ABB4(void* p);
extern "C" void fn_8027DA78(void* root, void* p);
extern "C" void fn_8027D944(void* root, void* p);
extern "C" void MTH_CurveDestroyFile__FP12MTH_tt_Curve(void* curve);
extern "C" void* memset(void* d, int c, unsigned long n);
// NONMATCHING: 97.7% element loop register use
extern "C" void fn_8025E7BC(void* self);

// K3D_VisualInstance (only the offsets read in this file)
class K3D_VisualInstance {
public:
    char p0[0x10];
    void* w10;                              // +0x10 (set by K3D_PARticule::Reinit)
    char p14[0xBC - 0x14];
    unsigned long w0BC;                     // +0xBC
    unsigned long w0C0;                     // +0xC0
    unsigned long w0C4;                     // +0xC4
    char p0C8[4];
    unsigned char bCC;                      // +0xCC
    char pCD[0x148 - 0xCD];
    unsigned long w148;                     // +0x148
};

// K3D_GraphicInstance: embedded at K3D_PARticule+0x20 (passed to Render as the visual instance)
class K3D_GraphicInstance {
public:
    void SetBV(BV_BoundingVolume* bv);
    void SetMatrix(const MTH_tt_TrMatrix& m);
};

class K3D_PARticule_Elem {
public:
    void Render(K3D_VisualInstance* vi);
};

class K3D_VertexFormatManager {
public:
    K3D_VertexFormat* GetVertexFormat(unsigned long id);
    void SetVertexFormat(K3D_VertexFormat** pp, K3D_VertexFormat* f);
    void ReleaseVertexFormat(K3D_VertexFormat* f);
};

// K3D root: K3D_S (SetWorldMatrix) and the vertex-format manager at root+0x19E58
class K3D_S {
public:
    void SetWorldMatrix(const MTH_tt_TrMatrix* m);
};
#define K3D_VFMGR (*(K3D_VertexFormatManager**)(lbl_8054E178 + 0x19E58))

// --- PAR sub-system tables (only the offsets used here) ---------------------------------------------

struct PAR_Sub {
    char p0[4];
    unsigned long w4;                       // +0x04
    char p8[0x54 - 8];
    unsigned long w54;                      // +0x54 (bit 0 selects vertex format 1A0)
    char p58[0x240 - 0x58];
    unsigned long w240;                     // +0x240 (bit 0x200000 selects 1A4)
    char p244[0x284 - 0x244];
    unsigned long w284;                     // +0x284 (must be 0 to draw)
    char p288[0x294 - 0x288];
    unsigned long w294;                     // +0x294
};
struct PAR_Elem {
    char p0[8];
    unsigned long w8;                       // +0x08 flag
    char pC[4];
    struct K3D_material* mat0C;             // +0x0C
    char p10[0x2C - 0x10];
    PAR_Sub* sub2C;                         // +0x2C
};

// K3D_PARticule: +0x20 K3D_GraphicInstance, +0x168 vertex format, +0x1A0/+0x1A4/+0x1A8 vertex formats,
// +0x1B4 count, +0x1BC pointer table of elements.
class K3D_PARticule {
public:
    virtual void vf0(unsigned long del);    // deleting destructor slot
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned long vf6();            // +0x20 (UpdateVertexFormat)
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void* vf17(unsigned long a, unsigned long b);   // +0x4C (element/resource query)

    void Reinit(K3D_VisualInstance* vi);
    void Render(K3D_VisualInstance* vi);

    char p4[0x20 - 4];
    char gi20[0x30 - 0x20];                 // +0x20 K3D_GraphicInstance (embedded)
    unsigned long w30;                      // +0x30
    unsigned long w34;                      // +0x34
    char p38[0x168 - 0x38];
    K3D_VertexFormat* vf168;                // +0x168
    char p16C[0x1A0 - 0x16C];
    K3D_VertexFormat* vf1A0;                // +0x1A0
    K3D_VertexFormat* vf1A4;                // +0x1A4
    K3D_VertexFormat* vf1A8;                // +0x1A8
    char p1AC[0x1B4 - 0x1AC];
    unsigned long n1B4;                     // +0x1B4
    unsigned long w1B8;                     // +0x1B8
    void** buf1BC;                          // +0x1BC
};

// K3D_PARticule::Reinit: the call result is stored in the visual instance.
void K3D_PARticule::Reinit(K3D_VisualInstance* vi) {
    vi->w10 = vf17(0, 0);
}

// Type: constant 8 (unnamed in the symbol table)
extern "C" unsigned long fn_8025E6F0() {
    return 8;
}

// K3D_PARticule::Render
// NONMATCHING: 97.1% root-field reloads and the vertex-format call scheduling
void K3D_PARticule::Render(K3D_VisualInstance* vi) {
    if (n1B4 == 0) return;
    if (buf1BC != 0) {
        R_PV(0x430) = vi;
        K3D_VisualInstance* cur = (K3D_VisualInstance*)R_PV(0x430);
        R_U32(0x428) = cur ? cur->bCC : 0;
        if (vf1A0 == 0) vf6();
        R_U32(0x41C) &= 0xF3F9F7E3UL;
        R_U32(0x420) = R_U32(0x424);
        fn_8025E7BC(this);
        R_PV(0x430) = 0;
    }
}

// fn_8025E7BC: K3D_PARticule::DrawElements (every element of the table, vertex format chosen by its flags)
// NONMATCHING: 97.7% element loop register use
extern "C" void fn_8025E7BC(void* self_) {
    K3D_PARticule* self = (K3D_PARticule*)self_;
    for (unsigned long i = 0, off = 0; i < self->n1B4; i++, off += 4) {
        PAR_Elem* e = *(PAR_Elem**)((char*)self->buf1BC + off);
        if (e == 0) continue;
        PAR_Sub* sub = e->sub2C;
        if (sub == 0 || sub->w284 != 0) continue;
        if (sub->w54 & 1) {
            K3D_VFMGR->SetVertexFormat(&self->vf168, self->vf1A0);
        } else if ((sub->w240 & 0x200000) && sub->w294 != 0) {
            K3D_VFMGR->SetVertexFormat(&self->vf168, self->vf1A4);
        } else if (sub->w240 & 0x800000) {
            K3D_VFMGR->SetVertexFormat(&self->vf168, self->vf1A0);
        } else {
            K3D_VFMGR->SetVertexFormat(&self->vf168, self->vf1A8);
        }
        ((K3D_PARticule_Elem*)e)->Render((K3D_VisualInstance*)self->gi20);
    }
}

// --- K3D_PArticleModel ------------------------------------------------------------------------------

struct PAR_tt_Phase;

extern "C" void fn_8022B144(void* obj, void* res, long flag);

// Script-side loader object (vtable): slot 1 = Reinit(vi), slot 7 = release.
class PAR_Obj {
public:
    virtual void vf0();
    virtual void vf1(K3D_VisualInstance* vi);
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};

class K3D_PArticleModel {
public:
    void Destroy(unsigned long del);
    void ClearParticleModel();
    void DestroyPhaseContent(PAR_tt_Phase* ph);
    void Reinit(K3D_VisualInstance* vi);
    void SetAutoStopLoop(float f);
    void SetAutoStopCount(unsigned long n);
    void SetNumPhase(unsigned long n, unsigned long fill);
    static void patch_ConvertOldOrientationType(unsigned char t, PAR_ORIENTTYPE* o, PAR_TYPE* ty);
    static void patch_ConvertOldSpawnShapeType(unsigned char t, PAR_SHAPETYPE* s, PAR_ORIENTSHAPE* o);
    void AfterLoading(BIG_S* b);
    void pc_LoadFromBuffer(char* buf, BIG_S* big);
    static K3D_PArticleModel* p_Callback_LoadParticleModel(LOA_tt_Ref* ref);

    void* m0;                               // +0x00
    void* m4;                               // +0x04
    char p8[0x14 - 8];
    PAR_Obj* m14;                           // +0x14
    char p18[0x64 - 0x18];
    float m64;                              // +0x64 auto-stop loop value
    unsigned long m68;                      // +0x68 auto-stop loop count
    char p6C[0xE4 - 0x6C];
    float mE4;                              // +0xE4
    char pE8[0xF4 - 0xE8];
    float mF4;                              // +0xF4
    float mF8;                              // +0xF8
    char pFC[0x1B0 - 0xFC];
    PAR_Obj* m1B0;                          // +0x1B0
    char p1B4[0x1CC - 0x1B4];
    MTH_tt_Curve* cur[12];                  // +0x1CC .. +0x1F8 (curve slots, released in order)
    char p1FC[0x244 - 0x1FC];
    unsigned long m244;                     // +0x244
    unsigned long m248;                     // +0x248 phase count
    void* m24C;                             // +0x24C phase table (0xE4 each)
};

static inline void MC_Free(MTH_tt_Curve*& c) {
    MTH_CurveDestroyFile__FP12MTH_tt_Curve(c);
    c = 0;
}

static inline void PH_Free(char* p, unsigned long off) {
    MTH_CurveDestroyFile__FP12MTH_tt_Curve(PH_CURVE(p, off));
    PH_CURVE(p, off) = 0;
}

// K3D_PArticleModel constructor (0x8025E8DC): zero the object, set the defaults in asm order, return this.
// The 1-argument helpers are called through casts because the asm passes no float arguments to them.
// NONMATCHING: 97.2% float register allocation for the constants and the 0x214 call
struct MTH_tt_Box;
struct MTH_tt_Sphere;
struct MTH_tt_Cylinder;
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_8001594C();
extern "C" void MTH_SetDefaultBox__FP10MTH_tt_Box(MTH_tt_Box* b);
extern "C" void MTH_SetDefaultSphere__FP13MTH_tt_Sphere(MTH_tt_Sphere* b);
extern "C" void MTH_SetDefaultCylinder__FP15MTH_tt_Cylinder(MTH_tt_Cylinder* b);
extern "C" void* __ct__17K3D_PArticleModelFv(void* p) {
    char* s = (char*)p;
#define CT_F(o, v) (*(float*)(s + (o)) = (v))
#define CT_W(o, v) (*(unsigned long*)(s + (o)) = (v))
#define CT_H(o, v) (*(unsigned short*)(s + (o)) = (v))
#define CT_B(o, v) (*(unsigned char*)(s + (o)) = (v))
    memset(s + 0x1C, 0, 0x24);
    MTH_SetDefaultBox__FP10MTH_tt_Box((MTH_tt_Box*)(s + 0x1C));
    CT_W(0x0, 0);
    CT_W(0x4, 0);
    CT_W(0x14, 0);
    CT_F(0x60, 0.0f);
    CT_W(0x68, 0);
    CT_F(0x64, 0.0f);
    CT_F(0xE4, 0.0f);
    CT_W(0xE8, 0);
    CT_F(0xEC, 0.0f);
    CT_F(0xF0, 0.0f);
    CT_F(0xF4, 100.0f);
    CT_F(0xF8, 100.0f);
    CT_F(0xFC, 1.0f);
    CT_F(0x100, 1.0f);
    CT_F(0x104, 0.0f);
    CT_F(0x108, 0.0f);
    CT_F(0x10C, 0.0f);
    CT_F(0x110, 0.0f);
    CT_F(0x114, 0.0f);
    CT_F(0x118, 0.0f);
    CT_F(0x11C, 0.0f);
    CT_F(0x120, 0.0f);
    ((void (*)(void*, float, float))fn_8001594C)(s + 0x12C, 100.0f, 0.0f);
    ((void (*)(void*))fn_8001594C)(s + 0x138);
    CT_W(0x264, 0x20);
    CT_F(0x23C, 0.0f);
    CT_W(0x144, 0);
    CT_F(0x268, 100.0f);
    CT_F(0x26C, 0.0f);
    CT_W(0x14C, 2);
    CT_F(0x150, 0.0f);
    CT_W(0x174, 0);
    CT_H(0x154, 0);
    CT_H(0x156, 0);
    CT_B(0x148, 0);
    CT_F(0x168, 0.1f);
    CT_W(0x16C, 0);
    CT_F(0x124, 0.0f);
    CT_F(0x128, 0.0f);
    CT_F(0x1A8, 1.0f);
    CT_F(0x1AC, 1.0f);
    CT_W(0x1B0, 0);
    CT_W(0x1B4, 0);
    CT_F(0x1B8, 0.0f);
    ((void (*)(void*, float, float, float))fn_8001594C)(s + 0x1BC, 0.1f, 100.0f, 0.0f);
    CT_F(0x1C8, 0.0f);
    CT_W(0x158, 0);
    CT_F(0x15C, 0.7f);
    CT_F(0x160, 1.0f);
    CT_F(0x164, 1.0f);
    CT_F(0x178, 0.5f);
    CT_F(0x17C, 0.0f);
    CT_W(0x180, 0);
    ((void (*)(void*, float, float, float))fn_8001594C)(s + 0x184, 1.0f, 0.7f, 0.0f);
    CT_F(0x190, 0.0f);
    fn_80017540((MTH_tt_Vector3*)(s + 0x194), 1.0f, 1.0f, 1.0f);
    CT_F(0x1A0, 1.0f);
    CT_F(0x1A4, 0.0f);
    CT_W(0x1CC, 0);
    CT_W(0x1D4, 0);
    CT_W(0x1D0, 0);
    CT_W(0x1D8, 0);
    CT_W(0x1DC, 0);
    CT_W(0x1E0, 0);
    CT_W(0x1E4, 0);
    CT_W(0x1E8, 0);
    CT_W(0x1EC, 0);
    CT_W(0x1F0, 0);
    CT_W(0x1F4, 0);
    CT_W(0x1F8, 0);
    CT_B(0x40, 0);
    CT_W(0x48, 0);
    CT_W(0x44, 0);
    CT_W(0x4C, 0);
    CT_W(0x50, 1);
    CT_W(0x58, 0);
    CT_W(0x5C, 6);
    CT_W(0x54, 0);
    MTH_SetDefaultBox__FP10MTH_tt_Box((MTH_tt_Box*)(s + 0x9C));
    MTH_SetDefaultBox__FP10MTH_tt_Box((MTH_tt_Box*)(s + 0xC0));
    CT_F(0xD8, 0.0f);
    CT_F(0xDC, 0.0f);
    CT_F(0xE0, 0.0f);
    CT_F(0xCC, 0.0f);
    CT_F(0xD0, 0.0f);
    CT_F(0xD4, 0.0f);
    CT_F(0x98, 0.0f);
    MTH_SetDefaultSphere__FP13MTH_tt_Sphere((MTH_tt_Sphere*)(s + 0x9C));
    MTH_SetDefaultSphere__FP13MTH_tt_Sphere((MTH_tt_Sphere*)(s + 0xC0));
    CT_F(0xCC, 0.0f);
    MTH_SetDefaultCylinder__FP15MTH_tt_Cylinder((MTH_tt_Cylinder*)(s + 0x9C));
    MTH_SetDefaultCylinder__FP15MTH_tt_Cylinder((MTH_tt_Cylinder*)(s + 0xC0));
    CT_F(0xCC, 0.0f);
    ((void (*)(void*))fn_8001594C)(s + 0x9C);
    CT_W(0x254, 0);
    CT_F(0x258, 0.0f);
    CT_F(0x25C, 0.0f);
    CT_F(0x260, 0.0f);
    CT_W(0x244, 0);
    CT_W(0x248, 0);
    CT_W(0x250, 0);
    CT_W(0x24C, 0);
    CT_W(0x240, 0);
    CT_F(0x270, 1.0f);
    CT_F(0x274, 10.0f);
    CT_F(0x278, 30.0f);
    CT_W(0x27C, 0x32);
    CT_W(0x6C, 0);
    memset(s + 0x70, 0, 0x10);
    memset(s + 0x80, 0, 0x10);
    memset(s + 0x90, 0, 4);
    memset(s + 0x2B0, 0, 0x220);
    CT_W(0x280, 0);
    CT_W(0x284, 0);
    CT_W(0x288, 0);
    CT_W(0x28C, 0);
    CT_W(0x290, 0);
    CT_W(0x294, 0);
    CT_W(0x298, 0);
    CT_H(0x2AC, 0);
    CT_W(0x29C, 0);
    CT_W(0x2A0, 0);
    CT_H(0x2A8, 1);
    CT_H(0x2AA, 1);
    CT_F(0x2A4, 0.5f);
    CT_W(0x18, ((0xC42F5UL & ~0x4UL) & ~0x80UL) | 0x01000000UL);
    CT_B(0x4D0, 1);
    CT_W(0x8, 1);
    CT_W(0xC, 0);
    CT_F(0x10, 0.5f);
    CT_W(0x94, 0);
    CT_F(0x1FC, 1.0f);
    CT_F(0x200, 0.0f);
    CT_F(0x204, 0.0f);
    CT_F(0x208, 0.0f);
    CT_F(0x20C, 0.0f);
    CT_F(0x210, 0.0f);
    ((void (*)(void*, float, float, float, float))fn_80017540)(s + 0x214, 0.0f, 0.0f, 0.0f, 0.5f);
    fn_80017540((MTH_tt_Vector3*)(s + 0x220), 0.0f, 0.0f, 0.0f);
    CT_F(0x22C, 0.0f);
    CT_F(0x230, 0.0f);
    CT_F(0x234, 0.0f);
    CT_F(0x238, 0.0f);
    return p;
#undef CT_F
#undef CT_W
#undef CT_H
#undef CT_B
}

// K3D_PArticleModel::ClearParticleModel
// NONMATCHING: 98.5% one extra store in the release tail
void K3D_PArticleModel::ClearParticleModel() {
    if (m24C) {
        for (unsigned long i = 0, off = 0; i < m248; i++, off += 0xE4)
            DestroyPhaseContent((PAR_tt_Phase*)((char*)m24C + off));
        fn_800403C4(lbl_804A807C, m24C);
        m24C = 0;
    }
    MC_Free(cur[0]);
    MC_Free(cur[1]);
    MC_Free(cur[2]);
    MC_Free(cur[3]);
    MC_Free(cur[4]);
    MC_Free(cur[5]);
    MC_Free(cur[6]);
    MC_Free(cur[7]);
    MC_Free(cur[8]);
    MC_Free(cur[9]);
    MC_Free(cur[10]);
    MC_Free(cur[11]);
    if (m1B0) m1B0->vf7();
    m1B0 = 0;
    if (m14) m14->vf7();
    m14 = 0;
    if (m0) fn_8022A8A8(m0);
    m0 = 0;
    if (m4) fn_8027DA78(lbl_8054E178 + 0x498, m4);
    m4 = 0;
}

// K3D_PArticleModel::DestroyPhaseContent
// NONMATCHING: 94.7% release sequence scheduling
void K3D_PArticleModel::DestroyPhaseContent(PAR_tt_Phase* ph) {
    char* p = (char*)ph;
    PH_Free(p, 0x64);
    PH_Free(p, 0x6C);
    PH_Free(p, 0x68);
    PH_Free(p, 0x70);
    PH_Free(p, 0x74);
    PH_Free(p, 0x78);
    PH_Free(p, 0x7C);
    PH_Free(p, 0x80);
    PH_Free(p, 0x84);
    PH_Free(p, 0x88);
    PH_Free(p, 0x8C);
    PH_Free(p, 0x90);
    PH_Free(p, 0x94);
    PH_Free(p, 0x98);
    PH_Free(p, 0x9C);
    PH_Free(p, 0xA0);
    PH_Free(p, 0xA4);
    PH_Free(p, 0xA8);
    PH_Free(p, 0xAC);
    PH_Free(p, 0xB0);
    PH_Free(p, 0xB4);
    PH_Free(p, 0xB8);
    for (unsigned long k = 0, off = 0; k < 4; k++, off += 4) PH_Free(p, 0xD4 + off);
}

// K3D_PArticleModel::Destroy
void K3D_PArticleModel::Destroy(unsigned long del) {
    if (fn_80031E0C()) {
        ClearParticleModel();
        if (del && this) fn_800403C4(lbl_804A807C, this);
    }
}

// K3D_PArticleModel::Reinit
void K3D_PArticleModel::Reinit(K3D_VisualInstance* vi) {
    if (cur[0]) mE4 = *(float*)((char*)cur[0] + 4);
    else mE4 = lbl_8054F060;
    mF8 = mF4;
    SetAutoStopLoop(m64);
    if (m1B0) m1B0->vf1(vi);
    if (m0) fn_8022ABB4(m0);
    if (m14) m14->vf1(vi);
}

// K3D_PArticleModel::SetAutoStopLoop
// NONMATCHING: 87.7% float register allocation for the count conversion (fn_802A61DC written as a cast)
void K3D_PArticleModel::SetAutoStopLoop(float f) {
    m64 = f;
    float g = (float)(double)f;
    m68 = (unsigned long)(g * (float)m244);
    if (lbl_8054F060 != m64 && m68 < 1) m68 = 1;
}

// K3D_PArticleModel::SetAutoStopCount
void K3D_PArticleModel::SetAutoStopCount(unsigned long n) {
    float f;
    if (m244 != 0) f = (float)n / (float)m244;
    else f = lbl_8054F060;
    SetAutoStopLoop(f);
}

// K3D_PArticleModel::SetNumPhase (fill: every colour entry of every phase set to 0xFF808080)
// NONMATCHING: 97.4% register assignment of this/fill
void K3D_PArticleModel::SetNumPhase(unsigned long n, unsigned long fill) {
    m248 = n;
    if (n == 0) {
        if (m24C) fn_800403C4(lbl_804A807C, m24C);
        m24C = 0;
        return;
    }
    m24C = fn_800404E8(lbl_804A807C, m24C, n * 0xE4);
    if (fill == 0) return;
    memset(m24C, 0, m248 * 0xE4);
    for (unsigned long i = 0, base = 0; i < m248; i++, base += 0xE4) {
        for (unsigned long k = 0, o = 0; k < 8; k++, o += 4) {
            *(unsigned long*)((char*)m24C + base + o + 0x0C) = 0xFF808080UL;
            *(unsigned long*)((char*)m24C + base + o + 0x2C) = 0xFF808080UL;
        }
    }
}

// K3D_PArticleModel::patch_ConvertOldOrientationType (switch on the old enum; ty = PAR_TYPE*, o = orient*)
void K3D_PArticleModel::patch_ConvertOldOrientationType(unsigned char t, PAR_ORIENTTYPE* o, PAR_TYPE* ty) {
    switch (t) {
        case 0: *(long*)ty = 0; *(long*)o = 0; break;
        case 1: *(long*)ty = 0; *(long*)o = 1; break;
        case 2: *(long*)ty = 0; *(long*)o = 2; break;
        case 3: *(long*)ty = 0; *(long*)o = 3; break;
        case 4: case 20: *(long*)ty = 2; *(long*)o = 3; break;
        case 5: *(long*)ty = 3; *(long*)o = 3; break;
        case 6: *(long*)ty = 1; *(long*)o = 0; break;
        case 7: *(long*)ty = 1; *(long*)o = 1; break;
        case 8: *(long*)ty = 1; *(long*)o = 2; break;
        case 9: *(long*)ty = 1; *(long*)o = 3; break;
        case 10: *(long*)ty = 0; *(long*)o = 4; break;
        case 11: *(long*)ty = 0; *(long*)o = 5; break;
        case 12: *(long*)ty = 0; *(long*)o = 6; break;
        case 13: *(long*)ty = 0; *(long*)o = 0xA; break;
        case 14: *(long*)ty = 0; *(long*)o = 0xB; break;
        case 15: *(long*)ty = 0; *(long*)o = 0xC; break;
        case 16: *(long*)ty = 0; *(long*)o = 0xD; break;
        case 17: *(long*)ty = 0; *(long*)o = 7; break;
        case 18: *(long*)ty = 0; *(long*)o = 8; break;
        case 19: *(long*)ty = 0; *(long*)o = 9; break;
    }
}

// K3D_PArticleModel::patch_ConvertOldSpawnShapeType (s = PAR_SHAPETYPE*, o = PAR_ORIENTSHAPE*)
void K3D_PArticleModel::patch_ConvertOldSpawnShapeType(unsigned char t, PAR_SHAPETYPE* s, PAR_ORIENTSHAPE* o) {
    switch (t) {
        case 0: *(long*)s = 0; *(long*)o = 0; break;
        case 1: *(long*)s = 1; *(long*)o = 1; break;
        case 2: *(long*)s = 1; *(long*)o = 2; break;
        case 3: *(long*)s = 1; *(long*)o = 3; break;
        case 4: *(long*)s = 1; *(long*)o = 0; break;
        case 5: *(long*)s = 2; *(long*)o = 1; break;
        case 6: *(long*)s = 2; *(long*)o = 2; break;
        case 7: *(long*)s = 2; *(long*)o = 3; break;
        case 8: *(long*)s = 3; *(long*)o = 0; break;
        case 11: *(long*)s = 4; *(long*)o = 0; break;
        case 9: *(long*)s = 5; *(long*)o = 0; break;
        case 10: *(long*)s = 6; *(long*)o = 0; break;
    }
}

// K3D_PArticleModel::pc_LoadFromBuffer (0x8025F4E8, 6264 bytes): not attempted in this pass

// K3D_PArticleModel::p_Callback_LoadParticleModel (loader callback: allocate a model and read its buffer)
extern "C" void* fn_8003101C(void* a, void* b, unsigned long* out, unsigned long c, unsigned long d, long e);
extern "C" void* fn_802CC540(void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void* __ct__17K3D_PArticleModelFv(void* p);
K3D_PArticleModel* K3D_PArticleModel::p_Callback_LoadParticleModel(LOA_tt_Ref* ref) {
    K3D_PArticleModel* m;
    unsigned long sz;
    char* p = (char*)fn_8003101C(*(void**)ref, ref, &sz, 0, 0, -1);
    if (p == 0) return 0;
    unsigned long* q = (unsigned long*)fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx;
    if (q != 0) idx = *(unsigned long*)((char*)q + *(unsigned long*)(heap + 0x388) * 4);
    else idx = 0;
    unsigned long flags = *(unsigned long*)(heap + idx * 0x2C + 0x3C);
    m = (K3D_PArticleModel*)fn_800400DC(heap, 0x4D4, flags);
    if (m) m = (K3D_PArticleModel*)__ct__17K3D_PArticleModelFv(m);
    if (sz >= 4) m->pc_LoadFromBuffer(p, *(BIG_S**)ref);
    return m;
}

// K3D_PArticleModel::AfterLoading
// NONMATCHING: 99.6% one instruction of scheduling
void K3D_PArticleModel::AfterLoading(BIG_S* b) {
    if (m0) fn_8022B144(m0, b, 0);
    if (m4) fn_8027D944(lbl_8054E178 + 0x498, b);
}

// --- K3D_TRG render path ----------------------------------------------------------------------------

extern "C" K3D_material* fn_8022AAD8(K3D_material* mat, unsigned long i, unsigned long id, K3D_VisualInstance* vi);

// K3D_renderer: vptr at 0, the mask word at +0x14 (read by K3D_TRG::DrawElements)
class K3D_renderer {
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
    virtual void vf9();                     // +0x2C
    virtual void vf10();                    // +0x30
    virtual void vf11(unsigned long i);     // +0x34
    char p4[0x14 - 4];
    unsigned long w14;                      // +0x14
};

// K3D_TRG: +0x20 vertex-buffer data (TRG_p_VBdata), +0x48 vertex format, +0x1CC index block (+0x8 data,
// +0xC pointer to a slot), +0x1D0 element table, +0x1D4 lock mode byte, +0x1DC element count, +0x1E0..+0x1F0
// derived sizes, +0x1F8 mode, +0x1FC flag, +0x200 mode-data pointer.
struct TRG_p_VBdata {
    unsigned long d00, d04, d08, d0C, d10;  // +0x00 .. +0x10 (lock output / vertex buffer pointers)
    unsigned long n14;                      // +0x14 size
    unsigned long n18;                      // +0x18
    unsigned long n1C;                      // +0x1C flags (low 2 bits kept)
    void* p20;                              // +0x20 lock owner (0 = free)
    char p24[4];
    char* d28;                              // +0x28 data
    unsigned long n2C;                      // +0x2C offset
    unsigned long n30;                      // +0x30 flush size
};
struct K3D_VertexBuffer_S;
struct K3D_VertexBuffer;
class K3D_VertexBufferManager_WII {
public:
    void LockStorage(unsigned long size, unsigned long off, K3D_VertexBuffer* vb, void** out, bool lock);
};

extern "C" void DCStoreRangeNoSync(void* p, unsigned long n);
extern "C" void DCFlushRangeNoSync(void* p, unsigned long n);

class K3D_TRG {
public:
    virtual void vf0(unsigned long del);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();                     // +0x20 (UpdateVertexFormat)
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();

    int SetGeometry(K3D_VisualInstance* vi, K3D_VertexFormat* f);
    void Render(K3D_VisualInstance* vi);
    void DrawElements(K3D_VisualInstance* vi, K3D_material* mat, K3D_renderer* rnd);
    void SetIndexInfo(unsigned long a, unsigned long idx);
    void SetVertexBufferInfo();
    int LockVertexBuffer(K3D_VertexBuffer_S* vbuf, TRG_p_VBdata* out);

    char p4[0x20 - 4];
    TRG_p_VBdata* vb20;                     // +0x20
    char p24[0x48 - 0x24];
    K3D_VertexFormat* vf48;                 // +0x48
    char p4C[0x1CC - 0x4C];
    char* p1CC;                             // +0x1CC
    void** tbl1D0;                          // +0x1D0
    unsigned char b1D4;                     // +0x1D4 lock mode
    char p1D5[0x1DC - 0x1D5];
    unsigned long n1DC;                     // +0x1DC
    unsigned long m1E0;                     // +0x1E0
    unsigned long m1E4;                     // +0x1E4
    unsigned long m1E8;                     // +0x1E8
    unsigned long m1EC;                     // +0x1EC
    unsigned long m1F0;                     // +0x1F0
    char p1F4[0x1F8 - 0x1F4];
    unsigned long m1F8;                     // +0x1F8
    unsigned long m1FC;                     // +0x1FC
    char* p200;                             // +0x200
};

// K3D_TRG::Render
// NONMATCHING: 98.8% root reloads around SetGeometry
void K3D_TRG::Render(K3D_VisualInstance* vi) {
    R_U32(0x454) = vi->w0C0;
    R_U32(0x42C) = vi->w0BC;
    R_PV(0x440) = (char*)vi + 0x28;
    R_U32(0x418) = vi->w0C4;
    if (m1F8 == 4) {
        if (*(unsigned long*)p200 != 0) return;
    }
    ((K3D_S*)lbl_8054E178)->SetWorldMatrix((const MTH_tt_TrMatrix*)((char*)vi + 0x28));
    if (vf48 == 0) vf6();
    if (vi && vi->w148 == 0) vi = 0;
    R_PV(0x430) = vi;
    K3D_VisualInstance* cur = (K3D_VisualInstance*)R_PV(0x430);
    R_U32(0x428) = cur ? cur->bCC : 0;
    R_U32(0x41C) &= 0xF3F9F7E3UL;
    K3D_VertexFormat* f = vi ? (K3D_VertexFormat*)vi->w148 : vf48;
    if (SetGeometry(vi, vf48)) {
        *(K3D_VertexFormat**)(lbl_8054E178 + 0x19E5C) = f;
        R_U32(0x420) = R_U32(0x424);
        ((K3D_renderer*)R_PV(0x104))->vf9();
        DrawElements(vi, (K3D_material*)R_PV(0x454), (K3D_renderer*)R_PV(0x104));
        ((K3D_renderer*)R_PV(0x104))->vf10();
    }
    R_PV(0x430) = 0;
}

// K3D_TRG::DrawElements
// NONMATCHING: 90.4% loop register allocation and table-index test
void K3D_TRG::DrawElements(K3D_VisualInstance* vi, K3D_material* mat, K3D_renderer* rnd) {
    if (mat == 0 || mat->n2 == 0) return;
    unsigned long i = 0;
    unsigned long off = 0;
    void** e = tbl1D0;
    void** end = (void**)((char*)tbl1D0 + n1DC * 4);
    for (; e < end; e++, i++, off += 0x10) {
        K3D_material* s = fn_8022AAD8(mat, i, ((unsigned short*)e)[1], vi);
        if (s == 0) continue;
        if ((s->m18 & rnd->w14) == 0) continue;
        char* tbl = *(char**)(*(char**)(lbl_8054E178 + 0x410) + 0x8);
        if (((unsigned short*)(tbl + off))[3] == 0) continue;
        rnd->vf11(i);
    }
}

// K3D_TRG::SetIndexInfo
void K3D_TRG::SetIndexInfo(unsigned long a, unsigned long idx) {
    char* data = *(char**)(p1CC + 0x8);
    *(unsigned short*)(data + idx * 0x10 + 0x6) = (unsigned short)m1E8;
    *(unsigned short*)(data + idx * 0x10 + 0x4) = (unsigned short)a;
    **(unsigned long**)(*(char**)(p1CC + 0xC)) = m1E0;
}

// K3D_TRG::LockVertexBuffer (mode 2 and 3 lock through the buffer manager, mode 1 takes the TRG buffer)
// NONMATCHING: 88.6% register use and the busy-flag materialisation
int K3D_TRG::LockVertexBuffer(K3D_VertexBuffer_S* vbuf_, TRG_p_VBdata* out) {
    TRG_p_VBdata* vbuf = (TRG_p_VBdata*)vbuf_;
    unsigned long size = 0;
    unsigned char mode = b1D4;
    if (mode != 3) {
        if (vb20 == 0) return 0;
        char* mgr = R_PTR(0x8E0);
        unsigned long m0 = *(unsigned long*)mgr;
        unsigned long busy = 0;
        if (vb20->p20 == 0) busy = (m0 & 0xFFFFFF) == (vb20->n1C & 0x3FFFFFFF);
        if (busy) return 0;
    }
    if (mode == 2 || mode == 3) size = m1E0 * 0x24;
    if (mode == 2) {
        TRG_p_VBdata* v = vb20;
        ((K3D_VertexBufferManager_WII*)R_PTR(0x8E0))->LockStorage(size, 0, (K3D_VertexBuffer*)v, (void**)out, false);
        vbuf = v;
    } else if (mode == 1) {
        char* mgr = R_PTR(0x8E0);
        vbuf = vb20;
        out->d00 = (unsigned long)vb20->d28;
        vb20->n2C = 0;
        vb20->n30 = vb20->n14;
        vb20->n1C = (vb20->n1C & ~3UL) | (*(unsigned long*)mgr & 0xFFFFFF);
        vb20->p20 = 0;
    } else if (mode == 3) {
        ((K3D_VertexBufferManager_WII*)R_PTR(0x8E0))->LockStorage(size, 0, (K3D_VertexBuffer*)vbuf, (void**)out, true);
    } else {
        return 0;
    }
    vbuf->d10 = m1E0 * 12;
    vbuf->d08 = vbuf->d10 + m1E0 * 12;
    vbuf->d00 = vbuf->d08 + (m1E0 << 2);
    out->d0C = out->d00 + vbuf->d10;
    out->d08 = out->d00 + vbuf->d08;
    out->d04 = out->d00 + vbuf->d00;
    return 1;
}

// fn_80261308: K3D_TRG::UnLockVertexBuffer (mode 1 flushes the locked range, 2 and 3 store the range)
extern "C" void fn_80261308(K3D_TRG* self, TRG_p_VBdata* vb) {
    int mode = self->b1D4;
    switch (mode) {
    case 2: {
        TRG_p_VBdata* v = self->vb20;
        char* mgr = R_PTR(0x8E0);
        DCStoreRangeNoSync(v->d28, v->n14);
        *(unsigned long*)(mgr + 0x1C) = 1;
        break;
    }
    case 1: {
        TRG_p_VBdata* v = self->vb20;
        *(unsigned long*)(R_PTR(0x8E0) + 0x1C) = 1;
        DCFlushRangeNoSync(v->d28 + v->n2C, v->n30);
        v->n30 = 0;
        break;
    }
    case 3: {
        char* mgr = R_PTR(0x8E0);
        DCStoreRangeNoSync(vb->d28, vb->n14);
        *(unsigned long*)(mgr + 0x1C) = 1;
        self->vb20 = vb;
        break;
    }
    }
}

// K3D_TRG::SetVertexBufferInfo (the mode at +0x1F8 picks how the buffer sizes are derived from +0x200)
// NONMATCHING: 75.9% logic verified block by block; register use and store order differ
void K3D_TRG::SetVertexBufferInfo() {
    m1E0 = 0;
    n1DC = 1;
    m1E8 = 0;
    m1EC = 0;
    switch (m1F8) {
    case 1: {
        char* d = p200;
        m1E4 = *(unsigned long*)(d + 0xC) * 4;
        m1F0 = *(unsigned long*)(d + 0xC) * 6;
        m1E0 = *(unsigned long*)(d + 0x14) * 4;
        m1EC = *(unsigned long*)(d + 0x14) * 2;
        m1FC = 0;
        m1E8 = m1EC * 3;
        break;
    }
    case 2: {
        char* d = p200;
        unsigned long c = *(unsigned long*)(d + 0x34);
        unsigned long t = c * 4;
        m1E4 = t;
        m1E0 = t;
        m1F0 = c * 6;
        m1EC = c * 6;
        m1FC = 1;
        break;
    }
    case 3: {
        char* d = p200;
        unsigned long a = *(unsigned long*)(d + 0x70) * *(unsigned long*)(d + 0x80);
        m1E4 = a;
        m1E0 = a;
        m1F0 = *(unsigned long*)(d + 0x80) * (*(unsigned long*)(d + 0x78) * 6);
        m1EC = *(unsigned long*)(d + 0x80) * (*(unsigned long*)(d + 0x78) * 2);
        m1FC = 1;
        break;
    }
    case 4: {
        char* d = p200;
        unsigned long sh = 1UL << *(unsigned long*)(d + 0x30);
        m1E0 = sh * 2 * 4;
        m1E4 = m1E0 * *(unsigned long*)(d + 0x8);
        m1EC = (sh - 1) * 8;
        m1FC = 1;
        m1F0 = *(unsigned long*)(d + 0x8) * (m1EC * 3);
        break;
    }
    }
}

// --- Skidmarks segment frame ------------------------------------------------------------------------

extern "C" void MTH_Matrix44SetIdentity__FP15MTH_tt_Matrix44(MTH_tt_Matrix44* m);
extern "C" void MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80033584(void* d, const void* s);
extern "C" void fn_8003A7FC(void* d, const void* s);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);

struct TRG_tt_Skid_Link_ {
    MTH_tt_Vector3 p00;                     // 0x00
    char p0C[0x18 - 0x0C];
    MTH_tt_Vector3 p18;                     // 0x18
    char p24[0x34 - 0x24];
    unsigned long a34;                      // 0x34 "use world up" flag
};

// Skidmarks_ComputeLink: identity, then row 2 = normalised a->b, row 1 = up, row 0 = row1 x row2
// NONMATCHING: 78.6% saved-register choice and normalise scheduling (280 vs 272 bytes)
void Skidmarks_ComputeLink(TRG_tt_Skid_Link_* a, TRG_tt_Skid_Link_* b, MTH_tt_Matrix44* out) {
    MTH_tt_Vector3 up;
    MTH_tt_Vector3 dir;
    MTH_Matrix44SetIdentity__FP15MTH_tt_Matrix44(out);
    fn_80010CE0(&dir, &b->p00, &a->p00);
    fn_80033584(&dir, &dir);
    MTH_tt_Vector3* r0 = (MTH_tt_Vector3*)out->m[0];
    MTH_tt_Vector3* r1 = (MTH_tt_Vector3*)out->m[1];
    MTH_tt_Vector3* r2 = (MTH_tt_Vector3*)out->m[2];
    if (a->a34 != 0) {
        fn_80017540(&up, 0.0f, 0.0f, 1.0f);
        fn_80033584(r2, &dir);
        fn_80033584(r1, &up);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(r0, r1, r2);
        fn_80033584(r0, r0);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(r1, r2, r0);
        fn_80033584(r1, r1);
        fn_8003A7FC(r2, r2);
    } else {
        fn_80033584(r2, &dir);
        fn_80033584(r1, &a->p18);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(r0, r1, r2);
        fn_80033584(r0, r0);
    }
}

// K3D_TRG::Skidmarks_FillVB (0x80261624, 2808 bytes): not attempted in this pass
