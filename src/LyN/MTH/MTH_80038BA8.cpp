// MTH matrix / quaternion helpers (main.dol 0x80038BA8-0x8003A620): Euler-angle matrices, blends, perspective,
// quaternion <-> matrix conversions.
#include "LyN/lyn.h"

struct MTH_tt_Quaternion { float x, y, z, w; };
struct MTH_tt_TrMatrix;
float f32_Sqrt(float);
extern "C" float fn_8003A570(const unsigned short* p);
void MTH_QuaternionScale(MTH_tt_Quaternion* out, const MTH_tt_Quaternion* in, float s);
void MTH_QuaternionNormalize(MTH_tt_Quaternion* out, MTH_tt_Quaternion* in);
void MTH_QuaternionSlerp(MTH_tt_Quaternion* out, float t, const MTH_tt_Quaternion* a, const MTH_tt_Quaternion* b, float theta, float invSin);

struct Local {
    static void ZXY(float, float, float, float, float, float, MTH_tt_Matrix44*);
    static void XZY(float, float, float, float, float, float, MTH_tt_Matrix44*);
    static void ZYX(float, float, float, float, float, float, MTH_tt_Matrix44*);
};

// Rotation matrices written into the 3x3 part (m[i][j] at flat index 4*i+j); the caller owns the rest.
// The stores are written in index order: the scheduler reorders independent stores (target order 6,0,1,4,...).
// NONMATCHING: symbol is Local$11679MTH_matrix44_WII_cpp::ZXY (a local class of MTH_matrix44_WII.cpp, mangled with
// the file name and a TU-wide counter; cannot be reproduced here). Code verified byte-exact under the target symbol.
void Local::ZXY(float a, float b, float c, float d, float e, float f, MTH_tt_Matrix44* m) {
    float* p = (float*)m;
    p[0] = e * c + d * (b * f);
    p[1] = f * c - d * (b * e);
    p[2] = a * d;
    p[4] = -f * a;
    p[5] = a * e;
    p[6] = b;
    p[8] = -e * d + c * (b * f);
    p[9] = -f * d - c * (b * e);
    p[10] = a * c;
}

// NONMATCHING: symbol is Local$11679MTH_matrix44_WII_cpp::XZY (see ZXY). Code verified byte-exact under the target symbol.
void Local::XZY(float a, float b, float c, float d, float e, float f, MTH_tt_Matrix44* m) {
    float* p = (float*)m;
    p[0] = c * e;
    p[1] = c * (a * f) - b * d;
    p[2] = c * (b * f) + a * d;
    p[4] = -f;
    p[5] = a * e;
    p[6] = b * e;
    p[8] = -d * e;
    p[9] = f * (-a * d) - b * c;
    p[10] = f * (-b * d) + a * c;
}

// NONMATCHING: symbol is Local$11679MTH_matrix44_WII_cpp::ZYX (see ZXY). Code verified byte-exact under the target symbol.
void Local::ZYX(float a, float b, float c, float d, float e, float f, MTH_tt_Matrix44* m) {
    float* p = (float*)m;
    p[0] = c * e;
    p[1] = c * f;
    p[2] = d;
    p[4] = e * (-b * d) - a * f;
    p[5] = f * (-b * d) + a * e;
    p[6] = b * c;
    p[8] = e * (-a * d) + b * f;
    p[9] = f * (-a * d) - b * e;
    p[10] = a * c;
}

extern "C" float fn_80016250(float);
extern "C" double fn_802B8444(float);
extern "C" double fn_802B8448(float, float);

