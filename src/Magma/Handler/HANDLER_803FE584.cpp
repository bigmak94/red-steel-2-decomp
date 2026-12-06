// Magma "Handler" TU, packet D0734 (speed mode = default "magma" profile, no include).
// 0x803FE584-0x803FE9EC: list walkers over the child object at +0x20 (virtual slots 1, 2, 4, 6, 7, 13, 41, 57),
// tail-call virtual thunks (slots 58-60) and the 13 table wrappers around fn_804009EC.
// Virtual slot = (offset - 8) / 4.

struct MgmIface {                                  // Magma handler object / child interface
    virtual void v0();
    virtual void v1(void* out);                    // slot 1
    virtual void v2(void* a);                      // slot 2
    virtual void v3();
    virtual void v4(void* self);                   // slot 4
    virtual void v5();
    virtual void v6();                             // slot 6
    virtual void v7(void* p, long a, long b);      // slot 7
    virtual void* v8();                            // slot 8
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(long i, long val);            // slot 13
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40();
    virtual void v41(void* p);                     // slot 41
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57();                            // slot 57
    virtual void v58();                            // slot 58
    virtual void v59();                            // slot 59
    virtual void v60();                            // slot 60
    long f4; long f8; long fC;                     // +0x4, +0x8, +0xC (data, after the vptr)
    char pad10[0x10];
    MgmIface* child;                               // +0x20
};

extern "C" {
void fn_803A283C(void* p);
void* fn_803EA0CC();
void* fn_803EAB9C(void* obj, long* id);
void fn_803A207C(MgmIface* arg, long a, long b);
void fn_803F8678(MgmIface* arg, void* p);
void fn_804009EC(void* self, long n, long m);
}

// 0x803FE584
// NONMATCHING: 99.8% the loop counter `n` is allocated to r3 instead of r4 (declaration order does not change it)
extern "C" void fn_803FE584(MgmIface* self, MgmIface* arg) {
    long n;
    arg->v6();
    n = 0;
    self->child->v2(&n);
    if (n != 0) {
        if ((unsigned long)n > (unsigned long)arg->fC) fn_803A283C(&arg->f4);
        for (unsigned long i = 0; i < (unsigned long)n; i++) {
            long id;
            self->child->v2(&id);
            long sp8 = id;
            void* p = fn_803EAB9C(fn_803EA0CC(), &sp8);
            arg->v7(p, 0, -1);
            ((MgmIface*)p)->v4(self);
        }
    }
}

// 0x803FE69C
extern "C" void fn_803FE69C(MgmIface* self, MgmIface* arg) {
    long n;
    self->v57();
    self->child->v2(&n);
    for (unsigned long i = 0; i < (unsigned long)n; i++) {
        long m;
        self->child->v2(&m);
        fn_803A207C(arg, m, i);
        for (unsigned long j = 0; j < (unsigned long)m; j++) {
            long val;
            self->child->v2(&val);
            arg->v13(i, val);
        }
    }
}

// 0x803FE794-0x803FE7F4: virtual tail calls (no arguments of their own; r3 = this passes through)
extern "C" void fn_803FE794(MgmIface* self) { self->v58(); }
extern "C" void fn_803FE7A4(MgmIface* self) { self->v59(); }
extern "C" void fn_803FE7B4(MgmIface* self) { self->v59(); }
extern "C" void fn_803FE7C4(MgmIface* self) { self->v60(); }
extern "C" void fn_803FE7D4(MgmIface* self) { self->v60(); }
extern "C" void fn_803FE7E4(MgmIface* self) { self->v60(); }
extern "C" void fn_803FE7F4(MgmIface* self) { self->v60(); }

// 0x803FE804
extern "C" void fn_803FE804(MgmIface* self, MgmIface* arg) {
    long n;
    self->v2(arg);
    self->child->v1(&n);
    for (long i = 0; i < n; i++) {
        void* q = ((MgmIface*)fn_803EA0CC())->v8();
        ((MgmIface*)q)->v4(self);
        fn_803F8678(arg, q);
    }
}

// 0x803FE8C0
extern "C" void fn_803FE8C0(MgmIface* self, MgmIface* arg) {
    self->v2(arg);
    self->v41(&arg->fC);
}

// 0x803FE91C-0x803FE9DC: wrappers around fn_804009EC (the table object passed in r3 is replaced by the literal)
extern unsigned char lbl_805433A8[0x20];
extern "C" void fn_803FE91C(void* unused, long n) { return fn_804009EC(lbl_805433A8, n, 0); }

extern unsigned char lbl_80540448[0x20];
extern "C" void fn_803FE92C(void* unused, long n) { return fn_804009EC(lbl_80540448, n, 0); }

extern unsigned char lbl_80542588[0x20];
extern "C" void fn_803FE93C(void* unused, long n) { return fn_804009EC(lbl_80542588, n, 0); }

extern unsigned char lbl_80543A18[0x20];
extern "C" void fn_803FE94C(void* unused, long n) { return fn_804009EC(lbl_80543A18, n, 0); }

extern unsigned char lbl_80542950[0x20];
extern "C" void fn_803FE95C(void* unused, long n) { return fn_804009EC(lbl_80542950, n, 0); }

extern unsigned char lbl_80542BF0[0x20];
extern "C" void fn_803FE96C(void* unused, long n) { return fn_804009EC(lbl_80542BF0, n, 0); }

extern unsigned char lbl_80542E90[0x20];
extern "C" void fn_803FE97C(void* unused, long n) { return fn_804009EC(lbl_80542E90, n, 0); }

extern unsigned char lbl_80543F98[0x20];
extern "C" void fn_803FE98C(void* unused, long n) { return fn_804009EC(lbl_80543F98, n, 0); }

extern unsigned char lbl_80544278[0x20];
extern "C" void fn_803FE99C(void* unused, long n) { return fn_804009EC(lbl_80544278, n, 0); }

extern unsigned char lbl_80544610[0x20];
extern "C" void fn_803FE9AC(void* unused, long n) { return fn_804009EC(lbl_80544610, n, 0); }

extern unsigned char lbl_80543CF8[0x20];
extern "C" void fn_803FE9BC(void* unused, long n) { return fn_804009EC(lbl_80543CF8, n, 0); }

extern unsigned char lbl_80544660[0x20];
extern "C" void fn_803FE9CC(void* unused, long n) { return fn_804009EC(lbl_80544660, n, 0); }

extern unsigned char lbl_8054BB88[0x20];
extern "C" void fn_803FE9DC(void* unused, long n) { return fn_804009EC(lbl_8054BB88, n, 0); }
