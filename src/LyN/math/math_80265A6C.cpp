// K3D_ShadowInstance functions (main.dol 0x80265A6C-0x80266108, packet D0287).
// K3D_VisualInstance functions (main.dol 0x802664FC-0x80266CA8, packet D0287).
#include "LyN/lyn.h"

struct MTH_tt_Vector4 { float x, y, z, w; };
struct MTH_tt_TrMatrix { char p0[0x80]; MTH_tt_Vector3 t; unsigned long flags; };   // translation +0x80, flags +0x8C (bit 0: use the +0 matrix, else +0x40)
struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };  // 0x24 bytes

struct K3D_geometric_tt_SortingPlane_;
struct BV_BoundingVolume { void Release(); };
struct BV_OOBox { char p0[0x0C]; unsigned long refs; char p10[0x0C]; float e[3]; };   // refs +0x0C, center +0x10, extents +0x1C (size 0x28)
struct K3D_VisualInstance;

typedef void (*K3D_VFunc_)(void*);
// Bounding volumes: one data word, then the vptr at +0x04 (vtable +0x14 = Update after an edit, +0x34 = GetBox).
struct BV_Head_ { unsigned long w0; };
struct BV_V_ : BV_Head_ {
    virtual void vf0(); virtual void vf1(); virtual void vf2();
    virtual void Update();                                      // +0x14
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual void vf9(); virtual void vf10();
    virtual void GetBox(MTH_tt_Box* out);                       // +0x34
};
typedef void (*K3D_VFuncBox_)(void*, MTH_tt_Box*);

extern "C" void Duplicate__19K3D_GraphicInstanceFRC19K3D_GraphicInstance(void* self, const void* src);
extern "C" void SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(void* self, void* bv);
extern "C" void fn_80025170(void* p);
extern "C" void fn_80036CC0(void* dst, const void* src);
extern "C" void fn_8027DA78(void* texMgr, void* tex);      // releases a texture reference
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void* fn_800B8378(long size);
extern "C" void* __ct__8BV_OOBoxFv(void* p);
extern "C" void* __ct__8BV_OOBoxFRC10MTH_tt_Box(void* self, const MTH_tt_Box* b);
extern "C" void* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(void* d, const void* s);
extern "C" char* lbl_8054E178;
extern char lbl_804A807C[0x480];
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8027E3B4(void* k3d, void* tex);         // = fn_8027DA78(k3d + 0x498, tex)
typedef void (*K3D_VFuncL_)(void*, long);

void MTH_TransformBox(const MTH_tt_Box* in, MTH_tt_Box* out, const MTH_tt_Matrix44* m);
void MTH_SetDefaultBox(MTH_tt_Box* b);

// K3D_ShadowInstance: vptr +0x00, size 0x158. Standalone: the base K3D_GraphicInstance is called by its symbol.
struct K3D_ShadowInstance {
    // vtable (__vt__18K3D_ShadowInstance): +0x08 dtor (fn_802657CC), +0x0C UpdateBVChange, +0x10 fn_800FAB78,
    // +0x14 Preprocess, +0x18 CleanIfOld, +0x1C GetSortInfo (K3D_GraphicInstance's).
    virtual void vf0();                                         // +0x08 destructor
    virtual void UpdateBVChange(BV_BoundingVolume* bv);         // +0x0C
    virtual void vf2();                                         // +0x10
    virtual void Preprocess(unsigned long t);                   // +0x14
    virtual void CleanIfOld(unsigned long t);                   // +0x18
    BV_OOBox* box;                                              // +0x04
    char p08[0x0C - 0x08];
    unsigned long timeStamp;                                    // +0x0C (set by Preprocess)
    char p10[0x24 - 0x10];
    float f24;                                                  // +0x24 (set by Preprocess when lbl_8054E178 + 0x1AAB8 <= 1)
    char p28[0xB8 - 0x28];
    void* vi;                                                   // +0xB8 K3D_VisualInstance*
    void* base;                                                 // +0xBC entry array
    unsigned long stride;                                       // +0xC0
    char pC4[0xC8 - 0xC4];
    unsigned long count;                                        // +0xC8
    char pCC[4];
    unsigned long d0;                                           // +0xD0 (0x10000000 = matrix dirty)
    BV_BoundingVolume* bv;                                      // +0xD4 (really BV_OOBox*)
    MTH_tt_Matrix44 mat;                                        // +0xD8 .. +0x117
    unsigned long n118;                                         // +0x118
    unsigned long n11C;                                         // +0x11C
    float f120, f124, f128, f12C, f130, f134;                   // +0x120-0x134
    unsigned long n138;                                         // +0x138
    MTH_tt_Vector3 v13C;                                        // +0x13C..+0x147
    unsigned long n148;                                         // +0x148
    unsigned char b14C, b14D;                                   // +0x14C, +0x14D
    unsigned long n150, n154;                                   // +0x150, +0x154

