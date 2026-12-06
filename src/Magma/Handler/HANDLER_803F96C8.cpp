// Magma "Handler" TU, packet D0730 (speed mode = default "magma" profile, no include).
// 0x803F96C8-0x803F99AC: constructor of a handler with two counters (vtable lbl_8049DF68), deleting destructors,
// the counter reset, virtual forwarders into an object's slot 4, and empty virtual stubs.
extern char lbl_8049DF68[];                        // vtable of the handler class (header words, then slots)
extern void* lbl_8054EDE4;                         // global object pointer used by the handler helpers
extern void (*lbl_8054DA1C)(void*);                // Magma operator delete hook (called through a pointer)

struct Tmp8 { long a; long b; };                   // 8-byte result returned through a pointer

struct HandlerCounted {                            // object layout written by fn_803F96C8
    void* vptr;                                    // 0x00
    long n4;                                       // 0x04 counter, incremented by fn_803F9964
    long n8;                                       // 0x08 counter, accumulated by fn_803F980C / fn_803F98F0
    void* p0c;                                     // 0x0C
    void* p10;                                     // 0x10
    long f14;                                      // 0x14
};

// an object whose slot 4 (vtable offset 0x18 = (0x18-8)/4) is called with a Tmp8 result
struct IObjSlot4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(Tmp8* out);
};

extern "C" {
void fn_80416BE8(Tmp8* out);                       // returns a value through the pointer
void fn_80416734(Tmp8* out);
void fn_804174BC(Tmp8* out, void* obj);
void fn_803A6C94(void* global, void* obj, long zero);
void* fn_803A6C2C(void* global, void* obj);
}

// 0x803F96C8: constructor (vptr, counters zeroed, two arguments stored)
extern "C" void fn_803F96C8(HandlerCounted* self, void* a, void* b) {
    self->vptr = lbl_8049DF68;
    self->n4 = 0;
    self->n8 = 0;
    self->p0c = a;
    self->f14 = 0;
    self->p10 = b;
}

// 0x803F96F0: scalar deleting destructor (empty body, delete hook)
extern "C" void* fn_803F96F0(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F9740: reset both counters (virtual slot 4 of the handler class)
extern "C" void fn_803F9740(HandlerCounted* self) {
    self->n4 = 0;
    self->n8 = 0;
}

// 0x803F9750: forwards to fn_803A6C2C when bit 7 of byte 0x18 of the argument is set, else returns self
extern "C" void* fn_803F9750(void* self, unsigned char* obj) {
    if ((obj[0x18] >> 7) & 1) return fn_803A6C2C(lbl_8054EDE4, obj);
    return self;
}

// 0x803F976C / 0x803F97BC / 0x803F98A0: scalar deleting destructors (same body as fn_803F96F0)
extern "C" void* fn_803F976C(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

extern "C" void* fn_803F97BC(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F980C: adds the second word of two Tmp8 values, produced by fn_80416BE8 and fn_80416734, to the counters
// NONMATCHING: 99.6% original has a 0x130-byte frame (the two temporaries sit at r1+8 and r1+0x18 but a larger
// unused stack area is reserved); the instructions and the calls are identical
extern "C" void fn_803F980C(HandlerCounted* self, IObjSlot4* obj) {
    Tmp8 t1;
    fn_80416BE8(&t1);
    obj->v4(&t1);
    self->n4 = self->n4 + t1.b;
    Tmp8 t2;
    fn_80416734(&t2);
    obj->v4(&t2);
    self->n8 = self->n8 + t2.b;
}

extern "C" void* fn_803F98A0(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F98F0: calls two helpers on the global object, then adds the second word of the result to counter n4
extern "C" void fn_803F98F0(HandlerCounted* self, IObjSlot4* obj) {
    fn_803A6C94(lbl_8054EDE4, obj, 0);
    Tmp8 t;
    fn_804174BC(&t, obj);
    obj->v4(&t);
    self->n4 = self->n4 + t.b;
}

// 0x803F9964: increments counter n4
extern "C" void fn_803F9964(HandlerCounted* self) {
    self->n4 = self->n4 + 1;
}

// 0x803F9974 .. 0x803F99A8: empty virtual stubs (single blr)
extern "C" void fn_803F9974() {}
extern "C" void fn_803F9978() {}
extern "C" void fn_803F997C() {}
extern "C" void fn_803F9980() {}
extern "C" void fn_803F9984() {}
extern "C" void fn_803F9988() {}
extern "C" void fn_803F998C() {}
extern "C" void fn_803F9990() {}
extern "C" void fn_803F9994() {}
extern "C" void fn_803F9998() {}
extern "C" void fn_803F999C() {}
extern "C" void fn_803F99A0() {}
extern "C" void fn_803F99A4() {}
extern "C" void fn_803F99A8() {}
