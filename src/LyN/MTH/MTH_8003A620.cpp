// MTH TrMatrix composition, inversion, rotation setters and global-to-local (main.dol 0x8003A620-0x8003BB10).
// MTH_tt_TrMatrix: cur matrix (0x00), base matrix (0x40), position (0x80), flags (0x8C, bit 0 = cur is stale).
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix {
    MTH_tt_Matrix44 m;
    MTH_tt_Matrix44 base;
    MTH_tt_Vector3 pos;
    unsigned long flags;
};

struct MTH_tt_Vector2 { float x, y; };
float MTH_Vec2CrossProductPts(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b, const MTH_tt_Vector2* c, const MTH_tt_Vector2* d);

void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* b, const MTH_tt_Matrix44* c);
void MTH_Matrix44Transp33(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* s);
void MTH_Matrix44Invert33(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* s);
void MTH_Matrix44MulTransp33(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
void MTH_Matrix44SetExtra(MTH_tt_Matrix44* m);
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
void MTH_Matrix44MakeRotUsingX(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44MakeRotUsingZ(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80038654(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                                  // zero vector
extern "C" float fn_80016250(float x);                                           // fabsf
extern "C" void fn_80036CC0(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src);   // matrix copy
extern "C" void fn_8003A7FC(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);      // out = -in
extern "C" void fn_8003A818(MTH_tt_Matrix44* out, MTH_tt_TrMatrix* in);    // scale matrix of a TrMatrix
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);                                 // squared length
extern "C" float fn_80032FAC(float x);
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);      // normalise
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);  // out = in * s
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3Angle(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* ref);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);       // v = (x, y, z)
extern "C" void fn_800381D8(MTH_tt_Matrix44* m, const MTH_tt_Vector3* axis, float angle);  // rotation matrix about axis
int MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);  // out = a - b
void MTH_Vec3AddScale(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);

// out = b * a (position: b's 3x3 applied to a.pos, then + b.pos; base and cur from the Matrix33MulTr chain)
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b) {
    MTH_Matrix44Vec3Transform(&d->pos, &b->m, &a->pos);
    MTH_Vec3Add(&d->pos, &d->pos, &b->pos);
    MTH_Matrix33MulTr(&d->base, &a->base, (const MTH_tt_Vector3*)a->base.m[3], &b->base);
    unsigned long f = a->flags | b->flags;
    d->flags = f;
    if (f & 1) {
        MTH_Matrix33MulTr(&d->m, &a->m, (const MTH_tt_Vector3*)a->m.m[3], &b->m);
    } else {
        fn_80036CC0(&d->m, &d->base);
    }
}

// Same chain as MTH_TrMatrixMul but the positions add without a transform.
extern "C" void fn_8003A6C4(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b) {
    MTH_Vec3Add(&d->pos, &a->pos, &b->pos);
    MTH_Matrix33MulTr(&d->base, &a->base, (const MTH_tt_Vector3*)a->base.m[3], &b->base);
    unsigned long f = a->flags | b->flags;
    d->flags = f;
    if (f & 1) {
        MTH_Matrix33MulTr(&d->m, &a->m, (const MTH_tt_Vector3*)a->m.m[3], &b->m);
    } else {
        fn_80036CC0(&d->m, &d->base);
    }
}

void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s) {
    MTH_Matrix44Transp33(&d->base, &s->base);
    MTH_Matrix44SetExtra(&d->base);
    fn_8001594C((MTH_tt_Vector3*)d->base.m[3]);
    if (s->flags) {
        MTH_Matrix44Invert33(&d->m, &s->m);
        MTH_Matrix44SetExtra(&d->m);
        fn_8001594C((MTH_tt_Vector3*)d->m.m[3]);
    } else {
        fn_80036CC0(&d->m, &d->base);
    }
    fn_8003A7FC(&d->pos, &s->pos);
    MTH_Matrix44Vec3Transform(&d->pos, &d->m, &d->pos);
    d->flags = s->flags;
}

