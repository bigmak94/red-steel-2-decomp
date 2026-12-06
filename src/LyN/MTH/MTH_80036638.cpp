// MTH plane / sphere / poly-clip helpers, TrMatrix scale and orthonormalise (main.dol 0x80036638-0x800373A8).
#include "LyN/lyn.h"

struct MTH_tt_Plane { MTH_tt_Vector3 normal; float d; };                     // 0x10: d at +0xc
struct MTH_tt_Sphere { MTH_tt_Vector3 center; float radius; };               // 0x10: radius at +0xc
struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24

// transform record: cur matrix (0x00), base matrix (0x40), position (0x80), flags (0x8C, bit 0 = cur is stale)
struct MTH_tt_TrMatrix {
    MTH_tt_Matrix44 m;
    MTH_tt_Matrix44 base;
    MTH_tt_Vector3 pos;
    unsigned long flags;
    void setScale(const MTH_tt_Vector3& s);
};

extern "C" float f32_Sqrt__Ff(float x);
extern "C" float fn_80016250(float x);                                        // fabsf
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);  // normalise (out may alias in)
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                               // zero vector
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" float PSVECSquareMag(const MTH_tt_Vector3* v);
extern "C" void fn_8002CE84(void* dst, void* stream, long a, long b);
extern "C" float fn_8002CE54(void* h, long kind, long flags);
extern "C" void fn_8002DD9C(void*, void*, unsigned char, const char*);
extern "C" void fn_8003A818(MTH_tt_Matrix44* out, const MTH_tt_TrMatrix* in);
extern "C" void fn_80036D04(MTH_tt_TrMatrix* self, const MTH_tt_Vector3* v);
extern "C" void fn_80036CC0(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src);
extern "C" void fn_80036C9C(MTH_tt_TrMatrix* self);
extern "C" void fn_80036E38(MTH_tt_TrMatrix* self, MTH_tt_Matrix44* out);
extern "C" void fn_8003701C(MTH_tt_TrMatrix* self, const MTH_tt_Matrix44* m);
extern "C" void fn_80036638(MTH_tt_Matrix44* out, MTH_tt_Vector3* scale, const MTH_tt_Matrix44* m);

void MTH_Matrix44Mul3x3Transpose(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* m);
long MTH_Matrix44SpectralDecFast(MTH_tt_Matrix44* v, MTH_tt_Vector3* d, const MTH_tt_Matrix44* m);
void MTH_Matrix44ComposeScaleInverse(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* s);
void MTH_Matrix44SetScaleDiag(MTH_tt_Matrix44* m, const MTH_tt_Vector3* s);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* b, const MTH_tt_Matrix44* c);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Matrix44MulTransp33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44Orthonormalize(MTH_tt_Matrix44* m);

// NONMATCHING: 99.8%: one register-allocation difference in the scale loop
// 0x80036638: out = transpose-product of m (its spectral decomposition gives the scale in 'scale', sqrt'd);
// out's rotation part from the scaled inverse, translation zeroed
extern "C" void fn_80036638(MTH_tt_Matrix44* out, MTH_tt_Vector3* scale, const MTH_tt_Matrix44* m) {
    MTH_tt_Matrix44 t18, t58, t98;
    MTH_tt_Vector3 inv;
    MTH_Matrix44Mul3x3Transpose(&t18, m);
    long flag = MTH_Matrix44SpectralDecFast(&t98, scale, &t18);
    scale->x = f32_Sqrt__Ff(scale->x);
    scale->y = f32_Sqrt__Ff(scale->y);
    scale->z = f32_Sqrt__Ff(scale->z);
    if (flag != 0) {
        MTH_Matrix44ComposeScaleInverse(&t58, &t98, scale);
    } else {
        inv.x = 1.0f / scale->x;
        inv.y = 1.0f / scale->y;
        inv.z = 1.0f / scale->z;
        MTH_Matrix44SetScaleDiag(&t58, &inv);
    }
    MTH_Matrix33MulTr(out, &t58, (const MTH_tt_Vector3*)&t58.m[3][0], m);
    fn_8001594C((MTH_tt_Vector3*)&out->m[3][0]);
}

