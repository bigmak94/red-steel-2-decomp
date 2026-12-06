// Magma widget container class (packet D0626, speed mode = the default "magma" profile).
// Object layout (from the asm): +0 vptr, +0x10/+0x1c/+0x28/+0x34/+0x5c = MgmPVec members (data, size, cap),
// +0x40 second vptr, +0x44..+0x4a shorts, +0x4c/+0x54/+0x58 object pointers, +0x68 int, +0x6c sub-object.

// vector of pointers to refcounted objects (refcount at +4 for the plain pointer vectors)
struct MgmPVec { void** data; unsigned long size; unsigned long cap; };

struct W803 {
    void* vptr;                 // 0x00
    char pad4[0xc];             // 0x04
    MgmPVec v10;                // 0x10
    MgmPVec v1c;                // 0x1c
    MgmPVec v28;                // 0x28
    MgmPVec v34;                // 0x34
    void* vptr2;                // 0x40
    short s44, s46, s48, s4a;   // 0x44..0x4a
    void* p4c;                  // 0x4c
    void* p50;                  // 0x50
    void* p54;                  // 0x54
    void* p58;                  // 0x58
    MgmPVec v5c;                // 0x5c
    long i68;                   // 0x68
    char m6c[0x10];             // 0x6c sub-object
};

extern char lbl_80499088[];                  // vtable of the class (first vptr)
extern char lbl_804990F8[];                  // vtable of the sub-object at +0x40
extern unsigned long lbl_80550FB8;           // static id
extern unsigned long lbl_80551128;           // static id
extern unsigned long lbl_805511E8;           // static id
extern void* lbl_8054EC90;                   // global handle passed to fn_803ECE84
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma operator new hook (size, allocator object)
extern char lbl_80544948[0x30];              // allocator object of the new hook (its first word is passed)
extern void (*lbl_8054DA1C)(void*);          // Magma operator delete hook
extern char lbl_80498FD0[];                  // error message text
extern char __files[];                       // FILE table (stderr = __files + 0xa0)

// virtual slots of the handled objects (slot = (offset - 8) / 4)
struct VI0 { virtual void* s0(); };
struct VI {
    virtual void s0(long);  virtual long s1(void*);  virtual void s2();    virtual void s3(long);
    virtual long s4(void*); virtual void s5();       virtual void s6();    virtual void s7();
    virtual void s8();      virtual void s9(void*); virtual void s10();    virtual void* s11(long);
};

// virtual slot access: vtable word at byte offset `off` (CodeWarrior: slot = (off - 8) / 4)
#define VC(o, off) (((void**)*(void**)(o))[(off) / 4])

extern "C" {
int fprintf(void*, const char*, ...);
void abort();
void fn_803A12E0();
void fn_8039E114(void* self, long a);
void fn_8039E1FC(void* vec, long del);
void fn_803AD1F8(MgmPVec* v, long n, void** value);
void fn_803AD458(MgmPVec* v, unsigned long n, unsigned char* flag);
void fn_8040593C(void* self);
void fn_803A1D40(void* p);
void fn_804023B0(void* p, long a, long b, long c, long d);
void* fn_803EA0CC();
void** fn_803A0C58(MgmPVec* v, void** pos, unsigned char* flag);
void fn_803A0C0C(MgmPVec* v, void* x, unsigned char* flag);
void fn_803A0DE0(void* p, long a);
void fn_803AA6B8(void* p, long a);
void fn_803AEB2C(void* p, long a);
void fn_80405980(void* p, long a);
void fn_803AE938(void* p, unsigned long n, unsigned char* flag);
void fn_803AE8EC(void* p, void** src, unsigned char* flag);
void fn_803ECE84(void* p);
void fn_80402454(void* p, void* x, long a);
void fn_80404504(unsigned long* out, void* key);
void* fn_803ADD7C(void* self, void* key);
void fn_8038F8CC(void* p, long a);
}

