// TBL script-native registration and handle-queue natives, LyN engine 0x8009BFC4-0x8009D80C (packet D0549).
// fn_8009BFC4 registers 52 natives with the script table lbl_804B2904: key = u16 at self+0xa | (index << 16),
// record {fn, key, 0} zeroed with memset(12). Natives 0x8009CA80-0x8009D73C pop the queue head and store one
// popped value; 0x8009D2B4-0x8009D664 copy a popped MTH_tt_Vector3* into the object (copies at +0x70..+0xA8).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy

struct MTH_tt_Box;
struct TBO { static MTH_tt_Box* b_GetAABox(MTH_tt_Box*, unsigned long); };   // mangled b_GetAABox__3TBOFP10MTH_tt_BoxUl

extern char lbl_804B2904[0x28];                // script native table
extern void* lbl_8054DD84;                      // universe (ViD singleton); +0xC = ViD pool root
extern void* lbl_8054DDF0;                      // TBL cache root: handle queue at +0x2380C, next at +0x23810

extern "C" void fn_80025B18(void* table, unsigned long key, void* rec);   // register native
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);
extern "C" long fn_8007E2C0();                  // pop long
extern "C" float fn_8007F238();                 // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();       // pop vector pointer

extern "C" void fn_8009F438();
extern "C" void fn_8009F558();
extern "C" char* fn_8009CA80(char* self);
extern "C" char* fn_8009CB50(char* self);
extern "C" char* fn_8009CC20(char* self);
extern "C" char* fn_8009CCF0(char* self);
extern "C" char* fn_8009CDC0(char* self);
extern "C" char* fn_8009CE90(char* self);
extern "C" char* fn_8009CF60(char* self);
extern "C" char* fn_8009D030(char* self);
extern "C" char* fn_8009D100(char* self);
extern "C" char* fn_8009D1D0(char* self);
extern "C" char* fn_8009D2B4(char* self);
extern "C" char* fn_8009D3A0(char* self);
extern "C" char* fn_8009D48C(char* self);
extern "C" char* fn_8009D578(char* self);
extern "C" char* fn_8009D664(char* self);
extern "C" char* fn_8009D73C(char* self);
extern "C" char* fn_8009D80C(char* self);
extern "C" char* fn_8009D8DC(char* self);
extern "C" char* fn_8009D9AC(char* self);
extern "C" char* fn_8009DA7C(char* self);
extern "C" char* fn_8009DB4C(char* self);
extern "C" char* fn_8009DC1C(char* self);
extern "C" char* fn_8009DCEC(char* self);
extern "C" char* fn_8009DDBC(char* self);
extern "C" char* fn_8009DE8C(char* self);
extern "C" char* fn_8009DF5C(char* self);
extern "C" char* fn_8009E02C(char* self);
extern "C" char* fn_8009E0FC(char* self);
extern "C" char* fn_8009E1CC(char* self);
extern "C" char* fn_8009E29C(char* self);
extern "C" char* fn_8009E36C(char* self);
extern "C" char* fn_8009E43C(char* self);
extern "C" char* fn_8009E50C(char* self);
extern "C" char* fn_8009E5DC(char* self);
extern "C" char* fn_8009E6AC(char* self);
extern "C" char* fn_8009EFB0(char* self);
extern "C" char* fn_8009F09C(char* self);
extern "C" char* fn_8009F188(char* self);
extern "C" char* fn_8009F274(char* self);
extern "C" char* fn_8009F360(char* self);
extern "C" char* fn_8009E77C(char* self);
extern "C" char* fn_8009E84C(char* self);
extern "C" char* fn_8009E91C(char* self);
extern "C" char* fn_8009E9EC(char* self);
extern "C" char* fn_8009EABC(char* self);
extern "C" char* fn_8009EB8C(char* self);
extern "C" char* fn_8009EC5C(char* self);
extern "C" char* fn_8009ED2C(char* self);
extern "C" char* fn_8009EDFC(char* self);
extern "C" char* fn_8009EECC(char* self);

struct TBL_NativeRec_ { void (*fn)(); unsigned long key; unsigned long zero; };

// Register one native: record zeroed, fn at +0, key = u16 at self+0xa plus (N << 16) at +4.
#define TBL_REG(F, N) { TBL_NativeRec_ rec; unsigned long key; memset(&rec, 0, 12); rec.fn = (void (*)())(F); key = *(unsigned short*)(self + 0xa) + ((N) << 16); rec.key = key; fn_80025B18(lbl_804B2904, key, &rec); }

// Pops the queue head into CUR and advances the head to its next pointer (handle bit 0 resolved through fn_80076DE4).
#define TBL_TAKE_POP(CUR) { char* s_ = (char*)lbl_8054DDF0 + 0x20000; unsigned long v_ = *(unsigned long*)(s_ + 0x380c); if (v_ & 1) { if (v_ & 0x10000) { *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1)); } else { *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1)); } } CUR = *(char**)((char*)lbl_8054DDF0 + 0x2380c); *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); }

