// Dynamics (DYN) statics, engine 0x8009F660-0x800A42C4 (packet D0523). The DYN_ functions are static members of
// DYN: they take no DYN* (the mangled names carry no `this`).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44, MTH_M_VecCopy

struct MTH_tt_TrMatrix;
struct COB_tt_GameMaterial;
struct COB_tt_GameMaterialList_;
struct K3D_geometric_Octree;
struct COB {
    static COB_tt_GameMaterial* pt_SearchGameMaterial(COB_tt_GameMaterialList_* list, unsigned long id);
};
struct K3D_geometric {
    unsigned long GMatID(unsigned long a, unsigned long b, unsigned long c);
};
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3MulEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
long MTH_b_Vec3Null(const MTH_tt_Vector3* v);

struct MTH_tt_TrMatrix;
struct OBJ {
    char* pt_GetMatrixOld();
    void SetMatrixTranslation(const MTH_tt_Vector3* t, unsigned long a, unsigned long b);
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
};
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

// Second copy form seen in the engine: both halves loaded, then both stored (two register temporaries).
#define DYN_M_VecCopy2(d, s) { register MTH_tt_Vector3* _d2 = (d); register const MTH_tt_Vector3* _s2 = (s); register float _a2, _b2;     asm { psq_l _a2, 0(_s2), 0, 0; psq_l _b2, 8(_s2), 1, 0; psq_st _a2, 0(_d2), 0, 0; psq_st _b2, 8(_d2), 1, 0 } }
// MTH_M_VecCopy with a register temporary: a hard-coded f0 in an asm block makes CodeWarrior keep f0 out of the
// function's float allocation, which the original code does not do.
#define DYN_M_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _f;     asm { psq_l _f, 0(_s), 0, 0; psq_st _f, 0(_d), 0, 0; psq_l _f, 8(_s), 1, 0; psq_st _f, 8(_d), 1, 0 } }
// Same copy with the temporaries declared the other way round (first half through f1, second through f0).
#define DYN_M_VecCopy2r(d, s) { register MTH_tt_Vector3* _d2 = (d); register const MTH_tt_Vector3* _s2 = (s); register float _b2, _a2;     asm { psq_l _a2, 0(_s2), 0, 0; psq_l _b2, 8(_s2), 1, 0; psq_st _a2, 0(_d2), 0, 0; psq_st _b2, 8(_d2), 1, 0 } }
// Copy whose source expression is evaluated first (a call result: the destination address is set up after it).
#define DYN_M_VecCopySF(d, s) { register MTH_tt_Vector3* _d; register const MTH_tt_Vector3* _s; register float _f;     _s = (s); _d = (d); asm { psq_l _f, 0(_s), 0, 0; psq_st _f, 0(_d), 0, 0; psq_l _f, 8(_s), 1, 0; psq_st _f, 8(_d), 1, 0 } }
// Reads a const parameter through a non-const view. CodeWarrior assumes that the object behind a const pointer
// PARAMETER is never written in the function, so its loads float above stores to locals and asm copies; the
// original keeps them in source order (as for non-const pointers). Reading the pointer back through its address
// drops that assumption without emitting code. PC port: plain `p`.
inline MTH_tt_Vector3* DYN_NC(const MTH_tt_Vector3* p) { return *(MTH_tt_Vector3**)&p; }

struct DYN {
    static void ComputeSumOfForces(float f, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, MTH_tt_Vector3* out);
    static void ComputeSpeedAfterDt(float dt, const MTH_tt_Vector3* speed, float gain, const MTH_tt_Vector3* mass,
                                    const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, MTH_tt_Vector3* out,
                                    MTH_tt_TrMatrix* m, unsigned long flags);
    static void ComputePosAfterDt(float dt, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float gain,
                                  const MTH_tt_Vector3* c, const MTH_tt_Vector3* d, const MTH_tt_Vector3* e,
                                  MTH_tt_Vector3* out, MTH_tt_TrMatrix* m, unsigned long flags);
    static void ComputeInitialSpeedToReachAPointInTime(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T,
                                                       const MTH_tt_Vector3* c, const MTH_tt_Vector3* d, float g,
                                                       MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, unsigned long flags);
    static long MinimumImpulseWithZ(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T, const MTH_tt_Vector3* c,
                                    const MTH_tt_Vector3* d, float g, float* outScalar, MTH_tt_Vector3* outVec,
                                    const MTH_tt_TrMatrix* m, unsigned long flags);
    static long MinimumImpulse(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T, const MTH_tt_Vector3* c,
                               const MTH_tt_Vector3* d, float* outScalar, MTH_tt_Vector3* outVec,
                               const MTH_tt_TrMatrix* m, unsigned long flags);
    void CleanDyingCOBFromReportList();
    void ComputeRejection(MTH_tt_Vector3* lo, MTH_tt_Vector3* hi);
    void ZDMCollideOctreeNode(long a, COB* cob, K3D_geometric_Octree* oct, unsigned short idx, unsigned long* out);
    void ScaleVertexInTheEllipseWorld(MTH_tt_Vector3* out, MTH_tt_Vector3* scale);
    void ScaleVectorInTheEllipseWorld(MTH_tt_Vector3* out, MTH_tt_Vector3* scale);
    void ComputeShapeGlobalVars(long i);
    long b_EllipseTriangle(long a, MTH_tt_Vector3* p0, MTH_tt_Vector3* p1, MTH_tt_Vector3* p2, MTH_tt_Vector3* n,
                           unsigned long shape, unsigned long list, unsigned long* out);
};

// Wild Magic (Wml) pieces used by the shape tests. The default Vector3 ctor is out of line (fn_800111D0); here
// it is an empty inline ctor plus an explicit call, which gives the same code.
namespace Wml {
template<int N, class Real> class Vector {
public:
    Vector() {}
    Vector(const Real* pfTuple);
    Vector& operator*=(Real fScalar);
    Real m_afTuple[N];
};
template<class Real> class Vector3 : public Vector<3, Real> {
public:
    Vector3() {}
    Vector3(Real fX, Real fY, Real fZ);
    Vector3& operator=(MTH_tt_Vector3* pkV);
    Vector3& operator=(const Vector<3, Real>& rkV);
    void SetV3(MTH_tt_Vector3* pkV);
};
template<class Real> class Triangle3 {
public:
    Triangle3();
    void Set(MTH_tt_Vector3* pkP0, MTH_tt_Vector3* pkP1, MTH_tt_Vector3* pkP2);
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kEdge0;
    Vector3<Real> m_kEdge1;
};
template<class Real> class Sphere3;
template<class Real> class Box3 {
public:
    Vector3<Real>& Axis(int i);
    Real& Extent(int i);
};
template<class Real> bool FindIntersection(const Triangle3<Real>& rkTri, const Vector3<Real>& rkTriVelocity,
                                           const Box3<Real>& rkBox, const Vector3<Real>& rkBoxVelocity,
                                           Real& rfTFirst, Real fTMax, int& riQuantity, Vector3<Real>* akP);
template<class Real> bool FindIntersection(const Triangle3<Real>& rkTri, const Vector3<Real>& rkTriVelocity,
                                           const Sphere3<Real>& rkSphere, const Vector3<Real>& rkSphereVelocity,
                                           Real& rfTFirst, Real fTMax, int& riQuantity, Vector3<Real>* akP);
}  // namespace Wml
extern "C" void fn_800111D0(void* self);                    // Wml::Vector3<float>::Vector3()
extern "C" void* fn_80010BF0(void* sphere);                 // Wml::Sphere3<float>::Center()
extern "C" float* fn_80010BF8(void* sphere);                // Wml::Sphere3<float>::Radius()
extern "C" void* fn_80007600(void* box);                    // Wml::Box3<float>::Center()
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);

extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);   // out = in * s
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);             // v = (x, y, z)
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" double fn_802B844C(float x);                                                // exp

// ---- 0x8009F660: out = a * f + b (a NULL -> zero, b NULL -> skipped)
void DYN::ComputeSumOfForces(float f, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, MTH_tt_Vector3* out) {
    if (a != 0) {
        DYN_M_VecCopy(out, a);
        fn_80015FD4(out, out, f);
    } else {
        fn_80017540(out, 0.0f, 0.0f, 0.0f);
    }
    if (b != 0) {
        MTH_Vec3Add(out, out, b);
    }
}

// ---- 0x8009F6E8: speed after dt under a force (gain-scaled), exponential damping per axis when mass != 0.
// flags bit 0 = do nothing, bit 1 = transform by the inverse of m (when m), bit 8 = write only the z component.
void DYN::ComputeSpeedAfterDt(float dt, const MTH_tt_Vector3* speed, float gain, const MTH_tt_Vector3* mass,
                              const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, MTH_tt_Vector3* out,
                              MTH_tt_TrMatrix* m, unsigned long flags) {
    char inv[0x90];
    MTH_tt_Vector3 force, v, vnew, fp, acc, rel, tmp;
    if ((flags & 1) == 0) {
        MTH_tt_Vector3* pm = DYN_NC(mass);
        DYN::ComputeSumOfForces(gain, a, b, &force);
        bool useM = ((flags & 2) != 0) && (m != 0);
        if (useM) {
            MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
            MTH_Matrix44Vec3Transform(&fp, (const MTH_tt_Matrix44*)(inv + 0x40), &force);
            MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)(inv + 0x40), speed);
        } else {
            DYN_M_VecCopy2r(&fp, &force);
            DYN_M_VecCopy(&v, DYN_NC(speed));
        }
        acc.x = (0.0f != pm->x) ? fp.x / pm->x : 0.0f;
        acc.y = (0.0f != pm->y) ? fp.y / pm->y : 0.0f;
        acc.z = (0.0f != pm->z) ? fp.z / pm->z : 0.0f;
        fn_80010CE0(&rel, &acc, &v);
        if (0.0f != pm->x) {
            vnew.x = acc.x - rel.x * (float)fn_802B844C(-pm->x * dt / gain);
        } else {
            vnew.x = dt * (fp.x / gain) + v.x;
        }
        if (0.0f != pm->y) {
            float e = (float)fn_802B844C(-pm->y * dt / gain);
            vnew.y = acc.y - rel.y * e;
        } else {
            vnew.y = dt * (fp.y / gain) + v.y;
        }
        if (0.0f != pm->z) {
            float e = (float)fn_802B844C(-pm->z * dt / gain);
            vnew.z = acc.z - rel.z * e;
        } else {
            vnew.z = dt * (fp.z / gain) + v.z;
        }
        if (useM) {
            if ((flags & 0x100) != 0) {
                MTH_Matrix44Vec3Transform(&tmp, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &vnew);
                out->z = tmp.z;
            } else {
                MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &vnew);
            }
        } else {
            if ((flags & 0x100) != 0) {
                out->z = vnew.z;
            } else {
                DYN_M_VecCopy(out, &vnew);
            }
        }
    }
}

// NONMATCHING: 99.4% fp register choice in the exp branch (fp.x / 1/k swapped), logic verified
// ---- 0x8009F9AC: position after dt under a force. Axis terms are integrated closed-form (exp when mass != 0).
// flags bit 0 = out = a + b * dt, bit 1 = transform by the inverse of m (when m).
#define DYN_POS_AXIS(cc, fpc, vc, tvc, tfc)                                                     \
    k = cc;                                                                                     \
    if (k) {                                                                                    \
        float q, ex, acc;                                                                       \
        ex = (float)fn_802B844C(-k * dt / gain);                                                \
        q = dt / k;                                                                             \
        acc = (1.0f / k) * fpc;                                                                 \
        tfc = fpc * q;                                                                          \
        tvc = (acc - vc) * ((gain * (ex - 1.0f)) / k);                                          \
    } else {                                                                                    \
        tfc = fpc * ((dt * dt) / (2.0f * gain));                                                \
        tvc = vc * dt;                                                                          \
    }
