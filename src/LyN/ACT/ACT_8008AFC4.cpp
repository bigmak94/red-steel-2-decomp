// ACT mixing script natives 0x8008AFC4-0x8008BFA8 (packet D0446).
// Every native starts with the same pending-request resolve and dequeue on the mix state (lbl_8054DDF0, +0x2380C / +0x23810):
//   state word v at +0x2380C: bit 0 = pending request, bit 16 = source selector, bits 1-15 and 17-31 = two 15-bit fields.
//   An ACT* in +0x2380C is the current mix target; +0x23810 is the next one (dequeued by the natives).
// ACT slots: pointer array at +0x30 + 4*i (6 slots, 5 for ACT_MixGet_C), slot +0x0 owner, +0x28 u16, +0x2C owner ACT*,
//   +0x30 flags (bit 2 = 0x4), +0x44 -> u16 at +0xA (flag word), +0x48 u16, +0x4C float, +0x178 float, +0x1C0 float.
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44, opaque ACT

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define U16(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))
#define FLT(p, o) (*(float*)((char*)(p) + (o)))

extern char* lbl_8054DDF0;                  // mix state (pointer)
extern char* lbl_8054DD84;                  // ViD singleton
extern float lbl_8054DBB8;                  // float constant written into a slot (+0x1C0)
extern float lbl_8054F060;                  // 0.0f

// VM stack helpers
extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" void fn_8007E434(long);          // push long
extern "C" void fn_8007F298(float);         // push float

extern "C" void* fn_80076DE4(char*, char*, unsigned long, unsigned long);
extern "C" void fn_80083274(ACT*, unsigned char, unsigned short, long);
extern "C" void fn_800837F8(ACT*, long, float);
extern "C" float fn_80083F60(ACT*, long);
extern "C" void fn_8008388C(ACT*, long, long, float);
extern "C" void fn_80083814(ACT*, long, unsigned short, long);
extern "C" void fn_80083964(ACT*, long, long, float);
extern "C" void fn_80083330(ACT*, long, float);
extern "C" long fn_800865D8(ACT*, long);
extern "C" float fn_80196B88(char*, long);
extern "C" unsigned long fn_80196E1C(char*, char*, long);
extern "C" void fn_8008B4A4(ACT*, long, long);
extern "C" unsigned long fn_8008B5DC(ACT*, long);
extern "C" unsigned short fn_8008BAB0(ACT*, long);
extern "C" long fn_8008BBA4(ACT*, long, long);
long ACT_MixGet_C(ACT*, long);

// Resolve the pending request packed in the state word (the common prologue of every native). Macros, not inline
// functions: the helper is inlined as a statement block in every native of the original.
#define ACT_MIX_RESOLVE_PENDING()                                                                 \
    {                                                                                             \
        char* s_ = lbl_8054DDF0 + 0x20000;                                                                  \
        unsigned long v_ = U32(s_, 0x380C);                                                      \
        if (v_ & 1) {                                                                             \
            void* r_;                                                                             \
            if (v_ & 0x10000) {                                                                   \
                r_ = fn_80076DE4(lbl_8054DD84, PTR(lbl_8054DD84, 0xc) + 0x18,                     \
                                 (v_ & 0xFFFF0000) >> 17,                                         \
                                 (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));     \
            } else {                                                                              \
                r_ = fn_80076DE4(lbl_8054DD84, PTR(s_, 0x3804) + 0x2c,                           \
                                 (v_ & 0xFFFF0000) >> 17,                                         \
                                 (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));     \
            }                                                                                     \
            U32(lbl_8054DDF0, 0x2380C) = (unsigned long)r_;                                       \
        }                                                                                         \
    }

// Dequeue the current mix target (the next one moves into its place).
#define ACT_MIX_DEQUEUE(dst)                                                                      \
    {                                                                                             \
        (dst) = (ACT*)U32(lbl_8054DDF0, 0x2380C);                                                 \
        U32(lbl_8054DDF0, 0x2380C) = U32(lbl_8054DDF0, 0x23810);                                  \
    }

void ACT_MixChannelRemove_C(ACT* a, long x, long y) {
    fn_80083274(a, (unsigned char)x, (unsigned short)y, 0);
}

// NONMATCHING: 86% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008AFD4(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long y = fn_8007E2C0();
    long x = fn_8007E2C0();
    fn_80083274(a, (unsigned char)x, (unsigned short)y, 0);
    return pc + 4;
}

void ACT_MixPlaySpeedSet_C(ACT* a, long id, float speed) {
    fn_800837F8(a, id, speed);
}

// NONMATCHING: 86% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008B0C4(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    float f = fn_8007F238();
    long id = fn_8007E2C0();
    fn_800837F8(a, id, f);
    return pc + 4;
}

// NONMATCHING: 87% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008B1B0(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    unsigned long idx = fn_8007E2C0();
    float f;
    if (idx < 6) {
        f = FLT(PTR((char*)a + idx * 4, 0x30), 0x4c);
    } else {
        f = lbl_8054F060;
    }
    fn_8007F298(f);
    return pc + 4;
}

// NONMATCHING: 89% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008B2A8(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    float f = fn_8007F238();
    long idx = fn_8007E2C0();
    fn_8008388C(a, idx, 0, f);
    FLT(PTR((char*)a + idx * 4, 0x30), 0x1c0) = lbl_8054DBB8;
    return pc + 4;
}

