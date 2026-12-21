// Magma widget functions 0x803DC0F0-0x803DCE84 (packet D0692, speed mode = default "magma" profile).
// The target saves 5+ registers with _savegpr (lmw off), like ACTION_8039FF94.cpp; remove the pragma if the profile changes.
#pragma use_lmw_stmw off

extern char lbl_8053F380[];                        // pool object (flag byte at +8)
extern char lbl_805443B0[];                        // class descriptor (address only)
extern char lbl_8053F428[];                        // pool object (flag byte at +8)
extern char lbl_80540388[];                        // pool object (flag byte at +8)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_804972C8[], lbl_80499020[], lbl_80497400[];   // vtables
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook (size, flags)
extern void* lbl_8054EEA0;                         // fallback pointer cell (address used)
extern const long lbl_80551190;                    // long value passed to a virtual call (const: its load is hoisted out of the loop)

struct Cls;
extern "C" {
long fn_803A00FC(void* self, long id, void* ev);
long fn_803D7C98(void* self, unsigned char* b);
void fn_803D93F0(void* self, void* src);
void* fn_803D3C58(void* x, unsigned char* b);
void* fn_80400B98(void* pool);
void fn_802A5A10(void* p);
void* fn_803B7A84(void* c, void* key);
void fn_803B7A80(void* c, void* key, unsigned long v);
void fn_803B7F80(void* c, void* key, void* val);
void fn_803B7EB8(void* it, void* c);
void fn_803B7E7C(void* out, void* it);
long fn_803B7E8C(void* it);
void fn_803B7E74(void* it);
void* fn_803B7E68(void* it);
void fn_803B7F04(void* c);
Cls* fn_803C9F28(void* obj, void* key);
}

// Virtual slot = (offset - 8) / 4; the padding classes only reserve vtable slots.
struct Pad8 { virtual void pa0(); virtual void pa1(); virtual void pa2(); virtual void pa3();
              virtual void pa4(); virtual void pa5(); virtual void pa6(); virtual void pa7(); };
struct Pad16 : Pad8 { virtual void pb0(); virtual void pb1(); virtual void pb2(); virtual void pb3();
                      virtual void pb4(); virtual void pb5(); virtual void pb6(); virtual void pb7(); };
struct Pad24 : Pad16 { virtual void pc0(); virtual void pc1(); virtual void pc2(); virtual void pc3();
                       virtual void pc4(); virtual void pc5(); virtual void pc6(); virtual void pc7(); };
struct Pad28 : Pad24 { virtual void pd0(); virtual void pd1(); virtual void pd2(); virtual void pd3(); };
struct Pad32 : Pad28 { virtual void pe0(); virtual void pe1(); virtual void pe2(); virtual void pe3(); };

struct Widget;
struct Arg2 { unsigned long w0; unsigned long w4; unsigned char b8; unsigned long wc; };

// object at Widget::o14 (the owner/child of a widget): slots 33-35 event forwarders, 37 changed, 39 query
struct Child : Pad32 {
    virtual long v32(Widget* w, Arg2* a, void* b);        // 0x88 (unused)
    virtual long v33(Widget* w, Arg2* a, void* b);        // 0x8c
    virtual long v34(Widget* w, Arg2* a, void* b);        // 0x90
    virtual long v35(Widget* w, Arg2* a, void* b);        // 0x94
    virtual void v36();                                    // 0x98
    virtual void v37(Widget* w);                           // 0x9c
    virtual void v38();                                    // 0xa0
    virtual long v39(unsigned char* b, Widget* w);         // 0xa4
};
// sub-widget in the vector at Widget::vec30: slots 28-30 event handlers (parent, event)
struct Kid : Pad28 {
    virtual long v28(Widget* parent, Arg2* a);             // 0x78
    virtual long v29(Widget* parent, Arg2* a);             // 0x7c
    virtual long v30(Widget* parent, Arg2* a);             // 0x80
};
// target of the 0x7c/0x80 byte queries (fn_803DCBA8 / fn_803DCBE0)
struct Queried : Pad28 {
    virtual long v28();
    virtual long v29(unsigned char* b);                    // 0x7c
    virtual long v30(unsigned char* b);                    // 0x80
};
// object queried for a byte flag at slot 17 (0x4c) in fn_803DCE2C
struct ByteQ : Pad16 { virtual void pf0(); virtual unsigned char v17(); };
struct Cls { virtual void v0(); virtual unsigned long v1(long a); };   // result of fn_803C9F28: slot 1 (0xc)

