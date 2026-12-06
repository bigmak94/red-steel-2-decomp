// Magma "Handler" class kit, packet D0763 (speed mode = default "magma" profile, no include).
// 0x804100CC-0x804107DC: static object accessors, QueryInterface-style casts, deleting destructors, a member
// flag helper, field readers, member-function-pointer calls, and the static initialiser of this TU (registrars,
// the 0x78-byte entry table and the 0x1E4-byte manager object).
#define W(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define P(p, o) (*(void**)((char*)(p) + (o)))
#define B(p, o) (*(unsigned char*)((char*)(p) + (o)))

struct Vec3 { long x, y, z; };
struct Ent28 {                                     // element of lbl_8054C108 (0x28 bytes)
    void* vptr;                                    // 0x00
    long f4;                                       // 0x04
    long f8;                                       // 0x08
    Vec3 a;                                        // 0x0C
    Vec3 b;                                        // 0x18
    unsigned char f24;                             // 0x24
};
extern Ent28 lbl_8054C108[3];                      // entry table: three 0x28-byte entries

struct Cls;
typedef long (Cls::*PMF2)(long, long);
int __ptmf_test(void*);

struct Obj18 {                                     // static object lbl_8054C0B8 (0x18 bytes)
    void* vptr;                                    // 0x00
    void* p4;                                      // 0x04 (static vtable object lbl_8054DA80)
    long w8;                                       // 0x08
    void* pC;                                      // 0x0C (registrar lbl_8054EFD0)
    unsigned char b10, b11, b12, b13, b14;         // 0x10-0x14
};
extern Obj18 lbl_8054C0B8;
extern char lbl_8054DA80;                          // small data: address only
extern char lbl_8054EFD0;                          // small data: address only
extern void* lbl_8054EFD4;                         // registrar object (vptr slot, small data)
extern char lbl_8054C0D0[0xc], lbl_8054C0DC[0xc];  // __register_global_object chain nodes
extern char lbl_8049F340[], lbl_8049F314[], lbl_8049F320[], lbl_8049CAC8[], lbl_80497EA0[], lbl_80498DE8[];
extern char lbl_8049F1B0[], lbl_8049EF38[], lbl_8049EE08[], lbl_8049F2C0[], lbl_80497538[], lbl_804974F0[];
extern char lbl_80497468[], lbl_804977C0[], lbl_80497500[];
extern Vec3 lbl_8042DF28, lbl_8049F2F0, lbl_8049F2E4, lbl_8049F308, lbl_8049F2FC;   // 12-byte constants

extern unsigned long lbl_80551428, lbl_805513C8, lbl_805513D0, lbl_80551420, lbl_80550FC0, lbl_80550FA8;
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern char lbl_8054C0E8[0x20];                    // static object (vptr at 0)
extern char lbl_8054C180[0x1e4];                   // static manager object (vptr at 0)
extern char lbl_8054C364[0xc], lbl_8054C370[0xc], lbl_8054C37C[0xc], lbl_8054C388[0xc];
extern void* lbl_8054EB88;                         // registrar object (small data)
extern void* lbl_8054EB4C;                         // registrar object (small data)
extern signed char lbl_8054EB9D, lbl_8054EB8E, lbl_8054EBAF, lbl_8054EBA0;   // init-once flags
extern unsigned char lbl_8053F444[0x1c], lbl_8053F2A0[0x1c];                 // pool singletons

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
void* fn_8041005C(void* self, short del);          // registrar destructor (0x8041005C, other packet)
void* fn_80410688(void* self, short del);
void* fn_8039C80C(void* self, long del);
void* fn_8039BDBC(void* self, long del);
void* fn_8039D30C(void* self, long del);
void* fn_8039CA24(void* self, long del);
void __register_global_object(void* obj, void* dtor, void* chain);
}

struct HPmf {                                      // handler object with two member function pointers
    void* f0;                                      // 0x00
    long f4;                                       // 0x04
    long f8;                                       // 0x08
    PMF2 pmfC;                                     // 0x0C
    PMF2 pmf18;                                    // 0x18
    unsigned char f24;                             // 0x24
};

// 0x804100CC: address of the static object lbl_8054C0B8
extern "C" void* fn_804100CC() { return &lbl_8054C0B8; }