// ---- 0x8009BFC4: registers the 52 natives of this file's range and the neighbouring packets
extern "C" void fn_8009BFC4(char* self) {
    TBL_REG(fn_8009F438, 0x1);
    TBL_REG(fn_8009F558, 0x2);
    TBL_REG(fn_8009CA80, 0xa);
    TBL_REG(fn_8009CB50, 0xb);
    TBL_REG(fn_8009CC20, 0xc);
    TBL_REG(fn_8009CCF0, 0xd);
    TBL_REG(fn_8009CDC0, 0xe);
    TBL_REG(fn_8009CE90, 0xf);
    TBL_REG(fn_8009CF60, 0x10);
    TBL_REG(fn_8009D030, 0x11);
    TBL_REG(fn_8009D100, 0x12);
    TBL_REG(fn_8009D1D0, 0x13);
    TBL_REG(fn_8009D2B4, 0x14);
    TBL_REG(fn_8009D3A0, 0x15);
    TBL_REG(fn_8009D48C, 0x16);
    TBL_REG(fn_8009D578, 0x17);
    TBL_REG(fn_8009D664, 0x18);
    TBL_REG(fn_8009D73C, 0x19);
    TBL_REG(fn_8009D80C, 0x1a);
    TBL_REG(fn_8009D8DC, 0x1b);
    TBL_REG(fn_8009D9AC, 0x1c);
    TBL_REG(fn_8009DA7C, 0x1d);
    TBL_REG(fn_8009DB4C, 0x1e);
    TBL_REG(fn_8009DC1C, 0x1f);
    TBL_REG(fn_8009DCEC, 0x20);
    TBL_REG(fn_8009DDBC, 0x21);
    TBL_REG(fn_8009DE8C, 0x22);
    TBL_REG(fn_8009DF5C, 0x6e);
    TBL_REG(fn_8009E02C, 0x6f);
    TBL_REG(fn_8009E0FC, 0x70);
    TBL_REG(fn_8009E1CC, 0x71);
    TBL_REG(fn_8009E29C, 0x72);
    TBL_REG(fn_8009E36C, 0x73);
    TBL_REG(fn_8009E43C, 0x74);
    TBL_REG(fn_8009E50C, 0x75);
    TBL_REG(fn_8009E5DC, 0x76);
    TBL_REG(fn_8009E6AC, 0x77);
    TBL_REG(fn_8009EFB0, 0x78);
    TBL_REG(fn_8009F09C, 0x79);
    TBL_REG(fn_8009F188, 0x7a);
    TBL_REG(fn_8009F274, 0x7b);
    TBL_REG(fn_8009F360, 0x7c);
    TBL_REG(fn_8009E77C, 0x7d);
    TBL_REG(fn_8009E84C, 0x7e);
    TBL_REG(fn_8009E91C, 0x7f);
    TBL_REG(fn_8009E9EC, 0x80);
    TBL_REG(fn_8009EABC, 0x81);
    TBL_REG(fn_8009EB8C, 0x82);
    TBL_REG(fn_8009EC5C, 0x83);
    TBL_REG(fn_8009ED2C, 0x84);
    TBL_REG(fn_8009EDFC, 0x85);
    TBL_REG(fn_8009EECC, 0x86);
}

// ---- 8009CA80: pops an object, stores a long from the VM stack at +0x20; returns self + 4
extern "C" char* fn_8009CA80(char* self) {
    char* obj;
    TBL_TAKE_POP(obj);
    *(long*)(obj + 0x20) = fn_8007E2C0();
    return self + 4;
}

// ---- 8009CB50: pops an object, stores a long from the VM stack at +0x24; returns self + 4
extern "C" char* fn_8009CB50(char* self) {
    char* obj;
    TBL_TAKE_POP(obj);
    *(long*)(obj + 0x24) = fn_8007E2C0();
    return self + 4;
}

// ---- 8009CC20: pops an object, stores a long from the VM stack at +0x28; returns self + 4
extern "C" char* fn_8009CC20(char* self) {
    char* obj;
    TBL_TAKE_POP(obj);
    *(long*)(obj + 0x28) = fn_8007E2C0();
    return self + 4;
}

// ---- 8009CCF0: pops an object, stores a long from the VM stack at +0x2c; returns self + 4
extern "C" char* fn_8009CCF0(char* self) {
    char* obj;
    TBL_TAKE_POP(obj);
    *(long*)(obj + 0x2c) = fn_8007E2C0();
    return self + 4;
}

// ---- 8009CDC0: pops an object, stores a long from the VM stack at +0x30; returns self + 4
extern "C" char* fn_8009CDC0(char* self) {
    char* obj;
    TBL_TAKE_POP(obj);
    *(long*)(obj + 0x30) = fn_8007E2C0();
    return self + 4;
}

// ---- 8009CE90: pops an object, stores a float from the VM stack at +0x34; returns self + 4
extern "C" char* fn_8009CE90(char* self) {
    char* obj;
    TBL_TAKE_POP(obj);
    *(float*)(obj + 0x34) = fn_8007F238();
    return self + 4;
}

