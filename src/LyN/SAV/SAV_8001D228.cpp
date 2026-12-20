// INT_ collision/intersection tests and MTH vector helpers (main.dol 8001D228-8001F734).
#include "LyN/lyn.h"

// texture format conversion + power-of-two downscale of a w x h image (w, h are read from and written to *pw, *ph).
// flags & 3 selects the format family, flags & 0x10 the converter variant, bpp < 4 the other variant; flags & 4
// runs fn_8001C944 first, flags & 8 selects the vertical downscale variant fn_8001C580. Returns 0 for a 1x1 image.
extern "C" void fn_8001C654(unsigned long* src, unsigned long* dst, unsigned long n, unsigned long color, float t);
extern "C" void fn_8001C6C0(unsigned long* src, unsigned long* dst, unsigned long n, unsigned long color, float t);
extern "C" void fn_8001C73C(unsigned long* src, unsigned long* dst, unsigned long n, unsigned long color, float t);
extern "C" void fn_8001C7B8(unsigned long* src, unsigned long* dst, unsigned long n, unsigned long color);
extern "C" void fn_8001C7F8(unsigned long* src, unsigned long* dst, unsigned long n, unsigned long color);
extern "C" void fn_8001C83C(unsigned long* src, unsigned long* dst, unsigned long n, unsigned long color);
extern "C" void fn_8001C87C(unsigned long* src, unsigned long* dst, unsigned long n, unsigned long color);
extern "C" void fn_8001C8B8(unsigned long* src, unsigned long* dst, unsigned long n, unsigned long color);
extern "C" void fn_8001C900(unsigned long* src, unsigned long* dst, unsigned long n, unsigned long color);
extern "C" void fn_8001C944(unsigned long* img, unsigned long w, unsigned long h);
extern "C" void fn_8001C580(unsigned long* src, unsigned long* dst, unsigned long w, unsigned long h);
void GDK_images_CompressXo2(unsigned long* src, unsigned long* dst, unsigned long w, unsigned long h);
void GDK_images_CompressYo2(unsigned long* src, unsigned long* dst, unsigned long w, unsigned long h);
// color is swapped ABGR <-> ARGB (R and B exchanged) and passed with t to the converter (t only used by the
// 0x10 lerp variants).
extern "C" long fn_8001D228(unsigned short flags, long bpp, unsigned long* pw, unsigned long* ph, unsigned long* out, unsigned long* tmp, unsigned long packed, float t) {
    unsigned long w = *pw;
    unsigned long h = *ph;
    unsigned long sw = (packed & 0xFF00FF00) | ((packed & 0xFF) << 16) | ((packed & 0xFF0000) >> 16);
    switch (flags & 3) {
    case 3:
        if (flags & 0x10) {
            fn_8001C654(tmp, out, w * h, sw, t);
        } else if (bpp < 4) {
            fn_8001C7B8(tmp, out, w * h, sw);
        } else {
            fn_8001C7F8(tmp, out, w * h, sw);
        }
        break;
    case 1:
        if (flags & 0x10) {
            fn_8001C6C0(tmp, out, w * h, sw, t);
        } else if (bpp < 4) {
            fn_8001C83C(tmp, out, w * h, sw);
        } else {
            fn_8001C87C(tmp, out, w * h, sw);
        }
        break;
    case 2:
        if (flags & 0x10) {
            fn_8001C73C(tmp, out, w * h, sw, t);
        } else if (bpp < 4) {
            fn_8001C8B8(tmp, out, w * h, sw);
        } else {
            fn_8001C900(tmp, out, w * h, sw);
        }
        break;
    }
    if (w > 2 && h > 2 && (flags & 4)) {
        fn_8001C944(out, w, h);
    }
    if (w == 1 && h == 1) {
        return 0;
    }
    if (w > 1) {
        GDK_images_CompressXo2(tmp, out, w, h);
        w = w >> 1;
    }
    if (h > 1) {
        if (flags & 8) {
            fn_8001C580(tmp, out, w, h);
        } else {
            GDK_images_CompressYo2(tmp, out, w, h);
        }
        h = h >> 1;
    }
    *pw = w;
    *ph = h;
    return 1;
}