    void ReleaseTexture();
    void SetBox(BV_OOBox* b);
    void SetMatrix(const MTH_tt_TrMatrix* m);
    void DuplicateShadow(const K3D_ShadowInstance& src);
    void Duplicate(const K3D_ShadowInstance& src);
    long b_IsMergeable(const K3D_ShadowInstance* o) const;
    long b_Contains(K3D_VisualInstance* vi);
    void Render();
};

// Virtual interface shared by the K3D_GraphicInstance family (used for the K3D_VisualInstance at +0xB8).
struct K3D_GraphicInstanceV_ {
    virtual void vf0();                                         // +0x08 destructor
    virtual void UpdateBVChange(BV_BoundingVolume* bv);         // +0x0C
    virtual void vf2();                                         // +0x10
    virtual void Preprocess(unsigned long t);                   // +0x14
    virtual void CleanIfOld(unsigned long t);                   // +0x18
};

// K3D_VisualInstance (fields known from the ctor, dtor and the functions below; the rest is padding).
struct K3D_VisualInstance {
    void* vptr;                                                 // +0x00 (__vt__18K3D_VisualInstance)
    void* bvis;                                                 // +0x04 (bounding volume: vtable slot 13 = GetBox)
    unsigned long flags8;                                       // +0x08
    unsigned long timeStamp;                                    // +0x0C (compared with ShadowInstance::timeStamp)
    char p10[0x14 - 0x10];
    unsigned long flags14;                                      // +0x14 (0x000C42F5 at construction)
    char p18[0xB8 - 0x18];
    void* p_b8;                                                 // +0xB8
    void* vis;                                                  // +0xBC
    unsigned long zeroC0;                                       // +0xC0
    unsigned long drawMask;                                     // +0xC4
    unsigned long c8;                                           // +0xC8
    unsigned char b_cc, b_cd, b_ce, b_cf;                       // +0xCC..+0xCF
    unsigned char b_d0, b_d1, b_d2, b_d3;                       // +0xD0..+0xD3
    short s_d4, s_d6;                                           // +0xD4, +0xD6
    float f_d8, f_dc;                                           // +0xD8, +0xDC
    unsigned long e0;                                           // +0xE0
    float f_e4, f_e8, f_ec;                                     // +0xE4, +0xE8, +0xEC
    void* gizmos;                                               // +0xF0 (K3D_GizmosArray*)
    void* lightmap;                                             // +0xF4
    void* sortPlane;                                            // +0xF8
    unsigned long fc, f100;                                     // +0xFC, +0x100
    long m104, m108;                                            // +0x104, +0x108 (-1)
    float f_10c, f_110;                                         // +0x10C, +0x110
    long m114;                                                  // +0x114 (1)
    float f_118;                                                // +0x118
    char p11C[0x140 - 0x11C];                                   // +0x11C sub-object (fn_802863F8 / fn_8028642C)
    char pSym[0x148 - 0x140];                                   // +0x140 K3D_SymmetryData
    unsigned long n148;                                         // +0x148 (vertex format)
    unsigned long n14C, n150, n154;                             // dynamic VBs (DestroyAllDynamicVB)
    unsigned long n158;
    unsigned long n15C, n160, n164;                             // dynamic VBs
    long m168;                                                  // +0x168 (-1)
    void* p16C;                                                 // +0x16C (struct with a heap pointer at +0x0C)
    unsigned long n170, n174;
    void* recs;                                                 // +0x178: array of 8-byte records (pointer first)
    unsigned long nRecs;                                        // +0x17C

    void CreateSortingPlane(K3D_geometric_tt_SortingPlane_* src);
    void DestroyLightmap();
    void DestroySortingPlane();
    void DestroyAllDynamicVB();
    void UpdateInternalDrawMask();
};

struct K3D_VIRec_ { void* p; unsigned long x; };               // +0x178 record
struct K3D_DynPoolBlock_ { unsigned long freeHead; unsigned long cap; unsigned long used; char* base; inline bool b_FreeItem(void* p); };   // 0x180-byte slots
struct K3D_DynPoolDir_ { K3D_DynPoolBlock_** blocks; unsigned long count; unsigned long capacity; inline __attribute__((always_inline)) void FreeItem(void* p); };        // "[TOOdynpool]"
struct K3D_PoolElem_ { virtual void Destroy(long flags); };                                                  // pooled element: deleting destructor in vtable slot +0x08

