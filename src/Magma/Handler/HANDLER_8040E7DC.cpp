// Magma handler TU 0x8040E7DC (packet D0760, speed mode = default "magma" profile).
// Ref-counted objects: count at +4, vtable slot 0 (+8) = release/delete, slot 8 (+0x28) returns a pointer,
// slot 12 (+0x38) is called with a hidden result pointer (r3 = out, r4 = this, r5 = argument).

struct VObj {
    virtual void v0(long del);
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    long count;
};

// key struct passed to slot 12: {ref, id, n, flag}
struct MgmKey { VObj* ref; long id; long n; unsigned char flag; };

struct MgmPair { short a; short b; };          // two shorts (lbl_8054EE74 default)
struct MgmDst { char pad[0x2c]; float f2c; float f30; };
struct MgmTrip { long a, b, c; };              // 12-byte constant tables
struct MgmReg { void* vptr; void* p4; long n8; void* pC; unsigned char b10, b11, b12, b13, b14; };

typedef void (*MgmCall3)(void*, void*, void*);

#define REF_ADDREF(p) if (p) (p)->count = (p)->count + 1;
#define REF_RELEASE(p) if (p) { if ((p)->count <= 1) { if (p) (p)->v0(1); } else (p)->count = (p)->count - 1; }
#define PUT_PTR(base, off, val) (*(void**)((char*)(base) + (off)) = (void*)(val))
#define PUT_LONG(base, off, val) (*(long*)((char*)(base) + (off)) = (long)(val))
#define PUT_BYTE(base, off, val) (*(unsigned char*)((char*)(base) + (off)) = (unsigned char)(val))

extern "C" {
void* fn_8040EBE8(void* self);
void* fn_8040F27C(void* self, short del);
void* fn_8040F2E8(void* self, short del);
void* fn_803A9A84(void* self, void* arg);
void fn_803F3404(void* out, long id, void* key);
void fn_803F0E08(void* a, void* b);
void fn_803A969C(void* self, long del);
long fn_80400FC8(void* map, void* key);
void fn_80400E64(void* map, void* key);
void fn_804008CC(void* self, long del);
void fn_804012AC(void* self);
void fn_804012E8(void* self, long del);
void fn_80402030(void* self);
void fn_802A5A10(void* p);
void fn_8040085C(void* obj, long size, long count, long ctor, void* dtor);
void fn_803AFBFC();
void fn_803AFB3C();
void fn_803CFCCC();
void fn_8039CA24();
void __register_global_object(void* obj, void* dtor, void* chain);
int __ptmf_test(void* pm);
}

