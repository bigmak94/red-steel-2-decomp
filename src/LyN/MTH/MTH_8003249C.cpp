// MTH box / vector helpers (main.dol 0x8003249C-0x80034734, packet D0288): MTH_tt_Box load/set/transform/merge,
// box-point distance tests, vector normalize / add-scale, f32 sqrt helpers, TOOsarray and TOOvector<unsigned long>
// element helpers. MTH_tt_Box = { center, lo, hi } (0x24 bytes), same layout as ACT_801852A0.
#include "LyN/lyn.h"

struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24
struct MTH_tt_TrMatrix { MTH_tt_Matrix44 m0; MTH_tt_Matrix44 m1; MTH_tt_Vector3 trans; };   // matrices at +0 / +0x40, translation +0x80 (tail unknown)
struct TOOvec_ul { unsigned long* data; unsigned long count; unsigned long max; };  // TOOvector<unsigned long,Ul,0>

extern char lbl_804A807C[0x480];                 // engine heap
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);       // v = (x, y, z)
extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float k); // d = s * k
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                                   // zero a vector
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);                                  // squared length
extern "C" void fn_8002CE84(MTH_tt_Vector3* d, void* cursor, long kind, long flags); // read vector from stream
extern "C" void fn_8002DD9C(long h, void* stream, long n, long z);                // read bytes from stream
extern "C" void fn_80025044(void* arr, long a);
extern "C" void fn_800403C4(void* heap, void* p);                                 // engine free
extern "C" void fn_802AB9F8(char* d, const char* s, unsigned long n);             // memmove
extern "C" void fn_8002C0E4(TOOvec_ul* v, unsigned long n);                       // TOOvector set count
extern "C" float fn_80032FAC(float x);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* d, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* s);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// min / max written as the engine does them: fsel on the difference
#define MTH_MinF(a, b) ((float)__fsel((b) - (a), (a), (b)))
#define MTH_MaxF(a, b) ((float)__fsel((a) - (b), (a), (b)))

// 8003249C TOOsarray deleting destructor (free only when del > 0, via the K3D heap)
class TOOsarray {
public:
    ~TOOsarray();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void* data;
    unsigned long stride;
    char pad08[4];
    unsigned long count;
    char pad10[4];
    unsigned long fastMode;
    long isFloat;
};
TOOsarray::~TOOsarray() { fn_80025044(this, 0); }

// 800324F8: box = { center 0, lo (-1,-1,-1), hi (1,1,1) }
void MTH_SetDefaultBox(MTH_tt_Box* b) {
    fn_80017540(&b->lo, -1.0f, -1.0f, -1.0f);
    fn_80017540(&b->hi, 1.0f, 1.0f, 1.0f);
    b->center.z = 0.0f;
    b->center.y = 0.0f;
    b->center.x = 0.0f;
}

// 80032558: read center / lo / hi (kind 2) from the stream, then skip one byte (fn_8002DD9C)
unsigned char* MTH_pu8_LoadBoxFromBuffer(MTH_tt_Box* b, unsigned char* buf) {
    unsigned char* cur = buf;
    fn_8002CE84(&b->lo, &cur, 2, 0);
    fn_8002CE84(&b->hi, &cur, 2, 0);
    fn_8002CE84(&b->center, &cur, 2, 0);
    fn_8002DD9C(0, &cur, 1, 0);
    return cur;
}

// 800325D8: AABB of the 8 corners of 'in' transformed by m (m+0x40 when flags == 0), bounds into out
void MTH_ComputeAABoxBox(const MTH_tt_Box* in, MTH_tt_Box* out, const MTH_tt_TrMatrix* m, unsigned long flags) {
    fn_80017540(&out->lo, 3.402822e+38f, 3.402822e+38f, 3.402822e+38f);
    fn_80017540(&out->hi, -3.402822e+38f, -3.402822e+38f, -3.402822e+38f);
    for (unsigned long i = 0; i < 8; i++) {
        MTH_tt_Vector3 c;
        c.x = (i & 1) ? in->lo.x : in->hi.x;
        c.y = (i & 2) ? in->lo.y : in->hi.y;
        c.z = (i & 4) ? in->lo.z : in->hi.z;
        if (flags != 0) MTH_Matrix44Vec3Transform(&c, (const MTH_tt_Matrix44*)m, &c);
        else MTH_Matrix44Vec3Transform(&c, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &c);
        out->lo.x = MTH_MinF(out->lo.x, c.x);
        out->lo.y = MTH_MinF(out->lo.y, c.y);
        out->lo.z = MTH_MinF(out->lo.z, c.z);
        out->hi.x = MTH_MaxF(out->hi.x, c.x);
        out->hi.y = MTH_MaxF(out->hi.y, c.y);
        out->hi.z = MTH_MaxF(out->hi.z, c.z);
    }
    MTH_tt_Vector3 t;
    if (flags != 0) MTH_Matrix44Vec3Transform(&t, (const MTH_tt_Matrix44*)m, &in->center);
    else MTH_Matrix44Vec3Transform(&t, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &in->center);
    {
        register MTH_tt_Vector3* rd = &out->center;
        register const MTH_tt_Vector3* rs = &in->center;
        register float z;
        register float xy;
        asm {
            psq_l xy, 0(rs), 0, 0
            psq_l z, 8(rs), 1, 0
            psq_st xy, 0(rd), 0, 0
            psq_st z, 8(rd), 1, 0
        }
    }
    MTH_Vec3AddEqual(&out->lo, &t);
    MTH_Vec3AddEqual(&out->hi, &t);
}

