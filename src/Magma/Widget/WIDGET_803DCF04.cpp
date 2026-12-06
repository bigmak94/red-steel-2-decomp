// Magma widget class kit and static initialiser (packet D0693, speed mode = default "magma" profile).
// Virtual call slot = (offset - 8) / 4 (two header words before the first virtual).

extern "C" {
void* fn_80400B98(void* singleton);                 // allocator for the singleton (called with &lbl_8053F428)
void* fn_804008CC(void* self, short del);           // base-class destructor
void fn_8040085C(void* p, long size, long count, long ctor, void* dtor);   // array/object constructor
void fn_804012AC(void* p);                          // registrar object constructor
void fn_80402030(void* p);                          // registrar vtable step
void __register_global_object(void* obj, void* dtor, void* chain);
void fn_803B7B5C(void* self, void* key, void* value, long flag);
void fn_803D4148(void* a, unsigned char* flag, void* self);
void fn_803F0E08(void* table, void* entry);
void fn_802A5A10(void* p);                          // delete (this)
long __ptmf_test(void* pmf);
void fn_803D8264(void* p);                          // registrar dtor of lbl_8054EDB4
void fn_8039C75C(void* p);
void fn_803AFC68(void* p);
void fn_8039C33C(void* p);
void fn_8039D274(void* p);
void fn_803AFB9C(void* p);
void fn_8039CEE4(void* p);
}

