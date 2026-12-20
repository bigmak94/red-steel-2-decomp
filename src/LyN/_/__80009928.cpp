// Wild Magic capsule / sphere / triangle-box intersection tests (Wml::TestIntersection, Wml::FindIntersection,
// global Find, NoIntersect, Project*), 80009928-8000CF78 (packet D0536).
// The engine calls the Wml accessors (Origin(), Direction(), Center(), Radius(), X() ...) out of line (fn_ names):
// they are written as MACROS around the extern "C" calls; inline wrapper functions change the evaluation order
// (the accessor of the left operand would be called before the right operand's temporaries are built).
#include "LyN/lyn.h"

namespace Wml {

template<int N, class Real> class Vector {
public:
    Real Dot(const Vector& rkV) const;
    Real SquaredLength() const;
    Vector operator+(const Vector& rkV) const;
    Vector operator-(const Vector& rkV) const;
    Vector operator-() const;
    Vector& operator+=(const Vector& rkV);
    Vector& operator-=(const Vector& rkV);
    Real Normalize();
    Vector operator/(Real fScalar) const;
    Real m_afTuple[N];
};

template<int N, class Real> Vector<N, Real> operator*(Real fScalar, const Vector<N, Real>& rkV);

template<class Real> class Vector3 : public Vector<3, Real> {
public:
    Vector3() { fn_800111D0(this); }
    Vector3(const Vector3& rkV);
    Vector3(const Vector<3, Real>& rkV);
    Vector3& operator=(const Vector3& rkV);
    Vector3& operator=(const Vector<3, Real>& rkV);
    Vector3 Cross(const Vector3& rkV) const;
    Vector3(Real fX, Real fY, Real fZ);
    static void GenerateOrthonormalBasis(Vector3& rkU, Vector3& rkV, Vector3& rkW, bool bUnitLengthW);
};

template<class Real> class Math {
public:
    static Real FAbs(Real fValue);
    static Real Sqrt(Real fValue);
};

template<class Real> class Line3 {
public:
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kDirection;
};

template<class Real> class Ray3 {
public:
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kDirection;
};

template<class Real> class Segment3 {
public:
    Segment3();
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kDirection;
};

template<class Real> class Triangle3 {
public:
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kEdge0;
    Vector3<Real> m_kEdge1;
};

template<class Real> class Sphere3 {
public:
    Vector3<Real> m_kCenter;
    Real m_fRadius;
};

template<class Real> class Box3 {
public:
    Box3();
    Vector3<Real>& Axis(int i);
    const Vector3<Real>& Axis(int i) const;
    Real& Extent(int i);
    const Real& Extent(int i) const;
    Vector3<Real> m_kCenter;
    Vector3<Real> m_akAxis[3];
    Real m_afExtent[3];
};

template<class Real> class Capsule3 : public Segment3<Real> {
public:
    Capsule3();
    Real m_fRadius;
};

template<class Real> Real SqrDistance(const Vector3<Real>& rkP, const Line3<Real>& rkLine, Real* pfLineParam);
template<class Real> Real SqrDistance(const Vector3<Real>& rkP, const Ray3<Real>& rkRay, Real* pfRayParam);
template<class Real> Real SqrDistance(const Vector3<Real>& rkP, const Segment3<Real>& rkSeg, Real* pfSegParam);
template<class Real> Real Distance(const Vector3<Real>& rkP, const Line3<Real>& rkLine, Real* pfLineParam);
template<class Real> Real Distance(const Vector3<Real>& rkP, const Ray3<Real>& rkRay, Real* pfRayParam);
template<class Real> Real Distance(const Vector3<Real>& rkP, const Segment3<Real>& rkSeg, Real* pfSegParam);
template<class Real> Real SqrDistance(const Vector3<Real>& rkP, const Triangle3<Real>& rkTri, Real* pfP0, Real* pfP1);
template<class Real> Real Distance(const Vector3<Real>& rkP, const Triangle3<Real>& rkTri, Real* pfP0, Real* pfP1);
template<class Real> Real SqrDistance(const Line3<Real>& rkL, const Segment3<Real>& rkS, Real* pf0, Real* pf1);
template<class Real> bool TestIntersection(const Segment3<Real>& rkSeg, const Capsule3<Real>& rkCap);
template<class Real> bool TestIntersection(const Ray3<Real>& rkRay, const Capsule3<Real>& rkCap);
template<class Real> bool TestIntersection(const Line3<Real>& rkLine, const Capsule3<Real>& rkCap);
template<class Real> bool FindIntersection(const Segment3<Real>& rkSeg, const Capsule3<Real>& rkCap, int& riQuantity, Vector3<Real>* akPoint, Real* afT);
template<class Real> bool FindIntersection(const Ray3<Real>& rkRay, const Capsule3<Real>& rkCap, int& riQuantity, Vector3<Real>* akPoint, Real* afT);
template<class Real> bool FindIntersection(const Line3<Real>& rkLine, const Capsule3<Real>& rkCap, int& riQuantity, Vector3<Real>* akPoint, Real* afT);
template<class Real> bool TestIntersection(const Segment3<Real>& rkSeg, const Sphere3<Real>& rkSphere);
template<class Real> bool TestIntersection(const Ray3<Real>& rkRay, const Sphere3<Real>& rkSphere);
template<class Real> bool TestIntersection(const Line3<Real>& rkLine, const Sphere3<Real>& rkSphere);
template<class Real> bool FindIntersection(const Segment3<Real>& rkSeg, const Sphere3<Real>& rkSphere, int& riQuantity, Vector3<Real>* akPoint);
template<class Real> bool FindIntersection(const Ray3<Real>& rkRay, const Sphere3<Real>& rkSphere, int& riQuantity, Vector3<Real>* akPoint);
template<class Real> bool FindIntersection(const Line3<Real>& rkLine, const Sphere3<Real>& rkSphere, int& riQuantity, Vector3<Real>* akPoint);
template<class Real> bool TestIntersection(const Segment3<Real>& rkSeg, const Vector3<Real>& rkSegDir, const Sphere3<Real>& rkSphere, const Vector3<Real>& rkSphereDir);
template<class Real> void ProjectSphereCenterOverSegment(const Segment3<Real>& rkSeg, const Sphere3<Real>& rkSphere, Vector3<Real>& rkProj);
template<class Real> bool FindIntersection(const Segment3<Real>& rkSeg, const Vector3<Real>& rkSegVel, const Sphere3<Real>& rkSphere, const Vector3<Real>& rkSphereVel, Real& rfTFirst, Real fTMax, int& riQuantity, Vector3<Real>* akPoint, const Vector3<Real>& rkNormal);
template<class Real> bool TestIntersection(const Triangle3<Real>& rkTri, const Box3<Real>& rkBox);
template<class Real> bool FindIntersection(const Triangle3<Real>& rkTri, const Box3<Real>& rkBox, int& riQuantity, Vector3<Real>* akPoint);
template<class Real> bool TestIntersection(const Triangle3<Real>& rkTri, const Sphere3<Real>& rkSphere);
template<class Real> bool TestIntersection(const Triangle3<Real>& rkTri, const Vector3<Real>& rkTriVel, const Box3<Real>& rkBox, const Vector3<Real>& rkBoxVel, Real fTMax, Real& rfTFirst, Real& rfTLast);
template<class Real> void ClipConvexPolygonAgainstPlane(const Vector3<Real>& rkNormal, Real fConstant, int& riQuantity, Vector3<Real>* akContact);

// projection of a triangle / box onto an axis: which vertices realize the min and the max (IntrTri3Box3)
enum ProjectionMap { m2, m11, m3, m21, m12, m111, m44, m2_2, m1_1 };
enum ContactSide { LEFT, RIGHT, NONE };
template<class Real> class ContactConfig {
public:
    ProjectionMap m_kMap;     // 0x00
    int m_aiIndex[8];         // 0x04
    Real m_fMin, m_fMax;      // 0x24, 0x28
};
template<class Real> void GetTriConfiguration(const Vector3<Real>& rkAxis, const Vector3<Real>* akU, ContactConfig<Real>& rkConfig);
template<class Real> void GetBoxConfiguration(const Vector3<Real>& rkAxis, const Box3<Real>& rkBox, ContactConfig<Real>& rkConfig);
template<class Real> bool AxisFind(const Vector3<Real>& rkVelocity, const Vector3<Real>& rkAxis,
                                   const ContactConfig<Real>& rkTriCfg, const ContactConfig<Real>& rkBoxCfg,
                                   ContactSide& reSide, ContactConfig<Real>& rkTriCfgFinal, ContactConfig<Real>& rkBoxCfgFinal,
                                   Real& rfTFirst, Real& rfTLast, Real fTMax);
template<class Real> Vector3<Real> GetPoint(int iIndex, const Box3<Real>& rkBox);
template<class Real> void FindContactSetLinLin(const Vector3<Real>* akSeg0, const Vector3<Real>* akSeg1, int& riQuantity, Vector3<Real>* akP);
template<class Real> void FindContactSetCoplanarLineRect(const Vector3<Real>* akSeg, const Vector3<Real>* akFace, int& riQuantity, Vector3<Real>* akP);
template<class Real> void FindContactSetColinearLineTri(const Vector3<Real>* akSeg, const Vector3<Real>* akTri, int& riQuantity, Vector3<Real>* akP);
template<class Real> bool FindIntersection(const Triangle3<Real>& rkTri, const Vector3<Real>& rkTriVelocity, const Box3<Real>& rkBox,
                                           const Vector3<Real>& rkBoxVelocity, Real& rfTFirst, Real fTMax, int& riQuantity, Vector3<Real>* akP);

}  // namespace Wml