// GX texture tiling: copies a w x h image into 4x4 (formats 0x20, 0x10) or 8x4 (0x08) tiles. 0x20 (RGBA8) writes
// AR and GB planes of 32 bytes each per 4x4 tile (64 bytes per tile); 0x10 writes 2 bytes per texel, 0x08 1 byte.
// Texels outside the image are skipped but the destination pointers still advance. Other formats return at once.
extern "C" void fn_8001D454(unsigned char* dst, unsigned char* src, unsigned long w, unsigned long h, unsigned long fmt) {
    unsigned long tw;
    unsigned long th;
    unsigned long bpp;
    unsigned char* gb;
    unsigned char* out;
    unsigned long y;
    unsigned long ty;
    unsigned long tx;
    unsigned long xx;
    unsigned long yy;

    bpp = 0;
    switch (fmt) {
    case 0x20:
        tw = 4;
        th = 4;
        bpp = 4;
        break;
    case 0x10:
        tw = 4;
        th = 4;
        bpp = 2;
        break;
    case 0x8:
        tw = 8;
        th = 4;
        break;
    default:
        return;
    }
    out = dst;
    gb = dst + 0x20;
    unsigned long tcx = (w / tw > 1) ? w / tw : 1;
    unsigned long tcy = (h / th > 1) ? h / th : 1;
    for (ty = 0; ty < tcy; ty++) {
        for (tx = 0; tx < tcx; tx++) {
            for (yy = 0; yy < th; yy++) {
                for (xx = 0; xx < tw; xx++) {
                    unsigned long x = xx + tx * tw;
                    y = yy + ty * th;
                    if (x < w && y < h) {
                        switch (fmt) {
                        case 0x20: {
                            unsigned long p = *(unsigned long*)(src + (x + y * w) * bpp);
                            dst[0] = (unsigned char)((p & 0xFF000000) >> 24);
                            dst[1] = (unsigned char)((p & 0xFF0000) >> 16);
                            gb[0] = (unsigned char)((p & 0xFF00) >> 8);
                            gb[1] = (unsigned char)p;
                            break;
                        }
                        case 0x10: {
                            unsigned short p = *(unsigned short*)(src + (x + y * w) * bpp);
                            out[0] = (unsigned char)(p >> 8);
                            out++;
                            out[0] = (unsigned char)p;
                            break;
                        }
                        case 0x8:
                            out[0] = src[y * w + x];
                            break;
                        default:
                            dst[0] = 0xff;
                            dst[1] = 0xff;
                            gb[0] = 0;
                            gb[1] = 0;
                            break;
                        }
                    }
                    dst += 2;
                    gb += 2;
                    out++;
                }
            }
            dst += 0x20;
            gb += 0x20;
        }
    }
}

// reverses n bytes in place through an 8-byte stack buffer
extern "C" void fn_8001D62C(unsigned char* p, unsigned long n) {
    unsigned char buf[8];
    unsigned long last;
    unsigned long i;
    if (n > 1) {
        last = n - 1;
        for (i = 0; i < n; i++) {
            buf[last - i] = p[i];
        }
        for (i = 0; i < n; i++) {
            p[i] = buf[i];
        }
    }
}

// reverses the order of the eight 2-bit fields of a 16-bit word (fields 0-3 and 4-7 swapped within each byte)
// NONMATCHING: 96.5% or-chain register allocation
extern "C" void fn_8001D698(unsigned short* p) {
    long x = *p;
    long s = ((x & 0x0C00) << 2) | ((x & 0x0300) << 6);
    s = ((x & 0x3000) >> 2) | s;
    long a = ((x & 0xC000) >> 6) | s;
    long b = ((x & 0x0003) << 6) | ((x & 0x000C) << 2);
    long c = ((x & 0x00C0) >> 6) | ((x & 0x0030) >> 2);
    *p = (unsigned short)(a | (c | b));
}

// encodes one tile (2x2 blocks of 4x4 texels, 32 bytes) from linear 8-byte blocks: 16-bit words are byte-swapped
// (fn_8001D62C) or 2-bit-field reversed (fn_8001D698) by their index inside the 4-word block pair
extern "C" void fn_8001D62C(unsigned char* p, unsigned long n);
extern "C" void fn_8001D698(unsigned short* p);
extern "C" void fn_8001D704(unsigned char* src, unsigned long w, unsigned long h, unsigned long x, unsigned long y, unsigned char* dst) {
    unsigned long j;
    unsigned long r;
    unsigned short* s;
    unsigned long stride;
    unsigned long rows;
    unsigned long cols;
    unsigned short* d;
    unsigned short v;
    unsigned long hb = (h + 3) >> 2;
    unsigned long wb = (w + 3) >> 2;
    stride = wb << 3;
    rows = 2;
    if (hb - y < 2) {
        rows = 1;
    }
    cols = 8;
    if (wb - x < 2) {
        cols = 4;
    }
    for (r = 0; r < rows; r++) {
        d = (unsigned short*)(dst + r * 0x10);
        s = (unsigned short*)(src + (y + r) * stride + x * 8);
        for (j = 0; j < cols; j++) {
            switch (j) {
            case 0:
            case 1:
            case 4:
            case 5:
                v = *s;
                s++;
                fn_8001D62C((unsigned char*)&v, 2);
                *d = v;
                d++;
                break;
            case 2:
            case 3:
            case 6:
            case 7:
                v = *s;
                s++;
                fn_8001D698(&v);
                *d = v;
                d++;
                break;
            }
        }
    }
}

// decodes one tile back into linear 8-byte blocks (inverse of fn_8001D704)
extern "C" void fn_8001D62C(unsigned char* p, unsigned long n);
extern "C" void fn_8001D698(unsigned short* p);
extern "C" void fn_8001D82C(unsigned char* tile, unsigned long w, unsigned long h, unsigned long x, unsigned long y, unsigned char* dst) {
    unsigned long j;
    unsigned long r;
    unsigned short* d;
    unsigned long stride;
    unsigned long rows;
    unsigned long cols;
    unsigned short* s;
    unsigned short v;
    unsigned long hb = (h + 3) >> 2;
    unsigned long wb = (w + 3) >> 2;
    stride = wb << 3;
    rows = 2;
    if (hb - y < 2) {
        rows = 1;
    }
    cols = 8;
    if (wb - x < 2) {
        cols = 4;
    }
    for (r = 0; r < rows; r++) {
        s = (unsigned short*)(tile + r * 0x10);
        d = (unsigned short*)(dst + (y + r) * stride + x * 8);
        for (j = 0; j < cols; j++) {
            switch (j) {
            case 0:
            case 1:
            case 4:
            case 5:
                v = *s;
                s++;
                fn_8001D62C((unsigned char*)&v, 2);
                *d = v;
                d++;
                break;
            case 2:
            case 3:
            case 6:
            case 7:
                v = *s;
                s++;
                fn_8001D698(&v);
                *d = v;
                d++;
                break;
            }
        }
    }
}