extern "C" void ReleaseVertexFormat__23K3D_VertexFormatManagerFP16K3D_VertexFormat(void* mgr, void* fmt);
extern "C" void UnlinkClientInstance__15K3D_GizmosArrayFP18K3D_VisualInstance(void* gizmos, void* vis);
extern "C" void InvalidateAllColorVertexBuffer__18K3D_VisualInstanceFv(void* self);
extern "C" void __dt__16K3D_SymmetryDataFv(void* self, long flag);
extern "C" void __dt__19K3D_GraphicInstanceFv(void* self, long flag);
extern "C" void fn_8028642C(void* p, long flag);
extern "C" void fn_8022F37C(void* p);
extern "C" void fn_80277034(void* mgr, void* vb);
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long tag);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long tag);
extern "C" void* fn_802CC540(long v);
extern "C" void fn_8001594C(void* v);   // zero a vector
extern "C" unsigned long fn_8028259C(void* k3d);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void fn_80264780(void* inst, unsigned long v);
extern "C" void fn_802863F8(void* self);
extern "C" void __ct__16K3D_SymmetryDataFv(void* self);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern char __vt__18K3D_VisualInstance[];
extern K3D_DynPoolDir_* lbl_8054DF60;
extern float lbl_8054E0E8;

void MTH_Vec4Lerp(MTH_tt_Vector4* out, const MTH_tt_Vector4* a, const MTH_tt_Vector4* b, float t);
void* MTH_TrMatrixExtractMatrix44(MTH_tt_Matrix44* out, const MTH_tt_TrMatrix* in);
extern "C" void fn_80265FE4(K3D_ShadowInstance* self);
// 0x80265A6C
void K3D_ShadowInstance::Duplicate(const K3D_ShadowInstance& src) {
    Duplicate__19K3D_GraphicInstanceFRC19K3D_GraphicInstance(this, &src);
    fn_80025170((char*)this + 0xBC);
    SetBox((BV_OOBox*)src.bv);
    fn_80036CC0((char*)this + 0xD8, (const char*)&src + 0xD8);
    DuplicateShadow(src);
}

// 0x80265AC8 (the Vector3 copy is a two-register psq_l/psq_l/psq_st/psq_st block, scheduled with the field copies)
void K3D_ShadowInstance::DuplicateShadow(const K3D_ShadowInstance& src) {
    d0 = src.d0 | 0x02000000;
    if (n118 != src.n118) {
        ReleaseTexture();
        n118 = src.n118;
        n11C = src.n11C;
        LOA_AddRefToAddress__FPvl((void*)src.n11C, 1);
    }
    f120 = src.f120;
    f124 = src.f124;
    f128 = src.f128;
    f12C = src.f12C;
    f130 = src.f130;
    f134 = src.f134;
    n138 = src.n138;
    {
        register const MTH_tt_Vector3* vs = &src.v13C;
        register MTH_tt_Vector3* vd = &v13C;
        register float vb, va;
        asm {
            psq_l va, 0(vs), 0, 0
            psq_l vb, 8(vs), 1, 0
            psq_st va, 0(vd), 0, 0
            psq_st vb, 8(vd), 1, 0
        }
    }
    n148 = src.n148;
    b14C = src.b14C;
    b14D = src.b14D;
    n150 = src.n150;
    n154 = src.n154;
}

// 0x80265BA4
// Compares the render state field by field: every stage is its own flag variable (named by the register it lives in),
// all cleared first. The flag declaration order (r6 first, assigned after the others) fixes the register numbering.
long K3D_ShadowInstance::b_IsMergeable(const K3D_ShadowInstance* o) const {
    long r6;
    long r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r31 = 0, r30 = 0, r29 = 0;
    r6 = 0;
    long r28 = 0, r27 = 0, r26 = 0, r25 = 0;
    unsigned long dd = d0;
    if ((dd & ~0x02000000UL) == (o->d0 & ~0x02000000UL)) {
        if (n118 == o->n118) r25 = 1;
    }
    if (r25 && f120 == o->f120) r26 = 1;
    if (r26 && f124 == o->f124) r27 = 1;
    if (r27 && f130 == o->f130) r28 = 1;
    if (r28 && f134 == o->f134) r6 = 1;
    if (r6) {
        r6 = 0;
        if (!(dd & 0x01000000UL) || n138 == o->n138) r6 = 1;
        if (r6) r29 = 1;
    }
    if (r29 && f12C == o->f12C) r30 = 1;
    if (r30 && v13C.x == o->v13C.x) r31 = 1;
    if (r31 && v13C.y == o->v13C.y) r12 = 1;
    if (r12 && v13C.z == o->v13C.z) r11 = 1;
    if (r11 && f128 == o->f128) r10 = 1;
    if (r10 && n148 == o->n148) r9 = 1;
    if (r9 && b14C == o->b14C) r8 = 1;
    if (r8 && n150 == o->n150) r7 = 1;
    return r7;
}

