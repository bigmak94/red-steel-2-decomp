// Magma widget TU (packet D0695), 0x803DE874-0x803DF568, speed mode (default "magma" profile, no mode include).
// Four keyed-lookup entry points (0x803DE874..0x803DEB24) over a holder object, a key helper, a small
// vector of pointers with resize/insert, a second vector-growth helper, and the class kit of the widget
// (class id, QueryInterface, deleting destructors) with the static initialiser and its registrar.

// key record: {u32, s16 x, s16 y, u8, u32} (16 bytes)
struct Key { unsigned long w0; short x; short y; unsigned char b8; unsigned long wC; };

// holder object: sub-object at +0x08, flag byte at +0x10 (bit 0x80 enables the keyed path)
struct CoordTransform {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual void transform(short* xy);
};

struct Holder { char p0[8]; void* sub; char p10[4]; unsigned char flags; };

// the widget: holder pointer at +0x14
struct Self { char p0[0x14]; Holder* h; };

// pointer vector {data, size, cap}
struct VecP { void** data; long size; long cap; };

// element of a pointer vector at +4: {flag byte, VecP}
struct A { unsigned char b0; unsigned char p[3]; VecP vec; };

// vtable slot helper: slot at byte offset `off` of the object's vtable
#define VFN(obj, off) (((void**)(*(void***)(obj)))[(off) / 4])

