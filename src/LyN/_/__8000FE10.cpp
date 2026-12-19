// Wild Magic math (Wml::Math<float>): random, fast trig/inverse trig, gamma and Bessel functions, 8000FE10-800109BC.
// Packet D0408. The static initializer __sinit_\WmlMath_cpp (800109BC) is written at the end of this file; the compiler
// names it after this file, and tools/sinit_map.json needs an entry (__8000FE10.cpp -> __sinit_\WmlMath_cpp) to score it.
#include "LyN/lyn.h"

extern "C" int fn_802AE468();                       // rand()
extern "C" void srand(unsigned int seed);
extern "C" double sqrt(double x);
extern "C" double fn_802B844C(double);              // exp thunk
extern "C" double fn_802B8454(double);              // log thunk
extern float lbl_8054DB08;                          // PI/2 (float), set by the static initializer

namespace Wml {
template<class Real> class Math {
public:
    static float IntervalRandom(float fMin, float fMax, float fSeed);
    static float FastSin0(float x);
    static float FastSin1(float x);
    static float FastCos0(float x);
    static float FastCos1(float x);
    static float FastTan0(float x);
    static float FastTan1(float x);
    static float FastInvSin(float x);
    static float FastInvCos(float x);
    static float FastInvTan0(float x);
    static float FastInvTan1(float x);
    static float FastInvSqrt(float x);
    static float LogGamma(float x);
    static float Gamma(float x);
    static float IncompleteGamma(float a, float x);
    static float Erf(float x);
    static float Erfc(float x);
    static float ModBessel0(float x);
    static float ModBessel1(float x);
    static float IncompleteGammaS(float a, float x);
    static float IncompleteGammaCF(float a, float x);
    static const float PI, TWO_PI, HALF_PI, INV_PI, INV_TWO_PI, DEG_TO_RAD, RAD_TO_DEG;
};
}  // namespace Wml

// NONMATCHING: 99.2% register allocation of the rand() to float conversion and the fmadds operand order
// 8000FE10
template<> float Wml::Math<float>::IntervalRandom(float fMin, float fMax, float fSeed) {
    if (fSeed > 0.0f) srand((unsigned int)fSeed);
    return ((float)fn_802AE468() / 32767.0f) * (fMax - fMin) + fMin;
}

// 8000FEA4
template<> float Wml::Math<float>::FastSin0(float x) {
    float t = x * x;
    float p = 0.0076100002f;
    p *= t;
    p -= 0.166050002f;
    p *= t;
    p += 1.0f;
    p *= x;
    return p;
}

// 8000FED0
template<> float Wml::Math<float>::FastSin1(float x) {
    float t = x * x;
    float p = -2.39000002e-08f;
    p *= t;
    p += 2.75260004e-06f;
    p *= t;
    p -= 0.000198409005f;
    p *= t;
    p += 0.00833333191f;
    p *= t;
    p -= 0.166666672f;
    p *= t;
    p += 1.0f;
    p *= x;
    return p;
}

// 8000FF20
template<> float Wml::Math<float>::FastCos0(float x) {
    float t = x * x;
    float p = 0.0370500013f;
    p *= t;
    p -= 0.496699989f;
    p *= t;
    p += 1.0f;
    return p;
}

// 8000FF44
template<> float Wml::Math<float>::FastCos1(float x) {
    float t = x * x;
    float p = -2.60500002e-07f;
    p *= t;
    p += 2.47609005e-05f;
    p *= t;
    p -= 0.00138883968f;
    p *= t;
    p += 0.0416666418f;
    p *= t;
    p -= 0.5f;
    p *= t;
    p += 1.0f;
    return p;
}

// 8000FF8C
template<> float Wml::Math<float>::FastTan0(float x) {
    float t = x * x;
    float p = 0.203299999f;
    p *= t;
    p += 0.317550004f;
    p *= t;
    p += 1.0f;
    p *= x;
    return p;
}

// 8000FFB8
template<> float Wml::Math<float>::FastTan1(float x) {
    float t = x * x;
    float p = 0.00951680914f;
    p *= t;
    p += 0.00290052500f;
    p *= t;
    p += 0.0245650895f;
    p *= t;
    p += 0.0533740595f;
    p *= t;
    p += 0.133392394f;
    p *= t;
    p += 0.333331406f;
    p *= t;
    p += 1.0f;
    p *= x;
    return p;
}

// 80010014
template<> float Wml::Math<float>::FastInvSin(float x) {
    float s = (float)sqrt(1.0f - x);
    float p = -0.0187292993f;
    p *= x;
    p += 0.0742610022f;
    p *= x;
    p -= 0.212114394f;
    p *= x;
    p += 1.57072878f;
    return lbl_8054DB08 - s * p;
}

