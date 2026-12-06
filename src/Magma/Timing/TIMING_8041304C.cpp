// Magma timing record code (packet D0772, speed mode = default "magma" profile, no extra header).
// Record layout as in TIMING_80413F54.cpp: 0x0c result word, 0x10 object (virtual calls), 0x14 value/object,
// 0x18 block pointer, 0x20 sub-record pointer, 0x24 array pointer ({0x4 = data, 0x8 = count}).
// Virtual slot = (offset - 8) / 4 (two header words): v0 at 0x08, v4 at 0x18, v5 at 0x1c, v7 at 0x24, v9 at 0x2c.

#define F(p, off, T) (*(T*)((char*)(p) + (off)))

struct VT {
    virtual long v0(void* a);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void* a);
    virtual void v5(void* a);
    virtual void v6();
    virtual void v7(void* a);
    virtual void v8();
    virtual void v9(void* a);
};

union W2 { unsigned long l; short h[2]; };         // a word copied through the stack as two shorts

union Byte40 {                                     // the byte at 0x40 as bit fields (MSB first: 0x80, 0x40, 0x20)
    unsigned char c;
    struct { unsigned char f80 : 1; unsigned char f40 : 1; unsigned char f20 : 1; unsigned char rest : 5; } f;
};

struct Flag8 { char pad[8]; unsigned char on; };  // byte at 0x8 of a static object (flag for the pool allocator)

extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook
extern char lbl_8049F800[];                        // vtable of the 0x10-word record (the 0x0 store)
extern char lbl_80497E64[];                        // vtable of the sub-object at +0x28
extern char lbl_80498D10[], lbl_80498DA0[], lbl_8049DC20[];   // vtables of the 0x18-byte object
extern Flag8 lbl_8053FDD0;                         // allocator selector (byte at 0x8)

extern "C" {
void* fn_80400B98();                                // pool allocation (no arguments)
void fn_803A00A8(void* a, void* b);
void fn_80412A9C(void* self, void* obj);
void fn_804071E8(void* p);
void fn_80407120(void* p);
unsigned long fn_804061C8(void* obj);
void* fn_804061E4(void* obj, unsigned long i);
void fn_804061EC(void* a, void* b, void* c);
void fn_80406E24(void* a, void* b);
void* fn_803EA0CC();                                // singleton dispatch (global registry)
long fn_803EA6CC(void* self, unsigned long arg);
void fn_803D91D8(void* a, void* b);
unsigned long fn_803AA9CC(void* obj);
void fn_803AA9FC(unsigned long* out, void* obj, long n);
void fn_803AA8B0(void* obj, long flag, void* p);
void fn_803AADDC(void* obj, long flag, unsigned long* p);
void fn_804136BC(void* a, void* v, void* src);
void fn_80413B04(void* a, void* b, void* c);
void fn_80413808(void* d, void* b, void* s);
void fn_80413350(void* a, void* b);
void fn_80413550(void* self);
}

// 0x8041304C: v5 of b on a->0x4, then v4 of b->0x8 with a (no sub-call)
extern "C" void fn_8041304C(void* a, void* b) {
    ((VT*)b)->v5(F(a, 0x4, void*));
    ((VT*)F(b, 0x8, void*))->v4(a);
}

// 0x804130B0 / 0x80413120 / 0x80413190 / 0x80413200 / 0x80413270 / 0x804132E0: the same, then fn_80413350(a, b)
extern "C" void fn_804130B0(void* a, void* b) {
    ((VT*)b)->v5(F(a, 0x4, void*));
    ((VT*)F(b, 0x8, void*))->v4(a);
    fn_80413350(a, b);
}
extern "C" void fn_80413120(void* a, void* b) {
    ((VT*)b)->v5(F(a, 0x4, void*));
    ((VT*)F(b, 0x8, void*))->v4(a);
    fn_80413350(a, b);
}
extern "C" void fn_80413190(void* a, void* b) {
    ((VT*)b)->v5(F(a, 0x4, void*));
    ((VT*)F(b, 0x8, void*))->v4(a);
    fn_80413350(a, b);
}
extern "C" void fn_80413200(void* a, void* b) {
    ((VT*)b)->v5(F(a, 0x4, void*));
    ((VT*)F(b, 0x8, void*))->v4(a);
    fn_80413350(a, b);
}
extern "C" void fn_80413270(void* a, void* b) {
    ((VT*)b)->v5(F(a, 0x4, void*));
    ((VT*)F(b, 0x8, void*))->v4(a);
    fn_80413350(a, b);
}
extern "C" void fn_804132E0(void* a, void* b) {
    ((VT*)b)->v5(F(a, 0x4, void*));
    ((VT*)F(b, 0x8, void*))->v4(a);
    fn_80413350(a, b);
}

