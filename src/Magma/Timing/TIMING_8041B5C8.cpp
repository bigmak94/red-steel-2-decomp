// Magma "MGM:Timing" packet D0787 (0x8041B5C8-0x8041C01C). Speed mode = default "magma" profile, no extra header.
// Handle factory of the 0x11 flag bit, setters of the flag bits 0x10..0x80 and the word at 0x0c from a virtual
// getter (slot 8), class-id getters / QueryInterface, a static initialiser (class descriptor, two registrar objects,
// one static object with a 0x3A-iteration zero loop and seven 0x28-byte records), and two pointer-to-member thunks.

struct TopByte { signed long top : 8; unsigned long rest : 24; };     // word at 0x10, top byte signed
struct Flags11 {                                    // byte at 0x11, bit 0x80 first
    unsigned char f80 : 1; unsigned char f40 : 1; unsigned char f20 : 1; unsigned char f10 : 1;
    unsigned char f08 : 1; unsigned char f04 : 1; unsigned char rest : 2;
};
struct ObjB { void* vptr; unsigned long refs; unsigned char b8; };   // handle object: vptr, refcount, byte at 0x8
struct ClassDesc {                                  // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct Triple { unsigned long a, b, c; };           // 12-byte constant record
struct Ent { void* a; unsigned long b; unsigned long c; unsigned long d[3]; unsigned long e[3]; unsigned char f; unsigned char pad[3]; };   // 0x28 bytes

struct VSrc {                                       // virtual source: slot 8 at 0x28
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
};

struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);

extern void* (*lbl_8054DA18)(unsigned long, long);  // Magma operator new hook (size, flags)
extern char lbl_8053F428[];                         // pool allocator object (byte at +8 selects the pool)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497400[];   // vtables of the handle objects

extern "C" {
void* fn_80400B98(void* pool);                      // pool allocator: new
void fn_8040085C(void* obj, long a, long b, long c, void* d);
void fn_804012AC(void*);                            // registrar base constructor
void fn_80402030(void*);                            // per-level registration step
void fn_803F0E08(void*, void*);
void fn_8039C75C(void*);
void fn_8039BF1C(void*);
void fn_803AFC68(void*);
void fn_8039D274(void*);
void fn_8039CB54(void*);
void fn_803AFB9C(void*);
void fn_8041AB5C(void*);
void* __register_global_object(void* obj, void* dtor, void* chain);
int __ptmf_test(void*);
}

// ---- 0x8041B5C8: handle factory from bit 0x10 of the byte at 0x11 of src (pool or operator new hook)
extern "C" void fn_8041B5C8(void** out, void* src) {
    ObjB* p;
    if (((unsigned char*)lbl_8053F428)[8]) p = (ObjB*)fn_80400B98(lbl_8053F428);
    else p = (ObjB*)lbl_8054DA18(12, 0);
    if (p) {
        unsigned char t = ((Flags11*)((char*)src + 0x11))->f10;
        p->vptr = lbl_80497488;
        p->refs = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497400;
        p->b8 = t;
    }
    *out = p;
    if (p) p->refs++;
}

// 0x8041B684: word at 0x0c = *(word) of the virtual result of obj, or lbl_80551280 when it is null
extern unsigned long lbl_80551280, lbl_80551254;
extern unsigned char lbl_8055128C;
// NONMATCHING: 94.0% null test of the virtual result: the original falls through to the lbl_ load (bne), this build branches the other way
extern "C" void fn_8041B684(void* self, VSrc* o) {
    unsigned long* p = (unsigned long*)o->v8();
    unsigned long v; if (!p) v = lbl_80551280; else v = *p;
    *(unsigned long*)((char*)self + 0xc) = v;
}

