// PAR script natives and element queries at 0x800CA028-0x800CA4A0 (packet D0454).
// Natives resolve the pending PAR handle in lbl_8054DDF0 (+0x2380C / +0x23810, same queue as ACT_8008AFC4), then
// call the query/setter on it. Pointer stack: lbl_8054DE1C (count lbl_8054DE24, byte cursor lbl_8054DE20).
// PAR layout: +0x20 element count, +0x24 element table (void**), +0x5C MTH_tt_Vector3, +0x18 owner (OBJ*).
// Element (PAR_subsystem) fields: +0x224 word (read by fn_800CA028), +0x1DC long (summed by fn_800CA244),
// +0x414 long (written by fn_800CA12C).
#include "LyN/lyn.h"

class PAR {
public:
    void* vt;                           // +0x00
    char p04[0x14];
    void* owner;                        // +0x18
    char p1C[4];
    unsigned long count;                // +0x20
    void** table;                       // +0x24
    char p28[0x34];
    MTH_tt_Vector3 v5C;                 // +0x5C
};

extern char* lbl_8054DDF0;              // script-VM globals (handle at +0x2380C / +0x23810, pool at +0x23804)
extern char* lbl_8054DD84;              // universe (ViD singleton)
extern void** lbl_8054DE1C;             // pointer stack base
extern long lbl_8054DE20;               // pointer stack byte cursor
extern long lbl_8054DE24;               // pointer stack count

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" void fn_8007E434(long v);    // push long
extern "C" void fn_801109FC(unsigned char* ent, long a, long b);

// Resolve the pending request and dequeue the current PAR (macro: inlined as a statement block in every native).
// The globals are re-read after each call, as in the original.
#define PAR_CUR_POP(cur)                                                                    \
    {                                                                                       \
        char* s_ = lbl_8054DDF0;                                                  \
        unsigned long h_ = *(unsigned long*)(s_ + 0x2380C);                                  \
        if (h_ & 1) {                                                                       \
            if (h_ & 0x10000) {                                                             \
                *(void**)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84,               \
                    *(char**)(lbl_8054DD84 + 0xC) + 0x18, (h_ & 0xFFFF0000) >> 17,          \
                    (unsigned short)((h_ & 0xFFFF) >> 1));                                  \
            } else {                                                                        \
                *(void**)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84,               \
                    *(char**)(s_ + 0x23804) + 0x2c, (h_ & 0xFFFF0000) >> 17,                 \
                    (unsigned short)((h_ & 0xFFFF) >> 1));                                  \
            }                                                                               \
        }                                                                                   \
        (cur) = *(void**)(lbl_8054DDF0 + 0x2380C);                                          \
        *(void**)(lbl_8054DDF0 + 0x2380C) = *(void**)(lbl_8054DDF0 + 0x23810);             \
    }

// ---- 0x800CA028: first element's word at +0x224 (0 if no element)
extern "C" long fn_800CA028(PAR* self) {
    if (self->count == 0) {
        return 0;
    }
    void* e = self->table[0];
    if (e != 0) {
        return *(long*)((char*)e + 0x224);
    }
    return 0;
}

// NONMATCHING: 86.2% native handle-resolve block: register allocation and arg evaluation order differ; logic verified
// ---- 0x800CA05C: native, pushes fn_800CA028 of the current PAR
extern "C" char* fn_800CA05C(char* pc) {
    void* cur;
    PAR_CUR_POP(cur);
    long v = fn_800CA028((PAR*)cur);
    fn_8007E434(v);
    return pc + 4;
}

// ---- 0x800CA12C: store v at +0x414 of the first element
extern "C" void fn_800CA12C(PAR* self, long v) {
    if (self->count == 0) {
        return;
    }
    void* e = self->table[0];
    if (e == 0) {
        return;
    }
    *(long*)((char*)e + 0x414) = v;
}

// NONMATCHING: 88.3% native handle-resolve block: register allocation and arg evaluation order differ; logic verified
// ---- 0x800CA150: native, pops a long from the pointer stack and stores it via fn_800CA12C
extern "C" char* fn_800CA150(char* pc) {
    void* cur;
    PAR_CUR_POP(cur);
    long top = lbl_8054DE20;
    long cnt = lbl_8054DE24;
    lbl_8054DE20 = top - 4;
    long idx = cnt - 1;
    void** stk = lbl_8054DE1C;
    lbl_8054DE24 = idx;
    long v = *(long*)stk[idx];
    fn_800CA12C((PAR*)cur, v);
    return pc + 4;
}

// ---- 0x800CA244: sum of the +0x1DC longs of all elements (0 when the first element is missing)
extern "C" long fn_800CA244(PAR* self) {
    if (self->count == 0) {
        return 0;
    }
    void** t = self->table;
    if (t[0] == 0) {
        return 0;
    }
    long sum = 0;
    for (unsigned long i = 0; i < self->count; i++) {
        sum += *(long*)((char*)t[i] + 0x1DC);
    }
    return sum;
}

// NONMATCHING: 86.2% native handle-resolve block: register allocation and arg evaluation order differ; logic verified
// ---- 0x800CA29C: native, pushes fn_800CA244 of the current PAR
extern "C" char* fn_800CA29C(char* pc) {
    void* cur;
    PAR_CUR_POP(cur);
    long v = fn_800CA244((PAR*)cur);
    fn_8007E434(v);
    return pc + 4;
}

// ---- 0x800CA36C: copy the owner's matrix translation (+0x80 xyz) into the PAR vector (+0x5C)
extern "C" void fn_800CA36C(PAR* self) {
    char* owner = (char*)self->owner;
    if (*(unsigned long*)(owner + 0x18) & 0x08000000) {
        fn_801109FC((unsigned char*)owner, 1, 1);
    }
    char* m = *(char**)owner;
    MTH_M_VecCopy(&self->v5C, (MTH_tt_Vector3*)(m + 0x80));
}

// NONMATCHING: 86.0% native handle-resolve block: register allocation and arg evaluation order differ; logic verified
// ---- 0x800CA3D4: native, runs fn_800CA36C on the current PAR
extern "C" char* fn_800CA3D4(char* pc) {
    void* cur;
    PAR_CUR_POP(cur);
    fn_800CA36C((PAR*)cur);
    return pc + 4;
}
