// Magma widget TU 0x803B2118-0x803B30D4 (packet D0633, speed mode = default "magma" profile).
// Vector/ref-counted-object helpers, string copy helpers and small class-id getters around 0x803B2118.

typedef unsigned char u8;
typedef unsigned long u32;

extern void* lbl_8054EB28;                       // global state record (bytes at +4 and +0x68)
extern void* lbl_8054ECB0;                       // global context pointer passed to fn_803EA060
extern void (*lbl_8054DA1C)(void*);              // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook (size, flags)
extern char lbl_80540838[];                      // class-id object (address)
extern u8 lbl_80540388[];                      // allocator flag at +8
extern u8 lbl_8053F3B8[];                      // allocator flag at +8
extern u8 lbl_8053F284[];                      // allocator flag at +8
extern char lbl_80549184[];                      // default string (address)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80499020[], lbl_80497330[], lbl_804970F4[];   // vtables
extern unsigned long lbl_8054EE70;               // small default word (address is used)
extern unsigned long lbl_8055122C;               // class id compared against (value)
extern unsigned long lbl_80551228;               // class id getter value
extern unsigned long lbl_80551280;               // default word (value and address)
extern unsigned long lbl_80551284;               // default word (value)
extern unsigned long lbl_805511A8;               // argument value for v1

extern "C" {
void* fn_80400B98(void* pool);                             // allocator used when the flag is set
void fn_802A5A10(void* p);                       // operator delete
void fn_804012E8(void* self, long del);          // registrar base destructor
void fn_8039A7C4(void* self, long del);          // member destructor
void fn_8039A714(void* self, void* src);         // member constructor
void* fn_803EA060(void* ctx, void* src);         // object factory
void fn_803A0C58(void* vec, void** it, u8* flag); // vector erase
void fn_803A8F74(void* self, void* a, u32 b);
void fn_803A8FF4(void* self, u32 v);
void fn_803B0F40(void* self, u32* key, void* r5);
void fn_803B11E0(void* self, u32* key, void* out);
void fn_803B13E4(void* self, u32* key, u32 val);
u32 fn_803B1524(void* self, u32* a, u32* b);
void fn_803B3304(void* self, long zero, unsigned long len, void* src);
void fn_803B32AC(void* self, long zero, unsigned long len, void* src);
void fn_803B30B0(void* self, void* src);
void fn_803B2194(void* self, void* src);
}

struct Vec { void** b; u32 n; };                 // vector: begin pointer, element count

struct Obj {                                     // only the vtable slots used here are named (slot = (off-8)/4)
    virtual void* v0();
    virtual u32 v1();                            // slot +0xc: class id
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* v8();
};

struct ObjQ {                                    // same slot +0xc with an argument (interface query)
    virtual void* v0();
    virtual void* query(u32 id);
};

struct RefObj {                                  // ref-counted object: vptr, refcount, owner
    void* vptr;
    u32 refs;
    void* owner;
};

struct Pair { u32 a; u32 b; };

// 0x803B2118: drop the two counters of the global state record
extern "C" void fn_803B2118() {
    u8* g = (u8*)lbl_8054EB28;
    g[4]--;
    g = (u8*)lbl_8054EB28;
    g[0x68]--;
}

// 0x803B213C: init from a template object, then fn_803B2194 (defined after this function: inlining)
extern "C" void* fn_803B213C(void* self, void* src, void* b) {
    *(void**)self = *(void**)src;
    *(u32*)((char*)self + 8) = 0;
    *(u32*)((char*)self + 0xc) = 0;
    *(short*)((char*)self + 0x10) = -1;
    *(short*)((char*)self + 0x12) = -1;
    *(short*)((char*)self + 0x14) = -1;
    fn_803B2194(self, b);
    return self;
}

// 0x803B2194: copy the owner word and set the context-derived field
extern "C" void fn_803B2194(void* self, void* src) {
    *(u32*)((char*)self + 8) = *(u32*)src;
    *(u32*)((char*)self + 0xc) = *(u32*)((char*)src + 4);
    *(void**)((char*)self + 4) = fn_803EA060(lbl_8054ECB0, src);
}