template<class Real> int Find(const Wml::Vector3<Real>& rkP0, const Wml::Vector3<Real>& rkP1, const Wml::Capsule3<Real>& rkCap, Real* afT);
template<class Real> void ProjectTriangle(const Wml::Vector3<Real>& rkV, const Wml::Vector3<Real>* akTri, Real& rfMin, Real& rfMax);
template<class Real> void ProjectBox(const Wml::Vector3<Real>& rkV, const Wml::Box3<Real>& rkBox, Real& rfMin, Real& rfMax);
template<class Real> bool NoIntersect(Real fTMax, Real fVelocity, Real fC, Real fD, Real fE, Real fG, Real& rfTFirst, Real& rfTLast);
template<class Real> void FindContactSetCoplanarTriRect(const Wml::Vector3<Real>* akTri, const Wml::Vector3<Real>* akRect, int& riQuantity, Wml::Vector3<Real>* akContact);

extern "C" void fn_800111D0(void* self);             // empty Vector3 default ctor, out of line (MTH_800110E4.cpp)
extern "C" void* fn_8000792C(void* self);            // Capsule3::Segment() const (this + 0), defined in __8000792C.cpp
extern "C" void* fn_80007920(void* self);            // Capsule3::Radius() (this + 0x18)
extern "C" void* fn_80010BF4(void* self);            // Sphere3 Center (const)
extern "C" void* fn_80010C00(void* self);            // Sphere3 Radius (const)
extern "C" void* fn_80010B9C(void* self);            // Segment3::Origin() const (this + 0)
extern "C" void* fn_80010BA8(void* self);            // Segment3::Direction() const (this + 0xC)
extern "C" void* fn_80007908(void* self);            // Capsule3::Segment().Origin() (non-const)
extern "C" void* fn_80007910(void* self);            // Capsule3::Segment().Direction() (non-const)
extern "C" void* fn_80007918(void* self);            // Capsule3::Radius() (non-const)
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* fn_80010C4C(void* self);            // Triangle3::Origin() const (this + 0)
extern "C" void* fn_80010C58(void* self);            // Triangle3::Edge0() const (this + 0xC)
extern "C" void* fn_80010C68(void* self);            // Triangle3::Edge1() const (this + 0x18)
extern "C" void* fn_80007604(void* self);            // Box3::Center() const (this + 0)
extern "C" void* fn_80007600(void* self);            // Box3::Center() (non-const)
extern "C" void* fn_80010B40(void* self);            // Ray3::Origin() const (this + 0)
extern "C" void* fn_80010B4C(void* self);            // Ray3::Direction() const (this + 0xC)
extern "C" void* fn_8000FA48(void* self);            // Line3::Origin() const (this + 0)
extern "C" void* fn_8000FA54(void* self);            // Line3::Direction() const (this + 0xC)

#define SegOrigin(x) (*(const Wml::Vector3<float>*)fn_80010B9C((void*)&(x)))
#define SegDirection(x) (*(const Wml::Vector3<float>*)fn_80010BA8((void*)&(x)))
#define RayOrigin(x) (*(const Wml::Vector3<float>*)fn_80010B40((void*)&(x)))
#define RayDirection(x) (*(const Wml::Vector3<float>*)fn_80010B4C((void*)&(x)))
#define LineOrigin(x) (*(const Wml::Vector3<float>*)fn_8000FA48((void*)&(x)))
#define LineDirection(x) (*(const Wml::Vector3<float>*)fn_8000FA54((void*)&(x)))
#define TriOrigin(x) (*(const Wml::Vector3<float>*)fn_80010C4C((void*)&(x)))
#define TriEdge0(x) (*(const Wml::Vector3<float>*)fn_80010C58((void*)&(x)))
#define TriEdge1(x) (*(const Wml::Vector3<float>*)fn_80010C68((void*)&(x)))
#define BoxCenter(x) (*(const Wml::Vector3<float>*)fn_80007604((void*)&(x)))
#define SphCenter(x) (*(const Wml::Vector3<float>*)fn_80010BF4((void*)&(x)))
#define SphRadius(x) (*(const float*)fn_80010C00((void*)&(x)))
extern "C" void* fn_80011254(void* self);            // Vector3 x (this + 0), out of line
extern "C" void* fn_80011260(void* self);            // Vector3 y (this + 4)
extern "C" void* fn_80011270(void* self);            // Vector3 z (this + 8)
extern "C" void* fn_80010B98(void* self);            // Segment3::Origin() (non-const, this + 0)
extern "C" void* fn_80010BA0(void* self);            // Segment3::Direction() (non-const, this + 0xC)
#define VecX(x) (*(const float*)fn_80011254((void*)&(x)))
#define VecY(x) (*(const float*)fn_80011260((void*)&(x)))
#define VecZ(x) (*(const float*)fn_80011270((void*)&(x)))
extern "C" void* fn_8000790C(void* self);            // Capsule3::Origin() const (Segment3::Origin)
extern "C" void* fn_80007914(void* self);            // Capsule3::Direction() const (Segment3::Direction)
extern float lbl_8054F088;                          // Wml::Math<float>::EPSILON (1e-07f)
#define CapOrigin(x) (*(const Wml::Vector3<float>*)fn_8000790C((void*)&(x)))
#define CapDirection(x) (*(const Wml::Vector3<float>*)fn_80007914((void*)&(x)))
#define CapRadius(x) (*(const float*)fn_80007920((void*)&(x)))

// 80009928: line against capsule (line is tested against the capsule's segment, then the squared distance against r*r)
template<> bool Wml::TestIntersection<float>(const Wml::Line3<float>& rkLine, const Wml::Capsule3<float>& rkCap) {
    float fDist = Wml::SqrDistance<float>(rkLine, *(const Wml::Segment3<float>*)fn_8000792C((void*)&rkCap), 0, 0);
    return fDist <= *(float*)fn_80007920((void*)&rkCap) * *(float*)fn_80007920((void*)&rkCap);
}

