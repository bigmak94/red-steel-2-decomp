// K3D visual / graphic instance / symmetry / light instance functions (main.dol 0x802643B8-0x80265660).
#include "LyN/lyn.h"

// MTH_tt_TrMatrix: matrix at 0x00 (applied), source matrix at 0x40, flags at 0x8C (bit 0 = not identity).
struct MTH_tt_TrMatrix { MTH_tt_Matrix44 m; MTH_tt_Matrix44 src; char pad[0xC]; unsigned long flags; };
struct MTH_tt_Box { char pad[0x20]; };
struct K3D_material;
struct K3D_geometric_tt_SortingPlane_;
struct LOA_tt_Ref;
struct K3D_GraphicInstance;
struct K3D_VisualInstance;
struct K3D_LightInstance;
struct BV_BoundingVolume;

extern char lbl_804A807C[0x480];                 // K3D heap
struct MEM_Sub_ { void* owner; char pad[0x28]; }; // per-thread sub-heap records (0x2C) at heap+0x3C, index table via fn_802CC540
extern MTH_tt_TrMatrix gt_TrSymMatrix;
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_802A5A10(void* p);
extern "C" float fn_80016250(float x);
extern "C" void MTH_Matrix44Mul33__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(void*, const void*, const void*);
extern "C" void MTH_TrMatrixMul__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(void*, const void*, const void*);

// K3D state object (lbl_8054E178). Symmetry-instance TOOvector at +0x1ABB0 (data, count, max), used index at +0x1ABBC.
struct K3D_Root_ {
    char pad0[0x218];
    float f218;
    char pad1[0xC];
    float f228;
    char pad2[0xC];
    float f238;
    char pad3[0xC];
    float f248;
};
extern K3D_Root_* lbl_8054E178;

struct K3D_Scene {
    void RegisterInstanceVisibility(K3D_GraphicInstance* inst, const unsigned short* ids, unsigned short count);
    void UpdateHierarchicalVisibility(K3D_GraphicInstance* inst);
};
struct K3D_Engine_ { char pad[0x10]; K3D_Scene* scene; };
extern K3D_Engine_* lbl_8054E090;
extern float lbl_8054E0E8[2];

// Visual set: entries (0x18 bytes each) at 0x60, count at 0x5C.
struct K3D_VisualSet_ { char pad0[0x5C]; unsigned long count; char* entries; };

// 0x802643B8: K3D_visual has the virtual deleting destructor in slot 0 (offset 8).
struct K3D_visual {
    virtual ~K3D_visual();
    virtual void fv1();
    virtual void fv2();
    virtual K3D_VisualSet_* GetSet();
    virtual void fv4();
    virtual void fv5();
    virtual void fv6();
    virtual void fv7();
    virtual void fv8();
    virtual void fv9();
    virtual void fv10();
    virtual void fv11();
    virtual void fv12();
    virtual void fv13();
    virtual void* LoadData(void* stream);
    void ApplyLod(K3D_VisualInstance* vi);
    unsigned long GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    static K3D_visual* p_Callback_LoadVisual(LOA_tt_Ref* ref);
};

struct K3D_VisualInstance {
    virtual void fv0(long flag);
    char pad0[4];
    unsigned long flags;      // +0x08
    char pad1[0xB0];
    K3D_visual* visual;       // +0xBC
    char pad2[0xC];
    unsigned char lod;        // +0xCC
};

// 0x802643B8
K3D_visual::~K3D_visual() {}

// 0x80264408 (unnamed, empty)
extern "C" void fn_80264408() {}

extern "C" unsigned long fn_8022AAD8(K3D_material* mat, unsigned long i, unsigned short idx, K3D_VisualInstance* vi);
extern "C" void fn_8022AC14(K3D_material* mat);

