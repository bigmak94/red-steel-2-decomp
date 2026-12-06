// Magma "MGM:Font" packet D0714 (0x803F042C-0x803F33EC). Speed mode = default "magma" profile.
// Object layout: vptr at +0, fn ptrs at +4/+8/+0xC, handle words at +0x10.., flag bytes at +0x1E0..+0x1E2.
// Not written: fn_803F071C, fn_803F0BE0, fn_803F0EC8, fn_803F1058 (8808 bytes), see the report.

#define VT(o, off) ((*(void***)(o))[(off) / 4])

// virtual-slot classes: a declared index k is at vptr + 8 + 4k in this build; a target offset T is index (T - 8) / 4
struct SA { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual void v7(); virtual long v8(); };
struct SB { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual long v6(long, void*); };
struct SC { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual long v7(long, long*, void*); };
struct SF { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual void v7(); virtual void v8(); virtual long v9(long, void*); };
struct SG { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void* v10(long, void*); };
struct SH { virtual void v0(); virtual long v1(); virtual long v2(); };
struct SI { virtual void v0(long); };

extern void* lbl_8055122C;
extern void* lbl_80551228;
extern char lbl_8049CAC8[];
extern char lbl_8049CC0C[];
extern void* lbl_8054EE40;
extern void (*lbl_8054DA1C)(void*);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void fn_803F33AC();
extern "C" void fn_803F33EC();
extern "C" void __destroy_new_array3(void* p, void* dtor, void* dtor2, long n);

// 0x803F042C: (tag object) nonzero if the virtual test on obj returns nonzero
// NONMATCHING: 75.8% operand copy of obj before the virtual call (target calls on r3 after mr)
extern "C" long fn_803F042C(void* unused, void* obj) {
    long r = 0;
    if (obj) {
        void* o = obj;
        r = ((long (*)(void*, void*))((*(void***)o)[5]))(o, lbl_8055122C);
    }
    return r != 0;
}

// 0x803F047C: returns a if b is one of the two tag globals, else 0
extern "C" void* fn_803F047C(void* a, void* b) {
    if (b == lbl_8055122C) return a;
    if (b == lbl_80551228) return a;
    return 0;
}

// 0x803F049C: same test as fn_803F047C
extern "C" void* fn_803F049C(void* a, void* b) {
    if (b == lbl_8055122C) return a;
    if (b == lbl_80551228) return a;
    return 0;
}

// 0x803F04BC: tag global accessor
extern "C" void* fn_803F04BC() { return lbl_8055122C; }

// 0x803F04C4: constructor (vptr lbl_8049CAC8, zeroed words, 0x1D0-byte table at +0x10)
// NONMATCHING: 85% the 58-pair store loop is unrolled 2x by speed mode (original is a plain bdnz loop)
extern "C" char* fn_803F04C4(char* self) {
    *(unsigned long*)(self + 4) = 0;
    *(unsigned long*)(self + 8) = 0;
    *(unsigned long*)(self + 0xc) = 0;
    *(char**)self = lbl_8049CAC8;
    char* q = self + 0xc;
    long n = 0x3a;
    while (n--) {
        *(unsigned long*)(q + 4) = 0;
        q += 8;
        *(unsigned long*)q = 0;
    }
    *(unsigned char*)(self + 0x1e0) = 0;
    *(unsigned char*)(self + 0x1e1) = 0;
    *(unsigned char*)(self + 0x1e2) = 0;
    memset(self + 0x10, 0, 0x1d0);
    return self;
}

// 0x803F0544: test self->v8(); create an object with the factory at +4, call its virtual pair, then
// the callback at +8 with (arg2, arg1, 5). Returns 1 unless the test failed.
extern "C" long fn_803F0544(char* self, long arg1, void* arg2) {
    if (((SA*)self)->v8() == 0) {
        void* r31;
        void* (*fac)(void*) = *(void* (**)(void*))(self + 4);
        if (fac) r31 = fac(arg2);
        else r31 = 0;
        if (r31 != 0) {
            void* t = ((SA*)r31)->v6();
            long res = ((SB*)t)->v6(arg1, r31);
            if (res == 0) {
                if (*(void**)(self + 8)) {
                    ((void (*)(void*, long, long))(*(void**)(self + 8)))(arg2, arg1, 5);
                }
            }
        }
        return 1;
    }
    return 0;
}

