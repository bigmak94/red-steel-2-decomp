// MGM:Timing (packet D0781): virtual-dispatch thunks, ref-counted handle loops, small ctor/dtor.
// Speed mode = the default "magma" profile (no include).

struct Obj {
    virtual void v0(long del);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void* a);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(void* a);
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19(void* a);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25(void* a);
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
    virtual void v36(void* a);
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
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
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73(void* a, void* b);
    virtual void v74();
    virtual void v75();
    long refs;                       // offset 4 (first data member after the vptr)
};

struct Coll { void* vptr; Obj** items; unsigned long count; };     // list: items at +4, count at +8
struct Ev { char pad[0x14]; Obj* sub; };                              // sub-object pointer at +0x14
struct Pair { Obj* obj; long a; long b; unsigned char c; };          // local {ref, 0, -1, 0} record (0x10 bytes)

extern "C" {
void* fn_803DE54C(void*);
void fn_803D11B8(void*, void*);
long fn_803B7660(void*);
long fn_803D4C7C(void*);
long fn_803AADF0(void*, void*);
void fn_803AA9FC(void**, void*, unsigned long);
unsigned long fn_803AA9CC(void*);
void fn_804194B0(void*, void*);
void fn_804194A0(void*, void*);
long fn_803A00FC(void*, long, long);
void fn_80419ED4(void*, long);
long fn_803AA378(void*, long);
long fn_803AA370(void*);
void fn_803F3404(void**, long, void*);
void fn_803ADB0C(void**, void*, unsigned long);
int fn_803ADA3C(void*);
unsigned long fn_804061C8(void*);
void* fn_804061E4(void*, unsigned long);
void fn_80417904(Obj*, void*);
void* fn_803ADA44(void*, int);
}
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook (called through a pointer)
extern char lbl_804A01A0[], lbl_804A02D8[];        // vtables of the two classes
extern void* lbl_8054EE20;                          // 4-byte global (@sda21), passed by address

#define MGM_ADDREF(p) do { Obj* r_ = (p); if (r_) r_->refs++; } while (0)
#define MGM_RELEASE(p) do { Obj* r_ = (p); if (r_) { if (r_->refs <= 1) { if (r_) r_->v0(1); } else r_->refs--; } } while (0)

// 0x80417604: for each item of the list, item->v4(self)
// NONMATCHING: 87.5% prologue (_savegpr_27 in the original, stmw here: 5 saved registers); the rest is identical
extern "C" void fn_80417604(Obj* self, Coll* arg) {
    unsigned long i;
    unsigned long n = arg->count;
    for (i = 0; i < n; i++) arg->items[i]->v4(self);
}

// 0x80417674..0x804176E4: tail calls of one virtual slot (no arguments)
extern "C" void fn_80417674(Obj* self) { self->v57(); }
extern "C" void fn_80417684(Obj* self) { self->v58(); }
extern "C" void fn_80417694(Obj* self) { self->v59(); }
extern "C" void fn_804176A4(Obj* self) { self->v59(); }
extern "C" void fn_804176B4(Obj* self) { self->v60(); }
extern "C" void fn_804176C4(Obj* self) { self->v60(); }
extern "C" void fn_804176D4(Obj* self) { self->v60(); }
extern "C" void fn_804176E4(Obj* self) { self->v60(); }

// 0x804176F4
extern "C" void fn_804176F4(Obj* self, Ev* arg) {
    self->v25(arg);
    arg->sub->v36(arg);
}

// 0x80417744
// NONMATCHING: 99.8% branch layout of the early exit (same instructions)
extern "C" void fn_80417744(Obj* self, Ev* arg) {
    void* r = fn_803DE54C(arg);
    if (r) {
        fn_803D11B8(r, arg);
        self->v36(arg);
    }
}

// 0x804177A8
extern "C" void fn_804177A8(Obj* self, void* arg) {
    self->v13(arg);
    if (fn_803B7660(arg) == 0) ++*(int*)((char*)self + 4);
}

// 0x80417808
extern "C" void fn_80417808(Obj* self, void* arg) {
    self->v19(arg);
    fn_803D4C7C(arg);
}

