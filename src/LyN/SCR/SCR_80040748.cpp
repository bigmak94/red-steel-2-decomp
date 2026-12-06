// Memory manager front end (MEM_Manager_Concrete_WII alloc/free by thread heap) and the pool side of MEM_Heap.
// Pool record (0x2F0 bytes, pool i lives at heap end - (i+1)*0x2F0): 0x000 element data, 0x2D0 free bitmap
// (6 words, MSB first, 1 = free slot), 0x2E8 prev link (27 bits, value << 5), 0x2EC next link (27 bits << 5)
// with the element size class ((size-4)/4) in the low 5 bits. Link value 0x07FFFFFF = none.
// Heap: +0x14A0 pool count, +0x14A4 current (open) pool, +0x14A8 full-pool list, +0x14AC per size class pool index.
#include "LyN/lyn.h"

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_80024D20(void* lock);                                // lock
extern "C" void fn_80024D24(void* lock);                                // unlock
extern "C" long fn_8004037C();                                          // current thread flags
extern "C" long fn_80040424(char* self, void* p);                       // heap index owning p
extern "C" void fn_8004178C(void* heap, void* p);                       // remove allocated block (empty in target)
extern long lbl_8054D108;                                               // default heap index

#define MEM_NIL 0x07FFFFFFul
#define MEM_POOL_SIZE 0x2F0ul
// pool record at heap end - (idx+1)*0x2F0, or 0 for the NIL index (the target does not check the 0 case)
#define MEM_POOL_AT(end, idx) (((idx) == MEM_NIL) ? (MEM_Pool*)0 : (MEM_Pool*)((end) - ((idx) + 1) * MEM_POOL_SIZE))

struct MEM_FreeBlock {
    unsigned long hdr;                                                  // +0x00
    MEM_FreeBlock* prev;                                                // +0x04
    MEM_FreeBlock* next;                                                // +0x08
};

struct MEM_Link {
    unsigned long idx : 27;                                             // MSB first
    unsigned long low : 5;
};

struct MEM_Pool {
    char data[0x2D0];                                                   // +0x000 elements
    unsigned long bits[6];                                              // +0x2D0 free bitmap
    MEM_Link prev;                                                      // +0x2E8 prev index (27 bits)
    MEM_Link next;                                                      // +0x2EC next index (27 bits) | size class

    void SetSize(unsigned long size);
    unsigned long GetEmptyFlag(unsigned long idx);
    unsigned long u_GetFirstFreeIndex();
    bool b_IsPoolEmpty();
    bool b_IsPoolFull();
};

struct MEM_Heap {
    unsigned long m_base;                                               // +0x00
    unsigned long m_top;                                                // +0x04 tmp top
    unsigned long m_poolLo;                                             // +0x08 lowest pool base
    unsigned long m_end;                                                // +0x0C
    MEM_FreeBlock* m_heads[1276];                                       // +0x10
    unsigned long m_bitmap[40];                                         // +0x1400
    unsigned long m_poolCount;                                          // +0x14A0
    unsigned long m_curPool;                                            // +0x14A4
    unsigned long m_fullPool;                                           // +0x14A8
    unsigned long m_stat[18];                                           // +0x14AC per size class

    void* p_Alloc(unsigned long size);
    void* p_AllocAlign(unsigned long size, unsigned long align);
    void* p_AllocInPools(unsigned long size);
    void FreeInPools(void* p);
    void MovePool(unsigned long idx, unsigned long* a, unsigned long* b);
    void* p_ReallocInPlace(void* p, unsigned long size);
    void* p_Realloc(void* p, unsigned long size);
    void Free(void* p);
    unsigned long uUserToAllocSize(unsigned long size);
    unsigned long uGetUserSizeFromUserAddress(void* p);
    void AddFreeBlock(void* p, unsigned long size);
    void* pAddAllocBlock(void* p, unsigned long size, unsigned long userSize, unsigned long a, unsigned long b);
    MEM_FreeBlock* pSearchFreeBlock(unsigned long size);
    void RemoveFreeBlock(MEM_FreeBlock* blk);
    void* pMoveTmpPointer(long delta);
};

class MEM_Manager_Concrete_WII {
public:
    void FreeNoDebug(void* p);
};

// MEM_Manager_Concrete_WII::p_AllocNoDebug: pick this thread's heap (flags bit 0 -> heap 0, bit 1 -> heap 1,
// else the default index), allocate there, fall back to the other heap unless flags bit 2 is set.
extern "C" void* fn_80040748(char* self, unsigned long size) {
    if (size == 0) {
        return 0;
    }
    fn_80024D20(self);
    long flags = fn_8004037C();
    long h;
    if (flags & 1) {
        h = 0;
    } else {
        h = lbl_8054D108;
        if (flags & 2) {
            h = 1;
        }
    }
    void* p = ((MEM_Heap*)(self + h * 0x14F4 + 0x38C))->p_Alloc(size);
    if (p == 0 && (flags & 4) == 0) {
        p = ((MEM_Heap*)(self + (1 - h) * 0x14F4 + 0x38C))->p_Alloc(size);
    }
    fn_80024D24(self);
    return p;
}

