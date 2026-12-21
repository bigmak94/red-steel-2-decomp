// Magma handler TU (packet D0746, 0x80405C04-0x804064D0): property lookups in the handler's map
// (typed entries: float, byte, 12-byte record, u32, object), key-from-name wrappers, class-id getter and
// QueryInterface casts, a map insert/reserve pair, the static initialiser and the deleting destructor.
// Speed mode = the default "magma" profile (no extra header).

struct Node { unsigned long key; long tag; unsigned long v8; };   // map entry: key, type tag, value at +8
struct Vec { void* data; unsigned long size; unsigned long cap; };
struct Bag { unsigned long w0; Vec v; };                           // 0x10-byte map object, vector at +4
struct Handler { void* vt; unsigned long f4; unsigned long f8; Bag* map; };   // map pointer at +0xc
struct ClassDesc {                                                  // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern unsigned long lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;   // class ids
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long); // operator new hook of Magma
extern unsigned char lbl_8054AAA4[0x20];           // allocator pool (byte 8 selects pool or hook)

extern "C" {
Node* fn_80406188(Handler* self, const unsigned long* key);   // find key in the handler's map (0 if none)
void* fn_804075A8(Bag* map, const unsigned long* key);
void* fn_804075EC(Bag* map, const unsigned long* key);
void* fn_80407598(Bag* map, unsigned long i);
void* fn_80407420(Bag* map, const unsigned long* key, void* val);
void* fn_804072B0(void* m);                        // map constructor (on the new 0x10-byte object)
void* fn_80400B98(void* pool);                     // pool allocator
void fn_803A283C(Vec* v, unsigned long n);         // vector reserve
void* fn_803AA90C(void* obj);
void* fn_803AA960(void* obj);
void fn_80404504(unsigned long* key, const char* name);     // name -> key
void fn_8039FB20(void* dst, void* src);            // copies a 12-byte record
void fn_8040085C(void* obj, long size, long count, void* ctor, void* dtor);   // array constructor
void fn_804008CC(void* self, long del);            // base destructor
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_8039FD64(void* self, short del);          // scalar deleting destructor (CORE_8039FB8C.cpp)
void* fn_804061E4(void* self, long i);
void* fn_804064C0(void* self, short del);
int fn_80405D04(Handler* self, const unsigned long* key, void* out);
int fn_80405E0C(Handler* self, const unsigned long* key, void** out);
int fn_80405ED4(Handler* self, const unsigned long* key, unsigned long* out);
int fn_80405FDC(Handler* self, const unsigned long* key, void** out);
int fn_804060F0(Handler* self, const unsigned long* key, unsigned char* out);
}

// 0x80405C04: float entry (tag 7) by key, stored into *out
extern "C" int fn_80405C04(Handler* self, const unsigned long* key, float* out) {
    if (fn_80406188(self, key)) {
        Node* n;
        if (self->map == 0) n = 0;
        else {
            unsigned long k = *key;
            n = (Node*)fn_804075EC(self->map, &k);
        }
        if (n && n->tag == 7) {
            *out = *(float*)&n->v8;
            return 1;
        }
    }
    return 0;
}

// 0x80405C9C: key from a name (inline text at +1 or pointer at +8), then fn_80405D04
extern "C" int fn_80405C9C(Handler* self, const unsigned long* name, void* out) {
    unsigned long key;
    const char* text;
    if (*name >> 31 == 0) text = (const char*)name + 1;
    else text = *(const char**)((char*)name + 8);
    fn_80404504(&key, text);
    return fn_80405D04(self, &key, out);
}

// 0x80405D04: 12-byte record entry (tag 0x10), copied into out
extern "C" int fn_80405D04(Handler* self, const unsigned long* key, void* out) {
    if (fn_80406188(self, key)) {
        Node* n;
        if (self->map == 0) n = 0;
        else {
            unsigned long k = *key;
            n = (Node*)fn_804075EC(self->map, &k);
        }
        if (n && n->tag == 0x10) {
            fn_8039FB20(out, (void*)n->v8);
            return 1;
        }
    }
    return 0;
}

