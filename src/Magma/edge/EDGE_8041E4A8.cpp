#include "mgm_mode_edge.h"
#pragma fp_contract off

// edgeAnim (Sony EDGE animation library built by Ubisoft). A joint pose is three vec4 rows (0x30 bytes):
// row 0 = rotation quaternion (x, y, z, w), row 1 = translation (element 3 is never read or written),
// row 2 = scale. The library is compiled with -fp_contract off (no fmadds) and scheduling on.
struct EdgeAnimJoint { float r0[4]; float r1[4]; float r2[4]; };
// Mirror entry: two joint indices and one flag byte per component (bits 0-1 row-1 index, bit 3 negate row 1,
// bits 4-5 row-0 index, bit 7 negate row 0).
struct EdgeAnimMirror { unsigned short a; unsigned short b; unsigned long flags; };

extern float lbl_8054F060;   // 0.0
extern float lbl_8054F078;   // 1.0
extern float lbl_8054F080;   // -1.0
extern float lbl_8054F0DC;   // 0.5 (rounding)
extern float lbl_8054F1B0;   // 255.0
extern float lbl_80551498;   // 1/255
extern "C" double sin(double);
extern "C" double fn_802B8440(double);   // acos

// NONMATCHING: 84% scheduling/FP register order of the unrolled mirror loop; logic verified
extern "C" void _edgeAnimMirrorJoints(EdgeAnimJoint* joints, void* unused, EdgeAnimMirror* m, int count) {
    for (int i = 0; i < count; i++, m++) {
        unsigned long f = m->flags;
        EdgeAnimJoint* ja = &joints[m->a];
        EdgeAnimJoint* jb = &joints[m->b];
        float b2[4], b1[4], b0[4], a2[4], a1[4], a0[4];
        for (int k = 0; k < 4; k++) b2[k] = jb->r2[k];
        for (int k = 0; k < 4; k++) a2[k] = ja->r2[k];
        for (int e = 3; e >= 0; e--) {
            unsigned long n1, n2;
            float va1, vb1, va0, ta, vb0, tb;
            va1 = ja->r1[f & 3]; vb1 = jb->r1[f & 3]; va0 = ja->r0[(f >> 4) & 3]; ta = va1; vb0 = jb->r0[(f >> 4) & 3]; tb = vb1; n2 = (f >> 4) & 0xF; n1 = f & 0xF;
            if (n2 & 8) { va0 = -va0; vb0 = -vb0; }
            if (n1 & 8) { ta = -va1; tb = -vb1; }
            b0[e] = va0;
            a0[e] = vb0;
            b1[e] = ta;
            a1[e] = tb;
            f >>= 8;
        }
        for (int k = 0; k < 4; k++) ja->r0[k] = a0[k];
        for (int k = 0; k < 3; k++) ja->r1[k] = a1[k];
        for (int k = 0; k < 4; k++) ja->r2[k] = a2[k];
        for (int k = 0; k < 4; k++) jb->r0[k] = b0[k];
        for (int k = 0; k < 3; k++) jb->r1[k] = b1[k];
        for (int k = 0; k < 4; k++) jb->r2[k] = b2[k];
    }
}

