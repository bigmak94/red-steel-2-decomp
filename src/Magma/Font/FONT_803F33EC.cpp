// Magma "MGM:Font" packet D0715 (0x803F33EC-0x803F4D50). Speed mode = default "magma" profile.
// Virtual slot n of an object sits at vtable offset 8+4n (CodeWarrior vtable: 2 header words before the slots).

// use_lmw_stmw off: the speed functions of this file save their registers with separate stw / _savegpr_N (not stmw).
#pragma use_lmw_stmw off

extern "C" {
void fn_803F4BE0(void* self, void* a, long b, void* c);   // constructs the dispatch object (see 0x803F4BE0)
void* fn_80400B98();                                             // pool allocator for 12-byte nodes
int __ptmf_cmpr(void*, void*);
int __ptmf_test(void*);
void* __ptmf_scall(void*, void*, void*, void*);                      // runtime: pointer-to-member compare
}

extern void (*lbl_8054DA1C)(void*);               // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma new hook
extern void* lbl_8054EE40;                        // table base (32-byte entries)
extern void* lbl_8055122C;                        // tag object (compared with virtual results)
extern unsigned long lbl_80550FE8, lbl_80550EC4, lbl_80551144, lbl_805510E4, lbl_80551148;   // handler keys
extern unsigned long lbl_80551290;                // default value
extern signed char lbl_8054EE44;                // registration done flag
extern char lbl_80547690[0xC00];                  // dispatch object
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497434[];   // vtables of the node class
extern char lbl_8042DF28[];
extern unsigned long lbl_80449000[];
extern signed char lbl_8054EE45;
extern char lbl_80548290[];                       // 3-word initial data
extern unsigned long lbl_80448FB0[20];            // 5 handler entries (key, 0, -1, function)
extern float lbl_80549190[4];                     // default rectangle
extern float lbl_8054EEAC;                        // default float
struct Pair16 { short a, b; };
extern Pair16 lbl_8054EE74;                       // default short pair
extern unsigned long lbl_8054EE78;                // default word
struct Flag8 { char pad[8]; unsigned char f; };
extern Flag8 lbl_8053F444;
extern Flag8 lbl_8053F2A0;
extern char lbl_80497128[];

// generic interface: slot n at offset 8+4n
struct FI {
    virtual void v0(); virtual void* v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8(); virtual void v9(void*);
};

struct Node { void* vptr; unsigned long w4; long v8; };

// node-walk list (the iterator of lbl_80551228 lists, same layout as WIDGET_803E2438 List)
struct FList { void* w0; void* w4; void* e[15]; unsigned long count; unsigned long flag; long cap; };

extern "C" {
void* fn_803F3C1C();
void* fn_803F3B54(void* self, void* arg);
int fn_803F3BF4(void* a, void* b);
int fn_803F4934(void* a, void* b);
void* fn_803F4894(void* self, void* arg);
void* fn_803F495C();
void* fn_803F4C98(void* self, void* a, long b, void* c);
}

// 0x803F33EC: deleting hook (tail call)
extern "C" void fn_803F33EC(void* p) {
    if (p) lbl_8054DA1C(p);
}

// function pointer of a virtual slot at vtable offset n (object -> vptr -> slot)
#define VF(o, n) (((void**)*(void***)(o))[(n) / 4])
typedef void (*F2)(void*, void*);

// NONMATCHING: 91.3% call-argument register placement and branch layout of the child dispatch
// 0x803F3404: dispatch over the two child pointers (+0x18, +0x1c) of table entry idx (32-byte entries)
extern "C" void fn_803F3404(void* a, long idx, void* obj) {
    if (idx == 0) { ((F2)VF(obj, 0x1c))(a, obj); return; }
    void** ent = (void**)((char*)lbl_8054EE40 + idx * 32);
    if (ent[6] == 0) { ((F2)VF(obj, 0x1c))(a, obj); return; }
    void* tag = lbl_8055122C;
    if (((FI*)obj)->v1() != tag) goto final;
    for (long i = 0; i < 2; i++) {
        void* k = ent[6 + i];
        if (!k) break;
        if (((FI*)k)->v1() == tag) { ((F2)VF(obj, 0x1c))(a, obj); return; }
    }
    for (long i = 0; i < 2; i++) {
        void* k = ent[6 + i];
        if (!k) goto final;
        if (((FI*)k)->v1() == tag) continue;
        ((F2)VF(k, 0x1c))(a, k);
        return;
    }
final:
    ((F2)VF(obj, 0x1c))(a, obj);
}

