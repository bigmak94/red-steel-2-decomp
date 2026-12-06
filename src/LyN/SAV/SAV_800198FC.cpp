// BV_Pyramid (cone bounding volume): centre / AABox / OOBox / sphere / plane conversions, volume,
// save-stream load and the distance and intersection tests, 0x800198FC-0x8001A84C.
#include "LyN/lyn.h"

struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };                       // +0x00 normal, +0x0C distance
struct MTH_tt_HVecBox { MTH_tt_Vector3 c; MTH_tt_Vector3 h; };            // centre + half extents
struct MTH_tt_Box { MTH_tt_Vector3 c; MTH_tt_Vector3 mn; MTH_tt_Vector3 mx; };   // +0x0C min, +0x18 max
struct MTH_tt_Sphere { MTH_tt_Vector3 c; float r; };                      // centre +0, radius +0x0C
struct BV_Sphere { char pad[0x10]; MTH_tt_Vector3 c; float r; };          // centre +0x10, radius +0x1C
struct BV_OOBox { char pad[0x10]; MTH_tt_Vector3 c; MTH_tt_Vector3 h; };  // centre +0x10, half extents +0x1C
struct BV_AABox { char pad[0x10]; MTH_tt_Vector3 center; MTH_tt_Vector3 size; };
struct MTH_tt_TrMatrix { char raw[0x80]; MTH_tt_Vector3 t; char pad[4]; };   // axes at +0/+0x10/+0x20, translation +0x80

// Affine transform helpers: axis i of a TrMatrix is the vector at +0x10*i.
#define TR_AXIS(mm, i) ((const MTH_tt_Vector3*)((mm).raw + 0x10 * (i)))

// Fabs / min / max helpers from the engine's shared math.
extern "C" float fn_80016250(float f);                                    // fabs
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);                 // out = in * s
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_8002CE84(MTH_tt_Vector3* v, void* cursor, long kind, long flags);
extern "C" float fn_8002CE54(void* cursor, long kind, long flags);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" unsigned long u32_Load__17BV_BoundingVolumeFPc(void* self, char* p);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* b, const MTH_tt_Matrix44* c);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Min(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Max(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

#define MTH_M_f32_Max(a, b) ((float)__fsel((a) - (b), (a), (b)))

class BV_Pyramid {
public:
    unsigned long kind;                                                    // +0x00
    // vtable: slots 0..5 are the BV_BoundingVolume fillers, 6..8 the distance queries, 14/15 the box conversions.
    virtual void vf00() const; virtual void vf01() const; virtual void vf02() const;
    virtual void vf03() const; virtual void vf04() const; virtual void vf05() const;
    virtual void GetDistFromAABox(const MTH_tt_TrMatrix& m, const MTH_tt_Vector3& c, const MTH_tt_Vector3& h,
                                  float& a, float& b) const;
    virtual void GetDistFromOOBox(const MTH_tt_TrMatrix& m, const MTH_tt_Matrix44& o, const MTH_tt_Vector3& h,
                                  float& a, float& b) const;
    virtual void GetDistFromConvex(const MTH_tt_TrMatrix& m, unsigned long nPlanes, const MTH_tt_Plane* planes,
                                   unsigned long nVerts, const MTH_tt_Vector3* verts, float& a, float& b) const;
    virtual void vf09() const; virtual void vf10() const; virtual void vf11() const;
    virtual void vf12() const; virtual void vf13() const;
    virtual void ToAABox(const MTH_tt_TrMatrix& m, MTH_tt_Box& out) const;         // slot 14 (+0x40)
    virtual void ToAABox(const MTH_tt_TrMatrix& m, MTH_tt_HVecBox& out) const;     // slot 15 (+0x44)