// 0x803F0630: as fn_803F0544 but stores the callback result (cb(arg3, arg1)) through arg2
// NONMATCHING: 94.6% prologue uses stmw r27 where the original calls _savegpr_27
extern "C" long fn_803F0630(char* self, long arg1, long* arg2, void* arg3) {
    if (((SA*)self)->v8() == 0) {
        void* r31;
        void* (*fac)(void*) = *(void* (**)(void*))(self + 4);
        if (fac) r31 = fac(arg3);
        else r31 = 0;
        if (r31 != 0) {
            void* t = ((SA*)r31)->v6();
            long res = ((SC*)t)->v7(arg1, arg2, r31);
            if (res == 0) {
                long v;
                long (*cb)(void*, long) = *(long (**)(void*, long))(self + 0xc);
                if (cb) v = cb(arg3, arg1);
                else v = 0;
                *arg2 = v;
            }
        }
        return 1;
    }
    return 0;
}

// 0x803F08D0: reference-counted handle assignment: *self = a->v10(b) handle, through the virtual calls
// (sret = self). NONMATCHING: 74% handle release sequence (cr1 use) and register order
extern "C" void fn_803F47C4(void** dst, void* src, long n);
extern "C" void fn_803F08D0(void** self, char* a, char* b, void* d) {
    void* c = ((void* (*)(void*, void*))VT(a, 0x28))(a, b);
    if (c == 0) {
        void* (*fac)(void*) = *(void* (**)(void*))(a + 4);
        void* x = 0;
        if (fac) x = fac(d);
        if (x != 0) {
            ((void (*)(void*, void*, void*))VT(x, 0x38))(self, x, b);
            return;
        }
        *self = 0;
    } else if (*(long*)(b + 8) != -1) {
        void* tmp;
        ((void (*)(void*, void*, void*, void*))VT(c, 0x18))(&tmp, c, d, *(void**)b);
        fn_803F47C4(self, tmp, *(long*)(b + 8));
        if (tmp) {
            long* rc = (long*)((char*)tmp + 4);
            if (*rc > 1) *rc -= 1;
            else ((SI*)tmp)->v0(1);
        }
    } else {
        ((void (*)(void*, void*, void*, void*))VT(c, 0x18))(self, c, d, *(void**)b);
    }
}

// 0x803F0A3C / 0A44 / 0A4C: flag bytes at +0x1E0 / +0x1E1 / +0x1E2
extern "C" unsigned long fn_803F0A3C(char* self) { return *(unsigned char*)(self + 0x1e0); }
extern "C" unsigned long fn_803F0A44(char* self) { return *(unsigned char*)(self + 0x1e1); }
extern "C" unsigned long fn_803F0A4C(char* self) { return *(unsigned char*)(self + 0x1e2); }

// 0x803F0A54: table entry self[0x10 + 4 * key->word1]
extern "C" void* fn_803F0A54(char* self, char* key) {
    return *(void**)(self + ((*(unsigned long*)(key + 4)) << 2) + 0x10);
}

// 0x803F0A68: returns the first test value if nonzero, else creates an object and returns its v11(arg1, obj)
// NONMATCHING: 97.6% one instruction off in the epilogue layout
extern "C" long fn_803F0A68(char* self, long arg1, void* arg2) {
    long c = ((SA*)self)->v8();
    if (c != 0) return c;
    void* r31;
    void* (*fac)(void*) = *(void* (**)(void*))(self + 4);
    if (fac) r31 = fac(arg2);
    else r31 = 0;
    if (r31 != 0) {
        void* t = ((SA*)r31)->v6();
        return ((SF*)t)->v9(arg1, r31);
    }
    return 0;
}

