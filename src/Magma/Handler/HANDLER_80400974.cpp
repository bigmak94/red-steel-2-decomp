// Magma "Handler" TU, packet D0740 (speed mode = default "magma" profile, no include).
// 0x80400974-0x804022EC: chunked pool objects (PoolNode = vptr, chunk vector, free-list chunks of 0x14 bytes),
// a global linked list of pools (lbl_8054EF18/1C, next at +0x18), a recursive level computation over
// Itf objects (fn_80401BD0), a recursive containment test (fn_8040132C) and the registration table
// (lbl_8054958C, lbl_8054DA20) with its key vector (lbl_8054EF24).

// The target saves 5+ registers with _savegpr/_restgpr (lmw off), the "magma" profile has lmw on.
#pragma use_lmw_stmw off
// The Magma build has no loop alignment padding (nop after the loop entry branch): function alignment 4.
#pragma function_align 4

struct MgmPtrVec { void** data; unsigned long count; unsigned long cap; };   // pointer array (data, count, capacity)

// virtual slot k is at byte offset 8 + 4k: v1 at 0xc, v2 at 0x10
struct Itf { virtual void v0(); virtual void* v1(); virtual void* v2(); };

// object reached through v1()/v2(): w0 first word, w4 = array of Itf*, w8, wc = output array, b10 = count,
// b11 / b12 / b13 / b14 = bytes (b12 = level value, b13 = flag, b14 = index)
struct Rec {
    unsigned long w0; Itf** w4; unsigned long w8; void** wc;
    unsigned char b10, b11, b12, b13, b14;
};

// one free-list chunk of pool elements (0x14 bytes)
struct Chunk {
    unsigned char* base; unsigned char* end; void** free; unsigned long used; unsigned long cap;
};

// pool object, linked through +0x18 (lbl_8054EF18 = head, lbl_8054EF1C = tail)
struct PoolNode {
    void* vt;                                      // +0
    MgmPtrVec* vec;                                // +4 chunk vector
    unsigned char dirty;                           // +8
    unsigned long grow;                            // +0xC: elements per new chunk (0 = fixed pool)
    unsigned long elem;                            // +0x10: element size
    unsigned long f14;                             // +0x14
    PoolNode* next;                                // +0x18
};

// inlined pieces of the pool code (the original keeps them as MSL-style inline members)
inline void chunk_init(Chunk* c, unsigned char* b, unsigned long esz, unsigned long n) {
    c->base = b;
    c->end = b + n * esz;
    c->free = (void**)c->base;
    c->used = 0;
    c->cap = n;
}
extern "C" void fn_803A0C0C(MgmPtrVec* a, void** item, unsigned char* flag);   // push with growth
// push_back(const T&): the argument lives in a stack slot (its address goes to the growth function)
inline void vpush(MgmPtrVec* v, Chunk* const& x) {
    if (v->count < v->cap) {
        v->count++;
        unsigned long i = v->count - 1;
        v->data[i] = (void*)x;
    } else {
        unsigned char flag = 0;
        fn_803A0C0C(v, (void**)&x, &flag);
    }
}

// key vector: entries of 8 bytes (key, flag)
struct KeyEnt { unsigned long key; unsigned char flag; };
struct KeyVec { KeyEnt* data; unsigned long count; unsigned long cap; };

// reverse iterator over a MgmPtrVec (MSL-style): It = {e (dereference slot, never initialised by end()/begin()), c (cursor)};
// RIt(It) copies its argument member-wise (the original keeps every intermediate copy on the stack frame)
struct It { void** e; void** c; };
inline It vend(MgmPtrVec* v) { It r; r.c = v->data + v->count; return r; }
inline It vbegin(MgmPtrVec* v) { It r; r.c = v->data; return r; }
struct RIt { It cur; RIt(It x) { cur = x; } };
inline RIt rbeginV(MgmPtrVec* v) { return RIt(vend(v)); }
inline RIt rendV(MgmPtrVec* v) { return RIt(vbegin(v)); }

extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma operator new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                  // Magma operator delete hook
extern unsigned char lbl_8054DA20;                   // count of the registration table
extern unsigned char lbl_8054DA21;                   // default flag byte of key entries
extern Itf* lbl_8054958C[];                          // registration table
extern char lbl_80549568[];                          // table of 0x? bytes (only its address is used)
extern void* lbl_805512F8;                           // "primary" registration value
extern unsigned char lbl_8054EF28;                   // table initialised flag
extern KeyVec* lbl_8054EF24;                         // key vector (12 bytes)
extern PoolNode* lbl_8054EF18;                       // pool list head
extern PoolNode* lbl_8054EF1C;                       // pool list tail
extern char lbl_8049E570[];                          // vtable of PoolNode

