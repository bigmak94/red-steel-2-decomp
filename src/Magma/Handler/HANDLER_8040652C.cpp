// Magma handler TU at 0x8040652C (packet D0747), speed mode (default "magma" profile, no include).
// Member-pointer and vtable calls use raw slot offsets: slot word = offset / 4 (the vtable header words are included).

#define W(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define P(p, o) (*(void**)((char*)(p) + (o)))
#define B(p, o) (*(unsigned char*)((char*)(p) + (o)))

extern char lbl_8049E768[], lbl_80497E64[], lbl_8054A828[], lbl_8054A898[], lbl_8054A7F8[];
extern char lbl_8049E810[], lbl_8054DA40[8], lbl_8054EF50[4], lbl_80497EA0[], lbl_80498DE8[], lbl_8049E7B0[];
extern char lbl_8054A810[], lbl_8054A81C[], lbl_8049E7E0[], lbl_8049E7F0[], lbl_8042DF28[], lbl_8049E7D4[];
extern char lbl_8049E7C8[], lbl_8049CAC8[], lbl_80540388[], lbl_80499158[], lbl_8054AA7C[], lbl_80497468[];
extern char lbl_80499168[], lbl_8054AA88[], lbl_8054A848[];
extern void* lbl_8054EF54;
extern void* lbl_8054EC94;
extern unsigned char lbl_8054EC9C, lbl_8054EC9E;
extern void* lbl_80551280;
extern void* lbl_805511A8;
extern void* lbl_8054ECB0;
extern void* (*lbl_8054DA18)(unsigned long, long);
extern void (*lbl_8054DA1C)(void*);
extern unsigned long lbl_80551378, lbl_80550FC0, lbl_80550FA8;
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80499020[];

extern "C" {
void fn_804071E8(void*);
void fn_803A969C(void*, long);
long fn_80400FC8(void*, void*);
void fn_80400E64(void*, void*);
void* fn_803EA060(void*, void*);
void* fn_80400B98(void*);
void fn_8040085C(void*, long, long, long, void*);
void fn_803F0E08(void*, void*);
void fn_80402030(void*);
void fn_804012AC(void*);
void fn_804012E8(void*, long);
void fn_802A5A10(void*);
void fn_804008CC(void*, long);
void fn_80407154(void*, void*);
void fn_803AFC68(void*);
void fn_803AFB9C(void*);
void* __register_global_object(void*, void*, void*);
int __ptmf_test(void*);
void fn_804065F0(void*);
void* fn_80406CD0(void*, short);
void* __ptmf_scall(void*, void*, void*, void*);
}