// encodes a w x h source into 8x8 tiles of 4x4 blocks (32 bytes per tile) via fn_8001D704
extern "C" void fn_8001D704(unsigned char* src, unsigned long w, unsigned long h, unsigned long x, unsigned long y, unsigned char* dst);
extern "C" void fn_8001D954(unsigned char* dst, unsigned char* src, unsigned long w, unsigned long h) {
    unsigned long y;
    unsigned long x;
    unsigned long hb = (h + 3) >> 2;
    unsigned long wb = (w + 3) >> 2;
    unsigned char* out = dst;
    for (y = 0; y < hb; y += 2) {
        for (x = 0; x < wb; x += 2) {
            fn_8001D704(src, w, h, x, y, out);
            out += 0x20;
        }
    }
}

// decodes the 8x8 tiles (tiles) back into a linear image via fn_8001D82C (inverse of fn_8001D954)
extern "C" void fn_8001D82C(unsigned char* tile, unsigned long w, unsigned long h, unsigned long x, unsigned long y, unsigned char* src);
extern "C" void fn_8001D9E0(unsigned char* linear, unsigned char* tiles, unsigned long w, unsigned long h) {
    unsigned long y;
    unsigned long x;
    unsigned long hb = (h + 3) >> 2;
    unsigned long wb = (w + 3) >> 2;
    unsigned char* in = tiles;
    for (y = 0; y < hb; y += 2) {
        for (x = 0; x < wb; x += 2) {
            fn_8001D82C(in, w, h, x, y, linear);
            in += 0x20;
        }
    }
}

// point p3 inside triangle p0 p1 p2 (projected along the dominant axis of the normal n): the three edge cross products
// must have the sign of n. Returns 1 when inside; otherwise 0 and *out = the failing edge (0, 1 or 2) when out != 0.
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float fn_80016250(float x);
// all three components are +0 or -0 (sign bits ignored)
inline __attribute__((always_inline)) long INT_IsNullVector(unsigned long* v) {
    return (v[0] & 0x7FFFFFFF) == 0 && (v[1] & 0x7FFFFFFF) == 0 && (v[2] & 0x7FFFFFFF) == 0;
}
extern "C" long fn_8001DA6C(MTH_tt_Vector3* p0, MTH_tt_Vector3* p1, MTH_tt_Vector3* p2, MTH_tt_Vector3* p3, MTH_tt_Vector3* n, unsigned char* out) {
    MTH_tt_Vector3 e1;
    MTH_tt_Vector3 e2;
    MTH_tt_Vector3 e3;
    unsigned long* nb = (unsigned long*)n;
    unsigned long sb;
    float c;

    if (INT_IsNullVector(nb)) {
        return 0;
    }
    fn_80010CE0(&e1, p1, p0);
    fn_80010CE0(&e2, p2, p0);
    fn_80010CE0(&e3, p3, p0);

    if (fn_80016250(n->x) > 0.57735026f) {
        c = e1.y * e2.z - e1.z * e2.y;
        sb = *(unsigned long*)&c;
        if (((nb[0] ^ sb) & 0x80000000) != 0) {
            if (out != 0) {
                *out = 0;
            }
            return 0;
        }
        c = e2.y * e3.z - e2.z * e3.y;
        sb = *(unsigned long*)&c;
        if (((nb[0] ^ sb) & 0x80000000) != 0) {
            if (out != 0) {
                *out = 1;
            }
            return 0;
        }
        c = e3.y * e1.z - e3.z * e1.y;
        sb = *(unsigned long*)&c;
        if (~(nb[0] ^ sb) & 0x80000000) {
            return 1;
        }
        if (out != 0) {
            *out = 2;
        }
        return 0;
    }
    if (fn_80016250(n->y) > 0.57735026f) {
        c = e1.z * e2.x - e1.x * e2.z;
        sb = *(unsigned long*)&c;
        if (((nb[1] ^ sb) & 0x80000000) != 0) {
            if (out != 0) {
                *out = 0;
            }
            return 0;
        }
        c = e2.z * e3.x - e2.x * e3.z;
        sb = *(unsigned long*)&c;
        if (((nb[1] ^ sb) & 0x80000000) != 0) {
            if (out != 0) {
                *out = 1;
            }
            return 0;
        }
        c = e3.z * e1.x - e3.x * e1.z;
        sb = *(unsigned long*)&c;
        if (~(nb[1] ^ sb) & 0x80000000) {
            return 1;
        }
        if (out != 0) {
            *out = 2;
        }
        return 0;
    }
    c = e1.x * e2.y - e1.y * e2.x;
    sb = *(unsigned long*)&c;
    if (((nb[2] ^ sb) & 0x80000000) != 0) {
        if (out != 0) {
            *out = 0;
        }
        return 0;
    }
    c = e2.x * e3.y - e2.y * e3.x;
    sb = *(unsigned long*)&c;
    if (((nb[2] ^ sb) & 0x80000000) != 0) {
        if (out != 0) {
            *out = 1;
        }
        return 0;
    }
    c = e3.x * e1.y - e3.y * e1.x;
    sb = *(unsigned long*)&c;
    if (~(nb[2] ^ sb) & 0x80000000) {
        return 1;
    }
    if (out != 0) {
        *out = 2;
    }
    return 0;
}