// Euler angles of a rotation matrix for one of six axis orders (order 1..6 selects the formula); near a gimbal
// lock (|sin| > 0.999) the third angle is set to zero and the first one absorbs the rotation.
// NONMATCHING: 99.4% register allocation of the case 3 gimbal branch differs (same stores and calls)
void MTH_Matrix44ComputeRotAngles(const MTH_tt_Matrix44* mm, MTH_tt_Vector3* out, unsigned short order) {
    const float* m = (const float*)mm;
    float t;
    switch (order) {
    case 1:
        if (fn_80016250(m[2]) > 0.999f) {
            out->x = (float)fn_802B8448(-m[9], m[5]);
            out->y = 1.5707964f * m[2];
            out->z = 0.0f;
            return;
        }
        out->x = (float)fn_802B8448(m[6], m[10]);
        out->y = (float)fn_802B8444(m[2]);
        out->z = (float)fn_802B8448(m[1], m[0]);
        return;
    case 4:
        if (fn_80016250(m[8]) > 0.999f) {
            out->x = 0.0f;
            out->y = -1.5707964f * m[8];
            out->z = (float)fn_802B8448(m[0], m[4]);
            return;
        }
        t = (float)fn_802B8448(-m[9], m[10]);
        out->x = t;
        t = (float)fn_802B8444(-m[8]);
        out->y = t;
        out->z = (float)fn_802B8448(-m[4], m[0]);
        return;
    case 2:
        if (m[4] > 0.999f) {
            out->x = 0.0f;
            out->y = (float)fn_802B8448(m[2], m[0]);
            out->z = -1.5707964f * m[4];
            return;
        }
        if (m[4] < -0.999f) {
            out->x = 0.0f;
            out->y = (float)fn_802B8448(-m[2], -m[0]);
            out->z = -1.5707964f * m[4];
            return;
        }
        t = (float)fn_802B8448(m[6], m[5]);
        out->x = t;
        t = (float)fn_802B8448(-m[8], m[0]);
        out->y = t;
        out->z = (float)fn_802B8444(-m[4]);
        return;
    case 5:
        if (fn_80016250(m[1]) > 0.999f) {
            out->x = (float)fn_802B8448(m[6], m[10]);
            out->y = 0.0f;
            out->z = 1.5707964f * m[1];
            return;
        }
        out->x = (float)fn_802B8448(-m[9], m[5]);
        out->y = (float)fn_802B8448(m[2], m[0]);
        out->z = (float)fn_802B8444(m[1]);
        return;
    case 3:
        if (m[9] > 0.999f) {
            out->y = 0.0f;
            out->x = -1.5707964f * m[9];
            out->z = (float)fn_802B8448(m[2], m[6]);
            return;
        }
        if (m[9] < -0.999f) {
            t = -1.5707964f * m[9];
            out->x = t;
            out->y = 0.0f;
            out->z = (float)fn_802B8448(-m[2], -m[6]);
            return;
        }
        t = (float)fn_802B8444(-m[9]);
        out->x = t;
        t = (float)fn_802B8448(-m[8], m[10]);
        out->y = t;
        out->z = (float)fn_802B8448(m[1], m[5]);
        return;
    case 6:
        if (fn_80016250(m[6]) > 0.999f) {
            t = 1.5707964f * m[6];
            out->x = t;
            t = (float)fn_802B8448(-m[4], m[0]);
            out->z = 0.0f;
            out->y = t;
            return;
        }
        out->x = (float)fn_802B8444(m[6]);
        t = (float)fn_802B8448(m[2], m[10]);
        out->y = t;
        out->z = (float)fn_802B8448(-m[4], m[5]);
        return;
    }
}

void MTH_Matrix44ToQuaternion(MTH_tt_Quaternion* q, const MTH_tt_Matrix44* m);
void MTH_QuaternionBlend(MTH_tt_Quaternion* q, const MTH_tt_Quaternion* a, const MTH_tt_Quaternion* b, float t);
void MTH_QuaternionBlend(MTH_tt_Matrix44* m, const MTH_tt_Quaternion* a, const MTH_tt_Quaternion* b, float t);
void MTH_QuaternionToMatrix44(MTH_tt_Matrix44* m, const MTH_tt_Quaternion* q);

// Blend of two rotation matrices through quaternions.
void MTH_Matrix44Blend(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b, float t) {
    MTH_tt_Quaternion qa, qb;
    MTH_Matrix44ToQuaternion(&qa, a);
    MTH_Matrix44ToQuaternion(&qb, b);
    MTH_QuaternionBlend(out, &qa, &qb, t);
}

