// SnP (detection reference lists, axis tables) and SnP_Manager engine functions, 0x800238F8-0x800249D0.
// Continues IO_80022608.cpp. SnP: +0x00 free list (TOOvector), +0x0C dirty list (TOOvector), +0x18 node count,
// +0x1A id, +0x1C capacity (u16), +0x1E axis count, +0x20 reference array, +0x24 bit pool (3 bits per pair),
// +0x28 axis tables [3], +0x40 flag. SnP_Reference: +0x08 box (0x24 bytes), +0x14 min[3], +0x20 max[3],
// +0x2C axis node pairs, +0x50/+0x5C saved min/max (Inflate), +0x68 flags, +0x6C overlaps, +0x78 list index,
// +0x7C pair key, +0x80 pos offset, +0x84 old pos offset.
#include "LyN/lyn.h"

class SnP;
class SnP_Reference;
class SnP_AxisTable;
class SnP_Manager;
struct SnP_AxisNode;
struct MTH_tt_Box { char pad[0x24]; };

struct SnP_NodeBits { unsigned long flags : 30; unsigned long axis : 2; };   // +0x0C, first field = MSB

struct SnP_AxisNode {
    SnP_Reference* ref;            // +0x00
    long key;                      // +0x04
    float* slot;                   // +0x08
    SnP_NodeBits bits;             // +0x0C
    void UpdateInternalValue();
};

struct SnP_AxisPair { SnP_AxisNode* lo; SnP_AxisNode* hi; };

template <class T, class U, int N>
class TOOvector {
public:
    T* data;                       // +0x00
    unsigned long count;           // +0x04
    unsigned long max;             // +0x08
    TOOvector();
    ~TOOvector();
    long x_Add(T const& item);
    bool bFindRemove(T const& item);
    bool SetMaxSize(U n);
    void SetSize(U n);
};

typedef TOOvector<SnP_Reference*, unsigned long, 0> RefVec;

class SnP_Reference {
public:
    unsigned long f00;             // +0x00
    unsigned long f04;             // +0x04
    char pad_0[0x0C];              // +0x08 box (MTH_tt_Box, 0x24 bytes, +0x08..+0x2C)
    float minv[3];                 // +0x14
    float maxv[3];                 // +0x20
    SnP_AxisPair ax[3];            // +0x2C
    char pad_2[0x68 - 0x44];       // +0x44 second box (0x24 bytes)
    unsigned long flags68;         // +0x68 (bit 0x10 = AABB inflated, bit 0x4 = inactive, bit 0x2 = dirty)
    RefVec overlaps;               // +0x6C
    unsigned short listIndex;      // +0x78
    unsigned short pad_3;          // +0x7A
    long key;                      // +0x7C
    MTH_tt_Vector3* posOffset;     // +0x80
    MTH_tt_Vector3* oldPosOffset;  // +0x84
    SnP_Reference(unsigned short a, unsigned short b);
    void AddOverlap(SnP_Reference* other);
    void Destroy();
    void InflateAABBox();
    void DeflateAABBox();
    void SetAABBox(MTH_tt_Box* box);
    void SetPosOffset(const MTH_tt_Vector3* v);
    void SetOldPosOffset(const MTH_tt_Vector3* v);
};

class SnP_AxisTable {
public:
    SnP_AxisNode* nodes;           // +0x00
    SnP* snp;                      // +0x04
    unsigned long axis;            // +0x08
    void Init();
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
    RefVec freeList;               // +0x00
    RefVec dirtyList;              // +0x0C
    unsigned short nodeCount;      // +0x18
    unsigned short id;             // +0x1A
    unsigned short capHi;          // +0x1C
    unsigned short capLo;          // +0x1E (axis count)
    SnP_Reference** refs;          // +0x20
    unsigned long* bitPool;        // +0x24
    SnP_AxisTable* axisTab[3];     // +0x28
    char pad_4[0x40 - 0x34];
    unsigned long flag40;          // +0x40
    SnP();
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
    void Create(unsigned short a, unsigned long b, unsigned long c, unsigned long d, unsigned long e,
                unsigned long f);
    void InflateAllAABBox();
    void DeflateAllAABBox();
};

