// Magma widget group, packet D0654 (0x803C1B08-0x803C2B90), speed mode (default "magma" profile, no include).
// Two sub-groups: small accessors / QueryInterface-style casts / ptmf-slot helpers (0x803C1B08-0x803C2B90) and the
// static initialiser at 0x803C1E00 (class-descriptor table + six registrations).

extern "C" {
void fn_803A8FF4(void*, unsigned long);
void fn_804012E8(void*, long);
void fn_802A5A10(void*);
void fn_804008CC(void*, long);
void fn_803B6824(void*, long, long);
long __ptmf_test(void*);
}

extern void (*lbl_8054DA1C)(void*);                 // Magma delete hook (called through the pointer)
extern unsigned long lbl_80551284;                  // 4-byte global value
extern void* lbl_80551090;
extern void* lbl_805510E0;
extern void* lbl_80550FC0;
extern void* lbl_80550FA8;
extern char lbl_80541550[];                         // address-taken table (lis/addi)

// Virtual view: slot k is the word at byte offset 8 + 4k (two CodeWarrior vtable header words).
struct VT {
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    virtual void* k8();
};

// Pointer-to-member-function view used by the two ptmf thunks (this = first pointer argument).
struct PMDummy { void m(long, long); };
typedef void (PMDummy::*PM2)(long, long);

// 0x803C1B08: obj->k8() gives a pointer; its first word (or the global lbl_80551284 when null) goes to self+0xa8
extern "C" void fn_803C1B08(char* self, VT* obj) {
    void* p = obj->k8();
    unsigned long v;
    if (p == 0) v = lbl_80551284; else v = *(unsigned long*)p;
    fn_803A8FF4(self + 0xa8, v);
}

// 0x803C1B64: scalar deleting destructor: base destructor with del 0, then operator delete when del > 0
extern "C" void* fn_803C1B64(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) fn_804012E8(self, 0); } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803C1BCC: returns 1 when key equals one of the eight words at t, else 0
extern "C" long fn_803C1BCC(long* t, long key) {
    long i;
    for (i = 0; i < 8; i++) {
        if (key == t[0]) return 1;
        t++;
    }
    return 0;
}

// 0x803C1C78: tbl[*idx]
extern "C" void* fn_803C1C78(void** tbl, unsigned char* idx) {
    return tbl[*idx];
}

// 0x803C1C88: tbl[*idx] = v
extern "C" void fn_803C1C88(void** tbl, unsigned char* idx, void* v) {
    tbl[*idx] = v;
}

// 0x803C1C98: nine words set to v
extern "C" void fn_803C1C98(unsigned long* p, unsigned long v) {
    p[0] = v; p[1] = v; p[2] = v; p[3] = v; p[4] = v;
    p[5] = v; p[6] = v; p[7] = v; p[8] = v;
}

// 0x803C1CC0: tail call fn_803B6824(a, p[0], p[1]) with two signed halfwords
extern "C" void fn_803C1CC0(void* a, short* p) {
    fn_803B6824(a, p[0], p[1]);
}

// 0x803C1CD0 / 0x803C1CDC: address of the table lbl_80541550
extern "C" char* fn_803C1CD0() { return lbl_80541550; }
extern "C" char* fn_803C1CDC() { return lbl_80541550; }

// 0x803C1CE8: value of lbl_80551090
extern "C" void* fn_803C1CE8() { return lbl_80551090; }

// 0x803C1CF0 / 0x803C1D28: QueryInterface-style cast: self if id matches one of four class ids, else 0
extern "C" void* fn_803C1CF0(void* self, unsigned long id) {
    if (id == (unsigned long)lbl_80551090) return self;
    if (id == (unsigned long)lbl_805510E0) return self;
    if (id == (unsigned long)lbl_80550FC0) return self;
    if (id == (unsigned long)lbl_80550FA8) return self;
    return 0;
}

extern "C" void* fn_803C1D28(void* self, unsigned long id) {
    if (id == (unsigned long)lbl_80551090) return self;
    if (id == (unsigned long)lbl_805510E0) return self;
    if (id == (unsigned long)lbl_80550FC0) return self;
    if (id == (unsigned long)lbl_80550FA8) return self;
    return 0;
}

// 0x803C1D60: class-id getter
extern "C" long fn_803C1D60() { return 4; }

// 0x803C1D68 / 0x803C1DB4: self + sub-object offset selected by the index (0..3), else 0
extern "C" char* fn_803C1D68(char* self, unsigned long k) {
    switch (k) {
    case 0: return self + 0x54;
    case 1: return self + 0x70;
    case 2: return self + 0x8c;
    case 3: return self + 0xa8;
    }
    return 0;
}

extern "C" char* fn_803C1DB4(char* self, unsigned long k) {
    switch (k) {
    case 0: return self + 0x54;
    case 1: return self + 0x70;
    case 2: return self + 0x8c;
    case 3: return self + 0xa8;
    }
    return 0;
}

// 0x803C2A3C: scalar deleting destructor with the Magma delete hook
extern "C" void* fn_803C2A3C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803C2AA8: word 1 of self
extern "C" void* fn_803C2AA8(char* self) {
    return ((void**)self)[1];
}

// 0x803C2AB0: word 2 of self | 0x8 if ptmf at +0xc is set | 0x10 if ptmf at +0x18 is set
extern "C" unsigned long fn_803C2AB0(char* self) {
    unsigned long a = __ptmf_test(self + 0x18) ? 0x10 : 0;
    unsigned long b = __ptmf_test(self + 0xc) ? 0x8 : 0;
    return ((unsigned long*)self)[2] | (b | a);
}

// 0x803C2B1C: byte at +0x24
extern "C" unsigned char fn_803C2B1C(char* self) {
    return self[0x24];
}

// 0x803C2B24: (self->*ptmf stored at obj+0xc)(a, b)
// NONMATCHING: 99.6% the original calls fn_802A61B4 (virtual ptmf helper), this emits __ptmf_scall
extern "C" void fn_803C2B24(void* self, char* obj, long a, long b) {
    (((PMDummy*)self)->*(*(PM2*)(obj + 0xc)))(a, b);
}

// 0x803C2B58: (obj->*ptmf stored at self+0x18)(a, b)
extern "C" void fn_803C2B58(char* self, void* obj, long a, long b) {
    (((PMDummy*)obj)->*(*(PM2*)(self + 0x18)))(a, b);
}
