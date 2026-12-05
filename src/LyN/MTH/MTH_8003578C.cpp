// MTH cylinder/ellipse/box helpers, bit-set helpers, CRC-32 table and the 4x4 matrix helpers (main.dol 0x8003578C-0x80036638).
#include "LyN/lyn.h"

struct MTH_tt_Cylinder { MTH_tt_Vector3 center; float radius; float height; };   // 0x14
struct MTH_tt_Ellipse { MTH_tt_Vector3 center; MTH_tt_Vector3 radii; };          // 0x18 (radii read first from the stream)
struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24
struct MTH_tt_TrMatrix { char pad[0x90]; };

extern "C" float fn_8002CE54(void* h, long kind, long flags);                  // stream: read one float
extern "C" void fn_8002CE84(void* dst, void* stream, long a, long b);          // stream: read one vector
extern "C" void fn_8002DD9C(void*, void*, unsigned char, const char*);         // stream: align / skip
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);     // set vector from three scalars
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                                // zero vector
extern "C" float fn_80016250(float x);                                         // fabsf
extern "C" float f32_Sqrt__Ff(float x);
extern "C" void fn_8003A818(MTH_tt_Matrix44* out, const MTH_tt_TrMatrix* in);  // TrMatrix -> Matrix44
extern "C" long fn_802AE468();                                                 // rand
extern "C" double fn_802B8444(double x);                                       // asin
extern "C" double fn_802B845C(double base, double exponent);                   // pow
extern "C" int fn_8003C0FC(const char* s);                                     // strlen
extern "C" void* memset(void* p, int c, unsigned long n);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44SetExtra(MTH_tt_Matrix44* m);

extern char lbl_804A7A48[0x28];                  // identity 3x3 with 16-byte rows (filled by MTH_FirstInit)
extern unsigned long au32_CRCTable[256];         // reflected CRC-32 table
extern float MTH_gf32_TableASin[1024];           // asin(i / 1024)
extern MTH_tt_TrMatrix MTH_gt_TrMatrixIdentity;
extern MTH_tt_Matrix44 MTH_gt_Matrix44Identity;
extern double lbl_8054DCC8;                      // 1.5 * 2^52 rounding constant
extern unsigned long lbl_80449B08[4];            // Jacobi pair table {1, 2, 0, 0}

// max / min via fsel (the target uses fsel, not branches)
#define MTH_M_f32_Max(a, b) ((float)__fsel((a) - (b), (a), (b)))

// 0x8003578C: default cylinder: centre 0, radius 1, height 2
// NONMATCHING: 98.1% stores of the three constants are scheduled in a different order
void MTH_SetDefaultCylinder(MTH_tt_Cylinder* c) {
    c->radius = 1.0f;
    c->height = 2.0f;
    c->center.x = 0.0f;
    c->center.y = 0.0f;
    c->center.z = 0.0f;
}

// 0x800357B0: stream load: radius, height, centre, then align; returns the advanced stream pointer
unsigned char* MTH_pu8_LoadCylinderFromBuffer(MTH_tt_Cylinder* c, unsigned char* p) {
    void* s = p;
    c->radius = fn_8002CE54(&s, 2, 0);
    c->height = fn_8002CE54(&s, 2, 0);
    fn_8002CE84(c, &s, 2, 0);
    fn_8002DD9C(0, &s, 1, 0);
    return (unsigned char*)s;
}

// 0x80035830: stream load: radii, centre, then align; returns the advanced stream pointer
unsigned char* MTH_pu8_LoadEllipseFromBuffer(MTH_tt_Ellipse* e, unsigned char* p) {
    void* s = p;
    fn_8002CE84(&e->radii, &s, 2, 0);
    fn_8002CE84(e, &s, 2, 0);
    fn_8002DD9C(0, &s, 1, 0);
    return (unsigned char*)s;
}