// 800327B0: box-capsule bound: axis end t = M * (0, 0, h/2), box = [min(t,-t) - r, max(t,-t) + r] per axis, centre = M * c
void MTH_ComputeAABoxCapsule(MTH_tt_Box* out, float r, float h, const MTH_tt_Vector3* c, const MTH_tt_TrMatrix* m, unsigned long flags) {
    MTH_tt_Vector3 t;
    MTH_tt_Vector3 n;
    fn_80017540(&t, 0.0f, 0.0f, h / 2.0f);
    if (flags != 0) MTH_Matrix44Vec3Transform(&t, (const MTH_tt_Matrix44*)m, &t);
    else MTH_Matrix44Vec3Transform(&t, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &t);
    {
        register const MTH_tt_Vector3* rs = &t;
        register MTH_tt_Vector3* rd = &n;
        register float xy;
        asm {
            psq_l xy, 0(rs), 0, 0
            ps_neg xy, xy
            psq_st xy, 0(rd), 0, 0
        }
        n.z = -t.z;
    }
    if (t.x > n.x) { out->lo.x = n.x - r; out->hi.x = t.x + r; }
    else { out->lo.x = t.x - r; out->hi.x = n.x + r; }
    if (t.y > n.y) { out->lo.y = n.y - r; out->hi.y = t.y + r; }
    else { out->lo.y = t.y - r; out->hi.y = n.y + r; }
    if (t.z > n.z) { out->lo.z = n.z - r; out->hi.z = t.z + r; }
    else { out->lo.z = t.z - r; out->hi.z = n.z + r; }
    if (flags != 0) MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)out, (const MTH_tt_Matrix44*)m, c);
    else MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)out, (const MTH_tt_Matrix44*)((const char*)m + 0x40), c);
    MTH_Vec3AddEqual(&out->lo, (const MTH_tt_Vector3*)out);
    MTH_Vec3AddEqual(&out->hi, (const MTH_tt_Vector3*)out);
}

// 80032958: transform a box by a Matrix44 (corner AABB, then + translation at +0x30)
void MTH_TransformBox(const MTH_tt_Box* in, MTH_tt_Box* out, const MTH_tt_Matrix44* m) {
    fn_80017540(&out->lo, 3.402822e+38f, 3.402822e+38f, 3.402822e+38f);
    fn_80017540(&out->hi, -3.402822e+38f, -3.402822e+38f, -3.402822e+38f);
    for (unsigned long i = 0; i < 8; i++) {
        MTH_tt_Vector3 c;
        c.x = (i & 1) ? in->lo.x : in->hi.x;
        c.y = (i & 2) ? in->lo.y : in->hi.y;
        c.z = (i & 4) ? in->lo.z : in->hi.z;
        MTH_Matrix44Vec3Transform(&c, m, &c);
        if (c.x < out->lo.x) out->lo.x = c.x;
        if (c.y < out->lo.y) out->lo.y = c.y;
        if (c.z < out->lo.z) out->lo.z = c.z;
        if (c.x > out->hi.x) out->hi.x = c.x;
        if (c.y > out->hi.y) out->hi.y = c.y;
        if (c.z > out->hi.z) out->hi.z = c.z;
    }
    MTH_Vec3AddEqual(&out->lo, (const MTH_tt_Vector3*)m->m[3]);
    MTH_Vec3AddEqual(&out->hi, (const MTH_tt_Vector3*)m->m[3]);
}

// 80032ABC: transform a box by a TrMatrix (matrix at +0, translation at +0x80)
void MTH_TransformBox(const MTH_tt_Box* in, MTH_tt_Box* out, const MTH_tt_TrMatrix* m) {
    fn_80017540(&out->lo, 3.402822e+38f, 3.402822e+38f, 3.402822e+38f);
    fn_80017540(&out->hi, -3.402822e+38f, -3.402822e+38f, -3.402822e+38f);
    for (unsigned long i = 0; i < 8; i++) {
        MTH_tt_Vector3 c;
        c.x = (i & 1) ? in->lo.x : in->hi.x;
        c.y = (i & 2) ? in->lo.y : in->hi.y;
        c.z = (i & 4) ? in->lo.z : in->hi.z;
        MTH_Matrix44Vec3Transform(&c, (const MTH_tt_Matrix44*)m, &c);
        if (c.x < out->lo.x) out->lo.x = c.x;
        if (c.y < out->lo.y) out->lo.y = c.y;
        if (c.z < out->lo.z) out->lo.z = c.z;
        if (c.x > out->hi.x) out->hi.x = c.x;
        if (c.y > out->hi.y) out->hi.y = c.y;
        if (c.z > out->hi.z) out->hi.z = c.z;
    }
    MTH_Vec3AddEqual(&out->lo, &m->trans);
    MTH_Vec3AddEqual(&out->hi, &m->trans);
}