extern void (*lbl_8054DA1C)(void*);            // Magma delete hook
extern long lbl_80551290;                      // default int (0x80000000)
extern void* lbl_80551178;                     // pointer value
extern float lbl_80551410[2];                  // { 1.0, FLT_EPSILON (+4), 0.0 (+8) }
extern double lbl_80551408;                    // 2^52 + 2^31 (int->float magic)
extern MgmPair lbl_8054EE74;                   // default pair
extern char lbl_8054EE20[8];                   // key object of fn_803F3404
extern unsigned long lbl_805513F8, lbl_805513A8, lbl_805513D0, lbl_80551420, lbl_80550FC0, lbl_80550FA8;
extern char lbl_8054BB88[0x20];
extern MgmReg lbl_8054BB58;
extern char lbl_8049F100[], lbl_8049F1B0[], lbl_8049EF38[], lbl_8049EB28[], lbl_8049F070[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8054BB70[], lbl_8054BB7C[], lbl_8049F0D0[];
extern char lbl_8049CAC8[], lbl_8049F0C4[], lbl_80499188[], lbl_8054BE04[], lbl_8054BE10[];
extern char lbl_8054BE1C[], lbl_8054BE28[], lbl_8054BE34[], lbl_80497468[], lbl_80499198[];
extern char lbl_8049AFF8[], lbl_80497500[], lbl_8049F0E0[], lbl_8054BBA8[0x78], lbl_8054BC20[0x1e4];
extern char lbl_805403B0[0x1c], lbl_80543720[0x20];
extern void* lbl_8054EB4C, *lbl_8054EC98, *lbl_8054ED7C, *lbl_8054EFB4;
extern char lbl_8054EFB0, lbl_8054DA70;
extern MgmTrip lbl_8042DF28, lbl_8049F0A0, lbl_8049F094, lbl_8049F0B8, lbl_8049F0AC;
extern signed char lbl_8054EC9D, lbl_8054EFB8, lbl_8054EC9F, lbl_8054ED84, lbl_8054EBA0;

// 0x8040E7DC: two keyed lookups (id 0x4a) through a virtual call; stores two derived floats into self
// NONMATCHING: 97.5% stack slot placement, the vtable slot load and the dropped test of the keys' stack addresses
// (never null); logic verified
extern "C" void fn_8040E7DC(void* self, VObj* arg) {
    MgmPair* p = (MgmPair*)arg->v8();
    if (!p) p = &lbl_8054EE74;
    short s31 = p->a;
    short s30 = p->b;
    VObj* r29 = (VObj*)fn_8040EBE8(self);

    VObj* r14;
    VObj* t1;
    fn_803F3404(&t1, 0x4a, lbl_8054EE20);
    MgmKey k1;
    k1.ref = t1;
    REF_ADDREF(k1.ref);
    REF_RELEASE(t1);
    k1.id = 0x4a;
    k1.n = 4;
    k1.flag = 0;
    (*(MgmCall3*)((char*)*(void**)r29 + 0x38))(&r14, r29, &k1);
    long* q1 = (long*)r14->v8();
    long var1;
    if (q1 == 0) var1 = lbl_80551290; else var1 = *q1;
    float f31 = (float)var1;
    REF_RELEASE(r14);
    if (&k1) { REF_RELEASE(k1.ref); }

    VObj* t2;
    fn_803F3404(&t2, 0x4a, lbl_8054EE20);
    MgmKey k2;
    k2.ref = t2;
    REF_ADDREF(k2.ref);
    REF_RELEASE(t2);
    k2.id = 0x4a;
    k2.n = 5;
    k2.flag = 0;
    VObj* r10;
    (*(MgmCall3*)((char*)*(void**)r29 + 0x38))(&r10, r29, &k2);
    long* q2 = (long*)r10->v8();
    long var2;
    if (q2 == 0) var2 = lbl_80551290; else var2 = *q2;
    float f30 = (float)var2;
    REF_RELEASE(r10);
    if (&k2) { REF_RELEASE(k2.ref); }

    MgmDst* d = (MgmDst*)self;
    int in31 = 0;
    if (f31 < lbl_80551410[1]) { if (f31 > -lbl_80551410[1]) in31 = 1; }
    float v31;
    if (in31) v31 = lbl_80551410[2];
    else v31 = (float)s31 / f31;
    d->f2c = v31;
    int in30 = 0;
    if (f30 < lbl_80551410[1]) { if (f30 > -lbl_80551410[1]) in30 = 1; }
    float v30;
    if (in30) v30 = lbl_80551410[2];
    else v30 = (float)s30 / f30;
    d->f30 = v30;
}

// 0x8040EBE8: tail call fn_803A9A84(self, lbl_80551178)
extern "C" void* fn_8040EBE8(void* self) {
    return fn_803A9A84(self, lbl_80551178);
}

// 0x8040EBF0: scalar deleting destructor (base fn_803A969C, then a keyed erase or the delete hook)
extern "C" void* fn_8040EBF0(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) fn_803A969C(self, 0); } }
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8054BB88, self)) fn_80400E64(lbl_8054BB88, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x8040EC90: destructor of the registrar object (six nested null checks around fn_804012E8)
extern "C" void* fn_8040EC90(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) { if (self) { if (self) fn_804012E8(self, 0); } } } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8040ED00 / 0x8040ED0C: address of the static registry object
extern "C" void* fn_8040ED00() { return &lbl_8054BB58; }
extern "C" void* fn_8040ED0C() { return &lbl_8054BB58; }

// 0x8040ED18: global value
extern "C" unsigned long fn_8040ED18() { return lbl_805513F8; }

