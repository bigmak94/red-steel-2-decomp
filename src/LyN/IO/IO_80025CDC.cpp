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

// NONMATCHING: 92.4% register allocation of the per-bit mask temporaries
unsigned long ABGR_u32_Interpol2Colors(unsigned long c1, unsigned long c2, float t) {
    if (t >= 0.98f) return c2;
    if (t <= 0.02f) return c1;
    float v = 16384.0f + (32768.0f + t);
    unsigned long bits = *(unsigned long*)&v;
    unsigned long s;
    unsigned long w;
    w = (c1 & 0xFEFEFEFE) >> 1;
    if (bits & 0x80) w = (c2 & 0xFEFEFEFE) >> 1;
    s = w;
    w = (c1 & 0xFCFCFCFC) >> 2;
    if (bits & 0x40) w = (c2 & 0xFCFCFCFC) >> 2;
    s += w;
    w = (c1 & 0xF8F8F8F8) >> 3;
    if (bits & 0x20) w = (c2 & 0xF8F8F8F8) >> 3;
    s += w;
    w = (c1 & 0xF0F0F0F0) >> 4;
    if (bits & 0x10) w = (c2 & 0xF0F0F0F0) >> 4;
    s += w;
    w = (c1 & 0xE0E0E0E0) >> 5;
    if (bits & 0x08) w = (c2 & 0xE0E0E0E0) >> 5;
    s += w;
    w = (c1 & 0xC0C0C0C0) >> 6;
    if (bits & 0x04) w = (c2 & 0xC0C0C0C0) >> 6;
    s += w;
    w = (c1 & 0x80808080) >> 7;
    if (bits & 0x02) w = (c2 & 0x80808080) >> 7;
    s += w;
    return s;
}

