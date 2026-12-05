// Dynamics (DYN) script natives and accessors, engine 0x800A9684-0x800AA2D0 (packet D0491).
// DYN layout (raw offsets from the asm): +0x2C0 float (set by the float natives), +0x2C4 float (set by
// fn_800A9F8C), +0x2C8 u32 crossable flags, +0x2EC vector friction, +0x2F8 vector gravity, +0x310 vector speed,
// +0x31C u32 flags, +0x320 u8 max push.
// The current DYN is taken from the script-VM handle queue at lbl_8054DDF0+0x2380C (same as ACT_TAKE_CUR).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy

#define DYN_U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define DYN_FLT(p, o) (*(float*)((char*)(p) + (o)))
#define DYN_U8(p, o)  (*(unsigned char*)((char*)(p) + (o)))

struct DYN;

extern void* lbl_8054DDF0;                  // script-VM globals: handle queue at +0x2380C, next head at +0x23810
extern void* lbl_8054DD84;                  // universe (ViD singleton)

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();   // pop vector
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_8007F298(float f);       // push float
extern "C" void fn_8007F080(MTH_tt_Vector3* v);   // push vector

// Takes the current DYN: resolve the queue head when bit 0 is set (bit 16 selects the universe pool, otherwise
// the pool at +0x23804), then the pending head at +0x23810 becomes the head.
#define DYN_TAKE_CUR(dst) {     unsigned long v_ = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);     if (v_ & 1) {         if (v_ & 0x10000) {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xFFFF0000) >> 17, (v_ & 0xFFFF) >> 1);         } else {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (v_ & 0xFFFF0000) >> 17, (v_ & 0xFFFF) >> 1);         }     }     dst = *(char**)((char*)lbl_8054DDF0 + 0x2380c);     *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); }

// 12-byte vector moves with literal displacements (psq_l / psq_st at the offsets the target uses).
#define DYN_VEC_STORE(base, o0, o1, src) { \
    register char* _b = (char*)(base); \
    register const MTH_tt_Vector3* _s = (src); \
    asm { psq_l f0, 0(_s), 0, 0; psq_st f0, o0(_b), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f0, o1(_b), 1, 0 } \
}
#define DYN_VEC_LOAD(out, base, o0, o1) { \
    register const char* _b = (char*)(base); \
    register MTH_tt_Vector3* _d = (out); \
    asm { psq_l f0, o0(_b), 0, 0; psq_st f0, 0(_d), 0, 0; psq_l f0, o1(_b), 1, 0; psq_st f0, 8(_d), 1, 0 } \
}

// ---- 0x800A9684: DYN flags word at +0x31C
unsigned long DYN_FlagsGet_C(DYN* dyn) { return DYN_U32(dyn, 0x31c); }

// ---- 0x800A968C: native, pushes the flags of the current DYN
// NONMATCHING: 86% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800A968C(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    fn_8007E434((long)DYN_FlagsGet_C((DYN*)cur));
    return pc + 4;
}

// ---- 0x800A975C: speed vector at +0x310
void DYN_SpeedSet_C(DYN* dyn, MTH_tt_Vector3* v) { DYN_VEC_STORE(dyn, 0x310, 0x318, v); }

// ---- 0x800A9770: native, pops a vector and sets the speed of the current DYN
// NONMATCHING: 87% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800A9770(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    MTH_tt_Vector3* v = fn_8007E678();
    DYN_SpeedSet_C((DYN*)cur, v);
    return pc + 4;
}

// ---- 0x800A9848: speed vector out
void DYN_SpeedGet_C(DYN* dyn, MTH_tt_Vector3* out) { DYN_VEC_LOAD(out, dyn, 0x310, 0x318); }

// ---- 0x800A985C: native, pushes the speed of the current DYN
// NONMATCHING: 87% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800A985C(char* pc) {
    char* cur;
    MTH_tt_Vector3 tmp;
    DYN_TAKE_CUR(cur);
    DYN_SpeedGet_C((DYN*)cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x800A9934: gravity vector at +0x2F8
void DYN_GravitySet_C(DYN* dyn, MTH_tt_Vector3* v) { DYN_VEC_STORE(dyn, 0x2f8, 0x300, v); }

// ---- 0x800A9948: native, pops a vector and sets the gravity of the current DYN
// NONMATCHING: 87% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800A9948(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    MTH_tt_Vector3* v = fn_8007E678();
    DYN_GravitySet_C((DYN*)cur, v);
    return pc + 4;
}

