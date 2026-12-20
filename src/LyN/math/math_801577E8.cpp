// Engine math natives (0x801577E8-0x80158434): VM pop/push wrappers around the "current record"
// context (lbl_8054DDF0, cur +0x2380C / next +0x23810), COB/K3D geometry helpers, and the pointer stack
// (lbl_8054DE1C / DE20 / DE24).
#include "LyN/lyn.h"

struct MTH_Ctx_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };
struct MTH_Uni_ { char pad0[0xc]; char* p0c; };
struct MTH_Sub_;
struct MTH_Obj_ { char pad0[0x18]; char* p18; char pad1[0x24 - 0x1c]; MTH_Sub_* p24; };
struct MTH_TrInv_ { char m[0x80]; MTH_tt_Vector3 t; char pad[4]; };   // 0x90 bytes: 8-aligned on the stack

struct MTH_tt_TrMatrix;
struct COB_tt_Vector3 { short x; short y; float z; };   // 8 bytes (compressed layer point: x, y in 0.01 units)
struct COB_tt_Layer;
struct K3D_geometric { unsigned long GMatID(unsigned long, unsigned long, unsigned long); };
struct COB { void NavDynWallDel(COB_tt_Layer* layer, unsigned short idx); };

extern void* lbl_8054DDF0;                                     // current record context
extern void* lbl_8054DD84;                                     // universe
extern char lbl_804B2AF0[0x4E8];                               // engine float/long state
extern void* lbl_8054DEE8;                                     // matrix source object (+0x18 = MTH_Obj_)
extern char lbl_8054DEE0;                                      // COB vector (address only)
extern char** lbl_8054DE1C;                                    // pointer stack table
extern char* lbl_8054DE20;                                     // pointer stack top
extern long lbl_8054DE24;                                      // pointer stack count

extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" long fn_8007E2C0();                                 // VM pop long
extern "C" long fn_8007E2EC();                                 // VM pop long (other stack)
extern "C" float fn_8007F238();                                // VM pop float
extern "C" MTH_tt_Vector3* fn_8007E678();                      // VM pop vector pointer
extern "C" void fn_8008059C(MTH_tt_Vector3* out);              // VM pop vector copy
extern "C" void fn_8007E434(long v);                           // VM push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                // VM push vector
extern "C" long fn_8010EA98(long a);                           // engine context by id (0x14)
extern "C" char* fn_8006D108(void* self, long a, long b);      // record matrix lookup
extern "C" void fn_8001594C(MTH_tt_Vector3* v);
extern "C" void fn_80157734(MTH_Obj_* self, long A, MTH_tt_Vector3* v, MTH_tt_Vector3* out);
extern "C" long fn_8013D7A4(long a, float f, unsigned short b);
extern "C" long fn_80151CC4(void* ctx, void* obj, MTH_tt_Vector3* a, long b, MTH_tt_Vector3* c, long d);
extern "C" void fn_80150318(void* ctx, void* obj, unsigned short a, long b, long c);
extern "C" long fn_8015A32C(COB* self, long layer, long tri, unsigned long p6, unsigned long p7);
extern "C" void fn_8014872C(MTH_Obj_* self, long b, float f, unsigned short a, unsigned short c,
                            COB_tt_Vector3* p, COB_tt_Vector3* q, void* rec, long z);
// The original passes the two points BY VALUE (the caller makes two stack copies and hands their addresses to the callee).
inline void fn_8014872C_v(MTH_Obj_* self, long b, float f, unsigned short a, unsigned short c,
                          COB_tt_Vector3 p, COB_tt_Vector3 q, void* rec, long z) {
    fn_8014872C(self, b, f, a, c, &p, &q, rec, z);
}
extern "C" long fn_8014FBA0(void* ctx, void* obj, long a, MTH_tt_Vector3* p, MTH_tt_Vector3* q, long r, long s, long t, float f);
extern "C" long fn_80157E0C(void* ctx, long a, long b);
extern "C" void fn_80157B10(MTH_tt_Vector3* out);
extern "C" long fn_80157BC8(void* self, long a, long b);
extern "C" long fn_80158218(MTH_Obj_* self, long idx, long a, long b, MTH_tt_Vector3* v, long c);
extern "C" void fn_80158340(MTH_Obj_* self, float x, MTH_tt_Vector3* v, float y);
extern "C" long fn_80157EF0(void* ctx, long a, long b);
extern "C" long fn_801455B0(void* self, void* obj, long c, MTH_tt_Vector3* p, long a, long b);
void COB_Vec3Copy(MTH_tt_Vector3* dst, const COB_tt_Vector3* src);
void COB_Vec3Copy(COB_tt_Vector3* dst, const MTH_tt_Vector3* src);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* dst, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* src);
void MTH_Vec3AddEqual(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);

