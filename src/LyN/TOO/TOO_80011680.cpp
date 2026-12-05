// TOO (tools) DXT block encoder/decoder dispatch at 0x80011680-0x80012E80 (packet D0214): normalised format
// flags (fn_80011680), per-4x4-block encode/decode drivers (0x80011884 / 0x800119A4), the block dispatchers
// (0x800116CC encode, 0x800117F0 decode), DXT3/DXT5 alpha helpers, and small vector helpers.
// Engine-side, these are the texture block codecs used by the tools (TOO_*) pipeline.
#include "LyN/lyn.h"

// block encoder object (layout as in TOO_80012F04.cpp: count, RGB candidates, weights, indices, alpha flag)
struct TOO_EncD {
    long count;                         // 0x00
    MTH_tt_Vector3 col[16];             // 0x04
    float wgt[16];                      // 0xC4
    long idx[16];                       // 0x104
    unsigned char hasAlpha;             // 0x144
};
struct TOO_PcaBlk {
    void* vt;                           // 0x00
    TOO_EncD* enc;                      // 0x04
    unsigned long flags8;               // 0x08
    long dim;                           // 0x0C
    float axis[4];                      // 0x10 (x, y, z)
    char pad[0x1AC - 0x20];
    float v1ac[4];                      // 0x1AC
    float v1bc[4];                      // 0x1BC
};

// opaque 0x204-byte scratch objects of the callees
struct TOO_Scratch { char pad[0x204]; };

extern "C" long fn_80011680(long flags);
extern "C" void* fn_80013F88(void* e, const unsigned char* rgba, unsigned long mask, long flags);
extern "C" void fn_80013F00(void* self, void* arg);
extern "C" void fn_80013D3C(unsigned char* out, const unsigned char* src, long flag);
extern "C" void fn_8001553C(void* out, void* enc, long flags);
extern "C" void fn_80014A68(void* out, void* enc, long flags);
extern "C" void fn_80012280(TOO_PcaBlk* self, TOO_EncD* enc, long flags);
extern "C" void fn_8001427C(float* cov, long count, const MTH_tt_Vector3* v, const float* w);
extern "C" void fn_8001213C(unsigned char* out, const unsigned char* src);
extern "C" void fn_80011E04(const unsigned char* rgba, unsigned long mask, unsigned char* out);
extern "C" void fn_80011AE8(const unsigned char* rgba, unsigned long mask, unsigned char* out);
extern "C" void fn_800116CC(const unsigned char* rgba, unsigned long mask, unsigned char* out, long flags);
extern "C" void fn_800117F0(unsigned char* buf, const unsigned char* src, long flags);
extern "C" void fn_80011C18(unsigned char* dst, const unsigned char* src);
extern "C" long fn_80011AA8(long hi, float v);
extern "C" void fn_80011884(const unsigned char* img, long w, long h, unsigned char* out, long flags);

extern long lbl_8054D0C0;
extern long lbl_8054D0C4;
extern "C" void fn_80011C64(long* p3, long* p4, long n);
extern "C" long fn_80011CE0(const unsigned char* px, unsigned long mask, const unsigned char* pal, unsigned char* out);
extern "C" void fn_80011D90(unsigned char a0, unsigned char a1, const unsigned char* idx, unsigned char* out);
extern "C" void fn_8001237C(float* v, float f);
extern "C" void fn_80012390(float* v, float x, float y, float z, float w);
extern "C" void fn_800123A4(float* dst, const float* src);
extern "C" void fn_8001268C(float* dst, const float* src);
extern "C" void fn_800126B0(float* a, const float* b);
extern "C" void fn_80012DF8(float* dst, const float* a, const float* b);

// PCA-based block state: vtable 0x80459220, block encoder pointer, flags, dimension, principal axis and bounds
extern char lbl_80459220[];
extern "C" void fn_80013EE8(void* self, void* a, unsigned long b);
extern "C" void fn_80014670(float* out, const float* cov);

// block slot table: encoder pointer, eight index arrays (16 bytes each) at 0x1C, sixteen weighted vectors at 0x9C,
// accumulated sum at 0x19C
struct TOO_SetBlk {
    void* vt;                           // 0x00
    TOO_EncD* enc;                      // 0x04
    char pad[0x14];
    unsigned char idx[8][16];           // 0x1C
    float blk[16][4];                   // 0x9C
    float sum[4];                       // 0x19C
};

extern "C" void fn_80012604(float* dst, const float* a, const float* b);
extern "C" void fn_800126B0(float* a, const float* b);