// ---- 0x800A9A20: friction vector at +0x2EC
void DYN_FrictionSet_C(DYN* dyn, MTH_tt_Vector3* v) { DYN_VEC_STORE(dyn, 0x2ec, 0x2f4, v); }

// ---- 0x800A9A34: native, pops a vector and sets the friction of the current DYN
// NONMATCHING: 87% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800A9A34(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    MTH_tt_Vector3* v = fn_8007E678();
    DYN_FrictionSet_C((DYN*)cur, v);
    return pc + 4;
}

// ---- 0x800A9B0C: friction vector out
extern "C" void fn_800A9B0C(DYN* dyn, MTH_tt_Vector3* out) { DYN_VEC_LOAD(out, dyn, 0x2ec, 0x2f4); }

// ---- 0x800A9B20: native, pushes the friction of the current DYN
// NONMATCHING: 87% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800A9B20(char* pc) {
    char* cur;
    MTH_tt_Vector3 tmp;
    DYN_TAKE_CUR(cur);
    fn_800A9B0C((DYN*)cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x800A9BF8: gravity vector out
void DYN_GravityGet_C(DYN* dyn, MTH_tt_Vector3* out) { DYN_VEC_LOAD(out, dyn, 0x2f8, 0x300); }

// ---- 0x800A9C0C: native, pushes the gravity of the current DYN
// NONMATCHING: 87% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800A9C0C(char* pc) {
    char* cur;
    MTH_tt_Vector3 tmp;
    DYN_TAKE_CUR(cur);
    DYN_GravityGet_C((DYN*)cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x800A9CE4: native, pushes the crossable flags word (+0x2C8) of the current DYN
// NONMATCHING: 86% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800A9CE4(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    fn_8007E434((long)DYN_U32(cur, 0x2c8));
    return pc + 4;
}

// ---- 0x800A9DB4: crossable flags: set bits a, clear bits b
// NONMATCHING: 96% handle-take register allocation and schedule (addis/lwz pair), logic verified
void DYN_CrossableSet_C(DYN* dyn, long a, long b) {
    DYN_U32(dyn, 0x2c8) = (DYN_U32(dyn, 0x2c8) | a) & ~b;
}

// ---- 0x800A9DCC: native, pops two longs (first pop = clear mask, second = set mask)
// NONMATCHING: 88% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800A9DCC(char* pc) {
    char* cur;
    long b, a;
    DYN_TAKE_CUR(cur);
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    DYN_U32(cur, 0x2c8) |= b;
    DYN_U32(cur, 0x2c8) &= ~a;
    return pc + 4;
}

// ---- 0x800A9EBC: native, pushes the float at +0x2C4 of the current DYN
// NONMATCHING: 86% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800A9EBC(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    fn_8007F298(DYN_FLT(cur, 0x2c4));
    return pc + 4;
}

// ---- 0x800A9F8C: native, pops a float into +0x2C4 of the current DYN
// NONMATCHING: 86% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800A9F8C(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    DYN_FLT(cur, 0x2c4) = fn_8007F238();
    return pc + 4;
}

// ---- 0x800AA05C: native, pushes the float at +0x2C0 of the current DYN
// NONMATCHING: 86% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800AA05C(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    fn_8007F298(DYN_FLT(cur, 0x2c0));
    return pc + 4;
}

// ---- 0x800AA12C: native, pops a float into +0x2C0 of the current DYN
// NONMATCHING: 86% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800AA12C(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    DYN_FLT(cur, 0x2c0) = fn_8007F238();
    return pc + 4;
}

// ---- 0x800AA1FC: native, pops a long into the u8 max push (+0x320) of the current DYN
// NONMATCHING: 87% handle-take register allocation and schedule (addis/lwz pair), logic verified
extern "C" char* fn_800AA1FC(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    DYN_U8(cur, 0x320) = (unsigned char)fn_8007E2C0();
    return pc + 4;
}
