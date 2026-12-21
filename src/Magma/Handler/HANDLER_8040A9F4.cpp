// Magma handler packet D0754 (0x8040A9F4-0x8040B8BC): speed mode (default "magma" profile, no include).
// Two class kits: a 0x4c-byte handler object (constructor, copy, field merge 0x8040AC50) and a family of
// factories that build a 0x0c/0x10-byte ref-counted node from a static descriptor (0x8040B198-0x8040B6A0),
// plus small getters that copy a field from a virtual object.

extern "C" {
void fn_8040C460(char* self);                       // base class constructor
void fn_8040C4EC(char* self);                       // base class constructor (second kit)
void fn_8040C53C(char* self, char* src);            // base class copy
void fn_8040C620(char* self, char* src);            // base class merge (part of 0x8040AC50)
unsigned char fn_80408330(void* ctx, unsigned char a, unsigned char b, char* src);   // byte combine
signed char fn_80408440(void* ctx, signed char a, signed char b, char* src);           // signed byte combine
void* fn_80400B98(void* pool);                            // node factory (flag set)
void fn_802A5A10(void* p);                          // runtime delete
void fn_8040AAD8(char* self);                       // defaults (defined below)
}
extern char lbl_8049EBE0[0x10], lbl_8049EC58[0x10];        // vtables of the handler class
extern char lbl_8054B380[0x10];                            // static object returned by fn_8040B180/B18C
extern unsigned char lbl_8053F444[0x10], lbl_8053F40C[0x10], lbl_805403B0[0x10];   // static descriptors (flag at +8)
extern char lbl_80497488[0x10], lbl_8049C9E0[0x10], lbl_80497434[0x10];   // node vtables
extern char lbl_804973CC[0x10], lbl_80499054[0x10];
extern unsigned long lbl_8054EF80, lbl_8054EF84, lbl_8054EF88;            // default values (sda21)
extern unsigned long lbl_80551290, lbl_8054EE78;                          // fallback values (sda21)
extern void* lbl_8054EDE0;                                                // context of the merge functions
extern void (*lbl_8054DA1C)(void*);                                       // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long, long);                        // Magma new hook

// ---- 0x8040A9F4: constructor of the handler class (vtables, -1 fields, defaults) ----------------------------
// NONMATCHING: 87.8% the -1 fill loop: bdnz form not reproduced (while/for forms get unrolled; do-while differs in the loop test)
extern "C" void* fn_8040A9F4(char* self) {
    fn_8040C460(self);
    *(void**)self = (void*)lbl_8049EBE0;
    *(void**)(self + 0x2c) = (void*)lbl_8049EC58;
    long neg = -1;
    *(long*)(self + 0x34) = neg;
    *(long*)(self + 0x38) = neg;
    long* end = (long*)(self + 0x48);
    long* p = (long*)(self + 0x3c);
    if (p < end) {
        unsigned long n = ((unsigned long)end + 3 - (unsigned long)p) >> 2;
        do {
            *p++ = neg;
        } while (--n);
    }
    *(long*)(self + 0x48) = -1;
    fn_8040AAD8(self);
    return self;
}

