// K3D basic camera at 0x802A282C-0x802A39D4 (part of the renderer TU): matrix reset, the camera object
// (SetMatrix/SetTranslation/SetPerspective/ComputeTrMatrix/projection helpers, accessors).
// K3D_BasicCamera layout: +0x00 MTH_tt_Matrix44 mat (row 0 = X axis, row 1 = Y, row 2 = Z, row 3 = translation at
// +0x30), +0x40 inverse matrix (transpose of the rotation part, translation = R^T t), +0x80 flags (bit0 =
// perspective, bit28 = inverse dirty/valid), +0x84 field of vision (clamped 0.05..2.8), +0x88 iso zoom.
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;
struct MTH_tt_Box;

extern char MTH_gt_Matrix44Identity[0x40];
extern char lbl_804A807C[0x480];   // engine heap (fn_80007368 / fn_800400DC / fn_800403C4)
extern void* lbl_8054E178;         // K3D state object (viewport words at +0x860/+0x870)
extern float lbl_8054F060;      // 0.0f
extern float lbl_8054F078;      // 1.0f
extern float lbl_8054F4D0;      // 0.05f (lower clamp of the field of vision)
extern float lbl_805500F8;      // 2.8f  (upper clamp of the field of vision)

extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_80036CC0(void* dst, const void* src);       // 4x4 matrix copy
extern "C" void fn_8003A7FC(void* dst, const void* src);       // 3-float vector copy
extern "C" void MTH_Matrix44SetExtra__FP15MTH_tt_Matrix44(MTH_tt_Matrix44* m);
extern "C" void MTH_Matrix44SetIdentity__FP15MTH_tt_Matrix44(MTH_tt_Matrix44* m);
extern "C" void MTH_Matrix44Vec3TransformEqual__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44(MTH_tt_Vector3* v, const MTH_tt_Matrix44* m);
extern "C" void MTH_TrMatrixSetRotation__FP15MTH_tt_TrMatrixPC15MTH_tt_Matrix44(MTH_tt_TrMatrix* t, const MTH_tt_Matrix44* m);

// 12-byte vector at byte offset 'off' of a struct pointer (used for copies of raw fields).
#define CAM_VEC_AT(p, off) ((MTH_tt_Vector3*)((char*)(p) + (off)))
#define CAM_CVEC_AT(p, off) ((const MTH_tt_Vector3*)((const char*)(p) + (off)))

class K3D_BasicCamera {
public:
    void SetMatrix(const MTH_tt_Matrix44* m);
    void SetTranslation(const MTH_tt_Vector3* t);
    void SetPerspective(unsigned long p);
    void ComputeTrMatrix(MTH_tt_TrMatrix& out) const;
    unsigned long b_IsPerspective() const;
    long BV3Dto2DRect_4IA(const MTH_tt_Box* box, const MTH_tt_TrMatrix* m, float a, float b, float c, float d,
                          MTH_tt_Vector3* lo, MTH_tt_Vector3* hi) const;
    MTH_tt_Matrix44 mat;            // +0x00
    MTH_tt_Matrix44 inv;            // +0x40
    unsigned long flags80;          // +0x80
    float f84;                      // +0x84 field of vision
    float f88;                      // +0x88 iso zoom
};

// Matrix reset: copy the identity matrix, then set the 2x2 block of the Y/Z axes (rotation of 90 degrees about X).
// R4 name: K3D_BasicCamera::Matrix44SetIdentity(MTH_tt_Matrix44*) (inferred).
// NONMATCHING: 98.1% constant-load scheduling only (logic verified)
extern "C" void fn_802A282C(void* m) {
    memcpy(m, MTH_gt_Matrix44Identity, 0x40);
    float zero = lbl_8054F060;
    float neg = -1.0f;
    float one = lbl_8054F078;
    float* f = (float*)m;
    f[0x14 / 4] = zero;
    f[0x18 / 4] = neg;
    f[0x24 / 4] = one;
    f[0x28 / 4] = zero;
}

