// Magma widget TU (packet D0688), 0x803D8888-0x803D94E8, speed mode (default "magma" profile, no mode include).
// Three file-level pragmas reproduce the original speed-mode build (verified on this packet: 18 of 19 exact):
#pragma function_align 4        // functions are packed at 4 bytes; the default speed alignment adds a nop before loop bodies
#pragma opt_strength_reduction off   // loop offset/index registers are allocated like the original only without it
#pragma use_lmw_stmw off        // functions saving 5+ registers use bl _savegpr_N / _restgpr_N, not stmw/lmw
// Widget class with a child object (+0x14), a pointer vector (+0x18, MgmPtrVec layout), an owned object (+0x24),
// a key (+0x28) and one bitfield word at +0x2c: signed 12-bit index, signed 3-bit field, two char-typed flag bits
// (read as bytes +0x2d bit 0 and +0x2e bit 7) and the rest.

struct MgmPtrVec { void** data; unsigned long count; unsigned long cap; };   // pointer array (data, count, capacity)

struct Bits2c {                                    // word at +0x2c, first field = most significant bits
    int idx : 12;                                  // srawi(word, 20): -1 = none
    int mid : 3;                                   // extlwi(word, 4, 12) + srawi 29
    unsigned char fa : 1;                          // byte +0x2d, bit 0 (lbz/rlwimi/stb: a char-typed field)
    unsigned char fb : 1;                          // byte +0x2e, bit 7
};

struct Iface {                                     // polymorphic child; slot number = (offset - 8) / 4
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(long del);                     // 0x14 deleting destructor
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void* v9(void* a);                     // 0x2c
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15();                            // 0x44
    virtual void v16(); virtual void v17();
    virtual long v18(void* a);                     // 0x50
    virtual long v19(void* a);                     // 0x54
    virtual void v20();
    virtual long v21(unsigned long key, long b, long c);          // 0x5c
    virtual long v22(unsigned long key, unsigned long b, long c); // 0x60
    virtual void* v23(void* loc);                  // 0x64
    virtual void v24();
    virtual void* v25(void* a);                    // 0x6c
    virtual void v26();
    virtual long v27();                            // 0x74
};

struct Wdg {
    void* vptr;                                    // +0x00
    unsigned long u4;                              // +0x04
    unsigned long u8;                              // +0x08
    char pad0c[8];                                 // +0x0c
    Iface* child;                                  // +0x14
    MgmPtrVec vec;                                 // +0x18 (data, count, cap)
    void* p24;                                     // +0x24 owned object: data pointer at 0, count at 4
    unsigned long key28;                           // +0x28
    Bits2c b2c;                                    // +0x2c
};

struct Elem {                                      // element of the vector at +0x18
    char pad0[0x14];
    unsigned long f14;
    unsigned short h18;
    unsigned short h1a;
    unsigned long f1c;
};

// block passed to child->v23 / the child v10 in the range helpers
struct LocBlk {
    unsigned long w0, w1;                          // +0x0, +0x4
    unsigned short h0, h1;                         // +0x8, +0xa
    unsigned char b;                               // +0xc
    char pad[3];
    unsigned long w2;                              // +0x10
    unsigned long w3;                              // +0x14
    unsigned long w4[7];                           // +0x18..+0x30
};

// the float/long block of fn_803D8ABC (r1+8)
struct LocAbc {
    float s;                                       // +0x0
    unsigned long a;                               // +0x4
    unsigned long b;                               // +0x8
    unsigned long c;                               // +0xc
    unsigned long d;                               // +0x10
};

extern "C" {
void* fn_8039FFA0(void* self);                     // base constructor
void* fn_8039FFE4(void* self, short del);          // base deleting destructor
void fn_803A00FC(void* self, long a, long b);
long fn_803A00B0(void* self, long x);              // child->v10(x, &flag) or 0
void fn_803A1D40(void* p);                         // zero a 12-byte vector member
void fn_803A283C(void* vec, unsigned long n);      // vector reserve
void** fn_803A0CCC(MgmPtrVec* a, void** pos, void** item, unsigned char* flag);
void** fn_803A0C58(MgmPtrVec* a, void** pos, unsigned char* flag);
void* fn_803A0DE0(MgmPtrVec* self, short del);     // vector destructor
void fn_803D973C(void* self, long del);            // owned object: deleting destructor
void fn_803E3E2C(void* g, long v);
void fn_804044E4(void* out, void* name);
void* fn_80405A98(void* dst, void* src);           // base copy
long fn_80400FC8(void* pool, void* obj);           // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);           // pool: erase
void fn_802A5A10(void* p);                         // operator delete
}
extern char lbl_8049B5B8[];                        // vtable of this class
extern char lbl_80543F98[];                        // pool of this class
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook (called through a pointer)
extern void* lbl_8054EB28;                         // global object used by fn_803D8FE0
extern float lbl_80551188;                         // float constant (0.0f)
extern double lbl_80551180;                        // 2^52 magic for unsigned to double

