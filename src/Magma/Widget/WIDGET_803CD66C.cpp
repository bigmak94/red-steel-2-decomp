// Magma widget TU (packet D0671), 0x803CD66C-0x803CDC68, speed mode (default "magma" profile, no mode include).
// Registrar destructor (7 nested checks), class descriptor getters, QueryInterface chains, a static initialiser
// with two class registrars and a 58-entry zeroing loop, deleting destructor, pointer-to-member helpers.

struct PtmfObj;
typedef void* (PtmfObj::*PtmfFn2)(void*, void*);
struct PtmfHolderC { char pad[0xc]; PtmfFn2 pm; };
struct PtmfHolder18 { char pad[0x18]; PtmfFn2 pm; };

struct ClassDesc {                                                    // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

// 0x28-byte entry of the two-entry table at lbl_80542EB0
struct SetupEnt {
    void* vp; unsigned long f4; unsigned long f8;
    unsigned long c[3];
    unsigned long d[3];
    unsigned char b24; char pad[3];
};

extern "C" {
void fn_804012AC(void* self);
void fn_80402030(void* self);
void fn_804012E8(void* self, long del);
void fn_802A5A10(void* p);
void fn_804008CC(void* self, long del);
void fn_803F0E08(void* table, void* obj);
void fn_8040085C(void* obj, long a, long b, long c, void* d);
void fn_803AFBFC();
void fn_803AFB3C();
int __ptmf_test(void* p);
void __register_global_object(void* obj, void* dtor, void* chain);
}

extern "C" void* fn_803CDB14(void* self, short del);
extern void (*lbl_8054DA1C)(void*);                // operator delete hook (called through a pointer)
extern unsigned long lbl_80551110, lbl_805510E8, lbl_80550F28, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern unsigned long lbl_8042DF28[];
extern unsigned long lbl_8049AD6C[], lbl_8049AD60[];
extern char lbl_8049ADA8[], lbl_8049AD88[], lbl_8049AD78[], lbl_8049CAC8[], lbl_80499188[], lbl_80499198[];
extern char lbl_8054D930, lbl_8054ED58;
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497F70[], lbl_8049A988[], lbl_8049AD48[];
extern char lbl_80497468[];
extern char lbl_80542E78[], lbl_80542E84[], lbl_805430E4[], lbl_805430F0[];
extern ClassDesc lbl_80542E60;
extern char lbl_80542E90[0x5c];
extern SetupEnt lbl_80542EB0[2];
extern char lbl_80542F00[];
extern void* lbl_8054ED5C;
extern char lbl_805403B0[16];
extern void* lbl_8054EC98;
extern signed char lbl_8054EC9D, lbl_8054EC9F;

// 0x803CD66C: registrar object destructor (seven nested checks around one base-dtor call)
extern "C" void* fn_803CD66C(void* self, short del) {
    if (self) {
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
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803CD6E0 / 0x803CD6EC: address of the static class descriptor
extern "C" void* fn_803CD6E0() { return &lbl_80542E60; }
extern "C" void* fn_803CD6EC() { return &lbl_80542E60; }

// 0x803CD6F8: class id
extern "C" unsigned long fn_803CD6F8() { return lbl_80551110; }

// 0x803CD700 / 0x803CD75C: QueryInterface by class id (this or 0)
extern "C" void* fn_803CD700(void* self, unsigned long id) {
    if (id == lbl_80551110) return self;
    if (id == lbl_805510E8) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803CD75C(void* self, unsigned long id) {
    if (id == lbl_80551110) return self;
    if (id == lbl_805510E8) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// NONMATCHING: 83% target keeps the 58-pair zeroing loop as bdnz (not unrolled), register allocation of the table copies differs (logic checked against the asm)
// 0x803CD7B8: static initialiser of the TU (class descriptor, registrar, two lazily registered objects)
extern "C" void fn_803CD7B8() {
    ClassDesc* d = &lbl_80542E60;
    d->name = lbl_8049ADA8;
    d->idptr = &lbl_8054D930;
    d->p8 = 0;
    d->pC = &lbl_8054ED58;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054ED5C);
    lbl_8054ED5C = lbl_80497EA0; fn_80402030(&lbl_8054ED5C);
    lbl_8054ED5C = lbl_80498DE8; fn_80402030(&lbl_8054ED5C);
    lbl_8054ED5C = lbl_8049B1A8; fn_80402030(&lbl_8054ED5C);
    lbl_8054ED5C = lbl_80497E88; fn_80402030(&lbl_8054ED5C);
    lbl_8054ED5C = lbl_80497F70; fn_80402030(&lbl_8054ED5C);
    lbl_8054ED5C = lbl_8049A988; fn_80402030(&lbl_8054ED5C);
    lbl_8054ED5C = lbl_8049AD48; fn_80402030(&lbl_8054ED5C);
    __register_global_object(&lbl_8054ED5C, (void*)fn_803CD66C, lbl_80542E78);

    fn_8040085C(lbl_80542E90, 0x5C, 1, 0, 0);
    *(void**)lbl_80542E90 = lbl_8049AD78;
    __register_global_object(lbl_80542E90, (void*)fn_803CDB14, lbl_80542E84);

    SetupEnt* e = lbl_80542EB0;
    void* vp = lbl_8049AD88;
    e[0].vp = vp;
    e[0].f4 = 0;
    e[0].f8 = 0;
    {
        unsigned long* src = lbl_8042DF28;
        unsigned long w0 = src[0];
        unsigned long w1 = src[1];
        e[0].c[0] = w0; e[0].c[1] = w1;
        unsigned long w2 = src[2];
        e[0].c[2] = w2;
        e[0].d[0] = w0; e[0].d[1] = w1; e[0].d[2] = w2;
    }
    e[0].b24 = 0;
    e[1].vp = vp;
    e[1].f4 = 0x66;
    e[1].f8 = 2;
    {
        unsigned long* s1 = lbl_8049AD6C;
        unsigned long* s2 = lbl_8049AD60;
        e[1].c[0] = s1[0]; e[1].c[1] = s1[1]; e[1].c[2] = s1[2];
        e[1].d[0] = s2[0]; e[1].d[1] = s2[1]; e[1].d[2] = s2[2];
    }
    e[1].b24 = 0;

    {
        struct Pair { unsigned long x, y; };
        Pair* p = (Pair*)(lbl_80542F00 + 0xc);
        unsigned long n = 0x3a;
        do {
            p->y = 0;
            p++;
            p->x = 0;
        } while (--n);
    }
    *(unsigned long*)(lbl_80542F00 + 4) = 0;
    *(unsigned long*)(lbl_80542F00 + 8) = 0;
    *(unsigned long*)(lbl_80542F00 + 0xc) = 0;
    *(void**)lbl_80542F00 = lbl_8049CAC8;
    lbl_80542F00[0x1e0] = 0;
    lbl_80542F00[0x1e1] = 0;
    lbl_80542F00[0x1e2] = 0;

    {
        SetupEnt* p = lbl_80542EB0;
        SetupEnt* q = lbl_80542EB0;
        for (unsigned long i = 0; i < 2; i++) {
            if (p->f4 != 0) fn_803F0E08(lbl_80542F00, q);
            p++;
            q++;
        }
    }

    if (lbl_8054EC9D == 0) {
        char* nm = (char*)lbl_8049ADA8 + 7;
        fn_8040085C(lbl_805403B0, 0xc, 0, 0x20, nm);
        *(void**)lbl_805403B0 = lbl_80499188;
        __register_global_object(lbl_805403B0, (void*)fn_803AFBFC, lbl_805430E4);
        lbl_8054EC9D = 1;
    }
    if (lbl_8054EC9F == 0) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80497468; fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80499198; fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_805430F0);
        lbl_8054EC9F = 1;
    }
}

// 0x803CDB14: scalar deleting destructor
extern "C" void* fn_803CDB14(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803CDB80: word at +4
extern "C" void* fn_803CDB80(void* self) { return *(void**)((char*)self + 4); }

// 0x803CDB88: word at +8 with two bits from pointer-to-member tests at +0x18 and +0xc
extern "C" unsigned long fn_803CDB88(char* self) {
    int t1, t2;
    unsigned long m1 = (unsigned long)(((t1 = __ptmf_test(self + 0x18)) | -t1) >> 31) & 0x10;
    unsigned long m2 = (unsigned long)(((t2 = __ptmf_test(self + 0xc)) | -t2) >> 31) & 0x8;
    return *(unsigned long*)(self + 8) | (m2 | m1);
}

// 0x803CDBF4: byte at +0x24
extern "C" unsigned char fn_803CDBF4(void* self) { return *((unsigned char*)self + 0x24); }

// NONMATCHING: 99.6% original calls the pointer-to-member helper fn_802A61B4, not __ptmf_scall
// 0x803CDBFC: call a pointer-to-member at holder+0xc on obj with two arguments (tail)
extern "C" void* fn_803CDBFC(void* obj, PtmfHolderC* h, void* a, void* b) {
    return (((PtmfObj*)obj)->*(h->pm))(a, b);
}

// 0x803CDC30: call a pointer-to-member at holder+0x18 on obj with two arguments (tail)
extern "C" void* fn_803CDC30(PtmfHolder18* h, void* obj, void* a, void* b) {
    return (((PtmfObj*)obj)->*(h->pm))(a, b);
}
