// Magma widget TU (packet D0667), 0x803CB6E0-0x803CBE14, speed mode (default "magma" profile, no mode include).
// Object with a vector of longs at +0x54 (data/size/cap), an array of element pointers at +0x24, a vtable at
// lbl_8049AAC8 (virtual slot N at vptr + 8 + 4N, so offset 0x60 is slot 22), a value-vector assign helper,
// a deleting destructor and a factory for a 12-byte object with three vtable stores.

struct MgmVec { unsigned long* data; unsigned long size; unsigned long cap; };
struct MgmW {                       // object with vtable lbl_8049AAC8
    void* vptr;                     // 0x00
    char p04[0x14];                 // 0x04
    unsigned short h18;             // 0x18
    char p1a[0x0a];                 // 0x1a
    void** arr24;                   // 0x24
    unsigned long n28;              // 0x28
    char p2c[0x18];                 // 0x2c
    unsigned long v44;              // 0x44
    unsigned long v48;              // 0x48
    unsigned char flag4c;           // 0x4c
    char p4d[7];                    // 0x4d
    MgmVec vec;                     // 0x54
};
struct MgmE {                       // element of MgmW::arr24
    void* vptr;                     // 0x00
    char p04[0x10];                 // 0x04
    void* obj14;                    // 0x14
    void** arr18;                   // 0x18
    unsigned long n1c;              // 0x1c
};

struct VIface {  // virtual slot N is at vptr + 8 + 4N (2 header words); names are the slot numbers
    virtual void g0();
    virtual void* f1(unsigned long a);
    virtual void g2();
    virtual void g3();
    virtual void g4();
    virtual void g5();
    virtual void g6();
    virtual void g7();
    virtual void* f8();
    virtual void g9();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void f15(unsigned long a, unsigned long b);
    virtual void g16();
    virtual void g17();
    virtual void g18();
    virtual void g19();
    virtual void f20(unsigned long a, unsigned long b);
    virtual void g21();
    virtual void* f22(unsigned long a);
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
    virtual void g35();
    virtual void g36();
    virtual void g37();
    virtual void g38();
    virtual void g39();
    virtual void g40();
    virtual unsigned long f41();
    virtual void g42();
    virtual void g43();
    virtual void g44();
    virtual void g45();
};


extern unsigned long lbl_805510E8;
extern unsigned long lbl_80551278;
extern unsigned long lbl_80550FF8;
extern long lbl_80448A70[];
extern char lbl_8049AAC8[];
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497434[];
extern char lbl_805429C0[];
extern unsigned char lbl_8053F444[];
extern void (*lbl_8054DA1C)(void*);          // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook

extern "C" {
void fn_803C9040(void*);
void fn_803C92AC(void*);
void fn_803A0C0C(void*, void*, unsigned char*);
void fn_803A0DE0(void*, long);
void fn_803C97D8(void*, unsigned long, unsigned long);
void fn_803C9874(void*, unsigned long, unsigned long, long);
void* fn_803A11A0(void*, unsigned long);
void fn_803CC0E8(void*, unsigned long, void*);
void fn_802A5A10(void*);
void* fn_80400B98(void*);
unsigned long fn_803CBD54(MgmW*, unsigned long);
void fn_803CBA48(MgmVec*, unsigned long*, unsigned long*, unsigned char*);
void* memmove(void*, const void*, unsigned long);
}

// 0x803CB6E0: returns the value of lbl_805510E8
extern "C" unsigned long fn_803CB6E0() { return lbl_805510E8; }

// vector push_back on a long vector: fast path stores at size, slow path calls the reallocating helper
static inline void MgmVec_push(MgmVec* v, long* val, unsigned char* flag) {
    if (v->size < v->cap) {
        unsigned long i = v->size;
        v->size = i + 1;
        v->data[i] = *val;
    } else {
        *flag = 0;
        fn_803A0C0C(v, val, flag);
    }
}

// NONMATCHING: 95.5% vector push fast path: the original keeps the old size in r3 and computes the index from the new size (subi), register allocation differs
// 0x803CB6E8: constructor (base ctor, vtable, empty vector filled with 0,10,20,30,40,50)
extern "C" void* fn_803CB6E8(void* self) {
    MgmW* o = (MgmW*)self;
    fn_803C9040(self);
    o->vptr = lbl_8049AAC8;
    MgmVec* v = &o->vec;
    v->data = 0;
    v->size = 0;
    v->cap = 0;
    long v0, v1, v2, v3, v4, v5;
    unsigned long f0, f1, f2, f3, f4, f5;
    v0 = lbl_80448A70[0];
    MgmVec_push(&o->vec, &v0, (unsigned char*)&f0);
    v1 = lbl_80448A70[1];
    MgmVec_push(&o->vec, &v1, (unsigned char*)&f1);
    v2 = lbl_80448A70[2];
    MgmVec_push(&o->vec, &v2, (unsigned char*)&f2);
    v3 = lbl_80448A70[3];
    MgmVec_push(&o->vec, &v3, (unsigned char*)&f3);
    v4 = lbl_80448A70[4];
    MgmVec_push(&o->vec, &v4, (unsigned char*)&f4);
    v5 = lbl_80448A70[5];
    MgmVec_push(&o->vec, &v5, (unsigned char*)&f5);
    return self;
}

// 0x803CB928: scalar deleting destructor (base destructor, then delete hook when del > 0)
extern "C" void* fn_803CB928(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) fn_803A0DE0(self, 0);
            }
        }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803CB9A0 / 0x803CB9C0: tail call of virtual slot 22 of the second argument, first argument passed on
extern "C" void* fn_803CB9A0(void* a, void* obj) {
    return ((VIface*)obj)->f22((unsigned long)a);
}
extern "C" void* fn_803CB9C0(void* a, void* obj) {
    return ((VIface*)obj)->f22((unsigned long)a);
}

