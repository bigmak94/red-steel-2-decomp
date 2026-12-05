// Render helper block 0x801F012C-0x801F2B5C (packet D0134, part of the renderer TU).
// FRow_ = per-channel clamp state: count (+0), cfg block (+4: float limit at +0x6C, per-channel base floats at +0xC + 4*ch),
// rows (+0xC: float* per channel), scale (+0x30).
#include "LyN/lyn.h"

struct FRow_ {
    long count;                 // +0x00
    char* cfg;                  // +0x04
    char p08[4];
    float** rows;               // +0x0C
    char p10[0x20];
    float scale;                // +0x30
};

// Clamp a row of values against cfg->limit, add the per-channel base and the lower bound, and (mode 1)
// scale scl[i] by a curve of (v - ref[i]).
// NONMATCHING: 93.5% pointer/index loop layout and constant hoisting
extern "C" void fn_801F012C(FRow_* s, float* xs, float* lo, long mode, float* out, float* scl, float* ref) {
    float scale = s->scale;
    float base = *(float*)(s->cfg + (mode << 2) + 0xc);
    long cnt = s->count;
    for (long i = 0; i < cnt; i++) {
        float v = *xs + s->rows[mode][i];
        if (v > *(float*)(s->cfg + 0x6c)) {
            v = *(float*)(s->cfg + 0x6c);
        }
        float f0 = base + *lo;
        *out = (v < f0) ? f0 : v;
        if (mode == 1) {
            float t = v - *ref;
            float w;
            if (t > -17.2f) {
                w = (float)(1.0 - (double)scale * (0.005 * (double)(t - (-17.2f))));
                if (w < 0.0f) {
                    w = 0.0001f;
                }
            } else {
                w = (float)(1.0 - (double)scale * (0.0003 * (double)(t - (-17.2f))));
            }
            *scl *= w;
        }
        xs++;
        lo++;
        out++;
        scl++;
        ref++;
    }
}

extern "C" double fn_801F03C8(double x);

// Pairwise reflect/swap of two floats (a, b) steered by the magnitudes of a and b (c, d break ties).
// NONMATCHING: 88.1% register allocation and savegpr vs stw prologue
extern "C" void fn_801F0230(float* a, float* b, float c, float d) {
    double bb = fn_801F03C8(*b);
    long gt = fn_801F03C8(*a) > bb;
    bb = fn_801F03C8(*b);
    long lt = fn_801F03C8(*a) < bb;
    long sg = gt - lt;
    if (sg == 0) {
        double dd = fn_801F03C8(d);
        sg = (fn_801F03C8(c) > dd) ? 1 : -1;
    }
    if (sg == 1) {
        if (*a > 0.0f) {
            *b = *a - *b;
        } else {
            *b = *b - *a;
        }
    } else {
        float bv = *b;
        if (bv > 0.0f) {
            *b = *a - bv;
        } else {
            *b = bv - *a;
        }
        *a = bv;
    }
    if ((double)*b > 1.999899983406067 * (double)fn_801F03C8(*a)) {
        *b = (float)(2.0 * (double)-fn_801F03C8(*a));
        *a = -*a;
    }
}

// fabs
extern "C" double fn_801F03C8(double x) {
    register double r = x;
    asm { fabs r, r }
    return r;
}

extern float lbl_80456160[];    // 32-entry float table, indexed by 31 - |a - b| (clamped at 0)
extern float lbl_80455D60[];    // float table indexed by the selected argument (max-like select of a / b)
extern float lbl_8054F078;      // float constant added to the first table entry

