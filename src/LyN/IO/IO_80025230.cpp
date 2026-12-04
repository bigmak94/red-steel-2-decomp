// IO (growable array / bitset / sorted set) engine functions, 0x80025230-0x80025CDC.
// IO_Buf_ (see IO_800249D0.cpp): +0x00 data, +0x04 element stride, +0x08 grow step, +0x0C count,
// +0x10 allocated count. IO_Set_ extends it: +0x14 flag (0 = sorted set with dedupe, nonzero = append only),
// +0x18 key type (0 = unsigned integer keys, nonzero = float keys). Set elements: 4-byte key at +0, payload at +4.
#include "LyN/lyn.h"

extern char lbl_804A807C[16];             // heap used by the buffer allocations
extern unsigned long lbl_804495F0[256];   // 256-entry table of the hash below

struct IO_Buf_ {
    void* data;                // +0x00
    long stride;               // +0x04
    long cap;                  // +0x08
    long count;                // +0x0C
    long allocCap;             // +0x10
};

struct IO_Set_ : IO_Buf_ {
    long f14;                  // +0x14
    long isFloat;              // +0x18
};

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* fn_802AB9F8(void* dst, const void* src, unsigned long n);       // memmove
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);           // realloc
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);                    // alloc
extern "C" void fn_800403C4(void* heap, void* p);                                // free
extern "C" long fn_8003BD54(const void* a, const void* b, unsigned long n);      // memcmp
extern "C" void fn_80025028(IO_Buf_* o);
extern "C" long fn_80025094(IO_Buf_* o, long stride, long cap, long dyn);
extern "C" void fn_80025120(IO_Buf_* o);
// NONMATCHING: 59% original reloads the stride for the size argument (extra load), not reproduced
extern "C" void* fn_80025420(IO_Buf_* o, unsigned long idx, void* elem);

// Appends one element (copied from elem when not null) and returns its index, or -1 when the grow fails.
// NONMATCHING: 98% grow/copy order differs by one register
extern "C" long fn_80025230(IO_Buf_* o, void* elem) {
    if (o->count == o->allocCap) {
        o->allocCap = o->allocCap + o->cap;
        o->data = fn_800404E8(&lbl_804A807C, o->data, o->stride * o->allocCap);
        if (o->data == 0) return -1;
    }
    if (elem != 0) memcpy((char*)o->data + o->count * o->stride, elem, o->stride);
    o->count++;
    return o->count - 1;
}

// Appends one 4-byte word and returns its index, or -1 when the grow fails.
// NONMATCHING: 98% same shape as fn_80025230, store order differs
extern "C" long fn_800252D8(IO_Buf_* o, long value) {
    if (o->count == o->allocCap) {
        o->allocCap = o->allocCap + o->cap;
        o->data = fn_800404E8(&lbl_804A807C, o->data, o->allocCap * 4);
        if (o->data == 0) return -1;
    }
    ((long*)o->data)[o->count] = value;
    o->count++;
    return o->count - 1;
}

// Inserts elem at index idx (shifting the later elements up); returns idx, or -1 when the append fails.
// NONMATCHING: 89% block layout of the memmove branch
extern "C" long fn_80025368(IO_Buf_* o, unsigned long idx, void* elem) {
    if (o->count == 0) return fn_80025230(o, elem);
    unsigned long pos = fn_80025230(o, 0);
    if (pos == 0xffffffff) return -1;
    if (o->count - 1 != idx) {
        fn_802AB9F8((char*)o->data + (idx + 1) * o->stride, (char*)o->data + idx * o->stride,
                    o->stride * (o->count - idx - 1));
    }
    fn_80025420(o, idx, elem);
    return idx;
}

// Copies the whole buffer state from src: releases o's data and allocates a new block of allocCap * stride.
extern "C" void fn_80025440(IO_Buf_* o, IO_Buf_* src) {
    fn_80025120(o);
    o->count = src->count;
    o->stride = src->stride;
    o->allocCap = src->allocCap;
    unsigned long size = o->allocCap * o->stride;
    o->cap = src->cap;
    o->data = fn_8001CBD8(&lbl_804A807C, size);
    if (src->data != 0) memcpy(o->data, src->data, o->allocCap * o->stride);
}

// Drops the last element.
extern "C" void fn_800254C0(IO_Buf_* o) {
    if (o->count == 0) return;
    o->count = o->count - 1;
}

// Removes element idx by shifting the later elements down.
// NONMATCHING: 94% register allocation of the memmove arguments
extern "C" void fn_800254D8(IO_Buf_* o, unsigned long idx) {
    unsigned long last = o->count - 1;
    if (idx != last) {
        fn_802AB9F8((char*)o->data + idx * o->stride, (char*)o->data + (idx + 1) * o->stride,
                    o->stride * (last - idx));
    }
    o->count--;
}

