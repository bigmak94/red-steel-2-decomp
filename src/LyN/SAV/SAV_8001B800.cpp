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
    // +0x1C. mutable: the GetDistFrom* queries reload the radius after storing their first float& output.
    // CodeWarrior assumes a store through a float& cannot change a non-mutable member of a const object (and
    // then merges the two loads); a mutable member reproduces the reload. Side effect: the compiler no longer
    // hoists the radius load above asm stores, so ToOOBox(BV_OOBox&) is written as an asm function (see there).
    mutable float radius;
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

// Branch-free max (fsel + frsp). Macros: an inline function using __fsel is not inlined.
#define MTH_M_f32_Max(a, b) ((float)__fsel((a) - (b), (a), (b)))

// out = m * center; a = d + dot(n, out) + r; b = d + dot - r.
void BV_Sphere::GetDistFromPlane(const MTH_tt_TrMatrix& m, const MTH_tt_Plane& pl, float& a, float& b) const {
    MTH_tt_Vector3 t;
    MTH_TrMatrixVertex3Transform(&t, &m, &center);
    float dist = pl.d + MTH_f32_Vec3DotProduct(&pl.n, &t);
    a = dist + radius;
    b = dist - radius;
}

// Max over the three axes of |m*center - c| - h, then a = max + r, b = max - r.
void BV_Sphere::GetDistFromAABox(const MTH_tt_TrMatrix& m, const MTH_tt_Vector3& c, const MTH_tt_Vector3& h,
                                 float& a, float& b) const {
    MTH_tt_Vector3 t14, t8;
    MTH_TrMatrixVertex3Transform(&t14, &m, &center);
    fn_80010CE0(&t8, &t14, &c);
    MTH_Vec3AbsEqual(&t8);
    fn_80010CE0(&t8, &t8, &h);
    float mx = MTH_M_f32_Max(t8.x, t8.y);
    mx = MTH_M_f32_Max(mx, t8.z);
    a = mx + radius;
    b = mx - radius;
}

// Projection on the three axes of an oriented box (rows 0-2 of o, translation in row 3).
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
    float mx = MTH_M_f32_Max(t8.x, t8.y);
    mx = MTH_M_f32_Max(mx, t8.z);
    a = mx + radius;
    b = mx - radius;
}

