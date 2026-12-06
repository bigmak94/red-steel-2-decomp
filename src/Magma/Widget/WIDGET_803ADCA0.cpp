// The packet's "magma" profile has -use_lmw_stmw on; the targets here save 5 registers with _savegpr (lmw off).
#pragma use_lmw_stmw off
// Magma widget container helpers (packet D0627, speed mode = default "magma" profile, no extra header).
// MgmW: vectors {data, n, cap} at +0x10 (V10), +0x1c (V1C), +0x34 (V34), +0x5c (V5C); short pairs at +0x44/+0x48;
// pointer at +0x50; refresh result (min of the +0x18 keys) at +0x68; embedded subobject at +0x6c.

struct MgmString { char buf[12]; };

struct Vec {
    void** data;
    unsigned long n;
    unsigned long cap;
};

struct MgmW {
    char p0[0x10];
    Vec v10;                    // 0x10
    Vec v1c;                    // 0x1c
    char p28[0x0c];
    Vec v34;                    // 0x34
    char p40[4];
    short s44;                  // 0x44
    short s46;                  // 0x46
    short s48;                  // 0x48
    short s4a;                  // 0x4a
    char p4c[4];
    void* p50;                  // 0x50
    char p54[8];
    Vec v5c;                    // 0x5c
    long i68;                   // 0x68
    char sub6c[4];              // 0x6c: embedded subobject, passed by address
};

struct MgmObj {                 // element of V10 / V1C / V5C: virtual calls + key word at +8 + u16 at +0x18
    virtual void* v0();         // 0x08
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();         // 0x28
    virtual void v9(void* a);   // 0x2c
    char pad4[4];
    unsigned long key;          // 0x08
    char pc[0x0c];
    unsigned short u18;         // 0x18
};

struct E34 {                    // element of V34: name object with a value word at +0xc
    char pad[0xc];
    long val;
};

struct MgmRefS { void* vptr; long count; short a; short b; };   // ref-counted object (3 vptr stores)
struct MgmRefP { void* vptr; long count; void* p; };            // ref-counted object (pointer at +8)

struct Mgr { char p0[0x9c]; void (*cb)(void* self); };         // singleton with a callback at +0x9c

extern void* (*lbl_8054DA18)(unsigned long size, unsigned long flags);  // allocator hook (called through a pointer)
extern void (*lbl_8054DA1C)(void*);                                      // delete hook
extern unsigned long lbl_80551130;                                       // class id
extern Mgr* lbl_8054EB10;                                                // singleton
extern short lbl_8054EE74;                                               // 2-byte default value
extern void* lbl_80551280;                                               // default pointer value (-1)
extern char lbl_80540198[0x1e4];                                         // static object (address only)
extern unsigned char lbl_805403B0[0x1c];                                          // pool descriptor (byte +8 = enabled)
extern unsigned char lbl_80540388[0x1c];                                          // pool descriptor (byte +8 = enabled)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80499054[], lbl_80499020[];   // vtables

extern "C" {
void fn_8039FB8C(MgmString* s, const char* text);          // MgmString::MgmString(const char*)
void fn_8039A4D0(void* obj, MgmString* name);
long fn_8039ADDC(void* elem, MgmString* name);
void fn_8038F8CC(MgmString* s, long del);                  // MgmString::~MgmString
void fn_803CE88C(void* a, void* b, void* c);
void fn_803A0C0C(void* vec, void* valptr, unsigned char* flag);   // vector slow path: push
void fn_803A0C58(void* vec, void** pos, unsigned char* flag);     // vector erase at pos
void fn_80402454(void* sub, void* v, long flag);
void fn_80402514(void* sub, void* v, long flag);
void* fn_80400B98();                                        // pool allocation
long fn_80400FC8(void* pool, void* obj);
void fn_80400E64(void* pool, void* obj);
void fn_803EFF80(void* self, long del);                     // base-class destructor
void fn_804044E4(unsigned long* out);
void fn_802A5A10(void* p);                                  // operator delete
}
extern "C" void fn_803AE0CC(MgmW* self);

// 0x803ADCA0: creates a named element (alloc 0x10, name, value at +0xc) and pushes it into V34
extern "C" void fn_803ADCA0(MgmW* self, const char* name, long val) {
    MgmString s;
    unsigned char flag;
    char created = 0;
    E34* e = (E34*)lbl_8054DA18(0x10, 0);
    if (e) {
        fn_8039FB8C(&s, name);
        created = 1;
        fn_8039A4D0(e, &s);
        e->val = val;
    }
    void* o = e;
    if (self->v34.n < self->v34.cap) {
        unsigned long idx = self->v34.n + 1;
        self->v34.n = idx;
        void** slot = self->v34.data + (idx - 1);
        *slot = o;
    } else {
        flag = 0;
        fn_803A0C0C(&self->v34, &o, &flag);
    }
    if (created) fn_8038F8CC(&s, 0);
}

