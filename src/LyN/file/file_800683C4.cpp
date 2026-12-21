// LOA file layer engine functions, 0x800683C4-0x8006A8B8 (compiled for speed: -O4,p style code, see the pragmas).
// The constructor of the 0x2420-byte loader object (fn_800683C4), a resource cache made of three open-addressing hash
// maps keyed by render-state records (fn_80068814 ctor, fn_80068EE0 dtor, fn_80069454 intern), the key constructors
// (fn_8006A04C / fn_8006A098 / fn_8006A0D4), the view/scissor setter fn_8006A234, a <unsigned long, unsigned long>
// hash map (fn_8006A40C ctor, fn_8006A5A8 dtor, fn_8006A65C remove) and the static init of the file layer.
//
// The hash maps are one template: an empty-key marker, a growable vector of {value, key} slots, a count, the log2
// capacity and the mask. Linear probing; Remove uses backward-shift deletion; Insert doubles the table (at least
// 8 slots) when count > 3/4 of the slots. Hashes: Thomas Wang's 32-bit integer hash for unsigned long keys, Bob
// Jenkins' one-at-a-time hash over the 16 key bytes for the render-state keys.
#include "LyN/lyn.h"

// This unit was built for speed (loops unrolled by 8 / 2, individual stw saves, no stmw), without global common
// subexpression elimination (fields are reloaded inside loops), with every inline member expanded.
#pragma optimize_for_size off
#pragma function_align 4
#pragma always_inline on
#pragma opt_common_subs off

extern "C" void fn_800403C4(char* heap, void* p);                        // heap free
extern char lbl_804A807C[0x10];                                          // engine heap
extern "C" void* fn_800404E8(char* heap, void* p, unsigned long size);   // heap realloc
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern char lbl_80449C00[0x10];          // vtable of the preloader variant built by fn_8006A188
extern "C" void fn_800679C0(void* self, unsigned long* init);
extern "C" void* fn_80067AE8(void* self, long flags);
extern "C" void fn_8006A8B8(void* p);
extern "C" void __register_global_object(void* obj, void (*dtor)(void*), void* handle);

inline unsigned long LOA_Max(unsigned long a, unsigned long b) { return a > b ? a : b; }

// Growable array: data, size, capacity (engine heap, realloc based).
template<class T> struct LOA_Vector {
    T* m_data;
    unsigned long m_size;
    unsigned long m_capacity;
    LOA_Vector() : m_data(0), m_size(0), m_capacity(0) {}
    ~LOA_Vector() { SetCapacity(0); m_data = 0; }
    void SetCapacity(unsigned long n) {
        if (n != m_capacity) {
            if (m_size > n) m_size = n;
            T* p = (T*)fn_800404E8(lbl_804A807C, m_data, n * sizeof(T));
            if (n == 0 || p != 0) { m_data = p; m_capacity = n; }
        }
    }
    void Resize(unsigned long n) {
        if (n > m_capacity) SetCapacity(n);
        m_size = n;
    }
};

// Thomas Wang's 32-bit integer hash.
inline unsigned long LOA_Hash(unsigned long x) {
    x = ~x + (x << 15);
    x ^= x >> 12;
    x += x << 2;
    x ^= x >> 4;
    x = (x + (x << 3)) + (x << 11);
    x ^= x >> 16;
    return x;
}