// closest points between segment p1..q1 and segment p2..q2 (unclamped line parameters, Ericson style):
// *ps / *pt receive the parameters, c1 / c2 the points. Returns 0 for a degenerate segment or parallel lines.
extern "C" float fn_80016250(float x);
// NONMATCHING: 98.4% scratch float register allocation of the dot products
extern "C" long fn_8001DDA8(const MTH_tt_Vector3* p1, const MTH_tt_Vector3* q1, const MTH_tt_Vector3* p2, const MTH_tt_Vector3* q2, MTH_tt_Vector3* c1, MTH_tt_Vector3* c2, float* ps, float* pt) {
    MTH_tt_Vector3 r;
    MTH_tt_Vector3 v;
    MTH_tt_Vector3 u;
    float f;
    float b;
    float e;
    float c;
    float D;
    float a;
    float s;

    r.x = p1->x - p2->x;
    r.y = p1->y - p2->y;
    r.z = p1->z - p2->z;
    v.x = q2->x - p2->x;
    v.y = q2->y - p2->y;
    v.z = q2->z - p2->z;
    if (fn_80016250(v.x) < 0.0001f && fn_80016250(v.y) < 0.0001f && fn_80016250(v.z) < 0.0001f) {
        return 0;
    }
    u.x = q1->x - p1->x;
    u.y = q1->y - p1->y;
    u.z = q1->z - p1->z;
    if (fn_80016250(u.x) < 0.0001f && fn_80016250(u.y) < 0.0001f && fn_80016250(u.z) < 0.0001f) {
        return 0;
    }
    f = r.x * v.x + r.y * v.y + r.z * v.z;
    b = v.x * u.x + v.y * u.y + v.z * u.z;
    e = v.x * v.x + v.y * v.y + v.z * v.z;
    c = r.x * u.x + r.y * u.y + r.z * u.z;
    a = u.x * u.x + u.y * u.y + u.z * u.z;
    D = a * e - b * b;
    if (fn_80016250(D) < 0.0001f) {
        return 0;
    }
    s = (f * b - c * e) / D;
    *ps = s;
    *pt = (b * s + f) / e;
    c1->x = *ps * u.x + p1->x;
    c1->y = *ps * u.y + p1->y;
    c1->z = *ps * u.z + p1->z;
    c2->x = *pt * v.x + p2->x;
    c2->y = *pt * v.y + p2->y;
    c2->z = *pt * v.z + p2->z;
    return 1;
}

// true if pt lies inside the polygon poly[0..n) (plane normal given): every edge's side test has the same sign
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
long INT_b_PointInPolygon(MTH_tt_Vector3* pt, unsigned int n, MTH_tt_Vector3* poly, MTH_tt_Vector3* normal) {
    MTH_tt_Vector3 sp20;
    MTH_tt_Vector3 sp14;
    MTH_tt_Vector3 sp8;
    float f30;
    unsigned int i;
    fn_80010CE0(&sp8, poly, pt);
    fn_80010CE0(&sp14, poly + 1, poly);
    MTH_Vec3CrossProduct(&sp20, &sp14, normal);
    f30 = MTH_f32_Vec3DotProduct(&sp20, &sp8);
    for (i = 1; i < n; i++) {
        MTH_tt_Vector3* a = poly + i;
        fn_80010CE0(&sp8, a, pt);
        fn_80010CE0(&sp14, poly + (i + 1) % n, a);
        MTH_Vec3CrossProduct(&sp20, &sp14, normal);
        float d = MTH_f32_Vec3DotProduct(&sp20, &sp8);
        if (d * f30 < 0.0f) {
            break;
        }
    }
    return i >= n;
}

// a = b x c (paired-single, same shape as the target)
void MTH_Vec3CrossProduct(MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c) {
    register MTH_tt_Vector3* _a = a;
    register const MTH_tt_Vector3* _b = b;
    register const MTH_tt_Vector3* _c = c;
    asm {
        psq_l f1, 0(_c), 0, 0
        lfs f2, 8(_b)
        psq_l f0, 0(_b), 0, 0
        ps_merge10 f4, f1, f1
        ps_mul f3, f1, f2
        lfs f2, 8(_c)
        ps_muls0 f1, f1, f0
        ps_msub f3, f0, f2, f3
        ps_msub f2, f0, f4, f1
        ps_merge11 f1, f3, f3
        ps_merge01 f0, f3, f2
        psq_st f1, 0(_a), 1, 0
        ps_neg f0, f0
        psq_st f0, 4(_a), 0, 0
    }
}

