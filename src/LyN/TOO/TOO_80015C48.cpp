// TOO (tools) BV_AABox pool, AABox bounding-volume methods and MTH vector helpers at 0x80015C48-0x80016628.
// Pool root (lbl_8054DB38 -> BVA_PoolRoot): page pointer array, count, capacity, items per page, page align.
// Page (PoolHeader): free-list head index, capacity, used count, items base. Items are 0x28-byte BV_AABox
// records whose first word is the next free index (-1 = end of list).
// MTH_tt_Box = { center @0x00, min @0x0C, max @0x18 }; BV_AABox = { vptr @0x04, center @0x10, half extent @0x1C }.
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;
struct MTH_tt_Plane { MTH_tt_Vector3 n; float d; };                    // 0x10: normal + distance
struct MTH_tt_Sphere { MTH_tt_Vector3 center; float radius; };         // 0x10
struct MTH_tt_Box {                                                    // 0x24
    MTH_tt_Vector3 center;                                             // 0x00
    MTH_tt_Vector3 mn;                                                 // 0x0C
    MTH_tt_Vector3 mx;                                                 // 0x18
    void Build(const MTH_tt_Vector3* c, const MTH_tt_Vector3* h);      // center c, half size h
};
struct BV_AABox;
struct BV_PlaneGroup { unsigned char count; char pad0[3]; MTH_tt_Plane* planes; char pad8[4]; };   // 12-byte stride
struct BV_VisibilityRegion { BV_PlaneGroup* first; BV_PlaneGroup* groups; unsigned char groupCount; };

template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long capacity;   // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
    };
};
typedef TOOdynpool<BV_AABox>::PoolHeader BVA_Page;

struct BVA_PoolRoot {
    BVA_Page** pages;         // 0x00 page pointers
    unsigned long count;      // 0x04 pages in use
    unsigned long capacity;   // 0x08 size of pages[]
    unsigned long perPage;    // 0x0C items per page
    unsigned long align;      // 0x10 page alignment
};

struct BV_AABox {
    char hdr[4];              // 0x00 (free-list word before the object is constructed)
    void* vptr;               // 0x04 vtable pointer (b_Intersect calls slot 0x34 through it)
    char pad08[8];
    MTH_tt_Vector3 center;    // 0x10
    MTH_tt_Vector3 ext;       // 0x1C half extents
    void Build(const MTH_tt_Box& box);
    void GetWorldCenter(MTH_tt_Vector3& out, const MTH_tt_TrMatrix& m) const;
    void ToOOBox(MTH_tt_Box& box) const;
    float f32_GetVolume() const;
    bool b_ComputeAlmostSphere() const;
    unsigned long u32_Load(char* p);
    bool b_Intersect(const MTH_tt_TrMatrix& m, const MTH_tt_Box& box) const;
    bool b_Intersect(const MTH_tt_TrMatrix& m, const MTH_tt_Sphere& s) const;
    bool b_InVisiRegion(const MTH_tt_TrMatrix& m, const BV_VisibilityRegion& vr, float f, const MTH_tt_Plane& pl, float g) const;
};

// Virtual view of a bounding volume: kind word at 0x00, vptr at 0x04 (slot 0x34 = ToOOBox, r5 is not an argument).
struct BV_Kind { char kind[4]; };
struct BV_Virt : BV_Kind {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual void ToOOBox(MTH_tt_Box& box) const;                       // 0x34
};

extern void* lbl_8054DB38;                    // BV_AABox pool root pointer
extern char lbl_804A807C[0x480];              // TOO heap manager table (0x2C-byte records)
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, long flag);
extern "C" void* fn_80040610(void* heap, void* ptr, unsigned long size, long flag);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" unsigned long fn_8002CCDC(unsigned long* cursor, long kind, long flags, long pad);
extern "C" float fn_8002CE54(unsigned long* cursor, long kind, long flags);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void* __ct__8BV_AABoxFRC8BV_AABox(void* self, const void* src);
extern "C" void AfterBuild__17BV_BoundingVolumeFv(void* self);
extern "C" unsigned long u32_Load__17BV_BoundingVolumeFPc(void* self, char* p);
extern "C" float fn_80016250(float f);        // fabs, defined at the end of this file

