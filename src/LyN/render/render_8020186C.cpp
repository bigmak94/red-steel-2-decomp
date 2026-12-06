// Render helpers 0x8020186C-0x80204BF8 (part of the renderer TU).
// Table lookups: lbl_8045E668 / lbl_8045E86C / lbl_8045E8F0 (float tables), lbl_8045E9F4 x lbl_8045EA80 (product table).
// fn_8020186C (= trunc(x + 0.5)) is defined at the end of this file, after all its callers in it.
// Not written yet (D0144 packet, hard): fn_802020C8, fn_80202C7C, fn_80203F40, fn_8020428C.

#include "LyN/lyn.h"

extern float lbl_8045E668[];
extern float lbl_8045E86C[];
extern float lbl_8045E8F0[];
extern float lbl_8045E9F4[];
extern float lbl_8045EA80[];
extern "C" long fn_8020186C(double x);
extern "C" float fn_8020188C(float v);
extern "C" float fn_80201918(float v);
extern "C" float fn_802019A8(long i);
extern "C" float fn_802019C0(float v);
extern float lbl_8054F078;
extern float lbl_8054F34C;
extern float lbl_8054F418;
extern "C" double frexp(double value, int* exp);

// Table-driven scaler: out[i] *= g(r) for each run of equal idx[] values; r is built from data[] and two
// fns of 'fa' and 'fb'. Shape follows the asm: data[] pre-warped, then per run a product over data pairs.
// Defined before its callees (fn_8020188C ... fn_802019C0 below) so they stay out of line, as in the target.
// NONMATCHING: 91.6% register allocation of the scale/product temporaries (logic verified)
extern "C" void fn_80201A38(float* out, long* idx, long count, unsigned long nd, float* data, long m, float fa, float fb) {
    float f30 = lbl_8054F34C / (float)nd;
    float* q = data;
    for (long i = 0; i < m; i++) {
        *q = fn_8020188C(*q);
        q++;
    }
    long h = m >> 1;
    long odd = m & 1;
    float f25 = lbl_8054F078;
    long i = 0;
    long* pi = idx;
    while (i < count) {
        long r22 = *pi;
        float f29 = lbl_8054F418;
        float f28 = f29;
        float t = fn_8020188C(f30 * (float)r22);
        float* p = data;
        long jn = h;
        do {
            f28 = f28 * (p[0] - t);
            f29 = f29 * (p[1] - t);
            p += 2;
            jn -= 1;
        } while (jn != 0);
        float fz29;
        float fz28;
        if (odd != 0) {
            float d = *p;
            float g = f25 - t * t;
            float x = f28 * (d - t);
            fz29 = f29 * (f29 * g);
            fz28 = x * x;
        } else {
            float a = f25 - t;
            float b = f25 + t;
            float ga = f29 * a;
            float hb = f28 * b;
            fz29 = f29 * ga;
            fz28 = f28 * hb;
        }
        int e;
        float mant = (float)frexp((double)(fz29 + fz28), &e);
        float c28 = fn_802019A8(e + m);
        float c = fn_80201918(mant);
        float f1 = fn_802019C0((fa * c) * c28 - fb);
        do {
            out[i] = out[i] * f1;
            i += 1;
            pi += 1;
        } while (*pi == r22);
    }
}


// Table lookup with linear interpolation, scale 40.74366592, index = trunc(scale * v).
// NONMATCHING: 96.4% register allocation of the table/conversion temporaries (logic verified)
extern "C" float fn_8020188C(float v) {
    double x = 40.74366592 * v;
    long n = fn_8020186C(x - 0.5);
    long m = n + 1;
    float t0 = lbl_8045E668[n];
    float diff = lbl_8045E668[m] - t0;
    double d = (double)n;
    return (float)((x - d) * diff + t0);
}

// Same interpolation, x = 64 * v - 32 (single precision fmsubs), table lbl_8045E86C.
// NONMATCHING: 96% register allocation of the table/conversion temporaries (logic verified)
extern "C" float fn_80201918(float v) {
    float x = 64.0f * v - 32.0f;
    long n = fn_8020186C(x - 0.5);
    long m = n + 1;
    float t0 = lbl_8045E86C[n];
    float diff = lbl_8045E86C[m] - t0;
    double d = (double)n;
    return (float)((x - d) * diff + t0);
}

