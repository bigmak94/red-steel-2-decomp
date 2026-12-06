// Magma "Handler" class kit, packet D0762 (speed mode = default "magma" profile, no include).
// 0x8040FB58-0x804100CC: constructor (two vtables, zeroed position), deleting destructors, base copy and base call
// helpers, a factory that builds a 0x20-byte object from a pool (two variants), a position interpolation
// (Ctx = {scale; mode; X; Y; flags}), and two readers that call virtual slot 0x28 on their argument.
struct Hnd {                                       // handler object as used by this class
    void* vt0;                                     // 0x00
    unsigned long w4;                              // 0x04
    void* p8;                                      // 0x08
    char pad0c[0x20 - 0x0c];                       // 0x0C
    char pad20[0x2c - 0x20];                       // 0x20
    void* vt2c;                                    // 0x2C (second base vtable)
    float f30;                                     // 0x30
    short s34;                                     // 0x34
};
struct Ctx {                                       // argument block of fn_8040FC90 / fn_8040A0D4
    float scale;                                   // 0x00
    long mode;                                     // 0x04
    Hnd* X;                                        // 0x08
    Hnd* Y;                                        // 0x0C
    unsigned long flags;                           // 0x10
};
struct Getter {                                    // object whose slot 0x28 returns a pointer to a value
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* Get();                           // slot 0x28
};

extern char lbl_8049F260[], lbl_8049F2D8[];        // vtables stored by the constructor
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497128[], lbl_80497434[];   // vtables of the created object
extern float lbl_80551330;                         // default position (0.0f)
extern short lbl_80551334;                         // default position (0)
extern float lbl_8054EEAC;                         // fallback float
extern long lbl_80551290;                          // fallback integer (0x80000000)
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, unsigned long);   // allocator hook of Magma
extern void* lbl_8054EDE0;                         // interpolation curve object (pointer)
extern unsigned char lbl_805403B0[];               // pool singleton (not used here)
extern unsigned char lbl_8053F2A0[];               // pool singleton; byte 8 is its "enabled" flag
extern unsigned char lbl_8053F444[];               // pool singleton; byte 8 is its "enabled" flag
extern char lbl_8054C180[];                        // address-returning static object

extern "C" {
void fn_8040C460(void*);                           // base constructor
void fn_8040C4EC(void*);                           // base call (reset)
void fn_8040C53C(void*, void*);                    // base copy
void fn_8040C620(void*);                           // base call
void* fn_80400B98(void*);                          // pool allocation (flag set)
void fn_802A5A10(void* p);                         // operator delete
int fn_802A61DC(float);                            // float to index helper
void fn_8040FBF8(Hnd* self);                       // default position reset (after the constructor)
short fn_8040A0D4(void* obj, short a, short b, Ctx* c);
void fn_804012E8(void* self, long del);            // base destructor
}

// 0x8040FB58: constructor (base constructor, both vtables, default position)
extern "C" Hnd* fn_8040FB58(Hnd* self) {
    fn_8040C460(self);
    self->vt0 = lbl_8049F260;
    self->vt2c = lbl_8049F2D8;
    fn_8040FBF8(self);
    return self;
}

