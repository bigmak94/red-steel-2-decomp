// TOO (tools) bounding-volume code at 0x80016628-0x80016E30: BV_AABox plane/box/convex distance queries,
// the BV_AABox conversions, BV_BoundingVolume refcount/flags/load and the BV_Infinite ctor/dtor.
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;
struct MTH_tt_Plane { MTH_tt_Vector3 normal; float d; };         // normal 0x00, d 0x0C
struct MTH_tt_Sphere { MTH_tt_Vector3 center; float radius; };   // center 0x00, radius 0x0C
struct MTH_tt_Box { void Build(const MTH_tt_Vector3* c, const MTH_tt_Vector3* s); };
struct MTH_tt_HVecBox { MTH_tt_Vector3 a; MTH_tt_Vector3 b; };  // a 0x00, b 0x0C
struct BV_Sphere { char pad[0x10]; MTH_tt_Vector3 center; float radius; };
struct BV_OOBox { char pad[0x10]; MTH_tt_Vector3 center; MTH_tt_Vector3 size; };

// Virtual calls go through the vtable pointer at +0x04 (vtable slots at vptr + 8 + 4*index).
extern "C" void fn_802A5A10(void* p);                        // free (operator delete)
extern char __vt__17BV_BoundingVolume[];
extern char __vt__11BV_Infinite[];

// 0x00 kind, 0x04 vptr, 0x08 flags (bit 0 = after-build), 0x0C reference count, 0x10 center, 0x1C half size.
struct BV_BoundingVolume {
    unsigned long kind;
    void* vptr;
    unsigned long flags;
    unsigned long refs;
    BV_BoundingVolume(unsigned long k);
    ~BV_BoundingVolume();
    void operator delete(void* p) { fn_802A5A10(p); }
    void Release();
    void AfterBuild();
    unsigned long u32_Load(char* p);
};

struct BV_AABox : BV_BoundingVolume {
    MTH_tt_Vector3 center;   // 0x10
    MTH_tt_Vector3 size;     // 0x1C
    void GetDistFromPlane(const MTH_tt_TrMatrix&, const MTH_tt_Plane&, float&, float&) const;
    void GetDistFromAABox(const MTH_tt_TrMatrix&, const MTH_tt_Vector3&, const MTH_tt_Vector3&, float&, float&) const;
    void GetDistFromOOBox(const MTH_tt_TrMatrix&, const MTH_tt_Matrix44&, const MTH_tt_Vector3&, float&, float&) const;
    void GetDistFromConvex(const MTH_tt_TrMatrix&, unsigned long, const MTH_tt_Plane*, unsigned long,
                           const MTH_tt_Vector3*, float&, float&) const;
    void ToAASphere(const MTH_tt_TrMatrix&, BV_Sphere&) const;
    void ToAASphere(const MTH_tt_TrMatrix&, MTH_tt_Sphere&) const;
    void ToAABox(const MTH_tt_TrMatrix&, BV_AABox&) const;
    void ToAABox(const MTH_tt_TrMatrix&, MTH_tt_Box&) const;
    void ToAABox(const MTH_tt_TrMatrix&, MTH_tt_HVecBox&) const;
    void ToOOBox(BV_OOBox&) const;
    void ToOOBox(MTH_tt_HVecBox&) const;
};

#pragma always_inline on
// BV_Infinite pool: root lbl_8054DB40 (page pointer array + count), page header + 16-byte items.
struct BVI_Page {
    unsigned long freeHead;   // 0x00 index of the first free item (-1 = none)
    unsigned long capacity;   // 0x04
    unsigned long used;       // 0x08
    char* items;              // 0x0C
};
struct BVI_Root {
    BVI_Page** pages;         // 0x00
    unsigned long count;      // 0x04
};
extern void* lbl_8054DB40;
extern char lbl_804A807C[0x480];
extern char lbl_804493E0[0x2C];                 // "[TOOdynpool]ERR1002: Pointer not in pools." (string data)
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8001703C(BVI_Root* root, unsigned long n);
extern "C" void fn_800068C0(const char* msg, ...);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

