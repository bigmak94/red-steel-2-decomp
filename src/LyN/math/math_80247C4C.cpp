// K3D vegetation (LyN engine) 0x80247C4C-0x8024A960 (packet D0281): K3D_VegUnit and K3D_veg methods, the vg
// generator loader and the vertex colour packing helper. K3D_VegUnit is 0x144 bytes; K3D_veg is 0x2D0+ bytes
// and keeps its K3D_visual at +0x23C.
#include "LyN/lyn.h"

struct K3D_VisualInstance;
struct K3D_VertexFormat;
struct K3D_VertexFormatManager;
struct BV_BoundingVolume;
struct BIG_S;
struct LOA_tt_Ref;
struct MTH_tt_TrMatrix;
enum GOM_Type { GOM_TYPE_VALUE_9 = 9 };

extern char lbl_804A807C[0x480];                           // K3D heap
extern void* lbl_8054E178;                                 // K3D render root (class K3D)
extern char lbl_804C1A18[0xF8];

extern "C" void fn_8022AC14(void* mat);
extern "C" void fn_8022ABB4(void* mat);
extern "C" void fn_8022B144(void* mat, void* big, long a);
extern "C" void fn_80276D50(void* buf);
extern "C" void fn_802762D4(void* buf);
extern "C" void fn_80275464(void* heap, void* p);
extern "C" void fn_8024AA58(void* dst, void* src);         // vg generator copy
extern "C" long fn_80249A1C(void* buf, unsigned long n);   // point buffer resize (returns ok)
extern "C" void fn_802499DC(void* buf, unsigned long n);   // point buffer set count
extern "C" void fn_80249534(void* self, void* geom, void* buf, long a3, long a4, void (*cb)(), long a6, long a7);
extern "C" float fn_80016250(float x);                   // fabs
extern "C" long fn_8025119C(void* geom, unsigned long key);
extern "C" void fn_802498D8(unsigned long* out, float* v);
extern "C" void fn_80245C48(void* veg);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" unsigned long fn_8002CCDC(unsigned char** cur, long kind, long a, long b);
extern "C" unsigned char fn_8002C964(unsigned char** cur, long kind, long flags);
extern "C" unsigned short fn_8002CC1C(unsigned char** cur, long kind, long a);
extern "C" float fn_8002CE54(unsigned char** cur, long kind, long a);
extern "C" void fn_8002CE84(MTH_tt_Vector3* dst, unsigned char** cur, long kind, long a);
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(), void* a, void* b);
extern "C" unsigned char* fn_8024A7D0(void* gen, unsigned char* cur);
extern "C" void* fn_8024A918(void* gen);
extern "C" void* memset_generic(void* p, long c, unsigned long n);
void LOA_AddRefToAddress(void* p, long n);
extern "C" unsigned long fn_802A61DC(float f);            // float -> unsigned (runtime helper)
extern "C" void fn_80249A9C(void* self, void* geom, void* buf, long a3, long a4, void (*cb)(), long a6, long a7);
extern "C" void fn_80252870(void* geom, void* a);

extern "C" void* fn_80040290(void* heap, unsigned long size);       // temporary heap alloc
extern "C" void fn_80040488(void* heap, void* p);                     // temporary heap free
extern "C" float fn_800D65D8(float x);                                // 1 / x (0 for 0)
extern "C" void fn_80015FD4(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src, float k);   // dst = src * k
extern "C" void fn_80010CE0(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);  // a - b
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, float k);
void MTH_Vec3AddScale(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float k);

// float max through fsel (both operands are evaluated twice, as in the target)
#define VEG_MAX(a, b) ((float)__fsel((a) - (b), (a), (b)))
// 12-byte copy that loads both halves before storing them
#define VEG_M_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b; register float _a; \
    asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }

// K3D_geometric triangles (0x0C) and element groups (0x18), seen from the vegetation scatter
struct VegTri_ {
    unsigned short i[3];                  // +0x00 vertex indices
    unsigned short n;                     // +0x06 points scattered on this triangle
    float area;                           // +0x08
};
struct VegElem_ {
    unsigned long count;                  // +0x00 triangle count
    char p4[4];
    VegTri_* tris;                        // +0x08
    MTH_tt_Vector3* nrm;                  // +0x0C face normals
    char p10[8];
};
struct VegGeo_ {
    char p0[0x20];
    unsigned long flags;                  // +0x20 (0x80000: triangle areas computed)
    unsigned long nverts;                 // +0x24
    char p28[0x20];
    char* recs48;                         // +0x48 vertex channel records (0x14 each, data at +0x0C)
    char p4c[0x10];
    unsigned long nelems;                 // +0x5C
    VegElem_* elems;                      // +0x60
};
// scattered point (0x1C bytes)
struct VegPoint_ {
    MTH_tt_Vector3 pos;                   // +0x00
    unsigned long nrm;                    // +0x0C packed normal
    unsigned short w10;                   // +0x10
    unsigned char b12;                    // +0x12 (low byte of the x bits: a per-point pseudo-random value)
    unsigned char alpha;                  // +0x13
    unsigned long c14;                    // +0x14 colour channel 1
    unsigned long c18;                    // +0x18 colour channel 2
};
// barycentric coordinate table (4096 entries of 16 bytes)
struct VegBary_ {
    MTH_tt_Vector3 v;
    float pad;
};
extern VegBary_ lbl_8045FF20[];

// point buffer: +0 ptr, +4 count, +8 capacity (points are 0x1C bytes)
struct VegBuf {
    void* ptr;
    unsigned long count;
    unsigned long cap;
};

// vg generator (0xB8 bytes), embedded at K3D_VegUnit+0x24
struct K3D_VegGen {
    unsigned long w0, w4, w8;             // +0x00..+0x08
    unsigned char b0C, b0D, b0E, b0F;     // +0x0C..+0x0F
    float f10;                            // +0x10
    unsigned long w14, w18;               // +0x14, +0x18
    unsigned char arr[0x90];              // +0x1C..+0xAB
    VegBuf buf;                           // +0xAC..+0xB7
};

struct K3D_matSub {
    char p[0x18];
    unsigned long m18;                    // +0x18 render mask
};

struct K3D_matTable {
    char p0[2];
    unsigned short n2;                    // +0x02 entry count
    K3D_matSub** t4;                      // +0x04 table
    char p8[4];
    void* p0c;                            // +0x0C (non-null: fn_8022AC14 on use)
};

struct K3D_material {
    static void p_Callback_LoadMaterial(LOA_tt_Ref* ref);
};

class K3D_geometric {
public:
    void* pt_GetVertexNormals();
    void* po_GetGOM(GOM_Type t, unsigned long flags);
    long AllocFaceNormals();
    void ComputeFaceNormals();
};

class GOM_vgizmo {
public:
    void GetCurrentBuffer(K3D_VisualInstance* vi, MTH_tt_TrMatrix* m, MTH_tt_Vector3** a, MTH_tt_Vector3** b, MTH_tt_Vector3** c);
};

class K3D {
public:
    void LIG_InitLights();
    void LIG_InitColors(unsigned long c);
};

class K3D_VertexFormatManager {
public:
    void SetVertexFormat(K3D_VertexFormat** a, K3D_VertexFormat* b);
};

class BV_BoundingVolume {
public:
    void Release();
};

// 0x90-byte transformation matrix (MTH_tt_TrMatrix); +0x88 is used as a height by DrawVeg
struct VegMatrix_ {
    char d[0x88];
    float h88;
    char p8c[4];
};

class K3D_VisualInstance {
public:
    char p0[0x28];
    VegMatrix_ m28;                        // +0x28 matrix
    void ForceUseFirstRLI();
    void Duplicate(const K3D_VisualInstance& o);
    void UpdateInternalDrawMask();
    void ForceUseNoRLI();
    void SetOneRLI(long v);
};

class K3D_GraphicInstance {
public:
    void SetBV(BV_BoundingVolume* bv);
    void SetMatrix(const MTH_tt_TrMatrix& m);
};

class K3D_S {
public:
    void SetWorldMatrix(const MTH_tt_TrMatrix* m);
};

// point-block pool (lbl_8054DF60): block pointers, count, capacity, objects per block, object size / alignment
struct K3D_VisPool {
    void** table;
    unsigned long count;
    unsigned long cap;
    unsigned long perBlock;
    unsigned long align;
};

