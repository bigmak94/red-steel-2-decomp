// TOO (tools) oriented-box (BV_OOBox) methods at 0x80018028-0x80018D80, plus the MTH_Matrix44Vec3Transform helper.
// BV_OOBox: base BV_BoundingVolume (kind 0x00, vptr 0x04, flags 0x08, refs 0x0C), center 0x10, size (half extents) 0x1C.
// MTH_tt_TrMatrix: 4x4 matrix (rows of 16 bytes) at 0x00, translation vector at 0x80.
// MTH_tt_Box: center 0x00, min 0x0C, max 0x18. HVecBox: a 0x00 (center), b 0x0C (extent).
// Virtual calls go through the vtable pointer at +0x04; slot at vptr + 8 + 4*index.
#include "LyN/lyn.h"

#pragma dont_inline on

struct MTH_tt_TrMatrix { MTH_tt_Matrix44 m; char pad[0x40]; MTH_tt_Vector3 pos; };
struct MTH_tt_Plane { MTH_tt_Vector3 normal; float d; };        // normal 0x00, d 0x0C
struct MTH_tt_Sphere { MTH_tt_Vector3 center; float radius; };  // center 0x00, radius 0x0C
struct MTH_tt_Box { MTH_tt_Vector3 c; MTH_tt_Vector3 mn; MTH_tt_Vector3 mx; };
struct MTH_tt_HVecBox { MTH_tt_Vector3 a; MTH_tt_Vector3 b; };

struct BV_OOBox {
    char base[0x10];
    MTH_tt_Vector3 center;   // 0x10
    MTH_tt_Vector3 size;     // 0x1C
    void GetWorldCenter(MTH_tt_Vector3& out, const MTH_tt_TrMatrix& tr) const;
    const char* str_GetName() const;
    float f32_GetVolume() const;
    bool b_ComputeAlmostSphere() const;
    void ComputeFromPoints(const MTH_tt_Vector3* pts, unsigned int n);
    unsigned long u32_Load(char* p);
    bool b_Intersect(const MTH_tt_TrMatrix& tr, const MTH_tt_Box& box) const;
    void ToAABox(const MTH_tt_TrMatrix& tr, MTH_tt_Box& box) const;
    bool b_Intersect(const MTH_tt_TrMatrix& tr, const MTH_tt_Sphere& s) const;
    bool b_IsPointInside(const MTH_tt_TrMatrix& tr, const MTH_tt_Vector3& p) const;
    void GetDistFromPlane(const MTH_tt_TrMatrix& tr, const MTH_tt_Plane& pl, float& a, float& b) const;
    void GetDistFromAABox(const MTH_tt_TrMatrix& tr, const MTH_tt_Vector3& v1, const MTH_tt_Vector3& v2,
                          float& a, float& b) const;
    void ToAABox(const MTH_tt_TrMatrix& tr, MTH_tt_HVecBox& hb) const;
    void GetDistFromOOBox(const MTH_tt_TrMatrix& tr, const MTH_tt_Matrix44& obb, const MTH_tt_Vector3& p,
                          float& a, float& b) const;
    void GetDistFromConvex(const MTH_tt_TrMatrix& tr, unsigned long nPlanes, const MTH_tt_Plane* planes,
                           unsigned long nVerts, const MTH_tt_Vector3* verts, float& a, float& b) const;
};

// Engine helpers (declared only; their own packets define them).
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);                 // out = in * s
extern "C" float fn_80016250(float f);                                                               // fabs
extern "C" void fn_80017540(MTH_tt_Vector3* out, float x, float y, float z);
extern "C" unsigned long u32_Load__17BV_BoundingVolumeFPc(void* self, char* p);
extern "C" unsigned long fn_8002CCDC(unsigned long* cursor, long kind, long flags, long pad);
extern "C" float fn_8002CE54(unsigned long* cursor, long kind, long flags);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AbsEqual(MTH_tt_Vector3* v);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* v, const MTH_tt_Matrix44* b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);