// 0x8026440C
unsigned long K3D_visual::GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat) {
    unsigned long mask = 0;
    K3D_VisualSet_* set = GetSet();
    char* e;
    if (mat == 0 || *(unsigned short*)((char*)mat + 2) == 0) {
        return 0x2002;
    }
    if (*(void**)((char*)mat + 0xC) != 0) {
        fn_8022AC14(mat);
    }
    for (unsigned long i = 0; i < set->count; i++) {
        e = set->entries + i * 0x18;
        unsigned long* r = (unsigned long*)fn_8022AAD8(mat, i, *(unsigned short*)(e + 4), vi);
        if (r) mask |= r[6];
        r = (unsigned long*)fn_8022AAD8(mat, i, *(unsigned short*)(e + 0x16), vi);
        if (r) mask |= r[6];
    }
    if (mask & 0x20) {
        if (vi->flags & 0x8000) {
            mask |= 0x08000000;
        }
    }
    return mask;
}

// 0x80264514
void K3D_visual::ApplyLod(K3D_VisualInstance* vi) {
    vi->visual = this;
    vi->lod = 0;
}

extern "C" unsigned long fn_8002CCDC(void* stream, long size, long a, long b);
extern "C" float fn_8002CE54(void* stream, long size, long a);
extern "C" void fn_8002DD9C(long h, void* stream, long n, long z);
extern "C" void fn_8002D720(long h, void* stream, long n, long one, long z);
extern "C" void fn_8002D9B8(long h, void* stream, long n, long one, long z);
extern "C" short fn_8002CC1C(void* stream, long size, long a);
extern "C" void* fn_8003101C(void* a, void* b, void* c, long d, long e, long f);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flag);
extern "C" void* fn_80007368(void* heap);
extern "C" void* MTH_pu8_LoadBoxFromBuffer__FP10MTH_tt_BoxPUc(MTH_tt_Box* box, void* buf);
extern "C" void MEM_M_PopExt__Fv();
extern "C" void* __ct__13K3D_geometricFv(void* self);
extern "C" void* __ct__7K3D_lodFv(void* self);
extern unsigned long lbl_8054E0D0[2];

// 0x80264524 (static member callback)
K3D_visual* K3D_visual::p_Callback_LoadVisual(LOA_tt_Ref* ref) {
    unsigned long* words = (unsigned long*)ref;
    unsigned long dummy;
    unsigned char* stream;
    stream = (unsigned char*)fn_8003101C((void*)words[0], ref, &dummy, 0, 0, -1);
    if (stream == 0) {
        return 0;
    }
    lbl_8054E0D0[0] = words[0];
    unsigned long kind = fn_8002CCDC(&stream, 2, 0, 0);
    char* heap = (char*)fn_80007368(lbl_804A807C);
    *(unsigned long*)(heap + 0x24) = 1;
    unsigned long n = *(unsigned long*)(heap + 0x20) + 1;
    *(unsigned long*)(heap + 0x20) = n;
    *(unsigned long*)(heap + n * 4) = 1;
    K3D_visual* obj;
    switch (kind) {
    case 1:
        {
            char* h2 = (char*)fn_80007368(lbl_804A807C);
            obj = (K3D_visual*)fn_800400DC(lbl_804A807C, 0xBC, *(unsigned long*)(h2 + 0x24));
            if (obj != 0) {
                obj = (K3D_visual*)__ct__13K3D_geometricFv(obj);
            }
        }
        break;
    case 2:
        {
            char* h2 = (char*)fn_80007368(lbl_804A807C);
            obj = (K3D_visual*)fn_800400DC(lbl_804A807C, 0x54, *(unsigned long*)(h2 + 0x24));
            if (obj != 0) {
                obj = (K3D_visual*)__ct__7K3D_lodFv(obj);
            }
        }
        break;
    default:
        MEM_M_PopExt__Fv();
        return 0;
    }
    MEM_M_PopExt__Fv();
    *(short*)((char*)obj + 0xA) = fn_8002CC1C(&stream, 2, 0);
    MTH_tt_Box box;
    stream = (unsigned char*)MTH_pu8_LoadBoxFromBuffer__FP10MTH_tt_BoxPUc(&box, stream);
    stream = (unsigned char*)obj->LoadData(stream);
    if (stream == 0) {
        if (obj != 0) {
            ((K3D_VisualInstance*)obj)->fv0(1);
        }
        return 0;
    }
    return obj;
}

