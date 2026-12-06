// LyN render TU tail, 0x801ED1F4-0x801F012C. Starts with the libogg bit packer (oggpack_*, bitwise.c)
// that the libogg TU in render_801EC244.cpp calls into, then float bounds helpers and a set-destructor.
// Built with the same optimisation flags as render_801EC244.cpp (one TU, function_align 4).
#pragma optimize_for_size off
#pragma dont_inline on
#pragma function_align 4
#include "LyN/lyn.h"

// libogg oggpack_buffer: endbyte, endbit, buffer, ptr, storage (0x14 bytes)
struct oggpack_buffer {
    long endbyte;               // 0x00
    int endbit;                 // 0x04
    unsigned char* buffer;      // 0x08
    unsigned char* ptr;         // 0x0c
    long storage;               // 0x10
};

extern "C" void* fn_801E8C00(unsigned long size);              // _ogg_malloc
extern "C" void* fn_801E8C54(void* p, unsigned long size);     // _ogg_realloc
extern "C" void fn_801E8C68(void* p);                          // _ogg_free
extern "C" void* memset(void* p, int c, unsigned long n);
extern const unsigned long lbl_8042B5D0[33];                   // mask[bits] = (1 << bits) - 1

// oggpack_writeinit
extern "C" void fn_801ED1F4(oggpack_buffer* b) {
    memset(b, 0, 0x14);
    b->buffer = (unsigned char*)fn_801E8C00(0x100);
    b->ptr = b->buffer;
    b->buffer[0] = 0;
    b->storage = 0x100;
}

// oggpack_write(b, value, bits)
// NONMATCHING: 82% register allocation of the byte stores and reloads differs; logic verified
extern "C" void fn_801ED248(oggpack_buffer* b, unsigned long value, long bits) {
    if (b->endbyte + 4 >= b->storage) {
        b->buffer = (unsigned char*)fn_801E8C54(b->buffer, b->storage + 0x100);
        b->storage += 0x100;
        b->ptr = b->buffer + b->endbyte;
    }
    unsigned long v = value & lbl_8042B5D0[bits];
    long total = bits + b->endbit;
    b->ptr[0] |= (unsigned char)(v << b->endbit);
    if (total >= 8) {
        b->ptr[1] = (unsigned char)(v >> (8 - b->endbit));
        if (total >= 16) {
            b->ptr[2] = (unsigned char)(v >> (16 - b->endbit));
            if (total >= 24) {
                b->ptr[3] = (unsigned char)(v >> (24 - b->endbit));
                if (total >= 32) {
                    if (b->endbit != 0) {
                        b->ptr[4] = (unsigned char)(v >> (32 - b->endbit));
                    } else {
                        b->ptr[4] = 0;
                    }
                }
            }
        }
    }
    b->endbyte += total / 8;
    b->ptr += total / 8;
    b->endbit = total & 7;
}

// oggpack_writeclear
extern "C" void fn_801ED3B8(oggpack_buffer* b) {
    fn_801E8C68(b->buffer);
    memset(b, 0, 0x14);
}

// oggpack_readinit(b, buf, bytes)
// NONMATCHING: 99.9% register order differs; logic verified
extern "C" void fn_801ED3F8(oggpack_buffer* b, unsigned char* buf, long bytes) {
    memset(b, 0, 0x14);
    b->buffer = buf;
    b->ptr = buf;
    b->storage = bytes;
}

// oggpack_look(b, bits): peek without advancing, -1 past the end
// NONMATCHING: 98% mask load and total in different registers; logic verified
extern "C" long fn_801ED450(oggpack_buffer* b, long bits) {
    unsigned long m = lbl_8042B5D0[bits];
    long total = bits + b->endbit;
    if (b->endbyte + 4 >= b->storage) {
        if (total + b->endbyte * 8 > b->storage * 8) {
            return -1;
        }
    }
    long ret = b->ptr[0] >> b->endbit;
    if (total > 8) {
        ret |= b->ptr[1] << (8 - b->endbit);
        if (total > 16) {
            ret |= b->ptr[2] << (16 - b->endbit);
            if (total > 24) {
                ret |= b->ptr[3] << (24 - b->endbit);
                if (total > 32 && b->endbit != 0) {
                    ret |= b->ptr[4] << (32 - b->endbit);
                }
            }
        }
    }
    return m & ret;
}

