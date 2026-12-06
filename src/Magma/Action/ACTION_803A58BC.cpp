// Magma action TU (packet D0611, 0x803A58BC-0x803A602C): pointer-vector owner class with a registrar
// static initialiser, deleting destructors, factories, class-id getters and QueryInterface-style casts.
// Magma speed mode = the default "magma" profile (no extra header).

struct MgmString { char buf[12]; };
struct MgmKey { unsigned long w0; unsigned long w1; };    // 8-byte key copied from a MgmString
struct MgmPtrVec { void** data; unsigned long count; unsigned long cap; };   // pointer array (data, count, capacity)

struct MgmNode { unsigned long key; void* fn; };                             // 8-byte entry: key word + callback
struct MgmOwner {                                                             // vptr, pointer vector at +4
    void* vptr;
    MgmPtrVec arr;
};
struct MgmInfo { char pad[0x14]; long code; };

struct IObj {                                                                 // virtual slot 0x44 = v15
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(long a, long b);
};

extern char lbl_80498A38[], lbl_80498A54[], lbl_80498A48[], lbl_80497F98[], lbl_80498AE0[], lbl_8053FA84[],
    lbl_8053FA78[];
extern void* (*lbl_8054DA18)(unsigned long, long);                            // Magma new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                                           // Magma delete hook (called through a pointer)
extern unsigned long lbl_80550FA0, lbl_80550F20, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;

extern "C" {
void fn_803A1D40(void* p);                       // base constructor of the sub-object at +4
void fn_803A0DE0(MgmPtrVec* self, short del);    // pointer-vector member destructor
void fn_803A283C(MgmPtrVec* v, unsigned long n); // vector reserve
void fn_803A0C0C(MgmPtrVec* a, void** item, unsigned char* flag);   // vector insert with growth
void fn_80404504(MgmKey* key, const char* name);
void* fn_80400B98(void* pool);                   // pool allocator
long fn_80400FC8(void* registry, void* obj);     // registry contains
void fn_80400E64(void* registry, void* obj);     // registry remove
void fn_8040085C(void* obj, long size, long count, long a, long b);
void __register_global_object(void* obj, void* dtor, void* chain);
void fn_804008CC(void* self, long del);          // base destructor
void* fn_8039F9C0(void* self, short del);        // base deleting destructor
void* fn_8039F97C(void* self);                   // base constructor
void fn_803A4D5C(void* self);                    // constructor of the 0x14-byte action
void fn_803A4910(void* self);
void fn_803A5158(void* self);
void fn_803A548C(void* self);
void* fn_804061E4(void* self, long zero);
void* fn_803AA90C(void* obj);
unsigned char fn_803C9874(void* obj, long size, long flag, long zero);
void fn_803A5C68(MgmOwner* self, const char* name, void* fn);
void fn_803A5A00(MgmOwner* self);
void* fn_803A5C10();
void* fn_803A5BB8();
void fn_803A5B7C();
void fn_803A5B40();
void fn_803A5B04();
void fn_803A5AC8();
void* fn_803A5E58(void* self, short del);
}

// 0x803A58BC: constructor (vptr store, base constructor of the sub-object at +4), returns this
extern "C" void* fn_803A58BC(void* self) {
    *(void**)self = lbl_80498A38;
    fn_803A1D40((char*)self + 4);
    return self;
}