// K3D_visual: slot k is at vtable offset 8 + 4k (slot 1 = +0x0C, 9 = +0x2C, 12 = +0x38, 13 = +0x3C)
class K3D_visual {
public:
    virtual void s0();
    virtual void s1(void* vi);
    virtual void* s2(unsigned long a);
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9(void* vi, unsigned long flag);
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void* s13(unsigned long a);
    static void p_Callback_LoadVisual(LOA_tt_Ref* ref);
};

// K3D_VegUnit: 0x144 bytes
class K3D_VegUnit {
public:
    void* p0;                              // +0x00
    void* p4;                              // +0x04 (buffer object for fn_80276D50 / fn_802762D4)
    struct { unsigned short a; unsigned short b; } e[4];   // +0x08..+0x17
    void* p18;                             // +0x18 K3D_visual
    char p1c[8];                           // +0x1C..+0x23
    K3D_VegGen gen;                        // +0x24..+0xDB (its buf is at +0xD0)
    unsigned long dc;                      // +0xDC
    unsigned long e0;                      // +0xE0 flags
    float e4, e8, ec, f0, f4, f8;          // +0xE4..+0xF8
    unsigned long fc;                      // +0xFC
    float fl[16];                          // +0x100..+0x13C
    unsigned long count;                   // +0x140

    void SetDefaultParameters();
    unsigned long GetRenderMask(K3D_material* mat);
    void vClearPoints();
    void Duplicate(K3D_VegUnit* dst);
    int bSetNumPoints(unsigned long n);
    void SetVegGeometry(K3D_VertexFormat* fmt);
};

struct VegVIHead_ {
    char p[0x10];
};

// K3D_veg: vtable slot k is at 8 + 4k (slot 6 = +0x20, slot 17 = +0x4C)
class K3D_veg {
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
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void* vf17(void* a, void* b);

    char p04[0x10];                        // +0x04..+0x13
    void* bv14;                            // +0x14
    char p18[0x8];                         // +0x18..+0x1F
    K3D_VegUnit* units;                    // +0x20
    unsigned long nunits;                  // +0x24
    void* fmt28;                           // +0x28
    VegVIHead_ vi2c;                       // +0x2C..+0x3B (start of the embedded K3D_VisualInstance)
    void* p3c;                             // +0x3C
    unsigned long h40;                     // +0x40
    char p44[8];                           // +0x44..+0x4B
    float f4c;                             // +0x4C
    char p50[4];                           // +0x50..+0x53
    VegMatrix_ m54;                        // +0x54..+0xE3 render matrix
    void* e4;                              // +0xE4 (self)
    void* e8;                              // +0xE8 (self)
    void* mat;                             // +0xEC (K3D_material)
    char pf0[9];                           // +0xF0..+0xF8
    unsigned char bf9;                     // +0xF9
    unsigned char bfa;                     // +0xFA
    char pfb[3];                           // +0xFB..+0xFD
    unsigned char bfe;                     // +0xFE
    char pff[0x75];                        // +0xFF..+0x173
    void* fmt174;                          // +0x174
    char p178[0x34];                       // +0x178..+0x1AB
    VegMatrix_ m1AC;                       // +0x1AC..+0x23B fade-shifted copy of the render matrix
    void* vis;                             // +0x23C (K3D_visual)
    unsigned long h240;                    // +0x240
    unsigned long h244;                    // +0x244
    float f248;                            // +0x248
    MTH_tt_Vector3 v24c;                   // +0x24C
    MTH_tt_Vector3 v258;                   // +0x258
    float f264, f268, f26c, f270, f274, f278, f27c, f280, f284, f288;   // +0x264..+0x288
    unsigned long i28c, i290, i294, i298;  // +0x28C..+0x29B
    char p29c[0x24];                       // +0x29C..+0x2BF
    unsigned long i2c0, i2c4, i2c8, i2cc;  // +0x2C0..+0x2CF

    void Duplicate(K3D_veg* dst);
    void Reinit(K3D_VisualInstance* vi);
    void InitVisualInstance();
    void CleanGeometricData();
    void* CleanIfOld(unsigned long a);
    unsigned long GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat);
    void LoadVegFromBuffer(unsigned long* buf, unsigned long version);
    void AfterLoading(BIG_S* b);
    void Render(K3D_VisualInstance* vi);
    void DrawVeg(K3D_VisualInstance* vi);
    void CreateUnits(unsigned long n);
    void UpdateVeg(unsigned long flag);
    void OnChangeRootVisual();
};

typedef void (*K3DVFn)(void* self, void* a, void* b, void* c, long d);
typedef void (*BvVFn)(void* self, void* a, void* b, void* c, void* d);

// ---- 0x80247C4C: K3D_VegUnit::SetDefaultParameters()
void K3D_VegUnit::SetDefaultParameters() {
    this->p18 = 0;
    this->dc = 0;
    this->e0 = 0x70000;
    this->e8 = 0.0f;
    this->fc = 0;
    this->e[0].a = 0;
    this->e[1].a = 0;
    this->e[2].a = 0;
    this->e[3].a = 0;
    this->fl[0] = 0.0f;
    this->fl[1] = 0.0f;
    this->fl[2] = 0.0f;
    this->fl[14] = 0.0f;
    this->fl[15] = 0.0f;
    this->e4 = 1.0f;
    this->ec = 1.0f;
    this->f0 = 1.0f;
    this->f4 = 1.0f;
    this->f8 = 1.0f;
    this->fl[11] = 0.0f;
    this->fl[12] = 0.0f;
    this->fl[13] = 0.0f;
    this->fl[3] = 0.0f;
    this->fl[7] = 0.0f;
    this->fl[5] = 0.0f;
    this->fl[9] = 0.0f;
    this->fl[4] = 1.0f;
    this->fl[8] = 1.0f;
    this->fl[6] = 1.0f;
    this->fl[10] = 1.0f;
}

// ---- 0x80247CD8: K3D_veg::GetRenderMask(K3D_VisualInstance*, K3D_material*); the material is this->mat
unsigned long K3D_veg::GetRenderMask(K3D_VisualInstance* vi, K3D_material* m) {
    K3D_matTable* mat = (K3D_matTable*)this->mat;
    if (mat == 0 || mat->n2 == 0) {
        return 0x2002;
    }
    if (mat->p0c != 0) {
        fn_8022AC14(mat);
    }
    unsigned long mask = 0x2002;
    for (unsigned long i = 0; i < this->nunits; i++) {
        mask |= this->units[i].GetRenderMask((K3D_material*)this->mat);
    }
    return mask;
}

// ---- 0x80247D70: K3D_VegUnit::GetRenderMask(K3D_material*): OR of the render masks of the 4 sub-materials
// (index clamped to the last one)
unsigned long K3D_VegUnit::GetRenderMask(K3D_material* m) {
    K3D_matTable* mat = (K3D_matTable*)m;
    unsigned long flags = this->e0;
    if ((flags & 0x20) == 0 || (flags & 0x3C0) == 0 || (flags & 0x70000) == 0) {
        return 0;
    }
    unsigned long mask = 0;
    for (int i = 0; i < 4; i++) {
        unsigned long idx = this->e[i].a;
        K3D_matSub* s;
        if (idx >= mat->n2) {
            s = mat->t4[mat->n2 - 1];
        } else {
            s = mat->t4[idx];
        }
        if (s != 0) {
            mask |= s->m18;
        }
    }
    return mask;
}

// ---- 0x80247E04: K3D_VegUnit::vClearPoints()
void K3D_VegUnit::vClearPoints() {
    this->count = 0;
    fn_80276D50(this->p4);
    if (*(unsigned short*)((char*)this->p4 + 0x10) != 0) {
        fn_802762D4(this->p4);
    }
    if (this->p0 != 0) {
        unsigned long* f = (unsigned long*)((char*)this->p0 + 0x1C);
        *f = (*f & 0xC0000000u) | 0x3FFFFFFFu;
    }
}

// ---- 0x80247E70: K3D_veg::Duplicate(K3D_veg* dst)
// bounding volume seen through its vtable (the vtable pointer is at +4; slot 0 = +0x08 clones it)
class VegBV_ {
public:
    unsigned long w0;
    virtual void* Clone();                                  // +0x08
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void Distance(VegMatrix_* m, MTH_tt_Vector3* camPos, float* out, unsigned long* aux);   // +0x1C
};

