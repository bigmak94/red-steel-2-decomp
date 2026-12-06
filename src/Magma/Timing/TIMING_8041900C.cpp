// Magma timing TU, packet D0783 (speed mode = default "magma" profile, no extra header).
// VObj: vptr, then Seq at +4 {Ent* data; long count; long cap; long head}. Virtual slot N is at vptr+(8+4N).
// Ent (0x14 bytes): {w0; RefObj* ref; w8; w0c; b10}. Key (0x10 bytes, a lookup key record): {ref; a; b; c}.
// Refcounted objects: vptr, rc at +4, slot 0 = release(del).
struct RefObj { virtual void release(long del); long rc; };
struct Ent { void* w0; RefObj* ref; unsigned long w8; unsigned long w0c; unsigned char b10; };
struct Seq { Ent* data; long count; unsigned long cap; unsigned long head; };
struct Key { RefObj* ref; long a; long b; unsigned char c; };
struct ArrSet { char p0[4]; long* arr; long n; };
struct Pair { long a; long b; };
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
void fn_8041A008(Seq* s, long n, Ent* val);
void fn_8041A384(Seq* s, long n);
void fn_8041A4A8(Seq* out, long cap, unsigned char* tag);
void fn_803A12E0();
void fn_802A5A10(void* p);
}

// refcount copy / release: `p` is copied (addref) or released (delete at count 1)
static inline void rc_inc(RefObj* p) { if (p) p->rc++; }
static inline void rc_dec(RefObj* p) { if (p) { if (p->rc <= 1) p->release(1); else p->rc--; } }