// 0x80036720: plane through three points: normal = normalise((p2 - p1) x (p3 - p1)), d = -n.p1
void MTH_PlaneSetFrom3Points(MTH_tt_Plane* p, const MTH_tt_Vector3* p1, const MTH_tt_Vector3* p2, const MTH_tt_Vector3* p3) {
    MTH_tt_Vector3 e2, e3;
    fn_80010CE0(&e2, p2, p1);
    fn_80010CE0(&e3, p3, p1);
    MTH_Vec3CrossProduct(&p->normal, &e2, &e3);
    MTH_Vec3NormalizeEqual(&p->normal);
    p->d = -MTH_f32_Vec3DotProduct(&p->normal, p1);
}

// 0x8003679C: plane through two points and an axis: normal = normalise((p2 - p1) x axis)
void MTH_PlaneSetFrom2PointsAndAxis(MTH_tt_Plane* p, const MTH_tt_Vector3* p1, const MTH_tt_Vector3* p2, const MTH_tt_Vector3* axis) {
    MTH_tt_Vector3 e;
    fn_80010CE0(&e, p2, p1);
    MTH_Vec3CrossProduct(&p->normal, &e, axis);
    MTH_Vec3NormalizeEqual(&p->normal);
    p->d = -MTH_f32_Vec3DotProduct(&p->normal, p1);
}

// 0x80036808: out = a * (1 - t) + b * t. Defined after its caller (MTH_u16_ClipPolyWithPlane): the target calls it
// out of line and this straight-line body would otherwise be inlined.
void MTH_MyVec3Blend(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t);

// NONMATCHING: 92%: register allocation of dPrev/dCur and the cnt/out registers differ; the dCur > 0 test uses a different branch layout
// 0x80036850: clip a polygon against one plane; returns the new vertex count (out receives the kept/new vertices)
unsigned short MTH_u16_ClipPolyWithPlane(const MTH_tt_Plane* p, const MTH_tt_Vector3* in, unsigned short n, MTH_tt_Vector3* out) {
    const MTH_tt_Vector3* cur = in;
    const MTH_tt_Vector3* prev = in + (n - 1);
    unsigned short cnt = 0;
    float dPrev = p->d + MTH_f32_Vec3DotProduct((const MTH_tt_Vector3*)p, prev);
    while (n-- != 0) {
        float dCur = p->d + MTH_f32_Vec3DotProduct((const MTH_tt_Vector3*)p, cur);
        if (dPrev * dCur < 0.0f) {
            MTH_MyVec3Blend(out, prev, cur, dPrev / (dPrev - dCur));
            out++;
            cnt++;
        }
        if (!(dCur <= 0.0f)) {
            *out = *cur;
            out++;
            cnt++;
        }
        dPrev = dCur;
        prev = cur;
        cur++;
    }
    return cnt;
}

void MTH_MyVec3Blend(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t) {
    out->x = b->x * t + a->x * (1.0f - t);
    out->y = b->y * t + a->y * (1.0f - t);
    out->z = b->z * t + a->z * (1.0f - t);
}

// NONMATCHING: 97% ping-pong loop: the buffer swap is scheduled differently
// 0x800369A8: clip a convex polygon against every plane (ping-pong between two 200-vertex buffers)
void MTH_ClipPolyWithConvexVolum(const MTH_tt_Vector3* pts, unsigned short npts, const MTH_tt_Plane* planes,
                                 unsigned short nplanes, MTH_tt_Vector3* out, unsigned short* outCount) {
    MTH_tt_Vector3 bufA[200];
    MTH_tt_Vector3 bufB[200];
    const MTH_tt_Vector3* cur = pts;
    unsigned short cnt = npts;
    MTH_tt_Vector3* dst = bufA;
    MTH_tt_Vector3* other = bufB;
    while (nplanes > 1) {
        unsigned short n = MTH_u16_ClipPolyWithPlane(planes, cur, cnt, dst);
        cur = dst;
        cnt = n;
        MTH_tt_Vector3* t = dst;
        dst = other;
        other = t;
        planes++;
        nplanes--;
    }
    *outCount = MTH_u16_ClipPolyWithPlane(planes, cur, cnt, out);
}

