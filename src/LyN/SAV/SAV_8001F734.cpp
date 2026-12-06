// SAV: save-stream helpers. lbl_804A0E98 holds two byte streams: A at +0 (base, cap, used) and B at +0xC
// (base, cap, used), flag at +0x18. Records are [w0][w4][size][data...] with data at +0xC.
// The 40-word table lbl_804A0ED0 and the 6-row table lbl_804A0EB8 are the per-slot state (see SAV_80020AC4.cpp).

#include "LyN/lyn.h"

extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_800404E8(void*, void*, unsigned long);   // heap realloc
extern "C" void fn_802AB9F8(void* dst, const void* src, unsigned long n);   // move bytes
extern "C" void fn_800212E4(long slot);
extern "C" char* fn_80020AC4(unsigned long used);
extern char lbl_804A807C[0x480];                   // heap object
bool MTH_b_PointInSphere(MTH_tt_Vector3* a, float r, MTH_tt_Vector3* b);

// The whole block at lbl_804A0E98 is one object for the compiler: the slot tables follow the stream header.
struct SAV_Str_ {
    char* baseA;          // +0x00
    unsigned long capA;   // +0x04
    unsigned long usedA;  // +0x08
    char* baseB;          // +0x0C
    unsigned long capB;   // +0x10
    unsigned long usedB;  // +0x14
    unsigned long flag;   // +0x18
    unsigned long w1C;
    char* rows[6];             // +0x20 = lbl_804A0EB8
    unsigned long tab[40];     // +0x38 = lbl_804A0ED0
};
extern SAV_Str_ lbl_804A0E98;

struct SAV_Blk_ {
    unsigned long w0, w4, size;   // data at +0xC
};
extern "C" char* fn_80020820(unsigned long used);
extern "C" char* fn_80020880(SAV_Blk_* a, unsigned long newSize);
extern "C" char* fn_80020B24(SAV_Blk_* a, unsigned long pos);

// Helpers of the triangle-box test (defined in the neighbouring SAV packets)
extern "C" long fn_8001DA6C(MTH_tt_Vector3* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c,
                            MTH_tt_Vector3* n, unsigned long flag);
int INT_FacePlane(MTH_tt_Vector3* p, MTH_tt_Vector3* lo, MTH_tt_Vector3* hi);
int INT_Bevel2D(MTH_tt_Vector3* p, MTH_tt_Vector3* lo, MTH_tt_Vector3* hi);
int INT_Bevel3D(MTH_tt_Vector3* p, MTH_tt_Vector3* lo, MTH_tt_Vector3* hi);
int INT_CheckLine(MTH_tt_Vector3* a, MTH_tt_Vector3* b, long mask, MTH_tt_Vector3* lo, MTH_tt_Vector3* hi);

// 0x8001F734 INT_b_TriangleAABBox (1384 bytes): triangle A,B,C against the box lo..hi.
// Per-vertex outcodes (face, 2D bevel <<8, 3D bevel <<24); a shared outcode rejects. Then the three edges
// (CheckLine with the combined codes), then the triangle normal N = (B-A) x (C-A) and the four box diagonals:
// each diagonal is cut by the triangle plane, and the cut point inside the triangle means overlap.
// NONMATCHING: 100% two addi of the cross-product block are in the other order; logic verified
#define SAV_TRI_DIAG_TAIL                                  \
    fn_80010CE0(&v20, A, &v38);                            \
    fn_80010CE0(&v14, &v2c, &v38);                         \
    d14 = MTH_f32_Vec3DotProduct(&v14, &N);                \
    t = MTH_f32_Vec3DotProduct(&v20, &N) / d14;            \
    fn_80015FD4(&P, &v14, t);                              \
    MTH_Vec3AddEqual(&P, &v38)