// Open-addressing hash map (linear probing). A slot is free when its key equals m_empty; m_mask = (1 << m_shift) - 1.
// Init sizes the table to 1 << shift slots, all free. Insert grows (x2, at least 8 slots) when count > 3/4 of the slots.
template<class K, class V> struct LOA_HashMap {
    struct Entry { V value; K key; };
    K m_empty;
    LOA_Vector<Entry> m_tab;
    unsigned long m_count;
    unsigned long m_shift;
    unsigned long m_mask;
    LOA_HashMap() : m_count(0), m_shift(0), m_mask(0) {}
    void Construct(const K& empty) {
        m_tab.m_data = 0; m_tab.m_size = 0; m_tab.m_capacity = 0;
        m_count = 0;
        Init(6, empty);
    }
    void Init(unsigned long shift, K empty) {
        m_shift = shift;
        unsigned long n = 1 << m_shift;
        m_mask = n - 1;
        m_empty = empty;
        m_tab.Resize(n);
        for (unsigned long i = 0; i < n; i++) m_tab.m_data[i].key = m_empty;
        m_count = 0;
    }
    void Remove(const K& key);
    Entry* FindEntry(K key) {
        unsigned long i = m_mask & LOA_Hash(key);
        Entry* e = &m_tab.m_data[i];
        while (!(e->key == m_empty) && !(e->key == key)) {
            i = (i + 1) & m_mask;
            e = &m_tab.m_data[i];
        }
        return !(e->key == m_empty) ? e : 0;
    }
    bool Find(K key, V& v) {
        Entry* e = FindEntry(key);
        if (e != 0) {
            v = e->value;
            return true;
        }
        return false;
    }
    bool Put(K key, V v) {
        unsigned long i = m_mask & LOA_Hash(key);
        Entry* d = m_tab.m_data;
        Entry* e = &d[i];
        for (;;) {
            if (e->key == m_empty) {
                e->key = key;
                e->value = v;
                return true;
            }
            if (e->key == key) {
                e->value = v;
                return false;
            }
            i = (i + 1) & m_mask;
            e = &d[i];
        }
    }
    void Swap(LOA_HashMap& o) {
        Entry* d = m_tab.m_data; m_tab.m_data = o.m_tab.m_data; o.m_tab.m_data = d;
        unsigned long t;
        t = m_tab.m_size; m_tab.m_size = o.m_tab.m_size; o.m_tab.m_size = t;
        t = m_tab.m_capacity; m_tab.m_capacity = o.m_tab.m_capacity; o.m_tab.m_capacity = t;
        t = m_count; m_count = o.m_count; o.m_count = t;
        t = m_shift; m_shift = o.m_shift; o.m_shift = t;
        t = m_mask; m_mask = o.m_mask; o.m_mask = t;
    }
    void Grow() {
        LOA_HashMap tmp;
        tmp.Init(LOA_Max(m_shift + 1, 3), m_empty);
        unsigned long n = m_tab.m_size;
        unsigned long i = 0;
        if (n != 0) while (i < n) {
            Entry* e = &m_tab.m_data[i];
            if (!(e->key == m_empty)) {
                tmp.Put(e->key, e->value);
                tmp.m_count++;
            }
            i++;
        }
        Swap(tmp);
    }
    void Insert(K key, V v) {
        if (m_tab.m_size * 3 < m_count * 4) Grow();
        if (Put(key, v)) m_count++;
    }
    unsigned long First() {
        for (unsigned long i = 0; i < m_tab.m_size; i++) {
            if (!(m_tab.m_data[i].key == m_empty)) return i;
        }
        return (unsigned long)-1;
    }
    unsigned long Next(unsigned long i) {
        for (i++; i < m_tab.m_size; i++) {
            if (!(m_tab.m_data[i].key == m_empty)) return i;
        }
        return (unsigned long)-1;
    }
};

template<class K, class V> inline void LOA_HashMap<K, V>::Remove(const K& key) {
    unsigned long i = m_mask & LOA_Hash(key);
    Entry* e = &m_tab.m_data[i];
    Entry* d = m_tab.m_data;
    K k;
    while (key != (k = e->key) && m_empty != k) {
        i = (i + 1) & m_mask;
        e = &d[i];
    }
    K empty = m_empty;
    if (k == empty) return;
    Entry* hole = &d[i];
    hole->key = empty;
    unsigned long j = (i + 1) & m_mask;
    e = &m_tab.m_data[j];
    while ((k = e->key), k != m_empty) {
        unsigned long home = m_mask & LOA_Hash(k);
        if (home != j) {
            int b = i <= j;
            int a = home <= j;
            int c = home <= i;
            if ((a && b && c) || (!a && b) || (!a && !b && c)) {
                *hole = *e;
                i = j;
                hole = e;
                e->key = m_empty;
            }
        }
        j = (j + 1) & m_mask;
        e = &m_tab.m_data[j];
    }
    m_count--;
}

