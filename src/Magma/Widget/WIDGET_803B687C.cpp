// Magma widget group, packet D0641 (0x803B687C-0x803B7138), speed mode (default "magma" profile, no include).
// Class-id getters and QueryInterface chains, a static-data helper block, the static initialiser of the TU
// (class object at 0x80540B58, a 0x20 object, a 6-entry 0x28-byte table, a 0x1E3-byte object with a zero loop,
// and eight registrars), a deleting destructor, a pmf test helper and two pmf dispatchers.
#pragma use_lmw_stmw off

struct Vec3w { unsigned long x, y, z; };             // 12-byte constant block copied by the initialiser

struct Obj18 {                                       // 0x18-byte object at lbl_80540B58
    void* vt; void* p4; unsigned long z8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct Ent28 {                                       // 0x28-byte table entry at lbl_80540BA8
    void* vt; unsigned long a4; unsigned long a8;
    Vec3w v0; Vec3w v1;
    unsigned char b24;
};

struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);

extern Obj18 lbl_80540B58;                           // 0x18-byte object
extern char lbl_80499A38[], lbl_8054D8C8, lbl_8054ECD8;
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_80499970[];
extern char lbl_80540B70[], lbl_80540B7C[];
extern char lbl_80499A0C[];
extern char lbl_80499A18[];
extern char lbl_80497468[], lbl_804977A0[], lbl_80497550[], lbl_80497580[], lbl_80499168[];
extern char lbl_8049752C[], lbl_80497544[], lbl_80497570[], lbl_80499158[];
extern char lbl_80540E7C[], lbl_80540E88[], lbl_80540E94[], lbl_80540EA0[], lbl_80540EAC[], lbl_80540EB8[];
extern char lbl_80540EC4[], lbl_80540ED0[];
extern char lbl_8049CAC8[];
extern char lbl_80540C98[];                          // 0x1E3-byte object
extern Vec3w lbl_8042DF28, lbl_804999A0, lbl_80499994, lbl_804999B8, lbl_804999AC, lbl_804999D0, lbl_804999C4;
extern Vec3w lbl_804999E8, lbl_804999DC, lbl_80499A00, lbl_804999F4;
extern Ent28 lbl_80540BA8[6];
extern void* lbl_8054ECDC;                           // registrar object (vptr word)
extern char lbl_80540B88[0x20];                      // 0x20-byte object (vptr word)
extern char lbl_8053F428[0xC], lbl_8053F2BC[0xC], lbl_8053F2D8[0xC], lbl_80540388[0xC];   // 12-byte objects (vptr word)
extern void* lbl_8054EB84, *lbl_8054EB50, *lbl_8054EB54, *lbl_8054EC94;
extern signed char lbl_8054EB9C, lbl_8054EB8F, lbl_8054EB90, lbl_8054EC9C, lbl_8054EBAE, lbl_8054EBA1, lbl_8054EBA2;
extern signed char lbl_8054EC9E;
extern void* lbl_80551030;                           // class-id words (sda21)
extern void* lbl_805510E0;
extern void* lbl_80550FC0;
extern void* lbl_80550FA8;
extern void (*lbl_8054DA1C)(void*);                  // Magma delete hook

extern "C" {
void fn_804012AC(void*);                             // registrar base constructor
void fn_80402030(void*);                             // per-level registration step
void fn_804008CC(void* self, long del);              // base destructor of the 0x10-byte object
void fn_8040085C(void* obj, long size, long a, long b, void* c);
void fn_803F0E08(void* a, void* b);
void* __register_global_object(void* obj, void* dtor, void* chain);
long __ptmf_test(void* p);
void fn_8039BE6C(void);
void fn_8039BF1C(void);
void fn_8039C75C(void);
void fn_8039CABC(void);
void fn_8039CB54(void);
void fn_8039D274(void);
void fn_803AFB9C(void);
void fn_803AFC68(void);
void fn_803B67BC(void);
void* fn_803B6FE4(void* self, short del);            // deleting destructor (defined below)
}

// 0x803B687C: address of lbl_80540B58
extern "C" void* fn_803B687C() { return &lbl_80540B58; }

// 0x803B6888: the class-id word lbl_80551030
extern "C" void* fn_803B6888() { return lbl_80551030; }

// 0x803B6890: returns self if id is one of the four class ids, else 0
extern "C" void* fn_803B6890(void* self, unsigned long id) {
    if (id == (unsigned long)lbl_80551030) return self;
    if (id == (unsigned long)lbl_805510E0) return self;
    if (id == (unsigned long)lbl_80550FC0) return self;
    if (id == (unsigned long)lbl_80550FA8) return self;
    return 0;
}

// 0x803B68C8: same chain as fn_803B6890 (second class kit getter of the same family)
extern "C" void* fn_803B68C8(void* self, unsigned long id) {
    if (id == (unsigned long)lbl_80551030) return self;
    if (id == (unsigned long)lbl_805510E0) return self;
    if (id == (unsigned long)lbl_80550FC0) return self;
    if (id == (unsigned long)lbl_80550FA8) return self;
    return 0;
}

