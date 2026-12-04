// Render slot stack (0x80282F78-0x8028331C, part of the render TU).
// self = render context. Its base is self + 0x20000; from there:
//   count (unsigned long)  at base - 0x554c
//   top slot pointer       at base - 0x5550
//   slot(i) = base - 0x6180 + i * 0x138 (0x138-byte state records, pushed/popped by the functions below).
#include "LyN/lyn.h"

#define RND_BASE(p) ((char*)(p) + 0x20000)
#define RND_COUNT(b) (*(unsigned long*)((b) - 0x554c))
#define RND_TOP(b) (*(char**)((b) - 0x5550))

extern char lbl_804A807C[0x480];
extern char lbl_80470FD8[];   // vtable: { 0, 0, fn_80282FAC, fn_80282FFC, ... }

extern "C" void fn_800403C4(void*, void*);
extern "C" void fn_80282494(void*, void*);
extern "C" void fn_80068280(void*, void*);
extern "C" void* fn_802835CC(char*);
extern "C" void* fn_80283554(char*);
extern "C" void fn_802833DC(char*, long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memset_generic(void*, int, unsigned long);
extern "C" void fn_8028311C(char* d, char* s);

extern "C" void fn_80282F78() {}
extern "C" void fn_80282F7C() {}
extern "C" void fn_80282F80() {}
extern "C" void fn_80282F84() {}
extern "C" void fn_80282F88() {}
extern "C" void fn_80282F8C() {}
extern "C" void fn_80282F90() {}
extern "C" long fn_80282F94() { return 0; }

extern "C" void fn_80282F9C(void** self) { *self = lbl_80470FD8; }

extern "C" void* fn_80282FAC(void* p, short n) {
    if (p != 0 && n > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}

extern "C" void fn_80282FFC() {}
extern "C" void fn_80283000() {}
extern "C" void fn_80283004() {}
extern "C" void fn_80283008() {}
extern "C" void fn_8028300C() {}

// NONMATCHING: 99% register allocation of the 0x18/0x1c word pair (target loads 0x18 into r0, mine into r5)
// Copies one 0x138-byte render state record: d <- s. Returns d.
extern "C" char* fn_80283010(char* d, char* s) {
    unsigned long w0 = *(unsigned long*)(s + 0x00);
    unsigned long w4 = *(unsigned long*)(s + 0x04);
    *(unsigned long*)(d + 0x04) = w4;
    *(unsigned long*)(d + 0x00) = w0;
    unsigned long w8 = *(unsigned long*)(s + 0x08);
    unsigned long wc = *(unsigned long*)(s + 0x0c);
    *(unsigned long*)(d + 0x0c) = wc;
    *(unsigned long*)(d + 0x08) = w8;
    *(unsigned char*)(d + 0x10) = *(unsigned char*)(s + 0x10);
    *(unsigned char*)(d + 0x11) = *(unsigned char*)(s + 0x11);
    *(unsigned short*)(d + 0x12) = *(unsigned short*)(s + 0x12);
    *(float*)(d + 0x14) = *(float*)(s + 0x14);
    unsigned long w1c = *(unsigned long*)(s + 0x1c);
    unsigned long w18 = *(unsigned long*)(s + 0x18);
    *(unsigned long*)(d + 0x1c) = w1c;
    *(unsigned long*)(d + 0x18) = w18;
    unsigned long w20 = *(unsigned long*)(s + 0x20);
    unsigned long w24 = *(unsigned long*)(s + 0x24);
    *(unsigned long*)(d + 0x24) = w24;
    *(unsigned long*)(d + 0x20) = w20;
    unsigned long w28 = *(unsigned long*)(s + 0x28);
    unsigned long w2c = *(unsigned long*)(s + 0x2c);
    *(unsigned long*)(d + 0x2c) = w2c;
    *(unsigned long*)(d + 0x28) = w28;
    *(unsigned char*)(d + 0x30) = *(unsigned char*)(s + 0x30);
    *(unsigned short*)(d + 0x32) = *(unsigned short*)(s + 0x32);
    fn_8028311C(d + 0x34, s + 0x34);
    fn_8028311C(d + 0x44, s + 0x44);
    fn_8028311C(d + 0x54, s + 0x54);
    fn_8028311C(d + 0x64, s + 0x64);
    fn_80282494(d + 0x74, s + 0x74);
    fn_80282494(d + 0xb4, s + 0xb4);
    fn_80282494(d + 0xf4, s + 0xf4);
    return d;
}

// NONMATCHING: 97% psq_st order (target stores f0 before f1, mine scheduled f1 first inside the asm block)
// Copies 16 bytes (two paired singles) from s to d.
extern "C" void fn_8028311C(char* d, char* s) {
    register char* _d = d;
    register const char* _s = s;
    register float f0, f1;
    asm {
        psq_l f0, 0(_s), 0, 0
        psq_l f1, 8(_s), 0, 0
        psq_st f0, 0(_d), 0, 0
        psq_st f1, 8(_d), 0, 0
    }
}

// NONMATCHING: 85% register allocation: target keeps self in r30 and recomputes ctx+0x20000 for the return read; mine keeps the base in r31
// Init: push a fresh zeroed record on top of the stack.
extern "C" char* fn_80283130(char* self) {
    char* slot;
    unsigned long count = RND_COUNT(RND_BASE(self));
    RND_COUNT(RND_BASE(self)) = count + 1;
    slot = RND_BASE(self) + count * 0x138 - 0x6180;
    RND_TOP(RND_BASE(self)) = slot;
    memset(slot, 0, 0x138);
    memset_generic(slot + 0x10, 0, 0x20);
    *(unsigned short*)(slot + 0x32) = 4;
    return RND_TOP(RND_BASE(self));
}

// NONMATCHING: 83% register allocation: target keeps self in r30 and rematerializes ctx+0x20000 after the call; mine keeps the base in r31
// Push: new top record, copied from the previous top when the stack is not empty.
extern "C" void fn_802831A8(char* self) {
    unsigned long c = RND_COUNT(RND_BASE(self));
    char* cur = (RND_BASE(self) + c * 0x138) - 0x6180;
    RND_TOP(RND_BASE(self)) = cur;
    if (c >= 1) {
        fn_80283010(cur, (RND_BASE(self) + (c - 1) * 0x138) - 0x6180);
        unsigned short* f = (unsigned short*)(RND_TOP(RND_BASE(self)) + 0x32);
        *f = (unsigned short)(*f & ~0x8);
    } else {
        memset(cur, 0, 0x138);
        memset_generic(cur + 0x10, 0, 0x20);
        *(unsigned short*)(cur + 0x32) = 4;
    }
    RND_COUNT(RND_BASE(self)) = RND_COUNT(RND_BASE(self)) + 1;
}

// Pop: drop the top record; top becomes the new last record (or NULL when empty).
extern "C" void fn_80283260(char* self) {
    char* base = RND_BASE(self);
    long count = *(long*)(base - 0x554c) - 1;
    *(long*)(base - 0x554c) = count;
    if (count != 0) {
        RND_TOP(base) = base + (count - 1) * 0x138 - 0x6180;
    } else {
        RND_TOP(base) = 0;
    }
}

extern "C" void fn_8028329C(char* self) {
    unsigned long count = RND_COUNT(RND_BASE(self));
    if (count >= 2) {
        char* prev = (RND_BASE(self) + count * 0x138) - 0x63f0;
        if (*(unsigned short*)(prev + 0x32) & 0x8) fn_802835CC(prev);
    }
    fn_802833DC(RND_TOP(RND_BASE(self)), 0);
}

extern "C" void* fn_80283304(char* self) {
    return fn_802835CC(RND_TOP(RND_BASE(self)));
}

extern "C" void* fn_80283310(char* self) {
    return fn_80283554(RND_TOP(RND_BASE(self)));
}

extern "C" void fn_8028331C(char* self, long w0, long w1, long w2, long w3, float f1, float f2) {
    struct {
        unsigned short h[4];
        float a;
        float b;
    } t;
    t.h[0] = (unsigned short)w0;
    t.h[1] = (unsigned short)w1;
    t.h[2] = (unsigned short)w2;
    t.h[3] = (unsigned short)w3;
    t.a = f1;
    t.b = f2;
    fn_80068280(self + 0x10, &t);
}