extern void* (*lbl_8054DA18)(long, long);           // allocation hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                 // delete hook
extern unsigned char lbl_8054EE90;
extern void* lbl_8054EEA0;
extern void* lbl_80551280;
extern unsigned char lbl_8055128C;
extern unsigned long lbl_80551190, lbl_80551178, lbl_80550F28, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern char lbl_8049B840[];                         // string table (class names, error strings)
extern unsigned long lbl_8042DF28[3];
extern unsigned long lbl_8049B7A4[3], lbl_8049B798[3], lbl_8049B7BC[3], lbl_8049B7B0[3], lbl_8049B7D4[3];
extern unsigned long lbl_8049B7C8[3], lbl_8049B7E0[3], lbl_8049B7F8[3], lbl_8049B7EC[3], lbl_8049B804[3];
extern char lbl_8049B810[], lbl_8049B820[], lbl_8049CAC8[], lbl_80497488[], lbl_8049C9E0[], lbl_80497400[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497F70[], lbl_8049B600[], lbl_8049B780[];
extern char lbl_8049752C[], lbl_80499158[], lbl_80497690[], lbl_80497468[], lbl_804977A0[], lbl_80499168[], lbl_804976A0[];
extern char lbl_8054D968[], lbl_8054EDB0[], lbl_80544260[], lbl_8054426C[], lbl_80544594[], lbl_805445A0[], lbl_805445AC[];
extern char lbl_805445B8[], lbl_805445C4[], lbl_805445D0[];

// Class descriptor of the widget class (0x15 bytes: name, id, 0, id2, flags)
struct ClassDesc {
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_80544248;

// Singleton with a vtable word and a flag at +8
struct Singleton { void* vptr; unsigned long f4; unsigned char b8; };
extern Singleton lbl_8053F428, lbl_80540388, lbl_8053F380;

// Class-kit object: every virtual used by this packet, numbered so that vN sits at offset 8 + 4*N
struct MgmObj {
    virtual void v0(long a);
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(unsigned long f);
    virtual void v19();
    virtual unsigned char v20(unsigned char* p);
    virtual void v21(); virtual void v22();
    virtual unsigned char v23(unsigned char* p);
    virtual void v24(); virtual void v25();
    virtual unsigned char v26(unsigned char* p);
};

typedef void (MgmObj::*PmfVV)(long, long);
struct PmfAt0c { char pad[0xc]; PmfVV pmf; };
struct PmfAt18 { char pad[0x18]; PmfVV pmf; };

// Entry table (7 entries of 0x28 bytes)
struct Entry28 {
    void* vptr; unsigned long count; unsigned long zero;
    unsigned long a[3]; unsigned long b[3]; unsigned char flag;
};
extern Entry28 lbl_80544298[7];

// Large object with a vtable word, 0x3a pairs of words and three flag bytes at 0x1e0
struct BigObj { void* vptr; unsigned long w4, w8, wc; };
extern BigObj lbl_805443B0;

extern char lbl_80544278[];
extern void* lbl_8054EDB4;
extern void* lbl_8054EB84;
extern void* lbl_8054EC94;
extern void* lbl_8054EB6C;
extern signed char lbl_8054EB9C, lbl_8054EC9C, lbl_8054EB96, lbl_8054EBAE, lbl_8054EC9E, lbl_8054EBA8;

// 0x803DCF04: get-or-create a child of the singleton kind, store it in *out, bump its count
// NONMATCHING: 97.5% register allocation (flag and object swapped between r30/r31)
extern "C" void fn_803DCF04(void** out, MgmObj* ctx, MgmObj* o) {
    void* r;
    unsigned long flag;
    void* p = o->v8();
    if (p == 0) flag = lbl_8054EE90;
    else flag = *(unsigned char*)p;
    if (lbl_8053F428.b8) r = fn_80400B98(&lbl_8053F428);
    else r = lbl_8054DA18(0xc, 0);
    if (r) {
        unsigned char tmp = flag;
        unsigned char rv = ctx->v20(&tmp);
        *(void**)r = lbl_80497488;
        ((unsigned long*)r)[1] = 0;
        *(void**)r = lbl_8049C9E0;
        *(void**)r = lbl_80497400;
        *((unsigned char*)r + 8) = rv;
    }
    *out = r;
    if (r) ((unsigned long*)r)[1] += 1;
}

// 0x803DD018: same as 803DCF04 with the virtual at 0x64
// NONMATCHING: 97.5% register allocation (flag and object swapped between r30/r31)
extern "C" void fn_803DD018(void** out, MgmObj* ctx, MgmObj* o) {
    void* r;
    unsigned long flag;
    void* p = o->v8();
    if (p == 0) flag = lbl_8054EE90;
    else flag = *(unsigned char*)p;
    if (lbl_8053F428.b8) r = fn_80400B98(&lbl_8053F428);
    else r = lbl_8054DA18(0xc, 0);
    if (r) {
        unsigned char tmp = flag;
        unsigned char rv = ctx->v23(&tmp);
        *(void**)r = lbl_80497488;
        ((unsigned long*)r)[1] = 0;
        *(void**)r = lbl_8049C9E0;
        *(void**)r = lbl_80497400;
        *((unsigned char*)r + 8) = rv;
    }
    *out = r;
    if (r) ((unsigned long*)r)[1] += 1;
}

// 0x803DD12C: same as 803DCF04 with the virtual at 0x70
// NONMATCHING: 97.5% register allocation (flag and object swapped between r30/r31)
extern "C" void fn_803DD12C(void** out, MgmObj* ctx, MgmObj* o) {
    void* r;
    unsigned long flag;
    void* p = o->v8();
    if (p == 0) flag = lbl_8054EE90;
    else flag = *(unsigned char*)p;
    if (lbl_8053F428.b8) r = fn_80400B98(&lbl_8053F428);
    else r = lbl_8054DA18(0xc, 0);
    if (r) {
        unsigned char tmp = flag;
        unsigned char rv = ctx->v26(&tmp);
        *(void**)r = lbl_80497488;
        ((unsigned long*)r)[1] = 0;
        *(void**)r = lbl_8049C9E0;
        *(void**)r = lbl_80497400;
        *((unsigned char*)r + 8) = rv;
    }
    *out = r;
    if (r) ((unsigned long*)r)[1] += 1;
}

// 0x803DD240: self->byte3c = flag of o->v8()
extern "C" void fn_803DD240(void* self, MgmObj* o) {
    void* p = o->v8();
    unsigned long f;
    if (p == 0) f = lbl_8054EE90;
    else f = *(unsigned char*)p;
    *((unsigned char*)self + 0x3c) = f;
}

// 0x803DD294: two lookups, then a call on the list at self+0x34
extern "C" void fn_803DD294(void* self, MgmObj* a, MgmObj* b) {
    void* first;
    void* second;
    void* p = b->v8();
    void* pp;
    if (p == 0) pp = (void*)&lbl_8054EEA0;
    else pp = p;
    first = *(void**)pp;
    void* q = a->v8();
    if (q == 0) second = lbl_80551280;
    else second = *(void**)q;
    void* key = first;
    fn_803B7B5C((char*)self + 0x34, &key, second, 1);
}

// 0x803DD330: self->v18(flag of o->v8())
extern "C" void fn_803DD330(MgmObj* self, MgmObj* o) {
    void* q = o->v8();
    unsigned long f;
    if (q == 0) f = lbl_8055128C;
    else f = *(unsigned char*)q;
    self->v18(f);
}

// 0x803DD398: flag of o->v8(), then fn_803D4148(self->v8(), &flag, self)
// NONMATCHING: 96.7% the original copies the flag through clrlwi before the stb (not reproduced)
extern "C" void fn_803DD398(MgmObj* self, void* unused, MgmObj* o) {
    void* p = o->v8();
    unsigned char f;
    if (p == 0) f = lbl_8054EE90;
    else f = *(unsigned char*)p;
    void* q = self->v8();
    unsigned char tmp = f;
    fn_803D4148(q, &tmp, self);
}

// 0x803DD418: clear a ref-counted pointer array, free it, and delete (this) when del > 0
struct PtrArr { void** data; long count; };
extern "C" void* fn_803DD418(PtrArr* self, short del) {
    if (self) {
        void** data = self->data;
        if (data) {
            long count = self->count;
            void** cur = data + count;
            self->count -= count;
            for (; count != 0; count--) {
                cur--;
                if (cur) {
                    void* e = *cur;
                    if (e) {
                        MgmObj* sub = (MgmObj*)((char*)e + 4);
                        long cnt = *(long*)((char*)sub + 4);
                        if (cnt <= 1) {
                            if (sub) sub->v0(1);
                        } else {
                            *(long*)((char*)sub + 4) = cnt - 1;
                        }
                    }
                }
            }
            lbl_8054DA1C(self->data);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803DD50C / 0x803DD518: address of the class descriptor
extern "C" void* fn_803DD50C() { return &lbl_80544248; }
extern "C" void* fn_803DD518() { return &lbl_80544248; }

// 0x803DD524 / 0x803DD580: QueryInterface by class id (self or 0)
extern "C" void* fn_803DD524(void* self, unsigned long id) {
    if (id == lbl_80551190) return self;
    if (id == lbl_80551178) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803DD580(void* self, unsigned long id) {
    if (id == lbl_80551190) return self;
    if (id == lbl_80551178) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803DDC48: scalar deleting destructor
extern "C" void* fn_803DDC48(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803DDCB4: field at +4
extern "C" unsigned long fn_803DDCB4(void* self) { return *(unsigned long*)((char*)self + 4); }

// 0x803DDCBC: field at +8 with flag bits from two member-function-pointer tests
extern "C" unsigned long fn_803DDCBC(void* self) {
    unsigned long m18 = __ptmf_test((char*)self + 0x18) ? 0x10 : 0;
    unsigned long m0c = __ptmf_test((char*)self + 0xc) ? 0x8 : 0;
    return *(unsigned long*)((char*)self + 8) | (m0c | m18);
}

// 0x803DDD28: byte at +0x24
extern "C" unsigned char fn_803DDD28(void* self) { return *((unsigned char*)self + 0x24); }

// 0x803DDD30: call the pmf at holder+0xc on self
// NONMATCHING: 99.6% the original calls fn_802A61B4 (unnamed helper), this build calls __ptmf_scall
extern "C" void fn_803DDD30(MgmObj* self, PmfAt0c* holder, long a, long b) {
    (self->*(holder->pmf))(a, b);
}

// 0x803DDD64: call the pmf at holder+0x18 on the second object
extern "C" void fn_803DDD64(PmfAt18* holder, MgmObj* self, long a, long b) {
    (self->*(holder->pmf))(a, b);
}

// 0x803DD5DC: static initialiser of the widget TU
// NONMATCHING: 72% prologue saves r28 and spills a 3-word temporary; the 3-word constant copies are scheduled differently
extern "C" void fn_803DD5DC() {
    lbl_80544248.name = (const char*)lbl_8049B840 + 0x2e;
    lbl_80544248.idptr = (void*)&lbl_8054D968;
    lbl_80544248.p8 = 0;
    lbl_80544248.pC = (void*)&lbl_8054EDB0;
    lbl_80544248.b10 = 1;
    lbl_80544248.b11 = 0;
    lbl_80544248.b12 = 0;
    lbl_80544248.b13 = 0;
    lbl_80544248.b14 = 0;

    fn_804012AC(&lbl_8054EDB4);
    lbl_8054EDB4 = (void*)lbl_80497EA0;
    fn_80402030(&lbl_8054EDB4);
    lbl_8054EDB4 = (void*)lbl_80498DE8;
    fn_80402030(&lbl_8054EDB4);
    lbl_8054EDB4 = (void*)lbl_8049B1A8;
    fn_80402030(&lbl_8054EDB4);
    lbl_8054EDB4 = (void*)lbl_80497E88;
    fn_80402030(&lbl_8054EDB4);
    lbl_8054EDB4 = (void*)lbl_80497F70;
    fn_80402030(&lbl_8054EDB4);
    lbl_8054EDB4 = (void*)lbl_8049B600;
    fn_80402030(&lbl_8054EDB4);
    lbl_8054EDB4 = (void*)lbl_8049B780;
    fn_80402030(&lbl_8054EDB4);
    __register_global_object(&lbl_8054EDB4, (void*)fn_803D8264, lbl_80544260);

    fn_8040085C(lbl_80544278, 0x44, 1, 0, 0);
    *(void**)lbl_80544278 = (void*)lbl_8049B810;
    __register_global_object(lbl_80544278, (void*)fn_803DDC48, lbl_8054426C);

    lbl_80544298[0].vptr = (void*)lbl_8049B820;
    lbl_80544298[0].count = 0;
    lbl_80544298[0].zero = 0;
    lbl_80544298[0].a[0] = lbl_8042DF28[0];
    lbl_80544298[0].a[1] = lbl_8042DF28[1];
    lbl_80544298[0].a[2] = lbl_8042DF28[2];
    lbl_80544298[0].b[0] = lbl_8042DF28[0];
    lbl_80544298[0].b[1] = lbl_8042DF28[1];
    lbl_80544298[0].b[2] = lbl_8042DF28[2];
    lbl_80544298[0].flag = 0;

    lbl_80544298[1].vptr = (void*)lbl_8049B820;
    lbl_80544298[1].count = 0x37;
    lbl_80544298[1].zero = 0;
    lbl_80544298[1].a[0] = lbl_8049B7A4[0];
    lbl_80544298[1].a[1] = lbl_8049B7A4[1];
    lbl_80544298[1].a[2] = lbl_8049B7A4[2];
    lbl_80544298[1].b[0] = lbl_8049B798[0];
    lbl_80544298[1].b[1] = lbl_8049B798[1];
    lbl_80544298[1].b[2] = lbl_8049B798[2];
    lbl_80544298[1].flag = 0;

    lbl_80544298[2].vptr = (void*)lbl_8049B820;
    lbl_80544298[2].count = 0x38;
    lbl_80544298[2].zero = 0;
    lbl_80544298[2].a[0] = lbl_8049B7BC[0];
    lbl_80544298[2].a[1] = lbl_8049B7BC[1];
    lbl_80544298[2].a[2] = lbl_8049B7BC[2];
    lbl_80544298[2].b[0] = lbl_8049B7B0[0];
    lbl_80544298[2].b[1] = lbl_8049B7B0[1];
    lbl_80544298[2].b[2] = lbl_8049B7B0[2];
    lbl_80544298[2].flag = 0;

    lbl_80544298[3].vptr = (void*)lbl_8049B820;
    lbl_80544298[3].count = 0x39;
    lbl_80544298[3].zero = 0;
    lbl_80544298[3].a[0] = lbl_8049B7D4[0];
    lbl_80544298[3].a[1] = lbl_8049B7D4[1];
    lbl_80544298[3].a[2] = lbl_8049B7D4[2];
    lbl_80544298[3].b[0] = lbl_8049B7C8[0];
    lbl_80544298[3].b[1] = lbl_8049B7C8[1];
    lbl_80544298[3].b[2] = lbl_8049B7C8[2];
    lbl_80544298[3].flag = 0;

    lbl_80544298[4].vptr = (void*)lbl_8049B820;
    lbl_80544298[4].count = 0x3a;
    lbl_80544298[4].zero = 0;
    lbl_80544298[4].a[0] = lbl_8049B7E0[0];
    lbl_80544298[4].a[1] = lbl_8049B7E0[1];
    lbl_80544298[4].a[2] = lbl_8049B7E0[2];
    lbl_80544298[4].b[0] = lbl_8042DF28[0];
    lbl_80544298[4].b[1] = lbl_8042DF28[1];
    lbl_80544298[4].b[2] = lbl_8042DF28[2];
    lbl_80544298[4].flag = 0;

    lbl_80544298[5].vptr = (void*)lbl_8049B820;
    lbl_80544298[5].count = 0x3b;
    lbl_80544298[5].zero = 0;
    lbl_80544298[5].a[0] = lbl_8049B7F8[0];
    lbl_80544298[5].a[1] = lbl_8049B7F8[1];
    lbl_80544298[5].a[2] = lbl_8049B7F8[2];
    lbl_80544298[5].b[0] = lbl_8049B7EC[0];
    lbl_80544298[5].b[1] = lbl_8049B7EC[1];
    lbl_80544298[5].b[2] = lbl_8049B7EC[2];
    lbl_80544298[5].flag = 0;

    lbl_80544298[6].vptr = (void*)lbl_8049B820;
    lbl_80544298[6].count = 0x3c;
    lbl_80544298[6].zero = 0;
    lbl_80544298[6].a[0] = lbl_8049B804[0];
    lbl_80544298[6].a[1] = lbl_8049B804[1];
    lbl_80544298[6].a[2] = lbl_8049B804[2];
    lbl_80544298[6].b[0] = lbl_8042DF28[0];
    lbl_80544298[6].b[1] = lbl_8042DF28[1];
    lbl_80544298[6].b[2] = lbl_8042DF28[2];
    lbl_80544298[6].flag = 0;

    lbl_805443B0.vptr = (void*)lbl_8049CAC8;
    lbl_805443B0.w4 = 0;
    lbl_805443B0.w8 = 0;
    lbl_805443B0.wc = 0;
    {
        unsigned long* w = (unsigned long*)((char*)&lbl_805443B0 + 0xc);
        for (long i = 0; i < 0x3a; i++) {
            w[1] = 0;
            w += 2;
            w[0] = 0;
        }
    }
    *((unsigned char*)&lbl_805443B0 + 0x1e0) = 0;
    *((unsigned char*)&lbl_805443B0 + 0x1e1) = 0;
    *((unsigned char*)&lbl_805443B0 + 0x1e2) = 0;

    for (long i = 0; i < 7; i++) {
        if (lbl_80544298[i].count) fn_803F0E08(&lbl_805443B0, &lbl_80544298[i]);
    }

    if (!lbl_8054EB9C) {
        fn_8040085C(&lbl_8053F428, 0xc, 0, 0x20, (char*)lbl_8049B840 + 0x38);
        lbl_8053F428.vptr = (void*)lbl_8049752C;
        __register_global_object(&lbl_8053F428, (void*)fn_8039C75C, lbl_80544594);
        lbl_8054EB9C = 1;
    }
    if (!lbl_8054EC9C) {
        fn_8040085C(&lbl_80540388, 0xc, 0, 0x20, (char*)lbl_8049B840 + 0x38);
        lbl_80540388.vptr = (void*)lbl_80499158;
        __register_global_object(&lbl_80540388, (void*)fn_803AFC68, lbl_805445A0);
        lbl_8054EC9C = 1;
    }
    if (!lbl_8054EB96) {
        fn_8040085C(&lbl_8053F380, 0xc, 0, 0x20, (char*)lbl_8049B840 + 0x38);
        lbl_8053F380.vptr = (void*)lbl_80497690;
        __register_global_object(&lbl_8053F380, (void*)fn_8039C33C, lbl_805445AC);
        lbl_8054EB96 = 1;
    }
    if (!lbl_8054EBAE) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = (void*)lbl_804977A0;
        fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_805445B8);
        lbl_8054EBAE = 1;
    }
    if (!lbl_8054EC9E) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = (void*)lbl_80499168;
        fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_805445C4);
        lbl_8054EC9E = 1;
    }
    if (!lbl_8054EBA8) {
        fn_804012AC(&lbl_8054EB6C);
        lbl_8054EB6C = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB6C);
        lbl_8054EB6C = (void*)lbl_804976A0;
        fn_80402030(&lbl_8054EB6C);
        __register_global_object(&lbl_8054EB6C, (void*)fn_8039CEE4, lbl_805445D0);
        lbl_8054EBA8 = 1;
    }
}
