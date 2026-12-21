// GOM_fur (apply, destroy, deleting dtor, buffer ctor), K3D_lod (LOD set of six geometries: ctor, dtor, destroy,
// reinit, dispatch helpers, duplicate, buffer load, LOD selection, render) and the K3D_MeshList constructor at
// 0x8025C6F0-0x8025D470. Packet D0256.
// K3D_lod layout: vptr 0x00 (K3D_visual base), 0x08 byte (= 2), 0x0C vertex format flags, 0x14 BV, 0x20 current
//   LOD index (byte), 0x24 six LOD distance thresholds (float), 0x3C six geometric pointers. Size 0x54.
// K3D_MeshList: K3D_visual base, 0x08 byte (= 5), 0x14 BV, 0x20-0x38 counters (0x38 = 1), 0x40 byte (= 1).
// GOM_fur: vptr 0x00, geometry 0x0C, floats 0x10-0x20, 0x24 word, 0x28 word. Size 0x2C.
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

struct K3D_VisualInstance;
struct K3D_material;
struct BIG_S;
struct LOA_tt_Ref;
struct MTH_tt_TrMatrix;
struct BV_AABox;
class BV_BoundingVolume;
class K3D_Camera;

extern char lbl_804A807C[0x480];                 // K3D heap
extern char* lbl_8054E178;                        // K3D root (char view, offsets from the asm)
extern K3D_Camera* lbl_8054E194;                 // the current camera
extern float lbl_8054F060;                       // 0.0f
extern float lbl_8054F078;                       // 1.0f
extern char __vt__7GOM_fur[];
extern char __vt__10K3D_visual[];
extern char __vt__7K3D_lod[];
extern char __vt__12K3D_MeshList[];

#define R_F32(off) (*(float*)(lbl_8054E178 + (off)))
#define R_U32(off) (*(unsigned long*)(lbl_8054E178 + (off)))
// The BV pointer of a K3D_geometric (offset 0x14).
inline BV_BoundingVolume*& GeomBV(void* g) { return *(BV_BoundingVolume**)((char*)g + 0x14); }

extern "C" void* fn_80076B78(unsigned long size);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" int fn_80031E0C();
extern "C" void fn_80264408(void* self);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void fn_80083024(const char* fmt, ...);
extern "C" unsigned long fn_802A61DC(float f);                    // float -> unsigned (__cvt_fp2unsigned)
extern "C" unsigned long fn_8002C964(unsigned long** cursor, long kind, long flags);
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, long a, long b, long c);
extern "C" float fn_8002CE54(unsigned long** cur, long a, long b);
extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(), void* a, long b);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long flag);
extern "C" long fn_80015C88(void* pool, unsigned long n);
extern "C" void __ct__3GOMFv(void* self);
extern "C" void __dt__3GOMFv(void* self, long flags);
extern "C" void __ct__10K3D_visualFv(void* p);
extern "C" void __dt__10K3D_visualFv(void* p, short del);
extern "C" void* __ct__7GOM_furFv(void* self);

// Bounding volume: one data word, then the vptr (+0x04); slot 11 (+0x34) writes the volume's centre.
class BV_BoundingVolume {
public:
    unsigned long w0;                            // 0x00
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11(MTH_tt_Vector3* out);      // +0x34
    char pad8[4];
    unsigned long refs;                          // 0x0C
    void Release();
};

class K3D_Camera {
public:
    float f32_ComputeVisibilityDistance(MTH_tt_Vector3* a, MTH_tt_Vector3* b, const MTH_tt_TrMatrix* m);
};

class K3D_visual {
public:
    static K3D_visual* p_Callback_LoadVisual(LOA_tt_Ref* ref);
};

// K3D_geometric: only the virtual slots the LOD set calls (slot N is at vtable offset 8 + 4*N).
class K3D_geometric {
public:
    virtual void vf0();
    virtual void vf1(K3D_VisualInstance* vi);        // +0x0C (reinit)
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned long vf6();                     // +0x20 (update vertex format)
    virtual void vf7();                              // +0x24 (destroy)
    virtual void vf8();
    virtual void vf9(K3D_VisualInstance* vi, unsigned long add);   // +0x2C (use it)
    virtual void vf10();
    virtual void vf11(K3D_material* m);              // +0x34 (reference a material)
    virtual void vf12();                             // +0x38 (clean geometric data)
    virtual unsigned long vf13(unsigned long age);   // +0x3C (clean if old)
    virtual void vf14();
    virtual void vf15();
    virtual void vf16(K3D_VisualInstance* vi);       // +0x48 (render)
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual unsigned long vf21();                    // +0x5C (element count)
    virtual void* vf22(unsigned long i);             // +0x60 (element)
    virtual K3D_geometric* vf23();                   // +0x64 (duplicate)
};

