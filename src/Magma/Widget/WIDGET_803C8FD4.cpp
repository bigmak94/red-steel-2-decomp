// Magma widget group, packet D0664 (0x803C8FD4-0x803C9D10), speed mode (default "magma" profile, no include).
// Widget object layout (from the constructor fn_803C9040): vtable at 0, second base vtable at 0x14, shorts at
// 0x18..0x21, item vector at 0x24 {data,size,cap}, sub-object at 0x34, flags byte at 0x40, counters at 0x44/0x48,
// byte at 0x4c, pointer to a {data,size,cap} vector at 0x50.
// Virtual slots: byte offset 8 + 4*index in the vtable (CodeWarrior), so 0x54 = index 19 (see struct VT).
#pragma use_lmw_stmw off


struct Target { virtual void vf(); };   // virtual: member function pointers are 8 bytes
typedef long (Target::*PmfLL)(long, long);
typedef long (Target::*PmfOne)(void*);
struct PmfHolderC { char pad[0xc]; PmfLL mf; };       // member function pointer at +0xc
struct PmfHolderD { char pad[0x18]; PmfLL mf; };      // member function pointer at +0x18
struct PmfBlock { PmfOne f; unsigned long pad; };     // 12-byte block copied from a static (lbl_8049A910/1C)

struct PtrVec { void** data; unsigned long size; unsigned long cap; };
struct Obj {
    void* vt;                 // 0x00
    char pad04[0x10];
    void* vt14;               // 0x14 (vtable of the second base)
    unsigned short s18;
    short s1a, s1c, s1e, s20;
    char pad22[2];
    PtrVec items;             // 0x24
    unsigned long n30;        // 0x30
    char sub34[0xc];          // 0x34
    unsigned char b40;        // 0x40
    unsigned long n44;        // 0x44
    long n48;                 // 0x48
    unsigned char b4c;        // 0x4c
    PtrVec* p50;              // 0x50
};
struct Flag { char pad[0xc]; unsigned char bc; };
struct VTN {
    virtual long z0();
    virtual long z1();
    virtual long z2();
    virtual long z3();
    virtual long z4();
    virtual long z5();
    virtual long z6();
    virtual long z7();
    virtual long z8();
    virtual long z9();
    virtual long z10();
    virtual long z11();
    virtual long z12();
    virtual long z13();
    virtual long z14();
    virtual long z15();
    virtual long z16();
    virtual long z17();
    virtual long z18();
    virtual long z19();
};
// Vtable view: slot at byte offset 0x8 + 4k is virtual number k (see the header comment).
struct VT {
    virtual void* s0();                             // 0x08
    virtual void* s1(void*);                        // 0x0c
    virtual void* s2();                             // 0x10
    virtual void s3(long);                          // 0x14
    virtual void s4();                              // 0x18
    virtual void s5(float, float, float);           // 0x1c
    virtual void* s6();                             // 0x20
    virtual void* s7();                             // 0x24
    virtual void* s8();                             // 0x28
    virtual void s9(void*);                         // 0x2c
    virtual void s10();                             // 0x30
    virtual void s11();                             // 0x34
    virtual void s12();                             // 0x38
    virtual void s13();                             // 0x3c
    virtual void s14();                             // 0x40
    virtual void s15(long, long);                   // 0x44
    virtual void s16();                             // 0x48
    virtual void s17(void*);                        // 0x4c
    virtual long s18();                             // 0x50
    virtual long s19(void*);                        // 0x54
    virtual void s20(unsigned long, unsigned long); // 0x58
};     // byte at +0xc of a small object

// Same vtable slots as VT, with the arguments the original call sites pass (slot 0x14 takes none here).
struct VTB {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();                              // 0x14, no argument
    virtual void s4();                              // 0x18
    virtual void s5(float, float, float);           // 0x1c
};

extern char lbl_8049A928[], lbl_8049A9A0[];           // Obj vtables
extern PmfBlock lbl_8049A910, lbl_8049A91C;           // member pointer blocks for the two list walks
extern char lbl_8054ED40;
extern void (*lbl_8054DA1C)(void*);                   // Magma delete hook
extern char lbl_80542588[16];                             // pooled object for the delete-or-release test
extern void* lbl_8054EB38;                            // global object with a vtable (slots 0x14, 0x18, 0x1c)
extern float lbl_805510F8;
extern unsigned long lbl_805512A0, lbl_805512B8, lbl_80550FC0, lbl_80550FA8, lbl_80551158;
extern void* lbl_80551178;

