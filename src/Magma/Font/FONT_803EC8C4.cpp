// Magma "MGM:Font" TU (packet D0710, 0x803EC8C4-0x803ED4E8), speed mode (default "magma" profile).
// Registry class with a refcounted item list (A14 = Reg), the glyph table class (FontMgr, vtable lbl_8049C838
// with a secondary base at +0xC), the 0x20-byte glyph element (fn_803ED094), and the static initialiser of the
// "GlyphFont" class descriptor with its registrar object.
// use_lmw_stmw off: the speed functions of this file save their registers with separate stw / _savegpr_N (not stmw).
#pragma use_lmw_stmw off
struct MgmString { char buf[12]; };

// Virtual interface of the Dispatch objects used here (slot n at offset 8 + 4n).
struct Dsp {
    virtual void v0(long del);                  // 0x08: deleting destructor (1 = free)
    virtual void v1(void* key);                 // 0x0C
    virtual void v2(void* a, void* b);          // 0x10
    virtual void v3();
    virtual void v4();                          // 0x18
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void* v11(long a);                  // 0x34
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void* v18(void* a, void* b, unsigned long c);   // 0x50
};

// Refcounted item of a Reg list: key at +8, embedded base {vptr, count} at +0xC (count at +0x10).
struct Sub { void* vt; long ref; };
struct Ent { void* vt; long pad4; unsigned long key; Sub sub; };

// Vector {data, size, capacity} (MSL layout).
struct Buf { Ent** data; unsigned long size; unsigned long cap; };

// Registry with a vector of items at +4 and a lazily created Dispatch object at +0x10.
struct Reg { void* vt; Buf items; Dsp* f10; };

// Glyph element: six shorts, four floats, padding to 0x20.
struct Glyph { short a[6]; float f[4]; char pad[4]; };

// Glyph table class: vptr, secondary vptr at +0xC (count at +0x10), two floats, a short, the glyph array,
// a 256-entry pointer table at +0x2C and a short at +0x42C.
struct FontMgr {
    void* vt;
    char p4[8];
    void* subvt;
    long ref;
    char p14[8];
    float f1c;
    float f20;
    unsigned short n24;
    char p26[2];
    Glyph* arr28;
    void* tab2c[256];
    short tail42c;
};