// 80032C20: out = union of a and b, centre cleared
void MTH_MergeBox(MTH_tt_Box* out, const MTH_tt_Box* a, const MTH_tt_Box* b) {
    out->lo.x = MTH_MinF(a->lo.x, b->lo.x);
    out->lo.y = MTH_MinF(a->lo.y, b->lo.y);
    out->lo.z = MTH_MinF(a->lo.z, b->lo.z);
    out->hi.x = MTH_MaxF(a->hi.x, b->hi.x);
    out->hi.y = MTH_MaxF(a->hi.y, b->hi.y);
    out->hi.z = MTH_MaxF(a->hi.z, b->hi.z);
    fn_80017540(&out->center, 0.0f, 0.0f, 0.0f);
}

// 80032CC0: point inside box (inclusive); NaN on the hi.z test still counts as inside, as in the asm
bool MTH_b_PointInBox(const MTH_tt_Box* b, const MTH_tt_Vector3* p) {
    return !(b->lo.x > p->x || b->hi.x < p->x || b->lo.y > p->y || b->hi.y < p->y || b->lo.z > p->z || b->hi.z < p->z);
}

// 80032D24: boxes overlap (inclusive)
bool MTH_b_BoxInBox(const MTH_tt_Box* a, const MTH_tt_Box* b) {
    return !(a->lo.x > b->hi.x || a->hi.x < b->lo.x || a->lo.y > b->hi.y || a->hi.y < b->lo.y || a->lo.z > b->hi.z ||
             a->hi.z < b->lo.z);
}

// 80032D94: squared distance from an outside point to the box (sum of the per-axis excess)
float MTH_f32_BoxSqDistToOutPoint(const MTH_tt_Box* b, const MTH_tt_Vector3* p) {
    float s = 0.0f;
    if (p->x < b->lo.x) { float d = p->x - b->lo.x; s += d * d; }
    else if (p->x > b->hi.x) { float d = p->x - b->hi.x; s += d * d; }
    if (p->y < b->lo.y) { float d = p->y - b->lo.y; s += d * d; }
    else if (p->y > b->hi.y) { float d = p->y - b->hi.y; s += d * d; }
    if (p->z < b->lo.z) { float d = p->z - b->lo.z; s += d * d; }
    else if (p->z > b->hi.z) { float d = p->z - b->hi.z; s += d * d; }
    return s;
}

// NONMATCHING: 96.2% FPR allocation of the six squares (the target keeps x-hi in f8 and z-hi in f3, squares in place);
// logic matches the asm, no float constants. Tried: in-place vs separate difference temps, statement orders, nested
// forced-inline min helpers, random search over order/forms.
// 80032E2C: squared distance from an inside point to the nearest box face (minimum of the six)
float MTH_f32_BoxSqDistToInPoint(const MTH_tt_Box* b, const MTH_tt_Vector3* p) {
    float xl = p->x - b->lo.x;
    xl *= xl;
    float xh = p->x - b->hi.x;
    xh *= xh;
    float m = MTH_MinF(xl, xh);
    float dyl = p->y - b->lo.y;
    float yl = dyl * dyl;
    float dyh = p->y - b->hi.y;
    float yh = dyh * dyh;
    m = MTH_MinF(m, yl);
    m = MTH_MinF(m, yh);
    float dzl = p->z - b->lo.z;
    float zl = dzl * dzl;
    float dzh = p->z - b->hi.z;
    float zh = dzh * dzh;
    m = MTH_MinF(m, zl);
    m = MTH_MinF(m, zh);
    return m;
}

// 80032EC0: a = min/max of a and b (per-axis bounds)
void MTH_ComputeMinMaxBox(MTH_tt_Box* a, MTH_tt_Box* b) {
    a->lo.x = MTH_MinF(a->lo.x, b->lo.x);
    a->lo.y = MTH_MinF(a->lo.y, b->lo.y);
    a->lo.z = MTH_MinF(a->lo.z, b->lo.z);
    a->hi.x = MTH_MaxF(a->hi.x, b->hi.x);
    a->hi.y = MTH_MaxF(a->hi.y, b->hi.y);
    a->hi.z = MTH_MaxF(a->hi.z, b->hi.z);
}

// 80032F54: v = normalize(v), zero vector if |v| == 0
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v) {
    float l2 = fn_8001B77C(v);
    if (0.0f != l2) {
        fn_80015FD4(v, v, fn_80032FAC(l2));
    } else {
        v->x = v->y = v->z = 0.0f;
    }
}

// 80032FAC: 1/sqrt(x) from frsqrte plus one Newton step
extern "C" float fn_80032FAC(float x) {
    register float xr = x;
    register float y;
    register float h;
    register float t;
    register float r;
    register float c05 = 0.5f;
    register float c3 = 3.0f;
    asm {
        frsqrte y, xr
        fmuls t, y, y
        fmuls h, y, c05
        fnmsubs t, t, xr, c3
        fmuls r, t, h
    }
    return r;
}

// 80032FCC: d = a + b * s
void MTH_Vec3AddScale(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s) {
    register float sr = s;
    register const MTH_tt_Vector3* ra = a;
    register const MTH_tt_Vector3* rb = b;
    register MTH_tt_Vector3* rd = d;
    register float axy;
    register float bxy;
    register float az;
    register float bz;
    asm {
        psq_l axy, 0(ra), 0, 0
        psq_l bxy, 0(rb), 0, 0
        lfs az, 8(ra)
        lfs bz, 8(rb)
        ps_madds0 axy, bxy, sr, axy
        fmadds az, bz, sr, az
        psq_st axy, 0(rd), 0, 0
        stfs az, 8(rd)
    }
}

