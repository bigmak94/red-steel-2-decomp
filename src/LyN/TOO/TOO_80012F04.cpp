// TOO (tools) DXT1 block helpers at 0x80012F04-0x80014670 (packet D0206): per-component min/max of two
// 4-float boxes, truncation of a Vec4, RGB565 pack/unpack, DXT1 block encode (0x80013F88) and decode
// (0x80013D3C), PCA covariance (0x8001427C) and the cofactor eigen-axis (0x80014524).
// fn_80013184 (2096 bytes) is not written yet.
#include "LyN/lyn.h"

struct TOO_Vec4 { float x, y, z, w; };

extern "C" void fn_80012390(void* self, float x, float y, float z, float w);
extern "C" double floor(double);
extern "C" double ceil(double);
extern "C" double sqrt(double);

// block encoder object: count, RGB palette candidates (stride 12), weights, per-pixel index, alpha flag
struct TOO_BlockEnc {
    long count;                 // 0x00
    float col[16][3];           // 0x04
    float wgt[16];              // 0xC4
    long idx[16];               // 0x104 (-1 = no colour)
    unsigned char hasAlpha;     // 0x144
};

// node with a vtable: slot 0 at 0x08 (vfn0), slot 1 at 0x0C (vfn1)
struct TOO_Node {
    virtual void vfn0();
    virtual void vfn1(long arg);
    void* obj4;                 // 0x04
    unsigned long flags8;       // 0x08
};

struct TOO_Obj { char pad[0x144]; unsigned char b144; };

extern "C" void fn_80012F04(void* self, TOO_Vec4* a, TOO_Vec4* b) {
    float* pw = (b->w < a->w) ? &b->w : &a->w;
    float* pz = (b->z < a->z) ? &b->z : &a->z;
    float* py = (b->y < a->y) ? &b->y : &a->y;
    float* px = (b->x < a->x) ? &b->x : &a->x;
    fn_80012390(self, *px, *py, *pz, *pw);
}

extern "C" void fn_80012F84(void* self, TOO_Vec4* a, TOO_Vec4* b) {
    float* pw = (a->w < b->w) ? &b->w : &a->w;
    float* pz = (a->z < b->z) ? &b->z : &a->z;
    float* py = (a->y < b->y) ? &b->y : &a->y;
    float* px = (a->x < b->x) ? &b->x : &a->x;
    fn_80012390(self, *px, *py, *pz, *pw);
}

extern "C" void fn_80013004(void* self, TOO_Vec4* v) {
    float w = (v->w > 0.0f) ? (float)floor(v->w) : (float)ceil(v->w);
    float z = (v->z > 0.0f) ? (float)floor(v->z) : (float)ceil(v->z);
    float y = (v->y > 0.0f) ? (float)floor(v->y) : (float)ceil(v->y);
    float x = (v->x > 0.0f) ? (float)floor(v->x) : (float)ceil(v->x);
    fn_80012390(self, x, y, z, w);
}

extern "C" long fn_80013118(const TOO_Vec4* a, const TOO_Vec4* b) {
    long r = 0;
    if (a->x < b->x || a->y < b->y || a->z < b->z || a->w < b->w) r = 1;
    return r;
}