// 0x803AD1AC: clear-and-append one element (fn_803AD1F8 with n = 1)
extern "C" void fn_803AD1AC(void* self, void** value) {
    fn_8039E114(self, 1);
    fn_803AD1F8((MgmPVec*)self, 1, value);
}

// 0x803AD1F8: insert n copies of *value at the end of the pointer vector (always reallocates, see notes)
// NONMATCHING: 90.8% copy-down counter is a plain register (original uses mtctr/bdnz) and the dead stack slots at 0x24/0x28 are not reproduced; `s` is volatile to get the original's stack spill; logic verified
extern "C" void fn_803AD1F8(MgmPVec* v, long n, void** value) {
    MgmPVec tmp;
    tmp.data = 0;
    tmp.size = 0;
    tmp.cap = 0;
    unsigned long cap = v->cap;
    unsigned long extra = v->size + n - cap;
    if (extra > 0x3FFFFFFF - cap) fn_803A12E0();
    unsigned long g2, g;
    unsigned long newcap;
    if (cap < 0x15555555) {
        g = (cap + 1) * 3 / 5;
        unsigned long* pm = &g;
        if (g < extra) pm = &extra;
        newcap = cap + *pm;
    } else if (cap < 0x2AAAAAAA) {
        g2 = (cap + 1) / 2;
        unsigned long* pm = &g2;
        if (g2 < extra) pm = &extra;
        newcap = cap + *pm;
    } else {
        newcap = 0x3FFFFFFF;
    }
    unsigned char flag = 0;
    fn_803AD458(&tmp, newcap, &flag);

    volatile unsigned long s = v->size;
    void** p = tmp.data + s + tmp.size;
    for (long i = 0; i != n; i++) {
        if (p) {
            *p = *value;
            if (*p) ((unsigned long*)*p)[1]++;
        }
        p++;
        tmp.size++;
    }

    void** src = v->data + s;
    void** dst = tmp.data + s;
    unsigned long cnt = ((unsigned long)(src + 0) + 3 - (unsigned long)v->data) >> 2;
    if (src > v->data) {
        unsigned long c = cnt;
        do {
            src--;
            dst--;
            if (dst) {
                *dst = *src;
                if (*dst) ((unsigned long*)*dst)[1]++;
            }
            s--;
            tmp.size++;
        } while (--c != 0);
    }

    unsigned long tc = v->cap; v->cap = tmp.cap; tmp.cap = tc;
    void** td = v->data; v->data = tmp.data; tmp.data = td;
    unsigned long ts = v->size; v->size = tmp.size; tmp.size = ts;
    fn_8039E1FC(&tmp, -1);
}

// 0x803AD458: allocate a pointer array of n elements (vec->data, vec->cap); size untouched
// NONMATCHING: 98.2% argument order of the fprintf call (the original evaluates the message address first)
extern "C" void fn_803AD458(MgmPVec* v, unsigned long n, unsigned char* flag) {
    if (n > 0x3FFFFFFF) {
        char* msg = lbl_80498FD0 + 0x39;
        fprintf(__files + 0xa0, msg);
        abort();
    }
    v->data = (void**)lbl_8054DA18(n * 4, *(long*)lbl_80544948);
    v->cap = n;
}

// 0x803AD4E0: static id
extern "C" unsigned long fn_803AD4E0() { return lbl_80550FB8; }

// 0x803AD4E8: constructor (base ctor, members, sub-object, virtual call on the handle)
// NONMATCHING: 96.6% the original clears the two vector sizes as load + subf r0,r0,r0 + store; volatile reads
// approximate it (the subtract itself is folded away)
extern "C" W803* fn_803AD4E8(W803* self) {
    fn_8040593C(self);
    self->vptr = lbl_80499088;
    fn_803A1D40(&self->v10);
    fn_803A1D40(&self->v1c);
    self->v28.data = 0;
    self->v28.size = 0;
    self->v28.cap = 0;
    fn_803A1D40(&self->v34);
    self->vptr2 = lbl_804990F8;
    self->p50 = 0;
    fn_803A1D40(&self->v5c);
    self->i68 = -1;
    fn_804023B0(self->m6c, 0, 0, 0, 0);
    self->s44 = 0x280;
    self->s46 = 0x1E0;
    self->s48 = 0;
    self->s4a = 0;
    { unsigned long t = *(volatile unsigned long*)&self->v10.size; self->v10.size = t - t; }
    { unsigned long t = *(volatile unsigned long*)&self->v1c.size; self->v1c.size = t - t; }
    self->p54 = 0;
    self->p58 = 0;
    void* o = fn_803EA0CC();
    self->p4c = ((VI*)o)->s11(1);
    return self;
}