void DYN::ComputePosAfterDt(float dt, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float gain,
                            const MTH_tt_Vector3* c, const MTH_tt_Vector3* d, const MTH_tt_Vector3* e,
                            MTH_tt_Vector3* out, MTH_tt_TrMatrix* m, unsigned long flags) {
    char inv[0x90];
    MTH_tt_Vector3 fp, force, v, w, w2, res, tf, tv;
    float k;
    DYN_M_VecCopy(out, DYN_NC(a));
    if ((flags & 1) != 0) {
        MTH_tt_Vector3* pb = DYN_NC(b);
        tv.x = pb->x * dt;
        tv.y = pb->y * dt;
        tv.z = pb->z * dt;
        MTH_Vec3Add(out, out, &tv);
        return;
    }
    DYN::ComputeSumOfForces(gain, d, e, &force);
    bool useM = ((flags & 2) != 0) && (m != 0);
    if (useM) {
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
        MTH_Matrix44Vec3Transform(&fp, (const MTH_tt_Matrix44*)(inv + 0x40), &force);
        MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)(inv + 0x40), DYN_NC(b));
        MTH_Matrix44Vec3Transform(&w, (const MTH_tt_Matrix44*)(inv + 0x40), DYN_NC(a));
        MTH_Vec3Add(&w, &w, (const MTH_tt_Vector3*)(inv + 0x80));
    } else {
        DYN_M_VecCopy2r(&fp, &force);
        DYN_M_VecCopy(&v, DYN_NC(b));
        DYN_M_VecCopy(&w, DYN_NC(a));
    }
    DYN_M_VecCopy2(&w2, &w);
    DYN_POS_AXIS(DYN_NC(c)->x, fp.x, v.x, tv.x, tf.x)
    DYN_POS_AXIS(DYN_NC(c)->y, fp.y, v.y, tv.y, tf.y)
    DYN_POS_AXIS(DYN_NC(c)->z, fp.z, v.z, tv.z, tf.z)
    MTH_Vec3Add(&w2, &w2, &tf);
    MTH_Vec3Add(&w2, &w2, &tv);
    if (useM) {
        MTH_Matrix44Vec3Transform(&res, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &w2);
        MTH_Vec3Add(&res, &res, (const MTH_tt_Vector3*)((const char*)m + 0x80));
        DYN_M_VecCopy(out, &res);
    } else {
        DYN_M_VecCopy(out, &w2);
    }
}
#undef DYN_POS_AXIS

// NONMATCHING: 99.0% fp register choice in the exp branch, logic verified
// ---- 0x8009FD74: initial speed that reaches the point b - a at time T under force d (gain g), axis-wise
// (exp-damped when mass c != 0). out == 0 -> nothing.
#define DYN_INITSPEED_AXIS(cc, ddc, dvc, ac, bc, cc2, resc)                                     \
    k = cc;                                                                                     \
    if (k) {                                                                                    \
        float tt, dx, nk;                                                                       \
        tt = T * ((float)fn_802B844C(-k * g / T) - 1.0f);                                       \
        dx = ddc;                                                                               \
        nk = -k;                                                                                \
        ac = dx / k;                                                                            \
        bc = dvc * (nk / tt);                                                                   \
        cc2 = dx * (g / tt);                                                                    \
        resc = cc2 + (ac + bc);                                                                 \
    } else {                                                                                    \
        ac = dvc * (1.0f / g);                                                                  \
        bc = ddc * (g / (2.0f * T));                                                            \
        resc = ac - bc;                                                                         \
    }
void DYN::ComputeInitialSpeedToReachAPointInTime(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T,
                                                 const MTH_tt_Vector3* c, const MTH_tt_Vector3* d, float g,
                                                 MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, unsigned long flags) {
    if (out == 0) {
        return;
    }
    char inv[0x90];
    MTH_tt_Vector3 va, vb, vc, res, dv, tmp, dd;
    float k;
    fn_80010CE0(&tmp, b, a);
    bool useM = ((flags & 2) != 0) && (m != 0);
    if (useM) {
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
        MTH_Matrix44Vec3Transform(&dd, (const MTH_tt_Matrix44*)(inv + 0x40), d);
        MTH_Matrix44Vec3Transform(&dv, (const MTH_tt_Matrix44*)(inv + 0x40), &tmp);
    } else {
        DYN_M_VecCopy(&dd, DYN_NC(d));
        DYN_M_VecCopy2r(&dv, &tmp);
    }
    DYN_INITSPEED_AXIS(DYN_NC(c)->x, dd.x, dv.x, va.x, vb.x, vc.x, res.x)
    DYN_INITSPEED_AXIS(DYN_NC(c)->y, dd.y, dv.y, va.y, vb.y, vc.y, res.y)
    DYN_INITSPEED_AXIS(DYN_NC(c)->z, dd.z, dv.z, va.z, vb.z, vc.z, res.z)
    if (useM) {
        MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &res);
    } else {
        DYN_M_VecCopy(out, &res);
    }
}
#undef DYN_INITSPEED_AXIS

// NONMATCHING: 98.3% fp register allocation of the two Newton loops (r, v and the coefficients are coloured in
// another order than the original), logic verified
// ---- 0x800A009C: solves the gain that reaches b with the z component constrained (Newton on exp), then the
// initial speed for it. d.z == 0 -> out = 0 and returns 1/2. Returns 0 on the solved path.
extern "C" float fn_80016250(float x);            // fabs
float f32_Sqrt(float x);                          // f32_Sqrt__Ff
long DYN::MinimumImpulseWithZ(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T, const MTH_tt_Vector3* c,
                              const MTH_tt_Vector3* d, float g, float* outScalar, MTH_tt_Vector3* outVec,
                              const MTH_tt_TrMatrix* m, unsigned long flags) {
    if (!d->z) {
        if (outScalar != 0) {
            *outScalar = 0.0f;
        }
        if (outVec != 0) {
            fn_80017540(outVec, 0.0f, 0.0f, 0.0f);
        }
        return T ? 2 : 1;
    }
    char inv[0x90];
    MTH_tt_Vector3 dv, pa, pb, tmp, solved, dd;
    fn_80010CE0(&tmp, b, a);
    if (a->z > b->z) {
        g = g;                      // empty in the original; keeps the `ble body; b skip` layout
    } else {
        g += b->z - a->z;
    }
    bool useM = ((flags & 2) != 0) && (m != 0);
    if (useM) {
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
        MTH_Matrix44Vec3Transform(&dd, (const MTH_tt_Matrix44*)(inv + 0x40), d);
        MTH_Matrix44Vec3Transform(&dv, (const MTH_tt_Matrix44*)(inv + 0x40), &tmp);
        MTH_Matrix44Vec3Transform(&pa, (const MTH_tt_Matrix44*)(inv + 0x40), a);
        MTH_Vec3Add(&pa, &pa, (const MTH_tt_Vector3*)(inv + 0x80));
        MTH_Matrix44Vec3Transform(&pb, (const MTH_tt_Matrix44*)(inv + 0x40), b);
        MTH_Vec3Add(&pb, &pb, (const MTH_tt_Vector3*)(inv + 0x80));
    } else {
        DYN_M_VecCopy(&dd, DYN_NC(d));
        DYN_M_VecCopy2r(&dv, &tmp);
        DYN_M_VecCopy(&pa, DYN_NC(a));
        DYN_M_VecCopy(&pb, DYN_NC(b));
    }
    float r, cz, v, A, E, B, C, D;
    cz = c->z;
    if (cz) {
        r = 1000.0f;
        v = 0.5f;
        A = dd.z / cz;
        D = ((T * dd.z) / (cz * cz)) - g;
        B = (-T * dd.z) / (cz * cz);
        C = (-dd.z) / cz;
        while (fn_80016250(r) > 0.1f) {
            float e = (float)fn_802B844C((cz * v) / T);
            r = B * e + (A * v + D);
            if (fn_80016250(r) < 0.1f) {
                break;
            }
            float e2 = (float)fn_802B844C((cz * v) / T);
            v -= r / (C * e2 + A);
        }
        float e1 = (float)fn_802B844C((cz * v) / T);
        float t = A * (1.0f - e1);
        E = dd.z / cz;
        float P = E - t;
        float Q = pa.z - pb.z;
        float tz = T / cz;
        C = Q - tz * P;
        B = tz * P;
        D = -P;
        r = 1000.0f;
        v = 10.0f;
        while (fn_80016250(r) > 0.1f) {
            float e = (float)fn_802B844C((-cz * v) / T);
            r = B * e + (E * v + C);
            if (fn_80016250(r) < 0.1f) {
                break;
            }
            float e2 = (float)fn_802B844C((-cz * v) / T);
            v -= r / (D * e2 + E);
        }
    } else {
        float s0 = f32_Sqrt((-2.0f * T * g) / dd.z);
        float f22z = (-dd.z * s0) / T;
        float t0 = ((2.0f * dd.z) * (b->z - a->z)) / T;
        float s1 = f32_Sqrt(fn_80016250(f22z * f22z + t0));
        v = (T * (-f22z - s1)) / dd.z;
    }
    DYN::ComputeInitialSpeedToReachAPointInTime(a, b, T, c, d, v, &solved, m, flags);
    if (outScalar != 0) {
        *outScalar = v;
    }
    if (outVec != 0) {
        DYN_M_VecCopy(outVec, &solved);
    }
    return 0;
}

// NONMATCHING: 95.0% fp register allocation and scheduling of the Newton coefficients (all 18 saved FPRs + 4
// spills in both), logic verified
// ---- 0x800A0524: 3D variant of MinimumImpulseWithZ: solves the gain v (Newton on a polynomial in exp(-cz/T * v),
// threshold 0.01) or, with cz == 0, v = sqrt(|-2 T |dv| / |dd||); then the initial speed for it. The z terms of
// the initial-speed formula are computed into unused temporaries at the end of the Newton branch (as in the
// original). Returns 0 on the solved path, 1/2 (T == 0 / T != 0) when d.z == 0.
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
long DYN::MinimumImpulse(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T, const MTH_tt_Vector3* c,
                         const MTH_tt_Vector3* d, float* outScalar, MTH_tt_Vector3* outVec,
                         const MTH_tt_TrMatrix* m, unsigned long flags) {
    if (!d->z) {
        if (outScalar != 0) {
            *outScalar = 0.0f;
        }
        if (outVec != 0) {
            fn_80017540(outVec, 0.0f, 0.0f, 0.0f);
        }
        return T ? 2 : 1;
    }
    char inv[0x90];
    MTH_tt_Vector3 dd, va, vb, vc, tmp, dv, pa, pb, res;
    fn_80010CE0(&tmp, b, a);
    bool useM = ((flags & 2) != 0) && (m != 0);
    if (useM) {
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
        MTH_Matrix44Vec3Transform(&dd, (const MTH_tt_Matrix44*)(inv + 0x40), d);
        MTH_Matrix44Vec3Transform(&dv, (const MTH_tt_Matrix44*)(inv + 0x40), &tmp);
        MTH_Matrix44Vec3Transform(&pa, (const MTH_tt_Matrix44*)(inv + 0x40), a);
        MTH_Vec3Add(&pa, &pa, (const MTH_tt_Vector3*)(inv + 0x80));
        MTH_Matrix44Vec3Transform(&pb, (const MTH_tt_Matrix44*)(inv + 0x40), b);
        MTH_Vec3Add(&pb, &pb, (const MTH_tt_Vector3*)(inv + 0x80));
    } else {
        DYN_M_VecCopy(&dd, DYN_NC(d));
        DYN_M_VecCopy2r(&dv, &tmp);
        DYN_M_VecCopy(&pa, DYN_NC(a));
        DYN_M_VecCopy(&pb, DYN_NC(b));
    }
    float cz = c->z;
    float zero = 0.0f;
    float v;
    if (cz != zero) {
        float f3 = dd.z / cz;
        float f20 = cz / T;
        float f6 = dd.z / T;
        float f9 = f6 * f6;
        float f3k = 2.0f * f20;
        float f2 = ((-cz) * dv.z) / T;
        float f1 = 2.0f * f3;
        float f8 = f1 * f6;
        float f7 = f1 * f2;
        float f30 = -f20;
        f1 = -2.0f * f8 - f20 * f7;
        float f25 = f3k * f9;
        float f0 = 2.0f * f2;
        float f6n = f0 * f6;
        float f24 = f20 * f7 + f8;
        f1 = f6n + f1;
        float s114 = f8 - f6n;
        f0 = 2.0f * f9 + f30 * f8;
        float f23 = f20 * f8;
        float f27 = f3k * (f2 * f2) + f1;
        float f28 = -2.0f * f9;
        float f26 = f3k * f6n + f0;
        float s110 = f26 - f20 * f27;
        float s10c = 2.0f * f25 - f20 * f26;
        float s108 = f30 * f25;
        float f22 = f23 - f3k * f24;
        float f21 = (-2.0f * f20) * f23;
        float r = 1000.0f;
        v = 0.5f;
        while (fn_80016250(r) > 0.01f) {
            float e = (float)fn_802B844C(f30 * v);
            float e2 = e * e;
            r = e2 * (f23 * v + f24) + (e * (v * (f25 * v) + (f26 * v + f27)) + (f28 * v + s114));
            if (fn_80016250(r) < 0.01f) {
                break;
            }
            v -= r / (e2 * (f21 * v + f22) + (e * (v * (s108 * v) + (s10c * v + s110)) + (zero * v + f28)));
        }
        float tt = T * ((float)fn_802B844C(-f20 * v) - 1.0f);
        va.z = dd.z / cz;
        vb.z = dv.z * (-cz / tt);
        vc.z = dd.z * (v / tt);
    } else {
        float ldv = PSVECMag(&dv);
        float ldd = PSVECMag(&dd);
        v = f32_Sqrt(fn_80016250((-2.0f * T * ldv) / ldd));
    }
    DYN::ComputeInitialSpeedToReachAPointInTime(a, b, T, c, d, v, &res, m, flags);
    if (outScalar != 0) {
        *outScalar = v;
    }
    if (outVec != 0) {
        DYN_M_VecCopy(outVec, &res);
    }
    return 0;
}

