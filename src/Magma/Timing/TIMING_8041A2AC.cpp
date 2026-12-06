// Magma timing TU (packet D0784, speed mode = default "magma" profile, no extra header).
// Ring/array container of 0x14-byte records {w0, RefObj* ref, w8, w0c, w10} with refcounted entries, the
// Timing base class (vtable lbl_804A0420, slot = (offset - 8) / 4) and small accessors / virtual forwarders.
// Fields of Seq: +0 data, +4 count, +8 capacity, +0x10 head index.

struct RefObj {                                    // refcounted object: vptr, rc at +4, slot 0 = release(del)
    virtual void v0(long del);
    long rc;
};

struct Rec {                                       // 0x14-byte record of Seq
    unsigned long w0;
    RefObj* ref;
    unsigned long w8, w0c, w10;
};

struct Seq {                                       // container (see fields above)
    Rec* data;
    long count;
    unsigned long cap;
    char p0c[4];
    unsigned long head;
};

struct Tm {                                        // Timing class: vptr, data at +4, w18 at +0x18
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3();
    virtual void v4(void* a);
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18();
    virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void v22();
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55();
    virtual void v56();
    char p4[0x14];
    unsigned long w18;
};

struct ListA {                                     // argument of fn_8041A5DC
    char p0[0x10];
    Tm** arr10;
    long n14;
    char p18[0x40];
    Tm* e58;
};

struct ListB {                                     // argument of fn_8041A704
    char p0[0x24];
    Tm** arr;
    long n28;
};

struct ListC {                                     // argument of fn_8041A7D4
    char p0[0x14];
    Tm* e14;
};

struct NewObj { void* vptr; long rc; unsigned long w8; };   // 0xc-byte object of fn_8041A974

extern void* (*lbl_8054DA18)(unsigned long, long); // Magma operator new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                // Magma operator delete hook (called through a pointer)
extern char lbl_80544948[0x30];                    // allocator object of the new hook (first word passed)
extern unsigned char __files[];                    // MSL file table (stderr at +0xA0)
extern char lbl_804A040C[];                        // "vector length error"
extern char lbl_804A0420[];                        // vtable of the Timing class (vptr = its address)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497398[];   // vtables of NewObj
extern char lbl_8054C860[0x1E4];                   // class descriptor of the Timing class
extern void* lbl_80551478;                         // small global (returned by fn_8041A850)
extern unsigned long lbl_80551288;                 // default value of fn_8041AA2C
extern unsigned char lbl_8053F3F0[0x1C];           // flag object: byte at +8 selects the pool allocator

extern "C" {
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
void fn_802A5A10(void* p);                         // operator delete
void fn_803A12E0(void);                            // length_error: fprintf(stderr, ...) + abort
void fn_8041B04C(void* self);                      // Timing base constructor
void fn_803D0608(void* self, long del);            // base destructor of the Timing class
void* fn_80400B98(void);                           // pool allocator of the 0xc-byte objects
unsigned long fn_803F8624(void* list);             // count of a list
Tm* fn_803F862C(void* list, unsigned long i);      // element i of a list
void fn_8041A52C(Seq* self, long n, unsigned char* out);
}

// NONMATCHING: 92.2% the original materialises &t after the compare (pointer select order)
// 0x8041A2AC: n-th step of a capacity sequence (return value = cap + max(t, n) or the constant 0x0CCCCCCC)
extern "C" unsigned long fn_8041A2AC(Seq* self, unsigned long n) {
    unsigned long w = self->cap;
    if (n > 0xCCCCCCCul - w) fn_803A12E0();
    if (w < 0x04444444ul) {
        unsigned long t = 3 * (w + 1) / 5;
        unsigned long* pm = &t;
        if (t < n) pm = &n;
        return w + *pm;
    }
    if (w < 0x08888888ul) {
        unsigned long t = (w + 1) / 2;
        unsigned long* pm = &t;
        if (t < n) pm = &n;
        return w + *pm;
    }
    return 0x0CCCCCCCul;
}

