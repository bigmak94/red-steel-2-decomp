// Magma "Handler" TU, packet D0756 (speed mode = default "magma" profile, no include).
// 0x8040C594-0x8040CFEC: node offset helpers (shorts at 0x24/0x26/0x28/0x2a), a 12-byte ref-counted record builder
// (vptr, refcount, x, y), QueryInterface-style tables, a ptmf-test flags function, a ptmf-call thunk pair,
// a static initialiser (0x8040CB2C) and the deleting destructor of the 0x78-byte handler block (0x8040CECC).

struct Pt { short x, y; };                          // 2D point / offset pair (x at 0, y at 2)

struct Obj {                                        // a Magma handler node
    unsigned long w0, w4, w8, wC, w10;              // +8 / +0xC: child pointers (or a word in the block), +0x10: flags
    char pad14[0x10];
    short s24, s26, s28, s2a;                       // 0x24/0x28: offset x/y, 0x26/0x2a: second pair
};

// vtable slot k is at byte offset 8 + 4k (two header words): slot 8 (0x28) and slot 31 (0x84) are used here
struct Virt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();                             // slot 0x28: returns a Pt* (or 0)
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30();
    virtual void* v31(void* a);                     // slot 0x84: tail call from fn_8040C764
};

// 12-byte record built by fn_8040C7F8 / fn_8040C8D0 (vptr, refcount, point)
struct Rec { void* vptr; unsigned long refs; short x, y; };