// 0x803A58FC: deleting destructor (release the pointer array through the registry or the delete hook)
// NONMATCHING: 93.8% original saves r25-r31 with _savegpr_25 (we emit stmw); register numbering of the loop differs
extern "C" void* fn_803A58FC(MgmOwner* self, short del) {
    if (self) {
        self->vptr = lbl_80498A38;
        unsigned long n = self->arr.count;
        for (unsigned long i = 0; i < n; i++) {
            void* p = self->arr.data[i];
            if (p && p) {
                if (fn_80400FC8(lbl_8053FA84, p)) fn_80400E64(lbl_8053FA84, p);
                else lbl_8054DA1C(p);
            }
        }
        if ((char*)self + 4 && (char*)self + 4 && (char*)self + 4 && (char*)self + 4 && (char*)self + 4) fn_803A0DE0(&self->arr, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A59FC: empty
extern "C" void fn_803A59FC() {}

// 0x803A5A00: constructor (reserve 6 entries, register six named callbacks)
extern "C" void fn_803A5A00(MgmOwner* self) {
    if (self->arr.cap < 6) fn_803A283C(&self->arr, 6);
    fn_803A5C68(self, lbl_80498A54, (void*)fn_803A5C10);
    fn_803A5C68(self, lbl_80498A54 + 5, (void*)fn_803A5BB8);
    fn_803A5C68(self, lbl_80498A54 + 0xe, (void*)fn_803A5B7C);
    fn_803A5C68(self, lbl_80498A54 + 0x17, (void*)fn_803A5B40);
    fn_803A5C68(self, lbl_80498A54 + 0x1f, (void*)fn_803A5B04);
    fn_803A5C68(self, lbl_80498A54 + 0x2e, (void*)fn_803A5AC8);
}

// 0x803A5AC8: create a 0x14-byte action and construct it
extern "C" void fn_803A5AC8() {
    void* p = lbl_8054DA18(0x14, 0);
    if (p) fn_803A4D5C(p);
}

// 0x803A5B04: as above, constructor fn_803A4910
extern "C" void fn_803A5B04() {
    void* p = lbl_8054DA18(0x14, 0);
    if (p) fn_803A4910(p);
}

// 0x803A5B40: as above, constructor fn_803A5158
extern "C" void fn_803A5B40() {
    void* p = lbl_8054DA18(0x14, 0);
    if (p) fn_803A5158(p);
}

// 0x803A5B7C: as above, constructor fn_803A548C
extern "C" void fn_803A5B7C() {
    void* p = lbl_8054DA18(0x14, 0);
    if (p) fn_803A548C(p);
}

// 0x803A5BB8: create a 0x14-byte object, base constructor, then its vptr
// NONMATCHING: 99.8% the null test uses a copy in r31 (cmpwi r31) where we test r3
extern "C" void* fn_803A5BB8() {
    void* p = lbl_8054DA18(0x14, 0);
    if (p) {
        fn_8039F97C(p);
        *(void**)p = lbl_80497F98;
    }
    return p;
}

// 0x803A5C10: as above with vptr lbl_80498AE0
// NONMATCHING: 99.8% the null test uses a copy in r31 (cmpwi r31) where we test r3
extern "C" void* fn_803A5C10() {
    void* p = lbl_8054DA18(0x14, 0);
    if (p) {
        fn_8039F97C(p);
        *(void**)p = lbl_80498AE0;
    }
    return p;
}

// 0x803A5C68: append a {key, callback} node (key copied from a MgmString built from name)
// NONMATCHING: 97.6% the node is built in a temp (the zeroing is the allocation's null test) and p is stored after it;
// the index is the old count (stored count = n+1) but the original keeps a subi of the new count, which we fold
extern "C" void fn_803A5C68(MgmOwner* self, const char* name, void* fn) {
    MgmKey key;
    fn_80404504(&key, name);
    MgmNode* t;
    if (((unsigned char*)lbl_8053FA84)[8]) t = (MgmNode*)fn_80400B98(lbl_8053FA84);
    else t = (MgmNode*)lbl_8054DA18(8, 0);
    if (t) t->key = 0;
    MgmNode* p = t;
    p->key = key.w0;
    p->fn = fn;
    if (self->arr.count < self->arr.cap) {
        unsigned long n = self->arr.count;
        self->arr.count = n + 1;
        self->arr.data[n] = p;
    } else {
        unsigned char z = 0;
        fn_803A0C0C(&self->arr, (void**)&p, &z);
    }
}

// 0x803A5D40: find the node with this key and call its callback (or create a default object)
// NONMATCHING: 80.9% loop branch sense and the out-of-line callback call differ (loop exit / found paths)
extern "C" void* fn_803A5D40(MgmOwner* self, void** key) {
    unsigned long n = self->arr.count;
    long idx = 0;
    unsigned long off = 0;
    for (unsigned long i = 0; i < n; i++) {
        MgmNode* e = *(MgmNode**)((char*)self->arr.data + off);
        if (e->key != (unsigned long)*key) { off += 4; idx++; }
        else goto found;
    }
    idx = -1;
found:
    if (idx != -1) {
        MgmNode* node = (MgmNode*)self->arr.data[idx];
        if (node->fn) return ((void* (*)(void*))node->fn)(node);
    }
    void* p = lbl_8054DA18(0x14, 0);
    if (p) return fn_8039F97C(p);
    return p;
}

// 0x803A5DEC: static initialiser of the registry (pool object, name string, global chain)
// NONMATCHING: 82.7% the original materialises the name string (lis/addi/addi r7) before the registry address (lis r31); we do the reverse, the rest is identical
extern "C" void fn_803A5DEC() {
    char* name = lbl_80498A54 + 0x4f;
    fn_8040085C((void*)lbl_8053FA84, 8, 0, 0x20, (long)name);
    *(void**)lbl_8053FA84 = lbl_80498A48;
    __register_global_object((void*)lbl_8053FA84, (void*)fn_803A5E58, (void*)lbl_8053FA78);
}

// 0x803A5E58: scalar deleting destructor (base destructor fn_804008CC, delete hook)
extern "C" void* fn_803A5E58(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A5EC4: scalar deleting destructor (base deleting destructor fn_8039F9C0)
extern "C" void* fn_803A5EC4(void* self, short del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A5F30: look up the owner object and call its slot 15 (virtual), then store the result byte
extern "C" void* fn_803A5F30(void* self, MgmInfo* info, unsigned char* out) {
    *out = 0;
    void* h = fn_804061E4(self, 0);
    IObj* obj = (IObj*)fn_803AA90C(*(void**)((char*)h + 0x10));
    if (obj) {
        obj->v15(0, 0);
        if (info && info->code >= 0) *out = fn_803C9874(obj, info->code, 0, 0);
    }
    return 0;
}

// 0x803A5FD4: class id of the base
extern "C" unsigned long fn_803A5FD4() { return lbl_80550FA0; }

// 0x803A5FDC: QueryInterface by class id (this or 0)
extern "C" void* fn_803A5FDC(void* self, unsigned long id) {
    if (id == lbl_80550FA0) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803A602C: same as fn_803A5FDC (second TU copy of the cast)
extern "C" void* fn_803A602C(void* self, unsigned long id) {
    if (id == lbl_80550FA0) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