    void GetWorldCenter(MTH_tt_Vector3& out, const MTH_tt_TrMatrix& m) const;
    void ToAASphere(const MTH_tt_TrMatrix& m, BV_Sphere& out) const;
    void ToAASphere(const MTH_tt_TrMatrix& m, MTH_tt_Sphere& out) const;
    void ToOOBox(BV_OOBox& out) const;
    void ToOOBox(MTH_tt_Box& out) const;
    void ToOOBox(MTH_tt_HVecBox& out) const;
    void ToAABox(const MTH_tt_TrMatrix& m, BV_AABox& out) const;
    float f32_GetVolume() const;
    unsigned long u32_Load(char* p);
    bool b_Intersect(const MTH_tt_TrMatrix& m, const MTH_tt_Box& box) const;
    bool b_Intersect(const MTH_tt_TrMatrix& m, const MTH_tt_Sphere& s) const;
    void GetDistFromPlane(const MTH_tt_TrMatrix& m, const MTH_tt_Plane& pl, float& a, float& b) const;

    char pad8[8];        // +0x08
    float s0;            // +0x10 (apex / height factor)
    float s1;            // +0x14
    float s2;            // +0x18
};

extern "C" const char* fn_8001A058();
extern "C" long fn_8001A088();
extern "C" void fn_8001A090();
extern "C" long fn_8001A380();

// 0x800198FC: centre = translation + axis1 * (0.5 * s0)
void BV_Pyramid::GetWorldCenter(MTH_tt_Vector3& out, const MTH_tt_TrMatrix& m) const {
    MTH_tt_Vector3 t;
    fn_80015FD4(&t, TR_AXIS(m, 1), 0.5f * s0);
    MTH_Vec3Add(&out, &m.t, &t);
}

// 0x80019958: sphere with BV_Sphere layout (centre +0x10, radius +0x1C)
void BV_Pyramid::ToAASphere(const MTH_tt_TrMatrix& m, BV_Sphere& out) const {
    float r = 0.5f * s0;
    MTH_tt_Vector3 e;
    MTH_tt_Vector3 t;
    fn_80015FD4(&t, TR_AXIS(m, 1), r);
    MTH_Vec3Add(&out.c, &m.t, &t);
    e.x = s1; e.y = r; e.z = s2;
    out.r = PSVECMag(&e);
}

// 0x800199F0: sphere with MTH_tt_Sphere layout (centre +0, radius +0x0C)
void BV_Pyramid::ToAASphere(const MTH_tt_TrMatrix& m, MTH_tt_Sphere& out) const {
    float r = 0.5f * s0;
    MTH_tt_Vector3 e;
    MTH_tt_Vector3 t;
    fn_80015FD4(&t, TR_AXIS(m, 1), r);
    MTH_Vec3Add(&out.c, &m.t, &t);
    e.x = s1; e.y = r; e.z = s2;
    out.r = PSVECMag(&e);
}

// 0x80019A88: OOBox centre (0, 0.5*s0, 0) and half extents (s1, 0.5*s0, s2)
void BV_Pyramid::ToOOBox(BV_OOBox& out) const {
    float r = 0.5f * s0;
    fn_80017540(&out.c, 0.0f, r, 0.0f);
    out.h.x = s1; out.h.y = r; out.h.z = s2;
}

// 0x80019B04: box min/max = centre -/+ extents
// NONMATCHING: 98.8% register choice in the paired-single centre copy
void BV_Pyramid::ToOOBox(MTH_tt_Box& out) const {
    float r = 0.5f * s0;
    fn_80017540(&out.c, 0.0f, r, 0.0f);
    MTH_tt_Vector3 e;
    e.x = s1; e.y = r; e.z = s2;
    { register MTH_tt_Vector3* _d = &out.c; register const MTH_tt_Vector3* _s = &out.c;
      asm { psq_l f0, 0(_s), 0, 0; psq_l f1, 8(_s), 1, 0; psq_st f0, 0(_d), 0, 0; psq_st f1, 8(_d), 1, 0 } }
    fn_80010CE0(&out.mn, &out.c, &e);
    MTH_Vec3Add(&out.mx, &out.c, &e);
}

// 0x80019BB0: centre (0, 0.5*s0, 0) and half extents (s1, 0.5*s0, s2)
void BV_Pyramid::ToOOBox(MTH_tt_HVecBox& out) const {
    float r = 0.5f * s0;
    fn_80017540(&out.c, 0.0f, r, 0.0f);
    out.h.x = s1; out.h.y = r; out.h.z = s2;
}

