// Magma "Handler" TU, packet D0740 (speed mode = default "magma" profile, no include).
// 0x80400974-0x804022EC: chunked pool objects (PoolNode = vptr, chunk vector, free-list chunks of 0x14 bytes),
// a global linked list of pools (lbl_8054EF18/1C, next at +0x18), a recursive level computation over
// Itf objects (fn_80401BD0), a recursive containment test (fn_8040132C) and the registration table
// (lbl_8054958C, lbl_8054DA20) with its key vector (lbl_8054EF24).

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

// key vector: entries of 8 bytes (key, flag)
struct KeyEnt { unsigned long key; unsigned char flag; unsigned char pad[3]; };
struct KeyVec { KeyEnt* data; unsigned long count; unsigned long cap; };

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
void fn_803A0C0C(MgmPtrVec* a, void** item, unsigned char* flag);   // push with growth
void** fn_803A0C58(MgmPtrVec* a, void** pos, unsigned char* flag);  // erase at pos
void fn_802A5A10(void* p);                           // operator delete
void fn_8040091C(PoolNode* n);
void fn_8040125C();
void fn_8040277C(void* kv, unsigned long* key, unsigned char* flag);
void fn_80404504(unsigned long* out, unsigned long v);
void fn_80402030(void* self);
}

// 0x80400974: releases the chunk vector of a pool
#pragma dont_inline on
extern "C" void fn_80400974(PoolNode* self) {
    MgmPtrVec* v = self->vec;
    if (v) {
        if (v) if (v) if (v) if (v) fn_803A0DE0(v, 0);
        if (v) lbl_8054DA1C(v);
    }
    self->vec = 0;
}
#pragma dont_inline off

// NONMATCHING: 86% register allocation and the order of the chunk field stores
// 0x804009EC: appends a chunk of n elements (n * elem bytes), threads its free list and pushes it
extern "C" void fn_804009EC(PoolNode* self, unsigned long n, unsigned long extra) {
    if (n == 0) return;
    unsigned char* base = (unsigned char*)lbl_8054DA18(self->elem * n, 0);
    Chunk* c = (Chunk*)lbl_8054DA18(0x14, 0);
    if (c) {
        c->base = base;
        c->end = base + n * self->elem;
        c->free = (void**)c->base;
        c->used = 0;
        c->cap = n;
    }
    if (self->vec->count < self->vec->cap) {
        self->vec->count++;
        self->vec->data[self->vec->count - 1] = (void*)c;
    } else {
        unsigned char flag = 0;
        Chunk* cc = c;
        fn_803A0C0C(self->vec, (void**)&cc, &flag);
    }
    unsigned long stride = self->elem & ~3UL;
    unsigned char* p = base;
    unsigned char* nxt = base + stride;
    for (unsigned long k = n - 1; k != 0; k--) {
        *(unsigned char**)p = nxt;
        p += stride;
        nxt += stride;
    }
    *(void**)p = 0;
    self->dirty = 1;
}

// NONMATCHING: 65% the grow path is an inlined copy of fn_804009EC with different scheduling
// 0x80400B98: takes one element from the pool (search the chunks when grow != 0, else the last chunk)
extern "C" void fn_80400B98(PoolNode* self) {
    if (self->grow != 0) {
        MgmPtrVec* v = self->vec;
        void** cur = v->data + v->count;
        while (cur != v->data) {
            cur--;
            Chunk* c = (Chunk*)*cur;
            if (c->free != 0) {
                c->used++;
                c->free = (void**)*c->free;
                return;
            }
        }
        unsigned long n = self->grow;
        unsigned long esz = self->elem;
        unsigned char* base = (unsigned char*)lbl_8054DA18(esz * n, 0);
        Chunk* c = (Chunk*)lbl_8054DA18(0x14, 0);
        if (c) {
            c->base = base;
            c->end = base + esz * n;
            c->free = (void**)base;
            c->used = 0;
            c->cap = n;
        }
        MgmPtrVec* gv = self->vec;
        if (gv->count < gv->cap) {
            unsigned long k = gv->count;
            gv->count = k + 1;
            gv->data[k] = (void*)c;
        } else {
            unsigned char flag = 0;
            fn_803A0C0C(gv, (void**)&c, &flag);
        }
        unsigned long stride = self->elem & ~3UL;
        unsigned char* p = base;
        unsigned char* nxt = base + stride;
        for (unsigned long k = n - 1; k != 0; k--) {
            *(unsigned char**)p = nxt;
            p += stride;
            nxt += stride;
        }
        *(void**)p = 0;
        self->dirty = 1;
    }
    MgmPtrVec* v = self->vec;
    Chunk* c = (Chunk*)v->data[v->count - 1];
    c->used++;
    c->free = (void**)*c->free;
}

