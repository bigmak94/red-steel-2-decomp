// Engine: BV_Sphere bounding-volume distance queries and conversions (0x8001B800-0x8001BD34), LZO1X_Decompress
// (0x8001BD34), and the GDK image helpers (0x8001C0B8-0x8001C440). Packet D0416.
// BV_Sphere (object): +0x10 center (MTH_tt_Vector3), +0x1C radius (float). Kind word at +0, vptr at +4 (not declared).
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;
struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };              // normal 0x00, d 0x0C
struct MTH_tt_HVecBox { MTH_tt_Vector3 c; MTH_tt_Vector3 h; };   // center + half extents
struct MTH_tt_Sphere { MTH_tt_Vector3 c; float r; };             // center 0x00, radius 0x0C
struct MTH_tt_Box { void Build(const MTH_tt_Vector3* c, const MTH_tt_Vector3* h); };   // size not needed here
struct BV_AABox { char pad[0x10]; MTH_tt_Vector3 center; MTH_tt_Vector3 ext; };        // ext at 0x1C
struct BV_OOBox { char pad[0x10]; MTH_tt_Vector3 center; MTH_tt_Vector3 size; };       // size at 0x1C
struct GDK_tt_images_Desc { void* f0; void* f4; };

class BV_Sphere {
public:
    char base[0x10];                 // kind word and vptr (see render_8021267C.cpp BV_BoundingVolume)
    MTH_tt_Vector3 center;           // +0x10
    float radius;                    // +0x1C
    void GetDistFromPlane(const MTH_tt_TrMatrix& m, const MTH_tt_Plane& pl, float& a, float& b) const;
    void GetDistFromAABox(const MTH_tt_TrMatrix& m, const MTH_tt_Vector3& c, const MTH_tt_Vector3& h, float& a, float& b) const;
    void GetDistFromOOBox(const MTH_tt_TrMatrix& m, const MTH_tt_Matrix44& o, const MTH_tt_Vector3& h, float& a, float& b) const;
    void GetDistFromConvex(const MTH_tt_TrMatrix& m, unsigned long nPlanes, const MTH_tt_Plane* planes,
                           unsigned long nVerts, const MTH_tt_Vector3* verts, float& a, float& b) const;
    void ToAASphere(const MTH_tt_TrMatrix& m, BV_Sphere& out) const;
    void ToAASphere(const MTH_tt_TrMatrix& m, MTH_tt_Sphere& out) const;
    void ToAABox(const MTH_tt_TrMatrix& m, BV_AABox& out) const;
    void ToAABox(const MTH_tt_TrMatrix& m, MTH_tt_Box& out) const;
    void ToAABox(const MTH_tt_TrMatrix& m, MTH_tt_HVecBox& out) const;
    void ToOOBox(BV_OOBox& out) const;
    void ToOOBox(MTH_tt_Box& out) const;
    void ToOOBox(MTH_tt_HVecBox& out) const;
};

void MTH_TrMatrixVertex3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AbsEqual(MTH_tt_Vector3* v);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" MTH_tt_Vector3* fn_80017540(void* v, float x, float y, float z);                          // v = (x, y, z)
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void fn_800403C4(void* heap, void* p);                                                    // heap free
extern unsigned char lbl_804A807C[];                                                                 // engine heap

// Branch-free min (fsel + frsp). Macros: an inline function using __fsel is not inlined.
#define MTH_M_f32_Max(a, b) ((float)__fsel((a) - (b), (a), (b)))

// out = m * center; a = d + dot(n, out) + r; b = d + dot - r.
// NONMATCHING: 89% registers/scheduling differ, logic verified
void BV_Sphere::GetDistFromPlane(const MTH_tt_TrMatrix& m, const MTH_tt_Plane& pl, float& a, float& b) const {
    MTH_tt_Vector3 t;
    MTH_TrMatrixVertex3Transform(&t, &m, &center);
    float dist = pl.d + MTH_f32_Vec3DotProduct(&pl.n, &t);
    a = dist + radius;
    b = dist - radius;
}

