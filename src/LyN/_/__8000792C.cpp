// Wild Magic distance queries and capsule tests (Wml::SqrDistance / Distance overloads of float, TestIntersection),
// 8000792C-80009928 (packet D0530). Bodies follow Wild Magic 2 (WmlDistLin3Lin3, WmlDistVec3Lin3,
// WmlDistVec3Tri3, WmlIntrLin3Cap3) verbatim; every function matches. Line3 / Ray3 / Segment3 / Vector3 accessors are unnamed (fn_ names).
#include "LyN/lyn.h"

namespace Wml {

template<int N, class Real> class Vector {
public:
    Real Dot(const Vector& rkV) const;
    Real SquaredLength() const;
    Vector operator-(const Vector& rkV) const;
    Vector& operator-=(const Vector& rkV);
    Real m_afTuple[N];
};

template<int N, class Real> Vector<N, Real> operator*(Real fScalar, const Vector<N, Real>& rkV);

template<class Real> class Vector3 : public Vector<3, Real> {
public:
    Vector3(const Vector<3, Real>& rkV);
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
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kDirection;
};

template<class Real> class Triangle3 {
public:
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kEdge0;
    Vector3<Real> m_kEdge1;
};

template<class Real> class Capsule3 : public Segment3<Real> {
public:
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
template<class Real> Real SqrDistance(const Line3<Real>& rkL0, const Line3<Real>& rkL1, Real* pf0, Real* pf1);
template<class Real> Real SqrDistance(const Line3<Real>& rkL, const Ray3<Real>& rkR, Real* pf0, Real* pf1);
template<class Real> Real SqrDistance(const Line3<Real>& rkL, const Segment3<Real>& rkS, Real* pf0, Real* pf1);
template<class Real> Real SqrDistance(const Ray3<Real>& rkR0, const Ray3<Real>& rkR1, Real* pf0, Real* pf1);
template<class Real> Real SqrDistance(const Ray3<Real>& rkR, const Segment3<Real>& rkS, Real* pf0, Real* pf1);
template<class Real> Real SqrDistance(const Segment3<Real>& rkS0, const Segment3<Real>& rkS1, Real* pf0, Real* pf1);
template<class Real> Real Distance(const Line3<Real>& rkL0, const Line3<Real>& rkL1, Real* pf0, Real* pf1);
template<class Real> Real Distance(const Line3<Real>& rkL, const Ray3<Real>& rkR, Real* pf0, Real* pf1);
template<class Real> Real Distance(const Line3<Real>& rkL, const Segment3<Real>& rkS, Real* pf0, Real* pf1);
template<class Real> Real Distance(const Ray3<Real>& rkR0, const Ray3<Real>& rkR1, Real* pf0, Real* pf1);
template<class Real> Real Distance(const Ray3<Real>& rkR, const Segment3<Real>& rkS, Real* pf0, Real* pf1);
template<class Real> Real Distance(const Segment3<Real>& rkS0, const Segment3<Real>& rkS1, Real* pf0, Real* pf1);
template<class Real> bool TestIntersection(const Segment3<Real>& rkSeg, const Capsule3<Real>& rkCap);
template<class Real> bool TestIntersection(const Ray3<Real>& rkRay, const Capsule3<Real>& rkCap);

}  // namespace Wml

extern "C" void* fn_8000792C(void* self);   // Capsule3::Segment() const (this + 0), defined at the end of this file
extern "C" void* fn_8000FA48(void* self);   // Line3::Origin() const (this + 0)
extern "C" void* fn_8000FA54(void* self);   // Line3::Direction() const (this + 0xC)
extern "C" void* fn_80010B40(void* self);   // Ray3::Origin() const (this + 0)
extern "C" void* fn_80010B4C(void* self);   // Ray3::Direction() const (this + 0xC)
extern "C" void* fn_80010B9C(void* self);   // Segment3::Origin() const (this + 0)
extern "C" void* fn_80010BA8(void* self);   // Segment3::Direction() const (this + 0xC)
extern "C" void* fn_80007920(void* self);   // Capsule3::Radius() (this + 0x18)
extern "C" void* fn_80010C4C(void* self);   // Triangle3::Origin() const (this + 0)
extern "C" void* fn_80010C58(void* self);   // Triangle3::Edge0() const (this + 0xC)
extern "C" void* fn_80010C68(void* self);   // Triangle3::Edge1() const (this + 0x18)

static inline const Wml::Vector<3, float>& LineOrigin(const Wml::Line3<float>& rkL) { return *(const Wml::Vector<3, float>*)fn_8000FA48((void*)&rkL); }
static inline const Wml::Vector<3, float>& LineDirection(const Wml::Line3<float>& rkL) { return *(const Wml::Vector<3, float>*)fn_8000FA54((void*)&rkL); }
static inline const Wml::Vector<3, float>& RayOrigin(const Wml::Ray3<float>& rkR) { return *(const Wml::Vector<3, float>*)fn_80010B40((void*)&rkR); }
static inline const Wml::Vector<3, float>& RayDirection(const Wml::Ray3<float>& rkR) { return *(const Wml::Vector<3, float>*)fn_80010B4C((void*)&rkR); }
static inline const Wml::Vector<3, float>& SegOrigin(const Wml::Segment3<float>& rkS) { return *(const Wml::Vector<3, float>*)fn_80010B9C((void*)&rkS); }
static inline const Wml::Vector<3, float>& SegDirection(const Wml::Segment3<float>& rkS) { return *(const Wml::Vector<3, float>*)fn_80010BA8((void*)&rkS); }
static inline const Wml::Vector<3, float>& TriOrigin(const Wml::Triangle3<float>& rkT) { return *(const Wml::Vector<3, float>*)fn_80010C4C((void*)&rkT); }
static inline const Wml::Vector<3, float>& TriEdge0(const Wml::Triangle3<float>& rkT) { return *(const Wml::Vector<3, float>*)fn_80010C58((void*)&rkT); }
static inline const Wml::Vector<3, float>& TriEdge1(const Wml::Triangle3<float>& rkT) { return *(const Wml::Vector<3, float>*)fn_80010C68((void*)&rkT); }

// 80007930: line to line (non-unit directions, parameters solved from the 2x2 normal equations)
template<> float Wml::SqrDistance<float>(const Wml::Line3<float>& rkLine0, const Wml::Line3<float>& rkLine1,
                                         float* pfLine0Param, float* pfLine1Param) {
    Wml::Vector3<float> kDiff(LineOrigin(rkLine0) - LineOrigin(rkLine1));
    float fA00 = LineDirection(rkLine0).SquaredLength();
    float fA01 = -LineDirection(rkLine0).Dot(LineDirection(rkLine1));
    float fA11 = LineDirection(rkLine1).SquaredLength();
    float fB0 = kDiff.Dot(LineDirection(rkLine0));
    float fC = kDiff.SquaredLength();
    float fDet = Wml::Math<float>::FAbs(fA00 * fA11 - fA01 * fA01);
    float fB1, fS, fT, fSqrDist;
    if (fDet >= 0.0000001f) {
        // lines are not parallel
        fB1 = -kDiff.Dot(LineDirection(rkLine1));
        float fInvDet = 1.0f / fDet;
        fS = (fA01 * fB1 - fA11 * fB0) * fInvDet;
        fT = (fA01 * fB0 - fA00 * fB1) * fInvDet;
        fSqrDist = fS * (fA00 * fS + fA01 * fT + 2.0f * fB0) + fT * (fA01 * fS + fA11 * fT + 2.0f * fB1) + fC;
    } else {
        // lines are parallel, select any closest pair of points
        fS = -fB0 / fA00;
        fT = 0.0f;
        fSqrDist = fB0 * fS + fC;
    }
    if (pfLine0Param != 0) *pfLine0Param = fS;
    if (pfLine1Param != 0) *pfLine1Param = fT;
    return Wml::Math<float>::FAbs(fSqrDist);
}

// 80007B28: line to ray (ray parameter clamped to t >= 0)
template<> float Wml::SqrDistance<float>(const Wml::Line3<float>& rkLine, const Wml::Ray3<float>& rkRay,
                                         float* pfLineParam, float* pfRayParam) {
    Wml::Vector3<float> kDiff(LineOrigin(rkLine) - RayOrigin(rkRay));
    float fA00 = LineDirection(rkLine).SquaredLength();
    float fA01 = -LineDirection(rkLine).Dot(RayDirection(rkRay));
    float fA11 = RayDirection(rkRay).SquaredLength();
    float fB0 = kDiff.Dot(LineDirection(rkLine));
    float fC = kDiff.SquaredLength();
    float fDet = Wml::Math<float>::FAbs(fA00 * fA11 - fA01 * fA01);
    float fB1, fS, fT, fSqrDist;
    if (fDet >= 0.0000001f) {
        fB1 = -kDiff.Dot(RayDirection(rkRay));
        fT = fA01 * fB0 - fA00 * fB1;
        if (fT >= 0.0f) {
            // two interior points are closest, one on the line and one on the ray
            float fInvDet = 1.0f / fDet;
            fS = (fA01 * fB1 - fA11 * fB0) * fInvDet;
            fT *= fInvDet;
            fSqrDist = fS * (fA00 * fS + fA01 * fT + 2.0f * fB0) + fT * (fA01 * fS + fA11 * fT + 2.0f * fB1) + fC;
        } else {
            // ray origin and an interior point of the line are closest
            fS = -fB0 / fA00;
            fT = 0.0f;
            fSqrDist = fB0 * fS + fC;
        }
    } else {
        // parallel: closest pair with one point at the ray origin
        fS = -fB0 / fA00;
        fT = 0.0f;
        fSqrDist = fB0 * fS + fC;
    }
    if (pfLineParam != 0) *pfLineParam = fS;
    if (pfRayParam != 0) *pfRayParam = fT;
    return Wml::Math<float>::FAbs(fSqrDist);
}

// 80007D44: line to segment (segment parameter clamped to [0, 1])
template<> float Wml::SqrDistance<float>(const Wml::Line3<float>& rkLine, const Wml::Segment3<float>& rkSeg,
                                         float* pfLineParam, float* pfSegParam) {
    Wml::Vector3<float> kDiff(LineOrigin(rkLine) - SegOrigin(rkSeg));
    float fA00 = LineDirection(rkLine).SquaredLength();
    float fA01 = -LineDirection(rkLine).Dot(SegDirection(rkSeg));
    float fA11 = SegDirection(rkSeg).SquaredLength();
    float fB0 = kDiff.Dot(LineDirection(rkLine));
    float fC = kDiff.SquaredLength();
    float fDet = Wml::Math<float>::FAbs(fA00 * fA11 - fA01 * fA01);
    float fB1, fS, fT, fSqrDist;
    if (fDet >= 0.0000001f) {
        fB1 = -kDiff.Dot(SegDirection(rkSeg));
        fT = fA01 * fB0 - fA00 * fB1;
        if (fT >= 0.0f) {
            if (fT <= fDet) {
                // two interior points are closest, one on the line and one on the segment
                float fInvDet = 1.0f / fDet;
                fS = (fA01 * fB1 - fA11 * fB0) * fInvDet;
                fT *= fInvDet;
                fSqrDist = fS * (fA00 * fS + fA01 * fT + 2.0f * fB0) + fT * (fA01 * fS + fA11 * fT + 2.0f * fB1) + fC;
            } else {
                // segment end point (t = 1) and an interior point of the line are closest
                float fTmp = fA01 + fB0;
                fS = -fTmp / fA00;
                fT = 1.0f;
                fSqrDist = fTmp * fS + fA11 + 2.0f * fB1 + fC;
            }
        } else {
            // segment origin (t = 0) and an interior point of the line are closest
            fS = -fB0 / fA00;
            fT = 0.0f;
            fSqrDist = fB0 * fS + fC;
        }
    } else {
        // parallel: closest pair with one point at the segment origin
        fS = -fB0 / fA00;
        fT = 0.0f;
        fSqrDist = fB0 * fS + fC;
    }
    if (pfLineParam != 0) *pfLineParam = fS;
    if (pfSegParam != 0) *pfSegParam = fT;
    return Wml::Math<float>::FAbs(fSqrDist);
}

// 80007F90: ray to ray (both parameters clamped to >= 0, four clamp cases)
template<> float Wml::SqrDistance<float>(const Wml::Ray3<float>& rkRay0, const Wml::Ray3<float>& rkRay1,
                                         float* pfRay0Param, float* pfRay1Param) {
    Wml::Vector3<float> kDiff(RayOrigin(rkRay0) - RayOrigin(rkRay1));
    float fA00 = RayDirection(rkRay0).SquaredLength();
    float fA01 = -RayDirection(rkRay0).Dot(RayDirection(rkRay1));
    float fA11 = RayDirection(rkRay1).SquaredLength();
    float fB0 = kDiff.Dot(RayDirection(rkRay0));
    float fC = kDiff.SquaredLength();
    float fDet = Wml::Math<float>::FAbs(fA00 * fA11 - fA01 * fA01);
    float fB1, fS, fT, fSqrDist;
    if (fDet >= 0.0000001f) {
        // rays are not parallel
        fB1 = -kDiff.Dot(RayDirection(rkRay1));
        fS = fA01 * fB1 - fA11 * fB0;
        fT = fA01 * fB0 - fA00 * fB1;
        if (fS >= 0.0f) {
            if (fT >= 0.0f) {
                // region 0 (interior)
                float fInvDet = 1.0f / fDet;
                fS *= fInvDet;
                fT *= fInvDet;
                fSqrDist = fS * (fA00 * fS + fA01 * fT + 2.0f * fB0) + fT * (fA01 * fS + fA11 * fT + 2.0f * fB1) + fC;
            } else {
                // region 3 (side)
                fT = 0.0f;
                if (fB0 >= 0.0f) {
                    fS = 0.0f;
                    fSqrDist = fC;
                } else {
                    fS = -fB0 / fA00;
                    fSqrDist = fB0 * fS + fC;
                }
            }
        } else {
            if (fT >= 0.0f) {
                // region 1 (side)
                fS = 0.0f;
                if (fB1 >= 0.0f) {
                    fT = 0.0f;
                    fSqrDist = fC;
                } else {
                    fT = -fB1 / fA11;
                    fSqrDist = fB1 * fT + fC;
                }
            } else {
                // region 2 (corner)
                if (fB0 < 0.0f) {
                    fS = -fB0 / fA00;
                    fT = 0.0f;
                    fSqrDist = fB0 * fS + fC;
                } else {
                    fS = 0.0f;
                    if (fB1 >= 0.0f) {
                        fT = 0.0f;
                        fSqrDist = fC;
                    } else {
                        fT = -fB1 / fA11;
                        fSqrDist = fB1 * fT + fC;
                    }
                }
            }
        }
    } else {
        // rays are parallel
        if (fA01 > 0.0f) {
            // opposite direction vectors
            fT = 0.0f;
            if (fB0 >= 0.0f) {
                fS = 0.0f;
                fSqrDist = fC;
            } else {
                fS = -fB0 / fA00;
                fSqrDist = fB0 * fS + fC;
            }
        } else {
            // same direction vectors
            if (fB0 >= 0.0f) {
                fB1 = -kDiff.Dot(RayDirection(rkRay1));
                fS = 0.0f;
                fT = -fB1 / fA11;
                fSqrDist = fB1 * fT + fC;
            } else {
                fS = -fB0 / fA00;
                fT = 0.0f;
                fSqrDist = fB0 * fS + fC;
            }
        }
    }
    if (pfRay0Param != 0) *pfRay0Param = fS;
    if (pfRay1Param != 0) *pfRay1Param = fT;
    return Wml::Math<float>::FAbs(fSqrDist);
}

// 800082AC: ray to segment (ray parameter >= 0, segment parameter in [0, 1])
template<> float Wml::SqrDistance<float>(const Wml::Ray3<float>& rkRay, const Wml::Segment3<float>& rkSeg,
                                         float* pfRayParam, float* pfSegParam) {
    Wml::Vector3<float> kDiff(RayOrigin(rkRay) - SegOrigin(rkSeg));
    float fA00 = RayDirection(rkRay).SquaredLength();
    float fA01 = -RayDirection(rkRay).Dot(SegDirection(rkSeg));
    float fA11 = SegDirection(rkSeg).SquaredLength();
    float fB0 = kDiff.Dot(RayDirection(rkRay));
    float fC = kDiff.SquaredLength();
    float fDet = Wml::Math<float>::FAbs(fA00 * fA11 - fA01 * fA01);
    float fB1, fS, fT, fSqrDist, fTmp;
    if (fDet >= 0.0000001f) {
        // ray and segment are not parallel
        fB1 = -kDiff.Dot(SegDirection(rkSeg));
        fS = fA01 * fB1 - fA11 * fB0;
        fT = fA01 * fB0 - fA00 * fB1;
        if (fS >= 0.0f) {
            if (fT >= 0.0f) {
                if (fT <= fDet) {
                    // region 0: interior points of ray and segment
                    float fInvDet = 1.0f / fDet;
                    fS *= fInvDet;
                    fT *= fInvDet;
                    fSqrDist = fS * (fA00 * fS + fA01 * fT + 2.0f * fB0) + fT * (fA01 * fS + fA11 * fT + 2.0f * fB1) + fC;
                } else {
                    // region 1
                    fT = 1.0f;
                    if (fB0 >= -fA01) {
                        fS = 0.0f;
                        fSqrDist = fA11 + 2.0f * fB1 + fC;
                    } else {
                        fTmp = fA01 + fB0;
                        fS = -fTmp / fA00;
                        fSqrDist = fTmp * fS + fA11 + 2.0f * fB1 + fC;
                    }
                }
            } else {
                // region 5
                fT = 0.0f;
                if (fB0 >= 0.0f) {
                    fS = 0.0f;
                    fSqrDist = fC;
                } else {
                    fS = -fB0 / fA00;
                    fSqrDist = fB0 * fS + fC;
                }
            }
        } else {
            if (fT <= 0.0f) {
                // region 4
                if (fB0 < 0.0f) {
                    fS = -fB0 / fA00;
                    fT = 0.0f;
                    fSqrDist = fB0 * fS + fC;
                } else {
                    fS = 0.0f;
                    if (fB1 >= 0.0f) {
                        fT = 0.0f;
                        fSqrDist = fC;
                    } else if (-fB1 >= fA11) {
                        fT = 1.0f;
                        fSqrDist = fA11 + 2.0f * fB1 + fC;
                    } else {
                        fT = -fB1 / fA11;
                        fSqrDist = fB1 * fT + fC;
                    }
                }
            } else if (fT <= fDet) {
                // region 3
                fS = 0.0f;
                if (fB1 >= 0.0f) {
                    fT = 0.0f;
                    fSqrDist = fC;
                } else if (-fB1 >= fA11) {
                    fT = 1.0f;
                    fSqrDist = fA11 + 2.0f * fB1 + fC;
                } else {
                    fT = -fB1 / fA11;
                    fSqrDist = fB1 * fT + fC;
                }
            } else {
                // region 2
                fTmp = fA01 + fB0;
                if (fTmp < 0.0f) {
                    fS = -fTmp / fA00;
                    fT = 1.0f;
                    fSqrDist = fTmp * fS + fA11 + 2.0f * fB1 + fC;
                } else {
                    fS = 0.0f;
                    if (fB1 >= 0.0f) {
                        fT = 0.0f;
                        fSqrDist = fC;
                    } else if (-fB1 >= fA11) {
                        fT = 1.0f;
                        fSqrDist = fA11 + 2.0f * fB1 + fC;
                    } else {
                        fT = -fB1 / fA11;
                        fSqrDist = fB1 * fT + fC;
                    }
                }
            }
        }
    } else {
        // ray and segment are parallel
        if (fA01 > 0.0f) {
            // opposite direction vectors
            fT = 0.0f;
            if (fB0 >= 0.0f) {
                fS = 0.0f;
                fSqrDist = fC;
            } else {
                fS = -fB0 / fA00;
                fSqrDist = fB0 * fS + fC;
            }
        } else {
            // same direction vectors
            fB1 = -kDiff.Dot(SegDirection(rkSeg));
            fT = 1.0f;
            fTmp = fA01 + fB0;
            if (fTmp >= 0.0f) {
                fS = 0.0f;
                fSqrDist = fA11 + 2.0f * fB1 + fC;
            } else {
                fS = -fTmp / fA00;
                fSqrDist = fTmp * fS + fA11 + 2.0f * fB1 + fC;
            }
        }
    }
    if (pfRayParam != 0) *pfRayParam = fS;
    if (pfSegParam != 0) *pfSegParam = fT;
    return Wml::Math<float>::FAbs(fSqrDist);
}

// 800086F0: segment to segment (both parameters clamped to [0, 1]; nine regions of the (s, t) square)
template<> float Wml::SqrDistance<float>(const Wml::Segment3<float>& rkSeg0, const Wml::Segment3<float>& rkSeg1,
                                         float* pfSeg0Param, float* pfSeg1Param) {
    Wml::Vector3<float> kDiff(SegOrigin(rkSeg0) - SegOrigin(rkSeg1));
    float fA00 = SegDirection(rkSeg0).SquaredLength();
    float fA01 = -SegDirection(rkSeg0).Dot(SegDirection(rkSeg1));
    float fA11 = SegDirection(rkSeg1).SquaredLength();
    float fB0 = kDiff.Dot(SegDirection(rkSeg0));
    float fC = kDiff.SquaredLength();
    float fDet = Wml::Math<float>::FAbs(fA00 * fA11 - fA01 * fA01);
    float fB1, fS, fT, fSqrDist, fTmp;
    if (fDet >= 0.0000001f) {
        // line segments are not parallel
        fB1 = -kDiff.Dot(SegDirection(rkSeg1));
        fS = fA01 * fB1 - fA11 * fB0;
        fT = fA01 * fB0 - fA00 * fB1;
        if (fS >= 0.0f) {
            if (fS <= fDet) {
                if (fT >= 0.0f) {
                    if (fT <= fDet) {
                        // region 0 (interior)
                        float fInvDet = 1.0f / fDet;
                        fS *= fInvDet;
                        fT *= fInvDet;
                        fSqrDist = fS * (fA00 * fS + fA01 * fT + 2.0f * fB0) + fT * (fA01 * fS + fA11 * fT + 2.0f * fB1) + fC;
                    } else {
                        // region 3 (side)
                        fT = 1.0f;
                        fTmp = fA01 + fB0;
                        if (fTmp >= 0.0f) {
                            fS = 0.0f;
                            fSqrDist = fA11 + 2.0f * fB1 + fC;
                        } else if (-fTmp >= fA00) {
                            fS = 1.0f;
                            fSqrDist = fA00 + fA11 + fC + 2.0f * (fB1 + fTmp);
                        } else {
                            fS = -fTmp / fA00;
                            fSqrDist = fTmp * fS + fA11 + 2.0f * fB1 + fC;
                        }
                    }
                } else {
                    // region 7 (side)
                    fT = 0.0f;
                    if (fB0 >= 0.0f) {
                        fS = 0.0f;
                        fSqrDist = fC;
                    } else if (-fB0 >= fA00) {
                        fS = 1.0f;
                        fSqrDist = fA00 + 2.0f * fB0 + fC;
                    } else {
                        fS = -fB0 / fA00;
                        fSqrDist = fB0 * fS + fC;
                    }
                }
            } else {
                if (fT >= 0.0f) {
                    if (fT <= fDet) {
                        // region 1 (side)
                        fS = 1.0f;
                        fTmp = fA01 + fB1;
                        if (fTmp >= 0.0f) {
                            fT = 0.0f;
                            fSqrDist = fA00 + 2.0f * fB0 + fC;
                        } else if (-fTmp >= fA11) {
                            fT = 1.0f;
                            fSqrDist = fA00 + fA11 + fC + 2.0f * (fB0 + fTmp);
                        } else {
                            fT = -fTmp / fA11;
                            fSqrDist = fTmp * fT + fA00 + 2.0f * fB0 + fC;
                        }
                    } else {
                        // region 2 (corner)
                        fTmp = fA01 + fB0;
                        if (-fTmp <= fA00) {
                            fT = 1.0f;
                            if (fTmp >= 0.0f) {
                                fS = 0.0f;
                                fSqrDist = fA11 + 2.0f * fB1 + fC;
                            } else {
                                fS = -fTmp / fA00;
                                fSqrDist = fTmp * fS + fA11 + 2.0f * fB1 + fC;
                            }
                        } else {
                            fS = 1.0f;
                            fTmp = fA01 + fB1;
                            if (fTmp >= 0.0f) {
                                fT = 0.0f;
                                fSqrDist = fA00 + 2.0f * fB0 + fC;
                            } else if (-fTmp >= fA11) {
                                fT = 1.0f;
                                fSqrDist = fA00 + fA11 + fC + 2.0f * (fB0 + fTmp);
                            } else {
                                fT = -fTmp / fA11;
                                fSqrDist = fTmp * fT + fA00 + 2.0f * fB0 + fC;
                            }
                        }
                    }
                } else {
                    // region 8 (corner)
                    if (-fB0 < fA00) {
                        fT = 0.0f;
                        if (fB0 >= 0.0f) {
                            fS = 0.0f;
                            fSqrDist = fC;
                        } else {
                            fS = -fB0 / fA00;
                            fSqrDist = fB0 * fS + fC;
                        }
                    } else {
                        fS = 1.0f;
                        fTmp = fA01 + fB1;
                        if (fTmp >= 0.0f) {
                            fT = 0.0f;
                            fSqrDist = fA00 + 2.0f * fB0 + fC;
                        } else if (-fTmp >= fA11) {
                            fT = 1.0f;
                            fSqrDist = fA00 + fA11 + fC + 2.0f * (fB0 + fTmp);
                        } else {
                            fT = -fTmp / fA11;
                            fSqrDist = fTmp * fT + fA00 + 2.0f * fB0 + fC;
                        }
                    }
                }
            }
        } else {
            if (fT >= 0.0f) {
                if (fT <= fDet) {
                    // region 5 (side)
                    fS = 0.0f;
                    if (fB1 >= 0.0f) {
                        fT = 0.0f;
                        fSqrDist = fC;
                    } else if (-fB1 >= fA11) {
                        fT = 1.0f;
                        fSqrDist = fA11 + 2.0f * fB1 + fC;
                    } else {
                        fT = -fB1 / fA11;
                        fSqrDist = fB1 * fT + fC;
                    }
                } else {
                    // region 4 (corner)
                    fTmp = fA01 + fB0;
                    if (fTmp < 0.0f) {
                        fT = 1.0f;
                        if (-fTmp >= fA00) {
                            fS = 1.0f;
                            fSqrDist = fA00 + fA11 + fC + 2.0f * (fB1 + fTmp);
                        } else {
                            fS = -fTmp / fA00;
                            fSqrDist = fTmp * fS + fA11 + 2.0f * fB1 + fC;
                        }
                    } else {
                        fS = 0.0f;
                        if (fB1 >= 0.0f) {
                            fT = 0.0f;
                            fSqrDist = fC;
                        } else if (-fB1 >= fA11) {
                            fT = 1.0f;
                            fSqrDist = fA11 + 2.0f * fB1 + fC;
                        } else {
                            fT = -fB1 / fA11;
                            fSqrDist = fB1 * fT + fC;
                        }
                    }
                }
            } else {
                // region 6 (corner)
                if (fB0 < 0.0f) {
                    fT = 0.0f;
                    if (-fB0 >= fA00) {
                        fS = 1.0f;
                        fSqrDist = fA00 + 2.0f * fB0 + fC;
                    } else {
                        fS = -fB0 / fA00;
                        fSqrDist = fB0 * fS + fC;
                    }
                } else {
                    fS = 0.0f;
                    if (fB1 >= 0.0f) {
                        fT = 0.0f;
                        fSqrDist = fC;
                    } else if (-fB1 >= fA11) {
                        fT = 1.0f;
                        fSqrDist = fA11 + 2.0f * fB1 + fC;
                    } else {
                        fT = -fB1 / fA11;
                        fSqrDist = fB1 * fT + fC;
                    }
                }
            }
        }
    } else {
        // line segments are parallel
        if (fA01 > 0.0f) {
            // direction vectors form an obtuse angle
            if (fB0 >= 0.0f) {
                fS = 0.0f;
                fT = 0.0f;
                fSqrDist = fC;
            } else if (-fB0 <= fA00) {
                fS = -fB0 / fA00;
                fT = 0.0f;
                fSqrDist = fB0 * fS + fC;
            } else {
                fB1 = -kDiff.Dot(SegDirection(rkSeg1));
                fS = 1.0f;
                fTmp = fA00 + fB0;
                if (-fTmp >= fA01) {
                    fT = 1.0f;
                    fSqrDist = fA00 + fA11 + fC + 2.0f * (fA01 + fB0 + fB1);
                } else {
                    fT = -fTmp / fA01;
                    fSqrDist = fA00 + 2.0f * fB0 + fC + fT * (fA11 * fT + 2.0f * (fA01 + fB1));
                }
            }
        } else {
            // direction vectors form an acute angle
            if (-fB0 >= fA00) {
                fS = 1.0f;
                fT = 0.0f;
                fSqrDist = fA00 + 2.0f * fB0 + fC;
            } else if (fB0 <= 0.0f) {
                fS = -fB0 / fA00;
                fT = 0.0f;
                fSqrDist = fB0 * fS + fC;
            } else {
                fB1 = -kDiff.Dot(SegDirection(rkSeg1));
                fS = 0.0f;
                if (fB0 >= -fA01) {
                    fT = 1.0f;
                    fSqrDist = fA11 + 2.0f * fB1 + fC;
                } else {
                    fT = -fB0 / fA01;
                    fSqrDist = fC + fT * (2.0f * fB1 + fA11 * fT);
                }
            }
        }
    }
    if (pfSeg0Param != 0) *pfSeg0Param = fS;
    if (pfSeg1Param != 0) *pfSeg1Param = fT;
    return Wml::Math<float>::FAbs(fSqrDist);
}

template<> float Wml::Distance<float>(const Wml::Line3<float>& rkL0, const Wml::Line3<float>& rkL1, float* pf0, float* pf1) {
    return Wml::Math<float>::Sqrt(Wml::SqrDistance<float>(rkL0, rkL1, pf0, pf1));
}
template<> float Wml::Distance<float>(const Wml::Line3<float>& rkL, const Wml::Ray3<float>& rkR, float* pf0, float* pf1) {
    return Wml::Math<float>::Sqrt(Wml::SqrDistance<float>(rkL, rkR, pf0, pf1));
}
template<> float Wml::Distance<float>(const Wml::Line3<float>& rkL, const Wml::Segment3<float>& rkS, float* pf0, float* pf1) {
    return Wml::Math<float>::Sqrt(Wml::SqrDistance<float>(rkL, rkS, pf0, pf1));
}
template<> float Wml::Distance<float>(const Wml::Ray3<float>& rkR0, const Wml::Ray3<float>& rkR1, float* pf0, float* pf1) {
    return Wml::Math<float>::Sqrt(Wml::SqrDistance<float>(rkR0, rkR1, pf0, pf1));
}
template<> float Wml::Distance<float>(const Wml::Ray3<float>& rkR, const Wml::Segment3<float>& rkS, float* pf0, float* pf1) {
    return Wml::Math<float>::Sqrt(Wml::SqrDistance<float>(rkR, rkS, pf0, pf1));
}
template<> float Wml::Distance<float>(const Wml::Segment3<float>& rkS0, const Wml::Segment3<float>& rkS1, float* pf0, float* pf1) {
    return Wml::Math<float>::Sqrt(Wml::SqrDistance<float>(rkS0, rkS1, pf0, pf1));
}

// 80008F3C: vector to line
template<> float Wml::SqrDistance<float>(const Wml::Vector3<float>& rkP, const Wml::Line3<float>& rkLine, float* pfLineParam) {
    Wml::Vector3<float> kDiff(rkP - LineOrigin(rkLine));
    float fSqLen = LineDirection(rkLine).SquaredLength();
    float fT = kDiff.Dot(LineDirection(rkLine)) / fSqLen;
    kDiff -= fT * LineDirection(rkLine);
    if (pfLineParam != 0) *pfLineParam = fT;
    return kDiff.SquaredLength();
}

// 8000900C: vector to ray (parameter clamped to t >= 0)
template<> float Wml::SqrDistance<float>(const Wml::Vector3<float>& rkP, const Wml::Ray3<float>& rkRay, float* pfRayParam) {
    Wml::Vector3<float> kDiff(rkP - RayOrigin(rkRay));
    float fT = kDiff.Dot(RayDirection(rkRay));
    if (fT <= 0.0f) {
        fT = 0.0f;
    } else {
        fT /= RayDirection(rkRay).SquaredLength();
        kDiff -= fT * RayDirection(rkRay);
    }
    if (pfRayParam != 0) *pfRayParam = fT;
    return kDiff.SquaredLength();
}

// 80009104: vector to segment (parameter clamped to [0, 1])
template<> float Wml::SqrDistance<float>(const Wml::Vector3<float>& rkP, const Wml::Segment3<float>& rkSeg, float* pfSegParam) {
    Wml::Vector3<float> kDiff(rkP - SegOrigin(rkSeg));
    float fT = kDiff.Dot(SegDirection(rkSeg));
    if (fT <= 0.0f) {
        fT = 0.0f;
    } else {
        float fSqrLen = SegDirection(rkSeg).SquaredLength();
        if (fT >= fSqrLen) {
            fT = 1.0f;
            kDiff -= SegDirection(rkSeg);
        } else {
            fT /= fSqrLen;
            kDiff -= fT * SegDirection(rkSeg);
        }
    }
    if (pfSegParam != 0) *pfSegParam = fT;
    return kDiff.SquaredLength();
}

// 80009224-80009290: Distance(vector, line/ray/segment) = sqrt(SqrDistance)
template<> float Wml::Distance<float>(const Wml::Vector3<float>& rkP, const Wml::Line3<float>& rkLine, float* pfLineParam) {
    return Wml::Math<float>::Sqrt(Wml::SqrDistance<float>(rkP, rkLine, pfLineParam));
}
template<> float Wml::Distance<float>(const Wml::Vector3<float>& rkP, const Wml::Ray3<float>& rkRay, float* pfRayParam) {
    return Wml::Math<float>::Sqrt(Wml::SqrDistance<float>(rkP, rkRay, pfRayParam));
}
template<> float Wml::Distance<float>(const Wml::Vector3<float>& rkP, const Wml::Segment3<float>& rkSeg, float* pfSegParam) {
    return Wml::Math<float>::Sqrt(Wml::SqrDistance<float>(rkP, rkSeg, pfSegParam));
}

// 80009290: vector to triangle (Wild Magic region tree: seven regions around the triangle, (s, t) clamped to it)
template<> float Wml::SqrDistance<float>(const Wml::Vector3<float>& rkP, const Wml::Triangle3<float>& rkTri,
                                         float* pfP0Param, float* pfP1Param) {
    Wml::Vector3<float> kDiff(TriOrigin(rkTri) - rkP);
    float fA00 = TriEdge0(rkTri).SquaredLength();
    float fA01 = TriEdge0(rkTri).Dot(TriEdge1(rkTri));
    float fA11 = TriEdge1(rkTri).SquaredLength();
    float fB0 = kDiff.Dot(TriEdge0(rkTri));
    float fB1 = kDiff.Dot(TriEdge1(rkTri));
    float fC = kDiff.SquaredLength();
    float fDet = Wml::Math<float>::FAbs(fA00 * fA11 - fA01 * fA01);
    float fS = fA01 * fB1 - fA11 * fB0;
    float fT = fA01 * fB0 - fA00 * fB1;
    float fSqrDist;
    if (fS + fT <= fDet) {
        if (fS < 0.0f) {
            if (fT < 0.0f) {
                // region 4
                if (fB0 < 0.0f) {
                    fT = 0.0f;
                    if (-fB0 >= fA00) {
                        fS = 1.0f;
                        fSqrDist = fA00 + 2.0f * fB0 + fC;
                    } else {
                        fS = -fB0 / fA00;
                        fSqrDist = fB0 * fS + fC;
                    }
                } else {
                    fS = 0.0f;
                    if (fB1 >= 0.0f) {
                        fT = 0.0f;
                        fSqrDist = fC;
                    } else if (-fB1 >= fA11) {
                        fT = 1.0f;
                        fSqrDist = fA11 + 2.0f * fB1 + fC;
                    } else {
                        fT = -fB1 / fA11;
                        fSqrDist = fB1 * fT + fC;
                    }
                }
            } else {
                // region 3
                fS = 0.0f;
                if (fB1 >= 0.0f) {
                    fT = 0.0f;
                    fSqrDist = fC;
                } else if (-fB1 >= fA11) {
                    fT = 1.0f;
                    fSqrDist = fA11 + 2.0f * fB1 + fC;
                } else {
                    fT = -fB1 / fA11;
                    fSqrDist = fB1 * fT + fC;
                }
            }
        } else if (fT < 0.0f) {
            // region 5
            fT = 0.0f;
            if (fB0 >= 0.0f) {
                fS = 0.0f;
                fSqrDist = fC;
            } else if (-fB0 >= fA00) {
                fS = 1.0f;
                fSqrDist = fA00 + 2.0f * fB0 + fC;
            } else {
                fS = -fB0 / fA00;
                fSqrDist = fB0 * fS + fC;
            }
        } else {
            // region 0: minimum at an interior point
            float fInvDet = 1.0f / fDet;
            fS *= fInvDet;
            fT *= fInvDet;
            fSqrDist = fS * (fA00 * fS + fA01 * fT + 2.0f * fB0) + fT * (fA01 * fS + fA11 * fT + 2.0f * fB1) + fC;
        }
    } else {
        float fTmp0, fTmp1, fNumer, fDenom;
        if (fS < 0.0f) {
            // region 2
            fTmp0 = fA01 + fB0;
            fTmp1 = fA11 + fB1;
            if (fTmp1 > fTmp0) {
                fNumer = fTmp1 - fTmp0;
                fDenom = fA00 - 2.0f * fA01 + fA11;
                if (fNumer >= fDenom) {
                    fS = 1.0f;
                    fT = 0.0f;
                    fSqrDist = fA00 + 2.0f * fB0 + fC;
                } else {
                    fS = fNumer / fDenom;
                    fT = 1.0f - fS;
                    fSqrDist = fS * (fA00 * fS + fA01 * fT + 2.0f * fB0) + fT * (fA01 * fS + fA11 * fT + 2.0f * fB1) + fC;
                }
            } else {
                fS = 0.0f;
                if (fTmp1 <= 0.0f) {
                    fT = 1.0f;
                    fSqrDist = fA11 + 2.0f * fB1 + fC;
                } else if (fB1 >= 0.0f) {
                    fT = 0.0f;
                    fSqrDist = fC;
                } else {
                    fT = -fB1 / fA11;
                    fSqrDist = fB1 * fT + fC;
                }
            }
        } else if (fT < 0.0f) {
            // region 6
            fTmp0 = fA01 + fB1;
            fTmp1 = fA00 + fB0;
            if (fTmp1 > fTmp0) {
                fNumer = fTmp1 - fTmp0;
                fDenom = fA00 - 2.0f * fA01 + fA11;
                if (fNumer >= fDenom) {
                    fT = 1.0f;
                    fS = 0.0f;
                    fSqrDist = fA11 + 2.0f * fB1 + fC;
                } else {
                    fT = fNumer / fDenom;
                    fS = 1.0f - fT;
                    fSqrDist = fS * (fA00 * fS + fA01 * fT + 2.0f * fB0) + fT * (fA01 * fS + fA11 * fT + 2.0f * fB1) + fC;
                }
            } else {
                fT = 0.0f;
                if (fTmp1 <= 0.0f) {
                    fS = 1.0f;
                    fSqrDist = fA00 + 2.0f * fB0 + fC;
                } else if (fB0 >= 0.0f) {
                    fS = 0.0f;
                    fSqrDist = fC;
                } else {
                    fS = -fB0 / fA00;
                    fSqrDist = fB0 * fS + fC;
                }
            }
        } else {
            // region 1
            fNumer = fA11 + fB1 - fA01 - fB0;
            if (fNumer <= 0.0f) {
                fS = 0.0f;
                fT = 1.0f;
                fSqrDist = fA11 + 2.0f * fB1 + fC;
            } else {
                fDenom = fA00 - 2.0f * fA01 + fA11;
                if (fNumer >= fDenom) {
                    fS = 1.0f;
                    fT = 0.0f;
                    fSqrDist = fA00 + 2.0f * fB0 + fC;
                } else {
                    fS = fNumer / fDenom;
                    fT = 1.0f - fS;
                    fSqrDist = fS * (fA00 * fS + fA01 * fT + 2.0f * fB0) + fT * (fA01 * fS + fA11 * fT + 2.0f * fB1) + fC;
                }
            }
        }
    }
    if (pfP0Param != 0) *pfP0Param = fS;
    if (pfP1Param != 0) *pfP1Param = fT;
    return Wml::Math<float>::FAbs(fSqrDist);
}

// 800097B4: Distance(vector, triangle) = sqrt(SqrDistance)
template<> float Wml::Distance<float>(const Wml::Vector3<float>& rkP, const Wml::Triangle3<float>& rkTri, float* pfP0, float* pfP1) {
    return Wml::Math<float>::Sqrt(Wml::SqrDistance<float>(rkP, rkTri, pfP0, pfP1));
}

// 800097D8: segment against capsule
template<> bool Wml::TestIntersection<float>(const Wml::Segment3<float>& rkSeg, const Wml::Capsule3<float>& rkCap) {
    float fSqrDist = Wml::SqrDistance<float>(rkSeg, *(const Wml::Segment3<float>*)fn_8000792C((void*)&rkCap), 0, 0);
    return fSqrDist <= *(float*)fn_80007920((void*)&rkCap) * *(float*)fn_80007920((void*)&rkCap);
}

// 80009880: ray against capsule
template<> bool Wml::TestIntersection<float>(const Wml::Ray3<float>& rkRay, const Wml::Capsule3<float>& rkCap) {
    float fSqrDist = Wml::SqrDistance<float>(rkRay, *(const Wml::Segment3<float>*)fn_8000792C((void*)&rkCap), 0, 0);
    return fSqrDist <= *(float*)fn_80007920((void*)&rkCap) * *(float*)fn_80007920((void*)&rkCap);
}

// 8000792C: Capsule3::Segment() const returns the capsule itself (Segment3 is the first base). Defined after its
// callers so CodeWarrior does not inline it into TestIntersection (the target calls it out of line).
extern "C" void* fn_8000792C(void* self) { return self; }
