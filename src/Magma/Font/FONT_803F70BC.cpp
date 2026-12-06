// Magma "MGM:Font" packet D0720 (0x803F70BC-0x803F7838). Speed mode = default "magma" profile.
// Virtual slot n of an object sits at vtable offset 8+4n (CodeWarrior vtable: 2 header words before the slots).

extern "C" {
void fn_802A5A10(void* p);                              // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_80400B98(void* pool);                          // pool allocator (pool object at lbl_80549128)
void fn_8038F830(void* p);                              // static destructors (address only)
void fn_803977F4(void* p);
void fn_803CED48(void* p);
void* fn_803A6E64(char* map, void* keyp);               // map find
void fn_803A6FDC(void* out, char* map, void* keyp);     // map lower bound
void fn_803A7FA8(void* out, char* map, void* keyp);     // map erase
void* fn_803F72A4(void* self, unsigned long* p, struct FI* obj);
}

extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma new hook
extern void (*lbl_8054DA1C)(void*);                             // Magma delete hook
extern char lbl_80497488[], lbl_8049C9E0[], lbl_8049CCE0[];      // vtables of the node class
extern void* lbl_80551230;                              // sentinel node (end)
extern void* lbl_80551228;                              // sentinel node (second)
extern void* lbl_80551244;                              // (object pointer) virtual argument of fn_803F7330
extern void* lbl_80550ECC;                              // (object pointer) virtual argument of fn_803F72A4
extern void* lbl_80551450, *lbl_80551460, *lbl_80551458, *lbl_80551448;   // table of values by index
extern char* lbl_8054EDE8;                              // map object (pointer)
extern unsigned long lbl_80551290;                      // default word

struct Pool28 { char pad[8]; unsigned char flag; char rest[0x1C - 9]; };
extern Pool28 lbl_80549128;                             // node pool (flag at +8)

// interface with one virtual function that takes an argument: slot 3 at offset 0x14
struct FI {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* v3(void* arg);
};

struct Key { char pad[8]; long a, b; };
struct Pair32 { unsigned long a, b; };       // a 2-word key at +8, +0xC

// 0x803F70BC: copy 8 bytes (two words) from src to dst+8
extern "C" void fn_803F70BC(char* dst, unsigned long* src) {
    *(unsigned long*)(dst + 8) = src[0];
    *(unsigned long*)(dst + 12) = src[1];
}

// 0x803F70D0: address of the key
extern "C" void* fn_803F70D0(char* self) { return self + 8; }

// 0x803F70D8: the end sentinel
extern "C" void* fn_803F70D8() { return lbl_80551230; }

// 0x803F70E0: adds the object's offset to the key at +8 (through fn_803F72A4)
extern "C" void fn_803F70E0(char* self, FI* obj) {
    unsigned long tmp[2];
    fn_803F72A4(tmp, (unsigned long*)(self + 8), obj);
}

// 0x803F7110: builds a node (vptr, count 0, key copy) into *self and takes one reference
extern "C" void fn_803F7110(void** self, unsigned long* src) {
    void* p;
    if (lbl_80549128.flag) p = fn_80400B98(&lbl_80549128);
    else p = lbl_8054DA18(16, 0);
    if (p) {
        *(void**)p = lbl_80497488;
        ((unsigned long*)p)[1] = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_8049CCE0;
        ((unsigned long*)p)[2] = src[2];
        ((unsigned long*)p)[3] = src[3];
    }
    *self = p;
    if (p) ((long*)p)[1] += 1;
}

// 0x803F71D0: true when the node's key (+8,+C) equals self's key; node->v3(sentinel) gives the candidate
extern "C" long fn_803F71D0(Key* self, FI* node) {
    Key* r = node ? (Key*)node->v3(lbl_80551230) : 0;
    if (!r) return 0;
    long res = 0;
    if (r->a == self->a) {
        if (r->b == self->b) res = 1;
    }
    return res;
}

// 0x803F725C: self if the node is one of the two sentinels, else 0
extern "C" void* fn_803F725C(void* self, void* node) {
    if (node == lbl_80551230) return self;
    if (node == lbl_80551228) return self;
    return 0;
}

