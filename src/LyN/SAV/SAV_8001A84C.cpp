// Engine: BV_Pyramid::GetDistFromConvex (0x8001A84C), BV_Sphere ctors/dtor and the TOOdynpool<BV_Sphere> pool
// (0x8001AA5C-0x8001ADF4, 0x8001AFEC), BV_Sphere Build/ComputeFromPoints/queries (0x8001B02C-0x8001B800). Packet D0514.
// BV_Sphere: kind word at +0, vptr at +4 (lbl_80449550), center +0x10, radius +0x1C, size 0x20 (also the pool item:
// the free-list link is the first word). BV_Pyramid: three axis scales at +0x10/+0x14/+0x18.
// MTH_tt_TrMatrix (as read here): rows 0x00/0x10/0x20 (x,y,z), second 3x3 at 0x40/0x50/0x60, translation 0x80,
// flags word 0x8C (bit 0: the second matrix scales the radius).
#include "LyN/lyn.h"

// Every function of this file is a real call in the original (no inlining across the helpers below).
#pragma dont_inline on

struct MTH_tt_TrMatrix { char pad[0x90]; };
#define TRM_V(m, off) ((const MTH_tt_Vector3*)((const char*)&(m) + (off)))

struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };          // normal 0x00, d 0x0C
struct MTH_tt_Sphere { MTH_tt_Vector3 c; float r; };          // center 0x00, radius 0x0C
struct MTH_tt_Box { char pad[0xC]; MTH_tt_Vector3 min; MTH_tt_Vector3 max; };   // min 0x0C, max 0x18
struct BV_OOBox { char pad[0x10]; MTH_tt_Vector3 center; MTH_tt_Vector3 size; };   // size at 0x1C
struct BV_VisPlaneSet { unsigned char count; char pad[3]; MTH_tt_Plane* planes; };  // +0 count, +4 planes
struct BV_VisEntry { unsigned char count; char pad[3]; MTH_tt_Plane* planes; char tail[4]; };   // stride 0xC
struct BV_VisibilityRegion { BV_VisPlaneSet* set; BV_VisEntry* entries; unsigned char nEntries; };

class BV_Sphere;

// A pool item seen through its vtable (vptr at +4 after the kind word): slot 1 (+0xC) is the deleting destructor.
struct BV_PoolItemBase { unsigned long kind; };
class BV_PoolItem : public BV_PoolItemBase {
public:
    virtual void f0();
    virtual void Destroy(short flag);
};

template<class T> class TOOdynpool {
public:
    class PoolHeader {
    public:
        unsigned long head;      // +0 first free item index, 0xFFFFFFFF = none
        unsigned long cap;       // +4 items in this block
        unsigned long used;      // +8 live items
        char* items;             // +0xC, stride 0x20
        T* po_AllocItem();
    };
    PoolHeader** headers;        // +0
    unsigned long count;         // +4
    unsigned long capacity;      // +8
    unsigned long itemsPerHeader;// +0xC
    unsigned long align;         // +0x10
};

class BV_Sphere {
public:
    char base[0x10];                 // kind word and vptr (see render_8021267C.cpp BV_BoundingVolume)
    MTH_tt_Vector3 center;           // +0x10
    float radius;                    // +0x1C
    float f32_GetVolume() const;
    void GetWorldCenter(MTH_tt_Vector3& out, const MTH_tt_TrMatrix& m) const;
    bool b_IsPointInside(const MTH_tt_TrMatrix& m, const MTH_tt_Vector3& p) const;
    bool b_Intersect(const MTH_tt_TrMatrix& m, const MTH_tt_Box& b) const;
    bool b_Intersect(const MTH_tt_TrMatrix& m, const MTH_tt_Sphere& s) const;
    bool b_InVisiRegion(const MTH_tt_TrMatrix& m, const BV_VisibilityRegion& vr, float f1,
                        const MTH_tt_Plane& pl, float f2) const;
    void Build(const MTH_tt_Vector3& c, float r);
    void Build(const MTH_tt_Box& b);
    void ComputeFromPoints(const MTH_tt_Vector3* pts, unsigned int n);
    unsigned long u32_Load(char* p);
};

