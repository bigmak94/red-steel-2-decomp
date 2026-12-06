// Magma handler TU at 0x804090A0 (packet D0751), speed mode (default "magma" profile, no include).
// Deleting destructors (nested "if (self)" copies from the compiler-generated base chain), class-id compare chains,
// a pool/registry removal, member-pointer calls (__ptmf_test / __ptmf_scall) and small accessors.

extern char lbl_8054AB04[], lbl_8054AAC0[];          // registry object (0x1C bytes), address-returning static
extern unsigned long lbl_80551380, lbl_805513C8, lbl_805513D0, lbl_80551420, lbl_80550FC0, lbl_80550FA8;
extern void (*lbl_8054DA1C)(void*);                  // operator delete hook of Magma (called through a pointer)


struct T3 { unsigned long a, b, c; };
#define U32(b, o) (*(unsigned long*)((char*)(b) + (o)))
#define U8(b, o) (*(unsigned char*)((char*)(b) + (o)))
#define PTR(b, o) (*(void**)((char*)(b) + (o)))

// static initialiser (fn_804093D0): globals and registrar objects of this TU
extern char lbl_8049EA78[], lbl_8054AAD8[], lbl_8054AAE8[], lbl_8054AAF8[], lbl_8054AB20[], lbl_8054ACD8[];
extern char lbl_8054AEBC[], lbl_8054AEC8[], lbl_8054AED4[], lbl_8054AEE0[], lbl_8054AEEC[], lbl_8054AEF8[];
extern char lbl_8054AF04[], lbl_8054AF10[], lbl_8054AF1C[], lbl_8053F40C[], lbl_8053F428[], lbl_80543680[];
extern char lbl_805403B0[], lbl_80497EA0[], lbl_80498DE8[], lbl_8049F1B0[], lbl_8049EF38[], lbl_8049EE08[];
extern char lbl_8049E938[], lbl_80497520[], lbl_8049752C[], lbl_80497780[], lbl_804977A0[], lbl_80497468[];
extern char lbl_80499188[], lbl_80499198[], lbl_8049B048[], lbl_8049B058[], lbl_8049AFF8[], lbl_8049CAC8[];
extern char lbl_8049EA4C[], lbl_8049EA58[];
extern char lbl_8054DA48, lbl_8054EF58;
extern void* lbl_8054EF5C;
extern long lbl_8054EF60, lbl_8054EF64;
extern float lbl_80551398;
extern void* lbl_8054EC98, *lbl_8054EB80, *lbl_8054EB84, *lbl_8054ED78, *lbl_8054ED7C;
extern signed char lbl_8054EC9D, lbl_8054EB9B, lbl_8054EB9C, lbl_8054ED81, lbl_8054EC9F, lbl_8054EBAD, lbl_8054EBAE, lbl_8054ED83, lbl_8054ED84;
extern unsigned long lbl_8042DF28[3], lbl_8049E968[3], lbl_8049E95C[3], lbl_8049E980[3], lbl_8049E974[3], lbl_8049E998[3];
extern unsigned long lbl_8049E98C[3], lbl_8049E9B0[3], lbl_8049E9A4[3], lbl_8049E9C8[3], lbl_8049E9BC[3], lbl_8049E9E0[3];
extern unsigned long lbl_8049E9D4[3], lbl_8049E9F8[3], lbl_8049E9EC[3], lbl_8049EA10[3], lbl_8049EA04[3], lbl_8049EA28[3];
extern unsigned long lbl_8049EA1C[3], lbl_8049EA40[3], lbl_8049EA34[3];
extern "C" {
void fn_804012AC(void*);
void fn_80402030(void*);
void fn_803F0E08(void*, void*);
void fn_8040085C(void*, long, long, long, void*);
void* __register_global_object(void*, void*, void*);
void fn_803AFBFC();
void fn_8039C6AC();
void fn_8039C75C();
void fn_803CFDEC();
void fn_803AFB3C();
void fn_8039D1DC();
void fn_8039D274();
void fn_803CFD2C();
void fn_803CFCCC();
}

