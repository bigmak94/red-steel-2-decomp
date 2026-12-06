// K3D vegetation (LyN engine) 0x80247C4C-0x8024A960 (packet D0281): K3D_VegUnit and K3D_veg methods, the vg
// generator loader and the vertex colour packing helper. K3D_VegUnit is 0x144 bytes; K3D_veg is 0x2D0+ bytes
// and keeps its K3D_visual at +0x23C. Not written: fn_80249A9C (0x80249A9C).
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
extern "C" void LOA_AddRefToAddress(void* p, long n);
extern "C" unsigned long fn_802A61DC(float f);            // float -> unsigned (runtime helper)
extern "C" void fn_80249A9C(void* self, void* geom, void* buf, long a3, long a4, void (*cb)(), long a6, long a7);
extern "C" void fn_80252870(void* geom, void* a);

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

class K3D_VisualInstance {
public:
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
    char p2c[0x10];                        // +0x2C..+0x3B (K3D_VisualInstance)
    void* p3c;                             // +0x3C
    unsigned long h40;                     // +0x40
    char p44[8];                           // +0x44..+0x4B
    float f4c;                             // +0x4C
    char p50[0x44];                        // +0x50..+0x93 (+0x54 is the render matrix)
    char p94[0x50];                        // +0x94..+0xE3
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
    char p178[0xC4];                       // +0x178..+0x23B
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
// NONMATCHING: 96% register allocation of this and the material (r27/r28 vs r28/r29)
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
        mask |= this->units[i].GetRenderMask((K3D_material*)mat);
    }
    return mask;
}

