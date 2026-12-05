// Wild Magic geometry primitives (Wml::Ray3, Segment3, Sphere3, Triangle3 of float): packet D0190, 0x80010AF8-0x80010D04.
#include "LyN/lyn.h"

namespace Wml {

template<class Real> class Vector3 {
public:
    Vector3() {}
    Vector3(const Vector3& rkV);
    Vector3& operator=(MTH_tt_Vector3* pkV);
    Real m_afTuple[3];
};

template<class Real> class Ray3 {
public:
    Ray3();
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kDirection;
};

template<class Real> class Segment3 {
public:
    Segment3();
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kDirection;
};

template<class Real> class Sphere3 {
public:
    Sphere3();
    Vector3<Real> m_kCenter;
    Real m_fRadius;
};

template<class Real> class Triangle3 {
public:
    Triangle3();
    void Set(MTH_tt_Vector3* pkP0, MTH_tt_Vector3* pkP1, MTH_tt_Vector3* pkP2);
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kEdge0;
    Vector3<Real> m_kEdge1;
};

}  // namespace Wml

extern Wml::Vector3<float> lbl_804A0E68;    // shared default vector (0x30 bytes), source of the copy ctors
extern "C" void fn_800111D0(void* self);    // empty Vector default ctor, out of line (MTH_800110E4.cpp)
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b

// 80010AF8
template<class Real> Wml::Ray3<Real>::Ray3() : m_kOrigin(lbl_804A0E68), m_kDirection(lbl_804A0E68) {}

// 80010B3C-80010B4C: Origin() / Origin() const return this, Direction() / const return this + 0xC
extern "C" void* fn_80010B3C(void* self) { return self; }
extern "C" void* fn_80010B40(void* self) { return self; }
extern "C" void* fn_80010B44(void* self) { return (char*)self + 0xC; }
extern "C" void* fn_80010B4C(void* self) { return (char*)self + 0xC; }

// 80010B54
template<class Real> Wml::Segment3<Real>::Segment3() : m_kOrigin(lbl_804A0E68), m_kDirection(lbl_804A0E68) {}

// 80010B98-80010BA8: Segment3 Origin / Direction accessors
extern "C" void* fn_80010B98(void* self) { return self; }
extern "C" void* fn_80010B9C(void* self) { return self; }
extern "C" void* fn_80010BA0(void* self) { return (char*)self + 0xC; }
extern "C" void* fn_80010BA8(void* self) { return (char*)self + 0xC; }

// 80010BB0
template<class Real> Wml::Sphere3<Real>::Sphere3() : m_kCenter(lbl_804A0E68) { m_fRadius = (Real)0.0; }

// 80010BF0-80010C00: Sphere3 Center / Radius accessors
extern "C" void* fn_80010BF0(void* self) { return self; }
extern "C" void* fn_80010BF4(void* self) { return self; }
extern "C" void* fn_80010BF8(void* self) { return (char*)self + 0xC; }
extern "C" void* fn_80010C00(void* self) { return (char*)self + 0xC; }

// 80010C08 (the three Vector ctors are out of line calls in the target)
template<class Real> Wml::Triangle3<Real>::Triangle3() {
    fn_800111D0(&m_kOrigin);
    fn_800111D0(&m_kEdge0);
    fn_800111D0(&m_kEdge1);
}

// 80010C48-80010C68: Triangle3 Origin / Edge0 / Edge1 accessors
extern "C" void* fn_80010C48(void* self) { return self; }
extern "C" void* fn_80010C4C(void* self) { return self; }
extern "C" void* fn_80010C50(void* self) { return (char*)self + 0xC; }
extern "C" void* fn_80010C58(void* self) { return (char*)self + 0xC; }
extern "C" void* fn_80010C60(void* self) { return (char*)self + 0x18; }
extern "C" void* fn_80010C68(void* self) { return (char*)self + 0x18; }

// 80010C70: origin = p0, edge0 = p1 - p0, edge1 = p2 - p0
template<class Real> void Wml::Triangle3<Real>::Set(MTH_tt_Vector3* pkP0, MTH_tt_Vector3* pkP1, MTH_tt_Vector3* pkP2) {
    m_kOrigin = pkP0;
    MTH_tt_Vector3 kTmp;
    fn_80010CE0(&kTmp, pkP1, pkP0);
    m_kEdge0 = &kTmp;
    fn_80010CE0(&kTmp, pkP2, pkP0);
    m_kEdge1 = &kTmp;
}

// 80010CE0: out = a - b for a 3-float vector, as paired-single ops (the z pair is done with a single-float load)
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    register MTH_tt_Vector3* _o = out;
    register const MTH_tt_Vector3* _a = a;
    register const MTH_tt_Vector3* _b = b;
    asm {
        psq_l f0, 0(_a), 0, 0
        psq_l f1, 0(_b), 0, 0
        psq_l f2, 8(_a), 1, 0
        ps_sub f1, f0, f1
        psq_l f3, 8(_b), 1, 0
        ps_sub f0, f2, f3
        psq_st f1, 0(_o), 0, 0
        psq_st f0, 8(_o), 1, 0
    }
}

// Explicit instantiation: the four classes are only used from outside this file.
template class Wml::Ray3<float>;
template class Wml::Segment3<float>;
template class Wml::Sphere3<float>;
template class Wml::Triangle3<float>;