// 0x80417848: for each item of arg: switch on item->type (0x11/0x12/0x15) -> fn_80417904(self, item->p10)
struct Item { char pad[0xc]; int type; void* p10; };
extern "C" void fn_80417848(Obj* self, void* arg) {
    for (unsigned long i = 0; i < fn_804061C8(arg); i++) {
        Item* it = (Item*)fn_804061E4(arg, i);
        switch (it->type) {
        case 0x11: fn_80417904(self, it->p10); break;
        case 0x12: fn_80417904(self, it->p10); break;
        case 0x15: fn_80417904(self, it->p10); break;
        }
    }
}

// 0x804178FC: tail call with the argument moved by 0xC
extern "C" void fn_804178FC(Obj* self, char* arg) { fn_80417904(self, arg + 0xc); }

// 0x80417904
// NONMATCHING: 99.8% branch layout of the early exit (same instructions)
extern "C" void fn_80417904(Obj* self, void* arg) {
    if (fn_803AA9CC(arg)) {
        void* tmp;
        fn_803AA9FC((void**)&tmp, arg, 0);
        if (fn_803AADF0(arg, *(void**)((char*)self + 8)) == 0) ++*(int*)((char*)self + 4);
    }
}

// 0x80417978: constructor-like: base init, vptr, flag byte at +0x10, returns self
extern "C" void* fn_80417A84(void* self);
extern "C" void* fn_80417978(void* self, unsigned char flag) {
    fn_80417A84(self);
    *(void**)self = lbl_804A01A0;
    ((unsigned char*)self)[0x10] = flag;
    return self;
}

// 0x804179C4
extern "C" void fn_804179C4(Obj* self, void* arg) {
    if (!((unsigned char*)self)[0x10]) fn_803A00FC(arg, 0, 0);
    fn_804194B0(self, arg);
}

// 0x80417A20: tail call
extern "C" void fn_80418434(Obj* self, void* arg);
extern "C" void fn_80417A20(Obj* self, void* arg) { fn_80418434(self, arg); }

// 0x80417A24
// NONMATCHING: 99.8% branch layout of the early exit (same instructions)
extern "C" void fn_80417A24(Obj* self, Obj* arg) {
    if (((unsigned char*)self)[0x10]) {
        arg->v15();
        fn_804194A0(self, arg);
    }
}

// 0x80417A84: base constructor (vptr + three zero words)
extern "C" void* fn_80417A84(void* self) {
    *(void**)self = lbl_804A02D8;
    ((int*)self)[1] = 0;
    ((int*)self)[2] = 0;
    ((int*)self)[3] = 0;
    return self;
}