// distance from pt to the polygon poly[0..n): |projection - pt| when the projection lies inside the polygon,
// otherwise the smallest distance to the edges. The plane normal is cross(poly[1]-poly[0], poly[2]-poly[0]).
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, float s);
extern "C" float fn_8001B77C(const MTH_tt_Vector3* v);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
void MTH_Vec3Add(MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
long INT_b_PointInPolygon(MTH_tt_Vector3* pt, unsigned int n, MTH_tt_Vector3* poly, MTH_tt_Vector3* normal);
// distance between two points through a temporary difference vector (inlined; the loop below evaluates it twice)
inline float INT_PointDist(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, a, b);
    return PSVECMag(&d);
}

// vector copy through a compiler-allocated paired-single register (MTH_M_VecCopy hard-codes f0)
inline __attribute__((always_inline)) void INT_M_VecCopy(register MTH_tt_Vector3* _d, register MTH_tt_Vector3* _s) { register float _t; asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }

// v = v / |v| with one Newton step on frsqrte (y * 0.5 * (3 - y*y*l2)); zero vector when |v| == 0
// (the frsqrte step is hand-written asm in the engine, as in CAM_800B4938.cpp; PC port: s = 1.0f / sqrtf(l2))
inline __attribute__((always_inline)) void INT_Vec3Normalize(MTH_tt_Vector3* v) {
    float l2 = fn_8001B77C(v);
    if (l2 != 0.0f) {
        register float y;
        register float a;
        register float c05 = 0.5f;
        register float c3 = 3.0f;
        register float s;
        register float rl2 = l2;
        asm {
            frsqrte y, rl2
            fmuls a, y, y
            fmuls c05, y, c05
            fnmsubs a, a, rl2, c3
            fmuls s, a, c05
        }
        fn_80015FD4(v, v, s);
    } else {
        v->z = 0.0f;
        v->y = 0.0f;
        v->x = 0.0f;
    }
}

// NONMATCHING: 99.7% the normalised-normal pointer gets r30 instead of r31
float INT_f_PointDistFromPolygon(MTH_tt_Vector3* pt, unsigned int n, MTH_tt_Vector3* poly) {
    MTH_tt_Vector3 closest;
    MTH_tt_Vector3 edge;
    MTH_tt_Vector3 q;
    MTH_tt_Vector3 e1;
    MTH_tt_Vector3 e2;
    MTH_tt_Vector3 normal;
    float d;
    float best;
    float len;
    float t;
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    unsigned int i;

    fn_80010CE0(&e1, poly + 1, poly);
    fn_80010CE0(&e2, poly + 2, poly);
    MTH_Vec3CrossProduct(&normal, &e1, &e2);
    INT_Vec3Normalize(&normal);

    fn_80010CE0(&q, pt, poly);
    d = MTH_f32_Vec3DotProduct(&q, &normal);
    fn_80015FD4(&closest, &normal, d);
    fn_80010CE0(&q, &q, &closest);
    MTH_Vec3Add(&q, &q, poly);

    if (INT_b_PointInPolygon(pt, n, poly, &normal)) {
        return INT_PointDist(&q, pt);
    }

    best = 340282200000000000000000000000000000000.0f;
    for (i = 0; i < n; i++) {
        a = poly + i;
        b = poly + ((i + 1) % n);
        fn_80010CE0(&edge, b, a);
        len = PSVECMag(&edge);
        fn_80015FD4(&edge, &edge, 1.0f / len);
        fn_80010CE0(&closest, &q, a);
        t = MTH_f32_Vec3DotProduct(&closest, &edge);
        if (t <= 0.0f) {
            INT_M_VecCopy(&closest, a);
        } else if (t >= len) {
            INT_M_VecCopy(&closest, b);
        } else {
            fn_80015FD4(&edge, &edge, t);
            MTH_Vec3Add(&closest, a, &edge);
        }
        best = (float)__fsel(INT_PointDist(&closest, pt) - best, best, INT_PointDist(&closest, pt));
    }
    return best;
}