// Virtual dispatch by slot offset (vtable slot = vptr + 8 + 4*index; the offsets used here are 0x10, 0x40, 0x44).
typedef void (*BVOO_Fn2)(const void* self, void* out);
typedef void (*BVOO_Fn3)(const void* self, const void* tr, void* out);
#define BVOO_Entry(self, off) (*(void* const*)((const char*)*(void* const*)((const char*)(self) + 4) + (off)))

// out = transpose(3x3 of m) * v (the translation is added by the callers). Paired-single asm in the body.
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v) {
    register MTH_tt_Vector3* _o = out;
    register const MTH_tt_Matrix44* _m = m;
    register const MTH_tt_Vector3* _v = v;
    register float p0, p1, p2, p3, p4, p5;
    asm {
        psq_l p0, 0(_v), 0, 0
        psq_l p2, 0(_m), 0, 0
        psq_l p1, 8(_v), 1, 0
        ps_muls0 p3, p2, p0
        psq_l p2, 0x10(_m), 0, 0
        psq_l p5, 0x18(_m), 1, 0
        ps_madds1 p4, p2, p0, p3
        psq_l p2, 0x20(_m), 0, 0
        ps_madds0 p3, p2, p1, p4
        psq_l p4, 0x8(_m), 1, 0
        ps_merge00 p2, p4, p5
        psq_l p5, 0x28(_m), 1, 0
        psq_st p3, 0(_o), 0, 0
        ps_mul p4, p0, p2
        ps_mul p2, p1, p5
        ps_sum0 p0, p4, p5, p4
        ps_add p0, p2, p0
        psq_st p0, 8(_o), 1, 0
    }
}

void BV_OOBox::GetWorldCenter(MTH_tt_Vector3& out, const MTH_tt_TrMatrix& tr) const {
    MTH_Matrix44Vec3Transform(&out, &tr.m, &center);
    MTH_Vec3Add(&out, &out, &tr.pos);
}

extern "C" const char* fn_800180C4() {
    return "OOBox";
}

float BV_OOBox::f32_GetVolume() const {
    return 8.0f * (size.z * (size.x * size.y));
}

bool BV_OOBox::b_ComputeAlmostSphere() const {
    float r1 = fn_80016250(1.0f - size.y / (1e-7f + size.x));
    float r2 = fn_80016250(1.0f - size.z / (1e-7f + size.x));
    return r1 < 0.2f && r2 < 0.2f;
}

// NONMATCHING: 80% register allocation and branch layout of the min/max loop
void BV_OOBox::ComputeFromPoints(const MTH_tt_Vector3* pts, unsigned int n) {
    MTH_tt_Box box;
    if (n == 0) {
        fn_80017540(&box.mn, 0.0f, 0.0f, 0.0f);
        fn_80017540(&box.mx, 0.0f, 0.0f, 0.0f);
    } else {
        box.mn = pts[0];
        box.mx = pts[0];
        for (unsigned int i = 1; i < n; i++) {
            const MTH_tt_Vector3& p = pts[i];
            if (p.x < box.mn.x) box.mn.x = p.x;
            if (p.y < box.mn.y) box.mn.y = p.y;
            if (p.z < box.mn.z) box.mn.z = p.z;
            if (p.x > box.mx.x) box.mx.x = p.x;
            if (p.y > box.mx.y) box.mx.y = p.y;
            if (p.z > box.mx.z) box.mx.z = p.z;
        }
    }
    ((BVOO_Fn2)BVOO_Entry(this, 0x10))(this, &box);
}

unsigned long BV_OOBox::u32_Load(char* p) {
    unsigned long cursor = (unsigned long)p;
    cursor += u32_Load__17BV_BoundingVolumeFPc(this, p);
    fn_8002CCDC(&cursor, 2, 0, 0);
    center.x = fn_8002CE54(&cursor, 2, 0);
    center.y = fn_8002CE54(&cursor, 2, 0);
    center.z = fn_8002CE54(&cursor, 2, 0);
    size.x = fn_8002CE54(&cursor, 2, 0);
    size.y = fn_8002CE54(&cursor, 2, 0);
    size.z = fn_8002CE54(&cursor, 2, 0);
    return cursor - (unsigned long)p;
}

