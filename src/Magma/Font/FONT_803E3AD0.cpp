// Magma font TU (packet D0701, 0x803E3AD0-0x803E4AB8), speed mode (default "magma" profile).
// FontObj: the glyph/font object (vtable word at 0, byte indices at 0x04/0x68/0xD8, int tables indexed by them).
// Owner: the font manager object (vtable at 0, subobjects at +0x04 and +0x80, fields at 0x74..0x9C).
// Virtual calls go through the vtable: slot offset NN (0x08 = first virtual) is vtable[NN/4].

struct FontService {
    virtual void release(long); virtual void init();
    virtual void setup(void*, void*); virtual void* slot3(void*, void*, void*);
    virtual void slot4(); virtual void slot5(); virtual void shutdown();
};

struct FontFactory {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10();
    virtual FontService* create(long);
};

struct FontProvider {
    virtual void slot0(); virtual void services(void**, void**, void**, void**);
};

struct FontObj {
    void* vt;                  // 0x00
    unsigned char b04;         // 0x04
    int a08[12];              // 0x08
    int a38[12];              // 0x38
    unsigned char b68;         // 0x68
    int a6C[12];              // 0x6C
    short s9C, s9E, sA0, sA2;  // 0x9C
    unsigned char bA4;         // 0xA4
    int aA8[12];              // 0xA8
    unsigned char bD8;         // 0xD8
    int aDC[12];              // 0xDC
    int a10C[12];             // 0x10C
    float f13C, f140, f144;   // 0x13C
    float a148[12];           // 0x148
    unsigned char b178;        // 0x178
    int i17C;                 // 0x17C
    unsigned char b180;        // 0x180
    int i184, i188;           // 0x184
    unsigned char b18C;        // 0x18C
};

typedef void* (*PV)(void*);
typedef void (*FV)(void*);
typedef void (*FVL)(void*, long);
typedef void (*FVP)(void*, void*);
typedef void (*FVPPPP)(void*, void*, void*, void*, void*);
typedef void* (*PVPP)(void*, void*, void*);
typedef void* (*PVP)(void*, void*);
typedef void (*FVPPL)(void*, void*, void*);
typedef void (*FVLL)(void*, long, long);

#define VT(p) (*(void***)(p))
#define VFN(p, off, fty) ((fty)(VT(p)[(off) / 4]))

extern char lbl_8049C4B0[], lbl_8049C4C0[], lbl_80498E48[], lbl_80498DA0[], lbl_8049C4F0[], lbl_8049C500[];
extern float lbl_805511B8;                   // float constants: word 0 = 1.0-like, word 1 = 0x4, word 2 = 0x8
#define K(i) (*(float*)((char*)&lbl_805511B8 + (i) * 4))
extern void (*lbl_8054DA1C)(void*);          // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long);  // Magma new hook
extern void* lbl_8054EB28;
extern void* lbl_8054EB30;
extern void* lbl_8054EB38;
extern void* lbl_8054EB40;
extern void* lbl_8054EC58;
extern void* lbl_8054EC90;
extern void* lbl_8054ECB0;
extern void* lbl_8054ECC8;
extern void* lbl_8054ECE0;
extern void* lbl_8054ED70;
extern void* lbl_8054EDE0;
extern void* lbl_8054EDE4;
extern void* lbl_8054EDE8;

extern "C" {
void fn_803E5A70(void*, long, long);
void fn_804023B0(void*, long, long, long, long);
void fn_803EA0D4(void*);
void* fn_803E4C54(void*);
void* fn_803EC8C4(void*);
void* fn_803F82AC(void*);
void* fn_803A6A1C(void*);
void* fn_803E55C0(void*);
void* fn_803E9EC8(void*);
void* fn_804128B0(void*);
void fn_803F0EC8();
void fn_804011BC();
void fn_80402098();
void* fn_803A58BC(void*);
void fn_803A5A00(void*);
void fn_803F1054();
void fn_804022EC();
void fn_80401200();
void fn_803F8378(void*);
void fn_80417978(void*, long);
void fn_80417AA4(void*, long);
void fn_803AD9AC(void*, void*);
void fn_803AA388(void*, void*);
void* fn_803EA0CC();
void fn_803EA0DC();
void fn_803E4B24(void*, void*);
void fn_803AA6B8(void*, long);
void fn_803A0DE0(void*, long);
void fn_803A969C(void*, long);
void fn_803917F0(void*, long);
void fn_80391860(void*, long);
void fn_803A7410(void*, long);
void fn_802A5A10(void*);
void fn_803E4378(void*, void*);
void fn_803E4488(void*);
void fn_803E4678(void*);
void fn_803E4114();
void fn_803E4368(void*);
void fn_803E4350(void*);
void fn_803E3F6C(void*);
void fn_803E3F58(void*);
}

