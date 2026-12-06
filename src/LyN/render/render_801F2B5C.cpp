// Render helper block 0x801F2B5C-0x801F5804 (packet D0143, part of the renderer TU).
// FBlk_ = table block: a (+0x00: lo, hi, step, mul; flag words at a[5+v]), nk (+0x08: bit planes),
// p (+0x10: count at p[0], limit at p[1]), tab (+0x14: per-value row pointers), acc20 (+0x20), acc24 (+0x24).
#include "LyN/lyn.h"

extern "C" void* memset(void*, int, unsigned long);
extern "C" long fn_801FD2D4(long* p, long v, void* ctx);

struct FBlk_ {
    long* a;                    // +0x00
    char p04[4];
    long nk;                    // +0x08
    char p0c[4];
    long* p;                    // +0x10
    long* tab;                  // +0x14
    char p18[4];
    long* t1c;                  // +0x1C
    long acc20;                 // +0x20
    long acc24;                 // +0x24
};

typedef long (*FCb_)(void* ctx, char* data, long step, long flag, long zero);

// Walks the bit planes k of block s over the rows of the index table: per row j, the k==0 pass folds the
// row values through p[0] steps (mul) and reports values under p[1]; the main pass calls cb for every set
// flag and accumulates the results into s->acc20 and sp210[v].
// NONMATCHING: 82.3% logic follows the asm; loop layout and register allocation differ (compiled with optimize_for_size off for the target's unroll)
#pragma push
#pragma optimize_for_size off
extern "C" long fn_801F2B5C(void* ctx, void* a1, FBlk_* s, char** bases, long n, long** rows, FCb_ cb) {
    long* a = s->a;
    long* p = s->p;
    long lo = a[0];
    long step = a[2];
    long mul = a[3];
    long cnt = (a[1] - lo) / step;
    long P0 = p[0];
    long sp10[128];
    long sp210[128];
    memset(sp10, 0, 0x200);
    memset(sp210, 0, 0x200);
    for (long k = 0; k < s->nk; k++) {
        long bit = 1L << k;
        long j = 0;
        long acc = 0;
        while (j < cnt) {
            if (k == 0) {
                for (long i = 0; i < n; i++) {
                    long* row = rows[i];
                    long v = row[j];
                    for (long m = 1; m < P0; m++) {
                        v *= mul;
                        if (j + m < cnt) {
                            v += row[j + m];
                        }
                    }
                    if (v < p[1]) {
                        s->acc24 += fn_801FD2D4(p, v, ctx);
                    }
                }
            }
            long sp414 = 0;
            while (sp414 < P0 && j < cnt) {
                for (long i = 0; i < n; i++) {
                    long v = rows[i][j];
                    if (k == 0) {
                        sp10[v] += step;
                    }
                    if ((a[5 + v] & bit) != 0) {
                        long* tv = (long*)s->tab[v];
                        long fv = tv[k];
                        if (fv != 0) {
                            long r = cb(ctx, bases[i] + ((lo + acc) << 2), step, fv, 0);
                            s->acc20 += r;
                            sp210[v] += r;
                        }
                    }
                }
                j++;
                sp414++;
                acc += step;
            }
        }
    }
    return 0;
}
#pragma pop

typedef long (*FCb2_)(long flag, char* ptr, void* ctx4, long step);
extern "C" long* fn_801FB630(void* ctx, long bytes);
extern "C" long fn_801FD524(long* p, void* ctx4);
extern "C" long fn_801FD564(long flag, char* ptr, void* ctx4, long step);
extern "C" long fn_801FD7B8(long flag, char* ptr, void* ctx4, long step);
#pragma push
#pragma optimize_for_size off
extern "C" long fn_801F2DE8(void* ctx, FBlk_* s, char** bases, long n, FCb2_ cb);
extern "C" long** fn_801F272C(void* a0, void* P, char** a2, long a3);
extern "C" long** fn_801F29A4(void* a0, void* P, long* a2, long a3);
extern "C" long* fn_801F3BF4(long* lens, long n, long sparse);
struct FloorS_ {
    long a;                     // +0x00
    long cnt;                   // +0x04
    long* flags;                // +0x08
    long type;                  // +0x0C
    unsigned long w10;          // +0x10 (float-coded)
    unsigned long w14;          // +0x14 (float-coded)
    char p18[4];
    long acc;                   // +0x1C
    long* tab;                  // +0x20
};

