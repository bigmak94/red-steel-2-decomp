// pscheck selftest: the bounding-box merge of K3D_ShadowInstance::UpdateBVChange
// (src/LyN/math/math_80265A6C.cpp), cut out into a free function: the asm block is the original, the four
// register pointers were `(char*)&acc + 0xC` etc. there and are parameters here.
// Shape: ps_sub + ps_sel (componentwise minimum and maximum) on physical registers f0-f8, inside a branch
// of C code, with pointers that are both read and written. Alternative at block granularity.
#include "LyN/lyn.h"

// (lo, hi) grows to contain (lo2, hi2); with `first` set it is simply replaced.
void BV_BoxAccumulate(MTH_tt_Vector3* lo, MTH_tt_Vector3* hi, const MTH_tt_Vector3* lo2, const MTH_tt_Vector3* hi2,
                      unsigned long first) {
    if (first != 0) {
        *lo = *lo2;
        *hi = *hi2;
    } else {
#ifdef __MWERKS__
        // lo = componentwise min, hi = componentwise max (paired-single ps_sub / ps_sel)
        register char* pl = (char*)lo;
        register char* pl2 = (char*)lo2;
        register char* ph = (char*)hi;
        register char* ph2 = (char*)hi2;
        asm {
            psq_l f5, 0(pl), 0, 0
            psq_l f4, 0(pl2), 0, 0
            psq_l f2, 8(pl), 1, 0
            psq_l f1, 8(pl2), 1, 0
            ps_sub f3, f5, f4
            psq_l f8, 0(ph), 0, 0
            ps_sub f0, f2, f1
            psq_l f7, 0(ph2), 0, 0
            ps_sel f3, f3, f4, f5
            psq_l f5, 8(ph), 1, 0
            ps_sub f6, f8, f7
            psq_l f4, 8(ph2), 1, 0
            ps_sel f0, f0, f1, f2
            psq_st f3, 0(pl), 0, 0
            ps_sub f1, f5, f4
            ps_sel f6, f6, f8, f7
            psq_st f0, 8(pl), 1, 0
            ps_sel f1, f1, f5, f4
            psq_st f6, 0(ph), 0, 0
            psq_st f1, 8(ph), 1, 0
        }
#else
        // PORT NOTE: plain C form of the paired-single code above (tools/pscheck).
        float lx = lo->x, ly = lo->y, lz = lo->z;
        float hx = hi->x, hy = hi->y, hz = hi->z;
        float l2x = lo2->x, l2y = lo2->y, l2z = lo2->z;
        float h2x = hi2->x, h2y = hi2->y, h2z = hi2->z;
        lo->x = (l2x < lx) ? l2x : lx;
        lo->y = (l2y < ly) ? l2y : ly;
        lo->z = (l2z < lz) ? l2z : lz;
        hi->x = (h2x > hx) ? h2x : hx;
        hi->y = (h2y > hy) ? h2y : hy;
        hi->z = (h2z > hz) ? h2z : hz;
#endif
    }
}
