// Magma widget group, packet D0675 (0x803CF448-0x803CFFBC), speed mode (default "magma" profile, no include).
// Class kits of the widget classes registered by the static initialiser fn_803CF724, plus the registrar
// destructors and the deleting destructors (see the pilot ACTION_803A050C.cpp for the shapes).

struct Trio { long a, b, c; };
struct ClassDesc {                                  // static class descriptor (0x18 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct Entry28 {                                    // 0x28-byte element of lbl_805433C8
    void* vt; long a4; long a8; Trio v; Trio w; unsigned char b24;
};
struct Big {                                        // lbl_80543468 (0x1e4 bytes)
    void* vt; void* fp4; long n8; long n0c; char body[0x1e4 - 0x10];
};
struct Iface {                                      // interface with a query-by-id slot at 0x14
    virtual void* v0(); virtual void* v1(); virtual void* v2();
    virtual void* QueryInterface(unsigned long id);
};
struct Node8 { void* vt; char p4[4]; long n8; };   // object with a value at +8
struct F4 { float f0, f4, f8, fc; };               // two 2-float pairs (rect-like)

extern "C" {
void* fn_80400B98(void*);                           // allocator path (static object)
void fn_803E58C8(void* registry, unsigned long id);
void fn_803F0E08(void*, void*);
void fn_8040085C(void*, long, long, long, const char*);
void fn_804008CC(void*, long);
void fn_804012AC(void*);
void fn_804012E8(void*, long);
void fn_80402030(void*);
void fn_802A5A10(void*);
long __ptmf_test(void*);
void __register_global_object(void*, void*, void*);
void fn_803CEECC();
void fn_803CF020();
void fn_803AFBFC();
void fn_803AFB3C();
void* fn_803CFEC4(void*, short);
void* fn_803CFE58(void*, short);
void* fn_803CFDEC(void*, short);
void* fn_803CFD8C(void*, short);
void* fn_803CFD2C(void*, short);
void* fn_803CFCCC(void*, short);
}

// ---- data (exact labels from the asm)
extern "C" {
extern char lbl_80543658[0x1c];
extern char lbl_80543680[0x1c];
extern char lbl_805403B0[0x1c];
extern ClassDesc lbl_80543378;
extern char lbl_805433A8[0x20];
extern Entry28 lbl_805433C8[4];
extern Big lbl_80543468;
extern char lbl_8054364C[12], lbl_80543674[12], lbl_8054369C[12], lbl_805436A8[12];
extern char lbl_805436B4[12], lbl_805436C0[12], lbl_805436CC[12], lbl_8054339C[12], lbl_80543390[12];
extern char lbl_80543708[0x18];
extern char lbl_8054D940[8];
extern char lbl_8054ED68[4];
extern Trio lbl_8042DF28;
extern Trio lbl_8049AFB8, lbl_8049AFD0, lbl_8049AFC4, lbl_8049AFE8, lbl_8049AFDC;
extern char lbl_8049B0DC[], lbl_80497488[], lbl_8049C9E0[], lbl_8049AEF0[], lbl_80497EA0[], lbl_80498DE8[];
extern char lbl_8049B1A8[], lbl_8049AFA0[], lbl_8049B078[], lbl_8049B088[], lbl_8049CAC8[], lbl_8049B018[];
extern char lbl_8049B048[], lbl_80499188[], lbl_80499198[], lbl_8049AFF8[], lbl_8049B028[], lbl_8049B058[];
extern char lbl_80497468[];
extern void* lbl_8054ED6C;
extern void* lbl_8054ED74;
extern void* lbl_8054ED78;
extern void* lbl_8054ED7C;
extern void* lbl_8054EC98;
extern char lbl_8054ED80, lbl_8054ED81, lbl_8054ED82, lbl_8054ED83, lbl_8054ED84;
extern char lbl_8054EC9D, lbl_8054EC9F;
extern void* (*lbl_8054DA18)(unsigned long, long);  // operator new hook
extern void (*lbl_8054DA1C)(void*);                 // operator delete hook
extern void* lbl_8054ED70;
extern unsigned long lbl_80551140, lbl_80551148, lbl_80551130, lbl_80551150, lbl_80551228;
extern unsigned long lbl_80550FC0, lbl_80550FA8;
}

// 0x803CF448: empty function
extern "C" void fn_803CF448() {}

// 0x803CF44C: acquire a 12-byte object from the static pool or the new hook; *out = object, refcount +1
#pragma push
#pragma opt_propagation off
extern "C" void fn_803CF44C(void** out, Node8* src) {
    Node8* p;
    if (((unsigned char*)lbl_80543658)[8]) p = (Node8*)fn_80400B98(lbl_80543658);
    else p = (Node8*)lbl_8054DA18(12, 0);
    if (p) {
        Node8* obj = p;
        p->vt = lbl_80497488;
        *(long*)((char*)p + 4) = 0;
        p->vt = lbl_8049C9E0;
        p->vt = lbl_8049AEF0;
        p->n8 = src->n8;
        if (p->n8) fn_803E58C8(lbl_8054ED70, p->n8);
        p = obj;
    }
    *out = p;
    if (p) *(long*)((char*)p + 4) = *(long*)((char*)p + 4) + 1;
}
#pragma pop