// 0x8041B6D8: top byte of the word at 0x10 = low byte of the word of the virtual result (or lbl_80551254)
// NONMATCHING: 94.6% null test of the virtual result: branch layout (bne/beq) differs
extern "C" void fn_8041B6D8(void* self, VSrc* o) {
    unsigned long* p = (unsigned long*)o->v8();
    unsigned long v; if (!p) v = lbl_80551254; else v = *p;
    ((TopByte*)((char*)self + 0x10))->top = v;
}

// 0x8041B734: bit 0x80 of the byte at 0x11 = low bit of the byte of the virtual result (or lbl_8055128C)
// NONMATCHING: 94.6% null test of the virtual result: branch layout (bne/beq) differs
extern "C" void fn_8041B734(void* self, VSrc* o) {
    unsigned char* p = (unsigned char*)o->v8();
    unsigned char v; if (!p) v = lbl_8055128C; else v = *p;
    ((Flags11*)((char*)self + 0x11))->f80 = v;
}

// 0x8041B790 / 0x8041B7EC / 0x8041B848: bits 0x40 / 0x20 / 0x10 of the byte at 0x11, same source
// NONMATCHING: 94.6% null test of the virtual result: branch layout (bne/beq) differs
extern "C" void fn_8041B790(void* self, VSrc* o) {
    unsigned char* p = (unsigned char*)o->v8();
    unsigned char v; if (!p) v = lbl_8055128C; else v = *p;
    ((Flags11*)((char*)self + 0x11))->f40 = v;
}
// NONMATCHING: 94.6% null test of the virtual result: branch layout (bne/beq) differs
extern "C" void fn_8041B7EC(void* self, VSrc* o) {
    unsigned char* p = (unsigned char*)o->v8();
    unsigned char v; if (!p) v = lbl_8055128C; else v = *p;
    ((Flags11*)((char*)self + 0x11))->f20 = v;
}
// NONMATCHING: 94.6% null test of the virtual result: branch layout (bne/beq) differs
extern "C" void fn_8041B848(void* self, VSrc* o) {
    unsigned char* p = (unsigned char*)o->v8();
    unsigned char v; if (!p) v = lbl_8055128C; else v = *p;
    ((Flags11*)((char*)self + 0x11))->f10 = v;
}

// 0x8041B8A4 / 0x8041B8B0: address of the static class descriptor lbl_8054CA60
extern ClassDesc lbl_8054CA60;
extern "C" void* fn_8041B8A4() { return &lbl_8054CA60; }
extern "C" void* fn_8041B8B0() { return &lbl_8054CA60; }

extern unsigned long lbl_80551478, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
// 0x8041B8BC: class id
extern "C" unsigned long fn_8041B8BC() { return lbl_80551478; }

// 0x8041B8C4 / 0x8041B8FC: QueryInterface by class id (this or 0)