// ---- 8009CF60: pops an object, stores a float from the VM stack at +0x38; returns self + 4
extern "C" char* fn_8009CF60(char* self) {
    char* obj;
    TBL_TAKE_POP(obj);
    *(float*)(obj + 0x38) = fn_8007F238();
    return self + 4;
}

// ---- 8009D030: pops an object, stores a float from the VM stack at +0x3c; returns self + 4
extern "C" char* fn_8009D030(char* self) {
    char* obj;
    TBL_TAKE_POP(obj);
    *(float*)(obj + 0x3c) = fn_8007F238();
    return self + 4;
}

// ---- 8009D100: pops an object, stores a float from the VM stack at +0x40; returns self + 4
extern "C" char* fn_8009D100(char* self) {
    char* obj;
    TBL_TAKE_POP(obj);
    *(float*)(obj + 0x40) = fn_8007F238();
    return self + 4;
}

// ---- 8009D1D0: pops an object, stores a float from the VM stack at +0x44; returns self + 4
extern "C" char* fn_8009D1D0(char* self) {
    char* obj;
    TBL_TAKE_POP(obj);
    *(float*)(obj + 0x44) = fn_8007F238();
    return self + 4;
}

// ---- 8009D2A0: copies a vector into obj+0x70 (leaf, asm copy)
extern "C" void fn_8009D2A0(char* obj, MTH_tt_Vector3* v) {
    MTH_M_VecCopy((MTH_tt_Vector3*)(obj + 0x70), v);
}

// ---- 8009D2B4: pops an object and a vector from the VM stack, copies the vector via fn_8009D2A0; returns self + 4
extern "C" char* fn_8009D2B4(char* self) {
    char* obj;
    MTH_tt_Vector3* v;
    TBL_TAKE_POP(obj);
    v = fn_8007E678();
    fn_8009D2A0(obj, v);
    return self + 4;
}

// ---- 8009D38C: copies a vector into obj+0x7c (leaf, asm copy)
extern "C" void fn_8009D38C(char* obj, MTH_tt_Vector3* v) {
    MTH_M_VecCopy((MTH_tt_Vector3*)(obj + 0x7c), v);
}

// ---- 8009D3A0: pops an object and a vector from the VM stack, copies the vector via fn_8009D38C; returns self + 4
extern "C" char* fn_8009D3A0(char* self) {
    char* obj;
    MTH_tt_Vector3* v;
    TBL_TAKE_POP(obj);
    v = fn_8007E678();
    fn_8009D38C(obj, v);
    return self + 4;
}

// ---- 8009D478: copies a vector into obj+0x88 (leaf, asm copy)
extern "C" void fn_8009D478(char* obj, MTH_tt_Vector3* v) {
    MTH_M_VecCopy((MTH_tt_Vector3*)(obj + 0x88), v);
}

// ---- 8009D48C: pops an object and a vector from the VM stack, copies the vector via fn_8009D478; returns self + 4
extern "C" char* fn_8009D48C(char* self) {
    char* obj;
    MTH_tt_Vector3* v;
    TBL_TAKE_POP(obj);
    v = fn_8007E678();
    fn_8009D478(obj, v);
    return self + 4;
}

// ---- 8009D564: copies a vector into obj+0x94 (leaf, asm copy)
extern "C" void fn_8009D564(char* obj, MTH_tt_Vector3* v) {
    MTH_M_VecCopy((MTH_tt_Vector3*)(obj + 0x94), v);
}

// ---- 8009D578: pops an object and a vector from the VM stack, copies the vector via fn_8009D564; returns self + 4
extern "C" char* fn_8009D578(char* self) {
    char* obj;
    MTH_tt_Vector3* v;
    TBL_TAKE_POP(obj);
    v = fn_8007E678();
    fn_8009D564(obj, v);
    return self + 4;
}

// ---- 8009D650: copies a vector into obj+0xa0 (leaf, asm copy)
extern "C" void fn_8009D650(char* obj, MTH_tt_Vector3* v) {
    MTH_M_VecCopy((MTH_tt_Vector3*)(obj + 0xa0), v);
}

// ---- 8009D664: pops an object and a vector from the VM stack, copies the vector via fn_8009D650; returns self + 4
extern "C" char* fn_8009D664(char* self) {
    char* obj;
    MTH_tt_Vector3* v;
    TBL_TAKE_POP(obj);
    v = fn_8007E678();
    fn_8009D650(obj, v);
    return self + 4;
}

// ---- 0x8009D73C: pops an object, stores TBO::b_GetAABox(vm) at +0x5c; returns self + 4
// b_GetAABox pops its handle from the VM pointer stack and ignores its (box, id) parameters; the original passes none
// (r3/r4 just hold leftovers), so it is called through a no-argument function pointer here. A PC port can pass dummies.
extern "C" char* fn_8009D73C(char* self) {
    char* obj;
    TBL_TAKE_POP(obj);
    *(void**)(obj + 0x5c) = ((MTH_tt_Box* (*)())TBO::b_GetAABox)();   // callee ignores its (box, id) arguments: the target sets none
    return self + 4;
}
