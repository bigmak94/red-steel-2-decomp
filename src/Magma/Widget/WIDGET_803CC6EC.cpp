// Magma widget TU (packet D0669), 0x803CC6EC-0x803CD238, speed mode (default "magma" profile, no mode include).
// Vector at object+0x54 (data/size/cap), class-id getters, QueryInterface chains, deleting destructors,
// a six-push constructor and two static initialisers (class descriptor 0x803CCC84/0x803CCC90 and the registrars).

struct WIDGET_Vec { unsigned long* data; unsigned long size; unsigned long cap; };
struct WIDGET_Obj { void* vptr; char pad[0x50]; WIDGET_Vec vec; };      // vec at 0x54

struct ClassDesc {                                                    // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

// Virtual interfaces: slot N is at offset 8 + 4*N (two header words).
struct Iface {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();                                               // offset 0x28
};
struct Iface23 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void* v23(void* a);                                       // offset 0x64
};

struct PtmfObj;
typedef void* (PtmfObj::*PtmfFn2)(void*, void*);
struct PtmfHolderC { char pad[0xc]; PtmfFn2 pm; };
struct PtmfHolder18 { char pad[0x18]; PtmfFn2 pm; };

extern char lbl_8049ABD8[];
extern "C" void fn_803CB6E8(void* self);
extern "C" void fn_803A0C0C(void* vec, void* value, unsigned char* flag);
extern unsigned long lbl_80448A88[];

extern "C" {
void fn_803CB928(void* p, long n);
void fn_803C9168(void* p, long n);
long fn_80400FC8(void* table, void* obj);
void fn_80400E64(void* table, void* obj);
void fn_802A5A10(void* p);
void fn_804012E8(void* self, long del);
void fn_804012AC(void* self);
void fn_80402030(void* self);
void fn_8040085C(void* obj, long a, long b, long c, void* d);
void* fn_80400B98(void* p);
void fn_803F0E08(void* table, void* obj);
void fn_804008CC(void* self, long del);
int __ptmf_test(void* p);
void __register_global_object(void* obj, void* dtor, void* chain);
}

