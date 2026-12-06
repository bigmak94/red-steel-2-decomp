// ZDE (volume / collision zone object) engine 0x8010AE8C-0x8010C9D4 (packet D0540, part of a larger TU).
// Layout (raw offsets, from the asm):
//   +0x00 vptr; virtual slot 0 (+0x08) = deleting destructor (Destroy calls it with 1),
//   slot 14 (+0x40) = shape refresh, called before every shape test.
//   +0x04 u32 flags (bit 1 = active), +0x0A u16 type (0x13), +0x18 OBJ* owner, +0x20 SnP_Reference* (0 = not registered),
//   +0x24 u8 SnP cell index, +0x25 u8 shape mode (0 = sphere, 1 = box, 2 = box in a rotation-reset matrix, >= 3 = none),
//   +0x26 u8 flags (bit 0 = use the owner matrix as is, bit 1 = disabled), +0x27 u8,
//   +0x28 / +0x2C u32 copies, +0x30 u32 group id (matched against NET +0x48).
//   +0x34 box center (sphere center in sphere mode), +0x40 box lo (sphere radius in sphere mode), +0x4C box hi.
// Query result of a zone (its SnP_Reference at +0x20): +0x6C hit list, +0x70 hit count.
// Hit: +0x00 OBJ*, +0x04 ZDE*, +0x68 u32 flags (bit 2 = skip).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44, MTH_M_VecCopy

#define ZU8(p, o)    (*(unsigned char*)((char*)(p) + (o)))
#define ZU16(p, o)   (*(unsigned short*)((char*)(p) + (o)))
#define ZU32(p, o)   (*(unsigned long*)((char*)(p) + (o)))
#define ZF32(p, o)   (*(float*)((char*)(p) + (o)))
#define ZPTRAT(p, o) (*(char**)((char*)(p) + (o)))

extern char lbl_804A807C[0x10];            // engine heap
extern "C" void fn_800403C4(void* heap, void* p);

struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24
struct MTH_tt_TrMatrix { char m[0x90]; };
struct MDF;
struct OBJ { char* pt_GetMatrixOld(); };
struct ZDE;
struct ZDE_Hit_ { OBJ* obj; ZDE* zde; char pad[0x60]; unsigned long flags68; };
struct ZDE_Axes_ { float a[3][5]; };        // fn_8003A818 output: axis scales at a[0][0], a[1][0], a[2][0]

// NET (group of zones) list hanging off the universe at +0xC.
struct NETList_ { char pad0[0x18]; char* base; unsigned long stride; char pad1[4]; unsigned long count; };
struct NET { void DeleteObj(OBJ*); };

// the target calls b_OBJCanApply with r5 left as it was (the callee's third argument is not set here)
extern "C" long b_OBJCanApply__3ViDFP3OBJPUc(void* universe, OBJ* obj);

struct SnP_Reference { void SetPosOffset(const MTH_tt_Vector3*); void SetOldPosOffset(const MTH_tt_Vector3*); };
struct SnP {
    SnP_Reference* po_GetFreeReference();
    void DestroyRef(SnP_Reference*, unsigned long);
};
struct SnP_Manager {
    unsigned long count;                    // +0x00: number of SnP cells
    static SnP_Manager* po_GetManager();
    SnP* po_GetSnP(unsigned long) const;
};

struct ZDE {
    virtual ~ZDE();                         // slot 0 (+0x08): deleting destructor
    virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();
    virtual void vf5();  virtual void vf6();  virtual void vf7();  virtual void vf8();
    virtual void vf9();  virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13();
    virtual void vf14();                    // slot 14 (+0x40): shape refresh

    static ZDE* spo_GetNewZDEInstance(OBJ*, MDF*);
    static ZDE* spo_GetNewZDEInstance(OBJ*, unsigned long, MDF*);
    ZDE* po_GetNewInstance(OBJ*, MDF*);
    void Destroy(unsigned long, unsigned long);
    void ChangeControlApply(unsigned long, unsigned long);
    void Reinit();
    void InitSnP();
    void AfterMatrixReAlloc();
    void SphereTransformToGlobal(MTH_tt_Vector3* out, float* radius);
    void BoxTransformWithScale(MTH_tt_Vector3* lo_out, MTH_tt_Vector3* hi_out);
    long RegisterToSnPIfApplyable();        // defined with the other ZDE functions
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// ---- externs -----------------------------------------------------------------------------------------------------
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void* fn_802CC540(void* a);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* src, void* dst, unsigned long ul);
extern "C" long fn_80031E0C(void* p);
extern "C" char* fn_8006D108(void* obj, long a, long b);
extern "C" void fn_8003A818(float* axes, void* mtx);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float fn_8001B77C(const MTH_tt_Vector3* v);
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float s);
extern "C" long fn_800205BC(MTH_tt_Vector3* a, float ra, MTH_tt_Vector3* b, float rb);
extern "C" float fn_80038438(float x);     // cos
extern "C" float fn_80038310(float x);     // sin
extern "C" void fn_8010B30C(char* mtx);
extern "C" long fn_8010B0FC(ZDE* self, const MTH_tt_Vector3* pt);
extern "C" long fn_8010B580(ZDE* self, ZDE* other, unsigned long flag);
extern "C" void fn_8010C9D4(ZDE* self);
extern "C" long b_TestFilterObject__3ViDFPv(void* universe, void* obj);
extern "C" long b_TestFilterModifier__3ViDFPv(void* universe, void* obj);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern void* lbl_8054DD84;                 // universe (ViD singleton)
extern float lbl_8054F060;                 // 0.0f
extern float lbl_8054F078;                 // 1.0f
extern float lbl_8054F0DC;                 // 0.5f
extern float lbl_8054F158;                 // sentinel returned by the distance tests
extern float lbl_8054F350;                 // 2*pi
extern char lbl_8044D168[];                // ZDE vtable

