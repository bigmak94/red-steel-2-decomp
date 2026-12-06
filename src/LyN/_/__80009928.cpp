// Wild Magic capsule / sphere / triangle-box intersection tests (Wml::TestIntersection, Wml::FindIntersection,
// global Find, NoIntersect, Project*), 80009928-8000CF78 (packet D0536).
// Not written: 8000C210 FindIntersection(Triangle3, Vector3, Box3, Vector3, ...) (3100 bytes).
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
    const Vector3<Real>& Axis(int i) const;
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
extern "C" void* fn_80010B40(void* self);            // Ray3::Origin() const (this + 0)
extern "C" void* fn_80010B4C(void* self);            // Ray3::Direction() const (this + 0xC)
extern "C" void* fn_8000FA48(void* self);            // Line3::Origin() const (this + 0)
extern "C" void* fn_8000FA54(void* self);            // Line3::Direction() const (this + 0xC)

static inline const Wml::Vector3<float>& SegOrigin(const Wml::Segment3<float>& rkS) { return *(const Wml::Vector3<float>*)fn_80010B9C((void*)&rkS); }
static inline const Wml::Vector3<float>& SegDirection(const Wml::Segment3<float>& rkS) { return *(const Wml::Vector3<float>*)fn_80010BA8((void*)&rkS); }
static inline const Wml::Vector3<float>& RayOrigin(const Wml::Ray3<float>& rkR) { return *(const Wml::Vector3<float>*)fn_80010B40((void*)&rkR); }
static inline const Wml::Vector3<float>& RayDirection(const Wml::Ray3<float>& rkR) { return *(const Wml::Vector3<float>*)fn_80010B4C((void*)&rkR); }
static inline const Wml::Vector3<float>& LineOrigin(const Wml::Line3<float>& rkL) { return *(const Wml::Vector3<float>*)fn_8000FA48((void*)&rkL); }
static inline const Wml::Vector3<float>& LineDirection(const Wml::Line3<float>& rkL) { return *(const Wml::Vector3<float>*)fn_8000FA54((void*)&rkL); }
static inline const Wml::Vector3<float>& TriOrigin(const Wml::Triangle3<float>& rkT) { return *(const Wml::Vector3<float>*)fn_80010C4C((void*)&rkT); }
static inline const Wml::Vector3<float>& TriEdge0(const Wml::Triangle3<float>& rkT) { return *(const Wml::Vector3<float>*)fn_80010C58((void*)&rkT); }
static inline const Wml::Vector3<float>& TriEdge1(const Wml::Triangle3<float>& rkT) { return *(const Wml::Vector3<float>*)fn_80010C68((void*)&rkT); }
static inline const Wml::Vector3<float>& BoxCenter(const Wml::Box3<float>& rkB) { return *(const Wml::Vector3<float>*)fn_80007604((void*)&rkB); }
static inline const Wml::Vector3<float>& SphCenter(const Wml::Sphere3<float>& rkS) { return *(const Wml::Vector3<float>*)fn_80010BF4((void*)&rkS); }
static inline const float& SphRadius(const Wml::Sphere3<float>& rkS) { return *(const float*)fn_80010C00((void*)&rkS); }
extern "C" void* fn_80011254(void* self);            // Vector3 x (this + 0), out of line
extern "C" void* fn_80011260(void* self);            // Vector3 y (this + 4)
extern "C" void* fn_80011270(void* self);            // Vector3 z (this + 8)
extern "C" void* fn_80010B98(void* self);            // Segment3::Origin() (non-const, this + 0)
extern "C" void* fn_80010BA0(void* self);            // Segment3::Direction() (non-const, this + 0xC)
static inline float VecX(const Wml::Vector3<float>& v) { return *(float*)fn_80011254((void*)&v); }
static inline float VecY(const Wml::Vector3<float>& v) { return *(float*)fn_80011260((void*)&v); }
static inline float VecZ(const Wml::Vector3<float>& v) { return *(float*)fn_80011270((void*)&v); }

// 80009928: line against capsule (line is tested against the capsule's segment, then the squared distance against r*r)
// NONMATCHING: 99.4% register order of the radius reads (logic verified)
template<> bool Wml::TestIntersection<float>(const Wml::Line3<float>& rkLine, const Wml::Capsule3<float>& rkCap) {
    float fRadius;
    float fDist = Wml::SqrDistance<float>(rkLine, *(const Wml::Segment3<float>*)fn_8000792C((void*)&rkCap), 0, 0);
    fRadius = *(float*)fn_80007920((void*)&rkCap);
    return fDist <= *(float*)fn_80007920((void*)&rkCap) * fRadius;
}