// 0x803B21D8: erase the first entry of the vector at +0x4c whose key matches
extern "C" void fn_803B21D8(void* self, u32* key) {
    Vec* v = *(Vec**)((char*)self + 0x4c);
    if (v) {
        void** it = v->b;
        void** end = v->b + v->n;
        while (it != end) {
            void* obj = *it;
            if (*(u32*)obj == *key) {
                if (obj) {
                    if ((char*)obj + 4) fn_8039A7C4((char*)obj + 4, 0);
                    if (obj) lbl_8054DA1C(obj);
                }
                void* vec = *(void**)((char*)self + 0x4c);
                u8 flag = 0;
                fn_803A0C58(vec, it, &flag);
                break;
            }
            it++;
        }
    }
}

// 0x803B22A0: same as fn_803B21D8 on the vector at +0x50 (deletes the entry object)
extern "C" void fn_803B22A0(void* self, u32* key) {
    Vec* v = *(Vec**)((char*)self + 0x50);
    if (v) {
        void** it = v->b;
        void** end = v->b + v->n;
        while (it != end) {
            void* obj = *it;
            if (*(u32*)obj == *key) {
                if (obj) { if (obj) lbl_8054DA1C(obj); }
                void* vec = *(void**)((char*)self + 0x50);
                u8 flag = 0;
                fn_803A0C58(vec, it, &flag);
                break;
            }
            it++;
        }
    }
}

// 0x803B2344: self->+0x64 = value / (unsigned short) self->+0x2c->+0x18
extern "C" void* fn_803B2344(void* self, long val) {
    *(long*)((char*)self + 0x64) = val / (long)*(unsigned short*)(*(char**)((char*)self + 0x2c) + 0x18);
    return self;
}

// 0x803B2358: self->+0x64 * (unsigned short) self->+0x2c->+0x18
extern "C" long fn_803B2358(void* self) {
    return *(long*)((char*)self + 0x64) * (long)*(unsigned short*)(*(char**)((char*)self + 0x2c) + 0x18);
}