extern "C" {
void fn_8039FFA0(void*);
void fn_8039FFE4(void*, long);
void fn_803A00FC(void*, long, long);
void fn_803A0C0C(PtrVec*, void**, unsigned char*);
void fn_803A0CCC(PtrVec*, void**, void**, unsigned char*);
void fn_803A0DE0(void*, long);
void fn_803A1D40(void*);
void fn_803AA6B8(void*, long);
void fn_803B1F64(void*, void*);
void fn_803B2118(void*);
long fn_803CA070(void*);
long fn_803CA178(void*);
void fn_803CA184(void*, unsigned long);
void fn_803CA0B0(void*, void*);
void fn_803CA0DC(void*, void*);
void fn_803CA100(void*, long, long);
void fn_803CA1E4(void*);
void fn_80402454(void*, void*, long);
void fn_804023B0(void*, long, long, long, long);
void fn_80403580(void*, void*);
void fn_80405A98(void*);
long fn_8040132C(void*, unsigned long);
long fn_80400FC8(void*, void*);
void fn_80400E64(void*, void*);
long fn_803D8DF8(void*, long, long, long, long);
long fn_803D8EEC(void*, long, long, long, long);
void fn_803D8FE0(void*);
void fn_803C9D10(void*, void*);
long fn_803C99C4(Obj*, long);
long fn_803C9874(Obj*, long, long, long);
}

// 0x803C8FD4: call the member function pointer stored at +0xc of the holder
// NONMATCHING: 99.6% the original calls fn_802A61B4 (not __ptmf_scall) for this member pointer call
extern "C" long fn_803C8FD4(Target* t, PmfHolderC* h, long b, long c) { return (t->*h->mf)(b, c); }

// 0x803C9008: same with the member function pointer at +0x18
extern "C" long fn_803C9008(PmfHolderD* h, Target* t, long b, long c) { return (t->*h->mf)(b, c); }

// NONMATCHING: 95.1% the flag bit at +0x40 is an ori here (the original uses rlwimi); the literal 1 is reloaded for the byte at +0x4c
// 0x803C9040: constructor
extern "C" Obj* fn_803C9040(Obj* self) {
    fn_8039FFA0(self);
    self->vt = lbl_8049A928;
    self->vt14 = lbl_8049A9A0;
    self->s1a = 0;
    self->s1c = 0;
    self->s1e = 0;
    self->s20 = 0;
    fn_803A1D40(&self->items);
    self->n30 = 0;
    fn_804023B0(self->sub34, 0, 0, 0, 0);
    self->b40 |= 0x80;
    self->n44 = 0;
    self->n48 = -1;
    self->b4c = 1;
    self->p50 = 0;
    self->s18 = 100;
    fn_803C9874(self, 0, 0, 0);
    fn_803CA0DC(self, &lbl_8054ED40);
    self->n30 = 0;
    return self;
}