class BV_Pyramid {
public:
    char base[0x10];
    float s10;                       // +0x10
    float s14;                       // +0x14
    float s18;                       // +0x18
    void GetDistFromConvex(const MTH_tt_TrMatrix& m, unsigned long nPlanes, const MTH_tt_Plane* planes,
                           unsigned long nVerts, const MTH_tt_Vector3* verts, float& a, float& b) const;
};

extern TOOdynpool<BV_Sphere>* lbl_8054DB58;          // the BV_Sphere pool
extern unsigned char lbl_804A807C[];                 // engine heap
extern char lbl_80449550[];                          // BV_Sphere vtable
extern char lbl_804495C0[];                          // "[TOOdynpool]ERR1002" (string)
extern char lbl_8054F224;                            // "Sphere" (string)

extern "C" void __ct__17BV_BoundingVolumeFUl(void* self, unsigned long kind);
extern "C" void __dt__17BV_BoundingVolumeFv(void* self, short flag);
extern "C" void AfterBuild__17BV_BoundingVolumeFv(void* self);
extern "C" unsigned long u32_Load__17BV_BoundingVolumeFPc(void* self, char* p);
extern "C" void __ct__8BV_OOBoxFRC10MTH_tt_Box(void* self, const MTH_tt_Box* b);
extern "C" void __dt__8BV_OOBoxFv(void* self, short flag);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" MTH_tt_Vector3* fn_80017540(void* v, float x, float y, float z);                          // v = (x, y, z)
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);  // out = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);                 // out = in * s
extern "C" float fn_80016250(float x);                                                               // fabsf
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_800403C4(void* heap, void* p);                                                    // heap free
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);         // realloc
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* handle);    // alloc
extern "C" unsigned long* fn_802CC540(long slot);                                                    // thread-specific table (slot 0: heap ids)
extern "C" void fn_800068C0(const char* msg, ...);
extern "C" void fn_8002CCDC(unsigned long* p, long a, long b, long c);
extern "C" float fn_8002CE54(unsigned long* p, long a, long b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_8001AD30(TOOdynpool<BV_Sphere>* v, unsigned long n);
extern "C" float fn_8001B77C(const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixVertex3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);

// Max over planes of the box extent along each plane normal. Per plane: dist = d + n.T; the signed axis AY
// shifts hi (s >= 0) or lo (s < 0); AX and AZ add |n.AX| + |n.AZ| to both sides. a = max hi, b = max lo.
void BV_Pyramid::GetDistFromConvex(const MTH_tt_TrMatrix& m, unsigned long nPlanes, const MTH_tt_Plane* planes,
                                   unsigned long nVerts, const MTH_tt_Vector3* verts, float& a, float& b) const {
    MTH_tt_Vector3 t, ay, ax, az;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&t, TRM_V(m, 0x80));
    fn_80015FD4(&ax, TRM_V(m, 0x0), s14);
    fn_80015FD4(&az, TRM_V(m, 0x20), s18);
    fn_80015FD4(&ay, TRM_V(m, 0x10), s10);

    float lo, hi;
    float dist = planes->d + MTH_f32_Vec3DotProduct(&planes->n, &t);
    hi = dist;
    lo = dist;
    float s = MTH_f32_Vec3DotProduct(&ay, &planes->n);
    if (s >= 0.0f) {
        hi = hi + s;
        lo = lo;
    } else {
        lo = hi + s;
    }
    float azn = fn_80016250(MTH_f32_Vec3DotProduct(&az, &planes->n));
    float axn = fn_80016250(MTH_f32_Vec3DotProduct(&ax, &planes->n));
    float ext = axn + azn;
    planes++;
    hi = hi + ext;
    lo = lo - ext;

    while (--nPlanes != 0) {
        float lo2, hi2;
        float d = planes->d + MTH_f32_Vec3DotProduct(&planes->n, &t);
        hi2 = d;
        lo2 = d;
        float s2 = MTH_f32_Vec3DotProduct(&ay, &planes->n);
        if (s2 >= 0.0f) {
            hi2 = hi2 + s2;
            lo2 = lo2;
        } else {
            lo2 = hi2 + s2;
        }
        float azn2 = fn_80016250(MTH_f32_Vec3DotProduct(&az, &planes->n));
        float axn2 = fn_80016250(MTH_f32_Vec3DotProduct(&ax, &planes->n));
        float ext2 = axn2 + azn2;
        float loc = lo2 - ext2;
        float hic = hi2 + ext2;
        if (loc > lo) {
            lo = loc;
        }
        if (hic > hi) {
            hi = hic;
        }
        planes++;
    }
    a = hi;
    b = lo;
}

