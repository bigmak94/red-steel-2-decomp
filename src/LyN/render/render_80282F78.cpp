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

// constructor: sets the vtable, returns self
extern "C" void* fn_80282F9C(void** self) { *self = lbl_80470FD8; return self; }

extern "C" void* fn_80282FAC(void* p, short n) {
    if (p != 0 && n > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}

extern "C" void fn_80282FFC() {}
extern "C" void fn_80283000() {}
extern "C" void fn_80283004() {}
extern "C" void fn_80283008() {}
extern "C" void fn_8028300C() {}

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
    *(long long*)(d + 0x18) = *(long long*)(s + 0x18);
    *(long long*)(d + 0x20) = *(long long*)(s + 0x20);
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

// Copies 16 bytes (two paired singles) from s to d. Function-level asm: an inline asm block gets its two psq_st swapped by the scheduler.
#ifndef RS2_NATIVE
extern "C" asm void fn_8028311C(char* d, char* s) {
    nofralloc
    psq_l f0, 0(r4), 0, 0
    psq_l f1, 8(r4), 0, 0
    psq_st f0, 0(r3), 0, 0
    psq_st f1, 8(r3), 0, 0
    blr
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions (random data, also
// with output = input): identical.
// (The asm moves the data as floats and would flush a denormal to zero; this is a plain copy of the 16 bytes.)
extern "C" void fn_8028311C(char* d, char* s) {
    unsigned int w0 = ((unsigned int*)s)[0];
    unsigned int w1 = ((unsigned int*)s)[1];
    unsigned int w2 = ((unsigned int*)s)[2];
    unsigned int w3 = ((unsigned int*)s)[3];
    ((unsigned int*)d)[0] = w0;
    ((unsigned int*)d)[1] = w1;
    ((unsigned int*)d)[2] = w2;
    ((unsigned int*)d)[3] = w3;
}
#endif

// Slot layout seen through the struct below: slots[10] at 0x19E80, top at 0x1AAB0, count at 0x1AAB4.
struct RND_Slot {
    char pad0[0x10];
    char state[0x20];   // 0x10
    char pad30[2];
    unsigned short flags;   // 0x32
    char pad34[0x138 - 0x34];
};
struct RND_Stack {
    char pad[0x19E80];
    RND_Slot slots[10];  // 0x19E80
    RND_Slot* top;       // 0x1AAB0
    unsigned long count; // 0x1AAB4
};

// Init: push a fresh zeroed record on top of the stack.
extern "C" RND_Slot* fn_80283130(RND_Stack* self) {
    RND_Slot* slot = &self->slots[self->count++];
    self->top = slot;
    memset(slot, 0, 0x138);
    memset_generic(slot->state, 0, 0x20);
    slot->flags = 4;
    return self->top;
}

// Push: new top record, copied from the previous top when the stack is not empty.
extern "C" RND_Slot* fn_802831A8(RND_Stack* self) {
    RND_Slot* cur = &self->slots[self->count];
    self->top = cur;
    if (self->count >= 1) {
        fn_80283010((char*)cur, (char*)&self->slots[self->count - 1]);
        self->top->flags = (unsigned short)(self->top->flags & ~0x8);
    } else {
        memset(cur, 0, 0x138);
        memset_generic(cur->state, 0, 0x20);
        cur->flags = 4;
    }
    self->count++;
    return self->top;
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
