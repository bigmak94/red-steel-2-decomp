// Magma widget group, packet D0613 (0x803A61FC-0x803A6B24), speed mode (default "magma" profile).
// Vector layout used here: PtrVec = {data, size, cap} (words 0,1,2); a PtrVecH = {hdr, PtrVec} with the
// vector at +4 (the base subobject of the owning class).
// The original saves 5+ registers with _savegpr_N, not stmw: the magma profile has -use_lmw_stmw on, so this
// file switches it off (per-file pragma, the profile itself is unchanged).
#pragma use_lmw_stmw off
// -O4,p implies -func_align 16 in this compiler (loop-head alignment nops); the original has func_align 4.
#pragma function_align 4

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

struct Obj34 { unsigned long w[13]; };      // 0x34-byte object built by fn_80413470 (last field at +0x30): 4-aligned, sets the frame size
struct PtrVec { void** data; unsigned long size; unsigned long cap; };
struct PtrVecH { void* hdr; void** data; unsigned long size; unsigned long cap; };
// MSL std::vector<T*> reverse iteration as the original TU instantiated it. The vector iterator It is an 8-byte class
// {e, c}: only the cursor c is written by begin()/end() (e, a dereference scratch slot, stays uninitialised but is
// copied word by word, which is why every iterator keeps four dead copies on the stack frame); std::reverse_iterator
// RIt wraps one It and its operator* stores c - 1 into e. Back-of-vector access is `*rbegin()`.
struct It { void** e; void** c; };
static inline It vend(PtrVecH* v) { It r; r.c = v->data + v->size; return r; }
static inline It vendP(void** p) { It r; r.c = p; return r; }
struct RIt {
    It cur;
    RIt(It x) { cur = x; }
    void* operator*() { cur.e = cur.c - 1; return *cur.e; }
    bool operator==(const RIt& b) const { return cur.c == b.cur.c; }
    bool operator!=(const RIt& b) const { return !(*this == b); }
};
static inline RIt rbeginV(PtrVecH* v) { return RIt(vend(v)); }
static inline RIt rbeginP(void** p) { return RIt(vendP(p)); }   // rbegin() from an end pointer
static inline RIt rendP(void** p) { return RIt(vendP(p)); }     // rend() from a begin pointer

extern char lbl_80498BC0[];                 // vtable of the 8-byte class (0x803A61FC)
extern char lbl_80498BE0[];                 // vtable of the class at 0x803A6344
extern char lbl_80498C78[];                 // vtable of the class at 0x803A6A1C
extern char lbl_80498BFC[];                 // "%u_copy" (first string of the TU string pool)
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
extern "C" void* fn_803A6394(void* self, short del) {
    if (self) {
        char* p = (char*)self + 4;
        if (p) { if (p) { if (p) { if (p) { if (p) {
            fn_803A0DE0(p, 0);
        } } } } }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A641C: creates the instance object for `obj` (a factory fn_803EB944 on the global object fn_803EA0CC with the
// interface of obj->v0), lets it adopt obj (v7), builds the name "%u_copy" from obj's id, hands the instance and its name to
// fn_803E2250, tells every child record in d about the instance, wraps (instance, obj), and pushes the node
// (a, instance, obj, d) onto self; returns the instance.
// Register notes: `it` is declared before `inst` (named locals are coloured in declaration order: the loop cursor gets
// r31 and shares it with the temporary v0 result, the instance r30); the field read is volatile only to pin the load
// before the format-literal address like the original (a plain read is sunk behind it).
extern "C" void* fn_803A641C(PtrVecH* self, void* a, void* obj, PtrVec* d) {
    Obj34 o20;
    char s14[12];
    char s8[12];
    void** it;
    void* inst;
    inst = fn_803EB944(fn_803EA0CC(), ((VI*)obj)->k0());
    ((VI*)inst)->k7(obj);
    unsigned long w = ((volatile unsigned long*)obj)[2];
    const char* name = fn_803E11DC(lbl_80498BFC, w);
    fn_8039FB8C(s14, name);
    fn_803E2250(s8, inst, a, s14, 0);
    fn_8038F8CC(s8, 0);
    for (it = d->data; it != d->data + d->size; ++it) {
        void* elem = *it;
        fn_803A8F74(elem, ((void**)elem)[3], inst);
    }
    fn_80413470(&o20, inst, obj);
    fn_804135F0(&o20);
    fn_804136B0(&o20);
    fn_803A6908(self, (unsigned long)a, (unsigned long)inst, (unsigned long)obj, (unsigned long)d);
    fn_804134CC(&o20, -1);
    fn_8038F8CC(s14, 0);
    return inst;
}

// 0x803A6560: returns a global pointer
extern "C" void* fn_803A6560() { return lbl_805510E8; }

// constructor of an 8-byte pair record: the arguments are read right to left (b before a), then stored in order
static inline void Pair2(void** n, void* a, void* b) { n[0] = a; n[1] = b; }

struct Flags8 { unsigned char a : 1; unsigned char b : 1; unsigned char c : 6; };

// 0x803A6568: moves the last element of self to the list at self[4], marks its items 0x40, pops self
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
        Pair2(n, a, b);
    }
    void* node = n;
    PtrVec* v = *(PtrVec**)((char*)self + 0x10);
    if (v->size < v->cap) {
        v->size++;
        unsigned long i = v->size - 1;
        v->data[i] = node;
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
extern "C" void fn_803A6710(PtrVecH* self, void* arg) {
    void* a = 0;
    void* b = 0;
    void* c = 0;
    fn_803A6798(self, &a, &b, &c);
    Obj34 o14;
    fn_80413470(&o14, b, c);
    void* r = fn_80413578(&o14, arg);
    ((VI*)b)->k18(r);
    fn_804134CC(&o14, -1);
}

// 0x803A6798: copies the first three words of the last element of the vector to *a, *b, *c (zeros when empty).
// `en` is declared before `be` on purpose: named locals are coloured in declaration order, which gives the target's
// r7 = end / r8 = begin (declaring them in the other order, or hiding the end pointer in a temporary, swaps them).
extern "C" void fn_803A6798(void* p, void** a, void** b, void** c) {
    PtrVecH* v = (PtrVecH*)p;
    void** en;
    void** be;
    be = v->data;
    if (!(rbeginP(en = be + v->size) == rendP(be))) {
        *a = ((void**)*rbeginP(en))[0];
        *b = ((void**)*rbeginV(v))[1];
        *c = ((void**)*rbeginV(v))[2];
    } else {
        *a = 0;
        *b = 0;
        *c = 0;
    }
}

// 0x803A68C0: returns word 3 of the last element of the vector
extern "C" void* fn_803A68C0(void* p) {
    PtrVecH* v = (PtrVecH*)p;
    return ((void**)*rbeginV(v))[3];
}

// 0x803A6908: pushes a 16-byte node (a, b, c, d) onto the vector of self
// (MSL push_back fast path: size++ first, the element goes to data[size - 1]; the index through a local keeps the
// unscaled `size - 1` instead of folding it into the store displacement)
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
    if (v->size < v->cap) {
        v->size++;
        unsigned long i = v->size - 1;
        v->data[i] = node;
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
extern "C" void* fn_803A6A90(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) { if (self) {
            fn_803A0DE0(self, 0);
        } } } }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A6B0C: empty list head: next = 0, prev = 0, self-link at +8
extern "C" void fn_803A6B0C(void* p) {
    unsigned long* q = (unsigned long*)p;
    q[0] = 0;
    q[1] = 0;
    q[2] = (unsigned long)((char*)p + 4);
}
