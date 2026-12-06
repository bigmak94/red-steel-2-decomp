#include "mgm_mode_core.h"
// Magma core, packet D0561 (flags mode: core = -O4,s + peephole + scheduling).
// Heap: lbl_804A807C (new/delete through fn_800400DC / fn_800403C4 / fn_80040488).
// lbl_8054DA18 = Magma new hook (size, flags), lbl_8054DA1C = Magma delete hook (ptr).

extern char lbl_804A807C[];
extern void* (*lbl_8054DA18)(unsigned long, long);   // new hook: fn_8038F524 (size, flags)
extern void (*lbl_8054DA1C)(void*);                  // delete hook: fn_8038F538 (ptr)
extern char lbl_804960C8[];                          // vtable (class A, 10 virtual slots)
extern char lbl_80496118[];                          // vtable (class B)
extern char lbl_80496210[];                          // vtable (class C, 8 bytes)
extern char lbl_8049E410[];                          // vtable (class D)
extern unsigned char lbl_8053F09C[0x1c];             // global record, flag byte at +8

extern "C" {
void* fn_800400DC(void* heap, unsigned long size, long flag);   // heap new (size, flag)
void fn_800403C4(void* heap, void* p);                          // heap free
void fn_803E3E9C(void* self);                                   // base ctor A
void fn_803E3F7C(void* self, long del);                         // base dtor A
void* fn_803E4760(void* self, long del);
void fn_803E4B40(void* self, long del);
void fn_803EA120(void* self);                                   // base ctor B
void fn_803EA130(void* self, long del);                         // base dtor B
void* fn_8038FF70();
void fn_803941A4();
void* fn_80395258(void* a, void* b);
void* fn_80391700(void* a, void* b);
void fn_8038FE70(void* self, void* a, long b);
void* fn_8038F8CC(void* self, long del);
void fn_80392CE0(void* p);
void* fn_80400B98(void* gl);
void fn_802A5A10(void* p);                                      // delete (plain)
void fn_8038F930(void* self);
void* memcpy(void*, const void*, unsigned long);
}
extern "C" int STD_strcmpi__FPCcPCc(const char*, const char*);

// virtual slots: 0x14 = rec(), 0x18 = kind() (vtable: two zero header words, then the virtuals at +8)
struct MgmObjVt {
    virtual void h0(); virtual void h1(); virtual void h2();
    virtual void* rec();
    virtual long kind();
};

// 0x8038F524: new wrapper (size) -> heap alloc with flag 1
extern "C" void* fn_8038F524(unsigned long size, long zero) {
    return fn_800400DC(lbl_804A807C, size, 1);
}

// 0x8038F538: delete wrapper (ptr)
extern "C" void fn_8038F538(void* p) {
    fn_800403C4(lbl_804A807C, p);
}

// 0x8038F548: ctor of class A
extern "C" void* fn_8038F548(void* self) {
    fn_803E3E9C(self);
    *(void**)self = lbl_804960C8;
    return self;
}