// normalise a format-flag word: low 3 bits -> 1/2/4, 0x10 or 8, 0x40 or 0x20, plus bit 0x80
extern "C" long fn_80011680(long flags) {
    long a = flags & 7;
    long b = flags & 0x118;
    long c = flags & 0x60;
    long d = flags & 0x80;
    if (a != 2 && a != 4) a = 1;
    if (b != 0x10) b = 8;
    if (c != 0x40) c = 0x20;
    return (d | b) | (c | a);
}

// encode one 4x4 RGBA block: colour (+ alpha blocks when the normalised flags ask for them)
// NONMATCHING: 88% 8 bytes short: stack temporaries and call scheduling differ
extern "C" void fn_800116CC(const unsigned char* rgba, unsigned long mask, unsigned char* out, long flags) {
    long n = fn_80011680(flags);
    unsigned char* colOut = out + (((n & 6) != 0) ? 8 : 0);
    TOO_EncD e;
    TOO_Scratch t1, t2;
    TOO_PcaBlk t3;
    fn_80013F88(&e, rgba, mask, n);
    if (e.count == 1) {
        fn_8001553C(&t1, &e, n);
        fn_80013F00(&t1, colOut);
    } else if ((n & 0x10) != 0 || e.count == 0) {
        fn_80014A68(&t2, &e, n);
        fn_80013F00(&t2, colOut);
    } else {
        fn_80012280(&t3, &e, n);
        fn_80013F00(&t3, colOut);
    }
    if ((n & 2) != 0) {
        fn_80011AE8(rgba, mask, out);
    } else if ((n & 4) != 0) {
        fn_80011E04(rgba, mask, out);
    }
}

// decode one 8-byte colour block (plus alpha block for the formats that carry one) to a 4x4 RGBA buffer
// NONMATCHING: 84% branch layout of the decode dispatch
extern "C" void fn_800117F0(unsigned char* buf, const unsigned char* src, long flags) {
    long n = fn_80011680(flags);
    const unsigned char* colSrc = ((n & 6) != 0) ? src + 8 : src;
    fn_80013D3C(buf, colSrc, (n & 1) != 0);
    if ((n & 2) != 0) {
        fn_80011C18(buf, src);
    } else if ((n & 4) != 0) {
        fn_8001213C(buf, src);
    }
}

// encode a W x H RGBA image in 4x4 blocks (block stride 8 or 16 bytes from the normalised flags)
// NONMATCHING: 90% block gather loop register allocation
extern "C" void fn_80011884(const unsigned char* img, long w, long h, unsigned char* out, long flags) {
    long n = fn_80011680(flags);
    long stride = ((n & 1) != 0) ? 8 : 0x10;
    for (long y = 0; y < h; y += 4) {
        for (long x = 0; x < w; x += 4) {
            unsigned char buf[64];
            unsigned char* p = buf;
            unsigned long mask = 0;
            for (long j = 0; j < 4; j++) {
                long row = w * (y + j);
                for (long i = 0; i < 4; i++) {
                    if (x + i < w && y + j < h) {
                        const unsigned char* src = img + 4 * (x + i + row);
                        for (long k = 0; k < 4; k++) *p++ = *src++;
                        mask |= 1UL << (i + 4 * j);
                    } else {
                        p += 4;
                    }
                }
            }
            fn_800116CC(buf, mask, out, n);
            out += stride;
        }
    }
}

// decode a W x H RGBA image from 4x4 blocks (inverse of fn_80011884)
// NONMATCHING: 82% block scatter loop register allocation
extern "C" void fn_800119A4(unsigned char* img, long w, long h, const unsigned char* src, long flags) {
    long n = fn_80011680(flags);
    long stride = ((n & 1) != 0) ? 8 : 0x10;
    for (long y = 0; y < h; y += 4) {
        for (long x = 0; x < w; x += 4) {
            unsigned char buf[64];
            fn_800117F0(buf, src, n);
            const unsigned char* p = buf;
            for (long j = 0; j < 4; j++) {
                long row = w * (y + j);
                for (long i = 0; i < 4; i++) {
                    if (x + i < w && y + j < h) {
                        unsigned char* dst = img + 4 * (x + i + row);
                        for (long k = 0; k < 4; k++) dst[k] = p[k];
                    }
                    p += 4;
                }
            }
            src += stride;
        }
    }
}

// clamp(int)(v + 0.5) to [0, hi]
// NONMATCHING: 99% scheduling of the float-to-int clamp
extern "C" long fn_80011AA8(long hi, float v) {
    long r = (long)(v + 0.5f);
    if (r < 0) return 0;
    if (r > hi) return hi;
    return r;
}

