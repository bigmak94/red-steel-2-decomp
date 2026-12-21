// TOO (tools): libsquish DXT compressor, squish.cpp / alpha.cpp / clusterfit.cpp part at 0x80011680-0x80012F04
// (packet D0214): FixFlags (0x80011680), CompressMasked (0x800116CC), Decompress (0x800117F0), CompressImage
// (0x80011884), DecompressImage (0x800119A4), alpha.cpp (FloatToInt, CompressAlphaDxt3, DecompressAlphaDxt3,
// FixRange, FitCodes, WriteAlphaBlock, CompressAlphaDxt5, DecompressAlphaDxt5), the ClusterFit ctor
// (0x80012280), ConstructOrdering (0x800123C8), Compress3 (0x800126F4) and the out-of-line Vec4 members of
// simd_float.h (Vec4(float), Vec4(x,y,z,w), operator=, operator*, copy ctor, operator+=, operator-, Reciprocal).
// Flags: kDxt1 1, kDxt3 2, kDxt5 4, kColourClusterFit 8, kColourRangeFit 0x10, kColourMetricPerceptual 0x20,
// kColourMetricUniform 0x40, kWeightColourByAlpha 0x80, kColourIterativeClusterFit 0x100.
#include "LyN/lyn.h"

// Vec3 of maths.h (only the members used here). The user default constructor matters: it makes
// `Vec3 axis = fn_80013168(...)` construct in place instead of copying a temporary (Compress3).
struct Vec3 {
    float x, y, z;
    Vec3() {}
};

// Vec4 of simd_float.h; its members are out of line (defined at the end of this file). The constructors
// return `this`, so `*fn_8001237C(&tmp, s)` reproduces a temporary passed on in r3.
struct Vec4;
extern "C" Vec4* fn_8001237C(Vec4* self, float s);                              // Vec4(float)
extern "C" Vec4* fn_80012390(Vec4* self, float x, float y, float z, float w);   // Vec4(x, y, z, w)
extern "C" Vec4* fn_800123A4(Vec4* self, const Vec4* v);                       // operator=
extern "C" void fn_8001268C(Vec4* self, const Vec4* v);                        // Vec4(const Vec4&)
extern "C" Vec4* fn_800126B0(Vec4* self, const Vec4* v);                       // operator+=

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float s) { fn_8001237C(this, s); }
    Vec4(float a, float b, float c, float d) { fn_80012390(this, a, b, c, d); }
    Vec4(const Vec4& v) { fn_8001268C(this, &v); }
    Vec4& operator=(const Vec4& v) { fn_800123A4(this, &v); return *this; }
    Vec4& operator+=(const Vec4& v) { return *fn_800126B0(this, &v); }
    inline __attribute__((always_inline)) Vec4& operator*=(const Vec4& v) { x *= v.x; y *= v.y; z *= v.z; w *= v.w; return *this; }
    inline __attribute__((always_inline)) Vec4& operator-=(const Vec4& v) { x -= v.x; y -= v.y; z -= v.z; w -= v.w; return *this; }
};

extern "C" Vec4 fn_80012604(const Vec4& a, const Vec4& b);                     // operator*
extern "C" Vec4 fn_80012DF8(const Vec4& a, const Vec4& b);                     // operator-
extern "C" Vec4 fn_80012E80(const Vec4& v);                                    // Reciprocal
extern "C" Vec4 fn_80012F04(const Vec4& a, const Vec4& b);                     // Min
extern "C" Vec4 fn_80012F84(const Vec4& a, const Vec4& b);                     // Max
extern "C" Vec4 fn_80013004(const Vec4& v);                                    // Truncate
extern "C" long fn_80013118(const Vec4& a, const Vec4& b);                     // CompareAnyLessThan
extern "C" void fn_80013168(Vec3* out, const Vec4& v);                        // GetVec3