class SnP_Manager {
public:
    unsigned long count;           // +0x00
    SnP** list;                    // +0x04
    static SnP_Manager* po_GetManager();
    SnP* po_GetSnP(unsigned long i) const;
    void Create();
    void OneFrame();
    void CleanAllInactiveRef();
};

void MEM_M_PushExt(unsigned long v);
void MEM_M_PopExt();
inline void* operator new(unsigned long, void* p) { return p; }   // placement new for SnP objects
extern SnP_Manager* lbl_8054DB78;
extern float lbl_8054F260;                       // 0.01f: AABB margin
extern char lbl_804A807C[0x480];                 // engine heap (free-function pool)
extern char lbl_80423F18[0x0C];                  // "SNP_SizeZDE"
extern char lbl_80423F24[0x0D];                  // "SNP_SizeMisc"
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);   // alloc
extern "C" void fn_800403C4(void* heap, void* p);                                     // free
extern "C" char* fn_80007368(void* heap);                                             // heap entry (+0x24 = user word)
extern "C" unsigned long fn_8002F8E4(const char* name, unsigned long* found);       // size from config
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void MTH_SetDefaultBox__FP10MTH_tt_Box(MTH_tt_Box* b);

// DeflateAllAABBox: restores the saved bounds of every reference in the array (up to capHi/2 entries).
void SnP::DeflateAllAABBox() {
    SnP_Reference** p = refs;
    SnP_Reference** end = refs + (capHi >> 1);
    while (p < end) {
        if (*p != 0 && ((*p)->flags68 & 0x10) != 0) {
            (*p)->DeflateAABBox();
        }
        p++;
    }
}

// InflateAABBox: the box becomes the union of the current and the saved (previous) box, shifted by the offsets.
// NONMATCHING: 26% min/max written as branches (no fsel), register allocation
void SnP_Reference::InflateAABBox() {
    MTH_tt_Vector3 t1, t2, t3, t4, lo, hi;
    MTH_tt_Vector3* sLo = (MTH_tt_Vector3*)((char*)this + 0x50);
    MTH_tt_Vector3* sHi = (MTH_tt_Vector3*)((char*)this + 0x5C);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t1, sLo, oldPosOffset);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t2, sHi, oldPosOffset);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t3, (MTH_tt_Vector3*)minv, posOffset);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t4, (MTH_tt_Vector3*)maxv, posOffset);
    float d0 = t3.x - t1.x;
    float d1 = t3.y - t1.y;
    float d2 = t3.z - t1.z;
    float d3 = t2.x - t4.x;
    float d4 = t2.y - t4.y;
    float d5 = t2.z - t4.z;
    lo.x = (d0 >= 0.0f) ? t1.x : t3.x;
    lo.y = (d1 >= 0.0f) ? t1.y : t3.y;
    lo.z = (d2 >= 0.0f) ? t1.z : t3.z;
    hi.x = (d3 >= 0.0f) ? t2.x : t4.x;
    hi.y = (d4 >= 0.0f) ? t2.y : t4.y;
    hi.z = (d5 >= 0.0f) ? t2.z : t4.z;
    {
        register char* s = (char*)this;
        register float x0, x1, x2, x3;
        asm {
            psq_l x0, 0x14(s), 0, 0; psq_l x1, 0x1C(s), 1, 0; psq_l x2, 0x20(s), 0, 0; psq_l x3, 0x28(s), 1, 0;
            psq_st x0, 0x50(s), 0, 0; psq_st x1, 0x58(s), 1, 0; psq_st x2, 0x5C(s), 0, 0; psq_st x3, 0x64(s), 1, 0
        }
    }
    fn_80010CE0((MTH_tt_Vector3*)minv, &lo, posOffset);
    fn_80010CE0((MTH_tt_Vector3*)maxv, &hi, posOffset);
}