// 0x80036A10: default sphere: centre 0, radius 1
void MTH_SetDefaultSphere(MTH_tt_Sphere* s) {
    s->radius = 1.0f;
    s->center.z = 0.0f;
    s->center.y = 0.0f;
    s->center.x = 0.0f;
}

// 0x80036A2C: stream load of a sphere: radius, centre, then align; returns the advanced stream pointer
unsigned char* MTH_pu8_LoadSphereFromBuffer(MTH_tt_Sphere* s, unsigned char* p) {
    void* st = p;
    s->radius = fn_8002CE54(&st, 2, 0);
    fn_8002CE84(s, &st, 2, 0);
    fn_8002DD9C(0, &st, 1, 0);
    return (unsigned char*)st;
}

// NONMATCHING: 75%: the radius fabs is a double-to-float round trip (frsp), and the lo/hi stores are scheduled differently (paired-single ps_neg/ps_merge in the target)
// 0x80036A98: axis-aligned box of a sphere under a transform (flag != 0: radius scaled by the largest diagonal)
void MTH_ComputeAABoxSphere(MTH_tt_Sphere* s, MTH_tt_Box* b, MTH_tt_TrMatrix* tr, unsigned long flag) {
    float r = __fabs(s->radius);
    MTH_tt_Vector3 c;
    if (flag != 0) {
        MTH_tt_Matrix44 t;
        fn_8003A818(&t, tr);
        float mx = (float)__fsel(t.m[0][0] - t.m[1][1], t.m[0][0], t.m[1][1]);
        mx = (float)__fsel(mx - t.m[2][2], mx, t.m[2][2]);
        r = r * mx;
        MTH_Matrix44Vec3Transform(&c, (const MTH_tt_Matrix44*)tr, &s->center);
    } else {
        MTH_Matrix44Vec3Transform(&c, &tr->base, &s->center);
    }
    b->center = s->center;
    b->lo.x = -r;
    b->lo.y = -r;
    b->lo.z = -r;
    b->hi.x = r;
    b->hi.y = r;
    b->hi.z = r;
    MTH_Vec3AddEqual(&b->lo, &c);
    MTH_Vec3AddEqual(&b->hi, &c);
}

// 0x80036B94: squared distance from a point to a centre below the squared radius. The difference is taken with
// paired-single ps_sub (Dolphin PSVECSubtract inlined) into a stack vector, then PSVECSquareMag.
bool MTH_b_PointInSphere(MTH_tt_Vector3* a, float r, MTH_tt_Vector3* b) {
    MTH_tt_Vector3 d;
    register const float* _pa = (const float*)a;
    register const float* _pb = (const float*)b;
    register float* _pd = (float*)&d;
    register float qd, qc, qb, qa;
    asm {
        psq_l qa, 0(_pa), 0, 0
        psq_l qb, 0(_pb), 0, 0
        ps_sub qb, qa, qb
        psq_st qb, 0(_pd), 0, 0
        psq_l qc, 8(_pa), 1, 0
        psq_l qd, 8(_pb), 1, 0
        ps_sub qd, qc, qd
        psq_st qd, 8(_pd), 1, 0
    }
    return PSVECSquareMag(&d) < r * r;
}

// 0x80036C04: rebuild a transform from a matrix (scale extracted by the spectral decomposition)
extern "C" void fn_80036C04(MTH_tt_TrMatrix* self, const MTH_tt_Matrix44* m) {
    MTH_tt_Matrix44 t18;
    MTH_tt_Vector3 s;
    fn_80036638(&t18, &s, m);
    fn_80036C9C(self);
    fn_8003701C(self, &t18);
    fn_80036D04(self, (const MTH_tt_Vector3*)&m->m[3][0]);
    if (s.x != 1.0f || s.y != 1.0f || s.z != 1.0f) {
        self->setScale(s);
    }
}

