// SLib sound library: SLib_file_S (cursor-driven file reader) and its neighbours, engine 0x801D42D8-0x801D48C4 (packet D0314).
// Cursor = a void* local whose address goes to the Priv_ReadDOE* / fn_8002CCDC readers; each reader advances it.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];           // engine heap (fn_800403C4 = free)
extern char lbl_8044F9F8[0x38];            // vtable of SLib_file_S
extern char lbl_8044FA30[0x38];            // vtable of the second class (0x18 bytes)

extern "C" unsigned long fn_8002CCDC(void*, long, long, long);   // read a 32-bit tag/value from the cursor
extern "C" unsigned long fn_8002CD98(void*, long, long);
extern "C" float fn_8002CE54(void*, long, long);
extern "C" void fn_8002DD9C(void*, void*, unsigned char, const char*);
void Priv_ReadDOEf32(float*, void**, unsigned char, const char*);
void Priv_ReadDOEi32(unsigned long*, void**, unsigned char, const char*);
extern "C" void* fn_801B7DE4(void*, void*);
extern "C" void fn_801B7D5C(void*);                               // base ctor
extern "C" void fn_801B7D80(void*, long);                         // base dtor (flag 0 = no delete)
extern "C" void fn_801B7E9C(void*, void*);
extern "C" void fn_801D42B0(void*);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* fn_801D41D8(void*, void*);

class SLib_file_S {
public:
    ~SLib_file_S();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void* vt;                              // 0x00 vptr (stored by fn_801D4360, not by the dtor)
    long x4;                               // 0x04 (10 after the ctor)
    char pad8[8];
    char sub10[0x1c];                      // 0x10: sub-object set up by fn_801D42B0
    char x2c[0x110];                       // 0x2C: cleared by the ctor, reader target for tag 0xEA55
};

// Vtable view of the SLib_file_S / second-class objects: the vptr is the symbol address; slot at +0x24 is index 7 (8 + 4*index).
class SLib_vt_ {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(unsigned long rd);
};

// Record of the 0xEA51 chunk of SLib_file_S: three (long, ulong) pairs and a float. The compiler keeps only the float store.
struct SLib_file_chunk_ { long w0, w4, w8, wC, w10, w14; float f18; };
struct SLib_x4_ { char p0[4]; unsigned long x4; };
struct SLib_obj2_ { void* vt; long x4; char pad8[0xc]; long x14; };

extern "C" void* fn_801D42D8(void* self, void* cur) {
    fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002DD9C(0, &cur, 1, 0);
    fn_8002DD9C(0, &cur, 1, 0);
    Priv_ReadDOEf32(0, &cur, 1, 0);
    Priv_ReadDOEi32(0, &cur, 1, 0);
    return cur;
}

extern "C" void* fn_801D4360(void* self) {
    fn_801B7D5C(self);
    *(void**)self = lbl_8044F9F8;
    fn_801D42B0((char*)self + 0x10);
    memset((char*)self + 0x2C, 0, 0x110);
    ((SLib_file_S*)self)->x4 = 10;
    return self;
}

extern "C" void* fn_801D43BC(void* self, void* cur) {
    unsigned long tag;
    SLib_file_chunk_ rec;
    do {
        tag = fn_8002CCDC(&cur, 2, 0, 0);
        if (tag == 0xEA51) {
            fn_8002CD98(&cur, 2, 0);
            fn_8002CCDC(&cur, 2, 0, 0);
            fn_8002CD98(&cur, 2, 0);
            fn_8002CCDC(&cur, 2, 0, 0);
            fn_8002CD98(&cur, 2, 0);
            fn_8002CCDC(&cur, 2, 0, 0);
            rec.f18 = fn_8002CE54(&cur, 2, 0);
        } else if (tag == 0xEA52) {
            cur = fn_801B7DE4(self, cur);
        } else if (tag == 0xEA53) {
            cur = fn_801D41D8((char*)self + 0x10, cur);
        } else if (tag == 0xEA54) {
            unsigned long rd = fn_8002CD98(&cur, 2, 0);
            ((SLib_vt_*)self)->f7(rd);
        } else if (tag == 0xEA55) {
            cur = fn_801D42D8((char*)self + 0x2C, cur);
        }
    } while (tag != 0xFFFFFFFF);
    return cur;
}