void K3D_veg::Duplicate(K3D_veg* dst) {
    dst->vis = this->vis;
    LOA_AddRefToAddress(this->vis, 1);
    if (this->vis != 0) {
        ((K3D_visual*)this->vis)->s9(&this->vi2c, 1);
    }
    ((K3D_VisualInstance*)&dst->vi2c)->Duplicate(*(K3D_VisualInstance*)&this->vi2c);
    dst->e4 = dst;
    dst->e8 = dst;
    LOA_AddRefToAddress(dst->mat, 1);
    dst->v24c = this->v24c;
    dst->v258 = this->v258;
    dst->f264 = this->f264;
    dst->f268 = this->f268;
    dst->f26c = this->f26c;
    dst->f270 = this->f270;
    dst->f274 = this->f274;
    dst->f278 = this->f278;
    dst->f27c = this->f27c;
    dst->f280 = this->f280;
    dst->f284 = this->f284;
    dst->i290 = this->i290;
    dst->i294 = this->i294;
    dst->i298 = this->i298;
    dst->h244 = this->h244;
    dst->h240 = 0;
    dst->f248 = this->f248;
    dst->i2c8 = 1;
    dst->CreateUnits(this->nunits);
    for (unsigned long i = 0; i < this->nunits; i++) {
        this->units[i].Duplicate(&dst->units[i]);
        if (dst->units[i].p18 != 0) {
            LOA_AddRefToAddress(dst->units[i].p18, 1);
            ((K3D_visual*)dst->units[i].p18)->s9(&dst->vi2c, 1);
        }
    }
    if (dst->bv14 != 0) {
        ((BV_BoundingVolume*)dst->bv14)->Release();
    }
    dst->bv14 = ((VegBV_*)this->bv14)->Clone();
    dst->OnChangeRootVisual();
    dst->InitVisualInstance();
}

// ---- 0x80248048: K3D_VegUnit::Duplicate(K3D_VegUnit* dst)
void K3D_VegUnit::Duplicate(K3D_VegUnit* dst) {
    for (int i = 0; i < 4; i++) {
        dst->e[i].a = this->e[i].a;
        dst->e[i].b = 0;
    }
    dst->dc = this->dc;
    dst->e0 = this->e0;
    dst->e4 = this->e4;
    dst->e8 = this->e8;
    dst->ec = this->ec;
    dst->f0 = this->f0;
    dst->f4 = this->f4;
    dst->f8 = this->f8;
    dst->fc = this->fc;
    dst->fl[0] = this->fl[0];
    dst->fl[1] = this->fl[1];
    dst->fl[2] = this->fl[2];
    dst->fl[3] = this->fl[3];
    dst->fl[4] = this->fl[4];
    dst->fl[5] = this->fl[5];
    dst->fl[6] = this->fl[6];
    dst->fl[7] = this->fl[7];
    dst->fl[8] = this->fl[8];
    dst->fl[9] = this->fl[9];
    dst->fl[10] = this->fl[10];
    dst->fl[11] = this->fl[11];
    dst->fl[12] = this->fl[12];
    dst->fl[13] = this->fl[13];
    dst->fl[14] = this->fl[14];
    dst->fl[15] = this->fl[15];
    fn_8024AA58(&dst->gen, &this->gen);
    dst->p18 = this->p18;
    dst->count = 0;
}

// ---- 0x8024818C: K3D_veg::Reinit(K3D_VisualInstance*)
void K3D_veg::Reinit(K3D_VisualInstance* vi) {
    if (*(void**)((char*)vi + 0xC0) != 0) {
        fn_8022ABB4(*(void**)((char*)vi + 0xC0));
    }
    for (unsigned long i = 0; i < this->nunits; i++) {
        K3D_visual* v = (K3D_visual*)this->units[i].p18;
        if (v != 0) {
            v->s1(vi);
        }
    }
    this->f248 = 0.0f;
    if (this->vis != 0) {
        ((K3D_visual*)this->vis)->s1(vi);
    }
}

