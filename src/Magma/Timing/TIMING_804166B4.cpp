// Magma timing-strategy TU (packet D0779, speed mode = default "magma" profile, no extra header).
// Counter bumps of the timing-strategy members, the class constructor, and the helpers that walk the object
// lists (0x804169B8-0x80416B64). The helpers are defined after their callers, as in the original (a small
// function defined earlier in the file would be inlined into its callers).

struct VT0 {                                    // this-only virtual calls (slot n at offset 8+4n: 2 header words)
    virtual void* s0();
    virtual void* s1();
    virtual void* s2();
    virtual void* s3();
    virtual void* s4();
    virtual void* s5();
    virtual void* s6();
    virtual void* s7();
    virtual void* s8();
    virtual void* s9();
    virtual void* s10();
    virtual void* s11();
    virtual void* s12();
    virtual void* s13();
    virtual void* s14();
    virtual void* s15();
    virtual void* s16();
    virtual void* s17();
    virtual void* s18();
    virtual void* s19();
    virtual void* s20();
    virtual void* s21();
    virtual void* s22();
    virtual void* s23();
    virtual void* s24();
    virtual void* s25();
    virtual void* s26();
    virtual void* s27();
    virtual void* s28();
    virtual void* s29();
    virtual void* s30();
    virtual void* s31();
    virtual void* s32();
    virtual void* s33();
    virtual void* s34();
    virtual void* s35();
    virtual void* s36();
    virtual void* s37();
    virtual void* s38();
};
struct VT1 {                                    // slot 4 takes one argument
    virtual void* s0();
    virtual void* s1();
    virtual void* s2();
    virtual void* s3();
    virtual void* s4(void*);
};

extern char lbl_8049FE10[];                        // vtable of the timing-strategy class (vptr value)
extern void* lbl_805510E8;                         // object pointers (small data)
extern void* lbl_80551100;
extern void* lbl_80551108;
extern void* lbl_80551110;
extern void* lbl_80551158;

extern "C" {
void fn_80416BB8(void* self);                      // base constructor (member block at +8)
void fn_803A8F74(void* self, void* a, void* b);    // notify with two values
void fn_803E2984(void* stack, long n);             // pops n entries from a local stack
unsigned char fn_80402010();                       // reads a byte global (lbl_8054DA20)
void fn_804169B8(unsigned char* self);             // member step (defined below)
void fn_804169C0(unsigned char* self, void* obj);  // object step (defined below)
void fn_804169CC(unsigned char* self, unsigned char* other);   // pointer-list step (defined below)
}

// 0x804166B4-0x80416724: increment a 32-bit counter member
extern "C" void fn_804166B4(unsigned char* self) { *(long*)(self + 0xf8) += 1; }
extern "C" void fn_804166C4(unsigned char* self) { *(long*)(self + 0xfc) += 1; }
extern "C" void fn_804166D4(unsigned char* self) { *(long*)(self + 0x100) += 1; }
extern "C" void fn_804166E4(unsigned char* self) { *(long*)(self + 0x80) += 1; }
extern "C" void fn_804166F4(unsigned char* self) { *(long*)(self + 0xc8) += 1; }
extern "C" void fn_80416704(unsigned char* self) { *(long*)(self + 0xd4) += 1; }
extern "C" void fn_80416714(unsigned char* self) { *(long*)(self + 0xd8) += 1; }
extern "C" void fn_80416724(unsigned char* self) { *(long*)(self + 0xdc) += 1; }

// 0x80416734: constructor: vptr, counter 0, base block at +8, then the member step; returns self
extern "C" void* fn_80416734(unsigned char* self) {
    *(void**)self = lbl_8049FE10;
    *(long*)(self + 4) = 0;
    fn_80416BB8(self + 8);
    fn_804169B8(self);
    return self;
}

// 0x80416784: forward to virtual slot 6 of other->0x14 with self as the argument (tail call)
extern "C" void* fn_80416784(unsigned char* self, unsigned char* other) {
    void* obj = *(void**)(other + 0x14);
    return ((VT1*)obj)->s4(self);
}

// 0x804167A0 / 0x804167B0: virtual calls with this only (tail calls)
extern "C" void* fn_804167A0(unsigned char* self) { return ((VT0*)self)->s25(); }
extern "C" void* fn_804167B0(unsigned char* self) { return ((VT0*)self)->s36(); }

// 0x804167C0 / 0x80416820 / 0x80416870: member step, object list, then the pointer list at +0x24
extern "C" void fn_804167C0(unsigned char* self, unsigned char* other) {
    fn_804169B8(self);
    fn_804169C0(self, lbl_805510E8);
    fn_804169CC(self, other + 0x24);
}

// 0x80416810: virtual call with this only (tail call)
extern "C" void* fn_80416810(unsigned char* self) { return ((VT0*)self)->s13(); }