// Rebuilds the inverse matrix (+0x40) from the camera matrix (+0x00): transposed rotation, translation = R^T t,
// then sets flag 0x10000000 (inverse valid). Called after every matrix or translation change.
extern "C" void fn_802A2880(K3D_BasicCamera* self) {
    register float* _d = (float*)((char*)self + 0x40);
    MTH_Matrix44SetExtra__FP15MTH_tt_Matrix44((MTH_tt_Matrix44*)_d);
    // Transpose of the 3x3 part with paired-single merges (asm: the compiler does not emit ps_merge itself).
    register const float* _s = (const float*)self;
    asm {
        psq_l f0, 0x0(_s), 0, 0
        psq_l f1, 0x10(_s), 0, 0
        psq_l f2, 0x8(_s), 0, 0
        ps_merge00 f4, f0, f1
        psq_l f3, 0x18(_s), 0, 0
        ps_merge11 f1, f0, f1
        psq_l f0, 0x20(_s), 0, 0
        psq_st f4, 0x0(_d), 0, 0
        ps_merge00 f4, f2, f3
        psq_st f1, 0x10(_d), 0, 0
        ps_merge11 f1, f0, f0
        psq_l f2, 0x28(_s), 0, 0
        psq_st f4, 0x20(_d), 0, 0
        stfs f0, 0x8(_d)
        stfs f1, 0x18(_d)
        stfs f2, 0x28(_d)
    }
    fn_8003A7FC(_d + 12, (char*)self + 0x30);
    MTH_Matrix44Vec3TransformEqual__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44((MTH_tt_Vector3*)(_d + 12), (MTH_tt_Matrix44*)_d);
    self->flags80 = self->flags80 | 0x10000000;
}

// Sets the camera matrix from a source view record: row 3 = src+0x80, row 0 = src+0x40, row 1 = src+0x60,
// row 2 = src+0x50 (the rows are built inside the temporary matrix), then the inverse is rebuilt.
extern "C" void fn_802A2920(K3D_BasicCamera* self, const void* src) {
    MTH_tt_Matrix44 m;
    MTH_M_VecCopy(CAM_VEC_AT(&m, 0x30), CAM_CVEC_AT(src, 0x80));
    MTH_Matrix44SetExtra__FP15MTH_tt_Matrix44(&m);
    MTH_M_VecCopy(CAM_VEC_AT(&m, 0x20), CAM_CVEC_AT(src, 0x50));
    fn_8003A7FC(CAM_VEC_AT(&m, 0x10), CAM_CVEC_AT(src, 0x60));
    MTH_M_VecCopy(CAM_VEC_AT(&m, 0x00), CAM_CVEC_AT(src, 0x40));
    fn_80036CC0(self, &m);
    fn_802A2880(self);
}

// R4 exact: K3D_BasicCamera::SetMatrix(const MTH_tt_Matrix44*)
void K3D_BasicCamera::SetMatrix(const MTH_tt_Matrix44* m) {
    fn_80036CC0(this, m);
    fn_802A2880(this);
}

// R4 exact: K3D_BasicCamera::SetTranslation(const MTH_tt_Vector3*)
void K3D_BasicCamera::SetTranslation(const MTH_tt_Vector3* t) {
    MTH_tt_Vector3* d = (MTH_tt_Vector3*)((char*)this + 0x30);
    d->x = t->x;
    d->y = t->y;
    d->z = t->z;
    fn_802A2880(this);
}

// R4 exact: K3D_BasicCamera::SetPerspective(unsigned long). Sets or clears flag bit 0 (no-op when unchanged).
void K3D_BasicCamera::SetPerspective(unsigned long p) {
    if (p != 0) {
        if (flags80 & 1) return;
    }
    if (p == 0) {
        if (!(flags80 & 1)) return;
    }
    if (p != 0) flags80 = flags80 | 1;
    else flags80 = flags80 & ~1UL;
}

