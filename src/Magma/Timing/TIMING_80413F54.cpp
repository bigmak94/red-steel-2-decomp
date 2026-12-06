// Magma timing record code (packet D0773, speed mode = default "magma" profile, no extra header).
// Record D: 0x0c word (result of 80413F54), 0x10 object (virtual calls), 0x14 word (80414420),
// 0x18 block pointer (copy target of the assign functions), 0x20 sub-record pointer (804147F8).
// Block B (0x18 of D): 0x08/0x10 words, 0x18 float, 0x1c/0x1e shorts (one word copied through the stack),
// 0x24..0x2a shorts, then the variant tails (0x2c/0x30 floats, 0x30..0x4d fields).
// Virtual slots: slot = (offset - 8) / 4 (two header words): v0 at 0x08, v5 at 0x1c, v7 at 0x24,
// v18 at 0x50, v19 at 0x54.

#define F(p, off, T) (*(T*)((char*)(p) + (off)))

struct VT {
    virtual long v0(void* a);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void* a);
    virtual void v6();
    virtual long v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18(void* a);
    virtual void v19(void* a);
};

union W2 { unsigned long l; short h[2]; };         // a word copied through the stack as two shorts

extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook (size, flags)

extern "C" {
void* fn_803EA0CC();                               // singleton dispatch (global registry)
long fn_803EA6CC(void* self, unsigned long arg);
void fn_804136BC(void* a, long v, void* b);
void fn_804138F0(void* self, void* obj, void* s);
void fn_80413808(void* d, void* b, void* s);
void fn_804139F8(void* d, void* r, void* s);
void* fn_803EBCD8(void* sg, long v);
void* fn_803A9394(void* p);
void fn_803A943C(void* a, void* b);
}

#define COPY_CORE(b, s)                                                    \
    F(b, 0x10, unsigned long) = F(s, 0x10, unsigned long);                 \
    F(b, 0x8, unsigned long) = F(s, 0x8, unsigned long);                   \
    F(b, 0x18, float) = F(s, 0x18, float);                                 \
    { W2 u; u.l = F(s, 0x1c, unsigned long); F(b, 0x1c, short) = u.h[0];   \
      F(b, 0x1e, short) = u.h[1]; }

// 0x80413F54 / 0x80413FC8 / 0x8041403C: a = this record, b = source; a->0x0c = dispatch result
extern "C" void fn_80413F54(void* a, void* b) {
    long v = ((VT*)F(b, 0x14, void*))->v0(b);
    void* sg = fn_803EA0CC();
    long r = fn_803EA6CC(sg, v);
    F(a, 0xc, long) = r;
    fn_804136BC(a, r, b);
}
extern "C" void fn_80413FC8(void* a, void* b) {
    long v = ((VT*)F(b, 0x14, void*))->v0(b);
    void* sg = fn_803EA0CC();
    long r = fn_803EA6CC(sg, v);
    F(a, 0xc, long) = r;
    fn_804136BC(a, r, b);
}
extern "C" void fn_8041403C(void* a, void* b) {
    long v = ((VT*)F(b, 0x14, void*))->v0(b);
    void* sg = fn_803EA0CC();
    long r = fn_803EA6CC(sg, v);
    F(a, 0xc, long) = r;
    fn_804136BC(a, r, b);
}

// 0x804140B0 / 0x804140C4 / 0x804140D8 / 0x804140F8 / 0x8041410C: tail call of v7 on the object at 0x10
extern "C" long fn_804140B0(void* self) { return ((VT*)F(self, 0x10, void*))->v7(); }
extern "C" long fn_804140C4(void* self) { return ((VT*)F(self, 0x10, void*))->v7(); }
extern "C" long fn_804140D8(void* self) { return ((VT*)F(self, 0x10, void*))->v7(); }

// 0x804140EC: tail call of fn_804138F0(self, self->0x10, s)
extern "C" void fn_804140EC(void* self, void* s) { fn_804138F0(self, F(self, 0x10, void*), s); }

extern "C" long fn_804140F8(void* self) { return ((VT*)F(self, 0x10, void*))->v7(); }
extern "C" long fn_8041410C(void* self) { return ((VT*)F(self, 0x10, void*))->v7(); }

// 0x80414120: v7 on the object at 0x10; if s->0x2c, self->0x20 = that object + 0x24 and (s + 0x24)->v5(self)
extern "C" void fn_80414120(void* d, void* s) {
    VT* p = (VT*)F(d, 0x10, void*);
    p->v7();
    if (F(s, 0x2c, long)) {
        F(d, 0x20, void*) = (char*)p + 0x24;
        ((VT*)((char*)s + 0x24))->v5(d);
    }
}

