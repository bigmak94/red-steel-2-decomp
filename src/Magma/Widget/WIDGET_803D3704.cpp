// Magma widget TU (packet D0681), 0x803D3704-0x803D4334, speed mode (default "magma" profile, no mode include).
// A fixed table of 8 entries (0x3C bytes each, at +0x5C of the owner) with per-entry ids and keys, a pointer-vector
// walk with a pointer-to-member callback, a 16-byte slot vector (key + pointer vector) with push_back and copy,
// and the destructor/constructor helpers of those vectors.

// pointer vector: {begin, count, capacity}
struct PtrVec { void** data; long count; long cap; };

// 0x3C-byte entry of the owner's 8-entry table (+0x5C)
struct Entry {
    unsigned char id;                    // +0x00 (0xFF = any)
    unsigned char p1[3];
    unsigned long w04;                   // +0x04 key compared with the caller's key
    unsigned long w08;                   // +0x08
    unsigned long w0C;                   // +0x0C
    unsigned short h10;                  // +0x10
    unsigned char b12;                   // +0x12
    unsigned char p13;
    unsigned long w14;                   // +0x14
    unsigned long w18;                   // +0x18 (1 after init)
    unsigned long w1C;                   // +0x1C
    unsigned long w20;                   // +0x20
    unsigned long w24;                   // +0x24
    unsigned short h28;                  // +0x28
    unsigned short h2A;                  // +0x2A
    unsigned char b2C;                   // +0x2C (0xFF after init)
    unsigned char p2D[3];
    unsigned long w30;                   // +0x30
    unsigned char b34, b35, b36, b37, b38, b39;
    unsigned char p3A[2];
};

// owner: vector pointer at +0x50, 8 entries at +0x5C, a sub-object at +0x23C
struct Owner {
    char pad0[0x50];
    PtrVec* list;                        // +0x50
    char pad54[0x5C - 0x54];
    Entry entries[8];                    // +0x5C
};

// 16-byte element of a PtrVec16 vector: key byte, then a pointer vector at +4
struct Slot16 { unsigned char key; unsigned char p1[3]; PtrVec v; };
struct Slot16Vec { Slot16* data; long count; long cap; };

// virtual interface used by the calls of this TU (slot n = offset 8 + 4n)
struct Vt {
    virtual void v0();
    virtual void* v1(long);              // slot 0x0C
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void* v9();                  // slot 0x2C
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual long v24();                  // slot 0x68
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual long v41(void*, long, long, long);   // slot 0xAC
};

// a flag-carrying object: vtable, then a byte at +0x0C
struct Ctl : Vt { char pad4[8]; unsigned char flagC; };

extern long lbl_805512C0;
extern long lbl_80551190;
extern Vt* lbl_8054EB10;

extern "C" {
long fn_803C9DA0();
void fn_803A0DE0(void* self, long del);                  // base destructor (5-level chain inlined by the callers)
void fn_802A5A10(void* p);                               // operator delete
void fn_803A1278(void* v, long n, unsigned char* al);
long fn_803A11A0(long n);
void fn_803CC0E8(void* v, long n, long extra);
void* memmove(void* dst, const void* src, unsigned long n);
void fn_803D14E4(void* p);
void fn_803D14F0(void* p);
void fn_803D6810(void* list, void* src, unsigned char* al);
void fn_803D6AB4(void* sub, long v);
void fn_803D6A10(void* p, long del);
void* fn_803D5B5C();
void* fn_803DC734();
long fn_803E812C(void* mgr, unsigned char* key);
long fn_803D49D8(void* owner, unsigned char* key);
void fn_803D5D88(void* owner, void* pt, unsigned char* key, long z);
void fn_803D5FE8(void* owner, unsigned char* key, long a, long b);
long fn_803D7C98(long v, unsigned char* key);
void fn_803D6BE4(void* it);
long fn_803D6BF4(void* it);
long fn_803D6C0C(void* it);
void fn_803D6C4C(void* it, long v);
void fn_803D3944(Owner* self, long key);
void* fn_803D3DC4(void* dst, void* src);
void fn_803D3EFC(void* list, void* src);
void fn_803D3E70(struct Slot16Vec* list, void* src);
void fn_803D3F28(void* cap, void* dst, void* src);
void* fn_803D3F7C(void* dst, void* src);
void fn_803D3FDC(void* v, void** b, void** e, unsigned char* flag);
void fn_803D4084(void* dst, void* src);
void* fn_803D4090(void* v);
void* fn_803D40A4(void* v);
void* fn_803D40AC(void* v);
long fn_803D4334(void* owner, void* a, long n, void* out);
void fn_803D45D0(void* owner, void* out);
unsigned long fn_803E8188(long mgr);
void fn_803A0C0C(void* v, void* item, unsigned char* al);
}

