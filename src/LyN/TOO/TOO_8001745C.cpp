// TOO (tools) bounding-volume code at 0x8001745C-0x80018028: BV_Infinite conversions (ToAASphere / ToAABox /
// ToOOBox to the fixed "infinite" extents), the vector setter fn_80017540, the BV_OOBox ctors / deleting dtor /
// Build, the small TOO dynamic array (fn_80017990 / fn_800179D0), the BV_OOBox pool (fn_80017A54 allocates a
// copy from the pages, po_AllocItem pops one free item) and BV_OOBox::b_InVisiRegion.
// BV_OOBox: base BV_BoundingVolume (kind 0x00, vptr 0x04, flags 0x08, refs 0x0C), center 0x10, size (half extents) 0x1C.
// MTH_tt_Box: c 0x00, mn 0x0C, mx 0x18. MTH_tt_HVecBox: a 0x00, b 0x0C.
// Virtual calls go through the vtable pointer at +0x04; slot at vptr + 8 + 4*index.
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix { MTH_tt_Matrix44 m; char pad[0x40]; MTH_tt_Vector3 pos; };   // pos at 0x80
struct MTH_tt_Plane { MTH_tt_Vector3 normal; float d; };        // normal 0x00, d 0x0C
struct MTH_tt_Sphere { MTH_tt_Vector3 center; float radius; };  // center 0x00, radius 0x0C
struct MTH_tt_Box { MTH_tt_Vector3 c; MTH_tt_Vector3 mn; MTH_tt_Vector3 mx; };
struct MTH_tt_HVecBox { MTH_tt_Vector3 a; MTH_tt_Vector3 b; };
struct BV_VisibilityRegion;
struct BV_AABox;
struct BV_OOBox;

// Plane sets of a visibility region (BV_VisibilityRegion in TOO_80018D80.cpp): count byte at 0, planes at 4.
struct BV_PlaneSet { unsigned char count; char pad1[3]; MTH_tt_Plane* planes; };
struct BV_PlaneGroup { unsigned char count; char pad1[3]; MTH_tt_Plane* planes; unsigned long x8; };   // 12 bytes
struct BV_VisibilityRegion { BV_PlaneSet* sets; BV_PlaneGroup* groups; unsigned char groupCount; };

// Engine helpers (declared only; their own packets define them).
extern "C" void fn_8001594C(void* v);                                                                // zero a vector
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);                 // out = in * s
extern "C" float fn_80016250(float f);                                                               // fabs
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
extern "C" void __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* self, const MTH_tt_Vector3* src);
extern "C" void fn_800068C0(const char* msg, ...);
extern "C" void fn_80017990(struct BVOO_PoolRoot* p, unsigned long n);
extern "C" long fn_800179D0(struct BVOO_PoolRoot* p, unsigned long cap);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80040610(void* heap, void* ptr, unsigned long size, long flag);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, long flag);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern char lbl_804A807C[0x480];                 // TOO heap manager table (0x2C-byte records)
extern void* lbl_8054DB48;                       // pointer to the BV_OOBox pool root
extern char lbl_80449480[];                      // "[TOOdynpool]ERR..." (string data)
extern char __vt__8BV_OOBox[];
extern "C" void* __ct__8BV_OOBoxFRC8BV_OOBox(void* self, const BV_OOBox* src);   // copy ctor (defined below)

// Vector set: out = (x, y, z).
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);

// Virtual dispatch by slot offset (vtable slot = vptr + 8 + 4*index; offsets used here: 0x10, 0x40 and 0x0C).
typedef void (*BVI_Fn2)(const void* self, void* out);
typedef void (*BVI_Fn3)(const void* self, const void* tr, void* out);
#define BVI_Entry(self, off) (*(void* const*)((const char*)*(void* const*)((const char*)(self) + 4) + (off)))
// Volatile vptr read: the vptr was just stored, and the compiler must not forward it.
#define BVI_EntryV(self, off) (*(void* const*)((const char*)*(void* volatile*)((const char*)(self) + 4) + (off)))

// Pool page header (TOOdynpool<T>::PoolHeader): free-list head, capacity, used count, item array.
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;     // 0x00 index of the first free item (-1 = none)
        unsigned long capacity;     // 0x04
        unsigned long used;         // 0x08
        char* items;                // 0x0C
        T* po_AllocItem();
    };
};