// ---- 0x80248244: K3D_VegUnit::bSetNumPoints(unsigned long)
int K3D_VegUnit::bSetNumPoints(unsigned long n) {
    int r;
    if (this->count != n) {
        this->count = n;
        fn_80276D50(this->p4);
        if (*(unsigned short*)((char*)this->p4 + 0x10) != 0) {
            fn_802762D4(this->p4);
        }
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

// ---- 0x802482A4: K3D_veg::InitVisualInstance()
void K3D_veg::InitVisualInstance() {
    this->vf6();
    K3D_VertexFormatManager* mgr = (K3D_VertexFormatManager*)*(void**)((char*)lbl_8054E178 + 0x19E58);
    mgr->SetVertexFormat((K3D_VertexFormat**)&this->fmt174, (K3D_VertexFormat*)this->fmt28);
    ((K3D_VisualInstance*)&this->vi2c)->ForceUseFirstRLI();
    this->p3c = this->vf17(0, 0);
    ((K3D_GraphicInstance*)&this->vi2c)->SetBV((BV_BoundingVolume*)this->bv14);
}

// ---- 0x80248328: K3D_veg::CleanGeometricData()
void K3D_veg::CleanGeometricData() {
    if (this->vis != 0) {
        void* o = ((K3D_visual*)this->vis)->s2(0);
        if (o != 0) {
            ((K3D_visual*)o)->s12();
        }
    }
}

// ---- 0x8024837C: K3D_veg::CleanIfOld(unsigned long)
void* K3D_veg::CleanIfOld(unsigned long a) {
    void* r = 0;
    if (this->vis != 0) {
        void* o = ((K3D_visual*)this->vis)->s2(0);
        if (o != 0) {
            r = ((K3D_visual*)o)->s13(a);
        }
    }
    if (r != 0) {
        this->i2c8 = 1;
        for (unsigned long i = 0; i < this->nunits; i++) {
            this->units[i].vClearPoints();
            if (this->units[i].p0 != 0) {
                fn_80275464(*(void**)((char*)lbl_8054E178 + 0x8e0), this->units[i].p0);
                this->units[i].p0 = 0;
            }
        }
    }
    return r;
}

// ---- 0x80248458: K3D_veg::Type() (inferred name)
extern "C" long fn_80248458() {
    return 7;
}

// ---- 0x80248460: K3D_veg::LoadVegFromBuffer(unsigned long*, unsigned long)
void K3D_veg::LoadVegFromBuffer(unsigned long* buf, unsigned long version) {
    unsigned char* cur = (unsigned char*)buf;
    unsigned long i;
    unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
    this->CreateUnits(n);
    unsigned long mid = fn_8002CCDC(&cur, 2, 0, 0);
    if (mid != 0) {
        fn_800312A4(mid, &this->mat, (void (*)())&K3D_material::p_Callback_LoadMaterial, 0, 0);
    }
    for (i = 0; i < n; i++) {
        unsigned long kind = fn_8002CCDC(&cur, 2, 0, 0);
        unsigned long vid = fn_8002CCDC(&cur, 2, 0, 0);
        if (vid != 0) {
            fn_800312A4(vid, &this->units[i].p18, (void (*)())&K3D_visual::p_Callback_LoadVisual, 0, 0);
        }
        this->units[i].e0 = fn_8002CCDC(&cur, 2, 0, 0);
        if (kind < 9) {
            this->units[i].e0 |= 0x70000;
        }
        this->units[i].fl[0] = fn_8002CE54(&cur, 2, 0);
        if (kind > 4) {
            this->units[i].fl[1] = fn_8002CE54(&cur, 2, 0);
            this->units[i].fl[2] = fn_8002CE54(&cur, 2, 0);
        }
        this->units[i].e4 = fn_8002CE54(&cur, 2, 0);
        this->units[i].e8 = fn_8002CE54(&cur, 2, 0);
        if (kind < 8) {
            fn_8002CE54(&cur, 2, 0);
        }
        if (kind < 2) {
            fn_8002CE54(&cur, 2, 0);
            fn_8002CE54(&cur, 2, 0);
            MTH_tt_Vector3 tmp;
            fn_8002CE84(&tmp, &cur, 2, 0);
        }
        this->units[i].e[0].a = fn_8002CC1C(&cur, 2, 0);
        this->units[i].e[1].a = fn_8002CC1C(&cur, 2, 0);
        this->units[i].e[2].a = fn_8002CC1C(&cur, 2, 0);
        this->units[i].e[3].a = fn_8002CC1C(&cur, 2, 0);
        this->units[i].fc = fn_8002CCDC(&cur, 2, 0, 0);
        this->units[i].fc = fn_80026B40(this->units[i].fc);
        this->units[i].ec = 1.0f;
        this->units[i].f0 = 1.0f;
        this->units[i].f4 = 1.0f;
        this->units[i].f8 = 1.0f;
        if (kind != 0) {
            this->units[i].ec = fn_8002CE54(&cur, 2, 0);
            this->units[i].f0 = fn_8002CE54(&cur, 2, 0);
            this->units[i].f4 = fn_8002CE54(&cur, 2, 0);
            this->units[i].f8 = fn_8002CE54(&cur, 2, 0);
        }
        if (kind > 2) {
            this->units[i].dc = fn_8002CCDC(&cur, 2, 0, 0);
        }
        if (kind > 3) {
            this->units[i].fl[3] = fn_8002CE54(&cur, 2, 0);
            this->units[i].fl[7] = fn_8002CE54(&cur, 2, 0);
            this->units[i].fl[11] = fn_8002CE54(&cur, 2, 0);
            this->units[i].fl[12] = fn_8002CE54(&cur, 2, 0);
            this->units[i].fl[4] = fn_8002CE54(&cur, 2, 0);
            this->units[i].fl[8] = fn_8002CE54(&cur, 2, 0);
            this->units[i].fl[5] = fn_8002CE54(&cur, 2, 0);
            this->units[i].fl[9] = fn_8002CE54(&cur, 2, 0);
            this->units[i].fl[6] = fn_8002CE54(&cur, 2, 0);
            this->units[i].fl[10] = fn_8002CE54(&cur, 2, 0);
        }
        if (kind > 5) {
            this->units[i].fl[13] = fn_8002CE54(&cur, 2, 0);
        }
        if (kind > 6) {
            this->units[i].fl[14] = fn_8002CE54(&cur, 2, 0);
            this->units[i].fl[15] = fn_8002CE54(&cur, 2, 0);
        }
    }
    this->bf9 = fn_8002C964(&cur, 2, 0);
    if (version > 0xf) {
        this->bfe = fn_8002C964(&cur, 2, 0);
    } else {
        this->bfe = 0;
    }
    this->h40 = fn_8002CCDC(&cur, 2, 0, 0);
    this->bfa = fn_8002C964(&cur, 2, 0);
    this->f264 = fn_8002CE54(&cur, 2, 0);
    this->f268 = fn_8002CE54(&cur, 2, 0);
    fn_8002CE84(&this->v258, &cur, 2, 0);
    this->f26c = fn_8002CE54(&cur, 2, 0);
    this->f270 = fn_8002CE54(&cur, 2, 0);
    this->i290 = fn_8002CCDC(&cur, 2, 0, 0);
    this->i294 = fn_8002CCDC(&cur, 2, 0, 0);
    this->i298 = fn_8002CCDC(&cur, 2, 0, 0);
    unsigned long vid2 = fn_8002CCDC(&cur, 2, 0, 0);
    if (vid2 != 0) {
        fn_800312A4(vid2, &this->vis, (void (*)())&K3D_visual::p_Callback_LoadVisual, 0, 0);
    }
    for (i = 0; i < ((version >= 0xc) ? n : 8); i++) {
        cur = fn_8024A7D0((char*)&this->units[i] + 0x24, cur);
    }
    this->f27c = fn_8002CE54(&cur, 2, 0);
    this->f4c = fn_8002CE54(&cur, 2, 0);
    this->f274 = fn_8002CE54(&cur, 2, 0);
    this->f278 = fn_8002CE54(&cur, 2, 0);
    this->f280 = fn_8002CE54(&cur, 2, 0);
    this->f284 = fn_8002CE54(&cur, 2, 0);
    this->h244 = fn_8002CCDC(&cur, 2, 0, 0);
}

// ---- 0x80248BB8: K3D_veg::AfterLoading(BIG_S*)
void K3D_veg::AfterLoading(BIG_S* b) {
    if (this->vis != 0) {
        ((K3D_visual*)this->vis)->s9((char*)this + 0x2c, 1);
    }
    for (unsigned long i = 0; i < this->nunits; i++) {
        K3D_visual* v = (K3D_visual*)this->units[i].p18;
        if (v != 0) {
            v->s9((char*)this + 0x2c, 1);
        }
    }
    if (this->mat != 0) {
        fn_8022B144(this->mat, b, 0);
    }
    this->OnChangeRootVisual();
    this->InitVisualInstance();
}

// ---- 0x80248C80: K3D_veg::Render(K3D_VisualInstance*): once per frame (stamps root+0xD28/+0xD2C) refreshes
// the BV, the camera distance (+0x288, through the BV vtable) and the LOD mask (+0x28C: 1 << (16 + lod), lod 0..2
// from the thresholds +0x280/+0x284), regenerates the points when needed, and draws when the distance is within
// the fade range (+0x4C).
void K3D_veg::Render(K3D_VisualInstance* vi) {
    if (this->vis == 0 || ((K3D_visual*)this->vis)->s2(0) == 0 || this->f4c <= 0.0f) return;
    unsigned long r27 = *(unsigned long*)((char*)lbl_8054E178 + 0xd28);
    unsigned long r26 = *(unsigned long*)((char*)lbl_8054E178 + 0xd2c);
    void* vbv = *(void**)((char*)this->vis + 0x14);
    unsigned long c0 = (r27 - this->i2c0) != 0;
    unsigned long c2 = (r26 - this->i2c4) != 0;
    if (vbv != 0) {
        ((K3D_GraphicInstance*)&this->vi2c)->SetBV((BV_BoundingVolume*)vbv);
    }
    this->i2c0 = r27;
    this->i2c4 = r26;
    if (c2 != 0) {
        unsigned long sp8;
        ((VegBV_*)this->bv14)->Distance(&this->m54, (MTH_tt_Vector3*)(lbl_804C1A18 + 0x40), &this->f288, &sp8);
        this->f288 = -this->f288;
        unsigned long lvl = this->f288 > this->f280 ? (this->f288 > this->f284 ? 2 : 1) : 0;
        this->i28c = 1UL << (lvl + 0x10);
        unsigned long flag = 0;
        if (c0 != 0 && this->f288 < this->f27c && (0.0f != this->f270 || 0.0f != this->f268)) {
            flag = 1;
        }
        if (this->i2c8 != 0) {
            fn_80245C48(this);
        } else {
            if (flag != 0 || this->i2cc != 0) {
                this->UpdateVeg(flag);
            }
        }
    }
    if (this->f288 <= this->f4c) {
        this->DrawVeg(vi);
    }
}

// ---- 0x80248E54: K3D_veg::DrawVeg(K3D_VisualInstance*): sets the render root from vi and the veg matrix, then for
// every unit makes (or reuses) its K3D_VisualInstance from the pool lbl_8054DF60, updates it, and runs the entry
// callbacks through the render device at root+0x104.
// NONMATCHING: 98.7% logic verified; register allocation only (unit index / pool / hoisted constants permuted)
extern void* lbl_8054DF60;
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_80280050(void* root, void* mat, float f);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* owner);
extern "C" void* fn_80168918(void* block);
extern "C" long fn_80168958(void* pool, unsigned long n);
extern "C" unsigned long* fn_802CC540(long idx);
extern "C" void* fn_8022AAD8(void* table, unsigned long k, unsigned long a, void* vi);
extern "C" void* fn_802817DC(void* root, void* vi);
extern "C" void* __ct__18K3D_VisualInstanceFv(void* self);
#define K3D_ROOT_P(off) (*(void**)((char*)lbl_8054E178 + (off)))
#define K3D_ROOT_W(off) (*(unsigned long*)((char*)lbl_8054E178 + (off)))
// render device at K3D root +0x104 (vtable slot k at 8 + 4k)
class VegDevice_ {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void Begin();                                   // +0x2C
    virtual void End();                                     // +0x30
    virtual void Draw(unsigned long k, void* mat);          // +0x34
    char p4[0x10];
    unsigned long mask14;                                   // +0x14 render mask
};
// unit visual at K3D_VegUnit+0x20 (slot 16 = +0x48 queues a visual instance)
class VegVisual_ {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void AddInstance(void* vi);                     // +0x48
};

// K3D heap layout used by the K3D_VisualInstance pool allocation inlined into DrawVeg
struct VegHeapSlot_ {
    char p0[0x28];
    void* owner;                           // +0x28
};
struct VegHeap_ {
    char p0[0x14];
    VegHeapSlot_ slots[19];                // +0x14 (0x2C each)
    char p355[0x388 - 0x14 - 19 * 0x2C];
    unsigned long cur388;                  // +0x388 slot index table selector
};
// K3D heap allocation (inlined): the owner slot comes from the per-thread table (fn_802CC540 = OSGetThreadSpecific?)
inline __attribute__((always_inline)) void* VegHeapAlloc(VegHeap_* heap, unsigned long size, unsigned long align) {
    unsigned long* tbl = fn_802CC540(0);
    return fn_800401B0(heap, size, align, ((VegHeapSlot_*)((char*)heap + 0x14))[tbl != 0 ? tbl[heap->cur388] : 0].owner);
}
void K3D_veg::DrawVeg(K3D_VisualInstance* vi) {
    K3D_VisPool* pool;
    unsigned long idx;
    unsigned long i;
    K3D_VegUnit* uu;
    unsigned long r19 = K3D_ROOT_W(0xD2C);
    *(unsigned long*)((char*)((K3D_visual*)this->vis)->s2(0) + 0xB8) = r19;
    K3D_ROOT_W(0x454) = *(unsigned long*)((char*)vi + 0xC0);
    K3D_ROOT_W(0x42C) = *(unsigned long*)((char*)vi + 0xBC);
    K3D_ROOT_W(0x418) = *(unsigned long*)((char*)vi + 0xC4);

    float f2 = this->f4c;
    float f1 = f2 - this->f274;
    if (this->f288 > f1) {
        float f0 = this->f288 - f1;
        float f31 = f0 / f2;
        VegMatrix_* src = &this->m54;
        VegMatrix_* dst = &this->m1AC;
        if (dst != src) {
            memcpy(dst, src, 0x90);
        }
        float f1b = this->f278;
        this->m1AC.h88 = this->m1AC.h88 - f31 * f1b;
        K3D_ROOT_P(0x440) = &this->m1AC;
        fn_80280050(lbl_8054E178, &this->m1AC, f1b);
        ((K3D_S*)lbl_8054E178)->SetWorldMatrix((const MTH_tt_TrMatrix*)&this->m1AC);
    } else {
        K3D_ROOT_P(0x440) = &vi->m28;
        fn_80280050(lbl_8054E178, &this->m54, f1);
        ((K3D_S*)lbl_8054E178)->SetWorldMatrix((const MTH_tt_TrMatrix*)&vi->m28);
    }
    if (this->fmt28 == 0) {
        this->vf6();
    }
    if (vi != 0 && *(unsigned long*)((char*)vi + 0x148) == 0) {
        vi = 0;
    }
    K3D_ROOT_P(0x430) = vi;
    K3D_ROOT_W(0x428) = K3D_ROOT_P(0x430) ? *(unsigned char*)((char*)K3D_ROOT_P(0x430) + 0xCC) : 0;
    K3D_ROOT_W(0x41C) = K3D_ROOT_W(0x41C) & 0xF3F9F7E3;
    K3D_ROOT_W(0x19E5C) = (unsigned long)this->fmt28;
    K3D_ROOT_P(0x42C) = this;

    for (i = 0; i < this->nunits; i++) {
        uu = (K3D_VegUnit*)((char*)this->units + i * 0x144);
        char* u = (char*)uu;
        if ((*(unsigned long*)(u + 0xE0) & this->i28c) != 0) {
            if (*(void**)(u + 0x20) != 0) {
                if (*(void**)(u + 0x1C) == 0) {
                    // K3D_VisualInstance pool allocation: first free slot of any block, else a new block
                    pool = (K3D_VisPool*)lbl_8054DF60;
                    void* elem;
                    for (idx = 0; idx < pool->count; idx++) {
                        void* e = fn_80168918(pool->table[idx]);
                        if (e != 0) {
                            elem = e;
                            goto found;
                        }
                    }
                    {
                        unsigned long align = pool->align;
                        unsigned long rem = 0x10 % align;
                        unsigned long hdr = (rem != 0 ? align - rem : 0) + 0x10;
                        unsigned long size = hdr + pool->perBlock * 0x180;
                        char* blk = (char*)VegHeapAlloc((VegHeap_*)lbl_804A807C, size, align);
                        if (blk != 0) {
                            unsigned long per = pool->perBlock;
                            *(unsigned long*)(blk + 0) = 0;
                            *(unsigned long*)(blk + 4) = per;
                            *(unsigned long*)(blk + 8) = 0;
                            char* first = blk + hdr;
                            if (first != 0) {
                                *(char**)(blk + 0xC) = first;
                            } else {
                                *(char**)(blk + 0xC) = blk + 0x10;
                            }
                            char* it = *(char**)(blk + 0xC);
                            for (unsigned long j = 0; j < per - 1; j++) {
                                *(unsigned long*)it = j + 1;
                                it += 0x180;
                            }
                            *(long*)it = -1;
                        }
                        long ok;
                        if (pool->table == 0 || pool->count == pool->cap) {
                            unsigned long cap = pool->cap;
                            unsigned long nn = ((cap * 3) >> 1) + 4;
                            if (nn > cap * 2) {
                                nn = cap * 2;
                            }
                            if (nn < 4) {
                                nn = 4;
                            }
                            ok = fn_80168958(pool, nn);
                        } else {
                            ok = 1;
                        }
                        if (ok != 0) {
                            pool->table[pool->count] = blk;
                            unsigned long n2 = pool->count + 1;
                            if (n2 > pool->cap) {
                                fn_80168958(pool, n2);
                            }
                            pool->count = n2;
                        }
                        elem = fn_80168918(pool->table[pool->count - 1]);
                    }
found:
                    if (elem != 0) {
                        elem = __ct__18K3D_VisualInstanceFv(elem);
                    }
                    *(void**)(u + 0x1C) = elem;
                    (*(K3D_VisualInstance**)(u + 0x1C))->Duplicate(*(const K3D_VisualInstance*)((char*)this + 0x2C));
                    *(unsigned long*)(*(char**)(u + 0x1C) + 0x14) = 0xC42F5;
                    (*(K3D_VisualInstance**)(u + 0x1C))->UpdateInternalDrawMask();
                    if (*(unsigned long*)(u + 0xDC) != 0) {
                        (*(K3D_VisualInstance**)(u + 0x1C))->SetOneRLI((long)*(unsigned long*)(u + 0xDC));
                        *(unsigned long*)(*(char**)(u + 0x1C) + 0x10) |= 0x40000000;
                    } else {
                        (*(K3D_VisualInstance**)(u + 0x1C))->ForceUseNoRLI();
                        *(unsigned long*)(*(char**)(u + 0x1C) + 0x10) &= 0xBFFFFFFF;
                    }
                    (*(K3D_GraphicInstance**)(u + 0x1C))->SetBV((BV_BoundingVolume*)*(void**)((char*)this + 0x30));
                }
                ((K3D_GraphicInstance*)*(void**)(u + 0x1C))->SetMatrix(*(const MTH_tt_TrMatrix*)&vi->m28);
                (*(VegVisual_**)(u + 0x20))->AddInstance(*(void**)(u + 0x1C));
                K3D_ROOT_P(0x430) = vi;
                K3D_ROOT_W(0x418) = *(unsigned long*)((char*)vi + 0xC4);
                K3D_ROOT_W(0x428) = K3D_ROOT_P(0x430) ? *(unsigned char*)((char*)K3D_ROOT_P(0x430) + 0xCC) : 0;
            }
            if (*(unsigned long*)(u + 0x140) != 0 && (*(unsigned long*)(u + 0xE0) & this->i28c) != 0) {
                K3D_ROOT_P(0x430) = vi;
                K3D_ROOT_W(0x428) = K3D_ROOT_P(0x430) ? *(unsigned char*)((char*)K3D_ROOT_P(0x430) + 0xCC) : 0;
                uu->SetVegGeometry((K3D_VertexFormat*)this->fmt28);
                ((VegDevice_*)K3D_ROOT_P(0x104))->Begin();
                unsigned short* ep = (unsigned short*)(u + 8);
                unsigned short* eend = (unsigned short*)(u + 0x18);
                K3D_ROOT_W(0x410) = *(unsigned long*)(u + 4);
                unsigned long k = 0;
                if (K3D_ROOT_P(0x454) == 0 || *(unsigned short*)((char*)K3D_ROOT_P(0x454) + 2) == 0) {
                    for (; ep < eend; k++, ep += 2) {
                        if (ep[1] != 0) {
                            void* x = fn_802817DC(lbl_8054E178, vi);
                            ((VegDevice_*)K3D_ROOT_P(0x104))->Draw(k, x);
                        }
                    }
                } else {
                    for (; ep < eend; k++, ep += 2) {
                        if (ep[1] != 0) {
                            void* obj = fn_8022AAD8(K3D_ROOT_P(0x454), k, ep[0], vi);
                            VegDevice_* d = (VegDevice_*)K3D_ROOT_P(0x104);
                            if ((*(unsigned long*)((char*)obj + 0x18) & d->mask14) != 0) {
                                d->Draw(k, obj);
                            }
                        }
                    }
                }
                ((VegDevice_*)K3D_ROOT_P(0x104))->End();
            }
        }
    }
    K3D_ROOT_P(0x430) = 0;
}

// K3D render root seen through its vtable (slot 51 = +0xD4 draws a vertex stream)
class VegK3DV_ {
public:
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    virtual void k8();
    virtual void k9();
    virtual void k10();
    virtual void k11();
    virtual void k12();
    virtual void k13();
    virtual void k14();
    virtual void k15();
    virtual void k16();
    virtual void k17();
    virtual void k18();
    virtual void k19();
    virtual void k20();
    virtual void k21();
    virtual void k22();
    virtual void k23();
    virtual void k24();
    virtual void k25();
    virtual void k26();
    virtual void k27();
    virtual void k28();
    virtual void k29();
    virtual void k30();
    virtual void k31();
    virtual void k32();
    virtual void k33();
    virtual void k34();
    virtual void k35();
    virtual void k36();
    virtual void k37();
    virtual void k38();
    virtual void k39();
    virtual void k40();
    virtual void k41();
    virtual void k42();
    virtual void k43();
    virtual void k44();
    virtual void k45();
    virtual void k46();
    virtual void k47();
    virtual void k48();
    virtual void k49();
    virtual void k50();
    virtual void DrawStream(K3D_VertexFormat* fmt, void* stream, K3D_VegUnit* unit, long a);   // +0xD4
};

// ---- 0x80249484: K3D_VegUnit::SetVegGeometry(K3D_VertexFormat*)
void K3D_VegUnit::SetVegGeometry(K3D_VertexFormat* fmt) {
    *(unsigned long*)((char*)lbl_8054E178 + 0x434) = 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x444) = 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x438) = 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x448) = 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x43c) = 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x44c) = 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x45c) = 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x460) = 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x464) = 0;
    ((K3D*)lbl_8054E178)->LIG_InitLights();
    ((K3D*)lbl_8054E178)->LIG_InitColors(this->count);
    ((VegK3DV_*)lbl_8054E178)->DrawStream(fmt, this->p4, this, 1);
}

