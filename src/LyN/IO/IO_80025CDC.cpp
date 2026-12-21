// IO / TOO / ABGR engine functions, 0x80025CDC-0x80027090: sort helpers (TOOsarray), ABGR colour
// blend and conversion helpers (per-pixel 0xAABBGGRR and float colour), GDK JPEG loader, IO_Update.
// ABGR blend weights: a float t in (0.02, 0.98) becomes an 8-bit selector through the float bits of
// 16384 + (32768 + t); the low byte of those bits picks the bits of the weight, one term per bit.
#include "LyN/lyn.h"

extern unsigned long ABGR_gau32_LinearTable[256];     // ABGR_Init: index i
extern unsigned long ABGR_gau32_ExponantTable[256];   // ABGR_Init: squared-and-shifted index
extern unsigned long* lbl_8054DBD8;                   // table pointer of the 256-entry weight table

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_8003DF10(void* base, unsigned long count, unsigned long size,
                            long (*cmp)(const void*, const void*));   // qsort-like helper

extern "C" void fn_8002803C();
extern "C" void fn_8002AA08(long);
extern "C" void fn_8002AA2C(long);
extern "C" void fn_8002AA0C();
extern "C" void fn_8002AA34();
extern "C" void fn_80028138();
extern long lbl_8054DBE0;

class IO_WiiPad {
public:
    void StartNunchuckConnection();
};

struct ABGR_ {
    unsigned char b[4];        // +0 low byte .. +3 top byte
};

struct ABGRf_ {
    float c0;                  // +0x0
    float c1;                  // +0x4
    float c2;                  // +0x8
    float c3;                  // +0xC
};

class TOOsarray {
public:
    void Sort();
    void SetFastMode(unsigned long mode);
    void* data;                // +0x00
    unsigned long stride;      // +0x04
    char pad08[4];
    unsigned long count;       // +0x0C
    char pad10[4];
    unsigned long fastMode;    // +0x14
    long isFloat;              // +0x18
};

long TOOsarray_Sort(const void* a, const void* b) {
    unsigned long x = *(const unsigned long*)a;
    unsigned long y = *(const unsigned long*)b;
    if (x < y) return -1;
    return x > y;
}

long TOOsarray_SortF(const void* a, const void* b) {
    float x = *(const float*)a;
    float y = *(const float*)b;
    if (x < y) return -1;
    return x > y;
}

void TOOsarray::Sort() {
    if (isFloat != 0) {
        fn_8003DF10(data, count, stride, TOOsarray_SortF);
    } else {
        fn_8003DF10(data, count, stride, TOOsarray_Sort);
    }
}

void TOOsarray::SetFastMode(unsigned long mode) {
    if (fastMode != 0 && mode == 0) {
        Sort();
    }
    fastMode = mode;
}

void ABGR_Init() {
    unsigned long i;
    for (i = 0; i < 256; i++) {
        unsigned long t = i * i;
        ABGR_gau32_LinearTable[i] = i;
        t = t >> 8;
        t = t * t;
        t = t >> 8;
        t = t * t;
        t = t >> 8;
        ABGR_gau32_ExponantTable[i] = t;
    }
}

// Blend c1 -> c2 by t on all four bytes: the 8-bit fraction of t (bits of 49152 + t) selects per bit which colour
// contributes its (c >> n) share; t >= 0.98 gives c2, t <= 0.02 gives c1. Each step is one ?: of the two shifted terms.
unsigned long ABGR_u32_Interpol2Colors(unsigned long c1, unsigned long c2, float t) {
    if (t >= 0.98f) return c2;
    if (t <= 0.02f) return c1;
    float v = 16384.0f + (32768.0f + t);
    unsigned long bits = *(unsigned long*)&v;
    unsigned long s;
    s = (bits & 0x80) ? ((c2 & 0xFEFEFEFE) >> 1) : ((c1 & 0xFEFEFEFE) >> 1);
    s += (bits & 0x40) ? ((c2 & 0xFCFCFCFC) >> 2) : ((c1 & 0xFCFCFCFC) >> 2);
    s += (bits & 0x20) ? ((c2 & 0xF8F8F8F8) >> 3) : ((c1 & 0xF8F8F8F8) >> 3);
    s += (bits & 0x10) ? ((c2 & 0xF0F0F0F0) >> 4) : ((c1 & 0xF0F0F0F0) >> 4);
    s += (bits & 0x08) ? ((c2 & 0xE0E0E0E0) >> 5) : ((c1 & 0xE0E0E0E0) >> 5);
    s += (bits & 0x04) ? ((c2 & 0xC0C0C0C0) >> 6) : ((c1 & 0xC0C0C0C0) >> 6);
    s += (bits & 0x02) ? ((c2 & 0x80808080) >> 7) : ((c1 & 0x80808080) >> 7);
    return s;
}


