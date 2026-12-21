// Magma "MGM:Font" packet D0704 (0x803E7AD8-0x803E9EC8).
// The part 0x803E7AD8-0x803E9E64 was compiled WITHOUT optimisation (-O0 style: every inline helper call keeps its own
// temporaries, parameters of inlined calls live in registers or in 4-byte frame slots, bl _savegpr_N): the vector
// member instantiations of the font object (push_back, reserve, insert, erase, __grow, __allocate ...) and the
// bit-flag accessors of the object. A function that is defined EARLIER in the file is inlined into later callers
// (as in the original), so the order of the definitions must stay the address order.
// Font object: byte flags at +0x21 and +0x22 (one bit per slot), 8 slots of {short x, short y, void* obj} at +0x24,
// a 0x14-byte element vector at +0x14 (data, size, cap), Magma new/delete hooks lbl_8054DA18 / lbl_8054DA1C.
// Speed mode (the default profile) applies again from 0x803E9E68 (vtable store, deleting destructor).
#pragma use_lmw_stmw off
#pragma optimization_level 0

inline void* operator new(unsigned long, void* p) { return p; }
extern "C" void abort(void);
extern "C" void fprintf(void* stream, const char* fmt, ...);
extern "C" void* memmove(void* dst, const void* src, unsigned long n);

extern char lbl_8049C588[];                         // vtable of the font class
extern char lbl_8049C570[];                         // "vector length error" message
extern char __files[];                              // stderr (MSL)
extern char lbl_80544948[0x30];                     // allocator object of the new hook (its first word is passed)
extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma new hook
extern "C" void fn_803A12E0(void);                  // length error of the 8-byte vector (no message)
extern "C" void fn_802A5A10(void* p);

// A slot index (1-byte class passed by value = by address in the ABI) and the small helper classes
struct Key { unsigned char v; };
struct KeyM { unsigned char v; KeyM(unsigned char c) { v = c; } };   // the slot index as a member of the element (non-trivial copy)
struct Pt16 { short x; short y; Pt16() {} Pt16(short a, short b) { x = a; y = b; } };
struct FontSlot { Pt16 pt; void* obj; };
struct Rec {                                        // 16-byte slot record passed to the slot (un)binding functions
    long a; Pt16 pt; unsigned char c; long d;
    Rec(long a_, Pt16 p, Key k, long d_) { a = a_; pt = p; c = k.v; d = d_; }
};
struct Val { long a; Pt16 pt; KeyM k; long c; };     // the record as stored in the vector element
struct Elem { unsigned long key; Val val; };        // 0x14-byte element of the vector at +0x14
struct E8 {                                         // 8-byte entry of the object vector: owner word, flag byte (+4), level byte (+5)
    unsigned long a; bool b; bool c;                // (bool: a plain lbz/stb byte copy without extension)
    E8(const E8& o) { a = o.a; b = o.b; c = o.c; }
    E8& operator=(const E8& o) { a = o.a; b = o.b; c = o.c; return *this; }
};
struct Alloc { };
struct VecCap : Alloc { unsigned long cap; };       // capacity shares its address with the allocator
union Tag4 { unsigned long w; unsigned char v; };   // empty tag objects live in 4-byte frame slots
struct It20 {                                       // iterator of the element vector: a class around the pointer (lives in the frame)
    Elem* p;
    It20(Elem* q) { p = q; }
    It20(const It20& o) { p = o.p; }
    Elem& operator*() { return *p; }
    Elem* operator->() { return p; }
    It20& operator++() { p = p + 1; return *this; }
    bool operator==(const It20& o) { return p == o.p; }
    bool operator!=(const It20& o) { return !(*this == o); }
    bool operator<(const It20& o) { return p < o.p; }
};
struct Vec20 { Elem* data; long size; VecCap cp;
    inline It20 itbegin() { return It20(data); }
    inline It20 itend() { return It20(data + size); }
    inline Alloc* alloc() { return &cp; }
    inline unsigned long* capref() { return &cp.cap; }
    inline const unsigned long& capacity() { return cp.cap; }
    inline Elem* begin() { return data; }
    inline Elem* end() { return data + size; }
};
struct PodTag { };                                  // tag that selects the plain-data overloads (true_type / false_type)
struct CapPair {                                    // capacity and (empty) allocator of the 8-byte vector in one word
    unsigned long cap;
    inline unsigned long& first() { return cap; }
    inline Alloc& second() { return *(Alloc*)this; }
};
struct Vec8;
extern "C" void fn_803E9C0C(Vec8* v, unsigned long n, PodTag tag);
extern void (*lbl_8054DA1C)(void*);                 // Magma delete hook
inline void destroy8(Alloc& a) { }
inline void deallocate8(Alloc& a, E8* p) { lbl_8054DA1C(p); }
struct Vec8 { E8* data; long size; CapPair cp;
    inline Alloc& allocator() { return cp.second(); }
    inline unsigned long& capacityRef() { return cp.first(); }
    inline void destroyAll(PodTag) { size = 0; }
    inline void destroyAll() { destroyAll(PodTag()); }
    inline void destroyLast(long n, PodTag) { size = size - n; }
    inline void destroyLast(long n) { destroyLast(n, PodTag()); }
    inline void clear() { destroyLast(size); }
    inline void allocate(unsigned long n) { fn_803E9C0C(this, n, PodTag()); }
    inline void allocate(unsigned long n, PodTag tag) { fn_803E9C0C(this, n, tag); }
    inline void allocateFor(unsigned long n) { allocate(n, PodTag()); }
    inline Alloc* alloc() { return (Alloc*)&cp; }
    inline unsigned long* capref() { return &cp.cap; }
    inline const unsigned long& capacity() { return cp.cap; }
    inline E8* begin() { return data; }
    inline E8* end() { return data + size; }
};

