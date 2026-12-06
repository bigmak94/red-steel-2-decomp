#pragma use_lmw_stmw off
// Magma font objects (packet D0706): allocate-or-construct factories over the Magma allocator
// (a gate byte at +8 of a static object selects fn_80400B98 or the Magma allocation hook lbl_8054DA18),
// the class vptr stores of each font class, and two token dispatchers. Speed mode (default "magma" profile).

struct Gate { char pad[8]; unsigned char on; };          // static allocator gate (byte at +8)
extern Gate lbl_80543CF8, lbl_80544660, lbl_8053F710, lbl_8053F7B0, lbl_8053F878, lbl_8053F828, lbl_8053F918;
extern Gate lbl_8053F968, lbl_8053F8C8, lbl_80541AE0, lbl_80540B88, lbl_80541278, lbl_805411D8, lbl_80540AE8;
extern Gate lbl_80540B38, lbl_8054CE00, lbl_80541228, lbl_80540728, lbl_8053F760, lbl_8053F9B8;
extern void* (*lbl_8054DA18)(unsigned long, long);      // Magma allocation hook (size, 0)

extern char lbl_804980E0[], lbl_80498368[], lbl_804982C8[], lbl_80498480[], lbl_80498510[], lbl_804983E8[];
extern char lbl_80498158[], lbl_804985A8[], lbl_804997D0[], lbl_80499D18[];
extern unsigned long lbl_80550F38, lbl_80550F48, lbl_80550F58, lbl_80550F50, lbl_80550F68, lbl_80550F70;
extern unsigned long lbl_80550F60, lbl_80550F40, lbl_80550F78;
extern unsigned long lbl_80550FF8, lbl_80551018, lbl_80551020, lbl_80551028, lbl_80551030, lbl_80551058;
extern unsigned long lbl_80551060, lbl_80551068, lbl_80551070, lbl_80551090, lbl_805510B0, lbl_805510E0, lbl_80551480;
extern long lbl_8054EB30;

extern "C" {
void* fn_80400B98(void* gate);                           // allocate through the gate object
void* fn_803D7D38(void* self);
void fn_803D9484(void* self, long arg);
void* fn_803DF570(void* self);
void fn_803A5D40(long arg);
void fn_803E2984(unsigned long* stack, long n);
void fn_803A1CEC(void* self);                             // base constructor of the font classes
void fn_803A1D54(void* self, unsigned long x);
void* fn_803EA1BC(void* a, void* b);
void fn_803C2B98(void* self);
void fn_803B5334(void* self);
void fn_803BAF60(void* self);
void fn_803BA7B4(void* self);
void fn_803B447C(void* self);
void fn_8041C01C(void* self);
void fn_803B08EC(void* self);
}

struct Disp1 {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4(); virtual void* v5(); virtual void* v6(); virtual void* v7();
    virtual void* v8(); virtual void* v9(); virtual void* v10(); virtual void* v11(); virtual void* v12(); virtual void* v13(); virtual void* v14(); virtual void* v15();
    virtual void* v16(); virtual void* v17(); virtual void* v18(); virtual void* v19(); virtual void* v20(); virtual void* v21(); virtual void* v22(); virtual void* v23();
    virtual void* v24(); virtual void* v25(); virtual void* v26(); virtual void* v27(); virtual void* v28(); virtual void* v29(); virtual void* v30(); virtual void* v31();
    virtual void* v32(); virtual void* v33(); virtual void* v34(); virtual void* v35(); virtual void* v36(); virtual void* v37(); virtual void* v38(); virtual void* v39();
    virtual void* v40(); virtual void* v41();
};

struct Disp2 {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4(); virtual void* v5(); virtual void* v6(); virtual void* v7();
    virtual void* v8(); virtual void* v9(); virtual void* v10(); virtual void* v11(); virtual void* v12(); virtual void* v13(); virtual void* v14(); virtual void* v15();
    virtual void* v16(); virtual void* v17(); virtual void* v18(); virtual void* v19(); virtual void* v20(); virtual void* v21(); virtual void* v22(); virtual void* v23();
    virtual void* v24(); virtual void* v25(); virtual void* v26(); virtual void* v27(); virtual void* v28(); virtual void* v29(); virtual void* v30(); virtual void* v31();
    virtual void* v32(); virtual void* v33(); virtual void* v34(); virtual void* v35(); virtual void* v36(); virtual void* v37(); virtual void* v38(); virtual void* v39();
    virtual void* v40(); virtual void* v41(); virtual void* v42(); virtual void* v43(); virtual void* v44(); virtual void* v45(); virtual void* v46(); virtual void* v47();
    virtual void* v48(); virtual void* v49(); virtual void* v50(); virtual void* v51(); virtual void* v52(); virtual void* v53(); virtual void* v54(); virtual void* v55();
    virtual void* v56();
};