extern "C" float* fn_801F4098(FloorS_* s, long n, long* idx);
extern "C" void fn_801E8C68(void* p);
extern "C" double ldexp(double x, int e);
extern "C" long fn_801F26AC(void* ctx, char* ptr, long step, long flag, long zero);

// Block variant of the walk above: per block of p[0] positions a row pointer table is filled (k == 0) from
// s->t1c, then cb runs for each flagged position; a cb result of -1 or an out-of-range fill returns 0.
// NONMATCHING: 65.5% fixed 64-entry pointer array instead of the target's alloca'd VLA (not expressible in CodeWarrior C++); loop and register layout differ
extern "C" long fn_801F2DE8(void* ctx, FBlk_* s, char** bases, long n, FCb2_ cb) {
    long* a = s->a;
    long* p = s->p;
    long lo = a[0];
    long step = a[2];
    long cnt = (a[1] - lo) / step;
    long P0 = p[0];
    long nblk = (cnt + P0 - 1) / P0;
    long* sp8[64];
    for (long i = 0; i < n; i++) {
        sp8[i] = fn_801FB630(ctx, nblk * 4);
    }
    for (long k = 0; k < s->nk; k++) {
        long bit = 1L << k;
        long j = 0;
        long blk = 0;
        long acc = 0;
        while (j < cnt) {
            if (k == 0) {
                for (long i = 0; i < n; i++) {
                    long r = fn_801FD524(p, (char*)ctx + 4);
                    if (r == -1) {
                        return 0;
                    }
                    sp8[i][blk] = s->t1c[r];
                    if (sp8[i][blk] == 0) {
                        return 0;
                    }
                }
            }
            long c = 0;
            long off = 0;
            while (c < P0 && j < cnt) {
                for (long i = 0; i < n; i++) {
                    long val = ((long*)sp8[i][blk])[off];
                    if ((a[5 + val] & bit) != 0) {
                        long* tv = (long*)s->tab[val];
                        long fv = tv[k];
                        if (fv != 0) {
                            long rr = cb(fv, (char*)bases[i] + ((lo + acc) << 2), (char*)ctx + 4, step);
                            if (rr == -1) {
                                return 0;
                            }
                        }
                    }
                }
                off++;
                c++;
                j++;
                acc += step;
            }
            blk++;
        }
    }
    return 0;
}
#pragma pop

// Compacts the bases whose flag is set, then hands them to fn_801F2DE8 with the fn_801FD564 callback.
// NONMATCHING: 85.0% compaction loop: target keeps the m*4 store offset (slwi) and separate flag/source pointers
extern "C" long fn_801F3030(void* ctx, FBlk_* s, char** bases, long* flags, long n) {
    long m = 0;
    char** src = bases;
    long* fp = flags;
    for (long i = 0; i < n; i++) {
        if (*fp != 0) {
            bases[m] = *src;
            m++;
        }
        fp++;
        src++;
    }
    if (m != 0) {
        return fn_801F2DE8(ctx, s, bases, m, fn_801FD564);
    }
    return 0;
}

// Accumulates float rows: for each flagged j, B[j][k] += A[j][k] for k < half (half = obj->f24 / 2), A is
// compacted to the flagged entries, the flagged rows go through fn_801F2B5C with fn_801F26AC, and when B is set
// B[j][k] -= A'[out][k] is applied again. Returns the fn_801F2B5C result, or 0 when nothing is flagged.
struct OBJ308C_ {
    char p00[0x24];
    long f24;                   // +0x24: element count (halved below)
};