// Negated copy of a vector (the engine's Vec3 negate).
extern "C" void fn_8003A7FC(MTH_tt_Vector3* out, const MTH_tt_Vector3* in) {
    register float z;
    register float xy;
    register const MTH_tt_Vector3* s = in;
    register MTH_tt_Vector3* d = out;
    asm { psq_l xy, 0(s), 0, 0; lfs z, 8(s); ps_neg xy, xy; fneg z, z; psq_st xy, 0(d), 0, 0; stfs z, 8(d) }
}

// Scale of a transform: identity when the cur matrix is stale and its 3x3 is already close to identity
// (the flag is cleared then), the 3x3 of cur * base^T otherwise.
extern "C" void fn_8003A818(MTH_tt_Matrix44* out, MTH_tt_TrMatrix* in) {
    if (in->flags & 1) {
        MTH_Matrix44MulTransp33(out, &in->m, &in->base);
        MTH_Matrix44SetExtra(out);
        if (!(fn_80016250(out->m[0][0] - 1.0f) < 0.0001f)) return;
        if (!(fn_80016250(out->m[1][1] - 1.0f) < 0.0001f)) return;
        if (!(fn_80016250(out->m[2][2] - 1.0f) < 0.0001f)) return;
        if (!(fn_80016250(out->m[0][1]) < 0.0001f)) return;
        if (!(fn_80016250(out->m[0][2]) < 0.0001f)) return;
        if (!(fn_80016250(out->m[1][0]) < 0.0001f)) return;
        if (!(fn_80016250(out->m[1][2]) < 0.0001f)) return;
        if (!(fn_80016250(out->m[2][0]) < 0.0001f)) return;
        if (!(fn_80016250(out->m[2][1]) < 0.0001f)) return;
        MTH_Matrix44SetIdentity(out);
        fn_80036CC0(&in->m, &in->base);
        in->flags &= ~1UL;
    } else {
        MTH_Matrix44SetIdentity(out);
    }
}

void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* d, const MTH_tt_Matrix44* r) {
    if (d->flags & 1) {
        MTH_tt_Matrix44 tmp;
        fn_8003A818(&tmp, d);
        MTH_Matrix33MulTr(&d->m, &tmp, (const MTH_tt_Vector3*)tmp.m[3], r);
        fn_80036CC0(&d->base, r);
    } else {
        fn_80036CC0(&d->base, r);
        fn_80036CC0(&d->m, r);
    }
}

void MTH_TrMatrixResetRotation(MTH_tt_TrMatrix* d) {
    if (d->flags & 1) {
        MTH_tt_Matrix44 tmp;
        fn_8003A818(&tmp, d);
        fn_80036CC0(&d->m, &tmp);
        MTH_Matrix44SetIdentity(&d->base);
    } else {
        MTH_Matrix44SetIdentity(&d->base);
        fn_80036CC0(&d->m, &d->base);
    }
}

void MTH_TrMatrixMakeRotUsingX(MTH_tt_TrMatrix* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Matrix44 tmp;
    MTH_Matrix44MakeRotUsingX(&tmp, a, b);
    MTH_TrMatrixSetRotation(d, &tmp);
}

void MTH_TrMatrixMakeRotUsingY(MTH_tt_TrMatrix* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Matrix44 tmp;
    fn_80038654(&tmp, a, b);
    MTH_TrMatrixSetRotation(d, &tmp);
}

void MTH_TrMatrixMakeRotUsingZ(MTH_tt_TrMatrix* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Matrix44 tmp;
    MTH_Matrix44MakeRotUsingZ(&tmp, a, b);
    MTH_TrMatrixSetRotation(d, &tmp);
}