struct Item { virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4();
    virtual void* v5(); virtual void* v6(); virtual void* v7(); virtual void* v8(); virtual void v9(void* arg);
    char pad[4]; void* f8; };

// 0x803EAA94: allocate (0x44), run the class constructor when allocated, then fn_803D9484 on the result
extern "C" void* fn_803EAA94(void* self, long arg) {
    void* p;
    if (lbl_80543CF8.on != 0) p = fn_80400B98(&lbl_80543CF8);
    else p = lbl_8054DA18(0x44, 0);
    void* r = p;
    if (p != 0) r = fn_803D7D38(p);
    fn_803D9484(r, arg);
    return r;
}

// 0x803EAB18: same shape with another gate and constructor
extern "C" void* fn_803EAB18(void* self, long arg) {
    void* p;
    if (lbl_80544660.on != 0) p = fn_80400B98(&lbl_80544660);
    else p = lbl_8054DA18(0x44, 0);
    void* r = p;
    if (p != 0) r = fn_803DF570(p);
    fn_803D9484(r, arg);
    return r;
}

// 0x803EAB9C: tail call with a static argument
extern "C" void fn_803EAB9C() { fn_803A5D40(lbl_8054EB30); }

// 0x803EABA4: token dispatch over a stack {tok, a, v[15], n, 1, -1}: the top token v[n-1] selects virtual slot
// 0x8C..0xAC of self; no match refills the stack with fn_803E2984 and loops. Returns 0 when the stack is empty.
// NONMATCHING: 96.5% register assignment of the keys and a constant placement (logic verified block by block)
extern "C" void* fn_803EABA4(void* self, unsigned long arg) {
    struct Stk { unsigned long tok; unsigned long a; unsigned long v[15]; long n; long k1; long km1; };
    Disp1* d = (Disp1*)self;
    Stk s;
    unsigned long k0 = lbl_80550F38;
    s.tok = k0;
    s.a = arg;
    s.k1 = 1;
    s.km1 = -1;
    s.v[0] = arg;
    long i = 0; i++;
    s.n = s.n = i;;
    unsigned long* v = s.v;
    unsigned long k1 = lbl_80550F48;
    unsigned long k2 = lbl_80550F58;
    unsigned long k3 = lbl_80550F50;
    unsigned long k4 = lbl_80550F68;
    unsigned long k5 = lbl_80550F70;
    unsigned long k6 = lbl_80550F60;
    unsigned long k7 = lbl_80550F40;
    unsigned long k8 = lbl_80550F78;
    long n = s.n;
    while (n != 0) {
        unsigned long t = *(unsigned long*)((char*)v + (n - 1) * 4);
        if (t == k0) return d->v33();
        if (t == k1) return d->v34();
        if (t == k2) return d->v35();
        if (t == k3) return d->v36();
        if (t == k4) return d->v37();
        if (t == k5) return d->v38();
        if (t == k6) return d->v39();
        if (t == k7) return d->v40();
        if (t == k8) return d->v41();
        fn_803E2984((unsigned long*)&s.tok, 1);
        n = s.n;
    }
    return 0;
}


// 0x803EAD70: font class
// NONMATCHING: 96.7% the original reuses the lis register of the vtable address as the second argument (r4 = 0x804A0000) with a member at +4 (vptr store, then a constructor call on +4)
extern "C" void* fn_803EAD70() {
    void* p;
    if (lbl_8053F710.on != 0) p = fn_80400B98(&lbl_8053F710);
    else p = lbl_8054DA18(0x10, 0);
    if (p != 0) {
        *(void**)p = lbl_804980E0;
        fn_803A1D54((char*)p + 4, (unsigned long)lbl_804980E0 & 0xFFFF0000);
    }
    return p;
}

// 0x803EADE8: plain object (0x1C), base constructor only
extern "C" void fn_803EADE8() {
    void* p;
    if (lbl_8053F7B0.on != 0) p = fn_80400B98(&lbl_8053F7B0);
    else p = lbl_8054DA18(0x1C, 0);
    if (p != 0) fn_803A1CEC(p);
}