struct VecP { Kid** begin; unsigned long count; };

struct Widget : Pad8 {
    virtual void* v8();                                    // 0x28: owner
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual unsigned long v17();                           // 0x4c: query
    char p4[0x10];
    Child* o14;                // 0x14: child object (vtable)
    char p18[0x15];
    unsigned char b2d;         // 0x2d
    char p2e[2];
    VecP* vec30;               // 0x30: pointer to {begin, count}
    char p34[8];
    unsigned char b3c;         // 0x3c
    unsigned char b3d;         // 0x3d
    unsigned char b3e;         // 0x3e
    unsigned char b3f;         // 0x3f
    unsigned char f40 : 1;     // 0x40 bit 0x80
    unsigned char r40 : 7;
};

// event record built on the stack: 0x34 bytes at sp+0x38
struct Ev {
    unsigned long w0;          // 0x00
    unsigned long w4;          // 0x04
    unsigned short h8;         // 0x08
    unsigned short h10;        // 0x0a
    unsigned char b12;         // 0x0c
    unsigned long w16;         // 0x10
    long w20;                  // 0x14
    unsigned long w24[7];      // 0x18..0x33
};

struct RIt { Kid** e; Kid** c; };
// end() of the reverse range: iterator copy with an uninitialised element pointer (the original copies it)
static inline RIt REnd(VecP* v) { RIt bg; bg.c = v->begin; return bg; }
struct RefB { void* vptr; unsigned long w4; unsigned char b8; };
struct RefW { void* vptr; unsigned long w4; unsigned long w8; };

// index 0..7 (0xff = invalid, maps to 8) of an encoded key: key = idx * 5 + rem, rem = key % 5
static inline unsigned char DecIdx(unsigned long x) { return (unsigned char)(x >= 0x28 ? 0xff : x / 5); }
static inline unsigned long EncKey(unsigned char idx, unsigned long rem) { if (idx == 0xff) idx = 8; return idx * 5 + rem; }

// 0x803DC0F0: child dispatch with event 8 (loop slot 0x78, final slot 0x8C)
// NONMATCHING: 97.1% stack slots of the dead iterator copies (the original keeps one more copy of the begin iterator)
extern "C" long fn_803DC0F0(Widget* self, Arg2* a2, void* a3) {
    Ev ev;
    ev.w0 = 0;
    ev.w4 = 0;
    ev.h8 = 0;
    ev.h10 = 0;
    ev.b12 = 0xff;
    ev.w16 = 0;
    ev.w20 = -1;
    ev.w24[0] = 0; ev.w24[1] = 0; ev.w24[2] = 0; ev.w24[3] = 0;
    ev.w24[4] = 0; ev.w24[5] = 0; ev.w24[6] = 0;
    ev.w4 = a2->w0;
    *(unsigned long*)&ev.h8 = a2->w4;
    ev.b12 = a2->b8;
    ev.w16 = a2->wc;
    long hit = 0;
    if (!fn_803A00FC(self, 8, &ev)) {
        if (self->vec30) {
            RIt a;
            a.c = self->vec30->begin + self->vec30->count;
            RIt x = a;
            RIt it = a;
            while (it.c != REnd(self->vec30).c) {
                it.e = it.c - 1;
                Kid* p = *it.e;
                hit = 0;
                if (((unsigned char*)p)[0xc]) {
                    if (p->v28(self, a2)) hit = 1;
                }
                if (hit) break;
                it.c = it.c - 1;
            }
        }
    }
    hit = 0;
    if ((((unsigned char*)self->o14)[0x10] >> 7) & 1) {
        unsigned char t = a2->b8;
        if (fn_803D7C98(self, &t)) hit = 1;
    }
    if (hit) return self->o14->v33(self, a2, a3);
    return 0;
}

