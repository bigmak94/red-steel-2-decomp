// LyN render TU, 0x801FE94C-0x8020186C (packet D0147).
#pragma optimize_for_size off
#pragma dont_inline on
#pragma function_align 4
#include "LyN/lyn.h"

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* fn_801E8BAC(long heap, unsigned long size);
extern "C" void fn_801E8C68(void* p);

extern float lbl_8045E248[];

// 801FF0A0: linear interpolation of two 15-bit values over [a0, a1]
// NONMATCHING: 96% register allocation of the abs/sign temporaries
extern "C" long fn_801FF0A0(long a0, long a1, long a2, long a3, long a4) {
    long t9 = a2 & 0x7FFF;
    long t8 = (a3 & 0x7FFF) - t9;
    long t6 = t8 >> 31;
    long t = ((t6 ^ t8) - t6) * (a4 - a0) / (a1 - a0);
    if (t8 < 0) {
        return t9 - t;
    }
    return t9 + t;
}

// 801FF0DC: float -> clamped 0..0x3FF index
// NONMATCHING: 73% branch layout and li hoisting of the 0x3FF clamp
extern "C" long fn_801FF0DC(float* f) {
    long r = (long)(7.3142858f * *f + 1023.5f);
    if (r <= 0x3FF) {
        r = r & ~(r >> 31);
    } else {
        r = 0x3FF;
    }
    return r;
}

// 801FF11C: multiply a float span by a table, stepping y with Bresenham steps
// NONMATCHING: 62% loop register allocation (extra live values)
extern "C" void fn_801FF11C(long x0, long x1, long y0, long y1, float* out) {
    long dy = y1 - y0;
    long dx = x1 - x0;
    long q = dy / dx;
    long inc = (dy < 0) ? q - 1 : q + 1;
    long rem = q * dx;
    long step = ((dy >> 31) ^ dy) - (dy >> 31) - (((rem >> 31) ^ rem) - (rem >> 31));
    long acc = 0;
    long y = y0;
    float* p = out + x0;
    *p *= lbl_8045E248[y0];
    long x = x0;
    while (++x < x1) {
        p++;
        acc += step;
        if (acc >= dx) {
            acc -= dx;
            y += inc;
        } else {
            y += q;
        }
        *p *= lbl_8045E248[y];
    }
}

// 801FF1D8: write a Bresenham-stepped span of y values into a long array
// NONMATCHING: 46% loop register allocation (extra saved GPRs, loop layout)
extern "C" void fn_801FF1D8(long x0, long x1, long y0, long y1, long* out) {
    long dy = y1 - y0;
    long dx = x1 - x0;
    long q = dy / dx;
    long inc = (dy < 0) ? q - 1 : q + 1;
    long rem = q * dx;
    long step = ((dy >> 31) ^ dy) - (dy >> 31) - (((rem >> 31) ^ rem) - (rem >> 31));
    long acc = 0;
    long y = y0;
    long* p = out + x0;
    *p = y0;
    long x = x0;
    while (++x < x1) {
        p++;
        acc += step;
        if (acc < dx) {
            y += q;
        } else {
            acc -= dx;
            y += inc;
        }
        *p = y;
    }
}

// 801FF25C: accumulate least-squares style sums over a float range [k0, k1] split by a threshold test; fills 8 longs
extern "C" long fn_801FF0DC(float* f);
extern "C" void* memset(void* p, int c, unsigned long n);

