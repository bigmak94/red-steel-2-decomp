// A small model of the Gekko / Broadway floating-point unit with paired singles enabled (HID2[PSE] = 1),
// written for tools/pscheck: the CodeWarrior inline assembly of the engine math sources is translated
// (tools/pscheck/translate.py) to calls of the functions below and executed on the host.
//
// The semantics follow the Gekko user manual as implemented by Dolphin's interpreter
// (Interpreter_Paired.cpp, Interpreter_FloatingPoint.cpp, Interpreter_LoadStorePaired.cpp,
// Interpreter_FPUtils.h, Common/FloatUtils.cpp). The points that are easy to get wrong:
//
//   * every FPR is a pair (ps0, ps1), both kept as doubles;
//   * lfs and the single-precision arithmetic (fadds, fsubs, fmuls, fdivs, fmadds, ..., frsp) write the
//     result to BOTH halves; double arithmetic and the moves fmr / fneg / fabs / fnabs, as well as fsel
//     and frsqrte, write ps0 only and leave ps1 alone;
//   * psq_l with W = 1 loads one float and sets ps1 to 1.0; psq_st with W = 1 stores ps0 only;
//   * multiply-add forms are fused: the exact a*c + b is rounded once to single precision (Dolphin's
//     NI_madd_msub, which needs a correctly rounded std::fma on the host: see host_fma_ok);
//   * the multiplicand c of single-precision multiplies is first rounded to 25 significant bits;
//   * the game runs with FPSCR[NI] = 1 (OSInit calls PPCSetFpNonIEEEMode, src/sdk/os/OS.c): a
//     single-precision result that is subnormal before rounding becomes a signed zero, and psq_st stores
//     subnormals as zero;
//   * frsqrte is the hardware table estimate, not 1/sqrt.
//
// OPERANDS. Every function below takes its register operands by instruction FIELD, in the fixed order
// d (or s for a store), a, b, c - the names Dolphin's interpreter uses (inst.FD, inst.FA, inst.FB, inst.FC)
// - so each body can be compared with Dolphin's line for line:
//
//     ps_madd  d,a,b,c = a*c + b              ps_msub  d,a,b,c = a*c - b      (per half)
//     ps_madds0 d,a,b,c = (a0*c0 + b0, a1*c0 + b1)     ps_madds1 d,a,b,c = (a0*c1 + b0, a1*c1 + b1)
//     ps_muls0 d,a,c = (a0*c0, a1*c0)                  ps_muls1 d,a,c = (a0*c1, a1*c1)
//     ps_sum0  d,a,b,c = (a0 + b1, c1)                 ps_sum1  d,a,b,c = (c0, a0 + b1)
//     ps_sel   d,a,b,c = per half: a >= -0.0 ? c : b   (a NaN selects b)
//     ps_mergeXY d,a,b = (aX, bY)
//
// This is NOT the order in which the operands are written in assembly (`ps_madd fD, fA, fC, fB`,
// `ps_sum0 fD, fA, fC, fB`, `ps_sel fD, fA, fC, fB`, `ps_mul fD, fA, fC`). The written order lives in one
// table, translate.FIELDS, which the translator uses to put each written operand into its field and which
// tools/pscheck/enccheck.py verifies against the instruction words of the original program.
//
// On top of the arithmetic the model tracks what the harness needs to stay honest:
//
//   * "undefined" register halves. A register the asm never wrote, and ps1 of a register variable that
//     C code assigned (what the compiler leaves there depends on the instruction it picks), carry a flag
//     that follows the data. When such a half reaches memory, a compare or a result, the first place is
//     recorded and the harness reports NOT CHECKED instead of comparing a guess;
//   * the largest magnitude seen as an operand or a result, which scales the comparison tolerance;
//   * guard zones around the harness buffers: a load or store that touches one is recorded.
//
// Not modelled: FPSCR flags and exceptions, the exact NaN payload rules, record forms (ps_add. etc.),
// GQR scaling (only GQR0 as an unscaled float is accepted, by the translator), fres / ps_res / ps_rsqrte.
#ifndef PSCHECK_GEKKO_H
#define PSCHECK_GEKKO_H

#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

