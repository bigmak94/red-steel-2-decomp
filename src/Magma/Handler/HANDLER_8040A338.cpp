// Magma handler packet D0753 (0x8040A338-0x8040A9BC): speed mode (default "magma" profile, no include).
// Part of the handler TU that ends with the static initialiser fn_8040A560: a short-pair copy from an
// interface result, three deleting destructors (nested "if (this)" chains around the base destructors),
// class-id getters and QueryInterface chains, pointer-to-member flag test and thunks, the initialiser.

extern "C" {
void fn_803A969C(void* self, long del);                       // base destructor (3-level chain)
int fn_80400FC8(void* obj, void* self);                       // non-zero: fn_80400E64, else lbl_8054DA1C
void fn_80400E64(void* obj, void* self);
void fn_804008CC(void* self, long del);                       // base destructor
void fn_804012E8(void* self, long del);                       // base destructor of the registrar
void fn_802A5A10(void* p);                                    // operator delete
void fn_8040085C(void* obj, long size, long a, long b, const void* name);   // constructor
void fn_803F0E08(void* obj, void* elem);
void fn_804012AC(void* obj);                                  // registrar base constructor
void fn_80402030(void* obj);                                  // registration step
void fn_803AFBFC(void* self, short del);                      // destructors (addresses only)
void fn_803AFB3C(void* self, short del);
void* __register_global_object(void* obj, void* dtor, void* chain);
int __ptmf_test(void* ptmf);
void* fn_8040A8A0(char* self, short del);
}

extern char lbl_8054AF28[0x30];                // static object (vtable lbl_8049EB90)
extern char lbl_8054AF58[0x28];                // static object, deleting destructor fn_8040A8A0
extern char lbl_8054AF78[0x50];                // two 0x28-byte elements
extern char lbl_8054AFC8[0x1e4];               // large static object
extern char lbl_8054AF40[], lbl_8054AF4C[];    // __register_global_object chains
extern char lbl_8049EB90[], lbl_8049EB64[], lbl_8049EB70[], lbl_8049CAC8[], lbl_8049EB28[], lbl_8049EF38[];
extern char lbl_8049F1B0[], lbl_80498DE8[], lbl_80497EA0[];
extern char lbl_80497468[], lbl_80499198[], lbl_80499188[], lbl_8054B1AC[], lbl_8054B1B8[];
extern unsigned long lbl_8049EB58[3], lbl_8049EB4C[3], lbl_8042DF28[3];
extern char lbl_8054EF6C[4], lbl_8054EF68[4], lbl_8054DA50[4];   // small data
extern short lbl_8054EF70[2];
extern char lbl_8054EC98[4];
extern char lbl_805403B0[0x10];
extern char lbl_8054EC9D, lbl_8054EC9F;                       // initialiser guards (small data)
extern unsigned long lbl_8054EE74;                            // fallback word (small data)
extern unsigned long lbl_805513A8, lbl_805513D0, lbl_80551420, lbl_80550FC0, lbl_80550FA8;
extern void (*lbl_8054DA1C)(void*);                           // Magma operator delete hook

struct Tgt;
typedef void* (Tgt::*Cb2)(void*, void*);                      // member-function pointer (12 bytes)

// ---- 0x8040A338: copy two shorts of a 4-byte result of a virtual call (slot 0x28) into self+0x24/+0x26 ----
struct Iface {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4();
    virtual void* v5(); virtual void* v6(); virtual void* v7(); virtual void* v8();     // slot 0x28
};
extern "C" void fn_8040A338(char* self, Iface* obj) {
    char* p = (char*)obj->v8();
    unsigned long v = p == 0 ? lbl_8054EE74 : *(unsigned long*)p;
    short* h = (short*)&v;
    *(short*)(self + 0x24) = h[0];
    *(short*)(self + 0x26) = h[1];
}

// ---- 0x8040A39C: scalar deleting destructor (3-level base chain, then the delete hook or the release) -----
extern "C" void* fn_8040A39C(char* self, short del) {
    if (self) {
        if (self) {
            if (self) fn_803A969C(self, 0);
        }
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8054AF58, self)) fn_80400E64(lbl_8054AF58, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// ---- 0x8040A438: destructor of the registrar object (5-level base chain, then operator delete) ------------
extern "C" void* fn_8040A438(char* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) { if (self) fn_804012E8(self, 0); } } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// ---- 0x8040A4A4 / 0x8040A4B0: address of the static object ------------------------------------------------
extern "C" void* fn_8040A4A4() { return lbl_8054AF28; }
extern "C" void* fn_8040A4B0() { return lbl_8054AF28; }