// 0x80413350: if b->0x2c: tail call v4 of the sub-object at b+0x24 with a
extern "C" void fn_80413350(void* a, void* b) {
    if (F(b, 0x2c, long)) ((VT*)((char*)b + 0x24))->v4(a);
}

// 0x8041337C: v5 of b on a->0x4; v4 of b->0x14 with a; fn_80412A9C(a, b); then v4 of b->0x10 if it and its 0x8 are set
extern "C" void fn_8041337C(void* a, void* b) {
    ((VT*)b)->v5(F(a, 0x4, void*));
    ((VT*)F(b, 0x14, void*))->v4(a);
    fn_80412A9C(a, b);
    void* t = F(b, 0x10, void*);
    if (t) {
        if (F(t, 0x8, long)) ((VT*)t)->v4(a);
    }
}

// 0x80413418: eight dead branches to 0x80413438, then tail call v5 (same logic as fn_80413454)
// NONMATCHING: 46.7% the eight dead `b` instructions in front of the body are not reproduced
extern "C" void fn_80413418(void* a, void* b) {
    ((VT*)b)->v5(F(a, 0x4, void*));
}

// 0x80413454: tail call v5 of b on a->0x4
extern "C" void fn_80413454(void* a, void* b) {
    ((VT*)b)->v5(F(a, 0x4, void*));
}

// 0x80413470: constructor: vptr, two words, the sub-object vptr at 0x28, zeroed 0x2c/0x30; then fn_80413550(self)
extern "C" void* fn_80413470(void* self, void* p4, void* p5) {
    F(self, 0x0, void*) = lbl_8049F800;
    F(self, 0x4, void*) = p4;
    F(self, 0x8, void*) = p5;
    F(self, 0x28, void*) = lbl_80497E64;
    F(self, 0x2c, long) = 0;
    F(self, 0x30, long) = 0;
    fn_80413550(self);
    return self;
}

