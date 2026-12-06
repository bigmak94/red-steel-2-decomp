// Magma "Handler" class kit, packet D0765 (speed mode = default "magma" profile, no include).
// 0x80411158-0x80411CE8: field copies from a virtual getter (slot 8), class-id getters and QueryInterface, deleting
// destructors (registrar and base-class levels), member-function-pointer calls, flag word, and the static initialiser
// of this TU (class descriptor, registrar objects, the 0x28-byte entry table, the 0x1E4-byte manager and eight
// init-once singletons).
#define W(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define P(p, o) (*(void**)((char*)(p) + (o)))
#define B(p, o) (*(unsigned char*)((char*)(p) + (o)))
#define SH(p, o) (*(short*)((char*)(p) + (o)))

struct Vec3 { long x, y, z; };
struct Ent28 {                                     // element of lbl_8054C3E8 (0x28 bytes)
    void* vptr;                                    // 0x00
    long f4;                                       // 0x04
    long f8;                                       // 0x08
    Vec3 a;                                        // 0x0C
    Vec3 b;                                        // 0x18
    unsigned char f24;                             // 0x24
};
extern Ent28 lbl_8054C3E8[6];                      // entry table: six 0x28-byte entries

struct Cls;
typedef long (Cls::*PMF2)(long, long);
int __ptmf_test(void*);

struct HPmf {                                      // handler object with two member function pointers
    void* f0;                                      // 0x00
    long f4;                                       // 0x04
    long f8;                                       // 0x08
    PMF2 pmfC;                                     // 0x0C
    PMF2 pmf18;                                    // 0x18
    unsigned char f24;                             // 0x24
};

// virtual source object: slot 8 (0x28 = 8 + 4*8) returns the value pointer
struct MgmSrc {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
};

extern "C" {
void fn_803A969C(void* self, long del);            // second-base destructor
long fn_80400FC8(void* a, void* b);
void fn_80400E64(void* a, void* b);
void fn_804008CC(void* self, long del);            // base destructor
void fn_8040085C(void* a, long b, long c, long d, void* e);
void fn_803F0E08(void* a, void* b);
void fn_804012AC(void* self);                      // registrar base constructor
void fn_80402030(void* self);                      // registrar per-level step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_8039C80C(void* self, long del);
void* fn_8039BDBC(void* self, long del);
void* fn_8039D30C(void* self, long del);
void* fn_8039CA24(void* self, long del);
void* fn_8039C6AC(void* self, long del);
void* fn_803AFBFC(void* self, long del);
void* fn_803AFB3C(void* self, long del);
void* fn_8039D1DC(void* self, long del);
}

extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern char lbl_8049F4C0[], lbl_8049F494[], lbl_8049F4A0[], lbl_8049CAC8[];
struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_8054C398;                     // static class descriptor of this TU
extern char lbl_8054DA88, lbl_8054EFD8;            // small data: address only
extern void* lbl_8054EFDC;                         // registrar object (small data)
extern "C" void* fn_80411B94(void* self, short del);
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049F1B0[], lbl_8049EF38[], lbl_8049EE08[];
extern char lbl_8049F2C0[], lbl_8049F3F8[];
extern char lbl_8054C3B0[], lbl_8054C3BC[], lbl_8054C3C8[0x4c];
extern char lbl_8054C4D8[0x1e4];
extern Vec3 lbl_8042DF28;
extern Vec3 lbl_8049F428, lbl_8049F41C, lbl_8049F440, lbl_8049F434, lbl_8049F458, lbl_8049F44C;
extern Vec3 lbl_8049F470, lbl_8049F464, lbl_8049F488, lbl_8049F47C;
extern char lbl_80499188[], lbl_80497520[], lbl_804974F0[], lbl_80497538[], lbl_80499198[];
extern char lbl_80497468[], lbl_80497780[], lbl_80497500[], lbl_804977C0[];
extern char lbl_8054C6BC[], lbl_8054C6C8[], lbl_8054C6D4[], lbl_8054C6E0[], lbl_8054C6EC[];
extern char lbl_8054C6F8[], lbl_8054C704[], lbl_8054C710[];
extern char lbl_805403B0[0xc], lbl_8053F40C[0xc], lbl_8053F2A0[0xc], lbl_8053F444[0xc];
extern void* lbl_8054EC98;                         // registrar objects (small data)
extern void* lbl_8054EB80;
extern void* lbl_8054EB4C;
extern void* lbl_8054EB88;
extern signed char lbl_8054EC9D, lbl_8054EB9B, lbl_8054EB8E, lbl_8054EB9D, lbl_8054EC9F, lbl_8054EBAD, lbl_8054EBA0, lbl_8054EBAF;
extern unsigned long lbl_80551438, lbl_80551428, lbl_805513C8, lbl_805513D0, lbl_80551420, lbl_80550FC0, lbl_80550FA8;
extern long lbl_80551290, lbl_8054EE78;
extern float lbl_8054EEAC;
extern char lbl_8054EE74;

