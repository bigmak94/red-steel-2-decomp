// Magma widget TU (packet D0672), 0x803CDC68-0x803CE3DC, speed mode (default "magma" profile, no mode include).
// Class-id getters, QueryInterface chains, deleting and registrar destructors, a factory, pointer-to-member helpers
// and the static initialiser of the TU (class descriptor, two registrars, a 2-entry setup table, a zeroed object).

struct ClassDesc {                                                    // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

// 0x28-byte entry of the two-entry table at lbl_80543128
struct SetupEnt {
    void* vp; unsigned long f4; unsigned long f8;
    unsigned long c[3];
    unsigned long d[3];
    unsigned char b24; char pad[3];
};

struct PtmfObj;
typedef void* (PtmfObj::*PtmfFn2)(void*, void*);
struct PtmfHolderC { char pad[0xc]; PtmfFn2 pm; };
struct PtmfHolder18 { char pad[0x18]; PtmfFn2 pm; };

struct Req { char pad[0x10]; unsigned long f10; };

struct VtSlot8 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8(); };
struct VtSlot51 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void* v51(void*); };

extern "C" {
void fn_803D05EC(void* self);
void fn_803D0608(void* self, long del);
void fn_804012AC(void* self);
void fn_80402030(void* self);
void fn_804012E8(void* self, long del);
void fn_802A5A10(void* p);
void fn_803F0E08(void* table, void* obj);
void fn_8040085C(void* obj, long a, long b, long c, void* d);
void fn_803AFC68();
void fn_803AFB9C();
void* fn_80400B98(void* alloc);
int __ptmf_test(void* p);
void __register_global_object(void* obj, void* dtor, void* chain);
}