// oggpack_adv(b, bits): skip bits
// NONMATCHING: 98% register allocation of the advance differs; logic verified
extern "C" void fn_801ED514(oggpack_buffer* b, long bits) {
    long total = bits + b->endbit;
    long bytes = total / 8;
    b->ptr += bytes;
    b->endbyte += bytes;
    b->endbit = total & 7;
}

// oggpack_read(b, bits): read and advance, -1 past the end
// NONMATCHING: 83% read path: eof test and mask order differ; logic verified
extern "C" long fn_801ED548(oggpack_buffer* b, long bits) {
    unsigned long m = lbl_8042B5D0[bits];
    long total = bits + b->endbit;
    long ret;
    if (b->endbyte + 4 >= b->storage && total + b->endbyte * 8 > b->storage * 8) {
        ret = -1;
    } else {
        ret = b->ptr[0] >> b->endbit;
        if (total > 8) {
            ret |= b->ptr[1] << (8 - b->endbit);
            if (total > 16) {
                ret |= b->ptr[2] << (16 - b->endbit);
                if (total > 24) {
                    ret |= b->ptr[3] << (24 - b->endbit);
                    if (total > 32 && b->endbit != 0) {
                        ret |= b->ptr[4] << (32 - b->endbit);
                    }
                }
            }
        }
        ret &= m;
    }
    long bytes = total / 8;
    b->ptr += bytes;
    b->endbyte += bytes;
    b->endbit = total & 7;
    return ret;
}

// float bit helper: copysign(1.0f, x) done on the bit pattern
extern "C" float fn_801ED634(float x) {
    union { float f; unsigned long u; } v;
    v.f = x;
    v.u = (v.u & 0x80000000UL) | 0x3F800000UL;
    return v.f;
}

// frees a 0x24-byte object (if non-null)
extern "C" void fn_801ED658(void* p) {
    if (p != 0) {
        memset(p, 0, 0x24);
        fn_801E8C68(p);
    }
}

// frees a 0x20C-byte object (if non-null)
extern "C" void fn_801ED69C(void* p) {
    if (p != 0) {
        memset(p, 0, 0x20C);
        fn_801E8C68(p);
    }
}

// dst = min(dst, src) over 7 blocks of 8 floats
// NONMATCHING: 95% loop tail scheduling differs; logic verified
extern "C" void fn_801ED6E0(float* dst, float* src) {
    for (long n = 7; n != 0; n--) {
        if (src[0] < dst[0]) dst[0] = src[0];
        if (src[1] < dst[1]) dst[1] = src[1];
        if (src[2] < dst[2]) dst[2] = src[2];
        if (src[3] < dst[3]) dst[3] = src[3];
        if (src[4] < dst[4]) dst[4] = src[4];
        if (src[5] < dst[5]) dst[5] = src[5];
        if (src[6] < dst[6]) dst[6] = src[6];
        if (src[7] < dst[7]) dst[7] = src[7];
        dst += 8;
        src += 8;
    }
}

// dst = max(dst, src) over 7 blocks of 8 floats
// NONMATCHING: 95% loop tail scheduling differs; logic verified
extern "C" void fn_801ED7A0(float* dst, float* src) {
    for (long n = 7; n != 0; n--) {
        if (src[0] > dst[0]) dst[0] = src[0];
        if (src[1] > dst[1]) dst[1] = src[1];
        if (src[2] > dst[2]) dst[2] = src[2];
        if (src[3] > dst[3]) dst[3] = src[3];
        if (src[4] > dst[4]) dst[4] = src[4];
        if (src[5] > dst[5]) dst[5] = src[5];
        if (src[6] > dst[6]) dst[6] = src[6];
        if (src[7] > dst[7]) dst[7] = src[7];
        dst += 8;
        src += 8;
    }
}

// dst[i] += add over 7 blocks of 8 floats
extern "C" void fn_801ED860(float* dst, float add) {
    for (long n = 7; n != 0; n--) {
        dst[0] = dst[0] + add;
        dst[1] = dst[1] + add;
        dst[2] = dst[2] + add;
        dst[3] = dst[3] + add;
        dst[4] = dst[4] + add;
        dst[5] = dst[5] + add;
        dst[6] = dst[6] + add;
        dst[7] = dst[7] + add;
        dst += 8;
    }
}

// set destructor: 3 single pointers, 17 rows of 8 pointers (rows), 3 pointers (arr3); clears 0x34 bytes
struct REN_Set {
    char pad0[8];
    void** rows;          // 0x08
    void** arr3;          // 0x0c
    void* p10;            // 0x10
    void* p14;            // 0x14
    void* p18;            // 0x18
};

