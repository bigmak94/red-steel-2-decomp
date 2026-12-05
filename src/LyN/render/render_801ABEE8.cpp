// Render node (K3D-side object), 0x801ABEE8-0x801AD198: delete/copy helpers, sub-object pools.
// Not written (not attempted): fn_801AC500 (824 bytes).
// Pool take/push macros (RND_TAKE, RND_PUSH_PTR): context head at +0x2380C, next at +0x23810.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern char lbl_804A807C[0x480];                 // render heap manager
extern void* lbl_8054DD80;                       // resource loader
extern void* lbl_8054DD84;                       // universe
extern void* lbl_8054DDF0;                       // context (pool head at +0x2380C)
extern void* lbl_8054DE18;                       // pointer stack base
extern void* lbl_8054DE1C;                       // pointer stack array
extern unsigned long lbl_8054DE20;               // pointer stack byte counter
extern unsigned long lbl_8054DE24;               // pointer stack count

extern "C" void fn_800403C4(void* heap, void* p);                        // free
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);            // alloc
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80120F5C(void* self, long a, long b);
extern "C" void fn_801AD90C(void* p, long a);
extern "C" void fn_802A511C(void* p, long a);
extern "C" void fn_801AE370(void* p);
extern "C" void fn_801ADA88(void* p);
// NONMATCHING: 90.4% loop: zero registers and extra saved GPR differ
extern "C" void fn_801ABFCC(void* self);
extern "C" void fn_8012107C(void* self, void* a, void* dst, void* b);
extern "C" void* fn_801ADF38(void* self, void* p, long flag);
// NONMATCHING: 78.8% load/store register assignment for the 0x14-byte copy
extern "C" void fn_801AC338(void* dst, void* src);
extern "C" long fn_8003101C(void* loader, void* src, long* out, long x, long y, long z);
extern "C" void fn_800312A4(void* a, void* b, void* fn, void* c, long d);
extern "C" long fn_801216E8(void* node, long h, void* cur);
extern "C" void fn_801217E8(void* node, void* cur);
extern "C" void fn_801ABE98(void* x);
extern "C" void* fn_801ABE1C(void* a, long b);
extern "C" void fn_801AD6D0(void* dst, void* src, long n);
extern "C" void* fn_80090490();
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned long index, unsigned short type);
extern "C" long fn_8007E2C0();
extern "C" float fn_8007F238();
extern "C" void fn_801ADC34(void* p, float* f);
extern "C" void fn_801ADC70(void* p, void* h, float* f);
extern "C" void fn_801ADD04(void* p, long* v);
extern "C" void* fn_801ADD10(void* p);
extern "C" void fn_801ADD18(void* p, void* h, float* f);
extern "C" void fn_801ADD8C(void* p, void* h, long* v);
extern "C" void fn_801AE174(void* p, void* h);
extern "C" void fn_801AF634(void* p);
// NONMATCHING: 83.1% pointer-stack push register assignment
extern "C" void fn_801ACEB0(void* v);
extern "C" void fn_801109FC(void* self, long a, long b);


// Pool/context take (0x2380C head, 0x23810 next). Bit 0 set: refill the head from a universe table
// (fn_80076DE4); the POP variant also advances the head to 0x23810.
#define RND_TAKE_BODY(CUR)     {         unsigned long u_ = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);         if (u_ & 1) {             if (u_ & 0x10000) {                 char* tbl_ = *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18;                 *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, tbl_, (u_ & 0xffff0000) >> 17, (u_ & 0xffff) >> 1);             } else {                 char* tbl_ = *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c;                 *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, tbl_, (u_ & 0xffff0000) >> 17, (u_ & 0xffff) >> 1);             }         }         CUR = *(void**)((char*)lbl_8054DDF0 + 0x2380c);     }
#define RND_TAKE(CUR) RND_TAKE_BODY(CUR)
#define RND_TAKE_POP(CUR) { RND_TAKE_BODY(CUR) *(void**)((char*)lbl_8054DDF0 + 0x2380c) = *(void**)((char*)lbl_8054DDF0 + 0x23810); }

