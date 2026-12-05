// LyN loader address tables (LOA), main.dol 0x800317FC-8003249C: LOA_AddAddress, LOA_b_DeleteAddress and the key
// searches on the two TOOhash tables lbl_804A65DC (key -> {address, reference count}) and lbl_804A6604
// (address -> key), plus the swap-reference readers (LOA_go_SwapRef). The TOOhash/TOOvector templates are the
// ones of the other units (same layout: emptyKey +0, vec +4 {data, count = slots, maxSize}, count +0x10,
// bits +0x14, mask +0x18). Open addressing, linear probing, grow when count * 4 > slots * 3.
// The static initializer (__sinit_\LOAding_cpp, 0x8003241C) is not written: the compiler names it after this
// file, and it passes the destructors of the two tables and of LOA_go_SwapRef to __register_global_object.
#include "LyN/lyn.h"

struct BIG;
struct i64_ {
    unsigned long hi;
    unsigned long lo;
};

extern char lbl_804A807C[0x480];                                        // K3D heap manager
extern "C" void fn_800403C4(void* heap, void* p);                       // heap free
extern "C" i64_ fn_8002B628(void* self, unsigned long key);
extern "C" void* fn_8002ACD8(void* self, i64_* pos, unsigned long* outCount, unsigned long useAlloc, unsigned long heapIdx);
extern "C" void fn_80025120(void* go, unsigned long lo);
extern "C" void fn_800258C0(void* go, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_80025B18(void* go, unsigned long key, unsigned long* ref);
extern "C" unsigned long* fn_80025A9C(void* go, unsigned long key, unsigned long create);
extern "C" char LOA_go_SwapRef[0x1C];                                   // swap-reference table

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
    ~TOOhash();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Create(unsigned long bitCount, K key);
    template <class KK> unsigned long KeyToIndex(KK key) const;
    template <class KK, class VV> unsigned long bAddElement(KK key, VV value, unsigned long& idx);
    Element* getPtrValue(K key);
};

typedef TOOhash<unsigned long, LOA_tt_KeyAdr, 4> LOA_HashAdr;     // lbl_804A65DC: key -> {address, refs}
typedef TOOhash<const void*, unsigned long, 4> LOA_HashPtr;       // lbl_804A6604: address -> key

extern "C" LOA_HashAdr lbl_804A65DC;
extern "C" LOA_HashPtr lbl_804A6604;

extern "C" void fn_80031B4C(LOA_HashAdr* self);                   // TOOhash ctor (zeroes +4..+0x18)
extern "C" void fn_80031D28(LOA_HashPtr* self);
extern "C" void fn_80031C30(unsigned long* a, unsigned long* b);  // swap two words
unsigned long LOA_h_SwapRef(unsigned long key);
LOA_tt_KeyAdr* LOA_pt_KeySearchAddress(unsigned long key, unsigned long);

