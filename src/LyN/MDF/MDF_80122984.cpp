// MDF vector getter, owner/type/flag natives, Reinit, ApplyDist and OBJ-pair setter natives (packet D0481).
// Engine 0x80122984-0x801233EC (main.dol).
//
// Handle word at lbl_8054DDF0+0x2380C (next at +0x23810, consumed by every native). Bit 0 set = encoded
// reference (bit 16 selects the table base: universe+0x0C sub, or lbl_8054DDF0+0x23804 slot pool); bit 0 clear =
// a raw MDF pointer.
#include "LyN/lyn.h"

#define MDF_SLOT(n) virtual void s##n();
// Vtable slot i is at vtable+0x08+4*i (no RTTI). Only the slots used here are typed.
struct MDF {
    MDF_SLOT(0) MDF_SLOT(1)
    virtual long s2();                                // +0x10 value getter (pushed by the native)
    virtual void s3();                                // +0x14
    virtual void s4();                                // +0x18 Reinit
    MDF_SLOT(5) MDF_SLOT(6) MDF_SLOT(7) MDF_SLOT(8) MDF_SLOT(9)
    MDF_SLOT(10) MDF_SLOT(11) MDF_SLOT(12) MDF_SLOT(13) MDF_SLOT(14) MDF_SLOT(15) MDF_SLOT(16) MDF_SLOT(17) MDF_SLOT(18) MDF_SLOT(19)
    MDF_SLOT(20) MDF_SLOT(21) MDF_SLOT(22) MDF_SLOT(23) MDF_SLOT(24) MDF_SLOT(25) MDF_SLOT(26) MDF_SLOT(27) MDF_SLOT(28) MDF_SLOT(29)
    MDF_SLOT(30) MDF_SLOT(31) MDF_SLOT(32) MDF_SLOT(33) MDF_SLOT(34) MDF_SLOT(35) MDF_SLOT(36) MDF_SLOT(37) MDF_SLOT(38) MDF_SLOT(39)
    virtual void s40(long packed, long z);            // +0xA8 two-word setter
    virtual MTH_tt_Vector3* s41(long packed);         // +0xAC vector getter
    MDF_SLOT(42) MDF_SLOT(43) MDF_SLOT(44)
    virtual void s45(OBJ* a, OBJ* b);                 // +0xBC OBJ pair
    unsigned long flags;    // +0x04: bit 0x2 = apply, bit 0x8 = render
    char pad08[2];
    unsigned short type;    // +0x0A
    char pad0C[4];
    unsigned short distA;   // +0x10
    unsigned short distB;   // +0x12
    char pad14[4];
    void* owner;            // +0x18
};

extern char* lbl_8054DDF0;          // engine context
extern char* lbl_8054DD84;          // universe: +0x0C sub object, +0x18 table of object pointers
extern char* lbl_8054DE18;          // VM value buffer
extern char** lbl_8054DE1C;         // VM pointer stack
extern long lbl_8054DE20;           // VM stack byte cursor
extern long lbl_8054DE24;           // VM stack count

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" unsigned long fn_80076DE4(void* universe, void* base, unsigned long hi, unsigned long lo);
extern "C" long fn_8007E2C0();
extern "C" void fn_8007E434(long);
extern "C" OBJ* fn_80090490();

// Handle resolve (encoded or raw pointer) followed by the consume (next -> current).
#define MDF_RESOLVE_CONSUME(m) {                                                                   \
    unsigned long h_ = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);                                  \
    if (h_ & 1) {                                                                                  \
        if (h_ & 0x10000)                                                                          \
            m = (MDF*)fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0xC) + 0x18, (h_ & 0xFFFF0000UL) >> 17, (unsigned short)((unsigned long)(unsigned short)h_ >> 1)); \
        else                                                                                       \
            m = (MDF*)fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DDF0 + 0x23804) + 0x2C, (h_ & 0xFFFF0000UL) >> 17, (unsigned short)((unsigned long)(unsigned short)h_ >> 1)); \
    } else {                                                                                       \
        m = (MDF*)h_;                                                                              \
    }                                                                                              \
    *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);         \
}

// VM vector push: 12 bytes copied to the value buffer, pointer pushed on the pointer stack.
#define MDF_PUSH_V(v) { memcpy(lbl_8054DE18 + lbl_8054DE20, &(v), 12); long n_ = lbl_8054DE24;      \
    lbl_8054DE1C[n_] = lbl_8054DE18 + lbl_8054DE20; lbl_8054DE24 = n_ + 1; lbl_8054DE20 = lbl_8054DE20 + 12; }

