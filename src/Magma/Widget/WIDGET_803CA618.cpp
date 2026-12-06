#pragma use_lmw_stmw off
// Magma widget TU at 0x803CA618 (packet D0666): record factories (12-byte ref-counted objects with a
// vtable chain), rect/size setters from a virtual getter, an item-list refresh, a pointer-vector clear with
// reference release, class-id tests and the TU's static initialiser. Speed mode = the default "magma"
// profile (no extra header).

// Widget/source object as used here (fields by offset).
struct Wg {
    void* vt;                                  // 0x00
    unsigned long f04;                         // 0x04
    char p08[0x10];                            // 0x08..0x17
    unsigned short u18;                        // 0x18
    short rect[4];                             // 0x1A..0x21
    char p22[2];                               // 0x22..0x23
    void** items;                              // 0x24
    long count;                                // 0x28
    char p2c[0x18];                            // 0x2C..0x43
    unsigned long u44;                         // 0x44
    long u48;                                  // 0x48
    unsigned char u4c;                         // 0x4C
};

// 12-byte record: vptr, reference count, payload.
struct Rec12 {
    void* vt;                                  // 0x00
    long rc;                                   // 0x04
    long f8;                                   // 0x08
};

// Vector of reference-counted pointers: {begin, count, capacity}.
struct PtrVec {
    void** begin;                              // 0x00
    long count;                                // 0x04
    long cap;                                  // 0x08
};

// Reference-counted sub-object at +4 of each element: vptr at +4, count at +8.
struct RefSub {
    virtual void release(long del);            // slot at +8 of the sub-object's vtable
    long rc;                                   // 0x04 (element + 8)
};

#define VFN(obj, off) (((void**)*(void**)(obj))[(off) / 4])   // virtual slot at byte offset `off`

// Sink objects: the virtual call at +0x44 is slot 15 (byte offset 8 + 4 i).
struct VSink {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(unsigned long a, long b);
};

// Source objects: the virtual getter at +0x28 is called as a C++ virtual call (v8: two header words
// precede the slots, so the byte offset of v_i is 8 + 4 i).
struct VSrc {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4();
    virtual void* v5(); virtual void* v6(); virtual void* v7(); virtual void* v8();
};

extern unsigned char lbl_8053F444[];           // singleton (12 bytes), flag byte at +8, vptr at +0
extern unsigned char lbl_8053F428[];           // singleton (12 bytes), flag byte at +8
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497434[], lbl_80497400[];   // vtables
extern char lbl_80542558[];                    // static object returned by fn_803CACD8 / fn_803CACE4
extern long lbl_80551290;                      // default 32-bit value
extern unsigned char lbl_8055128C;             // default flag byte
extern short lbl_8054EE68[4];                  // default rectangle
extern short lbl_8054ED40[4];                  // default rectangle (initialised in fn_803CAE58)
extern unsigned long lbl_805510E8, lbl_80550F28, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern void* (*lbl_8054DA18)(unsigned long, unsigned long);   // Magma new hook
extern void (*lbl_8054DA1C)(void*);            // Magma delete hook

extern "C" {
void* fn_80400B98(void* singleton);            // allocator: new through a singleton
void fn_803C9A00(Wg* self, short* rect, long n);
long fn_803D8DF8(void* item, unsigned long v, unsigned short step, long flag, long extra);
void fn_803CADB0(PtrVec* self, long n, unsigned char* unused);
void fn_804008CC(void* self, long del);        // base-class destructor (0x54-byte object)
void fn_804012E8(void* self, long del);        // registrar base destructor
void fn_802A5A10(void* p);                     // operator delete
void fn_802A61B4(void* self, long c, long d);  // pointer-to-member call helper (pmf address in r12)
void __ptmf_scall(long a, long b, long c, long d);
void* fn_803CB58C(void* self, short del);
long __ptmf_test(void* pmf);
}