// ---- 0x80249534: fn_80249534(self, geom, pos, nrm, count, cb, arg, pass): scatters points over the vertices.
// Per vertex a Perlin integer noise (n = (i << 13) ^ i; n * (n * n * 15731 + 789221) + 1376312589) gives a value
// in [-1, 1]; the vertex is kept when |noise| <= density (+0x34). An optional colour channel (+0x2C) masks
// vertices out (mode 1 per channel at +0x30..+0x33) or gives the point alpha (mode 2). Pass 0 counts the points
// (at most 10000) and sizes the point buffer at +0xD0, then pass 1 fills it (0x1C bytes per point); then cb.
// (the vector copy uses a `register float` block, not MTH_M_VecCopy: its fixed f0 would keep f0 away from the noise maths)
extern "C" void fn_80249534(void* self, void* geom, void* buf, long a3, long a4, void (*cb)(), long a6, long a7) {
    unsigned char* elem;
    unsigned char* s = (unsigned char*)self;
    unsigned long* col = 0;
    unsigned long* aux0;
    unsigned long* aux1;
    unsigned long k;
    unsigned long i;
    MTH_tt_Vector3* v;
    MTH_tt_Vector3* vend;
    MTH_tt_Vector3* nrm;
    nrm = (MTH_tt_Vector3*)a3;
    unsigned long key = *(unsigned long*)(s + 0x2C);
    if (key != 0) {
        unsigned long idx = fn_8025119C(geom, key);
        if (idx != 0xFFFFFFFF) {
            col = *(unsigned long**)(*(char**)((char*)geom + 0x48) + idx * 0x14 + 0xC);
        }
    }
    key = *(unsigned long*)(s + 0x38);
    aux0 = 0;
    aux1 = 0;
    if (key != 0) {
        unsigned long idx = fn_8025119C(geom, key);
        if (idx != 0xFFFFFFFF) {
            aux0 = *(unsigned long**)(*(char**)((char*)geom + 0x48) + idx * 0x14 + 0xC);
        }
    }
    key = *(unsigned long*)(s + 0x3C);
    if (key != 0) {
        unsigned long idx = fn_8025119C(geom, key);
        if (idx != 0xFFFFFFFF) {
            aux1 = *(unsigned long**)(*(char**)((char*)geom + 0x48) + idx * 0x14 + 0xC);
        }
    }
    k = 0;
    i = 0;
    v = (MTH_tt_Vector3*)buf;
    vend = v + a4;
    unsigned long c;
    for (; v != vend; v++, nrm++, i++) {
        unsigned long n = i ^ (i << 13);
        float noise = 1.0f - (float)(long)((n * (n * n * 15731 + 789221) + 1376312589) & 0x7FFFFFFF) / 1073741824.0f;
        if (fn_80016250(noise) > *(float*)(s + 0x34)) continue;
        if (col != 0) {
            c = col[i];
            if (s[0x30] == 1 && (c >> 24) == 0) continue;
            if (s[0x33] == 1 && ((c >> 16) & 0xff) == 0) continue;
            if (s[0x32] == 1 && ((c >> 8) & 0xff) == 0) continue;
            if (s[0x31] == 1 && (c & 0xff) == 0) continue;
        } else {
            c = 0;
        }
        if (a7 != 0 && k < 10000) {
            elem = *(unsigned char**)(s + 0xD0) + k * 0x1C;
            {
                register MTH_tt_Vector3* _d = (MTH_tt_Vector3*)elem;
                register const MTH_tt_Vector3* _s = v;
                register float _x;
                asm { psq_l _x, 0(_s), 0, 0; psq_st _x, 0(_d), 0, 0; psq_l _x, 8(_s), 1, 0; psq_st _x, 8(_d), 1, 0 }
            }
            fn_802498D8((unsigned long*)(elem + 0xC), (float*)nrm);
            *(short*)(elem + 0x10) = 0;
            elem[0x12] = *(unsigned long*)v;
            elem[0x13] = 0;
            if (aux0 != 0) {
                *(unsigned long*)(elem + 0x14) = aux0[i];
            } else {
                *(long*)(elem + 0x14) = -1;
            }
            if (aux1 != 0) {
                *(unsigned long*)(elem + 0x18) = aux1[i];
            } else {
                *(long*)(elem + 0x18) = -1;
            }
            elem[0x13] = 0xFF;
            if (col != 0) {
                if (s[0x30] == 2) elem[0x13] = c >> 24;
                if (s[0x31] == 2) elem[0x13] = (c >> 16) & 0xff;
                if (s[0x32] == 2) elem[0x13] = (c >> 8) & 0xff;
                if (s[0x33] == 2) elem[0x13] = c & 0xff;
            }
        }
        k++;
    }
    if (a7 == 0) {
        if (k >= 10000) {
            k = 10000;
        }
        fn_802499DC((char*)self + 0xD0, k);
        fn_80249534(self, geom, buf, a3, a4, cb, a6, 1);
    } else {
        ((void (*)(void*, long))cb)(self, a6);
    }
}