// BV_OOBox pool root (lbl_8054DB48): page pointer array (also the TOO dynamic array: pages, count, capacity).
struct BVOO_PoolRoot {
    TOOdynpool<struct BV_OOBox>::PoolHeader** pages;   // 0x00
    unsigned long count;                               // 0x04
    unsigned long capacity;                            // 0x08
    unsigned long perPage;                             // 0x0C items per page
    unsigned long align;                               // 0x10 page alignment
};

// 0x00 kind, 0x04 vptr, 0x08 flags, 0x0C reference count.
struct BV_BoundingVolume {
    unsigned long kind;
    void* vptr;
    unsigned long flags;
    unsigned long refs;
    BV_BoundingVolume(unsigned long k);
    ~BV_BoundingVolume();
    void AfterBuild();
};

// BV_Infinite: only the conversions defined in this file.
struct BV_Infinite : BV_BoundingVolume {
    void ToAASphere(const MTH_tt_TrMatrix& tr, MTH_tt_Sphere& s) const;
    void ToAABox(const MTH_tt_TrMatrix& tr, struct BV_AABox& out) const;
    void ToAABox(const MTH_tt_TrMatrix& tr, MTH_tt_Box& out) const;
    void ToAABox(const MTH_tt_TrMatrix& tr, MTH_tt_HVecBox& out) const;
    void ToOOBox(struct BV_OOBox& out) const;
    void ToOOBox(MTH_tt_Box& out) const;
    void ToOOBox(MTH_tt_HVecBox& out) const;
};

#pragma always_inline on
struct BV_OOBox : BV_BoundingVolume {
    MTH_tt_Vector3 center;   // 0x10
    MTH_tt_Vector3 size;     // 0x1C
    BV_OOBox();
    BV_OOBox(const BV_OOBox& o);
    BV_OOBox(const MTH_tt_Box& b);
    ~BV_OOBox();
    // Pool free (the deleting destructor calls this when its flag is > 0); inlined into the destructor.
    void operator delete(void* pv) {
        BVOO_PoolRoot* root = (BVOO_PoolRoot*)lbl_8054DB48;
        unsigned long i = 0;
        while (i < root->count) {
            TOOdynpool<BV_OOBox>::PoolHeader* page = root->pages[i];
            unsigned long off = (unsigned long)((char*)pv - page->items) / 0x28;
            int ok;
            if (off < page->capacity) {
                ok = 1;
                if (page->freeHead == 0xFFFFFFFF || off < page->freeHead) {
                    *(unsigned long*)(page->items + off * 0x28) = page->freeHead;
                    page->freeHead = off;
                } else {
                    unsigned long prev = page->freeHead;
                    unsigned long cur = *(unsigned long*)(page->items + prev * 0x28);
                    while (cur != 0xFFFFFFFF && cur < off) {
                        prev = cur;
                        cur = *(unsigned long*)(page->items + cur * 0x28);
                    }
                    *(unsigned long*)(page->items + prev * 0x28) = off;
                    *(unsigned long*)(page->items + off * 0x28) = cur;
                }
                page->used = page->used - 1;
            } else {
                ok = 0;
            }
            if (ok) {
                if (page->used != 0) return;
                TOOdynpool<BV_OOBox>::PoolHeader* pg = root->pages[i];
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
                            fh = *(unsigned long*)(pg->items + fh * 0x28);
                        }
                        j++;
                        bo += 0x28;
                    }
                    pg->freeHead = 0;
                    pg->used = 0;
                }
                fn_800403C4(lbl_804A807C, root->pages[i]);
                unsigned long last = root->count - 1;
                if (i != last) memcpy(&root->pages[i], &root->pages[last], 4);
                fn_80017990(root, root->count - 1);
                return;
            }
            i++;
        }
        fn_800068C0(lbl_80449480);
    }
    void Build(const MTH_tt_Vector3& c, const MTH_tt_Vector3& s);
    void Build(const MTH_tt_Box& b);
    long b_InVisiRegion(const MTH_tt_TrMatrix& tr, const BV_VisibilityRegion& vr, float f1,
                        const MTH_tt_Plane& pl, float f2) const;
};
#pragma always_inline off