// NONMATCHING: 98.8% only the registers of the saved dst pointer and the dst alpha differ (r8/r5, target r6/r8); logic verified.
// The weight w is the bit pattern of 49152 + t (low byte = t * 256); its high bits only reach bits >= 20 of the products,
// which the >> 8 << 24 discards, so (da * (0xff - w) + sa * w) >> 8 is the 8-bit alpha lerp.
void ABGR_ArrayBlendAlpha(unsigned long* dst, unsigned long* src, unsigned long n, float t) {
    if (t >= 0.98f) {
        while (n--) {
            unsigned long* p = dst;
            *dst = *dst & 0xFFFFFF;
            dst++;
            unsigned long sv = *src;
            src++;
            *p = *p | (sv & 0xFF000000);
        }
        return;
    }
    if (t <= 0.02f) return;
    unsigned long sa;
    unsigned long* p;
    unsigned long da;
    unsigned long w;
    unsigned long iw;
    float v = 16384.0f + (32768.0f + t);
    w = *(unsigned long*)&v;
    iw = 0xff - w;
    while (n--) {
        p = dst;
        sa = *src >> 24;
        da = *dst >> 24;
        *dst = *dst & 0xFFFFFF;
        dst++;
        src++;
        *p = *p | (((da * iw + sa * w) >> 8) << 24);
    }
}


// One channel: c1 byte + (long)(t * (signed) byte difference).
#define ABGR_M_CH(c, s) (((c) >> (s)) & 0xFF)
#define ABGR_M_LERP(c1, c2, s, t)     (ABGR_M_CH(c1, s) + (long)((t) * (float)(long)(ABGR_M_CH(c2, s) - ABGR_M_CH(c1, s))))

unsigned long ABGR_u32_Interpol2ColorsLerp(unsigned long c1, unsigned long c2, float t) {
    return (ABGR_M_LERP(c1, c2, 0, t) | (ABGR_M_LERP(c1, c2, 8, t) << 8))
         | ((ABGR_M_LERP(c1, c2, 24, t) << 24) | (ABGR_M_LERP(c1, c2, 16, t) << 16));
}

unsigned long ABGR_u32_Mul(unsigned long c, float t) {
    if (t >= 0.98f) return c;
    if (t <= 0.02f) return 0;
    float v = 16384.0f + (32768.0f + t);
    unsigned long bits = *(unsigned long*)&v;
    unsigned long* table = lbl_8054DBD8;
    unsigned long e = table[bits & 0xFF];
    unsigned long s = 0;
    if (e & 0x80) s = (c & 0xFEFEFEFE) >> 1;
    if (e & 0x40) s += (c & 0xFCFCFCFC) >> 2;
    if (e & 0x20) s += (c & 0xF8F8F8F8) >> 3;
    if (e & 0x10) s += (c & 0xF0F0F0F0) >> 4;
    if (e & 0x08) s += (c & 0xE0E0E0E0) >> 5;
    return s;
}

// NONMATCHING: 97.6% register coloring of the hoisted bit masks/constants (logic verified)
void ABGR_ArrayMulKeepAlpha(unsigned long* dst, unsigned long* src, unsigned long n, float t) {
    if (t >= 0.98f) {
        memcpy(dst, src, n * 4);
        return;
    }
    if (t <= 0.02f) {
        while (n--) {
            *dst++ = *src++ & 0xFF000000;
        }
        return;
    }
    float v = 16384.0f + (32768.0f + t);
    unsigned long w = *(unsigned long*)&v;
    unsigned long e = lbl_8054DBD8[w & 0xFF];
    while (n--) {
        *dst = 0;
        if (e & 0x80) *dst += (*src & 0xFEFEFE) >> 1;
        if (e & 0x40) *dst += (*src & 0xFCFCFC) >> 2;
        if (e & 0x20) *dst += (*src & 0xF8F8F8) >> 3;
        if (e & 0x10) *dst += (*src & 0xF0F0F0) >> 4;
        if (e & 0x08) *dst += (*src & 0xE0E0E0) >> 5;
        *dst++ |= *src++ & 0xFF000000;
    }
}