// NONMATCHING: 92.1% 8-wide unrolled float loops reproduced; the B/A row pointers are reloaded per element as in the target
#pragma push
#pragma optimize_for_size off
extern "C" long fn_801F308C(void* ctx, OBJ308C_* obj, FBlk_* s, float** A, float** B, long* flags, long M,
                            long** rows) {
    long half = (obj->f24 + (long)((unsigned long)obj->f24 >> 31)) >> 1;
    long out = 0;
    for (long j = 0; j < M; j++) {
        if (flags[j] != 0) {
            if (B != 0 && half > 0) {
                for (long k = 0; k < half; k++) {
                    B[j][k] = B[j][k] + A[j][k];
                }
            }
            A[out] = A[j];
            out++;
        }
    }
    if (out == 0) {
        return 0;
    }
    long ret = fn_801F2B5C(ctx, obj, s, (char**)A, out, rows, fn_801F26AC);
    if (B == 0) {
        return ret;
    }
    long oi = 0;
    for (long j = 0; j < M; j++) {
        if (flags[j] != 0) {
            if (half > 0) {
                for (long k = 0; k < half; k++) {
                    B[j][k] = B[j][k] - A[oi][k];
                }
            }
            oi++;
        }
    }
    return ret;
}
#pragma pop

// Same compaction as fn_801F3030, then tail-calls fn_801F272C.
// NONMATCHING: 83.5% compaction loop: target keeps the m*4 store offset (slwi) and separate flag/source pointers
extern "C" long** fn_801F34A8(void* ctx, void* s, char** bases, long* flags, long n) {
    long m = 0;
    char** src = bases;
    long* fp = flags;
    for (long i = 0; i < n; i++) {
        if (*fp != 0) {
            bases[m] = *src;
            m++;
        }
        fp++;
        src++;
    }
    if (m != 0) {
        return fn_801F272C(ctx, s, bases, m);
    }
    return 0;
}

// Same compaction as fn_801F3030, with the fn_801FD7B8 callback.
// NONMATCHING: 85.0% compaction loop: target keeps the m*4 store offset (slwi) and separate flag/source pointers
extern "C" long fn_801F34FC(void* ctx, FBlk_* s, char** bases, long* flags, long n) {
    long m = 0;
    char** src = bases;
    long* fp = flags;
    for (long i = 0; i < n; i++) {
        if (*fp != 0) {
            bases[m] = *src;
            m++;
        }
        fp++;
        src++;
    }
    if (m != 0) {
        return fn_801F2DE8(ctx, s, bases, m, fn_801FD7B8);
    }
    return 0;
}

// Counts the set flags; if any, tail-calls fn_801F29A4 with the full count (bases untouched).
extern "C" long** fn_801F3558(void* ctx, void* s, long* a2, long* flags, long n) {
    long cnt = 0;
    long* fp = flags;
    for (long i = 0; i < n; i++) {
        if (*fp != 0) {
            cnt++;
        }
        fp++;
    }
    if (cnt != 0) {
        return fn_801F29A4(ctx, s, a2, n);
    }
    return 0;
}

// Transposed variant of fn_801F308C: buf[j + k*M] = A[j][k] for every j (flags only count), fn_801F2B5C runs on
// the single buffer when any flag is set, then B[j][k] += A[j][k] - buf[j + k*M] for every j (when B is set).
// NONMATCHING: 53.8% 8-wide unrolled loops: fill and accumulate reach the target shape only partly; buf spill/reload differs
#pragma push
#pragma optimize_for_size off
extern "C" long fn_801F3598(void* ctx, OBJ308C_* obj, FBlk_* s, float** A, float** B, long* flags, long M,
                            long** rows) {
    long half = (obj->f24 + (long)((unsigned long)obj->f24 >> 31)) >> 1;
    float* buf = (float*)fn_801FB630(obj, M * half * 4);
    long out = 0;
    for (long j = 0; j < M; j++) {
        if (flags[j] != 0) {
            out++;
        }
        float* a0 = A[j];
        for (long k = 0; k < half; k++) {
            buf[j + k * M] = a0[k];
        }
    }
    if (out == 0) {
        return 0;
    }
    long ret = fn_801F2B5C(ctx, obj, s, (char**)&buf, 1, rows, fn_801F26AC);
    if (B != 0) {
        for (long j = 0; j < M; j++) {
            float* a = A[j];
            float* b = B[j];
            for (long k = 0; k < half; k++) {
                b[k] = b[k] + (a[k] - buf[j + k * M]);
            }
        }
    }
    return ret;
}
#pragma pop