// Branchless table lookup: scale = f1 * (K + T1[31 - |a-b|]) * T2[sel]; *o1 = scale, *o2 = 0.
// The select is written as the bit trick the target uses (sign of q chooses a or b).
// NONMATCHING: 57.8% scheduling of the bit-trick index chain
extern "C" void fn_801F03D0(long a, long b, float f1, float* o1, float* o2) {
    long x = a ^ b;
    long q = (x >> 1) - (x & a);
    long d = a - b;
    long s = d >> 31;
    long absd = (d ^ s) - s;
    long r11 = 31 - absd;
    long r9 = (long)((unsigned long)r11 >> 31);
    long idx = (r9 - 1) & r11;
    long r10 = (long)((unsigned long)q >> 31);
    long mask = r10 - 1;
    long sel = (b & mask) | (a & ~mask);
    float f3 = lbl_8054F078;
    f3 = f3 + lbl_80456160[idx];
    f3 = f3 * lbl_80455D60[sel];
    f1 = f1 * f3;
    *o1 = f1;
    *o2 = 0.0f;
}

extern "C" double sqrt(double);

// Signed length of (x, y): sqrt of x^2 + y^2 or of the difference of squares, sign chosen by the quadrant wedge.
extern "C" float fn_801F0454(float x, float y) {
    if (x > 0.0) {
        if (y > 0.0) {
            return (float)sqrt(x * x + y * y);
        }
        if (x > -y) {
            return (float)sqrt(x * x - y * y);
        }
        return (float)-sqrt(y * y - x * x);
    }
    if (y < 0.0) {
        return (float)-sqrt(x * x + y * y);
    }
    if (-x > y) {
        return (float)-sqrt(x * x - y * y);
    }
    return (float)sqrt(y * y - x * x);
}

// Same wedge structure as fn_801F0454 but every branch takes the sum of squares (sign from the wedge).
extern "C" float fn_801F0524(float x, float y) {
    if (x > 0.0) {
        if (y > 0.0) {
            return (float)sqrt(x * x + y * y);
        }
        if (x > -y) {
            return (float)sqrt(x * x + y * y);
        }
        return (float)-sqrt(y * y + x * x);
    }
    if (y < 0.0) {
        return (float)-sqrt(x * x + y * y);
    }
    if (-x > y) {
        return (float)-sqrt(x * x + y * y);
    }
    return (float)sqrt(y * y + x * x);
}

extern "C" float fn_801F0454(float x, float y);
extern "C" float fn_801F0524(float x, float y);
extern "C" void* fn_801FB630(void* heap, unsigned long bytes);

struct FIdx_ { long count; long* sel; };        // arg2: count (+0), pointer to a record index (+4)
struct FSet_ { char p0[0x484]; long n; long rowA[256]; long rowB[256]; };   // arg3: n at 0x484, row index tables at 0x488 / 0x888

// Per row k: out[k] = allocated float block of cnt values; out[k][i] = wedge-length of (a4[rowA[k]][i], a4[rowB[k]][i]),
// the first nA entries (nA from the selected record, +0xA0) use fn_801F0454, the rest fn_801F0524.
// NONMATCHING: 63.7% loop layout of the nested row copy
extern "C" void** fn_801F05F4(void* a0, char* a1, FIdx_* a2, FSet_* a3, float** a4) {
    long rows = a3->n;
    void** outArr = (void**)fn_801FB630(a0, rows * 4);
    long cnt = a2->count;
    long nA = *(long*)(a1 + (*a2->sel) * 0x3C + 0xa0);
    void** po = outArr;
    long k = 0;
    for (; k < rows; k++) {
        long ia = a3->rowA[k];
        long ib = a3->rowB[k];
        float* outp = (float*)fn_801FB630(a0, cnt * 4);
        *po = outp;
        float* xp = a4[ia];
        float* yp = a4[ib];
        long i = 0;
        for (; i < nA; i++) {
            outp[i] = fn_801F0454(xp[i], yp[i]);
        }
        for (; i < cnt; i++) {
            outp[i] = fn_801F0524(xp[i], yp[i]);
        }
        po++;
    }
    return outArr;
}

