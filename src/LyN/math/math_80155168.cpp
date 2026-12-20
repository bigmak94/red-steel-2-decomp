// Engine math natives (0x80155168-0x801567C4): VM natives around the "current record" pair at lbl_8054DDF0
// (cur +0x2380C, next +0x23810), the matrix/vector helpers that transform a point by an object's inverse
// transform, and the record-table lookups (sub-object vertex indices, stride 0x18 / 0x1C tables).
#include "LyN/lyn.h"

// Context view at lbl_8054DDF0 + 0x20000 (fields at 0x3804 / 0x380C / 0x3810 of that view).
struct MTH_CtxB_ { char pad0[0x3804]; char* p3804; unsigned long pad3808; unsigned long cur; unsigned long next; };
struct MTH_Uni_ { char pad0[0xc]; char* p0c; };
struct MTH_Sub_ { char pad0[0x24]; long count; char* verts; char pad1[0x5c - 0x2c]; long f5c; char* table; char pad2[0x6c - 0x64]; char* p6c; };
struct MTH_Obj_ { char pad0[0x18]; char* p18; char pad1[0x24 - 0x1c]; MTH_Sub_* p24; };
struct MTH_TrInv_ { char m[0x80]; MTH_tt_Vector3 t; char pad[4]; };
struct MTH_Ent_ { char pad0[8]; char* p8; };
struct MTH_Rec_ { unsigned long a; unsigned long b; unsigned long c; unsigned short ca; unsigned short cb; unsigned short cc; char pad[0x1c - 0x12]; };
struct MTH_Ent4_ { char pad0[4]; char* p4; };

struct MTH_tt_TrMatrix;
extern char* lbl_8054DDF0;                                 // current record context
extern void* lbl_8054DD84;                                     // universe
extern char lbl_804A807C[0x10];                                // heap object
extern char** lbl_8054DE1C;                                    // pointer stack table
extern char* lbl_8054DE20;                                     // pointer stack top
extern long lbl_8054DE24;                                      // pointer stack count
extern unsigned long lbl_8054DF28;                                      // flag word

extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" long fn_8007E2C0();                                 // VM pop long
extern "C" long fn_8007E2EC();                                 // VM pop long (other stack)
extern "C" MTH_tt_Vector3* fn_8007E678();                      // VM pop vector pointer
extern "C" void fn_8008059C(MTH_tt_Vector3* out);              // VM pop vector copy
extern "C" void fn_8007E434(long v);                           // VM push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                // VM push vector
extern "C" char* fn_8006D108(void* self, long a, long b);      // object transform record
extern "C" void fn_8001594C(MTH_tt_Vector3* v);
extern "C" char* fn_8001CBD8(void* heap, long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_80155A54(void* dst);
extern "C" long fn_8015AFE8(long a, unsigned char b, long c, unsigned char d, long e, long f, long g);
extern "C" long fn_8015B270(MTH_Obj_* o, long a1, long a2, long a3, MTH_tt_Vector3* c4, long a5, MTH_tt_Vector3* c6);
extern "C" long fn_8015BA20(MTH_Obj_* o, long a1, long a2, long a3, MTH_tt_Vector3* c);
extern "C" long fn_8015BECC(MTH_Obj_* o, long a1, long a2, long a3, MTH_tt_Vector3* c, long n, char* arr, void* x);
extern "C" long fn_8015C8EC(MTH_Obj_* o, long a1, MTH_tt_Vector3* c, void* a3);
extern "C" long fn_8015ABC8(long a, MTH_tt_Vector3* b, long c, MTH_tt_Vector3* d, long e);
extern "C" long fn_8015D4A4(long a, long b, long c, long d);
extern "C" long fn_80139D84(long a, long b, long c);
extern "C" long fn_80139D8C(long a, long b, long c);
extern "C" long fn_800F0E20(void* ctx);

void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* dst, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* src);
void MTH_Vec3AddEqual(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);

struct K3D_geometric { void ProximityComputeFast(); };

#define MTH_CTX ((MTH_CtxB_*)(lbl_8054DDF0 + 0x20000))

// Resolve the record at cur (bit 0: a table reference; bit 16 picks the universe sub-table).
#define MTH_CUR_RESOLVE() \
    do { \
        unsigned long v_ = MTH_CTX->cur; \
        if (v_ & 1) { \
            if (v_ & 0x10000) { \
                MTH_Uni_* u_ = (MTH_Uni_*)lbl_8054DD84; \
                MTH_CTX->cur = fn_80076DE4(u_, u_->p0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
            } else { \
                MTH_CTX->cur = fn_80076DE4(lbl_8054DD84, MTH_CTX->p3804 + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
            } \
        } \
    } while (0)

// Take the current record (cur = next).
#define MTH_CUR_POP(dst) \
    do { \
        dst = MTH_CTX->cur; \
        MTH_CTX->cur = MTH_CTX->next; \
    } while (0)

// Inverse-transform a point through the object's transform record (matrix + translation at +0x80).
#define MTH_OBJ_TR_INV(obj, tr) \
    do { \
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)&(tr), (const MTH_tt_TrMatrix*)fn_8006D108((obj)->p18, 1, 1)); \
    } while (0)