// DXT3 alpha encoder: 16 alpha values (4 bits each) from the alpha bytes of the masked pixels
// NONMATCHING: 95% float-to-nibble conversion scheduling and register use
extern "C" void fn_80011AE8(const unsigned char* rgba, unsigned long mask, unsigned char* out) {
    for (long i = 0; i < 8; i++) {
        const unsigned char* p = rgba + 8 * i;
        float a0 = (float)p[3] * 0.05882353f;
        float a1 = (float)p[7] * 0.05882353f;
        long n0 = fn_80011AA8(15, a0);
        long n1 = fn_80011AA8(15, a1);
        if ((mask & (1UL << (2 * i))) == 0) n0 = 0;
        if ((mask & (1UL << (2 * i + 1))) == 0) n1 = 0;
        out[i] = (unsigned char)(n0 | (n1 << 4));
    }
}

// DXT3 alpha decoder: 4-bit alpha to 8-bit (x17) for both pixels of each byte
// NONMATCHING: 87% register allocation in the unrolled nibble loop
extern "C" void fn_80011C18(unsigned char* dst, const unsigned char* src) {
    for (long i = 0; i < 8; i++) {
        unsigned long b = src[i];
        unsigned long lo = b & 0xf;
        unsigned long hi = b & 0xf0;
        dst[8 * i + 3] = (unsigned char)(lo | (lo << 4));
        dst[8 * i + 7] = (unsigned char)(hi | (hi >> 4));
    }
}

// clamp the range [*p3, *p4) to n entries, against two engine limits (lbl_8054D0C0 / lbl_8054D0C4)
// NONMATCHING: 98% stack temporary layout
extern "C" void fn_80011C64(long* p3, long* p4, long n) {
    if (*p4 - *p3 < n) {
        long t = *p3 + n;
        long tmp = t;
        long* q = &tmp;
        if (lbl_8054D0C0 < t) q = &lbl_8054D0C0;
        *p4 = *q;
    }
    if (*p4 - *p3 < n) {
        long e = *p4 - n;
        long tmp2 = e;
        long* q2 = &lbl_8054D0C4;
        if (lbl_8054D0C4 < e) q2 = &tmp2;
        *p3 = *q2;
    }
}

// DXT5 alpha index search: for each masked pixel, the best of the 8 palette entries (squared error)
// NONMATCHING: 99% loop register allocation
extern "C" long fn_80011CE0(const unsigned char* px, unsigned long mask, const unsigned char* pal, unsigned char* out) {
    long sum = 0;
    for (long i = 0; i < 16; i++) {
        if ((mask & (1UL << i)) == 0) {
            out[i] = 0;
            continue;
        }
        long best = 0x7fffffff;
        long bestK = 0;
        long alpha = px[4 * i + 3];
        for (long k = 0; k < 8; k++) {
            long d = alpha - pal[k];
            d = d * d;
            if (d < best) {
                best = d;
                bestK = k;
            }
        }
        out[i] = (unsigned char)bestK;
        sum += best;
    }
    return sum;
}

// pack two alpha endpoints and sixteen 3-bit DXT5 alpha indices into 8 bytes
// NONMATCHING: 91% packing loop layout (8 bytes short)
extern "C" void fn_80011D90(unsigned char a0, unsigned char a1, const unsigned char* idx, unsigned char* out) {
    out[0] = a0;
    out[1] = a1;
    unsigned char* o = out + 2;
    for (long pass = 0; pass < 2; pass++) {
        unsigned long packed = 0;
        for (long k = 0; k < 8; k++) {
            packed |= (unsigned long)(*idx++) << (3 * k);
        }
        for (long j = 0; j < 3; j++) {
            *o++ = (unsigned char)(packed >> (8 * j));
        }
    }
}