// 0x803B236C: scalar deleting destructor (no base call)
extern "C" void* fn_803B236C(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803B23B0 / 0x803B23BC: class-id getters (address of the class object)
extern "C" void* fn_803B23B0() { return lbl_80540838; }
extern "C" void* fn_803B23BC() { return lbl_80540838; }

// 0x803B23C8: *out = new RefObj(owner = arg->+0x2c), refcount++
extern "C" void fn_803B23C8(void** out, char* arg) {
    RefObj* p;
    if (lbl_80540388[8]) p = (RefObj*)fn_80400B98(lbl_80540388);
    else p = (RefObj*)lbl_8054DA18(12, 0);
    if (p) {
        void* owner = *(void**)(arg + 0x2c);
        p->vptr = lbl_80497488;
        p->refs = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80499020;
        p->owner = owner;
    }
    *out = p;
    if (p) p->refs = p->refs + 1;
}

// 0x803B2480: like fn_803B23C8 with owner = arg->+0x28->v0()
extern "C" void fn_803B2480(void** out, char* arg) {
    RefObj* p;
    if (lbl_8053F3B8[8]) p = (RefObj*)fn_80400B98(lbl_8053F3B8);
    else p = (RefObj*)lbl_8054DA18(12, 0);
    if (p) {
        void* owner = ((Obj*)*(void**)(arg + 0x28))->v0();
        p->vptr = lbl_80497488;
        p->refs = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497330;
        p->owner = owner;
    }
    *out = p;
    if (p) p->refs = p->refs + 1;
}

// 0x803B2558: create a 0x14-byte object (sub-object from arg+0x54 or arg+0x18) for the class at lbl_8055122C,
// or a 0x14-byte object built from the key lookup otherwise
// NONMATCHING: 97.3% the first branch keeps the new object in r29 instead of r3; logic verified
extern "C" void fn_803B2558(void** out, char* arg, Obj* b) {
    if (lbl_8055122C == b->v1()) {
        void* q;
        if (lbl_8053F284[8]) q = fn_80400B98(lbl_8053F284);
        else q = lbl_8054DA18(0x14, 0);
        if (q) {
            char* src = *(char**)(arg + 0x54) ? *(char**)(arg + 0x54) + 0x10 : arg + 0x18;
            ((RefObj*)q)->vptr = lbl_80497488;
            ((RefObj*)q)->refs = 0;
            ((RefObj*)q)->vptr = lbl_8049C9E0;
            ((RefObj*)q)->vptr = lbl_804970F4;
            fn_8039A714((char*)q + 8, src);
        }
        *out = q;
        if (q) ((RefObj*)q)->refs = ((RefObj*)q)->refs + 1;
    } else {
        void* kp = b->v8();
        if (!kp) kp = &lbl_8054EE70;
        void* q;
        if (lbl_8053F284[8]) q = fn_80400B98(lbl_8053F284);
        else q = lbl_8054DA18(0x14, 0);
        if (q) {
            u32 key = *(u32*)kp;
            Pair loc;
            loc.a = 0;
            loc.b = key;
            void* r = (void*)fn_803B1524(arg, &loc.b, &loc.a);
            ((RefObj*)q)->vptr = lbl_80497488;
            ((RefObj*)q)->refs = 0;
            ((RefObj*)q)->vptr = lbl_8049C9E0;
            ((RefObj*)q)->vptr = lbl_804970F4;
            fn_8039A714((char*)q + 8, r);
        }
        *out = q;
        if (q) ((RefObj*)q)->refs = ((RefObj*)q)->refs + 1;
    }
}

// 0x803B2738: class-id getter
extern "C" unsigned long fn_803B2738() { return lbl_80551228; }

// 0x803B2740: create a 0xc-byte object whose owner is fn_803EA060(ctx, pair) with the pair from arg+0x58 or the
// vector at +0x50 looked up by the key of b->v8()
// NONMATCHING: 98.4% register choice in the lookup loop; logic verified
extern "C" void fn_803B2740(void** out, char* arg, Obj* b) {
    u32 key = 0;
    if (lbl_8055122C != b->v1()) {
        u32* kp = (u32*)b->v8();
        if (!kp) kp = (u32*)&lbl_8054EE70;
        key = *kp;
    }
    Pair loc;
    if (key == 0) {
        loc.a = *(u32*)(arg + 0x58);
        loc.b = *(u32*)(arg + 0x5c);
    } else {
        Vec* v = *(Vec**)(arg + 0x50);
        if (v) {
            void** it = v->b;
            void** end = v->b + v->n;
            while (it != end) {
                u32* e = (u32*)*it;
                if (*(u32*)e == key) {
                    loc.a = e[2];
                    loc.b = e[3];
                    goto found;
                }
                it++;
            }
        }
        loc.a = 0;
        loc.b = 0;
    found:;
    }
    void* p;
    if (lbl_80540388[8]) p = fn_80400B98(lbl_80540388);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        void* own = fn_803EA060(lbl_8054ECB0, &loc);
        ((RefObj*)p)->vptr = lbl_80497488;
        ((RefObj*)p)->refs = 0;
        ((RefObj*)p)->vptr = lbl_8049C9E0;
        ((RefObj*)p)->vptr = lbl_80499020;
        ((RefObj*)p)->owner = own;
    }
    *out = p;
    if (p) ((RefObj*)p)->refs = ((RefObj*)p)->refs + 1;
}