void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_SetDefaultBox(MTH_tt_Box* b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_TrMatrixResetRotation(MTH_tt_TrMatrix* m);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
long MTH_b_PointInBox(const MTH_tt_Box* b, const MTH_tt_Vector3* p);
float MTH_f32_BoxSqDistToOutPoint(const MTH_tt_Box* b, const MTH_tt_Vector3* p);
long MTH_b_BoxInBox(const MTH_tt_Box* a, const MTH_tt_Box* b);
long INT_b_SphereAABBox(MTH_tt_Vector3* c, float r, MTH_tt_Vector3* mn, MTH_tt_Vector3* mx);
long INT_b_OBBoxOBBox(MTH_tt_Vector3* alo, MTH_tt_Vector3* ahi, MTH_tt_Vector3* blo, MTH_tt_Vector3* bhi,
                      MTH_tt_TrMatrix* rel, MTH_tt_Matrix44* axA, MTH_tt_Matrix44* axB);
long INT_b_OBBoxOBBox_Precise(MTH_tt_Vector3* alo, MTH_tt_Vector3* ahi, MTH_tt_Vector3* blo, MTH_tt_Vector3* bhi,
                              MTH_tt_TrMatrix* rel, MTH_tt_Matrix44* axA, MTH_tt_Matrix44* axB);

// the owner's objects are checked through the universe (the target leaves r5 unset: the two-argument symbol is called)
static long ZDE_CanApply(void* obj) {
    return b_OBJCanApply__3ViDFP3OBJPUc(lbl_8054DD84, (OBJ*)obj);
}

// ---- 0x8010AE8C: sphere centre and radius in world space (radius scaled by the largest axis when the matrix is scaled)
// NONMATCHING: 99.8% register allocation of the max over the axes
void ZDE::SphereTransformToGlobal(MTH_tt_Vector3* out, float* radius) {
    char* m = fn_8006D108(ZPTRAT(this, 0x18), 1, 1);
    if ((ZU32(m, 0x8C) & 1) && !(ZU8(this, 0x26) & 1)) {
        ZDE_Axes_ ax;
        fn_8003A818((float*)&ax, m);
        MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)m, (const MTH_tt_Vector3*)((char*)this + 0x34));
        MTH_Vec3Add(out, out, (const MTH_tt_Vector3*)(m + 0x80));
        float t = (float)__fsel(ax.a[0][0] - ax.a[1][0], ax.a[0][0], ax.a[1][0]);
        float t2 = (float)__fsel(t - ax.a[2][0], t, ax.a[2][0]);
        *radius = ZF32(this, 0x40) * t2;
        return;
    }
    MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)(m + 0x40), (const MTH_tt_Vector3*)((char*)this + 0x34));
    MTH_Vec3Add(out, out, (const MTH_tt_Vector3*)(m + 0x80));
    *radius = ZF32(this, 0x40);
}

// ---- 0x8010AF80: box lo/hi in world space (the matrix axes scale the box and the centre when the matrix is scaled) ----
// NONMATCHING: 89.9% stack slot of the axes and the centre copy differ (logic follows the asm)
void ZDE::BoxTransformWithScale(MTH_tt_Vector3* lo_out, MTH_tt_Vector3* hi_out) {
    char* m = fn_8006D108(ZPTRAT(this, 0x18), 1, 1);
    MTH_tt_Vector3* lo = (MTH_tt_Vector3*)((char*)this + 0x40);
    MTH_tt_Vector3* hi = (MTH_tt_Vector3*)((char*)this + 0x4C);
    if ((ZU32(m, 0x8C) & 1) && !(ZU8(this, 0x26) & 1)) {
        MTH_tt_Vector3 t;
        ZDE_Axes_ ax;
        fn_8003A818((float*)&ax, m);
        lo_out->x = lo->x * ax.a[0][0];
        lo_out->y = lo->y * ax.a[1][0];
        lo_out->z = lo->z * ax.a[2][0];
        hi_out->x = hi->x * ax.a[0][0];
        hi_out->y = hi->y * ax.a[1][0];
        hi_out->z = hi->z * ax.a[2][0];
        MTH_M_VecCopy(&t, (MTH_tt_Vector3*)((char*)this + 0x34));
        t.x = t.x * ax.a[0][0];
        t.y = t.y * ax.a[1][0];
        t.z = t.z * ax.a[2][0];
        MTH_Vec3Add(lo_out, lo_out, &t);
        MTH_Vec3Add(hi_out, hi_out, &t);
        return;
    }
    MTH_M_VecCopy(lo_out, lo);
    MTH_M_VecCopy(hi_out, hi);
    MTH_Vec3Add(lo_out, lo_out, (MTH_tt_Vector3*)((char*)this + 0x34));
    MTH_Vec3Add(hi_out, hi_out, (MTH_tt_Vector3*)((char*)this + 0x34));
}