// 0x804100D8: the same address, second copy
extern "C" void* fn_804100D8() { return &lbl_8054C0B8; }

// 0x804100E4: the class id stored in lbl_80551428
extern "C" unsigned long fn_804100E4() { return lbl_80551428; }

// 0x804100EC: QueryInterface by class id (this or 0)
extern "C" void* fn_804100EC(void* self, unsigned long id) {
    if (id == lbl_80551428) return self;
    if (id == lbl_805513C8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x8041013C: QueryInterface by class id (this or 0)
extern "C" void* fn_8041013C(void* self, unsigned long id) {
    if (id == lbl_80551428) return self;
    if (id == lbl_805513C8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x8041018C: scalar deleting destructor (four null-checked levels around the second base destructor)
extern "C" void* fn_8041018C(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    fn_803A969C(self, 0);
                }
            }
        }
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8054C0E8, self)) fn_80400E64(lbl_8054C0E8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// NONMATCHING: 89.2% logic verified block by block; the zero loop is a non-CTR loop (the original uses mtctr/bdnz with stwu, no unroll), the fifth argument of the two fn_8040085C calls is computed late, and the r3/r4/r5 register choice differs in the entry-table copies
// ---- 0x8041022C: static initialiser of this TU (object lbl_8054C0B8, registrar lbl_8054EFD4, the entry table
// lbl_8054C108, the manager lbl_8054C180 and four init-once singletons)
extern "C" void fn_8041022C() {
    lbl_8054C0B8.vptr = (void*)lbl_8049F340;
    lbl_8054C0B8.p4 = (void*)&lbl_8054DA80;
    lbl_8054C0B8.w8 = 0;
    lbl_8054C0B8.pC = (void*)&lbl_8054EFD0;
    lbl_8054C0B8.b10 = 1; lbl_8054C0B8.b11 = 0; lbl_8054C0B8.b12 = 0; lbl_8054C0B8.b13 = 0; lbl_8054C0B8.b14 = 0;
    fn_804012AC(&lbl_8054EFD4);
    lbl_8054EFD4 = (void*)lbl_80497EA0; fn_80402030(&lbl_8054EFD4);
    lbl_8054EFD4 = (void*)lbl_80498DE8; fn_80402030(&lbl_8054EFD4);
    lbl_8054EFD4 = (void*)lbl_8049F1B0; fn_80402030(&lbl_8054EFD4);
    lbl_8054EFD4 = (void*)lbl_8049EF38; fn_80402030(&lbl_8054EFD4);
    lbl_8054EFD4 = (void*)lbl_8049EE08; fn_80402030(&lbl_8054EFD4);
    lbl_8054EFD4 = (void*)lbl_8049F2C0; fn_80402030(&lbl_8054EFD4);
    __register_global_object(&lbl_8054EFD4, (void*)fn_8041005C, lbl_8054C0D0);

    fn_8040085C(lbl_8054C0E8, 0x38, 1, 0, 0);
    *(void**)lbl_8054C0E8 = (void*)lbl_8049F314;
    __register_global_object(lbl_8054C0E8, (void*)fn_80410688, lbl_8054C0DC);

    Ent28* e = &lbl_8054C108[0];
    e->vptr = (void*)lbl_8049F320;
    void* vp = e->vptr;
    e->f4 = 0;
    e->f8 = 0;
    { const unsigned long* s = (const unsigned long*)&lbl_8042DF28; unsigned long* d = (unsigned long*)((char*)e + 0xc); d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d = (unsigned long*)((char*)e + 0x18); d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
    e->f24 = 0;
    e[1].vptr = vp;
    e[1].f4 = 0x35;
    e[1].f8 = 6;
    { const unsigned long* s = (const unsigned long*)&lbl_8049F2F0; unsigned long* d = (unsigned long*)((char*)e + 0x34); d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
    { const unsigned long* s = (const unsigned long*)&lbl_8049F2E4; unsigned long* d = (unsigned long*)((char*)e + 0x40); d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
    e[1].f24 = 0;
    e[2].vptr = vp;
    e[2].f4 = 0x36;
    e[2].f8 = 6;
    { const unsigned long* s = (const unsigned long*)&lbl_8049F308; unsigned long* d = (unsigned long*)((char*)e + 0x5c); d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
    { const unsigned long* s = (const unsigned long*)&lbl_8049F2FC; unsigned long* d = (unsigned long*)((char*)e + 0x68); d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
    e[2].f24 = 0;

    char* m = lbl_8054C180;
    *(long*)(m + 4) = 0;
    *(long*)(m + 8) = 0;
    *(long*)(m + 0xc) = 0;
    *(void**)m = (void*)lbl_8049CAC8;
    {
        unsigned long* p = (unsigned long*)(m + 0xc);
        unsigned long n = 0x3a;
        do {
            p[1] = 0;
            p += 2;
            p[0] = 0;
        } while (--n);
    }
    lbl_8054C180[0x1e0] = 0;
    lbl_8054C180[0x1e1] = 0;
    lbl_8054C180[0x1e2] = 0;

    {
        unsigned long i = 0;
        Ent28* p = &lbl_8054C108[0];
        Ent28* q = &lbl_8054C108[0];
        for (; i < 3; i++) {
            if (p->f4 != 0) fn_803F0E08(m, q);
            p++;
            q++;
        }
    }

    if (!lbl_8054EB9D) {
        char* s = (char*)lbl_8049F340 + 0xe;
        fn_8040085C(lbl_8053F444, 0xc, 0, 0x20, s);
        *(void**)lbl_8053F444 = (void*)lbl_80497538;
        __register_global_object(lbl_8053F444, (void*)fn_8039C80C, lbl_8054C364);
        lbl_8054EB9D = 1;
    }
    if (!lbl_8054EB8E) {
        char* s = (char*)lbl_8049F340 + 0xe;
        fn_8040085C(lbl_8053F2A0, 0xc, 0, 0x20, s);
        *(void**)lbl_8053F2A0 = (void*)lbl_804974F0;
        __register_global_object(lbl_8053F2A0, (void*)fn_8039BDBC, lbl_8054C370);
        lbl_8054EB8E = 1;
    }
    if (!lbl_8054EBAF) {
        fn_804012AC(&lbl_8054EB88);
        lbl_8054EB88 = (void*)lbl_80497468; fn_80402030(&lbl_8054EB88);
        lbl_8054EB88 = (void*)lbl_804977C0; fn_80402030(&lbl_8054EB88);
        __register_global_object(&lbl_8054EB88, (void*)fn_8039D30C, lbl_8054C37C);
        lbl_8054EBAF = 1;
    }
    if (!lbl_8054EBA0) {
        fn_804012AC(&lbl_8054EB4C);
        lbl_8054EB4C = (void*)lbl_80497468; fn_80402030(&lbl_8054EB4C);
        lbl_8054EB4C = (void*)lbl_80497500; fn_80402030(&lbl_8054EB4C);
        __register_global_object(&lbl_8054EB4C, (void*)fn_8039CA24, lbl_8054C388);
        lbl_8054EBA0 = 1;
    }
}

// 0x80410688: scalar deleting destructor (base destructor of fn_804008CC, then the delete hook)
extern "C" void* fn_80410688(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x804106F4: the pointer at +4
extern "C" void* fn_804106F4(void* self) { return P(self, 4); }

// NONMATCHING: 99.6% flag masks scheduled differently (same shape as fn_8040C380)
// 0x804106FC: flags word: field +8 | 0x8 if the ptmf at +0xc is set | 0x10 if the ptmf at +0x18 is set
extern "C" unsigned long fn_804106FC(void* self) {
    unsigned long r31 = __ptmf_test((char*)self + 0x18) ? 0x10 : 0;
    unsigned long r0 = __ptmf_test((char*)self + 0xc) ? 0x8 : 0;
    return W(self, 8) | (r0 | r31);
}

// 0x80410768: a byte field at +0x24
extern "C" unsigned char fn_80410768(void* self) { return B(self, 0x24); }

// 0x80410770: call of the member function pointer at self+0xc with (b, c); this = arg1
// NONMATCHING: 99.6% the original calls the helper fn_802A61B4 (pmf in r12), not the member-pointer call emitted here
extern "C" void fn_80410770(Cls* obj, HPmf* self, long b, long c) {
    (obj->*self->pmfC)(b, c);
}

// 0x804107A4: call of the member function pointer at self+0x18 with (b, c); this = arg2
extern "C" long fn_804107A4(HPmf* self, Cls* obj, long b, long c) {
    return (obj->*self->pmf18)(b, c);
}