// 0x8040ED20 / 0x8040ED70: QueryInterface by class id (self or 0)
extern "C" void* fn_8040ED20(void* self, unsigned long id) {
    if (id == lbl_805513F8) return self;
    if (id == lbl_805513A8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_8040ED70(void* self, unsigned long id) {
    if (id == lbl_805513F8) return self;
    if (id == lbl_805513A8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x8040EDC0: static initialiser of the TU (registry objects, tables, registrations, guarded registrars)
// NONMATCHING: 88.9% register allocation of the 12-byte table copies, lis/store order of the BBA8 table and the zero
// loop instruction form (original bdnz); logic verified
extern "C" void fn_8040EDC0() {
    lbl_8054BB58.vptr = lbl_8049F100;
    lbl_8054BB58.p4 = &lbl_8054DA70;
    lbl_8054BB58.n8 = 0;
    lbl_8054BB58.pC = &lbl_8054EFB0;
    lbl_8054BB58.b10 = 1;
    lbl_8054BB58.b11 = 0;
    lbl_8054BB58.b12 = 0;
    lbl_8054BB58.b13 = 0;
    lbl_8054BB58.b14 = 0;

    fn_804012AC(&lbl_8054EFB4);
    lbl_8054EFB4 = lbl_80497EA0; fn_80402030(&lbl_8054EFB4);
    lbl_8054EFB4 = lbl_80498DE8; fn_80402030(&lbl_8054EFB4);
    lbl_8054EFB4 = lbl_8049F1B0; fn_80402030(&lbl_8054EFB4);
    lbl_8054EFB4 = lbl_8049EF38; fn_80402030(&lbl_8054EFB4);
    lbl_8054EFB4 = lbl_8049EB28; fn_80402030(&lbl_8054EFB4);
    lbl_8054EFB4 = lbl_8049F070; fn_80402030(&lbl_8054EFB4);
    __register_global_object(&lbl_8054EFB4, (void*)fn_8040EC90, lbl_8054BB70);

    fn_8040085C(lbl_8054BB88, 0x34, 1, 0, 0);
    PUT_PTR(lbl_8054BB88, 0, lbl_8049F0D0);
    __register_global_object(lbl_8054BB88, (void*)fn_8040F2E8, lbl_8054BB7C);

    PUT_PTR(lbl_8054BBA8, 0, lbl_8049F0E0);
    PUT_LONG(lbl_8054BBA8, 4, 0);
    PUT_LONG(lbl_8054BBA8, 8, 0);
    {
        long* src = (long*)&lbl_8042DF28;
        long c0 = src[0], c1 = src[1], c2 = src[2];
        PUT_LONG(lbl_8054BBA8, 0xc, c0); PUT_LONG(lbl_8054BBA8, 0x10, c1); PUT_LONG(lbl_8054BBA8, 0x14, c2);
        PUT_LONG(lbl_8054BBA8, 0x18, c0); PUT_LONG(lbl_8054BBA8, 0x1c, c1); PUT_LONG(lbl_8054BBA8, 0x20, c2);
    }
    PUT_BYTE(lbl_8054BBA8, 0x24, 0);
    PUT_PTR(lbl_8054BBA8, 0x28, lbl_8049F0E0);
    PUT_LONG(lbl_8054BBA8, 0x2c, 0x22);
    PUT_LONG(lbl_8054BBA8, 0x30, 6);
    {
        MgmTrip* s0 = (MgmTrip*)&lbl_8049F0A0;
        *(MgmTrip*)(lbl_8054BBA8 + 0x34) = *s0;
        MgmTrip* s1 = (MgmTrip*)&lbl_8049F094;
        *(MgmTrip*)(lbl_8054BBA8 + 0x40) = *s1;
    }
    PUT_BYTE(lbl_8054BBA8, 0x4c, 0);
    PUT_PTR(lbl_8054BBA8, 0x50, lbl_8049F0E0);
    PUT_LONG(lbl_8054BBA8, 0x54, 0x21);
    PUT_LONG(lbl_8054BBA8, 0x58, 6);
    {
        MgmTrip* s2 = (MgmTrip*)&lbl_8049F0B8;
        *(MgmTrip*)(lbl_8054BBA8 + 0x5c) = *s2;
        MgmTrip* s3 = (MgmTrip*)&lbl_8049F0AC;
        *(MgmTrip*)(lbl_8054BBA8 + 0x68) = *s3;
    }
    PUT_BYTE(lbl_8054BBA8, 0x74, 0);

    PUT_LONG(lbl_8054BC20, 4, 0);
    PUT_LONG(lbl_8054BC20, 8, 0);
    PUT_LONG(lbl_8054BC20, 0xc, 0);
    PUT_PTR(lbl_8054BC20, 0, lbl_8049CAC8);
    {
        unsigned long* p = (unsigned long*)(lbl_8054BC20 + 0xc);
        unsigned long n = 0x3a;
        do {
            p[1] = 0;
            p += 2;
            p[0] = 0;
        } while (--n);
    }
    PUT_BYTE(lbl_8054BC20, 0x1e0, 0);
    PUT_BYTE(lbl_8054BC20, 0x1e1, 0);
    PUT_BYTE(lbl_8054BC20, 0x1e2, 0);
    {
        char* e = lbl_8054BBA8;
        char* g = lbl_8054BBA8;
        for (unsigned long i = 0; i < 3; i++) {
            if (*(long*)(e + 4)) fn_803F0E08(lbl_8054BC20, g);
            e += 0x28;
            g += 0x28;
        }
    }

    if (lbl_8054EC9D == 0) {
        fn_8040085C(lbl_805403B0, 0xc, 0, 0x20, lbl_8049F100 + 0xb);
        PUT_PTR(lbl_805403B0, 0, lbl_80499188);
        __register_global_object(lbl_805403B0, (void*)fn_803AFBFC, lbl_8054BE04);
        lbl_8054EC9D = 1;
    }
    if (lbl_8054EFB8 == 0) {
        fn_8040085C(lbl_80543720, 0x10, 0, 0x20, lbl_8049F100 + 0xb);
        PUT_PTR(lbl_80543720, 0, lbl_8049F0C4);
        __register_global_object(lbl_80543720, (void*)fn_8040F27C, lbl_8054BE10);
        lbl_8054EFB8 = 1;
    }
    if (lbl_8054EC9F == 0) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80497468; fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80499198; fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_8054BE1C);
        lbl_8054EC9F = 1;
    }
    if (lbl_8054ED84 == 0) {
        fn_804012AC(&lbl_8054ED7C);
        lbl_8054ED7C = lbl_80497468; fn_80402030(&lbl_8054ED7C);
        lbl_8054ED7C = lbl_8049AFF8; fn_80402030(&lbl_8054ED7C);
        __register_global_object(&lbl_8054ED7C, (void*)fn_803CFCCC, lbl_8054BE28);
        lbl_8054ED84 = 1;
    }
    if (lbl_8054EBA0 == 0) {
        fn_804012AC(&lbl_8054EB4C);
        lbl_8054EB4C = lbl_80497468; fn_80402030(&lbl_8054EB4C);
        lbl_8054EB4C = lbl_80497500; fn_80402030(&lbl_8054EB4C);
        __register_global_object(&lbl_8054EB4C, (void*)fn_8039CA24, lbl_8054BE34);
        lbl_8054EBA0 = 1;
    }
}

// 0x8040F27C / 0x8040F2E8: scalar deleting destructor (base fn_804008CC, then delete hook)
extern "C" void* fn_8040F27C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
extern "C" void* fn_8040F2E8(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8040F354: self->field4
extern "C" void* fn_8040F354(void* self) { return *(void**)((char*)self + 4); }

// 0x8040F35C: two member-pointer tests (self+0x18 -> bit 0x10, self+0xc -> bit 0x8) OR'd with self->w8
extern "C" unsigned long fn_8040F35C(char* self) {
    unsigned long m1 = __ptmf_test(self + 0x18) ? 0x10 : 0;
    unsigned long m2 = __ptmf_test(self + 0xc) ? 0x8 : 0;
    return *(unsigned long*)(self + 8) | (m2 | m1);
}

// 0x8040F3C8: unsigned byte field 0x24
extern "C" unsigned char fn_8040F3C8(void* self) { return *(unsigned char*)((char*)self + 0x24); }

// 0x8040F3D0: member-pointer call of the ptmf stored at +0xC of arg1, this = arg2, one arg (arg3).
// The member function returns a 12-byte struct: r3 (the hidden result pointer) is passed through.
// The helper __ptmf_scall4 takes this from r4, so the struct return pointer really is r3.
struct Cls4;
typedef MgmTrip (Cls4::*PmfV4)(void*);
struct HolderV4 { char pad[0xc]; PmfV4 pmf; };
extern "C" MgmTrip fn_8040F3D0(HolderV4* holder, Cls4* obj, void* b) {
    return (obj->*holder->pmf)(b);
}

// 0x8040F404: member-pointer call of the ptmf stored at +0x18 of arg1, this = arg2, args (arg3, arg4)
struct Cls5;
typedef void* (Cls5::*PmfV5)(void*, void*);
struct HolderV5 { char pad[0x18]; PmfV5 pmf; };
extern "C" void* fn_8040F404(HolderV5* holder, Cls5* obj, void* b, void* c) {
    return (obj->*holder->pmf)(b, c);
}
