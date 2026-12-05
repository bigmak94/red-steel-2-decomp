// SnP (detection / axis-sorted reference lists) engine functions, 0x80022608-0x80023890.
// SnP_AxisNode (0x10 bytes): +0x00 SnP_Reference*, +0x04 sort key (sentinels 0x7FFFFFFD low, 0x7FFFFFFE high),
// +0x08 float* to the reference's axis value, +0x0C bits: value bits 31..2 = flags (bit 2 = low end, bit 3 = high
// end, bit 5 = add the reference offset), value bits 1..0 = axis.
// SnP_Reference: +0x14 float axis values [3], +0x2C per axis {lo, hi} node pointers, +0x6C overlap TOOvector.
// SnP_AxisTable: +0x00 nodes, +0x04 owning SnP, +0x08 axis (0..2). SnP: +0x00 TOOvector of free refs, +0x18 node count (u16).
#include "LyN/lyn.h"

class SnP;
class SnP_Reference;
struct SnP_AxisNode;

struct SnP_NodeBits { unsigned long flags : 30; unsigned long axis : 2; };   // +0x0C, first field = MSB

struct SnP_AxisNode {
    SnP_Reference* ref;            // +0x00
    long key;                      // +0x04
    float* slot;                   // +0x08
    SnP_NodeBits bits;             // +0x0C
    void UpdateInternalValue();
};

struct SnP_AxisPair { SnP_AxisNode* lo; SnP_AxisNode* hi; };

extern "C" void fn_800403C4(void* heap, void* p);   // heap free
extern char lbl_804A807C[0x480];

template <class T, class U, int N>
class TOOvector {
public:
    T* data;                       // +0x00
    unsigned long count;           // +0x04
    unsigned long max;             // +0x08
    ~TOOvector();
    bool SetMaxSize(U n);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void SetSize(U n);
};

class SnP_Reference {
public:
    unsigned long f00;             // +0x00
    unsigned long f04;             // +0x04
    char pad_0[0x0C];
    float minv[3];                 // +0x14 (low-node slots)
    float maxv[3];                 // +0x20 (high-node slots)
    SnP_AxisPair ax[3];            // +0x2C
    char pad_2[0x68 - 0x2C - 3 * 8];
    unsigned long flags68;         // +0x68 (bit 0x10 = AABB inflated, bit 0x4 = sorted)
    TOOvector<SnP_Reference*, unsigned long, 0> overlaps;   // +0x6C
    unsigned short listIndex;      // +0x78 slot in SnP::refs (0xFFFF = none)
    char pad_3[0x80 - 0x7A];
    float* posOffset;              // +0x80 MTH_tt_Vector3* (ref offset, indexed by axis)
    void AddOverlap(SnP_Reference* other);
    void Destroy();
    void InflateAABBox();
    void DeflateAABBox();
    void SetPosOffset(const MTH_tt_Vector3* v);
    void SetOldPosOffset(const MTH_tt_Vector3* v);
};

class SnP_AxisTable {
public:
    SnP_AxisNode* nodes;           // +0x00
    SnP* snp;                      // +0x04
    unsigned long axis;            // +0x08
    void AttachRef(SnP_Reference* ref);
    void DetachRef(SnP_Reference* ref);
    void ComputeOverlapDown(SnP_AxisNode* a, SnP_AxisNode* b);
    void ComputeOverlapUp(SnP_AxisNode* a, SnP_AxisNode* b);
    void SortNodeDown(SnP_AxisNode* n);
    void SortNodeUp(SnP_AxisNode* n);
    void ShiftMemDown(SnP_AxisNode* a, SnP_AxisNode* b);
    void ShiftMemUp(SnP_AxisNode* a, SnP_AxisNode* b);
    void SortRef(SnP_Reference* ref);
    void Sort();
};