// 0x8003589C: axis-aligned box of an ellipse under a transform (flag != 0: scaled by the matrix diagonal)
// NONMATCHING: 92.2% lo = -hi is paired-single (ps_neg) in the target; radius max operands land in other registers
void MTH_ComputeAABoxEllipse(MTH_tt_Ellipse* e, MTH_tt_Box* b, MTH_tt_TrMatrix* tr, unsigned long flag) {
    float x = e->radii.x;
    float y = e->radii.y;
    float z = e->radii.z;
    float r = MTH_M_f32_Max(MTH_M_f32_Max(x, y), z);
    MTH_tt_Vector3 v;
    if (flag != 0) {
        MTH_tt_Matrix44 mt;
        fn_8003A818(&mt, tr);
        r = r * MTH_M_f32_Max(MTH_M_f32_Max(mt.m[0][0], mt.m[1][1]), mt.m[2][2]);
        MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)tr, &e->center);
    } else {
        MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)((char*)tr + 0x40), &e->center);
    }
    fn_80017540(&b->hi, r, r, r);
    b->lo.x = -b->hi.x;
    b->lo.y = -b->hi.y;
    b->lo.z = -b->hi.z;
    MTH_Vec3AddEqual(&b->lo, &v);
    MTH_Vec3AddEqual(&b->hi, &v);
}

// 0x800359B0: reflected CRC-32 table (au32_CRCTable[i] = reverse32(msb_crc(reverse8(i) << 24)))
// NONMATCHING: 93.7% table fill: the polynomial constant stays in a register in the target
void MTH_InitCRC() {
    unsigned long i;
    for (i = 0; i <= 0xFF; i++) {
        unsigned long c = 0;
        unsigned long bit = 0x80;
        unsigned long x = i;
        for (int j = 0; j < 8; j++) {
            if (x & 1) c |= bit;
            bit >>= 1;
            x >>= 1;
        }
        au32_CRCTable[i] = c << 24;
        unsigned long t = au32_CRCTable[i];
        for (int j = 0; j < 8; j++) {
            unsigned long mask = -((t & 0x80000000) != 0);
            t <<= 1;
            t ^= 0x04C11DB7 & mask;
        }
        au32_CRCTable[i] = t;
        unsigned long r = 0;
        bit = 0x80000000;
        for (int j = 0; j < 32; j++) {
            if (t & 1) r |= bit;
            bit >>= 1;
            t >>= 1;
        }
        au32_CRCTable[i] = r;
    }
}

// 0x80035A74: one-time engine setup (identity matrices, asin table, rounding constant, GQRs)
// NONMATCHING: 35.5% identity matrices and the 1.5*2^52 constant are built with paired-single stores in the target; logic checked against the asm
void MTH_FirstInit() {
    lbl_8054DCC8 = 3.0 * fn_802B845C(2.0, 51.0);
    memset(&MTH_gt_TrMatrixIdentity, 0, 0x90);
    float* t = (float*)&MTH_gt_TrMatrixIdentity;
    t[0] = 1.0f;
    t[5] = 1.0f;
    t[10] = 1.0f;
    t[15] = 1.0f;
    t[16] = 1.0f;
    t[21] = 1.0f;
    t[26] = 1.0f;
    t[31] = 1.0f;
    float* m = (float*)&MTH_gt_Matrix44Identity;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[0] = 1.0f;
    m[5] = 1.0f;
    m[10] = 1.0f;
    m[15] = 1.0f;
    float* q = (float*)lbl_804A7A48;
    for (int i = 0; i < 9; i++) q[i] = 0.0f;
    q[0] = 1.0f;
    q[4] = 1.0f;
    q[8] = 1.0f;
    MTH_InitCRC();
    for (unsigned long i = 0; i < 0x400; i++) {
        double x = (double)i * 0.0009765625;
        MTH_gf32_TableASin[i] = (float)fn_802B8444(x);
    }
    register unsigned long g2 = 0x00040004;
    register unsigned long g3 = 0x00050005;
    register unsigned long g4 = 0x00060006;
    register unsigned long g5 = 0x00070007;
    asm {
        mtspr GQR2, g2
        mtspr GQR3, g3
        mtspr GQR4, g4
        mtspr GQR5, g5
    }
}

// 0x80035BF0
// NONMATCHING: 99.1% branch layout of the sign test
long i32_Sign(long x) {
    if (x > 0) return 1;
    if (x >= 0) return 1;
    return -1;
}