// the saved bounds (+0x50, +0x5C) are copied back into the box
// NONMATCHING: 96% register allocation of the paired-single copy
void SnP_Reference::DeflateAABBox() {
    register char* s = (char*)this;
    register float x0, x1, x2, x3;
    asm {
        psq_l x0, 0x50(s), 0, 0; psq_l x1, 0x58(s), 1, 0; psq_l x2, 0x5C(s), 0, 0; psq_l x3, 0x64(s), 1, 0;
        psq_st x0, 0x14(s), 0, 0; psq_st x1, 0x1C(s), 1, 0; psq_st x2, 0x20(s), 0, 0; psq_st x3, 0x28(s), 1, 0
    }
}

// Sets / clears the three bits (x, y, z) of the pair (ref, other) in the bit pool; outA gets the old count, outB the new.
// NONMATCHING: 38% bit logic follows the asm (3 bits per pair, word wrap), codegen uses branches not masks
void SnP::SetFlag(SnP_Reference* ref, SnP_Reference* other, unsigned long zero, unsigned long a, unsigned long b,
                  unsigned long c, unsigned short* outA, unsigned short* outB) {
    long k;
    if (ref->listIndex > other->listIndex) {
        k = other->key + ref->listIndex;
    } else {
        k = ref->key + other->listIndex;
    }
    unsigned long t = (unsigned long)k * 3;
    unsigned long* w = bitPool + (t >> 5);
    unsigned long m = 1UL << (t & 31);
    unsigned long oldA = (*w & m) != 0;
    if (zero && a) {
        *w |= m;
    }
    if (!zero && a) {
        *w &= ~m;
    }
    unsigned long newA = (*w & m) != 0;

    unsigned long* wB = w;
    unsigned long mB;
    if (m == 0x80000000UL) {
        wB = w + 1;
        mB = 1;
    } else {
        mB = m << 1;
    }
    unsigned long oldB = (*wB & mB) != 0;
    if (zero && b) {
        *wB |= mB;
    }
    if (!zero && b) {
        *wB &= ~mB;
    }
    unsigned long newB = (*wB & mB) != 0;

    unsigned long* wC = wB;
    unsigned long mC;
    if (mB == 0x80000000UL) {
        wC = wB + 1;
        mC = 1;
    } else {
        mC = mB << 1;
    }
    unsigned long oldC = (*wC & mC) != 0;
    if (zero && c) {
        *wC |= mC;
    }
    if (!zero && c) {
        *wC &= ~mC;
    }
    unsigned long newC = (*wC & mC) != 0;

    if (outA != 0) {
        *outA = (unsigned short)(oldA + oldB + oldC);
    }
    if (outB != 0) {
        *outB = (unsigned short)(newA + newB + newC);
    }
}

// the reference's own ctor: list index a, pair key from (a, b), default boxes, cleared axis nodes
// NONMATCHING: 85% ordering of the stores
SnP_Reference::SnP_Reference(unsigned short a, unsigned short b) {
    listIndex = a;
    key = (long)(a * ((b >> 1) - 1) - 1) - ((a * (a + 1)) >> 1);
    MTH_SetDefaultBox__FP10MTH_tt_Box((MTH_tt_Box*)((char*)this + 0x08));
    MTH_SetDefaultBox__FP10MTH_tt_Box((MTH_tt_Box*)((char*)this + 0x44));
    flags68 = 0;
    for (int i = 0; i < 3; i++) {
        ax[i].lo = 0;
        ax[i].hi = 0;
    }
    posOffset = 0;
    oldPosOffset = 0;
    f00 = 0;
    f04 = 0;
}

// the overlap list is emptied
void SnP_Reference::Destroy() {
    overlaps.SetSize(0);
}

// the box is copied, then grown by the margin on every side
// NONMATCHING: 96% register allocation of the margin arithmetic
void SnP_Reference::SetAABBox(MTH_tt_Box* box) {
    memcpy((char*)this + 0x08, box, 0x24);
    float m = lbl_8054F260;
    minv[0] = minv[0] - m;
    maxv[0] = maxv[0] + m;
    minv[1] = minv[1] - m;
    maxv[1] = maxv[1] + m;
    minv[2] = minv[2] - m;
    maxv[2] = maxv[2] + m;
}