// out = point v expressed in the local frame of tr (inverse of cur, or the transposed base with the
// translation row rewritten in place as -R^T t before the transform)
void MTH_TrMatrixVec3GlobalToLocal(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* tr, const MTH_tt_Vector3* v) {
    if (tr->flags & 1) {
        MTH_tt_Matrix44 inv;
        MTH_Matrix44Invert33(&inv, &tr->m);
        MTH_Matrix44Vec3Transform(out, &inv, v);
    } else {
        MTH_tt_Matrix44 t;
        MTH_Matrix44SetExtra(&t);
        MTH_Matrix44Transp33(&t, &tr->base);
        fn_8003A7FC((MTH_tt_Vector3*)t.m[3], (const MTH_tt_Vector3*)tr->base.m[3]);
        MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)t.m[3], &t, (MTH_tt_Vector3*)t.m[3]);
        MTH_Matrix44Vec3Transform(out, &t, v);
    }
}

// Orients the cur matrix so that one of its rows follows dir = v - pos (mode picks the row: 0 = x, 1 = y, 2 = z);
// the other rows are built from the base matrix when dir is nearly parallel to it, else by cross products.
// NONMATCHING: 99.5% the constant 0.9999 is loaded into f3 instead of f0 (register choice only)
void MTH_TrMatrixOrientTo(MTH_tt_TrMatrix* d, const MTH_tt_Vector3* v, unsigned long mode) {
    MTH_tt_Vector3 dir;
    MTH_tt_Matrix44 m;
    register const MTH_tt_Vector3* sv = v;
    register const MTH_tt_Vector3* pp = &d->pos;
    register MTH_tt_Vector3* dd = &dir;
    asm {
        psq_l f2, 0(sv), 0, 0
        psq_l f0, 0(pp), 0, 0
        ps_sub f0, f2, f0
        psq_st f0, 0(dd), 0, 0
        psq_l f1, 8(sv), 1, 0
        psq_l f0, 8(pp), 1, 0
        ps_sub f0, f1, f0
        psq_st f0, 8(dd), 1, 0
    }
    if (0.0f == PSVECMag(&dir)) return;
#define TR_ROW(i) ((MTH_tt_Vector3*)m.m[i])
#define TR_BASE(i) ((const MTH_tt_Vector3*)d->base.m[i])
    switch (mode) {
    case 0:
        fn_80033584(TR_ROW(0), &dir);
        if (fn_80016250(MTH_f32_Vec3DotProduct(TR_BASE(2), TR_ROW(0))) > 0.9999f) {
            MTH_M_VecCopy(TR_ROW(1), TR_BASE(1));
        } else {
            MTH_Vec3CrossProduct(TR_ROW(1), TR_BASE(2), TR_ROW(0));
        }
        fn_80033584(TR_ROW(1), TR_ROW(1));
        MTH_Vec3CrossProduct(TR_ROW(2), TR_ROW(0), TR_ROW(1));
        fn_80033584(TR_ROW(2), TR_ROW(2));
        break;
    case 1:
        fn_80033584(TR_ROW(1), &dir);
        if (fn_80016250(MTH_f32_Vec3DotProduct(TR_ROW(1), TR_BASE(2))) > 0.9999f) {
            MTH_M_VecCopy(TR_ROW(0), TR_BASE(0));
        } else {
            MTH_Vec3CrossProduct(TR_ROW(0), TR_ROW(1), TR_BASE(2));
        }
        fn_80033584(TR_ROW(0), TR_ROW(0));
        MTH_Vec3CrossProduct(TR_ROW(2), TR_ROW(0), TR_ROW(1));
        fn_80033584(TR_ROW(2), TR_ROW(2));
        break;
    case 2:
        fn_80033584(TR_ROW(2), &dir);
        if (fn_80016250(MTH_f32_Vec3DotProduct(TR_BASE(1), TR_ROW(2))) > 0.9999f) {
            MTH_M_VecCopy(TR_ROW(0), TR_BASE(0));
        } else {
            MTH_Vec3CrossProduct(TR_ROW(0), TR_BASE(1), TR_ROW(2));
        }
        fn_80033584(TR_ROW(0), TR_ROW(0));
        MTH_Vec3CrossProduct(TR_ROW(1), TR_ROW(2), TR_ROW(0));
        fn_80033584(TR_ROW(1), TR_ROW(1));
        break;
    }
#undef TR_ROW
#undef TR_BASE
    MTH_Matrix44SetExtra(&m);
    MTH_TrMatrixSetRotation(d, &m);
}

