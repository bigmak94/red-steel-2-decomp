// Magma widget packet D0620 (0x803A9A84-0x803AA334, speed mode = default "magma" profile).
// Recursive sibling-chain search (unrolled by the inliner), class-id getters, QueryInterface-style casts,
// member-pointer tests, a Magma class static initialiser with a memset loop.

#define VSLOT(obj, off) ((*(void***)(obj))[(off) / 4])
#define VCALLP(obj, off) (((void*(*)(void*))VSLOT(obj, off))(obj))   // virtual call returning an object pointer

struct Obj18 { void* vptr; void* p4; void* p8; void* pC; unsigned char b10, b11, b12, b13, b14; };
extern Obj18 lbl_8053FB40;                        // static object (0x18 bytes), its own vtable
extern unsigned long lbl_80550FC0, lbl_80550FA8;  // class ids
extern void (*lbl_8054DA1C)(void*);               // Magma operator delete hook (called through a pointer)
extern char lbl_8053FB90[];                       // static class descriptor / object
extern char lbl_8053FB68[];                       // static object (0x28 bytes)
extern char lbl_8053FB58[];
extern char lbl_80498E20[], lbl_80498E00[], lbl_8049CAC8[];
extern char lbl_8054D878, lbl_8054EC68;
extern void* lbl_8054EC6C;                        // registrar object (vptr only)
extern char lbl_80497EA0[], lbl_80498DE8[];
extern unsigned long lbl_8042DF28[];

extern "C" {
long fn_8040132C(void* a, void* b);               // match test (a, b)
void* fn_803A9A84(void* self, void* arg);
long fn_803A9D64(void* self, void* arg);
void* fn_803A9DAC(void* self, void* arg);
void fn_804012AC(void*);                          // registrar base constructor
void fn_80402030(void*);                          // per-level registration step
void fn_8039FE30(void*);                          // registrar destructor
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_803F0E08();
}

// 0x803A9A84: depth-first search of the sibling chain (v8() = next): unrolled 8 times by the inliner
// NONMATCHING: 87% logic verified; original keeps self in r31 and arg in r30 and returns found nodes early (mr r3,r31; b epilogue) per step, our join is shared
extern "C" void* fn_803A9A84(void* self, void* arg) {
    void* n = self;
    void* a = arg;
    void* r;
    if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
    else {
        n = VCALLP(n, 0x28);
        if (n) {
            if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
            else {
                n = VCALLP(n, 0x28);
                if (n) {
                    if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
                    else {
                        n = VCALLP(n, 0x28);
                        if (n) {
                            if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
                            else {
                                n = VCALLP(n, 0x28);
                                if (n) {
                                    if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
                                    else {
                                        n = VCALLP(n, 0x28);
                                        if (n) {
                                            if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
                                            else {
                                                n = VCALLP(n, 0x28);
                                                if (n) {
                                                    if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
                                                    else {
                                                        n = VCALLP(n, 0x28);
                                                        if (n) {
                                                            if (fn_803A9D64(n, a)) r = n;
                                                            else {
                                                                n = VCALLP(n, 0x28);
                                                                if (n) r = fn_803A9A84(n, a); else r = 0;
                                                            }
                                                        } else r = 0;
                                                    }
                                                } else r = 0;
                                            }
                                        } else r = 0;
                                    }
                                } else r = 0;
                            }
                        } else r = 0;
                    }
                } else r = 0;
            }
        } else r = 0;
    }
    return r;
}

// 0x803A9D64: test of one node (out of line in the original: not inlined into the search above)
// NONMATCHING: 99% (the vtable load uses r4 instead of r12)
extern "C" long fn_803A9D64(void* self, void* arg) {
    return fn_8040132C(VCALLP(self, 0x8), arg);
}

// 0x803A9DA4: class id getter
extern "C" unsigned long fn_803A9DA4() { return lbl_80550FC0; }

// 0x803A9DAC: the same sibling-chain search for a second class (recursion on itself)
// NONMATCHING: 89% same unrolled search as fn_803A9A84 (register assignment of self/arg differs)
extern "C" void* fn_803A9DAC(void* self, void* arg) {
    void* n = self;
    void* a = arg;
    void* r;
    if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
    else {
        n = VCALLP(n, 0x28);
        if (n) {
            if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
            else {
                n = VCALLP(n, 0x28);
                if (n) {
                    if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
                    else {
                        n = VCALLP(n, 0x28);
                        if (n) {
                            if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
                            else {
                                n = VCALLP(n, 0x28);
                                if (n) {
                                    if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
                                    else {
                                        n = VCALLP(n, 0x28);
                                        if (n) {
                                            if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
                                            else {
                                                n = VCALLP(n, 0x28);
                                                if (n) {
                                                    if (fn_8040132C(VCALLP(n, 0x8), a)) r = n;
                                                    else {
                                                        n = VCALLP(n, 0x28);
                                                        if (n) {
                                                            if (fn_803A9D64(n, a)) r = n;
                                                            else {
                                                                n = VCALLP(n, 0x28);
                                                                if (n) r = fn_803A9DAC(n, a); else r = 0;
                                                            }
                                                        } else r = 0;
                                                    }
                                                } else r = 0;
                                            }
                                        } else r = 0;
                                    }
                                } else r = 0;
                            }
                        } else r = 0;
                    }
                } else r = 0;
            }
        } else r = 0;
    }
    return r;
}