// Block walk over the bit planes like fn_801F2DE8, but one row pointer per block (no per-bases loop): the k == 0
// pass fills the block table from s->t1c, then fn_801FDA84 runs for each flagged position. Returns 0 when all flags
// are zero, when the fill fails, or when the callback returns -1.
extern "C" long fn_801FDA84(long flag, char** bases, long pos, long n, void* ctx4, long step);

// NONMATCHING: 95.9% register allocation of the block pointer differs (logic verified against the asm)
extern "C" long fn_801F39C8(void* ctx, FBlk_* s, char** bases, long* flags, long n) {
    long* a = s->a;
    long step = a[2];
    long cnt = (a[1] - a[0]) / step;
    long P0 = s->p[0];
    long* buf = (long*)fn_801FB630(ctx, ((cnt + P0 - 1) / P0) * 4);
    long* fp = flags;
    long first = 0;
    while (first < n) {
        if (*fp != 0) {
            break;
        }
        fp++;
        first++;
    }
    if (first == n) {
        return 0;
    }
    for (long k = 0; k < s->nk; k++) {
        long bit = 1L << k;
        long j = 0;
        long acc = 0;
        long* bp = buf;
        while (j < cnt) {
            if (k == 0) {
                long r = fn_801FD524(s->p, (char*)ctx + 4);
                if (r == -1) {
                    goto END;
                }
                *bp = s->t1c[r];
                if (*bp == 0) {
                    goto END;
                }
            }
            long c = 0;
            while (c < P0 && j < cnt) {
                long v = ((long*)(*bp))[c];
                if ((a[5 + v] & bit) != 0) {
                    long fv = ((long*)s->tab[v])[k];
                    if (fv != 0) {
                        long rr = fn_801FDA84(fv, bases, a[0] + acc, n, (char*)ctx + 4, step);
                        if (rr == -1) {
                            goto END;
                        }
                    }
                }
                c++;
                j++;
                acc += step;
            }
            bp++;
        }
    }
END:
    return 0;
}

// Bit length of v (number of significant bits, 0 for 0).
extern "C" long fn_801F3B74(unsigned long v) {
    long n = 0;
    while (v != 0) {
        n++;
        v >>= 1;
    }
    return n;
}

// Decodes a packed float word: 21-bit mantissa (low bits), exponent in bits 21..30, sign in bit 31.
extern "C" float fn_801F3B94(unsigned long w) {
    int e = (int)(w & 0x7FE00000UL) >> 21;
    double m = (double)(long)(w & 0x1FFFFFUL);
    if ((w & 0x80000000UL) != 0) {
        m = -m;
    }
    return (float)ldexp(m, e - 0x314);
}

// Vorbis-style codebook word builder (_make_words): canonical codeword markers for lengths lens[0..n-1]
// (sparse != 0 keeps only the used entries), then each emitted word is bit-reversed over its length.
// Returns the word array, or 0 when the length table over-populates the tree.
extern "C" void* fn_801E8C00(unsigned long bytes);

// NONMATCHING: 48.9% unrolled bit loops and register use differ
extern "C" long* fn_801F3BF4(long* lens, long n, long sparse) {
    long size = (sparse != 0) ? sparse : n;
    long* out = (long*)fn_801E8C00(size * 4);
    unsigned long marker[33];
    memset(marker, 0, 0x84);
    long cnt = 0;
    for (long i = 0; i < n; i++) {
        long len = lens[i];
        if (len > 0) {
            unsigned long entry = marker[len];
            if (len < 32 && (entry >> len) != 0) {
                fn_801E8C68(out);
                return 0;
            }
            out[cnt] = (long)entry;
            cnt++;
            for (long j = len; j > 0; j--) {
                if ((marker[j] & 1) != 0) {
                    if (j == 1) {
                        marker[1]++;
                    } else {
                        marker[j] = marker[j - 1] << 1;
                    }
                    break;
                }
                marker[j]++;
            }
            for (long j = len + 1; j < 33; j++) {
                if ((marker[j] >> 1) == entry) {
                    entry = marker[j];
                    marker[j] = marker[j - 1] << 1;
                } else {
                    break;
                }
            }
        } else if (sparse == 0) {
            cnt++;
        }
    }
    long wr = 0;
    long idx = 0;
    for (long i = 0; i < n; i++) {
        long len = lens[i];
        unsigned long code = 0;
        if (len > 0) {
            unsigned long w = (unsigned long)out[idx];
            for (long b = 0; b < len; b++) {
                code = (code << 1) | ((w >> b) & 1);
            }
        }
        if (sparse == 0 || len != 0) {
            out[wr] = (long)code;
            wr++;
            idx++;
        }
    }
    return out;
}