// 0x803B28DC: like fn_803B2740 with owner arg+0x40 (class match) or the value from the vector at +0x60
extern "C" void fn_803B28DC(void** out, char* arg, Obj* b) {
    void* p;
    if (lbl_8055122C == b->v1()) {
        if (lbl_80540388[8]) p = fn_80400B98(lbl_80540388);
        else p = lbl_8054DA18(12, 0);
        if (p) {
            void* owner = *(void**)(arg + 0x40);
            ((RefObj*)p)->vptr = lbl_80497488;
            ((RefObj*)p)->refs = 0;
            ((RefObj*)p)->vptr = lbl_8049C9E0;
            ((RefObj*)p)->vptr = lbl_80499020;
            ((RefObj*)p)->owner = owner;
        }
        *out = p;
        if (p) ((RefObj*)p)->refs = ((RefObj*)p)->refs + 1;
    } else {
        void* kp = b->v8();
        if (!kp) kp = &lbl_8054EE70;
        if (lbl_80540388[8]) p = fn_80400B98(lbl_80540388);
        else p = lbl_8054DA18(12, 0);
        if (p) {
            u32 key = *(u32*)kp;
            Vec* v = *(Vec**)(arg + 0x60);
            void* val;
            if (v) {
                void** it = v->b;
                void** end = v->b + v->n;
                while (it != end) {
                    u32* e = (u32*)*it;
                    if (*(u32*)e == key) {
                        val = (void*)e[1];
                        goto found;
                    }
                    it++;
                }
            }
            val = 0;
        found:
            ((RefObj*)p)->vptr = lbl_80497488;
            ((RefObj*)p)->refs = 0;
            ((RefObj*)p)->vptr = lbl_8049C9E0;
            ((RefObj*)p)->vptr = lbl_80499020;
            ((RefObj*)p)->owner = val;
        }
        *out = p;
        if (p) ((RefObj*)p)->refs = ((RefObj*)p)->refs + 1;
    }
}

// 0x803B2AB8: forward a value (or the default lbl_80551280) to fn_803A8F74 at self+0x24
extern "C" void fn_803B2AB8(char* self, Obj* b) {
    void* ret = b->v8();
    u32 r31 = (ret == 0) ? lbl_80551280 : *(u32*)ret;
    if (r31) {
        void* x = ((Obj*)r31)->v8();
        fn_803A8F74(self + 0x24, x, r31);
    } else {
        fn_803A8F74(self + 0x24, 0, 0);
    }
}

// 0x803B2B50: forward a value (or the default lbl_80551284) to fn_803A8FF4 at self+0x24
extern "C" void fn_803B2B50(char* self, Obj* b) {
    void* r = b->v8();
    u32 v = (r == 0) ? lbl_80551284 : *(u32*)r;
    fn_803A8FF4(self + 0x24, v);
}

// 0x803B2BAC: store a value into self+0x18 (class match) or insert the key into the map at self
extern "C" void fn_803B2BAC(char* self, Obj* a, Obj* b) {
    if (lbl_8055122C == b->v1()) {
        void* r4 = a->v8();
        if (!r4) r4 = lbl_80549184;
        fn_803B30B0(self + 0x18, r4);
        *(short*)(self + 0x44) = -1;
        *(short*)(self + 0x46) = -1;
        *(short*)(self + 0x48) = -1;
        *(u32*)(self + 0x54) = 0;
    } else {
        void* kp = b->v8();
        if (!kp) kp = &lbl_8054EE70;
        u32 key = *(u32*)kp;
        void* r5 = a->v8();
        if (!r5) r5 = lbl_80549184;
        u32 local = key;
        if ((*(u32*)r5 >> 31) == 0) r5 = (char*)r5 + 2;
        else r5 = *(void**)((char*)r5 + 8);
        fn_803B0F40(self, &local, r5);
    }
}