// 800099D0: segment against capsule: Find() gives the parameters of the capsule-boundary crossings on the
// segment's line; keep the ones inside [0,1] as points origin + t * direction
template<> bool Wml::FindIntersection<float>(const Wml::Segment3<float>& rkSeg, const Wml::Capsule3<float>& rkCap,
                                             int& riQuantity, Wml::Vector3<float>* akPoint, float* afT) {
    riQuantity = Find<float>(SegOrigin(rkSeg), SegDirection(rkSeg), rkCap, afT);
    int iQuantity = 0;
    for (int i = 0; i < riQuantity; i++) {
        if (0.0f <= afT[i] && afT[i] <= 1.0f) {
            akPoint[iQuantity++] = SegOrigin(rkSeg) + afT[i] * SegDirection(rkSeg);
        }
    }
    riQuantity = iQuantity;
    return iQuantity > 0;
}

// 80009AFC: Find(origin, dir, capsule, afT): intersections of the line origin + t*dir with the capsule. The capsule
// axis W is the normalized capsule direction, the frame (U, V, W) is orthonormal; the cylinder side is tested in
// (U, V) and the two end spheres (centres at 0 and capLen along W) are tested after it. afT receives t values.
template<> int Find<float>(const Wml::Vector3<float>& rkOrigin, const Wml::Vector3<float>& rkDirection,
                           const Wml::Capsule3<float>& rkCapsule, float* afT) {
    // quadratic Q(t) = a*t^2 + 2*b*t + c

    // orthonormal basis (U, V, W), W = capsule axis
    Wml::Vector3<float> kU, kV, kW = CapDirection(rkCapsule);
    float fWLength = kW.Normalize();
    Wml::Vector3<float>::GenerateOrthonormalBasis(kU, kV, kW, true);

    // direction in capsule coordinates
    Wml::Vector3<float> kD(kU.Dot(rkDirection), kV.Dot(rkDirection), kW.Dot(rkDirection));
    float fDLength = kD.Normalize();
    if (fDLength == 0.0f) {
        return 0;
    }
    float fInvDLength = 1.0f / fDLength;

    // origin in capsule coordinates
    Wml::Vector3<float> kDiff = rkOrigin - CapOrigin(rkCapsule);
    Wml::Vector3<float> kP(kU.Dot(kDiff), kV.Dot(kDiff), kW.Dot(kDiff));

    float fRadiusSqr = CapRadius(rkCapsule) * CapRadius(rkCapsule);

    float fInv, fA, fB, fC, fDiscr, fRoot, fT, fTmp;

    // direction parallel to the capsule axis (or zero)
    // Math<float>::EPSILON is read from memory (1 - EPSILON is not folded)
    if (Wml::Math<float>::FAbs(VecZ(kD)) >= 1.0f - lbl_8054F088 || fDLength < lbl_8054F088) {
        float fAxisDir = rkDirection.Dot(CapDirection(rkCapsule));
        fDiscr = fRadiusSqr - VecX(kP) * VecX(kP) - VecY(kP) * VecY(kP);
        if (fAxisDir < 0.0f && fDiscr >= 0.0f) {
            fRoot = Wml::Math<float>::Sqrt(fDiscr);
            afT[0] = fInvDLength * (fRoot + VecZ(kP));
            afT[1] = fInvDLength * -(fRoot + (fWLength - VecZ(kP)));
            return 2;
        } else if (fAxisDir > 0.0f && fDiscr >= 0.0f) {
            fRoot = Wml::Math<float>::Sqrt(fDiscr);
            afT[0] = fInvDLength * -(fRoot + VecZ(kP));
            afT[1] = fInvDLength * (fRoot + (fWLength - VecZ(kP)));
            return 2;
        } else {
            return 0;  // outside the capsule cylinder
        }
    }

    // infinite cylinder
    fA = VecX(kD) * VecX(kD) + VecY(kD) * VecY(kD);
    fB = VecX(kP) * VecX(kD) + VecY(kP) * VecY(kD);
    fC = VecX(kP) * VecX(kP) + VecY(kP) * VecY(kP) - fRadiusSqr;
    fDiscr = fB * fB - fA * fC;
    if (fDiscr < 0.0f) {
        return 0;
    }

    int iQuantity = 0;

    if (fDiscr > 0.0f) {
        // two crossings of the infinite cylinder
        fRoot = Wml::Math<float>::Sqrt(fDiscr);
        fInv = 1.0f / fA;
        fT = fInv * (-fB - fRoot);
        fTmp = VecZ(kP) + fT * VecZ(kD);
        if (0.0f <= fTmp && fTmp <= fWLength) {
            afT[iQuantity++] = fT * fInvDLength;
        }
        fT = fInv * (-fB + fRoot);
        fTmp = VecZ(kP) + fT * VecZ(kD);
        if (0.0f <= fTmp && fTmp <= fWLength) {
            afT[iQuantity++] = fT * fInvDLength;
        }
        if (iQuantity == 2) {
            return 2;
        }
    } else {
        // tangent to the infinite cylinder
        fT = -fB / fA;
        fTmp = VecZ(kP) + fT * VecZ(kD);
        if (0.0f <= fTmp && fTmp <= fWLength) {
            afT[0] = fT * fInvDLength;
            return 1;
        }
    }

    // bottom hemisphere (a = 1)
    fB += VecZ(kP) * VecZ(kD);
    fC += VecZ(kP) * VecZ(kP);
    fDiscr = fB * fB - fC;
    if (fDiscr > 0.0f) {
        fRoot = Wml::Math<float>::Sqrt(fDiscr);
        fT = -fB - fRoot;
        fTmp = VecZ(kP) + fT * VecZ(kD);
        if (fTmp <= 0.0f) {
            afT[iQuantity++] = fT * fInvDLength;
            if (iQuantity == 2) {
                return 2;
            }
        }
        fT = -fB + fRoot;
        fTmp = VecZ(kP) + fT * VecZ(kD);
        if (fTmp <= 0.0f) {
            afT[iQuantity++] = fT * fInvDLength;
            if (iQuantity == 2) {
                return 2;
            }
        }
    } else if (fDiscr == 0.0f) {
        fT = -fB;
        fTmp = VecZ(kP) + fT * VecZ(kD);
        if (fTmp <= 0.0f) {
            afT[iQuantity++] = fT * fInvDLength;
            if (iQuantity == 2) {
                return 2;
            }
        }
    }

    // top hemisphere (a = 1)
    fB -= VecZ(kD) * fWLength;
    fC += fWLength * (fWLength - 2.0f * VecZ(kP));
    fDiscr = fB * fB - fC;
    if (fDiscr > 0.0f) {
        fRoot = Wml::Math<float>::Sqrt(fDiscr);
        fT = -fB - fRoot;
        fTmp = VecZ(kP) + fT * VecZ(kD);
        if (fTmp >= fWLength) {
            afT[iQuantity++] = fT * fInvDLength;
            if (iQuantity == 2) {
                return 2;
            }
        }
        fT = -fB + fRoot;
        fTmp = VecZ(kP) + fT * VecZ(kD);
        if (fTmp >= fWLength) {
            afT[iQuantity++] = fT * fInvDLength;
            if (iQuantity == 2) {
                return 2;
            }
        }
    } else if (fDiscr == 0.0f) {
        fT = -fB;
        fTmp = VecZ(kP) + fT * VecZ(kD);
        if (fTmp >= fWLength) {
            afT[iQuantity++] = fT * fInvDLength;
            if (iQuantity == 2) {
                return 2;
            }
        }
    }

    return iQuantity;
}

// 8000A2C8: ray against capsule (only the non-negative crossings are kept)
template<> bool Wml::FindIntersection<float>(const Wml::Ray3<float>& rkRay, const Wml::Capsule3<float>& rkCap,
                                             int& riQuantity, Wml::Vector3<float>* akPoint, float* afT) {
    riQuantity = Find<float>(RayOrigin(rkRay), RayDirection(rkRay), rkCap, afT);
    int iQuantity = 0;
    for (int i = 0; i < riQuantity; i++) {
        if (afT[i] >= 0.0f) {
            akPoint[iQuantity++] = RayOrigin(rkRay) + afT[i] * RayDirection(rkRay);
        }
    }
    riQuantity = iQuantity;
    return iQuantity > 0;
}