// 0x80035C10: random value in [a, b) (a + rand % |b - a|), a when a == b
// NONMATCHING: 99.5% register choice for the rand() result
extern "C" long fn_80035C10(long a, long b) {
    if (a == b) return a;
    long range = b - a;
    long m = range >> 31;
    range = (range ^ m) - m;
    return a + fn_802AE468() % range;
}

// 0x80035C68: clamp v into [lo, hi]
long i32_Limit(long v, long lo, long hi) {
    if (v > hi) return hi;
    if (v < lo) return lo;
    return v;
}

// 0x80035C88: floor(log2(x)) through cntlzw (-1 for x == 0)
long u32_Log2(unsigned long v) {
    register unsigned long a = v;
    register unsigned long n;
    asm {
        cntlzw n, a
    }
    return 31 - n;
}

// 0x80035C94: CRC-32 of a buffer (len < 0: strlen)
// NONMATCHING: 83.9% loop layout and register choice (target keeps only one saved register)
extern "C" unsigned long fn_80035C94(const unsigned char* data, long len) {
    unsigned long crc = 0xFFFFFFFF;
    const unsigned char* p = data;
    long n = len;
    if (n < 0) n = fn_8003C0FC((const char*)data);
    while (n != 0) {
        crc = (crc >> 8) ^ au32_CRCTable[(crc & 0xFF) ^ *p];
        p++;
        n--;
    }
    return crc ^ 0xFFFFFFFF;
}

// 0x80035D14: toggle bit idx
// NONMATCHING: 83.8% register allocation of the word and mask (nor/and in the target)
extern "C" void fn_80035D14(unsigned long* bits, long idx) {
    long w = (idx & ~31L) >> 5;
    unsigned long v = bits[w];
    long m = 1L << (idx & 31);
    if (v & m) {
        bits[w] = v & ~m;
    } else {
        bits[w] = v | m;
    }
}

// 0x80035D58: set bit idx
extern "C" void fn_80035D58(unsigned long* bits, long idx) {
    long w = (idx & ~31L) >> 5;
    bits[w] |= 1UL << (idx & 31);
}

// 0x80035D80: clear bit idx
extern "C" void fn_80035D80(unsigned long* bits, long idx) {
    long w = (idx & ~31L) >> 5;
    long m = 1L << (idx & 31);
    unsigned long v = bits[w];
    bits[w] = v & ~m;
}

// 0x80035DAC: test bit idx
// NONMATCHING: 94.5% register allocation of the word and mask
extern "C" long fn_80035DAC(unsigned long* bits, long idx) {
    long w = (idx & ~31L) >> 5;
    return (bits[w] & (1UL << (idx & 31))) != 0;
}

// 0x80035DD8: clear bits a..b (inclusive)
// NONMATCHING: 87.6% register allocation of the range masks and the zero loop
extern "C" void fn_80035DD8(unsigned long* bits, long a, long b) {
    unsigned long* pa = bits + ((a & ~31L) >> 5);
    unsigned long* pb = bits + ((b & ~31L) >> 5);
    if (pa == pb) {
        long nm = ~((2L << (b & 31)) - (1L << (a & 31)));
        *pa &= nm;
        return;
    }
    *pa &= ~(-(1L << (a & 31)));
    pa++;
    *pb &= ~((2L << (b & 31)) - 1);
    while (pa != pb) {
        *pa = 0;
        pa++;
    }
}

// 0x80035E94: set bits a..b (inclusive)
// NONMATCHING: 86.5% register allocation of the range masks and the store order
extern "C" void fn_80035E94(unsigned long* bits, long a, long b) {
    unsigned long* pa = bits + ((a & ~31L) >> 5);
    unsigned long* pb = bits + ((b & ~31L) >> 5);
    if (pa == pb) {
        *pa |= (2UL << (b & 31)) - (1UL << (a & 31));
        return;
    }
    *pa |= -(1UL << (a & 31));
    pa++;
    *pb |= (2UL << (b & 31)) - 1;
    while (pa != pb) {
        *pa = 0xFFFFFFFF;
        pa++;
    }
}