// R4 exact: K3D_BasicCamera::ComputeTrMatrix(MTH_tt_TrMatrix&) const. Builds the transform record: 4x4 rows 0..2
// from the camera matrix, a set of 1.0 entries, the translation at +0x80, then the rotation part.
// NONMATCHING: 73.7% paired-single copy scheduling and float register choice (logic verified)
void K3D_BasicCamera::ComputeTrMatrix(MTH_tt_TrMatrix& out) const {
    // m is the rotation matrix built from rows: row 0 = X axis, row 1 = this+0x20, row 2 = Y axis (+0x10).
    MTH_tt_Matrix44 m;
    MTH_Matrix44SetIdentity__FP15MTH_tt_Matrix44(&m);
    fn_8003A7FC(CAM_VEC_AT(&m, 0x20), CAM_CVEC_AT(this, 0x10));
    MTH_M_VecCopy(CAM_VEC_AT(&m, 0x10), CAM_CVEC_AT(this, 0x20));
    MTH_M_VecCopy(CAM_VEC_AT(&m, 0x00), CAM_CVEC_AT(this, 0x00));
    memset(&out, 0, 0x90);
    float one = lbl_8054F078;
    float* o = (float*)&out;
    o[0x7c / 4] = one;
    o[0x68 / 4] = one;
    o[0x54 / 4] = one;
    o[0x40 / 4] = one;
    o[0x3c / 4] = one;
    o[0x28 / 4] = one;
    o[0x14 / 4] = one;
    o[0x00 / 4] = one;
    MTH_M_VecCopy(CAM_VEC_AT(&out, 0x80), CAM_CVEC_AT(this, 0x30));
    MTH_TrMatrixSetRotation__FP15MTH_tt_TrMatrixPC15MTH_tt_Matrix44(&out, &m);
}

// Accessors (R4 inferred names): each returns an address inside the camera or reads/writes one float.
extern "C" MTH_tt_Matrix44* fn_802A2B1C(K3D_BasicCamera* self) { return &self->mat; }
extern "C" MTH_tt_Vector3* fn_802A2B20(K3D_BasicCamera* self) { return CAM_VEC_AT(self, 0x30); }
extern "C" MTH_tt_Vector3* fn_802A2B28(K3D_BasicCamera* self) { return CAM_VEC_AT(self, 0x00); }
extern "C" MTH_tt_Vector3* fn_802A2B2C(K3D_BasicCamera* self) { return CAM_VEC_AT(self, 0x10); }
extern "C" MTH_tt_Vector3* fn_802A2B34(K3D_BasicCamera* self) { return CAM_VEC_AT(self, 0x20); }
extern "C" float fn_802A2B3C(K3D_BasicCamera* self) { return self->f84; }
// Clamps the field of vision to [0.05, 2.8] and stores it at +0x84.
extern "C" void fn_802A2B44(K3D_BasicCamera* self, float f) {
    float v;
    if (f < lbl_8054F4D0) v = lbl_8054F4D0;
    else if (f > lbl_805500F8) v = lbl_805500F8;
    else v = f;
    self->f84 = v;
}
extern "C" float fn_802A2B70(K3D_BasicCamera* self) { return self->f88; }
extern "C" void fn_802A2B78(K3D_BasicCamera* self, float f) { self->f88 = f; }
// Returns whether bit 0 of +0x80 (perspective) is set. R4 exact: K3D_BasicCamera::b_IsPerspective() const.
unsigned long K3D_BasicCamera::b_IsPerspective() const {
    return flags80 & 1;
}
extern "C" MTH_tt_Matrix44* fn_802A2B8C(K3D_BasicCamera* self) { return &self->inv; }