struct BV_Infinite : BV_BoundingVolume {
    BV_Infinite();
    ~BV_Infinite();
    // Pool free: the deleting destructor calls this when its flag is > 0.
    void operator delete(void* pv) {
        BVI_Root* root = (BVI_Root*)lbl_8054DB40;
        unsigned long i = 0;
        while (i < root->count) {
            BVI_Page* page = root->pages[i];
            unsigned long off = (unsigned long)((char*)pv - page->items) >> 4;
            int ok;
            if (off < page->capacity) {
                ok = 1;
                if (page->freeHead == 0xFFFFFFFF || off < page->freeHead) {
                    *(unsigned long*)(page->items + off * 16) = page->freeHead;
                    page->freeHead = off;
                } else {
                    unsigned long prev = page->freeHead;
                    unsigned long cur = *(unsigned long*)(page->items + prev * 16);
                    while (cur != 0xFFFFFFFF && cur < off) {
                        prev = cur;
                        cur = *(unsigned long*)(page->items + cur * 16);
                    }
                    *(unsigned long*)(page->items + prev * 16) = off;
                    *(unsigned long*)(page->items + off * 16) = cur;
                }
                page->used = page->used - 1;
            } else {
                ok = 0;
            }
            if (ok) {
                if (page->used != 0) return;
                BVI_Page* pg = root->pages[i];
                if (pg != 0 && pg->used != 0) {
                    unsigned long fh = pg->freeHead;
                    unsigned long j = 0;
                    unsigned long bo = 0;
                    while (j < pg->capacity) {
                        if (fh == 0xFFFFFFFF || j < fh) {
                            char* item = pg->items + bo;
                            void* vp = *(void**)(item + 4);
                            ((void (*)(void*, short))((void**)vp)[3])(item, -1);
                        } else {
                            fh = *(unsigned long*)(pg->items + fh * 16);
                        }
                        j++;
                        bo += 16;
                    }
                    pg->freeHead = 0;
                    pg->used = 0;
                }
                fn_800403C4(lbl_804A807C, root->pages[i]);
                unsigned long last = root->count - 1;
                if (i != last) memcpy(&root->pages[i], &root->pages[last], 4);
                fn_8001703C(root, root->count - 1);
                return;
            }
            i++;
        }
        fn_800068C0(lbl_804493E0);
    }
};

// Engine helpers (declared only; their own packets define them).
extern "C" void __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* self, const MTH_tt_Vector3* src);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float fn_80016250(float x);                       // fabs
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" unsigned long fn_8002CCDC(unsigned long* cursor, long kind, long flags, long pad);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_PlaneDistFromBoxSize(const MTH_tt_Plane* p, const MTH_tt_Vector3* size);
void MTH_Vec3AbsEqual(MTH_tt_Vector3* v);

// Unnamed: returns 0 (its arguments are unused).
extern "C" long fn_80016628(void*, const void*, const void*) {
    return 0;
}

void BV_AABox::GetDistFromPlane(const MTH_tt_TrMatrix&, const MTH_tt_Plane& pl, float& a, float& b) const {
    float dot = MTH_f32_Vec3DotProduct((const MTH_tt_Vector3*)&pl, &center);
    float base = pl.d + dot;
    float sz = MTH_f32_PlaneDistFromBoxSize(&pl, &size);
    a = base + sz;
    b = base - sz;
}