// Reflection matrix for the plane (x, y, z, w): m = I - 2 n n^T with the translation column -2 w n.
// NONMATCHING: 93.6% register allocation of the store sequence differs
extern "C" void fn_80039174(MTH_tt_Matrix44* m, const float* pl) {
    float* p = (float*)m;
    float k = -2.0f;
    float x = pl[0];
    float y = pl[1];
    float z = pl[2];
    p[0] = (k * x) * x + 1.0f;
    p[1] = (k * y) * x;
    p[2] = (k * z) * x;
    p[4] = (k * x) * y;
    p[5] = (k * y) * y + 1.0f;
    p[6] = (k * z) * y;
    p[8] = (k * x) * z;
    p[9] = (k * y) * z;
    p[10] = (k * z) * z + 1.0f;
    p[3] = 0.0f;
    p[12] = (k * x) * pl[3];
    p[13] = (k * y) * pl[3];
    p[14] = (k * z) * pl[3];
    p[7] = 0.0f;
    p[11] = 0.0f;
    p[15] = 1.0f;
}

// 16-float matrix set (row-major m00..m33; the first 8 in FPRs, the rest on the stack).
void MTH_Matrix44Set(MTH_tt_Matrix44* m, float, float, float, float, float, float, float, float, float, float,
                     float, float, float, float, float, float);
extern "C" double tan(double);


// out[i] = src[i] * M (row vector, translation in row 3) for n points; paired-single loop.
// NONMATCHING: 90.0% register allocation differs (loop control matches: ctr loop)
void MTH_Matrix44Vertex3TransformArray(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* src,
                                       unsigned long n) {
    register MTH_tt_Vector3* _o;
    register const MTH_tt_Matrix44* _m = m;
    register const MTH_tt_Vector3* _s;
    register float a, b, c, d, e, f, g, h;
    _o = out;
    _s = src;
    for (; n > 0; n--) {
        register MTH_tt_Vector3* o = _o;
        register const MTH_tt_Vector3* sv = _s;
        _o++;
        _s++;
        asm {
            psq_l a, 0(sv), 0, 0
            psq_l b, 0(_m), 0, 0
            psq_l c, 0x20(_m), 0, 0
            ps_muls0 d, b, a
            psq_l b, 0x10(_m), 0, 0
            psq_l e, 8(sv), 1, 0
            psq_l f, 0x30(_m), 0, 0
            ps_madds1 d, b, a, d
            psq_l g, 0x18(_m), 1, 0
            psq_l h, 0x38(_m), 1, 0
            ps_madds0 d, c, e, d
            ps_add d, d, f
            psq_st d, 0(o), 0, 0
            psq_l d, 0x8(_m), 1, 0
            ps_merge00 b, d, g
            psq_l g, 0x28(_m), 1, 0
            ps_mul d, a, b
            ps_mul b, e, g
            ps_sum0 f, d, g, d
            ps_add f, b, f
            ps_add h, f, h
            psq_st h, 8(o), 1, 0
        }
    }
}
// Left-handed perspective projection: fovy in radians.
// NONMATCHING: 99.2% scheduling of the tan/divide sequence differs
void MTH_Matrix44PerspectiveFovLH(MTH_tt_Matrix44* m, float fovy, float aspect, float zn, float zf) {
    float t = (float)tan(0.5f * fovy);
    float cot = 1.0f / t;
    float d = zf - zn;
    MTH_Matrix44Set(m, cot / aspect, 0.0f, 0.0f, 0.0f, 0.0f, cot, 0.0f, 0.0f, 0.0f, 0.0f, zf / d, 1.0f, 0.0f,
                    0.0f, -zn * zf / d, 0.0f);
}

// Left-handed orthographic projection with an off-center view volume.
void MTH_Matrix44OrthoOffCenterLH(MTH_tt_Matrix44* m, float l, float r, float b, float t, float zn, float zf) {
    MTH_Matrix44Set(m, 2.0f / (r - l), 0.0f, 0.0f, 0.0f, 0.0f, 2.0f / (t - b), 0.0f, 0.0f, 0.0f, 0.0f,
                    1.0f / (zf - zn), 0.0f, (l + r) / (l - r), (t + b) / (b - t), zn / (zn - zf), 1.0f);
}

void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);