// Constructor: base, vptr, zero center and radius, kind = 1.
extern "C" BV_Sphere* __ct__9BV_SphereFv(BV_Sphere* self) {
    __ct__17BV_BoundingVolumeFUl(self, 0);
    *(void**)((char*)self + 4) = (void*)lbl_80449550;
    self->center.z = 0.0f;
    self->center.y = 0.0f;
    self->center.x = 0.0f;
    self->radius = 0.0f;
    *(unsigned long*)((char*)self + 8) = 1;
    return self;
}

// Copy constructor.
extern "C" BV_Sphere* __ct__9BV_SphereFRC9BV_Sphere(BV_Sphere* self, const BV_Sphere* o) {
    __ct__17BV_BoundingVolumeFUl(self, 0);
    *(void**)((char*)self + 4) = (void*)lbl_80449550;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&self->center, &o->center);
    self->radius = o->radius;
    *(unsigned long*)((char*)self + 8) = 1;
    return self;
}

// Destructor with the deleting flag: flag > 0 releases the item to its pool (free-list insert, the header is freed
// when its last item goes). The "destroy live items" loop is only reachable through a header whose used count is
// nonzero, which the earlier test already returned on, so it never runs; it is kept as in the original.
extern "C" BV_Sphere* __dt__9BV_SphereFv(BV_Sphere* self, short flag) {
    if (self != 0) {
        __dt__17BV_BoundingVolumeFv(self, 0);
        if (flag > 0) {
            unsigned long i = 0;
            TOOdynpool<BV_Sphere>* P = lbl_8054DB58;
            for (; i < P->count; i++) {
                TOOdynpool<BV_Sphere>::PoolHeader* H;
                unsigned long cur;
                unsigned long prev;
                bool ok;
                unsigned long idx;
                char* items;
                H = P->headers[i];
                items = H->items;
                idx = (unsigned long)((char*)self - items) >> 5;
                if (idx < H->cap) {
                    if (H->head == 0xFFFFFFFFul || idx < H->head) {
                        *(unsigned long*)(items + idx * 0x20) = H->head;
                        H->head = idx;
                    } else {
                        prev = H->head;
                        cur = *(unsigned long*)(items + prev * 0x20);
                        while (cur != 0xFFFFFFFFul && cur < idx) {
                            prev = cur;
                            cur = *(unsigned long*)(items + prev * 0x20);
                        }
                        *(unsigned long*)(items + prev * 0x20) = idx;
                        *(unsigned long*)(H->items + idx * 0x20) = cur;
                    }
                    ok = true;
                    H->used = H->used - 1;
                } else {
                    ok = false;
                }
                if (ok) {
                    if (H->used != 0) {
                        goto done;
                    }
                    unsigned long k;
                    unsigned long head;
                    TOOdynpool<BV_Sphere>::PoolHeader* H2 = P->headers[i];
                    if (H2 != 0 && H2->used != 0) {
                        head = H2->head;
                        for (k = 0; k < H2->cap; k++) {
                            if (head == 0xFFFFFFFFul || k < head) {
                                ((BV_PoolItem*)(H2->items + k * 0x20))->Destroy(-1);
                            } else {
                                head = *(unsigned long*)(H2->items + head * 0x20);
                            }
                        }
                        H2->head = 0;
                        H2->used = 0;
                    }
                    fn_800403C4(lbl_804A807C, P->headers[i]);
                    unsigned long last = P->count - 1;
                    if (i != last) {
                        memcpy(&P->headers[i], &P->headers[last], 4);
                    }
                    fn_8001AD30(P, P->count - 1);
                    goto done;
                }
            }
            fn_800068C0(lbl_804495C0);
        }
    }
done:
    return self;
}

