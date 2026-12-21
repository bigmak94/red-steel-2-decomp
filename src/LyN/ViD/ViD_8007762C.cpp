// ViD ray-cast setup, ray-cast optimisation start/stop and the OBJ kd-tree helpers (LyN). Packet D0154,
// main.dol 8007762C-80078F44: MeshReaper/RayCast record init, kd tree of OBJ (node index <-> address,
// node AABB), TOOvector/TOOkdLeaf helpers, the boundary comparator and swap used by std::sort.
#include "LyN/lyn.h"

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))

extern char lbl_804A807C[0x480];                 // engine heap descriptor table

extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long align);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" bool fn_800714A8(void* vec, unsigned long n);           // SetMaxSize of TOOvector<OBJ*,Ul,0>
extern "C" void fn_80071E4C(void* vec, unsigned long n);           // SetSize of TOOvector<OBJ*,Ul,0>
extern "C" void fn_80025170(void* self);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" unsigned long long OSGetTime();
extern "C" double fn_802A67C8(unsigned long long v);                // __cvt_sll_dbl (runtime helper)
extern double lbl_8054DBD0;                                        // seconds per time-base tick
extern "C" float fn_80016250(float x);                              // fabsf
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);   // vector set
extern "C" void* fn_802AB9F8(void* dst, const void* src, unsigned long n);  // memmove
extern "C" void fn_80078FC4(void* vec, unsigned long n);           // SetSize of TOOvector<TOOkdBoundary,Ul,0>
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);

