// Render helpers 0x8020186C-0x80204BF8 (part of the renderer TU).
// Table lookups: lbl_8045E668 / lbl_8045E86C / lbl_8045E8F0 (float tables), lbl_8045E9F4 x lbl_8045EA80 (product table).
// fn_8020186C (= trunc(x + 0.5)) is defined at the end of this file, after all its callers in it.
// Not written yet (D0144 packet, hard): fn_80201A38, fn_802020C8, fn_80202C7C, fn_802030C8, fn_80203634,
// fn_802039A8, fn_80203B3C, fn_80203F40, fn_8020428C.
#include "LyN/lyn.h"

extern float lbl_8045E668[];
extern float lbl_8045E86C[];
extern float lbl_8045E8F0[];
extern float lbl_8045E9F4[];
extern float lbl_8045EA80[];
extern "C" long fn_8020186C(double x);

// Table lookup with linear interpolation, scale 40.74366592, index = trunc(scale * v).
// NONMATCHING: 78% register/load order of the interpolation tail (logic verified)
extern "C" float fn_8020188C(float v) {
    double x = 40.74366592 * v;
    long n = fn_8020186C(x - 0.5);
    double d = (double)n;
    float t0 = lbl_8045E668[n];
    float diff = lbl_8045E668[n + 1] - t0;
    return (float)((x - d) * diff + t0);
}

// Same interpolation, x = 64 * v - 32 (single precision fmsubs), table lbl_8045E86C.
// NONMATCHING: 78.5% register/load order of the interpolation tail (logic verified)
extern "C" float fn_80201918(float v) {
    float x = 64.0f * v - 32.0f;
    long n = fn_8020186C(x - 0.5);
    double d = (double)n;
    float t0 = lbl_8045E86C[n];
    float diff = lbl_8045E86C[n + 1] - t0;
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

extern "C" void fn_80201C6C(void* self) {
    if (self != 0) {
        memset(self, 0, 0xC88);
        fn_801E8C68(self);
    }
}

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

// NONMATCHING: 87.8% loop uses indexing, target walks pointers (+1 saved GPR)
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
        for (long i = 0; i < t->n484; i++) {
            fn_801ED248(w, t->a488[i], fn_80201CB0(ctl->n4));
            fn_801ED248(w, t->a888[i], fn_80201CB0(ctl->n4));
        }
    } else {
        fn_801ED248(w, 0, 1);
    }
    fn_801ED248(w, 0, 2);
    if (t->n0 > 1) {
        for (long i = 0; i < ctl->n4; i++) {
            fn_801ED248(w, t->a4[i], 4);
        }
    }
    for (long i = 0; i < t->n0; i++) {
        fn_801ED248(w, 0, 8);
        fn_801ED248(w, t->a404[i], 8);
        fn_801ED248(w, t->a444[i], 8);
    }
}

extern float lbl_8054FCD0;               // 0.00000071771143f
extern float lbl_8054FCD4;               // 764.6162f

struct CDC_Lim_ { char pad0[0x10]; long lim10; long lim14; };
struct CDC_Src_ { long pad0; long n4; char pad8[0x14]; CDC_Lim_* lim; };   // n4 at 0x04, lim at 0x1C
extern "C" void* fn_801E8BAC(long a, long size);
extern "C" long fn_801ED548(void* r, long bits);

// Reader counterpart of fn_80201CDC: fills a CDC_Tab_ (0xC88 bytes) from the bit stream; NULL on a bad value.
// NONMATCHING: 86.4% register allocation of the loop counters (logic verified)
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
        for (long i = 0; i < t->n484; i++) {
            long a = fn_801ED548(r, fn_80201CB0(src->n4));
            t->a488[i] = a;
            long b = fn_801ED548(r, fn_80201CB0(src->n4));
            t->a888[i] = b;
            if (a >= 0 && b >= 0 && a != b) {
                if (a < src->n4 && b < src->n4) {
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
        for (long i = 0; i < src->n4; i++) {
            t->a4[i] = fn_801ED548(r, 4);
            if (t->a4[i] >= t->n0) {
                goto fail;
            }
        }
    }
    for (long i = 0; i < t->n0; i++) {
        fn_801ED548(r, 8);
        t->a404[i] = fn_801ED548(r, 8);
        if (t->a404[i] < lim->lim10) {
            t->a444[i] = fn_801ED548(r, 8);
            if (t->a444[i] < lim->lim14) {
                continue;
            }
        }
        goto fail;
    }
    return t;
fail:
    fn_80201C6C(t);
    return 0;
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

struct FFT2_ { long pad0; long n; void* p8; };   // n at 0x4, p8 at 0x8
extern "C" void fn_802039A8(void* p);
extern "C" void fn_80203B3C(void* p, float* q, long count, long stride);
extern "C" void fn_80203634(float* p);

// Multi-level pass driver: levels 1 .. n-6, then 32-float blocks over the whole range.
// NONMATCHING: 87.2% register allocation of the level counters (logic verified)
extern "C" void fn_80203CE0(FFT2_* s, float* out, long n) {
    float* r20 = out;
    long r24 = s->n - 6;
    void* r25 = s->p8;
    if (r24 > 0) {
        fn_802039A8(r25);
    }
    long r23 = 1;
    for (;;) {
        r24 -= 1;
        if (r24 <= 0) {
            break;
        }
        long r26 = n >> r23;
        long r28 = 4 << r23;
        long r27 = 1 << r23;
        long r29 = 0;
        for (long r22 = 0; r22 < r27; r22++) {
            fn_80203B3C(r25, r20 + r29, r26, r28);
            r29 += r26;
        }
        r23 += 1;
    }
    long r26 = 0;
    while (r26 < n) {
        fn_80203634(r20);
        r20 += 0x20;
        r26 += 0x20;
    }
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