// 0x8040FBA8: deleting destructor (no base destructor call, delete hook when del > 0)
extern "C" void* fn_8040FBA8(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8040FBF8: sets the default position (0.0f, 0)
extern "C" void fn_8040FBF8(Hnd* self) {
    self->f30 = lbl_80551330;
    self->s34 = lbl_80551334;
}

// 0x8040FC0C: base call, then the default position
extern "C" void fn_8040FC0C(Hnd* self) {
    fn_8040C4EC(self);
    self->f30 = lbl_80551330;
    self->s34 = lbl_80551334;
}

// 0x8040FC48: base copy, then copies the position from src
extern "C" void fn_8040FC48(Hnd* self, Hnd* src) {
    fn_8040C53C(self, src);
    self->f30 = src->f30;
    self->s34 = src->s34;
}

// 0x8040FC90: interpolates the position of self between X and Y (Ctx block c; base call first)
// NONMATCHING: 96% register allocation of Y/Z and the float temporaries (logic verified)
extern "C" void fn_8040FC90(Hnd* self, Ctx* c) {
    fn_8040C620(self);
    Hnd* X = c->X;
    Hnd* Y = c->Y;
    unsigned long Z = (unsigned long)Y->p8;
    if (~c->flags & 0x80000) {
        float yf = Y->f30;
        float xf = X->f30;
        float v = xf;
        if (Z & 0x80000) {
            void* obj = lbl_8054EDE0;
            if (c->mode != 0) {
                float d = yf - xf;
                if (c->mode == 1) {
                    float t = d * c->scale;
                    v = xf + t;
                } else {
                    unsigned long* o = (unsigned long*)obj;
                    float s = c->scale * (float)(o[1] - 1);
                    int idx = fn_802A61DC(s);
                    float* tbl = *(float**)((char*)obj + c->mode * 4 + 8);
                    float t = d * tbl[idx];
                    v = xf + t;
                }
            }
        }
        self->f30 = v;
    }
    if (~c->flags & 0x40000) {
        short b = Y->s34;
        short a = X->s34;
        short t = a;
        if (Z & 0x40000) t = fn_8040A0D4(lbl_8054EDE0, a, b, c);
        self->s34 = t;
    }
}

// 0x8040FDE4: deleting destructor (operator delete when del > 0)
extern "C" void* fn_8040FDE4(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8040FE28 / 0x8040FE34: address of the static object
extern "C" void* fn_8040FE28() { return lbl_8054C180; }
extern "C" void* fn_8040FE34() { return lbl_8054C180; }

// 0x8040FE40: factory (pool object or allocator hook), builds it with the vtables and the float position of src,
// stores it in *out and takes a reference
extern "C" void fn_8040FE40(void** out, Hnd* src) {
    void* p;
    if (lbl_8053F2A0[8]) p = fn_80400B98(lbl_8053F2A0);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        float f = src->f30;
        unsigned long* o = (unsigned long*)p;
        o[0] = (unsigned long)lbl_80497488;
        o[1] = 0;
        o[0] = (unsigned long)lbl_8049C9E0;
        o[0] = (unsigned long)lbl_80497128;
        *(float*)((char*)p + 8) = f;
    }
    *out = p;
    if (p) {
        unsigned long* o = (unsigned long*)p;
        o[1] = o[1] + 1;
    }
}

// 0x8040FEF8: same factory as fn_8040FE40 with another pool singleton; the integer position of src is stored
extern "C" void fn_8040FEF8(void** out, Hnd* src) {
    void* p;
    if (lbl_8053F444[8]) p = fn_80400B98(lbl_8053F444);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        long s = (long)src->s34;
        unsigned long* o = (unsigned long*)p;
        o[0] = (unsigned long)lbl_80497488;
        o[1] = 0;
        o[0] = (unsigned long)lbl_8049C9E0;
        o[0] = (unsigned long)lbl_80497434;
        *(long*)((char*)p + 8) = s;
    }
    *out = p;
    if (p) {
        unsigned long* o = (unsigned long*)p;
        o[1] = o[1] + 1;
    }
}

// 0x8040FFB0: float position from the object's slot 0x28 (fallback lbl_8054EEAC when it returns 0)
// NONMATCHING: 94% branch layout of the null test (the original falls through to the fallback load)
extern "C" void fn_8040FFB0(Hnd* self, Getter* g) {
    void* p = g->Get();
    float v;
    if (p) v = *(float*)p;
    else v = lbl_8054EEAC;
    self->f30 = v;
}

// 0x80410004: short position from the object's slot 0x28 (fallback lbl_80551290 when it returns 0)
// NONMATCHING: 94% branch layout of the null test (same as fn_8040FFB0)
extern "C" void fn_80410004(Hnd* self, Getter* g) {
    void* p = g->Get();
    long v;
    if (p) v = *(long*)p;
    else v = lbl_80551290;
    self->s34 = (short)v;
}

// 0x8041005C: deleting destructor of the registrar-like object (six null-checked levels around one base call)
extern "C" void* fn_8041005C(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    if (self) {
                        if (self) {
                            fn_804012E8(self, 0);
                        }
                    }
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}