// 0x803EAE40: base constructor, then vptr 80498368
extern "C" void* fn_803EAE40() {
    void* p;
    if (lbl_8053F878.on != 0) p = fn_80400B98(&lbl_8053F878);
    else p = lbl_8054DA18(0x1C, 0);
    if (p != 0) {
        fn_803A1CEC(p);
        *(void**)p = lbl_80498368;
    }
    return p;
}

// 0x803EAEBC: base constructor, then two vptr stores (80498368, 804982C8)
extern "C" void* fn_803EAEBC() {
    void* p;
    if (lbl_8053F828.on != 0) p = fn_80400B98(&lbl_8053F828);
    else p = lbl_8054DA18(0x1C, 0);
    if (p != 0) {
        fn_803A1CEC(p);
        *(void**)p = lbl_80498368;
        *(void**)p = lbl_804982C8;
    }
    return p;
}

// 0x803EAF44: base constructor, vptr 80498368 then 80498480
extern "C" void* fn_803EAF44() {
    void* p;
    if (lbl_8053F918.on != 0) p = fn_80400B98(&lbl_8053F918);
    else p = lbl_8054DA18(0x1C, 0);
    if (p != 0) {
        fn_803A1CEC(p);
        *(void**)p = lbl_80498368;
        *(void**)p = lbl_80498480;
    }
    return p;
}

// 0x803EAFCC: base constructor, vptr 80498368, 804982C8, 80498510
extern "C" void* fn_803EAFCC() {
    void* p;
    if (lbl_8053F968.on != 0) p = fn_80400B98(&lbl_8053F968);
    else p = lbl_8054DA18(0x1C, 0);
    if (p != 0) {
        fn_803A1CEC(p);
        *(void**)p = lbl_80498368;
        *(void**)p = lbl_804982C8;
        *(void**)p = lbl_80498510;
    }
    return p;
}

// 0x803EB060: base constructor, vptr 80498368, 804982C8, 804983E8
extern "C" void* fn_803EB060() {
    void* p;
    if (lbl_8053F8C8.on != 0) p = fn_80400B98(&lbl_8053F8C8);
    else p = lbl_8054DA18(0x1C, 0);
    if (p != 0) {
        fn_803A1CEC(p);
        *(void**)p = lbl_80498368;
        *(void**)p = lbl_804982C8;
        *(void**)p = lbl_804983E8;
    }
    return p;
}

// 0x803EB0F4: base constructor, vptr 80498368, 804982C8, 80498158
extern "C" void* fn_803EB0F4() {
    void* p;
    if (lbl_8053F760.on != 0) p = fn_80400B98(&lbl_8053F760);
    else p = lbl_8054DA18(0x1C, 0);
    if (p != 0) {
        fn_803A1CEC(p);
        *(void**)p = lbl_80498368;
        *(void**)p = lbl_804982C8;
        *(void**)p = lbl_80498158;
    }
    return p;
}

// 0x803EB188: base constructor, vptr 80498368, 804982C8, 804985A8
extern "C" void* fn_803EB188() {
    void* p;
    if (lbl_8053F9B8.on != 0) p = fn_80400B98(&lbl_8053F9B8);
    else p = lbl_8054DA18(0x1C, 0);
    if (p != 0) {
        fn_803A1CEC(p);
        *(void**)p = lbl_80498368;
        *(void**)p = lbl_804982C8;
        *(void**)p = lbl_804985A8;
    }
    return p;
}