extern "C" float fn_8003834C(float x);                                           // sin (odd, used for h >= 0 and -h)

// Scale from the three row squared lengths of cur: max * sqrt(max), or 0 when max <= 0; 1 when cur is not stale.
float MTH_f32_TrMatrixGetMaxScaleDiag(const MTH_tt_TrMatrix* t) {
    if (t->flags & 1) {
        float s0 = fn_8001B77C((MTH_tt_Vector3*)t->m.m[0]);
        float s1 = fn_8001B77C((MTH_tt_Vector3*)t->m.m[1]);
        float mx = (float)__fsel(s0 - fn_8001B77C((MTH_tt_Vector3*)t->m.m[1]), s0, s1);
        float s2 = fn_8001B77C((MTH_tt_Vector3*)t->m.m[2]);
        mx = (float)__fsel(mx - fn_8001B77C((MTH_tt_Vector3*)t->m.m[2]), mx, s2);
        if (mx > 0.0f) {
            return mx * fn_80032FAC(mx);
        }
        return 0.0f;
    }
    return 1.0f;
}

// The engine's polynomial cosine (fn_80038438, inlined into fn_8003AE74): |a| folded by quadrant onto the series
// 1 - x/2 + x^2/24 - x^3/720 + ... in x = (folded angle)^2. The original keeps the accumulator r in one register
// (no live-range splitting): opt_lifetimes off around the helper and its caller.
#pragma push
#pragma opt_lifetimes off
inline __attribute__((always_inline)) float SlideCos(float a) {
    float x, r, c5, c4, c3, c2, c1;
    if (a < 0.0f) a = -a;
    r = -0.0000002605f;
    c1 = 0.0000247609f;
    c2 = 0.0013888397f;
    c3 = 0.04166664f;
    c4 = 0.5f;
    c5 = 1.0f;
    if (a <= 3.1415927f) {
        if (a <= 1.5707964f) {
            x = a * a;
            r = r * x + c1; r = r * x - c2; r = r * x + c3; r = r * x - c4; r = r * x + c5;
        } else {
            x = 1.5707964f - (a - 1.5707964f);
            x = x * x;
            r = r * x + c1; r = r * x - c2; r = r * x + c3; r = r * x - c4; r = r * x + c5;
            r = -r;
        }
    } else if (a < 4.712389f) {
        x = a - 3.1415927f;
        x = x * x;
        r = r * x + c1; r = r * x - c2; r = r * x + c3; r = r * x - c4; r = r * x + c5;
        r = -r;
    } else {
        x = 1.5707964f - (a - 4.712389f);
        x = x * x;
        r = r * x + c1; r = r * x - c2; r = r * x + c3; r = r * x - c4; r = r * x + c5;
    }
    return r;
}