// 0x80036C9C: if the flag is set, clear it and copy the base matrix into the current one
extern "C" void fn_80036C9C(MTH_tt_TrMatrix* self) {
    if ((self->flags & 1) == 0) return;
    self->flags &= ~1UL;
    fn_80036CC0(&self->m, &self->base);
}

// 0x80036D04: copy the position vector
extern "C" void fn_80036D04(MTH_tt_TrMatrix* self, const MTH_tt_Vector3* v) {
    self->pos.x = v->x;
    self->pos.y = v->y;
    self->pos.z = v->z;
}

// 0x80036D20: set the scale (base matrix columns scaled); identity scale just refreshes the current matrix
void MTH_tt_TrMatrix::setScale(const MTH_tt_Vector3& s) {
    if (fn_80016250(s.x - 1.0f) < 0.0001f && fn_80016250(s.y - 1.0f) < 0.0001f &&
        fn_80016250(s.z - 1.0f) < 0.0001f) {
        fn_80036C9C(this);
        return;
    }
    m.m[0][0] = base.m[0][0] * s.x;
    m.m[0][1] = base.m[0][1] * s.y;
    m.m[0][2] = base.m[0][2] * s.z;
    m.m[1][0] = base.m[1][0] * s.x;
    m.m[1][1] = base.m[1][1] * s.y;
    m.m[1][2] = base.m[1][2] * s.z;
    m.m[2][0] = base.m[2][0] * s.x;
    m.m[2][1] = base.m[2][1] * s.y;
    m.m[2][2] = base.m[2][2] * s.z;
    flags |= 1;
}

// NONMATCHING: 98%: the zero/one register pair is allocated differently
// 0x80036E38: the transform as a matrix (identity when the flag is clear)
extern "C" void fn_80036E38(MTH_tt_TrMatrix* self, MTH_tt_Matrix44* out) {
    if (self->flags & 1) {
        MTH_Matrix44MulTransp33(out, (const MTH_tt_Matrix44*)self, &self->base);
        out->m[0][3] = 0.0f;
        out->m[1][3] = 0.0f;
        out->m[2][3] = 0.0f;
        out->m[3][3] = 1.0f;
    } else {
        // identity fill with paired-single stores (zero/one pairs built with ps_merge00)
        register float* _o = (float*)out;
        register float w = 1.0f;
        register float z = 0.0f;
        register float zw, wz;
        asm {
            psq_st z, 0x8(_o), 0, 0
            ps_merge00 zw, z, w
            ps_merge00 wz, w, z
            psq_st z, 0x18(_o), 0, 0
            psq_st wz, 0x0(_o), 0, 0
            psq_st zw, 0x10(_o), 0, 0
            psq_st z, 0x20(_o), 0, 0
            psq_st wz, 0x28(_o), 0, 0
            psq_st z, 0x30(_o), 0, 0
            psq_st zw, 0x38(_o), 0, 0
        }
    }
}

// NONMATCHING: 99%: the m[0][0] and m[1][1] loads are in a different order
// 0x80036ED0: 1 when the transform is clear or its 3x3 part is (numerically) a uniform scale times a rotation
extern "C" long fn_80036ED0(MTH_tt_TrMatrix* self) {
    if ((self->flags & 1) == 0) return 1;
    MTH_tt_Matrix44 t;
    fn_80036E38(self, &t);
    if (!(fn_80016250(t.m[0][1]) < 0.0000001f)) return 0;
    if (!(fn_80016250(t.m[0][2]) < 0.0000001f)) return 0;
    if (!(fn_80016250(t.m[1][0]) < 0.0000001f)) return 0;
    if (!(fn_80016250(t.m[1][2]) < 0.0000001f)) return 0;
    if (!(fn_80016250(t.m[2][0]) < 0.0000001f)) return 0;
    if (!(fn_80016250(t.m[2][1]) < 0.0000001f)) return 0;
    float m11 = t.m[1][1];
    float m22 = t.m[2][2];
    if (!(fn_80016250(t.m[0][0] - m11) < 0.0000001f)) return 0;
    float d12 = m11 - m22;
    return fn_80016250(d12) < 0.0000001f;
}

