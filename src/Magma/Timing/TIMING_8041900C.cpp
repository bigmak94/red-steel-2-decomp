#pragma use_lmw_stmw off
// -O4,p adds loop-alignment nops (func_align 16) that the Magma build does not have: function alignment 4.
#pragma function_align 4
#pragma opt_strength_reduction off   // loop index/offset registers are allocated like the original only without it
// Magma timing TU, packet D0783 (speed mode = default "magma" profile, no extra header).
// #pragma use_lmw_stmw off: the speed-mode prologues use _savegpr_N (the magma profile says on, which gives stmw).
// VObj: vptr, then Seq at +4 {Ent* data; long count; long cap; long head}. Virtual slot N is at vptr+(8+4N).
// Ent (0x14 bytes): {w0; Key k}. Key (0x10 bytes, a lookup key record): {RPtr ref; a; b; c}.
// Refcounted objects: vptr, rc at +4, slot 0 = release(del).
// Key/RPtr are real classes (ctor / destructor): the original builds Key locals with a constructor and destroys
// them with the compiler's destructor chain; that is what gives the original register order for the loop constants.
struct RefObj { virtual void release(long del); long rc; };
// refcount copy / release: `p` is copied (addref) or released (delete at count 1)
static inline void rc_inc(RefObj* p) { if (p) p->rc++; }
static inline void rc_dec(RefObj* p) { if (p) { if (p->rc <= 1) { if (p) p->release(1); } else p->rc--; } }
// RefPtr member: the destructor releases (the compiler adds the this-null check around member destructor calls)
struct RPtr {
    RefObj* p;
    ~RPtr() { rc_dec(p); }
};
struct Key {
    RPtr ref; long a; long b; unsigned char c;
    // takes over a RefPtr temporary: addref the copy, release the temporary, then the scalar members
    Key(RefObj*& tmp, long a_, long b_, unsigned char c_) {
        ref.p = tmp; rc_inc(tmp); rc_dec(tmp);
        a = a_; b = b_; c = c_;
    }
    // copy constructor
    Key(const Key& o) {
        ref.p = o.ref.p; rc_inc(ref.p);
        a = o.a; b = o.b; c = o.c;
    }
    // copy-construct into raw storage (placement new is not available)
    void init(const Key& o) {
        ref.p = o.ref.p; rc_inc(ref.p);
        a = o.a; b = o.b; c = o.c;
    }
};
struct Ent {
    void* w0; Key k;
    Ent(void* w, const Key& key) : w0(w), k(key) {}
    void init(const Ent& o) { w0 = o.w0; k.init(o.k); }
};
struct Seq;
extern "C" void fn_80419E88(Seq* s, Ent* e, unsigned char* tag);
struct Seq {
    Ent* data; long count; unsigned long cap; unsigned long head;
    // push_back with a call to the grow-or-push helper when full
    void push_back(Ent& e) {
        if (count < cap) {
            Ent* p = data + count;
            if (p) p->init(e);
            count++;
        } else {
            unsigned char tag = 0;
            fn_80419E88(this, &e, &tag);
        }
    }
};
struct ArrSet { char p0[4]; long* arr; long n; };
struct Pair { long a; long b; };
// Split buffer used while growing a Seq: elements live in [data+pos, data+pos+count); owner = &seq.cap, pos = old count
struct SeqBuf {
    Ent* data; long count; unsigned long cap; unsigned long* owner; long pos;
    // append n copies of *val behind the constructed range
    void fill_back(unsigned long n, Ent* val) {
        Ent* dst = data + pos + count;
        while (n != 0) {
            if (dst) dst->init(*val);
            dst++;
            count++;
            n--;
        }
    }
    // copy-construct the old elements of o backwards in front of the constructed range
    void copy_front(Seq* o);
};
inline void SeqBuf::copy_front(Seq* o) {
    Ent* b = o->data;
    Ent* src = b + o->count;
    Ent* d2 = data + pos;
    while (src > b) {
        src--;
        d2--;
        if (d2) d2->init(*src);
        pos--;
        count++;
    }
}
// std::max over references (forces both operands into stack slots)
static inline const unsigned long& ulmax(const unsigned long& a, const unsigned long& b) { return (a < b) ? b : a; }
struct VObj {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(void* a);
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54(void* a);
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73(void* k, void* ev);
    virtual void s74(void* a);
    Seq seq;
};
struct Msg { char p0[0xc]; long type; void* payload; };     // 0xc: type, 0x10: payload

extern char lbl_8054EE20;                          // Magma lookup table (small data, @sda21)
extern void (*lbl_8054DA1C)(void*);                // Magma operator delete hook

