// Wild Magic contact sets and intersection tests (Wml::FindIntersection, AxisTest, AxisFind, ContactConfig, ...),
// 8000CF78-8000FA50 (packet D0517). Line3 ctor and accessors at the end.
#include "LyN/lyn.h"

extern "C" void fn_800111D0(void* self);             // empty Vector3 default ctor, out of line (MTH_800110E4.cpp)
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* fn_80010B98(void* self);            // Segment3 Origin
extern "C" void* fn_80010BA0(void* self);            // Segment3 Direction
extern "C" void* fn_80010BF0(void* self);            // Sphere3 Center
extern "C" void* fn_80010BF4(void* self);            // Sphere3 Center (const)
extern "C" void* fn_80010BF8(void* self);            // Sphere3 Radius
extern "C" void* fn_80010C00(void* self);            // Sphere3 Radius (const)
extern "C" void* fn_80007604(void* self);            // Box3 Center
extern "C" void* fn_80010C48(void* self);            // Triangle3 Origin
extern "C" void* fn_80010C50(void* self);            // Triangle3 Edge0
extern "C" void* fn_80010C60(void* self);            // Triangle3 Edge1
extern "C" void* fn_80010C4C(void* self);            // Triangle3 Origin (const)
extern "C" void* fn_80010C58(void* self);            // Triangle3 Edge0 (const)
extern "C" void* fn_80010C68(void* self);            // Triangle3 Edge1 (const)
namespace Wml {

template<int N, class Real> class Vector {
public:
    Real Dot(const Vector& rkV) const;
    Real SquaredLength() const;
    void Normalize();
    Vector operator+(const Vector& rkV) const;
    Vector operator-(const Vector& rkV) const;
    Vector operator-() const;
    Vector& operator+=(const Vector& rkV);
    Vector& operator-=(const Vector& rkV);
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
};

template<class Real> class Math {
public:
    static Real FAbs(Real fValue);
    static Real InvSqrt(Real fValue);
};

template<class Real> class Segment3 {
public:
    Segment3();
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kDirection;
};

template<class Real> class Sphere3 {
public:
    Vector3<Real> m_kCenter;
    Real m_fRadius;
};

template<class Real> class Triangle3 {
public:
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kEdge0;
    Vector3<Real> m_kEdge1;
};

template<class Real> class Box3 {
public:
    Vector3<Real>& Axis(int i);
    const Vector3<Real>& Axis(int i) const;
    Real& Extent(int i);
    const Real& Extent(int i) const;
    Vector3<Real> m_kCenter;
    Vector3<Real> m_akAxis[3];
    Real m_afExtent[3];
};

template<class Real> class Line3 {
public:
    Line3();
    Vector3<Real>& Origin();
    const Vector3<Real>& Origin() const;
    Vector3<Real>& Direction();
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kDirection;
};

// ContactConfig: projection map (tie pattern), 8 vertex indices, then the projection interval.
// No user operator=: the implicit one is emitted out of line at its first use (AxisFind), at 8000E198.
template<class Real> class ContactConfig {
public:
    int m_iMap;                                       // 0x00
    int m_aiIndex[8];                                 // 0x04
    Real m_fMin;                                      // 0x24
    Real m_fMax;                                      // 0x28
};

enum ContactSide { CS_LEFT = 0, CS_RIGHT = 1 };

template<class Real> bool FindIntersection(const Segment3<Real>& rkSeg, const Vector3<Real>& rkD, const Sphere3<Real>& rkS,
                                           const Vector3<Real>& rkE, Real& rfT, Real fTMax, int& riNum,
                                           Vector3<Real>* akPt, const Vector3<Real>& rkA);

template<class Real> bool FindIntersection(const Triangle3<Real>& rkTri, const Vector3<Real>& rkTriVelocity,
                                           const Sphere3<Real>& rkSphere, const Vector3<Real>& rkSphVelocity,
                                           Real& rfTFirst, Real fTMax, int& riQuantity, Vector3<Real>* akP);

template<class Real> void BoxProjection(const Vector3<Real>& rkP, const Box3<Real>& rkBox, Real& rfMin, Real& rfMax);
template<class Real> void GetBoxConfiguration(const Vector3<Real>& rkP, const Box3<Real>& rkBox, ContactConfig<Real>& rkCfg);
template<class Real> void FindContactSetCoplanarLineRect(const Vector3<Real>* akSeg, const Vector3<Real>* akRect, int& riQuantity, Vector3<Real>* akOut);
template<class Real> Vector3<Real> GetPoint(int i, const Box3<Real>& rkBox);
template<class Real> void LineProjection(const Vector3<Real>& rkP, const Vector3<Real>* akLine, Real& rfMin, Real& rfMax);
template<class Real> void GetLineConfiguration(const Vector3<Real>& rkP, const Vector3<Real>* akLine, ContactConfig<Real>& rkCfg);
template<class Real> void FindContactSetColinearLines(const Vector3<Real>* akSeg, const Vector3<Real>* akLine, int& riQuantity, Vector3<Real>* akOut);
template<class Real> void FindContactSetLineThroughPlane(const Vector3<Real>* akLine, const Vector3<Real>& rkPt, const Vector3<Real>& rkNormal, int& riQuantity, Vector3<Real>* akOut);
template<class Real> void FindContactSetLinLin(const Vector3<Real>* akA, const Vector3<Real>* akB, int& riQuantity, Vector3<Real>* akOut);
template<class Real> void TriProjection(const Vector3<Real>& rkP, const Vector3<Real>* akTri, Real& rfMin, Real& rfMax);
template<class Real> void GetTriConfiguration(const Vector3<Real>& rkP, const Vector3<Real>* akTri, ContactConfig<Real>& rkCfg);
template<class Real> void FindContactSetColinearLineTri(const Vector3<Real>* akSeg, const Vector3<Real>* akTri, int& riQuantity, Vector3<Real>* akOut);

template<class Real> void ClipConvexPolygonAgainstPlane(const Vector3<Real>& rkN, Real fConstant, int& riQuantity,
                                                       Vector3<Real>* akVertex);

template<class Real> bool AxisTest(const Vector3<Real>& rkA, const Vector3<Real>& rkB, Real fA, Real fB, Real fC,
                                   Real fD, Real& rfT0, Real& rfT1, Real fTMax);
template<class Real> bool AxisFind(const Vector3<Real>& rkA0, const Vector3<Real>& rkA1,
                                   const ContactConfig<Real>& rkC0, const ContactConfig<Real>& rkC1,
                                   ContactSide& reSide, ContactConfig<Real>& rkOut0, ContactConfig<Real>& rkOut1,
                                   Real& rfT0, Real& rfT1, Real fTMax);

}  // namespace Wml