// 8000A3D0: line against capsule (every crossing is kept, the quantity is returned as a bool)
template<> bool Wml::FindIntersection<float>(const Wml::Line3<float>& rkLine, const Wml::Capsule3<float>& rkCap,
                                             int& riQuantity, Wml::Vector3<float>* akPoint, float* afT) {
    riQuantity = Find<float>(LineOrigin(rkLine), LineDirection(rkLine), rkCap, afT);
    for (int i = 0; i < riQuantity; i++) {
        akPoint[i] = LineOrigin(rkLine) + afT[i] * LineDirection(rkLine);
    }
    return riQuantity > 0;
}

// 8000A4A4: segment against sphere (squared distance from the sphere center to the segment against r*r)
template<> bool Wml::TestIntersection<float>(const Wml::Segment3<float>& rkSeg, const Wml::Sphere3<float>& rkSphere) {
    float fDist = Wml::SqrDistance<float>(SphCenter(rkSphere), rkSeg, 0);
    return fDist <= SphRadius(rkSphere) * SphRadius(rkSphere);
}

// 8000A544: ray against sphere
template<> bool Wml::TestIntersection<float>(const Wml::Ray3<float>& rkRay, const Wml::Sphere3<float>& rkSphere) {
    float fDist = Wml::SqrDistance<float>(SphCenter(rkSphere), rkRay, 0);
    return fDist <= SphRadius(rkSphere) * SphRadius(rkSphere);
}

// 8000A5E4: line against sphere
template<> bool Wml::TestIntersection<float>(const Wml::Line3<float>& rkLine, const Wml::Sphere3<float>& rkSphere) {
    float fDist = Wml::SqrDistance<float>(SphCenter(rkSphere), rkLine, 0);
    return fDist <= SphRadius(rkSphere) * SphRadius(rkSphere);
}

// 8000A684: segment against sphere (quadratic in the segment parameter; 0, 1 or 2 hits, the hits outside [0,1] dropped)
template<> bool Wml::FindIntersection<float>(const Wml::Segment3<float>& rkSeg, const Wml::Sphere3<float>& rkSphere,
                                             int& riQuantity, Wml::Vector3<float>* akPoint) {
    // quadratic Q(t) = a*t^2 + 2*b*t + c
    Wml::Vector3<float> kDiff = SegOrigin(rkSeg) - SphCenter(rkSphere);
    float fA = SegDirection(rkSeg).SquaredLength();
    float fB = kDiff.Dot(SegDirection(rkSeg));
    float fC = kDiff.SquaredLength() - SphRadius(rkSphere) * SphRadius(rkSphere);

    float afT[2];
    float fDiscr = fB * fB - fA * fC;
    if (fDiscr < 0.0f) {
        riQuantity = 0;
        return false;
    } else if (fDiscr > 0.0f) {
        float fRoot = Wml::Math<float>::Sqrt(fDiscr);
        float fInvA = 1.0f / fA;
        afT[0] = (-fB - fRoot) * fInvA;
        afT[1] = (-fB + fRoot) * fInvA;
        if (afT[0] > 1.0f || afT[1] < 0.0f) {
            riQuantity = 0;
            return false;
        } else if (afT[0] >= 0.0f) {
            if (afT[1] > 1.0f) {
                riQuantity = 1;
                akPoint[0] = SegOrigin(rkSeg) + afT[0] * SegDirection(rkSeg);
                return true;
            } else {
                riQuantity = 2;
                akPoint[0] = SegOrigin(rkSeg) + afT[0] * SegDirection(rkSeg);
                akPoint[1] = SegOrigin(rkSeg) + afT[1] * SegDirection(rkSeg);
                return true;
            }
        } else {
            riQuantity = 1;
            akPoint[0] = SegOrigin(rkSeg) + afT[1] * SegDirection(rkSeg);
            return true;
        }
    } else {
        afT[0] = -fB / fA;
        if (0.0f <= afT[0] && afT[0] <= 1.0f) {
            riQuantity = 1;
            akPoint[0] = SegOrigin(rkSeg) + afT[0] * SegDirection(rkSeg);
            return true;
        } else {
            riQuantity = 0;
            return false;
        }
    }
}

// 8000A9B8: ray against sphere (the hits with a negative parameter are dropped)
template<> bool Wml::FindIntersection<float>(const Wml::Ray3<float>& rkRay, const Wml::Sphere3<float>& rkSphere,
                                             int& riQuantity, Wml::Vector3<float>* akPoint) {
    // quadratic Q(t) = a*t^2 + 2*b*t + c
    Wml::Vector3<float> kDiff = RayOrigin(rkRay) - SphCenter(rkSphere);
    float fA = RayDirection(rkRay).SquaredLength();
    float fB = kDiff.Dot(RayDirection(rkRay));
    float fC = kDiff.SquaredLength() - SphRadius(rkSphere) * SphRadius(rkSphere);

    float afT[2];
    float fDiscr = fB * fB - fA * fC;
    if (fDiscr < 0.0f) {
        riQuantity = 0;
        return false;
    } else if (fDiscr > 0.0f) {
        float fRoot = Wml::Math<float>::Sqrt(fDiscr);
        float fInvA = 1.0f / fA;
        afT[0] = (-fB - fRoot) * fInvA;
        afT[1] = (-fB + fRoot) * fInvA;
        if (afT[0] >= 0.0f) {
            riQuantity = 2;
            akPoint[0] = RayOrigin(rkRay) + afT[0] * RayDirection(rkRay);
            akPoint[1] = RayOrigin(rkRay) + afT[1] * RayDirection(rkRay);
            return true;
        } else if (afT[1] >= 0.0f) {
            riQuantity = 1;
            akPoint[0] = RayOrigin(rkRay) + afT[1] * RayDirection(rkRay);
            return true;
        } else {
            riQuantity = 0;
            return false;
        }
    } else {
        afT[0] = -fB / fA;
        if (afT[0] >= 0.0f) {
            riQuantity = 1;
            akPoint[0] = RayOrigin(rkRay) + afT[0] * RayDirection(rkRay);
            return true;
        } else {
            riQuantity = 0;
            return false;
        }
    }
}

// 8000AC84: line against sphere (both roots kept, the tangent case gives one point)
template<> bool Wml::FindIntersection<float>(const Wml::Line3<float>& rkLine, const Wml::Sphere3<float>& rkSphere,
                                             int& riQuantity, Wml::Vector3<float>* akPoint) {
    // quadratic Q(t) = a*t^2 + 2*b*t + c
    Wml::Vector3<float> kDiff = LineOrigin(rkLine) - SphCenter(rkSphere);
    float fA = LineDirection(rkLine).SquaredLength();
    float fB = kDiff.Dot(LineDirection(rkLine));
    float fC = kDiff.SquaredLength() - SphRadius(rkSphere) * SphRadius(rkSphere);

    float afT[2];
    float fDiscr = fB * fB - fA * fC;
    if (fDiscr < 0.0f) {
        riQuantity = 0;
        return false;
    } else if (fDiscr > 0.0f) {
        float fRoot = Wml::Math<float>::Sqrt(fDiscr);
        float fInvA = 1.0f / fA;
        riQuantity = 2;
        afT[0] = (-fB - fRoot) * fInvA;
        afT[1] = (-fB + fRoot) * fInvA;
        akPoint[0] = LineOrigin(rkLine) + afT[0] * LineDirection(rkLine);
        akPoint[1] = LineOrigin(rkLine) + afT[1] * LineDirection(rkLine);
        return true;
    } else {
        riQuantity = 1;
        afT[0] = -fB / fA;
        akPoint[0] = LineOrigin(rkLine) + afT[0] * LineDirection(rkLine);
        return true;
    }
}

