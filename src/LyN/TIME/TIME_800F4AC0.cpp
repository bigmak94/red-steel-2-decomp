// Script API: TIME. Pilot: only some functions done.
#include "LyN/lyn.h"

extern "C" float fn_800279B0();   // real time in seconds

long TIME_RealElapsed_C(float start, float duration) {
    return fn_800279B0() - start >= duration;
}