void MTH_Vec3Min(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Max(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

class OBJ;

extern "C" unsigned long GetCounter__3OBJFv(OBJ* self);
extern "C" void SetCounter__3OBJFUl(OBJ* self, unsigned long c);
extern "C" void fn_80114C68(OBJ* o);                               // insert the object into the ray-cast kd tree
long INT_b_SegmentAABBox3(const MTH_tt_Vector3* min, const MTH_tt_Vector3* max, const MTH_tt_Vector3* p1,
                          const MTH_tt_Vector3* p2, const MTH_tt_Vector3* p3, const MTH_tt_Vector3* p4);

// ---- record types ------------------------------------------------------------------------------------------------

// ViD_tt_RayCast (0x5C bytes): ray length at +0x24, flags at +0x2C (bit 0 = first hit only), last hit at +0x44,
// cached candidate at +0x48 and its three sort keys at +0x4C..+0x54
struct ViD_tt_RayCast {
    char p0[0x24];
    float dist;               // 0x24 |direction| (0 when no direction)
    long f28;                 // 0x28 -1
    unsigned long mask;       // 0x2C
    long f30;                 // 0x30 -1
    long f34;                 // 0x34 -1
    unsigned long f38;        // 0x38 0
    unsigned long f3C;        // 0x3C 0
    long f40;                 // 0x40 -1
    void* f44;                // 0x44 last hit (MDF*)
    void* f48;                // 0x48 cached candidate (MDF*)
    long f4C;                 // 0x4C -1
    long f50;                 // 0x50 -1
    long f54;                 // 0x54 -1
    long f58;                 // 0x58 -1
};

// VID_tt_MeshReaperParams_ (0x58 bytes)
struct VID_tt_MeshReaperParams_ {
    unsigned long w00, w04, w08, w0C, w10, w14, w18, w1C, w20, w24, w28;
    float f2C;                // 0.5
    unsigned long w30;
    float f34;                // -1.0
    unsigned long w38;
    float f3C;                // -1.0
    unsigned long w40;
    float f44;                // -1.0
    unsigned long w48;
    float f4C;                // -1.0
    long w50;                 // -1
    long w54;                 // 100
};

struct TOOkdNode { unsigned long w0; };
struct TOOkdNodeIndex {       // (cell index << 8) | node index in the cell
    unsigned long v;
    TOOkdNodeIndex(unsigned long x) : v(x) {}
    TOOkdNodeIndex(const TOOkdNodeIndex& o);     // non-trivial copy: passed by reference (pNodeIndexToAddress)
};
struct TOOkdTreeCell {
    TOOkdNode nodes[7];       // +0x00
    unsigned long w1C;        // +0x1C
};
struct TOOkdBoundary {
    float f0;
    unsigned long w4;
    TOOkdBoundary& operator=(const TOOkdBoundary& o);
};

// ---- containers -------------------------------------------------------------------------------------------------

// { data, count, max }: count and max are U
template <class T, class U, int N>
class TOOvector {
public:
    void* data;               // +0x00
    U count;                  // +0x04
    U max;                    // +0x04 + sizeof(U)
    ~TOOvector();
    bool SetMaxSize(unsigned long n);
    void SetSize(unsigned long n);
    void push_back(const T& v);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// kd leaf: an 8-byte TOOvector<T*, unsigned short> member (destroyed as a member: flag -1), heap-allocated
// with the current K3D heap alignment (+0x24 of the heap state)
template <class T, int N>
class TOOkdLeaf {
public:
    TOOvector<T*, unsigned short, 0> v;
    TOOkdLeaf();
    ~TOOkdLeaf();
    void vAddValue(T* o);
    void* operator new(unsigned long n) {
        return fn_800400DC(lbl_804A807C, n, *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
    }
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// kd tree: cells vector at +0x00 (root = data), counter at +0x0C, bounding box at +0x10 / +0x1C
template <class T, class V, int N>
class TOOkdtree {
public:
    TOOvector<TOOkdTreeCell, unsigned long, 32> cells;   // +0x00
    unsigned long counter;                               // +0x0C
    V min;                                               // +0x10
    V max;                                               // +0x1C
    void DestroyNode(TOOkdNode* node);
    void ComputeChildPointers(const TOOkdNode* node, TOOkdNode** lo, TOOkdNode** hi);
    void ComputeNodeAABB(const TOOkdNode* node);
    unsigned long uNodeAddressToIndex(const TOOkdNode* node);
    TOOkdNode* pNodeIndexToAddress(TOOkdNodeIndex idx);
    void ComputeRayCastIntersectionNode(const TOOkdNode* node, TOOvector<OBJ*, unsigned long, 0>& out,
                                        const MTH_tt_Vector3* p1, const MTH_tt_Vector3* p2,
                                        const MTH_tt_Vector3* p3, const MTH_tt_Vector3* p4);
};

typedef TOOkdtree<OBJ, MTH_tt_Vector3, 0> OBJKdTree;

// the TOOkdTreeCell vector members live in another TU
template <> TOOvector<TOOkdTreeCell, unsigned long, 32>::~TOOvector();
template <> bool TOOvector<TOOkdTreeCell, unsigned long, 32>::SetMaxSize(unsigned long n);
template <> void TOOvector<TOOkdTreeCell, unsigned long, 32>::SetSize(unsigned long n);
template <> TOOvector<TOOkdBoundary, unsigned long, 0>::~TOOvector();
template <> TOOkdLeaf<OBJ, 0>::TOOkdLeaf();
template <> TOOkdLeaf<OBJ, 0>::~TOOkdLeaf();
template <int N> unsigned long MTH_CountBits(unsigned long x);
template <> unsigned long MTH_CountBits<4>(unsigned long x);

// std::sort comparator object (one byte, zeroed when built on the stack)
class TOOBoundaryComparator {
public:
    char c;
    TOOBoundaryComparator() : c(0) {}
};

namespace std {
template <class RandomIt, class Compare> void sort(RandomIt first, RandomIt last, Compare comp);
template <> void sort<TOOkdBoundary*, TOOBoundaryComparator&>(TOOkdBoundary* first, TOOkdBoundary* last,
                                                              TOOBoundaryComparator& comp);
}

#define KD_CELLS ((TOOkdTreeCell*)kd.cells.data)


// ---- ViD (engine core): only the members of this packet, raw offsets for the rest --------------------------------
// kd tree at +0x6D28, ray optim counter at +0x712C, OBJ record table at +0x40BC (base) / +0x40C0 (stride) / +0x40C8 (n)
class ViD {
public:
    char p0[0x40BC];
    char* objTab;                          // 0x40BC
    unsigned long objStride;               // 0x40C0
    unsigned long p40C4;                   // 0x40C4
    unsigned long objN;                    // 0x40C8
    char p40CC[0x6D28 - 0x40CC];
    TOOkdtree<OBJ, MTH_tt_Vector3, 0> kd;  // 0x6D28 (cells, counter, min, max: 0x28 bytes)
    long kdMinScore;                       // 0x6D50 minimum split score (objects on the smaller side)
    unsigned long kdLeafMax;               // 0x6D54 leaves with fewer objects are not split
    float kdMinExtent;                     // 0x6D58 no split along an axis shorter than this
    long kdTop;                            // 0x6D5C incremental build: stack top (-1 = done)
    unsigned long kdNode[30];              // 0x6D60 node index per level
    MTH_tt_Vector3 kdMin[30];              // 0x6DD8 node box min per level
    MTH_tt_Vector3 kdMax[30];              // 0x6F40 node box max per level
    long kdState[30];                      // 0x70A8 0 = new, 1 = leaf, 2 = split, 3 = left done, 4 = both done
    TOOvector<OBJ*, unsigned long, 0> rayHits;   // 0x7120
    long optim;                            // 0x712C > 0: frames until the rebuild, -1 = off

    void ReinitMeshReaperParams(VID_tt_MeshReaperParams_* p);
    void InitRayCast(ViD_tt_RayCast* ray, unsigned long mask, MTH_tt_Vector3* dir, unsigned long flags);
    void StartRayCastOptim();
    void ReinitRayCastOptim();
    void StopRayCastOptim();
    void UpdateRayCastOptim();
    void UpdateDisplayRaycastMatrixChange();
    long b_TestFilterObject(void* o);
};

extern void* lbl_8054DD84;                                   // ViD singleton (the modifier lookup goes through it)
extern "C" void* po_ModifierGetByType__3ViDFP8TOOarrayUsUl(void* vid, void* arr, unsigned short type, unsigned long n);

class OBJ {
public:
    long b_RayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* rc, float f);
};
// The target calls OBJ::b_RayCast without setting its 4th (float) argument: the callee never reads f1, so the call is
// declared here under the exact symbol with three arguments.
extern "C" long b_RayCast__3OBJFP14MTH_tt_Vector3P14MTH_tt_Vector3P14ViD_tt_RayCastf(OBJ* o, MTH_tt_Vector3* a,
                                                                                    MTH_tt_Vector3* b, ViD_tt_RayCast* rc);
#define OBJ_b_RayCast3 b_RayCast__3OBJFP14MTH_tt_Vector3P14MTH_tt_Vector3P14ViD_tt_RayCastf

// Virtual call through slot 0x78 of the cached candidate (vtable slot N is at 8 + 4*N): 28 filler virtuals.
#define VF4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
class ViD_Cand {
public:
    VF4(a) VF4(b) VF4(c) VF4(d) VF4(e) VF4(f) VF4(g)
    virtual long slot78();
};

// ---- MeshReaper and ray optim -----------------------------------------------------------------------------------

void ViD::ReinitMeshReaperParams(VID_tt_MeshReaperParams_* p) {
    if (p == 0) {
        return;
    }
    p->f2C = 0.5f;
    p->w28 = 0;
    p->f34 = -1.0f;
    p->w30 = 0;
    p->f3C = -1.0f;
    p->w38 = 0;
    p->f44 = -1.0f;
    p->w40 = 0;
    p->f4C = -1.0f;
    p->w48 = 0;
    p->w04 = 0;
    p->w00 = 0;
    p->w14 = 0;
    p->w10 = 0;
    p->w0C = 0;
    p->w08 = 0;
    p->w1C = 0;
    p->w18 = 0;
    p->w24 = 0;
    p->w20 = 0;
    p->w50 = -1;
    p->w54 = 100;
}

void ViD::InitRayCast(ViD_tt_RayCast* ray, unsigned long mask, MTH_tt_Vector3* dir, unsigned long flags) {
    memset(ray, 0, 0x30);
    ray->f28 = -1;
    ray->f30 = -1;
    ray->f34 = -1;
    ray->f38 = 0;
    ray->f3C = 0;
    ray->f44 = 0;
    ray->mask = mask;
    if (dir != 0) {
        ray->dist = PSVECMag(dir);
    }
    if (flags != 0) {
        ray->f48 = 0;
        ray->f4C = -1;
        ray->f50 = -1;
        ray->f54 = -1;
        ray->f58 = -1;
    }
}

// ---- ray traversal: cached candidate, then the kd tree (ray optim off) or the flat object list (on) -------------

// NONMATCHING: 97.7% saved-register numbering only (the target keeps mod/hit/stop in r31/r30/r29 and the four parameters
// in r28..r25; ours puts the parameters in the highest registers). Code, constants, stack slots and size are identical.
extern "C" long fn_80077744(ViD* self, MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* ray) {
    void* mod = 0;
    long hit = 0;
    long stop = 0;
    void* cand = ray->f48;
    if (cand == 0 || !((ViD_Cand*)cand)->slot78() || (hit = 1, ray->f44 = ray->f48, !(ray->mask & 1))) {
        ray->f48 = 0;
        ray->f4C = -1;
        ray->f50 = -1;
        ray->f54 = -1;
        ray->f58 = -1;
        ray->f40 = -1;
        ray->f38 = 0;
        ray->f3C = 0;
        if (self->optim == 0) {
            self->UpdateDisplayRaycastMatrixChange();
            MTH_tt_Vector3 end;
            {
                // end = a + b * dist as paired singles (ps_muls0 then ps_add: two roundings, no fmadds)
                register MTH_tt_Vector3* _e = &end;
                register const MTH_tt_Vector3* _a = a;
                register const MTH_tt_Vector3* _b = b;
                register float _d = ray->dist;
                register float _t, _p;
                asm {
                    psq_l _t, 0(_b), 0, 0
                    ps_muls0 _p, _t, _d
                    psq_st _p, 0(_e), 0, 0
                    psq_l _t, 8(_b), 1, 0
                    ps_muls0 _d, _t, _d
                    psq_st _d, 8(_e), 1, 0
                    psq_l _t, 0(_a), 0, 0
                    ps_add _t, _p, _t
                    psq_st _t, 0(_e), 0, 0
                    psq_l _t, 8(_a), 1, 0
                    ps_add _d, _d, _t
                    psq_st _d, 8(_e), 1, 0
                }
            }
            fn_80071E4C(&self->rayHits, 0);
            self->kd.counter += 1;
            MTH_tt_Vector3 bmax;
            MTH_tt_Vector3 bmin;
            MTH_Vec3Min(&bmin, a, &end);
            MTH_Vec3Max(&bmax, a, &end);
            self->kd.ComputeRayCastIntersectionNode((TOOkdNode*)self->kd.cells.data, self->rayHits,
                a, &end, &bmin, &bmax);
            unsigned long n = self->rayHits.count;
            for (unsigned long i = 0; i < n && !stop; i++) {
                OBJ* obj = ((OBJ**)self->rayHits.data)[i];
                if (AT(unsigned long, obj, 0x14) & 0x10000) {
                    continue;
                }
                unsigned long count = 1;
                if (AT(unsigned long, obj, 0x14) & 0x08000000) {
                    mod = po_ModifierGetByType__3ViDFP8TOOarrayUsUl(lbl_8054DD84, (char*)obj + 0x2C, 6, 0);
                    if (mod != 0 && AT(void*, mod, 0x20) != 0) {
                        count = AT(unsigned long, AT(void*, mod, 0x20), 0x0C) + 1;
                    }
                }
                for (unsigned long k = 0; k < count && !stop; k++) {
                    if (k != 0) {
                        obj = *(OBJ**)(AT(char*, mod, 0x24) + (k - 1) * AT(unsigned long, mod, 0x28));
                        if (AT(unsigned long, obj, 0x14) & 0x10000) {
                            continue;
                        }
                    }
                    if (AT(unsigned long, obj, 0x38) == 0) {
                        continue;
                    }
                    if (!self->b_TestFilterObject(obj)) {
                        continue;
                    }
                    if (OBJ_b_RayCast3(obj, a, b, ray)) {
                        hit = 1;
                        if (ray->mask & 1) {
                            stop = 1;
                        }
                    }
                }
            }
        } else {
            unsigned long n = self->objN;
            for (unsigned long i = 0; i < n && !stop; i++) {
                OBJ* obj = *(OBJ**)(self->objTab + i * self->objStride);
                if (obj == 0 || (AT(unsigned long, obj, 0x14) & 0x10000)) {
                    continue;
                }
                unsigned long count = 1;
                if (AT(unsigned long, obj, 0x14) & 0x08000000) {
                    mod = po_ModifierGetByType__3ViDFP8TOOarrayUsUl(lbl_8054DD84, (char*)obj + 0x2C, 6, 0);
                    if (mod != 0 && AT(void*, mod, 0x20) != 0) {
                        count = AT(unsigned long, AT(void*, mod, 0x20), 0x0C) + 1;
                    }
                }
                for (unsigned long k = 0; k < count && !stop; k++) {
                    if (k != 0) {
                        obj = *(OBJ**)(AT(char*, mod, 0x24) + (k - 1) * AT(unsigned long, mod, 0x28));
                        if (AT(unsigned long, obj, 0x14) & 0x10000) {
                            continue;
                        }
                    }
                    if (AT(unsigned long, obj, 0x38) == 0) {
                        continue;
                    }
                    if (!self->b_TestFilterObject(obj)) {
                        continue;
                    }
                    if (OBJ_b_RayCast3(obj, a, b, ray)) {
                        hit = 1;
                        if (ray->mask & 1) {
                            stop = 1;
                        }
                    }
                }
            }
        }
    }
    // remember the last hit as the next candidate unless its sub-objects are flagged
    void* prev = ray->f44;
    if (prev == 0 || !((AT(unsigned long, AT(void*, prev, 0x18), 0x18) & 0x10000000)
                       || (AT(unsigned long, prev, 0x4) & 0x10)
                       || (AT(unsigned long, prev, 0x4) & 0x100))) {
        ray->f48 = prev;
        ray->f4C = ray->f30;
        ray->f50 = ray->f34;
    }
    return hit;
}

// OBJ kd record (+0x94): box min +0x00, box max +0x10, kd visit counter +0x28 (null when not in the tree)
struct OBJ_KdRec { MTH_tt_Vector3 vMin; float pad0C; MTH_tt_Vector3 vMax; };
struct OBJ_K { char pad[0x94]; OBJ_KdRec* rec; };
#define KREC(o) (((OBJ_K*)(o))->rec)
inline const MTH_tt_Vector3* KdMin(OBJ* o) { return KREC(o) ? &KREC(o)->vMin : 0; }
inline const MTH_tt_Vector3* KdMax(OBJ* o) { return KREC(o) ? &KREC(o)->vMax : 0; }
// ---- kd tree ray walk: collect the objects whose bounds the ray segment crosses (each object once per count) -----

template <>
void TOOkdtree<OBJ, MTH_tt_Vector3, 0>::ComputeRayCastIntersectionNode(
    const TOOkdNode* node, TOOvector<OBJ*, unsigned long, 0>& out, const MTH_tt_Vector3* p1,
    const MTH_tt_Vector3* p2, const MTH_tt_Vector3* p3, const MTH_tt_Vector3* p4) {
    unsigned long w = node->w0;
    unsigned long t = w & 3;
    if (t == 3) {
        TOOkdLeaf<OBJ, 0>* leaf = (TOOkdLeaf<OBJ, 0>*)(w & ~3UL);
        for (unsigned long j = 0; j < leaf->v.count; j++) {
            OBJ* obj = ((OBJ**)leaf->v.data)[j];
            if (GetCounter__3OBJFv(obj) != counter) {
                SetCounter__3OBJFUl(obj, counter);
                if (INT_b_SegmentAABBox3(
                        KdMin(obj),
                        KdMax(obj),
                        p1, p2, p3, p4)) {
                    out.push_back(obj);
                }
            }
        }
    } else {
        float split = *(const float*)node;
        const float* a = (const float*)p1;
        const float* b = (const float*)p2;
        long ca = split <= a[t];
        long cb = split <= b[t];
        long left = !(ca && cb);
        long right = ca || cb;
        TOOkdNode* lo;
        TOOkdNode* hi;
        ComputeChildPointers(node, &lo, &hi);
        if (left) {
            ComputeRayCastIntersectionNode(lo, out, p1, p2, p3, p4);
        }
        if (right) {
            ComputeRayCastIntersectionNode(hi, out, p1, p2, p3, p4);
        }
    }
}

// ---- OBJ kd bounds record accessors -----------------------------------------------------------------------------

extern "C" unsigned long GetCounter__3OBJFv(OBJ* self) {
    char* rec = AT(char*, self, 0x94);
    return rec ? AT(unsigned long, rec, 0x28) : 0;
}

extern "C" void SetCounter__3OBJFUl(OBJ* self, unsigned long c) {
    char* rec = AT(char*, self, 0x94);
    if (rec) {
        AT(unsigned long, rec, 0x28) = c;
    }
}

// ---- kd tree of OBJ --------------------------------------------------------------------------------------------

// node index: cell index in the upper 24 bits (<< 8), node slot (0..6) in the low 8 bits
template <>
unsigned long TOOkdtree<OBJ, MTH_tt_Vector3, 0>::uNodeAddressToIndex(const TOOkdNode* node) {
    union { struct { unsigned long cell : 24; unsigned long sub : 8; } b; unsigned long w; } idx;
    unsigned long slot = ((unsigned long)node >> 2) & 7;
    idx.b.cell = (TOOkdTreeCell*)((char*)node - slot * 4) - (TOOkdTreeCell*)cells.data;
    idx.b.sub = slot;
    return idx.w;
}

// MTH_CountBits<4> (80077D58) is defined after UpdateRayCastOptim (called out of line there)

// ---- TOOvector<OBJ*>::push_back: grow (max*3/2+4, capped at 2*max, at least 4) when full -------------------------

template <>
void TOOvector<OBJ*, unsigned long, 0>::push_back(OBJ* const& v) {
    bool ok;
    if (data == 0 || count == max) {
        unsigned long n = (max * 3 >> 1) + 4;
        unsigned long lim = max * 2;
        if (n > lim) {
            n = lim;
        }
        if (n < 4) {
            n = 4;
        }
        ok = fn_800714A8(this, n);
    } else {
        ok = true;
    }
    if (ok) {
        ((OBJ**)data)[count] = v;
        fn_80071E4C(this, count + 1);
    }
}

// ray optim off: free the kd tree, rebuild an empty root (one cell, one empty leaf), drop the hit list and clear
// the "in kd tree" flag (0x40 of +0x18) of every object
void ViD::StopRayCastOptim() {
    optim = -1;
    if (kd.cells.count != 0) {
        kd.DestroyNode((TOOkdNode*)kd.cells.data);
        kd.cells.SetMaxSize(0);
        kd.cells.data = 0;
    }
    kd.cells.SetMaxSize(0x10);
    kd.cells.SetSize(1);
    KD_CELLS->w1C = 0;
    TOOkdLeaf<OBJ, 0>* leaf = new TOOkdLeaf<OBJ, 0>;
    KD_CELLS->nodes[0].w0 = (unsigned long)leaf + 3;
    kd.counter = 0;
    fn_800714A8(&rayHits, 0);
    rayHits.data = 0;
    fn_80025170((char*)this + 0x4C18);
    unsigned long n = objN;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* obj = *(OBJ**)(objTab + i * objStride);
        AT(unsigned long, obj, 0x18) &= ~0x40UL;
    }
}

// 80077F34 ~TOOkdLeaf, 80077F90 TOOvector<TOOkdTreeCell>::SetSize and 80077FD0 TOOkdLeaf(): defined after
// UpdateRayCastOptim (the target calls them out of line)

void ViD::StartRayCastOptim() {
    AT(long, this, 0x712C) = 1;
}

void ViD::ReinitRayCastOptim() {
    StopRayCastOptim();
    AT(long, this, 0x712C) = 1;
}

// Incremental kd-tree build of the ray-cast optimisation. optim counts frames down to the rebuild: at 0 every
// visible object is re-inserted into the root leaf, the scene box is computed and the build stack starts at the
// root. Each call then walks the stack depth-first (max depth 29), splitting leaves, until the stack is empty or
// 3 ms (lbl_8054DBD0 = seconds per tick) have been spent in this call.
// Leaf split (state 0, an inline helper in the original): leaves with fewer than kdLeafMax objects stay leaves.
// For each axis whose box extent is at least kdMinExtent, the 2n object boundaries (min = even tag, max = odd tag)
// are sorted and swept: the score of a gap is min(objects entirely left, objects entirely right), counted only
// when the gap is wide against the coordinates (131072 * gap > |a| + |b|). The best axis (ties -> later axis)
// splits at the middle of its best gap unless its score is below kdMinScore; objects straddling the plane go to
// both children. Children of the top 3 slots of a cell are slots 2s+1 / 2s+2 of the same cell, the bottom slots
// get a pair of cells (inserted in order, the child indices of the following cells shifted by 2).
// NONMATCHING: 97.4% logic verified block by block; register allocation (the split helper's variables get other
// callee-saved registers), lo/hi and node-index temps in other stack slots, one register copy less in the cell mask
void ViD::UpdateRayCastOptim() {
    if (optim > 0) {
        if (--optim == 0) {
            unsigned long n = objN;
            for (unsigned long i = 0; i < n; i++) {
                OBJ* o = *(OBJ**)(objTab + i * objStride);
                if (o != 0 && AT(unsigned long, o, 0x38) != 0 && !(AT(unsigned long, o, 0x14) & 0x10000) && optim == 0) {
                    fn_80114C68(o);       // AddObjectToRayCastOptim inlined
                }
            }
            fn_80017540(&kd.min, 3.4028235e38f, 3.4028235e38f, 3.4028235e38f);
            fn_80017540(&kd.max, -3.4028235e38f, -3.4028235e38f, -3.4028235e38f);
            kd.ComputeNodeAABB((TOOkdNode*)kd.cells.data);
            kdTop = 0;
            kdNode[0] = kd.uNodeAddressToIndex((TOOkdNode*)kd.cells.data);
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&kdMin[0], &kd.min);
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&kdMax[0], &kd.max);
            kdState[0] = 0;
        }
    }
    if (optim <= 0 && kdTop >= 0) {
        unsigned long long start = OSGetTime();
        while (kdTop >= 0) {
            long st = kdState[kdTop];
            switch (st) {
            default:
                return;
            case 0: {
                TOOkdNode* node = kd.pNodeIndexToAddress(kdNode[kdTop]);
                long ok;
                if (kdTop + 1 >= 30) {
                    goto keepLeaf;
                }
                {
                // split the leaf (an inline helper in the original: ok is its return value, set after the boundary vector is destroyed)
                TOOkdLeaf<OBJ, 0>* leaf = (TOOkdLeaf<OBJ, 0>*)(node->w0 & ~3UL);
                unsigned long n = leaf->v.count;
                MTH_tt_Vector3* bmax;
                MTH_tt_Vector3* bmin;
                bmin = &kdMin[kdTop];
                bmax = &kdMax[kdTop];
                if (n < kdLeafMax) {
                    ok = 0;
                    goto tested;
                }
                // the boundary vector (a destructible local of the helper): raw storage + explicit ~TOOvector()
                // at each exit, so the dtor runs before ok is set as in the inlined original
                struct { void* data; unsigned long count; unsigned long max; } raw;
#define bounds (*(TOOvector<TOOkdBoundary, unsigned long, 0>*)&raw)
                bounds.data = 0;
                bounds.count = 0;
                bounds.max = 0;
                bounds.SetMaxSize(n * 2);
                float bestSplit = 0.0f;
                long bestScore = 0;
                unsigned long bestAxis = 0;
                for (unsigned long axis = 0; axis < 3; axis++) {
                    if (((float*)bmax)[axis] - ((float*)bmin)[axis] < kdMinExtent) {
                        continue;
                    }
                    fn_80078FC4(&bounds, 0);
                    for (unsigned long i = 0; i < n; i++) {
                        OBJ* o = ((OBJ**)leaf->v.data)[i];
                        const float* omin = (const float*)KdMin(o);
                        const float* omax = (const float*)KdMax(o);
                        float hi = omax[axis];
                        TOOkdBoundary b0;
                        b0.f0 = omin[axis];
                        b0.w4 = i * 2;
                        bounds.push_back(b0);
                        TOOkdBoundary b1;
                        b1.f0 = hi;
                        b1.w4 = i * 2 + 1;
                        bounds.push_back(b1);
                    }
                    TOOBoundaryComparator cmp;
                    std::sort<TOOkdBoundary*, TOOBoundaryComparator&>((TOOkdBoundary*)bounds.data,
                                                                      (TOOkdBoundary*)bounds.data + bounds.count, cmp);
                    float lo = 0.0f;
                    long right = n;
                    long best = 0;
                    long left = 0;
                    float hi = lo;
                    for (unsigned long j = 0; j < bounds.count; j++) {
                        TOOkdBoundary* b = (TOOkdBoundary*)bounds.data + j;
                        unsigned long isEnd = b->w4 & 1;
                        if (isEnd) {
                            left++;
                        }
                        if (!isEnd) {
                            right--;
                        }
                        long score = (left <= right) ? left : right;
                        if (score > best) {
                            float p0;
                            float p1;
                            p1 = b[1].f0;
                            p0 = b[0].f0;
                            float gap = p1 - p0;
                            if (131072.0f * gap > fn_80016250(p0) + fn_80016250(p1)) {
                                lo = p0;
                                best = score;
                                hi = p1;
                            }
                        }
                    }
                    if (bestScore <= best) {
                        bestScore = best;
                        bestAxis = axis;
                        bestSplit = 0.5f * (hi + lo);
                    }
                }
                if (bestScore < kdMinScore) {
                    bounds.~TOOvector();
                    ok = 0;
                    goto tested;
                }
                *(float*)node = bestSplit;
                node->w0 = (node->w0 & ~3UL) | (bestAxis & 3);
                float split = *(float*)node;
                // the two child leaves are allocated with heap alignment 1 (push / pop of the heap alignment stack)
                char* h = (char*)fn_80007368(lbl_804A807C);
                AT(unsigned long, h, 0x24) = 1;
                ((unsigned long*)h)[++AT(long, h, 0x20)] = 1;
                TOOkdLeaf<OBJ, 0>* l = new TOOkdLeaf<OBJ, 0>;
                l->v.SetMaxSize(8);
                TOOkdLeaf<OBJ, 0>* r = new TOOkdLeaf<OBJ, 0>;
                r->v.SetMaxSize(8);
                h = (char*)fn_80007368(lbl_804A807C);
                if (AT(long, h, 0x20) == 0) {
                    AT(unsigned long, h, 0x24) = 0;
                    AT(long, h, 0x20) = -1;
                } else {
                    long k = --AT(long, h, 0x20);
                    AT(unsigned long, h, 0x24) = ((unsigned long*)h)[k];
                }
                for (unsigned long i = 0; i < n; i++) {
                    OBJ* o = ((OBJ**)leaf->v.data)[i];
                    const float* omin = (const float*)KdMin(o);
                    const float* omax = (const float*)KdMax(o);
                    float a = omin[bestAxis];
                    float b = omax[bestAxis];
                    if (a <= split) {
                        l->vAddValue(o);
                    }
                    if (b >= split) {
                        r->vAddValue(o);
                    }
                }
                delete leaf;
                // children: slots 2s+1 / 2s+2 of the same cell for the top 3 slots, else a pair of cells
                unsigned long idx = kd.uNodeAddressToIndex(node);
                unsigned char slot = idx;
                TOOkdNode* cl;
                TOOkdNode* ch;
                if (slot < 3) {
                    cl = &node[slot + 1];
                    ch = cl + 1;
                } else {
                    unsigned long cell = idx >> 8;
                    unsigned long mask = KD_CELLS[cell].w1C;   // child cell pair index << 4 | mask of split bottom slots
                    unsigned long bit = 1 << (slot - 3);
                    unsigned long child = mask;
                    mask &= 0xF;
                    child = (child & ~0xFUL) >> 4;
                    mask |= bit;
                    unsigned long ci;
                    if (child == 0) {
                        child = kd.cells.count;
                        kd.cells.SetSize(child + 2);
                        ci = child;
                        KD_CELLS[child].w1C = 0;
                        KD_CELLS[child + 1].w1C = 0;
                    } else {
                        ci = child + MTH_CountBits<4>(mask & (bit - 1)) * 2;
                        unsigned long cnt = kd.cells.count;
                        kd.cells.SetSize(cnt + 2);
                        fn_802AB9F8(&KD_CELLS[ci] + 2, &KD_CELLS[ci], (cnt - ci) << 5);
                        KD_CELLS[ci].w1C = 0;
                        KD_CELLS[ci + 1].w1C = 0;
                        for (unsigned long k = 0; k < kd.cells.count; k++) {
                            TOOkdTreeCell* c = &KD_CELLS[k];
                            unsigned long w2 = c->w1C;
                            unsigned long cc = (w2 & ~0xFUL) >> 4;
                            if (cc >= ci) {
                                c->w1C = (w2 & 0xF) | ((cc + 2) << 4);
                            }
                        }
                    }
                    TOOkdTreeCell* cells = KD_CELLS;
                    cells[cell].w1C = mask | (child << 4);
                    cl = &cells[ci].nodes[0];
                    ch = &cells[ci + 1].nodes[0];
                }
                cl->w0 = (unsigned long)l + 3;
                ch->w0 = (unsigned long)r + 3;
                bounds.~TOOvector();
#undef bounds
                ok = 1;
                }
            tested:
                if (ok) {
                    kdState[kdTop] = 2;
                } else {
                keepLeaf:
                    kdState[kdTop] = 1;
                }
                if ((float)(lbl_8054DBD0 * fn_802A67C8(OSGetTime() - start)) > 0.003f) {
                    return;
                }
                break;
            }
            case 2:
            case 3: {
                // descend: 2 -> left child (box max = split), 3 -> right child (box min = split)
                long first = st == 2;
                long next = 4;
                if (st == 2) {
                    next = 3;
                }
                kdState[kdTop] = next;
                kdTop++;
                kdState[kdTop] = 0;
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&kdMin[kdTop], &kdMin[kdTop - 1]);
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&kdMax[kdTop], &kdMax[kdTop - 1]);
                TOOkdNode* node = kd.pNodeIndexToAddress(kdNode[kdTop - 1]);
                unsigned long axis = node->w0 & 3;
                float split = *(float*)node;
                MTH_tt_Vector3* box = first ? &kdMax[kdTop] : &kdMin[kdTop];
                ((float*)box)[axis] = split;
                TOOkdNode* lo;
                TOOkdNode* hi;
                kd.ComputeChildPointers(node, &lo, &hi);
                kdNode[kdTop] = kd.uNodeAddressToIndex(first ? lo : hi);
                break;
            }
            case 1:
            case 4:
                kdTop--;
                break;
            }
        }
    }
}

