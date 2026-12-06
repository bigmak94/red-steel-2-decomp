// Magma widget group, packet D0654 (0x803C1B08-0x803C2B90), speed mode (default "magma" profile, no include).
// Two sub-groups: small accessors / QueryInterface-style casts / ptmf-slot helpers (0x803C1B08-0x803C2B90) and the
// static initialiser at 0x803C1E00 (class-descriptor table + six registrations).

extern "C" {
void fn_803A8FF4(void*, unsigned long);
void fn_804012E8(void*, long);
void fn_802A5A10(void*);
void fn_804008CC(void*, long);
void fn_803B6824(void*, long, long);
long __ptmf_test(void*);
}

extern void (*lbl_8054DA1C)(void*);                 // Magma delete hook (called through the pointer)
extern unsigned long lbl_80551284;                  // 4-byte global value
extern void* lbl_80551090;
extern void* lbl_805510E0;
extern void* lbl_80550FC0;
extern void* lbl_80550FA8;
extern char lbl_80541550[];                         // address-taken table (lis/addi)

// Virtual view: slot k is the word at byte offset 8 + 4k (two CodeWarrior vtable header words).
struct VT {
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    virtual void* k8();
};

// Pointer-to-member-function view used by the two ptmf thunks (this = first pointer argument).
struct PMDummy { void m(long, long); };
typedef void (PMDummy::*PM2)(long, long);

// 0x803C1B08: obj->k8() gives a pointer; its first word (or the global lbl_80551284 when null) goes to self+0xa8
extern "C" void fn_803C1B08(char* self, VT* obj) {
    void* p = obj->k8();
    unsigned long v;
    if (p == 0) v = lbl_80551284; else v = *(unsigned long*)p;
    fn_803A8FF4(self + 0xa8, v);
}

// 0x803C1B64: scalar deleting destructor: base destructor with del 0, then operator delete when del > 0
extern "C" void* fn_803C1B64(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) fn_804012E8(self, 0); } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803C1BCC: returns 1 when key equals one of the eight words at t, else 0
extern "C" long fn_803C1BCC(long* t, long key) {
    long i;
    for (i = 0; i < 8; i++) {
        if (key == t[0]) return 1;
        t++;
    }
    return 0;
}

// 0x803C1C78: tbl[*idx]
extern "C" void* fn_803C1C78(void** tbl, unsigned char* idx) {
    return tbl[*idx];
}

// 0x803C1C88: tbl[*idx] = v
extern "C" void fn_803C1C88(void** tbl, unsigned char* idx, void* v) {
    tbl[*idx] = v;
}

// 0x803C1C98: nine words set to v
extern "C" void fn_803C1C98(unsigned long* p, unsigned long v) {
    p[0] = v; p[1] = v; p[2] = v; p[3] = v; p[4] = v;
    p[5] = v; p[6] = v; p[7] = v; p[8] = v;
}

// 0x803C1CC0: tail call fn_803B6824(a, p[0], p[1]) with two signed halfwords
extern "C" void fn_803C1CC0(void* a, short* p) {
    fn_803B6824(a, p[0], p[1]);
}

// 0x803C1CD0 / 0x803C1CDC: address of the table lbl_80541550
extern "C" char* fn_803C1CD0() { return lbl_80541550; }
extern "C" char* fn_803C1CDC() { return lbl_80541550; }

// 0x803C1CE8: value of lbl_80551090
extern "C" void* fn_803C1CE8() { return lbl_80551090; }

// 0x803C1CF0 / 0x803C1D28: QueryInterface-style cast: self if id matches one of four class ids, else 0
extern "C" void* fn_803C1CF0(void* self, unsigned long id) {
    if (id == (unsigned long)lbl_80551090) return self;
    if (id == (unsigned long)lbl_805510E0) return self;
    if (id == (unsigned long)lbl_80550FC0) return self;
    if (id == (unsigned long)lbl_80550FA8) return self;
    return 0;
}