// Defined after its callers: ArrayAddMulNoAlpha calls it out of line.
void ABGR_Add(unsigned long* dst, unsigned long c);

// NONMATCHING: 97.6% register numbers of the hoisted bit masks and constants (logic verified)
void ABGR_ArrayAddMulNoAlpha(unsigned long* dst, unsigned long* src, unsigned long n, float t) {
    if (t >= 0.98f) {
        while (n--) {
            ABGR_Add(dst++, *src++);
        }
        return;
    }
    if (t <= 0.02f) return;
    float v = 16384.0f + (32768.0f + t);
    unsigned long w = *(unsigned long*)&v;
    unsigned long* table = lbl_8054DBD8;
    unsigned long e = table[w & 0xFF];
    while (n--) {
        unsigned long s = 0;
        if (e & 0x80) s = (*src & 0xFEFEFE) >> 1;
        if (e & 0x40) s += (*src & 0xFCFCFC) >> 2;
        if (e & 0x20) s += (*src & 0xF8F8F8) >> 3;
        if (e & 0x10) s += (*src & 0xF0F0F0) >> 4;
        if (e & 0x08) s += (*src & 0xE0E0E0) >> 5;
        ABGR_Add(dst++, s);
        src++;
    }
}

// NONMATCHING: 98.0% register numbers of d and the masked c byte (logic verified)
void ABGR_Add(unsigned long* dst, unsigned long c) {
    unsigned long mask = 0;
    unsigned long d = *dst;
    if ((((c & 0xFF) + (d & 0xFF)) & 0xFFFFFF00) != 0) {
        *dst = d | 0xFF;
    } else {
        mask = 0xFF;
    }
    d = *dst;
    if ((((c & 0xFF00) + (d & 0xFF00)) & 0xFFFF0000) != 0) {
        *dst = d | 0xFF00;
    } else {
        mask |= 0xFF00;
    }
    d = *dst;
    if ((((c & 0xFF0000) + (d & 0xFF0000)) & 0xFF000000) != 0) {
        *dst = d | 0xFF0000;
    } else {
        mask |= 0xFF0000;
    }
    d = *dst;
    if ((((c >> 8) & 0xFF0000) + ((d >> 8) & 0xFF0000)) & 0xFF000000) {
        *dst = d | 0xFF000000;
    } else {
        mask |= 0xFF000000;
    }
    *dst += mask & c;
}

// Inputs are in BGR order (b first, r last); `*h *= 60` / `*h += 360` keep the target's value-first float ops.
void ABGR_BGR2HSV(float b, float g, float r, float* h, float* s, float* v) {
    int r0 = 0;
    if (r < g && r < b) {
        r0 = 1;
    }
    float mn;
    if (r0 != 0) {
        mn = r;
    } else if (g < b) {
        mn = g;
    } else {
        mn = b;
    }
    int r1 = 0;
    if (r > g && r > b) {
        r1 = 1;
    }
    float mx;
    if (r1 != 0) {
        mx = r;
    } else if (g > b) {
        mx = g;
    } else {
        mx = b;
    }
    float delta = mx - mn;
    *v = mx;
    if (0.0f != mx) {
        *s = delta / mx;
    } else {
        *s = 0.0f;
        *h = -1.0f;
        return;
    }
    if (mx == mn) {
        *h = 0.0f;
        *s = 0.0f;
        return;
    }
    if (r == mx) {
        *h = (g - b) / delta;
    } else if (g == mx) {
        *h = 2.0f + ((b - r) / delta);
    } else {
        *h = 4.0f + ((r - g) / delta);
    }
    *h *= 60.0f;
    if (*h < 0.0f) {
        *h += 360.0f;
    }
}

void ABGR_HSV2BGR(float* r, float* g, float* b, float h, float s, float v);
float f32_Limit(float v, float lo, float hi);
extern "C" double floor(double x);