// 0x803AD5E0: deleting destructor of a leaf class (no base call): delete hook when del > 0
extern "C" void* fn_803AD5E0(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803AD630: deleting destructor of the container class (releases the four pointer vectors, members, base)
// NONMATCHING: 96.5% prologue uses stmw instead of _savegpr_27 and the loop registers are swapped
extern "C" void* fn_803AD630(W803* self, short del) {
    if (self) {
        self->vptr = lbl_80499088;
        void** it = self->v10.data;
        while (it != self->v10.data + self->v10.size) {
            void* r27 = *it;
            unsigned char flag = 0;
            it = fn_803A0C58(&self->v10, it, &flag);
            if (r27) ((VI*)r27)->s3(1);
        }
        it = self->v1c.data;
        while (it != self->v1c.data + self->v1c.size) {
            void* r27 = *it;
            unsigned char flag = 0;
            it = fn_803A0C58(&self->v1c, it, &flag);
            if (r27) ((VI*)r27)->s3(1);
        }
        it = self->v5c.data;
        while (it != self->v5c.data + self->v5c.size) {
            void* r27 = *it;
            unsigned char flag = 0;
            it = fn_803A0C58(&self->v5c, it, &flag);
            if (r27) ((VI*)r27)->s3(1);
        }
        unsigned char flag = 0;
        fn_803AE938(&self->v28, self->v28.size, &flag);
        fn_803ECE84(lbl_8054EC90);
        it = self->v34.data;
        while (it != self->v34.data + self->v34.size) {
            void* r27 = *it;
            unsigned char f8 = 0;
            it = fn_803A0C58(&self->v34, it, &f8);
            void* p = *(void**)((char*)r27 + 0xc);
            if (p) ((VI*)p)->s3(1);
            if (r27) {
                fn_8038F8CC(r27, 0);
                if (r27) lbl_8054DA1C(r27);
            }
        }
        if (self->p54) ((VI*)self->p54)->s3(1);
        if (self->p58) ((VI*)self->p58)->s3(1);
        if (self->p4c) ((VI*)self->p4c)->s0(1);
        {
            void* p = self->m6c;
            if (p) { if (p) { if (p) { if (p) fn_803AA6B8(p, 0); } } }
        }
        {
            void* p = &self->v5c;
            if (p) { if (p) { if (p) { if (p) { if (p) fn_803A0DE0(p, 0); } } } }
        }
        {
            void* p = &self->v34;
            if (p) { if (p) { if (p) { if (p) { if (p) fn_803A0DE0(p, 0); } } } }
        }
        {
            void* p = &self->v28;
            if (p) { if (p) { if (p) fn_803AEB2C(p, 0); } }
        }
        {
            void* p = &self->v1c;
            if (p) { if (p) { if (p) { if (p) { if (p) fn_803A0DE0(p, 0); } } } }
        }
        {
            void* p = &self->v10;
            if (p) { if (p) { if (p) { if (p) { if (p) fn_803A0DE0(p, 0); } } } }
        }
        if (self) fn_80405980(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803AD9AC: dispatch on a key: a flagged key (sign bit) takes the pointer at +8, else the key address + 1
extern "C" long fn_803AD9AC(W803* self, unsigned long* k) {
    void* o = self->p4c;
    void* arg;
    if ((*k >> 31) == 0) arg = (char*)k + 1;
    else arg = ((void**)k)[2];
    return ((VI*)o)->s1(arg);
}

// 0x803AD9DC..0x803AD9F4: short getters
extern "C" short fn_803AD9DC(W803* self) { return self->s44; }
extern "C" short fn_803AD9E4(W803* self) { return self->s46; }
extern "C" short fn_803AD9EC(W803* self) { return self->s48; }
extern "C" short fn_803AD9F4(W803* self) { return self->s4a; }

// 0x803AD9FC: tail virtual call obj->slot4(self)
extern "C" long fn_803AD9FC(void* self, void* obj) {
    return ((VI*)obj)->s4(self);
}

// 0x803ADA18: empty virtual slot
extern "C" void fn_803ADA18() {}

// 0x803ADA1C: tail virtual call obj->slot4(self) (same as fn_803AD9FC)
extern "C" long fn_803ADA1C(void* self, void* obj) {
    return ((VI*)obj)->s4(self);
}

// 0x803ADA38: empty virtual slot
extern "C" void fn_803ADA38() {}

// 0x803ADA3C: size of the +0x5c vector
extern "C" unsigned long fn_803ADA3C(W803* self) { return self->v5c.size; }

// 0x803ADA44: element idx of the +0x5c vector
extern "C" void* fn_803ADA44(W803* self, unsigned long idx) { return self->v5c.data[idx]; }

// 0x803ADA54: append an object to the +0x5c vector, then the object's virtual calls and a registration
// NONMATCHING: 96.9% stack slots of the object and the flag are swapped; the append index is computed from the old size
extern "C" void fn_803ADA54(W803* self, void* obj) {
    void* o = obj;
    if (self->v5c.size < self->v5c.cap) {
        unsigned long old = self->v5c.size;
        self->v5c.size = old + 1;
        self->v5c.data[old] = o;
    } else {
        unsigned char flag = 0;
        fn_803A0C0C(&self->v5c, &o, &flag);
    }
    ((VI*)o)->s9(self);
    void* r = ((VI0*)o)->s0();
    fn_80402454(self->m6c, r, 1);
}

// 0x803ADB04: static id
extern "C" unsigned long fn_803ADB04() { return lbl_80551128; }

// 0x803ADB0C: copy element idx of the +0x28 vector into *out, taking a reference
extern "C" void fn_803ADB0C(void** out, W803* src, unsigned long idx) {
    void* e = src->v28.data[idx];
    *out = e;
    if (e) ((unsigned long*)e)[4]++;
}

// 0x803ADB34: append *src to the +0x28 vector, then the object's virtual calls and a registration
// NONMATCHING: 0% not yet compared
extern "C" void fn_803ADB34(W803* self, void** src) {
    if (self->v28.size < self->v28.cap) {
        void** p = self->v28.data + self->v28.size;
        if (p) {
            *p = *src;
            if (*p) ((unsigned long*)*p)[4]++;
        }
        self->v28.size++;
    } else {
        unsigned char flag = 0;
        fn_803AE8EC(&self->v28, src, &flag);
    }
    ((VI*)*src)->s9(self);
    void* r = ((VI0*)*src)->s0();
    fn_80402454(self->m6c, r, 1);
}

// 0x803ADC0C: static id
extern "C" unsigned long fn_803ADC0C() { return lbl_805511E8; }

// 0x803ADC14: find by id: the widget's own lookup first, else a scan of the +0x28 vector for an element with id at +8
// NONMATCHING: 99.4% the scan end and the id are swapped between r4 and r5
extern "C" void* fn_803ADC14(W803* self, void* key) {
    void* r = fn_803ADD7C(self, key);
    if (r) return r;
    unsigned long id;
    fn_80404504(&id, key);
    void** end = self->v28.data + self->v28.size;
    void** p = self->v28.data;
    while (p != end) {
        void* e = *p;
        if (((unsigned long*)e)[2] == id) return e;
        p++;
    }
    return 0;
}