// NONMATCHING: 99.9% the sub-object null check is folded into the store address (stw 0(r3) instead of 8(r30))
// 0x8040652C: deleting destructor of the class with vtable lbl_8049E768 (sub-object at +8)
extern "C" void* fn_8040652C(void* self, short del) {
    if (self) {
        P(self, 0) = lbl_8049E768;
        fn_804065F0(self);
        if ((char*)self + 8) {
            P(self, 8) = lbl_80497E64;
            fn_804071E8((char*)self + 8);
        }
        fn_803A969C(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8054A828, self)) fn_80400E64(lbl_8054A828, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x804065F0: leaves the current state (+0xC), calls the state's virtual (slot 5, arg 1) on +0x10, then resets
// vtable of a Magma handler state object: the call through word 5 (offset 0x14) is v3
struct HdlVirt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(long);
};

#define HDL_LEAVE(self, newst)                 \
    {                                          \
        void* p_ = P(self, 0x10);              \
        if (p_) ((HdlVirt*)p_)->v3(1);         \
        fn_804071E8((char*)(self) + 8);        \
        W(self, 0xc) = newst;                  \
        P(self, 0x10) = 0;                     \
    }

extern "C" void fn_804065F0(void* self) {
    switch ((long)W(self, 0xc)) {
    case 0x11:
        HDL_LEAVE(self, 0x11)
        break;
    case 0x12:
        HDL_LEAVE(self, 0x12)
        break;
    case 0x15:
        HDL_LEAVE(self, 0x15)
        break;
    }
}

// vtable view for the tail calls 0x804066E8 / 0x80406704: slot word 0x110/4 = v66, 0x114/4 = v67
struct HdlVirt3 {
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
    virtual void* v66(void*);
    virtual void* v67(void*);
};

// 0x804066E8: tail call of virtual slot 0x114 on arg2 with arg1
extern "C" void* fn_804066E8(void* a, void* b) {
    return ((HdlVirt3*)b)->v67(a);
}

// 0x80406704: tail call of virtual slot 0x110 on arg2 with arg1
extern "C" void* fn_80406704(void* a, void* b) {
    return ((HdlVirt3*)b)->v66(a);
}

// 0x80406720: scalar deleting helper (free when del > 0)
extern "C" void* fn_80406720(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x80406764 / 0x80406770: address of the static object lbl_8054A898
extern "C" void* fn_80406764() { return lbl_8054A898; }
extern "C" void* fn_80406770() { return lbl_8054A898; }

// 0x8040677C: creates a 12-byte refcounted object (vtables lbl_80497488/lbl_8049C9E0/lbl_80499020) and stores it in *out
extern "C" void fn_8040677C(void** out, char* src) {
    void* r31 = fn_803EA060(lbl_8054ECB0, P(src, 0x10));
    void* p;
    if (B(lbl_80540388, 8) != 0) {
        p = fn_80400B98(lbl_80540388);
    } else {
        p = ((void* (*)(unsigned long, long))lbl_8054DA18)(0xc, 0);
    }
    if (p) {
        P(p, 0) = lbl_80497488;
        W(p, 4) = 0;
        P(p, 0) = lbl_8049C9E0;
        P(p, 0) = lbl_80499020;
        P(p, 8) = r31;
    }
    *out = p;
    if (p) W(p, 4) += 1;
}

// vtable view for the arg objects of 0x8040683C: word 3 = v1, word 10 = v8
struct HdlVirt2 {
    virtual void v0();
    virtual void* v1(void*);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* v8();
};

// NONMATCHING: 99.4% load order of the two pair halves differs (register choice)
// 0x8040683C: builds a pair (ret->+8, r31->+8) and passes it to fn_80407154(self+8, pair)
extern "C" void fn_8040683C(char* self, void* arg) {
    void** pp = (void**)((HdlVirt2*)arg)->v8();
    if (!pp) pp = (void**)&lbl_80551280;
    void* q = *pp;
    void* r31;
    if (q) r31 = ((HdlVirt2*)q)->v1(lbl_805511A8);
    else r31 = 0;
    void* ret = ((HdlVirt2*)r31)->v8();
    struct Pair { unsigned long a; unsigned long b; } pr;
    unsigned long a = W(ret, 8);
    unsigned long b = W(r31, 8);
    pr.a = a;
    pr.b = b;
    fn_80407154(self + 8, &pr);
}

// 0x804068E8: deleting destructor (base call with arg 0, then delete when del > 0)
extern "C" void* fn_804068E8(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                fn_804012E8(self, 0);
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8040694C / 0x80406958: address of lbl_8054A7F8
extern "C" void* fn_8040694C() { return lbl_8054A7F8; }
extern "C" void* fn_80406958() { return lbl_8054A7F8; }

// 0x80406964: class id of the value lbl_80551378
extern "C" unsigned long fn_80406964() { return lbl_80551378; }

// 0x8040696C / 0x80406998: QueryInterface by class id (this or 0)
extern "C" void* fn_8040696C(void* self, unsigned long id) {
    if (id == lbl_80551378) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_80406998(void* self, unsigned long id) {
    if (id == lbl_80551378) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// NONMATCHING: 90.6% register/base choice for the 0x8054A848 object (the target stores the vptr through lis+lo before computing the value), the counted loop is a do/while (target bdnz), arg 5 of fn_8040085C
// 0x804069C4: static initialiser of the TU (class descriptors, registrar objects, three table copies)
extern "C" void fn_804069C4() {
    P(lbl_8054A7F8, 0) = (char*)lbl_8049E810 + 0x14;
    P(lbl_8054A7F8, 4) = lbl_8054DA40;
    W(lbl_8054A7F8, 8) = 0;
    P(lbl_8054A7F8, 0xc) = lbl_8054EF50;
    B(lbl_8054A7F8, 0x10) = 1;
    B(lbl_8054A7F8, 0x11) = 0;
    B(lbl_8054A7F8, 0x12) = 0;
    B(lbl_8054A7F8, 0x13) = 0;
    B(lbl_8054A7F8, 0x14) = 0;

    fn_804012AC(&lbl_8054EF54);
    lbl_8054EF54 = lbl_80497EA0; fn_80402030(&lbl_8054EF54);
    lbl_8054EF54 = lbl_80498DE8; fn_80402030(&lbl_8054EF54);
    lbl_8054EF54 = lbl_8049E7B0; fn_80402030(&lbl_8054EF54);
    __register_global_object(&lbl_8054EF54, (void*)fn_804068E8, lbl_8054A810);

    fn_8040085C(lbl_8054A828, 0x14, 1, 0, 0);
    P(lbl_8054A828, 0) = lbl_8049E7E0;
    __register_global_object(lbl_8054A828, (void*)fn_80406CD0, lbl_8054A81C);

    P(lbl_8054A848, 0) = lbl_8049E7F0;
    char* o = (char*)lbl_8054A848;
    W(o, 4) = 0;
    W(o, 8) = 0;
    {
        unsigned long* s = (unsigned long*)lbl_8042DF28;
        unsigned long a = s[0];
        unsigned long b = s[1];
        W(o, 0xc) = a;
        W(o, 0x10) = b;
        unsigned long c = s[2];
        W(o, 0x14) = c;
        W(o, 0x18) = a;
        W(o, 0x1c) = b;
        W(o, 0x20) = c;
    }
    B(o, 0x24) = 0;
    P(o, 0x28) = lbl_8049E7F0;
    W(o, 0x2c) = 0x16;
    W(o, 0x30) = 0;
    {
        unsigned long* s = (unsigned long*)lbl_8049E7D4;
        unsigned long a = s[0];
        unsigned long b = s[1];
        W(o, 0x34) = a;
        W(o, 0x38) = b;
        unsigned long c = s[2];
        W(o, 0x3c) = c;
    }
    {
        unsigned long* s = (unsigned long*)lbl_8049E7C8;
        unsigned long a = s[0];
        unsigned long b = s[1];
        W(o, 0x40) = a;
        W(o, 0x44) = b;
        unsigned long c = s[2];
        W(o, 0x48) = c;
    }
    B(o, 0x4c) = 0;

    char* q = (char*)lbl_8054A898;
    W(q, 4) = 0;
    W(q, 8) = 0;
    W(q, 0xc) = 0;
    P(lbl_8054A898, 0) = lbl_8049CAC8;
    {
        char* r = q + 0xc;
        long n = 0x3a;
        do {
            W(r, 4) = 0;
            r += 8;
            W(r, 0) = 0;
        } while (--n);
    }
    B(lbl_8054A898, 0x1e0) = 0;
    B(lbl_8054A898, 0x1e1) = 0;
    B(lbl_8054A898, 0x1e2) = 0;

    unsigned long i;
    char* p29 = (char*)lbl_8054A848;
    char* p28 = p29;
    for (i = 0; i < 2; i++) {
        if (W(p29, 4)) fn_803F0E08(q, p28);
        p29 += 0x28;
        p28 += 0x28;
    }

    if (lbl_8054EC9C == 0) {
        fn_8040085C(lbl_80540388, 0xc, 0, 0x20, (char*)lbl_8049E810 + 0x21);
        P(lbl_80540388, 0) = lbl_80499158;
        __register_global_object(lbl_80540388, (void*)fn_803AFC68, lbl_8054AA7C);
        lbl_8054EC9C = 1;
    }
    if (lbl_8054EC9E == 0) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80497468; fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80499168; fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_8054AA88);
        lbl_8054EC9E = 1;
    }
}

// 0x80406CD0: deleting destructor of the object at lbl_8054A828 (delete via hook when del > 0)
extern "C" void* fn_80406CD0(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80406D3C: field +4 of self
extern "C" void* fn_80406D3C(void* self) { return P(self, 4); }

// 0x80406D44: flags word: field +8 | 0x10 if the ptmf at +0x18 is set | 0x8 if the ptmf at +0xC is set
extern "C" unsigned long fn_80406D44(void* self) {
    unsigned long r31 = __ptmf_test((char*)self + 0x18) ? 0x10 : 0;
    unsigned long r0 = __ptmf_test((char*)self + 0xc) ? 0x8 : 0;
    return W(self, 8) | (r0 | r31);
}

// 0x80406DB0: byte flag at +0x24
extern "C" unsigned long fn_80406DB0(void* self) { return B(self, 0x24); }

// NONMATCHING: 99.6% the original calls the helper fn_802A61B4 (the 4-byte pmf thunk), this build calls __ptmf_scall
// 0x80406DB8: member-pointer call of the ptmf stored at +0xC of arg2, this = arg1, args (arg3, arg4)
struct Cls0;
typedef void* (Cls0::*PmfV0)(void*, void*);
struct HolderV0 { char pad[0xc]; PmfV0 pmf; };
extern "C" void* fn_80406DB8(void* self, void* obj, void* a, void* b) {
    return (((Cls0*)self)->*((HolderV0*)obj)->pmf)(a, b);
}

// 0x80406DEC: member-pointer call of the ptmf stored at +0x18 of arg1, this = arg2, args (arg3, arg4)
struct Cls1;
typedef void* (Cls1::*PmfV1)(void*, void*);
struct HolderV1 { char pad[0x18]; PmfV1 pmf; };
extern "C" void* fn_80406DEC(void* self, void* obj, void* a, void* b) {
    return (((Cls1*)obj)->*((HolderV1*)self)->pmf)(a, b);
}