// NONMATCHING: 99.6% fp register choice (f29/f31 swapped: the call result and the 0x44 value), logic verified
// ---- 0x800A0A3C: per-frame update of the object's ellipse/contact vector at self+0x310 (friction-like damping
// of the contact velocity, plus a slide term when the contact is above the 0x318 threshold).
extern float lbl_8054DBB8;                  // frame step (runtime value)
extern MTH_tt_Vector3 lbl_80424200;         // up axis (0, 0, 1)
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);
extern "C" void fn_800A0A3C(char* self, char* cob) {
    MTH_tt_Vector3 t68, t5c, t50, t44, n, t2c, t20, t14, t8;
    char* p = *(char**)(cob + 0xd8);
    float f30 = (p != 0) ? *(float*)(p + 0x40) : 1.0f;
    float f31 = (p != 0) ? *(float*)(p + 0x44) : 0.0f;
    if ((*(unsigned long*)(cob + 0xd0) & 0x20000000) != 0) {
        DYN_M_VecCopy(&n, (const MTH_tt_Vector3*)(cob + 0xb8));
    } else {
        DYN_M_VecCopy(&n, (const MTH_tt_Vector3*)(cob + 0xac));
    }
    float f29 = PSVECMag((const MTH_tt_Vector3*)(self + 0x310));
    long ground = (*(unsigned long*)(cob + 0xd0) & 1) != 0;
    if (ground == 0) {
        float d1 = PSVECMag((const MTH_tt_Vector3*)(self + 0x304));
        if (f29 > *(float*)(self + 0x2dc) || d1 > *(float*)(self + 0x2e0)) {
            *(float*)(self + 0x2e8) = 0.0f;
        } else {
            *(float*)(self + 0x2e8) = *(float*)(self + 0x2e8) + lbl_8054DBB8;
            if (*(float*)(self + 0x2e8) > *(float*)(self + 0x2e4)) {
                *(float*)(self + 0x2e8) = *(float*)(self + 0x2e4);
            }
            f30 *= (*(float*)(self + 0x2e4) - *(float*)(self + 0x2e8)) / *(float*)(self + 0x2e4);
        }
    }
    float nd = -MTH_f32_Vec3DotProduct(&n, (const MTH_tt_Vector3*)(self + 0x310));
    if (nd < 0.0f) {
        f31 = 1.0f;
    }
    DYN_M_VecCopy2r(&t68, &n);
    fn_80015FD4(&t68, &t68, nd);
    MTH_Vec3Add(&t5c, (const MTH_tt_Vector3*)(self + 0x310), &t68);
    fn_80015FD4(&t50, &t68, f31);
    fn_80015FD4(&t44, &t5c, f30);
    if (*(long*)(self + 0x2cc) == 0 && ground != 0 && t44.z > 0.001 && t44.z > *(float*)(self + 0x318)) {
        MTH_Vec3CrossProduct(&t2c, &lbl_80424200, (const MTH_tt_Vector3*)(cob + 0xac));
        fn_80033584(&t2c, &t2c);
        MTH_Vec3CrossProduct(&t20, (const MTH_tt_Vector3*)(cob + 0xac), &t2c);
        if (t20.z < 0.0f) {
            register MTH_tt_Vector3* _v = &t20;
            register float _z = _v->z;
            register float _xy;
            _z = -_z;
            asm {
                psq_l _xy, 0(_v), 0, 0
            }
            _v->z = _z;
            asm {
                ps_neg _xy, _xy
                psq_st _xy, 0(_v), 0, 0
            }
        }
        fn_80015FD4(&t8, &t20, MTH_f32_Vec3DotProduct(&t44, &t20));
        fn_80010CE0(&t14, &t44, &t8);
        fn_80015FD4(&t8, &t20, (t20.z > 0.001) ? (*(float*)(self + 0x318) - t14.z) / t20.z : *(float*)(self + 0x318));
        MTH_Vec3Add(&t44, &t14, &t8);
    }
    MTH_Vec3Add((MTH_tt_Vector3*)(self + 0x310), &t50, &t44);
}

// NONMATCHING: 98.1% register allocation (self in r31 instead of r19), logic verified block by block
// ---- 0x800A0D10: per-frame update of one DYN object (speed/position step, contact window, record collision, matrix
// restore). Written from the asm with the original branch structure; stack slots are named by their use.
extern "C" char* fn_800A56C0(char* self, long a, long b, long* out1, float* out2);
extern "C" void fn_8010FF28(char* obj, void* m, long a, long b);
extern "C" void fn_801109FC(char* obj, long a, long b);
extern "C" float fn_8001B77C(const void* v);          // squared length
extern "C" void fn_8001594C(void* v);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
extern long lbl_8054D148;
inline const MTH_tt_Vector3* DYN_ObjPos(OBJ* o) { return (const MTH_tt_Vector3*)(fn_8006D108(o, 1, 1) + 0x80); }
#define DYN_OBJ ((OBJ*)*(char**)(self + 0x18))
extern "C" void fn_800A0D10(char* self) {
    char oldM[0x90];
    char curM[0x90];
    MTH_tt_Vector3 v94, v88, v7c, v70, v64, v58, v4c, v40, v34, v28, v1c, v10;
    float fc;
    long u8;
    unsigned long hasX;
    char* rep;
    char* last;
    unsigned long i;
    unsigned long k;
    char* sv34;
    char* sv2c;
    char* sv38;
    char* sv3c;
    char* sv40;
    long moved;
    long allStill;
    unsigned long off;
    char* sv28;
    *(unsigned long*)(self + 0x324) = 0;
    hasX = 0;
    char* x8 = *(char**)((char*)DYN_OBJ + 0x8);
    if (x8 != 0 && *(unsigned long*)(x8 + 0x4) != 0) {
        hasX = 1;
    }
    sv28 = *(char**)(self + 0x28);
    moved = 0;
    sv34 = *(char**)(self + 0x34);
    sv2c = *(char**)(self + 0x2c);
    sv38 = *(char**)(self + 0x38);
    sv3c = *(char**)(self + 0x3c);
    sv40 = *(char**)(self + 0x40);
    char* p = fn_8006D108(DYN_OBJ, 1, 1);
    if (curM != p) {
        memcpy(curM, p, 0x90);
    }
    p = DYN_OBJ->pt_GetMatrixOld();
    if (oldM != p) {
        memcpy(oldM, p, 0x90);
    }
    DYN_M_VecCopy(&v88, (const MTH_tt_Vector3*)(self + 0x310));
    rep = fn_800A56C0(self, 1, 0, &u8, &fc);
    DYN::ComputeSpeedAfterDt(lbl_8054DBB8, &v88, *(float*)(self + 0x2d8), (const MTH_tt_Vector3*)(self + 0x2ec),
                             (const MTH_tt_Vector3*)(self + 0x2f8), (const MTH_tt_Vector3*)(self + 0x304),
                             (MTH_tt_Vector3*)(self + 0x310), (MTH_tt_TrMatrix*)fn_8006D108(DYN_OBJ, 1, 1),
                             *(unsigned long*)(self + 0x31c));
    *(unsigned long*)(self + 0x31c) &= ~0x100ul;
    fn_8001B77C(self + 0x304);
    float dt = lbl_8054DBB8;
    last = 0;
    i = 0;
    float dist = 0.0f;
    for (; i < *(unsigned char*)(self + 0x320); i++) {
        if (i == 0) {
            const MTH_tt_Vector3* pos = DYN_ObjPos(DYN_OBJ);
            DYN::ComputePosAfterDt(dt, pos, &v88, *(float*)(self + 0x2d8), (const MTH_tt_Vector3*)(self + 0x2ec),
                                   (const MTH_tt_Vector3*)(self + 0x2f8), (const MTH_tt_Vector3*)(self + 0x304), &v94,
                                   (MTH_tt_TrMatrix*)fn_8006D108(DYN_OBJ, 1, 1), *(unsigned long*)(self + 0x31c));
            DYN_OBJ->SetMatrixTranslation(&v94, 1, 1);
            const MTH_tt_Vector3* oldPos = (const MTH_tt_Vector3*)(DYN_OBJ->pt_GetMatrixOld() + 0x80);
            fn_80010CE0(&v7c, DYN_ObjPos(DYN_OBJ), oldPos);
            unsigned long fl = *(unsigned long*)(self + 0x31c);
            if ((fl & 0x20) == 0 || (fl & 0x40) != 0) {
                goto clear;
            }
            {
                long still = fn_80016250(*(float*)(self + 0x2f8)) <= 0.001f;
                if (still != 0) {
                    still = fn_80016250(*(float*)(self + 0x2fc)) <= 0.001f;
                }
                if (still != 0) {
                    still = fn_80016250(*(float*)(self + 0x300)) <= 0.001f;
                }
                if (still != 0 || u8 != 0 || rep != 0) {
                    goto clear;
                }
            }
            fn_80033584(&v40, (const MTH_tt_Vector3*)(self + 0x2f8));
            {
                float d = MTH_f32_Vec3DotProduct(&v40, &v7c);
                if (d > 0.0f) {
                    fn_80015FD4(&v34, &v40, d);
                    fn_80010CE0(&v28, &v7c, &v34);
                    if (fn_80016250(v28.x) < 0.001f && fn_80016250(v28.y) < 0.001f &&
                        fn_80016250(v28.z) < 0.001f) {
                        *(unsigned long*)(self + 0x31c) |= 0x10;
                        fn_801109FC((char*)DYN_OBJ, 1, 1);
                        DYN_OBJ->SetMatrixTranslation((const MTH_tt_Vector3*)(curM + 0x80), 1, 1);
                        fn_80017540((MTH_tt_Vector3*)(self + 0x310), 0.0f, 0.0f, 0.0f);
                        *(char**)(self + 0x28) = sv28;
                        *(char**)(self + 0x34) = sv34;
                        *(char**)(self + 0x2c) = sv2c;
                        *(char**)(self + 0x38) = sv38;
                        *(char**)(self + 0x3c) = sv3c;
                        *(char**)(self + 0x40) = sv40;
                        ((DYN*)self)->CleanDyingCOBFromReportList();
                        return;
                    }
                }
            }
            *(unsigned long*)(self + 0x31c) &= ~0x10ul;
            *(unsigned long*)(self + 0x31c) &= ~0x20ul;
            goto cleared;
        clear:
            *(unsigned long*)(self + 0x31c) &= ~0x10ul;
            *(unsigned long*)(self + 0x31c) &= ~0x20ul;
        cleared:
            if (hasX != 0) {
                DYN_M_VecCopy(&v88, (const MTH_tt_Vector3*)(self + 0x310));
                char* om = DYN_OBJ->pt_GetMatrixOld();
                moved = 1;
                DYN_M_VecCopy((MTH_tt_Vector3*)(om + 0x80), (const MTH_tt_Vector3*)(curM + 0x80));
                continue;
            }
        } else {
            fn_80015FD4(&v7c, &v88, dt);
            MTH_Vec3Add(&v94, &v7c, DYN_ObjPos(DYN_OBJ));
            DYN_OBJ->SetMatrixTranslation(&v94, 1, 1);
        }
        allStill = 0;
        k = 0;
        off = 0;
        for (; k < *(unsigned long*)(self + 0x2b0); k++, off += 0x28) {
            unsigned char* sh = *(unsigned char**)(self + 0x2b4) + off;
            if ((sh[1] & 2) != 0) {
                continue;
            }
            allStill = 1;
            char* om = DYN_OBJ->pt_GetMatrixOld();
            MTH_Matrix44Vec3Transform(&v64, (const MTH_tt_Matrix44*)om, (const MTH_tt_Vector3*)(sh + 4));
            MTH_Vec3Add(&v64, &v64, (const MTH_tt_Vector3*)(om + 0x80));
            const MTH_tt_Vector3* lp = (const MTH_tt_Vector3*)(*(char**)(self + 0x2b4) + off + 4);
            char* cm = fn_8006D108(DYN_OBJ, 1, 1);
            MTH_Matrix44Vec3Transform(&v58, (const MTH_tt_Matrix44*)cm, lp);
            MTH_Vec3Add(&v58, &v58, (const MTH_tt_Vector3*)(cm + 0x80));
            fn_80010CE0(&v4c, &v58, &v64);
            dist = PSVECMag(&v4c);
            // 0.030000001f = 0x3CF5C290: the target constant is one ulp above the float nearest to 0.03
            if (dist > 0.030000001f * lbl_8054DBB8 || (*(unsigned long*)(self + 0x31c) & 0x40) != 0) {
                allStill = 0;
                break;
            }
        }
        if (allStill != 0) {
            DYN_OBJ->SetMatrix((const MTH_tt_TrMatrix*)DYN_OBJ->pt_GetMatrixOld(), 1, 1);
            if (*(unsigned long*)(self + 0x324) == 0) {
                fn_8010FF28((char*)DYN_OBJ, curM + 0x40, 1, 1);
            }
            break;
        }
        rep = fn_800A56C0(self, 0, (long)i, &u8, &fc);
        if (u8 != 0) {
            break;
        }
        if (rep == 0) {
            if (hasX != 0 && (moved == 0 || i == 1) && i != 0) {
                const MTH_tt_Vector3* oldPos = (const MTH_tt_Vector3*)(DYN_OBJ->pt_GetMatrixOld() + 0x80);
                fn_80010CE0(&v7c, DYN_ObjPos(DYN_OBJ), oldPos);
                fn_80015FD4(&v7c, &v7c, 0.5f);
                MTH_Vec3Add(&v94, &v7c, (const MTH_tt_Vector3*)(DYN_OBJ->pt_GetMatrixOld() + 0x80));
                DYN_OBJ->SetMatrixTranslation(&v94, 1, 1);
            }
            break;
        }
        float h = *(float*)(self + 0x318);
        if ((*(unsigned long*)(rep + 0xd0) & 0x80000000ul) == 0 && 0.0f != dt) {
            last = rep;
            fn_80015FD4((MTH_tt_Vector3*)(self + 0x310), &v7c, 1.0f / dt);
            const MTH_tt_Vector3* oldPos = (const MTH_tt_Vector3*)(DYN_OBJ->pt_GetMatrixOld() + 0x80);
            fn_80010CE0(&v70, DYN_ObjPos(DYN_OBJ), oldPos);
            float dd = PSVECMag(&v70);
            if (dd != 0.0f && dist != 0.0f) {
                dt = dt - dt * (dd / dist);
            }
            DYN_M_VecCopy(&v88, (const MTH_tt_Vector3*)(self + 0x310));
            fn_800A0A3C(self, rep);
            if (*(long*)(self + 0x2d0) != 0 && *(float*)(self + 0x318) > 0.0f && *(float*)(self + 0x318) > h &&
                (*(unsigned long*)(rep + 0xd0) & 1) != 0) {
                *(float*)(self + 0x318) = h;
            }
        }
        DYN_M_VecCopy(&v88, (const MTH_tt_Vector3*)(self + 0x310));
        char* cm = fn_8006D108(DYN_OBJ, 1, 1);
        char* om = DYN_OBJ->pt_GetMatrixOld();
        if (om != cm) {
            memcpy(om, cm, 0x90);
        }
        if (*(unsigned long*)(self + 0x324) == 0) {
            fn_8010FF28((char*)DYN_OBJ, curM + 0x40, 1, 1);
        }
    }
    if (i == *(unsigned char*)(self + 0x320)) {
        if (last == 0) {
            *(unsigned long*)(self + 0x31c) |= 0x10000000ul;
            if (lbl_8054D148 != 0) {
                char* cm = fn_8006D108(DYN_OBJ, 1, 1);
                if (cm != oldM) {
                    memcpy(cm, oldM, 0x90);
                }
            } else {
                DYN_OBJ->SetMatrixTranslation((const MTH_tt_Vector3*)(oldM + 0x80), 1, 1);
            }
        } else if (rep != last) {
            if (lbl_8054D148 != 0) {
                char* cm = fn_8006D108(DYN_OBJ, 1, 1);
                if (cm != last + 0x1c) {
                    memcpy(cm, last + 0x1c, 0x90);
                }
            } else {
                DYN_OBJ->SetMatrixTranslation((const MTH_tt_Vector3*)(last + 0x9c), 1, 1);
            }
        }
    }
    if (((*(unsigned long*)(self + 0x31c) & 0x80) != 0 || *(long*)(self + 0x2d4) != 0) && *(char**)(self + 0x24) != 0 &&
        *(unsigned long*)(self + 0x3c) != 0xFFFFFFFF) {
        fn_8001594C(&v1c);
        long idx = *(long*)(self + 0x3c);
        while (idx != -1) {
            char* r2 = *(char**)(self + 0x24) + idx * 0xe8;
            if ((*(unsigned long*)(r2 + 0xd0) & 1) != 0) {
                if (*(long*)(self + 0x2d4) != 0) {
                    MTH_Vec3AddScaleEqual(&v1c, (const MTH_tt_Vector3*)(r2 + 0xb8), 0.003f);
                } else {
                    MTH_Vec3AddScaleEqual(&v1c, (const MTH_tt_Vector3*)(r2 + 0xb8), -0.003f);
                }
            }
            idx = *(long*)(r2 + 0xe4);
        }
        MTH_Vec3Add(&v10, &v1c, DYN_ObjPos(DYN_OBJ));
        DYN_OBJ->SetMatrixTranslation(&v10, 1, 1);
    }
    char* om = DYN_OBJ->pt_GetMatrixOld();
    if (om != oldM) {
        memcpy(om, oldM, 0x90);
    }
}
#undef DYN_OBJ

