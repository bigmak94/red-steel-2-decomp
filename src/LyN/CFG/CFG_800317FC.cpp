// LyN loader address tables (LOA), main.dol 0x800317FC-8003249C: LOA_AddAddress, LOA_b_DeleteAddress and the key
// searches on the two TOOhash tables lbl_804A65DC (key -> {address, reference count}) and lbl_804A6604
// (address -> key), plus the swap-reference readers (LOA_go_SwapRef). The TOOhash/TOOvector templates are the
// ones of the other units (same layout: emptyKey +0, vec +4 {data, count = slots, maxSize}, count +0x10,
// bits +0x14, mask +0x18). Open addressing, linear probing, grow when count * 4 > slots * 3.
// The static initializer (__sinit_\LOAding_cpp, 0x8003241C) is generated from the three global definitions
// below (original unit LOAding.cpp, pooled .bss lbl_804A65D0: dtor chain, table, chain, table, chain, sarray).
// NONMATCHING: 97.8% (the sinit) constructor call names and pooled .bss base label only; logic verified
// The compiler names it after this file (__sinit_\CFG_800317FC_cpp); `check` scores it against __sinit_\LOAding_cpp
// through tools/sinit_map.json: 97.8%, identical code; only symbol NAMES differ: the three constructors it calls
// (the out-of-line fn_80031B4C, fn_80031D28 and fn_80025884, see the ctor note below) and the pooled .bss base
// (the compiler's section symbol ...bss.0 here, lbl_804A65D0 in the target). With the three ctor names renamed in the
// target, fmatch's own relocation tolerance accepts the rest.
#pragma pool_data on
#include "LyN/lyn.h"

struct BIG;
struct i64_ {
    unsigned long hi;
    unsigned long lo;
};

