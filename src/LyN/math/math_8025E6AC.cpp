// K3D_PARticule (Reinit, Type, Render, DrawElements) and K3D_PArticleModel (Destroy, ClearParticleModel,
// DestroyPhaseContent, Reinit, SetAutoStopLoop/Count, SetNumPhase, patch_Convert*, pc_LoadFromBuffer, AfterLoading)
// and the K3D_TRG render path (vertex-buffer lock/unlock, skid marks) at 0x8025E6AC-0x8026211C. Packet D0290.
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
struct LOA_tt_Ref;
struct K3D_material {                       // only the offsets read here
    char p0[2];
    unsigned short n2;                      // +0x02
    K3D_material** arr4;                    // +0x04
    char p8[4];
    void* p0C;                              // +0x0C
    char p10[8];
    unsigned long m18;                      // +0x18
    static void* p_Callback_LoadMaterial(LOA_tt_Ref* ref);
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
    char* pc_LoadFromBuffer(char* buf, BIG_S* big);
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
// EQUIVALENT: runtime helper not yet named (fn_802A61DC = __cvt_fp2unsigned)
void K3D_PArticleModel::SetAutoStopLoop(float f) {
    float c = (float)m244;
    m64 = f;
    m68 = (unsigned long)((float)(double)f * c);
    if (0.0f != m64 && m68 < 1) m68 = 1;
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

// K3D_PArticleModel::pc_LoadFromBuffer (0x8025F4E8): reads the particle model from a BIG buffer (format
// versions 0..16, newer data is refused with FAT0013) and returns the advanced buffer pointer. Older versions
// get defaults or are converted (patch_ConvertOld*). Resources (visuals, material, curves) are requested from
// the loader with fn_800312A4 (id, slot, callback, big, 0): the curves of the model and of every phase.
struct MTH_tt_Box;
struct MTH_tt_Sphere;
struct MTH_tt_Cylinder;
struct PAR_tt_Phase {                       // 0xE4 bytes, table at K3D_PArticleModel+0x24C
    unsigned short h00;                     // +0x00
    unsigned short h02;                     // +0x02
    float f04;                              // +0x04
    float f08;                              // +0x08
    unsigned long col0C[8];                 // +0x0C colours (byte-swapped on load)
    unsigned long col2C[8];                 // +0x2C colours
    float f4C, f50, f54, f58, f5C, f60;     // +0x4C .. +0x60
    MTH_tt_Curve* cv64[22];                 // +0x64 .. +0xB8 curves
    unsigned short hBC[8];                  // +0xBC .. +0xCA
    unsigned short hCC;                     // +0xCC (not loaded)
    unsigned short hCE;                     // +0xCE
    unsigned short hD0;                     // +0xD0
    unsigned short hD2;                     // +0xD2 (version >= 14)
    MTH_tt_Curve* cvD4[4];                  // +0xD4 .. +0xE0 curves
};
struct PAR_ModelEntry {                     // 8 entries at K3D_PArticleModel+0x2B0
    unsigned long id;
    unsigned long data[16];
};
class K3D_visual {
public:
    static void* p_Callback_LoadVisual(LOA_tt_Ref* ref);
};
void* MTH_p_Callback_CurveLoad(LOA_tt_Ref* ref);
extern "C" void fn_8026EA58(LOA_tt_Ref* ref);
extern "C" unsigned long fn_8002CCDC(char** cur, long kind, long a, long b);   // read u32
extern "C" float fn_8002CE54(char** cur, long kind, long a);                    // read float
extern "C" unsigned char fn_8002C964(char** cur, long kind, long a);            // read u8
extern "C" unsigned short fn_8002CC1C(char** cur, long kind, long a);           // read u16
extern "C" long fn_8002CD98(char** cur, long kind, long a);                     // read s32
extern "C" void fn_8002CE84(void* dst, char** cur, long kind, long a);          // read vector
extern "C" void fn_8002DA90(void* dst, char** cur, unsigned long n, long kind, long a);   // read n words
extern "C" unsigned long fn_80026B40(unsigned long v);                          // 32-bit byte swap
extern "C" void fn_800312A4(unsigned long id, void* slot, void* (*cb)(LOA_tt_Ref*), BIG_S* big, long b);
extern "C" void fn_80083024(const char* fmt, ...);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
unsigned char* MTH_pu8_LoadBoxFromBuffer(MTH_tt_Box* b, unsigned char* cur);
unsigned char* MTH_pu8_LoadSphereFromBuffer(MTH_tt_Sphere* b, unsigned char* cur);
unsigned char* MTH_pu8_LoadCylinderFromBuffer(MTH_tt_Cylinder* b, unsigned char* cur);

#define RD_U32() fn_8002CCDC(&buf, 2, 0, 0)
#define RD_F() fn_8002CE54(&buf, 2, 0)
#define RD_U8() fn_8002C964(&buf, 2, 0)
#define RD_U16() fn_8002CC1C(&buf, 2, 0)
#define RD_VEC(o) fn_8002CE84(s + (o), &buf, 2, 0)
#define M_F(o) (*(float*)(s + (o)))
#define M_W(o) (*(unsigned long*)(s + (o)))
#define M_H(o) (*(unsigned short*)(s + (o)))
#define M_B(o) (*(unsigned char*)(s + (o)))
#define LD_RES(slot, cb, b) { unsigned long id_ = RD_U32(); if (id_ != 0) fn_800312A4(id_, (slot), (cb), (b), 0); }
#define LD_CURVE(slot) LD_RES(slot, MTH_p_Callback_CurveLoad, big)
#define PH (((PAR_tt_Phase*)m24C)[i])

// NONMATCHING: 99.9% logic verified; only the counter register of the first 4-word loop differs (r26 vs r24)
char* K3D_PArticleModel::pc_LoadFromBuffer(char* buf, BIG_S* big) {
    unsigned long i;
    char* s = (char*)this;
    unsigned long ver;
    ver = RD_U32();
    if (ver > 0x10) {
        fn_80083024("[K3D]FAT0013: Can't load ParticleModel $k%x, too recent for this LyN version (data version : %d, max supported : %d). \n", 0, ver, 0x10);
        return 0;
    }
    M_W(0x240) = RD_U32();
    buf = (char*)MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)(s + 0x1C), (unsigned char*)buf);
    m244 = RD_U32();
    mF4 = RD_F();
    mF8 = mF4;
    M_F(0x23C) = RD_F();
    M_W(0x144) = RD_U32();
    M_F(0x60) = RD_F();
    if (ver >= 2) {
        m64 = RD_F();
    } else {
        m68 = RD_U32();
        m64 = (float)m68;
        if (m244 != 0) m64 = m64 / (float)m244;
    }
    if (ver >= 3) M_F(0xEC) = RD_F();
    if (ver >= 12) {
        M_W(0x288) = RD_U32();
        M_W(0x28C) = RD_U32();
        M_W(0x280) = fn_80026B40(RD_U32());
    }
    if (ver >= 4) {
        M_W(0x290) = RD_U32();
        M_F(0x2A4) = RD_F();
    }
    M_F(0xFC) = RD_F();
    M_F(0x100) = RD_F();
    M_F(0x104) = RD_F();
    M_F(0x108) = RD_F();
    M_F(0x10C) = RD_F();
    M_F(0x110) = RD_F();
    if (ver >= 4) {
        M_F(0x114) = RD_F();
        M_F(0x118) = RD_F();
        M_F(0x11C) = RD_F();
        M_F(0x120) = RD_F();
    } else {
        M_F(0x114) = M_F(0x10C);
        M_F(0x118) = M_F(0x110);
        M_F(0x11C) = M_F(0x10C);
        M_F(0x120) = M_F(0x110);
    }
    M_F(0x124) = RD_F();
    M_F(0x128) = RD_F();
    if (ver >= 9) {
        M_F(0x1FC) = RD_F();
        M_F(0x200) = RD_F();
        M_F(0x204) = RD_F();
        M_F(0x208) = RD_F();
        M_F(0x20C) = RD_F();
        M_F(0x210) = RD_F();
        RD_VEC(0x214);
        RD_VEC(0x220);
        M_F(0x22C) = RD_F();
        M_F(0x230) = RD_F();
        M_F(0x234) = RD_F();
        M_F(0x238) = RD_F();
        M_F(0x178) = RD_F();
        M_W(0x4C) = RD_U32();
    }
    float scale = RD_F();
    RD_VEC(0x12C);
    RD_VEC(0x138);
    M_F(0x1A8) = RD_F();
    M_F(0x1AC) = RD_F();
    M_B(0x40) = RD_U8();
    patch_ConvertOldSpawnShapeType(M_B(0x40), (PAR_SHAPETYPE*)(s + 0x48), (PAR_ORIENTSHAPE*)(s + 0x44));
    M_W(0x50) = RD_U8();
    M_W(0x58) = RD_U8();
    if (ver < 5) patch_ConvertOldOrientationType(M_W(0x58), (PAR_ORIENTTYPE*)(s + 0x58), (PAR_TYPE*)(s + 0x54));
    if (ver >= 5) {
        M_W(0x54) = RD_U8();
        M_W(0x18) = RD_U32();
    }
    if (ver >= 2) M_B(0x148) = RD_U8();
    else M_B(0x148) = 0;
    M_W(0x170) = M_B(0x148) != 0;
    M_F(0x1B8) = RD_F();
    if (ver >= 2) {
        RD_VEC(0x1BC);
    } else {
        M_F(0x1BC) = RD_F();
        M_F(0x1C0) = RD_F();
        M_F(0x1C4) = 0.0f;
    }
    if (ver >= 13) M_F(0x1C8) = RD_F();
    M_F(0x270) = RD_F();
    if (ver >= 6) {
        M_F(0x274) = RD_F();
        M_F(0x278) = RD_F();
        M_W(0x27C) = RD_U32();
    }
    M_W(0x264) = RD_U32();
    M_F(0x268) = RD_F();
    M_F(0x26C) = RD_F();
    M_W(0x158) = RD_U32();
    M_W(0x14C) = RD_U32();
    M_F(0x150) = RD_F();
    M_W(0x174) = RD_U16();
    M_H(0x154) = RD_U16();
    if (ver >= 12) M_H(0x156) = RD_U16();
    M_F(0x15C) = RD_F();
    M_F(0x160) = RD_F();
    M_F(0x164) = RD_F();
    if (ver >= 2) {
        M_F(0x168) = RD_F();
        M_W(0x16C) = RD_U32();
    } else {
        M_F(0x168) = 0.1f;
        M_W(0x16C) = 0;
    }
    if (M_W(0x14C) < 2) M_W(0x14C) = 2;
    else if (M_W(0x14C) > 0xFF) M_W(0x14C) = 0xFF;
    if (ver >= 16) {
        M_F(0x17C) = RD_F();
        M_W(0x180) = RD_U32();
    }
    LD_RES(&m1B0, K3D_visual::p_Callback_LoadVisual, 0);
    M_W(0x1B4) = RD_U32();
    LD_RES(&m0, K3D_material::p_Callback_LoadMaterial, 0);
    LD_RES(&m14, K3D_visual::p_Callback_LoadVisual, 0);
    LD_CURVE(&cur[6]);
    LD_CURVE(&cur[7]);
    LD_CURVE(&cur[8]);
    LD_CURVE(&cur[0]);
    LD_CURVE(&cur[1]);
    LD_CURVE(&cur[5]);
    LD_CURVE(&cur[3]);
    LD_CURVE(&cur[4]);
    LD_CURVE(&cur[2]);
    LD_CURVE(&cur[9]);
    LD_CURVE(&cur[10]);
    LD_CURVE(&cur[11]);
    for (unsigned long i = 0; i < 4; i++) ((unsigned long*)(s + 0x70))[i] = RD_U32();
    M_W(0x6C) = RD_U32();
    for (unsigned long i = 0; i < 4; i++) ((unsigned long*)(s + 0x80))[i] = RD_U32();
    if (ver >= 1) {
        for (unsigned long i = 0; i < 4; i++) ((unsigned char*)(s + 0x90))[i] = RD_U8();
    } else {
        for (unsigned long i = 0; i < 4; i++) ((unsigned char*)(s + 0x90))[i] = 0;
    }
    switch (*(long*)(s + 0x48)) {
    case 0:
        RD_VEC(0x9C);
        break;
    case 1:
        buf = (char*)MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)(s + 0x9C), (unsigned char*)buf);
        memcpy(s + 0xC0, s + 0x9C, 0x24);
        M_F(0x98) = scale;
        M_F(0xCC) = M_F(0xA8) * scale;
        M_F(0xD0) = M_F(0xAC) * scale;
        M_F(0xD4) = M_F(0xB0) * scale;
        M_F(0xD8) = M_F(0xB4) * scale;
        M_F(0xDC) = M_F(0xB8) * scale;
        M_F(0xE0) = M_F(0xBC) * scale;
        break;
    case 2:
    case 3:
    case 4:
        buf = (char*)MTH_pu8_LoadSphereFromBuffer((MTH_tt_Sphere*)(s + 0x9C), (unsigned char*)buf);
        memcpy(s + 0xC0, s + 0x9C, 0x10);
        M_F(0xCC) = scale;
        break;
    case 5:
        buf = (char*)MTH_pu8_LoadCylinderFromBuffer((MTH_tt_Cylinder*)(s + 0x9C), (unsigned char*)buf);
        memcpy(s + 0xC0, s + 0x9C, 0x14);
        M_F(0xCC) = scale;
        break;
    }
    for (unsigned long i = 0; i < 8; i++) {
        unsigned long id = RD_U32();
        PAR_ModelEntry* e = (PAR_ModelEntry*)(s + 0x2B0) + i;
        e->id = id;
        fn_8002DA90(e->data, &buf, 0x10, 2, 0);
    }
    if (ver >= 10) {
        M_W(0x250) = RD_U32();
        M_F(0xE4) = RD_F();
        M_F(0xF0) = RD_F();
        M_W(0xE8) = RD_U32();
        M_W(0x5C) = RD_U8();
        RD_VEC(0x184);
        M_F(0x190) = RD_F();
        RD_VEC(0x194);
        M_F(0x1A0) = RD_F();
        M_F(0x1A4) = RD_F();
    }
    if (ver >= 7) {
        LD_RES(&m4, (void* (*)(LOA_tt_Ref*))fn_8026EA58, 0);
        M_W(0x8) = fn_8002CD98(&buf, 2, 0);
        M_F(0x10) = RD_F();
        M_W(0xC) = RD_U32();
    }
    if (ver >= 11) {
        M_W(0x254) = fn_80026B40(RD_U32());
        M_F(0x258) = RD_F();
        M_F(0x25C) = RD_F();
        M_F(0x260) = RD_F();
    }
    if (ver >= 8) {
        M_W(0x294) = RD_U32();
        M_W(0x298) = RD_U32();
        M_W(0x29C) = RD_U8();
        M_W(0x2A0) = RD_U8();
        M_H(0x2A8) = RD_U16();
        M_H(0x2AA) = RD_U16();
    }
    m248 = RD_U32();
    if (m248 != 0) SetNumPhase(m248, 1);
    for (i = 0; i < m248; i++) {
        PH.h00 = RD_U16();
        PH.h02 = RD_U16();
        PH.f04 = RD_F();
        PH.f08 = RD_F();
        for (unsigned long k = 0; k < 8; k++) {
            PH.col0C[k] = fn_80026B40(RD_U32());
            PH.col2C[k] = fn_80026B40(RD_U32());
        }
        LD_CURVE(&PH.cv64[3]);
        LD_CURVE(&PH.cv64[4]);
        PH.f4C = RD_F();
        PH.f50 = RD_F();
        PH.f58 = RD_F();
        PH.f5C = RD_F();
        if (ver >= 4) {
            PH.f54 = RD_F();
            PH.f60 = RD_F();
        } else if (*(long*)(s + 0x54) == 2) {
            PH.f54 = PH.f50 = PH.f4C;
            PH.f60 = PH.f5C = PH.f58;
        }
        LD_CURVE(&PH.cv64[0]);
        LD_CURVE(&PH.cv64[2]);
        LD_CURVE(&PH.cv64[1]);
        LD_CURVE(&PH.cv64[5]);
        LD_CURVE(&PH.cv64[6]);
        if (ver >= 5) LD_CURVE(&PH.cv64[7]);
        LD_CURVE(&PH.cv64[8]);
        LD_CURVE(&PH.cv64[9]);
        LD_CURVE(&PH.cv64[10]);
        LD_CURVE(&PH.cv64[11]);
        LD_CURVE(&PH.cv64[12]);
        LD_CURVE(&PH.cv64[13]);
        LD_CURVE(&PH.cv64[14]);
        LD_CURVE(&PH.cv64[15]);
        LD_CURVE(&PH.cv64[16]);
        LD_CURVE(&PH.cv64[17]);
        LD_CURVE(&PH.cv64[18]);
        LD_CURVE(&PH.cv64[19]);
        LD_CURVE(&PH.cv64[20]);
        LD_CURVE(&PH.cv64[21]);
        for (unsigned long k = 0; k < 4; k++) LD_CURVE(&PH.cvD4[k]);
        PH.hBC[0] = RD_U16();
        PH.hBC[1] = RD_U16();
        PH.hBC[2] = RD_U16();
        PH.hBC[3] = RD_U16();
        PH.hBC[4] = RD_U16();
        PH.hBC[5] = RD_U16();
        PH.hBC[6] = RD_U16();
        PH.hBC[7] = RD_U16();
        PH.hCE = RD_U16();
        PH.hD0 = RD_U16();
        if (ver >= 14) PH.hD2 = RD_U16();
    }
    if (ver > 14) M_B(0x4D0) = RD_U8();
    return buf;
}
#undef PH
#undef LD_CURVE
#undef LD_RES
#undef M_B
#undef M_H
#undef M_W
#undef M_F
#undef RD_VEC
#undef RD_U16
#undef RD_U8
#undef RD_F
#undef RD_U32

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
struct K3D_VertexBuffer_S {
    unsigned long d00, d04, d08, d0C, d10;  // +0x00 .. +0x10 (stream offsets: +0x0 uv, +0x8 colour, +0x10 normal)
    unsigned long n14;                      // +0x14 size
    unsigned long n18;                      // +0x18
    unsigned long n1C;                      // +0x1C flags (low 2 bits kept)
    void* p20;                              // +0x20 lock owner (0 = free)
    char p24[4];
    char* d28;                              // +0x28 data
    unsigned long n2C;                      // +0x2C offset
    unsigned long n30;                      // +0x30 flush size
};
struct TRG_p_VBdata {                       // lock output: base pointer and the stream pointers
    unsigned long d00, d04, d08, d0C;
};
struct K3D_VertexBuffer;
struct K3D_IndexBuffer;
class K3D_VertexBufferManager_WII {
public:
    void LockStorage(unsigned long size, unsigned long off, K3D_VertexBuffer* vb, void** out, bool lock);
    unsigned long u_LockIndexBufferShared(unsigned long count, unsigned long size, K3D_IndexBuffer* ib, void** out);
};

