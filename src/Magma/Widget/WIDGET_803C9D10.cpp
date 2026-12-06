// Magma widget container TU at 0x803C9D10 (packet D0665): child list search/notify, flag bit,
// rect accessors, a deleting destructor shape, and four record factories (12/16-byte records with a
// vtable chain and a reference count). Speed mode = the default "magma" profile (no extra header).

// Widget object: virtual slot k lives at 0x08 + 4k (slots 0..9 used here).
struct Obj {
    virtual void* v0();                            // 0x08
    virtual void* v1(unsigned long a);             // 0x0C
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual Obj* v8();                             // 0x28
    virtual void v9(Obj* a);                       // 0x2C
    char p4[4];                                    // 0x04
    unsigned long id;                              // 0x08
    char p0c[0x0C];                                // 0x0C..0x17
    unsigned short u18;                            // 0x18
    short rect[4];                                 // 0x1A..0x21
    char p22[2];                                   // 0x22..0x23
    Obj** items;                                   // 0x24
    long count;                                    // 0x28
    long f2c;                                      // 0x2C
    unsigned long f30;                             // 0x30
    char sub34[0x0C];                              // 0x34..0x3F
    struct { unsigned char top : 1; unsigned char rest : 7; } fl;   // 0x40: top bit (0x80) = flag
    char p41[0x0F];                                // 0x41..0x4F
    void* f50;                                     // 0x50
};

struct Key { unsigned long a; };

typedef void* (*AllocHook)(unsigned long, unsigned long);
extern AllocHook lbl_8054DA18;                     // allocation hook (called through a pointer)
extern void (*lbl_8054DA1C)(void*);                // delete hook
extern unsigned long lbl_80550FE0;                 // class id used by fn_803CA184
extern unsigned char lbl_8053F444[], lbl_805424F0[], lbl_8053F428[];   // singletons, flag byte at +8
extern char lbl_805426E8[];                        // static object returned by fn_803CA29C / fn_803CA2A8
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497434[], lbl_8049A758[], lbl_80497400[];   // vtables

extern "C" {
void fn_803A0C58(void* vec, Obj** it, unsigned char* out);
void fn_80402514(void* sub, void* item, long n);
void fn_803AE0CC(void* p);
void fn_803CAC54(void* p, long n);
void fn_803D93E0(Obj* item, long n);
long fn_803D9310(Obj* item, Key* key);
void fn_804044E4(Key* key);
void fn_803C9A00(Obj* src, short* rect, long n);
void* fn_80400B98(void* singleton);
void fn_803A283C(void* items, long n);
void fn_802A5A10(void* p);
}

// 0x803C9D10: remove-or-notify of a child (found = child's id matches; otherwise the child's v9 gets this)
// NONMATCHING: 97.1% the original puts `li r4,0` after the null test (the compiler hoists it here)
extern "C" void fn_803C9D10(Obj* self, Obj* x) {
    Obj* p = x->v8();
    long found = 0;
    if (p) {
        found = 0;
        if (p != self) {
            if (p->id == self->f30) found = 1;
        }
    }
    if (!found) x->v9(self);
}

// 0x803C9DA0: find x in the child list; if present, detach it (fn_803A0C58), notify, return 1
extern "C" void fn_803C9E5C(Obj* self, Obj* x);
extern "C" long fn_803C9DA0(Obj* self, Obj* x) {
    Obj** p = self->items;
    Obj** end = p + self->count;
    while (p != end && *p != x) p++;
    if (p != end) {
        unsigned char done = 0;
        fn_803A0C58(&self->items, p, &done);
        fn_80402514(self->sub34, x->v0(), 1);
        fn_803C9E5C(self, x);
        return 1;
    }
    return 0;
}

// 0x803C9E5C: like fn_803C9D10 but the child's v9 gets 0
extern "C" void fn_803C9E5C(Obj* self, Obj* x) {
    Obj* p = x->v8();
    long found = 0;
    if (p != self) {
        if (p->id == self->f30) found = 1;
    }
    if (!found) x->v9(0);
}