// 0x80405DA4: key from a name, then fn_80405E0C
extern "C" int fn_80405DA4(Handler* self, const unsigned long* name, void** out) {
    unsigned long key;
    const char* text;
    if (*name >> 31 == 0) text = (const char*)name + 1;
    else text = *(const char**)((char*)name + 8);
    fn_80404504(&key, text);
    return fn_80405E0C(self, &key, out);
}

// 0x80405E0C: object entry (tag 0x11) through fn_803AA90C; stores the result, returns non-zero
extern "C" int fn_80405E0C(Handler* self, const unsigned long* key, void** out) {
    unsigned long k = 0;
    if (fn_80405ED4(self, key, &k)) {
        void* r = fn_803AA90C((void*)k);
        *out = r;
        return r != 0;
    }
    return 0;
}

// 0x80405E6C: key from a name, then fn_80405ED4
extern "C" int fn_80405E6C(Handler* self, const unsigned long* name, unsigned long* out) {
    unsigned long key;
    const char* text;
    if (*name >> 31 == 0) text = (const char*)name + 1;
    else text = *(const char**)((char*)name + 8);
    fn_80404504(&key, text);
    return fn_80405ED4(self, &key, out);
}

// 0x80405ED4: u32 entry (tag 0x11), value stored into *out, returns non-zero
extern "C" int fn_80405ED4(Handler* self, const unsigned long* key, unsigned long* out) {
    if (fn_80406188(self, key)) {
        Node* n;
        if (self->map == 0) n = 0;
        else {
            unsigned long k = *key;
            n = (Node*)fn_804075EC(self->map, &k);
        }
        if (n && n->tag == 0x11) {
            unsigned long v = n->v8;
            *out = v;
            return v != 0;
        }
    }
    return 0;
}

// 0x80405F74: key from a name, then fn_80405FDC
extern "C" int fn_80405F74(Handler* self, const unsigned long* name, void** out) {
    unsigned long key;
    const char* text;
    if (*name >> 31 == 0) text = (const char*)name + 1;
    else text = *(const char**)((char*)name + 8);
    fn_80404504(&key, text);
    return fn_80405FDC(self, &key, out);
}

// 0x80405FDC: object entry (tag 0x12) through fn_803AA960; stores the result, returns non-zero
// (the second lookup repeats the map test of fn_80406188, as in the original)
extern "C" int fn_80405FDC(Handler* self, const unsigned long* key, void** out) {
    if (fn_80406188(self, key)) {
        Node* n;
        if (self->map == 0) n = 0;
        else {
            unsigned long k = *key;
            n = (Node*)fn_804075EC(self->map, &k);
        }
        if (n && n->tag == 0x12 && n->v8) {
            void* r = fn_803AA960((void*)n->v8);
            *out = r;
            return r != 0;
        }
    }
    return 0;
}

// 0x80406088: key from a name, then fn_804060F0
extern "C" int fn_80406088(Handler* self, const unsigned long* name, unsigned char* out) {
    unsigned long key;
    const char* text;
    if (*name >> 31 == 0) text = (const char*)name + 1;
    else text = *(const char**)((char*)name + 8);
    fn_80404504(&key, text);
    return fn_804060F0(self, &key, out);
}

// 0x804060F0: byte entry (tag 0xc), first byte of the value stored into *out
extern "C" int fn_804060F0(Handler* self, const unsigned long* key, unsigned char* out) {
    if (fn_80406188(self, key)) {
        Node* n;
        if (self->map == 0) n = 0;
        else {
            unsigned long k = *key;
            n = (Node*)fn_804075EC(self->map, &k);
        }
        if (n && n->tag == 0xc) {
            *out = *(unsigned char*)&n->v8;
            return 1;
        }
    }
    return 0;
}

