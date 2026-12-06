// TBL script natives: handle-queue pops that push one field (long or vector) of the popped object, and the
// VM record stack save/restore natives, engine 0x8009E9EC-0x8009F660 (packet D0461).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy

// Shared engine state (see the TBL files of packets D0367 / D0421 for the same globals).
extern char* lbl_8054DD84;                  // universe (ViD singleton); +0xC = ViD pool root
extern char* lbl_8054DDF0;                  // TBL cache root: handle queue at +0x2380C, next head at +0x23810, pool at +0x23804
extern long lbl_8054DE20;                   // VM byte top
extern long lbl_8054DE24;                   // VM slot count
extern char* lbl_8054DE18;                  // VM data
extern void** lbl_8054DE1C;                 // VM slot pointers
extern unsigned long lbl_8054D148;          // flag word written by fn_8009F658

extern "C" void fn_8007E434(long v);                       // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);            // push vector
extern "C" void* fn_80076DE4(char* universe, char* pool, unsigned long type, unsigned short index, char* vid);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

// Pops the queue head into dst_. A handle word (bit 0 set) is resolved through fn_80076DE4 first:
// bit 16 selects the ViD pool (universe+0xC, +0x18), otherwise the pool at lbl_8054DDF0+0x23804 (+0x2C).
#define TBL_QUEUE_POP(dst_)                                                                              \
    do {                                                                                                 \
        unsigned long q_;                                                                                \
        char* s_ = lbl_8054DDF0 + 0x20000;                                                               \
        q_ = *(unsigned long*)(s_ + 0x380c);                                                             \
        if (q_ & 1) {                                                                                    \
            if (q_ & 0x10000) {                                                                          \
                char* u_ = lbl_8054DD84;                                                                 \
                char* vid_ = *(char**)(u_ + 0xc);                                                        \
                unsigned short i_ = (unsigned short)((q_ & 0xffff) >> 1);                                \
                unsigned long t_ = (q_ & 0xffff0000) >> 17;                                              \
                *(void**)(lbl_8054DDF0 + 0x2380c) = fn_80076DE4(u_, vid_ + 0x18, t_, i_, vid_);          \
            } else {                                                                                     \
                char* p_ = *(char**)(s_ + 0x3804) + 0x2c;                                                \
                *(void**)(lbl_8054DDF0 + 0x2380c) = ((void* (*)(char*, char*, unsigned long,             \
                    unsigned short))fn_80076DE4)(lbl_8054DD84, p_, (q_ & 0xffff0000) >> 17,              \
                    (unsigned short)((q_ & 0xffff) >> 1));                                               \
            }                                                                                            \
        }                                                                                                \
        dst_ = *(char**)(lbl_8054DDF0 + 0x2380c);                                                        \
        *(void**)(lbl_8054DDF0 + 0x2380c) = *(void**)(lbl_8054DDF0 + 0x23810);                           \
    } while (0)

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009E9EC: pops an object and pushes its long at +0x68; returns self + 4
extern "C" char* fn_8009E9EC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x68));
    return self + 4;
}

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009EABC: pops an object and pushes its long at +0x6C; returns self + 4
extern "C" char* fn_8009EABC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x6c));
    return self + 4;
}

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009EB8C: pops an object and pushes its long at +0x48; returns self + 4
extern "C" char* fn_8009EB8C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x48));
    return self + 4;
}

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009EC5C: pops an object and pushes its long at +0x4C; returns self + 4
extern "C" char* fn_8009EC5C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x4c));
    return self + 4;
}

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009ED2C: pops an object and pushes its long at +0x50; returns self + 4
extern "C" char* fn_8009ED2C(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x50));
    return self + 4;
}

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009EDFC: pops an object and pushes its long at +0x54; returns self + 4
extern "C" char* fn_8009EDFC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x54));
    return self + 4;
}

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009EECC: pops an object and pushes its long at +0x58; returns self + 4
extern "C" char* fn_8009EECC(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    fn_8007E434(*(long*)(obj + 0x58));
    return self + 4;
}