// NONMATCHING: 87% register allocation of the sums and float-to-int conversion
extern "C" long fn_801FF25C(float* arg0, float* arg1, long k0, long k1, long* out, long limit, char* spC) {
    long a_k = 0;
    long a_v = 0;
    long a_n = 0;
    long a_kk = 0;
    long a_vv = 0;
    long a_kv = 0;
    long b_k = 0;
    long b_v = 0;
    long b_n = 0;
    long b_kk = 0;
    long b_vv = 0;
    long b_kv = 0;
    fn_801FF0DC(arg0 + k0);
    memset(out, 0, 0x20);
    out[0] = k0;
    out[1] = k1;
    if (k1 >= limit) {
        k1 = limit - 1;
    }
    for (long k = k0; k <= k1; k++) {
        long v = fn_801FF0DC(arg0 + k);
        if (v != 0) {
            float sum = *(float*)(spC + 0x458) + arg1[k];
            if (sum >= arg0[k]) {
                b_k += k;
                b_v += v;
                b_n += 1;
                b_kk += k * k;
                b_vv += v * v;
                b_kv += k * v;
            } else {
                a_k += k;
                a_v += v;
                a_n += 1;
                a_kk += k * k;
                a_vv += v * v;
                a_kv += k * v;
            }
        }
    }
    b_k += a_k;
    b_v += a_v;
    b_kk += a_kk;
    b_vv += a_vv;
    b_kv += a_kv;
    b_n += a_n;
    long t = (long)(((float)b_n * *(float*)(spC + 0x454)) / (float)(a_n + 1));
    out[2] = b_k + a_k * t;
    out[3] = b_v + a_v * t;
    out[4] = b_kk + a_kk * t;
    out[5] = b_vv + a_vv * t;
    out[6] = b_kv + a_kv * t;
    out[7] = b_n + a_n * t;
    return a_n;
}

// 801FFB08: average of two signed words (negative = unset)
extern "C" long fn_801FFB08(long* a, long* b, long i) {
    long x = a[i];
    if (x < 0) {
        return b[i];
    }
    long y = b[i];
    if (y < 0) {
        return x;
    }
    return (x + y) >> 1;
}

// 802002A0: blend two 15-bit+flag arrays by factor k (16.16), allocating the result (0 if an input is null)
extern "C" void* fn_801FB630(void* heap, unsigned long size);

// NONMATCHING: 89% output pointer kept in a different register
extern "C" long* fn_802002A0(void* heap, char* obj, long* a, long* b, long k) {
    long n = *(long*)(obj + 0x504);
    long* out = 0;
    if (a != 0 && b != 0) {
        out = (long*)fn_801FB630(heap, n * 4);
        long* o = out;
        for (long i = 0; i < n; i++) {
            *o = (((0x10000 - k) * (a[i] & 0x7FFF)) + ((k * (b[i] & 0x7FFF)) + 0x8000)) >> 16;
            if ((a[i] & 0x8000) != 0 && (b[i] & 0x8000) != 0) {
                *o |= 0x8000;
            }
            o++;
        }
    }
    return out;
}

// 802008B8: decode a floor/residue-style vector of 15-bit values (bit-packed) into a new long array
extern "C" long fn_801ED548(void* b, long n);
extern "C" void* fn_801FB630(void* heap, unsigned long size);
extern "C" long fn_801FE4FC(long x);
extern "C" long fn_801FD524(void* p, void* b);
extern "C" long fn_801FF0A0(long a0, long a1, long a2, long a3, long a4);