// 80032FF0: sqrt(x) = x * 1/sqrt(x) for x > 0, else 0
float f32_Sqrt(float x) {
    if (x > 0.0f) return x * fn_80032FAC(x);
    return 0.0f;
}

// 8003303C: sort key compare on the float at +0xC (1 when a < b, else -1)
long MTH_PolySort(const void* a, const void* b) {
    if (*(const float*)((const char*)a + 0xc) < *(const float*)((const char*)b + 0xc)) return 1;
    return -1;
}

// 8003305C MTH_ConvertPointListToPolygon: copy the points, drop near-duplicates (|p[i]-p[j]| < eps, memmove), fit the
// normal (Newton-like sum of plane normals, sign kept with the running sum), project onto the plane through the centroid,
// sort the points by a pseudo-angle around the first edge, then drop collinear points.
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };     // 0x10: normal at +0, d at +0xC (as PlaneSetFrom3Points writes it)
void MTH_PlaneSetFrom3Points(MTH_tt_Plane* pl, const MTH_tt_Vector3* c, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
#ifdef RS2_NATIVE
extern "C" float fn_80033584(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
#else
extern "C" void fn_80033584(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
#endif
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_8003DF10(void* base, unsigned long n, unsigned long size, long (*cmp)(const void*, const void*));
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);

// NONMATCHING: 99.8% only the saved-register numbers of the projection loop differ (target: &pl.n in r31, i*12 in r26;
// ours r26 / r25); logic and float constants match the asm. The plane temporaries sp18 / dv are real 16-byte planes (the
// target keeps sp18.d in memory), per-loop counters are separate variables, and the sort loop takes `q` after the
// first `&arg0[i]` use so that the address is recomputed like the target.
void MTH_ConvertPointListToPolygon(MTH_tt_Vector3* arg0, unsigned short* arg1, const MTH_tt_Vector3* arg2, unsigned short arg3, float farg0) {
    unsigned short j;
    unsigned short i;
    unsigned short is;
    char* alloc;
    unsigned short ic;
    unsigned short ia;
    unsigned short ip;
    unsigned short n;
    unsigned short ik;
    MTH_tt_Vector3 cen;
    MTH_tt_Vector3 acc;
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3 u;
    MTH_tt_Vector3 v;
    MTH_tt_Plane pl;
    MTH_tt_Plane sp18;
    MTH_tt_Plane dv;

    memcpy(arg0, arg2, arg3 * 12);
    n = arg3;
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n;) {
            fn_80010CE0(&dv.n, &arg0[i], &arg0[j]);
            if (PSVECMag(&dv.n) < farg0) {
                if ((int)(j + 1) < (int)n) {
                    char* d = (char*)&arg0[j];
                    fn_802AB9F8(d, d + 12, (n - j - 1) * 12);
                }
                n--;
            } else {
                j++;
            }
        }
    }
    if (arg3 < 3) {
        *arg1 = 0;
        return;
    }

    fn_8001594C(&cen);
    for (ic = 0; ic < n; ic++) MTH_Vec3AddEqual(&cen, &arg0[ic]);
    fn_80015FD4(&cen, &cen, 1.0f / (float)n);

    fn_8001594C(&acc);
    for (ia = 0; ia < n; ia++) {
        MTH_PlaneSetFrom3Points(&pl, &cen, &arg0[ia], &arg0[(ia + 1) % n]);
        if (MTH_f32_Vec3DotProduct(&acc, &pl.n) >= 0.0f) MTH_Vec3AddEqual(&acc, &pl.n);
        else fn_80010CE0(&acc, &acc, &pl.n);
    }
    fn_80033584(&acc, &acc);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pl.n, &acc);
    pl.d = -MTH_f32_Vec3DotProduct(&acc, &cen);

    for (ip = 0; ip < n; ip++) {
        float t = -(pl.d + MTH_f32_Vec3DotProduct(&pl.n, &arg0[ip]));
        register float sr = t;
        register MTH_tt_Vector3* ra = &arg0[ip];
        register const MTH_tt_Vector3* rb = &pl.n;
        register float bz;
        register float az;
        register float bxy;
        register float axy;
        asm {
            psq_l axy, 0(ra), 0, 0
            psq_l bxy, 0(rb), 0, 0
            lfs az, 8(ra)
            lfs bz, 8(rb)
            ps_madds0 axy, bxy, sr, axy
            fmadds az, bz, sr, az
            psq_st axy, 0(ra), 0, 0
            stfs az, 8(ra)
        }
    }

    alloc = (char*)fn_8001CBD8(lbl_804A807C, n * 16);
    fn_80010CE0(&u, &arg0[0], &cen);
    fn_80033584(&u, &u);
    MTH_Vec3CrossProduct(&v, &u, &pl.n);
    fn_80033584(&v, &v);
    for (is = 0; is < n; is++) {
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)(alloc + is * 16), &arg0[is]);
        MTH_tt_Vector3* e = (MTH_tt_Vector3*)(alloc + is * 16);
        MTH_tt_Vector3* q = &arg0[is];
        fn_80010CE0(&tmp, q, &cen);
        fn_80033584(&tmp, &tmp);
        if (MTH_f32_Vec3DotProduct(&tmp, &v) >= 0.0f) {
            ((float*)e)[3] = -1.0f - MTH_f32_Vec3DotProduct(&tmp, &u);
        } else {
            ((float*)e)[3] = 1.0f + MTH_f32_Vec3DotProduct(&tmp, &u);
        }
    }
    fn_8003DF10(alloc, n, 0x10, &MTH_PolySort);
    for (is = 0; is < n; is++) __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&arg0[is], (MTH_tt_Vector3*)(alloc + is * 16));
    fn_800403C4(lbl_804A807C, alloc);

    for (ik = 0; n > ik; ik++) {
        unsigned short t = (ik + 1) % n;
        unsigned short t2 = (ik + 2) % n;
        fn_80010CE0(&u, &arg0[t2], &arg0[ik]);
        MTH_Vec3CrossProduct(&v, &u, &pl.n);
        fn_80033584(&v, &v);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&sp18.n, &v);
        sp18.d = -MTH_f32_Vec3DotProduct(&v, &arg0[ik]);
        if (sp18.d + MTH_f32_Vec3DotProduct(&sp18.n, &arg0[t]) <= 0.0f) {
            if ((int)(t + 1) < (int)n) {
                char* d = (char*)&arg0[t];
                fn_802AB9F8(d, d + 12, (n - t - 1) * 12);
            }
            n--;
            ik = 0;
        }
    }
    *arg1 = n;
}