// 3D -> 2D projection of a world point (out = in transformed by the inverse matrix, then perspective or iso
// projection into the viewport). K3D_S fields: +0x860 flag, +0x870 viewport width (unsigned). R4 exact (named):
// K3D_BasicCamera::Cam3Dto2D_4IA(float, float, float, float, MTH_tt_Vector3*, const MTH_tt_Vector3*, unsigned long) const
extern "C" void MTH_Matrix44Vertex3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* in);
extern "C" float fn_80282E9C(void* k3d);
extern "C" unsigned long fn_802A61DC(float f);     // float -> unsigned (__cvt_fp2unsigned)
extern "C" double tan(double x);
extern float lbl_8054F0DC;      // 0.5f
extern float lbl_8054F8F0;      // (the sentinel written to x and y when the point is behind the camera)

// NONMATCHING: 75.9% register allocation and scheduling of the projection (logic verified against asm)
extern "C" void fn_802A2B94(K3D_BasicCamera* self, MTH_tt_Vector3* out, const MTH_tt_Vector3* in, unsigned long flag,
                            float farg0, float farg1, float farg2, float farg3) {
    unsigned long r29 = fn_802A61DC(lbl_8054F0DC + (float)*(unsigned long*)((char*)lbl_8054E178 + 0x870) / fn_80282E9C(lbl_8054E178));
    MTH_Matrix44Vertex3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(out, &self->inv, in);
    if (flag != 0) {
        if (out->z <= lbl_8054F060) {
            out->y = lbl_8054F8F0;
            out->x = lbl_8054F8F0;
            return;
        }
    }
    unsigned long r26 = fn_802A61DC(farg3 * (float)r29) >> 1;
    unsigned long wv = *(unsigned long*)((char*)lbl_8054E178 + 0x870);
    unsigned long r3 = fn_802A61DC(farg2 * (float)wv) >> 1;
    float var_f31;
    if (*(long*)((char*)lbl_8054E178 + 0x860) != 0) var_f31 = (float)r26;
    else var_f31 = (float)r3;
    long var_r26 = (long)(farg0 * (float)wv);
    long var_r28 = (long)(farg2 * (float)wv);
    long var_r27 = (long)(farg3 * (float)r29);
    long var_r29 = (long)(farg1 * (float)r29);
    float temp_f30 = (float)var_r26 + (((float)var_r28 * lbl_8054F0DC) + lbl_8054F0DC);
    float temp_f29 = (float)var_r29 + (((float)var_r27 * lbl_8054F0DC) + lbl_8054F0DC);
    if (var_r26 < 0) {
        long t = var_r26 * 2;
        var_r26 = 0;
        var_r28 += t;
    }
    if (var_r29 < 0) {
        long t2 = var_r29 * 2;
        var_r29 = 0;
        var_r27 += t2;
    }
    if ((self->flags80 & 1) != 0) {
        float z = out->z;
        float temp_f31 = var_f31 / (float)tan(self->f84 * lbl_8054F0DC);
        if (z != lbl_8054F060) {
            out->z = lbl_8054F078 / z;
        }
        float iz = out->z;
        out->x = ((temp_f31 * (out->x * iz)) + temp_f30 - (float)var_r26) / (float)var_r28;
        out->y = ((temp_f31 * (out->y * iz)) + temp_f29 - (float)var_r29) / (float)var_r27;
        return;
    }
    float temp_f31_2 = var_f31 / self->f88;
    if (out->z != lbl_8054F060) {
        out->z = lbl_8054F078 / out->z;
    }
    out->x = (((out->x * temp_f31_2) + temp_f30) - (float)var_r26) / (float)var_r28;
    out->y = (((out->y * temp_f31_2) + temp_f29) - (float)var_r29) / (float)var_r27;
}