inline Vec4 SplatX(const Vec4& v) { return Vec4(v.x); }
inline Vec4 SplatY(const Vec4& v) { return Vec4(v.y); }
inline Vec4 SplatZ(const Vec4& v) { return Vec4(v.z); }
inline Vec4 SplatW(const Vec4& v) { return Vec4(v.w); }
inline Vec4 operator*(const Vec4& a, const Vec4& b) { return fn_80012604(a, b); }
inline Vec4 operator-(const Vec4& a, const Vec4& b) { return fn_80012DF8(a, b); }
inline Vec4 operator+(const Vec4& a, const Vec4& b) { Vec4 copy(a); return copy += b; }
inline Vec4 MultiplyAdd(const Vec4& a, const Vec4& b, const Vec4& c) { Vec4 t = fn_80012604(a, b); Vec4 copy(t); return copy += c; }
inline Vec4 NegativeMultiplySubtract(const Vec4& a, const Vec4& b, const Vec4& c) { return fn_80012DF8(c, fn_80012604(a, b)); }
inline __attribute__((always_inline)) float Dot(const Vec3& left, const Vec3& right) { return left.x * right.x + left.y * right.y + left.z * right.z; }
template <class T> inline __attribute__((always_inline)) void Swap(T& a, T& b) { T tmp = a; a = b; b = tmp; }
template <class T> inline const T& Min(const T& a, const T& b) { return (b < a) ? b : a; }
template <class T> inline const T& Max(const T& a, const T& b) { return (a < b) ? b : a; }
inline Vec4* TempAddr(const Vec4& v) { return (Vec4*)&v; }
inline Vec3 GetVec3(const Vec4& v) { Vec3 r; fn_80013168(&r, v); return r; }

// ColourSet: unique colours of a 4x4 block, their weights and the pixel -> colour remap
struct ColourSet {
    long m_count;               // 0x00
    Vec3 m_points[16];          // 0x04
    float m_weights[16];        // 0xC4
    long m_remap[16];           // 0x104 (-1 = pixel not used)
    bool m_transparent;         // 0x144
};

// ClusterFit (ColourFit base 0x00-0x0C: vtable, colours, flags)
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

// the other colour fits, only their sizes matter here
struct SingleColourFit { char pad[0x34]; };
struct RangeFit { char pad[0x34]; };
struct ClusterFitStorage { char pad[0x1CC]; };
// the block's ColourSet as a local (raw storage: Vec3 has a user constructor, so a ColourSet local would
// get a generated constructor call); GetCount() as an inline member reads the count twice like the original
struct ColourSetStorage { long count; char pad[0x148 - 4]; long GetCount() const { return count; } };

// Sym3x3: 6 floats
struct Sym3x3 { float m_x[6]; };

extern "C" long fn_80011680(long flags);
extern "C" ColourSet* fn_80013F88(ColourSet* self, const unsigned char* rgba, long mask, long flags);  // ColourSet ctor
extern "C" void fn_80013F00(void* fit, void* block);                                                   // ColourFit::Compress
extern "C" void fn_80013D3C(unsigned char* rgba, const void* block, bool isDxt1);                      // DecompressColour
extern "C" void* fn_8001553C(void* self, ColourSet* colours, long flags);                              // SingleColourFit ctor
extern "C" void* fn_80014A68(void* self, ColourSet* colours, long flags);                              // RangeFit ctor
extern "C" ClusterFit* fn_80012280(ClusterFit* self, ColourSet* colours, long flags);                  // ClusterFit ctor
extern "C" void fn_80013EE8(void* self, ColourSet* colours, long flags);                               // ColourFit ctor
extern "C" void fn_8001427C(Sym3x3* out, long n, const Vec3* points, const float* weights);           // ComputeWeightedCovariance
extern "C" void fn_80014670(Vec3* out, const Sym3x3& m);                                               // ComputePrincipleComponent
extern "C" long fn_800123C8(ClusterFit* self, const Vec3& axis, long iteration);                       // ConstructOrdering
extern "C" void fn_8001423C(ColourSet* e, const unsigned char* source, unsigned char* target);        // RemapIndices
extern "C" void fn_80013AF8(const Vec3& start, const Vec3& end, const unsigned char* indices, void* block);  // WriteColourBlock3
extern "C" void fn_8001213C(unsigned char* rgba, const void* block);
extern "C" void fn_80011E04(const unsigned char* rgba, long mask, void* block);
extern "C" void fn_80011AE8(const unsigned char* rgba, long mask, void* block);
extern "C" void fn_800116CC(const unsigned char* rgba, long mask, void* block, long flags);
extern "C" void fn_800117F0(unsigned char* rgba, const void* block, long flags);
extern "C" void fn_80011C18(unsigned char* rgba, const void* block);
extern "C" long fn_80011AA8(float a, long limit);
extern "C" void fn_80011C64(long* min, long* max, long steps);
extern "C" long fn_80011CE0(const unsigned char* rgba, long mask, const unsigned char* codes, unsigned char* indices);
extern "C" void fn_80011D90(long alpha0, long alpha1, const unsigned char* indices, void* block);