// TOOvector-style size helpers on the pool's header list (data +0, count +4, capacity +8).
// fn_8001AD70: set capacity n (shrinks count to n first); returns 0 when the reallocation fails.
extern "C" long fn_8001AD70(TOOdynpool<BV_Sphere>* v, unsigned long n);

// fn_8001AD30: set count n, growing the capacity first when needed.
extern "C" void fn_8001AD30(TOOdynpool<BV_Sphere>* v, unsigned long n) {
    if (n > v->capacity) {
        fn_8001AD70(v, n);
    }
    v->count = n;
}

extern "C" long fn_8001AD70(TOOdynpool<BV_Sphere>* v, unsigned long n) {
    if (n != v->capacity) {
        if (v->count > n) {
            v->count = n;
        }
        void* p = fn_80040610(lbl_804A807C, v->headers, n * 4, 16);
        if (n != 0 && p == 0) {
            return 0;
        }
        v->headers = (TOOdynpool<BV_Sphere>::PoolHeader**)p;
        v->capacity = n;
    }
    return 1;
}

// BV_Sphere::po_Duplicate: take an item from the first pool block with a free one, else open a new block (its items
// start after a 16-byte header, padded to the pool alignment) and take from it; then copy-construct from self.
// NONMATCHING: 97.9% logic verified (new-block setup, free-list init, grow); self/loop-offset saved registers swapped,
// heap address scheduled one slot earlier
#pragma dont_inline off
#pragma always_inline on
static inline TOOdynpool<BV_Sphere>::PoolHeader* NewHeader(TOOdynpool<BV_Sphere>* P) {
    unsigned long align = P->align;
    unsigned long rem = 16 - (16 / align) * align;
    unsigned long off = (rem != 0 ? align - rem : 0) + 16;
    unsigned long total = off + (P->itemsPerHeader << 5);
    unsigned long* tbl = fn_802CC540(0);
    unsigned char* heap = lbl_804A807C;
    unsigned long h = tbl != 0 ? tbl[*(unsigned long*)(heap + 0x388)] : 0;
    TOOdynpool<BV_Sphere>::PoolHeader* H = (TOOdynpool<BV_Sphere>::PoolHeader*)fn_800401B0(
        heap, total, align, *(void**)(heap + h * 0x2C + 0x3C));
    if (H != 0) {
        unsigned long cap = P->itemsPerHeader;
        char* it = (char*)H + off;
        H->head = 0;
        H->cap = cap;
        H->used = 0;
        if (it != 0) {
            H->items = it;
        } else {
            H->items = (char*)H + 0x10;
        }
        unsigned long k;
        char* q = H->items;
        for (k = 0; k < cap - 1; k++) {
            *(unsigned long*)q = k + 1;
            q += 0x20;
        }
        *(unsigned long*)q = 0xFFFFFFFFul;
    }
    return H;
}

static inline BV_Sphere* PoolAlloc(TOOdynpool<BV_Sphere>* P) {
    for (unsigned long i = 0; i < P->count; i++) {
        BV_Sphere* item = P->headers[i]->po_AllocItem();
        if (item != 0) {
            return item;
        }
    }
    TOOdynpool<BV_Sphere>::PoolHeader* H = NewHeader(P);
    long ok;
    if (P->headers == 0 || P->count == P->capacity) {
        unsigned long c = P->capacity;
        unsigned long nc = ((c * 3) >> 1) + 4;
        if (nc > c * 2) {
            nc = c * 2;
        }
        if (nc < 4) {
            nc = 4;
        }
        ok = fn_8001AD70(P, nc);
    } else {
        ok = 1;
    }
    if (ok) {
        P->headers[P->count] = H;
        fn_8001AD30(P, P->count + 1);
    }
    unsigned long last = P->count - 1;
    return P->headers[last]->po_AllocItem();
}

extern "C" BV_Sphere* fn_8001ADF4(const BV_Sphere* self) {
    BV_Sphere* item = PoolAlloc(lbl_8054DB58);
    if (item != 0) {
        return __ct__9BV_SphereFRC9BV_Sphere(item, self);
    }
    return item;
}
#pragma always_inline off
#pragma dont_inline on