// 0x803F357C: x->v8() gives a short pair (default lbl_8054EE74), y->v8() a word (default lbl_80551290);
// kind 11/12 replaces one short of the pair, then x->v9(&pair)
extern "C" void fn_803F357C(void* self, FI* x, long kind, FI* y) {
    Pair16 pt;
    Pair16* p = (Pair16*)x->v8();
    if (!p) p = &lbl_8054EE74;
    pt.a = p->a;
    pt.b = p->b;
    unsigned long* q = (unsigned long*)y->v8();
    if (!q) q = &lbl_80551290;
    long v = *(long*)q;
    switch (kind) {
    case 0xb: pt.a = (short)v; break;
    case 0xc: pt.b = (short)v; break;
    }
    x->v9(&pt);
}

// 0x803F3650: x->v8() gives a word (default lbl_8054EE78), y->v8() a word (default lbl_80551290);
// kind 6..10 writes the bytes of the second word into the first word of a 8-byte buffer, then x->v9(buf)
extern "C" void fn_803F3650(void* self, FI* x, long kind, FI* y) {
    unsigned char buf[8];
    unsigned long* p = (unsigned long*)x->v8();
    if (!p) p = &lbl_8054EE78;
    *(unsigned long*)(buf + 4) = *p;
    unsigned long* q = (unsigned long*)y->v8();
    if (!q) q = &lbl_80551290;
    unsigned long w = *q;
    switch (kind) {
    case 6: buf[7] = (unsigned char)w; break;
    case 7: buf[6] = (unsigned char)w; break;
    case 8: buf[5] = (unsigned char)w; break;
    case 9: buf[4] = (unsigned char)w; break;
    case 10:
        *(unsigned long*)(buf + 0) = w;
        buf[7] = buf[3];
        buf[6] = buf[2];
        buf[5] = buf[1];
        break;
    }
    x->v9(buf + 4);
}

// 0x803F376C: x->v8() gives a float rectangle (default lbl_80549190), y->v8() a float (default lbl_8054EEAC);
// kind 11..16 replaces one of the four floats, then x->v9(rect)
extern "C" void fn_803F376C(void* self, FI* x, long kind, FI* y) {
    float r[4];
    float* p = (float*)x->v8();
    if (!p) p = lbl_80549190;
    r[0] = p[0]; r[1] = p[1]; r[2] = p[2]; r[3] = p[3];
    float* q = (float*)y->v8();
    if (!q) q = &lbl_8054EEAC;
    float f = *q;
    switch (kind) {
    case 11: case 13: r[0] = f; break;
    case 12: case 14: r[1] = f; break;
    case 15: r[2] = f; break;
    case 16: r[3] = f; break;
    }
    x->v9(r);
}

// 0x803F387C: x->v8() gives 4 shorts (default lbl_8054EE68), y->v8() a long; kind 0..5 writes or adds one short,
// 11/12 call the 3-argument short helper; then x->v9(buf)
extern "C" {
void fn_803F52D0(void* self, void* tmp);
void fn_803F5254(void* self, void* a, long b);
void fn_803F5400(void* self, void* tmp);
void fn_803F5384(void* self, void* a, long b);
void fn_803B6824(void* buf, short a, short b);
}
extern short lbl_8054EE68[4];
extern "C" void fn_803F387C(void* self, FI* x, long kind, FI* y) {
    short buf[4];
    short* p = (short*)x->v8();
    if (!p) p = lbl_8054EE68;
    buf[0] = p[0]; buf[1] = p[1]; buf[2] = p[2]; buf[3] = p[3];
    long* q = (long*)y->v8();
    if (!q) q = (long*)&lbl_80551290;
    long v = *q;
    switch (kind) {
    case 0: buf[0] = (short)v; break;
    case 1: buf[2] = (short)v; break;
    case 2: buf[1] = (short)v; break;
    case 3: buf[3] = (short)v; break;
    case 11: fn_803B6824(buf, (short)v, buf[2]); break;
    case 12: fn_803B6824(buf, buf[0], (short)v); break;
    case 4: buf[1] = (short)(buf[0] + (short)v); break;
    case 5: buf[3] = (short)(buf[2] + (short)v); break;
    }
    x->v9(buf);
}