extern char lbl_80459220[];     // ClusterFit vtable
extern char _f_data[];      // start of .data (linker symbol): the ClusterFit vtable is its first object

// FixFlags: low 3 bits -> 1/2/4, 0x10 or 8, 0x40 or 0x20, plus bit 0x80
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

// CompressMasked: colour (+ alpha blocks when the normalised flags ask for them)
extern "C" void fn_800116CC(const unsigned char* rgba, long mask, void* block, long flags) {
    flags = fn_80011680(flags);
    void* colourBlock = block;
    void* alphaBlock = block;
    if ((flags & 6) != 0) colourBlock = (unsigned char*)block + 8;
    ColourSetStorage colours;
    fn_80013F88((ColourSet*)&colours, rgba, mask, flags);
    if (colours.GetCount() == 1) {
        SingleColourFit fit;
        fn_8001553C(&fit, (ColourSet*)&colours, flags);
        fn_80013F00(&fit, colourBlock);
    } else if ((flags & 0x10) != 0 || colours.GetCount() == 0) {
        RangeFit fit;
        fn_80014A68(&fit, (ColourSet*)&colours, flags);
        fn_80013F00(&fit, colourBlock);
    } else {
        ClusterFitStorage fit;
        fn_80012280((ClusterFit*)&fit, (ColourSet*)&colours, flags);
        fn_80013F00(&fit, colourBlock);
    }
    if ((flags & 2) != 0) {
        fn_80011AE8(rgba, mask, alphaBlock);
    } else if ((flags & 4) != 0) {
        fn_80011E04(rgba, mask, alphaBlock);
    }
}

// Decompress: one colour block (plus alpha block for DXT3/DXT5) to a 4x4 RGBA buffer
extern "C" void fn_800117F0(unsigned char* rgba, const void* block, long flags) {
    flags = fn_80011680(flags);
    const void* colourBlock = block;
    const void* alphaBlock = block;
    if ((flags & 6) != 0) colourBlock = (const unsigned char*)block + 8;
    fn_80013D3C(rgba, colourBlock, (flags & 1) != 0);
    if ((flags & 2) != 0) {
        fn_80011C18(rgba, alphaBlock);
    } else if ((flags & 4) != 0) {
        fn_8001213C(rgba, alphaBlock);
    }
}

// CompressImage: a W x H RGBA image in 4x4 blocks (8 or 16 bytes per block)
extern "C" void fn_80011884(const unsigned char* rgba, long width, long height, void* blocks, long flags) {
    flags = fn_80011680(flags);
    unsigned char* targetBlock = (unsigned char*)blocks;
    long bytesPerBlock = ((flags & 1) != 0) ? 8 : 16;
    for (long y = 0; y < height; y += 4) {
        for (long x = 0; x < width; x += 4) {
            unsigned char sourceRgba[16 * 4];
            unsigned char* targetPixel = sourceRgba;
            long mask = 0;
            for (long py = 0; py < 4; ++py) {
                for (long px = 0; px < 4; ++px) {
                    long sx = x + px;
                    long sy = y + py;
                    if (sx < width && sy < height) {
                        const unsigned char* sourcePixel = rgba + 4 * (width * sy + sx);
                        for (long i = 0; i < 4; ++i) *targetPixel++ = *sourcePixel++;
                        mask |= (1 << (4 * py + px));
                    } else {
                        targetPixel += 4;
                    }
                }
            }
            fn_800116CC(sourceRgba, mask, targetBlock, flags);
            targetBlock += bytesPerBlock;
        }
    }
}