// 8000AEBC: moving segment against moving sphere: the static test, else the sphere swept along the relative
// velocity as a capsule (origin = sphere center, direction = sphere velocity - segment velocity)
template<> bool Wml::TestIntersection<float>(const Wml::Segment3<float>& rkSeg, const Wml::Vector3<float>& rkSegVel,
                                             const Wml::Sphere3<float>& rkSphere, const Wml::Vector3<float>& rkSphereVel) {
    if (Wml::TestIntersection<float>(rkSeg, rkSphere)) {
        return true;
    }
    Wml::Capsule3<float> kCapsule;
    *(Wml::Vector3<float>*)fn_80007908((void*)&kCapsule) = SphCenter(rkSphere);
    *(Wml::Vector3<float>*)fn_80007910((void*)&kCapsule) = rkSphereVel - rkSegVel;
    *(float*)fn_80007918((void*)&kCapsule) = SphRadius(rkSphere);
    return Wml::TestIntersection<float>(rkSeg, kCapsule);
}

// static part of the moving segment / sphere test, an inlined helper in the original (its locals sit below the caller's)
static inline __attribute__((always_inline)) bool SegSphereStatic(const Wml::Segment3<float>& rkSeg, const Wml::Sphere3<float>& rkSphere, Wml::Vector3<float>* akPoint) {
    bool bResult;
    {
        Wml::Vector3<float> kDiff = SegOrigin(rkSeg) - SphCenter(rkSphere);
        float fA = SegDirection(rkSeg).SquaredLength();
        float fB = kDiff.Dot(SegDirection(rkSeg));
        float fC = kDiff.SquaredLength() - SphRadius(rkSphere) * SphRadius(rkSphere);

        float afTS[2];
        float fDiscr = fB * fB - fA * fC;
        if (fDiscr < 0.0f) {
            bResult = false;
        } else if (fDiscr > 0.0f) {
            float fRoot = Wml::Math<float>::Sqrt(fDiscr);
            float fInvA = 1.0f / fA;
            afTS[0] = (-fB - fRoot) * fInvA;
            afTS[1] = (-fB + fRoot) * fInvA;
            if (afTS[0] > 1.0f || afTS[1] < 0.0f) {
                bResult = false;
            } else if (afTS[0] >= 0.0f) {
                if (afTS[1] > 1.0f) {
                    Wml::ProjectSphereCenterOverSegment<float>(rkSeg, rkSphere, *akPoint);
                    bResult = true;
                } else {
                    Wml::Vector3<float> kP0 = SegOrigin(rkSeg) + afTS[0] * SegDirection(rkSeg);
                    Wml::Vector3<float> kP1 = SegOrigin(rkSeg) + afTS[1] * SegDirection(rkSeg);
                    *akPoint = (kP0 + kP1) / 2.0f;
                    bResult = true;
                }
            } else {
                Wml::ProjectSphereCenterOverSegment<float>(rkSeg, rkSphere, *akPoint);
                bResult = true;
            }
        } else {
            afTS[0] = -fB / fA;
            if (0.0f <= afTS[0] && afTS[0] <= 1.0f) {
                *akPoint = SegOrigin(rkSeg) + afTS[0] * SegDirection(rkSeg);
                bResult = true;
            } else {
                bResult = false;
            }
        }
    }
    return bResult;
}

// 8000AF8C: segment against moving sphere. Static test first (the sphere already touches the segment: rfTFirst = -1,
// riQuantity = 0x29B as a "static contact" marker); else the sphere center path (center, sphere velocity - segment
// velocity) is intersected with the capsule (segment, sphere radius); the first contact time gives the sphere and
// segment positions and the contact point on the moved segment. fTMax is unused. When the normalized rkNormal points
// down (z < -0.9) riQuantity is set to 0x29B again (the two end-to-center vectors kA / kB computed there are unused).
// (the static part is an always_inline helper, SegSphereStatic above: its locals sit below the caller's, as in the original)
template<> bool Wml::FindIntersection<float>(const Wml::Segment3<float>& rkSeg, const Wml::Vector3<float>& rkSegVel,
                                             const Wml::Sphere3<float>& rkSphere, const Wml::Vector3<float>& rkSphereVel,
                                             float& rfTFirst, float fTMax, int& riQuantity, Wml::Vector3<float>* akPoint,
                                             const Wml::Vector3<float>& rkNormal) {
    Wml::Vector3<float> kOrigin, kEnd, kSphC, kA, kB, kN;

    bool bResult = SegSphereStatic(rkSeg, rkSphere, akPoint);
    if (bResult) {
        rfTFirst = -1.0f;
        riQuantity = 0x29b;
        return true;
    }

    // the segment as a capsule of the sphere radius, against the path of the sphere center
    Wml::Capsule3<float> kCapsule;
    *(Wml::Vector3<float>*)fn_80007908((void*)&kCapsule) = SegOrigin(rkSeg);
    *(Wml::Vector3<float>*)fn_80007910((void*)&kCapsule) = SegDirection(rkSeg);
    *(float*)fn_80007918((void*)&kCapsule) = SphRadius(rkSphere);

    Wml::Segment3<float> kPath;
    *(Wml::Vector3<float>*)fn_80010B98((void*)&kPath) = SphCenter(rkSphere);
    *(Wml::Vector3<float>*)fn_80010BA0((void*)&kPath) = rkSphereVel - rkSegVel;

    float afT[2];
    if (!Wml::FindIntersection<float>(kPath, kCapsule, riQuantity, akPoint, afT)) {
        return false;
    }
    if (riQuantity == 1) {
        rfTFirst = afT[0];
    } else {
        rfTFirst = (afT[0] < afT[1]) ? afT[0] : afT[1];
    }

    // positions at the first contact time, contact point = sphere center projected onto the moved segment
    Wml::Vector3<float> kCenter = SphCenter(rkSphere) + rfTFirst * rkSphereVel;
    Wml::Vector3<float> kSegPos = SegOrigin(rkSeg) + rfTFirst * rkSegVel;
    float fDS = SegDirection(rkSeg).Dot(kSegPos);
    float fDE = fDS + SegDirection(rkSeg).SquaredLength();
    float fDC = SegDirection(rkSeg).Dot(kCenter);
    if (fDC < fDS) {
        *akPoint = kSegPos;
    } else if (fDC > fDE) {
        *akPoint = kSegPos + SegDirection(rkSeg);
    } else {
        *akPoint = kSegPos + ((fDC - fDS) / (fDE - fDS)) * SegDirection(rkSeg);
    }

    kOrigin = SegOrigin(rkSeg);
    kEnd = kOrigin + SegDirection(rkSeg);
    kSphC = SphCenter(rkSphere);
    kN = rkNormal;
    kN.Normalize();
    if (VecZ(kN) < -0.9f) {
        kA = kOrigin - kSphC;
        kB = kEnd - kSphC;
        riQuantity = 0x29b;
        return true;
    }
    riQuantity = 1;
    return true;
}

// 8000B5A4: projection of the sphere center onto the segment, parameter clamped to [0,1]
template<> void Wml::ProjectSphereCenterOverSegment<float>(const Wml::Segment3<float>& rkSeg, const Wml::Sphere3<float>& rkSphere,
                                                           Wml::Vector3<float>& rkProj) {
    float fSqrLen = SegDirection(rkSeg).SquaredLength();
    Wml::Vector3<float> kDiff(SphCenter(rkSphere) - SegOrigin(rkSeg));
    float fT = kDiff.Dot(SegDirection(rkSeg)) / fSqrLen;
    if (fT > 1.0f) {
        fT = 1.0f;
    } else if (fT < 0.0f) {
        fT = 0.0f;
    }
    rkProj = SegOrigin(rkSeg) + fT * SegDirection(rkSeg);
}