// 0x803D3704: walks the owner's pointer vector from the end and calls a pointer-to-member on each element
// that yields an object (stops when the callback returns nonzero)
struct ElemBase2 { int pad; };
struct Elem { virtual void v0(); virtual void* v1(long); virtual long pm(long, long); };
struct ElemMI : Elem, ElemBase2 { };
typedef long (ElemMI::*ElemFn)(long, long);
// NONMATCHING: 89.7% the original keeps uninitialised words of its iterator copies on the stack (stack layout and
// the extra copy of the begin/end temporaries differ); loop logic verified
struct RIt { void** e; void** cur; };
static inline RIt rb(PtrVec* v) { RIt r; r.cur = v->data + v->count; return r; }
static inline RIt re(PtrVec* v) { RIt r; r.cur = v->data; return r; }
extern "C" void fn_803D3704(Owner* self, ElemFn pmf0, long a, long b) {
    ElemFn pmf = pmf0;
    PtrVec* v = self->list;
    if (v) {
        RIt end = rb(v);
        RIt it = end;
        long key = lbl_805512C0;
        while (it.cur != re(v).cur) {
            it.e = it.cur - 1;
            void* obj = (*(Elem**)it.e)->v1(key);
            if (obj && (((ElemMI*)obj)->*pmf)(a, b)) break;
            it.cur = it.cur - 1;
        }
    }
}

// 0x803D3820: flag at +0x0C and a virtual test (slot 0x68)
extern "C" long fn_803D3820(Ctl* self) {
    long r = 0;
    if (self->flagC && self->v24()) r = 1;
    return r;
}

// 0x803D3874: a temporary, tested
extern "C" long fn_803D3874(long a) {
    unsigned long it[2];
    fn_803D6C4C(it, a);
    return fn_803D6C0C(it) == 0;
}

// 0x803D38AC: sets the sub-object and runs the entry update for the key
// NONMATCHING: 95% branch layout of the sub-object update
extern "C" long fn_803D38AC(Owner* self, Vt* p) {
    if (fn_803C9DA0() != 0) {
        if (p) p = (Vt*)p->v1(lbl_80551190);
        if (p) {
            fn_803D6AB4((char*)self + 0x23C, (long)p);
            fn_803D3944(self, (long)p);
        }
        return 1;
    }
    return 0;
}

// 0x803D3944: updates the entries that match the key
// NONMATCHING: 92% register allocation and order of the entry checks
extern "C" void fn_803D3944(Owner* self, long key) {
    void* r30 = fn_803D5B5C();
    void* r29 = lbl_8054EB10->v9();
    unsigned char id;
    for (unsigned long i = 0; i < 8; i++) {
        unsigned char k = (unsigned char)i;
        if (fn_803E812C(r29, &k)) {
            Entry* e = &self->entries[i];
            if (e->w04 == (unsigned long)key) {
                id = e->id;
                if (fn_803D49D8(self, &id) == 0) {
                    id = e->id;
                    fn_803D49D8(r30, &id);
                }
            }
            if (e->w1C == (unsigned long)key) {
                unsigned char kk = e->id;
                short pair[2] = { -0x8000, -0x8000 };
                fn_803D5D88(r30, pair, &kk, 0);
            }
            if (e->w08 == (unsigned long)key || e->w20 == (unsigned long)key) {
                unsigned char kk = e->id;
                fn_803D5FE8(self, &kk, e->w08 == (unsigned long)key, e->w20 == (unsigned long)key);
            }
        }
    }
}

// 0x803D3A90: finds the entry whose id matches the key (0xFF = any entry with w04 set and fn_803DC734 == 0xFF)
// NONMATCHING: 91% loop layout (the 0xFF branch falls through differently)
extern "C" unsigned long fn_803D3A90(Owner* self, unsigned char* key) {
    void* r29 = lbl_8054EB10->v9();
    Entry* e = &self->entries[0];
    for (unsigned long i = 0; i < 8; i++, e++) {
        unsigned char k = (unsigned char)i;
        if (fn_803E812C(r29, &k)) {
            if (*key == 0xFF) {
                long r31 = 0;
                if (e->w04 != 0 && (((unsigned long)fn_803DC734()) >> 24) == 0xFF) r31 = 1;
                if (r31) return e->w04;
            } else if (e->id == *key) {
                return e->w04;
            }
        }
    }
    return 0;
}

