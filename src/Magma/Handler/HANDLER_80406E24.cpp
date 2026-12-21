// Magma handler helpers (packet D0748, speed mode = default "magma" profile, no include).
// 0x80406E24-0x804076A4: variant assignment (tag at +4, value at +8), variant destroy, a small
// pointer-vector container embedded at +4 of its owner, its element lookup, and a class kit.

struct MgmVar {                                    // Magma variant: vptr, tag, 4-byte value
    void* vptr;
    long tag;
    union {
        long l;
        unsigned long ul;
        short s;
        unsigned short us;
        signed char c;
        unsigned char uc;
        float f;
        void* p;
    } v;
};

struct MgmVec {                                    // MSL-style vector: data, count, capacity
    void** data;
    unsigned long count;
    unsigned long cap;
};

struct MgmList {                                   // owner with the vector embedded at +4
    void* vptr;
    MgmVec vec;
};

struct MgmElem {                                   // list element: vptr, key, value (variant at +8)
    void* vptr;
    unsigned long key;
    MgmVar var;
};

struct MgmPair {                                   // two-word payload of tag 0x13
    unsigned long a, b;
};

struct MgmBase {                                   // virtual slots: f3 is at vtable offset 0x14
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(long del);
};

extern "C" {
void fn_803A1D40(void* self);                      // vector constructor
void fn_803A0DE0(void* self, long del);            // vector destructor
void fn_803A0C0C(void* vec, void** elem, signed char* flag);   // push_back slow path (grow)
void fn_803B30B0(void* obj, void* src);
void fn_8039A714(void* obj, void* src);
void fn_8039A4D0(void* obj, void* src);
void fn_8039FB20(void* obj, void* src);
void fn_8039A7C4(void* obj, long del);
void fn_8038F8CC(void* obj, long del);
long fn_80400FC8(void* pool, void* obj);
void fn_80400E64(void* pool, void* obj);
void fn_804008CC(void* obj, long del);
void fn_8040085C(void* obj, long size, long a, long b, long c);
void* fn_80400B98();
void __register_global_object(void* obj, void* dtor, void* chain);
void fn_804071E8(MgmVar* self);
void fn_80407154(MgmVar* dst, MgmPair* src);
void* fn_804076A4(void* self, short del);
}

extern char lbl_8049E8C0[];                        // vtable of the list class
extern char lbl_8049E8CC[];                        // vtable of the class-kit object
extern char lbl_80497E64[], lbl_80498D10[], lbl_80498DA0[], lbl_8049E768[];   // vtables of the element
extern unsigned char lbl_8054A828[0x20];           // pool state (byte at +8)
extern char lbl_8054AAA4[0x1c];                    // class-kit object (static)
extern char lbl_8054AA98[0xc];                     // registration chain node
typedef void* (*MgmAllocFn)(unsigned long size, long zero);
extern MgmAllocFn lbl_8054DA18;                    // allocator hook
extern void (*lbl_8054DA1C)(void* p);              // delete hook