// 0x803DC2CC: child dispatch with event 9 (loop slot 0x7C, final slot 0x90)
// NONMATCHING: 97.1% stack slots of the dead iterator copies (the original keeps one more copy of the begin iterator)
extern "C" long fn_803DC2CC(Widget* self, Arg2* a2, void* a3) {
    Ev ev;
    ev.w0 = 0;
    ev.w4 = 0;
    ev.h8 = 0;
    ev.h10 = 0;
    ev.b12 = 0xff;
    ev.w16 = 0;
    ev.w20 = -1;
    ev.w24[0] = 0; ev.w24[1] = 0; ev.w24[2] = 0; ev.w24[3] = 0;
    ev.w24[4] = 0; ev.w24[5] = 0; ev.w24[6] = 0;
    ev.w4 = a2->w0;
    *(unsigned long*)&ev.h8 = a2->w4;
    ev.b12 = a2->b8;
    ev.w16 = a2->wc;
    long hit = 0;
    if (!fn_803A00FC(self, 9, &ev)) {
        if (self->vec30) {
            RIt a;
            a.c = self->vec30->begin + self->vec30->count;
            RIt x = a;
            RIt it = a;
            while (it.c != REnd(self->vec30).c) {
                it.e = it.c - 1;
                Kid* p = *it.e;
                hit = 0;
                if (((unsigned char*)p)[0xc]) {
                    if (p->v29(self, a2)) hit = 1;
                }
                if (hit) break;
                it.c = it.c - 1;
            }
        }
    }
    hit = 0;
    if ((((unsigned char*)self->o14)[0x10] >> 7) & 1) {
        unsigned char t = a2->b8;
        if (fn_803D7C98(self, &t)) hit = 1;
    }
    if (hit) return self->o14->v34(self, a2, a3);
    return 0;
}

// 0x803DC4A8: child dispatch with event 10 (loop slot 0x80, final slot 0x94)
// NONMATCHING: 97.1% stack slots of the dead iterator copies (the original keeps one more copy of the begin iterator)
extern "C" long fn_803DC4A8(Widget* self, Arg2* a2, void* a3) {
    Ev ev;
    ev.w0 = 0;
    ev.w4 = 0;
    ev.h8 = 0;
    ev.h10 = 0;
    ev.b12 = 0xff;
    ev.w16 = 0;
    ev.w20 = -1;
    ev.w24[0] = 0; ev.w24[1] = 0; ev.w24[2] = 0; ev.w24[3] = 0;
    ev.w24[4] = 0; ev.w24[5] = 0; ev.w24[6] = 0;
    ev.w4 = a2->w0;
    *(unsigned long*)&ev.h8 = a2->w4;
    ev.b12 = a2->b8;
    ev.w16 = a2->wc;
    long hit = 0;
    if (!fn_803A00FC(self, 10, &ev)) {
        if (self->vec30) {
            RIt a;
            a.c = self->vec30->begin + self->vec30->count;
            RIt x = a;
            RIt it = a;
            while (it.c != REnd(self->vec30).c) {
                it.e = it.c - 1;
                Kid* p = *it.e;
                hit = 0;
                if (((unsigned char*)p)[0xc]) {
                    if (p->v30(self, a2)) hit = 1;
                }
                if (hit) break;
                it.c = it.c - 1;
            }
        }
    }
    hit = 0;
    if ((((unsigned char*)self->o14)[0x10] >> 7) & 1) {
        unsigned char t = a2->b8;
        if (fn_803D7C98(self, &t)) hit = 1;
    }
    if (hit) return self->o14->v35(self, a2, a3);
    return 0;
}