// 0x803CF528: true if other->QueryInterface(lbl_80551140) has the same +8 value as this
extern "C" bool fn_803CF528(Node8* self, Iface* other) {
    Node8* r = other ? (Node8*)other->QueryInterface(lbl_80551140) : 0;
    if (!r) return 0;
    return r->n8 == self->n8;
}

// 0x803CF59C / 0x803CF5BC: QueryInterface by id (this or 0)
extern "C" void* fn_803CF59C(void* self, unsigned long id) {
    if (id == lbl_80551140) return self;
    if (id == lbl_80551228) return self;
    return 0;
}
extern "C" void* fn_803CF5BC(void* self, unsigned long id) {
    if (id == lbl_80551140) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803CF5DC: class id
extern "C" unsigned long fn_803CF5DC() { return lbl_80551140; }

// 0x803CF5E4 / 0x803CF5F0: address of the class descriptor
extern "C" void* fn_803CF5E4() { return &lbl_80543378; }
extern "C" void* fn_803CF5F0() { return &lbl_80543378; }

// 0x803CF5FC / 0x803CF634: QueryInterface over four ids (this or 0)
extern "C" void* fn_803CF5FC(void* self, unsigned long id) {
    if (id == lbl_80551130) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803CF634(void* self, unsigned long id) {
    if (id == lbl_80551130) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803CF66C: a.rect += (b.z, b.w) pairwise; b comes from other->QueryInterface(lbl_80551148)
// NONMATCHING: 98.8% the two dead struct temporaries get a different stack frame (0x90 vs 0x30)
extern "C" void* fn_803CF66C(void* self, F4* a, Iface* other) {
    F4* b = other ? (F4*)other->QueryInterface(lbl_80551148) : 0;
    float c = a->fc + b->fc;
    float e8 = a->f8 + b->f8;
    float e4 = a->f4 + b->fc;
    float e0 = a->f0 + b->f8;
    F4 t = { e0, e4, e8, c };
    F4 u = { e0, e4, e8, c };
    a->f0 = e0; a->f4 = e4; a->f8 = e8; a->fc = c;
    (void)t; (void)u;
    return self;
}

// 0x803CF724: static initialiser of the widget TU (class descriptors, registrars, element table, flags)
// NONMATCHING: 84.8% the zero loop lacks the CTR form (bdnz), the element table's first-element base address and the dead Trio copy are in other registers/order, the name+9 argument is computed after the object address (this-last member call in the original); logic verified block by block
extern "C" void fn_803CF724() {
    lbl_80543378.name = (const char*)lbl_8049B0DC;
    lbl_80543378.idptr = lbl_8054D940;
    lbl_80543378.p8 = 0;
    lbl_80543378.pC = lbl_8054ED68;
    lbl_80543378.b10 = 1; lbl_80543378.b11 = 0; lbl_80543378.b12 = 0; lbl_80543378.b13 = 0; lbl_80543378.b14 = 0;
    fn_804012AC(&lbl_8054ED6C);
    lbl_8054ED6C = lbl_80497EA0; fn_80402030(&lbl_8054ED6C);
    lbl_8054ED6C = lbl_80498DE8; fn_80402030(&lbl_8054ED6C);
    lbl_8054ED6C = lbl_8049B1A8; fn_80402030(&lbl_8054ED6C);
    lbl_8054ED6C = lbl_8049AFA0; fn_80402030(&lbl_8054ED6C);
    __register_global_object(&lbl_8054ED6C, (void*)fn_803CF020, lbl_80543390);

    fn_8040085C(lbl_805433A8, 0x24, 1, 0, 0);
    *(void**)lbl_805433A8 = lbl_8049B078;
    __register_global_object(lbl_805433A8, (void*)fn_803CFEC4, lbl_8054339C);

    void* v9 = lbl_8049B088;
    lbl_805433C8[0].vt = v9;
    lbl_805433C8[0].a4 = 0;
    lbl_805433C8[0].a8 = 0;
    Trio T = lbl_8042DF28;
    lbl_805433C8[0].v = T;
    lbl_805433C8[0].w = T;
    lbl_805433C8[0].b24 = 0;
    { Trio dead = T; (void)dead; }
    lbl_805433C8[1].vt = v9;
    lbl_805433C8[1].a4 = 0x21;
    lbl_805433C8[1].a8 = 0;
    lbl_805433C8[1].v = lbl_8049AFB8;
    lbl_805433C8[1].w = T;
    lbl_805433C8[1].b24 = 0;
    lbl_805433C8[2].vt = v9;
    lbl_805433C8[2].a4 = 0xc;
    lbl_805433C8[2].a8 = 2;
    lbl_805433C8[2].v = lbl_8049AFD0;
    lbl_805433C8[2].w = lbl_8049AFC4;
    lbl_805433C8[2].b24 = 0;
    lbl_805433C8[3].vt = v9;
    lbl_805433C8[3].a4 = 0x51;
    lbl_805433C8[3].a8 = 2;
    lbl_805433C8[3].v = lbl_8049AFE8;
    lbl_805433C8[3].w = lbl_8049AFDC;
    lbl_805433C8[3].b24 = 0;

    Big* big = &lbl_80543468;
    big->fp4 = (void*)fn_803CEECC;
    big->n8 = 0;
    big->n0c = 0;
    lbl_80543468.vt = lbl_8049CAC8;
    long* q = &big->n0c;
    unsigned long cnt = 0x3a;
    do { q[1] = 0; q += 2; *q = 0; } while (--cnt);
    lbl_80543468.body[0x1d0] = 0;
    lbl_80543468.body[0x1d1] = 0;
    lbl_80543468.body[0x1d2] = 0;
    Entry28* e = lbl_805433C8;
    Entry28* a = lbl_805433C8;
    for (int i = 0; i < 4; i++, e++, a++) {
        if (e->a4) fn_803F0E08(big, a);
    }

    if (!lbl_8054ED80) {
        const char* nm = (const char*)lbl_8049B0DC + 9;
        fn_8040085C(lbl_80543658, 0xc, 0, 0x20, nm);
        *(void**)lbl_80543658 = lbl_8049B018;
        __register_global_object(lbl_80543658, (void*)fn_803CFE58, lbl_8054364C);
        lbl_8054ED80 = 1;
    }
    if (!lbl_8054ED81) {
        const char* nm = (const char*)lbl_8049B0DC + 9;
        fn_8040085C(lbl_80543680, 0x18, 0, 0x20, nm);
        *(void**)lbl_80543680 = lbl_8049B048;
        __register_global_object(lbl_80543680, (void*)fn_803CFDEC, lbl_80543674);
        lbl_8054ED81 = 1;
    }
    if (!lbl_8054EC9D) {
        const char* nm = (const char*)lbl_8049B0DC + 9;
        fn_8040085C(lbl_805403B0, 0xc, 0, 0x20, nm);
        *(void**)lbl_805403B0 = lbl_80499188;
        __register_global_object(lbl_805403B0, (void*)fn_803AFBFC, lbl_8054369C);
        lbl_8054EC9D = 1;
    }
    if (!lbl_8054ED82) {
        fn_804012AC(&lbl_8054ED74);
        lbl_8054ED74 = lbl_80497468; fn_80402030(&lbl_8054ED74);
        lbl_8054ED74 = lbl_8049B028; fn_80402030(&lbl_8054ED74);
        __register_global_object(&lbl_8054ED74, (void*)fn_803CFD8C, lbl_805436A8);
        lbl_8054ED82 = 1;
    }
    if (!lbl_8054ED83) {
        fn_804012AC(&lbl_8054ED78);
        lbl_8054ED78 = lbl_80497468; fn_80402030(&lbl_8054ED78);
        lbl_8054ED78 = lbl_8049B058; fn_80402030(&lbl_8054ED78);
        __register_global_object(&lbl_8054ED78, (void*)fn_803CFD2C, lbl_805436B4);
        lbl_8054ED83 = 1;
    }
    if (!lbl_8054EC9F) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80497468; fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80499198; fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_805436C0);
        lbl_8054EC9F = 1;
    }
    if (!lbl_8054ED84) {
        fn_804012AC(&lbl_8054ED7C);
        lbl_8054ED7C = lbl_80497468; fn_80402030(&lbl_8054ED7C);
        lbl_8054ED7C = lbl_8049AFF8; fn_80402030(&lbl_8054ED7C);
        __register_global_object(&lbl_8054ED7C, (void*)fn_803CFCCC, lbl_805436CC);
        lbl_8054ED84 = 1;
    }
}

// 0x803CFCCC / 0x803CFD2C / 0x803CFD8C: registrar destructors (two nested self checks, then delete)
extern "C" void* fn_803CFCCC(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}
extern "C" void* fn_803CFD2C(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}
extern "C" void* fn_803CFD8C(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803CFDEC / 0x803CFE58 / 0x803CFEC4: deleting destructors (base dtor, then delete hook)
extern "C" void* fn_803CFDEC(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
extern "C" void* fn_803CFE58(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
extern "C" void* fn_803CFEC4(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803CFF30: the +4 word
extern "C" unsigned long fn_803CFF30(void* self) { return *(unsigned long*)((char*)self + 4); }

// 0x803CFF38: +8 word with bit 0x10 (PMF at +0x18 set) and bit 0x8 (PMF at +0xc set)
extern "C" unsigned long fn_803CFF38(void* self) {
    unsigned long hi = __ptmf_test((char*)self + 0x18) ? 0x10 : 0;
    unsigned long lo = __ptmf_test((char*)self + 0xc) ? 0x8 : 0;
    return *(unsigned long*)((char*)self + 8) | (lo | hi);
}

// 0x803CFFA4 / 0x803CFFB0: address of the object at lbl_80543708
extern "C" void* fn_803CFFA4() { return &lbl_80543708; }
extern "C" void* fn_803CFFB0() { return &lbl_80543708; }
