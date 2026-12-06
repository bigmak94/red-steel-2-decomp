// Magma action TU at 0x803A4508-0x803A4910 (packet D0606): virtual forwarders, class-id getters and
// QueryInterface casts, a 16-byte temporary builder, deleting destructors, static initialiser, registrar dtor.
// Speed mode = the default "magma" profile (no extra header).

// vtable of the action class (only the slots used here have real signatures)
struct MgmVt {                                 // vtable layout: slot N at offset 8 + 4*N
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual long v40(void* a, void* b);            // slot 0xa8
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65(void* a);                     // slot 0x10c
    virtual void v66(void* a);                     // slot 0x110
};

// slot of a virtual function at byte offset `off` of the vtable (CodeWarrior: 2 header words, offset = 8 + 4*n)
static inline void* vslot(void* obj, unsigned long off) {
    return *(void**)((char*)*(void**)obj + off);
}

struct MgmTmp16 { long a; short b; unsigned char c; long d; long e; };   // 16-byte temporary (stack 0x8..0x17)

struct MgmObj21 {                                  // static object of 0x15 bytes (vptr, 3 words, flag bytes)
    void* p0; void* p4; long p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern unsigned long lbl_80550F78, lbl_80550F50, lbl_80550F58, lbl_80550F48, lbl_80550F38;
extern void (*lbl_8054DA1C)(void*);               // Magma delete hook, called through a pointer
extern char lbl_8054D830, lbl_8054EC18;           // addresses taken with li (sda21)
extern void* lbl_8054EC1C;                        // registrar object (vptr only)
extern MgmObj21 lbl_8053F988;                     // static object of the TU
extern char lbl_8053F9B8[0x20];                   // 0x20-byte object (deleting dtor target below)
extern char lbl_8053F9A0[16], lbl_8053F9AC[16];   // __register_global_object chain nodes
extern char lbl_80498624[], lbl_80498120[], lbl_804981FC[], lbl_804981E8[], lbl_804981D4[], lbl_80498610[];
extern char lbl_80498604[];

extern "C" {
void fn_803A1D68(void* self, long del);           // base-class deleting destructor
long fn_803A3368(void* a, void* obj, unsigned long n, void** p);
long fn_80400FC8(void* obj, void* id);
void fn_80400E64(void* obj, void* id);
void* fn_804008CC(void* self, long del);          // base destructor
void fn_8040085C(void* obj, long size, long count, long a, long b);
void fn_804012AC(void* obj);                      // registrar base constructor
void fn_80402030(void* obj);                      // per-level registration step
void fn_804012E8(void* self, long del);           // registrar base destructor
void fn_802A5A10(void* p);                        // operator delete
void __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803A488C(void* self, short del);         // registrar destructor (defined below)
void* fn_803A4820(void* self, short del);         // deleting destructor of the 0x20-byte object (below)
}

// 0x803A4508: forwards (a, obj) to virtual slot 0x10c of obj
extern "C" void fn_803A4508(void* a, void* obj) {
    static_cast<MgmVt*>(obj)->v65(a);
}

// 0x803A4524: empty function
extern "C" void fn_803A4524() {}

// 0x803A4528: forwards (a, obj) to virtual slot 0x110 of obj
extern "C" void fn_803A4528(void* a, void* obj) {
    static_cast<MgmVt*>(obj)->v66(a);
}

// 0x803A4544: with n == 0xf calls virtual slot 0xa8 with a pointer (or a local temporary when *p == 0)
extern "C" long fn_803A4544(void* a0, void* obj, unsigned long n, void** p) {
    if (n == 0xf) {
        void* q;
        if (*p) {
            q = *p;
        } else {
            MgmTmp16 t;
            t.a = 0;
            t.b = 0;
            t.c = 0xff;
            t.d = 0;
            t.e = 1;
            q = &t;
        }
        return static_cast<MgmVt*>(obj)->v40(q, p + 1);
    }
    return fn_803A3368(a0, obj, n, p);
}

// 0x803A45C0: class id of this class (the content of the label)
extern "C" unsigned long fn_803A45C0() { return lbl_80550F78; }

// 0x803A45C8 / 0x803A460C: QueryInterface by class id (self or 0)
extern "C" void* fn_803A45C8(void* self, unsigned long id) {
    if (id == lbl_80550F78) return self;
    if (id == lbl_80550F50) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}
extern "C" void* fn_803A460C(void* self, unsigned long id) {
    if (id == lbl_80550F78) return self;
    if (id == lbl_80550F50) return self;
    if (id == lbl_80550F58) return self;
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A4650: deleting-style destructor (base destructor, then operator delete through the hook)
extern "C" void* fn_803A4650(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                fn_803A1D68(self, 0);
            }
        }
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F9B8, self)) fn_80400E64(lbl_8053F9B8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803A46EC: constant 16 (size of the object)
extern "C" unsigned long fn_803A46EC() { return 0x10; }

// 0x803A46F4: static initialiser of the TU (object + registrar + the 0x20-byte object)
extern "C" void fn_803A46F4() {
    lbl_8053F988.p0 = lbl_80498624;
    lbl_8053F988.p4 = &lbl_8054D830;
    lbl_8053F988.p8 = 0;
    lbl_8053F988.pC = &lbl_8054EC18;
    lbl_8053F988.b10 = 1; lbl_8053F988.b11 = 0; lbl_8053F988.b12 = 0; lbl_8053F988.b13 = 0; lbl_8053F988.b14 = 0;
    fn_804012AC(&lbl_8054EC1C);
    lbl_8054EC1C = lbl_80498120; fn_80402030(&lbl_8054EC1C);
    lbl_8054EC1C = lbl_804981FC; fn_80402030(&lbl_8054EC1C);
    lbl_8054EC1C = lbl_804981E8; fn_80402030(&lbl_8054EC1C);
    lbl_8054EC1C = lbl_804981D4; fn_80402030(&lbl_8054EC1C);
    lbl_8054EC1C = lbl_80498610; fn_80402030(&lbl_8054EC1C);
    __register_global_object(&lbl_8054EC1C, (void*)fn_803A488C, lbl_8053F9A0);
    fn_8040085C(lbl_8053F9B8, 0x1c, 1, 0, 0);
    *(void**)lbl_8053F9B8 = lbl_80498604;
    __register_global_object(lbl_8053F9B8, (void*)fn_803A4820, lbl_8053F9AC);
}

// 0x803A4820: scalar deleting destructor (base destructor, then delete hook)
extern "C" void* fn_803A4820(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A488C: destructor of the registrar object (nested null checks around one base-dtor call)
extern "C" void* fn_803A488C(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    if (self) {
                        fn_804012E8(self, 0);
                    }
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A48F8 / 0x803A4904: address of the static object
extern "C" void* fn_803A48F8() { return &lbl_8053F988; }
extern "C" void* fn_803A4904() { return &lbl_8053F988; }
