// Magma "MGM:Font" packet D0719 (0x803F6CC4-0x803F70BC). Speed mode = default "magma" profile.
// Virtual slot n of an object sits at vtable offset 8+4n (CodeWarrior vtable: 2 header words before the slots).

extern "C" {
void fn_803EFF80(void* self, long del);                       // base class destructor
long fn_80400FC8(void* pool, void* obj);                      // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);                      // pool: release obj
void* fn_80400B98(void* pool);                                // pool: new
void* fn_803F7330(void* self, unsigned short* p, void* obj);  // p += obj->v3(lbl_80551244) (FONT_803F70BC.cpp)
void fn_802A5A10(void* p);                                    // operator delete
}

extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma new hook
extern void (*lbl_8054DA1C)(void*);                             // Magma delete hook
extern char lbl_805490B0[];                                     // address only (lis/addi)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_8049CCE0[], lbl_8049CD14[];   // vtables of the node classes
extern void* lbl_80551234;                                      // sentinel node / virtual argument
extern void* lbl_80551228;                                      // sentinel node (second)
extern unsigned long lbl_8054EE88[2];                           // two-word key copied into new nodes

struct MgmPool { char pad[8]; unsigned char flag; char rest[0x1C - 9]; };   // node pool (flag at +8)
extern MgmPool lbl_80549128;                                    // pool of the 16-byte node class
extern MgmPool lbl_80549144;                                    // pool of the 12-byte node class

// interface with one virtual function that takes an argument: slot 3 at offset 0x14
struct FI {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* v3(void* arg);
};

struct Key { char pad[8]; long a, b; };                         // a 2-word key at +8, +0xC
struct FNode12 { void* vptr; long rc; unsigned short key; };    // 12 bytes, halfword key at +8
struct FNode16 { void* vptr; long rc; unsigned long k[2]; };    // 16 bytes, two-word key at +8

// 0x803F6CC4: address of the static object lbl_805490B0
extern "C" void* fn_803F6CC4() { return lbl_805490B0; }

// 0x803F6CD0: same as fn_803F6CC4
extern "C" void* fn_803F6CD0() { return lbl_805490B0; }

// 0x803F6CDC: clears three words of *self
extern "C" void fn_803F6CDC(void* self) {
    unsigned long* w = (unsigned long*)self;
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
}

// 0x803F6CF0: returns 0
extern "C" void* fn_803F6CF0() { return 0; }

// 0x803F6CF8: new 16-byte node (vptr, count 0, two-word key from lbl_8054EE88), or 0
extern "C" void* fn_803F6CF8() {
    FNode16* p;
    if (lbl_80549128.flag) p = (FNode16*)fn_80400B98(&lbl_80549128);
    else p = (FNode16*)lbl_8054DA18(16, 0);
    if (p) {
        p->vptr = lbl_80497488;
        p->rc = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_8049CCE0;
        p->k[0] = lbl_8054EE88[0];
        p->k[1] = lbl_8054EE88[1];
    }
    return p;
}

// 0x803F6D8C: scalar deleting destructor (base dtor, then pool release or delete hook)
extern "C" void* fn_803F6D8C(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(&lbl_80549128, self)) fn_80400E64(&lbl_80549128, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803F6E20: scalar deleting destructor (same shape, pool lbl_80549144)
extern "C" void* fn_803F6E20(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(&lbl_80549144, self)) fn_80400E64(&lbl_80549144, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803F6EB4: true when the node's halfword key equals the halfword at *b
extern "C" long fn_803F6EB4(FNode12* a, unsigned short* b) { return a->key == *b; }

// 0x803F6ECC: copies the halfword at *src into the node's key
extern "C" void fn_803F6ECC(FNode12* self, unsigned short* src) { self->key = *src; }

// 0x803F6ED8: address of the key
extern "C" void* fn_803F6ED8(void* self) { return (char*)self + 8; }

// 0x803F6EE0: the sentinel object pointer
extern "C" void* fn_803F6EE0() { return lbl_80551234; }

// 0x803F6EE8: adds the value of obj->v3(lbl_80551244) to the node's key
extern "C" void fn_803F6EE8(FNode12* self, void* obj) {
    void* out;
    fn_803F7330(&out, &self->key, obj);
}

// 0x803F6F18: new 12-byte node (vptr, key from *src) stored into *self, count +1
extern "C" void fn_803F6F18(void** self, FNode12* src) {
    FNode12* p;
    if (lbl_80549144.flag) p = (FNode12*)fn_80400B98(&lbl_80549144);
    else p = (FNode12*)lbl_8054DA18(12, 0);
    if (p) {
        p->vptr = lbl_80497488;
        p->rc = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_8049CD14;
        p->key = src->key;
    }
    *self = p;
    if (p) p->rc += 1;
}

// 0x803F6FD0: true when obj->v3(lbl_80551234) exists and its key equals self's key
extern "C" long fn_803F6FD0(FNode12* self, FI* obj) {
    FNode12* r = obj ? (FNode12*)obj->v3(lbl_80551234) : 0;
    if (!r) return 0;
    return r->key == self->key;
}

// 0x803F7044: self if the node is one of the two sentinels, else 0
extern "C" void* fn_803F7044(void* self, void* node) {
    if (node == lbl_80551234) return self;
    if (node == lbl_80551228) return self;
    return 0;
}

// 0x803F7064: same as fn_803F7044
extern "C" void* fn_803F7064(void* self, void* node) {
    if (node == lbl_80551234) return self;
    if (node == lbl_80551228) return self;
    return 0;
}

// 0x803F7084: the sentinel object pointer
extern "C" void* fn_803F7084() { return lbl_80551234; }

// 0x803F708C: true when the two-word key at a (+8,+C) equals the two words at b
extern "C" long fn_803F708C(Key* a, long* b) {
    long res = 0;
    if (a->a == b[0]) {
        if (a->b == b[1]) res = 1;
    }
    return res;
}
