// ACT script natives and item/block accessors 0x8008BFA8-0x8008CE94 (packet D0487).
// Layouts (raw offsets, from the asm):
//   ACT: +0x18 pointer (its +0x2C = TOOarray for the ViD modifier lookup), +0xC u16, +0x20 table of blocks,
//        +0x30 slot pointer array (slot i at +0x30 + 4*i), +0xE0 / +0xE1 bytes written by fn_8008C580.
//   block (tbl[i]): +0x140 u8 item count; records of stride 0x14 at +0x14*j: pointer at +0x0, u16 at +0xA, float at +0x10.
//   slot: +0x40 owner ACT*, +0x48 u16 current item (0xFFFF = none), +0x4A u8.
//   owner: +0x140 u8 frame count, +0x142 u8 bit 0x4 selects kind 5 in ACT_CurSet_C.
// Pending-request resolve and dequeue: see ACT_8008AFC4.cpp / ACT_8008CE94.cpp (ACT_TAKE_CUR).
#include "LyN/lyn.h"

#define U8AT(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define U16AT(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(char**)((char*)(p) + (o)))
#define FLTAT(p, o) (*(float*)((char*)(p) + (o)))

extern char* lbl_8054DDF0;                  // script-VM globals: pending state at +0x2380C, pending handle +0x23810
extern void* lbl_8054DD84;                  // universe (ViD singleton)
extern float lbl_8054F060;                  // 0.0f

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();              // pop long
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_8007F298(float v);       // push float
extern "C" long fn_800865D8(ACT* a, long idx);
extern "C" void fn_80083A44(ACT* a, unsigned long kind, unsigned long x, unsigned long y);
extern "C" void fn_8017C7BC(void* m, unsigned short a, unsigned short x, long y);
extern "C" void* po_ModifierGetByType__3ViDFP8TOOarrayUsUl(void* vid, void* arr, unsigned short type, unsigned long n);
extern "C" float fn_80087278(char* p, float f);
extern "C" float fn_800872F0(char* p, float f);
extern "C" unsigned long fn_80196D7C(char* p, long n);
extern "C" long fn_8008C664(ACT* a, long i, long j);
extern "C" float fn_8008C950(ACT* a, long i, long j);
extern "C" long fn_8008CA54(ACT* a, long i, long j);

// Takes the current ACT: resolves the pending request in the state word (+0x2380C), then dequeues it.
#define ACT_TAKE_CUR(dst) {     unsigned long v_ = U32AT(lbl_8054DDF0, 0x2380c);     if (v_ & 1) {         if (v_ & 0x10000) {             U32AT(lbl_8054DDF0, 0x2380c) = (unsigned long)fn_80076DE4(lbl_8054DD84, PTRAT(lbl_8054DD84, 0xc) + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));         } else {             U32AT(lbl_8054DDF0, 0x2380c) = (unsigned long)fn_80076DE4(lbl_8054DD84, PTRAT(lbl_8054DDF0, 0x23804) + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));         }     }     dst = (char*)U32AT(lbl_8054DDF0, 0x2380c);     U32AT(lbl_8054DDF0, 0x2380c) = U32AT(lbl_8054DDF0, 0x23810); }

// ---- 0x8008BFA8: slot idx (0..4) of ACT a; frames left (owner +0x140 - 1) while fn_800865D8 holds, else slot +0x4A; 0xFF if idx >= 5
extern "C" unsigned char fn_8008BFA8(ACT* a, long idx) {
    if ((unsigned long)idx >= 5) return 0xFF;
    char* slot = *(char**)((char*)a + 0x30 + idx * 4);
    if (fn_800865D8(a, idx)) {
        return (unsigned char)(U8AT(PTRAT(slot, 0x40), 0x140) - 1);
    }
    return U8AT(slot, 0x4A);
}

// ---- 0x8008C00C: native, pops slot index and pushes fn_8008BFA8(current ACT, index) (-1 for 0xFF)
// NONMATCHING: 88.1% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008C00C(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long idx = fn_8007E2C0();
    unsigned char v = fn_8008BFA8((ACT*)cur, idx);
    fn_8007E434(v == 0xFF ? -1 : (long)v);
    return pc + 4;
}