// 80033584: d = normalize(s), zero if |s| == 0
#ifdef RS2_NATIVE
// The original leaves 1/length (0 for a zero vector) in f1, and fn_8019C2F8 (EVE) passes it on to b_RayCast.
extern "C" float fn_80033584(MTH_tt_Vector3* d, const MTH_tt_Vector3* s) {
    float r = fn_8001B77C((MTH_tt_Vector3*)s);
    if (0.0f != r) {
        r = fn_80032FAC(r);
        fn_80015FD4(d, s, r);
    } else {
        fn_8001594C(d);
    }
    return r;
}
#else
extern "C" void fn_80033584(MTH_tt_Vector3* d, const MTH_tt_Vector3* s) {
    float l2 = fn_8001B77C((MTH_tt_Vector3*)s);
    if (0.0f != l2) {
        fn_80015FD4(d, s, fn_80032FAC(l2));
    } else {
        fn_8001594C(d);
    }
}
#endif

// TOOvector<T,U,N> element list (data, count, max) and the 32-byte PolyEdge element (packet D0288)
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U max;
    bool SetMaxSize(U n);
    long x_Add(const T& v);
    ~TOOvector();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};
template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}
struct MTH_PolyEdge {
    void Construct(TOOvector<MTH_tt_Vector3, unsigned long, 0>& pts, unsigned long a, unsigned long b, const MTH_tt_Vector3& v);
    unsigned long a;
    unsigned long b;
    MTH_tt_Vector3 n1;
    MTH_tt_Vector3 n2;
};
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b

// A face under construction: its vertex ids and, per id, the wrap angle that selected it (0x18 bytes)
struct MTH_PolyFace {
    TOOvector<unsigned long, unsigned long, 0> ids;     // +0x00
    TOOvector<float, unsigned long, 0> vals;            // +0x0C
    ~MTH_PolyFace();
    static void* operator new(unsigned long sz) { return fn_8001CBD8(lbl_804A807C, sz); }
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};
extern "C" float fn_80016250(float x);                                                          // fabsf
extern "C" void fn_80034AB8(TOOvector<MTH_PolyEdge, unsigned long, 0>* v, unsigned long i);    // RemoveAtOrdered
extern "C" long fn_80034CC0(TOOvector<float, unsigned long, 0>* v, const float& f);            // x_Add
extern "C" void fn_80034D88(TOOvector<float, unsigned long, 0>* v, unsigned long n);           // SetCount
extern "C" void fn_80034E34(TOOvector<MTH_PolyFace*, unsigned long, 0>* v, unsigned long n);   // SetCount
extern "C" void fn_8003466C(TOOvec_ul* v, unsigned long i);                                     // RemoveAtOrdered

inline __attribute__((always_inline)) void MTH_PlaneNegEqual(MTH_tt_Plane* p) {
    register MTH_tt_Vector3* np = &p->n;
    register float xy;
    asm {
        psq_l xy, 0(np), 0, 0
        ps_neg xy, xy
        psq_st xy, 0(np), 0, 0
    }
    p->n.z = -p->n.z;
    p->d = -p->d;
}
struct MTH_PolyEdgeRaw { unsigned long w[8]; };      // 32-byte edge copied as words

