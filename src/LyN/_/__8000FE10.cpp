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
    static float FAbs(float x);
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

// Inline helper (never emitted out of line): using it for the two fabs of IncompleteGammaS gives the target's fpr numbering.
template<> inline float Wml::Math<float>::FAbs(float f) { return (float)__fabs(f); }

// EQUIVALENT: runtime helper not yet named (target `bl fn_802A61DC` = __cvt_fp2unsigned for the seed cast; everything else is exact)
// 8000FE10
template<> float Wml::Math<float>::IntervalRandom(float fMin, float fMax, float fSeed) {
    if (fSeed > 0.0f) srand((unsigned int)fSeed);
    float fRatio = ((float)fn_802AE468()) / ((float)32767);
    return fMin + (fMax - fMin) * fRatio;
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

// 800101B4
template<> float Wml::Math<float>::FastInvSqrt(float v) {
    float f = v;
    int i;
    float fHalf = 0.5f * f;
    i = *(int*)&f;
    i = 0x5f3759df - (i >> 1);
    f = *(float*)&i;
    f = f * (1.5f - fHalf * f * f);
    return f;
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

// 8001044C
template<> float Wml::Math<float>::ModBessel0(float x) {
    if (x < 0.0f) x = -x;
    float t, r;
    int i;
    if (x <= 3.75f) {
        float c[7] = {1.0f, 3.51562285f, 3.08994246f, 1.2067492f, 0.26597321f, 0.036076799f, 0.00458130008f};
        t = x / 3.75f;
        float t2 = t * t;
        r = c[6];
        for (i = 5; i >= 0; --i) {
            r *= t2;
            r += c[i];
        }
    } else {
        float c[9] = {0.398942292f, 0.01328592f, 0.00225318992f, -0.00157564995f, 0.0091628097f,
                      -0.0205770601f, 0.0263553709f, -0.0164763294f, 0.00392377004f};
        t = x / 3.75f;
        float u = 1.0f / t;
        r = c[8];
        for (i = 7; i >= 0; --i) {
            r *= u;
            r += c[i];
        }
        r *= (float)fn_802B844C(x);
        r /= (float)sqrt(x);
    }
    return r;
}

// 800105B0
template<> float Wml::Math<float>::ModBessel1(float x) {
    int sign;
    if (x > 0.0f) {
        sign = 1;
    } else if (x < 0.0f) {
        x = -x;
        sign = -1;
    } else {
        return 0.0f;
    }
    float t, r;
    int i;
    if (x <= 3.75f) {
        float c[7] = {0.5f, 0.878905475f, 0.514988661f, 0.150849342f, 0.0265873298f, 0.00301532005f, 0.000324110006f};
        t = x / 3.75f;
        float t2 = t * t;
        r = c[6];
        for (i = 5; i >= 0; --i) {
            r *= t2;
            r += c[i];
        }
        r *= x;
    } else {
        float c[9] = {0.398942292f, -0.0398802385f, -0.00362018007f, 0.00163801003f, -0.0103155496f,
                      0.0228296705f, -0.0289531201f, 0.0178765394f, -0.00420058984f};
        t = x / 3.75f;
        float u = 1.0f / t;
        r = c[8];
        for (i = 7; i >= 0; --i) {
            r *= u;
            r += c[i];
        }
        r *= (float)fn_802B844C(x);
        r /= (float)sqrt(x);
    }
    r *= (float)sign;
    return r;
}

// 8001075C
template<> float Wml::Math<float>::IncompleteGammaS(float a, float x) {
    float lx;
    if (x > 0.0f) {
        float fAp = a;
        float fSum = 1.0f / a, fDel = fSum;
        for (int i = 1; i <= 100; i++) {
            fAp += 1.0f;
            fDel *= x / fAp;
            fSum += fDel;
            if (FAbs(fDel) < 3.00000011e-07f * FAbs(fSum)) {
                lx = (float)fn_802B8454(x);
                float lg = LogGamma(a);
                float fArg = (a * lx) + (-x);
                return fSum * (float)fn_802B844C(fArg - lg);
            }
        }
    }
    if (x == 0.0f) return 0.0f;
    return 3.40282205e38f;
}

// 8001086C
template<> float Wml::Math<float>::IncompleteGammaCF(float a, float x) {
    float lx;
    float fA0 = 1.0f, fA1 = x;
    float fB0 = 0.0f, fB1 = 1.0f;
    float fGold = 0.0f, fFac = 1.0f;
    for (int i = 1; i <= 100; i++) {
        float fI = (float)i;
        float fImA = fI - a;
        fA0 = (fA1 + fA0 * fImA) * fFac;
        fB0 = (fB1 + fB0 * fImA) * fFac;
        float fIF = fI * fFac;
        fA1 = x * fA0 + fIF * fA1;
        fB1 = x * fB0 + fIF * fB1;
        if (fA1 != 0.0f) {
            fFac = 1.0f / fA1;
            float fG = fB1 * fFac;
            if ((float)__fabs((fG - fGold) / fG) < 3.00000011e-07f) {
                lx = (float)fn_802B8454(x);
                float lg = LogGamma(a);
                float fArg = (a * lx) + (-x);
                return fG * (float)fn_802B844C(fArg - lg);
            }
            fGold = fG;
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