// 2D pie-slice test: is p inside the circular sector of centre q, radius w, starting at direction r - q and
// spanning the signed angle h? Returns 0 when w <= 1e-7 or |p - q| > w. The edge directions are t = r - q and
// u = t rotated by h (cos inline, sin from fn_8003834C), swapped for a negative h; p is inside when it is on the
// inner side of both edges (perpendicular dot products >= -1e-7). For |h| > pi the slice is reflex: the sides are
// negated (s = -1) and the answer inverted.
// NONMATCHING: 98.7% FPR numbering of the sqrt temporaries and of the last ps_sub block (logic verified block by block).
// Also tried: the engine's sqrt asm idiom (rr/half/three register variables, as in IO_8007F684.cpp) gives the target's
// operand order but other registers (98.1%); autoperm found nothing.
extern "C" unsigned long fn_8003AE74(const MTH_tt_Vector2* p, const MTH_tt_Vector2* q, const MTH_tt_Vector2* r,
                                     float w, float h) {
    MTH_tt_Vector2 t, v, u;
    float s;
    unsigned long in;
    float dist;
    if (w <= 0.0000001f) return 0;
    {
        register const MTH_tt_Vector2* pp = p;
        register const MTH_tt_Vector2* pq = q;
        register float a, b, e, d2;
        dist = 0.0f;
        asm {
            psq_l a, 0(pp), 0, 0
            psq_l b, 0(pq), 0, 0
            ps_sub a, a, b
            ps_mul a, a, a
            ps_sum0 d2, a, b, a
        }
        if (d2 > 0.0f) {
            asm { frsqrte e, d2 }
            dist = d2 * ((3.0f - e * e * d2) * (e * 0.5f));
        }
        if (dist > w) return 0;
    }
    if (h > 3.1415927f) {
        s = -1.0f;
        in = 0;
    } else if (h < -3.1415927f) {
        s = -1.0f;
        in = 0;
    } else {
        in = 1;
        s = 1.0f;
    }
    float g;
    if (h < 0.0f) {
        g = -fn_8003834C(-h);
    } else {
        g = fn_8003834C(h);
    }
    float c = SlideCos(h);
    {
        register const MTH_tt_Vector2* pr = r;
        register const MTH_tt_Vector2* pq = q;
        register MTH_tt_Vector2* pt = &t;
        register float b, a;
        asm {
            psq_l a, 0(pr), 0, 0
            psq_l b, 0(pq), 0, 0
            ps_sub a, a, b
            psq_st a, 0(pt), 0, 0
        }
    }
    u.x = t.x * c - t.y * g;
    u.y = t.x * g + t.y * c;
    if (h < 0.0f) {
        float tmp;
        tmp = t.x; t.x = u.x; u.x = tmp;
        tmp = t.y; t.y = u.y; u.y = tmp;
    }
    {
        register const MTH_tt_Vector2* pp = p;
        register const MTH_tt_Vector2* pq = q;
        register MTH_tt_Vector2* pv = &v;
        register float b, a;
        asm {
            psq_l a, 0(pp), 0, 0
            psq_l b, 0(pq), 0, 0
            ps_sub a, a, b
            psq_st a, 0(pv), 0, 0
        }
    }
    float tmpy = u.y;
    u.y = -u.x * s;
    u.x = tmpy * s;
    float nx = -t.y * s;
    float ny = t.x * s;
    float d1 = nx * v.x + ny * v.y;
    float d2 = u.x * v.x + u.y * v.y;
    if (d1 >= -0.0000001f && d2 >= -0.0000001f) return in;
    return 1 - in;
}

#pragma pop

// True when the point a lies on one side of the four edges of the quad (b, c, d, e): all four cross products share a sign.
unsigned long MTH_u32_InsideQuad2D(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b, const MTH_tt_Vector2* c,
                                   const MTH_tt_Vector2* d, const MTH_tt_Vector2* e) {
    float c1 = MTH_Vec2CrossProductPts(a, b, a, c);
    float c2 = MTH_Vec2CrossProductPts(a, c, a, d);
    float c3 = MTH_Vec2CrossProductPts(a, d, a, e);
    float c4 = MTH_Vec2CrossProductPts(a, e, a, b);
    if ((c1 >= -0.0000001f && c2 >= -0.0000001f && c3 >= -0.0000001f && c4 >= -0.0000001f) ||
        (c1 <= 0.0000001f && c2 <= 0.0000001f && c3 <= 0.0000001f && c4 <= 0.0000001f)) return 1;
    return 0;
}

// z component of the cross product of (a - b) and (c - d), paired-single math
float MTH_Vec2CrossProductPts(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b, const MTH_tt_Vector2* c,
                              const MTH_tt_Vector2* d) {
    register float p, q, ab, cd, r;
    register const MTH_tt_Vector2* pa = a;
    register const MTH_tt_Vector2* pb = b;
    register const MTH_tt_Vector2* pc = c;
    register const MTH_tt_Vector2* pd = d;
    asm {
        psq_l p, 0(pa), 0, 0
        psq_l q, 0(pb), 0, 0
        ps_sub ab, p, q
        psq_l p, 0(pc), 0, 0
        psq_l q, 0(pd), 0, 0
        ps_sub cd, p, q
        ps_muls1 p, ab, cd
        ps_muls1 q, cd, ab
        fsubs r, p, q
    }
    return r;
}

