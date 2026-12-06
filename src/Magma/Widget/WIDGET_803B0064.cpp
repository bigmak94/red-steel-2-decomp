// Magma widget group, packet D0631 (0x803B0064-0x803B08E4), speed mode (default "magma" profile, no include).
// Class-id/descriptor getters, a refcounted 12-byte object factory (pool or hook allocation), registrar and
// deleting-destructor shapes, pmf dispatch and the static initialiser of the TU (class descriptor, a 0x1E3-byte
// object with a 0x3A-word zero loop, a 3-entry 0x28-byte table, three registrars).
#pragma use_lmw_stmw off

// Vtable view: slot k is the word at byte offset 8 + 4k (CodeWarrior vtables have two header words).
struct IW {
    virtual void k0(); virtual void k1(); virtual void k2(); virtual void k3();
    virtual void k4(); virtual void k5(); virtual void k6(); virtual void k7();
    virtual void k8(); virtual void k9(); virtual void k10(); virtual void k11();
    virtual void k12(); virtual void k13(); virtual void k14(); virtual void k15();
    virtual long k16(); virtual long k17(); virtual long k18();
};

struct IWB {                                        // the same slots, byte-returning view of slot 18
    virtual void k0(); virtual void k1(); virtual void k2(); virtual void k3();
    virtual void k4(); virtual void k5(); virtual void k6(); virtual void k7();
    virtual void k8(); virtual void k9(); virtual void k10(); virtual void k11();
    virtual void k12(); virtual void k13(); virtual void k14(); virtual void k15();
    virtual void k16(); virtual void k17(); virtual unsigned char k18();
};

struct ClassDesc {                                  // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct Tri { unsigned long a, b, c; };               // 12-byte block copied by the initialiser
struct Ent28 {                                       // 0x28-byte entry of lbl_80540468
    void* vt; long w4; long w8; Tri ta; Tri tb; unsigned char b24; char pad[3];
};
struct RcObj { void* vt; unsigned long rc; short s8; short sA; };   // 0xC-byte refcounted object
struct StaticObj12 { void* vt; unsigned long w4; unsigned char b8; char pad[3]; };
struct Big { void* vt; void* f4; unsigned long w8; unsigned long wC; unsigned long rest[0x1D0 / 4];
             unsigned char b1E0, b1E1, b1E2; };

struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);

extern ClassDesc lbl_80540418;
extern Big lbl_805404E0;
extern Ent28 lbl_80540468[3];
extern char lbl_80540448[], lbl_80540430[], lbl_8054043C[], lbl_805406C4[], lbl_805406D0[], lbl_805406DC[];
extern char lbl_805406E8[];
extern char lbl_80499350[], lbl_80499320[], lbl_80499330[], lbl_804992F0[];
extern Tri lbl_80499308, lbl_80499314;
extern char lbl_80499188[], lbl_80499198[], lbl_8049CAC8[], lbl_80497488[], lbl_8049C9E0[], lbl_80499054[];
extern char lbl_80497400[], lbl_80497EA0[], lbl_80498DE8[], lbl_80497468[], lbl_804977A0[], lbl_8049752C[];
extern char lbl_8054D8A0, lbl_8054ECA0;
extern void* lbl_8054ECA4;                           // registrar object (vptr only), sda21
extern void* lbl_8054EB84;
extern void* lbl_8054EC98;
extern StaticObj12 lbl_8053F428, lbl_805403B0;
extern Tri lbl_8042DF28;
extern short lbl_8054EE74[2];
extern signed char lbl_8054EB9C, lbl_8054EC9D, lbl_8054EBAE, lbl_8054EC9F;
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                  // Magma delete hook

extern "C" {
void fn_804012AC(void*);                             // registrar base constructor
void fn_80402030(void*);                             // per-level registration step
void fn_804012E8(void* self, long del);              // registrar base destructor
void fn_802A5A10(void* p);                           // operator delete
void fn_804008CC(void* self, long del);              // base destructor of the 0x10-byte object
void fn_8040085C(void* obj, long size, long a, long b, void* c);
void fn_803F0E08(void* a, void* b);
void* fn_80400B98(void);
long __ptmf_test(void* p);
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_803AFBFC();
void fn_803AFB3C();
void fn_8039C75C();
void fn_8039D274();
void* fn_803B0308(void* self, short del);
void* fn_803B0790(void* self, short del);
}