// the position offset; the six axis nodes get bit 0x20 (add the offset) set, or cleared when v is null
// NONMATCHING: 89% branch layout of the six axis-node updates
void SnP_Reference::SetPosOffset(const MTH_tt_Vector3* v) {
    posOffset = (MTH_tt_Vector3*)v;
    if (v != 0) {
        if (ax[0].lo != 0) { ax[0].lo->bits.flags |= 8; ((volatile SnP_NodeBits*)&ax[0].lo->bits)->flags = ((volatile SnP_NodeBits*)&ax[0].lo->bits)->flags; }
        if (ax[0].hi != 0) { ax[0].hi->bits.flags |= 8; ((volatile SnP_NodeBits*)&ax[0].hi->bits)->flags = ((volatile SnP_NodeBits*)&ax[0].hi->bits)->flags; }
        if (ax[1].lo != 0) { ax[1].lo->bits.flags |= 8; ((volatile SnP_NodeBits*)&ax[1].lo->bits)->flags = ((volatile SnP_NodeBits*)&ax[1].lo->bits)->flags; }
        if (ax[1].hi != 0) { ax[1].hi->bits.flags |= 8; ((volatile SnP_NodeBits*)&ax[1].hi->bits)->flags = ((volatile SnP_NodeBits*)&ax[1].hi->bits)->flags; }
        if (ax[2].lo != 0) { ax[2].lo->bits.flags |= 8; ((volatile SnP_NodeBits*)&ax[2].lo->bits)->flags = ((volatile SnP_NodeBits*)&ax[2].lo->bits)->flags; }
        if (ax[2].hi != 0) { ax[2].hi->bits.flags |= 8; ((volatile SnP_NodeBits*)&ax[2].hi->bits)->flags = ((volatile SnP_NodeBits*)&ax[2].hi->bits)->flags; }
    } else {
        if (ax[0].lo != 0) { ax[0].lo->bits.flags &= ~8UL; }
        if (ax[0].hi != 0) { ax[0].hi->bits.flags &= ~8UL; }
        if (ax[1].lo != 0) { ax[1].lo->bits.flags &= ~8UL; }
        if (ax[1].hi != 0) { ax[1].hi->bits.flags &= ~8UL; }
        if (ax[2].lo != 0) { ax[2].lo->bits.flags &= ~8UL; }
        if (ax[2].hi != 0) { ax[2].hi->bits.flags &= ~8UL; }
    }
}

// the old position offset; flag 0x10 (AABB inflated) follows it
void SnP_Reference::SetOldPosOffset(const MTH_tt_Vector3* v) {
    oldPosOffset = (MTH_tt_Vector3*)v;
    if (v != 0) {
        flags68 |= 0x10;
    } else {
        flags68 &= ~0x10UL;
    }
}

// RefIsDirty: sets or clears the dirty flag (bit 2) and keeps the dirty list in step.
// NONMATCHING: 92% branch layout of the dirty flag test
void SnP::RefIsDirty(SnP_Reference* ref, unsigned long v) {
    if (v != 0) {
        if ((ref->flags68 & 2) == 0) {
            ref->flags68 |= 2;
            if ((ref->flags68 & 4) == 0) {
                dirtyList.x_Add(ref);
            }
        }
    } else {
        if ((ref->flags68 & 2) != 0) {
            ref->flags68 &= ~2UL;
            dirtyList.bFindRemove(ref);
        }
    }
}

// RefIsInactive: sets or clears the inactive flag (bit 4) and moves the reference between the free and dirty lists.
// NONMATCHING: 94% branch layout and order of the list calls
void SnP::RefIsInactive(SnP_Reference* ref, unsigned long v) {
    if (v != 0) {
        if ((ref->flags68 & 4) != 0) {
            return;
        }
        if ((ref->flags68 & 2) != 0) {
            dirtyList.bFindRemove(ref);
        }
        ref->flags68 |= 4;
        ((RefVec*)this)->x_Add(ref);
    } else {
        if ((ref->flags68 & 4) == 0) {
            return;
        }
        if ((ref->flags68 & 2) != 0) {
            dirtyList.x_Add(ref);
        }
        ref->flags68 &= ~4UL;
        ((RefVec*)this)->bFindRemove(ref);
    }
}