// Compare |**a| with |**b|: -1 / 0 / +1 (ordering used as a sort key).
extern "C" long fn_801F0730(float** a, float** b) {
    float fa = (float)fn_801F03C8(**a);
    float fb = (float)fn_801F03C8(**b);
    return (fa < fb) - (fa > fb);
}

extern "C" void qsort(void* base, unsigned long n, unsigned long size, void* cmp);

struct FRecS_ { char p0[0x1f8]; long flag; char p1fc[4]; long block; };   // sub-record: flag +0x1F8, block size +0x200
// Per row k: an argsort of the floats at arg3[k] in blocks of `block` values. Each block's element addresses are sorted by
// |value| (fn_801F0730) and the sorted element indices are written to rows[k][r + j]. Returns the row table, or 0.
// NONMATCHING: the target unrolls the copy loops and uses a variable-size stack array; logic written plainly.
// NONMATCHING: 23.3% unrolled fill/copy loops and VLA stack array not reproduced
extern "C" void** fn_801F07A4(void* a0, char* a1, char* a2, long* a3) {
    FRecS_* sub = *(FRecS_**)(a1 + 4);
    if (sub->flag == 0) {
        return 0;
    }
    long n = *(long*)a1;
    long rowCount = *(long*)(a2 + 0x484);
    long blk = sub->block;
    void** rows = (void**)fn_801FB630(a0, rowCount * 4);
    long sp8[256];
    for (long k = 0; k < rowCount; k++) {
        long base = a3[k];
        long* outRow = (long*)fn_801FB630(a0, n * 4);
        rows[k] = outRow;
        for (long r = 0; r < n; r += blk) {
            for (long j = 0; j < blk; j++) {
                sp8[j] = base + 4 * (r + j);
            }
            qsort(sp8, blk, 4, (void*)fn_801F0730);
            for (long j = 0; j < blk; j++) {
                outRow[r + j] = (sp8[j] - base) / 4;
            }
        }
    }
    return rows;
}

// Argsort in blocks: for each block [r, r+blk) of the value array at arg1 (clamped to n), sort the element addresses by |value|
// (fn_801F0730) and write the sorted element indices to arg2[r + j - start]. Sub-record: block size +0x200, start +0x1FC.
// NONMATCHING: the target unrolls the fill and copy loops; logic written plainly (block size clamped to 256).
// NONMATCHING: 24.1% unrolled fill/copy loops not reproduced
extern "C" void fn_801F0B90(void* arg0, long arg1, long* arg2) {
    char* sub = *(char**)((char*)arg0 + 4);
    long n = *(long*)arg0;
    long blk = *(long*)(sub + 0x200);
    long start = *(long*)(sub + 0x1fc);
    long sp[256];
    for (long r = start; r < n; r += blk) {
        long cnt = blk;
        if (r + blk > n) {
            cnt = n - r;
        }
        for (long j = 0; j < cnt; j++) {
            sp[j] = arg1 + 4 * (r + j);
        }
        qsort(sp, cnt, 4, (void*)fn_801F0730);
        for (long j = 0; j < cnt; j++) {
            arg2[r + j - start] = (sp[j] - arg1) / 4;
        }
    }
}

extern "C" float fn_801ED634();
extern "C" float fn_802B809C(float v);
extern float lbl_8054F188;      // threshold on the squared sample

