// Magma font / glyph-table TU (packet D0702, 0x803E4AB8-0x803E5A58), speed mode (default "magma" profile).
// Class kits (vtable store + scalar deleting destructors), a registry of named font objects, and the 1 KB
// curve-table initialiser (fn_803E4D50).
struct MgmString { char buf[12]; };

// Interface of the virtual slots used here (slot offset NN -> index (NN-8)/4).
struct IV {
    virtual void v0();
    virtual void* v1();                              // 0x0C
    virtual void v2();
    virtual void* v3();                              // 0x14
    virtual void v4();
    virtual void* v5(void* p = 0);                   // 0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void* v15(void* a = 0, unsigned long b = 0);    // 0x44
};

// Same slot layout with the one- and three-argument forms of slot 3 (0x14).
struct IVa { virtual void v0(); virtual void v1(); virtual void v2(); virtual void* v3(long a); };
struct IVb { virtual void v0(); virtual void v1(); virtual void v2(); virtual void* v3(long a, long b, long c); };

// Object with a vtable word at 0 and fields used by fn_803E4B40 (0x54 and 0x58).
struct ObjF { char pad[0x54]; void* f54; void* f58; };

// Registry entry: {object, count, extra, name} = 0x18 bytes.
struct Entry { void* obj; long count; unsigned long extra; MgmString name; };

// Registry: {vtable, items, count, capacity}.
struct Reg { void* vt; Entry** items; long n; long cap; };

extern char lbl_8049C510[];                          // vtables / class ids (addresses only)
extern char lbl_8049C520[];
extern char lbl_8049C538[];
extern char lbl_8049C548[];
extern void* lbl_8054ECB0;
extern void* lbl_8054EB40;
extern void* lbl_8054EDE4;
extern void (*lbl_8054DA1C)(void*);                  // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook
extern char lbl_8049C548[];
extern float lbl_805511D0;
struct Consts { double unk0; double unk8; };   // {1.0, (double)(float)(pi/2)}
extern Consts lbl_80448FA0;                          // table constants

extern "C" {
void fn_803E9FFC(void*, unsigned long value);
void fn_803F83E0(void*, void* key);
void fn_803A6F54(void*, void*);
void fn_803AA40C(void*, void*);
long fn_803AA370(void*);
long fn_803AA378(void*, long);
void fn_803A0DE0(void*, long);
void fn_8039A4D0(void*, void*);
void fn_803A1D40(void*);
void fn_8038F8CC(void*, long);
void fn_8039FB8C(void*, void*);
void fn_80404504(unsigned long*, void*);
long fn_8039ADDC(void*, void*);
void fn_803A0C58(void*, void*, unsigned char*);
void fn_803A0C0C(void*, void*, unsigned char*);
void* fn_803EA0CC();
double sin(double);
double sqrt(double);
}

