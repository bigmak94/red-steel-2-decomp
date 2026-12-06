// Magma "MGM:Font" packet D0714 (0x803F042C-0x803F33EC). Speed mode = default "magma" profile.
// Object layout: vptr at +0, fn ptrs at +4/+8/+0xC, handle words at +0x10.., flag bytes at +0x1E0..+0x1E2.
// Not written: fn_803F1058 (8808 bytes, a 116-record string/widget table init), see the report.

#define VT(o, off) ((*(void***)(o))[(off) / 4])

// virtual-slot classes: a declared index k is at vptr + 8 + 4k in this build; a target offset T is index (T - 8) / 4
struct SA { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual void v7(); virtual long v8(); };
struct SB { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual long v6(long, void*); };
struct SC { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual long v7(long, long*, void*); };
struct SF { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual void v7(); virtual void v8(); virtual long v9(long, void*); };
struct SG { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void* v10(long, void*); };
struct SH { virtual void v0(); virtual long v1(); virtual long v2(); };
struct SI { virtual void v0(long); };
struct SVirt3 { virtual void v0(); virtual void v1(); virtual void v2(); virtual long v3(void*); };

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
extern "C" long fn_803F042C(void* unused, void* obj) {
    long r;
    if (obj) r = ((SVirt3*)obj)->v3(lbl_8055122C);
    else r = 0;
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

#pragma use_lmw_stmw off
struct SV8 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8(); };
struct SV6 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); };
struct SV4 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void* v4(void*, void*, void*, void*); };
struct SV3 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*, void*, void*); };
// 0x803F071C: lookup-and-dispatch: c = a->v(0x28)(); if c == 0 use the factory at +4 and a->v(0x20)/v(0x18) chain,
// else call c->v(0x18) with a temp out and release it. Returns 0, 1 or the object from the chain.
extern "C" void fn_803F3AA8(void* a, void* b, void* c);
// NONMATCHING: 96.1% vptr load of the sret call uses r5/r6 not r12 (VT macro form)
extern "C" long fn_803F071C(char* a, char* b, void* cc, void* d, void* e) {
    void* c = ((SV8*)a)->v8();
    if (c == 0) {
        void* (*fac)(void*) = *(void* (**)(void*))(a + 4);
        void* r = fac ? fac(e) : 0;
        if (r != 0) {
            void* t = ((SV6*)r)->v6();
            void* r2 = ((SV4*)t)->v4(b, cc, d, r);
            if (r2 != 0) {
                void (*f)(void*, void*, void*) = *(void (**)(void*, void*, void*))(a + 8);
                if (f) f(e, b, d);
            }
            return (long)r2;
        }
        return 0;
    }
    if (*(long*)(b + 8) != -1) {
        void* tmp;
        ((void (*)(void*, void*, void*, void*))VT(c, 0x18))(&tmp, c, e, *(void**)b);
        fn_803F3AA8(tmp, *(void**)(b + 8), cc);
        ((SV3*)c)->v3(e, tmp, *(void**)b);
        if (tmp) {
            long* rc = (long*)((char*)tmp + 4);
            if (*rc <= 1) {
                if (tmp) ((SI*)tmp)->v0(1);
            } else *rc -= 1;
        }
    } else {
        ((SV3*)c)->v3(e, cc, *(void**)b);
    }
    return 1;
}

#pragma use_lmw_stmw on

