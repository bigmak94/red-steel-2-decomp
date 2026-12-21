#pragma use_lmw_stmw off   // the speed region of Magma never uses lmw/stmw: 5+ saved registers go through _savegpr_N
// Magma handler packet D0742 (0x8040326C-0x804040BC): speed mode (default "magma" profile, no include).
// Small class (vptr lbl_8049E5A8, ref-counted member at 0x14), the lookup-table initialiser of 0x8054EF30,
// the vector<8-byte> assign, the class copy-assign and the container methods over VI_ items (intrusive smart pointer).

extern signed char lbl_8054EF30;                   // table initialised flag (lbz/extsb/stb, @sda21)
struct Init_ { int idx, sub, val; };               // static init record
extern Init_ lbl_80449050[0x23];                   // static init data: 0x23 records {entry, sub, value}
struct Ent_ { int v, idx; Ent_() { v = 0; idx = -1; } };    // lookup entry: direct value, base index into the sub table
// Lookup table built once by fn_8040326C (the inlined constructor of a function-local static, written out: the
// table is referenced as the global itself because the original `this` was a constant address).
struct Tab_ {
    Ent_ e[0x74];
    int sub[0x110];
    int next;
};
// value-initialised int array: gives the compiler's `stw/stwu` zero loop (2 words per iteration)
struct Zero_ {
    int w[0x110];
    Zero_() : w() {}
    static void* operator new(unsigned long, void* p) { return p; }   // in-place construction
};
extern Tab_ lbl_80549988;
extern char lbl_8049E5A8[];                        // vtable of the small class (slot 0 = deleting dtor)
extern float lbl_80551300;                         // 0.0f
extern void* lbl_8054ED70;                         // heap handle for the ref-counted member
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook (called through a pointer)
extern char lbl_8054A1C0[0x1e8];                   // static object returned by fn_804040B0

struct Pair8_ { int a, b; };
struct Vec8_ { Pair8_* begin; unsigned long size; unsigned long cap; };   // vector<Pair8_>: begin, size, capacity
extern "C" unsigned long fn_80402AEC(Vec8_* vec, unsigned long extra);   // vector growth policy: new capacity
extern "C" void fn_80404134(Vec8_* vec, unsigned long n, unsigned long newcap);   // drop the old block, allocate newcap
// std::copy of Pair8_ (inlined: the 8x unrolled loop only appears in this form)
static inline Pair8_* Copy8_(Pair8_* f, Pair8_* l, Pair8_* d) { for (; f < l; ++f, ++d) *d = *f; return d; }
extern "C" void fn_80403954(Vec8_* vec, Pair8_* first, Pair8_* last, char* tmp);   // vector<Pair8_>::assign (this file)
struct Blob_ { int w[0x74]; };                     // 0x1d0-byte block (struct assignment loop)

extern "C" {
void fn_803E590C(void* heap, void* p);             // release of the member object
void fn_803E58C8(void* heap, void* p);             // add reference of the member object
void fn_8040350C(void* self, void* p);             // member pointer assign (at 0x14)
void fn_80405980(void* self, short del);           // base class deleting destructor
void fn_80405A98(void* self, void* other);         // base class copy-assign
void fn_803CBA48(void* vec, void* first, void* last, void* tmp);   // vector<4-byte> assign
void fn_803A0DE0(void* p, short del);              // vector<4-byte> destructor
void fn_803AA6B8(void* p, short del);              // vector<8-byte> destructor
long fn_803A98B8(void* item, void* arg);            // predicate on a pointer item
void fn_802A5A10(void* p);                         // runtime delete
}

// ---- 0x8040326C: lookup-table initialiser (flag at 0x8054EF30) + lookup ---------------------------------------
// The original is the inlined constructor of a function-local static (guard byte 0x8054EF30, object 0x80549988): the
// entry array is default-constructed (do-while loop, first iteration peeled, 8x unrolled), `sub` is value-initialised
// (the stw/stwu zero loop), then the 0x23 init records are applied. A local static cannot carry the label name
// lbl_80549988, so the table is the extern global and only the value-initialisation goes through an in-place `new`.
// NONMATCHING: 94% logic verified block by block; the in-place `new` of the zero loop adds a null check (cmpwi/beq/subi)
// that the original constructor does not have, which also shifts the loop alignment (2 nops) and the register numbers
extern "C" long fn_8040326C(long arg0, long arg1) {
    if (!lbl_8054EF30) {
        Ent_* p = lbl_80549988.e;
        do { p->v = 0; p->idx = -1; ++p; } while (p < lbl_80549988.e + 0x74);
        new (lbl_80549988.sub) Zero_;
        lbl_80549988.next = 0;
        Init_* src = lbl_80449050;
        for (int i = 0; i < 0x23; i++, src++) {
            Ent_* e = &lbl_80549988.e[src->idx];
            if (src->sub == -1) {
                e->v = src->val;
            } else {
                if (e->idx == -1) {
                    e->idx = lbl_80549988.next;
                    lbl_80549988.next += 0x11;
                }
                lbl_80549988.sub[e->idx + src->sub] = src->val;
            }
        }
        lbl_8054EF30 = 1;
    }
    Ent_* e = &lbl_80549988.e[arg0];
    if (arg1 == -1) return e->v;
    return lbl_80549988.sub[e->idx + arg1];
}

