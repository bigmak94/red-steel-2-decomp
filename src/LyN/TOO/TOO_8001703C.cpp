// TOO (tools) BV_Infinite pool and the BV_Infinite bounding-volume methods at 0x8001703C-0x80017458.
// Pool root (lbl_8054DB40 -> BVI_PoolRoot): page pointer array, count, capacity, items per page, page align.
// Page (PoolHeader): free-list head index, capacity, used count, items base; items are 16-byte entries
// whose first word is the next free index (-1 = end).
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;
struct MTH_tt_Plane;
struct MTH_tt_Box;
struct BV_OOBox;
struct MTH_tt_HVecBox;

struct BV_Sphere { char pad[0x10]; MTH_tt_Vector3 center; float radius; };   // center 0x10, radius 0x1c
struct BV_BoundingVolume {
    void AfterBuild();
    unsigned long u32_Load(char* p);
};
struct BV_Infinite : BV_BoundingVolume {
    unsigned long u32_Load(char* p);
    const char* str_GetName() const;
    void GetDistFromPlane(const MTH_tt_TrMatrix&, const MTH_tt_Plane&, float&, float&) const;
    void GetDistFromAABox(const MTH_tt_TrMatrix&, const MTH_tt_Vector3&, const MTH_tt_Vector3&, float&, float&) const;
    void GetDistFromOOBox(const MTH_tt_TrMatrix&, const MTH_tt_Matrix44&, const MTH_tt_Vector3&, float&, float&) const;
    void GetDistFromConvex(const MTH_tt_TrMatrix&, unsigned long, const MTH_tt_Plane*, unsigned long,
                           const MTH_tt_Vector3*, float&, float&) const;
    void ToAASphere(const MTH_tt_TrMatrix&, BV_Sphere&) const;
};

template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;     // 0x00
        unsigned long capacity;     // 0x04
        unsigned long used;         // 0x08
        char* items;                // 0x0C
        T* po_AllocItem();
    };
};

struct BVI_PoolRoot {
    TOOdynpool<BV_Infinite>::PoolHeader** pages;   // 0x00 page pointers (fn_80040610 array)
    unsigned long count;                           // 0x04 pages in use
    unsigned long capacity;                        // 0x08 size of pages[]
    unsigned long perPage;                         // 0x0C items per page
    unsigned long align;                           // 0x10 page alignment
};

extern char lbl_804A807C[0x480];                   // TOO heap manager table (0x2C-byte records)
extern void* lbl_8054DB40;                         // pointer to the BV_Infinite pool root
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, long flag);
extern "C" void* fn_80040610(void* heap, void* ptr, unsigned long size, long flag);
extern "C" unsigned long fn_8002CCDC(unsigned long* cursor, long kind, long flags, long pad);
extern "C" void fn_8001594C(void* v);              // zero a vector
extern "C" void __ct__11BV_InfiniteFv(void* self);

extern "C" long fn_8001707C(BVI_PoolRoot* p, unsigned long cap);

extern "C" void fn_8001703C(BVI_PoolRoot* p, unsigned long n) {
    if (n > p->capacity) fn_8001707C(p, n);
    p->count = n;
}

extern "C" long fn_8001707C(BVI_PoolRoot* p, unsigned long cap) {
    if (cap != p->capacity) {
        if (p->count > cap) p->count = cap;
        void** np = (void**)fn_80040610(lbl_804A807C, p->pages, cap * 4, 0x10);
        if (cap != 0 && np == 0) return 0;
        p->pages = (TOOdynpool<BV_Infinite>::PoolHeader**)np;
        p->capacity = cap;
    }
    return 1;
}

