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
    void SetFlag(SnP_Reference* ref, SnP_Reference* other, unsigned long bSet, unsigned long a, unsigned long b,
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
void SnP_Reference::InflateAABBox() {
    MTH_tt_Vector3 t1, t2, t3, t4, lo, hi;
    MTH_tt_Vector3* sLo = (MTH_tt_Vector3*)((char*)this + 0x50);
    MTH_tt_Vector3* sHi = (MTH_tt_Vector3*)((char*)this + 0x5C);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t1, sLo, oldPosOffset);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t2, sHi, oldPosOffset);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t3, (MTH_tt_Vector3*)minv, posOffset);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t4, (MTH_tt_Vector3*)maxv, posOffset);
    lo.x = (float)__fsel(t3.x - t1.x, t1.x, t3.x);
    lo.y = (float)__fsel(t3.y - t1.y, t1.y, t3.y);
    lo.z = (float)__fsel(t3.z - t1.z, t1.z, t3.z);
    hi.x = (float)__fsel(t2.x - t4.x, t2.x, t4.x);
    hi.y = (float)__fsel(t2.y - t4.y, t2.y, t4.y);
    hi.z = (float)__fsel(t2.z - t4.z, t2.z, t4.z);
    {
        register char* s = (char*)this;
        register float* m = minv;
        register float x1, x0, x3, x2;
        asm {
            psq_l x0, 0(m), 0, 0; psq_l x1, 8(m), 1, 0; psq_l x2, 0x20(s), 0, 0; psq_l x3, 0x28(s), 1, 0;
            psq_st x0, 0x50(s), 0, 0; psq_st x1, 0x58(s), 1, 0; psq_st x2, 0x5C(s), 0, 0; psq_st x3, 0x64(s), 1, 0
        }
    }
    fn_80010CE0((MTH_tt_Vector3*)minv, &lo, posOffset);
    fn_80010CE0((MTH_tt_Vector3*)maxv, &hi, posOffset);
}

// the saved bounds (+0x50, +0x5C) are copied back into the box
void SnP_Reference::DeflateAABBox() {
    register char* s = (char*)this;
    register float x1, x0, x3, x2;
    asm {
        psq_l x0, 0x50(s), 0, 0; psq_l x1, 0x58(s), 1, 0; psq_l x2, 0x5C(s), 0, 0; psq_l x3, 0x64(s), 1, 0;
        psq_st x0, 0x14(s), 0, 0; psq_st x1, 0x1C(s), 1, 0; psq_st x2, 0x20(s), 0, 0; psq_st x3, 0x28(s), 1, 0
    }
}

// Sets (bSet != 0) or clears (bSet == 0) the x/y/z overlap bits selected by a/b/c of the pair (ref, other) in the bit
// pool (3 consecutive bits per pair, may straddle a word); outA gets the number of bits set before, outB after.
void SnP::SetFlag(SnP_Reference* ref, SnP_Reference* other, unsigned long bSet, unsigned long a, unsigned long b,
                  unsigned long c, unsigned short* outA, unsigned short* outB) {
    unsigned long setA, clrA;
    unsigned long k;
    if (ref->listIndex > other->listIndex) {
        k = other->key + ref->listIndex;
    } else {
        k = ref->key + other->listIndex;
    }
    setA = (bSet && a) ? 0xFFFFFFFF : 0;
    clrA = (!bSet && a) ? 0xFFFFFFFF : 0;
    k *= 3;
    unsigned long idx = k >> 5;
    k -= idx << 5;
    unsigned long* w = bitPool + idx;
    unsigned long m = 1UL << k;
    unsigned long nOld = (*w & m) != 0;
    *w |= m & setA;
    *w &= ~(m & clrA);
    unsigned long nNew = (*w & m) != 0;

    unsigned long setB = (bSet && b) ? 0xFFFFFFFF : 0;
    unsigned long clrB = (!bSet && b) ? 0xFFFFFFFF : 0;
    k++;
    if (k & 0x20) {
        w++;
        k = 0;
        m = 1;
    } else {
        m <<= 1;
    }
    nOld += (*w & m) != 0;
    *w |= m & setB;
    *w &= ~(m & clrB);
    nNew += (*w & m) != 0;

    unsigned long setC = (bSet && c) ? 0xFFFFFFFF : 0;
    unsigned long clrC = (!bSet && c) ? 0xFFFFFFFF : 0;
    k++;
    if (k & 0x20) {
        w++;
        k = 0;
        m = 1;
    } else {
        m <<= 1;
    }
    nOld += (*w & m) != 0;
    *w |= m & setC;
    *w &= ~(m & clrC);
    nNew += (*w & m) != 0;

    if (outA != 0) {
        *outA = nOld;
    }
    if (outB != 0) {
        *outB = nNew;
    }
}