// DecompressImage: inverse of CompressImage
extern "C" void fn_800119A4(unsigned char* rgba, long width, long height, const void* blocks, long flags) {
    flags = fn_80011680(flags);
    const unsigned char* sourceBlock = (const unsigned char*)blocks;
    long bytesPerBlock = ((flags & 1) != 0) ? 8 : 16;
    for (long y = 0; y < height; y += 4) {
        for (long x = 0; x < width; x += 4) {
            unsigned char targetRgba[4 * 16];
            fn_800117F0(targetRgba, sourceBlock, flags);
            const unsigned char* sourcePixel = targetRgba;
            for (long py = 0; py < 4; ++py) {
                for (long px = 0; px < 4; ++px) {
                    long sx = x + px;
                    long sy = y + py;
                    if (sx < width && sy < height) {
                        unsigned char* targetPixel = rgba + 4 * (width * sy + sx);
                        for (long i = 0; i < 4; ++i) *targetPixel++ = *sourcePixel++;
                    } else {
                        sourcePixel += 4;
                    }
                }
            }
            sourceBlock += bytesPerBlock;
        }
    }
}

// FloatToInt: clamp((int)(a + 0.5), 0, limit)
extern "C" long fn_80011AA8(float a, long limit) {
    long i = (long)(a + 0.5f);
    if (i < 0) i = 0;
    else if (i > limit) i = limit;
    return i;
}

// CompressAlphaDxt3: 16 alpha values (4 bits each) from the alpha bytes of the masked pixels
extern "C" void fn_80011AE8(const unsigned char* rgba, long mask, void* block) {
    unsigned char* bytes = (unsigned char*)block;
    for (long i = 0; i < 8; ++i) {
        float alpha1 = (float)rgba[8 * i + 3] * (15.0f / 255.0f);
        float alpha2 = (float)rgba[8 * i + 7] * (15.0f / 255.0f);
        long quant1 = fn_80011AA8(alpha1, 15);
        long quant2 = fn_80011AA8(alpha2, 15);
        long bit1 = 1 << (2 * i);
        long bit2 = 1 << (2 * i + 1);
        if ((mask & bit1) == 0) quant1 = 0;
        if ((mask & bit2) == 0) quant2 = 0;
        bytes[i] = (unsigned char)(quant1 | (quant2 << 4));
    }
}

// DecompressAlphaDxt3: 4-bit alpha to 8-bit (x17) for both pixels of each byte
extern "C" void fn_80011C18(unsigned char* rgba, const void* block) {
    const unsigned char* bytes = (const unsigned char*)block;
    for (long i = 0; i < 8; ++i) {
        unsigned char quant = bytes[i];
        unsigned char lo = quant & 0x0f;
        unsigned char hi = quant & 0xf0;
        rgba[8 * i + 3] = lo | (lo << 4);
        rgba[8 * i + 7] = hi | (hi >> 4);
    }
}

// FixRange: widen [min, max] to at least `steps` (std::min / std::max against 255 / 0)
extern "C" void fn_80011C64(long* min, long* max, long steps) {
    if (*max - *min < steps) *max = Min(*min + steps, 255L);
    if (*max - *min < steps) *min = Max(0L, *max - steps);
}

// FitCodes: for each masked pixel, the best of the 8 palette entries (squared error); returns the total error
extern "C" long fn_80011CE0(const unsigned char* rgba, long mask, const unsigned char* codes, unsigned char* indices) {
    long err = 0;
    for (long i = 0; i < 16; ++i) {
        long bit = 1 << i;
        if ((mask & bit) == 0) {
            indices[i] = 0;
            continue;
        }
        long value = rgba[4 * i + 3];
        long least = 0x7fffffff;
        long index = 0;
        for (long j = 0; j < 8; ++j) {
            long dist = value - (long)codes[j];
            dist *= dist;
            if (dist < least) {
                least = dist;
                index = j;
            }
        }
        indices[i] = (unsigned char)index;
        err += least;
    }
    return err;
}