extern void (*lbl_8054DA1C)(void*);                // operator delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, unsigned long);   // operator new hook
extern const unsigned long lbl_80551100, lbl_80551108, lbl_805510E8, lbl_80550F28, lbl_80551370;
extern const unsigned long lbl_80551150, lbl_80550FC0, lbl_80550FA8, lbl_80551274, lbl_80551290;
extern char lbl_80542BF0[];
extern char lbl_80542C60[];
extern char lbl_80542C10[];
extern char lbl_80542BE4[], lbl_80542BD8[], lbl_80542E44[], lbl_80542E50[];
extern ClassDesc lbl_80542BC0;
extern char lbl_8054D928, lbl_8054ED50;
extern void* lbl_8054ED54;
extern void* lbl_8054EB88;
extern char lbl_8053F444[];
extern signed char lbl_8054EB9D, lbl_8054EBAF;
extern char lbl_8049AC98[];
extern unsigned long lbl_8049AC5C[], lbl_8049AC50[];
extern unsigned long lbl_8042DF28[];
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497434[];
extern char lbl_8049CAC8[], lbl_8049AC68[], lbl_8049AC78[], lbl_80497538[], lbl_80497468[], lbl_804977C0[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497F70[];
extern char lbl_8049A988[], lbl_8049AB28[], lbl_8049AC38[];
extern "C" {
void fn_8039C80C();
void fn_8039D30C();
void* fn_803CD0E4(void* self, short del);
}

// 0x803CC6EC: class id getter
extern "C" unsigned long fn_803CC6EC() { return lbl_80551100; }

// 0x803CC6F4: constructor (base ctor, vtable, six pushes into the vector at 0x54)
struct WIDGET_Flag { unsigned char b; char pad[3]; };       // a 4-byte stack slot per local
#define WIDGET_PUSH(K) \
    do { \
        unsigned long n = o->vec.size; \
        if (n < o->vec.cap) { \
            unsigned long m = n + 1; \
            o->vec.size = m; \
            unsigned long idx = m - 1; \
            o->vec.data[idx] = lbl_80448A88[K]; \
        } else { \
            WIDGET_Flag f; \
            f.b = 0; \
            fn_803A0C0C(&o->vec, &lbl_80448A88[K], &f.b); \
        } \
    } while (0)

extern "C" void* fn_803CC6F4(void* self) {
    WIDGET_Obj* o = (WIDGET_Obj*)self;
    fn_803CB6E8(self);
    o->vptr = lbl_8049ABD8;
    WIDGET_PUSH(6);
    WIDGET_PUSH(7);
    WIDGET_PUSH(8);
    WIDGET_PUSH(9);
    WIDGET_PUSH(10);
    WIDGET_PUSH(11);
    return self;
}

// 0x803CC940 / 0x803CC960: thunks, a virtual call of slot 23 on the second argument
extern "C" void* fn_803CC940(void* a, Iface23* b) { return b->v23(a); }
// 0x803CC95C / 0x803CC97C: empty functions
extern "C" void fn_803CC95C() {}
extern "C" void* fn_803CC960(void* a, Iface23* b) { return b->v23(a); }
extern "C" void fn_803CC97C() {}

// 0x803CC980: deleting destructor (no base)
extern "C" void* fn_803CC980(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803CC9C4 / 0x803CC9D0: address of the static object
extern "C" void* fn_803CC9C4() { return lbl_80542C60; }
extern "C" void* fn_803CC9D0() { return lbl_80542C60; }

// 0x803CC9DC: take a reference to a new object (keyed by the ids of two objects)
struct WIDGET_Ref { void* vptr; unsigned long refs; void* f8; };
extern "C" void fn_803CC9DC(WIDGET_Ref** out, WIDGET_Obj* ctx, Iface* x) {
    void* p = x->v8();
    unsigned long id = (p == 0) ? lbl_80551274 : *(unsigned long*)p;
    WIDGET_Ref* o;
    if (((unsigned char*)lbl_8053F444)[8] != 0) {
        o = (WIDGET_Ref*)fn_80400B98(lbl_8053F444);
    } else {
        o = (WIDGET_Ref*)lbl_8054DA18(12, 0);
    }
    if (o) {
        unsigned long v = ctx->vec.data[id];
        o->vptr = lbl_80497488;
        o->refs = 0;
        o->vptr = lbl_8049C9E0;
        o->vptr = lbl_80497434;
        o->f8 = (void*)v;
    }
    *out = o;
    if (o) o->refs = o->refs + 1;
}

// 0x803CCACC: this->vec[id(x)] = id(y)
extern "C" void fn_803CCACC(WIDGET_Obj* self, Iface* a, Iface* b) {
    void* p1 = b->v8();
    unsigned long id1 = (p1 == 0) ? lbl_80551274 : *(unsigned long*)p1;
    void* p2 = a->v8();
    unsigned long id2 = (p2 == 0) ? lbl_80551290 : *(unsigned long*)p2;
    self->vec.data[id1] = id2;
}

// 0x803CCB64: destructor of the vector class (member destruction + pool free)
extern "C" void* fn_803CCB64(void* self, short del) {
    if (self) {
        if (self) {
            fn_803CB928((char*)self + 0x54, -1);
            fn_803C9168(self, 0);
        }
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80542BF0, self)) {
                fn_80400E64(lbl_80542BF0, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x803CCC0C: deleting destructor (seven base levels)
extern "C" void* fn_803CCC0C(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) { if (self) { if (self) { if (self) { if (self) {
            fn_804012E8(self, 0);
        } } } } } } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803CCC84 / 0x803CCC90: address of the class descriptor
extern "C" void* fn_803CCC84() { return &lbl_80542BC0; }
extern "C" void* fn_803CCC90() { return &lbl_80542BC0; }

// 0x803CCC9C: class id getter
extern "C" unsigned long fn_803CCC9C() { return lbl_80551108; }

// 0x803CCCA4 / 0x803CCD0C: QueryInterface by class id (self or 0)
extern "C" void* fn_803CCCA4(void* self, unsigned long id) {
    if (id == lbl_80551108) return self;
    if (id == lbl_80551100) return self;
    if (id == lbl_805510E8) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803CCD0C(void* self, unsigned long id) {
    if (id == lbl_80551108) return self;
    if (id == lbl_80551100) return self;
    if (id == lbl_805510E8) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803CCD74: static initialiser (class descriptor, two registrar objects, the zeroed table, two dtors)
// NONMATCHING: 89.1% speed mode unrolls the 58-iteration zeroing loop (the original keeps a bdnz loop with stwu);
// register allocation and argument scheduling of the copied tables differ (logic verified block by block)
struct Blob10 {
    void* vptr; unsigned long f04, f08, f0c, f10, f14, f18, f1c, f20;
    unsigned char b24; void* f28; unsigned long f2c, f30, f34, f38, f3c, f40, f44, f48;
    unsigned char b4c;
};
struct Obj60 {
    void* vptr; unsigned long f04, f08, f0c; char pad[0x1d0];
    unsigned char b1e0, b1e1, b1e2;
};
extern "C" void fn_803CCD74() {
    lbl_80542BC0.name = (const char*)(lbl_8049AC98 + 0x14);
    lbl_80542BC0.idptr = &lbl_8054D928;
    lbl_80542BC0.p8 = 0;
    lbl_80542BC0.pC = &lbl_8054ED50;
    lbl_80542BC0.b10 = 1; lbl_80542BC0.b11 = 0; lbl_80542BC0.b12 = 0;
    lbl_80542BC0.b13 = 0; lbl_80542BC0.b14 = 0;

    fn_804012AC(&lbl_8054ED54);
    lbl_8054ED54 = lbl_80497EA0; fn_80402030(&lbl_8054ED54);
    lbl_8054ED54 = lbl_80498DE8; fn_80402030(&lbl_8054ED54);
    lbl_8054ED54 = lbl_8049B1A8; fn_80402030(&lbl_8054ED54);
    lbl_8054ED54 = lbl_80497E88; fn_80402030(&lbl_8054ED54);
    lbl_8054ED54 = lbl_80497F70; fn_80402030(&lbl_8054ED54);
    lbl_8054ED54 = lbl_8049A988; fn_80402030(&lbl_8054ED54);
    lbl_8054ED54 = lbl_8049AB28; fn_80402030(&lbl_8054ED54);
    lbl_8054ED54 = lbl_8049AC38; fn_80402030(&lbl_8054ED54);
    __register_global_object(&lbl_8054ED54, (void*)fn_803CCC0C, lbl_80542BD8);

    fn_8040085C(lbl_80542BF0, 0x60, 1, 0, 0);
    *(void**)lbl_80542BF0 = lbl_8049AC68;
    __register_global_object(lbl_80542BF0, (void*)fn_803CD0E4, lbl_80542BE4);

    *(void**)lbl_80542C10 = lbl_8049AC78;
    Blob10* q = (Blob10*)lbl_80542C10;
    q->f04 = 0; q->f08 = 0;
    unsigned long* t = lbl_8042DF28;
    unsigned long a = t[0], b = t[1];
    q->f0c = a; q->f10 = b;
    unsigned long c = t[2];
    q->f14 = c; q->f18 = a; q->f1c = b; q->f20 = c;
    q->b24 = 0;
    q->f28 = lbl_8049AC78; q->f2c = 0x6c; q->f30 = 0;
    unsigned long* t2 = lbl_8049AC5C;
    unsigned long d = t2[0];
    q->f34 = d; q->f38 = t2[1]; q->f3c = t2[2];
    unsigned long* t3 = lbl_8049AC50;
    unsigned long g = t3[0];
    q->f40 = g; q->f44 = t3[1]; q->f48 = t3[2];
    q->b4c = 0;

    Obj60* o = (Obj60*)lbl_80542C60;
    o->f04 = 0; o->f08 = 0; o->f0c = 0;
    o->vptr = lbl_8049CAC8;
    char* p = (char*)o + 0xc;
    unsigned long cnt = 0x3a;
    while (cnt--) {
        *(unsigned long*)(p + 4) = 0;
        p += 8;
        *(unsigned long*)p = 0;
    }
    o->b1e0 = 0; o->b1e1 = 0; o->b1e2 = 0;

    unsigned long i;
    Blob10* r = (Blob10*)lbl_80542C10;
    Blob10* r2 = r;
    for (i = 0; i < 2; i++) {
        if (r->f04) fn_803F0E08(o, r2);
        r = (Blob10*)((char*)r + 0x28);
        r2 = (Blob10*)((char*)r2 + 0x28);
    }

    if (lbl_8054EB9D == 0) {
        fn_8040085C(lbl_8053F444, 12, 0, 0x20, lbl_8049AC98 + 0x1d);
        *(void**)lbl_8053F444 = lbl_80497538;
        __register_global_object(lbl_8053F444, (void*)fn_8039C80C, lbl_80542E44);
        lbl_8054EB9D = 1;
    }
    if (lbl_8054EBAF == 0) {
        fn_804012AC(&lbl_8054EB88);
        lbl_8054EB88 = lbl_80497468; fn_80402030(&lbl_8054EB88);
        lbl_8054EB88 = lbl_804977C0; fn_80402030(&lbl_8054EB88);
        __register_global_object(&lbl_8054EB88, (void*)fn_8039D30C, lbl_80542E50);
        lbl_8054EBAF = 1;
    }
}

// 0x803CD0E4: deleting destructor (pool-or-delete)
extern "C" void* fn_803CD0E4(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803CD150: word at +4
extern "C" void* fn_803CD150(void* self) { return *(void**)((char*)self + 4); }

// 0x803CD158: word at +8 with two bits from pointer-to-member tests at +0x18 and +0xc
extern "C" unsigned long fn_803CD158(char* self) {
    unsigned long m1 = __ptmf_test(self + 0x18) ? 0x10 : 0;
    unsigned long m2 = __ptmf_test(self + 0xc) ? 0x8 : 0;
    unsigned long f8 = *(unsigned long*)(self + 8);
    return f8 | (m2 | m1);
}

// 0x803CD1C4: byte at +0x24
extern "C" unsigned char fn_803CD1C4(void* self) { return *((unsigned char*)self + 0x24); }

// 0x803CD1CC: call a pointer-to-member at holder+0xc on obj with two arguments (tail)
// NONMATCHING: 99.6% the original calls the runtime helper fn_802A61B4 for this pointer-to-member call; the compiler emits __ptmf_scall
extern "C" void* fn_803CD1CC(void* obj, PtmfHolderC* h, void* a, void* b) {
    return (((PtmfObj*)obj)->*(h->pm))(a, b);
}

// 0x803CD200: call a pointer-to-member at holder+0x18 on obj with two arguments
extern "C" void* fn_803CD200(PtmfHolder18* h, void* obj, void* a, void* b) {
    return (((PtmfObj*)obj)->*(h->pm))(a, b);
}
