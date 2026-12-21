// Magma widget TU at 0x803C87F4 (packet D0663): class-id getters, QueryInterface-style casts, a
// rect helper, deleting destructors, a static initialiser that registers three widget class kits,
// and a singleton-style allocator. Magma speed mode = the default "magma" profile (no extra header).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct Rect4 { short a, b, c, d; };                // 8 bytes, returned in r3:r4

struct Entry28 {                                   // 0x28-byte table entry (lbl_80542288 holds three)
    void* vt; long a; long b;
    unsigned long v[3];
    unsigned long w[3];
    unsigned char f;
};

struct IUnk {                                      // virtual getter in slot 3 (offset 0x14)
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* Get(unsigned long id);
};

extern unsigned long lbl_805510E0, lbl_805510E4;   // class ids
extern unsigned long lbl_80550FC0, lbl_80550FA8, lbl_80550FE8;
extern ClassDesc lbl_80542260;                     // static class descriptor
extern Entry28 lbl_80542288[3];
extern char lbl_80542300[0x1E4];
extern char lbl_80542540[0x18];
extern unsigned char lbl_805424F0[0x1C];           // singleton object of fn_803C8F28
extern char lbl_805424E4[], lbl_8054250C[], lbl_80542518[], lbl_80542524[], lbl_80542530[], lbl_80542278[];
extern char lbl_8053F428[];
extern void* lbl_8054ED2C;                         // registrar objects (pointer-sized)
extern void* lbl_8054ED30;
extern void* lbl_8054EB84;
extern void* lbl_8054EC98;
extern signed char lbl_8054ED34, lbl_8054ED35, lbl_8054EB9C, lbl_8054EBAE, lbl_8054EC9F;
extern unsigned long lbl_8042DF28[3];
extern char lbl_8049A8C0[], lbl_8049A8A0[], lbl_8049A85C[], lbl_8049A850[], lbl_8049A868[];
extern char lbl_8049CAC8[], lbl_8049A874[], lbl_8049A880[], lbl_8049752C[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_80497488[], lbl_8049C9E0[], lbl_8049A758[];
extern char lbl_80497468[], lbl_804977A0[], lbl_80499198[];
extern char lbl_8054ED28;
extern char lbl_8054D910;
extern short lbl_8054EE68[4];
extern void* (*lbl_8054DA18)(unsigned long, long); // operator new hook
extern void (*lbl_8054DA1C)(void*);                // operator delete hook

extern "C" {
void fn_804012AC(void*);                           // registrar base constructor
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_804008CC(void* self, long del);            // base destructor of the fn_803C8E14 class
void fn_80402030(void*);                           // per-level registration step
void fn_802A5A10(void* p);                         // operator delete
void fn_8040085C(void* obj, long a, long b, long c, char* name);
void* fn_80400B98(void* pool);
void fn_803F0E08(void* table, void* entry);
int __ptmf_test(void*);
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_803B3020(void*);
void fn_8039C75C(void*);
void fn_8039D274(void*);
void fn_803AFB3C(void*);
void fn_803C83EC();
void fn_803C83F4();
void fn_803C8484();
void* fn_803C8E14(void* self, short del);
void* fn_803C8DB4(void* self, short del);
}

// 0x803C87F4: returns the class id (value of lbl_805510E4)
extern "C" unsigned long fn_803C87F4() { return lbl_805510E4; }

// 0x803C87FC / 0x803C8808: address of the static class descriptor
extern "C" void* fn_803C87FC() { return &lbl_80542260; }
extern "C" void* fn_803C8808() { return &lbl_80542260; }

// 0x803C8814: returns the class id (value of lbl_805510E0)
extern "C" unsigned long fn_803C8814() { return lbl_805510E0; }

// 0x803C881C / 0x803C8848: QueryInterface by class id (this or 0)
extern "C" void* fn_803C881C(void* self, unsigned long id) {
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803C8848(void* self, unsigned long id) {
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803C8874: out = (src ? src->Get(lbl_80550FE8) : 0) + 8 applied to the rect *out; returns self
extern "C" Rect4 fn_803C890C(Rect4* r, short* off);
extern "C" void* fn_803C8874(void* self, Rect4* out, IUnk* src) {
    void* p = src ? src->Get(lbl_80550FE8) : 0;
    Rect4 t = fn_803C890C(out, (short*)((char*)p + 8));
    out->a = t.a;
    out->b = t.b;
    out->c = t.c;
    out->d = t.d;
    return self;
}

// 0x803C890C: returns r offset per component: (a,b) by off[0], (c,d) by off[1]
extern "C" Rect4 fn_803C890C(Rect4* r, short* off) {
    Rect4 t;
    short oy = off[1];
    short ox = off[0];
    t.a = r->a + ox;
    t.b = r->b + ox;
    t.c = r->c + oy;
    t.d = r->d + oy;
    return t;
}

// NONMATCHING: 85.7% register allocation of the entry-table copies (r7/r6/r5 spill to 0x8-0x10(r1) in the original, frame 0x30); 3-word copy and counted loop (ctr form) differ in order
// 0x803C8968: static initialiser of the TU (class descriptors, three class kits registered, flags)
extern "C" void fn_803C8968() {
    lbl_80542260.name = lbl_8049A8C0;
    lbl_80542260.idptr = &lbl_8054D910;
    lbl_80542260.p8 = 0;
    lbl_80542260.pC = &lbl_8054ED28;
    lbl_80542260.b10 = 1; lbl_80542260.b11 = 0; lbl_80542260.b12 = 0; lbl_80542260.b13 = 0; lbl_80542260.b14 = 0;
    fn_804012AC(&lbl_8054ED2C);
    lbl_8054ED2C = lbl_80497EA0; fn_80402030(&lbl_8054ED2C);
    lbl_8054ED2C = lbl_80498DE8; fn_80402030(&lbl_8054ED2C);
    lbl_8054ED2C = lbl_8049A838; fn_80402030(&lbl_8054ED2C);
    __register_global_object(&lbl_8054ED2C, (void*)fn_803B3020, lbl_80542278);

    Entry28* e = &lbl_80542288[0];
    e->vt = lbl_8049A8A0;
    e->a = 0;
    e->b = 0;
    unsigned long sp8 = lbl_8042DF28[0];
    unsigned long spC = lbl_8042DF28[1];
    unsigned long sp10 = lbl_8042DF28[2];
    e->v[0] = sp8; e->v[1] = spC; e->v[2] = sp10;
    e->w[0] = sp8; e->w[1] = spC; e->w[2] = sp10;
    e->f = 0;
    e = &lbl_80542288[1];
    e->vt = lbl_8049A8A0;
    e->a = 0x65;
    e->b = 0;
    e->v[0] = ((unsigned long*)lbl_8049A85C)[0]; e->v[1] = ((unsigned long*)lbl_8049A85C)[1]; e->v[2] = ((unsigned long*)lbl_8049A85C)[2];
    e->w[0] = ((unsigned long*)lbl_8049A850)[0]; e->w[1] = ((unsigned long*)lbl_8049A850)[1]; e->w[2] = ((unsigned long*)lbl_8049A850)[2];
    e->f = 0;
    e = &lbl_80542288[2];
    e->vt = lbl_8049A8A0;
    e->a = 0x4A;
    e->b = 0;
    e->v[0] = ((unsigned long*)lbl_8049A868)[0]; e->v[1] = ((unsigned long*)lbl_8049A868)[1]; e->v[2] = ((unsigned long*)lbl_8049A868)[2];
    e->w[0] = sp8; e->w[1] = spC; e->w[2] = sp10;
    e->f = 0;

    char* base = lbl_80542300;
    ((void**)base)[1] = (void*)fn_803C83EC;
    ((void**)base)[2] = (void*)fn_803C83F4;
    ((void**)base)[3] = (void*)fn_803C8484;
    ((void**)lbl_80542300)[0] = lbl_8049CAC8;
    {
        char* p = base + 0xC;
        long n = 0x3A;
        do {
            *(void**)(p + 4) = 0;
            p += 8;
            *(void**)p = 0;
        } while (--n != 0);
    }
    lbl_80542300[0x1E0] = 0;
    lbl_80542300[0x1E1] = 0;
    lbl_80542300[0x1E2] = 0;
    Entry28* p = &lbl_80542288[0];
    Entry28* q = &lbl_80542288[0];
    for (unsigned long i = 0; i < 3; i++) {
        if (p->a != 0) fn_803F0E08(base, q);
        p++;
        q++;
    }

    if (!lbl_8054ED34) {
        char* nm = lbl_8049A8C0 + 7;
        fn_8040085C(lbl_805424F0, 0x10, 0, 0x20, nm);
        *(void**)lbl_805424F0 = lbl_8049A874;
        __register_global_object(lbl_805424F0, (void*)fn_803C8E14, lbl_805424E4);
        lbl_8054ED34 = 1;
    }
    if (!lbl_8054EB9C) {
        char* nm = lbl_8049A8C0 + 7;
        fn_8040085C(lbl_8053F428, 0xC, 0, 0x20, nm);
        *(void**)lbl_8053F428 = lbl_8049752C;
        __register_global_object(lbl_8053F428, (void*)fn_8039C75C, lbl_8054250C);
        lbl_8054EB9C = 1;
    }
    if (!lbl_8054ED35) {
        fn_804012AC(&lbl_8054ED30);
        lbl_8054ED30 = lbl_80497468; fn_80402030(&lbl_8054ED30);
        lbl_8054ED30 = lbl_8049A880; fn_80402030(&lbl_8054ED30);
        __register_global_object(&lbl_8054ED30, (void*)fn_803C8DB4, lbl_80542518);
        lbl_8054ED35 = 1;
    }
    if (!lbl_8054EBAE) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_80542524);
        lbl_8054EBAE = 1;
    }
    if (!lbl_8054EC9F) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80497468; fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80499198; fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_80542530);
        lbl_8054EC9F = 1;
    }
}