// The callees take the two positions through pointers to copies made by the caller (the original passed them by value).
inline long MTH_NavSearchA(MTH_Obj_* o, long a1, long a2, long a3, MTH_tt_Vector3 c4, long a5, MTH_tt_Vector3 c6) {
    return fn_8015B270(o, a1, a2, a3, &c4, a5, &c6);
}
inline long MTH_NavSearchB(MTH_Obj_* o, long a1, long a2, long a3, MTH_tt_Vector3 c) {
    return fn_8015BA20(o, a1, a2, a3, &c);
}

extern "C" char* fn_80155168(char* pc) {
    unsigned long t;
    long p2, p1, p3;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    p1 = fn_8007E2EC();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    fn_8007E434(fn_8015D4A4(t, p3, p2, p1));
    return pc + 4;
}

extern "C" char* fn_8015525C(char* pc) {
    unsigned long t;
    long p1, p2, p3;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    fn_8007E434(fn_8015AFE8(t, p3, p3 >> 8, p2, p2 >> 8, p1, -1) == 0);
    return pc + 4;
}

extern "C" char* fn_80155368(char* pc) {
    unsigned long t;
    long p2, p1, p3, p4;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    p4 = fn_8007E2C0();
    fn_8007E434(fn_8015AFE8(t, p4, p4 >> 8, p3, p3 >> 8, p2, p1));
    return pc + 4;
}

extern "C" long fn_80155474(MTH_Obj_* o, long a1, long a2, long a3, MTH_tt_Vector3* v4, long a5, MTH_tt_Vector3* v6) {
    MTH_TrInv_ tm;
    MTH_OBJ_TR_INV(o, tm);
    MTH_Matrix44Vec3Transform(v4, (const MTH_tt_Matrix44*)&tm, v4);
    MTH_Vec3AddEqual(v4, &tm.t);
    MTH_Matrix44Vec3Transform(v6, (const MTH_tt_Matrix44*)&tm, v6);
    MTH_Vec3AddEqual(v6, &tm.t);
    return MTH_NavSearchA(o, a1, a2, a3, *v4, a5, *v6);
}

extern "C" char* fn_80155558(char* pc) {
    unsigned long t;
    MTH_tt_Vector3 b, a;
    long p29, p28, p27, p4;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    fn_8008059C(&a);
    p28 = fn_8007E2C0();
    fn_8008059C(&b);
    p29 = fn_8007E2C0();
    p27 = fn_8007E2C0();
    p4 = fn_8007E2EC();
    fn_8007E434(fn_80155474((MTH_Obj_*)t, p4, p27, p29, &b, p28, &a));
    return pc + 4;
}

extern "C" long fn_80155670(MTH_Obj_* o, long a1, long a2, long a3, MTH_tt_Vector3* v) {
    MTH_TrInv_ tm;
    MTH_OBJ_TR_INV(o, tm);
    MTH_Matrix44Vec3Transform(v, (const MTH_tt_Matrix44*)&tm, v);
    MTH_Vec3AddEqual(v, &tm.t);
    return MTH_NavSearchB(o, a1, a2, a3, *v);
}

extern "C" char* fn_80155710(char* pc) {
    unsigned long t;
    MTH_tt_Vector3 a;
    long p1, p2;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    fn_8008059C(&a);
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    fn_8007E434(fn_80155670((MTH_Obj_*)t, fn_8007E2EC(), p2, p1, &a));
    return pc + 4;
}

extern "C" long fn_80155810(MTH_Obj_* o, long a1, long a2, long a3, MTH_tt_Vector3* v4, long n, MTH_tt_Vector3* src, void* a7) {
    MTH_TrInv_ tm;
    long off;
    MTH_tt_Vector3* d;
    long i;
    char* arr;
    arr = fn_8001CBD8(lbl_804A807C, n * 0xC);
    MTH_OBJ_TR_INV(o, tm);
    MTH_Matrix44Vec3Transform(v4, (const MTH_tt_Matrix44*)&tm, v4);
    MTH_Vec3AddEqual(v4, &tm.t);
    for (i = 0, off = 0; i < n; i++, off += 0xC) {
        d = (MTH_tt_Vector3*)(arr + off);
        MTH_Matrix44Vec3Transform(d, (const MTH_tt_Matrix44*)&tm, (MTH_tt_Vector3*)((char*)src + off));
        MTH_Vec3AddEqual(d, &tm.t);
    }
    MTH_tt_Vector3 c = *v4;
    long r = fn_8015BECC(o, a1, a2, a3, &c, n, arr, a7);
    fn_800403C4(lbl_804A807C, arr);
    return r;
}