// ---- 0x8010B0FC: point test against the zone (true when the point is inside) ---------------------------------------
// NONMATCHING: 93.7% register and stack-slot allocation of the box temporaries (logic follows the asm)
extern "C" long fn_8010B0FC(ZDE* self, const MTH_tt_Vector3* pt) {
    if (!ZDE_CanApply(ZPTRAT(self, 0x18))) return 0;
    if (ZU8(self, 0x26) & 2) return 0;
    self->vf14();
    long shape = ZU8(self, 0x25);
    switch (shape) {
    case 0: {
        MTH_tt_Vector3 c, d;
        float r;
        self->SphereTransformToGlobal(&c, &r);
        fn_80010CE0(&d, &c, pt);
        return fn_8001B77C(&d) < r * r;
    }
    case 1: {
        MTH_tt_Box bx;
        MTH_tt_Vector3 p;
        self->BoxTransformWithScale(&bx.lo, &bx.hi);
        MTH_tt_TrMatrix inv;
        if (ZU8(self, 0x26) & 1) {
            char* m = fn_8006D108(ZPTRAT(self, 0x18), 1, 1);
            MTH_tt_TrMatrix f0;
            if ((char*)&f0 != m) memcpy(&f0, m, 0x90);
            fn_8010B30C((char*)&f0);
            MTH_TrMatrixInvert(&inv, &f0);
        } else {
            char* m = fn_8006D108(ZPTRAT(self, 0x18), 1, 1);
            MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)m);
        }
        MTH_Matrix44Vec3Transform(&p, (const MTH_tt_Matrix44*)&inv, pt);
        MTH_Vec3Add(&p, &p, (const MTH_tt_Vector3*)((char*)&inv + 0x80));
        return MTH_b_PointInBox(&bx, &p);
    }
    case 2: {
        MTH_tt_Box bx;
        MTH_tt_Vector3 lo, hi;
        self->BoxTransformWithScale(&lo, &hi);
        const MTH_tt_Vector3* t1 = (const MTH_tt_Vector3*)(fn_8006D108(ZPTRAT(self, 0x18), 1, 1) + 0x80);
        MTH_Vec3Add(&bx.lo, &lo, t1);
        const MTH_tt_Vector3* t2 = (const MTH_tt_Vector3*)(fn_8006D108(ZPTRAT(self, 0x18), 1, 1) + 0x80);
        MTH_Vec3Add(&bx.hi, &hi, t2);
        return MTH_b_PointInBox(&bx, pt);
    }
    }
    return 1;
}
// ---- 0x8010B30C: the 0x40 bytes at +0x40 are copied to +0x00 and the flag word loses bit 0 ------------------------
extern "C" void fn_8010B30C(char* mtx) {
    register char* _m = mtx;
    unsigned long fl = ZU32(mtx, 0x8C) & ~1ul;
    asm {
        psq_l f7, 0x40(_m), 0, 0; psq_l f6, 0x48(_m), 0, 0; psq_l f5, 0x50(_m), 0, 0; psq_l f4, 0x58(_m), 0, 0;
        psq_l f3, 0x60(_m), 0, 0; psq_l f2, 0x68(_m), 0, 0; psq_l f1, 0x70(_m), 0, 0; psq_l f0, 0x78(_m), 0, 0;
    }
    ZU32(mtx, 0x8C) = fl;
    asm {
        psq_st f7, 0x0(_m), 0, 0; psq_st f6, 0x8(_m), 0, 0; psq_st f5, 0x10(_m), 0, 0; psq_st f4, 0x18(_m), 0, 0;
        psq_st f3, 0x20(_m), 0, 0; psq_st f2, 0x28(_m), 0, 0; psq_st f1, 0x30(_m), 0, 0; psq_st f0, 0x38(_m), 0, 0;
    }
}