// 0x80019C2C: AABox from the transformed cone bounds (axis-abs extents, clipped against the translation)
// NONMATCHING: 99.7% register allocation
void BV_Pyramid::ToAABox(const MTH_tt_TrMatrix& m, BV_AABox& out) const {
    MTH_tt_Vector3 v44, v38, v50, v8, v2c, v14, v20;
    fn_80015FD4(&v44, TR_AXIS(m, 0), s1);
    fn_80015FD4(&v38, TR_AXIS(m, 2), s2);
    fn_80015FD4(&v50, TR_AXIS(m, 1), s0);
    MTH_Vec3Add(&v8, &m.t, &v50);
    v2c.x = fn_80016250(v38.x) + fn_80016250(v44.x);
    v2c.y = fn_80016250(v38.y) + fn_80016250(v44.y);
    v2c.z = fn_80016250(v38.z) + fn_80016250(v44.z);
    fn_80010CE0(&v20, &v8, &v2c);
    MTH_Vec3Add(&v14, &v8, &v2c);
    MTH_Vec3Min(&v20, &v20, &m.t);
    MTH_Vec3Max(&v14, &v14, &m.t);
    MTH_Vec3Add(&out.center, &v20, &v14);
    fn_80015FD4(&out.center, &out.center, 0.5f);
    fn_80010CE0(&out.size, &v14, &out.center);
}

// 0x80019D78: component-wise min (paired-single, ps_sub + ps_sel)
void MTH_Vec3Min(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    register MTH_tt_Vector3* _d = d;
    register const MTH_tt_Vector3* _a = a;
    register const MTH_tt_Vector3* _b = b;
    asm {
        psq_l f0, 0(_a), 0, 0; psq_l f1, 0(_b), 0, 0; psq_l f3, 8(_a), 1, 0; psq_l f4, 8(_b), 1, 0;
        ps_sub f2, f0, f1; ps_sub f5, f3, f4; ps_sel f2, f2, f1, f0; ps_sel f5, f5, f4, f3;
        psq_st f2, 0(_d), 0, 0; psq_st f5, 8(_d), 1, 0
    }
}

// 0x80019DA4: component-wise max (paired-single, ps_sub + ps_sel)
void MTH_Vec3Max(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    register MTH_tt_Vector3* _d = d;
    register const MTH_tt_Vector3* _a = a;
    register const MTH_tt_Vector3* _b = b;
    asm {
        psq_l f0, 0(_a), 0, 0; psq_l f1, 0(_b), 0, 0; psq_l f3, 8(_a), 1, 0; psq_l f4, 8(_b), 1, 0;
        ps_sub f2, f0, f1; ps_sub f5, f3, f4; ps_sel f2, f2, f0, f1; ps_sel f5, f5, f3, f4;
        psq_st f2, 0(_d), 0, 0; psq_st f5, 8(_d), 1, 0
    }
}

// 0x80019DD0: box = cone AABB (centre, min, max), clipped against the translation
// NONMATCHING: 99.7% register allocation
void BV_Pyramid::ToAABox(const MTH_tt_TrMatrix& m, MTH_tt_Box& out) const {
    MTH_tt_Vector3 v2c, v20, v38, v8, v14;
    fn_80015FD4(&v2c, TR_AXIS(m, 0), s1);
    fn_80015FD4(&v20, TR_AXIS(m, 2), s2);
    fn_80015FD4(&v38, TR_AXIS(m, 1), s0);
    MTH_Vec3Add(&v8, &m.t, &v38);
    v14.x = fn_80016250(v20.x) + fn_80016250(v2c.x);
    v14.y = fn_80016250(v20.y) + fn_80016250(v2c.y);
    v14.z = fn_80016250(v20.z) + fn_80016250(v2c.z);
    fn_80010CE0(&out.mn, &v8, &v14);
    MTH_Vec3Add(&out.mx, &v8, &v14);
    MTH_Vec3Min(&out.mn, &out.mn, &m.t);
    MTH_Vec3Max(&out.mx, &out.mx, &m.t);
    MTH_Vec3Add(&out.c, &out.mn, &out.mx);
    fn_80015FD4(&out.c, &out.c, 0.5f);
}