// ---- 0x8009EF9C: copies the vector at o+0x70 to out (paired-single)
extern "C" void fn_8009EF9C(char* o, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(o + 0x70));
}

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009EFB0: pops an object and pushes its vector at +0x70; returns self + 4
extern "C" char* fn_8009EFB0(char* self) {
    char* obj;
    MTH_tt_Vector3 tmp;
    TBL_QUEUE_POP(obj);
    fn_8009EF9C(obj, &tmp);
    fn_8007F080(&tmp);
    return self + 4;
}

// ---- 0x8009F088: copies the vector at o+0x7C to out (paired-single)
extern "C" void fn_8009F088(char* o, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(o + 0x7c));
}

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009F09C: pops an object and pushes its vector at +0x7C; returns self + 4
extern "C" char* fn_8009F09C(char* self) {
    char* obj;
    MTH_tt_Vector3 tmp;
    TBL_QUEUE_POP(obj);
    fn_8009F088(obj, &tmp);
    fn_8007F080(&tmp);
    return self + 4;
}

// ---- 0x8009F174: copies the vector at o+0x88 to out (paired-single)
extern "C" void fn_8009F174(char* o, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(o + 0x88));
}

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009F188: pops an object and pushes its vector at +0x88; returns self + 4
extern "C" char* fn_8009F188(char* self) {
    char* obj;
    MTH_tt_Vector3 tmp;
    TBL_QUEUE_POP(obj);
    fn_8009F174(obj, &tmp);
    fn_8007F080(&tmp);
    return self + 4;
}

// ---- 0x8009F260: copies the vector at o+0x94 to out (paired-single)
extern "C" void fn_8009F260(char* o, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(o + 0x94));
}

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009F274: pops an object and pushes its vector at +0x94; returns self + 4
extern "C" char* fn_8009F274(char* self) {
    char* obj;
    MTH_tt_Vector3 tmp;
    TBL_QUEUE_POP(obj);
    fn_8009F260(obj, &tmp);
    fn_8007F080(&tmp);
    return self + 4;
}

// ---- 0x8009F34C: copies the vector at o+0xA0 to out (paired-single)
extern "C" void fn_8009F34C(char* o, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(o + 0xa0));
}

// NONMATCHING: 87% handle-resolve block scheduling (pool base register and argument setup order)
// ---- 0x8009F360: pops an object and pushes its vector at +0xA0; returns self + 4
extern "C" char* fn_8009F360(char* self) {
    char* obj;
    MTH_tt_Vector3 tmp;
    TBL_QUEUE_POP(obj);
    fn_8009F34C(obj, &tmp);
    fn_8007F080(&tmp);
    return self + 4;
}

// NONMATCHING: 87% register allocation of the VM stack tail (count and pointer-slot registers)
// ---- 0x8009F438: pops an object and saves its 0x8C-byte block (+0x20) on the VM record stack; returns self + 4
extern "C" char* fn_8009F438(char* self) {
    char* obj;
    char tmp[0x8c];
    TBL_QUEUE_POP(obj);
    memcpy(tmp, obj + 0x20, 0x8c);
    memcpy(lbl_8054DE18 + lbl_8054DE20, tmp, 0x8c);
    long n = lbl_8054DE24;
    lbl_8054DE1C[n] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 = lbl_8054DE20 + 0x8c;
    return self + 4;
}

// NONMATCHING: 89% handle-resolve block scheduling; the record copy matches
// ---- 0x8009F558: pops the last saved 0x8C-byte record of the VM stack back into the object (+0x20); returns self + 4
extern "C" char* fn_8009F558(char* self) {
    char* obj;
    TBL_QUEUE_POP(obj);
    lbl_8054DE20 = lbl_8054DE20 - 0x8c;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    memcpy(obj + 0x20, lbl_8054DE1C[n], 0x8c);
    return self + 4;
}

// ---- 0x8009F650: returns 0 (DST::u32_GetAbleFlags, inferred from Rabbids 4)
extern "C" unsigned long fn_8009F650() {
    return 0;
}

// ---- 0x8009F658: stores r3 to the flag word lbl_8054D148 (DYN::SetDynUpdateRotation, inferred from Rabbids 4)
extern "C" void fn_8009F658(unsigned long v) {
    lbl_8054D148 = v;
}