extern "C" void* fn_8041B8C4(void* self, unsigned long id) {
    if (id == lbl_80551478) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_8041B8FC(void* self, unsigned long id) {
    if (id == lbl_80551478) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// ---- 0x8041B934: static initialiser of the TU (class descriptor of lbl_8054CA60, registrar objects, the 0x3A-word
// zero loop of lbl_8054CBA0, seven 0x28-byte records of lbl_8054CA88 and one-time pool/registrar set-up)
extern char lbl_804A0628[], lbl_804A0608[], lbl_8053F2D8[];
extern char lbl_8054DAB8, lbl_8054F030;             // small objects (addresses only)
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_804A0560[], lbl_8054CA78[];
extern Triple lbl_8042DF28;
extern Triple lbl_804A0584, lbl_804A0578, lbl_804A059C, lbl_804A0590, lbl_804A05B4, lbl_804A05A8;
extern Triple lbl_804A05CC, lbl_804A05C0, lbl_804A05E4, lbl_804A05D8, lbl_804A05FC, lbl_804A05F0;
extern Ent lbl_8054CA88[7];
extern void* lbl_8054F034;
extern char lbl_8054CBA0[], lbl_8049CAC8[];
extern char lbl_8049752C[], lbl_8054CD84[], lbl_80497570[], lbl_8054CD90[];
extern char lbl_80499158[], lbl_8054CD9C[], lbl_80540388[];
extern unsigned char lbl_8054EB9C, lbl_8054EB90, lbl_8054EC9C, lbl_8054EBAE, lbl_8054EBA2, lbl_8054EC9E;
extern void* lbl_8054EB84;
extern void* lbl_8054EB54;
extern void* lbl_8054EC94;
extern char lbl_80497468[], lbl_804977A0[], lbl_8054CDA8[], lbl_80497580[], lbl_8054CDB4[], lbl_80499168[], lbl_8054CDC0[];
extern "C" {
void fn_8039C75C(void*);
void fn_8039BF1C(void*);
void fn_803AFC68(void*);
void fn_8039D274(void*);
void fn_8039CB54(void*);
void fn_803AFB9C(void*);
void fn_8041AB5C(void*);
}

// NONMATCHING: 89.0% register allocation of the Triple copies (original keeps the source base in r6, this build in r5)
// and the 0x3A zero loop is unrolled 2x (original is a plain bdnz loop); every store, call and branch is the same as the asm
extern "C" void fn_8041B934(void) {
    unsigned long ta, tb, tc;
    lbl_8054CA60.name = lbl_804A0628;
    lbl_8054CA60.idptr = &lbl_8054DAB8;
    lbl_8054CA60.p8 = 0;
    lbl_8054CA60.pC = &lbl_8054F030;
    lbl_8054CA60.b10 = 1; lbl_8054CA60.b11 = 0; lbl_8054CA60.b12 = 0; lbl_8054CA60.b13 = 0; lbl_8054CA60.b14 = 0;
    fn_804012AC(&lbl_8054F034);
    lbl_8054F034 = lbl_80497EA0; fn_80402030(&lbl_8054F034);
    lbl_8054F034 = lbl_80498DE8; fn_80402030(&lbl_8054F034);
    lbl_8054F034 = lbl_8049B1A8; fn_80402030(&lbl_8054F034);
    lbl_8054F034 = lbl_804A0560; fn_80402030(&lbl_8054F034);
    __register_global_object(&lbl_8054F034, (void*)fn_8041AB5C, lbl_8054CA78);
    lbl_8054CA88[0].a = lbl_804A0608; lbl_8054CA88[0].b = 0; lbl_8054CA88[0].c = 0;
    { Triple* s = &lbl_8042DF28; ta = s->a; tb = s->b; lbl_8054CA88[0].d[0] = ta; lbl_8054CA88[0].d[1] = tb; tc = s->c; lbl_8054CA88[0].d[2] = tc; lbl_8054CA88[0].e[0] = ta; lbl_8054CA88[0].e[1] = tb; lbl_8054CA88[0].e[2] = tc; }
    lbl_8054CA88[0].f = 0;
    lbl_8054CA88[1].a = lbl_804A0608; lbl_8054CA88[1].b = 0x52; lbl_8054CA88[1].c = 0;
    { Triple* s = &lbl_804A0584; ta = s->a; tb = s->b; lbl_8054CA88[1].d[0] = ta; lbl_8054CA88[1].d[1] = tb; tc = s->c; lbl_8054CA88[1].d[2] = tc; }
    { Triple* s = &lbl_804A0578; ta = s->a; tb = s->b; lbl_8054CA88[1].e[0] = ta; lbl_8054CA88[1].e[1] = tb; tc = s->c; lbl_8054CA88[1].e[2] = tc; }
    lbl_8054CA88[1].f = 0;
    lbl_8054CA88[2].a = lbl_804A0608; lbl_8054CA88[2].b = 6; lbl_8054CA88[2].c = 0;
    { Triple* s = &lbl_804A059C; ta = s->a; tb = s->b; lbl_8054CA88[2].d[0] = ta; lbl_8054CA88[2].d[1] = tb; tc = s->c; lbl_8054CA88[2].d[2] = tc; }
    { Triple* s = &lbl_804A0590; ta = s->a; tb = s->b; lbl_8054CA88[2].e[0] = ta; lbl_8054CA88[2].e[1] = tb; tc = s->c; lbl_8054CA88[2].e[2] = tc; }
    lbl_8054CA88[2].f = 0;
    lbl_8054CA88[3].a = lbl_804A0608; lbl_8054CA88[3].b = 5; lbl_8054CA88[3].c = 0;
    { Triple* s = &lbl_804A05B4; ta = s->a; tb = s->b; lbl_8054CA88[3].d[0] = ta; lbl_8054CA88[3].d[1] = tb; tc = s->c; lbl_8054CA88[3].d[2] = tc; }
    { Triple* s = &lbl_804A05A8; ta = s->a; tb = s->b; lbl_8054CA88[3].e[0] = ta; lbl_8054CA88[3].e[1] = tb; tc = s->c; lbl_8054CA88[3].e[2] = tc; }
    lbl_8054CA88[3].f = 0;
    lbl_8054CA88[4].a = lbl_804A0608; lbl_8054CA88[4].b = 9; lbl_8054CA88[4].c = 0;
    { Triple* s = &lbl_804A05CC; ta = s->a; tb = s->b; lbl_8054CA88[4].d[0] = ta; lbl_8054CA88[4].d[1] = tb; tc = s->c; lbl_8054CA88[4].d[2] = tc; }
    { Triple* s = &lbl_804A05C0; ta = s->a; tb = s->b; lbl_8054CA88[4].e[0] = ta; lbl_8054CA88[4].e[1] = tb; tc = s->c; lbl_8054CA88[4].e[2] = tc; }
    lbl_8054CA88[4].f = 0;
    lbl_8054CA88[5].a = lbl_804A0608; lbl_8054CA88[5].b = 0xA; lbl_8054CA88[5].c = 0;
    { Triple* s = &lbl_804A05E4; ta = s->a; tb = s->b; lbl_8054CA88[5].d[0] = ta; lbl_8054CA88[5].d[1] = tb; tc = s->c; lbl_8054CA88[5].d[2] = tc; }
    { Triple* s = &lbl_804A05D8; ta = s->a; tb = s->b; lbl_8054CA88[5].e[0] = ta; lbl_8054CA88[5].e[1] = tb; tc = s->c; lbl_8054CA88[5].e[2] = tc; }
    lbl_8054CA88[5].f = 0;
    lbl_8054CA88[6].a = lbl_804A0608; lbl_8054CA88[6].b = 0xB; lbl_8054CA88[6].c = 0;
    { Triple* s = &lbl_804A05FC; ta = s->a; tb = s->b; lbl_8054CA88[6].d[0] = ta; lbl_8054CA88[6].d[1] = tb; tc = s->c; lbl_8054CA88[6].d[2] = tc; }
    { Triple* s = &lbl_804A05F0; ta = s->a; tb = s->b; lbl_8054CA88[6].e[0] = ta; lbl_8054CA88[6].e[1] = tb; tc = s->c; lbl_8054CA88[6].e[2] = tc; }
    lbl_8054CA88[6].f = 0;

    {
        char* obj = lbl_8054CBA0;
        *(unsigned long*)(obj + 4) = 0;
        *(unsigned long*)(obj + 8) = 0;
        *(unsigned long*)(obj + 0xC) = 0;
        *(void**)obj = lbl_8049CAC8;
        char* p = obj + 0xC;
        unsigned long n = 0x3A;
        while (n-- != 0) {
            *(unsigned long*)(p + 4) = 0;
            *(unsigned long*)(p += 8) = 0;
        }
    }
    *(unsigned char*)(lbl_8054CBA0 + 0x1E0) = 0;
    *(unsigned char*)(lbl_8054CBA0 + 0x1E1) = 0;
    *(unsigned char*)(lbl_8054CBA0 + 0x1E2) = 0;
    {
        Ent* e = lbl_8054CA88;
        Ent* f = lbl_8054CA88;
        for (unsigned long i = 0; i < 7; i++) {
            if (e->b != 0) fn_803F0E08(lbl_8054CBA0, f);
            e++; f++;
        }
    }
    if ((signed char)lbl_8054EB9C == 0) {
        char* name = lbl_804A0628;
        char* obj = lbl_8053F428;
        fn_8040085C(obj, 0xC, 0, 0x20, name + 0xE);
        *(void**)obj = lbl_8049752C;
        __register_global_object(obj, (void*)fn_8039C75C, lbl_8054CD84);
        lbl_8054EB9C = 1;
    }
    if ((signed char)lbl_8054EB90 == 0) {
        char* name = lbl_804A0628;
        char* obj = lbl_8053F2D8;
        fn_8040085C(obj, 0xC, 0, 0x20, name + 0xE);
        *(void**)obj = lbl_80497570;
        __register_global_object(obj, (void*)fn_8039BF1C, lbl_8054CD90);
        lbl_8054EB90 = 1;
    }
    if ((signed char)lbl_8054EC9C == 0) {
        char* name = lbl_804A0628;
        char* obj = lbl_80540388;
        fn_8040085C(obj, 0xC, 0, 0x20, name + 0xE);
        *(void**)obj = lbl_80499158;
        __register_global_object(obj, (void*)fn_803AFC68, lbl_8054CD9C);
        lbl_8054EC9C = 1;
    }
    if ((signed char)lbl_8054EBAE == 0) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_8054CDA8);
        lbl_8054EBAE = 1;
    }
    if ((signed char)lbl_8054EBA2 == 0) {
        fn_804012AC(&lbl_8054EB54);
        lbl_8054EB54 = lbl_80497468; fn_80402030(&lbl_8054EB54);
        lbl_8054EB54 = lbl_80497580; fn_80402030(&lbl_8054EB54);
        __register_global_object(&lbl_8054EB54, (void*)fn_8039CB54, lbl_8054CDB4);
        lbl_8054EBA2 = 1;
    }
    if ((signed char)lbl_8054EC9E == 0) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80497468; fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80499168; fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_8054CDC0);
        lbl_8054EC9E = 1;
    }
}

