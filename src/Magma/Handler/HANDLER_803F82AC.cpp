// Magma "Handler" TU, packet D0723 (speed mode = default "magma" profile, no include).
// 0x803F82AC-0x803F8764: two pointer-vector owners. Owner = vptr + MgmPtrVec at +4 (lbl_8049DCB8);
// Keyed = vptr + key + MgmPtrVec at +0xC (lbl_8049DCC8). Constructors, deleting destructors, push, erase,
// keyed lookup, two virtual tail calls (slots 0x114 and 0x118) and a few empty functions.
struct MgmPtrVec { void** data; unsigned long count; unsigned long cap; };      // pointer array (data, count, capacity)

struct Owner { void* vptr; MgmPtrVec vec; };                                    // vec at +4
struct Keyed { void* vptr; void* f4; unsigned long key; MgmPtrVec vec; };       // key at +8, vec at +0xC

// virtual slot k is at byte offset 8 + 4k of the vtable (two header words): slots 3, 67 and 68 are used here
struct Elem { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(long); };
struct Iface {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66();
    virtual void v67(void* a);                                                 // slot 0x114
    virtual void v68(void* a);                                                 // slot 0x118
};

extern char lbl_8049DCB8[];                       // vtable of Owner
extern char lbl_8049DCC8[];                       // vtable of Keyed
extern void (*lbl_8054DA1C)(void*);               // Magma operator delete hook (called through a pointer)
extern unsigned long lbl_805512B8;                // 4-byte global (sda21)

extern "C" {
void fn_803A1D40(void* p);                        // zeroes a 12-byte MgmPtrVec
void* fn_803A0DE0(MgmPtrVec* self, short del);    // MgmPtrVec destructor (frees storage)
void fn_803A0C0C(MgmPtrVec* a, void** item, unsigned char* flag);   // push with growth
void fn_803A0C58(MgmPtrVec* a, void** pos, unsigned char* flag);    // erase at pos
void fn_803D05EC(void* self);                     // base-class constructor of Keyed
void fn_803D0608(void* self, short del);          // base-class destructor of Keyed
void fn_80404504(unsigned long* key);             // builds a key value on the stack
void fn_803F86E0(Keyed* self);                    // clears the child list, defined below
void* fn_803F8480(Owner* self, unsigned long* key);
void* fn_803F863C(Keyed* self, unsigned long* key);
}

// 0x803F82AC: constructor of Owner
extern "C" void* fn_803F82AC(Owner* self) {
    self->vptr = lbl_8049DCB8;
    fn_803A1D40(&self->vec);
    return self;
}

// 0x803F82EC: deleting destructor of Owner (the vptr is not written here)
extern "C" void* fn_803F82EC(Owner* self, short del) {
    if (self) {
        MgmPtrVec* a = &self->vec;
        if (a) if (a) if (a) if (a) if (a) fn_803A0DE0(a, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F8374: empty
extern "C" void fn_803F8374() {}

// 0x803F8378: push an item onto Owner's vector
extern "C" void fn_803F8378(Owner* self, void* item) {
    unsigned long n = self->vec.count;
    if (n < self->vec.cap) {
        self->vec.count = n + 1;
        unsigned long idx = self->vec.count - 1;
        self->vec.data[idx] = item;
    } else {
        unsigned char flag = 0;
        fn_803A0C0C(&self->vec, &item, &flag);
    }
}

// 0x803F83E0: erase the first entry equal to key from Owner's vector
extern "C" void fn_803F83E0(Owner* self, void* key) {
    void** end = self->vec.data + self->vec.count;
    for (void** p = self->vec.data; p != end; p++) {
        if (*p == key) {
            unsigned char flag = 0;
            fn_803A0C58(&self->vec, p, &flag);
            break;
        }
    }
}

// 0x803F8444: builds a key on the stack and looks it up in Owner's children
extern "C" void fn_803F8444(Owner* self) {
    unsigned long key[3];
    fn_80404504(key);
    fn_803F8480(self, key);
}

// 0x803F8480: first child of Owner whose vector holds the key (returns the child or 0)
extern "C" void* fn_803F8480(Owner* self, unsigned long* key) {
    for (void** p = self->vec.data; p != self->vec.data + self->vec.count; p++) {
        void* r = fn_803F863C((Keyed*)*p, key);
        if (r) return r;
    }
    return 0;
}

// 0x803F84FC: constructor of Keyed
extern "C" void* fn_803F84FC(Keyed* self) {
    fn_803D05EC(self);
    self->vptr = lbl_8049DCC8;
    fn_803A1D40(&self->vec);
    return self;
}

// 0x803F8540: deleting destructor of Keyed
extern "C" void* fn_803F8540(Keyed* self, short del) {
    if (self) {
        self->vptr = lbl_8049DCC8;
        fn_803F86E0(self);
        MgmPtrVec* a = &self->vec;
        if (a) if (a) if (a) if (a) if (a) fn_803A0DE0(a, 0);
        fn_803D0608(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F85E4: tail call of virtual slot 0x114 of b with a
extern "C" void fn_803F85E4(void* a, void* b) {
    ((Iface*)b)->v67(a);
}

// 0x803F8600: empty
extern "C" void fn_803F8600() {}

// 0x803F8604: tail call of virtual slot 0x118 of b with a
extern "C" void fn_803F8604(void* a, void* b) {
    ((Iface*)b)->v68(a);
}

// 0x803F8620: empty
extern "C" void fn_803F8620() {}

// 0x803F8624: element count of Keyed's vector
extern "C" unsigned long fn_803F8624(Keyed* self) {
    return self->vec.count;
}

// 0x803F862C: element idx of Keyed's vector
extern "C" void* fn_803F862C(Keyed* self, unsigned long idx) {
    return self->vec.data[idx];
}

// NONMATCHING: 93.3% the compiler emits an extra nop between the entry branch and the loop body (the original has none);
// six loop shapes (for/while/do, return element or pointer, break) all give the same 64-byte layout
// 0x803F863C: first element of Keyed's vector whose key equals *key (or 0)
extern "C" void* fn_803F863C(Keyed* self, unsigned long* key) {
    void** end = self->vec.data + self->vec.count;
    for (void** p = self->vec.data; p != end; p++) {
        Keyed* e = (Keyed*)*p;
        if (e->key == *key) return e;
    }
    return 0;
}

// 0x803F8678: push an item onto Keyed's vector
extern "C" void fn_803F8678(Keyed* self, void* item) {
    unsigned long n = self->vec.count;
    if (n < self->vec.cap) {
        self->vec.count = n + 1;
        unsigned long idx = self->vec.count - 1;
        self->vec.data[idx] = item;
    } else {
        unsigned char flag = 0;
        fn_803A0C0C(&self->vec, &item, &flag);
    }
}

// NONMATCHING: 97.5% the loop head loads data and count in the other register order; count reset by register copy
// 0x803F86E0: calls virtual slot 0x14 (arg 1) on every child, then empties Keyed's vector
extern "C" void fn_803F86E0(Keyed* self) {
    void** p = self->vec.data;
    while (p != self->vec.data + self->vec.count) {
        if (*p) ((Elem*)*p)->v3(1);
        p++;
    }
    unsigned long t = self->vec.count;
    self->vec.count = t - self->vec.count;
}

// 0x803F875C: 4-byte global
extern "C" unsigned long fn_803F875C() {
    return lbl_805512B8;
}