long INT_b_TriangleAABBox(MTH_tt_Vector3* A, MTH_tt_Vector3* B, MTH_tt_Vector3* C, MTH_tt_Vector3* lo,
                          MTH_tt_Vector3* hi) {
    MTH_tt_Vector3 eAB, eAC, eBC, N, v38, v2c, v20, v14, P;
    float d14, t;
    long fA = INT_FacePlane(A, lo, hi);
    if (fA == 0) return 1;
    long fB = INT_FacePlane(B, lo, hi);
    if (fB == 0) return 1;
    long fC = INT_FacePlane(C, lo, hi);
    if (fC == 0) return 1;
    if (fA & fB & fC) return 0;
    fA |= INT_Bevel2D(A, lo, hi) << 8;
    fB |= INT_Bevel2D(B, lo, hi) << 8;
    fC |= INT_Bevel2D(C, lo, hi) << 8;
    if (fA & fB & fC) return 0;
    fA |= INT_Bevel3D(A, lo, hi) << 24;
    fB |= INT_Bevel3D(B, lo, hi) << 24;
    fC |= INT_Bevel3D(C, lo, hi) << 24;
    if (fA & fB & fC) return 0;

    if ((fA & fB) == 0) {
        if (INT_CheckLine(A, B, fA | fB, lo, hi)) return 1;
    }
    if ((fA & fC) == 0) {
        if (INT_CheckLine(A, C, fA | fC, lo, hi)) return 1;
    }
    if ((fB & fC) == 0) {
        if (INT_CheckLine(B, C, fB | fC, lo, hi)) return 1;
    }

    fn_80010CE0(&eAB, B, A);
    fn_80010CE0(&eAC, C, A);
    fn_80010CE0(&eBC, C, B);
    {
        // N = eAB x eAC with paired singles (f4 = eAC.xy, f5 = eAB.xy, s0 = eAB.z, f3 = eAC.z)
        register float* pAB = (float*)&eAB;
        register float* pAC = (float*)&eAC;
        register float* pN = (float*)&N;
        register float s0, f1v, f2v, f3v, f4v, f5v;
        asm {
            psq_l f4v, 0(pAC), 0, 0
            psq_l f5v, 0(pAB), 0, 0
            lfs s0, 8(pAB)
            ps_merge10 f1v, f4v, f4v
            ps_mul f2v, f4v, s0
            lfs f3v, 8(pAC)
            ps_muls0 s0, f4v, f5v
            ps_msub f2v, f5v, f3v, f2v
            ps_msub s0, f5v, f1v, s0
            ps_merge11 f4v, f2v, f2v
            ps_merge01 f5v, f2v, s0
            psq_st f4v, 0(pN), 1, 0
            ps_neg f5v, f5v
            psq_st f5v, 4(pN), 0, 0
        }
    }

    v38.x = lo->x; v38.y = lo->y; v38.z = lo->z;
    v2c.x = hi->x; v2c.y = hi->y; v2c.z = hi->z;
    SAV_TRI_DIAG_TAIL;
    if (fn_8001DA6C(&P, A, B, C, &N, 0)) return 1;

    v38.x = lo->x; v38.y = hi->y; v38.z = lo->z;
    v2c.x = hi->x; v2c.y = lo->y; v2c.z = hi->z;
    SAV_TRI_DIAG_TAIL;
    if (fn_8001DA6C(&P, A, B, C, &N, 0)) return 1;

    v38.x = hi->x; v38.y = hi->y; v38.z = lo->z;
    v2c.x = lo->x; v2c.y = lo->y; v2c.z = hi->z;
    SAV_TRI_DIAG_TAIL;
    if (fn_8001DA6C(&P, A, B, C, &N, 0)) return 1;

    v38.x = hi->x; v38.y = lo->y; v38.z = lo->z;
    v2c.x = lo->x; v2c.y = hi->y; v2c.z = hi->z;
    SAV_TRI_DIAG_TAIL;
    return fn_8001DA6C(&P, A, B, C, &N, 0) != 0;
}

// 0x8001FC9C: slab test of the ray origin + t*dir against the box (MTH_tt_Box: centre, lo, hi).
// Returns inRet when the origin is inside the box, else the entry axis + 1 (0 = miss).
struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24