// Render-state keys. 8-byte halves compare as 64-bit words; KeyB and KeyC assign member by member.
struct LOA_RecBits {
    unsigned long f0:4; unsigned long f1:4; unsigned long f2:4; unsigned long f3:4; unsigned long f4:4;
    unsigned long f5:3; unsigned long f6:3; unsigned long f7:1; unsigned long f8:1; unsigned long f9:3;
    unsigned long f10:1;
};
struct LOA_RecBits12 {
    unsigned long a:1; unsigned long b:1; unsigned long c:9; unsigned long c11:1; unsigned long d:4; unsigned long e:16;
};
struct LOA_KeyA;
struct LOA_KeyB;
struct LOA_KeyC;
extern "C" void fn_8006A04C(LOA_KeyA* r);
extern "C" void fn_8006A098(LOA_KeyB* r, long a, long b);
extern "C" void fn_8006A0D4(LOA_KeyC* r);
struct LOA_KeyA {
    unsigned long bits; unsigned long w;      // bits holds a LOA_RecBits
    LOA_KeyA() { fn_8006A04C(this); }
    LOA_KeyA(const LOA_KeyA& o) : bits(o.bits), w(o.w) {}
    bool operator==(const LOA_KeyA& o) const { return *(const unsigned long long*)this == *(const unsigned long long*)&o; }
};
struct LOA_Bytes8 { unsigned char b0, b1, b2, b3, b4, b5, b6, b7; };
// KeyB tail with a member-wise copy constructor: a key passed by value is then copied field by field into registers
// (a block copy of the key keeps a dead stack copy of the parameter, which the target does not have for KeyA / KeyB).
struct LOA_Bytes8B {
    unsigned char b0, b1, b2, b3, b4, b5, b6, b7;
    LOA_Bytes8B() {}
    LOA_Bytes8B(const LOA_Bytes8B& o) : b0(o.b0), b1(o.b1), b2(o.b2), b3(o.b3), b4(o.b4), b5(o.b5), b6(o.b6), b7(o.b7) {}
};
struct LOA_KeyB {
    unsigned long bits; LOA_Bytes8B b;      // bits holds a LOA_RecBits12
    LOA_KeyB() { fn_8006A098(this, 0, 0); }
    LOA_KeyB(const LOA_KeyB& o) : bits(o.bits), b(o.b) {}
    LOA_KeyB& operator=(const LOA_KeyB& o) { bits = o.bits; b = o.b; return *this; }
    bool operator==(const LOA_KeyB& o) const {
        return *(const unsigned long long*)this == *(const unsigned long long*)&o &&
               *(const unsigned long*)((const char*)this + 8) == *(const unsigned long*)((const char*)&o + 8);
    }
};
struct LOA_KeyC {
    LOA_Bytes8 b; float f; unsigned long w;
    LOA_KeyC() { fn_8006A0D4(this); }
    LOA_KeyC& operator=(const LOA_KeyC& o) { b = o.b; f = o.f; w = o.w; return *this; }
    bool operator==(const LOA_KeyC& o) const {
        return *(const unsigned long long*)this == *(const unsigned long long*)&o &&
               *(const unsigned long long*)((const char*)this + 8) == *(const unsigned long long*)((const char*)&o + 8);
    }
};
// Bob Jenkins' one-at-a-time hash over the 16 key bytes.
inline unsigned long LOA_Hash(LOA_KeyC k) {
    unsigned long h = 0;
    for (unsigned long i = 0; i < sizeof(k); i++) {
        h += ((const unsigned char*)&k)[i];
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    h += h << 15;
    return h;
}
extern "C" void* fn_800400DC(char* heap, unsigned long size, unsigned long align);
extern "C" unsigned long* fn_802CC540(long id);
// Engine heap allocation with the alignment of the current thread's heap slot (heap + 0x388 = slot index).
inline void* LOA_HeapNew(unsigned long size) {
    unsigned long* t = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long ent = t ? t[*(unsigned long*)(heap + 0x388)] : 0;
    return fn_800400DC(heap, size, *(unsigned long*)(heap + ent * 0x2C + 0x3C));
}
struct LOA_Res;
extern "C" void fn_8006A110(LOA_Res* d, const LOA_KeyC* s);
// Cached resource (0x1C bytes): refcount at +0, the KeyC at +4 (built by fn_8006A110).
struct LOA_Res {
    unsigned short refs;
    static void* operator new(unsigned long size) { return LOA_HeapNew(size); }
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    LOA_Res(const LOA_KeyC& k) { fn_8006A110(this, &k); }
    char pad[0x1A];
};

inline void LOA_KeyCtor(LOA_KeyA* k) { fn_8006A04C(k); }
inline void LOA_KeyCtor(LOA_KeyB* k) { fn_8006A098(k, 0, 0); }
inline void LOA_KeyCtor(LOA_KeyC* k) { fn_8006A0D4(k); }
struct LOA_ResCache {
    LOA_HashMap<LOA_KeyA, LOA_Res*> a;
    LOA_HashMap<LOA_KeyB, LOA_Res*> b;
    LOA_HashMap<LOA_KeyC, LOA_Res*> c;
};

// Default construction of a map member (key ctor first, then the vector and the counters). fn_80068814 calls it
// through pointer locals so the member address stays in a register like the inlined member constructors of the target.
template<class K, class V> inline void LOA_MapConstruct(LOA_HashMap<K, V>& m) {
    LOA_KeyCtor(&m.m_empty);
    m.m_tab.m_data = 0; m.m_tab.m_size = 0; m.m_tab.m_capacity = 0;
    m.m_count = 0; m.m_shift = 0; m.m_mask = 0;
}
// Fixed pool of N 16-byte slots with a per-slot byte; the slot array is 16-byte aligned (dynamic stack alignment
// in fn_800683C4).
template<unsigned long N> struct LOA_Pool {
    unsigned long m_n;
    unsigned long m_a;
    unsigned long m_b;
    unsigned char m_used[N];
    unsigned char m_data[N * 16] __attribute__((aligned(16)));
    LOA_Pool() : m_n(N), m_a(0), m_b(0) {
        memset_generic(m_data, 0, sizeof(m_data));
        memset_generic(m_used, 0, sizeof(m_used));
    }
};

struct LOA_FlagByte { unsigned char f80:1; unsigned char f40:1; unsigned char f20:1; unsigned char rest:5; };

struct LOA_Loader {
    LOA_FlagByte flags;             // 0x000
    char pad_001[0x73];
    LOA_KeyA keyA;                  // 0x074
    LOA_KeyB keyB;                  // 0x07C
    LOA_KeyC keyC16[16];            // 0x088
    LOA_KeyC keyC4[4];              // 0x188
    char pad_1C8[0xC0];
    unsigned long w288;             // 0x288
    unsigned long w28C;             // 0x28C
    unsigned long a290[16];         // 0x290
    unsigned long a2D0[4];          // 0x2D0
    unsigned long a2E0[16];         // 0x2E0
    unsigned long a320[4];          // 0x320
    unsigned long a330[16];         // 0x330
    unsigned long a370[16];         // 0x370
    unsigned long a3B0[16];         // 0x3B0
    unsigned long w3F0;             // 0x3F0
    unsigned long w3F4;             // 0x3F4
    unsigned long w3F8;             // 0x3F8
    unsigned long w3FC;             // 0x3FC
    unsigned long w400;
    unsigned long w404;             // 0x404
    unsigned long w408;
    unsigned long w40C;             // 0x40C
    unsigned long w410;
    unsigned long w414;             // 0x414
    unsigned long w418;
    unsigned long w41C;             // 0x41C
    unsigned long w420;
    unsigned long w424;             // 0x424
    char pad_428[8];
    LOA_Pool<0x100> pool1;          // 0x430
    LOA_Pool<0xDE> pool2;           // 0x1540
    unsigned long w2410;            // 0x2410
    union { unsigned long w2414; struct { unsigned short h2414, h2416; } h; };   // 0x2414
};

// Constructor of the loader object: everything set to -1, then the flags, the default render-state keys, the
// 16 + 4 key tables, the word tables and the two default pools (0x100 and 0xDE slots), each built in a stack
// temporary and assigned.
extern "C" void fn_800683C4(LOA_Loader* self) {
    unsigned long i;
    memset_generic(self, -1, sizeof(LOA_Loader));
    self->w28C = 0;
    self->flags.f40 = 0;
    self->w288 = 0;
    self->flags.f20 = 0;
    self->w3F4 = 0;
    self->w3F8 = 0;
    self->flags.f80 = 0;
    self->keyA = LOA_KeyA();
    self->keyB = LOA_KeyB();
    for (i = 0; i < 16; i++) {
        self->a2E0[i] = 0;
        self->a290[i] = 0;
        self->keyC16[i] = LOA_KeyC();
    }
    for (i = 0; i < 4; i++) {
        self->a320[i] = 0;
        self->a2D0[i] = 0;
        self->keyC4[i] = LOA_KeyC();
    }
    for (i = 0; i < 16; i++) {
        self->a330[i] = 0;
        self->a370[i] = 0;
        self->a3B0[i] = 0;
    }
    self->w3F0 = 0;
    self->w40C = 0;
    self->w414 = 0;
    self->w41C = 0;
    self->w424 = 0;
    self->w404 = 0;
    self->pool1 = LOA_Pool<0x100>();
    self->pool2 = LOA_Pool<0xDE>();
    self->w2414 = 0;
    self->w3FC = 0;
    self->w2410 = 0;
    self->h.h2414 = 0x1000;
    self->h.h2416 = 0x1000;
}

// Reference-counted object: the count at +0x10, a deleting virtual dtor at slot 8 (v0).
struct LOA_RefObj {
    virtual void v0(long deleting);
    char pad_04[0x0C];
    long refs;                           // +0x10
};

// Release one reference; the last one deletes the object through its virtual dtor.
extern "C" void fn_800687E0(LOA_RefObj* p) {
    p->refs = p->refs - 1;
    if (p->refs != 0) return;
    if (p == 0) return;
    p->v0(1);
}

// Constructor of the resource cache: three 64-slot hash maps; the empty-key marker of each map is a zeroed key
// with one marker bit set (bit 0 of KeyA, bit 20 of KeyB, byte 7 of KeyC).
// NONMATCHING: 99.5% register numbering of the constants and key words in the Init expansions of A and B (the constant
// 1 of the marker bit is shared with the 1 << shift in r0 of the target); every call, store, stack slot and loop matches; logic verified
extern "C" LOA_ResCache* fn_80068814(LOA_ResCache* self) {
    LOA_HashMap<LOA_KeyB, LOA_Res*>* pb;
    LOA_HashMap<LOA_KeyC, LOA_Res*>* pc;
    LOA_MapConstruct(self->a);
    pb = &self->b;
    LOA_MapConstruct(*pb);
    pc = &self->c;
    LOA_MapConstruct(*pc);
    LOA_KeyA ka; memset_generic(&ka, 0, sizeof(ka)); ((LOA_RecBits*)&ka.bits)->f10 = 1;
    self->a.Init(6, ka);
    LOA_KeyB kb; memset_generic(&kb, 0, sizeof(kb)); ((LOA_RecBits12*)&kb.bits)->c11 = 1;
    self->b.Init(6, kb);
    LOA_KeyC kc; memset_generic(&kc, 0, sizeof(kc)); kc.b.b7 = 1;
    self->c.Init(6, kc);
    return self;
}

// Destructor of the resource cache: drops one reference of every cached resource (freeing the last), then the
// three slot vectors, then the object itself when flags > 0.
template<class K> inline void LOA_ReleaseAll(LOA_HashMap<K, LOA_Res*>& m, unsigned long& i) {
    for (i = m.First(); i != (unsigned long)-1; i = m.Next(i)) {
        LOA_Res* r = m.m_tab.m_data[i].value;
        if (--r->refs == 0) {
            if (r != 0) fn_800403C4(lbl_804A807C, r);
        }
    }
}

// The slot index is one variable shared by the three release loops (a per-loop index swaps r30/r31).
extern "C" LOA_ResCache* fn_80068EE0(LOA_ResCache* self, short flags) {
    unsigned long i;
    if (self != 0) {
        LOA_ReleaseAll(self->a, i);
        LOA_ReleaseAll(self->b, i);
        LOA_ReleaseAll(self->c, i);
        self->c.~LOA_HashMap();
        self->b.~LOA_HashMap();
        self->a.~LOA_HashMap();
        if (flags > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Deleting destructor of a plain heap block: frees it when flags > 0, returns the block.
extern "C" void* fn_80069404(void* p, short flags) {
    if (p != 0 && flags > 0) {
        fn_800403C4(lbl_804A807C, p);
    }
    return p;
}

// Interns a KeyC render state: returns the cached resource with one more reference; a new one (0x1C bytes,
// refcount 1, key copied in by fn_8006A110) is created and inserted when the key is not cached.
// NONMATCHING: 97.1% stack slots of the by-value key copies and a few redundant reloads (target reloads the
// probe key and the grow mask); lookup, allocation, grow/rehash and insert follow the asm block by block
#pragma push
#pragma opt_loop_invariants off     // the probe loops reload the map fields every iteration here
extern "C" LOA_Res* fn_80069454(LOA_ResCache* self, const LOA_KeyC* key) {
    LOA_Res* res = 0;
    if (!self->c.Find(*key, res)) {
        res = new LOA_Res(*key);
        self->c.Insert(*key, res);
    }
    res->refs++;
    return res;
}
#pragma pop


// KeyA constructor: the flag word (fields 1 and 3 set) and 0xFFFF.
extern "C" void fn_8006A04C(LOA_KeyA* r) {
    LOA_RecBits* b = (LOA_RecBits*)&r->bits;
    b->f0 = 0;
    b->f1 = 1;
    b->f2 = 0;
    b->f5 = 0;
    b->f3 = 1;
    b->f4 = 0;
    b->f6 = 0;
    b->f7 = 0;
    b->f8 = 0;
    b->f9 = 0;
    b->f10 = 0;
    r->w = 0xFFFF;
}

// KeyB constructor: a flag word with the two given flag bits at the top and the 4-bit field 7 at bits 16..19,
// then the byte 7 and the 0xFF pair of the 8-byte tail.
extern "C" void fn_8006A098(LOA_KeyB* k, long a, long b) {
    LOA_RecBits12 bits;
    *(unsigned long*)&bits = 0;
    *(unsigned long*)&k->b.b0 = 0;
    *(unsigned long*)&k->b.b4 = 0;
    bits.a = a;
    bits.b = b;
    bits.d = 7;
    k->b.b0 = 7;
    k->bits = *(unsigned long*)&bits;
    k->b.b4 = 7;
    k->b.b5 = 0xFF;
    k->b.b6 = 0xFF;
}

// KeyC constructor: bytes {0,1,1,1,0,6,1,0}, float 0.0, word 0.
extern "C" void fn_8006A0D4(LOA_KeyC* k) {
    unsigned char* r = (unsigned char*)k;
    r[0] = 0;
    r[1] = 1;
    r[2] = 1;
    r[3] = 1;
    r[4] = 0;
    r[5] = 6;
    r[6] = 1;
    r[7] = 0;
    *(float*)(r + 8) = 0.0f;
    *(unsigned long*)(r + 12) = 0;
}

// Resource constructor (0x1C bytes): refcount 1, the KeyC copied in at +4, and the bytes 1..3 of the key again
// at +0x17..+0x19.
extern "C" void fn_8006A110(LOA_Res* res, const LOA_KeyC* key) {
    unsigned char* d = (unsigned char*)res;
    const unsigned char* s = (const unsigned char*)key;
    *(unsigned short*)d = 1;
    d[4] = s[0];
    d[5] = s[1];
    d[6] = s[2];
    d[7] = s[3];
    d[8] = s[4];
    d[9] = s[5];
    d[10] = s[6];
    d[11] = s[7];
    *(float*)(d + 12) = *(const float*)(s + 8);
    *(unsigned long*)(d + 16) = *(const unsigned long*)(s + 12);
    d[0x17] = s[1];
    d[0x18] = s[2];
    d[0x19] = s[3];
}

// Constructor of the preloader variant: the base constructor, then the vtable.
extern "C" void* fn_8006A188(void* self, unsigned long* init) {
    fn_800679C0(self, init);
    *(void**)self = lbl_80449C00;
    return self;
}

// Deleting destructor of the preloader variant: base dtor, then free when flags > 0.
extern "C" void* fn_8006A1C4(void* self, short flags) {
    if (self != 0) {
        fn_80067AE8(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

extern "C" long fn_8006A228() {
    return 1;
}

extern "C" void fn_8006A230() {
}

struct LOA_Rect16 { unsigned short x, y, w, h; };
struct LOA_Range { float zn, zf; };
struct LOA_Viewport {
    LOA_Rect16 r; LOA_Range z;
    LOA_Viewport& operator=(const LOA_Viewport& o) {
        *(unsigned long long*)&r = *(const unsigned long long*)&o.r;
        *(unsigned long long*)&z = *(const unsigned long long*)&o.z;
        return *this;
    }
};
struct LOA_ViewDesc {
    unsigned char flags; unsigned char b1; unsigned short h2; float f4;
    LOA_Viewport vp;
    LOA_Rect16 sc;
};

struct LOA_K3DRoot {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37();
    virtual void SetViewport(unsigned short x, unsigned short y, unsigned short w, unsigned short h, float zn, float zf); // 0xA0
    virtual void SetScissor(long x0, long y0, long x1, long y1);                                                         // 0xA4
};
extern LOA_K3DRoot* lbl_8054E178;          // K3D render root

struct LOA_RenderFlags { unsigned char f80:1; unsigned char f40:1; unsigned char f20:1; unsigned char f10:1; unsigned char rest:4; };

struct LOA_View {
    char pad_00[0x90];
    LOA_RenderFlags rflags;          // 0x90
    char pad_91[0x24B0 - 0x91];
    LOA_ViewDesc desc;               // 0x24B0
    char pad_24D0[0x2548 - 0x24D0];
    LOA_Viewport vp;                 // 0x2548
};

// View setter: the viewport (from the descriptor when bit 0 is set, else the K3D default rectangle with depth
// 0..1) and the scissor rectangle (from the descriptor when bit 1 is set, else the viewport) are sent to the K3D
// root; the viewport is kept at +0x2548 (flag 0x10 of +0x90) and the descriptor at +0x24B0.
#pragma push
#pragma opt_common_subs on      // the scissor arguments are evaluated in the CSE order here
extern "C" void fn_8006A234(LOA_View* self, LOA_ViewDesc* d) {
    LOA_Viewport vp;
    LOA_Rect16* sc;
    if (d->flags & 1) {
        vp = d->vp;
    } else {
        vp.r.x = *(unsigned long*)((char*)lbl_8054E178 + 0x5C8);
        vp.r.y = *(unsigned long*)((char*)lbl_8054E178 + 0x5CC);
        vp.r.w = *(unsigned long*)((char*)lbl_8054E178 + 0x5C0);
        vp.r.h = *(unsigned long*)((char*)lbl_8054E178 + 0x5C4);
        vp.z.zn = 0.0f;
        vp.z.zf = 1.0f;
    }
    if (d->flags & 2) {
        sc = &d->sc;
    } else {
        sc = &vp.r;
    }
    lbl_8054E178->SetViewport(vp.r.w, vp.r.h, vp.r.x, vp.r.y, vp.z.zn, vp.z.zf);
    {
        LOA_Viewport t;
        float zf = vp.z.zf; float zn = vp.z.zn;
        t.z.zf = zf; t.z.zn = zn;
        t.r.x = vp.r.x; t.r.y = vp.r.y; t.r.w = vp.r.w; t.r.h = vp.r.h;
        self->vp = t;
    }
    self->rflags.f10 = 1;
    lbl_8054E178->SetScissor(sc->x, sc->y, sc->x + sc->w, sc->y + sc->h);
    self->desc = *d;
}
#pragma pop

typedef LOA_HashMap<unsigned long, unsigned long> LOA_UlMap;

// Constructor of the <unsigned long, unsigned long> hash map: 64 slots, empty key 0.
extern "C" LOA_UlMap* fn_8006A40C(LOA_UlMap* t) {
    unsigned long z = 0;
    t->Construct(z);
    return t;
}

// Deleting destructor of the <unsigned long, unsigned long> hash map.
extern "C" LOA_UlMap* fn_8006A5A8(LOA_UlMap* t, short flags) {
    if (t != 0) {
        t->~LOA_UlMap();
        if (flags > 0) fn_800403C4(lbl_804A807C, t);
    }
    return t;
}
// Removes a key from the <unsigned long, unsigned long> hash map (backward-shift deletion).
// NONMATCHING: 99.3% r5/r7 swapped between the hole pointer and the probe pointer of the shift loop; logic identical
extern "C" void fn_8006A65C(LOA_UlMap* t, unsigned long key) {
    t->Remove(key);
}

// Clears the word at the pointer.
extern "C" void fn_8006A830(unsigned long* p) {
    *p = 0;
}

// Static initializer of the file layer: two 3-word objects zeroed and registered for destruction (fn_8006A8B8). The
// unit's .bss holds, in order, the registration record of the first object, the object, the record of the second
// object, the object (target label lbl_804AAEA8, 0x30 bytes); pool_data gives the single base register of the target.
// EQUIVALENT: same instructions; the base is the unit's own .bss symbol, which the target names lbl_804AAEA8
#pragma push
#pragma pool_data on
static unsigned long s_chainA[3]; static unsigned long s_objA[3];
static unsigned long s_chainB[3]; static unsigned long s_objB[3];
extern "C" void fn_8006A83C() {
    unsigned long* q;
    s_objA[0] = 0;
    q = s_objA;
    q[1] = 0;
    q[2] = 0;
    __register_global_object(q, fn_8006A8B8, s_chainA);
    s_objB[0] = 0;
    q = s_objB;
    q[1] = 0;
    q[2] = 0;
    __register_global_object(q, fn_8006A8B8, s_chainB);
}
#pragma pop