class SnP {
public:
    SnP_Reference** freeData;      // +0x00 TOOvector<SnP_Reference*,Ul,0>
    unsigned long freeCount;       // +0x04
    char pad_0[0x4];
    SnP_Reference** dirtyData;     // +0x0C dirty list (TOOvector-like: data, count)
    unsigned long dirtyCount;      // +0x10
    char pad_0b[0x4];
    unsigned short nodeCount;      // +0x18
    unsigned short pad_1;          // +0x1A
    unsigned short capHi;          // +0x1C
    unsigned short capLo;          // +0x1E
    SnP_Reference** refs;          // +0x20
    char pad_2[0x28 - 0x24];
    SnP_AxisTable* axisTab[3];     // +0x28
    SnP_Reference* po_GetFreeReference();
    void SetFlag(SnP_Reference* ref, SnP_Reference* other, unsigned long zero, unsigned long a, unsigned long b,
                 unsigned long c, unsigned short* outA, unsigned short* outB);
    void RefIsInactive(SnP_Reference* ref, unsigned long v);
    void RefIsDirty(SnP_Reference* ref, unsigned long v);
    void RemoveRefFromAllDetectionLists(SnP_Reference* ref);
    void RemoveSomeInactiveRef(unsigned long n);
    void DestroyRef(SnP_Reference* ref, unsigned long flag);
    void SortRef(SnP_Reference* ref);
    void SortDirtyRef();
    void Sort();
    void InflateAllAABBox();
    void DeflateAllAABBox();
};

extern "C" void fn_802AB9F8(void* dst, void* src, unsigned long n);       // memmove
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_80022EB4(SnP_Reference* a, SnP_Reference* b);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);   // alloc
extern "C" void* fn_802CC540(unsigned long a);
extern "C" void* __ct__13SnP_ReferenceFUsUs(void* self, unsigned short a, unsigned short b);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // realloc



// AttachRef: the reference gets a low node at index count and a high node at count+1 (two new nodes).
void SnP_AxisTable::AttachRef(SnP_Reference* ref) {
    SnP_AxisNode* lo = nodes + snp->nodeCount;
    lo->bits.flags = 0;
    lo->bits.axis = axis;
    lo->slot = &ref->minv[axis];
    lo->bits.flags |= 1;
    lo->bits.flags &= 0x3FFFFFFF;   // no-op re-store of the flags (kept for the match)
    lo->ref = ref;
    lo->key = 0x7FFFFFFD;
    ref->ax[axis].lo = lo;

    SnP_AxisNode* hi = nodes + (unsigned short)(snp->nodeCount + 1);
    hi->bits.flags = 0;
    hi->bits.axis = axis;
    hi->slot = &ref->maxv[axis];
    hi->bits.flags |= 2;
    hi->bits.flags &= 0x3FFFFFFF;
    hi->ref = ref;
    hi->key = 0x7FFFFFFE;
    ref->ax[axis].hi = hi;
}

// DetachRef: removes the low node (index i) and the high node of the reference from this axis, shifting the
// nodes above them down; the references whose nodes moved get their lo/hi node pointers moved down by one node.
void SnP_AxisTable::DetachRef(SnP_Reference* ref) {
    SnP_AxisNode* p;
    unsigned long count = snp->nodeCount;
    SnP_AxisNode* last = nodes + count - 1;
    unsigned long i = ref->ax[axis].lo - nodes;
    if (i <= count - 1) {
        p = nodes + i;
        fn_802AB9F8(p, p + 1, (count - i - 1) * 16);
        for (; p < last; p++) {
            if (p->bits.flags & 1) {
                p->ref->ax[axis].lo = p->ref->ax[axis].lo - 1;
            } else {
                p->ref->ax[axis].hi = p->ref->ax[axis].hi - 1;
            }
        }
    }
    count = count - 1;
    last = nodes + count - 1;
    i = ref->ax[axis].hi - nodes;
    if (i != count - 1) {
        p = nodes + i;
        fn_802AB9F8(p, p + 1, (count - i - 1) * 16);
        for (; p < last; p++) {
            if (p->bits.flags & 1) {
                p->ref->ax[axis].lo = p->ref->ax[axis].lo - 1;
            } else {
                p->ref->ax[axis].hi = p->ref->ax[axis].hi - 1;
            }
        }
    }
}

