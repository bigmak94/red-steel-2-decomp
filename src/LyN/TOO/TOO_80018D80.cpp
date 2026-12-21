// TOO (tools) BV_OOBox conversions, BV_Pyramid ctors/dtor/pool and Build/visibility test at 0x80018D80-0x800198FC.
// BV_Pyramid: 0x00 kind, 0x04 vptr, 0x08 flags, 0x0C refs, 0x10 dist, 0x14 halfW, 0x18 halfH (size 0x1C).
// Pyramid pool: root lbl_8054DB50 (page pointer array, count, capacity, items per page, page align), pages
// are TOOdynpool<BV_Pyramid>::PoolHeader with 0x1C-byte items (first word = next free index, -1 = end).
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix { float m[4][4]; float m2[4][4]; MTH_tt_Vector3 pos; unsigned long flags; };   // pos at 0x80
struct MTH_tt_Plane { MTH_tt_Vector3 normal; float d; };                       // normal 0x00, d 0x0C
struct MTH_tt_Sphere { MTH_tt_Vector3 center; float radius; };                 // center 0x00, radius 0x0C
struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x00, 0x0C, 0x18
struct MTH_tt_HVecBox { MTH_tt_Vector3 a; MTH_tt_Vector3 b; };                 // a 0x00, b 0x0C
struct BV_Sphere { char pad[0x10]; MTH_tt_Vector3 center; float radius; };     // center 0x10, radius 0x1C
struct BV_AABox { char pad[0x10]; MTH_tt_Vector3 center; MTH_tt_Vector3 size; };
struct BV_BoundingVolume {
    unsigned long kind;
    void* vptr;
    unsigned long flags;
    unsigned long refs;
    BV_BoundingVolume(unsigned long k);
    ~BV_BoundingVolume();
    void AfterBuild();
};
// The OOBox derives from BV_BoundingVolume (non-trivial class: user-declared ctor/dtor). Without that base, a
// const BV_OOBox counts as read-only memory and ToOOBox(MTH_tt_Box&) schedules its asm copy differently.
struct BV_OOBox : BV_BoundingVolume {
    MTH_tt_Vector3 center;                                                     // 0x10
    MTH_tt_Vector3 size;                                                       // 0x1C
    void ToAASphere(const MTH_tt_TrMatrix&, BV_Sphere&) const;
    void ToAASphere(const MTH_tt_TrMatrix&, MTH_tt_Sphere&) const;
    void ToAABox(const MTH_tt_TrMatrix&, BV_AABox&) const;
    void ToOOBox(BV_OOBox&) const;
    void ToOOBox(MTH_tt_Box&) const;
    void ToOOBox(MTH_tt_HVecBox&) const;
};

// Virtual dispatch on a pool item: vptr at +4, slot 1 (vtable +0xC) is the destructor taking a flags short.
struct BV_PyramidV { unsigned long kind; virtual void vf0(); virtual void vf1(short flags); };

struct BV_PlaneSet { unsigned char count; char pad1[3]; MTH_tt_Plane* planes; };          // 8 bytes
struct BV_PlaneGroup { unsigned char count; char pad1[3]; MTH_tt_Plane* planes; unsigned long x8; };   // 12 bytes
struct BV_VisibilityRegion { BV_PlaneSet* sets; BV_PlaneGroup* groups; unsigned char groupCount; };


template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;     // 0x00
        unsigned long capacity;     // 0x04
        unsigned long used;         // 0x08
        char* items;                // 0x0C
        T* po_AllocItem();
        int po_FreeItem(void* pv);
    };
};

// Return a pool item to its page's free list (sorted by index); 0 when the pointer is not inside this page.
#pragma always_inline on
template <class T> inline int TOOdynpool<T>::PoolHeader::po_FreeItem(void* pv) {
    unsigned long off = (unsigned long)((char*)pv - items) / 0x1C;
    if (off < capacity) {
        if (freeHead == 0xFFFFFFFF || off < freeHead) {
            *(unsigned long*)(items + off * 0x1C) = freeHead;
            freeHead = off;
        } else {
            unsigned long prev = freeHead;
            unsigned long cur = *(unsigned long*)(items + prev * 0x1C);
            while (cur != 0xFFFFFFFF && cur < off) {
                prev = cur;
                cur = *(unsigned long*)(items + cur * 0x1C);
            }
            *(unsigned long*)(items + prev * 0x1C) = off;
            *(unsigned long*)(items + off * 0x1C) = cur;
        }
        used = used - 1;
        return 1;
    }
    return 0;
}
#pragma always_inline off

struct BVP_Root {
    TOOdynpool<struct BV_Pyramid>::PoolHeader** pages;   // 0x00 page pointers
    unsigned long count;                                 // 0x04
    unsigned long capacity;                              // 0x08
    unsigned long perPage;                               // 0x0C
    unsigned long align;                                 // 0x10
};