// 0x803EB21C: token dispatch like fn_803EABA4 over 12 slots (0xBC..0xE8) of self; the result r gets a sub-object at
// +8 (fn_803EA1BC of self and the sub-object of r slot 0), then its slot 0x2C is called with r
// NONMATCHING: 94.9% register assignment of the stack machine (self in r30, result in r31 in the original)
extern "C" void* fn_803EB21C(void* self, unsigned long arg) {
    struct Stk { unsigned long tok; unsigned long a; unsigned long v[15]; long n; long k1; long km1; };
    void* r = 0;
    Stk s;
    s.tok = lbl_805510E0;
    s.a = arg;
    s.v[0] = arg;
    s.k1 = 1;
    s.km1 = -1;
    s.n = 1;
    unsigned long* v = s.v;
    unsigned long k0 = lbl_80551030;
    unsigned long k1 = lbl_805510B0;
    unsigned long k2 = lbl_80551070;
    unsigned long k3 = lbl_80551060;
    unsigned long k4 = lbl_80551020;
    unsigned long k5 = lbl_80551028;
    unsigned long k6 = lbl_80551068;
    unsigned long k7 = lbl_80550FF8;
    unsigned long k8 = lbl_80551018;
    unsigned long k9 = lbl_80551058;
    unsigned long k10 = lbl_80551090;
    unsigned long k11 = lbl_80551480;
    Disp2* d = (Disp2*)self;
    long n = s.n;
    while (n != 0) {
        unsigned long t = v[n - 1];
        if (t == k0) { r = d->v45(); break; }
        if (t == k1) { r = d->v46(); break; }
        if (t == k2) { r = d->v47(); break; }
        if (t == k3) { r = d->v48(); break; }
        if (t == k4) { r = d->v49(); break; }
        if (t == k5) { r = d->v50(); break; }
        if (t == k6) { r = d->v51(); break; }
        if (t == k7) { r = d->v52(); break; }
        if (t == k8) { r = d->v53(); break; }
        if (t == k9) { r = d->v54(); break; }
        if (t == k10) { r = d->v55(); break; }
        if (t == k11) { r = d->v56(); break; }
        fn_803E2984((unsigned long*)&s.tok, 1);
        n = s.n;
    }
    if (r != 0) {
        Item* it = (Item*)r;
        it->f8 = fn_803EA1BC(self, it->v0());
        Item* sub = (Item*)it->f8;
        sub->v9(it);
    }
    return r;
}


// 0x803EB4D0: plain object (0x54), constructor only
extern "C" void fn_803EB4D0() {
    void* p;
    if (lbl_80541AE0.on != 0) p = fn_80400B98(&lbl_80541AE0);
    else p = lbl_8054DA18(0x54, 0);
    if (p != 0) fn_803C2B98(p);
}

// 0x803EB528: plain object (0x20), constructor only
extern "C" void fn_803EB528() {
    void* p;
    if (lbl_80540B88.on != 0) p = fn_80400B98(&lbl_80540B88);
    else p = lbl_8054DA18(0x20, 0);
    if (p != 0) fn_803B5334(p);
}

// 0x803EB580: plain object (0x1C), constructor only
extern "C" void fn_803EB580() {
    void* p;
    if (lbl_80541278.on != 0) p = fn_80400B98(&lbl_80541278);
    else p = lbl_8054DA18(0x1C, 0);
    if (p != 0) fn_803BAF60(p);
}

// 0x803EB5D8: plain object (0x14), constructor only
extern "C" void fn_803EB5D8() {
    void* p;
    if (lbl_805411D8.on != 0) p = fn_80400B98(&lbl_805411D8);
    else p = lbl_8054DA18(0x14, 0);
    if (p != 0) fn_803BA7B4(p);
}

// 0x803EB630: plain object (0x78), constructor only
extern "C" void fn_803EB630() {
    void* p;
    if (lbl_80540AE8.on != 0) p = fn_80400B98(&lbl_80540AE8);
    else p = lbl_8054DA18(0x78, 0);
    if (p != 0) fn_803B447C(p);
}

// 0x803EB688: constructor, then vptr 804997D0
extern "C" void* fn_803EB688() {
    void* p;
    if (lbl_80540B38.on != 0) p = fn_80400B98(&lbl_80540B38);
    else p = lbl_8054DA18(0x78, 0);
    if (p != 0) {
        fn_803B447C(p);
        *(void**)p = lbl_804997D0;
    }
    return p;
}

// 0x803EB704: constructor, then vptr 804997D0 and 80499D18
extern "C" void* fn_803EB704() {
    void* p;
    if (lbl_80541228.on != 0) p = fn_80400B98(&lbl_80541228);
    else p = lbl_8054DA18(0x78, 0);
    if (p != 0) {
        fn_803B447C(p);
        *(void**)p = lbl_804997D0;
        *(void**)p = lbl_80499D18;
    }
    return p;
}

// 0x803EB78C: plain object (0x104), constructor only
extern "C" void fn_803EB78C() {
    void* p;
    if (lbl_8054CE00.on != 0) p = fn_80400B98(&lbl_8054CE00);
    else p = lbl_8054DA18(0x104, 0);
    if (p != 0) fn_8041C01C(p);
}

// 0x803EB7E4: plain object (0x68), constructor only
extern "C" void fn_803EB7E4() {
    void* p;
    if (lbl_80540728.on != 0) p = fn_80400B98(&lbl_80540728);
    else p = lbl_8054DA18(0x68, 0);
    if (p != 0) fn_803B08EC(p);
}