template<class Real> bool FindSphereVertexIntersection(const Wml::Vector3<Real>& rkP, const Wml::Sphere3<Real>& rkS,
                                                       const Wml::Vector3<Real>& rkA, const Wml::Vector3<Real>& rkB,
                                                       Real& rfT, Real fTMax, int& riNum, Wml::Vector3<Real>* akPt);
template<class Real> bool FindTriSphrCoplanarIntersection(int i, const Wml::Vector3<Real>* akTri,
                                                          const Wml::Vector3<Real>& rkA, const Wml::Vector3<Real>& rkB,
                                                          const Wml::Vector3<Real>& rkC, const Wml::Sphere3<Real>& rkS,
                                                          const Wml::Vector3<Real>& rkD, const Wml::Vector3<Real>& rkE,
                                                          Real& rfT, Real fTMax, int& riNum, Wml::Vector3<Real>* akPt);


extern Wml::Vector3<float> lbl_804A0E68;             // shared default vector, source of the copy ctors

#define TRI_ORIGIN(t) (*(const Wml::Vector3<float>*)fn_80010C4C((void*)&(t)))
#define TRI_EDGE0(t) (*(const Wml::Vector3<float>*)fn_80010C58((void*)&(t)))
#define TRI_EDGE1(t) (*(const Wml::Vector3<float>*)fn_80010C68((void*)&(t)))
#define SPH_CENTER(s) (*(const Wml::Vector3<float>*)fn_80010BF4((void*)&(s)))
#define SPH_RADIUS(s) (*(const float*)fn_80010C00((void*)&(s)))
#define SEG_ORIGIN(g) (*(Wml::Vector3<float>*)fn_80010B98((void*)&(g)))
#define SEG_DIRECTION(g) (*(Wml::Vector3<float>*)fn_80010BA0((void*)&(g)))

// 8000CF78: moving triangle against moving sphere (Wild Magic IntrTri3Sph3, Ubisoft variant).
// Sphere already cutting the triangle plane: edge tests decide between the edge segments (FindIntersection on a
// Segment3) and the coplanar edge sweeps; a sphere centre inside all three edge planes is reported as rfTFirst = -1,
// riQuantity = 666 with the centre projected onto the plane. Otherwise the nearest sphere point is swept to the plane
// and the hit point is classified against the edges (face hit, edge segment or vertex).
template<> bool Wml::FindIntersection<float>(const Wml::Triangle3<float>& rkTri,
                                             const Wml::Vector3<float>& rkTriVelocity,
                                             const Wml::Sphere3<float>& rkSphere,
                                             const Wml::Vector3<float>& rkSphVelocity, float& rfTFirst, float fTMax,
                                             int& riQuantity, Wml::Vector3<float>* akP) {
    Wml::Vector3<float> akV[3] = {TRI_ORIGIN(rkTri), TRI_ORIGIN(rkTri) + TRI_EDGE0(rkTri),
                                  TRI_ORIGIN(rkTri) + TRI_EDGE1(rkTri)};
    Wml::Vector3<float> akE[3] = {akV[1] - akV[0], akV[2] - akV[1], akV[0] - akV[2]};
    rfTFirst = 0.0f;
    Wml::Vector3<float> kN = akE[1].Cross(akE[0]);
    float fNdC = kN.Dot(SPH_CENTER(rkSphere));
    float fNormRadiusSqr = kN.SquaredLength() * SPH_RADIUS(rkSphere) * SPH_RADIUS(rkSphere);
    float fNdT = kN.Dot(akV[0]);
    float fDist = fNdC - fNdT;
    Wml::Vector3<float> akExN[3] = {akE[0].Cross(kN), akE[1].Cross(kN), akE[2].Cross(kN)};
    Wml::Segment3<float> kTestSeg;

    if (fDist * fDist <= fNormRadiusSqr) {
        float afDist[3];
        bool abInside[3];
        for (int i = 0; i < 3; i++) {
            afDist[i] = akExN[i].Dot(SPH_CENTER(rkSphere)) - akExN[i].Dot(akV[i]);
            abInside[i] = afDist[i] >= 0.0f;
        }
        if (abInside[0]) {
            if (abInside[1]) {
                if (abInside[2]) {
                    Wml::Vector3<float> kPoint;
                    Wml::Vector3<float> kNormal;
                    Wml::Vector3<float> kVel(rkSphVelocity - rkTriVelocity);
                    Wml::Vector3<float> kUnused;
                    kNormal = kN;
                    kNormal.Normalize();
                    kPoint = SPH_CENTER(rkSphere) + SPH_RADIUS(rkSphere) * kNormal;
                    float fPlane = kNormal.Dot(akV[0]);
                    float fDiff = fPlane - kNormal.Dot(kPoint);
                    rfTFirst = -1.0f;
                    riQuantity = 666;
                    akP[0] = kPoint + fDiff * kNormal;
                    return true;
                }
                SEG_ORIGIN(kTestSeg) = akV[2];
                SEG_DIRECTION(kTestSeg) = akE[2];
                return Wml::FindIntersection<float>(kTestSeg, rkTriVelocity, rkSphere, rkSphVelocity, rfTFirst, fTMax,
                                                    riQuantity, akP, kN);
            }
            if (abInside[2]) {
                SEG_ORIGIN(kTestSeg) = akV[1];
                SEG_DIRECTION(kTestSeg) = akE[1];
                return Wml::FindIntersection<float>(kTestSeg, rkTriVelocity, rkSphere, rkSphVelocity, rfTFirst, fTMax,
                                                    riQuantity, akP, kN);
            }
            return FindTriSphrCoplanarIntersection<float>(2, akV, kN, akExN[2], akE[2], rkSphere, rkTriVelocity,
                                                          rkSphVelocity, rfTFirst, fTMax, riQuantity, akP);
        }
        if (abInside[1]) {
            if (abInside[2]) {
                SEG_ORIGIN(kTestSeg) = akV[0];
                SEG_DIRECTION(kTestSeg) = akE[0];
                return Wml::FindIntersection<float>(kTestSeg, rkTriVelocity, rkSphere, rkSphVelocity, rfTFirst, fTMax,
                                                    riQuantity, akP, kN);
            }
            return FindTriSphrCoplanarIntersection<float>(0, akV, kN, akExN[0], akE[0], rkSphere, rkTriVelocity,
                                                          rkSphVelocity, rfTFirst, fTMax, riQuantity, akP);
        }
        if (abInside[2]) {
            return FindTriSphrCoplanarIntersection<float>(1, akV, kN, akExN[1], akE[1], rkSphere, rkTriVelocity,
                                                          rkSphVelocity, rfTFirst, fTMax, riQuantity, akP);
        }
        return false;
    }

    Wml::Vector3<float> kVel(rkSphVelocity - rkTriVelocity);
    kN.Normalize();
    Wml::Vector3<float> kSpherePoint;
    if (fNdC > fNdT) {
        if (kVel.Dot(kN) >= 0.0f) return false;
        kSpherePoint = SPH_CENTER(rkSphere) - SPH_RADIUS(rkSphere) * kN;
    } else {
        if (kVel.Dot(kN) <= 0.0f) return false;
        kSpherePoint = SPH_CENTER(rkSphere) + SPH_RADIUS(rkSphere) * kN;
    }
    float fPlane = kN.Dot(akV[0]);
    float fPoint = kN.Dot(kSpherePoint);
    float fT = (fPlane - fPoint) / kN.Dot(kVel);
    Wml::Vector3<float> kIntr(kSpherePoint + fT * kVel);
    bool abInside[3];
    for (int i = 0; i < 3; i++) {
        abInside[i] = akExN[i].Dot(kIntr) >= akExN[i].Dot(akV[i]);
    }
    if (abInside[0]) {
        if (abInside[1]) {
            if (abInside[2]) {
                if (fT > fTMax) return false;
                rfTFirst = fT;
                riQuantity = 1;
                akP[0] = kIntr + fT * rkTriVelocity;
                return true;
            }
            SEG_ORIGIN(kTestSeg) = akV[2];
            SEG_DIRECTION(kTestSeg) = akE[2];
            return Wml::FindIntersection<float>(kTestSeg, rkTriVelocity, rkSphere, rkSphVelocity, rfTFirst, fTMax,
                                                riQuantity, akP, kN);
        }
        if (abInside[2]) {
            SEG_ORIGIN(kTestSeg) = akV[1];
            SEG_DIRECTION(kTestSeg) = akE[1];
            return Wml::FindIntersection<float>(kTestSeg, rkTriVelocity, rkSphere, rkSphVelocity, rfTFirst, fTMax,
                                                riQuantity, akP, kN);
        }
        return FindSphereVertexIntersection<float>(akV[2], rkSphere, rkSphVelocity, rkTriVelocity, rfTFirst, fTMax,
                                                   riQuantity, akP);
    }
    if (abInside[1]) {
        if (abInside[2]) {
            SEG_ORIGIN(kTestSeg) = akV[0];
            SEG_DIRECTION(kTestSeg) = akE[0];
            return Wml::FindIntersection<float>(kTestSeg, rkTriVelocity, rkSphere, rkSphVelocity, rfTFirst, fTMax,
                                                riQuantity, akP, kN);
        }
        return FindSphereVertexIntersection<float>(akV[0], rkSphere, rkSphVelocity, rkTriVelocity, rfTFirst, fTMax,
                                                   riQuantity, akP);
    }
    if (abInside[2]) {
        return FindSphereVertexIntersection<float>(akV[1], rkSphere, rkSphVelocity, rkTriVelocity, rfTFirst, fTMax,
                                                   riQuantity, akP);
    }
    return false;
}