// MEM_Manager_Concrete_WII::FreeNoDebug: free through the heap that owns p.
void MEM_Manager_Concrete_WII::FreeNoDebug(void* p) {
    fn_80024D20(this);
    if (p != 0) {
        long h = fn_80040424((char*)this, p);
        ((MEM_Heap*)((char*)this + h * 0x14F4 + 0x38C))->Free(p);
    }
    fn_80024D24(this);
}

// MEM_Heap::p_AllocInPools: small blocks (<= 0x48) from the open pool of their size class; opens a new pool
// from the tmp area when none is open.
// NONMATCHING: 93.2% logic exact; the new-pool branch and the register assignment differ
void* MEM_Heap::p_AllocInPools(unsigned long size) {
    unsigned long* slot = &m_stat[(size - 4) >> 2];
    unsigned long pidx = *slot;
    MEM_Pool* pool = MEM_POOL_AT(m_end, pidx);
    if (pool == 0) {
        if (m_curPool == MEM_NIL && m_poolCount < 0x7FFFFFE && m_top == m_poolLo) {
            MEM_Pool* np = (MEM_Pool*)pMoveTmpPointer(-0x2F0);
            if (np != 0) {
                m_poolLo = m_top;
                m_curPool = (m_end - (m_top + 1)) / MEM_POOL_SIZE;
                m_poolCount = m_poolCount + 1;
                np->SetSize(size);
                np->next.idx = MEM_NIL;
                np->prev.idx = MEM_NIL;
            }
        }
        if (m_curPool == MEM_NIL) {
            return 0;
        }
        MovePool(m_curPool, slot, &m_curPool);
        pool = MEM_POOL_AT(m_end, *slot);
        pool->SetSize(size);
    }
    unsigned long idx = pool->u_GetFirstFreeIndex();
    pidx = *slot;
    pool->bits[idx >> 5] &= ~(1ul << (idx & 31));
    if (pool->b_IsPoolFull()) {
        MovePool(pidx, &m_fullPool, slot);
    }
    return (char*)pool + idx * (((pool->next.low) << 2) + 4);
}

// MEM_Heap::FreeInPools: return a pool slot; the pool moves between the open, full and stat lists.
// NONMATCHING: 91.9% logic exact; the slot divide and the empty-pool loop are laid out differently
void MEM_Heap::FreeInPools(void* p) {
    unsigned long pidx = (m_end - ((unsigned long)p + 1)) / MEM_POOL_SIZE;
    MEM_Pool* pool = MEM_POOL_AT(m_end, pidx);
    unsigned long cls = pool->next.low;
    if (pool->b_IsPoolFull()) {
        MovePool(pidx, &m_stat[cls], &m_fullPool);
    }
    unsigned long slot = ((unsigned long)p - (unsigned long)pool) / ((cls << 2) + 4);
    pool->bits[slot >> 5] |= 1ul << (slot & 31);
    if (pool->b_IsPoolEmpty()) {
        MovePool(pidx, &m_curPool, &m_stat[cls]);
        if (m_poolLo == m_top) {
            unsigned long top = m_poolLo;
            while (top < m_end && ((MEM_Pool*)top)->b_IsPoolEmpty()) {
                unsigned long tmp = MEM_NIL;
                MovePool(m_poolCount - 1, &tmp, &m_curPool);
                m_poolCount = m_poolCount - 1;
                top = (unsigned long)pMoveTmpPointer(0x2F0);
            }
            m_poolLo = m_top;
        }
    }
}

// MEM_Heap::MovePool: unlink pool idx from the list headed by *b (when it is the head) or from its neighbours,
// then push it on the front of the list headed by *a.
// NONMATCHING: 98.3% logic exact; in the tail branch the target loads m_end before the prev field, we load prev first
void MEM_Heap::MovePool(unsigned long idx, unsigned long* a, unsigned long* b) {
    MEM_Pool* pl = MEM_POOL_AT(m_end, idx);
    if (*b == idx) {
        *b = pl->next.idx;
        unsigned long nx = pl->next.idx;
        if (nx != MEM_NIL) {
            MEM_Pool* pn = MEM_POOL_AT(m_end, nx);
            pn->prev.idx = MEM_NIL;
        }
    } else {
        unsigned long pv = pl->prev.idx;
        unsigned long nx = pl->next.idx;
        MEM_Pool* pp = MEM_POOL_AT(m_end, pv);
        pp->next.idx = nx;
        if (pl->next.idx != MEM_NIL) {
            MEM_Pool* pn = MEM_POOL_AT(m_end, pl->next.idx);
            pn->prev.idx = pl->prev.idx;
        }
    }
    unsigned long h = *a;
    if (h != MEM_NIL) {
        MEM_Pool* ph = MEM_POOL_AT(m_end, h);
        ph->prev.idx = idx;
    }
    pl->next.idx = *a;
    pl->prev.idx = MEM_NIL;
    *a = idx;
}

