// ACT mix script natives 0x80090FEC-0x80091928 (packet D0468).
// Same mix state as ACT_8008AFC4.cpp: lbl_8054DDF0 (pointer), state word at +0x2380C (pending request, bit 0),
// +0x23810 = next ACT* in the queue. Each native resolves the pending request, dequeues the current ACT* and
// pops its arguments. ACT slots: pointer array at +0x30 + 4*i, slot +0x17E u8 flag byte, +0x44 -> object with
// float at +0x4C and float at +0x1C0 (written by the natives below).
#include "LyN/lyn.h"                        // opaque ACT

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define U8(p, o) (*(unsigned char*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))
#define FLT(p, o) (*(float*)((char*)(p) + (o)))

extern char* lbl_8054DDF0;                  // mix state (pointer)
extern char* lbl_8054DD84;                  // ViD singleton
extern char* lbl_8054DDCC;                  // trigger instigator (pointer, read by ACT_TriggerInstigatorGet_C)
extern long lbl_8054DDBC;                   // pushed by fn_8009156C
extern long lbl_8054D13C;                   // pushed by fn_800915A0 (-1)
extern long lbl_8054D140;                   // pushed by fn_80091610 (-1)
extern float lbl_8054DDC0;                  // float state, pushed by fn_80091644 / used as base of the differences
extern float lbl_8054DDC4;
extern float lbl_8054DDC8;
extern float lbl_8054DBB8;                  // float constant written into a slot (+0x1C0)
extern float lbl_8054F060;                  // 0.0f

// VM stack helpers
extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" void fn_8007E434(long);          // push long
extern "C" void fn_8007F298(float);         // push float

extern "C" void* fn_80076DE4(char*, char*, unsigned long, unsigned long);
extern "C" void fn_800837F8(ACT*, long, float);
extern "C" void fn_80083964(ACT*, long, long, float);
extern "C" void fn_80083A08(ACT*, unsigned long, unsigned char);
extern "C" void fn_80083A1C(ACT*, unsigned long, float);
extern "C" long fn_800865D8(ACT*, long);
extern "C" float fn_80087278(char*, float);
extern "C" float fn_800872F0(char*, float);