// Max over the three axes of |m*center - c| - h, then a = max + r, b = max - r.
// NONMATCHING: 92% register allocation differs, logic verified
void BV_Sphere::GetDistFromAABox(const MTH_tt_TrMatrix& m, const MTH_tt_Vector3& c, const MTH_tt_Vector3& h,
                                 float& a, float& b) const {
    MTH_tt_Vector3 t14, t8;
    MTH_TrMatrixVertex3Transform(&t14, &m, &center);
    fn_80010CE0(&t8, &t14, &c);
    MTH_Vec3AbsEqual(&t8);
    fn_80010CE0(&t8, &t8, &h);
    float mx = MTH_M_f32_Max(MTH_M_f32_Max(t8.x, t8.y), t8.z);
    a = mx + radius;
    b = mx - radius;
}

// Projection on the three axes of an oriented box (rows 0-2 of o, translation in row 3).
// NONMATCHING: 94% register allocation differs, logic verified
void BV_Sphere::GetDistFromOOBox(const MTH_tt_TrMatrix& m, const MTH_tt_Matrix44& o, const MTH_tt_Vector3& h,
                                 float& a, float& b) const {
    MTH_tt_Vector3 t20, t14, t8;
    MTH_TrMatrixVertex3Transform(&t20, &m, &center);
    fn_80010CE0(&t14, &t20, (const MTH_tt_Vector3*)o.m[3]);
    t8.x = MTH_f32_Vec3DotProduct(&t14, (const MTH_tt_Vector3*)o.m[0]);
    t8.y = MTH_f32_Vec3DotProduct(&t14, (const MTH_tt_Vector3*)o.m[1]);
    t8.z = MTH_f32_Vec3DotProduct(&t14, (const MTH_tt_Vector3*)o.m[2]);
    MTH_Vec3AbsEqual(&t8);
    fn_80010CE0(&t8, &t8, &h);
    float mx = MTH_M_f32_Max(MTH_M_f32_Max(t8.x, t8.y), t8.z);
    a = mx + radius;
    b = mx - radius;
}

// Maximum over the planes of d + dot(n, m*center); a = max + r, b = max - r.
// NONMATCHING: 92% loop/register layout differs, logic verified
void BV_Sphere::GetDistFromConvex(const MTH_tt_TrMatrix& m, unsigned long nPlanes, const MTH_tt_Plane* planes,
                                  unsigned long nVerts, const MTH_tt_Vector3* verts, float& a, float& b) const {
    MTH_tt_Vector3 t;
    MTH_TrMatrixVertex3Transform(&t, &m, &center);
    float best = planes[0].d + MTH_f32_Vec3DotProduct(&planes[0].n, &t);
    const MTH_tt_Plane* p = planes + 1;
    unsigned long cnt = nPlanes;
    while (--cnt != 0) {
        float dd = p->d + MTH_f32_Vec3DotProduct(&p->n, &t);
        if (dd > best) {
            best = dd;
        }
        p++;
    }
    a = best + radius;
    b = best - radius;
}

void BV_Sphere::ToAASphere(const MTH_tt_TrMatrix& m, BV_Sphere& out) const {
    MTH_TrMatrixVertex3Transform(&out.center, &m, &center);
    out.radius = radius;
}

void BV_Sphere::ToAASphere(const MTH_tt_TrMatrix& m, MTH_tt_Sphere& out) const {
    MTH_TrMatrixVertex3Transform(&out.c, &m, &center);
    out.r = radius;
}

void BV_Sphere::ToAABox(const MTH_tt_TrMatrix& m, BV_AABox& out) const {
    MTH_TrMatrixVertex3Transform(&out.center, &m, &center);
    fn_80017540(&out.ext, radius, radius, radius);
}

void BV_Sphere::ToAABox(const MTH_tt_TrMatrix& m, MTH_tt_Box& out) const {
    MTH_TrMatrixVertex3Transform((MTH_tt_Vector3*)&out, &m, &center);
    MTH_tt_Vector3 h;
    fn_80017540(&h, radius, radius, radius);
    out.Build((const MTH_tt_Vector3*)&out, &h);
}

void BV_Sphere::ToAABox(const MTH_tt_TrMatrix& m, MTH_tt_HVecBox& out) const {
    MTH_TrMatrixVertex3Transform(&out.c, &m, &center);
    fn_80017540(&out.h, radius, radius, radius);
}