// MEM_Pool::GetEmptyFlag: mask of the valid slots of bitmap word idx (-1 for words before the last one).
// NONMATCHING: 88.3% logic exact; the target folds the mask into subic/subfe with no extra and, ours keeps an extra and
unsigned long MEM_Pool::GetEmptyFlag(unsigned long idx) {
    unsigned long elem = (next.low << 2) + 4;
    unsigned long cnt = 0x2D0 / elem;
    unsigned long w = cnt >> 5;
    if (idx < w) {
        return 0xFFFFFFFF;
    }
    unsigned long sh = ((idx + 1) << 5) - cnt;
    unsigned long mask = (idx == w) ? 0xFFFFFFFFul : 0ul;
    return (0xFFFFFFFFul >> sh) & mask;
}

// MEM_Pool::SetSize: element size class from size, then the free bitmap for the 6 words.
// NONMATCHING: 95.4% logic exact; loop register allocation differs
void MEM_Pool::SetSize(unsigned long size) {
    next.low = ((size - 4) >> 2) & 0x1F;
    for (unsigned long i = 0; i < 6; i++) {
        bits[i] = GetEmptyFlag(i);
    }
}

// MEM_Pool::u_GetFirstFreeIndex: index of the first set (free) bit over the 6 words, MSB first; -1 if none.
unsigned long MEM_Pool::u_GetFirstFreeIndex() {
    for (unsigned long i = 0; i < 6; i++) {
        register unsigned long v = bits[i];
        if (v != 0) {
            register unsigned long n;
            asm {
                cntlzw n, v
            }
            return ((i + 1) << 5) - 1 - n;
        }
    }
    return 0xFFFFFFFF;
}

// MEM_Pool::b_IsPoolEmpty: every bitmap word equals its GetEmptyFlag (all slots free).
// NONMATCHING: 97.9% logic exact; the short-circuit compare chain orders the GetEmptyFlag call differently
bool MEM_Pool::b_IsPoolEmpty() {
    bool ok = true;
    for (unsigned long i = 0; i < 6; i++) {
        ok = ok && (bits[i] == GetEmptyFlag(i));
    }
    return ok;
}

// MEM_Pool::b_IsPoolFull: every bitmap word is zero (no free slot).
bool MEM_Pool::b_IsPoolFull() {
    bool ok = true;
    for (unsigned long i = 0; i < 6; i++) {
        ok = ok && (bits[i] == 0);
    }
    return ok;
}

// MEM_Heap::uUserToAllocSize: user size rounded to 4, plus the 4-byte header, at least 0x10.
unsigned long MEM_Heap::uUserToAllocSize(unsigned long size) {
    unsigned long s = ((size + 3) & ~3ul) + 4;
    if (s < 0x10) {
        return 0x10;
    }
    return s;
}

// MEM_Heap::p_Alloc: small blocks from the pools, else a free block from the bins (split when the rest is >= 0x10).
// NONMATCHING: 92.1% logic exact; register/branch layout of the size-class and fallback paths differs
void* MEM_Heap::p_Alloc(unsigned long size) {
    if (size == 0) {
        return 0;
    }
    unsigned long rs = (size + 3) & ~3ul;
    if (rs <= 0x48) {
        void* p = p_AllocInPools(rs);
        if (p != 0) {
            return p;
        }
    }
    unsigned long us = uUserToAllocSize(size);
    MEM_FreeBlock* blk = pSearchFreeBlock(us);
    if (blk == 0) {
        return 0;
    }
    unsigned long bs = (blk->hdr & 0x7FFFFFFF) << 2;
    if (bs - us < 0x10) {
        us = bs;
    } else {
        AddFreeBlock((char*)blk + us, bs - us);
    }
    return pAddAllocBlock(blk, us, size, 0, 0);
}