struct MTH_tt_TrMatrix;
// 15-axis separating test of an axis-aligned box a..b (half extent E = (b - a) / 2) against an oriented box with
// axes c, d, e, half extents f and translation g. M[i][j] = component i of axis j (c, d, e), A = |M|. Each test
// returns 0 when its radius sum does not exceed the projected distance; the cross-product axes are only tested
// when both partial sums exceed 1e-4 (near-parallel axes are skipped).
long INT_BoxOBBox_Precise(MTH_tt_Vector3& a, MTH_tt_Vector3& b, MTH_tt_Vector3& c, MTH_tt_Vector3& d, MTH_tt_Vector3& e, MTH_tt_Vector3& f, MTH_tt_Vector3& g) {
    MTH_tt_Vector3 T;
    MTH_tt_Vector3 E;
    float M[3][3];
    float A[3][3];
    float R;
    float g1;
    float g2;
    float eps = 0.0001f; // the cross-axis gates need both partial sums above 1e-4

    fn_80010CE0(&E, &b, &a);
    fn_80015FD4(&E, &E, 0.5f);
    T.x = g.x;
    T.y = g.y;
    T.z = g.z;
    M[0][0] = c.x;
    A[0][0] = fn_80016250(M[0][0]);
    M[0][1] = d.x;
    A[0][1] = fn_80016250(M[0][1]);
    M[0][2] = e.x;
    A[0][2] = fn_80016250(M[0][2]);
    R = f.z * A[0][2] + (f.y * A[0][1] + (f.x * A[0][0] + E.x));
    if (R <= fn_80016250(T.x)) {
        return 0;
    }
    M[1][0] = c.y;
    A[1][0] = fn_80016250(M[1][0]);
    M[1][1] = d.y;
    A[1][1] = fn_80016250(M[1][1]);
    M[1][2] = e.y;
    A[1][2] = fn_80016250(M[1][2]);
    R = f.z * A[1][2] + (f.y * A[1][1] + (f.x * A[1][0] + E.y));
    if (R <= fn_80016250(T.y)) {
        return 0;
    }
    M[2][0] = c.z;
    A[2][0] = fn_80016250(M[2][0]);
    M[2][1] = d.z;
    A[2][1] = fn_80016250(M[2][1]);
    M[2][2] = e.z;
    A[2][2] = fn_80016250(M[2][2]);
    R = f.z * A[2][2] + (f.y * A[2][1] + (f.x * A[2][0] + E.z));
    if (R <= fn_80016250(T.z)) {
        return 0;
    }
    R = f.x + (E.z * A[2][0] + (E.x * A[0][0] + E.y * A[1][0]));
    if (R <= fn_80016250(MTH_f32_Vec3DotProduct(&c, &T))) {
        return 0;
    }
    R = f.y + (E.z * A[2][1] + (E.x * A[0][1] + E.y * A[1][1]));
    if (R <= fn_80016250(MTH_f32_Vec3DotProduct(&d, &T))) {
        return 0;
    }
    R = f.z + (E.z * A[2][2] + (E.x * A[0][2] + E.y * A[1][2]));
    if (R <= fn_80016250(MTH_f32_Vec3DotProduct(&e, &T))) {
        return 0;
    }
    g1 = E.y * A[2][0] + E.z * A[1][0];
    if (g1 > eps) {
        g2 = f.y * A[0][2] + f.z * A[0][1];
        if (g2 > eps) {
            R = g1 + g2;
            if (R <= fn_80016250(M[1][0] * T.z - M[2][0] * T.y)) {
                return 0;
            }
        }
    }
    g1 = E.y * A[2][1] + E.z * A[1][1];
    if (g1 > eps) {
        g2 = f.x * A[0][2] + f.z * A[0][0];
        if (g2 > eps) {
            R = g1 + g2;
            if (R <= fn_80016250(M[1][1] * T.z - M[2][1] * T.y)) {
                return 0;
            }
        }
    }
    g1 = E.y * A[2][2] + E.z * A[1][2];
    if (g1 > eps) {
        g2 = f.x * A[0][1] + f.y * A[0][0];
        if (g2 > eps) {
            R = g1 + g2;
            if (R <= fn_80016250(M[1][2] * T.z - M[2][2] * T.y)) {
                return 0;
            }
        }
    }
    g1 = E.x * A[2][0] + E.z * A[0][0];
    if (g1 > eps) {
        g2 = f.y * A[1][2] + f.z * A[1][1];
        if (g2 > eps) {
            R = g1 + g2;
            if (R <= fn_80016250(M[2][0] * T.x - M[0][0] * T.z)) {
                return 0;
            }
        }
    }
    g1 = E.x * A[2][1] + E.z * A[0][1];
    if (g1 > eps) {
        g2 = f.x * A[1][2] + f.z * A[1][0];
        if (g2 > eps) {
            R = g1 + g2;
            if (R <= fn_80016250(M[2][1] * T.x - M[0][1] * T.z)) {
                return 0;
            }
        }
    }
    g1 = E.x * A[2][2] + E.z * A[0][2];
    if (g1 > eps) {
        g2 = f.x * A[1][1] + f.y * A[1][0];
        if (g2 > eps) {
            R = g1 + g2;
            if (R <= fn_80016250(M[2][2] * T.x - M[0][2] * T.z)) {
                return 0;
            }
        }
    }
    g1 = E.x * A[1][0] + E.y * A[0][0];
    if (g1 > eps) {
        g2 = f.y * A[2][2] + f.z * A[2][1];
        if (g2 > eps) {
            R = g1 + g2;
            if (R <= fn_80016250(M[0][0] * T.y - M[1][0] * T.x)) {
                return 0;
            }
        }
    }
    g1 = E.x * A[1][1] + E.y * A[0][1];
    if (g1 > eps) {
        g2 = f.x * A[2][2] + f.z * A[2][0];
        if (g2 > eps) {
            R = g1 + g2;
            if (R <= fn_80016250(M[0][1] * T.y - M[1][1] * T.x)) {
                return 0;
            }
        }
    }
    g1 = E.x * A[1][2] + E.y * A[0][2];
    if (g1 > eps) {
        g2 = f.x * A[2][1] + f.y * A[2][0];
        if (g2 > eps) {
            R = g1 + g2;
            if (R <= fn_80016250(M[0][2] * T.y - M[1][2] * T.x)) {
                return 0;
            }
        }
    }
    return 1;
}