namespace gekko {

typedef uint64_t u64;
typedef uint32_t u32;
typedef uintptr_t uptr;

// ---------------------------------------------------------------------------------------------------
// Harness-visible state
// ---------------------------------------------------------------------------------------------------

struct Zone {
    uptr lo, hi;        // [lo, hi)
};

struct State {
    const char* site;           // "line N: instruction" of the instruction being executed
    const char* undef_site;     // first place an undefined register half was consumed (0 = never)
    const char* undef_what;
    const char* zone_site;      // first load / store that touched a guard zone (0 = never)
    double maxmag;              // largest finite magnitude seen as an operand or a result
    int c_assign_defines_ps1;   // 1: treat ps1 as defined (= ps0) after a C-level float assignment
    Zone zones[64];
    int nzones;
    long steps;                 // translated instructions executed since begin_case()
};

inline State& st() {
    static State s = {"(C code)", 0, 0, 0, 0.0, 0, {}, 0, 0};
    return s;
}

inline void at(const char* site) { st().site = site; ++st().steps; }

inline void begin_case() {
    State& s = st();
    s.site = "(C code)";
    s.undef_site = 0;
    s.undef_what = 0;
    s.zone_site = 0;
    s.maxmag = 0.0;
    s.steps = 0;
}

inline void consumed_undefined(const char* what) {
    State& s = st();
    if (!s.undef_site) {
        s.undef_site = s.site;
        s.undef_what = what;
    }
}

inline void note_mag(double v) {
    double a = std::fabs(v);
    if (a <= 1.0e300 && a > st().maxmag) st().maxmag = a;    // also false for NaN and infinities
}

inline void check_ea(uptr ea, unsigned size) {
    State& s = st();
    for (int i = 0; i < s.nzones; ++i) {
        if (ea < s.zones[i].hi && ea + size > s.zones[i].lo) {
            if (!s.zone_site) s.zone_site = s.site;
            return;
        }
    }
}

// ---------------------------------------------------------------------------------------------------
// Bit helpers and rounding
// ---------------------------------------------------------------------------------------------------

inline u64 bits64(double d) { u64 u; std::memcpy(&u, &d, 8); return u; }
inline double from_bits64(u64 u) { double d; std::memcpy(&d, &u, 8); return d; }
inline u32 bits32(float f) { u32 u; std::memcpy(&u, &f, 4); return u; }
inline float from_bits32(u32 u) { float f; std::memcpy(&f, &u, 4); return f; }

const u64 DOUBLE_SIGN = 0x8000000000000000ULL;
const u64 DOUBLE_EXP = 0x7FF0000000000000ULL;
const u64 DOUBLE_FRAC = 0x000FFFFFFFFFFFFFULL;

// Result of a single-precision operation: round to nearest single; with FPSCR[NI] set a value that is
// a subnormal single before rounding is flushed to a zero of the same sign (Dolphin: ForceSingle).
inline double sgl(double v) {
    const u64 smallest_normal_single = 0x3810000000000000ULL;
    u64 b = bits64(v);
    if ((b & (DOUBLE_EXP | DOUBLE_FRAC)) < smallest_normal_single) return from_bits64(b & DOUBLE_SIGN);
    return (double)(float)v;
}

// The multiplicand of single-precision multiplies is rounded to 25 significant bits (Dolphin: Force25Bit).
inline double force25(double d) {
    u64 integral = bits64(d);
    u64 exponent = integral & DOUBLE_EXP;
    u64 fraction = integral & DOUBLE_FRAC;
    if (exponent == 0 && fraction != 0) {
        int64_t keep_mask = (int64_t)0xFFFFFFFFF8000000LL;
        u64 round = 0x8000000;
        unsigned shift = 0;
        while (!(fraction & (1ULL << 51))) { fraction <<= 1; ++shift; }
        shift += 1;
        keep_mask >>= shift;
        round >>= shift;
        integral = (integral & (u64)keep_mask) + (integral & round);
    } else {
        integral = (integral & 0xFFFFFFFFF8000000ULL) + (integral & 0x8000000);
    }
    return from_bits64(integral);
}

// a*c + b rounded ONCE to single precision: a line-by-line port of Dolphin's NI_madd_msub<single = true>
// followed by ForceSingle. The 64-bit fused result is taken first; only when it sits exactly half way
// between two singles can the later conversion round a second time, and then the sign of the error of the
// 64-bit operation (2Sum, with the product kept exact by fma) says which way the one true rounding goes.
// This needs a correctly rounded std::fma from the host C library; host_fma_ok() tests that and the
// harness refuses to run without it.
inline double fused_single(double a, double c, double b) {
    const double c_round = force25(c);
    double result = std::fma(a, c_round, b);
    note_mag(a * c_round);
    const u64 result_bits = bits64(result);
    const u64 D_MASK = 0x000000001fffffffULL;
    const u64 EVEN_TIE = 0x0000000010000000ULL;
    if ((result_bits & D_MASK) == EVEN_TIE) {
        const double a_prime = b - result;
        const double b_prime = result + a_prime;
        const double delta_a = std::fma(a, c_round, a_prime);
        const double delta_b = b - b_prime;
        const double error = delta_a + delta_b;
        if (error != 0.0) {
            if ((error > 0.0) == (result > 0.0)) result = from_bits64(result_bits + 1);
            else result = from_bits64(result_bits - 1);
        }
    }
    return sgl(result);
}

// True when std::fma of the host is a real fused multiply-add (one rounding). Three products that need
// 107, 61 and 78 significant bits: a library that multiplies in double or in x87 extended precision
// gets at least one of them wrong.
inline bool host_fma_ok() {
    volatile double a1 = 1.0 + 0x1p-52, b1 = -(1.0 + 0x1p-51);
    volatile double a2 = 1.0 + 0x1p-30, b2 = -(1.0 + 0x1p-29);
    volatile double a3 = 1.0 + 0x1p-52, c3 = 1.0 + 0x1p-25, b3 = -1.0;
    return std::fma(a1, a1, b1) == 0x1p-104 && std::fma(a2, a2, b2) == 0x1p-60 &&
           std::fma(a3, c3, b3) == 0x1p-25 + 0x1p-52 + 0x1p-77;
}

// stfs: the double in ps0 written as a single (Dolphin: ConvertToSingle).
inline u32 to_single_bits(u64 x) {
    u32 exp = (u32)((x >> 52) & 0x7ff);
    if (exp > 896 || (x & ~DOUBLE_SIGN) == 0) {
        return (u32)(((x >> 32) & 0xc0000000) | ((x >> 29) & 0x3fffffff));
    } else if (exp >= 874) {
        u32 t = (u32)(0x80000000 | ((x & DOUBLE_FRAC) >> 21));
        t = t >> (905 - exp);
        t |= (u32)((x >> 32) & 0x80000000);
        return t;
    }
    return (u32)(((x >> 32) & 0xc0000000) | ((x >> 29) & 0x3fffffff));
}

// psq_st of a float: as stfs, but anything below the smallest normal single is stored as a signed zero
// (Dolphin: ConvertToSingleFTZ).
inline u32 to_single_bits_ftz(u64 x) {
    u32 exp = (u32)((x >> 52) & 0x7ff);
    if (exp > 896 || (x & ~DOUBLE_SIGN) == 0)
        return (u32)(((x >> 32) & 0xc0000000) | ((x >> 29) & 0x3fffffff));
    return (u32)((x >> 32) & 0x80000000);
}

// lfs / psq_l: a single widened to a double (exact; Dolphin: ConvertToDouble).
inline double load_single(uptr ea) {
    check_ea(ea, 4);
    float f;
    std::memcpy(&f, (const void*)ea, 4);
    return (double)f;
}

inline void store_bits32(uptr ea, u32 v) {
    check_ea(ea, 4);
    std::memcpy((void*)ea, &v, 4);
}

// frsqrte (Dolphin: Common::ApproximateReciprocalSquareRoot, table measured on hardware).
struct BaseAndDec { int base; int dec; };
inline double approximate_reciprocal_square_root(double val) {
    static const BaseAndDec expected[32] = {
        {0x1a7e800, -0x568}, {0x17cb800, -0x4f3}, {0x1552800, -0x48d}, {0x130c000, -0x435},
        {0x10f2000, -0x3e7}, {0x0eff000, -0x3a2}, {0x0d2e000, -0x365}, {0x0b7c000, -0x32e},
        {0x09e5000, -0x2fc}, {0x0867000, -0x2d0}, {0x06ff000, -0x2a8}, {0x05ab800, -0x283},
        {0x046a000, -0x261}, {0x0339800, -0x243}, {0x0218800, -0x226}, {0x0105800, -0x20b},
        {0x3ffa000, -0x7a4}, {0x3c29000, -0x700}, {0x38aa000, -0x670}, {0x3572000, -0x5f2},
        {0x3279000, -0x584}, {0x2fb7000, -0x524}, {0x2d26000, -0x4cc}, {0x2ac0000, -0x47e},
        {0x2881000, -0x43a}, {0x2665000, -0x3fa}, {0x2468000, -0x3c2}, {0x2287000, -0x38e},
        {0x20c1000, -0x35e}, {0x1f12000, -0x332}, {0x1d79000, -0x30a}, {0x1bf4000, -0x2e6},
    };
    int64_t integral = (int64_t)bits64(val);
    int64_t mantissa = integral & ((1LL << 52) - 1);
    const int64_t sign = integral & (int64_t)DOUBLE_SIGN;
    int64_t exponent = integral & (0x7FFLL << 52);
    if (mantissa == 0 && exponent == 0)
        return sign ? -std::numeric_limits<double>::infinity() : std::numeric_limits<double>::infinity();
    if (exponent == (0x7FFLL << 52)) {
        if (mantissa == 0) return sign ? std::numeric_limits<double>::quiet_NaN() : 0.0;
        return from_bits64(bits64(val) | 0x0008000000000000ULL);
    }
    if (sign) return std::numeric_limits<double>::quiet_NaN();
    if (!exponent) {
        do {
            exponent -= 1LL << 52;
            mantissa <<= 1;
        } while (!(mantissa & (1LL << 52)));
        mantissa &= (1LL << 52) - 1;
        exponent += 1LL << 52;
    }
    const int64_t exponent_lsb = exponent & (1LL << 52);
    exponent = ((0x3FFLL << 52) - ((exponent - (0x3FELL << 52)) / 2)) & (0x7FFLL << 52);
    integral = sign | exponent;
    const int i = (int)((exponent_lsb | mantissa) >> 37);
    const BaseAndDec& entry = expected[i / 2048];
    integral |= (int64_t)(entry.base + entry.dec * (i % 2048)) << 26;
    return from_bits64((u64)integral);
}

// ---------------------------------------------------------------------------------------------------
// Registers
// ---------------------------------------------------------------------------------------------------

// A floating-point register: the pair and one "undefined" flag per half.
struct PS {
    double ps0, ps1;
    unsigned char u0, u1;
    PS() : ps0(std::numeric_limits<double>::quiet_NaN()), ps1(std::numeric_limits<double>::quiet_NaN()),
           u0(1), u1(1) {}
    PS(double a, double b) : ps0(a), ps1(b), u0(0), u1(0) {}
};

// A floating-point constant written in the source: the compiler loads it from memory (lfs for a float,
// which fills both halves; lfd for a double, which sets ps0 only).
struct Lit {
    double v;
};
inline Lit lit(double v) { Lit l = {v}; return l; }

struct RegD;

// `register float x;` of the original source.
struct RegF : PS {
    RegF() {}
    RegF(const PS& p) : PS(p) {}
    RegF(Lit l) : PS(l.v, l.v) {}
    // A float computed by C code: ps0 is the value. What ps1 holds depends on the instruction the
    // compiler used (lfs and single arithmetic fill both halves, fmr and incoming parameters do not), so
    // ps1 gets the same value but is flagged undefined unless the harness was told to assume the copy.
    RegF(float v) : PS(v, v) { u1 = st().c_assign_defines_ps1 ? 0 : 1; }
    operator float() const {
        if (u0) consumed_undefined("ps0 read by C code");
        return (float)ps0;
    }
};

// `register double x;` of the original source (used as a container for a pair in several files).
struct RegD : PS {
    RegD() {}
    RegD(const PS& p) : PS(p) {}
    RegD(Lit l) : PS() { ps0 = l.v; u0 = 0; }
    RegD(double v) : PS() { ps0 = v; u0 = 0; }
    operator double() const {
        if (u0) consumed_undefined("ps0 read by C code");
        return ps0;
    }
};

// Condition register: eight 4-bit fields (LT = 8, GT = 4, EQ = 2, SO/UN = 1), 0xFF = never set.
struct CR {
    unsigned char f[8];
    CR() { for (int i = 0; i < 8; ++i) f[i] = 0xFF; }
};

// The physical registers a function's assembly names directly (f0-f31, r0-r31, cr0-cr7).
struct Frame {
    PS f[32];
    uptr r[32];
    CR cr;
    Frame() { for (int i = 0; i < 32; ++i) r[i] = 0; }
};

inline void put(PS& d, double v0, double v1, unsigned char u0, unsigned char u1) {
    d.ps0 = v0;
    d.ps1 = v1;
    d.u0 = u0;
    d.u1 = u1;
    if (!u0) note_mag(v0);
    if (!u1) note_mag(v1);
}

inline void put0(PS& d, double v0, unsigned char u0) {     // ps1 is left alone
    d.ps0 = v0;
    d.u0 = u0;
    if (!u0) note_mag(v0);
}

// ---------------------------------------------------------------------------------------------------
// Addresses
// ---------------------------------------------------------------------------------------------------

template <class B> inline uptr ea(const B& base, intptr_t disp) { return (uptr)base + (uptr)disp; }
template <class T> inline uptr addr(T& object) { return (uptr)&object; }

// ---------------------------------------------------------------------------------------------------
// Paired-single loads and stores (GQR0: unscaled float)
// ---------------------------------------------------------------------------------------------------

inline void psq_l(PS& d, uptr a, int w) {
    if (w) put(d, load_single(a), 1.0, 0, 0);
    else {
        double v0 = load_single(a), v1 = load_single(a + 4);
        put(d, v0, v1, 0, 0);
    }
}

inline void psq_st(const PS& s, uptr a, int w) {
    if (s.u0 || (!w && s.u1)) consumed_undefined(s.u0 ? "ps0 stored by psq_st" : "ps1 stored by psq_st");
    store_bits32(a, to_single_bits_ftz(bits64(s.ps0)));
    if (!w) store_bits32(a + 4, to_single_bits_ftz(bits64(s.ps1)));
}

// ---------------------------------------------------------------------------------------------------
// Paired-single arithmetic
// ---------------------------------------------------------------------------------------------------

inline void ps_add(PS& d, const PS& a, const PS& b) {
    put(d, sgl(a.ps0 + b.ps0), sgl(a.ps1 + b.ps1), a.u0 | b.u0, a.u1 | b.u1);
}
inline void ps_sub(PS& d, const PS& a, const PS& b) {
    put(d, sgl(a.ps0 - b.ps0), sgl(a.ps1 - b.ps1), a.u0 | b.u0, a.u1 | b.u1);
}
inline void ps_div(PS& d, const PS& a, const PS& b) {
    put(d, sgl(a.ps0 / b.ps0), sgl(a.ps1 / b.ps1), a.u0 | b.u0, a.u1 | b.u1);
}
inline void ps_mul(PS& d, const PS& a, const PS& c) {
    put(d, sgl(a.ps0 * force25(c.ps0)), sgl(a.ps1 * force25(c.ps1)), a.u0 | c.u0, a.u1 | c.u1);
}
inline void ps_muls0(PS& d, const PS& a, const PS& c) {
    double c0 = force25(c.ps0);
    put(d, sgl(a.ps0 * c0), sgl(a.ps1 * c0), a.u0 | c.u0, a.u1 | c.u0);
}
inline void ps_muls1(PS& d, const PS& a, const PS& c) {
    double c1 = force25(c.ps1);
    put(d, sgl(a.ps0 * c1), sgl(a.ps1 * c1), a.u0 | c.u1, a.u1 | c.u1);
}
// The multiply-add family: d = a*c +/- b, fused. Arguments in field order d, a, b, c.
inline void ps_madd(PS& d, const PS& a, const PS& b, const PS& c) {
    put(d, fused_single(a.ps0, c.ps0, b.ps0), fused_single(a.ps1, c.ps1, b.ps1),
        a.u0 | b.u0 | c.u0, a.u1 | b.u1 | c.u1);
}
inline void ps_msub(PS& d, const PS& a, const PS& b, const PS& c) {
    put(d, fused_single(a.ps0, c.ps0, -b.ps0), fused_single(a.ps1, c.ps1, -b.ps1),
        a.u0 | b.u0 | c.u0, a.u1 | b.u1 | c.u1);
}
inline double negate_unless_nan(double v) { return v != v ? v : -v; }
inline void ps_nmadd(PS& d, const PS& a, const PS& b, const PS& c) {
    put(d, negate_unless_nan(fused_single(a.ps0, c.ps0, b.ps0)),
        negate_unless_nan(fused_single(a.ps1, c.ps1, b.ps1)), a.u0 | b.u0 | c.u0, a.u1 | b.u1 | c.u1);
}
inline void ps_nmsub(PS& d, const PS& a, const PS& b, const PS& c) {
    put(d, negate_unless_nan(fused_single(a.ps0, c.ps0, -b.ps0)),
        negate_unless_nan(fused_single(a.ps1, c.ps1, -b.ps1)), a.u0 | b.u0 | c.u0, a.u1 | b.u1 | c.u1);
}
// ps_madds0: both halves are multiplied by c0.   ps_madds1: both halves are multiplied by c1.
inline void ps_madds0(PS& d, const PS& a, const PS& b, const PS& c) {
    put(d, fused_single(a.ps0, c.ps0, b.ps0), fused_single(a.ps1, c.ps0, b.ps1),
        a.u0 | b.u0 | c.u0, a.u1 | b.u1 | c.u0);
}
inline void ps_madds1(PS& d, const PS& a, const PS& b, const PS& c) {
    put(d, fused_single(a.ps0, c.ps1, b.ps0), fused_single(a.ps1, c.ps1, b.ps1),
        a.u0 | b.u0 | c.u1, a.u1 | b.u1 | c.u1);
}
// ps_sum0: (a0 + b1, c1).   ps_sum1: (c0, a0 + b1).   The half taken from c is rounded to single too.
inline void ps_sum0(PS& d, const PS& a, const PS& b, const PS& c) {
    put(d, sgl(a.ps0 + b.ps1), sgl(c.ps1), a.u0 | b.u1, c.u1);
}
inline void ps_sum1(PS& d, const PS& a, const PS& b, const PS& c) {
    put(d, sgl(c.ps0), sgl(a.ps0 + b.ps1), c.u0, a.u0 | b.u1);
}
// ps_mergeXY: (aX, bY). Plain moves, no rounding.
inline void ps_merge00(PS& d, const PS& a, const PS& b) { put(d, a.ps0, b.ps0, a.u0, b.u0); }
inline void ps_merge01(PS& d, const PS& a, const PS& b) { put(d, a.ps0, b.ps1, a.u0, b.u1); }
inline void ps_merge10(PS& d, const PS& a, const PS& b) { put(d, a.ps1, b.ps0, a.u1, b.u0); }
inline void ps_merge11(PS& d, const PS& a, const PS& b) { put(d, a.ps1, b.ps1, a.u1, b.u1); }
inline void ps_mr(PS& d, const PS& b) { put(d, b.ps0, b.ps1, b.u0, b.u1); }
inline void ps_neg(PS& d, const PS& b) {
    put(d, from_bits64(bits64(b.ps0) ^ DOUBLE_SIGN), from_bits64(bits64(b.ps1) ^ DOUBLE_SIGN), b.u0, b.u1);
}
inline void ps_abs(PS& d, const PS& b) {
    put(d, from_bits64(bits64(b.ps0) & ~DOUBLE_SIGN), from_bits64(bits64(b.ps1) & ~DOUBLE_SIGN), b.u0, b.u1);
}
inline void ps_nabs(PS& d, const PS& b) {
    put(d, from_bits64(bits64(b.ps0) | DOUBLE_SIGN), from_bits64(bits64(b.ps1) | DOUBLE_SIGN), b.u0, b.u1);
}
// ps_sel: per half, a >= -0.0 ? c : b.
inline void ps_sel(PS& d, const PS& a, const PS& b, const PS& c) {
    bool s0 = a.ps0 >= -0.0, s1 = a.ps1 >= -0.0;
    put(d, s0 ? c.ps0 : b.ps0, s1 ? c.ps1 : b.ps1,
        a.u0 | (s0 ? c.u0 : b.u0), a.u1 | (s1 ? c.u1 : b.u1));
}

// ---------------------------------------------------------------------------------------------------
// Scalar floating point (arguments in field order d, a, b, c as well)
// ---------------------------------------------------------------------------------------------------

inline void lfs(PS& d, uptr a) {
    double v = load_single(a);
    put(d, v, v, 0, 0);
}
inline void stfs(const PS& s, uptr a) {
    if (s.u0) consumed_undefined("ps0 stored by stfs");
    store_bits32(a, to_single_bits(bits64(s.ps0)));
}
// Moves: ps0 only.
inline void fmr(PS& d, const PS& b) { put0(d, b.ps0, b.u0); }
inline void fneg(PS& d, const PS& b) { put0(d, from_bits64(bits64(b.ps0) ^ DOUBLE_SIGN), b.u0); }
inline void fabs_(PS& d, const PS& b) { put0(d, from_bits64(bits64(b.ps0) & ~DOUBLE_SIGN), b.u0); }
inline void fnabs(PS& d, const PS& b) { put0(d, from_bits64(bits64(b.ps0) | DOUBLE_SIGN), b.u0); }
// fsel: a >= -0.0 ? c : b, ps0 only.
inline void fsel(PS& d, const PS& a, const PS& b, const PS& c) {
    bool s = a.ps0 >= -0.0;
    put0(d, s ? c.ps0 : b.ps0, a.u0 | (s ? c.u0 : b.u0));
}
// Single-precision arithmetic: the result goes to both halves.
inline void fill(PS& d, double v, unsigned char u) { put(d, v, v, u, u); }
inline void frsp(PS& d, const PS& b) { fill(d, sgl(b.ps0), b.u0); }
inline void fadds(PS& d, const PS& a, const PS& b) { fill(d, sgl(a.ps0 + b.ps0), a.u0 | b.u0); }
inline void fsubs(PS& d, const PS& a, const PS& b) { fill(d, sgl(a.ps0 - b.ps0), a.u0 | b.u0); }
inline void fdivs(PS& d, const PS& a, const PS& b) { fill(d, sgl(a.ps0 / b.ps0), a.u0 | b.u0); }
inline void fmuls(PS& d, const PS& a, const PS& c) { fill(d, sgl(a.ps0 * force25(c.ps0)), a.u0 | c.u0); }
inline void fmadds(PS& d, const PS& a, const PS& b, const PS& c) {
    fill(d, fused_single(a.ps0, c.ps0, b.ps0), a.u0 | b.u0 | c.u0);
}
inline void fmsubs(PS& d, const PS& a, const PS& b, const PS& c) {
    fill(d, fused_single(a.ps0, c.ps0, -b.ps0), a.u0 | b.u0 | c.u0);
}
inline void fnmadds(PS& d, const PS& a, const PS& b, const PS& c) {
    fill(d, negate_unless_nan(fused_single(a.ps0, c.ps0, b.ps0)), a.u0 | b.u0 | c.u0);
}
inline void fnmsubs(PS& d, const PS& a, const PS& b, const PS& c) {
    fill(d, negate_unless_nan(fused_single(a.ps0, c.ps0, -b.ps0)), a.u0 | b.u0 | c.u0);
}
// Double-precision arithmetic: ps0 only (one rounding, to double).
inline void fadd(PS& d, const PS& a, const PS& b) { put0(d, a.ps0 + b.ps0, a.u0 | b.u0); }
inline void fsub(PS& d, const PS& a, const PS& b) { put0(d, a.ps0 - b.ps0, a.u0 | b.u0); }
inline void fdiv(PS& d, const PS& a, const PS& b) { put0(d, a.ps0 / b.ps0, a.u0 | b.u0); }
inline void fmul(PS& d, const PS& a, const PS& c) { put0(d, a.ps0 * c.ps0, a.u0 | c.u0); }
// Table estimate of 1/sqrt: a double in ps0 only.
inline void frsqrte(PS& d, const PS& b) { put0(d, approximate_reciprocal_square_root(b.ps0), b.u0); }

// ---------------------------------------------------------------------------------------------------
// Compares, condition register, branches
// ---------------------------------------------------------------------------------------------------

enum { CR_LT = 8, CR_GT = 4, CR_EQ = 2, CR_SO = 1 };

inline unsigned char compare_doubles(double a, double b) {
    if (a != a || b != b) return CR_SO;
    if (a < b) return CR_LT;
    if (a > b) return CR_GT;
    return CR_EQ;
}
inline void fp_compare(CR& cr, int field, double a, double b, unsigned char undefined) {
    if (undefined) consumed_undefined("register half used by a compare");
    cr.f[field] = compare_doubles(a, b);
}
// Ordered and unordered compares differ only in the exceptions they raise, which are not modelled.
inline void fcmpu(CR& cr, int field, const PS& a, const PS& b) { fp_compare(cr, field, a.ps0, b.ps0, a.u0 | b.u0); }
inline void fcmpo(CR& cr, int field, const PS& a, const PS& b) { fp_compare(cr, field, a.ps0, b.ps0, a.u0 | b.u0); }
inline void ps_cmpu0(CR& cr, int field, const PS& a, const PS& b) { fp_compare(cr, field, a.ps0, b.ps0, a.u0 | b.u0); }
inline void ps_cmpo0(CR& cr, int field, const PS& a, const PS& b) { fp_compare(cr, field, a.ps0, b.ps0, a.u0 | b.u0); }
inline void ps_cmpu1(CR& cr, int field, const PS& a, const PS& b) { fp_compare(cr, field, a.ps1, b.ps1, a.u1 | b.u1); }
inline void ps_cmpo1(CR& cr, int field, const PS& a, const PS& b) { fp_compare(cr, field, a.ps1, b.ps1, a.u1 | b.u1); }

// One CR bit by its number 0-31 (bit 0 = cr0[LT], 1 = cr0[GT], 2 = cr0[EQ], 3 = cr0[SO], 4 = cr1[LT] ...).
inline bool crbit(const CR& cr, int bit) {
    unsigned char f = cr.f[bit >> 2];
    if (f == 0xFF) {
        consumed_undefined("condition register field tested before the asm set it");
        f = 0;
    }
    return (f >> (3 - (bit & 3))) & 1;
}
inline void set_crbit(CR& cr, int bit, bool v) {
    unsigned char& f = cr.f[bit >> 2];
    if (f == 0xFF) {
        consumed_undefined("condition register field changed before the asm set it");
        f = 0;
    }
    unsigned char m = (unsigned char)(1 << (3 - (bit & 3)));
    f = v ? (f | m) : (f & ~m);
}
inline void cror(CR& cr, int d, int a, int b) { set_crbit(cr, d, crbit(cr, a) | crbit(cr, b)); }

// ---------------------------------------------------------------------------------------------------
// The few integer instructions these sources use. Register variables keep their C type, physical
// registers are uptr; a 32-bit value and a host pointer both fit.
// ---------------------------------------------------------------------------------------------------

template <class D> inline void li(D& d, intptr_t imm) { d = (D)(uptr)imm; }
template <class D, class S> inline void mr(D& d, const S& s) { d = (D)(uptr)s; }
template <class D, class S> inline void addi(D& d, const S& s, intptr_t imm) { d = (D)((uptr)s + (uptr)imm); }
template <class D> inline void la(D& d, uptr a) { d = (D)a; }
template <class D, class S> inline void ori(D& d, const S& s, u32 imm) { d = (D)((uptr)s | imm); }
template <class D, class S> inline void oris(D& d, const S& s, u32 imm) { d = (D)((uptr)s | (imm << 16)); }
template <class D, class S> inline void cntlzw(D& d, const S& s) {
    u32 x = (u32)(uptr)s;
    int n = 0;
    while (n < 32 && !(x & (0x80000000u >> n))) ++n;
    d = (D)(uptr)n;
}
template <class D> inline void lwz(D& d, uptr a) {
    check_ea(a, 4);
    u32 v;
    std::memcpy(&v, (const void*)a, 4);
    d = (D)(uptr)v;
}
template <class S> inline void stw(const S& s, uptr a) { store_bits32(a, (u32)(uptr)s); }
template <class A> inline void cmpwi(CR& cr, int field, const A& a, intptr_t imm) {
    int32_t x = (int32_t)(uptr)a, y = (int32_t)imm;
    cr.f[field] = x < y ? CR_LT : x > y ? CR_GT : CR_EQ;
}
template <class A> inline void cmplwi(CR& cr, int field, const A& a, intptr_t imm) {
    u32 x = (u32)(uptr)a, y = (u32)imm;
    cr.f[field] = x < y ? CR_LT : x > y ? CR_GT : CR_EQ;
}

}  // namespace gekko

#endif