// Removes element idx by moving the last element into its slot.
extern "C" void fn_80025548(IO_Buf_* o, unsigned long idx) {
    unsigned long last = o->count - 1;
    if (idx == last) {
        o->count = last;
        return;
    }
    fn_80025420(o, idx, (char*)o->data + last * o->stride);
    o->count--;
}

// Swaps elements a and b, using a freshly pushed slot as the temporary.
// NONMATCHING: 89% swap: register allocation of the four calls
extern "C" void fn_800255A8(IO_Buf_* o, unsigned long a, unsigned long b) {
    fn_80025230(o, 0);
    unsigned long n = o->count - 1;
    fn_80025420(o, n, (char*)o->data + b * o->stride);
    fn_80025420(o, b, (char*)o->data + a * o->stride);
    o->count = n;
    fn_80025420(o, a, (char*)o->data + n * o->stride);
}

// Linear search for key (memcmp of stride bytes); returns the index or -1.
// NONMATCHING: 96% loop rotation/register allocation
extern "C" long fn_80025638(IO_Buf_* o, const void* key) {
    for (unsigned long i = 0; i < o->count; i++) {
        if (fn_8003BD54((char*)o->data + i * o->stride, key, o->stride) == 0) return i;
    }
    return -1;
}

// Table-driven hash over len bytes: crc is a CRC-32 step (table lbl_804495F0), acc a multiplicative accumulator.
// Returns the complement of the final crc.
// NONMATCHING: 59% logic of the CRC step verified; the acc (mult/add) chain is kept by the original but dead in the return, shape not recovered
extern "C" unsigned long fn_800256AC(const unsigned char* p, unsigned long len, unsigned long crc,
                                     unsigned long acc, unsigned long mult, unsigned long add) {
    for (unsigned long i = 0; i < len; i++) {
        unsigned long b = *p++;
        unsigned long x = (b ^ ((acc >> 8) & 0xff)) & 0xff;
        unsigned long y = (crc ^ b) & 0xff;
        unsigned long nacc = add + mult * (x + acc);
        crc = (crc >> 8) ^ lbl_804495F0[y];
        acc = nacc;
    }
    return ~crc;
}

// Zeroes the first two header words (data, stride).
extern "C" void fn_8002570C(IO_Buf_* o) {
    o->data = 0;
    o->stride = 0;
}

// Allocates a bitset able to hold nbits bits (words = nbits / 32 + 1, zeroed).
extern "C" void fn_8002571C(IO_Buf_* o, unsigned long nbits) {
    unsigned long words = (nbits >> 5) + 1;
    o->stride = words * 4;
    o->data = fn_800404E8(&lbl_804A807C, o->data, o->stride);
    memset(o->data, 0, o->stride);
}

// Frees the bitset storage and clears the header.
extern "C" void fn_80025774(IO_Buf_* o) {
    fn_800403C4(&lbl_804A807C, o->data);
    o->data = 0;
    o->stride = 0;
}

// Clears every bit.
extern "C" void fn_800257B8(IO_Buf_* o) {
    if (o->data != 0) memset(o->data, 0, o->stride);
}

// Sets bit idx.
// NONMATCHING: 64% logic verified; scheduling of the word index and bit computation differs
extern "C" void fn_800257D8(IO_Buf_* o, unsigned long idx) {
    unsigned long* d = (unsigned long*)o->data;
    if (d == 0) return;
    unsigned long w = idx >> 5;
    unsigned long bit = idx - (w << 5);
    d[w] |= 1ul << bit;
}

// Clears bit idx.
// NONMATCHING: 55% logic verified; mask built with nor/and in the original, andc here
extern "C" void fn_8002580C(IO_Buf_* o, unsigned long idx) {
    unsigned long* d = (unsigned long*)o->data;
    if (d == 0) return;
    unsigned long w = idx >> 5;
    unsigned long bit = idx - (w << 5);
    unsigned long m = ~(1ul << bit);
    d[w] = d[w] & m;
}

// Tests bit idx (0 or 1).
// NONMATCHING: 98% register allocation of the bit mask
extern "C" long fn_80025844(IO_Buf_* o, unsigned long idx) {
    unsigned long* d = (unsigned long*)o->data;
    if (d == 0) return 0;
    unsigned long w = idx >> 5;
    unsigned long bit = idx - (w << 5);
    return (d[w] & (1ul << bit)) != 0;
}

// Resets a sorted set: clears the buffer and both header words (+0x14, +0x18 = integer keys).
extern "C" IO_Set_* fn_80025884(IO_Set_* o) {
    fn_80025028(o);
    o->f14 = 0;
    o->isFloat = 0;
    return o;
}