// 800099D0: segment against capsule: Find() gives the parameters of the capsule-boundary crossings on the
// segment's line; keep the ones inside [0,1] as points origin + t * direction
// NONMATCHING: 89.5% (logic verified; the stack temporaries of the Vector operators differ)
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
// NONMATCHING: 57.2% logic follows the asm block by block (stack temporaries and accessor calls differ)
template<> int Find<float>(const Wml::Vector3<float>& rkP0, const Wml::Vector3<float>& rkP1,
                           const Wml::Capsule3<float>& rkCap, float* afT) {
    Wml::Vector3<float> kU, kV;
    Wml::Vector3<float> kW(SegDirection(rkCap));
    float fCapLen = kW.Normalize();
    Wml::Vector3<float>::GenerateOrthonormalBasis(kU, kV, kW, true);

    Wml::Vector3<float> kDl(kU.Dot(rkP1), kV.Dot(rkP1), kW.Dot(rkP1));
    float fDLen = kDl.Normalize();
    if (fDLen == 0.0f) {
        return 0;
    }
    float fInv = 1.0f / fDLen;

    Wml::Vector3<float> kDiff(rkP0 - SegOrigin(rkCap));
    Wml::Vector3<float> kP(kU.Dot(kDiff), kV.Dot(kDiff), kW.Dot(kDiff));
    float fR = *(float*)fn_80007920((void*)&rkCap);
    float fR2 = fR * fR;

    float pU = VecX(kP), pV = VecY(kP), pW = VecZ(kP);
    float dU = VecX(kDl), dV = VecY(kDl), dW = VecZ(kDl);

    if (Wml::Math<float>::FAbs(dW) >= 1.0f - 0.0000001f || fDLen < 0.0000001f) {
        // direction parallel to the capsule axis (or degenerate)
        float fDotCap = rkP1.Dot(SegDirection(rkCap));
        float f1 = (fR2 - pU * pU) - pV * pV;
        if (fDotCap < 0.0f && f1 >= 0.0f) {
            float fS = Wml::Math<float>::Sqrt(f1);
            afT[0] = fInv * (fS + pW);
            afT[1] = fInv * -(fS + (fCapLen - pW));
            return 2;
        }
        if (fDotCap <= 0.0f || f1 < 0.0f) {
            return 0;
        }
        float fS = Wml::Math<float>::Sqrt(f1);
        afT[0] = fInv * -(fS + pW);
        afT[1] = fInv * (fS + (fCapLen - pW));
        return 2;
    }

    float a = dU * dU + dV * dV;
    float dot2 = pU * dU + pV * dV;
    float c = (pU * pU + pV * pV) - fR2;
    float disc = dot2 * dot2 - a * c;
    if (disc < 0.0f) {
        return 0;
    }
    int iCount = 0;
    if (disc <= 0.0f) {
        float t = -dot2 / a;
        float z = t * dW + pW;
        if (0.0f <= z && z <= fCapLen) {
            afT[0] = t * fInv;
            return 1;
        }
    } else {
        float fSq = Wml::Math<float>::Sqrt(disc);
        float fInvA = 1.0f / a;
        float tA = fInvA * (-dot2 - fSq);
        float zA = tA * dW + pW;
        if (0.0f <= zA && zA <= fCapLen) {
            afT[iCount++] = tA * fInv;
        }
        float tB = fInvA * (-dot2 + fSq);
        float zB = tB * dW + pW;
        if (0.0f <= zB && zB <= fCapLen) {
            afT[iCount++] = tB * fInv;
        }
        if (iCount == 2) {
            return 2;
        }
    }

    // end sphere at the origin of the capsule (centre 0 on the axis)
    float dot3 = dot2 + pW * dW;
    float c3 = c + pW * pW;
    float disc3 = dot3 * dot3 - c3;
    if (disc3 > 0.0f) {
        float fSq = Wml::Math<float>::Sqrt(disc3);
        float tS0 = -dot3 - fSq;
        if (tS0 * dW + pW <= 0.0f) {
            afT[iCount++] = tS0 * fInv;
            if (iCount == 2) {
                return 2;
            }
        }
        float tS1 = -dot3 + fSq;
        if (tS1 * dW + pW <= 0.0f) {
            afT[iCount++] = tS1 * fInv;
            if (iCount == 2) {
                return 2;
            }
        }
    } else if (disc3 == 0.0f) {
        float t = -dot3;
        if (t * dW + pW <= 0.0f) {
            afT[iCount++] = t * fInv;
            if (iCount == 2) {
                return 2;
            }
        }
    }

    // end sphere at the far end of the capsule (centre capLen along the axis)
    float dot4 = dot3 - fCapLen * dW;
    float c4 = c3 + fCapLen * (fCapLen - 2.0f * pW);
    float disc4 = dot4 * dot4 - c4;
    if (disc4 > 0.0f) {
        float fSq = Wml::Math<float>::Sqrt(disc4);
        float tT0 = -dot4 - fSq;
        if (tT0 * dW + pW >= fCapLen) {
            afT[iCount++] = tT0 * fInv;
            if (iCount == 2) {
                return 2;
            }
        }
        float tT1 = -dot4 + fSq;
        if (tT1 * dW + pW >= fCapLen) {
            afT[iCount++] = tT1 * fInv;
            if (iCount == 2) {
                return 2;
            }
        }
    } else if (disc4 == 0.0f) {
        float t = -dot4;
        if (t * dW + pW >= fCapLen) {
            afT[iCount++] = t * fInv;
            if (iCount == 2) {
                return 2;
            }
        }
    }
    return iCount;
}