// General 4x4 inverse by 2x2 sub-determinants (adjugate / determinant); a singular input gives the identity.
// NONMATCHING: 63.9% instruction scheduling and FPR allocation of the cofactor sequence differ (the target splits the
// stores into o[0..11] then o[12..15] and spills differently); every product, sum and store checked against the asm
void MTH_Matrix44InvertReal(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* mm) {
    const float* a = (const float*)mm;
    float* o = (float*)out;
    float t11 = a[10] * a[15] - a[11] * a[14];
    float t12 = a[6] * a[15] - a[7] * a[14];
    float t13 = a[6] * a[11] - a[7] * a[10];
    float t31 = a[2] * a[15] - a[3] * a[14];
    float t30 = a[2] * a[11] - a[3] * a[10];
    float t29 = a[2] * a[7] - a[3] * a[6];
    float t28 = a[9] * a[15] - a[11] * a[13];
    float t27 = a[5] * a[15] - a[7] * a[13];
    float t26 = a[5] * a[11] - a[7] * a[9];
    float t25 = a[1] * a[15] - a[3] * a[13];
    float t24 = a[1] * a[11] - a[3] * a[9];
    float t23 = a[1] * a[7] - a[3] * a[5];
    float t22 = a[9] * a[14] - a[10] * a[13];
    float t21 = a[5] * a[14] - a[6] * a[13];
    float t20 = a[5] * a[10] - a[6] * a[9];
    float t19 = a[1] * a[14] - a[2] * a[13];
    float t18 = a[1] * a[10] - a[2] * a[9];
    float t17 = a[1] * a[6] - a[2] * a[5];
    float r8 = a[5] * t11 - a[9] * t12 + a[13] * t13;
    float r7 = a[1] * t11 - a[9] * t31 + a[13] * t30;
    float r9 = a[1] * t12 - a[5] * t31 + a[13] * t29;
    float r10 = a[1] * t13 - a[5] * t30 + a[9] * t29;
    float det = a[0] * r8 - a[4] * r7 + a[8] * r9 - a[12] * r10;
    if (0.0f == det) {
        MTH_Matrix44SetIdentity(out);
        return;
    }
    float inv = 1.0f / det;
    float ninv = -inv;
    o[0] = inv * r8;
    o[1] = ninv * r7;
    o[2] = inv * r9;
    o[3] = ninv * r10;
    o[4] = ninv * (a[4] * t11 - a[8] * t12 + a[12] * t13);
    o[5] = inv * (a[0] * t11 - a[8] * t31 + a[12] * t30);
    o[6] = ninv * (a[0] * t12 - a[4] * t31 + a[12] * t29);
    o[7] = inv * (a[0] * t13 - a[4] * t30 + a[8] * t29);
    o[8] = inv * (a[4] * t28 - a[8] * t27 + a[12] * t26);
    o[9] = ninv * (a[0] * t28 - a[8] * t25 + a[12] * t24);
    o[10] = inv * (a[0] * t27 - a[4] * t25 + a[12] * t23);
    o[11] = ninv * (a[0] * t26 - a[4] * t24 + a[8] * t23);
    o[12] = ninv * (a[4] * t22 - a[8] * t21 + a[12] * t20);
    o[13] = inv * (a[0] * t22 - a[8] * t19 + a[12] * t18);
    o[14] = ninv * (a[0] * t21 - a[4] * t19 + a[12] * t17);
    o[15] = inv * (a[0] * t20 - a[4] * t18 + a[8] * t17);
}

extern "C" float fn_80038310(float);

// Spherical interpolation; invSin = 1 / sin(theta) is passed in by the caller. theta == 0 copies a.
// NONMATCHING: 93.7% register layout differs
void MTH_QuaternionSlerp(MTH_tt_Quaternion* out, float t, const MTH_tt_Quaternion* a, const MTH_tt_Quaternion* b,
                         float theta, float invSin) {
    if (theta != 0.0f) {
        float wa = fn_80038310((1.0f - t) * theta) * invSin;
        float wb = fn_80038310(t * theta) * invSin;
        MTH_tt_Quaternion tmp;
        MTH_QuaternionScale(&tmp, a, wa);
        MTH_QuaternionScale(out, b, wb);
        register MTH_tt_Quaternion* _o = out;
        register const MTH_tt_Quaternion* _t = &tmp;
        register float o01, o23, t01, t23;
        asm {
            psq_l o01, 0(_o), 0, 0
            psq_l t01, 0(_t), 0, 0
            psq_l o23, 8(_o), 0, 0
            psq_l t23, 8(_t), 0, 0
            ps_add o01, o01, t01
            ps_add o23, o23, t23
            psq_st o01, 0(_o), 0, 0
            psq_st o23, 8(_o), 0, 0
        }
        MTH_QuaternionNormalize(out, out);
    } else {
        register const MTH_tt_Quaternion* _a = a;
        register MTH_tt_Quaternion* _o = out;
        register float p0, p1;
        asm {
            psq_l p0, 0(_a), 0, 0
            psq_l p1, 8(_a), 0, 0
            psq_st p0, 0(_o), 0, 0
            psq_st p1, 8(_o), 0, 0
        }
    }
}