// 0x80265DC0
void K3D_ShadowInstance::ReleaseTexture() {
    if (n11C != 0) {
        fn_8027DA78(lbl_8054E178 + 0x498, (void*)n11C);
        n11C = 0;
        n118 = 0;
    }
}

// NONMATCHING: 99.1% only the float register numbering of the extent add differs (asm block with fixed f0/f1/f4; compiler-allocated registers give 98.5%); logic verified
// 0x80265E0C
void K3D_ShadowInstance::SetBox(BV_OOBox* b) {
    if ((BV_OOBox*)bv != b) {
        if (bv) bv->Release();
        bv = (BV_BoundingVolume*)b;
        if (b) b->refs++;
    }
    if (bv) {
        if (box == 0) {
            BV_OOBox* nb = (BV_OOBox*)fn_800B8378(0x28);
            if (nb) nb = (BV_OOBox*)__ct__8BV_OOBoxFv(nb);
            box = nb;
        }
        BV_OOBox* me = box;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((char*)me + 0x10, (char*)bv + 0x10);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((char*)me + 0x1C, (char*)bv + 0x1C);
        float s = f12C + f130;
        register float* pe = &me->e[0];
        register float rs = s;
        float e2 = me->e[2];
        asm {
            lfs f1, 0x4(pe)
            lfs f0, 0x0(pe)
            fadds f4, f1, rs
            fadds f0, f0, rs
            ps_merge00 f0, f0, f4
            psq_st f0, 0(pe), 0, 0
        }
        me->e[2] = e2 + s;
        ((BV_V_*)me)->Update();
    } else {
        SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(this, 0);
    }
}

// 0x80265F1C
void K3D_ShadowInstance::SetMatrix(const MTH_tt_TrMatrix* m) {
    if (d0 & 0x10000000UL) {
        MTH_TrMatrixExtractMatrix44(&mat, m);
    } else {
        fn_80265FE4(this);
    }
    UpdateBVChange(0);
}

// 0x80265F7C
void* MTH_TrMatrixExtractMatrix44(MTH_tt_Matrix44* out, const MTH_tt_TrMatrix* in) {
    register const char* s = (in->flags & 1) ? (const char*)in : (const char*)in + 0x40;
    register float* d = (float*)out;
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
    return __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((char*)out + 0x30, &in->t);
}

inline __attribute__((always_inline)) void MTH_Matrix44Lerp_(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b, float t) {
    MTH_Vec4Lerp((MTH_tt_Vector4*)out->m[0], (const MTH_tt_Vector4*)a->m[0], (const MTH_tt_Vector4*)b->m[0], t);
    MTH_Vec4Lerp((MTH_tt_Vector4*)out->m[1], (const MTH_tt_Vector4*)a->m[1], (const MTH_tt_Vector4*)b->m[1], t);
    MTH_Vec4Lerp((MTH_tt_Vector4*)out->m[2], (const MTH_tt_Vector4*)a->m[2], (const MTH_tt_Vector4*)b->m[2], t);
    MTH_Vec4Lerp((MTH_tt_Vector4*)out->m[3], (const MTH_tt_Vector4*)a->m[3], (const MTH_tt_Vector4*)b->m[3], t);
}

// Matrix lerp is an inlined helper (4 row lerps); a plain call sequence schedules the args differently
// 0x80265FE4 (unnamed; R4: K3D_ShadowInstance::ComputeMatrix())
extern "C" void fn_80265FE4(K3D_ShadowInstance* self) {
    unsigned long first = 1;
    if (self->vi != 0) {
        MTH_TrMatrixExtractMatrix44(&self->mat, (const MTH_tt_TrMatrix*)((char*)self->vi + 0x28));
        first = 0;
    }
    for (unsigned long i = 0; i < self->count; i++) {
        K3D_ShadowInstance* e = *(K3D_ShadowInstance**)((char*)self->base + i * self->stride);
        if (first != 0) {
            fn_80036CC0(&self->mat, &e->mat);
            first = 0;
        } else {
            MTH_Matrix44Lerp_(&self->mat, &self->mat, &e->mat, 0.5f);
        }
    }
}