// Maximum over the planes of d + dot(n, m*center); a = max + r, b = max - r.
void BV_Sphere::GetDistFromConvex(const MTH_tt_TrMatrix& m, unsigned long nPlanes, const MTH_tt_Plane* planes,
                                  unsigned long nVerts, const MTH_tt_Vector3* verts, float& a, float& b) const {
    MTH_tt_Vector3 t;
    MTH_TrMatrixVertex3Transform(&t, &m, &center);
    float best = planes->d + MTH_f32_Vec3DotProduct(&planes->n, &t);
    planes++;
    while (--nPlanes != 0) {
        float dd = planes->d + MTH_f32_Vec3DotProduct(&planes->n, &t);
        if (dd > best) {
            best = dd;
        }
        planes++;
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

// out.center = center (paired-single copy); out.size = (radius, radius, radius).
// Written as an asm function: with the mutable radius the compiler no longer hoists the radius load above the
// copy's stores (the original, compiled from C with an asm copy block, has it first).
// No matrix is involved: the box is in the sphere's own space, its axes are those of the owner's transform.
#ifndef RS2_NATIVE
asm void BV_Sphere::ToOOBox(BV_OOBox& out) const {
    nofralloc
    lfs f1, 0x1c(r3)
    psq_l f3, 0x10(r3), 0, 0
    psq_l f0, 0x18(r3), 1, 0
    fmr f2, f1
    psq_st f3, 0x10(r4), 0, 0
    fmr f3, f1
    addi r3, r4, 0x1c
    psq_st f0, 0x18(r4), 1, 0
    b fn_80017540
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions (random data, also
// with output = input): identical.
void BV_Sphere::ToOOBox(BV_OOBox& out) const {
    float r = radius;
    out.center = center;
    fn_80017540(&out.size, r, r, r);
}
#endif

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

// LZO1X decoder (the reference lzo1x_d structure, no input/output bounds checks): literal runs (4-byte word
// copies then bytes), M1/M2/M3/M4 matches (word copies when length >= 6 and distance >= 4), trailing literals
// from the low 2 bits of ip[-2]. A zero M4 distance is the end marker; *outLen then receives the decoded size.
// The 16-bit distances are little-endian (lhbrx through a stack temporary). One variable (t) holds both the
// instruction byte and the lengths, as in the reference code.
void LZO1X_Decompress(unsigned char* in, unsigned long inLen, unsigned char* out, unsigned long* outLen) {
    unsigned char* op;
    unsigned char* ip;
    unsigned long t;
    unsigned char* m_pos;

    if (in == 0 || inLen == 0 || out == 0) {
        if (outLen != 0) {
            *outLen = 0;
        }
        return;
    }
    *outLen = 0;
    op = out;
    ip = in;
    if (*ip > 17) {
        t = *ip++ - 17;
        if (t < 4) {
            goto match_next;
        }
        do {
            *op++ = *ip++;
        } while (--t != 0);
        goto first_literal_run;
    }
    for (;;) {
        t = *ip++;
        if (t >= 16) {
            goto match;
        }
        if (t == 0) {
            while (*ip == 0) {
                t += 255;
                ip++;
            }
            t += 15 + *ip++;
        }
        *(unsigned long*)op = *(unsigned long*)ip;
        op += 4;
        ip += 4;
        if (--t != 0) {
            if (t >= 4) {
                do {
                    *(unsigned long*)op = *(unsigned long*)ip;
                    op += 4;
                    ip += 4;
                    t -= 4;
                } while (t >= 4);
                if (t == 0) {
                    goto first_literal_run;
                }
            }
            do {
                *op++ = *ip++;
            } while (--t != 0);
        }
    first_literal_run:
        t = *ip++;
        if (t >= 16) {
            goto match;
        }
        m_pos = op - 0x801;
        m_pos -= t >> 2;
        m_pos -= *ip++ << 2;
        *op++ = *m_pos++;
        *op++ = *m_pos++;
        *op++ = *m_pos;
        goto match_done;

        for (;;) {
        match:
            if (t >= 64) {
                m_pos = op - 1;
                m_pos -= (t >> 2) & 7;
                m_pos -= *ip++ << 3;
                t = (t >> 5) - 1;
                goto copy_match;
            } else if (t >= 32) {
                t &= 31;
                if (t == 0) {
                    while (*ip == 0) {
                        t += 255;
                        ip++;
                    }
                    t += 31 + *ip++;
                }
                m_pos = op - 1;
                m_pos -= lzo_le16(ip) >> 2;
                ip += 2;
            } else if (t >= 16) {
                m_pos = op;
                m_pos -= (t & 8) << 11;
                t &= 7;
                if (t == 0) {
                    while (*ip == 0) {
                        t += 255;
                        ip++;
                    }
                    t += 7 + *ip++;
                }
                m_pos -= lzo_le16(ip) >> 2;
                ip += 2;
                if (m_pos == op) {
                    goto eof_found;
                }
                m_pos -= 0x4000;
            } else {
                m_pos = op - 1;
                m_pos -= t >> 2;
                m_pos -= *ip++ << 2;
                *op++ = *m_pos++;
                *op++ = *m_pos;
                goto match_done;
            }
            if (t >= 6 && (op - m_pos) >= 4) {
                *(unsigned long*)op = *(unsigned long*)m_pos;
                op += 4;
                m_pos += 4;
                t -= 2;
                do {
                    *(unsigned long*)op = *(unsigned long*)m_pos;
                    op += 4;
                    m_pos += 4;
                    t -= 4;
                } while (t >= 4);
                if (t != 0) {
                    do {
                        *op++ = *m_pos++;
                    } while (--t != 0);
                }
            } else {
            copy_match:
                *op++ = *m_pos++;
                *op++ = *m_pos++;
                do {
                    *op++ = *m_pos++;
                } while (--t != 0);
            }
        match_done:
            t = ip[-2] & 3;
            if (t == 0) {
                break;
            }
        match_next:
            do {
                *op++ = *ip++;
            } while (--t != 0);
            t = *ip++;
        }
    }
eof_found:
    *outLen = op - out;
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
extern "C" void fn_8001C140(unsigned char* src, unsigned char* dst, unsigned long w, unsigned long h) {
    unsigned long n = (w * h) >> 1;
    if (n == 0) {
        return;
    }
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
// The second row is read as src[stride] (the compiler makes its own running pointer).
extern "C" void fn_8001C1D4(unsigned char* src, unsigned char* dst, unsigned long w, unsigned long h) {
    unsigned long k;
    unsigned long pairs = h >> 1;
    unsigned long stride = w * 3;
    if (pairs == 0) {
        return;
    }
    while (pairs-- != 0) {
        k = stride;
        while (k-- != 0) {
            *dst++ = (unsigned char)(((*src & 0xFC) >> 1) + ((src[stride] & 0xFC) >> 1));
            src++;
        }
        src += stride;
    }
}

// 24-bit -> 32-bit (alpha 0xFF), converted from the last pixel backwards.
void GDK_images_Convert24To32Bpp(unsigned char* dst, unsigned char* src, unsigned long w, unsigned long h) {
    unsigned long n = w * h;
    unsigned char* d = dst + n * 4;
    unsigned char* s = src + n * 3;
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
// Pixels are indexed as 3-byte records (the offset counter of the original); the row stride is written inline as w * 3.
struct GDK_Pix3 { unsigned char c[3]; };
extern "C" void fn_8001C29C(unsigned char* top, unsigned char* bottomBase, unsigned long w, unsigned long h) {
    unsigned long i;
    GDK_Pix3* bot = (GDK_Pix3*)(bottomBase + (h - 1) * (w * 3));
    GDK_Pix3* t = (GDK_Pix3*)top;
    while (bot > t) {
        for (i = 0; i < w; i++) {
            unsigned char x = bot[i].c[2];
            bot[i].c[2] = t[i].c[0];
            t[i].c[0] = x;
            x = bot[i].c[1];
            bot[i].c[1] = t[i].c[1];
            t[i].c[1] = x;
            x = bot[i].c[0];
            bot[i].c[0] = t[i].c[2];
            t[i].c[2] = x;
        }
        t = (GDK_Pix3*)((char*)t + (w * 3));
        bot = (GDK_Pix3*)((char*)bot - (w * 3));
    }
}

// Vertical flip of two 24-bit images (channels in place).
void GDK_images_Invert24YAndRB(unsigned char* top, unsigned char* bottomBase, unsigned long w, unsigned long h) {
    unsigned long i;
    GDK_Pix3* bot = (GDK_Pix3*)(bottomBase + (h - 1) * (w * 3));
    GDK_Pix3* t = (GDK_Pix3*)top;
    while (bot > t) {
        for (i = 0; i < w; i++) {
            unsigned char x = bot[i].c[2];
            bot[i].c[2] = t[i].c[2];
            t[i].c[2] = x;
            x = bot[i].c[1];
            bot[i].c[1] = t[i].c[1];
            t[i].c[1] = x;
            x = bot[i].c[0];
            bot[i].c[0] = t[i].c[0];
            t[i].c[0] = x;
        }
        t = (GDK_Pix3*)((char*)t + (w * 3));
        bot = (GDK_Pix3*)((char*)bot - (w * 3));
    }
}

// Horizontal flip of 24-bit rows (pixels swapped from the outside in), h rows.
// Note: the row base for the next pass is computed from the counter BEFORE it is incremented, so the first
// pass handles row 0, the second pass row 0 again (undoing it) and so on: the last row is never flipped and
// row 0 ends unflipped. Faithful to the original (the target computes a + i * stride, then i++).
extern "C" void fn_8001C38C(unsigned char* a, unsigned char* b, unsigned long w, unsigned long h) {
    unsigned long last = (w - 1) * 3;
    unsigned char* p8 = a;
    unsigned char* p9 = b;
    unsigned long i = 0;
    unsigned long y;
    for (y = 0; y < h; y++) {
        p9 += last;
        while (p8 < p9) {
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
        p8 = a + i * (w * 3);
        p9 = b + i * (w * 3);
        i++;
    }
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