// 0x803D3B68: initialises one entry
extern "C" void fn_803D3B68(Entry* e) {
    e->id = 0xFF;
    e->w04 = 0;
    e->w08 = 0;
    e->w0C = 0;
    e->h10 = 0;
    e->b12 = 0xFF;
    e->w14 = 0;
    e->w18 = 1;
    e->w1C = 0;
    e->w20 = 0;
    e->w24 = 0;
    e->h28 = 0;
    e->h2A = 0;
    e->b2C = 0xFF;
    e->w30 = 0;
    e->b34 = 0; e->b35 = 0; e->b36 = 0; e->b37 = 0; e->b38 = 0; e->b39 = 0;
}

// 0x803D3BCC: first item of the list-like object whose key matches (returns its value)
extern "C" long fn_803D3BCC(long arg0, unsigned char* key) {
    unsigned long it[2];
    fn_803D6C4C(it, arg0);
    while (fn_803D6C0C(it) == 0) {
        long v = fn_803D6BF4(it);
        unsigned char k = *key;
        if (fn_803D7C98(v, &k) != 0) return v;
        fn_803D6BE4(it);
    }
    return 0;
}

// 0x803D3C58: the w04 of entry[idx]
extern "C" unsigned long fn_803D3C58(Owner* self, unsigned char* idx) {
    return self->entries[*idx].w04;
}

// slot-vector element: 0x10 bytes, key byte + pointer vector at +4
// 0x803D3C6C: appends an element to the 16-byte slot vector and calls a virtual on the source
// NONMATCHING: 94% argument register use of the source virtual call
extern "C" long fn_803D3C6C(void* unused, Slot16Vec* list, unsigned char* key, Vt** src, long a, long b) {
    Slot16 sp;
    fn_803D14E4(&sp);
    fn_803D14F0(&sp.v);
    fn_803D3E70(list, &sp);
    {
        void* p = &sp.v;
        if (p) { if (p) { if (p) { if (p) { if (p) {
            fn_803A0DE0(p, 0);
        } } } } }
    }
    Slot16* e = &list->data[list->count - 1];
    e->key = *key;
    fn_803D3DC4(&e->v, &((Slot16*)src)->v);
    Vt* obj = **(Vt***)((char*)src + 4);
    if (obj) return obj->v41(e, 1, a, b);
    return 0;
}

