// GRID script callbacks 0x80173A00-0x80174944 (packet D0504).
// Most of them first take the pending handle (state word at lbl_8054DDF0 + 0x2380C, pending handle at +0x23810;
// same sequence as ACT_TAKE_CUR in ACT_8008CE94.cpp without the destination), then pop/push VM values and
// return self + 4. Variants: plain (return), push 0, push -2, pop one, pop two. 0x80173EB8 and 0x80174144 have no take.
#include "LyN/lyn.h"

extern void* lbl_8054DDF0;                  // script-VM globals: state word +0x2380C, pending handle +0x23810
extern void* lbl_8054DD84;                  // universe (ViD singleton)
extern unsigned long lbl_8054DE20;          // pointer stack byte cursor (-4 per pop)
extern unsigned long lbl_8054DE24;          // pointer stack count

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long type, unsigned short index);   // ViD::po_ModifierGetByType in R4 (type r5, index r6)
extern "C" long fn_8007E2C0();              // pop long
extern "C" void fn_8007E434(long v);        // push long

#define GRID_TAKE_PENDING() {     char* s_ = (char*)lbl_8054DDF0 + 0x20000;     unsigned long v = *(unsigned long*)(s_ + 0x380c);     if (v & 1) {         if (v & 0x10000) {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1);         } else {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1);         }     }     *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); }

// ---- 0x80173A00: take pending handle, return self + 4
// NONMATCHING: 85% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80173A00(char* self) {
    GRID_TAKE_PENDING();
    return self + 4;
}

// ---- 0x80173AC4: take pending handle, return self + 4
// NONMATCHING: 85% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80173AC4(char* self) {
    GRID_TAKE_PENDING();
    return self + 4;
}

// ---- 0x80173B88: take pending handle, push long 0
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80173B88(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E434(0);
    return self + 4;
}

// ---- 0x80173C54: take pending handle, push long 0
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80173C54(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E434(0);
    return self + 4;
}

// ---- 0x80173D20: take pending handle, push long 0
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80173D20(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E434(0);
    return self + 4;
}

// ---- 0x80173DEC: take pending handle, push long 0
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80173DEC(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E434(0);
    return self + 4;
}

// ---- 0x80173EB8: pop long, push long 0 (no pending take)
extern "C" char* fn_80173EB8(char* self) {
    fn_8007E2C0();
    fn_8007E434(0);
    return self + 4;
}

// ---- 0x80173EF0: take pending handle, return self + 4
// NONMATCHING: 85% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80173EF0(char* self) {
    GRID_TAKE_PENDING();
    return self + 4;
}

// ---- 0x80173FB4: take pending handle, push long 0
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80173FB4(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E434(0);
    return self + 4;
}

// ---- 0x80174080: take pending handle, return self + 4
// NONMATCHING: 85% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80174080(char* self) {
    GRID_TAKE_PENDING();
    return self + 4;
}

// ---- 0x80174144: pops one entry of the pointer stack (cursor -4, count -1), returns self + 4
extern "C" char* fn_80174144(char* self) {
    unsigned long sp = lbl_8054DE20;
    unsigned long n = lbl_8054DE24;
    lbl_8054DE20 = sp - 4;
    lbl_8054DE24 = n - 1;
    return self + 4;
}

// ---- 0x80174164: take pending handle, pop long
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80174164(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x8017422C: take pending handle, pop long
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_8017422C(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x801742F4: take pending handle, return self + 4
// NONMATCHING: 85% register allocation and schedule of the inlined take sequence
extern "C" char* fn_801742F4(char* self) {
    GRID_TAKE_PENDING();
    return self + 4;
}

// ---- 0x801743B8: take pending handle, pop long
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_801743B8(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x80174480: take pending handle, push long 0
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80174480(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E434(0);
    return self + 4;
}

// ---- 0x8017454C: take pending handle, pop long twice
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_8017454C(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E2C0();
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x80174618: take pending handle, push long 0
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80174618(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E434(0);
    return self + 4;
}

// ---- 0x801746E4: take pending handle, push long 0
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_801746E4(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E434(0);
    return self + 4;
}

// ---- 0x801747B0: take pending handle, pop long
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_801747B0(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x80174878: take pending handle, push long -2
// NONMATCHING: 86% register allocation and schedule of the inlined take sequence
extern "C" char* fn_80174878(char* self) {
    GRID_TAKE_PENDING();
    fn_8007E434(-2);
    return self + 4;
}
