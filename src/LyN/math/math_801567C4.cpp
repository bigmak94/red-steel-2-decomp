// Engine math natives (0x801567C4-0x801577E8): VM pop/push of vectors and longs around the
// "current record" pair at lbl_8054DDF0 (cur +0x2380C, next +0x23810), record lookups in a
// stride-0x18 table, and matrix transforms through the record's matrix at +0x18.
#include "LyN/lyn.h"

struct MTH_Ctx_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };
struct MTH_Uni_ { char pad0[0xc]; char* p0c; };
struct MTH_Tbl_ { char pad0[0xc]; char* p0c; char pad1[0x18 - 0x10]; };
struct MTH_Sub_ { char pad0[0x24]; long count; char* verts; char pad1[0x60 - 0x2c]; char* table; };
struct MTH_Obj_ { char pad0[0x18]; char* p18; char pad1[0x24 - 0x1c]; MTH_Sub_* p24; };
struct MTH_TrInv_ { char m[0x80]; MTH_tt_Vector3 t; };

struct MTH_tt_TrMatrix;
extern void* lbl_8054DDF0;                                     // current record context
extern void* lbl_8054DD84;                                     // universe
extern char lbl_804B2AF0[0x4E8];                               // engine float/long state

extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" long fn_8007E2C0();                                 // VM pop long
extern "C" long fn_8007E2EC();                                 // VM pop long (other stack)
extern "C" float fn_8007F238();                                // VM pop float
extern "C" MTH_tt_Vector3* fn_8007E678();                      // VM pop vector pointer
extern "C" void fn_8008059C(MTH_tt_Vector3* out);              // VM pop vector copy
extern "C" void fn_8007E434(long v);                           // VM push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                // VM push vector
extern "C" char* fn_8006D108(void* self, long a, long b);      // record matrix lookup
extern "C" long fn_8010EA98(long a);
extern "C" void fn_8015CDF0(long a, long b);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);
extern "C" void fn_8024B15C(MTH_Sub_* s, unsigned char kind, long mode, long p6, long p7, long p8, long p9, long p10, float f);
extern "C" void fn_8024B29C(MTH_Sub_* s, unsigned char kind, long mode);
extern "C" long fn_8024B314(MTH_Sub_* s, unsigned char kind, long mode);
extern "C" long fn_8024B358(MTH_Sub_* s, unsigned char kind, long mode);
extern "C" long fn_8024B39C(MTH_Sub_* s, unsigned char kind, long mode);
extern "C" void fn_8015A248(COB* self, long layer, long tri, unsigned long p6, unsigned long p7,
                            unsigned long* o8, unsigned long* o9, unsigned long* o10);
extern "C" void fn_8015A6B0(COB* self, long layer, long tri, MTH_tt_Vector3* p, MTH_tt_Vector3* out);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* dst, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* src);
void MTH_Vec3AddEqual(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);

#define MTH_CTX ((MTH_Ctx_*)lbl_8054DDF0)

// Paired-single vector copy (hand-written asm in the original; plain C: *d = *s, three floats). Same code as
// MTH_M_VecCopy, but the three source-pointer registers are declared once at the top of the function
// (MTH_VC_DECL): the original keeps them in lower scratch registers than the base pointer of the table they
// are read from, which a register declared inside each copy does not reproduce.
#define MTH_VC_DECL() register const MTH_tt_Vector3 *vc_s1_, *vc_s2_, *vc_s3_;
#define MTH_VC(n, d, s) { \
    register MTH_tt_Vector3* vc_d_ = (d); vc_s##n##_ = (s); \
    asm { psq_l f0, 0(vc_s##n##_), 0, 0; psq_st f0, 0(vc_d_), 0, 0; psq_l f0, 8(vc_s##n##_), 1, 0; psq_st f0, 8(vc_d_), 1, 0 } }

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

extern "C" void fn_801567C4(MTH_Obj_* self, long idx, MTH_tt_Vector3* out) {
    MTH_Sub_* s = self->p24;
    if (s != 0 && idx >= 0 && idx < s->count) {
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)(s->verts + idx * 12));
        return;
    }
    return fn_8001594C(out);
}