// 0x80019F0C: HVecBox = cone AABB (centre, half extents)
// NONMATCHING: 99.7% register allocation
void BV_Pyramid::ToAABox(const MTH_tt_TrMatrix& m, MTH_tt_HVecBox& out) const {
    MTH_tt_Vector3 v44, v38, v50, v8, v2c, v14, v20;
    fn_80015FD4(&v44, TR_AXIS(m, 0), s1);
    fn_80015FD4(&v38, TR_AXIS(m, 2), s2);
    fn_80015FD4(&v50, TR_AXIS(m, 1), s0);
    MTH_Vec3Add(&v8, &m.t, &v50);
    v2c.x = fn_80016250(v38.x) + fn_80016250(v44.x);
    v2c.y = fn_80016250(v38.y) + fn_80016250(v44.y);
    v2c.z = fn_80016250(v38.z) + fn_80016250(v44.z);
    fn_80010CE0(&v20, &v8, &v2c);
    MTH_Vec3Add(&v14, &v8, &v2c);
    MTH_Vec3Min(&v20, &v20, &m.t);
    MTH_Vec3Max(&v14, &v14, &m.t);
    MTH_Vec3Add(&out.c, &v20, &v14);
    fn_80015FD4(&out.c, &out.c, 0.5f);
    fn_80010CE0(&out.h, &v14, &out.c);
}

// 0x8001A058: returns the shape name
extern "C" const char* fn_8001A058() { return "Cone"; }

// 0x8001A060: cone volume = (1/3) * s0 * (4 * s1 * s2)
float BV_Pyramid::f32_GetVolume() const {
    float f3 = s1 * s2;
    float f2 = 4.0f * f3;
    float f1 = s0 * f2;
    return 0.33333334f * f1;
}

// 0x8001A088 / 0x8001A090 / 0x8001A380: empty or constant-returning helpers
extern "C" long fn_8001A088() { return 0; }
extern "C" void fn_8001A090() {}
extern "C" long fn_8001A380() { return 0; }

// 0x8001A094: read the base header, then either five vectors (short form) or three floats (long form)
unsigned long BV_Pyramid::u32_Load(char* p) {
    char* cur = p;
    unsigned long n = u32_Load__17BV_BoundingVolumeFPc(this, p);
    cur = cur + n;
    unsigned long cnt = fn_8002CCDC(&cur, 2, 0, 0);
    if (cnt < 2) {
        MTH_tt_Vector3 va, vb, vc, vd, ve;
        fn_8002CE84(&va, &cur, 2, 0);
        fn_8002CE84(&vb, &cur, 2, 0);
        fn_8002CE84(&vc, &cur, 2, 0);
        fn_8002CE84(&vd, &cur, 2, 0);
        fn_8002CE84(&ve, &cur, 2, 0);
        fn_8002CE54(&cur, 2, 0);
        s0 = -vb.y;
        s1 = ve.x;
        s2 = ve.z;
    } else {
        s0 = fn_8002CE54(&cur, 2, 0);
        s1 = fn_8002CE54(&cur, 2, 0);
        s2 = fn_8002CE54(&cur, 2, 0);
    }
    return (unsigned long)(cur - p);
}

// 0x8001A1D0: box overlap against the cone's AABB (slot 14 conversion)
// NONMATCHING: 90.7% block layout of the false exits (target shares one li/b and inlines others)
bool BV_Pyramid::b_Intersect(const MTH_tt_TrMatrix& m, const MTH_tt_Box& box) const {
    MTH_tt_Box tb;
    this->ToAABox(m, tb);
    if (tb.mx.x < box.mn.x || tb.mn.x > box.mx.x || tb.mx.y < box.mn.y || tb.mn.y > box.mx.y ||
        tb.mx.z < box.mn.z || tb.mn.z > box.mx.z) {
        return false;
    }
    return true;
}