// 0x802646C4 LoadGrpSel (K3D_geometric)
struct K3D_geometric {
    unsigned long* LoadGrpSel(unsigned long* p);
};
unsigned long* K3D_geometric::LoadGrpSel(unsigned long* p) {
    unsigned long* stream = p;
    unsigned long n = fn_8002CCDC(&stream, 2, 0, 0);
    if (n != 0) {
        for (unsigned long i = 0; i < n; i++) {
            fn_8002DD9C(0, &stream, 1, 0);
            unsigned long m = fn_8002CCDC(&stream, 2, 0, 0);
            fn_8002D720(0, &stream, 0x40, 1, 0);
            fn_8002D9B8(0, &stream, m, 1, 0);
        }
    }
    return stream;
}

// 0x80264780 (K3D_GraphicInstance constructor, symbol kept as fn_)
struct BV_Base_ { unsigned long w0; };    // BV_BoundingVolume has a data word before its vptr (vptr at +4)
struct BV_BoundingVolume : BV_Base_ {
    virtual void fv0();
    virtual void fv1();
    virtual void fv2();
    virtual void fv3();
    virtual void fv4(MTH_tt_Vector3& pos, const MTH_tt_TrMatrix* m, K3D_geometric_tt_SortingPlane_*& plane);
    void* x8;
    unsigned long refcount;   // +0x0C
    void Release();
};

struct K3D_GraphicInstance {
    virtual ~K3D_GraphicInstance();
    BV_BoundingVolume* bv;    // +0x04
    unsigned long flags;      // +0x08
    unsigned long p0C;        // +0x0C
    unsigned long p10;        // +0x10
    unsigned long p14;        // +0x14
    unsigned long p18;        // +0x18
    unsigned long visIdx;     // +0x1C
    float f20;                // +0x20
    float f24;                // +0x24
    MTH_tt_TrMatrix matrix;   // +0x28 (0x90 bytes)
    void SetBV(BV_BoundingVolume* b);
    void Preprocess(unsigned long v);
    void SetMatrix(const MTH_tt_TrMatrix& m);
    void Duplicate(const K3D_GraphicInstance& src);
    void GetSortInfo(MTH_tt_Vector3& pos, float& dist, K3D_geometric_tt_SortingPlane_*& plane) const;
    static void operator delete(void* p) { fn_802A5A10(p); }
};

extern "C" float lbl_8054F8AC;
extern "C" float lbl_8054DBAC;
extern void* __vt__19K3D_GraphicInstance[8];
extern "C" K3D_GraphicInstance* fn_80264780(K3D_GraphicInstance* self, unsigned long x) {
    self->p10 = x;
    *(void**)self = (void*)__vt__19K3D_GraphicInstance;
    self->bv = 0;
    self->p0C = 0;
    self->p14 = 0;
    self->p18 = 0;
    self->visIdx = 0;
    self->f20 = 10000.0f;
    self->flags = 0;
    memset(&self->matrix, 0, 0x90);
    self->f24 = lbl_8054DBAC;
    return self;
}

// 0x802647F8
K3D_GraphicInstance::~K3D_GraphicInstance() {
    if (visIdx != 0) {
        lbl_8054E090->scene->RegisterInstanceVisibility(this, 0, 0);
    }
    SetBV(0);
}

// 0x80264880
void K3D_GraphicInstance::SetBV(BV_BoundingVolume* b) {
    BV_BoundingVolume* old = bv;
    if (old != b) {
        if (old != 0) {
            old->Release();
        }
        bv = b;
        if (b != 0) {
            b->refcount = b->refcount + 1;
        }
    }
}

// 0x802648E0
void K3D_GraphicInstance::Duplicate(const K3D_GraphicInstance& src) {
    bv = 0;
    if (&matrix != &src.matrix) {
        memcpy(&matrix, &src.matrix, 0x90);
    }
    p0C = src.p0C;
    p10 = src.p10;
    p14 = src.p14;
    flags = src.flags;
    p18 = 0;
    visIdx = 0;
    f20 = src.f20;
}

// 0x80264970 (unnamed, empty)
extern "C" void fn_80264970(void*) {}

