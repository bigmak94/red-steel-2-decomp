// TOO (tools): libsquish DXT1 colour compression routines at 0x80012F04-0x80014670 (packet D0206).
#include "LyN/lyn.h"

// These are libsquish (DXT compressor) routines: Vec4 helpers of simd_float.h (Min 0x80012F04, Max 0x80012F84,
// Truncate 0x80013004, CompareAnyLessThan 0x80013118, GetVec3 0x80013168), ClusterFit::Compress4
// (0x80013184), colourblock.cpp (FloatToInt, FloatTo565, WriteColourBlock/3/4, Unpack565, DecompressColour),
// ColourFit ctor/Compress, the ColourSet ctor (0x80013F88) and RemapIndices, and maths.cpp
// (ComputeWeightedCovariance, GetMultiplicity1Evector).

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float a, float b, float c) { x = a; y = b; z = c; }
};

// Vec4 of simd_float.h; its out-of-line members are unnamed functions of the neighbouring file
struct Vec4;
extern "C" Vec4* fn_800123A4(Vec4* self, const Vec4* v);                       // operator=
extern "C" void fn_8001268C(Vec4* self, const Vec4* v);                        // Vec4(const Vec4&)
extern "C" Vec4* fn_800126B0(Vec4* self, const Vec4* v);                       // operator+=

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4& v) { fn_8001268C(this, &v); }
    Vec4& operator=(const Vec4& v) { fn_800123A4(this, &v); return *this; }
    Vec4& operator+=(const Vec4& v) { return *fn_800126B0(this, &v); }
};

// fn_8001237C / fn_80012390 take the result pointer explicitly (see TOO_80011680.cpp). The by-value form is the same code
// on PowerPC, but other ABIs return Vec4 differently (registers, or x8 on ARM64).
#ifdef RS2_NATIVE
extern "C" Vec4* fn_8001237C(Vec4* self, float s);                             // Vec4(float)
extern "C" Vec4* fn_80012390(Vec4* self, float x, float y, float z, float w);   // Vec4(x, y, z, w)
inline Vec4 VEC4_SPLAT(float s) { Vec4 r; fn_8001237C(&r, s); return r; }
inline Vec4 VEC4_SET(float x, float y, float z, float w) { Vec4 r; fn_80012390(&r, x, y, z, w); return r; }
#else
extern "C" Vec4 fn_8001237C(float s);                                          // Vec4(float)
extern "C" Vec4 fn_80012390(float x, float y, float z, float w);                // Vec4(x, y, z, w)
#define VEC4_SPLAT fn_8001237C
#define VEC4_SET fn_80012390
#endif
extern "C" Vec4 fn_80012604(const Vec4& a, const Vec4& b);                     // operator*
extern "C" Vec4 fn_80012DF8(const Vec4& a, const Vec4& b);                     // operator-
extern "C" Vec4 fn_80012E80(const Vec4& v);                                    // Reciprocal

inline Vec4 SplatX(const Vec4& v) { return VEC4_SPLAT(v.x); }
inline Vec4 SplatY(const Vec4& v) { return VEC4_SPLAT(v.y); }
inline Vec4 SplatZ(const Vec4& v) { return VEC4_SPLAT(v.z); }
inline Vec4 SplatW(const Vec4& v) { return VEC4_SPLAT(v.w); }
inline Vec4 operator*(const Vec4& a, const Vec4& b) { return fn_80012604(a, b); }
inline Vec4 operator-(const Vec4& a, const Vec4& b) { return fn_80012DF8(a, b); }
inline Vec4 operator+(const Vec4& a, const Vec4& b) { Vec4 copy(a); return copy += b; }
// a * b + c: the product temporary and the operator+ copy are both locals of the (forced) inline expansion, the copy
// declared after the product (it gets the higher stack slot, like the original's pair per call site)
inline __attribute__((always_inline)) Vec4 MultiplyAdd(const Vec4& a, const Vec4& b, const Vec4& c) {
    Vec4 prod = fn_80012604(a, b);
    Vec4 copy;
    fn_8001268C(&copy, &prod);
    return *fn_800126B0(&copy, &c);
}
inline Vec4 NegativeMultiplySubtract(const Vec4& a, const Vec4& b, const Vec4& c) { return fn_80012DF8(c, fn_80012604(a, b)); }

