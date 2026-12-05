// K3D_ShadowInstance functions (main.dol 0x80265A6C-0x80266108, packet D0287).
#include "LyN/lyn.h"

struct MTH_tt_Vector4 { float x, y, z, w; };
struct MTH_tt_TrMatrix { char p0[0x80]; MTH_tt_Vector3 t; unsigned long flags; };   // translation +0x80, flags +0x8C (bit 0: use the +0 matrix, else +0x40)

struct BV_BoundingVolume { void Release(); };
struct BV_OOBox { char p0[0x0C]; unsigned long refs; char p10[0x0C]; float e[3]; };   // refs +0x0C, center +0x10, extents +0x1C (size 0x28)
struct K3D_VisualInstance;

typedef void (*K3D_VFunc_)(void*);

extern "C" void Duplicate__19K3D_GraphicInstanceFRC19K3D_GraphicInstance(void* self, const void* src);
extern "C" void SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(void* self, void* bv);
extern "C" void fn_80025170(void* p);
extern "C" void fn_80036CC0(void* dst, const void* src);
extern "C" void fn_8027DA78(void* p);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void* fn_800B8378(long size);
extern "C" void __ct__8BV_OOBoxFv(void* p);
extern "C" void* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(void* d, const void* s);
extern "C" char* lbl_8054E178;
extern char lbl_804A807C[0x480];
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8027E3B4(void* p);
typedef void (*K3D_VFuncUL_)(void*, unsigned long);

// K3D_ShadowInstance: vptr +0x00, size 0x158. Standalone: the base K3D_GraphicInstance is called by its symbol.
struct K3D_ShadowInstance {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(long flag);                                // slot 3 (+0x0C)
    virtual void vf4();
    virtual void vf5();
    BV_OOBox* box;                                              // +0x04
    char p08[0xB8 - 0x08];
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
    void CleanIfOld(unsigned long t);
    long b_Contains(K3D_VisualInstance* vi);
    void Render();
};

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

// 0x80265AC8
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
    MTH_M_VecCopy(&v13C, &src.v13C);
    n148 = src.n148;
    b14C = src.b14C;
    b14D = src.b14D;
    n150 = src.n150;
    n154 = src.n154;
}

// 0x80265BA4
long K3D_ShadowInstance::b_IsMergeable(const K3D_ShadowInstance* o) const {
    long r25 = 0, r26 = 0, r27 = 0, r28 = 0, r6 = 0, r29 = 0, r30 = 0, r31 = 0, r12 = 0, r11 = 0, r10 = 0, r9 = 0, r8 = 0, r7 = 0;
    if ((d0 & ~0x02000000UL) == (o->d0 & ~0x02000000UL)) {
        if (n118 == o->n118) r25 = 1;
    }
    if (r25 && f120 == o->f120) r26 = 1;
    if (r26 && f124 == o->f124) r27 = 1;
    if (r27 && f130 == o->f130) r28 = 1;
    if (r28 && f134 == o->f134) r6 = 1;
    if (r6) {
        r6 = 0;
        if (!(d0 & 0x01000000UL)) r6 = 1;
        else if (n138 == o->n138) r6 = 1;
    }
    if (r6) r29 = 1;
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
        fn_8027DA78(lbl_8054E178 + 0x498);
        n11C = 0;
        n118 = 0;
    }
}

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
            if (nb) __ct__8BV_OOBoxFv(nb);
            box = nb;
        }
        BV_OOBox* me = box;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((char*)me + 0x10, (char*)bv + 0x10);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((char*)me + 0x1C, (char*)bv + 0x1C);
        float s = f12C + f130;
        me->e[0] = me->e[0] + s;
        me->e[1] = me->e[1] + s;
        me->e[2] = me->e[2] + s;
        K3D_VFunc_* vt = *(K3D_VFunc_**)((char*)me + 4);
        vt[5](me);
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
    vf3(0);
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
            MTH_Vec4Lerp((MTH_tt_Vector4*)((char*)self + 0xD8), (MTH_tt_Vector4*)((char*)self + 0xD8), (MTH_tt_Vector4*)((char*)e + 0xD8), 0.5f);
            MTH_Vec4Lerp((MTH_tt_Vector4*)((char*)self + 0xE8), (MTH_tt_Vector4*)((char*)self + 0xE8), (MTH_tt_Vector4*)((char*)e + 0xE8), 0.5f);
            MTH_Vec4Lerp((MTH_tt_Vector4*)((char*)self + 0xF8), (MTH_tt_Vector4*)((char*)self + 0xF8), (MTH_tt_Vector4*)((char*)e + 0xF8), 0.5f);
            MTH_Vec4Lerp((MTH_tt_Vector4*)((char*)self + 0x108), (MTH_tt_Vector4*)((char*)self + 0x108), (MTH_tt_Vector4*)((char*)e + 0x108), 0.5f);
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

// 0x80266374
void K3D_ShadowInstance::CleanIfOld(unsigned long t) {
    if (vi != 0) {
        K3D_VFuncUL_* vt = *(K3D_VFuncUL_**)vi;
        vt[6](vi, t);
    }
    for (unsigned long i = 0; i < count; i++) {
        K3D_ShadowInstance* e = *(K3D_ShadowInstance**)((char*)base + i * stride);
        K3D_VFuncUL_* vt = *(K3D_VFuncUL_**)e;
        vt[6](e, t);
    }
}

// 0x802663FC
long K3D_ShadowInstance::b_Contains(K3D_VisualInstance* v) {
    if (vi == (void*)v) return 1;
    for (unsigned long i = 0; i < count; i++) {
        K3D_ShadowInstance* e = *(K3D_ShadowInstance**)((char*)base + i * stride);
        if (e->b_Contains(v) != 0) return 1;
    }
    return 0;
}

// 0x80266480
void K3D_ShadowInstance::Render() {
    if (vi != 0) {
        void* vis = *(void**)((char*)vi + 0xBC);
        if (vis != 0) {
            K3D_VFunc_* vt = *(K3D_VFunc_**)vis;
            vt[18](vis);
        }
    }
    for (unsigned long i = 0; i < count; i++) {
        K3D_ShadowInstance* e = *(K3D_ShadowInstance**)((char*)base + i * stride);
        e->Render();
    }
}

struct K3D_VisualInstance {                                     // fields used by the lightmap/sorting-plane code
    char p0[0xF4];
    void* lightmap;                                             // +0xF4
    void* sortPlane;                                            // +0xF8
    void DestroyLightmap();
    void DestroySortingPlane();
};

// 0x8026662C
void K3D_VisualInstance::DestroyLightmap() {
    if (lightmap != 0) {
        fn_8027E3B4(lbl_8054E178);
        lightmap = 0;
    }
}

// 0x80266738
void K3D_VisualInstance::DestroySortingPlane() {
    if (sortPlane != 0) {
        fn_800403C4(lbl_804A807C, sortPlane);
        sortPlane = 0;
    }
}