// Buffer init with stride + 4 (the set element is a 4-byte key followed by the payload).
extern "C" long fn_800258C0(IO_Buf_* o, long stride, long cap, long dyn) {
    return fn_80025094(o, stride + 4, cap, dyn);
}

// Binary search over the sorted set. Keys are float bits when isFloat, unsigned integers otherwise.
// Returns 1 and *out = element when the key is found, else 0 and *out = insertion position.
// NONMATCHING: 79% logic verified (float and integer searches); register allocation and float compare operand order differ
extern "C" long fn_800258C8(IO_Set_* o, unsigned long key, void** out) {
    long n = o->count;
    char* lo = (char*)o->data;
    char* hi = lo + (n - 1) * o->stride;
    if (o->isFloat != 0) {
        float fk = *(float*)&key;
        while (lo <= hi) {
            unsigned long h = n >> 1;
            if (h != 0) {
                unsigned long m = (n & 1) ? h : h - 1;
                char* mid = lo + m * o->stride;
                float f = *(float*)mid;
                if (f == fk) {
                    *out = mid;
                    return 1;
                }
                if (f > fk) {
                    hi = mid - o->stride;
                    n = m;
                } else {
                    lo = mid + o->stride;
                    n = h;
                }
                continue;
            }
            if (n == 0) break;
            float f = *(float*)lo;
            if (f == fk) {
                *out = lo;
                return 1;
            }
            if (f < fk) {
                *out = lo + o->stride;
            } else {
                *out = lo;
            }
            return 0;
        }
        *out = lo;
        return 0;
    }
    while (lo <= hi) {
        unsigned long h = n >> 1;
        if (h != 0) {
            unsigned long m = (n & 1) ? h : h - 1;
            char* mid = lo + m * o->stride;
            unsigned long v = *(unsigned long*)mid;
            if (v == key) {
                *out = mid;
                return 1;
            }
            if (v > key) {
                hi = mid - o->stride;
                n = m;
            } else {
                lo = mid + o->stride;
                n = h;
            }
            continue;
        }
        if (n == 0) break;
        unsigned long v = *(unsigned long*)lo;
        if (v == key) {
            *out = lo;
            return 1;
        }
        if (v < key) {
            *out = lo + o->stride;
        } else {
            *out = lo;
        }
        return 0;
    }
    *out = lo;
    return 0;
}

// Lookup: returns the payload (element + 4) of key, *idxOut = its index (or -1 when absent).
extern "C" void* fn_80025A9C(IO_Set_* o, unsigned long key, long* idxOut) {
    void* found;
    if (fn_800258C8(o, key, &found) == 0) {
        if (idxOut != 0) *idxOut = -1;
        return 0;
    }
    if (idxOut != 0) *idxOut = (long)((unsigned long)((char*)found - (char*)o->data) / (unsigned long)o->stride);
    return (char*)found + 4;
}

// Insert or update: a set with flag 0 keeps keys sorted and overwrites an existing key; flag nonzero appends.
// Returns the payload pointer (element + 4), or 0 when the append fails.
// NONMATCHING: 72% logic verified; the original shares the element-write tail differently (layout)
extern "C" void* fn_80025B18(IO_Set_* o, unsigned long key, void* payload) {
    char* slot;
    if (o->f14 != 0) {
        unsigned long idx = fn_80025230(o, 0);
        if (idx == 0xffffffff) return 0;
        slot = (char*)o->data + idx * o->stride;
    } else {
        void* pos;
        if (fn_800258C8(o, key, &pos) == 0) {
            unsigned long off = (char*)pos - (char*)o->data;
            if (fn_80025230(o, 0) == 0xffffffff) return 0;
            slot = (char*)o->data + off;
            if (o->count != 0) {
                char* end = (char*)o->data + (o->count - 1) * o->stride;
                if (slot != end) fn_802AB9F8(slot + o->stride, slot, end - slot);
            }
        } else {
            slot = (char*)pos;
        }
    }
    *(unsigned long*)slot = key;
    slot += 4;
    if (payload != 0) memcpy(slot, payload, o->stride - 4);
    return slot;
}

// Removes key from a sorted set when present (shifts the later elements down).
extern "C" void fn_80025C5C(IO_Set_* o, unsigned long key) {
    void* found;
    if (fn_800258C8(o, key, &found) == 0) return;
    char* f = (char*)found;
    if (f != (char*)o->data + o->allocCap - 1) {
        char* end = (char*)o->data + o->count * o->stride;
        fn_802AB9F8(f, f + o->stride, end - f - o->stride);
    }
    o->count--;
}

// Copies one element over slot idx. Defined after its callers: the original calls it out of line (not inlined).
extern "C" void* fn_80025420(IO_Buf_* o, unsigned long idx, void* elem) {
    return memcpy((char*)o->data + idx * o->stride, elem, o->stride);
}