// 0x803CA618: factory of a 12-byte record from the source's +0x44 value; *out = record (refcount +1)
extern "C" void fn_803CA618(Rec12** out, Wg* src) {
    Rec12* r;
    if (lbl_8053F444[8] != 0) r = (Rec12*)fn_80400B98(lbl_8053F444);
    else r = (Rec12*)lbl_8054DA18(0xc, 0);
    if (r) {
        unsigned long v = src->u44;
        r->vt = lbl_80497488;
        r->rc = 0;
        r->vt = lbl_8049C9E0;
        r->vt = lbl_80497434;
        r->f8 = v;
    }
    *out = r;
    if (r) r->rc = r->rc + 1;
}

// 0x803CA6D0: same factory with the value +0x44 / (u16)+0x18
extern "C" void fn_803CA6D0(Rec12** out, Wg* src) {
    Rec12* r;
    if (lbl_8053F444[8] != 0) r = (Rec12*)fn_80400B98(lbl_8053F444);
    else r = (Rec12*)lbl_8054DA18(0xc, 0);
    if (r) {
        unsigned long v = src->u44 / (unsigned short)src->u18;
        r->vt = lbl_80497488;
        r->rc = 0;
        r->vt = lbl_8049C9E0;
        r->vt = lbl_80497434;
        r->f8 = v;
    }
    *out = r;
    if (r) r->rc = r->rc + 1;
}

// 0x803CA790: factory with a byte payload (+0x4C) from the singleton lbl_8053F428
extern "C" void fn_803CA790(Rec12** out, Wg* src) {
    Rec12* r;
    if (lbl_8053F428[8] != 0) r = (Rec12*)fn_80400B98(lbl_8053F428);
    else r = (Rec12*)lbl_8054DA18(0xc, 0);
    if (r) {
        unsigned char b = src->u4c;
        r->vt = lbl_80497488;
        r->rc = 0;
        r->vt = lbl_8049C9E0;
        r->vt = lbl_80497400;
        *(unsigned char*)&r->f8 = b;
    }
    *out = r;
    if (r) r->rc = r->rc + 1;
}

// 0x803CA848: self.u18 = 1000 / value, value = *(virtual 0x28 of src) or the default
extern "C" void fn_803CA848(Wg* self, Wg* src) {
    long* p = (long*)((VSrc*)src)->v8();
    long v = (p == 0) ? lbl_80551290 : *p;
    self->u18 = (unsigned short)(1000 / v);
}

// 0x803CA8A8: self.rect = the 4 shorts of (virtual 0x28 of src) or the default
extern "C" void fn_803CA8A8(Wg* self, Wg* src) {
    short* p = (short*)((VSrc*)src)->v8();
    if (p == 0) p = lbl_8054EE68;
    self->rect[0] = p[0];
    self->rect[1] = p[1];
    self->rect[2] = p[2];
    self->rect[3] = p[3];
}

// NONMATCHING: 97.4% register choice for self/flag and the zero constant of the rectangle (the original reuses one zero register)
// 0x803CA910: self.rect = a rectangle from fn_803C9A00 (or the default when it is empty); zero if flag set
extern "C" void fn_803CA910(Wg* self, Wg* src) {
    unsigned char* p = (unsigned char*)((VSrc*)src)->v8();
    unsigned char flag = (p == 0) ? lbl_8055128C : *p;
    if (flag != 0) {
        self->rect[3] = 0;
        self->rect[2] = 0;
        self->rect[1] = 0;
        self->rect[0] = 0;
        return;
    }
    short r[4];
    int empty = 0;
    r[0] = 0; r[1] = 0; r[2] = 0; r[3] = 0;
    fn_803C9A00(self, r, 0);
    if (r[0] == 0 && r[1] == 0 && r[2] == 0 && r[3] == 0) empty = 1;
    if (empty) {
        r[0] = lbl_8054ED40[0];
        r[1] = lbl_8054ED40[1];
        r[2] = lbl_8054ED40[2];
        r[3] = lbl_8054ED40[3];
    }
    self->rect[0] = r[0];
    self->rect[1] = r[1];
    self->rect[2] = r[2];
    self->rect[3] = r[3];
}