// 0x8041BF34: word at +4
extern "C" unsigned long fn_8041BF34(void* self) { return *(unsigned long*)((char*)self + 4); }

// 0x8041BF3C: word at +8 with bit 0x8 (pmf at +0xc set) and bit 0x10 (pmf at +0x18 set)
extern "C" unsigned long fn_8041BF3C(char* self) {
    unsigned long m1 = __ptmf_test(self + 0x18) ? 0x10 : 0;
    unsigned long m2 = __ptmf_test(self + 0xC) ? 8 : 0;
    return *(unsigned long*)(self + 8) | (m2 | m1);
}

// 0x8041BFA8: byte at +0x24
extern "C" unsigned char fn_8041BFA8(char* self) { return *(unsigned char*)(self + 0x24); }

// NONMATCHING: 99.6% the pmf call goes through the 4-byte-pmf helper (fn_802A61B4) in the original; same shape as fn_803F8240
// 0x8041BFB0: calls the pmf stored at holder+0xC on self with (a, b)
extern "C" void fn_8041BFB0(PMF_Target* self, void* holder, long a, long b) {
    (self->*(*(PMF*)((char*)holder + 0xC)))(a, b);
}

// 0x8041BFE4: calls the pmf stored at self+0x18 on obj with (a, b) (runtime __ptmf_scall)
extern "C" void fn_8041BFE4(void* self, PMF_Target* obj, long a, long b) {
    (obj->*(*(PMF*)((char*)self + 0x18)))(a, b);
}
