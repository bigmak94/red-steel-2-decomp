// Wild Magic Box3/Capsule3 accessors and ComputeVertices, THR_LocalStorage::iGetValue, and the engine heap
// singleton init/free helpers, 80007488-80007928 (packet D0357).
#include "LyN/lyn.h"

extern "C" void* memset_generic(void* dst, int c, unsigned long n);
extern "C" void fn_80024D18(void* self);
extern "C" void fn_802A5A10(void* p);
extern "C" void fn_802CC510(long id, void* buf);
extern "C" unsigned long* fn_802CC540(long id);       // current thread-local storage array
extern "C" void fn_800111D0(void* self);              // empty Vector3 default ctor, out of line (MTH_800110E4.cpp)
extern "C" void* fn_80010B98(void* self);
extern "C" void* fn_80010B9C(void* self);
extern "C" void* fn_80010BA0(void* self);
extern "C" void* fn_80010BA8(void* self);

extern void* lbl_8054DD10;                            // singleton pointer (set once by fn_80007488)
extern char lbl_804AADF0[0xB8];                       // singleton storage (bss)

class MEM_Manager_Concrete_WII {
public:
    void Destroy();
    void bCreate(unsigned long n);
};
extern char lbl_804A807C[0x480];                      // engine heap object (MEM_Manager_Concrete_WII)
#define MEM_HEAP ((MEM_Manager_Concrete_WII*)lbl_804A807C)

class THR_LocalStorage {
public:
    long iGetValue() const;
    long m_iIndex;
};

namespace Wml {

template<int N, class Real> class Vector {
public:
    Vector() {}
    Vector(const Vector& rkV);
    Vector operator+(const Vector& rkV) const;
    Vector operator-(const Vector& rkV) const;
    Real m_afTuple[N];
};

template<int N, class Real> Vector<N, Real> operator*(Real fScalar, const Vector<N, Real>& rkV);

template<class Real> class Vector3 : public Vector<3, Real> {
public:
    Vector3() {}
    Vector3(const Vector<3, Real>& rkV);
    Vector3& operator=(const Vector<3, Real>& rkV);
};

template<class Real> class Segment3 {
public:
    Segment3();
    Vector3<Real> m_kOrigin;
    Vector3<Real> m_kDirection;
};

template<class Real> class Capsule3 : public Segment3<Real> {
public:
    Capsule3();
    Real m_fRadius;
};

template<class Real> class Box3 {
public:
    Box3();
    Vector3<Real>& Axis(int i);
    const Vector3<Real>& Axis(int i) const;
    Real& Extent(int i);
    const Real& Extent(int i) const;
    void ComputeVertices(Vector3<Real>* akVertex) const;
    Vector3<Real> m_kCenter;
    Vector3<Real> m_akAxis[3];
    Real m_afExtent[3];
};

}  // namespace Wml

// 80007488: lazily builds the singleton at lbl_804AADF0 (two 0x50 clears, TLS table init, fn_80024D18),
// then creates the engine heap. Returns its argument.
extern "C" void* fn_80007488(void* self) {
    if (lbl_8054DD10 == 0) {
        lbl_8054DD10 = lbl_804AADF0;
        memset_generic(lbl_804AADF0 + 0x18, 0, 0x50);
        memset_generic(lbl_804AADF0 + 0x68, 0, 0x50);
        fn_802CC510(0, lbl_804AADF0 + 0x68);
        fn_80024D18(lbl_804AADF0);
    }
    MEM_HEAP->bCreate(0);
    return self;
}

// 80007510: deleting-destructor style: destroy the heap when p is set, free p if flag > 0, return p
extern "C" void* fn_80007510(void* p, short flag) {
    if (p != 0) {
        MEM_HEAP->Destroy();
        if (flag > 0) fn_802A5A10(p);
    }
    return p;
}

// 80007568: the target restores r31 before the link register; that is the scheduler-off epilogue order
#pragma push
#pragma scheduling off
long THR_LocalStorage::iGetValue() const {
    unsigned long* cur = fn_802CC540(0);
    if (cur != 0) return cur[m_iIndex];
    return 0;
}
#pragma pop