// NONMATCHING: 99.4% register choice of the loop accumulator (the original keeps the flag in r29)
// 0x803CAA2C: self.u44 = value (value = *(virtual 0x28 of src) or the default), refresh every item
extern "C" void fn_803CAA2C(Wg* self, Wg* src) {
    unsigned long* p = (unsigned long*)((VSrc*)src)->v8();
    if (p == 0) p = (unsigned long*)&lbl_80551290;
    unsigned long v = *p;
    self->u44 = v;
    long flag = 1;
    unsigned long q = v / self->u18;
    if (self->u48 == (long)q) {
        flag = 0;
    } else {
        self->u48 = -1;
    }
    if (flag) self->u48 = (long)q;
    long any = 0;
    void** it = self->items;
    while (it != self->items + self->count) {
        any = ((any | fn_803D8DF8(*it, v, self->u18, flag, 0)) != 0);
        it = it + 1;
    }
}

// NONMATCHING: 99.4% register choice of the loop accumulator (the original keeps the flag in r28)
// 0x803CAB08: as fn_803CAA2C with value = u18 * *(virtual 0x28 of src)
extern "C" void fn_803CAB08(Wg* self, Wg* src) {
    long* p = (long*)((VSrc*)src)->v8();
    unsigned long step = self->u18;
    if (p == 0) p = &lbl_80551290;
    unsigned long v = step * (unsigned long)*p;
    self->u44 = v;
    long flag = 1;
    unsigned long q = v / self->u18;
    if (self->u48 == (long)q) {
        flag = 0;
    } else {
        self->u48 = -1;
    }
    if (flag) self->u48 = (long)q;
    long any = 0;
    void** it = self->items;
    while (it != self->items + self->count) {
        any = ((any | fn_803D8DF8(*it, v, self->u18, flag, 0)) != 0);
        it = it + 1;
    }
}

// NONMATCHING: 92.1% the original sets up `this` for the virtual call before the null test of the value (register allocation)
// 0x803CABEC: self->vt[0x44](*value of src's virtual 0x28 or the default byte, 0)
extern "C" void fn_803CABEC(void* self, Wg* src) {
    unsigned char* p = (unsigned char*)((VSrc*)src)->v8();
    if (p == 0) p = &lbl_8055128C;
    ((VSink*)self)->v15(*p, 0);
}