// 8000D8A4: swept vertex P + t*B against sphere; the first root is the contact time and point
template<> bool FindSphereVertexIntersection<float>(const Wml::Vector3<float>& rkP, const Wml::Sphere3<float>& rkS,
                                                    const Wml::Vector3<float>& rkA, const Wml::Vector3<float>& rkB,
                                                    float& rfT, float fTMax, int& riNum, Wml::Vector3<float>* akPt) {
    Wml::Vector3<float> kD(rkA - rkB);
    Wml::Vector3<float> kCP3(*(Wml::Vector3<float>*)fn_80010BF4((void*)&rkS) - rkP);
    Wml::Vector3<float> kCross = kCP3.Cross(kD);
    float fR2 = *(float*)fn_80010C00((void*)&rkS) * *(float*)fn_80010C00((void*)&rkS);
    float fDSq = kD.SquaredLength();
    if (kCross.SquaredLength() > fR2 * fDSq) return false;
    float fDot = kCP3.Dot(kD);
    float fA = kCP3.SquaredLength() - fR2;
    float fDisc = fDot * fDot - fDSq * fA;
    float fAbsD = Wml::Math<float>::FAbs(fDisc);
    if (fAbsD == 0.0f) return false;
    float fS = Wml::Math<float>::InvSqrt(fAbsD);
    rfT = (fA * fS) / (1.0f - fDot * fS);
    if (rfT > fTMax) return false;
    riNum = 1;
    akPt[0] = rkP + rfT * rkB;
    return true;
}

