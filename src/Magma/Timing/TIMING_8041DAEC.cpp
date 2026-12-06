// Magma timing (packet D0789, speed mode = default "magma" profile, no mode header).

struct TmObj { void* vt; unsigned long refs; unsigned char flag; };
struct TmHolder { TmObj* obj; };
struct TmSrc { char pad[0x100]; unsigned char b100; unsigned char b101; };
struct TmSingleton { void* vt; unsigned long x4; unsigned char flag; };
struct TmClassDesc { const char* name; void* idptr; void* p8; void* pC; unsigned char b10, b11, b12, b13, b14; };
struct TmTri { unsigned long v[3]; };
struct TmEntry { void* vt; unsigned long f4; unsigned long f8; unsigned long a[3]; unsigned long b[3]; unsigned char c; };

extern TmSingleton lbl_8053F428;
extern char lbl_80497488[0x10];
extern char lbl_8049C9E0[0x10];
extern char lbl_80497400[0x10];
extern char lbl_8054CE00[0x104];
extern TmClassDesc lbl_8054CDD0;
extern unsigned long lbl_80551480;
extern unsigned long lbl_805510E0;
extern unsigned long lbl_80550FC0;
extern unsigned long lbl_80550FA8;
extern unsigned char lbl_8055128C;
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma allocator hook
extern void (*lbl_8054DA1C)(void*);                  // Magma delete hook

struct TmGetter {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* Get();                              // slot 0x28
};

extern "C" {
void* fn_80400B98(void*);
void fn_803D0608(void*, short);
void fn_803C7BBC(void*, short);
void fn_804008CC(void*, short);
void fn_804012E8(void*, short);
long fn_80400FC8(void*, void*);
void fn_80400E64(void*, void*);
void fn_802A5A10(void*);
void* fn_8041E2D0(void*, short);
long __ptmf_test(void*);
}

// 0x8041DAEC: create (or reuse) the TmObj and store it in self->obj
extern "C" void fn_8041DAEC(TmHolder* self, TmSrc* src) {
    TmObj* p;
    if (lbl_8053F428.flag) p = (TmObj*)fn_80400B98(&lbl_8053F428);
    else p = (TmObj*)lbl_8054DA18(12, 0);
    if (p) {
        p->vt = lbl_80497488;
        p->refs = 0;
        p->vt = lbl_8049C9E0;
        p->vt = lbl_80497400;
        p->flag = src->b100;
    }
    self->obj = p;
    if (p) p->refs = p->refs + 1;
}

// 0x8041DBA4: same with the byte at +0x101
extern "C" void fn_8041DBA4(TmHolder* self, TmSrc* src) {
    TmObj* p;
    if (lbl_8053F428.flag) p = (TmObj*)fn_80400B98(&lbl_8053F428);
    else p = (TmObj*)lbl_8054DA18(12, 0);
    if (p) {
        p->vt = lbl_80497488;
        p->refs = 0;
        p->vt = lbl_8049C9E0;
        p->vt = lbl_80497400;
        p->flag = src->b101;
    }
    self->obj = p;
    if (p) p->refs = p->refs + 1;
}

// 0x8041DC5C: self->b100 = *g->Get() (or the default byte when Get returns 0)
extern "C" void fn_8041DC5C(TmSrc* self, TmGetter* g) {
    unsigned char* q = (unsigned char*)g->Get();
    self->b100 = (q == 0) ? lbl_8055128C : *q;
}

// 0x8041DCB0: same with +0x101
extern "C" void fn_8041DCB0(TmSrc* self, TmGetter* g) {
    unsigned char* q = (unsigned char*)g->Get();
    self->b101 = (q == 0) ? lbl_8055128C : *q;
}

