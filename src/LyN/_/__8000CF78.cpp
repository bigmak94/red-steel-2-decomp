// Wild Magic contact sets and intersection tests (Wml::FindIntersection, AxisTest, AxisFind, ContactConfig, ...),
// 8000CF78-8000FA50 (packet D0517). Line3 ctor and accessors at the end.
// Not written: 8000CF78 FindIntersection<float>(Triangle3, ...) (2348 bytes), status missing.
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

// ContactConfig: 9 words of vertex data (copied as words), then the projection interval.
template<class Real> class ContactConfig {
public:
    ContactConfig& operator=(const ContactConfig& rkC);
    unsigned long m_aulData[9];
    Real m_fMin;                                      // 0x24
    Real m_fMax;                                      // 0x28
};

enum ContactSide { CS_LEFT = 0, CS_RIGHT = 1 };

template<class Real> bool FindIntersection(const Segment3<Real>& rkSeg, const Vector3<Real>& rkD, const Sphere3<Real>& rkS,
                                           const Vector3<Real>& rkE, Real& rfT, Real fTMax, int& riNum,
                                           Vector3<Real>* akPt, const Vector3<Real>& rkA);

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

// NONMATCHING: 81% logic follows the asm; the discriminant/root block is scheduled differently and the frame is larger
// 8000D8A4: swept vertex P + t*B against sphere; the first root is the contact time and point
template<> bool FindSphereVertexIntersection<float>(const Wml::Vector3<float>& rkP, const Wml::Sphere3<float>& rkS,
                                                    const Wml::Vector3<float>& rkA, const Wml::Vector3<float>& rkB,
                                                    float& rfT, float fTMax, int& riNum, Wml::Vector3<float>* akPt) {
    Wml::Vector<3, float> kAB = rkA - rkB;
    Wml::Vector3<float> kD(kAB);
    Wml::Vector<3, float> kCP = *(Wml::Vector3<float>*)fn_80010BF4((void*)&rkS) - rkP;
    Wml::Vector3<float> kCP3(kCP);
    Wml::Vector3<float> kCross = kCP3.Cross(kD);
    float fR = *(float*)fn_80010C00((void*)&rkS);
    float fR2 = fR * fR;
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
    Wml::Vector<3, float> kOff = rfT * rkB;
    akPt[0] = rkP + kOff;
    return true;
}

// NONMATCHING: 70% logic follows the asm; the Segment3 temporaries and the FindIntersection call site are laid out differently
// 8000DA6C: edge i of triangle akTri swept against sphere rkS (coplanar case); the segment is fed to FindIntersection
template<> bool FindTriSphrCoplanarIntersection<float>(int i, const Wml::Vector3<float>* akTri,
                                                       const Wml::Vector3<float>& rkA, const Wml::Vector3<float>& rkB,
                                                       const Wml::Vector3<float>& rkC, const Wml::Sphere3<float>& rkS,
                                                       const Wml::Vector3<float>& rkD, const Wml::Vector3<float>& rkE,
                                                       float& rfT, float fTMax, int& riNum, Wml::Vector3<float>* akPt) {
    Wml::Vector<3, float> kDiff = akTri[i] - *(Wml::Vector3<float>*)fn_80010BF4((void*)&rkS);
    Wml::Vector3<float> kPC(kDiff);
    float fR = *(float*)fn_80010C00((void*)&rkS);
    float fR2 = fR * fR;
    if (kPC.SquaredLength() < fR2) {
        rfT = 0.0f;
        return false;
    }
    Wml::Vector<3, float> kED = rkE - rkD;
    Wml::Vector3<float> kED3(kED);
    if (kED3.Dot(kPC) <= 0.0f) return false;
    float fBP = rkB.Dot(akTri[i]);
    float fBC = rkB.Dot(*(Wml::Vector3<float>*)fn_80010BF4((void*)&rkS));
    float fDen = rkB.Dot(kED3);
    if (fDen == 0.0f) fDen = 0.0000001f;
    Wml::Vector<3, float> kT = ((fBP - fBC) / fDen) * kED3;
    Wml::Vector<3, float> kX = *(Wml::Vector3<float>*)fn_80010BF4((void*)&rkS) + kT;
    Wml::Vector3<float> kX3(kX);
    float fCP = rkC.Dot(akTri[i]);
    float fCX = rkC.Dot(kX3);
    Wml::Segment3<float> kSeg;
    if (fCX >= fCP) {
        kSeg.m_kOrigin = akTri[i];
        Wml::Vector<3, float> kDir = akTri[(i + 1) % 3] - akTri[i];
        kSeg.m_kDirection = kDir;
    } else {
        if (i != 0) {
            kSeg.m_kOrigin = akTri[i - 1];
        } else {
            kSeg.m_kOrigin = akTri[2];
        }
        Wml::Vector<3, float> kDir = akTri[i] - kSeg.m_kOrigin;
        kSeg.m_kDirection = kDir;
    }
    return Wml::FindIntersection<float>(kSeg, rkD, rkS, rkE, rfT, fTMax, riNum, akPt, rkA);
}