// NONMATCHING: 99.5% fp register choice in the slide branch, logic verified
// ---- 0x800A16CC: fills a collision report (0xE8 bytes) for a contact of shape `a` against COB `cob`: contact point
// pt and resolved position p5 (ellipse-local), triangle normal n, material pair, slide flags. Returns 0 when the mesh
// reaper rejects the contact.
struct DYN_Report_ {
    COB* cob;                                   // +0x00
    MTH_tt_Vector3 pos;                         // +0x04 contact point (world)
    MTH_tt_Vector3 objPos;                      // +0x10 object position at the time of the contact
    char mat[0x90];                             // +0x1C TrMatrix (rotation part at +0x5C, translation at +0x9C)
    MTH_tt_Vector3 dir;                         // +0xAC move direction (or the normal for boxes)
    MTH_tt_Vector3 normal;                      // +0xB8 triangle normal (world)
    float t;                                    // +0xC4 time of impact
    unsigned long shape;                        // +0xC8 triangle index
    unsigned long list;                         // +0xCC material list index
    unsigned long flags;                        // +0xD0
    long dynShape;                              // +0xD4 DYN shape index
    void* gmat0;                                // +0xD8 game material (list +0x34)
    void* gmat1;                                // +0xDC game material (list +0x38)
    char padE0[4];
    long next;                                  // +0xE4 next report index (-1)
};
struct DYN_Shape_ { unsigned char type; unsigned char flags; char pad[2]; MTH_tt_Vector3 pos; MTH_tt_Vector3 size; MTH_tt_Vector3 max; };
struct COB_ { char pad[0x18]; void* sub18; char pad1c[0x24 - 0x1c]; K3D_geometric* geo; char pad28[0x34 - 0x28];
              COB_tt_GameMaterialList_* gml34; COB_tt_GameMaterialList_* gml38; };
struct MTH_tt_Quaternion;
struct VID_tt_MeshReaperParams_;
struct ViD { void ReinitMeshReaperParams(VID_tt_MeshReaperParams_* p); };
extern ViD* lbl_8054DD84;
extern char gs_MeshReaper[0x5c];
extern char gs_MeshReaperParams[0x58];
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_800824C8(long a, long b, long c);
extern "C" void fn_800822A8(long a, long b, float f);
extern "C" void fn_8013B44C(void* a, MTH_tt_Vector3* pos, MTH_tt_Vector3* dir, MTH_tt_Vector3* g, K3D_geometric* geo,
                            unsigned long list, unsigned long shape);