// Pointer stack push (lbl_8054DE18 data base, DE20 byte counter, DE1C pointer array, DE24 count)
#define RND_PUSH_PTR(V)     {         *(void**)((char*)lbl_8054DE18 + lbl_8054DE20) = (void*)(V);         unsigned long c_ = lbl_8054DE24;         char* b_ = (char*)lbl_8054DE18;         unsigned long o_ = lbl_8054DE20;         void** a_ = (void**)lbl_8054DE1C;         a_[c_] = b_ + o_;         lbl_8054DE24 = c_ + 1;         lbl_8054DE20 = lbl_8054DE20 + 4;     }
#define RND_PUSH_F(V)     {         *(float*)((char*)lbl_8054DE18 + lbl_8054DE20) = (V);         unsigned long c_ = lbl_8054DE24;         char* b_ = (char*)lbl_8054DE18;         unsigned long o_ = lbl_8054DE20;         void** a_ = (void**)lbl_8054DE1C;         a_[c_] = b_ + o_;         lbl_8054DE24 = c_ + 1;         lbl_8054DE20 = lbl_8054DE20 + 4;     }

struct LOA_tt_Ref;
class K3D_material {
public:
    static K3D_material* p_Callback_LoadMaterial(LOA_tt_Ref* ref);
};

// virtual slot call: byte offset of the slot in the vtable (offset 8 = first virtual)
#define VSLOT(o, off) ((*(void***)(o))[(off) / 4])
#define VCALL_L(o, off, a) ((void (*)(void*, long))VSLOT(o, off))((o), (a))

// NONMATCHING: 87.7% vtable slot load scheduled differently, self+0x22c recomputed
extern "C" void fn_801ABEE8(void* self, long flag, long b) {
    if (b == 0) {
        fn_80120F5C(self, flag, b);
        fn_801ABFCC(self);
        if (flag != 0) {
            fn_801AE370((char*)self + 0x22c);
            fn_801ADA88((char*)self + 0x22c);
            if (self != 0) VCALL_L(self, 8, 1);
        }
    }
}