extern "C" unsigned long fn_803DC734(Widget* a);
extern "C" void fn_803DC740(Widget* self, unsigned char* p);

// 0x803DC684: copy the flag bytes of a2 into self, then sync flag 0x80 of self->b40 with a2's virtual query
// NONMATCHING: 97.6% extra clrlwi before the rlwimi that stores the flag bit; logic verified
extern "C" void fn_803DC684(Widget* self, Widget* a2) {
    fn_803D93F0(self, a2);
    unsigned char t = (unsigned char)(fn_803DC734(a2) >> 24);
    fn_803DC740(self, &t);
    self->b3d = a2->b3d;
    self->b3e = a2->b3e;
    self->b3f = a2->b3f;
    unsigned long v = a2->v17();
    if (self->f40 != v) {
        self->f40 = v;
        self->o14->v37(self);
    }
}

// 0x803DC734: return a->b3c << 24
extern "C" unsigned long fn_803DC734(Widget* a) {
    return a->b3c << 24;
}

// 0x803DC740: self->b3c = *p
extern "C" void fn_803DC740(Widget* self, unsigned char* p) {
    self->b3c = *p;
}

// 0x803DC74C: index table entry (0xff -> 8, stride 5) passed to a container lookup
extern "C" void* fn_803DC74C(Widget* self, unsigned char* idxp, char* base) {
    unsigned char idx = *idxp;
    unsigned long key = EncKey(idx, (unsigned long)base);
    return fn_803B7A84(self->p34, &key);
}

// 0x803DC798: same index as fn_803DC74C, plus a stored value
extern "C" void fn_803DC798(Widget* self, unsigned char* idxp, char* base, unsigned long* valp) {
    unsigned long key;
    unsigned long v = *valp;
    unsigned char idx = *idxp;
    key = EncKey(idx, (unsigned long)base);
    fn_803B7F80(self->p34, &key, &v);
}

// 0x803DC7F0: walk the list at self+0x38 (encoded index values), insert (key -> value) pairs into self+0x34
extern "C" long fn_803DC7F0(Widget* self) {
    void* obj = self->v8();
    unsigned long it[2];
    fn_803B7EB8(&it, self->p34 + 4);
    while (!fn_803B7E8C(&it)) {
        void* v;
        fn_803B7E7C(&v, &it);
        unsigned long r29 = 0;
        if (v) {
            void* tmp = v;
            Cls* o = fn_803C9F28(obj, &tmp);
            r29 = o ? o->v1(lbl_80551190) : 0;
        }
        unsigned long rem = *(unsigned long*)fn_803B7E68(&it) % 5;
        unsigned char idx = DecIdx(*(unsigned long*)fn_803B7E68(&it));
        unsigned long key = EncKey(idx, rem);
        fn_803B7A80(self->p34, &key, r29);
        fn_803B7E74(&it);
    }
    fn_803B7F04(self->p34);
    return 1;
}

// 0x803DC940: test bit idx of flags (idx 0xff: test the whole byte)
extern "C" long fn_803DC940(void* self, unsigned char* flags, unsigned char* idxp) {
    unsigned char i = *idxp;
    if (i == 0xff) return (*flags) != 0;
    return (*flags & (1 << i)) != 0;
}

static inline bool TestBit(unsigned char f, unsigned char idx) { return (f & (1 << idx)) != 0; }

// 0x803DC980: set bit idx (or the byte as a bool, 8 = on) and notify the child object
// The volatile read reproduces the original's separate (non-CSE'd) loads of *flags.
extern "C" void fn_803DC980(Widget* self, unsigned char* flags, unsigned char* idxp, unsigned long v) {
    unsigned char i = *idxp;
    if (i == 0xff) {
        if (v == ((*flags) == 8)) return;
        *flags = (unsigned char)(v ? 8 : 0);
        self->o14->v37(self);
        return;
    }
    if (v == TestBit(*(volatile unsigned char*)flags, i)) return;
    if (v) *flags |= (1 << i);
    else *flags &= ~(1 << i);
    self->o14->v37(self);
}