template<class T> T* TOOdynpool<T>::PoolHeader::po_AllocItem() {
    if (head == 0xFFFFFFFFul) {
        return 0;
    }
    T* item = (T*)(items + head * 0x20);
    head = *(unsigned long*)item;
    used = used + 1;
    return item;
}

// Build from a center and radius.
void BV_Sphere::Build(const MTH_tt_Vector3& c, float r) {
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&center, &c);
    radius = r;
    AfterBuild__17BV_BoundingVolumeFv(this);
}

// Bounding sphere of an oriented box: center = box center, radius = |size| / sqrt(3).
void BV_Sphere::Build(const MTH_tt_Box& b) {
    BV_OOBox o;
    __ct__8BV_OOBoxFRC10MTH_tt_Box(&o, &b);
    {   // paired-single copy, C: center = o.center;
        register const MTH_tt_Vector3* s = &o.center;
        register BV_Sphere* d = this;
        register float v;
        asm {
            psq_l v, 0(s), 0, 0
            psq_st v, 0x10(d), 0, 0
            psq_l v, 8(s), 1, 0
            psq_st v, 0x18(d), 1, 0
        }
    }
    radius = 0.57735026f * PSVECMag(&o.size);
    AfterBuild__17BV_BoundingVolumeFv(this);
    __dt__8BV_OOBoxFv(&o, -1);
}

// Sphere against a visibility region: the scaled radius (second matrix diagonal, max) gates the region's
// first plane list and the box plane; each entry of the list needs one plane that keeps the center within radius.
// The max is written as nested selects (the inner one is evaluated twice in the expansion and CSE'd): a named `mx`
// temporary gives other f-registers.
#define TRM_F(off) (*(const float*)((const char*)&m + (off)))
#define FMAX_SEL(a, b) ((float)__fsel((a) - (b), (a), (b)))
bool BV_Sphere::b_InVisiRegion(const MTH_tt_TrMatrix& m, const BV_VisibilityRegion& vr, float f1,
                               const MTH_tt_Plane& pl, float f2) const {
    float rad = radius;
    MTH_tt_Vector3 c;
    MTH_TrMatrixVertex3Transform(&c, &m, &center);
    if ((*(const unsigned long*)((const char*)&m + 0x8C) & 1) != 0) {
        MTH_tt_Vector3 sc;
        sc.x = TRM_F(0x8) * TRM_F(0x48) + (TRM_F(0x0) * TRM_F(0x40) + TRM_F(0x4) * TRM_F(0x44));
        sc.y = TRM_F(0x18) * TRM_F(0x58) + (TRM_F(0x10) * TRM_F(0x50) + TRM_F(0x14) * TRM_F(0x54));
        sc.z = TRM_F(0x28) * TRM_F(0x68) + (TRM_F(0x20) * TRM_F(0x60) + TRM_F(0x24) * TRM_F(0x64));
        rad = rad * FMAX_SEL(FMAX_SEL(sc.x, sc.y), sc.z);
    }
    const BV_VisPlaneSet* set = vr.set;
    const MTH_tt_Plane* pe;
    const MTH_tt_Plane* p;
    const MTH_tt_Plane* qe;
    const MTH_tt_Plane* q;
    bool any;
    const BV_VisEntry* e;
    const BV_VisEntry* ee;
    p = set->planes;
    pe = p + set->count;
    for (; p < pe; p++) {
        if (p->d + MTH_f32_Vec3DotProduct(&p->n, &c) > f2 * radius) {
            return false;
        }
    }
    float pd = pl.d + MTH_f32_Vec3DotProduct(&pl.n, &c);
    pd += f1;
    if (pd < -rad) {
        return false;
    }
    e = vr.entries;
    ee = e + vr.nEntries;
    for (; e < ee; e++) {
        any = false;
        q = e->planes;
        qe = q + e->count;
        for (; q < qe; q++) {
            if (q->d + MTH_f32_Vec3DotProduct(&q->n, &c) > -radius) {
                any = true;
                break;
            }
        }
        if (!any) {
            return false;
        }
    }
    return true;
}