// 0x802660C8
void MTH_Vec4Lerp(MTH_tt_Vector4* out, const MTH_tt_Vector4* a, const MTH_tt_Vector4* b, float t) {
    MTH_tt_Vector4 d;
    register const MTH_tt_Vector4* pa = a;
    register const MTH_tt_Vector4* pb = b;
    register MTH_tt_Vector4* po = out;
    register MTH_tt_Vector4* pd = &d;
    register float rt = t;
    asm {
        psq_l f4, 0(pb), 0, 0
        psq_l f2, 0(pa), 0, 0
        psq_l f3, 8(pb), 0, 0
        psq_l f0, 8(pa), 0, 0
        ps_sub f4, f4, f2
        ps_sub f3, f3, f0
        psq_st f4, 0(pd), 0, 0
        ps_madds0 f2, f4, rt, f2
        psq_st f3, 8(pd), 0, 0
        ps_madds0 f0, f3, rt, f0
        psq_st f2, 0(po), 0, 0
        psq_st f0, 8(po), 0, 0
    }
}

// 0x80266108 (R4 exact: K3D_ShadowInstance::UpdateBVChange(BV_BoundingVolume*); the argument is unused)
void K3D_ShadowInstance::UpdateBVChange(BV_BoundingVolume* unused) {
    MTH_tt_Box tmp;
    MTH_tt_Box acc;
    register char* pl;
    register char* pl2;
    register char* ph;
    register char* ph2;
    BV_OOBox* nb;
    unsigned long first;
    unsigned long i;
    first = 1;
    if (vi != 0) {
        char* vb = *(char**)((char*)vi + 4);
        if (vb != 0) {
            ((BV_V_*)vb)->GetBox(&tmp);
            MTH_TransformBox(&tmp, &acc, (const MTH_tt_Matrix44*)((char*)this + 0xD8));
            first = 0;
        }
    }
    if (count != 0) {
        for (i = 0; i < count; i++) {
            K3D_ShadowInstance* e = *(K3D_ShadowInstance**)((char*)base + i * stride);
            BV_BoundingVolume* eb = e->bv;
            if (eb != 0) {
                if (first != 0) {
                    ((BV_V_*)eb)->GetBox(&acc);
                    first = 0;
                } else {
                    ((BV_V_*)eb)->GetBox(&tmp);
                    // lo = componentwise min, hi = componentwise max (paired-single ps_sub / ps_sel)
                    pl2 = (char*)&tmp + 0xC;
                    pl = (char*)&acc + 0xC;
                    ph2 = (char*)&tmp + 0x18;
                    ph = (char*)&acc + 0x18;
                    // register variables (not fixed f-registers) so the compiler schedules the block like the original;
                    // the declaration order below gives the original f-register numbering. 1/3 = x,y pairs, 2/4 = z.
                    register float c2, b2, a2, c1, b1, a1, b4, a4, c3, b3, a3, c4;
                    asm {
                        psq_l a1, 0(pl), 0, 0
                        psq_l b1, 0(pl2), 0, 0
                        ps_sub c1, a1, b1
                        ps_sel c1, c1, b1, a1
                        psq_st c1, 0(pl), 0, 0
                        psq_l a2, 8(pl), 1, 0
                        psq_l b2, 8(pl2), 1, 0
                        ps_sub c2, a2, b2
                        ps_sel c2, c2, b2, a2
                        psq_st c2, 8(pl), 1, 0
                        psq_l a3, 0(ph), 0, 0
                        psq_l b3, 0(ph2), 0, 0
                        ps_sub c3, a3, b3
                        ps_sel c3, c3, a3, b3
                        psq_st c3, 0(ph), 0, 0
                        psq_l a4, 8(ph), 1, 0
                        psq_l b4, 8(ph2), 1, 0
                        ps_sub c4, a4, b4
                        ps_sel c4, c4, a4, b4
                        psq_st c4, 8(ph), 1, 0
                    }
                }
            }
        }
    }
    if (first != 0) MTH_SetDefaultBox(&acc);
    nb = (BV_OOBox*)fn_800B8378(0x28);
    if (nb) nb = (BV_OOBox*)__ct__8BV_OOBoxFRC10MTH_tt_Box(nb, &acc);
    SetBox(nb);
    ((BV_BoundingVolume*)nb)->Release();
}