// 0x80264974 (the bounding volume's vptr is at +4: BV_BoundingVolume has a data word before it)
void K3D_GraphicInstance::GetSortInfo(MTH_tt_Vector3& pos, float& dist, K3D_geometric_tt_SortingPlane_*& plane) const {
    K3D_Root_* s = lbl_8054E178;
    if (bv != 0) {
        bv->fv4(pos, &matrix, plane);
    } else {
        const char* base = (const char*)this;
        pos.x = *(const float*)(base + 0xA8);
        pos.y = *(const float*)(base + 0xAC);
        pos.z = *(const float*)(base + 0xB0);
    }
    float t = s->f228 * pos.y;
    t = s->f218 * pos.x + t;
    t = s->f238 * pos.z + t;
    dist = s->f248 + t;
    plane = 0;
}

// 0x80264A2C
void K3D_GraphicInstance::Preprocess(unsigned long v) {
    p0C = v;
    unsigned long st = *(unsigned long*)((char*)lbl_8054E178 + 0x1AAB8);
    if (st > 1) {
        return;
    }
    f24 = lbl_8054E0E8[0];
}

// 0x80264A50
void K3D_GraphicInstance::SetMatrix(const MTH_tt_TrMatrix& m) {
    memcpy(&matrix, &m, 0x90);
    flags |= 0x1000;
    if (flags & 0x10000) {
        lbl_8054E090->scene->UpdateHierarchicalVisibility(this);
    }
}

// 0x80264AAC
struct K3D_SymmetryData {
    unsigned long m0;
    float f4;
    K3D_SymmetryData();
    ~K3D_SymmetryData();
    static void operator delete(void* p) { fn_802A5A10(p); }
    void InitSymmetryInstances();
    void ClearSymmetryInstances();
    void Load(unsigned long*& s);
};

// Symmetry instance list: TOOvector<K3D_VisualInstance*, unsigned long, 0> at lbl_8054E178 + 0x1ABB0.
template<class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U max;
    bool SetMaxSize(U n);
};
typedef TOOvector<K3D_VisualInstance*, unsigned long, 0> K3D_SymArr_;

inline K3D_SymArr_* K3D_SymArr() { return (K3D_SymArr_*)((char*)lbl_8054E178 + 0x1ABB0); }

extern "C" void fn_80267570(K3D_VisualInstance* vi);
extern "C" void fn_80265088(K3D_SymArr_* v, unsigned long n);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long n, void* p);
extern "C" void* __ct__18K3D_VisualInstanceFv(void* self);
// TOOdynpool of K3D_VisualInstance pages (items of 0x180 bytes): vector of pages + items per page + alignment.
struct K3D_VIPool_ { void** data; unsigned long count; unsigned long max; unsigned long perPage; unsigned long align; };
struct K3D_VIPage_ { unsigned long freeHead; unsigned long n; unsigned long used; char* items; };
extern K3D_VIPool_* lbl_8054DF60;
extern "C" void* fn_80168918(void* page);                       // PoolHeader::po_AllocItem (0x180 items)
extern "C" long fn_80168958(K3D_VIPool_* pool, unsigned long n); // page vector SetMaxSize
extern "C" unsigned long* fn_802CC540(long);
extern "C" void fn_802864F8(void* dst, const void* src);         // __as__ of the 0x24-byte block at +0x11C
extern "C" float lbl_8054F078;
extern "C" float lbl_8054F080;
extern "C" float lbl_8054F238;

// 0x80264AAC
K3D_SymmetryData::K3D_SymmetryData() {
    m0 = 0;
    f4 = 0.0f;
}

// 0x80264AC0
K3D_SymmetryData::~K3D_SymmetryData() {}

