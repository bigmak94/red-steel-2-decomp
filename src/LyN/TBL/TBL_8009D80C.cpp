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
extern "C" void* fn_80076DE4(char* universe, char* pool, unsigned long index, unsigned short gen, char* vid);

// Pops the queue head into dst_. A handle word (bit 0 set) is resolved through fn_80076DE4 first:
// bit 16 selects the ViD pool (universe+0xC, +0x18), otherwise the pool at lbl_8054DDF0+0x23804 (+0x2C).
#define TBL_QUEUE_POP(dst_)                                                                              \
    do {                                                                                                 \
        unsigned long q_ = *(unsigned long*)(lbl_8054DDF0 + 0x2380c);                                    \
        if (q_ & 1) {                                                                                    \
            if (q_ & 0x10000) {                                                                          \
                char* u_ = lbl_8054DD84;                                                                 \
                char* vid_ = *(char**)(u_ + 0xc);                                                        \
                *(void**)(lbl_8054DDF0 + 0x2380c) = fn_80076DE4(u_, vid_ + 0x18, (q_ & 0xffff0000) >> 17, \
                                                              (unsigned short)((q_ & 0xffff) >> 1), vid_); \
            } else {                                                                                     \
                char* p_ = *(char**)(lbl_8054DDF0 + 0x23804) + 0x2c;                                     \
                *(void**)(lbl_8054DDF0 + 0x2380c) = ((void* (*)(char*, char*, unsigned long,             \
                    unsigned short))fn_80076DE4)(lbl_8054DD84, p_, (q_ & 0xffff0000) >> 17,              \
                    (unsigned short)((q_ & 0xffff) >> 1));                                               \
            }                                                                                            \
        }                                                                                                \
        dst_ = *(char**)(lbl_8054DDF0 + 0x2380c);                                                        \
        *(void**)(lbl_8054DDF0 + 0x2380c) = *(void**)(lbl_8054DDF0 + 0x23810);                           \
    } while (0)

// NONMATCHING: 81.5% TBO::b_GetAABox call: target passes only r3 (2nd arg is a leftover r4), pool base register
// ---- 0x8009D80C: pops an object, stores TBO::b_GetAABox(vm) at +0x60; returns self + 4
extern "C" char* fn_8009D80C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    *(long*)(obj + 0x60) = TBO::b_GetAABox((MTH_tt_Box*)(lbl_8054DDF0 + 0x20000), (unsigned long)(lbl_8054DDF0 + 0x20000));
    return self + 4;
}

// NONMATCHING: 81.5% TBO::b_GetAABox call: target passes only r3 (2nd arg is a leftover r4), pool base register
// ---- 0x8009D8DC: pops an object, stores TBO::b_GetAABox(vm) at +0x64; returns self + 4
extern "C" char* fn_8009D8DC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    *(long*)(obj + 0x64) = TBO::b_GetAABox((MTH_tt_Box*)(lbl_8054DDF0 + 0x20000), (unsigned long)(lbl_8054DDF0 + 0x20000));
    return self + 4;
}

// NONMATCHING: 81.5% TBO::b_GetAABox call: target passes only r3 (2nd arg is a leftover r4), pool base register
// ---- 0x8009D9AC: pops an object, stores TBO::b_GetAABox(vm) at +0x68; returns self + 4
extern "C" char* fn_8009D9AC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    *(long*)(obj + 0x68) = TBO::b_GetAABox((MTH_tt_Box*)(lbl_8054DDF0 + 0x20000), (unsigned long)(lbl_8054DDF0 + 0x20000));
    return self + 4;
}

// NONMATCHING: 81.5% TBO::b_GetAABox call: target passes only r3 (2nd arg is a leftover r4), pool base register
// ---- 0x8009DA7C: pops an object, stores TBO::b_GetAABox(vm) at +0x6C; returns self + 4
extern "C" char* fn_8009DA7C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    *(long*)(obj + 0x6c) = TBO::b_GetAABox((MTH_tt_Box*)(lbl_8054DDF0 + 0x20000), (unsigned long)(lbl_8054DDF0 + 0x20000));
    return self + 4;
}

