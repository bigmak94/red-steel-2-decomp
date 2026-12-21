// The target saves 5+ registers with _savegpr (lmw off), like ACTION_8039FF94.cpp; drop the pragma if the profile changes.
#pragma use_lmw_stmw off
// Magma widget TU (packet D0681), 0x803D3704-0x803D4334, speed mode (default "magma" profile, no mode include).
// A fixed table of 8 entries (0x3C bytes each, at +0x5C of the owner) with per-entry ids and keys, a pointer-vector
// walk with a pointer-to-member callback, a 16-byte slot vector (key + pointer vector) with push_back and copy,
// and the destructor/constructor helpers of those vectors.

// a one-byte key object (class types get a 4-byte stack slot)
struct K { unsigned char b; };
struct Al { unsigned char b; };      // empty allocator object (passed by value: the callee gets a pointer to a copy)
struct P { short x, y; P(short a, short b) { x = a; y = b; } };

// pointer vector: {begin, count, capacity}
struct PtrVec { void** data; long count; long cap; };

// 0x3C-byte entry of the owner's 8-entry table (+0x5C)
struct Entry {
    unsigned char id;                    // +0x00 (0xFF = any)
    unsigned char p1[3];
    unsigned long w04;                   // +0x04 key compared with the caller's key
    unsigned long w08;                   // +0x08
    unsigned long w0C;                   // +0x0C
    unsigned short h10;                  // +0x10
    unsigned char b12;                   // +0x12
    unsigned char p13;
    unsigned long w14;                   // +0x14
    unsigned long w18;                   // +0x18 (1 after init)
    unsigned long w1C;                   // +0x1C
    unsigned long w20;                   // +0x20
    unsigned long w24;                   // +0x24
    unsigned short h28;                  // +0x28
    unsigned short h2A;                  // +0x2A
    unsigned char b2C;                   // +0x2C (0xFF after init)
    unsigned char p2D[3];
    unsigned long w30;                   // +0x30
    unsigned char b34, b35, b36, b37, b38, b39;
    unsigned char p3A[2];
};

// owner: vector pointer at +0x50, 8 entries at +0x5C, a sub-object at +0x23C
struct Owner {
    char pad0[0x50];
    PtrVec* list;                        // +0x50
    char pad54[0x5C - 0x54];
    Entry entries[8];                    // +0x5C
};

// 16-byte element of a PtrVec16 vector: key byte, then a pointer vector at +4
struct Slot16 { unsigned char key; unsigned char p1[3]; PtrVec v; };
struct Slot16Vec { Slot16* data; long count; long cap; };

// virtual interface used by the calls of this TU (slot n = offset 8 + 4n)
struct Vt {
    virtual void v0();
    virtual void* v1(long);              // slot 0x0C
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void* v9();                  // slot 0x2C
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual long v24();                  // slot 0x68
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual long v41(void*, long, long, long);   // slot 0xAC
};

// a flag-carrying object: vtable, then a byte at +0x0C
struct Ctl : Vt { char pad4[8]; unsigned char flagC; };

extern long lbl_805512C0;
extern long lbl_80551190;
extern Vt* lbl_8054EB10;