// Integer a-th root of b (s[1]) with exponent a (s[0]): starts from floor(pow(b, 1/a)) and steps r until
// r^a <= b < (r+1)^a. Returns r.
extern "C" double fn_802B845C(double x, double y);
extern "C" double floor(double x);

// NONMATCHING: 86.9% unrolled power loop (compiler 8x unroll with a remainder loop) reproduced; s[] reloads and guards differ
#pragma push
#pragma optimize_for_size off
extern "C" long fn_801F3F10(long* s) {
    long a = s[0];
    long b = s[1];
    float inv = 1.0f / (float)a;
    long r = (long)floor(fn_802B845C((double)b, (double)inv));
    for (;;) {
        long p = 1;
        long q = 1;
        for (long t = 0; t < a; t++) {
            p *= r;
            q *= r + 1;
        }
        if (p <= b && q > b) {
            break;
        }
        if (p <= b) {
            r++;
        } else {
            r--;
        }
    }
    return r;
}
#pragma pop

// Curve synthesis: builds the output table (s->a values per taken entry) from the float-coded parameters
// f29 (s->w10) and f30 (s->w14) and the integer table s->tab. type 1 spreads entries with the integer root
// fn_801F3F10; type 2 reads tab[j + i*a] directly. Each value is f28 + (f30 * |tab| + f29), with f28 carried
// forward when s->acc is set. Returns the output array, or 0 for types other than 1 and 2.
extern "C" double fn_801F03C8(double x);
extern "C" float* fn_801E8BAC(long n, long size);

// NONMATCHING: 87.1% saved-FPR prologue (target saves r20-r31) and loop order differ
extern "C" float* fn_801F4098(FloorS_* s, long n, long* idx) {
    if ((unsigned long)(s->type - 1) > 1) {
        return 0;
    }
    float f29 = fn_801F3B94(s->w10);
    float f30 = fn_801F3B94(s->w14);
    float* out = fn_801E8BAC(n * s->a, 4);
    long taken = 0;
    if (s->type == 1) {
        long root = fn_801F3F10((long*)s);
        for (long i = 0; i < s->cnt; i++) {
            if ((idx == 0) || (s->flags[i] != 0)) {
                float f28 = 0.0f;
                long mul = 1;
                for (long j = 0; j < s->a; j++) {
                    long t = (i / mul) % root;
                    float v = (float)((double)f28 + ((double)f30 * fn_801F03C8((double)(float)s->tab[t]) + (double)f29));
                    if (s->acc != 0) {
                        f28 = v;
                    }
                    if (idx != 0) {
                        out[j + s->a * idx[taken]] = v;
                    } else {
                        out[j + s->a * taken] = v;
                    }
                    mul *= root;
                }
                taken++;
            }
        }
    } else {
        for (long i = 0; i < s->cnt; i++) {
            if ((idx == 0) || (s->flags[i] != 0)) {
                float f28 = 0.0f;
                for (long j = 0; j < s->a; j++) {
                    float v = (float)((double)f28 + ((double)f30 * fn_801F03C8((double)(float)s->tab[j + i * s->a]) + (double)f29));
                    if (s->acc != 0) {
                        f28 = v;
                    }
                    if (idx != 0) {
                        out[j + s->a * idx[taken]] = v;
                    } else {
                        out[j + s->a * taken] = v;
                    }
                }
                taken++;
            }
        }
    }
    return out;
}

