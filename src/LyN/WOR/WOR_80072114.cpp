// ViD engine lists (LyN): apply-always / old-pos lists, object matrix-change and dirty lists,
// raycast matrix-change list and its kd-tree bounding-box update, TOOvector<OBJ*,Us,0>::SetMaxSize.
// Packet D0360, main.dol 80072114-80072B30.
#include "LyN/lyn.h"

struct BV_BoundingVolume;
struct TOOkdNode;

// OBJ member functions used by ViD (layout not needed here)
struct OBJ {
    void UpdateSecto();
    void UpdateDisplayMatrix();
    void UpdateBVChange(BV_BoundingVolume* bv);
};

// list header (16 bytes): data, element stride, capacity, count
struct ViD_List { char* data; unsigned long stride; unsigned long max; unsigned long count; };
// 0x14-byte apply-always entry: list header + one word
struct ViD_ApplyEntry { ViD_List list; unsigned long extra; };

// view of an OBJ: flags words at +0x14 / +0x18, slot byte at +0x29, MDF list at +0x2C, box pointer at +0x94
struct ViD_OBJ {
    char p00[0x14];
    unsigned long f14;
    unsigned long f18;
    char p1C[0x29 - 0x1C];
    unsigned char b29;
    char p2A[0x2C - 0x2A];
    ViD_List sub2C;
    char p3C[0x94 - 0x3C];
    void* p94;                       // min vector at +0, max vector at +0x10
};

// dirty item: virtual slot 26 (vfptr + 0x70) is DirtyPos
struct ViD_MDF {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void DirtyPos();
};

extern "C" void fn_80025170(void* list);
extern "C" void fn_80025230(void* list, void* elemPtr);
extern "C" void fn_800252D8(void* list, void* elem);
extern "C" void fn_80025548(void* list, unsigned long idx);
extern "C" void fn_80114FCC(OBJ* o);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern char lbl_804A807C[0x100];                 // engine heap

template <class T, class U, int N>
struct TOOvector {
    T* data;                                     // +0
    U count;                                     // +4
    U max;                                       // +6
    bool SetMaxSize(unsigned long n);
};

// packed (index, depth) word used by ComputeChildPointers: high 24 bits, low 8 bits
struct ComputeEnc { unsigned long hi : 24; unsigned long lo : 8; };

template <class T, class U, int N>
class TOOkdtree {
public:
    TOOkdNode* base;                             // +0 node array
    void RemoveFromTree(TOOkdNode* node, T* obj, const U* mn, const U* mx);
    void AddToTree(TOOkdNode* node, T* obj, const U* mn, const U* mx);
    void ComputeChildPointers(const TOOkdNode* node, TOOkdNode** c1, TOOkdNode** c2);
};