extern "C" void* fn_803C1D28(void* self, unsigned long id) {
    if (id == (unsigned long)lbl_80551090) return self;
    if (id == (unsigned long)lbl_805510E0) return self;
    if (id == (unsigned long)lbl_80550FC0) return self;
    if (id == (unsigned long)lbl_80550FA8) return self;
    return 0;
}

// 0x803C1D60: class-id getter
extern "C" long fn_803C1D60() { return 4; }

// 0x803C1D68 / 0x803C1DB4: self + sub-object offset selected by the index (0..3), else 0
extern "C" char* fn_803C1D68(char* self, unsigned long k) {
    switch (k) {
    case 0: return self + 0x54;
    case 1: return self + 0x70;
    case 2: return self + 0x8c;
    case 3: return self + 0xa8;
    }
    return 0;
}

extern "C" char* fn_803C1DB4(char* self, unsigned long k) {
    switch (k) {
    case 0: return self + 0x54;
    case 1: return self + 0x70;
    case 2: return self + 0x8c;
    case 3: return self + 0xa8;
    }
    return 0;
}

// ---- 0x803C1E00: static initialiser of this TU. Class descriptor 0x80541550, registrar 0x8054ED14, object 0x80541580,
// a 16-entry table at 0x805415A0 (0x28 bytes each), object 0x80541820, then guarded class kits (flags in .sbss).
struct MgmStr { char b[12]; };                        // 12-byte string
struct ClassDesc { char* name; void* idptr; void* p8; void* pC; unsigned char b10, b11, b12, b13, b14; };
struct RsPair { long a; long b; };
struct MgmEntry { void* p; long id; long n; MgmStr a; MgmStr b; unsigned char f; };
extern "C" void* fn_803C2A3C(void*, short);
extern "C" {
void fn_8040085C(void*, long, long, long, const char*);
void fn_803F0E08(void*, MgmEntry*);
void fn_804012AC(void*);
void fn_80402030(void*);
void __register_global_object(void*, void*, void*);
void fn_8039C49C(); void fn_803AFC68(); void fn_8039BDBC(); void fn_8039C75C(); void fn_8039C80C();
void fn_8039BFCC(); void fn_8039C07C(); void fn_8039D014(); void fn_803AFB9C(); void fn_8039CA24();
void fn_8039D274(); void fn_8039D30C(); void fn_8039CBEC(); void fn_8039CC84();
}
extern char lbl_8049A200[];
extern char lbl_8054D8F8, lbl_8054ED10;
extern void* lbl_8054ED14;
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_8049A048[], lbl_80541568[], lbl_8049A1D4[];
extern char lbl_80541574[], lbl_80541580[], lbl_8049A1E0[], lbl_8049CAC8[], lbl_80541820[];
extern MgmStr lbl_8042DF28, lbl_8049A078, lbl_8049A06C, lbl_8049A090, lbl_8049A084, lbl_8049A0A8, lbl_8049A09C;
extern MgmStr lbl_8049A0C0, lbl_8049A0B4, lbl_8049A0D8, lbl_8049A0CC, lbl_8049A0F0, lbl_8049A0E4, lbl_8049A108;
extern MgmStr lbl_8049A0FC, lbl_8049A120, lbl_8049A114, lbl_8049A138, lbl_8049A12C, lbl_8049A150, lbl_8049A144;
extern MgmStr lbl_8049A168, lbl_8049A15C, lbl_8049A180, lbl_8049A174, lbl_8049A198, lbl_8049A18C, lbl_8049A1B0;
extern MgmStr lbl_8049A1A4, lbl_8049A1C8, lbl_8049A1BC;
extern MgmEntry lbl_805415A0[16];
extern signed char lbl_8054EB98, lbl_8054EC9C, lbl_8054EB8E, lbl_8054EB9C, lbl_8054EB9D, lbl_8054EB91, lbl_8054EB92;
extern signed char lbl_8054EBAA, lbl_8054EC9E, lbl_8054EBA0, lbl_8054EBAE, lbl_8054EBAF, lbl_8054EBA3, lbl_8054EBA4;
extern void* lbl_8054EB74; extern void* lbl_8054EC94; extern void* lbl_8054EB4C; extern void* lbl_8054EB84;
extern void* lbl_8054EB88; extern void* lbl_8054EB58; extern void* lbl_8054EB5C;
extern char lbl_8053F3B8[], lbl_80540388[], lbl_8053F2A0[], lbl_8053F428[], lbl_8053F444[], lbl_8053F2F4[], lbl_8053F310[];
extern char lbl_804976F0[], lbl_80499158[], lbl_804974F0[], lbl_8049752C[], lbl_80497538[], lbl_804975A0[], lbl_804975D0[];
extern char lbl_80541A04[], lbl_80541A10[], lbl_80541A1C[], lbl_80541A28[], lbl_80541A34[], lbl_80541A40[], lbl_80541A4C[];
extern char lbl_80497468[], lbl_80497700[], lbl_80499168[], lbl_80497500[], lbl_804977A0[], lbl_804977C0[], lbl_804975B0[], lbl_804975E0[];
extern char lbl_80541A58[], lbl_80541A64[], lbl_80541A70[], lbl_80541A7C[], lbl_80541A88[], lbl_80541A94[], lbl_80541AA0[];