extern "C" {
long fn_803C9DA0(void* self, void* x);
void fn_803A0DE0(void* self, long del);                  // base destructor (5-level chain inlined by the callers)
void fn_802A5A10(void* p);                               // operator delete
void fn_803A1278(void* v, long n, unsigned char* al);
unsigned long fn_803A11A0(void* v, unsigned long n);
void fn_803CC0E8(void* v, long n, long extra);
void* memmove(void* dst, const void* src, unsigned long n);
void fn_803D14E4(void* p);
void fn_803D14F0(void* p);
void fn_803D6810(void* list, void* src, unsigned char* al);
void fn_803D6AB4(void* sub, long v);
void fn_803D6A10(void* p, long del);
void* fn_803D5B5C(void* self);
unsigned long fn_803DC734(void* p);
long fn_803E812C(void* mgr, K* key);
long fn_803D49D8(void* owner, K* key);
void fn_803D5D88(void* owner, P pt, K* key, long z);
void fn_803D5FE8(void* owner, K* key, long a, long b);
long fn_803D7C98(void* v, K* key);
void fn_803D6BE4(void* it);
long fn_803D6BF4(void* it);
long fn_803D6C0C(void* it);
void fn_803D6C4C(void* it, long v);
void fn_803D3944(Owner* self, long key);
void* fn_803D3DC4(void* dst, void* src);
void fn_803D3EFC(void* list, void* src);
void fn_803D3E70(struct Slot16Vec* list, void* src);
void fn_803D3F28(void* cap, void* dst, void* src);
void* fn_803D3F7C(void* dst, void* src);
void fn_803D3FDC(void* v, void** b, void** e, const Al& al);
void fn_803D4084(void* dst, void* src);
void* fn_803D4090(void* v);
void* fn_803D40A4(void* v);
void* fn_803D40AC(void* v);
long fn_803D4334(void* owner, void* a, long n, void* out);
void fn_803D45D0(void* owner, void* out);
unsigned long fn_803E8188(long mgr);
void fn_803A0C0C(void* v, void* item, unsigned char* al);
}

// 0x803D3704: walks the owner's pointer vector from the end (MSL reverse_iterator: {deref_tmp, current}) and, for each
// element that yields an object through virtual slot 1, calls a pointer-to-member on it (stops when it returns nonzero)
// NONMATCHING: 98.2% stack slot order of the iterator and its by-value temporaries (the original keeps the loop iterator
// below the copies of rbegin()/rend()) and one reload of the iterator at the loop top; loop logic verified instruction by instruction
struct ElemBase2 { int pad; };
struct Elem { virtual void v0(); virtual void* v1(long); virtual long pm(long, long); };
struct ElemMI : Elem, ElemBase2 { };
typedef long (ElemMI::*ElemFn)(long, long);
struct RIt { void** e; void** cur; };
static inline RIt rit_mk(void** c) { RIt r; r.cur = c; return r; }
static inline RIt rb(PtrVec* v) { return rit_mk(v->data + v->count); }
static inline RIt re(PtrVec* v) { return rit_mk(v->data); }
static inline bool rit_ne(const RIt& a, const RIt& b) { return a.cur != b.cur; }
static inline Elem* rit_get(Elem* o, long key) { return o ? (Elem*)o->v1(key) : 0; }
extern "C" void fn_803D3704(Owner* self, ElemFn pmf0, long a, long b) {
    ElemFn pmf = pmf0;
    PtrVec* v = self->list;
    if (v) {
        RIt itv[1];                          // array: keeps the iterator in memory like the original
        RIt& it = itv[0];
        it = rb(v);
        long key = lbl_805512C0;
        while (rit_ne(it, re(v))) {
            it.e = it.cur - 1;
            void* obj = rit_get(*(Elem**)it.e, key);
            if (obj && (((ElemMI*)obj)->*pmf)(a, b)) break;
            it.cur = it.cur - 1;
        }
    }
}

// 0x803D3820: flag at +0x0C and a virtual test (slot 0x68)
extern "C" long fn_803D3820(Ctl* self) {
    long r = 0;
    if (self->flagC && self->v24()) r = 1;
    return r;
}

// 0x803D3874: a temporary, tested
extern "C" long fn_803D3874(long a) {
    unsigned long it[2];
    fn_803D6C4C(it, a);
    return fn_803D6C0C(it) == 0;
}

// 0x803D38AC: sets the sub-object and runs the entry update for the key
extern "C" long fn_803D38AC(Owner* self, Vt* p) {
    if (fn_803C9DA0(self, p) != 0) {
        p = p ? (Vt*)p->v1(lbl_80551190) : 0;
        if (p) {
            fn_803D6AB4((char*)self + 0x23C, (long)p);
            fn_803D3944(self, (long)p);
        }
        return 1;
    }
    return 0;
}

