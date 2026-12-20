// pscheck selftest: copy of fn_8003A7FC (src/LyN/MTH/MTH_8003A620.cpp), the engine's Vec3 negate.
// Shape: one asm block that is the whole body, with a scalar tail (lfs / fneg / stfs) beside the pair.
// The alternative is written at block granularity (the asm and the register variables it needs).
#include "LyN/lyn.h"

// Negated copy of a vector.
extern "C" void fn_8003A7FC(MTH_tt_Vector3* out, const MTH_tt_Vector3* in) {
#ifdef __MWERKS__
    register float z;
    register float xy;
    register const MTH_tt_Vector3* s = in;
    register MTH_tt_Vector3* d = out;
    asm { psq_l xy, 0(s), 0, 0; lfs z, 8(s); ps_neg xy, xy; fneg z, z; psq_st xy, 0(d), 0, 0; stfs z, 8(d) }
#else
    // PORT NOTE: plain C form of the paired-single code above (tools/pscheck).
    float x = -in->x;
    float y = -in->y;
    float z = -in->z;
    out->x = x;
    out->y = y;
    out->z = z;
#endif
}
