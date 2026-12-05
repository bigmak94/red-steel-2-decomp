// Wild Magic math (Wml::Vector<3,float> operators and reductions): packet D0176, 0x80010D04-0x800110E4.
// Companion of MTH_800110E4.cpp (packet D0173): that file holds Normalize, CompareArrays and the Vector3 helpers.
#include "LyN/lyn.h"

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" long fn_8003BD54(const void* a, const void* b, unsigned long n);   // memcmp-like: 0 when equal

// 80010D04: unnamed no-op (the default constructor body of the target)
extern "C" void fn_80010D04() {}

namespace Wml {

template<class Real> class Math {
public:
    static Real FAbs(Real fValue);
    static Real InvSqrt(Real fValue);
    static Real Sqrt(Real fValue);
};

template<int N, class Real> class Vector {
public:
    Vector() {}
    Vector(const Real* pfTuple);
    Vector(const Vector& rkV);
    Vector& operator=(const Vector& rkV);
    Real& operator[](int i);
    Real operator[](int i) const;
    bool operator==(const Vector& rkV) const;
    bool operator!=(const Vector& rkV) const;
    bool operator<(const Vector& rkV) const;
    bool operator<=(const Vector& rkV) const;
    bool operator>(const Vector& rkV) const;
    bool operator>=(const Vector& rkV) const;
    Vector operator+(const Vector& rkV) const;
    Vector operator-(const Vector& rkV) const;
    Vector operator-() const;
    Vector operator*(Real fScalar) const;
    Vector operator/(Real fScalar) const;
    Vector& operator+=(const Vector& rkV);
    Vector& operator-=(const Vector& rkV);
    Vector& operator*=(Real fScalar);
    Vector& operator/=(Real fScalar);
    Real Length() const;
    Real SquaredLength() const;
    Real Dot(const Vector& rkV) const;
    void Normalize();
    int CompareArrays(const Vector& rkV) const;
    Real m_afTuple[N];
};

}  // namespace Wml

// 80010D08
template<int N, class Real> Wml::Vector<N, Real>::Vector(const Real* pfTuple) {
    memcpy(this, pfTuple, 12);
}

// 80010D3C
template<int N, class Real> Wml::Vector<N, Real>::Vector(const Vector& rkV) {
    memcpy(this, &rkV, 12);
}

// 80010D70
template<int N, class Real> Real Wml::Vector<N, Real>::operator[](int i) const {
    return m_afTuple[i];
}

// 80010D7C
template<int N, class Real> Real& Wml::Vector<N, Real>::operator[](int i) {
    return m_afTuple[i];
}

// 80010D88
template<int N, class Real> Wml::Vector<N, Real>& Wml::Vector<N, Real>::operator=(const Vector& rkV) {
    memcpy(this, &rkV, 12);
    return *this;
}

// 80010DBC
template<int N, class Real> bool Wml::Vector<N, Real>::operator==(const Vector& rkV) const {
    return fn_8003BD54(this, &rkV, 12) == 0;
}

// 80010DE8
template<int N, class Real> bool Wml::Vector<N, Real>::operator!=(const Vector& rkV) const {
    return fn_8003BD54(this, &rkV, 12) != 0;
}

// 80010E14
template<int N, class Real> bool Wml::Vector<N, Real>::operator<(const Vector& rkV) const {
    return CompareArrays(rkV) < 0;
}

// 80010E38
template<int N, class Real> bool Wml::Vector<N, Real>::operator<=(const Vector& rkV) const {
    return CompareArrays(rkV) <= 0;
}

// 80010E64
template<int N, class Real> bool Wml::Vector<N, Real>::operator>(const Vector& rkV) const {
    return CompareArrays(rkV) > 0;
}

// 80010E90
template<int N, class Real> bool Wml::Vector<N, Real>::operator>=(const Vector& rkV) const {
    return CompareArrays(rkV) >= 0;
}

// 80010EB8
template<int N, class Real> Wml::Vector<N, Real> Wml::Vector<N, Real>::operator+(const Vector& rkV) const {
    Vector kR;
    for (int i = 0; i < N; i++) kR.m_afTuple[i] = m_afTuple[i] + rkV.m_afTuple[i];
    return kR;
}