extern "C" void DCStoreRangeNoSync(void* p, unsigned long n);
extern "C" void DCFlushRangeNoSync(void* p, unsigned long n);

struct TRG_ModeData {                       // +0x200 (one view per mode, only the fields read here)
    char p0[8];
    unsigned long x08;                      // mode 4: count
    unsigned long x0C;                      // mode 1
    char p10[4];
    unsigned long x14;                      // mode 1
    char p18[0x30 - 0x18];
    unsigned long x30;                      // mode 4: shift
    unsigned long x34;                      // mode 2
    char p38[0x70 - 0x38];
    unsigned long x70;                      // mode 3
    char p74[4];
    unsigned long x78;                      // mode 3
    char p7C[4];
    unsigned long x80;                      // mode 3
};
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
    int Skidmarks_FillVB();
    int LockVertexBuffer(K3D_VertexBuffer_S* vbuf, TRG_p_VBdata* out);

    char p4[0x20 - 4];
    K3D_VertexBuffer_S* vb20;               // +0x20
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
    TRG_ModeData* p200;                     // +0x200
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
// The buffer is busy while it is unlocked (+0x20 == 0) but stamped with the manager's current frame (+0x1C low
// 30 bits): it was already filled this frame and the GPU may still read it.
// NONMATCHING: 99.6% logic verified; scratch registers of the busy test (r7/r6 vs r9/r7)
int K3D_TRG::LockVertexBuffer(K3D_VertexBuffer_S* vbuf, TRG_p_VBdata* out) {
    unsigned long size = 0;
    unsigned char mode = b1D4;
    if (mode != 3) {
        if (vb20 == 0) return 0;
        char* mgr = R_PTR(0x8E0);
        K3D_VertexBuffer_S* v = vb20;
        int busy;
        if (v == 0) busy = 0;
        else {
            unsigned long frame = *(unsigned long*)mgr;
            if (v->p20 != 0) busy = 0;
            else busy = (frame & 0xFFFFFF) == (v->n1C & 0x3FFFFFFF);
        }
        if (busy) return 0;
    }
    if (mode == 2 || mode == 3) size = m1E0 * 0x24;
    if (mode == 2) {
        vbuf = vb20;
        ((K3D_VertexBufferManager_WII*)R_PTR(0x8E0))->LockStorage(size, 0, (K3D_VertexBuffer*)vbuf, (void**)out, false);
    } else if (mode == 1) {
        char* mgr = R_PTR(0x8E0);
        vbuf = vb20;
        out->d00 = (unsigned long)vbuf->d28;
        vbuf->n2C = 0;
        vbuf->n30 = vbuf->n14;
        vbuf->n1C = (vbuf->n1C & 0xC0000000UL) | (*(unsigned long*)mgr & 0xFFFFFF);
        vbuf->p20 = 0;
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
extern "C" void fn_80261308(K3D_TRG* self, K3D_VertexBuffer_S* vb) {
    int mode = self->b1D4;
    switch (mode) {
    case 2: {
        K3D_VertexBuffer_S* v = self->vb20;
        char* mgr = R_PTR(0x8E0);
        DCStoreRangeNoSync(v->d28, v->n14);
        *(unsigned long*)(mgr + 0x1C) = 1;
        break;
    }
    case 1: {
        K3D_VertexBuffer_S* v = self->vb20;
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
// +0x1E0 vertex count, +0x1E4 total vertex count, +0x1E8/+0x1EC/+0x1F0 index counts, +0x1FC flag.
void K3D_TRG::SetVertexBufferInfo() {
    m1E0 = 0;
    n1DC = 1;
    m1E8 = 0;
    m1EC = 0;
    switch (m1F8) {
    case 1:
        m1E4 = p200->x0C * 4;
        m1F0 = p200->x0C * 6;
        m1E0 = p200->x14 * 4;
        m1EC = p200->x14 * 2;
        m1FC = 0;
        m1E8 = m1EC * 3;
        break;
    case 2:
        m1E4 = p200->x34 * 4;
        m1F0 = p200->x34 * 6;
        m1E0 = m1E4;
        m1EC = m1F0;
        m1FC = 1;
        break;
    case 3:
        m1E4 = p200->x70 * p200->x80;
        m1F0 = p200->x80 * (p200->x78 * 6);
        m1E0 = m1E4;
        m1EC = p200->x80 * (p200->x78 * 2);
        m1FC = 1;
        break;
    case 4: {
        unsigned long n = (1 << p200->x30) * 2;
        m1E0 = n * 4;
        m1E4 = m1E0 * p200->x08;
        m1EC = ((1 << p200->x30) - 1) * 8;
        m1F0 = p200->x08 * (m1EC * 3);
        m1FC = 1;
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
    MTH_tt_Vector3 p00;                     // 0x00 position
    char p0C[0x18 - 0x0C];
    MTH_tt_Vector3 p18;                     // 0x18 up (surface normal)
    MTH_tt_Vector3 p24;                     // 0x24 side direction
    float f30;                              // 0x30 half width
    unsigned long a34;                      // 0x34 "use world up" flag
    char p38[4];
    unsigned long x3C;                      // 0x3C flags (bit 3: segment drawn)
    float f40;                              // 0x40 travelled distance (v coordinate)
    unsigned long x44;                      // 0x44 colour
    unsigned long x48;                      // 0x48 index of the next link
    unsigned long x4C;                      // 0x4C state (1 = start of a new trail, 2 = end)
    char p50[4];
};

// Skidmarks_ComputeLink: identity, then row 2 = normalised a->b, row 1 = up, row 0 = row1 x row2
#define SK_ROW(mx, i) ((MTH_tt_Vector3*)(mx)->m[i])
void Skidmarks_ComputeLink(TRG_tt_Skid_Link_* a, TRG_tt_Skid_Link_* b, MTH_tt_Matrix44* out) {
    MTH_tt_Vector3 up;
    MTH_tt_Vector3 dir;
    MTH_Matrix44SetIdentity__FP15MTH_tt_Matrix44(out);
    fn_80010CE0(&dir, &b->p00, &a->p00);
    fn_80033584(&dir, &dir);
    if (a->a34 != 0) {
        fn_80017540(&up, 0.0f, 0.0f, 1.0f);
        fn_80033584(SK_ROW(out, 2), &dir);
        fn_80033584(SK_ROW(out, 1), &up);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(SK_ROW(out, 0), SK_ROW(out, 1), SK_ROW(out, 2));
        fn_80033584(SK_ROW(out, 0), SK_ROW(out, 0));
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(SK_ROW(out, 1), SK_ROW(out, 2), SK_ROW(out, 0));
        fn_80033584(SK_ROW(out, 1), SK_ROW(out, 1));
        fn_8003A7FC(SK_ROW(out, 2), SK_ROW(out, 2));
    } else {
        fn_80033584(SK_ROW(out, 2), &dir);
        fn_80033584(SK_ROW(out, 1), &a->p18);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(SK_ROW(out, 0), SK_ROW(out, 1), SK_ROW(out, 2));
        fn_80033584(SK_ROW(out, 0), SK_ROW(out, 0));
    }
}

// K3D_TRG::Skidmarks_FillVB: build the skid-mark strip. The links form a ring (+0x48 = next); with a full ring
// the walk starts at the first link of state 1. Every drawn segment adds 2 vertices (4 when a new trail starts),
// 2 triangles of indices (byte/short/long indices by the index-buffer element size), positions = link position
// +/- side * width, one normal per segment, the colour of the link and UVs by the uv mode at +0x84.
struct TRG_SkidData {                       // K3D_TRG+0x200 in mode 2 (skidmarks)
    unsigned long x00;                      // +0x00 frame from Skidmarks_ComputeLink
    char p04[4];
    float f08;                              // +0x08 uv length
    char p0C[0x34 - 0x0C];
    unsigned long x34;                      // +0x34 capacity
    unsigned long x38;                      // +0x38 links to draw
    unsigned long x3C;                      // +0x3C link count
    char p40[0x54 - 0x40];
    unsigned long x54;                      // +0x54 compute the normal from the trail direction
    char p58[0x84 - 0x58];
    unsigned long x84;                      // +0x84 uv mode (0 distance, 1 link index, 2 tiled)
    char p88[0x90 - 0x88];
    TRG_tt_Skid_Link_* links;               // +0x90
};
struct K3D_IndexBuffer {
    char p0[0xC];
    unsigned long elemSize;                 // +0x0C bytes per index
};
struct K3D_geometric_tt_UV_ {
    float u, v;
    K3D_geometric_tt_UV_& operator=(const K3D_geometric_tt_UV_& o);
};
extern "C" void fn_8024420C(K3D_VertexBuffer_S* vb);         // K3D_VertexBuffer_S constructor
extern "C" void fn_8003A7FC(void* d, const void* s);         // d = -s
extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float k);   // d = s * k
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern K3D_VertexBuffer_S lbl_804C1758;                      // static vertex buffer of Skidmarks_FillVB
extern signed char lbl_8054E0D8;                             // its construction guard
extern long lbl_8054E0DC;                                    // flip the triangle winding
#define SKD ((TRG_SkidData*)p200)
// vector copies through compiler-allocated paired-single registers (one or two; scheduled with the neighbours)
#define SK_VecCopy1(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s);     register float _a; asm { psq_l _a, 0(_s), 0, 0; psq_st _a, 0(_d), 0, 0; psq_l _a, 8(_s), 1, 0; psq_st _a, 8(_d), 1, 0 } }
#define SK_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s);     register float _a, _b; asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }

// NONMATCHING: 97.8% logic verified block by block; callee-saved register numbering (this/l/n) and one
// reload of the link count after the start search
int K3D_TRG::Skidmarks_FillVB() {
    MTH_tt_Matrix44 mtx;
    MTH_tt_Vector3 pos[4];
    K3D_geometric_tt_UV_ uv[4];
    MTH_tt_Vector3 side;
    MTH_tt_Vector3 nrm;
    MTH_tt_Vector3 curSide;
    MTH_tt_Vector3 nextSide;
    MTH_tt_Vector3 curPos;
    MTH_tt_Vector3 nextPos;
    TRG_p_VBdata vbd;
    MTH_tt_Vector3 dir;
    void* ip;
    int join;
    TRG_tt_Skid_Link_* l;
    unsigned long k;
    TRG_tt_Skid_Link_* n;
    if (!lbl_8054E0D8) {
        fn_8024420C(&lbl_804C1758);
        lbl_8054E0D8 = 1;
    }
    TRG_SkidData* d = SKD;
    unsigned long first = 0;
    unsigned long nIdx = 0;
    if (d->x3C == 0) return 0;
    if (d->x3C == d->x34) {
        for (unsigned long i = 0; i < d->x3C; i++) {
            if (SKD->links[i].x4C == 1) {
                first = i;
                break;
            }
        }
    }
    float step = 1.0f / (float)d->x3C;
    unsigned long nVtx = 0;
    TRG_tt_Skid_Link_* links = d->links;
    l = &links[first];
    for (k = 0; k < d->x3C - 1; k++) {
        n = &links[l->x48];
        if (n->x4C != 1) {
            nIdx += 2;
            nVtx += 2;
        }
        if (l->x4C == 1 && n->x4C == 2) nVtx += 2;
        l = n;
    }
    if (nIdx == 0) return 0;
    m1E0 = nVtx;
    m1EC = nIdx;
    n1DC = 1;
    m1E8 = nIdx * 3;
    if (!LockVertexBuffer(&lbl_804C1758, &vbd)) return 0;
    K3D_IndexBuffer* ib = **(K3D_IndexBuffer***)(p1CC + 0xC);
    SetIndexInfo(((K3D_VertexBufferManager_WII*)R_PTR(0x8E0))->u_LockIndexBufferShared(m1E8, m1E8 < 0x100 ? 1 : 2, ib, &ip), 0);
    unsigned long vi = 0;
    fn_80017540(&side, 0.0f, 0.0f, 0.0f);
    l = &SKD->links[first];
    for (k = 0; k < SKD->x3C - 1; k++) {
        n = &SKD->links[l->x48];
        if (n->x4C != 1) {
            if (lbl_8054E0DC == 0) {
                switch (ib->elemSize) {
                case 1:
                    ((unsigned char*)ip)[0] = (unsigned char)vi;
                    ((unsigned char*)ip)[1] = (unsigned char)(vi + 2);
                    ((unsigned char*)ip)[2] = (unsigned char)(vi + 3);
                    ((unsigned char*)ip)[3] = (unsigned char)(vi + 3);
                    ((unsigned char*)ip)[4] = (unsigned char)(vi + 1);
                    ((unsigned char*)ip)[5] = (unsigned char)vi;
                    ip = (unsigned char*)ip + 6;
                    break;
                case 2:
                    ((unsigned short*)ip)[0] = (unsigned short)vi;
                    ((unsigned short*)ip)[1] = (unsigned short)(vi + 2);
                    ((unsigned short*)ip)[2] = (unsigned short)(vi + 3);
                    ((unsigned short*)ip)[3] = (unsigned short)(vi + 3);
                    ((unsigned short*)ip)[4] = (unsigned short)(vi + 1);
                    ((unsigned short*)ip)[5] = (unsigned short)vi;
                    ip = (unsigned short*)ip + 6;
                    break;
                case 4:
                    ((unsigned long*)ip)[0] = vi;
                    ((unsigned long*)ip)[1] = vi + 2;
                    ((unsigned long*)ip)[2] = vi + 3;
                    ((unsigned long*)ip)[3] = vi + 3;
                    ((unsigned long*)ip)[4] = vi + 1;
                    ((unsigned long*)ip)[5] = vi;
                    ip = (unsigned long*)ip + 6;
                    break;
                }
            } else {
                switch (ib->elemSize) {
                case 1:
                    ((unsigned char*)ip)[0] = (unsigned char)vi;
                    ((unsigned char*)ip)[1] = (unsigned char)(vi + 2);
                    ((unsigned char*)ip)[2] = (unsigned char)(vi + 1);
                    ((unsigned char*)ip)[3] = (unsigned char)(vi + 1);
                    ((unsigned char*)ip)[4] = (unsigned char)(vi + 2);
                    ((unsigned char*)ip)[5] = (unsigned char)(vi + 3);
                    ip = (unsigned char*)ip + 6;
                    break;
                case 2:
                    ((unsigned short*)ip)[0] = (unsigned short)vi;
                    ((unsigned short*)ip)[1] = (unsigned short)(vi + 2);
                    ((unsigned short*)ip)[2] = (unsigned short)(vi + 1);
                    ((unsigned short*)ip)[3] = (unsigned short)(vi + 1);
                    ((unsigned short*)ip)[4] = (unsigned short)(vi + 2);
                    ((unsigned short*)ip)[5] = (unsigned short)(vi + 3);
                    ip = (unsigned short*)ip + 6;
                    break;
                case 4:
                    ((unsigned long*)ip)[0] = vi;
                    ((unsigned long*)ip)[1] = vi + 2;
                    ((unsigned long*)ip)[2] = vi + 1;
                    ((unsigned long*)ip)[3] = vi + 1;
                    ((unsigned long*)ip)[4] = vi + 2;
                    ((unsigned long*)ip)[5] = vi + 3;
                    ip = (unsigned long*)ip + 6;
                    break;
                }
            }
            vi += 2;
        }
        if (l->x4C == 2 && n->x4C == 1) vi += 2;
        l = &SKD->links[l->x48];
    }
    l = &SKD->links[first];
    join = 0;
    for (k = 0; k < SKD->x38 - 1; k++) {
        SK_VecCopy1(&curPos, &l->p00);
        if (!(l->x3C & 8)) {
            l = &SKD->links[l->x48];
            continue;
        }
        n = &SKD->links[l->x48];
        if (n->x4C == 1) {
            l = n;
            continue;
        }
        if (l->x4C == 1 && n->x4C == 2) join = 1;
        if (SKD->x00 != 0) {
            Skidmarks_ComputeLink(l, n, &mtx);
            fn_8003A7FC(&side, &mtx);
            SK_VecCopy(&nrm, (MTH_tt_Vector3*)mtx.m[1]);
            SK_VecCopy(&curSide, &side);
            fn_80015FD4(&curSide, &curSide, l->f30);
            SK_VecCopy(&nextSide, &curSide);
        } else {
            SK_VecCopy1(&side, &l->p24);
            fn_80015FD4(&curSide, &l->p24, l->f30);
            fn_80015FD4(&nextSide, &n->p24, n->f30);
            if (SKD->x54 != 0) {
                fn_80010CE0(&dir, &l->p00, &n->p00);
                fn_80033584(&dir, &dir);
                MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&nrm, &dir, &l->p24);
                fn_80033584(&nrm, &nrm);
            } else {
                SK_VecCopy1(&nrm, &l->p18);
            }
        }
        SK_VecCopy1(&nextPos, &n->p00);
        if (join) {
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&pos[0], &curPos, &curSide);
            fn_80010CE0(&pos[1], &curPos, &curSide);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&pos[2], &nextPos, &nextSide);
            fn_80010CE0(&pos[3], &nextPos, &nextSide);
            switch (SKD->x84) {
            case 0:
                uv[0].u = 1.0f;
                uv[0].v = l->f40 / SKD->f08;
                uv[1].u = 0.0f;
                uv[1].v = l->f40 / SKD->f08;
                uv[2].u = 1.0f;
                uv[2].v = n->f40 / SKD->f08;
                uv[3].u = 0.0f;
                uv[3].v = n->f40 / SKD->f08;
                break;
            case 1:
                uv[0].u = 1.0f;
                uv[0].v = (float)k * step;
                uv[1].u = 0.0f;
                uv[1].v = (float)k * step;
                uv[2].u = 1.0f;
                uv[2].v = (float)(k + 1) * step;
                uv[3].u = 0.0f;
                uv[3].v = (float)(k + 1) * step;
                break;
            case 2:
                uv[0].u = 1.0f;
                uv[0].v = 0.0f;
                uv[1].u = 0.0f;
                uv[1].v = 0.0f;
                uv[2].u = 1.0f;
                uv[2].v = 1.0f;
                uv[3].u = 0.0f;
                uv[3].v = 1.0f;
                break;
            }
            unsigned long col = l->x44;
            join = 0;
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d00, &pos[0]);
            ((K3D_geometric_tt_UV_*)vbd.d04)[0] = uv[0];
            ((unsigned long*)vbd.d08)[0] = col;
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d0C, &nrm);
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d00 + 1, &pos[1]);
            ((K3D_geometric_tt_UV_*)vbd.d04)[1] = uv[1];
            ((unsigned long*)vbd.d08)[1] = col;
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d0C + 1, &nrm);
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d00 + 2, &pos[2]);
            ((K3D_geometric_tt_UV_*)vbd.d04)[2] = uv[2];
            ((unsigned long*)vbd.d08)[2] = col;
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d0C + 2, &nrm);
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d00 + 3, &pos[3]);
            ((K3D_geometric_tt_UV_*)vbd.d04)[3] = uv[3];
            ((unsigned long*)vbd.d08)[3] = col;
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d0C + 3, &nrm);
            vbd.d00 += 4 * sizeof(MTH_tt_Vector3);
            vbd.d04 += 4 * sizeof(K3D_geometric_tt_UV_);
            vbd.d08 += 4 * sizeof(unsigned long);
            vbd.d0C += 4 * sizeof(MTH_tt_Vector3);
        } else {
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&pos[0], &nextPos, &nextSide);
            fn_80010CE0(&pos[1], &nextPos, &nextSide);
            switch (SKD->x84) {
            case 0:
                uv[0].u = 1.0f;
                uv[0].v = n->f40 / SKD->f08;
                uv[1].u = 0.0f;
                uv[1].v = n->f40 / SKD->f08;
                break;
            case 1:
                uv[0].u = 1.0f;
                uv[1].u = 0.0f;
                uv[0].v = (float)(k + 1) * step;
                uv[1].v = (float)(k + 1) * step;
                break;
            case 2:
                uv[0].u = 1.0f;
                uv[0].v = (float)(k + 1);
                uv[1].u = 0.0f;
                uv[1].v = (float)(k + 1);
                break;
            }
            unsigned long col = n->x44;
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d00, &pos[0]);
            ((K3D_geometric_tt_UV_*)vbd.d04)[0] = uv[0];
            ((unsigned long*)vbd.d08)[0] = col;
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d0C, &nrm);
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d00 + 1, &pos[1]);
            ((K3D_geometric_tt_UV_*)vbd.d04)[1] = uv[1];
            ((unsigned long*)vbd.d08)[1] = col;
            SK_VecCopy1((MTH_tt_Vector3*)vbd.d0C + 1, &nrm);
            vbd.d00 += 2 * sizeof(MTH_tt_Vector3);
            vbd.d04 += 2 * sizeof(K3D_geometric_tt_UV_);
            vbd.d08 += 2 * sizeof(unsigned long);
            vbd.d0C += 2 * sizeof(MTH_tt_Vector3);
        }
        l = &SKD->links[l->x48];
    }
    fn_80261308(this, &lbl_804C1758);
    return 1;
}
#undef SKD