extern void* lbl_8054DB50;                   // pointer to the BV_Pyramid pool root
extern char lbl_804A807C[0x480];             // TOO heap manager table (0x2C-byte records)
extern char lbl_804494B0[0x70];              // BV_Pyramid vtable
extern char lbl_80449520[0x2C];              // "[TOOdynpool]ERR1002: Pointer not in pools." (string data)

// Engine helpers (declared only; their own packets define them).
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* in);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AbsEqual(MTH_tt_Vector3* v);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* self, const MTH_tt_Vector3* src);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);   // out = in * s
extern "C" float fn_80016250(float x);                                      // fabs
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" double tan(double x);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, long flag);
extern "C" void* fn_80040610(void* heap, void* ptr, unsigned long size, long flag);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void fn_800068C0(const char* msg, ...);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* __ct__10BV_PyramidFRC10BV_Pyramid(void* self, const void* src);
extern "C" void fn_800192C4(BVP_Root* root, unsigned long n);
extern "C" long fn_80019304(BVP_Root* root, unsigned long cap);

// 0x80018D80: sphere of the OOBox (rotated centre + translation, radius = |rotated size|).
void BV_OOBox::ToAASphere(const MTH_tt_TrMatrix& m, BV_Sphere& s) const {
    MTH_tt_Vector3 t;
    MTH_Matrix44Vec3Transform(&s.center, (const MTH_tt_Matrix44*)&m, &center);
    MTH_Vec3Add(&s.center, &s.center, &m.pos);
    MTH_Matrix44Vec3Transform(&t, (const MTH_tt_Matrix44*)&m, &size);
    s.radius = PSVECMag(&t);
}

// 0x80018DE8: same as above for an MTH_tt_Sphere.
void BV_OOBox::ToAASphere(const MTH_tt_TrMatrix& m, MTH_tt_Sphere& s) const {
    MTH_tt_Vector3 t;
    MTH_Matrix44Vec3Transform(&s.center, (const MTH_tt_Matrix44*)&m, &center);
    MTH_Vec3Add(&s.center, &s.center, &m.pos);
    MTH_Matrix44Vec3Transform(&t, (const MTH_tt_Matrix44*)&m, &size);
    s.radius = PSVECMag(&t);
}

// 0x80018E50: axis-aligned box of the OOBox: centre = M*c + t, half size = sum of |M axis| * size.
void BV_OOBox::ToAABox(const MTH_tt_TrMatrix& m, BV_AABox& out) const {
    MTH_tt_Vector3 t0, t1, t2;
    MTH_Matrix44Vec3Transform(&out.center, (const MTH_tt_Matrix44*)&m, &center);
    MTH_Vec3Add(&out.center, &out.center, &m.pos);
    fn_80015FD4(&t0, (const MTH_tt_Vector3*)m.m[0], size.x);
    fn_80015FD4(&t1, (const MTH_tt_Vector3*)m.m[1], size.y);
    fn_80015FD4(&t2, (const MTH_tt_Vector3*)m.m[2], size.z);
    MTH_Vec3AbsEqual(&t0);
    MTH_Vec3AbsEqual(&t1);
    MTH_Vec3AbsEqual(&t2);
    MTH_Vec3Add(&out.size, &t0, &t1);
    MTH_Vec3Add(&out.size, &out.size, &t2);
}

// 0x80018F0C
void BV_OOBox::ToOOBox(BV_OOBox& out) const {
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.center, &center);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.size, &size);
}

// 0x80018F50: min/max box from centre and size.
void BV_OOBox::ToOOBox(MTH_tt_Box& out) const {
    MTH_M_VecCopy(&out.center, &center);
    MTH_Vec3Add(&out.hi, &center, &size);
    fn_80010CE0(&out.lo, &center, &size);
}

// 0x80018FB8
void BV_OOBox::ToOOBox(MTH_tt_HVecBox& out) const {
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.a, &center);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out.b, &size);
}