struct Font {                                       // the font object (only the used part)
    char pad[0x14]; Vec20 v;                         // +0x14 element vector
    unsigned char b20, b21, b22, pad23;              // +0x21 / +0x22 slot bit flags
    FontSlot slots[8];                               // +0x24
};
struct SBufBase {                                   // split buffer: data, size, capacity, allocator reference, start
    Elem* data; long size; unsigned long cap; Alloc* a; long start;
    inline unsigned long* capref() { return &cap; }
    SBufBase(Alloc* al) { data = 0; size = 0; cap = 0; a = al; capref(); capref(); start = 0; }
};
struct SBuf : SBufBase {
    SBuf(Alloc* al) : SBufBase(al) { }
    inline Alloc* alloc() { return a; }
    inline unsigned long* capref() { return &cap; }
    inline const unsigned long& capacity() { return cap; }
    inline Elem* end() { return data + start + size; }
};

// helpers of the MSL vector instantiations (always inlined)
inline const unsigned long& umax(const unsigned long& a, const unsigned long& b) { return a < b ? b : a; }
inline unsigned long max20(Alloc* a) { unsigned long x = 0x0CCCCCCC; return x ? x : 1; }   // max_size, 0x14-byte elements
inline unsigned long max8(Alloc* a) { unsigned long x = 0x1FFFFFFF; return x ? x : 1; }    // max_size, 8-byte elements
inline unsigned long max_b(const unsigned long& x) { return x ? x : 1; }
inline unsigned long max_a0() { return 0x0CCCCCCC; }
inline unsigned long max_c20(Alloc* a) { return max_b(max_a0()); }       // max_size with the temporary bound by reference
inline void lenerr() { const char* msg = lbl_8049C570; fprintf(__files + 0xa0, msg); abort(); }   // "vector length error"
inline Elem* alloc20(Alloc* a, unsigned long n) { return (Elem*)lbl_8054DA18(n * 0x14, *(long*)lbl_80544948); }
inline E8* alloc8(Alloc* a, unsigned long n) { return (E8*)lbl_8054DA18(n * 8, *(long*)lbl_80544948); }

extern "C" long fn_803E812C(Font* f, Key k);
extern "C" long fn_803E7D68(Font* f, Key k);
extern "C" void fn_803E6A1C(Font* f, Rec* r);
extern "C" void fn_803E7030(Font* f, Rec* r);
extern "C" unsigned long fn_803E9848(Vec20* self, unsigned long n);
extern "C" void fn_803E91C4(Vec20* self, unsigned long n, Elem* value);
extern "C" Elem* fn_803E85E4(Vec20* v, Elem* it, unsigned char* unused);
extern "C" void fn_803E9A08(Vec20* v, unsigned long n, unsigned char* flag);
extern "C" void fn_803E9DAC(SBuf* v, unsigned long n, unsigned char* flag);
extern "C" void* fn_803E9CC8(SBuf* self, short del);