// DXT5 alpha encoder: min/max of the masked alphas (6-value and 8-value palettes), both palettes searched with
// fn_80011CE0, the cheaper one written with fn_80011D90 (indices remapped to the DXT5 order)
// NONMATCHING: 86% palette loops and index remap allocate registers differently (8 bytes long)
extern "C" void fn_80011E04(const unsigned char* rgba, unsigned long mask, unsigned char* out) {
    long lo8 = 0xff;
    long hi8 = 0;
    long loNZ = 0xff;
    long hiNZ = 0;
    for (long i = 0; i < 16; i++) {
        if ((mask & (1UL << i)) != 0) {
            long a = rgba[4 * i + 3];
            if (a < lo8) lo8 = a;
            if (a > hi8) hi8 = a;
            if (a != 0 && a < loNZ) loNZ = a;
            if (a != 0xff && a > hiNZ) hiNZ = a;
        }
    }
    if (loNZ > hiNZ) loNZ = hiNZ;
    if (lo8 > hi8) lo8 = hi8;
    fn_80011C64(&loNZ, &hiNZ, 5);
    fn_80011C64(&lo8, &hi8, 7);

    unsigned char pal6[8];
    unsigned char pal8[8];
    pal6[0] = (unsigned char)loNZ;
    pal6[1] = (unsigned char)hiNZ;
    for (long k = 1; k <= 4; k++) pal6[k + 1] = (unsigned char)(((5 - k) * loNZ + k * hiNZ) / 5);
    pal6[6] = 0;
    pal6[7] = 0xff;
    pal8[0] = (unsigned char)lo8;
    pal8[1] = (unsigned char)hi8;
    for (long k = 1; k <= 6; k++) pal8[k + 1] = (unsigned char)(((7 - k) * lo8 + k * hi8) / 7);

    unsigned char idx6[16];
    unsigned char idx8[16];
    long e6 = fn_80011CE0(rgba, mask, pal6, idx6);
    long e8 = fn_80011CE0(rgba, mask, pal8, idx8);

    if (e6 <= e8) {
        if (loNZ <= hiNZ) {
            fn_80011D90((unsigned char)loNZ, (unsigned char)hiNZ, idx6, out);
        } else {
            unsigned char tmp[16];
            for (long i = 0; i < 16; i++) {
                long r = idx6[i];
                if (r == 0) tmp[i] = 1;
                else if (r == 1) tmp[i] = 0;
                else if (r <= 5) tmp[i] = (unsigned char)(7 - r);
                else tmp[i] = (unsigned char)r;
            }
            fn_80011D90((unsigned char)hiNZ, (unsigned char)loNZ, tmp, out);
        }
    } else {
        if (lo8 >= hi8) {
            fn_80011D90((unsigned char)lo8, (unsigned char)hi8, idx8, out);
        } else {
            unsigned char tmp[16];
            for (long i = 0; i < 16; i++) {
                long r = idx8[i];
                if (r == 0) tmp[i] = 1;
                else if (r == 1) tmp[i] = 0;
                else tmp[i] = (unsigned char)(9 - r);
            }
            fn_80011D90((unsigned char)hi8, (unsigned char)lo8, tmp, out);
        }
    }
}

// DXT5 alpha decoder: 8-entry alpha palette from two endpoints, 3-bit indices, written to the alpha byte of each pixel
// NONMATCHING: 87% index unpack and palette loops allocate differently (28 bytes long)
extern "C" void fn_8001213C(unsigned char* out, const unsigned char* src) {
    unsigned char pal[8];
    long a0 = src[0];
    long a1 = src[1];
    pal[0] = (unsigned char)a0;
    pal[1] = (unsigned char)a1;
    if (a0 <= a1) {
        for (long k = 1; k <= 4; k++) {
            pal[k + 1] = (unsigned char)(((5 - k) * a0 + k * a1) / 5);
        }
        pal[6] = 0;
        pal[7] = 0xff;
    } else {
        for (long k = 1; k <= 6; k++) {
            pal[k + 1] = (unsigned char)(((7 - k) * a0 + k * a1) / 7);
        }
    }
    unsigned char idx[16];
    const unsigned char* s = src + 2;
    for (long g = 0; g < 2; g++) {
        unsigned long bits = 0;
        for (long b = 0; b < 3; b++) {
            bits |= (unsigned long)(*s++) << (8 * b);
        }
        for (long k = 0; k < 8; k++) {
            idx[8 * g + k] = (unsigned char)((bits >> (3 * k)) & 7);
        }
    }
    for (long i = 0; i < 16; i++) {
        out[4 * i + 3] = pal[idx[i]];
    }
}

// NONMATCHING: 88% register allocation of the PCA state init, one copy scheduled differently
extern "C" void fn_80012280(TOO_PcaBlk* self, TOO_EncD* enc, long flags) {
    fn_80013EE8(self, enc, flags);
    *(void**)self = lbl_80459220;
    self->dim = ((self->flags8 & 0x100) != 0) ? 8 : 1;
    float t38[4];
    fn_8001237C(t38, 3.4028235e38f);
    fn_800123A4(self->v1bc, t38);
    if ((self->flags8 & 0x20) != 0) {
        float t28[4];
        fn_80012390(t28, 0.2126f, 0.7152f, 0.0722f, 0.0f);
        fn_800123A4(self->v1ac, t28);
    } else {
        float t18[4];
        fn_8001237C(t18, 1.0f);
        fn_800123A4(self->v1ac, t18);
    }
    float cov[12];
    fn_8001427C(cov, self->enc->count, self->enc->col, self->enc->wgt);
    float t8[4];
    fn_80014670(t8, cov);
    self->axis[0] = t8[0];
    self->axis[1] = t8[1];
    self->axis[2] = t8[2];
}