extern "C" long fn_80015C88(BVA_PoolRoot* p, unsigned long cap);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_PlaneDistFromBoxSize(const MTH_tt_Plane* p, const MTH_tt_Vector3* s);

extern "C" void fn_80015C48(BVA_PoolRoot* p, unsigned long n) {
    if (n > p->capacity) fn_80015C88(p, n);
    p->count = n;
}

extern "C" long fn_80015C88(BVA_PoolRoot* p, unsigned long cap) {
    if (cap != p->capacity) {
        if (p->count > cap) p->count = cap;
        void* np = fn_80040610(lbl_804A807C, p->pages, cap * 4, 0x10);
        if (cap != 0 && np == 0) return 0;
        p->pages = (BVA_Page**)np;
        p->capacity = cap;
    }
    return 1;
}

// Pool allocation of one BV_AABox slot (an inlined helper in the original: the early `return item` of the page scan
// jumps to the shared `if (item) ctor` tail). Page init: both branches store page->items separately (the ternary
// form lost the store of the aligned base).
inline __attribute__((always_inline)) BV_AABox* BVA_Alloc(BVA_PoolRoot* root) {
    unsigned long align;
    unsigned long hdr;
    unsigned long size;
    BVA_Page* page;
    BV_AABox* item;
    unsigned long i;
    for (i = 0; i < root->count; i++) {
        item = (BV_AABox*)root->pages[i]->po_AllocItem();
        if (item) return item;
    }
    {
        align = root->align;
        unsigned long r6 = 16 % align;
        unsigned long pad = r6 ? align - r6 : 0;
        hdr = 16 + pad;
        size = hdr + root->perPage * 0x28;
        unsigned long* tbl = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx;
        if (tbl) idx = tbl[*(unsigned long*)(heap + 0x388)];
        else idx = 0;
        char* rec = heap + idx * 0x2C;
        page = (BVA_Page*)fn_800401B0(heap, size, align, *(long*)(rec + 0x3C));
        if (page) {
            unsigned long perPage = root->perPage;
            page->freeHead = 0;
            page->capacity = perPage;
            page->used = 0;
            char* base = (char*)page + hdr;
            if (base) page->items = base;
            else page->items = (char*)page + 0x10;
            unsigned long k;
            char* e = page->items;
            for (k = 0; k < perPage - 1; k++) {
                *(unsigned long*)e = k + 1;
                e += 0x28;
            }
            *(long*)e = -1;
        }
        long ok;
        if (root->pages == 0 || root->count == root->capacity) {
            unsigned long cap = root->capacity;
            unsigned long nc = (cap * 3) / 2 + 4;
            if (nc > cap * 2) nc = cap * 2;
            if (nc < 4) nc = 4;
            ok = fn_80015C88(root, nc);
        } else {
            ok = 1;
        }
        if (ok) {
            root->pages[root->count] = page;
            fn_80015C48(root, root->count + 1);
        }
        unsigned long last = root->count - 1;
        item = (BV_AABox*)root->pages[last]->po_AllocItem();
    }
    return item;
}

// NONMATCHING: 97.9% saved registers: src and the page-scan offset are r30/r29 here, r29/r30 in the target
extern "C" BV_AABox* fn_80015D0C(const BV_AABox* src) {
    BV_AABox* item = BVA_Alloc((BVA_PoolRoot*)lbl_8054DB38);
    if (item) item = (BV_AABox*)__ct__8BV_AABoxFRC8BV_AABox(item, src);
    return item;
}