extern float lbl_8054EE80[2];

// 0x803F39DC: x->v8() gives 2 floats (default lbl_8054EE80), y->v8() a float (default lbl_8054EEAC);
// kind 11/12 replaces one of the two, then x->v9(pair)
extern "C" void fn_803F39DC(void* self, FI* x, long kind, FI* y) {
    float r[2];
    float* p = (float*)x->v8();
    if (!p) p = (float*)lbl_8054EE80;
    r[0] = p[0]; r[1] = p[1];
    float* q = (float*)y->v8();
    if (!q) q = &lbl_8054EEAC;
    float f = *q;
    switch (kind) {
    case 11: r[0] = f; break;
    case 12: r[1] = f; break;
    }
    x->v9(r);
}

// NONMATCHING: 95.1% member-pointer call (__ptmf_scall) emitted with different argument registers
// 0x803F3AA8: calls self->v1() for the argument, copies the record found in the list, calls its pointer-to-member
extern "C" void fn_803F3AA8(void* self, void* a, long b) {
    FI* o = (FI*)self;
    void* r31 = o->v1();
    void* table = fn_803F3C1C();
    unsigned long* rec = (unsigned long*)fn_803F3B54(table, r31);
    unsigned long pm[3];
    unsigned long t0 = rec[0], t1 = rec[1];
    pm[0] = t0; pm[1] = t1; pm[2] = rec[2];
    if (__ptmf_test(pm)) {
        unsigned long obj8;
        __ptmf_scall(&obj8, self, (void*)a, (void*)b);
    }
}

// NONMATCHING: 99.8% iterator loop: list-walk layout (the stack frame and the return-value register)
// 0x803F3B54: iterates the entries of the list lbl_80551228 (12-byte records at this+0xc) and returns the
// first record for which fn_803F3BF4(record, this) is zero, or this when none
extern "C" {
void fn_803E31F8(void* it, void* list, void* arg, long a, long b);
void* fn_803E31D0(void* it);
long fn_803E31A0(void* it);
void fn_803E2654(void* it);
long fn_803E2644(void* it);
}
extern void* lbl_80551228;                        // list head (value)
extern "C" void* fn_803F3B54(void* self, void* arg) {
    FList it;
    void* cand;
    void* r;
    fn_803E31F8(&it, lbl_80551228, arg, 1, -1);
    goto check;
body:
    {
        unsigned long idx = (unsigned char)fn_803E31A0(fn_803E31D0(&it));
        char* p = (char*)self + idx * 12;
        cand = p + 0xc;
    }
    if (fn_803F3BF4(cand, self) == 0) { r = cand; goto done; }
    fn_803E2654(&it);
check:
    if (fn_803E2644(&it) == 0) goto body;
    r = self;
done:
    return r;
}

// 0x803F3BF4: a pointer-to-member compare returning whether it is equal
extern "C" int fn_803F3BF4(void* a, void* b) {
    return __ptmf_cmpr(a, b) == 0;
}

// NONMATCHING: 85.9% the 20-word table copy is laid out differently in the original
// 0x803F3C1C: builds the 5 handler entries and registers them once; returns the dispatch object
extern "C" void* fn_803F3C1C() {
    unsigned long e[20];
    unsigned long* d = e - 1;
    unsigned long* src = lbl_80448FB0 - 1;
    long cnt = 10;
    do {
        unsigned long a = src[1];
        src += 2;
        unsigned long b = src[0];
        d[1] = a;
        d += 2;
        d[0] = b;
    } while (--cnt);
    e[0] = lbl_80550FE8;
    e[4] = lbl_80550EC4;
    e[8] = lbl_80551144;
    e[12] = lbl_805510E4;
    e[16] = lbl_80551148;
    if (!lbl_8054EE44) {
        unsigned long* src = (unsigned long*)lbl_8042DF28;
        unsigned long b[3];
        unsigned long t0 = src[0], t1 = src[1];
        b[0] = t0; b[1] = t1; b[2] = src[2];
        fn_803F4BE0(lbl_80547690, e, 5, b);
        lbl_8054EE44 = 1;
    }
    return lbl_80547690;
}