// 0x80035F40: every id other than key has bit set exactly when want != 0 (and at least one such id)
// NONMATCHING: 97.9% branch layout of the consistency loop
extern "C" long fn_80035F40(unsigned long* bits, const long* ids, const long* want, long n, long key) {
    long seen = 0;
    for (long i = 0; i < n; i++) {
        long id = ids[i];
        if (key == id) continue;
        seen = 1;
        unsigned long set = bits[(id & ~31L) >> 5] & (1UL << (id & 31));
        if (set != 0) {
            if (want[i] == 0) return 0;
        } else {
            if (want[i] != 0) return 0;
        }
    }
    return seen != 0;
}

// 0x80035FC8: some id other than key has bit set equal to (want != 0)
// NONMATCHING: 97.7% branch layout of the any-mismatch loop
extern "C" long fn_80035FC8(unsigned long* bits, const long* ids, const long* want, long n, long key) {
    for (long i = 0; i < n; i++) {
        long id = ids[i];
        if (key == id) continue;
        unsigned long set = bits[(id & ~31L) >> 5] & (1UL << (id & 31));
        if (set != 0) {
            if (want[i] != 0) return 1;
        } else {
            if (want[i] == 0) return 1;
        }
    }
    return 0;
}

// 0x80036044: dst = M * M^T of the upper 3x3 of m
void MTH_Matrix44Mul3x3Transpose(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* m) {
    d->m[0][0] = m->m[0][2] * m->m[0][2] + (m->m[0][0] * m->m[0][0] + m->m[0][1] * m->m[0][1]);
    d->m[0][1] = m->m[0][2] * m->m[1][2] + (m->m[0][0] * m->m[1][0] + m->m[0][1] * m->m[1][1]);
    d->m[0][2] = m->m[0][2] * m->m[2][2] + (m->m[0][0] * m->m[2][0] + m->m[0][1] * m->m[2][1]);
    d->m[1][0] = m->m[1][2] * m->m[0][2] + (m->m[1][0] * m->m[0][0] + m->m[1][1] * m->m[0][1]);
    d->m[1][1] = m->m[1][2] * m->m[1][2] + (m->m[1][0] * m->m[1][0] + m->m[1][1] * m->m[1][1]);
    d->m[1][2] = m->m[1][2] * m->m[2][2] + (m->m[1][0] * m->m[2][0] + m->m[1][1] * m->m[2][1]);
    d->m[2][0] = m->m[2][2] * m->m[0][2] + (m->m[2][0] * m->m[0][0] + m->m[2][1] * m->m[0][1]);
    d->m[2][1] = m->m[2][2] * m->m[1][2] + (m->m[2][0] * m->m[1][0] + m->m[2][1] * m->m[1][1]);
    d->m[2][2] = m->m[2][2] * m->m[2][2] + (m->m[2][0] * m->m[2][0] + m->m[2][1] * m->m[2][1]);
}

// 0x80036120: Jacobi-style one-sweep decomposition of the symmetric 3x3 part of m.
// v receives the rotations (identity-initialised), d the diagonal. Returns 0 when already diagonal.
// NONMATCHING: 89.5% fabs/threshold and loop operand order; the target unrolls the rotation of V with byte offsets
long MTH_Matrix44SpectralDecFast(MTH_tt_Matrix44* v, MTH_tt_Vector3* d, const MTH_tt_Matrix44* m) {
    float* V = (float*)v;
    float* dv = (float*)d;
    V[0] = 1.0f; V[1] = 0.0f; V[2] = 0.0f;
    V[4] = 0.0f; V[5] = 1.0f; V[6] = 0.0f;
    V[8] = 0.0f; V[9] = 0.0f; V[10] = 1.0f;
    dv[0] = m->m[0][0];
    dv[1] = m->m[1][1];
    dv[2] = m->m[2][2];
    float a[3];   // a[0] = m12, a[1] = m20, a[2] = m01
    a[0] = m->m[1][2];
    a[1] = m->m[2][0];
    a[2] = m->m[0][1];
    float s = fn_80016250(a[1]) + fn_80016250(a[0]);
    if (0.0f == fn_80016250(a[2]) + s) {
        return 0;
    }
    for (long k = 2; k >= 0; k--) {
        long p = (long)lbl_80449B08[k];
        long q = (long)lbl_80449B08[p];
        float ak = fn_80016250(a[k]);
        float h100 = 100.0f * ak;
        if (ak > 0.0f) {
            float dd = dv[q] - dv[p];
            float t;
            float adq = fn_80016250(dd);
            if (adq == adq + h100) {
                t = a[k] / dd;
            } else {
                float th = (0.5f * dd) / a[k];
                float sq = f32_Sqrt__Ff(th * th + 1.0f);
                t = 1.0f / (fn_80016250(th) + sq);
                if (th < 0.0f) t = -t;
            }
            float c = 1.0f / f32_Sqrt__Ff(t * t + 1.0f);
            float sn = t * c;
            float tau = sn / (1.0f + c);
            float ta = t * a[k];
            dv[p] = dv[p] - ta;
            a[k] = 0.0f;
            dv[q] = dv[q] + ta;
            float aq = a[q];
            float ap = a[p];
            a[q] = aq - sn * (tau * aq + ap);
            a[p] = ap + sn * (aq - tau * ap);
            for (int row = 2; row >= 0; row--) {
                float vp = V[row * 4 + p];
                float vq = V[row * 4 + q];
                V[row * 4 + p] = vp - sn * (tau * vp + vq);
                V[row * 4 + q] = vq + sn * (vp - tau * vq);
            }
        }
    }
    return 1;
}