// Field layout of K3D_VisualInstance used by its (inlined) assignment operator.
struct K3D_Pair_ { unsigned long v[2]; };
struct K3D_Blk24_ { char pad[0x24]; };
struct K3D_VI_ {
    void* vptr;
    unsigned long w04, w08, w0C, w10, w14, w18, w1C;
    float f20, f24;
    MTH_tt_TrMatrix matrix;                      // +0x28
    unsigned long wB8, wBC, wC0, wC4, wC8;
    unsigned char bCC, bCD, bCE, bCF, bD0, bD1, bD2, bD3;
    unsigned short hD4, hD6;
    float fD8, fDC;
    unsigned long wE0;
    float fE4, fE8, fEC;
    unsigned long wF0, wF4, wF8;
    K3D_Pair_ pFC, p104, p10C;
    unsigned long w114;
    float f118;
    K3D_Blk24_ b11C;
    unsigned long w140;
    float f144;
    unsigned long w148, w14C, w150, w154, w158, w15C, w160, w164, w168, w16C, w170, w174, w178, w17C;
};

// inlined TOOdynpool<K3D_VisualInstance> allocation of 0x180-byte items
inline __attribute__((always_inline)) void* K3D_AllocVIItem(K3D_VIPool_* pool) {
    unsigned long align, rem, hdr, size, c;
    unsigned long i;
    for (i = 0; i < pool->count; i++) {
        void* p = fn_80168918(pool->data[i]);
        if (p != 0) {
            return p;
        }
    }
    {
        align = pool->align;
        rem = 0x10 % align;
        hdr = (rem != 0 ? align - rem : 0) + 0x10;
        size = hdr + pool->perPage * 0x180;
        unsigned long* tbl = fn_802CC540(0);
        unsigned long hi = tbl != 0 ? tbl[*(unsigned long*)(lbl_804A807C + 0x388)] : 0;
        K3D_VIPage_* page = (K3D_VIPage_*)fn_800401B0(lbl_804A807C, size, align, ((MEM_Sub_*)(lbl_804A807C + 0x3C))[hi].owner);
        if (page != 0) {
            unsigned long n = pool->perPage;
            page->freeHead = 0;
            page->n = n;
            page->used = 0;
            char* it = (char*)page + hdr;
            if (it != 0) {
                page->items = it;
            } else {
                page->items = (char*)page + 0x10;
            }
            unsigned long k;
            char* q = page->items;
            for (k = 0; k < n - 1; k++) {
                *(unsigned long*)q = k + 1;
                q += 0x180;
            }
            *(long*)q = -1;
        }
        long ok;
        if (pool->data == 0 || pool->count == pool->max) {
            unsigned long mx = pool->max;
            unsigned long nc = ((mx * 3) >> 1) + 4;
            if (nc > mx * 2) {
                nc = mx * 2;
            }
            if (nc < 4) {
                nc = 4;
            }
            ok = fn_80168958(pool, nc);
        } else {
            ok = 1;
        }
        if (ok != 0) {
            pool->data[pool->count] = page;
            c = pool->count + 1;
            if (c > pool->max) {
                fn_80168958(pool, c);
            }
            pool->count = c;
        }
        unsigned long last = pool->count - 1;
        return fn_80168918(pool->data[last]);
    }
}