extern "C" void fn_80416820(unsigned char* self, unsigned char* other) {
    fn_804169B8(self);
    fn_804169C0(self, lbl_80551100);
    fn_804169CC(self, other + 0x24);
}
extern "C" void fn_80416870(unsigned char* self, unsigned char* other) {
    fn_804169B8(self);
    fn_804169C0(self, lbl_80551108);
    fn_804169CC(self, other + 0x24);
}

// 0x804168C0: virtual call with this only (tail call)
extern "C" void* fn_804168C0(unsigned char* self) { return ((VT0*)self)->s16(); }

extern "C" void fn_804168D0(unsigned char* self, unsigned char* other) {
    fn_804169B8(self);
    fn_804169C0(self, lbl_80551158);
    fn_804169CC(self, other + 0x24);
}

// 0x80416920: member step, four object lists, then four pointer lists at +0x54, +0x70, +0x8c, +0xa8
extern "C" void fn_80416920(unsigned char* self, unsigned char* other) {
    fn_804169B8(self);
    fn_804169C0(self, lbl_805510E8);
    fn_804169C0(self, lbl_80551100);
    fn_804169C0(self, lbl_80551108);
    fn_804169C0(self, lbl_80551110);
    fn_804169CC(self, other + 0x54);
    fn_804169CC(self, other + 0x70);
    fn_804169CC(self, other + 0x8c);
    fn_804169CC(self, other + 0xa8);
}

// ---- helpers (callees, defined after their callers) ----

extern "C" void fn_80416B0C(unsigned char* self);
extern "C" void fn_80416B64(unsigned char* self, void* obj, unsigned char val);
extern "C" unsigned char* fn_80416A50(unsigned char* self, void* arg);

// 0x804169B8: member step (tail call into 0x80416B0C at self+8)
extern "C" void fn_804169B8(unsigned char* self) { fn_80416B0C(self + 8); }

// 0x804169C0: object step with flag 1 (tail call into 0x80416B64)
extern "C" void fn_804169C0(unsigned char* self, void* obj) { fn_80416B64(self + 8, obj, 1); }

// 0x804169CC: if other->8 has a child, walk it; when the byte found is zero count it and notify other
extern "C" void fn_804169CC(unsigned char* self, unsigned char* other) {
    void* p = *(void**)(other + 0x8);
    if (p != 0) {
        void* q = ((VT0*)p)->s0();
        unsigned char* r = fn_80416A50(self + 8, q);
        if (*r == 0) {
            *(long*)(self + 0x4) += 1;
            fn_803A8F74(other, 0, 0);
        }
    }
}

// 0x80416A50: walk the local stack of objects starting at arg; returns the position of the first byte that
// differs from *self, or self when the stack empties
// NONMATCHING: 89% the logic matches; the original keeps the zero index in r3 and the constant 1 in r0 (the compiler
// folds both into r3 and folds the -4 element offset into the load)
extern "C" unsigned char* fn_80416A50(unsigned char* self, void* arg) {
    struct Walk {
        void* ref;                                 // 0x08: copy of lbl_805510E8, passed to fn_803E2984
        void* cur;                                 // 0x0c: arg
        void* arr[15];                             // 0x10-0x4b: stack of objects
        long count;                                // 0x4c
        long a;                                    // 0x50 = 1
        long b;                                    // 0x54 = -1
    } w;
    w.ref = lbl_805510E8;
    w.cur = arg;
    w.a = 1;
    w.b = -1;
    long n = 0;
    w.arr[n++] = arg;
    w.count = n;
    void** arr = w.arr;
    long c;
    for (c = w.count; c != 0; c = w.count) {
        void* e = arr[c - 1];
        unsigned char* t = (unsigned char*)((VT0*)e)->s1();
        unsigned char* p = self + t[0x14] + 1;
        if (*p != *self) return p;
        fn_803E2984(&w.ref, 1);
    }
    return self;
}

// 0x80416B0C: fill the bytes at self+1 with *self, count = fn_80402010() (a byte global)
// NONMATCHING: 95.5% the original loop tests the count before the decrement, so the compiler's branch layout
// differs by one nop after the first branch
extern "C" void fn_80416B0C(unsigned char* self) {
    unsigned char* p = self + 1;
    unsigned char n = fn_80402010();
    while (n-- != 0) {
        *p = *self;
        p++;
    }
}

// 0x80416B64: store val at self + obj->byte[0x14] + 1 (obj from its virtual slot 3)
extern "C" void fn_80416B64(unsigned char* self, void* obj, unsigned char val) {
    unsigned char* t = (unsigned char*)((VT0*)obj)->s1();
    unsigned char* d = self + t[0x14];
    d[1] = val;
}