// 0x80266298 (R4 exact: K3D_ShadowInstance::Preprocess(unsigned long))
void K3D_ShadowInstance::Preprocess(unsigned long t) {
    timeStamp = t;
    if (*(unsigned long*)(lbl_8054E178 + 0x1AAB8) <= 1) f24 = lbl_8054E0E8;
    if (vi != 0 && t != *(unsigned long*)((char*)vi + 0xC)) {
        ((K3D_GraphicInstanceV_*)vi)->Preprocess(t);
    }
    for (unsigned long i = 0; i < count; i++) {
        K3D_ShadowInstance* e = *(K3D_ShadowInstance**)((char*)base + i * stride);
        if (i == 0) d0 = e->d0 | 0x02000000;
        if (t != e->timeStamp) {
            e->Preprocess(t);
        }
    }
}

// 0x80266374
void K3D_ShadowInstance::CleanIfOld(unsigned long t) {
    if (vi != 0) {
        ((K3D_GraphicInstanceV_*)vi)->CleanIfOld(t);
    }
    for (unsigned long i = 0; i < count; i++) {
        K3D_ShadowInstance* e = *(K3D_ShadowInstance**)((char*)base + i * stride);
        e->CleanIfOld(t);
    }
}

// 0x802663FC
long K3D_ShadowInstance::b_Contains(K3D_VisualInstance* v) {
    if ((void*)v == vi) return 1;
    for (unsigned long i = 0; i < count; i++) {
        K3D_ShadowInstance* e = *(K3D_ShadowInstance**)((char*)base + i * stride);
        if (e->b_Contains(v) != 0) return 1;
    }
    return 0;
}

// Object at K3D_VisualInstance+0xBC: only its Render virtual (vtable +0x48) is used here.
struct K3D_VisObj_ {
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15();
    virtual void Render();                                      // vtable +0x48
};

// 0x80266480
void K3D_ShadowInstance::Render() {
    if (vi != 0) {
        K3D_VisObj_* vis = *(K3D_VisObj_**)((char*)vi + 0xBC);
        if (vis != 0) {
            vis->Render();
        }
    }
    for (unsigned long i = 0; i < count; i++) {
        K3D_ShadowInstance* e = *(K3D_ShadowInstance**)((char*)base + i * stride);
        e->Render();
    }
}

// 0x802664FC (R4 near: K3D_VisualInstance::K3D_VisualInstance())
extern "C" void* __ct__18K3D_VisualInstanceFv(void* self) {
    K3D_VisualInstance* v = (K3D_VisualInstance*)self;
    fn_80264780(self, 0x2002);
    v->vptr = __vt__18K3D_VisualInstance;
    fn_802863F8((char*)self + 0x11C);
    __ct__16K3D_SymmetryDataFv((char*)self + 0x140);
    v->b_d3 = 0x33;
    v->n148 = 0;
    v->m108 = -1;
    v->m104 = -1;
    v->f_10c = 1.0f;
    v->f_110 = 0.0f;
    v->fc = 0;
    v->f100 = 0;
    v->m114 = 1;
    v->f_118 = 0.0f;
    v->p16C = 0;
    v->m168 = -1;
    v->n170 = 0;
    v->lightmap = 0;
    v->sortPlane = 0;
    v->p_b8 = 0;
    v->vis = 0;
    v->zeroC0 = 0;
    v->b_cc = 0;
    v->b_cf = 0;
    v->s_d4 = 0;
    v->s_d6 = 0;
    v->b_ce = 1;
    v->gizmos = 0;
    v->b_d0 = 0xFF;
    v->f_dc = 1.0f;
    v->e0 = 0;
    v->f_e4 = 0.0f;
    v->b_cd = 3;
    v->b_d2 = 0;
    v->f_d8 = 1.0f;
    v->n14C = 0;
    v->n150 = 0;
    v->n154 = 0;
    v->n158 = 0;
    v->n15C = 0;
    v->n160 = 0;
    v->n164 = 0;
    v->nRecs = 0;
    v->recs = 0;
    v->f_e8 = 0.0f;
    v->f_ec = 1.0f;
    v->flags14 = 0xC42F5;
    v->c8 = 0;
    v->b_d1 = 3;
    v->n174 = 0;
    return self;
}

// 0x8026662C
void K3D_VisualInstance::DestroyLightmap() {
    if (lightmap != 0) {
        fn_8027E3B4(lbl_8054E178, lightmap);
        lightmap = 0;
    }
}