// ---- 0x8008C0FC: sets the current item of ACT a to y for slot/index x (kind 5 when owner +0x142 bit 2 is set)
// NONMATCHING: 89.1% range-check branch layout (extra b) and clrlwi placement differ
void ACT_CurSet_C(ACT* a, long x, long y) {
    if (!a) return;
    char** tbl = (char**)PTRAT(a, 0x20);
    if (!tbl) return;
    if ((unsigned long)x > 0x1ff) return;
    char* rec = tbl[x];
    if (U8AT(rec, 0x142) & 4) fn_80083A44(a, 5, (unsigned short)x, y);
    else fn_80083A44(a, 0, (unsigned short)x, y);
    void* m = po_ModifierGetByType__3ViDFP8TOOarrayUsUl(lbl_8054DD84, PTRAT(a, 0x18) + 0x2c, 0x2d, 0);
    if (m) fn_8017C7BC(m, U16AT(a, 0xc), (unsigned short)x, y);
}

// ---- 0x8008C1B8: native, pops y then x and calls ACT_CurSet_C(current ACT, x, y)
// NONMATCHING: 87.5% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008C1B8(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long y = fn_8007E2C0();
    long x = fn_8007E2C0();
    ACT_CurSet_C((ACT*)cur, x, y);
    return pc + 4;
}

// ---- 0x8008C29C: u16 current item of slot 0, -1 when none
long ACT_CurGet_C(ACT* a) {
    unsigned short v = U16AT(PTRAT(a, 0x30), 0x48);
    if (v == 0xFFFF) return -1;
    return v;
}

// ---- 0x8008C2B8: native, pushes ACT_CurGet_C(current ACT)
// NONMATCHING: 86.2% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008C2B8(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E434(ACT_CurGet_C((ACT*)cur));
    return pc + 4;
}

// ---- 0x8008C388: current item of slot 0 of ACT a (-1 for 0xFF)
long ACT_ItemCurGet_C(ACT* a) {
    unsigned char v = fn_8008BFA8(a, 0);
    if (v == 0xFF) return -1;
    return v;
}

// ---- 0x8008C3C0: native, pushes ACT_ItemCurGet_C(current ACT)
// NONMATCHING: 87.7% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008C3C0(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    unsigned char v = fn_8008BFA8((ACT*)cur, 0);
    fn_8007E434(v == 0xFF ? -1 : (long)v);
    return pc + 4;
}

// ---- 0x8008C4A8: native, pushes (block table of current ACT != 0)
// NONMATCHING: 86.8% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008C4A8(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E434(PTRAT(cur, 0x20) != 0);
    return pc + 4;
}

// ---- 0x8008C580: native, pops two values and stores them as bytes at current ACT +0xE0 (second pop) and +0xE1 (first pop)
// NONMATCHING: 87.5% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008C580(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long first = fn_8007E2C0();
    long second = fn_8007E2C0();
    U8AT(cur, 0xe0) = (unsigned char)second;
    U8AT(cur, 0xe1) = (unsigned char)first;
    return pc + 4;
}

// ---- 0x8008C680: native, pops j then i and pushes fn_8008C664(current ACT, i, j)
// NONMATCHING: 87.7% pending-request prologue register allocation differs (addis target reg)
extern "C" char* fn_8008C680(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long j = fn_8007E2C0();
    long i = fn_8007E2C0();
    fn_8007E434(fn_8008C664((ACT*)cur, i, j));
    return pc + 4;
}

// ---- 0x8008C768: (u16 at +0xA of record j of block i) & mask
extern "C" long fn_8008C768(ACT* a, long i, long j, long mask) {
    char* blk = ((char**)PTRAT(a, 0x20))[i];
    unsigned short v = U16AT(blk + 0x14 * j, 0xa);
    return v & mask;
}

// ---- 0x8008C788: native, pops k, j, i and pushes fn_8008C768(current ACT, i, j, k)
// NONMATCHING: 88.3% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008C788(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long k = fn_8007E2C0();
    long j = fn_8007E2C0();
    long i = fn_8007E2C0();
    fn_8007E434(fn_8008C768((ACT*)cur, i, j, k));
    return pc + 4;
}

