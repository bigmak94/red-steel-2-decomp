// Magma "MGM:Font" packet D0715 (0x803F33EC-0x803F4D50). Speed mode = default "magma" profile.
// Virtual slot n of an object sits at vtable offset 8+4n (CodeWarrior vtable: 2 header words before the slots).

// use_lmw_stmw off: the speed functions of this file save their registers with separate stw / _savegpr_N (not stmw).
#pragma use_lmw_stmw off
#pragma function_align 4          // the original has func_align 4: no loop-head alignment nops

struct Tri { unsigned long a, b, c; };               // 12-byte pointer-to-member record, passed / copied by value
// the 256-record pointer-to-member dispatch table (0xC00 bytes): record 0 = hdr, 255 zeroed records; z() makes the
// compiler emit its word-pair zero loop (bdnz with stwu)
extern Tri lbl_8042DF28;                          // the empty (null) pointer-to-member record
struct PmfTbl { Tri hdr; unsigned long z[765]; PmfTbl() : hdr(lbl_8042DF28), z() {} };
inline void* operator new(unsigned long, void* p) { return p; }
struct Acc { unsigned long v; };                     // 4-byte object a handler (pointer to member of Acc) is called on
typedef void (Acc::*Pmf12)(void*, void*, long);      // 12-byte pointer-to-member record
typedef void* (Acc::*PmfR)(void*, long);             // 12-byte pointer-to-member record returning a node

extern "C" {
void* fn_803F4BE0(void* self, void* a, long b, Tri c);   // constructs the dispatch object (see 0x803F4BE0)
void* fn_80400B98(void* pool);                                             // pool allocator for 12-byte nodes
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
extern char lbl_80547690[0xC00];                  // dispatch object (PmfTbl, constructed by fn_803F4BE0)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497434[];   // vtables of the node class
extern unsigned long lbl_80449000[];
extern signed char lbl_8054EE45;
extern char lbl_80548290[0xC00];                  // second dispatch object (PmfTbl, constructed by fn_803F4C98)
extern unsigned long lbl_80448FB0[20];            // 5 handler entries {class id (patched at run time), 3-word pointer-to-member record}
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
void* fn_803F4C98(void* self, void* a, long b, Tri c);
}

// 0x803F33EC: deleting hook (tail call)
extern "C" void fn_803F33EC(void* p) {
    if (p) lbl_8054DA1C(p);
}

