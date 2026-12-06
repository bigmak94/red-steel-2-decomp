// Magma widget packet D0660 (WIDGET_803C7090.cpp): widget class kit (class-id getters, QueryInterface-style casts,
// scalar deleting destructor, pointer-to-member callbacks), a static initialiser (fn_803C71B4) and small accessors.
// Speed mode = the default "magma" profile (no include).

struct MgmTarget;                                   // incomplete class: its pointer-to-member is 12 bytes
typedef void (MgmTarget::*MgmPmf)(long, long);
#define MGM_PMF(p, off) (*(MgmPmf*)((char*)(p) + (off)))

// any Magma object whose slot 8 is used (fn_803C7090)
struct MgmProbe {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3();
    virtual void* v4(); virtual void* v5(); virtual void* v6(); virtual void* v7();
    virtual void* v8();
};

// the object stored at MgmWidget::m8: slots 0 and 3 are used
struct MgmIface {
    virtual void* v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(long);
};

struct Bits8 { unsigned char top : 1; unsigned char rest : 7; };          // first field = MSB
struct Bits38 { unsigned char hi : 3; unsigned char f : 1; unsigned char lo : 4; };

// widget: vtable lbl_8049A790 (slots 0..19 declared, only some used)
struct MgmWidget {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(void*);
    void* m4;                                       // 0x04
    void* m8;                                       // 0x08 (MgmIface object, rect source)
    unsigned long w0c;                              // 0x0c (pmf A starts here, see MGM_PMF)
    Bits8 b10;                                      // 0x10 (flag bit 0x80 set by the constructor)
    unsigned char raw11[0x24 - 0x11];
    unsigned char b24;                              // 0x24
    unsigned char raw25[0x38 - 0x25];
    Bits38 b38;                                     // 0x38 (flag bit 0x10)
    short s3a, s3c, s3e;                            // 0x3a 0x3c 0x3e
};