// 8000A2C8: ray against capsule (only the non-negative crossings are kept)
// NONMATCHING: 88.0% (logic verified; see the segment version for the stack temporaries)
template<> bool Wml::FindIntersection<float>(const Wml::Ray3<float>& rkRay, const Wml::Capsule3<float>& rkCap,
                                             int& riQuantity, Wml::Vector3<float>* akPoint, float* afT) {
    riQuantity = Find<float>(RayOrigin(rkRay), RayDirection(rkRay), rkCap, afT);
    int iQuantity = 0;
    for (int i = 0; i < riQuantity; i++) {
        if (0.0f <= afT[i]) {
            akPoint[iQuantity++] = RayOrigin(rkRay) + afT[i] * RayDirection(rkRay);
        }
    }
    riQuantity = iQuantity;
    return iQuantity > 0;
}

// 8000A3D0: line against capsule (every crossing is kept, the quantity is returned as a bool)
// NONMATCHING: 86.3% (logic verified; see the segment version for the stack temporaries)
template<> bool Wml::FindIntersection<float>(const Wml::Line3<float>& rkLine, const Wml::Capsule3<float>& rkCap,
                                             int& riQuantity, Wml::Vector3<float>* akPoint, float* afT) {
    riQuantity = Find<float>(LineOrigin(rkLine), LineDirection(rkLine), rkCap, afT);
    for (int i = 0; i < riQuantity; i++) {
        akPoint[i] = LineOrigin(rkLine) + afT[i] * LineDirection(rkLine);
    }
    return riQuantity > 0;
}

// 8000A4A4: segment against sphere (squared distance from the sphere center to the segment against r*r)
// NONMATCHING: 99.4% register order of the radius reads (logic verified)
template<> bool Wml::TestIntersection<float>(const Wml::Segment3<float>& rkSeg, const Wml::Sphere3<float>& rkSphere) {
    float fDist = Wml::SqrDistance<float>(SphCenter(rkSphere), rkSeg, 0);
    float fRadius = SphRadius(rkSphere);
    return fDist <= SphRadius(rkSphere) * fRadius;
}

// 8000A544: ray against sphere
// NONMATCHING: 99.4% register order of the radius reads (logic verified)
template<> bool Wml::TestIntersection<float>(const Wml::Ray3<float>& rkRay, const Wml::Sphere3<float>& rkSphere) {
    float fDist = Wml::SqrDistance<float>(SphCenter(rkSphere), rkRay, 0);
    float fRadius = SphRadius(rkSphere);
    return fDist <= SphRadius(rkSphere) * fRadius;
}

// 8000A5E4: line against sphere
// NONMATCHING: 99.4% register order of the radius reads (logic verified)
template<> bool Wml::TestIntersection<float>(const Wml::Line3<float>& rkLine, const Wml::Sphere3<float>& rkSphere) {
    float fDist = Wml::SqrDistance<float>(SphCenter(rkSphere), rkLine, 0);
    float fRadius = SphRadius(rkSphere);
    return fDist <= SphRadius(rkSphere) * fRadius;
}