// Releases the buffers of a 0x34-byte object when its flag at +0x30 is set (sub-blocks at +0x24 and +0x28),
// then clears the object.
struct Sub24_4374_ { void* a0; void* a4; void* a8; void* aC; };
struct Sub28_4374_ { void* a0; void* a4; };
struct Self4374_ {
    char p00[8];
    void* f08;                  // +0x08
    char p0c[0x14];
    void* f20;                  // +0x20
    Sub24_4374_* f24;           // +0x24
    Sub28_4374_* f28;           // +0x28
    char p2c[4];
    long f30;                   // +0x30
};

extern "C" void fn_801F4374(Self4374_* self) {
    if (self->f30 != 0) {
        if (self->f20 != 0) {
            fn_801E8C68(self->f20);
        }
        if (self->f08 != 0) {
            fn_801E8C68(self->f08);
        }
        if (self->f24 != 0) {
            fn_801E8C68(self->f24->a0);
            fn_801E8C68(self->f24->a4);
            fn_801E8C68(self->f24->a8);
            fn_801E8C68(self->f24->aC);
            memset(self->f24, 0, 0x18);
            fn_801E8C68(self->f24);
        }
        if (self->f28 != 0) {
            fn_801E8C68(self->f28->a0);
            fn_801E8C68(self->f28->a4);
            memset(self->f28, 0, 0x10);
            fn_801E8C68(self->f28);
        }
        memset(self, 0, 0x34);
    }
}

// Releases the sub-objects of self when the flag at +0x30 is set.
struct SelfTail4460_ {
    char p00[0x30];
    long f30;                   // +0x30
};

extern "C" void fn_801F4460(SelfTail4460_* self) {
    if (self->f30 != 0) {
        fn_801F4374((Self4374_*)self);
        fn_801E8C68(self);
    }
}

// Frees the five owned pointers of self (+0x10..+0x20) and clears the 0x2C-byte record.
struct Rec44A0_ {
    char p00[0x10];
    void* p10;                  // +0x10
    void* p14;                  // +0x14
    void* p18;                  // +0x18
    void* p1c;                  // +0x1C
    void* p20;                  // +0x20
};

extern "C" void fn_801F44A0(Rec44A0_* self) {
    if (self->p10 != 0) {
        fn_801E8C68(self->p10);
    }
    if (self->p14 != 0) {
        fn_801E8C68(self->p14);
    }
    if (self->p18 != 0) {
        fn_801E8C68(self->p18);
    }
    if (self->p1c != 0) {
        fn_801E8C68(self->p1c);
    }
    if (self->p20 != 0) {
        fn_801E8C68(self->p20);
    }
    memset(self, 0, 0x2c);
}

// Initialises a 0x2C-byte record from src: copies src[0], src[1] twice, stores src itself at +0x0C,
// and fills the two sub-results at +0x14 (fn_801F3BF4) and +0x10 (fn_801F4098).
// NONMATCHING: 74.5% register order of field stores differs; target saves r30/r31 with stw, not stmw
extern "C" long fn_801F452C(long* self, long* src) {
    memset(self, 0, 0x2c);
    long w1 = src[1];
    self[3] = (long)src;
    self[1] = w1;
    self[2] = w1;
    self[0] = src[0];
    self[5] = (long)fn_801F3BF4((long*)src[2], w1, 0);
    self[4] = (long)fn_801F4098((FloorS_*)src, w1, 0);
    return 0;
}

// 32-bit bit reversal (byte swap, then nibble, pair and bit swaps), written with the target's mask steps.
// NONMATCHING: 73.8% same ops as the target (bit reversal by mask steps); constant loads and register use differ
extern "C" unsigned long fn_801F45AC(unsigned long x) {
    unsigned long r0 = ((x << 16) & 0xFFFF0000UL) | (x >> 16);
    unsigned long r11 = r0 >> 8;
    unsigned long r9 = r0 << 8;
    unsigned long r10 = (r11 & 0xFFUL) | (r11 & 0x00FF0000UL);
    r0 = (r9 & 0x0000FF00UL) | (r9 & 0xFF000000UL);
    r10 |= r0;
    unsigned long r8 = (r10 >> 4) & 0x0F0F0F0FUL;
    unsigned long r3 = ((r10 << 4) & 0xF0F0F0F0UL) | r8;
    unsigned long r6 = (r3 >> 2) & 0x33333333UL;
    r3 = ((r3 << 2) & 0xCCCCCCCCUL) | r6;
    unsigned long r4 = (r3 >> 1) & 0x55555555UL;
    r3 = ((r3 << 1) & 0xAAAAAAAAUL) | r4;
    return r3;
}

