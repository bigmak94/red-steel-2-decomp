#pragma use_lmw_stmw off
#pragma function_align 4
// Magma "Action" TU (packet D0597, speed mode = default "magma" profile, no include).
// 0x803A0E64-0x803A15D4: a single-id QueryInterface, a vector<4-byte> helper set (begin/size/capacity with
// MSL-style growth and a split buffer), the length_error/allocation helpers, a deleting destructor pair and
// the static initialiser of the TU (class descriptor + two registrar objects).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct Vec4 {                                      // vector of 4-byte elements: data, size, capacity
    unsigned long* data;
    unsigned long size;
    unsigned long cap;
};

struct Split {                                     // split buffer used by the growth path (begin, end, cap, ...)
    unsigned long* data;
    unsigned long size;
    unsigned long cap;
    void* ref;
    unsigned long oldsize;
};

extern unsigned long lbl_80550F38;                 // class id compared by fn_803A0E64
extern void (*lbl_8054DA1C)(void*);                // Magma operator delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma operator new hook (size, flags)
extern char lbl_80544948[0x30];                    // allocator object of the new hook (its first word is passed)
extern char lbl_80498134[];                        // "vector length error" string (and the class name base)
extern unsigned char __files[];                    // MSL file table (stderr at +0xA0)
extern char lbl_80498120[], lbl_80498114[];        // registrar vptrs
extern char lbl_8053F6F8[], lbl_8053F704[];        // __register_global_object chain nodes
extern void* lbl_8054EBD0;                         // registrar object (vptr only), sda
extern char lbl_8053F710[0x10];                    // second registrar object (0x10 bytes), its vptr at +0
extern ClassDesc lbl_8053F6E0;                     // static class descriptor of this TU

extern "C" {
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
void* memmove(void* dst, const void* src, unsigned long n);
void* memcpy(void* dst, const void* src, unsigned long n);
void* memset(void* dst, int c, unsigned long n);
void fn_802A5A10(void* p);                         // operator delete
void fn_804012AC(void*);                           // registrar base constructor
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_80402030(void*);                           // per-level registration step
void fn_804008CC(void* self, long del);            // base destructor of the 0x10-byte object
void fn_8040085C(void* obj, long size, long count, void* ctor, void* dtor);   // array constructor
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_803A12E0(void);                            // length_error: fprintf(stderr, ...) + abort
void* fn_803A131C(Split* s, short del);            // split buffer destructor
void fn_803A139C(Split* s, unsigned long n, void*); // split buffer allocation (n elements)
void* fn_803A1560(void* self, short del);
void* fn_803A14F4(void* self, short del);
}