// 0x8038F584: deleting destructor of class A
extern "C" void* fn_8038F584(void* self, long del) {
    if (self) {
        fn_803E3F7C(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8038F5E4 / 0x8038F5E8: virtual slots forwarding to base implementations (tail calls)
extern "C" void fn_8038F5E4(void* self, long del) { fn_803E4760(self, del); }
extern "C" void fn_8038F5E8(void* self, long del) { fn_803E4B40(self, del); }

// 0x8038F5EC: installs the new/delete hooks
extern "C" void fn_8038F5EC() {
    lbl_8054DA18 = fn_8038F524;
    lbl_8054DA1C = fn_8038F538;
}

// 0x8038F608: virtual slot returning 0
extern "C" void* fn_8038F608() { return 0; }

// 0x8038F610: empty virtual slot
extern "C" void fn_8038F610() {}

// 0x8038F614: virtual slot calling two helpers
extern "C" void fn_8038F614() {
    fn_8038FF70();
    fn_803941A4();
}

// 0x8038F638: ctor of class B
extern "C" void* fn_8038F638(void* self) {
    fn_803EA120(self);
    *(void**)self = lbl_80496118;
    return self;
}

// 0x8038F674: deleting destructor of class B
extern "C" void* fn_8038F674(void* self, long del) {
    if (self) {
        fn_803EA130(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8038F6D4: lazily allocates the object held in lbl_8053F09C (or a fixed-size one) and hands it to fn_80392CE0
extern "C" void fn_8038F6D4() {
    void* p;
    if (lbl_8053F09C[8]) p = fn_80400B98(lbl_8053F09C);
    else p = lbl_8054DA18(8, 0);
    if (p) fn_80392CE0(p);
}

// 0x8038F72C: allocates 0x134 bytes and constructs the object from (a, b)
extern "C" void fn_8038F72C(long unused, void* a, long b) {
    void* p = lbl_8054DA18(0x134, 0);
    if (p) fn_8038FE70(p, a, b);
}

// NONMATCHING: 98.4% the original keeps the zero word and the base pointer in r6/r5 (register numbering only)
// 0x8038F780: allocates 0x10 bytes, sets the vtable and clears three words after it
extern "C" void fn_8038F780() {
    void* p = lbl_8054DA18(0x10, 0);
    if (p) {
        *(void**)p = lbl_8049E410;
        unsigned long zero = 0;
        unsigned long* words = (unsigned long*)((char*)p + 4);
        for (long i = 0; i < 3; i++) words[i] = zero;
    }
}

// 0x8038F7E4: deleting destructor without base (delete hook only)
extern "C" void* fn_8038F7E4(void* self, long del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8038F830: deleting destructor of a class with base fn_8038F8CC
extern "C" void* fn_8038F830(void* self, long del) {
    if (self) {
        fn_8038F8CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8038F890: allocates 8 bytes and constructs it
extern "C" void fn_8038F890() {
    void* p = lbl_8054DA18(8, 0);
    if (p) fn_8038F930(p);
}

// 0x8038F8CC: destructor of the record: releases the owned pointer (bit 31 of the first word), deletes if del > 0
extern "C" void* fn_8038F8CC(void* self, long del) {
    if (self) {
        if (((unsigned long*)self)[0] >> 31) lbl_8054DA1C(((void**)self)[2]);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8038F930: constructs the 8-byte record (vtable + zero word)
extern "C" void fn_8038F930(void* self) {
    *(void**)self = lbl_80496210;
    ((unsigned long*)self)[1] = 0;
}

// NONMATCHING: 92.8% register allocation and the name-select branch layout differ (logic verified against the asm)
// 0x8038F948: looks up a named entry of obj (rec name, then a table search or a direct find)
extern "C" bool fn_8038F948(void* dst, MgmObjVt* obj) {
    void* rec = obj->rec();
    void* name = (char*)rec + 1;
    if (((unsigned long*)rec)[0] >> 31) name = ((void**)rec)[2];
    void* ret1 = fn_8038FF70();
    void* key = fn_80395258(ret1, name);
    long kind = obj->kind();
    if ((unsigned long)(kind - 1) > 1) {
        if (kind == 6) {
            void* ret2 = fn_8038FF70();
            void* q = fn_80391700(ret2, key);
            if (q) {
                void* s = *(void**)((char*)q + 0x58);
                if (s) {
                    ((void**)dst)[1] = s;
                    return ((long*)s)[2] != 0;
                }
            }
        }
        return false;
    } else {
        void* ret = fn_8038FF70();
        void* q = *(void**)((char*)ret + 0x30);
        if (q) {
            if (*(void**)((char*)q + 0x58)) {
                if (STD_strcmpi__FPCcPCc((const char*)q + 4, (const char*)key) == 0) {
                    void* s = *(void**)((char*)q + 0x58);
                    ((void**)dst)[1] = s;
                    return ((long*)s)[2] != 0;
                }
            }
        }
        return false;
    }
}

// 0x8038FA68: clears the second word
extern "C" void fn_8038FA68(void* self) {
    ((void**)self)[1] = 0;
}

// 0x8038FA74: copies into dst from the inner record of self
extern "C" void* fn_8038FA74(void* self, void* dst, unsigned long n) {
    return memcpy(dst, ((void**)((void**)self)[1])[1], n);
}

// 0x8038FA88: returns the third word of the inner record
extern "C" void* fn_8038FA88(void* self) {
    return ((void**)((void**)self)[1])[2];
}

// 0x8038FA94: deleting destructor (delete hook only)
extern "C" void* fn_8038FA94(void* self, long del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