#define NODE_NEW(n)     Node* n;     if (lbl_8053F444.f) n = (Node*)fn_80400B98();     else n = (Node*)lbl_8054DA18(12, 0);     if (n) { n->vptr = lbl_80497488; n->w4 = 0; n->vptr = lbl_8049C9E0; n->vptr = lbl_80497434; }

// 0x803F3CE4: x->v8() gives a short pair (default lbl_8054EE74); kind 11/4 takes the first, 12/5 the second;
// returns a new node (class vptr chain, value at +8) or 0
extern "C" void* fn_803F3CE4(void* self, FI* x, long kind) {
    Pair16* p = (Pair16*)x->v8();
    if (!p) p = &lbl_8054EE74;
    switch (kind) {
    case 0xb:
    case 4: {
        Node* n;
        if (lbl_8053F444.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            long v = p->a;
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497434;
            n->v8 = v;
        }
        return n;
    }
    case 0xc:
    case 5: {
        Node* n;
        if (lbl_8053F444.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            long v = p->b;
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497434;
            n->v8 = v;
        }
        return n;
    }
    default:
        break;
    }
    return 0;
}

// 0x803F3E40: x->v8() gives a word kept in a stack buffer; kind 6..9 takes one of its bytes, 10 the low 3 bytes
// (the top byte is cleared first); returns a new node holding the value, or 0
extern "C" void* fn_803F3E40(void* self, FI* x, long kind) {
    unsigned long* p = (unsigned long*)x->v8();
    if (!p) p = &lbl_8054EE78;
    unsigned char bb[4];
    *(unsigned long*)bb = *p;
    switch (kind) {
    case 6: {
        Node* n;
        if (lbl_8053F444.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497434;
            n->v8 = bb[3];
        }
        return n;
    }
    case 7: {
        Node* n;
        if (lbl_8053F444.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497434;
            n->v8 = bb[2];
        }
        return n;
    }
    case 8: {
        Node* n;
        if (lbl_8053F444.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497434;
            n->v8 = bb[1];
        }
        return n;
    }
    case 9: {
        Node* n;
        if (lbl_8053F444.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497434;
            n->v8 = bb[0];
        }
        return n;
    }
    case 10: {
        bb[0] = 0;
        Node* n;
        if (lbl_8053F444.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497434;
            n->v8 = *(unsigned long*)bb;
        }
        return n;
    }
    }
    return 0;
}

// NONMATCHING: 99.3% node-builder blocks for kinds 11..16 are merged differently
// 0x803F40F8: x->v8() gives a float rectangle (default lbl_80549190); kind 11..16 makes a node holding one of its
// four floats (11/13: 0, 12/14: 1, 15: 2, 16: 3) with the vptr chain lbl_80497488 / lbl_8049C9E0 / lbl_80497128
extern "C" void* fn_803F40F8(FI* x, long kind) {
    float* p = (float*)x->v8();
    if (!p) p = lbl_80549190;
    switch (kind) {
    case 11:
    case 13: {
        Node* n;
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497128;
            *(float*)&n->v8 = p[0];
        }
        return n;
    }
    case 12:
    case 14: {
        Node* n;
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497128;
            *(float*)&n->v8 = p[1];
        }
        return n;
    }
    case 15: {
        Node* n;
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497128;
            *(float*)&n->v8 = p[2];
        }
        return n;
    }
    case 16: {
        Node* n;
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497128;
            *(float*)&n->v8 = p[3];
        }
        return n;
    }
    }
    return 0;
}

#define NODE_ALLOC(n)     Node* n;     if (lbl_8053F444.f) n = (Node*)fn_80400B98();     else n = (Node*)lbl_8054DA18(12, 0);
#define NODE_SET(n, val)     n->vptr = lbl_80497488; n->w4 = 0; n->vptr = lbl_8049C9E0; n->vptr = lbl_80497434; n->v8 = (val);