extern "C" {
void* fn_803A0DE0(MgmPtrVec* self, short del);       // MgmPtrVec destructor (frees storage)
void** fn_803A0C58(MgmPtrVec* a, void** pos, unsigned char* flag);  // erase at pos
void fn_802A5A10(void* p);                           // operator delete
void fn_8040091C(PoolNode* n);
void fn_8040125C();
void fn_8040277C(KeyVec* kv, KeyEnt* item, unsigned char* flag);
void fn_80404504(unsigned long* out, unsigned long v);
void fn_80402030(void* self);
}

// erase(pos): the zero flag byte is created after the arguments are evaluated (inlined member)
inline void** verase(MgmPtrVec* v, void** pos) {
    unsigned char flag = 0;
    return fn_803A0C58(v, pos, &flag);
}

// 0x80400974: releases the chunk vector of a pool
extern "C" __declspec(noinline) void fn_80400974(PoolNode* self) {
    MgmPtrVec* v = self->vec;
    if (v) {
        if (v) if (v) if (v) if (v) fn_803A0DE0(v, 0);
        if (v) lbl_8054DA1C(v);
    }
    self->vec = 0;
}

// appends a chunk of n elements (n * elem bytes), threads its free list and pushes it (inlined into fn_80400B98)
inline void pool_addchunk(PoolNode* self, unsigned long n) {
    if (n == 0) return;
    unsigned char* base = (unsigned char*)lbl_8054DA18(self->elem * n, 0);
    Chunk* c = (Chunk*)lbl_8054DA18(0x14, 0);
    if (c) chunk_init(c, base, self->elem, n);
    Chunk* cc = c;
    vpush(self->vec, cc);
    unsigned long stride;
    unsigned char* nxt;
    unsigned long k = n - 1;
    unsigned char* p = base;
    stride = self->elem & ~3UL;
    nxt = base + stride;
    for (; k != 0; k--) {
        *(unsigned char**)p = nxt;
        nxt += stride;
        p += stride;
    }
    *(void**)p = 0;
    self->dirty = 1;
}

// takes the first free element of chunk c
inline void* chunk_take(Chunk* c) {
    c->used++;
    void** r = c->free;
    c->free = (void**)*r;
    return r;
}

// 0x804009EC: appends a chunk of n elements
extern "C" void fn_804009EC(PoolNode* self, unsigned long n, unsigned long extra) {
    if (n == 0) return;
    unsigned char* base = (unsigned char*)lbl_8054DA18(self->elem * n, 0);
    Chunk* c = (Chunk*)lbl_8054DA18(0x14, 0);
    if (c) chunk_init(c, base, self->elem, n);
    Chunk* cc = c;
    vpush(self->vec, cc);
    unsigned char* nxt;
    unsigned long stride;
    unsigned long k = n - 1;
    unsigned char* p = base;
    stride = self->elem & ~3UL;
    nxt = base + stride;
    for (; k != 0; k--) {
        *(unsigned char**)p = nxt;
        nxt += stride;
        p += stride;
    }
    *(void**)p = 0;
    self->dirty = 1;
}

// 0x80400B98: takes one element from the pool (fixed pool: the last chunk; growing pool: the last chunk with a free
// element, else a new chunk of grow elements)
extern "C" void* fn_80400B98(PoolNode* self) {
    if (self->grow == 0) {
        MgmPtrVec* v = self->vec;
        unsigned long i = v->count - 1;
        Chunk* c = (Chunk*)v->data[i];
        return chunk_take(c);
    }
    RIt it = rbeginV(self->vec);
    RIt* ip = &it;
    while (it.cur.c != rendV(self->vec).cur.c) {
        ip->cur.e = ip->cur.c - 1;
        Chunk* c = (Chunk*)*ip->cur.e;
        if (c->free != 0) return chunk_take(c);
        ip->cur.c = ip->cur.c - 1;
    }
    pool_addchunk(self, self->grow);
    MgmPtrVec* v = self->vec;
    unsigned long i = v->count - 1;
    Chunk* c = (Chunk*)v->data[i];
    return chunk_take(c);
}