// Class descriptor of the GlyphFont class (0x15 bytes, 0x18 with padding).
struct ClassDesc {
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern char lbl_8049C828[];                      // vtable of Reg (header words, slot 0 = fn_803EC8E8)
extern char lbl_8049C838[];                      // vtable of FontMgr (secondary vtable at +0x44)
extern char lbl_8049C8B8[];                      // "GlyphFont"
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_8049C790[], lbl_8049C8A0[];
extern void* lbl_8054EE0C;                       // registrar object (vptr only), static
extern char lbl_8054EE08;                        // class descriptor pC value
extern char lbl_8054D9A8[8];                      // class descriptor id pointer (sdata)
extern char lbl_805475E0[];                      // __register_global_object chain node
extern ClassDesc lbl_805475C8;                   // static class descriptor of GlyphFont
extern void (*lbl_8054DA1C)(void*);              // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook
extern unsigned long lbl_805511F0, lbl_805511E8, lbl_80551150, lbl_80550FC0, lbl_80550FA8;   // class ids
extern float lbl_805511F4;                       // 0.0f

extern "C" {
void* fn_803AEB2C(void* self, short del);        // Buf destructor (release elements, free storage, delete when del > 0)
void fn_803AE8EC(void* buf, Ent** val, unsigned char* flag);   // Buf insert at end (slow path)
Ent** fn_803AE9E0(void* buf, Ent** it, unsigned char* flag);   // Buf erase, returns the next iterator
void fn_80404504(unsigned long* out, void* key); // hash of a key
void* fn_803EA0CC();                             // singleton Dispatch (global registry)
Ent* fn_803EC1E0(void* g, unsigned long e);      // find or create the entry for e in g
void fn_803EC640(void* self);                    // base constructor of FontMgr
void fn_803EC6A0(void* self, short del);         // base destructor of FontMgr
void fn_803ED374(void* p);                       // zero 0x400 bytes and the short at +0x400
void fn_804012AC(void* obj);                     // registrar base constructor
void fn_804012E8(void* obj, long del);           // registrar base destructor
void fn_80402030(void* obj);                     // per-level registration step
void fn_802A5A10(void* p);                       // operator delete
void* fn_803ED2E8(void* self, short del);
void* __register_global_object(void* obj, void* dtor, void* chain);
void* __construct_new_array(void* block, void* ctor, void* dtor, unsigned long size, unsigned long count);
void fn_803ECB34(Ent** out, Reg* r, void* key);
void fn_803ECBE0(Ent** out, Reg* r, void* c, void* d, unsigned long e, unsigned long f);
void* fn_803ECFCC(FontMgr* self, short del);
Glyph* fn_803ED064(Glyph* self);
void fn_803ED094(Glyph* self);
void fn_803ED0C8(FontMgr* self, unsigned short n);
void* fn_803ED414(void** self, short del);
void fn_803ED47C(void** a);
}

// 0x803EC8C4: constructor of Reg (vtable, empty vector, null item)
extern "C" void* fn_803EC8C4(Reg* self) {
    self->vt = lbl_8049C828;
    self->items.data = 0;
    self->items.size = 0;
    self->items.cap = 0;
    self->f10 = 0;
    return self;
}

// 0x803EC8E8: scalar deleting destructor of Reg (vtable, item object, vector, delete when del > 0)
extern "C" void* fn_803EC8E8(Reg* self, short del) {
    if (self) {
        self->vt = lbl_8049C828;
        if (self->f10) ((Dsp*)self->f10)->v0(1);
        void* m = &self->items;
        if (m) if (m) if (m) fn_803AEB2C(m, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803EC994: lazily creates the Dispatch object, then passes the key to its slot 1
extern "C" void fn_803EC994(Reg* self, unsigned long* arg) {
    if (!self->f10) self->f10 = (Dsp*)((Dsp*)fn_803EA0CC())->v11(3);
    void* key = ((*arg >> 31) == 0) ? (void*)((char*)arg + 1) : ((void**)arg)[2];
    ((Dsp*)self->f10)->v1(key);
}

// Release of the temporary item of fn_803ECA20 (inlined at both exits): drop the reference, delete at 1.
static inline void fn_803ECA20_release(Ent* t) {
    if (t) {
        Sub* s = &t->sub;
        long r = s->ref;
        if (r <= 1) {
            if (s) ((Dsp*)s)->v0(1);
        } else {
            s->ref = r - 1;
        }
    }
}

// 0x803ECA20: finds (or creates) the item for the key, stores it in *a with a reference, releases the temporary
extern "C" void fn_803ECA20(Ent** a, Reg* b, void* c, void* d, unsigned long e, unsigned long f) {
    Ent* t;
    fn_803ECB34(&t, b, c);
    if (t) {
        *a = t;
        if (*a) (*a)->sub.ref++;
        fn_803ECA20_release(t);
    } else {
        fn_803ECBE0(a, b, c, d, e, f);
        fn_803ECA20_release(t);
    }
}

// NONMATCHING: 98.1% (not exact) register allocation of the search loop (the original keeps the data pointer in r6)
// 0x803ECB34: finds the item with hash key (refcount +1) in the vector; *out = 0 when none
extern "C" void fn_803ECB34(Ent** out, Reg* r, void* key) {
    unsigned long h;
    fn_80404504(&h, key);
    Ent** end = r->items.data + r->items.size;
    for (Ent** p = r->items.data; p != end; p++) {
        Ent* e = *p;
        if (e->key == h) {
            *out = e;
            if (*out) (*out)->sub.ref++;
            return;
        }
    }
    *out = 0;
    if (*out) (*out)->sub.ref++;
}

// 0x803ECBE0: looks the entry up, calls its virtual slot 18 with the Dispatch object, pushes it into the vector
static inline void fn_803ECBE0_release(Ent* o) {
    if (o) {
        Sub* s = &o->sub;
        long rc = s->ref;
        if (rc <= 1) {
            if (s) ((Dsp*)s)->v0(1);
        } else {
            s->ref = rc - 1;
        }
    }
}

extern "C" void fn_803ECBE0(Ent** out, Reg* r, void* c, void* d, unsigned long e, unsigned long f) {
    Ent* o = fn_803EC1E0(fn_803EA0CC(), e);
    if (o) o->sub.ref++;
    if (!o) {
        Ent* z = 0;
        *out = z;
        if (*out) (*out)->sub.ref++;
        fn_803ECBE0_release(o);
        return;
    }
    Dsp* s = (Dsp*)((Dsp*)fn_803EA0CC())->v11(3);
    s->v2(r->f10, d);
    void* ret = ((Dsp*)o)->v18(s, c, f);
    if (ret == 0) {
        if (s) s->v0(1);
        Ent* z = 0;
        *out = z;
        if (*out) (*out)->sub.ref++;
        fn_803ECBE0_release(o);
        return;
    }
    if (s) s->v0(1);
    if (r->items.size < r->items.cap) {
        Ent** slot = r->items.data + r->items.size;
        if (slot) {
            *slot = o;
            if (*slot) (*slot)->sub.ref++;
        }
        r->items.size = r->items.size + 1;
    } else {
        unsigned char flag = 0;
        fn_803AE8EC(&r->items, &o, &flag);
    }
    *out = o;
    if (*out) (*out)->sub.ref++;
    fn_803ECBE0_release(o);
}

// 0x803ECE84: removes the items whose refcount is 1 or less from the vector
extern "C" void fn_803ECE84(Reg* self) {
    Ent** p = self->items.data;
    while (p != self->items.data + self->items.size) {
        Ent* e = *p;
        if (e->sub.ref > 1) {
            p++;
        } else {
            unsigned char flag = 0;
            p = fn_803AE9E0(&self->items, p, &flag);
        }
    }
}

// 0x803ECF04: looks up the entry for e and drops it (result unused)
extern "C" void fn_803ECF04(void* self, unsigned long e) {
    fn_803EC1E0(fn_803EA0CC(), e);
}

// 0x803ECF38: calls slot 4 of the singleton
extern "C" void fn_803ECF38() {
    ((Dsp*)fn_803EA0CC())->v4();
}

// 0x803ECF68: constructor of FontMgr (vtables, two floats, the count, the glyph array, the 256-entry table)
extern "C" void* fn_803ECF68(FontMgr* self) {
    fn_803EC640(self);
    self->vt = lbl_8049C838;
    self->subvt = (char*)lbl_8049C838 + 0x44;
    float z = lbl_805511F4;
    self->f1c = z;
    self->f20 = z;
    self->n24 = 0;
    self->arr28 = 0;
    fn_803ED374(&self->tab2c);
    return self;
}

// Defined before fn_803ECFCC (address order inverted): a thunk must tail-call it, not inline it.
// 0x803ED36C: thunk to the FontMgr destructor from the secondary base (this - 0xC)
extern "C" void* fn_803ED36C(char* self, unsigned long del) {
    return ((void* (*)(FontMgr*, unsigned long))fn_803ECFCC)((FontMgr*)(self - 0xc), del);
}

// 0x803ECFCC: scalar deleting destructor of FontMgr (glyph array, table, base part; delete when del > 0)
extern "C" void* fn_803ECFCC(FontMgr* self, short del) {
    if (self) {
        self->vt = lbl_8049C838;
        self->subvt = (char*)lbl_8049C838 + 0x44;
        fn_803ED0C8(self, 0);
        fn_803ED414(self->tab2c, -1);
        fn_803EC6A0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803ED064: glyph element constructor
extern "C" Glyph* fn_803ED064(Glyph* self) {
    fn_803ED094(self);
    return self;
}

// 0x803ED094: glyph element initialiser (six zero shorts, four 0.0f floats)
extern "C" void fn_803ED094(Glyph* self) {
    self->a[0] = 0; self->a[1] = 0; self->a[2] = 0;
    self->a[3] = 0; self->a[4] = 0; self->a[5] = 0;
    float z = lbl_805511F4;
    self->f[0] = z; self->f[1] = z;
    self->f[2] = z; self->f[3] = z;
}

// NONMATCHING: 98.3% the truncated count is kept in a new register (original reuses r31)
// 0x803ED0C8: replaces the glyph array with n new glyphs and clears the 256-entry table
extern "C" void fn_803ED0C8(FontMgr* self, unsigned short n) {
    if (self->arr28) {
        void* p = (char*)self->arr28 - 0x10;
        if (p) lbl_8054DA1C(p);
    }
    self->arr28 = 0;
    self->n24 = n;
    if (n) {
        void* blk = lbl_8054DA18(n * 0x20 + 0x10, 0);
        self->arr28 = (Glyph*)__construct_new_array(blk, (void*)fn_803ED064, 0, 0x20, n);
    }
    fn_803ED47C(self->tab2c);
}

// 0x803ED174: class id of FontMgr
extern "C" unsigned long fn_803ED174() {
    return lbl_805511F0;
}

// 0x803ED17C / 0x803ED1C0: QueryInterface by class id (this or 0)
extern "C" void* fn_803ED17C(void* self, unsigned long id) {
    if (id == lbl_805511F0) return self;
    if (id == lbl_805511E8) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803ED1C0(void* self, unsigned long id) {
    if (id == lbl_805511F0) return self;
    if (id == lbl_805511E8) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803ED204: static initialiser of the GlyphFont TU (class descriptor + five-level registrar object)
extern "C" void fn_803ED204() {
    lbl_805475C8.name = lbl_8049C8B8;
    ClassDesc* d = &lbl_805475C8;
    d->idptr = lbl_8054D9A8;
    d->p8 = 0;
    d->pC = &lbl_8054EE08;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EE0C);
    lbl_8054EE0C = lbl_80497EA0; fn_80402030(&lbl_8054EE0C);
    lbl_8054EE0C = lbl_80498DE8; fn_80402030(&lbl_8054EE0C);
    lbl_8054EE0C = lbl_8049B1A8; fn_80402030(&lbl_8054EE0C);
    lbl_8054EE0C = lbl_8049C790; fn_80402030(&lbl_8054EE0C);
    lbl_8054EE0C = lbl_8049C8A0; fn_80402030(&lbl_8054EE0C);
    __register_global_object(&lbl_8054EE0C, (void*)fn_803ED2E8, lbl_805475E0);
}

// 0x803ED2E8: destructor of the registrar object (five nested levels around the base destructor)
extern "C" void* fn_803ED2E8(void* self, short del) {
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
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803ED354 / 0x803ED360: address of the class descriptor
extern "C" void* fn_803ED354() { return &lbl_805475C8; }
extern "C" void* fn_803ED360() { return &lbl_805475C8; }

// NONMATCHING: 83.4% the original counts the 8 blocks with bdnz and keeps the pointer in r5; here a pointer end test
// 0x803ED374: zeroes 0x400 bytes at p, then the short at p + 0x400
extern "C" void fn_803ED374(void* p) {
    unsigned long* w = (unsigned long*)p;
    *(short*)((char*)p + 0x400) = 0;
    unsigned long* end = w + 0x100;
    do {
        w[0] = 0;         w[1] = 0;         w[2] = 0;         w[3] = 0;         w[4] = 0;         w[5] = 0;         w[6] = 0;         w[7] = 0;
        w[8] = 0;         w[9] = 0;         w[10] = 0;         w[11] = 0;         w[12] = 0;         w[13] = 0;         w[14] = 0;         w[15] = 0;
        w[16] = 0;         w[17] = 0;         w[18] = 0;         w[19] = 0;         w[20] = 0;         w[21] = 0;         w[22] = 0;         w[23] = 0;
        w[24] = 0;         w[25] = 0;         w[26] = 0;         w[27] = 0;         w[28] = 0;         w[29] = 0;         w[30] = 0;         w[31] = 0;
        w += 32;
    } while (w != end);
}

// 0x803ED414: scalar deleting destructor of the 256-entry table (base destructor, then delete when del > 0)
extern "C" void* fn_803ED414(void** self, short del) {
    if (self) {
        fn_803ED47C(self);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803ED47C: releases the 256 entries of a table and clears them
extern "C" void fn_803ED47C(void** a) {
    for (long i = 0; i < 0x100; i++) {
        if (a[i]) lbl_8054DA1C(a[i]);
        a[i] = 0;
    }
}