extern "C" double floor(double);
extern "C" double ceil(double);
extern "C" double sqrt(double);

// ColourSet: unique colours of a 4x4 block, their weights and the pixel -> colour remap
struct ColourSet {
    long m_count;               // 0x00
    Vec3 m_points[16];          // 0x04
    float m_weights[16];        // 0xC4
    long m_remap[16];           // 0x104 (-1 = pixel not used)
    bool m_transparent;         // 0x144
};

// ColourFit: vtable slot 0 at 0x08 (ComputeEndPoints), slot 1 at 0x0C (Compress4), slot 2 Compress3
struct TOO_Node {
    virtual void vfn0();
    virtual void vfn1(long arg);
    void* obj4;                 // 0x04
    unsigned long flags8;       // 0x08
};

struct TOO_Obj { char pad[0x144]; unsigned char b144; };

// ClusterFit (ColourFit base 0x00-0x0C)
struct ClusterFit {
    void* vtbl;                         // 0x00
    ColourSet* m_colours;               // 0x04
    long m_flags;                       // 0x08
    long m_iterationCount;              // 0x0C
    Vec3 m_principle;                   // 0x10
    unsigned char m_order[16 * 8];      // 0x1C
    Vec4 m_points_weights[16];          // 0x9C
    Vec4 m_xsum_wsum;                   // 0x19C
    Vec4 m_metric;                      // 0x1AC
    Vec4 m_besterror;                   // 0x1BC
};

extern "C" Vec4 fn_80012F04(const Vec4& a0, const Vec4& b0) {
    const Vec4* a = &a0;
    const Vec4* b = &b0;
    const float* pw = (b->w < a->w) ? &b->w : &a->w;
    const float* pz = (b->z < a->z) ? &b->z : &a->z;
    const float* py = (b->y < a->y) ? &b->y : &a->y;
    const float* px = (b->x < a->x) ? &b->x : &a->x;
    return VEC4_SET(*px, *py, *pz, *pw);
}

extern "C" Vec4 fn_80012F84(const Vec4& a0, const Vec4& b0) {
    const Vec4* a = &a0;
    const Vec4* b = &b0;
    const float* pw = (a->w < b->w) ? &b->w : &a->w;
    const float* pz = (a->z < b->z) ? &b->z : &a->z;
    const float* py = (a->y < b->y) ? &b->y : &a->y;
    const float* px = (a->x < b->x) ? &b->x : &a->x;
    return VEC4_SET(*px, *py, *pz, *pw);
}

extern "C" Vec4 fn_80013004(const Vec4& v0) {
    const Vec4* v = &v0;
    float w = (v->w > 0.0f) ? (float)floor(v->w) : (float)ceil(v->w);
    float z = (v->z > 0.0f) ? (float)floor(v->z) : (float)ceil(v->z);
    float y = (v->y > 0.0f) ? (float)floor(v->y) : (float)ceil(v->y);
    float x = (v->x > 0.0f) ? (float)floor(v->x) : (float)ceil(v->x);
    return VEC4_SET(x, y, z, w);
}

extern "C" long fn_80013118(const Vec4& a0, const Vec4& b0) {
    const Vec4* a = &a0;
    const Vec4* b = &b0;
    long r = 0;
    if (a->x < b->x || a->y < b->y || a->z < b->z || a->w < b->w) r = 1;
    return r;
}

// Vec4::GetVec3
extern "C" void fn_80013168(Vec3* out, const Vec4& v) {
    float x, y, z;
    z = v.z;
    y = v.y;
    x = v.x;
    out->x = x;
    out->y = y;
    out->z = z;
}