// 0x80018FFC, 0x8001904C: BV_Pyramid ctors (kind 3).
#pragma always_inline on
struct BV_Pyramid : BV_BoundingVolume {
    float dist;                          // 0x10
    float halfW;                         // 0x14
    float halfH;                         // 0x18
    BV_Pyramid();
    BV_Pyramid(const BV_Pyramid&);
    ~BV_Pyramid();
    void Build(float, float);
    long b_InVisiRegion(const MTH_tt_TrMatrix&, const BV_VisibilityRegion&, float, const MTH_tt_Plane&, float) const;
    // Pool free (the deleting destructor calls this when its flag is > 0); inlined into the destructor.
    void operator delete(void* pv) {
        BVP_Root* root = (BVP_Root*)lbl_8054DB50;
        unsigned long i = 0;
        while (i < root->count) {
            TOOdynpool<BV_Pyramid>::PoolHeader* page = root->pages[i];
            if (page->po_FreeItem(pv)) {
                if (page->used != 0) return;
                TOOdynpool<BV_Pyramid>::PoolHeader* pg = root->pages[i];
                if (pg != 0 && pg->used != 0) {
                    unsigned long fh = pg->freeHead;
                    unsigned long j = 0;
                    unsigned long bo = 0;
                    while (j < pg->capacity) {
                        if (fh == 0xFFFFFFFF || j < fh) {
                            char* item = pg->items + bo;
                            ((BV_PyramidV*)item)->vf1(-1);
                        } else {
                            fh = *(unsigned long*)(pg->items + fh * 0x1C);
                        }
                        j++;
                        bo += 0x1C;
                    }
                    pg->freeHead = 0;
                    pg->used = 0;
                }
                fn_800403C4(lbl_804A807C, root->pages[i]);
                unsigned long last = root->count - 1;
                if (i != last) memcpy(&root->pages[i], &root->pages[last], 4);
                fn_800192C4(root, root->count - 1);
                return;
            }
            i++;
        }
        fn_800068C0(lbl_80449520);
    }
};

BV_Pyramid::BV_Pyramid() : BV_BoundingVolume(3) {
    vptr = lbl_804494B0;
    halfW = 0.0f;
    halfH = 0.0f;
    dist = 0.0f;
}

BV_Pyramid::BV_Pyramid(const BV_Pyramid& src) : BV_BoundingVolume(3) {
    vptr = lbl_804494B0;
    halfW = src.halfW;
    halfH = src.halfH;
    dist = src.dist;
}

// 0x800190B0: destructor; the base destructor runs, the pool free is in operator delete.
BV_Pyramid::~BV_Pyramid() {
}
#pragma always_inline off

// 0x800192C4: set the page count (grows the page array first when needed).
extern "C" void fn_800192C4(BVP_Root* root, unsigned long n) {
    if (n > root->capacity) fn_80019304(root, n);
    root->count = n;
}

// 0x80019304: resize the page array to cap entries (returns 0 when the heap refuses).
extern "C" long fn_80019304(BVP_Root* root, unsigned long cap) {
    if (cap != root->capacity) {
        if (root->count > cap) root->count = cap;
        void* np = fn_80040610(lbl_804A807C, root->pages, cap * 4, 0x10);
        if (cap != 0 && np == 0) return 0;
        root->pages = (TOOdynpool<BV_Pyramid>::PoolHeader**)np;
        root->capacity = cap;
    }
    return 1;
}

// TOOdynpool<BV_Pyramid>::po_AllocItem(): first free item of any page, else grow the pool by one page (inlined below).
inline __attribute__((always_inline)) BV_Pyramid* BVP_AllocItem(BVP_Root* root) {
    BV_Pyramid* item;
    unsigned long i;
    for (i = 0; i < root->count; i++) {
        item = (BV_Pyramid*)root->pages[i]->po_AllocItem();
        if (item) return item;
    }
    {
        unsigned long align = root->align;
        unsigned long pad = 0x10 % align;
        unsigned long extra = pad ? align - pad : 0;
        unsigned long hdr = extra + 0x10;
        unsigned long total = hdr + root->perPage * 0x1C;
        TOOdynpool<BV_Pyramid>::PoolHeader* page;
        {
            unsigned long* tab = fn_802CC540(0);
            char* base = lbl_804A807C;
            unsigned long heapIdx = tab ? tab[*(unsigned long*)(base + 0x388)] : 0;
            unsigned long flag = *(unsigned long*)(base + heapIdx * 0x2C + 0x3C);
            page = (TOOdynpool<BV_Pyramid>::PoolHeader*)fn_800401B0(base, total, align, flag);
        }
        if (page) {
            char* it;
            char* items;
            unsigned long k;
            unsigned long perPage = root->perPage;
            items = (char*)page + hdr;
            page->freeHead = 0;
            page->capacity = perPage;
            page->used = 0;
            if (items != 0) page->items = items;
            else page->items = (char*)page + 0x10;
            it = page->items;
            for (k = 0; k < perPage - 1; k++) {
                *(unsigned long*)it = k + 1;
                it += 0x1C;
            }
            *(long*)it = -1;
        }
        {
            long ok;
            if (root->pages == 0 || root->count == root->capacity) {
                unsigned long cap = root->capacity;
                unsigned long n = (cap * 3) / 2 + 4;
                if (n > cap * 2) n = cap * 2;
                if (n < 4) n = 4;
                ok = fn_80019304(root, n);
            } else {
                ok = 1;
            }
            if (ok) {
                root->pages[root->count] = page;
                fn_800192C4(root, root->count + 1);
            }
            {
                unsigned long last = root->count - 1;
                item = (BV_Pyramid*)root->pages[last]->po_AllocItem();
            }
        }
    }
    return item;
}