// 8000B6A4: triangle against box, separating axis test on the 3 box axes, the triangle normal and the 9
// edge x box-axis cross products
template<> bool Wml::TestIntersection<float>(const Wml::Triangle3<float>& rkTri, const Wml::Box3<float>& rkBox) {
    // triangle vertices
    Wml::Vector3<float> akV[3] = {
        TriOrigin(rkTri),
        TriOrigin(rkTri) + TriEdge0(rkTri),
        TriOrigin(rkTri) + TriEdge1(rkTri)
    };

    float fMin0, fMax0, fMin1, fMax1;
    Wml::Vector3<float> kD, akE[3];

    // direction of the triangle normal
    akE[0] = akV[1] - akV[0];
    akE[1] = akV[2] - akV[0];
    kD = akE[0].Cross(akE[1]);
    fMin0 = kD.Dot(akV[0]);
    fMax0 = fMin0;
    ProjectBox<float>(kD, rkBox, fMin1, fMax1);
    if (fMax1 < fMin0 || fMax0 < fMin1) {
        return false;
    }

    // directions of the box faces
    for (int i = 0; i < 3; i++) {
        kD = rkBox.Axis(i);
        ProjectTriangle<float>(kD, akV, fMin0, fMax0);
        float fDdC = kD.Dot(BoxCenter(rkBox));
        fMin1 = fDdC - rkBox.Extent(i);
        fMax1 = fDdC + rkBox.Extent(i);
        if (fMax1 < fMin0 || fMax0 < fMin1) {
            return false;
        }
    }

    // directions of the triangle edge x box axis cross products
    akE[2] = akE[1] - akE[0];
    for (int i0 = 0; i0 < 3; i0++) {
        for (int i1 = 0; i1 < 3; i1++) {
            kD = akE[i0].Cross(rkBox.Axis(i1));
            ProjectTriangle<float>(kD, akV, fMin0, fMax0);
            ProjectBox<float>(kD, rkBox, fMin1, fMax1);
            if (fMax1 < fMin0 || fMax0 < fMin1) {
                return false;
            }
        }
    }
    return true;
}

// 8000B994: projection of a triangle onto an axis (min and max of the three vertex dot products)
template<> void ProjectTriangle<float>(const Wml::Vector3<float>& rkV, const Wml::Vector3<float>* akTri, float& rfMin, float& rfMax) {
    rfMin = rkV.Dot(akTri[0]);
    rfMax = rfMin;
    float fDot = rkV.Dot(akTri[1]);
    if (fDot < rfMin) {
        rfMin = fDot;
    } else if (fDot > rfMax) {
        rfMax = fDot;
    }
    fDot = rkV.Dot(akTri[2]);
    if (fDot < rfMin) {
        rfMin = fDot;
    } else if (fDot > rfMax) {
        rfMax = fDot;
    }
}

// 8000BA40: projection of a box onto an axis (center dot product +/- the sum of the extents times |dot| of the axes)
template<> void ProjectBox<float>(const Wml::Vector3<float>& rkV, const Wml::Box3<float>& rkBox, float& rfMin, float& rfMax) {
    float fCenter = rkV.Dot(BoxCenter(rkBox));
    float fRadius = rkBox.Extent(0) * Wml::Math<float>::FAbs(rkV.Dot(rkBox.Axis(0))) +
                    rkBox.Extent(1) * Wml::Math<float>::FAbs(rkV.Dot(rkBox.Axis(1))) +
                    rkBox.Extent(2) * Wml::Math<float>::FAbs(rkV.Dot(rkBox.Axis(2)));
    rfMin = fCenter - fRadius;
    rfMax = fCenter + fRadius;
}

// 8000BB7C: triangle against box contact set: the triangle clipped by the six box face planes
template<> bool Wml::FindIntersection<float>(const Wml::Triangle3<float>& rkTri, const Wml::Box3<float>& rkBox,
                                             int& riQuantity, Wml::Vector3<float>* akContact) {
    riQuantity = 3;
    akContact[0] = TriOrigin(rkTri);
    akContact[1] = TriOrigin(rkTri) + TriEdge0(rkTri);
    akContact[2] = TriOrigin(rkTri) + TriEdge1(rkTri);
    for (int s = -1; s <= 1; s += 2) {
        for (int i = 0; i < 3; i++) {
            Wml::Vector3<float> kNormal((float)s * rkBox.Axis(i));
            float fConstant = kNormal.Dot(BoxCenter(rkBox)) - rkBox.Extent(i);
            Wml::ClipConvexPolygonAgainstPlane<float>(kNormal, fConstant, riQuantity, akContact);
        }
    }
    return riQuantity > 0;
}

// 8000BD00: moving triangle against moving box: the 13-axis separating test with the relative velocity,
// each axis swept with NoIntersect over [0, fTMax]; rfTFirst / rfTLast bound the contact times
template<> bool Wml::TestIntersection<float>(const Wml::Triangle3<float>& rkTri, const Wml::Vector3<float>& rkTriVel,
                                             const Wml::Box3<float>& rkBox, const Wml::Vector3<float>& rkBoxVel,
                                             float fTMax, float& rfTFirst, float& rfTLast) {
    // triangle vertices
    Wml::Vector3<float> akV[3] = {
        TriOrigin(rkTri),
        TriOrigin(rkTri) + TriEdge0(rkTri),
        TriOrigin(rkTri) + TriEdge1(rkTri)
    };

    float fMin0, fMax0, fMin1, fMax1, fSpeed;
    Wml::Vector3<float> kD, akE[3];

    // as if the triangle were stationary and the box moving
    Wml::Vector3<float> kW = rkBoxVel - rkTriVel;
    rfTFirst = 0.0f;
    rfTLast = 3.40282205e38f;

    // direction of the triangle normal
    akE[0] = akV[1] - akV[0];
    akE[1] = akV[2] - akV[0];
    kD = akE[0].Cross(akE[1]);
    fMin0 = kD.Dot(akV[0]);
    fMax0 = fMin0;
    ProjectBox<float>(kD, rkBox, fMin1, fMax1);
    fSpeed = kD.Dot(kW);
    if (NoIntersect<float>(fTMax, fSpeed, fMin0, fMax0, fMin1, fMax1, rfTFirst, rfTLast)) {
        return false;
    }

    // directions of the box faces
    for (int i = 0; i < 3; i++) {
        kD = rkBox.Axis(i);
        ProjectTriangle<float>(kD, akV, fMin0, fMax0);
        float fDdC = kD.Dot(BoxCenter(rkBox));
        fMin1 = fDdC - rkBox.Extent(i);
        fMax1 = fDdC + rkBox.Extent(i);
        fSpeed = kD.Dot(kW);
        if (NoIntersect<float>(fTMax, fSpeed, fMin0, fMax0, fMin1, fMax1, rfTFirst, rfTLast)) {
            return false;
        }
    }

    // directions of the triangle edge x box axis cross products
    akE[2] = akE[1] - akE[0];
    for (int i0 = 0; i0 < 3; i0++) {
        for (int i1 = 0; i1 < 3; i1++) {
            kD = akE[i0].Cross(rkBox.Axis(i1));
            ProjectTriangle<float>(kD, akV, fMin0, fMax0);
            ProjectBox<float>(kD, rkBox, fMin1, fMax1);
            fSpeed = kD.Dot(kW);
            if (NoIntersect<float>(fTMax, fSpeed, fMin0, fMax0, fMin1, fMax1, rfTFirst, rfTLast)) {
                return false;
            }
        }
    }
    return true;
}