extern "C" float fn_80032FAC(float x);                                       // 1 / sqrt
extern "C" void fn_8003A6C4(void* out, const void* a, const void* b);        // TrMatrix product
extern "C" void fn_80036CC0(void* a, const void* b);
void MTH_QuaternionToMatrix44(MTH_tt_Matrix44* m, const MTH_tt_Quaternion* q);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* m, const MTH_tt_Matrix44* r);
extern "C" long fn_800A16CC(DYN* self, DYN_Report_* r, long a, COB* cob, MTH_tt_Vector3* pt, MTH_tt_Vector3* p5,
                            MTH_tt_Vector3* n, unsigned long shape, float t, unsigned long list, unsigned long* fl) {
    char* s = (char*)self;
    char tm[0x90];
    char tm2[0x90];
    MTH_tt_Vector3 vdc, vd0, vc4, vb8, vac, g, v94, v88, v7c, v70;
    float q[4];
    MTH_tt_Vector3 v50, v44, v38, v2c, v20, v14, v8;
    memset(r, 0, 0xe8);
    MTH_tt_Vector3* mt;
    char* m = s + 0x1d4;
    DYN_M_VecCopy(&r->objPos, (const MTH_tt_Vector3*)(*(char**)(s + 0x44) + 0x80));
    r->cob = cob;
    MTH_Matrix44Vec3Transform(&r->normal, (const MTH_tt_Matrix44*)m, n);
    fn_80033584(&r->normal, &r->normal);
    MTH_Matrix44Vec3Transform(&r->pos, (const MTH_tt_Matrix44*)m, pt);
    mt = (MTH_tt_Vector3*)(m + 0x80);
    MTH_Vec3Add(&r->pos, &r->pos, mt);
    if (MTH_b_Vec3Null((const MTH_tt_Vector3*)(s + 0x2f8)) == 0) {
        fn_80033584(&g, (const MTH_tt_Vector3*)(s + 0x2f8));
    } else {
        fn_80017540(&g, 0.0f, 0.0f, -1.0f);
    }
    {
        register MTH_tt_Vector3* _v = &g;
        register float _z, _xy;
        asm {
            lfs _z, 8(_v)
            psq_l _xy, 0(_v), 0, 0
            fneg _z, _z
            ps_neg _xy, _xy
            stfs _z, 8(_v)
            psq_st _xy, 0(_v), 0, 0
        }
    }
    if (fn_80016250(MTH_f32_Vec3DotProduct(&g, &r->normal)) < *(float*)(s + 0x2c4)) {
        r->flags |= 1;
    } else {
        r->flags |= 2;
    }
    if ((r->flags & 1) != 0 && 0.0f != *(float*)(s + 0x2c0)) {
        fn_800824C8(2, 1, 1);
        fn_800822A8(3, 1, *(float*)(s + 0x8c));
        *(float*)(gs_MeshReaperParams + 0x2c) = f32_Sqrt(1.0f - *(float*)(s + 0x2c0) * *(float*)(s + 0x2c0));
        {
            register MTH_tt_Vector3* _d = &v70;
            register MTH_tt_Vector3* _s = &r->normal;
            register float _xy, _z;
            asm {
                psq_l _xy, 0(_s), 0, 0
                ps_neg _xy, _xy
                psq_st _xy, 0(_d), 0, 0
                lfs _z, 8(_s)
                fneg _z, _z
                stfs _z, 8(_d)
            }
        }
        fn_8013B44C(((COB_*)cob)->sub18, &r->pos, &v70, &g, ((COB_*)cob)->geo, list, shape);
        lbl_8054DD84->ReinitMeshReaperParams((VID_tt_MeshReaperParams_*)gs_MeshReaperParams);
        fn_80015FD4(&v94, &g, -*(float*)(s + 0x8c));
        MTH_Matrix44Vec3Transform(&v88, (const MTH_tt_Matrix44*)(s + 0x1d4), (const MTH_tt_Vector3*)(s + 0x58));
        MTH_Vec3Add(&v88, &v88, (const MTH_tt_Vector3*)(s + 0x254));
        MTH_Vec3Add(&v88, &v88, &v94);
        fn_80010CE0(&v7c, (const MTH_tt_Vector3*)gs_MeshReaper, &v88);
        if (MTH_f32_Vec3DotProduct(&v7c, &g) < *(float*)(s + 0x2c0)) {
            return 0;
        }
    }
    r->shape = shape;
    r->list = list;
    r->dynShape = a;
    r->next = -1;
    r->t = t;
    K3D_geometric* geo = ((COB_*)*(COB**)(s + 0xb0))->geo;
    r->gmat0 = COB::pt_SearchGameMaterial(((COB_*)*(COB**)(s + 0xb0))->gml34, (unsigned short)geo->GMatID(0, list, shape));
    r->gmat1 = COB::pt_SearchGameMaterial(((COB_*)*(COB**)(s + 0xb0))->gml38, (unsigned short)geo->GMatID(1, list, shape));
    fn_80010CE0(&vdc, (const MTH_tt_Vector3*)(s + 0x58), pt);
    if (fl != 0 && (*fl & 1) != 0) {
        r->flags |= 0x80000000;
    }
    if (fl != 0 && (*fl & 2) != 0) {
        r->flags |= 0x20000000;
    }
    if (fl != 0 && (*fl & 4) != 0) {
        r->flags |= 0x10000000;
    }
    long slide;
    if (*(long*)(s + 0x324) == 0) {
        float len = fn_8001B77C(s + 0x310);
        float d = 0.0f;
        if (len != d) {
            fn_80033584(&vc4, (const MTH_tt_Vector3*)(s + 0x310));
            MTH_Matrix44Vec3Transform(&vb8, (const MTH_tt_Matrix44*)(s + 0x144), &vc4);
            fn_80033584(&vb8, &vb8);
            d = MTH_f32_Vec3DotProduct(&vb8, (const MTH_tt_Vector3*)(s + 0x7c));
        }
        char* sh = *(char**)(s + 0x2b4) + a * 0x28;
        if ((long)*(unsigned char*)sh == 2) {
            MTH_Matrix44Vec3Transform(&vac, (const MTH_tt_Matrix44*)fn_8006D108(*(void**)(s + 0x18), 1, 1),
                                      &((DYN_Shape_*)sh)->pos);
        } else {
            MTH_Matrix44Vec3Transform(&vac, (const MTH_tt_Matrix44*)fn_8006D108(*(void**)(s + 0x18), 1, 1),
                                      (const MTH_tt_Vector3*)(sh + 4));
        }
        slide = fn_80016250(vac.x) > 0.1f;
        if (slide == 0) {
            slide = fn_80016250(vac.y) > 0.1f;
        }
        if (slide != 0) {
            slide = d < 0.99f;
        }
    } else {
        slide = 0;
    }
    char* cm = fn_8006D108(*(void**)(s + 0x18), 1, 1);
    if (r->mat != cm) {
        memcpy(r->mat, cm, 0x90);
    }
    fn_80010CE0(&vdc, p5, (const MTH_tt_Vector3*)(s + 0x58));
    if (slide == 0) {
        if (PSVECMag(&vdc) <= 0.001f && (r->flags & 0x80000000) == 0) {
            DYN_M_VecCopy(p5, (const MTH_tt_Vector3*)(s + 0x58));
            r->flags |= 0x40000000;
            if (fl != 0) {
                *fl |= 8;
            }
            if (r->mat != *(char**)(s + 0x48)) {
                memcpy(r->mat, *(char**)(s + 0x48), 0x90);
            }
        } else {
            MTH_Matrix44Vec3Transform(&vd0, (const MTH_tt_Matrix44*)m, &vdc);
            if (r->mat != *(char**)(s + 0x48)) {
                memcpy(r->mat, *(char**)(s + 0x48), 0x90);
            }
            MTH_Vec3Add((MTH_tt_Vector3*)(r->mat + 0x80), &vd0, (const MTH_tt_Vector3*)(*(char**)(s + 0x48) + 0x80));
        }
    } else {
        r->flags |= 4;
        MTH_Vec3Add(&v50, &vdc, (const MTH_tt_Vector3*)(s + 0x58));
        MTH_Matrix44Vec3Transform(&v44, (const MTH_tt_Matrix44*)m, &v50);
        MTH_Vec3Add(&v44, &v44, mt);
        float l20, lac;
        lac = fn_8001B77C(&vac);
        fn_80010CE0(&v20, (const MTH_tt_Vector3*)(*(char**)(s + 0x44) + 0x80),
                    (const MTH_tt_Vector3*)(*(char**)(s + 0x48) + 0x80));
        l20 = fn_8001B77C(&v20);
        float k = 0.0f;
        if (l20 > 1e-06f) {
            fn_80010CE0(&v14, &v44, (const MTH_tt_Vector3*)(*(char**)(s + 0x48) + 0x80));
            float l14 = fn_8001B77C(&v14);
            float dd = MTH_f32_Vec3DotProduct(&v20, &v14);
            float disc = (4.0f * dd) * dd - l20 * (4.0f * (l14 - lac));
            if (disc < 0.0f) {
                disc = 0.0f;
            }
            float sq = 0.0f;
            if (disc > sq) {
                sq = disc * fn_80032FAC(disc);
            }
            k = (2.0f * dd - sq) / (2.0f * l20);
            if (k < 0.0f || k > 1.0f) {
                float sq2 = 0.0f;
                if (disc > sq2) {
                    sq2 = disc * fn_80032FAC(disc);
                }
                k = (2.0f * dd + sq2) / (2.0f * l20);
            }
            if (k < 0.0f || k > 1.0f) {
                k = 0.0f;
            }
        }
        fn_80015FD4((MTH_tt_Vector3*)(r->mat + 0x80), &v20, k);
        MTH_Vec3Add((MTH_tt_Vector3*)(r->mat + 0x80), (MTH_tt_Vector3*)(r->mat + 0x80),
                    (const MTH_tt_Vector3*)(*(char**)(s + 0x48) + 0x80));
        fn_80010CE0(&v38, &v44, (MTH_tt_Vector3*)(r->mat + 0x80));
        vac.z = 0.0f;
        v38.z = 0.0f;
        fn_80033584(&vac, &vac);
        fn_80033584(&v38, &v38);
        if (MTH_f32_Vec3DotProduct(&vac, &v38) < 0.9999f) {
            {
                register MTH_tt_Vector3* _d = &v2c;
                register MTH_tt_Vector3* _a = &vac;
                register MTH_tt_Vector3* _b = &v38;
                register float _t = 0.5f;
                if (_t < 0.0f) {
                    register float _xy, _z;
                    asm {
                        psq_l _xy, 0(_a), 0, 0
                        psq_l _z, 8(_a), 1, 0
                        psq_st _xy, 0(_d), 0, 0
                        psq_st _z, 8(_d), 1, 0
                    }
                } else if (_t > 1.0f) {
                    register float _xy, _z;
                    asm {
                        psq_l _xy, 0(_b), 0, 0
                        psq_l _z, 8(_b), 1, 0
                        psq_st _xy, 0(_d), 0, 0
                        psq_st _z, 8(_d), 1, 0
                    }
                } else {
                    register float _u = 1.0f - _t;
                    register float _q, _p, _v, _w;
                    asm {
                        psq_l _p, 0(_a), 0, 0
                        lfs _q, 8(_a)
                        psq_l _v, 0(_b), 0, 0
                        ps_muls0 _w, _p, _u
                        lfs _p, 8(_b)
                        fmuls _u, _q, _u
                        ps_madds0 _q, _v, _t, _w
                        fmadds _u, _p, _t, _u
                        psq_st _q, 0(_d), 0, 0
                        stfs _u, 8(_d)
                    }
                }
            }
            MTH_Vec3CrossProduct(&v8, &vac, &v2c);
            float l8 = PSVECMag(&v8);
            v8.x /= l8;
            v8.y /= l8;
            v8.z /= l8;
            float w = MTH_f32_Vec3DotProduct(&vac, &v2c);
            q[3] = w;
            q[0] = v8.x * l8;
            q[1] = v8.y * l8;
            q[2] = v8.z * l8;
            memset(tm, 0, 0x90);
            *(float*)(tm + 0x7c) = 1.0f;
            *(float*)(tm + 0x68) = 1.0f;
            *(float*)(tm + 0x54) = 1.0f;
            *(float*)(tm + 0x40) = 1.0f;
            *(float*)(tm + 0x3c) = 1.0f;
            *(float*)(tm + 0x28) = 1.0f;
            *(float*)(tm + 0x14) = 1.0f;
            *(float*)(tm + 0x00) = 1.0f;
            MTH_QuaternionToMatrix44((MTH_tt_Matrix44*)(tm + 0x40), (const MTH_tt_Quaternion*)q);
            MTH_TrMatrixSetRotation((MTH_tt_TrMatrix*)tm, (const MTH_tt_Matrix44*)(tm + 0x40));
            fn_8003A6C4(tm2, tm, fn_8006D108(*(void**)(s + 0x18), 1, 1));
            fn_80036CC0(r->mat + 0x40, tm2 + 0x40);
            MTH_TrMatrixSetRotation((MTH_tt_TrMatrix*)r->mat, (const MTH_tt_Matrix44*)(r->mat + 0x40));
        }
    }
    switch (*(unsigned char*)(*(char**)(s + 0x2b4) + a * 0x28)) {
    case 0:
    case 2:
        fn_80010CE0(&vdc, p5, pt);
        MTH_Matrix44Vec3Transform(&vdc, (const MTH_tt_Matrix44*)m, &vdc);
        fn_80033584(&r->dir, &vdc);
        break;
    case 1: {
        register MTH_tt_Vector3* _s = &r->normal;
        register MTH_tt_Vector3* _d = &r->dir;
        register float _b, _a;
        asm {
            psq_l _a, 0(_s), 0, 0
            psq_l _b, 8(_s), 1, 0
            psq_st _a, 0(_d), 0, 0
            psq_st _b, 8(_d), 1, 0
        }
        break;
    }
    }
    return 1;
}

// ---- 0x800A2000: 1 when all three components are zero (or -0)
long MTH_b_Vec3Null(const MTH_tt_Vector3* v) {
    long r = 0;
    const unsigned long* p = (const unsigned long*)v;
    if ((p[0] & 0x7fffffff) == 0) {
        if ((p[1] & 0x7fffffff) == 0) {
            if ((p[2] & 0x7fffffff) == 0) {
                r = 1;
            }
        }
    }
    return r;
}

// ---- 0x800A2040: self = DYN, cob = COB. Caches the object's matrices and inverts the two TrMatrix copies
struct MTH_tt_TrMatrix;
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" void fn_80036CC0(void* a, const void* b);
extern "C" long fn_80036ED0(void* a);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
extern "C" void fn_800A2040(char* self, char* cob) {
    *(char**)(self + 0x44) = fn_8006D108(*(void**)(self + 0x18), 1, 1);
    *(char**)(self + 0x48) = ((OBJ*)*(char**)(self + 0x18))->pt_GetMatrixOld();
    char* src = fn_8006D108(*(void**)(cob + 0x18), 1, 1);
    if (self + 0x1d4 != src) {
        memcpy(self + 0x1d4, src, 0x90);
    }
    if (fn_80036ED0(self + 0x1d4) == 0) {
        *(unsigned long*)(self + 0x260) = *(unsigned long*)(self + 0x260) & ~1ul;
        fn_80036CC0(self + 0x1d4, self + 0x214);
    }
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)(self + 0xb4), (const MTH_tt_TrMatrix*)*(char**)(self + 0x44));
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)(self + 0x144), (const MTH_tt_TrMatrix*)(self + 0x1d4));
    *(char**)(self + 0xb0) = cob;
}

