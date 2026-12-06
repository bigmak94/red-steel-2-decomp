// Magma widget group, packet D0613 (0x803A61FC-0x803A6B24), speed mode (default "magma" profile).
// Vector layout used here: PtrVec = {data, size, cap} (words 0,1,2); a PtrVecH = {hdr, PtrVec} with the
// vector at +4 (the base subobject of the owning class).
// The original saves 5+ registers with _savegpr_N, not stmw: the magma profile has -use_lmw_stmw on, so this
// file switches it off (per-file pragma, the profile itself is unchanged).
#pragma use_lmw_stmw off

// Vtable view: slot k is the word at byte offset 8 + 4k (CodeWarrior vtables have two header words).
struct VI {
    virtual void* k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4(void*);
    virtual void k5(void*);
    virtual void k6();
    virtual void k7(void*);
    virtual void k8();
    virtual void k9();
    virtual void k10();
    virtual void k11();
    virtual void k12();
    virtual void k13();
    virtual void k14();
    virtual void k15();
    virtual void k16();
    virtual void k17();
    virtual void k18(void*);
};

struct PtrVec { void** data; unsigned long size; unsigned long cap; };
struct PtrVecH { void* hdr; void** data; unsigned long size; unsigned long cap; };
// Iterator view of a vector end: {pad, ptr}; by-value helpers keep the copies on the stack like the original.
struct It { unsigned long pad; void** p; };
static inline It mk(void** x) { It r; r.p = x; return r; }
static inline It dec(It i) { i.p = i.p - 1; return i; }

extern char lbl_80498BC0[];                 // vtable of the 8-byte class (0x803A61FC)
extern char lbl_80498BE0[];                 // vtable of the class at 0x803A6344
extern char lbl_80498C78[];                 // vtable of the class at 0x803A6A1C
extern char lbl_80498BFC[];                 // format string
extern void* lbl_805510E8;                  // global pointer returned by 0x803A6560
extern void (*lbl_8054DA1C)(void*);         // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook

extern "C" {
void fn_803A1D40(void*);
void fn_803A0DE0(void*, long);
void fn_803A0C0C(void*, void*, void*);
void fn_803A74C0(void*, unsigned long);
void fn_803A6B24(void*);
void fn_80412A0C(void*, void*);
void fn_80412A20(void*, long);
void fn_80416144(void*, void*, void*);
void fn_804161AC(void*);
void fn_8041615C(void*, long);
void fn_803ADF44(void*, void*);
void* fn_803EA0CC(void);
void* fn_803EB944(void*, void*);
const char* fn_803E11DC(const char*, ...);
void fn_8039FB8C(void*, const char*);
void fn_803E2250(void*, void*, void*, void*, long);
void fn_8038F8CC(void*, long);
void fn_80413470(void*, void*, void*);
void fn_804135F0(void*);
void fn_804136B0(void*);
void fn_804134CC(void*, long);
void* fn_80413578(void*, void*);
void fn_803A8F74(void*, void*, void*);
void fn_803A6798(void*, void**, void**, void**);
void* fn_803A68C0(void*);
void fn_803A69C0(void*);
void fn_803A6908(void*, unsigned long, unsigned long, unsigned long, unsigned long);
void fn_803A6B0C(void*);
}

// 0x803A61FC: constructor of an 8-byte class (vtable, one word)
extern "C" void fn_803A61FC(void* self, unsigned long v) {
    *(void**)self = lbl_80498BC0;
    ((unsigned long*)self)[1] = v;
}