// 0x803CB9BC / 0x803CB9DC: empty functions
extern "C" void fn_803CB9BC() {}
extern "C" void fn_803CB9DC() {}

// 0x803CB9E0: assign the vector of 'other' to the vector of 'self'
extern "C" void fn_803CB9E0(void* self, void* other) {
    MgmW* a = (MgmW*)self;
    MgmW* b = (MgmW*)other;
    fn_803C92AC(self);
    if (&a->vec != &b->vec) {
        unsigned long* first = b->vec.data;
        unsigned long* last = b->vec.data + b->vec.size;
        unsigned char flag = 0;
        fn_803CBA48(&a->vec, first, last, &flag);
    }
}

// 0x803CBA48: vector range assign (element count n = last - first; grows through fn_803A11A0/fn_803CC0E8)
extern "C" void fn_803CBA48(MgmVec* v, unsigned long* first, unsigned long* last, unsigned char* flag) {
    unsigned long n = last - first;
    if (n > v->cap) fn_803CC0E8(v, n, fn_803A11A0(v, n - v->cap));
    memmove(v->data, first, (((char*)last - (char*)first) / 4) * 4);
    v->size = n;
}

// NONMATCHING: 93.0% prologue uses _savegpr_24 in the original (the magma profile's -use_lmw_stmw emits stmw) and loop register allocation differs
// 0x803CBAE0: notification over the element array (flag-guarded)
extern "C" void fn_803CBAE0(MgmW* self, unsigned long a, unsigned long b) {
    if (a == 0) {
        if (b != 0) {
            self->flag4c = 0;
            long count = self->n28;
            for (long i = 0; i < count; i++) {
                MgmE* e = (MgmE*)self->arr24[i];
                ((VIface*)e->obj14)->f20(0, 1);
            }
        } else {
            fn_803C97D8(self, 0, 0);
        }
        return;
    }
    if (self->flag4c == a) return;
    self->flag4c = 1;
    unsigned long r28 = self->v44;
    unsigned long r29 = fn_803CBD54(self, r28);
    long r27 = self->n28;
    long r24 = 0;
    unsigned long r30 = 0;
    unsigned long r25 = lbl_80550FF8;
    for (; r24 < r27; r24++, r30 += 4) {
        MgmE* e = (MgmE*)self->arr24[r24];
        long n = e->n1c;
        for (long k = 0; k < n; k++) {
            MgmW* f = (MgmW*)e->arr18[k];
            unsigned long prod = (unsigned long)f->h18 * (unsigned long)self->h18;
            if (r28 <= prod && (r28 == r29 || prod < r29)) {
                ((VIface*)e->obj14)->f20(1, 1);
                break;
            }
        }
        if (e->n1c == 0) {
            void* o = e->obj14;
            void* x = o ? ((VIface*)o)->f1(r25) : 0;
            if (x) {
                unsigned long y = ((VIface*)x)->f41();
                if (r28 <= y && (r28 == r29 || y < r29)) {
                    ((VIface*)e->obj14)->f20(1, 1);
                    return;
                }
            }
        }
    }
}

// 0x803CBCB8: store a scaled value of the vector, notify a virtual when it changed
extern "C" void fn_803CBCB8(MgmW* self, unsigned long idx, unsigned long p5, unsigned long p6) {
    unsigned long e = self->vec.data[idx];
    unsigned long r31 = e * (unsigned long)self->h18;
    if (r31 != self->v44 && p6 != 0) {
        self->v44 = r31;
        self->v48 = (unsigned long)-1;
        ((VIface*)self)->f15(1, 1);
    }
    fn_803C9874(self, r31, p5, 1);
}

// NONMATCHING: 96.0% one extra nop before the loop body (the original has none)
// 0x803CBD54: smallest scaled vector value above 'limit' (or 'limit' when none)
extern "C" unsigned long fn_803CBD54(MgmW* self, unsigned long limit) {
    unsigned long best = limit;
    int found = 0;
    unsigned long n = self->vec.size;
    for (unsigned long i = 0; i < n; i++) {
        unsigned long e = self->vec.data[i];
        unsigned long x = e * (unsigned long)self->h18;
        if (x > limit) {
            if (!found) {
                best = x;
                found = 1;
            } else if (x < best) {
                best = x;
            }
        }
    }
    return best;
}

// 0x803CBDB8: deleting-style destructor helper (operator delete when del > 0)
extern "C" void* fn_803CBDB8(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803CBDFC / 0x803CBE08: address of lbl_805429C0
extern "C" char* fn_803CBDFC() { return lbl_805429C0; }
extern "C" char* fn_803CBE08() { return lbl_805429C0; }

// 0x803CBE14: creates a 12-byte object for element 'item' (index from its virtual 0x28) and stores it in *out
extern "C" void fn_803CBE14(void** out, MgmW* owner, void* item) {
    void* p = ((VIface*)item)->f8();
    unsigned long idx;
    if (p == 0) idx = lbl_80551278;
    else idx = *(unsigned long*)p;
    void* obj;
    if (lbl_8053F444[8]) {
        obj = fn_80400B98(lbl_8053F444);
    } else {
        obj = lbl_8054DA18(12, 0);
    }
    if (obj) {
        unsigned long v = owner->vec.data[idx];
        *(void**)obj = lbl_80497488;
        ((unsigned long*)obj)[1] = 0;
        *(void**)obj = lbl_8049C9E0;
        *(void**)obj = lbl_80497434;
        ((unsigned long*)obj)[2] = v;
    }
    *out = obj;
    if (obj) ((unsigned long*)obj)[1] += 1;
}
