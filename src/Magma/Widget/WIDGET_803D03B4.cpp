// Magma widget/class-kit functions 0x803D03B4-0x803D089C (packet D0677, speed mode = default "magma" profile).
extern char lbl_80543720[];                        // object pool / allocation flag (flag byte at +8)
extern char lbl_805437B8[];                        // static object
extern char lbl_805439A8[];                        // object pool (flag byte at +8)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_8049B0A8[], lbl_8049B164[], lbl_8049B130[];   // vtables
extern unsigned long lbl_80550E90, lbl_80551148, lbl_80551228;   // class ids
extern void* lbl_80551154;
extern void* (*lbl_8054DA18)(unsigned long, unsigned long);      // allocation hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                              // operator delete hook

extern "C" {
void* fn_80400B98(void*);                          // pool allocation
long fn_80400FC8(void*, void*);                    // pool: owns the pointer?
void fn_80400E64(void*, void*);                    // pool free
void fn_803EFF80(void*, long);                     // base destructor
void fn_803A969C(void*, long);                     // base destructor
void fn_802A5A10(void*);                           // operator delete
}

struct Iface {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void* a);                     // slot 0x10
    virtual void* QI(unsigned long id);            // slot 0x14: QueryInterface by class id
};

struct Obj03 { void* vptr; unsigned long ref; float x; float y; };
struct Obj71 { void* vptr; unsigned long ref; unsigned long n8; };
struct FArg { char pad[8]; float x; float y; };
struct NArg { char pad[8]; unsigned long n; };
struct FObj { char pad[8]; float a; float b; };
struct W3 { void* w0; unsigned long w4; unsigned long w8; };

// 0x803D03B4: create a Magma object (pool or allocator), store its vptrs, copy 2 floats, refcount it
extern "C" void fn_803D03B4(void** out, FArg* arg) {
    Obj03* p;
    if (((unsigned char*)lbl_80543720)[8]) p = (Obj03*)fn_80400B98(lbl_80543720);
    else p = (Obj03*)lbl_8054DA18(0x10, 0);
    if (p) {
        p->vptr = lbl_80497488; p->ref = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_8049B0A8;
        p->x = arg->x;
        p->y = arg->y;
    }
    *out = p;
    if (p) p->ref = p->ref + 1;
}

// 0x803D0474: true when the object returned by QI(lbl_80551148) has the same position as self
extern "C" long fn_803D0474(FObj* self, Iface* o) {
    FObj* r;
    if (o) r = (FObj*)o->QI(lbl_80551148);
    else r = 0;
    if (!r) return 0;
    long res = 0;
    if (r->a == self->a) {
        if (r->b == self->b) res = 1;
    }
    return res;
}

// 0x803D0500 / 0x803D0520: QueryInterface by class id (this or 0)
extern "C" void* fn_803D0500(void* self, unsigned long id) {
    if (id == lbl_80551148) return self;
    if (id == lbl_80551228) return self;
    return 0;
}
extern "C" void* fn_803D0520(void* self, unsigned long id) {
    if (id == lbl_80551148) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803D0540: class id getter
extern "C" unsigned long fn_803D0540() { return lbl_80551148; }

// NONMATCHING: 94.2% the original copies the Vec2 result through a 3-level stack temporary (one more copy than written here); logic verified
// 0x803D0548: add the scalar at +8 of the QI(lbl_80550E90) object to both components of v
struct Vec2 { float x, y; };
extern "C" void* fn_803D0548(void* self, Vec2* v, Iface* o) {
    FObj* r;
    if (o) r = (FObj*)o->QI(lbl_80550E90);
    else r = 0;
    float y = v->y + r->a;
    float x = v->x + r->a;
    Vec2 t = { x, y };
    Vec2 u = t;
    Vec2 w = u;
    *v = u;
    return self;
}

// 0x803D05EC: constructor (vptr + two zero words)
extern "C" void fn_803D05EC(W3* self) {
    self->w0 = lbl_8049B164;
    self->w4 = 0;
    self->w8 = 0;
}

// 0x803D0608: scalar deleting destructor, base destructor then delete hook
extern "C" void* fn_803D0608(void* self, short del) {
    if (self) {
        fn_803A969C(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803D0674 / 0x803D0694: tail call of virtual slot 2 with the two arguments swapped
extern "C" void* fn_803D0674(void* a, Iface* b) { return b->v2(a); }
extern "C" void* fn_803D0694(void* a, Iface* b) { return b->v2(a); }

// 0x803D0690 / 0x803D06B0: empty functions
extern "C" void fn_803D0690() {}
extern "C" void fn_803D06B0() {}

// 0x803D06B4: copy the word at +8
extern "C" void fn_803D06B4(W3* self, W3* other) {
    self->w8 = other->w8;
}

// 0x803D06C0: scalar deleting destructor without base (operator delete)
extern "C" void* fn_803D06C0(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803D0704 / 0x803D0710: address of the static object
extern "C" void* fn_803D0704() { return lbl_805437B8; }
extern "C" void* fn_803D0710() { return lbl_805437B8; }

// 0x803D071C: create a Magma object (pool or allocator), store its vptrs and the field at +8, refcount it
extern "C" void fn_803D071C(void** out, NArg* arg) {
    Obj71* p;
    if (((unsigned char*)lbl_805439A8)[8]) p = (Obj71*)fn_80400B98(lbl_805439A8);
    else p = (Obj71*)lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned long n = arg->n;
        p->vptr = lbl_80497488; p->ref = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_8049B130;
        p->n8 = n;
    }
    *out = p;
    if (p) p->ref = p->ref + 1;
}

// 0x803D07D4: scalar deleting destructor with base destructor and pool free
extern "C" void* fn_803D07D4(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_805439A8, self)) fn_80400E64(lbl_805439A8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803D0868: (word at +8 of self) == (word at +0 of other)
extern "C" long fn_803D0868(W3* self, W3* other) {
    return self->w8 == (unsigned long)other->w0;
}

// 0x803D0880: copy the word at +0 into +8
extern "C" void fn_803D0880(W3* self, W3* other) {
    self->w8 = (unsigned long)other->w0;
}

// 0x803D088C: address of +8
extern "C" void* fn_803D088C(void* self) { return (char*)self + 8; }

// 0x803D0894: global value
extern "C" void* fn_803D0894() { return lbl_80551154; }
