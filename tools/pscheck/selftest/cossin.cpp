// pscheck selftest: copies of fn_80037CE0 and CosSin (src/LyN/MTH/MTH_80037498.cpp).
// Shapes:
//   fn_80037CE0  whole `asm` function with ps_cmpu0 / ps_cmpu1 + bgt on two CR fields, labels and
//                branches, constant pairs loaded through `la rN, symbol(r2)`, and a PAIR returned in f1
//                (sin in ps0, cos in ps1). Its argument must hold the angle in both halves.
//   CosSin       C++ function with asm blocks between C statements, which CALLS fn_80037CE0 and takes
//                both halves of the returned register (ps_sel clamps each to [-1, 1]).
// A pair cannot be returned in a C float, so the plain C side returns a struct of two floats and the
// prototype is part of the alternative. overrides.py tells the harness that fn_80037CE0 returns a pair,
// takes (x, x), and is defined for 0 <= x < 2pi.
#ifdef __MWERKS__
extern "C" float fn_80037CE0(float x);   // (sin x, cos x) pair in f1 for x in [0, 2pi) (asm, see below)
#else
// PORT NOTE: the pair the asm routine returns in f1 (tools/pscheck).
struct MTH_tt_SinCos { float sin, cos; };
MTH_tt_SinCos fn_80037CE0(float x);
#endif

// Cos and sin of a (any sign): cos stored through the first pointer, sin through the second. The pair
// (sin, cos) of |a| comes from fn_80037CE0 in f1; each lane is clamped to [-1, 1] with ps_sel (the {-1, -1}
// pair at lbl_8054F370), and sin is negated for a negative angle.
extern const float lbl_8054F370[2];
void CosSin(float a, float* c, float* s) {
#ifdef __MWERKS__
    register float* pc = c;
    register float* ps = s;
    register const float* k = lbl_8054F370;
    register float x, t, lim, absl;
    if (a >= 0.0f) {
        x = a;
        asm { ps_merge00 x, x, x }
        x = fn_80037CE0(x);
        asm {
            psq_l lim, 0x0(k), 0, 0
            ps_sub t, x, lim
            ps_abs absl, lim
            ps_sel t, t, x, lim
            ps_sub x, t, absl
            ps_sel t, x, absl, t
            psq_st t, 0x0(ps), 1, 0
            ps_merge10 x, t, t
            psq_st x, 0x0(pc), 1, 0
        }
    } else {
        x = a;
        asm {
            ps_merge00 x, x, x
            ps_neg x, x
        }
        x = fn_80037CE0(x);
        asm {
            psq_l lim, 0x0(k), 0, 0
            ps_sub t, x, lim
            ps_abs absl, lim
            ps_sel t, t, x, lim
            ps_sub x, t, absl
            ps_sel t, x, absl, t
            ps_neg t, t
            psq_st t, 0x0(ps), 1, 0
            ps_neg t, t
            ps_merge10 x, t, t
            psq_st x, 0x0(pc), 1, 0
        }
    }
#else
    // PORT NOTE: plain C form of the paired-single code above (tools/pscheck).
    MTH_tt_SinCos r = fn_80037CE0(a >= 0.0f ? a : -a);
    float lim = lbl_8054F370[0];                    // -1
    float sn = (r.sin - lim >= 0.0f) ? r.sin : lim;
    float cs = (r.cos - lim >= 0.0f) ? r.cos : lim;
    sn = (sn + lim >= 0.0f) ? -lim : sn;
    cs = (cs + lim >= 0.0f) ? -lim : cs;
    *s = (a >= 0.0f) ? sn : -sn;                    // sin first, then cos, as the asm stores them
    *c = cs;
#endif
}