// NONMATCHING: 92% interval return layout differs (ble/li shared exit), logic verified
// 8000DD2C: interval overlap of [fA,fB] and [fC,fD] along rkA, rkB, with the times rfT0 (entry) and rfT1 (exit)
template<> bool Wml::AxisTest<float>(const Wml::Vector3<float>& rkA, const Wml::Vector3<float>& rkB, float fA,
                                     float fB, float fC, float fD, float& rfT0, float& rfT1, float fTMax) {
    float fDot = rkB.Dot(rkA);
    if (fD < fA) {
        if (fDot <= 0.0f) return false;
        float t = (fA - fD) / fDot;
        if (t > rfT0) rfT0 = t;
        if (rfT0 > fTMax) return false;
        t = (fB - fC) / fDot;
        if (t < fTMax) rfT1 = t;
        if (rfT0 > rfT1) return false;
        return true;
    }
    if (fB < fC) {
        if (fDot >= 0.0f) return false;
        float t = (fB - fC) / fDot;
        if (t > rfT0) rfT0 = t;
        if (rfT0 > fTMax) return false;
        t = (fA - fD) / fDot;
        if (t < fTMax) rfT1 = t;
        if (rfT0 > rfT1) return false;
        return true;
    }
    if (fDot > 0.0f) {
        float t = (fB - fC) / fDot;
        if (t < rfT1) rfT1 = t;
    } else {
        if (fDot >= 0.0f) return true;
        float t = (fA - fD) / fDot;
        if (t < rfT1) rfT1 = t;
    }
    if (rfT0 > rfT1) return false;
    return true;
}

// NONMATCHING: 93% interval return layout differs (ble/li shared exit), logic verified
// 8000DF4C: the same interval test on two contact configurations; reSide is CS_LEFT or CS_RIGHT for the entry side
template<> bool Wml::AxisFind<float>(const Wml::Vector3<float>& rkA0, const Wml::Vector3<float>& rkA1,
                                     const Wml::ContactConfig<float>& rkC0, const Wml::ContactConfig<float>& rkC1,
                                     Wml::ContactSide& reSide, Wml::ContactConfig<float>& rkOut0,
                                     Wml::ContactConfig<float>& rkOut1, float& rfT0, float& rfT1, float fTMax) {
    float fDot = rkA1.Dot(rkA0);
    if (rkC1.m_fMax < rkC0.m_fMin) {
        if (fDot <= 0.0f) return false;
        float t = (rkC0.m_fMin - rkC1.m_fMax) / fDot;
        if (t > rfT0) {
            rfT0 = t;
            reSide = CS_LEFT;
            rkOut0 = rkC0;
            rkOut1 = rkC1;
        }
        if (rfT0 > fTMax) return false;
        t = (rkC0.m_fMax - rkC1.m_fMin) / fDot;
        if (t < fTMax) rfT1 = t;
        if (rfT0 > rfT1) return false;
        return true;
    }
    if (rkC0.m_fMax < rkC1.m_fMin) {
        if (fDot >= 0.0f) return false;
        float t = (rkC0.m_fMax - rkC1.m_fMin) / fDot;
        if (t > rfT0) {
            rfT0 = t;
            reSide = CS_RIGHT;
            rkOut0 = rkC0;
            rkOut1 = rkC1;
        }
        if (rfT0 > fTMax) return false;
        t = (rkC0.m_fMin - rkC1.m_fMax) / fDot;
        if (t < fTMax) rfT1 = t;
        if (rfT0 > rfT1) return false;
        return true;
    }
    if (fDot > 0.0f) {
        float t = (rkC0.m_fMax - rkC1.m_fMin) / fDot;
        if (t < rfT1) rfT1 = t;
    } else {
        if (fDot >= 0.0f) return true;
        float t = (rkC0.m_fMin - rkC1.m_fMax) / fDot;
        if (t < rfT1) rfT1 = t;
    }
    if (rfT0 > rfT1) return false;
    return true;
}