// NONMATCHING: 81% early-return chain laid out with bge skips, target uses blt to a shared li 0
bool BV_OOBox::b_Intersect(const MTH_tt_TrMatrix& tr, const MTH_tt_Box& box) const {
    MTH_tt_Box t;
    ((BVOO_Fn3)BVOO_Entry(this, 0x40))(this, &tr, &t);
    if (t.mx.x < box.mn.x) return false;
    if (t.mn.x > box.mx.x) return false;
    if (t.mx.y < box.mn.y) return false;
    if (t.mn.y > box.mx.y) return false;
    if (t.mx.z < box.mn.z) return false;
    if (t.mn.z > box.mx.z) return false;
    return true;
}

// NONMATCHING: 93% register allocation of the extent sums
void BV_OOBox::ToAABox(const MTH_tt_TrMatrix& tr, MTH_tt_Box& box) const {
    MTH_Matrix44Vec3Transform(&box.c, &tr.m, &center);
    MTH_Vec3Add(&box.c, &box.c, &tr.pos);
    MTH_tt_Vector3 e0, e1, e2, ext;
    fn_80015FD4(&e0, (const MTH_tt_Vector3*)tr.m.m[0], size.x);
    fn_80015FD4(&e1, (const MTH_tt_Vector3*)tr.m.m[1], size.y);
    fn_80015FD4(&e2, (const MTH_tt_Vector3*)tr.m.m[2], size.z);
    MTH_Vec3AbsEqual(&e0);
    MTH_Vec3AbsEqual(&e1);
    MTH_Vec3AbsEqual(&e2);
    MTH_Vec3Add(&ext, &e0, &e1);
    MTH_Vec3Add(&ext, &ext, &e2);
    MTH_M_VecCopy(&box.c, &box.c);
    fn_80010CE0(&box.mn, &box.c, &ext);
    MTH_Vec3Add(&box.mx, &box.c, &ext);
}

// NONMATCHING: 99% register allocation of the squared-distance sum
bool BV_OOBox::b_Intersect(const MTH_tt_TrMatrix& tr, const MTH_tt_Sphere& s) const {
    MTH_tt_Box t;
    ((BVOO_Fn3)BVOO_Entry(this, 0x40))(this, &tr, &t);
    float d2 = 0.0f;
    float d;
    d = t.mn.x - s.center.x;
    if (d > 0.0f) d2 = d * d;
    d = t.mn.y - s.center.y;
    if (d > 0.0f) d2 = d * d + d2;
    d = t.mn.z - s.center.z;
    if (d > 0.0f) d2 = d * d + d2;
    d = s.center.x - t.mx.x;
    if (d > 0.0f) d2 = d * d + d2;
    d = s.center.y - t.mx.y;
    if (d > 0.0f) d2 = d * d + d2;
    d = s.center.z - t.mx.z;
    if (d > 0.0f) d2 = d * d + d2;
    return d2 < s.radius * s.radius;
}

// NONMATCHING: 94% fabs as builtin, register allocation of the final test
bool BV_OOBox::b_IsPointInside(const MTH_tt_TrMatrix& tr, const MTH_tt_Vector3& p) const {
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, &tr);
    MTH_tt_Vector3 q;
    MTH_Matrix44Vec3Transform(&q, &inv.m, &p);
    MTH_Vec3Add(&q, &q, &inv.pos);
    fn_80010CE0(&q, &q, &center);
    if (__fabs(q.x) > size.x) return false;
    if (__fabs(q.y) > size.y) return false;
    return !(__fabs(q.z) > size.z);
}