template <>
TOOkdLeaf<OBJ, 0>::~TOOkdLeaf() {
}

// SetSize of the cell vector: grow when needed, then set the count
template <>
void TOOvector<TOOkdTreeCell, unsigned long, 32>::SetSize(unsigned long n) {
    if (n > max) {
        SetMaxSize(n);
    }
    count = n;
}

// ---- TOOkdLeaf<OBJ>: 8-byte { data, count, max } vector, the deleting dtor frees the block -----------------------

template <>
TOOkdLeaf<OBJ, 0>::TOOkdLeaf() {
    v.data = 0;
    v.count = 0;
    v.max = 0;
}

// ---- MTH_CountBits<4> (80077D58): population count of the low 4 bits (two 2-bit fields); defined here, after
// UpdateRayCastOptim, which calls it out of line --------------------------------------------------------------------

template <>
unsigned long MTH_CountBits<4>(unsigned long x) {
    unsigned long t = x - ((x & 0xA) >> 1);
    return (t & 3) + ((t >> 2) & 3);
}

// bounding box of the objects below a node, accumulated into this->min / this->max
// NONMATCHING: 99.0% register numbering in the leaf loop (target: leaf r30, j r29, obj r28; ours obj r30, leaf r29, j r28)
template <>
void TOOkdtree<OBJ, MTH_tt_Vector3, 0>::ComputeNodeAABB(const TOOkdNode* node) {
    unsigned long w = node->w0;
    if ((w & 3) == 3) {
        TOOkdLeaf<OBJ, 0>* leaf = (TOOkdLeaf<OBJ, 0>*)(w & ~3UL);
        unsigned long j;
        OBJ* obj;
        for (j = 0; j < leaf->v.count; j++) {
            obj = ((OBJ**)leaf->v.data)[j];
            MTH_Vec3Min(&min, &min, KdMin(obj));
            MTH_Vec3Max(&max, &max, KdMax(obj));
        }
    } else {
        TOOkdNode* lo;
        TOOkdNode* hi;
        ComputeChildPointers(node, &lo, &hi);
        ComputeNodeAABB(lo);
        ComputeNodeAABB(hi);
    }
}