// Free-list allocation inside one page: pop the head item (0x28 bytes), its first word is the next index.
template <class T> T* TOOdynpool<T>::PoolHeader::po_AllocItem() {
    unsigned long idx = freeHead;
    if (idx == 0xFFFFFFFF) return 0;
    char* e = items + idx * 0x28;
    unsigned long next = *(unsigned long*)e;
    freeHead = next;
    used = used + 1;
    return (T*)e;
}

void BV_AABox::Build(const MTH_tt_Box& box) {
    MTH_tt_Vector3 tmp;
    MTH_Vec3Add(&tmp, &box.mn, &box.mx);
    fn_80015FD4(&center, &tmp, 0.5f);
    fn_80010CE0(&ext, &box.mx, &center);
    AfterBuild__17BV_BoundingVolumeFv(this);
}

void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    register MTH_tt_Vector3* _o = out;
    register const MTH_tt_Vector3* _a = a;
    register const MTH_tt_Vector3* _b = b;
    asm {
        psq_l f0, 0(_a), 0, 0
        psq_l f1, 0(_b), 0, 0
        psq_l f2, 8(_a), 1, 0
        ps_add f1, f0, f1
        psq_l f3, 8(_b), 1, 0
        ps_add f0, f2, f3
        psq_st f1, 0(_o), 0, 0
        psq_st f0, 8(_o), 1, 0
    }
}

extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s) {
    register MTH_tt_Vector3* _o = out;
    register const MTH_tt_Vector3* _i = in;
    register float sc = s;
    asm {
        psq_l f0, 0(_i), 0, 0
        psq_l f3, 8(_i), 1, 0
        ps_muls0 f2, f0, sc
        ps_muls0 f0, f3, sc
        psq_st f2, 0(_o), 0, 0
        psq_st f0, 8(_o), 1, 0
    }
}

// NONMATCHING: 97.5% register allocation and operand order in the plane loops (logic verified)
bool BV_AABox::b_InVisiRegion(const MTH_tt_TrMatrix&, const BV_VisibilityRegion& vr, float f, const MTH_tt_Plane& pl, float) const {
    MTH_tt_Plane* q = vr.first->planes;
    MTH_tt_Plane* qend = q + vr.first->count;
    for (; q < qend; q++) {
        float dist = MTH_f32_Vec3DotProduct(&q->n, &center) + q->d;
        if (dist > 0.0f) {
            if (dist > MTH_f32_PlaneDistFromBoxSize(q, &ext)) return false;
        }
    }
    float dist = (pl.d + MTH_f32_Vec3DotProduct(&pl.n, &center)) + f;
    if (dist < 0.0f) {
        if (dist < -MTH_f32_PlaneDistFromBoxSize(&pl, &ext)) return false;
    }
    BV_PlaneGroup* g = vr.groups;
    BV_PlaneGroup* gend = g + vr.groupCount;
    for (; g < gend; g++) {
        bool hit = false;
        MTH_tt_Plane* p = g->planes;
        MTH_tt_Plane* pe = p + g->count;
        for (; p < pe; p++) {
            float dd = MTH_f32_Vec3DotProduct(&p->n, &center) + p->d;
            if (dd > 0.0f) {
                hit = true;
                break;
            }
            if (!(dd <= -MTH_f32_PlaneDistFromBoxSize(p, &ext))) {
                hit = true;
                break;
            }
        }
        if (!hit) return false;
    }
    return true;
}

float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    register const MTH_tt_Vector3* _a = a;
    register const MTH_tt_Vector3* _b = b;
    register float r;
    asm {
        psq_l f1, 4(_a), 0, 0
        psq_l f2, 4(_b), 0, 0
        psq_l f0, 0(_a), 0, 0
        ps_mul f1, f1, f2
        psq_l f2, 0(_b), 0, 0
        ps_madd f2, f0, f2, f1
        ps_sum0 r, f2, f1, f1
    }
    return r;
}

// NONMATCHING: 99.4% operand order of the final fadds (logic verified)
float MTH_f32_PlaneDistFromBoxSize(const MTH_tt_Plane* p, const MTH_tt_Vector3* s) {
    float r = fn_80016250(s->y * p->n.y);
    r = fn_80016250(s->x * p->n.x) + r;
    return fn_80016250(s->z * p->n.z) + r;
}