// NONMATCHING: 94.8% the redundant null test on the record pointer is kept, cr1 reuse differs in the release
// 0x8041A384: destructor of Seq: releases the live records from the top, frees the data, deletes when del > 0
extern "C" Seq* fn_8041A384(Seq* self, short del) {
    if (self) {
        Rec* lo = (Rec*)((char*)self->data + self->head * 0x14);
        Rec* p = (Rec*)((char*)lo + self->count * 0x14);
        while (p > lo) {
            p = (Rec*)((char*)p - 0x14);
            if (p) {
                RefObj** pr = &p->ref;
                if (pr) {
                    RefObj* o = *pr;
                    if (o) {
                        if (o->rc <= 1) o->v0(1);
                        else o->rc = o->rc - 1;
                    }
                }
            }
        }
        self->count = 0;
        if (self && self->data) {
            unsigned char sp8 = 0;
            fn_8041A52C(self, 0, &sp8);
            lbl_8054DA1C(self->data);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// NONMATCHING: 91.4% fprintf argument evaluation order (the string address is computed first in the original)
// 0x8041A4A8: reserve(n): allocates n records (length error above 0x0CCCCCCC)
extern "C" void fn_8041A4A8(Seq* self, unsigned long n) {
    if (n > 0xCCCCCCCul) {
        fprintf((void*)(__files + 0xA0), lbl_804A040C);
        abort();
    }
    self->data = (Rec*)lbl_8054DA18(n * 0x14, *(long*)lbl_80544948);
    self->cap = n;
}

// NONMATCHING: 91.4% cr1 reuse of the object null test after the refcount compare (branch layout)
// 0x8041A52C: pops n records from the top of Seq (the third argument is unused)
extern "C" void fn_8041A52C(Seq* self, long n, unsigned char* out) {
    Rec* p = (Rec*)((char*)self->data + self->count * 0x14);
    self->count = self->count - n;
    while (n != 0) {
        p = (Rec*)((char*)p - 0x14);
        if (p) {
            RefObj** pr = &p->ref;
            if (pr) {
                RefObj* o = *pr;
                if (o) {
                    if (o->rc <= 1) o->v0(1);
                    else o->rc = o->rc - 1;
                }
            }
        }
        n = n - 1;
    }
}

// NONMATCHING: 99.5% induction variables of the element loop are swapped in the original (index before offset)
// 0x8041A5DC: virtual call slot 3 on self, then slot 4 (with self) on the list's extra object and each list element
extern "C" void fn_8041A5DC(Tm* self, ListA* arg) {
    self->v3();
    Tm* e = arg->e58;
    if (e) e->v4(self);
    for (long i = 0; i < arg->n14; i++) arg->arr10[i]->v4(self);
}

// 0x8041A68C: calls slot 4 (with self) on every element of the list (count and element by fn_803F8624/fn_803F862C)
extern "C" void fn_8041A68C(void* self, void* list) {
    for (unsigned long i = 0; i < fn_803F8624(list); i++) {
        fn_803F862C(list, i)->v4(self);
    }
}

// NONMATCHING: 99.4% induction variables of the element loop are swapped in the original (index before offset)
// 0x8041A704: virtual slot 56 on self, then slot 4 (with self) on each element of the list
extern "C" void fn_8041A704(Tm* self, ListB* arg) {
    self->v56();
    for (long i = 0; i < arg->n28; i++) arg->arr[i]->v4(self);
}

// 0x8041A794 / 0x8041A7A4 / 0x8041A7C4: tail calls of slot 19 (identical bodies)
extern "C" void fn_8041A794(Tm* self) { self->v19(); }
extern "C" void fn_8041A7A4(Tm* self) { self->v19(); }
// 0x8041A7B4: tail call of slot 22
extern "C" void fn_8041A7B4(Tm* self) { self->v22(); }
extern "C" void fn_8041A7C4(Tm* self) { self->v19(); }

// 0x8041A7D4: slot 56 on self, then slot 4 (with self) on arg->e14
extern "C" void fn_8041A7D4(Tm* self, ListC* arg) {
    self->v56();
    arg->e14->v4(self);
}

// 0x8041A830 / 0x8041A840: tail calls of slots 36 / 38
extern "C" void fn_8041A830(Tm* self) { self->v36(); }
extern "C" void fn_8041A840(Tm* self) { self->v38(); }

// 0x8041A850: the global object pointer
extern "C" void* fn_8041A850() { return lbl_80551478; }

// 0x8041A858: constructor of the Timing class: base constructor, vptr, w18 = 0
extern "C" Tm* fn_8041A858(Tm* self) {
    fn_8041B04C(self);
    *(void**)self = (void*)lbl_804A0420;
    self->w18 = 0;
    return self;
}

// 0x8041A89C: scalar deleting destructor (base destructor fn_803D0608, delete hook through a pointer when del > 0)
extern "C" void* fn_8041A89C(void* self, short del) {
    if (self) {
        fn_803D0608(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8041A908: getter of w18
extern "C" unsigned long fn_8041A908(Tm* self) { return self->w18; }

// 0x8041A910: setter of w18
extern "C" void fn_8041A910(Tm* self, unsigned long v) { self->w18 = v; }

// 0x8041A918: deleting destructor without a base call (operator delete when del > 0)
extern "C" void* fn_8041A918(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x8041A95C / 0x8041A968: address of the class descriptor
extern "C" void* fn_8041A95C() { return lbl_8054C860; }
extern "C" void* fn_8041A968() { return lbl_8054C860; }

// 0x8041A974: makes a 0xc-byte refcounted object (pool or new hook), stores it in *out and takes a reference
extern "C" void fn_8041A974(NewObj** out, Tm* self) {
    NewObj* o;
    if (lbl_8053F3F0[8] != 0) o = (NewObj*)fn_80400B98();
    else o = (NewObj*)lbl_8054DA18(0xc, 0);
    if (o) {
        o->vptr = (void*)lbl_80497488;
        o->rc = 0;
        o->vptr = (void*)lbl_8049C9E0;
        o->vptr = (void*)lbl_80497398;
        o->w8 = self->w18;
    }
    *out = o;
    if (o) o->rc = o->rc + 1;
}

// NONMATCHING: 94.0% layout of the ternary (default value loaded on the fall-through path in the original)
// 0x8041AA2C: w18 = first word of arg->v8() (lbl_80551288 when that is null)
extern "C" void fn_8041AA2C(Tm* self, Tm* arg) {
    void* p = arg->v8();
    self->w18 = p ? *(unsigned long*)p : lbl_80551288;
}

// NONMATCHING: 96.4% an extra dead test of self (same pointer) that the original keeps
// 0x8041AA80: scalar deleting destructor (same shape as fn_8041A89C)
extern "C" void* fn_8041AA80(void* self, short del) {
    if (self) {
        fn_803D0608(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
