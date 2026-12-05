// ZDE (zone) script natives and position/size/flag accessors, engine 0x8010DC40-0x8010E9B4 (packet D0502).
// Layouts (raw offsets, from the asm): see ZDE_8010C9D4.cpp (+0x25 shape mode, +0x26 flags u8, +0x28 flags u32,
// +0x34 center, +0x40 lo / radius, +0x4C hi).
// Script-VM handle globals as in ZDE_8010E9B4.cpp (lbl_8054DDF0 + 0x2380C current / 0x23810 pending / 0x23804 pool).
// Virtual slots used here: 0x1C = index 7 (long result), 0x70 = index 28 (void). Only the call sites matter.
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy, MDF

#define ZU8(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define ZU32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define ZF32(p, o) (*(float*)((char*)(p) + (o)))

struct ZDE;
// Dummy vtable view of ZDE: only the slots called from this file are named (never defined or constructed).
// Slot n is at vtable offset 8 + 4*n (two header words), so 0x1C = s5 and 0x70 = s26.
struct ZDE_VT_ {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4();
    virtual long s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26();
};

extern void* lbl_8054DD84;                  // universe (ViD singleton)
extern void* lbl_8054DDF0;                  // script-VM globals (see header)
extern char* lbl_8054DE18;                  // float stack base
extern unsigned long lbl_8054DE20;          // float stack offset (bytes)
extern unsigned long lbl_8054DE24;          // stack entry count
extern char** lbl_8054DE1C;                 // stack of pointers into the float stack

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();              // pop long
extern "C" MTH_tt_Vector3* fn_8007E678();   // pop vector
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);   // push vector

extern "C" void fn_8010CBFC(ZDE* self, const MTH_tt_Vector3* v);
extern "C" void fn_8010CC58(ZDE* self, MTH_tt_Vector3* out);
extern "C" void fn_8010CCB4(ZDE* self, MTH_tt_Vector3* v);
extern "C" void fn_8010CD68(ZDE* self, const MTH_tt_Vector3* v);
extern "C" float fn_8010CDE8(ZDE* self);
extern "C" void fn_8010CE50(ZDE* self, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_8010CE98(ZDE* self, MTH_tt_Vector3* out);
extern "C" void fn_8010CEDC(ZDE* self, MTH_tt_Vector3* out);
extern "C" void fn_8010C9D4(ZDE* self);
extern "C" long fn_8010B580(void* zde, void* ref, long flag);

// Takes the current handle: resolved when bit 0 is set (bit 16 selects the universe pool, otherwise the pool at
// +0x23804); the pending handle at +0x23810 then becomes current.
#define ZDE_TAKE_CUR(dst) { \
    unsigned long v = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c); \
    if (v & 1) { \
        if (v & 0x10000) { \
            unsigned short g = (v & 0xFFFF) >> 1; unsigned long ix = (v & 0xFFFF0000) >> 17; \
            char* pool = *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18; \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, pool, ix, g); \
        } else { \
            unsigned short g = (v & 0xFFFF) >> 1; unsigned long ix = (v & 0xFFFF0000) >> 17; \
            char* pool = *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c; \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, pool, ix, g); \
        } \
    } \
    dst = (ZDE*)*(char**)((char*)lbl_8054DDF0 + 0x2380c); \
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); \
}

// ---- 0x8010DC40: native, pushes the long result of the virtual slot 0x1C of the taken zone
// NONMATCHING: 87% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010DC40(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    fn_8007E434(((ZDE_VT_*)cur)->s5());
    return pc + 4;
}

// ---- 0x8010DD1C: ZDE_LocalPosSet_C(ZDE*, MTH_tt_Vector3*): sets the center, virtual 0x70, recompute
void ZDE_LocalPosSet_C(ZDE* self, MTH_tt_Vector3* v) {
    fn_8010CBFC(self, v);
    ((ZDE_VT_*)self)->s26();
    fn_8010C9D4(self);
}

// ---- 0x8010DD64: native, pops a vector and sets the local position of the taken zone
// NONMATCHING: 88% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010DD64(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    MTH_tt_Vector3* v = fn_8007E678();
    ZDE_LocalPosSet_C(cur, v);
    return pc + 4;
}

// ---- 0x8010DE58: ZDE_LocalPosGet_C(ZDE*, MTH_tt_Vector3*): tail call of the center getter
void ZDE_LocalPosGet_C(ZDE* self, MTH_tt_Vector3* out) {
    fn_8010CC58(self, out);
}