extern "C" char* fn_80155930(char* pc) {
    unsigned long t;
    char saved[0x54];
    MTH_tt_Vector3 a;
    long p29, p28, p27;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    fn_80155A54(saved);
    MTH_tt_Vector3* pv = fn_8007E678();
    p27 = fn_8007E2C0();
    fn_8008059C(&a);
    p28 = fn_8007E2C0();
    p29 = fn_8007E2C0();
    fn_8007E434(fn_80155810((MTH_Obj_*)t, fn_8007E2EC(), p29, p28, &a, p27, pv, saved));
    return pc + 4;
}

extern "C" void* fn_80155A54(void* dst) {
    char* top = lbl_8054DE20;
    lbl_8054DE20 = top - 0x54;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    return memcpy(dst, lbl_8054DE1C[n], 0x54);
}

extern "C" long fn_80155A80(MTH_Obj_* o, long a1, MTH_tt_Vector3* v, void* a3) {
    MTH_TrInv_ tm;
    MTH_OBJ_TR_INV(o, tm);
    MTH_Matrix44Vec3Transform(v, (const MTH_tt_Matrix44*)&tm, v);
    MTH_Vec3AddEqual(v, &tm.t);
    MTH_tt_Vector3 c = *v;
    return fn_8015C8EC(o, a1, &c, a3);
}

extern "C" char* fn_80155B18(char* pc) {
    unsigned long t;
    char saved[0x54];
    MTH_tt_Vector3 a;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    fn_80155A54(saved);
    fn_8008059C(&a);
    long p = fn_8007E2C0();
    fn_8007E434(fn_80155A80((MTH_Obj_*)t, p, &a, saved));
    return pc + 4;
}

extern "C" char* fn_80155C0C(char* pc) {
    unsigned long t;
    long p3, p1;
    MTH_tt_Vector3* v2;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    p1 = fn_8007E2EC();
    v2 = fn_8007E678();
    p3 = fn_8007E2EC();
    fn_8007E434(fn_8015ABC8(t, fn_8007E678(), p3, v2, p1));
    return pc + 4;
}

extern "C" char* fn_80155D0C(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    lbl_8054DF28 |= b;
    lbl_8054DF28 &= ~a;
    return pc + 4;
}

// Copy the three vertices of a sub-object triangle (table entry, sub-index) into u1..u3.
// Triangle record: three vertex indices (stride 0xC); table entry (stride 0x18) holds the triangle array at +8.
struct MTH_Tri_ { unsigned short a, b, c; unsigned short pad[3]; };
struct MTH_TriEnt_ { char pad0[8]; MTH_Tri_* tris; char pad1[0x18 - 0xc]; };
extern "C" void fn_80155D58(MTH_Obj_* o, long idx, MTH_tt_Vector3* u1, MTH_tt_Vector3* u2, MTH_tt_Vector3* u3) {
    MTH_TriEnt_* e = &((MTH_TriEnt_*)o->p24->table)[(unsigned char)idx];
    MTH_tt_Vector3* v = (MTH_tt_Vector3*)o->p24->verts;
    long i = idx >> 8;
    MTH_M_VecCopy(u1, &v[e->tris[i].a]);
    MTH_M_VecCopy(u2, &v[e->tris[i].b]);
    MTH_M_VecCopy(u3, &v[e->tris[i].c]);
}

extern "C" char* fn_80155DD8(char* pc) {
    unsigned long t;
    MTH_tt_Vector3 *v1, *v2, *v3;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    v3 = fn_8007E678();
    v2 = fn_8007E678();
    v1 = fn_8007E678();
    fn_80155D58((MTH_Obj_*)t, fn_8007E2C0(), v1, v2, v3);
    return pc + 4;
}

// Same triangle copy as fn_80155D58, then the three vertices go through the object's transform (one record each).
extern "C" void fn_80155ED4(MTH_Obj_* o, long arg1, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, MTH_tt_Vector3* v3) {
    MTH_TriEnt_* e = &((MTH_TriEnt_*)o->p24->table)[(unsigned char)arg1];
    MTH_tt_Vector3* v = (MTH_tt_Vector3*)o->p24->verts;
    long i = arg1 >> 8;
    MTH_M_VecCopy(v1, &v[e->tris[i].a]);
    MTH_M_VecCopy(v2, &v[e->tris[i].b]);
    MTH_M_VecCopy(v3, &v[e->tris[i].c]);
    char* m1 = fn_8006D108(o->p18, 1, 1);
    MTH_Matrix44Vec3Transform(v1, (const MTH_tt_Matrix44*)m1, v1);
    MTH_Vec3AddEqual(v1, (const MTH_tt_Vector3*)(m1 + 0x80));
    char* m2 = fn_8006D108(o->p18, 1, 1);
    MTH_Matrix44Vec3Transform(v2, (const MTH_tt_Matrix44*)m2, v2);
    MTH_Vec3AddEqual(v2, (const MTH_tt_Vector3*)(m2 + 0x80));
    char* m3 = fn_8006D108(o->p18, 1, 1);
    MTH_Matrix44Vec3Transform(v3, (const MTH_tt_Matrix44*)m3, v3);
    MTH_Vec3AddEqual(v3, (const MTH_tt_Vector3*)(m3 + 0x80));
}