template <>
TOOkdNode* TOOkdtree<OBJ, MTH_tt_Vector3, 0>::pNodeIndexToAddress(TOOkdNodeIndex idx) {
    unsigned long v = idx.v;
    unsigned long cell = v >> 8;
    unsigned long slot = v & 0xFF;
    return (TOOkdNode*)((char*)cells.data + (cell << 5) + (slot << 2));
}

// ---- std::sort<TOOkdBoundary*, TOOBoundaryComparator&> (MSL introsort-style quicksort: selection sort up to 20
// elements, median of three with a pseudo-random pivot slot (seed lbl_8054D130, values -4..4), recursion on the
// smaller side). Elements are 8 bytes, so element arithmetic is pointer arithmetic.
class TOOBoundaryComparator;
extern "C" long fn_80078E1C(void* self, const TOOkdBoundary* a, const TOOkdBoundary* b);
extern long lbl_8054D130;
namespace std {
template <class T> void swap(T& a, T& b);
template <> void swap<TOOkdBoundary>(TOOkdBoundary& a, TOOkdBoundary& b);
template <class RandomIt, class Compare> void sort(RandomIt first, RandomIt last, Compare comp);
template <> void sort<TOOkdBoundary*, TOOBoundaryComparator&>(TOOkdBoundary* first, TOOkdBoundary* last,
                                                              TOOBoundaryComparator& comp);
}