extern "C" void fn_800268F4(unsigned long* dst, const ABGR_* src) {
    *dst = ((unsigned long)src->b[0] | ((unsigned long)src->b[1] << 8)) |
           (((unsigned long)src->b[3] << 24) | ((unsigned long)src->b[2] << 16));
}

extern "C" void fn_80026924(ABGR_* dst, unsigned long c) {
    dst->b[3] = (unsigned char)(c >> 24);
    dst->b[2] = (unsigned char)((c >> 16) & 0xFF);
    dst->b[1] = (unsigned char)((c >> 8) & 0xFF);
    dst->b[0] = (unsigned char)(c & 0xFF);
}

// Float channel [0,1] -> byte: saturates at >= 1 and <= 0, otherwise rounds 255*f + 0.5.
#define ABGR_M_F2B(f) ((f) >= 1.0f ? 0xFF : ((f) <= 0.0f ? 0 : (long)(255.0f * (f) + 0.5f)))

void ABGR_SetU32(unsigned long* dst, const ABGRf_* c) {
    *dst = (unsigned char)ABGR_M_F2B(c->c3) << 24;
    *dst |= (unsigned char)ABGR_M_F2B(c->c2) << 16;
    *dst |= (unsigned char)ABGR_M_F2B(c->c1) << 8;
    *dst |= (unsigned char)ABGR_M_F2B(c->c0);
}

// The `*=` on the stored member (not a one-line multiply) gives the target's value-first fmuls.
void ABGR_SetABGR(ABGRf_* dst, unsigned long c) {
    dst->c3 = (float)(c >> 24);
    dst->c3 *= 0.003921569f;
    dst->c2 = (float)((c >> 16) & 0xFF);
    dst->c2 *= 0.003921569f;
    dst->c1 = (float)((c >> 8) & 0xFF);
    dst->c1 *= 0.003921569f;
    dst->c0 = (float)(c & 0xFF);
    dst->c0 *= 0.003921569f;
}

extern "C" unsigned long fn_80026B40(unsigned long c) {
    unsigned long hi = ((c & 0xFF000000) >> 24) | ((c & 0xFF0000) >> 8);
    unsigned long lo = ((c & 0xFF) << 24) | ((c & 0xFF00) << 8);
    return hi | lo;
}

extern "C" void fn_80027020(long arg) {
    lbl_8054DBE0 = 0;
    fn_8002803C();
    fn_8002AA08(arg);
    fn_8002AA2C(arg);
}

extern "C" void fn_80027064(IO_WiiPad* self) {
    self->StartNunchuckConnection();
}

void IO_Update() {
    fn_8002AA0C();
    fn_80028138();
    fn_8002AA34();
}

// Output pointers are in BGR order (b first, r last). `h` is reused for h/60 (it then takes the lowest saved FPR).
void ABGR_HSV2BGR(float* b, float* g, float* r, float h, float s, float v) {
    if (0.0f == s) {
        *b = v;
        *g = v;
        *r = v;
        return;
    }
    h = h / 60.0f;
    int sector = (int)(float)floor(h);
    float f = h - (float)sector;
    float p = v * (1.0f - s);
    float q = v * -((s * f) - 1.0f);
    float tt = v * -((s * (1.0f - f)) - 1.0f);
    switch (sector) {
    case 0:
        *r = v; *g = tt; *b = p;
        return;
    case 1:
        *r = q; *g = v; *b = p;
        return;
    case 2:
        *r = p; *g = v; *b = tt;
        return;
    case 3:
        *r = p; *g = q; *b = v;
        return;
    case 4:
        *r = tt; *g = p; *b = v;
        return;
    default:
        *r = v; *g = p; *b = q;
        return;
    }
}

