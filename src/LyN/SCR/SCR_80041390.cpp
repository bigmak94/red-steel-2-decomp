// Memory heap (MEM_Heap): realloc, tmp allocator, free-list bins with a 1280-bit bitmap, block headers.
// Layout: +0x00 base, +0x04 tmp top (sentinel below it), +0x08 pool boundary, +0x0C end,
// +0x10 free-list heads (1276 entries, one per size index), +0x1400 bitmap (40 words, MSB first), +0x14AC stats.
// Block header word: bit31 = free, bit30 = previous block is free (tmp blocks: freed), bits 0..24 (alloc) or 0..30
// (free) = size / 4, bits 25..29 = (size - user size) & 0x1F for alloc blocks. A free block is
// {header, prev, next} with a footer word at its end holding the block pointer.
#include "LyN/lyn.h"

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_802A5A10(void* p);                                   // operator delete

struct MEM_FreeBlock {
    unsigned long hdr;                                                  // +0x00
    MEM_FreeBlock* prev;                                                // +0x04
    MEM_FreeBlock* next;                                                // +0x08
};

// Block header bitfields, first field = MSB: b0 = bit31 (free), b1 = bit30 (prev free), b2 = bits25..29, b3 = bits0..24.
struct MEM_BlockHdr {
    unsigned long b0 : 1;
    unsigned long b1 : 1;
    unsigned long b2 : 5;
    unsigned long b3 : 25;
};

// Free block view: f = bit31 (free), sz = bits0..30 (size / 4), then prev and next links.
struct MEM_FreeBlk {
    unsigned long f : 1;
    unsigned long sz : 31;
    MEM_FreeBlock* prev;
    MEM_FreeBlock* next;
};

struct MEM_Heap {
    unsigned long m_base;                                               // +0x00
    unsigned long m_top;                                                // +0x04
    unsigned long m_poolLo;                                             // +0x08
    unsigned long m_end;                                                // +0x0C
    MEM_FreeBlock* m_heads[1276];                                       // +0x10
    unsigned long m_bitmap[40];                                         // +0x1400
    unsigned long m_pad14A0;                                            // +0x14A0
    unsigned long m_limit[2];                                           // +0x14A4
    unsigned long m_stat[18];                                           // +0x14AC

    static void operator delete(void* p) { fn_802A5A10(p); }
    ~MEM_Heap();
    void Create(unsigned long size, unsigned char* base);
    void* p_AllocAlign(unsigned long size, unsigned long align);
    void* p_AllocTmp(unsigned long size);
    void* p_ReallocInPlace(void* p, unsigned long size);
    void* p_ReallocAlign(void* p, unsigned long size, unsigned long align);
    unsigned long uUserToAllocSize(unsigned long size);
    unsigned long uGetUserSizeFromUserAddress(void* p);
    void Free(void* p);
    void FreeInPools(void* p);
    void FreeTmp(void* p);
    void AddFreeBlock(void* p, unsigned long size);
    void* pAddAllocBlock(void* p, unsigned long size, unsigned long userSize, unsigned long a, unsigned long b);
    MEM_FreeBlock* pGetBestBlockForSize(MEM_FreeBlock* list, unsigned long size);
    MEM_FreeBlock* pSearchFreeBlock(unsigned long size);
    void RemoveFreeBlock(MEM_FreeBlock* blk);
    void* pMoveTmpPointer(long delta);
    unsigned long uSizeToIndex(unsigned long size);
    unsigned long uIndexToSize(unsigned long idx);
    void CreatePseudoAllocBlock();
};