// NONMATCHING: 99.8% logic verified block by block; register numbering only (the `used` index and the page-init
// loop temporaries swap r3/r4, and the target copies src before self at entry). Local declaration order, macro/
// member forms of the root accesses, an inlined copy helper and tools/autoperm.py (400 compiles) do not move it.
// 0x80264B04 (R4: K3D_SymmetryData::po_RetrieveSymmetryInstance): reuse the next cached mirror instance or
// allocate a new one from the K3D_VisualInstance pool, copy src into it and mirror its matrix through
// gt_TrSymMatrix (scaled by 2 * f4), flipping the culling flags.
extern "C" K3D_VisualInstance* fn_80264B04(K3D_SymmetryData* self, K3D_VisualInstance* src) {
    K3D_VI_* d;
    unsigned long used = *(unsigned long*)((char*)lbl_8054E178 + 0x1ABBC);
    if (used < K3D_SymArr()->count) {
        *(unsigned long*)((char*)lbl_8054E178 + 0x1ABBC) = used + 1;
        d = (K3D_VI_*)K3D_SymArr()->data[used];
    } else {
        void* item = K3D_AllocVIItem(lbl_8054DF60);
        d = (K3D_VI_*)item;
        if (item != 0) {
            d = (K3D_VI_*)__ct__18K3D_VisualInstanceFv(item);
        }
        K3D_SymArr_* v = K3D_SymArr();
        bool ok2;
        if (v->data == 0 || v->count == v->max) {
            unsigned long mx = v->max;
            unsigned long nc = ((mx * 3) >> 1) + 4;
            if (nc > mx * 2) {
                nc = mx * 2;
            }
            if (nc < 4) {
                nc = 4;
            }
            ok2 = v->SetMaxSize(nc);
        } else {
            ok2 = true;
        }
        if (ok2) {
            v->data[v->count] = (K3D_VisualInstance*)d;
            fn_80265088(v, v->count + 1);
        }
    }
    const K3D_VI_* s = (const K3D_VI_*)src;
    d->w04 = s->w04;
    d->w08 = s->w08;
    d->w0C = s->w0C;
    d->w10 = s->w10;
    d->w14 = s->w14;
    d->w18 = s->w18;
    d->w1C = s->w1C;
    d->f20 = s->f20;
    d->f24 = s->f24;
    memcpy(&d->matrix, &s->matrix, 0x90);
    d->wB8 = s->wB8;
    d->wBC = s->wBC;
    d->wC0 = s->wC0;
    d->wC4 = s->wC4;
    d->wC8 = s->wC8;
    d->bCC = s->bCC;
    d->bCD = s->bCD;
    d->bCE = s->bCE;
    d->bCF = s->bCF;
    d->bD0 = s->bD0;
    d->bD1 = s->bD1;
    d->bD2 = s->bD2;
    d->bD3 = s->bD3;
    d->hD4 = s->hD4;
    d->hD6 = s->hD6;
    d->fD8 = s->fD8;
    d->fDC = s->fDC;
    d->wE0 = s->wE0;
    d->fE4 = s->fE4;
    d->fE8 = s->fE8;
    d->fEC = s->fEC;
    d->wF0 = s->wF0;
    d->wF4 = s->wF4;
    d->wF8 = s->wF8;
    d->pFC = s->pFC;
    d->p104 = s->p104;
    d->p10C = s->p10C;
    d->w114 = s->w114;
    d->f118 = s->f118;
    fn_802864F8(&d->b11C, &s->b11C);
    d->w140 = s->w140;
    d->f144 = s->f144;
    d->w148 = s->w148;
    d->w14C = s->w14C;
    d->w150 = s->w150;
    d->w154 = s->w154;
    d->w158 = s->w158;
    d->w15C = s->w15C;
    d->w160 = s->w160;
    d->w164 = s->w164;
    d->w168 = s->w168;
    d->w16C = s->w16C;
    d->w170 = s->w170;
    d->w174 = s->w174;
    d->w178 = s->w178;
    d->w17C = s->w17C;
    *(float*)((char*)&gt_TrSymMatrix + 0x88) = 2.0f * self->f4;
    MTH_TrMatrixMul__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(&d->matrix, &s->matrix, &gt_TrSymMatrix);
    d->w14 ^= 8;
    d->wC4 ^= 8;
    return (K3D_VisualInstance*)d;
}

// 0x80265008
template<class T, class U, int N>
bool TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != max) {
        if (count > n) {
            count = n;
        }
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) {
            return false;
        }
        data = p;
        max = n;
    }
    return true;
}

// 0x80265088
extern "C" void fn_80265088(K3D_SymArr_* v, unsigned long n) {
    if (n > v->max) {
        v->SetMaxSize(n);
    }
    v->count = n;
}