SnP_Reference* SnP::po_GetFreeReference() {
    if (freeCount != 0) {
        SnP_Reference* r = freeData[0];
        RefIsInactive(r, 0);
        r->SetPosOffset(0);
        r->SetOldPosOffset(0);
        r->f00 = 0;
        r->f04 = 0;
        RefIsDirty(r, 1);
        return r;
    }
    SnP_Reference** p = refs;
    SnP_Reference** end = refs + (capHi >> 1);
    while (*p != 0 && p < end) {
        p++;
    }
    unsigned long* t = (unsigned long*)fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long k = (t != 0) ? t[*(unsigned long*)(heap + 0x388)] : 0;
    void* mem = fn_800400DC(heap, 0x88, *(unsigned long*)(heap + k * 0x2C + 0x3C));
    if (mem != 0) {
        mem = __ct__13SnP_ReferenceFUsUs(mem, (unsigned short)(p - refs), capHi);
    }
    *p = (SnP_Reference*)mem;
    if (axisTab[0] != 0) {
        axisTab[0]->AttachRef(*p);
    }
    if (axisTab[1] != 0) {
        axisTab[1]->AttachRef(*p);
    }
    if (axisTab[2] != 0) {
        axisTab[2]->AttachRef(*p);
    }
    nodeCount = nodeCount + 2;
    RefIsDirty(*p, 1);
    return *p;
}

// Ends every overlap of ref with the other live references (SetFlag clears their pair flags; a pair that was
// overlapping on all active axes, out == capLo, is removed from both overlap lists).
void SnP::RemoveRefFromAllDetectionLists(SnP_Reference* ref) {
    for (unsigned short i = 0; i < (capHi >> 1); i++) {
        if (ref->listIndex != i && refs[i] != 0) {
            unsigned short out;
            SetFlag(ref, refs[i], 0, axisTab[0] != 0, axisTab[1] != 0, axisTab[2] != 0, &out, 0);
            if (out == capLo) {
                fn_80022EB4(refs[i], ref);
                fn_80022EB4(ref, refs[i]);
            }
        }
    }
}

void SnP::RemoveSomeInactiveRef(unsigned long n) {
    while (n != 0 && freeCount != 0) {
        DestroyRef(freeData[0], 1);
        n--;
    }
}

void SnP::DestroyRef(SnP_Reference* ref, unsigned long flag) {
    if (ref != 0) {
        if (flag != 0) {
            RefIsInactive(ref, 0);
            RefIsDirty(ref, 0);
            RemoveRefFromAllDetectionLists(ref);
            if (axisTab[0] != 0) {
                axisTab[0]->DetachRef(ref);
            }
            if (axisTab[1] != 0) {
                axisTab[1]->DetachRef(ref);
            }
            if (axisTab[2] != 0) {
                axisTab[2]->DetachRef(ref);
            }
            nodeCount = nodeCount - 2;
            refs[ref->listIndex] = 0;
            ref->listIndex = 0xFFFF;
            ref->Destroy();
            if (ref != 0) {
                ref->overlaps.~TOOvector();
                fn_800403C4(lbl_804A807C, ref);
            }
        } else {
            RefIsInactive(ref, 1);
        }
    }
}

// TOOvector<SnP_Reference*,Ul,0>: dynamic array; the free-function pool is lbl_804A807C
template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    if (max != 0) {
        if (count != 0) {
            count = 0;
        }
        data = (T*)fn_800404E8(lbl_804A807C, data, 0);
        max = 0;
    }
    data = 0;
}

void SnP_Reference::AddOverlap(SnP_Reference* other) {
    bool ok;
    if (overlaps.data == 0 || overlaps.count == overlaps.max) {
        unsigned long newMax = overlaps.max;
        unsigned long lim = overlaps.max * 2;
        newMax = ((overlaps.max * 3) >> 1) + 4;
        if (newMax > lim) {
            newMax = lim;
        }
        if (newMax < 4) {
            newMax = 4;
        }
        ok = overlaps.SetMaxSize(newMax);
    } else {
        ok = true;
    }
    if (ok) {
        overlaps.data[overlaps.count] = other;
        overlaps.SetSize(overlaps.count + 1);
    }
}

template <class T, class U, int N>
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

template <class T, class U, int N>
void TOOvector<T, U, N>::SetSize(U n) {
    if (n > max) {
        SetMaxSize(n);
    }
    count = n;
}

// removes 'other' from this overlap list (swap with last)
extern "C" void fn_80022EB4(SnP_Reference* self, SnP_Reference* other) {
    if (self->overlaps.count == 0) {
        return;
    }
    SnP_Reference** last = self->overlaps.data + (self->overlaps.count - 1);
    for (SnP_Reference** p = self->overlaps.data; p <= last; p++) {
        if (*p == other) {
            if (p < last) {
                *p = *last;
            }
            self->overlaps.SetSize(self->overlaps.count - 1);
            return;
        }
    }
}