// ---- LOA_AddAddress(key, addr): store {addr, 1} under key, and addr -> key in the reverse table --------------
// NONMATCHING: 99% register allocation in the two grow loops (logic verified)
void LOA_AddAddress(unsigned long key, void* addr) {
    LOA_tt_KeyAdr value;
    value.addr = (unsigned long)addr;
    value.refs = 1;
    unsigned long idx;

    if (lbl_804A65DC.vec.count * 3 < lbl_804A65DC.count * 4) {
        LOA_HashAdr tmp;
        fn_80031B4C(&tmp);
        tmp.Create(lbl_804A65DC.bits + 1, lbl_804A65DC.emptyKey);
        unsigned long cap = lbl_804A65DC.vec.count;
        for (unsigned long i = 0; i < cap; i++) {
            LOA_HashAdr::Element* e = &lbl_804A65DC.vec.data[i];
            if (e->key != lbl_804A65DC.emptyKey) {
                LOA_tt_KeyAdr v = e->value;
                tmp.bAddElement(e->key, v, idx);
                tmp.count++;
            }
        }
        LOA_HashAdr::Element* td = tmp.vec.data;
        tmp.vec.data = lbl_804A65DC.vec.data;
        lbl_804A65DC.vec.data = td;
        fn_80031C30(&lbl_804A65DC.vec.count, &tmp.vec.count);
        fn_80031C30(&lbl_804A65DC.vec.maxSize, &tmp.vec.maxSize);
        fn_80031C30(&lbl_804A65DC.count, &tmp.count);
        fn_80031C30(&lbl_804A65DC.bits, &tmp.bits);
        fn_80031C30(&lbl_804A65DC.mask, &tmp.mask);
    }
    if (lbl_804A65DC.bAddElement(key, value, idx)) {
        lbl_804A65DC.count++;
    }

    if (lbl_804A6604.vec.count * 3 < lbl_804A6604.count * 4) {
        LOA_HashPtr tmp;
        fn_80031D28(&tmp);
        tmp.Create(lbl_804A6604.bits + 1, lbl_804A6604.emptyKey);
        unsigned long cap = lbl_804A6604.vec.count;
        for (unsigned long i = 0; i < cap; i++) {
            LOA_HashPtr::Element* e = &lbl_804A6604.vec.data[i];
            if (e->key != lbl_804A6604.emptyKey) {
                unsigned long v = e->value;
                tmp.bAddElement(e->key, v, idx);
                tmp.count++;
            }
        }
        LOA_HashPtr::Element* td = tmp.vec.data;
        tmp.vec.data = lbl_804A6604.vec.data;
        lbl_804A6604.vec.data = td;
        fn_80031C30(&lbl_804A6604.vec.count, &tmp.vec.count);
        fn_80031C30(&lbl_804A6604.vec.maxSize, &tmp.vec.maxSize);
        fn_80031C30(&lbl_804A6604.count, &tmp.count);
        fn_80031C30(&lbl_804A6604.bits, &tmp.bits);
        fn_80031C30(&lbl_804A6604.mask, &tmp.mask);
    }
    if (lbl_804A6604.bAddElement((const void*)addr, key, idx)) {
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
// NONMATCHING: 94% register allocation in the hash mix (logic verified)
template <class K, class V, int N>
template <class KK>
unsigned long TOOhash<K, V, N>::KeyToIndex(KK key) const {
    unsigned long h = ~(unsigned long)key + ((unsigned long)key << 15);
    h ^= h >> 12;
    h += h << 2;
    h ^= h >> 4;
    unsigned long a = h << 11;
    unsigned long b = h << 3;
    a += h;
    b += a;
    b ^= b >> 16;
    return mask & b;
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
// NONMATCHING: 92% backward-shift deletion: branch layout of the move test and register allocation differ (logic verified)
extern "C" long fn_80031E0C(void* ptr) {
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
    LOA_HashAdr::Element* slot = &lbl_804A65DC.vec.data[i];
    while (key != slot->key && emptyA != slot->key) {
        i = (i + 1) & lbl_804A65DC.mask;
        slot = &lbl_804A65DC.vec.data[i];
    }
    if (slot->key != emptyA) {
        slot->key = lbl_804A65DC.emptyKey;
        unsigned long hole = i;
        LOA_HashAdr::Element* hp = slot;
        unsigned long j = (hole + 1) & lbl_804A65DC.mask;
        LOA_HashAdr::Element* sj = &lbl_804A65DC.vec.data[j];
        while (sj->key != lbl_804A65DC.emptyKey) {
            unsigned long home = lbl_804A65DC.KeyToIndex(sj->key);
            if (home != j) {
                int a = home <= j;
                int b = hole <= j;
                int c = home <= hole;
                if ((b && (c || !a)) || (!b && c && !a)) {
                    hp->value = sj->value;
                    hp->key = sj->key;
                    hole = j;
                    hp = sj;
                    sj->key = lbl_804A65DC.emptyKey;
                }
            }
            j = (j + 1) & lbl_804A65DC.mask;
            sj = &lbl_804A65DC.vec.data[j];
        }
        lbl_804A65DC.count--;
    }

    // remove ptr from lbl_804A6604
    i = lbl_804A6604.KeyToIndex((const void*)ptr);
    LOA_HashPtr::Element* bslot = &lbl_804A6604.vec.data[i];
    const void* emptyB = lbl_804A6604.emptyKey;
    while ((const void*)ptr != bslot->key && emptyB != bslot->key) {
        i = (i + 1) & lbl_804A6604.mask;
        bslot = &lbl_804A6604.vec.data[i];
    }
    if (bslot->key != emptyB) {
        bslot->key = lbl_804A6604.emptyKey;
        unsigned long hole = i;
        LOA_HashPtr::Element* hp = bslot;
        unsigned long j = (hole + 1) & lbl_804A6604.mask;
        LOA_HashPtr::Element* sj = &lbl_804A6604.vec.data[j];
        while (sj->key != lbl_804A6604.emptyKey) {
            unsigned long home = lbl_804A6604.KeyToIndex(sj->key);
            if (home != j) {
                int a = home <= j;
                int b = hole <= j;
                int c = home <= hole;
                if ((b && (c || !a)) || (!b && c && !a)) {
                    hp->value = sj->value;
                    hp->key = sj->key;
                    hole = j;
                    hp = sj;
                    sj->key = lbl_804A6604.emptyKey;
                }
            }
            j = (j + 1) & lbl_804A6604.mask;
            sj = &lbl_804A6604.vec.data[j];
        }
        lbl_804A6604.count--;
    }
        return 1;
    }
    return 0;
}

// ---- TOOhash<const void*, Ul, 4>::getPtrValue(key): element for key, or 0 ------------------------------------
template <class K, class V, int N>
// NONMATCHING: 95% probe loop register allocation (logic verified)
typename TOOhash<K, V, N>::Element* TOOhash<K, V, N>::getPtrValue(K key) {
    if (key != emptyKey) {
        unsigned long i = KeyToIndex(key);
        Element* e = &vec.data[i];
        while (e->key != emptyKey && e->key != key) {
            i = (i + 1) & mask;
            e = &vec.data[i];
        }
        Element* r = (e->key == emptyKey) ? 0 : e;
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
// NONMATCHING: 99% stack slots of the i64 temporaries (logic verified)
void LOA_ReadSwapRef(BIG* file, unsigned long key) {
    if (key == 0) {
        return;
    }
    i64_ pos;
    pos = fn_8002B628(file, key);
    fn_80025120(LOA_go_SwapRef, pos.lo);
    i64_ copy = pos;
    unsigned long count;
    unsigned long* ptr = (unsigned long*)fn_8002ACD8(file, &copy, &count, 0, 0);
    fn_800258C0(LOA_go_SwapRef, 4, count >> 3, 1);
    for (unsigned long i = 0; i < (count >> 2); i += 2) {
        fn_80025B18(LOA_go_SwapRef, ptr[i], &ptr[i + 1]);
    }
}

// ---- LOA_h_SwapRef(key): the swapped address of key while the swap table is active, else key -------------------
// NONMATCHING: 91% branch layout of the swap-table test (logic verified)
unsigned long LOA_h_SwapRef(unsigned long key) {
    if (*(unsigned long*)(LOA_go_SwapRef + 0xC) != 0) {
        unsigned long* p = fn_80025A9C(LOA_go_SwapRef, key, 0);
        if (p != 0) {
            return *p;
        }
    }
    return key;
}

// ---- LOA_pt_KeySearchAddress(key): address record for key in lbl_804A65DC, or 0 ------------------------------
// (placed after its callers so that they call it, as the original does)
LOA_tt_KeyAdr* LOA_pt_KeySearchAddress(unsigned long key, unsigned long) {
    return (LOA_tt_KeyAdr*)lbl_804A65DC.getPtrValue(key);
}