// NONMATCHING: 86% FP/GPR register allocation; logic verified
extern "C" void edgeAnimBlendJointsLinear(EdgeAnimJoint* out, unsigned char* outFlags, EdgeAnimJoint* a, unsigned char* flagsA,
                                          EdgeAnimJoint* b, unsigned char* flagsB, unsigned long count, float t) {
    unsigned char* hA = flagsA;
    unsigned char* hB = flagsB;
    for (; count != 0; count--) {
        unsigned long fa = hA ? *flagsA : 0xFF;
        unsigned long fb = hB ? *flagsB : 0xFF;
        bool na = fa != 0;
        bool nb = fb != 0;
        if (na && nb) {
            float wa = 0.003921569f * (float)fa;
            float wb = 0.003921569f * (float)fb;
            float r;
            if (wb > wa) r = ((wb - wa) + t * wa) / wb;
            else r = (t * wb) / wa;
            float wA = 1.0f - r;
            float blend = wA * wa + r * wb;
            float q = 0.5f + 255.0f * blend;
            float b0 = b->r0[0], a0 = a->r0[0], b1 = b->r0[1], a1 = a->r0[1];
            float b2 = b->r0[2], a2 = a->r0[2], b3 = b->r0[3], a3 = a->r0[3];
            float dot = a0 * b0 + a1 * b1 + a2 * b2 + a3 * b3;
            float wB;
            if (dot < 0.0f) {
                a0 = -a0; a1 = -a1; a2 = -a2; a3 = -a3;
                dot = -dot;
            }
            if (dot < 0.999f) {
                float theta = (float)fn_802B8440((double)dot);
                float inv = 1.0f / (float)sin((double)theta);
                wA = inv * (float)sin((double)(wA * theta));
                wB = inv * (float)sin((double)(r * theta));
            } else {
                wB = r;
            }
            float o0 = a0 * wA + b0 * wB;
            float o1 = a1 * wA + b1 * wB;
            float o2 = a2 * wA + b2 * wB;
            float o3 = a3 * wA + b3 * wB;
            float o4 = a->r1[0] + (b->r1[0] - a->r1[0]) * r;
            float o5 = a->r1[1] + (b->r1[1] - a->r1[1]) * r;
            float o6 = a->r1[2] + (b->r1[2] - a->r1[2]) * r;
            float o8 = a->r2[0] + (b->r2[0] - a->r2[0]) * r;
            float o9 = a->r2[1] + (b->r2[1] - a->r2[1]) * r;
            float o10 = a->r2[2] + (b->r2[2] - a->r2[2]) * r;
            float o11 = a->r2[3] + (b->r2[3] - a->r2[3]) * r;
            out->r0[0] = o0; out->r0[1] = o1; out->r0[2] = o2; out->r0[3] = o3;
            out->r1[0] = o4; out->r1[1] = o5; out->r1[2] = o6;
            out->r2[0] = o8; out->r2[1] = o9; out->r2[2] = o10; out->r2[3] = o11;
            *outFlags = (unsigned char)(int)q;
        } else if (na) {
            for (int k = 0; k < 4; k++) out->r0[k] = a->r0[k];
            for (int k = 0; k < 3; k++) out->r1[k] = a->r1[k];
            for (int k = 0; k < 4; k++) out->r2[k] = a->r2[k];
            *outFlags = (unsigned char)fa;
        } else if (nb) {
            for (int k = 0; k < 4; k++) out->r0[k] = b->r0[k];
            for (int k = 0; k < 3; k++) out->r1[k] = b->r1[k];
            for (int k = 0; k < 4; k++) out->r2[k] = b->r2[k];
            *outFlags = (unsigned char)fb;
        } else {
            *outFlags = 0;
        }
        a++; flagsA++; b++; flagsB++; out++; outFlags++;
    }
}