// 80010088
template<> float Wml::Math<float>::FastInvCos(float x) {
    float s = (float)sqrt(1.0f - x);
    float p = -0.0187292993f;
    p *= x;
    p += 0.0742610022f;
    p *= x;
    p -= 0.212114394f;
    p *= x;
    p += 1.57072878f;
    p *= s;
    return p;
}

// 800100FC
template<> float Wml::Math<float>::FastInvTan0(float x) {
    float t = x * x;
    float p = 0.0208350997f;
    p *= t;
    p -= 0.085133001f;
    p *= t;
    p += 0.180141002f;
    p *= t;
    p -= 0.330299497f;
    p *= t;
    p += 0.999866009f;
    p *= x;
    return p;
}

// 80010140
template<> float Wml::Math<float>::FastInvTan1(float x) {
    float t = x * x;
    float p = 0.00286622578f;
    p *= t;
    p -= 0.0161657371f;
    p *= t;
    p += 0.0429096147f;
    p *= t;
    p -= 0.0752896369f;
    p *= t;
    p += 0.106562637f;
    p *= t;
    p -= 0.142088994f;
    p *= t;
    p += 0.199935511f;
    p *= t;
    p -= 0.333331466f;
    p *= t;
    p += 1.0f;
    p *= x;
    return p;
}

// NONMATCHING: 99.2% register allocation around the bit-cast and the Newton step
// 800101B4
template<> float Wml::Math<float>::FastInvSqrt(float v) {
    long i = *(long*)&v;
    i = 0x5F3759DF - (i >> 1);
    float y = *(float*)&i;
    return y * (1.5f - (y * ((0.5f * v) * y)));
}

// 800101FC
template<> float Wml::Math<float>::LogGamma(float x) {
    float c[6] = {76.1800919f, -86.5053177f, 24.0140991f, -1.23173952f, 0.00120857998f, -5.36382004e-06f};
    float f30 = x - 1.0f;
    float tmp = 5.5f + f30;
    tmp = tmp - (0.5f + f30) * (float)fn_802B8454(tmp);
    float ser = 1.0f;
    for (int k = 0; k < 6; ++k) {
        f30 += 1.0f;
        ser += c[k] / f30;
    }
    return -tmp + (float)fn_802B8454(2.50662827f * ser);
}

// 800102DC
template<> float Wml::Math<float>::Gamma(float x) {
    return (float)fn_802B844C(LogGamma(x));
}

// 80010304
template<> float Wml::Math<float>::IncompleteGamma(float a, float x) {
    if (x < 1.0f + a) return IncompleteGammaS(a, x);
    return 1.0f - IncompleteGammaCF(a, x);
}

// 80010344
template<> float Wml::Math<float>::Erf(float x) {
    return 1.0f - Erfc(x);
}

// 8001036C
template<> float Wml::Math<float>::Erfc(float x) {
    float c[10] = {-1.26551223f, 1.00002372f, 0.374091953f, 0.0967841819f, -0.186288059f,
                   0.278868079f, -1.13520396f, 1.48851585f, -0.822152257f, 0.170872763f};
    float ax = (float)__fabs(x);
    float t = 1.0f / (0.5f * ax + 1.0f);
    float p = c[9];
    for (int k = 9; k >= 0; --k) p = t * p + c[k];
    float y = t * (float)fn_802B844C((-ax) * ax + p);
    if (x >= 0.0f) return y;
    return 2.0f - y;
}

// NONMATCHING: 95.5% register allocation and the position of the reciprocal in the large-argument branch
// 8001044C
template<> float Wml::Math<float>::ModBessel0(float x) {
    float ax = x;
    if (x < 0.0f) ax = -x;
    if (ax <= 3.75f) {
        float c[7] = {1.0f, 3.51562285f, 3.08994246f, 1.2067492f, 0.26597321f, 0.036076799f, 0.00458130008f};
        float t = ax / 3.75f;
        float t2 = t * t;
        float p = c[6];
        for (int k = 5; k >= 0; --k) {
            p *= t2;
            p += c[k];
        }
        return p;
    }
    float c[9] = {0.398942292f, 0.01328592f, 0.00225318992f, -0.00157564995f, 0.0091628097f,
                  -0.0205770601f, 0.0263553709f, -0.0164763294f, 0.00392377004f};
    float t = ax / 3.75f;
    float u = 1.0f / t;
    float p = c[8];
    for (int k = 7; k >= 0; --k) {
        p *= u;
        p += c[k];
    }
    p *= (float)fn_802B844C(ax);
    return p / (float)sqrt(ax);
}

