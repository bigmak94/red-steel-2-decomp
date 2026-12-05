// Script API: MTH float and integer functions, and their script-VM natives.
#include "LyN/lyn.h"

extern "C" float fn_800D65D8(float f);                 // 1/f
extern "C" long fn_80035C10(long a, long b);           // integer random in [a, b] (tail-called by MTH_IntRand_C)
extern "C" long fn_8007E2C0();                         // VM pop (long)
extern "C" float fn_8007F238();                        // VM pop (float)
extern "C" void* fn_8007E2EC();                        // VM pop (pointer-stack entry)
extern "C" void fn_8007E434(long v);                   // VM push (long)
extern "C" void fn_8007F298(float f);                  // VM push (float)
extern "C" void* memset(void* p, int c, unsigned long n);
float f32_Round(float f, float step);
long i32_Sign(long v);

// Float max native: pops b, then a, pushes max(a, b).
extern "C" char* fn_800EDB40(char* pc) {
    register float a, b, d, r;
    b = fn_8007F238();
    a = fn_8007F238();
    asm { fsubs d, a, b; fsel r, d, a, b; frsp r, r }
    fn_8007F298(r);
    return pc + 4;
}

// Clamp helper: x limited to [lo, hi] with the target's branch layout.
extern "C" float fn_800EDB9C(float x, float lo, float hi) {
    if (x < lo) {
        if (lo < hi) return lo;
        if (x < hi) return hi;
        return x;
    }
    if (lo > hi) return lo;
    if (x > hi) return hi;
    return x;
}

// Float clamp native: pops hi, lo, x; pushes clamp(x, lo, hi).
extern "C" char* fn_800EDBE4(char* pc) {
    float x, lo, hi;
    hi = fn_8007F238();
    lo = fn_8007F238();
    x = fn_8007F238();
    fn_8007F298(fn_800EDB9C(x, lo, hi));
    return pc + 4;
}

float MTH_FloatRound_C(float a, float b) {
    return f32_Round(a, b);
}

// Float round native: pops b, then a, pushes f32_Round(a, b).
extern "C" char* fn_800EDC48(char* pc) {
    float a, b;
    b = fn_8007F238();
    a = fn_8007F238();
    fn_8007F298(MTH_FloatRound_C(a, b));
    return pc + 4;
}

float MTH_FloatTrunc_C(float f, float step) {
    long i = f * fn_800D65D8(step);
    return i * step;
}

// Float trunc native: pops step, then f, pushes MTH_FloatTrunc_C(f, step).
extern "C" char* fn_800EDD18(char* pc) {
    float a, b;
    b = fn_8007F238();
    a = fn_8007F238();
    fn_8007F298(MTH_FloatTrunc_C(a, b));
    return pc + 4;
}

float MTH_FloatModulo_C(float a, float b) {
    long i = a / b;
    return a - b * i;
}

// Float modulo native: pops b, then a, pushes MTH_FloatModulo_C(a, b).
extern "C" char* fn_800EDDF4(char* pc) {
    float a, b;
    b = fn_8007F238();
    a = fn_8007F238();
    fn_8007F298(MTH_FloatModulo_C(a, b));
    return pc + 4;
}

// Shift natives: pop shift count, then value, push value >> count (logical) / value << count.
extern "C" char* fn_800EDE74(char* pc) {
    long a, b;
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8007E434((long)((unsigned long)a >> b));
    return pc + 4;
}

extern "C" char* fn_800EDEB4(char* pc) {
    long a, b;
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8007E434(a << b);
    return pc + 4;
}

long MTH_IntRand_C(long a, long b) {
    return fn_80035C10(a, b);
}

// Integer random native: pops b, then a, pushes random integer in [a, b].
extern "C" char* fn_800EDEF8(char* pc) {
    long a, b;
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8007E434(MTH_IntRand_C(a, b));
    return pc + 4;
}

long MTH_IntAbs_C(long a) {
    long s = a >> 31;
    return (s ^ a) - s;
}

extern "C" char* fn_800EDF4C(char* pc) {
    fn_8007E434(MTH_IntAbs_C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_800EDF8C(char* pc) {
    fn_8007E434(i32_Sign(fn_8007E2C0()));
    return pc + 4;
}

long MTH_IntMin_C(long a, long b) {
    long r = b;
    if (a <= b) r = a;
    return r;
}

// Integer min native: pops b, then a, pushes min(a, b).
extern "C" char* fn_800EDFD8(char* pc) {
    long a, b;
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    long m = b;
    if (a <= b) m = a;
    fn_8007E434(m);
    return pc + 4;
}

long MTH_IntMax_C(long a, long b) {
    long r = b;
    if (a >= b) r = a;
    return r;
}

// Integer max native: pops b, then a, pushes max(a, b).
extern "C" char* fn_800EE038(char* pc) {
    long a, b;
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    long m = b;
    if (a >= b) m = a;
    fn_8007E434(m);
    return pc + 4;
}

long MTH_IntModulo_C(long a, long b) {
    long q = a / b;
    return a - q * b;
}

// Integer modulo native: pops b, then a, pushes a % b.
extern "C" char* fn_800EE094(char* pc) {
    long a, b;
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    long q = a / b;
    fn_8007E434(a - q * b);
    return pc + 4;
}

// Clear natives: pop count, then pointer; memset(p, 0, count) (or count * 4 for the 32-bit element variants).
extern "C" char* fn_800EE0DC(char* pc) {
    long count;
    count = fn_8007E2C0();
    void* p = fn_8007E2EC();
    memset(p, 0, count);
    return pc + 4;
}

extern "C" char* fn_800EE120(char* pc) {
    long count;
    count = fn_8007E2C0();
    void* p = fn_8007E2EC();
    memset(p, 0, count * 4);
    return pc + 4;
}

extern "C" char* fn_800EE164(char* pc) {
    long count;
    count = fn_8007E2C0();
    void* p = fn_8007E2EC();
    memset(p, 0, count * 4);
    return pc + 4;
}
