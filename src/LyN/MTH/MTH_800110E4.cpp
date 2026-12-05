// Wild Magic math (Wml::Vector<3,float>, Wml::Vector3<float>, Wml::Math<float>): packet D0173, 0x800110E4-0x80011680.
#include "LyN/lyn.h"

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);

extern "C" const float* fn_800111A4(const float* self) { return self; }
extern "C" float* fn_800111A8(float* self) { return self; }
extern "C" void fn_800111D0(void* self) {}

namespace Wml {

template<class Real> class Math {
public:
    static Real FAbs(Real fValue);
    static Real InvSqrt(Real fValue);
};

template<int N, class Real> class Vector {
public:
    Vector() {}
    Vector(const Vector& rkV);
    void Normalize();
    int CompareArrays(const Vector& rkV) const;
    Real Length() const;
    Real Dot(const Vector& rkV) const;
    Vector operator+(const Vector& rkV) const;
    Vector& operator-=(const Vector& rkV);
    Real m_afTuple[N];
};

template<int N, class Real> Vector<N, Real> operator*(Real fScalar, const Vector<N, Real>& rkV);

template<class Real> class Vector3 : public Vector<3, Real> {
public:
    Vector3(Real fX, Real fY, Real fZ);
    Vector3(const Vector3& rkV);
    Vector3(const Vector<3, Real>& rkV);
    Vector3& operator=(const Vector3& rkV);
    Vector3& operator=(const Vector<3, Real>& rkV);
    Vector3& operator=(MTH_tt_Vector3* pkV);
    void SetV3(MTH_tt_Vector3* pkV);
    Vector3 Cross(const Vector3& rkV) const;
    Vector3 UnitCross(const Vector3& rkV) const;
    static void Orthonormalize(Vector3& rkU, Vector3& rkV, Vector3& rkW);
    static void GenerateOrthonormalBasis(Vector3& rkU, Vector3& rkV, Vector3& rkW, bool bUnitLengthW);
};

}  // namespace Wml

// NONMATCHING: 98.9% fdivs result register (logic verified)
// 800110E4
template<int N, class Real> void Wml::Vector<N, Real>::Normalize() {
    Real fLength = Length();
    if (fLength > (Real)0.0000001) {
        Real fInvLength = (Real)1.0 / fLength;
        for (int i = 0; i < N; i++) m_afTuple[i] *= fInvLength;
    } else {
        Real fZero = (Real)0.0;
        for (int i = 0; i < N; i++) m_afTuple[i] = fZero;
    }
}

// NONMATCHING: 98.8% operand order of the two lwzx loads and the cmplw (logic verified)
// 80011164
template<int N, class Real> int Wml::Vector<N, Real>::CompareArrays(const Vector& rkV) const {
    const unsigned long* a = (const unsigned long*)m_afTuple;
    const unsigned long* b = (const unsigned long*)rkV.m_afTuple;
    for (int i = 0; i < N; i++) {
        if (a[i] < b[i]) return -1;
        if (a[i] > b[i]) return 1;
    }
    return 0;
}

// 800111AC
template<int N, class Real> Wml::Vector<N, Real> Wml::operator*(Real fScalar, const Vector<N, Real>& rkV) {
    Vector<N, Real> kR;
    for (int i = 0; i < N; i++) kR.m_afTuple[i] = fScalar * rkV.m_afTuple[i];
    return kR;
}

// 800111E4
template<class Real> Wml::Vector3<Real>::Vector3(const Vector3& rkV) {
    memcpy(this, &rkV, 12);
}

// 80011218
template<class Real> Wml::Vector3<Real>::Vector3(const Vector<3, Real>& rkV) {
    memcpy(this, &rkV, 12);
}

// 8001124C-80011270: component accessors (unnamed in the target, so extern "C")
extern "C" float fn_8001124C(const float* self) { return self[0]; }
extern "C" float* fn_80011254(float* self) { return self; }
extern "C" float fn_80011258(const float* self) { return self[1]; }
extern "C" float* fn_80011260(float* self) { return &self[1]; }
extern "C" float fn_80011268(const float* self) { return self[2]; }
extern "C" float* fn_80011270(float* self) { return &self[2]; }

// 80011278
template<class Real> Wml::Vector3<Real>& Wml::Vector3<Real>::operator=(const Vector3& rkV) {
    memcpy(this, &rkV, 12);
    return *this;
}

// 800112AC
template<class Real> Wml::Vector3<Real>& Wml::Vector3<Real>::operator=(const Vector<3, Real>& rkV) {
    memcpy(this, &rkV, 12);
    return *this;
}

// 800112E0
template<class Real> Wml::Vector3<Real>& Wml::Vector3<Real>::operator=(MTH_tt_Vector3* pkV) {
    memcpy(this, pkV, 12);
    return *this;
}