// WriteAlphaBlock: two alpha endpoints and sixteen 3-bit DXT5 alpha indices into 8 bytes
extern "C" void fn_80011D90(long alpha0, long alpha1, const unsigned char* indices, void* block) {
    unsigned char* bytes = (unsigned char*)block;
    bytes[0] = (unsigned char)alpha0;
    bytes[1] = (unsigned char)alpha1;
    unsigned char* dest = bytes + 2;
    const unsigned char* src = indices;
    for (long i = 0; i < 2; ++i) {
        long value = 0;
        for (long j = 0; j < 8; ++j) {
            long index = *src++;
            value |= (index << 3 * j);
        }
        for (long j = 0; j < 3; ++j) {
            long byte = (value >> 8 * j) & 0xff;
            *dest++ = (unsigned char)byte;
        }
    }
}

// WriteAlphaBlock5 / WriteAlphaBlock7 (inlined into CompressAlphaDxt5): swap the endpoints into the DXT5 order
inline __attribute__((always_inline)) void WriteAlphaBlock5(long alpha0, long alpha1, const unsigned char* indices, void* block) {
    if (alpha0 > alpha1) {
        unsigned char swapped[16];
        for (long i = 0; i < 16; ++i) {
            unsigned char index = indices[i];
            if (index == 0) swapped[i] = 1;
            else if (index == 1) swapped[i] = 0;
            else if (index <= 5) swapped[i] = 7 - index;
            else swapped[i] = index;
        }
        fn_80011D90(alpha1, alpha0, swapped, block);
    } else {
        fn_80011D90(alpha0, alpha1, indices, block);
    }
}

inline __attribute__((always_inline)) void WriteAlphaBlock7(long alpha0, long alpha1, const unsigned char* indices, void* block) {
    if (alpha0 < alpha1) {
        unsigned char swapped[16];
        for (long i = 0; i < 16; ++i) {
            unsigned char index = indices[i];
            if (index == 0) swapped[i] = 1;
            else if (index == 1) swapped[i] = 0;
            else swapped[i] = 9 - index;
        }
        fn_80011D90(alpha1, alpha0, swapped, block);
    } else {
        fn_80011D90(alpha0, alpha1, indices, block);
    }
}

// CompressAlphaDxt5: 5-step (with 0/255) and 7-step palettes from the masked alphas, the cheaper one written
// (WriteAlphaBlock5 / WriteAlphaBlock7 inlined)
extern "C" void fn_80011E04(const unsigned char* rgba, long mask, void* block) {
    long min5 = 255;
    long max5 = 0;
    long min7 = 255;
    long max7 = 0;
    for (long i = 0; i < 16; ++i) {
        long bit = 1 << i;
        if ((mask & bit) == 0) continue;
        long value = rgba[4 * i + 3];
        if (value < min7) min7 = value;
        if (value > max7) max7 = value;
        if (value != 0 && value < min5) min5 = value;
        if (value != 255 && value > max5) max5 = value;
    }
    if (min5 > max5) min5 = max5;
    if (min7 > max7) min7 = max7;
    fn_80011C64(&min5, &max5, 5);
    fn_80011C64(&min7, &max7, 7);

    unsigned char codes5[8];
    codes5[0] = (unsigned char)min5;
    codes5[1] = (unsigned char)max5;
    for (long i = 1; i < 5; ++i) codes5[1 + i] = (unsigned char)(((5 - i) * min5 + i * max5) / 5);
    codes5[6] = 0;
    codes5[7] = 255;

    unsigned char codes7[8];
    codes7[0] = (unsigned char)min7;
    codes7[1] = (unsigned char)max7;
    for (long i = 1; i < 7; ++i) codes7[1 + i] = (unsigned char)(((7 - i) * min7 + i * max7) / 7);

    unsigned char indices5[16];
    unsigned char indices7[16];
    long err5 = fn_80011CE0(rgba, mask, codes5, indices5);
    long err7 = fn_80011CE0(rgba, mask, codes7, indices7);

    if (err5 <= err7)
        WriteAlphaBlock5(min5, max5, indices5, block);
    else
        WriteAlphaBlock7(min7, max7, indices7, block);
}