// Unsigned three-way compare of **pa and **pb: 1 if a > b, -1 if a < b, 0 if equal.
// NONMATCHING: 95.8% register order of the loads and xor/cntlzw operands differs (same logic)
extern "C" long fn_801F4648(unsigned long** pa, unsigned long** pb) {
    unsigned long b = **pb;
    unsigned long a = **pa;
    register unsigned long x = a ^ b;
    register unsigned long s;
    asm {
        cntlzw s, x
    }
    return (long)(((a << s) >> 31) - ((b << s) >> 31));
}

// Codebook decode setup (libvorbis vorbis_book_init_decode): counts the used entries, builds the sorted
// bit-reversed codeword list (sort by fn_801F4648), maps entries to sorted positions, fills the value table
// (fn_801F4098), the first-level lookup table (firsttablen = ilog(used) - 4, clamped 5..8) and the search hints
// for codewords longer than that. Returns 0 on success, -1 when the length table is invalid.
struct CodeBook_ {
    long dim;                   // +0x00
    long entries;               // +0x04
    long used;                  // +0x08
    long f0c;                   // +0x0C
    float* vals;                // +0x10
    unsigned long* codelist;    // +0x14
    long* index;                // +0x18
    unsigned char* codelen;     // +0x1C
    long* firsttable;           // +0x20
    long ftlen;                 // +0x24
    long maxlen;                // +0x28
};

extern "C" void qsort(void* base, unsigned long n, unsigned long size, long (*cmp)(unsigned long**, unsigned long**));

// NONMATCHING: 40.1% in-place sorted-index map as in the target; unrolled loops and register use differ; malloc pointer array instead of VLA
extern "C" long fn_801F4678(CodeBook_* c, FloorS_* s) {
    memset(c, 0, 0x2C);
    long n = 0;
    for (long i = 0; i < s->cnt; i++) {
        if (s->flags[i] > 0) {
            n++;
        }
    }
    c->entries = s->cnt;
    c->used = n;
    c->dim = s->a;
    unsigned long* codes = (unsigned long*)fn_801F3BF4(s->flags, s->cnt, n);
    if (codes == 0) {
        fn_801F44A0((Rec44A0_*)c);
        return -1;
    }
    unsigned long** ptrs = (unsigned long**)fn_801E8C00(n * 4);
    long* map = (long*)ptrs;
    for (long i = 0; i < n; i++) {
        codes[i] = fn_801F45AC(codes[i]);
        ptrs[i] = &codes[i];
    }
    qsort(ptrs, n, 4, fn_801F4648);
    for (long i = 0; i < n; i++) {
        map[ptrs[i] - codes] = i;
    }
    c->codelist = (unsigned long*)fn_801E8C00(n * 4);
    for (long i = 0; i < n; i++) {
        c->codelist[map[i]] = codes[i];
    }
    fn_801E8C68(codes);
    c->vals = fn_801F4098(s, n, map);
    c->index = (long*)fn_801E8C00(n * 4);
    long k = 0;
    for (long i = 0; i < s->cnt; i++) {
        if (s->flags[i] > 0) {
            c->index[map[k]] = i;
            k++;
        }
    }
    c->codelen = (unsigned char*)fn_801E8C00(n);
    k = 0;
    for (long i = 0; i < s->cnt; i++) {
        if (s->flags[i] > 0) {
            c->codelen[map[k]] = (unsigned char)s->flags[i];
            k++;
        }
    }
    fn_801E8C68(ptrs);
    long ft = fn_801F3B74(c->used) - 4;
    if (ft < 5) {
        ft = 5;
    }
    if (ft > 8) {
        ft = 8;
    }
    c->ftlen = ft;
    long tabn = 1L << ft;
    c->firsttable = (long*)fn_801E8BAC(tabn, 4);
    c->maxlen = 0;
    for (k = 0; k < n; k++) {
        long cl = (signed char)c->codelen[k];
        if (c->maxlen < cl) {
            c->maxlen = cl;
        }
        if (cl <= ft) {
            unsigned long orig = fn_801F45AC(c->codelist[k]);
            for (long j = 0; j < (1L << (ft - cl)); j++) {
                c->firsttable[orig | ((unsigned long)j << cl)] = k + 1;
            }
        }
    }
    long lo = 0;
    long hi = 0;
    unsigned long mask = (unsigned long)(-2L) << (31 - ft);
    for (long i = 0; i < tabn; i++) {
        unsigned long word = (unsigned long)i << (32 - ft);
        if (c->firsttable[fn_801F45AC(word)] == 0) {
            while (lo + 1 < n) {
                if (c->codelist[lo + 1] > word) {
                    break;
                }
                lo++;
            }
            while (hi < n && word >= (mask & c->codelist[hi])) {
                hi++;
            }
            unsigned long loval = (unsigned long)lo;
            unsigned long hival = (unsigned long)(n - hi);
            if (loval > 0x7FFF) {
                loval = 0x7FFF;
            }
            if (hival > 0x7FFF) {
                hival = 0x7FFF;
            }
            c->firsttable[fn_801F45AC(word)] = (long)(0x80000000UL | (loval << 15) | hival);
        }
    }
    return 0;
}