// 8000DA6C: edge i of triangle akTri swept against sphere rkS (coplanar case); the segment is fed to FindIntersection
template<> bool FindTriSphrCoplanarIntersection<float>(int i, const Wml::Vector3<float>* akTri,
                                                       const Wml::Vector3<float>& rkA, const Wml::Vector3<float>& rkB,
                                                       const Wml::Vector3<float>& rkC, const Wml::Sphere3<float>& rkS,
                                                       const Wml::Vector3<float>& rkD, const Wml::Vector3<float>& rkE,
                                                       float& rfT, float fTMax, int& riNum, Wml::Vector3<float>* akPt) {
    Wml::Vector3<float> kPC(akTri[i] - *(Wml::Vector3<float>*)fn_80010BF4((void*)&rkS));
    float fR2 = *(float*)fn_80010C00((void*)&rkS) * *(float*)fn_80010C00((void*)&rkS);
    if (kPC.SquaredLength() < fR2) {
        rfT = 0.0f;
        return false;
    }
    Wml::Vector3<float> kED3(rkE - rkD);
    if (kED3.Dot(kPC) <= 0.0f) return false;
    float fBP = rkB.Dot(akTri[i]);
    float fBC = rkB.Dot(*(Wml::Vector3<float>*)fn_80010BF4((void*)&rkS));
    float fDen = rkB.Dot(kED3);
    if (fDen == 0.0f) fDen = 0.0000001f;
    Wml::Vector3<float> kX3(*(Wml::Vector3<float>*)fn_80010BF4((void*)&rkS) + ((fBP - fBC) / fDen) * kED3);
    float fCP = rkC.Dot(akTri[i]);
    float fCX = rkC.Dot(kX3);
    Wml::Segment3<float> kSeg;
    if (fCX >= fCP) {
        *(Wml::Vector3<float>*)fn_80010B98((void*)&kSeg) = akTri[i];
        *(Wml::Vector3<float>*)fn_80010BA0((void*)&kSeg) = akTri[(i + 1) % 3] - akTri[i];
    } else {
        if (i != 0) {
            *(Wml::Vector3<float>*)fn_80010B98((void*)&kSeg) = akTri[i - 1];
        } else {
            *(Wml::Vector3<float>*)fn_80010B98((void*)&kSeg) = akTri[2];
        }
        *(Wml::Vector3<float>*)fn_80010BA0((void*)&kSeg) = akTri[i] - *(Wml::Vector3<float>*)fn_80010B98((void*)&kSeg);
    }
    return Wml::FindIntersection<float>(kSeg, rkD, rkS, rkE, rfT, fTMax, riNum, akPt, rkA);
}

// 8000DD2C: separating-axis test of two moving intervals [fUMin,fUMax] (static) and [fVMin,fVMax] moving at
// rkAxis.rkVel; narrows [rfTFirst, rfTLast]. Note: in the disjoint cases the last time is only taken when it is
// below fTMax (not below rfTLast), as in this Wild Magic version.
template<> bool Wml::AxisTest<float>(const Wml::Vector3<float>& rkVel, const Wml::Vector3<float>& rkAxis,
                                     float fUMin, float fUMax, float fVMin, float fVMax, float& rfTFirst,
                                     float& rfTLast, float fTMax) {
    float fSpeed = rkAxis.Dot(rkVel);
    float fT;
    if (fVMax < fUMin) {
        if (fSpeed <= 0.0f) return false;
        fT = (fUMin - fVMax) / fSpeed;
        if (fT > rfTFirst) rfTFirst = fT;
        if (rfTFirst > fTMax) return false;
        fT = (fUMax - fVMin) / fSpeed;
        if (fT < fTMax) rfTLast = fT;
        if (rfTFirst > rfTLast) return false;
    } else if (fUMax < fVMin) {
        if (fSpeed >= 0.0f) return false;
        fT = (fUMax - fVMin) / fSpeed;
        if (fT > rfTFirst) rfTFirst = fT;
        if (rfTFirst > fTMax) return false;
        fT = (fUMin - fVMax) / fSpeed;
        if (fT < fTMax) rfTLast = fT;
        if (rfTFirst > rfTLast) return false;
    } else {
        if (fSpeed > 0.0f) {
            fT = (fUMax - fVMin) / fSpeed;
            if (fT < rfTLast) rfTLast = fT;
            if (rfTFirst > rfTLast) return false;
        } else if (fSpeed < 0.0f) {
            fT = (fUMin - fVMax) / fSpeed;
            if (fT < rfTLast) rfTLast = fT;
            if (rfTFirst > rfTLast) return false;
        }
    }
    return true;
}

// 8000DF4C: AxisTest on two contact configurations; when the first contact time grows it records the side
// (CS_LEFT: V reaches U from the left, CS_RIGHT: from the right) and copies both configurations to the outputs.
template<> bool Wml::AxisFind<float>(const Wml::Vector3<float>& rkVel, const Wml::Vector3<float>& rkAxis,
                                     const Wml::ContactConfig<float>& rkCfgU, const Wml::ContactConfig<float>& rkCfgV,
                                     Wml::ContactSide& reSide, Wml::ContactConfig<float>& rkTUC,
                                     Wml::ContactConfig<float>& rkTVC, float& rfTFirst, float& rfTLast,
                                     float fTMax) {
    float fSpeed = rkAxis.Dot(rkVel);
    float fT;
    if (rkCfgV.m_fMax < rkCfgU.m_fMin) {
        if (fSpeed <= 0.0f) return false;
        fT = (rkCfgU.m_fMin - rkCfgV.m_fMax) / fSpeed;
        if (fT > rfTFirst) {
            rfTFirst = fT;
            reSide = CS_LEFT;
            rkTUC = rkCfgU;
            rkTVC = rkCfgV;
        }
        if (rfTFirst > fTMax) return false;
        fT = (rkCfgU.m_fMax - rkCfgV.m_fMin) / fSpeed;
        if (fT < fTMax) rfTLast = fT;
        if (rfTFirst > rfTLast) return false;
    } else if (rkCfgU.m_fMax < rkCfgV.m_fMin) {
        if (fSpeed >= 0.0f) return false;
        fT = (rkCfgU.m_fMax - rkCfgV.m_fMin) / fSpeed;
        if (fT > rfTFirst) {
            rfTFirst = fT;
            reSide = CS_RIGHT;
            rkTUC = rkCfgU;
            rkTVC = rkCfgV;
        }
        if (rfTFirst > fTMax) return false;
        fT = (rkCfgU.m_fMin - rkCfgV.m_fMax) / fSpeed;
        if (fT < fTMax) rfTLast = fT;
        if (rfTFirst > rfTLast) return false;
    } else {
        if (fSpeed > 0.0f) {
            fT = (rkCfgU.m_fMax - rkCfgV.m_fMin) / fSpeed;
            if (fT < rfTLast) rfTLast = fT;
            if (rfTFirst > rfTLast) return false;
        } else if (fSpeed < 0.0f) {
            fT = (rkCfgU.m_fMin - rkCfgV.m_fMax) / fSpeed;
            if (fT < rfTLast) rfTLast = fT;
            if (rfTFirst > rfTLast) return false;
        }
    }
    return true;
}

// 8000E198: Wml::ContactConfig<float>::operator= is compiler-generated (see the class).

