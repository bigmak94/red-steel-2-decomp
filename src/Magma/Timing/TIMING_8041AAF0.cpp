// Magma "MGM:Timing" packet D0785 (0x8041AAF0-0x8041B0E8). Speed mode = default "magma" profile, no extra header.
// Class kit of one timing class: class-id getter / QueryInterface, registrar destructors, a static initialiser that
// fills the class descriptor and two static objects, a constructor with bit-fields and a pointer-to-member pair at
// 0x0c and 0x18 (called through __ptmf_test / __ptmf_scall).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct Triple { unsigned long a, b, c; };          // 12-byte constant record

// one entry of the 0x28-byte record array lbl_8054C810
struct Rec {
    void* vptr;                                    // 0x00
    unsigned long w4;                              // 0x04
    unsigned long w8;                              // 0x08
    Triple t0c;                                    // 0x0c
    Triple t18;                                    // 0x18
    unsigned char b24;                             // 0x24
    unsigned char pad[3];
};

// timing object: vptr, two words, pointer-to-member at 0x0c and at 0x18, flag byte at 0x24
struct Tmr {
    void* vptr;                                    // 0x00
    unsigned long w4;                              // 0x04
    unsigned long w8;                              // 0x08
    unsigned long pm0c[2];                         // 0x0c member function pointer
    unsigned long w14;                             // 0x14
    unsigned long pm18[2];                         // 0x18 member function pointer
    unsigned long w20;                             // 0x20
    unsigned char b24;                             // 0x24
};

extern ClassDesc lbl_8054C7E8;                     // class descriptor of this class
extern char lbl_804A04B8[];                        // class name string
extern char lbl_8054DAB0, lbl_8054F028;            // small data objects (only their addresses are used)
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_804A0560[], lbl_804A0468[];   // registration steps
extern char lbl_804A0498[], lbl_8049CAC8[], lbl_80497750[], lbl_80497468[], lbl_80497760[], lbl_804A0518[];
extern char lbl_8054C800[], lbl_8054CA44[], lbl_8054CA50[];                                 // __register_global_object chains
extern void* lbl_8054F02C;                         // registrar object of the class descriptor (vptr only)
extern Rec lbl_8054C810[2];                        // two 0x28-byte records
extern char lbl_8054C860[];                        // large static object (vptr at 0, zeroed body)
extern Triple lbl_8042DF28;                        // 12-byte constant
extern Triple lbl_804A048C, lbl_804A0480;          // 12-byte constants
extern char lbl_8053F3F0[0x20];                    // static object (constructed by fn_8040085C), vptr at 0
extern void* lbl_8054EB7C;                         // static registrar object (vptr only)
extern signed char lbl_8054EB9A, lbl_8054EBAC;     // "already registered" flags
extern unsigned long lbl_80551470, lbl_80551478, lbl_80551150, lbl_80550FC0, lbl_80550FA8;   // class ids
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)

extern "C" {
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void fn_803D05EC(void* self);                      // base constructor of the timing class
void fn_8040085C(void*, long, long, long, void*);  // constructor of a static object (name argument)
void fn_803F0E08(void* obj, void* rec);            // handles a record of lbl_8054C810 (if its flag is set)
void fn_8039C5FC(void);                            // destructor of lbl_8053F3F0
void fn_8039D144(void);                            // destructor of lbl_8054EB7C
int __ptmf_test(void*);
void* __register_global_object(void* obj, void* dtor, void* chain);
}