// 0x803D3944: updates the entries that match the key
extern "C" void fn_803D3944(Owner* self, long key) {
    void* r30 = fn_803D5B5C(self);
    void* r29 = lbl_8054EB10->v9();
    for (unsigned long i = 0; i < 8; i++) {
        K k;
        k.b = (unsigned char)i;
        if (fn_803E812C(r29, &k)) {
            Entry* e = &self->entries[i];
            if (e->w04 == (unsigned long)key) {
                K id;
                id.b = e->id;
                if (fn_803D49D8(self, &id) == 0) {
                    K id2;
                    id2.b = e->id;
                    fn_803D49D8(r30, &id2);
                }
            }
            if (e->w1C == (unsigned long)key) {
                K kk;
                kk.b = e->id;
                fn_803D5D88(r30, P(-0x8000, -0x8000), &kk, 0);
            }
            if (e->w08 == (unsigned long)key || e->w20 == (unsigned long)key) {
                K kk2;
                kk2.b = e->id;
                fn_803D5FE8(self, &kk2, e->w08 == (unsigned long)key, e->w20 == (unsigned long)key);
            }
        }
    }
}

// 0x803D3A90: finds the entry whose id matches the key (0xFF = any entry whose w04 object is set and has 0xFF in its
// top byte, fn_803DC734(w04) >> 24); returns the object
static inline bool entryIsOn(Entry* e) { return e->w04 && (fn_803DC734((void*)e->w04) >> 24) == 0xFF; }
extern "C" unsigned long fn_803D3A90(Owner* self, K* key) {
    void* r29 = lbl_8054EB10->v9();
    for (unsigned long i = 0; i < 8; i++) {
        K k;
        k.b = (unsigned char)i;
        if (fn_803E812C(r29, &k)) {
            Entry* e = &self->entries[i];
            if (key->b == 0xFF) {
                if (entryIsOn(e)) return e->w04;
            } else if (e->id == key->b) {
                return e->w04;
            }
        }
    }
    return 0;
}

// 0x803D3B68: initialises one entry
extern "C" void fn_803D3B68(Entry* e) {
    e->id = 0xFF;
    e->w04 = 0;
    e->w08 = 0;
    e->w0C = 0;
    e->h10 = 0;
    e->b12 = 0xFF;
    e->w14 = 0;
    e->w18 = 1;
    e->w1C = 0;
    e->w20 = 0;
    e->w24 = 0;
    e->h28 = 0;
    e->h2A = 0;
    e->b2C = 0xFF;
    e->w30 = 0;
    e->b34 = 0; e->b35 = 0; e->b36 = 0; e->b37 = 0; e->b38 = 0; e->b39 = 0;
}

// 0x803D3BCC: first item of the list-like object whose key matches (returns its value)
extern "C" long fn_803D3BCC(long arg0, K* key) {
    unsigned long it[2];
    fn_803D6C4C(it, arg0);
    while (fn_803D6C0C(it) == 0) {
        long v = fn_803D6BF4(it);
        K k;
        k.b = key->b;
        if (fn_803D7C98((void*)v, &k) != 0) return v;
        fn_803D6BE4(it);
    }
    return 0;
}

// 0x803D3C58: the w04 of entry[idx]
extern "C" unsigned long fn_803D3C58(Owner* self, unsigned char* idx) {
    return self->entries[*idx].w04;
}

