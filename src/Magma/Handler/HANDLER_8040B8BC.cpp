// Magma handler TU at 0x8040B8BC (packet D0755), speed mode (default "magma" profile, no include).
// Member-pointer and vtable calls use raw slot offsets: slot = (offset - 8) / 4 (CodeWarrior vtables have 2 header words).

#define W(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define P(p, o) (*(void**)((char*)(p) + (o)))
#define B(p, o) (*(unsigned char*)((char*)(p) + (o)))
#define H(p, o) (*(short*)((char*)(p) + (o)))

struct Vec3 { long x, y, z; };
struct ShortPair { short a, b; };
struct ClassDesc {                                  // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct HEntry {                                     // 0x28-byte entry of the table lbl_8054B218 (flag at +0x24)
    void* name; long id; long n; Vec3 a; Vec3 b; unsigned char flag;
};
struct Obj380 {                                     // static object lbl_8054B380 (size 0x1e3)
    void* vptr; long f4; long f8; long fc; long w[112];
    unsigned char pad1d0[0x10];
    unsigned char b1e0, b1e1, b1e2;
};

struct Cls;
typedef long (Cls::*PMF2)(long, long);
struct MgmHandler {                                 // (only the offsets used here; a 12-byte member pointer)
    void* f0; long f4; long f8;
    PMF2 pmfC;                                      // 0x0c
    PMF2 pmf18;                                     // 0x18
    unsigned char f24;                              // 0x24
};

// vtable slot 8 (offset 0x28) of an object: the only virtual call of this TU
struct IVirt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
};