// Infinite extents are the largest float (lbl_8054F158) and its negation (lbl_8054F200).
// NONMATCHING: 99.6% the FLT_MAX constant sits in its own pool slot (the target shares lbl_8054F158).
void BV_Infinite::ToAASphere(const MTH_tt_TrMatrix&, MTH_tt_Sphere& s) const {
    fn_8001594C(&s);
    s.radius = 3.4028234663852886e38f;
}

// Dummy polymorphic view (vptr at +0x04 after the kind word, slot at 8 + 4*index): real virtual calls
// keep the vtable load in r12 like the target. Slot 0x10 = ToAABox/Build from a box, slot 0x40 = this
// volume's ToAABox(const MTH_tt_TrMatrix&, MTH_tt_Box&).
struct BVI_VCall {
    unsigned long kind;
    virtual void f0();
    virtual void f1();
    virtual void FromBox(const MTH_tt_Box& b);                                              // 0x10
    virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6();
    virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10();
    virtual void f11(); virtual void f12(); virtual void f13();
    virtual void ToAABox(const MTH_tt_TrMatrix& tr, MTH_tt_Box& out) const;                // 0x40
};

// Calls the virtual slot 0x40 of this (tr -> box), then the virtual slot 0x10 of out (box -> out).
void BV_Infinite::ToAABox(const MTH_tt_TrMatrix& tr, BV_AABox& out) const {
    MTH_tt_Box t;
    ((const BVI_VCall*)this)->ToAABox(tr, t);
    ((BVI_VCall*)&out)->FromBox(t);
}

// NONMATCHING: 99.5% float constants in separate pool slots (logic matches).
void BV_Infinite::ToAABox(const MTH_tt_TrMatrix&, MTH_tt_Box& out) const {
    fn_8001594C(&out.c);
    fn_80017540(&out.mn, -3.4028234663852886e38f, -3.4028234663852886e38f, -3.4028234663852886e38f);
    fn_80017540(&out.mx, 3.4028234663852886e38f, 3.4028234663852886e38f, 3.4028234663852886e38f);
}

// Paired-single body (asm, so CodeWarrior never inlines it into the callers below).
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z) {
    register MTH_tt_Vector3* _v = v;
    register float _x = x;
    register float _y = y;
    register float _z = z;
    register float _ps;
    asm { ps_merge00 _ps, _x, _y; stfs _z, 8(_v); psq_st _ps, 0(_v), 0, 0 }
}

// NONMATCHING: 99.7% float constant in a separate pool slot (logic matches).
void BV_Infinite::ToAABox(const MTH_tt_TrMatrix&, MTH_tt_HVecBox& out) const {
    fn_8001594C(&out.a);
    fn_80017540(&out.b, 3.4028234663852886e38f, 3.4028234663852886e38f, 3.4028234663852886e38f);
}

// NONMATCHING: 99.7% float constant in a separate pool slot (logic matches).
void BV_Infinite::ToOOBox(BV_OOBox& out) const {
    fn_8001594C(&out.center);
    fn_80017540(&out.size, 3.4028234663852886e38f, 3.4028234663852886e38f, 3.4028234663852886e38f);
}

// NONMATCHING: 99.5% float constants in separate pool slots (logic matches).
void BV_Infinite::ToOOBox(MTH_tt_Box& out) const {
    fn_8001594C(&out.c);
    fn_80017540(&out.mn, -3.4028234663852886e38f, -3.4028234663852886e38f, -3.4028234663852886e38f);
    fn_80017540(&out.mx, 3.4028234663852886e38f, 3.4028234663852886e38f, 3.4028234663852886e38f);
}

// NONMATCHING: 99.7% float constant in a separate pool slot (logic matches).
void BV_Infinite::ToOOBox(MTH_tt_HVecBox& out) const {
    fn_8001594C(&out.a);
    fn_80017540(&out.b, 3.4028234663852886e38f, 3.4028234663852886e38f, 3.4028234663852886e38f);
}

// Default ctor: base ctor (flag 1), vptr, zeroed center and size.
BV_OOBox::BV_OOBox() : BV_BoundingVolume(1) {
    vptr = __vt__8BV_OOBox;
    fn_8001594C(&center);
    fn_8001594C(&size);
}

