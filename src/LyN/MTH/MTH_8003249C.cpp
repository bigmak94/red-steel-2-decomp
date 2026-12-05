// MTH box / vector helpers (main.dol 0x8003249C-0x80034734, packet D0288): MTH_tt_Box load/set/transform/merge,
// box-point distance tests, vector normalize / add-scale, f32 sqrt helpers, TOOsarray and TOOvector<unsigned long>
// element helpers. MTH_tt_Box = { center, lo, hi } (0x24 bytes), same layout as ACT_801852A0.
#include "LyN/lyn.h"

struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24
struct MTH_tt_TrMatrix;                                                             // opaque: matrices at +0 / +0x40, translation +0x80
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

// NONMATCHING: 93.1% corner temp kept in f1 (target f0); logic matches
// 800325D8: AABB of the 8 corners of 'in' transformed by m (m+0x40 when flags == 0), bounds into out
void MTH_ComputeAABoxBox(const MTH_tt_Box* in, MTH_tt_Box* out, const MTH_tt_TrMatrix* m, unsigned long flags) {
    fn_80017540(&out->lo, 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
    fn_80017540(&out->hi, -3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f);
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
    MTH_M_VecCopy(&out->center, &in->center);
    MTH_Vec3AddEqual(&out->lo, &t);
    MTH_Vec3AddEqual(&out->hi, &t);
}

// NONMATCHING: 90.8% negated axis vector built per component (target uses ps_neg pair), register allocation differs; logic matches
// 800327B0: box-capsule bound: axis end t = M * (0, 0, h/2), box = [min(t,-t) - r, max(t,-t) + r] per axis, centre = M * c
void MTH_ComputeAABoxCapsule(MTH_tt_Box* out, float r, float h, const MTH_tt_Vector3* c, const MTH_tt_TrMatrix* m, unsigned long flags) {
    MTH_tt_Vector3 t;
    MTH_tt_Vector3 n;
    fn_80017540(&t, 0.0f, 0.0f, h * 0.5f);
    if (flags != 0) MTH_Matrix44Vec3Transform(&t, (const MTH_tt_Matrix44*)m, &t);
    else MTH_Matrix44Vec3Transform(&t, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &t);
    n.x = -t.x;
    n.y = -t.y;
    n.z = -t.z;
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

// NONMATCHING: 97.7% corner-register allocation (fcmp branch layout of the min/max updates)
// 80032958: transform a box by a Matrix44 (corner AABB, then + translation at +0x30)
void MTH_TransformBox(const MTH_tt_Box* in, MTH_tt_Box* out, const MTH_tt_Matrix44* m) {
    fn_80017540(&out->lo, 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
    fn_80017540(&out->hi, -3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f);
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
    MTH_Vec3AddEqual(&out->lo, (const MTH_tt_Vector3*)((const char*)m + 0x30));
    MTH_Vec3AddEqual(&out->hi, (const MTH_tt_Vector3*)((const char*)m + 0x30));
}

// NONMATCHING: 97.7% corner-register allocation (fcmp branch layout of the min/max updates)
// 80032ABC: transform a box by a TrMatrix (matrix at +0, translation at +0x80)
void MTH_TransformBox(const MTH_tt_Box* in, MTH_tt_Box* out, const MTH_tt_TrMatrix* m) {
    fn_80017540(&out->lo, 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
    fn_80017540(&out->hi, -3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f);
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
    MTH_Vec3AddEqual(&out->lo, (const MTH_tt_Vector3*)((const char*)m + 0x80));
    MTH_Vec3AddEqual(&out->hi, (const MTH_tt_Vector3*)((const char*)m + 0x80));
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

// NONMATCHING: 87.2% final test materialised via mfcr instead of a shared exit branch
// 80032CC0: point inside box (inclusive)
bool MTH_b_PointInBox(const MTH_tt_Box* b, const MTH_tt_Vector3* p) {
    bool r = false;
    if (b->lo.x > p->x) goto out;
    if (b->hi.x < p->x) goto out;
    if (b->lo.y > p->y) goto out;
    if (b->hi.y < p->y) goto out;
    if (b->lo.z > p->z) goto out;
    if (b->hi.z < p->z) goto out;
    else r = true;
out:
    return r;
}

// NONMATCHING: 88.6% final test materialised via mfcr instead of a shared exit branch
// 80032D24: boxes overlap (inclusive)
bool MTH_b_BoxInBox(const MTH_tt_Box* a, const MTH_tt_Box* b) {
    bool r = false;
    if (!(a->lo.x > b->hi.x)) {
        if (!(a->hi.x < b->lo.x)) {
            if (!(a->lo.y > b->hi.y)) {
                if (!(a->hi.y < b->lo.y)) {
                    if (!(a->lo.z > b->hi.z)) {
                        if (!(a->hi.z < b->lo.z)) r = true;
                    }
                }
            }
        }
    }
    return r;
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

// NONMATCHING: 88.5% register allocation of the six squared terms; logic matches
// 80032E2C: squared distance from an inside point to the nearest box face (minimum of the six)
float MTH_f32_BoxSqDistToInPoint(const MTH_tt_Box* b, const MTH_tt_Vector3* p) {
    float dxl = p->x - b->lo.x, dxh = p->x - b->hi.x;
    float dyl = p->y - b->lo.y, dyh = p->y - b->hi.y;
    float dzl = p->z - b->lo.z, dzh = p->z - b->hi.z;
    float xl = dxl * dxl, xh = dxh * dxh;
    float yl = dyl * dyl, yh = dyh * dyh;
    float zl = dzl * dzl, zh = dzh * dzh;
    float m = MTH_MinF(xl, xh);
    m = MTH_MinF(m, yl);
    m = MTH_MinF(m, yh);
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

// 8003305C MTH_ConvertPointListToPolygon (1320 bytes): NOT WRITTEN (hard: point dedupe, plane fit, projection, sort; needs an Opus pass)
// 8003303C: sort key compare on the float at +0xC (1 when a < b, else -1)
long MTH_PolySort(const void* a, const void* b) {
    if (*(const float*)((const char*)a + 0xc) < *(const float*)((const char*)b + 0xc)) return 1;
    return -1;
}

// 800335E8 MTH_ConvertPointListToPolyhedron (4024 bytes): NOT WRITTEN (hard: polyhedron build with per-face edge lists; needs an Opus pass)
// 80033584: d = normalize(s), zero if |s| == 0
extern "C" void fn_80033584(MTH_tt_Vector3* d, const MTH_tt_Vector3* s) {
    float l2 = fn_8001B77C((MTH_tt_Vector3*)s);
    if (0.0f != l2) {
        fn_80015FD4(d, s, fn_80032FAC(l2));
    } else {
        fn_8001594C(d);
    }
}

// TOOvector<T,U,N> element list (data, count, max) and the 32-byte PolyEdge element (packet D0288)
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U max;
    bool SetMaxSize(U n);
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

// NONMATCHING: 99.8% register allocation of the pts/data loads; logic matches
// 800345A0: PolyEdge::Construct: a = pts[b]-pts[a] normalised, n1 = normalise(v - pts[a] - dot * t), n2 = n1 x t
void MTH_PolyEdge::Construct(TOOvector<MTH_tt_Vector3, unsigned long, 0>& pts, unsigned long a, unsigned long b, const MTH_tt_Vector3& v) {
    MTH_tt_Vector3 t1;
    MTH_tt_Vector3 t2;
    MTH_tt_Vector3 t3;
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