// 0x8003701C: store a matrix as the transform (flag set: current = base matrix scaled into t; base = m)
extern "C" void fn_8003701C(MTH_tt_TrMatrix* self, const MTH_tt_Matrix44* m) {
    if (self->flags & 1) {
        MTH_tt_Matrix44 t;
        fn_80036E38(self, &t);
        MTH_Matrix33MulTr((MTH_tt_Matrix44*)self, &t, (const MTH_tt_Vector3*)&t.m[3][0], m);
        fn_80036CC0(&self->base, m);
    } else {
        fn_80036CC0(&self->base, m);
        fn_80036CC0((MTH_tt_Matrix44*)self, m);
    }
}

// 0x80036CC0: copy one 4x4 matrix (eight paired-single loads, then eight stores). Defined after its callers:
// a straight-line body would otherwise be inlined into them, the target calls it out of line.
extern "C" void fn_80036CC0(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src) {
    register const float* s = (const float*)src;
    register float* d = (float*)dst;
    register float a0, a1, a2, a3, a4, a5, a6, a7;
    asm {
        psq_l a0, 0x0(s), 0, 0
        psq_l a1, 0x8(s), 0, 0
        psq_l a2, 0x10(s), 0, 0
        psq_l a3, 0x18(s), 0, 0
        psq_l a4, 0x20(s), 0, 0
        psq_l a5, 0x28(s), 0, 0
        psq_l a6, 0x30(s), 0, 0
        psq_l a7, 0x38(s), 0, 0
        psq_st a0, 0x0(d), 0, 0
        psq_st a1, 0x8(d), 0, 0
        psq_st a2, 0x10(d), 0, 0
        psq_st a3, 0x18(d), 0, 0
        psq_st a4, 0x20(d), 0, 0
        psq_st a5, 0x28(d), 0, 0
        psq_st a6, 0x30(d), 0, 0
        psq_st a7, 0x38(d), 0, 0
    }
}

// 0x80037098: sqrt(double): the argument is narrowed to float; frsqrte + one Newton step, 0 for a non-positive argument
extern "C" double sqrt(double d) {
    register float len2 = (float)d;
    register float len = 0.0f;
    if (!(len2 > 0.0f)) {
        return len;
    }
    register float r;
    register float rr;
    register float half = 0.5f;
    register float three = 3.0f;
    asm {
        frsqrte r, len2
        fmuls rr, r, r
        fmuls r, r, half
        fnmsubs rr, rr, len2, three
        fmuls r, rr, r
        fmuls len, len2, r
    }
    return len;
}

