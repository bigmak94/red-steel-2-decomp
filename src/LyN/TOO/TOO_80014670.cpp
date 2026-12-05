// TOO (tools) PCA / colour-cluster helpers at 0x80014670-0x80015C48 (packet D0210): the symmetric 3x3
// eigen-solver fn_80014670 (trig / double-root cubic, picks the eigenvector through fn_80014524), the
// vector min/max/add/sub/mul helpers, the RGB565 endpoint fit (fn_80015018 / fn_80015278 / fn_80015704),
// the BV_AABox constructors and the BV pool free fn_80015A34.
#include "LyN/lyn.h"

// ---- helpers from other packets (declared only; their bodies live in TOO_80012F04.cpp) ----
extern "C" MTH_tt_Vector3* fn_80014480(MTH_tt_Vector3* v, float s);
extern "C" void fn_80014508(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);
extern "C" MTH_tt_Vector3* fn_80014660(MTH_tt_Vector3* out, float x, float y, float z);
extern "C" void fn_80014524(MTH_tt_Vector3* out, const float* cov, float s);
extern "C" void fn_8001427C(float* cov, long count, const MTH_tt_Vector3* v, const float* w);
extern "C" void fn_8001423C(void* enc, const unsigned char* remap, unsigned char* out);
extern "C" void fn_80013AF8(const MTH_tt_Vector3* c0, const MTH_tt_Vector3* c1, const unsigned char* src, unsigned char* dst);
extern "C" void fn_80013BF8(const MTH_tt_Vector3* c0, const MTH_tt_Vector3* c1, const unsigned char* src, unsigned char* dst);
extern "C" void fn_80013EE8(void* self, void* a, unsigned long b);
extern "C" void __ct__17BV_BoundingVolumeFUl(void* self, unsigned long kind);
extern "C" void __dt__17BV_BoundingVolumeFv(void* self, long flag);
extern "C" void fn_800068C0(const char* msg, ...);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80015C48(void* pool, long idx);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);
extern "C" void __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);
extern "C" double sqrt(double);
extern "C" double sin(double);
extern "C" double cos(double);
extern "C" double floor(double);
extern "C" double ceil(double);
extern "C" double fabs(double);
extern "C" double fn_802B8448(float, float);
extern "C" double fn_802B845C(float, double);

extern char lbl_80449240[];          // BV/TOO quant vtable
extern char lbl_80449250[];          // colour-box vtable
extern char __vt__8BV_AABox[];
extern char lbl_804A807C[];          // TOO heap manager table
extern void* lbl_8054DB38;           // BV_AABox pool root
extern const unsigned char* const lbl_80423E58[3];   // 3 lookup-table pointers (endpoint fit)
extern const unsigned char* const lbl_80423E64[3];
extern const char lbl_804492D0[];   // pool error text

// quantised-colour object: vtable, source pointer, flags, RGB weights (0x0C), endpoints (0x18, 0x24), error (0x30)
struct TOO_Quant {
    void* vptr;                     // 0x00
    void* src;                      // 0x04
    unsigned long flags;            // 0x08
    MTH_tt_Vector3 w;               // 0x0C
    MTH_tt_Vector3 a;               // 0x18
    MTH_tt_Vector3 b;               // 0x24
    float err;                      // 0x30
};

// block-fit colour object: vtable, source, flags, RGB bytes (0x0C), endpoint 0 (0x10), endpoint 1 (0x1C),
// index (0x28), error (0x2C), best (0x30)
struct TOO_Clr2 {
    void* vptr;                     // 0x00
    void* src;                      // 0x04
    unsigned long flags;            // 0x08
    unsigned char rgb[3];           // 0x0C
    MTH_tt_Vector3 e0;              // 0x10
    MTH_tt_Vector3 e1;              // 0x1C
    unsigned char idx;              // 0x28
    long err;                       // 0x2C
    long best;                      // 0x30
};

// colour source as read by fn_8001553C: count, then RGB floats
struct TOO_ColSrc {
    long count;                     // 0x00
    float r, g, b;                  // 0x04, 0x08, 0x0C
};

