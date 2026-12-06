// Magma widget packet D0619 (0x803A9694-0x803A9A84, speed mode = default "magma" profile).
// Class-id getter, deleting destructors, virtual-dispatch wrappers and one static class-descriptor getter.
// Each C<n> class declares the vtable slots up to n with dummy names (p0..): the slot called in a function is
// declared with the argument list of that call (slot k is at vptr + 8 + 4k, the header is two words).

extern unsigned long lbl_80550FA8;                // class id of this widget class
extern void (*lbl_8054DA1C)(void*);               // Magma operator delete hook (called through a pointer)
extern char lbl_8053FB90[];                       // static class descriptor

#define VSLOT(obj, off) ((*(void***)(obj))[(off) / 4])

struct C2  { virtual void p0(); virtual void p1(); virtual long s2(); };
struct C4  { virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
             virtual void s4(long, long, long, void*); };
struct C5  { virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4();
             virtual void s5(void*, void*, long, void*); };
struct C6P { virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5();
             virtual void* s6(); };
struct C6A { virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5();
             virtual void s6(long, void*); };
struct C7  { virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5();
             virtual void p6(); virtual void s7(long, void**, void*); };
struct C8  { virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5();
             virtual void p6(); virtual void p7(); virtual void* s8(); };
struct C9  { virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5();
             virtual void p6(); virtual void p7(); virtual void p8(); virtual void* s9(long, void*); };
struct C10 { virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5();
             virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual long s10(void*); };

extern "C" {
void fn_803A8DB8(void* self, short del);          // base-class deleting destructor
void fn_802A5A10(void* p);                        // operator delete
}

// 0x803A9694: class id getter
extern "C" unsigned long fn_803A9694() { return lbl_80550FA8; }

// 0x803A969C: scalar deleting destructor (base destructor, then Magma delete hook)
extern "C" void* fn_803A969C(void* self, short del) {
    if (self) {
        fn_803A8DB8(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A9708: self->v6()->v4(a, b, c, self)
extern "C" void fn_803A9708(void* self, long a, long b, long c) {
    C4* x = (C4*)((C6P*)self)->s6();
    x->s4(a, b, c, self);
}

// NONMATCHING: 99.7% the original loads x's vptr into r12 after the argument moves; the compiler uses r7 (the call is through
// the vtable of x with this = self, which no C++ virtual call expresses)
// 0x803A9784: x = arg1->v6(); then slot 5 of x's vtable called with this = self: (self, x, arg2, arg1)
extern "C" void fn_803A9784(void* self, void* arg1, long arg2) {
    void* x = ((C6P*)arg1)->s6();
    typedef void (*Fn)(void*, void*, long, void*);
    Fn fn = (Fn)VSLOT(x, 0x1c);
    fn(self, x, arg2, arg1);
}

// 0x803A97F8: x = self->v6(); unsigned out; x->v7(arg1, &out, self); return out
extern "C" void* fn_803A97F8(void* self, long arg1) {
    C7* x = (C7*)((C6P*)self)->s6();
    void* out;
    x->s7(arg1, &out, self);
    return out;
}

// 0x803A985C: x = self->v6(); x->v6(arg1, self)
extern "C" void fn_803A985C(void* self, long arg1) {
    C6A* x = (C6A*)((C6P*)self)->s6();
    x->s6(arg1, self);
}

// 0x803A98B8: x = self->v6(); y = x->v9(arg1, self); return y ? y->v2() | 1 : 0
extern "C" long fn_803A98B8(void* self, long arg1) {
    void* x = ((C6P*)self)->s6();
    void* y = ((C9*)x)->s9(arg1, self);
    if (!y) return 0;
    long r = ((C2*)y)->s2();
    return r | 1;
}

// 0x803A9938: deleting destructor without a base call (operator delete when del > 0)
extern "C" void* fn_803A9938(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803A997C: same shape as fn_803A9938 (a second class of the same kit)
extern "C" void* fn_803A997C(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803A99C0 / 0x803A99CC: address of the static class descriptor
extern "C" void* fn_803A99C0() { return &lbl_8053FB90; }
extern "C" void* fn_803A99CC() { return &lbl_8053FB90; }

// 0x803A99D8: returns 0
extern "C" void* fn_803A99D8() { return 0; }

// 0x803A99E0: empty (virtual hook with no behaviour)
extern "C" void fn_803A99E0() {}

// 0x803A99E4: if (self->v8()) { if (self->v8() == arg1) return 1; return self->v8()->v10(arg1); } return 0
extern "C" long fn_803A99E4(void* self, void* arg1) {
    if (((C8*)self)->s8()) {
        if (((C8*)self)->s8() == arg1) return 1;
        void* y = ((C8*)self)->s8();
        return ((C10*)y)->s10(arg1);
    }
    return 0;
}