// 8000E1D8: Sutherland-Hodgman clip of a convex polygon (or a segment when riQuantity == 2) against the
// half-space rkN.X - fConstant >= 0 (the test is biased by |fConstant| * 1e-7 towards the positive side).
// The clipped polygon (at most 8 vertices) is written back to akP and its vertex count to riQuantity.
template<> void Wml::ClipConvexPolygonAgainstPlane<float>(const Wml::Vector3<float>& rkNormal, float fConstant,
                                                          int& riQuantity, Wml::Vector3<float>* akP) {
    int iQuantity = riQuantity;
    int iPositive = 0, iNegative = 0, iPIndex = -1;
    float afTest[8];
    int i;
    for (i = 0; i < riQuantity; i++) {
        afTest[i] = rkNormal.Dot(akP[i]) - fConstant + 0.0000001f * Wml::Math<float>::FAbs(fConstant);
        if (afTest[i] >= 0.0f) {
            iPositive++;
            if (iPIndex < 0) iPIndex = i;
        } else {
            iNegative++;
        }
    }

    if (riQuantity == 2) {
        if (iPositive > 0) {
            if (iNegative > 0) {
                int iClip;
                if (iPIndex == 0) {
                    iClip = 1;
                } else {
                    iClip = 0;
                }
                float fT = afTest[iPIndex] / (afTest[iPIndex] - afTest[iClip]);
                akP[iClip] = akP[iPIndex] + fT * (akP[iClip] - akP[iPIndex]);
            }
        } else {
            riQuantity = 0;
        }
    } else {
        if (iPositive > 0) {
            if (iNegative > 0) {
                Wml::Vector3<float> akCV[8];
                int iCQuantity = 0, iCur, iPrv;
                float fT;
                if (iPIndex > 0) {
                    iCur = iPIndex;
                    iPrv = iCur - 1;
                    fT = afTest[iCur] / (afTest[iCur] - afTest[iPrv]);
                    akCV[iCQuantity++] = akP[iCur] + fT * (akP[iPrv] - akP[iCur]);
                    while (iCur < iQuantity && afTest[iCur] >= 0.0f) akCV[iCQuantity++] = akP[iCur++];
                    if (iCur < iQuantity) {
                        iPrv = iCur - 1;
                    } else {
                        iCur = 0;
                        iPrv = iQuantity - 1;
                    }
                    fT = afTest[iCur] / (afTest[iCur] - afTest[iPrv]);
                    akCV[iCQuantity++] = akP[iCur] + fT * (akP[iPrv] - akP[iCur]);
                } else {
                    iCur = 0;
                    while (iCur < iQuantity && afTest[iCur] >= 0.0f) akCV[iCQuantity++] = akP[iCur++];
                    iPrv = iCur - 1;
                    fT = afTest[iCur] / (afTest[iCur] - afTest[iPrv]);
                    akCV[iCQuantity++] = akP[iCur] + fT * (akP[iPrv] - akP[iCur]);
                    while (iCur < iQuantity && afTest[iCur] < 0.0f) iCur++;
                    if (iCur < iQuantity) {
                        iPrv = iCur - 1;
                        fT = afTest[iCur] / (afTest[iCur] - afTest[iPrv]);
                        akCV[iCQuantity++] = akP[iCur] + fT * (akP[iPrv] - akP[iCur]);
                        while (iCur < iQuantity && afTest[iCur] >= 0.0f) akCV[iCQuantity++] = akP[iCur++];
                    } else {
                        iPrv = iQuantity - 1;
                        fT = afTest[0] / (afTest[0] - afTest[iPrv]);
                        akCV[iCQuantity++] = akP[0] + fT * (akP[iPrv] - akP[0]);
                    }
                }
                iQuantity = iCQuantity;
                memcpy(akP, akCV, iCQuantity * sizeof(Wml::Vector3<float>));
            }
            riQuantity = iQuantity;
        } else {
            riQuantity = 0;
        }
    }
}

// 8000E768: projection interval of a box onto rkAxis
template<> void Wml::BoxProjection<float>(const Wml::Vector3<float>& rkAxis, const Wml::Box3<float>& rkBox,
                                          float& rfMin, float& rfMax) {
    float fOrigin = rkAxis.Dot(*(const Wml::Vector3<float>*)fn_80007604((void*)&rkBox));
    float fMaximumExtent = Wml::Math<float>::FAbs(rkBox.Extent(0) * rkAxis.Dot(rkBox.Axis(0))) +
                           Wml::Math<float>::FAbs(rkBox.Extent(1) * rkAxis.Dot(rkBox.Axis(1))) +
                           Wml::Math<float>::FAbs(rkBox.Extent(2) * rkAxis.Dot(rkBox.Axis(2)));
    rfMin = fOrigin - fMaximumExtent;
    rfMax = fOrigin + fMaximumExtent;
}