// separating-axis test of two boxes: box A = a0..a1, box B = b0..b1 (both centred on their midpoints), B placed by m
// (axes in columns 0x40/0x50/0x60, translation 0x80). sa / sb (optional) scale the half extents by their diagonal.
// Tests the six face axes; returns 0 as soon as one axis separates the boxes.
extern "C" float fn_80016250(float x);
long INT_b_OBBoxOBBox(MTH_tt_Vector3* a0, MTH_tt_Vector3* a1, MTH_tt_Vector3* b0, MTH_tt_Vector3* b1, MTH_tt_TrMatrix* m, MTH_tt_Matrix44* sa, MTH_tt_Matrix44* sb) {
    float* M = (float*)m;
    float ex;
    float ey;
    float ez;
    float fx;
    float fy;
    float fz;
    float s;
    float ra;
    float p;

    ex = 0.5f * (a1->x - a0->x);
    ey = 0.5f * (a1->y - a0->y);
    ez = 0.5f * (a1->z - a0->z);
    if (sa != 0) {
        float* S = (float*)sa;
        ex *= S[0];
        ey *= S[5];
        ez *= S[10];
    }
    fx = 0.5f * (b1->x - b0->x);
    fy = 0.5f * (b1->y - b0->y);
    fz = 0.5f * (b1->z - b0->z);
    if (sb != 0) {
        float* S = (float*)sb;
        fx *= S[0];
        fy *= S[5];
        fz *= S[10];
    }

    s = (fx * fn_80016250(M[16])) + ex;
    s = (fy * fn_80016250(M[20])) + s;
    s = (fz * fn_80016250(M[24])) + s;
    if (fn_80016250(M[32]) > s) {
        return 0;
    }
    s = (fx * fn_80016250(M[17])) + ey;
    s = (fy * fn_80016250(M[21])) + s;
    s = (fz * fn_80016250(M[25])) + s;
    if (fn_80016250(M[33]) > s) {
        return 0;
    }
    s = (fx * fn_80016250(M[18])) + ez;
    s = (fy * fn_80016250(M[22])) + s;
    s = (fz * fn_80016250(M[26])) + s;
    if (fn_80016250(M[34]) > s) {
        return 0;
    }

    ra = (ez * fn_80016250(M[18])) + ((ex * fn_80016250(M[16])) + (ey * fn_80016250(M[17])));
    p = (M[34] * M[18]) + ((M[32] * M[16]) + (M[33] * M[17]));
    fx += ra;
    if (fn_80016250(p) > fx) {
        return 0;
    }
    ra = (ez * fn_80016250(M[22])) + ((ex * fn_80016250(M[20])) + (ey * fn_80016250(M[21])));
    p = (M[34] * M[22]) + ((M[32] * M[20]) + (M[33] * M[21]));
    fy += ra;
    if (fn_80016250(p) > fy) {
        return 0;
    }
    ra = (ez * fn_80016250(M[26])) + ((ex * fn_80016250(M[24])) + (ey * fn_80016250(M[25])));
    p = (M[34] * M[26]) + ((M[32] * M[24]) + (M[33] * M[25]));
    fz += ra;
    if (fn_80016250(p) > fz) {
        return 0;
    }
    return 1;
}

// wrapper: builds the half-extent box from p3 and p2 (fn_80010CE0 + scale 0.5) and tests it against the
// three axis vectors and the translation of trm (offsets 0x00, 0x10, 0x20, 0x80)
struct MTH_tt_TrMatrix;
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, float s);
long INT_BoxOBBox_Precise(MTH_tt_Vector3& a, MTH_tt_Vector3& b, MTH_tt_Vector3& c, MTH_tt_Vector3& d, MTH_tt_Vector3& e, MTH_tt_Vector3& f, MTH_tt_Vector3& g);
long INT_b_OBBoxOBBox_Precise(MTH_tt_Vector3* p0, MTH_tt_Vector3* p1, MTH_tt_Vector3* p2, MTH_tt_Vector3* p3, MTH_tt_TrMatrix* trm, MTH_tt_Matrix44* m1, MTH_tt_Matrix44* m2) {
    MTH_tt_Vector3 tmp;
    char* t = (char*)trm;
    fn_80010CE0(&tmp, p3, p2);
    fn_80015FD4(&tmp, &tmp, 0.5f);
    return INT_BoxOBBox_Precise(*p0, *p1, *(MTH_tt_Vector3*)t, *(MTH_tt_Vector3*)(t + 0x10), *(MTH_tt_Vector3*)(t + 0x20), tmp, *(MTH_tt_Vector3*)(t + 0x80));
}