// DecompressAlphaDxt5: 8-entry alpha palette from two endpoints, 3-bit indices, written to the alpha bytes
extern "C" void fn_8001213C(unsigned char* rgba, const void* block) {
    const unsigned char* bytes = (const unsigned char*)block;
    long alpha0 = bytes[0];
    long alpha1 = bytes[1];
    unsigned char codes[8];
    codes[0] = (unsigned char)alpha0;
    codes[1] = (unsigned char)alpha1;
    if (alpha0 <= alpha1) {
        for (long i = 1; i < 5; ++i) codes[1 + i] = (unsigned char)(((5 - i) * alpha0 + i * alpha1) / 5);
        codes[6] = 0;
        codes[7] = 255;
    } else {
        for (long i = 1; i < 7; ++i) codes[1 + i] = (unsigned char)(((7 - i) * alpha0 + i * alpha1) / 7);
    }
    unsigned char indices[16];
    const unsigned char* src = bytes + 2;
    unsigned char* dest = indices;
    for (long i = 0; i < 2; ++i) {
        long value = 0;
        for (long j = 0; j < 3; ++j) {
            long byte = *src++;
            value |= (byte << 8 * j);
        }
        for (long j = 0; j < 8; ++j) {
            long index = (value >> 3 * j) & 0x7;
            *dest++ = (unsigned char)index;
        }
    }
    for (long i = 0; i < 16; ++i) rgba[4 * i + 3] = codes[indices[i]];
}

// ClusterFit::ClusterFit(ColourSet const*, int flags)
// the target addresses the vtable through the .data section start symbol `_f_data` (0x80459220)
extern "C" ClusterFit* fn_80012280(ClusterFit* self, ColourSet* colours, long flags) {
    fn_80013EE8(self, colours, flags);
    self->vtbl = _f_data;
    self->m_iterationCount = (self->m_flags & 0x100) ? 8 : 1;
    Vec4 t0;
    self->m_besterror = *fn_8001237C(&t0, 3.4028235e38f);
    bool perceptual = (self->m_flags & 0x20) != 0;
    if (perceptual) {
        Vec4 t1;
        self->m_metric = *fn_80012390(&t1, 0.2126f, 0.7152f, 0.0722f, 0.0f);
    } else {
        Vec4 t2;
        self->m_metric = *fn_8001237C(&t2, 1.0f);
    }
    long const count = self->m_colours->m_count;
    Vec3 const* values = self->m_colours->m_points;
    Sym3x3 covariance;
    fn_8001427C(&covariance, count, values, self->m_colours->m_weights);
    Vec3 p;
    fn_80014670(&p, covariance);
    self->m_principle.x = p.x;
    self->m_principle.y = p.y;
    self->m_principle.z = p.z;
    return self;
}

// ClusterFit::ConstructOrdering(Vec3 const& axis, int iteration): sort the colours along the axis, reject an
// ordering already tried, then weight the points in that order
extern "C" long fn_800123C8(ClusterFit* self, const Vec3& axis, long iteration) {
    long const count = self->m_colours->m_count;
    Vec3 const* values = self->m_colours->m_points;
    float dps[16];
    unsigned char* order = (unsigned char*)self->m_order + 16 * iteration;
    for (long i = 0; i < count; ++i) {
        dps[i] = Dot(values[i], axis);
        order[i] = (unsigned char)i;
    }
    for (long i = 0; i < count; ++i) {
        for (long j = i; j > 0 && dps[j] < dps[j - 1]; --j) {
            Swap(dps[j], dps[j - 1]);
            Swap(order[j], order[j - 1]);
        }
    }
    for (long it = 0; it < iteration; ++it) {
        unsigned char const* prev = (unsigned char*)self->m_order + 16 * it;
        bool same = true;
        for (long i = 0; i < count; ++i) {
            if (order[i] != prev[i]) {
                same = false;
                break;
            }
        }
        if (same) return false;
    }
    Vec3 const* unweighted = self->m_colours->m_points;
    float const* weights = self->m_colours->m_weights;
    self->m_xsum_wsum = *fn_8001237C(TempAddr(Vec4()), 0.0f);
    for (long i = 0; i < count; ++i) {
        long j = order[i];
        Vec4 p(unweighted[j].x, unweighted[j].y, unweighted[j].z, 1.0f);
        Vec4 w(weights[j]);
        Vec4 x = p * w;
        self->m_points_weights[i] = x;
        self->m_xsum_wsum += x;
    }
    return true;
}