// 0x80417AA4: scalar deleting destructor of the subobject at +4
// NONMATCHING: 87.5% the original keeps three compares of self+4 (empty nested subobject checks) that the compiler drops
extern "C" void* fn_80417AA4(void* self, short del) {
    if (self) {
        char* sub = (char*)self + 4;
        if (sub && sub && sub) { }
        fn_80419ED4((char*)self + 4, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80417B24: for each item of arg: v73(item, &pair) with pair = {ref copy, 0, -1, 0}
// NONMATCHING: 94% prologue (_savegpr_25 in the original, stmw here: 7 saved registers) and the order of the first loads
extern "C" void fn_80417B24(Obj* self, void* arg) {
    Pair p;
    Pair* pp;
    long i;
    Obj* item;
    long zero;
    long neg;
    i = 0;
    pp = &p;
    zero = 0;
    neg = -1;
    for (; i < fn_803AA370(arg); i++) {
        item = (Obj*)fn_803AA378(arg, i);
        Obj* tmp;
        fn_803F3404((void**)&tmp, 0, &lbl_8054EE20);
        pp->obj = tmp;
        MGM_ADDREF(tmp);
        MGM_RELEASE(tmp);
        pp->a = zero; pp->b = neg; pp->c = (unsigned char)zero;
        self->v73(item, &p);
        if (pp) MGM_RELEASE(pp->obj);
    }
}

// 0x80417C64: six loops over lists of arg, each with v73(item, &pair) (pattern of 0x80417B24) and ref handling
#define PAIR_CALL(item_expr) do {         item = (item_expr);         Obj* tmp;         fn_803F3404((void**)&tmp, 0, &lbl_8054EE20);         pp->obj = tmp;         MGM_ADDREF(tmp);         MGM_RELEASE(tmp);         pp->a = zero; pp->b = neg; pp->c = (unsigned char)zero;         self->v73(item, &p);         if (pp) MGM_RELEASE(pp->obj);     } while (0)

// NONMATCHING: 81.7% stack layout (frame 0xB0 vs 0xC0) and register allocation of the six pair/temp locals
extern "C" void fn_80417C64(Obj* self, char* arg) {
    self->v3();
    {   // loop A: items arg+0x1c, count arg+0x20
        Pair p; Pair* pp; long i; Obj* item; long zero; long neg;
        pp = &p; zero = 0; neg = -1; i = 0;
        if (*(long*)(arg + 0x20) > 0) {
            do { PAIR_CALL((*(Obj***)(arg + 0x1c))[i]); i++; } while (i < *(long*)(arg + 0x20));
        }
    }
    {   // loop B: item = arg+0x34[i]->+0xc, count arg+0x38
        Pair p; Pair* pp; long i; Obj* item; long zero; long neg;
        pp = &p; zero = 0; neg = -1; i = 0;
        if (*(long*)(arg + 0x38) > 0) {
            do { PAIR_CALL(*(Obj**)((char*)(*(Obj***)(arg + 0x34))[i] + 0xc)); i++; } while (i < *(long*)(arg + 0x38));
        }
    }
    {   // loop C: handle = fn_803ADB0C(arg, i) released as a temporary, item = handle, count arg+0x2c
        Pair p; Pair* pp; long i; Obj* item; long zero; long neg;
        pp = &p; zero = 0; neg = -1; i = 0;
        if (*(long*)(arg + 0x2c) > 0) {
            do {
                Obj* out = 0;
                fn_803ADB0C((void**)&out, arg, i);
                Obj* h = out;
                if (out) {                              // handle: refs at +0x10, object at +0xc
                    if (*(long*)((char*)out + 0x10) > 1) (*(long*)((char*)out + 0x10))--;
                    else { Obj* s_ = (Obj*)((char*)out + 0xc); if (s_) s_->v0(1); }
                }
                PAIR_CALL(h);
                i++;
            } while (i < *(long*)(arg + 0x2c));
        }
    }
    {   // loop D: item = fn_803ADA44(arg, i), count fn_803ADA3C(arg) (computed once)
        Pair p; Pair* pp; long i; Obj* item; long zero; long neg;
        int n = fn_803ADA3C(arg);
        pp = &p; zero = 0; neg = -1; i = 0;
        if (n > 0) {
            do { PAIR_CALL((Obj*)fn_803ADA44(arg, (int)i)); i++; } while (i < n);
        }
    }
    {   // loop E: item = arg+0x10[i], count arg+0x14
        Pair p; Pair* pp; long i; Obj* item; long zero; long neg;
        pp = &p; zero = 0; neg = -1; i = 0;
        if (*(long*)(arg + 0x14) > 0) {
            do { PAIR_CALL((*(Obj***)(arg + 0x10))[i]); i++; } while (i < *(long*)(arg + 0x14));
        }
    }
    {   // loop F: single item arg+0x54
        Pair p; Pair* pp; Obj* item; long zero; long neg;
        pp = &p; zero = 0; neg = -1;
        if (*(Obj**)(arg + 0x54)) {
            PAIR_CALL(*(Obj**)(arg + 0x54));
        }
    }
}

// 0x80418434: v56 on self, then for each item of arg+0x24 (count arg+0x28): v73(item, &pair)
// NONMATCHING: 91% prologue (_savegpr_23 in the original, stmw here) and the loop layout (precheck + bottom test)
extern "C" void fn_80418434(Obj* self, void* arg) {
    Pair p;
    Pair* pp;
    long i;
    long zero;
    long neg;
    Obj* item;
    self->v56();
    i = 0;
    pp = &p;
    zero = 0;
    neg = -1;
    if (*(long*)((char*)arg + 0x28) > 0) {
        do {
            item = (*(Obj***)((char*)arg + 0x24))[i];
            Obj* tmp;
            fn_803F3404((void**)&tmp, 0, &lbl_8054EE20);
            pp->obj = tmp;
            MGM_ADDREF(tmp);
            MGM_RELEASE(tmp);
            pp->a = zero; pp->b = neg; pp->c = (unsigned char)zero;
            self->v73(item, &p);
            if (pp) MGM_RELEASE(pp->obj);
            i++;
        } while (i < *(long*)((char*)arg + 0x28));
    }
}