unsigned long INT_u32_FullRayAABBox(MTH_tt_Vector3* orig, MTH_tt_Vector3* dir, MTH_tt_Box* box, float maxT,
                                    MTH_tt_Vector3* hit, float* tOut, unsigned long inRet) {
    float plane[3];
    MTH_tt_Vector3 hitLocal;
    float tLocal;
    unsigned long face[3];
    unsigned long inside = 1;
    if (orig->x < box->lo.x) { plane[0] = box->lo.x; face[0] = 1; inside = 0; }
    else if (orig->x > box->hi.x) { plane[0] = box->hi.x; face[0] = 0; inside = 0; }
    else face[0] = 2;
    if (orig->y < box->lo.y) { plane[1] = box->lo.y; face[1] = 1; inside = 0; }
    else if (orig->y > box->hi.y) { plane[1] = box->hi.y; face[1] = 0; inside = 0; }
    else face[1] = 2;
    if (orig->z < box->lo.z) { plane[2] = box->lo.z; face[2] = 1; inside = 0; }
    else if (orig->z > box->hi.z) { plane[2] = box->hi.z; face[2] = 0; inside = 0; }
    else face[2] = 2;
    if (!hit) hit = &hitLocal;
    if (!tOut) tOut = &tLocal;
    if (inside) return inRet;

    unsigned long ax = 0;
    float tn;
    if (face[0] != 2 && dir->x != 0.0f) tn = (plane[0] - orig->x) / dir->x;
    else tn = -1.0f;
    if (face[1] != 2 && dir->y != 0.0f) {
        float t1 = (plane[1] - orig->y) / dir->y;
        if (t1 > tn) { tn = t1; ax = 1; }
    }
    if (face[2] != 2 && dir->z != 0.0f) {
        float t2 = (plane[2] - orig->z) / dir->z;
        if (t2 > tn) { tn = t2; ax = 2; }
    }
    if (tn < 0.0f || tn > maxT) return 0;
    if (tOut) *tOut = tn;

    if (ax != 0) {
        hit->x = orig->x + tn * dir->x;
        if (hit->x < box->lo.x || hit->x > box->hi.x) return 0;
    } else hit->x = plane[0];
    if (ax != 1) {
        hit->y = orig->y + tn * dir->y;
        if (hit->y < box->lo.y || hit->y > box->hi.y) return 0;
    } else hit->y = plane[1];
    if (ax != 2) {
        hit->z = orig->z + tn * dir->z;
        if (hit->z < box->lo.z || hit->z > box->hi.z) return 0;
    } else hit->z = plane[2];
    return ax + 1;
}

// NONMATCHING: 93% the hit path of the plane tests is laid out as a shared branch in the target
// 0x8001FF30: segment against the box lo..hi: endpoint tests, then the six face crossings (SegmentPlaneZ with the
// axes cycled). lbl_8054DB60 / lbl_8054DB64 are debug switches that force the answer to 1.
extern long lbl_8054DB60;
extern long lbl_8054DB64;
long INT_b_SegmentPlaneZ(float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8,
                         float a9, float a10, float a11);
bool MTH_b_Vec3InsideAABB(const MTH_tt_Vector3* lo, const MTH_tt_Vector3* hi, const MTH_tt_Vector3* p);

