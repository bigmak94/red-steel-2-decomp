// Magma handler packet D0761 (0x8040F43C-0x8040FB58, speed mode = default "magma" profile, no include).
// Node: 0x14-byte object (vptr, +4, +8, +0xc object pointer, +0x10 value).

struct Node { void* vptr; unsigned long f4; unsigned long f8; void* f0c; unsigned long f10; };
struct T3 { unsigned long x, y, z; };
struct Elem28 { void* vptr; unsigned long f4; unsigned long f8; T3 t0c; T3 t18; unsigned char c; };
struct Obj40 { void* vptr; void* f4; unsigned long f8; void* f0c; unsigned char b10, b11, b12, b13, b14; };

struct PMF_Obj;                                    // target class of the pointers-to-member below
typedef void (PMF_Obj::*PMF_ll)(long, long);
struct HolderC { char pad[0xc]; PMF_ll pmf; };     // pmf at +0xc
struct HolderD { char pad[0x18]; PMF_ll pmf; };    // pmf at +0x18

extern char lbl_8049F150[], lbl_8049F1C8[], lbl_8049F1F0[], lbl_8049F210[], lbl_8049F1E0[], lbl_8049F1D4[];
extern char lbl_8049F1B0[], lbl_80497EA0[], lbl_80498DE8[], lbl_80497488[], lbl_8049C9E0[], lbl_804973CC[];
extern char lbl_80497520[], lbl_8049CAC8[], lbl_80497468[], lbl_80497780[], lbl_8054BE58[], lbl_8054C09C[];
extern char lbl_8054C0A8[], lbl_8042DF28[], lbl_8053F40C[], lbl_8054BEB8[];
extern Elem28 lbl_8054BE68[2];
extern Obj40 lbl_8054BE40;
extern void* lbl_8054EFC4;                         // registrar object (vptr only)
extern void* lbl_8054EB80;                         // registrar object (vptr only)
extern long lbl_8054EFC8;
extern char lbl_8054EB9B, lbl_8054EBAD, lbl_8054EFC0, lbl_8054DA78;
extern void* lbl_8054EDE0;
extern unsigned long lbl_8054EE78;
extern void* (*lbl_8054DA18)(unsigned long, long);  // Magma new hook (size, flags)
extern unsigned long lbl_80551420, lbl_80550FC0, lbl_80550FA8;

extern "C" {
void* fn_80400B98(void*);
unsigned char fn_80408330(void*, unsigned char, unsigned char, void*);
void fn_803F0E08(void*, void*);
void fn_8040085C(void*, long, long, long, void*);
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_802A5A10(void*);                           // operator delete
int __ptmf_test(void*);
void __register_global_object(void*, void*, void*);
void fn_8039C6AC(void*);
void fn_8039D1DC(void*);
void fn_804091B0(void*);
void fn_802A61B4(void*, long, long);               // pointer-to-member call helper (pmf in r12)
}

struct VirtA {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void* v27(void* other);                // slot 0x74
};
struct VirtB {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7();
    virtual void* v8();                            // slot 0x28
};

// 0x8040F43C: constructor of the handler node (vptrs, flags), then the base init fn_8040F494
extern "C" void fn_8040F494(void* self);
extern "C" void* fn_8040F43C(void* self) {
    Node* h = (Node*)self;
    h->vptr = lbl_8049F150;
    h->f4 = 0;
    h->f0c = lbl_8049F1C8;
    h->f10 = (unsigned long)-1;
    fn_8040F494(self);
    return self;
}

// 0x8040F494: clears +8, loads the global +0x10 (lbl_8054EFC8)
extern "C" void fn_8040F494(void* self) {
    Node* h = (Node*)self;
    h->f8 = 0;
    h->f10 = lbl_8054EFC8;
}

// 0x8040F4A8: same body as fn_8040F494
extern "C" void fn_8040F4A8(void* self) {
    Node* h = (Node*)self;
    h->f8 = 0;
    h->f10 = lbl_8054EFC8;
}

// 0x8040F4BC: copies +8 and +0x10 of src to dst
extern "C" void fn_8040F4BC(Node* dst, Node* src) {
    dst->f8 = src->f8;
    dst->f10 = src->f10;
}