// 0x803E7AD8: slot point of slot *key (the packed 16-bit pair), (-0x8000,-0x8000) when the slot is not loaded
// NONMATCHING: 98.3% register numbers of the saved variables
extern "C" Pt16 fn_803E7AD8(Font* self, Key key) {
    bool found = false;
    unsigned long c;
    if (fn_803E812C(self, key)) {
        if (fn_803E7D68(self, key)) found = true;
    }
    if (found) {
        c = key.v;
        return self->slots[c].pt;
    }
    return Pt16(-0x8000, -0x8000);
}

inline void SetBit22(Font* f, Key k) { unsigned long n = k.v; f->b22 |= (unsigned char)(1 << n); }
inline void ClrBit22(Font* f, Key k) { unsigned long n = k.v; f->b22 &= (unsigned char)~(1 << n); }
inline void SetFlag22(Font* f, Key k, bool on) { if (on) SetBit22(f, k); else ClrBit22(f, k); }

// 0x803E7B88: build the slot record from the slot point, then bind the slot (flag: set the bit in 0x22, then fn_803E6A1C)
// or release it (fn_803E7030, then clear the bit)
// NONMATCHING: 95.8% register numbers; the original copies the key for the record argument after the point copy
extern "C" void fn_803E7B88(Font* self, Key key, long flag) {
    Rec q(0, fn_803E7AD8(self, key), key, 0);
    if (flag) {
        SetFlag22(self, key, flag);
        fn_803E6A1C(self, &q);
    } else {
        fn_803E7030(self, &q);
        SetFlag22(self, key, flag);
    }
}

inline bool Test22(Font* f, Key k) {
    unsigned long n = k.v;
    bool a;
    if (f->b22 & (1 << n)) a = true; else a = false;
    return a;
}
inline bool Test21(Font* f, Key k) {
    unsigned long n = k.v;
    bool a;
    if (f->b21 & (1 << n)) a = true; else a = false;
    return a;
}

// 0x803E7D68: is the bit of slot *k set in byte 0x22 (slot is bound)?
extern "C" long fn_803E7D68(Font* f, Key k) { return Test22(f, k); }

inline void SetBit21(Font* f, Key k) { unsigned long n = k.v; f->b21 |= (unsigned char)(1 << n); }
inline void ClrBit21(Font* f, Key k) { unsigned long n = k.v; f->b21 &= (unsigned char)~(1 << n); }
inline void SetFlag21(Font* f, Key k, bool on) { if (on) SetBit21(f, k); else ClrBit21(f, k); }
inline It20 find20(It20 first, It20 last, const unsigned long& key) {   // std::find over the element vector by key
    while (first != last) {
        if (key == first->key) return first;
        ++first;
    }
    return last;
}

// 0x803E7DC4: set (flag) or clear the bit of slot *key in byte 0x21; when cleared, erase the element with key *key
// of the 0x14-byte element vector at +0x14 (find + erase)
// NONMATCHING: 50.3% the original -O0 expansion of std::find / erase copies the iterators through many more frame temporaries (872 vs 488 bytes)
extern "C" void fn_803E7DC4(Font* self, Key key, long flag) {
    SetFlag21(self, key, flag);
    if (flag == 0) {
        unsigned long k = key.v;
        It20 p = find20(self->v.itbegin(), self->v.itend(), k);
        if (p != self->v.itend()) {
            Tag4 t;
            t.v = 0;
            It20 r = It20(fn_803E85E4(&self->v, p.p, &t.v));
        }
    }
}

// 0x803E812C: is the bit of slot *k set in byte 0x21 (slot is loaded)?
extern "C" long fn_803E812C(Font* f, Key k) { return Test21(f, k); }

// 0x803E8188: byte 0x21 in the top 8 bits
extern "C" unsigned long fn_803E8188(unsigned char* self) {
    return (unsigned long)self[0x21] << 24;
}

inline unsigned long gwrap(Vec20* s, unsigned long n) { return fn_803E9848(s, n); }
inline void construct(Alloc* a, const Elem& v, Elem* p) { new (p) Elem(v); }