// Angle between the sine and the cosine of the two directions' cross product, signed by ref.
extern "C" float fn_80038438(float f);                                           // cos
extern "C" float fn_80038310(float f);                                           // sin
extern "C" double fn_802B8440(double x);                                         // acos

// Vector copy through f1 (first pair) and f0 (second pair), the register order of the engine's copies in this function.
#define BR_VEC_COPY(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); asm { psq_l f1, 0(_s), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f1, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0 } }
// Same copy with register float locals instead of fixed f0/f1 (keeps the compiler's own floats out of f0-f2).
#define BR_VEC_COPY2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _c0, _c1; asm { psq_l _c1, 0(_s), 0, 0; psq_l _c0, 8(_s), 1, 0; psq_st _c1, 0(_d), 0, 0; psq_st _c0, 8(_d), 1, 0 } }

// Blend of the directions a and b by t (clamped to [0, 1]): the direction turns by t of the angle between them and
// the length interpolates between |a| and |b|. Null inputs pass the other one through.
void MTH_Vec3BlendRotate(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t) {
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    int done = 0;
    if (MTH_b_Vec3NullEpsilon(a, 0.0000001f)) {
        BR_VEC_COPY2(out, b);
        done = 1;
    }
    if (MTH_b_Vec3NullEpsilon(b, 0.0000001f)) {
        BR_VEC_COPY2(out, a);
        done = 1;
    }
    if (!done) {
        MTH_tt_Vector3 tmp;
        MTH_Vec3CrossProduct(&tmp, a, b);
        if (MTH_b_Vec3NullEpsilon(&tmp, 0.00001f)) {
            if (MTH_f32_Vec3DotProduct(a, b) > 0.0f) {
                BR_VEC_COPY2(out, a);
                done = 1;
            } else {
                fn_80017540(&tmp, 0.0f, a->z, -a->y);
                if (MTH_b_Vec3NullEpsilon(&tmp, 0.001f)) {
                    fn_80017540(&tmp, -a->z, 0.0f, a->x);
                    tmp.z = a->x;   // redundant store, present in the original (the call already sets z)
                }
            }
        }
        if (!done) {
            fn_80033584(&tmp, &tmp);
            float ang = t * MTH_f32_Vec3Angle(a, b, &tmp);
            MTH_tt_Matrix44 m;
            fn_800381D8(&m, &tmp, ang);
            register const MTH_tt_Vector3* av = a;
            register MTH_tt_Vector3* ov = out;
            register const float* mp = &m.m[0][0];
            register float w0, w1, w2, w3, w4;
            asm {
                psq_l w4, 0(av), 0, 0
                psq_l w1, 0(mp), 0, 0
                psq_l w3, 8(av), 1, 0
                ps_muls0 w0, w1, w4
                psq_l w1, 0x10(mp), 0, 0
                ps_madds1 w2, w1, w4, w0
                psq_l w1, 0x20(mp), 0, 0
                ps_madds0 w0, w1, w3, w2
                psq_st w0, 0(ov), 0, 0
                psq_l w2, 8(mp), 1, 0
                psq_l w0, 0x18(mp), 1, 0
                ps_merge00 w1, w2, w0
                psq_l w0, 0x28(mp), 1, 0
                ps_mul w2, w4, w1
                ps_mul w1, w3, w0
                ps_sum0 w0, w2, w0, w2
                ps_add w0, w1, w0
                psq_st w0, 8(ov), 1, 0
            }
        }
    }
    float la = PSVECMag(a);
    float lb = PSVECMag(b);
    if (!MTH_b_Vec3NullEpsilon(out, 0.0000001f)) {
        float x = (float)__fsel(t - 1.0f, lb, (1.0f - t) * la + lb * t);
        float len = (float)__fsel(t, x, la);
        fn_80033584(out, out);
        fn_80015FD4(out, out, len);
    } else {
        fn_80017540(out, 0.0f, 0.0f, 0.0f);
    }
}