// ---- 0x80403468: constructor of the small class ---------------------------------------------------------------
extern "C" void fn_80403468(void* self) {
    char* p = (char*)self;
    *(void**)p = lbl_8049E5A8;
    float v = lbl_80551300;
    *(float*)(p + 0x4) = v;
    *(float*)(p + 0x8) = v;
    *(float*)(p + 0xc) = v;
    *(float*)(p + 0x10) = v;
    *(void**)(p + 0x14) = 0;
}

// ---- 0x80403494: deleting destructor of the small class -------------------------------------------------------
extern "C" void* fn_80403494(void* self, short del) {
    if (self) {
        *(void**)self = lbl_8049E5A8;
        fn_8040350C(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x8040350C: assign the reference-counted member at 0x14 --------------------------------------------------
extern "C" void fn_8040350C(void* self, void* p) {
    void** slot = (void**)((char*)self + 0x14);
    void* old = *slot;
    if (p != old) {
        if (old) fn_803E590C(lbl_8054ED70, old);
        *slot = p;
        if (p) fn_803E58C8(lbl_8054ED70, p);
    }
}

// ---- 0x80403578: member at 0x14 ---------------------------------------------------------------------------------
extern "C" void* fn_80403578(void* self) {
    return *(void**)((char*)self + 0x14);
}

// ---- 0x80403580: component-wise min/max of 8 shorts into 4 shorts ---------------------------------------------
// out[0] = min(in[0],in[2],in[4],in[6]), out[1] = max(same), out[2] = min(in[1],in[3],in[5],in[7]), out[3] = max(same)
// (macro-style nested min/max: the ternaries are expanded per use, which gives the 564-byte original)
#define MN16_(a, b) ((a) < (b) ? (a) : (b))
#define MX16_(a, b) ((a) > (b) ? (a) : (b))
extern "C" void fn_80403580(short* in, short* out) {
    out[0] = MN16_(in[0], MN16_(in[2], MN16_(in[4], in[6])));
    out[2] = MN16_(in[1], MN16_(in[3], MN16_(in[5], in[7])));
    out[1] = MX16_(in[0], MX16_(in[2], MX16_(in[4], in[6])));
    out[3] = MX16_(in[1], MX16_(in[3], MX16_(in[5], in[7])));
}

// ---- 0x804037B4: deleting destructor of the large class (sub-objects at 0x10 and 0x200) ----------------------
extern "C" void* fn_804037B4(void* self, short del) {
    if (self) {
        char* p = (char*)self;
        // the original repeats the address test 4 and 5 times (inlined member-null checks; same branch target)
        if (p + 0x200 && p + 0x200 && p + 0x200 && p + 0x200) fn_803AA6B8(p + 0x200, 0);
        if (p + 0x10 && p + 0x10 && p + 0x10 && p + 0x10 && p + 0x10) fn_803A0DE0(p + 0x10, 0);
        fn_80405980(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x80403868: copy-assign of the large class ----------------------------------------------------------------
extern "C" void fn_80403868(void* self, void* other) {
    char* d = (char*)self;
    char* s = (char*)other;
    fn_80405A98(self, other);
    unsigned long tmp2, tmp1;
    if (d + 0x10 != s + 0x10) {
        int* begin = *(int**)(s + 0x10);
        int count = *(int*)(s + 0x14);
        int* end = begin + count;
        *(unsigned char*)&tmp1 = 0;
        fn_803CBA48(d + 0x10, begin, end, &tmp1);
    }
    *(int*)(d + 0x20) = *(int*)(s + 0x20);
    *(int*)(d + 0x24) = *(int*)(s + 0x24);
    *(int*)(d + 0x28) = *(int*)(s + 0x28);
    // a 0x1d0-byte sub-object at 0x2c copied by a compiler struct assignment (lwz/lwzu loop, 8 bytes per iteration)
    *(Blob_*)(d + 0x2c) = *(Blob_*)(s + 0x2c);
    d[0x1fc] = s[0x1fc];
    d[0x1fd] = s[0x1fd];
    d[0x1fe] = s[0x1fe];
    if (d + 0x200 != s + 0x200) {
        Pair8_* begin = *(Pair8_**)(s + 0x200);
        int count = *(int*)(s + 0x204);
        Pair8_* end = begin + count;
        *(unsigned char*)&tmp2 = 0;
        fn_80403954((Vec8_*)(d + 0x200), begin, end, (char*)&tmp2);
    }
}

// ---- 0x80403954: vector<Pair8_>::assign(first, last); vec = {begin 0x0, size 0x4, capacity 0x8} ------------------
extern "C" void fn_80403954(Vec8_* v, Pair8_* first, Pair8_* last, char* tmp) {
    unsigned long n = last - first;
    unsigned long newcap;
    if (n > v->cap) {
        newcap = fn_80402AEC(v, n - v->cap);
    } else {
        unsigned long* pm = (v->size < n) ? &v->size : &n;
        Pair8_* mid = first + *pm;
        Pair8_* dst = v->begin;
        dst = Copy8_(first, mid, dst);
        if (n < v->size) {
            v->size -= (v->size - n);
        } else if (v->size < n) {
            dst = v->begin + v->size;
            while (mid != last) {
                if (dst) *dst = *mid;
                ++mid; ++dst;
                v->size++;
            }
        }
        return;
    }
    fn_80404134(v, n, newcap);
    Pair8_* dst = v->begin + v->size;
    while (first != last) {
        if (dst) *dst = *first;
        ++first; ++dst;
        v->size++;
    }
}

// ---- 0x80403BE4: sum of item->v11(a,b,c) over the items that pass fn_803A98B8 -------------------------------
struct VIRef_;
struct VI_ {
    virtual ~VI_();                                // slot 0: deleting destructor (called by the smart pointer)
    virtual void v1(); virtual void v2(); virtual void v3();
    virtual long v4(VI_* best);
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual long v11(void* a, long b, long c);
    virtual VIRef_ v12(void* arg);                  // returns a smart pointer through a hidden r3 pointer
    virtual long v13(long arg);
    virtual long v14(long arg);
    long rc;                                       // reference count at 0x4
};
// intrusive smart pointer to VI_ (one field at 0x0; every copy/assign/destroy is inlined)
struct VIRef_ {
    VI_* p;
    VIRef_(VI_* q) { p = q; if (p) p->rc++; }
    VIRef_(const VIRef_& o) { p = o.p; if (p) p->rc++; }
    ~VIRef_() { if (p) { if (p->rc <= 1) delete p; else p->rc--; } }
    VIRef_& operator=(const VIRef_& o) {
        VI_* q = o.p;
        if (q != p) {
            if (p) { if (p->rc <= 1) delete p; else p->rc--; }
            p = q;
            if (q) q->rc++;
        }
        return *this;
    }
};
struct Cont_ {
    char pad[0x10];
    VI_** items;                                   // 0x10
    unsigned long count;                           // 0x14
};

extern "C" long fn_80403BE4(Cont_* self, void* a, long b, long c) {
    VI_** it;
    long sum = 0;
    for (it = self->items; it != self->items + self->count; ++it) {
        VI_* item = *it;
        bool ok = fn_803A98B8(item, a) & 1;
        if (ok) sum += item->v11(a, b, c);
    }
    return sum;
}

// ---- 0x80403C98: Container::Find(arg) -> VIRef_ : the common item among the items that pass fn_803A98B8 ----------
// (r3 = hidden return slot, r4 = this, r5 = arg; the first match is kept, every later match must satisfy
// got->v4(best) or the result is a null smart pointer)
// the compare result is materialised as a bool (cntlzw/srwi) before the test: an inline helper reproduces it
static inline bool VI_NotV4(VI_* g, VI_* b) { return !g->v4(b); }
extern "C" VIRef_ fn_80403C98(Cont_* c, void* arg) {
    VIRef_ best(0);
    for (VI_** it = c->items; it != c->items + c->count; ++it) {
        VI_* item = *it;
        bool ok = fn_803A98B8(item, arg) & 1;
        if (ok) {
            VIRef_ got = item->v12(arg);
            if (best.p == 0) {
                best = got;
            } else {
                if (got.p == 0 || VI_NotV4(got.p, best.p)) {
                    return VIRef_(0);
                }
            }
        }
    }
    return best;
}

// ---- 0x80403F14: sum of item->v14(a) where item->v13(a) == 1 ------------------------------------------------
extern "C" long fn_80403F14(Cont_* self, long a) {
    VI_** it;
    long sum = 0;
    for (it = self->items; it != self->items + self->count; ++it) {
        if ((*it)->v13(a) == 1) sum += (*it)->v14(a);
    }
    return sum;
}

// ---- 0x80403FC0: common value of item->v13(a) over all items (3 when they differ) -------------------------------
// (the first-item test reads the field through a void* type so it is not CSE'd with the loop bound: as in the original)
extern "C" long fn_80403FC0(Cont_* self, long a) {
    VI_** it;
    long best = 0;
    for (it = self->items; it != self->items + self->count; ++it) {
        long r = (*it)->v13(a);
        if (it == (VI_**)*(void**)((char*)self + 0x10)) {
            best = r;
        } else if (r != best) {
            return 3;
        }
    }
    return best;
}

// ---- 0x8040406C: deleting-style release of a pointer with a positive count -----------------------------------
extern "C" void* fn_8040406C(void* self, short n) {
    if (self && n > 0) fn_802A5A10(self);
    return self;
}

// ---- 0x804040B0: address of the static object ----------------------------------------------------------------
extern "C" void* fn_804040B0() {
    return lbl_8054A1C0;
}