// MEM_Heap::Free: pool pointers go to FreeInPools; otherwise merge with free neighbours and rebin.
// NONMATCHING: 91.4% logic exact; the block merge tail is laid out differently
void MEM_Heap::Free(void* p) {
    if (p == 0) {
        return;
    }
    if ((unsigned long)p >= m_poolLo) {
        FreeInPools(p);
        return;
    }
    unsigned long* hp = (unsigned long*)((char*)p - 4);
    fn_8004178C(this, hp);
    unsigned long* blk = hp;
    unsigned long sz = (*hp & 0x1FFFFFF) << 2;
    if (*hp & 0x40000000) {
        blk = (unsigned long*)hp[-1];
        RemoveFreeBlock((MEM_FreeBlock*)blk);
        sz += (*blk & 0x7FFFFFFF) << 2;
    }
    unsigned long* nxt = (unsigned long*)((char*)hp + ((*hp & 0x1FFFFFF) << 2));
    if (*nxt >> 31) {
        RemoveFreeBlock((MEM_FreeBlock*)nxt);
        sz += (*nxt & 0x7FFFFFFF) << 2;
    }
    AddFreeBlock(blk, sz);
}

// MEM_Heap::p_ReallocInPlace: shrink or grow the block at p inside its own space; NULL if it is too small.
void* MEM_Heap::p_ReallocInPlace(void* p, unsigned long size) {
    unsigned long* hp;
    unsigned long us = uUserToAllocSize(size);
    hp = (unsigned long*)((char*)p - 4);
    unsigned long cur = (*hp & 0x1FFFFFF) << 2;
    if (cur >= us) {
        if (cur < us + 0x10) {
            return p;
        }
        fn_8004178C(this, hp);
        char* tail = (char*)hp + us;
        cur = (*hp & 0x1FFFFFF) << 2;
        unsigned long rem;
        unsigned long* nxt = (unsigned long*)((char*)hp + cur);
        rem = cur - us;
        if (*nxt >> 31) {
            RemoveFreeBlock((MEM_FreeBlock*)nxt);
            rem += (*nxt & 0x7FFFFFFF) << 2;
        }
        AddFreeBlock(tail, rem);
        return pAddAllocBlock(hp, us, size, (*hp >> 30) & 1, 0);
    }
    return 0;
}

// MEM_Heap::p_Realloc: in place for heap blocks when possible, else allocate, copy the smaller size, free.
// NONMATCHING: 90.9% logic exact; register allocation of the old/new sizes differs
void* MEM_Heap::p_Realloc(void* p, unsigned long size) {
    if (p != 0 && (unsigned long)p < m_poolLo && size != 0) {
        void* r = p_ReallocInPlace(p, size);
        if (r != 0) {
            return r;
        }
    }
    void* np = p_Alloc(size);
    if (p != 0 && np != 0) {
        unsigned long oldsz = uGetUserSizeFromUserAddress(p);
        unsigned long n = uGetUserSizeFromUserAddress(np);
        if (oldsz < n) {
            n = oldsz;
        }
        memcpy(np, p, n);
        Free(p);
    }
    return np;
}

// MEM_Heap::uGetUserSizeFromUserAddress: user size of a heap block (header) or of a pool element.
unsigned long MEM_Heap::uGetUserSizeFromUserAddress(void* p) {
    unsigned long a = (unsigned long)p;
    unsigned long n;
    unsigned long off;
    if (a < m_poolLo) {
        n = (*(unsigned long*)((char*)p - 4) & 0x1FFFFFF) << 2;
        off = 4;
    } else {
        MEM_Pool* pool = MEM_POOL_AT(m_end, (m_end - (a + 1)) / MEM_POOL_SIZE);
        n = (pool->next.low << 2) + 4;
        off = 0;
    }
    return n - off;
}

// MEM_Heap::p_AllocAlign: find a free block with room for the alignment, split off the head and the tail.
// NONMATCHING: 90.9% logic exact; the aligned-header computation and register allocation differ
void* MEM_Heap::p_AllocAlign(unsigned long size, unsigned long align) {
    if (size == 0) {
        return 0;
    }
    unsigned long us = uUserToAllocSize(size);
    MEM_FreeBlock* blk = pSearchFreeBlock(us + align + 0xC);
    if (blk == 0) {
        return 0;
    }
    unsigned long bs = (blk->hdr & 0x7FFFFFFF) << 2;
    unsigned long hpv = (((unsigned long)blk + align + 0x10) & ~(align - 1)) - 4;
    unsigned long off = hpv - (unsigned long)blk;
    unsigned long rem = bs - off - us;
    unsigned long allocSz = us;
    if (rem >= 0x10) {
        AddFreeBlock((char*)hpv + us, rem);
    } else {
        allocSz = bs - off;
    }
    void* r = pAddAllocBlock((void*)hpv, allocSz, size, 1, 0);
    AddFreeBlock(blk, off);
    return r;
}