// 0x803B0064 / 0x803B0070: address of the static Big object
extern "C" void* fn_803B0064() { return (void*)&lbl_805404E0; }
extern "C" void* fn_803B0070() { return (void*)&lbl_805404E0; }

// 0x803B007C: refcounted object factory (out = new object or 0, reads the object's two virtual words)
extern "C" void fn_803B007C(RcObj** out, IW* o) {
    RcObj* r;
    if (o->k18()) {
        if (lbl_805403B0.b8 != 0) r = (RcObj*)fn_80400B98();
        else r = (RcObj*)lbl_8054DA18(0xc, 0);
        if (r) {
            long v30 = o->k17();
            long v48 = o->k16();
            r->vt = lbl_80497488;
            r->rc = 0;
            r->vt = lbl_8049C9E0;
            r->vt = lbl_80499054;
            r->s8 = (short)v48;
            r->sA = (short)v30;
        }
        *out = r;
        if (r) r->rc++;
    } else {
        if (lbl_805403B0.b8 != 0) r = (RcObj*)fn_80400B98();
        else r = (RcObj*)lbl_8054DA18(0xc, 0);
        if (r) {
            r->vt = lbl_80497488;
            r->rc = 0;
            r->vt = lbl_8049C9E0;
            r->vt = lbl_80499054;
            r->s8 = lbl_8054EE74[0];
            r->sA = lbl_8054EE74[1];
        }
        *out = r;
        if (r) r->rc++;
    }
}

// 0x803B0230: refcounted object factory with a byte at +8 (the value of the object's virtual word)
extern "C" void fn_803B0230(RcObj** out, IWB* o) {
    RcObj* r;
    if (lbl_8053F428.b8 != 0) r = (RcObj*)fn_80400B98();
    else r = (RcObj*)lbl_8054DA18(0xc, 0);
    if (r) {
        unsigned char v = o->k18();
        r->vt = lbl_80497488;
        r->rc = 0;
        r->vt = lbl_8049C9E0;
        r->vt = lbl_80497400;
        ((unsigned char*)r)[8] = v;
    }
    *out = r;
    if (r) r->rc++;
}