// 0x80406E24: assign the variant src to dst (destroys the old value first); returns dst
// NONMATCHING: 99.8% register choice for tags 12/13 and the unnamed jump-table label (@107)
extern "C" MgmVar* fn_80406E24(MgmVar* dst, MgmVar* src) {
    switch (src->tag) {
    case 0:
        fn_804071E8(dst);
        dst->tag = 0;
        break;
    case 1: {
        long v = src->v.l;
        fn_804071E8(dst);
        dst->tag = 1;
        dst->v.l = v;
        break;
    }
    case 2: {
        long v = src->v.l;
        fn_804071E8(dst);
        dst->tag = 2;
        dst->v.l = v;
        break;
    }
    case 3: {
        unsigned short v = src->v.us;
        fn_804071E8(dst);
        dst->tag = 3;
        dst->v.us = v;
        break;
    }
    case 4: {
        short v = src->v.s;
        fn_804071E8(dst);
        dst->tag = 4;
        dst->v.s = v;
        break;
    }
    case 5: {
        unsigned char v = src->v.uc;
        fn_804071E8(dst);
        dst->tag = 5;
        dst->v.uc = v;
        break;
    }
    case 6: {
        signed char v = (signed char)src->v.uc;
        fn_804071E8(dst);
        dst->tag = 6;
        dst->v.c = v;
        break;
    }
    case 7: {
        float v = src->v.f;
        fn_804071E8(dst);
        dst->tag = 7;
        dst->v.f = v;
        break;
    }
    case 8: {
        signed char v = (signed char)src->v.uc;
        fn_804071E8(dst);
        dst->tag = 8;
        dst->v.c = v;
        break;
    }
    case 9: {
        unsigned short v = src->v.us;
        fn_804071E8(dst);
        dst->tag = 9;
        dst->v.us = v;
        break;
    }
    case 10: {
        void* v = src->v.p;
        if (dst->tag != 0xa) {
            fn_804071E8(dst);
            void* p = lbl_8054DA18(0xc, 0);
            if (p) fn_8039A714(p, v);
            dst->v.p = p;
        } else {
            fn_803B30B0(dst->v.p, v);
        }
        dst->tag = 0xa;
        break;
    }
    case 11: {
        long v = src->v.l;
        fn_804071E8(dst);
        dst->tag = 0xb;
        dst->v.l = v;
        break;
    }
    case 12: {
        unsigned char v = src->v.uc;
        fn_804071E8(dst);
        dst->tag = 0xc;
        dst->v.uc = v;
        break;
    }
    case 13: {
        long v = src->v.l;
        fn_804071E8(dst);
        dst->tag = 0xd;
        dst->v.l = v;
        break;
    }
    case 14: {
        long v = src->v.l;
        fn_804071E8(dst);
        dst->tag = 0xe;
        dst->v.l = v;
        break;
    }
    case 15: {
        long v = src->v.l;
        fn_804071E8(dst);
        dst->tag = 0xf;
        dst->v.l = v;
        break;
    }
    case 17: {
        long v = src->v.l;
        fn_804071E8(dst);
        dst->tag = 0x11;
        dst->v.l = v;
        break;
    }
    case 18: {
        long v = src->v.l;
        fn_804071E8(dst);
        dst->tag = 0x12;
        dst->v.l = v;
        break;
    }
    case 21: {
        long v = src->v.l;
        fn_804071E8(dst);
        dst->tag = 0x15;
        dst->v.l = v;
        break;
    }

    case 16: {
        void* v = src->v.p;
        if (dst->tag != 0x10) {
            fn_804071E8(dst);
            void* p = lbl_8054DA18(0xc, 0);
            if (p) fn_8039A4D0(p, v);
            dst->v.p = p;
        } else {
            fn_8039FB20(dst->v.p, v);
        }
        dst->tag = 0x10;
        break;
    }
    case 19:
        fn_80407154(dst, (MgmPair*)src->v.p);
        break;
    case 20: {
        long v = src->v.l;
        fn_804071E8(dst);
        dst->tag = 0x14;
        dst->v.l = v;
        break;
    }    default:
        break;
    }
    return dst;
}

// 0x80407120: reset a variant to tag 0 (destroys the old value)
extern "C" void fn_80407120(MgmVar* self) {
    fn_804071E8(self);
    self->tag = 0;
}

// 0x80407154: assign a two-word payload to the variant (tag 0x13; reuses the old block when already 0x13)
extern "C" void fn_80407154(MgmVar* dst, MgmPair* src) {
    MgmPair* p;
    if (dst->tag != 0x13) {
        fn_804071E8(dst);
        p = (MgmPair*)lbl_8054DA18(8, 0);
        if (p) {
            p->a = src->a;
            p->b = src->b;
        }
        dst->v.p = p;
    } else {
        p = (MgmPair*)dst->v.p;
        p->a = src->a;
        p->b = src->b;
    }
    dst->tag = 0x13;
}

// 0x804071E8: destroy the value held by a variant (tags 0xa, 0x10, 0x13 own a heap object)
extern "C" void fn_804071E8(MgmVar* self) {
    switch (self->tag) {
    case 0xa: {
        void* p = self->v.p;
        if (p) {
            fn_8039A7C4(p, 0);
            if (p) lbl_8054DA1C(p);
        }
        break;
    }
    case 0x10: {
        void* p = self->v.p;
        if (p) {
            fn_8038F8CC(p, 0);
            if (p) lbl_8054DA1C(p);
        }
        break;
    }
    case 0x13: {
        void* p = self->v.p;
        if (p) {
            if (p) lbl_8054DA1C(p);
        }
        break;
    }
    default:
        break;
    }
}

// 0x804072B0: constructor (vptr, then the embedded vector); returns self
extern "C" void* fn_804072B0(MgmList* self) {
    self->vptr = lbl_8049E8C0;
    fn_803A1D40(&self->vec);
    return self;
}