// 0x8040F4D0: if bit 0 of src->f10 is clear, blends the two packed 4-byte colours src->f8->f10 and src->f0c->f10
// channel by channel through fn_80408330 (bit 0 of src->f0c->f8 selects the blend); else copies src->f8->f10
// NONMATCHING: 93.5% five saved registers: the original uses _savegpr_27, this build uses stmw (profile flag)
extern "C" void fn_8040F4D0(Node* self, Node* src) {
    if (~src->f10 & 1) {
        Node* p5 = (Node*)src->f0c;
        unsigned long w0c = p5->f10;
        unsigned long w10 = ((Node*)src->f8)->f10;
        if (p5->f8 & 1) {
            unsigned long packed;
            unsigned char* ca = (unsigned char*)&w10;
            unsigned char* cb = (unsigned char*)&w0c;
            unsigned char* out = (unsigned char*)&packed;
            unsigned char c0 = fn_80408330(lbl_8054EDE0, ca[0], cb[0], src);
            unsigned char c1 = fn_80408330(lbl_8054EDE0, ca[1], cb[1], src);
            unsigned char c2 = fn_80408330(lbl_8054EDE0, ca[2], cb[2], src);
            unsigned char c3 = fn_80408330(lbl_8054EDE0, ca[3], cb[3], src);
            out[3] = c3;
            out[2] = c2;
            out[1] = c1;
            out[0] = c0;
            w10 = packed;
        }
        self->f10 = w10;
    }
}

// 0x8040F5B4 / 0x8040F5D0: tail call of virtual slot 27 of the second argument, with the first as argument
extern "C" void* fn_8040F5B4(void* self, VirtA* obj) { return obj->v27(self); }
extern "C" void* fn_8040F5D0(void* self, VirtA* obj) { return obj->v27(self); }

// 0x8040F5EC: empty function (a no-op virtual)
extern "C" void fn_8040F5EC() {}

