// pscheck selftest: two DELIBERATELY WRONG plain C versions of MTH_Matrix44Transp33
// (src/LyN/MTH/MTH_80037498.cpp). The harness must report FAIL for both; see EXPECTED.
#include "LyN/lyn.h"

// Wrong version 1: one index is not transposed (out[1][2] takes in[1][2] instead of in[2][1]).
#ifdef __MWERKS__
asm void MTH_Matrix44Transp33_WrongIndex(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in) {
    nofralloc
    psq_l f0, 0x0(r4), 0, 0
    psq_l f1, 0x10(r4), 0, 0
    psq_l f2, 0x8(r4), 0, 0
    ps_merge00 f4, f0, f1
    psq_l f3, 0x18(r4), 0, 0
    ps_merge11 f1, f0, f1
    psq_l f0, 0x20(r4), 0, 0
    psq_st f4, 0x0(r3), 0, 0
    ps_merge00 f4, f2, f3
    psq_st f1, 0x10(r3), 0, 0
    ps_merge11 f1, f0, f0
    psq_l f2, 0x28(r4), 0, 0
    psq_st f4, 0x20(r3), 0, 0
    stfs f0, 0x8(r3)
    stfs f1, 0x18(r3)
    stfs f2, 0x28(r3)
    blr
}
#else
void MTH_Matrix44Transp33_WrongIndex(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in) {
    // PORT NOTE: plain C form of the paired-single routine above (tools/pscheck).
    // Everything is read before anything is written: the asm works in place (out == in), so must this.
    float m00 = in->m[0][0], m01 = in->m[0][1], m02 = in->m[0][2];
    float m10 = in->m[1][0], m11 = in->m[1][1], m12 = in->m[1][2];
    float m20 = in->m[2][0], m21 = in->m[2][1], m22 = in->m[2][2];
    out->m[0][0] = m00; out->m[0][1] = m10; out->m[0][2] = m20;
    out->m[1][0] = m01; out->m[1][1] = m11; out->m[1][2] = m12;
    out->m[2][0] = m02; out->m[2][1] = m12; out->m[2][2] = m22;
}
#endif

// Wrong version 2: right for two different matrices, wrong in place. The asm reads every element before it
// stores the one that overwrites it, so MTH_Matrix44Transp33(m, m) works; this loop does not.
#ifdef __MWERKS__
asm void MTH_Matrix44Transp33_InPlaceBug(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in) {
    nofralloc
    psq_l f0, 0x0(r4), 0, 0
    psq_l f1, 0x10(r4), 0, 0
    psq_l f2, 0x8(r4), 0, 0
    ps_merge00 f4, f0, f1
    psq_l f3, 0x18(r4), 0, 0
    ps_merge11 f1, f0, f1
    psq_l f0, 0x20(r4), 0, 0
    psq_st f4, 0x0(r3), 0, 0
    ps_merge00 f4, f2, f3
    psq_st f1, 0x10(r3), 0, 0
    ps_merge11 f1, f0, f0
    psq_l f2, 0x28(r4), 0, 0
    psq_st f4, 0x20(r3), 0, 0
    stfs f0, 0x8(r3)
    stfs f1, 0x18(r3)
    stfs f2, 0x28(r3)
    blr
}
#else
void MTH_Matrix44Transp33_InPlaceBug(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in) {
    // PORT NOTE: plain C form of the paired-single routine above (tools/pscheck).
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            out->m[i][j] = in->m[j][i];
        }
    }
}
#endif