extern "C" float fn_802019A8(long i) {
    long k = i + 0x20;
    return lbl_8045E8F0[k];
}

// Piecewise table: n = trunc(-8 * v); n < 0 -> 1.0, n >= 0x460 -> 0.0, else product of two tables.
extern "C" float fn_802019C0(float v) {
    float x = -8.0f * v - 0.5f;
    long n = fn_8020186C(x);
    if (n < 0) {
        return 1.0f;
    }
    if (n >= 0x460) {
        return 0.0f;
    }
    return lbl_8045E9F4[n >> 5] * lbl_8045EA80[n & 0x1F];
}

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_801E8C68(void* self);

// number of bits needed for (x - 1) (ceil log2 style count)
extern "C" long fn_80201CB0(unsigned long x) {
    long n = 0;
    if (x != 0) {
        x -= 1;
    }
    while (x != 0) {
        n += 1;
        x >>= 1;
    }
    return n;
}

// Bit-stream writer for the packed table at ctl/tab: ctl->n4 = bit count, tab->n0 = count of rows.
struct CDC_Ctl_ { long pad0; long n4; };                  // n4 at 0x04
struct CDC_Tab_ {
    long n0;                  // 0x000
    long a4[0x100];           // 0x004 (n0 entries used after the first test)
    long a404[0x10];          // 0x404
    long a444[0x10];          // 0x444
    long n484;                // 0x484
    long a488[0x100];         // 0x488
    long a888[0x100];         // 0x888
};
extern "C" void fn_801ED248(void* w, long value, long bits);

// NONMATCHING: 99.0% ctl/t saved-register order swapped (logic verified)
extern "C" void fn_80201CDC(CDC_Ctl_* ctl, CDC_Tab_* t, void* w) {
    if (t->n0 > 1) {
        fn_801ED248(w, 1, 1);
        fn_801ED248(w, t->n0 - 1, 4);
    } else {
        fn_801ED248(w, 0, 1);
    }
    if (t->n484 > 0) {
        fn_801ED248(w, 1, 1);
        fn_801ED248(w, t->n484 - 1, 8);
        long* q = (long*)t;
        for (long i = 0; i < t->n484; i++) {
            fn_801ED248(w, q[0x122], fn_80201CB0(ctl->n4));    // a488[i]
            fn_801ED248(w, q[0x222], fn_80201CB0(ctl->n4));    // a888[i]
            q++;
        }
    } else {
        fn_801ED248(w, 0, 1);
    }
    fn_801ED248(w, 0, 2);
    if (t->n0 > 1) {
        long* q = (long*)t;
        for (long i = 0; i < ctl->n4; i++) {
            fn_801ED248(w, q[1], 4);                           // a4[i]
            q++;
        }
    }
    long* q = (long*)t;
    for (long i = 0; i < t->n0; i++) {
        fn_801ED248(w, 0, 8);
        fn_801ED248(w, q[0x101], 8);                           // a404[i]
        fn_801ED248(w, q[0x111], 8);                           // a444[i]
        q++;
    }
}

extern float lbl_8054FCD0;               // 0.00000071771143f
extern float lbl_8054FCD4;               // 764.6162f

struct CDC_Lim_ { char pad0[0x10]; long lim10; long lim14; };
struct CDC_Src_ { long pad0; long n4; char pad8[0x14]; CDC_Lim_* lim; };   // n4 at 0x04, lim at 0x1C
extern "C" void* fn_801E8BAC(long a, long size);
extern "C" long fn_801ED548(void* r, long bits);

extern "C" void fn_80201C6C(void* self);   // defined after its caller fn_80201E80 (it is called out of line)