extern "C" {

// 0x8041900C: tail call of slot 32 (0x88)
void fn_8041900C(VObj* self) { self->s32(); }

// 0x8041901C: for every key of list: self->s73(key, &Key{ref=get(0), 0, -1, 0})
// NONMATCHING: 80.8% per-iteration RefPtr temporaries and loop shape
void fn_8041901C(VObj* self, void* list) {
    unsigned long n = fn_804061C8(list);
    for (unsigned long i = 0; i < n; i++) {
        void* key = fn_804061E4(list, i);
        RefObj* sp8 = 0;
        fn_803F3404(&sp8, 0, &lbl_8054EE20);
        Key k; k.ref = sp8; rc_inc(sp8); rc_dec(sp8);
        k.a = 0; k.b = -1; k.c = 0;
        self->s73(key, &k);
        rc_dec(k.ref);
    }
}

// 0x80419168: dispatch on the message type: 0x11 / 0x12 / 0x15 keyed call with a lookup, 0x13 pair call
// NONMATCHING: 77.9% switch layout and per-case temporaries
void fn_80419168(VObj* self, Msg* m) {
    long t = m->type;
    if (t == 0x11) {
        void* p = m->payload;
        RefObj* g = 0; fn_803F3404(&g, 0, &lbl_8054EE20);
        Key k; k.ref = g; rc_inc(g); rc_dec(g);
        k.a = 0; k.b = -1; k.c = 0;
        self->s73(p, &k);
        rc_dec(k.ref);
    } else if (t == 0x12) {
        void* p = m->payload;
        RefObj* g = 0; fn_803F3404(&g, 0, &lbl_8054EE20);
        Key k; k.ref = g; rc_inc(g); rc_dec(g);
        k.a = 0; k.b = -1; k.c = 0;
        self->s73(p, &k);
        rc_dec(k.ref);
    } else if (t == 0x15) {
        void* p = m->payload;
        RefObj* g = 0; fn_803F3404(&g, 0, &lbl_8054EE20);
        Key k; k.ref = g; rc_inc(g); rc_dec(g);
        k.a = 0; k.b = -1; k.c = 0;
        self->s73(p, &k);
        rc_dec(k.ref);
    } else if (t == 0x13) {
        Pair p; Pair* pp = (Pair*)m->payload; p.a = pp->a; p.b = pp->b;
        self->s74(&p);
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
// NONMATCHING: 71.8% loop shape and RefPtr temporaries
void fn_80419514(VObj* self, ArrSet* a) {
    for (long i = 0; i < a->n; i++) {
        void* key = (void*)a->arr[i];
        RefObj* sp8 = 0;
        fn_803F3404(&sp8, 0, &lbl_8054EE20);
        Key k; k.ref = sp8; rc_inc(sp8); rc_dec(sp8);
        k.a = 0; k.b = -1; k.c = 0;
        self->s73(key, &k);
        rc_dec(k.ref);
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
// NONMATCHING: 72.4% loop shape and RefPtr temporaries
void fn_804196D8(VObj* self, void* list) {
    long n = fn_803E0E44(list);
    for (long i = 0; i < n; i++) {
        void* key = fn_803E0E4C(list, i);
        RefObj* sp8 = 0;
        fn_803F3404(&sp8, 0, &lbl_8054EE20);
        Key k; k.ref = sp8; rc_inc(sp8); rc_dec(sp8);
        k.a = 0; k.b = -1; k.c = 0;
        self->s73(key, &k);
        rc_dec(k.ref);
    }
}

// 0x80419820: like 804196D8 with fn_803F8624 / fn_803F862C
// NONMATCHING: 72.4% loop shape and RefPtr temporaries
void fn_80419820(VObj* self, void* list) {
    long n = fn_803F8624(list);
    for (long i = 0; i < n; i++) {
        void* key = fn_803F862C(list, i);
        RefObj* sp8 = 0;
        fn_803F3404(&sp8, 0, &lbl_8054EE20);
        Key k; k.ref = sp8; rc_inc(sp8); rc_dec(sp8);
        k.a = 0; k.b = -1; k.c = 0;
        self->s73(key, &k);
        rc_dec(k.ref);
    }
}

// 0x80419968: self->s73(arg + 0xc, &Key{get(0), 0, -1, 0})
// NONMATCHING: 83.8% RefPtr temporary order
void fn_80419968(VObj* self, char* arg) {
    RefObj* sp8 = 0;
    fn_803F3404(&sp8, 0, &lbl_8054EE20);
    Key k; k.ref = sp8; rc_inc(sp8); rc_dec(sp8);
    k.a = 0; k.b = -1; k.c = 0;
    self->s73(arg + 0xc, &k);
    rc_dec(k.ref);
}

// 0x80419A7C: tail call of slot 2 (0x10)
void fn_80419A7C(VObj* self) { self->s2(); }

// 0x80419A8C: push Ent{obj, key} into self->seq, obj->s4(self), pop
// NONMATCHING: 70.9% push/pop temporaries and frame layout
void fn_80419A8C(VObj* self, VObj* obj, Key* key) {
    Key k; k.ref = key->ref; rc_inc(k.ref); k.a = key->a; k.b = key->b; k.c = key->c;
    Ent e; e.w0 = obj; e.ref = k.ref; e.w8 = k.a; e.w0c = k.b; e.b10 = k.c;
    Seq* s = &self->seq;
    if (s->count < (long)s->cap) {
        Ent* p = s->data + s->count;
        if (p) {
            p->w0 = e.w0; p->ref = e.ref; rc_inc(p->ref);
            p->w8 = e.w8; p->w0c = e.w0c; p->b10 = e.b10;
        }
        s->count++;
    } else {
        unsigned char tag = 0;
        fn_80419E88(s, &e, &tag);
    }
    rc_dec(k.ref);
    obj->s4(self);
    fn_80419BF0(s);
}

// 0x80419BF0: pop_back of Seq* (release the ref of the last element)
// NONMATCHING: 79.9% null-check order of the pop
void fn_80419BF0(Seq* s) {
    s->count--;
    Ent* e = s->data + s->count;
    if (e == 0) return;
    if (&e->ref == 0) return;
    RefObj* p = e->ref;
    if (p == 0) return;
    if (p->rc <= 1) p->release(1);
    else p->rc--;
}

// 0x80419C5C: push Ent{0, get(0x16), 0x16, -1, 0}, self->s54(arg), pop
// NONMATCHING: 60.5% push temporaries at different stack offsets
void fn_80419C5C(VObj* self, void* arg) {
    RefObj* spC = 0;
    fn_803F3404(&spC, 0x16, &lbl_8054EE20);
    RefObj* sp10 = spC; rc_inc(spC); rc_dec(spC);
    Ent e; e.w0 = 0; e.ref = sp10; rc_inc(sp10); e.w8 = 0x16; e.w0c = (unsigned long)-1; e.b10 = 0;
    Seq* s = &self->seq;
    if (s->count < (long)s->cap) {
        Ent* p = s->data + s->count;
        if (p) {
            p->w0 = e.w0; p->ref = e.ref; rc_inc(p->ref);
            p->w8 = e.w8; p->w0c = e.w0c; p->b10 = e.b10;
        }
        s->count++;
    } else {
        unsigned char tag = 0;
        fn_80419E88(s, &e, &tag);
    }
    rc_dec(e.ref);
    rc_dec(sp10);
    self->s54(arg);
    fn_80419BF0(s);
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

// 0x80419F58: release and drop the last n elements of the Seq
// NONMATCHING: 91.0% null-check layout of the release loop
void fn_80419F58(Seq* s, long n, unsigned char* unused) {
    Ent* end = s->data + s->count;
    s->count -= n;
    while (n != 0) {
        end--;
        if (end) {
            if (&end->ref) {
                RefObj* p = end->ref;
                if (p) { if (p->rc <= 1) p->release(1); else p->rc--; }
            }
        }
        n--;
    }
}

// 0x8041A008: grow the Seq and insert n copies of *val at the end
// NONMATCHING: 52.9% reallocating insert: growth and copy order simplified
void fn_8041A008(Seq* s, long n, Ent* val) {
    unsigned long cap = s->cap;
    long count = s->count;
    unsigned long need = (unsigned long)(count + n) - cap;
    if (need > 0x0CCCCCCCUL - cap) fn_803A12E0();
    unsigned long add;
    if (cap < 0x04444444UL) {
        unsigned long g = ((cap + 1) * 4 - (cap + 1)) / 5;
        add = (g < need) ? need : g;
    } else if (cap < 0x08888888UL) {
        unsigned long g = (cap + 1) >> 1;
        add = (g < need) ? need : g;
    } else {
        add = 0x0CCCCCCCUL - cap;
    }
    Seq nw;
    nw.data = 0; nw.count = 0; nw.cap = 0; nw.head = 0;
    unsigned char tag = 0;
    fn_8041A4A8(&nw, (long)(cap + add), &tag);
    for (long i = 0; i < count; i++) {
        Ent* d = nw.data + i;
        Ent* src = s->data + i;
        d->w0 = src->w0; d->ref = src->ref; rc_inc(d->ref);
        d->w8 = src->w8; d->w0c = src->w0c; d->b10 = src->b10;
    }
    for (long i = 0; i < n; i++) {
        Ent* d = nw.data + count + i;
        d->w0 = val->w0; d->ref = val->ref; rc_inc(d->ref);
        d->w8 = val->w8; d->w0c = val->w0c; d->b10 = val->b10;
    }
    nw.count = count + n;
    Seq old = *s;
    *s = nw;
    nw = old;
    fn_8041A384(&nw, -1);
}

}  // extern "C"