BV_OOBox::BV_OOBox(const BV_OOBox& o) : BV_BoundingVolume(1) {
    vptr = __vt__8BV_OOBox;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&center, &o.center);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&size, &o.size);
}

// The box is set through the virtual slot 0x10 (Build(const MTH_tt_Box&)) once the vptr is stored.
// NONMATCHING: 99.3% the vptr is reloaded into another register for the virtual call (logic matches).
BV_OOBox::BV_OOBox(const MTH_tt_Box& b) : BV_BoundingVolume(1) {
    vptr = __vt__8BV_OOBox;
    ((BVI_Fn2)BVI_EntryV(this, 0x10))(this, (void*)&b);
}

// Deleting destructor: base dtor, then the pool free when the flag is > 0.
// NONMATCHING: 97.3% register allocation in the inlined pool free (logic verified).
#pragma always_inline on
BV_OOBox::~BV_OOBox() {
}
#pragma always_inline off

// Set the length of a TOO dynamic array (pages): grow the storage when needed, then store the count.
extern "C" void fn_80017990(BVOO_PoolRoot* p, unsigned long n) {
    if (n > p->capacity) fn_800179D0(p, n);
    p->count = n;
}

// Resize the TOO dynamic array storage to cap entries (4-byte items), clamping the count.
extern "C" long fn_800179D0(BVOO_PoolRoot* p, unsigned long cap) {
    if (cap != p->capacity) {
        if (p->count > cap) p->count = cap;
        void* np = fn_80040610(lbl_804A807C, p->pages, cap * 4, 0x10);
        if (cap != 0 && np == 0) return 0;
        p->pages = (TOOdynpool<BV_OOBox>::PoolHeader**)np;
        p->capacity = cap;
    }
    return 1;
}

// Allocate a BV_OOBox from the pool (free item in a page, or a new page), then copy-construct it from src.
// NONMATCHING: 94.1% register allocation in the page setup and the search loop (logic verified).
extern "C" BV_OOBox* fn_80017A54(const BV_OOBox* src) {
    BVOO_PoolRoot* root = (BVOO_PoolRoot*)lbl_8054DB48;
    BV_OOBox* obj = 0;
    unsigned long i;
    for (i = 0; i < root->count; i++) {
        obj = (BV_OOBox*)root->pages[i]->po_AllocItem();
        if (obj == 0) continue;
        goto found;
    }
    {
        unsigned long align = root->align;
        unsigned long pad = 0x10 % align;
        unsigned long extra = (pad != 0) ? (align - pad) : 0;
        unsigned long hdr = extra + 0x10;
        unsigned long total = hdr + root->perPage * 0x28;
        TOOdynpool<BV_OOBox>::PoolHeader* page;
        {
            unsigned long* tab = fn_802CC540(0);
            char* base = lbl_804A807C;
            unsigned long heapIdx = tab ? tab[*(unsigned long*)(base + 0x388)] : 0;
            unsigned long flag = *(unsigned long*)(base + heapIdx * 0x2C + 0x3C);
            page = (TOOdynpool<BV_OOBox>::PoolHeader*)fn_800401B0(base, total, align, flag);
        }
        if (page) {
            unsigned long perPage = root->perPage;
            unsigned long ctr = perPage - 1;
            char* it;
            unsigned long k;
            page->freeHead = 0;
            page->capacity = perPage;
            page->used = 0;
            char* items = (char*)page + hdr;
            if (items != 0) page->items = items;
            else page->items = (char*)page + 0x10;
            it = page->items;
            if (ctr > 0) {
                for (k = 0; k < ctr; k++) {
                    *(unsigned long*)it = k + 1;
                    it += 0x28;
                }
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
                ok = fn_800179D0(root, n);
            } else {
                ok = 1;
            }
            if (ok) {
                root->pages[root->count] = page;
                fn_80017990(root, root->count + 1);
            }
            unsigned long last = root->count - 1;
            obj = (BV_OOBox*)root->pages[last]->po_AllocItem();
        }
    }
found:
    if (obj) return (BV_OOBox*)__ct__8BV_OOBoxFRC8BV_OOBox(obj, src);
    return obj;
}