// ComputeOverlapDown: node a (moving down) passes node b; a low end passing a high end starts an overlap of
// the two references, a high end passing a low end ends it. Then a's node pointer moves up one node.
void SnP_AxisTable::ComputeOverlapDown(SnP_AxisNode* a, SnP_AxisNode* b) {
    unsigned long aHigh;
    SnP_Reference* ar;
    SnP_Reference* br;
    unsigned long bHigh;
    aHigh = (a->bits.flags & 1) == 0;
    bHigh = (b->bits.flags & 1) == 0;
    ar = a->ref;
    br = b->ref;
    if (!bHigh && aHigh) {
        unsigned short out;
        snp->SetFlag(ar, br, 1, axis == 0, axis == 1, axis == 2, 0, &out);
        if (out == snp->capLo) {
            ar->AddOverlap(br);
            br->AddOverlap(ar);
        }
    } else if (bHigh && !aHigh) {
        unsigned short out;
        snp->SetFlag(ar, br, 0, axis == 0, axis == 1, axis == 2, &out, 0);
        if (out == snp->capLo) {
            fn_80022EB4(ar, br);
            fn_80022EB4(br, ar);
        }
    }
    SnP_AxisNode** s = &ar->ax[axis].lo + aHigh;
    *s = *s + 1;
}

// ComputeOverlapUp: same overlap toggling; then b's node pointer moves down one node.
void SnP_AxisTable::ComputeOverlapUp(SnP_AxisNode* a, SnP_AxisNode* b) {
    unsigned long bHigh;
    SnP_Reference* ar;
    SnP_Reference* br;
    unsigned long aHigh;
    aHigh = (a->bits.flags & 1) == 0;
    bHigh = (b->bits.flags & 1) == 0;
    ar = a->ref;
    br = b->ref;
    if (!bHigh && aHigh) {
        unsigned short out;
        snp->SetFlag(ar, br, 1, axis == 0, axis == 1, axis == 2, 0, &out);
        if (out == snp->capLo) {
            ar->AddOverlap(br);
            br->AddOverlap(ar);
        }
    } else if (bHigh && !aHigh) {
        unsigned short out;
        snp->SetFlag(ar, br, 0, axis == 0, axis == 1, axis == 2, &out, 0);
        if (out == snp->capLo) {
            fn_80022EB4(ar, br);
            fn_80022EB4(br, ar);
        }
    }
    SnP_AxisNode** s = &br->ax[axis].lo + bHigh;
    *s = *s - 1;
}

// Sorting helpers: the key of a node is its axis value scaled by 100 (clamped to +-2e7).
void SnP_AxisNode::UpdateInternalValue() {
    float v;
    if ((bits.flags & 8) != 0) {
        v = *slot + ((float*)ref->posOffset)[bits.axis];
    } else {
        v = *slot;
    }
    if (v > 20000000.0) {
        key = 0x7FFFFFFF;
    } else if (v < -20000000.0) {
        key = 0x80000000;
    } else {
        v *= 100.0f;
        key = (long)v;
    }
}

void SnP_AxisTable::SortNodeDown(SnP_AxisNode* n) {
    SnP_AxisNode* p = n;
    do {
        p--;
        ComputeOverlapDown(p, n);
    } while (p > nodes && (p - 1)->key > n->key && (p - 1)->ref != n->ref);
    ShiftMemDown(n, p);
}

void SnP_AxisTable::SortNodeUp(SnP_AxisNode* n) {
    SnP_AxisNode* last = nodes + snp->nodeCount - 1;
    SnP_AxisNode* p = n;
    do {
        p++;
        ComputeOverlapUp(n, p);
    } while (p < last && (p + 1)->key < n->key && (p + 1)->ref != n->ref);
    ShiftMemUp(n, p);
}

