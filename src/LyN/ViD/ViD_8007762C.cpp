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

void MTH_Vec3Min(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Max(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

class OBJ;

extern "C" unsigned long GetCounter__3OBJFv(OBJ* self);
extern "C" void SetCounter__3OBJFUl(OBJ* self, unsigned long c);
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

template <class T, int N>
class TOOkdLeaf : public TOOvector<T*, unsigned short, 0> {
public:
    TOOkdLeaf();
    ~TOOkdLeaf();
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


// ---- ViD (engine core): only the members of this packet, raw offsets for the rest --------------------------------
// kd tree at +0x6D28, ray optim flag at +0x712C, OBJ record table at +0x40BC (base) / +0x40C0 (stride) / +0x40C8 (n)
class ViD {
public:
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

// NONMATCHING: 90.1% the float argument of b_RayCast is ignored by OBJ::b_RayCast; the target passes a stale f1 (0.0f here), vtable load order and the end-vector interleave differ
extern "C" long fn_80077744(ViD* self, MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* ray) {
    long hit = 0;
    long stop = 0;
    void* mod = 0;
    void* cand = ray->f48;
    if (cand == 0 || !((long (*)(void*))(*(void**)(*(char**)cand + 0x78)))(cand) || (hit = 1, ray->f44 = ray->f48, !(ray->mask & 1))) {
        ray->f48 = 0;
        ray->f4C = -1;
        ray->f50 = -1;
        ray->f54 = -1;
        ray->f58 = -1;
        ray->f40 = -1;
        ray->f38 = 0;
        ray->f3C = 0;
        if (AT(unsigned long, self, 0x712C) == 0) {
            self->UpdateDisplayRaycastMatrixChange();
            MTH_tt_Vector3 end;
            {
                // end = a + b * dist as paired singles (ps_muls0 then ps_add: two roundings, no fmadds)
                register MTH_tt_Vector3* _e = &end;
                register const MTH_tt_Vector3* _a = a;
                register const MTH_tt_Vector3* _b = b;
                register float _d = ray->dist;
                register float _p0, _p1, _p2;
                asm {
                    psq_l _p0, 0(_b), 0, 0
                    ps_muls0 _p1, _p0, _d
                    psq_l _p2, 0(_a), 0, 0
                    ps_add _p2, _p1, _p2
                    psq_st _p2, 0(_e), 0, 0
                    psq_l _p0, 8(_b), 1, 0
                    ps_muls0 _p0, _p0, _d
                    psq_l _p1, 8(_a), 1, 0
                    ps_add _p0, _p0, _p1
                    psq_st _p0, 8(_e), 1, 0
                }
            }
            fn_80071E4C((char*)self + 0x7120, 0);
            AT(unsigned long, self, 0x6D34) += 1;
            MTH_tt_Vector3 bmin;
            MTH_tt_Vector3 bmax;
            MTH_Vec3Min(&bmin, a, &end);
            MTH_Vec3Max(&bmax, a, &end);
            ((OBJKdTree*)((char*)self + 0x6D28))->ComputeRayCastIntersectionNode(
                AT(TOOkdNode*, self, 0x6D28), *(TOOvector<OBJ*, unsigned long, 0>*)((char*)self + 0x7120),
                a, &end, &bmin, &bmax);
            unsigned long n = AT(unsigned long, self, 0x7124);
            for (unsigned long i = 0; i < n && !stop; i++) {
                OBJ* obj = ((OBJ**)AT(void*, self, 0x7120))[i];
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
                    OBJ* sub = obj;
                    if (k != 0) {
                        sub = *(OBJ**)(AT(char*, mod, 0x24) + (k - 1) * AT(unsigned long, mod, 0x28));
                        if (AT(unsigned long, sub, 0x14) & 0x10000) {
                            continue;
                        }
                    }
                    if (AT(unsigned long, sub, 0x38) == 0) {
                        continue;
                    }
                    if (!self->b_TestFilterObject(sub)) {
                        continue;
                    }
                                        if (sub->b_RayCast(a, b, ray, 0.0f)) {
                        hit = 1;
                        if (ray->mask & 1) {
                            stop = 1;
                        }
                    }
                }
            }
        } else {
            unsigned long n = AT(unsigned long, self, 0x40C8);
            for (unsigned long i = 0; i < n && !stop; i++) {
                OBJ* obj = *(OBJ**)(AT(char*, self, 0x40BC) + i * AT(unsigned long, self, 0x40C0));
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
                    OBJ* sub = obj;
                    if (k != 0) {
                        sub = *(OBJ**)(AT(char*, mod, 0x24) + (k - 1) * AT(unsigned long, mod, 0x28));
                        if (AT(unsigned long, sub, 0x14) & 0x10000) {
                            continue;
                        }
                    }
                    if (AT(unsigned long, sub, 0x38) == 0) {
                        continue;
                    }
                    if (!self->b_TestFilterObject(sub)) {
                        continue;
                    }
                                        if (sub->b_RayCast(a, b, ray, 0.0f)) {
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

// ---- kd tree ray walk: collect the objects whose bounds the ray segment crosses (each object once per count) -----

// NONMATCHING: 92.5% split test scheduling (the two compares are ordered differently in the target)
template <>
void TOOkdtree<OBJ, MTH_tt_Vector3, 0>::ComputeRayCastIntersectionNode(
    const TOOkdNode* node, TOOvector<OBJ*, unsigned long, 0>& out, const MTH_tt_Vector3* p1,
    const MTH_tt_Vector3* p2, const MTH_tt_Vector3* p3, const MTH_tt_Vector3* p4) {
    unsigned long w = node->w0;
    if ((w & 3) == 3) {
        TOOkdLeaf<OBJ, 0>* leaf = (TOOkdLeaf<OBJ, 0>*)(w & ~3UL);
        for (unsigned long j = 0; j < leaf->count; j++) {
            OBJ* obj = ((OBJ**)leaf->data)[j];
            if (GetCounter__3OBJFv(obj) != counter) {
                SetCounter__3OBJFUl(obj, counter);
                if (INT_b_SegmentAABBox3(
                        (const MTH_tt_Vector3*)(AT(char*, obj, 0x94) ? AT(char*, obj, 0x94) : 0),
                        (const MTH_tt_Vector3*)(AT(char*, obj, 0x94) ? AT(char*, obj, 0x94) + 0x10 : 0),
                        p1, p2, p3, p4)) {
                    OBJ* hitObj = obj;
                    out.push_back(hitObj);
                }
            }
        }
    } else {
        unsigned long t = w & 3;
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
// NONMATCHING: 91.2% the target loads the idx word before the data pointer and keeps the slot in r6 (volatile read here adds a load)
template <>
unsigned long TOOkdtree<OBJ, MTH_tt_Vector3, 0>::uNodeAddressToIndex(const TOOkdNode* node) {
    struct { unsigned long cell : 24; unsigned long sub : 8; } idx;
    unsigned long w0 = *(volatile unsigned long*)&idx; (void)w0;
    unsigned long x = (unsigned long)node;
    unsigned long slot = (x >> 2) & 7;
    long v = (long)(x - slot * 4 - (unsigned long)cells.data);
    register long r;
    register long vv = v;
    asm {
        srawi r, vv, 5;
        addze r, r
    }
    idx.cell = r;
    idx.sub = slot;
    return *(unsigned long*)&idx;
}

// ---- MTH_CountBits<4>: population count of the low 4 bits (two 2-bit fields) ------------------------------------

template <int N> unsigned long MTH_CountBits(unsigned long x);

template <>
unsigned long MTH_CountBits<4>(unsigned long x) {
    unsigned long t = x - ((x & 0xA) >> 1);
    return (t & 3) + ((t >> 2) & 3);
}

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

// NONMATCHING: 83.2% the leaf ctor (__ct__17TOOkdLeaf) is an out-of-line call in the target, inlined here (no C++ name for it)
void ViD::StopRayCastOptim() {
    unsigned long hadNodes = AT(unsigned long, this, 0x6D2C);     // kd.cells.count
    AT(long, this, 0x712C) = -1;
    if (hadNodes != 0) {
        ((OBJKdTree*)((char*)this + 0x6D28))->DestroyNode(AT(TOOkdNode*, this, 0x6D28));
        ((TOOvector<TOOkdTreeCell, unsigned long, 32>*)((char*)this + 0x6D28))->SetMaxSize(0);
        AT(void*, this, 0x6D28) = 0;
    }
    ((TOOvector<TOOkdTreeCell, unsigned long, 32>*)((char*)this + 0x6D28))->SetMaxSize(0x10);
    ((TOOvector<TOOkdTreeCell, unsigned long, 32>*)((char*)this + 0x6D28))->SetSize(1);
    AT(unsigned long, AT(void*, this, 0x6D28), 0x1C) = 0;
    void* heap = fn_80007368(lbl_804A807C);
    void* leaf = fn_800400DC(lbl_804A807C, 8, AT(unsigned long, heap, 0x24));
    if (leaf != 0) {
        ((TOOkdLeaf<OBJ, 0>*)leaf)->data = 0;     // leaf ctor (out of line in the target)
        ((TOOkdLeaf<OBJ, 0>*)leaf)->count = 0;
        ((TOOkdLeaf<OBJ, 0>*)leaf)->max = 0;
    }
    AT(unsigned long, AT(void*, this, 0x6D28), 0) = (unsigned long)leaf + 3;
    AT(void*, this, 0x6D34) = 0;
    fn_800714A8((char*)this + 0x7120, 0);
    AT(void*, this, 0x7120) = 0;
    fn_80025170((char*)this + 0x4C18);
    unsigned long n = AT(unsigned long, this, 0x40C8);
    for (unsigned long i = 0; i < n; i++) {
        OBJ* obj = *(OBJ**)(AT(char*, this, 0x40BC) + i * AT(unsigned long, this, 0x40C0));
        AT(unsigned long, obj, 0x18) &= ~0x40UL;
    }
}

// NONMATCHING: 100.0% the base dtor is called with flag 0 here, -1 in the target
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
    this->data = 0;
    this->count = 0;
    this->max = 0;
}

void ViD::StartRayCastOptim() {
    AT(long, this, 0x712C) = 1;
}

void ViD::ReinitRayCastOptim() {
    StopRayCastOptim();
    AT(long, this, 0x712C) = 1;
}

// 80078024 ViD::UpdateRayCastOptim: not written (kd rebuild, 2372 bytes)
// bounding box of the objects below a node, accumulated into this->min / this->max
// NONMATCHING: 99.0% register allocation in the leaf loop
template <>
void TOOkdtree<OBJ, MTH_tt_Vector3, 0>::ComputeNodeAABB(const TOOkdNode* node) {
    unsigned long w = node->w0;
    if ((w & 3) == 3) {
        TOOkdLeaf<OBJ, 0>* leaf = (TOOkdLeaf<OBJ, 0>*)(w & ~3UL);
        for (unsigned long j = 0; j < leaf->count; j++) {
            OBJ* obj = ((OBJ**)leaf->data)[j];
            MTH_Vec3Min(&min, &min, (const MTH_tt_Vector3*)(AT(char*, obj, 0x94) ? AT(char*, obj, 0x94) : 0));
            MTH_Vec3Max(&max, &max, (const MTH_tt_Vector3*)(AT(char*, obj, 0x94) ? AT(char*, obj, 0x94) + 0x10 : 0));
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
// NONMATCHING: 95.3% the -4 wrap constant is materialised once early (li before the first compare) instead of at each use
template <>
void sort<TOOkdBoundary*, TOOBoundaryComparator&>(TOOkdBoundary* first, TOOkdBoundary* last,
                                                  TOOBoundaryComparator& comp) {
    TOOkdBoundary* lo = first;
    TOOkdBoundary* hi = last;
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