// 0x80400E64: returns element p to the chunk that owns it (deletes an empty chunk of a fixed pool)
extern "C" void fn_80400E64(PoolNode* self, void* p) {
    if (p == 0) return;
    RIt it = rbeginV(self->vec);
    RIt* ip = &it;
    while (it.cur.c != rendV(self->vec).cur.c) {
        ip->cur.e = ip->cur.c - 1;
        Chunk* c = (Chunk*)*ip->cur.e;
        if ((unsigned char*)p >= c->base && (unsigned char*)p < c->end) {
            c->used--;
            *(void**)p = c->free;
            c->free = (void**)p;
            if (self->grow == 0 && c->used == 0) {
                if (c->base) lbl_8054DA1C(c->base);
                if (c) lbl_8054DA1C(c);
                ip->cur.c = ip->cur.c - 1;
                verase(self->vec, ip->cur.c);
            }
            return;
        }
        ip->cur.c = ip->cur.c - 1;
    }
}

// 0x80400FC8: 1 if p lies inside one of the chunks of the pool, else 0
extern "C" long fn_80400FC8(PoolNode* self, void* p) {
    RIt it = rbeginV(self->vec);
    RIt* ip = &it;
    while (it.cur.c != rendV(self->vec).cur.c) {
        ip->cur.e = ip->cur.c - 1;
        Chunk* c = (Chunk*)*ip->cur.e;
        if ((unsigned char*)p >= c->base && (unsigned char*)p < c->end) return 1;
        ip->cur.c = ip->cur.c - 1;
    }
    return 0;
}

// 0x80401088: deletes the chunks of the pool that have no element in use
extern "C" __declspec(noinline) void fn_80401088(PoolNode* self) {
    void** cur = self->vec->data;
    while (cur != self->vec->data + self->vec->count) {
        Chunk* c = (Chunk*)*cur;
        if (c->used == 0) {
            if (c->base) lbl_8054DA1C(c->base);
            if (c) lbl_8054DA1C(c);
            cur = verase(self->vec, cur);
        } else {
            cur++;
        }
    }
}

// 0x80401154: appends a node to the global pool list
extern "C" void fn_80401154(PoolNode* n) {
    if (lbl_8054EF18 == 0) {
        lbl_8054EF1C = n;
        lbl_8054EF18 = n;
    } else {
        lbl_8054EF1C->next = n;
        lbl_8054EF1C = n;
    }
}

// 0x8040117C: fn_80401088 on every pool of the list
extern "C" void fn_8040117C() {
    for (PoolNode* n = lbl_8054EF18; n != 0; n = n->next) fn_80401088(n);
}

// 0x804011BC: fn_8040091C on every pool, then fn_8040125C
extern "C" void fn_804011BC() {
    for (PoolNode* n = lbl_8054EF18; n != 0; n = n->next) fn_8040091C(n);
    fn_8040125C();
}

// 0x80401200: fn_80401088 on every pool, then fn_80400974 on every pool
extern "C" void fn_80401200() {
    for (PoolNode* n = lbl_8054EF18; n != 0; n = n->next) fn_80401088(n);
    for (PoolNode* n = lbl_8054EF18; n != 0; n = n->next) fn_80400974(n);
}

// 0x8040125C: grows every pool of the list that asks for it
extern "C" void fn_8040125C() {
    for (PoolNode* n = lbl_8054EF18; n != 0; n = n->next) {
        if (n->grow != 0) fn_804009EC(n, n->grow, n->f14);
    }
}

// 0x804012AC: constructor of the pool class (vptr, then registration)
extern "C" void* fn_804012AC(void* self) {
    *(void**)self = lbl_8049E570;
    fn_80402030(self);
    return self;
}