// 0x803F727C: same as fn_803F725C
extern "C" void* fn_803F727C(void* self, void* node) {
    if (node == lbl_80551230) return self;
    if (node == lbl_80551228) return self;
    return 0;
}

// 0x803F729C: the end sentinel
extern "C" void* fn_803F729C() { return lbl_80551230; }

// NONMATCHING: 99.9% the two temporaries are stored at 0x10/0x8 instead of 0x8/0x10 (stack slot order)
// 0x803F72A4: adds the value at +8 of obj->v3(lbl_80550ECC) to both words of the key p
extern "C" void* fn_803F72A4(void* self, unsigned long* p, FI* obj) {
    void* r = obj ? obj->v3(lbl_80550ECC) : 0;
    unsigned long v = ((unsigned long*)r)[2];
    Pair32 t;
    t.a = p[0] + v;
    t.b = p[1] + v;
    Pair32 u = t;
    p[0] = u.a;
    p[1] = u.b;
    return self;
}

// 0x803F7330: adds the short at +8 of obj->v3(lbl_80551244) to the short at p[0]
extern "C" void* fn_803F7330(void* self, unsigned short* p, FI* obj) {
    void* r = obj ? obj->v3(lbl_80551244) : 0;
    *p = (unsigned short)(*p + ((short*)r)[4]);
    return self;
}

// 0x803F73A4: (n ? n - 1 : 0xFF) as a byte, shifted into the top byte
// NONMATCHING: 82% the original schedules the compare before the subtraction; every C form tried gives the other order
extern "C" unsigned long fn_803F73A4(long n) {
    unsigned long v;
    if (n) v = n - 1;
    else v = 0xff;
    return (unsigned char)v << 24;
}

// 0x803F73C0: table lookup by index 0..3 (else 0)
extern "C" void* fn_803F73C0(long k) {
    switch (k) {
    case 0: return lbl_80551450;
    case 1: return lbl_80551460;
    case 2: return lbl_80551458;
    case 3: return lbl_80551448;
    default: return 0;
    }
}

// Function-local static data of this TU: guard bytes lbl_8054EEB8..EEC8 (17 blocks, one per static)
extern char lbl_8054EEB8, lbl_8054EEB9, lbl_8054EEBA, lbl_8054EEBB, lbl_8054EEBC, lbl_8054EEBD, lbl_8054EEBE,
            lbl_8054EEBF, lbl_8054EEC0, lbl_8054EEC1, lbl_8054EEC2, lbl_8054EEC3, lbl_8054EEC4, lbl_8054EEC5,
            lbl_8054EEC6, lbl_8054EEC7, lbl_8054EEC8;
extern short lbl_8054EE68[4];
extern long lbl_8054EE70;
extern unsigned long lbl_8054916C[3], lbl_80549160[3], lbl_80549184[3], lbl_80549178[3];
extern float lbl_80549190[4];
extern float lbl_8054EEAC;
struct Pair16 { short a, b; };
extern Pair16 lbl_8054EE74;
extern unsigned long lbl_8054EE78;
extern float lbl_8054EE80[2];
extern unsigned long lbl_8054EE88[2];
extern unsigned char lbl_8054EE90;
extern unsigned long lbl_8054EE98[2];
extern long lbl_8054EEA0;
extern void* lbl_8054EEA4;
extern void* lbl_8054EEA8;
extern unsigned long lbl_805491A0[3], lbl_805491AC[3];
extern float lbl_80551248, lbl_8055124C, lbl_80551250;
extern float lbl_8054EEB0, lbl_8054EEB4;

extern "C" void* fn_803F771C(void** self, short del);
extern "C" long fn_803F77D0(char* map, void* keyp);