// ClusterFit::Compress3(void* block): iterated cluster fit with three colours (DXT1 with transparency)
extern "C" void fn_800126F4(ClusterFit* self, void* block) {
    long const count = self->m_colours->m_count;
    Vec4 const two(2.0f);
    Vec4 const one(1.0f);
    Vec4 const half_half2(0.5f, 0.5f, 0.5f, 0.25f);
    Vec4 const zero(0.0f);
    Vec4 const half(0.5f);
    Vec4 const grid(31.0f, 63.0f, 31.0f, 0.0f);
    Vec4 const gridrcp(1.0f / 31.0f, 1.0f / 63.0f, 1.0f / 31.0f, 0.0f);

    fn_800123C8(self, self->m_principle, 0);

    Vec4 beststart(0.0f);
    Vec4 bestend(0.0f);
    Vec4 besterror = self->m_besterror;
    unsigned char bestindices[16];
    long bestiteration = 0;
    long besti = 0, bestj = 0;

    for (long iterationIndex = 0;;) {
        Vec4 part0(0.0f);
        for (long i = 0; i < count; ++i) {
            Vec4 part1 = (i == 0) ? self->m_points_weights[0] : *fn_8001237C(TempAddr(Vec4()), 0.0f);
            long jmin = (i == 0) ? 1 : i;
            for (long j = jmin;;) {
                Vec4 part2 = self->m_xsum_wsum - part1 - part0;

                Vec4 alphax_sum = MultiplyAdd(part1, half_half2, part0);
                Vec4 alpha2_sum = SplatW(alphax_sum);

                Vec4 betax_sum = MultiplyAdd(part1, half_half2, part2);
                Vec4 beta2_sum = SplatW(betax_sum);

                Vec4 alphabeta_sum = SplatW(part1 * half_half2);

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
                    besti = i;
                    bestj = j;
                    besterror = error;
                    bestiteration = iterationIndex;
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
        for (long m = bestj; m < count; ++m) unordered[order[m]] = 1;
        fn_8001423C(self->m_colours, unordered, bestindices);
        fn_80013AF8(GetVec3(beststart), GetVec3(bestend), bestindices, block);
        self->m_besterror = besterror;
    }
}

// The out-of-line Vec4 members (0x8001237C-0x8001268C, 0x80012DF8, 0x80012E80) are defined after all their
// callers (out of address order) so the compiler keeps the calls out of line, as in the original.

// Vec4(float s)
extern "C" Vec4* fn_8001237C(Vec4* self, float s) {
    self->x = s;
    self->y = s;
    self->z = s;
    self->w = s;
    return self;
}

// Vec4(float x, float y, float z, float w)
extern "C" Vec4* fn_80012390(Vec4* self, float x, float y, float z, float w) {
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
    return self;
}

// Vec4::operator=
extern "C" Vec4* fn_800123A4(Vec4* self, const Vec4* v) {
    self->x = v->x;
    self->y = v->y;
    self->z = v->z;
    self->w = v->w;
    return self;
}

// operator*(Vec4, Vec4)
extern "C" Vec4 fn_80012604(const Vec4& left, const Vec4& right) {
    Vec4 copy(left);
    return copy *= right;
}

// Vec4(const Vec4&)
extern "C" void fn_8001268C(Vec4* self, const Vec4* v) {
    self->x = v->x;
    self->y = v->y;
    self->z = v->z;
    self->w = v->w;
}

// Vec4::operator+=
extern "C" Vec4* fn_800126B0(Vec4* self, const Vec4* v) {
    self->x += v->x;
    self->y += v->y;
    self->z += v->z;
    self->w += v->w;
    return self;
}

// operator-(Vec4, Vec4)
extern "C" Vec4 fn_80012DF8(const Vec4& left, const Vec4& right) {
    Vec4 copy(left);
    return copy -= right;
}

// Reciprocal(Vec4): 1/x per component, a large value (3.402822e38f) for a zero component
inline float ReciprocalOrMax(float f) { return f ? 1.0f / f : 3.402822e38f; }
extern "C" Vec4 fn_80012E80(const Vec4& v) {
    Vec4 r;
    fn_80012390(&r, ReciprocalOrMax(v.x), ReciprocalOrMax(v.y), ReciprocalOrMax(v.z), ReciprocalOrMax(v.w));
    return r;
}