// out = in * s (both quaternion halves as paired singles).
void MTH_QuaternionScale(MTH_tt_Quaternion* out, const MTH_tt_Quaternion* in, float s) {
    register const MTH_tt_Quaternion* _in = in;
    register MTH_tt_Quaternion* _out = out;
    register float _s = s;
    register float a, b;
    asm {
        psq_l a, 0(_in), 0, 0
        psq_l b, 8(_in), 0, 0
        ps_muls0 a, a, _s
        ps_muls0 b, b, _s
        psq_st a, 0(_out), 0, 0
        psq_st b, 8(_out), 0, 0
    }
}

extern "C" float fn_80032FAC(float);

// Normalizes a quaternion: scale by the reciprocal length of its 4D dot product (paired-single squares).
void MTH_QuaternionNormalize(MTH_tt_Quaternion* out, MTH_tt_Quaternion* in) {
    register MTH_tt_Quaternion* _in = in;
    register float a, b, s;
    asm {
        psq_l a, 0(_in), 0, 0
        psq_l b, 8(_in), 0, 0
        ps_mul a, a, a
        ps_mul b, b, b
        ps_add a, a, b
        ps_sum0 s, a, a, a
    }
    MTH_QuaternionScale(out, in, fn_80032FAC(s));
}

extern "C" float fn_80016250(float);
extern "C" double fn_802B8440(float);

// Quaternion blend along the shortest arc (negates b when the dot product is negative). The dot product must be a
// `register float` written by the asm block and declared first (gets f31).
void MTH_QuaternionBlend(MTH_tt_Quaternion* out, const MTH_tt_Quaternion* a, const MTH_tt_Quaternion* b, float t) {
    MTH_tt_Quaternion nb;
    register float dot;
    float theta, inv;
    {
        register const MTH_tt_Quaternion* pa = a;
        register const MTH_tt_Quaternion* pb = b;
        register float b23, a23, b01, a01;
        asm {
            psq_l a01, 0(pa), 0, 0
            psq_l b01, 0(pb), 0, 0
            psq_l a23, 8(pa), 0, 0
            ps_mul a01, a01, b01
            psq_l b23, 8(pb), 0, 0
            ps_madd a01, a23, b23, a01
            ps_sum0 dot, a01, a01, a01
        }
    }
    if (dot > 1.0f) {
        dot = 1.0f;
    } else if (dot < -1.0f) {
        dot = -1.0f;
    }
    if (dot >= 0.0f) {
        register MTH_tt_Quaternion* d = &nb;
        register const MTH_tt_Quaternion* s = b;
        register float p1, p0;
        asm {
            psq_l p0, 0(s), 0, 0
            psq_l p1, 8(s), 0, 0
            psq_st p0, 0(d), 0, 0
            psq_st p1, 8(d), 0, 0
        }
    } else {
        register MTH_tt_Quaternion* d = &nb;
        register const MTH_tt_Quaternion* s = b;
        register float p1, p0;
        dot = -dot;
        asm {
            psq_l p0, 0(s), 0, 0
            psq_l p1, 8(s), 0, 0
            ps_neg p0, p0
            ps_neg p1, p1
            psq_st p0, 0(d), 0, 0
            psq_st p1, 8(d), 0, 0
        }
    }
    if (fn_80016250(dot - 1.0f) > 0.0000001f) {
        theta = (float)fn_802B8440(dot);
        inv = 1.0f / f32_Sqrt(1.0f - dot * dot);
    } else {
        inv = theta = 0.0f;
    }
    MTH_QuaternionSlerp(out, t, a, &nb, theta, inv);
}

// Blend of two quaternions converted to a rotation matrix.
void MTH_QuaternionBlend(MTH_tt_Matrix44* m, const MTH_tt_Quaternion* a, const MTH_tt_Quaternion* b, float t) {
    MTH_tt_Quaternion q;
    MTH_QuaternionBlend(&q, a, b, t);
    MTH_QuaternionToMatrix44(m, &q);
}