// NONMATCHING: 75% loop layout and register allocation
extern "C" long* fn_802008B8(void* arg0, void* arg1) {
    char* self = (char*)arg0;
    long* s = (long*)arg1;
    long* R = *(long**)((char*)arg1 + 0x510);
    char* rec = *(char**)(*(char**)(*(char**)(self + 0x40) + 4) + 0x1C);
    char* cb = *(char**)(rec + 0xB20);
    long* out;
    long a;
    long i;
    long j;
    if (fn_801ED548(self + 4, 1) != 1) {
        return 0;
    }
    out = (long*)fn_801FB630(arg0, s[0x504 / 4] * 4);
    out[0] = fn_801ED548(self + 4, fn_801FE4FC(s[0x50C / 4] - 1));
    out[1] = fn_801ED548(self + 4, fn_801FE4FC(s[0x50C / 4] - 1));
    long r25 = 2;
    for (a = 0; a < R[0]; a++) {
        long ent = R[1 + a];
        long bits = R[ent + 0x30];
        long count = R[ent + 0x20];
        long val = 0;
        if (bits != 0) {
            val = fn_801FD524(cb + R[ent + 0x40] * 0x2C, self + 4);
            if (val == -1) {
                return 0;
            }
        }
        long* dst = out + r25;
        long* sub = R + 8 * ent;
        long mask = (1 << bits) - 1;
        for (j = 0; j < count; j++) {
            long idx = val & mask;
            val = val >> bits;
            long e = sub[0x50 + idx];
            if (e >= 0) {
                long v = fn_801FD524(cb + e * 0x2C, self + 4);
                *dst = v;
                if (v == -1) {
                    return 0;
                }
            } else {
                *dst = 0;
            }
            dst++;
        }
        r25 += count;
    }
    for (i = 2; i < s[0x504 / 4]; i++) {
        long v304 = s[i + 0xC1];
        long v400 = s[i + 0x100];
        long t = fn_801FF0A0(R[v400 + 0xD1], R[v304 + 0xD1], out[v400], out[v304], R[i + 0xD1]);
        long v4 = t;
        long rem = s[0x50C / 4] - t;
        if (rem < t) {
            v4 = rem;
        }
        long cur = out[i];
        if (cur != 0) {
            if (cur >= v4 * 2) {
                if (rem > t) {
                    cur = cur - t;
                } else {
                    cur = -1 - (cur - rem);
                }
            } else {
                long h = cur >> 1;
                if ((cur & 1) != 0) {
                    h = -((cur + 1) >> 1);
                }
                cur = h;
            }
            out[i] = cur + t;
            out[v400] &= 0x7FFF;
            out[v304] &= 0x7FFF;
        } else {
            out[i] = t | 0x8000;
        }
    }
    return out;
}

// 80200B4C: residue-style inverse: sweep channel values through fn_801FF11C, then scale out[r29..half) by lbl_8045E248[y0]
extern "C" void fn_801FF11C(long x0, long x1, long y0, long y1, float* out);
extern "C" void* memset(void* p, int c, unsigned long n);

// NONMATCHING: 61% vector unroll and branch chain layout (size 620 vs 676)
extern "C" long fn_80200B4C(char* self, char* s, long* arg2, float* out) {
    long* rec = *(long**)(*(char**)(*(char**)(self + 0x40) + 4) + 0x1C);
    long v = rec[*(long*)(self + 0x1C)];
    long half = (v + (long)(((unsigned long)v) >> 31)) >> 1;
    if (arg2 == 0) {
        memset(out, 0, half * 4);
        return 0;
    }
    long* R = *(long**)(s + 0x510);
    long x0 = 0;
    long y0 = *arg2 * R[0xD0];
    for (long i = 1; i < *(long*)(s + 0x504); i++) {
        long ch = *(long*)(s + 0x104 + 4 * i);
        long val = arg2[ch];
        if ((val & 0x7FFF) == val) {
            long x1 = R[ch + 0xD1];
            long y1 = val * R[0xD0];
            fn_801FF11C(x0, x1, y0, y1, out);
            x0 = x1;
            y0 = y1;
        }
    }
    long r29 = x0;
    if (r29 >= half) {
        return 1;
    }
    long r10 = half - r29;
    long r6 = half - 8;
    long r4 = 0;
    if (r10 > 8) {
        long c9 = (half <= 0x7FFFFFFE) ? 1 : 0;
        long c8 = (c9 && r29 <= 0x7FFFFFFE) ? 1 : 0;
        long c7 = (c8 && r29 != (long)0x80000000) ? 1 : 0;
        if (c7) {
            long ok = 1;
            if (((half & 0x80000000L) == ((-r29) & 0x80000000L)) && ((half & 0x80000000L) != (r10 & 0x80000000L))) {
                ok = 0;
            }
            r4 = ok;
        }
    }
    if (r4 != 0) {
        float* p = out + r29;
        float f = lbl_8045E248[y0];
        unsigned long ctr = (unsigned long)(r6 + 7 - r29) >> 3;
        if (r29 < r6) {
            do {
                r29 += 8;
                p[0] = p[0] * f;
                p[1] = p[1] * f;
                p[2] = p[2] * f;
                p[3] = p[3] * f;
                p[4] = p[4] * f;
                p[5] = p[5] * f;
                p[6] = p[6] * f;
                p[7] = p[7] * f;
                p += 8;
            } while (--ctr != 0);
        }
    }
    float* q = out + r29;
    if (r29 < half) {
        float f = lbl_8045E248[y0];
        unsigned long cnt = (unsigned long)(half - r29);
        do {
            *q = *q * f;
            q++;
        } while (--cnt != 0);
    }
    return 1;
}