extern "C" char* fn_8015601C(char* pc) {
    unsigned long t;
    MTH_tt_Vector3 *v1, *v2, *v3;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    v3 = fn_8007E678();
    v2 = fn_8007E678();
    v1 = fn_8007E678();
    fn_80155ED4((MTH_Obj_*)t, fn_8007E2C0(), v1, v2, v3);
    return pc + 4;
}

// Records with three vertex-group references; returns how many of the three are valid.
#define MTH_REC_AT(o, idx) ((MTH_Rec_*)(((MTH_Ent4_*)((o)->p24->p6c + ((unsigned char)(idx) << 3)))->p4 + ((idx) >> 8) * 0x1C))
// NONMATCHING: 97.8% the target computes idx >> 8 before (unsigned char)idx (r0/r6 swapped)
extern "C" long fn_80156118(MTH_Obj_* o, long idx, long* o1, long* o2, long* o3) {
    if (o->p24->p6c == 0) {
        ((K3D_geometric*)o->p24)->ProximityComputeFast();
    }
    long n = 0;
    unsigned long v = MTH_REC_AT(o, idx)->a;
    if (v == -1) {
        *o1 = -1;
    } else {
        *o1 = v << 8;
        n = 1;
        *o1 = (v << 8) | (unsigned char)MTH_REC_AT(o, idx)->ca;
    }
    v = MTH_REC_AT(o, idx)->b;
    if (v == -1) {
        *o2 = -1;
    } else {
        *o2 = v << 8;
        n += 1;
        *o2 = (v << 8) | (unsigned char)MTH_REC_AT(o, idx)->cb;
    }
    v = MTH_REC_AT(o, idx)->c;
    if (v == -1) {
        *o3 = -1;
        return n;
    }
    *o3 = v << 8;
    *o3 = (v << 8) | (unsigned char)MTH_REC_AT(o, idx)->cc;
    return n + 1;
}

extern "C" char* fn_80156298(char* pc) {
    unsigned long t;
    long *p1, *p2, *p3;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    p3 = (long*)fn_8007E2EC();
    p2 = (long*)fn_8007E2EC();
    p1 = (long*)fn_8007E2EC();
    fn_8007E434(fn_80156118((MTH_Obj_*)t, fn_8007E2C0(), p1, p2, p3));
    return pc + 4;
}

extern "C" char* fn_80156398(char* pc) {
    unsigned long t;
    MTH_CUR_RESOLVE();
    MTH_CtxB_* c = MTH_CTX;
    t = c->cur;
    c->cur = c->next;
    long p = fn_800F0E20(c);
    fn_80139D84(t, fn_8007E2C0(), p);
    return pc + 4;
}

extern "C" char* fn_8015647C(char* pc) {
    unsigned long t;
    MTH_CUR_RESOLVE();
    MTH_CtxB_* c = MTH_CTX;
    t = c->cur;
    c->cur = c->next;
    long p = fn_800F0E20(c);
    fn_8007E434(fn_80139D8C(t, fn_8007E2C0(), p));
    return pc + 4;
}

extern "C" char* fn_80156564(char* pc) {
    unsigned long t;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    fn_8007E434(((MTH_Obj_*)t)->p24->f5c);
    return pc + 4;
}

extern "C" void fn_80156638(MTH_Obj_* o, long idx, MTH_tt_Vector3* out) {
    MTH_Sub_* s = o->p24;
    if (s != 0 && idx >= 0 && idx < s->count) {
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)(s->verts + idx * 12));
        char* m = fn_8006D108(o->p18, 1, 1);
        MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)m, out);
        MTH_Vec3AddEqual(out, (const MTH_tt_Vector3*)(m + 0x80));
        return;
    }
    fn_8001594C(out);
}

extern "C" char* fn_801566E0(char* pc) {
    unsigned long t;
    MTH_tt_Vector3 a;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(t);
    fn_80156638((MTH_Obj_*)t, fn_8007E2C0(), &a);
    fn_8007F080(&a);
    return pc + 4;
}