// 800335E8: convex hull of a point cloud by gift wrapping. Merges near-duplicate input points (< 1e-4), starts with
// an edge from the lexicographic minimum to the point of smallest normalised x-offset, then pops open edges: for each
// edge the next face is the set of points with the smallest wrap angle around it (atan2-like pseudo-angle in
// [-2, 2] in the edge frame n1/n2); faces of more than 3 points are sorted around their centroid and cleaned of
// collinear points; every new face edge closes its reverse edge or opens a new one. Output: unique vertices,
// per-face vertex counts and the flattened index list (counts written to *outNbPts / *outNbIdx / *outNbFaces).
// NONMATCHING: 98.8% saved-register numbering only, plus `bl fn_802A61DC` for the float -> unsigned conversion (the
// target name of __cvt_fp2unsigned, not yet in symbols.txt). The volatile reads of pts.count / faces.count reproduce the
// target's reloads inside the inlined TOOvector add / remove (the compiler would CSE them); float constants verified equal;
// logic verified instruction by instruction.
#pragma push
#pragma always_inline on
void MTH_ConvertPointListToPolyhedron(MTH_tt_Vector3* outPts, unsigned short* outNbPts, unsigned short* outIdx,
                                      unsigned short* outNbIdx, unsigned short* outFaceSize, unsigned short* outNbFaces,
                                      const MTH_tt_Vector3* in, unsigned short nIn, unsigned short maxFaces) {
    MTH_PolyEdge edge;
    MTH_PolyEdge e;
    TOOvector<MTH_PolyEdge, unsigned long, 0> edges;
    TOOvector<MTH_tt_Vector3, unsigned long, 0> pts;
    TOOvector<MTH_PolyFace*, unsigned long, 0> faces;
    MTH_tt_Vector3 cen;
    MTH_tt_Vector3 pmin;
    MTH_tt_Vector3 p2;
    MTH_tt_Vector3 d;
    MTH_tt_Vector3 dn;
    MTH_tt_Vector3 dn2;
    MTH_tt_Vector3 d2;
    MTH_tt_Vector3 dd;
    MTH_tt_Plane p0;
    MTH_tt_Plane p1;
    MTH_tt_Vector3 dv;
    MTH_tt_Plane q;
    MTH_tt_Plane pl;
    MTH_tt_Vector3 v;
    MTH_tt_Vector3 u;
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 t;
    unsigned long i;
    float f;
    unsigned long first = 1;
    unsigned long i2 = 0;

    edges.data = 0;
    edges.count = 0;
    edges.max = 0;
    pts.data = 0;
    pts.count = 0;
    pts.max = 0;
    faces.data = 0;
    faces.count = 0;
    faces.max = 0;
    // 1. unique input points
    for (i = 0; i < nIn; i++) {
        unsigned long j;
        for (j = 0; j < pts.count; j++) {
            fn_80010CE0(&dv, &pts.data[j], &in[i]);
            if (PSVECMag(&dv) < 0.0001f) break;
        }
        if (j >= pts.count) {
            const MTH_tt_Vector3* src = &in[i];
            bool ok;
            if (pts.data == 0 || *(volatile unsigned long*)&pts.count == pts.max) {
                unsigned long n = (pts.max * 3) / 2 + 4;
                if (n > pts.max * 2) n = pts.max * 2;
                if (n < 4) n = 4;
                ok = pts.SetMaxSize(n);
            } else {
                ok = true;
            }
            if (ok) {
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pts.data[pts.count], src);
                unsigned long n = pts.count + 1;
                if (n > pts.max) pts.SetMaxSize(n);
                pts.count = n;
            }
        }
    }
    if (pts.count < 4) {
        *outNbFaces = 0;
        *outNbPts = 0;
        *outNbIdx = 0;
        return;
    }

    // 2. centroid
    fn_8001594C(&cen);
    for (i = 0; i < pts.count; i++) MTH_Vec3AddEqual(&cen, &pts.data[i]);
    fn_80015FD4(&cen, &cen, 1.0f / (float)pts.count);

    // 3. lexicographic minimum point
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pmin, pts.data);
    unsigned long imin = 0;
    for (i = 1; i < pts.count; i++) {
        const MTH_tt_Vector3* p = &pts.data[i];
        if (p->x < pmin.x) {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pmin, p);
            imin = i;
        } else if (p->x == pmin.x) {
            if (p->y < pmin.y) {
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pmin, p);
                imin = i;
            } else if (p->y == pmin.y) {
                if (p->z < pmin.z) {
                    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&pmin, p);
                    imin = i;
                }
            }
        }
    }

    // 4. second hull point: smallest normalised x-offset from the minimum (farthest one among collinear ties)
    f = 2.0f;
    for (i = 0; i < pts.count; i++) {
        if (i != imin) {
            const MTH_tt_Vector3* p = &pts.data[i];
            fn_80010CE0(&d, p, &pmin);
            fn_80033584(&dn, &d);
            if (fn_80016250(dn.x - f) < 0.0001f) {
                fn_80010CE0(&d2, &p2, &pmin);
                fn_80033584(&dn2, &d2);
                if (MTH_f32_Vec3DotProduct(&dn2, &dn) > 0.9999f) {
                    float l2 = fn_8001B77C(&d2);
                    if (fn_8001B77C(&d) > l2) {
                        f = dn.x;
                        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&p2, p);
                        i2 = i;
                    }
                }
            } else if (dn.x < f) {
                f = dn.x;
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&p2, p);
                i2 = i;
            }
        }
    }
    edge.Construct(pts, imin, i2, cen);
    edges.x_Add(edge);

    // 5. gift wrapping: one face per open edge
    while (edges.count != 0 && faces.count < maxFaces) {
        *(MTH_PolyEdgeRaw*)&e = *(MTH_PolyEdgeRaw*)edges.data;
        fn_80034AB8(&edges, 0);
        MTH_PolyFace* face = (MTH_PolyFace*)fn_8001CBD8(lbl_804A807C, sizeof(MTH_PolyFace));
        if (face != 0) {
            face->ids.data = 0;
            face->ids.count = 0;
            face->ids.max = 0;
            face->vals.data = 0;
            face->vals.count = 0;
            face->vals.max = 0;
        }
        float best = 2.0f;
        unsigned long bestIdx = 0xFFFFFFFF;
        for (i = 0; i < pts.count; i++) {
            if (i != e.a && i != e.b) {
                fn_80010CE0(&dd, &pts.data[i], &pts.data[e.a]);
                fn_80033584(&dd, &dd);
                float x = MTH_f32_Vec3DotProduct(&dd, &e.n1);
                float y = MTH_f32_Vec3DotProduct(&dd, &e.n2);
                float s;
                if (x * x + y * y > 0.0f) s = (x * x + y * y) * fn_80032FAC(x * x + y * y);
                else s = 0.0f;
                f = y / s;
                if (x < 0.0f) {
                    if (y >= 0.0f) f = 2.0f - f;
                    else f = -2.0f - f;
                }
                if (fn_80016250(best - f) < 0.0001f) {
                    face->ids.x_Add(i);
                    fn_80034CC0(&face->vals, f);
                    if (f < best) {
                        best = f;
                        bestIdx = i;
                    }
                } else if (f < best) {
                    fn_8002C0E4((TOOvec_ul*)&face->ids, 0);
                    fn_80034D88(&face->vals, 0);
                    face->ids.x_Add(i);
                    fn_80034CC0(&face->vals, f);
                    best = f;
                    bestIdx = i;
                }
            }
        }
        if (bestIdx == 0xFFFFFFFF) {
            delete face;
            continue;
        }
        if (face->ids.count > 2) {
            for (i = 0; i < face->ids.count;) {
                if (fn_80016250(best - face->vals.data[i]) < 0.0001f) {
                    i++;
                } else {
                    fn_8003466C((TOOvec_ul*)&face->ids, i);
                    TOOvector<float, unsigned long, 0>* vals = &face->vals;
                    unsigned long cnt = vals->count;
                    if (i < cnt) {
                        char* dst = (char*)(vals->data + i);
                        fn_802AB9F8(dst, dst + 4, (cnt - (i + 1)) * 4);
                        fn_80034D88(vals, vals->count - 1);
                    }
                }
            }
        }
        face->ids.x_Add(e.a);
        face->ids.x_Add(e.b);
        if (first) {
            // first face: also take every point coplanar with it
            MTH_PlaneSetFrom3Points(&p0, &pts.data[face->ids.data[0]], &pts.data[face->ids.data[1]], &pts.data[face->ids.data[2]]);
            for (i = 0; i < pts.count; i++) {
                unsigned long cnt = face->ids.count;
                unsigned long k;
                for (k = 0; k < cnt; k++) {
                    if (i == face->ids.data[k]) break;
                }
                if (k >= cnt) {
                    MTH_PlaneSetFrom3Points(&p1, &pts.data[i], &pts.data[e.a], &pts.data[e.b]);
                    if (fn_80016250(MTH_f32_Vec3DotProduct(&p0.n, &p1.n)) > 0.9999f) face->ids.x_Add(i);
                }
            }
        }
        unsigned long n = face->ids.count;
        MTH_PlaneSetFrom3Points(&pl, &pts.data[face->ids.data[0]], &pts.data[face->ids.data[1]], &pts.data[face->ids.data[2]]);
        if (n == 3) {
            // triangle: orient it away from the centroid
            fn_80010CE0(&t, &cen, &pts.data[face->ids.data[0]]);
            if (MTH_f32_Vec3DotProduct(&t, &pl.n) < 0.0f) {
                unsigned long* ids = face->ids.data;
                unsigned long s = ids[1];
                ids[1] = ids[2];
                ids[2] = s;
            }
        } else {
            fn_80010CE0(&t, &cen, &pts.data[face->ids.data[0]]);
            if (MTH_f32_Vec3DotProduct(&t, &pl.n) < 0.0f) {
                MTH_PlaneNegEqual(&pl);
            }
            // sort the face points by pseudo-angle around the face centroid
            unsigned long k;
            fn_8001594C(&c);
            for (k = 0; k < n; k++) MTH_Vec3AddEqual(&c, &pts.data[face->ids.data[k]]);
            fn_80015FD4(&c, &c, 1.0f / (float)n);
            char* tmp = (char*)fn_8001CBD8(lbl_804A807C, n * 16);
            fn_80010CE0(&u, &pts.data[face->ids.data[0]], &c);
            fn_80033584(&u, &u);
            MTH_Vec3CrossProduct(&v, &u, &pl.n);
            fn_80033584(&v, &v);
            for (k = 0; k < n; k++) {
                float* r = (float*)(tmp + k * 16);
                unsigned long id = face->ids.data[k];
                r[0] = (float)id;
                fn_80010CE0(&t, &pts.data[id], &c);
                fn_80033584(&t, &t);
                if (MTH_f32_Vec3DotProduct(&t, &v) >= 0.0f) r[3] = -1.0f - MTH_f32_Vec3DotProduct(&t, &u);
                else r[3] = 1.0f + MTH_f32_Vec3DotProduct(&t, &u);
            }
            fn_8003DF10(tmp, n, 0x10, &MTH_PolySort);
            for (k = 0; k < n; k++) face->ids.data[k] = (unsigned long)*(float*)(tmp + k * 16);
            fn_800403C4(lbl_804A807C, tmp);
            // drop points that do not turn (on or inside the edge line of their neighbours)
            for (k = 0; n > k; k++) {
                unsigned long* ids = face->ids.data;
                unsigned long k1 = (k + 1) % n;
                fn_80010CE0(&u, &pts.data[ids[(k + 2) % n]], &pts.data[ids[k]]);
                MTH_Vec3CrossProduct(&v, &u, &pl.n);
                fn_80033584(&v, &v);
                const MTH_tt_Vector3* pk = &pts.data[face->ids.data[k]];
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&q.n, &v);
                q.d = -MTH_f32_Vec3DotProduct(&v, pk);
                if (q.d + MTH_f32_Vec3DotProduct(&q.n, &pts.data[face->ids.data[k1]]) <= 0.0f) {
                    fn_8003466C((TOOvec_ul*)&face->ids, k1);
                    n--;
                    k = 0;
                }
            }
        }
        {
            bool ok;
            if (faces.data == 0 || faces.count == faces.max) {
                unsigned long m = (faces.max * 3) / 2 + 4;
                if (m > faces.max * 2) m = faces.max * 2;
                if (m < 4) m = 4;
                ok = faces.SetMaxSize(m);
            } else {
                ok = true;
            }
            if (ok) {
                faces.data[faces.count] = face;
                fn_80034E34(&faces, faces.count + 1);
            }
        }
        // open the face edges; an edge whose reverse is open closes it
        for (i = 0; i < face->ids.count; i++) {
            unsigned long* ids = face->ids.data;
            unsigned long a = ids[i];
            unsigned long b = ids[(i + 1) % face->ids.count];
            if (first || b != e.a || a != e.b) {
                edge.Construct(pts, a, b, cen);
                unsigned long cnt = edges.count;
                unsigned long k;
                for (k = 0; k < cnt; k++) {
                    if (edges.data[k].a == edge.b && edges.data[k].b == edge.a) break;
                }
                if (k < cnt) fn_80034AB8(&edges, k);
                else edges.x_Add(edge);
            }
        }
        first = 0;
    }

    // 6. flatten the faces into the index list
    unsigned short* idx = outIdx;
    unsigned long nf = 0;
    unsigned long total = 0;
    while (faces.count != 0) {
        MTH_PolyFace* fc = faces.data[0];
        if (0 < *(volatile unsigned long*)&faces.count) {
            fn_802AB9F8((char*)faces.data, (char*)(faces.data + 1), (faces.count - 1) * 4);
            fn_80034E34(&faces, faces.count - 1);
        }
        unsigned long m = 0;
        for (i = 0; i < fc->ids.count; i++) idx[m++] = (unsigned short)fc->ids.data[i];
        delete fc;
        idx += m;
        total += m;
        outFaceSize[nf++] = (unsigned short)m;
    }

    // 7. unique output vertices, indices remapped to them
    unsigned long nv = 0;
    for (i = 0; i < total; i++) {
        const MTH_tt_Vector3* p = &pts.data[outIdx[i]];
        unsigned long k;
        for (k = 0; k < nv; k++) {
            bool eq = false;
            bool xy = false;
            if (outPts[k].x == p->x && outPts[k].y == p->y) xy = true;
            if (xy && outPts[k].z == p->z) eq = true;
            if (eq) break;
        }
        if (k == nv) __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&outPts[nv++], p);
        outIdx[i] = (unsigned short)k;
    }
    *outNbFaces = (unsigned short)nf;
    *outNbPts = (unsigned short)nv;
    *outNbIdx = (unsigned short)total;
}
#pragma pop

