// Magma widget class kit (packet D0643): ctor, deleting destructors, map/list helpers, QueryInterface-style casts.
// Speed mode = the default "magma" profile (no extra header).

struct Flags3c { unsigned char a:1, b:1, c:1, d:1, e:1, f:1, g:1, h:1; };
struct Node8 { void* vptr; long f4; long f8; };    // allocated object: vptr, refcount, payload
struct W {
    void* vptr;             // 0x00
    char pad04[0x28];
    void* p2c;              // 0x2c
    char pad30[0x0c];
    Flags3c f3c;            // 0x3c
    char pad3d[0x2b];
    char m68[4];            // 0x68 map (tree header)
    char m6c[0x18];         // 0x6c list
};

struct VNode { virtual void v0(); virtual void* v1(unsigned long a); };
struct VSrc {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8();
};
struct VCb {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(void* a);
};

extern char lbl_80499AB0[];                        // vtable of this class
extern unsigned long lbl_80551190;                 // small-data value
extern unsigned long lbl_80551178, lbl_80550F28, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern char lbl_80540FA8[];                        // class-id static object (address)
extern unsigned long lbl_8054EEA0;                 // default value object (address and value)
extern unsigned long lbl_80551280;                 // default value
extern char lbl_80540388[];                        // static object with a flag byte at +8
extern char lbl_80540F38[];                        // pool object
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80499020[];   // vtables of the allocated node class
extern void* (*lbl_8054DA18)(unsigned long, long); // operator new hook of Magma
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)

extern "C" {
void fn_803B08EC(void* self);                      // base-class ctor
void fn_803B7D50(void* p);                         // member ctor (+0x68)
void fn_803B7DD8(void* p);                         // member ctor (+0x6c)
void fn_803B7D5C(void* p);                         // member dtor
void fn_803B7CD4(void* p);                         // member dtor: destroy the tree/node at *p, then *p = 0
void fn_803B0CF4(void* self);
void* fn_803B0A14(void* self, long del);           // base-class destructor
void fn_802A5A10(void* p);                         // operator delete
long fn_803B7EFC(void* map);
void fn_803B7EF0(void* a, void* b);
void fn_803B7E30(void* out, void* obj);            // iterator begin (sret)
long fn_803B7E04(void* it);
void* fn_803B7DF8(void* it);
void* fn_803B7DE4(void* it);
void fn_803B7F80(void* map, void* a, void* b);
void fn_803B7DF0(void* it);
void fn_803B7E7C(long* out, void* it);
void* fn_803C9F28(void* p2c, long* key);
long* fn_803B7E68(void* it);
long fn_803B7E8C(void* it);
void fn_803B7E74(void* it);
void fn_803B7F04(void* map);
void fn_803B7EB8(void* it, void* list);
void fn_803B83B0(void* map, unsigned long* key, void* p);
void fn_803B8280(void* map, unsigned long* key);
void fn_803B8120(void* map, unsigned long n, unsigned long flag);
long fn_803B8544(void* map, unsigned long* key, long* out);
long fn_803B85DC(void* map, unsigned char* byte, unsigned long n, long* out);
void fn_803B8058(void* map, long del);
void* fn_80400B98(void);
void fn_804012E8(void* self, long del);
void fn_80400E64(void* pool, void* obj);
long fn_80400FC8(void* pool, void* obj);
void* fn_803DE554(void* p);
void* fn_803B780C(void* self);
long fn_803B7A84(void* owner, unsigned long* key);
void fn_803B7A80(void* self, unsigned long* key, void* p);
void fn_803B7B5C(void* self, unsigned long* key, void* p5, long flag);
long fn_803D3BCC(void* p, unsigned char* key);
}

// 0x803B7288: constructor (base ctor, vtable, two members, flag bits)
extern "C" W* fn_803B7288(W* self) {
    fn_803B08EC(self);
    self->vptr = lbl_80499AB0;
    char* m = self->m68;
    fn_803B7D50(m);
    fn_803B7DD8(m + 4);
    self->f3c.a = 1;
    self->f3c.c = 1;
    return self;
}