// 8000C090: 1D sweep of two moving intervals along an axis (velocity sign selects the entry/exit ends);
// returns true when the intervals never overlap for times in [0, fTMax], else narrows [rfTFirst, rfTLast]
template<> bool NoIntersect<float>(float fTMax, float fSpeed, float fMin0, float fMax0, float fMin1, float fMax1, float& rfTFirst, float& rfTLast) {
    float fInvSpeed, fT;

    if (fMax1 < fMin0) {  // interval 1 initially on the left of interval 0
        if (fSpeed <= 0.0f) {
            return true;  // moving apart
        }
        fInvSpeed = 1.0f / fSpeed;
        fT = (fMin0 - fMax1) * fInvSpeed;
        if (fT > rfTFirst) {
            rfTFirst = fT;
        }
        if (rfTFirst > fTMax) {
            return true;
        }
        fT = (fMax0 - fMin1) * fInvSpeed;
        if (fT < rfTLast) {
            rfTLast = fT;
        }
        if (rfTFirst > rfTLast) {
            return true;
        }
    } else if (fMax0 < fMin1) {  // interval 1 initially on the right of interval 0
        if (fSpeed >= 0.0f) {
            return true;
        }
        fInvSpeed = 1.0f / fSpeed;
        fT = (fMax0 - fMin1) * fInvSpeed;
        if (fT > rfTFirst) {
            rfTFirst = fT;
        }
        if (rfTFirst > fTMax) {
            return true;
        }
        fT = (fMin0 - fMax1) * fInvSpeed;
        if (fT < rfTLast) {
            rfTLast = fT;
        }
        if (rfTFirst > rfTLast) {
            return true;
        }
    } else {  // overlapping
        if (fSpeed > 0.0f) {
            fT = (fMax0 - fMin1) / fSpeed;
            if (fT < rfTLast) {
                rfTLast = fT;
            }
            if (rfTFirst > rfTLast) {
                return true;
            }
        } else if (fSpeed < 0.0f) {
            fT = (fMin0 - fMax1) / fSpeed;
            if (fT < rfTLast) {
                rfTLast = fT;
            }
            if (rfTFirst > rfTLast) {
                return true;
            }
        }
    }
    return false;
}

// FindContactSet of the original (inlined into the moving triangle / box test): the contact set from the projection maps
static inline __attribute__((always_inline)) void FindContactSetTriBox(const Wml::Vector3<float>* akV, const Wml::Box3<float>& rkBox,
    Wml::ContactSide eSide, const Wml::ContactConfig<float>& rkTriContact, const Wml::ContactConfig<float>& rkBoxContact,
    const Wml::Vector3<float>& rkTriVelocity, const Wml::Vector3<float>& rkBoxVelocity, float fTFirst, int& riQuantity,
    Wml::Vector3<float>* akP) {
        // triangle moved to its new position
        Wml::Vector3<float> akNewV[2] = {
            akV[0] + fTFirst * rkTriVelocity,
            akV[1] + fTFirst * rkTriVelocity
        };

        // box moved to its new position
        Wml::Box3<float> kNewBox;
        *(Wml::Vector3<float>*)fn_80007600((void*)&kNewBox) = BoxCenter(rkBox) + fTFirst * rkBoxVelocity;
        for (int i = 0; i < 3; i++) {
            kNewBox.Axis(i) = rkBox.Axis(i);
            kNewBox.Extent(i) = rkBox.Extent(i);
        }

        if (eSide == Wml::LEFT) {
            // box on the left of the triangle
            if (rkTriContact.m_kMap == Wml::m12 || rkTriContact.m_kMap == Wml::m111) {
                riQuantity = 1;
                akP[0] = akNewV[rkTriContact.m_aiIndex[0]];
            } else if (rkBoxContact.m_kMap == Wml::m1_1) {
                riQuantity = 1;
                akP[0] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[7], kNewBox);
            } else if (rkTriContact.m_kMap == Wml::m21) {
                if (rkBoxContact.m_kMap == Wml::m2_2) {
                    // box edge - triangle edge
                    Wml::Vector3<float> akTriSeg[2], akBoxSeg[2];
                    akTriSeg[0] = akNewV[rkTriContact.m_aiIndex[0]];
                    akTriSeg[1] = akNewV[rkTriContact.m_aiIndex[1]];
                    akBoxSeg[0] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[6], kNewBox);
                    akBoxSeg[1] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[7], kNewBox);
                    Wml::FindContactSetLinLin<float>(akTriSeg, akBoxSeg, riQuantity, akP);
                } else {
                    // box face - triangle edge
                    Wml::Vector3<float> akTriSeg[2], akBoxFace[4];
                    akTriSeg[0] = akNewV[rkTriContact.m_aiIndex[0]];
                    akTriSeg[1] = akNewV[rkTriContact.m_aiIndex[1]];
                    akBoxFace[0] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[4], kNewBox);
                    akBoxFace[1] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[5], kNewBox);
                    akBoxFace[2] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[6], kNewBox);
                    akBoxFace[3] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[7], kNewBox);
                    Wml::FindContactSetCoplanarLineRect<float>(akTriSeg, akBoxFace, riQuantity, akP);
                }
            } else {
                if (rkBoxContact.m_kMap == Wml::m2_2) {
                    // box edge - triangle face
                    Wml::Vector3<float> akBoxSeg[2];
                    akBoxSeg[0] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[6], kNewBox);
                    akBoxSeg[1] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[7], kNewBox);
                    Wml::FindContactSetColinearLineTri<float>(akBoxSeg, akNewV, riQuantity, akP);
                } else {
                    // box face - triangle face
                    Wml::Vector3<float> akBoxFace[4];
                    akBoxFace[0] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[4], kNewBox);
                    akBoxFace[1] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[5], kNewBox);
                    akBoxFace[2] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[6], kNewBox);
                    akBoxFace[3] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[7], kNewBox);
                    FindContactSetCoplanarTriRect<float>(akNewV, akBoxFace, riQuantity, akP);
                }
            }
        } else {
            // box on the right of the triangle
            if (rkTriContact.m_kMap == Wml::m111 || rkTriContact.m_kMap == Wml::m21) {
                riQuantity = 1;
                akP[0] = akNewV[rkTriContact.m_aiIndex[2]];
            } else if (rkBoxContact.m_kMap == Wml::m1_1) {
                riQuantity = 1;
                akP[0] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[0], kNewBox);
            } else if (rkTriContact.m_kMap == Wml::m12) {
                if (rkBoxContact.m_kMap == Wml::m2_2) {
                    // box edge - triangle edge
                    Wml::Vector3<float> akTriSeg[2], akBoxSeg[2];
                    akTriSeg[0] = akNewV[rkTriContact.m_aiIndex[1]];
                    akTriSeg[1] = akNewV[rkTriContact.m_aiIndex[2]];
                    akBoxSeg[0] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[0], kNewBox);
                    akBoxSeg[1] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[1], kNewBox);
                    Wml::FindContactSetLinLin<float>(akTriSeg, akBoxSeg, riQuantity, akP);
                } else {
                    // box face - triangle edge (only 3 face corners are filled)
                    Wml::Vector3<float> akTriSeg[2], akBoxFace[4];
                    akTriSeg[0] = akNewV[rkTriContact.m_aiIndex[1]];
                    akTriSeg[1] = akNewV[rkTriContact.m_aiIndex[2]];
                    akBoxFace[0] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[0], kNewBox);
                    akBoxFace[1] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[1], kNewBox);
                    akBoxFace[2] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[2], kNewBox);
                    Wml::FindContactSetCoplanarLineRect<float>(akTriSeg, akBoxFace, riQuantity, akP);
                }
            } else {
                if (rkBoxContact.m_kMap == Wml::m2_2) {
                    // box edge - triangle face
                    Wml::Vector3<float> akBoxSeg[2];
                    akBoxSeg[0] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[0], kNewBox);
                    akBoxSeg[1] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[1], kNewBox);
                    Wml::FindContactSetColinearLineTri<float>(akBoxSeg, akNewV, riQuantity, akP);
                } else {
                    // box face - triangle face
                    Wml::Vector3<float> akBoxFace[4];
                    akBoxFace[0] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[0], kNewBox);
                    akBoxFace[1] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[1], kNewBox);
                    akBoxFace[2] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[2], kNewBox);
                    akBoxFace[3] = Wml::GetPoint<float>(rkBoxContact.m_aiIndex[3], kNewBox);
                    FindContactSetCoplanarTriRect<float>(akNewV, akBoxFace, riQuantity, akP);
                }
            }
        }
}