extern char lbl_804A807C[0x480];                                        // K3D heap manager
extern "C" void fn_800403C4(void* heap, void* p);                       // heap free
extern "C" i64_ fn_8002B628(void* self, unsigned long key);
extern "C" void* fn_8002ACD8(void* self, i64_ pos, unsigned long* outCount, unsigned long useAlloc, unsigned long heapIdx);
extern "C" void fn_80025120(void* go, unsigned long lo);
extern "C" void fn_800258C0(void* go, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_80025B18(void* go, unsigned long key, unsigned long* ref);
extern "C" unsigned long* fn_80025A9C(void* go, unsigned long key, unsigned long create);
extern "C" void fn_80025884(void* self);                                // TOOsarray ctor

// TOOsarray (0x1C bytes): data +0, stride +4, count +0xC, fastMode +0x14, isFloat +0x18
class TOOsarray {
public:
    TOOsarray();
    ~TOOsarray();
    void* data;                 // +0x00
    unsigned long stride;       // +0x04
    char pad08[4];
    unsigned long count;        // +0x0C
    char pad10[4];
    unsigned long fastMode;     // +0x14
    long isFloat;               // +0x18
};

// 8-byte record stored in the key -> address table: +0 address, +4 reference count
struct LOA_tt_KeyAdr {
    unsigned long addr;
    unsigned long refs;
};

// TOOvector {data, count (slots), maxSize}: 12 bytes
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    ~TOOvector();
    int SetMaxSize(U n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// TOOhash<K, V, N>: 0x1C bytes. Element = {V value, K key}
template <class K, class V, int N>
struct TOOhash {
    struct Element {
        V value;                                    // +0x00
        K key;                                      // after the value
    };
    K emptyKey;                                     // +0x00
    TOOvector<Element, unsigned long, 0> vec;       // +0x04
    unsigned long count;                            // +0x10 used elements
    unsigned long bits;                             // +0x14
    unsigned long mask;                             // +0x18
    TOOhash();
    ~TOOhash();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Create(unsigned long bitCount, K key);
    template <class KK> unsigned long KeyToIndex(KK key) const;
    template <class KK, class VV> unsigned long bAddElement(KK key, VV value, unsigned long& idx);
    Element* getPtrValue(K key);
};

typedef TOOhash<unsigned long, LOA_tt_KeyAdr, 4> LOA_HashAdr;     // lbl_804A65DC: key -> {address, refs}
typedef TOOhash<const void*, unsigned long, 4> LOA_HashPtr;       // lbl_804A6604: address -> key

extern "C" void fn_80031B4C(LOA_HashAdr* self);                   // TOOhash ctor (zeroes +4..+0x18)
extern "C" void fn_80031D28(LOA_HashPtr* self);

// The TOOhash constructors are out of line: fn_80031B4C / fn_80031D28 below ARE their bodies (R4:
// TOOhash<...>::TOOhash(), confirmed by the sinit and by the temporaries of LOA_AddAddress). They keep their fn_
// names until renamed, so these specializations are declared only (calls go to __ct__..., same code).
// Likewise fn_80025884 is TOOsarray::TOOsarray().
template <>
TOOhash<unsigned long, LOA_tt_KeyAdr, 4>::TOOhash();
template <>
TOOhash<const void*, unsigned long, 4>::TOOhash();

// The unit's globals, constructed and registered for destruction by __sinit_\LOAding_cpp
LOA_HashAdr lbl_804A65DC;
LOA_HashPtr lbl_804A6604;
TOOsarray LOA_go_SwapRef;
extern "C" void fn_80031C30(unsigned long* a, unsigned long* b);  // swap two words
unsigned long LOA_h_SwapRef(unsigned long key);
LOA_tt_KeyAdr* LOA_pt_KeySearchAddress(unsigned long key, unsigned long);

// ---- LOA_AddAddress(key, addr): store {addr, 1} under key, and addr -> key in the reverse table --------------
// NONMATCHING: 99.9% only the names of the temporaries' constructor calls differ (__ct__... here, the same
// out-of-line ctors fn_80031B4C / fn_80031D28 in the target); code identical; logic verified
void LOA_AddAddress(unsigned long key, void* addr) {
    LOA_tt_KeyAdr value;
    value.addr = (unsigned long)addr;
    value.refs = 1;

    if (lbl_804A65DC.vec.count * 3 < lbl_804A65DC.count * 4) {
        LOA_HashAdr tmp;
        tmp.Create(lbl_804A65DC.bits + 1, lbl_804A65DC.emptyKey);
        unsigned long cap = lbl_804A65DC.vec.count;
        for (unsigned long i = 0; i < cap; i++) {
            LOA_HashAdr::Element* e = &lbl_804A65DC.vec.data[i];
            if (e->key != lbl_804A65DC.emptyKey) {
                LOA_tt_KeyAdr v = e->value;
                unsigned long idx;
                tmp.bAddElement(e->key, v, idx);
                tmp.count++;
            }
        }
        LOA_HashAdr::Element* td = lbl_804A65DC.vec.data;
        lbl_804A65DC.vec.data = tmp.vec.data;
        tmp.vec.data = td;
        fn_80031C30(&lbl_804A65DC.vec.count, &tmp.vec.count);
        fn_80031C30(&lbl_804A65DC.vec.maxSize, &tmp.vec.maxSize);
        fn_80031C30(&lbl_804A65DC.count, &tmp.count);
        fn_80031C30(&lbl_804A65DC.bits, &tmp.bits);
        fn_80031C30(&lbl_804A65DC.mask, &tmp.mask);
    }
    unsigned long idx;
    if (lbl_804A65DC.bAddElement(key, value, idx)) {
        lbl_804A65DC.count++;
    }

    if (lbl_804A6604.vec.count * 3 < lbl_804A6604.count * 4) {
        LOA_HashPtr tmp;
        tmp.Create(lbl_804A6604.bits + 1, lbl_804A6604.emptyKey);
        unsigned long cap = lbl_804A6604.vec.count;
        for (unsigned long i = 0; i < cap; i++) {
            LOA_HashPtr::Element* e = &lbl_804A6604.vec.data[i];
            if (e->key != lbl_804A6604.emptyKey) {
                unsigned long v = e->value;
                unsigned long idx;
                tmp.bAddElement(e->key, v, idx);
                tmp.count++;
            }
        }
        LOA_HashPtr::Element* td = lbl_804A6604.vec.data;
        lbl_804A6604.vec.data = tmp.vec.data;
        tmp.vec.data = td;
        fn_80031C30(&lbl_804A6604.vec.count, &tmp.vec.count);
        fn_80031C30(&lbl_804A6604.vec.maxSize, &tmp.vec.maxSize);
        fn_80031C30(&lbl_804A6604.count, &tmp.count);
        fn_80031C30(&lbl_804A6604.bits, &tmp.bits);
        fn_80031C30(&lbl_804A6604.mask, &tmp.mask);
    }
    unsigned long idx2;
    if (lbl_804A6604.bAddElement((const void*)addr, key, idx2)) {
        lbl_804A6604.count++;
    }
}

// ---- TOOhash::bAddElement (insert or overwrite; 1 = new key), both tables ---------------------------------
template <class K, class V, int N>
template <class KK, class VV>
unsigned long TOOhash<K, V, N>::bAddElement(KK key, VV value, unsigned long& idx) {
    unsigned long i = KeyToIndex(key);
    Element* e = &vec.data[i];
    for (;;) {
        if (e->key == emptyKey) {
            e->key = key;
            e->value = value;
            idx = i;
            return 1;
        }
        if (e->key == key) {
            e->value = value;
            idx = i;
            return 0;
        }
        i = (i + 1) & mask;
        e = &vec.data[i];
    }
}

// ---- TOOhash<Ul, LOA_tt_KeyAdr, 4> constructor (fn_80031B4C) -------------------------------------------------
extern "C" void fn_80031B4C(LOA_HashAdr* self) {
    self->vec.data = 0;
    self->vec.count = 0;
    self->vec.maxSize = 0;
    self->count = 0;
    self->bits = 0;
    self->mask = 0;
}

// ---- TOOvector<Element, Ul, 0>::~TOOvector (deleting when del > 0) -------------------------------------------
template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

// ---- TOOhash<Ul, LOA_tt_KeyAdr, 4>::~TOOhash (the vector member is destroyed after this body) ----------------
template <class K, class V, int N>
TOOhash<K, V, N>::~TOOhash() {
}

// ---- exchange two words -----------------------------------------------------------------------------------
extern "C" void fn_80031C30(unsigned long* a, unsigned long* b) {
    unsigned long t = *a;
    *a = *b;
    *b = t;
}

// ---- TOOhash::KeyToIndex: pointer/word hash, masked with the table mask ----------------------------------------
// (Thomas Wang 32-bit integer hash; "h * 2057" written as the shifts the original has)
template <class K, class V, int N>
template <class KK>
unsigned long TOOhash<K, V, N>::KeyToIndex(KK key) const {
    unsigned long h = (unsigned long)key;
    h = ~h + (h << 15);
    h ^= h >> 12;
    h += h << 2;
    h ^= h >> 4;
    h = h + (h << 3) + (h << 11);
    h ^= h >> 16;
    return mask & h;
}

// ---- TOOhash<const void*, Ul, 4> constructor (fn_80031D28) ---------------------------------------------------
extern "C" void fn_80031D28(LOA_HashPtr* self) {
    self->vec.data = 0;
    self->vec.count = 0;
    self->vec.maxSize = 0;
    self->count = 0;
    self->bits = 0;
    self->mask = 0;
}

// ---- LOA_b_DeleteAddress(ptr): drop one reference to the address; at zero remove both table entries ------------
// Returns 0 while references remain, 1 otherwise (also when the address is unknown). Removal uses backward-shift
// deletion, so the probe chains stay intact.
// The move test is (a && b && c) || (!a && b) || (!a && !b && c) with a = home <= j, b = hole <= j,
// c = home <= hole (the original's branch chain), and the entry is moved as a whole element.
// NONMATCHING: 99.7% register allocation only (the first table's walk is exact; in the second walk the slot pointer and
// the base-address temporary of the search sit in other saved registers; logic verified)
extern "C" long fn_80031E0C(void* ptr) {
    // one set of walk variables per table (a: lbl_804A65DC, b: lbl_804A6604); the declaration order decides the registers
    unsigned long ja;
    LOA_HashAdr::Element* sja;
    unsigned long holea;
    unsigned long jb;
    unsigned long holeb;
    LOA_HashPtr::Element* slotb;
    LOA_HashAdr::Element* slota;
    LOA_HashPtr::Element* sjb;
    LOA_HashPtr::Element* pe = lbl_804A6604.getPtrValue(ptr);
    if (pe == 0) {
        return 1;
    }
    LOA_HashAdr::Element* ae = lbl_804A65DC.getPtrValue(pe->value);
    ae->value.refs--;
    if (ae->value.refs == 0) {

    // remove key from lbl_804A65DC (backward-shift deletion: an entry moves into the hole when its home slot
    // is not cyclically inside (hole, j])
    unsigned long key = pe->value;
    unsigned long i = lbl_804A65DC.KeyToIndex(key);
    unsigned long emptyA = lbl_804A65DC.emptyKey;
    slota = &lbl_804A65DC.vec.data[i];
    while (key != slota->key && emptyA != slota->key) {
        i = (i + 1) & lbl_804A65DC.mask;
        slota = &lbl_804A65DC.vec.data[i];
    }
    if (slota->key != emptyA) {
        slota->key = lbl_804A65DC.emptyKey;
        holea = i;
        ja = (holea + 1) & lbl_804A65DC.mask;
        sja = &lbl_804A65DC.vec.data[ja];
        while (sja->key != lbl_804A65DC.emptyKey) {
            unsigned long home = lbl_804A65DC.KeyToIndex(sja->key);
            if (home != ja) {
                int b = holea <= ja;
                int a = home <= ja;
                int c = home <= holea;
                if ((a && b && c) || (!a && b) || (!a && !b && c)) {
                    *slota = *sja;
                    holea = ja;
                    slota = sja;
                    sja->key = lbl_804A65DC.emptyKey;
                }
            }
            ja = (ja + 1) & lbl_804A65DC.mask;
            sja = &lbl_804A65DC.vec.data[ja];
        }
        lbl_804A65DC.count--;
    }

    // remove ptr from lbl_804A6604
    i = lbl_804A6604.KeyToIndex((const void*)ptr);
    slotb = &lbl_804A6604.vec.data[i];
    while ((const void*)ptr != slotb->key && lbl_804A6604.emptyKey != slotb->key) {
        i = (i + 1) & lbl_804A6604.mask;
        slotb = &lbl_804A6604.vec.data[i];
    }
    if (slotb->key != lbl_804A6604.emptyKey) {
        slotb->key = lbl_804A6604.emptyKey;
        holeb = i;
        jb = (holeb + 1) & lbl_804A6604.mask;
        sjb = &lbl_804A6604.vec.data[jb];
        while (sjb->key != lbl_804A6604.emptyKey) {
            unsigned long home = lbl_804A6604.KeyToIndex(sjb->key);
            if (home != jb) {
                int b = holeb <= jb;
                int a = home <= jb;
                int c = home <= holeb;
                if ((a && b && c) || (!a && b) || (!a && !b && c)) {
                    *slotb = *sjb;
                    holeb = jb;
                    slotb = sjb;
                    sjb->key = lbl_804A6604.emptyKey;
                }
            }
            jb = (jb + 1) & lbl_804A6604.mask;
            sjb = &lbl_804A6604.vec.data[jb];
        }
        lbl_804A6604.count--;
    }
        return 1;
    }
    return 0;
}

// ---- TOOhash<const void*, Ul, 4>::getPtrValue(key): element for key, or 0 ------------------------------------
template <class K, class V, int N>
typename TOOhash<K, V, N>::Element* TOOhash<K, V, N>::getPtrValue(K key) {
    if (key != emptyKey) {
        Element* e;
        Element* d;
        K empty;
        unsigned long i = KeyToIndex(key);
        empty = emptyKey;
        d = vec.data;
        e = &d[i];
        while (e->key != empty && e->key != key) {
            i = (i + 1) & mask;
            e = &d[i];
        }
        Element* r = (e->key != empty) ? e : 0;
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

// ---- LOA_pt_KeySearchRealAddress(key): the stored address word, or 0 -------------------------------------------
unsigned long LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long x) {
    LOA_tt_KeyAdr* p = LOA_pt_KeySearchAddress(key, x);
    if (p != 0) {
        return p->addr;
    }
    return 0;
}

// ---- LOA_h_AddressSearchKey(ptr, out): LOA key of an address; *out is cleared when found -----------------------
unsigned long LOA_h_AddressSearchKey(const void* ptr, unsigned long* out) {
    if (ptr == 0 || ptr == (const void*)0xFFFFFFFF) {
        return 0;
    }
    LOA_HashPtr::Element* e = lbl_804A6604.getPtrValue(ptr);
    if (e != 0) {
        if (out != 0) {
            *out = 0;
        }
        return e->value;
    }
    return 0;
}

// ---- LOA_ResolveKey(file, pkey): turn a stored reference into the address it currently points at -------------
void LOA_ResolveKey(BIG* file, unsigned long* pkey, unsigned long, char*) {
    if (*pkey == 0) {
        *pkey = 0;
        return;
    }
    *pkey = LOA_h_SwapRef(*pkey);
    LOA_tt_KeyAdr* e = LOA_pt_KeySearchAddress(*pkey, 0);
    if (e != 0) {
        *pkey = e->addr;
    } else {
        *pkey = 0;
    }
}

// ---- LOA_ReadSwapRef(file, key): read the swap-reference block of key and register its entries ----------------
void LOA_ReadSwapRef(BIG* file, unsigned long key) {
    if (key == 0) {
        return;
    }
    i64_ pos;
    pos = fn_8002B628(file, key);
    fn_80025120(&LOA_go_SwapRef, pos.lo);
    unsigned long count;
    unsigned long* ptr = (unsigned long*)fn_8002ACD8(file, pos, &count, 0, 0);
    fn_800258C0(&LOA_go_SwapRef, 4, count >> 3, 1);
    for (unsigned long i = 0; i < (count >> 2); i += 2) {
        fn_80025B18(&LOA_go_SwapRef, ptr[i], &ptr[i + 1]);
    }
}

// ---- LOA_h_SwapRef(key): the swapped address of key while the swap table is active, else key -------------------
unsigned long LOA_h_SwapRef(unsigned long key) {
    if (LOA_go_SwapRef.count == 0) {
        return key;
    }
    unsigned long* p = fn_80025A9C(&LOA_go_SwapRef, key, 0);
    if (p != 0) {
        return *p;
    }
    return key;
}

// ---- LOA_pt_KeySearchAddress(key): address record for key in lbl_804A65DC, or 0 ------------------------------
// (placed after its callers so that they call it, as the original does)
LOA_tt_KeyAdr* LOA_pt_KeySearchAddress(unsigned long key, unsigned long) {
    return (LOA_tt_KeyAdr*)lbl_804A65DC.getPtrValue(key);
}