// NONMATCHING: 98% Vec3 copy: target loads z,y,x in reverse order
extern "C" void fn_80013168(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

// fn_80013184 (2096 bytes): not written yet (helper ABIs unnamed).

// clamp(round(v), 0, max)
// NONMATCHING: 99% rounding add operand/register order
extern "C" long fn_800139B4(long max, float v) {
    long i = (long)(0.5f + v);
    if (i < 0) return 0;
    if (i > max) return max;
    return i;
}

// RGB565-style pack of a colour in [0,1]
extern float lbl_8054F18C;   // 31.0f
extern float lbl_8054F190;   // 63.0f

// NONMATCHING: 89% frame and operand order (target keeps this in r3 until the first call)
extern "C" long fn_800139F4(const MTH_tt_Vector3* c) {
    long r = fn_800139B4(31, c->x * lbl_8054F18C);
    long g = fn_800139B4(63, c->y * lbl_8054F190);
    long b = fn_800139B4(31, c->z * lbl_8054F18C);
    return (r << 11) | (g << 5) | b;
}

// write a DXT1 block: two 16-bit colours, 16 two-bit indices (one byte per row of 4)
// NONMATCHING: 99% byte-store order and register choice for the high bytes
extern "C" void fn_80013A78(long c0, long c1, const unsigned char* src, unsigned char* dst) {
    unsigned char lo0 = (unsigned char)c0;
    unsigned char lo1 = (unsigned char)c1;
    dst[1] = (unsigned char)(c0 >> 8);
    dst[0] = lo0;
    dst[2] = lo1;
    dst[3] = (unsigned char)(c1 >> 8);
    for (long i = 0; i < 4; i++) {
        dst[4 + i] = (unsigned char)(src[4 * i] | (src[4 * i + 1] << 2) | (src[4 * i + 2] << 4) | (src[4 * i + 3] << 6));
    }
}

extern "C" void fn_80013BE4(long* a, long* b);

// NONMATCHING: 98% branch layout and remap-loop register use
extern "C" void fn_80013AF8(const MTH_tt_Vector3* c0, const MTH_tt_Vector3* c1, const unsigned char* src, unsigned char* dst) {
    long p0 = fn_800139F4(c0);
    long p1 = fn_800139F4(c1);
    unsigned char tmp[16];
    if (p0 <= p1) {
        const unsigned char* s = src;
        unsigned char* d = tmp;
        for (long i = 0; i < 16; i++) *d++ = *s++;
    } else {
        fn_80013BE4(&p0, &p1);
        for (long i = 0; i < 16; i++) {
            if (src[i] == 0) tmp[i] = 1;
            else if (src[i] == 1) tmp[i] = 0;
            else tmp[i] = src[i];
        }
    }
    fn_80013A78(p0, p1, tmp, dst);
}

extern "C" void fn_80013BE4(long* a, long* b) {
    long t = *a;
    *a = *b;
    *b = t;
}

// NONMATCHING: 83% branch layout and stack spills of p0/p1 (the target keeps them in memory)
extern "C" void fn_80013BF8(const MTH_tt_Vector3* c0, const MTH_tt_Vector3* c1, const unsigned char* src, unsigned char* dst) {
    long p0 = fn_800139F4(c0);
    long p1 = fn_800139F4(c1);
    unsigned char tmp[16];
    if (p0 < p1) {
        fn_80013BE4(&p0, &p1);
        for (long i = 0; i < 16; i++) tmp[i] = (unsigned char)((src[i] ^ 1) & 3);
    } else if (p0 == p1) {
        for (long i = 0; i < 16; i++) tmp[i] = 0;
    } else {
        for (long i = 0; i < 16; i++) tmp[i] = src[i];
    }
    fn_80013A78(p0, p1, tmp, dst);
}

// decode one RGB565 colour (2 bytes little endian) to RGBA8; returns the 16-bit value
extern "C" long fn_80013CD8(const unsigned char* src, unsigned char* dst) {
    long v = src[0] | (src[1] << 8);
    dst[3] = 0xff;
    long r = (v >> 11) & 0x1f;
    long g = (v >> 5) & 0x3f;
    long b = v & 0x1f;
    dst[0] = (unsigned char)((r << 3) | (r >> 2));
    dst[1] = (unsigned char)((g << 2) | (g >> 4));
    dst[2] = (unsigned char)((b << 3) | (b >> 2));
    return v;
}

// decode a DXT1 block (8 bytes) to 16 RGBA pixels; flag != 0 enables the 3-colour mode
// NONMATCHING: 98% register allocation in the palette loop
extern "C" void fn_80013D3C(unsigned char* out, const unsigned char* src, long flag) {
    unsigned char pal[16];
    unsigned char idx[16];
    long c0 = fn_80013CD8(src, pal);
    long c1 = fn_80013CD8(src + 2, pal + 4);
    for (long ch = 0; ch < 3; ch++) {
        long a = pal[ch];
        long b = pal[4 + ch];
        if (flag != 0 && c0 <= c1) {
            pal[8 + ch] = (unsigned char)((a + b) / 2);
            pal[12 + ch] = 0;
        } else {
            pal[8 + ch] = (unsigned char)((b + 2 * a) / 3);
            pal[12 + ch] = (unsigned char)((a + 2 * b) / 3);
        }
    }
    pal[11] = 0xff;
    pal[15] = (flag != 0 && c0 <= c1) ? 0 : 0xff;
    for (long i = 0; i < 4; i++) {
        unsigned char b = src[4 + i];
        idx[4 * i] = b & 3;
        idx[4 * i + 1] = (b >> 2) & 3;
        idx[4 * i + 2] = (b >> 4) & 3;
        idx[4 * i + 3] = (b >> 6) & 3;
    }
    for (long p = 0; p < 16; p++) {
        for (long c = 0; c < 4; c++) out[4 * p + c] = pal[4 * idx[p] + c];
    }
}

extern "C" void fn_80013EE8(void* self, void* a, unsigned long b) {
    extern char lbl_80449230[];
    *(void**)self = lbl_80449230;
    ((void**)self)[1] = a;
    ((unsigned long*)self)[2] = b;
}

extern "C" void fn_80013F00(TOO_Node* self, long arg) {
    if (self->flags8 & 1) {
        self->vfn0();
        if (((TOO_Obj*)self->obj4)->b144 == 0) self->vfn1(arg);
    } else {
        self->vfn1(arg);
    }
}

extern float lbl_8054F078;   // 1.0f
extern float lbl_8054F1B0;   // 255.0f
extern float lbl_8054F1B4;   // 1/256

// DXT1 encoder for one 4x4 RGBA block: mask selects valid pixels, flags bit0 = 1-bit alpha cut,
// bit7 = alpha-weighted colour averaging
// NONMATCHING: 60% logic follows the asm (mask / transparency / duplicate search / weight accumulate); frame and register allocation differ (target uses r25-r31)
extern "C" TOO_BlockEnc* fn_80013F88(TOO_BlockEnc* e, const unsigned char* rgba, unsigned long mask, unsigned long flags) {
    e->count = 0;
    e->hasAlpha = 0;
    bool alphaCut = (flags & 1) != 0;
    bool alphaW = (flags & 0x80) != 0;
    for (long i = 0; i < 16; i++) {
        if (!(mask & (1UL << i))) {
            e->idx[i] = -1;
            continue;
        }
        const unsigned char* pi = rgba + 4 * i;
        if (alphaCut && pi[3] < 0x80) {
            e->idx[i] = -1;
            e->hasAlpha = 1;
            continue;
        }
        for (long j = 0;; j++) {
            if (j == i) {
                long n = e->count;
                e->col[n][0] = (float)pi[0] / lbl_8054F1B0;
                e->col[n][1] = (float)pi[1] / lbl_8054F1B0;
                e->col[n][2] = (float)pi[2] / lbl_8054F1B0;
                e->wgt[n] = alphaW ? (float)(pi[3] + 1) * lbl_8054F1B4 : lbl_8054F078;
                e->idx[i] = n;
                e->count = n + 1;
                break;
            }
            if (!(mask & (1UL << j))) continue;
            const unsigned char* pj = rgba + 4 * j;
            if (pj[0] != pi[0] || pj[1] != pi[1] || pj[2] != pi[2]) continue;
            if (pj[3] >= 0x80 || alphaW) {
                long k = e->idx[j];
                float w = alphaW ? (float)(pi[3] + 1) * lbl_8054F1B4 : lbl_8054F078;
                e->wgt[k] = e->wgt[k] + w;
                e->idx[i] = k;
                break;
            }
        }
    }
    for (long k = 0; k < e->count; k++) {
        e->wgt[k] = (float)sqrt((double)e->wgt[k]);
    }
    return e;
}

// remap the block's colour indices through a 4-entry table (-1 = 3)
extern "C" void fn_8001423C(TOO_BlockEnc* e, const unsigned char* remap, unsigned char* out) {
    unsigned char none = 3;
    for (long i = 0; i < 16; i++) {
        long k = e->idx[i];
        if (k == -1) out[i] = none;
        else out[i] = remap[k];
    }
}

extern "C" void fn_80014480(MTH_tt_Vector3* v, float s);
extern "C" void fn_80014490(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80014508(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);

extern float lbl_8054F060;   // 0.0f

// weighted mean and covariance (upper triangle xx,xy,xz,yy,yz,zz) of count points
// NONMATCHING: 98% register allocation of the accumulators
extern "C" void fn_8001427C(float* cov, long count, const MTH_tt_Vector3* v, const float* w) {
    MTH_tt_Vector3 acc;
    float W = lbl_8054F060;
    fn_80014480(&acc, W);
    for (long i = 0; i < count; i++) {
        W = W + w[i];
        MTH_tt_Vector3 t;
        fn_80014490(&t, &v[i], w[i]);
        acc.x = acc.x + t.x;
        acc.y = acc.y + t.y;
        acc.z = acc.z + t.z;
    }
    float inv = lbl_8054F078 / W;
    acc.x = acc.x * inv;
    acc.y = acc.y * inv;
    acc.z = acc.z * inv;
    for (long k = 0; k < 6; k++) cov[k] = lbl_8054F060;
    for (long i = 0; i < count; i++) {
        MTH_tt_Vector3 d;
        fn_80014508(&d, &v[i]);
        d.x = d.x - acc.x;
        d.y = d.y - acc.y;
        d.z = d.z - acc.z;
        MTH_tt_Vector3 e;
        fn_80014508(&e, &d);
        MTH_tt_Vector3 t;
        fn_80014490(&t, &e, w[i]);
        cov[0] += e.x * t.x;
        cov[1] += e.x * t.y;
        cov[2] += e.x * t.z;
        cov[3] += e.y * t.y;
        cov[4] += e.y * t.z;
        cov[5] += e.z * t.z;
    }
}

extern "C" void fn_80014480(MTH_tt_Vector3* v, float s) {
    v->x = s;
    v->y = s;
    v->z = s;
}

extern "C" void fn_80014490(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s) {
    MTH_tt_Vector3 t;
    fn_80014508(&t, in);
    t.x = t.x * s;
    t.y = t.y * s;
    t.z = t.z * s;
    fn_80014508(out, &t);
}

extern "C" void fn_80014508(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

extern "C" void fn_80014660(MTH_tt_Vector3* out, float x, float y, float z);

// column of the cofactor matrix of (cov - s*I) with the largest entry: the eigen-axis for eigenvalue s
// NONMATCHING: 57% logic of the cofactor/column choice matches; target uses fabs (single instruction) and different operand order
extern "C" void fn_80014524(MTH_tt_Vector3* out, const float* cov, float s) {
    float A = cov[0] - s;
    float b = cov[1];
    float c = cov[2];
    float D = cov[3] - s;
    float e = cov[4];
    float F = cov[5] - s;
    float L[6];
    L[0] = D * F - e * e;
    L[1] = c * e - b * F;
    L[2] = b * e - c * D;
    L[3] = A * F - c * c;
    L[4] = b * c - e * A;
    L[5] = A * D - b * b;
    long best = 0;
    float bestAbs = (L[0] < 0.0f) ? -L[0] : L[0];
    for (long k = 1; k < 6; k++) {
        float a = (L[k] < 0.0f) ? -L[k] : L[k];
        if (a > bestAbs) {
            bestAbs = a;
            best = k;
        }
    }
    if (best == 0) {
        fn_80014660(out, L[0], L[1], L[2]);
    } else if (best == 1 || best == 3) {
        fn_80014660(out, L[1], L[3], L[4]);
    } else {
        fn_80014660(out, L[2], L[4], L[5]);
    }
}

extern "C" void fn_80014660(MTH_tt_Vector3* out, float x, float y, float z) {
    out->x = x;
    out->y = y;
    out->z = z;
}