// NONMATCHING: 61% the original keeps the chunk cursors in stack copies (iterator style); logic verified
// 0x80400E64: returns element p to the chunk that owns it (deletes an empty chunk of a fixed pool)
extern "C" void fn_80400E64(PoolNode* self, void* p) {
    if (p == 0) return;
    MgmPtrVec* v = self->vec;
    void** cur = v->data + v->count;
    while (cur != v->data) {
        cur--;
        Chunk* c = (Chunk*)*cur;
        if ((unsigned char*)p >= c->base && (unsigned char*)p < c->end) {
            c->used--;
            *(void**)p = c->free;
            c->free = (void**)p;
            if (self->grow == 0 && c->used == 0) {
                if (c->base) lbl_8054DA1C(c->base);
                if (c) lbl_8054DA1C(c);
                unsigned char flag = 0;
                fn_803A0C58(self->vec, cur, &flag);
            }
            return;
        }
    }
}

// NONMATCHING: 38% the original keeps the cursor copies in stack slots (iterator style); logic verified
// 0x80400FC8: 1 if p lies inside one of the chunks of the pool, else 0
extern "C" long fn_80400FC8(PoolNode* self, void* p) {
    MgmPtrVec* v = self->vec;
    void** cur = v->data + v->count;
    while (cur != v->data) {
        cur--;
        Chunk* c = (Chunk*)*cur;
        if ((unsigned char*)p >= c->base && (unsigned char*)p < c->end) return 1;
    }
    return 0;
}

// NONMATCHING: 96% the flag constant is stored in the prologue (original sinks it to the call); logic verified
// 0x80401088: deletes the chunks of the pool that have no element in use
#pragma dont_inline on
extern "C" void fn_80401088(PoolNode* self) {
    void** cur = self->vec->data;
    while (cur != self->vec->data + self->vec->count) {
        Chunk* c = (Chunk*)*cur;
        if (c->used == 0) {
            if (c->base) lbl_8054DA1C(c->base);
            if (c) lbl_8054DA1C(c);
            unsigned char flag = 0;
            cur = fn_803A0C58(self->vec, cur, &flag);
        } else {
            cur++;
        }
    }
}
#pragma dont_inline off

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

// NONMATCHING: 87% count and table pointer register allocation; logic verified
// 0x80402030: registers p in the table (no duplicates; p == lbl_805512F8 goes to slot 0)
extern "C" void fn_80402030(void* p) {
    unsigned char* cnt = &lbl_8054DA20;
    void** tbl = (void**)lbl_8054958C;
    unsigned char n = *cnt;
    for (unsigned char i = 0; i < n; i++) {
        if (tbl[i] == p) return;
    }
    if (p == lbl_805512F8) {
        tbl[0] = p;
    } else {
        unsigned char c = *cnt;
        tbl[c] = p;
        *cnt = c + 1;
    }
}

// NONMATCHING: 51% the original is the recursion unrolled by the compiler (1088 bytes); recursive form kept, logic verified
// 0x80401BD0: level of the object: 1 + max level of its children (value memoised at +0x12)
extern "C" unsigned char fn_80401BD0(Itf* self) {
    Rec* n = (Rec*)self->v2();
    if (n->b12 != 0) return n->b12;
    unsigned long mx = 1;
    for (unsigned long i = 0; i < n->b10; i++) {
        unsigned long m = fn_80401BD0(n->w4[i]);
        if (m >= mx) mx = m + 1;
    }
    n->b12 = (unsigned char)mx;
    return (unsigned char)mx;
}

// NONMATCHING: 74% the original is the recursion unrolled 4 levels; recursive form kept, logic verified
// 0x8040132C: containment test (other's level must not exceed self's; recurses into the children of self)
extern "C" long fn_8040132C(Itf* self, Itf* other) {
    if (other->v1() == self->v1()) return 1;
    if (((Rec*)other->v1())->b12 > ((Rec*)self->v1())->b12) return 0;
    Rec* n = (Rec*)self->v1();
    for (unsigned long i = 0; i < n->b10; i++) {
        if (fn_8040132C(n->w4[i], other)) return 1;
    }
    return 0;
}

// NONMATCHING: 83% stack copies of key and flag and loop register allocation; logic verified
// 0x80402098: fills the registration table (first call), creates the key vector and assigns the table indices
extern "C" void fn_80402098() {
    unsigned char n = lbl_8054DA20;
    Itf** tbl = lbl_8054958C;
    if (lbl_8054EF28 == 0) {
        for (unsigned char i = 0; i < n; i++) {
            Rec* x = (Rec*)tbl[i]->v2();
            x->b14 = i;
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
        Itf* x = lbl_8054958C[i];
        Rec* r1 = (Rec*)x->v1();
        if (r1->b13 != 0) continue;
        Rec* r2 = (Rec*)x->v1();
        if (r2->w0 == 0) continue;
        Rec* r3 = (Rec*)x->v1();
        unsigned long key;
        fn_80404504(&key, r3->w0);
        KeyVec* v = lbl_8054EF24;
        KeyEnt* e = v->data;
        KeyEnt* end = v->data + v->count;
        while (e != end && e->key != key) e++;
        if (e == end) {
            unsigned char gl = lbl_8054DA21;
            if (v->count < v->cap) {
                v->count++;
                KeyEnt* ne = &v->data[v->count - 1];
                ne->key = key;
                ne->flag = gl;
            } else {
                unsigned char z = 0;
                fn_8040277C(v, &key, &z);
            }
            v->data[v->count - 1].flag = i;
        } else {
            e->flag = i;
        }
    }
}