// NONMATCHING: 94.7% register allocation in the guard blocks and the entry loop; the zero loop is a plain counter (the original uses mtctr/bdnz)
extern "C" void fn_803C1E00() {
    ((ClassDesc*)lbl_80541550)->name = lbl_8049A200 + 0x14;
    ((ClassDesc*)lbl_80541550)->idptr = &lbl_8054D8F8;
    ((ClassDesc*)lbl_80541550)->p8 = 0;
    ((ClassDesc*)lbl_80541550)->pC = &lbl_8054ED10;
    ((ClassDesc*)lbl_80541550)->b10 = 1; ((ClassDesc*)lbl_80541550)->b11 = 0; ((ClassDesc*)lbl_80541550)->b12 = 0;
    ((ClassDesc*)lbl_80541550)->b13 = 0; ((ClassDesc*)lbl_80541550)->b14 = 0;
    fn_804012AC(&lbl_8054ED14);
    lbl_8054ED14 = lbl_80497EA0; fn_80402030(&lbl_8054ED14);
    lbl_8054ED14 = lbl_80498DE8; fn_80402030(&lbl_8054ED14);
    lbl_8054ED14 = lbl_8049A838; fn_80402030(&lbl_8054ED14);
    lbl_8054ED14 = lbl_8049A048; fn_80402030(&lbl_8054ED14);
    __register_global_object(&lbl_8054ED14, (void*)fn_803C1B64, lbl_80541568);

    fn_8040085C(lbl_80541580, 0x134, 1, 0, 0);
    *(void**)lbl_80541580 = lbl_8049A1D4;
    __register_global_object(lbl_80541580, (void*)fn_803C2A3C, lbl_80541574);

    lbl_805415A0[0].p = lbl_8049A1E0; lbl_805415A0[0].id = 0; lbl_805415A0[0].n = 0;
    lbl_805415A0[0].b = lbl_805415A0[0].a = lbl_8042DF28;
    lbl_805415A0[0].f = 0;
    lbl_805415A0[1].p = lbl_8049A1E0; lbl_805415A0[1].id = 0x1a; lbl_805415A0[1].n = 0;
    lbl_805415A0[1].a = lbl_8049A078; lbl_805415A0[1].b = lbl_8049A06C; lbl_805415A0[1].f = 0;
    lbl_805415A0[2].p = lbl_8049A1E0; lbl_805415A0[2].id = 0x19; lbl_805415A0[2].n = 2;
    lbl_805415A0[2].a = lbl_8049A090; lbl_805415A0[2].b = lbl_8049A084; lbl_805415A0[2].f = 0;
    lbl_805415A0[3].p = lbl_8049A1E0; lbl_805415A0[3].id = 0x1b; lbl_805415A0[3].n = 2;
    lbl_805415A0[3].a = lbl_8049A0A8; lbl_805415A0[3].b = lbl_8049A09C; lbl_805415A0[3].f = 0;
    lbl_805415A0[4].p = lbl_8049A1E0; lbl_805415A0[4].id = 0x1d; lbl_805415A0[4].n = 0;
    lbl_805415A0[4].a = lbl_8049A0C0; lbl_805415A0[4].b = lbl_8049A0B4; lbl_805415A0[4].f = 0;
    lbl_805415A0[5].p = lbl_8049A1E0; lbl_805415A0[5].id = 0x1e; lbl_805415A0[5].n = 0;
    lbl_805415A0[5].a = lbl_8049A0D8; lbl_805415A0[5].b = lbl_8049A0CC; lbl_805415A0[5].f = 0;
    lbl_805415A0[6].p = lbl_8049A1E0; lbl_805415A0[6].id = 0x1c; lbl_805415A0[6].n = 2;
    lbl_805415A0[6].a = lbl_8049A0F0; lbl_805415A0[6].b = lbl_8049A0E4; lbl_805415A0[6].f = 0;
    lbl_805415A0[7].p = lbl_8049A1E0; lbl_805415A0[7].id = 0x1f; lbl_805415A0[7].n = 0;
    lbl_805415A0[7].a = lbl_8049A108; lbl_805415A0[7].b = lbl_8049A0FC; lbl_805415A0[7].f = 0;
    lbl_805415A0[8].p = lbl_8049A1E0; lbl_805415A0[8].id = 0x59; lbl_805415A0[8].n = 0;
    lbl_805415A0[8].a = lbl_8049A120; lbl_805415A0[8].b = lbl_8049A114; lbl_805415A0[8].f = 0;
    lbl_805415A0[9].p = lbl_8049A1E0; lbl_805415A0[9].id = 0x5a; lbl_805415A0[9].n = 0;
    lbl_805415A0[9].a = lbl_8049A138; lbl_805415A0[9].b = lbl_8049A12C; lbl_805415A0[9].f = 0;
    lbl_805415A0[10].p = lbl_8049A1E0; lbl_805415A0[10].id = 0x5b; lbl_805415A0[10].n = 0;
    lbl_805415A0[10].a = lbl_8049A150; lbl_805415A0[10].b = lbl_8049A144; lbl_805415A0[10].f = 0;
    lbl_805415A0[11].p = lbl_8049A1E0; lbl_805415A0[11].id = 0x5c; lbl_805415A0[11].n = 0;
    lbl_805415A0[11].a = lbl_8049A168; lbl_805415A0[11].b = lbl_8049A15C; lbl_805415A0[11].f = 0;
    lbl_805415A0[12].p = lbl_8049A1E0; lbl_805415A0[12].id = 0x5d; lbl_805415A0[12].n = 0;
    lbl_805415A0[12].a = lbl_8049A180; lbl_805415A0[12].b = lbl_8049A174; lbl_805415A0[12].f = 0;
    lbl_805415A0[13].p = lbl_8049A1E0; lbl_805415A0[13].id = 0x5e; lbl_805415A0[13].n = 0;
    lbl_805415A0[13].a = lbl_8049A198; lbl_805415A0[13].b = lbl_8049A18C; lbl_805415A0[13].f = 0;
    lbl_805415A0[14].p = lbl_8049A1E0; lbl_805415A0[14].id = 0x5f; lbl_805415A0[14].n = 0;
    lbl_805415A0[14].a = lbl_8049A1B0; lbl_805415A0[14].b = lbl_8049A1A4; lbl_805415A0[14].f = 0;
    lbl_805415A0[15].p = lbl_8049A1E0; lbl_805415A0[15].id = 0x60; lbl_805415A0[15].n = 0;
    lbl_805415A0[15].a = lbl_8049A1C8; lbl_805415A0[15].b = lbl_8049A1BC; lbl_805415A0[15].f = 0;

    unsigned long* o = (unsigned long*)lbl_80541820;
    o[1] = 0; o[2] = 0; o[3] = 0;
    *(void**)lbl_80541820 = lbl_8049CAC8;
    {
        RsPair* w = (RsPair*)(lbl_80541820 + 0xc);
        unsigned long i = 0x3a;
        do { w->b = 0; w++; w->a = 0; } while (--i);
    }
    lbl_80541820[0x1e0] = 0; lbl_80541820[0x1e1] = 0; lbl_80541820[0x1e2] = 0;
    {
        unsigned long i;
        MgmEntry* p = lbl_805415A0;
        MgmEntry* q = p;
        for (i = 0; i < 16; i++) {
            if (p->id != 0) fn_803F0E08(o, q);
            p++; q++;
        }
    }

    if (!lbl_8054EB98) {
        fn_8040085C(lbl_8053F3B8, 0xc, 0, 0x20, lbl_8049A200 + 0x1b);
        *(void**)lbl_8053F3B8 = lbl_804976F0;
        __register_global_object(lbl_8053F3B8, (void*)fn_8039C49C, lbl_80541A04);
        lbl_8054EB98 = 1;
    }
    if (!lbl_8054EC9C) {
        fn_8040085C(lbl_80540388, 0xc, 0, 0x20, lbl_8049A200 + 0x1b);
        *(void**)lbl_80540388 = lbl_80499158;
        __register_global_object(lbl_80540388, (void*)fn_803AFC68, lbl_80541A10);
        lbl_8054EC9C = 1;
    }
    if (!lbl_8054EB8E) {
        fn_8040085C(lbl_8053F2A0, 0xc, 0, 0x20, lbl_8049A200 + 0x1b);
        *(void**)lbl_8053F2A0 = lbl_804974F0;
        __register_global_object(lbl_8053F2A0, (void*)fn_8039BDBC, lbl_80541A1C);
        lbl_8054EB8E = 1;
    }
    if (!lbl_8054EB9C) {
        fn_8040085C(lbl_8053F428, 0xc, 0, 0x20, lbl_8049A200 + 0x1b);
        *(void**)lbl_8053F428 = lbl_8049752C;
        __register_global_object(lbl_8053F428, (void*)fn_8039C75C, lbl_80541A28);
        lbl_8054EB9C = 1;
    }
    if (!lbl_8054EB9D) {
        fn_8040085C(lbl_8053F444, 0xc, 0, 0x20, lbl_8049A200 + 0x1b);
        *(void**)lbl_8053F444 = lbl_80497538;
        __register_global_object(lbl_8053F444, (void*)fn_8039C80C, lbl_80541A34);
        lbl_8054EB9D = 1;
    }
    if (!lbl_8054EB91) {
        fn_8040085C(lbl_8053F2F4, 0xc, 0, 0x20, lbl_8049A200 + 0x1b);
        *(void**)lbl_8053F2F4 = lbl_804975A0;
        __register_global_object(lbl_8053F2F4, (void*)fn_8039BFCC, lbl_80541A40);
        lbl_8054EB91 = 1;
    }
    if (!lbl_8054EB92) {
        fn_8040085C(lbl_8053F310, 0xc, 0, 0x20, lbl_8049A200 + 0x1b);
        *(void**)lbl_8053F310 = lbl_804975D0;
        __register_global_object(lbl_8053F310, (void*)fn_8039C07C, lbl_80541A4C);
        lbl_8054EB92 = 1;
    }
    if (!lbl_8054EBAA) {
        fn_804012AC(&lbl_8054EB74);
        lbl_8054EB74 = lbl_80497468; fn_80402030(&lbl_8054EB74);
        lbl_8054EB74 = lbl_80497700; fn_80402030(&lbl_8054EB74);
        __register_global_object(&lbl_8054EB74, (void*)fn_8039D014, lbl_80541A58);
        lbl_8054EBAA = 1;
    }
    if (!lbl_8054EC9E) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80497468; fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80499168; fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_80541A64);
        lbl_8054EC9E = 1;
    }
    if (!lbl_8054EBA0) {
        fn_804012AC(&lbl_8054EB4C);
        lbl_8054EB4C = lbl_80497468; fn_80402030(&lbl_8054EB4C);
        lbl_8054EB4C = lbl_80497500; fn_80402030(&lbl_8054EB4C);
        __register_global_object(&lbl_8054EB4C, (void*)fn_8039CA24, lbl_80541A70);
        lbl_8054EBA0 = 1;
    }
    if (!lbl_8054EBAE) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_80541A7C);
        lbl_8054EBAE = 1;
    }
    if (!lbl_8054EBAF) {
        fn_804012AC(&lbl_8054EB88);
        lbl_8054EB88 = lbl_80497468; fn_80402030(&lbl_8054EB88);
        lbl_8054EB88 = lbl_804977C0; fn_80402030(&lbl_8054EB88);
        __register_global_object(&lbl_8054EB88, (void*)fn_8039D30C, lbl_80541A88);
        lbl_8054EBAF = 1;
    }
    if (!lbl_8054EBA3) {
        fn_804012AC(&lbl_8054EB58);
        lbl_8054EB58 = lbl_80497468; fn_80402030(&lbl_8054EB58);
        lbl_8054EB58 = lbl_804975B0; fn_80402030(&lbl_8054EB58);
        __register_global_object(&lbl_8054EB58, (void*)fn_8039CBEC, lbl_80541A94);
        lbl_8054EBA3 = 1;
    }
    if (!lbl_8054EBA4) {
        fn_804012AC(&lbl_8054EB5C);
        lbl_8054EB5C = lbl_80497468; fn_80402030(&lbl_8054EB5C);
        lbl_8054EB5C = lbl_804975E0; fn_80402030(&lbl_8054EB5C);
        __register_global_object(&lbl_8054EB5C, (void*)fn_8039CC84, lbl_80541AA0);
        lbl_8054EBA4 = 1;
    }
}