void BV_Sphere::ToOOBox(BV_OOBox& out) const {
    register const MTH_tt_Vector3* _s = &center;
    register MTH_tt_Vector3* _d = &out.center;
    asm {
        psq_l f3, 0(_s), 0, 0
        psq_l f0, 8(_s), 1, 0
        psq_st f3, 0(_d), 0, 0
        psq_st f0, 8(_d), 1, 0
    }
    fn_80017540(&out.size, radius, radius, radius);
}

void BV_Sphere::ToOOBox(MTH_tt_Box& out) const {
    MTH_tt_Vector3 h;
    float r = radius;
    fn_80017540(&h, r, r, r);
    out.Build(&center, &h);
}

void BV_Sphere::ToOOBox(MTH_tt_HVecBox& out) const {
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.c, &center);
    fn_80017540(&out.h, radius, radius, radius);
}

// Little-endian 16-bit read (lhz + sth + lhbrx in the target).
static inline unsigned short lzo_le16(const unsigned char* p) {
    unsigned short v = *(const unsigned short*)p;
    return __lhbrx(&v, 0);
}

// LZO1X decoder (no bounds checks), written block by block from the asm: literal runs, M1-M4 matches,
// the 4-byte word copies for literal runs and for long matches (when the distance is >= 4), and the
// trailing literals (low 2 bits of the previous instruction byte). A zero M4 distance is the end marker,
// then *outLen receives the decoded size.
// NONMATCHING: 86% block logic verified; register allocation, the M4 end-check layout and the M2 shifts differ
void LZO1X_Decompress(unsigned char* in, unsigned long inLen, unsigned char* out, unsigned long* outLen) {
    unsigned char* ip;
    unsigned char* op;
    unsigned char* m;
    unsigned long t;
    unsigned long n;
    unsigned short d;

    if (in == 0 || inLen == 0 || out == 0) {
        if (outLen != 0) {
            *outLen = 0;
        }
        return;
    }
    *outLen = 0;
    ip = in;
    op = out;
    t = *ip;
    if (t > 17) {
        ip++;
        t -= 17;
        if (t < 4) {
            goto L_literal_run;
        }
        do {
            *op++ = *ip++;
        } while (--t != 0);
        goto L_after_literal;
    }

L_top:
    t = *ip++;
    if (t >= 16) {
        goto L_match;
    }
    if (t == 0) {
        while (*ip == 0) {
            t += 255;
            ip++;
        }
        t += *ip++ + 15;
    }
    // literal run of t + 3 bytes: first word copied unconditionally (t >= 1 so t + 3 >= 4)
    n = t - 1;
    *(unsigned long*)op = *(unsigned long*)ip;
    op += 4;
    ip += 4;
    if (n == 0) {
        goto L_after_literal;
    }
    if (n >= 4) {
        do {
            n -= 4;
            *(unsigned long*)op = *(unsigned long*)ip;
            op += 4;
            ip += 4;
        } while (n >= 4);
    }
    if (n == 0) {
        goto L_after_literal;
    }
    do {
        n--;
        *op++ = *ip++;
    } while (n != 0);

L_after_literal:
    t = *ip++;
    if (t >= 16) {
        goto L_match;
    }
    // M1 after a literal run: 3 bytes, distance without the 0x800 bias
    m = op - 0x801 - (t >> 2) - (*ip << 2);
    ip++;
    op[0] = m[0];
    op[1] = m[1];
    op[2] = m[2];
    op += 3;
    goto L_trailing;

L_literal_run:
    // n literal bytes, then the next byte is a match code
    n = t;
    goto L_copy_literals;

L_match:
    if (t < 0x40) {
        goto L_lt40;
    }
    // M2: short distance, length (t >> 5) + 1
    m = op - 1 - ((t >> 2) & 7) - (*ip << 3);
    n = (t >> 5) - 1;
    ip++;
    goto L_copy2;

L_lt40:
    if (t < 0x20) {
        goto L_lt20;
    }
    // M3: long distance, length (t & 0x1F) + 2 (extended when zero)
    n = t & 0x1F;
    if (n == 0) {
        while (*ip == 0) {
            n += 255;
            ip++;
        }
        n += *ip++ + 0x1F;
    }
    d = lzo_le16(ip);
    ip += 2;
    m = op - 1 - (d >> 2);
    goto L_copy_w;

L_lt20:
    if (t < 0x10) {
        goto L_m1_short;
    }
    // M4: distance up to 0xBFFF, end-of-stream marker when the distance is zero
    n = t & 7;
    if (n == 0) {
        while (*ip == 0) {
            n += 255;
            ip++;
        }
        n += *ip++ + 7;
    }
    d = lzo_le16(ip);
    ip += 2;
    {
        unsigned char* pos = op - ((t & 8) << 11) - (d >> 2);
        if (pos == op) {
            *outLen = (unsigned long)(op - out);
            return;
        }
        m = pos - 0x4000;
    }
    goto L_copy_w;

L_m1_short:
    // M1 after a 1-3 literal run: 2 bytes, distance without the 0x800 bias
    m = op - 1 - (t >> 2) - (*ip << 2);
    ip++;
    op[0] = m[0];
    op[1] = m[1];
    op += 2;
    goto L_trailing;

L_copy_w:
    if (n < 6) {
        goto L_copy2;
    }
    if ((long)(op - m) < 4) {
        goto L_copy2;
    }
    *(unsigned long*)op = *(unsigned long*)m;
    op += 4;
    m += 4;
    n -= 2;
    do {
        n -= 4;
        *(unsigned long*)op = *(unsigned long*)m;
        op += 4;
        m += 4;
    } while (n >= 4);
    if (n == 0) {
        goto L_trailing;
    }
    do {
        n--;
        *op++ = *m++;
    } while (n != 0);
    goto L_trailing;

L_copy2:
    // two bytes, then n more (length n + 2)
    op[0] = m[0];
    op[1] = m[1];
    m += 2;
    op += 2;
    do {
        n--;
        *op++ = *m++;
    } while (n != 0);
    goto L_trailing;

L_trailing:
    n = ip[-2] & 3;
    if (n == 0) {
        goto L_top;
    }
L_copy_literals:
    // n literal bytes, then t = next byte and the match code it starts
    do {
        *op++ = *ip++;
    } while (--n != 0);
    t = *ip++;
    goto L_match;
}

