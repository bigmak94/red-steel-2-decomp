// Script API: MTH vector functions (_C) and their script-VM natives. Pilot: only some functions done.
#include "LyN/lyn.h"

extern "C" int fn_800A30AC(float f);                                  // float is finite / valid
extern "C" void fn_80033584(MTH_tt_Vector3* out, MTH_tt_Vector3* in);  // normalize
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, MTH_tt_Vector3* in, float s);  // scale

long MTH_VecIsValid_C(MTH_tt_Vector3* v) {
    if (!v || !fn_800A30AC(v->x) || !fn_800A30AC(v->y) || !fn_800A30AC(v->z)) return 0;
    return 1;
}

void MTH_VecSetNorm_C(MTH_tt_Vector3* v, float norm) {
    fn_80033584(v, v);
    fn_80015FD4(v, v, norm);
}