extern "C" void fn_801D4520() {}

extern "C" void fn_801D4524(void* a, void* b) {
    fn_801B7E9C(a, b);
}

// x4 equality test: d = a->x4 - b->x4; result = (d == 0), built as (~((d | -d) >> 31)) & 1 (matches the target's neg/or/srawi/nor/clrlwi)
extern "C" long fn_801D4528(void* a, void* b) {
    long d = ((SLib_x4_*)a)->x4 - ((SLib_x4_*)b)->x4;
    long s = (d | -d) >> 31;
    return (long)((~s) & 1);
}

extern "C" void fn_801D454C() {}

extern "C" long fn_801D4550() { return 0; }

extern "C" void fn_801D4558() {}

extern "C" long fn_801D455C() { return 0; }

extern "C" void fn_801D4564() {}

// dtor: non-virtual (the vptr is stored only by fn_801D4360); calls the base dtor with flag 0, then deletes when flag > 0
SLib_file_S::~SLib_file_S() {
    fn_801B7D80(this, 0);
}

extern "C" void* fn_801D45C4(void* self, void* cur) {
    long f = fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002DD9C(0, &cur, 1, 0);
    if (f != 0) Priv_ReadDOEi32(0, &cur, 1, 0);
    return cur;
}

extern "C" void* fn_801D4638(void* self) {
    fn_801B7D5C(self);
    ((SLib_obj2_*)self)->vt = lbl_8044FA30;
    ((SLib_obj2_*)self)->x14 = 0;
    ((SLib_obj2_*)self)->x4 = 4;
    return self;
}

extern "C" void* fn_801D4684(void* self, void* cur) {
    unsigned long tag;
    do {
        tag = fn_8002CCDC(&cur, 2, 0, 0);
        if (tag == 0xEA51) {
            fn_8002CD98(&cur, 2, 0);
            fn_8002CCDC(&cur, 2, 0, 0);
        } else if (tag == 0xEA52) {
            cur = fn_801B7DE4(self, cur);
        } else if (tag == 0xEA53) {
            cur = fn_801D45C4((char*)self + 0x10, cur);
        } else if (tag == 0xEA54) {
            unsigned long rd = fn_8002CD98(&cur, 2, 0);
            ((SLib_vt_*)self)->f7(rd);
        }
    } while (tag != 0xFFFFFFFF);
    return cur;
}

extern "C" void fn_801D4770() {}

extern "C" void fn_801D4774(void* a, void* b) {
    fn_801B7E9C(a, b);
}

extern "C" void fn_801D4778() {}

// x4 equality test (same bytes as fn_801D4528): d = a->x4 - b->x4; result = (d == 0), built as (~((d | -d) >> 31)) & 1
extern "C" long fn_801D477C(void* a, void* b) {
    long d = ((SLib_x4_*)a)->x4 - ((SLib_x4_*)b)->x4;
    long s = (d | -d) >> 31;
    return (~s) & 1;
}

extern "C" long fn_801D47A0() { return 0; }

extern "C" void fn_801D47A8() {}

extern "C" long fn_801D47AC() { return 0; }

extern "C" void fn_801D47B4() {}

extern "C" void* fn_801D47B8(void* self, long flags) {
    if (self) {
        fn_801B7D80(self, 0);
        if ((short)flags > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void* fn_801D4814(void* self, void* cur) {
    long f = fn_8002CCDC(&cur, 2, 0, 0);
    Priv_ReadDOEf32(0, &cur, 1, 0);
    Priv_ReadDOEf32(0, &cur, 1, 0);
    Priv_ReadDOEi32(0, &cur, 1, 0);
    Priv_ReadDOEi32(0, &cur, 1, 0);
    if (f != 0) Priv_ReadDOEi32(0, &cur, 1, 0);
    return cur;
}