// Hand-written paired-single routine: x (both lanes, 0 <= x < 2pi) -> (sin x, cos x) in f1. The angle is
// reduced to y in [0, pi/2] and the result lanes are multiplied by the quadrant signs:
//   x <= pi/2:          y = x,               (sin, cos) = ( S(y),  C(y))
//   pi/2 < x <= pi:     y = pi/2 - (x-pi/2), (sin, cos) = ( S(y), -C(y))
//   pi < x <= 3pi/2:    y = x - pi,          (sin, cos) = (-S(y), -C(y))
//   x > 3pi/2:          y = pi/2 - (x-3pi/2),(sin, cos) = (-S(y),  C(y))
// with S(y) = y*(1 - y2/6 + y2^2/120 - ...), C(y) = 1 - y2/2 + y2^2/24 - ... (y2 = y*y), both Horner
// polynomials evaluated in the two lanes at once (coefficient pairs at lbl_8054F390..lbl_8054F3B0).
extern const float lbl_8054F378[2];   // { 1, -1}
extern const float lbl_8054F380[2];   // {-1,  1}
extern const float lbl_8054F388[2];   // {pi, pi/2}
extern const float lbl_8054F390[2];   // {-2.39e-8, -2.605e-7}
extern const float lbl_8054F398[2];   // {2.7526e-6, 2.47609e-5}
extern const float lbl_8054F3A0[2];   // {1.98409e-4, 1.38884e-3}
extern const float lbl_8054F3A8[2];   // {8.33333e-3, 4.16666e-2}
extern const float lbl_8054F3B0[2];   // {1/6, 1/2}
extern const float lbl_8054F3B8;      // 1
extern const float lbl_8054F3BC;      // -1
extern const float lbl_8054F3C0;      // pi
extern const float lbl_8054F3C4;      // pi/2
extern const float lbl_8054F3C8;      // 3pi/2
#ifdef __MWERKS__
extern "C" asm float fn_80037CE0(float x) {
    nofralloc
    la r3, lbl_8054F388(r2)
    la r4, lbl_8054F390(r2)
    psq_l f0, 0x0(r3), 0, 0
    la r3, lbl_8054F398(r2)
    la r5, lbl_8054F3A0(r2)
    la r6, lbl_8054F3A8(r2)
    la r8, lbl_8054F3B0(r2)
    ps_cmpu0 cr0, f1, f0
    psq_l f2, 0x0(r4), 0, 0
    psq_l f3, 0x0(r3), 0, 0
    psq_l f4, 0x0(r5), 0, 0
    psq_l f5, 0x0(r6), 0, 0
    psq_l f6, 0x0(r8), 0, 0
    lfs f7, lbl_8054F3B8(r2)
    bgt above_pi
    ps_cmpu1 cr1, f1, f0
    bgt cr1, above_half_pi
    ps_mul f0, f1, f1
    ps_madd f2, f2, f0, f3
    ps_msub f2, f2, f0, f4
    ps_madd f2, f2, f0, f5
    ps_msub f2, f2, f0, f6
    ps_madd f0, f2, f0, f7
    ps_mul f2, f0, f1
    ps_merge01 f2, f2, f0
    b done
above_half_pi:
    lfs f0, lbl_8054F3C4(r2)
    la r7, lbl_8054F378(r2)
    ps_sub f1, f1, f0
    ps_sub f1, f0, f1
    ps_mul f0, f1, f1
    ps_madd f2, f2, f0, f3
    psq_l f3, 0x0(r7), 0, 0
    ps_msub f2, f2, f0, f4
    ps_madd f2, f2, f0, f5
    ps_msub f2, f2, f0, f6
    ps_madd f0, f2, f0, f7
    ps_mul f2, f0, f1
    ps_merge01 f2, f2, f0
    ps_mul f2, f2, f3
    b done
above_pi:
    lfs f0, lbl_8054F3C8(r2)
    ps_cmpu0 cr0, f1, f0
    bgt above_3half_pi
    lfs f0, lbl_8054F3C0(r2)
    ps_sub f1, f1, f0
    ps_mul f0, f1, f1
    ps_madd f2, f2, f0, f3
    lfs f3, lbl_8054F3BC(r2)
    ps_msub f2, f2, f0, f4
    ps_madd f2, f2, f0, f5
    ps_msub f2, f2, f0, f6
    ps_madd f0, f2, f0, f7
    ps_mul f2, f0, f1
    ps_merge01 f2, f2, f0
    ps_mul f2, f2, f3
    b done
above_3half_pi:
    ps_sub f1, f1, f0
    lfs f0, lbl_8054F3C4(r2)
    la r7, lbl_8054F380(r2)
    ps_sub f1, f0, f1
    ps_mul f0, f1, f1
    ps_madd f2, f2, f0, f3
    psq_l f3, 0x0(r7), 0, 0
    ps_msub f2, f2, f0, f4
    ps_madd f2, f2, f0, f5
    ps_msub f2, f2, f0, f6
    ps_madd f0, f2, f0, f7
    ps_mul f2, f0, f1
    ps_merge01 f2, f2, f0
    ps_mul f2, f2, f3
done:
    ps_mr f1, f2
    blr
}
#else
MTH_tt_SinCos fn_80037CE0(float x) {
    // PORT NOTE: plain C form of the paired-single routine above (tools/pscheck).
    float y, ssign, csign;
    if (x <= lbl_8054F388[0]) {
        if (x <= lbl_8054F388[1]) {
            y = x;
            ssign = 1.0f;
            csign = 1.0f;
        } else {
            y = lbl_8054F3C4 - (x - lbl_8054F3C4);
            ssign = lbl_8054F378[0];
            csign = lbl_8054F378[1];
        }
    } else {
        if (x <= lbl_8054F3C8) {
            y = x - lbl_8054F3C0;
            ssign = lbl_8054F3BC;
            csign = lbl_8054F3BC;
        } else {
            y = lbl_8054F3C4 - (x - lbl_8054F3C8);
            ssign = lbl_8054F380[0];
            csign = lbl_8054F380[1];
        }
    }
    float t = y * y;
    float ps = lbl_8054F390[0];
    float pc = lbl_8054F390[1];
    ps = ps * t + lbl_8054F398[0];
    pc = pc * t + lbl_8054F398[1];
    ps = ps * t - lbl_8054F3A0[0];
    pc = pc * t - lbl_8054F3A0[1];
    ps = ps * t + lbl_8054F3A8[0];
    pc = pc * t + lbl_8054F3A8[1];
    ps = ps * t - lbl_8054F3B0[0];
    pc = pc * t - lbl_8054F3B0[1];
    ps = ps * t + lbl_8054F3B8;
    pc = pc * t + lbl_8054F3B8;
    MTH_tt_SinCos r;
    r.sin = ps * y * ssign;
    r.cos = pc * csign;
    return r;
}
#endif