// NONMATCHING: 48%: logic verified from the asm (3x3 product, translation row, w column zeroed, d[3][3] = 1); body is the
// hand-scheduled paired-single code, but CodeWarrior reschedules the asm and drops the dead ps_mul f4
// 0x800370CC: d = (3x3 of a) * c, translation row = b * c + c.translation, w column zeroed (and d[3][3] = 1)
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* b, const MTH_tt_Matrix44* c) {
    register float* _d = (float*)d;
    register const float* _a = (const float*)a;
    register const float* _b = (const float*)b;
    register const float* _c = (const float*)c;
    asm {
        psq_l f0, 0x0(_a), 0, 0
        psq_l f6, 0x0(_c), 0, 0
        psq_l f8, 0x10(_c), 0, 0
        ps_muls0 f12, f6, f0
        psq_l f1, 0x8(_a), 1, 0
        ps_madds1 f13, f8, f0, f12
        psq_l f10, 0x20(_c), 0, 0
        ps_madds0 f13, f10, f1, f13
        psq_l f7, 0x8(_c), 1, 0
        psq_l f9, 0x18(_c), 1, 0
        psq_st f13, 0x0(_d), 0, 0
        ps_merge00 f7, f7, f9
        psq_l f11, 0x28(_c), 1, 0
        ps_mul f12, f0, f7
        ps_mul f13, f1, f11
        psq_l f2, 0x10(_a), 0, 0
        ps_sum1 f12, f13, f12, f12
        psq_l f3, 0x18(_a), 1, 0
        ps_sum0 f13, f12, f12, f12
        psq_st f13, 0x8(_d), 1, 0
        ps_muls0 f12, f6, f2
        psq_l f4, 0x20(_a), 0, 0
        ps_madds1 f13, f8, f2, f12
        psq_l f5, 0x28(_a), 1, 0
        ps_madds0 f0, f10, f3, f13
        ps_mul f12, f2, f7
        ps_mul f13, f3, f11
        psq_st f0, 0x10(_d), 0, 0
        ps_sum1 f12, f13, f12, f12
        ps_sum0 f12, f12, f12, f12
        ps_muls0 f13, f6, f4
        psq_st f12, 0x18(_d), 1, 0
        ps_mul f12, f4, f7
        ps_madds1 f0, f8, f4, f13
        ps_mul f13, f5, f11
        ps_madds0 f0, f10, f5, f0
        ps_sum1 f12, f13, f12, f12
        psq_st f0, 0x20(_d), 0, 0
        ps_sum0 f13, f12, f12, f12
        psq_st f13, 0x28(_d), 1, 0
        psq_l f0, 0x0(_b), 0, 0
        psq_l f1, 0x8(_b), 1, 0
        psq_l f2, 0x30(_c), 0, 0
        psq_l f3, 0x38(_c), 1, 0
        ps_muls0 f12, f6, f0
        ps_muls1 f13, f8, f0
        ps_mul f4, f7, f0
        ps_sub f6, f6, f6
        ps_madds0 f5, f10, f1, f2
        psq_st f6, 0xc(_d), 1, 0
        ps_add f12, f12, f13
        psq_st f6, 0x1c(_d), 1, 0
        ps_add f12, f12, f5
        psq_st f12, 0x30(_d), 0, 0
        ps_mul f12, f7, f0
        ps_madds0 f13, f11, f1, f3
        psq_st f6, 0x2c(_d), 1, 0
        ps_sum1 f4, f12, f12, f12
        ps_sum0 f5, f13, f3, f4
        psq_st f5, 0x38(_d), 0, 0
    }
}

// NONMATCHING: 51%: logic verified from the asm (as MulTr, w column untouched); same asm rescheduling and dead ps_mul f4
// 0x800371C0: as MTH_Matrix33MulTr but leaves the w column alone
void MTH_Matrix33MulTrNoExtra(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* b, const MTH_tt_Matrix44* c) {
    register float* _d = (float*)d;
    register const float* _a = (const float*)a;
    register const float* _b = (const float*)b;
    register const float* _c = (const float*)c;
    asm {
        psq_l f0, 0x0(_a), 0, 0
        psq_l f6, 0x0(_c), 0, 0
        psq_l f8, 0x10(_c), 0, 0
        ps_muls0 f12, f6, f0
        psq_l f1, 0x8(_a), 1, 0
        ps_madds1 f13, f8, f0, f12
        psq_l f10, 0x20(_c), 0, 0
        ps_madds0 f13, f10, f1, f13
        psq_l f7, 0x8(_c), 1, 0
        psq_l f9, 0x18(_c), 1, 0
        psq_st f13, 0x0(_d), 0, 0
        ps_merge00 f7, f7, f9
        psq_l f11, 0x28(_c), 1, 0
        ps_mul f12, f0, f7
        ps_mul f13, f1, f11
        psq_l f2, 0x10(_a), 0, 0
        ps_sum1 f12, f13, f12, f12
        psq_l f3, 0x18(_a), 1, 0
        ps_sum0 f13, f12, f12, f12
        psq_st f13, 0x8(_d), 1, 0
        ps_muls0 f12, f6, f2
        psq_l f4, 0x20(_a), 0, 0
        ps_madds1 f13, f8, f2, f12
        psq_l f5, 0x28(_a), 1, 0
        ps_madds0 f0, f10, f3, f13
        ps_mul f12, f2, f7
        ps_mul f13, f3, f11
        psq_st f0, 0x10(_d), 0, 0
        ps_sum1 f12, f13, f12, f12
        ps_sum0 f12, f12, f12, f12
        ps_muls0 f13, f6, f4
        psq_st f12, 0x18(_d), 1, 0
        ps_mul f12, f4, f7
        ps_madds1 f0, f8, f4, f13
        ps_mul f13, f5, f11
        ps_madds0 f0, f10, f5, f0
        ps_sum1 f12, f13, f12, f12
        psq_st f0, 0x20(_d), 0, 0
        ps_sum0 f13, f12, f12, f12
        psq_st f13, 0x28(_d), 1, 0
        psq_l f0, 0x0(_b), 0, 0
        psq_l f1, 0x8(_b), 1, 0
        psq_l f2, 0x30(_c), 0, 0
        psq_l f3, 0x38(_c), 1, 0
        ps_muls0 f12, f6, f0
        ps_muls1 f13, f8, f0
        ps_mul f4, f7, f0
        ps_madds0 f5, f10, f1, f2
        ps_add f12, f12, f13
        ps_add f12, f12, f5
        psq_st f12, 0x30(_d), 0, 0
        ps_mul f12, f7, f0
        ps_madds0 f13, f11, f1, f3
        ps_sum1 f4, f12, f12, f12
        ps_sum0 f5, f13, f3, f4
        psq_st f5, 0x38(_d), 1, 0
    }
}