template <class T> T* TOOdynpool<T>::PoolHeader::po_AllocItem() {
    unsigned long idx = freeHead;
    if (idx == 0xFFFFFFFF) return 0;
    char* e = items + idx * sizeof(T);
    unsigned long next = *(unsigned long*)e;
    freeHead = next;
    used = used + 1;
    return (T*)e;
}

// Build from a center-less pair: center = (c + s) / 2, half size = s - center.
void BV_OOBox::Build(const MTH_tt_Vector3& c, const MTH_tt_Vector3& s) {
    MTH_tt_Vector3 t;
    MTH_Vec3Add(&t, &c, &s);
    fn_80015FD4(&center, &t, 0.5f);
    fn_80010CE0(&size, &s, &center);
    AfterBuild();
}

// Build from a box (mn, mx): the same as Build(mn, mx).
void BV_OOBox::Build(const MTH_tt_Box& b) {
    MTH_tt_Vector3 t;
    MTH_Vec3Add(&t, &b.mn, &b.mx);
    fn_80015FD4(&center, &t, 0.5f);
    fn_80010CE0(&size, &b.mx, &center);
    AfterBuild();
}

// Does the oriented box (transformed by tr) touch the visibility region: every plane group must have a plane
// that the box does not lie fully behind, the first set is tested with the scale f2, and pl is tested with f1.
// NONMATCHING: 98.3% register allocation and operand order of the fadds (logic verified).
long BV_OOBox::b_InVisiRegion(const MTH_tt_TrMatrix& tr, const BV_VisibilityRegion& vr, float f1,
                              const MTH_tt_Plane& pl, float f2) const {
    MTH_tt_Vector3 c, a0, a1, a2;
    MTH_Matrix44Vec3Transform(&c, &tr.m, &center);
    MTH_Vec3Add(&c, &c, &tr.pos);
    fn_80015FD4(&a0, (const MTH_tt_Vector3*)&tr, size.x);
    fn_80015FD4(&a1, (const MTH_tt_Vector3*)((const char*)&tr + 0x10), size.y);
    fn_80015FD4(&a2, (const MTH_tt_Vector3*)((const char*)&tr + 0x20), size.z);

    BV_PlaneSet* sets = vr.sets;
    MTH_tt_Plane* p = sets->planes;
    MTH_tt_Plane* pEnd = p + sets->count;
    for (; p < pEnd; p++) {
        float d = p->d + MTH_f32_Vec3DotProduct(&p->normal, &c);
        if (d > 0.0f) {
            float r = fn_80016250(MTH_f32_Vec3DotProduct(&p->normal, &a1)) +
                      fn_80016250(MTH_f32_Vec3DotProduct(&p->normal, &a0));
            r = r + fn_80016250(MTH_f32_Vec3DotProduct(&p->normal, &a2));
            if (d > f2 * r) return 0;
        }
    }

    float dp = pl.d + MTH_f32_Vec3DotProduct(&pl.normal, &c);
    float dl = dp + f1;
    if (dl < 0.0f) {
        float r = fn_80016250(MTH_f32_Vec3DotProduct(&pl.normal, &a1)) +
                  fn_80016250(MTH_f32_Vec3DotProduct(&pl.normal, &a0));
        r = r + fn_80016250(MTH_f32_Vec3DotProduct(&pl.normal, &a2));
        if (dl < -r) return 0;
    }

    BV_PlaneGroup* g = vr.groups;
    BV_PlaneGroup* gEnd = g + vr.groupCount;
    for (; g < gEnd; g++) {
        long hit = 0;
        MTH_tt_Plane* q = g->planes;
        MTH_tt_Plane* qEnd = q + g->count;
        for (; q < qEnd; q++) {
            float d = q->d + MTH_f32_Vec3DotProduct(&q->normal, &c);
            if (d > 0.0f) {
                hit = 1;
                break;
            }
            float r = fn_80016250(MTH_f32_Vec3DotProduct(&q->normal, &a1)) +
                      fn_80016250(MTH_f32_Vec3DotProduct(&q->normal, &a0));
            r = r + fn_80016250(MTH_f32_Vec3DotProduct(&q->normal, &a2));
            if (d > -r) {
                hit = 1;
                break;
            }
        }
        if (hit == 0) return 0;
    }
    return 1;
}