extern "C" {
void fn_803F3404(RefObj** out, long idx, void* tbl);   // lookup: out = refcounted object
long fn_804061C8(void* list);
void* fn_804061E4(void* list, unsigned long i);
long fn_803E0E44(void* list);
void* fn_803E0E4C(void* list, long i);
long fn_803F8624(void* list);
void* fn_803F862C(void* list, long i);
void fn_8041A2AC(Seq* s, long n);
void fn_80419BF0(Seq* s);
void fn_80419E88(Seq* s, Ent* e, unsigned char* tag);
void fn_80419F58(Seq* s, long n, unsigned char* unused);
void fn_8041A008(Seq* s, unsigned long n, Ent* val);
void fn_8041A384(SeqBuf* s, long n);
void fn_8041A4A8(SeqBuf* out, long cap, unsigned char* tag);
void fn_803A12E0();
void fn_802A5A10(void* p);
}

extern "C" {

// 0x8041900C: tail call of slot 32 (0x88)
void fn_8041900C(VObj* self) { self->s32(); }

// 0x8041901C: for every key of list: self->s73(key, &Key{ref=get(0), 0, -1, 0})
void fn_8041901C(VObj* self, void* list) {
    unsigned long n = fn_804061C8(list);
    for (unsigned long i = 0; i < n; i++) {
        void* key = fn_804061E4(list, i);
        RefObj* sp8;
        fn_803F3404(&sp8, 0, &lbl_8054EE20);
        Key k(sp8, 0, -1, 0);
        self->s73(key, &k);
    }
}

// 0x80419168: switch on the message type: 0x11 / 0x12 / 0x15 keyed call with a lookup, 0x13 pair call
void fn_80419168(VObj* self, Msg* m) {
    switch (m->type) {
    case 0x11: {
        void* p = m->payload;
        RefObj* g; fn_803F3404(&g, 0, &lbl_8054EE20);
        Key k(g, 0, -1, 0);
        self->s73(p, &k);
        break;
    }
    case 0x12: {
        void* p = m->payload;
        RefObj* g; fn_803F3404(&g, 0, &lbl_8054EE20);
        Key k(g, 0, -1, 0);
        self->s73(p, &k);
        break;
    }
    case 0x15: {
        void* p = m->payload;
        RefObj* g; fn_803F3404(&g, 0, &lbl_8054EE20);
        Key k(g, 0, -1, 0);
        self->s73(p, &k);
        break;
    }
    case 0x13: {
        Pair p; Pair* pp = (Pair*)m->payload; p.a = pp->a; p.b = pp->b;
        self->s74(&p);
        break;
    }
    }
}

// 0x804194A0: tail call of slot 3 (0x14)
void fn_804194A0(VObj* self) { self->s3(); }

// 0x804194B0: self->s3(); if (arg->child) arg->child->s4(self);
struct ChildHolder { char p0[0x10]; VObj* child; };
void fn_804194B0(VObj* self, ChildHolder* arg) {
    self->s3();
    if (arg->child) arg->child->s4(self);
}

// 0x80419514: for each long key of the array: self->s73(key, &Key{get(0), 0, -1, 0})
void fn_80419514(VObj* self, ArrSet* a) {
    long n = a->n;
    for (long i = 0; i < n; i++) {
        RefObj* sp8;
        fn_803F3404(&sp8, 0, &lbl_8054EE20);
        Key k(sp8, 0, -1, 0);
        self->s73((void*)a->arr[i], &k);
    }
}

// 0x80419658..0x804196C8: tail calls of slots 57, 58, 59, 59, 60, 60, 60, 60 (0xec, 0xf0, 0xf4, 0xf8)
void fn_80419658(VObj* self) { self->s57(); }
void fn_80419668(VObj* self) { self->s58(); }
void fn_80419678(VObj* self) { self->s59(); }
void fn_80419688(VObj* self) { self->s59(); }
void fn_80419698(VObj* self) { self->s60(); }
void fn_804196A8(VObj* self) { self->s60(); }
void fn_804196B8(VObj* self) { self->s60(); }
void fn_804196C8(VObj* self) { self->s60(); }

// 0x804196D8: like 8041901C with the count/key helpers fn_803E0E44 / fn_803E0E4C
void fn_804196D8(VObj* self, void* list) {
    long n = fn_803E0E44(list);
    for (long i = 0; i < n; i++) {
        RefObj* sp8;
        fn_803F3404(&sp8, 0, &lbl_8054EE20);
        Key k(sp8, 0, -1, 0);
        self->s73(fn_803E0E4C(list, i), &k);
    }
}

// 0x80419820: like 804196D8 with fn_803F8624 / fn_803F862C
void fn_80419820(VObj* self, void* list) {
    long n = fn_803F8624(list);
    for (long i = 0; i < n; i++) {
        RefObj* sp8;
        fn_803F3404(&sp8, 0, &lbl_8054EE20);
        Key k(sp8, 0, -1, 0);
        self->s73(fn_803F862C(list, i), &k);
    }
}

// 0x80419968: self->s73(arg + 0xc, &Key{get(0), 0, -1, 0})
void fn_80419968(VObj* self, char* arg) {
    RefObj* sp8;
    fn_803F3404(&sp8, 0, &lbl_8054EE20);
    Key k(sp8, 0, -1, 0);
    self->s73(arg + 0xc, &k);
}

// 0x80419A7C: tail call of slot 2 (0x10)
void fn_80419A7C(VObj* self) { self->s2(); }

// 0x80419A8C: push Ent{obj, key} into self->seq, obj->s4(self), pop
void fn_80419A8C(VObj* self, VObj* obj, Key* key) {
    {
        Ent e(obj, *key);
        self->seq.push_back(e);
    }
    obj->s4(self);
    fn_80419BF0(&self->seq);
}

// 0x80419BF0: pop_back of Seq* (release the ref of the last element)
// Ent destructor (this check) -> RefPtr member destructor (this check, then the body's own this check)
void fn_80419BF0(Seq* s) {
    Ent* d = s->data;
    s->count--;
    Ent* e = d + s->count;
    if (e == 0) return;
    RefObj** r = &e->k.ref.p;
    if (r == 0) return;
    if (r == 0) return;
    RefObj* p = *r;
    if (p == 0) return;
    if (p->rc <= 1) { if (p) p->release(1); }
    else p->rc--;
}

// 0x80419C5C: push Ent{0, Key{get(0x16), 0x16, -1, 0}}, self->s54(arg), pop
void fn_80419C5C(VObj* self, void* arg) {
    {
        RefObj* spC;
        fn_803F3404(&spC, 0x16, &lbl_8054EE20);
        Key k(spC, 0x16, -1, 0);
        Ent e(0, k);
        self->seq.push_back(e);
    }
    self->s54(arg);
    fn_80419BF0(&self->seq);
}

// 0x80419E88: grow-or-push helper: reserve one slot, then insert the element
void fn_80419E88(Seq* s, Ent* e, unsigned char* tag) {
    fn_8041A2AC(s, 1);
    fn_8041A008(s, 1, e);
}

// 0x80419ED4: deleting destructor of Seq (data via delete hook, self via operator delete if del > 0)
void* fn_80419ED4(Seq* self, short del) {
    if (self) {
        if (self->data) {
            long c = self->count;
            unsigned char tag = 0;
            fn_80419F58(self, c, &tag);
            lbl_8054DA1C(self->data);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80419F58: release and drop the last n elements of the Seq (Ent destructor: this check, RefPtr member: two this checks)
void fn_80419F58(Seq* s, long n, unsigned char* unused) {
    Ent* end = s->data + s->count;
    s->count -= n;
    while (n != 0) {
        end--;
        if (end) {
            RefObj** r = &end->k.ref.p;
            if (r) {
                if (r) {
                    RefObj* p = *r;
                    if (p) {
                        if (p->rc <= 1) { if (p) p->release(1); }
                        else p->rc--;
                    }
                }
            }
        }
        n--;
    }
}

// 0x8041A008: grow the Seq and insert n copies of *val at the end (MSL vector insert with a split buffer):
// new capacity = cap + max(growth, need); the n new elements and then the old ones (backwards) are copy-constructed
// into a fresh buffer, buffer and Seq are swapped, the old elements are released by the buffer destructor.
void fn_8041A008(Seq* s, unsigned long n, Ent* val) {
    SeqBuf nw;
    nw.data = 0; nw.count = 0; nw.cap = 0; nw.owner = &s->cap; nw.pos = 0;
    unsigned long cap = s->cap;
    unsigned long need = s->count + n - cap;
    if (need > 0x0CCCCCCCUL - cap) fn_803A12E0();
    unsigned long newcap;
    unsigned long g2, g1;
    if (cap < 0x04444444UL) {
        g1 = (cap + 1) * 3 / 5;
        newcap = cap + ulmax(g1, need);
    } else if (cap < 0x08888888UL) {
        g2 = (cap + 1) >> 1;
        newcap = cap + ulmax(g2, need);
    } else {
        newcap = 0x0CCCCCCCUL;
    }
    unsigned char tag = 0;
    fn_8041A4A8(&nw, (long)newcap, &tag);
    nw.pos = s->count;
    nw.fill_back(n, val);
    nw.copy_front(s);
    unsigned long t = s->cap; s->cap = nw.cap; nw.cap = t;
    Ent* dd = s->data; s->data = nw.data; nw.data = dd;
    long c = s->count; s->count = nw.count; nw.count = c;
    fn_8041A384(&nw, -1);
}


}  // extern "C"