// lum/contrast/sat/hue are neutral at 0.5; the low byte of k is the tint amount (0..255) and its
// upper three bytes the tint colour (k>>8 -> b[2], k>>16 -> b[1], k>>24 -> b[0]).
void ABGR_ColorCorrection(ABGR_* col, float lum, float contrast, float sat, float hue, unsigned long k) {
    float amt = (float)(unsigned char)k / 255.0f;
    if (0.5f != lum || 0.5f != contrast || 0.5f != sat || 0.5f != hue || 0.0f != amt) {
        float B, G, R;
        float h, s, v;
        float A = (float)col->b[3] / 255.0f;   // unused; its int->float temp slot is needed for the match
        B = (float)col->b[2] / 255.0f;
        G = (float)col->b[1] / 255.0f;
        R = (float)col->b[0] / 255.0f;
        ABGR_BGR2HSV(B, G, R, &h, &s, &v);
        v += 2.0f * (lum - 0.5f);
        v = f32_Limit(v, 0.0f, 1.0f);
        s += 2.0f * (sat - 0.5f);
        s = f32_Limit(s, 0.0f, 1.0f);
        h += 360.0f * (hue - 0.5f);
        if (h < 0.0f) h += 360.0f;
        if (h > 360.0f) h -= 360.0f;
        ABGR_HSV2BGR(&B, &G, &R, h, s, v);
        B = f32_Limit(2.0f * ((B - 0.5f) * contrast) + 0.5f, 0.0f, 1.0f);
        G = f32_Limit(2.0f * ((G - 0.5f) * contrast) + 0.5f, 0.0f, 1.0f);
        R = f32_Limit(2.0f * ((R - 0.5f) * contrast) + 0.5f, 0.0f, 1.0f);
        B = B * (1.0f - amt) + amt * ((float)(unsigned char)((k & 0xFF00) >> 8) / 255.0f);
        G = G * (1.0f - amt) + amt * ((float)(unsigned char)((k & 0xFF0000) >> 16) / 255.0f);
        R = R * (1.0f - amt) + amt * ((float)(unsigned char)((k & 0xFF000000) >> 24) / 255.0f);
        col->b[2] = 255.0f * B;
        col->b[1] = 255.0f * G;
        col->b[0] = 255.0f * R;
    }
}

// GDK / JPEG loader: the JPEG header is read into a 0x30-byte local (data, width, height, ..., component count).
struct _jpegdata {
    unsigned long data;        // +0x00
    unsigned long w;           // +0x04
    unsigned long h;           // +0x08
    char pad0C[0x1C];
    unsigned long comp;        // +0x28
    char pad2C[4];
};

struct GDK_tt_images_Desc {
    unsigned long f0;          // +0x00
    unsigned char* data;       // +0x04
    char pad08[2];
    unsigned short w;          // +0x0A
    unsigned short h;          // +0x0C
    unsigned short f0E;        // +0x0E
    unsigned char bpp;         // +0x10
    unsigned char f11;         // +0x11
};

extern char lbl_804A807C[0x480];   // heap descriptor table; entries of 0x2C, word at +0x388 selects one
extern "C" char* fn_802CC540(long);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long align);
extern "C" void fn_8001C29C(void* a, void* b, unsigned long w, unsigned long h);
void JpegInfo(_jpegdata* j, const void* buf);
void JpegRead(_jpegdata* j, const void* buf);
void GDK_images_Convert24To32Bpp(unsigned char* src, unsigned char* dst, unsigned long w, unsigned long h);

long GDK_images_JPEG_b_LoadFromBuffer(unsigned char* buf, GDK_tt_images_Desc* d, unsigned long flag, unsigned long unused) {
    _jpegdata jpeg;
    memset(&jpeg, 0, 0x30);
    JpegInfo(&jpeg, buf);
    d->f0 = 0;
    d->f11 = 0;
    d->f0E = 0;
    d->w = (unsigned short)jpeg.w;
    d->h = (unsigned short)jpeg.h;
    d->bpp = (unsigned char)(jpeg.comp * 8);
    if (d->bpp != 8 && d->bpp != 0x18) {
        return 0;
    }
    unsigned long size = (unsigned long)d->w * d->h;
    size = size * ((flag != 0) + 3);
    if (size == 0) {
        return 0;
    }
    unsigned long* info = (unsigned long*)fn_802CC540(0);
    char* heap = lbl_804A807C;
    d->data = (unsigned char*)fn_800400DC(heap, size,
        *(unsigned long*)(heap + (info ? info[*(unsigned long*)(heap + 0x388)] : 0) * 0x2C + 0x3C));
    jpeg.data = (unsigned long)d->data;
    JpegRead(&jpeg, buf);
    fn_8001C29C(d->data, d->data, d->w, d->h);
    if (flag != 0) {
        GDK_images_Convert24To32Bpp(d->data, d->data, d->w, d->h);
    }
    return 1;
}