// 0x803F0B20: as fn_803F0A68 with v12 returning a pointer; returns arg2 when the test is nonzero
// NONMATCHING: 91.5% register allocation of the factory result
extern "C" void* fn_803F0B20(char* self, long arg1, void* arg2) {
    if (((SA*)self)->v8() != 0) return arg2;
    void* r31;
    void* (*fac)(void*) = *(void* (**)(void*))(self + 4);
    if (fac) r31 = fac(arg2);
    else r31 = 0;
    if (r31 != 0) {
        void* t = ((SA*)r31)->v6();
        return ((SG*)t)->v10(arg1, r31);
    }
    return 0;
}

// NONMATCHING: 92.8% the search pointer is set up as self + 4*i (target adds 0x10 to the loaded pointer)
// 0x803F0D70: index of the first nonzero word at self[0x10 + 4 * i] for i in (idx, 0x74), else 0x74
extern "C" unsigned long fn_803F0D70(char* self, unsigned long idx) {
    unsigned long i = idx + 1;
    char* p = self + (i << 2);
    for (; i < 0x74; i++, p += 4) {
        if (*(unsigned long*)(p + 0x10)) return i;
    }
    return 0x74;
}

// NONMATCHING: 99.3% register order around the virtual call
// 0x803F0DB4: nonzero if the slot self[0x10 + 4 * obj->v1()] is set
extern "C" long fn_803F0DB4(char* self, void* obj) {
    return *(unsigned long*)(self + 0x10 + (((long (*)(void*))((*(void***)obj)[3]))(obj) << 2)) != 0;
}

// 0x803F0E08: stores obj in the slot self[0x10 + 4 * obj->v1()] and bumps the flag bytes
extern "C" void fn_803F0E08(char* self, SH* obj) {
    long idx = obj->v1();
    *(void**)(self + 0x10 + (idx << 2)) = obj;
    *(unsigned char*)(self + 0x1e0) += 1;
    long b1 = (obj->v2() & 2) != 0;
    *(unsigned char*)(self + 0x1e1) += b1;
    long b2 = (obj->v2() & 4) != 0;
    *(unsigned char*)(self + 0x1e2) += b2;
}

// 0x803F1054: tail call to the array destructor 0x803F33AC
extern "C" void fn_803F1054() { fn_803F33AC(); }

// 0x803F32C0: deleting destructor (vptr lbl_8049CC0C; the two owned pointers at +0x18/+0x1C get v0(1))
// NONMATCHING: 98.7% register order of the loop pointer
extern "C" char* fn_803F32C0(char* self, short del) {
    if (self) {
        *(char**)self = lbl_8049CC0C;
        for (unsigned long i = 0; i < 2; i++) {
            SI* o = *(SI**)(self + 0x18 + i * 4);
            if (o) o->v0(1);
        }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F3378: constructor (vptr lbl_8049CC0C, zeroed words and bytes)
extern "C" char* fn_803F3378(char* self) {
    *(char**)self = lbl_8049CC0C;
    *(unsigned long*)(self + 4) = 0;
    *(unsigned long*)(self + 8) = 0;
    *(unsigned long*)(self + 0xc) = 0;
    *(unsigned char*)(self + 0x10) = 0;
    *(unsigned char*)(self + 0x11) = 0;
    *(unsigned long*)(self + 0x14) = 0;
    *(unsigned long*)(self + 0x18) = 0;
    *(unsigned long*)(self + 0x1c) = 0;
    return self;
}

// 0x803F33AC: destroys the array lbl_8054EE40 (element destructor fn_803F32C0, cookie fn_803F33EC)
extern "C" void fn_803F33AC() {
    __destroy_new_array3(lbl_8054EE40, (void*)fn_803F32C0, (void*)fn_803F33EC, 0);
    lbl_8054EE40 = 0;
}