// 0x803F4348: x->v8() gives 4 shorts (default lbl_8054EE68); kind 0/11 takes s[0], 1/12 s[2], 2 s[1], 3 s[3],
// 4 s[1]-s[0], 5 s[3]-s[2] (sign-extended); kinds 6..10 return 0; returns a new node holding the value or 0
extern "C" void* fn_803F4348(void* self, FI* x, long kind) {
    short* s = (short*)x->v8();
    if (!s) s = lbl_8054EE68;
    switch (kind) {
    case 0:
    case 11: { NODE_ALLOC(n) if (n) { long v = s[0]; NODE_SET(n, v) } return n; }
    case 1:
    case 12: { NODE_ALLOC(n) if (n) { long v = s[2]; NODE_SET(n, v) } return n; }
    case 2: { NODE_ALLOC(n) if (n) { long v = s[1]; NODE_SET(n, v) } return n; }
    case 3: { NODE_ALLOC(n) if (n) { long v = s[3]; NODE_SET(n, v) } return n; }
    case 4: { NODE_ALLOC(n) if (n) { long v = (short)(s[1] - s[0]); NODE_SET(n, v) } return n; }
    case 5: { NODE_ALLOC(n) if (n) { long v = (short)(s[3] - s[2]); NODE_SET(n, v) } return n; }
    }
    return 0;
}

// 0x803F4678: x->v8() gives a float pair (default lbl_8054EE80); kind 11/12 takes the first/second float;
// returns a new node (vptr chain lbl_80497488 / lbl_8049C9E0 / lbl_80497128, float at +8) or 0
extern "C" void* fn_803F4678(void* self, FI* x, long kind) {
    float* p = (float*)x->v8();
    if (!p) p = lbl_8054EE80;
    switch (kind) {
    case 11: {
        Node* n;
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497128;
            *(float*)&n->v8 = p[0];
        }
        return n;
    }
    case 12: {
        Node* n;
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98();
        else n = (Node*)lbl_8054DA18(12, 0);
        if (n) {
            n->vptr = lbl_80497488;
            n->w4 = 0;
            n->vptr = lbl_8049C9E0;
            n->vptr = lbl_80497128;
            *(float*)&n->v8 = p[1];
        }
        return n;
    }
    }
    return 0;
}

// NONMATCHING: 93.6% member-pointer call (__ptmf_scall) not expressible in C; logic only
// 0x803F47C4: calls the list record's pointer-to-member on arg1 and stores the result with a reference bump
extern "C" void fn_803F47C4(void** out, void* obj, long arg) {
    FI* o = (FI*)obj;
    void* r31 = o->v1();
    fn_803F495C();
    unsigned long* rec = (unsigned long*)fn_803F4894(0, r31);
    unsigned long pm[3];
    unsigned long t0 = rec[0], t1 = rec[1];
    pm[0] = t0; pm[1] = t1; pm[2] = rec[2];
    void* var;
    unsigned long obj8;
    if (__ptmf_test(pm)) {
        var = __ptmf_scall(&obj8, obj, (void*)arg, pm);
    } else {
        obj8 = 0;
        var = 0;
    }
    *out = var;
    if (var) ((unsigned long*)var)[1] = ((unsigned long*)var)[1] + 1;
}

// NONMATCHING: 99.8% iterator loop: helper call order differs
// 0x803F4894: as fn_803F3B54 with fn_803F4934 as the test
extern "C" void* fn_803F4894(void* self, void* arg) {
    FList it;
    void* cand;
    void* r;
    fn_803E31F8(&it, lbl_80551228, arg, 1, -1);
    goto check;
body:
    {
        unsigned long idx = (unsigned char)fn_803E31A0(fn_803E31D0(&it));
        char* p = (char*)self + idx * 12;
        cand = p + 0xc;
    }
    if (fn_803F4934(cand, self) == 0) { r = cand; goto done; }
    fn_803E2654(&it);
check:
    if (fn_803E2644(&it) == 0) goto body;
    r = self;
done:
    return r;
}

// 0x803F4934: pointer-to-member compare (same shape as fn_803F3BF4)
extern "C" int fn_803F4934(void* a, void* b) {
    return __ptmf_cmpr(a, b) == 0;
}

extern "C" {
void fn_803EFF80(void* self, long flag);
int fn_80400FC8(void* table, void* self);
void fn_80400E64(void* table, void* self);
}
extern char lbl_80548E9C[], lbl_80548EC4[], lbl_80548EEC[];