// Windowed energy normaliser over n samples in arg1 -> arg2. Samples before `start` (and the tail) go through fn_802B809C.
// Each full window [i, i+W) gets its energy f28 (only when the window ends before n); the window's index table arg3
// selects which outputs are written: large samples use fn_802B809C, the rest fn_801ED634 while f28 >= S->u204, then zero.
// NONMATCHING: the target unrolls the energy sums 8-wide and uses cror-based compares; logic written plainly.
// NONMATCHING: 37.4% 8-wide unrolled energy sums and cror compares not reproduced
extern "C" void fn_801F0EB0(void* arg0, float* arg1, float* arg2, long* arg3) {
    char* S = *(char**)((char*)arg0 + 4);
    long n = *(long*)arg0;
    long start = *(long*)(S + 0x1fc);
    long W = *(long*)(S + 0x200);
    long flag = *(long*)(S + 0x1f4);
    long i = 0;
    if (flag != 0) {
        if (start > n) {
            start = n;
        }
        for (i = 0; i < start; i++) {
            arg2[i] = fn_802B809C(arg1[i]);
        }
        while (i + W <= n) {
            float f28 = 0.0f;
            if (i + W < n) {
                for (long j = i; j < i + W; j++) {
                    f28 += arg1[j] * arg1[j];
                }
            }
            long k = 0;
            for (; k < W; k++) {
                long t = arg3[i + k - start];
                float x = arg1[t];
                if (x * x >= lbl_8054F188) {
                    arg2[t] = fn_802B809C(x);
                    f28 = f28 - x * x;
                    continue;
                }
                if (!(f28 < *(float*)(S + 0x204))) {
                    arg2[t] = fn_801ED634();
                    f28 = (float)((double)f28 - 1.0);
                    continue;
                }
                break;
            }
            for (; k < W; k++) {
                arg2[arg3[i + k - start]] = 0.0f;
            }
            i += W;
        }
    }
    for (; i < n; i++) {
        arg2[i] = fn_802B809C(arg1[i]);
    }
}

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_801E8C68(void* p);

// Zero a 0x714-byte block and run fn_801E8C68 on it (null-safe).
extern "C" void fn_801F1AF8(void* p) {
    if (p != 0) {
        memset(p, 0, 0x714);
        fn_801E8C68(p);
    }
}

struct TBlk_ { char p0[4]; long n1; char p8[0xc]; void** a14; long n2; void** a1c; };   // n1 +4, a14 +0x14, n2 +0x18, a1c +0x1C

// Free the pointer tables of a block (non-null entries of a14, all entries of a1c), then the block itself (size 0x2C).
// NONMATCHING: 88.6% loop register order and save set
extern "C" void fn_801F1B3C(TBlk_* p) {
    if (p != 0) {
        for (long i = 0; i < p->n1; i++) {
            if (p->a14[i] != 0) {
                fn_801E8C68(p->a14[i]);
            }
        }
        fn_801E8C68(p->a14);
        for (long i = 0; i < p->n2; i++) {
            fn_801E8C68(p->a1c[i]);
        }
        fn_801E8C68(p->a1c);
        memset(p, 0, 0x2c);
        fn_801E8C68(p);
    }
}

// Bit length: number of right shifts until the value is zero.
extern "C" long fn_801F1C04(unsigned long v) {
    long n = 0;
    while (v != 0) {
        n++;
        v >>= 1;
    }
    return n;
}

// Population count.
extern "C" long fn_801F1C24(unsigned long v) {
    long n = 0;
    while (v != 0) {
        n += v & 1;
        v >>= 1;
    }
    return n;
}


extern "C" void fn_801ED248(void* w, long v, long bits);

struct BitTab_ { long u0; long u4; long u8; long uC; long u10; char p14[0x100]; long u114[1]; };   // uC = count, u14[] = values

// Write a header (five fields), then one code per value (4-bit literal, or 3+1+5 escape when the bit length is > 3),
// then the trailing words of the table as 8-bit codes.
// NONMATCHING: 74.5% register allocation of the table base
extern "C" void fn_801F1C48(BitTab_* a0, void* w) {
    fn_801ED248(w, a0->u0, 0x18);
    fn_801ED248(w, a0->u4, 0x18);
    fn_801ED248(w, a0->u8 - 1, 0x18);
    fn_801ED248(w, a0->uC - 1, 6);
    fn_801ED248(w, a0->u10, 8);
    long total = 0;
    for (long i = 0; i < a0->uC; i++) {
        long v = *(long*)((char*)a0 + 0x14 + 4 * i);
        if (fn_801F1C04((unsigned long)v) > 3) {
            fn_801ED248(w, v, 3);
            fn_801ED248(w, 1, 1);
            fn_801ED248(w, v >> 3, 5);
        } else {
            fn_801ED248(w, v, 4);
        }
        total += fn_801F1C24((unsigned long)v);
    }
    for (long i = 0; i < total; i++) {
        fn_801ED248(w, *(long*)((char*)a0 + 0x114 + 4 * i), 8);
    }
}