// ---- 0x802498D8: fn_802498D8(unsigned long* out, float* v): packs three channels as 8-bit values
extern "C" void fn_802498D8(unsigned long* out, float* v) {
    float c0 = (float)__fsel(-1.0f - v[0], -1.0, v[0]);
    c0 = (float)__fsel(c0 - 1.0f, 1.0, c0);
    unsigned long x0 = fn_802A61DC(120.0f * c0 + 128.0f);
    float c1 = (float)__fsel(-1.0f - v[1], -1.0, v[1]);
    c1 = (float)__fsel(c1 - 1.0f, 1.0, c1);
    unsigned long x1 = fn_802A61DC(120.0f * c1 + 128.0f);
    float c2 = (float)__fsel(-1.0f - v[2], -1.0, v[2]);
    c2 = (float)__fsel(c2 - 1.0f, 1.0, c2);
    unsigned long x2 = fn_802A61DC(120.0f * c2 + 128.0f);
    *out = x0 | x1 << 8 | x2 << 16;
}

// ---- 0x802499DC: fn_802499DC(VegBuf* b, unsigned long n): grow if needed, set the count
extern "C" void fn_802499DC(void* buf, unsigned long n) {
    VegBuf* b = (VegBuf*)buf;
    if (n > b->cap) {
        fn_80249A1C(b, n);
    }
    b->count = n;
}