// 0x80266670 (R4 near: K3D_VisualInstance::CreateSortingPlane(K3D_geometric_tt_SortingPlane_*))
void K3D_VisualInstance::CreateSortingPlane(K3D_geometric_tt_SortingPlane_* src) {
    if (sortPlane == 0) {
        void* cur = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long k = (cur != 0) ? *(unsigned long*)((char*)cur + *(unsigned long*)(heap + 0x388) * 4) : 0;
        char* rec = heap + k * 0x2C;
        sortPlane = fn_800400DC(heap, 0x1C, *(unsigned long*)(rec + 0x3C));
        if (src != 0) {
            memcpy(sortPlane, src, 0x1C);
        } else {
            fn_8001594C(sortPlane);
            register float* pz = (float*)((char*)sortPlane + 0x0C);
            register float z = 0.0f;
            asm {
                ps_merge00 f1, z, z
                psq_st f1, 0(pz), 0, 0
            }
            *(float*)((char*)sortPlane + 0x14) = 1.0f;
            *((unsigned char*)sortPlane + 0x18) = 0;
        }
    }
}

// 0x80266738
void K3D_VisualInstance::DestroySortingPlane() {
    if (sortPlane != 0) {
        fn_800403C4(lbl_804A807C, sortPlane);
        sortPlane = 0;
    }
}

// 0x80266780
void K3D_VisualInstance::DestroyAllDynamicVB() {
    if (n154 != 0) {
        fn_80277034(*(void**)(lbl_8054E178 + 0x8E0), (void*)n154);
        n154 = 0;
    }
    if (n14C != 0) {
        fn_80277034(*(void**)(lbl_8054E178 + 0x8E0), (void*)n14C);
        n14C = 0;
    }
    if (n150 != 0) {
        fn_80277034(*(void**)(lbl_8054E178 + 0x8E0), (void*)n150);
        n150 = 0;
    }
    if (n15C != 0) {
        fn_80277034(*(void**)(lbl_8054E178 + 0x8E0), (void*)n15C);
        n15C = 0;
    }
    if (n160 != 0) {
        fn_80277034(*(void**)(lbl_8054E178 + 0x8E0), (void*)n160);
        n160 = 0;
    }
    if (n164 != 0) {
        fn_80277034(*(void**)(lbl_8054E178 + 0x8E0), (void*)n164);
        n164 = 0;
    }
}

// TOOdynpool<K3D_VisualInstance>::FreeItem calls the page's own free (PoolHeader::b_FreeItem): two nested inline
// member functions (same template as TOO_80265660.cpp, 0x180-byte items). Nested forced inlining needs the
// always_inline region around the helpers and the caller (see the destructor below).
#pragma push
#pragma always_inline on
inline bool K3D_DynPoolBlock_::b_FreeItem(void* p) {
    unsigned long head;
    unsigned long prev;
    unsigned long cur;
    unsigned long idx;
    idx = (unsigned long)((char*)p - base) / 0x180u;
    if (idx < cap) {
        head = freeHead;
        if (head == -1UL || idx < head) {
            *(unsigned long*)(base + idx * 0x180) = head;
            freeHead = idx;
        } else {
            prev = head;
            cur = *(unsigned long*)(base + head * 0x180);
            while (cur != -1UL && cur < idx) {
                prev = cur;
                cur = *(unsigned long*)(base + cur * 0x180);
            }
            *(unsigned long*)(base + prev * 0x180) = idx;
            *(unsigned long*)(base + idx * 0x180) = cur;
        }
        used = used - 1;
        return true;
    }
    return false;
}

inline void K3D_DynPoolDir_::FreeItem(void* p) {
    K3D_DynPoolDir_* list;
    unsigned long i;
    K3D_DynPoolBlock_* pg2;
    unsigned long fh;
    unsigned long j;
    unsigned long cnt;
    unsigned long off;
    unsigned long last;
    void* np;
    K3D_DynPoolBlock_* pg;
    bool freed;
    i = 0;
    list = this;
    while (i < list->count) {
        pg = list->blocks[i];
        freed = pg->b_FreeItem(p);
        if (freed) {
            if (pg->used != 0) {
                return;
            }
            pg2 = list->blocks[i];
            if (pg2 != 0 && pg2->used != 0) {
                fh = pg2->freeHead;
                j = 0;
                off = 0;
                while (j < pg2->cap) {
                    if (fh == -1UL || j < fh) {
                        ((K3D_PoolElem_*)(pg2->base + off))->Destroy(-1);
                    } else {
                        fh = *(unsigned long*)(pg2->base + fh * 0x180);
                    }
                    j++;
                    off += 0x180;
                }
                pg2->freeHead = 0;
                pg2->used = 0;
            }
            fn_800403C4(lbl_804A807C, list->blocks[i]);
            last = list->count - 1;
            if (i != last) {
                memcpy(&list->blocks[i], &list->blocks[last], 4);
            }
            cnt = list->count - 1;
            if (cnt > list->capacity && cnt != list->capacity) {
                if (list->count > cnt) {
                    list->count = cnt;
                }
                np = fn_80040610(lbl_804A807C, list->blocks, cnt * 4, 0x10);
                if (cnt == 0 || np != 0) {
                    list->blocks = (K3D_DynPoolBlock_**)np;
                    list->capacity = cnt;
                }
            }
            list->count = cnt;
            return;
        } else {
            i++;
        }
    }
    fn_800068C0("[TOOdynpool]ERR1002: Pointer not in pools.\n");
}