// Vector getter: *out = *m->s41(packed). Called by the native below (out of line). Exact.
extern "C" void fn_80122984(MDF* m, long x, long y, MTH_tt_Vector3* out) {
    float* v = (float*)m->s41((y << 16) | x);
    float* o = (float*)out;
    o[0] = v[0];
    o[1] = v[1];
    o[2] = v[2];
}

// NONMATCHING: 86% handle-resolve block scheduling and register choice (logic verified)
extern "C" char* fn_801229DC(char* pc) {
    MTH_tt_Vector3 v;
    long x, y;
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    fn_80122984(m, x, y, &v);
    MDF_PUSH_V(v);
    return pc + 4;
}

// NONMATCHING: 88% handle-resolve block scheduling and register choice (logic verified)
extern "C" char* fn_80122AF8(char* pc) {
    MDF* m;
    long x, y, z;
    MDF_RESOLVE_CONSUME(m);
    z = fn_8007E2C0();
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    m->s40((y << 16) | x, z);
    return pc + 4;
}

void* MDF_OwnerGet_C(MDF* m) { return m->owner; }

// NONMATCHING: 88% handle-resolve block scheduling and register choice (logic verified)
extern "C" char* fn_80122BEC(char* pc) {
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    fn_8007E434((long)MDF_OwnerGet_C(m));
    return pc + 4;
}

unsigned short MDF_GetType_C(MDF* m) { return m->type; }

// NONMATCHING: 88% handle-resolve block scheduling and register choice (logic verified)
extern "C" char* fn_80122CB0(char* pc) {
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    fn_8007E434(MDF_GetType_C(m));
    return pc + 4;
}

// Resolves the handle (result unused) and pushes 0.
// NONMATCHING: 88% handle-resolve block scheduling (logic verified)
extern "C" char* fn_80122D6C(char* pc) {
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    fn_8007E434(0);
    return pc + 4;
}

// Pops one value and discards it, then consumes the handle.
// NONMATCHING: 88% handle-resolve block scheduling (logic verified)
extern "C" char* fn_80122E20(char* pc) {
    MDF* m;
    fn_8007E2C0();
    MDF_RESOLVE_CONSUME(m);
    return pc + 4;
}

long MDF_IsRender_C(MDF* m) { return (m->flags & 0x8) != 0; }

// NONMATCHING: 88% handle-resolve block scheduling (logic verified)
extern "C" char* fn_80122EE4(char* pc) {
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    fn_8007E434(MDF_IsRender_C(m));
    return pc + 4;
}

long MDF_IsApply_C(MDF* m) { return (m->flags & 0x2) != 0; }

// NONMATCHING: 88% handle-resolve block scheduling (logic verified)
extern "C" char* fn_80122FC0(char* pc) {
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    fn_8007E434(MDF_IsApply_C(m));
    return pc + 4;
}

void MDF_Reinit_C(MDF* m) { m->s4(); }

// NONMATCHING: 83% handle-resolve block scheduling: target keeps m in r5 across the join (logic verified)
extern "C" char* fn_80123098(char* pc) {
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    MDF_Reinit_C(m);
    return pc + 4;
}

// NONMATCHING: 88% handle-resolve block scheduling and OBJ pop order (logic verified)
extern "C" char* fn_80123160(char* pc) {
    MDF* m;
    OBJ* a;
    OBJ* b;
    MDF_RESOLVE_CONSUME(m);
    a = fn_80090490();
    b = fn_80090490();
    m->s45(b, a);
    return pc + 4;
}

void MDF_ApplyDistSet_C(MDF* m, long a, long b) {
    m->distA = (unsigned short)a;
    m->distB = (unsigned short)b;
}

// NONMATCHING: 88% handle-resolve block scheduling and pop register choice (logic verified)
extern "C" char* fn_80123250(char* pc) {
    MDF* m;
    long a, b;
    MDF_RESOLVE_CONSUME(m);
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    MDF_ApplyDistSet_C(m, a, b);
    return pc + 4;
}

// NONMATCHING: 84% handle-resolve block scheduling: m merge register and missing mr after the call (logic verified)
extern "C" char* fn_80123320(char* pc) {
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    fn_8007E434(m->s2());
    return pc + 4;
}