// ShiftMemDown: moves node n down to index p (nodes p..n-1 move up by one).
void SnP_AxisTable::ShiftMemDown(SnP_AxisNode* n, SnP_AxisNode* p) {
    SnP_AxisNode tmp;
    memcpy(&tmp, n, 16);
    long k = (n - p);
    fn_802AB9F8(p + 1, p, k * 16);
    memcpy(p, &tmp, 16);
    SnP_AxisNode** s = (SnP_AxisNode**)&p->ref->ax[axis] + (((p->bits.flags & 1) == 0) ? 1 : 0);
    *s = (SnP_AxisNode*)((char*)*s - k * 16);
}

// ShiftMemUp: moves node n up to index p (nodes n+1..p move down by one).
void SnP_AxisTable::ShiftMemUp(SnP_AxisNode* n, SnP_AxisNode* p) {
    SnP_AxisNode tmp;
    memcpy(&tmp, n, 16);
    long k = (p - n);
    fn_802AB9F8(n, n + 1, k * 16);
    memcpy(p, &tmp, 16);
    SnP_AxisNode** s = (SnP_AxisNode**)&p->ref->ax[axis] + (((p->bits.flags & 1) == 0) ? 1 : 0);
    *s = (SnP_AxisNode*)((char*)*s + k * 16);
}

void SnP_AxisTable::SortRef(SnP_Reference* ref) {
    bool moved = false;
    SnP_AxisNode* n = ref->ax[axis].lo;
    n->UpdateInternalValue();
    SnP_AxisNode* prev = (n != nodes) ? n - 1 : 0;
    if (prev != 0 && prev->key > n->key) {
        SortNodeDown(n);
        moved = true;
    }
    n = ref->ax[axis].hi;
    n->UpdateInternalValue();
    SnP_AxisNode* next = (n != nodes + snp->nodeCount - 1) ? n + 1 : 0;
    if ((n - 1)->key > n->key) {
        SortNodeDown(n);
    } else if (next != 0 && next->key < n->key) {
        SortNodeUp(n);
    }
    if (!moved) {
        SnP_AxisNode* lo = ref->ax[axis].lo;
        if ((lo + 1)->key < lo->key) {
            SortNodeUp(lo);
        }
    }
}

// AxisTable insertion sort: nodes are kept ordered by key; refs without the sorted flag get their key refreshed.
void SnP_AxisTable::Sort() {
    unsigned long count = snp->nodeCount;
    if (count == 0) {
        return;
    }
    SnP_AxisNode* last;
    SnP_AxisNode* p = nodes;
    last = nodes + count - 1;
    if ((p->ref->flags68 & 4) == 0) {
        p->UpdateInternalValue();
    }
    while (p < last) {
        p++;
        SnP_AxisNode* q = p;
        if ((p->ref->flags68 & 4) == 0) {
            p->UpdateInternalValue();
        }
        while (q != nodes && p->key < (q - 1)->key && p->ref != (q - 1)->ref) {
            q--;
            ComputeOverlapDown(q, p);
        }
        if (q != p) {
            ShiftMemDown(p, q);
        }
    }
}

void SnP::SortRef(SnP_Reference* ref) {
    if (ref->flags68 & 0x10) {
        ref->InflateAABBox();
    }
    if (axisTab[0] != 0) {
        axisTab[0]->SortRef(ref);
    }
    if (axisTab[1] != 0) {
        axisTab[1]->SortRef(ref);
    }
    if (axisTab[2] != 0) {
        axisTab[2]->SortRef(ref);
    }
    if (ref->flags68 & 0x10) {
        ref->DeflateAABBox();
    }
}

void SnP::SortDirtyRef() {
    while (dirtyCount != 0) {
        SnP_Reference* ref = dirtyData[0];
        SortRef(ref);
        RefIsDirty(ref, 0);
    }
}

void SnP::Sort() {
    InflateAllAABBox();
    if (axisTab[0] != 0) {
        axisTab[0]->Sort();
    }
    if (axisTab[1] != 0) {
        axisTab[1]->Sort();
    }
    if (axisTab[2] != 0) {
        axisTab[2]->Sort();
    }
    DeflateAllAABBox();
}

void SnP::InflateAllAABBox() {
    SnP_Reference** p = refs;
    SnP_Reference** end = refs + (capHi >> 1);
    while (p < end) {
        if (*p != 0 && ((*p)->flags68 & 0x10) != 0) {
            (*p)->InflateAABBox();
        }
        p++;
    }
}