// 0x802650C8
void K3D_SymmetryData::InitSymmetryInstances() {
    *(unsigned long*)((char*)lbl_8054E178 + 0x1ABBC) = 0;
    memset(&gt_TrSymMatrix, 0, 0x90);
    MTH_tt_TrMatrix* g = &gt_TrSymMatrix;
    MTH_tt_Matrix44 sym;
    MTH_tt_Matrix44* p = &sym;
    gt_TrSymMatrix.src.m[3][3] = 1.0f;
    gt_TrSymMatrix.src.m[2][2] = 1.0f;
    gt_TrSymMatrix.src.m[1][1] = 1.0f;
    gt_TrSymMatrix.src.m[0][0] = 1.0f;
    gt_TrSymMatrix.m.m[3][3] = 1.0f;
    gt_TrSymMatrix.m.m[2][2] = 1.0f;
    gt_TrSymMatrix.m.m[1][1] = 1.0f;
    gt_TrSymMatrix.m.m[0][0] = 1.0f;
    {
        register MTH_tt_Matrix44* q = p;
        register float a, b;
        register float zero = 0.0f;
        register float one = 1.0f;
        asm {
            ps_merge00 a, one, zero
            ps_merge00 b, zero, one
            psq_st a, 0x0(q), 0, 0
            psq_st zero, 0x8(q), 0, 0
            psq_st b, 0x10(q), 0, 0
            psq_st zero, 0x18(q), 0, 0
            psq_st zero, 0x20(q), 0, 0
            psq_st a, 0x28(q), 0, 0
            psq_st zero, 0x30(q), 0, 0
            psq_st b, 0x38(q), 0, 0
        }
    }
    p->m[2][2] = -1.0f;
    if (fn_80016250(p->m[0][0] - 1.0f) < 0.0001f && fn_80016250(p->m[1][1] - 1.0f) < 0.0001f &&
        fn_80016250(p->m[2][2] - 1.0f) < 0.0001f && fn_80016250(p->m[0][1]) < 0.0001f &&
        fn_80016250(p->m[0][2]) < 0.0001f && fn_80016250(p->m[1][0]) < 0.0001f &&
        fn_80016250(p->m[1][2]) < 0.0001f && fn_80016250(p->m[2][0]) < 0.0001f &&
        fn_80016250(p->m[2][1]) < 0.0001f) {
        register MTH_tt_Matrix44* d = &g->m;
        register MTH_tt_Matrix44* s = &g->src;
        register float c0, c1, c2, c3, c4, c5, c6, c7;
        asm {
            psq_l c0, 0x0(s), 0, 0
            psq_l c1, 0x8(s), 0, 0
            psq_l c2, 0x10(s), 0, 0
            psq_l c3, 0x18(s), 0, 0
            psq_l c4, 0x20(s), 0, 0
            psq_l c5, 0x28(s), 0, 0
            psq_l c6, 0x30(s), 0, 0
            psq_l c7, 0x38(s), 0, 0
            psq_st c0, 0x0(d), 0, 0
            psq_st c1, 0x8(d), 0, 0
            psq_st c2, 0x10(d), 0, 0
            psq_st c3, 0x18(d), 0, 0
            psq_st c4, 0x20(d), 0, 0
            psq_st c5, 0x28(d), 0, 0
            psq_st c6, 0x30(d), 0, 0
            psq_st c7, 0x38(d), 0, 0
        }
        g->flags &= ~1UL;
    } else {
        MTH_Matrix44Mul33__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(&g->m, p, &g->src);
        g->flags |= 1UL;
    }
}

// 0x802652AC
// The vector members are read as plain words at root + 0x1ABB0 / 0x1ABB4 (one addis + displacement each);
// going through K3D_SymArr()->member computes the base address first (addis + subi) and does not match.
#define K3D_SYM_DATA (*(K3D_VisualInstance***)((char*)lbl_8054E178 + 0x1ABB0))
#define K3D_SYM_COUNT (*(unsigned long*)((char*)lbl_8054E178 + 0x1ABB4))
void K3D_SymmetryData::ClearSymmetryInstances() {
    for (unsigned long i = 0; i < K3D_SYM_COUNT; i++) {
        fn_80267570(K3D_SYM_DATA[i]);
        if (K3D_SYM_DATA[i] != 0) {
            K3D_SYM_DATA[i]->fv0(1);
        }
    }
    fn_80265088(K3D_SymArr(), 0);
}
#undef K3D_SYM_DATA
#undef K3D_SYM_COUNT

// 0x80265340
void K3D_SymmetryData::Load(unsigned long*& s) {
    m0 = fn_8002CCDC(&s, 2, 0, 0);
    f4 = fn_8002CE54(&s, 2, 0);
}