// 80010EE0
template<int N, class Real> Wml::Vector<N, Real> Wml::Vector<N, Real>::operator-(const Vector& rkV) const {
    Vector kR;
    for (int i = 0; i < N; i++) kR.m_afTuple[i] = m_afTuple[i] - rkV.m_afTuple[i];
    return kR;
}

// 80010F08
template<int N, class Real> Wml::Vector<N, Real> Wml::Vector<N, Real>::operator-() const {
    Vector kR;
    for (int i = 0; i < N; i++) kR.m_afTuple[i] = -m_afTuple[i];
    return kR;
}

// 80010F2C
template<int N, class Real> Wml::Vector<N, Real> Wml::Vector<N, Real>::operator*(Real fScalar) const {
    Vector kR;
    for (int i = 0; i < N; i++) kR.m_afTuple[i] = fScalar * m_afTuple[i];
    return kR;
}

// NONMATCHING: 99.3% constant pool operands (lfs of 0.0, 1.0, FLT_MAX) differ by label only; logic verified
// 80010F50 (zero divisor: every component becomes FLT_MAX)
template<int N, class Real> Wml::Vector<N, Real> Wml::Vector<N, Real>::operator/(Real fScalar) const {
    Vector kR;
    if (fScalar != (Real)0.0) {
        Real fInvScalar = (Real)1.0 / fScalar;
        for (int i = 0; i < N; i++) kR.m_afTuple[i] = fInvScalar * m_afTuple[i];
    } else {
        for (int i = 0; i < N; i++) kR.m_afTuple[i] = (Real)3.4028234e+38f;
    }
    return kR;
}

// 80010FA8
template<int N, class Real> Wml::Vector<N, Real>& Wml::Vector<N, Real>::operator+=(const Vector& rkV) {
    for (int i = 0; i < N; i++) m_afTuple[i] = m_afTuple[i] + rkV.m_afTuple[i];
    return *this;
}

// 80010FD0
template<int N, class Real> Wml::Vector<N, Real>& Wml::Vector<N, Real>::operator-=(const Vector& rkV) {
    for (int i = 0; i < N; i++) m_afTuple[i] = m_afTuple[i] - rkV.m_afTuple[i];
    return *this;
}

// 80010FF8
template<int N, class Real> Wml::Vector<N, Real>& Wml::Vector<N, Real>::operator*=(Real fScalar) {
    for (int i = 0; i < N; i++) m_afTuple[i] *= fScalar;
    return *this;
}

// NONMATCHING: 99.3% constant pool operands (lfs of 0.0, 1.0, FLT_MAX) differ by label only; logic verified
// 8001101C (zero divisor: every component becomes FLT_MAX)
template<int N, class Real> Wml::Vector<N, Real>& Wml::Vector<N, Real>::operator/=(Real fScalar) {
    if (fScalar != (Real)0.0) {
        Real fInvScalar = (Real)1.0 / fScalar;
        for (int i = 0; i < N; i++) m_afTuple[i] *= fInvScalar;
    } else {
        for (int i = 0; i < N; i++) m_afTuple[i] = (Real)3.4028234e+38f;
    }
    return *this;
}

// 80011074
template<int N, class Real> Real Wml::Vector<N, Real>::Length() const {
    Real fSum = (Real)0.0;
    for (int i = 0; i < N; i++) fSum += m_afTuple[i] * m_afTuple[i];
    return Math<Real>::Sqrt(fSum);
}

// 80011098
template<int N, class Real> Real Wml::Vector<N, Real>::SquaredLength() const {
    Real fSum = (Real)0.0;
    for (int i = 0; i < N; i++) fSum += m_afTuple[i] * m_afTuple[i];
    return fSum;
}

// 800110BC
template<int N, class Real> Real Wml::Vector<N, Real>::Dot(const Vector& rkV) const {
    Real fSum = (Real)0.0;
    for (int i = 0; i < N; i++) fSum += m_afTuple[i] * rkV.m_afTuple[i];
    return fSum;
}

// Explicit instantiation: only the members defined in this file are emitted here (the rest are in MTH_800110E4.cpp).
template class Wml::Vector<3, float>;
