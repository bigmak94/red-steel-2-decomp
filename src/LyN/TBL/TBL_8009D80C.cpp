// TBL script natives: handle-queue pops that store a TBO box / OBJ pointer into the popped object, push one
// field (long or float) of the popped object, engine 0x8009D80C-0x8009E9EC (packet D0490).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy

struct MTH_tt_Box;
struct TBO { static long b_GetAABox(MTH_tt_Box* box, unsigned long n); };   // static member, mangled b_GetAABox__3TBOFP10MTH_tt_BoxUl

// Shared engine state (see the TBL files of packets D0367 / D0421 / D0461 for the same globals).
extern char* lbl_8054DD84;                  // universe (ViD singleton); +0xC = ViD pool root
extern char* lbl_8054DDF0;                  // TBL cache root: handle queue at +0x2380C, next head at +0x23810, pool at +0x23804

extern "C" void fn_8007E434(long v);                       // push long
extern "C" void fn_8007F298(float v);                      // push float
extern "C" char* fn_80090490(char* vm);                    // pop OBJ* from the VM stack
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);

// Pops the queue head into dst_ (same logic as TBL_TAKE_POP in TBL_8009BFC4.cpp). A handle word (bit 0 set) is
// resolved through fn_80076DE4 first: bit 16 selects the ViD pool (universe+0xC, +0x18), otherwise the pool at
// base+0x3804 (+0x2C). The queue head is then replaced by the next pointer at base+0x3810.
#define TBL_QUEUE_POP(dst_, b_)                                                                                    {                                                                                                                  char* s_ = (char*)lbl_8054DDF0 + 0x20000;                                                                      unsigned long v_ = *(unsigned long*)(s_ + 0x380c);                                                             if (v_ & 1) {                                                                                                      if (v_ & 0x10000) {                                                                                                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18,                     (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));                                        } else {                                                                                                           *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c,                     (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));                                        }                                                                                                          }                                                                                                              b_ = (char*)lbl_8054DDF0 + 0x20000;                                                                            dst_ = *(char**)(b_ + 0x380c);                                                                                 *(unsigned long*)(b_ + 0x380c) = *(unsigned long*)(b_ + 0x3810);                                           }

// Variant of TBL_QUEUE_POP for the TBO::b_GetAABox natives: the pool base s_ is recomputed after the resolve call and
// stays live in r4 up to the b_GetAABox call, whose second argument is that same base (the callee ignores both
// arguments and pops from the VM stack itself).
#define TBL_QUEUE_POP_S(dst_, b_, s_) { \
    unsigned long v_, r_; \
    s_ = (char*)lbl_8054DDF0 + 0x20000; \
    v_ = *(unsigned long*)(s_ + 0x380c); \
    if (v_ & 1) { \
        if (v_ & 0x10000) { \
            r_ = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1)); \
            s_ = (char*)lbl_8054DDF0 + 0x20000; \
            *(unsigned long*)(s_ + 0x380c) = r_; \
        } else { \
            r_ = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1)); \
            s_ = (char*)lbl_8054DDF0 + 0x20000; \
            *(unsigned long*)(s_ + 0x380c) = r_; \
        } \
    } \
    b_ = (char*)lbl_8054DDF0 + 0x20000; \
    dst_ = *(char**)(b_ + 0x380c); \
    *(unsigned long*)(b_ + 0x380c) = *(unsigned long*)(b_ + 0x3810); \
}

// ---- 0x8009D80C: pops an object, stores TBO::b_GetAABox(vm) at +0x60; returns self + 4
extern "C" char* fn_8009D80C(char* self) {
    char* obj;
    char* base;
    char* s_;
    TBL_QUEUE_POP_S(obj, base, s_);
    *(long*)(obj + 0x60) = TBO::b_GetAABox((MTH_tt_Box*)base, (unsigned long)s_);
    return self + 4;
}

// ---- 0x8009D8DC: pops an object, stores TBO::b_GetAABox(vm) at +0x64; returns self + 4
extern "C" char* fn_8009D8DC(char* self) {
    char* obj;
    char* base;
    char* s_;
    TBL_QUEUE_POP_S(obj, base, s_);
    *(long*)(obj + 0x64) = TBO::b_GetAABox((MTH_tt_Box*)base, (unsigned long)s_);
    return self + 4;
}

// ---- 0x8009D9AC: pops an object, stores TBO::b_GetAABox(vm) at +0x68; returns self + 4
extern "C" char* fn_8009D9AC(char* self) {
    char* obj;
    char* base;
    char* s_;
    TBL_QUEUE_POP_S(obj, base, s_);
    *(long*)(obj + 0x68) = TBO::b_GetAABox((MTH_tt_Box*)base, (unsigned long)s_);
    return self + 4;
}