// NONMATCHING: 85.9% table copy and global stores are scheduled differently
// 0x803F495C: as fn_803F3C1C with the table lbl_80449000, flag lbl_8054EE45, object lbl_80548290 and fn_803F4C98
extern "C" void* fn_803F495C() {
    unsigned long e[20];
    unsigned long* d = e - 1;
    unsigned long* src = lbl_80449000 - 1;
    long cnt = 10;
    do {
        unsigned long a = src[1];
        src += 2;
        unsigned long b = src[0];
        d[1] = a;
        d += 2;
        d[0] = b;
    } while (--cnt);
    e[0] = lbl_80550FE8;
    e[4] = lbl_80550EC4;
    e[8] = lbl_80551144;
    e[12] = lbl_805510E4;
    e[16] = lbl_80551148;
    if (!lbl_8054EE45) {
        unsigned long* s3 = (unsigned long*)lbl_8042DF28;
        unsigned long b[3];
        unsigned long t0 = s3[0], t1 = s3[1];
        b[0] = t0; b[1] = t1; b[2] = s3[2];
        fn_803F4C98(lbl_80548290, e, 5, b);
        lbl_8054EE45 = 1;
    }
    return lbl_80548290;
}

// 0x803F4A24: releases self through one of two tables when n > 0, else through the Magma delete hook
extern "C" void* fn_803F4A24(void* self, short n) {
    if (self) {
        fn_803EFF80(self, 0);
        if (n > 0 && self) {
            if (fn_80400FC8(lbl_80548E9C, self)) fn_80400E64(lbl_80548E9C, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803F4AB8: as fn_803F4A24 with table lbl_80548EC4
extern "C" void* fn_803F4AB8(void* self, short n) {
    if (self) {
        fn_803EFF80(self, 0);
        if (n > 0 && self) {
            if (fn_80400FC8(lbl_80548EC4, self)) fn_80400E64(lbl_80548EC4, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803F4B4C: as fn_803F4A24 with table lbl_80548EEC
extern "C" void* fn_803F4B4C(void* self, short n) {
    if (self) {
        fn_803EFF80(self, 0);
        if (n > 0 && self) {
            if (fn_80400FC8(lbl_80548EEC, self)) fn_80400E64(lbl_80548EEC, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// NONMATCHING: 79.2% zeroing loop and the copy of the initial words are scheduled differently
// 0x803F4BE0: constructor of a 0x5FC-byte object: 3 words from lbl_8042DF28, zeroed body, then two initialisers
extern "C" void fn_803F4BE0(void* self, void* a, long b, void* c) {
    unsigned long* w = (unsigned long*)self;
    unsigned long* src = (unsigned long*)lbl_8042DF28;
    unsigned long t0 = src[0], t1 = src[1];
    w[0] = t0; w[1] = t1;
    w[2] = src[2];
    unsigned long* z = w + 2;
    long cnt = 0x17e;
    do { z[1] = 0; z += 2; z[0] = 0; } while (--cnt);
    z[1] = 0;
    unsigned long tmp[3];
    tmp[0] = ((unsigned long*)c)[0]; tmp[1] = ((unsigned long*)c)[1]; tmp[2] = ((unsigned long*)c)[2];
    fn_803F52D0(self, tmp);
    fn_803F5254(self, a, b);
}

// NONMATCHING: 81.5% zeroing loop and the copy of the initial words are scheduled differently
// 0x803F4C98: as fn_803F4BE0 with the initialisers fn_803F5400 and fn_803F5384
extern "C" void* fn_803F4C98(void* self, void* a, long b, void* c) {
    unsigned long* w = (unsigned long*)self;
    unsigned long* src = (unsigned long*)lbl_8042DF28;
    unsigned long t0 = src[0], t1 = src[1];
    w[0] = t0; w[1] = t1;
    w[2] = src[2];
    unsigned long* z = w + 2;
    long cnt = 0x17e;
    do { z[1] = 0; z += 2; z[0] = 0; } while (--cnt);
    z[1] = 0;
    unsigned long tmp[3];
    tmp[0] = ((unsigned long*)c)[0]; tmp[1] = ((unsigned long*)c)[1]; tmp[2] = ((unsigned long*)c)[2];
    fn_803F5400(self, tmp);
    fn_803F5384(self, a, b);
    return self;
}