extern "C" char* fn_801ABF60(char* self, short flag) {
    if (self != 0) {
        fn_801AD90C(self + 0x22c, -1);
        fn_802A511C(self + 0x20, -1);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_801ABFCC(void* self) {
    if (FLD(void*, self, 0x670) != 0) {
        unsigned long n = 0;
        unsigned long off = 0;
        for (; n < FLD(unsigned long, self, 0x674); n++, off += 12) {
            fn_800403C4(lbl_804A807C, FLD(void*, FLD(void*, self, 0x670), off));
            fn_800403C4(lbl_804A807C, FLD(void*, FLD(void*, self, 0x670), off + 4));
            FLD(void*, FLD(void*, self, 0x670), off) = 0;
            FLD(void*, FLD(void*, self, 0x670), off + 4) = 0;
        }
        fn_800403C4(lbl_804A807C, FLD(void*, self, 0x670));
        FLD(void*, self, 0x670) = 0;
    }
    FLD(unsigned long, self, 0x674) = 0;
    FLD(unsigned long, self, 0x678) = 0;
}

// NONMATCHING: 96.3% copy block register allocation
extern "C" void* fn_801AC088(void* self, void* a, void* b, void* c) {
    void* n = ((void* (*)(void*, void*, void*))VSLOT(self, 0x6c))(self, a, c);
    fn_8012107C(self, a, n, b);
    FLD(float, n, 0x630) = FLD(float, self, 0x630);
    FLD(float, n, 0x634) = FLD(float, self, 0x634);
    FLD(unsigned long, n, 0x638) = FLD(unsigned long, self, 0x638);
    FLD(float, n, 0x63c) = FLD(float, self, 0x63c);
    FLD(unsigned long, n, 0x640) = FLD(unsigned long, self, 0x640);
    FLD(unsigned long, n, 0x644) = FLD(unsigned long, self, 0x644);
    FLD(unsigned long, n, 0x648) = FLD(unsigned long, self, 0x648);
    FLD(unsigned long, n, 0x64c) = FLD(unsigned long, self, 0x64c);
    FLD(unsigned long, n, 0x650) = FLD(unsigned long, self, 0x650);
    FLD(float, n, 0x654) = FLD(float, self, 0x654);
    FLD(unsigned long, n, 0x658) = FLD(unsigned long, self, 0x658);
    FLD(unsigned long, n, 0x65c) = FLD(unsigned long, self, 0x65c);
    FLD(unsigned long, n, 0x660) = FLD(unsigned long, self, 0x660);
    FLD(unsigned long, n, 0x664) = FLD(unsigned long, self, 0x664);
    FLD(unsigned long, n, 0x668) = FLD(unsigned long, self, 0x668);
    FLD(unsigned short, n, 0x66c) = FLD(unsigned short, self, 0x66c);
    return n;
}

extern "C" void fn_801AC170() {}

// NONMATCHING: 51.2% per-record allocation loop: logic from asm, stack temp layout differs
extern "C" void fn_801AC174(void* selfv) {
    char* self = (char*)selfv;
    fn_801ABFCC(self);
    long n = FLD(long, self, 0x600) - 1;
    FLD(long, self, 0x674) = n;
    FLD(long, self, 0x678) = FLD(long, self, 0x61c);
    if (n == 0) return;
    if (FLD(long, self, 0x61c) == 0) return;
    FLD(float, self, 0x680) = 0.2f;
    FLD(long, self, 0x67c) = -1;
    void* arr = fn_8001CBD8(lbl_804A807C, n * 12);
    FLD(void*, self, 0x670) = arr;
    memset(arr, 0, n * 12);
    unsigned long off28 = 0;
    unsigned long off27 = 0;
    for (unsigned long i = 0; i < FLD(unsigned long, self, 0x674); i++) {
        unsigned long T[16];
        char* src = self + 0x27c + off28;
        for (int k = 1; k <= 14; k++) T[k] = *(unsigned long*)(src + 4 * k);
        char* node = (char*)T[6];
        unsigned long cnt = 0;
        while (node != 0) {
            cnt++;
            node = FLD(char*, node, 0x20);
        }
        void* base = FLD(void*, self, 0x670);
        FLD(unsigned long, base, off27 + 8) = cnt;
        FLD(void*, base, off27) = fn_8001CBD8(lbl_804A807C, cnt * 12);
        memset(FLD(void*, base, off27), 0, cnt * 12);
        FLD(void*, base, off27 + 4) = fn_8001CBD8(lbl_804A807C, cnt * 12);
        memset(FLD(void*, base, off27 + 4), 0, cnt * 12);
        off28 += 0x38;
        off27 += 12;
    }
    fn_801AC338(self + 0x1f4, self + 0x670);
    FLD(void*, self, 0x124) = self + 0x20;
    char* p = (char*)FLD(void*, self, 0x18);
    if (FLD(unsigned long, p, 0x18) & 0x08000000) fn_801109FC(p, 1, 1);
    FLD(void*, self, 0x20c) = FLD(void*, p, 0x0);
    FLD(short, self, 0x224) = FLD(short, self, 0x66c);
    ((void (*)(void*, void*))VSLOT(self + 0x20, 0xc))(self + 0x20, self + 0x6c);
}

extern "C" void fn_801AC338(void* dst, void* src) {
    unsigned long a, b, c, d;
    float e;
    a = FLD(unsigned long, src, 0x0);
    b = FLD(unsigned long, src, 0x4);
    c = FLD(unsigned long, src, 0x8);
    d = FLD(unsigned long, src, 0xc);
    e = FLD(float, src, 0x10);
    FLD(unsigned long, dst, 0x0) = a;
    FLD(unsigned long, dst, 0x4) = b;
    FLD(unsigned long, dst, 0x8) = c;
    FLD(unsigned long, dst, 0xc) = d;
    FLD(float, dst, 0x10) = e;
}

// NONMATCHING: 99.5% call sequence matches, scheduling differs by one instruction
extern "C" void fn_801AC364(void* self) {
    fn_801ABFCC(self);
    fn_801AC338((char*)self + 0x1f4, (char*)self + 0x670);
    ((void (*)(void*, void*))VSLOT((char*)self + 0x20, 0xc))((char*)self + 0x20, (char*)self + 0x6c);
}

extern "C" void* fn_801AC3B4(void* self, long flag) {
    if (flag != 0) return 0;
    return FLD(void*, self, 0x12c);
}

// NONMATCHING: 95.7% register allocation
extern "C" void* fn_801AC3CC(void* self) {
    long out;
    long h = fn_8003101C(lbl_8054DD80, self, &out, 0, 0, -1);
    if (h == 0) return 0;
    void* r31 = fn_801ABE1C(FLD(void*, self, 0x8), 0);
    long res = fn_801216E8(r31, h, FLD(void*, self, 0x4));
    if (res == 0) {
        if (r31 != 0) VCALL_L(r31, 8, 1);
        return 0;
    }
    fn_801AD6D0((char*)r31 + 0x630, (void*)res, 7);
    if (FLD(void*, r31, 0x660) != 0)
        fn_800312A4(FLD(void*, r31, 0x660), (char*)r31 + 0x12c, (void*)K3D_material::p_Callback_LoadMaterial, 0, 0);
    fn_801ABE98(r31);
    fn_801217E8(r31, FLD(void*, self, 0x4));
    return r31;
}

extern "C" long fn_801AC4BC(void* a, void* b, void* c, void* d) {
    fn_800312A4(c, d, (void*)fn_801AC3CC, b, 0);
    return 1;
}

extern "C" void fn_801AC4FC() {}

// NONMATCHING: 79.0% pool take prologue register allocation, push tail
extern "C" void fn_801AC838(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    void* p = fn_801ADF38((char*)cur + 0x22c, fn_80090490(), 0);
    RND_PUSH_PTR(p);
}

// NONMATCHING: 87.0% pool take prologue register allocation
extern "C" void* fn_801AC950(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    fn_801AE174((char*)cur + 0x22c, *(void**)fn_80090490());
    return (char*)self + 4;
}

// NONMATCHING: 87.0% pool take prologue register allocation
extern "C" void* fn_801ACA2C(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    float f = fn_8007F238();
    fn_801ADC34((char*)cur + 0x22c, &f);
    return (char*)self + 4;
}

// NONMATCHING: 85.1% pool take prologue, float push tail
extern "C" void* fn_801ACB08(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    float v = FLD(float, cur, 0x23c);
    RND_PUSH_F(v);
    return (char*)self + 4;
}

// NONMATCHING: 79.5% float temp kept in f31 and stack slot order
extern "C" void* fn_801ACC10(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    float f = fn_8007F238();
    void* p = fn_80090490();
    fn_801ADC70((char*)cur + 0x22c, p, &f);
    return (char*)self + 4;
}

// NONMATCHING: 87.0% pool take prologue register allocation
extern "C" void* fn_801ACD00(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    long v = fn_8007E2C0();
    fn_801ADD04((char*)cur + 0x22c, &v);
    return (char*)self + 4;
}

// NONMATCHING: 86.5% pool take prologue register allocation
extern "C" void* fn_801ACDDC(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    fn_801ACEB0(fn_801ADD10((char*)cur + 0x22c));
    return (char*)self + 4;
}

extern "C" void fn_801ACEB0(void* v) {
    RND_PUSH_PTR(v);
}

// NONMATCHING: 76.2% no-pop take, float temp and call order
extern "C" void* fn_801ACEF0(void* self) {
    void* cur;
    RND_TAKE(cur);
    float f = fn_8007F238();
    void* p = fn_80090490();
    fn_801ADD18((char*)cur + 0x22c, p, &f);
    return (char*)self + 4;
}

// NONMATCHING: 82.2% no-pop take prologue register allocation
extern "C" void* fn_801ACFE0(void* self) {
    void* cur;
    RND_TAKE(cur);
    fn_801AF634((char*)cur + 0x22c);
    return (char*)self + 4;
}

// NONMATCHING: 81.1% no-pop take, integer temp and call order
extern "C" void* fn_801AD0B0(void* self) {
    void* cur;
    RND_TAKE(cur);
    long v = fn_8007E2C0();
    void* p = fn_80090490();
    fn_801ADD8C((char*)cur + 0x22c, p, &v);
    return (char*)self + 4;
}