// 0x8001A288: sphere overlap: squared distance from the sphere centre to the AABB against r*r
bool BV_Pyramid::b_Intersect(const MTH_tt_TrMatrix& m, const MTH_tt_Sphere& s) const {
    MTH_tt_Box tb;
    this->ToAABox(m, tb);
    float d = 0.0f;
    float t = tb.mn.x - s.c.x;
    if (t > 0.0f) d = t * t;
    t = tb.mn.y - s.c.y;
    if (t > 0.0f) d = d + t * t;
    t = tb.mn.z - s.c.z;
    if (t > 0.0f) d = d + t * t;
    t = s.c.x - tb.mx.x;
    if (t > 0.0f) d = t * t;
    t = s.c.y - tb.mx.y;
    if (t > 0.0f) d = d + t * t;
    t = s.c.z - tb.mx.z;
    if (t > 0.0f) d = d + t * t;
    return d < s.r * s.r;
}

// 0x8001A388: distances of the cone's extent along a plane (a = max, b = min)
// NONMATCHING: 95.7% compare-branch encoding for the sign test, one extra instruction
void BV_Pyramid::GetDistFromPlane(const MTH_tt_TrMatrix& m, const MTH_tt_Plane& pl, float& a, float& b) const {
    MTH_tt_Vector3 t, v20, v14, v8;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&t, &m.t);
    fn_80015FD4(&v14, TR_AXIS(m, 0), s1);
    fn_80015FD4(&v8, TR_AXIS(m, 2), s2);
    fn_80015FD4(&v20, TR_AXIS(m, 1), s0);
    float f30;
    float f29 = pl.d + MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&pl.n, &t);
    f30 = f29;
    float p20 = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&v20, &pl.n);
    if (p20 > 0.0f || p20 == 0.0f) {
        f29 = f29 + p20;
    } else {
        f30 = f29 + p20;
    }
    float f31 = fn_80016250(MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&v8, &pl.n));
    float e = fn_80016250(MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&v14, &pl.n)) + f31;
    a = f29 + e;
    b = f30 - e;
}

// 0x8001A4B8: distances of the cone's extent along an AABox (c, h): a = max of the upper, b = max of the lower
void BV_Pyramid::GetDistFromAABox(const MTH_tt_TrMatrix& m, const MTH_tt_Vector3& c, const MTH_tt_Vector3& h,
                                  float& a, float& b) const {
    MTH_tt_HVecBox tb;
    this->ToAABox(m, tb);
    MTH_tt_Vector3 v20, v14, v8;
    fn_80010CE0(&v20, &tb.c, &c);
    v20.x = fn_80016250(v20.x);
    v20.y = fn_80016250(v20.y);
    v20.z = fn_80016250(v20.z);
    fn_80010CE0(&v20, &v20, &h);
    fn_80010CE0(&v14, &v20, &tb.h);
    MTH_Vec3Add(&v8, &v20, &tb.h);
    b = MTH_M_f32_Max(v14.x, v14.y);
    b = MTH_M_f32_Max(b, v14.z);
    a = MTH_M_f32_Max(v8.x, v8.y);
    a = MTH_M_f32_Max(a, v8.z);
}