// NONMATCHING: 99.7% destructor, minor register differences; logic verified
extern "C" void fn_801EED84(REN_Set* s) {
    if (s != 0) {
        if (s->p10 != 0) fn_801E8C68(s->p10);
        if (s->p14 != 0) fn_801E8C68(s->p14);
        if (s->p18 != 0) fn_801E8C68(s->p18);
        if (s->rows != 0) {
            for (long i = 0; i < 0x11; i++) {
                for (long j = 0; j < 8; j++) {
                    fn_801E8C68(((void**)s->rows[i])[j]);
                }
                fn_801E8C68(s->rows[i]);
            }
            fn_801E8C68(s->rows);
        }
        if (s->arr3 != 0) {
            for (long i = 0; i < 3; i++) {
                fn_801E8C68(s->arr3[i]);
            }
            fn_801E8C68(s->arr3);
        }
        memset(s, 0, 0x34);
    }
}

extern double lbl_8054FCE8;      // 30.0
extern float lbl_8054FD4C;       // 16.0f
extern double lbl_8054FD50;      // 0.1

// NONMATCHING: 64% clamp and float-to-int register allocation differs; logic verified
// row sweep: row = tab[clamp(int((f1 + f2 - 30) * 0.1), 0, 7)]; row[0] = start, row[1] = end (ints as floats),
// the samples at row+8 are raised to f1 + sample where they are above the destination
extern "C" void fn_801EEE8C(float* dst, void** tab, long a, long limit, long stride, float f1, float f2) {
    long m;
    long idx = 7;
    long k = (long)(lbl_8054FD50 * ((double)(f1 + f2) - lbl_8054FCE8));
    m = k & ~(k >> 31);
    if (m <= 7) idx = m;
    float* row = (float*)tab[idx];
    float first = row[0];
    long start = (long)first;
    long end = (long)row[1];
    float* p = (float*)((char*)row + start * 4 + 8);
    long pos = (long)(((first - lbl_8054FD4C) * (float)stride + (float)a) - (float)(stride >> 1));
    float* d = dst + pos;
    long ctr = end - start;
    if (start < end) {
        do {
            if (pos > 0) {
                float v = f1 + *p;
                if (*d < v) {
                    *d = v;
                }
            }
            pos += stride;
            d += stride;
            if (pos >= limit) {
                break;
            }
            p++;
        } while (--ctr != 0);
    }
}

struct REN_Obj {
    char p0[4];
    float f4;                   // 0x04
    float f8;                   // 0x08
    char p1[0x14];
    float f20;                  // 0x20
    char p2[0x5c];
    long i80;                   // 0x80
    char p3[0xcc];
    float f150[0x28];           // 0x150 (clamped index 0..0x27)
    float f1f0;                 // 0x1f0
};
struct REN_Ctx {
    long count;                 // 0x00
    REN_Obj* obj;               // 0x04
    void** tabs;                // 0x08
    char pad0c[4];
    float* src;                 // 0x10
    long* tab;                  // 0x14
    void* p18;                  // 0x18
    long base;                  // 0x1c
    long shift;                 // 0x20
    long stride;                // 0x24
    long limit;                 // 0x28
};
extern float lbl_8054FBBC;       // 6.0f

// walks the count entries of ctx->tab, merging runs of equal keys (keeping the max of their samples),
// and calls fn_801EEE8C for each run that is above the destination
// NONMATCHING: 91% register allocation of the locals differs; logic verified
extern "C" void fn_801EEFBC(REN_Ctx* c, void** tabs, float* a, float* b, float* dst, float off) {
    long n = c->count;
    float g = c->obj->f1f0 - off;
    float k = lbl_8054FBBC;
    for (long i = 0; i < n; i++) {
        long* t = c->tab;
        float m = a[i];
        long cur = t[i];
        while (i + 1 < n && t[i + 1] == cur) {
            i++;
            if (a[i] > m) {
                m = a[i];
            }
        }
        if (k + m > b[i]) {
            long s = cur >> c->shift;
            if (s >= 0x11) {
                s = 0x10;
            }
            if (s < 0) {
                s = 0;
            }
            fn_801EEE8C(dst, (void**)tabs[s], t[i] - c->base, c->limit, c->stride, m, g);
        }
    }
}