// NONMATCHING: 40% the target copies the 9 words with lwzu/stwu; this loop keeps separate addi updates
// 8000E198: word copy of the 9 vertex words, then the two interval floats
template<> Wml::ContactConfig<float>& Wml::ContactConfig<float>::operator=(const ContactConfig& rkC) {
    unsigned long* pd = m_aulData;
    const unsigned long* ps = rkC.m_aulData;
    pd[0] = ps[0];
    for (int i = 0; i < 4; i++) {
        pd[1] = ps[1];
        pd = pd + 2;
        ps = ps + 2;
        pd[0] = ps[0];
    }
    m_fMin = rkC.m_fMin;
    m_fMax = rkC.m_fMax;
    return *this;
}

// NONMATCHING: 57% logic follows the asm (entry/exit intersections, wrap-around); frame and temp order differ
// 8000E1D8: Sutherland-Hodgman clip of a convex polygon against rkN.X - fConstant >= 0 (eps-biased test).
// The temporary polygon is written back to akVertex with its new quantity in riQuantity.
template<> void Wml::ClipConvexPolygonAgainstPlane<float>(const Wml::Vector3<float>& rkN, float fConstant,
                                                          int& riQuantity, Wml::Vector3<float>* akVertex) {
    float afTest[8];
    Wml::Vector3<float> akTemp[8];
    int iPositive = 0, iNegative = 0, iFirst = -1;
    for (int i = 0; i < riQuantity; i++) {
        float fDiff = rkN.Dot(akVertex[i]) - fConstant;
        afTest[i] = 0.0000001f * Wml::Math<float>::FAbs(fConstant) + fDiff;
        if (afTest[i] < 0.0f) {
            iNegative++;
        } else {
            iPositive++;
            if (iFirst < 0) iFirst = i;
        }
    }
    if (riQuantity == 2) {
        if (iPositive <= 0) {
            riQuantity = 0;
            return;
        }
        if (iNegative <= 0) return;
        int other = (iFirst == 0) ? 1 : 0;
        float t = afTest[iFirst] / (afTest[iFirst] - afTest[other]);
        Wml::Vector<3, float> d = akVertex[other] - akVertex[iFirst];
        akVertex[other] = akVertex[iFirst] + t * d;
        return;
    }
    if (iPositive <= 0) {
        riQuantity = 0;
        return;
    }
    if (iNegative <= 0) return;

    int n = riQuantity;
    int k = 0;
    if (iFirst > 0) {
        float t = afTest[iFirst] / (afTest[iFirst] - afTest[iFirst - 1]);
        Wml::Vector<3, float> d = akVertex[iFirst - 1] - akVertex[iFirst];
        akTemp[k++] = akVertex[iFirst] + t * d;
        int i = iFirst;
        while (i < n && afTest[i] >= 0.0f) akTemp[k++] = akVertex[i++];
        int prev;
        if (i >= n) {
            i = 0;
            prev = n - 1;
        } else {
            prev = i - 1;
        }
        t = afTest[i] / (afTest[i] - afTest[prev]);
        d = akVertex[prev] - akVertex[i];
        akTemp[k++] = akVertex[i] + t * d;
    } else {
        int i = 0;
        while (i < n && afTest[i] >= 0.0f) akTemp[k++] = akVertex[i++];
        float t = afTest[i] / (afTest[i] - afTest[i - 1]);
        Wml::Vector<3, float> d = akVertex[i - 1] - akVertex[i];
        akTemp[k++] = akVertex[i] + t * d;
        while (i < n && afTest[i] < 0.0f) i++;
        if (i >= n) {
            t = afTest[0] / (afTest[0] - afTest[n - 1]);
            d = akVertex[n - 1] - akVertex[0];
            akTemp[k++] = akVertex[0] + t * d;
        } else {
            t = afTest[i] / (afTest[i] - afTest[i - 1]);
            d = akVertex[i - 1] - akVertex[i];
            akTemp[k++] = akVertex[i] + t * d;
            while (i < n && afTest[i] >= 0.0f) akTemp[k++] = akVertex[i++];
        }
    }
    memcpy(akVertex, akTemp, k * sizeof(Wml::Vector3<float>));
    riQuantity = k;
}

