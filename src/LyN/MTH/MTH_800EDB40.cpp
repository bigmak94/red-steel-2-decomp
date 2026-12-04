// Script API: MTH float functions. Pilot: only some functions done.
#include "LyN/lyn.h"

extern "C" float fn_800D65D8(float f);   // 1/f

float MTH_FloatTrunc_C(float f, float step) {
    long i = f * fn_800D65D8(step);
    return i * step;
}

float MTH_FloatModulo_C(float a, float b) {
    long i = a / b;
    return a - b * i;
}