// 0x80406188: find the map node of a key; 0 when the handler has no map
extern "C" Node* fn_80406188(Handler* self, const unsigned long* key) {
    if (self->map == 0) return 0;
    unsigned long k = *key;
    return (Node*)fn_804075A8(self->map, &k);
}

// 0x804061C8: number of entries (map size word), 0 when no map
extern "C" unsigned long fn_804061C8(Handler* self) {
    if (self->map == 0) return 0;
    return self->map->v.size;
}

// 0x804061E4: node i of the handler's map (tail call)
extern "C" void* fn_804061E4(void* self, long i) {
    return fn_80407598(((Handler*)self)->map, i);
}

// 0x804061EC: insert into the map (created on first use)
extern "C" void* fn_804061EC(Handler* self, const unsigned long* key, void* val) {
    if (self->map == 0) {
        void* m;
        if (lbl_8054AAA4[8]) m = fn_80400B98(lbl_8054AAA4);
        else m = lbl_8054DA18(0x10, 0);
        if (m) m = fn_804072B0(m);
        self->map = (Bag*)m;
    }
    return fn_80407420(self->map, key, val);
}

// 0x80406288: make sure the map's vector has room for index n (n == 0 does nothing)
extern "C" void fn_80406288(Handler* self, unsigned long n) {
    if (n == 0) return;
    if (self->map == 0) {
        void* m;
        if (lbl_8054AAA4[8]) m = fn_80400B98(lbl_8054AAA4);
        else m = lbl_8054DA18(0x10, 0);
        if (m) m = fn_804072B0(m);
        self->map = (Bag*)m;
    }
    if (n > self->map->v.cap) fn_803A283C(&self->map->v, n);
}

// 0x8040632C: class id of this handler
extern "C" unsigned long fn_8040632C() { return lbl_80551370; }

// 0x80406334 / 0x8040636C: QueryInterface by class id (this or 0)
extern "C" void* fn_80406334(void* self, unsigned long id) {
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_8040636C(void* self, unsigned long id) {
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// ---- 0x804063A4: static initialiser of the TU (class descriptor, four-level registrar, one static object)
extern ClassDesc lbl_8054A7A8;                     // static class descriptor
extern char lbl_8049E710[], lbl_8049E704[];        // class name string / vtable of the static object
extern char lbl_8054DA38, lbl_8054EF48;            // descriptor id / pC objects (address only)
extern void* lbl_8054EF4C;                         // registrar object (vptr only), static
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[];
extern char lbl_8054A7C0[], lbl_8054A7CC[];        // __register_global_object chain nodes
extern char lbl_8054A7D8[0x10];                    // static object of the class with vtable lbl_8049E704
extern "C" void fn_804063A4() {
    ClassDesc* d = &lbl_8054A7A8;
    d->name = lbl_8049E710 + 0x4a;
    d->idptr = &lbl_8054DA38;
    d->p8 = 0;
    d->pC = &lbl_8054EF48;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EF4C);
    lbl_8054EF4C = lbl_80497EA0; fn_80402030(&lbl_8054EF4C);
    lbl_8054EF4C = lbl_80498DE8; fn_80402030(&lbl_8054EF4C);
    lbl_8054EF4C = lbl_8049B1A8; fn_80402030(&lbl_8054EF4C);
    lbl_8054EF4C = lbl_80497E88; fn_80402030(&lbl_8054EF4C);
    __register_global_object(&lbl_8054EF4C, (void*)fn_8039FD64, lbl_8054A7C0);
    fn_8040085C(lbl_8054A7D8, 0x10, 1, 0, 0);
    *(void**)lbl_8054A7D8 = (void*)lbl_8049E704;
    __register_global_object(lbl_8054A7D8, (void*)fn_804064C0, lbl_8054A7CC);
}

// 0x804064C0: scalar deleting destructor (base destructor, then delete through the Magma hook if del > 0)
extern "C" void* fn_804064C0(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
