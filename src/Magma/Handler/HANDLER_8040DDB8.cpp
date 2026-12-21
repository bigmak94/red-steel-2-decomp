// Magma handler TU at 0x8040DDB8 (packet D0759), speed mode (default "magma" profile, no include).
// Float-position handler (x/y at +0x2c/+0x30 behind a second vtable at +0x28), blend and copy helpers, a
// ref-counted 12/16-byte handle object, and a virtual-slot dispatch chain.

struct HandlerSource {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual float* position(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void* slot30(void* arg);
};

struct Ref { void* vptr; long rc; };                     // ref-counted object: vptr at 0, count at 4
struct HObj {                                            // handler object (floats at 0x2c / 0x30)
    void* vptr; unsigned long w4; unsigned long flags; char pad[0x1C];
    void* vptr2; float fx; float fy;
};
struct Blend { float w; long mode; HObj* a; HObj* b; unsigned long flags; };   // arg of fn_8040DEF0
struct Curves { long pad0; unsigned long n; float* arr[64]; };                          // lbl_8054EDE0: arr at +8
struct Key { Ref* p; long id; long n; char flag; };                            // 0x14-byte temp (ptr, id, count)

extern char lbl_8049F010[], lbl_8049F088[];              // vtables of the handler (primary, secondary base)
extern char lbl_8049C9E0[], lbl_8049B0A8[], lbl_80497488[], lbl_80499054[];   // vtables of the 16/12-byte handles
extern float lbl_80551410[2];                            // {1.0f, epsilon, 0.0f}
extern float lbl_8054EE80[2];                            // default position pair
extern unsigned long lbl_805513A8;
extern unsigned long lbl_80551178;
extern long lbl_80551290;
extern char lbl_8054EE20[8];                              // key table for fn_803F3404
extern char lbl_8054BC20[];                              // static object address
extern unsigned char lbl_80543720[];                              // flag byte at +8 selects the allocator
extern unsigned char lbl_805403B0[];                              // flag byte at +8 selects the allocator
extern Curves* lbl_8054EDE0;                             // pointer to the curve table (per mode)
extern void (*lbl_8054DA1C)(void*);                      // operator delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(long, long);                // operator new hook

#define VFN(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))
#define REL(p) do { if (p) { if ((p)->rc <= 1) { if (p) ((void (*)(void*, long))VFN(p, 8))(p, 1); } else (p)->rc--; } } while (0)

extern "C" {
void fn_80409E38(HObj*);
void fn_8040DE60(HObj*);
void fn_80409EFC(HObj*);
void fn_80409F3C(HObj*, HObj*);
void fn_8040A010(void*, void*);
unsigned long fn_802A61DC(float);        // float -> unsigned
void fn_802A5A10(void*);
void fn_80409F84(void*, short*);
void fn_80409FE4(void*, short*);
void* fn_80400B98(void* pool);
void fn_803F3404(Ref**, long, void*);
void* fn_803A9DAC(void*, unsigned long);
void* fn_8040E77C(void*);
}

// 0x8040DDB8: returns the global object pointer value
extern "C" unsigned long fn_8040DDB8() { return lbl_805513A8; }

// 0x8040DDC0: constructor (base constructor, two vptr stores, position reset)
extern "C" void* fn_8040DDC0(HObj* self) {
    fn_80409E38(self);
    self->vptr = lbl_8049F010;
    self->vptr2 = lbl_8049F088;
    fn_8040DE60(self);
    return self;
}

// 0x8040DE10: deleting destructor (no base call; delete hook when del > 0)
extern "C" void* fn_8040DE10(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8040DE60: reset position to lbl_80551410[0]
extern "C" void fn_8040DE60(HObj* self) {
    float z = lbl_80551410[0];
    self->fx = z;
    self->fy = z;
}

// 0x8040DE70: base call, then reset position
extern "C" void fn_8040DE70(HObj* self) {
    fn_80409EFC(self);
    float z = lbl_80551410[0];
    self->fx = z;
    self->fy = z;
}

// 0x8040DEA8: base call, then copy position from the other object
extern "C" void fn_8040DEA8(HObj* self, HObj* o) {
    fn_80409F3C(self, o);
    self->fx = o->fx;
    self->fy = o->fy;
}

// 0x8040DEF0: blend the x and y positions of dst between two handler objects (linear or curve by mode)
// NONMATCHING: 97.9% 'bne body; b end' layout of the two mode == 0 tests; logic verified
extern "C" void fn_8040DEF0(HObj* dst, Blend* b) {
    fn_8040A010(dst, b);
    HObj* a;
    unsigned long bflags;
    HObj* bb;
    a = b->a;
    bb = b->b;
    bflags = bb->flags;
    if (~b->flags & 0x8) {
        float bx = bb->fx;
        float ax = a->fx;
        if (bflags & 0x8) {
            Curves* c = lbl_8054EDE0;
            if (b->mode != 0) {
                float d = bx - ax;
                if (b->mode == 1) {
                    float t = d * b->w;
                    ax += t;
                } else {
                    unsigned long n = c->n;
                    unsigned long idx = fn_802A61DC(b->w * (float)(n - 1));
                    float* arr = c->arr[b->mode];
                    float t = d * arr[idx];
                    ax += t;
                }
            }
        }
        dst->fx = ax;
    }
    if (~b->flags & 0x10) {
        float by = bb->fy;
        float ay = a->fy;
        if (bflags & 0x10) {
            Curves* c = lbl_8054EDE0;
            if (b->mode != 0) {
                float d = by - ay;
                if (b->mode == 1) {
                    float t = d * b->w;
                    ay += t;
                } else {
                    unsigned long n = c->n;
                    unsigned long idx = fn_802A61DC(b->w * (float)(n - 1));
                    float* arr = c->arr[b->mode];
                    float t = d * arr[idx];
                    ay += t;
                }
            }
        }
        dst->fy = ay;
    }
}

// 0x8040E0AC: scale a short pair by the object's position (truncating), then base call
extern "C" void fn_8040E0AC(HObj* self, short* v) {
    v[0] = (short)((float)v[0] * self->fx);
    v[1] = (short)((float)v[1] * self->fy);
    fn_80409F84(self, v);
}

// 0x8040E134: divide a short pair by the object's position (zero inside the epsilon band), then base call
extern "C" void fn_8040E134(HObj* self, short* v) {
    fn_80409FE4(self, v);
    float lim = lbl_80551410[1];
    if (self->fx < lim && self->fx > -lim) v[0] = 0;
    else v[0] = (short)((float)v[0] / self->fx);
    lim = lbl_80551410[1];
    if (self->fy < lim && self->fy > -lim) v[1] = 0;
    else v[1] = (short)((float)v[1] / self->fy);
}

// 0x8040E234 / 0x8040E250: tail-call virtual slot 0x80 of the second argument with (second, first)
extern "C" void* fn_8040E234(void* a, void* b) {
    return ((HandlerSource*)b)->slot30(a);
}
extern "C" void* fn_8040E250(void* a, void* b) {
    return ((HandlerSource*)b)->slot30(a);
}

// 0x8040E26C: deleting destructor (operator delete when del > 0)
extern "C" void* fn_8040E26C(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x8040E2B0 / 0x8040E2BC: address of the static object
extern "C" void* fn_8040E2B0() { return lbl_8054BC20; }
extern "C" void* fn_8040E2BC() { return lbl_8054BC20; }

// 0x8040E2C8: make a 16-byte ref-counted handle copying the position of src; store into *out (addref)
extern "C" void fn_8040E2C8(Ref** out, HObj* src) {
    Ref* p;
    if (lbl_80543720[8]) p = (Ref*)fn_80400B98(lbl_80543720);
    else p = (Ref*)lbl_8054DA18(16, 0);
    if (p) {
        float tmp[2];
        float fx;
        float fy = src->fy;
        fx = src->fx;
        tmp[0] = fx;
        tmp[1] = fy;
        p->vptr = lbl_80497488;
        p->rc = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_8049B0A8;
        ((float*)p)[2] = tmp[0];
        ((float*)p)[3] = tmp[1];
    }
    *out = p;
    if (p) p->rc++;
}

// 0x8040E390: build a 12-byte handle with a position from src (two virtual lookups through the key tables)
// NONMATCHING: 97.1% vtable register, the Key destructor's test of its own stack address (never null) is dropped, x/y
// register swap, conversion constant as a literal; logic verified
extern "C" void fn_8040E390(Ref** dst, HObj* src) {
    void* p1 = fn_8040E77C(src);
    Key k1;
    Key k2;
    Ref* out1;
    Ref* out2;
    Ref* t0;
    Ref* t2;
    fn_803F3404(&t0, 0x4a, lbl_8054EE20);
    k1.p = t0;
    if (t0) t0->rc++;
    REL(t0);
    k1.id = 0x4a;
    k1.n = 4;
    k1.flag = 0;
    ((void (*)(void*, void*, Key*))VFN(p1, 0x38))(&out1, p1, &k1);
    void* r1 = ((void* (*)(void*))VFN(out1, 0x28))(out1);
    long v1 = r1 == 0 ? lbl_80551290 : *(long*)r1;
    float f31 = (float)v1;
    REL(out1);
    REL(k1.p);

    fn_803F3404(&t2, 0x4a, lbl_8054EE20);
    k2.p = t2;
    if (t2) t2->rc++;
    REL(t2);
    k2.id = 0x4a;
    k2.n = 5;
    k2.flag = 0;
    ((void (*)(void*, void*, Key*))VFN(p1, 0x38))(&out2, p1, &k2);
    void* r2 = ((void* (*)(void*))VFN(out2, 0x28))(out2);
    long v2 = r2 == 0 ? lbl_80551290 : *(long*)r2;
    float f30 = (float)v2;
    REL(out2);
    REL(k2.p);

    Ref* p;
    if (lbl_805403B0[8] != 0) p = (Ref*)fn_80400B98(lbl_805403B0);
    else p = (Ref*)lbl_8054DA18(12, 0);
    if (p) {
        long y = (long)(src->fy * f30);
        long x = (long)(src->fx * f31);
        p->vptr = lbl_80497488;
        p->rc = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80499054;
        ((short*)p)[4] = (short)x;
        ((short*)p)[5] = (short)y;
    }
    *dst = p;
    if (p) p->rc++;
}

// 0x8040E77C: tail call to fn_803A9DAC with the global key
extern "C" void* fn_8040E77C(void* self) {
    return fn_803A9DAC(self, lbl_80551178);
}

// 0x8040E784: copy the position pair from the virtual slot 0x28 result (or lbl_8054EE80 when null)
extern "C" void fn_8040E784(HObj* self, void* other) {
    float* p = ((HandlerSource*)other)->position();
    if (!p) p = lbl_8054EE80;
    self->fx = p[0];
    self->fy = p[1];
}