// 0x80019388: BV_Pyramid::po_Duplicate() const - allocate an item (new page when all are full) and copy-construct.
// NONMATCHING: 96.9% saved-register numbering only (self/page index/offset); instructions and branch layout match (logic verified)
extern "C" BV_Pyramid* fn_80019388(const BV_Pyramid* self) {
    BV_Pyramid* item = BVP_AllocItem((BVP_Root*)lbl_8054DB50);
    if (item) item = (BV_Pyramid*)__ct__10BV_PyramidFRC10BV_Pyramid(item, self);
    return item;
}

// 0x80019580: TOOdynpool<BV_Pyramid>::PoolHeader::po_AllocItem(): pop the head of the free list.
template <class T> T* TOOdynpool<T>::PoolHeader::po_AllocItem() {
    unsigned long idx = freeHead;
    if (idx == 0xFFFFFFFF) return 0;
    char* e = items + idx * sizeof(T);
    unsigned long next = *(unsigned long*)e;
    freeHead = next;
    used = used + 1;
    return (T*)e;
}

// 0x800195C0: set dist = a, halfW = halfH = a * tan(b), then AfterBuild.
void BV_Pyramid::Build(float a, float b) {
    float t;
    dist = a;
    t = (float)tan((double)b);
    halfW = a * t;
    halfH = a * t;
    AfterBuild();
}

// 0x80019624: tail call to BV_BoundingVolume::AfterBuild.
extern "C" void fn_80019624(void* self) {
    ((BV_BoundingVolume*)self)->AfterBuild();
}

// 0x80019628: visibility test of the pyramid against a visibility region (0 = culled).
// NONMATCHING: 98.6% register numbering only (the target keeps this/m/vr in r30/r29/r28, we get vr in r30) (logic verified)
long BV_Pyramid::b_InVisiRegion(const MTH_tt_TrMatrix& m, const BV_VisibilityRegion& vr, float f1,
                                const MTH_tt_Plane& pl, float f2) const {
    MTH_tt_Vector3 center, C, A, B;
    BV_PlaneGroup* g;
    BV_PlaneGroup* gend;
    MTH_tt_Plane* p;
    MTH_tt_Plane* pend;

    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&center, &m.pos);
    fn_80015FD4(&A, (const MTH_tt_Vector3*)m.m[0], halfW);
    fn_80015FD4(&B, (const MTH_tt_Vector3*)m.m[2], halfH);
    fn_80015FD4(&C, (const MTH_tt_Vector3*)m.m[1], dist);

    // pass 1: every plane of the first set
    p = vr.sets->planes;
    pend = p + vr.sets->count;
    for (; p < pend; p++) {
        float d1 = p->d + MTH_f32_Vec3DotProduct(&p->normal, &center);
        if (d1 > 0.0f) {
            float d2 = d1 + MTH_f32_Vec3DotProduct(&C, &p->normal);
            if (d2 > 0.0f) {
                float b = fn_80016250(MTH_f32_Vec3DotProduct(&B, &p->normal));
                float a = fn_80016250(MTH_f32_Vec3DotProduct(&A, &p->normal));
                if (d2 > f2 * (a + b)) return 0;
            }
        }
    }

    // pass 2: the given plane
    {
        float t = pl.d + MTH_f32_Vec3DotProduct(&pl.normal, &center) + f1;
        if (t < 0.0f) {
            float t2 = t + MTH_f32_Vec3DotProduct(&C, &pl.normal);
            if (t2 < 0.0f) {
                float b = fn_80016250(MTH_f32_Vec3DotProduct(&B, &pl.normal));
                float a = fn_80016250(MTH_f32_Vec3DotProduct(&A, &pl.normal));
                if (t2 < -(a + b)) return 0;
            }
        }
    }

    // pass 3: each plane group must have one plane that the region touches
    g = vr.groups;
    gend = g + vr.groupCount;
    for (; g < gend; g++) {
        long hit = 0;
        p = g->planes;
        pend = p + g->count;
        for (; p < pend; p++) {
            float e = p->d + MTH_f32_Vec3DotProduct(&p->normal, &center);
            if (e > 0.0f) {
                hit = 1;
                break;
            }
            float e2 = e + MTH_f32_Vec3DotProduct(&C, &p->normal);
            if (e2 > 0.0f) {
                hit = 1;
                break;
            }
            {
                float b = fn_80016250(MTH_f32_Vec3DotProduct(&B, &p->normal));
                float a = fn_80016250(MTH_f32_Vec3DotProduct(&A, &p->normal));
                if (e2 > -(a + b)) {
                    hit = 1;
                    break;
                }
            }
        }
        if (!hit) return 0;
    }
    return 1;
}