// 0x803CAC54: deleting destructor of the vector: release all elements, free the buffer, delete if del > 0
extern "C" void* fn_803CAC54(PtrVec* self, short del) {
    if (self) {
        if (self->begin) {
            long n = self->count;
            unsigned char sp8 = 0;
            fn_803CADB0(self, n, &sp8);
            lbl_8054DA1C(self->begin);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803CACD8 / 0x803CACE4: address of the static object
extern "C" void* fn_803CACD8() { return lbl_80542558; }
extern "C" void* fn_803CACE4() { return lbl_80542558; }

// 0x803CACF0: deleting destructor of the registrar object (six nested null checks around one base-dtor call)
extern "C" void* fn_803CACF0(void* self, short del) {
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
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803CAD60: returns the object when the id is one of six class ids, else 0
extern "C" long fn_803CAD60(long a, unsigned long b) {
    if (b != lbl_805510E8 && b != lbl_80550F28 && b != lbl_80551370 && b != lbl_80551150 && b != lbl_80550FC0 && b != lbl_80550FA8)
        return 0;
    return a;
}

// 0x803CADB0: release the last n elements of a pointer vector (each element: sub-object at +4, count at +8)
extern "C" void fn_803CADB0(PtrVec* self, long n, unsigned char* unused) {
    void** end = self->begin + self->count;
    self->count = self->count - n;
    while (n != 0) {
        end = end - 1;
        if (end != 0) {
            void* p = *end;
            if (p != 0) {
                RefSub* sub = (RefSub*)((char*)p + 4);
                if (sub->rc <= 1) {
                    if (sub != 0) sub->release(1);
                } else {
                    sub->rc = sub->rc - 1;
                }
            }
        }
        n = n - 1;
    }
}

// NONMATCHING: 73.4% the record-table loads of lbl_8042DF28 are CSE-ed differently (base register) and the frame differs; the registrations and guards match
// ---- 0x803CAE58: static initialiser of the Widget TU (class descriptor, registrars, record table, guards)
struct CDesc { const char* name; void* idptr; void* p8; void* pC; unsigned char b10, b11, b12, b13, b14; };
struct Vec3w { unsigned long x, y, z; };
struct Rec28 {                                 // 0x28-byte record of lbl_805425A8
    void* vt;                                  // 0x00
    unsigned long id;                          // 0x04 (0 = not registered)
    unsigned long a;                           // 0x08
    Vec3w v1;                                  // 0x0C
    Vec3w v2;                                  // 0x18
    unsigned char f;                           // 0x24
};
extern char lbl_8049AA78[], lbl_8054D918, lbl_8054ED38, lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[];
extern char lbl_80497E88[], lbl_80497F70[], lbl_8049A988[], lbl_80542570[], lbl_8049AA48[], lbl_8054257C[];
extern char lbl_8049AA58[];

extern char lbl_8049CAC8[], lbl_805428CC[], lbl_805428D8[];
extern char lbl_805428E4[], lbl_805428F0[], lbl_805428FC[], lbl_80542908[], lbl_80542914[];
extern char lbl_8049752C[], lbl_8049A874[], lbl_80497538[], lbl_80497468[], lbl_804977A0[], lbl_8049A880[];
extern char lbl_804977C0[], lbl_80499198[];
extern unsigned char lbl_8054EB9C, lbl_8054EB9D, lbl_8054EBAE, lbl_8054EBAF, lbl_8054EC9F, lbl_8054ED34, lbl_8054ED35;
extern void* lbl_8054ED3C;
extern Vec3w lbl_8042DF28;
extern Vec3w lbl_8049A9B8;
extern Vec3w lbl_8049A9AC;
extern Vec3w lbl_8049A9D0;
extern Vec3w lbl_8049A9C4;
extern Vec3w lbl_8049A9DC;
extern Vec3w lbl_8049A9F4;
extern Vec3w lbl_8049A9E8;
extern Vec3w lbl_8049AA0C;
extern Vec3w lbl_8049AA00;
extern Vec3w lbl_8049AA24;
extern Vec3w lbl_8049AA18;
extern Vec3w lbl_8049AA3C;
extern Vec3w lbl_8049AA30;
extern Rec28 lbl_805425A8[8];
extern void* lbl_8054EB84;
extern void* lbl_8054EB88;
extern void* lbl_8054ED30;
extern void* lbl_8054EC98;
extern void* lbl_80542588[3];   // (12 bytes: not small data, as in the original)
extern unsigned char lbl_805424F0[], lbl_8053F428[];
extern char lbl_805426E8[];
extern void fn_8039C75C(void*, long);
extern void fn_8039C80C(void*, long);
extern void fn_8039D274(void*, long);
extern void fn_8039D30C(void*, long);
extern void fn_803AFB3C(void*, long);
extern void fn_803C8DB4(void*, long);
extern void fn_803C8E14(void*, long);
extern void fn_804012AC(void*);
extern void fn_80402030(void*);
extern void fn_804012E8(void*, long);
extern void fn_8040085C(void*, long, long, long, void*);
extern void fn_803F0E08(void*, void*);
extern void __register_global_object(void*, void*, void*);

extern "C" void fn_803CAE58() {
    const char* nm = lbl_8049AA78 + 0x14;
    CDesc* d = (CDesc*)lbl_80542558;
    d->name = nm;
    d->idptr = &lbl_8054D918;
    d->p8 = 0;
    d->pC = &lbl_8054ED38;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054ED3C);
    lbl_8054ED3C = lbl_80497EA0; fn_80402030(&lbl_8054ED3C);
    lbl_8054ED3C = lbl_80498DE8; fn_80402030(&lbl_8054ED3C);
    lbl_8054ED3C = lbl_8049B1A8; fn_80402030(&lbl_8054ED3C);
    lbl_8054ED3C = lbl_80497E88; fn_80402030(&lbl_8054ED3C);
    lbl_8054ED3C = lbl_80497F70; fn_80402030(&lbl_8054ED3C);
    lbl_8054ED3C = lbl_8049A988; fn_80402030(&lbl_8054ED3C);
    __register_global_object(&lbl_8054ED3C, (void*)fn_803CACF0, lbl_80542570);
    lbl_8054ED40[0] = 0;
    lbl_8054ED40[1] = 100;
    lbl_8054ED40[2] = 0;
    lbl_8054ED40[3] = 100;
    fn_8040085C(lbl_80542588, 0x54, 1, 0, 0);
    lbl_80542588[0] = lbl_8049AA48;
    __register_global_object(lbl_80542588, (void*)fn_803CB58C, lbl_8054257C);
    Rec28* R = lbl_805425A8;
    R[0].vt = lbl_8049AA58; R[0].id = 0; R[0].a = 0;
    R[0].v1.x = lbl_8042DF28.x; R[0].v1.y = lbl_8042DF28.y; R[0].v1.z = lbl_8042DF28.z;
    R[0].v2.x = lbl_8042DF28.x; R[0].v2.y = lbl_8042DF28.y; R[0].v2.z = lbl_8042DF28.z;
    R[0].f = 0;
    R[1].vt = lbl_8049AA58; R[1].id = 0x48; R[1].a = 2;
    R[1].v1 = lbl_8049A9B8;
    R[1].v2 = lbl_8049A9AC;
    R[1].f = 0;
    R[2].vt = lbl_8049AA58; R[2].id = 0x49; R[2].a = 2;
    R[2].v1 = lbl_8049A9D0;
    R[2].v2 = lbl_8049A9C4;
    R[2].f = 0;
    R[3].vt = lbl_8049AA58; R[3].id = 0x4A; R[3].a = 0;
    R[3].v1 = lbl_8049A9DC;
    R[3].v2.x = lbl_8042DF28.x; R[3].v2.y = lbl_8042DF28.y; R[3].v2.z = lbl_8042DF28.z;
    R[3].f = 0;
    R[4].vt = lbl_8049AA58; R[4].id = 0x4B; R[4].a = 2;
    R[4].v1 = lbl_8049A9F4;
    R[4].v2 = lbl_8049A9E8;
    R[4].f = 0;
    R[5].vt = lbl_8049AA58; R[5].id = 0x4C; R[5].a = 0;
    R[5].v1 = lbl_8049AA0C;
    R[5].v2 = lbl_8049AA00;
    R[5].f = 0;
    R[6].vt = lbl_8049AA58; R[6].id = 0x4D; R[6].a = 0;
    R[6].v1 = lbl_8049AA24;
    R[6].v2 = lbl_8049AA18;
    R[6].f = 0;
    R[7].vt = lbl_8049AA58; R[7].id = 0x4E; R[7].a = 0;
    R[7].v1 = lbl_8049AA3C;
    R[7].v2 = lbl_8049AA30;
    R[7].f = 0;
    unsigned long* q = (unsigned long*)lbl_805426E8;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    q[0] = (unsigned long)lbl_8049CAC8;
    unsigned long* p = (unsigned long*)(lbl_805426E8 + 0xC);
    long ctr = 0x3A;
    do {
        p[1] = 0;
        p += 2;
        p[2] = 0;
        ctr -= 1;
    } while (ctr != 0);
    lbl_805426E8[0x1E0] = 0;
    lbl_805426E8[0x1E1] = 0;
    lbl_805426E8[0x1E2] = 0;
    unsigned long i = 0;
    Rec28* r29 = lbl_805425A8;
    Rec28* r28 = lbl_805425A8;
    do {
        if (r29->id != 0) fn_803F0E08(lbl_805426E8, r28);
        r29 += 1;
        r28 += 1;
        i += 1;
    } while (i < 8);
    if ((signed char)lbl_8054EB9C == 0) {
        fn_8040085C(lbl_8053F428, 0xC, 0, 0x20, lbl_8049AA78 + 0x19);
        *(void**)lbl_8053F428 = lbl_8049752C;
        __register_global_object(lbl_8053F428, (void*)fn_8039C75C, lbl_805428CC);
        lbl_8054EB9C = 1;
    }
    if ((signed char)lbl_8054ED34 == 0) {
        fn_8040085C(lbl_805424F0, 0x10, 0, 0x20, lbl_8049AA78 + 0x19);
        *(void**)lbl_805424F0 = lbl_8049A874;
        __register_global_object(lbl_805424F0, (void*)fn_803C8E14, lbl_805428D8);
        lbl_8054ED34 = 1;
    }
    if ((signed char)lbl_8054EB9D == 0) {
        fn_8040085C(lbl_8053F444, 0xC, 0, 0x20, lbl_8049AA78 + 0x19);
        *(void**)lbl_8053F444 = lbl_80497538;
        __register_global_object(lbl_8053F444, (void*)fn_8039C80C, lbl_805428E4);
        lbl_8054EB9D = 1;
    }
    if ((signed char)lbl_8054EBAE == 0) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_805428F0);
        lbl_8054EBAE = 1;
    }
    if ((signed char)lbl_8054ED35 == 0) {
        fn_804012AC(&lbl_8054ED30);
        lbl_8054ED30 = lbl_80497468; fn_80402030(&lbl_8054ED30);
        lbl_8054ED30 = lbl_8049A880; fn_80402030(&lbl_8054ED30);
        __register_global_object(&lbl_8054ED30, (void*)fn_803C8DB4, lbl_805428FC);
        lbl_8054ED35 = 1;
    }
    if ((signed char)lbl_8054EBAF == 0) {
        fn_804012AC(&lbl_8054EB88);
        lbl_8054EB88 = lbl_80497468; fn_80402030(&lbl_8054EB88);
        lbl_8054EB88 = lbl_804977C0; fn_80402030(&lbl_8054EB88);
        __register_global_object(&lbl_8054EB88, (void*)fn_8039D30C, lbl_80542908);
        lbl_8054EBAF = 1;
    }
    if ((signed char)lbl_8054EC9F == 0) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80497468; fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80499198; fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_80542914);
        lbl_8054EC9F = 1;
    }
}