// Rotation matrix (3x3 part, zero translation) from a unit quaternion. Products used twice are locals (no fmadds).
// NONMATCHING: 88.2% FPR numbering of x2/y2 and the order of two stores differ; every value checked against the asm
void MTH_QuaternionToMatrix44(MTH_tt_Matrix44* m, const MTH_tt_Quaternion* q) {
    float* p = (float*)m;
    float x2 = 2.0f * q->x;
    float y2 = 2.0f * q->y;
    float z2 = 2.0f * q->z;
    float xx = 0.5f - x2 * q->x;
    float yy = 0.5f - y2 * q->y;
    float zz = 0.5f - z2 * q->z;
    float zw = z2 * q->w;
    float yw = y2 * q->w;
    float yz = y2 * q->z;
    float xz = x2 * q->z;
    float xy = x2 * q->y;
    float xw = x2 * q->w;
    p[0] = yy + zz;
    p[4] = xy - zw;
    p[8] = xz + yw;
    p[1] = xy + zw;
    p[5] = xx + zz;
    p[9] = yz - xw;
    p[2] = xz - yw;
    p[6] = yz + xw;
    p[10] = xx + yy;
    p[3] = 0.0f;
    p[7] = 0.0f;
    p[11] = 0.0f;
    p[14] = 0.0f;
    p[13] = 0.0f;
    p[12] = 0.0f;
    p[15] = 1.0f;
}

// Quaternion from the rotation part of a matrix (Shepperd's method: pick the largest diagonal term).
// NONMATCHING: 96.5% branch and register order of the three quaternion cases differ
void MTH_Matrix44ToQuaternion(MTH_tt_Quaternion* q, const MTH_tt_Matrix44* mm) {
    const float* m = (const float*)mm;
    float t = m[10] + (m[0] + m[5]);
    if (t > 0.0f) {
        float s = f32_Sqrt(1.0f + t);
        float k = 0.5f / s;
        q->w = 0.5f * s;
        q->x = k * (m[6] - m[9]);
        q->y = k * (m[8] - m[2]);
        q->z = k * (m[1] - m[4]);
    } else {
        int which;
        if (m[0] == m[5]) {
            which = (m[0] == m[10]) ? 1 : 3;
        } else {
            which = (m[5] == m[10]) ? 2 : 3;
        }
        switch (which) {
        case 1: {
            float s = f32_Sqrt((1.0f + m[0]) - m[5] - m[10]);
            float k = 0.5f / s;
            q->x = 0.5f * s;
            q->z = k * (m[8] + m[2]);
            q->y = k * (m[4] + m[1]);
            q->w = k * (m[6] - m[9]);
            break;
        }
        case 2: {
            float s = f32_Sqrt(((1.0f - m[0]) + m[5]) - m[10]);
            float k = 0.5f / s;
            q->y = 0.5f * s;
            q->x = k * (m[4] + m[1]);
            q->z = k * (m[9] + m[6]);
            q->w = k * (m[8] - m[2]);
            break;
        }
        case 3: {
            float s = f32_Sqrt(m[10] + ((1.0f - m[0]) - m[5]));
            float k = 0.5f / s;
            q->z = 0.5f * s;
            q->y = k * (m[6] + m[9]);
            q->x = k * (m[2] + m[8]);
            q->w = k * (m[1] - m[4]);
            break;
        }
        }
    }
    MTH_QuaternionNormalize(q, q);
}

