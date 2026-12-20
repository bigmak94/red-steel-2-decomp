// pscheck selftest: copy of MTH_Vec3AddScale (src/LyN/MTH/MTH_8003249C.cpp).
// Shape: a float PARAMETER copied into a register variable and used as the multiplier of ps_madds0 / fmadds.
// Only ps0 of such a variable is defined (the caller's register holds anything in ps1); the block uses ps0
// only, so the check goes through. d may be a or b.
#include "LyN/lyn.h"

// 80032FCC: d = a + b * s
void MTH_Vec3AddScale(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s) {
#ifdef __MWERKS__
    register float sr = s;
    register const MTH_tt_Vector3* ra = a;
    register const MTH_tt_Vector3* rb = b;
    register MTH_tt_Vector3* rd = d;
    register float axy;
    register float bxy;
    register float az;
    register float bz;
    asm {
        psq_l axy, 0(ra), 0, 0
        psq_l bxy, 0(rb), 0, 0
        lfs az, 8(ra)
        lfs bz, 8(rb)
        ps_madds0 axy, bxy, sr, axy
        fmadds az, bz, sr, az
        psq_st axy, 0(rd), 0, 0
        stfs az, 8(rd)
    }
#else
    // PORT NOTE: plain C form of the paired-single code above (tools/pscheck).
    float x = a->x + b->x * s;
    float y = a->y + b->y * s;
    float z = a->z + b->z * s;
    d->x = x;
    d->y = y;
    d->z = z;
#endif
}