// 0x8041DD04: scalar deleting destructor of the timing object (members at 0x14..0xe4)
extern "C" void* fn_8041DD04(void* self, short del) {
    if (self) {
        if ((char*)self + 0xe4) if ((char*)self + 0xe4) fn_803D0608((char*)self + 0xe4, 0);
        if ((char*)self + 0xc8) if ((char*)self + 0xc8) fn_803D0608((char*)self + 0xc8, 0);
        if ((char*)self + 0xac) if ((char*)self + 0xac) fn_803D0608((char*)self + 0xac, 0);
        if ((char*)self + 0x90) if ((char*)self + 0x90) fn_803D0608((char*)self + 0x90, 0);
        if ((char*)self + 0x78) fn_803D0608((char*)self + 0x78, 0);
        if ((char*)self + 0x60) fn_803D0608((char*)self + 0x60, 0);
        if ((char*)self + 0x48) fn_803D0608((char*)self + 0x48, 0);
        if ((char*)self + 0x30) fn_803D0608((char*)self + 0x30, 0);
        if ((char*)self + 0x14) if ((char*)self + 0x14) fn_803D0608((char*)self + 0x14, 0);
        fn_803C7BBC(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8054CE00, self)) fn_80400E64(lbl_8054CE00, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x8041DE64: scalar deleting destructor (base destructor + free)
extern "C" void* fn_8041DE64(void* self, short del) {
    if (self) {
        if (self) if (self) if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8041DECC / 0x8041DED8: address of the singleton
extern "C" void* fn_8041DECC() { return &lbl_8054CDD0; }
extern "C" void* fn_8041DED8() { return &lbl_8054CDD0; }

// 0x8041DEE4: class id
extern "C" unsigned long fn_8041DEE4() { return lbl_80551480; }

// 0x8041DEEC / 0x8041DF24: QueryInterface by class id (self or 0)
extern "C" void* fn_8041DEEC(void* self, unsigned long id) {
    if (id == lbl_80551480) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_8041DF24(void* self, unsigned long id) {
    if (id == lbl_80551480) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// ---- 0x8041DF5C: static initialiser of the timing TU (class descriptor, registrar objects, entry table, manager)
extern char lbl_804A07E8[0x100], lbl_80497EA0[0x10], lbl_80498DE8[0x10], lbl_8049A838[0x10], lbl_804A0770[0x10];
extern char lbl_8049CAC8[0x10], lbl_8049752C[0x10], lbl_80497468[0x10], lbl_804977A0[0x10], lbl_804A07B8[0x10];
extern char lbl_804A07C8[0x10], lbl_8054CDE8[0x10], lbl_8054CDF4[0x10], lbl_8054D07C[0x10], lbl_8054D088[0x10];
extern char lbl_8054CE98[0x1e4];
extern char lbl_8054DAC0, lbl_8054F038;
extern void* lbl_8054F03C;
extern void* lbl_8054EB84;
extern signed char lbl_8054EB9C, lbl_8054EBAE;
extern TmTri lbl_8042DF28, lbl_804A0794, lbl_804A0788, lbl_804A07AC, lbl_804A07A0;
extern TmEntry lbl_8054CE20[3];
extern "C" {
void fn_804012AC(void*);
void fn_80402030(void*);
void fn_8040085C(void*, unsigned long, long, long, void*);
void fn_803F0E08(void*, void*);
void fn_8039C75C(void*, short);
void fn_8039D274(void*, short);
void* __register_global_object(void* obj, void* dtor, void* chain);
}

// NONMATCHING: 93.7% the entry copies and the zeroing loop are close but the scheduling of the vtable/entry stores and the loop unrolling differ
extern "C" void fn_8041DF5C() {
    TmClassDesc* d = &lbl_8054CDD0;
    d->name = lbl_804A07E8 + 0x78;
    d->idptr = &lbl_8054DAC0;
    d->p8 = 0;
    d->pC = &lbl_8054F038;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;

    fn_804012AC(&lbl_8054F03C);
    lbl_8054F03C = lbl_80497EA0; fn_80402030(&lbl_8054F03C);
    lbl_8054F03C = lbl_80498DE8; fn_80402030(&lbl_8054F03C);
    lbl_8054F03C = lbl_8049A838; fn_80402030(&lbl_8054F03C);
    lbl_8054F03C = lbl_804A0770; fn_80402030(&lbl_8054F03C);
    __register_global_object(&lbl_8054F03C, (void*)fn_8041DE64, lbl_8054CDE8);

    fn_8040085C(lbl_8054CE00, 0x104, 1, 0, 0);
    *(void**)lbl_8054CE00 = lbl_804A07B8;
    __register_global_object(lbl_8054CE00, (void*)fn_8041E2D0, lbl_8054CDF4);

    TmEntry* e0 = lbl_8054CE20;
    e0->vt = lbl_804A07C8;
    e0->f4 = 0;
    e0->f8 = 0;
    *(TmTri*)e0->a = lbl_8042DF28;
    *(TmTri*)e0->b = lbl_8042DF28;
    e0->c = 0;
    TmEntry* e1 = &lbl_8054CE20[1];
    e1->vt = lbl_804A07C8;
    e1->f4 = 0x71;
    e1->f8 = 0;
    *(TmTri*)e1->a = lbl_804A0794;
    *(TmTri*)e1->b = lbl_804A0788;
    e1->c = 0;
    TmEntry* e2 = &lbl_8054CE20[2];
    e2->vt = lbl_804A07C8;
    e2->f4 = 0x70;
    e2->f8 = 0;
    *(TmTri*)e2->a = lbl_804A07AC;
    *(TmTri*)e2->b = lbl_804A07A0;
    e2->c = 0;

    unsigned long* q = (unsigned long*)(lbl_8054CE98 + 0xc);
    *(unsigned long*)(lbl_8054CE98 + 4) = 0;
    *(unsigned long*)(lbl_8054CE98 + 8) = 0;
    *(unsigned long*)(lbl_8054CE98 + 0xc) = 0;
    *(void**)lbl_8054CE98 = lbl_8049CAC8;
    unsigned long n = 0x3a;
    do {
        q[1] = 0;
        q += 2;
        q[0] = 0;
    } while (--n);
    lbl_8054CE98[0x1e0] = 0;
    lbl_8054CE98[0x1e1] = 0;
    lbl_8054CE98[0x1e2] = 0;

    unsigned long i;
    TmEntry* p;
    TmEntry* e;
    i = 0;
    p = lbl_8054CE20;
    e = p;
    for (; i < 3; i++) {
        if (p->f4) fn_803F0E08(lbl_8054CE98, e);
        p++;
        e++;
    }

    if (!lbl_8054EB9C) {
        char* name = lbl_804A07E8 + 0x7f;
        fn_8040085C(&lbl_8053F428, 0xc, 0, 0x20, name);
        lbl_8053F428.vt = lbl_8049752C;
        __register_global_object(&lbl_8053F428, (void*)fn_8039C75C, lbl_8054D07C);
        lbl_8054EB9C = 1;
    }

    if (!lbl_8054EBAE) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_8054D088);
        lbl_8054EBAE = 1;
    }
}

// 0x8041E2D0: scalar deleting destructor (base destructor + delete hook)
extern "C" void* fn_8041E2D0(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

struct TmInt { char pad[4]; unsigned long value; };
// 0x8041E33C: return the word at +4
extern "C" unsigned long fn_8041E33C(TmInt* self) { return self->value; }

struct TmFlags { char pad[0x8]; unsigned long bits; char pad2[0x8]; char pmf_c[0xc]; char pmf_18[8]; };
// 0x8041E344: word at +8 with bits 0x8 / 0x10 from two pointer-to-member tests
extern "C" unsigned long fn_8041E344(char* self) {
    unsigned long a = __ptmf_test(self + 0x18) ? 0x10 : 0;
    unsigned long b = __ptmf_test(self + 0xc) ? 0x8 : 0;
    unsigned long bits = b | a;
    return *(unsigned long*)(self + 8) | bits;
}

// 0x8041E3B0: byte at +0x24
extern "C" unsigned char fn_8041E3B0(char* self) { return *(unsigned char*)(self + 0x24); }

// 0x8041E3B8 / 0x8041E3EC: pointer-to-member-function calls stored in the object (args shifted, result passed through)
struct TmCallee;
typedef long (TmCallee::*TmPmfLL)(long, long);
struct TmPmfAt0c { char pad[0xc]; TmPmfLL pmf; };
struct TmPmfAt18 { char pad[0x18]; TmPmfLL pmf; };
// NONMATCHING: 99.6% the original calls the runtime helper fn_802A61B4 for the member-pointer call; the C++ form emits __ptmf_scall
extern "C" long fn_8041E3B8(void* obj, TmPmfAt0c* self, long a, long b) {
    return (((TmCallee*)obj)->*(self->pmf))(a, b);
}
extern "C" long fn_8041E3EC(TmPmfAt18* self, void* obj, long a, long b) {
    return (((TmCallee*)obj)->*(self->pmf))(a, b);
}