// NONMATCHING: 92.6% block 12 (lbl_8054EEA0): the compiler folds the constant 0xff/8 chain, the original keeps the cmplwi/bne branch
// 0x803F740C: static initialiser of the TU (17 guarded blocks, register destructors for 4 objects)
extern "C" void fn_803F740C() {
    if (!lbl_8054EEB8) {
        lbl_8054EE68[0] = -0x8000; lbl_8054EE68[1] = -0x8000; lbl_8054EE68[2] = -0x8000; lbl_8054EE68[3] = -0x8000;
        lbl_8054EEB8 = 1;
    }
    if (!lbl_8054EEB9) {
        lbl_8054EE70 = -1;
        lbl_8054EEB9 = 1;
    }
    if (!lbl_8054EEBA) {
        lbl_8054916C[0] = 0; lbl_8054916C[1] = 0; lbl_8054916C[2] = 0;
        __register_global_object(lbl_8054916C, (void*)fn_8038F830, lbl_80549160);
        lbl_8054EEBA = 1;
    }
    if (!lbl_8054EEBB) {
        lbl_80549184[0] = 0; lbl_80549184[1] = 0; lbl_80549184[2] = 0;
        __register_global_object(lbl_80549184, (void*)fn_803977F4, lbl_80549178);
        lbl_8054EEBB = 1;
    }
    if (!lbl_8054EEBC) {
        lbl_8054EE74.a = -0x8000;
        lbl_8054EE74.b = -0x8000;
        lbl_8054EEBC = 1;
    }
    if (!lbl_8054EEBD) {
        float f = lbl_8054EEAC;
        lbl_80549190[0] = f; lbl_80549190[1] = f; lbl_80549190[2] = f; lbl_80549190[3] = f;
        lbl_8054EEBD = 1;
    }
    if (!lbl_8054EEBE) {
        lbl_8054EE78 = (unsigned long)-1;
        lbl_8054EEBE = 1;
    }
    if (!lbl_8054EEBF) {
        float f = lbl_8054EEAC;
        lbl_8054EE80[0] = f; lbl_8054EE80[1] = f;
        lbl_8054EEBF = 1;
    }
    if (!lbl_8054EEC0) {
        lbl_8054EE88[0] = lbl_80551290; lbl_8054EE88[1] = lbl_80551290;
        lbl_8054EEC0 = 1;
    }
    if (!lbl_8054EEC1) {
        lbl_8054EE90 = 8;
        lbl_8054EEC1 = 1;
    }
    if (!lbl_8054EEC2) {
        lbl_8054EE98[0] = 0; lbl_8054EE98[1] = 0;
        lbl_8054EEC2 = 1;
    }
    if (!lbl_8054EEC3) {
        unsigned long n = 0xff;
        if (n == 0xff) n = 8;
        lbl_8054EEA0 = (long)(n * 5 + 4);
        lbl_8054EEC3 = 1;
    }
    if (!lbl_8054EEC4) {
        lbl_8054EEA4 = 0;
        __register_global_object(&lbl_8054EEA4, (void*)fn_803F771C, lbl_805491A0);
        lbl_8054EEC4 = 1;
    }
    if (!lbl_8054EEC5) {
        lbl_8054EEA8 = 0;
        __register_global_object(&lbl_8054EEA8, (void*)fn_803CED48, lbl_805491AC);
        lbl_8054EEC5 = 1;
    }
    if (!lbl_8054EEC6) {
        lbl_8054EEAC = lbl_80551248;
        lbl_8054EEC6 = 1;
    }
    if (!lbl_8054EEC7) {
        lbl_8054EEB0 = lbl_8055124C;
        lbl_8054EEC7 = 1;
    }
    if (!lbl_8054EEC8) {
        lbl_8054EEB4 = lbl_80551250;
        lbl_8054EEC8 = 1;
    }
}

// 0x803F771C: releases one reference of the handle *self (erase and free at zero), then deletes self if del > 0
extern "C" void* fn_803F771C(void** self, short del) {
    if (self) {
        if (*self) {
            void* key = *self;
            char* m = lbl_8054EDE8;
            char* it = (char*)fn_803A6E64(m + 4, &key);
            if (--*(long*)(it + 4) == 0) {
                fn_803F77D0(m + 4, &key);
                if (key) lbl_8054DA1C(key);
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F77D0: erase the key *keyp from the map (1 if found)
extern "C" long fn_803F77D0(char* map, void* keyp) {
    void* it;
    fn_803A6FDC(&it, map, keyp);
    if (it == map + 4) return 0;
    void* out;
    void* tmp = it;
    fn_803A7FA8(&out, map, &tmp);
    return 1;
}
