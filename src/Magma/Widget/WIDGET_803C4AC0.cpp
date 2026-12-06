// Magma widget packet D0657 (17 functions, 0x803C4AC0-0x803C54EC). Speed mode (default magma profile).
struct Vec3U { unsigned long v[3]; };
struct ClassDesc {                                 // static class descriptor (0x15 bytes used)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct MgmItem {                                   // 0x28-byte entry of the table at lbl_80541B00
    const char* name; long a; long b; Vec3U c; Vec3U d; unsigned char e;
};
struct C18 {                                       // lbl_80541C18 (0x1E3 bytes used)
    void* vt; unsigned long w4, w8, wC;
    unsigned long mid[(0x1E0 - 0x10) / 4];
    unsigned char tail[4];
};
struct Virt {                                      // virtual slots v0..v7, slot 8 (offset 0x28) used
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual unsigned char* v8();
};
struct Bits8 { unsigned char b0 : 1, b1 : 1, b2 : 1, rest : 5; };
struct Pmf2Obj { virtual void f0(); virtual void f(long, long); };
typedef void (Pmf2Obj::*PMF2)(long, long);
struct BigRet { unsigned long w[3]; };
struct Pmf1Obj { virtual void f0(); virtual BigRet g(long); };
typedef BigRet (Pmf1Obj::*PMF1R)(long);

extern "C" {
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void fn_804008CC(void* self, short del);           // base deleting destructor (class 0x803C5398)
void fn_8040085C(void*, long, long, long, void*);  // array/object constructor helper
void fn_803F0E08(void*, void*);
void* __register_global_object(void* obj, void* dtor, void* chain);
int __ptmf_test(void* ptmf);
}
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma

extern ClassDesc lbl_80541AB0;
extern char lbl_8049A408[], lbl_80499168[], lbl_8049A3E8[], lbl_8049CAC8[];
extern long lbl_8054D900[2];
extern long lbl_8054ED18;
struct Blob1C { void* p; char rest[0x18]; };
struct Blob20 { void* p; char rest[0x1C]; };
extern Blob1C lbl_8053F428, lbl_8053F2D8, lbl_80540388;
extern Blob20 lbl_80541AE0;
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_80499A88[], lbl_8049A588[], lbl_8049A328[];
extern char lbl_80497468[], lbl_804977A0[], lbl_80497580[], lbl_80499158[], lbl_80497570[];
extern char lbl_8049752C[], lbl_8049A3DC[];
extern char lbl_80541AC8[], lbl_80541AD4[], lbl_80541DFC[], lbl_80541E08[], lbl_80541E14[], lbl_80541E20[];
extern char lbl_80541E2C[], lbl_80541E38[];
extern Vec3U lbl_8042DF28, lbl_8049A358, lbl_8049A34C, lbl_8049A370, lbl_8049A364, lbl_8049A388, lbl_8049A37C;
extern Vec3U lbl_8049A3A0, lbl_8049A394, lbl_8049A3B8, lbl_8049A3AC, lbl_8049A3D0, lbl_8049A3C4;
extern unsigned char lbl_8055128C;
extern unsigned long lbl_805510B0, lbl_805510C0, lbl_80551050, lbl_805510E0, lbl_80550FC0, lbl_80550FA8;
extern void* lbl_8054ED1C;
extern void* lbl_8054EB84, *lbl_8054EB54, *lbl_8054EC94;
extern signed char lbl_8054EB9C, lbl_8054EB90, lbl_8054EC9C, lbl_8054EBAE, lbl_8054EBA2, lbl_8054EC9E;
extern MgmItem lbl_80541B00[7];
extern C18 lbl_80541C18;
extern "C" void fn_8039C75C(void*, short);
extern "C" void fn_8039BF1C(void*, short);
extern "C" void fn_803AFC68(void*, short);
extern "C" void fn_8039D274(void*, short);
extern "C" void fn_8039CB54(void*, short);
extern "C" void fn_803AFB9C(void*, short);
extern "C" void* fn_803C5398(void*, short);

// 0x803C4AC0: flag bit 6 of +0x48 from the virtual flag pointer (or the default byte)
extern "C" void fn_803C4AC0(void* self, Virt* o) {
    unsigned char* p = o->v8();
    unsigned char v = p == 0 ? lbl_8055128C : *p;
    ((Bits8*)((char*)self + 0x48))->b1 = v;
}

// 0x803C4B1C: flag bit 5 of +0x48 (same shape as fn_803C4AC0)
extern "C" void fn_803C4B1C(void* self, Virt* o) {
    unsigned char* p = o->v8();
    unsigned char v = p == 0 ? lbl_8055128C : *p;
    ((Bits8*)((char*)self + 0x48))->b2 = v;
}