// Relative blend of joint poses against a reference pose. Mode 0x11: conj(ref) * x and ratio scales,
// otherwise x * ref and product scales; modes 0x10/0x11 use full weight.
// NONMATCHING: 82% register allocation / scheduling of the quaternion product and slerp; logic verified
extern "C" void edgeAnimBlendJointsRelative(EdgeAnimJoint* out, unsigned char* outFlags, EdgeAnimJoint* a, unsigned char* flagsA,
                                            EdgeAnimJoint* ref, unsigned char* flagsR, long mode, unsigned long count, float t) {
    float zero = lbl_8054F060;
    bool m11 = (mode == 0x11);
    bool m10 = (mode == 0x10) || (mode == 0x11);
    unsigned char* hA = flagsA;
    unsigned char* hR = flagsR;
    for (; count != 0; count--) {
        unsigned long fa = hA ? *flagsA : 0xFF;
        unsigned long fb = hR ? *flagsR : 0xFF;
        EdgeAnimJoint* X = a;
        EdgeAnimJoint* R = ref;
        EdgeAnimJoint* o = out;
        bool na = fa != 0;
        bool nb = fb != 0;
        if (na && nb) {
            float wr = 0.003921569f * (float)fb;
            float te = m10 ? 1.0f : wr * t;
            float Qc[4], Qn[4];
            float* q;
            if (m11) {
                float a0 = -R->r0[0], a1 = -R->r0[1], a2 = -R->r0[2], a3 = R->r0[3];
                float b3 = X->r0[3], b0 = X->r0[0], b1 = X->r0[1], b2 = X->r0[2];
                Qc[0] = a3 * b0 + a0 * b3 + a1 * b2 - a2 * b1;
                Qc[1] = a3 * b1 + a1 * b3 + a2 * b0 - a0 * b2;
                Qc[2] = a3 * b2 + a2 * b3 + a0 * b1 - a1 * b0;
                Qc[3] = a3 * b3 - a0 * b0 - a1 * b1 - a2 * b2;
                q = Qc;
            } else {
                float R0 = R->r0[0], x0 = X->r0[0], R3 = R->r0[3], x3 = X->r0[3];
                float R1 = R->r0[1], x1 = X->r0[1], R2 = R->r0[2], x2 = X->r0[2];
                Qn[0] = x3 * R0 + x0 * R3 + x1 * R2 - x2 * R1;
                Qn[1] = x3 * R1 + x1 * R3 + x2 * R0 - x0 * R2;
                Qn[2] = x3 * R2 + x2 * R3 + x0 * R1 - x1 * R0;
                Qn[3] = x3 * R3 - x0 * R0 - x1 * R1 - x2 * R2;
                q = Qn;
            }
            float q0 = q[0], q1 = q[1], q2 = q[2], q3 = q[3];
            float d2 = R->r1[2] - zero, d1 = R->r1[1] - zero, d0 = R->r1[0] - zero;
            float m2 = d2 * (m11 ? -1.0f : 1.0f);
            float m1 = d1 * (m11 ? -1.0f : 1.0f);
            float m0 = d0 * (m11 ? -1.0f : 1.0f);
            float sum2 = m2 + X->r1[2];
            float sum1 = m1 + X->r1[1];
            float sum0 = m0 + X->r1[0];
            float Sd[4], Sm[4];
            float* S;
            if (m11) {
                float d3 = X->r2[3] / R->r2[3];
                float d2s = X->r2[2] / R->r2[2];
                float d1s = X->r2[1] / R->r2[1];
                float d0s = X->r2[0] / R->r2[0];
                Sd[0] = d0s; Sd[1] = d1s; Sd[2] = d2s; Sd[3] = d3;
                S = Sd;
            } else {
                float p3 = X->r2[3] * R->r2[3];
                float p2 = X->r2[2] * R->r2[2];
                float p1 = X->r2[1] * R->r2[1];
                float p0 = X->r2[0] * R->r2[0];
                Sm[0] = p0; Sm[1] = p1; Sm[2] = p2; Sm[3] = p3;
                S = Sm;
            }
            float A0 = X->r0[0], A1 = X->r0[1], A2 = X->r0[2], A3 = X->r0[3];
            float sc0 = S[0], sc1 = S[1], sc2 = S[2], sc3 = S[3];
            float dot = A0 * q0 + A1 * q1 + A2 * q2 + A3 * q3;
            if (dot < zero) {
                A3 = -A3; A2 = -A2; A1 = -A1; dot = -dot; A0 = -A0;
            }
            float wA, wB;
            if (dot < 0.999f) {
                float theta = (float)fn_802B8440((double)dot);
                float inv = 1.0f / (float)sin((double)theta);
                wA = inv * (float)sin((double)((1.0f - te) * theta));
                wB = inv * (float)sin((double)(te * theta));
            } else {
                wA = 1.0f - te;
                wB = te;
            }
            o->r0[0] = A0 * wA + q0 * wB;
            o->r0[1] = A1 * wA + q1 * wB;
            o->r0[2] = A2 * wA + q2 * wB;
            o->r0[3] = A3 * wA + q3 * wB;
            o->r1[0] = X->r1[0] + (sum0 - X->r1[0]) * te;
            o->r1[1] = X->r1[1] + (sum1 - X->r1[1]) * te;
            o->r1[2] = X->r1[2] + (sum2 - X->r1[2]) * te;
            o->r2[0] = X->r2[0] + (sc0 - X->r2[0]) * te;
            o->r2[1] = X->r2[1] + (sc1 - X->r2[1]) * te;
            o->r2[2] = X->r2[2] + (sc2 - X->r2[2]) * te;
            o->r2[3] = X->r2[3] + (sc3 - X->r2[3]) * te;
            unsigned long s2 = fa + fb;
            *outFlags = (unsigned char)((s2 > 0xFF) ? 0xFF : s2);
        } else if (na && !m11) {
            for (int k = 0; k < 4; k++) o->r0[k] = X->r0[k];
            for (int k = 0; k < 3; k++) o->r1[k] = X->r1[k];
            for (int k = 0; k < 4; k++) o->r2[k] = X->r2[k];
            *outFlags = (unsigned char)fa;
        } else if (nb && m10 && !m11) {
            for (int k = 0; k < 4; k++) o->r0[k] = R->r0[k];
            for (int k = 0; k < 3; k++) o->r1[k] = R->r1[k];
            for (int k = 0; k < 4; k++) o->r2[k] = R->r2[k];
            *outFlags = (unsigned char)fb;
        } else {
            *outFlags = 0;
        }
        a++; flagsA++; ref++; flagsR++; out++; outFlags++;
    }
}