// MEM_Heap::p_ReallocAlign: in-place realloc for pool-side blocks, else alloc + copy + free.
// NONMATCHING: 91.9% register allocation of the realloc result and sizes (logic and length match)
void* MEM_Heap::p_ReallocAlign(void* p, unsigned long size, unsigned long align) {
    if (p != 0 && (unsigned long)p < m_poolLo && size != 0 && ((unsigned long)p & (align - 1)) == 0) {
        void* r = p_ReallocInPlace(p, size);
        if (r != 0) {
            return r;
        }
    }
    void* np = p_AllocAlign(size, align);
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

// MEM_Heap::p_AllocTmp: allocate from the tmp area (moves the tmp top down).
void* MEM_Heap::p_AllocTmp(unsigned long userSize) {
    if (userSize == 0) {
        return 0;
    }
    unsigned long size = uUserToAllocSize(userSize);
    void* blk = pMoveTmpPointer(-(long)size);
    if (blk == 0) {
        return 0;
    }
    return pAddAllocBlock(blk, size, userSize, 0, 1);
}

// MEM_Heap::FreeTmp: pools -> FreeInPools, below tmp top -> Free, else mark the tmp block and pop freed tops.
void MEM_Heap::FreeTmp(void* p) {
    if (p == 0) {
        return;
    }
    if ((unsigned long)p >= m_poolLo) {
        FreeInPools(p);
        return;
    }
    if ((unsigned long)p < m_top) {
        Free(p);
        return;
    }
    ((MEM_BlockHdr*)((char*)p - 4))->b1 = 1;
    unsigned long cur = m_top;
    while (((MEM_BlockHdr*)cur)->b1 != 0 && cur != m_poolLo) {
        unsigned long h = *(unsigned long*)cur;
        cur = (unsigned long)pMoveTmpPointer((long)((h & 0x1FFFFFF) << 2));
    }
}

// MEM_Heap::MEM_Heap (empty body in the target)
extern "C" void fn_80041588(void* heap) {
}

// MEM_Heap::~MEM_Heap (deleting variant via operator delete)
MEM_Heap::~MEM_Heap() {
}

// MEM_Heap::Create: clear the bins and bitmap, make the whole block one free block.
void MEM_Heap::Create(unsigned long size, unsigned char* base) {
    unsigned long end = (unsigned long)base + size;
    m_base = (unsigned long)base;
    m_top = end;
    m_poolLo = end;
    m_end = end;
    memset(m_heads, 0, 0x13F0);
    memset(m_bitmap, 0, 0xA0);
    m_limit[0] = 0x7FFFFFF;
    m_limit[1] = 0x7FFFFFF;
    for (unsigned long i = 0; i < 18; i++) {
        m_stat[i] = 0x7FFFFFF;
    }
    CreatePseudoAllocBlock();
    AddFreeBlock((void*)m_base, size - 4);
}

// MEM_Heap::Destroy (empty body in the target)
extern "C" void fn_80041674(void* heap) {
}

// MEM_Heap::AddFreeBlock: header, link into the bin of its size, set bitmap bit, footer, mark the next block.
void MEM_Heap::AddFreeBlock(void* p, unsigned long size) {
    unsigned long idx = uSizeToIndex(size);
    MEM_FreeBlock* old = m_heads[idx];
    unsigned long w = idx >> 5;
    unsigned long b = idx - (w << 5);
    m_bitmap[w] |= 1u << (31 - b);
    MEM_FreeBlk* blk = (MEM_FreeBlk*)p;
    blk->next = old;
    blk->f = 1;
    blk->sz = size >> 2;
    blk->prev = 0;
    if (old != 0) {
        old->prev = (MEM_FreeBlock*)blk;
    }
    m_heads[idx] = (MEM_FreeBlock*)blk;
    char* end = (char*)size + (unsigned long)p;
    *(MEM_FreeBlock**)(end - 4) = (MEM_FreeBlock*)blk;
    MEM_BlockHdr* nh = (MEM_BlockHdr*)end;
    nh->b1 = 1;
}

// MEM_Heap::pAddAllocBlock: write an allocated header; optionally clear the prev-free bit of the next block.
// NONMATCHING: 98.3% register allocation of size-userSize and size>>2 swapped (logic matches)
void* MEM_Heap::pAddAllocBlock(void* p, unsigned long size, unsigned long userSize, unsigned long a, unsigned long b) {
    MEM_BlockHdr* hp = (MEM_BlockHdr*)p;
    hp->b0 = 0;
    hp->b1 = (a != 0);
    hp->b3 = size >> 2;
    hp->b2 = size - userSize;
    if (b == 0) {
        MEM_BlockHdr* nh = (MEM_BlockHdr*)((char*)p + (hp->b3 << 2));
        if (nh->b0 == 0) {
            nh->b1 = 0;
        }
    }
    return (char*)p + 4;
}

// MEM_Heap::pGetBestBlockForSize: best fit in one bin (exact match first, then the smallest close enough).
// NONMATCHING: 90.9% best-fit loops match; the second pass block is laid out with extra copies
MEM_FreeBlock* MEM_Heap::pGetBestBlockForSize(MEM_FreeBlock* list, unsigned long size) {
    if (list == 0) {
        return 0;
    }
    if (((list->hdr & 0x7FFFFFFF) << 2) == size) {
        return list;
    }
    MEM_FreeBlock* best = 0;
    for (MEM_FreeBlock* cur = list; cur != 0; cur = cur->next) {
        unsigned long s = (cur->hdr & 0x7FFFFFFF) << 2;
        if (size != s && s < size + 0x58) {
            continue;
        }
        if (best != 0 && cur < best) {
            if (s <= ((best->hdr & 0x7FFFFFFF) << 2) + 0x64) {
                best = 0;
            }
        }
        if (best != 0 && s >= ((best->hdr & 0x7FFFFFFF) << 2)) {
            continue;
        }
        best = cur;
        if (size == s) {
            return best;
        }
    }
    if (best != 0) {
        return best;
    }
    for (MEM_FreeBlock* cur = list; cur != 0; cur = cur->next) {
        unsigned long s = (cur->hdr & 0x7FFFFFFF) << 2;
        if (s < size) {
            continue;
        }
        if (best != 0 && s >= ((best->hdr & 0x7FFFFFFF) << 2)) {
            continue;
        }
        best = cur;
        if (size == s) {
            return best;
        }
    }
    return best;
}

// MEM_Heap::RemoveAllocBlock per R4 hint (empty body in the target)
extern "C" void fn_8004178C(void* heap, void* p) {
}

// MEM_Heap::pSearchFreeBlock: find a free block of at least size, from its bin or the next non-empty bin.
// NONMATCHING: 89.1% bitmap scan logic matches; register allocation of the word index and bit position differs
MEM_FreeBlock* MEM_Heap::pSearchFreeBlock(unsigned long size) {
    unsigned long idx = uSizeToIndex(size);
    MEM_FreeBlock* blk = pGetBestBlockForSize(m_heads[idx], size);
    if (blk == 0) {
        unsigned long w = idx >> 5;
        unsigned long bit = idx - (w << 5);
        unsigned long mask = (bit == 31) ? 0 : (0xFFFFFFFFu >> (bit + 1));
        unsigned long bits = m_bitmap[w] & mask;
        unsigned long pos;
        if (bits != 0) {
            register unsigned long a = bits;
            register unsigned long n;
            asm {
                cntlzw n, a
            }
            pos = n;
        } else {
            unsigned long w2;
            for (w2 = w + 1; w2 < 40; w2++) {
                register unsigned long a2 = m_bitmap[w2];
                if (a2 != 0) {
                    register unsigned long n2;
                    asm {
                        cntlzw n2, a2
                    }
                    pos = n2;
                    break;
                }
            }
            if (w2 >= 40) {
                return 0;
            }
            w = w2;
        }
        idx = (w << 5) + pos;
        unsigned long size2 = uIndexToSize(idx);
        blk = pGetBestBlockForSize(m_heads[idx], size2);
    }
    RemoveFreeBlock(blk);
    return blk;
}

// MEM_Heap::RemoveFreeBlock: unlink from its bin, clear the bitmap bit when the bin empties.
void MEM_Heap::RemoveFreeBlock(MEM_FreeBlock* blk) {
    unsigned long size = (blk->hdr & 0x7FFFFFFF) << 2;
    unsigned long idx = uSizeToIndex(size);
    MEM_FreeBlock* head = m_heads[idx];
    if (head == blk && blk->next == 0) {
        unsigned long w = idx >> 5;
        unsigned long mask = 1u << (31 - (idx - (w << 5)));
        m_bitmap[w] &= ~mask;
    }
    if (head == blk) {
        m_heads[idx] = blk->next;
        if (m_heads[idx] != 0) {
            m_heads[idx]->prev = 0;
        }
    } else {
        blk->prev->next = blk->next;
        if (blk->next != 0) {
            blk->next->prev = blk->prev;
        }
    }
}

// MEM_Heap::pMoveTmpPointer: move the tmp top by delta, taking the free block below it into account.
// NONMATCHING: 98.8% prev/avail register allocation swapped (logic matches)
void* MEM_Heap::pMoveTmpPointer(long delta) {
    unsigned long top = m_top;
    MEM_BlockHdr* ph = (MEM_BlockHdr*)(top - 4);
    MEM_FreeBlock* prev;
    if (ph->b1 != 0) {
        prev = *(MEM_FreeBlock**)(top - 8);
    } else {
        prev = 0;
    }
    long prevSize;
    if (prev != 0) {
        prevSize = (long)((prev->hdr & 0x7FFFFFFF) << 2);
    } else {
        prevSize = 0;
    }
    long avail = delta + prevSize;
    if (avail < 0x10) {
        return 0;
    }
    MEM_FreeBlock* blk;
    if (prev != 0) {
        RemoveFreeBlock(prev);
        blk = prev;
    } else {
        blk = (MEM_FreeBlock*)ph;
    }
    m_top = m_top + delta;
    CreatePseudoAllocBlock();
    AddFreeBlock(blk, (unsigned long)avail);
    return (void*)m_top;
}

// MEM_Heap::uSizeToIndex: 4-byte bins below 512 bytes, then 64 bins per power of two.
unsigned long MEM_Heap::uSizeToIndex(unsigned long size) {
    if (size < 0x200) {
        return (size - 0x10) >> 2;
    }
    register unsigned long a = size;
    register unsigned long lz;
    asm {
        cntlzw lz, a
    }
    unsigned long k = 31 - lz;
    unsigned long pw = 1u << k;
    unsigned long step = pw >> 6;
    return (((k - 9) << 6) + (size - pw) / step) + 0x7C;
}

// MEM_Heap::uIndexToSize: inverse of uSizeToIndex (lower bound of the bin).
unsigned long MEM_Heap::uIndexToSize(unsigned long idx) {
    if (idx < 0x7C) {
        return (idx << 2) + 0x10;
    }
    unsigned long t = idx - 0x7C;
    unsigned long q = t >> 6;
    unsigned long pw = 1u << (q + 9);
    unsigned long rem = t - (q << 6);
    return pw + rem * (pw >> 6);
}

// MEM_Heap::CreatePseudoAllocBlock: write the sentinel alloc block (size 4, prev free) below the tmp top.
void MEM_Heap::CreatePseudoAllocBlock() {
    volatile MEM_BlockHdr* hp = (volatile MEM_BlockHdr*)(m_top - 4);
    hp->b0 = 0;
    hp->b1 = 1;
    hp->b3 = 1;
    hp->b2 = 4;
}