// 4-float helpers
extern "C" void fn_8001237C(float* v, float f) {
    v[0] = f;
    v[1] = f;
    v[2] = f;
    v[3] = f;
}

extern "C" void fn_800123A4(float* dst, const float* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

// sort the projections of the colour candidates on an axis (insertion sort, indices follow), reject a slot whose
// order repeats an earlier slot (returns 0), otherwise accumulate the weighted colours into the slot
// NONMATCHING: 89% sort and loop layout (16 bytes short)
extern "C" long fn_800123C8(TOO_SetBlk* self, const float* axis, long slot) {
    TOO_EncD* enc = self->enc;
    long n = enc->count;
    unsigned char* ix = self->idx[slot];
    float proj[16];
    for (long i = 0; i < n; i++) {
        proj[i] = enc->col[i].x * axis[0] + enc->col[i].y * axis[1] + enc->col[i].z * axis[2];
        ix[i] = (unsigned char)i;
    }
    for (long i = 0; i < n; i++) {
        long k = i;
        while (k > 0 && proj[k] < proj[k - 1]) {
            float tf = proj[k];
            proj[k] = proj[k - 1];
            proj[k - 1] = tf;
            unsigned char tb = ix[k];
            ix[k] = ix[k - 1];
            ix[k - 1] = tb;
            k--;
        }
    }
    for (long i = 0; i < slot; i++) {
        long same = 1;
        for (long j = 0; j < n; j++) {
            if (ix[j] != self->idx[i][j]) {
                same = 0;
                break;
            }
        }
        if (same) return 0;
    }
    float zero[4];
    fn_8001237C(zero, 0.0f);
    fn_800123A4(self->sum, zero);
    for (long k = 0; k < n; k++) {
        long c = ix[k];
        float t38[4];
        fn_80012390(t38, enc->col[c].x, enc->col[c].y, enc->col[c].z, 1.0f);
        float t28[4];
        fn_8001237C(t28, enc->wgt[c]);
        float t18[4];
        fn_80012604(t18, t38, t28);
        fn_800123A4(self->blk[k], t18);
        fn_800126B0(self->sum, t18);
    }
    return 1;
}

// component-wise product of two 4-float vectors
extern "C" void fn_80012604(float* dst, const float* a, const float* b) {
    float t[4];
    fn_8001268C(t, a);
    t[0] = t[0] * b[0];
    t[1] = t[1] * b[1];
    t[2] = t[2] * b[2];
    t[3] = t[3] * b[3];
    fn_8001268C(dst, t);
}

extern "C" void fn_8001268C(float* dst, const float* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

extern "C" void fn_800126B0(float* a, const float* b) {
    a[0] = a[0] + b[0];
    a[1] = a[1] + b[1];
    a[2] = a[2] + b[2];
    a[3] = a[3] + b[3];
}

extern "C" void fn_80012DF8(float* dst, const float* a, const float* b) {
    float t[4];
    fn_8001268C(t, a);
    t[0] = t[0] - b[0];
    t[1] = t[1] - b[1];
    t[2] = t[2] - b[2];
    t[3] = t[3] - b[3];
    fn_8001268C(dst, t);
}

// reciprocal of each component (0 maps to FLT_MAX)
// NONMATCHING: 83% reciprocal branch layout
extern "C" void fn_80012E80(float* dst, const float* v) {
    float rw = (v[3] != 0.0f) ? 1.0f / v[3] : 3.4028235e38f;
    float rz = (v[2] != 0.0f) ? 1.0f / v[2] : 3.4028235e38f;
    float ry = (v[1] != 0.0f) ? 1.0f / v[1] : 3.4028235e38f;
    float rx = (v[0] != 0.0f) ? 1.0f / v[0] : 3.4028235e38f;
    fn_80012390(dst, rx, ry, rz, rw);
}

extern "C" void fn_80012390(float* v, float x, float y, float z, float w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

// fn_800126F4 (1796 bytes, PCA block driver: fits axes, splits clusters, calls fn_8001423C / fn_80013AF8) is not written yet.