// The pool allocation is an inlined helper in the original (its early return from the page scan becomes the
// "beq next; b end" pair): scan the pages, else grow the page table and add a page, then construct the item.
// po_AllocItem is defined after this function, so it stays an out-of-line call.
// Logic fix: the page-header padding is `pad != 0 ? align - pad : 0` (it was inverted).
inline __attribute__((always_inline)) BV_Infinite* BVI_PoolAlloc() {
    BVI_PoolRoot* root = (BVI_PoolRoot*)lbl_8054DB40;
    BV_Infinite* obj;
    unsigned long hdr;
    unsigned long total;
    unsigned long i;
    unsigned long pad;
    unsigned long extra;
    unsigned long align;
    TOOdynpool<BV_Infinite>::PoolHeader* page;
    for (i = 0; i < root->count; i++) {
        obj = (BV_Infinite*)root->pages[i]->po_AllocItem();
        if (obj) return obj;
    }
    align = root->align;
    pad = 0x10 % align;
    extra = (pad != 0) ? (align - pad) : 0;
    hdr = extra + 0x10;
    total = hdr + root->perPage * 16;
    {
        unsigned long* tab = fn_802CC540(0);
        char* base = lbl_804A807C;
        unsigned long heapIdx = tab ? tab[*(unsigned long*)(base + 0x388)] : 0;
        unsigned long flag = *(unsigned long*)(base + heapIdx * 0x2C + 0x3C);
        page = (TOOdynpool<BV_Infinite>::PoolHeader*)fn_800401B0(base, total, align, flag);
    }
    if (page) {
        unsigned long perPage;
        unsigned long k;
        char* items;
        char* it;
        perPage = root->perPage;
        page->freeHead = 0;
        page->capacity = perPage;
        page->used = 0;
        items = (char*)page + hdr;
        if (items != 0) page->items = items;
        else page->items = (char*)page + 0x10;
        it = page->items;
        for (k = 0; k < perPage - 1; k++) {
            *(unsigned long*)it = k + 1;
            it += 16;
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
            ok = fn_8001707C(root, n);
        } else {
            ok = 1;
        }
        if (ok) {
            root->pages[root->count] = page;
            fn_8001703C(root, root->count + 1);
        }
        {
            unsigned long last = root->count - 1;
            obj = (BV_Infinite*)root->pages[last]->po_AllocItem();
        }
    }
    return obj;
}

// NONMATCHING: 98.4% only the scheduling of the `addi r3,lbl_804A807C@l` before the heap-owner lookup differs
extern "C" void fn_80017100() {
    BV_Infinite* obj = BVI_PoolAlloc();
    if (obj) __ct__11BV_InfiniteFv(obj);
}

// Free-list allocation inside one page: pop the head entry (16 bytes), its first word is the next index.
template <class T> T* TOOdynpool<T>::PoolHeader::po_AllocItem() {
    unsigned long idx = freeHead;
    if (idx == 0xFFFFFFFF) return 0;
    char* e = items + idx * 16;
    unsigned long next = *(unsigned long*)e;
    freeHead = next;
    used = used + 1;
    return (T*)e;
}

extern "C" void fn_80017330(void* self) {
    ((BV_BoundingVolume*)self)->AfterBuild();
}

extern "C" long fn_80017334(void*) {
    return 1;
}

extern "C" void fn_8001733C(void*, MTH_tt_Vector3* out, const void*) {
    fn_8001594C(out);
}

const char* BV_Infinite::str_GetName() const {
    return "Infinite";
}

extern "C" float fn_80017350(void*) {
    return 3.4028220e38f;
}

extern "C" long fn_80017358(void*) {
    return 0;
}

extern "C" void fn_80017360(void*) {
}

unsigned long BV_Infinite::u32_Load(char* p) {
    unsigned long cur = (unsigned long)p;
    cur += BV_BoundingVolume::u32_Load(p);
    fn_8002CCDC(&cur, 2, 0, 0);
    return cur - (unsigned long)p;
}

extern "C" long fn_800173BC(void*, const void*, const void*) {
    return 1;
}

extern "C" long fn_800173C4(void*, const void*, const void*) {
    return 1;
}

extern "C" long fn_800173CC(void*, const void*, const void*) {
    return 1;
}

void BV_Infinite::GetDistFromPlane(const MTH_tt_TrMatrix&, const MTH_tt_Plane&, float& minD, float& maxD) const {
    minD = 3.4028220e38f;
    maxD = -3.4028220e38f;
}

void BV_Infinite::GetDistFromAABox(const MTH_tt_TrMatrix&, const MTH_tt_Vector3&, const MTH_tt_Vector3&,
                                   float& minD, float& maxD) const {
    minD = 3.4028220e38f;
    maxD = -3.4028220e38f;
}

void BV_Infinite::GetDistFromOOBox(const MTH_tt_TrMatrix&, const MTH_tt_Matrix44&, const MTH_tt_Vector3&,
                                   float& minD, float& maxD) const {
    minD = 3.4028220e38f;
    maxD = -3.4028220e38f;
}

void BV_Infinite::GetDistFromConvex(const MTH_tt_TrMatrix&, unsigned long, const MTH_tt_Plane*, unsigned long,
                                    const MTH_tt_Vector3*, float& minD, float& maxD) const {
    minD = 3.4028220e38f;
    maxD = -3.4028220e38f;
}

void BV_Infinite::ToAASphere(const MTH_tt_TrMatrix&, BV_Sphere& s) const {
    fn_8001594C(&s.center);
    s.radius = 3.4028220e38f;
}