// static class descriptor of this TU's class (0x15 bytes)
struct ClassDesc {
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

// 0x78-byte handler block at lbl_8054B600 (the handler object at lbl_8054B678 follows it directly)
struct Blk {
    void* vptr; unsigned long w4, w8;
    unsigned long a[3], b[3];                       // 0x0C, 0x18: copies of one 12-byte table
    unsigned char f24; void* p28; unsigned long w2c, w30;
    unsigned long c[3], d[3];                       // 0x34, 0x40
    unsigned char f4c; void* p50; unsigned long w54, w58;
    unsigned long e[3], g[3];                       // 0x5C, 0x68
    unsigned char f74;
};

extern "C" {
void fn_8040D0EC(void* self);
void fn_8040D374(void* self);
void fn_8040D110(void* self, void* pos);
long fn_8040A0D4(long g, long a, long b, Obj* arg);
void fn_802A5A10(void* p);                          // operator delete
void fn_803C1CC0(void* dst, void* src);
void* fn_80400B98();                                // alternative allocator (flag set in lbl_805403B0)
void fn_8040085C(void* obj, long a, long b, long c, long d);
void fn_804012AC(void* obj);                        // registrar base constructor
void fn_80402030(void* obj);                        // registration step
void fn_803F0E08(void* blk, void* elem);
void fn_804008CC(void* self, long del);             // base-class destructor
long __ptmf_test(void* ptmf);
void __register_global_object(void* obj, void* dtor, void* chain);
void* fn_8040927C(void* self, short del);
void* fn_803AFBFC(void* self, short del);
void* fn_803AFB3C(void* self, short del);
void* fn_8040CECC(void* self, short del);
}

extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma allocation hook
extern void (*lbl_8054DA1C)(void*);                             // Magma operator delete hook
extern long lbl_8054EDE0;                                       // value passed to fn_8040A0D4
extern unsigned long lbl_805513C8, lbl_805513D0, lbl_80551420, lbl_80550FC0, lbl_80550FA8;
extern unsigned char lbl_805403B0[];                            // object: vptr at 0, allocation flag at 8
extern char lbl_8054B678[0x1E4];                                // handler object (vptr at 0)
extern ClassDesc lbl_8054B5B0;                                  // static class descriptor
extern Pt lbl_8054EE74;                                         // default point (returned when a virtual call gives 0)
extern unsigned char lbl_8054EC9D, lbl_8054EC9F;                // one-time registration flags
extern void* lbl_8054EF94;                                      // registrar objects (vptr-like word)
extern void* lbl_8054EC98;
extern short lbl_8054EF98[4];
extern char lbl_8054B5E0[0x2c];                                 // object (vptr at 0)
extern char lbl_8054B600[];                                     // 0x78-byte block, see Blk
extern char lbl_8054DA60, lbl_8054EF90;                         // ids / addresses used as values
extern char lbl_8054B5C8[16], lbl_8054B5D4[16], lbl_8054B85C[16], lbl_8054B868[16];   // registration chain nodes
extern char lbl_8049EE88[], lbl_8049EE38[], lbl_8049EE2C[], lbl_8049EE50[], lbl_8049EE44[];
extern char lbl_8049EE68[], lbl_8049EE5C[], lbl_8049EE08[], lbl_8049EF38[], lbl_8049F1B0[];
extern char lbl_8049CAC8[], lbl_80497EA0[], lbl_80498DE8[], lbl_80497468[], lbl_80499198[];
extern char lbl_80499188[], lbl_80497488[], lbl_8049C9E0[], lbl_80499054[];
extern char lbl_8042DF28[];                                     // 12-byte table

// 0x8040C594: add the node offset (0x24/0x28) to a point
extern "C" void fn_8040C594(Obj* self, Pt* pos) {
    fn_8040D0EC(self);
    pos->x = pos->x + self->s24;
    pos->y = pos->y + self->s28;
}

// 0x8040C5F4: subtract the node offset from a point, then tail call
extern "C" void fn_8040C5F4(Obj* self, Pt* pos) {
    pos->x = pos->x - self->s24;
    pos->y = pos->y - self->s28;
    fn_8040D110(self, pos);
}

// NONMATCHING: 89% register allocation and block order of the four blend blocks (original keeps r27/r28 for self/arg)
// 0x8040C620: per-field blend of two child nodes; each field 0x24/0x26/0x28/0x2a is taken from
// child A, or blended (fn_8040A0D4) when child B has its bit set; the outer flag bit of arg skips a field
extern "C" void fn_8040C620(Obj* self, Obj* arg) {
    fn_8040D374(self);
    Obj* a = (Obj*)arg->w8;
    Obj* b = (Obj*)arg->wC;
    unsigned long bf = b->w8;
    short av, bv;
    long v;
    if (~arg->w10 & 0x100) {
        av = a->s24; bv = b->s24;
        if (bf & 0x100) v = fn_8040A0D4(lbl_8054EDE0, av, bv, arg);
        else v = av;
        self->s24 = v;
    }
    if (~arg->w10 & 0x200) {
        av = a->s26; bv = b->s26;
        if (bf & 0x200) v = fn_8040A0D4(lbl_8054EDE0, av, bv, arg);
        else v = av;
        self->s26 = v;
    }
    if (~arg->w10 & 0x400) {
        av = a->s28; bv = b->s28;
        if (bf & 0x400) v = fn_8040A0D4(lbl_8054EDE0, av, bv, arg);
        else v = av;
        self->s28 = v;
    }
    if (~arg->w10 & 0x800) {
        av = a->s2a; bv = b->s2a;
        if (bf & 0x800) v = fn_8040A0D4(lbl_8054EDE0, av, bv, arg);
        else v = av;
        self->s2a = v;
    }
}

// 0x8040C764: tail call of virtual slot 31 on b with a
extern "C" void* fn_8040C764(void* a, Virt* b) { return b->v31(a); }

// 0x8040C780: the same tail call (second copy)
extern "C" void* fn_8040C780(void* a, Virt* b) { return b->v31(a); }

// 0x8040C79C: scalar deleting destructor of a plain object (operator delete for del > 0)
extern "C" void* fn_8040C79C(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x8040C7E0: address of the handler object
extern "C" void* fn_8040C7E0() { return lbl_8054B678; }

// 0x8040C7EC: the same address (second copy)
extern "C" void* fn_8040C7EC() { return lbl_8054B678; }

// NONMATCHING: 92% the record is built on the stack in a different order (copy placed before the constructor stores, register choice)
// 0x8040C7F8: create a 12-byte record from the node offsets (x = s24, y = s28) and store it in *out
extern "C" void fn_8040C7F8(void** out, Obj* src) {
    Rec* r;
    if (lbl_805403B0[8]) r = (Rec*)fn_80400B98();
    else r = (Rec*)lbl_8054DA18(12, 0);
    Pt t = {src->s24, src->s28};
    Pt u = t;
    if (r) {
        r->vptr = lbl_80497488;
        r->refs = 0;
        r->vptr = lbl_8049C9E0;
        r->vptr = lbl_80499054;
        r->x = u.x;
        r->y = u.y;
    }
    *out = r;
    if (r) r->refs = r->refs + 1;
}

// NONMATCHING: 93% same record builder as fn_8040C7F8: register choice around the constructor stores
// 0x8040C8D0: the same record with the differences of the second pair (x = s26 - s24, y = s2a - s28)
extern "C" void fn_8040C8D0(void** out, Obj* src) {
    Rec* r;
    if (lbl_805403B0[8]) r = (Rec*)fn_80400B98();
    else r = (Rec*)lbl_8054DA18(12, 0);
    Pt t = {(short)(src->s26 - src->s24), (short)(src->s2a - src->s28)};
    Pt u = t;
    if (r) {
        r->vptr = lbl_80497488;
        r->refs = 0;
        r->vptr = lbl_8049C9E0;
        r->vptr = lbl_80499054;
        r->x = u.x;
        r->y = u.y;
    }
    *out = r;
    if (r) r->refs = r->refs + 1;
}

// NONMATCHING: 95% the default-point select is a conditional in the original (register/branch layout)
// 0x8040C9C0: add the point returned by arg's slot 8 (or the default point) to the node's point 0x24
extern "C" void fn_8040C9C0(Obj* self, Virt* arg) {
    void* p = arg->v8();
    fn_803C1CC0(&self->s24, p ? p : (void*)&lbl_8054EE74);
}

// NONMATCHING: 91% the null test on the virtual result is ordered differently (register allocation)
// 0x8040CA14: node pair 0x26/0x2a = node pair 0x24/0x28 + the point from arg's slot 8 (or the default point)
extern "C" void fn_8040CA14(Obj* self, Virt* arg) {
    Pt* p = (Pt*)arg->v8();
    if (!p) p = &lbl_8054EE74;
    self->s26 = (short)(self->s24 + p->x);
    self->s2a = (short)(self->s28 + p->y);
}

// 0x8040CA84 / 0x8040CA90: address of the class descriptor (two copies)
extern "C" void* fn_8040CA84() { return &lbl_8054B5B0; }
extern "C" void* fn_8040CA90() { return &lbl_8054B5B0; }

// 0x8040CA9C: the first id global
extern "C" unsigned long fn_8040CA9C() { return lbl_805513C8; }

// 0x8040CAA4: QueryInterface by class id (self or 0)
extern "C" void* fn_8040CAA4(void* self, unsigned long id) {
    if (id == lbl_805513C8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x8040CAE8: the same QueryInterface (second copy)
extern "C" void* fn_8040CAE8(void* self, unsigned long id) {
    if (id == lbl_805513C8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// NONMATCHING: 73% static initialiser: register allocation for the table copies and the handler object stores
// 0x8040CB2C: static initialiser of the TU (class descriptor, registrar objects, handler block, handler object)
extern "C" void fn_8040CB2C() {
    lbl_8054B5B0.name = (const char*)lbl_8049EE88;
    lbl_8054B5B0.idptr = &lbl_8054DA60;
    lbl_8054B5B0.p8 = 0;
    lbl_8054B5B0.pC = &lbl_8054EF90;
    lbl_8054B5B0.b10 = 1; lbl_8054B5B0.b11 = 0; lbl_8054B5B0.b12 = 0;
    lbl_8054B5B0.b13 = 0; lbl_8054B5B0.b14 = 0;

    fn_804012AC(&lbl_8054EF94);
    lbl_8054EF94 = lbl_80497EA0; fn_80402030(&lbl_8054EF94);
    lbl_8054EF94 = lbl_80498DE8; fn_80402030(&lbl_8054EF94);
    lbl_8054EF94 = lbl_8049F1B0; fn_80402030(&lbl_8054EF94);
    lbl_8054EF94 = lbl_8049EF38; fn_80402030(&lbl_8054EF94);
    lbl_8054EF94 = lbl_8049EE08; fn_80402030(&lbl_8054EF94);
    __register_global_object(&lbl_8054EF94, (void*)fn_8040927C, &lbl_8054B5C8);

    lbl_8054EF98[0] = 0;
    lbl_8054EF98[1] = 0x14;
    lbl_8054EF98[2] = 0;
    lbl_8054EF98[3] = 0x14;

    fn_8040085C(lbl_8054B5E0, 0x2c, 1, 0, 0);
    *(void**)lbl_8054B5E0 = lbl_8049EE5C;
    __register_global_object(lbl_8054B5E0, (void*)fn_8040CECC, lbl_8054B5D4);

    Blk* blk = (Blk*)lbl_8054B600;
    blk->vptr = lbl_8049EE68;
    blk->w4 = 0;
    blk->w8 = 0;
    unsigned long* tab = (unsigned long*)lbl_8042DF28;
    unsigned long t0 = tab[0], t1 = tab[1], t2 = tab[2];
    blk->a[0] = t0; blk->a[1] = t1; blk->a[2] = t2;
    blk->b[0] = t0; blk->b[1] = t1; blk->b[2] = t2;
    blk->f24 = 0;
    blk->p28 = lbl_8049EE68;
    blk->w2c = 0x20;
    blk->w30 = 6;
    blk->c[0] = ((unsigned long*)lbl_8049EE38)[0];
    blk->c[1] = ((unsigned long*)lbl_8049EE38)[1];
    blk->c[2] = ((unsigned long*)lbl_8049EE38)[2];
    blk->d[0] = ((unsigned long*)lbl_8049EE2C)[0];
    blk->d[1] = ((unsigned long*)lbl_8049EE2C)[1];
    blk->d[2] = ((unsigned long*)lbl_8049EE2C)[2];
    blk->f4c = 0;
    blk->p50 = lbl_8049EE68;
    blk->w54 = 0x21;
    blk->w58 = 6;
    blk->e[0] = ((unsigned long*)lbl_8049EE50)[0];
    blk->e[1] = ((unsigned long*)lbl_8049EE50)[1];
    blk->e[2] = ((unsigned long*)lbl_8049EE50)[2];
    blk->g[0] = ((unsigned long*)lbl_8049EE44)[0];
    blk->g[1] = ((unsigned long*)lbl_8049EE44)[1];
    blk->g[2] = ((unsigned long*)lbl_8049EE44)[2];
    blk->f74 = 0;

    char* h = lbl_8054B678;
    *(void**)h = lbl_8049CAC8;
    *(unsigned long*)(h + 4) = 0;
    *(unsigned long*)(h + 8) = 0;
    *(unsigned long*)(h + 0xC) = 0;
    unsigned long* q = (unsigned long*)(h + 0xC);
    for (int i = 0; i < 58; i++) {
        q[1] = 0;
        q += 2;
        q[0] = 0;
    }
    h[0x1E0] = 0;
    h[0x1E1] = 0;
    h[0x1E2] = 0;

    char* e = lbl_8054B600;
    char* f = lbl_8054B600;
    for (int i = 0; i < 3; i++) {
        if (*(unsigned long*)(e + 4)) fn_803F0E08(lbl_8054B678, f);
        e += 0x28;
        f += 0x28;
    }

    if (!lbl_8054EC9D) {
        fn_8040085C(lbl_805403B0, 0xc, 0, 0x20, (long)(lbl_8049EE88 + 0xa));
        *(void**)lbl_805403B0 = lbl_80499188;
        __register_global_object(lbl_805403B0, (void*)fn_803AFBFC, &lbl_8054B85C);
        lbl_8054EC9D = 1;
    }

    if (!lbl_8054EC9F) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80497468; fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80499198; fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, &lbl_8054B868);
        lbl_8054EC9F = 1;
    }
}

// 0x8040CECC: scalar deleting destructor of the handler object
extern "C" void* fn_8040CECC(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8040CF38: returns the word at +4
extern "C" unsigned long fn_8040CF38(Obj* self) { return self->w4; }

// NONMATCHING: 72% the two ptmf tests are merged differently (the mask arithmetic order)
// 0x8040CF40: the word at +8 with bits 0x10 (ptmf at +0x18 is set) and 0x8 (ptmf at +0xC is set)
extern "C" unsigned long fn_8040CF40(Obj* self) {
    long t = __ptmf_test((char*)self + 0x18);
    unsigned long m = (unsigned long)((-t | t) >> 31) & 0x10;
    long u = __ptmf_test((char*)self + 0xc);
    unsigned long n = (unsigned long)((-u | u) >> 31) & 0x8;
    return self->w8 | (n | m);
}

// 0x8040CFAC: returns the byte at +0x24
extern "C" unsigned char fn_8040CFAC(void* self) { return *((unsigned char*)self + 0x24); }

// NONMATCHING: 99.6% the ptmf call is one instruction off (register of the ptmf address)
// 0x8040CFB4: call the member function pointer at obj+0xC with this = a and (b, c)
struct PtmfHost;
typedef void (PtmfHost::*PtmfVV)(void*, void*);
extern "C" void fn_8040CFB4(void* a, char* obj, void* b, void* c) {
    (((PtmfHost*)a)->*(*(PtmfVV*)(obj + 0xc)))(b, c);
}

// 0x8040CFE8: call the member function pointer at obj+0x18 with this = a and (b, c)
extern "C" void fn_8040CFE8(char* obj, void* a, void* b, void* c) {
    (((PtmfHost*)a)->*(*(PtmfVV*)(obj + 0x18)))(b, c);
}
