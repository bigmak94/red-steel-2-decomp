// GRID object (GRI, 0x60 bytes, derived from MDF): constructor, instance factory, duplicate, reset/destroy and
// the stream loader, engine 0x80172654-0x80172A6C (packet D0429).
// Layout (raw offsets from the asm): 0x00 vptr (lbl_8044DF08), 0x04 flags, 0x08 u16 count (read from the
// stream), 0x0A u16 id (0x2D, the callback key of GRID_8017217C), 0x18 value (set by fn_80172730), 0x20/0x24/0x28
// and 0x30 pointers, 0x34 u8, 0x35 u8 (255 * rand / 32767), 0x38 long (-1), 0x3C callback, 0x40 3,
// 0x54 (0x20 in the constructor), 0x5C self, 0x60/0x61 cells (see GRID_80171EBC.cpp).
#include "LyN/lyn.h"

typedef void (*GRI_Fn)();

struct GRI {
    void* vptr;                  // 0x00
    unsigned long flags;         // 0x04
    unsigned short n;            // 0x08
    unsigned short id;           // 0x0A
    char pad0c[0x18 - 0x0C];
    unsigned long value;         // 0x18
    char pad1c[0x20 - 0x1C];
    unsigned long f20;           // 0x20
    unsigned long f24;           // 0x24
    unsigned long f28;           // 0x28
    unsigned long f2c;           // 0x2C
    unsigned long f30;           // 0x30
    unsigned char b34;           // 0x34
    unsigned char b35;           // 0x35
    long f38;                    // 0x38
    GRI_Fn f3c;                  // 0x3C
    unsigned long f40;           // 0x40
    unsigned long f44;           // 0x44
    unsigned long f48;           // 0x48
    unsigned long f4c;           // 0x4C
    unsigned long f50;           // 0x50
    unsigned long f54;           // 0x54
    char pad58[0x5C - 0x58];
    GRI* self5c;                 // 0x5C
};

// Stream cursor record read by the loader (fn_80172A6C).
struct GRI_Src { char pad0[4]; void* f4; unsigned long f8; };

class MDF;
class ViD { public: void DelCallback(MDF*); };

extern char lbl_8044DF08[0xF8];                 // GRI vtable
extern char lbl_804A807C[0x480];                // engine heap and per-type pool table
extern char* lbl_8054DD84;                      // universe
extern void* lbl_8054DD80;                      // world loader

extern "C" void fn_80120F20(void*);                              // MDF base constructor
extern "C" void fn_80120F5C(void*, unsigned long, unsigned long);
extern "C" void* fn_8012107C(void*, void*, void*, unsigned long); // MDF base duplicate
extern "C" void fn_801210A4(void*);                              // MDF base reset
extern "C" void fn_801217E8(void*, void*);
extern "C" long fn_801216E8(void*, void*, void*);
extern "C" long fn_802AE468();                                    // rand, 0..32767 (takes no argument)
extern "C" unsigned long* fn_802CC540(long);                     // current context
extern "C" void* fn_800400DC(void*, unsigned long, void*);       // pool allocation
extern "C" void fn_800403C4(void*, void*);                       // heap free
extern "C" void* fn_8003101C(void*, void*, void**, long, long, long);
extern "C" unsigned long fn_8002CCDC(void**, long, long, long);
extern "C" float fn_8002CE54(void**, long, long);
extern "C" long fn_8002CD98(void**, long, long);
extern "C" unsigned char fn_8002C964(void**, long, long);
extern "C" void fn_80172A68();

// Virtual slots of a GRI used by the code below (real class with filler virtuals: the call loads the vptr into r12).
struct GRI_VCalls {
    virtual void Destroy(long);                                  // slot 0, vtable +0x08 (deleting destructor)
    virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual void* Duplicate(void* owner, void* m);               // slot 25, vtable +0x6C
};

// ---- 0x80172654: GRI constructor (returns self)
extern "C" GRI* fn_80172654(GRI* self) {
    fn_80120F20(self);
    self->vptr = lbl_8044DF08;
    self->id = 0x2D;
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0;
    self->f2c = 1;
    self->f30 = 0;
    self->b34 = 1;
    long r = fn_802AE468();
    self->f38 = -1;
    self->self5c = self;
    self->f3c = fn_80172A68;
    self->f54 = 0x20;
    self->f40 = 3;
    self->f44 = 0;
    self->f48 = 0;
    self->f4c = 0;
    self->f50 = 0;
    self->b35 = (unsigned char)(255.0 * ((double)r / 32767.0));
    return self;
}

// ---- 0x80172730: GRI factory: takes a pooled instance when g is 0, stores value in +0x18
// (the target's beq + b layout is the ternary form; the allocation is one comma expression, not an inline helper:
//  a helper made this function small enough for the thunk and the loader to inline it)
extern "C" GRI* fn_80172730(unsigned long value, GRI* g) {
    unsigned long* cur;
    char* hp;
    unsigned long k;
    void* pool;
    g = g ? g : (cur = fn_802CC540(0), hp = lbl_804A807C, k = cur != 0 ? cur[*(unsigned long*)(hp + 0x388)] : 0,
                 pool = *(void**)(hp + k * 0x2C + 0x3C), g = (GRI*)fn_800400DC(hp, 0x60, pool),
                 (g != 0 ? (g = fn_80172654(g)) : 0), g);
    g->value = value;
    return g;
}