// 0x804072F0: destructor (deletes the elements, destroys the vector); del > 0 frees self
extern "C" void* fn_804072F0(MgmList* self, short del) {
    if (self) {
        self->vptr = lbl_8049E8C0;
        for (unsigned long i = 0; i < self->vec.count; i++) {
            void* p = self->vec.data[i];
            if (p) ((MgmBase*)p)->f3(1);
        }
        void* m = &self->vec;
        if (m) {
            if (m) {
                if (m) {
                    if (m) {
                        if (m) {
                            fn_803A0DE0(m, 0);
                        }
                    }
                }
            }
        }
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8054AAA4, self)) {
                fn_80400E64(lbl_8054AAA4, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x80407400: forward to the virtual slot 0xe4 of the second argument, arguments swapped (tail call)
struct MgmVT55 {                                // virtual slot 55 (vtable offset 0xe4)
    virtual void* v0();
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void* v5();
    virtual void* v6();
    virtual void* v7();
    virtual void* v8();
    virtual void* v9();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
    virtual void* v19();
    virtual void* v20();
    virtual void* v21();
    virtual void* v22();
    virtual void* v23();
    virtual void* v24();
    virtual void* v25();
    virtual void* v26();
    virtual void* v27();
    virtual void* v28();
    virtual void* v29();
    virtual void* v30();
    virtual void* v31();
    virtual void* v32();
    virtual void* v33();
    virtual void* v34();
    virtual void* v35();
    virtual void* v36();
    virtual void* v37();
    virtual void* v38();
    virtual void* v39();
    virtual void* v40();
    virtual void* v41();
    virtual void* v42();
    virtual void* v43();
    virtual void* v44();
    virtual void* v45();
    virtual void* v46();
    virtual void* v47();
    virtual void* v48();
    virtual void* v49();
    virtual void* v50();
    virtual void* v51();
    virtual void* v52();
    virtual void* v53();
    virtual void* v54();
    virtual void* v55(void* arg);
};

extern "C" void* fn_80407400(void* a, void* b) {
    return ((MgmVT55*)b)->v55(a);
}

// 0x8040741C: no-op
extern "C" void fn_8040741C() {
}

// 0x80407420: find the element with this key and assign the variant, or append a new element
// NONMATCHING: 99.4% register allocation of the search loop (k in r7, data in r6)
extern "C" void fn_80407420(MgmList* self, unsigned long* key, MgmVar* val) {
    unsigned long k = *key;
    if (k == 0) return;
    unsigned long idx = 0;
    unsigned long i = 0;
    for (; i < self->vec.count; i++) {
        MgmElem* e = (MgmElem*)self->vec.data[i];
        if (e->key == k) {
            fn_80406E24(&((MgmElem*)self->vec.data[idx])->var, val);
            return;
        }
        idx++;
    }
    MgmElem* e;
    if (lbl_8054A828[8]) {
        e = (MgmElem*)fn_80400B98();
    } else {
        e = (MgmElem*)lbl_8054DA18(0x14, 0);
    }
    if (e) {
        e->vptr = lbl_80498D10;
        e->vptr = lbl_80498DA0;
        e->vptr = lbl_8049E768;
        e->key = 0;
        e->var.vptr = lbl_80497E64;
        e->var.tag = 0;
        e->var.v.ul = 0;
    }
    void* spC = e;
    e->key = *key;
    fn_80406E24((MgmVar*)((char*)spC + 8), val);
    unsigned long n = self->vec.count;
    if (n < self->vec.cap) {
        unsigned long m = n + 1;
        self->vec.count = m;
        unsigned long j = m - 1;
        self->vec.data[j] = spC;
    } else {
        signed char sp8 = 0;
        fn_803A0C0C(&self->vec, &spC, &sp8);
    }
}

// 0x80407598: element i of the vector
extern "C" void* fn_80407598(MgmList* self, unsigned long i) {
    return self->vec.data[i];
}

// 0x804075A8: 1 if an element with this key exists, else 0
#pragma push
#pragma function_align 4
extern "C" long fn_804075A8(MgmList* self, unsigned long* key) {
    for (unsigned long i = 0; i < self->vec.count; i++) {
        MgmElem* e = (MgmElem*)self->vec.data[i];
        if (e->key == *key) return 1;
    }
    return 0;
}
#pragma pop

// 0x804075EC: the variant of the element with this key, or 0
extern "C" MgmVar* fn_804075EC(MgmList* self, unsigned long* key) {
    unsigned long off;
    unsigned long idx;
    void** data;
    MgmElem* e;
    idx = 0;
    off = 0;
    for (unsigned long i = 0; i < self->vec.count; i++) {
        data = (void**)self->vec.data;
        e = *(MgmElem**)((char*)data + off);
        if (e->key == *key) return &((MgmElem*)self->vec.data[idx])->var;
        off += sizeof(void*);
        idx++;
    }
    return 0;
}

// 0x80407640: static initialiser (class-kit object, registration with the chain node)
extern "C" void fn_80407640() {
    fn_8040085C(lbl_8054AAA4, 0x10, 1, 0, 0);
    *(void**)lbl_8054AAA4 = lbl_8049E8CC;
    __register_global_object(lbl_8054AAA4, (void*)fn_804076A4, lbl_8054AA98);
}

// 0x804076A4: destructor of the class-kit object; del > 0 frees self
extern "C" void* fn_804076A4(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