// classifies p0 against the bevel planes through the midpoint M of p1..p2: 12 sign-combination tests, returned as bits
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, float s);
void MTH_Vec3AddEqual(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
long INT_Bevel2D(MTH_tt_Vector3* p0, MTH_tt_Vector3* p1, MTH_tt_Vector3* p2) {
    MTH_tt_Vector3 m;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    MTH_tt_Vector3 c;
    long r;

    fn_80010CE0(&m, p2, p1);
    fn_80015FD4(&m, &m, 0.5f);
    MTH_Vec3AddEqual(&m, p1);
    fn_80010CE0(&a, p0, &m);
    fn_80010CE0(&b, p2, &m);
    fn_80010CE0(&c, p1, &m);

    r = 0;
    if (a.x + a.y > b.x + b.y) r |= 0x1;
    if (a.x - a.y > b.x + b.y) r |= 0x2;
    if (-a.x + a.y > b.x + b.y) r |= 0x4;
    if (-a.x - a.y > b.x + b.y) r |= 0x8;
    if (a.x + a.z > b.x + b.z) r |= 0x10;
    if (a.x - a.z > b.x + b.z) r |= 0x20;
    if (-a.x + a.z > b.x + b.z) r |= 0x40;
    if (-a.x - a.z > b.x + b.z) r |= 0x80;
    if (a.y + a.z > b.y + b.z) r |= 0x100;
    if (a.y - a.z > b.y + b.z) r |= 0x200;
    if (-a.y + a.z > b.y + b.z) r |= 0x400;
    if (-a.y - a.z > b.y + b.z) r |= 0x800;
    return r;
}

void MTH_Vec3AddEqual(MTH_tt_Vector3* d, const MTH_tt_Vector3* s) {
    register MTH_tt_Vector3* _d = d;
    register const MTH_tt_Vector3* _s = s;
    asm {
        psq_l f3, 0(_d), 0, 0
        psq_l f1, 0(_s), 0, 0
        psq_l f2, 8(_d), 1, 0
        psq_l f0, 8(_s), 1, 0
        ps_add f1, f3, f1
        ps_add f0, f2, f0
        psq_st f1, 0(_d), 0, 0
        psq_st f0, 8(_d), 1, 0
    }
}

// 3D version of INT_Bevel2D: 8 sign combinations of the offset of p0 from the midpoint M of p1..p2 against b = p2 - M
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, float s);
void MTH_Vec3AddEqual(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
long INT_Bevel3D(MTH_tt_Vector3* p0, MTH_tt_Vector3* p1, MTH_tt_Vector3* p2) {
    MTH_tt_Vector3 m;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    MTH_tt_Vector3 c;
    long r;

    fn_80010CE0(&m, p2, p1);
    fn_80015FD4(&m, &m, 0.5f);
    MTH_Vec3AddEqual(&m, p1);
    fn_80010CE0(&a, p0, &m);
    fn_80010CE0(&b, p2, &m);
    fn_80010CE0(&c, p1, &m);

    r = 0;
    if (a.z + (a.x + a.y) > b.z + (b.x + b.y)) r |= 0x1;
    if ((a.x + a.y) - a.z > b.z + (b.x + b.y)) r |= 0x2;
    if (a.z + (a.x - a.y) > b.z + (b.x + b.y)) r |= 0x4;
    if ((a.x - a.y) - a.z > b.z + (b.x + b.y)) r |= 0x8;
    if (a.z + (-a.x + a.y) > b.z + (b.x + b.y)) r |= 0x10;
    if ((-a.x + a.y) - a.z > b.z + (b.x + b.y)) r |= 0x20;
    if (a.z + (-a.x - a.y) > b.z + (b.x + b.y)) r |= 0x40;
    if ((-a.x - a.y) - a.z > b.z + (b.x + b.y)) r |= 0x80;
    return r;
}

// point on the segment a..b at t, tested against the plane through (tmp, p, q); returns l & plane bits
long INT_FacePlane(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
long INT_CheckPoint(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, long l, MTH_tt_Vector3* p, MTH_tt_Vector3* q) {
    MTH_tt_Vector3 tmp;
    tmp.x = a->x + t * (b->x - a->x);
    tmp.y = a->y + t * (b->y - a->y);
    tmp.z = a->z + t * (b->z - a->z);
    return l & INT_FacePlane(&tmp, p, q);
}

// NOTE: defined after its caller INT_CheckPoint (the target calls it out of line)
long INT_FacePlane(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c) {
    long r = 0;
    if (a->x > c->x) r |= 1;
    if (a->x < b->x) r |= 2;
    if (a->y > c->y) r |= 4;
    if (a->y < b->y) r |= 8;
    if (a->z > c->z) r |= 0x10;
    if (a->z < b->z) r |= 0x20;
    return r;
}

// segment a..b against the box p..q: each set flag bit tests the segment at the parameter where it crosses one
// of the six box planes (x=q, x=p, y=q, y=p, z=q, z=p) with INT_CheckPoint; a hit returns 1
long INT_CheckPoint(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, long l, MTH_tt_Vector3* p, MTH_tt_Vector3* q);
long INT_CheckLine(MTH_tt_Vector3* a, MTH_tt_Vector3* b, long flags, MTH_tt_Vector3* p, MTH_tt_Vector3* q) {
    if (flags & 1) {
        if (!INT_CheckPoint(a, b, (-q->x + a->x) / (a->x - b->x), 0x3e, p, q)) {
            return 1;
        }
    }
    if (flags & 2) {
        if (!INT_CheckPoint(a, b, (-p->x + a->x) / (a->x - b->x), 0x3d, p, q)) {
            return 1;
        }
    }
    if (flags & 4) {
        if (!INT_CheckPoint(a, b, (-q->y + a->y) / (a->y - b->y), 0x3b, p, q)) {
            return 1;
        }
    }
    if (flags & 8) {
        if (!INT_CheckPoint(a, b, (-p->y + a->y) / (a->y - b->y), 0x37, p, q)) {
            return 1;
        }
    }
    if (flags & 0x10) {
        if (!INT_CheckPoint(a, b, (-q->z + a->z) / (a->z - b->z), 0x2f, p, q)) {
            return 1;
        }
    }
    if (flags & 0x20) {
        if (!INT_CheckPoint(a, b, (-p->z + a->z) / (a->z - b->z), 0x1f, p, q)) {
            return 1;
        }
    }
    return 0;
}

