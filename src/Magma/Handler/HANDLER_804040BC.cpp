// Magma handler class kit (packet D0743, speed mode = default "magma" profile).
// Class descriptor lbl_8054A170, handler object lbl_8054A1C0, registrar lbl_8054EF3C (dtor fn_804040C8).

struct ClassDesc {                                  // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct Cls;
typedef long (Cls::*PMF2)(long, long);

struct MgmHandler {                                 // handler object (only the offsets used here)
    void* f0;                                       // 0x00 owned pointer, deleted with lbl_8054DA1C
    long f4;                                        // 0x04
    long f8;                                        // 0x08
    PMF2 pmfC;                                      // 0x0c member function pointer (12 bytes, incomplete class)
    PMF2 pmf18;                                     // 0x18 member function pointer
    unsigned char f24;                              // 0x24
};

struct Vec3 { long x, y, z; };
struct Obj198 {                                     // static object lbl_8054A198
    void* vptr; long f4; long f8; Vec3 v1; Vec3 v2; unsigned char f24;
};

struct Obj1C0 {                                     // static object lbl_8054A1C0 (size 0x1e3)
    void* vptr; long f4; long f8; long fc; long w[112];
    unsigned char pad1d0[0x10];
    unsigned char b1e0, b1e1, b1e2;
};

extern void (*lbl_8054DA1C)(void*);                 // delete hook of Magma (called through a pointer)
extern ClassDesc lbl_8054A170;
extern Obj1C0 lbl_8054A1C0;
extern Obj198 lbl_8054A198;
extern char lbl_8054A188[];                         // __register_global_object chain node
extern char lbl_8054DA28, lbl_8054EF38;             // small data: addresses only
extern void* lbl_8054EF3C;                          // registrar object (vptr-like slot)
extern char lbl_8049E638[], lbl_8049E618[], lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[];
extern char lbl_80497E88[], lbl_8049E600[], lbl_8049CAC8[];
extern Vec3 lbl_8042DF28;
extern unsigned long lbl_80551308, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;

extern "C" {
void fn_804012AC(void*);                            // registrar base constructor
void fn_804012E8(void*, long);                      // registrar base destructor
void fn_80402030(void*);                            // registration step
void fn_80402BC4(void*, long, unsigned char*);
void fn_802A5A10(void*);                            // operator delete
void fn_803F0E08(void*);
int __ptmf_test(void*);
void* __register_global_object(void* obj, void* dtor, void* chain);
}

// 0x804040BC: address of the handler object
extern "C" void* fn_804040BC() { return &lbl_8054A1C0; }

// 0x804040C8: destructor of the registrar object (five nested levels around the base dtor)
extern "C" void* fn_804040C8(void* self, short del) {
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
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80404134: reset of the handler's owned pointer, then a call with a local byte
// NONMATCHING: 86.7% the zero stored to f4 is CSE'd into a callee-saved register (original: subf r0,r0,r0 per use)
extern "C" void fn_80404134(MgmHandler* self, long, long x) {
    long t = *(volatile long*)&self->f4;
    self->f4 = t - t;
    void* p = self->f0;
    if (p) {
        lbl_8054DA1C(p);
        self->f0 = 0;
        self->f8 = 0;
    }
    unsigned char tmp = 0;
    fn_80402BC4(self, x, &tmp);
}

// 0x804041B0 / 0x804041BC: address of the class descriptor
extern "C" void* fn_804041B0() { return &lbl_8054A170; }
extern "C" void* fn_804041BC() { return &lbl_8054A170; }

// 0x804041C8: class id of the handler class
extern "C" unsigned long fn_804041C8() { return lbl_80551308; }

// 0x804041D0 / 0x80404214: QueryInterface by class id (this or 0)
extern "C" void* fn_804041D0(void* self, unsigned long id) {
    if (id == lbl_80551308) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_80404214(void* self, unsigned long id) {
    if (id == lbl_80551308) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x80404258: static initialiser of the handler TU (class descriptor, registrar, static objects, zeroing loop)
// NONMATCHING: 90.8% the Obj198 base register and the zeroing loop (end-pointer compare, not bdnz) are allocated differently
extern "C" void fn_80404258() {
    ClassDesc* d = &lbl_8054A170;
    d->name = lbl_8049E638 + 0x14;
    d->idptr = &lbl_8054DA28;
    d->p8 = 0;
    d->pC = &lbl_8054EF38;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EF3C);
    lbl_8054EF3C = lbl_80497EA0; fn_80402030(&lbl_8054EF3C);
    lbl_8054EF3C = lbl_80498DE8; fn_80402030(&lbl_8054EF3C);
    lbl_8054EF3C = lbl_8049B1A8; fn_80402030(&lbl_8054EF3C);
    lbl_8054EF3C = lbl_80497E88; fn_80402030(&lbl_8054EF3C);
    lbl_8054EF3C = lbl_8049E600; fn_80402030(&lbl_8054EF3C);
    __register_global_object(&lbl_8054EF3C, (void*)fn_804040C8, lbl_8054A188);

    Obj198* o = &lbl_8054A198;
    o->vptr = lbl_8049E618;
    o->f4 = 0;
    o->f8 = 0;
    long a = lbl_8042DF28.x;
    long b = lbl_8042DF28.y;
    o->v1.x = a;
    o->v1.y = b;
    long c = lbl_8042DF28.z;
    o->v1.z = c;
    o->v2.x = a;
    o->v2.y = b;
    o->v2.z = c;
    o->f24 = 0;

    lbl_8054A1C0.f4 = 0;
    lbl_8054A1C0.f8 = 0;
    lbl_8054A1C0.fc = 0;
    lbl_8054A1C0.vptr = lbl_8049CAC8;
    unsigned long* p = (unsigned long*)((char*)&lbl_8054A1C0 + 0xc);
    unsigned long* end = p + 116;
    for (; p != end; p += 2) {
        p[1] = 0;
        p[2] = 0;
    }
    lbl_8054A1C0.b1e0 = 0;
    lbl_8054A1C0.b1e1 = 0;
    lbl_8054A1C0.b1e2 = 0;
    if (lbl_8054A198.f4) fn_803F0E08(&lbl_8054A1C0);
}

// 0x804043FC: a field of the handler
extern "C" long fn_804043FC(MgmHandler* self) { return self->f4; }

// 0x80404404: f8 OR-ed with two flags from member-function-pointer tests
// NONMATCHING: 99.6% the flag masks are scheduled differently
extern "C" unsigned long fn_80404404(MgmHandler* self) {
    unsigned long a = (unsigned long)(-(__ptmf_test(&self->pmf18) != 0)) & 0x10;
    unsigned long b = (unsigned long)(-(__ptmf_test(&self->pmfC) != 0)) & 0x8;
    return self->f8 | (a | b);
}

// 0x80404470: a byte field of the handler
extern "C" unsigned char fn_80404470(MgmHandler* self) { return self->f24; }

// 0x80404478: call of the member function pointer at self+0xc with (b, c)
// NONMATCHING: 99.6% the original calls the helper fn_802A61B4, not __ptmf_scall
extern "C" long fn_80404478(Cls* obj, MgmHandler* self, long b, long c) {
    return (obj->*self->pmfC)(b, c);
}

// 0x804044AC: call of the member function pointer at self+0x18 with (b, c)
extern "C" long fn_804044AC(MgmHandler* self, Cls* obj, long b, long c) {
    return (obj->*self->pmf18)(b, c);
}