long MTH_b_Vec3Equal(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

class ViD {
public:
    char pad00[0x04];
    unsigned long flags4;                        // +0x04
    char pad08[0x40BC - 0x08];
    ViD_List list40BC;                           // +0x40BC
    char pad40CC[0x4110 - 0x40CC];
    ViD_List list4110;                           // +0x4110 old-pos list
    char pad4120[0x4160 - 0x4120];
    ViD_List list4160;                           // +0x4160
    char pad4170[0x419C - 0x4170];
    ViD_List listDirty;                          // +0x419C dirty objects
    char pad41AC[0x46E4 - 0x41AC];
    ViD_ApplyEntry applyList[0x40];              // +0x46E4, indexed by obj->b29
    char pad4BE4[0x4C04 - 0x4BE4];
    ViD_List list4C04;                           // +0x4C04 matrix-change objects
    char pad4C14[0x4C18 - 0x4C14];
    ViD_List list4C18;                           // +0x4C18 raycast matrix-change objects
    char pad4C28[0x6D28 - 0x4C28];
    TOOkdtree<OBJ, MTH_tt_Vector3, 0> tree;     // +0x6D28 kd-tree of object boxes
    char pad6D2C[0x712C - 0x6D2C];
    unsigned long flag712C;                      // +0x712C (raycast list used when 0)

    void ResetApplyAlwaysAble(OBJ* o, unsigned long idx);
    unsigned long u32_SearchApplyAlwaysAbleObject(OBJ* o, unsigned long idx);
    void SetOldPosAble(OBJ* o);
    unsigned long u32_SearchOldPosAbleObject(OBJ* o);
    void AddToListObjectsMatrixChange(OBJ* o, unsigned long f);
    void RemoveToListObjectsMatrixChange(OBJ* o);
    void ClearListDirty();
    void AddToListDirty(OBJ* o);
    void RemoveFromListDirty(OBJ* o);
    void ManageDirtyList();
    void UpdateDisplayMatrixChange();
    void UpdateAllDisplayMatrix();
    void RemoveToListObjectsRaycastMatrixChange(OBJ* o);
    void UpdateDisplayRaycastMatrixChange();
};

extern "C" void fn_800721E8(ViD* self, OBJ* o, unsigned long idx);
extern "C" void fn_800724D8();
extern "C" void fn_80072608(ViD* self, OBJ* o);
extern "C" void fn_80072A64(TOOvector<OBJ*, unsigned short, 0>* v, unsigned long n);

inline OBJ* ViD_At(const ViD_List& l, unsigned long i) { return *(OBJ**)(l.data + i * l.stride); }

void ViD::ResetApplyAlwaysAble(OBJ* o, unsigned long idx) {
    ViD_OBJ* v = (ViD_OBJ*)o;
    v->f14 &= ~0x00400000UL;
    if (idx == 0xFFFFFFFFUL) return;
    ViD_ApplyEntry* e = &applyList[v->b29];
    if (idx >= e->list.count) return;
    fn_80025548(&e->list, idx);
}

unsigned long ViD::u32_SearchApplyAlwaysAbleObject(OBJ* o, unsigned long idx) {
    ViD_ApplyEntry* e = &applyList[idx];
    for (unsigned long i = 0; i < e->list.count; i++) {
        if (ViD_At(e->list, i) == o) return i;
    }
    return 0xFFFFFFFFUL;
}

void ViD::SetOldPosAble(OBJ* o) {
    ((ViD_OBJ*)o)->f14 |= 0x100;
    if ((flags4 & 0x10000) == 0) fn_80025230(&list4110, &o);
}

extern "C" void fn_800721E8(ViD* self, OBJ* o, unsigned long idx) {
    ((ViD_OBJ*)o)->f14 &= ~0x100UL;
    fn_80025548(&self->list4110, idx);
}

unsigned long ViD::u32_SearchOldPosAbleObject(OBJ* o) {
    for (unsigned long i = 0; i < list4110.count; i++) {
        if (ViD_At(list4110, i) == o) return i;
    }
    return 0xFFFFFFFFUL;
}

void ViD::AddToListObjectsMatrixChange(OBJ* o, unsigned long f) {
    ViD_OBJ* v = (ViD_OBJ*)o;
    if ((v->f18 & 0x400) == 0) {
        fn_800252D8(&list4C04, o);
        v->f18 |= (f != 0 ? 0x200UL : 0UL) | 0x400UL;
    }
}

void ViD::RemoveToListObjectsMatrixChange(OBJ* o) {
    ViD_OBJ* v = (ViD_OBJ*)o;
    if (v->f18 & 0x400) {
        for (unsigned long i = 0; i < list4C04.count; i++) {
            if (o == ViD_At(list4C04, i)) {
                fn_80025548(&list4C04, i);
                break;
            }
        }
        v->f18 &= ~0x400UL;
        v->f18 &= ~0x200UL;
    }
}

void ViD::ClearListDirty() {
    for (unsigned long i = 0; i < listDirty.count; i++) {
        ((ViD_OBJ*)ViD_At(listDirty, i))->f18 &= ~0x80UL;
    }
    fn_80025170(&listDirty);
}

void ViD::AddToListDirty(OBJ* o) {
    if ((((ViD_OBJ*)o)->f18 & 0x80) == 0) {
        fn_80025230(&listDirty, &o);
        ((ViD_OBJ*)o)->f18 |= 0x80;
    }
}

void ViD::RemoveFromListDirty(OBJ* o) {
    ViD_OBJ* v = (ViD_OBJ*)o;
    if (v->f18 & 0x80) {
        for (unsigned long i = 0; i < listDirty.count; i++) {
            if (o == ViD_At(listDirty, i)) {
                fn_80025548(&listDirty, i);
                break;
            }
        }
        v->f18 &= ~0x80UL;
    }
}

// NONMATCHING: 98.8% register allocation of the loop counters and item pointers
void ViD::ManageDirtyList() {
    for (unsigned long i = 0; i < listDirty.count; i++) {
        ViD_OBJ* v = (ViD_OBJ*)ViD_At(listDirty, i);
        for (unsigned long j = 0; j < v->sub2C.count; j++) {
            ViD_MDF* m = *(ViD_MDF**)(v->sub2C.data + j * v->sub2C.stride);
            if (m != 0) m->DirtyPos();
        }
    }
    ClearListDirty();
}

extern "C" void fn_800724D8() {}

// NONMATCHING: 98.3% register allocation (object pointer and loop index swapped)
void ViD::UpdateDisplayMatrixChange() {
    for (unsigned long i = 0; i < list4C04.count; i++) {
        OBJ* o = ViD_At(list4C04, i);
        ViD_OBJ* v = (ViD_OBJ*)o;
        if ((v->f18 & 0x2) == 0) {
            o->UpdateSecto();
            o->UpdateDisplayMatrix();
            v->f18 &= ~0x400UL;
            if (v->f18 & 0x200) {
                o->UpdateBVChange(0);
                v->f18 &= ~0x200UL;
            }
        }
    }
    fn_80025170(&list4C04);
}

void ViD::UpdateAllDisplayMatrix() {
    for (unsigned long i = 0; i < list40BC.count; i++) ViD_At(list40BC, i)->UpdateDisplayMatrix();
    for (unsigned long i = 0; i < list4160.count; i++) ViD_At(list4160, i)->UpdateDisplayMatrix();
}

extern "C" void fn_80072608(ViD* self, OBJ* o) {
    if (self->flag712C == 0) {
        fn_800252D8(&self->list4C18, o);
        ((ViD_OBJ*)o)->f18 |= 0x40;
    }
}

void ViD::RemoveToListObjectsRaycastMatrixChange(OBJ* o) {
    ViD_OBJ* v = (ViD_OBJ*)o;
    if (v->f18 & 0x40) {
        for (unsigned long i = 0; i < list4C18.count; i++) {
            if (o == ViD_At(list4C18, i)) {
                fn_80025548(&list4C18, i);
                break;
            }
        }
        v->f18 &= ~0x40UL;
    }
}

// NONMATCHING: 96.2% register allocation (loop index, box pointers, bounds stack slots)
void ViD::UpdateDisplayRaycastMatrixChange() {
    for (unsigned long i = 0; i < list4C18.count; i++) {
        OBJ* b = ViD_At(list4C18, i);
        if (b != 0) {
            ViD_OBJ* v = (ViD_OBJ*)b;
            if (v->p94 != 0) {
                MTH_tt_Vector3 vMin;
                MTH_tt_Vector3 vMax;
                MTH_M_VecCopy(&vMin, (MTH_tt_Vector3*)v->p94);
                MTH_M_VecCopy(&vMax, (MTH_tt_Vector3*)((char*)v->p94 + 0x10));
                fn_80114FCC(b);
                MTH_tt_Vector3* nmin = v->p94 != 0 ? (MTH_tt_Vector3*)v->p94 : 0;
                MTH_tt_Vector3* nmax = v->p94 != 0 ? (MTH_tt_Vector3*)((char*)v->p94 + 0x10) : 0;
                if (!(MTH_b_Vec3Equal(nmin, &vMin) && MTH_b_Vec3Equal(nmax, &vMax))) {
                    tree.RemoveFromTree(tree.base, b, &vMin, &vMax);
                    tree.AddToTree(tree.base, b, v->p94 != 0 ? (MTH_tt_Vector3*)v->p94 : 0,
                                   v->p94 != 0 ? (MTH_tt_Vector3*)((char*)v->p94 + 0x10) : 0);
                }
            }
            v->f18 &= ~0x40UL;
        }
    }
    fn_80025170(&list4C18);
}

long MTH_b_Vec3Equal(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    long r = 0;
    if (a->x == b->x) {
        if (a->y == b->y) {
            if (a->z == b->z) r = 1;
        }
    }
    return r;
}

template <class T, class U, int N>
void TOOkdtree<T, U, N>::RemoveFromTree(TOOkdNode* node, T* obj, const U* mn, const U* mx) {
    unsigned long w = *(unsigned long*)node;
    unsigned long tag = w & 3;
    if (tag == 3) {
        TOOvector<T*, unsigned short, 0>* leaf = (TOOvector<T*, unsigned short, 0>*)(w & ~3UL);
        unsigned long n = leaf->count;
        if (n != 0) {
            T** d = leaf->data;
            T** last = d + (n - 1);
            for (T** p = d; p <= last; p++) {
                if (*p == obj) {
                    if (p < last) *p = *last;
                    fn_80072A64(leaf, leaf->count - 1);
                    break;
                }
            }
        }
    } else {
        float split = *(float*)node;
        const float* mnf = (const float*)mn;
        const float* mxf = (const float*)mx;
        bool e2;
        bool e1;
        e1 = split > mnf[tag];
        e2 = split < mxf[tag];
        TOOkdNode* c1;
        TOOkdNode* c2;
        ComputeChildPointers(node, &c1, &c2);
        if (e1) RemoveFromTree(c1, obj, mn, mx);
        if (e2) RemoveFromTree(c2, obj, mn, mx);
    }
}

// NONMATCHING: 99.7% register allocation in the packed-word decode
template <class T, class U, int N>
void TOOkdtree<T, U, N>::ComputeChildPointers(const TOOkdNode* node, TOOkdNode** c1, TOOkdNode** c2) {
    unsigned long p = (unsigned long)node;
    unsigned long r9 = (p >> 2) & 7;
    unsigned long base = (unsigned long)this->base;
    ComputeEnc e;
    e.hi = (unsigned long)((long)(p - (r9 << 2) - base) / 32);
    e.lo = r9;
    unsigned long k = e.lo;
    if (k < 3) {
        *c1 = (TOOkdNode*)(p + ((k + 1) << 2));
        *c2 = (TOOkdNode*)(p + ((k + 1) << 2) + 4);
    } else {
        unsigned long vv = e.hi;
        unsigned long blk = base + (vv << 5);
        unsigned long w = *(unsigned long*)(blk + 0x1C);
        unsigned long mask = (1UL << (k - 3)) - 1;
        unsigned long lo = w & 0xF;
        unsigned long hi = w & ~0xFUL;
        unsigned long s = lo & mask;
        unsigned long t = (s & 0xA) >> 1;
        s = s - t;
        unsigned long a = s & 3;
        unsigned long b2 = (s >> 2) & 3;
        unsigned long off = (a + b2) << 1;
        hi = (hi >> 4) + off;
        *c1 = (TOOkdNode*)(base + (hi << 5));
        *c2 = (TOOkdNode*)((unsigned long)this->base + ((hi + 1) << 5));
    }
}

extern "C" void fn_80072A64(TOOvector<OBJ*, unsigned short, 0>* v, unsigned long n) {
    if (n > v->max) v->SetMaxSize(n);
    v->count = (unsigned short)n;
}

template <class T, class U, int N>
bool TOOvector<T, U, N>::SetMaxSize(unsigned long n) {
    if (n != max) {
        if (count > n) count = (U)n;
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * 4);
        if (n != 0 && p == 0) return false;
        data = p;
        max = (U)n;
    }
    return true;
}