// 80200DF0: read n bytes through fn_801ED548(s, 8) into dst
extern "C" long fn_801ED548(void* s, long bits);

extern "C" void fn_80200DF0(void* s, signed char* dst, long n) {
    while (n-- != 0) {
        *dst = (signed char)fn_801ED548(s, 8);
        dst++;
    }
}

// 80200E58: memset(p, 0, 0x10)
extern "C" void fn_80200E58(void* p) {
    memset(p, 0, 0x10);
}

// 80200E64: free a record's pointer table (count at +8) and its three other blocks, then clear 0x10 bytes
extern "C" void fn_801E8C68(void* p);

extern "C" void fn_80200E64(long* w) {
    if (w != 0) {
        for (long i = 0; i < w[2]; i++) {
            if (((long*)w[0])[i] != 0) {
                fn_801E8C68((void*)((long*)w[0])[i]);
            }
        }
        if (w[0] != 0) {
            fn_801E8C68((void*)w[0]);
        }
        if (w[1] != 0) {
            fn_801E8C68((void*)w[1]);
        }
        if (w[3] != 0) {
            fn_801E8C68((void*)w[3]);
        }
    }
    memset(w, 0, 0x10);
}

// 80200F18: table lookup at this+0x1C
extern "C" long fn_80200F18(char* self, long i) {
    long* t = *(long**)(self + 0x1C);
    if (t != 0) {
        return t[i];
    }
    return -1;
}

// 80200F38: init a 0x20-byte block and allocate 0xE48 bytes into +0x1C
extern "C" void fn_80200F38(char* self) {
    memset(self, 0, 0x20);
    *(void**)(self + 0x1C) = fn_801E8BAC(1, 0xE48);
}

extern float lbl_8045E248[];

// 80200F7C: free the sub-objects of a 0x20-byte record and the record's table
extern "C" void fn_801F4460(void* p);
extern "C" void fn_801F44A0(void* p);
extern "C" void fn_801ED69C(void* p);
extern void* lbl_8054D1C8[];
extern void* lbl_8054D1C0[];
extern void* lbl_804561E0[];

// NONMATCHING: 99.7% one register difference in the table loops
extern "C" void fn_80200F7C(char* self) {
    long* w = *(long**)(self + 0x1C);
    if (w != 0) {
        for (long i = 0; i < w[2]; i++) {
            if (w[8 + i] != 0) {
                fn_801E8C68((void*)w[8 + i]);
            }
        }
        for (long i = 0; i < w[3]; i++) {
            void* d = lbl_8054D1C8[w[0x48 + i]];
            ((void (*)(long, void*))(*(void**)((char*)d + 8)))(w[0x88 + i], d);
        }
        for (long i = 0; i < w[4]; i++) {
            void* d = lbl_8054D1C0[w[0xC8 + i]];
            ((void (*)(long, void*))(*(void**)((char*)d + 0xC)))(w[0x108 + i], d);
        }
        for (long i = 0; i < w[5]; i++) {
            void* d = lbl_804561E0[w[0x148 + i]];
            ((void (*)(long, void*))(*(void**)((char*)d + 0xC)))(w[0x188 + i], d);
        }
        for (long i = 0; i < w[6]; i++) {
            if (w[0x1C8 + i] != 0) {
                fn_801F4460((void*)w[0x1C8 + i]);
            }
            if (w[0x2C8] != 0) {
                fn_801F44A0((void*)(w[0x2C8] + 0x2C * i));
            }
        }
        if (w[0x2C8] != 0) {
            fn_801E8C68((void*)w[0x2C8]);
        }
        for (long i = 0; i < w[7]; i++) {
            fn_801ED69C((void*)w[0x2C9 + i]);
        }
        fn_801E8C68(w);
    }
    memset(self, 0, 0x20);
}