// 0x803B72F8: scalar deleting destructor (member dtor, operator delete)
extern "C" void* fn_803B72F8(void* self, short del) {
    if (self) {
        fn_803B7D5C(self);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803B7350: scalar deleting destructor of a holder (destroys *self)
extern "C" void* fn_803B7350(void* self, short del) {
    if (self) {
        if (self) fn_803B7CD4(self);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803B73AC: scalar deleting destructor of the widget (members at +0x68/+0x6c, base dtor, pool or delete hook)
extern "C" W* fn_803B73AC(W* self, short del) {
    if (self) {
        char* p = self->m68;
        if (p) {
            if (p + 4) fn_803B7D5C(p + 4);
            if (p) { if (p) fn_803B7CD4(p); }
        }
        fn_803B0A14(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80540F38, self)) fn_80400E64(lbl_80540F38, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803B747C: copy the map of b into a (both maps at +0x68; the iterator loop copies entries)
extern "C" void fn_803B747C(W* a, W* b) {
    fn_803B0CF4(a);
    if (fn_803B7EFC(b->m68)) {
        fn_803B7EF0(a->m68, b->m68);
        return;
    }
    char tmp[8];
    fn_803B7E30(tmp, b->m68);
    while (!fn_803B7E04(tmp)) {
        long k = *(long*)((char*)fn_803B7DF8(tmp) + 8);
        void* q = fn_803B7DE4(tmp);
        fn_803B7F80(a->m68, q, &k);
        fn_803B7DF0(tmp);
    }
}

// 0x803B7524: forwards to virtual slot 0x50 of the second object, with the first as argument (tail call)
extern "C" void fn_803B7524(void* a, VCb* b) {
    b->v18(a);
}

// 0x803B7540: empty
extern "C" void fn_803B7540() {
}

// 0x803B7544: same forwarder as 0x803B7524
extern "C" void fn_803B7544(void* a, VCb* b) {
    b->v18(a);
}

// 0x803B7560: returns 1 if the key byte maps to a non-zero entry in the table of the third argument
extern "C" long fn_803B7560(void* a, unsigned char* b, void* c) {
    void* p = fn_803DE554(c);
    if (!p) return 0;
    unsigned char key = *b;
    return fn_803D3BCC(p, &key) != 0;
}

// 0x803B75BC: insert (base + 5*key) into the map at +0x68
// NONMATCHING: 92.9% byte key kept in a register then truncated after the 0xff test (layout)
extern "C" void fn_803B75BC(W* self, unsigned char* k, long base) {
    unsigned long t = *k;
    if (t == 0xff) t = 8;
    unsigned char c = t;
    long v = base + c * 5;
    fn_803B7A84(self->m68, (unsigned long*)&v);
}

// 0x803B7608: insert with a second value; a is the value read from the pointer argument
// NONMATCHING: 93.9% byte key layout as in 803B75BC; local slot order differs
extern "C" void fn_803B7608(W* self, unsigned char* k, long base, long* p) {
    long v;
    long a = *p;
    unsigned long t = *k;
    if (t == 0xff) t = 8;
    unsigned char c = t;
    v = base + c * 5;
    fn_803B7F80(self->m68, &v, &a);
}

// 0x803B7660: walks the list at +0x6c and maps each entry into the map at +0x68; returns 0 on a failed lookup
// NONMATCHING: 87.5% 8 saved registers: stmw prologue/epilogue instead of _savegpr_24/_restgpr_24 (flags); register numbering permuted (r27 self, r30 result, r29 p2c, r31 lbl in the original); logic verified block by block
extern "C" long fn_803B7660(W* self) {
    long r30 = 1;
    void* p2c = fn_803B780C(self);
    if (p2c) {
        char it[8];
        fn_803B7EB8(it, self->m6c);
        unsigned long r31 = lbl_80551190;
        while (!fn_803B7E8C(it)) {
            long t10;
            fn_803B7E7C(&t10, it);
            void* r28 = 0;
            if (t10) {
                long v = t10;
                void* p = fn_803C9F28(p2c, &v);
                if (p) r28 = ((VNode*)p)->v1(r31);
                if (!r28) r30 = 0;
            }
            unsigned long k = *(unsigned long*)fn_803B7E68(it);
            unsigned long r24 = k % 5;
            unsigned long n2 = *(unsigned long*)fn_803B7E68(it);
            unsigned long t = n2 < 0x28 ? (unsigned char)(n2 / 5) : 0xff;
            if (t == 0xff) t = 8;
            unsigned char c = t;
            long v2 = c * 5 + r24;
            fn_803B7A80(self->m68, (unsigned long*)&v2, r28);
            fn_803B7E74(it);
        }
        fn_803B7F04(self->m68);
    }
    return r30;
}

// 0x803B77BC: QueryInterface by class id (this or 0)
extern "C" void* fn_803B77BC(void* self, unsigned long id) {
    if (id == lbl_80551178) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803B780C / 0x803B7814: getter of the +0x2c pointer
extern "C" void* fn_803B780C(void* self) { return ((W*)self)->p2c; }
extern "C" void* fn_803B7814(void* self) { return ((W*)self)->p2c; }

// 0x803B781C: scalar deleting destructor (no members)
extern "C" void* fn_803B781C(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803B7860 / 0x803B786C: address of the static object
extern "C" void* fn_803B7860() { return lbl_80540FA8; }
extern "C" void* fn_803B786C() { return lbl_80540FA8; }

// 0x803B7878: creates a node (static flag picks the allocator), stores it in *out, takes a reference
// NONMATCHING: 99.9% branch sense of the default pointer test (lbl_8054EEA0)
extern "C" void fn_803B7878(void** out, W* owner, VSrc* src) {
    unsigned long* p = (unsigned long*)src->v8();
    if (!p) p = &lbl_8054EEA0;
    unsigned long r30 = *p;
    Node8* n;
    unsigned char* g = (unsigned char*)lbl_80540388;
    if (g[8] == 0) n = (Node8*)fn_80400B98();
    else n = (Node8*)(*lbl_8054DA18)(0xc, 0);
    if (n) {
        long key = r30;
        long r = fn_803B7A84(owner->m68, (unsigned long*)&key);
        n->vptr = lbl_80497488;
        n->f4 = 0;
        n->vptr = lbl_8049C9E0;
        n->vptr = lbl_80499020;
        n->f8 = r;
    }
    *out = n;
    if (n) n->f4++;
}

// 0x803B7978: inserts a value taken from two virtual getters into the map at +0x68
// NONMATCHING: 96.8% branch sense of the default-value test (lbl_80551280)
extern "C" void fn_803B7978(W* self, VSrc* owner, VSrc* src) {
    unsigned long* p1 = (unsigned long*)src->v8();
    if (!p1) p1 = &lbl_8054EEA0;
    unsigned long r31 = *p1;
    unsigned long* q = (unsigned long*)owner->v8();
    unsigned long r5 = q ? *q : lbl_80551280;
    unsigned long tmp = r31;
    fn_803B7B5C(self->m68, &tmp, (void*)r5, 1);
}

// 0x803B7A14: scalar deleting destructor (base dtor + operator delete)
extern "C" void* fn_803B7A14(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) { if (self) fn_804012E8(self, 0); } } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803B7A80: forwards to 0x803B83B0 (tail call)
extern "C" void fn_803B7A80(void* self, unsigned long* key, void* p) {
    fn_803B83B0(self, key, p);
}

// 0x803B7A84: map lookup/insert helper, returns the found value or 0
// NONMATCHING: 99.9% branch layout of the c != 0xff test
extern "C" long fn_803B7A84(void* owner, unsigned long* key) {
    long tmp;
    if (fn_803B8544(owner, key, &tmp)) return tmp;
    long found = 0;
    unsigned long n = *key;
    unsigned char c;
    if (n >= 0x28) c = 0xff;
    else c = (unsigned char)(n / 5);
    if (c != 0xff) {
        unsigned char b = 0xff;
        if (fn_803B85DC(owner, &b, n % 5, &tmp)) found = 1;
    }
    return found ? tmp : 0;
}

// 0x803B7B5C: map store with flags (4 args: map, key, value, flag)
// NONMATCHING: 96.6% 7 saved registers: stmw prologue/epilogue instead of _savegpr_25/_restgpr_25 (flags); logic verified
extern "C" void fn_803B7B5C(void* self, unsigned long* key, void* p5, long flag) {
    unsigned long n = *key;
    unsigned long t;
    if (n >= 0x28) t = 0xff;
    else t = n / 5;
    unsigned char c = t;
    long none = (c == 0xff);
    long ra = 0, rb = 0;
    if (p5 == 0) {
        if (none) ra = 1;
        else {
            unsigned char byte = 0xff;
            if (fn_803B85DC(self, &byte, n % 5, 0)) rb = 1;
            else ra = 1;
        }
    } else rb = 1;
    if (rb) fn_803B83B0(self, key, p5);
    else if (ra) fn_803B8280(self, key);
    if (none) {
        if (flag) fn_803B8120(self, *key % 5, 0);
        else if (!p5) fn_803B8120(self, *key % 5, 1);
    }
}

// 0x803B7CD4: destroys the tree/node pointed to by p, then clears it
extern "C" void fn_803B7CD4(void* p) {
    void* r31 = *(void**)p;
    if (r31) {
        if (r31) { if (r31) { if (r31) { if (r31) { if (r31) fn_803B8058(r31, 0); } } } }
        if (r31) lbl_8054DA1C(r31);
    }
    *(void**)p = 0;
}