// ---- 0x80247D70: K3D_VegUnit::GetRenderMask(K3D_material*)
// NONMATCHING: 88.6% the layout of the 0x70000 test (target falls through to the return 0 after it)
unsigned long K3D_VegUnit::GetRenderMask(K3D_material* m) {
    K3D_matTable* mat = (K3D_matTable*)m;
    unsigned long flags = this->e0;
    if ((flags & 0x20) == 0 || (flags & 0x3C0) == 0) {
        return 0;
    }
    if ((flags & 0x70000) == 0) {
        return 0;
    }
    unsigned long n = mat->n2;
    unsigned long mask = 0;
    unsigned long last = n - 1;
    for (int i = 0; i < 4; i++) {
        unsigned long idx = this->e[i].a;
        K3D_matSub* s;
        if (idx >= n) {
            s = mat->t4[last];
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
// NONMATCHING: 99.8% scheduling of the render-flag update
void K3D_VegUnit::vClearPoints() {
    this->count = 0;
    fn_80276D50(this->p4);
    if (*(unsigned short*)((char*)this->p4 + 0x10) != 0) {
        fn_802762D4(this->p4);
    }
    if (this->p0 != 0) {
        unsigned long* f = (unsigned long*)((char*)this->p0 + 0x1C);
        *f = (*f & 0xFFFFFFFCu) | 0x3FFFFFFFu;
    }
}

// ---- 0x80247E70: K3D_veg::Duplicate(K3D_veg* dst)
// NONMATCHING: 95% register allocation of this/dst/loop counter; one extra saved register (+4 bytes)
void K3D_veg::Duplicate(K3D_veg* dst) {
    dst->vis = this->vis;
    LOA_AddRefToAddress(this->vis, 1);
    if (this->vis != 0) {
        ((K3D_visual*)this->vis)->s9((char*)this + 0x2c, 1);
    }
    ((K3D_VisualInstance*)((char*)dst + 0x2c))->Duplicate(*(K3D_VisualInstance*)((char*)this + 0x2c));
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
            ((K3D_visual*)dst->units[i].p18)->s9((char*)dst + 0x2c, 1);
        }
    }
    if (dst->bv14 != 0) {
        ((BV_BoundingVolume*)dst->bv14)->Release();
    }
    void* bv = this->bv14;
    typedef void* (*BvCloneFn)(void*);
    BvCloneFn clone = *(BvCloneFn*)(*(char**)((char*)bv + 4) + 8);
    dst->bv14 = clone(bv);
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
// NONMATCHING: 90% this+0x2C is CSE-d into a saved register (target recomputes addi each use)
void K3D_veg::InitVisualInstance() {
    this->vf6();
    K3D_VertexFormatManager* mgr = (K3D_VertexFormatManager*)*(void**)((char*)lbl_8054E178 + 0x19E58);
    mgr->SetVertexFormat((K3D_VertexFormat**)&this->fmt174, (K3D_VertexFormat*)this->fmt28);
    ((K3D_VisualInstance*)((char*)this + 0x2c))->ForceUseFirstRLI();
    this->p3c = this->vf17(0, 0);
    ((K3D_GraphicInstance*)((char*)this + 0x2c))->SetBV((BV_BoundingVolume*)this->bv14);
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
// NONMATCHING: 99.9% register of the unit count local
void K3D_veg::LoadVegFromBuffer(unsigned long* buf, unsigned long version) {
    unsigned char* cur = (unsigned char*)buf;
    unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
    this->CreateUnits(n);
    unsigned long mid = fn_8002CCDC(&cur, 2, 0, 0);
    if (mid != 0) {
        fn_800312A4(mid, &this->mat, (void (*)())&K3D_material::p_Callback_LoadMaterial, 0, 0);
    }
    for (unsigned long i = 0; i < n; i++) {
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
    for (unsigned long i = 0; i < ((version >= 0xc) ? n : 8); i++) {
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

// ---- 0x80248C80: K3D_veg::Render(K3D_VisualInstance*)
// NONMATCHING: 92% branch polarity of the f4c test and register of the BV vtable slot
void K3D_veg::Render(K3D_VisualInstance* vi) {
    if (this->vis == 0) return;
    if (((K3D_visual*)this->vis)->s2(0) == 0) return;
    if (this->f4c > 0.0f) return;
    unsigned long r27 = *(unsigned long*)((char*)lbl_8054E178 + 0xd28);
    unsigned long r26 = *(unsigned long*)((char*)lbl_8054E178 + 0xd2c);
    void* vbv = *(void**)((char*)this->vis + 0x14);
    unsigned long c0 = (r27 - this->i2c0) != 0;
    unsigned long c2 = (r26 - this->i2c4) != 0;
    if (vbv != 0) {
        ((K3D_GraphicInstance*)((char*)this + 0x2c))->SetBV((BV_BoundingVolume*)vbv);
    }
    this->i2c0 = r27;
    this->i2c4 = r26;
    if (c2 != 0) {
        void* bv = this->bv14;
        unsigned long sp8;
        BvVFn fn = (BvVFn)*(void**)(*(char**)((char*)bv + 4) + 0x1c);
        fn(bv, (char*)this + 0x54, lbl_804C1A18 + 0x40, (char*)this + 0x288, &sp8);
        this->f288 = -this->f288;
        unsigned long lvl;
        if (this->f288 > this->f280) {
            if (this->f288 > this->f284) {
                lvl = 2;
            } else {
                lvl = 1;
            }
        } else {
            lvl = 0;
        }
        this->i28c = 1UL << (lvl + 0x10);
    }
    unsigned long flag = 0;
    if (c0 != 0) {
        if (this->f288 < this->f27c) {
            if (0.0f != this->f270) {
                flag = 1;
            } else if (0.0f != this->f268) {
                flag = 1;
            }
        }
    }
    if (this->i2c8 != 0) {
        fn_80245C48(this);
    } else {
        if (flag != 0 || this->i2cc != 0) {
            this->UpdateVeg(flag);
        }
    }
    if (this->f288 <= this->f4c) return;
    this->DrawVeg(vi);
}

// ---- 0x80248E54: K3D_veg::DrawVeg(K3D_VisualInstance*): sets the render root from vi and the veg matrix, then for
// every unit makes (or reuses) its K3D_VisualInstance from the pool lbl_8054DF60, updates it, and runs the entry
// callbacks through the render device at root+0x104.
// NONMATCHING: 85% block layout of the pool search and the entry loops; register allocation of the unit pointers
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
#define DEV_VT(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))

void K3D_veg::DrawVeg(K3D_VisualInstance* vi) {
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
        if ((char*)this + 0x1AC != (char*)this + 0x54) {
            memcpy((char*)this + 0x1AC, (char*)this + 0x54, 0x90);
        }
        float f1b = this->f278;
        *(float*)((char*)this + 0x234) = *(float*)((char*)this + 0x234) - f31 * f1b;
        K3D_ROOT_P(0x440) = (char*)this + 0x1AC;
        fn_80280050(lbl_8054E178, (char*)this + 0x1AC, f1b);
        ((K3D_S*)lbl_8054E178)->SetWorldMatrix((const MTH_tt_TrMatrix*)((char*)this + 0x1AC));
    } else {
        K3D_ROOT_P(0x440) = (char*)vi + 0x28;
        fn_80280050(lbl_8054E178, (char*)this + 0x54, f1);
        ((K3D_S*)lbl_8054E178)->SetWorldMatrix((const MTH_tt_TrMatrix*)((char*)vi + 0x28));
    }
    if (this->fmt28 == 0) {
        this->vf6();
    }
    if (vi != 0 && *(unsigned long*)((char*)vi + 0x148) == 0) {
        vi = 0;
    }
    K3D_ROOT_P(0x430) = vi;
    {
        void* t = K3D_ROOT_P(0x430);
        K3D_ROOT_W(0x428) = t ? *(unsigned char*)((char*)t + 0xCC) : 0;
    }
    K3D_ROOT_W(0x41C) = K3D_ROOT_W(0x41C) & 0xF3F9F7E3;
    K3D_ROOT_W(0x19E5C) = (unsigned long)this->fmt28;
    K3D_ROOT_P(0x42C) = this;

    unsigned long off = 0;
    for (unsigned long i = 0; i < this->nunits; i++, off += 0x144) {
        K3D_VegUnit* uu = (K3D_VegUnit*)((char*)this->units + off);
        char* u = (char*)uu;
        if ((*(unsigned long*)(u + 0xE0) & this->i28c) != 0) {
            if (*(void**)(u + 0x20) != 0) {
                if (*(void**)(u + 0x1C) == 0) {
                    K3D_VisPool* pool = (K3D_VisPool*)lbl_8054DF60;
                    void* elem = 0;
                    unsigned long idx = 0;
                    for (;;) {
                        if (idx >= pool->count) {
                            unsigned long e = pool->align;
                            unsigned long r6 = 0x10 - ((0x10 / e) * e);
                            unsigned long pad = (r6 != 0) ? (e - r6) : 0;
                            unsigned long hdr = pad + 0x10;
                            unsigned long size = hdr + pool->perBlock * 0x180;
                            unsigned long* tbl = fn_802CC540(0);
                            unsigned long oidx = tbl ? tbl[*(unsigned long*)((char*)lbl_804A807C + 0x388)] : 0;
                            void* owner = *(void**)((char*)lbl_804A807C + oidx * 0x2C + 0x3C);
                            char* blk = (char*)fn_800401B0(lbl_804A807C, size, e, owner);
                            if (blk != 0) {
                                *(unsigned long*)(blk + 0) = 0;
                                *(unsigned long*)(blk + 4) = pool->perBlock;
                                *(unsigned long*)(blk + 8) = 0;
                                char* first = blk + hdr;
                                *(char**)(blk + 0xC) = (first != 0) ? first : blk + 0x10;
                                char* it = *(char**)(blk + 0xC);
                                unsigned long n = pool->perBlock - 1;
                                for (unsigned long j = 0; j < n; j++) {
                                    *(unsigned long*)it = j + 1;
                                    it += 0x180;
                                }
                                *(long*)it = -1;
                            }
                            long grow_ok = 1;
                            if (pool->table == 0 || pool->count == pool->cap) {
                                unsigned long cap = pool->cap;
                                unsigned long nn = ((cap * 3) >> 1) + 4;
                                unsigned long c2 = cap * 2;
                                if (nn > c2) {
                                    nn = c2;
                                }
                                if (nn < 4) {
                                    nn = 4;
                                }
                                grow_ok = fn_80168958(pool, nn);
                            }
                            if (grow_ok != 0) {
                                pool->table[pool->count] = blk;
                                unsigned long n2 = pool->count + 1;
                                if (n2 > pool->cap) {
                                    fn_80168958(pool, n2);
                                }
                                pool->count = n2;
                            }
                            elem = fn_80168918(pool->table[pool->count - 1]);
                            break;
                        }
                        elem = fn_80168918(pool->table[idx]);
                        if (elem != 0) {
                            break;
                        }
                        idx++;
                    }
                    if (elem != 0) {
                        elem = __ct__18K3D_VisualInstanceFv(elem);
                    }
                    *(void**)(u + 0x1C) = elem;
                    K3D_VisualInstance* nv = (K3D_VisualInstance*)elem;
                    nv->Duplicate(*(const K3D_VisualInstance*)((char*)this + 0x2C));
                    *(unsigned long*)((char*)elem + 0x14) = 0xC42F5;
                    nv->UpdateInternalDrawMask();
                    if (*(unsigned long*)(u + 0xDC) != 0) {
                        nv->SetOneRLI((long)*(unsigned long*)(u + 0xDC));
                        *(unsigned long*)((char*)elem + 0x10) |= 0x40000000;
                    } else {
                        nv->ForceUseNoRLI();
                        *(unsigned long*)((char*)elem + 0x10) &= 0xBFFFFFFF;
                    }
                    ((K3D_GraphicInstance*)elem)->SetBV((BV_BoundingVolume*)*(void**)((char*)this + 0x30));
                }
                ((K3D_GraphicInstance*)*(void**)(u + 0x1C))->SetMatrix(*(const MTH_tt_TrMatrix*)((char*)vi + 0x28));
                ((void (*)(void*, void*))DEV_VT(*(void**)(u + 0x20), 0x48))(*(void**)(u + 0x20), *(void**)(u + 0x1C));
                K3D_ROOT_P(0x430) = vi;
                K3D_ROOT_W(0x418) = *(unsigned long*)((char*)vi + 0xC4);
                {
                    void* t = K3D_ROOT_P(0x430);
                    K3D_ROOT_W(0x428) = t ? *(unsigned char*)((char*)t + 0xCC) : 0;
                }
            }
            if (*(unsigned long*)(u + 0x140) != 0 && (*(unsigned long*)(u + 0xE0) & this->i28c) != 0) {
                K3D_ROOT_P(0x430) = vi;
                {
                    void* t = K3D_ROOT_P(0x430);
                    K3D_ROOT_W(0x428) = t ? *(unsigned char*)((char*)t + 0xCC) : 0;
                }
                uu->SetVegGeometry((K3D_VertexFormat*)this->fmt28);
                void* dev = K3D_ROOT_P(0x104);
                ((void (*)(void*))DEV_VT(dev, 0x2C))(dev);
                unsigned short* ep = (unsigned short*)(u + 8);
                unsigned short* eend = (unsigned short*)(u + 0x18);
                K3D_ROOT_W(0x410) = *(unsigned long*)(u + 4);
                unsigned long k = 0;
                if (K3D_ROOT_P(0x454) == 0 || *(unsigned short*)((char*)K3D_ROOT_P(0x454) + 2) == 0) {
                    for (; ep < eend; ep += 2, k++) {
                        if (ep[1] != 0) {
                            void* x = fn_802817DC(lbl_8054E178, vi);
                            void* d = K3D_ROOT_P(0x104);
                            ((void (*)(void*, unsigned long, void*, void*))DEV_VT(d, 0x34))(d, k, x, lbl_8054E178);
                        }
                    }
                } else {
                    for (; ep < eend; ep += 2, k++) {
                        if (ep[1] != 0) {
                            void* obj = fn_8022AAD8(K3D_ROOT_P(0x454), k, ep[0], vi);
                            void* d = K3D_ROOT_P(0x104);
                            if ((*(unsigned long*)((char*)obj + 0x18) & *(unsigned long*)((char*)d + 0x14)) != 0) {
                                ((void (*)(void*, unsigned long, void*, void*))DEV_VT(d, 0x34))(d, k, obj, lbl_8054E178);
                            }
                        }
                    }
                }
                void* dv = K3D_ROOT_P(0x104);
                ((void (*)(void*))DEV_VT(dv, 0x30))(dv);
            }
        }
    }
    K3D_ROOT_P(0x430) = 0;
}

// ---- 0x80249484: K3D_VegUnit::SetVegGeometry(K3D_VertexFormat*)
// NONMATCHING: 99.8% argument register order of the K3D vtable call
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
    K3DVFn fn = *(K3DVFn*)(*(char**)lbl_8054E178 + 0xd4);
    fn(lbl_8054E178, fmt, this->p4, this, 1);
}

// ---- 0x80249534: fn_80249534(self, geom, buf, nrm, count, cb, arg, pass): hashed jitter test per vertex,
// pass 0 counts the points, pass 1 writes them into self's point buffer (0x1C per point)
// NONMATCHING: 81% loop-variable register allocation and the a3/a4/cb parameter spill slots
extern "C" void fn_80249534(void* self, void* geom, void* buf, long a3, long a4, void (*cb)(), long a6, long a7) {
    unsigned char* s = (unsigned char*)self;
    long sp8 = a6;
    long spC = a7;
    unsigned long ar27 = 0;
    unsigned long ar26 = 0;
    unsigned long ar25 = 0;
    unsigned long key = *(unsigned long*)(s + 0x2C);
    if (key != 0) {
        long idx = fn_8025119C(geom, key);
        if (idx != -1) {
            ar27 = *(unsigned long*)(*(char**)((char*)geom + 0x48) + idx * 0x14 + 0xC);
        }
    }
    key = *(unsigned long*)(s + 0x38);
    if (key != 0) {
        long idx = fn_8025119C(geom, key);
        if (idx != -1) {
            ar26 = *(unsigned long*)(*(char**)((char*)geom + 0x48) + idx * 0x14 + 0xC);
        }
    }
    key = *(unsigned long*)(s + 0x3C);
    if (key != 0) {
        long idx = fn_8025119C(geom, key);
        if (idx != -1) {
            ar25 = *(unsigned long*)(*(char**)((char*)geom + 0x48) + idx * 0x14 + 0xC);
        }
    }
    unsigned long* v = (unsigned long*)buf;
    unsigned long* vend = (unsigned long*)((char*)buf + a4 * 0xc);
    float* nrm = (float*)a3;
    unsigned long k = 0;
    unsigned long off = 0;
    unsigned long i = 0;
    unsigned long seed = 0;
    unsigned long w29 = 0;
    while (v != vend) {
        unsigned long t = i ^ seed;
        unsigned long u = t * t * 0x3D73 + 0xC0AE5;
        unsigned long hh = t * u + 0x5208DD0D;
        unsigned long hp = hh & 0x7FFFFFFF;
        unsigned long r20 = 0;
        float x = fn_80016250(1.0f - (float)hp / 1073741800.0f);
        if (x > *(float*)(s + 0x34)) goto next;
        if (ar27 != 0) {
            r20 = *(unsigned long*)(ar27 + w29);
            if (s[0x30] == 1 && (r20 >> 24) == 0) goto next;
            if (s[0x33] == 1 && ((r20 >> 16) & 0xff) == 0) goto next;
            if (s[0x32] == 1 && ((r20 >> 8) & 0xff) == 0) goto next;
            if (s[0x31] == 1 && (r20 & 0xff) == 0) goto next;
        }
        if (a7 != 0) {
            if (k < 0x2710) {
                unsigned char* elem = *(unsigned char**)(s + 0xD0) + off;
                MTH_M_VecCopy((MTH_tt_Vector3*)elem, (MTH_tt_Vector3*)v);
                fn_802498D8((unsigned long*)(elem + 0xC), nrm);
                *(short*)(elem + 0x10) = 0;
                *(unsigned char*)(elem + 0x12) = (unsigned char)*v;
                *(unsigned char*)(elem + 0x13) = 0;
                if (ar26 != 0) {
                    *(unsigned long*)(elem + 0x14) = *(unsigned long*)(ar26 + w29);
                } else {
                    *(long*)(elem + 0x14) = -1;
                }
                if (ar25 != 0) {
                    *(unsigned long*)(elem + 0x18) = *(unsigned long*)(ar25 + w29);
                } else {
                    *(long*)(elem + 0x18) = -1;
                }
                *(unsigned char*)(elem + 0x13) = 0xFF;
                if (ar27 != 0) {
                    if (s[0x30] == 2) elem[0x13] = (unsigned char)(r20 >> 24);
                    if (s[0x31] == 2) elem[0x13] = (unsigned char)((r20 >> 16) & 0xff);
                    if (s[0x32] == 2) elem[0x13] = (unsigned char)((r20 >> 8) & 0xff);
                    if (s[0x33] == 2) elem[0x13] = (unsigned char)(r20 & 0xff);
                }
            }
        }
        k++;
        off += 0x1c;
    next:
        v += 3;
        nrm += 3;
        i++;
        seed += 0x2000;
        w29 += 4;
    }
    if (spC == 0) {
        if (k >= 0x2710) {
            k = 0x2710;
        }
        fn_802499DC((char*)self + 0xD0, k);
        fn_80249534(self, geom, buf, a3, a4, cb, sp8, 1);
    } else {
        ((void (*)(void*, long))cb)(self, sp8);
    }
}

// ---- 0x802498D8: fn_802498D8(unsigned long* out, float* v): packs three channels as 8-bit values
// NONMATCHING: 97% fsel operand order and register of the clamped value
extern "C" void fn_802498D8(unsigned long* out, float* v) {
    float a0 = -1.0f - v[0];
    float c0 = (float)__fsel(a0, -1.0, v[0]);
    float t0 = c0 - 1.0f;
    c0 = (float)__fsel(t0, 1.0, c0);
    unsigned long x0 = fn_802A61DC(120.0f * c0 + 128.0f);
    float a1 = -1.0f - v[1];
    float c1 = (float)__fsel(a1, -1.0, v[1]);
    float t1 = c1 - 1.0f;
    c1 = (float)__fsel(t1, 1.0, c1);
    unsigned long x1 = fn_802A61DC(120.0f * c1 + 128.0f);
    float a2 = -1.0f - v[2];
    float c2 = (float)__fsel(a2, -1.0, v[2]);
    float t2 = c2 - 1.0f;
    c2 = (float)__fsel(t2, 1.0, c2);
    unsigned long x2 = fn_802A61DC(120.0f * c2 + 128.0f);
    unsigned long hi = (x2 << 16) | x0;
    *out = hi | (x1 << 8);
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

// ---- 0x80249A9C is not written yet.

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