// 0x803E3AD0: FontObj constructor (returns self)
// NONMATCHING: 75% the zeroing of the 11-word table: the target is an 8x unrolled loop with a computed count, not reproduced
extern "C" FontObj* fn_803E3AD0(FontObj* self) {
    self->vt = lbl_8049C4B0;
    self->b04 = 0;
    self->b68 = 0;
    self->s9C = 640;
    self->s9E = 480;
    self->sA0 = 0;
    self->sA2 = 0;
    self->bA4 = 0;
    self->aA8[0] = -1;
    {
        int* p = &self->aA8[1];
        int* e = &self->aA8[12];
        for (; p < e; p++) *p = -1;
    }
    self->bD8 = 0;
    self->b178 = 1;
    self->b18C = 0;
    return self;
}

// 0x803E3BD4: FontObj scalar deleting destructor
extern "C" FontObj* fn_803E3BD4(FontObj* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803E3C24: FontObj reset of the per-state tables
// NONMATCHING: 86% the packed-word load is scheduled before the index address (target) and the zero register differs
extern "C" void fn_803E3C24(FontObj* self) {
    self->a08[self->b04] = 0;
    self->a38[self->b04] = 0;
    self->a6C[self->b68] = 0;
    unsigned char c[4];
    c[3] = 0xff; c[2] = 0xff; c[1] = 0xff; c[0] = 0xff;
    self->aA8[self->bA4] = *(int*)c;
    float k = K(0);
    self->f13C = k;
    self->f140 = k;
    self->f144 = K(1);
    self->aDC[self->bD8] = 0;
    self->a10C[self->bD8] = 0;
    self->b178 = 1;
    self->i17C = -1;
    self->b180 = 0;
    self->i184 = -1;
    self->i188 = -1;
}

// 0x803E3CE0: FontObj step (scale + push the current value into the table)
// NONMATCHING: 81% the target re-derives the table index (bD8) in both store blocks; the value test is two signed compares in the target
extern "C" void fn_803E3CE0(FontObj* self) {
    self->f144 = self->f144 * K(2);
    long v = self->aDC[self->bD8];
    if (v < 2 || v > 3) {
        if (v == 0) self->a148[self->bD8] = self->f13C;
    } else {
        self->a148[self->bD8] = self->f13C;
        self->f13C = self->f140;
    }
    self->aDC[self->bD8 + 1] = self->aDC[self->bD8];
    self->a10C[self->bD8 + 1] = self->a10C[self->bD8];
    int nb = self->bD8 + 1;
    self->bD8 = nb;
    self->a10C[nb] = 0;
    self->b178 = 1;
}

// 0x803E3DBC: FontObj step back (undo one push)
#pragma push
#pragma opt_optimizecontrolflow off
extern "C" void fn_803E3DBC(FontObj* self) {
    self->bD8--;
    self->f144 = self->f144 / K(2);
    int b = self->bD8;
    long v = self->aDC[b];
    if (v < 2 || v > 3) {
        if (v == 0) self->f140 = self->f13C;
    } else {
        self->f140 = self->f13C;
        self->f13C = self->a148[b];
    }
    self->b178 = 1;
}
#pragma pop

// 0x803E3E2C: FontObj set current state
// NONMATCHING: 96% the old table value is reloaded for the store (one register differs)
extern "C" void fn_803E3E2C(FontObj* self, long v) {
    int b = self->bD8;
    long old = self->aDC[b];
    if (v == old) return;
    if ((unsigned long)(v - 2) <= 1) {
        if (old == 0) return;
    }
    self->a10C[b] = self->aDC[b];
    self->aDC[self->bD8] = v;
    if (v == 1) {
        self->f140 = self->f13C;
        self->f13C = self->f13C - self->f144;
    }
    self->b178 = 1;
}

// 0x803E3E9C: Owner constructor (returns self)
extern "C" char* fn_803E3E9C(char* self, long arg) {
    *(void**)self = lbl_8049C4C0;
    fn_803E5A70(self + 4, 1, 1);
    *(int*)(self + 0x74) = 640;
    *(int*)(self + 0x78) = 480;
    *(int*)(self + 0x7C) = 0;
    char* s = self + 0x80;
    fn_803E3F6C(s);
    *(void**)s = lbl_80498E48;
    fn_803E3F58(s + 4);
    fn_804023B0(s + 0x10, 0, 0, 0, 0);
    *(long*)(self + 0x7C) = arg;
    *(int*)(self + 0x9C) = 0;
    return self;
}

// 0x803E3F58: zero three words
extern "C" void fn_803E3F58(void* p) {
    int* q = (int*)p;
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
}

// 0x803E3F6C: set vtable word
extern "C" void fn_803E3F6C(void* p) {
    *(void**)p = lbl_80498DA0;
}

// 0x803E3F7C: Owner deleting destructor (virtual base call, subobject destructors, delete hook)
extern "C" char* fn_803E3F7C(char* self, short del) {
    if (self) {
        *(void**)self = lbl_8049C4C0;
        ((FontService*)self)->shutdown();
        fn_803E4678(self);
        fn_803E4488(self);
        char* s = self + 0x80;
        if (s) {
            char* t = s + 0x10;
            if (t) if (t) if (t) if (t) fn_803AA6B8(t, 0);
            t = s + 4;
            if (t) if (t) if (t) if (t) if (t) fn_803A0DE0(t, 0);
            fn_803A969C(s, 0);
        }
        s = self + 4;
        if (s) {
            char* t = s + 0x64;
            if (t) if (t) if (t) fn_803917F0(t, 0);
            t = s + 0x14;
            if (t) if (t) if (t) if (t) fn_80391860(t, 0);
            if (s) if (s) if (s) fn_803917F0(s, 0);
        }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803E40D4: Owner reset (tear down the global objects, clear the current pointer)
extern "C" void fn_803E40D4(char* self) {
    fn_803E4114();
    fn_803E4378(self, *(void**)(self + 0x7C));
    *(int*)(self + 0x7C) = 0;
}

// 0x803E4114: create the font subsystem objects (new hook + constructors + virtual init)
#pragma push
#pragma opt_propagation off
extern "C" void fn_803E4114() {
    fn_804011BC();
    fn_80402098();
    fn_803F0EC8();
    void* p = lbl_8054DA18(0x190, 0);
    if (p) p = fn_803E3AD0((FontObj*)p);
    lbl_8054EB28 = p;
    ((FontService*)p)->init();
    p = lbl_8054DA18(4, 0);
    if (p) p = fn_804128B0(p);
    lbl_8054EC58 = p;
    ((FontService*)p)->init();
    p = lbl_8054DA18(0x10, 0);
    if (p) p = fn_803E9EC8(p);
    lbl_8054ECB0 = p;
    ((FontService*)p)->init();
    p = lbl_8054DA18(0x10, 0);
    if (p) p = fn_803F82AC(p);
    lbl_8054EB40 = p;
    ((FontService*)p)->init();
    p = lbl_8054DA18(0x34, 0);
    if (p) p = fn_803A6A1C(p);
    lbl_8054EDE4 = p;
    ((FontService*)p)->init();
    p = lbl_8054DA18(0x10, 0);
    if (p) p = fn_803E55C0(p);
    lbl_8054ED70 = p;
    ((FontService*)p)->init();
    p = lbl_8054DA18(0x10, 0);
    void* service = p;
    if (service != 0) {
        fn_803E4368(service);
        *(void**)service = lbl_8049C4F0;
        fn_803E4350((char*)service + 4);
    }
    lbl_8054EDE8 = service;
    ((FontService*)service)->init();
    p = lbl_8054DA18(0x10, 0);
    if (p) p = fn_803A58BC(p);
    lbl_8054EB30 = p;
    ((FontService*)p)->init();
    fn_803A5A00(lbl_8054EB30);
}
#pragma pop

// 0x803E4308: Owner-less scalar deleting destructor (raw operator delete)
extern "C" void* fn_803E4308(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803E434C: empty
extern "C" void fn_803E434C() {
}

// 0x803E4350: init of a 3-word list head (self-pointing tail)
extern "C" void fn_803E4350(void* p) {
    int* q = (int*)p;
    q[0] = 0;
    q[1] = 0;
    q[2] = (int)((char*)p + 4);
}

// 0x803E4368: set vtable word
extern "C" void fn_803E4368(void* p) {
    *(void**)p = lbl_8049C500;
}

// 0x803E4378: install the four state objects reported by the first sub-object
extern "C" void fn_803E4378(void* unused, void* o) {
    void* a = 0;
    void* b = 0;
    void* c = 0;
    void* d = 0;
    ((FontProvider*)o)->services(&a, &b, &c, &d);
    fn_803EA0D4(a);
    lbl_8054ECE0 = b;
    ((FontService*)b)->init();
    lbl_8054EB38 = c;
    ((FontService*)c)->init();
    void* p = lbl_8054DA18(0x24, 0);
    if (p) p = fn_803E4C54(p);
    lbl_8054EDE0 = p;
    ((FontService*)p)->init();
    p = lbl_8054DA18(0x14, 0);
    if (p) p = fn_803EC8C4(p);
    lbl_8054EC90 = p;
    ((FontService*)p)->init();
    lbl_8054ECC8 = d;
    ((FontService*)d)->init();
}

// 0x803E4484: empty
extern "C" void fn_803E4484() {
}

// 0x803E4488: release the eight global objects (deleting call through vtable slot 0), then the tables
extern "C" void fn_803E4488(void* unused) {
    if (lbl_8054EB30) ((FontService*)lbl_8054EB30)->release(1);
    lbl_8054EB30 = 0;
    if (lbl_8054EDE4) ((FontService*)lbl_8054EDE4)->release(1);
    lbl_8054EDE4 = 0;
    if (lbl_8054EB40) ((FontService*)lbl_8054EB40)->release(1);
    lbl_8054EB40 = 0;
    if (lbl_8054EB28) ((FontService*)lbl_8054EB28)->release(1);
    lbl_8054EB28 = 0;
    if (lbl_8054EC58) ((FontService*)lbl_8054EC58)->release(1);
    lbl_8054EC58 = 0;
    if (lbl_8054ECB0) ((FontService*)lbl_8054ECB0)->release(1);
    lbl_8054ECB0 = 0;
    if (lbl_8054ED70) ((FontService*)lbl_8054ED70)->release(1);
    lbl_8054ED70 = 0;
    if (lbl_8054EDE8) ((FontService*)lbl_8054EDE8)->release(1);
    lbl_8054EDE8 = 0;
    fn_803F1054();
    fn_804022EC();
    fn_80401200();
}

// 0x803E45F0: deleting destructor of a small object with one subobject at +4
extern "C" char* fn_803E45F0(char* self, short del) {
    if (self) {
        char* s = self + 4;
        if (s) if (s) if (s) if (s) if (s) fn_803A7410(s, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803E4678: release the five later global objects, then fn_803EA0DC
extern "C" void fn_803E4678(void* unused) {
    if (lbl_8054ECC8) ((FontService*)lbl_8054ECC8)->release(1);
    lbl_8054ECC8 = 0;
    if (lbl_8054EC90) ((FontService*)lbl_8054EC90)->release(1);
    lbl_8054EC90 = 0;
    if (lbl_8054EDE0) ((FontService*)lbl_8054EDE0)->release(1);
    lbl_8054EDE0 = 0;
    if (lbl_8054EB38) ((FontService*)lbl_8054EB38)->release(1);
    lbl_8054EB38 = 0;
    if (lbl_8054ECE0) ((FontService*)lbl_8054ECE0)->release(1);
    lbl_8054ECE0 = 0;
    fn_803EA0DC();
}

// 0x803E4760: call through two virtual objects, then release the temporary
#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_803E4760(void* self, void* a, void* b, void* c) {
    void* r;
    FontFactory* g = (FontFactory*)fn_803EA0CC();
    FontService* o = g->create(1);
    o->setup(a, b);
    r = ((FontService*)self)->slot3(a, o, c);
    if (o) o->release(1);
    return r;
}
#pragma pop

// 0x803E4818: resolve a named member through the global object (large virtual-call routine)
// NONMATCHING: 95% branch layout of the early returns in the virtual-call chain
extern "C" void* fn_803E4818(void* self, void* a, void* b, void** out) {
    void* g = fn_803EA0CC();
    void* o = VFN(g, 0x4C, PV)(g);
    if (!o) return 0;
    void* r31 = VFN(b, 0x18, PV)(b);
    void* u = VFN(b, 0x14, PV)(b);
    fn_803AD9AC(o, u);
    if ((long)r31 == 1) {
        *out = (void*)7;
        return 0;
    }
    g = fn_803EA0CC();
    r31 = VFN(g, 0x40, PVPP)(g, o, a);
    if (!r31) {
        if (o) VFN(o, 0x14, FVL)(o, 1);
        *out = (void*)1;
        return 0;
    }
    *out = VFN(r31, 0x12C, PVP)(r31, b);
    if (*out) {
        if (o) VFN(o, 0x14, FVL)(o, 1);
        return 0;
    }
    VFN(o, 0x18, FVP)(o, r31);
    VFN(r31, 0x130, FV)(r31);
    long val = *(long*)((char*)r31 + 0x14);
    *out = (void*)val;
    if (val != 0) {
        if (o) VFN(o, 0x14, FVL)(o, 1);
        return 0;
    }
    fn_803E4B24(self, r31);
    if (r31) VFN(r31, 0x08, FVL)(r31, 1);
    fn_803AA388((char*)self + 0x80, o);
    void* x = VFN(o, 0x48, PV)(o);
    short sA = (short)(long)VFN(o, 0x44, PV)(o);
    short sB = (short)(long)x;
    FontObj* f = (FontObj*)lbl_8054EB28;
    f->s9C = sA;
    f->s9E = sB;
    if (*(long*)((char*)o + 0x58)) fn_803F8378(lbl_8054EB40);
    char t1[8];
    char t2[8];
    fn_80417978(t1, 1);
    VFN(o, 0x18, FVP)(o, t1);
    fn_80417978(t2, 0);
    VFN(o, 0x18, FVP)(o, t2);
    fn_80417AA4(t2, 0);
    fn_80417AA4(t1, 0);
    return o;
}