// NONMATCHING: 83.1% handle-resolve block: pool base register (target re-derives lbl base in r4)
// ---- 0x8009DB4C: pops an object, stores the OBJ* popped from the VM at +0x48; returns self + 4
extern "C" char* fn_8009DB4C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    *(char**)(obj + 0x48) = fn_80090490(lbl_8054DDF0 + 0x20000);
    return self + 4;
}

// NONMATCHING: 83.1% handle-resolve block: pool base register (target re-derives lbl base in r4)
// ---- 0x8009DC1C: pops an object, stores the OBJ* popped from the VM at +0x4C; returns self + 4
extern "C" char* fn_8009DC1C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    *(char**)(obj + 0x4c) = fn_80090490(lbl_8054DDF0 + 0x20000);
    return self + 4;
}

// NONMATCHING: 83.1% handle-resolve block: pool base register (target re-derives lbl base in r4)
// ---- 0x8009DCEC: pops an object, stores the OBJ* popped from the VM at +0x50; returns self + 4
extern "C" char* fn_8009DCEC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    *(char**)(obj + 0x50) = fn_80090490(lbl_8054DDF0 + 0x20000);
    return self + 4;
}

// NONMATCHING: 83.1% handle-resolve block: pool base register (target re-derives lbl base in r4)
// ---- 0x8009DDBC: pops an object, stores the OBJ* popped from the VM at +0x54; returns self + 4
extern "C" char* fn_8009DDBC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    *(char**)(obj + 0x54) = fn_80090490(lbl_8054DDF0 + 0x20000);
    return self + 4;
}

// NONMATCHING: 83.1% handle-resolve block: pool base register (target re-derives lbl base in r4)
// ---- 0x8009DE8C: pops an object, stores the OBJ* popped from the VM at +0x58; returns self + 4
extern "C" char* fn_8009DE8C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    *(char**)(obj + 0x58) = fn_80090490(lbl_8054DDF0 + 0x20000);
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009DF5C: pops an object and pushes its long at +0x20; returns self + 4
extern "C" char* fn_8009DF5C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x20));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E02C: pops an object and pushes its long at +0x24; returns self + 4
extern "C" char* fn_8009E02C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x24));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E0FC: pops an object and pushes its long at +0x28; returns self + 4
extern "C" char* fn_8009E0FC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x28));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E1CC: pops an object and pushes its long at +0x2C; returns self + 4
extern "C" char* fn_8009E1CC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x2c));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E29C: pops an object and pushes its long at +0x30; returns self + 4
extern "C" char* fn_8009E29C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x30));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E36C: pops an object and pushes its float at +0x34; returns self + 4
extern "C" char* fn_8009E36C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007F298(*(float*)(obj + 0x34));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E43C: pops an object and pushes its float at +0x38; returns self + 4
extern "C" char* fn_8009E43C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007F298(*(float*)(obj + 0x38));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E50C: pops an object and pushes its float at +0x3C; returns self + 4
extern "C" char* fn_8009E50C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007F298(*(float*)(obj + 0x3c));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E5DC: pops an object and pushes its float at +0x40; returns self + 4
extern "C" char* fn_8009E5DC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007F298(*(float*)(obj + 0x40));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E6AC: pops an object and pushes its float at +0x44; returns self + 4
extern "C" char* fn_8009E6AC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007F298(*(float*)(obj + 0x44));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E77C: pops an object and pushes its long at +0x5C; returns self + 4
extern "C" char* fn_8009E77C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x5c));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E84C: pops an object and pushes its long at +0x60; returns self + 4
extern "C" char* fn_8009E84C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x60));
    return self + 4;
}

// NONMATCHING: 86.9% handle-resolve block: pool base register and argument setup order
// ---- 0x8009E91C: pops an object and pushes its long at +0x64; returns self + 4
extern "C" char* fn_8009E91C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x64));
    return self + 4;
}