extern "C" long fn_800123C8(ClusterFit* self, const Vec3& axis, long iteration);   // ConstructOrdering
extern "C" void fn_80013BF8(const Vec3& start, const Vec3& end, const unsigned char* indices, unsigned char* block);
extern "C" void fn_8001423C(ColourSet* e, const unsigned char* remap, unsigned char* out);

inline Vec3 GetVec3(const Vec4& v) { Vec3 r; fn_80013168(&r, v); return r; }

// ClusterFit::Compress4(void* block): iterated cluster fit with four colours
extern "C" void fn_80013184(ClusterFit* self, void* block) {
    long const count = self->m_colours->m_count;
    Vec4 const two = VEC4_SPLAT(2.0f);
    Vec4 const one = VEC4_SPLAT(1.0f);
    Vec4 const onethird_onethird2 = VEC4_SET(1.0f / 3.0f, 1.0f / 3.0f, 1.0f / 3.0f, 1.0f / 9.0f);
    Vec4 const twothirds_twothirds2 = VEC4_SET(2.0f / 3.0f, 2.0f / 3.0f, 2.0f / 3.0f, 4.0f / 9.0f);
    Vec4 const twonineths = VEC4_SPLAT(2.0f / 9.0f);
    Vec4 const zero = VEC4_SPLAT(0.0f);
    Vec4 const half = VEC4_SPLAT(0.5f);
    Vec4 const grid = VEC4_SET(31.0f, 63.0f, 31.0f, 0.0f);
    Vec4 const gridrcp = VEC4_SET(1.0f / 31.0f, 1.0f / 63.0f, 1.0f / 31.0f, 0.0f);

    fn_800123C8(self, self->m_principle, 0);

    Vec4 beststart = VEC4_SPLAT(0.0f);
    Vec4 bestend = VEC4_SPLAT(0.0f);
    Vec4 besterror = self->m_besterror;
    unsigned char bestindices[16];
    long bestiteration = 0;
    long besti = 0, bestj = 0, bestk = 0;

    for (long iterationIndex = 0;;) {
        Vec4 part0 = VEC4_SPLAT(0.0f);
        for (long i = 0; i < count; ++i) {
            Vec4 part1 = VEC4_SPLAT(0.0f);
            for (long j = i;;) {
                Vec4 part2 = (j == 0) ? self->m_points_weights[0] : *((Vec4* (*)(Vec4*, float))fn_8001237C)(&Vec4(), 0.0f);   // Vec4(0.0f) constructor: the result pointer is the ternary value
                long kmin = (j == 0) ? 1 : j;
                for (long k = kmin;;) {
                    Vec4 part3 = self->m_xsum_wsum - part2 - part1 - part0;

                    Vec4 const alphax_sum = MultiplyAdd(part2, onethird_onethird2, MultiplyAdd(part1, twothirds_twothirds2, part0));
                    Vec4 const alpha2_sum = SplatW(alphax_sum);

                    Vec4 const betax_sum = MultiplyAdd(part1, onethird_onethird2, MultiplyAdd(part2, twothirds_twothirds2, part3));
                    Vec4 const beta2_sum = SplatW(betax_sum);

                    Vec4 const alphabeta_sum = twonineths * SplatW(part1 + part2);

                    Vec4 factor = fn_80012E80(NegativeMultiplySubtract(alphabeta_sum, alphabeta_sum, alpha2_sum * beta2_sum));
                    Vec4 a = NegativeMultiplySubtract(betax_sum, alphabeta_sum, alphax_sum * beta2_sum) * factor;
                    Vec4 b = NegativeMultiplySubtract(alphax_sum, alphabeta_sum, betax_sum * alpha2_sum) * factor;

                    a = fn_80012F04(one, fn_80012F84(zero, a));
                    b = fn_80012F04(one, fn_80012F84(zero, b));
                    a = fn_80013004(MultiplyAdd(grid, a, half)) * gridrcp;
                    b = fn_80013004(MultiplyAdd(grid, b, half)) * gridrcp;

                    Vec4 e1 = MultiplyAdd(a * a, alpha2_sum, b * b * beta2_sum);
                    Vec4 e2 = NegativeMultiplySubtract(a, alphax_sum, a * b * alphabeta_sum);
                    Vec4 e3 = NegativeMultiplySubtract(b, betax_sum, e2);
                    Vec4 e4 = MultiplyAdd(two, e3, e1);

                    Vec4 e5 = e4 * self->m_metric;
                    Vec4 error = SplatX(e5) + SplatY(e5) + SplatZ(e5);

                    if (fn_80013118(error, besterror)) {
                        beststart = a;
                        bestend = b;
                        besterror = error;
                        besti = i;
                        bestj = j;
                        bestk = k;
                        bestiteration = iterationIndex;
                    }

                    if (k == count) break;
                    part2 += self->m_points_weights[k];
                    ++k;
                }
                if (j == count) break;
                part1 += self->m_points_weights[j];
                ++j;
            }
            part0 += self->m_points_weights[i];
        }

        if (bestiteration != iterationIndex) break;
        ++iterationIndex;
        if (iterationIndex == self->m_iterationCount) break;
        Vec3 axis;
        fn_80013168(&axis, bestend - beststart);
        if (!fn_800123C8(self, axis, iterationIndex)) break;
    }

    if (fn_80013118(besterror, self->m_besterror)) {
        unsigned char const* order = (unsigned char*)self->m_order + 16 * bestiteration;
        unsigned char unordered[16];
        for (long m = 0; m < besti; ++m) unordered[order[m]] = 0;
        for (long m = besti; m < bestj; ++m) unordered[order[m]] = 2;
        for (long m = bestj; m < bestk; ++m) unordered[order[m]] = 3;
        for (long m = bestk; m < count; ++m) unordered[order[m]] = 1;
        fn_8001423C(self->m_colours, unordered, bestindices);
        fn_80013BF8(GetVec3(beststart), GetVec3(bestend), bestindices, (unsigned char*)block);
        self->m_besterror = besterror;
    }
}