extern "C" {
void fn_803A969C(void*, long);                       // base-class destructor
void fn_804012E8(void*, long);                       // base-class destructor
void fn_804008CC(void*, long);                       // base-class destructor
void fn_802A5A10(void*);                             // operator delete
long fn_80400FC8(void*, void*);                      // registry: returns nonzero when self is registered
void fn_80400E64(void*, void*);                      // registry: remove self
int __ptmf_test(void*);
void* __ptmf_scall(void*, void*, void*, void*);
void fn_802A61B4(void*, void*, void*, void*);
long fn_803B6824(void*, long, long);
}

// 0x804090A0: deleting destructor; registry removal when del > 0, else the delete hook
extern "C" void* fn_804090A0(void* self, short del) {
    if (self) {
        if (self) if (self) if (self) fn_803A969C(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8054AB04, self)) fn_80400E64(lbl_8054AB04, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x80409140: deleting destructor (base destructor, operator delete when del > 0)
extern "C" void* fn_80409140(void* self, short del) {
    if (self) {
        if (self) if (self) if (self) if (self) if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x804091B0: deleting destructor (base destructor, operator delete when del > 0)
extern "C" void* fn_804091B0(void* self, short del) {
    if (self) {
        if (self) if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80409214: deleting destructor (base destructor, operator delete when del > 0)
extern "C" void* fn_80409214(void* self, short del) {
    if (self) {
        if (self) if (self) if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8040927C: deleting destructor (base destructor, operator delete when del > 0)
extern "C" void* fn_8040927C(void* self, short del) {
    if (self) {
        if (self) if (self) if (self) if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x804092E8: address of the static object lbl_8054AAC0
extern "C" void* fn_804092E8() { return lbl_8054AAC0; }

// 0x804092F4: the same address (second copy of the accessor)
extern "C" void* fn_804092F4() { return lbl_8054AAC0; }

// 0x80409300: class id global
extern "C" unsigned long fn_80409300() { return lbl_80551380; }

// 0x80409308: QueryInterface by class id (self or 0)
extern "C" void* fn_80409308(void* self, unsigned long id) {
    if (id == lbl_80551380) return self;
    if (id == lbl_805513C8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x80409358: QueryInterface by class id (self or 0), same table as fn_80409308
extern "C" void* fn_80409358(void* self, unsigned long id) {
    if (id == lbl_80551380) return self;
    if (id == lbl_805513C8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// NONMATCHING: 30% the original keeps a dead li/blr/lwz/blr block between the this+0x24 setup and the tail call; goto/dead statements are dropped
// 0x804093A8: tail call of fn_803B6824 with this+0x24 and the two shorts behind the pointer argument
extern "C" long fn_804093A8(char* self, short* p) {
    return fn_803B6824(self + 0x24, p[0], p[1]);
}

// 0x80409CDC: deleting destructor (base destructor, delete hook when del > 0)
extern "C" void* fn_80409CDC(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80409D48: word at +4
extern "C" unsigned long fn_80409D48(void* self) { return *(unsigned long*)((char*)self + 4); }

// 0x80409D50: word at +8 | 0x8 if the ptmf at +0xC is set | 0x10 if the ptmf at +0x18 is set
extern "C" unsigned long fn_80409D50(void* self) {
    unsigned long r31 = __ptmf_test((char*)self + 0x18) ? 0x10 : 0;
    unsigned long r0 = __ptmf_test((char*)self + 0xc) ? 0x8 : 0;
    return *(unsigned long*)((char*)self + 8) | (r0 | r31);
}

// 0x80409DBC: byte at +0x24
extern "C" unsigned char fn_80409DBC(void* self) { return *((unsigned char*)self + 0x24); }

struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);

// 0x80409DC4: call of the pointer-to-member at +0xC of arg2 on this = arg1 with (a, b)
// NONMATCHING: 99.6% the original calls the 4-byte helper fn_802A61B4 (__ptmf_scall4), this build calls through the pmf
extern "C" void fn_80409DC4(PMF_Target* self, void* obj, long a, long b) {
    (self->*(*(PMF*)((char*)obj + 0xC)))(a, b);
}

// 0x80409DF8: call of the pointer-to-member at +0x18 of arg1 on obj = arg2 with (a, b)
extern "C" void fn_80409DF8(void* p, PMF_Target* obj, long a, long b) {
    (obj->*(*(PMF*)((char*)p + 0x18)))(a, b);
}

// NONMATCHING: 94.5% register choice of the 3-word copies (a/b swapped), entry 0 base-address order, and the
// zero loop (the original is a bdnz loop with stwu; the compiler unrolls or does not form it); logic identical
// 0x804093D0: static initialiser of this TU (.ctors): fills the class descriptors, the handler tables and the
// registrar objects, then registers their destructors. Speed mode; the statement order is the order of the asm.
extern "C" void fn_804093D0() {
    unsigned long c, a, b;
    char* e;
    // lbl_8054AAC0: 0x18-byte static object (vtable pointers, flags)
    PTR(lbl_8054AAC0, 0x0) = lbl_8049EA78;
    PTR(lbl_8054AAC0, 0x4) = &lbl_8054DA48;
    U32(lbl_8054AAC0, 0x8) = 0;
    PTR(lbl_8054AAC0, 0xC) = &lbl_8054EF58;
    U8(lbl_8054AAC0, 0x10) = 1;
    U8(lbl_8054AAC0, 0x11) = 0;
    U8(lbl_8054AAC0, 0x12) = 0;
    U8(lbl_8054AAC0, 0x13) = 0;
    U8(lbl_8054AAC0, 0x14) = 0;
    fn_804012AC(&lbl_8054EF5C);
    lbl_8054EF5C = lbl_80497EA0;
    fn_80402030(&lbl_8054EF5C);
    lbl_8054EF5C = lbl_80498DE8;
    fn_80402030(&lbl_8054EF5C);
    lbl_8054EF5C = lbl_8049F1B0;
    fn_80402030(&lbl_8054EF5C);
    lbl_8054EF5C = lbl_8049EF38;
    fn_80402030(&lbl_8054EF5C);
    lbl_8054EF5C = lbl_8049EE08;
    fn_80402030(&lbl_8054EF5C);
    lbl_8054EF5C = lbl_8049E938;
    fn_80402030(&lbl_8054EF5C);
    __register_global_object(&lbl_8054EF5C, (void*)fn_80409140, lbl_8054AAD8);
    {
        float f0 = lbl_80551398;
        ((float*)lbl_8054AAE8)[0] = f0;
        ((float*)lbl_8054AAE8)[1] = f0;
        f0 = *(float*)((char*)&lbl_80551398 + 8);
        ((float*)lbl_8054AAE8)[2] = f0;
        ((float*)lbl_8054AAE8)[3] = f0;
    }
    lbl_8054EF60 = -1;
    lbl_8054EF64 = -1;
    fn_8040085C(lbl_8054AB04, 0x5C, 1, 0, 0);
    PTR(lbl_8054AB04, 0x0) = lbl_8049EA4C;
    __register_global_object(lbl_8054AB04, (void*)fn_80409CDC, lbl_8054AAF8);
    PTR(lbl_8054AB20, 0x0) = lbl_8049EA58;
    U32(lbl_8054AB20, 0x4) = 0;
    U32(lbl_8054AB20, 0x8) = 0;
    {
    volatile T3* s = (volatile T3*)lbl_8042DF28;
    a = s->a;
    b = s->b;
    U32(lbl_8054AB20, 0xC) = a;
    U32(lbl_8054AB20, 0x10) = b;
    c = s->c;
    }
    U32(lbl_8054AB20, 0x14) = c;
    U32(lbl_8054AB20, 0x18) = a;
    U32(lbl_8054AB20, 0x1C) = b;
    U32(lbl_8054AB20, 0x20) = c;
    U8(lbl_8054AB20, 0x24) = 0;
    // record 1 at +0x28
    PTR(lbl_8054AB20, 0x28) = lbl_8049EA58;
    U32(lbl_8054AB20, 0x2c) = 0xc;
    U32(lbl_8054AB20, 0x30) = 6;
    {
        volatile T3* s = (volatile T3*)lbl_8049E968;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x34) = a;
        U32(lbl_8054AB20, 0x38) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x3c) = c;
    }
    {
        volatile T3* s = (volatile T3*)lbl_8049E95C;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x40) = a;
        U32(lbl_8054AB20, 0x44) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x48) = c;
    }
    U8(lbl_8054AB20, 0x4c) = 0;
    // record 2 at +0x50
    PTR(lbl_8054AB20, 0x50) = lbl_8049EA58;
    U32(lbl_8054AB20, 0x54) = 0x9;
    U32(lbl_8054AB20, 0x58) = 6;
    {
        volatile T3* s = (volatile T3*)lbl_8049E980;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x5c) = a;
        U32(lbl_8054AB20, 0x60) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x64) = c;
    }
    {
        volatile T3* s = (volatile T3*)lbl_8049E974;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x68) = a;
        U32(lbl_8054AB20, 0x6c) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x70) = c;
    }
    U8(lbl_8054AB20, 0x74) = 0;
    // record 3 at +0x78
    PTR(lbl_8054AB20, 0x78) = lbl_8049EA58;
    U32(lbl_8054AB20, 0x7c) = 0xa;
    U32(lbl_8054AB20, 0x80) = 6;
    {
        volatile T3* s = (volatile T3*)lbl_8049E998;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x84) = a;
        U32(lbl_8054AB20, 0x88) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x8c) = c;
    }
    {
        volatile T3* s = (volatile T3*)lbl_8049E98C;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x90) = a;
        U32(lbl_8054AB20, 0x94) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x98) = c;
    }
    U8(lbl_8054AB20, 0x9c) = 0;
    // record 4 at +0xa0
    PTR(lbl_8054AB20, 0xa0) = lbl_8049EA58;
    U32(lbl_8054AB20, 0xa4) = 0xd;
    U32(lbl_8054AB20, 0xa8) = 6;
    {
        volatile T3* s = (volatile T3*)lbl_8049E9B0;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0xac) = a;
        U32(lbl_8054AB20, 0xb0) = b;
        c = s->c;
        U32(lbl_8054AB20, 0xb4) = c;
    }
    {
        volatile T3* s = (volatile T3*)lbl_8049E9A4;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0xb8) = a;
        U32(lbl_8054AB20, 0xbc) = b;
        c = s->c;
        U32(lbl_8054AB20, 0xc0) = c;
    }
    U8(lbl_8054AB20, 0xc4) = 0;
    // record 5 at +0xc8
    PTR(lbl_8054AB20, 0xc8) = lbl_8049EA58;
    U32(lbl_8054AB20, 0xcc) = 0xf;
    U32(lbl_8054AB20, 0xd0) = 6;
    {
        volatile T3* s = (volatile T3*)lbl_8049E9C8;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0xd4) = a;
        U32(lbl_8054AB20, 0xd8) = b;
        c = s->c;
        U32(lbl_8054AB20, 0xdc) = c;
    }
    {
        volatile T3* s = (volatile T3*)lbl_8049E9BC;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0xe0) = a;
        U32(lbl_8054AB20, 0xe4) = b;
        c = s->c;
        U32(lbl_8054AB20, 0xe8) = c;
    }
    U8(lbl_8054AB20, 0xec) = 0;
    // record 6 at +0xf0
    PTR(lbl_8054AB20, 0xf0) = lbl_8049EA58;
    U32(lbl_8054AB20, 0xf4) = 0x10;
    U32(lbl_8054AB20, 0xf8) = 6;
    {
        volatile T3* s = (volatile T3*)lbl_8049E9E0;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0xfc) = a;
        U32(lbl_8054AB20, 0x100) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x104) = c;
    }
    {
        volatile T3* s = (volatile T3*)lbl_8049E9D4;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x108) = a;
        U32(lbl_8054AB20, 0x10c) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x110) = c;
    }
    U8(lbl_8054AB20, 0x114) = 0;
    // record 7 at +0x118
    PTR(lbl_8054AB20, 0x118) = lbl_8049EA58;
    U32(lbl_8054AB20, 0x11c) = 0x11;
    U32(lbl_8054AB20, 0x120) = 6;
    {
        volatile T3* s = (volatile T3*)lbl_8049E9F8;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x124) = a;
        U32(lbl_8054AB20, 0x128) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x12c) = c;
    }
    {
        volatile T3* s = (volatile T3*)lbl_8049E9EC;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x130) = a;
        U32(lbl_8054AB20, 0x134) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x138) = c;
    }
    U8(lbl_8054AB20, 0x13c) = 0;
    // record 8 at +0x140
    PTR(lbl_8054AB20, 0x140) = lbl_8049EA58;
    U32(lbl_8054AB20, 0x144) = 0x12;
    U32(lbl_8054AB20, 0x148) = 6;
    {
        volatile T3* s = (volatile T3*)lbl_8049EA10;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x14c) = a;
        U32(lbl_8054AB20, 0x150) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x154) = c;
    }
    {
        volatile T3* s = (volatile T3*)lbl_8049EA04;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x158) = a;
        U32(lbl_8054AB20, 0x15c) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x160) = c;
    }
    U8(lbl_8054AB20, 0x164) = 0;
    // record 9 at +0x168
    PTR(lbl_8054AB20, 0x168) = lbl_8049EA58;
    U32(lbl_8054AB20, 0x16c) = 0x13;
    U32(lbl_8054AB20, 0x170) = 6;
    {
        volatile T3* s = (volatile T3*)lbl_8049EA28;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x174) = a;
        U32(lbl_8054AB20, 0x178) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x17c) = c;
    }
    {
        volatile T3* s = (volatile T3*)lbl_8049EA1C;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x180) = a;
        U32(lbl_8054AB20, 0x184) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x188) = c;
    }
    U8(lbl_8054AB20, 0x18c) = 0;
    // record 10 at +0x190
    PTR(lbl_8054AB20, 0x190) = lbl_8049EA58;
    U32(lbl_8054AB20, 0x194) = 0x14;
    U32(lbl_8054AB20, 0x198) = 6;
    {
        volatile T3* s = (volatile T3*)lbl_8049EA40;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x19c) = a;
        U32(lbl_8054AB20, 0x1a0) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x1a4) = c;
    }
    {
        volatile T3* s = (volatile T3*)lbl_8049EA34;
        a = s->a;
        b = s->b;
        U32(lbl_8054AB20, 0x1a8) = a;
        U32(lbl_8054AB20, 0x1ac) = b;
        c = s->c;
        U32(lbl_8054AB20, 0x1b0) = c;
    }
    U8(lbl_8054AB20, 0x1b4) = 0;
    // lbl_8054ACD8: 0x1E3-byte table
    {
        char* t = lbl_8054ACD8;
        U32(t, 0x4) = 0;
        U32(t, 0x8) = 0;
        U32(t, 0xC) = 0;
        PTR(lbl_8054ACD8, 0x0) = lbl_8049CAC8;
        e = t + 0xC;
        char* end = e + 8 * 0x3A;
        while (e != end) {
            U32(e, 0x4) = 0;
            e += 8;
            U32(e, 0x0) = 0;
        }
    }
    U8(lbl_8054ACD8, 0x1E0) = 0;
    U8(lbl_8054ACD8, 0x1E1) = 0;
    U8(lbl_8054ACD8, 0x1E2) = 0;
    {
        long k = 0;
        char* r29 = lbl_8054AB20;
        char* r28 = lbl_8054AB20;
        do {
            if (U32(r29, 0x4) != 0) fn_803F0E08(lbl_8054ACD8, r28);
            r29 += 0x28;
            r28 += 0x28;
            k += 1;
        } while (k < 0xB);
    }
    if (lbl_8054EC9D == 0) {
        e = lbl_8049EA78;
        e += 0xB;
        fn_8040085C(lbl_805403B0, 0xc, 0, 0x20, e);
        PTR(lbl_805403B0, 0x0) = lbl_80499188;
        __register_global_object(lbl_805403B0, (void*)fn_803AFBFC, lbl_8054AEBC);
        lbl_8054EC9D = 1;
    }
    if (lbl_8054EB9B == 0) {
        e = lbl_8049EA78;
        e += 0xB;
        fn_8040085C(lbl_8053F40C, 0xc, 0, 0x20, e);
        PTR(lbl_8053F40C, 0x0) = lbl_80497520;
        __register_global_object(lbl_8053F40C, (void*)fn_8039C6AC, lbl_8054AEC8);
        lbl_8054EB9B = 1;
    }
    if (lbl_8054EB9C == 0) {
        e = lbl_8049EA78;
        e += 0xB;
        fn_8040085C(lbl_8053F428, 0xc, 0, 0x20, e);
        PTR(lbl_8053F428, 0x0) = lbl_8049752C;
        __register_global_object(lbl_8053F428, (void*)fn_8039C75C, lbl_8054AED4);
        lbl_8054EB9C = 1;
    }
    if (lbl_8054ED81 == 0) {
        e = lbl_8049EA78;
        e += 0xB;
        fn_8040085C(lbl_80543680, 0x18, 0, 0x20, e);
        PTR(lbl_80543680, 0x0) = lbl_8049B048;
        __register_global_object(lbl_80543680, (void*)fn_803CFDEC, lbl_8054AEE0);
        lbl_8054ED81 = 1;
    }
    if (lbl_8054EC9F == 0) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80497468;
        fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80499198;
        fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_8054AEEC);
        lbl_8054EC9F = 1;
    }
    if (lbl_8054EBAD == 0) {
        fn_804012AC(&lbl_8054EB80);
        lbl_8054EB80 = lbl_80497468;
        fn_80402030(&lbl_8054EB80);
        lbl_8054EB80 = lbl_80497780;
        fn_80402030(&lbl_8054EB80);
        __register_global_object(&lbl_8054EB80, (void*)fn_8039D1DC, lbl_8054AEF8);
        lbl_8054EBAD = 1;
    }
    if (lbl_8054EBAE == 0) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468;
        fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0;
        fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_8054AF04);
        lbl_8054EBAE = 1;
    }
    if (lbl_8054ED83 == 0) {
        fn_804012AC(&lbl_8054ED78);
        lbl_8054ED78 = lbl_80497468;
        fn_80402030(&lbl_8054ED78);
        lbl_8054ED78 = lbl_8049B058;
        fn_80402030(&lbl_8054ED78);
        __register_global_object(&lbl_8054ED78, (void*)fn_803CFD2C, lbl_8054AF10);
        lbl_8054ED83 = 1;
    }
    if (lbl_8054ED84 == 0) {
        fn_804012AC(&lbl_8054ED7C);
        lbl_8054ED7C = lbl_80497468;
        fn_80402030(&lbl_8054ED7C);
        lbl_8054ED7C = lbl_8049AFF8;
        fn_80402030(&lbl_8054ED7C);
        __register_global_object(&lbl_8054ED7C, (void*)fn_803CFCCC, lbl_8054AF1C);
        lbl_8054ED84 = 1;
    }
}