void BV_AABox::GetDistFromAABox(const MTH_tt_TrMatrix&, const MTH_tt_Vector3& v1, const MTH_tt_Vector3& v2,
                                float& a, float& b) const {
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3 t14;
    MTH_tt_Vector3 t8;
    fn_80010CE0(&tmp, &center, &v1);
    MTH_Vec3AbsEqual(&tmp);
    fn_80010CE0(&tmp, &tmp, &v2);
    fn_80010CE0(&t14, &tmp, &size);
    MTH_Vec3Add(&t8, &tmp, &size);
    // max(x, y) as fsub + fsel (the engine's max pattern); each step stores through the reference.
    register float dd, x1, x2, x0;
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

void MTH_Vec3AbsEqual(MTH_tt_Vector3* v) {
    v->x = fn_80016250(v->x);
    v->y = fn_80016250(v->y);
    v->z = fn_80016250(v->z);
}

// out = |inverse-orthonormal(m) applied to center| (the paired-single bodies of the inlined ortho inverse and
// vertex transform are in asm; the compiler forwards the stack stores into the later loads).
// dont_inline: the target calls MTH_Vec3AbsEqual (defined just above) out of line.
#pragma push
#pragma dont_inline on
// NONMATCHING: 88% scheduling of the inlined paired-single code (logic verified; register declaration order found by
// search). The target fuses the row-3 translation transform (-t * R^T) and the box-center transform into one scheduled
// block (the center is loaded from this+0x10 in that block); this source keeps them as separate asm blocks.
// T = orthonormal inverse of the OOBox frame m (rows = transposed 3x3, translation row = -t * R^T, column 3 =
// 0,0,0,1), then out = |center * T| (box center in the OOBox frame), minus the OOBox half size v; dots = |R*size|
// (this box's half extents projected on the OOBox axes). b = max(out - dots), a = max(out + dots).
void BV_AABox::GetDistFromOOBox(const MTH_tt_TrMatrix&, const MTH_tt_Matrix44& m, const MTH_tt_Vector3& v,
                                float& a, float& b) const {
    MTH_tt_Matrix44 T;
    MTH_tt_Vector3 out;
    MTH_tt_Vector3 dots;
    MTH_tt_Vector3 t14;
    MTH_tt_Vector3 t8;
    {
        register const float* i = (const float*)&m;
        register float* o = (float*)&T;
        register float* t = (float*)&T + 12;
        register float w0;
        register float z = 0.0f;
        register float x3;
        register float p2;
        register float p4;
        register float vB;
        register float x4;
        register float p5;
        register float p3;
        register float p0;
        register float vC;
        register float x1;
        register float vA;
        register float vK;
        register float vH;
        register float x2;
        register float x7;
        register float x5;
        register float x0;
        register float vD;
        register float vF;
        register float one = 1.0f;
        register float q2;
        register float x6;
        register float vJ;
        register float vE;
        register float p1;
        asm {
            psq_l vA, 0x0(i), 0, 0
            psq_l vB, 0x10(i), 0, 0
            psq_l vC, 0x30(i), 0, 0
            ps_merge00 vD, vA, vB
            lfs vE, 0x38(i)
            ps_merge11 vF, vA, vB
            psq_l vA, 0x20(i), 0, 0
            ps_neg vH, vC
            psq_st vF, 0x10(o), 0, 0
            ps_merge11 vF, vA, vA
            fneg vE, vE
            psq_l vJ, 0x8(i), 0, 0
            psq_l vK, 0x18(i), 0, 0
            psq_st vD, 0x0(o), 0, 0
            ps_merge00 vD, vJ, vK
            psq_l vJ, 0x28(i), 0, 0
            stfs one, 0x3c(o)
            stfs z, 0xc(o)
            stfs z, 0x1c(o)
            stfs z, 0x2c(o)
            psq_st vD, 0x20(o), 0, 0
            stfs vA, 0x8(o)
            stfs vF, 0x18(o)
            stfs vJ, 0x28(o)
            psq_st vH, 0x0(t), 0, 0
            stfs vE, 0x38(o)
            psq_l p0, 0(t), 0, 0
            psq_l p2, 0(o), 0, 0
            psq_l p1, 8(t), 1, 0
            ps_muls0 p3, p2, p0
            psq_l p2, 0x10(o), 0, 0
            psq_l p5, 0x18(o), 1, 0
            ps_madds1 p4, p2, p0, p3
            psq_l p2, 0x20(o), 0, 0
            ps_madds0 p3, p2, p1, p4
            psq_l p4, 0x8(o), 1, 0
            ps_merge00 q2, p4, p5
            psq_l p5, 0x28(o), 1, 0
            psq_st p3, 0(t), 0, 0
            ps_mul p4, p0, q2
            ps_mul q2, p1, p5
            ps_sum0 p4, p4, p5, p4
            ps_add w0, q2, p4
            psq_st w0, 8(t), 1, 0
        }
        {
        register float* oo = (float*)&out;
        register const float* mm = (const float*)&T;
        register const float* vin = (const float*)&center;
        asm {
            psq_l x7, 0x0(vin), 0, 0
            psq_l x2, 0x0(mm), 0, 0
            psq_l x5, 0x20(mm), 0, 0
            ps_muls0 x4, x2, x7
            psq_l x2, 0x10(mm), 0, 0
            psq_l x6, 0x8(vin), 1, 0
            psq_l x1, 0x30(mm), 0, 0
            ps_madds1 x4, x2, x7, x4
            psq_l x3, 0x18(mm), 1, 0
            psq_l x0, 0x38(mm), 1, 0
            ps_madds0 x4, x5, x6, x4
            ps_add x4, x4, x1
            psq_st x4, 0x0(oo), 0, 0
            psq_l x4, 0x8(mm), 1, 0
            ps_merge00 x2, x4, x3
            psq_l x3, 0x28(mm), 1, 0
            ps_mul x4, x7, x2
            ps_mul x2, x6, x3
            ps_sum0 x1, x4, x3, x4
            ps_add x1, x2, x1
            ps_add x0, x1, x0
            psq_st x0, 0x8(oo), 1, 0
        }
    }
    }
    MTH_Vec3AbsEqual(&out);
    dots.x = MTH_f32_Vec3DotProduct(&size, (const MTH_tt_Vector3*)m.m[0]);
    dots.y = MTH_f32_Vec3DotProduct(&size, (const MTH_tt_Vector3*)m.m[1]);
    dots.z = MTH_f32_Vec3DotProduct(&size, (const MTH_tt_Vector3*)m.m[2]);
    MTH_Vec3AbsEqual(&dots);
    fn_80010CE0(&out, &out, &v);
    fn_80010CE0(&t14, &out, &dots);
    MTH_Vec3Add(&t8, &out, &dots);
    // b = max(t14.x, t14.y, t14.z), a = max(t8.x, t8.y, t8.z) as fsub + fsel
    register float dd, x2, x0, x1;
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
#pragma pop


// NONMATCHING: 98.8% register allocation of the plane pointer and the two output references (logic verified)
void BV_AABox::GetDistFromConvex(const MTH_tt_TrMatrix&, unsigned long count, const MTH_tt_Plane* planes,
                                 unsigned long, const MTH_tt_Vector3*, float& a, float& b) const {
    const MTH_tt_Plane* p = planes;
    float dot = MTH_f32_Vec3DotProduct((const MTH_tt_Vector3*)p, &center);
    float base = p->d + dot;
    float sz = MTH_f32_PlaneDistFromBoxSize(p, &size);
    float minD = base - sz;
    p++;
    float maxD = base + sz;
    unsigned long k = count;
    while (--k != 0) {
        dot = MTH_f32_Vec3DotProduct((const MTH_tt_Vector3*)p, &center);
        base = p->d + dot;
        sz = MTH_f32_PlaneDistFromBoxSize(p, &size);
        float lo = base - sz;
        if (lo > minD) minD = lo;
        float hi = base + sz;
        if (hi > maxD) maxD = hi;
        p++;
    }
    a = maxD;
    b = minD;
}

void BV_AABox::ToAASphere(const MTH_tt_TrMatrix&, BV_Sphere& s) const {
    MTH_M_VecCopy(&s.center, &center);
    s.radius = PSVECMag(&size);
}

void BV_AABox::ToAASphere(const MTH_tt_TrMatrix&, MTH_tt_Sphere& s) const {
    MTH_M_VecCopy(&s.center, &center);
    s.radius = PSVECMag(&size);
}

void BV_AABox::ToAABox(const MTH_tt_TrMatrix&, BV_AABox& out) const {
    unsigned long* src = (unsigned long*)this;
    unsigned long* dst = (unsigned long*)&out;
    dst[0] = src[0];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
}

void BV_AABox::ToAABox(const MTH_tt_TrMatrix&, MTH_tt_Box& out) const {
    out.Build(&center, &size);
}

void BV_AABox::ToAABox(const MTH_tt_TrMatrix&, MTH_tt_HVecBox& out) const {
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.a, &center);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.b, &size);
}