// 0x803DCA44: returns whether a2's key matches self and the child accepts it (chain of flag variables)
extern "C" long fn_803DCA44(Widget* self, unsigned char* a2) {
    long res = 0, hasChild = 0, flagSet = 0, queried = 0;
    unsigned char b = a2[0];
    long c = 1;
    unsigned char c3c = self->b3c;
    if (c3c != 0xff && c3c != b) c = 0;
    if (c) {
        if (self->v17()) queried = 1;
    }
    if (queried != 0) {
        if (self->b2d & 1) flagSet = 1;
    }
    if (flagSet != 0) {
        if (self->o14) hasChild = 1;
    }
    if (hasChild != 0) {
        unsigned char t = a2[0];
        if (self->o14->v39(&t, self)) res = 1;
    }
    return res;
}

// 0x803DCB40: out = (fn_803D3C58(self->vf28(), &b) == self)
extern "C" long fn_803DCB40(Widget* self, unsigned char* b, void* a3, void* a4, bool* out) {
    unsigned char t = *b;
    void* x = self->v8();
    void* y = fn_803D3C58(x, &t);
    *out = (y == self);
    return 1;
}

// 0x803DCBA8: self->vf7C(&b)
extern "C" long fn_803DCBA8(Queried* self, unsigned char* b) {
    unsigned char t = *b;
    return self->v29(&t);
}

// 0x803DCBE0: self->vf80(&b)
extern "C" long fn_803DCBE0(Queried* self, unsigned char* b) {
    unsigned char t = *b;
    return self->v30(&t);
}

// 0x803DCC18: scalar deleting helper (delete when del > 0)
extern "C" void* fn_803DCC18(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803DCC5C: class descriptor address
extern "C" void* fn_803DCC5C() {
    return lbl_805443B0;
}

// 0x803DCC68: class descriptor address
extern "C" void* fn_803DCC68() {
    return lbl_805443B0;
}

// 0x803DCC74: create a ref-counted object holding self->b3c of a2 and store it in *out
extern "C" void fn_803DCC74(void** out, Widget* a2) {
    RefB* p;
    if (((unsigned char*)lbl_8053F380)[8]) p = (RefB*)fn_80400B98(lbl_8053F380);
    else p = (RefB*)lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned char b = a2->b3c;
        p->vptr = lbl_80497488;
        p->w4 = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_804972C8;
        p->b8 = b;
    }
    *out = p;
    if (p) p->w4 = p->w4 + 1;
}

// 0x803DCD2C: create a ref-counted object from obj->vf28() word and a key into self+0x34
extern "C" void fn_803DCD2C(void** out, Widget* self, Widget* obj) {
    void* q = obj->v8();
    if (!q) q = &lbl_8054EEA0;
    unsigned long w = *(unsigned long*)q;
    RefW* p;
    if (((unsigned char*)lbl_80540388)[8]) p = (RefW*)fn_80400B98(lbl_80540388);
    else p = (RefW*)lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned long k = w;
        void* r = fn_803B7A84((char*)self + 0x34, &k);
        p->vptr = lbl_80497488;
        p->w4 = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80499020;
        p->w8 = (unsigned long)r;
    }
    *out = p;
    if (p) p->w4 = p->w4 + 1;
}

// 0x803DCE2C: create a ref-counted object whose byte is obj->vf4C() and store it in *out
extern "C" void fn_803DCE2C(void** out, ByteQ* obj) {
    RefB* p;
    if (((unsigned char*)lbl_8053F428)[8]) p = (RefB*)fn_80400B98(lbl_8053F428);
    else p = (RefB*)lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned char b = obj->v17();
        p->vptr = lbl_80497488;
        p->w4 = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497400;
        p->b8 = b;
    }
    *out = p;
    if (p) p->w4 = p->w4 + 1;
}