namespace std {
// NONMATCHING: 96.5% the -4 wrap constant is hoisted into r25 (li before the loop) instead of being loaded at each use, so ours saves one more register
template <>
void sort<TOOkdBoundary*, TOOBoundaryComparator&>(TOOkdBoundary* lo, TOOkdBoundary* hi,
                                                  TOOBoundaryComparator& comp) {
    for (;;) {
        long n = hi - lo;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            if (lo != hi) {
                while (lo != hi - 1) {
                    TOOkdBoundary* m = lo;
                    if (lo != hi) {
                        for (TOOkdBoundary* j = lo + 1; j != hi; j++) {
                            if (fn_80078E1C(&comp, j, m) != 0) {
                                m = j;
                            }
                        }
                    }
                    if (m != lo) {
                        swap<TOOkdBoundary>(*m, *lo);
                    }
                    lo++;
                }
            }
            return;
        }
        long s = lbl_8054D130 + 1;
        TOOkdBoundary* a1 = lo + (n / 4 + lbl_8054D130 % 5);
        if (s >= 5) {
            s = -4;
        }
        long s2 = s + 1;
        lbl_8054D130 = s2;
        TOOkdBoundary* a2 = lo + ((n * 3) / 4 + s % 5);
        if (s2 >= 5) {
            lbl_8054D130 = -4;
        }
        TOOkdBoundary* pivot = hi - 1;
        long r26 = fn_80078E1C(&comp, pivot, a1) == 0;
        long r0_3 = fn_80078E1C(&comp, a2, pivot) == 0;
        if (r26 == 0 || r0_3 == 0) {
            if (r26 == 0 && r0_3 == 0) {
                swap<TOOkdBoundary>(*a1, *a2);
            } else {
                if (fn_80078E1C(&comp, a2, a1) != 0) {
                    swap<TOOkdBoundary>(*a1, *a2);
                }
                if (r26 != 0) {
                    swap<TOOkdBoundary>(*a2, *pivot);
                } else {
                    swap<TOOkdBoundary>(*a1, *pivot);
                }
            }
        }
        TOOkdBoundary* i = lo;
        TOOkdBoundary* j = pivot;
        while (fn_80078E1C(&comp, i, pivot) != 0) {
            i++;
        }
        for (;;) {
            j--;
            if (i == j || fn_80078E1C(&comp, j, pivot) != 0) {
                break;
            }
        }
        if (i < j) {
            swap<TOOkdBoundary>(*i, *j);
            i++;
            for (;;) {
                while (fn_80078E1C(&comp, i, pivot) != 0) {
                    i++;
                }
                do {
                    j--;
                } while (fn_80078E1C(&comp, j, pivot) == 0);
                if (!(i < j)) {
                    break;
                }
                swap<TOOkdBoundary>(*i, *j);
                i++;
            }
        }
        if (i == lo) {
            swap<TOOkdBoundary>(*i, *pivot);
            TOOkdBoundary* m = hi - 1;
            TOOkdBoundary* k = i + 1;
            if (fn_80078E1C(&comp, lo, m) == 0) {
                while (k != hi && fn_80078E1C(&comp, lo, k) == 0) {
                    k++;
                }
                if (k < m) {
                    swap<TOOkdBoundary>(*k, *m);
                }
            }
            if (k < m) {
                for (;;) {
                    while (fn_80078E1C(&comp, lo, k) == 0) {
                        k++;
                    }
                    do {
                        m--;
                    } while (fn_80078E1C(&comp, lo, m) != 0);
                    if (!(k < m)) {
                        break;
                    }
                    swap<TOOkdBoundary>(*k, *m);
                    k++;
                }
            }
            lo = k;
        } else if ((i - lo) < (hi - i)) {
            std::sort<TOOkdBoundary*, TOOBoundaryComparator&>(lo, i, comp);
            lo = i;
        } else {
            std::sort<TOOkdBoundary*, TOOBoundaryComparator&>(i, hi, comp);
            hi = i;
        }
    }
}
}