// 0x80411158: copies the short at the source value pointer (or a default long) into +0x3e
extern "C" void fn_80411158(void* self, MgmSrc* src) {
    void* p = src->v8();
    SH(self, 0x3e) = (short)(!p ? lbl_80551290 : *(long*)p);
}

// 0x804111B0: copies the float at the source value pointer (or a default float) into +0x40
extern "C" void fn_804111B0(void* self, MgmSrc* src) {
    void* p = src->v8();
    *(float*)((char*)self + 0x40) = !p ? lbl_8054EEAC : *(float*)p;
}

// 0x80411204: copies the word at the source value pointer (or a default word) into +0x44
extern "C" void fn_80411204(void* self, MgmSrc* src) {
    void* p = src->v8();
    P(self, 0x44) = !p ? (void*)lbl_8054EE78 : (void*)*(long*)p;
}

// 0x80411258: copies two halfwords (as bytes) from the source value pointer (or a default table) into +0x48/+0x49
extern "C" void fn_80411258(void* self, MgmSrc* src) {
    char* p = (char*)src->v8();
    if (!p) p = &lbl_8054EE74;
    *(signed char*)((char*)self + 0x48) = (signed char)SH(p, 0);
    *(signed char*)((char*)self + 0x49) = (signed char)SH(p, 2);
}

