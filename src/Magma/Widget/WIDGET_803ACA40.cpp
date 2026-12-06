// Magma widget class kit (packet D0625): virtual-slot helpers, class-id getters and QueryInterface, deleting
// destructors, ptmf dispatch and the static initialiser of the TU. Speed mode = the default "magma" profile.
struct MgmW {                                       // widget base as used here: slot 0x28 = v8
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
};

struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);

struct ClassDesc {                                  // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct Tri { unsigned long a, b, c; };               // 12-byte block copied by the initialiser
struct Ent28 {                                       // 0x28-byte entry of lbl_8053FE40
    void* vt; long w4; long w8; Tri ta; Tri tb; unsigned char b24; char pad[3];
};
struct Obj12 { void* vt; unsigned long rest[2]; };
struct Obj20 { void* vt; unsigned long rest[7]; };
struct Big { void* vt; void* f4; unsigned long w8; unsigned long wC; unsigned long rest[0x1D0 / 4];
             unsigned char b1E0, b1E1, b1E2; };

extern ClassDesc lbl_8053FDF0;
extern char lbl_80498FD0[], lbl_80498FA0[], lbl_80498FB0[], lbl_8049CAC8[];
extern char lbl_8054D890, lbl_8054EC80;
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497F70[], lbl_80498F58[];
extern char lbl_8053FE08[], lbl_8053FE14[];
extern void* lbl_8054EC84;                           // registrar object (vptr only), sda21
extern Obj20 lbl_8053FE20;
extern Ent28 lbl_8053FE40[3];
extern Tri lbl_8042DF28, lbl_80498F7C, lbl_80498F70, lbl_80498F94, lbl_80498F88;
extern Big lbl_8053FEB8;
extern Obj12 lbl_8053F32C, lbl_8053F444;
extern signed char lbl_8054EB93, lbl_8054EB9D, lbl_8054EBA5, lbl_8054EBAF;
extern void* lbl_8054EB60;
extern void* lbl_8054EB88;
extern char lbl_80497600[], lbl_80497538[], lbl_80497468[], lbl_80497610[], lbl_804977C0[];
extern char lbl_8054009C[], lbl_805400A8[], lbl_805400B4[], lbl_805400C0[];
extern void (*lbl_8054DA1C)(void*);                  // Magma delete hook
extern unsigned long lbl_80550FD8, lbl_80550F28, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern void* lbl_8055125C;

extern "C" {
void fn_804012AC(void*);                             // registrar base constructor
void fn_80402030(void*);                             // per-level registration step
void fn_804012E8(void* self, long del);              // registrar base destructor
void fn_802A5A10(void* p);                           // operator delete
void fn_804008CC(void* self, long del);              // base destructor of fn_803AD058
void fn_8040085C(void* obj, long size, long a, long b, void* c);
void fn_803F0E08(void* a, void* b);
long __ptmf_test(void* p);
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_8039C12C();
void fn_8039C80C();
void fn_8039CD1C();
void fn_8039D30C();
}

// 0x803ACA40: calls v8() on self, then reads the pointer at +0x18 of the result; if it does not point back to
// self, copies the first word of other->v8() (or the global lbl_8055125C when that is null) into self+0x1C
extern "C" void fn_803ACA40(MgmW* self, MgmW* other) {
    void* q = *(void**)((char*)self->v8() + 0x18);
    if (*(void**)q == (void*)self) return;
    void* r = other->v8();
    void* v;
    if (r == 0) v = lbl_8055125C;
    else v = *(void**)r;
    *(void**)((char*)self + 0x1c) = v;
}

// 0x803ACAC0: word at +0x14
extern "C" void* fn_803ACAC0(void* self) { return *(void**)((char*)self + 0x14); }

// 0x803ACAC8: scalar deleting destructor of the registrar object (six nested levels, base dtor fn_804012E8)
extern "C" void* fn_803ACAC8(void* self, short del) {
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

// 0x803ACB38 / 0x803ACB44: address of the static class descriptor
extern "C" void* fn_803ACB38() { return &lbl_8053FDF0; }
extern "C" void* fn_803ACB44() { return &lbl_8053FDF0; }

// 0x803ACB50: class id of the class
extern "C" unsigned long fn_803ACB50() { return lbl_80550FD8; }

// 0x803ACB58 / 0x803ACBA8: QueryInterface by class id (this or 0)
extern "C" void* fn_803ACB58(void* self, unsigned long id) {
    if (id == lbl_80550FD8) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803ACBA8(void* self, unsigned long id) {
    if (id == lbl_80550FD8) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803AD058: scalar deleting destructor (base fn_804008CC, delete through the Magma hook)
extern "C" void* fn_803AD058(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803AD0C4: word at +4
extern "C" void* fn_803AD0C4(void* self) { return *(void**)((char*)self + 4); }

// NONMATCHING: 92.6% register allocation of the flag merge (target keeps the word at +8 in r3, the OR in r0)
// 0x803AD0CC: word at +8 | 0x10 if the pmf at +0x18 is set | 0x08 if the pmf at +0xC is set
extern "C" unsigned long fn_803AD0CC(void* self) {
    long m1 = (__ptmf_test((char*)self + 0x18) != 0 ? -1 : 0) & 0x10;
    long m2 = (__ptmf_test((char*)self + 0xC) != 0 ? -1 : 0) & 0x08;
    long m = m2 | m1;
    unsigned long w = *(unsigned long*)((char*)self + 8);
    return w | m;
}

// 0x803AD138: byte at +0x24
extern "C" unsigned char fn_803AD138(void* self) { return *(unsigned char*)((char*)self + 0x24); }

// NONMATCHING: 99.6% the original calls fn_802A61B4 (__ptmf_scall4, the 4-byte-pmf helper), this build calls __ptmf_scall
// 0x803AD140: calls the pmf stored at holder+0xC on self with (a, b) (runtime __ptmf_scall4)
extern "C" void fn_803AD140(PMF_Target* self, void* holder, long a, long b) {
    (self->*(*(PMF*)((char*)holder + 0xC)))(a, b);
}

// 0x803AD174: calls the pmf stored at self+0x18 on obj with (a, b) (runtime __ptmf_scall)
extern "C" void fn_803AD174(void* self, PMF_Target* obj, long a, long b) {
    (obj->*(*(PMF*)((char*)self + 0x18)))(a, b);
}

// NONMATCHING: 86.0% the zero loop over 0x1D0 bytes is a bdnz loop in the original (not reproduced: speed mode unrolls counted for-loops and a do-while keeps subi/bne), and the entry copies differ in register choice
// ---- 0x803ACBF8: static initialiser of the widget TU (class descriptor, registrar object, objects, chains)
static inline void copy_tri_split(Tri* d, const Tri* s) {
    unsigned long a = s->a;
    unsigned long b = s->b;
    d->a = a;
    d->b = b;
    unsigned long c = s->c;
    d->c = c;
}

extern "C" void fn_803ACBF8() {
    lbl_8053FDF0.name = lbl_80498FD0;
    lbl_8053FDF0.idptr = &lbl_8054D890;
    lbl_8053FDF0.p8 = 0;
    lbl_8053FDF0.pC = &lbl_8054EC80;
    lbl_8053FDF0.b10 = 1; lbl_8053FDF0.b11 = 0; lbl_8053FDF0.b12 = 0; lbl_8053FDF0.b13 = 0; lbl_8053FDF0.b14 = 0;
    fn_804012AC(&lbl_8054EC84);
    lbl_8054EC84 = lbl_80497EA0; fn_80402030(&lbl_8054EC84);
    lbl_8054EC84 = lbl_80498DE8; fn_80402030(&lbl_8054EC84);
    lbl_8054EC84 = lbl_8049B1A8; fn_80402030(&lbl_8054EC84);
    lbl_8054EC84 = lbl_80497E88; fn_80402030(&lbl_8054EC84);
    lbl_8054EC84 = lbl_80497F70; fn_80402030(&lbl_8054EC84);
    lbl_8054EC84 = lbl_80498F58; fn_80402030(&lbl_8054EC84);
    __register_global_object(&lbl_8054EC84, (void*)fn_803ACAC8, lbl_8053FE08);
    fn_8040085C(&lbl_8053FE20, 0x20, 1, 0, 0);
    lbl_8053FE20.vt = lbl_80498FA0;
    __register_global_object(&lbl_8053FE20, (void*)fn_803AD058, lbl_8053FE14);

    void* vt = lbl_80498FB0;
    Ent28* e = lbl_8053FE40;
    e->vt = vt;
    e->w4 = 0;
    e->w8 = 0;
    {
        unsigned long a = lbl_8042DF28.a;
        unsigned long b = lbl_8042DF28.b;
        e->ta.a = a;
        e->ta.b = b;
        unsigned long c = lbl_8042DF28.c;
        e->ta.c = c;
        e->tb.a = a;
        e->tb.b = b;
        e->tb.c = c;
    }
    e->b24 = 0;
    e[1].vt = vt;
    e[1].w4 = 0x28;
    e[1].w8 = 0;
    copy_tri_split(&e[1].ta, &lbl_80498F7C);
    copy_tri_split(&e[1].tb, &lbl_80498F70);
    e[1].b24 = 0;
    e[2].vt = vt;
    e[2].w4 = 0x27;
    e[2].w8 = 0;
    copy_tri_split(&e[2].ta, &lbl_80498F94);
    copy_tri_split(&e[2].tb, &lbl_80498F88);
    e[2].b24 = 0;

    Big* bp = &lbl_8053FEB8;
    bp->f4 = (void*)fn_803ACAC0;
    bp->w8 = 0;
    bp->wC = 0;
    lbl_8053FEB8.vt = lbl_8049CAC8;
    {
        char* p = (char*)bp + 0xC;
        long n = 0x3A;
        do {
            *(unsigned long*)(p + 4) = 0;
            p += 8;
            *(unsigned long*)p = 0;
        } while (--n != 0);
    }
    lbl_8053FEB8.b1E0 = 0;
    lbl_8053FEB8.b1E1 = 0;
    lbl_8053FEB8.b1E2 = 0;
    {
        unsigned long i = 0;
        Ent28* a = lbl_8053FE40;
        Ent28* b = lbl_8053FE40;
        do {
            if (a->w4 != 0) fn_803F0E08(&lbl_8053FEB8, b);
            a++;
            b++;
            i++;
        } while (i < 3);
    }
    if (lbl_8054EB93 == 0) {
        fn_8040085C(&lbl_8053F32C, 0xC, 0, 0x20, lbl_80498FD0 + 9);
        lbl_8053F32C.vt = lbl_80497600;
        __register_global_object(&lbl_8053F32C, (void*)fn_8039C12C, lbl_8054009C);
        lbl_8054EB93 = 1;
    }
    if (lbl_8054EB9D == 0) {
        fn_8040085C(&lbl_8053F444, 0xC, 0, 0x20, lbl_80498FD0 + 9);
        lbl_8053F444.vt = lbl_80497538;
        __register_global_object(&lbl_8053F444, (void*)fn_8039C80C, lbl_805400A8);
        lbl_8054EB9D = 1;
    }
    if (lbl_8054EBA5 == 0) {
        fn_804012AC(&lbl_8054EB60);
        lbl_8054EB60 = lbl_80497468; fn_80402030(&lbl_8054EB60);
        lbl_8054EB60 = lbl_80497610; fn_80402030(&lbl_8054EB60);
        __register_global_object(&lbl_8054EB60, (void*)fn_8039CD1C, lbl_805400B4);
        lbl_8054EBA5 = 1;
    }
    if (lbl_8054EBAF == 0) {
        fn_804012AC(&lbl_8054EB88);
        lbl_8054EB88 = lbl_80497468; fn_80402030(&lbl_8054EB88);
        lbl_8054EB88 = lbl_804977C0; fn_80402030(&lbl_8054EB88);
        __register_global_object(&lbl_8054EB88, (void*)fn_8039D30C, lbl_805400C0);
        lbl_8054EBAF = 1;
    }
}