extern "C" void* fn_801E8BAC(long count, unsigned long bytes);
extern "C" long fn_801ED548(void* rd, long bits);
struct Lim_ { char p0[0x18]; long u18; };
struct BitCtx_ { char p0[0x1c]; Lim_* lim; };

// Read back a table written by fn_801F1C48. Returns the table if every stored code is below lim->u18 (and the
// header limit u10 is too), else frees it and returns null.
// NONMATCHING: 74.8% register allocation and check layout
extern "C" void* fn_801F1D7C(BitCtx_* a0, void* rd) {
    long total = 0;
    BitTab_* t = (BitTab_*)fn_801E8BAC(1, 0x714);
    t->u0 = fn_801ED548(rd, 0x18);
    t->u4 = fn_801ED548(rd, 0x18);
    t->u8 = fn_801ED548(rd, 0x18) + 1;
    t->uC = fn_801ED548(rd, 6) + 1;
    t->u10 = fn_801ED548(rd, 8);
    for (long i = 0; i < t->uC; i++) {
        long v = fn_801ED548(rd, 3);
        if (fn_801ED548(rd, 1) != 0) {
            v |= fn_801ED548(rd, 5) * 8;
        }
        *(long*)((char*)t + 0x14 + 4 * i) = v;
        total += fn_801F1C24((unsigned long)v);
    }
    for (long i = 0; i < total; i++) {
        *(long*)((char*)t + 0x114 + 4 * i) = fn_801ED548(rd, 8);
    }
    long limit = a0->lim->u18;
    if (t->u10 < limit) {
        long i = 0;
        for (; i < total; i++) {
            if (*(long*)((char*)t + 0x114 + 4 * i) >= limit) {
                break;
            }
        }
        if (i == total) {
            return t;
        }
    }
    fn_801F1AF8(t);
    return 0;
}

extern "C" long fn_801F22A0(long* p, long* q);
extern "C" long fn_801FD2D4(long* p, long v, long a0);

// Sum of fn_801FD2D4 over a2/step blocks of the value array a1 (block k starts at element k*step).
// NONMATCHING: 98.0% loop scheduling only
extern "C" long fn_801F26AC(long a0, long a1, long a2, long* a3) {
    long step = *a3;
    long cnt = a2 / step;
    long acc = 0;
    long idx = 0;
    for (long k = 0; k < cnt; k++) {
        acc += fn_801FD2D4(a3, fn_801F22A0(a3, (long*)(a1 + idx * 4)), a0);
        idx += step;
    }
    return acc;
}

extern "C" float fn_802B809C(float v);
extern "C" void* memset(void* p, int c, unsigned long n);
struct Sx_ { long u0; long u4; long u8; long uC; char p10[0x504]; float t514[64]; float t614[64]; };
struct PP_ { Sx_* s; char p4[0x24]; long cnt28; };   // cnt28 at +0x28 counts calls