// ---- 0x8010B35C: signed squared distance from pt to the zone (0 when pt is inside) ----------------------------------
// NONMATCHING: 93.2% register and stack-slot allocation of the box temporaries (logic follows the asm)
extern "C" float fn_8010B35C(ZDE* self, const MTH_tt_Vector3* pt, long flag) {
    if (flag != 0 && !ZDE_CanApply(ZPTRAT(self, 0x18))) {
        return lbl_8054F158;
    }
    if (ZU8(self, 0x26) & 2) {
        return lbl_8054F158;
    }
    self->vf14();
    long shape = ZU8(self, 0x25);
    switch (shape) {
    case 0: {
        MTH_tt_Vector3 c, d;
        float r;
        self->SphereTransformToGlobal(&c, &r);
        fn_80010CE0(&d, &c, pt);
        float dd = fn_8001B77C(&d) - r * r;
        if (dd >= lbl_8054F060) {
            return lbl_8054F060;
        }
        return dd;
    }
    case 1: {
        MTH_tt_Box bx;
        MTH_tt_Vector3 p;
        self->BoxTransformWithScale(&bx.lo, &bx.hi);
        MTH_tt_TrMatrix inv;
        if (ZU8(self, 0x26) & 1) {
            char* m = fn_8006D108(ZPTRAT(self, 0x18), 1, 1);
            MTH_tt_TrMatrix f0;
            if ((char*)&f0 != m) memcpy(&f0, m, 0x90);
            fn_8010B30C((char*)&f0);
            MTH_TrMatrixInvert(&inv, &f0);
        } else {
            char* m = fn_8006D108(ZPTRAT(self, 0x18), 1, 1);
            MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)m);
        }
        MTH_Matrix44Vec3Transform(&p, (const MTH_tt_Matrix44*)&inv, pt);
        MTH_Vec3Add(&p, &p, (const MTH_tt_Vector3*)((char*)&inv + 0x80));
        return MTH_f32_BoxSqDistToOutPoint(&bx, &p);
    }
    case 2: {
        MTH_tt_Box bx;
        MTH_tt_Vector3 lo, hi;
        self->BoxTransformWithScale(&lo, &hi);
        const MTH_tt_Vector3* t1 = (const MTH_tt_Vector3*)(fn_8006D108(ZPTRAT(self, 0x18), 1, 1) + 0x80);
        MTH_Vec3Add(&bx.lo, &lo, t1);
        const MTH_tt_Vector3* t2 = (const MTH_tt_Vector3*)(fn_8006D108(ZPTRAT(self, 0x18), 1, 1) + 0x80);
        MTH_Vec3Add(&bx.hi, &hi, t2);
        return MTH_f32_BoxSqDistToOutPoint(&bx, pt);
    }
    }
    return lbl_8054F158;
}
// ---- the box-box overlap (A and B in shape 1 or 2): A/B matrices, reset for shape 2, relative matrix, OBB test ------
static long ZDE_BoxBox(ZDE* A, ZDE* B, char* mA, char* mB, unsigned long flag) {
    unsigned char sa = ZU8(A, 0x25);
    unsigned char sb = ZU8(B, 0x25);
    char buf[0x90];
    char* mA2 = mA;
    char* mB2 = mB;
    if (sa == 2) {
        if (mA != buf) memcpy(buf, mA, 0x90);
        MTH_TrMatrixResetRotation((MTH_tt_TrMatrix*)buf);
        mA2 = buf;
    }
    if (sb == 2) {
        if (mB != buf) memcpy(buf, mB, 0x90);
        MTH_TrMatrixResetRotation((MTH_tt_TrMatrix*)buf);
        mB2 = buf;
    }
    MTH_tt_TrMatrix invA;
    MTH_TrMatrixInvert(&invA, (const MTH_tt_TrMatrix*)mA2);
    fn_8010B30C((char*)&invA);
    MTH_tt_TrMatrix rel;
    MTH_TrMatrixMul(&rel, (const MTH_tt_TrMatrix*)mB2, &invA);

    // world centres of both boxes (the result is only stored, as in the target)
    MTH_tt_Vector3 cA, cB, rc, half;
    MTH_tt_Vector3* aLo = (MTH_tt_Vector3*)((char*)A + 0x40);
    MTH_tt_Vector3* aHi = (MTH_tt_Vector3*)((char*)A + 0x4C);
    MTH_tt_Vector3* bLo = (MTH_tt_Vector3*)((char*)B + 0x40);
    MTH_tt_Vector3* bHi = (MTH_tt_Vector3*)((char*)B + 0x4C);
    if (sa == 1) {
        fn_80010CE0(&half, aHi, aLo);
        fn_800865BC(&half, lbl_8054F0DC);
        MTH_Vec3Add(&half, &half, (const MTH_tt_Vector3*)((char*)A + 0x34));
        MTH_Vec3Add(&half, &half, aLo);
        MTH_Matrix44Vec3Transform(&cA, (const MTH_tt_Matrix44*)mA2, &half);
    } else {
        MTH_Matrix44Vec3Transform(&cA, (const MTH_tt_Matrix44*)mA2, (const MTH_tt_Vector3*)((char*)A + 0x34));
    }
    MTH_Vec3Add(&cA, &cA, (const MTH_tt_Vector3*)(mA2 + 0x80));
    if (sa == 1) {
        fn_80010CE0(&half, bHi, bLo);
        fn_800865BC(&half, lbl_8054F0DC);
        MTH_Vec3Add(&half, &half, (const MTH_tt_Vector3*)((char*)B + 0x34));
        MTH_Vec3Add(&half, &half, bLo);
        MTH_Matrix44Vec3Transform(&cB, (const MTH_tt_Matrix44*)mB2, &half);
    } else {
        MTH_Matrix44Vec3Transform(&cB, (const MTH_tt_Matrix44*)mB2, (const MTH_tt_Vector3*)((char*)B + 0x34));
    }
    MTH_Vec3Add(&cB, &cB, (const MTH_tt_Vector3*)(mB2 + 0x80));
    fn_80010CE0(&rc, &cB, &cA);
    MTH_Matrix44Vec3Transform(&rc, (const MTH_tt_Matrix44*)&invA, &rc);

    char axA[0x3C];
    char axB[0x3C];
    if (!(ZU8(A, 0x26) & 1)) fn_8003A818((float*)axA, mA2);
    if (!(ZU8(B, 0x26) & 1)) fn_8003A818((float*)axB, mB2);
    MTH_tt_Matrix44* pA = (ZU8(A, 0x26) & 1) ? 0 : (MTH_tt_Matrix44*)axA;
    MTH_tt_Matrix44* pB = (ZU8(B, 0x26) & 1) ? 0 : (MTH_tt_Matrix44*)axB;
    if (flag != 0) {
        return INT_b_OBBoxOBBox_Precise(aLo, aHi, bLo, bHi, &rel, pA, pB);
    }
    return INT_b_OBBoxOBBox(aLo, aHi, bLo, bHi, &rel, pA, pB);
}