void BV_AABox::ToOOBox(BV_OOBox& out) const {
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.center, &center);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.size, &size);
}

void BV_AABox::ToOOBox(MTH_tt_HVecBox& out) const {
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.a, &center);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.b, &size);
}

// BV_Infinite ctor and dtor are defined before the base ctor/dtor (0x80016C90, 0x80016CAC): calls to those
// bases stay out of line (defined later, not inlined). Address order differs from the target for these two.
BV_Infinite::BV_Infinite() : BV_BoundingVolume(4) {
    vptr = __vt__11BV_Infinite;
}

// NONMATCHING: 97.6% register allocation in the pool free (logic verified); the pool free is inlined into
// the deleting destructor by the always_inline pragma.
BV_Infinite::~BV_Infinite() {
}
#pragma always_inline off


BV_BoundingVolume::BV_BoundingVolume(unsigned long k) {
    vptr = __vt__17BV_BoundingVolume;
    kind = k;
    refs = 1;
}

BV_BoundingVolume::~BV_BoundingVolume() {
}

// NONMATCHING: 99.2% vtable pointer loaded into r5 instead of r12 (logic verified)
void BV_BoundingVolume::Release() {
    if (--refs != 0) return;
    if (this == 0) return;
    typedef void (*DelFn)(BV_BoundingVolume*, short);
    ((DelFn)((void**)vptr)[3])(this, 1);
}

unsigned long BV_BoundingVolume::u32_Load(char* p) {
    unsigned long cur = (unsigned long)p;
    fn_8002CCDC(&cur, 2, 0, 0);
    flags = fn_8002CCDC(&cur, 2, 0, 0);
    return cur - (unsigned long)p;
}

// NONMATCHING: 99.6% vtable pointer loaded into r4 instead of r12 (logic verified)
void BV_BoundingVolume::AfterBuild() {
    typedef long (*VFn)(BV_BoundingVolume*);
    if (((VFn)((void**)vptr)[25])(this)) {
        flags = flags | 1;
    } else {
        flags = flags & 0xFFFFFFFE;
    }
}

extern "C" long fn_80016DE4(void*) {
    return 1;
}


