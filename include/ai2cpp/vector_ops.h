#ifndef AI2CPP_VECTOR_OPS_H
#define AI2CPP_VECTOR_OPS_H
// Free vector operators (verified 100%: __ml__FRC6vectorf, __ml__FfRC6vector, __dv__FRC6vectorf).
// Include this instead of defining them yourself.
#include "ai2cpp/scr2cpp.h"
inline vector operator*(const vector& v, float f) { return vector(v.x * f, v.y * f, v.z * f); }
inline vector operator*(float f, const vector& v) { return vector(v.x * f, v.y * f, v.z * f); }
inline vector operator/(const vector& v, float f) { return vector(v.x / f, v.y / f, v.z / f); }

#endif