// 0x804112B8: deleting destructor (nested null checks around the second base destructor; registrar delete path)
extern "C" void* fn_804112B8(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    if (self) {
                        fn_803A969C(self, 0);
                    }
                }
            }
        }
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8054C3C8, self)) fn_80400E64(lbl_8054C3C8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x8041135C: deleting destructor of the registrar object (seven null-checked levels around the registrar base dtor)
extern "C" void* fn_8041135C(void* self, short del) {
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

// 0x804113D0 / 0x804113DC: address of the static class descriptor lbl_8054C398
extern "C" void* fn_804113D0() { return &lbl_8054C398; }
extern "C" void* fn_804113DC() { return &lbl_8054C398; }

// 0x804113E8: the class id stored in lbl_80551438
extern "C" unsigned long fn_804113E8() { return lbl_80551438; }

// 0x804113F0: QueryInterface by class id (this or 0)
extern "C" void* fn_804113F0(void* self, unsigned long id) {
    if (id == lbl_80551438) return self;
    if (id == lbl_80551428) return self;
    if (id == lbl_805513C8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x8041144C: QueryInterface by class id (this or 0), second copy
extern "C" void* fn_8041144C(void* self, unsigned long id) {
    if (id == lbl_80551438) return self;
    if (id == lbl_80551428) return self;
    if (id == lbl_805513C8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x804114A8: static initialiser of this TU (class descriptor lbl_8054C398, registrar lbl_8054EFDC with seven
// levels, object lbl_8054C3C8 with its registrar-like dtor, the entry table lbl_8054C3E8, the manager lbl_8054C4D8
// and eight init-once singletons, each with a __register_global_object destructor chain)
// NONMATCHING: 82.1% register choice of the Vec3 struct copies (the original keeps a pointer register per copy) and
// 8 bytes of extra code; the logic and the order of all stores match
extern "C" void fn_804114A8() {
    lbl_8054C398.name = lbl_8049F4C0;
    lbl_8054C398.idptr = &lbl_8054DA88;
    lbl_8054C398.p8 = 0;
    lbl_8054C398.pC = &lbl_8054EFD8;
    lbl_8054C398.b10 = 1; lbl_8054C398.b11 = 0; lbl_8054C398.b12 = 0; lbl_8054C398.b13 = 0; lbl_8054C398.b14 = 0;

    fn_804012AC(&lbl_8054EFDC);
    lbl_8054EFDC = (void*)lbl_80497EA0; fn_80402030(&lbl_8054EFDC);
    lbl_8054EFDC = (void*)lbl_80498DE8; fn_80402030(&lbl_8054EFDC);
    lbl_8054EFDC = (void*)lbl_8049F1B0; fn_80402030(&lbl_8054EFDC);
    lbl_8054EFDC = (void*)lbl_8049EF38; fn_80402030(&lbl_8054EFDC);
    lbl_8054EFDC = (void*)lbl_8049EE08; fn_80402030(&lbl_8054EFDC);
    lbl_8054EFDC = (void*)lbl_8049F2C0; fn_80402030(&lbl_8054EFDC);
    lbl_8054EFDC = (void*)lbl_8049F3F8; fn_80402030(&lbl_8054EFDC);
    __register_global_object(&lbl_8054EFDC, (void*)fn_8041135C, lbl_8054C3B0);

    fn_8040085C(lbl_8054C3C8, 0x4c, 1, 0, 0);
    *(void**)lbl_8054C3C8 = (void*)lbl_8049F494;
    __register_global_object(lbl_8054C3C8, (void*)fn_80411B94, lbl_8054C3BC);

    Ent28* e = &lbl_8054C3E8[0];
    e->vptr = (void*)lbl_8049F4A0;
    e->f4 = 0;
    e->f8 = 0;
    { const Vec3* s = &lbl_8042DF28; e->a = *s; e->b = *s; }
    e->f24 = 0;
    e[1].vptr = (void*)lbl_8049F4A0;
    e[1].f4 = 0x33;
    e[1].f8 = 6;
    { const Vec3* s = &lbl_8049F428; e[1].a = *s; }
    { const Vec3* s = &lbl_8049F41C; e[1].b = *s; }
    e[1].f24 = 0;
    e[2].vptr = (void*)lbl_8049F4A0;
    e[2].f4 = 0x34;
    e[2].f8 = 6;
    { const Vec3* s = &lbl_8049F440; e[2].a = *s; }
    { const Vec3* s = &lbl_8049F434; e[2].b = *s; }
    e[2].f24 = 0;
    e[3].vptr = (void*)lbl_8049F4A0;
    e[3].f4 = 0x32;
    e[3].f8 = 6;
    { const Vec3* s = &lbl_8049F458; e[3].a = *s; }
    { const Vec3* s = &lbl_8049F44C; e[3].b = *s; }
    e[3].f24 = 0;
    e[4].vptr = (void*)lbl_8049F4A0;
    e[4].f4 = 0x13;
    e[4].f8 = 6;
    { const Vec3* s = &lbl_8049F470; e[4].a = *s; }
    { const Vec3* s = &lbl_8049F464; e[4].b = *s; }
    e[4].f24 = 0;
    e[5].vptr = (void*)lbl_8049F4A0;
    e[5].f4 = 0x14;
    e[5].f8 = 6;
    { const Vec3* s = &lbl_8049F488; e[5].a = *s; }
    { const Vec3* s = &lbl_8049F47C; e[5].b = *s; }
    e[5].f24 = 0;

    *(long*)(lbl_8054C4D8 + 4) = 0;
    *(long*)(lbl_8054C4D8 + 8) = 0;
    *(long*)(lbl_8054C4D8 + 0xc) = 0;
    *(void**)lbl_8054C4D8 = (void*)lbl_8049CAC8;
    {
        unsigned long* p = (unsigned long*)(lbl_8054C4D8 + 0xc);
        unsigned long n = 0x3a;
        do {
            p[1] = 0;
            p += 2;
            p[0] = 0;
        } while (--n);
    }
    lbl_8054C4D8[0x1e0] = 0;
    lbl_8054C4D8[0x1e1] = 0;
    lbl_8054C4D8[0x1e2] = 0;

    {
        Ent28* p = &lbl_8054C3E8[0];
        Ent28* q = &lbl_8054C3E8[0];
        for (unsigned long i = 0; i < 6; i++) {
            if (p->f4 != 0) fn_803F0E08(lbl_8054C4D8, q);
            p++;
            q++;
        }
    }

    if (!lbl_8054EC9D) {
        fn_8040085C(lbl_805403B0, 0xc, 0, 0x20, lbl_8049F4C0 + 0xa);
        *(void**)lbl_805403B0 = (void*)lbl_80499188;
        __register_global_object(lbl_805403B0, (void*)fn_803AFBFC, lbl_8054C6BC);
        lbl_8054EC9D = 1;
    }
    if (!lbl_8054EB9B) {
        fn_8040085C(lbl_8053F40C, 0xc, 0, 0x20, lbl_8049F4C0 + 0xa);
        *(void**)lbl_8053F40C = (void*)lbl_80497520;
        __register_global_object(lbl_8053F40C, (void*)fn_8039C6AC, lbl_8054C6C8);
        lbl_8054EB9B = 1;
    }
    if (!lbl_8054EB8E) {
        fn_8040085C(lbl_8053F2A0, 0xc, 0, 0x20, lbl_8049F4C0 + 0xa);
        *(void**)lbl_8053F2A0 = (void*)lbl_804974F0;
        __register_global_object(lbl_8053F2A0, (void*)fn_8039BDBC, lbl_8054C6D4);
        lbl_8054EB8E = 1;
    }
    if (!lbl_8054EB9D) {
        fn_8040085C(lbl_8053F444, 0xc, 0, 0x20, lbl_8049F4C0 + 0xa);
        *(void**)lbl_8053F444 = (void*)lbl_80497538;
        __register_global_object(lbl_8053F444, (void*)fn_8039C80C, lbl_8054C6E0);
        lbl_8054EB9D = 1;
    }
    if (!lbl_8054EC9F) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = (void*)lbl_80497468; fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = (void*)lbl_80499198; fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_8054C6EC);
        lbl_8054EC9F = 1;
    }
    if (!lbl_8054EBAD) {
        fn_804012AC(&lbl_8054EB80);
        lbl_8054EB80 = (void*)lbl_80497468; fn_80402030(&lbl_8054EB80);
        lbl_8054EB80 = (void*)lbl_80497780; fn_80402030(&lbl_8054EB80);
        __register_global_object(&lbl_8054EB80, (void*)fn_8039D1DC, lbl_8054C6F8);
        lbl_8054EBAD = 1;
    }
    if (!lbl_8054EBA0) {
        fn_804012AC(&lbl_8054EB4C);
        lbl_8054EB4C = (void*)lbl_80497468; fn_80402030(&lbl_8054EB4C);
        lbl_8054EB4C = (void*)lbl_80497500; fn_80402030(&lbl_8054EB4C);
        __register_global_object(&lbl_8054EB4C, (void*)fn_8039CA24, lbl_8054C704);
        lbl_8054EBA0 = 1;
    }
    if (!lbl_8054EBAF) {
        fn_804012AC(&lbl_8054EB88);
        lbl_8054EB88 = (void*)lbl_80497468; fn_80402030(&lbl_8054EB88);
        lbl_8054EB88 = (void*)lbl_804977C0; fn_80402030(&lbl_8054EB88);
        __register_global_object(&lbl_8054EB88, (void*)fn_8039D30C, lbl_8054C710);
        lbl_8054EBAF = 1;
    }
}

// 0x80411B94: scalar deleting destructor (one null check around the base destructor; delete hook through a pointer)
extern "C" void* fn_80411B94(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80411C00: the word at +4
extern "C" void* fn_80411C00(void* self) { return P(self, 4); }

// NONMATCHING: 99.6% flag masks scheduled differently (same shape as fn_804106FC)
// 0x80411C08: flags word: field +8 | 0x10 if the ptmf at +0x18 is set | 0x8 if the ptmf at +0xc is set
extern "C" unsigned long fn_80411C08(void* self) {
    unsigned long r31 = __ptmf_test((char*)self + 0x18) ? 0x10 : 0;
    unsigned long r0 = __ptmf_test((char*)self + 0xc) ? 0x8 : 0;
    return W(self, 8) | (r0 | r31);
}

// 0x80411C74: a byte field at +0x24
extern "C" unsigned char fn_80411C74(void* self) { return B(self, 0x24); }

// 0x80411C7C: call of the member function pointer at self+0xc with (b, c); this = arg1 (the helper fn_802A61B4)
// NONMATCHING: 99.6% the original calls the helper fn_802A61B4 (pmf in r12), not the member-pointer call emitted here
extern "C" long fn_80411C7C(Cls* obj, HPmf* self, long b, long c) {
    return (obj->*self->pmfC)(b, c);
}

// 0x80411CB0: call of the member function pointer at self+0x18 with (b, c); this = arg2
extern "C" long fn_80411CB0(HPmf* self, Cls* obj, long b, long c) {
    return (obj->*self->pmf18)(b, c);
}