// 0x803C9EE4: index of key in the item array, -1 if absent
// NONMATCHING: 97.5% register assignment of the loop (items and byte offset swapped)
extern "C" long fn_803C9EE4(Obj* self, Obj* key) {
    long n = self->count;
    for (long i = 0; i < n; i++) {
        if (self->items[i] == key) return i;
    }
    return -1;
}

// 0x803C9F28: first item whose id equals key->a, or 0
// NONMATCHING: 93.3% one extra instruction in the loop (candidate: a different loop shape)
extern "C" Obj* fn_803C9F28(Obj* self, Key* key) {
    Obj** end = self->items + self->count;
    Obj** p = self->items;
    for (; p != end; p++) {
        Obj* q = *p;
        if (q->id == key->a) return q;
    }
    return 0;
}

// 0x803C9F64: first item whose id equals a Key built by fn_804044E4, or 0
// NONMATCHING: 94.8% loop register assignment and an extra instruction
extern "C" Obj* fn_803C9F64(Obj* self) {
    Key k;
    fn_804044E4(&k);
    Obj** end = self->items + self->count;
    Obj** p = self->items;
    unsigned long id = k.a;
    for (; p != end; p++) {
        if ((*p)->id == id) return *p;
    }
    return 0;
}

// 0x803C9FD0: first item for which fn_803D9310(item, key) is nonzero (returns that value), else 0
extern "C" long fn_803C9FD0(Obj* self) {
    Key k;
    fn_804044E4(&k);
    for (Obj** p = self->items; p != self->items + self->count; p++) {
        Key t = k;
        long r = fn_803D9310(*p, &t);
        if (r) return r;
    }
    return 0;
}

// 0x803CA050: if 0 < n and n > self->f2c (unsigned), forward to fn_803A283C(&items, n)
extern "C" void fn_803CA050(Obj* self, long n) {
    if (n <= 0) return;
    if ((unsigned long)n <= (unsigned long)self->f2c) return;
    fn_803A283C(&self->items, n);
}

// 0x803CA070: 1 if all four rect shorts are zero
extern "C" long fn_803CA070(Obj* self) {
    long r = 0;
    if (self->rect[0] == 0 && self->rect[1] == 0 && self->rect[2] == 0 && self->rect[3] == 0) r = 1;
    return r;
}

// 0x803CA0B0: copy the rect out
extern "C" void fn_803CA0B0(Obj* self, short* out) {
    out[0] = self->rect[0];
    out[1] = self->rect[1];
    out[2] = self->rect[2];
    out[3] = self->rect[3];
}

// 0x803CA0D4: address of the rect
extern "C" short* fn_803CA0D4(Obj* self) {
    return self->rect;
}

// 0x803CA0DC: store the rect
extern "C" void fn_803CA0DC(Obj* self, short* in) {
    self->rect[0] = in[0];
    self->rect[1] = in[1];
    self->rect[2] = in[2];
    self->rect[3] = in[3];
}

// 0x803CA100: set the flag bit; if the second argument is nonzero, pass the bit to every item
// NONMATCHING: 85.3% the original has a size-mode prologue (_savegpr_27, 5 saved registers) and a different
// register set; core/wii flag headers scored lower on the rest of this file, so only this function is off
extern "C" void fn_803CA100(Obj* self, long bit, long recurse) {
    self->fl.top = bit;
    if (recurse) {
        long n = self->count;
        for (long i = 0; i < n; i++) {
            fn_803D93E0(self->items[i], bit);
        }
    }
}

// 0x803CA178: the flag bit
extern "C" unsigned long fn_803CA178(Obj* self) {
    return self->fl.top;
}

// 0x803CA184: store the short, call the virtual getter (slot 8), then v1 on its result
extern "C" void fn_803CA184(Obj* self, short v) {
    *(short*)&self->u18 = v;
    Obj* p = self->v8();
    void* r;
    if (p) r = p->v1(lbl_80550FE0);
    else r = 0;
    if (r) fn_803AE0CC(r);
}