// Frees the two buffers of a GDK image descriptor and clears them.
void GDK_images_FreeDesc(GDK_tt_images_Desc* desc) {
    fn_800403C4(lbl_804A807C, desc->f4);
    fn_800403C4(lbl_804A807C, desc->f0);
    desc->f4 = 0;
    desc->f0 = 0;
}

// 1 byte -> 3 bytes (gray to RGB), one source byte per pixel. The volatile source reads keep the
// target's per-store reloads (without them the compiler CSEs the three loads).
extern "C" void fn_8001C108(unsigned char* dst, const unsigned char* src, unsigned long w, unsigned long h) {
    unsigned long n = w * h;
    while (n != 0) {
        dst[0] = *(volatile const unsigned char*)src;
        dst[1] = *(volatile const unsigned char*)src;
        dst[2] = *(volatile const unsigned char*)src;
        src++;
        dst += 3;
        n--;
    }
}

// 2x2 box average of 24-bit pixels (channel values masked to 0xFC and halved), half the pixel count.
// NONMATCHING: 92% register allocation differs
extern "C" void fn_8001C140(unsigned char* src, unsigned char* dst, unsigned long w, unsigned long h) {
    unsigned long n = (w * h) >> 1;
    while (n != 0) {
        dst[0] = (unsigned char)(((src[0] & 0xFC) >> 1) + ((src[3] & 0xFC) >> 1));
        dst[1] = (unsigned char)(((src[1] & 0xFC) >> 1) + ((src[4] & 0xFC) >> 1));
        dst[2] = (unsigned char)(((src[2] & 0xFC) >> 1) + ((src[5] & 0xFC) >> 1));
        src += 6;
        dst += 3;
        n--;
    }
}

// Vertical 2-row average of 24-bit pixels into one output row, stepping two source rows at a time.
// NONMATCHING: 95% register allocation differs, logic verified
extern "C" void fn_8001C1D4(unsigned char* src, unsigned char* dst, unsigned long w, unsigned long h) {
    unsigned long pairs = h >> 1;
    unsigned long stride = w * 3;
    if (pairs == 0) {
        return;
    }
    while (pairs-- != 0) {
        unsigned char* row1 = src + stride;
        unsigned long k = stride;
        while (k != 0) {
            *dst++ = (unsigned char)(((*src & 0xFC) >> 1) + ((*row1 & 0xFC) >> 1));
            src++;
            row1++;
            k--;
        }
        src += stride;
    }
}

