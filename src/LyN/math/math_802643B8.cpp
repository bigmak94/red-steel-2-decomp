// K3D visual / graphic instance / symmetry / light instance functions (main.dol 0x802643B8-0x80265660).
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix { char pad[0x90]; };
struct MTH_tt_Box { char pad[0x20]; };
struct K3D_material;
struct K3D_geometric_tt_SortingPlane_;
struct LOA_tt_Ref;
struct K3D_GraphicInstance;
struct K3D_VisualInstance;
struct K3D_LightInstance;
struct BV_BoundingVolume;

extern char lbl_804A807C[0x480];                 // K3D heap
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

// NONMATCHING: 99% loop register allocation around the two fn_8022AAD8 calls
// 0x8026440C
unsigned long K3D_visual::GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat) {
    unsigned long mask = 0;
    K3D_VisualSet_* set = GetSet();
    if (mat == 0 || *(unsigned short*)((char*)mat + 2) == 0) {
        return 0x2002;
    }
    if (*(void**)((char*)mat + 0xC) != 0) {
        fn_8022AC14(mat);
    }
    for (unsigned long i = 0; i < set->count; i++) {
        char* e = set->entries + i * 0x18;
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

// NONMATCHING: 91% instruction selection and stack slot assignment differ (see check diff)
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
    if (kind == 1) {
        char* h2 = (char*)fn_80007368(lbl_804A807C);
        obj = (K3D_visual*)fn_800400DC(lbl_804A807C, 0xBC, *(unsigned long*)(h2 + 0x24));
        if (obj != 0) {
            obj = (K3D_visual*)__ct__13K3D_geometricFv(obj);
        }
    } else if (kind == 2) {
        char* h2 = (char*)fn_80007368(lbl_804A807C);
        obj = (K3D_visual*)fn_800400DC(lbl_804A807C, 0x54, *(unsigned long*)(h2 + 0x24));
        if (obj != 0) {
            obj = (K3D_visual*)__ct__7K3D_lodFv(obj);
        }
    } else {
        MEM_M_PopExt__Fv();
        return 0;
    }
    MEM_M_PopExt__Fv();
    *(short*)((char*)obj + 0xA) = fn_8002CC1C(&stream, 2, 0);
    MTH_tt_Box box;
    stream = (unsigned char*)MTH_pu8_LoadBoxFromBuffer__FP10MTH_tt_BoxPUc(&box, stream);
    stream = (unsigned char*)obj->LoadData(stream);
    if (stream != 0) {
        return obj;
    }
    if (obj != 0) {
        ((K3D_VisualInstance*)obj)->fv0(1);
    }
    return 0;
}

// NONMATCHING: 96% loop register allocation (stream counter kept in a register)
// 0x802646C4 LoadGrpSel (K3D_geometric)
struct K3D_geometric {
    unsigned long* LoadGrpSel(unsigned long* p);
};
unsigned long* K3D_geometric::LoadGrpSel(unsigned long* p) {
    unsigned long* stream = p;
    unsigned long n = fn_8002CCDC(&stream, 2, 0, 0);
    for (unsigned long i = 0; i < n; i++) {
        fn_8002DD9C(0, &stream, 1, 0);
        unsigned long m = fn_8002CCDC(&stream, 2, 0, 0);
        fn_8002D720(0, &stream, 0x40, 1, 0);
        fn_8002D9B8(0, &stream, m, 1, 0);
    }
    return stream;
}

// NONMATCHING: 85% field store order and register use of the vtable address (lis/addi)
// 0x80264780 (K3D_GraphicInstance constructor, symbol kept as fn_)
struct BV_BoundingVolume {
    virtual void fv0();
    virtual void fv1();
    virtual void fv2();
    virtual void fv3();
    virtual void fv4(MTH_tt_Vector3& pos, const MTH_tt_TrMatrix* m, K3D_geometric_tt_SortingPlane_*& plane);
    char pad0[4];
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
    float f = lbl_8054F8AC;
    unsigned long z = 0;
    self->p10 = x;
    *(void**)self = (void*)__vt__19K3D_GraphicInstance;
    self->bv = (BV_BoundingVolume*)z;
    self->p0C = z;
    self->p14 = z;
    self->p18 = z;
    self->visIdx = z;
    self->f20 = f;
    self->flags = z;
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

// NONMATCHING: 100% bytes differ in float operation scheduling
// 0x80264974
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

// NONMATCHING: 99% one instruction order difference in the float load
// 0x80264A2C
void K3D_GraphicInstance::Preprocess(unsigned long v) {
    p0C = v;
    unsigned long st = *(unsigned long*)((char*)lbl_8054E178 + 0x1ABB8);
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
struct K3D_Pool_;
extern K3D_Pool_* lbl_8054DF60;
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

// NONMATCHING: 10% only the reuse path (used < count) and the copy of the source fields are transcribed;
// the pool search / block growth (fn_80168918, fn_80168958, fn_802CC540, lbl_8054DF60 blocks of 0x180) is not
// reproduced, and the allocation fallback below is an approximation, not the original logic.
// 0x80264B04
extern "C" void* fn_80264B04(K3D_SymmetryData* self, const char* src) {
    K3D_SymArr_* arr = K3D_SymArr();
    char* r30 = 0;
    unsigned long used = *(unsigned long*)((char*)lbl_8054E178 + 0x1ABBC);
    if (used < arr->count) {
        *(unsigned long*)((char*)lbl_8054E178 + 0x1ABBC) = used + 1;
        r30 = (char*)arr->data[used];
    } else {
        r30 = (char*)fn_800401B0(lbl_804A807C, 0xE0, 1, 0);
        if (r30 != 0) {
            __ct__18K3D_VisualInstanceFv(r30);
        }
    }
    *(unsigned long*)(r30 + 4) = *(const unsigned long*)(src + 4);
    memcpy(r30 + 0x28, src + 0x28, 0x90);
    return r30;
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

// NONMATCHING: 31% the paired-single setup of the 4x4 temp matrix (ps_merge00 / psq_st) is not reproduced;
// the nine identity checks (fn_80016250 = fabs, eps lbl_8054F238) and the copy/multiply split follow the asm.
// 0x802650C8
void K3D_SymmetryData::InitSymmetryInstances() {
    *(unsigned long*)((char*)lbl_8054E178 + 0x1ABBC) = 0;
    memset(&gt_TrSymMatrix, 0, 0x90);
    float* g = (float*)&gt_TrSymMatrix;
    g[0] = 1.0f;
    g[5] = 1.0f;
    g[10] = 1.0f;
    g[15] = 1.0f;
    g[16] = 1.0f;
    g[21] = 1.0f;
    g[26] = 1.0f;
    g[31] = 1.0f;
    float tmp[16];
    for (int i = 0; i < 16; i++) {
        tmp[i] = 0.0f;
    }
    tmp[0] = 1.0f;
    tmp[5] = 1.0f;
    tmp[10] = lbl_8054F080;
    tmp[15] = 1.0f;
    const float eps = lbl_8054F238;
    if (fn_80016250(tmp[0] - lbl_8054F078) >= eps) goto multiply;
    if (fn_80016250(tmp[5] - lbl_8054F078) >= eps) goto multiply;
    if (fn_80016250(tmp[10] - lbl_8054F078) >= eps) goto multiply;
    if (fn_80016250(tmp[1]) >= eps) goto multiply;
    if (fn_80016250(tmp[2]) >= eps) goto multiply;
    if (fn_80016250(tmp[4]) >= eps) goto multiply;
    if (fn_80016250(tmp[6]) >= eps) goto multiply;
    if (fn_80016250(tmp[8]) >= eps) goto multiply;
    if (fn_80016250(tmp[9]) >= eps) goto multiply;
    memcpy(g, g + 16, 0x40);
    *(unsigned long*)((char*)g + 0x8C) &= ~1UL;
    return;
multiply:
    MTH_Matrix44Mul33__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(g, tmp, g + 16);
    *(unsigned long*)((char*)g + 0x8C) |= 1UL;
}

// NONMATCHING: 92% loop body schedule (the root pointer is reloaded per access, extra register copy)
// 0x802652AC
void K3D_SymmetryData::ClearSymmetryInstances() {
    for (unsigned long i = 0; i < K3D_SymArr()->count; i++) {
        fn_80267570(K3D_SymArr()->data[i]);
        if (K3D_SymArr()->data[i] != 0) {
            K3D_SymArr()->data[i]->fv0(1);
        }
    }
    fn_80265088(K3D_SymArr(), 0);
}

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

// NONMATCHING: 83% free-list block code is logic-faithful; 8 bytes of extra code in the swap-remove tail
// 0x802653E0 (deleting destructor of K3D_LightInstance: removes the instance from its 0xE0-entry free-list block)
struct K3D_Block_ { unsigned long head; unsigned long cap; unsigned long used; char* base; };
struct K3D_Pool_ { K3D_Block_** list; unsigned long count; unsigned long max; };
extern K3D_Pool_* lbl_8054E0F0;
extern "C" void fn_800068C0(const char* fmt, ...);
extern const char lbl_80470750[0x2C];
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);

extern "C" void* fn_802653E0(void* self, long flag) {
    if (self == 0) {
        return 0;
    }
    *(void**)self = (void*)__vt__17K3D_LightInstance;
    SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(self, 0);
    __dt__9K3D_lightFv((char*)self + 0xB8, -1);
    __dt__19K3D_GraphicInstanceFv(self, 0);
    if ((short)flag > 0) {
        K3D_Pool_* P = lbl_8054E0F0;
        for (unsigned long i = 0; i < P->count; i++) {
            K3D_Block_* Q = P->list[i];
            unsigned long idx = (unsigned long)((char*)self - Q->base) / 0xE0;
            if (idx >= Q->cap) {
                continue;
            }
            unsigned long head = Q->head;
            if (head == 0xFFFFFFFF || idx < head) {
                *(unsigned long*)(Q->base + idx * 0xE0) = head;
                Q->head = idx;
            } else {
                unsigned long prev = head;
                unsigned long cur = *(unsigned long*)(Q->base + head * 0xE0);
                while (cur != 0xFFFFFFFF && cur < idx) {
                    prev = cur;
                    cur = *(unsigned long*)(Q->base + cur * 0xE0);
                }
                *(unsigned long*)(Q->base + prev * 0xE0) = idx;
                *(unsigned long*)(Q->base + idx * 0xE0) = cur;
            }
            Q->used = Q->used - 1;
            if (Q->used != 0) {
                return self;
            }
            K3D_Block_* X = P->list[i];
            if (X != 0 && X->used != 0) {
                unsigned long fh = X->head;
                for (unsigned long k = 0; k < X->cap; k++) {
                    if (fh == 0xFFFFFFFF || k < fh) {
                        ((K3D_VisualInstance*)(X->base + k * 0xE0))->fv0(-1);
                    } else {
                        fh = *(unsigned long*)(X->base + fh * 0xE0);
                    }
                }
                X->head = 0;
                X->used = 0;
            }
            fn_800403C4(lbl_804A807C, X);
            if (i != P->count - 1) {
                memcpy(&P->list[i], &P->list[P->count - 1], 4);
            }
            unsigned long nc = P->count - 1;
            if (nc > P->max) {
                if (P->count > nc) {
                    P->count = nc;
                }
                void* p = fn_80040610(lbl_804A807C, P->list, nc * 4, 0x10);
                if (nc != 0 && p == 0) {
                    P->count = nc;
                    return self;
                }
                P->list = (K3D_Block_**)p;
                P->max = nc;
            }
            P->count = nc;
            return self;
        }
        fn_800068C0(lbl_80470750);
    }
    return self;
}