// Slot 0 (+0x08) of every K3D / GOM object is its deleting destructor.
class K3D_Deletable {
public:
    virtual void vdel(long flags);
};

// Six-word block copied as a struct (inline pair loop in the target).
struct Arr6 { unsigned long w[6]; };

// TOO pool (BV_AABox items), as in TOO_80015C48.cpp.
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long capacity;   // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
        inline PoolHeader(T* buf, unsigned long cnt);       // builds the free list 0, 1, .., cnt-1, -1
        static void* operator new(unsigned long, void* p) { return p; }
    };
    PoolHeader** pages;       // 0x00
    unsigned long count;      // 0x04
    unsigned long capacity;   // 0x08
    unsigned long perPage;    // 0x0C
    unsigned long align;      // 0x10
    inline T* po_Alloc();     // operator new of the pooled class
};
typedef TOOdynpool<BV_AABox>::PoolHeader BVA_Page;
typedef TOOdynpool<BV_AABox> BVA_PoolRoot;
extern BVA_PoolRoot* lbl_8054DB38;

// ---------------------------------------------------------------------------------------------
// GOM_fur (the members below are the ones this file defines; see math_8025B5E4.cpp for the rest)
// ---------------------------------------------------------------------------------------------
class GOM_fur {
public:
    void** vt;                                   // 0x00
    unsigned long f4;                            // 0x04
    char pad8[4];
    K3D_geometric* geom;                         // 0x0C
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    unsigned long f24;
    unsigned long f28;

    void Apply();
    void Destroy();
    GOM_fur* po_CreateFromBuffer(unsigned long** cur) const;
};

// Unnamed, empty in the target.
extern "C" void fn_8025C830() {
}

// NONMATCHING: 99.3% register numbering only (the fdivs result is in f4, target f5), logic matches
void GOM_fur::Apply() {
    f24 = 0;
    R_U32(0x56C) = 0;
    float s = 1.0f;                              // f2: 1 - t when the distance is inside the range
    float hi = f14;                              // kept in f31 across the calls
    if (f10 != 0.0f && hi != f10) {
        MTH_tt_Vector3 vC;
        MTH_tt_Vector3 vB;
        MTH_tt_Vector3 vA;
        char* cur = *(char**)(lbl_8054E178 + 0x42c);
        (*(BV_BoundingVolume**)(cur + 0x14))->vf11(&vA);
        float d = lbl_8054E194->f32_ComputeVisibilityDistance(
            &vB, &vC, (const MTH_tt_TrMatrix*)(*(char**)(lbl_8054E178 + 0x430) + 0x28));
        float x = (d - f10) / (hi - f10);
        double yd = __fsel(x, x, 0.0);
        float y = (float)yd;
        float t = (float)__fsel(1.0f - y, y, 1.0);
        s = 1.0f - t;
        if (s == 0.0f) {
            return;
        }
    }
    f24 = fn_802A61DC((float)f28 * s);
    if (f24 == 0) {
        f24 = 1;
    }
    R_U32(0x56C) = f24;
    R_F32(0x570) = f18 / 100.0f;
}

void GOM_fur::Destroy() {
    if (this != 0) {
        ((K3D_Deletable*)this)->vdel(1);
    }
}