// Reader counterpart of fn_80201CDC: fills a CDC_Tab_ (0xC88 bytes) from the bit stream; NULL on a bad value.
// NONMATCHING: 99.5% register allocation of the loop counters (logic verified)
extern "C" CDC_Tab_* fn_80201E80(CDC_Src_* src, void* r) {
    CDC_Tab_* t = (CDC_Tab_*)fn_801E8BAC(1, 0xC88);
    CDC_Lim_* lim = src->lim;
    memset(t, 0, 0xC88);
    if (fn_801ED548(r, 1) != 0) {
        t->n0 = fn_801ED548(r, 4) + 1;
    } else {
        t->n0 = 1;
    }
    if (fn_801ED548(r, 1) != 0) {
        t->n484 = fn_801ED548(r, 8) + 1;
        long* q = (long*)t;
        for (long i = 0; i < t->n484; i++) {
            long a = fn_801ED548(r, fn_80201CB0(src->n4));
            q[0x122] = a;                                  // a488[i]
            long b = fn_801ED548(r, fn_80201CB0(src->n4));
            q[0x222] = b;                                  // a888[i]
            if (a >= 0 && b >= 0 && a != b) {
                if (a < src->n4 && b < src->n4) {
                    q++;
                    continue;
                }
            }
            goto fail;
        }
    }
    if (fn_801ED548(r, 2) > 0) {
        goto fail;
    }
    if (t->n0 > 1) {
        long* q = (long*)t;
        for (long i = 0; i < src->n4; i++) {
            q[1] = fn_801ED548(r, 4);                      // a4[i]
            if (q[1] >= t->n0) {
                goto fail;
            }
            q++;
        }
    }
    {
        long* q = (long*)t;
        for (long i = 0; i < t->n0; i++) {
            fn_801ED548(r, 8);
            q[0x101] = fn_801ED548(r, 8);                  // a404[i]
            if (q[0x101] < lim->lim10) {
                q[0x111] = fn_801ED548(r, 8);              // a444[i]
                if (q[0x111] < lim->lim14) {
                    q++;
                    continue;
                }
            }
            goto fail;
        }
    }
    return t;
fail:
    fn_80201C6C(t);
    return 0;
}

extern "C" void fn_80201C6C(void* self) {
    if (self != 0) {
        memset(self, 0, 0xC88);
        fn_801E8C68(self);
    }
}

// |float bits| (sign cleared) as unsigned, scaled: 764.6162 - 7.1771143e-7 * bits
extern "C" float fn_80202088(float* p) {
    float v = *p;
    unsigned long bits = *(unsigned long*)&v & 0x7FFFFFFF;
    float x = (float)bits;
    return lbl_8054FCD0 * x - lbl_8054FCD4;
}

// In-place 8-point butterfly on eight floats (offsets 0x00..0x1C).
// NONMATCHING: 79.8% register allocation of the 8 temporaries (logic verified)
extern "C" void fn_80203420(float* p) {
    float f1 = p[6];
    float f0 = p[2];
    float f8 = p[4];
    float f7 = p[0];
    float f6 = f1 + f0;
    float f10 = f1 - f0;
    float f5 = p[5];
    f0 = f8 + f7;
    float f4 = p[1];
    float f3 = p[7];
    float f9 = f5 - f4;
    f1 = f6 + f0;
    float f2 = p[3];
    f6 = f6 - f0;
    f0 = f10 + f9;
    p[6] = f1;
    f1 = f10 - f9;
    p[4] = f6;
    f6 = f3 - f2;
    f7 = f8 - f7;
    f3 = f3 + f2;
    p[0] = f0;
    f4 = f5 + f4;
    f0 = f6 + f7;
    p[2] = f1;
    f2 = f6 - f7;
    f1 = f3 + f4;
    p[3] = f0;
    f0 = f3 - f4;
    p[1] = f2;
    p[7] = f1;
    p[5] = f0;
}


extern "C" void fn_80203420(float* p);