extern float lbl_8054FCD8;       // -9999.0f ("no sample yet")
// in-place monotone-stack pass over dst[0..n): keeps (index, value) pairs of the stack, then fills dst from
// the kept points. The target allocates keys/vals with alloca (count*4 rounded to 8 each); VLAs are rejected
// by mwcceppc in C++, so fixed 0x40-entry arrays stand in here (n <= 0x40 assumed)
// NONMATCHING: 18% alloca frame layout (fixed arrays); logic verified
extern "C" void fn_801EF0F8(float* dst, long stride, long n) {
    long keys[0x40];
    float vals[0x40];
    long k = 0;
    float* p = dst;
    for (long i = 0; i < n; i++, p++) {
        float v = *p;
        if (k < 2) {
            keys[k] = i;
            vals[k] = v;
            k++;
            continue;
        }
        bool push = false;
        for (;;) {
            if (v < vals[k - 1]) {
                push = true;
                break;
            }
            if (i >= keys[k - 1] + stride) {
                push = true;
                break;
            }
            if (k <= 1) {
                push = true;
                break;
            }
            if (vals[k - 1] <= vals[k - 2]) {
                push = true;
                break;
            }
            if (i >= keys[k - 2] + stride) {
                push = true;
                break;
            }
            k--;
        }
        if (push) {
            keys[k] = i;
            vals[k] = v;
            k++;
        }
    }
    long start = 0;
    for (long j = 0; j < k; j++) {
        long end;
        if (j < k - 1 && vals[j + 1] > vals[j]) {
            end = keys[j + 1];
        } else {
            end = keys[j] + stride + 1;
        }
        if (end > n) {
            end = n;
        }
        if (start < end) {
            for (long t = start; t < end; t++) {
                dst[t] = vals[j];
            }
            start = end;
        }
    }
}

// pass over the rows of ctx->tab: for each run whose centre lies on the buffer a, the smallest sample above
// -9999 (or the first one) is raised into b; the remaining entries of b are raised to a[limit - 1]
// NONMATCHING: 94% register allocation of the scan loops; logic verified
extern "C" void fn_801EF30C(REN_Ctx* c, float* a, float* b) {
    long i = 0;
    long stride = c->stride;
    fn_801EF0F8(a, stride, c->limit);
    float* pb = b;
    long j = (c->tab[0] - c->base) - (stride >> 1);
    float* pa = a + j;
    float k0 = lbl_8054FCD8;
    while (i + 1 < c->count) {
        float f2 = *pa;
        float lim = c->obj->f20;
        long bound = ((c->tab[i] + c->tab[i + 1]) >> 1) - c->base;
        if (f2 > lim) {
            f2 = lim;
        }
        while (j + 1 <= bound) {
            pa++;
            j++;
            float f0 = *pa;
            if ((f0 > k0 && f0 < f2) || k0 == f2) {
                f2 = *pa;
            }
        }
        long bound2 = j + c->base;
        while (i < c->count && c->tab[i] <= bound2) {
            if (*pb < f2) {
                *pb = f2;
            }
            pb++;
            i++;
        }
    }
    float last = a[c->limit - 1];
    float* pt = b + i;
    while (i < c->count) {
        if (*pt < last) {
            *pt = last;
        }
        pt++;
        i++;
    }
}

extern float lbl_80455D60[];     // float table indexed by int keys
extern float lbl_8054F060;       // 0.0f

// dst[i] = src[i] * table[idx[i]] for i < min(limit, *count); dst[i] = 0 for the rest up to *count
// NONMATCHING: 81% target unrolls the copy by 8 with pointer walks; logic verified
extern "C" void fn_801EF9A8(long* count, float* src, long* idx, float* dst, long limit) {
    long n = limit;
    if (n > *count) {
        n = *count;
    }
    long i = 0;
    for (; i < n; i++) {
        dst[i] = src[i] * lbl_80455D60[idx[i]];
    }
    for (; i < *count; i++) {
        dst[i] = lbl_8054F060;
    }
}

extern "C" void fn_801EF48C(long n, void* p, float* a, float* b, long k, float f);
extern double lbl_8054FB78;
extern float lbl_8054FD58;