// 800345A0: PolyEdge::Construct: a = pts[b]-pts[a] normalised, n1 = normalise(v - pts[a] - dot * t), n2 = n1 x t
void MTH_PolyEdge::Construct(TOOvector<MTH_tt_Vector3, unsigned long, 0>& pts, unsigned long a, unsigned long b, const MTH_tt_Vector3& v) {
    MTH_tt_Vector3 t2;
    MTH_tt_Vector3 t3;
    MTH_tt_Vector3 t1;
    this->a = a;
    this->b = b;
    fn_80010CE0(&t1, &pts.data[b], &pts.data[a]);
    fn_80010CE0(&t2, &v, &pts.data[this->a]);
    fn_80033584(&t1, &t1);
    float d = MTH_f32_Vec3DotProduct(&t1, &t2);
    fn_80015FD4(&t3, &t1, d);
    fn_80010CE0(&n1, &t2, &t3);
    fn_80033584(&n1, &n1);
    MTH_Vec3CrossProduct(&n2, &n1, &t1);
    fn_80033584(&n2, &n2);
}

// 8003466C: TOOvector<unsigned long>::RemoveAtOrdered(i): shift the tail down, shrink by one
extern "C" void fn_8003466C(TOOvec_ul* v, unsigned long i) {
    unsigned long* data;
    unsigned long count = v->count;
    if (i < count) {
        data = v->data;
        char* dst = (char*)(data + i);
        fn_802AB9F8(dst, dst + 4, (count - (i + 1)) * 4);
        fn_8002C0E4(v, v->count - 1);
    }
}

// 800346D0: TOOvector<MTH_PolyEdge,Ul,0> dtor (SetMaxSize(0), data = 0, deleting variant)
template TOOvector<MTH_PolyEdge, unsigned long, 0>::~TOOvector();