// 80011314
template<class Real> void Wml::Vector3<Real>::SetV3(MTH_tt_Vector3* pkV) {
    memcpy(pkV, this, 12);
}

// 800111D4 (the target calls it out of line from Cross and UnitCross; here it is inlined into them)
template<class Real> Wml::Vector3<Real>::Vector3(Real fX, Real fY, Real fZ) {
    this->m_afTuple[0] = fX;
    this->m_afTuple[1] = fY;
    this->m_afTuple[2] = fZ;
}

// NONMATCHING: 67.3% the target calls Vector3(x,y,z) out of line (tail call b); here it is inlined, so the stores and FP register order differ
// 80011328
template<class Real> Wml::Vector3<Real> Wml::Vector3<Real>::Cross(const Vector3& rkV) const {
    Real x = this->m_afTuple[1] * rkV.m_afTuple[2] - this->m_afTuple[2] * rkV.m_afTuple[1];
    Real y = this->m_afTuple[2] * rkV.m_afTuple[0] - this->m_afTuple[0] * rkV.m_afTuple[2];
    Real z = this->m_afTuple[0] * rkV.m_afTuple[1] - this->m_afTuple[1] * rkV.m_afTuple[0];
    return Vector3(x, y, z);
}

// NONMATCHING: 37.0% the target inlines the Cross math but calls the ctor out of line (bl); here the ctor is inlined too
// 8001135C (Cross is inlined into it in the target)
template<class Real> Wml::Vector3<Real> Wml::Vector3<Real>::UnitCross(const Vector3& rkV) const {
    Real x = this->m_afTuple[1] * rkV.m_afTuple[2] - this->m_afTuple[2] * rkV.m_afTuple[1];
    Real y = this->m_afTuple[2] * rkV.m_afTuple[0] - this->m_afTuple[0] * rkV.m_afTuple[2];
    Real z = this->m_afTuple[0] * rkV.m_afTuple[1] - this->m_afTuple[1] * rkV.m_afTuple[0];
    Vector3 kR(x, y, z);
    kR.Normalize();
    return kR;
}


// 800113C0
template<class Real> void Wml::Vector3<Real>::Orthonormalize(Vector3& rkU, Vector3& rkV, Vector3& rkW) {
    rkU.Normalize();
    Real fDot0 = rkU.Dot(rkV);
    rkV -= fDot0 * rkU;
    rkV.Normalize();
    Real fDot2;
    Real fDot1;
    fDot1 = rkV.Dot(rkW);
    fDot2 = rkU.Dot(rkW);
    rkW -= fDot2 * rkU + fDot1 * rkV;
    rkW.Normalize();
}

// 80011494
template<class Real> void Wml::Vector3<Real>::GenerateOrthonormalBasis(Vector3& rkU, Vector3& rkV, Vector3& rkW, bool bUnitLengthW) {
    if (!bUnitLengthW) rkW.Normalize();
    if (Math<Real>::FAbs(rkW.m_afTuple[0]) >= Math<Real>::FAbs(rkW.m_afTuple[1])) {
        Real fInvLength = Math<Real>::InvSqrt(rkW.m_afTuple[0] * rkW.m_afTuple[0] + rkW.m_afTuple[2] * rkW.m_afTuple[2]);
        rkU.m_afTuple[0] = -rkW.m_afTuple[2] * fInvLength;
        rkU.m_afTuple[1] = (Real)0.0;
        rkU.m_afTuple[2] = rkW.m_afTuple[0] * fInvLength;
    } else {
        Real fInvLength = Math<Real>::InvSqrt(rkW.m_afTuple[1] * rkW.m_afTuple[1] + rkW.m_afTuple[2] * rkW.m_afTuple[2]);
        rkU.m_afTuple[0] = (Real)0.0;
        rkU.m_afTuple[1] = rkW.m_afTuple[2] * fInvLength;
        rkU.m_afTuple[2] = -rkW.m_afTuple[1] * fInvLength;
    }
    rkV = rkW.Cross(rkU);
}

// Explicit instantiation: the packet functions are only referenced from inside the file otherwise.
// NOTE: __sinit_\WmlVector3_cpp (800115A4, static init of Vector3 ZERO/UNIT_X/UNIT_Y/UNIT_Z with guard bytes
// lbl_8054DB28..2B at lbl_804A0E68) is not written: the compiler names it after this file, and
// tools/sinit_map.json would need an entry for it.
template class Wml::Vector<3, float>;
template Wml::Vector<3, float> Wml::operator*<3, float>(float, const Wml::Vector<3, float>&);
template class Wml::Vector3<float>;