// 0x803ADD7C: finds the V34 element whose name matches; returns its value or 0
// NONMATCHING: 99.0% register assignment of the vector pointer and the string pointer (logic identical)
extern "C" long fn_803ADD7C(MgmW* self, const char* name) {
    MgmString s;
    void** p = self->v34.data;
    MgmString* sp = &s;
    while (p != self->v34.data + self->v34.n) {
        fn_8039FB8C(&s, name);
        long found = fn_8039ADDC(*p, &s);
        fn_8038F8CC(sp, 0);
        if (found) return ((E34*)*p)->val;
        p++;
    }
    return 0;
}

// 0x803ADE18: sets the pointer at +0x50 after calling fn_803CE88C on every V1C element
extern "C" void fn_803ADE18(MgmW* self, void* v) {
    for (void** p = self->v1c.data; p != self->v1c.data + self->v1c.n; p++)
        fn_803CE88C(*p, v, self->p50);
    self->p50 = v;
}

// 0x803ADE8C: appends an object to V1C, calls v->v9(self) and registers v->v0() in the subobject
// NONMATCHING: 93.9% vector push: target keeps n+1 in a register and indexes with (n+1)-1
extern "C" void fn_803ADE8C(MgmW* self, MgmObj* v) {
    if (self->v1c.n < self->v1c.cap) {
        self->v1c.n++;
        self->v1c.data[self->v1c.n - 1] = v;
    } else {
        unsigned char flag = 0;
        fn_803A0C0C(&self->v1c, &v, &flag);
    }
    v->v9(self);
    fn_80402454(self->sub6c, v->v0(), 1);
}

// 0x803ADF3C: class id getter
extern "C" unsigned long fn_803ADF3C() { return lbl_80551130; }

// 0x803ADF44: appends an object to V10, calls v->v9(self), registers v->v0() and refreshes the minimum key
// NONMATCHING: 94.1% vector push: same index form as fn_803ADE8C
extern "C" void fn_803ADF44(MgmW* self, MgmObj* v) {
    if (self->v10.n < self->v10.cap) {
        self->v10.n++;
        self->v10.data[self->v10.n - 1] = v;
    } else {
        unsigned char flag = 0;
        fn_803A0C0C(&self->v10, &v, &flag);
    }
    v->v9(self);
    fn_80402454(self->sub6c, v->v0(), 1);
    fn_803AE0CC(self);
}

// 0x803ADFFC: removes key from V10 (if present), calls key->v9(0), unregisters, refreshes; returns key or 0
extern "C" MgmObj* fn_803ADFFC(MgmW* self, MgmObj* key) {
    void** p = self->v10.data;
    void** end = p + self->v10.n;
    while (p != end && *p != key) p++;
    if (p != end) {
        unsigned char flag = 0;
        fn_803A0C58(&self->v10, p, &flag);
        key->v9(0);
        fn_80402514(self->sub6c, key->v0(), 1);
        fn_803AE0CC(self);
        return key;
    }
    return 0;
}

// 0x803AE0CC: refreshes +0x68 with the smallest u16 key of the V10 elements (-1 when empty)
// NONMATCHING: 91.7% loop head: an extra nop and the compare layout of the || test
extern "C" void fn_803AE0CC(MgmW* self) {
    self->i68 = -1;
    for (unsigned long i = 0; i < self->v10.n; i++) {
        unsigned short e = ((MgmObj*)self->v10.data[i])->u18;
        if (self->i68 > e || self->i68 == -1) self->i68 = e;
    }
}

// 0x803AE11C: manager callback, then the V10 element whose key equals *key (or 0)
extern "C" MgmObj* fn_803AE11C(MgmW* self, unsigned long* key) {
    if (lbl_8054EB10->cb) lbl_8054EB10->cb(lbl_8054EB10);
    void** end = self->v10.data + self->v10.n;
    for (void** p = self->v10.data; p != end; p++)
        if (((MgmObj*)*p)->key == *key) return (MgmObj*)*p;
    return 0;
}

// 0x803AE1A4: as fn_803AE11C with a key built by fn_804044E4
// NONMATCHING: 96.4% register assignment of the end pointer against the key
extern "C" MgmObj* fn_803AE1A4(MgmW* self) {
    unsigned long k;
    fn_804044E4(&k);
    if (lbl_8054EB10->cb) lbl_8054EB10->cb(lbl_8054EB10);
    void** end = self->v10.data + self->v10.n;
    for (void** p = self->v10.data; p != end; p++)
        if (((MgmObj*)*p)->key == k) return (MgmObj*)*p;
    return 0;
}

// 0x803AE228: the V1C element whose key equals *key (or 0)
// NONMATCHING: 93.3% an extra nop at the loop head (return inside a for loop)
extern "C" MgmObj* fn_803AE228(MgmW* self, unsigned long* key) {
    void** end = self->v1c.data + self->v1c.n;
    for (void** p = self->v1c.data; p != end; p++)
        if (((MgmObj*)*p)->key == *key) return (MgmObj*)*p;
    return 0;
}

// 0x803AE264: as fn_803AE228 with a key built by fn_804044E4
// NONMATCHING: 95.6% register assignment of the end pointer against the key
extern "C" MgmObj* fn_803AE264(MgmW* self) {
    unsigned long k;
    fn_804044E4(&k);
    void** end = self->v1c.data + self->v1c.n;
    for (void** p = self->v1c.data; p != end; p++)
        if (((MgmObj*)*p)->key == k) return (MgmObj*)*p;
    return 0;
}

