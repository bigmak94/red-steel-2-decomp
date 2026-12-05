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
    long total = bits + b->endbit;
    unsigned long v = value & lbl_8042B5D0[bits];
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
// NONMATCHING: 79% register allocation differs in the advance; logic verified
extern "C" void fn_801ED514(oggpack_buffer* b, long bits) {
    long total = bits + b->endbit;
    long bytes = total / 8;
    b->endbit = total & 7;
    b->ptr += bytes;
    b->endbyte += bytes;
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