// Rotates v around axis by angle: the parallel part stays, the perpendicular part turns by the angle.
void MTH_Vec3Rotate(MTH_tt_Vector3* out, const MTH_tt_Vector3* v, float angle, const MTH_tt_Vector3* axis) {
    MTH_tt_Vector3 t, w, proj, n, perp;   // declaration order decides the stack slots
    float d = MTH_f32_Vec3DotProduct(axis, v);
    float k = d / fn_8001B77C((MTH_tt_Vector3*)axis);
    fn_80015FD4(&proj, axis, k);
    fn_80010CE0(&perp, v, &proj);
    fn_80015FD4(&t, &perp, fn_80038438(angle));
    fn_80033584(&n, axis);
    MTH_Vec3CrossProduct(&w, &perp, &n);
    MTH_Vec3AddScale(&t, &t, &w, fn_80038310(angle));
    MTH_Vec3Add(out, &t, &proj);
}

// Trig pair of the angle: fn_80037CE0 takes and returns the paired-single pair (ps0/ps1) in f1.
#ifdef RS2_NATIVE
void fn_80037CE0(float x, float* s, float* c);                                   // MTH_80037498.cpp: two pointers
#else
extern "C" double fn_80037CE0(double pair);                                      // trig pair of the angle (ps0/ps1)
#endif
extern double lbl_8054F370;                                                      // the pair (-1, -1)

// Rotates v about axis by the angle s (Rodrigues): out = v*cos + axis*(axis.v/|axis|^2)*(1 - cos) + (v x axis)*sin*|axis|^-1.
// fn_80037CE0 gives the trig pair of |s| (ps0 = sin, ps1 = cos), clamped to [-1, 1] by the ps_sub/ps_abs/ps_sel
// sequence against the pair (-1, -1); for s < 0 the sine is negated (h31 = -pair) and the cosine is kept
// (h30 = swapped pair, not negated). One register variable x carries the argument, the result and the swapped pair,
// as in the original (that keeps the two ps_mr copies).
// NONMATCHING: 99.7% operand registers of the (1 - cos) subtraction (logic verified block by block)
extern "C" void fn_8003B650(MTH_tt_Vector3* out, const MTH_tt_Vector3* v, float s, const MTH_tt_Vector3* axis) {
#ifdef RS2_NATIVE
    // the paired-single block below in C: (sin |s|, cos |s|) clamped to [-1, 1], the sine negated for s < 0
    float h31, h30;
    fn_80037CE0((s >= 0.0f) ? s : -s, &h31, &h30);
    h31 = (h31 >= -1.0f) ? h31 : -1.0f;
    h31 = (h31 - 1.0f >= 0.0f) ? 1.0f : h31;
    h30 = (h30 >= -1.0f) ? h30 : -1.0f;
    h30 = (h30 - 1.0f >= 0.0f) ? 1.0f : h30;
    if (!(s >= 0.0f)) h31 = -h31;
#else
    register float sf = s;
    register const double* kp = &lbl_8054F370;
    register double h31, h30;
    register double x, a, k, d;
    if (s >= 0.0f) {
        asm { ps_merge00 x, sf, sf }
        x = fn_80037CE0(x);
        asm {
            psq_l k, 0(kp), 0, 0
            ps_sub d, x, k
            ps_abs a, k
            ps_sel k, d, x, k
            ps_sub x, k, a
            ps_sel k, x, a, k
            ps_merge10 x, k, k
            ps_mr h31, k
            ps_mr h30, x
        }
    } else {
        asm { ps_merge00 x, sf, sf; ps_neg x, x }
        x = fn_80037CE0(x);
        asm {
            psq_l k, 0(kp), 0, 0
            ps_sub d, x, k
            ps_abs a, k
            ps_sel k, d, x, k
            ps_sub x, k, a
            ps_sel k, x, a, k
            ps_neg k, k
            ps_mr h31, k
            ps_neg k, k
            ps_merge10 x, k, k
            ps_mr h30, x
        }
    }
#endif
    MTH_tt_Vector3 t14, t8;
    fn_80015FD4(&t14, v, (float)h30);
    float len2 = fn_8001B77C((MTH_tt_Vector3*)axis);
    float q = MTH_f32_Vec3DotProduct(axis, v) / len2;
    MTH_Vec3AddScale(&t14, &t14, axis, (1.0f - (float)h30) * q);
    MTH_Vec3CrossProduct(&t8, v, axis);
    float len = fn_80032FAC(len2);
    MTH_Vec3AddScale(out, &t14, &t8, (float)h31 * len);
}
// Angle cosine: dot of the normalised vectors
float MTH_f32_Vec3Cos(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Vector3 na, nb;
    fn_80033584(&na, a);
    fn_80033584(&nb, b);
    return MTH_f32_Vec3DotProduct(&na, &nb);
}