// 24-bit -> 32-bit (alpha 0xFF), converted from the last pixel backwards.
void GDK_images_Convert24To32Bpp(unsigned char* dst, unsigned char* src, unsigned long w, unsigned long h) {
    unsigned long n = w * h;
    unsigned char* s = src + n * 3;
    unsigned char* d = dst + n * 4;
    while (n != 0) {
        s -= 3;
        d -= 4;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = 0xFF;
        n--;
    }
}

// Vertical flip of two 24-bit images, swapping the first and last channel of each pixel.
// NONMATCHING: 95% register allocation differs, logic verified
extern "C" void fn_8001C29C(unsigned char* top, unsigned char* bottomBase, unsigned long w, unsigned long h) {
    unsigned long off;
    unsigned long i;
    unsigned long stride = w * 3;
    unsigned char* bot = bottomBase + (h - 1) * stride;
    unsigned char* t = top;
    while ((unsigned long)t < (unsigned long)bot) {
        off = 0;
        for (i = 0; i < w; i++) {
            unsigned char x = bot[off + 2];
            bot[off + 2] = t[off + 0];
            t[off + 0] = x;
            x = bot[off + 1];
            bot[off + 1] = t[off + 1];
            t[off + 1] = x;
            x = bot[off + 0];
            bot[off + 0] = t[off + 2];
            t[off + 2] = x;
            off += 3;
        }
        t += stride;
        bot -= stride;
    }
}

// Vertical flip of two 24-bit images (channels in place).
// NONMATCHING: 95% register allocation differs, logic verified
void GDK_images_Invert24YAndRB(unsigned char* top, unsigned char* bottomBase, unsigned long w, unsigned long h) {
    unsigned long off;
    unsigned long stride = w * 3;
    unsigned char* bot = bottomBase + (h - 1) * stride;
    unsigned char* t = top;
    while ((unsigned long)t < (unsigned long)bot) {
        unsigned long i;
        off = 0;
        for (i = 0; i < w; i++) {
            unsigned char x = bot[off + 2];
            bot[off + 2] = t[off + 2];
            t[off + 2] = x;
            x = bot[off + 1];
            bot[off + 1] = t[off + 1];
            t[off + 1] = x;
            x = bot[off + 0];
            bot[off + 0] = t[off + 0];
            t[off + 0] = x;
            off += 3;
        }
        t += stride;
        bot -= stride;
    }
}

// Horizontal flip between two 24-bit rows (swap pixels from the outside in), row by row.
// Row base = a/b + row * stride, computed at the end of each row.
// NONMATCHING: 77% register allocation and compare order differ, logic verified
extern "C" void fn_8001C38C(unsigned char* a, unsigned char* b, unsigned long w, unsigned long h) {
    unsigned char* pa = a;
    unsigned char* pb = b;
    unsigned long last = (w - 1) * 3;
    unsigned long stride = w * 3;
    unsigned long i = 0;
    unsigned long cnt = h;
    if (h == 0) {
        return;
    }
    do {
        unsigned char* p8 = pa;
        unsigned char* p9 = pb + last;
        while ((unsigned long)p9 > (unsigned long)p8) {
            unsigned char x = p9[0];
            p9[0] = p8[0];
            p8[0] = x;
            x = p9[1];
            p9[1] = p8[1];
            p8[1] = x;
            x = p9[2];
            p9[2] = p8[2];
            p8[2] = x;
            p9 -= 3;
            p8 += 3;
        }
        pa = a + i * stride;
        pb = b + i * stride;
        i++;
    } while (--cnt != 0);
}

// Channel 0 and 2 exchange between two 24-bit buffers, w*h pixels.
extern "C" void fn_8001C410(unsigned char* a, unsigned char* b, unsigned long w, unsigned long h) {
    unsigned long n = w * h;
    while (n != 0) {
        unsigned char x = b[0];
        b[0] = a[2];
        b += 3;
        a[2] = x;
        a += 3;
        n--;
    }
}