// Deleting dtor: base dtor, then the heap free when the flag is positive.
extern "C" GOM_fur* __dt__7GOM_furFv(GOM_fur* self, short flags) {
    if (self != 0) {
        __dt__3GOMFv(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

GOM_fur* GOM_fur::po_CreateFromBuffer(unsigned long** cur) const {
    GOM_fur* n = (GOM_fur*)fn_80076B78(0x2C);
    if (n != 0) {
        n = (GOM_fur*)__ct__7GOM_furFv(n);
    }
    fn_8002CCDC(cur, 2, 0, 0);
    n->f4 = fn_8002CCDC(cur, 2, 0, 0);
    n->f28 = fn_8002CCDC(cur, 2, 0, 0);
    n->f18 = fn_8002CE54(cur, 2, 0);
    n->f1c = fn_8002CE54(cur, 2, 0);
    n->f20 = fn_8002CE54(cur, 2, 0);
    n->f10 = fn_8002CE54(cur, 2, 0);
    n->f14 = fn_8002CE54(cur, 2, 0);
    return n;
}

extern "C" long fn_8025C9A0(void* self) {
    return 10;
}

// ---------------------------------------------------------------------------------------------
// K3D_lod
// ---------------------------------------------------------------------------------------------
class K3D_lod {
public:
    void** vt;                                   // 0x00
    unsigned long f04;                           // 0x04
    unsigned char b08;                           // 0x08 (= 2)
    unsigned char b09;                           // 0x09
    unsigned short h0a;                          // 0x0A
    unsigned long vfmt;                          // 0x0C vertex format flags
    unsigned long f10;                           // 0x10
    BV_BoundingVolume* bv;                       // 0x14
    unsigned long f18;                           // 0x18
    unsigned long f1c;                           // 0x1C
    unsigned char cur;                           // 0x20 current LOD index
    char pad21[3];
    float thr[6];                                // 0x24 LOD distance thresholds
    K3D_geometric* geom[6];                      // 0x3C one geometric per LOD

    void Destroy();
    void Reinit(K3D_VisualInstance* vi);
    void UseIt(K3D_VisualInstance* vi, unsigned long add);
    unsigned long UpdateVertexFormat();
    K3D_geometric* GetGeometric(long i);
    K3D_geometric* GetCurGeometric(K3D_VisualInstance* vi);
    unsigned long u32_GetElementCount() const;
    void* pt_GetElement(unsigned long i);
    void CleanGeometricData();
    unsigned long CleanIfOld(unsigned long age);
    K3D_lod* po_DuplicateGeometry() const;
    unsigned long* pu32_LoadFromBuffer(unsigned long* buf);
    void AfterLoading(BIG_S* b);
    long b_RefMaterial(K3D_material* m);
    void ApplyLod(K3D_VisualInstance* vi);
    void Render(K3D_VisualInstance* vi);
};

extern "C" K3D_lod* __ct__7K3D_lodFv(K3D_lod* self) {
    __ct__10K3D_visualFv(self);
    self->vt = (void**)__vt__7K3D_lod;
    self->b08 = 2;
    self->cur = 0;
    memset(&self->thr, 0, 0x18);
    memset(&self->geom, 0, 0x18);
    return self;
}

extern "C" void* __dt__7K3D_lodFv(K3D_lod* self, short flags) {
    if (self != 0) {
        __dt__10K3D_visualFv(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

void K3D_lod::Destroy() {
    if (fn_80031E0C()) {
        for (unsigned long i = 0; i < 6; i++) {
            if (geom[i] != 0) {
                geom[i]->vf7();
            }
        }
        if (bv != 0) {
            bv->Release();
            bv = 0;
        }
        if (this != 0) {
            ((K3D_Deletable*)this)->vdel(1);
        }
    }
}

void K3D_lod::Reinit(K3D_VisualInstance* vi) {
    fn_80264408(this);
    cur = 0;
    for (unsigned long i = 0; i < 6; i++) {
        if (geom[i] != 0) {
            geom[i]->vf1(vi);
        }
    }
    if (bv != 0) {
        bv->Release();
    }
    for (unsigned long i = 0; i < 6; i++) {
        if (geom[i] != 0) {
            bv = GeomBV(geom[i]);
            bv->refs++;
            break;
        }
    }
}

void K3D_lod::UseIt(K3D_VisualInstance* vi, unsigned long add) {
    for (unsigned long i = 0; i < 6; i++) {
        if (geom[i] != 0) {
            geom[i]->vf9(vi, add);
        }
    }
}

unsigned long K3D_lod::UpdateVertexFormat() {
    vfmt = 0;
    for (unsigned long i = 0; i < 6; i++) {
        if (geom[i] != 0) {
            vfmt |= geom[i]->vf6();
        }
    }
    return vfmt;
}

K3D_geometric* K3D_lod::GetGeometric(long i) {
    if ((unsigned long)i <= 5) {
        return geom[i];
    }
    return 0;
}

K3D_geometric* K3D_lod::GetCurGeometric(K3D_VisualInstance* vi) {
    return geom[*(unsigned char*)((char*)vi + 0xcc)];
}

unsigned long K3D_lod::u32_GetElementCount() const {
    return geom[cur]->vf21();
}

void* K3D_lod::pt_GetElement(unsigned long i) {
    return geom[cur]->vf22(i);
}

void K3D_lod::CleanGeometricData() {
    for (unsigned long i = 0; i < 6; i++) {
        if (geom[i] != 0) {
            geom[i]->vf12();
        }
    }
}

unsigned long K3D_lod::CleanIfOld(unsigned long age) {
    unsigned long acc = 0;
    for (unsigned long i = 0; i < 6; i++) {
        if (geom[i] != 0) {
            acc |= geom[i]->vf13(age);
        }
    }
    return acc;
}

K3D_lod* K3D_lod::po_DuplicateGeometry() const {
    K3D_lod* d = (K3D_lod*)fn_80076B78(0x54);
    if (d != 0) {
        d->vt = (void**)__vt__10K3D_visual;
        d->f04 = f04;
        d->b08 = b08;
        d->b09 = b09;
        d->h0a = h0a;
        d->vfmt = vfmt;
        d->f10 = f10;
        d->bv = bv;
        d->f18 = f18;
        d->f1c = f1c;
        d->vt = (void**)__vt__7K3D_lod;
        d->cur = cur;
        *(Arr6*)d->thr = *(const Arr6*)thr;
        *(Arr6*)d->geom = *(const Arr6*)geom;
    }
    for (unsigned long i = 0; i < 6; i++) {
        if (geom[i] != 0) {
            d->geom[i] = geom[i]->vf23();
        }
    }
    return d;
}

unsigned long* K3D_lod::pu32_LoadFromBuffer(unsigned long* buf) {
    unsigned long* cur_ = buf;
    unsigned char v = (unsigned char)fn_8002C964(&cur_, 2, 0);
    if (v < 1) {
        fn_8006D598("[K3D]WAR1004: Can't load lod $k%x. Version is too old\n");
        return cur_;
    }
    if (v > 1) {
        fn_80083024("[K3D]FAT0012: Can't load LOD $k%x, too recent for this LyN version (data version : %d, max supported : %d). \n",
                    0, (unsigned long)v, 1);
        return 0;
    }
    for (unsigned char i = 0; i < 6; i++) {
        thr[i] = fn_8002CE54(&cur_, 2, 0);
        unsigned long n = fn_8002CCDC(&cur_, 2, 0, 0);
        if (n != 0) {
            fn_800312A4(n, &geom[i], (void (*)())K3D_visual::p_Callback_LoadVisual, 0, 0);
        } else {
            geom[i] = 0;
        }
    }
    return cur_;
}

void K3D_lod::AfterLoading(BIG_S* b) {
    if (bv != 0) {
        bv->Release();
    }
    bv = 0;
    if (geom[0] != 0) {
        bv = GeomBV(geom[0]);
        bv->refs++;
    }
}

long K3D_lod::b_RefMaterial(K3D_material* m) {
    for (unsigned long i = 0; i < 6; i++) {
        if (geom[i] != 0) {
            geom[i]->vf11(m);
        }
    }
    return 1;
}

void K3D_lod::ApplyLod(K3D_VisualInstance* vi) {
    cur = 0;
    if ((*(unsigned long*)((char*)vi + 0xc4) & 0x00100000) == 0 &&
        *(unsigned long*)(lbl_8054E178 + 0x1abc4) == 0) {
        MTH_tt_Vector3 vC;
        MTH_tt_Vector3 vB;
        MTH_tt_Vector3 vA;
        bv->vf11(&vA);
        float d = lbl_8054E194->f32_ComputeVisibilityDistance(
            &vB, &vC, (const MTH_tt_TrMatrix*)((char*)vi + 0x28));
        while (cur < 5) {
            if (geom[cur + 1] == 0) {
                break;
            }
            if (thr[cur + 1] >= d) {
                break;
            }
            cur++;
        }
        if ((*(unsigned long*)(lbl_8054E178 + 0x41c) & 0x00100000) != 0) {
            if (geom[cur + 1] != 0) {
                cur = (unsigned char)(++cur);        // re-reads and truncates, like the target
            }
        }
    }
    *(unsigned char*)((char*)vi + 0xcc) = cur;
    *(K3D_geometric**)((char*)vi + 0xbc) = geom[cur];
}

void K3D_lod::Render(K3D_VisualInstance* vi) {
    K3D_geometric* g = geom[*(unsigned char*)((char*)vi + 0xcc)];
    if (g == 0) {
        return;
    }
    g->vf16(vi);
}

// ---------------------------------------------------------------------------------------------
// K3D_MeshList constructor: takes a BV_AABox from the first pool page with a free item, or opens a new page.
// ---------------------------------------------------------------------------------------------
class K3D_MeshList {
public:
    void** vt;                                   // 0x00
    unsigned long f04;                           // 0x04
    unsigned char b08;                           // 0x08 (= 5)
    char pad09[0x7];
    unsigned long f10;                           // 0x10
    BV_BoundingVolume* bv;                       // 0x14
    char pad18[0x8];
    unsigned long f20;
    unsigned long f24;
    unsigned long f28;
    unsigned long f2c;
    unsigned long f30;
    unsigned long f34;
    unsigned long f38;                           // = 1
    unsigned long f3c;
    unsigned char b40;                           // = 1
    K3D_MeshList();
};

// BV_AABox::operator new = TOOdynpool<BV_AABox>::po_Alloc: an item from the first page with a free one, otherwise a
// new page (header padded to the pool alignment + perPage items) on the K3D heap, its PoolHeader constructed in place
// and appended to the page vector. The original nests inline functions (heap wrapper, PoolHeader constructor in
// po_Alloc, po_Alloc in operator new); CodeWarrior inlines nested functions with branches/loops only inside an
// always_inline region, which covers the helpers and the K3D_MeshList constructor below. This nested form gives the
// original registers of `this` and the page-scan offset (the hand-expanded form cannot); same form as ComputeBV in
// math_80250F54.cpp. Locals are declared up front in the order the allocator needs.
#pragma push
#pragma always_inline on
inline void* K3D_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    return fn_800401B0(heap, size, align, *(unsigned long*)((char*)fn_80007368(heap) + 0x24));
}
template <> inline TOOdynpool<BV_AABox>::PoolHeader::PoolHeader(BV_AABox* buf, unsigned long cnt) {
    unsigned long k;
    char* it;
    freeHead = 0;
    capacity = cnt;
    used = 0;
    if (buf != 0) {
        items = (char*)buf;
    } else {
        items = (char*)(this + 1);
    }
    it = items;
    for (k = 0; k < cnt - 1; k++) {
        *(unsigned long*)it = k + 1;
        it += 0x28;
    }
    *(long*)it = -1;
}
template <> inline BV_AABox* TOOdynpool<BV_AABox>::po_Alloc() {
    unsigned long al;
    unsigned long hdr;
    unsigned long c;
    unsigned long i;
    void* page;
    unsigned long size;
    unsigned long rem;
    PoolHeader* ph;
    unsigned long last;
    for (i = 0; i < count; i++) {
        BV_AABox* p = pages[i]->po_AllocItem();
        if (p != 0) {
            return p;
        }
    }
    al = align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + perPage * 0x28;
    page = K3D_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) PoolHeader((BV_AABox*)((char*)page + hdr), perPage);
    long ok;
    if (pages == 0 || count == capacity) {
        unsigned long want = (capacity * 3) / 2 + 4;
        if (want > capacity * 2) {
            want = capacity * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_80015C88(this, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pages[count] = ph;
        c = count + 1;
        if (c > capacity) {
            fn_80015C88(this, c);
        }
        count = c;
    }
    last = count - 1;
    return pages[last]->po_AllocItem();
}
// BV_AABox comes from its TOOdynpool (class operator new = the inlined pool allocation above).
struct BV_AABox {
    BV_AABox();
    static inline void* operator new(unsigned long) {
        return lbl_8054DB38->po_Alloc();
    }
};

// NONMATCHING: 99.6% only the scratch registers of the PoolHeader constructor's arguments differ (perPage r4 / items r5,
// target r5 / r4), as in ComputeBV (math_80250F54.cpp). Logic verified.
K3D_MeshList::K3D_MeshList() {
    __ct__10K3D_visualFv(this);
    vt = (void**)__vt__12K3D_MeshList;
    f20 = 0;
    f24 = 0;
    f28 = 0;
    f2c = 0;
    f30 = 0;
    f34 = 0;
    f38 = 1;
    f3c = 0;
    b40 = 1;
    b08 = 5;

    bv = (BV_BoundingVolume*)new BV_AABox;
}
#pragma pop
