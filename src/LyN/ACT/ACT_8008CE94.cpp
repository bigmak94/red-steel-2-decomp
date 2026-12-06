// ACT motion-block / current-item accessors and script natives (packet D0488): engine 0x8008CE94-0x8008DB5C.
// Layouts (raw offsets, from the asm):
//   ACT: +0x30 slot pointer, +0x114 / +0x10C flag words, +0x118 int state, +0x121 signed byte index,
//        +0x20 pointer table of blocks (block[rec*0x14] = list, list: +0x0 items, +0x4 count, item stride 0x20).
//   slot: +0x40 duration owner, +0x44 current item record, +0x1B7 u8 blend flag, +0x120/+0x128 and +0x130/+0x138
//        and +0x140/+0x148 vector pairs (paired-single copies), +0xC8/+0xD0 and +0x98/+0xA0 are on the ACT itself.
#include "LyN/lyn.h"

#define U8AT(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define U16AT(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(char**)((char*)(p) + (o)))

extern void* lbl_8054DDF0;                  // script-VM globals (see ACT_8008DB5C.cpp)
extern void* lbl_8054DD84;                  // universe (ViD singleton)
extern unsigned char lbl_8054DDB4[8];       // small byte table (counters indexed by state and slot byte)

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();              // pop long
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);   // push vector
extern "C" void fn_8007F298(float v);       // push float
extern "C" float fn_80087278(char* p);
extern "C" float fn_800872F0(char* p);
extern "C" void fn_80087A94(char* self);
extern "C" void fn_80088B44(char* out, char* obj, unsigned long idx);
extern "C" float fn_8018E354(char* list, unsigned long tbl, unsigned long rec);

// Takes the current ACT (see ACT_8008DB5C.cpp): handle at lbl_8054DDF0 + 0x2380C, pending handle at +0x23810.
#define ACT_TAKE_CUR(dst) { unsigned long v_ = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c); \
    if (v_ & 1) { \
        if (v_ & 0x10000) { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1)); \
        } else { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1)); \
        } \
    } \
    dst = *(char**)((char*)lbl_8054DDF0 + 0x2380c); \
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); \
}

// ---- 0x8008CE94: copies the 12-byte vector at ACT+0xC8 (motion block translation)
void ACT_MBMoveGet_C(ACT* self, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)((char*)self + 0xc8));
}

// ---- 0x8008CEA8: native, pushes the vector ACT_MBMoveGet_C(current ACT)
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008CEA8(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    MTH_tt_Vector3 tmp;
    ACT_MBMoveGet_C((ACT*)cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x8008CF80: copies the 12-byte vector at ACT+0x98 (motion block rotation)
void ACT_MBRotGet_C(ACT* self, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)((char*)self + 0x98));
}