// NONMATCHING: 86% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008B3C4(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long p = fn_8007E2C0();
    float f = fn_80083F60(a, (unsigned char)p);
    fn_8007F298(f);
    return pc + 4;
}


// NONMATCHING: 86% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008B4F8(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long value = fn_8007E2C0();
    long idx = fn_8007E2C0();
    fn_8008B4A4(a, idx, value);
    return pc + 4;
}

// Defined after its caller (address order differs): the original calls it out of line (bl), so it must not inline.
extern "C" void fn_8008B4A4(ACT* a, long idx, long value) {
    fn_80083814(a, idx, (unsigned short)value, 0);
    FLT(PTR((char*)a + idx * 4, 0x30), 0x1c0) = lbl_8054DBB8;
}


// NONMATCHING: 86% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008B668(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long idx = fn_8007E2C0();
    unsigned long v = fn_8008B5DC(a, idx);
    fn_8007E434((unsigned short)v);
    return pc + 4;
}

// Defined after its caller (address order differs): the original calls it out of line (bl), so it must not inline.
extern "C" unsigned long fn_8008B5DC(ACT* a, long idx) {
    char* owner = 0;
    char* p = 0;
    char* slot = PTR((char*)a + idx * 4, 0x30);
    if (U32(slot, 0x30) & 4) {
        if (U16(slot, 0x28) == 0) {
            char* oa = PTR(slot, 0x2c);
            owner = PTR(slot, 0);
            p = PTR((char*)oa + idx * 4, 0x30) + 4;
        }
    } else {
        owner = PTR(slot, 0);
        p = slot + 4;
    }
    if (owner != 0) {
        return fn_80196E1C(owner, p, 0) & 0xFFFF;
    }
    return 0;
}

void ACT_ItemMixTimeRatioSet_C(ACT* a, long idx, float ratio) {
    fn_80083964(a, idx, 0, ratio);
    FLT(PTR((char*)a + idx * 4, 0x30), 0x1c0) = lbl_8054DBB8;
}

// NONMATCHING: 89% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008B798(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    float f = fn_8007F238();
    long idx = fn_8007E2C0();
    fn_80083964(a, idx, 0, f);
    FLT(PTR((char*)a + idx * 4, 0x30), 0x1c0) = lbl_8054DBB8;
    return pc + 4;
}

// NONMATCHING: 89% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008B8B4(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long idx = fn_8007E2C0();
    char* slot = PTR((char*)a + idx * 4, 0x30);
    float d = fn_80196B88(PTR(slot, 0), 0);
    float n = fn_80083F60(a, idx);
    fn_8007F298(n / d);
    return pc + 4;
}

long ACT_MixFinished_C(ACT* a, long idx) {
    return fn_800865D8(a, idx);
}

// NONMATCHING: 85% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008B9D4(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800865D8(a, idx));
    return pc + 4;
}


// NONMATCHING: 84% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008BAC8(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_8008BAB0(a, idx));
    return pc + 4;
}

// Defined after its caller (address order differs): the original calls it out of line (bl), so it must not inline.
extern "C" unsigned short fn_8008BAB0(ACT* a, long idx) {
    return U16(PTR(PTR((char*)a + idx * 4, 0x30), 0x44), 0xa);
}


// NONMATCHING: 86% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008BBC0(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long mask = fn_8007E2C0();
    long idx = fn_8007E2C0();
    fn_8007E434(fn_8008BBA4(a, idx, mask));
    return pc + 4;
}

// Defined after its caller (address order differs): the original calls it out of line (bl), so it must not inline.
extern "C" long fn_8008BBA4(ACT* a, long idx, long mask) {
    return mask & U16(PTR(PTR((char*)a + idx * 4, 0x30), 0x44), 0xa);
}

void ACT_MixValueSet_C(ACT* a, long idx, float value) {
    fn_80083330(a, idx, value);
}

// NONMATCHING: 86% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008BCAC(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    float f = fn_8007F238();
    long idx = fn_8007E2C0();
    fn_80083330(a, idx, f);
    return pc + 4;
}

// NONMATCHING: 87% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008BD98(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    unsigned long idx = fn_8007E2C0();
    float f;
    if (idx < 5) {
        f = FLT(PTR((char*)a + idx * 4, 0x30), 0x178);
    } else {
        f = lbl_8054F060;
    }
    fn_8007F298(f);
    return pc + 4;
}


// NONMATCHING: 85% prologue/pending-request register allocation and tail schedule differ; logic verified
extern "C" char* fn_8008BECC(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long idx = fn_8007E2C0();
    fn_8007E434(ACT_MixGet_C(a, idx));
    return pc + 4;
}

// Defined after its caller (address order differs): the original calls it out of line (bl), so it must not inline.
long ACT_MixGet_C(ACT* a, long idx) {
    unsigned short v;
    if ((unsigned long)idx < 5) {
        v = U16(PTR((char*)a + idx * 4, 0x30), 0x48);
    } else {
        v = 0xFFFF;
    }
    long ret = -1;
    if (v != 0xFFFF) {
        ret = v;
    }
    return ret;
}