// ---- 0x80249A1C: fn_80249A1C(VegBuf* b, unsigned long n): resize the point array
extern "C" long fn_80249A1C(void* buf, unsigned long n) {
    VegBuf* b = (VegBuf*)buf;
    if (n != b->cap) {
        if (b->count > n) {
            b->count = n;
        }
        void* p = fn_800404E8(lbl_804A807C, b->ptr, n * 0x1c);
        if (n != 0 && p == 0) {
            return 0;
        }
        b->ptr = p;
        b->cap = n;
    }
    return 1;
}

// ---- 0x80249A9C: fn_80249A9C(self, geom, pos, nrm, count, cb, arg, pass): scatters points over the triangles.
// Once per geometry (flag 0x80000) every triangle gets its area (+0x08). An optional colour channel (+0x2C)
// gives a per-vertex density (mode 1, byte / 765 clamped to >= 0.003) and/or alpha (mode 2). Pass 1 gives each
// triangle a point count (+0x06): density (+0x34) times the accumulated weighted area (or the density itself
// when flag +0x28 bit 0 is set); the counts are capped at 10000 points in all. Pass 2 places the points with
// the barycentric table lbl_8045FF20 (4096 entries, density-weighted when there is a density channel), packs
// the face normal and interpolates the two colour channels (+0x38, +0x3C) and the alpha. Then cb(self, arg).
// nrm, count and pass are not used.
// NONMATCHING: 98.8% logic verified (instruction-for-instruction, consistent register renaming); register allocation only
extern "C" void fn_80249A9C(void* self, void* geom, void* buf, long a3, long a4, void (*cb)(), long a6, long a7) {
    MTH_tt_Vector3 cr;
    MTH_tt_Vector3 e2;
    MTH_tt_Vector3 e1;
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3 bary;
    float dens3[3];
    float alpha3[3];
    unsigned long packedN;
    unsigned long c0, c1, c2;
    unsigned long u0, u1, u2;
    unsigned char* s = (unsigned char*)self;
    VegGeo_* g = (VegGeo_*)geom;
    MTH_tt_Vector3* pos = (MTH_tt_Vector3*)buf;
    if (((K3D_geometric*)geom)->AllocFaceNormals() != 0) {
        ((K3D_geometric*)geom)->ComputeFaceNormals();
    }
    if (*(float*)(s + 0x34) < 0.0f) {
        *(float*)(s + 0x34) = 0.0f;
    }
    if ((g->flags & 0x80000) == 0) {
        g->flags |= 0x80000;
        VegElem_* e = g->elems;
        VegElem_* eend = e + g->nelems;
        for (; e != eend; e++) {
            VegTri_* t = e->tris;
            VegTri_* tend = t + e->count;
            for (; t < tend; t++) {
                fn_80010CE0(&e1, &pos[t->i[2]], &pos[t->i[0]]);
                fn_80010CE0(&e2, &pos[t->i[1]], &pos[t->i[0]]);
                MTH_Vec3CrossProduct(&cr, &e1, &e2);
                t->area = 0.5f * PSVECMag(&cr);
            }
        }
    }
    float* dens = 0;
    float* alpha = 0;
    unsigned char shD = 0xFF;
    unsigned char shA = 0xFF;
    unsigned long key = *(unsigned long*)(s + 0x2C);
    if (key != 0) {
        unsigned long idx = fn_8025119C(geom, key);
        if (idx != 0xFFFFFFFF) {
            unsigned long* col = *(unsigned long**)(g->recs48 + idx * 0x14 + 0xC);
            if (col != 0) {
                if (s[0x31] == 1) {
                    shD = 0;
                } else if (s[0x32] == 1) {
                    shD = 8;
                } else if (s[0x33] == 1) {
                    shD = 16;
                } else if (s[0x30] == 1) {
                    shD = 24;
                }
                if (shD != 0xFF) {
                    shD = 24 - shD;
                    dens = (float*)fn_80040290(lbl_804A807C, g->nverts * 4);
                    float scale = fn_800D65D8(765.0f);
                    for (unsigned long j = 0; j < g->nverts; j++) {
                        dens[j] = VEG_MAX(scale * (float)(unsigned char)(col[j] >> shD), 0.003f);
                    }
                }
                if (s[0x31] == 2) {
                    shA = 0;
                } else if (s[0x32] == 2) {
                    shA = 8;
                } else if (s[0x33] == 2) {
                    shA = 16;
                } else if (s[0x30] == 2) {
                    shA = 24;
                }
                if (shA != 0xFF) {
                    shA = 24 - shA;
                    alpha = (float*)fn_80040290(lbl_804A807C, g->nverts * 4);
                    for (unsigned long j = 0; j < g->nverts; j++) {
                        alpha[j] = (float)(unsigned char)(col[j] >> shA);
                    }
                }
            }
        }
    }
    unsigned long total = 0;
    float acc = 0.0f;
    float w = 1.0f;
    VegElem_* e = g->elems;
    VegElem_* eend = e + g->nelems;
    for (; e != eend && total < 10000; e++) {
        VegTri_* t = e->tris;
        VegTri_* tend = t + e->count;
        for (; t != tend && total < 10000; t++) {
            t->n = 0;
            if (shD != 0xFF) {
                dens3[0] = dens[t->i[0]];
                dens3[1] = dens[t->i[1]];
                dens3[2] = dens[t->i[2]];
                w = dens3[0] + dens3[1] + dens3[2];
                if (w < 0.01f) {
                    continue;
                }
            }
            if (*(unsigned long*)(s + 0x28) & 1) {
                t->n = *(float*)(s + 0x34);
            } else {
                acc = t->area * w + acc;
                t->n = *(float*)(s + 0x34) * acc;
                if (t->n == 0) {
                    continue;
                }
                acc = 0.0f;
            }
            total += t->n;
        }
    }
    if (total > 10000) {
        total = 10000;
    }
    fn_802499DC(s + 0xD0, total);
    unsigned long* aux0 = 0;
    key = *(unsigned long*)(s + 0x38);
    if (key != 0) {
        unsigned long idx = fn_8025119C(geom, key);
        if (idx != 0xFFFFFFFF) {
            aux0 = *(unsigned long**)(g->recs48 + idx * 0x14 + 0xC);
        }
    }
    unsigned long* aux1 = 0;
    key = *(unsigned long*)(s + 0x3C);
    if (key != 0) {
        unsigned long idx = fn_8025119C(geom, key);
        if (idx != 0xFFFFFFFF) {
            aux1 = *(unsigned long**)(g->recs48 + idx * 0x14 + 0xC);
        }
    }
    unsigned long k = 0;
    for (e = g->elems; e != eend && k < 10000; e++) {
        unsigned long j = 0;
        VegTri_* t = e->tris;
        VegTri_* tend = t + e->count;
        for (; t != tend && k < 10000; t++, j++) {
            long n = t->n;
            if (n == 0) {
                continue;
            }
            if (dens != 0) {
                dens3[0] = dens[t->i[0]];
                dens3[1] = dens[t->i[1]];
                dens3[2] = dens[t->i[2]];
            }
            if (alpha != 0) {
                alpha3[0] = alpha[t->i[0]];
                alpha3[1] = alpha[t->i[1]];
                alpha3[2] = alpha[t->i[2]];
            }
            if (aux0 != 0) {
                c0 = aux0[t->i[0]];
                c1 = aux0[t->i[1]];
                c2 = aux0[t->i[2]];
            }
            if (aux1 != 0) {
                u0 = aux1[t->i[0]];
                u1 = aux1[t->i[1]];
                u2 = aux1[t->i[2]];
            }
            fn_802498D8(&packedN, (float*)&e->nrm[j]);
            if (k + n > 10000) {
                n = 10000 - k;
            }
            while (n-- != 0) {
                VegPoint_* p = &(*(VegPoint_**)(s + 0xD0))[k];
                VEG_M_VecCopy2(&bary, &lbl_8045FF20[k & 0xFFF].v);
                if (dens != 0) {
                    float inv = fn_800D65D8(bary.x * dens3[0] + bary.y * dens3[1] + bary.z * dens3[2]);
                    fn_80015FD4(&tmp, &pos[t->i[0]], inv * (bary.x * dens3[0]));
                    MTH_Vec3AddScaleEqual(&tmp, &pos[t->i[1]], inv * (bary.y * dens3[1]));
                    MTH_Vec3AddScale(&p->pos, &tmp, &pos[t->i[2]], inv * (bary.z * dens3[2]));
                } else {
                    fn_80015FD4(&tmp, &pos[t->i[0]], bary.x);
                    MTH_Vec3AddScaleEqual(&tmp, &pos[t->i[1]], bary.y);
                    MTH_Vec3AddScale(&p->pos, &tmp, &pos[t->i[2]], bary.z);
                }
                p->nrm = packedN;
                p->w10 = 0;
                p->b12 = *(unsigned long*)&tmp;
                if (aux0 != 0) {
                    unsigned long x = fn_802A61DC((float)(c0 >> 24) * bary.x + (float)(c1 >> 24) * bary.y + (float)(c2 >> 24) * bary.z);
                    unsigned long y = fn_802A61DC((float)((c0 >> 16) & 0xFF) * bary.x + (float)((c1 >> 16) & 0xFF) * bary.y + (float)((c2 >> 16) & 0xFF) * bary.z);
                    unsigned long z = fn_802A61DC((float)((c0 >> 8) & 0xFF) * bary.x + (float)((c1 >> 8) & 0xFF) * bary.y + (float)((c2 >> 8) & 0xFF) * bary.z);
                    unsigned long q = fn_802A61DC((float)(c0 & 0xFF) * bary.x + (float)(c1 & 0xFF) * bary.y + (float)(c2 & 0xFF) * bary.z);
                    p->c14 = q | (z << 8) | ((x << 24) | (y << 16));
                } else {
                    p->c14 = 0xFFFFFFFF;
                }
                if (aux1 != 0) {
                    unsigned long x = fn_802A61DC((float)(u0 >> 24) * bary.x + (float)(u1 >> 24) * bary.y + (float)(u2 >> 24) * bary.z);
                    unsigned long y = fn_802A61DC((float)((u0 >> 16) & 0xFF) * bary.x + (float)((u1 >> 16) & 0xFF) * bary.y + (float)((u2 >> 16) & 0xFF) * bary.z);
                    unsigned long z = fn_802A61DC((float)((u0 >> 8) & 0xFF) * bary.x + (float)((u1 >> 8) & 0xFF) * bary.y + (float)((u2 >> 8) & 0xFF) * bary.z);
                    unsigned long q = fn_802A61DC((float)(u0 & 0xFF) * bary.x + (float)(u1 & 0xFF) * bary.y + (float)(u2 & 0xFF) * bary.z);
                    p->c18 = q | (z << 8) | ((x << 24) | (y << 16));
                } else {
                    p->c18 = 0xFFFFFFFF;
                }
                if (alpha != 0) {
                    p->alpha = alpha3[0] * bary.x + alpha3[1] * bary.y + alpha3[2] * bary.z;
                } else {
                    p->alpha = 0xFF;
                }
                k++;
            }
        }
    }
    if (dens != 0) {
        fn_80040488(lbl_804A807C, dens);
    }
    if (alpha != 0) {
        fn_80040488(lbl_804A807C, alpha);
    }
    ((void (*)(void*, long))cb)(self, a6);
}