long INT_b_SegmentAABBox3(const MTH_tt_Vector3* lo, const MTH_tt_Vector3* hi, const MTH_tt_Vector3* a,
                          const MTH_tt_Vector3* b, const MTH_tt_Vector3* q0, const MTH_tt_Vector3* q1) {
    if (lbl_8054DB60 != 0) return 1;
    long ok = 0;
    do {
        if (!(hi->x < q0->x)) break;
        if (!(q1->x < lo->x)) break;
        if (!(hi->y < q0->y)) break;
        if (!(q1->y < lo->y)) break;
        if (!(hi->z < q0->z)) break;
        if (!(q1->z < lo->z)) break;
        ok = 1;
    } while (0);
    if (ok == 0) return 0;
    if (lbl_8054DB64 != 0) return 1;
    if (MTH_b_Vec3InsideAABB(lo, hi, a)) return 1;
    if (MTH_b_Vec3InsideAABB(lo, hi, b)) return 1;
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, b, a);
    long r = 0;
    do {
        if (!(a->x <= lo->x)) {
            if (INT_b_SegmentPlaneZ(lo->y, lo->z, hi->y, hi->z, lo->x, a->y, a->z, a->x, d.y, d.z, d.x)) { r = 1; }
        }
        if (!(a->x >= hi->x)) {
            if (INT_b_SegmentPlaneZ(lo->y, lo->z, hi->y, hi->z, hi->x, a->y, a->z, a->x, d.y, d.z, d.x)) { r = 1; }
        }
        if (!(a->y <= lo->y)) {
            if (INT_b_SegmentPlaneZ(lo->z, lo->x, hi->z, hi->x, lo->y, a->z, a->x, a->y, d.z, d.x, d.y)) { r = 1; }
        }
        if (!(a->y >= hi->y)) {
            if (INT_b_SegmentPlaneZ(lo->z, lo->x, hi->z, hi->x, hi->y, a->z, a->x, a->y, d.z, d.x, d.y)) { r = 1; }
        }
        if (!(a->z <= lo->z)) {
            if (INT_b_SegmentPlaneZ(lo->x, lo->y, hi->x, hi->y, lo->z, a->x, a->y, a->z, d.x, d.y, d.z)) { r = 1; }
        }
        if (!(a->z >= hi->z)) {
            if (INT_b_SegmentPlaneZ(lo->x, lo->y, hi->x, hi->y, hi->z, a->x, a->y, a->z, d.x, d.y, d.z)) { r = 1; }
        }
    } while (0);
    return r;
}

// 0x80020258: point inside the box lo..hi (all three axes, inclusive)
bool MTH_b_Vec3InsideAABB(const MTH_tt_Vector3* lo, const MTH_tt_Vector3* hi, const MTH_tt_Vector3* p) {
    bool r = 0;
    if (p->x >= lo->x && p->x <= hi->x && p->y >= lo->y && p->y <= hi->y && p->z >= lo->z && p->z <= hi->z) r = 1;
    return r;
}

// 0x800202D4: segment crossing a plane z = 0 test (11 float arguments; 9-11 on the stack)
// NONMATCHING: 81% the target returns with bnelr on each failed test; the C form branches to a li
long INT_b_SegmentPlaneZ(float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8,
                         float a9, float a10, float a11) {
    float t = (a5 - a8) / a11;
    float x = t * a9 + a6;
    float y = t * a10 + a7;
    long r = 0;
    if (x < a1 && x > a3 && y < a2 && y > a4) r = 1;
    return r;
}

// NONMATCHING: 97% the return value is compiled as an fcmpo + unordered-bit test (!isnan) in the target; logic verified
int INT_b_FullRayTriangle(MTH_tt_Vector3* orig, MTH_tt_Vector3* dir, MTH_tt_Vector3* v0, MTH_tt_Vector3* v1,
                          MTH_tt_Vector3* v2, float* t, MTH_tt_Vector3* out) {
    MTH_tt_Vector3 e1, e2, tvec, pvec, qvec, tmp;
    fn_80010CE0(&e1, v1, v0);
    fn_80010CE0(&e2, v2, v0);
    MTH_Vec3CrossProduct(&pvec, dir, &e2);
    float det = MTH_f32_Vec3DotProduct(&e1, &pvec);
    if (det < 0.0000001f && det > -0.0000001f) return 0;
    float inv = 1.0f / det;
    fn_80010CE0(&tvec, orig, v0);
    float u = inv * MTH_f32_Vec3DotProduct(&tvec, &pvec);
    if (u < 0.0f || u > 1.0f) return 0;
    MTH_Vec3CrossProduct(&qvec, &tvec, &e1);
    float v = inv * MTH_f32_Vec3DotProduct(dir, &qvec);
    if (v < 0.0f || u + v > 1.0f) return 0;
    fn_80015FD4(&tmp, v2, v);
    fn_80015FD4(out, v1, u);
    MTH_Vec3AddEqual(out, &tmp);
    fn_80015FD4(&tmp, v0, (1.0f - u) - v);
    MTH_Vec3AddEqual(out, &tmp);
    float tt = inv * MTH_f32_Vec3DotProduct(&e2, &qvec);
    *t = tt;
    return !(tt != tt);   // 1 unless t is NaN (target codegen: fcmpo + unordered bit)
}