// NONMATCHING: 99% register allocation
void BV_OOBox::GetDistFromPlane(const MTH_tt_TrMatrix& tr, const MTH_tt_Plane& pl, float& a, float& b) const {
    MTH_tt_Vector3 c, e0, e1, e2;
    MTH_Matrix44Vec3Transform(&c, &tr.m, &center);
    MTH_Vec3Add(&c, &c, &tr.pos);
    fn_80015FD4(&e0, (const MTH_tt_Vector3*)tr.m.m[0], size.x);
    fn_80015FD4(&e1, (const MTH_tt_Vector3*)tr.m.m[1], size.y);
    fn_80015FD4(&e2, (const MTH_tt_Vector3*)tr.m.m[2], size.z);
    float base = pl.d + MTH_f32_Vec3DotProduct(&pl.normal, &c);
    float ext = fn_80016250(MTH_f32_Vec3DotProduct(&e1, &pl.normal));
    ext = fn_80016250(MTH_f32_Vec3DotProduct(&e0, &pl.normal)) + ext;
    ext = fn_80016250(MTH_f32_Vec3DotProduct(&e2, &pl.normal)) + ext;
    a = base + ext;
    b = base - ext;
}

// NONMATCHING: 98% register allocation of the max chain
void BV_OOBox::GetDistFromAABox(const MTH_tt_TrMatrix& tr, const MTH_tt_Vector3& v1, const MTH_tt_Vector3& v2,
                                float& a, float& b) const {
    MTH_tt_HVecBox hb;
    ((BVOO_Fn3)BVOO_Entry(this, 0x44))(this, &tr, &hb);
    MTH_tt_Vector3 tmp, t14, t8;
    fn_80010CE0(&tmp, &hb.a, &v1);
    MTH_Vec3AbsEqual(&tmp);
    fn_80010CE0(&tmp, &tmp, &v2);
    fn_80010CE0(&t14, &tmp, &hb.b);
    MTH_Vec3Add(&t8, &tmp, &hb.b);
    // max over the three components as fsub + fsel (the engine's max pattern); each step stores through the reference.
    register float dd, x0, x1, x2;
    x0 = t14.x; x1 = t14.y;
    asm { fsubs dd, x0, x1; fsel dd, dd, x0, x1; frsp x0, dd }
    b = x0;
    x2 = t14.z;
    asm { fsubs dd, x0, x2; fsel dd, dd, x0, x2; frsp dd, dd }
    b = dd;
    x0 = t8.x; x1 = t8.y;
    asm { fsubs dd, x0, x1; fsel dd, dd, x0, x1; frsp x0, dd }
    a = x0;
    x2 = t8.z;
    asm { fsubs dd, x0, x2; fsel dd, dd, x0, x2; frsp dd, dd }
    a = dd;
}

void BV_OOBox::ToAABox(const MTH_tt_TrMatrix& tr, MTH_tt_HVecBox& hb) const {
    MTH_Matrix44Vec3Transform(&hb.a, &tr.m, &center);
    MTH_Vec3Add(&hb.a, &hb.a, &tr.pos);
    MTH_tt_Vector3 e0, e1, e2;
    fn_80015FD4(&e0, (const MTH_tt_Vector3*)tr.m.m[0], size.x);
    fn_80015FD4(&e1, (const MTH_tt_Vector3*)tr.m.m[1], size.y);
    fn_80015FD4(&e2, (const MTH_tt_Vector3*)tr.m.m[2], size.z);
    MTH_Vec3AbsEqual(&e0);
    MTH_Vec3AbsEqual(&e1);
    MTH_Vec3AbsEqual(&e2);
    MTH_Vec3Add(&hb.b, &e0, &e1);
    MTH_Vec3Add(&hb.b, &hb.b, &e2);
}