// For each block k (K = (u4-u0)/u8 blocks of width u8) and each series j (a3 series, row pointers a2[j]):
// mx = max |v|, sum = sum |fn_802B809C(v)| * 100/u8 over the block; the stored value is the number of leading table
// entries m (m < uC-1) whose thresholds pass (t514[m] >= mx and not (t614[m] >= 0 && sum < t614[m])).
// Returns the allocated per-series tables (a3 pointers, K ints each).
// NONMATCHING: the target keeps the block counters in registers; logic written with plain loops.
// NONMATCHING: 69.4% unrolled energy/window loops not reproduced
extern "C" long** fn_801F272C(void* a0, PP_* P, float** a2, long a3) {
    Sx_* S = P->s;
    long K = (S->u4 - S->u0) / S->u8;
    long W = S->u8;
    long** outs = (long**)fn_801FB630(a0, a3 * 4);
    float f29 = (float)(100.0 / (double)W);
    for (long j = 0; j < a3; j++) {
        outs[j] = (long*)fn_801FB630(a0, K * 4);
        memset(outs[j], 0, K * 4);
    }
    for (long k = 0; k < K; k++) {
        long base = S->u0 + k * W;
        for (long j = 0; j < a3; j++) {
            float mx = 0.0f;
            float sum = 0.0f;
            for (long i = 0; i < W; i++) {
                float v = a2[j][base + i];
                if (fn_801F03C8((double)v) > (double)mx) {
                    mx = (float)fn_801F03C8((double)v);
                }
                float w = fn_802B809C(v);
                sum = (float)(sum + fn_801F03C8((double)w));
            }
            sum = sum * f29;
            long val = (long)sum;
            long cnt = 0;
            for (long m = 0; m < S->uC - 1; m++) {
                float t514 = S->t514[m];
                float t614 = S->t614[m];
                if (mx <= t514) {
                    if (t614 < 0.0f) {
                        break;
                    }
                    if ((double)val < (double)t614) {
                        break;
                    }
                }
                cnt++;
            }
            outs[j][k] = cnt;
        }
    }
    P->cnt28 += 1;
    return outs;
}

// Sibling of fn_801F272C over a3 interleaved series: per block k, mx = max |series 0| and mx2 = max |series 1..a3-1|
// over the block's positions (off advances one float per position); the stored value is the number of leading
// table entries m (m < uC-1) that do not satisfy (mx <= t514[m] && mx2 <= t614[m]). P->cnt28 counts calls.
// NONMATCHING: the target keeps the running offset in a register and the outer table is sized from the whole range.
// NONMATCHING: 75.5% unrolled window loops and table sizing not reproduced
extern "C" long** fn_801F29A4(void* a0, PP_* P, long* a2, long a3) {
    Sx_* S = P->s;
    long u0 = S->u0;
    long u8 = S->u8;
    long K = (S->u4 - u0) / u8;
    long** outs = (long**)fn_801FB630(a0, 4);
    unsigned long bytes = (unsigned long)(((S->u4 - u0) * a3 / u8) * 4);
    outs[0] = (long*)fn_801FB630(a0, bytes);
    memset(outs[0], 0, bytes);
    long off = (u0 / a3) * 4;
    for (long k = 0; k < K; k++) {
        float mx = 0.0f;
        float mx2 = 0.0f;
        for (long p = 0; p < u8; p += a3) {
            float v = *(float*)((char*)a2[0] + off);
            if (fn_801F03C8((double)v) > (double)mx) {
                mx = (float)fn_801F03C8((double)v);
            }
            for (long s = 1; s < a3; s++) {
                float w = *(float*)((char*)a2[s] + off);
                if (fn_801F03C8((double)w) > (double)mx2) {
                    mx2 = (float)fn_801F03C8((double)w);
                }
            }
            off += 4;
        }
        long cnt = 0;
        for (long m = 0; m < S->uC - 1; m++) {
            if (mx <= S->t514[m] && mx2 <= S->t614[m]) {
                break;
            }
            cnt++;
        }
        ((long*)outs[0])[k] = cnt;
    }
    P->cnt28 += 1;
    return outs;
}

// Not written in this pass (packet D0134): fn_801F12D4 (928 B), fn_801F1674 (1156 B), fn_801F1EF4 (940 B), fn_801F22A0 (1036 B).