// NONMATCHING: 67% float loads and the six stack slots are scheduled differently; logic verified
// 0x80020510: sphere (centre c, radius r) overlaps the box lo..hi. Returns a bit pattern: the sign bits of the six
// slack values are OR-ed and inverted into bit 31 (0x80000000 = overlap).
long INT_b_SphereAABBox(MTH_tt_Vector3* c, float r, MTH_tt_Vector3* lo, MTH_tt_Vector3* hi) {
    float d[6];
    d[0] = c->x - (lo->x - r);
    d[1] = c->y - (lo->y - r);
    d[2] = c->z - (lo->z - r);
    d[3] = (hi->x + r) - c->x;
    d[4] = (hi->y + r) - c->y;
    d[5] = (hi->z + r) - c->z;
    unsigned long* w = (unsigned long*)d;
    unsigned long s = w[0] | w[1];
    s = w[2] | s;
    unsigned long t = w[4] | w[3];
    s = t | s;
    s = w[5] | s;
    return (long)((s & 0x80000000) ^ 0x80000000);
}

// 0x800205BC: radius sum, then the point-in-sphere test (tail call)
extern "C" bool fn_800205BC(MTH_tt_Vector3* a, float ra, MTH_tt_Vector3* b, float rb) {
    return MTH_b_PointInSphere(a, ra + rb, b);
}

// 0x800205C4: reset the six slot tables
extern "C" void fn_800205C4() {
    for (unsigned long i = 0; i < 6; i++) fn_800212E4(i);
}

// NONMATCHING: 81% the target keeps the stream base in one register and reloads the table pointers; register/scheduling only
// 0x80020600: clear the stream header and the per-slot tables
extern "C" void fn_80020600() {
    SAV_Str_* s = &lbl_804A0E98;
    memset(s, 0, 0x1C);
    s->tab[0] = 0;
    unsigned long* tab = s->tab;
    char** rows = s->rows;
    for (unsigned long i = 0; i < 6; i++) {
        rows[i] = 0;
        tab[i + 1] = 0;
        tab[i + 7] = 0;
        tab[i + 27] = 0;
    }
    s->tab[25] = 0;
    s->tab[26] = 0;
}

extern "C" void fn_80020684() {}

extern "C" void fn_80020688() {
    lbl_804A0E98.flag = 0;
}

// Stream A: find or append a record (w0, w4, size); returns the record
extern "C" char* fn_8002069C(unsigned long w0, unsigned long w4, unsigned long size) {
    unsigned long rem = lbl_804A0E98.usedA;
    SAV_Blk_* p = (SAV_Blk_*)lbl_804A0E98.baseA;
    SAV_Blk_* r = 0;
    long hit = 0;
    while (rem != 0) {
        r = p;
        if (p->w0 == w0 && p->w4 == w4) {
            hit = 1;
            break;
        }
        unsigned long adv = p->size + 0xC;
        p = (SAV_Blk_*)((char*)p + adv);
        rem -= adv;
    }
    if (hit == 0) {
        fn_80020820(lbl_804A0E98.usedA + size + 0xC);
        r = (SAV_Blk_*)((char*)lbl_804A0E98.baseA + lbl_804A0E98.usedA - (size + 0xC));
        r->w0 = w0;
        r->w4 = w4;
        r->size = size;
    } else {
        if (size != r->size) {
            fn_80020880(r, size);
            r->size = size;
        }
    }
    return (char*)r;
}