// ---- 0x8008C87C: native, pops two values and pushes 0
// NONMATCHING: 86.5% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008C87C(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

// ---- 0x8008C96C: native, pops j then i and pushes the float fn_8008C950(current ACT, i, j)
// NONMATCHING: 87.7% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008C96C(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long j = fn_8007E2C0();
    long i = fn_8007E2C0();
    fn_8007F298(fn_8008C950((ACT*)cur, i, j));
    return pc + 4;
}

// ---- 0x8008CA54 / 0x8008C950 are small leaf callees of the natives above, defined after them so they stay out of line.

// ---- 0x8008CAA0: native, pops j then i and pushes fn_8008CA54(current ACT, i, j)
// NONMATCHING: 87.7% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008CAA0(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long j = fn_8007E2C0();
    long i = fn_8007E2C0();
    fn_8007E434(fn_8008CA54((ACT*)cur, i, j));
    return pc + 4;
}

// ---- 0x8008C950: float at +0x10 of record j of block i
extern "C" float fn_8008C950(ACT* a, long i, long j) {
    char* blk = ((char**)PTRAT(a, 0x20))[i];
    return FLTAT(blk + 0x14 * j, 0x10);
}

// ---- 0x8008C664: u16 at +0xA of record j of block i
extern "C" long fn_8008C664(ACT* a, long i, long j) {
    char* blk = ((char**)PTRAT(a, 0x20))[i];
    return U16AT(blk + 0x14 * j, 0xa);
}

// ---- 0x8008CA54: pointer at record j of block i; if set, (u16) fn_80196D7C(pointer, 0), else 0
extern "C" long fn_8008CA54(ACT* a, long i, long j) {
    char* blk = ((char**)PTRAT(a, 0x20))[i];
    char* p = *(char**)(blk + 0x14 * j);
    if (p) return (unsigned short)fn_80196D7C(p, 0);
    return 0;
}

// ---- 0x8008CB88: number of items (block +0x140) of block i
unsigned long ACT_ActionItemsNbGet_C(ACT* a, long i) {
    return *(unsigned char*)(((char**)PTRAT(a, 0x20))[i] + 0x140);
}

// ---- 0x8008CB9C: native, pops i and pushes ACT_ActionItemsNbGet_C(current ACT, i)
// NONMATCHING: 87.2% pending-request prologue register allocation differs (addis target reg)
extern "C" char* fn_8008CB9C(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long i = fn_8007E2C0();
    fn_8007E434(ACT_ActionItemsNbGet_C((ACT*)cur, i));
    return pc + 4;
}

// ---- 0x8008CC7C: duration of item j of block i (j == -1: block duration via fn_80087278); 0.0 when the record is null
// NONMATCHING: 92.3% one extra blr and branch layout after the tail calls
float ACT_ActionDurationGet_C(ACT* a, long i, long j) {
    float z = lbl_8054F060;
    char* blk = ((char**)PTRAT(a, 0x20))[i];
    if (j != -1) {
        char* p = blk + 0x14 * j;
        if (!p) return z;
        return fn_800872F0(p, z);
    }
    return fn_80087278(blk, z);
}

// ---- 0x8008CCB0: native, pops j then i and pushes the float ACT_ActionDurationGet_C(current ACT, i, j)
// NONMATCHING: 87.7% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008CCB0(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long j = fn_8007E2C0();
    long i = fn_8007E2C0();
    fn_8007F298(ACT_ActionDurationGet_C((ACT*)cur, i, j));
    return pc + 4;
}

// ---- 0x8008CD98: block i exists (non-null)
long ACT_ActionExists_C(ACT* a, long i) {
    return ((char**)PTRAT(a, 0x20))[i] != 0;
}

// ---- 0x8008CDB0: native, pops i and pushes ACT_ActionExists_C(current ACT, i)
// NONMATCHING: 87.5% pending-request prologue register allocation differs (addis target reg, arg temp order)
extern "C" char* fn_8008CDB0(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long i = fn_8007E2C0();
    fn_8007E434(ACT_ActionExists_C((ACT*)cur, i));
    return pc + 4;
}