// 0x8001A5C4: distances of the cone's extent along an oriented box (o = rotation rows + translation, h)
// Matched: inlined MTH_Matrix44InvertOrtho + Vec3Transform as one asm block of register variables; CW schedules and
// allocates it, the declaration order of the register variables fixes the registers (found by search).
void BV_Pyramid::GetDistFromOOBox(const MTH_tt_TrMatrix& m, const MTH_tt_Matrix44& o_, const MTH_tt_Vector3& h,
                                  float& a, float& b) const {
    // Inverse of the OOBox frame: rows B[i] = column i of the rotation, column 3 = (0,0,0,1),
    // translation row = -t rotated by the transposed 3x3 (inlined MTH_Matrix44InvertOrtho + Vec3Transform).
    MTH_tt_Matrix44 B;
    {
        register const float* i = (const float*)&o_;
        register float* o = (float*)&B;
        register float* t = (float*)&B + 12;
        register float one = 1.0f;
        register float z = 0.0f;
        register float vJ;
        register float p2;
        register float p5;
        register float vA;
        register float vB;
        register float p4;
        register float p3;
        register float vK;
        register float q2;
        register float w0;
        register float vH;
        register float p0;
        register float p1;
        register float vE;
        register float vC;
        register float vD;
        register float vF;
        asm {
            psq_l vA, 0x0(i), 0, 0
            psq_l vB, 0x10(i), 0, 0
            psq_l vC, 0x30(i), 0, 0
            ps_merge00 vD, vA, vB
            lfs vE, 0x38(i)
            ps_merge11 vF, vA, vB
            psq_l vA, 0x20(i), 0, 0
            ps_neg vH, vC
            psq_st vF, 0x10(o), 0, 0
            ps_merge11 vF, vA, vA
            fneg vE, vE
            psq_l vJ, 0x8(i), 0, 0
            psq_l vK, 0x18(i), 0, 0
            psq_st vD, 0x0(o), 0, 0
            ps_merge00 vD, vJ, vK
            psq_l vJ, 0x28(i), 0, 0
            stfs one, 0x3c(o)
            stfs z, 0xc(o)
            stfs z, 0x1c(o)
            stfs z, 0x2c(o)
            psq_st vD, 0x20(o), 0, 0
            stfs vA, 0x8(o)
            stfs vF, 0x18(o)
            stfs vJ, 0x28(o)
            psq_st vH, 0x0(t), 0, 0
            stfs vE, 0x38(o)
            psq_l p0, 0(t), 0, 0
            psq_l p2, 0(o), 0, 0
            psq_l p1, 8(t), 1, 0
            ps_muls0 p3, p2, p0
            psq_l p2, 0x10(o), 0, 0
            psq_l p5, 0x18(o), 1, 0
            ps_madds1 p4, p2, p0, p3
            psq_l p2, 0x20(o), 0, 0
            ps_madds0 p3, p2, p1, p4
            psq_l p4, 0x8(o), 1, 0
            ps_merge00 q2, p4, p5
            psq_l p5, 0x28(o), 1, 0
            psq_st p3, 0(t), 0, 0
            ps_mul p4, p0, q2
            ps_mul q2, p1, p5
            ps_sum0 p5, p4, p5, p4
            ps_add w0, q2, p5
            psq_st w0, 8(t), 1, 0
        }
    }

    MTH_tt_Matrix44 T;
    MTH_Matrix33MulTr(&T, (const MTH_tt_Matrix44*)&m, &m.t, &B);

    MTH_tt_Vector3 v6c, v60;
    union { MTH_tt_Vector3 v; float w[4]; } d;            // 16-byte slot (HVec-style) for |centre|
    MTH_tt_Vector3 v44, v38, v2c, v20, v14, v8;
    fn_80015FD4(&v20, (const MTH_tt_Vector3*)T.m[0], s1);
    fn_80015FD4(&v14, (const MTH_tt_Vector3*)T.m[2], s2);
    fn_80015FD4(&v2c, (const MTH_tt_Vector3*)T.m[1], s0);
    fn_80015FD4(&v8, &v2c, 0.5f);
    MTH_Vec3Add(&v60, (const MTH_tt_Vector3*)T.m[3], &v8);

    v6c.x = fn_80016250(v20.x) + fn_80016250(v8.x) + fn_80016250(v14.x);
    v6c.y = fn_80016250(v20.y) + fn_80016250(v8.y) + fn_80016250(v14.y);
    v6c.z = fn_80016250(v20.z) + fn_80016250(v8.z) + fn_80016250(v14.z);

    d.v.x = fn_80016250(v60.x);
    d.v.y = fn_80016250(v60.y);
    d.v.z = fn_80016250(v60.z);
    fn_80010CE0(&d.v, &d.v, &h);
    fn_80010CE0(&v44, &d.v, &v6c);
    MTH_Vec3Add(&v38, &d.v, &v6c);

    b = MTH_M_f32_Max(v44.x, v44.y);
    b = MTH_M_f32_Max(b, v44.z);
    a = MTH_M_f32_Max(v38.x, v38.y);
    a = MTH_M_f32_Max(a, v38.z);
}