// 0x803E8194: push_back of one element: capacity growth query (fn_803E9848, result unused), then the in-place copy
// (dead in this build: a constant-false flag) or fn_803E91C4 (insert of one element at the end)
// NONMATCHING: 99.7% stack slot numbers of the temporaries
extern "C" void fn_803E8194(Vec20* self, Elem* rec) {
    Tag4 t0;
    Tag4 t1;
    t0.v = 0;
    t1.v = t0.v;
    gwrap(self, 1);
    unsigned char c0 = 0;
    unsigned char c1 = c0;
    if (c1) {
        construct(self->alloc(), *rec, self->end());
        self->size = self->size + 1;
    } else {
        fn_803E91C4(self, 1, rec);
    }
}

struct Tmp20 { Alloc* a; Vec20 v; };               // temporary vector: allocator reference, then data / size / cap
inline void construct20r(Alloc* a, const Elem& v, Elem* p) { new (p) Elem(v); }
inline void ucopy20(It20 first, const It20& last, Vec20& tv) {    // copy [first, last) to the end of tv, counting the size
    Elem* dst = tv.data + tv.size;
    for (; first.p < last.p; ++first, ++dst, tv.size = tv.size + 1) {
        construct20r(tv.alloc(), *first, dst);
    }
}

// 0x803E82E0: reserve(n) of the element vector (no capacity test): builds a temporary vector with room for n elements
// (fn_803E9A08), copies the old elements into it, then swaps data / size / cap and destroys the temporary
// NONMATCHING: 72.0% the original walks the elements with iterator objects whose copies live in the frame (about 150 bytes more code)
extern "C" void fn_803E82E0(Vec20* self, unsigned long n) {
    Tmp20 tmp;
    Tag4 t0;
    Tag4 t1;
    tmp.a = self->alloc();
    tmp.v.data = 0;
    tmp.v.size = 0;
    tmp.v.cp.cap = 0;
    t0.v = 0;
    t1.v = t0.v;
    fn_803E9A08(&tmp.v, n, &t1.v);
    ucopy20(self->itbegin(), self->itend(), tmp.v);
    self->size = 0;
    unsigned long c1 = *self->capref();
    *self->capref() = *tmp.v.capref();
    *tmp.v.capref() = c1;
    Elem* d1 = self->data;
    self->data = tmp.v.data;
    tmp.v.data = d1;
    long s1 = self->size;
    self->size = tmp.v.size;
    tmp.v.size = s1;
    if (tmp.v.data) {
        long n2 = tmp.v.size;
        tmp.v.size = tmp.v.size - n2;
        lbl_8054DA1C(tmp.v.data);
    }
}

// 0x803E85E4: erase one 0x14-byte element of the vector (memmove the tail down, size--); returns the iterator
extern "C" Elem* fn_803E85E4(Vec20* v, Elem* it, unsigned char* unused) {
    Elem* end = v->data + v->size;
    memmove(it, it + 1, ((end - it) - 1) * sizeof(Elem));
    v->size = v->size - 1;
    return it;
}

// Temporary vector of the 8-byte entries: takes over the old storage in the swaps and frees it in its destructor.
template <class T> inline T& moveRef(T& x) { return x; }
template <class T> inline void swapValues(T& a, T& b) { T t = moveRef(a); a = moveRef(b); b = t; }
inline void construct8(Alloc& a, E8* p, const E8& v) { new (p) E8(v); }
struct TmpVec8 : Vec8 {
    TmpVec8() { data = 0; size = 0; cp.cap = 0; }
    ~TmpVec8() {
        if (data) {
            clear();
            destroy8(allocator());
            deallocate8(allocator(), data);
        }
    }
    inline void append(E8* first, E8* last, PodTag) {
        for (E8* dst = data + size; first < last; ++first, ++dst, ++size) construct8(allocator(), dst, moveRef(*first));
    }
    inline void append(E8* first, E8* last) { append(first, last, PodTag()); }
};

// 0x803E8670: reserve(n) of the 8-byte entry vector (twin of fn_803E82E0; storage from fn_803E9C0C): builds a temporary
// vector with room for n entries, copies the old entries into it, then swaps the storage (the temporary frees the old one)
extern "C" void fn_803E8670(Vec8* self, unsigned long n) {
    Alloc& a = self->allocator();
    TmpVec8 tmp;
    tmp.allocate(n);
    tmp.append(self->begin(), self->end());
    self->destroyAll();
    swapValues(self->capacityRef(), tmp.capacityRef());
    swapValues(self->data, tmp.data);
    swapValues(self->size, tmp.size);
}

