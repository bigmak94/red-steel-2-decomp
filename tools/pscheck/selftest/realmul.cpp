// pscheck selftest: copy of MTH_Matrix44RealMul (src/LyN/MTH/MTH_80037498.cpp).
// Shape: a long whole `asm` function built from ps_muls0 / ps_madds0 / ps_madds1 (fused multiply-adds by
// one half of a register), three pointer parameters. The routine does not allow out to alias a or b
// (tools/pscheck/overrides.py says so, and why).
#include "LyN/lyn.h"

// Hand-written paired-single routine: out = a * b (full 4x4, row vectors):
//   out[i][j] = a[i][0]*b[0][j] + a[i][1]*b[1][j] + a[i][2]*b[2][j] + a[i][3]*b[3][j]
// Columns 0-1 of every row first, then columns 2-3. out must not alias a or b.
#ifdef __MWERKS__
asm void MTH_Matrix44RealMul(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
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
void MTH_Matrix44RealMul(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    // PORT NOTE: plain C form of the paired-single routine above (tools/pscheck).
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            out->m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j] + a->m[i][3] * b->m[3][j];
        }
    }
}
#endif