// Stream B: the same search and append for the B stream
extern "C" char* fn_80020940(unsigned long w0, unsigned long w4, unsigned long size) {
    unsigned long rem = lbl_804A0E98.usedB;
    SAV_Blk_* p = (SAV_Blk_*)lbl_804A0E98.baseB;
    SAV_Blk_* r = 0;
    long hit = 0;
    while (rem != 0) {
        r = p;
        if (p->w0 == w0 && p->w4 == w4) {
            hit = 1;
            break;
        }
        unsigned long adv = p->size + 0xC;
        p = (SAV_Blk_*)((char*)p + adv);
        rem -= adv;
    }
    if (hit == 0) {
        fn_80020AC4(lbl_804A0E98.usedB + size + 0xC);
        r = (SAV_Blk_*)((char*)lbl_804A0E98.baseB + lbl_804A0E98.usedB - (size + 0xC));
        r->w0 = w0;
        r->w4 = w4;
        r->size = size;
    } else {
        if (size != r->size) {
            fn_80020B24(r, size);
            r->size = size;
        }
    }
    return (char*)r;
}

// Append a record to stream A with data copied from src; returns the new used count
extern "C" unsigned long fn_80020788(unsigned long w0, unsigned long w4, const void* src, unsigned long size) {
    char* rec = fn_8002069C(w0, w4, size);
    memcpy(rec + 0xC, src, size);
    return lbl_804A0E98.usedA;
}

// Append a zeroed record to stream A; returns the new used count
extern "C" unsigned long fn_800207D8(unsigned long w0, unsigned long w4, unsigned long size) {
    char* rec = fn_8002069C(w0, w4, size);
    memset(rec + 0xC, 0, size);
    return lbl_804A0E98.usedA;
}

// Stream A: set the used count, grow the buffer when needed; returns the base
extern "C" char* fn_80020820(unsigned long used) {
    lbl_804A0E98.usedA = used;
    if (used <= lbl_804A0E98.capA) return lbl_804A0E98.baseA;
    lbl_804A0E98.capA = used + 0x400;
    return lbl_804A0E98.baseA = (char*)fn_800404E8(lbl_804A807C, lbl_804A0E98.baseA, lbl_804A0E98.capA);
}

// Stream A: resize a record in place (shifting the tail), returns the base
extern "C" char* fn_80020880(SAV_Blk_* a, unsigned long newSize) {
    unsigned long usedOld = lbl_804A0E98.usedA;
    lbl_804A0E98.usedA = usedOld + (newSize - a->size);
    if (newSize > lbl_804A0E98.capA) {
        lbl_804A0E98.capA = lbl_804A0E98.usedA + 0x400;
        lbl_804A0E98.baseA = (char*)fn_800404E8(lbl_804A807C, lbl_804A0E98.baseA, lbl_804A0E98.capA);
    }
    fn_802AB9F8((char*)a + newSize + 0xC, (char*)a + a->size + 0xC, usedOld - a->size);
    return lbl_804A0E98.baseA;
}

extern "C" char* fn_80020914(unsigned long* out) {
    *out = lbl_804A0E98.usedA;
    return lbl_804A0E98.baseA;
}

extern "C" void fn_8002092C() {
    lbl_804A0E98.usedA = 0;
}

// Stream B append with data copied from src; returns the new used count
extern "C" unsigned long fn_80020A2C(unsigned long w0, unsigned long w4, const void* src, unsigned long size) {
    char* rec = fn_80020940(w0, w4, size);
    memcpy(rec + 0xC, src, size);
    return lbl_804A0E98.usedB;
}

// Stream B append with zeroed data; returns the new used count
extern "C" unsigned long fn_80020A7C(unsigned long w0, unsigned long w4, unsigned long size) {
    char* rec = fn_80020940(w0, w4, size);
    memset(rec + 0xC, 0, size);
    return lbl_804A0E98.usedB;
}