// 2D -> 3D: unprojects a viewport point (in.x, in.y, depth in.z) through the projection and transforms the
// resulting camera-space direction with the camera matrix (+0x00) into out. R4 exact (named):
// K3D_BasicCamera::Cam2Dto3D_4IA(float, float, float, float, MTH_tt_Vector3*, const MTH_tt_Vector3*) const
// NONMATCHING: 70.8% register allocation and scheduling of the unprojection (logic verified against asm)
extern "C" void fn_802A2F68(K3D_BasicCamera* self, MTH_tt_Vector3* out, const MTH_tt_Vector3* in,
                            float farg0, float farg1, float farg2, float farg3) {
    unsigned long vw = *(unsigned long*)((char*)lbl_8054E178 + 0x870);
    unsigned long r3 = fn_802A61DC(lbl_8054F0DC + ((float)vw / fn_80282E9C(lbl_8054E178)));
    unsigned long r28 = fn_802A61DC((lbl_8054F0DC * (farg3 * (float)r3)) + lbl_8054F0DC);
    unsigned long r3b = fn_802A61DC((lbl_8054F0DC * (farg2 * (float)vw)) + lbl_8054F0DC);
    float var_f31;
    if (*(long*)((char*)lbl_8054E178 + 0x860) != 0) var_f31 = (float)r28;
    else var_f31 = (float)r3b;
    unsigned long wv = *(unsigned long*)((char*)lbl_8054E178 + 0x870);
    long var_r4 = (long)(farg0 * (float)wv);
    long var_r3 = (long)(farg2 * (float)wv);
    long var_r5 = (long)(farg3 * (float)r3);
    long var_r6 = (long)(farg1 * (float)r3);
    float temp_f30 = (float)var_r4 + (((float)var_r3 * lbl_8054F0DC) + lbl_8054F0DC);
    float temp_f29 = (float)var_r6 + (((float)var_r5 * lbl_8054F0DC) + lbl_8054F0DC);
    if (var_r4 < 0) {
        long t = var_r4 * 2;
        var_r4 = 0;
        var_r3 += t;
    }
    if (var_r6 < 0) {
        long t2 = var_r6 * 2;
        var_r6 = 0;
        var_r5 += t2;
    }
    float x2 = (in->x * (float)var_r3) + (float)var_r4;
    float y2 = (in->y * (float)var_r5) + (float)var_r6;
    MTH_tt_Vector3 p;
    if ((self->flags80 & 1) != 0) {
        float temp_f31 = var_f31 / (float)tan(self->f84 * lbl_8054F0DC);
        float q = in->z / temp_f31;
        p.z = in->z;
        p.x = (x2 - temp_f30) * q;
        p.y = (y2 - temp_f29) * q;
    } else {
        float temp_f31_2 = var_f31 / self->f88;
        p.z = in->z;
        p.x = (x2 - temp_f30) / temp_f31_2;
        p.y = (y2 - temp_f29) / temp_f31_2;
    }
    MTH_Matrix44Vertex3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(out, (const MTH_tt_Matrix44*)self, &p);
}

// Box (MTH_tt_Box at +0x0C lo / +0x18 hi) -> 8 corners (centre +- half extents) transformed by the TrMatrix,
// projected with fn_802A2B94; returns non-zero when a corner lies in the normalised screen rect with z > 0, and
// widens lo (+FLT_MAX start) / hi (-FLT_MAX start) to the projected extents. Corner sign table from the asm.
// NONMATCHING: 78.5% corner init copied from a hoisted asm loop, box loads recomputed per use, scheduling differs (logic verified)
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float s);
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Matrix44Vertex3TransformArray__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3Ul(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* in, unsigned long n);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern float lbl_8054F158;      // +FLT_MAX (initial lo)
extern float lbl_8054F200;      // -FLT_MAX (initial hi)