// Unpacks a 64-bit smallest-three quaternion: 2 bits select the largest component, three 20-bit fields follow.
// The (float) cast around k * x keeps the subtraction a separate fsubs (no fmsubs contraction).
// NONMATCHING: 98.4% f3/f4 swapped between the product and the 0.7071 constant in each branch
extern "C" void fn_80039E34(MTH_tt_Quaternion* q, const unsigned long* p) {
    unsigned long hi = p[0];
    unsigned long sel = hi & 0xC0000000;
    if (sel == 0) {
        unsigned long lo = p[1];
        float fa = (float)(0.0000013487005f * (float)((hi & 0x0FFFFF00) >> 8)) - 0.70710677f;
        unsigned long ib = (hi & 0xFF) << 12;
        ib |= (lo & 0xFFF00000) >> 20;
        float fb = (float)(0.0000013487005f * (float)ib) - 0.70710677f;
        float fc = (float)(0.0000013487005f * (float)(lo & 0xFFFFF)) - 0.70710677f;
        q->y = fa;
        q->z = fb;
        q->w = fc;
        q->x = f32_Sqrt(1.0f - fa * fa - fb * fb - fc * fc);
    } else if (sel == 0x40000000) {
        unsigned long lo = p[1];
        float fa = (float)(0.0000013487005f * (float)((hi & 0x0FFFFF00) >> 8)) - 0.70710677f;
        unsigned long ib = (hi & 0xFF) << 12;
        ib |= (lo & 0xFFF00000) >> 20;
        float fb = (float)(0.0000013487005f * (float)ib) - 0.70710677f;
        float fc = (float)(0.0000013487005f * (float)(lo & 0xFFFFF)) - 0.70710677f;
        q->x = fa;
        q->z = fb;
        q->w = fc;
        q->y = f32_Sqrt(1.0f - fa * fa - fb * fb - fc * fc);
    } else if (sel == 0x80000000) {
        unsigned long lo = p[1];
        float fa = (float)(0.0000013487005f * (float)((hi & 0x0FFFFF00) >> 8)) - 0.70710677f;
        unsigned long ib = (hi & 0xFF) << 12;
        ib |= (lo & 0xFFF00000) >> 20;
        float fb = (float)(0.0000013487005f * (float)ib) - 0.70710677f;
        float fc = (float)(0.0000013487005f * (float)(lo & 0xFFFFF)) - 0.70710677f;
        q->x = fa;
        q->y = fb;
        q->w = fc;
        q->z = f32_Sqrt(1.0f - fa * fa - fb * fb - fc * fc);
    } else {
        unsigned long lo = p[1];
        float fa = (float)(0.0000013487005f * (float)((hi & 0x0FFFFF00) >> 8)) - 0.70710677f;
        unsigned long ib = (hi & 0xFF) << 12;
        ib |= (lo & 0xFFF00000) >> 20;
        float fb = (float)(0.0000013487005f * (float)ib) - 0.70710677f;
        float fc = (float)(0.0000013487005f * (float)(lo & 0xFFFFF)) - 0.70710677f;
        q->x = fa;
        q->y = fb;
        q->z = fc;
        q->w = f32_Sqrt(1.0f - fa * fa - fb * fb - fc * fc);
    }
}

struct MTH_tt_Quaternion48 { short a; short b; short c; };

// Smallest-three quaternion decompression: the sign bits of a and b say where the implied (largest) component goes.
// NONMATCHING: 91.9% scheduling of the four quaternion stores differs
void MTH_QuaternionUncompress48(MTH_tt_Quaternion* q, const MTH_tt_Quaternion48* c) {
    float f31 = 4.315969e-5f * (float)(c->a & 0x7FFF);
    f31 -= 0.70710677f;
    float f30 = 4.315969e-5f * (float)(c->b & 0x7FFF);
    f30 -= 0.70710677f;
    float f29 = 4.315969e-5f * (float)c->c;
    f29 -= 0.70710677f;
    float f1 = f32_Sqrt(1.0f - f31 * f31 - f30 * f30 - f29 * f29);
    if ((c->a & 0x8000) != 0 && (c->b & 0x8000) != 0) {
        q->x = f31;
        q->y = f30;
        q->z = f29;
        q->w = f1;
    } else if ((c->b & 0x8000) != 0) {
        q->x = f31;
        q->y = f30;
        q->z = f1;
        q->w = f29;
    } else if ((c->a & 0x8000) != 0) {
        q->x = f31;
        q->y = f1;
        q->z = f30;
        q->w = f29;
    } else {
        q->x = f1;
        q->y = f31;
        q->z = f30;
        q->w = f29;
    }
}