// max_size of the 8-byte entry vector (never 0)
inline Alloc& allocatorOf(Vec8* v) { return v->allocator(); }
inline const unsigned long& capacityOf(Vec8* v) { return v->cp.first(); }
inline unsigned long allocMaxSize8(Alloc& a) { unsigned long x = 0x1FFFFFFF; return x ? x : 1; }
inline unsigned long maxSize8(Vec8* v) { return allocMaxSize8(allocatorOf(v)); }

// 0x803E892C: MSL vector growth for the 8-byte entry vector (same rule as fn_803E9848, max_size 0x1FFFFFFF);
// the length error path calls fn_803A12E0 (no message)
extern "C" unsigned long fn_803E892C(Vec8* self, unsigned long n) {
    unsigned long m = maxSize8(self);
    unsigned long cap = capacityOf(self);
    if (n > m - cap) fn_803A12E0();
    unsigned long third = m / 3;
    if (cap < third) return cap + umax(((cap + 1) * 3) / 5, n);
    if (cap < third * 2) return cap + umax((cap + 1) / 2, n);
    return m;
}

// 0x803E8AC4: reset the entry vector to an empty vector with capacity n: size = 0, free the storage through the
// delete hook (data = cap = 0), then allocate n entries with fn_803E9C0C
extern "C" void fn_803E8AC4(Vec8* self, void* unused, unsigned long n) {
    self->clear();
    if (self->data) {
        destroy8(self->allocator());
        deallocate8(self->allocator(), self->data);
        self->data = 0;
        self->capacityRef() = 0;
    }
    self->allocateFor(n);
}

// 0x803E8B80: erase one 8-byte entry of the vector; returns the iterator
extern "C" E8* fn_803E8B80(Vec8* v, E8* it) {
    E8* end = v->data + v->size;
    memmove(it, it + 1, ((end - it) - 1) * sizeof(E8));
    v->size = v->size - 1;
    return it;
}

extern "C" E8* fn_803E9AC4(Vec8* self, E8* first, unsigned long before, unsigned long count, unsigned long oldcap);
// the growth rule of fn_803E892C as an inline helper (its out-of-line copy is emitted before, the callers expand it)
inline unsigned long grow8(Vec8* self, unsigned long n) {
    unsigned long m = maxSize8(self);
    unsigned long cap = capacityOf(self);
    if (n > m - cap) fn_803A12E0();
    unsigned long third = m / 3;
    if (cap < third) return cap + umax(((cap + 1) * 3) / 5, n);
    if (cap < third * 2) return cap + umax((cap + 1) / 2, n);
    return m;
}
inline E8* copyBackwardLoop8(E8* first, E8* last, E8* result) {     // std::copy_backward
    while (last > first) *--result = *--last;
    return result;
}
inline E8* copyBackward8(E8* first, E8* last, E8* result) { return copyBackwardLoop8(first, last, result); }
inline void shiftUp8(E8* first, E8* last, E8* result) { copyBackward8(first, last, result); }
inline const E8* addressOf(const E8& x) { return &x; }
// Growing the block in place: this allocator never can (the new capacity is computed, then not used).
inline bool growInPlace(Vec8* v, unsigned long n, unsigned long& newCap, PodTag) { newCap = grow8(v, n); return false; }
inline bool growInPlace(Vec8* v, unsigned long n, unsigned long& newCap) { return growInPlace(v, n, newCap, PodTag()); }
inline bool growInPlace(Vec8* v) { unsigned long newCap; return growInPlace(v, 1, newCap); }
// New block with room for one more entry (the old one stays with the caller), x stored at its index.
inline void growAndStore(Vec8* v, long idx, const E8& x) {
    unsigned long newCap = grow8(v, 1);
    unsigned long newSize = v->size + 1;            // not used
    v->allocateFor(newCap);
    v->data[idx] = x;
}