// ---- 0x8040AA88: scalar deleting destructor (no base destructor) -----------------------------------------------
extern "C" void* fn_8040AA88(char* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x8040AAD8: set the default values of the handler object -----------------------------------------------
extern "C" void fn_8040AAD8(char* self) {
    self[0x30] = 1;
    *(unsigned long*)(self + 0x34) = lbl_8054EF80;
    *(unsigned long*)(self + 0x38) = lbl_8054EF84;
    *(unsigned long*)(self + 0x3c) = lbl_8054EF84;
    *(unsigned long*)(self + 0x40) = lbl_8054EF84;
    *(unsigned long*)(self + 0x44) = lbl_8054EF84;
    *(unsigned long*)(self + 0x48) = lbl_8054EF88;
    self[0x4c] = 0;
    self[0x4d] = 0;
}

// ---- 0x8040AB20: the same defaults after the base constructor -----------------------------------------------
extern "C" void fn_8040AB20(char* self) {
    fn_8040C4EC(self);
    self[0x30] = 1;
    *(unsigned long*)(self + 0x34) = lbl_8054EF80;
    *(unsigned long*)(self + 0x38) = lbl_8054EF84;
    *(unsigned long*)(self + 0x3c) = lbl_8054EF84;
    *(unsigned long*)(self + 0x40) = lbl_8054EF84;
    *(unsigned long*)(self + 0x44) = lbl_8054EF84;
    *(unsigned long*)(self + 0x48) = lbl_8054EF88;
    self[0x4c] = 0;
    self[0x4d] = 0;
}

// ---- 0x8040AB90 / 0x8040ABAC: thunks: b->virtual slot 0x94 (a) with the arguments swapped ---------------------
// Slot 0x94 = index 35 of the vtable (a call with the argument swapped).
struct VThunk {
    virtual void g0();
    virtual void g1();
    virtual void g2();
    virtual void g3();
    virtual void g4();
    virtual void g5();
    virtual void g6();
    virtual void g7();
    virtual void g8();
    virtual void g9();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void g17();
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35(void* a);
};
extern "C" void fn_8040AB90(void* a, void* b) {
    ((VThunk*)b)->g35(a);
}
extern "C" void fn_8040ABAC(void* a, void* b) {
    ((VThunk*)b)->g35(a);
}

// ---- 0x8040ABC8: copy of the handler fields (base copy first) ----------------------------------------------
extern "C" void fn_8040ABC8(char* self, char* src) {
    fn_8040C53C(self, src);
    self[0x30] = src[0x30];
    *(unsigned long*)(self + 0x34) = *(unsigned long*)(src + 0x34);
    *(unsigned long*)(self + 0x38) = *(unsigned long*)(src + 0x38);
    *(unsigned long*)(self + 0x3c) = *(unsigned long*)(src + 0x3c);
    *(unsigned long*)(self + 0x40) = *(unsigned long*)(src + 0x40);
    *(unsigned long*)(self + 0x44) = *(unsigned long*)(src + 0x44);
    *(unsigned long*)(self + 0x48) = *(unsigned long*)(src + 0x48);
    unsigned char c = src[0x4c];
    self[0x4c] = (signed char)c;
    c = src[0x4d];
    self[0x4d] = (signed char)c;
}

union Word4 { unsigned long w; unsigned char b[4]; };

// ---- 0x8040AC50: field-by-field merge of the two source objects of a node (1260 bytes) ------------------------
// Bits 0x10000 .. 0x20000000 of node+0x10 select a field that is NOT taken from the base copy (the mask word is
// read again for every field); the flag word of the second object decides between a combine (fn_80408330 per
// byte, fn_80408440 for signed bytes) and a plain copy of the first object.
// NONMATCHING: 99.0% only the register save form differs (target _savegpr_24, ours stmw; byte match with
// use_lmw_stmw off); logic verified
#define MERGE_BYTE(BIT, OFF)                                         \
    if (~*(unsigned long*)(src + 0x10) & (BIT)) {                    \
        unsigned char yb = y[OFF];                                   \
        unsigned char xb = x[OFF];                                   \
        unsigned char rb;                                            \
        if (yf & (BIT)) rb = fn_80408330(lbl_8054EDE0, xb, yb, src); \
        else rb = xb;                                                \
        ((unsigned char*)out)[OFF] = rb;                             \
    }
#define MERGE_SBYTE(BIT, OFF)                                        \
    if (~*(unsigned long*)(src + 0x10) & (BIT)) {                    \
        signed char yb = y[OFF];                                     \
        signed char xb = x[OFF];                                     \
        signed char rb;                                              \
        if (yf & (BIT)) rb = fn_80408440(lbl_8054EDE0, xb, yb, src); \
        else rb = xb;                                                \
        ((signed char*)out)[OFF] = rb;                               \
    }
// packs the four combined bytes back into a word (b0 = most significant)
inline unsigned long MergePack(unsigned char c0, unsigned char c1, unsigned char c2, unsigned char c3) {
    Word4 rw;
    rw.b[3] = c3;
    rw.b[2] = c2;
    rw.b[1] = c1;
    rw.b[0] = c0;
    return rw.w;
}
#define MERGE_WORD(BIT, OFF)                                                     \
    if (~*(unsigned long*)(src + 0x10) & (BIT)) {                                \
        Word4 xw, yw;                                                            \
        unsigned long r;                                                         \
        yw.w = *(unsigned long*)(y + (OFF));                                     \
        xw.w = *(unsigned long*)(x + (OFF));                                     \
        r = xw.w;                                                                \
        if (yf & (BIT)) {                                                        \
            unsigned char c0 = fn_80408330(lbl_8054EDE0, xw.b[0], yw.b[0], src); \
            unsigned char c1 = fn_80408330(lbl_8054EDE0, xw.b[1], yw.b[1], src); \
            unsigned char c2 = fn_80408330(lbl_8054EDE0, xw.b[2], yw.b[2], src); \
            unsigned char c3 = fn_80408330(lbl_8054EDE0, xw.b[3], yw.b[3], src); \
            r = MergePack(c0, c1, c2, c3);                                       \
        }                                                                        \
        *(unsigned long*)(out + (OFF)) = r;                                      \
    }

extern "C" void fn_8040AC50(char* out, char* src) {
    fn_8040C620(out, src);
    char* x;
    unsigned long yf;
    char* y;
    x = *(char**)(src + 8);
    y = *(char**)(src + 0xc);
    yf = *(unsigned long*)(y + 8);
    MERGE_BYTE(0x10000, 0x30)
    MERGE_WORD(0x20000, 0x34)
    MERGE_WORD(0x800000, 0x38)
    MERGE_WORD(0x1000000, 0x3c)
    MERGE_WORD(0x2000000, 0x40)
    MERGE_WORD(0x4000000, 0x44)
    MERGE_WORD(0x8000000, 0x48)
    MERGE_SBYTE(0x10000000, 0x4c)
    MERGE_SBYTE(0x20000000, 0x4d)
}

#undef MERGE_BYTE
#undef MERGE_SBYTE
#undef MERGE_WORD

// ---- 0x8040B13C: scalar deleting destructor of a plain object -----------------------------------------------
extern "C" void* fn_8040B13C(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// ---- 0x8040B180 / 0x8040B18C: address of the static object ------------------------------------------------
extern "C" void* fn_8040B180() { return lbl_8054B380; }
extern "C" void* fn_8040B18C() { return lbl_8054B380; }

// ---- 0x8040B198: factory of a node (flag at +8 of 0x8053F444): stores the node in *out, refcount +1 --------
// Node: vptr, refcount at +4, the byte of src+0x30 at +8.
extern "C" void fn_8040B198(void** out, char* src) {
    char* o;
    if (lbl_8053F444[8]) o = (char*)fn_80400B98(lbl_8053F444);
    else o = (char*)lbl_8054DA18(12, 0);
    if (o) {
        unsigned long tag = (unsigned char)src[0x30];
        *(void**)o = (void*)lbl_80497488;
        *(unsigned long*)(o + 4) = 0;
        *(void**)o = (void*)lbl_8049C9E0;
        *(void**)o = (void*)lbl_80497434;
        *(unsigned long*)(o + 8) = tag;
    }
    *out = o;
    if (o) *(unsigned long*)(o + 4) += 1;
}

// ---- 0x8040B250: the same node with the word of src+0x34 (flag at +8 of 0x8053F40C) -------------------------
extern "C" void fn_8040B250(void** out, char* src) {
    char* o;
    if (lbl_8053F40C[8]) o = (char*)fn_80400B98(lbl_8053F40C);
    else o = (char*)lbl_8054DA18(12, 0);
    if (o) {
        unsigned long tag = *(unsigned long*)(src + 0x34);
        *(void**)o = (void*)lbl_80497488;
        *(unsigned long*)(o + 4) = 0;
        *(void**)o = (void*)lbl_8049C9E0;
        *(void**)o = (void*)lbl_804973CC;
        *(unsigned long*)(o + 8) = tag;
    }
    *out = o;
    if (o) *(unsigned long*)(o + 4) += 1;
}

// ---- 0x8040B308 / 0x8040B3C0 / 0x8040B478 / 0x8040B530 / 0x8040B5E8: the same node, word of src+0x38/3c/40/44/48
extern "C" void fn_8040B308(void** out, char* src) {
    char* o;
    if (lbl_8053F40C[8]) o = (char*)fn_80400B98(lbl_8053F40C);
    else o = (char*)lbl_8054DA18(12, 0);
    if (o) {
        *(void**)o = (void*)lbl_80497488;
        *(unsigned long*)(o + 4) = 0;
        *(void**)o = (void*)lbl_8049C9E0;
        *(void**)o = (void*)lbl_804973CC;
        *(unsigned long*)(o + 8) = *(unsigned long*)(src + 0x38);
    }
    *out = o;
    if (o) *(unsigned long*)(o + 4) += 1;
}

extern "C" void fn_8040B3C0(void** out, char* src) {
    char* o;
    if (lbl_8053F40C[8]) o = (char*)fn_80400B98(lbl_8053F40C);
    else o = (char*)lbl_8054DA18(12, 0);
    if (o) {
        *(void**)o = (void*)lbl_80497488;
        *(unsigned long*)(o + 4) = 0;
        *(void**)o = (void*)lbl_8049C9E0;
        *(void**)o = (void*)lbl_804973CC;
        *(unsigned long*)(o + 8) = *(unsigned long*)(src + 0x3c);
    }
    *out = o;
    if (o) *(unsigned long*)(o + 4) += 1;
}

extern "C" void fn_8040B478(void** out, char* src) {
    char* o;
    if (lbl_8053F40C[8]) o = (char*)fn_80400B98(lbl_8053F40C);
    else o = (char*)lbl_8054DA18(12, 0);
    if (o) {
        *(void**)o = (void*)lbl_80497488;
        *(unsigned long*)(o + 4) = 0;
        *(void**)o = (void*)lbl_8049C9E0;
        *(void**)o = (void*)lbl_804973CC;
        *(unsigned long*)(o + 8) = *(unsigned long*)(src + 0x40);
    }
    *out = o;
    if (o) *(unsigned long*)(o + 4) += 1;
}

extern "C" void fn_8040B530(void** out, char* src) {
    char* o;
    if (lbl_8053F40C[8]) o = (char*)fn_80400B98(lbl_8053F40C);
    else o = (char*)lbl_8054DA18(12, 0);
    if (o) {
        *(void**)o = (void*)lbl_80497488;
        *(unsigned long*)(o + 4) = 0;
        *(void**)o = (void*)lbl_8049C9E0;
        *(void**)o = (void*)lbl_804973CC;
        *(unsigned long*)(o + 8) = *(unsigned long*)(src + 0x44);
    }
    *out = o;
    if (o) *(unsigned long*)(o + 4) += 1;
}

extern "C" void fn_8040B5E8(void** out, char* src) {
    char* o;
    if (lbl_8053F40C[8]) o = (char*)fn_80400B98(lbl_8053F40C);
    else o = (char*)lbl_8054DA18(12, 0);
    if (o) {
        *(void**)o = (void*)lbl_80497488;
        *(unsigned long*)(o + 4) = 0;
        *(void**)o = (void*)lbl_8049C9E0;
        *(void**)o = (void*)lbl_804973CC;
        *(unsigned long*)(o + 8) = *(unsigned long*)(src + 0x48);
    }
    *out = o;
    if (o) *(unsigned long*)(o + 4) += 1;
}

// ---- 0x8040B6A0: the node with two halfwords (signed bytes of src+0x4c / +0x4d) (flag of 0x805403B0) ---------
extern "C" void fn_8040B6A0(void** out, char* src) {
    char* o;
    if (lbl_805403B0[8]) o = (char*)fn_80400B98(lbl_805403B0);
    else o = (char*)lbl_8054DA18(12, 0);
    if (o) {
        short a = (signed char)src[0x4c];
        short b = (signed char)src[0x4d];
        *(void**)o = (void*)lbl_80497488;
        *(unsigned long*)(o + 4) = 0;
        *(void**)o = (void*)lbl_8049C9E0;
        *(void**)o = (void*)lbl_80499054;
        *(short*)(o + 8) = a;
        *(short*)(o + 0xa) = b;
    }
    *out = o;
    if (o) *(unsigned long*)(o + 4) += 1;
}

// ---- 0x8040B768 / 0x8040B7C0 / 0x8040B814 / 0x8040B868: copy a field of a virtual object (slot 0x28) ----------
// The virtual getter (slot 0x28 = index 8) returns a pointer; a null pointer yields the fallback global,
// otherwise the word it points to.
struct VGet {
    virtual void* g0(); virtual void* g1(); virtual void* g2(); virtual void* g3(); virtual void* g4();
    virtual void* g5(); virtual void* g6(); virtual void* g7(); virtual void* g8();
};
extern "C" void fn_8040B768(char* self, void* other) {
    void* p = ((VGet*)other)->g8();
    unsigned long v;
    if (p == 0) v = lbl_80551290;
    else v = *(unsigned long*)p;
    *(unsigned char*)(self + 0x30) = (unsigned char)v;
}

extern "C" void fn_8040B7C0(char* self, void* other) {
    void* p = ((VGet*)other)->g8();
    unsigned long v;
    if (p == 0) v = lbl_8054EE78;
    else v = *(unsigned long*)p;
    *(unsigned long*)(self + 0x34) = v;
}

extern "C" void fn_8040B814(char* self, void* other) {
    void* p = ((VGet*)other)->g8();
    unsigned long v;
    if (p == 0) v = lbl_8054EE78;
    else v = *(unsigned long*)p;
    *(unsigned long*)(self + 0x38) = v;
}

extern "C" void fn_8040B868(char* self, void* other) {
    void* p = ((VGet*)other)->g8();
    unsigned long v;
    if (p == 0) v = lbl_8054EE78;
    else v = *(unsigned long*)p;
    *(unsigned long*)(self + 0x3c) = v;
}