// 0x803C9118: scalar deleting destructor of a class without items
extern "C" void* fn_803C9118(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// NONMATCHING: 99.0% the size reset is a subf of the size in the original; the global lbl_80542588 is addressed the same way
// 0x803C9168: destructor (releases the items, the sub-object, the base, then optionally deletes)
extern "C" Obj* fn_803C9168(Obj* self, short del) {
    if (self) {
        self->vt = lbl_8049A928;
        void** p = self->items.data;
        while (p != self->items.data + self->items.size) {
            if (*p) ((VT*)*p)->s3(1);
            ++p;
        }
        self->items.size = 0;
        fn_803CA1E4(self);
        char* a34 = self->sub34;
        if (a34) {
            if (a34) {
                if (a34) {
                    if (a34) {
                        fn_803AA6B8(a34, 0);
                    }
                }
            }
        }
        PtrVec* pv = &self->items;
        if (pv) {
            if (pv) {
                if (pv) {
                    if (pv) {
                        if (pv) {
                            fn_803A0DE0(pv, 0);
                        }
                    }
                }
            }
        }
        fn_8039FFE4(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80542588, self)) {
                fn_80400E64(lbl_80542588, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x803C92AC: copy the state of src into self
extern "C" void fn_803C92AC(Obj* self, Obj* src) {
    fn_80405A98(self);
    ((VT*)self)->s15(src->b4c, 0);
    fn_803CA184(self, src->s18);
    fn_803C9874(self, src->n44, 0, 0);
    short tmp[4];
    tmp[0] = 0; tmp[1] = 0; tmp[2] = 0; tmp[3] = 0;
    fn_803CA0B0(src, tmp);
    fn_803CA0DC(self, tmp);
    fn_803CA100(self, fn_803CA178(src), 0);
    self->n30 = src->n30;
}

// 0x803C936C: virtual call (slot 0x54 of the second argument) with the arguments swapped
extern "C" long fn_803C936C(void* a, void* b) {
    return ((VT*)b)->s19(a);
}
// 0x803C9388: empty virtual body
extern "C" void fn_803C9388() {}
// 0x803C938C: same as 0x803C936C
extern "C" long fn_803C938C(void* a, void* b) {
    return ((VT*)b)->s19(a);
}
// 0x803C93A8: empty virtual body
extern "C" void fn_803C93A8() {}

extern "C" void fn_803C93B4(Obj* self, long flag);
// 0x803C93AC: tail call of the update with flag 0
extern "C" void fn_803C93AC(Obj* self) { fn_803C93B4(self, 0); }

// NONMATCHING: 80.0% the original copies the walk iterators as 3-word structs (begin re-read through p50 each pass) and has a 0xa0-byte frame; the stack layout of those copies is not reproduced, the logic follows the asm step by step
// 0x803C93B4: the update walk (large). Runs the list walk with lbl_8049A910, then a state test, then the walk
// with lbl_8049A91C. A walk stops early when the member function pointer returns nonzero.
extern "C" void fn_803C93B4(Obj* self, long flag) {
    fn_803A00FC(self, 1, 0);
    PmfBlock pm1 = lbl_8049A910;
    if (self->p50) {
        PtrVec* v = self->p50;
        void** cur = v->data + v->size;
        void* r28 = (void*)lbl_805512A0;
        while (cur != v->data) {
            void** e = cur - 1;
            void* it = *e;
            long r = it ? (long)((VT*)it)->s1(r28) : 0;
            if (r && (((Target*)r)->*pm1.f)(self)) break;
            cur = cur - 1;
        }
    }
    if (fn_803CA178(self)) {
        long flagB = 0;
        if (!fn_803CA070(self)) {
            long flagC = 1;
            if (flag == 0) {
                void* x = ((VT*)self)->s0();
                if (fn_8040132C(x, lbl_80551158)) flagC = 0;
            }
            if (flagC) flagB = 1;
        }
        if (flagB) {
            ((VTB*)lbl_8054EB38)->s3();
            ((VTB*)lbl_8054EB38)->s5(-(float)self->s1a, -(float)self->s1e, lbl_805510F8);
        }
        for (void** p = self->items.data; p != self->items.data + self->items.size; ++p) {
            if (flag) fn_803B1F64((void*)flag, *p);
            fn_803D8FE0(*p);
            if (flag) fn_803B2118((void*)flag);
        }
        if (flagB) ((VTB*)lbl_8054EB38)->s4();
    }
    fn_803A00FC(self, 2, 0);
    PmfBlock pm2 = lbl_8049A91C;
    if (self->p50) {
        PtrVec* v = self->p50;
        void** cur = v->data + v->size;
        void* r28 = (void*)lbl_805512A0;
        while (cur != v->data) {
            void** e = cur - 1;
            void* it = *e;
            long r = it ? (long)((VT*)it)->s1(r28) : 0;
            if (r && (((Target*)r)->*pm2.f)(self)) break;
            cur = cur - 1;
        }
    }
}

// 0x803C9704: virtual test on the flag byte at +0xc
extern "C" long fn_803C9704(Flag* q) {
    long r = 0;
    if (q->bc) {
        if (((VTN*)q)->z19()) r = 1;
    }
    return r;
}

// 0x803C9758: QueryInterface by class id (self or 0)
extern "C" void* fn_803C9758(void* self, unsigned long id) {
    if (id == lbl_805512B8) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803C9784: virtual test on the flag byte at +0xc (slot 0x50)
extern "C" long fn_803C9784(Flag* q) {
    long r = 0;
    if (q->bc) {
        if (((VT*)q)->s18()) r = 1;
    }
    return r;
}

// NONMATCHING: 97.3% the original stores the byte straight from the argument register (no clrlwi)
// 0x803C97D8: set the byte at +0x4c, then forward (v, w) to the sub-object (pointer at +0x14) of each item
extern "C" void fn_803C97D8(Obj* self, unsigned long v, unsigned long w) {
    if (self->b4c != v) {
        self->b4c = v;
        for (void** p = self->items.data; p != self->items.data + self->items.size; ++p) {
            void* sub = *(void**)((char*)*p + 0x14);
            ((VT*)sub)->s20(v, w);
        }
    }
}

// NONMATCHING: 96.9% argument registers of b/c and the loop-carried value are assigned in a different order
// 0x803C9874: (self, a, b, c) update of the items
extern "C" long fn_803C9874(Obj* self, long a, long b, long c) {
    void** p;
    long acc;
    long t;
    self->n44 = a;
    t = fn_803C99C4(self, b);
    acc = 0;
    for (p = self->items.data; p != self->items.data + self->items.size; ++p) {
        acc = (acc | fn_803D8DF8(*p, a, self->s18, t, c)) != 0;
    }
    return acc;
}

// 0x803C9914: like 9874 with the byte at +0x4c as the second argument
extern "C" long fn_803C9914(Obj* self, long a) {
    void** p;
    long t;
    long acc;
    if (self->b4c) self->n44 += a;
    t = fn_803C99C4(self, self->b4c);
    acc = 0;
    for (p = self->items.data; p != self->items.data + self->items.size; ++p) {
        acc = (acc | fn_803D8EEC(*p, self->n44, a, self->s18, t)) != 0;
    }
    return acc;
}

// 0x803C99C4: division of the counter at +0x44 by the short at +0x18 (leaf)
extern "C" long fn_803C99C4(Obj* self, long b) {
    unsigned long q = self->n44 / self->s18;
    long r;
    if (self->n48 == (long)q) {
        r = 0;
    } else {
        self->n48 = -1;
        r = b;
    }
    if (r) self->n48 = q;
    return r;
}

// NONMATCHING: 98.7% the first min() uses a different register for the loaded bound
// 0x803C9A00: union of the bounds of all items (min x, max x, min y, max y), zero when empty
extern "C" short* fn_803C9A00(Obj* self, short* out, long flag) {
    short a[8];
    short b[4];
    if (fn_803CA070(self)) {
    a[0] = 0; a[1] = 0; a[2] = 0; a[3] = 0; a[4] = 0; a[5] = 0; a[6] = 0; a[7] = 0;
    b[0] = 0; b[1] = 0; b[2] = 0; b[3] = 0;
    if (flag) {
        out[3] = 0;
        out[1] = 0;
        out[2] = 0x7fff;
        out[0] = 0x7fff;
    } else {
        out[3] = 0;
        out[2] = 0;
        out[1] = 0;
        out[0] = 0;
    }
    for (void** p = self->items.data; p != self->items.data + self->items.size; ++p) {
        void* sub = *(void**)((char*)*p + 0x14);
        ((VT*)sub)->s17(a);
        fn_80403580(a, b);
        out[0] = out[0] < b[0] ? out[0] : b[0];
        out[1] = out[1] > b[1] ? out[1] : b[1];
        out[2] = out[2] < b[2] ? out[2] : b[2];
        out[3] = out[3] > b[3] ? out[3] : b[3];
    }
    if (out[0] == 0x7fff || out[2] == 0x7fff) {
        out[2] = 0;
        out[0] = 0;
    }
    } else {
        fn_803CA0B0(self, out);
    }
    return out;
}

// 0x803C9B98: append an item (grows the vector through 0x803A0C0C) and notify it
extern "C" void fn_803C9B98(Obj* self, void* item) {
    if (self->items.size < self->items.cap) {
        unsigned long nsz = self->items.size + 1;
        self->items.size = nsz;
        unsigned long idx = nsz - 1;
        self->items.data[idx] = item;
    } else {
        unsigned char flag = 0;
        fn_803A0C0C(&self->items, &item, &flag);
    }
    fn_80402454(self->sub34, ((VT*)item)->s0(), 1);
    void* n = ((VT*)item)->s8();
    if (n) {
        void* n2 = ((VT*)item)->s8();
        if (*(unsigned long*)((char*)n2 + 8) == self->n30) return;
    }
    ((VT*)item)->s9(self);
}

// 0x803C9C88: a global value
extern "C" void* fn_803C9C88() { return lbl_80551178; }

// 0x803C9C90: insert an item at an index, then notify it and call 0x803C9D10
extern "C" void fn_803C9C90(Obj* self, void* item, unsigned long idx) {
    void** at = self->items.data + idx;
    unsigned char flag = 0;
    fn_803A0CCC(&self->items, at, &item, &flag);
    fn_80402454(self->sub34, ((VT*)item)->s0(), 1);
    fn_803C9D10(self, item);
}