// ---- 0x8008CF94: native, pushes the vector ACT_MBRotGet_C(current ACT)
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008CF94(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    MTH_tt_Vector3 tmp;
    ACT_MBRotGet_C((ACT*)cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x8008D06C: looks up the first item of block[tbl][rec] whose state byte is 2 and writes its vector
// (fn_80088B44 with the item's u16 at +8 minus 2); writes zero when there is none.
extern "C" void fn_8008D06C(char* self, unsigned long tbl, unsigned long rec, MTH_tt_Vector3* out) {
    char* block = *(char**)(PTRAT(self, 0x20) + tbl * 4);
    char* list = *(char**)(block + rec * 0x14);
    if (list == 0) return;
    unsigned long count = U32AT(list, 4);
    unsigned long i;
    char* it = 0;
    for (i = 0; i < count; i++) {
        it = PTRAT(list, 0) + i * 0x20;
        if (U32AT(it, 0) != 0 && U8AT(it, 0xc) == 2) break;
    }
    if (i < count) {
        fn_80088B44((char*)out, it, (unsigned short)(U16AT(it, 8) - 2));
        return;
    }
    out->z = 0.0f;
    out->y = 0.0f;
    out->x = 0.0f;
}

// ---- 0x8008D100: native, pops rec then tbl and pushes the vector of fn_8008D06C
// NONMATCHING: 88% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008D100(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    unsigned long rec = fn_8007E2C0();
    unsigned long tbl = fn_8007E2C0();
    MTH_tt_Vector3 tmp;
    fn_8008D06C(cur, tbl, rec, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x8008D1F0: float of block[tbl][rec] (tail call to fn_8018E354 when the list exists, else 0.0f)
extern "C" float fn_8008D1F0(char* self, unsigned long tbl, unsigned long rec) {
    char* block = *(char**)(PTRAT(self, 0x20) + tbl * 4);
    char* list = *(char**)(block + rec * 0x14);
    if (list != 0) return fn_8018E354(list, tbl, rec);
    return 0.0f;
}

// ---- 0x8008D218: native, pops rec then tbl and pushes fn_8008D1F0(current ACT, tbl, rec)
// NONMATCHING: 87% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008D218(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    unsigned long rec = fn_8007E2C0();
    unsigned long tbl = fn_8007E2C0();
    fn_8007F298(fn_8008D1F0(cur, tbl, rec));
    return pc + 4;
}

// ---- 0x8008D300: copies the vector at slot+0x120 (slot = ACT+0x30)
extern "C" void fn_8008D300(char* self, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(PTRAT(self, 0x30) + 0x120));
}

// ---- 0x8008D318: native, pushes the vector of fn_8008D300 for the current ACT
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008D318(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    MTH_tt_Vector3 tmp;
    fn_8008D300(cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x8008D3F0: copies the vector at slot+0x130
extern "C" void fn_8008D3F0(char* self, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(PTRAT(self, 0x30) + 0x130));
}

// ---- 0x8008D408: native, pushes the vector of fn_8008D3F0 for the current ACT
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008D408(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    MTH_tt_Vector3 tmp;
    fn_8008D3F0(cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x8008D4E0: copies the vector at slot+0x140
extern "C" void fn_8008D4E0(char* self, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(PTRAT(self, 0x30) + 0x140));
}

// ---- 0x8008D4F8: native, pushes the vector of fn_8008D4E0 for the current ACT
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008D4F8(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    MTH_tt_Vector3 tmp;
    fn_8008D4E0(cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x8008D5D0: duration of the slot's owner (tail call to fn_80087278)
float ACT_CurDurationGet_C(ACT* self) {
    return fn_80087278(PTRAT(PTRAT(self, 0x30), 0x40));
}

// ---- 0x8008D5DC: native, pushes ACT_CurDurationGet_C(current ACT)
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008D5DC(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007F298(ACT_CurDurationGet_C((ACT*)cur));
    return pc + 4;
}

// ---- 0x8008D6B4: duration of the current item record (slot+0x44), 0.0f when there is none
float ACT_ItemCurDurationGet_C(ACT* self) {
    float z = 0.0f;
    char* rec = PTRAT(PTRAT(self, 0x30), 0x44);
    if (rec != 0) return fn_800872F0(rec);
    return z;
}

// ---- 0x8008D6D0: native, pushes ACT_ItemCurDurationGet_C(current ACT)
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008D6D0(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007F298(ACT_ItemCurDurationGet_C((ACT*)cur));
    return pc + 4;
}

// ---- 0x8008D7A0: non-zero when the slot's blend byte (+0x1B7) is set
long ACT_CurIsBlended_C(ACT* self) {
    return U8AT(PTRAT(self, 0x30), 0x1b7) != 0;
}

// ---- 0x8008D7B4: native, pushes ACT_CurIsBlended_C(current ACT)
// NONMATCHING: 87% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008D7B4(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E434(ACT_CurIsBlended_C((ACT*)cur));
    return pc + 4;
}

// ---- 0x8008D890: native, pushes bit 0 of the word at +0x10C of the current ACT
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008D890(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E434((long)(U32AT(cur, 0x10c) & 1));
    return pc + 4;
}

// ---- 0x8008D964: native, pushes bit 1 (value 2) of the word at +0x10C of the current ACT
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008D964(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E434((long)(U32AT(cur, 0x10c) & 2));
    return pc + 4;
}

// ---- 0x8008DA38: decrements the counter lbl_8054DDB4[base + (signed byte +0x121)] (base 2 when state +0x118 == 3,
// skipped when state == 1 or the byte is -1), then tail-calls fn_80087A94. The second argument is popped but unused.
// NONMATCHING: 96% register allocation (the unused second argument frees r4, so the index base lands in r4 not r5)
extern "C" void fn_8008DA38(char* self, long unused) {
    unsigned long base = 0;
    long st = (long)U32AT(self, 0x118);
    if (st == 3) base = 2;
    if (st != 1) {
        signed char k = (signed char)U8AT(self, 0x121);
        if (k != -1) {
            lbl_8054DDB4[base + k]--;
        }
    }
    fn_80087A94(self);
}

// ---- 0x8008DA7C: native, pops one value and calls fn_8008DA38 on the current ACT (pushes nothing)
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008DA7C(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long k = fn_8007E2C0();
    fn_8008DA38(cur, k);
    return pc + 4;
}

// ---- 0x8008DB54: the word at +0x114 of the ACT (ACT_IsAnimationTicked_C)
long ACT_IsAnimationTicked_C(ACT* self) {
    return (long)U32AT(self, 0x114);
}