// 0x803D3D4C: deleting destructor of an object with a PtrVec-like member at +4
extern "C" void* fn_803D3D4C(void* self, short del) {
    if (self) {
        void* p = (char*)self + 4;
        if (p) { if (p) { if (p) { if (p) { if (p) {
            fn_803A0DE0(p, 0);
        } } } } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803D3DC4: assigns a pointer vector (copy)
// NONMATCHING: 98.7% register allocation (the original keeps the source begin in r29 and the count in r31)
extern "C" void* fn_803D3DC4(void* dst, void* src) {
    if (dst != src) {
        void** b = ((PtrVec*)src)->data;
        void** e = b + ((PtrVec*)src)->count;
        long n = e - b;
        if ((unsigned long)n > (unsigned long)((PtrVec*)dst)->cap) {
            fn_803CC0E8(dst, n, fn_803A11A0(n - ((PtrVec*)dst)->cap));
        }
        memmove(((PtrVec*)dst)->data, b, ((char*)e - (char*)b) / 4 * 4);
        ((PtrVec*)dst)->count = n;
    }
    return dst;
}

// 0x803D3E70: appends a copy of src to the slot vector list (grows it when count >= cap)
// NONMATCHING: 98% register allocation
extern "C" void fn_803D3E70(Slot16Vec* list, void* src) {
    if (list->count < *(long*)fn_803D40AC(list)) {
        Slot16* dst = (Slot16*)fn_803D4090(list);
        fn_803D3F28(fn_803D40A4(list), dst, src);
        list->count = list->count + 1;
        return;
    }
    fn_803D3EFC(list, src);
}

// 0x803D3EFC: slow path of the append (reallocation inside fn_803D6810)
extern "C" void fn_803D3EFC(void* list, void* src) {
    unsigned char al = 0;
    fn_803D6810(list, src, &al);
}

// 0x803D3F28: copy-constructs a slot element at dst from src (the first argument, the capacity word address
// returned by fn_803D40A4, is only passed through: the original never reads it)
extern "C" void fn_803D3F28(void* cap, void* dst, void* src) {
    if (dst) {
        fn_803D4084(dst, src);
        fn_803D3F7C((char*)dst + 4, (char*)src + 4);
    }
}

// 0x803D3F7C: copy-constructs a pointer vector (dst is empty, then receives src)
// NONMATCHING: 87% the uninitialised flag byte is copied through a temporary (the original passes it as a fourth argument)
extern "C" void* fn_803D3F7C(void* dst, void* src) {
    PtrVec* d = (PtrVec*)dst;
    PtrVec* s = (PtrVec*)src;
    d->data = 0;
    d->count = 0;
    d->cap = 0;
    unsigned char al;
    unsigned char al2 = al;
    fn_803D3FDC(d, s->data, s->data + s->count, &al2);
    return dst;
}

// 0x803D3FDC: appends the range [b, e) to the pointer vector v (the fourth argument, a flag, is not read)
// NONMATCHING: 87% register allocation of the range and the count update
extern "C" void fn_803D3FDC(void* vv, void** b0, void** e0, unsigned char* flag) {
    PtrVec* v = (PtrVec*)vv;
    void** b = b0;
    void** e = e0;
    long n = e - b;
    if (n != 0) {
        unsigned char al = 0;
        fn_803A1278(v, n, &al);
        memmove(v->data + v->count, b, ((char*)e - (char*)b) / 4 * 4);
        v->count = v->count + (e - b);
    }
}

// 0x803D4084: copies one byte (the key of a slot element)
extern "C" void fn_803D4084(void* dst, void* src) {
    *(unsigned char*)dst = *(unsigned char*)src;
}

// 0x803D4090: end pointer (data + count * 16) of a slot vector
extern "C" void* fn_803D4090(void* v) {
    Slot16Vec* s = (Slot16Vec*)v;
    return (char*)s->data + s->count * 0x10;
}

// 0x803D40A4 / 0x803D40AC: address of a vector's capacity word
extern "C" void* fn_803D40A4(void* v) { return (char*)v + 8; }
extern "C" void* fn_803D40AC(void* v) { return (char*)v + 8; }

// NONMATCHING: 84% the null checks of the stack object are folded (target keeps addi+cmpwi+2 beq)
// 0x803D40B4: probes the owner for a 4-byte pointer triple, then applies it; the second argument is only passed through
// (r4 is not written by this function)
extern "C" long fn_803D40B4(void* owner, void* arg1) {
    void* sp8[3] = { 0, 0, 0 };
    if (fn_803D4334(owner, arg1, 4, sp8) == 0) {
        if (sp8) { if (sp8) fn_803D6A10(sp8, 0); }
        return 0;
    }
    fn_803D45D0(owner, sp8);
    if (sp8) { if (sp8) fn_803D6A10(sp8, 0); }
    return 1;
}

// NONMATCHING: 80% the walk's temporary-object null checks and register use differ
// 0x803D4148: walks the eight keys (key 0xFF = every key whose bit is set in the manager mask) and appends the
// value to the slot vector of a temporary; the matching pass runs fn_803D4334/fn_803D45D0 on it
extern "C" long fn_803D4148(void* owner, unsigned char* key, long arg2) {
    long var_r27 = arg2;
    if (*key == 0xFF) {
        void* r29 = lbl_8054EB10->v9();
        for (unsigned long k = 0; k < 8; k++) {
            if ((fn_803E8188((long)r29) >> 24) & (1UL << k)) {
                unsigned char byte = (unsigned char)k;
                fn_803D4148(owner, &byte, var_r27);
            }
        }
        return 1;
    }
    unsigned char spC = *key;
    if (!fn_803D7C98(var_r27, &spC)) var_r27 = 0;
    long sp14 = var_r27;
    Slot16 sp28;
    fn_803D14E4(&sp28);
    fn_803D14F0(&sp28.v);
    sp28.key = *key;
    if ((unsigned long)sp28.v.count < (unsigned long)sp28.v.cap) {
        unsigned long c = (unsigned long)sp28.v.count;
        sp28.v.count = c + 1;
        sp28.v.data[c] = (void*)sp14;
    } else {
        unsigned char al = 0;
        fn_803A0C0C(&sp28.v, &sp14, &al);
    }
    void* out[3] = { 0, 0, 0 };
    void* po = out;
    void* pv = &sp28.v;
    if (fn_803D4334(owner, &sp28, 4, out) == 0) {
        if (po) { if (po) fn_803D6A10(po, 0); }
        if (pv) { if (pv) { if (pv) { if (pv) { if (pv) {
            fn_803A0DE0(pv, 0);
        } } } } }
        return 0;
    }
    fn_803D45D0(owner, out);
    if (po) { if (po) fn_803D6A10(po, 0); }
    if (pv) { if (pv) { if (pv) { if (pv) { if (pv) {
        fn_803A0DE0(pv, 0);
    } } } } }
    return 1;
}