#define MTH_CTX ((MTH_Ctx_*)lbl_8054DDF0)

// Resolve the record at cur (bit 0: a table reference; bit 16 picks the universe sub-table).
#define MTH_CUR_RESOLVE() \
    do { \
        unsigned long v_ = MTH_CTX->cur; \
        if (v_ & 1) { \
            if (v_ & 0x10000) { \
                MTH_Uni_* u_ = (MTH_Uni_*)lbl_8054DD84; \
                MTH_CTX->cur = fn_80076DE4(u_, u_->p0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
            } else { \
                MTH_CTX->cur = fn_80076DE4(lbl_8054DD84, MTH_CTX->p23804 + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
            } \
        } \
    } while (0)

// Pop the current record (cur = next).
#define MTH_CUR_POP(dst) \
    do { \
        dst = (MTH_Obj_*)MTH_CTX->cur; \
        MTH_CTX->cur = MTH_CTX->next; \
    } while (0)

extern "C" char* fn_801577E8(char* pc) {
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    MTH_tt_Vector3 in;
    fn_8008059C(&in);
    long A = fn_8007E2C0();
    MTH_tt_Vector3 out;
    fn_80157734(rec, A, &in, &out);
    fn_8007F080(&out);
    return pc + 4;
}

extern "C" char* fn_801578D8(char* pc) {
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    long v = fn_8007E2C0();
    fn_8007E434((unsigned short)((K3D_geometric*)rec->p24)->GMatID(0, (unsigned char)v, v >> 8));
    return pc + 4;
}

extern "C" char* fn_801579C4(char* pc) {
    *(long*)lbl_804B2AF0 = fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_801579FC(char* pc) {
    float f = fn_8007F238();
    fn_8007E434(fn_8013D7A4(fn_8010EA98(0x14), f, (unsigned short)-1));
    return pc + 4;
}

extern "C" char* fn_80157A58(char* pc) {
    fn_8010EA98(0x14);
    return pc + 4;
}

extern "C" char* fn_80157A8C(char* pc) {
    long l1, l3, idx;
    MTH_tt_Vector3 *v4, *v2;
    l1 = fn_8007E2C0();
    v2 = fn_8007E678();
    l3 = fn_8007E2EC();
    v4 = fn_8007E678();
    idx = fn_8007E2C0();
    char* ctx = (char*)fn_8010EA98(0x14);
    void** tbl = *(void***)(ctx + 0x70);
    fn_8007E434(fn_80151CC4(ctx, tbl[(unsigned short)idx], v4, l3, v2, l1));
    return pc + 4;
}

// Callers first (out of address order): fn_80157B10 is a callee of fn_80157B8C.
extern "C" char* fn_80157B8C(char* pc) {
    MTH_tt_Vector3 tmp;
    fn_80157B10(&tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

extern "C" void fn_80157B10(MTH_tt_Vector3* out) {
    if (lbl_8054DEE8 != 0) {
        MTH_tt_Vector3 tmp;
        COB_Vec3Copy(&tmp, (const COB_tt_Vector3*)&lbl_8054DEE0);
        MTH_tt_Matrix44* m = (MTH_tt_Matrix44*)fn_8006D108(((MTH_Obj_*)lbl_8054DEE8)->p18, 1, 1);
        MTH_Matrix44Vec3Transform(out, m, &tmp);
        MTH_Vec3AddEqual(out, (MTH_tt_Vector3*)((char*)m + 0x80));
    } else {
        fn_8001594C(out);
    }
}

// Callers first (out of address order): fn_80157BC8 is a tail-call callee of fn_80157BE0.
extern "C" char* fn_80157BE0(char* pc) {
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_8007E434(fn_80157BC8(rec, a, b));
    return pc + 4;
}

extern "C" long fn_80157BC8(void* self, long a, long b) {
    long s8 = a >> 8;
    a = (unsigned char)a;
    unsigned long ub = b;
    return fn_8015A32C((COB*)self, a, s8, (unsigned char)ub, (long)ub >> 8);
}

extern "C" char* fn_80157CC8(char* pc) {
    long p30, p29, p28, ctxA;
    MTH_tt_Vector3 *p26, *p25;
    ctxA = fn_8010EA98(0);
    p28 = fn_8007E2C0();
    p29 = fn_8007E2C0();
    float f = fn_8007F238();
    p25 = fn_8007E678();
    p26 = fn_8007E678();
    lbl_8054DE20 -= 4;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    p30 = *(long*)lbl_8054DE1C[n];
    long idx = fn_8007E2C0();
    char* ctx = (char*)fn_8010EA98(0x14);
    void** tbl = *(void***)(ctx + 0x70);
    fn_8007E434((unsigned short)fn_8014FBA0(ctx, tbl[idx], p30, (MTH_tt_Vector3*)p26, (MTH_tt_Vector3*)p25, p29, p28, ctxA, f));
    return pc + 4;
}

extern "C" char* fn_80157D9C(char* pc) {
    long p4, p3, p2, p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    p4 = fn_8007E2C0();
    char* ctx = (char*)fn_8010EA98(0x14);
    void** tbl = *(void***)(ctx + 0x70);
    fn_80150318(ctx, tbl[p4], (unsigned short)p3, p2, p1);
    return pc + 4;
}

// Callers first (out of address order): fn_80157E0C is a callee of fn_80157E2C.
extern "C" char* fn_80157E2C(char* pc) {
    long p31, p30;
    p30 = fn_8007E2C0();
    p31 = fn_8007E2C0();
    char* ctx = (char*)fn_8010EA98(0x14);
    fn_8007E434(fn_80157E0C(ctx, p31, p30));
    return pc + 4;
}

extern "C" long fn_80157E0C(void* ctx, long a, long b) {
    char** tbl = *(char***)((char*)ctx + 0x70);
    char* e = tbl[a];
    return *(long*)(*(char**)(e + 0x98) + b * 0x304 + 0x140);
}

extern "C" char* fn_80157E80(char* pc) {
    long p4, p3, p2, p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    p4 = fn_8007E2C0();
    char* ctx = (char*)fn_8010EA98(0x14);
    void** tbl = *(void***)(ctx + 0x70);
    fn_80150318(ctx, tbl[p4], (unsigned short)p3, p2, p1);
    return pc + 4;
}

// Callers first (out of address order): fn_80157EF0 is a callee of fn_80157F10.
extern "C" char* fn_80157F10(char* pc) {
    long p31, p30;
    p30 = fn_8007E2C0();
    p31 = fn_8007E2C0();
    char* ctx = (char*)fn_8010EA98(0x14);
    fn_8007E434(fn_80157EF0(ctx, p31, p30));
    return pc + 4;
}

extern "C" long fn_80157EF0(void* ctx, long a, long b) {
    char** tbl = *(char***)((char*)ctx + 0x70);
    char* e = tbl[a];
    return *(long*)(*(char**)(e + 0x98) + b * 0x304 + 0x13c);
}

extern "C" char* fn_80157F64(char* pc) {
    long p30 = fn_8007E2C0();
    long p31 = fn_8007E2C0();
    char* ctx = (char*)fn_8010EA98(0x14);
    void** tbl = *(void***)(ctx + 0x70);
    ((COB*)ctx)->NavDynWallDel((COB_tt_Layer*)tbl[p31], (unsigned short)p30);
    return pc + 4;
}

// The two COB points are 8-byte values (short x, short y, float z) that the original passes BY VALUE to fn_8014872C.
extern "C" void fn_80157FBC(MTH_Obj_* self, long A, long B, long C, float f, MTH_tt_Vector3* vP, MTH_tt_Vector3* vQ) {
    MTH_CUR_RESOLVE();
    MTH_Obj_* rec;
    MTH_CUR_POP(rec);
    MTH_TrInv_ inv;
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)&inv, (const MTH_tt_TrMatrix*)fn_8006D108(self->p18, 1, 1));
    MTH_Matrix44Vec3Transform(vP, (const MTH_tt_Matrix44*)&inv, vP);
    MTH_Vec3AddEqual(vP, &inv.t);
    MTH_Matrix44Vec3Transform(vQ, (const MTH_tt_Matrix44*)&inv, vQ);
    MTH_Vec3AddEqual(vQ, &inv.t);
    COB_tt_Vector3 t2, t1;
    COB_Vec3Copy(&t2, vP);
    COB_Vec3Copy(&t1, vQ);
    fn_8014872C_v(self, B, f, (unsigned short)A, (unsigned short)C, t2, t1, rec, 0);
}

extern "C" char* fn_80158154(char* pc) {
    float f = fn_8007F238();
    MTH_tt_Vector3 v14, v8;
    fn_8008059C(&v8);
    fn_8008059C(&v14);
    long a, c, b;
    c = fn_8007E2C0();
    b = fn_8007E2EC();
    a = fn_8007E2C0();
    char* ctx = (char*)fn_8010EA98(0x14);
    fn_80157FBC((MTH_Obj_*)ctx, a, b, c, f, &v14, &v8);
    return pc + 4;
}

extern "C" char* fn_801581DC(char* pc) {
    fn_8007E434(*(unsigned short*)((char*)fn_8010EA98(0x14) + 0x6c));
    return pc + 4;
}

// Callers first (out of address order): fn_80158218 is a callee of fn_801582C8.
extern "C" char* fn_801582C8(char* pc) {
    long idx, a, c, b;
    MTH_tt_Vector3 v;
    c = fn_8007E2C0();
    fn_8008059C(&v);
    b = fn_8007E2EC();
    a = fn_8007E2C0();
    idx = fn_8007E2C0();
    char* ctx = (char*)fn_8010EA98(0x14);
    fn_8007E434(fn_80158218((MTH_Obj_*)ctx, idx, a, b, &v, c));
    return pc + 4;
}

extern "C" long fn_80158218(MTH_Obj_* self, long idx, long a, long b, MTH_tt_Vector3* v, long c) {
    MTH_TrInv_ inv;
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)&inv, (const MTH_tt_TrMatrix*)fn_8006D108(self->p18, 1, 1));
    MTH_Matrix44Vec3Transform(v, (const MTH_tt_Matrix44*)&inv, v);
    MTH_Vec3AddEqual(v, &inv.t);
    MTH_tt_Vector3 tmp = *v;
    void** tbl = *(void***)((char*)self + 0x70);
    return fn_801455B0(self, tbl[idx], c, &tmp, a, b);
}

// Callers first (out of address order): fn_80158340 is a callee of fn_801583C8.
extern "C" char* fn_801583C8(char* pc) {
    float f31, f30;
    f30 = fn_8007F238();
    f31 = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    char* ctx = (char*)fn_8010EA98(0x14);
    fn_80158340((MTH_Obj_*)ctx, f31, v, f30);
    return pc + 4;
}

extern "C" void fn_80158340(MTH_Obj_* self, float x, MTH_tt_Vector3* v, float y) {
    MTH_TrInv_ inv;
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)&inv, (const MTH_tt_TrMatrix*)fn_8006D108(self->p18, 1, 1));
    MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)(lbl_804B2AF0 + 0x4d0), (const MTH_tt_Matrix44*)&inv, v);
    MTH_Vec3AddEqual((MTH_tt_Vector3*)(lbl_804B2AF0 + 0x4d0), &inv.t);
    *(float*)(lbl_804B2AF0 + 0x4dc) = x;
    *(float*)(lbl_804B2AF0 + 0x4e0) = y;
}
