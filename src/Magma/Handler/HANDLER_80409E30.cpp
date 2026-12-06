// Magma "Handler" class kit, packet D0752 (speed mode = default "magma" profile, no include).
// 0x80409E30-0x8040A338: class-id getter, constructor, deleting destructors, copy/merge helpers, interpolation
// helper (Ctx = {float scale; mode; X; Y; flags}), a factory that builds a 0x20-byte object from a pool,
// and two virtual-call thunks (slot 0x7C).
struct Hnd {                                       // handler object as used by this class
    void* vt0;                                     // 0x00
    unsigned long w4;                              // 0x04
    void* p8;                                      // 0x08
    void* pC;                                      // 0x0C
    unsigned long w10;                             // 0x10
    char pad14[0x0c];                              // 0x14
    void* vt20;                                    // 0x20 (second base vtable)
    short a24;                                     // 0x24
    short a26;                                     // 0x26
};
struct Ctx {                                       // argument block of fn_8040A0D4 / fn_8040A010
    float scale;                                   // 0x00
    long mode;                                     // 0x04
    Hnd* X;                                        // 0x08
    Hnd* Y;                                        // 0x0C
    unsigned long flags;                           // 0x10
};

extern unsigned long lbl_805513D0;                 // class id of the class
extern double lbl_805513B0;                        // 2^52 + 2^31 (signed int->double magic)
extern double lbl_805513B8;                        // 2^52 (unsigned->double magic)
extern char lbl_8049EAC8[], lbl_8049EB40[];        // vtables stored by the constructor
extern short lbl_8054EF70[4];                      // two shorts copied into a24/a26
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, unsigned long);   // allocator hook of Magma
extern void* lbl_8054EDE0;                         // interpolation curve object (pointer)
extern unsigned char lbl_805403B0[];               // pool singleton; byte 8 is its "enabled" flag
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80499054[];    // vtables of the created object
extern char lbl_8054AFC8[];                        // address-returning static object

extern "C" {
void fn_8040D028(void*);                           // base constructor
void fn_8040D0A4(void*);                           // base call with one argument
void fn_8040D0EC(void*, void*);                    // base call with two arguments
void fn_8040D110(void*, void*);                    // base call (tail call)
void fn_8040D324(void*, void*);                    // base copy
void fn_8040D374(void*, void*);                    // base call with two arguments
void* fn_80400B98(void*);                          // pool allocation (flag set)
void fn_802A5A10(void* p);                         // operator delete
int fn_802A61DC(float);                            // float to index helper
void fn_80409EE4(Hnd* self);
struct Ctx;
short fn_8040A0D4(void* obj, short a, short b, Ctx* c);
}

// 0x80409E30: class id getter
extern "C" unsigned long fn_80409E30() { return lbl_805513D0; }

// 0x80409E38: constructor (base constructor, vtables, zeroed positions, then the default pair)
extern "C" Hnd* fn_80409E38(Hnd* self) {
    fn_8040D028(self);
    self->vt0 = lbl_8049EAC8;
    self->vt20 = lbl_8049EB40;
    self->a24 = 0;
    self->a26 = 0;
    fn_80409EE4(self);
    return self;
}

// 0x80409EE4: copies the two default shorts of the global pair into a24/a26
extern "C" void fn_80409EE4(Hnd* self) {
    self->a24 = lbl_8054EF70[0];
    self->a26 = lbl_8054EF70[1];
}