// 8000E8B0: projection of a box onto rkAxis. m_iMap: 6 = face (4 vertices each side), 7 = edge (2 each side),
// 8 = corner (1 each side); m_aiIndex lists the box corners (bit 0/1/2 = sign along axis 0/1/2) in order,
// the lowest-projecting ones first; m_fMin/m_fMax the projection interval.
template<> void Wml::GetBoxConfiguration<float>(const Wml::Vector3<float>& rkAxis, const Wml::Box3<float>& rkBox,
                                                Wml::ContactConfig<float>& rkConfig) {
    float afAxis[3] = {rkAxis.Dot(rkBox.Axis(0)), rkAxis.Dot(rkBox.Axis(1)), rkAxis.Dot(rkBox.Axis(2))};
    float afAAxis[3] = {Wml::Math<float>::FAbs(afAxis[0]), Wml::Math<float>::FAbs(afAxis[1]),
                        Wml::Math<float>::FAbs(afAxis[2])};
    float fMaxProjectedExtent;

    if (afAAxis[0] < 0.0000001f) {
        if (afAAxis[1] < 0.0000001f) {
            rkConfig.m_iMap = 6;
            fMaxProjectedExtent = afAAxis[2] * rkBox.Extent(2);
            if (afAxis[2] > 0.0f) {
                rkConfig.m_aiIndex[0] = 0;
                rkConfig.m_aiIndex[1] = 1;
                rkConfig.m_aiIndex[2] = 3;
                rkConfig.m_aiIndex[3] = 2;
                rkConfig.m_aiIndex[4] = 6;
                rkConfig.m_aiIndex[5] = 7;
                rkConfig.m_aiIndex[6] = 5;
                rkConfig.m_aiIndex[7] = 4;
            } else {
                rkConfig.m_aiIndex[0] = 6;
                rkConfig.m_aiIndex[1] = 7;
                rkConfig.m_aiIndex[2] = 5;
                rkConfig.m_aiIndex[3] = 4;
                rkConfig.m_aiIndex[4] = 0;
                rkConfig.m_aiIndex[5] = 1;
                rkConfig.m_aiIndex[6] = 3;
                rkConfig.m_aiIndex[7] = 2;
            }
        } else if (afAAxis[2] < 0.0000001f) {
            rkConfig.m_iMap = 6;
            fMaxProjectedExtent = afAAxis[1] * rkBox.Extent(1);
            if (afAxis[1] > 0.0f) {
                rkConfig.m_aiIndex[0] = 4;
                rkConfig.m_aiIndex[1] = 5;
                rkConfig.m_aiIndex[2] = 1;
                rkConfig.m_aiIndex[3] = 0;
                rkConfig.m_aiIndex[4] = 2;
                rkConfig.m_aiIndex[5] = 3;
                rkConfig.m_aiIndex[6] = 7;
                rkConfig.m_aiIndex[7] = 6;
            } else {
                rkConfig.m_aiIndex[0] = 2;
                rkConfig.m_aiIndex[1] = 3;
                rkConfig.m_aiIndex[2] = 7;
                rkConfig.m_aiIndex[3] = 6;
                rkConfig.m_aiIndex[4] = 4;
                rkConfig.m_aiIndex[5] = 5;
                rkConfig.m_aiIndex[6] = 1;
                rkConfig.m_aiIndex[7] = 0;
            }
        } else {
            rkConfig.m_iMap = 7;
            fMaxProjectedExtent = afAAxis[1] * rkBox.Extent(1) + afAAxis[2] * rkBox.Extent(2);
            if (afAxis[1] > 0.0f) {
                if (afAxis[2] > 0.0f) {
                    rkConfig.m_aiIndex[0] = 0;
                    rkConfig.m_aiIndex[1] = 1;
                    rkConfig.m_aiIndex[6] = 6;
                    rkConfig.m_aiIndex[7] = 7;
                } else {
                    rkConfig.m_aiIndex[0] = 4;
                    rkConfig.m_aiIndex[1] = 5;
                    rkConfig.m_aiIndex[6] = 2;
                    rkConfig.m_aiIndex[7] = 3;
                }
            } else {
                if (afAxis[2] > 0.0f) {
                    rkConfig.m_aiIndex[0] = 2;
                    rkConfig.m_aiIndex[1] = 3;
                    rkConfig.m_aiIndex[6] = 4;
                    rkConfig.m_aiIndex[7] = 5;
                } else {
                    rkConfig.m_aiIndex[0] = 6;
                    rkConfig.m_aiIndex[1] = 7;
                    rkConfig.m_aiIndex[6] = 0;
                    rkConfig.m_aiIndex[7] = 1;
                }
            }
        }
    } else if (afAAxis[1] < 0.0000001f) {
        if (afAAxis[2] < 0.0000001f) {
            rkConfig.m_iMap = 6;
            fMaxProjectedExtent = afAAxis[0] * rkBox.Extent(0);
            if (afAxis[0] > 0.0f) {
                rkConfig.m_aiIndex[0] = 0;
                rkConfig.m_aiIndex[1] = 2;
                rkConfig.m_aiIndex[2] = 6;
                rkConfig.m_aiIndex[3] = 4;
                rkConfig.m_aiIndex[4] = 5;
                rkConfig.m_aiIndex[5] = 7;
                rkConfig.m_aiIndex[6] = 3;
                rkConfig.m_aiIndex[7] = 1;
            } else {
                rkConfig.m_aiIndex[4] = 0;
                rkConfig.m_aiIndex[5] = 2;
                rkConfig.m_aiIndex[6] = 6;
                rkConfig.m_aiIndex[7] = 4;
                rkConfig.m_aiIndex[0] = 5;
                rkConfig.m_aiIndex[1] = 7;
                rkConfig.m_aiIndex[2] = 3;
                rkConfig.m_aiIndex[3] = 1;
            }
        } else {
            rkConfig.m_iMap = 7;
            fMaxProjectedExtent = afAAxis[0] * rkBox.Extent(0) + afAAxis[2] * rkBox.Extent(2);
            if (afAxis[0] > 0.0f) {
                if (afAxis[2] > 0.0f) {
                    rkConfig.m_aiIndex[0] = 0;
                    rkConfig.m_aiIndex[1] = 2;
                    rkConfig.m_aiIndex[6] = 5;
                    rkConfig.m_aiIndex[7] = 7;
                } else {
                    rkConfig.m_aiIndex[0] = 4;
                    rkConfig.m_aiIndex[1] = 6;
                    rkConfig.m_aiIndex[6] = 1;
                    rkConfig.m_aiIndex[7] = 3;
                }
            } else {
                if (afAxis[2] > 0.0f) {
                    rkConfig.m_aiIndex[0] = 1;
                    rkConfig.m_aiIndex[1] = 3;
                    rkConfig.m_aiIndex[6] = 4;
                    rkConfig.m_aiIndex[7] = 6;
                } else {
                    rkConfig.m_aiIndex[0] = 5;
                    rkConfig.m_aiIndex[1] = 7;
                    rkConfig.m_aiIndex[6] = 0;
                    rkConfig.m_aiIndex[7] = 2;
                }
            }
        }
    } else if (afAAxis[2] < 0.0000001f) {
        rkConfig.m_iMap = 7;
        fMaxProjectedExtent = afAAxis[0] * rkBox.Extent(0) + afAAxis[1] * rkBox.Extent(1);
        if (afAxis[0] > 0.0f) {
            if (afAxis[1] > 0.0f) {
                rkConfig.m_aiIndex[0] = 0;
                rkConfig.m_aiIndex[1] = 4;
                rkConfig.m_aiIndex[6] = 3;
                rkConfig.m_aiIndex[7] = 7;
            } else {
                rkConfig.m_aiIndex[0] = 2;
                rkConfig.m_aiIndex[1] = 6;
                rkConfig.m_aiIndex[6] = 1;
                rkConfig.m_aiIndex[7] = 5;
            }
        } else {
            if (afAxis[1] > 0.0f) {
                rkConfig.m_aiIndex[0] = 1;
                rkConfig.m_aiIndex[1] = 5;
                rkConfig.m_aiIndex[6] = 2;
                rkConfig.m_aiIndex[7] = 6;
            } else {
                rkConfig.m_aiIndex[0] = 3;
                rkConfig.m_aiIndex[1] = 7;
                rkConfig.m_aiIndex[6] = 0;
                rkConfig.m_aiIndex[7] = 4;
            }
        }
    } else {
        rkConfig.m_iMap = 8;
        fMaxProjectedExtent = afAAxis[0] * rkBox.Extent(0) + afAAxis[1] * rkBox.Extent(1) +
                              afAAxis[2] * rkBox.Extent(2);
        rkConfig.m_aiIndex[0] = (afAxis[0] > 0.0f ? 0 : 1) + (afAxis[1] > 0.0f ? 0 : 2) + (afAxis[2] > 0.0f ? 0 : 4);
        rkConfig.m_aiIndex[7] = 7 - rkConfig.m_aiIndex[0];
    }

    float fOrigin = rkAxis.Dot(*(const Wml::Vector3<float>*)fn_80007604((void*)&rkBox));
    rkConfig.m_fMin = fOrigin - fMaxProjectedExtent;
    rkConfig.m_fMax = fOrigin + fMaxProjectedExtent;
}