// 8000A684: segment against sphere (quadratic in the segment parameter; 0, 1 or 2 hits, the hits outside [0,1] dropped)
// NONMATCHING: 84.3% register order of the discriminant terms (logic verified)
template<> bool Wml::FindIntersection<float>(const Wml::Segment3<float>& rkSeg, const Wml::Sphere3<float>& rkSphere,
                                             int& riQuantity, Wml::Vector3<float>* akPoint) {
    Wml::Vector3<float> kDiff(SegOrigin(rkSeg) - SphCenter(rkSphere));
    float fA2 = SegDirection(rkSeg).SquaredLength();
    float fA1 = kDiff.Dot(SegDirection(rkSeg));
    float fSqrLen = kDiff.SquaredLength();
    float fRadius = SphRadius(rkSphere);
    float fA0 = fSqrLen - SphRadius(rkSphere) * fRadius;
    float fDiscr = fA1 * fA1 - fA2 * fA0;
    if (fDiscr < 0.0f) {
        riQuantity = 0;
        return false;
    }
    if (fDiscr > 0.0f) {
        float fRoot = Wml::Math<float>::Sqrt(fDiscr);
        float fInvA2 = 1.0f / fA2;
        float fT0 = (-fA1 - fRoot) * fInvA2;
        float fT1 = (-fA1 + fRoot) * fInvA2;
        if (fT0 > 1.0f || fT1 < 0.0f) {
            riQuantity = 0;
            return false;
        }
        if (0.0f <= fT0) {
            if (fT1 > 1.0f) {
                riQuantity = 1;
                akPoint[0] = SegOrigin(rkSeg) + fT0 * SegDirection(rkSeg);
            } else {
                riQuantity = 2;
                akPoint[0] = SegOrigin(rkSeg) + fT0 * SegDirection(rkSeg);
                akPoint[1] = SegOrigin(rkSeg) + fT1 * SegDirection(rkSeg);
            }
        } else {
            riQuantity = 1;
            akPoint[0] = SegOrigin(rkSeg) + fT1 * SegDirection(rkSeg);
        }
        return true;
    }
    float fT = -fA1 / fA2;
    if (0.0f <= fT && fT <= 1.0f) {
        riQuantity = 1;
        akPoint[0] = SegOrigin(rkSeg) + fT * SegDirection(rkSeg);
        return true;
    }
    riQuantity = 0;
    return false;
}

// 8000A9B8: ray against sphere (the hits with a negative parameter are dropped)
// NONMATCHING: 77.3% (logic verified; the stack temporaries and the register order differ)
template<> bool Wml::FindIntersection<float>(const Wml::Ray3<float>& rkRay, const Wml::Sphere3<float>& rkSphere,
                                             int& riQuantity, Wml::Vector3<float>* akPoint) {
    Wml::Vector3<float> kDiff(RayOrigin(rkRay) - SphCenter(rkSphere));
    float fA2 = RayDirection(rkRay).SquaredLength();
    float fA1 = kDiff.Dot(RayDirection(rkRay));
    float fSqrLen = kDiff.SquaredLength();
    float fRadius = SphRadius(rkSphere);
    float fA0 = fSqrLen - SphRadius(rkSphere) * fRadius;
    float fDiscr = fA1 * fA1 - fA2 * fA0;
    if (fDiscr < 0.0f) {
        riQuantity = 0;
        return false;
    }
    if (fDiscr > 0.0f) {
        float fRoot = Wml::Math<float>::Sqrt(fDiscr);
        float fInvA2 = 1.0f / fA2;
        float fT0 = (-fA1 - fRoot) * fInvA2;
        float fT1 = (-fA1 + fRoot) * fInvA2;
        if (fT1 < 0.0f) {
            riQuantity = 0;
            return false;
        }
        if (0.0f <= fT0) {
            riQuantity = 2;
            akPoint[0] = RayOrigin(rkRay) + fT0 * RayDirection(rkRay);
            akPoint[1] = RayOrigin(rkRay) + fT1 * RayDirection(rkRay);
        } else {
            riQuantity = 1;
            akPoint[0] = RayOrigin(rkRay) + fT1 * RayDirection(rkRay);
        }
        return true;
    }
    float fT = -fA1 / fA2;
    if (0.0f <= fT) {
        riQuantity = 1;
        akPoint[0] = RayOrigin(rkRay) + fT * RayDirection(rkRay);
        return true;
    }
    riQuantity = 0;
    return false;
}