// ---- 0x8009DA7C: pops an object, stores TBO::b_GetAABox(vm) at +0x6C; returns self + 4
extern "C" char* fn_8009DA7C(char* self) {
    char* obj;
    char* base;
    char* s_;
    TBL_QUEUE_POP_S(obj, base, s_);
    *(long*)(obj + 0x6c) = TBO::b_GetAABox((MTH_tt_Box*)base, (unsigned long)s_);
    return self + 4;
}

// ---- 0x8009DB4C: pops an object, stores the OBJ* popped from the VM at +0x48; returns self + 4
extern "C" char* fn_8009DB4C(char* self) {
    char* obj;
    char* base;
    TBL_QUEUE_POP(obj, base);
    *(char**)(obj + 0x48) = fn_80090490(base);
    return self + 4;
}

// ---- 0x8009DC1C: pops an object, stores the OBJ* popped from the VM at +0x4C; returns self + 4
extern "C" char* fn_8009DC1C(char* self) {
    char* obj;
    char* base;
    TBL_QUEUE_POP(obj, base);
    *(char**)(obj + 0x4c) = fn_80090490(base);
    return self + 4;
}

// ---- 0x8009DCEC: pops an object, stores the OBJ* popped from the VM at +0x50; returns self + 4
extern "C" char* fn_8009DCEC(char* self) {
    char* obj;
    char* base;
    TBL_QUEUE_POP(obj, base);
    *(char**)(obj + 0x50) = fn_80090490(base);
    return self + 4;
}

// ---- 0x8009DDBC: pops an object, stores the OBJ* popped from the VM at +0x54; returns self + 4
extern "C" char* fn_8009DDBC(char* self) {
    char* obj;
    char* base;
    TBL_QUEUE_POP(obj, base);
    *(char**)(obj + 0x54) = fn_80090490(base);
    return self + 4;
}

// ---- 0x8009DE8C: pops an object, stores the OBJ* popped from the VM at +0x58; returns self + 4
extern "C" char* fn_8009DE8C(char* self) {
    char* obj;
    char* base;
    TBL_QUEUE_POP(obj, base);
    *(char**)(obj + 0x58) = fn_80090490(base);
    return self + 4;
}

// ---- 0x8009DF5C: pops an object and pushes its long at +0x20; returns self + 4
extern "C" char* fn_8009DF5C(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007E434(*(long*)(obj + 0x20));
    return self + 4;
}

// ---- 0x8009E02C: pops an object and pushes its long at +0x24; returns self + 4
extern "C" char* fn_8009E02C(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007E434(*(long*)(obj + 0x24));
    return self + 4;
}

// ---- 0x8009E0FC: pops an object and pushes its long at +0x28; returns self + 4
extern "C" char* fn_8009E0FC(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007E434(*(long*)(obj + 0x28));
    return self + 4;
}

// ---- 0x8009E1CC: pops an object and pushes its long at +0x2C; returns self + 4
extern "C" char* fn_8009E1CC(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007E434(*(long*)(obj + 0x2c));
    return self + 4;
}

// ---- 0x8009E29C: pops an object and pushes its long at +0x30; returns self + 4
extern "C" char* fn_8009E29C(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007E434(*(long*)(obj + 0x30));
    return self + 4;
}

// ---- 0x8009E36C: pops an object and pushes its float at +0x34; returns self + 4
extern "C" char* fn_8009E36C(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007F298(*(float*)(obj + 0x34));
    return self + 4;
}

// ---- 0x8009E43C: pops an object and pushes its float at +0x38; returns self + 4
extern "C" char* fn_8009E43C(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007F298(*(float*)(obj + 0x38));
    return self + 4;
}

// ---- 0x8009E50C: pops an object and pushes its float at +0x3C; returns self + 4
extern "C" char* fn_8009E50C(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007F298(*(float*)(obj + 0x3c));
    return self + 4;
}

// ---- 0x8009E5DC: pops an object and pushes its float at +0x40; returns self + 4
extern "C" char* fn_8009E5DC(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007F298(*(float*)(obj + 0x40));
    return self + 4;
}

// ---- 0x8009E6AC: pops an object and pushes its float at +0x44; returns self + 4
extern "C" char* fn_8009E6AC(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007F298(*(float*)(obj + 0x44));
    return self + 4;
}

// ---- 0x8009E77C: pops an object and pushes its long at +0x5C; returns self + 4
extern "C" char* fn_8009E77C(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007E434(*(long*)(obj + 0x5c));
    return self + 4;
}

// ---- 0x8009E84C: pops an object and pushes its long at +0x60; returns self + 4
extern "C" char* fn_8009E84C(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007E434(*(long*)(obj + 0x60));
    return self + 4;
}

// ---- 0x8009E91C: pops an object and pushes its long at +0x64; returns self + 4
extern "C" char* fn_8009E91C(char* self) {
    char* base;
    char* obj;
    TBL_QUEUE_POP(obj, base);
    fn_8007E434(*(long*)(obj + 0x64));
    return self + 4;
}
