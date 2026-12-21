// TOO (tools) PCA / colour-cluster helpers at 0x80014670-0x80015C48 (packet D0210): the symmetric 3x3
// eigen-solver fn_80014670 (trig / double-root cubic, picks the eigenvector through fn_80014524), the
// vector min/max/add/sub/mul helpers, the RGB565 endpoint fit (fn_80015018 / fn_80015278 / fn_80015704),
// the BV_AABox constructors and the BV pool free fn_80015A34.
#include "LyN/lyn.h"

// squish-style Vec3 used by the colour fits (this block is libsquish: maths.cpp, rangefit.cpp,
// singlecolourfit.cpp): the copy constructor is out of line (fn_80014508), the assignment is fn_80014FFC,
// the binary operators return by value (hidden result pointer). The compound operators are inlined in the
// original; at -O4,s the compiler keeps them out of line unless forced (always_inline attribute).
#define TOO_INLINE inline __attribute__((always_inline))
struct TOO_Vec3;
extern "C" void fn_80014508(TOO_Vec3* dst, const TOO_Vec3* src);
extern "C" TOO_Vec3* fn_80014FFC(TOO_Vec3* d, const TOO_Vec3* s);
extern "C" TOO_Vec3* fn_80014480(TOO_Vec3* v, float s);                      // Vec3(float)
extern "C" TOO_Vec3* fn_80014660(TOO_Vec3* out, float x, float y, float z);  // Vec3(x, y, z)
struct TOO_Vec3 {
    float x, y, z;
    TOO_Vec3() {}
    TOO_Vec3(float x, float y, float z) { fn_80014660(this, x, y, z); }
    TOO_Vec3(const TOO_Vec3& v) { fn_80014508(this, &v); }
    TOO_INLINE TOO_Vec3& operator=(const TOO_Vec3& v) { return *fn_80014FFC(this, &v); }
    TOO_INLINE TOO_Vec3& operator+=(const TOO_Vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
    TOO_INLINE TOO_Vec3& operator-=(const TOO_Vec3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    TOO_INLINE TOO_Vec3& operator*=(const TOO_Vec3& v) { x *= v.x; y *= v.y; z *= v.z; return *this; }
    TOO_INLINE TOO_Vec3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
};
TOO_INLINE TOO_Vec3 operator*(float l, const TOO_Vec3& r) { TOO_Vec3 copy(r); return copy *= l; }
extern "C" TOO_Vec3 fn_80014F84(const TOO_Vec3* a, const TOO_Vec3* b);   // a + b
extern "C" TOO_Vec3 fn_80015200(const TOO_Vec3* a, const TOO_Vec3* b);   // a - b
extern "C" TOO_Vec3 fn_80014E34(const TOO_Vec3* a, const TOO_Vec3* b);   // a * b (componentwise)
TOO_INLINE TOO_Vec3 operator+(const TOO_Vec3& a, const TOO_Vec3& b) { return fn_80014F84(&a, &b); }
TOO_INLINE TOO_Vec3 operator-(const TOO_Vec3& a, const TOO_Vec3& b) { return fn_80015200(&a, &b); }
TOO_INLINE TOO_Vec3 operator*(const TOO_Vec3& a, const TOO_Vec3& b) { return fn_80014E34(&a, &b); }
extern "C" float fn_80014D4C(const TOO_Vec3* a, const TOO_Vec3* b);       // Dot
// address of a temporary: the out-of-line constructors are called on unnamed temporaries
TOO_INLINE TOO_Vec3* TOO_Tmp(const TOO_Vec3& t) { return (TOO_Vec3*)&t; }
TOO_INLINE float LengthSquared(const TOO_Vec3& v) { return fn_80014D4C(&v, &v); }

// ---- helpers from other packets (declared only; their bodies live in TOO_80012F04.cpp) ----
class TOO_Sym3x3;
extern "C" void fn_80014524(TOO_Vec3* out, const TOO_Sym3x3& matrix, float s);
extern "C" void fn_8001427C(float* cov, long count, const TOO_Vec3* v, const float* w);
extern "C" void fn_8001423C(void* enc, const unsigned char* remap, unsigned char* out);
extern "C" void fn_80013AF8(const TOO_Vec3* c0, const TOO_Vec3* c1, const unsigned char* src, unsigned char* dst);
extern "C" void fn_80013BF8(const TOO_Vec3* c0, const TOO_Vec3* c1, const unsigned char* src, unsigned char* dst);
extern "C" void fn_80013EE8(void* self, void* a, unsigned long b);
extern "C" void __ct__17BV_BoundingVolumeFUl(void* self, unsigned long kind);
extern "C" void __dt__17BV_BoundingVolumeFv(void* self, long flag);
extern "C" void fn_800068C0(const char* msg, ...);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80015C48(void* pool, long idx);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_8001594C(TOO_Vec3* v);
extern "C" TOO_Vec3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(TOO_Vec3* dst, const TOO_Vec3* src);
extern "C" double sqrt(double);
extern "C" double sin(double);
extern "C" double cos(double);
extern "C" double floor(double);
extern "C" double ceil(double);
extern "C" double __fabs(double);
inline float TOO_fabsf(float x) { return (float)__fabs(x); }   // std::fabs(float)
extern "C" double fn_802B8448(float, float);    // atan2
extern "C" double fn_802B845C(float, double);   // pow

extern char lbl_80449240[];          // BV/TOO quant vtable
extern char lbl_80449250[];          // colour-box vtable
extern char __vt__8BV_AABox[];
extern char lbl_804A807C[];          // TOO heap manager table
extern void* lbl_8054DB38;           // BV_AABox pool root
struct TOO_FitTables { const unsigned char* t[3]; };   // 3 lookup-table pointers (endpoint fit)
extern const TOO_FitTables lbl_80423E58;
extern const TOO_FitTables lbl_80423E64;
extern const char lbl_804492D0[];   // pool error text

// quantised-colour object: vtable, source pointer, flags, RGB weights (0x0C), endpoints (0x18, 0x24), error (0x30)
struct TOO_Quant {
    void* vptr;                     // 0x00
    void* src;                      // 0x04
    unsigned long flags;            // 0x08
    TOO_Vec3 w;               // 0x0C
    TOO_Vec3 a;               // 0x18
    TOO_Vec3 b;               // 0x24
    float err;                      // 0x30
};

// block-fit colour object: vtable, source, flags, RGB bytes (0x0C), endpoint 0 (0x10), endpoint 1 (0x1C),
// index (0x28), error (0x2C), best (0x30)
struct TOO_Clr2 {
    void* vptr;                     // 0x00
    void* src;                      // 0x04
    unsigned long flags;            // 0x08
    unsigned char rgb[3];           // 0x0C
    TOO_Vec3 e0;              // 0x10
    TOO_Vec3 e1;              // 0x1C
    unsigned char idx;              // 0x28
    long err;                       // 0x2C
    long best;                      // 0x30
};

// colour source as read by fn_8001553C: count, then RGB floats
struct TOO_ColSrc {
    long count;                     // 0x00
    float r, g, b;                  // 0x04, 0x08, 0x0C
    float X() const { return r; }   // inline accessors (squish Vec3::X/Y/Z): they change the fmuls operand registers
    float Y() const { return g; }
    float Z() const { return b; }
};

// vector component helpers (dst, src, src2): min, max, add, sub, mul
extern "C" TOO_Vec3 fn_80014D74(const TOO_Vec3* a, const TOO_Vec3* b);   // Min
extern "C" TOO_Vec3 fn_80014DD4(const TOO_Vec3* a, const TOO_Vec3* b);   // Max
extern "C" TOO_Vec3 fn_80014EAC(const TOO_Vec3* v);                      // Truncate
TOO_INLINE TOO_Vec3 Min(const TOO_Vec3& a, const TOO_Vec3& b) { return fn_80014D74(&a, &b); }
TOO_INLINE TOO_Vec3 Max(const TOO_Vec3& a, const TOO_Vec3& b) { return fn_80014DD4(&a, &b); }
TOO_INLINE TOO_Vec3 Truncate(const TOO_Vec3& v) { return fn_80014EAC(&v); }
extern "C" long fn_800154FC(long max, float v);

// squish Sym3x3: upper triangle xx, xy, xz, yy, yz, zz
class TOO_Sym3x3 {
public:
    float operator[](int index) const { return m_x[index]; }
    float& operator[](int index) { return m_x[index]; }
private:
    float m_x[6];
};

// dominant eigenvector of the symmetric 3x3 covariance (upper triangle xx, xy, xz, yy, yz, zz): squish
// ComputePrincipleComponent. The characteristic cubic is solved in closed form; one root = multiple of the
// identity (returns (1,1,1)), three roots = trigonometric solution (largest |l| through fn_80014524 =
// GetMultiplicity1Evector), two roots = GetMultiplicity2Evector inlined (below) or fn_80014524.
// NONMATCHING: 99.4% one volatile f-register (mc in the inlined GetMultiplicity2Evector) - logic verified
extern "C" void fn_80014670(TOO_Vec3* out, const TOO_Sym3x3& matrix) {
    float theta, rt, l1, ct, st;
    float c0 = matrix[0] * matrix[3] * matrix[5]
             + 2.0f * matrix[1] * matrix[2] * matrix[4]
             - matrix[0] * matrix[4] * matrix[4]
             - matrix[3] * matrix[2] * matrix[2]
             - matrix[5] * matrix[1] * matrix[1];
    float c1 = matrix[0] * matrix[3] + matrix[0] * matrix[5] + matrix[3] * matrix[5]
             - matrix[1] * matrix[1] - matrix[2] * matrix[2] - matrix[4] * matrix[4];
    float c2 = matrix[0] + matrix[3] + matrix[5];

    float a = c1 - (1.0f / 3.0f) * c2 * c2;
    float b = (-2.0f / 27.0f) * c2 * c2 * c2 + (1.0f / 3.0f) * c1 * c2 - c0;

    float Q = 0.25f * b * b + (1.0f / 27.0f) * a * a * a;

    if (1.1920929e-7f < Q) {
        // only one root: a multiple of the identity
        fn_80014480(out, 1.0f);
    } else if (Q < -1.1920929e-7f) {
        // three distinct roots
        theta = (float)fn_802B8448((float)sqrt(-Q), -0.5f * b);
        float rho = (float)sqrt(0.25f * b * b - Q);

        rt = (float)fn_802B845C(rho, 1.0f / 3.0f);
        ct = (float)cos(theta / 3.0f);
        st = (float)sin(theta / 3.0f);

        l1 = (1.0f / 3.0f) * c2 + 2.0f * rt * ct;
        float l2 = (1.0f / 3.0f) * c2 - rt * (ct + (float)sqrt(3.0) * st);
        float l3 = (1.0f / 3.0f) * c2 - rt * (ct - (float)sqrt(3.0) * st);

        if (TOO_fabsf(l2) > TOO_fabsf(l1)) l1 = l2;
        if (TOO_fabsf(l3) > TOO_fabsf(l1)) l1 = l3;

        fn_80014524(out, matrix, l1);
    } else {
        // two roots
        if (b < 0.0f) {
            rt = -(float)fn_802B845C(-0.5f * b, 1.0f / 3.0f);
        } else {
            rt = (float)fn_802B845C(0.5f * b, 1.0f / 3.0f);
        }

        l1 = (1.0f / 3.0f) * c2 + rt;           // repeated
        float l2 = (1.0f / 3.0f) * c2 - 2.0f * rt;

        if (TOO_fabsf(l1) > TOO_fabsf(l2)) {
            // GetMultiplicity2Evector(matrix, l1)
            float m[6];
            m[0] = matrix[0] - l1;
            m[1] = matrix[1];
            m[2] = matrix[2];
            m[3] = matrix[3] - l1;
            m[4] = matrix[4];
            m[5] = matrix[5] - l1;

            long i;
            float mc = TOO_fabsf(m[0]);
            long mi = 0;
            for (i = 1; i < 6; i++) {
                float c = TOO_fabsf(m[i]);
                if (c > mc) {
                    mc = c;
                    mi = i;
                }
            }

            switch (mi) {
            case 0:
            case 1:
                fn_80014660(out, -m[1], m[0], 0.0f);
                break;
            case 2:
                fn_80014660(out, m[2], 0.0f, -m[0]);
                break;
            case 3:
            case 4:
                fn_80014660(out, 0.0f, -m[4], m[3]);
                break;
            default:
                fn_80014660(out, 0.0f, -m[5], m[4]);
                break;
            }
        } else {
            fn_80014524(out, matrix, l2);
        }
    }
}

// squish RangeFit::RangeFit(ColourSet const*, int flags): metric (perceptual flag 0x20), best error = FLT_MAX,
// principal axis of the weighted covariance, endpoints = extreme points along it, clamped to [0,1] and
// snapped to the 5:6:5 grid.
extern "C" TOO_Quant* fn_80014A68(TOO_Quant* self, void* colours, unsigned long flags) {
    fn_80013EE8(self, colours, flags);
    self->vptr = lbl_80449240;
    bool perceptual = (self->flags & 0x20) != 0;
    if (perceptual) {
        self->w = *fn_80014660(TOO_Tmp(TOO_Vec3()), 0.2126f, 0.7152f, 0.0722f);
    } else {
        self->w = *fn_80014480(TOO_Tmp(TOO_Vec3()), 1.0f);
    }
    self->err = 3.4028235e38f;

    const unsigned char* base = (const unsigned char*)self->src;
    long count = *(const long*)base;
    const TOO_Vec3* values = (const TOO_Vec3*)(base + 4);
    const float* weights = (const float*)(base + 0xC4);
    float covariance[6];
    fn_8001427C(covariance, count, values, weights);
    TOO_Vec3 principle;
    fn_80014670(&principle, *(const TOO_Sym3x3*)covariance);

    TOO_Vec3 start;
    fn_80014480(&start, 0.0f);
    TOO_Vec3 end;
    fn_80014480(&end, 0.0f);
    if (count > 0) {
        float min, max;
        start = end = values[0];
        min = max = fn_80014D4C(&values[0], &principle);
        const TOO_Vec3* v;
        for (long i = 1; i < count; i++) {
            v = &values[i];
            float val = fn_80014D4C(v, &principle);
            if (val < min) {
                start = *v;
                min = val;
            } else if (val > max) {
                end = *v;
                max = val;
            }
        }
    }

    TOO_Vec3 one;
    fn_80014480(&one, 1.0f);
    TOO_Vec3 zero;
    fn_80014480(&zero, 0.0f);
    start = Min(one, Max(zero, start));
    end = Min(one, Max(zero, end));

    TOO_Vec3 grid(31.0f, 63.0f, 31.0f);
    TOO_Vec3 gridrcp(0.032258064f, 0.015873017f, 0.032258064f);
    TOO_Vec3 half;
    fn_80014480(&half, 0.5f);
    self->a = Truncate(grid * start + half) * gridrcp;
    self->b = Truncate(grid * end + half) * gridrcp;
    return self;
}

// dot product
extern "C" float fn_80014D4C(const TOO_Vec3* a, const TOO_Vec3* b) {
    return (a->z * b->z) + ((a->x * b->x) + (a->y * b->y));
}

// componentwise min of a and b (references to the smaller component, std::min style)
extern "C" TOO_Vec3 fn_80014D74(const TOO_Vec3* a, const TOO_Vec3* b) {
    const float* pz = (b->z < a->z) ? &b->z : &a->z;
    const float* py = (b->y < a->y) ? &b->y : &a->y;
    const float* px = (b->x < a->x) ? &b->x : &a->x;
    float x = *px, y = *py, z = *pz;
    return TOO_Vec3(x, y, z);
}

// componentwise max of a and b (std::max style)
extern "C" TOO_Vec3 fn_80014DD4(const TOO_Vec3* a, const TOO_Vec3* b) {
    const float* pz = (a->z < b->z) ? &b->z : &a->z;
    const float* py = (a->y < b->y) ? &b->y : &a->y;
    const float* px = (a->x < b->x) ? &b->x : &a->x;
    float x = *px, y = *py, z = *pz;
    return TOO_Vec3(x, y, z);
}

// truncate each component toward zero
extern "C" TOO_Vec3 fn_80014EAC(const TOO_Vec3* src) {
    float z = (src->z > 0.0f) ? (float)floor(src->z) : (float)ceil(src->z);
    float y = (src->y > 0.0f) ? (float)floor(src->y) : (float)ceil(src->y);
    float x = (src->x > 0.0f) ? (float)floor(src->x) : (float)ceil(src->x);
    return TOO_Vec3(x, y, z);
}

// vector copy, returns the destination
extern "C" TOO_Vec3* fn_80014FFC(TOO_Vec3* d, const TOO_Vec3* s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    return d;
}

// block fit with 3 palette colours (a, b, (a+b)/2)  (squish RangeFit::Compress3)
extern "C" void fn_80015018(TOO_Quant* self, unsigned char* out) {
    const unsigned char* base = (const unsigned char*)self->src;
    long count = *(const long*)base;
    const TOO_Vec3* values = (const TOO_Vec3*)(base + 4);
    TOO_Vec3 codes[3];
    codes[0] = self->a;
    codes[1] = self->b;
    codes[2] = 0.5f * self->a + 0.5f * self->b;

    unsigned char closest[16];
    float error = 0.0f;
    for (long i = 0; i < count; i++) {
        float dist = 3.4028235e38f;
        long idx = 0;
        for (long j = 0; j < 3; j++) {
            float d = LengthSquared(self->w * (values[i] - codes[j]));
            if (d < dist) {
                dist = d;
                idx = j;
            }
        }
        closest[i] = (unsigned char)idx;
        error += dist;
    }
    if (error < self->err) {
        unsigned char indices[16];
        fn_8001423C(self->src, closest, indices);
        fn_80013AF8(&self->a, &self->b, indices, out);
        self->err = error;
    }
}

// block fit with 4 palette colours (a, b, (2a+b)/3, (a+2b)/3)  (squish RangeFit::Compress4)
extern "C" void fn_80015278(TOO_Quant* self, unsigned char* out) {
    const unsigned char* base = (const unsigned char*)self->src;
    long count = *(const long*)base;
    const TOO_Vec3* values = (const TOO_Vec3*)(base + 4);
    TOO_Vec3 codes[4];
    codes[0] = self->a;
    codes[1] = self->b;
    codes[2] = 0.6666667f * self->a + 0.33333334f * self->b;
    codes[3] = 0.33333334f * self->a + 0.6666667f * self->b;

    unsigned char closest[16];
    float error = 0.0f;
    for (long i = 0; i < count; i++) {
        float dist = 3.4028235e38f;
        long idx = 0;
        for (long j = 0; j < 4; j++) {
            float d = LengthSquared(self->w * (values[i] - codes[j]));
            if (d < dist) {
                dist = d;
                idx = j;
            }
        }
        closest[i] = (unsigned char)idx;
        error += dist;
    }
    if (error < self->err) {
        unsigned char indices[16];
        fn_8001423C(self->src, closest, indices);
        fn_80013BF8(&self->a, &self->b, indices, out);
        self->err = error;
    }
}

// ---- out of address order: fn_80014E34 / fn_80014F84 / fn_80015200 are called (bl) by fn_80015018 and
// fn_80015278 but would be inlined into them if defined first.
// componentwise product out = a * b
extern "C" TOO_Vec3 fn_80014E34(const TOO_Vec3* a, const TOO_Vec3* b) {
    TOO_Vec3 copy(*a);
    return copy *= *b;
}

// componentwise sum out = a + b
extern "C" TOO_Vec3 fn_80014F84(const TOO_Vec3* a, const TOO_Vec3* b) {
    TOO_Vec3 copy(*a);
    return copy += *b;
}

// componentwise difference out = a - b
extern "C" TOO_Vec3 fn_80015200(const TOO_Vec3* a, const TOO_Vec3* b) {
    TOO_Vec3 copy(*a);
    return copy -= *b;
}

// clamp (int)(0.5 + v) to [0, max]
extern "C" long fn_800154FC(long max, float v) {
    long r = (long)(0.5f + v);
    if (r < 0) {
        r = 0;
    } else if (r > max) {
        r = max;
    }
    return r;
}

// colour-box ctor: source = a, rgb bytes = clamp(255 * channel), best = INT_MAX
extern "C" TOO_Clr2* fn_8001553C(TOO_Clr2* self, void* a, unsigned long b) {
    fn_80013EE8(self, a, b);
    self->vptr = lbl_80449250;
    const TOO_ColSrc* src = (const TOO_ColSrc*)self->src;
    self->rgb[0] = (unsigned char)fn_800154FC(0xFF, 255.0f * src->X());
    self->rgb[1] = (unsigned char)fn_800154FC(0xFF, 255.0f * src->Y());
    self->rgb[2] = (unsigned char)fn_800154FC(0xFF, 255.0f * src->Z());
    self->best = 0x7FFFFFFF;
    return self;
}

// endpoint fit against lookup tables lbl_80423E58 (3 pointers, 6-byte records per channel value, each two 3-byte
// source blocks {start, end, error}); squish SingleColourFit::ComputeEndPoints. The block / index offsets are
// strength-reduced from `index`, the vector temporaries take the ctor's returned pointer.
extern "C" void fn_80015704(TOO_Clr2* self, const unsigned char* const* tbl) {
    self->err = 0x7FFFFFFF;
    for (long index = 0; index < 2; index++) {
        long err = 0;
        const unsigned char* v[3];
        for (long i = 0; i < 3; i++) {
            unsigned char byte = self->rgb[i];
            v[i] = tbl[i] + 6 * byte + 3 * index;
            unsigned char t = v[i][2];
            err += t * t;
        }
        if (err < self->err) {
            TOO_Vec3 lo, hi;
            fn_80014FFC(&self->e0, fn_80014660(&lo, (float)v[0][0] / 31.0f, (float)v[1][0] / 63.0f, (float)v[2][0] / 31.0f));
            fn_80014FFC(&self->e1, fn_80014660(&hi, (float)v[0][1] / 31.0f, (float)v[1][1] / 63.0f, (float)v[2][1] / 31.0f));
            self->idx = (unsigned char)(2 * index);
            self->err = err;
        }
    }
}

// colour-box fit with lbl_80423E58 (quantised to 565) then the block encoder (squish SingleColourFit::Compress3)
extern "C" void fn_800155E4(TOO_Clr2* self, unsigned char* out) {
    TOO_FitTables tbl = lbl_80423E58;
    fn_80015704(self, tbl.t);
    if (self->err < self->best) {
        unsigned char tmp[16];
        fn_8001423C(self->src, &self->idx, tmp);
        fn_80013AF8(&self->e0, &self->e1, tmp, out);
        self->best = self->err;
    }
}

// same as fn_800155E4 with the lbl_80423E64 tables and the second block-encoder helper (Compress4)
extern "C" void fn_80015674(TOO_Clr2* self, unsigned char* out) {
    TOO_FitTables tbl = lbl_80423E64;
    fn_80015704(self, tbl.t);
    if (self->err < self->best) {
        unsigned char tmp[16];
        fn_8001423C(self->src, &self->idx, tmp);
        fn_80013BF8(&self->e0, &self->e1, tmp, out);
        self->best = self->err;
    }
}

// int64 {hi, lo} + 32-bit value (64-bit add with carry, result returned in r3:r4)
struct i64_ {
    unsigned long hi;               // 0x00
    unsigned long lo;               // 0x04
};
i64_ i64_64Add32(i64_ a, unsigned long b) {
    i64_ r;
    *(long long*)&r = *(long long*)&a + b;
    return r;
}

// BV_AABox default ctor: base ctor (kind 2), vtable, zeroed centre (0x10) and extent (0x1C)
extern "C" void* __ct__8BV_AABoxFv(void* self) {
    __ct__17BV_BoundingVolumeFUl(self, 2);
    *(void**)((char*)self + 0x04) = __vt__8BV_AABox;
    fn_8001594C((TOO_Vec3*)((char*)self + 0x10));
    fn_8001594C((TOO_Vec3*)((char*)self + 0x1C));
    return self;
}

// zero a vector
extern "C" void fn_8001594C(TOO_Vec3* v) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

// BV_AABox copy ctor
extern "C" void* __ct__8BV_AABoxFRC8BV_AABox(void* self, const void* src) {
    __ct__17BV_BoundingVolumeFUl(self, 2);
    *(void**)((char*)self + 0x04) = __vt__8BV_AABox;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((TOO_Vec3*)((char*)self + 0x10),
                                              (const TOO_Vec3*)((const char*)src + 0x10));
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((TOO_Vec3*)((char*)self + 0x1C),
                                              (const TOO_Vec3*)((const char*)src + 0x1C));
    return self;
}

// vector assignment
extern "C" TOO_Vec3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(TOO_Vec3* dst, const TOO_Vec3* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    return dst;
}

// BV_AABox ctor from an MTH box: base ctor, vtable, then the virtual Build (slot 2, +0x10) with the box. The vptr
// sits at +4 (after the kind word), so the call goes through a dummy class with a leading non-virtual base.
struct TOO_BVBase { unsigned long kind; };
class TOO_BVBox : public TOO_BVBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void Build(const void* box);
};
extern "C" void* __ct__8BV_AABoxFRC10MTH_tt_Box(void* self, const void* box) {
    __ct__17BV_BoundingVolumeFUl(self, 2);
    *(void**)((char*)self + 0x04) = __vt__8BV_AABox;
    ((TOO_BVBox*)self)->Build(box);
    return self;
}

// TOOdynpool layout: root {pages, count}, page {free head, capacity, used, items}; items are 0x28 bytes whose
// first word is the free-list link.
struct TOO_PoolPage {
    unsigned long head;             // 0x00 free-list head index (0xFFFFFFFF = none)
    unsigned long cap;              // 0x04
    unsigned long used;             // 0x08
    char* items;                    // 0x0C
};
// pooled item: free-list link at +0, vptr at +4 (slot 0xC = deleting destructor)
class TOO_PoolItem {
public:
    unsigned long link;             // 0x00
    virtual void v0();
    virtual void Destroy(long flag);   // vtable +0x0C (slots start at +0x08)
};
struct TOO_PoolRoot {
    TOO_PoolPage** pages;           // 0x00
    long count;                     // 0x04
};

// deleting destructor of a pooled bounding volume: base dtor, then (flag > 0) the TOOdynpool free inlined:
// find the page that owns this, insert the item into the page's sorted free list (bFree), and when the
// page is empty run its inlined destructor (destroys still-live items if used != 0, dead here), free it
// (fn_800403C4) and remove it from the page vector (swap with last, fn_80015C48 = resize).
extern "C" void* fn_80015A34(void* self, short flag) {
    if (self != 0) {
        __dt__17BV_BoundingVolumeFv(self, 0);
        if (flag > 0) {
            unsigned long i;
            TOO_PoolRoot* root = (TOO_PoolRoot*)lbl_8054DB38;
            for (i = 0; i < (unsigned long)root->count; i++) {
                TOO_PoolPage* page;
                unsigned long idx;
                unsigned long cur;
                unsigned long head;
                unsigned long prev;
                char* items;
                bool freed;
                page = root->pages[i];
                items = page->items;
                idx = ((unsigned long)((char*)self - items)) / 0x28;
                if (idx < page->cap) {
                    head = page->head;
                    if (head == 0xFFFFFFFFul || idx < head) {
                        *(unsigned long*)(items + idx * 0x28) = head;
                        page->head = idx;
                    } else {
                        prev = head;
                        cur = *(unsigned long*)(items + prev * 0x28);
                        while (cur != 0xFFFFFFFFul && cur < idx) {
                            prev = cur;
                            cur = *(unsigned long*)(items + cur * 0x28);
                        }
                        *(unsigned long*)(items + prev * 0x28) = idx;
                        *(unsigned long*)(page->items + idx * 0x28) = cur;
                    }
                    page->used--;
                    freed = true;
                } else {
                    freed = false;
                }
                if (freed) {
                    if (page->used == 0) {
                        unsigned long off;
                        unsigned long k;
                        unsigned long fl;
                        TOO_PoolPage* pg = root->pages[i];
                        if (pg != 0 && pg->used != 0) {
                            fl = pg->head;
                            k = 0;
                            off = 0;
                            for (; k < pg->cap; k++, off += 0x28) {
                                if (fl == 0xFFFFFFFFul || k < fl) {
                                    TOO_PoolItem* item = (TOO_PoolItem*)(pg->items + off);
                                    item->Destroy(-1);
                                } else {
                                    fl = *(unsigned long*)(pg->items + fl * 0x28);
                                }
                            }
                            pg->head = 0;
                            pg->used = 0;
                        }
                        fn_800403C4(lbl_804A807C, root->pages[i]);
                        if (i != (unsigned long)(root->count - 1)) {
                            memcpy(&root->pages[i], &root->pages[root->count - 1], 4);
                        }
                        fn_80015C48(root, root->count - 1);
                    }
                    goto done;
                }
            }
            fn_800068C0(lbl_804492D0);
        }
    }
done:
    return self;
}