// 0x803CA1E4: release the owned object at +0x50
// NONMATCHING: 89.7% the original has three redundant conditional branches on the same flag (not reproduced)
extern "C" void fn_803CA1E4(Obj* self) {
    void* f = self->f50;
    if (f) {
        fn_803CAC54(f, 0);
        if (f) lbl_8054DA1C(f);
        self->f50 = 0;
    }
}

// 0x803CA258: scalar deleting destructor shape (no base destructor): delete when del > 0
extern "C" void* fn_803CA258(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803CA29C / 0x803CA2A8: address of the static object
extern "C" void* fn_803CA29C() { return lbl_805426E8; }
extern "C" void* fn_803CA2A8() { return lbl_805426E8; }

// 0x803CA2B4: make a 12-byte record from the source's u18 (1000 / u18), store it in *out, add a reference
extern "C" void fn_803CA2B4(void** out, Obj* src) {
    void* p;
    if (lbl_8053F444[8]) p = fn_80400B98((void*)lbl_8053F444);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        long q = 1000 / (long)src->u18;
        *(void**)p = (void*)lbl_80497488;
        ((long*)p)[1] = 0;
        *(void**)p = (void*)lbl_8049C9E0;
        *(void**)p = (void*)lbl_80497434;
        ((long*)p)[2] = q;
    }
    *out = p;
    if (p) ((long*)p)[1]++;
}

// 0x803CA374: make a 16-byte record that copies the source rect, store in *out, add a reference
extern "C" void fn_803CA374(void** out, Obj* src) {
    void* p;
    if (lbl_805424F0[8]) p = fn_80400B98((void*)lbl_805424F0);
    else p = lbl_8054DA18(16, 0);
    if (p) {
        *(void**)p = (void*)lbl_80497488;
        ((long*)p)[1] = 0;
        *(void**)p = (void*)lbl_8049C9E0;
        *(void**)p = (void*)lbl_8049A758;
        ((short*)p)[4] = src->rect[0];
        ((short*)p)[5] = src->rect[1];
        ((short*)p)[6] = src->rect[2];
        ((short*)p)[7] = src->rect[3];
    }
    *out = p;
    if (p) ((long*)p)[1]++;
}

// 0x803CA444: make a 16-byte record from a rect computed by fn_803C9A00, store in *out, add a reference
extern "C" void fn_803CA444(void** out, Obj* src) {
    short rect[4];
    rect[0] = 0; rect[1] = 0; rect[2] = 0; rect[3] = 0;
    fn_803C9A00(src, rect, 0);
    void* p;
    if (lbl_805424F0[8]) p = fn_80400B98((void*)lbl_805424F0);
    else p = lbl_8054DA18(16, 0);
    if (p) {
        *(void**)p = (void*)lbl_80497488;
        ((long*)p)[1] = 0;
        *(void**)p = (void*)lbl_8049C9E0;
        *(void**)p = (void*)lbl_8049A758;
        ((short*)p)[4] = rect[0];
        ((short*)p)[5] = rect[1];
        ((short*)p)[6] = rect[2];
        ((short*)p)[7] = rect[3];
    }
    *out = p;
    if (p) ((long*)p)[1]++;
}

// 0x803CA52C: make a 12-byte record whose byte +8 is "rect is all zero", store in *out, add a reference
extern "C" void fn_803CA52C(void** out, Obj* src) {
    void* p;
    if (lbl_8053F428[8]) p = fn_80400B98((void*)lbl_8053F428);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        unsigned char z = 0;
        if (src->rect[0] == 0 && src->rect[1] == 0 && src->rect[2] == 0 && src->rect[3] == 0) z = 1;
        *(void**)p = (void*)lbl_80497488;
        ((long*)p)[1] = 0;
        *(void**)p = (void*)lbl_8049C9E0;
        *(void**)p = (void*)lbl_80497400;
        ((unsigned char*)p)[8] = z;
    }
    *out = p;
    if (p) ((long*)p)[1]++;
}