// slot-vector element: 0x10 bytes, key byte + pointer vector at +4
// 0x803D3C6C: appends an element to the 16-byte slot vector and calls a virtual on the source
extern "C" long fn_803D3C6C(void* unused, Slot16Vec* list, unsigned char* key, Vt** src, long a, long b) {
    Slot16 sp;
    fn_803D14E4(&sp);
    fn_803D14F0(&sp.v);
    fn_803D3E70(list, &sp);
    {
        void* p = &sp.v;
        if (p) { if (p) { if (p) { if (p) { if (p) {
            fn_803A0DE0(p, 0);
        } } } } }
    }
    Slot16* e = &list->data[list->count - 1];
    e->key = *key;
    fn_803D3DC4(&e->v, &((Slot16*)src)->v);
    Vt* obj = **(Vt***)((char*)src + 4);
    if (obj) return obj->v41(e, 1, a, b);
    return 0;
}

// 0x803D3D4C: deleting destructor of an object with a PtrVec-like member at +4
extern "C" void* fn_803D3D4C(void* self, short del) {
    if (self) {
        void* p = (char*)self + 4;
        if (p) { if (p) { if (p) { if (p) { if (p) {
            fn_803A0DE0(p, 0);
        } } } } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803D3DC4: assigns a pointer vector (copy): grows through fn_803A11A0 (new capacity) / fn_803CC0E8, then moves
// the source elements with memmove (the count is recomputed from the byte difference, not shared with n)
extern "C" void* fn_803D3DC4(void* dst, void* src) {
    PtrVec* d = (PtrVec*)dst;
    PtrVec* x = (PtrVec*)src;
    if (d != x) {
        long n;
        void** last;
        void** first;
        first = x->data;
        last = first + x->count;
        n = last - first;
        if ((unsigned long)n > (unsigned long)d->cap) {
            fn_803CC0E8(d, n, fn_803A11A0(d, n - d->cap));
        }
        memmove(d->data, first, ((char*)last - (char*)first) / 4 * 4);
        d->count = n;
    }
    return dst;
}

// 0x803D3E70: appends a copy of src to the slot vector list (in place when count < capacity, else the slow path)
extern "C" void fn_803D3E70(Slot16Vec* list, void* src) {
    if ((unsigned long)list->count < *(unsigned long*)fn_803D40AC(list)) {
        Slot16* dst = (Slot16*)fn_803D4090(list);
        fn_803D3F28(fn_803D40A4(list), dst, src);
        list->count = list->count + 1;
        return;
    }
    fn_803D3EFC(list, src);
}

// 0x803D3EFC: slow path of the append (reallocation inside fn_803D6810)
extern "C" void fn_803D3EFC(void* list, void* src) {
    unsigned char al = 0;
    fn_803D6810(list, src, &al);
}

// 0x803D3F28: copy-constructs a slot element at dst from src (the first argument, the capacity word address
// returned by fn_803D40A4, is only passed through: the original never reads it)
extern "C" void fn_803D3F28(void* cap, void* dst, void* src) {
    if (dst) {
        fn_803D4084(dst, src);
        fn_803D3F7C((char*)dst + 4, (char*)src + 4);
    }
}

// 0x803D3F7C: copy-constructs a pointer vector (dst is empty, then receives src); the allocator object
// (an empty class, one uninitialised byte) is passed by value: the callee gets the address of a copy
extern "C" void* fn_803D3F7C(void* dst, void* src) {
    PtrVec* d = (PtrVec*)dst;
    PtrVec* s = (PtrVec*)src;
    d->data = 0;
    d->count = 0;
    d->cap = 0;
    Al al;
    fn_803D3FDC(d, s->data, s->data + s->count, Al(al));
    return dst;
}

// 0x803D3FDC: copies the range [first, last) into the pointer vector v after growing it (fn_803A1278); the
// allocator argument is not read. The byte difference is shared by the count update, the element count passed
// to the grow call and the memmove size are separate pointer differences (MSL __init / __construct_at_end)
static inline long ptrdist(void** const& first, void** const& last) { return last - first; }
extern "C" void fn_803D3FDC(void* vv, void** first, void** last, const Al& al) {
    PtrVec* v = (PtrVec*)vv;
    long bytes = (char*)last - (char*)first;
    long n = last - first;
    if (n != 0) {
        unsigned char al2 = 0;
        fn_803A1278(v, n, &al2);
        memmove(v->data + v->count, first, ptrdist(first, last) * 4);
        v->count += bytes / 4;
    }
}

// 0x803D4084: copies one byte (the key of a slot element)
extern "C" void fn_803D4084(void* dst, void* src) {
    *(unsigned char*)dst = *(unsigned char*)src;
}

// 0x803D4090: end pointer (data + count * 16) of a slot vector
extern "C" void* fn_803D4090(void* v) {
    Slot16Vec* s = (Slot16Vec*)v;
    return (char*)s->data + s->count * 0x10;
}

// 0x803D40A4 / 0x803D40AC: address of a vector's capacity word
extern "C" void* fn_803D40A4(void* v) { return (char*)v + 8; }
extern "C" void* fn_803D40AC(void* v) { return (char*)v + 8; }

// 0x803D40B4: probes the owner for a 4-byte pointer triple, then applies it; the second argument is only passed through
// (r4 is not written by this function)
extern "C" long fn_803D40B4(void* owner, void* arg1) {
    void* sp8[3] = { 0, 0, 0 };
    if (fn_803D4334(owner, arg1, 4, sp8) == 0) {
        void* p = sp8;
        if (p) { if (p) fn_803D6A10(p, 0); }
        return 0;
    }
    fn_803D45D0(owner, sp8);
    {
        void* p = sp8;
        if (p) { if (p) fn_803D6A10(p, 0); }
    }
    return 1;
}

static inline void setAt(PtrVec* v, unsigned long i, void* x) { v->data[i] = x; }
static inline void* getAt(PtrVec* v, unsigned long i) { return v->data[i]; }
// 0x803D4148: walks the eight keys (key 0xFF = every key whose bit is set in the manager mask) and appends the
// value to the slot vector of a temporary; the matching pass runs fn_803D4334/fn_803D45D0 on it
extern "C" long fn_803D4148(void* owner, K* key, void* arg2) {
    if (key->b == 0xFF) {
        void* r29 = lbl_8054EB10->v9();
        for (unsigned long k = 0; k < 8; k++) {
            unsigned long m = fn_803E8188((long)r29) >> 24; if (m & (1 << (unsigned char)k)) {
                K byte;
                byte.b = (unsigned char)k;
                fn_803D4148(owner, &byte, arg2);
            }
        }
    } else {
        K spC;
        spC = *key;
        arg2 = fn_803D7C98(arg2, &spC) ? arg2 : 0;
        void* sp14 = arg2;
        Slot16 sp28;
        fn_803D14E4(&sp28);
        fn_803D14F0(&sp28.v);
        sp28.key = key->b;
        if ((unsigned long)sp28.v.count < (unsigned long)sp28.v.cap) {
            sp28.v.count = sp28.v.count + 1;
            setAt(&sp28.v, sp28.v.count - 1, sp14);
        } else {
            unsigned char al = 0;
            fn_803A0C0C(&sp28.v, &sp14, &al);
        }
        void* out[3] = { 0, 0, 0 };
        if (fn_803D4334(owner, &sp28, 4, out) == 0) {
            {
                void* po = out;
                if (po) { if (po) fn_803D6A10(po, 0); }
            }
            {
                void* pv = &sp28.v;
                if (pv) { if (pv) { if (pv) { if (pv) { if (pv) {
                    fn_803A0DE0(pv, 0);
                } } } } }
            }
            return 0;
        }
        fn_803D45D0(owner, out);
        {
            void* po = out;
            if (po) { if (po) fn_803D6A10(po, 0); }
        }
        {
            void* pv = &sp28.v;
            if (pv) { if (pv) { if (pv) { if (pv) { if (pv) {
                fn_803A0DE0(pv, 0);
            } } } } }
        }
    }
    return 1;
}