// 0x804012E8: base destructor (deletes self when del > 0)
extern "C" void* fn_804012E8(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80401B00: resolves every entry of the object through its virtual v2() and links it to self
extern "C" void fn_80401B00(Itf* self) {
    Rec* n = (Rec*)self->v2();
    if (n->b12 == 0) {
        void** slot = (void**)n->w4;
        void** out = n->wc;
        void* arg = n;
        unsigned long cnt = n->b10;
        while (cnt-- != 0) {
            void* (*fp)(void*) = (void* (*)(void*))*slot;
            *slot = fp(arg);
            Rec* e2 = (Rec*)((Itf*)*slot)->v2();
            if (e2->w8 != 0) *out = (void*)e2->w8;
            e2->w8 = (unsigned long)self;
            e2->b11++;
            slot++;
            out++;
            arg = e2;
        }
    }
}

// 0x80401BC4: address of the Magma table lbl_80549568
extern "C" void* fn_80401BC4() { return lbl_80549568; }

// 0x80402010: the table count
extern "C" unsigned char fn_80402010() { return lbl_8054DA20; }

// 0x80402018: table entry i
extern "C" Itf* fn_80402018(unsigned char i) { return lbl_8054958C[i]; }

// 0x80402030: registers p in the table (no duplicates; p == lbl_805512F8 goes to slot 0)
extern "C" void fn_80402030(void* p) {
    unsigned char* cnt = &lbl_8054DA20;
    void** tbl = (void**)lbl_8054958C;
    unsigned char i;
    for (i = 0; i < lbl_8054DA20; i++) {
        if (tbl[i] == p) return;
    }
    if (p == lbl_805512F8) {
        tbl[0] = p;
    } else {
        tbl[*cnt] = p;
        (*cnt)++;
    }
}

// 0x80401BD0: level of the object: 1 + max level of its children (memoised at +0x12). The compiler inlines the
// recursion 8 levels deep (the ninth level is a real call).
extern "C" unsigned long fn_80401BD0(Itf* self) {
    Rec* n = (Rec*)self->v2();
    if (n->b12 != 0) return n->b12;
    Itf** p = n->w4;
    unsigned long cnt = n->b10;
    unsigned long mx = 1;
    while (cnt-- != 0) {
        unsigned long m = fn_80401BD0(*p);
        if (m >= mx) mx = m + 1;
        p++;
    }
    n->b12 = mx;
    return mx;
}

// 0x803E2954 (defined in another TU as an inline function): level byte of the record behind p->v1()
extern "C" inline unsigned char fn_803E2954(Itf* p) { return ((Rec*)p->v1())->b12; }

// 0x8040132C: containment test: other is self itself, or (when its level does not exceed self's) is contained in
// one of the children of self. The compiler inlines the recursion 8 levels deep.
extern "C" long fn_8040132C(Itf* self, Itf* other) {
    if (other->v1() == self->v1()) return 1;
    if (fn_803E2954(other) > ((Rec*)self->v1())->b12) return 0;
    Itf** p = ((Rec*)self->v1())->w4;
    unsigned long cnt = ((Rec*)self->v1())->b10;
    while (cnt-- != 0) {
        if (fn_8040132C(*p, other)) return 1;
        p++;
    }
    return 0;
}

// find(first, last, key): linear search, returns last when absent (inlined)
inline KeyEnt* kfind(KeyEnt* first, KeyEnt* last, unsigned long key) {
    for (; first != last; first++) {
        if (key == first->key) return first;
    }
    return last;
}

// 0x80402098: fills the registration table (first call), creates the key vector and assigns the table indices
extern "C" void fn_80402098() {
    unsigned char n = lbl_8054DA20;
    Itf** tbl = lbl_8054958C;
    if (lbl_8054EF28 == 0) {
        unsigned char idx;
        unsigned long i;
        for (i = 0; (unsigned char)i < n; i++) {
            idx = i;
            Rec* x = (Rec*)tbl[idx]->v2();
            x->b14 = idx;
        }
        for (unsigned char i = 0; i < n; i++) fn_80401B00(tbl[i]);
        for (unsigned char i = 0; i < n; i++) fn_80401BD0(tbl[i]);
    }
    lbl_8054EF28 = 1;
    KeyVec* kv = (KeyVec*)lbl_8054DA18(12, 0);
    if (kv) {
        kv->data = 0;
        kv->count = 0;
        kv->cap = 0;
    }
    lbl_8054EF24 = kv;
    for (unsigned char i = 1; i < n; i++) {
        Itf* x = tbl[i];
        if (((Rec*)x->v1())->b13 != 0) continue;
        if (((Rec*)x->v1())->w0 == 0) continue;
        unsigned long key;
        unsigned long w = ((Rec*)x->v1())->w0;
        fn_80404504(&key, w);
        unsigned long k;
        KeyEnt* end;
        KeyVec* v;
        KeyEnt* e;
        k = key;
        v = lbl_8054EF24;
        e = v->data;
        end = e + v->count;
        e = kfind(e, end, k);
        unsigned char* fp;
        if (e != end) {
            fp = &e->flag;
        } else {
            KeyEnt tmp;
            tmp.key = k;
            tmp.flag = lbl_8054DA21;
            if (v->count < v->cap) {
                v->count++;
                unsigned long j = v->count - 1;
                v->data[j] = tmp;
            } else {
                unsigned char z = 0;
                fn_8040277C(v, &tmp, &z);
            }
            fp = &v->data[v->count - 1].flag;
        }
        *fp = i;
    }
}
