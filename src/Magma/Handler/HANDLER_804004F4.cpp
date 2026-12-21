// Magma Handler class kit (packet D0739, speed mode = default "magma" profile, no mode include).
// Object layout: +0 vptr, +4 sub-object (virtual interface), +8 second sub-object, +0xC flag byte.

struct Ifc {                                       // virtual interface of the sub-objects
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(long a, long b);               // vtable slot 0x18
};
struct IfcR {                                      // same vtable, v1 returns a byte
    virtual void v0(); virtual unsigned char v1(long a); virtual void v2(); virtual void v3();
};
struct HObj { void* vptr; void* f4; void* f8; unsigned char f0c; };
struct HBig { void* vptr; void* f4; unsigned char f8; unsigned char f9; unsigned long fC; unsigned long f10; unsigned long f14; unsigned long f18; };
struct HSmall { void* vptr; long f4; long f8; unsigned char f0c; };

extern char lbl_8049E508[], lbl_8049E528[], lbl_8049E560[];   // vtables (arrays: addressed with lis/addi)
extern void* (*lbl_8054DA18)(unsigned long, long);     // operator new hook of Magma
extern void (*lbl_8054DA1C)(void*);                    // operator delete hook of Magma (called through a pointer)

extern "C" {
void fn_803A0DE0(void* p, long del);                   // base-class destructor of the sub-object
void fn_803A1D40(void* p);                             // constructor of the sub-object
void fn_80401154(void* self);                          // base-class constructor
}

// 0x804004F4: sub->v4(a, 2)
extern "C" void* fn_804004F4(HObj* self, long a) {
    ((Ifc*)self->f4)->v4(a, 2);
    return self;
}

// 0x80400538: sub->v4(a, 2)
extern "C" void* fn_80400538(HObj* self, long a) {
    ((Ifc*)self->f4)->v4(a, 2);
    return self;
}

// 0x8040057C: sub->v4(a, 1)
extern "C" void* fn_8040057C(HObj* self, long a) {
    ((Ifc*)self->f4)->v4(a, 1);
    return self;
}

// 0x804005C0: sub->v4(a, 1)
extern "C" void* fn_804005C0(HObj* self, long a) {
    ((Ifc*)self->f4)->v4(a, 1);
    return self;
}

// 0x80400604: sub->v4(a, 4)
extern "C" void* fn_80400604(HObj* self, long a) {
    ((Ifc*)self->f4)->v4(a, 4);
    return self;
}

// 0x80400648: sub->v4(a, 1)
extern "C" void* fn_80400648(HObj* self, long a) {
    ((Ifc*)self->f4)->v4(a, 1);
    return self;
}

// 0x8040068C: if (b) sub->v4(a, b)   (tail call)
extern "C" void fn_8040068C(HObj* self, long a, long b) {
    if (b) ((Ifc*)self->f4)->v4(a, b);
}

// 0x804006AC: if (b) sub->v4(a, b * 2)   (tail call)
extern "C" void fn_804006AC(HObj* self, long a, long b) {
    if (b) ((Ifc*)self->f4)->v4(a, b << 1);
}

// 0x804006D0: constructor (vtable 8049E508)
extern "C" HSmall* fn_804006D0(HSmall* self, long a, long b) {
    self->vptr = lbl_8049E508;
    self->f4 = a;
    self->f8 = b;
    self->f0c = 0;
    return self;
}

// 0x804006F0: scalar deleting destructor without a base call
extern "C" void* fn_804006F0(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80400740: return flag byte
extern "C" unsigned char fn_80400740(HObj* self) {
    return self->f0c;
}

// 0x80400748: flag = sub2->v1(f4); return flag
extern "C" unsigned char fn_80400748(HObj* self) {
    unsigned char r = ((IfcR*)self->f8)->v1((long)self->f4);
    self->f0c = r;
    return (unsigned char)(self->f0c);
}

// 0x80400790: sub2->v2(); flag = 0
extern "C" void fn_80400790(HObj* self) {
    ((Ifc*)self->f8)->v2();
    self->f0c = 0;
}

// 0x804007D4: sub2->v3()   (tail call)
extern "C" void fn_804007D4(HObj* self) {
    ((Ifc*)self->f8)->v3();
}

// 0x804007E8: constructor (vtable 8049E528)
extern "C" void fn_804007E8(HObj* self) {
    self->vptr = lbl_8049E528;
    self->f4 = 0;
}

// 0x80400800: scalar deleting destructor (vtable 8049E528)
extern "C" void* fn_80400800(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80400850: returns 0
extern "C" void* fn_80400850() {
    return 0;
}

// 0x80400858: empty
extern "C" void fn_80400858() {
}

// 0x8040085C: constructor (vtable 8049E560) with base constructor call
extern "C" void* fn_8040085C(HBig* self, unsigned long a, unsigned char b, unsigned long c, unsigned long d) {
    self->vptr = lbl_8049E560;
    self->f4 = 0;
    self->f8 = (unsigned char)(c != 0);
    self->f9 = b;
    self->fC = c;
    self->f10 = (a + 3) & ~3UL;
    self->f14 = d;
    self->f18 = 0;
    fn_80401154(self);
    return self;
}

// 0x804008CC: scalar deleting destructor (vtable 8049E560)
extern "C" void* fn_804008CC(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8040091C: f4 = new Sub(12); constructed when the allocation succeeded
extern "C" void fn_8040091C(HObj* self) {
    void* p = lbl_8054DA18(12, 0);
    if (p) fn_803A1D40(p);
    self->f4 = p;
}
