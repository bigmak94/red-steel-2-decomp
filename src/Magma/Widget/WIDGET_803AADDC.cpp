#pragma use_lmw_stmw off        // the speed-mode functions save 5+ registers with _savegpr_N (not stmw)
#pragma function_align 4        // the original has no loop alignment nops
// Magma widget packet D0623 (speed mode = default "magma" profile, no mode header).
// A binary-heap-like slot array (children of node i at 2i+1 / 2i+2): array pointer at +4, count at +8, extra
// pointer at +0x10, flag byte at +0x14 (when set, every slot value is read through a keyed lookup).
// Ref-counted handles (vtable at +0, count at +4, release = vtable slot 0 with delete flag 1).
// Matching notes: the keyed slot read is an inline function (SlotGet) whose lookup key is a temporary of an `&&`
// expression (guarded destructor flag) and a local of the second block; handles/keys are classes with an inline
// release so the null test around the delete stays as in the asm. Index arithmetic (2i+1, 2i+2, i-1) goes through
// tiny inline helpers: written inline it is folded (the original shows the unfolded subi/slwi/addi chain).

struct Tree {
    long unk0;
    void** unk4;
    unsigned long unk8;
    void* unkC;
    void* unk10;
    unsigned char unk14;
};

// vector-like buffer: data at +0, count at +4, capacity at +8
struct Vec {
    void** data;
    unsigned long count;
    unsigned long cap;
};

// ref-counted object: vtable slot 0 = deleting destructor, slot 8 = value accessor
struct SlotVal {
    virtual void* dtor(long del);
    long refs;
    virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7();
    virtual long* get();
};

// smart pointer to a SlotVal (inline release: the null test around the delete is kept as in the asm)
struct SlotHnd {
    SlotVal* p;
    ~SlotHnd() { if (p) { if (p->refs <= 1) { if (p) p->dtor(1); } else p->refs = p->refs - 1; } }
};

extern "C" void fn_803F3404(SlotHnd* out, long kind, void* type);   // makes a handle into *out

// lookup key: handle, kind (2), id (-1), flag (0); the generated destructor releases the handle
struct SlotKey {
    SlotHnd h;
    long kind;
    long id;
    unsigned char flag;
    SlotKey(void* type) {
        {
            SlotHnd a;
            fn_803F3404(&a, 2, type);
            h.p = a.p;
            if (h.p) h.p->refs = h.p->refs + 1;
        }
        kind = 2;
        id = -1;
        flag = 0;
    }
};

// slot object: vtable slot 12 (offset 0x38) returns the keyed value handle through a hidden pointer
struct SlotObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual SlotHnd get(const SlotKey& k);
};

// by-value wrapper of a slot value passed by reference to the combine functions
struct SlotArg {
    void* v;
    SlotArg(void* x) : v(x) {}
};

extern "C" {
void fn_803A12E0();                                        // length_error path (fprintf + abort)
long fn_803A98B8(void* obj, const SlotKey& key);
long fn_803D9310(void* obj, const SlotArg& v);
long fn_803C9F28(void* obj, const SlotArg& v);
void* fn_803E36D0(void* obj, const SlotArg& v);
void** fn_803AA4A8(long type, const SlotArg& v);
void** fn_803AE11C(void* obj, const SlotArg& v);
long fn_8040132C(void* obj, long id);
void fn_803AB42C(Tree* self, long from);
long fn_803AB7DC(Tree* self, unsigned long* a1, unsigned long* a2);
long fn_803AB458(Tree* self, unsigned long* a1, unsigned long* a2);
long fn_803ABB94(Tree* self);
unsigned long fn_803AC158(Vec* self, unsigned long n);
void* fn_803AC230(Vec* self, short del);
void fn_803AC2B0(Vec* self, unsigned long n, unsigned char* flag);
void fn_803ABEE4(Vec* self, unsigned long n, void* const* val);
void* fn_804008CC(void* self, long del);
void fn_8040085C(void* self, long size, long count, long a, long b);
void fn_804012AC(void* self);
void fn_80402030(void* self);
void fn_804012E8(void* self, long del);
void fn_802A5A10(void* p);
void* __register_global_object(void* obj, void* dtor, void* chain);
int fprintf(void* stream, const char* fmt, ...);
void abort();
void* fn_803AC43C(void* self, short del);
void* fn_803AC4A8(void* self, short del);
}