// 80201148: read the header fields of a setup record (bit-packed); -0x81 no sub-record, -0x86 already set, -0x85 bad
extern "C" long fn_801ED548(void* b, long n);
extern "C" void fn_80200F7C(char* self);

extern "C" long fn_80201148(long* w, void* b) {
    long* s = (long*)w[7];
    if (s == 0) {
        return -0x81;
    }
    long v = fn_801ED548(b, 0x20);
    w[0] = v;
    if (v != 0) {
        return -0x86;
    }
    w[1] = fn_801ED548(b, 8);
    w[2] = fn_801ED548(b, 0x20);
    w[3] = fn_801ED548(b, 0x20);
    w[4] = fn_801ED548(b, 0x20);
    w[5] = fn_801ED548(b, 0x20);
    s[0] = 1 << fn_801ED548(b, 4);
    s[1] = 1 << fn_801ED548(b, 4);
    if (w[2] >= 1 && w[1] >= 1) {
        long t = s[0];
        if (t >= 8 && s[1] >= t && fn_801ED548(b, 1) == 1) {
            return 0;
        }
    }
    fn_80200F7C((char*)w);
    return -0x85;
}

// 80201294: read a bit-packed table (two arrays of length-prefixed byte blobs); -0x85 on bad data
extern "C" long fn_801ED548(void* b, long n);
extern "C" void* fn_801E8BAC(long count, unsigned long size);
extern "C" void fn_80200DF0(void* b, signed char* dst, long n);
extern "C" void fn_80200E64(long* w);

// NONMATCHING: 89% loop body layout (size 320 vs 304)
extern "C" long fn_80201294(long* w, void* b) {
    long t = fn_801ED548(b, 0x20);
    if (t >= 0) {
        w[3] = (long)fn_801E8BAC(t + 1, 1);
        fn_80200DF0(b, (signed char*)w[3], t);
        long u = fn_801ED548(b, 0x20);
        w[2] = u;
        if (u >= 0) {
            long n = w[2];
            w[0] = (long)fn_801E8BAC(u + 1, 4);
            w[1] = (long)fn_801E8BAC(n + 1, 4);
            long i = 0;
            long off = 0;
            while (i < w[2]) {
                long len = fn_801ED548(b, 0x20);
                if (len < 0) {
                    fn_80200E64(w);
                    return -0x85;
                }
                *(long*)(w[1] + off) = len;
                *(long*)(w[0] + off) = (long)fn_801E8BAC(len + 1, 1);
                fn_80200DF0(b, *(signed char**)(w[0] + off), len);
                off += 4;
                i++;
            }
            if (fn_801ED548(b, 1) == 1) {
                return 0;
            }
        }
    }
    fn_80200E64(w);
    return -0x85;
}

// 802013C4: read the codebook-like tables of a setup record (counts at +0x18/+0x10/+0x14/+0xC/+0x8 of the sub-record)
extern "C" long fn_801ED548(void* b, long n);
extern "C" void* fn_801E8BAC(long count, unsigned long size);
extern "C" long fn_801FCFB8(void* b, void* p);
extern "C" void fn_80200F7C(char* self);