// 0x804141A0 / 0x80414220 / 0x804142A0 / 0x80414320 / 0x804143A0: same as 0x80414120 with the test on (s + 0x24)->0x8
extern "C" void fn_804141A0(void* d, void* s) {
    VT* p = (VT*)F(d, 0x10, void*);
    p->v7();
    VT* sub = (VT*)((char*)s + 0x24);
    if (F(sub, 0x8, long)) {
        F(d, 0x20, void*) = (char*)p + 0x24;
        sub->v5(d);
    }
}
extern "C" void fn_80414220(void* d, void* s) {
    VT* p = (VT*)F(d, 0x10, void*);
    p->v7();
    VT* sub = (VT*)((char*)s + 0x24);
    if (F(sub, 0x8, long)) {
        F(d, 0x20, void*) = (char*)p + 0x24;
        sub->v5(d);
    }
}
extern "C" void fn_804142A0(void* d, void* s) {
    VT* p = (VT*)F(d, 0x10, void*);
    p->v7();
    VT* sub = (VT*)((char*)s + 0x24);
    if (F(sub, 0x8, long)) {
        F(d, 0x20, void*) = (char*)p + 0x24;
        sub->v5(d);
    }
}
extern "C" void fn_80414320(void* d, void* s) {
    VT* p = (VT*)F(d, 0x10, void*);
    p->v7();
    VT* sub = (VT*)((char*)s + 0x24);
    if (F(sub, 0x8, long)) {
        F(d, 0x20, void*) = (char*)p + 0x24;
        sub->v5(d);
    }
}
extern "C" void fn_804143A0(void* d, void* s) {
    VT* p = (VT*)F(d, 0x10, void*);
    p->v7();
    VT* sub = (VT*)((char*)s + 0x24);
    if (F(sub, 0x8, long)) {
        F(d, 0x20, void*) = (char*)p + 0x24;
        sub->v5(d);
    }
}

// 0x80414420: v0 of (d->0x0c)->0x14 with s, then fn_803EBCD8(singleton, value) stored to d->0x14, then fn_804139F8
extern "C" void fn_80414420(void* d, void* s) {
    long v = ((VT*)F(F(d, 0xc, void*), 0x14, void*))->v0(s);
    void* sg = fn_803EA0CC();
    void* r = fn_803EBCD8(sg, v);
    F(d, 0x14, void*) = r;
    fn_804139F8(d, r, s);
}

// 0x80414498: block copy of 0x10 and 0x8 words
extern "C" void fn_80414498(void* d, void* s) {
    void* b = F(d, 0x18, void*);
    F(b, 0x10, unsigned long) = F(s, 0x10, unsigned long);
    F(b, 0x8, unsigned long) = F(s, 0x8, unsigned long);
}

// 0x804144B0: core block copy (words, float, shorts)
extern "C" void fn_804144B0(void* d, void* s) {
    void* b = F(d, 0x18, void*);
    COPY_CORE(b, s)
}

// 0x804144F0: core copy, then s->v18(z) and b->v19(z) with z = {0, 0}
extern "C" void fn_804144F0(void* d, void* s) {
    void* b = F(d, 0x18, void*);
    short z[2];
    COPY_CORE(b, s)
    z[0] = 0;
    z[1] = 0;
    ((VT*)s)->v18(z);
    ((VT*)b)->v19(z);
}

// 0x80414584: core copy, v18/v19 as 0x804144F0, then floats 0x2c and 0x30
extern "C" void fn_80414584(void* d, void* s) {
    void* b = F(d, 0x18, void*);
    short z[2];
    COPY_CORE(b, s)
    z[0] = 0;
    z[1] = 0;
    ((VT*)s)->v18(z);
    ((VT*)b)->v19(z);
    F(b, 0x2c, float) = F(s, 0x2c, float);
    F(b, 0x30, float) = F(s, 0x30, float);
}

// 0x80414634: core copy plus shorts 0x24..0x2a
extern "C" void fn_80414634(void* d, void* s) {
    void* b = F(d, 0x18, void*);
    COPY_CORE(b, s)
    F(b, 0x24, short) = F(s, 0x24, short);
    F(b, 0x26, short) = F(s, 0x26, short);
    F(b, 0x28, short) = F(s, 0x28, short);
    F(b, 0x2a, short) = F(s, 0x2a, short);
}