// 0x803B0308: registrar object destructor (nested null checks around the base destructor)
extern "C" void* fn_803B0308(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                fn_804012E8(self, 0);
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803B036C / 0x803B0378: address of the class descriptor
extern "C" void* fn_803B036C() { return &lbl_80540418; }
extern "C" void* fn_803B0378() { return &lbl_80540418; }

// NONMATCHING: 99.6% the original calls fn_802A61B4 (__ptmf_scall4 for the 4-byte pmf at +0xC); this build calls __ptmf_scall
// 0x803B0878: calls the pmf stored at holder+0xC on self with (a, b)
extern "C" void fn_803B0878(PMF_Target* self, void* holder, long a, long b) {
    (self->*(*(PMF*)((char*)holder + 0xC)))(a, b);
}

static inline void copy_tri_split(Tri* d, const Tri* s) {
    unsigned long a = s->a;
    unsigned long b = s->b;
    d->a = a;
    d->b = b;
    unsigned long c = s->c;
    d->c = c;
}

// NONMATCHING: 85.3% the original keeps a 12-byte Tri local on the stack (six extra spill stores, frame 0x30) and the
// table/object register allocation differs; the zero loop is a do-while here (bdnz in the original)
// 0x803B0384: static initialiser of the widget TU (class descriptor, registrars, the 0x1E3-byte object,
// the 3-entry table, flag-guarded registrations)
extern "C" void fn_803B0384() {
    lbl_80540418.name = lbl_80499350;
    lbl_80540418.idptr = &lbl_8054D8A0;
    lbl_80540418.p8 = 0;
    lbl_80540418.pC = &lbl_8054ECA0;
    lbl_80540418.b10 = 1; lbl_80540418.b11 = 0; lbl_80540418.b12 = 0; lbl_80540418.b13 = 0; lbl_80540418.b14 = 0;
    fn_804012AC(&lbl_8054ECA4);
    lbl_8054ECA4 = lbl_80497EA0; fn_80402030(&lbl_8054ECA4);
    lbl_8054ECA4 = lbl_80498DE8; fn_80402030(&lbl_8054ECA4);
    lbl_8054ECA4 = lbl_804992F0; fn_80402030(&lbl_8054ECA4);
    __register_global_object(&lbl_8054ECA4, (void*)fn_803B0308, lbl_80540430);

    fn_8040085C(lbl_80540448, 4, 1, 0, 0);
    *(void**)lbl_80540448 = lbl_80499320;
    __register_global_object(lbl_80540448, (void*)fn_803B0790, lbl_8054043C);

    void* vt = lbl_80499330;
    Ent28* e = lbl_80540468;
    e->vt = vt;
    e->w4 = 0;
    e->w8 = 0;
    unsigned long a = lbl_8042DF28.a;
    unsigned long b = lbl_8042DF28.b;
    e->ta.a = a;
    e->ta.b = b;
    unsigned long c = lbl_8042DF28.c;
    e->ta.c = c;
    e->tb.a = a; e->tb.b = b; e->tb.c = c;
    e->b24 = 0;
    e[1].vt = vt;
    e[1].w4 = 0x21;
    e[1].w8 = 0;
    copy_tri_split(&e[1].ta, &lbl_80499308);
    e[1].tb.a = a; e[1].tb.b = b; e[1].tb.c = c;
    e[1].b24 = 0;
    e[2].vt = vt;
    e[2].w4 = 0x6F;
    e[2].w8 = 0;
    copy_tri_split(&e[2].ta, &lbl_80499314);
    e[2].tb.a = a; e[2].tb.b = b; e[2].tb.c = c;
    e[2].b24 = 0;

    Big* bp = &lbl_805404E0;
    bp->f4 = 0;
    bp->w8 = 0;
    bp->wC = 0;
    bp->vt = lbl_8049CAC8;
        {
        char* p = (char*)bp + 0xC;
        unsigned long n = 0x3A;
        do {
            *(unsigned long*)(p + 4) = 0;
            p += 8;
            *(unsigned long*)p = 0;
        } while (--n != 0);
    }

    bp->b1E0 = 0;
    bp->b1E1 = 0;
    bp->b1E2 = 0;
    {
        unsigned long i = 0;
        Ent28* a = lbl_80540468;
        Ent28* b = a;
        do {
            if (a->w4 != 0) fn_803F0E08(bp, b);
            a++;
            b++;
            i++;
        } while (i < 3);
    }
    if (lbl_8054EB9C == 0) {
        fn_8040085C(&lbl_8053F428, 0xC, 0, 0x20, lbl_80499350 + 8);
        lbl_8053F428.vt = lbl_8049752C;
        __register_global_object(&lbl_8053F428, (void*)fn_8039C75C, lbl_805406C4);
        lbl_8054EB9C = 1;
    }
    if (lbl_8054EC9D == 0) {
        fn_8040085C(&lbl_805403B0, 0xC, 0, 0x20, lbl_80499350 + 8);
        lbl_805403B0.vt = lbl_80499188;
        __register_global_object(&lbl_805403B0, (void*)fn_803AFBFC, lbl_805406D0);
        lbl_8054EC9D = 1;
    }
    if (lbl_8054EBAE == 0) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_805406DC);
        lbl_8054EBAE = 1;
    }
    if (lbl_8054EC9F == 0) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80497468; fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80499198; fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_805406E8);
        lbl_8054EC9F = 1;
    }
}

// 0x803B0790: deleting destructor (base destructor, delete through the Magma hook when del > 0)
extern "C" void* fn_803B0790(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803B07FC: word at +4
extern "C" unsigned long fn_803B07FC(void* self) { return *(unsigned long*)((char*)self + 4); }

// NONMATCHING: 92.6% the original loads the word at +8 after the +0xC mask; speed mode keeps the load first in every form tried
// 0x803B0804: word at +8 | 0x10 if the pmf at +0x18 is set | 0x08 if the pmf at +0xC is set
extern "C" unsigned long fn_803B0804(void* self) {
    long m1 = (__ptmf_test((char*)self + 0x18) != 0 ? -1 : 0) & 0x10;
    long t2 = (__ptmf_test((char*)self + 0xC) != 0 ? -1 : 0);
    long m2 = t2 & 0x08;
    long m = m2 | m1;
    unsigned long w = *(unsigned long*)((char*)self + 8);
    return w | m;
}

// 0x803B0870: byte at +0x24
extern "C" unsigned char fn_803B0870(void* self) { return *(unsigned char*)((char*)self + 0x24); }

// 0x803B08AC: calls the pmf stored at self+0x18 on obj with (a, b) (runtime __ptmf_scall)
extern "C" void fn_803B08AC(void* self, PMF_Target* obj, long a, long b) {
    (obj->*(*(PMF*)((char*)self + 0x18)))(a, b);
}