// 0x803C2A3C: scalar deleting destructor with the Magma delete hook
extern "C" void* fn_803C2A3C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803C2AA8: word 1 of self
extern "C" void* fn_803C2AA8(char* self) {
    return ((void**)self)[1];
}

// 0x803C2AB0: word 2 of self | 0x8 if ptmf at +0xc is set | 0x10 if ptmf at +0x18 is set
extern "C" unsigned long fn_803C2AB0(char* self) {
    unsigned long a = __ptmf_test(self + 0x18) ? 0x10 : 0;
    unsigned long b = __ptmf_test(self + 0xc) ? 0x8 : 0;
    return ((unsigned long*)self)[2] | (b | a);
}

// 0x803C2B1C: byte at +0x24
extern "C" unsigned char fn_803C2B1C(char* self) {
    return self[0x24];
}

// 0x803C2B24: (self->*ptmf stored at obj+0xc)(a, b)
// NONMATCHING: 99.6% the original calls fn_802A61B4 (virtual ptmf helper), this emits __ptmf_scall
extern "C" void fn_803C2B24(void* self, char* obj, long a, long b) {
    (((PMDummy*)self)->*(*(PM2*)(obj + 0xc)))(a, b);
}

// 0x803C2B58: (obj->*ptmf stored at self+0x18)(a, b)
extern "C" void fn_803C2B58(char* self, void* obj, long a, long b) {
    (((PMDummy*)obj)->*(*(PM2*)(self + 0x18)))(a, b);
}