// Sine of the angle from a to b (|a x b| of the normalised directions), negated when ref is given and points against
// the cross product.
float MTH_f32_Vec3Sin(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* ref) {
    MTH_tt_Vector3 c, na, nb;
    fn_80033584(&na, a);
    fn_80033584(&nb, b);
    MTH_Vec3CrossProduct(&c, &na, &nb);
    float m = PSVECMag(&c);
    if (ref != 0) {
        if (MTH_f32_Vec3DotProduct(&c, ref) < 0.0f) {
            m = -m;
        }
    }
    return m;
}

// Signed angle from a to b (acos of the dot product), the sign taken from MTH_f32_Vec3Sin.
float MTH_f32_Vec3Angle(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* ref) {
    MTH_tt_Vector3 nb, na;
    fn_80033584(&na, a);
    fn_80033584(&nb, b);
    float d = MTH_f32_Vec3DotProduct(&na, &nb);
    if (d >= 1.0f) return 0.0f;
    float ang;
    if (d <= -1.0f) {
        ang = 3.1415927f;
    } else {
        ang = (float)fn_802B8440(d);
    }
    if (MTH_f32_Vec3Sin(a, b, ref) < 0.0f) {
        ang = -ang;
    }
    return ang;
}

// Clamps v into the cone of half-angle angle around axis (axis is normalised in place); inside the cone v is copied.
// Outside, out = |v| * (cos(angle) * axis + sin(angle) * normalize((axis x v) x axis)).
// NONMATCHING: 97.4% the target divides d / len before the cos call, reading len from its saved register (same result;
// logic verified). `d = d / len; cs = cos(angle); if (d > cs)` has the divide first but reads f1 directly (95%).
void MTH_Vec3InCone(MTH_tt_Vector3* out, const MTH_tt_Vector3* v, MTH_tt_Vector3* axis, float angle) {
    MTH_tt_Vector3 t2, t1;
    fn_80033584(axis, axis);
    float d = MTH_f32_Vec3DotProduct(axis, v);
    float len = PSVECMag(v);
    float cs;
    if (d / len > (cs = fn_80038438(angle))) {
        BR_VEC_COPY(out, v);
        return;
    }
    MTH_Vec3CrossProduct(&t1, axis, v);
    MTH_Vec3CrossProduct(&t2, &t1, axis);
    fn_80033584(&t2, &t2);
    fn_80015FD4(&t2, &t2, fn_80038310(angle));
    MTH_Vec3AddScale(&t2, &t2, axis, cs);
    fn_80015FD4(&t2, &t2, len);
    MTH_M_VecCopy(out, &t2);
}

// Projection of p on the direction dir: out = n * dot(p, n) with n = normalize(dir)
void MTH_Vec3ProjSegmentOnSegment(MTH_tt_Vector3* out, const MTH_tt_Vector3* p, const MTH_tt_Vector3* dir) {
    MTH_tt_Vector3 n;
    fn_80033584(&n, dir);
    float d = MTH_f32_Vec3DotProduct(p, &n);
    fn_80015FD4(out, &n, d);
}