// NONMATCHING: 91% accumulation order of the three |projection| terms differs (register choice)
// 8000E768
template<> void Wml::BoxProjection<float>(const Wml::Vector3<float>& rkP, const Wml::Box3<float>& rkBox, float& rfMin,
                                          float& rfMax) {
    float fC = rkP.Dot(*(const Wml::Vector3<float>*)fn_80007604((void*)&rkBox));
    float fP1 = rkP.Dot(rkBox.Axis(1));
    float fT1 = Wml::Math<float>::FAbs(rkBox.Extent(1) * fP1);
    float fP0 = rkP.Dot(rkBox.Axis(0));
    float fT0 = Wml::Math<float>::FAbs(rkBox.Extent(0) * fP0);
    float fP2 = rkP.Dot(rkBox.Axis(2));
    float fT2 = Wml::Math<float>::FAbs(rkBox.Extent(2) * fP2);
    float fSum = fT2 + (fT0 + fT1);
    rfMin = fC - fSum;
    rfMax = fC + fSum;
}

// NONMATCHING: 17% decision tree transcribed leaf by leaf from the asm (same stores); spill and branch layout differ
// 8000E8B0: which box face/edge/corner the point lies beyond; the leaves store the vertex-order words, 0x24/0x28 the interval
template<> void Wml::GetBoxConfiguration<float>(const Wml::Vector3<float>& rkP, const Wml::Box3<float>& rkBox,
                                                Wml::ContactConfig<float>& rkCfg) {
    const float fEps = 0.0000001f;
    unsigned long* w = rkCfg.m_aulData;
    float d0 = rkP.Dot(rkBox.Axis(0));
    float d1 = rkP.Dot(rkBox.Axis(1));
    float d2 = rkP.Dot(rkBox.Axis(2));
    float a0 = Wml::Math<float>::FAbs(d0);
    float a1 = Wml::Math<float>::FAbs(d1);
    float a2 = Wml::Math<float>::FAbs(d2);
    float fR;
    if (!(a0 < fEps)) {
        if (a1 < fEps) {
            if (!(a2 < fEps)) {
                w[0] = 7;
                fR = a2 * rkBox.Extent(2);
                fR = a0 * rkBox.Extent(0) + fR;
                if (d0 > 0.0f) {
                    if (d2 > 0.0f) {
                        w[1] = 0; w[2] = 2; w[7] = 5; w[8] = 7;
                    } else {
                        w[1] = 4; w[2] = 6; w[7] = 1; w[8] = 3;
                    }
                } else {
                    if (d2 > 0.0f) {
                        w[1] = 1; w[2] = 3; w[7] = 4; w[8] = 6;
                    } else {
                        w[1] = 5; w[2] = 7; w[7] = 0; w[8] = 2;
                    }
                }
            } else {
                w[0] = 6;
                fR = a0 * rkBox.Extent(0);
                if (d0 > 0.0f) {
                    w[1] = 0; w[2] = 2; w[3] = 6; w[4] = 4; w[5] = 5; w[6] = 7; w[7] = 3; w[8] = 1;
                } else {
                    w[5] = 0; w[6] = 2; w[7] = 6; w[8] = 4; w[1] = 5; w[2] = 7; w[3] = 3; w[4] = 1;
                }
            }
        } else {
            if (a2 < fEps) {
                w[0] = 7;
                fR = a1 * rkBox.Extent(1);
                fR = a0 * rkBox.Extent(0) + fR;
                if (d0 > 0.0f) {
                    if (d1 > 0.0f) {
                        w[1] = 0; w[2] = 4; w[7] = 3; w[8] = 7;
                    } else {
                        w[1] = 2; w[2] = 6; w[7] = 1; w[8] = 5;
                    }
                } else {
                    if (d1 > 0.0f) {
                        w[1] = 1; w[2] = 5; w[7] = 2; w[8] = 6;
                    } else {
                        w[1] = 3; w[2] = 7; w[7] = 0; w[8] = 4;
                    }
                }
            } else {
                w[0] = 8;
                fR = a1 * rkBox.Extent(1);
                fR = a0 * rkBox.Extent(0) + fR;
                fR = a2 * rkBox.Extent(2) + fR;
                int r4 = (d1 > 0.0f) ? 0 : 2;
                int s0 = (d0 > 0.0f) ? 0 : 1;
                int r3 = (d2 > 0.0f) ? 0 : 4;
                w[1] = (unsigned long)(r3 + s0 + r4);
                w[8] = (unsigned long)(7 - (int)w[1]);
            }
        }
    } else {
        if (a1 >= fEps) {
            if (a2 >= fEps) {
                w[0] = 7;
                fR = a2 * rkBox.Extent(2);
                fR = a1 * rkBox.Extent(1) + fR;
                if (d1 > 0.0f) {
                    if (d2 > 0.0f) {
                        w[1] = 0; w[2] = 1; w[7] = 6; w[8] = 7;
                    } else {
                        w[1] = 4; w[2] = 5; w[7] = 2; w[8] = 3;
                    }
                } else {
                    if (d2 > 0.0f) {
                        w[1] = 2; w[2] = 3; w[7] = 4; w[8] = 5;
                    } else {
                        w[1] = 6; w[2] = 7; w[7] = 0; w[8] = 1;
                    }
                }
            } else {
                w[0] = 6;
                fR = a1 * rkBox.Extent(1);
                if (d1 > 0.0f) {
                    w[1] = 4; w[2] = 5; w[3] = 1; w[4] = 0; w[5] = 2; w[6] = 3; w[7] = 7; w[8] = 6;
                } else {
                    w[1] = 2; w[2] = 3; w[3] = 7; w[4] = 6; w[5] = 4; w[6] = 5; w[7] = 1; w[8] = 0;
                }
            }
        } else {
            w[0] = 6;
            fR = a2 * rkBox.Extent(2);
            if (d2 > 0.0f) {
                w[1] = 0; w[2] = 1; w[3] = 3; w[4] = 2; w[5] = 6; w[6] = 7; w[7] = 5; w[8] = 4;
            } else {
                w[1] = 6; w[2] = 7; w[3] = 5; w[4] = 4; w[5] = 0; w[6] = 1; w[7] = 3; w[8] = 2;
            }
        }
    }
    float fD = rkP.Dot(*(const Wml::Vector3<float>*)fn_80007604((void*)&rkBox));
    rkCfg.m_fMin = fD - fR;
    rkCfg.m_fMax = fD + fR;
}