// 8000EF60
template<> void Wml::FindContactSetCoplanarLineRect<float>(const Wml::Vector3<float>* akSeg,
                                                           const Wml::Vector3<float>* akRect, int& riQuantity,
                                                           Wml::Vector3<float>* akOut) {
    riQuantity = 2;
    memcpy(akOut, akSeg, 2 * sizeof(Wml::Vector3<float>));
    int prev = 3;
    for (int k = 0; k < 4; k++) {
        Wml::Vector3<float> kN(akRect[k] - akRect[prev]);
        float fC = kN.Dot(akRect[prev]);
        Wml::ClipConvexPolygonAgainstPlane<float>(kN, fC, riQuantity, akOut);
        prev = k;
    }
}

// 8000F00C: corner i of the box (bit 2 -> axis 2, bit 1 -> axis 1, bit 0 -> axis 0; set = +, clear = -)
template<> Wml::Vector3<float> Wml::GetPoint<float>(int i, const Wml::Box3<float>& rkBox) {
    Wml::Vector3<float> kRet(*(const Wml::Vector3<float>*)fn_80007604((void*)&rkBox));
    if (i & 4) {
        kRet += rkBox.Extent(2) * rkBox.Axis(2);
    } else {
        kRet -= rkBox.Extent(2) * rkBox.Axis(2);
    }
    if (i & 2) {
        kRet += rkBox.Extent(1) * rkBox.Axis(1);
    } else {
        kRet -= rkBox.Extent(1) * rkBox.Axis(1);
    }
    if (i & 1) {
        kRet += rkBox.Extent(0) * rkBox.Axis(0);
    } else {
        kRet -= rkBox.Extent(0) * rkBox.Axis(0);
    }
    return kRet;
}

// 8000F1D8
template<> void Wml::LineProjection<float>(const Wml::Vector3<float>& rkP, const Wml::Vector3<float>* akLine,
                                           float& rfMin, float& rfMax) {
    float afD[2];
    afD[0] = rkP.Dot(akLine[0]);
    afD[1] = rkP.Dot(akLine[1]);
    rfMin = afD[0];
    rfMax = afD[0];
    if (afD[1] < rfMin) {
        rfMin = afD[1];
    } else if (afD[1] > afD[0]) {
        rfMax = afD[1];
    }
}

// 8000F25C
template<> void Wml::GetLineConfiguration<float>(const Wml::Vector3<float>& rkP, const Wml::Vector3<float>* akLine,
                                                 Wml::ContactConfig<float>& rkCfg) {
    float afD[2];
    afD[0] = rkP.Dot(akLine[0]);
    afD[1] = rkP.Dot(akLine[1]);
    if (Wml::Math<float>::FAbs(afD[1] - afD[0]) < 0.0000001f) {
        rkCfg.m_iMap = 0;
    } else {
        rkCfg.m_iMap = 1;
    }
    if (afD[0] < afD[1]) {
        rkCfg.m_fMin = afD[0];
        rkCfg.m_fMax = afD[1];
        rkCfg.m_aiIndex[0] = 0;
        rkCfg.m_aiIndex[1] = 1;
    } else {
        rkCfg.m_fMin = afD[1];
        rkCfg.m_fMax = afD[0];
        rkCfg.m_aiIndex[0] = 1;
        rkCfg.m_aiIndex[1] = 0;
    }
}

// 8000F320
template<> void Wml::FindContactSetColinearLines<float>(const Wml::Vector3<float>* akSeg,
                                                        const Wml::Vector3<float>* akLine, int& riQuantity,
                                                        Wml::Vector3<float>* akOut) {
    riQuantity = 2;
    memcpy(akOut, akSeg, 2 * sizeof(Wml::Vector3<float>));
    Wml::Vector3<float> kN(akLine[1] - akLine[0]);
    float fC = kN.Dot(akLine[0]);
    Wml::ClipConvexPolygonAgainstPlane<float>(kN, fC, riQuantity, akOut);
    kN = -kN;
    fC = kN.Dot(akLine[1]);
    Wml::ClipConvexPolygonAgainstPlane<float>(kN, fC, riQuantity, akOut);
}

// 8000F3D8: segment akLine crossing the plane (rkNormal, rkPt); the crossing point is the single output
template<> void Wml::FindContactSetLineThroughPlane<float>(const Wml::Vector3<float>* akLine,
                                                           const Wml::Vector3<float>& rkPt,
                                                           const Wml::Vector3<float>& rkNormal, int& riQuantity,
                                                           Wml::Vector3<float>* akOut) {
    riQuantity = 1;
    float fPlane = rkNormal.Dot(rkPt);
    float fA = rkNormal.Dot(akLine[0]);
    float fB = rkNormal.Dot(akLine[1]);
    float t = (fPlane - fA) / (fB - fA);
    akOut[0] = akLine[0] + t * (akLine[1] - akLine[0]);
}