// Ogg Vorbis smallft drfti1: factorises n into ifac[2..] (ntryh 4,2,3,5, then odd steps), stores n and the factor
// count in ifac[0..1], and fills the twiddle table wa with cos/sin pairs of (2*pi/n) * ld * fi.
extern long lbl_80456250[4];
extern "C" double cos(double x);
extern "C" double sin(double x);

// NONMATCHING: 85.8% factor shuffle and twiddle loops (optimize_for_size off reproduces the target unroll; register use differs)
#pragma push
#pragma optimize_for_size off
extern "C" void fn_801F4D24(long n, float* wa, long* ifac) {
    long j = -1;
    long ntry = 0;
    long nl = n;
    long nf = 0;
    for (;;) {
        j++;
        if (j < 4) {
            ntry = lbl_80456250[j];
        } else {
            ntry += 2;
        }
        for (;;) {
            long nq = nl / ntry;
            long nr = nl - ntry * nq;
            if (nr != 0) {
                break;
            }
            nf++;
            ifac[nf + 1] = ntry;
            nl = nq;
            if (ntry == 2 && nf != 1) {
                for (long i = 1; i < nf; i++) {
                    long ib = nf - i + 1;
                    ifac[ib + 1] = ifac[ib];
                }
                ifac[2] = 2;
            }
            if (nl == 1) {
                break;
            }
        }
        if (nl == 1) {
            break;
        }
    }
    ifac[0] = n;
    ifac[1] = nf;
    float arg = 6.2831855f / (float)n;
    long is = 0;
    long l1 = 1;
    for (long k = 0; k < nf - 1; k++) {
        long ip = ifac[k + 2];
        long l2 = l1 * ip;
        long ido = n / l2;
        long ipm = ip - 1;
        long ld = 0;
        for (long jj = 0; jj < ipm; jj++) {
            ld += l1;
            float fi = 0.0f;
            long idx = is;
            float argld = (float)ld * arg;
            for (long ii = 2; ii < ido; ii += 2) {
                fi += 1.0f;
                float a2 = fi * argld;
                wa[idx] = (float)cos((double)a2);
                wa[idx + 1] = (float)sin((double)a2);
                idx += 2;
            }
            is += ido;
        }
        l1 = l2;
    }
}
#pragma pop

// Twiddle setup entry: nothing to do for n == 1, otherwise fills wsave + n through fn_801F4D24.
extern "C" void fn_801F50F0(long n, float* wsave, long* ifac) {
    if (n == 1) {
        return;
    }
    fn_801F4D24(n, wsave + n, ifac);
}

// fn_801F5108 (0x801F5108, 1788 bytes, MDCT butterfly stages) is not written in this pass.