// Resolve the pending request packed in the state word (the common prologue of every native; macro, as in
// ACT_8008AFC4.cpp, because the original inlines the block into each native).
#define ACT_MIX_RESOLVE_PENDING()                                                                 \
    {                                                                                             \
        char* s_ = lbl_8054DDF0 + 0x20000;                                                        \
        unsigned long v_ = U32(s_, 0x380C);                                                       \
        if (v_ & 1) {                                                                             \
            if (v_ & 0x10000) {                                                                   \
                U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(                          \
                    lbl_8054DD84, PTR(lbl_8054DD84, 0xc) + 0x18,                                  \
                    (v_ & 0xFFFF0000) >> 17,                                                      \
                    (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                  \
            } else {                                                                              \
                U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(                          \
                    lbl_8054DD84, PTR(s_, 0x3804) + 0x2c,                                         \
                    (v_ & 0xFFFF0000) >> 17,                                                      \
                    (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                  \
            }                                                                                     \
        }                                                                                         \
    }

// Dequeue the current mix target (the next one moves into its place).
#define ACT_MIX_DEQUEUE(dst)                                                                      \
    {                                                                                             \
        (dst) = (ACT*)U32(lbl_8054DDF0, 0x2380C);                                                 \
        U32(lbl_8054DDF0, 0x2380C) = U32(lbl_8054DDF0, 0x23810);                                  \
    }

// ---- 0x80090FEC: native, push the result of ACT_xxx(current, 5)
// NONMATCHING: 90.7% shared resolve-prologue schedule (arg order, addis reg) differs; logic verified
extern "C" char* fn_80090FEC(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    fn_8007E434(fn_800865D8(a, 5));
    return pc + 4;
}

// ---- 0x800910C0: float helper, flag selects the 0x40 (flag != 0) or 0x44 sub-object of the slot 0x44 chain
// NONMATCHING: 92% conditional-return layout (beqlr) differs; logic verified
extern "C" float fn_800910C0(ACT* a, long flag) {
    float zero = lbl_8054F060;
    char* o = PTR(a, 0x44);
    if (flag) {
        o = PTR(o, 0x40);
        if (o) return fn_80087278(o, zero);
        return zero;
    }
    o = PTR(o, 0x44);
    if (o) return fn_800872F0(o, zero);
    return zero;
}

// ---- 0x800910F4: native, push fn_800910C0(current, pop)
// NONMATCHING: 91.0% shared resolve-prologue schedule (arg order, addis reg) differs; logic verified
extern "C" char* fn_800910F4(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long flag = fn_8007E2C0();
    fn_8007F298(fn_800910C0(a, flag));
    return pc + 4;
}

// ---- 0x800911D0: native, fn_800837F8(current, 5, pop float)
// NONMATCHING: 90.8% shared resolve-prologue schedule (arg order, addis reg) differs; logic verified
extern "C" char* fn_800911D0(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    float f = fn_8007F238();
    fn_800837F8(a, 5, f);
    return pc + 4;
}

// ---- 0x800912A8: native, push current->+0x44->+0x4C
// NONMATCHING: 90.7% shared resolve-prologue schedule (arg order, addis reg) differs; logic verified
extern "C" char* fn_800912A8(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    fn_8007F298(FLT(PTR(a, 0x44), 0x4C));
    return pc + 4;
}

// ---- 0x8009137C: native, fn_80083964(current, 5, pop long, pop float); current->+0x44->+0x1C0 = lbl_8054DBB8
// NONMATCHING: 92.0% shared resolve-prologue schedule (arg order, addis reg) differs; logic verified
extern "C" char* fn_8009137C(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long idx = fn_8007E2C0();
    float f = fn_8007F238();
    fn_80083964(a, 5, idx, f);
    FLT(PTR(a, 0x44), 0x1C0) = lbl_8054DBB8;
    return pc + 4;
}

// ---- 0x80091474: native, fn_80083A08(current, 5, (unsigned char)pop); fn_80083A1C(current, 5, 0.0f)
// NONMATCHING: 92.0% shared resolve-prologue schedule (arg order, addis reg) differs; logic verified
extern "C" char* fn_80091474(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long v = fn_8007E2C0();
    fn_80083A08(a, 5, (unsigned char)v);
    fn_80083A1C(a, 5, lbl_8054F060);
    return pc + 4;
}

// ---- 0x8009156C: native, push lbl_8054DDBC
extern "C" char* fn_8009156C(char* pc) {
    fn_8007E434(lbl_8054DDBC);
    return pc + 4;
}

// ---- 0x800915A0: native, push lbl_8054D13C
extern "C" char* fn_800915A0(char* pc) {
    fn_8007E434(lbl_8054D13C);
    return pc + 4;
}

// ---- 0x800915D4: ACT_TriggerInstigatorGet_C(void)
ACT* ACT_TriggerInstigatorGet_C() {
    return (ACT*)lbl_8054DDCC;
}

// ---- 0x800915DC: native, push the trigger instigator
extern "C" char* fn_800915DC(char* pc) {
    fn_8007E434((long)lbl_8054DDCC);
    return pc + 4;
}

// ---- 0x80091610: native, push lbl_8054D140
extern "C" char* fn_80091610(char* pc) {
    fn_8007E434(lbl_8054D140);
    return pc + 4;
}

// ---- 0x80091644: native, push lbl_8054DDC0
extern "C" char* fn_80091644(char* pc) {
    fn_8007F298(lbl_8054DDC0);
    return pc + 4;
}

// ---- 0x80091678: native, push lbl_8054DDC8
extern "C" char* fn_80091678(char* pc) {
    fn_8007F298(lbl_8054DDC8);
    return pc + 4;
}

// ---- 0x800916AC: native, push lbl_8054DDC4 - lbl_8054DDC0
extern "C" char* fn_800916AC(char* pc) {
    fn_8007F298(lbl_8054DDC4 - lbl_8054DDC0);
    return pc + 4;
}

// ---- 0x800916E8: native, push lbl_8054DDC8 - lbl_8054DDC0
extern "C" char* fn_800916E8(char* pc) {
    fn_8007F298(lbl_8054DDC8 - lbl_8054DDC0);
    return pc + 4;
}

// ---- 0x80091758: native, fn_80091724(current, pop idx, pop set, pop clear)
// (the original calls fn_80091724 out of line: it is defined after this function on purpose)
extern "C" void fn_80091724(ACT* a, unsigned long idx, unsigned long set, unsigned long clr);

// NONMATCHING: 91.8% shared resolve-prologue schedule (arg order, addis reg) differs; logic verified; calls fn_80091724 out of line (defined after it on purpose); pop-to-register order fixed
extern "C" char* fn_80091758(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    unsigned long idx, set, clr;
    ACT_MIX_DEQUEUE(a);
    clr = fn_8007E2C0();
    set = fn_8007E2C0();
    idx = fn_8007E2C0();
    fn_80091724(a, idx, set, clr);
    return pc + 4;
}

// ---- 0x80091724: slot(a, idx) flag byte at +0x17E: |= set & 0xF, then &= ~(clr & 0xF)
// NONMATCHING: 92% slot address and flag-byte load schedule differ; logic verified
extern "C" void fn_80091724(ACT* a, unsigned long idx, unsigned long set, unsigned long clr) {
    unsigned long s = set & 0xF;
    char* o = PTR((char*)a + idx * 4, 0x30);
    U8(o, 0x17E) = U8(o, 0x17E) | s;
    U8(o, 0x17E) = U8(o, 0x17E) & ~(clr & 0xF);
}

// ---- 0x80091848: native, push slot(current, pop idx) flag byte at +0x17E
// NONMATCHING: 91.2% shared resolve-prologue schedule (arg order, addis reg) differs; logic verified; slot address operand order differs
extern "C" char* fn_80091848(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long idx = fn_8007E2C0();
    fn_8007E434(U8(PTR((char*)a + idx * 4, 0x30), 0x17E));
    return pc + 4;
}