// 0x80414694: core copy, shorts 0x24..0x2a, float 0x30, short 0x34, float 0x40, shorts 0x3e/0x3c, word 0x44, signed bytes 0x48/0x49
extern "C" void fn_80414694(void* d, void* s) {
    void* b = F(d, 0x18, void*);
    COPY_CORE(b, s)
    F(b, 0x24, short) = F(s, 0x24, short);
    F(b, 0x26, short) = F(s, 0x26, short);
    F(b, 0x28, short) = F(s, 0x28, short);
    F(b, 0x2a, short) = F(s, 0x2a, short);
    F(b, 0x30, float) = F(s, 0x30, float);
    F(b, 0x34, short) = F(s, 0x34, short);
    F(b, 0x40, float) = F(s, 0x40, float);
    F(b, 0x3e, short) = F(s, 0x3e, short);
    F(b, 0x3c, short) = F(s, 0x3c, short);
    F(b, 0x44, unsigned long) = F(s, 0x44, unsigned long);
    { int t = F(s, 0x48, signed char); F(b, 0x48, signed char) = t; }
    { int t = F(s, 0x49, signed char); F(b, 0x49, signed char) = t; }
}

// 0x8041473C: tail call of fn_80413808(d, d->0x18, s)
extern "C" void fn_8041473C(void* d, void* s) { fn_80413808(d, F(d, 0x18, void*), s); }

// 0x80414748: core copy, shorts 0x24..0x2a, word 0x34, unsigned byte 0x30, words 0x38..0x48, signed bytes 0x4c/0x4d
extern "C" void fn_80414748(void* d, void* s) {
    void* b = F(d, 0x18, void*);
    COPY_CORE(b, s)
    F(b, 0x24, short) = F(s, 0x24, short);
    F(b, 0x26, short) = F(s, 0x26, short);
    F(b, 0x28, short) = F(s, 0x28, short);
    F(b, 0x2a, short) = F(s, 0x2a, short);
    F(b, 0x34, unsigned long) = F(s, 0x34, unsigned long);
    F(b, 0x30, unsigned char) = F(s, 0x30, unsigned char);
    F(b, 0x38, unsigned long) = F(s, 0x38, unsigned long);
    F(b, 0x3c, unsigned long) = F(s, 0x3c, unsigned long);
    F(b, 0x40, unsigned long) = F(s, 0x40, unsigned long);
    F(b, 0x44, unsigned long) = F(s, 0x44, unsigned long);
    F(b, 0x48, unsigned long) = F(s, 0x48, unsigned long);
    { int t = F(s, 0x4c, signed char); F(b, 0x4c, signed char) = t; }
    { int t = F(s, 0x4d, signed char); F(b, 0x4d, signed char) = t; }
}

// bit fields of the byte at 0x18 of the sub-record (MSB first: 0x80, 0x40, 0x20)
struct BitsAt18 {
    char pad[0x18];
    unsigned char f80 : 1;
    unsigned char f40 : 1;
    unsigned char f20 : 1;
    unsigned char rest : 5;
};

// 0x804147F8: if s->0x8 == d->0x8: copy into the sub-record d->0x20 (words 0x4/0x8/0xc, old d->0x4 into 0x8, the
// pointer at 0x14 via the hook or fn_803A943C, the three flag bits at 0x18); else forward to d->0x20->v7
extern "C" void fn_804147F8(void* d, void* s) {
    if (F(s, 0x8, unsigned long) == F(d, 0x8, unsigned long)) {
        unsigned long old4 = F(d, 0x4, unsigned long);
        void* x = F(d, 0x20, void*);
        F(x, 0x4, unsigned long) = F(s, 0x4, unsigned long);
        F(x, 0x8, unsigned long) = old4;
        F(x, 0xc, unsigned long) = F(s, 0xc, unsigned long);
        if (F(s, 0x14, void*)) {
            if (!F(x, 0x14, void*)) {
                void* p = lbl_8054DA18(12, 0);
                if (p) p = fn_803A9394(p);
                F(x, 0x14, void*) = p;
            }
            fn_803A943C(F(x, 0x14, void*), F(s, 0x14, void*));
        } else {
            void* p = F(x, 0x14, void*);
            if (p) {
                if (p) ((VT*)p)->v0((void*)1);
                F(x, 0x14, void*) = 0;
            }
        }
        ((BitsAt18*)x)->f80 = ((BitsAt18*)s)->f80;
        ((BitsAt18*)x)->f40 = ((BitsAt18*)s)->f40;
        ((BitsAt18*)x)->f20 = ((BitsAt18*)s)->f20;
    } else {
        ((VT*)F(d, 0x20, void*))->v7();
    }
}