// NONMATCHING: 94% branch layout and register allocation
extern "C" long fn_802013C4(long* a0, void* b) {
    long* T = (long*)a0[7];
    long c;
    long i;
    if (T == 0) {
        return -0x81;
    }
    T[6] = fn_801ED548(b, 8) + 1;
    for (i = 0; i < T[6]; i++) {
        T[0x1C8 + i] = (long)fn_801E8BAC(1, 0x34);
        if (fn_801FCFB8(b, (void*)T[0x1C8 + i]) != 0) {
            goto fail;
        }
    }
    c = fn_801ED548(b, 6) + 1;
    for (i = 0; i < c; i++) {
        if (fn_801ED548(b, 0x10) != 0) {
            goto fail;
        }
    }
    T[4] = fn_801ED548(b, 6) + 1;
    for (i = 0; i < T[4]; i++) {
        T[0xC8 + i] = fn_801ED548(b, 0x10);
        if ((unsigned long)T[0xC8 + i] <= 1) {
            void* d = ((void**)lbl_8054D1C0)[T[0xC8 + i]];
            T[0x108 + i] = ((long (*)(void*, void*, void*))(*(void**)((char*)d + 4)))(a0, b, d);
            if (T[0x108 + i] != 0) {
                continue;
            }
        }
        goto fail;
    }
    T[5] = fn_801ED548(b, 6) + 1;
    for (i = 0; i < T[5]; i++) {
        T[0x148 + i] = fn_801ED548(b, 0x10);
        if ((unsigned long)T[0x148 + i] <= 2) {
            void* d = ((void**)lbl_804561E0)[T[0x148 + i]];
            T[0x188 + i] = ((long (*)(void*, void*, void*))(*(void**)((char*)d + 4)))(a0, b, d);
            if (T[0x188 + i] != 0) {
                continue;
            }
        }
        goto fail;
    }
    T[3] = fn_801ED548(b, 6) + 1;
    for (i = 0; i < T[3]; i++) {
        T[0x48 + i] = fn_801ED548(b, 0x10);
        if (T[0x48 + i] == 0) {
            void* d = ((void**)lbl_8054D1C8)[T[0x48 + i]];
            T[0x88 + i] = ((long (*)(void*, void*, void*))(*(void**)((char*)d + 4)))(a0, b, d);
            if (T[0x88 + i] != 0) {
                continue;
            }
        }
        goto fail;
    }
    T[2] = fn_801ED548(b, 6) + 1;
    for (i = 0; i < T[2]; i++) {
        long* e = (long*)fn_801E8BAC(1, 0x10);
        T[8 + i] = (long)e;
        e[0] = fn_801ED548(b, 1);
        e[1] = fn_801ED548(b, 0x10);
        e[2] = fn_801ED548(b, 0x10);
        e[3] = fn_801ED548(b, 8);
        if (!(e[1] < 1 && e[2] < 1 && e[3] < T[3])) {
            goto fail;
        }
    }
    if (fn_801ED548(b, 1) == 1) {
        return 0;
    }
fail:
    fn_80200F7C((char*)a0);
    return -0x85;
}

// 80201708: dispatch a Vorbis header packet (type byte, "vorbis" signature) to its reader; -0x84 bad signature, -0x85 bad
extern "C" void fn_801ED3F8(void* b, void* data, long bytes);
extern "C" long fn_801ED548(void* b, long n);
extern "C" void fn_80200DF0(void* b, signed char* dst, long n);
extern "C" long fn_80201148(long* w, void* b);
extern "C" long fn_80201294(long* w, void* b);
extern "C" long fn_802013C4(long* w, void* b);
extern "C" int memcmp(const void* a, const void* b, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);

// NONMATCHING: 95% register allocation of the signature check
extern "C" long fn_80201708(long* a0, long* a1, long* a2) {
    if (a2 == 0) {
        return -0x85;
    }
    char bits[0x14];
    char sig[8];
    fn_801ED3F8(bits, (void*)a2[0], a2[1]);
    long type = fn_801ED548(bits, 8);
    memset(sig, 0, 6);
    fn_80200DF0(bits, (signed char*)sig, 6);
    if (memcmp(sig, "vorbis", 6) != 0) {
        return -0x84;
    }
    switch (type) {
    case 1:
        if (a2[2] == 0) {
            return -0x85;
        }
        if (a0[2] != 0) {
            return -0x85;
        }
        return fn_80201148(a0, bits);
    case 3:
        if (a0[2] == 0) {
            return -0x85;
        }
        return fn_80201294(a1, bits);
    case 5:
        if (a0[2] == 0 || a1[3] == 0) {
            return -0x85;
        }
        return fn_802013C4(a0, bits);
    default:
        return -0x85;
    }
}