// 0x803D8888: constructor
extern "C" void* fn_803D8888(Wdg* self) {
    fn_8039FFA0(self);
    self->vptr = lbl_8049B5B8;
    self->child = 0;
    fn_803A1D40(&self->vec);
    self->p24 = 0;
    self->key28 = (unsigned long)-1;
    self->b2c.idx = 0;
    self->b2c.mid = 0;
    self->b2c.fa = 1;
    self->b2c.fb = 1;
    return self;
}

// 0x803D8914: deleting destructor
extern "C" void* fn_803D8914(Wdg* self, short del) {
    if (self) {
        self->vptr = lbl_8049B5B8;
        if (self->child) self->child->v3(1);
        void* p = self->p24;
        if (p) {
            if (p) {
                if (p) fn_803D973C(p, 0);
            }
            if (p) lbl_8054DA1C(p);
        }
        for (void** q = self->vec.data; q != self->vec.data + self->vec.count; q++) {
            if (*q) ((Iface*)*q)->v3(1);
        }
        if (&self->vec) if (&self->vec) if (&self->vec) if (&self->vec) if (&self->vec) fn_803A0DE0(&self->vec, 0);
        fn_8039FFE4(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80543F98, self)) fn_80400E64(lbl_80543F98, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803D8A80 / 0x803D8AA0: tail call of virtual slot 0x6c of the second argument with the first argument
extern "C" void* fn_803D8A80(void* a, void* obj) {
    return ((Iface*)obj)->v25(a);
}

// 0x803D8A9C: empty
extern "C" void fn_803D8A9C() {}

extern "C" void* fn_803D8AA0(void* a, void* obj) {
    return ((Iface*)obj)->v25(a);
}

// 0x803D8ABC
extern "C" long fn_803D8ABC(Wdg* self, unsigned long key, unsigned short mult, unsigned char* out) {
    long oldIdx = self->b2c.idx;
    long idx = -1;
    long n = (long)self->vec.count;
    for (long i = 0; i < n; i++) {
        if ((unsigned long)(mult * ((Elem*)self->vec.data[i])->h18) > key) {
            idx = i - 1;
            break;
        }
        idx = i;
    }
    self->b2c.idx = idx;
    if (self->b2c.idx == -1) {
        unsigned long x = (unsigned long)((-1 - oldIdx) | (oldIdx + 1));
        *out = (unsigned char)(x >> 31);
        return 0;
    }
    *out = 0;
    LocAbc loc;
    loc.b = 0;
    loc.c = 0;
    loc.d = 0;
    loc.b = ((Elem*)self->vec.data[self->b2c.idx])->f14;
    loc.d = 0;
    if (self->b2c.idx < (long)self->vec.count - 1) {
        unsigned long m = mult * ((Elem*)self->vec.data[self->b2c.idx])->h18;
        loc.s = (float)(key - m) / (float)(mult * ((Elem*)self->vec.data[self->b2c.idx + 1])->h18 - m);
        loc.c = ((Elem*)self->vec.data[self->b2c.idx + 1])->f14;
        loc.a = ((Elem*)self->vec.data[self->b2c.idx + 1])->f1c;
        *out = (oldIdx != self->b2c.idx || loc.a != 0);
    } else {
        loc.s = lbl_80551188;
        loc.c = loc.b;
        loc.a = 0;
        unsigned long x = (unsigned long)((self->b2c.idx - oldIdx) | (oldIdx - self->b2c.idx));
        *out = (unsigned char)(x >> 31);
    }
    ((Iface*)self->child)->v23(&loc);
    return 1;
}


// 0x803D8CA0: range update: for each element of the index range call fn_803A00B0 with a 0x34-byte block
extern "C" void fn_803D8CA0(Wdg* self, unsigned long key, unsigned long b, unsigned short mult) {
    unsigned long lo = key - b;
    long cur = self->b2c.idx;
    long last = -1;
    long first = -1;
    long n = (long)self->vec.count;
    for (long i = 0; i < n; i++) {
        unsigned long v = mult * ((Elem*)self->vec.data[i])->h18;
        if (b == 0) {
            if (v > key) continue;
            if (key >= v + mult) continue;
            last = i;
            first = i;
            break;
        } else {
            if (v < lo) continue;
            if (v > key) continue;
            if (first == -1) first = i;
            last = i;
        }
    }
    if (first == -1) return;
    for (long k = first; k <= last; k++) {
        Elem* e = (Elem*)self->vec.data[k];
        LocBlk blk;
        blk.w0 = 0;
        blk.w1 = 0;
        blk.h0 = 0;
        blk.h1 = 0;
        blk.b = 0xff;
        blk.w2 = 0;
        blk.w3 = (unsigned long)-1;
        for (int j = 0; j < 7; j++) blk.w4[j] = 0;
        blk.w3 = mult * e->h18;
        fn_803A00B0(e, (long)&blk);
        if (self->b2c.idx != cur) return;
    }
}

// 0x803D8DF8: flagged update (key, mult, doRange, c)
extern "C" long fn_803D8DF8(Wdg* self, unsigned long key, unsigned long mult, long doRange, long c) {
    long res = 1;
    if (self->b2c.fa) {
        if (self->child->v27()) {
            if (self->key28 != key) {
                self->key28 = key;
                unsigned char tmp = 0;
                long hit = fn_803D8ABC(self, key, (unsigned short)mult, &tmp);
                if (hit) {
                    if (doRange) fn_803D8CA0(self, key, 0, (unsigned short)mult);
                }
            }
            long rr = self->child->v21(key, doRange, c);
            unsigned long t = (unsigned long)(rr | 1);
            res = (long)(((0 - t) | t) >> 31);
        }
    }
    return res;
}

// 0x803D8EEC: flagged update (key, b, mult, c)
extern "C" long fn_803D8EEC(Wdg* self, unsigned long key, unsigned long b, unsigned long mult, long c) {
    long res = 1;
    if (self->b2c.fa) {
        if (self->child->v27()) {
            if (self->key28 != key) {
                self->key28 = key;
                unsigned char tmp = 0;
                long hit = fn_803D8ABC(self, key, (unsigned short)mult, &tmp);
                if (hit) {
                    if (c) fn_803D8CA0(self, key, b, (unsigned short)mult);
                }
            }
            long rr = self->child->v22(key, b, c);
            unsigned long t = (unsigned long)(rr | 1);
            res = (long)(((0 - t) | t) >> 31);
        }
    }
    return res;
}

// Reverse iterator over the owned vector (p24 = {data, count}) as the original MSL class: 8 bytes, the first word is a
// cache written by operator* (the decremented pointer, uninitialised in the temporaries: the original copies it as junk),
// the second word is the current position. The base class keeps the object in the frame (a plain struct gets promoted
// to registers and the +0x50/+0x48 stores disappear). rbegin()/rend() return by value (two temporaries each).
struct OwnedVec { void** data; unsigned long count; };
struct IterBase { void** tmp; };
struct RevIt : IterBase {
    void** cur;
    RevIt(void** x) : cur(x) {}
    void** operator*() { tmp = cur; --tmp; return tmp; }
    RevIt& operator++() { --cur; return *this; }
    bool operator!=(const RevIt& o) const { return cur != o.cur; }
};
inline RevIt Rbegin(OwnedVec* v) { return RevIt(v->data + v->count); }
inline RevIt Rend(OwnedVec* v) { return RevIt(v->data); }

// 0x803D8FE0: flush: two passes over the owned vector (back to front) calling element virtuals, then the child.
// opt_common_subs off: the original does not reuse the iterator's loads between the loop test and the body; the
// volatile read of the 3-bit field reproduces the original's second load of the +0x2c word (plain read is CSE'd).
#pragma opt_common_subs off
extern "C" void fn_803D8FE0(Wdg* self) {
    if (!self->b2c.fa) return;
    if (self->b2c.idx == -1) return;
    fn_803E3E2C(lbl_8054EB28, ((volatile Bits2c*)&self->b2c)->mid);
    fn_803A00FC(self, 1, 0);
    if (self->p24) {
        for (RevIt it = Rbegin((OwnedVec*)self->p24); it != Rend((OwnedVec*)self->p24); ++it) {
            Iface* e = *(Iface**)*it;
            long found = 0;
            if (*((unsigned char*)e + 0xc)) {
                if (e->v18(self)) found = 1;
            }
            if (found) break;
        }
    }
    self->child->v15();
    fn_803A00FC(self, 2, 0);
    if (self->p24) {
        for (RevIt it = Rbegin((OwnedVec*)self->p24); it != Rend((OwnedVec*)self->p24); ++it) {
            Iface* e = *(Iface**)*it;
            long found = 0;
            if (*((unsigned char*)e + 0xc)) {
                if (e->v19(self)) found = 1;
            }
            if (found) break;
        }
    }
}
#pragma opt_common_subs on

// 0x803D91D8: sorted insert of an element (by u16 at +0x18) into the vector, then item->v9(self)
// (the parameter's address goes to the insert helper; the later call uses a copy of it)
extern "C" void fn_803D91D8(Wdg* self, void* item) {
    void** end = self->vec.data + self->vec.count;
    void** pos = self->vec.data;
    Iface* obj = (Iface*)item;
    while (pos != end) {
        if ((long)((Elem*)*pos)->h18 > (long)*(unsigned short*)((char*)item + 0x18)) break;
        pos++;
    }
    unsigned char flag = 0;
    fn_803A0CCC(&self->vec, pos, &item, &flag);
    obj->v9(self);
}

// 0x803D9278: find item in the vector, remove it, call item->v9(0); returns item or 0
extern "C" void* fn_803D9278(Wdg* self, void* item) {
    void** p = self->vec.data;
    void** end = self->vec.data + self->vec.count;
    while (p != end && *p != item) p++;
    if (p != end) {
        unsigned char flag = 0;
        fn_803A0C58(&self->vec, p, &flag);
        ((Iface*)item)->v9(0);
        return item;
    }
    return 0;
}

// 0x803D9310: element whose u32 at +8 equals *key, or 0
extern "C" void* fn_803D9310(Wdg* self, unsigned long* key) {
    long n = (long)self->vec.count;
    for (long i = 0; i < n; i++) {
        Elem* e = (Elem*)self->vec.data[i];
        if (*(unsigned long*)((char*)e + 8) == *key) return e;
    }
    return 0;
}

// 0x803D9354: same search with the key produced by fn_804044E4
extern "C" void* fn_803D9354(Wdg* self, void* name) {
    unsigned long key;
    fn_804044E4(&key, name);
    long n = (long)self->vec.count;
    for (long i = 0; i < n; i++) {
        Elem* e = (Elem*)self->vec.data[i];
        if (*(unsigned long*)((char*)e + 8) == key) return e;
    }
    return 0;
}

// 0x803D93C0: reserve the vector when n exceeds its capacity
extern "C" void fn_803D93C0(Wdg* self, long n) {
    if (n <= 0) return;
    if ((unsigned long)n <= self->vec.cap) return;
    fn_803A283C(&self->vec, (unsigned long)n);
}

// 0x803D93E0: set bit 0 of +0x2d
extern "C" void fn_803D93E0(Wdg* self, unsigned char v) {
    self->b2c.fa = v;
}

// 0x803D93F0: copy constructor body (base copy, index, flags, mid field, +8)
extern "C" void fn_803D93F0(Wdg* self, Wdg* src) {
    fn_80405A98(self, src);
    self->b2c.idx = src->b2c.idx;
    self->b2c.fb = src->b2c.fb;
    self->b2c.fa = src->b2c.fa;
    self->b2c.mid = src->b2c.mid;
    self->u8 = src->u8;
}

// 0x803D9484: store the child and tail call child->v9(self)
extern "C" void* fn_803D9484(Wdg* self, Iface* x) {
    self->child = x;
    return x->v9(self);
}

// 0x803D94A4: scalar deleting destructor (operator delete when del > 0)
extern "C" void* fn_803D94A4(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}