// ---- 0x801727C4: thunk, (r4, r5) -> fn_80172730
extern "C" GRI* fn_801727C4(void*, unsigned long value, GRI* g) {
    return fn_80172730(value, g);
}

// ---- 0x801727D0: on the zero flag, unregister from the ViD and destroy through the virtual slot
extern "C" void fn_801727D0(GRI* self, unsigned long a, unsigned long b) {
    if (b == 0) {
        ((ViD*)lbl_8054DD84)->DelCallback((MDF*)self);
        fn_80120F5C(self, a, b);
        if (a != 0 && self != 0) {
            ((GRI_VCalls*)self)->Destroy(1);
        }
    }
}

// ---- 0x8017284C: deleting destructor (frees when the count is positive)
extern "C" GRI* fn_8017284C(GRI* self, short n) {
    if (self != 0 && n > 0) {
        fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x8017289C: duplicate: new instance through the virtual slot 0x6C, then copy the state
extern "C" GRI* fn_8017289C(GRI* self, void* owner, unsigned long flags, void* m) {
    GRI* dst = (GRI*)((GRI_VCalls*)self)->Duplicate(owner, m);
    unsigned long rv = (unsigned long)fn_8012107C(self, owner, dst, flags);
    dst->f20 = self->f20;
    dst->f24 = self->f24;
    dst->f28 = self->f28;
    dst->f30 = self->f30;
    dst->b34 = self->b34;
    dst->b35 = (unsigned char)(255.0 * ((double)fn_802AE468() / 32767.0));
    dst->f38 = self->f38;
    return dst;
}

// ---- 0x8017296C: empty
extern "C" void fn_8017296C() {}

// ---- 0x80172970: reset: clears the callback slot and mirrors the request bits into their result bits
extern "C" void fn_80172970(GRI* self) {
    fn_801210A4(self);
    self->f28 = 0;
    if (self->flags & 0x10000) {
        self->flags = self->flags | 0x20000;
    } else {
        self->flags = self->flags & ~0x20000ul;
    }
    if (self->flags & 0x100000) {
        self->flags = self->flags | 0x200000;
    } else {
        self->flags = self->flags & ~0x200000ul;
    }
    if (self->flags & 0x1000000) {
        self->flags = self->flags | 0x2000000;
    } else {
        self->flags = self->flags & ~0x2000000ul;
    }
    if (self->flags & 0x40000) {
        self->flags = self->flags | 0x80000;
    } else {
        self->flags = self->flags & ~0x80000ul;
    }
    if (self->flags & 0x400000) {
        self->flags = self->flags | 0x800000;
    } else {
        self->flags = self->flags & ~0x800000ul;
    }
    ((ViD*)lbl_8054DD84)->DelCallback((MDF*)self);
}

// ---- 0x80172A64: empty
extern "C" void fn_80172A64() {}

// ---- 0x80172A68: empty (callback stored in the constructor)
extern "C" void fn_80172A68() {}

// ---- 0x80172A6C: loader: reads a GRI from the stream cursor, then the header-dependent fields
extern "C" GRI* fn_80172A6C(GRI_Src* s) {
    void* cur;
    void* tmp;
    cur = fn_8003101C(lbl_8054DD80, s, &tmp, 0, 0, -1);
    if (cur == 0) {
        return 0;
    }
    GRI* g = fn_80172730(s->f8, 0);
    cur = (void*)fn_801216E8(g, cur, s->f4);
    if (cur == 0) {
        if (g != 0) {
            ((GRI_VCalls*)g)->Destroy(1);
        }
        return 0;
    }
    if (g->n != 0) {
        g->f20 = fn_8002CCDC((void**)&cur, 2, 0, 0);
    }
    if (g->n > 1) {
        g->f24 = fn_8002CCDC((void**)&cur, 2, 0, 0);
    }
    if (g->n > 2) {
        g->b34 = fn_8002C964((void**)&cur, 2, 0);
    }
    if ((unsigned short)(g->n + 0xFFFC) <= 2) {
        fn_8002CE54((void**)&cur, 2, 0);
        fn_8002CE54((void**)&cur, 2, 0);
        fn_8002CE54((void**)&cur, 2, 0);
        fn_8002CE54((void**)&cur, 2, 0);
        fn_8002CE54((void**)&cur, 2, 0);
        fn_8002CE54((void**)&cur, 2, 0);
        fn_8002CE54((void**)&cur, 2, 0);
        fn_8002CE54((void**)&cur, 2, 0);
    }
    if ((unsigned short)(g->n + 0xFFFB) <= 1) {
        fn_8002CCDC((void**)&cur, 2, 0, 0);
        fn_8002CCDC((void**)&cur, 2, 0, 0);
        fn_8002CE54((void**)&cur, 2, 0);
        fn_8002CE54((void**)&cur, 2, 0);
        fn_8002CE54((void**)&cur, 2, 0);
        fn_8002CE54((void**)&cur, 2, 0);
        fn_8002CD98((void**)&cur, 2, 0);
        fn_8002CD98((void**)&cur, 2, 0);
        fn_8002CD98((void**)&cur, 2, 0);
        fn_8002CD98((void**)&cur, 2, 0);
    }
    if (g->n < 6) {
        g->flags |= 0x033F0000;
    }
    if (g->n > 7) {
        g->f38 = fn_8002CD98((void**)&cur, 2, 0);
    }
    fn_801217E8(g, s->f4);
    return g;
}