// Templates (x_Add, bFindRemove) are defined after their callers (RefIsDirty, RefIsInactive): out of address order
// so that CodeWarrior does not inline them into the callers.
// UNVERIFIED: template member; the checker cannot resolve this name (comma), logic read from the asm
template <class T, class U, int N>
long TOOvector<T, U, N>::x_Add(T const& item) {
    if (data == 0 || count == max) {
        unsigned long newMax = (max * 3) >> 1;
        newMax = newMax + 4;
        if (newMax > max * 2) {
            newMax = max * 2;
        }
        if (newMax < 4) {
            newMax = 4;
        }
        if (!SetMaxSize(newMax)) {
            return -1;
        }
    }
    data[count] = item;
    SetSize(count + 1);
    return (long)count - 1;
}

// UNVERIFIED: template member; the checker cannot resolve this name (comma), logic read from the asm
template <class T, class U, int N>
bool TOOvector<T, U, N>::bFindRemove(T const& item) {
    if (count == 0) {
        return false;
    }
    T* last = data + (count - 1);
    T* p = data;
    for (unsigned long n = count; n != 0; n--) {
        if (*p == item) {
            if (p < last) {
                *p = *last;
            }
            SetSize(count - 1);
            return true;
        }
        p++;
    }
    return false;
}

// OneFrame: per manager slot, trims the free list when it is large and sorts the slots without the flag.
void SnP_Manager::OneFrame() {
    for (unsigned long i = 0; i < SnP_Manager::po_GetManager()->count; i++) {
        if (SnP_Manager::po_GetManager()->po_GetSnP(i)->freeList.count > 10) {
            SnP_Manager::po_GetManager()->po_GetSnP(i)->RemoveSomeInactiveRef(1);
        }
        if (SnP_Manager::po_GetManager()->po_GetSnP(i)->flag40 == 0) {
            SnP_Manager::po_GetManager()->po_GetSnP(i)->Sort();
        }
    }
}

// CleanAllInactiveRef: every slot removes its inactive references.
void SnP_Manager::CleanAllInactiveRef() {
    for (unsigned long i = 0; i < SnP_Manager::po_GetManager()->count; i++) {
        SnP* s = SnP_Manager::po_GetManager()->po_GetSnP(i);
        SnP_Manager::po_GetManager()->po_GetSnP(i)->RemoveSomeInactiveRef(s->freeList.count);
    }
}