// 0x803B6900: empty
extern "C" void fn_803B6900() {}

// 0x803B6904 / 0x803B690C / 0x803B6914 / 0x803B691C / 0x803B6924: return 0
extern "C" long fn_803B6904() { return 0; }
extern "C" long fn_803B690C() { return 0; }
extern "C" long fn_803B6914() { return 0; }
extern "C" long fn_803B691C() { return 0; }
extern "C" long fn_803B6924() { return 0; }

// 0x803B692C: return 1
extern "C" long fn_803B692C() { return 1; }

// copies a 12-byte constant block: two words loaded and stored, then the third (speed-mode order)
static inline void cp3(Vec3w* d, const void* src) {
    const unsigned long* s = (const unsigned long*)src;
    unsigned long b = s[1];
    unsigned long a = s[0];
    d->x = a;
    d->y = b;
    unsigned long c = s[2];
    d->z = c;
}

// NONMATCHING: 92.8% register allocation of the table copies (the original loads the 12-byte constants with
// other register pairs) and the order of the registrar argument evaluation; the zero loop is a while loop, not unrolled
// 0x803B6934: static initialiser of the TU (class object, registrars, table, flags)
extern "C" void fn_803B6934() {
    lbl_80540B58.vt = lbl_80499A38;
    lbl_80540B58.p4 = &lbl_8054D8C8;
    lbl_80540B58.z8 = 0;
    lbl_80540B58.pC = &lbl_8054ECD8;
    lbl_80540B58.b10 = 1; lbl_80540B58.b11 = 0; lbl_80540B58.b12 = 0; lbl_80540B58.b13 = 0; lbl_80540B58.b14 = 0;

    fn_804012AC(&lbl_8054ECDC);
    lbl_8054ECDC = lbl_80497EA0; fn_80402030(&lbl_8054ECDC);
    lbl_8054ECDC = lbl_80498DE8; fn_80402030(&lbl_8054ECDC);
    lbl_8054ECDC = lbl_8049A838; fn_80402030(&lbl_8054ECDC);
    lbl_8054ECDC = lbl_80499970; fn_80402030(&lbl_8054ECDC);
    __register_global_object(&lbl_8054ECDC, (void*)fn_803B67BC, lbl_80540B70);

    fn_8040085C(lbl_80540B88, 0x20, 1, 0, 0);
    *(void**)lbl_80540B88 = lbl_80499A0C;
    __register_global_object(lbl_80540B88, (void*)fn_803B6FE4, lbl_80540B7C);

    Ent28* t = lbl_80540BA8;
    t[0].vt = lbl_80499A18;
    t[0].a4 = 0;
    t[0].a8 = 0;
    {
        const unsigned long* s = (const unsigned long*)&lbl_8042DF28;
        unsigned long b = s[1];
        unsigned long a = s[0];
        t[0].v0.x = a;
        t[0].v0.y = b;
        unsigned long c = s[2];
        t[0].v0.z = c;
        t[0].v1.x = a;
        t[0].v1.y = b;
        t[0].v1.z = c;
    }
    t[0].b24 = 0;
    t[1].vt = lbl_80499A18;
    t[1].a4 = 0x52;
    t[1].a8 = 0;
    cp3(&t[1].v0, &lbl_804999A0);
    cp3(&t[1].v1, &lbl_80499994);
    t[1].b24 = 0;
    t[2].vt = lbl_80499A18;
    t[2].a4 = 6;
    t[2].a8 = 2;
    cp3(&t[2].v0, &lbl_804999B8);
    cp3(&t[2].v1, &lbl_804999AC);
    t[2].b24 = 0;
    t[3].vt = lbl_80499A18;
    t[3].a4 = 3;
    t[3].a8 = 2;
    cp3(&t[3].v0, &lbl_804999D0);
    cp3(&t[3].v1, &lbl_804999C4);
    t[3].b24 = 0;
    t[4].vt = lbl_80499A18;
    t[4].a4 = 4;
    t[4].a8 = 2;
    cp3(&t[4].v0, &lbl_804999E8);
    cp3(&t[4].v1, &lbl_804999DC);
    t[4].b24 = 0;
    t[5].vt = lbl_80499A18;
    t[5].a4 = 5;
    t[5].a8 = 2;
    cp3(&t[5].v0, &lbl_80499A00);
    cp3(&t[5].v1, &lbl_804999F4);
    t[5].b24 = 0;

    char* o = lbl_80540C98;
    *(unsigned long*)(o + 4) = 0;
    *(unsigned long*)(o + 8) = 0;
    *(unsigned long*)(o + 0xC) = 0;
    *(void**)o = lbl_8049CAC8;
    {
        char* p = o + 0xC;
        char* end = p + 0x3A * 8;
        while (p != end) {
            *(unsigned long*)(p + 4) = 0;
            p += 8;
            *(unsigned long*)p = 0;
        }
    }
    lbl_80540C98[0x1E0] = 0;
    lbl_80540C98[0x1E1] = 0;
    lbl_80540C98[0x1E2] = 0;

    {
        unsigned long i = 0;
        Ent28* e = lbl_80540BA8;
        Ent28* f = lbl_80540BA8;
        do {
            if (e->a4 != 0) {
                fn_803F0E08(o, f);
            }
            e += 1;
            f += 1;
            i += 1;
        } while (i < 6);
    }

    if (lbl_8054EB9C == 0) {
                char* q = lbl_80499A38 + 6;
        fn_8040085C(lbl_8053F428, 0xC, 0, 0x20, q);
        *(void**)lbl_8053F428 = lbl_8049752C;
        __register_global_object(lbl_8053F428, (void*)fn_8039C75C, lbl_80540E7C);
        lbl_8054EB9C = 1;
    }
    if (lbl_8054EB8F == 0) {
                char* q = lbl_80499A38 + 6;
        fn_8040085C(lbl_8053F2BC, 0xC, 0, 0x20, q);
        *(void**)lbl_8053F2BC = lbl_80497544;
        __register_global_object(lbl_8053F2BC, (void*)fn_8039BE6C, lbl_80540E88);
        lbl_8054EB8F = 1;
    }
    if (lbl_8054EB90 == 0) {
                char* q = lbl_80499A38 + 6;
        fn_8040085C(lbl_8053F2D8, 0xC, 0, 0x20, q);
        *(void**)lbl_8053F2D8 = lbl_80497570;
        __register_global_object(lbl_8053F2D8, (void*)fn_8039BF1C, lbl_80540E94);
        lbl_8054EB90 = 1;
    }
    if (lbl_8054EC9C == 0) {
                char* q = lbl_80499A38 + 6;
        fn_8040085C(lbl_80540388, 0xC, 0, 0x20, q);
        *(void**)lbl_80540388 = lbl_80499158;
        __register_global_object(lbl_80540388, (void*)fn_803AFC68, lbl_80540EA0);
        lbl_8054EC9C = 1;
    }
    if (lbl_8054EBAE == 0) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_80540EAC);
        lbl_8054EBAE = 1;
    }
    if (lbl_8054EBA1 == 0) {
        fn_804012AC(&lbl_8054EB50);
        lbl_8054EB50 = lbl_80497468; fn_80402030(&lbl_8054EB50);
        lbl_8054EB50 = lbl_80497550; fn_80402030(&lbl_8054EB50);
        __register_global_object(&lbl_8054EB50, (void*)fn_8039CABC, lbl_80540EB8);
        lbl_8054EBA1 = 1;
    }
    if (lbl_8054EBA2 == 0) {
        fn_804012AC(&lbl_8054EB54);
        lbl_8054EB54 = lbl_80497468; fn_80402030(&lbl_8054EB54);
        lbl_8054EB54 = lbl_80497580; fn_80402030(&lbl_8054EB54);
        __register_global_object(&lbl_8054EB54, (void*)fn_8039CB54, lbl_80540EC4);
        lbl_8054EBA2 = 1;
    }
    if (lbl_8054EC9E == 0) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80497468; fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80499168; fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_80540ED0);
        lbl_8054EC9E = 1;
    }
}