// 0x803A0E64: QueryInterface by class id (this or 0)
extern "C" void* fn_803A0E64(void* self, unsigned long id) {
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A0E78: empty function
extern "C" void fn_803A0E78(void) {
}

#pragma push
#pragma opt_propagation off
// 0x803A0E7C: relocation helper. Moves the first `index` elements of the old buffer to the front of this
// vector, leaves a gap of `count` elements at `index`, moves the rest behind it, frees the old buffer
// (if any) and returns the position of the gap.
// NONMATCHING: 99.0% register assignment of the start address, index offset and prefix size.
extern "C" void* fn_803A0E7C(Vec4* v, unsigned long* old, unsigned long index, unsigned long count) {
    if (old) {
        unsigned long* start = v->data;
        unsigned long nb = (old + index) - old;
        memmove(start, old, nb * sizeof(*old));
        unsigned long* dst = start + nb;
        dst += count;
        unsigned long* src = old + index;
        unsigned long* end = old + v->size;
        memmove(dst, src, (end - src) * sizeof(*old));
        lbl_8054DA1C(old);
    }
    v->size += count;
    return v->data + index;
}

// 0x803A0F38: append `n` copies of *value; the buffer is always reallocated (MSL growth), the old elements
// are moved to the new buffer and the old buffer is released through the split buffer destructor.
extern "C" void fn_803A0F38(Vec4* v, unsigned long n, const unsigned long* value) {
    Split s;
    unsigned long need;
    unsigned long b;
    unsigned long a;
    unsigned long cap;
    unsigned char flag;
    unsigned long* fill;
    unsigned long count;
    unsigned long* old;
    unsigned long bytes;
    unsigned long newcap;
    unsigned long* p;

    s.data = 0;
    s.size = 0;
    s.cap = 0;
    s.ref = &v->cap;
    s.oldsize = 0;

    cap = v->cap;
    need = v->size + n - cap;
    if (need > 0x3FFFFFFF - cap) fn_803A12E0();
    if (cap < 0x15555555) {
        a = ((cap + 1) * 4 - (cap + 1)) / 5;
        p = (a < need) ? &need : &a;
        newcap = cap + *p;
    } else if (cap < 0x2AAAAAAA) {
        b = (cap + 1) >> 1;
        p = (b < need) ? &need : &b;
        newcap = cap + *p;
    } else {
        newcap = 0x3FFFFFFF;
    }
    flag = 0;
    fn_803A139C(&s, newcap, &flag);
    s.oldsize = v->size;
    fill = s.data + s.oldsize + s.size;
    for (unsigned long i = n; i != 0; --i) {
        *fill++ = *value;
    }
    s.size += n;
    old = v->data;
    unsigned long* end = old + v->size;
    count = end - old;
    s.oldsize -= count;
    bytes = count * sizeof(*old);
    memcpy(s.data + s.oldsize, old, bytes);
    memset(old, 0, bytes);
    s.size += count;
    v->size = 0;
    {
        unsigned long c = v->cap;
        v->cap = s.cap;
        s.cap = c;
    }
    {
        unsigned long* d = v->data;
        v->data = s.data;
        s.data = d;
    }
    v->size = s.size;
    s.size = 0;
    fn_803A131C(&s, -1);
}

// 0x803A11A0: growth policy (new capacity for `n` more elements); the larger of the policy and `n` is taken
// through pointers to locals, as the original does
extern "C" unsigned long fn_803A11A0(Vec4* v, unsigned long n) {
    unsigned long a;
    unsigned long b;
    unsigned long sp_n = n;
    unsigned long cap = v->cap;
    unsigned long* p;
    if (n > 0x3FFFFFFF - cap) fn_803A12E0();
    if (cap < 0x15555555) {
        a = ((cap + 1) * 4 - (cap + 1)) / 5;
        p = (a < sp_n) ? &sp_n : &a;
        return cap + *p;
    }
    if (cap < 0x2AAAAAAA) {
        b = (cap + 1) >> 1;
        p = (b < sp_n) ? &sp_n : &b;
        return cap + *p;
    }
    return 0x3FFFFFFF;
}

// 0x803A1278: allocate storage for n elements (no length check of the size, the new array has capacity n)
extern "C" void fn_803A1278(Vec4* v, unsigned long n) {
    if (n > 0x3FFFFFFF) fn_803A12E0();
    v->data = (unsigned long*)lbl_8054DA18(n * 4, *(long*)lbl_80544948);
    v->cap = n;
}

// 0x803A12E0: length_error (no return)
extern "C" void fn_803A12E0(void) {
    const char* message = lbl_80498134;
    fprintf((void*)(__files + 0xA0), message);
    abort();
}

// 0x803A131C: destructor of the split buffer (del > 0: also free the object)
extern "C" void* fn_803A131C(Split* s, short del) {
    if (s) {
        s->size = 0;
        if (s && s->data) {
            s->size = 0;
            lbl_8054DA1C(s->data);
        }
        if (del > 0) fn_802A5A10(s);
    }
    return s;
}

// 0x803A139C: allocation of n elements for the split buffer (the third argument is unused here)
extern "C" void fn_803A139C(Split* s, unsigned long n, void*) {
    if (n > 0x3FFFFFFF) {
        const char* message = lbl_80498134;
        fprintf((void*)(__files + 0xA0), message);
        abort();
    }
    s->data = (unsigned long*)lbl_8054DA18(n * 4, *(long*)lbl_80544948);
    s->cap = n;
}

#pragma pop
// 0x803A1420: static initialiser of the TU (class descriptor, two registrar objects)
extern "C" void fn_803A1420() {
    lbl_8053F6E0.name = lbl_80498134 + 0x14;
    lbl_8053F6E0.idptr = 0;
    lbl_8053F6E0.p8 = 0;
    lbl_8053F6E0.pC = 0;
    lbl_8053F6E0.b10 = 0; lbl_8053F6E0.b11 = 0; lbl_8053F6E0.b12 = 0;
    lbl_8053F6E0.b13 = 0; lbl_8053F6E0.b14 = 0;
    fn_804012AC(&lbl_8054EBD0);
    lbl_8054EBD0 = lbl_80498120;
    fn_80402030(&lbl_8054EBD0);
    __register_global_object(&lbl_8054EBD0, (void*)fn_803A1560, lbl_8053F6F8);
    fn_8040085C(lbl_8053F710, 0x10, 1, 0, 0);
    *(void**)lbl_8053F710 = lbl_80498114;
    __register_global_object(lbl_8053F710, (void*)fn_803A14F4, lbl_8053F704);
}

// 0x803A14F4: deleting destructor of the 0x10-byte object
extern "C" void* fn_803A14F4(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A1560: destructor of the registrar object (deleting when del > 0)
extern "C" void* fn_803A1560(void* self, short del) {
    if (self) {
        fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A15BC / 0x803A15C8: address of the static class descriptor
extern "C" void* fn_803A15BC(void) { return &lbl_8053F6E0; }
extern "C" void* fn_803A15C8(void) { return &lbl_8053F6E0; }