// vector component helpers (dst, src, src2): min, max, add, sub, mul
extern "C" MTH_tt_Vector3* fn_80014FFC(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void fn_80014D74(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80014DD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80014E34(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80014F84(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015200(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float fn_80014D4C(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80014EAC(MTH_tt_Vector3* out, const MTH_tt_Vector3* src);
extern "C" long fn_800154FC(long max, float v);

// dominant eigenvector of the symmetric 3x3 covariance cov = {a, b, c, d, e, f}
// (matrix [[a b c] [b d e] [c e f]]): cubic in closed form, then fn_80014524 picks the vector.
// NONMATCHING: 67% cubic: branches and eigen selection match, expression order and register use differ
extern "C" void fn_80014670(MTH_tt_Vector3* out, const float* cov) {
    float a = cov[0], b = cov[1], c = cov[2], d = cov[3], e = cov[4], f = cov[5];
    float tr = f + (a + d);
    float t12 = -((e * e) - -((c * c) - -((b * b) - ((d * f) + ((a * d) + (a * f))))));
    float t7 = -((0.33333334f * tr * tr) - t12);
    float t27 = ((tr * (-0.074074075f * tr * tr)) + (0.33333334f * t12 * tr))
              - -((b * (f * b)) - -((c * (d * c)) - -((e * (a * e)) - ((f * (a * d)) + (e * (2.0f * b * c))))));
    float t28 = (0.25f * t27 * t27) + (t7 * (0.037037037f * t7 * t7));

    if (1.1920929e-7f < t28) {
        fn_80014480(out, 1.0f);
        return;
    }
    if (t28 < -1.1920929e-7f) {
        float th = (float)fn_802B8448((float)sqrt(-t28), -0.5f * t27);
        float r = (float)fn_802B845C((float)sqrt((0.25f * t27 * t27) - t28), 0.3333333432674408);
        float c3 = (float)cos(th / 3.0f);
        float s3 = (float)sin(th / 3.0f);
        float l1 = 2.0f * r * c3;
        float v1 = (0.33333334f * tr) + l1;
        float sq3 = (float)sqrt(3.0);
        float t2 = r * ((s3 * sq3) + c3);
        float l2 = (0.33333334f * tr) - t2;
        float l3 = (0.33333334f * tr) - (r * (c3 - (s3 * sq3)));
        float lam = v1;
        if (fabs(l2) > fabs(lam)) lam = l2;
        if (fabs(l3) > fabs(lam)) lam = l3;
        fn_80014524(out, cov, lam);
        return;
    }

    float var2;
    if (t27 < 0.0f) {
        var2 = -(float)fn_802B845C(-0.5f * t27, 0.3333333432674408);
    } else {
        var2 = (float)fn_802B845C(0.5f * t27, 0.3333333432674408);
    }
    float l1 = (0.33333334f * tr) + var2;
    float l2 = (0.33333334f * tr) - (2.0f * var2);
    if (fabs(l1) > fabs(l2)) {
        float L[6];
        L[0] = a - l1;
        L[1] = b;
        L[2] = c;
        L[3] = d - l1;
        L[4] = e;
        L[5] = f - l1;
        long best = 0;
        float bestAbs = fabs(L[0]);
        for (long k = 1; k < 6; k++) {
            float m = fabs(L[k]);
            if (m > bestAbs) {
                bestAbs = m;
                best = k;
            }
        }
        if (best <= 1) {
            fn_80014660(out, -L[1], L[0], 0.0f);
        } else if (best == 3 || best == 4) {
            fn_80014660(out, 0.0f, -L[4], L[3]);
        } else if (best == 2) {
            fn_80014660(out, L[2], 0.0f, -L[0]);
        } else {
            fn_80014660(out, 0.0f, -L[5], L[4]);
        }
        return;
    }
    fn_80014524(out, cov, l2);
}

// quantised-colour object setup: source, flags, weights, endpoints from the colour PCA
// NONMATCHING: 94% register allocation and copy order in the fit loop
extern "C" TOO_Quant* fn_80014A68(TOO_Quant* self, void* a, unsigned long b) {
    fn_80013EE8(self, a, b);
    self->vptr = lbl_80449240;
    MTH_tt_Vector3 t1;
    if ((self->flags & 0x20) != 0) {
        fn_80014FFC(&self->w, fn_80014660(&t1, 0.2126f, 0.7152f, 0.0722f));
    } else {
        fn_80014FFC(&self->w, fn_80014480(&t1, 1.0f));
    }
    const unsigned char* base = (const unsigned char*)self->src;
    long count = *(const long*)base;
    const MTH_tt_Vector3* pts = (const MTH_tt_Vector3*)(base + 4);
    const float* wts = (const float*)(base + 0xC4);
    float cov[6];
    fn_8001427C(cov, count, pts, wts);
    MTH_tt_Vector3 eig;
    fn_80014670(&eig, cov);

    MTH_tt_Vector3 mn, mx;
    if (count > 0) {
        fn_80014FFC(&mn, fn_80014FFC(&mx, &pts[0]));
        float tmax = fn_80014D4C(&pts[0], &eig);
        float tmin = tmax;
        for (long i = 1; i < count; i++) {
            float dd = fn_80014D4C(&pts[i], &eig);
            if (dd < tmin) {
                fn_80014FFC(&mn, &pts[i]);
                tmin = dd;
            } else if (dd > tmax) {
                fn_80014FFC(&mx, &pts[i]);
                tmax = dd;
            }
        }
    }
    MTH_tt_Vector3 one, zero, t80, t8c, t68, t74;
    fn_80014480(&one, 1.0f);
    fn_80014480(&zero, 0.0f);
    fn_80014DD4(&t80, &zero, &mn);
    fn_80014D74(&t8c, &one, &t80);
    fn_80014FFC(&mn, &t8c);
    fn_80014DD4(&t68, &zero, &mx);
    fn_80014D74(&t74, &one, &t68);
    fn_80014FFC(&mx, &t74);

    MTH_tt_Vector3 c31, sc, half;
    fn_80014660(&c31, 31.0f, 63.0f, 31.0f);
    fn_80014660(&sc, 0.032258064f, 0.015873017f, 0.032258064f);
    fn_80014480(&half, 0.5f);
    MTH_tt_Vector3 t38, t44, t50, t5c, t8, t14, t20, t2c;
    fn_80014E34(&t38, &c31, &mn);
    fn_80014F84(&t44, &t38, &half);
    fn_80014EAC(&t50, &t44);
    fn_80014E34(&t5c, &t50, &sc);
    fn_80014FFC(&self->a, &t5c);
    fn_80014E34(&t8, &c31, &mx);
    fn_80014F84(&t14, &t8, &half);
    fn_80014EAC(&t20, &t14);
    fn_80014E34(&t2c, &t20, &sc);
    fn_80014FFC(&self->b, &t2c);
    return self;
}

// dot product
extern "C" float fn_80014D4C(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    return (a->z * b->z) + ((a->x * b->x) + (a->y * b->y));
}

// componentwise min of a and b (the comparison order of the original picks the lower value)
// NONMATCHING: 88% min codegen (compare order)
extern "C" void fn_80014D74(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    const MTH_tt_Vector3* pz = (a->z < b->z) ? a : b;
    const MTH_tt_Vector3* py = (a->y < b->y) ? a : b;
    const MTH_tt_Vector3* px = (a->x < b->x) ? a : b;
    fn_80014660(out, px->x, py->y, pz->z);
}

// componentwise max of a and b
// NONMATCHING: 90% max codegen (compare order)
extern "C" void fn_80014DD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    const MTH_tt_Vector3* pz = (a->z < b->z) ? b : a;
    const MTH_tt_Vector3* py = (a->y < b->y) ? b : a;
    const MTH_tt_Vector3* px = (a->x < b->x) ? b : a;
    fn_80014660(out, px->x, py->y, pz->z);
}

// componentwise product out = a * b
extern "C" void fn_80014E34(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Vector3 t;
    fn_80014508(&t, a);
    t.x = t.x * b->x;
    t.y = t.y * b->y;
    t.z = t.z * b->z;
    fn_80014508(out, &t);
}

// truncate each component toward zero
extern "C" void fn_80014EAC(MTH_tt_Vector3* out, const MTH_tt_Vector3* src) {
    float z = (src->z > 0.0f) ? (float)floor(src->z) : (float)ceil(src->z);
    float y = (src->y > 0.0f) ? (float)floor(src->y) : (float)ceil(src->y);
    float x = (src->x > 0.0f) ? (float)floor(src->x) : (float)ceil(src->x);
    fn_80014660(out, x, y, z);
}

// componentwise sum out = a + b
extern "C" void fn_80014F84(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Vector3 t;
    fn_80014508(&t, a);
    t.x = t.x + b->x;
    t.y = t.y + b->y;
    t.z = t.z + b->z;
    fn_80014508(out, &t);
}

// vector copy, returns the destination
extern "C" MTH_tt_Vector3* fn_80014FFC(MTH_tt_Vector3* d, const MTH_tt_Vector3* s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    return d;
}

// block fit with 3 palette colours (a, b, mid): nearest palette entry per texel, then re-fit the endpoints
// NONMATCHING: 91% copy/scale temporaries differ from the original
extern "C" void fn_80015018(TOO_Quant* self, unsigned char* out) {
    const unsigned char* base = (const unsigned char*)self->src;
    long count = *(const long*)base;
    const MTH_tt_Vector3* pts = (const MTH_tt_Vector3*)(base + 4);
    MTH_tt_Vector3 pal[3];
    fn_80014FFC(&pal[0], &self->a);
    fn_80014FFC(&pal[1], &self->b);
    MTH_tt_Vector3 bh, ah, mid;
    fn_80014508(&bh, &self->b);
    bh.x = bh.x * 0.5f;
    bh.y = bh.y * 0.5f;
    bh.z = bh.z * 0.5f;
    fn_80014508(&ah, &self->a);
    ah.x = ah.x * 0.5f;
    ah.y = ah.y * 0.5f;
    ah.z = ah.z * 0.5f;
    fn_80014F84(&mid, &ah, &bh);
    fn_80014FFC(&pal[2], &mid);

    float total = 0.0f;
    unsigned char idx[16];
    for (long i = 0; i < count; i++) {
        float bestD = 3.4028235e38f;
        long bestK = 0;
        for (long k = 0; k < 3; k++) {
            MTH_tt_Vector3 d, wd;
            fn_80015200(&d, &pts[i], &pal[k]);
            fn_80014E34(&wd, &self->w, &d);
            float dist = fn_80014D4C(&wd, &wd);
            if (dist < bestD) {
                bestD = dist;
                bestK = k;
            }
        }
        total += bestD;
        idx[i] = (unsigned char)bestK;
    }
    if (total < self->err) {
        unsigned char remap[16];
        fn_8001423C(self->src, idx, remap);
        fn_80013AF8(&self->a, &self->b, remap, out);
        self->err = total;
    }
}

// componentwise difference out = a - b
extern "C" void fn_80015200(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Vector3 t;
    fn_80014508(&t, a);
    t.x = t.x - b->x;
    t.y = t.y - b->y;
    t.z = t.z - b->z;
    fn_80014508(out, &t);
}

// block fit with 4 palette colours (a, b, (2a+b)/3, (a+2b)/3)
// NONMATCHING: 83% extra palette copies (values identical), frame layout differs
extern "C" void fn_80015278(TOO_Quant* self, unsigned char* out) {
    const unsigned char* base = (const unsigned char*)self->src;
    long count = *(const long*)base;
    const MTH_tt_Vector3* pts = (const MTH_tt_Vector3*)(base + 4);
    MTH_tt_Vector3 pal[4];
    fn_80014FFC(&pal[0], &self->a);
    fn_80014FFC(&pal[1], &self->b);
    MTH_tt_Vector3 b3, a23, a3, b23;
    fn_80014508(&b3, &self->b);
    b3.x = b3.x * 0.33333334f;
    b3.y = b3.y * 0.33333334f;
    b3.z = b3.z * 0.33333334f;
    fn_80014508(&a23, &self->a);
    a23.x = a23.x * 0.6666667f;
    a23.y = a23.y * 0.6666667f;
    a23.z = a23.z * 0.6666667f;
    fn_80014F84(&pal[2], &a23, &b3);
    fn_80014508(&b23, &self->b);
    b23.x = b23.x * 0.6666667f;
    b23.y = b23.y * 0.6666667f;
    b23.z = b23.z * 0.6666667f;
    fn_80014508(&a3, &self->a);
    a3.x = a3.x * 0.33333334f;
    a3.y = a3.y * 0.33333334f;
    a3.z = a3.z * 0.33333334f;
    fn_80014F84(&pal[3], &a3, &b23);

    float total = 0.0f;
    unsigned char idx[16];
    for (long i = 0; i < count; i++) {
        float bestD = 3.4028235e38f;
        long bestK = 0;
        for (long k = 0; k < 4; k++) {
            MTH_tt_Vector3 d, wd;
            fn_80015200(&d, &pts[i], &pal[k]);
            fn_80014E34(&wd, &self->w, &d);
            float dist = fn_80014D4C(&wd, &wd);
            if (dist < bestD) {
                bestD = dist;
                bestK = k;
            }
        }
        total += bestD;
        idx[i] = (unsigned char)bestK;
    }
    if (total < self->err) {
        unsigned char remap[16];
        fn_8001423C(self->src, idx, remap);
        fn_80013BF8(&self->a, &self->b, remap, out);
        self->err = total;
    }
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
// NONMATCHING: 98% register allocation only
extern "C" TOO_Clr2* fn_8001553C(TOO_Clr2* self, void* a, unsigned long b) {
    fn_80013EE8(self, a, b);
    self->vptr = lbl_80449250;
    const TOO_ColSrc* src = (const TOO_ColSrc*)self->src;
    self->rgb[0] = (unsigned char)fn_800154FC(0xFF, 255.0f * src->r);
    self->rgb[1] = (unsigned char)fn_800154FC(0xFF, 255.0f * src->g);
    self->rgb[2] = (unsigned char)fn_800154FC(0xFF, 255.0f * src->b);
    self->best = 0x7FFFFFFF;
    return self;
}

// endpoint fit against lookup tables lbl_80423E58 (3 pointers, 6-byte records per channel value)
// NONMATCHING: 95% endpoint decode scheduling
extern "C" void fn_80015704(TOO_Clr2* self, const unsigned char* const* tbl) {
    self->err = 0x7FFFFFFF;
    unsigned long passOff = 0;
    unsigned long outIdx = 0;
    for (long pass = 0; pass < 2; pass++) {
        long err = 0;
        const unsigned char* v[3];
        for (long i = 0; i < 3; i++) {
            unsigned char byte = self->rgb[i];
            v[i] = tbl[i] + passOff + 6 * byte;
            unsigned char t = v[i][2];
            err += t * t;
        }
        if (err < self->err) {
            MTH_tt_Vector3 lo, hi;
            fn_80014660(&lo, (float)v[0][0] / 31.0f, (float)v[1][0] / 63.0f, (float)v[2][0] / 31.0f);
            fn_80014FFC(&self->e0, &lo);
            fn_80014660(&hi, (float)v[0][1] / 31.0f, (float)v[1][1] / 63.0f, (float)v[2][1] / 31.0f);
            fn_80014FFC(&self->e1, &hi);
            self->idx = (unsigned char)outIdx;
            self->err = err;
        }
        passOff += 3;
        outIdx += 2;
    }
}

// colour-box fit with lbl_80423E58 (quantised to 565) then the block encoder
// NONMATCHING: 88% table copy and frame layout
extern "C" void fn_800155E4(TOO_Clr2* self, unsigned char* out) {
    const unsigned char* const* lt = lbl_80423E58;
    const unsigned char* tbl[3];
    tbl[0] = lt[0];
    tbl[1] = lt[1];
    tbl[2] = lt[2];
    fn_80015704(self, tbl);
    if (self->err < self->best) {
        unsigned char tmp[16];
        fn_8001423C(self->src, &self->idx, tmp);
        fn_80013AF8(&self->e0, &self->e1, tmp, out);
        self->best = self->err;
    }
}

// same as fn_800155E4 with the lbl_80423E64 tables and the second block-encoder helper
// NONMATCHING: 88% table copy and frame layout
extern "C" void fn_80015674(TOO_Clr2* self, unsigned char* out) {
    const unsigned char* const* lt = lbl_80423E64;
    const unsigned char* tbl[3];
    tbl[0] = lt[0];
    tbl[1] = lt[1];
    tbl[2] = lt[2];
    fn_80015704(self, tbl);
    if (self->err < self->best) {
        unsigned char tmp[16];
        fn_8001423C(self->src, &self->idx, tmp);
        fn_80013BF8(&self->e0, &self->e1, tmp, out);
        self->best = self->err;
    }
}

// int64 {hi, lo} += 32-bit value (carry chain; the result lives in stack temporaries in the original)
struct TOO_i64 { unsigned long hi; unsigned long lo; };
// NONMATCHING: 82% carry chain codegen (addc/addze)
extern "C" void i64_64Add32__F4i64_Ul(TOO_i64* self, unsigned long v) {
    volatile TOO_i64 t;
    unsigned long long sum = ((unsigned long long)self->hi << 32 | self->lo) + v;
    t.lo = (unsigned long)sum;
    t.hi = (unsigned long)(sum >> 32);
}

// BV_AABox default ctor: base ctor (kind 2), vtable, zeroed centre (0x10) and extent (0x1C)
extern "C" void* __ct__8BV_AABoxFv(void* self) {
    __ct__17BV_BoundingVolumeFUl(self, 2);
    *(void**)((char*)self + 0x04) = __vt__8BV_AABox;
    fn_8001594C((MTH_tt_Vector3*)((char*)self + 0x10));
    fn_8001594C((MTH_tt_Vector3*)((char*)self + 0x1C));
    return self;
}

// zero a vector
extern "C" void fn_8001594C(MTH_tt_Vector3* v) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

// BV_AABox copy ctor
extern "C" void* __ct__8BV_AABoxFRC8BV_AABox(void* self, const void* src) {
    __ct__17BV_BoundingVolumeFUl(self, 2);
    *(void**)((char*)self + 0x04) = __vt__8BV_AABox;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)self + 0x10),
                                              (const MTH_tt_Vector3*)((const char*)src + 0x10));
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)self + 0x1C),
                                              (const MTH_tt_Vector3*)((const char*)src + 0x1C));
    return self;
}