// ---- 0x8010DE5C: native, pushes the local position of the taken zone as a vector
// NONMATCHING: 87% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010DE5C(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    MTH_tt_Vector3 tmp;
    ZDE_LocalPosGet_C(cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x8010DF34: native, pushes the world-space center of the taken zone (recomputed through virtual 0x70)
// NONMATCHING: 89% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010DF34(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    MTH_tt_Vector3 tmp;
    fn_8010CCB4(cur, &tmp);
    ((ZDE_VT_*)cur)->s26();
    fn_8010C9D4(cur);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x8010E02C: ZDE_SizeSet_C(ZDE*, MTH_tt_Vector3*): sets the box or sphere size, virtual 0x70, recompute
void ZDE_SizeSet_C(ZDE* self, MTH_tt_Vector3* v) {
    fn_8010CD68(self, v);
    ((ZDE_VT_*)self)->s26();
    fn_8010C9D4(self);
}

// ---- 0x8010E074: native, pops a vector and sets the size of the taken zone
// NONMATCHING: 88% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010E074(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    MTH_tt_Vector3* v = fn_8007E678();
    ZDE_SizeSet_C(cur, v);
    return pc + 4;
}

// ---- 0x8010E168: ZDE_SizeGet_C(ZDE*): tail call of the size getter
float ZDE_SizeGet_C(ZDE* self) {
    return fn_8010CDE8(self);
}

// ---- 0x8010E16C: native, pushes the size (float) of the taken zone
// NONMATCHING: 85% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010E16C(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    float f = ZDE_SizeGet_C(cur);
    *(float*)(lbl_8054DE18 + lbl_8054DE20) = f;
    unsigned long n = lbl_8054DE24;
    lbl_8054DE1C[n] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 = lbl_8054DE20 + 4;
    return pc + 4;
}

// ---- 0x8010E274: native, pops two longs and updates the u8 flags at +0x26 (clear mask first pop, set mask second)
// NONMATCHING: 89% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010E274(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    ZU8(cur, 0x26) |= (unsigned char)b;
    ZU8(cur, 0x26) &= (unsigned char)~a;
    return pc + 4;
}

// ---- 0x8010E36C: native, pushes the u8 flags at +0x26 of the taken zone
// NONMATCHING: 86% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010E36C(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    fn_8007E434(ZU8(cur, 0x26));
    return pc + 4;
}

// ---- 0x8010E43C: native, pops two longs and updates the u32 flags at +0x28 (clear mask first pop, set mask second)
// NONMATCHING: 88% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010E43C(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    ZU32(cur, 0x28) = ZU32(cur, 0x28) | b;
    ZU32(cur, 0x28) = ZU32(cur, 0x28) & ~a;
    return pc + 4;
}

// ---- 0x8010E52C: native, pushes the u32 flags at +0x28 of the taken zone
// NONMATCHING: 86% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010E52C(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    fn_8007E434(ZU32(cur, 0x28));
    return pc + 4;
}

// ---- 0x8010E5FC: ZDE_TypeGet_C(ZDE*): the shape mode byte at +0x25
unsigned char ZDE_TypeGet_C(ZDE* self) {
    return ZU8(self, 0x25);
}

// ---- 0x8010E604: native, pushes the shape mode of the taken zone
// NONMATCHING: 86% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010E604(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    fn_8007E434(ZDE_TypeGet_C(cur));
    return pc + 4;
}

// ---- 0x8010E6D4: ZDE_SetMinMax_C(ZDE*, MTH_tt_Vector3*, MTH_tt_Vector3*): sets lo/hi (or radius), recompute
void ZDE_SetMinMax_C(ZDE* self, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    fn_8010CE50(self, a, b);
    fn_8010C9D4(self);
}

// ---- 0x8010E708: native, pops two vectors (first pop is b, second is a) and sets min/max of the taken zone
// NONMATCHING: 88% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010E708(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* a = fn_8007E678();
    ZDE_SetMinMax_C(cur, a, b);
    return pc + 4;
}

// ---- 0x8010E7F4: ZDE_GetMin_C(ZDE*, MTH_tt_Vector3*): tail call of the min getter
void ZDE_GetMin_C(ZDE* self, MTH_tt_Vector3* out) {
    fn_8010CE98(self, out);
}

// ---- 0x8010E7F8: native, pushes the min of the taken zone as a vector
// NONMATCHING: 87% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010E7F8(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    MTH_tt_Vector3 tmp;
    ZDE_GetMin_C(cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x8010E8D0: ZDE_GetMax_C(ZDE*, MTH_tt_Vector3*): tail call of the max getter
void ZDE_GetMax_C(ZDE* self, MTH_tt_Vector3* out) {
    fn_8010CEDC(self, out);
}

// ---- 0x8010E8D4: native, pushes the max of the taken zone as a vector
// NONMATCHING: 87% take-current macro register allocation (base reg, pool temp), logic verified
extern "C" char* fn_8010E8D4(char* pc) {
    ZDE* cur;
    ZDE_TAKE_CUR(cur);
    MTH_tt_Vector3 tmp;
    ZDE_GetMax_C(cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x8010E9AC: ZDE_ZdeZdeOverlap_C(ZDE*, MDF*): tail call of the overlap test with flag 0
long ZDE_ZdeZdeOverlap_C(ZDE* self, MDF* mdf) {
    return fn_8010B580(self, mdf, 0);
}
