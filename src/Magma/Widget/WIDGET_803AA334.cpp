// Magma widget group, packet D0621 (0x803AA334-0x803AA864), speed mode (default "magma" profile).
// Holder layout: {hdr, PtrVec} with the vector at +4 (data, size, cap) and a sub-object at +0x10.

struct PtrVec { void** data; unsigned long size; unsigned long cap; };
struct Holder { void* hdr; PtrVec vec; };

// Vtable view: slot k is the word at byte offset 8 + 4k (CodeWarrior vtables have two header words).
struct VT {
    virtual void k0();
    virtual void* k1(void* a);       // slot 0xc
    virtual void k2();
    virtual void* k3();              // slot 0x14
    virtual void k4();
    virtual long k5(void* a);        // slot 0x1c
};

struct Elem { char pad[0x4c]; VT* f4c; };          // element with a sub-object at +0x4c
struct Node { void* f0; unsigned long f4; unsigned long f8; };
struct ClassDesc {                                  // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern unsigned long lbl_80550FC8, lbl_80550FC0, lbl_80550FA8;  // class ids
extern void* lbl_80550FE0;                                       // event id passed to the notify call
extern void (*lbl_8054DA1C)(void*);                              // Magma delete hook
extern ClassDesc lbl_8053FD78;                                   // static class descriptor of this TU
extern char lbl_80498EA8[], lbl_80497EA0[], lbl_80498DE8[], lbl_80498E90[];
extern char lbl_8053FD90[];                                      // __register_global_object chain node
extern char lbl_8054D880, lbl_8054EC70;          // small data: address only
extern void* lbl_8054EC74;                                       // registrar object (vptr only)

extern "C" {
void fn_803A0C0C(void*, void*, void*);
void fn_803A0C58(void*, void*, void*);
void fn_80402454(void*, void*, long);
void fn_80402514(void*, void*, long);
void fn_803A0DE0(void*, long);
void fn_803A969C(void*, long);
void fn_804012AC(void*);
void fn_80402030(void*);
void fn_804012E8(void*, long);
void fn_802A5A10(void*);
void* fn_803AA7F4(void* self, short del);
void __register_global_object(void* obj, void* dtor, void* chain);
}

// 0x803AA334 / 0x803AA350: call slot 1 of the second object with the first argument
extern "C" void* fn_803AA334(void* a, VT* b) { return b->k1(a); }
extern "C" void* fn_803AA350(void* a, VT* b) { return b->k1(a); }

// 0x803AA36C: empty virtual stub
extern "C" void fn_803AA36C() {}

// 0x803AA370: element count
extern "C" unsigned long fn_803AA370(Holder* self) { return self->vec.size; }

// 0x803AA378: element idx
extern "C" void* fn_803AA378(Holder* self, long idx) { return self->vec.data[idx]; }

// 0x803AA388: append (grows through fn_803A0C0C), then notify the sub-object
extern "C" void fn_803AA388(Holder* self, void* item) {
    if (self->vec.size < self->vec.cap) {
        unsigned long n = self->vec.size + 1;
        self->vec.size = n;
        unsigned long i = n - 1;
        self->vec.data[i] = item;
    } else {
        unsigned char grew = 0;
        fn_803A0C0C(&self->vec, &item, &grew);
    }
    fn_80402454((char*)self + 0x10, lbl_80550FE0, 1);
}

// 0x803AA40C: remove the first element equal to key, notify; returns key or 0
extern "C" void* fn_803AA40C(Holder* self, void* key) {
    void** p = self->vec.data;
    void** end = self->vec.data + self->vec.size;
    while (p != end && *p != key) p++;
    if (p != end) {
        unsigned char tmp = 0;
        fn_803A0C58(&self->vec, p, &tmp);
        fn_80402514((char*)self + 0x10, lbl_80550FE0, 1);
        return key;
    }
    return 0;
}

// NONMATCHING: 93.3% loop layout: the original keeps the element pointer in r3 with an extra branch-target shape
// 0x803AA4A8: first element whose +8 word equals *key, or 0
extern "C" void* fn_803AA4A8(Holder* self, unsigned long* key) {
    void** end = self->vec.data + self->vec.size;
    void** p = self->vec.data;
    for (; p != end; p++) {
        void* e = *p;
        if (((Node*)e)->f8 == *key) return e;
    }
    return 0;
}

// 0x803AA4E4: first element whose visitor (slot 5) accepts the tagged argument of sub->k3()
extern "C" void* fn_803AA4E4(Holder* self, VT* visitor) {
    void** p;
    for (p = self->vec.data; p != self->vec.data + self->vec.size; p++) {
        Elem* e = (Elem*)*p;
        unsigned long* res = (unsigned long*)e->f4c->k3();
        void* arg;
        if ((*res >> 31) == 0) arg = (char*)res + 1;
        else arg = *(void**)((char*)res + 8);
        if (visitor->k5(arg)) return *p;
    }
    return 0;
}

extern "C" void* fn_803AA6B8(Holder* self, short del);

// 0x803AA5A4: deleting destructor (sub-object, vector, base, delete hook)
extern "C" void* fn_803AA5A4(Holder* self, short del) {
    if (self) {
        if ((char*)self + 0x10) { if ((char*)self + 0x10) { if ((char*)self + 0x10) { if ((char*)self + 0x10) {
            fn_803AA6B8((Holder*)((char*)self + 0x10), 0);
        } } } }
        if (&self->vec) { if (&self->vec) { if (&self->vec) { if (&self->vec) { if (&self->vec) {
            fn_803A0DE0(&self->vec, 0);
        } } } } }
        fn_803A969C(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803AA658: class id of this widget class
extern "C" unsigned long fn_803AA658() { return lbl_80550FC8; }

// 0x803AA660 / 0x803AA68C: QueryInterface by class id (self or 0)
extern "C" void* fn_803AA660(void* self, unsigned long id) {
    if (id == lbl_80550FC8) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803AA68C(void* self, unsigned long id) {
    if (id == lbl_80550FC8) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// NONMATCHING: 94.8% the original reads self->+4 and stores 0 computed by subf (x - x) that the compiler folds here
// 0x803AA6B8: deleting-style destructor of the element (owned pointer +0, delete hook)
extern "C" void* fn_803AA6B8(Holder* self, short del) {
    if (self) {
        if (self->hdr) {
            unsigned long z = (unsigned long)self->vec.data;
        self->vec.data = (void**)(z - z);
            lbl_8054DA1C(self->hdr);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803AA734: static initialiser of the TU (class descriptor + registrar object)
extern "C" void fn_803AA734() {
    lbl_8053FD78.name = lbl_80498EA8 + 0x14;
    ClassDesc* d = &lbl_8053FD78;
    d->idptr = &lbl_8054D880;
    d->p8 = 0;
    d->pC = &lbl_8054EC70;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC74);
    lbl_8054EC74 = lbl_80497EA0; fn_80402030(&lbl_8054EC74);
    lbl_8054EC74 = lbl_80498DE8; fn_80402030(&lbl_8054EC74);
    lbl_8054EC74 = lbl_80498E90; fn_80402030(&lbl_8054EC74);
    __register_global_object(&lbl_8054EC74, (void*)fn_803AA7F4, lbl_8053FD90);
}

// 0x803AA7F4: destructor of the registrar object (three nested null checks around the base dtor)
extern "C" void* fn_803AA7F4(void* self, short del) {
    if (self) {
        if (self) { if (self) { fn_804012E8(self, 0); } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803AA858 / 0x803AA864: address of the static class descriptor
extern "C" void* fn_803AA858() { return &lbl_8053FD78; }
extern "C" void* fn_803AA864() { return &lbl_8053FD78; }