extern float lbl_8054F418;               // 1/sqrt(2)-style butterfly scale (fmatch data for value)
// 16-point butterfly: sixteen loads, sixteen stores, then fn_80203420 on both 8-point halves.
// NONMATCHING: 54.2% 16 live float temporaries; target re-loads from memory (logic verified)
extern "C" void fn_802034A4(float* p) {
    float K = lbl_8054F418;
    float p0 = p[0], p1 = p[1], p2 = p[2], p3 = p[3];
    float p4 = p[4], p5 = p[5], p6 = p[6], p7 = p[7];
    float p8 = p[8], p9 = p[9], p10 = p[10], p11 = p[11];
    float p12 = p[12], p13 = p[13], p14 = p[14], p15 = p[15];
    float a = p1 - p9;
    float b = p0 - p8;
    float s1 = a + b;
    float d1 = a - b;
    float c = p12 - p4;
    float e = p13 - p5;
    float c5 = c - e;
    float c4 = c + e;
    p[0] = K * s1;
    p[1] = K * d1;
    p[2] = p3 - p11;
    p[3] = p10 - p2;
    p[4] = K * c5;
    p[5] = K * c4;
    p[6] = p14 - p6;
    p[7] = p15 - p7;
    p[8] = p8 + p0;
    p[9] = p9 + p1;
    p[10] = p10 + p2;
    p[11] = p11 + p3;
    p[12] = p12 + p4;
    p[13] = p13 + p5;
    p[14] = p14 + p6;
    p[15] = p15 + p7;
    fn_80203420(p);
    fn_80203420(p + 8);
}

extern "C" void fn_80203B3C(void* tw, float* data, long count, long stride);
extern float lbl_8054F474;
extern float lbl_8054FDB8;