// Unpacks a 32-bit smallest-three quaternion: 2 bits select the largest component, three 10-bit fields follow.
// The three stored fields come first; the implied component is 1 - a^2 - b^2 - c^2 (summed left to right).
// NONMATCHING: 98.2% f3/f4 swapped between the product and the 0.7071 constant in each branch
extern "C" void fn_8003A260(MTH_tt_Quaternion* q, const unsigned long* p) {
    unsigned long v = *p;
    unsigned long sel = v & 0xC0000000;
    if (sel == 0) {
        float fa = (float)(0.0013810679f * (float)((v & 0x3FF00000) >> 20)) - 0.70710677f;
        float fb = (float)(0.0013810679f * (float)((v & 0xFFC00) >> 10)) - 0.70710677f;
        float fc = (float)(0.0013810679f * (float)(v & 0x3FF)) - 0.70710677f;
        q->y = fa;
        q->z = fb;
        q->w = fc;
        q->x = f32_Sqrt(1.0f - fa * fa - fb * fb - fc * fc);
    } else if (sel == 0x40000000) {
        float fa = (float)(0.0013810679f * (float)((v & 0x3FF00000) >> 20)) - 0.70710677f;
        float fb = (float)(0.0013810679f * (float)((v & 0xFFC00) >> 10)) - 0.70710677f;
        float fc = (float)(0.0013810679f * (float)(v & 0x3FF)) - 0.70710677f;
        q->x = fa;
        q->z = fb;
        q->w = fc;
        q->y = f32_Sqrt(1.0f - fa * fa - fb * fb - fc * fc);
    } else if (sel == 0x80000000) {
        float fa = (float)(0.0013810679f * (float)((v & 0x3FF00000) >> 20)) - 0.70710677f;
        float fb = (float)(0.0013810679f * (float)((v & 0xFFC00) >> 10)) - 0.70710677f;
        float fc = (float)(0.0013810679f * (float)(v & 0x3FF)) - 0.70710677f;
        q->x = fa;
        q->y = fb;
        q->w = fc;
        q->z = f32_Sqrt(1.0f - fa * fa - fb * fb - fc * fc);
    } else {
        float fa = (float)(0.0013810679f * (float)((v & 0x3FF00000) >> 20)) - 0.70710677f;
        float fb = (float)(0.0013810679f * (float)((v & 0xFFC00) >> 10)) - 0.70710677f;
        float fc = (float)(0.0013810679f * (float)(v & 0x3FF)) - 0.70710677f;
        q->x = fa;
        q->y = fb;
        q->z = fc;
        q->w = f32_Sqrt(1.0f - fa * fa - fb * fb - fc * fc);
    }
}

// Unit vector from three quantized shorts (x, y, z / 32767) plus the implied w = sqrt(1 - |v|^2).
// x and y are reloaded from out[] (the target does the same).
extern "C" void fn_8003A4CC(float* out, const unsigned short* in) {
    out[0] = fn_8003A570(in) / 32767.0f;
    out[1] = fn_8003A570(in + 1) / 32767.0f;
    float z = fn_8003A570(in + 2) / 32767.0f;
    out[2] = z;
    float s = (z * z) + ((out[0] * out[0]) + (out[1] * out[1]));
    float w;
    if (s < 1.0f) {
        w = f32_Sqrt(1.0f - s);
    } else {
        w = 0.0f;
    }
    out[3] = w;
}

// Single quantized load of an unsigned short (psq_l type 5) as a float.
extern "C" float fn_8003A570(const unsigned short* p) {
    register const unsigned short* q = p;
    register float r;
    asm {
        psq_l r, 0(q), 1, 5
    }
    return r;
}

void MTH_Matrix44Orthonormalize(MTH_tt_Matrix44* m);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* t, const MTH_tt_Matrix44* m);
extern "C" void fn_80036CC0(MTH_tt_Matrix44* dst, const void* src);

// Re-orthonormalizes the rotation part of a transform matrix (rotation block at +0x40).
void MTH_TrMatrixOrthonormalize(MTH_tt_TrMatrix* t) {
    MTH_tt_Matrix44 m;
    fn_80036CC0(&m, (const char*)t + 0x40);
    MTH_Matrix44Orthonormalize(&m);
    MTH_TrMatrixSetRotation(t, &m);
}

int MTH_b_Matrix44OrthonormalizeWithEpsilon(MTH_tt_Matrix44* m, float eps);

// Like MTH_TrMatrixOrthonormalize, but only writes the rotation back when the epsilon test passes.
void MTH_TrMatrixOrthonormalizeWithEpsilon(MTH_tt_TrMatrix* t, float eps) {
    MTH_tt_Matrix44 m;
    fn_80036CC0(&m, (const char*)t + 0x40);
    if (MTH_b_Matrix44OrthonormalizeWithEpsilon(&m, eps) != 0) {
        MTH_TrMatrixSetRotation(t, &m);
    }
}
