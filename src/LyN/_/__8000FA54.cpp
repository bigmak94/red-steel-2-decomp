// Wml::Math<float> (Wild Magic math wrappers) and Line3 accessor, 8000FA54-8000FDA8.
#include "LyN/lyn.h"

extern float lbl_8054DB00;                        // PI (float), loaded for x <= -1
extern float lbl_8054DB08;                        // -PI/2 (float)

namespace Wml {
template<class Real> class Math {
public:
    static float ACos(float v);
    static float ASin(float v);
    static float ATan(float v);
    static float ATan2(float y, float x);
    static float Ceil(float v);
    static float Cos(float v);
    static float Exp(float v);
    static float FAbs(float v);
    static float Floor(float v);
    static float FMod(float a, float b);
    static float InvSqrt(float v);
    static float Log(float v);
    static float Pow(float a, float b);
    static float Sin(float v);
    static float Sqrt(float v);
    static float Tan(float v);
    static int Sign(int v);
    static float Sign(float v);
    static float UnitRandom(float seed);
    static float SymmetricRandom(float seed);
};
}  // namespace Wml

namespace std {
float atan(float v);
}

extern "C" double ceil(double x);
extern "C" double floor(double x);
extern "C" double sin(double x);
extern "C" double cos(double x);
extern "C" double tan(double x);
extern "C" double sqrt(double x);
extern "C" void srand(unsigned int seed);
extern "C" int fn_802AE468();                       // rand()
extern "C" double fn_802B8440(double);              // acos thunk
extern "C" double fn_802B8444(double);              // asin thunk
extern "C" double fn_802B8448(double, double);      // atan2 thunk
extern "C" double fn_802B844C(double);              // exp thunk
extern "C" double fn_802B8450(double, double);      // fmod thunk
extern "C" double fn_802B8454(double);              // log thunk
extern "C" double fn_802B845C(double, double);      // pow thunk
extern "C" double fn_802B75C4(double);              // atan

// 8000FA54: Line3::Direction() const returns this + 0xC
extern "C" void* fn_8000FA54(void* self) { return (char*)self + 0xC; }

// 8000FA5C
template<> float Wml::Math<float>::ACos(float v) {
    if (-1.0f < v) {
        if (v < 1.0f) return (float)fn_802B8440(v);
        return 0.0f;
    }
    return lbl_8054DB00;
}

// NONMATCHING: 94% the compiler folds the negated constant (target: lfs + fneg on the x >= 1 path)
// 8000FAA8
template<> float Wml::Math<float>::ASin(float v) {
    if (-1.0f < v) {
        if (v < 1.0f) return (float)fn_802B8444(v);
        return lbl_8054DB08;
    }
    return -1.5707964f;
}

// 8000FAF8
template<> float Wml::Math<float>::ATan(float v) { return (float)fn_802B75C4(v); }

// 8000FB1C
namespace std {
float atan(float v) { return (float)fn_802B75C4(v); }
}

// 8000FB40
template<> float Wml::Math<float>::ATan2(float y, float x) { return (float)fn_802B8448(y, x); }

// 8000FB64
template<> float Wml::Math<float>::Ceil(float v) { return (float)ceil(v); }

// 8000FB88
template<> float Wml::Math<float>::Cos(float v) { return (float)cos(v); }

// 8000FBAC
template<> float Wml::Math<float>::Exp(float v) { return (float)fn_802B844C(v); }

// 8000FBD0
template<> float Wml::Math<float>::FAbs(float v) { double d = __fabs(v); return (float)d; }

// 8000FBDC
template<> float Wml::Math<float>::Floor(float v) { return (float)floor(v); }

// 8000FC00
template<> float Wml::Math<float>::FMod(float a, float b) { return (float)fn_802B8450(a, b); }

// 8000FC24
template<> float Wml::Math<float>::InvSqrt(float v) { return (float)(1.0 / (float)sqrt(v)); }

// 8000FC54
template<> float Wml::Math<float>::Log(float v) { return (float)fn_802B8454(v); }

// 8000FC78
template<> float Wml::Math<float>::Pow(float a, float b) { return (float)fn_802B845C(a, b); }

// 8000FC9C
template<> float Wml::Math<float>::Sin(float v) { return (float)sin(v); }

// 8000FCC0: Sqr(float) = v * v
extern "C" float fn_8000FCC0(float v) { return v * v; }

// 8000FCC8
template<> float Wml::Math<float>::Sqrt(float v) { return (float)sqrt(v); }

// 8000FCEC
template<> float Wml::Math<float>::Tan(float v) { return (float)tan(v); }

// 8000FD10
template<> int Wml::Math<float>::Sign(int v) {
    if (v > 0) return 1;
    if (v < 0) return -1;
    return 0;
}

// 8000FD28
template<> float Wml::Math<float>::Sign(float v) {
    if (v > 0.0f) return 1.0f;
    if (v < 0.0f) return -1.0f;
    return 0.0f;
}

// EQUIVALENT: runtime helper not yet named (target calls fn_802A61DC = __cvt_fp2unsigned)
// 8000FD50
template<> float Wml::Math<float>::UnitRandom(float seed) {
    if (seed > 0.0f) srand((unsigned int)seed);
    return (float)fn_802AE468() / 32767.0f;
}

// NONMATCHING: 99% instruction order or register choice differs (not analysed further; same helper as UnitRandom)
// 8000FDA8
template<> float Wml::Math<float>::SymmetricRandom(float seed) {
    if (seed > 0.0f) srand((unsigned int)seed);
    return (float)(2.0 * ((float)fn_802AE468() / 32767.0f) - 1.0);
}