// out = v * M (rotation rows at +0x00/+0x10/+0x20), then out += translation (+0x80). Paired-single asm with no frame;
// the original ends with a tail branch to MTH_Vec3Add(out, out, m + 0x80).
// Convention: row vector on the left; the translation is the separate vector at +0x80, NOT row 3 of the first
// matrix (+0x30 is not read). out may alias v.
#ifndef RS2_NATIVE
asm void MTH_TrMatrixVertex3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v) {
    nofralloc
    psq_l f0, 0x0(r5), 0, 0
    psq_l f2, 0x0(r4), 0, 0
    psq_l f1, 0x8(r5), 1, 0
    addi r5, r4, 0x80
    ps_muls0 f3, f2, f0
    psq_l f2, 0x10(r4), 0, 0
    ps_madds1 f3, f2, f0, f3
    psq_l f2, 0x20(r4), 0, 0
    ps_madds0 f3, f2, f1, f3
    psq_st f3, 0x0(r3), 0, 0
    psq_l f3, 0x8(r4), 1, 0
    psq_l f2, 0x18(r4), 1, 0
    ps_merge00 f4, f3, f2
    psq_l f2, 0x28(r4), 1, 0
    mr r4, r3
    ps_mul f3, f0, f4
    ps_mul f4, f1, f2
    ps_sum0 f0, f3, f2, f3
    ps_add f0, f4, f0
    psq_st f0, 0x8(r3), 1, 0
    b MTH_Vec3Add
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions (random inputs, also
// with the output equal to an input): bit-identical when compiled with fused multiply-add; without it at most 3e-7
// off for inputs in [-1, 1].
void MTH_TrMatrixVertex3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v) {
    const float* r = (const float*)m;
    float x = v->x, y = v->y, z = v->z;
    float rx = x * r[0];
    rx = y * r[4] + rx;
    rx = z * r[8] + rx;
    float ry = x * r[1];
    ry = y * r[5] + ry;
    ry = z * r[9] + ry;
    float p0 = x * r[2];
    float p1 = y * r[6];
    float p2 = z * r[10];
    out->x = rx;
    out->y = ry;
    out->z = p2 + (p0 + p1);
    MTH_Vec3Add(out, out, TRM_V(*m, 0x80));
}
#endif

void BV_Sphere::GetWorldCenter(MTH_tt_Vector3& out, const MTH_tt_TrMatrix& m) const {
    MTH_TrMatrixVertex3Transform(&out, &m, &center);
}

// 4/3 pi r^3, evaluated as r * ((K r) r).
float BV_Sphere::f32_GetVolume() const {
    float r = radius;
    float t = 4.1887903f * r * r;
    return r * t;
}

// The name string of the sphere type.
extern "C" const char* fn_8001B380(const BV_Sphere* self) {
    return &lbl_8054F224;
}

// The sphere always counts as an almost-sphere.
extern "C" long fn_8001B3A0(const BV_Sphere* self) {
    return 1;
}

// Bounding sphere of a point cloud: center = (min + max) / 2 over the axis extremes, radius = max distance.
void BV_Sphere::ComputeFromPoints(const MTH_tt_Vector3* pts, unsigned int n) {
    // box[0] is unused: the original's frame keeps a 12-byte slot below the min / max pair (a plain extra local is
    // dropped by the compiler, an array element is not).
    MTH_tt_Vector3 box[3], sum, tmp;
    if (n == 0) {
        fn_80017540(&box[1], 0.0f, 0.0f, 0.0f);
        fn_80017540(&box[2], 0.0f, 0.0f, 0.0f);
    } else {
        {   // paired-single copy, C: box[1] = pts[0]; box[2] = pts[0];
            register const MTH_tt_Vector3* s = pts;
            register MTH_tt_Vector3* a = &box[1];
            register MTH_tt_Vector3* b = &box[2];
            register float z, xy;
            asm {
                psq_l xy, 0(s), 0, 0
                psq_l z, 8(s), 1, 0
                psq_st xy, 0(a), 0, 0
                psq_st z, 8(a), 1, 0
                psq_st xy, 0(b), 0, 0
                psq_st z, 8(b), 1, 0
            }
        }
        for (unsigned int i = 1; i < n; i++) {
            const MTH_tt_Vector3* p = &pts[i];
            if (p->x < box[1].x) {
                box[1].x = p->x;
            }
            if (p->x > box[2].x) {
                box[2].x = p->x;
            }
            if (p->y < box[1].y) {
                box[1].y = p->y;
            }
            if (p->y > box[2].y) {
                box[2].y = p->y;
            }
            if (p->z < box[1].z) {
                box[1].z = p->z;
            }
            if (p->z > box[2].z) {
                box[2].z = p->z;
            }
        }
    }
    MTH_Vec3Add(&sum, &box[1], &box[2]);
    {   // paired-single scale, C: center = sum * 0.5f;
        register MTH_tt_Vector3* s = &sum;
        register BV_Sphere* d = this;
        register float k = 0.5f;
        register float xy, z;
        asm {
            psq_l xy, 0(s), 0, 0
            ps_muls0 xy, xy, k
            psq_st xy, 0x10(d), 0, 0
            psq_l z, 8(s), 1, 0
            ps_muls0 k, z, k
            psq_st k, 0x18(d), 1, 0
        }
    }
    float r = 0.0f;
    for (unsigned int i = 0; i < n; i++) {
        fn_80010CE0(&tmp, &center, &pts[i]);
        float len = PSVECMag(&tmp);
        r = (len > r) ? len : r;
    }
    radius = r;
}

// Load: base record, then the center (3 floats) and the radius through the stream reader.
unsigned long BV_Sphere::u32_Load(char* p) {
    unsigned long s = (unsigned long)p;
    s += u32_Load__17BV_BoundingVolumeFPc(this, p);
    fn_8002CCDC(&s, 2, 0, 0);
    center.x = fn_8002CE54(&s, 2, 0);
    center.y = fn_8002CE54(&s, 2, 0);
    center.z = fn_8002CE54(&s, 2, 0);
    radius = fn_8002CE54(&s, 2, 0);
    return s - (unsigned long)p;
}

// Sphere against a box: squared distance from the transformed center to the box, accumulated per axis. The
// x-max term is assigned, not accumulated (as in the original), so it replaces the sum built so far.
bool BV_Sphere::b_Intersect(const MTH_tt_TrMatrix& m, const MTH_tt_Box& b) const {
    MTH_tt_Vector3 c;
    MTH_TrMatrixVertex3Transform(&c, &m, &center);
    float s = 0.0f;
    float e = b.min.x - c.x;
    if (e > 0.0f) {
        s = e * e;
    }
    e = b.min.y - c.y;
    if (e > 0.0f) {
        s = e * e + s;
    }
    e = b.min.z - c.z;
    if (e > 0.0f) {
        s = e * e + s;
    }
    e = c.x - b.max.x;
    if (e > 0.0f) {
        s = e * e;
    }
    e = c.y - b.max.y;
    if (e > 0.0f) {
        s = e * e + s;
    }
    e = c.z - b.max.z;
    if (e > 0.0f) {
        s = e * e + s;
    }
    return s < radius * radius;
}

// Sphere against a sphere: |center - other center| < radius + other radius.
bool BV_Sphere::b_Intersect(const MTH_tt_TrMatrix& m, const MTH_tt_Sphere& s) const {
    MTH_tt_Vector3 t;
    MTH_TrMatrixVertex3Transform(&t, &m, &center);
    fn_80010CE0(&t, &t, &s.c);
    float sq = fn_8001B77C(&t);
    float r = radius + s.r;
    return sq < r * r;
}

// Squared length of a vector: (z*z + x*x) + y*y.
extern "C" float fn_8001B77C(const MTH_tt_Vector3* v) {
    register const MTH_tt_Vector3* _v = v;
    register float xy, z;
    asm {
        psq_l xy, 0(_v), 0, 0
        lfs z, 8(_v)
        ps_mul xy, xy, xy
        ps_madd z, z, z, xy
        ps_sum0 z, z, xy, xy
    }
    return z;
}

// Point inside the sphere: squared distance to the transformed center below radius squared.
bool BV_Sphere::b_IsPointInside(const MTH_tt_TrMatrix& m, const MTH_tt_Vector3& p) const {
    MTH_tt_Vector3 t, d;
    MTH_TrMatrixVertex3Transform(&t, &m, &center);
    fn_80010CE0(&d, &t, &p);
    return fn_8001B77C(&d) < radius * radius;
}