long K3D_BasicCamera::BV3Dto2DRect_4IA(const MTH_tt_Box* box, const MTH_tt_TrMatrix* m, float a, float b, float c, float d,
                                       MTH_tt_Vector3* lo, MTH_tt_Vector3* hi) const {
    MTH_tt_Vector3 half;
    fn_80010CE0(&half, (const MTH_tt_Vector3*)((const char*)box + 0x18), (const MTH_tt_Vector3*)((const char*)box + 0x0C));
    fn_800865BC(&half, lbl_8054F0DC);
    MTH_tt_Vector3 ctr;
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&ctr, (const MTH_tt_Vector3*)((const char*)box + 0x0C), &half);
    // Matrix44 copy of the TrMatrix 4x4 part, with row 3 (translation) replaced by the TrMatrix translation (+0x80).
    MTH_tt_Matrix44 tm;
    fn_80036CC0(&tm, m);
    MTH_M_VecCopy(CAM_VEC_AT(&tm, 0x30), CAM_CVEC_AT(m, 0x80));
    MTH_tt_Vector3 cn[8];
    {
        register const MTH_tt_Vector3* cs = &ctr;
        register float pv0, pv1;
        asm { psq_l pv0, 0(cs), 0, 0; psq_l pv1, 8(cs), 1, 0 }
        for (unsigned long i = 0; i < 8; i++) {
            register MTH_tt_Vector3* cd = &cn[i];
            asm { psq_st pv0, 0(cd), 0, 0; psq_st pv1, 8(cd), 1, 0 }
        }
    }
    float hx = half.x, hy = half.y, hz = half.z;
    cn[0].x = cn[0].x - hx; cn[0].y = cn[0].y - hy; cn[0].z = cn[0].z - hz;
    cn[1].x = cn[1].x - hx; cn[1].y = cn[1].y - hy; cn[1].z = cn[1].z + hz;
    cn[2].x = cn[2].x - hx; cn[2].y = cn[2].y + hy; cn[2].z = cn[2].z + hz;
    cn[3].x = cn[3].x - hx; cn[3].y = cn[3].y + hy; cn[3].z = cn[3].z - hz;
    cn[4].x = cn[4].x + hx; cn[4].y = cn[4].y - hy; cn[4].z = cn[4].z - hz;
    cn[5].x = cn[5].x - hx; cn[5].y = cn[5].y - hy; cn[5].z = cn[5].z + hz;
    cn[6].x = cn[6].x + hx; cn[6].y = cn[6].y - hy; cn[6].z = cn[6].z + hz;
    cn[7].x = cn[7].x + hx; cn[7].y = cn[7].y + hy; cn[7].z = cn[7].z + hz;
    MTH_tt_Vector3 wc[8];
    MTH_Matrix44Vertex3TransformArray__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3Ul(wc, &tm, cn, 8);
    fn_80017540(hi, lbl_8054F200, lbl_8054F200, lbl_8054F200);
    fn_80017540(lo, lbl_8054F158, lbl_8054F158, lbl_8054F158);
    MTH_tt_Vector3 pj[8];
    for (unsigned long i = 0; i < 8; i++) {
        fn_802A2B94(const_cast<K3D_BasicCamera*>(this), &pj[i], &wc[i], 0, a, b, c, d);
        if (pj[i].z != lbl_8054F060) pj[i].z = __fres(pj[i].z);
    }
    long count = 0;
    for (unsigned long i = 0; i < 8; i++) {
        float x = pj[i].x;
        if (x >= lbl_8054F060) {
            if (x <= lbl_8054F078) {
                float y = pj[i].y;
                if (y >= lbl_8054F060) {
                    if (y <= lbl_8054F078 && pj[i].z > lbl_8054F060) count += 1;
                }
            }
        }
        if (lo->x >= pj[i].x) lo->x = pj[i].x;
        if (lo->y >= pj[i].y) lo->y = pj[i].y;
        if (lo->z >= pj[i].z) lo->z = pj[i].z;
        if (hi->x <= pj[i].x) hi->x = pj[i].x;
        if (hi->y <= pj[i].y) hi->y = pj[i].y;
        if (hi->z <= pj[i].z) hi->z = pj[i].z;
    }
    return count != 0;
}

