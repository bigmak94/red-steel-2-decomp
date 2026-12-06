// EVE script natives and the VIS geometry-edit natives, 0x801985FC-0x8019954C (packet D0506).
// Each native resolves the pending request in the state word at lbl_8054DDF0+0x2380C, dequeues the next one
// (+0x23810 -> +0x2380C), pops/pushes its arguments and returns pc + 4 (script native convention).
// The VIS_Geo* _C functions are the empty stubs of the geometry editor (EditStart/EditStop/CleanAll are blr,
// VertexAdd/UVAdd return 0).
#include "LyN/lyn.h"

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))

extern char* lbl_8054DDF0;                  // script-VM globals (pending request state at +0x2380C)
extern char* lbl_8054DD84;                  // ViD singleton (universe)
extern long lbl_8054DE20;                   // pointer stack: byte counter
extern long lbl_8054DE24;                   // pointer stack: entry count

// VM stack helpers
extern "C" long fn_8007E2C0();              // pop long
extern "C" void* fn_8007E2EC();             // pop pointer (pointer stack)
extern "C" MTH_tt_Vector3* fn_8007E678();   // pop vector pointer
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);   // push vector

extern "C" void* fn_80076DE4(char*, char*, unsigned long, unsigned short);

// Resolve the pending request packed in the state word, then dequeue it (statement block, inlined in every native).
#define EVE_RESOLVE_DEQUEUE() {                                                                  char* s_ = lbl_8054DDF0 + 0x20000;                                                      unsigned long v_ = U32(s_, 0x380C);                                                     if (v_ & 1) {                                                                               if (v_ & 0x10000) {                                                                         U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(lbl_8054DD84,                       PTR(lbl_8054DD84, 0xc) + 0x18, (v_ & 0xFFFF0000) >> 17,                                 (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                    } else {                                                                                    unsigned long cnt_ = (v_ & 0xFFFF0000) >> 17;                                           unsigned short h_ = (unsigned short)(((unsigned long)(unsigned short)v_) >> 1);                 char* p_ = PTR(s_, 0x3804) + 0x2c;                                                      U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(lbl_8054DD84, p_, cnt_, h_);             }                                                                                   }                                                                                       U32(lbl_8054DDF0, 0x2380C) = U32(lbl_8054DDF0, 0x23810);                            }

// NONMATCHING: 86.0% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_801985FC(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E434(0);
    return pc + 4;
}

// NONMATCHING: 86.2% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_801986C8(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E2C0();
    MTH_tt_Vector3 v;
    fn_8007F080(&v);
    return pc + 4;
}

// NONMATCHING: 86.0% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80198798(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E434(0);
    return pc + 4;
}

// NONMATCHING: 86.2% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80198864(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

// NONMATCHING: 86.2% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80198934(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

// NONMATCHING: 86.8% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80198A04(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E2EC();
    fn_8007E2EC();
    fn_8007E2EC();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 86.8% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80198ADC(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E2EC();
    fn_8007E2EC();
    fn_8007E2EC();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

struct VIS;

void VIS_GeoEditStart_C(VIS* vis) {
}

// NONMATCHING: 85.4% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80198BB8(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    return pc + 4;
}

void VIS_GeoEditStop_C(VIS* vis) {
}

// NONMATCHING: 85.4% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80198C80(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    return pc + 4;
}

// NONMATCHING: 85.4% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80198D44(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    return pc + 4;
}

// NONMATCHING: 85.4% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80198E08(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    return pc + 4;
}

// NONMATCHING: 85.4% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80198ECC(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    return pc + 4;
}

void VIS_GeoCleanAll_C(VIS* vis) {
}

// NONMATCHING: 85.4% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80198F94(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    return pc + 4;
}

long VIS_GeoVertexAdd_C(VIS* vis, MTH_tt_Vector3* p) {
    return 0;
}

// NONMATCHING: 86.2% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80199060(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E678();
    fn_8007E434(0);
    return pc + 4;
}

// NONMATCHING: 86.0% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80199130(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E678();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 85.7% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_801991FC(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 85.4% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_801992C4(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    return pc + 4;
}

// NONMATCHING: 85.7% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80199388(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 87.0% resolve block: state pointer in r3 not r4 and argument load order in both branches (same residual in all 20 natives); logic and calls verified
extern "C" char* fn_80199450(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    lbl_8054DE20 -= 4;
    lbl_8054DE24 -= 1;
    return pc + 4;
}

long VIS_GeoUVAdd_C(VIS* vis, MTH_tt_Vector3* uv) {
    return 0;
}