// 0x803E4AB8: scalar deleting destructor with a base-class part
extern "C" void fn_80417AA4(void* self, long del);
extern "C" void* fn_803E4AB8(void* self, short del) {
    if (self) {
        fn_80417AA4(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803E4B24: empty
extern "C" void fn_803E4B24() {}

// 0x803E4B28: forwards to virtual slot 3 of self with the second argument repeated (tail call)
extern "C" void* fn_803E4B28(void* self, long a, long b) {
    return ((IVb*)self)->v3(a, a, b);
}

// 0x803E4B40: release of the object held in *pp (virtual slot 3 with 1), then *pp = 0
extern "C" void fn_803E4B40(char* self, void** pp) {
    void* a54 = ((ObjF*)*pp)->f54;
    if (a54) fn_803E9FFC(lbl_8054ECB0, (unsigned long)a54);
    void* a58 = ((ObjF*)*pp)->f58;
    if (a58) fn_803F83E0(lbl_8054EB40, a58);
    fn_803A6F54(lbl_8054EDE4, *pp);
    fn_803AA40C(self + 0x80, *pp);
    if (*pp) ((IVa*)*pp)->v3(1);
    *pp = 0;
}

// 0x803E4BE4: drains the list at self+0x80 (each item goes to virtual slot 5)
extern "C" void fn_803E4BE4(char* self) {
    while (fn_803AA370(self + 0x80) > 0) {
        long n = fn_803AA370(self + 0x80);
        long tmp = fn_803AA378(self + 0x80, n - 1);
        ((IV*)self)->v5(&tmp);
    }
}

// 0x803E4C54: constructor of a 0x24-byte object (vtable + eight zero words)
extern "C" void* fn_803E4C54(void** self) {
    self[0] = lbl_8049C510;
    for (int i = 1; i <= 8; i++) self[i] = 0;
    return self;
}

// 0x803E4C88: scalar deleting destructor: vtable, then six owned pointers (when the first is set), then delete
#pragma push
#pragma opt_strength_reduction off
extern "C" void* fn_803E4C88(void* self, short del) {
    if (self) {
        ((void**)self)[0] = lbl_8049C510;
        if (((void**)self)[1]) {
            long offset;
            long i = 1;
            offset = 4;
            for (; i < 7; offset += 4, i++) {
                void* e = ((void**)((char*)self + offset))[2];
                if (e) lbl_8054DA1C(e);
            }
        }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
#pragma pop

// 0x803E4D48: tail call of fn_803E4D50 with n = 300
extern "C" void fn_803E4D50(void* self, unsigned long n);
extern "C" void fn_803E4D48(void* self) {
    fn_803E4D50(self, 300);
}

// 0x803E4D50: builds the six float tables of n entries (pointers at 0xC..0x20), i = 0..n-1: i/n, (i/n)^2,
// sqrt(i/n), sin(i*(pi/2)/n), sqrt(1-(i/n-1)^2) and 1 - table4[n-i-1]. Writes n into +4 first.
// NONMATCHING: 92.0% the original does not fuse multiply-add here (fmul + fsub where ours has fmsub/fnmsub,
// as with fp_contract off), which changes table 4 by rounding only; logic verified
extern "C" void fn_803E4D50(void* self, unsigned long n) {
    struct Tabs { void* vt; unsigned long n; long pad; float* t[6]; };
    Tabs* s = (Tabs*)self;
    s->n = n;
    unsigned long k = 1;
    char* q = (char*)self + 4;
    do {
        *(void**)(q + 8) = lbl_8054DA18(n * 4, 0);
        q += 4;
        k++;
    } while (k < 7);
    double f1 = lbl_80448FA0.unk0 / (double)n;
    for (unsigned long i = 0; i < n; i++) s->t[0][i] = (float)((double)i * f1);
    for (unsigned long i = 0; i < n; i++) s->t[1][i] = (float)((double)i * f1 * ((double)i * f1));
    double f29 = lbl_80448FA0.unk0 / (double)n;
    for (unsigned long i = 0; i < n; i++) s->t[2][i] = (float)sqrt((double)i * f29);
    double f29b = lbl_80448FA0.unk8 / (double)n;
    for (unsigned long i = 0; i < n; i++) s->t[3][i] = (float)sin((double)i * f29b);
    double one = lbl_80448FA0.unk0;
    double f29c = one / (double)n;
    for (unsigned long i = 0; i < n; i++) {
        double d = (double)i * f29c - one;
        s->t[4][i] = (float)sqrt(one - d * d);
    }
    for (unsigned long i = 0; i < n; i++) s->t[5][i] = 1.0f - s->t[4][n - i - 1];
}

// 0x803E5504: sets the vtable only
extern "C" void fn_803E5504(void** self) {
    self[0] = lbl_8049C520;
}

// 0x803E5514: deleting destructor without a base part (delete hook when del > 0)
extern "C" void* fn_803E5514(void* self, short del) {
    if (self) { if (del > 0) { if (self) lbl_8054DA1C(self); } }
    return self;
}

// 0x803E5564 / 0x803E5688: empty
extern "C" void fn_803E5564() {}
extern "C" void fn_803E5688() {}

// 0x803E5568 / 0x803E5570: return 0
extern "C" void* fn_803E5568(void* self) { return 0; }
extern "C" void* fn_803E5570(void* self) { return 0; }

// 0x803E5578: Entry constructor (obj, count, extra = *key, name copied from src)
#pragma dont_inline on
extern "C" Entry* fn_803E5578(Entry* self, unsigned long* key, MgmString* src, void* obj, long count) {
    self->obj = obj;
    self->count = count;
    self->extra = *key;
    fn_8039A4D0(&self->name, src);
    return self;
}
#pragma dont_inline off

// 0x803E55C0: vtable store, then the base part at +4
extern "C" void* fn_803E55C0(void** self) {
    self[0] = lbl_8049C538;
    fn_803A1D40((char*)self + 4);
    return self;
}

// 0x803E5600: deleting destructor: base part at +4 (five nested null checks), then delete when del > 0
extern "C" void* fn_803E5600(void* self, short del) {
    if (self) {
        void* m = (char*)self + 4;
        if (m) if (m) if (m) if (m) if (m) fn_803A0DE0(m, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803E568C: looks up (or creates) the registry entry for the object returned by r29->v3(); returns its object
// NONMATCHING: 85.1% logic verified block by block; the original saves r24-r31 with _savegpr_24 (0x50 frame) where speed mode emits stmw, and the argument registers are allocated in a different order (r28/r29/r30 in the original)
extern "C" void* fn_803E568C(Reg* r28, IV* r29, unsigned long r30) {
    void* r31 = 0;
    long found = 0;
    unsigned long* x = (unsigned long*)r29->v3();
    unsigned long local14;
    void* key = (*x >> 31) ? (void*)((void**)x)[2] : (void*)((char*)x + 1);
    fn_80404504(&local14, key);
    for (Entry** p = r28->items; p != r28->items + r28->n; ++p) {
        Entry* e = *p;
        if (e->extra == local14) {
            void* x2 = r29->v3();
            if (fn_8039ADDC(&e->name, x2)) {
                r31 = e->obj;
                if (!(r30 & 0x10)) return r31;
                found = 1;
            }
        }
    }
    if (!found) {
        IV* sg = (IV*)fn_803EA0CC();
        r31 = sg->v1();
    }
    if ((r30 & 0xf) != 0 || found) ((IV*)r31)->v15(r29, r30 & 0xf);
    if (!found) {
        unsigned long* x3 = (unsigned long*)r29->v3();
        void* key2 = (*x3 >> 31) ? (void*)((void**)x3)[2] : (void*)((char*)x3 + 1);
        unsigned char made = 0;
        Entry* e = (Entry*)lbl_8054DA18(0x18, 0);
        unsigned long k = local14;
        MgmString name;
        if (e) {
            fn_8039FB8C(&name, key2);
            made = 1;
            e = fn_803E5578(e, &k, &name, r31, 0);
        }
        Entry* stored = e;
        if ((unsigned long)r28->n < (unsigned long)r28->cap) {
            r28->n = r28->n + 1;
            r28->items[r28->n - 1] = stored;
        } else {
            unsigned char flag = 0;
            fn_803A0C0C(&r28->items, &stored, &flag);
        }
        if (made) fn_8038F8CC(&name, 0);
    }
    return r31;
}

// 0x803E58C8: finds the entry whose object is id in the registry (items at +4, count at +8) and bumps its count
#pragma push
#pragma optimize_for_size on
extern "C" void fn_803E58C8(Reg* t, unsigned long id) {
    Entry** end = t->items + t->n;
    Entry** p = t->items;
    while (p != end) {
        Entry* e = *p;
        if ((unsigned long)e->obj == id) {
            e->count = e->count + 1;
            return;
        }
        p = p + 1;
    }
}
#pragma pop

// 0x803E590C: releases one reference of the entry whose object is id; the last one destroys and erases the entry
extern "C" void fn_803E590C(Reg* t, unsigned long id) {
    Entry** p = t->items;
    Entry** end = t->items + t->n;
    for (; p != end; ++p) {
        Entry* e = *p;
        if ((unsigned long)e->obj == id) {
            if (--e->count == 0) {
                void* o = e->obj;
                if (o) ((IVa*)o)->v3(1);
                if (e) {
                    if (&e->name) fn_8038F8CC(&e->name, 0);
                    if (e) lbl_8054DA1C(e);
                }
                unsigned char flag = 0;
                fn_803A0C58(&t->items, p, &flag);
            }
            return;
        }
    }
}

// 0x803E59F8: sets the vtable only
extern "C" void fn_803E59F8(void** self) {
    self[0] = lbl_8049C548;
}

// 0x803E5A08: deleting destructor without a base part
extern "C" void* fn_803E5A08(void* self, short del) {
    if (self) { if (del > 0) { if (self) lbl_8054DA1C(self); } }
    return self;
}