// 32-float stage: a 16-point butterfly pass on the block, then fn_802034A4 on both halves.
// NONMATCHING: 54.0% logic from the m2c transcription of the asm; target keeps 17 FP temporaries live
extern "C" void fn_80203634(float* p) {
    float K0 = lbl_8054F418;
    float K1 = lbl_8054F474;
    float K2 = lbl_8054FDB8;
    float temp_f3 = p[29];
    float temp_f1 = p[13];
    float temp_f2 = p[26];
    float temp_f0 = p[10];
    float temp_f8 = p[27];
    float temp_f1_2 = p[11];
    float temp_f4 = p[24];
    float temp_f0_2 = p[8];
    float temp_f23 = p[25];
    float temp_f25 = p[9];
    float temp_f8_2 = p[28];
    float temp_f4_2 = p[12];
    float temp_f15 = p[30];
    float temp_f16 = p[14];
    float temp_f17 = p[31];
    float temp_f18 = p[15];
    float temp_f31 = p[22];
    float temp_f30 = p[6];
    float temp_f29 = p[7];
    float temp_f28 = p[23];
    float temp_f4_3 = p[2];
    float temp_f1_3 = p[18];
    float temp_f13_2 = p[3];
    float temp_f11_2 = p[19];
    float temp_f3_3 = p[4];
    float temp_f2_2 = p[20];
    float temp_f28_2 = p[5];
    float temp_f29_2 = p[21];
    float temp_f3_4 = p[0];
    float temp_f2_3 = p[16];
    float temp_f4_4 = p[1];
    float temp_f1_4 = p[17];
    float temp_f10;
    float temp_f10_2;
    float temp_f10_3;
    float temp_f11;
    float temp_f11_3;
    float temp_f12;
    float temp_f13;
    float temp_f13_3;
    float temp_f15_2;
    float temp_f16_2;
    float temp_f17_2;
    float temp_f17_3;
    float temp_f1_5;
    float temp_f2_4;
    float temp_f3_2;
    float temp_f3_5;
    float temp_f4_5;
    float temp_f7;
    float temp_f7_2;
    float temp_f8_3;
    float temp_f9;
    float temp_f9_2;

    temp_f10 = temp_f3 - temp_f1;
    temp_f3_2 = temp_f2 - temp_f0;
    temp_f13 = temp_f8 - temp_f1_2;
    temp_f9 = temp_f4 - temp_f0_2;
    temp_f11 = temp_f23 - temp_f25;
    temp_f10_2 = temp_f8_2 - temp_f4_2;
    p[28] = (temp_f8_2 + temp_f4_2);
    p[14] = (temp_f15 - temp_f16);
    p[30] = (temp_f15 + temp_f16);
    p[31] = (temp_f17 + temp_f18);
    p[15] = (temp_f17 - temp_f18);
    p[29] = (temp_f3 + temp_f1);
    p[12] = ((K2 * temp_f10_2) - (K1 * temp_f10));
    p[13] = ((K1 * temp_f10_2) + (K2 * temp_f10));
    p[26] = (temp_f2 + temp_f0);
    p[27] = (temp_f8 + temp_f1_2);
    p[10] = (K0 * (temp_f3_2 - temp_f13));
    p[11] = (K0 * (temp_f3_2 + temp_f13));
    p[24] = (temp_f4 + temp_f0_2);
    p[25] = (temp_f23 + temp_f25);
    p[8] = ((K1 * temp_f9) - (K2 * temp_f11));
    p[9] = ((K1 * temp_f11) + (K2 * temp_f9));
    p[22] = (temp_f31 + temp_f30);
    p[23] = (temp_f28 + temp_f29);
    temp_f7 = temp_f4_3 - temp_f1_3;
    temp_f12 = temp_f1_3 + temp_f4_3;
    temp_f17_2 = temp_f13_2 - temp_f11_2;
    temp_f16_2 = temp_f3_3 - temp_f2_2;
    p[6] = (temp_f29 - temp_f28);
    temp_f11_3 = temp_f11_2 + temp_f13_2;
    p[7] = (temp_f31 - temp_f30);
    temp_f15_2 = temp_f3_4 - temp_f2_3;
    temp_f3_5 = temp_f2_3 + temp_f3_4;
    temp_f10_3 = K0 * (temp_f17_2 + temp_f7);
    p[20] = (temp_f2_2 + temp_f3_3);
    temp_f7_2 = K0 * (temp_f17_2 - temp_f7);
    temp_f2_4 = temp_f1_4 + temp_f4_4;
    p[18] = temp_f12;
    temp_f13_3 = temp_f4_4 - temp_f1_4;
    p[19] = temp_f11_3;
    p[2] = temp_f10_3;
    temp_f1_5 = (K1 * temp_f13_3) + (K2 * temp_f15_2);
    p[21] = (temp_f29_2 + temp_f28_2);
    temp_f17_3 = temp_f28_2 - temp_f29_2;
    p[3] = temp_f7_2;
    temp_f8_3 = K2 * temp_f16_2;
    p[16] = temp_f3_5;
    temp_f9_2 = (K2 * temp_f17_3) + (K1 * temp_f16_2);
    temp_f4_5 = (K1 * temp_f17_3) - temp_f8_3;
    p[17] = temp_f2_4;
    p[4] = temp_f9_2;
    p[5] = temp_f4_5;
    p[0] = temp_f1_5;
    p[1] = ((K2 * temp_f13_3) - (K1 * temp_f15_2));
    fn_802034A4(p);
    fn_802034A4(p + 16);
}

struct FFT2_ { long pad0; long n; void* p8; };   // n at 0x4, p8 at 0x8
// One butterfly on the pair (a5[k], a6[k]) and (a5[k+1], a6[k+1]) with twiddles w[tc], w[ts]. A macro: an
// inline helper with parameters would be emitted out of line.
#define FFT_BFLY(a5, a6, w, k, tc, ts) \
    { \
        float t4 = (a5)[k]; \
        float t3 = (a6)[k]; \
        float e5 = (a5)[(k) + 1]; \
        float e6 = (a6)[(k) + 1]; \
        float d = t4 - t3; \
        (a5)[k] = t4 + t3; \
        float x2 = e5 - e6; \
        (a5)[(k) + 1] = (a5)[(k) + 1] + (a6)[(k) + 1]; \
        (a6)[k] = x2 * (w)[ts] + d * (w)[tc]; \
        (a6)[(k) + 1] = x2 * (w)[tc] - d * (w)[ts]; \
    }