// ---- 0x8010B580: zone against zone overlap test (A = self, B = other) -------------------------------------------------
// NONMATCHING: 48.8% logic checked against the asm (switch on both shapes); the target inlines the box-box code per combination (ZDE_BoxBox here, 1036 of 1896 bytes)
extern "C" long fn_8010B580(ZDE* A, ZDE* B, unsigned long flag) {
    if (!ZDE_CanApply(ZPTRAT(A, 0x18))) return 0;
    if (!ZDE_CanApply(ZPTRAT(B, 0x18))) return 0;
    if (!(ZU32(A, 0x04) & 2)) return 0;
    if (!(ZU32(B, 0x04) & 2)) return 0;
    if (ZU8(A, 0x26) & 2) return 0;
    if (ZU8(B, 0x26) & 2) return 0;
    A->vf14();
    if (B != 0) B->vf14();

    char* mA = fn_8006D108(ZPTRAT(A, 0x18), 1, 1);
    char* mB = fn_8006D108(ZPTRAT(B, 0x18), 1, 1);
    unsigned long sa = ZU8(A, 0x25);
    unsigned long sb = ZU8(B, 0x25);

    switch (sa) {
    case 0:
        switch (sb) {
        case 0: {
            MTH_tt_Vector3 cA, cB;
            float rA, rB;
            A->SphereTransformToGlobal(&cA, &rA);
            B->SphereTransformToGlobal(&cB, &rB);
            return fn_800205BC(&cA, rA, &cB, rB);
        }
        case 1: {
            MTH_tt_Box bx;
            MTH_tt_TrMatrix inv;
            MTH_tt_Vector3 cS, cA;
            float rA;
            B->BoxTransformWithScale(&bx.lo, &bx.hi);
            MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)mB);
            A->SphereTransformToGlobal(&cA, &rA);
            MTH_Matrix44Vec3Transform(&cS, (const MTH_tt_Matrix44*)&inv, &cA);
            MTH_Vec3Add(&cS, &cS, (const MTH_tt_Vector3*)((char*)&inv + 0x80));
            return INT_b_SphereAABBox(&cS, rA, &bx.lo, &bx.hi);
        }
        case 2: {
            MTH_tt_Box bx;
            MTH_tt_Vector3 cA;
            float rA;
            B->BoxTransformWithScale(&bx.lo, &bx.hi);
            MTH_Vec3Add(&bx.lo, &bx.lo, (const MTH_tt_Vector3*)(mB + 0x80));
            MTH_Vec3Add(&bx.hi, &bx.hi, (const MTH_tt_Vector3*)(mB + 0x80));
            A->SphereTransformToGlobal(&cA, &rA);
            return INT_b_SphereAABBox(&cA, rA, &bx.lo, &bx.hi);
        }
        }
        return 0;
    case 1:
        if (sb == 0) {
            MTH_tt_Box bx;
            MTH_tt_TrMatrix inv;
            MTH_tt_Vector3 cS, cB;
            float rB;
            A->BoxTransformWithScale(&bx.lo, &bx.hi);
            MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)mA);
            B->SphereTransformToGlobal(&cB, &rB);
            MTH_Matrix44Vec3Transform(&cS, (const MTH_tt_Matrix44*)&inv, &cB);
            MTH_Vec3Add(&cS, &cS, (const MTH_tt_Vector3*)((char*)&inv + 0x80));
            return INT_b_SphereAABBox(&cS, rB, &bx.lo, &bx.hi);
        }
        if (sb == 1 || sb == 2) {
            return ZDE_BoxBox(A, B, mA, mB, flag);
        }
        return 0;
    case 2:
        switch (sb) {
        case 0: {
            MTH_tt_Box bx;
            MTH_tt_Vector3 cB;
            float rB;
            A->BoxTransformWithScale(&bx.lo, &bx.hi);
            MTH_Vec3Add(&bx.lo, &bx.lo, (const MTH_tt_Vector3*)(mB + 0x80));
            MTH_Vec3Add(&bx.hi, &bx.hi, (const MTH_tt_Vector3*)(mB + 0x80));
            B->SphereTransformToGlobal(&cB, &rB);
            return INT_b_SphereAABBox(&cB, rB, &bx.lo, &bx.hi);
        }
        case 1:
            return ZDE_BoxBox(A, B, mA, mB, flag);
        case 2: {
            MTH_tt_Box bxA, bxB;
            A->BoxTransformWithScale(&bxA.lo, &bxA.hi);
            MTH_Vec3Add(&bxA.lo, &bxA.lo, (const MTH_tt_Vector3*)(mA + 0x80));
            MTH_Vec3Add(&bxA.hi, &bxA.hi, (const MTH_tt_Vector3*)(mA + 0x80));
            B->BoxTransformWithScale(&bxB.lo, &bxB.hi);
            MTH_Vec3Add(&bxB.lo, &bxB.lo, (const MTH_tt_Vector3*)(mB + 0x80));
            MTH_Vec3Add(&bxB.hi, &bxB.hi, (const MTH_tt_Vector3*)(mB + 0x80));
            return MTH_b_BoxInBox(&bxA, &bxB);
        }
        }
        return 0;
    }
    return 0;
}
// ---- 0x8010BCE8: collect the owners of the hits whose owner's point lies inside this zone --------------------------
// NONMATCHING: 96.9% register allocation of the owner and count (k loop uses the other registers)
extern "C" long fn_8010BCE8(ZDE* self, unsigned long* out, unsigned long mode) {
    if (!ZDE_CanApply(ZPTRAT(self, 0x18))) return 0;
    if (!(ZU32(self, 0x04) & 2)) return 0;
    if (ZU8(self, 0x26) & 2) return 0;
    self->vf14();
    unsigned long count = 0;
    if (!(mode & 2)) return 0;
    if (ZPTRAT(self, 0x20) == 0) return 0;
    for (unsigned long i = 0; i < *(unsigned long*)(ZPTRAT(self, 0x20) + 0x70); i++) {
        ZDE_Hit_* h = *(ZDE_Hit_**)(*(char**)(ZPTRAT(self, 0x20) + 0x6C) + i * 4);
        if (h->flags68 & 4) continue;
        OBJ* obj = h->obj;
        ZDE* hz = h->zde;
        if (!ZDE_CanApply(obj)) continue;
        if (!b_TestFilterObject__3ViDFPv(lbl_8054DD84, obj)) continue;
        if (!b_TestFilterModifier__3ViDFPv(lbl_8054DD84, hz)) continue;
        const MTH_tt_Vector3* pos = (const MTH_tt_Vector3*)(fn_8006D108(obj, 1, 1) + 0x80);
        if (!fn_8010B0FC(self, pos)) {
            obj = 0;
        }
        if (obj != 0) {
            unsigned long k = 0;
            while (k < count && out[k] != (unsigned long)obj) k++;
            if (k == count) {
                out[count++] = (unsigned long)obj;
            }
        }
    }
    return count;
}