// 0x803AE2D0: the V5C element whose key equals *key (or 0)
// NONMATCHING: 93.3% an extra nop at the loop head (return inside a for loop)
extern "C" MgmObj* fn_803AE2D0(MgmW* self, unsigned long* key) {
    void** end = self->v5c.data + self->v5c.n;
    for (void** p = self->v5c.data; p != end; p++)
        if (((MgmObj*)*p)->key == *key) return (MgmObj*)*p;
    return 0;
}

// 0x803AE30C: as fn_803AE2D0 with a key built by fn_804044E4
// NONMATCHING: 95.6% register assignment of the end pointer against the key
extern "C" MgmObj* fn_803AE30C(MgmW* self) {
    unsigned long k;
    fn_804044E4(&k);
    void** end = self->v5c.data + self->v5c.n;
    for (void** p = self->v5c.data; p != end; p++)
        if (((MgmObj*)*p)->key == k) return (MgmObj*)*p;
    return 0;
}

// 0x803AE378: scalar deleting destructor (no base class)
extern "C" void* fn_803AE378(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803AE3BC / 0x803AE3C8: address of the static object
extern "C" void* fn_803AE3BC() { return lbl_80540198; }
extern "C" void* fn_803AE3C8() { return lbl_80540198; }

// 0x803AE3D4: creates a ref-counted object from pool lbl_805403B0 (fields +0x44/+0x46), stores it in *out
// NONMATCHING: 99.8% load order of the two short fields
extern "C" void fn_803AE3D4(MgmRefS** out, MgmW* src) {
    MgmRefS* r;
    if (lbl_805403B0[8]) r = (MgmRefS*)fn_80400B98();
    else r = (MgmRefS*)lbl_8054DA18(12, 0);
    if (r) {
        short b = src->s46;
        short a = src->s44;
        r->vptr = lbl_80497488;
        r->count = 0;
        r->vptr = lbl_8049C9E0;
        r->vptr = lbl_80499054;
        r->a = a;
        r->b = b;
    }
    *out = r;
    if (r) r->count = r->count + 1;
}

// 0x803AE494: as fn_803AE3D4 with the fields at +0x48/+0x4a
// NONMATCHING: 99.8% load order of the two short fields
extern "C" void fn_803AE494(MgmRefS** out, MgmW* src) {
    MgmRefS* r;
    if (lbl_805403B0[8]) r = (MgmRefS*)fn_80400B98();
    else r = (MgmRefS*)lbl_8054DA18(12, 0);
    if (r) {
        short b = src->s4a;
        short a = src->s48;
        r->vptr = lbl_80497488;
        r->count = 0;
        r->vptr = lbl_8049C9E0;
        r->vptr = lbl_80499054;
        r->a = a;
        r->b = b;
    }
    *out = r;
    if (r) r->count = r->count + 1;
}

// 0x803AE554: ref-counted object from pool lbl_80540388 with the pointer at +0x50
extern "C" void fn_803AE554(MgmRefP** out, MgmW* src) {
    MgmRefP* r;
    if (lbl_80540388[8]) r = (MgmRefP*)fn_80400B98();
    else r = (MgmRefP*)lbl_8054DA18(12, 0);
    if (r) {
        void* p = src->p50;
        r->vptr = lbl_80497488;
        r->count = 0;
        r->vptr = lbl_8049C9E0;
        r->vptr = lbl_80499020;
        r->p = p;
    }
    *out = r;
    if (r) r->count = r->count + 1;
}

// 0x803AE60C: copies two shorts from the value returned by obj->v8() (or the default) into +0x48/+0x4a
extern "C" void fn_803AE60C(MgmW* self, MgmObj* obj) {
    short* src = (short*)obj->v8();
    if (!src) src = &lbl_8054EE74;
    self->s48 = src[0];
    self->s4a = src[1];
}

// 0x803AE664: as fn_803AE60C into +0x44/+0x46
extern "C" void fn_803AE664(MgmW* self, MgmObj* obj) {
    short* src = (short*)obj->v8();
    if (!src) src = &lbl_8054EE74;
    self->s44 = src[0];
    self->s46 = src[1];
}

// 0x803AE6BC: value = *(void**)obj->v8() (or lbl_80551280); calls fn_803CE88C over V1C, stores it at +0x50
// NONMATCHING: 96.7% branch sense of the default-value select
extern "C" void fn_803AE6BC(MgmW* self, MgmObj* obj) {
    void* t = obj->v8();
    void* v;
    if (t) v = *(void**)t;
    else v = lbl_80551280;
    for (void** p = self->v1c.data; p != self->v1c.data + self->v1c.n; p++)
        fn_803CE88C(*p, v, self->p50);
    self->p50 = v;
}

// 0x803AE754: scalar deleting destructor; base destructor, then the pool free (or the delete hook)
extern "C" void* fn_803AE754(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80540388, self)) fn_80400E64(lbl_80540388, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