// 0x8041AAF0: destructor of the registrar object lbl_8054F02C (base destructor, delete when del > 0); five levels
extern "C" void* fn_8041AAF0(void* self, short del) {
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

// 0x8041AB5C: destructor of a four-level registrar object
extern "C" void* fn_8041AB5C(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    fn_804012E8(self, 0);
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8041ABC4 / 0x8041ABD0: address of the static class descriptor
extern "C" void* fn_8041ABC4() { return &lbl_8054C7E8; }
extern "C" void* fn_8041ABD0() { return &lbl_8054C7E8; }

// 0x8041ABDC: class id getter
extern "C" unsigned long fn_8041ABDC() { return lbl_80551470; }

// 0x8041ABE4 / 0x8041AC28: QueryInterface by class id (this or 0)
extern "C" void* fn_8041ABE4(void* self, unsigned long id) {
    if (id == lbl_80551470) return self;
    if (id == lbl_80551478) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_8041AC28(void* self, unsigned long id) {
    if (id == lbl_80551470) return self;
    if (id == lbl_80551478) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x8041AC6C / 0x8041AC70: empty functions
extern "C" void fn_8041AC6C() {}
extern "C" void fn_8041AC70() {}

// 0x8041AC74: static initialiser (class descriptor, registrar object with five steps, two static records, the
// large static object with its zeroed body, the flag-guarded static objects)
// NONMATCHING: 87.3% register allocation and the record/flag-object address materialisation differ; the zeroing loop is unrolled 2x by the compiler (the original is a plain bdnz loop); same memory writes
extern "C" void fn_8041AC74() {
    ClassDesc* d = &lbl_8054C7E8;
    d->name = lbl_804A04B8;
    d->idptr = &lbl_8054DAB0;
    d->p8 = 0;
    d->pC = &lbl_8054F028;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054F02C);
    lbl_8054F02C = lbl_80497EA0; fn_80402030(&lbl_8054F02C);
    lbl_8054F02C = lbl_80498DE8; fn_80402030(&lbl_8054F02C);
    lbl_8054F02C = lbl_8049B1A8; fn_80402030(&lbl_8054F02C);
    lbl_8054F02C = lbl_804A0560; fn_80402030(&lbl_8054F02C);
    lbl_8054F02C = lbl_804A0468; fn_80402030(&lbl_8054F02C);
    __register_global_object(&lbl_8054F02C, (void*)fn_8041AAF0, lbl_8054C800);

    Rec* e = lbl_8054C810;
    void* vt = lbl_804A0498;
    e->vptr = vt;
    e->w4 = 0;
    e->w8 = 0;
    {
        const Triple* s0 = &lbl_8042DF28;
        e->t0c = *s0;
        e->t18 = *s0;
    }
    e->b24 = 0;
    e[1].vptr = vt;
    e[1].w4 = 0x72;
    e[1].w8 = 0;
    {
        Triple* s1 = (Triple*)&lbl_804A048C;
        e[1].t0c = *s1;
    }
    {
        Triple* s2 = (Triple*)&lbl_804A0480;
        e[1].t18 = *s2;
    }
    e[1].b24 = 0;

    char* o = lbl_8054C860;
    *(unsigned long*)(o + 4) = 0;
    *(unsigned long*)(o + 8) = 0;
    *(unsigned long*)(o + 0xc) = 0;
    *(void**)o = lbl_8049CAC8;
    unsigned long* q = (unsigned long*)(o + 0xc);
    long n = 0x3a;
    while (n--) {
        q[1] = 0;
        q = (unsigned long*)((char*)q + 8);
        *q = 0;
    }
    *(unsigned char*)(o + 0x1e0) = 0;
    *(unsigned char*)(o + 0x1e1) = 0;
    *(unsigned char*)(o + 0x1e2) = 0;

    unsigned long i = 0;
    Rec* r29 = lbl_8054C810;
    Rec* r28 = r29;
    do {
        if (r29->w4) fn_803F0E08(o, r28);
        r29++;
        r28++;
        i++;
    } while (i < 2);

    if (!lbl_8054EB9A) {
        fn_8040085C(lbl_8053F3F0, 0xc, 0, 0x20, lbl_804A04B8 + 0x19);
        *(void**)lbl_8053F3F0 = lbl_80497750;
        __register_global_object(lbl_8053F3F0, (void*)fn_8039C5FC, lbl_8054CA44);
        lbl_8054EB9A = 1;
    }
    if (!lbl_8054EBAC) {
        fn_804012AC(&lbl_8054EB7C);
        lbl_8054EB7C = lbl_80497468; fn_80402030(&lbl_8054EB7C);
        lbl_8054EB7C = lbl_80497760; fn_80402030(&lbl_8054EB7C);
        __register_global_object(&lbl_8054EB7C, (void*)fn_8039D144, lbl_8054CA50);
        lbl_8054EBAC = 1;
    }
}

// 0x8041AF64: word at 0x04
extern "C" unsigned long fn_8041AF64(Tmr* self) { return self->w4; }

// 0x8041AF6C: word at 0x08 or-ed with the two member-pointer tests (0x18 -> 0x10, 0x0c -> 0x08)
// NONMATCHING: 92.2% the flag bits are computed in the same order, the final or-ing order differs
extern "C" unsigned long fn_8041AF6C(Tmr* self) {
    unsigned long r31 = ((-(long)(__ptmf_test(self->pm18) != 0)) & 0x10);
    unsigned long r0 = ((-(long)(__ptmf_test(self->pm0c) != 0)) & 0x8);
    r0 = r0 | r31;
    return r0 | self->w8;
}

// 0x8041AFD8: byte at 0x24
extern "C" unsigned char fn_8041AFD8(Tmr* self) { return self->b24; }

// 0x8041AFE0: calls the member pointer at 0x0c of self with this = x and the two arguments
// NONMATCHING: 99.6% the call goes to the unnamed fn_802A61B4 in the original, the member-pointer call emits __ptmf_scall
struct Callee;
typedef void (Callee::*PMF2)(long, long);
extern "C" void fn_8041AFE0(void* x, Tmr* self, long a, long b) {
    (((Callee*)x)->*(*(PMF2*)self->pm0c))(a, b);
}

// 0x8041B014: calls the member pointer at 0x18 of self with this = obj and the two arguments
extern "C" void fn_8041B014(Tmr* self, void* obj, long a, long b) {
    (((Callee*)obj)->*(*(PMF2*)self->pm18))(a, b);
}

// bit fields of the word at 0x10 (its top byte, then six one-bit flags in the next byte)
struct Bits10 {
    unsigned long t8 : 8;
    unsigned char f0 : 1;
    unsigned char f1 : 1;
    unsigned char f2 : 1;
    unsigned char f3 : 1;
    unsigned char f4 : 1;
    unsigned char f5 : 1;
    unsigned char f6 : 2;
    unsigned long rest : 16;
};

// 0x8041B04C: constructor (base constructor, vptr, pointer-to-member word 0x0c = 0, bit fields at 0x10, word 9 at 0x14)
extern "C" Tmr* fn_8041B04C(Tmr* self) {
    fn_803D05EC(self);
    self->vptr = lbl_804A0518;
    self->pm0c[0] = 0;
    Bits10* b = (Bits10*)&self->pm0c[1];
    b->t8 = 0;
    b->f0 = 0; b->f1 = 0; b->f2 = 0; b->f3 = 0; b->f4 = 0; b->f5 = 0;
    self->w14 = 9;
    return self;
}

// 0x8041B0D8: word at 0x0c
extern "C" unsigned long fn_8041B0D8(Tmr* self) { return self->pm0c[0]; }

// 0x8041B0E0: store word at 0x0c
extern "C" void fn_8041B0E0(Tmr* self, unsigned long v) { self->pm0c[0] = v; }