// 0x803AA08C / 0x803AA098: address of the static object
extern "C" void* fn_803AA08C() { return &lbl_8053FB40; }
extern "C" void* fn_803AA098() { return &lbl_8053FB40; }

// 0x803AA0A4 / 0x803AA0C4: QueryInterface by class id (self or 0)
extern "C" void* fn_803AA0A4(void* self, unsigned long id) {
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803AA0C4(void* self, unsigned long id) {
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803AA0E4: static initialiser of this TU (static object, registrar, a 0x1d0-byte zeroing loop)
// NONMATCHING: 88% logic verified; registration order is exact; the compiler unrolls the zeroing loop 2x (original does not), lbl_8053FB68 base register differs
struct Tri { unsigned long w0, w1, w2; };
extern "C" void fn_803AA0E4() {
    lbl_8053FB40.vptr = lbl_80498E20 + 0x14;
    lbl_8053FB40.p4 = &lbl_8054D878;
    lbl_8053FB40.p8 = 0;
    lbl_8053FB40.pC = &lbl_8054EC68;
    lbl_8053FB40.b10 = 1; lbl_8053FB40.b11 = 0; lbl_8053FB40.b12 = 0; lbl_8053FB40.b13 = 0; lbl_8053FB40.b14 = 0;
    fn_804012AC(&lbl_8054EC6C);
    lbl_8054EC6C = lbl_80497EA0; fn_80402030(&lbl_8054EC6C);
    lbl_8054EC6C = lbl_80498DE8; fn_80402030(&lbl_8054EC6C);
    __register_global_object(&lbl_8054EC6C, (void*)fn_8039FE30, lbl_8053FB58);
    char* o = lbl_8053FB68;
    *(void**)o = lbl_80498E00;
    *(void**)(o + 0x4) = 0;
    *(void**)(o + 0x8) = 0;
    const unsigned long* t = lbl_8042DF28;
    unsigned long w0 = t[0], w1 = t[1];
    *(unsigned long*)(o + 0xc) = w0;
    *(unsigned long*)(o + 0x10) = w1;
    unsigned long w2 = t[2];
    *(unsigned long*)(o + 0x14) = w2;
    *(unsigned long*)(o + 0x18) = w0;
    *(unsigned long*)(o + 0x1c) = w1;
    *(unsigned long*)(o + 0x20) = w2;
    o[0x24] = 0;
    *(unsigned long*)(lbl_8053FB90 + 0x4) = 0;
    *(unsigned long*)(lbl_8053FB90 + 0x8) = 0;
    *(unsigned long*)(lbl_8053FB90 + 0xc) = 0;
    *(void**)lbl_8053FB90 = lbl_8049CAC8;
    char* p = lbl_8053FB90 + 0xc;
    long n = 0x3a;
    while (n-- > 0) {
        *(unsigned long*)(p + 4) = 0;
        p += 8;
        *(unsigned long*)p = 0;
    }
    lbl_8053FB90[0x1e0] = 0; lbl_8053FB90[0x1e1] = 0; lbl_8053FB90[0x1e2] = 0;
    if (*(unsigned long*)(lbl_8053FB68 + 0x4)) fn_803F0E08();
}

// 0x803AA24C: field at +4 of the object
extern "C" void* fn_803AA24C(void* self) { return ((void**)self)[1]; }

// 0x803AA254: flags word from two member-pointer tests (bit 0x10: ptmf at +0x18, bit 0x8: ptmf at +0xc)
class PMClass;
typedef void (PMClass::*PMF)(long, long);
extern "C" unsigned long fn_803AA254(char* self) {
    unsigned long m1 = (*(PMF*)(self + 0x18)) ? 0x10 : 0;
    unsigned long m2 = (*(PMF*)(self + 0xc)) ? 0x8 : 0;
    return *(unsigned long*)(self + 0x8) | (m2 | m1);
}

// 0x803AA2C0: byte at +0x24
extern "C" unsigned long fn_803AA2C0(void* self) { return ((unsigned char*)self)[0x24]; }

// 0x803AA2C8 / 0x803AA2FC: call through the member-function pointer stored in self (at +0xc / +0x18) on a
// 0x803AA2C8 NONMATCHING: 99% the original calls runtime thunk fn_802A61B4, the member-pointer call here uses __ptmf_scall
class PMVClass { public: virtual void vf(); };
typedef void (PMVClass::*PMFV)(long, long);
extern "C" void fn_803AA2C8(PMVClass* a, char* self, long x, long y) { (a->*(*(PMFV*)(self + 0xc)))(x, y); }
extern "C" void fn_803AA2FC(char* self, PMClass* a, long x, long y) { (a->*(*(PMF*)(self + 0x18)))(x, y); }