// 0x803B2CD0: look up a record for a and fill self+0x54/+0x58/+0x5c or the vector at +0x50
// NONMATCHING: 98.9% register choice for the two pair words, one branch form; logic verified
extern "C" void fn_803B2CD0(char* self, Obj* a, Obj* b) {
    void* ret = a->v8();
    if (!ret) ret = &lbl_80551280;
    void* o = (void*)*(u32*)ret;
    void* r30 = o ? ((ObjQ*)o)->query(lbl_805511A8) : 0;
    Pair loc;
    loc.a = 0;
    loc.b = 0;
    if (r30) {
        loc.a = *(u32*)((char*)((Obj*)r30)->v8() + 8);
        loc.b = *(u32*)((char*)r30 + 8);
    }
    if (lbl_8055122C == b->v1()) {
        u32 a0 = loc.a;
        *(u32*)(self + 0x58) = a0;
        u32 a1 = loc.b;
        *(u32*)(self + 0x5c) = a1;
        int empty = 0;
        if (a0 == 0 || a1 == 0) empty = 1;
        if (!empty) *(void**)(self + 0x54) = fn_803EA060(lbl_8054ECB0, &loc.a);
        else *(void**)(self + 0x54) = 0;
        *(short*)(self + 0x44) = -1;
        *(short*)(self + 0x46) = -1;
        *(short*)(self + 0x48) = -1;
    } else {
        void* kp = b->v8();
        if (!kp) kp = &lbl_8054EE70;
        if (r30) {
            u32 key = *(u32*)kp;
            fn_803B11E0(self, &key, &loc.a);
        } else {
            u32 key = *(u32*)kp;
            Vec* v = *(Vec**)(self + 0x50);
            if (v) {
                void** it = v->b;
                void** end = v->b + v->n;
                while (it != end) {
                    void* e = *it;
                    if (*(u32*)e == key) {
                        if (e) { if (e) lbl_8054DA1C(e); }
                        void* vec = *(void**)(self + 0x50);
                        u8 flag = 0;
                        fn_803A0C58(vec, it, &flag);
                        break;
                    }
                    it++;
                }
            }
        }
    }
}

// 0x803B2EC8: store a value (class match) or call fn_803B13E4 with key and value
extern "C" void fn_803B2EC8(char* self, Obj* a, Obj* b) {
    if (lbl_8055122C == b->v1()) {
        void* r = a->v8();
        *(u32*)(self + 0x40) = (r == 0) ? lbl_80551280 : *(u32*)r;
    } else {
        void* kp = b->v8();
        if (!kp) kp = &lbl_8054EE70;
        u32 key = *(u32*)kp;
        void* r5 = a->v8();
        u32 val = (r5 == 0) ? lbl_80551280 : *(u32*)r5;
        fn_803B13E4(self, &key, val);
    }
}

// 0x803B2FB8: scalar deleting destructor, four guarded levels around the registrar base destructor
extern "C" void* fn_803B2FB8(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) { fn_804012E8(self, 0); } } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803B3020: scalar deleting destructor, three guarded levels around the base destructor
extern "C" void* fn_803B3020(void* self, short del) {
    if (self) {
        if (self) { if (self) { fn_804012E8(self, 0); } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803B3084: forward self to fn_803B32AC with the string length
extern "C" void fn_803B3084(char* self, void* src) {
    unsigned long len = ((*(u32*)self >> 31) == 0) ? (*(u8*)self & 0x7f) : *(u32*)(self + 4);
    fn_803B32AC(self, 0, len, src);
}

// 0x803B30B0: string copy-assign (12-byte object: flag in the top bit of word 0), slow path via fn_803B3304
extern "C" void fn_803B30B0(void* self, void* src) {
    char* s = (char*)self;
    char* t = (char*)src;
    u32 bit = *(u32*)s >> 31;
    int sf = (bit != 0);
    if (!sf) {
        u32 w0 = *(u32*)t;
        if (!(w0 >> 31)) {
            u32 w1 = *(u32*)(t + 4);
            *(u32*)s = w0;
            *(u32*)(s + 4) = w1;
            *(u32*)(s + 8) = *(u32*)(t + 8);
            return;
        }
    }
    unsigned long len = sf ? *(u32*)(s + 4) : (*(u8*)s & 0x7f);
    return fn_803B3304(self, 0, len, src);
}