void BV_AABox::GetWorldCenter(MTH_tt_Vector3& out, const MTH_tt_TrMatrix&) const {
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&out, &center);
}

void BV_AABox::ToOOBox(MTH_tt_Box& box) const {
    box.Build(&center, &ext);
}

void MTH_tt_Box::Build(const MTH_tt_Vector3* c, const MTH_tt_Vector3* h) {
    register MTH_tt_Vector3* _d = &center;
    register const MTH_tt_Vector3* _s = c;
    asm {
        psq_l f1, 0(_s), 0, 0
        psq_l f0, 8(_s), 1, 0
        psq_st f1, 0(_d), 0, 0
        psq_st f0, 8(_d), 1, 0
    }
    fn_80010CE0(&mn, c, h);
    MTH_Vec3Add(&mx, c, h);
}

extern "C" const char* fn_800162DC() {
    return "AABox";
}

float BV_AABox::f32_GetVolume() const {
    float v = ext.x * ext.y;
    return 8.0f * (ext.z * v);
}

bool BV_AABox::b_ComputeAlmostSphere() const {
    float a = fn_80016250(1.0f - ext.y / (1e-7f + ext.x));
    float b = fn_80016250(1.0f - ext.z / (1e-7f + ext.x));
    bool r = false;
    if (a < 0.2f) {
        if (b < 0.2f) r = true;
    }
    return r;
}

extern "C" void fn_800163A0() {
}

unsigned long BV_AABox::u32_Load(char* p) {
    unsigned long cursor = (unsigned long)p;
    cursor += u32_Load__17BV_BoundingVolumeFPc(this, p);
    fn_8002CCDC(&cursor, 2, 0, 0);
    center.x = fn_8002CE54(&cursor, 2, 0);
    center.y = fn_8002CE54(&cursor, 2, 0);
    center.z = fn_8002CE54(&cursor, 2, 0);
    ext.x = fn_8002CE54(&cursor, 2, 0);
    ext.y = fn_8002CE54(&cursor, 2, 0);
    ext.z = fn_8002CE54(&cursor, 2, 0);
    return cursor - (unsigned long)p;
}

bool BV_AABox::b_Intersect(const MTH_tt_TrMatrix&, const MTH_tt_Box& box) const {
    MTH_tt_Box tmp;
    ((const BV_Virt*)this)->ToOOBox(tmp);
    if (tmp.mx.x < box.mn.x || tmp.mn.x > box.mx.x) return false;
    if (tmp.mx.y < box.mn.y || tmp.mn.y > box.mx.y) return false;
    if (tmp.mx.z < box.mn.z || tmp.mn.z > box.mx.z) return false;
    return true;
}

bool BV_AABox::b_Intersect(const MTH_tt_TrMatrix&, const MTH_tt_Sphere& s) const {
    MTH_tt_Box tmp;
    ((const BV_Virt*)this)->ToOOBox(tmp);
    float d = 0.0f;
    float t = tmp.mn.x - s.center.x;
    if (t > 0.0f) d = t * t;
    t = tmp.mn.y - s.center.y;
    if (t > 0.0f) d += t * t;
    t = tmp.mn.z - s.center.z;
    if (t > 0.0f) d += t * t;
    t = s.center.x - tmp.mx.x;
    if (t > 0.0f) d = t * t;
    t = s.center.y - tmp.mx.y;
    if (t > 0.0f) d += t * t;
    t = s.center.z - tmp.mx.z;
    if (t > 0.0f) d += t * t;
    return d < s.radius * s.radius;
}

// Defined after its callers (MTH_f32_PlaneDistFromBoxSize, b_ComputeAlmostSphere) so they keep the out-of-line call.
extern "C" float fn_80016250(float f) {
    register float r = f;
    asm {
        fabs r, r
    }
    return r;
}