// the manager singleton (created on first use, with three SnP slots)
SnP_Manager* SnP_Manager::po_GetManager() {
    if (lbl_8054DB78 == 0) {
        MEM_M_PushExt(1);
        SnP_Manager* p = (SnP_Manager*)fn_800400DC(lbl_804A807C, 8,
                                                   *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (p != 0) {
            p->count = 3;
            p->list = 0;
        }
        lbl_8054DB78 = p;
        p->Create();
        MEM_M_PopExt();
    }
    return lbl_8054DB78;
}

// Manager::Create: allocates the slot array and the SnP objects, then creates each SnP with its sizes.
// NONMATCHING: 79% switch chain for the three fixed slot sizes, register allocation
void SnP_Manager::Create() {
    MEM_M_PushExt(1);
    list = (SnP**)fn_800400DC(lbl_804A807C, count << 2,
                              *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
    for (unsigned short i = 0; i < count; i++) {
        SnP* s = new (fn_800400DC(lbl_804A807C, 0x44,
                                  *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24))) SnP;
        list[i] = s;
        unsigned long sz;
        unsigned long found = 0;
        if (i == 0) {
            sz = 0x320;
        } else if (i == 1) {
            sz = fn_8002F8E4((const char*)lbl_80423F18, &found);
            if (found == 0) {
                sz = 0x400;
            }
        } else if (i == 2) {
            sz = fn_8002F8E4((const char*)lbl_80423F24, &found);
            if (found == 0) {
                sz = 0x80;
            }
        } else {
            sz = 0x80;
        }
        list[i]->Create(i, 1, 1, 1, sz * 4, i == 0);
    }
    MEM_M_PopExt();
}

// SnP::SnP: empty lists (constructed as members), no refs, no pool, no axis tables.
SnP::SnP() {
    nodeCount = 0;
    capLo = 0;
    refs = 0;
    bitPool = 0;
    axisTab[0] = 0;
    axisTab[1] = 0;
    axisTab[2] = 0;
}

// SnP::Create: sizes the reference array, the three axis tables (one per enabled axis) and the bit pool.
// NONMATCHING: 91% register allocation of the axis-table locals
void SnP::Create(unsigned short a, unsigned long b, unsigned long c, unsigned long d, unsigned long e,
                 unsigned long f) {
    id = a;
    unsigned long n = e;
    if (n > 0xFFFF) {
        n = 0xFFFF;
    }
    capHi = (n > 8) ? (unsigned short)n : 8;
    flag40 = f;
    if (refs == 0) {
        refs = (SnP_Reference**)fn_800400DC(lbl_804A807C, (unsigned long)(capHi >> 1) << 2,
                                            *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
        memset(refs, 0, (unsigned long)(capHi >> 1) << 2);
    }
    if (b != 0) {
        SnP_AxisTable* t = (SnP_AxisTable*)fn_800400DC(lbl_804A807C, 0xC,
                                                       *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (t != 0) {
            t->nodes = 0;
            t->snp = this;
            t->axis = 0;
        }
        axisTab[0] = (SnP_AxisTable*)t;
        t->Init();
        capLo = capLo + 1;
    }
    if (c != 0) {
        SnP_AxisTable* t = (SnP_AxisTable*)fn_800400DC(lbl_804A807C, 0xC,
                                                       *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (t != 0) {
            t->nodes = 0;
            t->snp = this;
            t->axis = 1;
        }
        axisTab[1] = (SnP_AxisTable*)t;
        t->Init();
        capLo = capLo + 1;
    }
    if (d != 0) {
        SnP_AxisTable* t = (SnP_AxisTable*)fn_800400DC(lbl_804A807C, 0xC,
                                                       *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (t != 0) {
            t->nodes = 0;
            t->snp = this;
            t->axis = 2;
        }
        axisTab[2] = (SnP_AxisTable*)t;
        t->Init();
        capLo = capLo + 1;
    }
    freeList.SetMaxSize(n >> 2);
    dirtyList.SetMaxSize(n >> 2);
    if (bitPool == 0) {
        unsigned long h = capHi >> 1;
        unsigned long size = (((h * (h - 1)) >> 6) + 1) * 0xC;
        bitPool = (unsigned long*)fn_800400DC(lbl_804A807C, size,
                                              *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
        memset(bitPool, 0, size);
    }
}

// SnP_AxisTable::Init: allocates the node array (capHi * 0x10 bytes, zeroed) on first use.
void SnP_AxisTable::Init() {
    if (nodes == 0) {
        unsigned long size = (unsigned long)snp->capHi << 4;
        nodes = (SnP_AxisNode*)fn_800400DC(lbl_804A807C, size, 1);
        memset(nodes, 0, size);
    }
}

// SnP_Manager::po_GetSnP: slot i or null.
SnP* SnP_Manager::po_GetSnP(unsigned long i) const {
    if (i < count) {
        return list[i];
    }
    return 0;
}

// MEM_M_PushExt: pushes a word on the extended memory stack kept in the heap entry.
// NONMATCHING: 95% register allocation of the stack words
void MEM_M_PushExt(unsigned long v) {
    unsigned long* e = (unsigned long*)fn_80007368(lbl_804A807C);
    e[9] = v;
    e[8] = e[8] + 1;
    e[e[8]] = v;
}

// MEM_M_PopExt: pops the extended memory stack.
// NONMATCHING: 96% branch layout of the empty-stack case
void MEM_M_PopExt() {
    unsigned long* e = (unsigned long*)fn_80007368(lbl_804A807C);
    if (e[8] == 0) {
        e[9] = 0;
        e[8] = (unsigned long)-1;
    } else {
        e[8] = e[8] - 1;
        e[9] = e[e[8]];
    }
}

// The template constructor is defined last so that its callers (SnP_Reference, SnP) call it out of line.
// UNVERIFIED: template ctor; the checker cannot resolve this name (comma), logic read from the asm
template <class T, class U, int N>
TOOvector<T, U, N>::TOOvector() {
    data = 0;
    count = 0;
    max = 0;
}