// 0x803F08D0: reference-counted handle assignment: *self = a->v10(b) handle, through the virtual calls
// (sret = self). NONMATCHING: 80.7% vptr loads use r5/r6 not r12, handle-null path register order
extern "C" void fn_803F47C4(void** dst, void* src, long n);
extern "C" void fn_803F08D0(void** self, char* a, char* b, void* d) {
    void* c = ((void* (*)(void*, void*))VT(a, 0x28))(a, b);
    if (c == 0) {
        void* (*fac)(void*) = *(void* (**)(void*))(a + 4);
        void* x = fac ? fac(d) : 0;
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
            else if (tmp) ((SI*)tmp)->v0(1);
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

// NONMATCHING: 86.4% state kept in a stack slot in the target (ours in a register); constant hoisting differs
// 0x803F0BE0: state loop over b: state = b->v38(0); while ((unsigned)(state-1) <= 0x72) { s = {tmp, state, -1, 0};
// tmp = fn_803F3404(state, lbl); s.h = tmp (ref++); release tmp; res = b->v28(&s); release s.h;
// if (!fn_803F0DB4(a, res)) fn_803F0E08(a, res); state = b->v38(state); }
#pragma use_lmw_stmw off
extern char lbl_8054EE20;
extern "C" long fn_803F0DB4(char* self, void* obj);
extern "C" void fn_803F0E08(char* self, SH* obj);
extern "C" void fn_803F3404(void* out, long state, void* lbl);
struct SBM { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8(void*); virtual void v9(); virtual void v10(); virtual void v11(); virtual long v12(long); };
struct BSRec { void* h; long state; long last; unsigned char flag; };
extern "C" void fn_803F0BE0(char* a, char* b) {
    void* tmp;
    BSRec s;
    long state = ((SBM*)b)->v12(0);
    long m1 = -1;
    unsigned char zf = 0;
    s.last = m1;
    s.flag = zf;
    while ((unsigned long)(state - 1) <= 0x72) {
        fn_803F3404(&tmp, state, &lbl_8054EE20);
        s.h = tmp;
        if (tmp) ((long*)tmp)[1] += 1;
        if (tmp) {
            long* rc = (long*)((char*)tmp + 4);
            if (*rc <= 1) {
                if (tmp) ((SI*)tmp)->v0(1);
            } else *rc -= 1;
        }
        s.state = state;
        s.last = m1;
        s.flag = zf;
        void* res = ((SBM*)b)->v8(&s);
        BSRec* p = &s;
        if (p != 0) {
            void* h2 = s.h;
            if (h2) {
                long* rc = (long*)((char*)h2 + 4);
                if (*rc <= 1) {
                    if (h2) ((SI*)h2)->v0(1);
                } else *rc -= 1;
            }
        }
        if (!fn_803F0DB4(a, res)) fn_803F0E08(a, (SH*)res);
        state = ((SBM*)b)->v12(state);
    }
}

#pragma use_lmw_stmw on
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

// NONMATCHING: 90.0% local array / register order of sent vs arr pointer
// 0x803F0EC8: one-time init (lbl_8054EE38 flag): a local stack object lb (sentinel words, count at +0x44, -1 at +0x4C)
// is drained with fn_803E2984(lb, 1); each step compares b->v3()/a->v3() and copies nonzero fields of b's result into a's.
extern "C" void fn_803F1058();
extern "C" void fn_803E2984(void* lb, long k);
extern unsigned char lbl_8054EE38;
extern void* lbl_80550FC0;
struct SQ { virtual void v0(); virtual void v1(); virtual void v2(); virtual void* v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(void*); };
#pragma use_lmw_stmw off
extern "C" void fn_803F0EC8() {
    fn_803F1058();
    if (lbl_8054EE38 != 0) return;
    char lb[0x50];
    void* sent = lbl_80550FC0;
    *(void**)(lb + 0) = sent;
    *(void**)(lb + 4) = sent;
    void** arr = (void**)(lb + 8);
    arr[0] = sent;
    *(long*)(lb + 0x48) = 0;
    *(long*)(lb + 0x4c) = -1;
    *(long*)(lb + 0x44) = 0 + 1;
    while (*(long*)(lb + 0x44) != 0) {
        long n = *(long*)(lb + 0x44);
        void* b;
        void* a = arr[n - 1];
        if (a != sent) {
            b = arr[n - 2];
            if (n == 0) a = 0;
            void* z1 = ((SQ*)b)->v3();
            if (((SQ*)a)->v3() != z1) {
                void* z2 = ((SQ*)b)->v3();
                ((SQ*)((SQ*)a)->v3())->v11(z2);
                void* z3 = ((SQ*)b)->v3();
                void* y = ((SQ*)a)->v3();
                if (((long*)z3)[1]) ((long*)y)[1] = ((long*)z3)[1];
                if (((long*)z3)[2]) ((long*)y)[2] = ((long*)z3)[2];
                if (((long*)z3)[3]) ((long*)y)[3] = ((long*)z3)[3];
            }
        }
        fn_803E2984(lb, 1);
    }
    lbl_8054EE38 = 1;
}

#pragma use_lmw_stmw on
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