extern void (*lbl_8054DA1C)(void*);                       // delete hook (called through the pointer)
extern void* (*lbl_8054DA18)(unsigned long, void*);       // new hook
extern char lbl_80544948[0x10];                           // allocator object word (address taken, loaded)
extern char lbl_80498EF0[];                               // rodata: vtable area (+0x14) and message string
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_80498ED8[], lbl_80498EC8[];
extern char lbl_8053FDB8[], lbl_8053FDC4[], lbl_8054D888, lbl_8054EC78;
extern void* lbl_8054EC7C;                                // registrar object (vptr word)
extern char lbl_8053FDD0[0x18];                          // second static object (vptr word first)
extern char lbl_8054EE20;                                 // key type descriptor (small data)
extern long lbl_8054EE70;                                 // shared zero word
extern long lbl_8054EB10;                                 // word holding a table pointer, +0x80 used
extern long lbl_80550FD8;
extern char __files[];

// static class object (0x15 bytes): vptr, name-ish word, zero word, id word, five flag bytes
struct ClassObj {
    void* vptr;
    void* p4;
    long p8;
    void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassObj lbl_8053FDA0;

// slot accessor (returns a reference: an assignment through it loads the array pointer before the right side)
inline void*& SlotAt(Tree* t, unsigned long i) { return t->unk4[i]; }

inline unsigned long SlotPrev(unsigned long i) { return i - 1; }
inline unsigned long SlotLeft(unsigned long i) { return i * 2 + 1; }
inline unsigned long SlotRight(unsigned long i) { return i * 2 + 2; }

// value of a keyed accessor object (shared zero word when it has none)
inline long* SlotValPtr(const SlotHnd& r) {
    long* p = r.p->get();
    if (p == 0) p = &lbl_8054EE70;
    return p;
}

// slot value: the raw slot, or (flag set) the value looked up through the slot's keyed accessor
inline void* SlotGet(Tree* t, unsigned long idx) {
    long v;
    if (t->unk14 != 0) {
        v = t->unk4[idx] != 0 && (fn_803A98B8(t->unk4[idx], SlotKey(&lbl_8054EE20)) & 1);
        if (v) {
            v = *SlotValPtr(((SlotObj*)t->unk4[idx])->get(SlotKey(&lbl_8054EE20)));
        } else {
            v = 0;
        }
    } else {
        v = (long)t->unk4[idx];
    }
    return (void*)v;
}

// 0x803AADDC: tree->slot[idx] = *val
extern "C" void fn_803AADDC(Tree* t, unsigned long idx, void** val) {
    t->unk4[idx] = *val;
}

// 0x803AADF0: seed the slot array: slot 0 from the argument (or a lookup of its value), slot 1 from slot 0's value, then
// the rest of the array through fn_803AB7DC / fn_803AB458 (counters in memory); on any failure clear all slots.
// NONMATCHING: 99.5% (the original reloads t->unk4 at the start of both branches of the second slot read, two lwz; the
// compiler reuses the load of the preceding null test here)
extern "C" long fn_803AADF0(Tree* t, void** arg1) {
    if (t->unk8 == 0) {
        t->unk14 = 1;
        return 1;
    }
    void* v28 = SlotGet(t, 0);
    if (v28 != 0) {
        if (v28 == arg1[2]) {
            SlotAt(t, 0) = (void*)arg1;
        } else {
            SlotAt(t, 0) = (void*)fn_803AA4A8(lbl_8054EB10 + 0x80, SlotArg(v28));
        }
        if (t->unk4[0] != 0) {
            unsigned long sp2C = 0;
            unsigned long sp28 = 0;
            void* v4 = SlotGet(t, 1);
            if (v4 != 0) {
                void** ins = fn_803AE11C(t->unk4[0], SlotArg(v4));
                if (ins != 0) {
                    t->unk4[1] = (void*)ins;
                    sp2C += 1;
                    long r = 1;
                    if (t->unk8 > 2U) {
                        r = fn_803AB7DC(t, &sp2C, &sp28);
                    }
                    t->unk14 = 1;
                    return r;
                }
            }
        }
    }
    fn_803AB42C(t, 0);
    t->unk14 = 1;
    return 0;
}

// MSL length_error path without exceptions: message to stderr (FILE table + 0xA0), then abort. The literal is a
// parameter of an inline function (the message address is built before the stderr address, as in the original).
inline void SlotLengthError(const char* msg) {
    fprintf((void*)(__files + 0xa0), msg);
    abort();
}

// 0x803AB42C: clear slots from `from` up to the count
extern "C" void fn_803AB42C(Tree* t, long from) {
    for (long i = from; i < t->unk8; i++) {
        t->unk4[i] = 0;
    }
}

// 0x803AB7DC: mirror of fn_803AB458 for the right child of node *a2.
// Defined BEFORE fn_803AB458 (out of address order): the original calls each other out of line; with 7DC first, 458 is
// not inlined into it (and 458 still calls 7DC with a bl).
extern "C" long fn_803AB7DC(Tree* t, unsigned long* a1, unsigned long* a2) {
    unsigned long idx = SlotRight(*a2);
    long r29 = 0;
    void* v = SlotGet(t, idx);
    if (v != 0) {
        r29 = fn_803C9F28(t->unk4[SlotLeft(*a1 - 1)], SlotArg(v));
    }
    if (r29 != 0) {
        t->unk4[idx] = (void*)r29;
        *a2 += 1;
        if (idx + 1 == t->unk8 - 1 && fn_8040132C(t->unk10, lbl_80550FD8) != 0) {
            return fn_803ABB94(t);
        }
        if (SlotLeft(*a1) < t->unk8) {
            return fn_803AB458(t, a1, a2);
        }
        return 1;
    }
    fn_803AB42C(t, idx);
    return 0;
}

// 0x803AB458: fill the left child of node *a1 from the parent pair, then continue with the right child
extern "C" long fn_803AB458(Tree* t, unsigned long* a1, unsigned long* a2) {
    unsigned long idx = SlotLeft(*a1);
    void* v = SlotGet(t, idx);
    if (v == 0) {
        return 0;
    }
    void* r3 = fn_803E36D0(t->unk4[SlotRight(*a2 - 1)], SlotArg(v));
    if (r3 != 0) {
        t->unk4[idx] = r3;
        *a1 += 1;
        if (SlotRight(*a2) < t->unk8) {
            return fn_803AB7DC(t, a1, a2);
        }
        return 1;
    }
    fn_803AB42C(t, idx);
    return 0;
}

// 0x803ABB94: last slot of the array from the previous slot
extern "C" long fn_803ABB94(Tree* t) {
    long r30 = 0;
    unsigned long last = t->unk8 - 1;
    void* v = SlotGet(t, last);
    if (v != 0) {
        void* o = t->unk4[SlotPrev(last)];
        r30 = fn_803D9310(o, SlotArg(v));
    }
    t->unk4[last] = (void*)r30;
    return r30 != 0;
}

// 0x803ABE98: append one value (reserve one slot, then fill one copy)
extern "C" void fn_803ABE98(Vec* self, void** val) {
    fn_803AC158(self, 1);
    fn_803ABEE4(self, 1, val);
}

// 0x803AC158: new capacity for growing by n elements (length_error when n exceeds the room left); defined before
// fn_803ABEE4 so that one inlines it (the out-of-line copy follows in the object)
extern "C" unsigned long fn_803AC158(Vec* self, unsigned long n) {
    unsigned long cap = self->cap;
    if (n > 0x3FFFFFFFUL - cap) {
        fn_803A12E0();
    }
    if (cap < 0x15555555UL) {
        unsigned long t = (3 * (cap + 1)) / 5;
        unsigned long* m = (t < n) ? &n : &t;
        return cap + *m;
    }
    if (cap < 0x2AAAAAAAUL) {
        unsigned long t = (cap + 1) >> 1;
        unsigned long* m = (t < n) ? &n : &t;
        return cap + *m;
    }
    return 0x3FFFFFFFUL;
}

// temporary vector of the realloc path: data/count/cap as Vec, a pointer to the owner's capacity, the old count
struct VecBuf {
    Vec v;
    unsigned long* capref;
    unsigned long old;
};

// 0x803ABEE4: realloc + append n copies of *val (old elements copied backward, then swap and destroy the old buffer)
extern "C" void fn_803ABEE4(Vec* self, unsigned long n, void* const* val) {
    VecBuf tmp;
    tmp.v.data = 0;
    tmp.v.count = 0;
    tmp.v.cap = 0;
    tmp.capref = &self->cap;
    tmp.old = 0;
    unsigned long newcap = fn_803AC158(self, self->count + n - self->cap);
    unsigned char flag = 0;
    fn_803AC2B0(&tmp.v, newcap, &flag);
    tmp.old = self->count;
    void** dst = tmp.v.data + tmp.old + tmp.v.count;
    unsigned long cnt = n;
    for (; cnt > 0; cnt--, dst++) {
        *dst = *val;
    }
    tmp.v.count += n;
    void** last;
    void** first = self->data;
    last = first + self->count;
    dst = tmp.v.data + tmp.old;
    while (last > first) {
        last--;
        dst--;
        if (dst != 0) {
            *dst = *last;
        }
        tmp.old--;
        tmp.v.count++;
    }
    self->count = 0;
    unsigned long ocap = self->cap;
    self->cap = tmp.v.cap;
    tmp.v.cap = ocap;
    void** odata = self->data;
    self->data = tmp.v.data;
    tmp.v.data = odata;
    self->count = tmp.v.count;
    tmp.v.count = 0;
    fn_803AC230(&tmp.v, -1);
}

// 0x803AC230: vector destructor body (clear count, free data through the hook, delete when del > 0)
extern "C" void* fn_803AC230(Vec* self, short del) {
    if (self) {
        self->count = 0;
        if (self) {
            if (self->data) {
                self->count = 0;
                lbl_8054DA1C(self->data);
            }
        }
        if (del > 0) {
            fn_802A5A10(self);
        }
    }
    return self;
}

// 0x803AC2B0: allocate n element slots through the new hook; sets data and capacity
// NONMATCHING: 91.4% (fprintf call: the original builds the message address (r4) before the stderr address (r3);
// the compiler emits the two constant addresses in parameter order; same quirk as fn_803A12E0 in the ACTION files)
extern "C" void fn_803AC2B0(Vec* self, unsigned long n, unsigned char* flag) {
    if (n > 0x3FFFFFFFUL) {
        SlotLengthError("vector length error");
    }
    void* p = lbl_8054DA18(n * 4, *(void**)lbl_80544948);
    self->data = (void**)p;
    self->cap = n;
}

// 0x803AC334: static initialiser of the TU (two class objects and their registrations)
extern "C" void fn_803AC334() {
    lbl_8053FDA0.vptr = lbl_80498EF0 + 0x14;
    lbl_8053FDA0.p4 = (void*)&lbl_8054D888;
    lbl_8053FDA0.p8 = 0;
    lbl_8053FDA0.pC = (void*)&lbl_8054EC78;
    lbl_8053FDA0.b10 = 1;
    lbl_8053FDA0.b11 = 0;
    lbl_8053FDA0.b12 = 0;
    lbl_8053FDA0.b13 = 0;
    lbl_8053FDA0.b14 = 0;
    fn_804012AC(&lbl_8054EC7C);
    lbl_8054EC7C = (void*)lbl_80497EA0;
    fn_80402030(&lbl_8054EC7C);
    lbl_8054EC7C = (void*)lbl_80498DE8;
    fn_80402030(&lbl_8054EC7C);
    lbl_8054EC7C = (void*)lbl_80498ED8;
    fn_80402030(&lbl_8054EC7C);
    __register_global_object(&lbl_8054EC7C, (void*)fn_803AC4A8, lbl_8053FDB8);
    fn_8040085C(lbl_8053FDD0, 0x18, 1, 0, 0);
    *(void**)lbl_8053FDD0 = (void*)lbl_80498EC8;
    __register_global_object(lbl_8053FDD0, (void*)fn_803AC43C, lbl_8053FDC4);
}

// 0x803AC43C: deleting destructor (base destructor, then delete when del > 0)
extern "C" void* fn_803AC43C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) {
            lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803AC4A8: destructor of the registrar object (nested checks, base destructor, then delete when del > 0)
extern "C" void* fn_803AC4A8(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                fn_804012E8(self, 0);
            }
        }
        if (del > 0) {
            fn_802A5A10(self);
        }
    }
    return self;
}

// 0x803AC50C / 0x803AC518: address of the static class object
extern "C" void* fn_803AC50C() { return &lbl_8053FDA0; }
extern "C" void* fn_803AC518() { return &lbl_8053FDA0; }