// ---- TOOBoundaryComparator and std::swap / operator= on the 8-byte kd boundary -----------------------------------

extern "C" long fn_80078E1C(void* self, const TOOkdBoundary* a, const TOOkdBoundary* b) {
    unsigned long ba = a->w4 & 1;
    unsigned long bb = b->w4 & 1;
    float d = a->f0 - b->f0;
    long r;
    if (d == 0.0f) {
        r = (long)bb - (long)ba;
    } else {
        r = (d > 0.0f) ? 1 : -1;
    }
    if (r == 0) {
        return (unsigned long)a < (unsigned long)b;
    }
    return (unsigned long)r >> 31;
}

namespace std {
template <class T> void swap(T& a, T& b);
template <>
void swap<TOOkdBoundary>(TOOkdBoundary& a, TOOkdBoundary& b) {
    struct { float f; unsigned long w; } tmp;
    tmp.f = a.f0;
    tmp.w = a.w4;
    a = b;
    b.f0 = tmp.f;
    b.w4 = tmp.w;
}
}

TOOkdBoundary& TOOkdBoundary::operator=(const TOOkdBoundary& o) {
    f0 = o.f0;
    w4 = o.w4;
    return *this;
}

// TOOvector<TOOkdBoundary>: release the block (deleting dtor)
template <>
TOOvector<TOOkdBoundary, unsigned long, 0>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}