// 0x803A6210: scalar deleting destructor, no base
extern "C" void* fn_803A6210(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A6260: calls obj->v5(self[1]); builds a temp from self[1], obj->v4(temp), destroys temp; returns obj
extern "C" void* fn_803A6260(void* self, long unused, void* obj) {
    char tmp[16];
    ((VI*)obj)->k5(((void**)self)[1]);
    fn_80412A0C(tmp, ((void**)self)[1]);
    ((VI*)obj)->k4(tmp);
    fn_80412A20(tmp, -1);
    return obj;
}

// 0x803A62E0 / 0x803A62E4: empty stubs (blr)
extern "C" void fn_803A62E0() {}
extern "C" void fn_803A62E4() {}

// 0x803A62E8: obj->v4(temp built from a[1]); destroys temp
extern "C" void fn_803A62E8(void* a, void* obj) {
    char tmp[16];
    fn_80412A0C(tmp, ((void**)a)[1]);
    ((VI*)obj)->k4(tmp);
    fn_80412A20(tmp, -1);
}

// 0x803A6344: constructor of a class with a base subobject at +4 and one word at +0x10
extern "C" void* fn_803A6344(void* self, void* arg) {
    *(void**)self = lbl_80498BE0;
    fn_803A1D40((char*)self + 4);
    ((void**)self)[4] = arg;
    return self;
}

// 0x803A6394: deleting destructor: base at +4 destroyed with del 0, then delete hook
// NONMATCHING: 99.9% branch layout of the redundant self tests (last beq goes to another block)
extern "C" void* fn_803A6394(void* self, short del) {
    if (self) {
        char* p = (char*)self + 4;
        if (p) { if (p) { if (p) { if (p) { if (p) {
            fn_803A0DE0(p, 0);
        } } } } }
    }
    if (del > 0 && self) lbl_8054DA1C(self);
    return self;
}

// 0x803A641C: builds a temp from obj->v2(), calls obj... pushes a node (a, r30, obj, d) to self
// NONMATCHING: 96.8% register allocation of the two temporaries (obj/vtable register, loop iterator)
extern "C" void* fn_803A641C(PtrVecH* self, void* a, void* obj, PtrVec* d) {
    char o20[16];
    char s14[12];
    char s8[12];
    void* o = obj;
    void* r30;
    void* r31;
    r31 = ((VI*)o)->k0();
    void* x = fn_803EA0CC();
    r30 = fn_803EB944(x, r31);
    ((VI*)r30)->k7(o);
    unsigned long w = ((unsigned long*)o)[2];
    const char* name = fn_803E11DC(lbl_80498BFC, w);
    fn_8039FB8C(s14, name);
    fn_803E2250(s8, r30, a, s14, 0);
    fn_8038F8CC(s8, 0);
    for (void** it = d->data; it != d->data + d->size; ++it) {
        void* elem = *it;
        fn_803A8F74(elem, ((void**)elem)[3], r30);
    }
    fn_80413470(o20, r30, obj);
    fn_804135F0(o20);
    fn_804136B0(o20);
    fn_803A6908(self, (unsigned long)a, (unsigned long)r30, (unsigned long)obj, (unsigned long)d);
    fn_804134CC(o20, -1);
    fn_8038F8CC(s14, 0);
    return r30;
}

// 0x803A6560: returns a global pointer
extern "C" void* fn_803A6560() { return lbl_805510E8; }

struct Flags8 { unsigned char a : 1; unsigned char b : 1; unsigned char c : 6; };

// 0x803A6568: moves the last element of self to the list at self[4], marks its items 0x40, pops self
// NONMATCHING: 93.2% loop prologue alignment (nop) and temporary slot order of the push
extern "C" void fn_803A6568(PtrVecH* self) {
    char o1c[4];
    void* a = 0;      // 0x18(r1)
    void* b = 0;      // 0x14(r1)
    void* c = 0;      // 0x10(r1)
    fn_803A6798(self, &a, &b, &c);
    PtrVec* r30 = (PtrVec*)fn_803A68C0(self);
    fn_80416144(o1c, b, c);
    fn_804161AC(o1c);
    fn_803ADF44(a, b);
    for (void** it = r30->data; it != r30->data + r30->size; ++it)
        ((Flags8*)((char*)*it + 0x18))->b = 1;
    void** n = (void**)lbl_8054DA18(8, 0);
    if (n) {
        n[0] = a;
        n[1] = b;
    }
    void* node = n;
    PtrVec* v = *(PtrVec**)((char*)self + 0x10);
    unsigned long sz = v->size;
    if (sz < v->cap) {
        v->size = sz + 1;
        v->data[sz] = node;
    } else {
        unsigned char flag = 0;
        fn_803A0C0C(v, &node, &flag);
    }
    fn_803A69C0(self);
    fn_8041615C(o1c, -1);
}

// 0x803A66B0: fn_803A6798 on self, then b->v20(arg)
extern "C" void fn_803A66B0(PtrVecH* self, void* arg) {
    void* a = 0;
    void* b = 0;
    void* c = 0;
    fn_803A6798(self, &a, &b, &c);
    ((VI*)b)->k18(arg);
}

// 0x803A6710: temp from (b, c); b->v20(result of temp(arg)); destroys temp
// NONMATCHING: 99.7% frame layout of the temporary object (original frame is 0x50 bytes)
extern "C" void fn_803A6710(PtrVecH* self, void* arg) {
    void* a = 0;
    void* b = 0;
    void* c = 0;
    fn_803A6798(self, &a, &b, &c);
    char o14[16];
    fn_80413470(o14, b, c);
    void* r = fn_80413578(o14, arg);
    ((VI*)b)->k18(r);
    fn_804134CC(o14, -1);
}

// 0x803A6798: copies the three words of the last element of the vector (or zeros when empty)
// NONMATCHING: 72% the original's dead iterator copies (begin/end and one copy chain per output, frame 0xb0) are only
// approximated with by-value iterator helpers; logic of the three outputs is exact
extern "C" void fn_803A6798(void* p, void** a, void** b, void** c) {
    PtrVecH* v = (PtrVecH*)p;
    It bg = mk(v->data);
    It en = mk(v->data + v->size);
    if (bg.p != en.p) {
        It e = mk(v->data + v->size);
        void** el = (void**)dec(e).p[0];
        *a = el[0];
        It f = mk(v->data + v->size);
        el = (void**)dec(f).p[0];
        *b = el[1];
        It g = mk(v->data + v->size);
        el = (void**)dec(g).p[0];
        *c = el[2];
    } else {
        *a = 0;
        *b = 0;
        *c = 0;
    }
}

// 0x803A68C0: returns word 3 of the last element of the vector
// NONMATCHING: 77% the original's dead iterator copies (frame 0x30) are only approximated by by-value iterator helpers; returned value is exact
extern "C" void* fn_803A68C0(void* p) {
    PtrVecH* v = (PtrVecH*)p;
    It e = mk(v->data + v->size);
    It d = dec(e);
    return ((void***)d.p)[0][3];
}

// 0x803A6908: pushes a 16-byte node (a, b, c, d) onto the vector of self
// NONMATCHING: 97.2% size/cap read order around the store (register choice in the index)
extern "C" void fn_803A6908(void* p, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    PtrVecH* v = (PtrVecH*)p;
    unsigned long* n = (unsigned long*)lbl_8054DA18(0x10, 0);
    if (n) {
        n[0] = a;
        n[1] = b;
        n[2] = c;
        n[3] = d;
    }
    void* node = n;
    unsigned long sz = v->size;
    if (sz < v->cap) {
        v->size = sz + 1;
        v->data[sz] = node;
    } else {
        unsigned char flag = 0;
        fn_803A0C0C((char*)v + 4, &node, &flag);
    }
}

// 0x803A69C0: deletes the last element of the vector and pops it
extern "C" void fn_803A69C0(void* p) {
    PtrVecH* v = (PtrVecH*)p;
    unsigned long last = v->size - 1;
    void* e = v->data[last];
    if (e) lbl_8054DA1C(e);
    v->size--;
}

// 0x803A6A1C: constructor of a class with a base at +4, a list head at +0x1c and a vector at +0x28
extern "C" void* fn_803A6A1C(void* self) {
    *(void**)self = lbl_80498C78;
    fn_803A1D40((char*)self + 4);
    fn_803A6B24((char*)self + 0x10);
    fn_803A6B0C((char*)self + 0x1c);
    PtrVec* v = (PtrVec*)((char*)self + 0x28);
    v->data = 0;
    v->size = 0;
    v->cap = 0;
    if (v->cap < 0x28) fn_803A74C0(v, 0x28);
    return self;
}

// 0x803A6A90: deleting destructor: base at self destroyed with del 0, then delete hook
// NONMATCHING: 99.8% branch layout of the redundant self tests (last beq goes to another block)
extern "C" void* fn_803A6A90(void* self, short del) {
    if (self) { if (self) { if (self) { if (self) { if (self) {
        fn_803A0DE0(self, 0);
    } } } } }
    if (del > 0 && self) lbl_8054DA1C(self);
    return self;
}

// 0x803A6B0C: empty list head: next = 0, prev = 0, self-link at +8
extern "C" void fn_803A6B0C(void* p) {
    unsigned long* q = (unsigned long*)p;
    q[0] = 0;
    q[1] = 0;
    q[2] = (unsigned long)((char*)p + 4);
}