// static class descriptor (0x15 bytes)
struct ClassDesc {
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

// one row of the 9-entry table lbl_80541E98 (0x28 bytes each)
struct Blk28 {
    void* p0; unsigned long w4; unsigned long w8; unsigned long a[6];
    unsigned char b24;
};

extern unsigned char lbl_8055128C;                  // default flag (small data)
extern unsigned long lbl_805510C0, lbl_80551050, lbl_805510E0, lbl_80550FC0, lbl_80550FA8;
extern void (*lbl_8054DA1C)(void*);                 // operator delete hook of Magma (called through a pointer)
extern char lbl_8049A790[];                         // vtable of MgmWidget
extern void* lbl_805513C8;                          // query ids (small data words)
extern void* lbl_805513F8;
extern ClassDesc lbl_80541E48;                      // class descriptor of MgmWidget (static)

extern "C" {
void fn_803C5BD0(void* self, long a, long b);
void fn_804008CC(void* self, long del);             // base-class destructor
void fn_803A969C(void* self, long del);             // base-class destructor of the widget
void fn_8040085C(void* obj, long size, long n, long align, void* ctor);
long fn_8040132C(void* obj, void* id);
void fn_804012AC(void* p);                          // registrar base constructor
void fn_80402030(void* p);                          // registrar registration step
void fn_803F0E08(void* table, void* row);
void* __register_global_object(void* obj, void* dtor, void* chain);
}

// ---- 0x803C7090: sets the 0x10 bit of the flags from a virtual query, clears three shorts, base init
extern "C" void fn_803C7090(MgmWidget* self, MgmProbe* o) {
    unsigned char* p = (unsigned char*)o->v8();
    unsigned char b = !p ? lbl_8055128C : *p;
    self->b38.f = b;
    self->s3a = -1;
    self->s3c = -1;
    self->s3e = -1;
    fn_803C5BD0(self, 0, 1);
}

// 0x803C710C / 0x803C7118: address of the class descriptor
extern "C" void* fn_803C7A38(void* self, short del);
extern "C" void* fn_803C710C() { return &lbl_80541E48; }
extern "C" void* fn_803C7118() { return &lbl_80541E48; }

// 0x803C7124: class id of the parent class
extern "C" unsigned long fn_803C7124() { return lbl_805510C0; }

// 0x803C712C: QueryInterface by class id (this or 0)
extern "C" void* fn_803C712C(void* self, unsigned long id) {
    if (id == lbl_805510C0) return self;
    if (id == lbl_80551050) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803C7170: the same QueryInterface chain (second copy)
extern "C" void* fn_803C7170(void* self, unsigned long id) {
    if (id == lbl_805510C0) return self;
    if (id == lbl_80551050) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// NONMATCHING: 80.3% zero loop is unrolled by the compiler (original keeps a bdnz loop with stw/stwu); the
// table and guarded registrations match in logic, the rest is register allocation
// ---- 0x803C71B4: static initialiser of the widget TU (class descriptors, registrar objects, tables)
// The 9-row table lbl_80541E98 and the 0x1E3-byte object lbl_80542000 are filled, then the guarded
// registrations run once each (the guard bytes are the lbl_8054EB.. flags).
extern char lbl_8049A698[], lbl_8049A678[], lbl_8049A838[], lbl_80499A88[], lbl_8049A588[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049CAC8[];
extern char lbl_8049A66C[];
extern char lbl_8054D908, lbl_8054ED20;             // small data addresses
extern void* lbl_8054ED24;                          // registrar object (vptr only)
extern char lbl_80541E60[16], lbl_80541E6C[16];     // registration chains
extern void* lbl_80541E78[16];                      // 0x40-byte object
extern Blk28 lbl_80541E98[9];
extern char lbl_80542000[0x1e3];
extern unsigned long lbl_8042DF28[3];
extern unsigned long lbl_8049A5B8[3], lbl_8049A5AC[3], lbl_8049A5D0[3], lbl_8049A5C4[3], lbl_8049A5E8[3];
extern unsigned long lbl_8049A5DC[3], lbl_8049A600[3], lbl_8049A5F4[3], lbl_8049A618[3], lbl_8049A60C[3];
extern unsigned long lbl_8049A630[3], lbl_8049A624[3], lbl_8049A648[3], lbl_8049A63C[3], lbl_8049A660[3];
extern unsigned long lbl_8049A654[3];
extern char lbl_80497468[], lbl_804977A0[], lbl_80497670[], lbl_80497640[], lbl_80499168[], lbl_804974D0[];
extern char lbl_8049752C[], lbl_80497660[], lbl_80497630[], lbl_80499158[], lbl_804974C0[];
extern char lbl_805421E4[16], lbl_805421F0[16], lbl_805421FC[16], lbl_80542208[16], lbl_80542214[16];
extern char lbl_80542220[16], lbl_8054222C[16], lbl_80542238[16], lbl_80542244[16], lbl_80542250[16];
extern void* lbl_8053F428[3];
extern void* lbl_8053F364[3];
extern void* lbl_8053F348[3];
extern void* lbl_80540388[3];
extern void* lbl_8053F284[5];
extern void *lbl_8054EB84, *lbl_8054EB68, *lbl_8054EB64, *lbl_8054EC94, *lbl_8054EB48;
extern signed char lbl_8054EB9C, lbl_8054EB95, lbl_8054EB94, lbl_8054EC9C, lbl_8054EB8D;
extern signed char lbl_8054EBAE, lbl_8054EBA7, lbl_8054EBA6, lbl_8054EC9E, lbl_8054EB9F;
extern "C" {
void fn_803C4BE8(void*, short);
void fn_803F0E08(void* table, void* row);
void fn_8039C75C(void*, short);
void fn_8039C28C(void*, short);
void fn_8039C1DC(void*, short);
void fn_803AFC68(void*, short);
void fn_8039BD0C(void*, short);
void fn_8039D274(void*, short);
void fn_8039CE4C(void*, short);
void fn_8039CDB4(void*, short);
void fn_803AFB9C(void*, short);
void fn_8039C98C(void*, short);
}

static inline void Put3(unsigned long* d, const unsigned long* s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
}

extern "C" void fn_803C71B4() {
    // class descriptor
    lbl_80541E48.name = lbl_8049A698 + 0x73;
    lbl_80541E48.idptr = &lbl_8054D908;
    lbl_80541E48.p8 = 0;
    lbl_80541E48.pC = &lbl_8054ED20;
    lbl_80541E48.b10 = 1; lbl_80541E48.b11 = 0; lbl_80541E48.b12 = 0; lbl_80541E48.b13 = 0; lbl_80541E48.b14 = 0;

    // registrar object with six levels
    fn_804012AC(&lbl_8054ED24);
    lbl_8054ED24 = lbl_80497EA0; fn_80402030(&lbl_8054ED24);
    lbl_8054ED24 = lbl_80498DE8; fn_80402030(&lbl_8054ED24);
    lbl_8054ED24 = lbl_8049A838; fn_80402030(&lbl_8054ED24);
    lbl_8054ED24 = lbl_80499A88; fn_80402030(&lbl_8054ED24);
    lbl_8054ED24 = lbl_8049A588; fn_80402030(&lbl_8054ED24);
    __register_global_object(&lbl_8054ED24, (void*)fn_803C4BE8, lbl_80541E60);

    fn_8040085C(lbl_80541E78, 0x40, 1, 0, 0);
    lbl_80541E78[0] = lbl_8049A66C;
    __register_global_object(lbl_80541E78, (void*)fn_803C7A38, lbl_80541E6C);

    // 9 rows of 0x28 bytes: p0 = lbl_8049A678, words, then two triples copied from the lbl_ tables
    Blk28* t = lbl_80541E98;
    const unsigned long* s;
    t[0].p0 = lbl_8049A678;
    t[0].w4 = 0;
    t[0].w8 = 0;
    s = lbl_8042DF28; t[0].a[0] = s[0]; t[0].a[1] = s[1]; t[0].a[2] = s[2];
    s = lbl_8042DF28; t[0].a[3] = s[0]; t[0].a[4] = s[1]; t[0].a[5] = s[2];
    t[0].b24 = 0;

    t[1].p0 = lbl_8049A678;
    t[1].w4 = 0x15;
    t[1].w8 = 2;
    s = lbl_8049A5B8; t[1].a[0] = s[0]; t[1].a[1] = s[1]; t[1].a[2] = s[2];
    s = lbl_8049A5AC; t[1].a[3] = s[0]; t[1].a[4] = s[1]; t[1].a[5] = s[2];
    t[1].b24 = 0;

    t[2].p0 = lbl_8049A678;
    t[2].w4 = 0x16;
    t[2].w8 = 0;
    s = lbl_8049A5D0; t[2].a[0] = s[0]; t[2].a[1] = s[1]; t[2].a[2] = s[2];
    s = lbl_8049A5C4; t[2].a[3] = s[0]; t[2].a[4] = s[1]; t[2].a[5] = s[2];
    t[2].b24 = 0;

    t[3].p0 = lbl_8049A678;
    t[3].w4 = 0x31;
    t[3].w8 = 2;
    s = lbl_8049A5E8; t[3].a[0] = s[0]; t[3].a[1] = s[1]; t[3].a[2] = s[2];
    s = lbl_8049A5DC; t[3].a[3] = s[0]; t[3].a[4] = s[1]; t[3].a[5] = s[2];
    t[3].b24 = 0;

    t[4].p0 = lbl_8049A678;
    t[4].w4 = 0x30;
    t[4].w8 = 2;
    s = lbl_8049A600; t[4].a[0] = s[0]; t[4].a[1] = s[1]; t[4].a[2] = s[2];
    s = lbl_8049A5F4; t[4].a[3] = s[0]; t[4].a[4] = s[1]; t[4].a[5] = s[2];
    t[4].b24 = 0;

    t[5].p0 = lbl_8049A678;
    t[5].w4 = 0x2c;
    t[5].w8 = 0;
    s = lbl_8049A618; t[5].a[0] = s[0]; t[5].a[1] = s[1]; t[5].a[2] = s[2];
    s = lbl_8049A60C; t[5].a[3] = s[0]; t[5].a[4] = s[1]; t[5].a[5] = s[2];
    t[5].b24 = 0;

    t[6].p0 = lbl_8049A678;
    t[6].w4 = 0x2d;
    t[6].w8 = 0;
    s = lbl_8049A630; t[6].a[0] = s[0]; t[6].a[1] = s[1]; t[6].a[2] = s[2];
    s = lbl_8049A624; t[6].a[3] = s[0]; t[6].a[4] = s[1]; t[6].a[5] = s[2];
    t[6].b24 = 0;

    t[7].p0 = lbl_8049A678;
    t[7].w4 = 0x2e;
    t[7].w8 = 0;
    s = lbl_8049A648; t[7].a[0] = s[0]; t[7].a[1] = s[1]; t[7].a[2] = s[2];
    s = lbl_8049A63C; t[7].a[3] = s[0]; t[7].a[4] = s[1]; t[7].a[5] = s[2];
    t[7].b24 = 0;

    t[8].p0 = lbl_8049A678;
    t[8].w4 = 0x2f;
    t[8].w8 = 0;
    s = lbl_8049A660; t[8].a[0] = s[0]; t[8].a[1] = s[1]; t[8].a[2] = s[2];
    s = lbl_8049A654; t[8].a[3] = s[0]; t[8].a[4] = s[1]; t[8].a[5] = s[2];
    t[8].b24 = 0;

    // object lbl_80542000: vptr, three words, zeroed words 0x10..0x1e0, three flag bytes
    *(unsigned long*)(lbl_80542000 + 4) = 0;
    *(unsigned long*)(lbl_80542000 + 8) = 0;
    *(unsigned long*)(lbl_80542000 + 12) = 0;
    *(void**)lbl_80542000 = lbl_8049CAC8;
    unsigned long* q = (unsigned long*)(lbl_80542000 + 0xc);
    long n = 0x3a;
    do {
        q[1] = 0;
        *(q += 2) = 0;
    } while (--n != 0);
    lbl_80542000[0x1e0] = 0;
    lbl_80542000[0x1e1] = 0;
    lbl_80542000[0x1e2] = 0;

    Blk28* test = lbl_80541E98;
    Blk28* arg = lbl_80541E98;
    unsigned long idx = 0;
    do {
        if (test->w4 != 0) fn_803F0E08(lbl_80542000, arg);
        test += 1;
        arg += 1;
        idx += 1;
    } while (idx < 9U);

    if (lbl_8054EB9C == 0) {
        { char* e = (char*)lbl_8049A698 + 0x7c; fn_8040085C(lbl_8053F428, 0xc, 0, 0x20, e); }
        lbl_8053F428[0] = lbl_8049752C;
        __register_global_object(lbl_8053F428, (void*)fn_8039C75C, lbl_805421E4);
        lbl_8054EB9C = 1;
    }
    if (lbl_8054EB95 == 0) {
        { char* e = (char*)lbl_8049A698 + 0x7c; fn_8040085C(lbl_8053F364, 0xc, 0, 0x20, e); }
        lbl_8053F364[0] = lbl_80497660;
        __register_global_object(lbl_8053F364, (void*)fn_8039C28C, lbl_805421F0);
        lbl_8054EB95 = 1;
    }
    if (lbl_8054EB94 == 0) {
        { char* e = (char*)lbl_8049A698 + 0x7c; fn_8040085C(lbl_8053F348, 0xc, 0, 0x20, e); }
        lbl_8053F348[0] = lbl_80497630;
        __register_global_object(lbl_8053F348, (void*)fn_8039C1DC, lbl_805421FC);
        lbl_8054EB94 = 1;
    }
    if (lbl_8054EC9C == 0) {
        { char* e = (char*)lbl_8049A698 + 0x7c; fn_8040085C(lbl_80540388, 0xc, 0, 0x20, e); }
        lbl_80540388[0] = lbl_80499158;
        __register_global_object(lbl_80540388, (void*)fn_803AFC68, lbl_80542208);
        lbl_8054EC9C = 1;
    }
    if (lbl_8054EB8D == 0) {
        { char* e = (char*)lbl_8049A698 + 0x7c; fn_8040085C(lbl_8053F284, 0x14, 0, 0x20, e); }
        lbl_8053F284[0] = lbl_804974C0;
        __register_global_object(lbl_8053F284, (void*)fn_8039BD0C, lbl_80542214);
        lbl_8054EB8D = 1;
    }
    if (lbl_8054EBAE == 0) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_80542220);
        lbl_8054EBAE = 1;
    }
    if (lbl_8054EBA7 == 0) {
        fn_804012AC(&lbl_8054EB68);
        lbl_8054EB68 = lbl_80497468; fn_80402030(&lbl_8054EB68);
        lbl_8054EB68 = lbl_80497670; fn_80402030(&lbl_8054EB68);
        __register_global_object(&lbl_8054EB68, (void*)fn_8039CE4C, lbl_8054222C);
        lbl_8054EBA7 = 1;
    }
    if (lbl_8054EBA6 == 0) {
        fn_804012AC(&lbl_8054EB64);
        lbl_8054EB64 = lbl_80497468; fn_80402030(&lbl_8054EB64);
        lbl_8054EB64 = lbl_80497640; fn_80402030(&lbl_8054EB64);
        __register_global_object(&lbl_8054EB64, (void*)fn_8039CDB4, lbl_80542238);
        lbl_8054EBA6 = 1;
    }
    if (lbl_8054EC9E == 0) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80497468; fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80499168; fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_80542244);
        lbl_8054EC9E = 1;
    }
    if (lbl_8054EB9F == 0) {
        fn_804012AC(&lbl_8054EB48);
        lbl_8054EB48 = lbl_80497468; fn_80402030(&lbl_8054EB48);
        lbl_8054EB48 = lbl_804974D0; fn_80402030(&lbl_8054EB48);
        __register_global_object(&lbl_8054EB48, (void*)fn_8039C98C, lbl_80542250);
        lbl_8054EB9F = 1;
    }
}