// NONMATCHING: 99.8% fsel/frsp register choice, logic verified
// ---- 0x800A20FC: per-frame globals of shape i: radius (+0x8C), ellipse scale vectors (+0x98/+0xA4), new and old
// centres in collision space (+0x4C/+0x58), the move vector (+0x70, length +0x88, unit +0x7C), the swept middle
// (+0x64) and bounding radius (+0x90/+0x94), then the Wml sphere (+0x264) or box (+0x274) of the shape.
// Box shapes (type 1): the centre is min + max + pos (no halving), kept as in the original.
extern "C" void fn_8003A818(MTH_tt_Matrix44* out, const void* trm);      // scale part of a TrMatrix
void DYN::ComputeShapeGlobalVars(long i) {
    char* s = (char*)this;
    DYN_Shape_* sh = (DYN_Shape_*)(*(char**)(s + 0x2b4) + i * 0x28);
    MTH_tt_Matrix44 sc;
    MTH_tt_Vector3 v5c, v50, v44, c, v2c, v20, v8;
    float r = 0.0f;
    char* m;
    switch (sh->type) {
    case 0:
        DYN_M_VecCopy(&c, &sh->pos);
        r = sh->size.x;
        break;
    case 2: {
        DYN_M_VecCopy(&c, &sh->pos);
        float mx = (float)__fsel(sh->size.x - sh->size.y, sh->size.x, sh->size.y);
        r = (float)__fsel(mx - sh->size.z, mx, sh->size.z);
        fn_80017540((MTH_tt_Vector3*)(s + 0xa4), sh->size.x, sh->size.y, sh->size.z);
        fn_80015FD4((MTH_tt_Vector3*)(s + 0xa4), (MTH_tt_Vector3*)(s + 0xa4), 1.0f / r);
        fn_80017540((MTH_tt_Vector3*)(s + 0x98), 1.0f / sh->size.x, 1.0f / sh->size.y, 1.0f / sh->size.z);
        fn_80015FD4((MTH_tt_Vector3*)(s + 0x98), (MTH_tt_Vector3*)(s + 0x98), r);
        break;
    }
    case 1:
        MTH_Vec3Add(&c, &sh->size, &sh->max);
        MTH_Vec3Add(&c, &c, &sh->pos);
        fn_80010CE0(&v44, &sh->max, &sh->size);
        fn_80015FD4(&v44, &v44, 0.5f);
        r = PSVECMag(&v44);
        break;
    }
    *(float*)(s + 0x8c) = r;
    if ((*(unsigned long*)(*(char**)(s + 0x44) + 0x8c) & 1) != 0) {
        fn_8003A818(&sc, *(char**)(s + 0x44));
        float mx = (float)__fsel(sc.m[0][0] - sc.m[1][1], sc.m[0][0], sc.m[1][1]);
        *(float*)(s + 0x8c) = *(float*)(s + 0x8c) * (float)__fsel(mx - sc.m[2][2], mx, sc.m[2][2]);
    }
    {
        register MTH_tt_Vector3* _s = &c;
        register MTH_tt_Vector3* _d = &v20;
        register float _b, _a;
        asm {
            psq_l _a, 0(_s), 0, 0
            psq_l _b, 8(_s), 1, 0
            psq_st _a, 0(_d), 0, 0
            psq_st _b, 8(_d), 1, 0
        }
    }
    if ((sh->flags & 1) == 0) {
        m = *(char**)(s + 0x44);
        MTH_Matrix44Vec3Transform(&v5c, (const MTH_tt_Matrix44*)m, &v20);
        MTH_Vec3Add(&v5c, &v5c, (const MTH_tt_Vector3*)(m + 0x80));
    } else {
        m = *(char**)(s + 0x44);
        MTH_Matrix44Vec3Transform(&v5c, (const MTH_tt_Matrix44*)(m + 0x40), &v20);
        MTH_Vec3Add(&v5c, &v5c, (const MTH_tt_Vector3*)(m + 0x80));
    }
    MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)(s + 0x4c), (const MTH_tt_Matrix44*)(s + 0x144), &v5c);
    MTH_Vec3Add((MTH_tt_Vector3*)(s + 0x4c), (MTH_tt_Vector3*)(s + 0x4c), (const MTH_tt_Vector3*)(s + 0x1c4));
    if ((sh->flags & 1) == 0) {
        m = *(char**)(s + 0x48);
        MTH_Matrix44Vec3Transform(&v5c, (const MTH_tt_Matrix44*)m, &c);
        MTH_Vec3Add(&v5c, &v5c, (const MTH_tt_Vector3*)(m + 0x80));
    } else {
        m = *(char**)(s + 0x48);
        MTH_Matrix44Vec3Transform(&v5c, (const MTH_tt_Matrix44*)(m + 0x40), &c);
        MTH_Vec3Add(&v5c, &v5c, (const MTH_tt_Vector3*)(m + 0x80));
    }
    if (sh->type == 2) {
        MTH_Matrix44Vec3Transform(&v50, (const MTH_tt_Matrix44*)(s + 0x144), &v5c);
        MTH_Vec3Add(&v50, &v50, (const MTH_tt_Vector3*)(s + 0x1c4));
        if ((sh->flags & 1) == 0) {
            MTH_Matrix44Vec3Transform(&v20, (const MTH_tt_Matrix44*)(s + 0xb4), &v5c);
            MTH_Vec3Add(&v20, &v20, (const MTH_tt_Vector3*)(s + 0x134));
            v20.x *= r / sh->size.x;
            v20.y *= r / sh->size.y;
            v20.z *= r / sh->size.z;
            m = *(char**)(s + 0x44);
            MTH_Matrix44Vec3Transform(&v5c, (const MTH_tt_Matrix44*)m, &v20);
            MTH_Vec3Add(&v5c, &v5c, (const MTH_tt_Vector3*)(m + 0x80));
        } else {
            MTH_Matrix44Vec3Transform(&v20, (const MTH_tt_Matrix44*)(s + 0xf4), &v5c);
            MTH_Vec3Add(&v20, &v20, (const MTH_tt_Vector3*)(s + 0x134));
            v20.x *= r / sh->size.x;
            v20.y *= r / sh->size.y;
            v20.z *= r / sh->size.z;
            m = *(char**)(s + 0x44);
            MTH_Matrix44Vec3Transform(&v5c, (const MTH_tt_Matrix44*)(m + 0x40), &v20);
            MTH_Vec3Add(&v5c, &v5c, (const MTH_tt_Vector3*)(m + 0x80));
        }
        MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)(s + 0x58), (const MTH_tt_Matrix44*)(s + 0x144), &v5c);
        MTH_Vec3Add((MTH_tt_Vector3*)(s + 0x58), (MTH_tt_Vector3*)(s + 0x58), (const MTH_tt_Vector3*)(s + 0x1c4));
    } else {
        MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)(s + 0x58), (const MTH_tt_Matrix44*)(s + 0x144), &v5c);
        MTH_Vec3Add((MTH_tt_Vector3*)(s + 0x58), (MTH_tt_Vector3*)(s + 0x58), (const MTH_tt_Vector3*)(s + 0x1c4));
        DYN_M_VecCopy(&v50, (const MTH_tt_Vector3*)(s + 0x58));
    }
    fn_80010CE0((MTH_tt_Vector3*)(s + 0x70), (const MTH_tt_Vector3*)(s + 0x4c), &v50);
    *(float*)(s + 0x88) = PSVECMag((const MTH_tt_Vector3*)(s + 0x70));
    if (MTH_b_Vec3Null((const MTH_tt_Vector3*)(s + 0x70)) == 0) {
        fn_80033584((MTH_tt_Vector3*)(s + 0x7c), (const MTH_tt_Vector3*)(s + 0x70));
    } else {
        fn_8001594C(s + 0x7c);
    }
    {
        register MTH_tt_Vector3* _s = (MTH_tt_Vector3*)(s + 0x58);
        register MTH_tt_Vector3* _d = (MTH_tt_Vector3*)(s + 0x64);
        register float _a, _b;
        asm {
            psq_l _a, 0(_s), 0, 0
            psq_l _b, 8(_s), 1, 0
            psq_st _a, 0(_d), 0, 0
            psq_st _b, 8(_d), 1, 0
        }
    }
    fn_80010CE0((MTH_tt_Vector3*)(s + 0x64), (const MTH_tt_Vector3*)(s + 0x4c), (const MTH_tt_Vector3*)(s + 0x58));
    fn_80015FD4((MTH_tt_Vector3*)(s + 0x64), (MTH_tt_Vector3*)(s + 0x64), 0.5f);
    MTH_Vec3Add((MTH_tt_Vector3*)(s + 0x64), (MTH_tt_Vector3*)(s + 0x64), (const MTH_tt_Vector3*)(s + 0x58));
    fn_80010CE0(&v8, (const MTH_tt_Vector3*)(s + 0x64), (const MTH_tt_Vector3*)(s + 0x58));
    *(float*)(s + 0x94) = PSVECMag(&v8);
    *(float*)(s + 0x90) = *(float*)(s + 0x8c);
    if ((*(unsigned long*)(s + 0x260) & 1) != 0) {
        fn_8003A818(&sc, s + 0x1d4);
        float mx = (float)__fsel(sc.m[0][0] - sc.m[1][1], sc.m[0][0], sc.m[1][1]);
        *(float*)(s + 0x90) = *(float*)(s + 0x90) * (1.0f / (float)__fsel(mx - sc.m[2][2], mx, sc.m[2][2]));
    }
    *(float*)(s + 0x94) = *(float*)(s + 0x94) + *(float*)(s + 0x90);
    switch (sh->type) {
    case 0:
        *(Wml::Vector3<float>*)fn_80010BF0(s + 0x264) = (MTH_tt_Vector3*)(s + 0x58);
        *fn_80010BF8(s + 0x264) = *(float*)(s + 0x90);
        break;
    case 2:
        *(Wml::Vector3<float>*)fn_80010BF0(s + 0x264) = (MTH_tt_Vector3*)(s + 0x58);
        *fn_80010BF8(s + 0x264) = *(float*)(s + 0x90);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)(s + 0x58), &v50);
        break;
    case 1: {
        m = *(char**)(s + 0x44);
        *(Wml::Vector3<float>*)fn_80007600(s + 0x274) = (MTH_tt_Vector3*)(s + 0x58);
        MTH_Matrix44Vec3Transform(&v2c, (const MTH_tt_Matrix44*)(s + 0x144), (const MTH_tt_Vector3*)(m + 0x40));
        ((Wml::Box3<float>*)(s + 0x274))->Axis(0) = &v2c;
        MTH_Matrix44Vec3Transform(&v2c, (const MTH_tt_Matrix44*)(s + 0x144), (const MTH_tt_Vector3*)(m + 0x50));
        ((Wml::Box3<float>*)(s + 0x274))->Axis(1) = &v2c;
        MTH_Matrix44Vec3Transform(&v2c, (const MTH_tt_Matrix44*)(s + 0x144), (const MTH_tt_Vector3*)(m + 0x60));
        ((Wml::Box3<float>*)(s + 0x274))->Axis(2) = Wml::Vector<3, float>((const float*)&v2c);
        fn_80010CE0(&v20, &sh->max, &sh->size);
        ((Wml::Box3<float>*)(s + 0x274))->Extent(0) = 0.5f * (sh->max.x - sh->size.x);
        ((Wml::Box3<float>*)(s + 0x274))->Extent(1) = 0.5f * (sh->max.y - sh->size.y);
        ((Wml::Box3<float>*)(s + 0x274))->Extent(2) = 0.5f * (sh->max.z - sh->size.z);
        break;
    }
    }
}

// ---- 0x800A27C0: lo = centre - r, hi = centre + r (centre at +0x64, r at +0x94)
void DYN::ComputeRejection(MTH_tt_Vector3* lo, MTH_tt_Vector3* hi) {
    const float* c = (const float*)((const char*)this + 0x64);
    float r = *(const float*)((const char*)this + 0x94);
    hi->x = c[0] + r;
    hi->y = c[1] + r;
    hi->z = c[2] + r;
    lo->x = c[0] - r;
    lo->y = c[1] - r;
    lo->z = c[2] - r;
}

// ---- 0x800A2810: out = (M1d4 * out + vec254) -> M0b4 -> * scale -> M(*+0x44) + vec80 -> M144 + vec1c4
void DYN::ScaleVertexInTheEllipseWorld(MTH_tt_Vector3* out, MTH_tt_Vector3* scale) {
    MTH_tt_Vector3 t1, t2;
    const char* self = (const char*)this;
    MTH_Matrix44Vec3Transform(&t1, (const MTH_tt_Matrix44*)(self + 0x1d4), out);
    MTH_Vec3Add(&t1, &t1, (const MTH_tt_Vector3*)(self + 0x254));
    MTH_Matrix44Vec3Transform(&t2, (const MTH_tt_Matrix44*)(self + 0xb4), &t1);
    MTH_Vec3Add(&t2, &t2, (const MTH_tt_Vector3*)(self + 0x134));
    MTH_Vec3MulEqual(&t2, scale);
    const char* m = *(const char* const*)(self + 0x44);
    MTH_Matrix44Vec3Transform(&t1, (const MTH_tt_Matrix44*)m, &t2);
    MTH_Vec3Add(&t1, &t1, (const MTH_tt_Vector3*)(m + 0x80));
    MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)(self + 0x144), &t1);
    MTH_Vec3Add(out, out, (const MTH_tt_Vector3*)(self + 0x1c4));
}

// ---- 0x800A28D0: a *= b, componentwise
void MTH_Vec3MulEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    register MTH_tt_Vector3* _a = a;
    register const MTH_tt_Vector3* _b = b;
    asm {
        psq_l f2, 0(_a), 0, 0
        psq_l f3, 0(_b), 0, 0
        lfs f1, 8(_a)
        lfs f0, 8(_b)
        ps_mul f2, f2, f3
        fmuls f0, f1, f0
        psq_st f2, 0(_a), 0, 0
        stfs f0, 8(_a)
    }
}

// ---- 0x800A28F4: as ScaleVertexInTheEllipseWorld without the translation steps
void DYN::ScaleVectorInTheEllipseWorld(MTH_tt_Vector3* out, MTH_tt_Vector3* scale) {
    MTH_tt_Vector3 t1, t2;
    const char* self = (const char*)this;
    MTH_Matrix44Vec3Transform(&t1, (const MTH_tt_Matrix44*)(self + 0x1d4), out);
    MTH_Matrix44Vec3Transform(&t2, (const MTH_tt_Matrix44*)(self + 0xb4), &t1);
    MTH_Vec3MulEqual(&t2, scale);
    const char* m = *(const char* const*)(self + 0x44);
    MTH_Matrix44Vec3Transform(&t1, (const MTH_tt_Matrix44*)m, &t2);
    MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)(self + 0x144), &t1);
}