// 0x800372A4: all 16 entries (the last eight float arguments are on the stack)
void MTH_Matrix44Set(MTH_tt_Matrix44* m, float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7,
                     float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15) {
    float* f = &m->m[0][0];
    f[0] = a0;  f[1] = a1;  f[2] = a2;  f[3] = a3;
    f[4] = a4;  f[5] = a5;  f[6] = a6;  f[7] = a7;
    f[8] = a8;  f[9] = a9;  f[10] = a10; f[11] = a11;
    f[12] = a12; f[13] = a13; f[14] = a14; f[15] = a15;
}

// 0x80037338: orthonormalise the rows: row0 normalised, row1 = row2 x row0, row2 = row0 x row1
void MTH_Matrix44Orthonormalize(MTH_tt_Matrix44* m) {
    MTH_tt_Vector3* r0 = (MTH_tt_Vector3*)&m->m[0][0];
    MTH_tt_Vector3* r1 = (MTH_tt_Vector3*)&m->m[1][0];
    MTH_tt_Vector3* r2 = (MTH_tt_Vector3*)&m->m[2][0];
    fn_80033584(r0, r0);
    MTH_Vec3CrossProduct(r1, r2, r0);
    fn_80033584(r1, r1);
    MTH_Vec3CrossProduct(r2, r0, r1);
    fn_80033584(r2, r2);
}

// NONMATCHING: 93%: the first test is scheduled differently
// 0x800373A8: as Orthonormalize, but does nothing (returns 0) when all three rows are already unit length
bool MTH_b_Matrix44OrthonormalizeWithEpsilon(MTH_tt_Matrix44* m, float eps) {
    MTH_tt_Vector3* r0 = (MTH_tt_Vector3*)&m->m[0][0];
    MTH_tt_Vector3* r1 = (MTH_tt_Vector3*)&m->m[1][0];
    MTH_tt_Vector3* r2 = (MTH_tt_Vector3*)&m->m[2][0];
    if (fn_80016250(PSVECMag(r0) - 1.0f) < eps && fn_80016250(PSVECMag(r1) - 1.0f) < eps &&
        fn_80016250(PSVECMag(r2) - 1.0f) < eps) {
        return false;
    }
    fn_80033584(r0, r0);
    MTH_Vec3CrossProduct(r1, r2, r0);
    fn_80033584(r1, r1);
    MTH_Vec3CrossProduct(r2, r0, r1);
    fn_80033584(r2, r2);
    return true;
}
