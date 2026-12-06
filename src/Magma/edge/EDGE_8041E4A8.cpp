#include "mgm_mode_edge.h"

// edgeAnim (Sony EDGE animation library built by Ubisoft). A joint pose is three vec4 rows (0x30 bytes):
// row 0 = rotation quaternion (x, y, z, w), row 1 = translation, row 2 = scale. Row 1 element 3 is never read or written.
struct EdgeAnimJoint { float r0[4]; float r1[4]; float r2[4]; };
// Mirror entry: two joint indices and one flag byte per component (bits 0-1 row-1 index, bit 3 negate row 1,
// bits 4-5 row-0 index, bit 7 negate row 0).
struct EdgeAnimMirror { unsigned short a; unsigned short b; unsigned long flags; };

extern float lbl_8054F060;   // 0.0
extern float lbl_8054F078;   // 1.0
extern float lbl_8054F080;   // -1.0
extern float lbl_8054F0DC;   // 0.5 (rounding)
extern float lbl_8054F1B0;   // 255.0
extern float lbl_8054F3CC;   // 0.999 (slerp threshold)
extern float lbl_80551498;   // 1/255
extern "C" double sin(double);
extern "C" double fn_802B8440(double);   // acos

// Swaps the row-0 and row-1 components of two joints, with the sign bits of each component.
// NONMATCHING: 59% loop shape (2x2 unrolled entries, row-2 copy through the stack is a no-op); logic verified
extern "C" void _edgeAnimMirrorJoints(EdgeAnimJoint* joints, void* unused, EdgeAnimMirror* m, unsigned long count) {
    for (unsigned long i = 0; i < count; i++, m++) {
        EdgeAnimJoint* ja = &joints[m->a];
        EdgeAnimJoint* jb = &joints[m->b];
        unsigned long f = m->flags;
        float a0[4], b0[4], a1[4], b1[4];
        for (int e = 0; e < 4; e++) {
            unsigned long k1 = f & 3;
            unsigned long k2 = (f >> 4) & 3;
            float va0 = ja->r0[k2], vb0 = jb->r0[k2];
            float va1 = ja->r1[k1], vb1 = jb->r1[k1];
            if (f & 0x80) { va0 = -va0; vb0 = -vb0; }
            if (f & 0x08) { va1 = -va1; vb1 = -vb1; }
            a0[e] = va0; b0[e] = vb0; a1[e] = va1; b1[e] = vb1;
            f >>= 8;
        }
        for (int j = 0; j < 4; j++) {
            ja->r0[j] = b0[3 - j];
            jb->r0[j] = a0[3 - j];
        }
        for (int j = 0; j < 3; j++) {
            ja->r1[j] = b1[3 - j];
            jb->r1[j] = a1[3 - j];
        }
    }
}

// Blends two float vectors of user data (count entries) with the blend flags.
// NONMATCHING: 75% register allocation (target keeps six callee-saved regs live, FP fusion differs); logic verified
extern "C" void edgeAnimBlendUserLinear(float* out, unsigned char* outFlags, float* a, unsigned char* flagsA,
                                        float* b, unsigned char* flagsB, unsigned char* flagsC,
                                        unsigned long count, float t) {
    for (unsigned long i = 0; i < count; i++) {
        unsigned long fa = flagsA ? flagsA[i] : 0xFF;
        unsigned long fb = flagsB ? flagsB[i] : 0xFF;
        unsigned long fc = flagsC ? flagsC[i] : 0;
        float v = lbl_8054F060;
        unsigned long fo = 0;
        bool na = fa != 0;
        bool nb = fb != 0;
        if (na && nb) {
            float wa = lbl_80551498 * (float)fa;
            float wb = lbl_80551498 * (float)fb;
            float r;
            if (wb > wa) r = ((wb - wa) + t * wa) / wb;
            else r = (t * wb) / wa;
            float blend = (1.0f - r) * wa + r * wb;
            int iq = (int)(lbl_8054F0DC + lbl_8054F1B0 * blend);
            if (iq < 0) fo = 0;
            else {
                fo = 0xFF;
                if (iq <= 0xFF) fo = iq;
            }
            v = a[i] + r * (b[i] - a[i]);
        } else if (na) {
            v = a[i];
            fo = fa;
        } else if (nb) {
            v = b[i];
            fo = fb;
        }
        if (fc & 1) {
            if (v > lbl_8054F078) v = lbl_8054F078;
            else v = (v >= 0.0f) ? v : lbl_8054F060;
        }
        out[i] = v;
        outFlags[i] = (unsigned char)fo;
    }
}