// 0x803C4B78: registrar destructor (6 nested checks) + deleting
extern "C" void* fn_803C4B78(void* self, short del) {
    if (self) {
        if (self) if (self) if (self) if (self) if (self) {
            fn_804012E8(self, 0);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803C4BE8: registrar destructor (5 nested checks) + deleting
extern "C" void* fn_803C4BE8(void* self, short del) {
    if (self) {
        if (self) if (self) if (self) if (self) {
            fn_804012E8(self, 0);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803C4C54 / 0x803C4C60: address of the static class descriptor
extern "C" void* fn_803C4C54() { return &lbl_80541AB0; }
extern "C" void* fn_803C4C60() { return &lbl_80541AB0; }

// 0x803C4C6C: id stored in the global
extern "C" void* fn_803C4C6C() { return (void*)lbl_805510B0; }

// 0x803C4C74 / 0x803C4CC4: QueryInterface by id (this or 0)
extern "C" void* fn_803C4C74(void* self, unsigned long id) {
    if (id == lbl_805510B0) return self;
    if (id == lbl_805510C0) return self;
    if (id == lbl_80551050) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803C4CC4(void* self, unsigned long id) {
    if (id == lbl_805510B0) return self;
    if (id == lbl_805510C0) return self;
    if (id == lbl_80551050) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803C4D14: copy two words (+0x30, +0x34 of src) to dst
extern "C" void fn_803C4D14(unsigned long* dst, const char* src) {
    dst[0] = *(const unsigned long*)(src + 0x30);
    dst[1] = *(const unsigned long*)(src + 0x34);
}

// NONMATCHING: 94.6% the original unrolls nothing and keeps the zeroing loop with bdnz; item-table, guard-argument and
// tail-store register/order differences remain
// 0x803C4D28: static initialiser of this TU (class descriptor, registrar objects, item table, guards)
extern "C" void fn_803C4D28() {
    const char* nm = lbl_8049A408 + 0x5A;
    lbl_80541AB0.name = nm;
    lbl_80541AB0.idptr = &lbl_8054D900;
    lbl_80541AB0.p8 = 0;
    lbl_80541AB0.pC = &lbl_8054ED18;
    lbl_80541AB0.b10 = 1;
    lbl_80541AB0.b11 = 0;
    lbl_80541AB0.b12 = 0;
    lbl_80541AB0.b13 = 0;
    lbl_80541AB0.b14 = 0;
    fn_804012AC(&lbl_8054ED1C);
    lbl_8054ED1C = lbl_80497EA0;
    fn_80402030(&lbl_8054ED1C);
    lbl_8054ED1C = lbl_80498DE8;
    fn_80402030(&lbl_8054ED1C);
    lbl_8054ED1C = lbl_8049A838;
    fn_80402030(&lbl_8054ED1C);
    lbl_8054ED1C = lbl_80499A88;
    fn_80402030(&lbl_8054ED1C);
    lbl_8054ED1C = lbl_8049A588;
    fn_80402030(&lbl_8054ED1C);
    lbl_8054ED1C = lbl_8049A328;
    fn_80402030(&lbl_8054ED1C);
    __register_global_object(&lbl_8054ED1C, (void*)fn_803C4B78, lbl_80541AC8);
    fn_8040085C(&lbl_80541AE0, 0x54, 1, 0, 0);
    lbl_80541AE0.p = lbl_8049A3DC;
    __register_global_object(&lbl_80541AE0, (void*)fn_803C5398, lbl_80541AD4);

    MgmItem* t = lbl_80541B00;
    t[0].name = lbl_8049A3E8;
    t[0].a = 0;
    t[0].b = 0;
    t[0].c = lbl_8042DF28;
    t[0].d = lbl_8042DF28;
    t[0].e = 0;

    t[1].name = lbl_8049A3E8;
    t[1].a = 0x53;
    t[1].b = 0;
    t[1].c = lbl_8049A358;
    t[1].d = lbl_8049A34C;
    t[1].e = 0;

    t[2].name = lbl_8049A3E8;
    t[2].a = 6;
    t[2].b = 2;
    t[2].c = lbl_8049A370;
    t[2].d = lbl_8049A364;
    t[2].e = 0;

    t[3].name = lbl_8049A3E8;
    t[3].a = 5;
    t[3].b = 2;
    t[3].c = lbl_8049A388;
    t[3].d = lbl_8049A37C;
    t[3].e = 0;

    t[4].name = lbl_8049A3E8;
    t[4].a = 0x29;
    t[4].b = 0;
    t[4].c = lbl_8049A3A0;
    t[4].d = lbl_8049A394;
    t[4].e = 0;

    t[5].name = lbl_8049A3E8;
    t[5].a = 0x2B;
    t[5].b = 0;
    t[5].c = lbl_8049A3B8;
    t[5].d = lbl_8049A3AC;
    t[5].e = 0;

    t[6].name = lbl_8049A3E8;
    t[6].a = 0x2A;
    t[6].b = 0;
    t[6].c = lbl_8049A3D0;
    t[6].d = lbl_8049A3C4;
    t[6].e = 0;

    C18* b = &lbl_80541C18;
    b->w4 = 0;
    b->w8 = 0;
    b->wC = 0;
    b->vt = lbl_8049CAC8;
    {
        char* p = (char*)b + 0xC;
        unsigned long n = 0x3A;
        while (n--) {
            *(unsigned long*)(p + 4) = 0;
            *(unsigned long*)(p += 8) = 0;
        }
    }
    b->tail[0] = 0;
    b->tail[1] = 0;
    b->tail[2] = 0;

    {
        unsigned long i = 0;
        MgmItem* p = lbl_80541B00;
        MgmItem* q = lbl_80541B00;
        do {
            if (p->a != 0) {
                fn_803F0E08(b, q);
            }
            p++;
            q++;
            i++;
        } while (i < 7);
    }

    if (lbl_8054EB9C == 0) {
        char* nm2 = lbl_8049A408 + 0x5F;
        fn_8040085C(&lbl_8053F428, 0xC, 0, 0x20, nm2);
        lbl_8053F428.p = lbl_8049752C;
        __register_global_object(&lbl_8053F428, (void*)fn_8039C75C, lbl_80541DFC);
        lbl_8054EB9C = 1;
    }
    if (lbl_8054EB90 == 0) {
        char* nm2 = lbl_8049A408 + 0x5F;
        fn_8040085C(&lbl_8053F2D8, 0xC, 0, 0x20, nm2);
        lbl_8053F2D8.p = lbl_80497570;
        __register_global_object(&lbl_8053F2D8, (void*)fn_8039BF1C, lbl_80541E08);
        lbl_8054EB90 = 1;
    }
    if (lbl_8054EC9C == 0) {
        char* nm2 = lbl_8049A408 + 0x5F;
        fn_8040085C(&lbl_80540388, 0xC, 0, 0x20, nm2);
        lbl_80540388.p = lbl_80499158;
        __register_global_object(&lbl_80540388, (void*)fn_803AFC68, lbl_80541E14);
        lbl_8054EC9C = 1;
    }
    if (lbl_8054EBAE == 0) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468;
        fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0;
        fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_80541E20);
        lbl_8054EBAE = 1;
    }
    if (lbl_8054EBA2 == 0) {
        fn_804012AC(&lbl_8054EB54);
        lbl_8054EB54 = lbl_80497468;
        fn_80402030(&lbl_8054EB54);
        lbl_8054EB54 = lbl_80497580;
        fn_80402030(&lbl_8054EB54);
        __register_global_object(&lbl_8054EB54, (void*)fn_8039CB54, lbl_80541E2C);
        lbl_8054EBA2 = 1;
    }
    if (lbl_8054EC9E == 0) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80497468;
        fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80499168;
        fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_80541E38);
        lbl_8054EC9E = 1;
    }
}

// 0x803C5398: scalar deleting destructor (base dtor, then delete hook)
extern "C" void* fn_803C5398(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803C5404: word at +4
extern "C" void* fn_803C5404(void* self) { return ((void**)self)[1]; }

// 0x803C540C: flags word at +8 | (ptmf at +0xC non-null ? 8 : 0) | (ptmf at +0x18 non-null ? 0x10 : 0)
extern "C" unsigned long fn_803C540C(void* self) {
    unsigned long m31 = __ptmf_test((char*)self + 0x18) ? 0x10 : 0;
    unsigned long m0 = __ptmf_test((char*)self + 0xC) ? 0x8 : 0;
    return *(unsigned long*)((char*)self + 8) | (m0 | m31);
}

// 0x803C5478: byte at +0x24
extern "C" unsigned char fn_803C5478(void* self) { return *((unsigned char*)self + 0x24); }

// NONMATCHING: 99.6% the original calls the unnamed alternate entry fn_802A61B4 of the ptmf thunk (we get __ptmf_scall4)
// 0x803C5480: returns a struct (hidden result pointer = r3, passed through): (obj->*self->pmf_0xC)(d)
extern "C" BigRet fn_803C5480(void* self, Pmf1Obj* obj, long d) {
    return (obj->*(*(PMF1R*)((char*)self + 0xC)))(d);
}

// 0x803C54B4: (obj->*self->pmf_0x18)(c, d) through __ptmf_scall
extern "C" void fn_803C54B4(void* self, void* obj, long c, long d) {
    (((Pmf2Obj*)obj)->*(*(PMF2*)((char*)self + 0x18)))(c, d);
}
