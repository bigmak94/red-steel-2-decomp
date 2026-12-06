// Magma widget TU (packet D0668), 0x803CBF04-0x803CC6EC, speed mode (default "magma" profile, no mode include).
// Vector at object+0x54 (data/size/cap), class-id getters, QueryInterface chains, deleting destructors,
// two pointer-to-member wrappers and the static initialiser (class objects, registrars, chains).

struct WIDGET_Vec { void* data; unsigned long size; unsigned long cap; };
struct WIDGET_Obj { void* vptr; char pad[0x50]; WIDGET_Vec vec; };      // vec at 0x54

struct W68Iface {                                                       // virtual slot N is at offset 8 + 4*N
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();                                                 // offset 0x28
};

struct Tri { unsigned long a, b, c; };
struct Ent28 {                                                          // 0x28-byte entry
    void* vt; unsigned long w4; unsigned long w8;
    Tri ta; Tri tb;
    unsigned char b24;
};
struct Obj18 { void* vt; void* p4; unsigned long w8; void* p12; unsigned char b10, b11, b12, b13, b14; };

struct PMF_T { void method(long, long); };
typedef void (PMF_T::*PMF_T2)(long, long);

extern unsigned long lbl_80551278, lbl_80551290;                       // fallback ids for null virtual results
extern unsigned long lbl_80551100, lbl_805510E8, lbl_80550F28, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern void (*lbl_8054DA1C)(void*);                                    // Magma delete hook
extern char lbl_80542950[], lbl_80542920[], lbl_805429C0[], lbl_80542970[], lbl_80542938[], lbl_80542944[];
extern char lbl_8054D920, lbl_8054ED48;
extern char lbl_80542BA4[], lbl_80542BB0[], lbl_8053F444[];
extern char lbl_8049AB88[], lbl_8049AB58[], lbl_8049AB68[], lbl_8049AB4C[], lbl_8049AB40[], lbl_8049CAC8[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497F70[], lbl_8049A988[], lbl_8049AB28[];
extern char lbl_80497538[], lbl_80497468[], lbl_804977C0[];
extern Tri lbl_8042DF28;
extern void* lbl_8054ED4C;                                             // registrar objects (vptr-only)
extern void* lbl_8054EB88;
extern signed char lbl_8054EB9D, lbl_8054EBAF;

extern "C" {
void* fn_803CC074(void* self, short del);
void* fn_803CC598(void* self, short del);
void fn_803C9168(void* self, long del);                                // base destructor of the vector class
void fn_803A1278(void* a, void* buf, unsigned char* flag);             // vector helper (clear/resize)
long fn_80400FC8(void* pool, void* obj);                               // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);                               // pool: release obj
void fn_804008CC(void* self, long del);                                // base destructor of the 0x10-byte object
void fn_803F0E08(void* a, void* b);
void fn_8040085C(void* obj, long size, long count, long a, void* c);   // array constructor
void fn_804012AC(void*);                                               // registrar base constructor
void fn_80402030(void*);                                               // per-level registration step
void fn_804012E8(void* self, long del);                                // registrar base destructor
void fn_802A5A10(void* p);                                             // operator delete
void fn_8039C80C(void*);                                               // registrar destructor (class 0x803F...)
void fn_8039D30C(void*);


void* __register_global_object(void* obj, void* dtor, void* chain);
long __ptmf_test(void* p);
}

// 0x803CBF04: copies the value found through two virtual getters (slot 8) into vec.data[index]
extern "C" void fn_803CBF04(WIDGET_Obj* self, W68Iface* a, W68Iface* c) {
    unsigned long idx;
    unsigned long val;
    void* p = c->v8();
    if (p == 0) idx = lbl_80551278; else idx = *(unsigned long*)p;
    void* q = a->v8();
    if (q == 0) val = lbl_80551290; else val = *(unsigned long*)q;
    ((unsigned long*)self->vec.data)[idx] = val;
}

// 0x803CBF9C: deleting destructor of the vector class (clears data, base dtor, delete via pool or hook)
extern "C" void* fn_803CBF9C(WIDGET_Obj* self, short del) {
    if (self) {
        WIDGET_Vec* v = &self->vec;
        if (v) if (v) if (v) if (v) if (v) {
            if (v->data) {
                v->size = v->size - ((WIDGET_Vec*)v)->size;
                lbl_8054DA1C(v->data);
            }
        }
        fn_803C9168(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80542950, self)) fn_80400E64(lbl_80542950, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803CC074: registrar destructor (seven levels: nested null checks around the base destructor, then the delete)
extern "C" void* fn_803CC074(void* self, short del) {
    if (self) {
        if (self) if (self) if (self) if (self) if (self) if (self) {
            fn_804012E8(self, 0);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803CC0E8: clears a vector (size, data freed through the Magma hook, cap) then calls the helper with a flag byte
// (the size clear is written with two different AST operands: the same-expression form folds to li 0 in speed mode)
extern "C" void fn_803CC0E8(WIDGET_Vec* self, void* unused, void* buf) {
    self->size = self->size - ((WIDGET_Vec*)self)->size;
    if (self->data) {
        lbl_8054DA1C(self->data);
        self->data = 0;
        self->cap = 0;
    }
    unsigned char flag = 0;
    fn_803A1278(self, buf, &flag);
}

// 0x803CC164 / 0x803CC170: address of the 0x18-byte static object
extern "C" void* fn_803CC164() { return lbl_80542920; }
extern "C" void* fn_803CC170() { return lbl_80542920; }

// 0x803CC17C: class id of the object
extern "C" unsigned long fn_803CC17C() { return lbl_80551100; }

// 0x803CC184 / 0x803CC1E0: QueryInterface by class id (this or 0)
extern "C" void* fn_803CC184(void* self, unsigned long id) {
    if (id == lbl_80551100) return self;
    if (id == lbl_805510E8) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803CC1E0(void* self, unsigned long id) {
    if (id == lbl_80551100) return self;
    if (id == lbl_805510E8) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// ---- 0x803CC23C: static initialiser of the TU (0x18 object, registrars, 2 x 0x28 entries, a 0x1D0 zeroed object)
// NONMATCHING: 90.7% the zero loop is a bdnz loop (58 iterations, two stores each) in the original; the do-while here
// does not use ctr (a counted for loop is unrolled by speed mode), and the register assignment of the entry loop differs
extern "C" void fn_803CC23C() {
    *(void**)lbl_80542920 = lbl_8049AB88 + 0x14;
    void* p4v = (void*)&lbl_8054D920;
    Obj18* o = (Obj18*)lbl_80542920;
    o->p4 = p4v;
    o->w8 = 0;
    o->p12 = (void*)&lbl_8054ED48;
    o->b10 = 1; o->b11 = 0; o->b12 = 0; o->b13 = 0; o->b14 = 0;
    fn_804012AC(&lbl_8054ED4C);
    lbl_8054ED4C = lbl_80497EA0; fn_80402030(&lbl_8054ED4C);
    lbl_8054ED4C = lbl_80498DE8; fn_80402030(&lbl_8054ED4C);
    lbl_8054ED4C = lbl_8049B1A8; fn_80402030(&lbl_8054ED4C);
    lbl_8054ED4C = lbl_80497E88; fn_80402030(&lbl_8054ED4C);
    lbl_8054ED4C = lbl_80497F70; fn_80402030(&lbl_8054ED4C);
    lbl_8054ED4C = lbl_8049A988; fn_80402030(&lbl_8054ED4C);
    lbl_8054ED4C = lbl_8049AB28; fn_80402030(&lbl_8054ED4C);
    __register_global_object(&lbl_8054ED4C, (void*)fn_803CC074, lbl_80542938);

    fn_8040085C(lbl_80542950, 0x60, 1, 0, 0);
    *(void**)lbl_80542950 = lbl_8049AB58;
    __register_global_object(lbl_80542950, (void*)fn_803CC598, lbl_80542944);

    *(void**)lbl_80542970 = lbl_8049AB68;
    Ent28* e = (Ent28*)lbl_80542970;
    e->w4 = 0;
    e->w8 = 0;
    {
        Tri* s = &lbl_8042DF28;
        unsigned long a = s->a;
        unsigned long b = s->b;
        e->ta.a = a;
        e->ta.b = b;
        unsigned long c = s->c;
        e->ta.c = c;
        e->tb.a = a;
        e->tb.b = b;
        e->tb.c = c;
    }
    e->b24 = 0;
    e[1].vt = lbl_8049AB68;
    e[1].w4 = 0x6b;
    e[1].w8 = 0;
    {
        Tri* s = (Tri*)lbl_8049AB4C;
        unsigned long a = s->a;
        unsigned long b = s->b;
        e[1].ta.a = a;
        e[1].ta.b = b;
        unsigned long c = s->c;
        e[1].ta.c = c;
    }
    {
        Tri* s = (Tri*)lbl_8049AB40;
        unsigned long a = s->a;
        unsigned long b = s->b;
        e[1].tb.a = a;
        e[1].tb.b = b;
        unsigned long c = s->c;
        e[1].tb.c = c;
    }
    e[1].b24 = 0;

    // the 0x1D0-byte zeroed object at lbl_805429C0 (vptr, three words, then 58 double-word stores)
    unsigned long* z = (unsigned long*)lbl_805429C0;
    z[1] = 0;
    z[2] = 0;
    z[3] = 0;
    *(void**)lbl_805429C0 = lbl_8049CAC8;
    {
        unsigned long* w = (unsigned long*)((char*)z + 0xc);
        unsigned long n = 0x3a;
        do { w[1] = 0; w += 2; w[0] = 0; } while (--n);
    }
    lbl_805429C0[0x1e0] = 0;
    lbl_805429C0[0x1e1] = 0;
    lbl_805429C0[0x1e2] = 0;
    {
        Ent28* p = (Ent28*)lbl_80542970;
        Ent28* q = (Ent28*)lbl_80542970;
        for (unsigned long i = 0; i < 2; i++) {
            if (p->w4) fn_803F0E08(z, q);
            p++; q++;
        }
    }

    if (!lbl_8054EB9D) {
        fn_8040085C(lbl_8053F444, 0xc, 0, 0x20, lbl_8049AB88 + 0x1b);
        *(void**)lbl_8053F444 = lbl_80497538;
        __register_global_object(lbl_8053F444, (void*)fn_8039C80C, lbl_80542BA4);
        lbl_8054EB9D = 1;
    }
    if (!lbl_8054EBAF) {
        fn_804012AC(&lbl_8054EB88);
        lbl_8054EB88 = lbl_80497468; fn_80402030(&lbl_8054EB88);
        lbl_8054EB88 = lbl_804977C0; fn_80402030(&lbl_8054EB88);
        __register_global_object(&lbl_8054EB88, (void*)fn_8039D30C, lbl_80542BB0);
        lbl_8054EBAF = 1;
    }
}

// 0x803CC598: scalar deleting destructor (base fn_804008CC, delete through the Magma hook)
extern "C" void* fn_803CC598(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803CC604: word at +4
extern "C" void* fn_803CC604(void* self) { return *(void**)((char*)self + 4); }

// 0x803CC60C: word at +8 with two bits from pointer-to-member tests at +0x18 and +0xc
extern "C" unsigned long fn_803CC60C(char* self) {
    unsigned long m1 = __ptmf_test(self + 0x18) ? 0x10 : 0;
    unsigned long m2 = __ptmf_test(self + 0xc) ? 0x8 : 0;
    unsigned long f8 = *(unsigned long*)(self + 8);
    return f8 | (m2 | m1);
}

// 0x803CC678: byte at +0x24
extern "C" unsigned char fn_803CC678(void* self) { return *((unsigned char*)self + 0x24); }

// 0x803CC680: calls the pmf stored at holder+0xC on obj with (a, b)
// NONMATCHING: 99.6% the original calls fn_802A61B4 (__ptmf_scall4, the 4-byte-pmf helper), this build calls __ptmf_scall
extern "C" void fn_803CC680(PMF_T* obj, void* holder, long a, long b) {
    (obj->*(*(PMF_T2*)((char*)holder + 0xC)))(a, b);
}

// 0x803CC6B4: calls the pmf stored at self+0x18 on obj with (a, b) (runtime __ptmf_scall)
extern "C" void fn_803CC6B4(void* self, PMF_T* obj, long a, long b) {
    (obj->*(*(PMF_T2*)((char*)self + 0x18)))(a, b);
}