// buf = a - b (two passes with a call to fn_801EF48C in between); then b[i] = buf[i] + f150[clamp(int(b[i] + bias))]
// NONMATCHING: 20% alloca frame and unrolled loop layout (fixed buf array); logic verified
extern "C" void fn_801EFBC0(REN_Ctx* c, float* a, float* b) {
    long n = c->count;
    float buf[0x40];
    fn_801EF48C(n, c->p18, a, b, -1, lbl_8054FD58);
    if (n > 0) {
        long q = 0;
        if (n > 8) {
            long flag = 0;
            if (n >= 8 && n <= 0x7FFFFFFE) {
                flag = 1;
            }
            if (flag != 0) {
                long ctr = (n - 8 + 7) >> 3;
                if (n - 8 > 0) {
                    do {
                        long j = q;
                        q += 8;
                        buf[j + 0] = a[j + 0] - b[j + 0];
                        buf[j + 1] = a[j + 1] - b[j + 1];
                        buf[j + 2] = a[j + 2] - b[j + 2];
                        buf[j + 3] = a[j + 3] - b[j + 3];
                        buf[j + 4] = a[j + 4] - b[j + 4];
                        buf[j + 5] = a[j + 5] - b[j + 5];
                        buf[j + 6] = a[j + 6] - b[j + 6];
                        buf[j + 7] = a[j + 7] - b[j + 7];
                    } while (--ctr != 0);
                }
            }
        }
        for (; q < n; q++) {
            buf[q] = a[q] - b[q];
        }
    }
    fn_801EF48C(n, c->p18, buf, b, c->obj->i80, lbl_8054F060);
    if (n > 0) {
        long q = 0;
        if (n > 8) {
            long flag = 0;
            if (n >= 8 && n <= 0x7FFFFFFE) {
                flag = 1;
            }
            if (flag != 0) {
                long ctr = (n - 8 + 7) >> 3;
                if (n - 8 > 0) {
                    do {
                        long j = q;
                        q += 8;
                        buf[j + 0] = a[j + 0] - buf[j + 0];
                        buf[j + 1] = a[j + 1] - buf[j + 1];
                        buf[j + 2] = a[j + 2] - buf[j + 2];
                        buf[j + 3] = a[j + 3] - buf[j + 3];
                        buf[j + 4] = a[j + 4] - buf[j + 4];
                        buf[j + 5] = a[j + 5] - buf[j + 5];
                        buf[j + 6] = a[j + 6] - buf[j + 6];
                        buf[j + 7] = a[j + 7] - buf[j + 7];
                    } while (--ctr != 0);
                }
            }
        }
        for (; q < n; q++) {
            buf[q] = a[q] - buf[q];
        }
    }
    for (long i = 0; i < n; i++) {
        long v = (long)(lbl_8054FB78 + (double)b[i]);
        if (v >= 0x28) {
            v = 0x27;
        }
        if (v < 0) {
            v = 0;
        }
        b[i] = buf[i] + c->obj->f150[v];
    }
}

// builds the per-entry sample row (sentinel-filled buffer of ctx->limit floats, the target alloca's it), runs
// fn_801EEFBC over it and then fn_801EF30C; the body adds f2 to ctx->src in 8-wide unrolled steps
// NONMATCHING: 27% alloca frame and unroll layout (fixed buf array); logic verified
extern "C" void fn_801EFF10(REN_Ctx* c, float* a, float* b, float f1v, float f2v) {
    float buf[0x40];
    for (long i = 0; i < c->limit; i++) {
        buf[i] = lbl_8054FCD8;
    }
    float f2 = f2v + c->obj->f4;
    float f8 = c->obj->f8;
    if (f2 < f8) {
        f2 = f8;
    }
    long count = c->count;
    long k = 0;
    if (count > 0) {
        if (count > 8) {
            long flag = 0;
            if (count >= 8 && count <= 0x7FFFFFFE) {
                flag = 1;
            }
            if (flag != 0) {
                long ctr = (count - 8 + 7) >> 3;
                if (count - 8 > 0) {
                    do {
                        long q = k;
                        k += 8;
                        b[q + 0] = f2 + c->src[q + 0];
                        b[q + 1] = f2 + c->src[q + 1];
                        b[q + 2] = f2 + c->src[q + 2];
                        b[q + 3] = f2 + c->src[q + 3];
                        b[q + 4] = f2 + c->src[q + 4];
                        b[q + 5] = f2 + c->src[q + 5];
                        b[q + 6] = f2 + c->src[q + 6];
                        b[q + 7] = f2 + c->src[q + 7];
                    } while (--ctr != 0);
                }
            }
        }
        for (; k < count; k++) {
            b[k] = f2 + c->src[k];
        }
    }
    fn_801EEFBC(c, c->tabs, a, b, buf, f1v);
    fn_801EF30C(c, buf, b);
}