// NONMATCHING: 0% target is paired-single matrix code (psq_l/ps_madd), not reproduced; logic follows the asm, MulTr treated as opaque
void BV_OOBox::GetDistFromOOBox(const MTH_tt_TrMatrix& tr, const MTH_tt_Matrix44& obb, const MTH_tt_Vector3& p,
                                float& a, float& b) const {
    // M: transpose of the 3x3 of obb, row 3 = -(translation) rotated; T = MulTr(tr, tr.pos, M).
    MTH_tt_Matrix44 M, T;
    M.m[0][0] = obb.m[0][0]; M.m[0][1] = obb.m[1][0]; M.m[0][2] = obb.m[2][0]; M.m[0][3] = 0.0f;
    M.m[1][0] = obb.m[0][1]; M.m[1][1] = obb.m[1][1]; M.m[1][2] = obb.m[2][1]; M.m[1][3] = 0.0f;
    M.m[2][0] = obb.m[0][2]; M.m[2][1] = obb.m[1][2]; M.m[2][2] = obb.m[2][2]; M.m[2][3] = 0.0f;
    M.m[3][0] = -obb.m[3][0];
    M.m[3][1] = -obb.m[3][1];
    M.m[3][2] = -obb.m[3][2];
    M.m[3][3] = 1.0f;
    MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)M.m[3], &M, (const MTH_tt_Vector3*)M.m[3]);
    MTH_Matrix33MulTr(&T, &tr.m, &tr.pos, &M);

    MTH_tt_Vector3 c, e, lo, hi;
    c.x = T.m[0][0] * center.x + T.m[1][0] * center.y + T.m[2][0] * center.z + T.m[3][0];
    c.y = T.m[0][1] * center.x + T.m[1][1] * center.y + T.m[2][1] * center.z + T.m[3][1];
    c.z = T.m[0][2] * center.x + T.m[1][2] * center.y + T.m[2][2] * center.z + T.m[3][2];
    MTH_Vec3AbsEqual(&c);
    fn_80010CE0(&c, &c, &p);
    e.x = MTH_f32_Vec3DotProduct(&size, (const MTH_tt_Vector3*)T.m[0]);
    e.y = MTH_f32_Vec3DotProduct(&size, (const MTH_tt_Vector3*)T.m[1]);
    e.z = MTH_f32_Vec3DotProduct(&size, (const MTH_tt_Vector3*)T.m[2]);
    MTH_Vec3AbsEqual(&e);
    fn_80010CE0(&lo, &c, &e);
    MTH_Vec3Add(&hi, &c, &e);
    float m = lo.x - lo.y >= 0.0f ? lo.x : lo.y;
    m = m - lo.z >= 0.0f ? m : lo.z;
    b = m;
    m = hi.x - hi.y >= 0.0f ? hi.x : hi.y;
    m = m - hi.z >= 0.0f ? m : hi.z;
    a = m;
}

// NONMATCHING: 92% register allocation; target never reads nVerts/verts
void BV_OOBox::GetDistFromConvex(const MTH_tt_TrMatrix& tr, unsigned long nPlanes, const MTH_tt_Plane* planes,
                                 unsigned long nVerts, const MTH_tt_Vector3* verts, float& a, float& b) const {
    (void)nVerts;
    (void)verts;
    MTH_tt_Vector3 c, e0, e1, e2;
    MTH_Matrix44Vec3Transform(&c, &tr.m, &center);
    MTH_Vec3Add(&c, &c, &tr.pos);
    fn_80015FD4(&e0, (const MTH_tt_Vector3*)tr.m.m[0], size.x);
    fn_80015FD4(&e1, (const MTH_tt_Vector3*)tr.m.m[1], size.y);
    fn_80015FD4(&e2, (const MTH_tt_Vector3*)tr.m.m[2], size.z);

    const MTH_tt_Plane* pl = planes;
    float base = pl->d + MTH_f32_Vec3DotProduct(&pl->normal, &c);
    float ext = fn_80016250(MTH_f32_Vec3DotProduct(&e1, &pl->normal));
    ext = fn_80016250(MTH_f32_Vec3DotProduct(&e0, &pl->normal)) + ext;
    ext = fn_80016250(MTH_f32_Vec3DotProduct(&e2, &pl->normal)) + ext;
    float lo = base - ext;
    float hi = base + ext;
    for (unsigned long i = 1; i < nPlanes; i++) {
        pl = &planes[i];
        base = pl->d + MTH_f32_Vec3DotProduct(&pl->normal, &c);
        ext = fn_80016250(MTH_f32_Vec3DotProduct(&e1, &pl->normal));
        ext = fn_80016250(MTH_f32_Vec3DotProduct(&e0, &pl->normal)) + ext;
        ext = fn_80016250(MTH_f32_Vec3DotProduct(&e2, &pl->normal)) + ext;
        float l = base - ext;
        if (l > lo) lo = l;
        float h = base + ext;
        if (h > hi) hi = h;
    }
    a = hi;
    b = lo;
}