// 800075B4: Box3() - center and the three axes use the empty Vector3 default ctor
template<class Real> Wml::Box3<Real>::Box3() {
    char* end;
    char* p;
    fn_800111D0(this);
    p = (char*)this + 0xC;
    end = (char*)this + 0x30;
    do {
        fn_800111D0(p);
        p += 0xC;
    } while (p < end);
}

// 80007600, 80007604, 80007628, 80007630, 80007658, 80007660: Center()/Axes()/Extents() are plain
// pointer offsets (R4 names: Box3::Center, Box3::Axes, Box3::Extents)
extern "C" void* fn_80007600(void* self) { return self; }
extern "C" void* fn_80007604(void* self) { return self; }
extern "C" void* fn_80007628(void* self) { return (char*)self + 0xC; }
extern "C" void* fn_80007630(void* self) { return (char*)self + 0xC; }
extern "C" void* fn_80007658(void* self) { return (char*)self + 0x30; }
extern "C" void* fn_80007660(void* self) { return (char*)self + 0x30; }

// 80007608
template<class Real> Wml::Vector3<Real>& Wml::Box3<Real>::Axis(int i) { return m_akAxis[i]; }

// 80007618
template<class Real> const Wml::Vector3<Real>& Wml::Box3<Real>::Axis(int i) const { return m_akAxis[i]; }

// 80007638
template<class Real> Real& Wml::Box3<Real>::Extent(int i) { return m_afExtent[i]; }

// 80007648
template<class Real> const Real& Wml::Box3<Real>::Extent(int i) const { return m_afExtent[i]; }

// 80007668: the eight corners, c +/- e0 +/- e1 +/- e2 with e_k = extent[k] * axis[k]
// (an array of three copy-constructed Vector3, as in Wild Magic: the array gives e0 the lowest stack slot)
template<class Real> void Wml::Box3<Real>::ComputeVertices(Vector3<Real>* akVertex) const {
    Vector3<Real> akEAxis[3] = {
        m_afExtent[0] * m_akAxis[0],
        m_afExtent[1] * m_akAxis[1],
        m_afExtent[2] * m_akAxis[2]
    };
    akVertex[0] = m_kCenter - akEAxis[0] - akEAxis[1] - akEAxis[2];
    akVertex[1] = m_kCenter + akEAxis[0] - akEAxis[1] - akEAxis[2];
    akVertex[2] = m_kCenter + akEAxis[0] + akEAxis[1] - akEAxis[2];
    akVertex[3] = m_kCenter - akEAxis[0] + akEAxis[1] - akEAxis[2];
    akVertex[4] = m_kCenter - akEAxis[0] - akEAxis[1] + akEAxis[2];
    akVertex[5] = m_kCenter + akEAxis[0] - akEAxis[1] + akEAxis[2];
    akVertex[6] = m_kCenter + akEAxis[0] + akEAxis[1] + akEAxis[2];
    akVertex[7] = m_kCenter - akEAxis[0] + akEAxis[1] + akEAxis[2];
}

// 800078D0: Capsule3() - Segment3 base, radius = 0
template<class Real> Wml::Capsule3<Real>::Capsule3() { m_fRadius = (Real)0.0; }

// 80007908 .. 80007914: tail calls into the Segment3 origin/direction accessors (other TU)
extern "C" void* fn_80007908(void* self) { return fn_80010B98(self); }
extern "C" void* fn_8000790C(void* self) { return fn_80010B9C(self); }
extern "C" void* fn_80007910(void* self) { return fn_80010BA0(self); }
extern "C" void* fn_80007914(void* self) { return fn_80010BA8(self); }

// 80007918, 80007920: Radius() at +0x18; 80007928: Segment() returns this
extern "C" void* fn_80007918(void* self) { return (char*)self + 0x18; }
extern "C" void* fn_80007920(void* self) { return (char*)self + 0x18; }
extern "C" void* fn_80007928(void* self) { return self; }

template class Wml::Box3<float>;
template class Wml::Capsule3<float>;