// NONMATCHING: 94.3% register allocation; the sign multiply is shared by both branches as in the target
// 800105B0
template<> float Wml::Math<float>::ModBessel1(float x) {
    float ax;
    int sign;
    if (x > 0.0f) {
        ax = x;
        sign = 1;
    } else if (x < 0.0f) {
        ax = -x;
        sign = -1;
    } else {
        return 0.0f;
    }
    float r;
    if (ax <= 3.75f) {
        float c[7] = {0.5f, 0.878905475f, 0.514988661f, 0.150849342f, 0.0265873298f, 0.00301532005f, 0.000324110006f};
        float t = ax / 3.75f;
        float t2 = t * t;
        float p = c[6];
        for (int k = 5; k >= 0; --k) {
            p *= t2;
            p += c[k];
        }
        r = p * ax;
    } else {
        float c[9] = {0.398942292f, -0.0398802385f, -0.00362018007f, 0.00163801003f, -0.0103155496f,
                      0.0228296705f, -0.0289531201f, 0.0178765394f, -0.00420058984f};
        float t = ax / 3.75f;
        float u = 1.0f / t;
        float p = c[8];
        for (int k = 7; k >= 0; --k) {
            p *= u;
            p += c[k];
        }
        p *= (float)fn_802B844C(ax);
        r = p / (float)sqrt(ax);
    }
    return r * (float)sign;
}

// NONMATCHING: 96.8% register allocation (eps and 1.0f loaded into different fprs) and the final x != 0 branch layout
// 8001075C
template<> float Wml::Math<float>::IncompleteGammaS(float a, float x) {
    if (x > 0.0f) {
        float f5 = a;
        float f30 = 1.0f / a;
        float f6 = f30;
        for (int n = 0; n < 100; ++n) {
            f5 = f5 + 1.0f;
            f6 = f6 * (x / f5);
            f30 = f30 + f6;
            if ((float)__fabs(f6) < 3.00000011e-07f * (float)__fabs(f30)) {
                float lx = (float)fn_802B8454(x);
                float lg = LogGamma(a);
                float e = (a * lx) + (-x);
                return f30 * (float)fn_802B844C(e - lg);
            }
        }
    }
    if (0.0f != x) return 3.40282205e38f;
    return 0.0f;
}

// NONMATCHING: 90.7% register allocation in the continued-fraction recurrence (logic matches)
// 8001086C
template<> float Wml::Math<float>::IncompleteGammaCF(float a, float x) {
    float p7 = 1.0f, p9 = 0.0f, p10 = 1.0f, p11 = 0.0f, p12 = 1.0f, p4 = 1.0f, p5 = 0.0f;
    float p6 = x;
    float eps = 3.00000011e-07f;
    for (int n = 1; n <= 100; ++n) {
        float fn = (float)n;
        float d = fn - a;
        float q = fn * p12;
        float t7 = p7 * d + p6;
        float t3 = p9 * d + p10;
        p6 = q * p6;
        p7 = p12 * t7;
        p9 = p12 * t3;
        float t10 = q * p10;
        p6 = x * p7 + p6;
        p10 = x * p9 + t10;
        if (p5 != p6) {
            p12 = p4 / p6;
            float del = p10 * p12;
            float r = (del - p11) / del;
            if ((float)__fabs(r) < eps) {
                float lx = (float)fn_802B8454(x);
                float lg = LogGamma(a);
                float e = (a * lx) + (-x);
                return del * (float)fn_802B844C(e - lg);
            }
            p11 = del;
        }
    }
    return 3.40282205e38f;
}

// __sinit_\WmlMath_cpp (800109BC): the seven constants, each built once behind its own guard byte
// (lbl_8054DB1C..DB22). Compiled as __sinit_\__8000FE10_cpp here; `check` scores it as __sinit_\WmlMath_cpp through
// tools/sinit_map.json: 97.8%, instruction-identical. Only symbol NAMES differ: the seven constants
// (PI/TWO_PI/HALF_PI/INV_PI/INV_TWO_PI/DEG_TO_RAD/RAD_TO_DEG__Q23Wml7Math<f> here, lbl_8054DB00..DB18 in the target) and
// their guard bytes (@GUARD@NAME__Q23Wml7Math<f> here, lbl_8054DB1C..DB22 in the target). With those 14 names applied
// to the target object the sinit is 100% exact (checked on a patched copy).
namespace std {
float atan(float);
}
template<> const float Wml::Math<float>::PI = (float)(4.0 * std::atan(1.0f));
template<> const float Wml::Math<float>::TWO_PI = 2.0f * Wml::Math<float>::PI;
template<> const float Wml::Math<float>::HALF_PI = 0.5f * Wml::Math<float>::PI;
template<> const float Wml::Math<float>::INV_PI = 1.0f / Wml::Math<float>::PI;
template<> const float Wml::Math<float>::INV_TWO_PI = 1.0f / Wml::Math<float>::TWO_PI;
template<> const float Wml::Math<float>::DEG_TO_RAD = Wml::Math<float>::PI / 180.0f;
template<> const float Wml::Math<float>::RAD_TO_DEG = 180.0f / Wml::Math<float>::PI;