// class descriptor (0x15 bytes)
struct ClassDesc {
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern long lbl_80551058;
extern unsigned long lbl_80551198, lbl_80551190, lbl_80551178, lbl_80550F28, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern void (*lbl_8054DA1C)(void*);               // delete hook of Magma (called through a pointer)
extern char lbl_8049B988[], lbl_8049B1A8[], lbl_80497EA0[], lbl_80498DE8[], lbl_80497E88[], lbl_80497F70[];
extern char lbl_8049B600[], lbl_8049B780[], lbl_8049B970[], lbl_8049B964[];
extern char lbl_8054D970, lbl_8054EDB8;
extern void* lbl_8054EDBC;                         // registrar object (vptr only)
extern ClassDesc lbl_805445E0;                     // static class descriptor
extern char lbl_805445F8[], lbl_80544604[], lbl_80544610[];

extern "C" {
long fn_803DB370(void* self, void* rec);
long fn_803DB1F4(void* self, void* rec);
long fn_803DB4EC(void* self, void* rec);
long fn_803DB668(void* self, void* rec);
long fn_803D7C98(void* v, unsigned char* key);
void* fn_803B780C(void* h);
void fn_803DEC08(Self* self, Key* k);
long fn_803D2074(void* o, Key* k, long arg);
long fn_803D23CC(void* o, Key* k, long arg, long f);
long fn_803D2778(void* o, Key* k, long arg);
long fn_803D2964(void* o, Key* k, long arg);
void fn_803DCBA8(void* self, void* a, long b);
void fn_803D4654(void* o, void* a, long b);
void fn_803DCBE0(void* self, unsigned char* p);
void fn_803D4690(void* o, unsigned char* p);
void* fn_803D3A90(void* o, unsigned char* key);
void* fn_803D5B5C(void* o);
void* fn_803B75BC(void* h, unsigned char* key, long mode);
void* fn_803D4C30(void* o, unsigned char* key);
void* fn_803D3BCC(void* o, unsigned char* key);
void fn_803DEF94(VecP* v, unsigned long n, void* unused);
void fn_803A11A0(void* v, unsigned long n);
void fn_803DF108(VecP* v, unsigned long n);
void fn_803A12E0();
void fn_803A139C(void* buf, unsigned long cap, unsigned char* flag);
void fn_803A131C(void* buf, long del);
void* memset(void* p, int c, unsigned long n);
void* memcpy(void* d, const void* s, unsigned long n);
void fn_804012AC(void* obj);
void fn_80402030(void* obj);
void fn_804012E8(void* self, long del);
void fn_804008CC(void* self, long del);
void fn_8040085C(void* obj, long size, long cnt, long a, long b);
void fn_802A5A10(void* p);
void __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803DF4D8(void* self, short del);
void* fn_803DF46C(void* self, short del);
}

// 0x803DE874: keyed lookup, flag bit 0x80 on the holder; then fn_803D2074 on the resolved object
extern "C" long fn_803DE874(Self* self, Key* k, long arg) {
    long found;
    fn_803DB370(self, k);
    found = 0;
    if ((self->h->flags >> 7) & 1) {
        unsigned char c = k->b8;
        if (fn_803D7C98(self, &c)) found = 1;
    }
    if (found) {
        void* o = fn_803B780C(self->h);
        Key t;
        t.w0 = k->w0; t.x = k->x; t.y = k->y; t.b8 = k->b8; t.wC = k->wC;
        fn_803DEC08(self, &t);
        return fn_803D2074(o, &t, arg);
    }
    return 0;
}

// 0x803DE958: same shape, calls fn_803D23CC with a fourth argument of 1
extern "C" long fn_803DE958(Self* self, Key* k, long arg) {
    long found;
    fn_803DB1F4(self, k);
    found = 0;
    if ((self->h->flags >> 7) & 1) {
        unsigned char c = k->b8;
        if (fn_803D7C98(self, &c)) found = 1;
    }
    if (found) {
        void* o = fn_803B780C(self->h);
        Key t;
        t.w0 = k->w0; t.x = k->x; t.y = k->y; t.b8 = k->b8; t.wC = k->wC;
        fn_803DEC08(self, &t);
        return fn_803D23CC(o, &t, arg, 1);
    }
    return 0;
}

// 0x803DEA40: same shape, calls fn_803D2778
extern "C" long fn_803DEA40(Self* self, Key* k, long arg) {
    long found;
    fn_803DB4EC(self, k);
    found = 0;
    if ((self->h->flags >> 7) & 1) {
        unsigned char c = k->b8;
        if (fn_803D7C98(self, &c)) found = 1;
    }
    if (found) {
        void* o = fn_803B780C(self->h);
        Key t;
        t.w0 = k->w0; t.x = k->x; t.y = k->y; t.b8 = k->b8; t.wC = k->wC;
        fn_803DEC08(self, &t);
        return fn_803D2778(o, &t, arg);
    }
    return 0;
}

// 0x803DEB24: same shape, calls fn_803D2964
extern "C" long fn_803DEB24(Self* self, Key* k, long arg) {
    long found;
    fn_803DB668(self, k);
    found = 0;
    if ((self->h->flags >> 7) & 1) {
        unsigned char c = k->b8;
        if (fn_803D7C98(self, &c)) found = 1;
    }
    if (found) {
        void* o = fn_803B780C(self->h);
        Key t;
        t.w0 = k->w0; t.x = k->x; t.y = k->y; t.b8 = k->b8; t.wC = k->wC;
        fn_803DEC08(self, &t);
        return fn_803D2964(o, &t, arg);
    }
    return 0;
}

// 0x803DEC08: converts the two shorts of a key through the holder's sub-object (vtable slot 0x5C)
extern "C" void fn_803DEC08(Self* self, Key* k) {
    Holder* hd = self->h;
    short t[2];
    t[0] = k->x;
    t[1] = k->y;
    ((CoordTransform*)hd->sub)->transform(t);
    k->x = t[0];
    k->y = t[1];
}

// 0x803DEC6C: pointer-vector element lookup and update; each step is a keyed test on a copy of the flag byte
// NONMATCHING: 96.1% flag-byte temporaries sit in packed bytes (the original uses 4-byte slots, frame 0x60 not 0x40), prologue uses _savegpr_24; logic verified
struct KeyB { unsigned char v; KeyB(unsigned char c) { v = c; } };
extern "C" long fn_803DEC6C(Self* self, A* a, unsigned long index, long mode, long extra) {
    void* o = fn_803B780C(self->h);
    Holder* h = self->h;
    void* res = (index < (unsigned long)a->vec.size) ? a->vec.data[index] : 0;
    KeyB t30(a->b0);
    if (!fn_803D7C98(res, &t30.v)) {
        KeyB t2c(a->b0);
        res = fn_803D3A90(o, &t2c.v);
        if (!res) {
            if (mode != 4) {
                void* q = fn_803D5B5C(o);
                KeyB t28(a->b0);
                void* r25 = fn_803D3A90(q, &t28.v);
                long r5v = 0;
                if (r25) {
                    void* t = *(void**)((char*)r25 + 0x14);
                    r5v = t ? ((long (*)(void*, long))VFN(t, 0xc))(t, lbl_80551058) : 0;
                }
                KeyB t24(a->b0);
                if (((long (*)(void*, void*, long, void*, void*))VFN(self, 0xb8))(self, &t24.v, r5v, r25, &res) == 0)
                    res = 0;
            }
            KeyB t20(a->b0);
            if (!fn_803D7C98(res, &t20.v)) {
                if (mode != 4) {
                    KeyB t1c(a->b0);
                    res = fn_803B75BC(h, &t1c.v, mode);
                } else {
                    res = 0;
                }
                KeyB t18(a->b0);
                if (!fn_803D7C98(res, &t18.v)) {
                    KeyB t14(a->b0);
                    res = fn_803D4C30(o, &t14.v);
                    KeyB t10(a->b0);
                    if (!fn_803D7C98(res, &t10.v)) {
                        KeyB tc(a->b0);
                        res = fn_803D3BCC(o, &tc.v);
                        if (!res) return 0;
                    }
                }
            }
        }
    }
    // failure path: grow or shrink the vector to index+1, then store and call the element's slot 0xAC
    if (index >= (unsigned long)a->vec.size) {
        unsigned long want = index + 1;
        if (want > (unsigned long)a->vec.size) {
            unsigned char z = 0;
            fn_803DEF94(&a->vec, want - a->vec.size, &z);
        } else if (want < (unsigned long)a->vec.size) {
            a->vec.size -= a->vec.size - want;
        }
    }
    a->vec.data[index] = res;
    return ((long (*)(void*, void*, long, long, long))VFN(res, 0xac))(res, a, index + 1, mode, extra);
}

// 0x803DEEE0: forwards to the holder's sub-object, then to fn_803D4654 with index+1
extern "C" void fn_803DEEE0(void* self, void* a, long b) {
    fn_803DCBA8(self, a, b);
    fn_803D4654(fn_803B780C(((Self*)self)->h), a, b + 1);
}

// 0x803DEF38: two flag-byte copies of *p, one for each callee
extern "C" void fn_803DEF38(void* self, unsigned char* p) {
    struct KeyByte { unsigned char value; };
    KeyByte a;
    a.value = *p;
    fn_803DCBE0(self, &a.value);
    void* o = fn_803B780C(((Self*)self)->h);
    KeyByte b;
    b.value = *p;
    fn_803D4690(o, &b.value);
}

// 0x803DEF94: append n zeroed pointers (the third argument is not read, as in the original)
#pragma push
#pragma opt_propagation off
extern "C" void fn_803DEF94(VecP* v, unsigned long n, void* unused) {
    if (n > (unsigned long)v->cap || (unsigned long)v->size > (unsigned long)v->cap - n) {
        unsigned long extra = (unsigned long)v->size + n - (unsigned long)v->cap;
        fn_803A11A0(v, extra);
        goto grow;
    }
    memset((char*)v->data + v->size * 4, 0, n * 4);
    v->size += n;
    return;
grow:
    fn_803DF108(v, n);
}
#pragma pop

// 0x803DF030: class id of this widget
extern "C" unsigned long fn_803DF030() { return lbl_80551198; }

// 0x803DF038 / 0x803DF0A0: QueryInterface by class id (this or 0)
extern "C" void* fn_803DF038(void* self, unsigned long id) {
    if (id == lbl_80551198) return self;
    if (id == lbl_80551190) return self;
    if (id == lbl_80551178) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803DF0A0(void* self, unsigned long id) {
    if (id == lbl_80551198) return self;
    if (id == lbl_80551190) return self;
    if (id == lbl_80551178) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803DF108: vector growth: new storage with the old elements first, n zeroed slots after them,
// capacity grows by 3/5 (cap < 0x15555555) or 1/2 (cap < 0x2AAAAAAA), else to 0x3FFFFFFF.
// NONMATCHING: 95.6% every instruction of the body matches (logic verified block by block); the prologue differs: the original calls _savegpr_27/_restgpr_27 for r27-r31, this profile (-use_lmw_stmw on) emits stmw/lmw
struct Buf { void** begin; long cnt; long cap; long* link; long old; };
extern "C" void fn_803DF108(VecP* v, unsigned long n) {
    Buf b;
    b.begin = 0; b.cnt = 0; b.cap = 0; b.link = (long*)&v->cap; b.old = 0;
    unsigned long cap = v->cap;
    unsigned long need = (unsigned long)v->size + n - cap;
    if (need > 0x3FFFFFFFul - cap) fn_803A12E0();
    unsigned long g2, g1;
    unsigned long newcap;
    if (cap < 0x15555555ul) {
        g1 = (3 * (cap + 1)) / 5;
        newcap = cap + *(g1 < need ? &need : &g1);
    } else if (cap < 0x2AAAAAAAul) {
        g2 = (cap + 1) / 2;
        newcap = cap + *(g2 < need ? &need : &g2);
    } else {
        newcap = 0x3FFFFFFFul;
    }
    unsigned char flag = 0;
    fn_803A139C(&b, newcap, &flag);
    b.old = v->size;
    memset((char*)b.begin + v->size * 4 + b.cnt * 4, 0, n * 4);
    b.cnt += n;
    void** d = v->data;
    long cnt2 = (d + v->size) - d;
    b.old -= cnt2;
    long bytes = cnt2 * 4;
    memcpy((char*)b.begin + b.old * 4, d, bytes);
    memset(d, 0, bytes);
    b.cnt += cnt2;
    v->size = 0;
    {
        long tc = v->cap; v->cap = b.cap; b.cap = tc;
        void** td = v->data; v->data = b.begin; b.begin = td;
    }
    v->size = b.cnt;
    b.cnt = 0;
    fn_803A131C(&b, -1);
}

// 0x803DF300: static initialiser: class descriptor, the registrar object with eight registration steps,
// and the second object (0x44 bytes) with its vtable and deleting destructor
extern "C" void fn_803DF300() {
    ClassDesc* d = &lbl_805445E0;
    d->name = lbl_8049B988 + 0x14;
    d->idptr = &lbl_8054D970;
    d->p8 = 0;
    d->pC = &lbl_8054EDB8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EDBC);
    lbl_8054EDBC = lbl_80497EA0; fn_80402030(&lbl_8054EDBC);
    lbl_8054EDBC = lbl_80498DE8; fn_80402030(&lbl_8054EDBC);
    lbl_8054EDBC = lbl_8049B1A8; fn_80402030(&lbl_8054EDBC);
    lbl_8054EDBC = lbl_80497E88; fn_80402030(&lbl_8054EDBC);
    lbl_8054EDBC = lbl_80497F70; fn_80402030(&lbl_8054EDBC);
    lbl_8054EDBC = lbl_8049B600; fn_80402030(&lbl_8054EDBC);
    lbl_8054EDBC = lbl_8049B780; fn_80402030(&lbl_8054EDBC);
    lbl_8054EDBC = lbl_8049B970; fn_80402030(&lbl_8054EDBC);
    __register_global_object(&lbl_8054EDBC, (void*)fn_803DF4D8, lbl_805445F8);
    fn_8040085C(lbl_80544610, 0x44, 1, 0, 0);
    *(void**)lbl_80544610 = (void*)lbl_8049B964;
    __register_global_object(lbl_80544610, (void*)fn_803DF46C, lbl_80544604);
}

// 0x803DF46C: deleting destructor of the second object (base destructor, then the delete hook)
extern "C" void* fn_803DF46C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803DF4D8: destructor of the registrar object (eight nested null checks around the base destructor)
extern "C" void* fn_803DF4D8(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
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
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803DF550 / 0x803DF55C: address of the static class descriptor
extern "C" void* fn_803DF550() { return &lbl_805445E0; }
extern "C" void* fn_803DF55C() { return &lbl_805445E0; }