// clamp(round(v), 0, max)
extern "C" long fn_800139B4(long max, float v) {
    long i = (long)(0.5f + v);
    if (i < 0) i = 0;
    else if (i > max) i = max;
    return i;
}

// RGB565-style pack of a colour in [0,1]
extern float lbl_8054F18C;   // 31.0f
extern float lbl_8054F190;   // 63.0f

extern "C" long fn_800139F4(const Vec3& c) {
    float x = c.x;
    long r = fn_800139B4(31, 31.0f * x);
    float y = c.y;
    long g = fn_800139B4(63, 63.0f * y);
    float z = c.z;
    long b = fn_800139B4(31, 31.0f * z);
    return (r << 11) | (g << 5) | b;
}

// write a DXT1 block: two 16-bit colours, 16 two-bit indices (one byte per row of 4)
extern "C" void fn_80013A78(long c0, long c1, const unsigned char* src, unsigned char* dst) {
    unsigned char* bytes = dst;
    bytes[0] = (unsigned char)(c0 & 0xff);
    bytes[1] = (unsigned char)(c0 >> 8);
    bytes[2] = (unsigned char)(c1 & 0xff);
    bytes[3] = (unsigned char)(c1 >> 8);
    for (long i = 0; i < 4; i++) {
        const unsigned char* ind = src + 4 * i;
        bytes[4 + i] = (unsigned char)(ind[0] | (ind[1] << 2) | (ind[2] << 4) | (ind[3] << 6));
    }
}

extern "C" void fn_80013BE4(long* a, long* b);