// NONMATCHING: 99.8% compiled without optimization in the original (see fn_800A3834); one argument-register order
// differs (tri.Set: &q1 is set up before &q0 around the geo load).
// Logic verified block by block.
// ---- 0x800A2970: swept ellipsoid (shape type 2) against triangle p0 p1 p2: the triangle is already in the ellipse's
// unit-sphere space, the Wml sphere at +0x264 sweeps along +0x7C * +0x88. Quantity 666 = touching at the start,
// 667 = penetrating (pushed out along n by the sphere radius * 1.01). Contact points are scaled back to the world
// with ScaleVertexInTheEllipseWorld (+0xA4). Returns 0 on no contact or an invalid push.
extern "C" void fn_800A76DC(DYN* self, DYN_Report_* r);             // add the report to the DYN list
extern "C" long fn_800A30AC(float f);
#pragma push
#pragma optimization_level 0
long DYN::b_EllipseTriangle(long a, MTH_tt_Vector3* p0, MTH_tt_Vector3* p1, MTH_tt_Vector3* p2, MTH_tt_Vector3* n,
                            unsigned long shape, unsigned long list, unsigned long* out) {
    DYN_Report_ rep;
    Wml::Vector3<float> pts[6];
    Wml::Triangle3<float> tri;
    MTH_tt_Vector3 nn, ve8, q0, q1, q2, e0, e1;
    Wml::Vector3<float> vel;
    MTH_tt_Vector3 c, v88, v7c, v70;
    char* geo;
    float tfirst;
    int quantity;
    long i;
    unsigned long fl;
    float k, f48, f44, f40, f3c, f38, f34, f30;
    fn_800111D0(&vel);
    fn_800111D0(&pts[0]);
    fn_800111D0(&pts[1]);
    fn_800111D0(&pts[2]);
    fn_800111D0(&pts[3]);
    fn_800111D0(&pts[4]);
    fn_800111D0(&pts[5]);
    geo = *(char**)(*(char**)((char*)this + 0xb0) + 0x24);
    DYN_M_VecCopy(&q0, p0);
    DYN_M_VecCopy(&q1, p1);
    DYN_M_VecCopy(&q2, p2);
    tri.Set(&q0, &q1, &q2);
    fl = 0;
    vel = (MTH_tt_Vector3*)((char*)this + 0x7c);
    vel *= *(float*)((char*)this + 0x88);
    if (Wml::FindIntersection(tri, Wml::Vector3<float>(0.0f, 0.0f, 0.0f), *(Wml::Sphere3<float>*)((char*)this + 0x264),
                              vel, tfirst, 3.402822e38f, quantity, pts) &&
        tfirst <= 1.0f) {
        if (quantity == 666) {
            fl |= 1;
            pts[0].SetV3(&c);
            ScaleVertexInTheEllipseWorld(&c, (MTH_tt_Vector3*)((char*)this + 0xa4));
            fn_80010CE0(&e0, &q0, &q1);
            fn_80010CE0(&e1, &q0, &q2);
            MTH_Vec3CrossProduct(&nn, &e0, &e1);
            fn_80033584(&nn, &nn);
            ScaleVectorInTheEllipseWorld(&nn, (MTH_tt_Vector3*)((char*)this + 0xa4));
            k = 1.01f * (*fn_80010BF8((char*)this + 0x264) * MTH_f32_Vec3DotProduct(&nn, n));
            DYN_M_VecCopy(&nn, n);
            fn_80033584(&nn, &nn);
            fn_80015FD4(&nn, &nn, k);
            MTH_Vec3Add(&v88, &nn, &c);
            fn_80010CE0(&v88, &v88, (const MTH_tt_Vector3*)((char*)this + 0x58));
            k = MTH_f32_Vec3DotProduct(&v88, n);
            DYN_M_VecCopy(&nn, n);
            fn_80033584(&nn, &nn);
            fn_80015FD4(&nn, &nn, k);
            MTH_Vec3Add(&v88, &nn, (const MTH_tt_Vector3*)((char*)this + 0x58));
            if (fn_800A16CC(this, &rep, a, *(COB**)((char*)this + 0xb0), &c, &v88, n, shape, tfirst, list, &fl)) {
                if (out != 0) {
                    *out |= fl;
                }
                rep.flags |= 0x80000000;
                fn_800A76DC(this, &rep);
            }
        } else if (quantity == 667) {
            fl |= 2;
            pts[0].SetV3(&c);
            DYN_M_VecCopy(&v7c, &c);
            if (-1.0f == tfirst) {
                fl |= 1;
                DYN_M_VecCopySF(&ve8, (const MTH_tt_Vector3*)fn_80010BF0((char*)this + 0x264));
                fn_80010CE0(&v7c, &v7c, &ve8);
            } else {
                DYN_M_VecCopy(&ve8, (const MTH_tt_Vector3*)((char*)this + 0x4c));
                fn_80010CE0(&v7c, &v7c, &ve8);
            }
            DYN_M_VecCopy(&v70, n);
            f34 = 1.01f * *fn_80010BF8((char*)this + 0x264);
            fn_80015FD4(&v70, &v70, f34);
            f48 = fn_8001B77C(&v7c);
            DYN_M_VecCopy(&nn, &v70);
            f30 = PSVECMag(&nn);
            f44 = f30;
            f44 = f44 * f44;
            fn_80033584(&v70, &nn);
            f40 = MTH_f32_Vec3DotProduct(&v7c, &v70);
            f3c = f40 * f40;
            f38 = f40 + f32_Sqrt(f3c + f44 - f48);
            DYN_M_VecCopy(&nn, &v70);
            fn_80015FD4(&nn, &nn, f38);
            MTH_Vec3Add(&v88, &ve8, &nn);
            if (f38 < 0.0f || fn_800A30AC(f38) == 0) {
                return 0;
            }
            ScaleVertexInTheEllipseWorld(&c, (MTH_tt_Vector3*)((char*)this + 0xa4));
            ScaleVertexInTheEllipseWorld(&v88, (MTH_tt_Vector3*)((char*)this + 0xa4));
            if (fn_800A16CC(this, &rep, a, *(COB**)((char*)this + 0xb0), &c, &v88, n, shape, tfirst, list, &fl)) {
                if (out != 0) {
                    *out |= fl;
                }
                rep.flags |= 0x20000000;
                fn_800A76DC(this, &rep);
            }
        } else {
            fn_80015FD4(&nn, (const MTH_tt_Vector3*)((char*)this + 0x7c),
                        0.001f * (*(float*)((char*)this + 0x84) - 1.0f) + tfirst * *(float*)((char*)this + 0x88));
            MTH_Vec3Add(&v88, &nn, (const MTH_tt_Vector3*)((char*)this + 0x58));
            for (i = 0; i < quantity; i++) {
                pts[i].SetV3(&c);
                ScaleVertexInTheEllipseWorld(&c, (MTH_tt_Vector3*)((char*)this + 0xa4));
                if (fn_800A16CC(this, &rep, a, *(COB**)((char*)this + 0xb0), &c, &v88, n, shape, tfirst, list, &fl)) {
                    fn_800A76DC(this, &rep);
                    if (out != 0) {
                        *out |= fl;
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}
#pragma pop

// ---- 0x800A30AC: f32_IsValidFloat: 0 for NaN (exponent all ones, or the default quiet NaN 0xFFC00000), +inf and -inf
inline unsigned long DYN_u32(float f) { return *(unsigned long*)&f; }
extern "C" long fn_800A30AC(float f) {
    return !((((DYN_u32(f) & 0x7f800000) == 0x7f800000 || DYN_u32(f) == 0xffc00000) || DYN_u32(f) == 0x7f800000) ||
             DYN_u32(f) == 0xff800000);
}


// ---- 0x800A313C: swept sphere (shape type 0) against triangle p0 p1 p2 (Wml::FindIntersection with the DYN
// sphere at +0x264 moving along +0x7C * +0x88). Quantity 666 = touching at the start (vertex), 667 = already
// penetrating (pushed out along n); otherwise one report per contact point. Returns 0 only for an invalid push.
extern "C" long fn_800A313C(DYN* self, long a, MTH_tt_Vector3* p0, MTH_tt_Vector3* p1, MTH_tt_Vector3* p2,
                            MTH_tt_Vector3* n, unsigned long shape, unsigned long list, unsigned long* out) {
    char* s = (char*)self;
    DYN_Report_ rep;
    Wml::Vector3<float> pts[6];
    Wml::Triangle3<float> tri;
    MTH_tt_Vector3 v64;
    Wml::Vector3<float> vel;
    MTH_tt_Vector3 c, v40, v34, v28;
    float tfirst;
    int quantity;
    unsigned long fl;
    fn_800111D0(&vel);
    fn_800111D0(&pts[0]);
    fn_800111D0(&pts[1]);
    fn_800111D0(&pts[2]);
    fn_800111D0(&pts[3]);
    fn_800111D0(&pts[4]);
    fn_800111D0(&pts[5]);
    tri.Set(p0, p1, p2);
    fl = 0;
    vel = (MTH_tt_Vector3*)(s + 0x7c);
    vel *= *(float*)(s + 0x88);
    if (Wml::FindIntersection(tri, Wml::Vector3<float>(0.0f, 0.0f, 0.0f), *(Wml::Sphere3<float>*)(s + 0x264), vel,
                              tfirst, 3.402822e38f, quantity, pts) &&
        tfirst <= 1.0f) {
        if (quantity == 666) {
            fl |= 1;
            pts[0].SetV3(&c);
            DYN_M_VecCopy(&v64, n);
            float rr = 0.001f + *fn_80010BF8(s + 0x264);
            fn_80033584(&v64, &v64);
            fn_80015FD4(&v64, &v64, rr);
            MTH_Vec3Add(&v40, &c, &v64);
            if (fn_800A16CC(self, &rep, a, *(COB**)(s + 0xb0), &c, &v40, n, shape, tfirst, list, &fl)) {
                if (out != 0) {
                    *out |= fl;
                }
                rep.flags |= 0x80000000;
                fn_800A76DC(self, &rep);
            }
        } else if (quantity == 667) {
            fl |= 2;
            pts[0].SetV3(&c);
            {
                register MTH_tt_Vector3* _s = &c;
                register MTH_tt_Vector3* _d = &v34;
                register float _b, _a;
                asm {
                    psq_l _a, 0(_s), 0, 0
                    psq_l _b, 8(_s), 1, 0
                    psq_st _a, 0(_d), 0, 0
                    psq_st _b, 8(_d), 1, 0
                }
            }
            if (-1.0f == tfirst) {
                fl |= 1;
                fn_80010CE0(&v34, &v34, (const MTH_tt_Vector3*)fn_80010BF0(s + 0x264));
                DYN_M_VecCopy(&v28, n);
            } else {
                fn_80010CE0(&v34, &v34, (const MTH_tt_Vector3*)(s + 0x4c));
                DYN_M_VecCopy(&v28, n);
            }
            float l34 = fn_8001B77C(&v34);
            float r2 = *(float*)(s + 0x90) * *(float*)(s + 0x90);
            float d = MTH_f32_Vec3DotProduct(&v34, &v28);
            float dd = d * d;
            float t = d + f32_Sqrt(dd + r2 - l34);
            {
                register MTH_tt_Vector3* _s = &v28;
                register MTH_tt_Vector3* _d = &v64;
                register float _b, _a;
                asm {
                    psq_l _a, 0(_s), 0, 0
                    psq_l _b, 8(_s), 1, 0
                    psq_st _a, 0(_d), 0, 0
                    psq_st _b, 8(_d), 1, 0
                }
            }
            fn_80015FD4(&v64, &v64, 0.001f + t);
            if (t < 0.0f || fn_800A30AC(t) == 0) {
                return 0;
            }
            if (-1.0f == tfirst) {
                MTH_Vec3Add(&v40, (const MTH_tt_Vector3*)fn_80010BF0(s + 0x264), &v64);
            } else {
                MTH_Vec3Add(&v40, (const MTH_tt_Vector3*)(s + 0x4c), &v64);
            }
            if (fn_800A16CC(self, &rep, a, *(COB**)(s + 0xb0), &c, &v40, n, shape, tfirst, list, &fl)) {
                if (out != 0) {
                    *out |= fl;
                }
                rep.flags |= 0x20000000;
                fn_800A76DC(self, &rep);
            }
        } else {
            fn_80015FD4(&v64, (const MTH_tt_Vector3*)(s + 0x7c), tfirst * *(float*)(s + 0x88) - 0.001f);
            MTH_Vec3Add(&v40, &v64, (const MTH_tt_Vector3*)(s + 0x58));
            for (int i = 0; i < quantity; i++) {
                pts[i].SetV3(&c);
                if (fn_800A16CC(self, &rep, a, *(COB**)(s + 0xb0), &c, &v40, n, shape, tfirst, list, &fl)) {
                    fn_800A76DC(self, &rep);
                    if (out != 0) {
                        *out |= fl;
                    }
                }
            }
        }
    }
    return 1;
}

// ---- 0x800A360C: swept box (shape type 1, Wml box at +0x274) against triangle p0 p1 p2; one report per contact
// point (one point at the end of the move when FindIntersection returns none). Returns 0 when there is no contact.
extern "C" long fn_800A360C(DYN* self, long a, MTH_tt_Vector3* p0, MTH_tt_Vector3* p1, MTH_tt_Vector3* p2,
                            MTH_tt_Vector3* n, unsigned long shape, unsigned long list) {
    char* s = (char*)self;
    DYN_Report_ rep;
    Wml::Vector3<float> pts[6];
    Wml::Triangle3<float> tri;
    MTH_tt_Vector3 v48;
    Wml::Vector3<float> vel;
    MTH_tt_Vector3 c, v24;
    float tfirst;
    int quantity;
    fn_800111D0(&vel);
    fn_800111D0(&pts[0]);
    fn_800111D0(&pts[1]);
    fn_800111D0(&pts[2]);
    fn_800111D0(&pts[3]);
    fn_800111D0(&pts[4]);
    fn_800111D0(&pts[5]);
    tri.Set(p0, p1, p2);
    vel = (MTH_tt_Vector3*)(s + 0x7c);
    vel *= *(float*)(s + 0x88);
    if (Wml::FindIntersection(tri, Wml::Vector3<float>(0.0f, 0.0f, 0.0f), *(Wml::Box3<float>*)(s + 0x274), vel,
                              tfirst, 3.402822e38f, quantity, pts) &&
        tfirst <= 1.0f) {
        if (tfirst > 0.0f && tfirst < 0.001f) {
            tfirst = 0.0f;
        }
        tfirst *= *(float*)(s + 0x88);
        tfirst -= 0.001f;
        fn_80015FD4(&v48, (const MTH_tt_Vector3*)(s + 0x7c), tfirst);
        MTH_Vec3Add(&v24, &v48, (const MTH_tt_Vector3*)(s + 0x58));
        if (quantity == 0) {
            quantity = 1;
            fn_80015FD4(&v48, (const MTH_tt_Vector3*)(s + 0x7c), tfirst + *(float*)(s + 0x8c));
            MTH_Vec3Add(&v48, &v48, (const MTH_tt_Vector3*)(s + 0x58));
            pts[0] = &v48;
        }
        for (int i = 0; i < quantity; i++) {
            pts[i].SetV3(&c);
            if (fn_800A16CC(self, &rep, a, *(COB**)(s + 0xb0), &c, &v24, n, shape, tfirst, list, 0)) {
                fn_800A76DC(self, &rep);
            }
        }
        return 1;
    }
    return 0;
}

// Compiled without optimization in the original (`optimization_level 0`: locals and arguments live on the stack,
// only `register` variables get registers; self is a register parameter -> r17). Two CodeWarrior quirks at this
// level, verified by experiment:
// - Nested-block register variables (the copy macro) give the function a frame pointer in r31, unless another
//   function body is compiled while this one is (here: the first instantiation of the empty inline constructor of
//   DYN_O0Tag_; the object emits no code). b_EllipseTriangle gets the same from its Wml objects.
// - Register variables beyond the available saved registers switch on register colouring: with two float
//   temporaries per copy (14 here) the copies share f0 with the compiler's own floats, as in the original.
// PC port: drop the tag and use plain struct copies.
template<int N> struct DYN_O0Tag_ { DYN_O0Tag_() {} };
#define DYN_M_VecCopyO0(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s);         \
    register float _a, _b; asm { psq_l _a, 0(_s), 0, 0; psq_st _a, 0(_d), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _b, 8(_d), 1, 0 } }
// ---- 0x800A3834: tests one octree triangle (vertex indices t0 t1 t2, face normal) against DYN shape a: drops
// near-zero normal components, mirrors by the object's scale flags (bits 28-30, odd count swaps the winding),
// rejects back faces / too steep faces (+0x2C4 = cos of the max slope; out bit 0x10 forces), degenerate and
// out-of-box triangles, then runs the sphere / box / ellipse test.
extern void* lbl_8054E178;                  // K3D render root: bitset of collided triangles at +0x898
long MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);
#define DYN_M_Max(a, b) ((float)__fsel((a) - (b), (a), (b)))
#define DYN_M_Min(a, b) ((float)__fsel((b) - (a), (a), (b)))
#pragma push
#pragma optimization_level 0
extern "C" void fn_800A3834(register DYN* self, long a, unsigned short mat, unsigned short shape, unsigned short t0,
                            unsigned short t1, unsigned short t2, const MTH_tt_Vector3* normal, MTH_tt_Vector3* lo,
                            MTH_tt_Vector3* hi, unsigned long* out, unsigned long flags) {
    DYN_O0Tag_<0> tag;                      // see above: emits no code
    MTH_tt_Vector3 p0, p1, p2, n, up, tmp, e1, e2, e3;
    char* geo;
    float mn, mx, d;
    long flips;
    float z1, z2, z3;
    long b1, b2, b3;
    if (normal == 0) {
        return;
    }
    DYN_M_VecCopyO0(&n, normal);
    if (fn_80016250(n.x) < 0.00001f) {
        z1 = 0.0f;
    } else {
        z1 = n.x;
    }
    n.x = z1;
    if (fn_80016250(n.y) < 0.00001f) {
        z2 = 0.0f;
    } else {
        z2 = n.y;
    }
    n.y = z2;
    if (fn_80016250(n.z) < 0.00001f) {
        z3 = 0.0f;
    } else {
        z3 = n.z;
    }
    n.z = z3;
    if (MTH_b_Vec3Null(&n)) {
        return;
    }
    if (flags & 0x10000000) {
        n.x = -n.x;
    }
    if (flags & 0x20000000) {
        n.y = -n.y;
    }
    if (flags & 0x40000000) {
        n.z = -n.z;
    }
    if (MTH_f32_Vec3DotProduct(&n, (const MTH_tt_Vector3*)((char*)self + 0x7c)) > 1e-07f) {
        MTH_Matrix44Vec3Transform(&up, (const MTH_tt_Matrix44*)((char*)self + 0x144), &lbl_80424200);
        d = MTH_f32_Vec3DotProduct(&up, &n);
        if (d < 0.0f || d * d < 1.0f - *(float*)((char*)self + 0x2c4) * *(float*)((char*)self + 0x2c4)) {
            if (out == 0 || (*out & 0x10) == 0) {
                return;
            }
        }
        if (out != 0) {
            *out |= 4;
        }
    }
    if (t0 == t1 || t0 == t2 || t1 == t2) {
        return;
    }
    geo = *(char**)(*(char**)((char*)self + 0xb0) + 0x24);
    DYN_M_VecCopyO0(&p0, (MTH_tt_Vector3*)(*(char**)(geo + 0x28) + t0 * 12));
    DYN_M_VecCopyO0(&p1, (MTH_tt_Vector3*)(*(char**)(geo + 0x28) + t1 * 12));
    DYN_M_VecCopyO0(&p2, (MTH_tt_Vector3*)(*(char**)(geo + 0x28) + t2 * 12));
    flips = 0;
    if (flags & 0x10000000) {
        p0.x = -p0.x;
        p1.x = -p1.x;
        p2.x = -p2.x;
        flips++;
    }
    if (flags & 0x20000000) {
        p0.y = -p0.y;
        p1.y = -p1.y;
        p2.y = -p2.y;
        flips++;
    }
    if (flags & 0x40000000) {
        p0.z = -p0.z;
        p1.z = -p1.z;
        p2.z = -p2.z;
        flips++;
    }
    if (flips & 1) {
        DYN_M_VecCopyO0(&tmp, &p0);
        DYN_M_VecCopyO0(&p0, &p1);
        DYN_M_VecCopyO0(&p1, &tmp);
    }
    if (*(unsigned char*)(*(char**)((char*)self + 0x2b4) + a * 0x28) == 2) {
        self->ScaleVertexInTheEllipseWorld(&p0, (MTH_tt_Vector3*)((char*)self + 0x98));
        self->ScaleVertexInTheEllipseWorld(&p1, (MTH_tt_Vector3*)((char*)self + 0x98));
        self->ScaleVertexInTheEllipseWorld(&p2, (MTH_tt_Vector3*)((char*)self + 0x98));
    }
    mx = DYN_M_Max(DYN_M_Max(p0.x, p1.x), p2.x);
    if (mx < lo->x) return;
    mn = DYN_M_Min(DYN_M_Min(p0.x, p1.x), p2.x);
    if (hi->x < mn) return;
    mx = DYN_M_Max(DYN_M_Max(p0.y, p1.y), p2.y);
    if (mx < lo->y) return;
    mn = DYN_M_Min(DYN_M_Min(p0.y, p1.y), p2.y);
    if (hi->y < mn) return;
    mx = DYN_M_Max(DYN_M_Max(p0.z, p1.z), p2.z);
    if (mx < lo->z) return;
    mn = DYN_M_Min(DYN_M_Min(p0.z, p1.z), p2.z);
    if (hi->z < mn) return;
    fn_80010CE0(&e1, &p0, &p1);
    b1 = MTH_b_Vec3NullEpsilon(&e1, 1e-07f);
    if (b1) return;
    fn_80010CE0(&e2, &p0, &p2);
    b2 = MTH_b_Vec3NullEpsilon(&e2, 1e-07f);
    if (b2) return;
    fn_80010CE0(&e3, &p1, &p2);
    b3 = MTH_b_Vec3NullEpsilon(&e3, 1e-07f);
    if (b3) return;
    switch (*(unsigned char*)(*(char**)((char*)self + 0x2b4) + a * 0x28)) {
    case 0:
        fn_800A313C(self, a, &p0, &p1, &p2, &n, shape, mat, out);
        break;
    case 2:
        self->b_EllipseTriangle(a, &p0, &p1, &p2, &n, shape, mat, out);
        break;
    case 1:
        fn_800A360C(self, a, &p0, &p1, &p2, &n, shape, mat);
        break;
    }
}
#pragma pop

// NONMATCHING: 99.7% register choice in the triangle bit test, logic verified
// ---- 0x800A400C: walks the octree node's material lists, skips crossable materials (4-entry MRU cache of
// material ids), and collides each untested triangle once (bit set in the K3D bitset).
struct DYN_OctList_ { unsigned short mat; unsigned short n; unsigned short* shapes; };      // 8 bytes
struct DYN_OctNode_ { unsigned char q[6]; unsigned short flags; DYN_OctList_* lists; };     // 12 bytes
struct DYN_TriRec_ { unsigned long n; char pad4[4]; unsigned short* tris; char* normals; char pad10[8]; };   // 0x18
struct DYN_Geo_ { char pad[0x60]; DYN_TriRec_* recs; char pad64[0x80 - 0x64]; unsigned long f80; };
struct COB_tt_GameMaterial_ { char pad[0x10]; unsigned long flags; };
void DYN::ZDMCollideOctreeNode(long a, COB* cob, K3D_geometric_Octree* oct, unsigned short idx, unsigned long* out) {
    char* self = (char*)this;
    char* c = (char*)cob;
    unsigned long j;
    DYN_Geo_* geo;
    DYN_OctList_* it;
    DYN_OctList_* end;
    unsigned long base;
    DYN_TriRec_* rec;
    unsigned short shape;
    COB_tt_GameMaterial_* gm = 0;
    long matid;
    if ((*(unsigned long*)(c + 0x40) & *(unsigned long*)(self + 0x2c8)) != 0) {
        return;
    }
    MTH_tt_Vector3 lo, hi;
    char* mb[4];
    long ma[4];
    ma[0] = -1;
    ma[1] = -1;
    ma[2] = -1;
    ma[3] = -1;
    this->ComputeRejection(&lo, &hi);
    DYN_OctNode_* node = &(*(DYN_OctNode_**)((char*)oct + 0x1c))[idx];
    geo = *(DYN_Geo_**)(c + 0x24);
    it = node->lists;
    end = it + (unsigned short)(((node->flags & 3) == 0) ? (node->flags >> 2) : 0);
    for (; it < end; it++) {
        rec = &geo->recs[it->mat];
        if (rec->tris == 0) {
            continue;
        }
        base = 0;
        for (unsigned long k = 0; k < it->mat; k++) {
            base += geo->recs[k].n;
        }
        if (rec->normals == 0) {
            continue;
        }
        for (j = 0; j < it->n; j++) {
            shape = it->shapes[j];
            if (*(unsigned long*)(self + 0x2c8) != 0 && geo->f80 != 0) {
                matid = (unsigned short)((K3D_geometric*)geo)->GMatID(0, it->mat, shape);
                unsigned long k;
                for (k = 0; k < 4; k++) {
                    if (matid == ma[k]) {
                        gm = (COB_tt_GameMaterial_*)mb[k];
                        break;
                    }
                    if (ma[k] == -1) {
                        break;
                    }
                }
                if (k == 4 || matid != ma[k]) {
                    gm = (COB_tt_GameMaterial_*)COB::pt_SearchGameMaterial(*(COB_tt_GameMaterialList_**)(c + 0x34), matid);
                }
                if (ma[0] != matid) {
                    ma[3] = ma[2];
                    ma[2] = ma[1];
                    ma[1] = ma[0];
                    ma[0] = matid;
                    mb[3] = mb[2];
                    mb[2] = mb[1];
                    mb[1] = mb[0];
                    mb[0] = (char*)gm;
                }
                if (gm != 0 && (gm->flags & *(unsigned long*)(self + 0x2c8)) != 0) {
                    continue;
                }
            }
            unsigned long bit = base + shape;
            unsigned long* bits = *(unsigned long**)((char*)lbl_8054E178 + 0x898);
            unsigned long w = bit >> 5;
            unsigned long m;
            unsigned long* pw = &bits[w];
            m = 1 << (bit - (w << 5));
            if ((*pw & m) == 0) {
                *pw |= m;
                unsigned short* tri = (unsigned short*)((char*)rec->tris + shape * 12);
                fn_800A3834(this, a, it->mat, shape, tri[0], tri[1], tri[2],
                            (const MTH_tt_Vector3*)(rec->normals + shape * 12), &lo, &hi, out,
                            *(unsigned long*)(*(char**)(c + 0x18) + 0x14));
            }
        }
    }
}