// 0x80409E94: deleting destructor (no base destructor call, delete hook when del > 0)
extern "C" void* fn_80409E94(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80409EFC: base call, then reset of the default pair
extern "C" void fn_80409EFC(Hnd* self) {
    fn_8040D0A4(self);
    self->a24 = lbl_8054EF70[0];
    self->a26 = lbl_8054EF70[1];
}

// 0x80409F3C: copy of the position pair from another handler (after the base copy)
extern "C" void fn_80409F3C(Hnd* self, Hnd* src) {
    fn_8040D324(self, src);
    self->a24 = src->a24;
    self->a26 = src->a26;
}

// NONMATCHING: 99.8% register allocation of the short sums
// 0x80409F84: adds this handler's position pair to src (after the base call)
extern "C" void fn_80409F84(Hnd* self, Hnd* src) {
    fn_8040D0EC(self, src);
    src->a24 = src->a24 + self->a24;
    src->a26 = src->a26 + self->a26;
}

// NONMATCHING: 99.6% register allocation (tail call)
// 0x80409FE4: subtracts this handler's position pair from src, then tail-calls the base
extern "C" void fn_80409FE4(Hnd* self, Hnd* src) {
    src->a24 = src->a24 - self->a24;
    src->a26 = src->a26 - self->a26;
    fn_8040D110(self, src);
}

// 0x8040A010: updates both positions of self from the Ctx block (base call first)
// NONMATCHING: 92% register allocation of Y/Z and the argument loads
extern "C" void fn_8040A010(Hnd* self, Ctx* b) {
    fn_8040D374(self, b);
    Hnd* X = (Hnd*)b->X;
    Hnd* Y = (Hnd*)b->Y;
    unsigned long Z = (unsigned long)Y->p8;
    short t;
    if (~b->flags & 2) {
        short xa = X->a24;
        short ya = Y->a24;
        if (Z & 2) t = fn_8040A0D4(lbl_8054EDE0, xa, ya, b);
        else t = xa;
        self->a24 = t;
    }
    if (~b->flags & 4) {
        short xa = X->a26;
        short ya = Y->a26;
        if (Z & 4) t = fn_8040A0D4(lbl_8054EDE0, xa, ya, b);
        else t = xa;
        self->a26 = t;
    }
}

// 0x8040A0D4: interpolates between a and b by the Ctx mode (0: a, 1: linear, else: table of obj)
extern "C" short fn_8040A0D4(void* obj, short a, short b, Ctx* c) {
    if (c->mode == 0) return a;
    int d = b - a;
    if (c->mode == 1) {
        float f = (float)d;
        return (short)(a + (int)(f * c->scale));
    }
    unsigned long* o = (unsigned long*)obj;
    float s = c->scale * (float)(o[1] - 1);
    int idx = fn_802A61DC(s);
    float* tbl = *(float**)((char*)obj + c->mode * 4 + 8);
    float t = tbl[idx];
    float v = (float)d * t;
    return (short)(a + (int)v);
}

// 0x8040A1E4: virtual call (slot 0x7C) on the second argument with the first as its argument
struct VCall {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void* Slot29(void* arg);               // slot 0x7C
};
extern "C" void* fn_8040A1E4(void* self, void* other) {
    return ((VCall*)other)->Slot29(self);
}

// 0x8040A200: same thunk as fn_8040A1E4 (second copy)
extern "C" void* fn_8040A200(void* self, void* other) {
    return ((VCall*)other)->Slot29(self);
}

// 0x8040A21C: deleting destructor with operator delete when del > 0
extern "C" void* fn_8040A21C(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8040A260 / 0x8040A26C: address of the static object
extern "C" void* fn_8040A260() { return lbl_8054AFC8; }
extern "C" void* fn_8040A26C() { return lbl_8054AFC8; }

// 0x8040A278: factory: obtains an object from the pool (or the allocator hook), builds it from src,
// stores it in *out and takes a reference
extern "C" void fn_8040A278(void** out, Hnd* src) {
    void* p;
    if (lbl_805403B0[8]) p = fn_80400B98(lbl_805403B0);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        unsigned long* o = (unsigned long*)p;
        o[0] = (unsigned long)lbl_80497488;
        o[1] = 0;
        o[0] = (unsigned long)lbl_8049C9E0;
        o[0] = (unsigned long)lbl_80499054;
        *(short*)((char*)p + 8) = src->a24;
        *(short*)((char*)p + 10) = src->a26;
    }
    *out = p;
    if (p) {
        unsigned long* o = (unsigned long*)p;
        o[1] = o[1] + 1;
    }
}