extern "C" void fn_80013AF8(const Vec3& c0, const Vec3& c1, const unsigned char* src, unsigned char* dst) {
    long p0 = fn_800139F4(c0);
    long p1 = fn_800139F4(c1);
    unsigned char tmp[16];
    if (p0 <= p1) {
        for (long i = 0; i < 16; i++) tmp[i] = src[i];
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

extern "C" void fn_80013BF8(const Vec3& c0, const Vec3& c1, const unsigned char* src, unsigned char* dst) {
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

// fn_80013BE4 is called out of line by fn_80013AF8/fn_80013BF8: defined after them (out of address order)
extern "C" void fn_80013BE4(long* a, long* b) {
    long t = *a;
    *a = *b;
    *b = t;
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
        unsigned char* ind = idx + 4 * i;
        unsigned char packed = src[4 + i];
        ind[0] = packed & 0x3;
        ind[1] = (packed >> 2) & 0x3;
        ind[2] = (packed >> 4) & 0x3;
        ind[3] = (packed >> 6) & 0x3;
    }
    for (long p = 0; p < 16; p++) {
        unsigned char offset = 4 * idx[p];
        for (long c = 0; c < 4; c++) out[4 * p + c] = pal[offset + c];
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

// ColourSet::ColourSet(u8 const* rgba, int mask, int flags): flags bit0 = kDxt1 (1-bit alpha),
// bit7 = kWeightColourByAlpha
extern "C" ColourSet* fn_80013F88(ColourSet* self, const unsigned char* rgba, long mask, long flags) {
    self->m_count = 0;
    self->m_transparent = false;
    bool isDxt1 = (flags & 1) != 0;
    bool weightByAlpha = (flags & 0x80) != 0;
    for (long i = 0; i < 16; ++i) {
        long bit = 1 << i;
        if ((mask & bit) == 0) {
            self->m_remap[i] = -1;
            continue;
        }
        if (isDxt1 && rgba[4 * i + 3] < 128) {
            self->m_remap[i] = -1;
            self->m_transparent = true;
            continue;
        }
        const unsigned char* pix = rgba + 4 * i;
        for (long j = 0;; ++j) {
            if (j == i) {
                float x = (float)pix[0] / 255.0f;
                float y = (float)pix[1] / 255.0f;
                float z = (float)pix[2] / 255.0f;
                float w = (float)(pix[3] + 1) / 256.0f;
                Vec3 p(x, y, z);
                Vec3& d = self->m_points[self->m_count];
                d.x = p.x;
                d.y = p.y;
                d.z = p.z;
                self->m_weights[self->m_count] = weightByAlpha ? w : 1.0f;
                self->m_remap[i] = self->m_count;
                ++self->m_count;
                break;
            }
            long oldbit = 1 << j;
            bool match = ((mask & oldbit) != 0)
                && (pix[0] == rgba[4 * j])
                && (pix[1] == rgba[4 * j + 1])
                && (pix[2] == rgba[4 * j + 2])
                && (rgba[4 * j + 3] >= 128 || !isDxt1);
            if (match) {
                long index = self->m_remap[j];
                float w = (float)(pix[3] + 1) / 256.0f;
                self->m_weights[index] += weightByAlpha ? w : 1.0f;
                self->m_remap[i] = index;
                break;
            }
        }
    }
    for (long i = 0; i < self->m_count; ++i) {
        self->m_weights[i] = (float)sqrt((double)self->m_weights[i]);
    }
    return self;
}

// ColourSet::RemapIndices: pixel indices through the colour -> index table (-1 = 3, transparent)
extern "C" void fn_8001423C(ColourSet* e, const unsigned char* remap, unsigned char* out) {
    unsigned char none = 3;
    for (long i = 0; i < 16; i++) {
        long k = e->m_remap[i];
        if (k == -1) out[i] = none;
        else out[i] = remap[k];
    }
}

extern "C" MTH_tt_Vector3* fn_80014480(MTH_tt_Vector3* v, float s);
extern "C" void fn_80014490(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80014508(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);

extern float lbl_8054F060;   // 0.0f
extern float lbl_8054F078;   // 1.0f

// weighted mean and covariance (upper triangle xx,xy,xz,yy,yz,zz) of count points
// libsquish Vec3 as it is used here: copy constructor and operator*(float, Vec3) are out-of-line functions of this TU
struct SqVec3 {
    float x, y, z;
    SqVec3() {}
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    SqVec3(const SqVec3& o) { fn_80014508((MTH_tt_Vector3*)this, (const MTH_tt_Vector3*)&o); }
    SqVec3& operator+=(const SqVec3& b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    SqVec3& operator-=(const SqVec3& b) {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        return *this;
    }
    SqVec3 operator-(const SqVec3& b) const {
        SqVec3 copy(*this);
        return copy -= b;
    }
};
inline SqVec3 SqMul(const SqVec3& in, float s) { return ((SqVec3(*)(const SqVec3&, float))fn_80014490)(in, s); }

#pragma push
#pragma always_inline on
extern "C" void fn_8001427C(float* cov, long count, const MTH_tt_Vector3* v0, const float* w) {
    const SqVec3* v = (const SqVec3*)v0;
    float W = lbl_8054F060;
    SqVec3 acc;
    fn_80014480((MTH_tt_Vector3*)&acc, W);
    for (long i = 0; i < count; i++) {
        W = W + w[i];
        acc += SqMul(v[i], w[i]);
    }
    float inv = lbl_8054F078 / W;
    acc.x = acc.x * inv;
    acc.y = acc.y * inv;
    acc.z = acc.z * inv;
    for (long k = 0; k < 6; k++) cov[k] = 0.0f;
    for (long i = 0; i < count; i++) {
        SqVec3 a = v[i] - acc;
        SqVec3 b = SqMul(a, w[i]);
        cov[0] += a.X() * b.X();
        cov[1] += a.X() * b.Y();
        cov[2] += a.X() * b.Z();
        cov[3] += a.Y() * b.Y();
        cov[4] += a.Y() * b.Z();
        cov[5] += a.Z() * b.Z();
    }
}
#pragma pop

extern "C" MTH_tt_Vector3* fn_80014480(MTH_tt_Vector3* v, float s) {
    v->x = s;
    v->y = s;
    v->z = s;
    return v;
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

extern "C" MTH_tt_Vector3* fn_80014660(MTH_tt_Vector3* out, float x, float y, float z);

// maths.cpp Sym3x3: upper triangle xx, xy, xz, yy, yz, zz
class Sym3x3 {
public:
    Sym3x3() {}
    float operator[](int index) const { return m_x[index]; }
    float& operator[](int index) { return m_x[index]; }
private:
    float m_x[6];
};

extern "C" double __fabs(double);

// GetMultiplicity1Evector(Sym3x3 const& matrix, float evalue): the column of the cofactor matrix of
// (matrix - evalue*I) with the largest entry = the eigenvector of a single eigenvalue
// NONMATCHING: 99.5% logic verified; only the schedule of the u[1]/u[4] products differs (f1/f4 swapped). The u
// statement order below is the best of an exhaustive 720-order search; m-statement orders, named products and
// operand swaps were tried as well.
extern "C" void fn_80014524(MTH_tt_Vector3* out, const Sym3x3& matrix, float evalue) {
    Sym3x3 m;
    m[0] = matrix[0] - evalue;
    m[1] = matrix[1];
    m[2] = matrix[2];
    m[3] = matrix[3] - evalue;
    m[4] = matrix[4];
    m[5] = matrix[5] - evalue;

    Sym3x3 u;
    u[0] = m[3] * m[5] - m[4] * m[4];
    u[4] = m[1] * m[2] - m[4] * m[0];
    u[2] = m[1] * m[4] - m[2] * m[3];
    u[3] = m[0] * m[5] - m[2] * m[2];
    u[1] = m[2] * m[4] - m[1] * m[5];
    u[5] = m[0] * m[3] - m[1] * m[1];

    float mc = (float)__fabs(u[0]);
    int mi = 0;
    for (int i = 1; i < 6; ++i) {
        float c = (float)__fabs(u[i]);
        if (c > mc) {
            mc = c;
            mi = i;
        }
    }

    switch (mi) {
    case 0:
        fn_80014660(out, u[0], u[1], u[2]);
        break;
    case 1:
    case 3:
        fn_80014660(out, u[1], u[3], u[4]);
        break;
    default:
        fn_80014660(out, u[2], u[4], u[5]);
        break;
    }
}

extern "C" MTH_tt_Vector3* fn_80014660(MTH_tt_Vector3* out, float x, float y, float z) {
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
