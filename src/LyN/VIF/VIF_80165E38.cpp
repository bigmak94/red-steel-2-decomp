// VIF (visual instance) script API: matrix-building _C functions, their VM natives, and the
// pointer/float stack helpers they share. Packet D0471 (0x80165E38-0x80166FA0).
#include "LyN/lyn.h"

struct VIF;
struct MTH_tt_TrMatrix { char pad[0x90]; };      // 4x4 transform block (TrMatrix at obj+4 in VIF objects)

// Engine globals used by the VM natives (sda21 unless noted).
extern char* lbl_8054DDF0;                        // handle table: +0x2380C current VIF, +0x23810 saved VIF
extern char* lbl_8054DD84;                        // VIF manager object
extern char* lbl_8054DE18;                        // float stack base
extern unsigned long lbl_8054DE20;                // float stack byte offset
extern unsigned long* lbl_8054DE1C;               // pointer stack
extern unsigned long lbl_8054DE24;                // pointer stack count
extern float lbl_8054E0E8;
extern MTH_tt_TrMatrix MTH_gt_TrMatrixIdentity;

// VM stack helpers (pop last argument first, push result).
extern "C" MTH_tt_Vector3* fn_8007E678();         // pop vector pointer
extern "C" long fn_8007E2C0();                    // pop long
extern "C" long fn_8007E434(long);                // push long
extern "C" void fn_8007F080(MTH_tt_Vector3*);     // push vector copy

// Matrix helpers.
extern "C" char* fn_80076DE4(char*, char*, unsigned long, unsigned long);
extern "C" void fn_80085184(MTH_tt_TrMatrix*);
extern "C" void fn_80085FBC(MTH_tt_TrMatrix*, MTH_tt_Vector3*);
extern "C" void fn_80085FF8(MTH_tt_TrMatrix*, MTH_tt_Matrix44*);
void MTH_TrMatrixMakeRotUsingY(MTH_tt_TrMatrix*, const MTH_tt_Vector3*, const MTH_tt_Vector3*);
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44*);

// Engine functions used by the VIF code.
extern "C" long fn_801692E8(VIF*, long, long, MTH_tt_TrMatrix*, long);
extern "C" void fn_801694B8(VIF*, long, long);
extern "C" char* fn_80169760(VIF*, long, long);   // returns a VIF item (or 0)
extern "C" void fn_8016A990(VIF*, long, char*);

// Takes the current VIF from the handle table (decoding a handle first when bit 0 is set), then swaps the
// saved slot into the current one. Declares `VIF* cur`.
#define VIF_TAKE_CURRENT()                                                                                      unsigned long vfl = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);                                              if (vfl & 1) {                                                                                                  if (vfl & 0x10000) {                                                                                            char* vmgr = lbl_8054DD84;                                                                                  *(char**)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(vmgr, *(char**)(vmgr + 0xc) + 0x18,                            (vfl & 0xFFFF0000) >> 17, (unsigned short)((vfl & 0xFFFF) >> 1));                                   } else {                                                                                                        char* vmgr = lbl_8054DD84;                                                                                  *(char**)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(vmgr, *(char**)(lbl_8054DDF0 + 0x23804) + 0x2c,                 (vfl & 0xFFFF0000) >> 17, (unsigned short)((vfl & 0xFFFF) >> 1));                                   }                                                                                                       }                                                                                                           VIF* cur = (VIF*)*(char**)(lbl_8054DDF0 + 0x2380C);                                                         *(char**)(lbl_8054DDF0 + 0x2380C) = *(char**)(lbl_8054DDF0 + 0x23810)

// Matrix from a scale vector: identity with the diagonal set to s (x, y, z).
long VIF_AddMatrixScale_C(VIF* self, long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c,
                          MTH_tt_Vector3* d) {
    MTH_tt_TrMatrix m;
    MTH_tt_Matrix44 s;
    fn_80085184(&m);
    MTH_TrMatrixMakeRotUsingY(&m, b, c);
    fn_80085FBC(&m, a);
    MTH_Matrix44SetIdentity(&s);
    s.m[0][0] = d->x;
    s.m[1][1] = d->y;
    s.m[2][2] = d->z;
    fn_80085FF8(&m, &s);
    return fn_801692E8(self, id, -1, &m, 1);
}

// NONMATCHING: 92.6% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_80165EE4(char* pc) {
    VIF_TAKE_CURRENT();
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    MTH_tt_Vector3* c;
    MTH_tt_Vector3* d;
    long id;
    d = fn_8007E678();
    c = fn_8007E678();
    b = fn_8007E678();
    a = fn_8007E678();
    id = fn_8007E2C0();
    fn_8007E434(VIF_AddMatrixScale_C(cur, id, a, b, c, d));
    return pc + 4;
}