// The destructor sits in the always_inline region (for the nested pool free); its calls of the three member functions
// defined above go through their linker names so that the region does not inline them (the original calls them).
extern "C" void DestroyLightmap__18K3D_VisualInstanceFv(K3D_VisualInstance* v);
extern "C" void DestroySortingPlane__18K3D_VisualInstanceFv(K3D_VisualInstance* v);
extern "C" void DestroyAllDynamicVB__18K3D_VisualInstanceFv(K3D_VisualInstance* v);
// NONMATCHING: 99.5% only the saved registers of the recs loop differ (offset r28 / zero copies r27, r31; target r27 / r31, r28);
// the pool free matches with the nested inline form. Loop shapes and zero locals tried: no change.
// 0x80266868 (R4 near: K3D_VisualInstance::~K3D_VisualInstance(), deleting flag in r4)
extern "C" void* __dt__18K3D_VisualInstanceFv(void* self, short flag) {
    K3D_VisualInstance* v = (K3D_VisualInstance*)self;
    if (self != 0) {
    v->vptr = __vt__18K3D_VisualInstance;
    ReleaseVertexFormat__23K3D_VertexFormatManagerFP16K3D_VertexFormat(*(void**)(lbl_8054E178 + 0x19E58), (void*)v->n148);
    v->n148 = 0;
    if (v->gizmos != 0) UnlinkClientInstance__15K3D_GizmosArrayFP18K3D_VisualInstance(v->gizmos, self);
    DestroyLightmap__18K3D_VisualInstanceFv(v);
    DestroySortingPlane__18K3D_VisualInstanceFv(v);
    DestroyAllDynamicVB__18K3D_VisualInstanceFv(v);
    for (unsigned long i = 0; i < v->nRecs; i++) {
        K3D_VIRec_* rs = (K3D_VIRec_*)v->recs;
        *(unsigned long*)((char*)rs[i].p + 0x10) = 0;
        fn_8022F37C(((K3D_VIRec_*)v->recs)[i].p);
        ((K3D_VIRec_*)v->recs)[i].p = 0;
    }
    if (v->recs != 0) {
        fn_800403C4(lbl_804A807C, v->recs);
        v->recs = 0;
    }
    InvalidateAllColorVertexBuffer__18K3D_VisualInstanceFv(self);
    if (v->p16C != 0) {
        fn_800403C4(lbl_804A807C, *(void**)((char*)v->p16C + 0x0C));
        *(void**)((char*)v->p16C + 0x0C) = 0;
        fn_800403C4(lbl_804A807C, v->p16C);
        v->p16C = 0;
    }
    __dt__16K3D_SymmetryDataFv((char*)self + 0x140, -1);
    fn_8028642C((char*)self + 0x11C, -1);
    __dt__19K3D_GraphicInstanceFv(self, 0);
    if (flag > 0) {
        lbl_8054DF60->FreeItem(self);
    }
    }
    return self;
}
#pragma pop

// 0x80266BDC (R4 near: K3D_VisualInstance::UpdateInternalDrawMask())
void K3D_VisualInstance::UpdateInternalDrawMask() {
    unsigned long lo = (flags14 & fn_8028259C(lbl_8054E178)) & 0x000442F5UL;
    unsigned long hi = (flags14 | fn_8028259C(lbl_8054E178)) & 0xFFFBBD0AUL;
    drawMask = lo | hi;
    if ((flags8 & 7) != 0) {
        if (flags8 & 1) drawMask ^= 8;
        if (flags8 & 2) drawMask ^= 8;
        if (flags8 & 4) drawMask ^= 8;
    }
    if (zeroC0 == 0) drawMask |= 0x40000000UL;
}