// 8000C210: moving triangle against moving box, first contact time and contact set. Separating axes: the triangle
// normal, the 3 box axes (remembering a box axis parallel to the normal), then either the 9 edge x axis products or,
// for a coplanar box axis, the 3 edge x normal products, and the 3 velocity x axis products; AxisFind keeps the
// configurations of the last axis that pushed rfTFirst. Then both shapes are moved to rfTFirst and the contact set
// is built from the projection maps (FindContactSet, inlined): a vertex, a box corner, edge-edge, edge-face,
// face-edge or face-face. Note: the moved triangle akNewV only has two vertices computed (index 2 reads past it),
// and the RIGHT edge-face case fills 3 of the 4 box face corners.
// FindContactSet is the always_inline helper FindContactSetTriBox above (its locals sit below the caller's). The pragma
// pair below only keeps the compiler from running out of inline budget: without it the Vector3 default constructors
// are called out of line (__ct__Q23Wml10Vector3<f>Fv) instead of fn_800111D0 directly.
#pragma push
#pragma always_inline on
template<> bool Wml::FindIntersection<float>(const Wml::Triangle3<float>& rkTri, const Wml::Vector3<float>& rkTriVelocity,
                                             const Wml::Box3<float>& rkBox, const Wml::Vector3<float>& rkBoxVelocity,
                                             float& rfTFirst, float fTMax, int& riQuantity, Wml::Vector3<float>* akP) {
    // triangle vertices
    Wml::Vector3<float> akV[3] = {
        TriOrigin(rkTri),
        TriOrigin(rkTri) + TriEdge0(rkTri),
        TriOrigin(rkTri) + TriEdge1(rkTri)
    };

    // velocity relative to the triangle
    Wml::Vector3<float> kVel = rkBoxVelocity - rkTriVelocity;

    rfTFirst = 0.0f;
    float fTLast = 3.40282205e38f;
    Wml::ContactSide eSide = Wml::NONE;
    Wml::ContactConfig<float> kTriContact, kBoxContact;

    // edges and normal
    Wml::Vector3<float> akE[3] = { akV[1] - akV[0], akV[2] - akV[1], akV[0] - akV[2] };
    Wml::Vector3<float> kN = akE[0].Cross(akE[1]);
    {
        Wml::ContactConfig<float> kBoxCfg, kTriCfg;
        Wml::GetTriConfiguration<float>(kN, akV, kTriCfg);
        Wml::GetBoxConfiguration<float>(kN, rkBox, kBoxCfg);
        if (!Wml::AxisFind<float>(kVel, kN, kTriCfg, kBoxCfg, eSide, kTriContact, kBoxContact, rfTFirst, fTLast, fTMax)) {
            return false;
        }
    }

    Wml::Vector3<float> kAxis;
    int iCoplanar = -1;  // box axis parallel to the triangle normal
    int i0, i1;
    for (i0 = 0; i0 < 3; i0++) {
        kAxis = rkBox.Axis(i0);
        Wml::ContactConfig<float> kBoxCfg, kTriCfg;
        Wml::GetTriConfiguration<float>(kAxis, akV, kTriCfg);
        Wml::GetBoxConfiguration<float>(kAxis, rkBox, kBoxCfg);
        if (!Wml::AxisFind<float>(kVel, kAxis, kTriCfg, kBoxCfg, eSide, kTriContact, kBoxContact, rfTFirst, fTLast, fTMax)) {
            return false;
        }
        // sin(angle(normal, axis)) < epsilon
        float fNdA = kN.Dot(kAxis);
        float fNdN = kN.SquaredLength();
        float fAdA = kAxis.SquaredLength();
        float fSin = Wml::Math<float>::Sqrt(Wml::Math<float>::FAbs(1.0f - fNdA * fNdA / (fNdN * fAdA)));
        if (fSin < 0.0000001f) {
            iCoplanar = i0;
        }
    }

    if (iCoplanar == -1) {
        // triangle edges x box axes
        for (i0 = 0; i0 < 3; i0++) {
            for (i1 = 0; i1 < 3; i1++) {
                kAxis = akE[i0].Cross(rkBox.Axis(i1));
                Wml::ContactConfig<float> kBoxCfg, kTriCfg;
                Wml::GetTriConfiguration<float>(kAxis, akV, kTriCfg);
                Wml::GetBoxConfiguration<float>(kAxis, rkBox, kBoxCfg);
                if (!Wml::AxisFind<float>(kVel, kAxis, kTriCfg, kBoxCfg, eSide, kTriContact, kBoxContact, rfTFirst, fTLast, fTMax)) {
                    return false;
                }
            }
        }
    } else {
        // triangle edges x the coplanar box axis (the normal)
        for (i0 = 0; i0 < 3; i0++) {
            kAxis = akE[i0].Cross(kN);
            Wml::ContactConfig<float> kBoxCfg, kTriCfg;
            Wml::GetTriConfiguration<float>(kAxis, akV, kTriCfg);
            Wml::GetBoxConfiguration<float>(kAxis, rkBox, kBoxCfg);
            if (!Wml::AxisFind<float>(kVel, kAxis, kTriCfg, kBoxCfg, eSide, kTriContact, kBoxContact, rfTFirst, fTLast, fTMax)) {
                return false;
            }
        }
    }

    // velocity x box axes
    for (i0 = 0; i0 < 3; i0++) {
        kAxis = kVel.Cross(rkBox.Axis(i0));
        Wml::ContactConfig<float> kBoxCfg, kTriCfg;
        Wml::GetTriConfiguration<float>(kAxis, akV, kTriCfg);
        Wml::GetBoxConfiguration<float>(kAxis, rkBox, kBoxCfg);
        if (!Wml::AxisFind<float>(kVel, kAxis, kTriCfg, kBoxCfg, eSide, kTriContact, kBoxContact, rfTFirst, fTLast, fTMax)) {
            return false;
        }
    }

    if (rfTFirst < 0.0f || eSide == Wml::NONE) {
        return false;
    }

    // contact set (FindContactSet, inlined)
    FindContactSetTriBox(akV, rkBox, eSide, kTriContact, kBoxContact, rkTriVelocity, rkBoxVelocity, rfTFirst, riQuantity, akP);
    return true;
}
#pragma pop

// 8000CE2C: coplanar triangle against rectangle contact set (the triangle is clipped by the four rectangle edge planes)
template<> void FindContactSetCoplanarTriRect<float>(const Wml::Vector3<float>* akTri, const Wml::Vector3<float>* akRect,
                                                     int& riQuantity, Wml::Vector3<float>* akContact) {
    riQuantity = 3;
    memcpy(akContact, akTri, 0x24);
    int iPrev = 3;
    for (int i = 0; i < 4; i++) {
        Wml::Vector3<float> kNormal(akRect[i] - akRect[iPrev]);
        float fConstant = kNormal.Dot(akRect[iPrev]);
        Wml::ClipConvexPolygonAgainstPlane<float>(kNormal, fConstant, riQuantity, akContact);
        iPrev = i;
    }
}

// 8000CED8: triangle against sphere (squared distance from the sphere center to the triangle against r*r)
template<> bool Wml::TestIntersection<float>(const Wml::Triangle3<float>& rkTri, const Wml::Sphere3<float>& rkSphere) {
    float fDist = Wml::SqrDistance<float>(SphCenter(rkSphere), rkTri, 0, 0);
    return fDist < SphRadius(rkSphere) * SphRadius(rkSphere);
}