// 0x80265398
extern void* __vt__17K3D_LightInstance[8];
extern "C" void __ct__9K3D_lightFv(void* self);
extern "C" void __dt__9K3D_lightFv(void* self, long flag);
extern "C" void __dt__19K3D_GraphicInstanceFv(void* self, long flag);
extern "C" void SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(void* self, BV_BoundingVolume* b);

extern "C" void* __ct__17K3D_LightInstanceFv(void* self) {
    fn_80264780((K3D_GraphicInstance*)self, 0x800000);
    *(void**)self = (void*)__vt__17K3D_LightInstance;
    __ct__9K3D_lightFv((char*)self + 0xB8);
    return self;
}

// 0x802653E0 (deleting destructor of K3D_LightInstance: operator delete returns the instance to its TOOdynpool
// page (0xE0-byte items, sorted free list); an emptied page is destroyed, freed and swap-removed from the page vector)
struct K3D_Block_ { unsigned long head; unsigned long cap; long used; char* base; };
struct K3D_Pool_ { K3D_Block_** list; unsigned long count; unsigned long max; };
extern K3D_Pool_* lbl_8054E0F0;
extern "C" void fn_800068C0(const char* fmt, ...);
extern const char lbl_80470750[0x2C];
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);

extern "C" void* fn_802653E0(void* self, short flag) {
    if (self != 0) {
        *(void**)self = (void*)__vt__17K3D_LightInstance;
        SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(self, 0);
        __dt__9K3D_lightFv((char*)self + 0xB8, -1);
        __dt__19K3D_GraphicInstanceFv(self, 0);
        if (flag > 0) {
            unsigned long i;
            K3D_Pool_* P = lbl_8054E0F0;
            for (i = 0; i < P->count; i++) {
                // `base` declared last, and the final store re-reads Q->base: this is what gives the target's registers
                K3D_Block_* Q;
                unsigned long idx;
                unsigned long cur;
                unsigned long prev;
                int ok;
                unsigned long head;
                char* base;
                Q = P->list[i];
                base = Q->base;
                idx = (unsigned long)((char*)self - base) / 0xE0;
                if (idx < Q->cap) {
                    head = Q->head;
                    if (head == 0xFFFFFFFF || idx < head) {
                        *(unsigned long*)(base + idx * 0xE0) = head;
                        Q->head = idx;
                    } else {
                        prev = head;
                        cur = *(unsigned long*)(base + head * 0xE0);
                        while (cur != 0xFFFFFFFF && cur < idx) {
                            prev = cur;
                            cur = *(unsigned long*)(base + cur * 0xE0);
                        }
                        *(unsigned long*)(base + prev * 0xE0) = idx;
                        *(unsigned long*)(Q->base + idx * 0xE0) = cur;
                    }
                    Q->used--;
                    ok = 1;
                } else {
                    ok = 0;
                }
                if (ok) {
                    if (Q->used == 0) {
                        unsigned long nc;
                        unsigned long k;
                        unsigned long fh;
                        K3D_Block_* X = P->list[i];
                        if (X != 0 && X->used != 0) {
                            fh = X->head;
                            for (k = 0; k < X->cap; k++) {
                                if (fh == 0xFFFFFFFF || k < fh) {
                                    ((K3D_VisualInstance*)(X->base + k * 0xE0))->fv0(-1);
                                } else {
                                    fh = *(unsigned long*)(X->base + fh * 0xE0);
                                }
                            }
                            X->head = 0;
                            X->used = 0;
                        }
                        fn_800403C4(lbl_804A807C, P->list[i]);
                        if (i != P->count - 1) {
                            memcpy(&P->list[i], &P->list[P->count - 1], 4);
                        }
                        nc = P->count - 1;
                        if (nc > P->max) {
                            if (nc != P->max) {
                                if (P->count > nc) {
                                    P->count = nc;
                                }
                                void* p = fn_80040610(lbl_804A807C, P->list, nc * 4, 0x10);
                                if (nc == 0 || p != 0) {
                                    P->list = (K3D_Block_**)p;
                                    P->max = nc;
                                }
                            }
                        }
                        P->count = nc;
                    }
                    goto done;
                }
            }
            fn_800068C0(lbl_80470750);
        }
    }
done:
    return self;
}