// ---- UniqueNormalArray (singleton): quantised unit-normal table, 255 entries x 3 bytes at +0x00 ----------
// +0x00 table pointer, +0x04 init flag (1 = the table is built). The global instance is lbl_8054E228.
class UniqueNormalArray {
public:
    static UniqueNormalArray* po_GetInstance();
    static void DestroyInstance();
    unsigned char* table;           // +0x00
    long f04;                       // +0x04
};

extern char lbl_8042DEB8[];         // lookup name for fn_8002F8E4
extern MTH_tt_Vector3 lbl_8042D2C0[];   // unique normal table (255 entries)
extern float lbl_8054FDA8;          // 64.0f (quantisation scale)
extern UniqueNormalArray* lbl_8054E228;

extern "C" long fn_8002F8E4(const char* name, unsigned long* out);
extern "C" char* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void* fn_800401B0(void* heap, unsigned long count, unsigned long size, void* pool);
extern "C" void fn_800403C4(void* heap, void* p);

// Constructor: when the lookup says the table is needed, allocates it and fills 255 quantised normals
// (x, y, z scaled by 64 and truncated to bytes). R4 exact: UniqueNormalArray::UniqueNormalArray().
// NONMATCHING: 83.7% table fill uses ps_muls0 via asm, byte-store masking and register order differ (logic verified)
extern "C" UniqueNormalArray* __ct__17UniqueNormalArrayFv(UniqueNormalArray* self) {
    unsigned long ok;
    long r = fn_8002F8E4(lbl_8042DEB8, &ok);
    if (ok == 0) r = 0;
    long need = (r == 0);
    self->f04 = need;
    if (need != 0) {
        char* heap = fn_80007368(lbl_804A807C);
        void* pool = *(void**)(heap + 0x24);
        self->table = (unsigned char*)fn_800401B0(lbl_804A807C, 0x2FD, 0x20, pool);
        register float sc = lbl_8054FDA8;
        unsigned long j = 0;
        for (unsigned long i = 0; i < 0xFF; i++) {
            register const MTH_tt_Vector3* vp = &lbl_8042D2C0[i];
            MTH_tt_Vector3 s;
            register MTH_tt_Vector3* dst = &s;
            register float p0, p1;
            asm {
                psq_l p0, 0(vp), 0, 0
                psq_l p1, 8(vp), 1, 0
                ps_muls0 p0, p0, sc
                ps_muls0 p1, p1, sc
                psq_st p0, 0(dst), 0, 0
                psq_st p1, 8(dst), 1, 0
            }
            unsigned char* t = self->table + j;
            t[0] = (unsigned char)(int)s.x;
            t[1] = (unsigned char)(int)s.y;
            t[2] = (unsigned char)(int)s.z;
            j += 3;
        }
    } else {
        self->table = 0;
    }
    return self;
}

// Deleting destructor: frees the table, and the object itself when del > 0. R4 exact: ~UniqueNormalArray().
extern "C" UniqueNormalArray* __dt__17UniqueNormalArrayFv(UniqueNormalArray* self, short del) {
    if (self != 0) {
        fn_800403C4(lbl_804A807C, self->table);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Singleton accessor: creates the instance on first use. R4 exact: UniqueNormalArray::po_GetInstance().
UniqueNormalArray* UniqueNormalArray::po_GetInstance() {
    if (lbl_8054E228 == 0) {
        char* heap = fn_80007368(lbl_804A807C);
        void* pool = *(void**)(heap + 0x24);
        UniqueNormalArray* p = (UniqueNormalArray*)fn_800400DC(lbl_804A807C, 8, pool);
        if (p != 0) p = __ct__17UniqueNormalArrayFv(p);
        lbl_8054E228 = p;
    }
    return lbl_8054E228;
}

// R4 exact: UniqueNormalArray::DestroyInstance().
void UniqueNormalArray::DestroyInstance() {
    if (lbl_8054E228 != 0) {
        __dt__17UniqueNormalArrayFv(lbl_8054E228, 1);
        lbl_8054E228 = 0;
    }
}