// 0x804134CC: deleting destructor: sub-object at +0x28 (vptr, fn_804071E8), then the delete hook if del > 0
// NONMATCHING: 96.6% the original keeps the member address (self+0x28) in r5 for the later call and stores the vptr through self; here it is folded into r3
extern "C" void* fn_804134CC(void* self, short del) {
    if (self) {
        void* sub = (char*)self + 0x28;
        if (sub) {
            F(self, 0x28, void*) = lbl_80497E64;
            fn_804071E8(sub);
        }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80413550: zero the words 0x0c..0x24, then tail call fn_80407120(self + 0x28)
extern "C" void fn_80413550(void* self) {
    F(self, 0xc, long) = 0;
    F(self, 0x10, long) = 0;
    F(self, 0x14, long) = 0;
    F(self, 0x18, long) = 0;
    F(self, 0x1c, long) = 0;
    F(self, 0x20, long) = 0;
    F(self, 0x24, long) = 0;
    fn_80407120((char*)self + 0x28);
}

// 0x80413578: zero 0x0c..0x24, fn_80407120(a + 0x28), v5 of b with a, returns a->0xc
extern "C" long fn_80413578(void* a, void* b) {
    F(a, 0xc, long) = 0;
    F(a, 0x10, long) = 0;
    F(a, 0x14, long) = 0;
    F(a, 0x18, long) = 0;
    F(a, 0x1c, long) = 0;
    F(a, 0x20, long) = 0;
    F(a, 0x24, long) = 0;
    fn_80407120((char*)a + 0x28);
    ((VT*)b)->v5(a);
    return F(a, 0xc, long);
}

// 0x804135F0: if a->0x8->0x10: a->0x24 = 0; v5 of that object with a; fn_803A00A8(a->4, a->0x24);
//             then v9 with a->4 on every element of the array (data at 0x4, count at 0x8) of a->0x24
// NONMATCHING: 99.4% loop registers: the original keeps the element count in r31 and the byte offset in r30
extern "C" void fn_804135F0(void* a) {
    void* t = F(a, 0x8, void*);
    if (F(t, 0x10, void*)) {
        F(a, 0x24, long) = 0;
        ((VT*)F(t, 0x10, void*))->v5(a);
        fn_803A00A8(F(a, 0x4, void*), F(a, 0x24, void*));
        unsigned long n = F(F(a, 0x24, void*), 0x8, unsigned long);
        for (unsigned long i = 0; i < n; i++) {
            void* e = ((void**)F(F(a, 0x24, void*), 0x4, void*))[i];
            ((VT*)e)->v9(F(a, 0x4, void*));
        }
    }
}

// 0x804136B0: tail call fn_80413B04(a, a->0x4, a->0x8)
extern "C" void fn_804136B0(void* a) {
    fn_80413B04(a, F(a, 0x4, void*), F(a, 0x8, void*));
}

// 0x804136BC: v7 of v with src; fn_80413B04(a, v, src); a->0x10 = v->0x14; v5 of src->0x14 with a;
//             if src->0x10: a->0x24 = 0, v5 of src->0x10 with a, fn_803A00A8(v, a->0x24), v9 with v on each element;
//             then for i < src->0x1c: a->0x14 = 0, v5 of src->0x18[i] with a, fn_803D91D8(v, a->0x14)
// NONMATCHING: 94.6% prologue: the original uses _savegpr_25 (seven registers), here stmw; loop counter registers differ
extern "C" void fn_804136BC(void* a, void* v, void* src) {
    ((VT*)v)->v7(src);
    fn_80413B04(a, v, src);
    F(a, 0x10, void*) = F(v, 0x14, void*);
    ((VT*)F(src, 0x14, void*))->v5(a);
    if (F(src, 0x10, void*)) {
        F(a, 0x24, long) = 0;
        ((VT*)F(src, 0x10, void*))->v5(a);
        fn_803A00A8(v, F(a, 0x24, void*));
        unsigned long n = F(F(a, 0x24, void*), 0x8, unsigned long);
        for (unsigned long i = 0; i < n; i++) {
            void* e = ((void**)F(F(a, 0x24, void*), 0x4, void*))[i];
            ((VT*)e)->v9(v);
        }
    }
    long n2 = F(src, 0x1c, long);
    for (long i = 0; i < n2; i++) {
        F(a, 0x14, long) = 0;
        void* e = ((void**)F(src, 0x18, void*))[i];
        ((VT*)e)->v5(a);
        fn_803D91D8(v, F(a, 0x14, void*));
    }
}

// 0x80413808: copies the record s into block b (words, float, shorts, the W2 word at 0x1c, bytes 0x58/0x59,
// the bit fields of the byte at 0x40); d is not used
// NONMATCHING: 94.1% bit-field byte at 0x40: the original reuses the source pointer register (r5) for the source byte
extern "C" void fn_80413808(void* d, void* b, void* s) {
    F(b, 0x10, unsigned long) = F(s, 0x10, unsigned long);
    F(b, 0x8, unsigned long) = F(s, 0x8, unsigned long);
    F(b, 0x18, float) = F(s, 0x18, float);
    { W2 u; u.l = F(s, 0x1c, unsigned long); F(b, 0x1c, short) = u.h[0]; F(b, 0x1e, short) = u.h[1]; }
    F(b, 0x24, short) = F(s, 0x24, short);
    F(b, 0x26, short) = F(s, 0x26, short);
    F(b, 0x28, short) = F(s, 0x28, short);
    F(b, 0x2a, short) = F(s, 0x2a, short);
    F(b, 0x44, unsigned long) = F(s, 0x44, unsigned long);
    F(b, 0x48, unsigned long) = F(s, 0x48, unsigned long);
    F(b, 0x4c, unsigned long) = F(s, 0x4c, unsigned long);
    F(b, 0x50, unsigned long) = F(s, 0x50, unsigned long);
    F(b, 0x38, float) = F(s, 0x38, float);
    F(b, 0x3c, float) = F(s, 0x3c, float);
    F(b, 0x30, float) = F(s, 0x30, float);
    F(b, 0x34, float) = F(s, 0x34, float);
    F(b, 0x54, unsigned long) = F(s, 0x54, unsigned long);
    { int t = F(s, 0x58, signed char); F(b, 0x58, signed char) = t; }
    { int t = F(s, 0x59, signed char); F(b, 0x59, signed char) = t; }
    Byte40 sv; sv.c = F(s, 0x40, unsigned char);
    Byte40 dv; dv.c = F(b, 0x40, unsigned char);
    dv.f.f80 = sv.f.f80;
    dv.f.f40 = sv.f.f40;
    dv.f.f20 = sv.f.f20;
    F(b, 0x40, unsigned char) = dv.c;
}

// 0x804138F0: v7 of a with b; then for each of the sub-records at b+0x54/0x70/0x8c/0xa8 whose flag word
// (0x5c/0x78/0x94/0xb0) is set: d->0x20 = a + offset, and v5 of (b + offset) with d
extern "C" void fn_804138F0(void* d, void* a, void* b) {
    ((VT*)a)->v7(b);
    if (F(b, 0x5c, long)) {
        F(d, 0x20, void*) = (char*)a + 0x54;
        ((VT*)((char*)b + 0x54))->v5(d);
    }
    if (F(b, 0x78, long)) {
        F(d, 0x20, void*) = (char*)a + 0x70;
        ((VT*)((char*)b + 0x70))->v5(d);
    }
    if (F(b, 0x94, long)) {
        F(d, 0x20, void*) = (char*)a + 0x8c;
        ((VT*)((char*)b + 0x8c))->v5(d);
    }
    if (F(b, 0xb0, long)) {
        F(d, 0x20, void*) = (char*)a + 0xa8;
        ((VT*)((char*)b + 0xa8))->v5(d);
    }
}

// 0x804139F8: fn_80413B04(d, a, b) after a->v7(b); copies a->0x1c, a->0x18 (half), d->0x18 = a->0x14;
//             v5 of b->0x14 with d; if b->0x10: d->0x24 = 0, v5 of b->0x10 with d, fn_803A00A8(a, d->0x24),
//             v9 with a on each element of d->0x24
// NONMATCHING: 94.8% prologue: the original uses _savegpr_27 (five registers), here stmw; loop counter registers differ
extern "C" void fn_804139F8(void* d, void* a, void* b) {
    ((VT*)a)->v7(b);
    fn_80413B04(d, a, b);
    F(a, 0x1c, long) = F(b, 0x1c, long);
    F(a, 0x18, unsigned short) = F(b, 0x18, unsigned short);
    F(d, 0x18, long) = F(a, 0x14, long);
    ((VT*)F(b, 0x14, void*))->v5(d);
    if (F(b, 0x10, void*)) {
        F(d, 0x24, long) = 0;
        ((VT*)F(b, 0x10, void*))->v5(d);
        fn_803A00A8(a, F(d, 0x24, void*));
        unsigned long n = F(F(d, 0x24, void*), 0x8, unsigned long);
        for (unsigned long i = 0; i < n; i++) {
            void* e = ((void**)F(F(d, 0x24, void*), 0x4, void*))[i];
            ((VT*)e)->v9(a);
        }
    }
}

// 0x80413B04: for each of the n = fn_804061C8(c) children e of c: fn_80407120(a + 0x28), v5 of e with a,
//             fn_804061EC(b, e + 4, a + 0x28)
// NONMATCHING: 83.7% the original recomputes a+0x28 at each call (six saved registers, _savegpr_26); here it is hoisted (seven registers, stmw)
extern "C" void fn_80413B04(void* a, void* b, void* c) {
    unsigned long n = fn_804061C8(c);
    for (unsigned long i = 0; i < n; i++) {
        void* e = fn_804061E4(c, i);
        fn_80407120((char*)a + 0x28);
        ((VT*)e)->v5(a);
        fn_804061EC(b, (char*)e + 4, (char*)a + 0x28);
    }
}

// 0x80413B9C: kind = b->0xc. Kinds 0x11 / 0x12 / 0x15 create a 0x18-byte object (vtables 0x80498D10, 0x80498DA0,
// 0x8049DC20 via the allocator selected by lbl_8053FDD0.on or the Magma hook), store it at a->0x30 with kind at
// a->0x2c and b->0x10 in r28; then (object, b->0x10) v7, a size query and a copy/append with the object.
// Other kinds: fn_80406E24(a + 0x28, b + 8) and nothing else.
#define TIMING_MAKE(K)                                                                  \
    {                                                                                   \
        if (lbl_8053FDD0.on) obj = fn_80400B98();                                       \
        else obj = lbl_8054DA18(0x18, 0);                                               \
        if (obj) {                                                                      \
            F(obj, 0x0, void*) = lbl_80498D10;                                          \
            F(obj, 0x0, void*) = lbl_80498DA0;                                          \
            F(obj, 0x0, void*) = lbl_8049DC20;                                          \
            F(obj, 0x4, long) = 0;                                                      \
            F(obj, 0x8, long) = 0;                                                      \
            F(obj, 0xc, long) = 0;                                                      \
            F(obj, 0x10, long) = 0;                                                     \
            F(obj, 0x14, unsigned char) = 0;                                            \
        }                                                                               \
        fn_804071E8((char*)a + 0x28);                                                   \
        F(a, 0x2c, long) = K;                                                           \
        F(a, 0x30, void*) = obj;                                                        \
        r28 = F(b, 0x10, void*);                                                        \
    }

extern "C" void fn_80413B9C(void* a, void* b) {
    void* obj = 0;
    void* r28 = 0;
    long kind = F(b, 0xc, long);
    switch (kind) {
    case 0x11: TIMING_MAKE(0x11) break;
    case 0x12: TIMING_MAKE(0x12) break;
    case 0x15: TIMING_MAKE(0x15) break;
    default: fn_80406E24((char*)a + 0x28, (char*)b + 0x8); break;
    }
    if (obj) {
        ((VT*)obj)->v7(r28);
        if (fn_803AA9CC(obj) > 1) {
            unsigned long t1;
            fn_803AA9FC(&t1, obj, 1);
            if (t1 == F(F(a, 0x8, void*), 0x8, unsigned long)) {
                if (F(obj, 0x14, unsigned char)) {
                    fn_803AA8B0(obj, 1, F(a, 0x4, void*));
                } else {
                    unsigned long t2 = F(F(a, 0x4, void*), 0x8, unsigned long);
                    fn_803AADDC(obj, 1, &t2);
                }
            }
        }
    }
}

// 0x80413E6C / 0x80413EE0: v0 of b->0x14 (with b), fn_803EA6CC(singleton, value) -> d->0xc, fn_804136BC(d, r, b)
extern "C" void fn_80413E6C(void* d, void* b) {
    long v = ((VT*)F(b, 0x14, void*))->v0(b);
    void* sg = fn_803EA0CC();
    long r = fn_803EA6CC(sg, v);
    F(d, 0xc, long) = r;
    fn_804136BC(d, (void*)r, b);
}
extern "C" void fn_80413EE0(void* d, void* b) {
    long v = ((VT*)F(b, 0x14, void*))->v0(b);
    void* sg = fn_803EA0CC();
    long r = fn_803EA6CC(sg, v);
    F(d, 0xc, long) = r;
    fn_804136BC(d, (void*)r, b);
}