// NONMATCHING: 63% logic follows the asm; the Vector3 temporaries and the clip call order differ in layout
// 8000EF60
template<> void Wml::FindContactSetCoplanarLineRect<float>(const Wml::Vector3<float>* akSeg,
                                                           const Wml::Vector3<float>* akRect, int& riQuantity,
                                                           Wml::Vector3<float>* akOut) {
    riQuantity = 2;
    memcpy(akOut, akSeg, 2 * sizeof(Wml::Vector3<float>));
    for (int k = 0; k < 4; k++) {
        int prev = (k + 3) % 4;
        Wml::Vector<3, float> kd = akRect[k] - akRect[prev];
        Wml::Vector3<float> kN(kd);
        float fC = kN.Dot(akRect[prev]);
        Wml::ClipConvexPolygonAgainstPlane<float>(kN, fC, riQuantity, akOut);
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

// NONMATCHING: 71% min/max branch layout differs
// 8000F1D8
template<> void Wml::LineProjection<float>(const Wml::Vector3<float>& rkP, const Wml::Vector3<float>* akLine,
                                           float& rfMin, float& rfMax) {
    float fD0 = rkP.Dot(akLine[0]);
    float fD1 = rkP.Dot(akLine[1]);
    rfMin = fD0;
    rfMax = fD0;
    if (fD1 < rfMin) {
        rfMin = fD1;
    } else if (fD1 > fD0) {
        rfMax = fD1;
    }
}

// NONMATCHING: 62% the two flag words and min/max stores are written in a different order
// 8000F25C
template<> void Wml::GetLineConfiguration<float>(const Wml::Vector3<float>& rkP, const Wml::Vector3<float>* akLine,
                                                 Wml::ContactConfig<float>& rkCfg) {
    float fD0 = rkP.Dot(akLine[0]);
    float fD1 = rkP.Dot(akLine[1]);
    if (Wml::Math<float>::FAbs(fD1 - fD0) >= 0.0000001f) {
        rkCfg.m_aulData[0] = 1;
    } else {
        rkCfg.m_aulData[0] = 0;
    }
    if (fD0 >= fD1) {
        rkCfg.m_fMin = fD1;
        rkCfg.m_fMax = fD0;
        rkCfg.m_aulData[1] = 1;
        rkCfg.m_aulData[2] = 0;
    } else {
        rkCfg.m_fMin = fD0;
        rkCfg.m_fMax = fD1;
        rkCfg.m_aulData[1] = 0;
        rkCfg.m_aulData[2] = 1;
    }
}

// NONMATCHING: 87% temporaries and the negation (unary minus) are scheduled differently
// 8000F320
template<> void Wml::FindContactSetColinearLines<float>(const Wml::Vector3<float>* akSeg,
                                                        const Wml::Vector3<float>* akLine, int& riQuantity,
                                                        Wml::Vector3<float>* akOut) {
    riQuantity = 2;
    memcpy(akOut, akSeg, 2 * sizeof(Wml::Vector3<float>));
    Wml::Vector<3, float> kd = akLine[1] - akLine[0];
    Wml::Vector3<float> kN(kd);
    float fC = kN.Dot(akLine[0]);
    Wml::ClipConvexPolygonAgainstPlane<float>(kN, fC, riQuantity, akOut);
    kN = -kN;
    fC = kN.Dot(akLine[1]);
    Wml::ClipConvexPolygonAgainstPlane<float>(kN, fC, riQuantity, akOut);
}

// NONMATCHING: 89% temporaries and the crossing-point expression layout differ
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
    Wml::Vector<3, float> kd = akLine[1] - akLine[0];
    akOut[0] = akLine[0] + t * kd;
}

// NONMATCHING: 74% Cross/SquaredLength temporaries are laid out differently; logic follows the asm
// 8000F4B0
template<> void Wml::FindContactSetLinLin<float>(const Wml::Vector3<float>* akA, const Wml::Vector3<float>* akB,
                                                 int& riQuantity, Wml::Vector3<float>* akOut) {
    Wml::Vector<3, float> ku = akA[1] - akA[0];
    Wml::Vector3<float> kU(ku);
    Wml::Vector<3, float> kv = akB[1] - akB[0];
    Wml::Vector3<float> kV(kv);
    Wml::Vector3<float> kCross = kU.Cross(kV);
    float fUU = kU.SquaredLength();
    float fVV = kV.SquaredLength();
    float fCC = kCross.SquaredLength();
    if (fCC < 0.0000001f * fUU * fVV) {
        FindContactSetColinearLines<float>(akA, akB, riQuantity, akOut);
    } else {
        Wml::Vector<3, float> ku2 = akA[1] - akA[0];
        Wml::Vector3<float> kU2(ku2);
        Wml::Vector3<float> kN = kCross.Cross(kU2);
        FindContactSetLineThroughPlane<float>(akB, akA[0], kN, riQuantity, akOut);
    }
}

// NONMATCHING: 63% min/max branch layout differs
// 8000F5EC
template<> void Wml::TriProjection<float>(const Wml::Vector3<float>& rkP, const Wml::Vector3<float>* akTri,
                                          float& rfMin, float& rfMax) {
    float fD0 = rkP.Dot(akTri[0]);
    float fD1 = rkP.Dot(akTri[1]);
    float fD2 = rkP.Dot(akTri[2]);
    rfMin = fD0;
    rfMax = fD0;
    if (fD1 < rfMin) {
        rfMin = fD1;
    } else if (fD1 > rfMax) {
        rfMax = fD1;
    }
    if (fD2 < rfMin) {
        rfMin = fD2;
    } else if (fD2 > rfMax) {
        rfMax = fD2;
    }
}

// NONMATCHING: 94% tie-pattern tree written as ternaries; the same stores
// 8000F6A8: sorts the three projections; word 0 is the tie pattern, words 1-3 the vertex order, 0x24/0x28 min/max
template<> void Wml::GetTriConfiguration<float>(const Wml::Vector3<float>& rkP, const Wml::Vector3<float>* akTri,
                                                Wml::ContactConfig<float>& rkCfg) {
    float a = rkP.Dot(akTri[0]);
    float b = rkP.Dot(akTri[1]);
    float c = rkP.Dot(akTri[2]);
    unsigned long* w = rkCfg.m_aulData;
    if (a <= b) {
        if (b <= c) {
            if (a == b) {
                w[0] = (b == c) ? 2 : 3;
            } else {
                w[0] = (b == c) ? 4 : 5;
            }
            w[1] = 0;
            w[2] = 1;
            w[3] = 2;
            rkCfg.m_fMin = a;
            rkCfg.m_fMax = c;
        } else if (a <= c) {
            if (a == c) {
                w[0] = 3;
                w[1] = 2;
                w[2] = 0;
                w[3] = 1;
            } else {
                w[0] = 5;
                w[1] = 0;
                w[2] = 2;
                w[3] = 1;
            }
            rkCfg.m_fMin = a;
            rkCfg.m_fMax = b;
        } else {
            w[0] = (a == b) ? 4 : 5;
            w[1] = 2;
            w[2] = 0;
            w[3] = 1;
            rkCfg.m_fMin = c;
            rkCfg.m_fMax = b;
        }
    } else {
        if (c <= b) {
            if (c == b) {
                w[0] = 3;
                w[1] = 1;
                w[2] = 2;
                w[3] = 0;
            } else {
                w[0] = 5;
                w[1] = 2;
                w[2] = 1;
                w[3] = 0;
            }
            rkCfg.m_fMin = c;
            rkCfg.m_fMax = a;
        } else if (c <= a) {
            w[0] = (c == a) ? 4 : 5;
            w[1] = 1;
            w[2] = 2;
            w[3] = 0;
            rkCfg.m_fMin = b;
            rkCfg.m_fMax = a;
        } else {
            w[0] = 5;
            w[1] = 1;
            w[2] = 0;
            w[3] = 2;
            rkCfg.m_fMin = b;
            rkCfg.m_fMax = c;
        }
    }
}

// NONMATCHING: 60% edge temporaries use an array (default-ctor calls differ) and the normal ordering differs
// 8000F908
template<> void Wml::FindContactSetColinearLineTri<float>(const Wml::Vector3<float>* akSeg,
                                                          const Wml::Vector3<float>* akTri, int& riQuantity,
                                                          Wml::Vector3<float>* akOut) {
    riQuantity = 2;
    memcpy(akOut, akSeg, 2 * sizeof(Wml::Vector3<float>));
    Wml::Vector<3, float> kd0 = akTri[1] - akTri[0];
    Wml::Vector3<float> kE0(kd0);
    Wml::Vector<3, float> kd1 = akTri[2] - akTri[1];
    Wml::Vector3<float> kE1(kd1);
    Wml::Vector<3, float> kd2 = akTri[0] - akTri[2];
    Wml::Vector3<float> kE2(kd2);
    Wml::Vector3<float> kN = kE0.Cross(kE1);
    for (int i = 0; i < 3; i++) {
        Wml::Vector3<float> kPlane = kN.Cross(i == 0 ? kE0 : (i == 1 ? kE1 : kE2));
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
