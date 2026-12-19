// pscheck selftest: copy of MTH_Matrix44SetIdentity (src/LyN/MTH/MTH_80037498.cpp).
// Shape: an asm block fed by register variables that C code initialised with constants (the compiler loads
// them with lfs, which fills both halves; the block stores the (0, 0) pair of `z` relying on that), and
// ps_merge00 to build the (0, 1) and (1, 0) pairs. Alternative at block granularity.
#include "LyN/lyn.h"

// m = identity. Paired-single stores of the (1,0) / (0,1) / (0,0) pairs.
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m) {
#ifdef __MWERKS__
    register float* _m = (float*)m;
    register float w = 1.0f;
    register float z = 0.0f;
    register float zw;
    asm {
        psq_st z, 0x8(_m), 0, 0
        ps_merge00 zw, z, w
        ps_merge00 w, w, z
        psq_st z, 0x18(_m), 0, 0
        psq_st w, 0x0(_m), 0, 0
        psq_st zw, 0x10(_m), 0, 0
        psq_st z, 0x20(_m), 0, 0
        psq_st w, 0x28(_m), 0, 0
        psq_st z, 0x30(_m), 0, 0
        psq_st zw, 0x38(_m), 0, 0
    }
#else
    // PORT NOTE: plain C form of the paired-single code above (tools/pscheck).
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            m->m[i][j] = (i == j) ? 1.0f : 0.0f;
        }
    }
#endif
}
