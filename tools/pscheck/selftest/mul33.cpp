// pscheck selftest: copy of MTH_Matrix44Mul33 (src/LyN/MTH/MTH_80037498.cpp).
// Shape: whole `asm` function with psq_l / psq_st of single floats (W = 1), ps_mul and the ps_sum1 / ps_sum0
// pair that folds a dot product; the 3x3 block only, the rest of out must stay untouched.
#include "LyN/lyn.h"

// Hand-written paired-single routine: out = a * b on the 3x3 block only (row 3 / column 3 of out untouched):
//   out[i][j] = a[i][0]*b[0][j] + a[i][1]*b[1][j] + a[i][2]*b[2][j]
// Columns 0-1 with ps_muls/ps_madds, column 2 as a dot product (ps_mul + ps_sum). out must not alias a or b.
#ifdef __MWERKS__
asm void MTH_Matrix44Mul33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    nofralloc
    psq_l f0, 0x0(r4), 0, 0
    psq_l f6, 0x0(r5), 0, 0
    psq_l f8, 0x10(r5), 0, 0
    ps_muls0 f12, f6, f0
    psq_l f1, 0x8(r4), 1, 0
    ps_madds1 f12, f8, f0, f12
    psq_l f10, 0x20(r5), 0, 0
    ps_madds0 f12, f10, f1, f12
    psq_l f7, 0x8(r5), 1, 0
    psq_l f9, 0x18(r5), 1, 0
    psq_st f12, 0x0(r3), 0, 0
    ps_merge00 f9, f7, f9
    psq_l f11, 0x28(r5), 1, 0
    ps_mul f12, f0, f9
    ps_mul f13, f1, f11
    psq_l f2, 0x10(r4), 0, 0
    ps_sum1 f12, f13, f12, f12
    psq_l f3, 0x18(r4), 1, 0
    ps_sum0 f13, f12, f12, f12
    psq_st f13, 0x8(r3), 1, 0
    ps_muls0 f12, f6, f2
    psq_l f4, 0x20(r4), 0, 0
    ps_madds1 f13, f8, f2, f12
    psq_l f5, 0x28(r4), 1, 0
    ps_madds0 f7, f10, f3, f13
    ps_mul f12, f2, f9
    ps_mul f13, f3, f11
    psq_st f7, 0x10(r3), 0, 0
    ps_sum1 f12, f13, f12, f12
    ps_sum0 f13, f12, f12, f12
    psq_st f13, 0x18(r3), 1, 0
    ps_muls0 f12, f6, f4
    ps_madds1 f13, f8, f4, f12
    ps_madds0 f7, f10, f5, f13
    psq_st f7, 0x20(r3), 0, 0
    ps_mul f12, f4, f9
    ps_mul f13, f5, f11
    ps_sum1 f12, f13, f12, f12
    ps_sum0 f13, f12, f12, f12
    psq_st f13, 0x28(r3), 1, 0
    blr
}
#else
void MTH_Matrix44Mul33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    // PORT NOTE: plain C form of the paired-single routine above (tools/pscheck).
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            out->m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j];
        }
    }
}
#endif