// ---- 0x8010BE98: collect the modifiers (mode != 0) or the owners (mode == 0) of the hits that overlap this zone -----
// NONMATCHING: 99.2% register allocation of the two list pointers; the search loop tests the entry before the count
extern "C" unsigned long fn_8010BE98(ZDE* self, unsigned long* out, unsigned long unused, unsigned long cap,
                                     unsigned long mode, unsigned long flag) {
    (void)unused;
    if (out == 0) return 0;
    unsigned long* listO;
    unsigned long* listM;
    if (mode != 0) {
        listM = out;
        listO = 0;
    } else {
        listO = out;
        listM = 0;
    }
    if (!ZDE_CanApply(ZPTRAT(self, 0x18))) return 0;
    if (!(ZU32(self, 0x04) & 2)) return 0;
    if (ZU8(self, 0x26) & 2) return 0;
    self->vf14();
    unsigned long count = 0;
    if (ZPTRAT(self, 0x20) == 0) return 0;
    for (unsigned long i = 0; count < cap && i < *(unsigned long*)(ZPTRAT(self, 0x20) + 0x70); i++) {
        ZDE_Hit_* h = *(ZDE_Hit_**)(*(char**)(ZPTRAT(self, 0x20) + 0x6C) + i * 4);
        if (h->flags68 & 4) continue;
        OBJ* obj = h->obj;
        ZDE* mod = h->zde;
        if (!ZDE_CanApply(obj)) continue;
        if (!b_TestFilterObject__3ViDFPv(lbl_8054DD84, obj)) continue;
        if (!b_TestFilterModifier__3ViDFPv(lbl_8054DD84, mod)) continue;
        if (!fn_8010B580(self, mod, flag)) {
            obj = 0;
            mod = 0;
        }
        if (mode != 0) {
            if (mod != 0) {
                unsigned long k = 0;
                while (listM[k] != (unsigned long)mod && k < count) k++;
                if (k == count) {
                    listM[count++] = (unsigned long)mod;
                }
            }
        } else if (obj != 0) {
            unsigned long k = 0;
            while (listO[k] != (unsigned long)obj && k < count) k++;
            if (k == count) {
                listO[count++] = (unsigned long)obj;
            }
        }
    }
    return count;
}

// ---- 0x8010C0B8: point on the zone for the parameters (u, v, w) in world space -----------------------------------------
// NONMATCHING: 92.5% register and stack-slot allocation of the box temporaries (logic follows the asm: sphere uses cos(a) twice)
extern "C" void fn_8010C0B8(ZDE* self, MTH_tt_Vector3* out, float u, float v, float w) {
    self->vf14();
    long shape = ZU8(self, 0x25);
    switch (shape) {
    case 0: {
        MTH_tt_Vector3 center;
        float radius;
        self->SphereTransformToGlobal(&center, &radius);
        float a = v * lbl_8054F350;
        float b = u * lbl_8054F350;
        float r = w * radius;
        MTH_tt_Vector3 p;
        float ca = fn_80038438(a);
        p.x = r * fn_80038310(b) * ca;
        float ca2 = fn_80038438(a);
        p.y = r * fn_80038438(b) * ca2;
        p.z = r * fn_80038310(a);
        MTH_Vec3Add(out, &p, &center);
        return;
    }
    case 1: {
        MTH_tt_Vector3 lo, hi;
        self->BoxTransformWithScale(&lo, &hi);
        MTH_tt_Vector3 p;
        p.x = u * lo.x + (lbl_8054F078 - u) * hi.x;
        p.y = v * lo.y + (lbl_8054F078 - v) * hi.y;
        p.z = w * lo.z + (lbl_8054F078 - w) * hi.z;
        char* m = fn_8006D108(ZPTRAT(self, 0x18), 1, 1);
        char mc[0x90];
        if (mc != m) memcpy(mc, m, 0x90);
        if (ZU8(self, 0x26) & 1) {
            MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)(mc + 0x40), &p);
        } else {
            MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)mc, &p);
        }
        MTH_Vec3Add(out, out, (const MTH_tt_Vector3*)(mc + 0x80));
        return;
    }
    case 2: {
        MTH_tt_Vector3 p;
        MTH_tt_Vector3 lo2, hi2;
        MTH_tt_Vector3 lo, hi;
        self->BoxTransformWithScale(&lo, &hi);
        char* m = fn_8006D108(ZPTRAT(self, 0x18), 1, 1);
        MTH_Vec3Add(&lo2, &lo, (const MTH_tt_Vector3*)(m + 0x80));
        m = fn_8006D108(ZPTRAT(self, 0x18), 1, 1);
        MTH_Vec3Add(&hi2, &hi, (const MTH_tt_Vector3*)(m + 0x80));
        p.x = u * lo2.x + (lbl_8054F078 - u) * hi2.x;
        p.y = v * lo2.y + (lbl_8054F078 - v) * hi2.y;
        p.z = w * lo2.z + (lbl_8054F078 - w) * hi2.z;
        MTH_M_VecCopy(out, &p);
        return;
    }
    }
}
// ---- 0x8010C390: constructor (written as the plain symbol: the vptr store sits after the field inits, as in the target)
// NONMATCHING: 84.3% the vptr store is scheduled before the box address (target keeps it after the 0x0A store)
extern "C" void* __ct__3ZDEFv(void* p) {
    fn_80120F20(p);
    void* vt = (void*)lbl_8044D168;
    unsigned short t = 0x13;
    ZU16(p, 0x0A) = t;
    MTH_tt_Box* box = (MTH_tt_Box*)((char*)p + 0x34);
    *(void**)p = vt;
    ZU8(p, 0x25) = 1;
    ZU8(p, 0x27) = 1;
    ZU8(p, 0x26) = 1;
    ZU32(p, 0x30) = 0;
    ZU32(p, 0x2C) = 0;
    ZU32(p, 0x28) = 0;
    MTH_SetDefaultBox(box);
    return p;
}

