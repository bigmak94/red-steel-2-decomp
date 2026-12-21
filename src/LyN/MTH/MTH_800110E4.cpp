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
    Real Normalize();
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

    static const Vector3 ZERO;
    static const Vector3 UNIT_X;
    static const Vector3 UNIT_Y;
    static const Vector3 UNIT_Z;
};

}  // namespace Wml

// 800110E4 (returns the original length, or 0 for a degenerate vector: f1 is live at the return in the target)
template<int N, class Real> Real Wml::Vector<N, Real>::Normalize() {
    Real fLength = Length();
    if (fLength > (Real)0.0000001) {
        Real fInvLength = (Real)1.0 / fLength;
        for (int i = 0; i < N; i++) m_afTuple[i] *= fInvLength;
    } else {
        fLength = (Real)0.0;
        for (int i = 0; i < N; i++) m_afTuple[i] = (Real)0.0;
    }
    return fLength;
}

// 80011164 (the two named locals give the target's load order: this first, then rkV)
template<int N, class Real> int Wml::Vector<N, Real>::CompareArrays(const Vector& rkV) const {
    for (int i = 0; i < N; i++) {
        unsigned long uiTVal0 = *(unsigned long*)&m_afTuple[i];
        unsigned long uiTVal1 = *(unsigned long*)&rkV.m_afTuple[i];
        if (uiTVal0 < uiTVal1) return -1;
        if (uiTVal0 > uiTVal1) return 1;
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

// 80011328
template<class Real> Wml::Vector3<Real> Wml::Vector3<Real>::Cross(const Vector3& rkV) const {
    return Vector3(
        this->m_afTuple[1] * rkV.m_afTuple[2] - this->m_afTuple[2] * rkV.m_afTuple[1],
        this->m_afTuple[2] * rkV.m_afTuple[0] - this->m_afTuple[0] * rkV.m_afTuple[2],
        this->m_afTuple[0] * rkV.m_afTuple[1] - this->m_afTuple[1] * rkV.m_afTuple[0]);
}

// 8001135C
template<class Real> Wml::Vector3<Real> Wml::Vector3<Real>::UnitCross(const Vector3& rkV) const {
    Vector3 kCross(
        this->m_afTuple[1] * rkV.m_afTuple[2] - this->m_afTuple[2] * rkV.m_afTuple[1],
        this->m_afTuple[2] * rkV.m_afTuple[0] - this->m_afTuple[0] * rkV.m_afTuple[2],
        this->m_afTuple[0] * rkV.m_afTuple[1] - this->m_afTuple[1] * rkV.m_afTuple[0]);
    kCross.Normalize();
    return kCross;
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

// 800111D4: defined after its callers (Cross, UnitCross and the static initializer call it out of line).
template<class Real> Wml::Vector3<Real>::Vector3(Real fX, Real fY, Real fZ) {
    this->m_afTuple[0] = fX;
    this->m_afTuple[1] = fY;
    this->m_afTuple[2] = fZ;
}

// NONMATCHING: 98.1% (sinit, scored against __sinit_\WmlVector3_cpp via tools/sinit_map.json) instruction-identical;
// only symbol NAMES differ: the four constants (ZERO/UNIT_X/UNIT_Y/UNIT_Z__Q23Wml10Vector3<f> here, one pooled
// lbl_804A0E68 block in the target), their guard bytes (@GUARD@NAME__Q23Wml10Vector3<f> here, lbl_8054DB28..2B in the
// target) and the pooled .bss base (the compiler's section symbol ...bss.0 here). With the target's guard and base
// names applied, fmatch's own relocation tolerance accepts the rest (99.6% raw).
// 800115A4 __sinit_\WmlVector3_cpp: constructs the four constants (lbl_804A0E68 +0/+0xC/+0x18/+0x24) once each,
// one guard byte per specialized static member (lbl_8054DB28..2B). Explicit specializations (not a templated
// definition, which is weak and not pooled) + pool_data on give the single base register r31 of the target.
// The compiler names the initializer after the source file (__sinit_\MTH_800110E4_cpp here); tools/sinit_map.json
// maps this file to the target name.
#pragma pool_data on  // the original unit pools its .bss: the initializer uses one base register
template<> const Wml::Vector3<float> Wml::Vector3<float>::ZERO(0.0f, 0.0f, 0.0f);
template<> const Wml::Vector3<float> Wml::Vector3<float>::UNIT_X(1.0f, 0.0f, 0.0f);
template<> const Wml::Vector3<float> Wml::Vector3<float>::UNIT_Y(0.0f, 1.0f, 0.0f);
template<> const Wml::Vector3<float> Wml::Vector3<float>::UNIT_Z(0.0f, 0.0f, 1.0f);

// Explicit instantiation: the packet functions are only referenced from inside the file otherwise.
template class Wml::Vector<3, float>;
template Wml::Vector<3, float> Wml::operator*<3, float>(float, const Wml::Vector<3, float>&);
template class Wml::Vector3<float>;
