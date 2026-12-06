// Magma handler packet D0758 (0x8040D61C-0x8040DDB8, speed mode = default "magma" profile, no include).
// Handler node getters/copies, a 12-byte ref-counted handle, query-interface helpers, a deleting destructor,
// two member-pointer thunks and the TU static initialiser (class descriptor + registrars + singletons).

struct HNode {                 // 0x1C-byte handler node (see HANDLER_8040D020.cpp)
    void* vptr0;
    unsigned long f4;
    unsigned long f8;
    void* f0c;
    unsigned long f10;
    void* vptr14;
    float f18;
    short s1c;
    short s1e;
};

struct H12 {                   // 12-byte ref-counted handle: vptr, count, two shorts (copied from a node)
    void* vptr;
    unsigned long rc;
    short s8;
    short sa;
};

struct ClassDesc {             // static class descriptor (0x15 bytes), as in ACTION_803A050C.cpp
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct Rec {                   // 0x28-byte record of the table lbl_8054B8C8
    void* vptr;
    unsigned long f4;
    unsigned long f8;
    unsigned long t1[3];
    unsigned long t2[3];
    unsigned char b24;
};

struct Get8 {                  // object whose virtual slot 8 (offset 0x28) returns a float*
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual float* get();
};

struct Get8u {                 // same slot, returns an unsigned long* (a short pair)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual unsigned long* get();
};

struct PmfTarget;
typedef void* (PmfTarget::*PmfA)(void*, void*);  // member pointer stored in a holder (thunks below)

extern char lbl_805403B0[];                     // singleton object, flag byte at +8
extern unsigned char lbl_8053F2A0[0x1c];        // singleton object, flag byte at +8
extern void* (*lbl_8054DA18)(long, long);       // Magma new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);             // Magma delete hook
extern float lbl_8054EEAC;                      // default float
extern unsigned long lbl_8054EE74;              // default short pair
extern unsigned long lbl_805513D0, lbl_80551420, lbl_80550FC0, lbl_80550FA8;
extern short lbl_8054EFA8[4];
extern ClassDesc lbl_8054B878;
extern char lbl_8054B940[];                     // singleton table (vptr at 0, 0x1E3+ bytes)
extern Rec lbl_8054B8C8[3];
extern char lbl_8054B8A8[0x20];
extern char lbl_8054B89C[], lbl_8054B890[], lbl_8054BB24[], lbl_8054BB30[], lbl_8054BB3C[], lbl_8054BB48[];
extern char lbl_8054DA68, lbl_8054EFA0, lbl_8049EFB8[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049F1B0[], lbl_8049EF38[];
extern char lbl_80497468[], lbl_80499198[], lbl_80497500[], lbl_804974F0[], lbl_80499188[];
extern char lbl_8049EF8C[], lbl_8049EF98[], lbl_8049CAC8[], lbl_80497488[], lbl_8049C9E0[], lbl_80499054[];
extern unsigned long lbl_8049EF68[3], lbl_8049EF5C[3], lbl_8049EF80[3], lbl_8049EF74[3], lbl_8042DF28[3];
extern signed char lbl_8054EC9D, lbl_8054EB8E, lbl_8054EC9F, lbl_8054EBA0;
extern void* lbl_8054EFA4;                      // registrar objects (vptr only)
extern void* lbl_8054EC98;
extern void* lbl_8054EB4C;

extern "C" {
void* fn_80400B98(void* gl);                    // singleton accessor
void fn_804008CC(void* self, long del);         // base destructor of the 0x20 object
void fn_803F0E08(void* table, void* rec);       // table record hook
void fn_8040085C(void* obj, long size, long p5, long p6, void* name);   // object constructor (flag at +8)
void fn_804012AC(void* reg);                    // registrar base constructor
void fn_80402030(void* reg);                    // registrar step
void fn_80409214();                             // registrar destructor (TU of D0757/D0759)
void fn_803AFBFC();
void fn_803AFB3C();
void fn_8039BDBC();
void fn_8039CA24();
void __register_global_object(void* obj, void* dtor, void* chain);
void* fn_8040DC64(void* self, short del);
int __ptmf_test(void* pm);
}

// 0x8040D61C: get (singleton or new) handle for a node into *out, copying its two shorts
extern "C" void fn_8040D61C(void** out, HNode* src) {
    H12* p;
    if (((unsigned char*)lbl_805403B0)[8]) p = (H12*)fn_80400B98(lbl_805403B0);
    else p = (H12*)(*lbl_8054DA18)(0xc, 0);
    if (p) {
        p->vptr = lbl_80497488;
        p->rc = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80499054;
        p->s8 = src->s1c;
        p->sa = src->s1e;
    }
    *out = p;
    if (p) p->rc = p->rc + 1;
}

// 0x8040D6DC: float field 0x18 from the float returned by slot 8 of the second argument (default 0.0f)
extern "C" void fn_8040D6DC(HNode* self, Get8* src) {
    float* p = src->get();
    float f;
    if (p == 0) f = lbl_8054EEAC;
    else f = *p;
    self->f18 = f;
}

// 0x8040D730: short pair at 0x1c/0x1e from the pair returned by slot 8 of the second argument
extern "C" void fn_8040D730(HNode* self, Get8u* src) {
    unsigned long* p = src->get();
    unsigned long w;
    if (p == 0) w = lbl_8054EE74;
    else w = *p;
    self->s1c = ((short*)&w)[0];
    self->s1e = ((short*)&w)[1];
}

// 0x8040D794 / 0x8040D7A0: address of the class descriptor
extern "C" void* fn_8040D794() { return &lbl_8054B878; }
extern "C" void* fn_8040D7A0() { return &lbl_8054B878; }

// 0x8040D7AC: class id (plain global)
extern "C" unsigned long fn_8040D7AC() { return lbl_805513D0; }

// 0x8040D7B4: QueryInterface by class id (self or 0)
extern "C" void* fn_8040D7B4(void* self, unsigned long id) {
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x8040D7EC: same QueryInterface as 0x8040D7B4 (second copy in the TU)
extern "C" void* fn_8040D7EC(void* self, unsigned long id) {
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x8040D824: static initialiser of the TU. Fills the class descriptor, registers the registrar objects of three
// lazily constructed singletons (guard bytes), the 0x20 object, the 3-record table and its singleton table.
// NONMATCHING: 88.9% the 58-iteration zero fill is unrolled 8x (the original keeps a bdnz loop with stwu) and the register
// allocation of the record copies differs; logic is the same
extern "C" void fn_8040D824() {
    unsigned long i;
    Rec* p29;
    Rec* p28;
    lbl_8054B878.name = lbl_8049EFB8;
    lbl_8054B878.idptr = &lbl_8054DA68;
    lbl_8054B878.p8 = 0;
    lbl_8054B878.pC = &lbl_8054EFA0;
    lbl_8054B878.b10 = 1; lbl_8054B878.b11 = 0; lbl_8054B878.b12 = 0; lbl_8054B878.b13 = 0; lbl_8054B878.b14 = 0;

    fn_804012AC(&lbl_8054EFA4);
    lbl_8054EFA4 = lbl_80497EA0; fn_80402030(&lbl_8054EFA4);
    lbl_8054EFA4 = lbl_80498DE8; fn_80402030(&lbl_8054EFA4);
    lbl_8054EFA4 = lbl_8049F1B0; fn_80402030(&lbl_8054EFA4);
    lbl_8054EFA4 = lbl_8049EF38; fn_80402030(&lbl_8054EFA4);
    __register_global_object(&lbl_8054EFA4, (void*)fn_80409214, lbl_8054B890);

    lbl_8054EFA8[0] = 0;
    lbl_8054EFA8[1] = 0;

    fn_8040085C(lbl_8054B8A8, 0x20, 1, 0, 0);
    *(void**)lbl_8054B8A8 = lbl_8049EF8C;
    __register_global_object(lbl_8054B8A8, (void*)fn_8040DC64, lbl_8054B89C);

    void* vp = lbl_8049EF98;
    unsigned long a, b, c;
    lbl_8054B8C8[0].vptr = vp;
    lbl_8054B8C8[0].f4 = 0;
    lbl_8054B8C8[0].f8 = 0;
    a = lbl_8042DF28[0]; b = lbl_8042DF28[1];
    lbl_8054B8C8[0].t1[0] = a; lbl_8054B8C8[0].t1[1] = b;
    c = lbl_8042DF28[2];
    lbl_8054B8C8[0].t1[2] = c;
    lbl_8054B8C8[0].t2[0] = a; lbl_8054B8C8[0].t2[1] = b; lbl_8054B8C8[0].t2[2] = c;
    lbl_8054B8C8[0].b24 = 0;

    lbl_8054B8C8[1].vptr = vp;
    lbl_8054B8C8[1].f4 = 0x23;
    lbl_8054B8C8[1].f8 = 6;
    a = lbl_8049EF68[0]; b = lbl_8049EF68[1];
    lbl_8054B8C8[1].t1[0] = a; lbl_8054B8C8[1].t1[1] = b;
    c = lbl_8049EF68[2];
    lbl_8054B8C8[1].t1[2] = c;
    a = lbl_8049EF5C[0]; b = lbl_8049EF5C[1];
    lbl_8054B8C8[1].t2[0] = a; lbl_8054B8C8[1].t2[1] = b;
    lbl_8054B8C8[1].t2[2] = lbl_8049EF5C[2];
    lbl_8054B8C8[1].b24 = 0;

    lbl_8054B8C8[2].vptr = vp;
    lbl_8054B8C8[2].f4 = 0x24;
    lbl_8054B8C8[2].f8 = 6;
    a = lbl_8049EF80[0]; b = lbl_8049EF80[1];
    lbl_8054B8C8[2].t1[0] = a; lbl_8054B8C8[2].t1[1] = b;
    c = lbl_8049EF80[2];
    lbl_8054B8C8[2].t1[2] = c;
    a = lbl_8049EF74[0]; b = lbl_8049EF74[1];
    lbl_8054B8C8[2].t2[0] = a; lbl_8054B8C8[2].t2[1] = b;
    lbl_8054B8C8[2].t2[2] = lbl_8049EF74[2];
    lbl_8054B8C8[2].b24 = 0;

    *(unsigned long*)(lbl_8054B940 + 4) = 0;
    *(unsigned long*)(lbl_8054B940 + 8) = 0;
    *(unsigned long*)(lbl_8054B940 + 0xc) = 0;
    *(void**)lbl_8054B940 = lbl_8049CAC8;
    char* zp = lbl_8054B940 + 0xc;
    long zn = 0x3a;
    do {
        *(unsigned long*)(zp + 4) = 0;
        zp += 8;
        *(unsigned long*)zp = 0;
    } while (--zn != 0);
    lbl_8054B940[0x1e0] = 0;
    lbl_8054B940[0x1e1] = 0;
    lbl_8054B940[0x1e2] = 0;

    i = 0;
    p29 = lbl_8054B8C8;
    p28 = p29;
    for (; i < 3; i++) {
        if (p29->f4 != 0) fn_803F0E08(lbl_8054B940, p28);
        p29++;
        p28++;
    }

    if (lbl_8054EC9D == 0) {
        void* nm = lbl_8049EFB8 + 0xe;
        fn_8040085C(lbl_805403B0, 0xc, 0, 0x20, nm);
        *(void**)lbl_805403B0 = lbl_80499188;
        __register_global_object(lbl_805403B0, (void*)fn_803AFBFC, lbl_8054BB24);
        lbl_8054EC9D = 1;
    }

    if (lbl_8054EB8E == 0) {
        void* nm = lbl_8049EFB8 + 0xe;
        fn_8040085C(lbl_8053F2A0, 0xc, 0, 0x20, nm);
        *(void**)lbl_8053F2A0 = lbl_804974F0;
        __register_global_object(lbl_8053F2A0, (void*)fn_8039BDBC, lbl_8054BB30);
        lbl_8054EB8E = 1;
    }

    if (lbl_8054EC9F == 0) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80497468; fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80499198; fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_8054BB3C);
        lbl_8054EC9F = 1;
    }

    if (lbl_8054EBA0 == 0) {
        fn_804012AC(&lbl_8054EB4C);
        lbl_8054EB4C = lbl_80497468; fn_80402030(&lbl_8054EB4C);
        lbl_8054EB4C = lbl_80497500; fn_80402030(&lbl_8054EB4C);
        __register_global_object(&lbl_8054EB4C, (void*)fn_8039CA24, lbl_8054BB48);
        lbl_8054EBA0 = 1;
    }
}

// 0x8040DC64: deleting destructor of the 0x20 object (base destructor, then operator delete hook when del > 0)
extern "C" void* fn_8040DC64(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8040DCD0: pointer field at +4
extern "C" void* fn_8040DCD0(void* self) { return *(void**)((char*)self + 4); }

// 0x8040DCD8: flags word: field +8 | 0x10 if the member pointer at +0x18 is set | 0x8 if the one at +0xC is set
extern "C" unsigned long fn_8040DCD8(char* self) {
    unsigned long m1 = __ptmf_test(self + 0x18) ? 0x10 : 0;
    unsigned long m2 = __ptmf_test(self + 0xc) ? 0x8 : 0;
    return *(unsigned long*)(self + 8) | (m2 | m1);
}

// 0x8040DD44: byte field at +0x24
extern "C" unsigned char fn_8040DD44(void* self) { return *(unsigned char*)((char*)self + 0x24); }

// 0x8040DD4C: member-pointer call of the function stored at holder+0xC, this = self, args (a, b)
// NONMATCHING: 99.6% the member-pointer call is emitted as __ptmf_scall4 (bl fn_802A61B4) in the original
extern "C" void* fn_8040DD4C(void* self, void* holder, void* a, void* b) {
    PmfA& m = *(PmfA*)((char*)holder + 0xc);
    void* r = (((PmfTarget*)self)->*m)(a, b);
    return r;
}

// 0x8040DD80: member-pointer call of the function stored at holder+0x18, this = arg2, args (a, b)
extern "C" void* fn_8040DD80(void* holder, void* obj, void* a, void* b) {
    PmfA& m = *(PmfA*)((char*)holder + 0x18);
    return (((PmfTarget*)obj)->*m)(a, b);
}
