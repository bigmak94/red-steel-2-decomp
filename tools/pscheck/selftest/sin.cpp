// pscheck selftest: copy of fn_8003834C (src/LyN/MTH/MTH_80037498.cpp).
// Shape: whole `asm` function without paired instructions next to paired code: scalar fcmpo + cror + bne /
// bge, several exits (blr), constants loaded from .sdata2 (`lfs f2, symbol(r2)`; the harness takes their
// bytes from the original main.dol), fused fmadds / fmsubs, float returned in f1.
extern const float lbl_8054F078;   // 1
extern const float lbl_8054F0B0;   // -2.39e-8   (sin Horner coefficients, highest degree first)
extern const float lbl_8054F0B4;   // 2.7526e-6
extern const float lbl_8054F0B8;   // 1.98409e-4
extern const float lbl_8054F0BC;   // 8.333332e-3
extern const float lbl_8054F0C0;   // 1/6
extern const float lbl_8054F348;   // 3pi/2
extern const float lbl_8054F34C;   // pi
extern const float lbl_8054F354;   // pi/2

// Hand-written routine: sin(x) for 0 <= x < 2pi. y in [0, pi/2]:
//   x <= pi/2: y = x;  x <= pi: y = pi/2 - (x - pi/2);  x < 3pi/2: y = x - pi (negated result);
//   else: y = pi/2 - (x - 3pi/2) (negated result).
// sin y = y * P(y*y), P(t) = 1 - t/6 + t^2*8.333332e-3 - t^3*1.98409e-4 + t^4*2.7526e-6 - t^5*2.39e-8.
#ifdef __MWERKS__
extern "C" asm float fn_8003834C(float x) {
    nofralloc
    lfs f2, lbl_8054F34C(r2)
    lfs f3, lbl_8054F0B0(r2)
    fcmpo cr0, f1, f2
    lfs f4, lbl_8054F0B4(r2)
    lfs f5, lbl_8054F0B8(r2)
    lfs f6, lbl_8054F0BC(r2)
    lfs f7, lbl_8054F0C0(r2)
    lfs f8, lbl_8054F078(r2)
    cror eq, lt, eq
    bne above_pi
    lfs f2, lbl_8054F354(r2)
    fcmpo cr0, f1, f2
    cror eq, lt, eq
    bne above_half_pi
    fmuls f0, f1, f1
    fmadds f3, f3, f0, f4
    fmsubs f3, f3, f0, f5
    fmadds f3, f3, f0, f6
    fmsubs f3, f3, f0, f7
    fmadds f3, f3, f0, f8
    fmuls f3, f3, f1
    fmr f1, f3
    blr
above_half_pi:
    fsubs f0, f1, f2
    fsubs f1, f2, f0
    fmuls f0, f1, f1
    fmadds f3, f3, f0, f4
    fmsubs f3, f3, f0, f5
    fmadds f3, f3, f0, f6
    fmsubs f3, f3, f0, f7
    fmadds f3, f3, f0, f8
    fmuls f3, f3, f1
    fmr f1, f3
    blr
above_pi:
    lfs f0, lbl_8054F348(r2)
    fcmpo cr0, f1, f0
    bge above_3half_pi
    fsubs f1, f1, f2
    fmuls f0, f1, f1
    fmadds f3, f3, f0, f4
    fmsubs f3, f3, f0, f5
    fmadds f3, f3, f0, f6
    fmsubs f3, f3, f0, f7
    fmadds f3, f3, f0, f8
    fmuls f3, f3, f1
    fneg f1, f3
    blr
above_3half_pi:
    fsubs f1, f1, f0
    lfs f0, lbl_8054F354(r2)
    fsubs f1, f0, f1
    fmuls f0, f1, f1
    fmadds f3, f3, f0, f4
    fmsubs f3, f3, f0, f5
    fmadds f3, f3, f0, f6
    fmsubs f3, f3, f0, f7
    fmadds f3, f3, f0, f8
    fmuls f3, f3, f1
    fneg f1, f3
    blr
}
#else
extern "C" float fn_8003834C(float x) {
    // PORT NOTE: plain C form of the asm routine above (tools/pscheck).
    float y;
    bool negate;
    if (x <= lbl_8054F34C) {
        if (x <= lbl_8054F354) {
            y = x;
        } else {
            y = lbl_8054F354 - (x - lbl_8054F354);
        }
        negate = false;
    } else {
        if (x < lbl_8054F348) {
            y = x - lbl_8054F34C;
        } else {
            y = lbl_8054F354 - (x - lbl_8054F348);
        }
        negate = true;
    }
    float t = y * y;
    float p = lbl_8054F0B0;
    p = p * t + lbl_8054F0B4;
    p = p * t - lbl_8054F0B8;
    p = p * t + lbl_8054F0BC;
    p = p * t - lbl_8054F0C0;
    p = p * t + lbl_8054F078;
    p = p * y;
    return negate ? -p : p;
}
#endif