// Relative blend of user data: bit 1 of flagsC takes min/max with the reference, mode 0x11 subtracts it.
// NONMATCHING: 76% register allocation and branch layout of the min/max and clamp paths; logic verified
extern "C" void edgeAnimBlendUserRelative(float* out, unsigned char* outFlags, float* a, unsigned char* flagsA,
                                          float* ref, unsigned char* flagsR, unsigned char* flagsC,
                                          unsigned long mode, float t, unsigned long count) {
    bool m11 = (mode == 0x11);
    bool m10 = (mode == 0x10) || m11;
    for (unsigned long i = 0; i < count; i++) {
        unsigned long fa = flagsA ? flagsA[i] : 0xFF;
        unsigned long fb = flagsR ? flagsR[i] : 0xFF;
        unsigned long fc = flagsC ? flagsC[i] : 0;
        bool clampOut = (fc & 1) != 0;
        bool clampIn = (fc & 2) != 0;
        float v = lbl_8054F060;
        unsigned long fo = 0;
        bool na = fa != 0;
        bool nb = fb != 0;
        if (na && nb) {
            float x = a[i];
            float r = ref[i];
            if (clampIn) {
                if (m11) {
                    if (!(x < r)) x = r;
                } else {
                    if (r >= x) x = r;
                }
            } else {
                float w = lbl_80551498 * (float)fb;
                if (!m10) w = w * t;
                else w = lbl_8054F078;
                if (m11) r = -r;
                float dr = w * r;
                x = x + dr;
            }
            v = x;
            unsigned long s = fa + fb;
            fo = (s > 0xFF) ? 0xFF : (unsigned char)s;
        } else if (na && !m11) {
            v = a[i];
            fo = fa;
        } else if (nb && m10 && !m11) {
            v = ref[i];
            fo = fb;
        }
        if (clampOut) {
            if (v > lbl_8054F078) v = lbl_8054F078;
            else v = (v >= 0.0f) ? v : lbl_8054F060;
        }
        out[i] = v;
        outFlags[i] = (unsigned char)fo;
    }
}

// Linear blend of joint poses: row 0 (quaternion) slerps, rows 1 and 2 lerp; the flag byte is the blended weight.
// NONMATCHING: 18% FP register pressure (original keeps f14-f31 live, slerp order); logic verified
extern "C" void edgeAnimBlendJointsLinear(EdgeAnimJoint* out, unsigned char* outFlags, EdgeAnimJoint* a, unsigned char* flagsA,
                                          EdgeAnimJoint* b, unsigned char* flagsB, unsigned long count, float t) {
    for (unsigned long i = 0; i < count; i++) {
        unsigned long fa = flagsA ? flagsA[i] : 0xFF;
        unsigned long fb = flagsB ? flagsB[i] : 0xFF;
        EdgeAnimJoint* ja = &a[i];
        EdgeAnimJoint* jb = &b[i];
        EdgeAnimJoint* o = &out[i];
        if (fa != 0 && fb != 0) {
            float wa = lbl_80551498 * (float)fa;
            float wb = lbl_80551498 * (float)fb;
            float r;
            if (wb > wa) r = ((wb - wa) + t * wa) / wb;
            else r = (t * wb) / wa;
            float blend = (1.0f - r) * wa + r * wb;
            outFlags[i] = (unsigned char)(int)(lbl_8054F0DC + lbl_8054F1B0 * blend);

            float A[4] = { ja->r0[0], ja->r0[1], ja->r0[2], ja->r0[3] };
            float dot = ja->r0[0] * jb->r0[0] + ja->r0[1] * jb->r0[1] + ja->r0[2] * jb->r0[2] + ja->r0[3] * jb->r0[3];
            if (dot < lbl_8054F060) {
                A[0] = -A[0]; A[1] = -A[1]; A[2] = -A[2]; A[3] = -A[3];
                dot = -dot;
            }
            float wA, wB;
            if (dot < lbl_8054F3CC) {
                float theta = (float)fn_802B8440((double)dot);
                float inv = 1.0f / (float)sin((double)theta);
                wA = inv * (float)sin((double)((1.0f - r) * theta));
                wB = inv * (float)sin((double)(r * theta));
            } else {
                wA = 1.0f - r;
                wB = r;
            }
            for (int k = 0; k < 4; k++) o->r0[k] = A[k] * wA + jb->r0[k] * wB;
            for (int k = 0; k < 3; k++) o->r1[k] = ja->r1[k] + r * (jb->r1[k] - ja->r1[k]);
            for (int k = 0; k < 4; k++) o->r2[k] = ja->r2[k] + r * (jb->r2[k] - ja->r2[k]);
        } else if (fa != 0) {
            for (int k = 0; k < 4; k++) o->r0[k] = ja->r0[k];
            for (int k = 0; k < 3; k++) o->r1[k] = ja->r1[k];
            for (int k = 0; k < 4; k++) o->r2[k] = ja->r2[k];
            outFlags[i] = (unsigned char)fa;
        } else if (fb != 0) {
            for (int k = 0; k < 4; k++) o->r0[k] = jb->r0[k];
            for (int k = 0; k < 3; k++) o->r1[k] = jb->r1[k];
            for (int k = 0; k < 4; k++) o->r2[k] = jb->r2[k];
            outFlags[i] = (unsigned char)fb;
        } else {
            outFlags[i] = 0;
        }
    }
}