// 0x803E8BFC: vector<E8>::insert(pos, x) for the 8-byte entries: in place when size < capacity (shift the tail up by
// one, x is re-addressed when it lives inside the shifted range), otherwise the growth rule (fn_803E892C inlined),
// a new block through fn_803E9C0C, x is stored at the insertion index and fn_803E9AC4 moves the old entries over
extern "C" E8* fn_803E8BFC(Vec8* self, E8* pos, const E8& x) {
    if (self->size < capacityOf(self) || growInPlace(self)) {
        E8* last = self->end();
        const E8* v = addressOf(x);
        if (pos <= v && v < last) ++v;
        ++last;
        ++self->size;
        shiftUp8(pos, last - 1, last);
        *pos = *v;
    } else {
        E8* oldData = self->data;
        unsigned long oldCap = capacityOf(self);
        long idx = pos - self->data;
        growAndStore(self, idx, x);
        pos = fn_803E9AC4(self, oldData, idx, 1, oldCap);
    }
    return pos;
}

// the growth rule of fn_803E9848 as an inline helper: its out-of-line copy (below in the file) is emitted after this
// function, which expands it in place
inline unsigned long grow20(Vec20* self, unsigned long n) {
    unsigned long m = max_c20(self->alloc());
    unsigned long cap = self->capacity();
    if (n > m - cap) {
        fprintf(__files + 0xa0, lbl_8049C570);
        abort();
    }
    unsigned long third = m / 3;
    if (cap < third) {
        return cap + umax(((cap + 1) * 3) / 5, n);
    }
    if (cap < third * 2) {
        return cap + umax((cap + 1) / 2, n);
    }
    return m;
}
inline SBuf* sbuf_init(SBuf* s, Alloc* a) {                // constructor of the split buffer (this lives in the frame)
    s->data = 0;
    s->size = 0;
    s->cap = 0;
    s->a = a;
    s->capref();
    s->capref();
    s->start = 0;
    return s;
}
inline void construct20(Alloc* a, const Elem& v, Elem* p) { new (p) Elem(v); }
inline void swapul(unsigned long& a, unsigned long& b) { unsigned long t = a; a = b; b = t; }
inline void swapl(long& a, long& b) { long t = a; a = b; b = t; }
inline void swapp(Elem*& a, Elem*& b) { Elem* t = a; a = b; b = t; }

// 0x803E91C4: vector<Elem>::insert(end, n, value) (fill insert at the end): the split buffer tmp gets the grown
// capacity (growth rule of fn_803E9848 inlined for extra = size + n - cap, storage from fn_803E9DAC), n copies of *value
// are constructed after the old elements, the old elements are copied backwards in front of them, then the storage is
// swapped in (size = 0 first) and the buffer is destroyed with fn_803E9CC8 (del = -1)
// NONMATCHING: 82.8% the original builds the split buffer through a this pointer kept in the frame and copies more temporaries
extern "C" void fn_803E91C4(Vec20* self, unsigned long n, Elem* value) {
    SBuf tmp(self->alloc());
    unsigned long extra = self->size + n - self->capacity();
    unsigned long newcap = grow20(self, extra);
    unsigned long total = self->size + n;
    Tag4 t2;
    Tag4 t1;
    Tag4 t0;
    t0.v = 0;
    t1.v = t0.v;
    t2.v = t1.v;
    fn_803E9DAC(&tmp, newcap, &t2.v);
    tmp.start = self->size;
    {
        unsigned long cnt = n;
        Elem* p = tmp.end();
        while (cnt != 0) {
            construct20(tmp.alloc(), *value, p);
            --cnt;
            ++p;
            tmp.size = tmp.size + 1;
        }
    }
    {
        Elem* last = self->end();
        Elem* first = self->begin();
        Elem* dst = tmp.data + tmp.start;
        while (first < last) {
            --last;
            --dst;
            construct20(tmp.alloc(), *last, dst);
            tmp.start = tmp.start - 1;
            tmp.size = tmp.size + 1;
        }
    }
    self->size = 0;
    swapul(*self->capref(), tmp.cap);
    swapp(self->data, tmp.data);
    swapl(self->size, tmp.size);
    fn_803E9CC8(&tmp, -1);
}


// 0x803E9848: MSL vector growth: new capacity for inserting n elements: length error when n > max_size - cap
// ("vector length error", fprintf + abort), else cap + max(n, growth) with growth 3(cap+1)/5 below max/3,
// (cap+1)/2 below 2*max/3, and max_size above that
// NONMATCHING: 95.4% the original binds the max_size temporary without a second copy and keeps the message pointer in a temp
extern "C" unsigned long fn_803E9848(Vec20* self, unsigned long n) {
    unsigned long m = max_c20(self->alloc());
    unsigned long cap = self->capacity();
    if (n > m - cap) {
        fprintf(__files + 0xa0, lbl_8049C570);
        abort();
    }
    unsigned long third = m / 3;
    if (cap < third) {
        return cap + umax(((cap + 1) * 3) / 5, n);
    }
    if (cap < third * 2) {
        return cap + umax((cap + 1) / 2, n);
    }
    return m;
}