// ---- 0x8040A4BC: class id ----------------------------------------------------------------------------------
extern "C" unsigned long fn_8040A4BC() { return lbl_805513A8; }

// ---- 0x8040A4C4 / 0x8040A508: QueryInterface by class id (self or 0) ---------------------------------------
extern "C" void* fn_8040A4C4(void* self, unsigned long id) {
    if (id == lbl_805513A8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_8040A508(void* self, unsigned long id) {
    if (id == lbl_805513A8) return self;
    if (id == lbl_805513D0) return self;
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// ---- 0x8040A54C: copy two shorts from src to self+0x24 / +0x26 --------------------------------------------
extern "C" void fn_8040A54C(char* self, short* src) {
    *(short*)(self + 0x24) = src[0];
    *(short*)(self + 0x26) = src[1];
}

// ---- 0x8040A560: static initialiser of the handler TU (objects, registrar, global destructors) ------------
// NONMATCHING: 89.7% the zeroing loop is a bdnz loop (0x3a, not unrolled) in the original; counted for/do loops
// are unrolled 8x in speed mode, so this is an end-pointer loop; the register allocation of the table pointers
// (lis/addi placement of lbl_8054AF78, lbl_8042DF28, lbl_805403B0) also differs
extern "C" void fn_8040A560() {
    char* A = lbl_8054AF28;
    *(unsigned long*)(A + 0x00) = (unsigned long)lbl_8049EB90;
    *(unsigned long*)(A + 0x04) = (unsigned long)lbl_8054DA50;
    *(unsigned long*)(A + 0x08) = 0;
    *(unsigned long*)(A + 0x0c) = (unsigned long)lbl_8054EF68;
    A[0x10] = 1;
    A[0x11] = 0;
    A[0x12] = 0;
    A[0x13] = 0;
    A[0x14] = 0;

    // registrar object (vptr only) with five registration steps
    fn_804012AC(lbl_8054EF6C);
    *(unsigned long*)lbl_8054EF6C = (unsigned long)lbl_80497EA0;
    fn_80402030(lbl_8054EF6C);
    *(unsigned long*)lbl_8054EF6C = (unsigned long)lbl_80498DE8;
    fn_80402030(lbl_8054EF6C);
    *(unsigned long*)lbl_8054EF6C = (unsigned long)lbl_8049F1B0;
    fn_80402030(lbl_8054EF6C);
    *(unsigned long*)lbl_8054EF6C = (unsigned long)lbl_8049EF38;
    fn_80402030(lbl_8054EF6C);
    *(unsigned long*)lbl_8054EF6C = (unsigned long)lbl_8049EB28;
    fn_80402030(lbl_8054EF6C);
    __register_global_object(lbl_8054EF6C, (void*)fn_8040A438, lbl_8054AF40);

    lbl_8054EF70[0] = 0;
    short* sp = lbl_8054EF70;
    sp[1] = 0;

    // 0x28-byte object with a deleting destructor
    fn_8040085C(lbl_8054AF58, 0x28, 1, 0, 0);
    *(unsigned long*)lbl_8054AF58 = (unsigned long)lbl_8049EB64;
    __register_global_object(lbl_8054AF58, (void*)fn_8040A8A0, lbl_8054AF4C);

    // two-element table at lbl_8054AF78
    char* E = lbl_8054AF78;
    unsigned long vt = (unsigned long)lbl_8049EB70;
    *(unsigned long*)E = vt;
    *(unsigned long*)(E + 0x04) = 0;
    *(unsigned long*)(E + 0x08) = 0;
    unsigned long* s0 = lbl_8042DF28;
    unsigned long w0 = s0[0];
    unsigned long w1 = s0[1];
    *(unsigned long*)(E + 0x0c) = w0;
    *(unsigned long*)(E + 0x10) = w1;
    unsigned long w2 = s0[2];
    *(unsigned long*)(E + 0x14) = w2;
    *(unsigned long*)(E + 0x18) = w0;
    *(unsigned long*)(E + 0x1c) = w1;
    *(unsigned long*)(E + 0x20) = w2;
    E[0x24] = 0;
    *(unsigned long*)(E + 0x28) = vt;
    *(unsigned long*)(E + 0x2c) = 0x20;
    *(unsigned long*)(E + 0x30) = 6;
    unsigned long* s1 = lbl_8049EB58;
    unsigned long t0 = s1[0];
    unsigned long t1 = s1[1];
    *(unsigned long*)(E + 0x34) = t0;
    *(unsigned long*)(E + 0x38) = t1;
    unsigned long t2 = s1[2];
    *(unsigned long*)(E + 0x3c) = t2;
    unsigned long* s2 = lbl_8049EB4C;
    unsigned long u0 = s2[0];
    unsigned long u1 = s2[1];
    *(unsigned long*)(E + 0x40) = u0;
    *(unsigned long*)(E + 0x44) = u1;
    unsigned long u2 = s2[2];
    *(unsigned long*)(E + 0x48) = u2;
    E[0x4c] = 0;

    // object at lbl_8054AFC8: zeroed table of 0x3a x 8 bytes, three flag bytes
    char* G = lbl_8054AFC8;
    *(unsigned long*)(G + 0x04) = 0;
    *(unsigned long*)(G + 0x08) = 0;
    *(unsigned long*)(G + 0x0c) = 0;
    *(unsigned long*)(G + 0x00) = (unsigned long)lbl_8049CAC8;
    char* q = G + 0x0c;
    char* qend = q + 0x3a * 8;
    while (q != qend) {
        *(unsigned long*)(q + 4) = 0;
        q += 8;
        *(unsigned long*)q = 0;
    }
    G[0x1e0] = 0;
    G[0x1e1] = 0;
    G[0x1e2] = 0;

    char* p = lbl_8054AF78;
    char* e = p;
    for (unsigned long i = 0; i < 2; i++) {
        if (*(unsigned long*)(p + 4)) fn_803F0E08(G, e);
        p += 0x28;
        e += 0x28;
    }

    if (!lbl_8054EC9D) {
        fn_8040085C(lbl_805403B0, 0xc, 0, 0x20, lbl_8049EB90 + 9);
        *(unsigned long*)lbl_805403B0 = (unsigned long)lbl_80499188;
        __register_global_object(lbl_805403B0, (void*)fn_803AFBFC, lbl_8054B1AC);
        lbl_8054EC9D = 1;
    }
    if (!lbl_8054EC9F) {
        fn_804012AC(lbl_8054EC98);
        *(unsigned long*)lbl_8054EC98 = (unsigned long)lbl_80497468;
        fn_80402030(lbl_8054EC98);
        *(unsigned long*)lbl_8054EC98 = (unsigned long)lbl_80499198;
        fn_80402030(lbl_8054EC98);
        __register_global_object(lbl_8054EC98, (void*)fn_803AFB3C, lbl_8054B1B8);
        lbl_8054EC9F = 1;
    }
}

// ---- 0x8040A8A0: scalar deleting destructor (base destructor, then the delete hook) ------------------------
extern "C" void* fn_8040A8A0(char* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x8040A90C: word at +4 ------------------------------------------------------------------------------
extern "C" void* fn_8040A90C(char* self) { return *(void**)(self + 4); }

// ---- 0x8040A914: flags of the two member-function pointers (+0xc, +0x18) or'ed into the word at +8 ---------
extern "C" unsigned long fn_8040A914(char* self) {
    unsigned long bit10 = __ptmf_test(self + 0x18) ? 0x10 : 0;
    unsigned long bit8 = __ptmf_test(self + 0xc) ? 0x8 : 0;
    return *(unsigned long*)(self + 8) | (bit8 | bit10);
}

// ---- 0x8040A980: byte at +0x24 ---------------------------------------------------------------------------
extern "C" unsigned char fn_8040A980(char* self) { return *(unsigned char*)(self + 0x24); }

// ---- 0x8040A988: call the member-function pointer stored at holder+0xc with this = self ------------------
// NONMATCHING: 99.6% the original calls the runtime helper fn_802A61B4 (not __ptmf_scall as fn_8040A9BC does)
extern "C" void* fn_8040A988(Tgt* self, char* holder, void* a, void* b) {
    return (self->*(*(Cb2*)(holder + 0xc)))(a, b);
}

// ---- 0x8040A9BC: call the member-function pointer stored at self+0x18 with this = obj ---------------------
extern "C" void* fn_8040A9BC(char* self, Tgt* obj, void* a, void* b) {
    return (obj->*(*(Cb2*)(self + 0x18)))(a, b);
}