// Relative blend of joint poses against a reference pose. Mode 0x11: conj(ref) * x and ratio scales,
// otherwise x * ref and product scales; modes 0x10/0x11 use full weight.
// NONMATCHING: 40% FP scheduling and stack temporaries of the quaternion product; logic verified
extern "C" void edgeAnimBlendJointsRelative(EdgeAnimJoint* out, unsigned char* outFlags, EdgeAnimJoint* a, unsigned char* flagsA,
                                            EdgeAnimJoint* ref, unsigned char* flagsR, unsigned long mode, unsigned long count, float t) {
    bool m10 = (mode == 0x10) || (mode == 0x11);
    bool m11 = (mode == 0x11);
    for (unsigned long i = 0; i < count; i++) {
        unsigned long fa = flagsA ? flagsA[i] : 0xFF;
        unsigned long fb = flagsR ? flagsR[i] : 0xFF;
        EdgeAnimJoint* X = &a[i];
        EdgeAnimJoint* R = &ref[i];
        EdgeAnimJoint* o = &out[i];
        if (fa != 0 && fb != 0) {
            float wr = lbl_80551498 * (float)fb;
            float te = m10 ? lbl_8054F078 : wr * t;
            float x0 = X->r0[0], x1 = X->r0[1], x2 = X->r0[2], x3 = X->r0[3];
            float r0 = R->r0[0], r1 = R->r0[1], r2 = R->r0[2], r3 = R->r0[3];
            float Q[4];
            if (m11) {
                Q[0] = r3 * x0 - r0 * x3 - r1 * x2 + r2 * x1;
                Q[1] = r3 * x1 + r0 * x2 - r1 * x3 - r2 * x0;
                Q[2] = r3 * x2 - r0 * x1 + r1 * x0 - r2 * x3;
                Q[3] = r3 * x3 + r0 * x0 + r1 * x1 + r2 * x2;
            } else {
                Q[0] = x3 * r0 + x0 * r3 + x1 * r2 - x2 * r1;
                Q[1] = x3 * r1 - x0 * r2 + x1 * r3 + x2 * r0;
                Q[2] = x3 * r2 + x0 * r1 - x1 * r0 + x2 * r3;
                Q[3] = x3 * r3 - x0 * r0 - x1 * r1 - x2 * r2;
            }
            float S[4];
            for (int k = 0; k < 4; k++) S[k] = m11 ? X->r2[k] / R->r2[k] : X->r2[k] * R->r2[k];
            float s = m11 ? lbl_8054F080 : lbl_8054F078;
            float sum[3];
            for (int k = 0; k < 3; k++) sum[k] = X->r1[k] + (R->r1[k] - lbl_8054F060) * s;

            float A[4] = { x0, x1, x2, x3 };
            float dot = x0 * Q[0] + x1 * Q[1] + x2 * Q[2] + x3 * Q[3];
            if (dot < lbl_8054F060) {
                A[0] = -A[0]; A[1] = -A[1]; A[2] = -A[2]; A[3] = -A[3];
                dot = -dot;
            }
            float wA, wB;
            if (dot < lbl_8054F3CC) {
                float theta = (float)fn_802B8440((double)dot);
                float inv = 1.0f / (float)sin((double)theta);
                wA = inv * (float)sin((double)((1.0f - te) * theta));
                wB = inv * (float)sin((double)(te * theta));
            } else {
                wA = 1.0f - te;
                wB = te;
            }
            for (int k = 0; k < 4; k++) o->r0[k] = A[k] * wA + Q[k] * wB;
            for (int k = 0; k < 3; k++) o->r1[k] = X->r1[k] + te * (sum[k] - X->r1[k]);
            for (int k = 0; k < 4; k++) o->r2[k] = X->r2[k] + te * (S[k] - X->r2[k]);
            unsigned long s2 = fa + fb;
            outFlags[i] = (unsigned char)((s2 > 0xFF) ? 0xFF : s2);
        } else if (fa != 0 && !m11) {
            for (int k = 0; k < 4; k++) o->r0[k] = X->r0[k];
            for (int k = 0; k < 3; k++) o->r1[k] = X->r1[k];
            for (int k = 0; k < 4; k++) o->r2[k] = X->r2[k];
            outFlags[i] = (unsigned char)fa;
        } else if (fb != 0 && m10 && !m11) {
            for (int k = 0; k < 4; k++) o->r0[k] = R->r0[k];
            for (int k = 0; k < 3; k++) o->r1[k] = R->r1[k];
            for (int k = 0; k < 4; k++) o->r2[k] = R->r2[k];
            outFlags[i] = (unsigned char)fb;
        } else {
            outFlags[i] = 0;
        }
    }
}