// 0x803E9A08: allocate storage for n 0x14-byte elements (cap = n); length error when n > max_size
// NONMATCHING: 97.6% register numbers (the original keeps the max_size chain unnamed)
extern "C" void fn_803E9A08(Vec20* self, unsigned long n, unsigned char* flag) {
    unsigned long m;
    m = max20(self->alloc());
    if (n > m) {
        lenerr();
    }
    self->data = alloc20(self->alloc(), n);
    *self->capref() = n;
}

inline void dealloc8e(Alloc* a, E8* p) { lbl_8054DA1C(p); }
inline E8* ucopy8(E8* f, E8* l, E8* d) { for (; f < l; ++f, ++d) *d = *f; return d; }

// 0x803E9AC4: make room for count 8-byte entries at index `before` in the new block self->data: when `first` (the old
// block) is non-null its first `before` entries are copied to the start, its tail to after the gap, and the old block is
// freed through the delete hook; size += count; returns the address of the gap
// NONMATCHING: 93.5% the original keeps one more temporary level for the gap pointer
extern "C" E8* fn_803E9AC4(Vec8* self, E8* first, unsigned long before, unsigned long count, unsigned long oldcap) {
    E8* mid;
    if (first) {
        mid = ucopy8(first, first + before, self->begin());
        mid = mid + count;
        E8* end = first + self->size;
        ucopy8(first + before, end, mid);
        dealloc8e(self->alloc(), first);
    }
    self->size = self->size + count;
    return self->data + before;
}

// 0x803E9C0C: allocate storage for n 8-byte entries (cap = n); same as fn_803E9A08 for the object vector
// NONMATCHING: 97.6% register numbers
extern "C" void fn_803E9C0C(Vec8* self, unsigned long n, PodTag tag) {
    unsigned long m;
    m = max8(self->alloc());
    if (n > m) {
        lenerr();
    }
    self->data = alloc8(self->alloc(), n);
    *self->capref() = n;
}

inline void destroy1(Alloc* a, Elem* p) { (void)p; }                 // trivial element destructor
inline void dealloc(Alloc* a, Elem* p, const unsigned long& cap) { lbl_8054DA1C(p); }   // deallocate through the delete hook
inline void sbuf_free(SBuf* s) {
    long n = s->size;
    Tag4 t1;
    Tag4 t0;
    t0.v = 0;
    t1.v = t0.v;
    s->size = s->size - n;
    dealloc(s->alloc(), s->data, s->capacity());
}
inline SBuf* ident(SBuf* s) { return s; }

// 0x803E9CC8: destructor of the split buffer: destroy the elements backwards, size = 0, free the storage through the
// delete hook, and the scalar delete when del > 0 (the buffer is a stack object in the callers: del is -1 there)
// NONMATCHING: 98.4% register numbers
extern "C" void* fn_803E9CC8(SBuf* self, short del) {
    Elem* first;
    Elem* last;
    if (self) {
        first = self->data + self->start;
        last = first + self->size;
        while (last > first) {
            destroy1(self->alloc(), --last);
        }
        self->size = 0;
        if (self) {
            if (self->data) {
                sbuf_free(self);
            }
        }
        ident(self);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803E9DAC: allocate storage for n 0x14-byte elements of a split buffer (allocator reference at +0xc, cap at +8)
// NONMATCHING: 97.6% register numbers
extern "C" void fn_803E9DAC(SBuf* self, unsigned long n, unsigned char* flag) {
    unsigned long m;
    m = max20(self->alloc());
    if (n > m) {
        lenerr();
    }
    self->data = alloc20(self->alloc(), n);
    *self->capref() = n;
}

// ---- speed mode again (default profile): the next translation unit starts here
#pragma optimization_level reset

// 0x803E9E68: vtable pointer store
extern "C" void fn_803E9E68(void* self) {
    *(void**)self = (void*)lbl_8049C588;
}

// 0x803E9E78: scalar deleting destructor (no base): delete hook when del > 0
extern "C" void* fn_803E9E78(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