// 0x803B6FE4: deleting destructor, base destructor with del 0, then delete hook
extern "C" void* fn_803B6FE4(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803B7050: word at +4
extern "C" void* fn_803B7050(void* self) { return ((void**)self)[1]; }

// NONMATCHING: 92% the original loads the word at +8 after the flag tests; speed mode keeps the load first in every form tried
// 0x803B7058: word at +8 | 0x10 if the pmf at +0x18 is set | 0x08 if the pmf at +0xC is set
extern "C" unsigned long fn_803B7058(void* self) {
    long m1 = (__ptmf_test((char*)self + 0x18) != 0 ? -1 : 0) & 0x10;
    long t2 = (__ptmf_test((char*)self + 0xC) != 0 ? -1 : 0);
    long m2 = t2 & 0x08;
    long m = m2 | m1;
    unsigned long w = *(unsigned long*)((char*)self + 8);
    return w | m;
}

// 0x803B70C4: byte at +0x24
extern "C" unsigned char fn_803B70C4(void* self) { return *(unsigned char*)((char*)self + 0x24); }

// NONMATCHING: 99.6% the original calls fn_802A61B4 (__ptmf_scall4 for the 4-byte pmf at +0xC); this build calls __ptmf_scall
// 0x803B70CC: calls the pmf stored at self+0xC on obj with (a, b)
extern "C" void fn_803B70CC(PMF_Target* obj, void* self, long a, long b) {
    (obj->*(*(PMF*)((char*)self + 0xC)))(a, b);
}

// 0x803B7100: calls the pmf stored at self+0x18 on obj with (a, b) (runtime __ptmf_scall)
extern "C" void fn_803B7100(void* self, PMF_Target* obj, long a, long b) {
    (obj->*(*(PMF*)((char*)self + 0x18)))(a, b);
}