// 0x803C8DB4: scalar deleting destructor (registrar-style, one base step)
extern "C" void* fn_803C8DB4(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803C8E14: scalar deleting destructor (base step, then the delete hook)
extern "C" void* fn_803C8E14(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803C8E80: field at +4
extern "C" void* fn_803C8E80(void* self) { return ((void**)self)[1]; }

// 0x803C8E88: flags word (+8) with bit 0x8 if the member pointer at +0xC is set, bit 0x10 if at +0x18
extern "C" unsigned long fn_803C8E88(void* self) {
    unsigned long hi = (__ptmf_test((char*)self + 0x18) != 0) ? 0x10 : 0;
    unsigned long lo = (__ptmf_test((char*)self + 0xC) != 0) ? 0x8 : 0;
    unsigned long w = ((unsigned long*)self)[2];
    return w | (lo | hi);
}

// 0x803C8EF4 / 0x803C8F00: address of a static block
extern "C" void* fn_803C8EF4() { return lbl_80542540; }
extern "C" void* fn_803C8F00() { return lbl_80542540; }

// 0x803C8F0C: zeroes three words
extern "C" void fn_803C8F0C(void* self) {
    unsigned long* p = (unsigned long*)self;
    p[0] = 0; p[1] = 0; p[2] = 0;
}

// 0x803C8F20: returns 0
extern "C" void* fn_803C8F20() { return 0; }

// 0x803C8F28: lazily creates the singleton object at lbl_805424F0 and fills its header
extern "C" void fn_803C8F28() {
    void* o;
    if (lbl_805424F0[8] != 0) {
        o = fn_80400B98(lbl_805424F0);
    } else {
        o = lbl_8054DA18(0x10, 0);
    }
    if (o) {
        void** w = (void**)o;
        w[0] = lbl_80497488;
        w[1] = 0;
        w[0] = lbl_8049C9E0;
        w[0] = lbl_8049A758;
        short* s = (short*)o;
        s[4] = lbl_8054EE68[0];
        s[5] = lbl_8054EE68[1];
        s[6] = lbl_8054EE68[2];
        s[7] = lbl_8054EE68[3];
    }
}

// 0x803C8FCC: byte at +0x24
extern "C" unsigned char fn_803C8FCC(void* self) { return ((unsigned char*)self)[0x24]; }