long VIF_AddMatrix_C(VIF* self, long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c) {
    MTH_tt_TrMatrix m;
    fn_80085184(&m);
    MTH_TrMatrixMakeRotUsingY(&m, b, c);
    fn_80085FBC(&m, a);
    return fn_801692E8(self, id, -1, &m, 1);
}

// NONMATCHING: 93.3% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_80166064(char* pc) {
    VIF_TAKE_CURRENT();
    long id;
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    MTH_tt_Vector3* c;
    c = fn_8007E678();
    b = fn_8007E678();
    a = fn_8007E678();
    id = fn_8007E2C0();
    MTH_tt_TrMatrix m;
    fn_80085184(&m);
    MTH_TrMatrixMakeRotUsingY(&m, b, c);
    fn_80085FBC(&m, a);
    fn_8007E434(fn_801692E8(cur, id, -1, &m, 1));
    return pc + 4;
}

// NONMATCHING: 92.5% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_8016618C(char* pc) {
    VIF_TAKE_CURRENT();
    long id;
    MTH_tt_Vector3* a;
    a = fn_8007E678();
    id = fn_8007E2C0();
    MTH_tt_TrMatrix m;
    fn_80085184(&m);
    fn_80085FBC(&m, a);
    fn_8007E434(fn_801692E8(cur, id, -1, &m, 1));
    return pc + 4;
}

// NONMATCHING: 91.6% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_80166294(char* pc) {
    VIF_TAKE_CURRENT();
    long id;
    id = fn_8007E2C0();
    fn_8007E434(fn_801692E8(cur, id, -1, &MTH_gt_TrMatrixIdentity, 1));
    return pc + 4;
}

void VIF_Del_C(VIF* self, long a, long b) { fn_801694B8(self, a, b); }

// NONMATCHING: 91.3% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_80166384(char* pc) {
    VIF_TAKE_CURRENT();
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    fn_801694B8(cur, p2, p1);
    return pc + 4;
}

// NONMATCHING: 92.1% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_80166468(char* pc) {
    VIF_TAKE_CURRENT();
    long p3;
    long p2;
    MTH_tt_Vector3* v;
    v = fn_8007E678();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    char* obj = fn_80169760(cur, p3, p2);
    if (obj) {
        fn_80085FBC((MTH_tt_TrMatrix*)(obj + 4), v);
        fn_8016A990(cur, p3, obj);
    }
    return pc + 4;
}

// Float query on a VIF item: 0.0 when the item is missing, otherwise lbl_8054E0E8 - item->+0x94->+0x24.
// NONMATCHING: 82.3% register allocation and block layout of the shared VIF prelude
extern "C" float fn_80166580(VIF* self, long a, long b) {
    if (*(unsigned long*)((char*)self + 4) & 0x10000)
        return 0.0f;
    char* obj = fn_80169760(self, a, b);
    if (obj) {
        char* p = *(char**)(obj + 0x94);
        if (p)
            return lbl_8054E0E8 - *(float*)(p + 0x24);
    }
    return 0.0f;
}

// NONMATCHING: 89.4% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_801665E0(char* pc) {
    VIF_TAKE_CURRENT();
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    float f = fn_80166580(cur, p2, p1);
    *(float*)(lbl_8054DE18 + lbl_8054DE20) = f;
    unsigned long n = lbl_8054DE24;
    lbl_8054DE1C[n] = (unsigned long)(lbl_8054DE18 + lbl_8054DE20);
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 = lbl_8054DE20 + 4;
    return pc + 4;
}

extern "C" void fn_80166700(VIF* self, long a, long b, MTH_tt_Vector3* c, MTH_tt_Vector3* d, MTH_tt_Vector3* e) {
    char* obj = fn_80169760(self, a, b);
    if (obj) {
        fn_80085184((MTH_tt_TrMatrix*)(obj + 4));
        MTH_TrMatrixMakeRotUsingY((MTH_tt_TrMatrix*)(obj + 4), d, e);
        fn_80085FBC((MTH_tt_TrMatrix*)(obj + 4), c);
        fn_8016A990(self, a, obj);
    }
}

// NONMATCHING: 92.5% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_8016677C(char* pc) {
    VIF_TAKE_CURRENT();
    long p5;
    long p4;
    MTH_tt_Vector3* p3;
    MTH_tt_Vector3* p2;
    MTH_tt_Vector3* p1;
    p1 = fn_8007E678();
    p2 = fn_8007E678();
    p3 = fn_8007E678();
    p4 = fn_8007E2C0();
    p5 = fn_8007E2C0();
    fn_80166700(cur, p5, p4, p3, p2, p1);
    return pc + 4;
}