// 0x803F3404: handle-returning dispatch (the hidden struct-return pointer is passed straight through to the virtual
// slot 5 (vtable offset 0x1c) of the chosen object). Table entry idx (32-byte entries at lbl_8054EE40) has two child
// pointers at +0x18/+0x1c; obj itself is used when idx or the first child is 0 or obj's v1() differs from the tag;
// otherwise obj is used when a child's v1() equals the tag, else the first child whose v1() differs from the tag.
struct H4 { unsigned long v; H4() {} H4(const H4& o) { v = o.v; } };      // non-trivial: returned through a hidden pointer
struct FD {
    virtual void v0(); virtual void* v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual H4 v5();
};
struct TEnt { char pad[0x18]; FD* c[2]; };           // 32-byte table entry: two child objects at +0x18 / +0x1c
// NONMATCHING: 99.3% only the callee-saved registers of the table entry and the loop pointer are swapped (r31/r30)
#ifdef RS2_NATIVE
// Other files call this with an explicit result pointer; ARM64 passes a hidden one in x8, so spell it out here.
static H4 fn_803F3404_value(long idx, FD* obj);
extern "C" void fn_803F3404(H4* out, long idx, FD* obj) { *out = fn_803F3404_value(idx, obj); }
static H4 fn_803F3404_value(long idx, FD* obj) {
#else
extern "C" H4 fn_803F3404(long idx, FD* obj) {
#endif
    if (idx == 0) return obj->v5();
    TEnt* e = (TEnt*)((char*)lbl_8054EE40 + idx * 32);
    if (e->c[0] == 0) return obj->v5();
    void* tag = lbl_8055122C;
    if (obj->v1() == lbl_8055122C) {
        for (unsigned long i = 0; i < 2; i++) {
            FD* k = e->c[i];
            if (!k) break;
            if (k->v1() == tag) return obj->v5();
        }
        for (unsigned long i = 0; i < 2; i++) {
            FD* k = e->c[i];
            if (!k) break;
            if (k->v1() != tag) return e->c[i]->v5();
        }
    }
    return obj->v5();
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
void fn_803F52D0(void* self, Tri tmp);
void fn_803F5254(void* self, void* a, long b);
void fn_803F5400(void* self, Tri tmp);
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

// 0x803F3AA8: calls self->v1() for the key, looks the handler record (a pointer-to-member of a 4-byte local) up in the
// dispatch table and calls it with this = the local and (self, a, b)
extern "C" void fn_803F3AA8(void* self, void* a, long b) {
    FI* o = (FI*)self;
    void* key = o->v1();
    void* table = fn_803F3C1C();
    Pmf12 pm = *(Pmf12*)fn_803F3B54(table, key);
    Acc L;
    if (pm) (L.*pm)(self, a, b);
}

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
    void* r;
    fn_803E31F8(&it, lbl_80551228, arg, 1, -1);
    while (fn_803E2644(&it) == 0) {
        unsigned char lvl = fn_803E31A0(fn_803E31D0(&it));
        void* e = (void*)(((unsigned long)self + lvl * 12) + 0xc);   // integer form: keeps self + lvl*12 in a temporary before adding 0xc
        if (fn_803F3BF4(e, self) == 0) {
            r = e;
            goto done;
        }
        fn_803E2654(&it);
    }
    r = self;
done:
    return r;
}

// 0x803F3BF4: a pointer-to-member compare returning whether it is equal
extern "C" int fn_803F3BF4(void* a, void* b) {
    return __ptmf_cmpr(a, b) == 0;
}

// 0x803F3C1C: builds the 5 handler entries {class id, 3-word pointer-to-member record} (a constant 80-byte table copied
// by the compiler's block-copy loop, the five class ids patched in) and registers them once; returns the dispatch object
extern "C" void* fn_803F3C1C() {
    struct Blk80 { unsigned long w[20]; };
    unsigned long e[20];
    *(Blk80*)e = *(Blk80*)lbl_80448FB0;
    e[0] = lbl_80550FE8;
    e[4] = lbl_80550EC4;
    e[8] = lbl_80551144;
    e[12] = lbl_805510E4;
    e[16] = lbl_80551148;
    if (!lbl_8054EE44) {
        fn_803F4BE0(lbl_80547690, e, 5, lbl_8042DF28);
        lbl_8054EE44 = 1;
    }
    return lbl_80547690;
}

#define NODE_NEW(n)     Node* n;     if (lbl_8053F444.f) n = (Node*)fn_80400B98(&lbl_8053F444);     else n = (Node*)lbl_8054DA18(12, 0);     if (n) { n->vptr = lbl_80497488; n->w4 = 0; n->vptr = lbl_8049C9E0; n->vptr = lbl_80497434; }

// 0x803F3CE4: x->v8() gives a short pair (default lbl_8054EE74); kind 11/4 takes the first, 12/5 the second;
// returns a new node (class vptr chain, value at +8) or 0
extern "C" void* fn_803F3CE4(void* self, FI* x, long kind) {
    Pair16* p = (Pair16*)x->v8();
    if (!p) p = &lbl_8054EE74;
    switch (kind) {
    case 0xb:
    case 4: {
        Node* n;
        if (lbl_8053F444.f) n = (Node*)fn_80400B98(&lbl_8053F444);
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
        if (lbl_8053F444.f) n = (Node*)fn_80400B98(&lbl_8053F444);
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
        if (lbl_8053F444.f) n = (Node*)fn_80400B98(&lbl_8053F444);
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
        if (lbl_8053F444.f) n = (Node*)fn_80400B98(&lbl_8053F444);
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
        if (lbl_8053F444.f) n = (Node*)fn_80400B98(&lbl_8053F444);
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
        if (lbl_8053F444.f) n = (Node*)fn_80400B98(&lbl_8053F444);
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
        if (lbl_8053F444.f) n = (Node*)fn_80400B98(&lbl_8053F444);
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

// 0x803F40F8: x->v8() gives a float rectangle (default lbl_80549190); kind 11..16 makes a node holding one of its
// four floats (11/13: 0, 12/14: 1, 15: 2, 16: 3) with the vptr chain lbl_80497488 / lbl_8049C9E0 / lbl_80497128
extern "C" void* fn_803F40F8(void* self, FI* x, long kind) {
    float* p = (float*)x->v8();
    if (!p) p = lbl_80549190;
    switch (kind) {
    case 11:
    case 13: {
        Node* n;
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98(&lbl_8053F2A0);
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
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98(&lbl_8053F2A0);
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
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98(&lbl_8053F2A0);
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
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98(&lbl_8053F2A0);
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

#define NODE_ALLOC(n)     Node* n;     if (lbl_8053F444.f) n = (Node*)fn_80400B98(&lbl_8053F444);     else n = (Node*)lbl_8054DA18(12, 0);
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
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98(&lbl_8053F2A0);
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
        if (lbl_8053F2A0.f) n = (Node*)fn_80400B98(&lbl_8053F2A0);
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

// NONMATCHING: 97.8% the dead store of 0 into the `this` local in the no-handler path uses r0 (the original shares r3 with the result)
// 0x803F47C4: calls the list record's pointer-to-member (this = a 4-byte local) with (obj, arg) and stores the returned
// ref-counted node into *out with a reference bump; without a handler the local and the result are 0
extern "C" void fn_803F47C4(void** out, void* obj, long arg) {
    FI* o = (FI*)obj;
    void* key = o->v1();
    void* table = fn_803F495C();
    PmfR pm = *(PmfR*)fn_803F4894(table, key);
    Acc L;
    void* var = pm ? (L.*pm)(obj, arg) : (void*)(L.v = 0);
    *out = var;
    if (var) ((unsigned long*)var)[1] = ((unsigned long*)var)[1] + 1;
}

// 0x803F4894: as fn_803F3B54 with fn_803F4934 as the test
extern "C" void* fn_803F4894(void* self, void* arg) {
    FList it;
    void* r;
    fn_803E31F8(&it, lbl_80551228, arg, 1, -1);
    while (fn_803E2644(&it) == 0) {
        unsigned char lvl = fn_803E31A0(fn_803E31D0(&it));
        void* e = (void*)(((unsigned long)self + lvl * 12) + 0xc);   // integer form: keeps self + lvl*12 in a temporary before adding 0xc
        if (fn_803F4934(e, self) == 0) {
            r = e;
            goto done;
        }
        fn_803E2654(&it);
    }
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

// 0x803F495C: as fn_803F3C1C with the table lbl_80449000, flag lbl_8054EE45, object lbl_80548290 and fn_803F4C98
extern "C" void* fn_803F495C() {
    struct Blk80 { unsigned long w[20]; };
    unsigned long e[20];
    *(Blk80*)e = *(Blk80*)lbl_80449000;
    e[0] = lbl_80550FE8;
    e[4] = lbl_80550EC4;
    e[8] = lbl_80551144;
    e[12] = lbl_805510E4;
    e[16] = lbl_80551148;
    if (!lbl_8054EE45) {
        fn_803F4C98(lbl_80548290, e, 5, lbl_8042DF28);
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

// NONMATCHING: 95.7% the original is the class constructor itself (no null test); the placement new needed to get the
// compiler's array value-initialisation loop adds `cmpwi r3,0 / beq` (8 bytes); everything else is identical; logic verified
// 0x803F4BE0: constructor of the 256-record pointer-to-member table (0xC00 bytes): record 0 = the empty record
// lbl_8042DF28, the other 255 records zeroed, then `c` is stored into every record equal to record 0 (fn_803F52D0) and
// the `b` entries `a` (16 bytes each: class object + record) are inserted (fn_803F5254)
extern "C" void* fn_803F4BE0(void* self, void* a, long b, Tri c) {
    new (self) PmfTbl();
    fn_803F52D0(self, c);
    fn_803F5254(self, a, b);
    return self;
}

// NONMATCHING: 95.7% same as fn_803F4BE0 (placement new adds the null test): initialisers fn_803F5400 and fn_803F5384; logic verified
// 0x803F4C98: the second instantiation of the table constructor
extern "C" void* fn_803F4C98(void* self, void* a, long b, Tri c) {
    new (self) PmfTbl();
    fn_803F5400(self, c);
    fn_803F5384(self, a, b);
    return self;
}