// ---- 0x8010C3FC: deleting destructor (flags > 0 frees the block through the engine heap) ----------------------------
ZDE::~ZDE() {
}

// ---- 0x8010C44C: the zone is taken from inst when given, otherwise allocated from the heap, owner = obj ---------------
ZDE* ZDE::spo_GetNewZDEInstance(OBJ* obj, MDF* inst) {
    ZDE* z;
    if (inst != 0) {
        z = (ZDE*)inst;
    } else {
        char* p = (char*)fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long k;
        if (p != 0) {
            k = *(unsigned long*)(p + *(unsigned long*)(heap + 0x388) * 4);
        } else {
            k = 0;
        }
        void* user = *(void**)(heap + k * 0x2C + 0x3C);
        z = (ZDE*)fn_800400DC(heap, 0x58, user);
        if (z != 0) {
            z = (ZDE*)__ct__3ZDEFv(z);
        }
    }
    ZPTRAT(z, 0x18) = (char*)obj;
    ZU8(z, 0x24) = 1;
    ZPTRAT(z, 0x20) = 0;
    return z;
}

// ---- 0x8010C4F0 ----------------------------------------------------------------------------------------------------
ZDE* ZDE::po_GetNewInstance(OBJ* obj, MDF* inst) {
    return spo_GetNewZDEInstance(obj, inst);
}

// ---- 0x8010C4FC: flag != 0 drops the SnP reference of the zone ------------------------------------------------------
// NONMATCHING: 93.1% branch layout and the frame differ
ZDE* ZDE::spo_GetNewZDEInstance(OBJ* obj, unsigned long flag, MDF* inst) {
    ZDE* z = spo_GetNewZDEInstance(obj, inst);
    if (flag != 0 && z != 0 && ZPTRAT(z, 0x20) != 0) {
        ZU8(z, 0x24) = 1;
        SnP_Manager* mgr = SnP_Manager::po_GetManager();
        SnP* snp = mgr->po_GetSnP(1);
        snp->DestroyRef((SnP_Reference*)ZPTRAT(z, 0x20), 0);
        ZPTRAT(z, 0x20) = 0;
    }
    return z;
}

// ---- 0x8010C570: destroy the zone; b != 0 only releases the SnP reference ------------------------------------------
// NONMATCHING: 98.8% one extra frame slot
void ZDE::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) {
        char* ref = ZPTRAT(this, 0x20);
        if (ref != 0) {
            SnP_Manager* mgr = SnP_Manager::po_GetManager();
            SnP* snp = mgr->po_GetSnP(ZU8(this, 0x24));
            snp->DestroyRef((SnP_Reference*)ref, 0);
            ZPTRAT(this, 0x20) = 0;
        }
        return;
    }
    if (fn_80031E0C(this) == 0) {
        return;
    }
    if (ZU32(this, 0x30) != 0) {
        for (unsigned long i = 0; i < ((NETList_*)ZPTRAT(lbl_8054DD84, 0xC))->count; i++) {
            NETList_* nets = (NETList_*)ZPTRAT(lbl_8054DD84, 0xC);
            char* e = *(char**)(nets->base + i * nets->stride);
            if (e != 0 && ZU16(e, 0x0A) == 5 && ZU32(e, 0x48) == ZU32(this, 0x30)) {
                ((NET*)e)->DeleteObj((OBJ*)ZPTRAT(this, 0x18));
            }
        }
    }
    char* ref = ZPTRAT(this, 0x20);
    if (ref != 0) {
        SnP_Manager* mgr = SnP_Manager::po_GetManager();
        SnP* snp = mgr->po_GetSnP(ZU8(this, 0x24));
        snp->DestroyRef((SnP_Reference*)ref, 1);
        ZPTRAT(this, 0x20) = 0;
    }
    fn_80120F5C(this, a, b);
    if (a != 0 && this != 0) {
        delete this;
    }
}