extern ClassDesc lbl_8054B1C8;                      // class descriptor of this TU (address only in the callers)
extern char lbl_8049ED50[], lbl_8049ED30[], lbl_8049ED24[], lbl_8049CAC8[];
extern char lbl_8054DA58, lbl_8054EF78;             // small data: addresses only
extern char lbl_8054B1E0[], lbl_8054B1EC[], lbl_8054B564[], lbl_8054B570[], lbl_8054B57C[];
extern char lbl_8054B588[], lbl_8054B594[], lbl_8054B5A0[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049F1B0[], lbl_8049EF38[], lbl_8049EE08[], lbl_8049EC40[];
extern char lbl_80497468[], lbl_80497520[], lbl_80497538[], lbl_80497780[], lbl_804977C0[];
extern char lbl_80499188[], lbl_80499198[], lbl_8049EDA8[], lbl_8049EE20[];
extern void* lbl_8054EF7C;                          // registrar object (vptr slot, small data)
extern long lbl_8054EF80, lbl_8054EF84, lbl_8054EF88;
extern void* lbl_8054B1F8[20];                      // 0x50-byte object pointer table (fn_8040085C)
extern void* lbl_8054EC98, *lbl_8054EB80, *lbl_8054EB88;
extern void* lbl_8053F40C[3], *lbl_8053F444[3], *lbl_805403B0[3];
extern signed char lbl_8054EC9D, lbl_8054EB9B, lbl_8054EB9D, lbl_8054EC9F, lbl_8054EBAD, lbl_8054EBAF;
extern HEntry lbl_8054B218[9];
extern Obj380 lbl_8054B380;
extern Vec3 lbl_8042DF28, lbl_8049EC70, lbl_8049EC64, lbl_8049EC88, lbl_8049EC7C, lbl_8049ECA0;
extern Vec3 lbl_8049EC94, lbl_8049ECB8, lbl_8049ECAC, lbl_8049ECD0, lbl_8049ECC4, lbl_8049ECE8;
extern Vec3 lbl_8049ECDC, lbl_8049ED00, lbl_8049ECF4, lbl_8049ED18, lbl_8049ED0C;
extern ShortPair lbl_8054EE74;                      // default pair (small data)
extern unsigned long lbl_8054EE78;
extern unsigned long lbl_805513C0, lbl_805513C8, lbl_805513D0, lbl_80551420, lbl_80550FC0, lbl_80550FA8;
extern short lbl_8054EF98[4];
extern void (*lbl_8054DA1C)(void*);                 // delete hook of Magma (called through a pointer)

extern "C" {
void* fn_803A969C(void*, long);                     // base-class deleting destructor
void fn_804008CC(void*, long);
void fn_804012AC(void*);                            // registrar base constructor
void fn_804012E8(void*, long);                      // registrar base destructor
void fn_80402030(void*);                            // registration step
void fn_802A5A10(void*);                            // operator delete
long fn_80400FC8(void*, void*);
void fn_80400E64(void*, void*);
void fn_8040085C(void*, long, long, long, void*);
void fn_803F0E08(void*, void*);
void fn_8040D028(void*);
void fn_8040D0A4(void*);
void fn_8040D324(void*);
void fn_8040C4C4(void*);
int __ptmf_test(void*);
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_8040BAB8(void*, short);                    // registrar destructor (defined below)
void* fn_8040C30C(void*, short);                    // deleting destructor (defined below)
void* fn_803AFBFC(void*, short);
void* fn_803AFB3C(void*, short);
void* fn_8039C6AC(void*, short);
void* fn_8039C80C(void*, short);
void* fn_8039D1DC(void*, short);
void* fn_8039D30C(void*, short);
}

// 0x8040B8BC: copy of the word at +0x40 of the object returned by the virtual call (slot 8) of arg2, or lbl_8054EE78
extern "C" void fn_8040B8BC(void* self, void* other) {
    void* r = ((IVirt*)other)->v8();
    W(self, 0x40) = r == 0 ? lbl_8054EE78 : *(unsigned long*)r;
}

// 0x8040B910: same as above, stored at +0x44
extern "C" void fn_8040B910(void* self, void* other) {
    void* r = ((IVirt*)other)->v8();
    W(self, 0x44) = r == 0 ? lbl_8054EE78 : *(unsigned long*)r;
}

// 0x8040B964: same as above, stored at +0x48
extern "C" void fn_8040B964(void* self, void* other) {
    void* r = ((IVirt*)other)->v8();
    W(self, 0x48) = r == 0 ? lbl_8054EE78 : *(unsigned long*)r;
}

// 0x8040B9B8: two signed bytes from the pair returned by the virtual call (or the default pair) at +0x4c / +0x4d
extern "C" void fn_8040B9B8(void* self, void* other) {
    void* r = ((IVirt*)other)->v8();
    ShortPair* p = r == 0 ? &lbl_8054EE74 : (ShortPair*)r;
    short sb = p->b;
    short sa = p->a;
    *(signed char*)((char*)self + 0x4c) = (signed char)sa;
    *(signed char*)((char*)self + 0x4d) = (signed char)sb;
}

// 0x8040BA18: scalar deleting destructor, four nested levels around the base dtor
extern "C" void* fn_8040BA18(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) fn_803A969C(self, 0);
            }
        }
        if (del > 0 && self) {
            if (fn_80400FC8(&lbl_8054B1F8[0], self)) fn_80400E64(&lbl_8054B1F8[0], self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x8040BAB8: destructor of the registrar object (six nested levels around the base dtor)
extern "C" void* fn_8040BAB8(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    if (self) {
                        if (self) fn_804012E8(self, 0);
                    }
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8040BB28 / 0x8040BB34: address of the static class descriptor
extern "C" void* fn_8040BB28() { return &lbl_8054B1C8; }
extern "C" void* fn_8040BB34() { return &lbl_8054B1C8; }

// 0x8040BB40: class id
extern "C" unsigned long fn_8040BB40() { return lbl_805513C0; }

// 0x8040BB48: QueryInterface by class id (this or 0)
extern "C" void* fn_8040BB48(void* self, unsigned long id) {
    if (id == lbl_805513C0) return self;
    if (id == lbl_805513C8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x8040BB98: the same QueryInterface (identical code at a second address)
extern "C" void* fn_8040BB98(void* self, unsigned long id) {
    if (id == lbl_805513C0) return self;
    if (id == lbl_805513C8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// NONMATCHING: 78.5% the Vec3 copies of the 9-entry table are emitted per word (the original copies 8 then 4 bytes through one pointer) and the second loop pointer is not kept in r28
// 0x8040BBE8: static initialiser of the TU (class descriptor, registrars, the 9-entry table, byte-flagged registrations)
extern "C" void fn_8040BBE8() {
    lbl_8054B1C8.name = lbl_8049ED50;
    lbl_8054B1C8.idptr = &lbl_8054DA58;
    lbl_8054B1C8.p8 = 0;
    lbl_8054B1C8.pC = &lbl_8054EF78;
    lbl_8054B1C8.b10 = 1;
    lbl_8054B1C8.b11 = 0;
    lbl_8054B1C8.b12 = 0;
    lbl_8054B1C8.b13 = 0;
    lbl_8054B1C8.b14 = 0;

    fn_804012AC(&lbl_8054EF7C);
    lbl_8054EF7C = lbl_80497EA0; fn_80402030(&lbl_8054EF7C);
    lbl_8054EF7C = lbl_80498DE8; fn_80402030(&lbl_8054EF7C);
    lbl_8054EF7C = lbl_8049F1B0; fn_80402030(&lbl_8054EF7C);
    lbl_8054EF7C = lbl_8049EF38; fn_80402030(&lbl_8054EF7C);
    lbl_8054EF7C = lbl_8049EE08; fn_80402030(&lbl_8054EF7C);
    lbl_8054EF7C = lbl_8049EC40; fn_80402030(&lbl_8054EF7C);
    __register_global_object(&lbl_8054EF7C, (void*)fn_8040BAB8, lbl_8054B1E0);

    lbl_8054EF80 = -1;
    lbl_8054EF84 = -1;
    lbl_8054EF88 = -1;

    fn_8040085C(&lbl_8054B1F8[0], 0x50, 1, 0, 0);
    lbl_8054B1F8[0] = lbl_8049ED24;
    __register_global_object(&lbl_8054B1F8[0], (void*)fn_8040C30C, lbl_8054B1EC);

    lbl_8054B218[0].name = lbl_8049ED30;
    lbl_8054B218[0].id = 0x0;
    lbl_8054B218[0].n = 0;
    {
        const Vec3* s = &lbl_8042DF28;
        lbl_8054B218[0].a = *s;
        s = &lbl_8042DF28;
        lbl_8054B218[0].b = *s;
    }
    lbl_8054B218[0].flag = 0;
    lbl_8054B218[1].name = lbl_8049ED30;
    lbl_8054B218[1].id = 0x25;
    lbl_8054B218[1].n = 6;
    {
        const Vec3* s = &lbl_8049EC70;
        lbl_8054B218[1].a = *s;
        s = &lbl_8049EC64;
        lbl_8054B218[1].b = *s;
    }
    lbl_8054B218[1].flag = 0;
    lbl_8054B218[2].name = lbl_8049ED30;
    lbl_8054B218[2].id = 0x26;
    lbl_8054B218[2].n = 6;
    {
        const Vec3* s = &lbl_8049EC88;
        lbl_8054B218[2].a = *s;
        s = &lbl_8049EC7C;
        lbl_8054B218[2].b = *s;
    }
    lbl_8054B218[2].flag = 0;
    lbl_8054B218[3].name = lbl_8049ED30;
    lbl_8054B218[3].id = 0xf;
    lbl_8054B218[3].n = 6;
    {
        const Vec3* s = &lbl_8049ECA0;
        lbl_8054B218[3].a = *s;
        s = &lbl_8049EC94;
        lbl_8054B218[3].b = *s;
    }
    lbl_8054B218[3].flag = 0;
    lbl_8054B218[4].name = lbl_8049ED30;
    lbl_8054B218[4].id = 0x10;
    lbl_8054B218[4].n = 6;
    {
        const Vec3* s = &lbl_8049ECB8;
        lbl_8054B218[4].a = *s;
        s = &lbl_8049ECAC;
        lbl_8054B218[4].b = *s;
    }
    lbl_8054B218[4].flag = 0;
    lbl_8054B218[5].name = lbl_8049ED30;
    lbl_8054B218[5].id = 0x11;
    lbl_8054B218[5].n = 6;
    {
        const Vec3* s = &lbl_8049ECD0;
        lbl_8054B218[5].a = *s;
        s = &lbl_8049ECC4;
        lbl_8054B218[5].b = *s;
    }
    lbl_8054B218[5].flag = 0;
    lbl_8054B218[6].name = lbl_8049ED30;
    lbl_8054B218[6].id = 0x12;
    lbl_8054B218[6].n = 6;
    {
        const Vec3* s = &lbl_8049ECE8;
        lbl_8054B218[6].a = *s;
        s = &lbl_8049ECDC;
        lbl_8054B218[6].b = *s;
    }
    lbl_8054B218[6].flag = 0;
    lbl_8054B218[7].name = lbl_8049ED30;
    lbl_8054B218[7].id = 0x13;
    lbl_8054B218[7].n = 6;
    {
        const Vec3* s = &lbl_8049ED00;
        lbl_8054B218[7].a = *s;
        s = &lbl_8049ECF4;
        lbl_8054B218[7].b = *s;
    }
    lbl_8054B218[7].flag = 0;
    lbl_8054B218[8].name = lbl_8049ED30;
    lbl_8054B218[8].id = 0x14;
    lbl_8054B218[8].n = 6;
    {
        const Vec3* s = &lbl_8049ED18;
        lbl_8054B218[8].a = *s;
        s = &lbl_8049ED0C;
        lbl_8054B218[8].b = *s;
    }
    lbl_8054B218[8].flag = 0;

    lbl_8054B380.f4 = 0;
    lbl_8054B380.f8 = 0;
    lbl_8054B380.fc = 0;
    lbl_8054B380.vptr = lbl_8049CAC8;
    {
        unsigned char* p = (unsigned char*)&lbl_8054B380 + 0xC;
        long n = 0x3A;
        do {
            *(long*)(p + 4) = 0;
            p += 8;
            *(long*)p = 0;
        } while (--n != 0);
    }
    lbl_8054B380.b1e0 = 0;
    lbl_8054B380.b1e1 = 0;
    lbl_8054B380.b1e2 = 0;

    {
        HEntry* q = lbl_8054B218;
        HEntry* r = lbl_8054B218;
        for (unsigned long i = 0; i < 9; i++) {
            if (q->id != 0) fn_803F0E08(&lbl_8054B380, r);
            q++;
            r++;
        }
    }

    if (lbl_8054EC9D == 0) {
        fn_8040085C(&lbl_805403B0[0], 0xC, 0, 0x20, lbl_8049ED50 + 0xF);
        lbl_805403B0[0] = lbl_80499188;
        __register_global_object(&lbl_805403B0[0], (void*)fn_803AFBFC, lbl_8054B564);
        lbl_8054EC9D = 1;
    }
    if (lbl_8054EB9B == 0) {
        fn_8040085C(&lbl_8053F40C[0], 0xC, 0, 0x20, lbl_8049ED50 + 0xF);
        lbl_8053F40C[0] = lbl_80497520;
        __register_global_object(&lbl_8053F40C[0], (void*)fn_8039C6AC, lbl_8054B570);
        lbl_8054EB9B = 1;
    }
    if (lbl_8054EB9D == 0) {
        fn_8040085C(&lbl_8053F444[0], 0xC, 0, 0x20, lbl_8049ED50 + 0xF);
        lbl_8053F444[0] = lbl_80497538;
        __register_global_object(&lbl_8053F444[0], (void*)fn_8039C80C, lbl_8054B57C);
        lbl_8054EB9D = 1;
    }
    if (lbl_8054EC9F == 0) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80497468; fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80499198; fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_8054B588);
        lbl_8054EC9F = 1;
    }
    if (lbl_8054EBAD == 0) {
        fn_804012AC(&lbl_8054EB80);
        lbl_8054EB80 = lbl_80497468; fn_80402030(&lbl_8054EB80);
        lbl_8054EB80 = lbl_80497780; fn_80402030(&lbl_8054EB80);
        __register_global_object(&lbl_8054EB80, (void*)fn_8039D1DC, lbl_8054B594);
        lbl_8054EBAD = 1;
    }
    if (lbl_8054EBAF == 0) {
        fn_804012AC(&lbl_8054EB88);
        lbl_8054EB88 = lbl_80497468; fn_80402030(&lbl_8054EB88);
        lbl_8054EB88 = lbl_804977C0; fn_80402030(&lbl_8054EB88);
        __register_global_object(&lbl_8054EB88, (void*)fn_8039D30C, lbl_8054B5A0);
        lbl_8054EBAF = 1;
    }
}

// 0x8040C30C: deleting destructor of a one-level class (base dtor fn_804008CC)
extern "C" void* fn_8040C30C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8040C378: the pointer at +4
extern "C" void* fn_8040C378(void* self) { return P(self, 4); }

// 0x8040C380: flags word: field +8 | 0x8 if the ptmf at +0xc is set | 0x10 if the ptmf at +0x18 is set
extern "C" unsigned long fn_8040C380(void* self) {
    unsigned long r31 = __ptmf_test((char*)self + 0x18) ? 0x10 : 0;
    unsigned long r0 = __ptmf_test((char*)self + 0xc) ? 0x8 : 0;
    return W(self, 8) | (r0 | r31);
}

// 0x8040C3EC: a byte field at +0x24
extern "C" unsigned char fn_8040C3EC(void* self) { return B(self, 0x24); }

// 0x8040C3F4: call of the member function pointer at self+0xc with (b, c); this = arg1
// NONMATCHING: 99.6% the original calls the helper fn_802A61B4 (pmf in r12), not the member-pointer call emitted here
extern "C" long fn_8040C3F4(Cls* obj, MgmHandler* self, long b, long c) {
    return (obj->*self->pmfC)(b, c);
}

// 0x8040C428: call of the member function pointer at self+0x18 with (b, c); this = arg2
extern "C" long fn_8040C428(MgmHandler* self, Cls* obj, long b, long c) {
    return (obj->*self->pmf18)(b, c);
}

// 0x8040C460: constructor (base ctor, two vtable words, four shorts from lbl_8054EF98)
extern "C" void* fn_8040C460(void* self) {
    fn_8040D028(self);
    P(self, 0) = lbl_8049EDA8;
    P(self, 0x20) = lbl_8049EE20;
    H(self, 0x24) = 0;
    H(self, 0x26) = 0;
    H(self, 0x28) = 0;
    H(self, 0x2a) = 0;
    fn_8040C4C4(self);
    return self;
}

// 0x8040C4C4: four shorts at +0x24..+0x2a copied from lbl_8054EF98
extern "C" void fn_8040C4C4(void* self) {
    H(self, 0x24) = lbl_8054EF98[0];
    H(self, 0x26) = lbl_8054EF98[1];
    H(self, 0x28) = lbl_8054EF98[2];
    H(self, 0x2a) = lbl_8054EF98[3];
}

// 0x8040C4EC: the same copy after the base constructor fn_8040D0A4
extern "C" void fn_8040C4EC(void* self) {
    fn_8040D0A4(self);
    H(self, 0x24) = lbl_8054EF98[0];
    H(self, 0x26) = lbl_8054EF98[1];
    H(self, 0x28) = lbl_8054EF98[2];
    H(self, 0x2a) = lbl_8054EF98[3];
}

// 0x8040C53C: copy of the four shorts at +0x24..+0x2a from arg2 to arg1 (after fn_8040D324 on arg1)
extern "C" void fn_8040C53C(void* self, void* other) {
    fn_8040D324(self);
    H(self, 0x24) = H(other, 0x24);
    H(self, 0x26) = H(other, 0x26);
    H(self, 0x28) = H(other, 0x28);
    H(self, 0x2a) = H(other, 0x2a);
}