extern void (*lbl_8054DA1C)(void*);                // operator delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long); // operator new hook (size, flags)
extern unsigned long lbl_80551150, lbl_80551128, lbl_80550FC0, lbl_80550FA8, lbl_80551280;
extern unsigned long lbl_8042DF28[];
extern unsigned long lbl_8049AE70[], lbl_8049AE64[];
extern char lbl_8049ADF8[], lbl_8049AE58[];
extern char lbl_8049AEA0[], lbl_8049CAC8[], lbl_8049AE80[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_8049AE40[];
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80499020[];
extern char lbl_80497468[], lbl_80499168[], lbl_80499158[];
extern char lbl_8054D938, lbl_8054ED60;
extern char lbl_80543118[], lbl_80543368[], lbl_8054335C[];
extern ClassDesc lbl_80543100;                     // static class descriptor of this TU
extern SetupEnt lbl_80543128[2];                   // two-entry setup table
extern char lbl_80543178[];                        // table object (vptr lbl_8049CAC8)
extern void* lbl_8054ED64;                         // registrar object (vptr only)
extern void* lbl_8054EC94;                         // registrar object (vptr only)
extern unsigned char lbl_80540388[];               // pool object (flag byte at +8)
extern signed char lbl_8054EC9C, lbl_8054EC9E;     // lazy-registration guards

// 0x803CDC68: class id
extern "C" unsigned long fn_803CDC68() { return lbl_80551150; }

// 0x803CDC70: constructor (base constructor, two vptrs, zero at +0x10)
extern "C" void* fn_803CDC70(void* self) {
    fn_803D05EC(self);
    *(void**)self = lbl_8049ADF8;
    *(void**)((char*)self + 0xc) = lbl_8049AE58;
    *(unsigned long*)((char*)self + 0x10) = 0;
    return self;
}

// 0x803CDCC0: scalar deleting destructor of a class without a base destructor
extern "C" void* fn_803CDCC0(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803CDD10: scalar deleting destructor with base destructor
extern "C" void* fn_803CDD10(void* self, short del) {
    if (self) {
        fn_803D0608(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803CDD7C / 0x803CDD9C: tail call of virtual slot 0xd4 of the second argument, with the first argument
extern "C" void* fn_803CDD7C(void* a, void* obj) {
    return ((VtSlot51*)obj)->v51(a);
}

// 0x803CDD98: empty
extern "C" void fn_803CDD98() {}

extern "C" void* fn_803CDD9C(void* a, void* obj) {
    return ((VtSlot51*)obj)->v51(a);
}

// 0x803CDDB8: empty
extern "C" void fn_803CDDB8() {}

// 0x803CDDBC: deleting destructor of a trivially destructible class (operator delete when del > 0)
extern "C" void* fn_803CDDBC(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803CDE00 / 0x803CDE0C: address of the table object
extern "C" void* fn_803CDE00() { return lbl_80543178; }
extern "C" void* fn_803CDE0C() { return lbl_80543178; }

// 0x803CDE18: factory: allocates the object (pool or new hook), stores it into *out and bumps its refcount
extern "C" void fn_803CDE18(void** out, Req* r) {
    void* p;
    if (lbl_80540388[8]) p = fn_80400B98(lbl_80540388);
    else p = lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned long v = r->f10;
        *(void**)p = lbl_80497488;
        *(unsigned long*)((char*)p + 4) = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_80499020;
        *(unsigned long*)((char*)p + 8) = v;
    }
    *out = p;
    if (p) *(unsigned long*)((char*)p + 4) += 1;
}

// 0x803CDED0: self+0x10 = first word of the object returned by virtual slot 0x28 of obj (lbl_80551280 if none)
extern "C" void fn_803CDED0(void* self, void* obj) {
    void* r = ((VtSlot8*)obj)->v8();
    unsigned long v;
    if (r == 0) v = lbl_80551280;
    else v = *(unsigned long*)r;
    *(unsigned long*)((char*)self + 0x10) = v;
}

// 0x803CDF24: registrar object destructor (four nested checks around one base-dtor call) and operator delete
extern "C" void* fn_803CDF24(void* self, short del) {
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

// 0x803CDF8C / 0x803CDF98: address of the class descriptor
extern "C" void* fn_803CDF8C() { return &lbl_80543100; }
extern "C" void* fn_803CDF98() { return &lbl_80543100; }

// 0x803CDFA4 / 0x803CDFDC: QueryInterface by class id (this or 0)
extern "C" void* fn_803CDFA4(void* self, unsigned long id) {
    if (id == lbl_80551128) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803CDFDC(void* self, unsigned long id) {
    if (id == lbl_80551128) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// NONMATCHING: 86% register allocation and argument order differ in the setup table, zero-fill loop (no stwu/bdnz form found) and the lazy-object call
// 0x803CE014: static initialiser of the TU (class descriptor, registrar, setup table, zeroed object, two lazy objects)
extern "C" void fn_803CE014() {
    ClassDesc* d = &lbl_80543100;
    d->name = lbl_8049AEA0;
    d->idptr = &lbl_8054D938;
    d->p8 = 0;
    d->pC = &lbl_8054ED60;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;

    fn_804012AC(&lbl_8054ED64);
    lbl_8054ED64 = lbl_80497EA0; fn_80402030(&lbl_8054ED64);
    lbl_8054ED64 = lbl_80498DE8; fn_80402030(&lbl_8054ED64);
    lbl_8054ED64 = lbl_8049B1A8; fn_80402030(&lbl_8054ED64);
    lbl_8054ED64 = lbl_8049AE40; fn_80402030(&lbl_8054ED64);
    __register_global_object(&lbl_8054ED64, (void*)fn_803CDF24, lbl_80543118);

    lbl_80543128[0].vp = lbl_8049AE80;
    lbl_80543128[0].f4 = 0;
    lbl_80543128[0].f8 = 0;
    {
        unsigned long* src = lbl_8042DF28;
        unsigned long w0 = src[0];
        unsigned long w1 = src[1];
        unsigned long w2 = src[2];
        lbl_80543128[0].c[0] = w0; lbl_80543128[0].c[1] = w1; lbl_80543128[0].c[2] = w2;
        lbl_80543128[0].d[0] = w0; lbl_80543128[0].d[1] = w1; lbl_80543128[0].d[2] = w2;
    }
    lbl_80543128[0].b24 = 0;
    lbl_80543128[1].vp = lbl_8049AE80;
    lbl_80543128[1].f4 = 0x54;
    lbl_80543128[1].f8 = 2;
    {
        unsigned long* s1 = lbl_8049AE70;
        unsigned long* s2 = lbl_8049AE64;
        lbl_80543128[1].c[0] = s1[0]; lbl_80543128[1].c[1] = s1[1]; lbl_80543128[1].c[2] = s1[2];
        lbl_80543128[1].d[0] = s2[0]; lbl_80543128[1].d[1] = s2[1]; lbl_80543128[1].d[2] = s2[2];
    }
    lbl_80543128[1].b24 = 0;

    char* h = lbl_80543178;
    *(unsigned long*)(h + 4) = 0;
    *(unsigned long*)(h + 8) = 0;
    *(unsigned long*)(h + 0xc) = 0;
    *(void**)h = lbl_8049CAC8;
    {
        char* p = h + 0xc;
        char* end = p + 0x3a * 8;
        while (p != end) { *(unsigned long*)(p + 4) = 0; p += 8; *(unsigned long*)p = 0; }
    }
    h[0x1e0] = 0;
    h[0x1e1] = 0;
    h[0x1e2] = 0;

    {
        unsigned long i = 0;
        SetupEnt* p = lbl_80543128;
        SetupEnt* q = lbl_80543128;
        for (; i < 2; i++) {
            if (p->f4 != 0) fn_803F0E08(h, q);
            p++;
            q++;
        }
    }

    if (lbl_8054EC9C == 0) {
        fn_8040085C(lbl_80540388, 0xc, 0, 0x20, lbl_8049AEA0 + 0xb);
        *(void**)lbl_80540388 = lbl_80499158;
        __register_global_object(lbl_80540388, (void*)fn_803AFC68, lbl_8054335C);
        lbl_8054EC9C = 1;
    }
    if (lbl_8054EC9E == 0) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80497468; fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80499168; fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_80543368);
        lbl_8054EC9E = 1;
    }
}

// 0x803CE2F4: word at +4
extern "C" void* fn_803CE2F4(void* self) { return *(void**)((char*)self + 4); }

// 0x803CE2FC: word at +8 with two bits from pointer-to-member tests at +0x18 and +0xc
extern "C" unsigned long fn_803CE2FC(char* self) {
    int t1, t2;
    unsigned long m1 = (unsigned long)(((t1 = __ptmf_test(self + 0x18)) | -t1) >> 31) & 0x10;
    unsigned long m2 = (unsigned long)(((t2 = __ptmf_test(self + 0xc)) | -t2) >> 31) & 0x8;
    return *(unsigned long*)(self + 8) | (m2 | m1);
}

// 0x803CE368: byte at +0x24
extern "C" unsigned char fn_803CE368(void* self) { return *((unsigned char*)self + 0x24); }

// NONMATCHING: 99.6% original calls the pointer-to-member helper fn_802A61B4, not __ptmf_scall
// 0x803CE370: call a pointer-to-member at holder+0xc on obj with two arguments (tail)
extern "C" void* fn_803CE370(void* obj, PtmfHolderC* h, void* a, void* b) {
    return (((PtmfObj*)obj)->*(h->pm))(a, b);
}

// 0x803CE3A4: call a pointer-to-member at holder+0x18 on obj with two arguments (tail)
extern "C" void* fn_803CE3A4(PtmfHolder18* h, void* obj, void* a, void* b) {
    return (((PtmfObj*)obj)->*(h->pm))(a, b);
}