// ---- 0x8010C6B0: copy of the zone (shape, flags, group, box/sphere) owned by obj ----------------------------------------
// NONMATCHING: 92.9% register allocation in the duplicate copy
extern "C" ZDE* fn_8010C6B0(ZDE* self, OBJ* obj, unsigned long ul, MDF* mdf) {
    ZDE* n = ZDE::spo_GetNewZDEInstance(obj, 1, mdf);
    fn_8012107C(self, obj, n, ul);
    ZU8(n, 0x25) = ZU8(self, 0x25);
    ZU8(n, 0x26) = ZU8(self, 0x26);
    ZU8(n, 0x27) = ZU8(self, 0x27);
    ZU32(n, 0x2C) = ZU32(self, 0x2C);
    ZU32(n, 0x28) = ZU32(self, 0x28);
    ZU32(n, 0x30) = ZU32(self, 0x30);
    unsigned long shape = ZU8(self, 0x25);
    if (shape - 1u <= 1u) {
        memcpy((char*)n + 0x34, (char*)self + 0x34, 0x24);
    } else if (shape == 0) {
        memcpy((char*)n + 0x34, (char*)self + 0x34, 0x10);
    }
    ZU8(n, 0x24) = ZU8(self, 0x24);
    if (n->RegisterToSnPIfApplyable()) {
        fn_8010C9D4(n);
    }
    return n;
}

// ---- 0x8010C798: register (a != 0) or release the SnP reference of the zone -----------------------------------------
void ZDE::ChangeControlApply(unsigned long a, unsigned long b) {
    unsigned long cell;
    char* ref;
    unsigned long refresh = 0;
    (void)b;
    if (a != 0) {
        if (ZPTRAT(this, 0x20) == 0) {
            cell = ZU8(this, 0x24);
            if (cell != 0) {
                SnP_Manager* mgr = SnP_Manager::po_GetManager();
                SnP* snp = mgr->po_GetSnP(cell);
                ZPTRAT(this, 0x20) = (char*)snp->po_GetFreeReference();
                const MTH_tt_Vector3* pos = (const MTH_tt_Vector3*)(fn_8006D108(ZPTRAT(this, 0x18), 1, 1) + 0x80);
                ((SnP_Reference*)ZPTRAT(this, 0x20))->SetPosOffset(pos);
                const MTH_tt_Vector3* old = (const MTH_tt_Vector3*)(((OBJ*)ZPTRAT(this, 0x18))->pt_GetMatrixOld() + 0x80);
                ((SnP_Reference*)ZPTRAT(this, 0x20))->SetOldPosOffset(old);
                ((void**)ZPTRAT(this, 0x20))[0] = ZPTRAT(this, 0x18);
                ((void**)ZPTRAT(this, 0x20))[1] = this;
                refresh = 1;
            }
        }
    } else {
        ref = ZPTRAT(this, 0x20);
        if (ref != 0) {
            SnP_Manager* mgr = SnP_Manager::po_GetManager();
            SnP* snp = mgr->po_GetSnP(ZU8(this, 0x24));
            snp->DestroyRef((SnP_Reference*)ref, 0);
            ZPTRAT(this, 0x20) = 0;
        }
    }
    if (refresh) {
        fn_8010C9D4(this);
    }
}

// ---- 0x8010C880 ---------------------------------------------------------------------------------------------------
extern "C" unsigned long fn_8010C880(ZDE* self) {
    return ZU8(self, 0x24);
}

// ---- 0x8010C888: move the zone to another SnP cell when the cell exists --------------------------------------------
// NONMATCHING: 96.3% register allocation
extern "C" void fn_8010C888(ZDE* self, unsigned long idx) {
    if (ZU8(self, 0x24) != idx) {
        SnP_Manager* mgr = SnP_Manager::po_GetManager();
        if (idx < mgr->count) {
            if (ZPTRAT(self, 0x20) != 0) {
                SnP* snp = SnP_Manager::po_GetManager()->po_GetSnP(ZU8(self, 0x24));
                snp->DestroyRef((SnP_Reference*)ZPTRAT(self, 0x20), 0);
                ZPTRAT(self, 0x20) = 0;
            }
            ZU8(self, 0x24) = (unsigned char)idx;
            if (self->RegisterToSnPIfApplyable()) {
                fn_8010C9D4(self);
            }
        }
    }
}

// ---- 0x8010C91C ---------------------------------------------------------------------------------------------------
void ZDE::Reinit() {
    ZU32(this, 0x28) = ZU32(this, 0x2C);
    ZU8(this, 0x26) = ZU8(this, 0x27);
    fn_801210A4(this);
}

// ---- 0x8010C930 ---------------------------------------------------------------------------------------------------
void ZDE::InitSnP() {
    if (RegisterToSnPIfApplyable()) {
        fn_8010C9D4(this);
    }
}

// ---- 0x8010C96C: after a matrix re-alloc the SnP reference gets the new and the old owner positions -----------------
void ZDE::AfterMatrixReAlloc() {
    if (ZPTRAT(this, 0x20) != 0) {
        const MTH_tt_Vector3* pos = (const MTH_tt_Vector3*)(fn_8006D108(ZPTRAT(this, 0x18), 1, 1) + 0x80);
        ((SnP_Reference*)ZPTRAT(this, 0x20))->SetPosOffset(pos);
        const MTH_tt_Vector3* old = (const MTH_tt_Vector3*)(((OBJ*)ZPTRAT(this, 0x18))->pt_GetMatrixOld() + 0x80);
        ((SnP_Reference*)ZPTRAT(this, 0x20))->SetOldPosOffset(old);
    }
}

// ---- 0x8010C9D0: tail jump into the SnP refresh ---------------------------------------------------------------------
extern "C" void fn_8010C9D0(ZDE* self) {
    fn_8010C9D4(self);
}