// 8000F4B0
template<> void Wml::FindContactSetLinLin<float>(const Wml::Vector3<float>* akA, const Wml::Vector3<float>* akB,
                                                 int& riQuantity, Wml::Vector3<float>* akOut) {
    Wml::Vector3<float> kU(akA[1] - akA[0]);
    Wml::Vector3<float> kV(akB[1] - akB[0]);
    Wml::Vector3<float> kCross = kU.Cross(kV);
    float fUU = kU.SquaredLength();
    float fVV = kV.SquaredLength();
    float fCC = kCross.SquaredLength();
    if (fCC < fVV * (0.0000001f * fUU)) {
        FindContactSetColinearLines<float>(akA, akB, riQuantity, akOut);
    } else {
        FindContactSetLineThroughPlane<float>(akB, akA[0], kCross.Cross(akA[1] - akA[0]), riQuantity, akOut);
    }
}

// 8000F5EC
template<> void Wml::TriProjection<float>(const Wml::Vector3<float>& rkP, const Wml::Vector3<float>* akTri,
                                          float& rfMin, float& rfMax) {
    float afD[3];
    afD[0] = rkP.Dot(akTri[0]);
    afD[1] = rkP.Dot(akTri[1]);
    afD[2] = rkP.Dot(akTri[2]);
    rfMin = afD[0];
    rfMax = afD[0];
    if (afD[1] < rfMin) {
        rfMin = afD[1];
    } else if (afD[1] > afD[0]) {
        rfMax = afD[1];
    }
    if (afD[2] < rfMin) {
        rfMin = afD[2];
    } else if (afD[2] > rfMax) {
        rfMax = afD[2];
    }
}

// 8000F6A8: sorts the three vertex projections onto rkAxis. m_iMap is the tie pattern of the sorted projections
// (2 = all equal, 3 = two low + one high, 4 = one low + two high, 5 = all distinct), m_aiIndex[0..2] the vertex
// order from low to high, m_fMin/m_fMax the interval.
template<> void Wml::GetTriConfiguration<float>(const Wml::Vector3<float>& rkAxis, const Wml::Vector3<float>* akU,
                                                Wml::ContactConfig<float>& rkConfig) {
    float fD0 = rkAxis.Dot(akU[0]);
    float fD1 = rkAxis.Dot(akU[1]);
    float fD2 = rkAxis.Dot(akU[2]);
    if (fD0 <= fD1) {
        if (fD1 <= fD2) {
            if (fD0 != fD1) {
                if (fD1 != fD2) {
                    rkConfig.m_iMap = 5;
                } else {
                    rkConfig.m_iMap = 4;
                }
            } else {
                if (fD1 != fD2) {
                    rkConfig.m_iMap = 3;
                } else {
                    rkConfig.m_iMap = 2;
                }
            }
            rkConfig.m_aiIndex[0] = 0;
            rkConfig.m_aiIndex[1] = 1;
            rkConfig.m_aiIndex[2] = 2;
            rkConfig.m_fMin = fD0;
            rkConfig.m_fMax = fD2;
        } else if (fD0 <= fD2) {
            if (fD0 != fD2) {
                rkConfig.m_iMap = 5;
                rkConfig.m_aiIndex[0] = 0;
                rkConfig.m_aiIndex[1] = 2;
                rkConfig.m_aiIndex[2] = 1;
            } else {
                rkConfig.m_iMap = 3;
                rkConfig.m_aiIndex[0] = 2;
                rkConfig.m_aiIndex[1] = 0;
                rkConfig.m_aiIndex[2] = 1;
            }
            rkConfig.m_fMin = fD0;
            rkConfig.m_fMax = fD1;
        } else {
            if (fD0 != fD1) {
                rkConfig.m_iMap = 5;
            } else {
                rkConfig.m_iMap = 4;
            }
            rkConfig.m_aiIndex[0] = 2;
            rkConfig.m_aiIndex[1] = 0;
            rkConfig.m_aiIndex[2] = 1;
            rkConfig.m_fMin = fD2;
            rkConfig.m_fMax = fD1;
        }
    } else {
        if (fD2 <= fD1) {
            if (fD2 != fD1) {
                rkConfig.m_iMap = 5;
                rkConfig.m_aiIndex[0] = 2;
                rkConfig.m_aiIndex[1] = 1;
                rkConfig.m_aiIndex[2] = 0;
            } else {
                rkConfig.m_iMap = 3;
                rkConfig.m_aiIndex[0] = 1;
                rkConfig.m_aiIndex[1] = 2;
                rkConfig.m_aiIndex[2] = 0;
            }
            rkConfig.m_fMin = fD2;
            rkConfig.m_fMax = fD0;
        } else if (fD2 <= fD0) {
            if (fD2 != fD0) {
                rkConfig.m_iMap = 5;
            } else {
                rkConfig.m_iMap = 4;
            }
            rkConfig.m_aiIndex[0] = 1;
            rkConfig.m_aiIndex[1] = 2;
            rkConfig.m_aiIndex[2] = 0;
            rkConfig.m_fMin = fD1;
            rkConfig.m_fMax = fD0;
        } else {
            rkConfig.m_iMap = 5;
            rkConfig.m_aiIndex[0] = 1;
            rkConfig.m_aiIndex[1] = 0;
            rkConfig.m_aiIndex[2] = 2;
            rkConfig.m_fMin = fD1;
            rkConfig.m_fMax = fD2;
        }
    }
}

// 8000F908
template<> void Wml::FindContactSetColinearLineTri<float>(const Wml::Vector3<float>* akSeg,
                                                          const Wml::Vector3<float>* akTri, int& riQuantity,
                                                          Wml::Vector3<float>* akOut) {
    riQuantity = 2;
    memcpy(akOut, akSeg, 2 * sizeof(Wml::Vector3<float>));
    Wml::Vector3<float> akSide[3] = {akTri[1] - akTri[0], akTri[2] - akTri[1], akTri[0] - akTri[2]};
    Wml::Vector3<float> kN = akSide[0].Cross(akSide[1]);
    for (int i = 0; i < 3; i++) {
        Wml::Vector3<float> kPlane = kN.Cross(akSide[i]);
        float fC = kPlane.Dot(akTri[i]);
        Wml::ClipConvexPolygonAgainstPlane<float>(kPlane, fC, riQuantity, akOut);
    }
}

// 8000FA00
template<> Wml::Line3<float>::Line3() : m_kOrigin(lbl_804A0E68), m_kDirection(lbl_804A0E68) {}

// 8000FA44-8000FA4C: Line3 Origin / Origin const / Direction accessors
extern "C" void* fn_8000FA44(void* self) { return self; }
extern "C" void* fn_8000FA48(void* self) { return self; }
extern "C" void* fn_8000FA4C(void* self) { return (char*)self + 0xC; }