// vector assignment
extern "C" void __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

// BV_AABox ctor from an MTH box: base ctor, vtable, then the virtual Build (slot 4) with the box
// NONMATCHING: 94% vtable call scheduling
extern "C" void* __ct__8BV_AABoxFRC10MTH_tt_Box(void* self, const void* box) {
    __ct__17BV_BoundingVolumeFUl(self, 2);
    *(void**)((char*)self + 0x04) = __vt__8BV_AABox;
    void** vt = *(void***)self;
    typedef void (*BuildFn)(void*, const void*);
    ((BuildFn)vt[4])(self, box);
    return self;
}

// TOOdynpool free: find the page that owns p, return the item to the page's sorted free list, and free
// the page (fn_800403C4) once it is empty. Pool layout: root {pages, count}, page {free head, capacity,
// used, items}; items are 0x28 bytes whose first word is the free-list link.
struct TOO_PoolPage {
    unsigned long head;             // 0x00 free-list head index (0xFFFFFFFF = none)
    unsigned long cap;              // 0x04
    unsigned long used;             // 0x08
    char* items;                    // 0x0C
};
struct TOO_PoolRoot {
    TOO_PoolPage** pages;           // 0x00
    long count;                     // 0x04
};

// NONMATCHING: 88% pool free: frame layout and dead walk scheduling
extern "C" void* fn_80015A34(void* arg0, short arg1) {
    if (arg0 == 0) return arg0;
    __dt__17BV_BoundingVolumeFv(arg0, 0);
    if (arg1 <= 0) return arg0;
    TOO_PoolRoot* root = (TOO_PoolRoot*)lbl_8054DB38;
    unsigned long i = 0;
    while (i < (unsigned long)root->count) {
        TOO_PoolPage* page = root->pages[i];
        unsigned long idx = ((unsigned long)((char*)arg0 - page->items)) / 0x28;
        bool freed = false;
        if (idx < page->cap) {
            unsigned long head = page->head;
            if (head == 0xFFFFFFFFul || idx < head) {
                *(unsigned long*)(page->items + idx * 0x28) = head;
                page->head = idx;
            } else {
                unsigned long prev = head;
                unsigned long cur = *(unsigned long*)(page->items + prev * 0x28);
                while (cur != 0xFFFFFFFFul && cur < idx) {
                    prev = cur;
                    cur = *(unsigned long*)(page->items + prev * 0x28);
                }
                *(unsigned long*)(page->items + prev * 0x28) = idx;
                *(unsigned long*)(page->items + idx * 0x28) = cur;
            }
            page->used = page->used - 1;
            freed = true;
        }
        if (freed) {
            if (page->used != 0) return arg0;
            // destroy the live items that are still in the page (walks the sorted free list)
            if (page != 0 && page->used != 0) {
                unsigned long fl = page->head;
                unsigned long k = 0;
                unsigned long off = 0;
                for (; k < page->cap; k++) {
                    if (fl == 0xFFFFFFFFul || k < fl) {
                        char* item = page->items + off;
                        void** vt = *(void***)(item + 4);
                        typedef void (*DelFn)(void*, long);
                        ((DelFn)vt[3])(item, -1);
                    } else {
                        fl = *(unsigned long*)(page->items + fl * 0x28);
                    }
                    off += 0x28;
                }
                page->head = 0;
                page->used = 0;
            }
            fn_800403C4(lbl_804A807C, root->pages[i]);
            if (i != (unsigned long)(root->count - 1)) {
                memcpy(&root->pages[i], &root->pages[root->count - 1], 4);
            }
            fn_80015C48(root, root->count - 1);
            return arg0;
        }
        i++;
    }
    fn_800068C0(lbl_804492D0);
    return arg0;
}