// ---- 0x8024A668: fn_8024A668(self, vi, geom, cb, arg): picks the vertex source, then runs the generator
extern "C" void fn_8024A668(void* self, K3D_VisualInstance* vi, K3D_geometric* geom, void (*cb)(void*, void*), void* arg) {
    void* b1 = *(void**)((char*)geom + 0x28);
    void* r30;
    if (*(unsigned long*)((char*)self + 0x24) == 1) {
        r30 = geom->pt_GetVertexNormals();
    } else {
        if ((*(unsigned long*)((char*)geom + 0x20) & 0x800) != 0) {
            fn_80252870(geom, *(void**)((char*)lbl_8054E178 + 0x8a8));
            r30 = *(void**)((char*)lbl_8054E178 + 0x8a8);
        } else {
            r30 = *(void**)((char*)geom + 0x34);
        }
    }
    void* gom = geom->po_GetGOM(GOM_TYPE_VALUE_9, 0);
    if (gom != 0) {
        MTH_tt_Vector3* s10;
        MTH_tt_Vector3* sC;
        MTH_tt_Vector3* s8;
        ((GOM_vgizmo*)gom)->GetCurrentBuffer(vi, (MTH_tt_TrMatrix*)((char*)self + 0x40), &s10, &s8, &sC);
        if (s10 != 0) {
            b1 = s10;
            if (*(unsigned long*)((char*)self + 0x24) == 1) {
                r30 = sC;
            } else {
                r30 = s8;
            }
        }
    }
    switch (*(unsigned long*)((char*)self + 0x24)) {
    case 1:
        fn_80249534(self, geom, b1, (long)r30, *(long*)((char*)geom + 0x24), (void (*)())cb, (long)arg, 0);
        break;
    case 2:
        fn_80249A9C(self, geom, b1, (long)r30, *(long*)((char*)geom + 0x24), (void (*)())cb, (long)arg, 0);
        break;
    default:
        fn_802499DC((char*)self + 0xD0, 0);
        break;
    }
    cb(self, arg);
}

// ---- 0x8024A7D0: fn_8024A7D0(gen, cur): reads one vg generator from the stream, returns the new cursor
extern "C" unsigned char* fn_8024A7D0(void* gen, unsigned char* cur) {
    K3D_VegGen* g = (K3D_VegGen*)gen;
    unsigned char* c = cur;
    unsigned long kind = fn_8002CCDC(&c, 2, 0, 0);
    g->w0 = fn_8002CCDC(&c, 2, 0, 0);
    g->w4 = fn_8002CCDC(&c, 2, 0, 0);
    g->b0C = fn_8002C964(&c, 2, 0);
    g->b0D = fn_8002C964(&c, 2, 0);
    g->b0E = fn_8002C964(&c, 2, 0);
    g->b0F = fn_8002C964(&c, 2, 0);
    g->w8 = fn_8002CCDC(&c, 2, 0, 0);
    g->f10 = fn_8002CE54(&c, 2, 0);
    if (kind != 0) {
        g->w14 = fn_8002CCDC(&c, 2, 0, 0);
    }
    if (kind > 1) {
        g->w18 = fn_8002CCDC(&c, 2, 0, 0);
    }
    fn_80249A1C(&g->buf, 0);
    g->buf.ptr = 0;
    return c;
}

// ---- 0x8024A918: fn_8024A918(gen): clears the generator (0xB8 bytes), returns it
extern "C" void* fn_8024A918(void* gen) {
    *(void**)((char*)gen + 0xAC) = 0;
    *(unsigned long*)((char*)gen + 0xB0) = 0;
    *(unsigned long*)((char*)gen + 0xB4) = 0;
    memset_generic(gen, 0, 0xB8);
    return gen;
}