// 0x8040F5F0: deleting-destructor tail: operator delete when del > 0, returns self
extern "C" void* fn_8040F5F0(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x8040F634 / 0x8040F640: address of the global object lbl_8054BEB8
extern "C" void* fn_8040F634() { return lbl_8054BEB8; }
extern "C" void* fn_8040F640() { return lbl_8054BEB8; }

// 0x8040F64C: creates the handler object (from fn_80400B98 when lbl_8053F40C+8 is set, else lbl_8054DA18(0xc, 0)),
// initialises its three vptr stages and +8 from src->f10, stores it into *dst and takes a reference
extern "C" void fn_8040F64C(void** dst, Node* src) {
    void* o;
    if (((unsigned char*)lbl_8053F40C)[8]) o = fn_80400B98(lbl_8053F40C);
    else o = lbl_8054DA18(0xc, 0);
    if (o) {
        unsigned long v = src->f10;
        ((Node*)o)->vptr = lbl_80497488;
        ((Node*)o)->f4 = 0;
        ((Node*)o)->vptr = lbl_8049C9E0;
        ((Node*)o)->vptr = lbl_804973CC;
        ((Node*)o)->f8 = v;
    }
    *dst = o;
    if (o) ((Node*)o)->f4 += 1;
}

// 0x8040F704: self->f10 = (arg->v8() ? *(unsigned long*)result : lbl_8054EE78)
extern "C" void fn_8040F704(Node* self, VirtB* arg) {
    void* p = arg->v8();
    self->f10 = (p == 0) ? lbl_8054EE78 : *(unsigned long*)p;
}

// 0x8040F758 / 0x8040F764: address of the global lbl_8054BE40
extern "C" void* fn_8040F758() { return &lbl_8054BE40; }
extern "C" void* fn_8040F764() { return &lbl_8054BE40; }

// 0x8040F770: QueryInterface by class id: self if id matches one of three classes, else 0
extern "C" void* fn_8040F770(void* self, unsigned long id) {
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// NONMATCHING: 88.1% register allocation of the element copies and the 0x3a zeroing loop (unrolled or counted differently)
// 0x8040F79C: module initialiser of this TU (object lbl_8054BE40, the registrar lbl_8054EFC4, the two-element table
// lbl_8054BE68, the big object lbl_8054BEB8 with a zeroed block, then two guarded registrations)
extern "C" void fn_8040F79C() {
    lbl_8054BE40.vptr = lbl_8049F210;
    lbl_8054BE40.f4 = &lbl_8054DA78;
    lbl_8054BE40.f8 = 0;
    lbl_8054BE40.f0c = &lbl_8054EFC0;
    lbl_8054BE40.b10 = 1;
    lbl_8054BE40.b11 = 0;
    lbl_8054BE40.b12 = 0;
    lbl_8054BE40.b13 = 0;
    lbl_8054BE40.b14 = 0;

    fn_804012AC(&lbl_8054EFC4);
    lbl_8054EFC4 = lbl_80497EA0;
    fn_80402030(&lbl_8054EFC4);
    lbl_8054EFC4 = lbl_80498DE8;
    fn_80402030(&lbl_8054EFC4);
    lbl_8054EFC4 = lbl_8049F1B0;
    fn_80402030(&lbl_8054EFC4);
    __register_global_object(&lbl_8054EFC4, (void*)fn_804091B0, lbl_8054BE58);
    lbl_8054EFC8 = -1;

    {
        void* vt = lbl_8049F1F0;
        Elem28* e = lbl_8054BE68;
        e[0].vptr = vt;
        e[0].f4 = 0;
        e[0].f8 = 0;
        unsigned long* s = (unsigned long*)lbl_8042DF28;
        unsigned long x = s[0], y = s[1];
        e[0].t0c.x = x; e[0].t0c.y = y;
        unsigned long z = s[2];
        e[0].t0c.z = z;
        e[0].t18.x = x; e[0].t18.y = y; e[0].t18.z = z;
        e[0].c = 0;
        e[1].vptr = vt;
        e[1].f4 = 0xe;
        e[1].f8 = 6;
        unsigned long* s1 = (unsigned long*)lbl_8049F1E0;
        e[1].t0c.x = s1[0]; e[1].t0c.y = s1[1]; e[1].t0c.z = s1[2];
        unsigned long* s2 = (unsigned long*)lbl_8049F1D4;
        e[1].t18.x = s2[0]; e[1].t18.y = s2[1]; e[1].t18.z = s2[2];
        e[1].c = 0;
    }

    *(unsigned long*)(lbl_8054BEB8 + 4) = 0;
    *(unsigned long*)(lbl_8054BEB8 + 8) = 0;
    *(unsigned long*)(lbl_8054BEB8 + 0xc) = 0;
    *(void**)lbl_8054BEB8 = lbl_8049CAC8;
    {
        unsigned long* p = (unsigned long*)(lbl_8054BEB8 + 0xc);
        unsigned long n = 0x3a;
        do {
            p[1] = 0;
            p += 2;
            p[0] = 0;
        } while (--n);
    }
    lbl_8054BEB8[0x1e0] = 0;
    lbl_8054BEB8[0x1e1] = 0;
    lbl_8054BEB8[0x1e2] = 0;

    Elem28* a = lbl_8054BE68;
    Elem28* b = lbl_8054BE68;
    for (unsigned long i = 0; i < 2; i++) {
        if (a->f4) fn_803F0E08(lbl_8054BEB8, b);
        a++;
        b++;
    }

    if (!lbl_8054EB9B) {
        fn_8040085C(lbl_8053F40C, 0xc, 0, 0x20, lbl_8049F210 + 6);
        *(void**)lbl_8053F40C = lbl_80497520;
        __register_global_object(lbl_8053F40C, (void*)fn_8039C6AC, lbl_8054C09C);
        lbl_8054EB9B = 1;
    }

    if (!lbl_8054EBAD) {
        fn_804012AC(&lbl_8054EB80);
        lbl_8054EB80 = lbl_80497468;
        fn_80402030(&lbl_8054EB80);
        lbl_8054EB80 = lbl_80497780;
        fn_80402030(&lbl_8054EB80);
        __register_global_object(&lbl_8054EB80, (void*)fn_8039D1DC, lbl_8054C0A8);
        lbl_8054EBAD = 1;
    }
}

// 0x8040FA70: the long at +4
extern "C" unsigned long fn_8040FA70(Node* self) { return self->f4; }

// 0x8040FA78: self->f8 | (ptmf at +0xc set ? 8 : 0) | (ptmf at +0x18 set ? 0x10 : 0)
extern "C" unsigned long fn_8040FA78(Node* self) {
    unsigned long a = __ptmf_test((char*)self + 0x18) != 0 ? 0x10 : 0;
    unsigned long b = __ptmf_test((char*)self + 0xc) != 0 ? 8 : 0;
    return self->f8 | (b | a);
}

// 0x8040FAE4: the byte at +0x24
extern "C" unsigned char fn_8040FAE4(void* self) { return *((unsigned char*)self + 0x24); }

// 0x8040FAEC: call of the pointer-to-member at holder+0xc on self with (a, b)
// NONMATCHING: 99.6% the original calls the 4-byte helper fn_802A61B4 (__ptmf_scall4), this build calls __ptmf_scall
extern "C" void fn_8040FAEC(PMF_Obj* self, HolderC* holder, long a, long b) {
    (self->*(holder->pmf))(a, b);
}

// 0x8040FB20: call of the pointer-to-member at holder+0x18 on obj with (a, b)
extern "C" void fn_8040FB20(HolderD* holder, PMF_Obj* obj, long a, long b) {
    (obj->*(holder->pmf))(a, b);
}
