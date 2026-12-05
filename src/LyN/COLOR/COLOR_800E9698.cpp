// Script API: COLOR. Universe record table at lbl_8054DD84 (+0x4C40 table, +0x4C44 stride); each record is a
// pointer found at table + id*stride. Natives pop their arguments last first and push the result.
#include "LyN/lyn.h"

// script VM stack (other files)
extern "C" long fn_8007E2C0();                                 // pop long
extern "C" float fn_8007F238();                                // pop float
extern "C" void fn_8007E434(long v);                           // push long
extern "C" void fn_8008059C(MTH_tt_Vector3* out);              // pop vector into out

// COLOR module helpers (other TU / earlier in this file)
extern "C" void fn_800E9658(long id, long a, long b);
extern "C" void fn_800E929C(long id, unsigned short idx, float a, float b);
extern "C" long fn_800E9188(long);
extern "C" void fn_800E9234(long);

extern void* lbl_8054DD84;                                     // universe
extern void* lbl_8054E178;                                     // K3D state object

struct COL_Uni_ { char pad0[0x4c40]; char* tab; long stride; };

// record lookup (a macro: a helper function is not inlined by the compiler here)
#define COL_RecGet(id) (*(char**)(((COL_Uni_*)lbl_8054DD84)->tab + (id) * ((COL_Uni_*)lbl_8054DD84)->stride))

extern "C" char* fn_800E9698(char* pc) {
    long id, a, b;
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    id = fn_8007E2C0();
    fn_800E9658(id, a, b);
    return pc + 4;
}

// clamps to 100 (signed), second pair of fields at +0x24/+0x28
extern "C" void fn_800E96E4(long id, long a, long b) {
    char* r = COL_RecGet(id);
    long t;
    t = a > 100 ? 100 : a;
    *(long*)(r + 0x24) = t;
    t = b > 100 ? 100 : b;
    *(long*)(r + 0x28) = t;
}

extern "C" char* fn_800E9724(char* pc) {
    long id, a, b;
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    id = fn_8007E2C0();
    fn_800E96E4(id, a, b);
    return pc + 4;
}

extern "C" char* fn_800E9770(char* pc) {
    long id;
    unsigned short idx;
    float a, b;
    idx = (unsigned short)fn_8007E2C0();
    b = fn_8007F238();
    a = fn_8007F238();
    id = fn_8007E2C0();
    fn_800E929C(id, idx, a, b);
    return pc + 4;
}

extern "C" char* fn_800E97D8(char* pc) {
    fn_8007E434(fn_800E9188(3));
    return pc + 4;
}

extern "C" char* fn_800E9810(char* pc) {
    fn_800E9234(fn_8007E2C0());
    return pc + 4;
}

// four flag bits (1, 2, 4, 8) at +4 of the record, set when the argument is non-zero
extern "C" void fn_800E9844(long id, long a, long b, long c, long d) {
    char* r = COL_RecGet(id);
    if (a) *(unsigned long*)(r + 4) |= 1;
    else *(unsigned long*)(r + 4) &= ~1u;
    if (b) *(unsigned long*)(r + 4) |= 2;
    else *(unsigned long*)(r + 4) &= ~2u;
    if (c) *(unsigned long*)(r + 4) |= 4;
    else *(unsigned long*)(r + 4) &= ~4u;
    if (d) *(unsigned long*)(r + 4) |= 8;
    else *(unsigned long*)(r + 4) &= ~8u;
}

extern "C" char* fn_800E98EC(char* pc) {
    long id, a, b, c, d;
    d = fn_8007E2C0();
    c = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    id = fn_8007E2C0();
    fn_800E9844(id, a, b, c, d);
    return pc + 4;
}

extern "C" void fn_800E9950(long id, float a, float b, float c, float d) {
    char* r = COL_RecGet(id);
    *(float*)(r + 0x14) = a;
    *(float*)(r + 0x18) = b;
    *(float*)(r + 0x1C) = c;
    *(float*)(r + 0x20) = d;
}

extern "C" char* fn_800E9978(char* pc) {
    long id;
    float d, c, b, a;
    a = fn_8007F238();
    b = fn_8007F238();
    c = fn_8007F238();
    d = fn_8007F238();
    id = fn_8007E2C0();
    fn_800E9950(id, d, c, b, a);
    return pc + 4;
}

extern "C" void fn_800E99EC(long id, float a, float b, float c, float d) {
    char* r = COL_RecGet(id);
    *(float*)(r + 0x24) = a;
    *(float*)(r + 0x28) = b;
    *(float*)(r + 0x2C) = c;
    *(float*)(r + 0x30) = d;
}

extern "C" char* fn_800E9A14(char* pc) {
    long id;
    float d, c, b, a;
    a = fn_8007F238();
    b = fn_8007F238();
    c = fn_8007F238();
    d = fn_8007F238();
    id = fn_8007E2C0();
    fn_800E99EC(id, d, c, b, a);
    return pc + 4;
}

extern "C" void fn_800E9A88(long id, unsigned long v) {
    char* r = COL_RecGet(id);
    *(unsigned long*)(r + 0x44) = v;
}

extern "C" char* fn_800E9AA4(char* pc) {
    long v = fn_8007E2C0();
    long id = fn_8007E2C0();
    fn_800E9A88(id, v);
    return pc + 4;
}

extern "C" void fn_800E9AE4(long id, MTH_tt_Vector3* v) {
    char* r = COL_RecGet(id);
    MTH_M_VecCopy((MTH_tt_Vector3*)(r + 8), v);
}

extern "C" char* fn_800E9B0C(char* pc) {
    MTH_tt_Vector3 v;
    fn_8008059C(&v);
    long id = fn_8007E2C0();
    fn_800E9AE4(id, &v);
    return pc + 4;
}

extern "C" char* fn_800E9B4C(char* pc) {
    long id;
    unsigned short idx;
    float a, b;
    idx = (unsigned short)fn_8007E2C0();
    b = fn_8007F238();
    a = fn_8007F238();
    id = fn_8007E2C0();
    fn_800E929C(id, idx, a, b);
    return pc + 4;
}

// K3D state word at +0x1ABC0
extern "C" char* fn_800E9BB4(char* pc) {
    long v = fn_8007E2C0();
    *(long*)((char*)lbl_8054E178 + 0x1ABC0) = v;
    return pc + 4;
}

unsigned long COLOR_SetRGBA_C(long r, long g, long b, long a) {
    unsigned long c = (unsigned char)a << 24;
    c |= (unsigned char)b << 16;
    c |= (unsigned char)g << 8;
    c |= (unsigned char)r;
    return c;
}

extern "C" char* fn_800E9C1C(char* pc) {
    long r, g, b, a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    g = fn_8007E2C0();
    r = fn_8007E2C0();
    fn_8007E434(COLOR_SetRGBA_C(r, g, b, a));
    return pc + 4;
}