// 8000AC84: line against sphere (both roots kept, the tangent case gives one point)
// NONMATCHING: 86.3% (logic verified; the stack temporaries and the register order differ)
template<> bool Wml::FindIntersection<float>(const Wml::Line3<float>& rkLine, const Wml::Sphere3<float>& rkSphere,
                                             int& riQuantity, Wml::Vector3<float>* akPoint) {
    Wml::Vector3<float> kDiff(LineOrigin(rkLine) - SphCenter(rkSphere));
    float fA2 = LineDirection(rkLine).SquaredLength();
    float fA1 = kDiff.Dot(LineDirection(rkLine));
    float fSqrLen = kDiff.SquaredLength();
    float fRadius = SphRadius(rkSphere);
    float fA0 = fSqrLen - SphRadius(rkSphere) * fRadius;
    float fDiscr = fA1 * fA1 - fA2 * fA0;
    if (fDiscr < 0.0f) {
        riQuantity = 0;
        return false;
    }
    if (fDiscr > 0.0f) {
        float fRoot = Wml::Math<float>::Sqrt(fDiscr);
        float fInvA2 = 1.0f / fA2;
        float fT0 = (-fA1 - fRoot) * fInvA2;
        float fT1 = (-fA1 + fRoot) * fInvA2;
        riQuantity = 2;
        akPoint[0] = LineOrigin(rkLine) + fT0 * LineDirection(rkLine);
        akPoint[1] = LineOrigin(rkLine) + fT1 * LineDirection(rkLine);
        return true;
    }
    float fT = -fA1 / fA2;
    riQuantity = 1;
    akPoint[0] = LineOrigin(rkLine) + fT * LineDirection(rkLine);
    return true;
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

// 8000AF8C: segment against moving sphere. Static test first (sphere against the segment, result -1 and a
// midpoint or projected point); else the segment is swept against the capsule (segment origin/direction, radius r)
// by the relative velocity; the first contact time gives the sphere and segment positions and the contact point.
// fTMax is unused by the target. NONMATCHING: 80.8% logic follows the asm (stack temporaries differ)
template<> bool Wml::FindIntersection<float>(const Wml::Segment3<float>& rkSeg, const Wml::Vector3<float>& rkSegVel,
                                             const Wml::Sphere3<float>& rkSphere, const Wml::Vector3<float>& rkSphereVel,
                                             float& rfTFirst, float fTMax, int& riQuantity, Wml::Vector3<float>* akPoint,
                                             const Wml::Vector3<float>& rkNormal) {
    Wml::Vector3<float> kDiff(SegOrigin(rkSeg) - SphCenter(rkSphere));
    float fA = SegDirection(rkSeg).SquaredLength();
    float fB = kDiff.Dot(SegDirection(rkSeg));
    float fC = kDiff.SquaredLength();
    float fR = SphRadius(rkSphere);
    float fDiscr = fB * fB - fA * (fC - fR * fR);

    bool bStatic = false;
    if (fDiscr >= 0.0f) {
        if (fDiscr > 0.0f) {
            float fSq = Wml::Math<float>::Sqrt(fDiscr);
            float fInvA = 1.0f / fA;
            float fT0 = fInvA * (-fB - fSq);
            float fT1 = fInvA * (-fB + fSq);
            if (!(fT0 > 1.0f) && !(fT1 < 0.0f)) {
                if (fT0 >= 0.0f) {
                    if (fT1 > 1.0f) {
                        Wml::ProjectSphereCenterOverSegment<float>(rkSeg, rkSphere, *akPoint);
                    } else {
                        Wml::Vector3<float> kP0(SegOrigin(rkSeg) + fT0 * SegDirection(rkSeg));
                        Wml::Vector3<float> kP1(SegOrigin(rkSeg) + fT1 * SegDirection(rkSeg));
                        Wml::Vector3<float> kSum(kP0 + kP1);
                        *akPoint = kSum / 2.0f;
                    }
                } else {
                    Wml::ProjectSphereCenterOverSegment<float>(rkSeg, rkSphere, *akPoint);
                }
                bStatic = true;
            }
        } else {
            float fT = -fB / fA;
            if (0.0f <= fT && fT <= 1.0f) {
                *akPoint = SegOrigin(rkSeg) + fT * SegDirection(rkSeg);
                bStatic = true;
            }
        }
    }
    if (bStatic) {
        rfTFirst = -1.0f;
        riQuantity = 0x29b;
        return true;
    }

    // moving sphere: the segment (origin, direction) as a capsule of radius r, against the sphere centre path
    Wml::Capsule3<float> kCapsule;
    *(Wml::Vector3<float>*)fn_80007908((void*)&kCapsule) = SegOrigin(rkSeg);
    *(Wml::Vector3<float>*)fn_80007910((void*)&kCapsule) = SegDirection(rkSeg);
    *(float*)fn_80007918((void*)&kCapsule) = SphRadius(rkSphere);

    Wml::Segment3<float> kSeg;
    *(Wml::Vector3<float>*)fn_80010B98((void*)&kSeg) = SphCenter(rkSphere);
    *(Wml::Vector3<float>*)fn_80010BA0((void*)&kSeg) = rkSphereVel - rkSegVel;

    float afT[2];
    if (!Wml::FindIntersection<float>(kSeg, kCapsule, riQuantity, akPoint, afT)) {
        return false;
    }
    if (riQuantity == 1) {
        rfTFirst = afT[0];
    } else {
        rfTFirst = (afT[0] < afT[1]) ? afT[0] : afT[1];
    }

    Wml::Vector3<float> kCenter(SphCenter(rkSphere) + rfTFirst * rkSphereVel);
    Wml::Vector3<float> kSegPos(SegOrigin(rkSeg) + rfTFirst * rkSegVel);
    float fDS = SegDirection(rkSeg).Dot(kSegPos);
    float fD2 = SegDirection(rkSeg).SquaredLength();
    float fDC = SegDirection(rkSeg).Dot(kCenter);
    if (fDC < fDS) {
        *akPoint = kSegPos;
    } else if (fDC > fDS + fD2) {
        *akPoint = kSegPos + SegDirection(rkSeg);
    } else {
        float fDen = (fDS + fD2) - fDS;
        float fS = (fDC - fDS) / fDen;
        *akPoint = kSegPos + fS * SegDirection(rkSeg);
    }

    Wml::Vector3<float> kOrigin(SegOrigin(rkSeg));
    Wml::Vector3<float> kEnd(kOrigin + SegDirection(rkSeg));
    Wml::Vector3<float> kSphC(SphCenter(rkSphere));
    Wml::Vector3<float> kN(rkNormal);
    kN.Normalize();
    if (VecZ(kN) < -0.9f) {
        Wml::Vector3<float> kA(kOrigin - kSphC);
        Wml::Vector3<float> kB(kEnd - kSphC);
        riQuantity = 0x29b;
        return true;
    }
    riQuantity = 1;
    return true;
}

// 8000B5A4: projection of the sphere center onto the segment, parameter clamped to [0,1]
// NONMATCHING: 89.8% operand order of the difference (logic verified)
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
// NONMATCHING: 62.1% (logic verified; the local vertex / edge temporaries are built differently)
template<> bool Wml::TestIntersection<float>(const Wml::Triangle3<float>& rkTri, const Wml::Box3<float>& rkBox) {
    Wml::Vector<3, float> akVertex[3];
    akVertex[0] = TriOrigin(rkTri);
    akVertex[1] = TriOrigin(rkTri) + TriEdge0(rkTri);
    akVertex[2] = TriOrigin(rkTri) + TriEdge1(rkTri);
    const Wml::Vector3<float>* akV = (const Wml::Vector3<float>*)akVertex;

    Wml::Vector<3, float> akEdge[3];
    akEdge[0] = akVertex[1] - akVertex[0];
    akEdge[1] = akVertex[2] - akVertex[0];
    akEdge[2] = akEdge[1] - akEdge[0];
    const Wml::Vector3<float>* akE = (const Wml::Vector3<float>*)akEdge;

    Wml::Vector3<float> kNormal(akE[0].Cross(akE[1]));
    float fMin = kNormal.Dot(akV[0]);
    float fMax = fMin;
    float fBoxMin, fBoxMax;
    ProjectBox<float>(kNormal, rkBox, fBoxMin, fBoxMax);
    if (fBoxMax < fMin || fMax < fBoxMin) {
        return false;
    }
    for (int i = 0; i < 3; i++) {
        Wml::Vector3<float> kAxis(rkBox.Axis(i));
        ProjectTriangle<float>(kAxis, akV, fMin, fMax);
        float fCenter = kAxis.Dot(BoxCenter(rkBox));
        fBoxMin = fCenter - rkBox.Extent(i);
        fBoxMax = fCenter + rkBox.Extent(i);
        if (fBoxMax < fMin || fMax < fBoxMin) {
            return false;
        }
    }
    for (int iEdge = 0; iEdge < 3; iEdge++) {
        for (int iAxis = 0; iAxis < 3; iAxis++) {
            Wml::Vector3<float> kCross(akE[iEdge].Cross(rkBox.Axis(iAxis)));
            ProjectTriangle<float>(kCross, akV, fMin, fMax);
            ProjectBox<float>(kCross, rkBox, fBoxMin, fBoxMax);
            if (fBoxMax < fMin || fMax < fBoxMin) {
                return false;
            }
        }
    }
    return true;
}

// 8000B994: projection of a triangle onto an axis (min and max of the three vertex dot products)
// NONMATCHING: 99.1% (logic verified)
template<> void ProjectTriangle<float>(const Wml::Vector3<float>& rkV, const Wml::Vector3<float>* akTri, float& rfMin, float& rfMax) {
    float fDot = rkV.Dot(akTri[0]);
    rfMin = fDot;
    rfMax = fDot;
    fDot = rkV.Dot(akTri[1]);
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
// NONMATCHING: 97.6% (logic verified; the fused multiply-adds reproduce the target)
template<> void ProjectBox<float>(const Wml::Vector3<float>& rkV, const Wml::Box3<float>& rkBox, float& rfMin, float& rfMax) {
    float fCenter = rkV.Dot(BoxCenter(rkBox));
    float fAbs1 = Wml::Math<float>::FAbs(rkV.Dot(rkBox.Axis(1)));
    float fTerm1 = rkBox.Extent(1) * fAbs1;
    float fAbs0 = Wml::Math<float>::FAbs(rkV.Dot(rkBox.Axis(0)));
    float fTerm0 = rkBox.Extent(0) * fAbs0 + fTerm1;
    float fAbs2 = Wml::Math<float>::FAbs(rkV.Dot(rkBox.Axis(2)));
    float fRadius = rkBox.Extent(2) * fAbs2 + fTerm0;
    rfMin = fCenter - fRadius;
    rfMax = fCenter + fRadius;
}

// 8000BB7C: triangle against box contact set: the triangle clipped by the six box face planes
// NONMATCHING: 99.7% (logic verified; the contact vertices are stored through temporaries in the target)
template<> bool Wml::FindIntersection<float>(const Wml::Triangle3<float>& rkTri, const Wml::Box3<float>& rkBox,
                                             int& riQuantity, Wml::Vector3<float>* akContact) {
    riQuantity = 3;
    akContact[0] = TriOrigin(rkTri);
    akContact[1] = TriOrigin(rkTri) + TriEdge0(rkTri);
    akContact[2] = TriOrigin(rkTri) + TriEdge1(rkTri);
    for (int s = -1; s <= 1; s += 2) {
        for (int i = 0; i < 3; i++) {
            Wml::Vector3<float> kNormal((float)s * rkBox.Axis(i));
            float fExtent = rkBox.Extent(i);
            float fConstant = kNormal.Dot(BoxCenter(rkBox)) - fExtent;
            Wml::ClipConvexPolygonAgainstPlane<float>(kNormal, fConstant, riQuantity, akContact);
        }
    }
    return riQuantity > 0;
}

// 8000BD00: moving triangle against moving box: the 13-axis separating test with the relative velocity,
// each axis swept with NoIntersect over [0, fTMax]; rfTFirst / rfTLast bound the contact times
// NONMATCHING: 65.9% (logic verified; the local vertex / edge temporaries are built differently)
template<> bool Wml::TestIntersection<float>(const Wml::Triangle3<float>& rkTri, const Wml::Vector3<float>& rkTriVel,
                                             const Wml::Box3<float>& rkBox, const Wml::Vector3<float>& rkBoxVel,
                                             float fTMax, float& rfTFirst, float& rfTLast) {
    Wml::Vector<3, float> akVertex[3];
    akVertex[0] = TriOrigin(rkTri);
    akVertex[1] = TriOrigin(rkTri) + TriEdge0(rkTri);
    akVertex[2] = TriOrigin(rkTri) + TriEdge1(rkTri);
    const Wml::Vector3<float>* akV = (const Wml::Vector3<float>*)akVertex;

    Wml::Vector<3, float> akEdge[3];
    akEdge[0] = akVertex[1] - akVertex[0];
    akEdge[1] = akVertex[2] - akVertex[0];
    akEdge[2] = akEdge[1] - akEdge[0];
    const Wml::Vector3<float>* akE = (const Wml::Vector3<float>*)akEdge;

    Wml::Vector3<float> kRelVel(rkBoxVel - rkTriVel);
    rfTFirst = 0.0f;
    rfTLast = 3.40282205e38f;

    Wml::Vector3<float> kNormal(akE[0].Cross(akE[1]));
    float fMin = kNormal.Dot(akV[0]);
    float fMax = fMin;
    float fBoxMin, fBoxMax;
    ProjectBox<float>(kNormal, rkBox, fBoxMin, fBoxMax);
    if (NoIntersect<float>(fTMax, kNormal.Dot(kRelVel), fMin, fMax, fBoxMin, fBoxMax, rfTFirst, rfTLast)) {
        return false;
    }
    for (int i = 0; i < 3; i++) {
        Wml::Vector3<float> kAxis(rkBox.Axis(i));
        ProjectTriangle<float>(kAxis, akV, fMin, fMax);
        float fCenter = kAxis.Dot(BoxCenter(rkBox));
        fBoxMin = fCenter - rkBox.Extent(i);
        fBoxMax = fCenter + rkBox.Extent(i);
        if (NoIntersect<float>(fTMax, kAxis.Dot(kRelVel), fMin, fMax, fBoxMin, fBoxMax, rfTFirst, rfTLast)) {
            return false;
        }
    }
    for (int iEdge = 0; iEdge < 3; iEdge++) {
        for (int iAxis = 0; iAxis < 3; iAxis++) {
            Wml::Vector3<float> kCross(akE[iEdge].Cross(rkBox.Axis(iAxis)));
            ProjectTriangle<float>(kCross, akV, fMin, fMax);
            ProjectBox<float>(kCross, rkBox, fBoxMin, fBoxMax);
            if (NoIntersect<float>(fTMax, kCross.Dot(kRelVel), fMin, fMax, fBoxMin, fBoxMax, rfTFirst, rfTLast)) {
                return false;
            }
        }
    }
    return true;
}

// 8000C090: 1D sweep of two moving intervals along an axis (velocity sign selects the entry/exit ends);
// returns true when the intervals never overlap for times in [0, fTMax], else narrows [rfTFirst, rfTLast]
// NONMATCHING: 88.6% (logic verified; the register order of the interval differences differs)
template<> bool NoIntersect<float>(float fTMax, float fVelocity, float fC, float fD, float fE, float fG, float& rfTFirst, float& rfTLast) {
    if (fG < fC) {
        if (fVelocity <= 0.0f) {
            return true;
        }
        float fInv = 1.0f / fVelocity;
        float fT = (fC - fG) * fInv;
        if (fT > rfTFirst) {
            rfTFirst = fT;
        }
        if (rfTFirst > fTMax) {
            return true;
        }
        fT = (fD - fE) * fInv;
        if (fT < rfTLast) {
            rfTLast = fT;
        }
        return rfTFirst > rfTLast;
    }
    if (fD < fE) {
        if (fVelocity >= 0.0f) {
            return true;
        }
        float fInv = 1.0f / fVelocity;
        float fT = (fD - fE) * fInv;
        if (fT > rfTFirst) {
            rfTFirst = fT;
        }
        if (rfTFirst > fTMax) {
            return true;
        }
        fT = (fC - fG) * fInv;
        if (fT < rfTLast) {
            rfTLast = fT;
        }
        return rfTFirst > rfTLast;
    }
    if (fVelocity > 0.0f) {
        float fT = (fD - fE) / fVelocity;
        if (fT < rfTLast) {
            rfTLast = fT;
        }
        return rfTFirst > rfTLast;
    }
    if (fVelocity == 0.0f) {
        return false;
    }
    float fT = (fC - fG) / fVelocity;
    if (fT < rfTLast) {
        rfTLast = fT;
    }
    return rfTFirst > rfTLast;
}

// 8000C210: FindIntersection(Triangle3, Vector3, Box3, Vector3, ...) not written yet (3100 bytes)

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
// NONMATCHING: 99.4% register order of the radius reads (logic verified)
template<> bool Wml::TestIntersection<float>(const Wml::Triangle3<float>& rkTri, const Wml::Sphere3<float>& rkSphere) {
    float fDist = Wml::SqrDistance<float>(SphCenter(rkSphere), rkTri, 0, 0);
    float fRadius = SphRadius(rkSphere);
    return fDist < SphRadius(rkSphere) * fRadius;
}
