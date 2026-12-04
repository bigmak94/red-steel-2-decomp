// Script API: MTH float functions. Pilot: only some functions done.
#include "LyN/lyn.h"

extern "C" float fn_80032FAC(float f);   // 1/sqrt
extern "C" int fn_802AE468();             // rand()

float MTH_FloatSqrt_C(float f) {
    float r = 0.0f;
    if (f > 0.0f) r = f * fn_80032FAC(f);
    return r;
}

float MTH_FloatRand_C(float lo, float hi) {
    float r = (float)fn_802AE468() / 32767.0f;
    return r * (hi - lo) + lo;
}