// ---- 0x803C7A38: scalar deleting destructor (base fn_804008CC, delete through the Magma hook)
extern "C" void* fn_803C7A38(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803C7AA4: the m4 field
extern "C" void* fn_803C7AA4(MgmWidget* self) { return self->m4; }

// 0x803C7AAC: flags = m8 | 0x10 if the 0x18 member pointer is set | 0x8 if the 0xC one is set
extern "C" unsigned long fn_803C7AAC(MgmWidget* self) {
    unsigned long hi = (MGM_PMF(self, 0x18) != 0) ? 0x10 : 0;
    unsigned long lo = (MGM_PMF(self, 0xc) != 0) ? 0x8 : 0;
    return (unsigned long)self->m8 | (lo | hi);
}

// 0x803C7B18: the byte at 0x24
extern "C" unsigned char fn_803C7B18(MgmWidget* self) { return self->b24; }

// NONMATCHING: 99.6% the original calls fn_802A61B4 (a second copy of __ptmf_scall), the compiler emits __ptmf_scall
// 0x803C7B20: call the member pointer at +0xC on arg 1 (this = arg 0)
extern "C" void fn_803C7B20(MgmTarget* obj, MgmWidget* self, long b, long c) {
    (obj->*MGM_PMF(self, 0xc))(b, c);
}

// 0x803C7B54: call the member pointer at +0x18 on arg 1
extern "C" void fn_803C7B54(MgmWidget* self, MgmTarget* obj, long b, long c) {
    (obj->*MGM_PMF(self, 0x18))(b, c);
}

// 0x803C7B8C: constructor (vptr, m4, m8, the 12-byte member pointer, flag bit 0x80 at 0x10)
extern "C" void fn_803C7B8C(MgmWidget* self) {
    *(void**)self = (void*)lbl_8049A790;
    self->m4 = 0;
    self->m8 = 0;
    self->w0c = 0;
    self->b10.top = 1;
}

// 0x803C7BBC: scalar deleting destructor; slot 3 of m8 is called with 1 first
extern "C" void* fn_803C7BBC(MgmWidget* self, short del) {
    if (self) {
        *(void**)self = (void*)lbl_8049A790;
        if (self->m8) ((MgmIface*)self->m8)->v3(1);
        fn_803A969C(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803C7C58: fills out[1..3] of the rect from m8 (when m8 answers to id lbl_805513C8), else virtual slot 19
extern "C" void fn_803C7C58(MgmWidget* self, short* out) {
    if (fn_8040132C(((MgmIface*)self->m8)->v0(), lbl_805513C8)) {
        short* r = (short*)self->m8;
        out[1] = (short)(r[0x26 / 2] - r[0x24 / 2]);
        out[3] = (short)(r[0x2a / 2] - r[0x28 / 2]);
    } else if (fn_8040132C(((MgmIface*)self->m8)->v0(), lbl_805513F8)) {
        self->v19(out);
    }
}