// Top-level pass over the whole range (data = n floats, tw = twiddle table): 8 floats per pair group.
// NONMATCHING: 96.8% register allocation of the butterfly temporaries (logic verified)
extern "C" void fn_802039A8(void* tw, float* data, long n) {
    float* a5 = data + n - 8;
    float* a6 = data + (n >> 1) - 8;
    float* w = (float*)tw;
    do {
        FFT_BFLY(a5, a6, w, 6, 0, 1);
        FFT_BFLY(a5, a6, w, 4, 4, 5);
        FFT_BFLY(a5, a6, w, 2, 8, 9);
        FFT_BFLY(a5, a6, w, 0, 12, 13);
        a5 -= 8;
        w += 16;
        a6 -= 8;
    } while (a6 >= data);
}
extern "C" void fn_80203634(float* p);

// Multi-level pass driver: levels 1 .. n-6, then 32-float blocks over the whole range.
// NONMATCHING: 97.3% register allocation of the level counters (logic verified)
extern "C" void fn_80203CE0(FFT2_* s, float* out, long n) {
    float* r20 = out;
    long r24 = s->n - 6;
    void* r25 = s->p8;
    if (r24 > 0) {
        fn_802039A8(r25, out, n);
    }
    for (long r23 = 1; (r24 -= 1) > 0; r23 += 1) {
        long r26 = n >> r23;
        long r28 = 4 << r23;
        long r27 = 1 << r23;
        long r29 = 0;
        for (long r22 = 0; r22 < r27; r22++) {
            fn_80203B3C(r25, r20 + r29, r26, r28);
            r29 += r26;
        }
    }
    long r26 = 0;
    while (r26 < n) {
        fn_80203634(r20);
        r20 += 0x20;
        r26 += 0x20;
    }
}

// Strided variant of fn_802039A8 (the per-level pass): the twiddle pointer advances by `stride` floats per block.
// NONMATCHING: 90.6% register allocation of the butterfly temporaries (logic verified)
extern "C" void fn_80203B3C(void* tw, float* data, long count, long stride) {
    float* a5 = data + count - 8;
    float* a6 = data + (count >> 1) - 8;
    float* w = (float*)tw;
    do {
        FFT_BFLY(a5, a6, w, 6, 0, 1);
        float* w1 = w + stride;
        FFT_BFLY(a5, a6, w1, 4, 0, 1);
        float* w2 = w1 + stride;
        FFT_BFLY(a5, a6, w2, 2, 0, 1);
        float* w3 = w2 + stride;
        FFT_BFLY(a5, a6, w3, 0, 0, 1);
        a5 -= 8;
        w = w3 + stride;
        a6 -= 8;
    } while (a6 >= data);
}

// FFT setup: N, log2 bits, float twiddle table (cos/sin pairs), bit-reversal table (2 longs per entry), 1/N scale.
struct FFTSet_ { long n; long bits; float* tw; long* rev; float scale; };
extern "C" void* fn_801E8C00(long size);
extern "C" double cos(double x);
extern "C" double sin(double x);
extern "C" double fn_802B8454(double x);
extern "C" double fn_802B809C(double x);
extern double lbl_8054F0A0;
extern double lbl_8054FB78;
extern float lbl_8054F218;
extern float lbl_8054F34C;
// NONMATCHING: 55.4% drafted from the asm (call set and structure match; loops and register use differ)
extern "C" void fn_802030C8(FFTSet_* arg0, long arg1) {
    long r22 = arg1 / 4;
    long* r27 = (long*)fn_801E8C00(r22 * 4);
    float* r28 = (float*)fn_801E8C00((arg1 + r22) * 4);
    double f29 = fn_802B8454(lbl_8054F0A0);
    double t = fn_802B809C(fn_802B8454((double)(float)arg1) / f29);
    long bits = (long)t;
    arg0->n = arg1;
    arg0->bits = bits;
    arg0->tw = r28;
    arg0->rev = r27;
    float a = lbl_8054F34C / (float)arg1;
    float b = lbl_8054F34C / (float)(arg1 * 2);
    float* r23 = r28 + (arg1 >> 1);
    for (long i = 0; i < r22; i++) {
        r28[2 * i] = (float)cos(a * (float)(4 * i));
        r28[2 * i + 1] = (float)-sin(a * (float)(4 * i));
        r23[2 * i] = (float)cos(b * (float)(2 * i + 1));
        r23[2 * i + 1] = (float)sin(b * (float)(2 * i + 1));
    }
    long r23b = arg1 / 8;
    float* r22p = r28 + arg1;
    for (long j = 0; j < r23b; j++) {
        r22p[2 * j] = (float)(lbl_8054FB78 * cos(a * (float)(4 * j + 2)));
        double s2 = -sin(a * (float)(4 * j + 2));
        r22p[2 * j + 1] = (float)(lbl_8054FB78 * s2);
    }
    long r8 = 0;
    long* q = r27;
    long ctr = r23b;
    if (ctr > 0) {
        do {
            long r10 = 0;
            long r4 = 0;
            for (;;) {
                long t0 = (1 << (bits - 2)) >> r4;
                if (t0 == 0) {
                    break;
                }
                if ((r8 & t0) != 0) {
                    r10 |= 1 << r4;
                }
                r4 += 1;
            }
            q[0] = (((1 << (bits - 1)) - 1) & ~r10) - 1;
            q[1] = r10;
            q += 2;
            r8 += 1;
            ctr -= 1;
        } while (ctr != 0);
    }
    arg0->scale = lbl_8054F218 / (float)arg1;
}

