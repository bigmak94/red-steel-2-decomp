// pscheck selftest: a DELIBERATELY WRONG plain C version of MTH_Matrix44RealMul
// (src/LyN/MTH/MTH_80037498.cpp): the operands are swapped, it computes b * a. The harness must report FAIL;
// see EXPECTED. (Zero, identity and other commuting inputs agree, so the first failing input is a pair of
// rotation matrices.)
#include "LyN/lyn.h"

#ifdef __MWERKS__
asm void MTH_Matrix44RealMul_Swapped(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    nofralloc
    psq_l f0, 0x0(r4), 0, 0
    psq_l f2, 0x0(r5), 0, 0
    ps_muls0 f6, f2, f0
    psq_l f3, 0x10(r5), 0, 0
    psq_l f4, 0x20(r5), 0, 0
    ps_madds1 f6, f3, f0, f6
    psq_l f1, 0x8(r4), 0, 0
    psq_l f5, 0x30(r5), 0, 0
    ps_madds0 f6, f4, f1, f6
    psq_l f0, 0x10(r4), 0, 0
    ps_madds1 f6, f5, f1, f6
    psq_l f1, 0x18(r4), 0, 0
    ps_muls0 f8, f2, f0
    ps_madds1 f8, f3, f0, f8
    psq_l f0, 0x20(r4), 0, 0
    ps_madds0 f8, f4, f1, f8
    ps_madds1 f8, f5, f1, f8
    psq_l f1, 0x28(r4), 0, 0
    ps_muls0 f10, f2, f0
    ps_madds1 f10, f3, f0, f10
    psq_l f0, 0x30(r4), 0, 0
    ps_madds0 f10, f4, f1, f10
    ps_madds1 f10, f5, f1, f10
    psq_l f1, 0x38(r4), 0, 0
    ps_muls0 f12, f2, f0
    psq_l f2, 0x8(r5), 0, 0
    ps_madds1 f12, f3, f0, f12
    psq_l f0, 0x0(r4), 0, 0
    ps_madds0 f12, f4, f1, f12
    psq_l f3, 0x18(r5), 0, 0
    ps_madds1 f12, f5, f1, f12
    psq_l f1, 0x8(r4), 0, 0
    ps_muls0 f7, f2, f0
    psq_l f4, 0x28(r5), 0, 0
    ps_madds1 f7, f3, f0, f7
    psq_l f5, 0x38(r5), 0, 0
    ps_madds0 f7, f4, f1, f7
    psq_l f0, 0x10(r4), 0, 0
    ps_madds1 f7, f5, f1, f7
    psq_l f1, 0x18(r4), 0, 0
    ps_muls0 f9, f2, f0
    psq_st f6, 0x0(r3), 0, 0
    ps_madds1 f9, f3, f0, f9
    psq_l f0, 0x20(r4), 0, 0
    ps_madds0 f9, f4, f1, f9
    psq_st f8, 0x10(r3), 0, 0
    ps_madds1 f9, f5, f1, f9
    psq_l f1, 0x28(r4), 0, 0
    ps_muls0 f11, f2, f0
    psq_st f10, 0x20(r3), 0, 0
    ps_madds1 f11, f3, f0, f11
    psq_l f0, 0x30(r4), 0, 0
    ps_madds0 f11, f4, f1, f11
    psq_st f12, 0x30(r3), 0, 0
    ps_madds1 f11, f5, f1, f11
    psq_l f1, 0x38(r4), 0, 0
    ps_muls0 f13, f2, f0
    psq_st f7, 0x8(r3), 0, 0
    ps_madds1 f13, f3, f0, f13
    psq_st f9, 0x18(r3), 0, 0
    ps_madds0 f13, f4, f1, f13
    psq_st f11, 0x28(r3), 0, 0
    ps_madds1 f13, f5, f1, f13
    psq_st f13, 0x38(r3), 0, 0
    blr
}
#else
void MTH_Matrix44RealMul_Swapped(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    // PORT NOTE: plain C form of the paired-single routine above (tools/pscheck).
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            out->m[i][j] = b->m[i][0] * a->m[0][j] + b->m[i][1] * a->m[1][j] + b->m[i][2] * a->m[2][j] + b->m[i][3] * a->m[3][j];
        }
    }
}
#endif