// NONMATCHING: 91.8% loop count compare form and blend operand scheduling
void ABGR_ArrayBlendAlpha(unsigned long* dst, unsigned long* src, unsigned long n, float t) {
    unsigned long i;
    if (t >= 0.98f) {
        for (i = 0; i < n; i++) {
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
    float v = 16384.0f + (32768.0f + t);
    unsigned long w = *(unsigned long*)&v;
    for (i = 0; i < n; i++) {
        unsigned long* p = dst;
        unsigned long sv = *src;
        unsigned long dv = *dst;
        *dst = dv & 0xFFFFFF;
        dst++;
        src++;
        unsigned long a = ((dv >> 24) * (0xff - w) + (sv >> 24) * w) >> 8;
        *p = *p | (a << 24);
    }
}

// NONMATCHING: 39.3% per-channel scheduling: int-to-float trick and store order differ
unsigned long ABGR_u32_Interpol2ColorsLerp(unsigned long c1, unsigned long c2, float t) {
    unsigned long lo = c1 & 0xFF;
    long d0 = (long)(c2 & 0xFF) - (long)lo;
    unsigned long b1 = (c1 >> 8) & 0xFF;
    long d1 = (long)((c2 >> 8) & 0xFF) - (long)b1;
    unsigned long top = c1 >> 24;
    long d3 = (long)(c2 >> 24) - (long)top;
    unsigned long b2 = (c1 >> 16) & 0xFF;
    long d2 = (long)((c2 >> 16) & 0xFF) - (long)b2;
    lo = lo + (long)(t * (float)d0);
    b1 = b1 + (long)(t * (float)d1);
    top = top + (long)(t * (float)d3);
    b2 = b2 + (long)(t * (float)d2);
    return (lo | (b1 << 8)) | ((top << 24) | (b2 << 16));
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

// NONMATCHING: 88.4% register allocation in the loop
void ABGR_ArrayMulKeepAlpha(unsigned long* dst, unsigned long* src, unsigned long n, float t) {
    if (t >= 0.98f) {
        memcpy(dst, src, n * 4);
        return;
    }
    if (t <= 0.02f) {
        unsigned long i;
        for (i = 0; i < n; i++) {
            dst[i] = src[i] & 0xFF000000;
        }
        return;
    }
    float v = 16384.0f + (32768.0f + t);
    unsigned long w = *(unsigned long*)&v;
    unsigned long* table = lbl_8054DBD8;
    unsigned long e = table[w & 0xFF];
    unsigned long i;
    for (i = 0; i < n; i++) {
        unsigned long* p = dst;
        *dst = 0;
        if (e & 0x80) *dst += (*src & 0xFEFEFE) >> 1;
        if (e & 0x40) *dst += (*src & 0xFCFCFC) >> 2;
        if (e & 0x20) *dst += (*src & 0xF8F8F8) >> 3;
        if (e & 0x10) *dst += (*src & 0xF0F0F0) >> 4;
        if (e & 0x08) *dst += (*src & 0xE0E0E0) >> 5;
        dst++;
        unsigned long sv = *src;
        src++;
        *p = *p | (sv & 0xFF000000);
    }
}

// Defined after its callers: ArrayAddMulNoAlpha calls it out of line.
void ABGR_Add(unsigned long* dst, unsigned long c);

// NONMATCHING: 91.0% register allocation and call-site order
void ABGR_ArrayAddMulNoAlpha(unsigned long* dst, unsigned long* src, unsigned long n, float t) {
    if (t >= 0.98f) {
        unsigned long i;
        for (i = 0; i < n; i++) {
            ABGR_Add(dst++, *src++);
        }
        return;
    }
    if (t <= 0.02f) return;
    float v = 16384.0f + (32768.0f + t);
    unsigned long w = *(unsigned long*)&v;
    unsigned long* table = lbl_8054DBD8;
    unsigned long e = table[w & 0xFF];
    unsigned long i;
    for (i = 0; i < n; i++) {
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

// NONMATCHING: 98.0% saturation test order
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

// NONMATCHING: 91.3% branch layout of the min/max selection
void ABGR_BGR2HSV(float r, float g, float b, float* h, float* s, float* v) {
    int r0 = 0;
    if (b < g && b < r) {
        r0 = 1;
    }
    float mn;
    if (r0 != 0) {
        mn = b;
    } else if (g < r) {
        mn = g;
    } else {
        mn = r;
    }
    int r1 = 0;
    if (b > g && b > r) {
        r1 = 1;
    }
    float mx;
    if (r1 != 0) {
        mx = b;
    } else if (g > r) {
        mx = g;
    } else {
        mx = r;
    }
    float delta = mx - mn;
    *v = mx;
    if (mx == 0.0f) {
        *s = 0.0f;
        *h = -1.0f;
        return;
    }
    *s = delta / mx;
    if (mx == mn) {
        *h = 0.0f;
        *s = 0.0f;
        return;
    }
    if (b == mx) {
        *h = (g - r) / delta;
    } else if (g == mx) {
        *h = 2.0f + ((r - b) / delta);
    } else {
        *h = 4.0f + ((b - g) / delta);
    }
    float hh = *h * 60.0f;
    *h = hh;
    if (hh < 0.0f) {
        *h = hh + 360.0f;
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

// NONMATCHING: 71.0% float-to-byte conversion order
void ABGR_SetU32(unsigned long* dst, const ABGRf_* c) {
    unsigned long v;
    if (c->c3 == 1.0f) {
        v = 0xFF;
    } else if (c->c3 == 0.0f) {
        v = 0;
    } else {
        v = (unsigned char)(long)((255.0f * c->c3) + 0.5f);
    }
    *dst = v << 24;
    if (c->c2 == 1.0f) {
        v = 0xFF;
    } else if (c->c2 == 0.0f) {
        v = 0;
    } else {
        v = (unsigned char)(long)((255.0f * c->c2) + 0.5f);
    }
    *dst = *dst | (v << 16);
    if (c->c1 == 1.0f) {
        v = 0xFF;
    } else if (c->c1 == 0.0f) {
        v = 0;
    } else {
        v = (unsigned char)(long)((255.0f * c->c1) + 0.5f);
    }
    *dst = *dst | (v << 8);
    if (c->c0 == 1.0f) {
        v = 0xFF;
    } else if (c->c0 == 0.0f) {
        v = 0;
    } else {
        v = (unsigned char)(long)((255.0f * c->c0) + 0.5f);
    }
    *dst = *dst | v;
}

// NONMATCHING: 98.5% constant scaling operand order
void ABGR_SetABGR(ABGRf_* dst, unsigned long c) {
    dst->c3 = (float)(c >> 24) * 0.003921569f;
    dst->c2 = (float)((c >> 16) & 0xFF) * 0.003921569f;
    dst->c1 = (float)((c >> 8) & 0xFF) * 0.003921569f;
    dst->c0 = (float)(c & 0xFF) * 0.003921569f;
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

// NONMATCHING: 98.5% switch layout and temporaries
void ABGR_HSV2BGR(float* r, float* g, float* b, float h, float s, float v) {
    if (0.0f == s) {
        *r = v;
        *g = v;
        *b = v;
        return;
    }
    float h6 = h / 60.0f;
    int sector = (int)(float)floor(h6);
    float f = h6 - (float)sector;
    float p = v * (1.0f - s);
    float q = v * -((s * f) - 1.0f);
    float tt = v * -((s * (1.0f - f)) - 1.0f);
    switch (sector) {
    case 0:
        *b = p; *g = tt; *r = v;
        return;
    case 1:
        *b = p; *g = v; *r = q;
        return;
    case 2:
        *b = tt; *g = v; *r = p;
        return;
    case 3:
        *b = v; *g = q; *r = p;
        return;
    case 4:
        *b = v; *g = p; *r = tt;
        return;
    default:
        *b = q; *g = p; *r = v;
        return;
    }
}

// NONMATCHING: 73.9% logic from m2c and asm reading; temporaries differ
void ABGR_ColorCorrection(ABGR_* col, float f1, float f2, float f3, float f4, unsigned long k) {
    float amt = (float)(unsigned char)k / 255.0f;
    if (0.5f != f1 || 0.5f != f2 || 0.5f != f3 || 0.5f != f4 || 0.0f != amt) {
        float h, s, v;
        float r = (float)col->b[2] / 255.0f;
        float g = (float)col->b[1] / 255.0f;
        float bl = (float)col->b[0] / 255.0f;
        ABGR_BGR2HSV(r, g, bl, &h, &s, &v);
        v = f32_Limit((2.0f * (f1 - 0.5f)) + v, 0.0f, 1.0f);
        s = f32_Limit((2.0f * (f3 - 0.5f)) + s, 0.0f, 1.0f);
        float hh = h + (360.0f * (f4 - 0.5f));
        if (hh < 0.0f) {
            hh += 360.0f;
        }
        if (hh > 360.0f) {
            hh -= 360.0f;
        }
        float R, G, B;
        ABGR_HSV2BGR(&R, &G, &B, hh, s, v);
        R = f32_Limit((2.0f * ((R - 0.5f) * f2)) + 0.5f, 0.0f, 1.0f);
        G = f32_Limit((2.0f * ((G - 0.5f) * f2)) + 0.5f, 0.0f, 1.0f);
        B = f32_Limit((2.0f * ((B - 0.5f) * f2)) + 0.5f, 0.0f, 1.0f);
        float inv = 1.0f - amt;
        B = (B * inv) + (amt * ((float)((k & 0xFF000000) >> 24) / 255.0f));
        G = (G * inv) + (amt * ((float)((k & 0xFF0000) >> 16) / 255.0f));
        R = (R * inv) + (amt * ((float)((k & 0xFF00) >> 8) / 255.0f));
        col->b[2] = (unsigned char)(long)(255.0f * R);
        col->b[1] = (unsigned char)(long)(255.0f * G);
        col->b[0] = (unsigned char)(long)(255.0f * B);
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

// NONMATCHING: 87.3% lbl table load scheduling and size product order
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
    unsigned long idx = 0;
    if (info != 0) {
        idx = info[*(unsigned long*)(lbl_804A807C + 0x388)];
    }
    unsigned long align = *(unsigned long*)(lbl_804A807C + idx * 0x2C + 0x3C);
    d->data = (unsigned char*)fn_800400DC(lbl_804A807C, size, align);
    jpeg.data = (unsigned long)d->data;
    JpegRead(&jpeg, buf);
    fn_8001C29C(d->data, d->data, d->w, d->h);
    if (flag != 0) {
        GDK_images_Convert24To32Bpp(d->data, d->data, d->w, d->h);
    }
    return 1;
}