struct DA8_ { char pad0[8]; void* p8; void* pC; char pad10[4]; };   // 0x14 bytes
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_801E8C68(void* p);

extern "C" void fn_80203DA8(DA8_* self) {
    if (self != 0) {
        if (self->p8 != 0) {
            fn_801E8C68(self->p8);
        }
        if (self->pC != 0) {
            fn_801E8C68(self->pC);
        }
        memset(self, 0, 0x14);
    }
}

// Real-FFT post-pass: 4 complex-style butterflies per iteration, front (q8) and back (q6) walk toward the middle.
struct FFT_ { long n; char pad4[4]; float* tw; long* ix; };   // n at 0x0, tw at 0x8, ix at 0xC
// NONMATCHING: 81.9% register allocation in the butterfly (logic verified)
extern "C" void fn_80203E08(FFT_* s, float* x) {
    long n = s->n;
    float* mid = x + (n >> 1);
    float* tw = s->tw + n;
    long* ix = s->ix;
    float* q8 = x;
    float* q6 = mid;
    do {
        q6 -= 4;
        float* p3 = mid + ix[0];
        float* p5 = mid + ix[1];
        float f1 = p3[1];
        float f0 = p5[1];
        float f7 = p3[0];
        float f5 = p5[0];
        float f2 = f1 - f0;
        float t0 = tw[0];
        float t1 = tw[1];
        float f9 = f7 + f5;
        float f8 = 0.5f * (f1 + f0);
        float f3 = f9 * t0 + f2 * t1;
        float f4 = f9 * t1 - f2 * t0;
        float f2b = 0.5f * (f7 - f5);
        q8[0] = f8 + f3;
        q6[2] = f8 - f3;
        q8[1] = f2b + f4;
        q6[3] = f4 - f2b;

        p3 = mid + ix[2];
        p5 = mid + ix[3];
        float a1 = p3[1];
        float b1 = p5[1];
        float a0 = p3[0];
        float b0 = p5[0];
        float t2b = tw[2];
        float t3b = tw[3];
        float d = a1 - b1;
        float sm = a1 + b1;
        float sum = a0 + b0;
        float f7b = 0.5f * sm;
        float d3 = d * t3b;
        float d2 = d * t2b;
        float g8 = sum * t2b + d3;
        float g3 = sum * t3b - d2;
        float dd = a0 - b0;
        float g2 = 0.5f * dd;
        q8[2] = f7b + g8;
        q6[0] = f7b - g8;
        q8[3] = g2 + g3;
        q6[1] = g3 - g2;

        q8 += 4;
        tw += 4;
        ix += 4;
    } while (q8 < q6);
}

// trunc(x + 0.5) through fctiwz
extern "C" long fn_8020186C(double x) {
    return (long)(x + 0.5);
}