// 0x803CB58C: deleting destructor of the 0x54-byte object
extern "C" void* fn_803CB58C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803CB5F8: field at +4
extern "C" long fn_803CB5F8(void* self) { return ((long*)self)[1]; }

// NONMATCHING: 73.0% the first pointer-to-member test is kept in a register across the second call (the original computes its bit at once)
// 0x803CB600: bit flags of the two pointer-to-member fields at +0xC and +0x18, OR the word at +8
extern "C" long fn_803CB600(void* self) {
    long t18 = __ptmf_test((char*)self + 0x18);
    long m10 = ((-t18 | t18) >> 31) & 0x10;
    long t0c = __ptmf_test((char*)self + 0xC);
    long bits = ((((-t0c | t0c) >> 31) & 8) | m10);
    return ((long*)self)[2] | bits;
}

// 0x803CB66C: byte at +0x24
extern "C" unsigned char fn_803CB66C(void* self) { return ((unsigned char*)self)[0x24]; }

// Pointer-to-member holders: the pmf (8 bytes) at +0xC / +0x18 of the holder object.
struct PmfTarget;
typedef void (PmfTarget::*PmfLL)(long, long);
struct PmfAt0c { char p[0xc]; PmfLL pmf; };
struct PmfAt18 { char p[0x18]; PmfLL pmf; };

// NONMATCHING: 99.6% the original calls fn_802A61B4 (the same pmf helper under another name); the compiler emits __ptmf_scall
// 0x803CB674: (a->*obj->pmf)(c, d) with the pmf at +0xC of the second argument
extern "C" void fn_803CB674(PmfTarget* a, PmfAt0c* obj, long c, long d) {
    (a->*obj->pmf)(c, d);
}

// 0x803CB6A8: (a->*obj->pmf)(b, c) with the pmf at +0x18 of the first argument
extern "C" void fn_803CB6A8(PmfAt18* obj, PmfTarget* a, long b, long c) {
    (a->*obj->pmf)(b, c);
}