// the reference's own ctor: list index a, pair key from (a, b), default boxes, cleared axis nodes
SnP_Reference::SnP_Reference(unsigned short a, unsigned short b) {
    listIndex = a;
    key = (long)(a * ((b >> 1) - 1) - 1) - ((a * (a + 1)) >> 1);
    MTH_SetDefaultBox__FP10MTH_tt_Box((MTH_tt_Box*)((char*)this + 0x08));
    MTH_SetDefaultBox__FP10MTH_tt_Box((MTH_tt_Box*)((char*)this + 0x44));
    flags68 = 0;
    ax[0].lo = 0;
    ax[0].hi = 0;
    ax[1].lo = 0;
    ax[1].hi = 0;
    ax[2].lo = 0;
    ax[2].hi = 0;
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
void SnP_Reference::SetAABBox(MTH_tt_Box* box) {
    memcpy((char*)this + 0x08, box, 0x24);
    minv[0] -= 0.01f;
    maxv[0] += 0.01f;
    minv[1] -= 0.01f;
    maxv[1] += 0.01f;
    minv[2] -= 0.01f;
    maxv[2] += 0.01f;
}

// the position offset; the six axis nodes get bit 0x20 (add the offset) set, or cleared when v is null
void SnP_Reference::SetPosOffset(const MTH_tt_Vector3* v) {
    posOffset = (MTH_tt_Vector3*)v;
    if (v != 0) {
        SnP_AxisNode* n;
        if ((n = ax[0].lo) != 0) { n->bits.flags |= 8; n->bits.flags &= 0x3FFFFFFF; }
        if ((n = ax[0].hi) != 0) { n->bits.flags |= 8; n->bits.flags &= 0x3FFFFFFF; }
        if ((n = ax[1].lo) != 0) { n->bits.flags |= 8; n->bits.flags &= 0x3FFFFFFF; }
        if ((n = ax[1].hi) != 0) { n->bits.flags |= 8; n->bits.flags &= 0x3FFFFFFF; }
        if ((n = ax[2].lo) != 0) { n->bits.flags |= 8; n->bits.flags &= 0x3FFFFFFF; }
        if ((n = ax[2].hi) != 0) { n->bits.flags |= 8; n->bits.flags &= 0x3FFFFFFF; }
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

// set/clear flag helper: inlined with clr = 0 it leaves the re-store `and rX,rX,0xFFFFFFFF` the target shows
inline void SnP_FlagSet(unsigned long& f, unsigned long set, unsigned long clr) {
    f |= set;
    f &= ~clr;
}

// RefIsDirty: sets or clears the dirty flag (bit 2) and keeps the dirty list in step.
void SnP::RefIsDirty(SnP_Reference* ref, unsigned long v) {
    if (v != 0) {
        if ((ref->flags68 & 2) == 0) {
            SnP_FlagSet(ref->flags68, 2, 0);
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
void SnP::RefIsInactive(SnP_Reference* ref, unsigned long v) {
    if (v != 0) {
        if ((ref->flags68 & 4) != 0) {
            return;
        }
        if ((ref->flags68 & 2) != 0) {
            dirtyList.bFindRemove(ref);
        }
        SnP_FlagSet(ref->flags68, 4, 0);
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
template <class T, class U, int N>
long TOOvector<T, U, N>::x_Add(T const& item) {
    bool ok;
    if (data == 0 || count == max) {
        unsigned long newMax = ((max * 3) >> 1) + 4;
        if (newMax > max * 2) {
            newMax = max * 2;
        }
        if (newMax < 4) {
            newMax = 4;
        }
        ok = SetMaxSize(newMax);
    } else {
        ok = true;
    }
    if (!ok) {
        return -1;
    }
    data[count] = item;
    SetSize(count + 1);
    return (long)count - 1;
}

template <class T, class U, int N>
bool TOOvector<T, U, N>::bFindRemove(T const& item) {
    if (count != 0) {
        T* p;
        T* last = data + (count - 1);
        for (p = data; p <= last; p++) {
            if (*p == item) {
                if (p < last) {
                    *p = *last;
                }
                SetSize(count - 1);
                return true;
            }
        }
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
// engine heap allocation (size evaluated before the heap-entry call, as in the target)
inline void* SnP_MemAlloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
}

void SnP_Manager::Create() {
    MEM_M_PushExt(1);
    list = (SnP**)SnP_MemAlloc(count << 2);
    for (unsigned short i = 0; i < count; i++) {
        list[i] = new (SnP_MemAlloc(0x44)) SnP;
        unsigned long sz;
        unsigned long found;
        switch (i) {
        case 0:
            found = 0;
            sz = 0x320;
            break;
        case 1:
            sz = fn_8002F8E4((const char*)lbl_80423F18, &found);
            if (found == 0) {
                sz = 0x400;
            }
            break;
        case 2:
            sz = fn_8002F8E4((const char*)lbl_80423F24, &found);
            if (found == 0) {
                sz = 0x80;
            }
            break;
        default:
            sz = 0x80;
            found = 1;
            break;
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

// SnP::Create: sizes the reference array; on first creation also the axis tables (one per enabled axis);
// then the list capacities and the bit pool.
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
        refs = (SnP_Reference**)SnP_MemAlloc((unsigned long)(capHi >> 1) << 2);
        memset(refs, 0, (unsigned long)(capHi >> 1) << 2);
        if (b != 0) {
            SnP_AxisTable* t = (SnP_AxisTable*)SnP_MemAlloc(0xC);
            if (t != 0) {
                t->nodes = 0;
                t->snp = this;
                t->axis = 0;
            }
            axisTab[0] = (SnP_AxisTable*)t;
            t->Init();
            capLo++;
        }
        if (c != 0) {
            SnP_AxisTable* t = (SnP_AxisTable*)SnP_MemAlloc(0xC);
            if (t != 0) {
                t->nodes = 0;
                t->snp = this;
                t->axis = 1;
            }
            axisTab[1] = (SnP_AxisTable*)t;
            t->Init();
            capLo++;
        }
        if (d != 0) {
            SnP_AxisTable* t = (SnP_AxisTable*)SnP_MemAlloc(0xC);
            if (t != 0) {
                t->nodes = 0;
                t->snp = this;
                t->axis = 2;
            }
            axisTab[2] = (SnP_AxisTable*)t;
            t->Init();
            capLo++;
        }
    }
    freeList.SetMaxSize(n >> 2);
    dirtyList.SetMaxSize(n >> 2);
    if (bitPool == 0) {
        unsigned long h = (unsigned long)capHi >> 1;
        unsigned long size = (((h * (h - 1)) >> 6) + 1) * 0xC;
        bitPool = (unsigned long*)SnP_MemAlloc(size);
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
void MEM_M_PushExt(unsigned long v) {
    unsigned long* e = (unsigned long*)fn_80007368(lbl_804A807C);
    e[9] = v;
    e[++e[8]] = v;
}

// MEM_M_PopExt: pops the extended memory stack.
void MEM_M_PopExt() {
    unsigned long* e = (unsigned long*)fn_80007368(lbl_804A807C);
    if (e[8] == 0) {
        e[9] = 0;
        e[8] = (unsigned long)-1;
    } else {
        e[9] = e[--e[8]];
    }
}

// The template constructor is defined last so that its callers (SnP_Reference, SnP) call it out of line.
template <class T, class U, int N>
TOOvector<T, U, N>::TOOvector() {
    data = 0;
    count = 0;
    max = 0;
}