extern "C" char* fn_80156810(char* pc) {
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    long idx = fn_8007E2C0();
    MTH_tt_Vector3 tmp;
    fn_801567C4(rec, idx, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

extern "C" char* fn_801568F4(char* pc) {
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    long idx = fn_8007E2C0();
    fn_8007E434(*(long*)(rec->p24->table + idx * 0x18));
    return pc + 4;
}

extern "C" char* fn_801569D4(char* pc) {
    long a = fn_8007E2EC();
    long b = fn_8007E2EC();
    fn_8015CDF0(b, a);
    return pc + 4;
}

extern "C" char* fn_80156A14(char* pc) {
    float f = fn_8007F238();
    *(float*)(lbl_804B2AF0 + 0x18) = f * f;
    return pc + 4;
}

extern "C" char* fn_80156A54(char* pc) {
    float f = fn_8007F238();
    *(float*)(lbl_804B2AF0 + 0x14) = f * f;
    return pc + 4;
}

extern "C" char* fn_80156A94(char* pc) {
    float f = fn_8007F238();
    *(float*)(lbl_804B2AF0 + 0x4CC) = f;
    return pc + 4;
}

extern "C" char* fn_80156AD0(char* pc) {
    *(long*)(lbl_804B2AF0 + 0x4C4) = fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_80156B0C(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    *(long*)(lbl_804B2AF0 + 0x4) = b;
    *(long*)(lbl_804B2AF0 + 0x8) = a;
    return pc + 4;
}

extern "C" char* fn_80156B54(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    *(long*)(lbl_804B2AF0 + 0xC) = b;
    *(long*)(lbl_804B2AF0 + 0x10) = a;
    return pc + 4;
}

// Locals declared in the target's register order (rec last), assigned in pop order.
extern "C" char* fn_80156B9C(char* pc) {
    float f;
    long pd, pc3, pb, pa, ea, pe;
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    f = fn_8007F238();
    pa = fn_8007E2C0();
    pb = fn_8007E2C0();
    ea = fn_8010EA98(0);
    pc3 = fn_8007E2C0();
    pd = fn_8007E2C0();
    pe = fn_8007E2C0();
    fn_8024B15C(rec->p24, (unsigned char)pe, pe >> 8, pd, pc3, ea, pb, pa, f);
    return pc + 4;
}

extern "C" char* fn_80156CD0(char* pc) {
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    long v = fn_8007E2C0();
    fn_8024B29C(rec->p24, (unsigned char)v, v >> 8);
    return pc + 4;
}

extern "C" char* fn_80156DB0(char* pc) {
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    long v = fn_8007E2C0();
    fn_8007E434(fn_8024B314(rec->p24, (unsigned char)v, v >> 8));
    return pc + 4;
}

extern "C" char* fn_80156E94(char* pc) {
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    long v = fn_8007E2C0();
    fn_8007E434(fn_8024B358(rec->p24, (unsigned char)v, v >> 8));
    return pc + 4;
}

extern "C" char* fn_80156F78(char* pc) {
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    long v = fn_8007E2C0();
    fn_8007E434(fn_8024B39C(rec->p24, (unsigned char)v, v >> 8));
    return pc + 4;
}

extern "C" char* fn_8015705C(char* pc) {
    *(float*)(lbl_804B2AF0 + 0x4C0) = fn_8007F238();
    return pc + 4;
}

extern "C" char* fn_80157098(char* pc) {
    *(float*)(lbl_804B2AF0 + 0x4C8) = fn_8007F238();
    return pc + 4;
}

// Copy three indexed vectors out of the record and transform each by its matrix (+0x18 record).
// The three source-pointer registers of the copies are declared once at the top (MTH_VC_DECL).
extern "C" void fn_801570D4(MTH_Obj_* self, long A, long B, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, MTH_tt_Vector3* v3) {
    unsigned long i1, i2, i3;
    MTH_VC_DECL();
    fn_8015A248((COB*)self, A & 0xff, A >> 8, B & 0xff, B >> 8, &i1, &i2, &i3);
    char* verts = self->p24->verts;
    MTH_VC(1, v1, (MTH_tt_Vector3*)(verts + i1 * 12));
    MTH_VC(2, v2, (MTH_tt_Vector3*)(verts + i2 * 12));
    MTH_VC(3, v3, (MTH_tt_Vector3*)(verts + i3 * 12));
    MTH_tt_Matrix44* m1 = (MTH_tt_Matrix44*)fn_8006D108(self->p18, 1, 1);
    MTH_Matrix44Vec3Transform(v1, m1, v1);
    MTH_Vec3AddEqual(v1, (MTH_tt_Vector3*)((char*)m1 + 0x80));
    MTH_tt_Matrix44* m2 = (MTH_tt_Matrix44*)fn_8006D108(self->p18, 1, 1);
    MTH_Matrix44Vec3Transform(v2, m2, v2);
    MTH_Vec3AddEqual(v2, (MTH_tt_Vector3*)((char*)m2 + 0x80));
    MTH_tt_Matrix44* m3 = (MTH_tt_Matrix44*)fn_8006D108(self->p18, 1, 1);
    MTH_Matrix44Vec3Transform(v3, m3, v3);
    MTH_Vec3AddEqual(v3, (MTH_tt_Vector3*)((char*)m3 + 0x80));
}

// Locals declared in reverse pop order (the target keeps the first vector in the lowest saved register).
extern "C" char* fn_80157220(char* pc) {
    MTH_Obj_* rec;
    long int1, int2;
    MTH_tt_Vector3 *vec3, *vec2, *vec1;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    vec1 = fn_8007E678();
    vec2 = fn_8007E678();
    vec3 = fn_8007E678();
    int1 = fn_8007E2C0();
    int2 = fn_8007E2C0();
    fn_801570D4(rec, int2, int1, vec3, vec2, vec1);
    return pc + 4;
}

// Same as fn_801570D4 without the transform: copies the three indexed vectors out.
// The three source-pointer registers of the copies are declared once at the top (MTH_VC_DECL).
extern "C" void fn_80157328(MTH_Obj_* self, long A, long B, MTH_tt_Vector3* p6, MTH_tt_Vector3* p7, MTH_tt_Vector3* p8) {
    unsigned long i1, i2, i3;
    MTH_VC_DECL();
    fn_8015A248((COB*)self, A & 0xff, A >> 8, B & 0xff, B >> 8, &i1, &i2, &i3);
    char* verts = self->p24->verts;
    MTH_VC(1, p7, (MTH_tt_Vector3*)(verts + i1 * 12));
    MTH_VC(2, p6, (MTH_tt_Vector3*)(verts + i2 * 12));
    MTH_VC(3, p8, (MTH_tt_Vector3*)(verts + i3 * 12));
}

// Locals declared in reverse pop order (the target keeps the first vector in the lowest saved register).
extern "C" char* fn_801573E4(char* pc) {
    MTH_Obj_* rec;
    long int1, int2;
    MTH_tt_Vector3 *vec3, *vec2, *vec1;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    vec1 = fn_8007E678();
    vec2 = fn_8007E678();
    vec3 = fn_8007E678();
    int1 = fn_8007E2C0();
    int2 = fn_8007E2C0();
    fn_80157328(rec, int2, int1, vec3, vec2, vec1);
    return pc + 4;
}

extern "C" char* fn_801574EC(char* pc) {
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    MTH_tt_Vector3 in;
    fn_8008059C(&in);
    long sel = fn_8007E2C0();
    MTH_tt_Vector3 out;
    fn_8015A6B0((COB*)rec, (unsigned char)sel, sel >> 8, &in, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// Transform the indexed vector by the record's (table 0x60, stride 0x18) entry matrix.
extern "C" void fn_801575E4(MTH_Obj_* self, long A, MTH_tt_Vector3* v) {
    MTH_Tbl_* t = (MTH_Tbl_*)(self->p24->table + (unsigned char)A * 0x18);
    MTH_tt_Vector3* src = (MTH_tt_Vector3*)(t->p0c + (A >> 8) * 12);
    MTH_tt_Matrix44* m = (MTH_tt_Matrix44*)fn_8006D108(self->p18, 1, 1);
    MTH_Matrix44Vec3Transform(v, m, src);
}

extern "C" char* fn_80157650(char* pc) {
    MTH_Obj_* rec;
    MTH_CUR_RESOLVE();
    MTH_CUR_POP(rec);
    long A = fn_8007E2C0();
    MTH_tt_Vector3 tmp;
    fn_801575E4(rec, A, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// Inverse-transform v by the record matrix (translation fixed up), then remap through fn_8015A6B0.
extern "C" void fn_80157734(MTH_Obj_* self, long A, MTH_tt_Vector3* v, MTH_tt_Vector3* out) {
    MTH_TrInv_ inv;
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)&inv, (const MTH_tt_TrMatrix*)fn_8006D108(self->p18, 1, 1));
    MTH_Matrix44Vec3Transform(v, (const MTH_tt_Matrix44*)&inv, v);
    MTH_Vec3AddEqual(v, &inv.t);
    fn_8015A6B0((COB*)self, A & 0xff, A >> 8, v, out);
    MTH_tt_Matrix44* m = (MTH_tt_Matrix44*)fn_8006D108(self->p18, 1, 1);
    MTH_Matrix44Vec3Transform(out, m, out);
    MTH_Vec3AddEqual(out, (MTH_tt_Vector3*)((char*)m + 0x80));
}