// 0x800363B4: sets the homogeneous column of the matrix (m03 = m13 = m23 = 0, m33 = 1)
void MTH_Matrix44SetExtra(MTH_tt_Matrix44* m) {
    m->m[0][3] = 0.0f;
    m->m[1][3] = 0.0f;
    m->m[2][3] = 0.0f;
    m->m[3][3] = 1.0f;
}

// 0x800363D0: out = M^T * diag(1/s) * M for the upper 3x3, translation row zeroed
// NONMATCHING: 68.3% the target spills the scaled products to the stack and fuses the sums differently
void MTH_Matrix44ComposeScaleInverse(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* s) {
    float ix = 1.0f / s->x;
    float iy = 1.0f / s->y;
    float iz = 1.0f / s->z;
    float* M = (float*)m;
    float* O = (float*)out;
    float s00 = M[0] * ix, s01 = M[1] * ix, s02 = M[2] * ix;
    float s10 = M[4] * iy, s11 = M[5] * iy, s12 = M[6] * iy;
    float s20 = M[8] * iz, s21 = M[9] * iz, s22 = M[10] * iz;
    O[0] = (s20 * M[8]) + ((s00 * M[0]) + (s10 * M[4]));
    O[1] = (s20 * M[9]) + ((s00 * M[1]) + (s10 * M[5]));
    O[2] = (s20 * M[10]) + ((s00 * M[2]) + (s10 * M[6]));
    O[4] = (s21 * M[8]) + ((s01 * M[0]) + (s11 * M[4]));
    O[5] = (s21 * M[9]) + ((s01 * M[1]) + (s11 * M[5]));
    O[6] = (s21 * M[10]) + ((s01 * M[2]) + (s11 * M[6]));
    O[8] = (s22 * M[8]) + ((s02 * M[0]) + (s12 * M[4]));
    O[9] = (s22 * M[9]) + ((s02 * M[1]) + (s12 * M[5]));
    O[10] = (s22 * M[10]) + ((s02 * M[2]) + (s12 * M[6]));
    fn_8001594C((MTH_tt_Vector3*)out->m[3]);
    MTH_Matrix44SetExtra(out);
}

// 0x800365CC: diagonal scale matrix
void MTH_Matrix44SetScaleDiag(MTH_tt_Matrix44* m, const MTH_tt_Vector3* s) {
    m->m[0][0] = s->x;
    m->m[0][1] = 0.0f;
    m->m[0][2] = 0.0f;
    m->m[1][0] = 0.0f;
    m->m[1][1] = s->y;
    m->m[1][2] = 0.0f;
    m->m[2][0] = 0.0f;
    m->m[2][1] = 0.0f;
    m->m[2][2] = s->z;
    fn_8001594C((MTH_tt_Vector3*)m->m[3]);
    MTH_Matrix44SetExtra(m);
}