// NONMATCHING: 95% register allocation; logic verified
extern "C" void edgeAnimBlendUserLinear(float* out, unsigned char* outFlags, float* a, unsigned char* flagsA,
                                        float* b, unsigned char* flagsB, unsigned char* flagsC,
                                        long count, float t) {
    unsigned char* hA = flagsA;
    unsigned char* hB = flagsB;
    unsigned char* hC = flagsC;
    for (long i = 0; i != count; i++) {
        bool nb;
        unsigned long fo;
        bool clamp;
        unsigned long fb;
        unsigned long fc;
        bool na;
        unsigned long fa;
        fa = hA ? *flagsA : 0xFF;
        fb = hB ? *flagsB : 0xFF;
        fc = hC ? *flagsC : 0;
        clamp = (fc & 1) != 0;
        float v = 0.0f;
        na = fa != 0;
        nb = fb != 0;
        if (na && nb) {
            float wa = 0.003921569f * (float)fa;
            float wb = 0.003921569f * (float)fb;
            float r;
            if (wb > wa) r = ((wb - wa) + t * wa) / wb;
            else r = (t * wb) / wa;
            float blend = (1.0f - r) * wa + r * wb;
            int iq = (int)(0.5f + 255.0f * blend);
            if (iq < 0) fo = 0;
            else {
                fo = 0xFF;
                if (iq <= 0xFF) fo = iq;
            }
            fo = (unsigned char)fo;
            v = *a + r * (*b - *a);
        } else if (na) {
            v = *a;
            fo = fa;
        } else if (nb) {
            v = *b;
            fo = fb;
        } else {
            fo = 0;
        }
        if (clamp) {
            if (v > 1.0f) v = 1.0f;
            else { register float tv = v; register float rz = 0.0f; register float rr; asm { fsel rr, tv, tv, rz } v = rr; }
        }
        *out = v;
        *outFlags = (unsigned char)fo;
        b++; flagsB++; out++; outFlags++; flagsC++; a++; flagsA++;
    }
}

// Relative blend of user data: bit 1 of flagsC takes min/max with the reference, mode 0x11 subtracts it.
// NONMATCHING: 88% register allocation; logic verified
extern "C" void edgeAnimBlendUserRelative(float* out, unsigned char* outFlags, float* a, unsigned char* flagsA,
                                          float* ref, unsigned char* flagsR, unsigned char* flagsC,
                                          long mode, float t, long count) {
    bool m11 = (mode == 0x11);
    bool m10 = (mode == 0x10) || (mode == 0x11);
    unsigned char* hA = flagsA;
    unsigned char* hR = flagsR;
    unsigned char* hC = flagsC;
    for (long i = 0; i != count; i++) {
        unsigned long fa = hA ? *flagsA : 0xFF;
        unsigned long fb = hR ? *flagsR : 0xFF;
        unsigned long fc = hC ? *flagsC : 0;
        bool clampOut = (fc & 1) != 0;
        bool clampIn = (fc & 2) != 0;
        float v = 0.0f;
        bool na = fa != 0;
        bool nb = fb != 0;
        if (na && nb) {
            float x = *a;
            float r = *ref;
            if (clampIn) {
                if (m11 && x < r) {
                } else if (m11 || !(r < x)) {
                    x = r;
                }
            } else {
                float w = 0.003921569f * (float)fb;
                if (!m10) w = w * t;
                else w = 1.0f;
                if (m11) r = -r;
                x = x + w * r;
            }
            v = x;
            unsigned long s = fa + fb;
            fa = (s > 0xFF) ? 0xFF : (unsigned char)s;
        } else if (na && !m11) {
            v = *a;
        } else if (nb && m10 && !m11) {
            v = *ref;
            fa = fb;
        } else {
            fa = 0;
        }
        if (clampOut) {
            if (v > 1.0f) v = 1.0f;
            else { register float tv = v; register float rz = 0.0f; register float rr; asm { fsel rr, tv, tv, rz } v = rr; }
        }
        *out = v;
        *outFlags = (unsigned char)fa;
        ref++; flagsR++; out++; outFlags++; flagsC++; a++; flagsA++;
    }
}