extern "C" void fn_80166884(VIF* self, long a, long b, MTH_tt_Vector3* c, MTH_tt_Vector3* d, MTH_tt_Vector3* e,
                 MTH_tt_Vector3* f) {
    char* obj = fn_80169760(self, a, b);
    if (obj) {
        fn_80085184((MTH_tt_TrMatrix*)(obj + 4));
        MTH_TrMatrixMakeRotUsingY((MTH_tt_TrMatrix*)(obj + 4), d, e);
        fn_80085FBC((MTH_tt_TrMatrix*)(obj + 4), c);
        MTH_tt_Matrix44 s;
        MTH_Matrix44SetIdentity(&s);
        s.m[0][0] = f->x;
        s.m[1][1] = f->y;
        s.m[2][2] = f->z;
        fn_80085FF8((MTH_tt_TrMatrix*)(obj + 4), &s);
        fn_8016A990(self, a, obj);
    }
}

// NONMATCHING: 92.8% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_80166938(char* pc) {
    VIF_TAKE_CURRENT();
    long p6;
    long p5;
    MTH_tt_Vector3* p4;
    MTH_tt_Vector3* p3;
    MTH_tt_Vector3* p2;
    MTH_tt_Vector3* p1;
    p1 = fn_8007E678();
    p2 = fn_8007E678();
    p3 = fn_8007E678();
    p4 = fn_8007E678();
    p5 = fn_8007E2C0();
    p6 = fn_8007E2C0();
    fn_80166884(cur, p6, p5, p4, p3, p2, p1);
    return pc + 4;
}

extern "C" void fn_80166A4C(VIF* self, long a, long b, MTH_tt_Vector3* sc) {
    char* obj = fn_80169760(self, a, b);
    if (obj) {
        MTH_tt_Matrix44 s;
        MTH_Matrix44SetIdentity(&s);
        s.m[0][0] = sc->x;
        s.m[1][1] = sc->y;
        s.m[2][2] = sc->z;
        fn_80085FF8((MTH_tt_TrMatrix*)(obj + 4), &s);
        fn_8016A990(self, a, obj);
    }
}

// NONMATCHING: 91.8% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_80166AD0(char* pc) {
    VIF_TAKE_CURRENT();
    long p3;
    long p2;
    MTH_tt_Vector3* p1;
    p1 = fn_8007E678();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    fn_80166A4C(cur, p3, p2, p1);
    return pc + 4;
}

// Copies the 12-byte vector at item+0x54 into out (0 item: out untouched).
extern "C" void fn_80166BC0(VIF* self, long a, long b, MTH_tt_Vector3* out) {
    char* obj = fn_80169760(self, a, b);
    if (obj)
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)(obj + 0x54));
}

// NONMATCHING: 91.8% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_80166C04(char* pc) {
    VIF_TAKE_CURRENT();
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    MTH_tt_Vector3 out;
    fn_80166BC0(cur, p2, p1, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// Copies the 12-byte vector at item+0x44 into out.
extern "C" void fn_80166CF4(VIF* self, long a, long b, MTH_tt_Vector3* out) {
    char* obj = fn_80169760(self, a, b);
    if (obj)
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)(obj + 0x44));
}

// NONMATCHING: 91.8% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_80166D38(char* pc) {
    VIF_TAKE_CURRENT();
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    MTH_tt_Vector3 out;
    fn_80166CF4(cur, p2, p1, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// Copies the 12-byte vector at item+0x64 into out.
extern "C" void fn_80166E28(VIF* self, long a, long b, MTH_tt_Vector3* out) {
    char* obj = fn_80169760(self, a, b);
    if (obj)
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)(obj + 0x64));
}

// NONMATCHING: 91.8% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_80166E6C(char* pc) {
    VIF_TAKE_CURRENT();
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    MTH_tt_Vector3 out;
    fn_80166E28(cur, p2, p1, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// Copies the 12-byte vector at item+0x84 into out.
extern "C" void fn_80166F5C(VIF* self, long a, long b, MTH_tt_Vector3* out) {
    char* obj = fn_80169760(self, a, b);
    if (obj)
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)(obj + 0x84));
}

// NONMATCHING: 91.8% register allocation and block layout of the shared VIF prelude
extern "C" char* fn_80166FA0(char* pc) {
    VIF_TAKE_CURRENT();
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    MTH_tt_Vector3 out;
    fn_80166F5C(cur, p2, p1, &out);
    fn_8007F080(&out);
    return pc + 4;
}
