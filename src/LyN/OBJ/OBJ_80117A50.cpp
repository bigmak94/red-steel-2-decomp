// Script API: OBJ matrix / position natives and their _C functions (0x80117A50-0x801181DC).
#include "LyN/lyn.h"

// World matrix of an object (0x90 bytes). Rotation vectors at 0x40/0x50/0x60, a 4th vector at 0x70, position at 0x80.
struct MTH_tt_TrMatrix {
    char pad0[0x40];  MTH_tt_Vector3 horizon;
    char pad1[4];     MTH_tt_Vector3 sight;
    char pad2[4];     MTH_tt_Vector3 banking;
    char pad3[4];     MTH_tt_Vector3 v70;
    char pad4[4];     MTH_tt_Vector3 pos;
    char pad5[4];
};

struct OBJ_Sub { char pad0[0xc]; MTH_tt_TrMatrix* mtx; };

struct OBJ {
    char pad0[8];
    OBJ_Sub* f8;
    char pad1[4];
    unsigned long f10;               // bit 0x1000: set by the position-old setter
    unsigned long f14;               // bit 0x100: old position valid, bit 0x800: re-apply matrix
    unsigned long f18;               // bit 0x1: dirty flag
    char pad2[0x74];
    void* f90;                       // visibility object (vtable at +4)
    MTH_tt_TrMatrix* pt_GetMatrixOld();
    MTH_tt_TrMatrix* pt_GetMatrixInit();
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
    void SetMatrixScale(const MTH_tt_Matrix44* m, unsigned long a, unsigned long b);
    void SetMatrixTranslation(const MTH_tt_Vector3* v, unsigned long a, unsigned long b);
    void SetLocalMatrixTranslation(const MTH_tt_Vector3* v);
    void RestoreMatrixFromInit();
};

extern "C" OBJ* fn_800817F0();                                                   // pop OBJ*
extern "C" OBJ* fn_80090490();                                                   // pop OBJ*
extern "C" MTH_tt_Vector3* fn_8007E678();                                        // pop vector*
extern "C" MTH_tt_Matrix44* fn_800EB850();                                       // pop matrix*
extern "C" void fn_8008059C(MTH_tt_Vector3* out);                                // pop vector into out
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                                  // push vector
extern "C" void fn_8007E434(long v);                                             // push long
extern "C" void fn_80080290(MTH_tt_Matrix44* m);                                 // push matrix
extern "C" MTH_tt_TrMatrix* fn_8006D108(OBJ* obj, long, long);                   // world matrix of an object
extern "C" void fn_80036C04(MTH_tt_TrMatrix* out, const MTH_tt_Matrix44* in);    // matrix44 -> TrMatrix
extern "C" void fn_8003A818(MTH_tt_Matrix44* out, const MTH_tt_TrMatrix* in);    // TrMatrix -> matrix44
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b);   // out = a - b
void MTH_Matrix44SetExtra(MTH_tt_Matrix44* m);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* in);
extern long lbl_8054E190;                                                        // visibility argument
extern char lbl_804C1A18[0xF8];                                                  // visibility data

void OBJ_MatrixSetM44_C(OBJ* obj, MTH_tt_Matrix44* m) {
    MTH_tt_TrMatrix tm;
    fn_80036C04(&tm, m);
    obj->SetMatrix(&tm, 1, 1);
}

extern "C" char* fn_80117A94(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Matrix44* m = fn_800EB850();
    OBJ_MatrixSetM44_C(obj, m);
    return pc + 4;
}

void OBJ_ScaleGetM44_C(OBJ* obj, MTH_tt_Matrix44* out) {
    fn_8003A818(out, fn_8006D108(obj, 1, 1));
}

extern "C" char* fn_80117B2C(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Matrix44 m;
    OBJ_ScaleGetM44_C(obj, &m);
    fn_80080290(&m);
    return pc + 4;
}

extern "C" char* fn_80117B7C(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Matrix44* m = fn_800EB850();
    obj->SetMatrixScale(m, 1, 1);
    return pc + 4;
}

extern "C" void fn_80117BC8(OBJ* obj, MTH_tt_Vector3* out) {
    MTH_tt_TrMatrix* m;
    if (obj->f8) m = obj->f8->mtx;
    else m = 0;
    MTH_M_VecCopy(out, &m->pos);
}

extern "C" char* fn_80117BF4(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    fn_80117BC8(obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out) {
    MTH_tt_TrMatrix* m = fn_8006D108(obj, 1, 1);
    MTH_M_VecCopy(out, &m->pos);
}

extern "C" char* fn_80117C78(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    OBJ_PosGet_C(obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

void OBJ_OldPosGet_C(OBJ* obj, MTH_tt_Vector3* out) {
    MTH_tt_TrMatrix* m = obj->pt_GetMatrixOld();
    MTH_M_VecCopy(out, &m->pos);
}

extern "C" char* fn_80117CF4(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    OBJ_OldPosGet_C(obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_80117D34(OBJ* obj, MTH_tt_Vector3* v) {
    if (obj->f14 & 0x100) {
        MTH_tt_TrMatrix* m = obj->pt_GetMatrixOld();
        m->pos.x = v->x;
        m->pos.y = v->y;
        m->pos.z = v->z;
        obj->f10 |= 0x1000;
    }
}

extern "C" char* fn_80117DA0(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    fn_8008059C(&v);
    fn_80117D34(obj, &v);
    return pc + 4;
}

// Visibility object held at OBJ+0x90: one data word, then the vtable pointer at +4.
class OBJ_VisTester {
public:
    char p0[4];
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8();
    virtual long IsVisible(MTH_tt_TrMatrix* m, long view, char* data, float vis, float scale);   // slot +0x2C
};

long OBJ_IsVisible_C(OBJ* obj) {
    if (!obj->f90) return 0;
    MTH_tt_TrMatrix* m = fn_8006D108(obj, 1, 1);
    return ((OBJ_VisTester*)obj->f90)->IsVisible(m, lbl_8054E190, lbl_804C1A18 + 0x40, *(float*)(lbl_804C1A18 + 0xA8), 1.0f) != 0;
}

extern "C" char* fn_80117E68(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(OBJ_IsVisible_C(obj));
    return pc + 4;
}

void OBJ_PosInitGet_C(OBJ* obj, MTH_tt_Vector3* out) {
    MTH_tt_TrMatrix* m = obj->pt_GetMatrixInit();
    MTH_M_VecCopy(out, &m->pos);
}

extern "C" char* fn_80117EDC(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3 v;
    OBJ_PosInitGet_C(obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

void OBJ_RestoreInitPos_C(OBJ* obj) {
    obj->RestoreMatrixFromInit();
}

extern "C" char* fn_80117F20(char* pc) {
    OBJ* obj = fn_800817F0();
    obj->RestoreMatrixFromInit();
    return pc + 4;
}

inline MTH_tt_Vector3* OBJ_WorldPos(OBJ* o) { return &fn_8006D108(o, 1, 1)->pos; }

// NONMATCHING: 99.6% other/mopos swapped between r30 and r31 (logic verified)
// Inverse of the other object's matrix: M = transposed rotation, translation row = M * (-v70); out = M * (pos(obj) - pos(other)).
void OBJ_LocalPosGet_C(OBJ* obj, OBJ* other, MTH_tt_Vector3* out) {
    MTH_tt_Vector3 d;
    MTH_tt_Matrix44 M;
    register const MTH_tt_TrMatrix* _m;
    register MTH_tt_Matrix44* _M;
    MTH_tt_Vector3* mopos = OBJ_WorldPos(other);
    fn_80010CE0(&d, OBJ_WorldPos(obj), mopos);
    _m = fn_8006D108(other, 1, 1);
    _M = &M;
    MTH_Matrix44SetExtra(_M);
    register MTH_tt_Vector3* _t = (MTH_tt_Vector3*)M.m[3];
    // transposed rotation rows from horizon/sight/banking (paired-single merges, as in the target),
    // -v70 into the translation row of M
    asm {
        psq_l f3, 0x40(_m), 0, 0;
        psq_l f0, 0x50(_m), 0, 0;
        psq_l f2, 0x48(_m), 0, 0;
        ps_merge00 f1, f3, f0;
        ps_merge11 f0, f3, f0;
        psq_st f1, 0(_M), 0, 0;
        psq_l f1, 0x58(_m), 0, 0;
        psq_st f0, 0x10(_M), 0, 0;
        ps_merge00 f1, f2, f1;
        psq_l f3, 0x60(_m), 0, 0;
        psq_st f1, 0x20(_M), 0, 0;
        ps_merge11 f0, f3, f3;
        psq_l f2, 0x68(_m), 0, 0;
        stfs f2, 0x28(_M);
        stfs f3, 8(_M);
        stfs f0, 0x18(_M);
        psq_l f0, 0x70(_m), 0, 0;
        ps_neg f0, f0;
        psq_st f0, 0(_t), 0, 0;
        lfs f0, 0x78(_m);
        fneg f0, f0;
        stfs f0, 8(_t);
    }
    MTH_Matrix44Vec3Transform(_t, _M, _t);
    MTH_Matrix44Vec3Transform(out, _M, &d);
}

extern "C" char* fn_80118058(char* pc) {
    OBJ* obj = fn_800817F0();
    OBJ* other = fn_80090490();
    MTH_tt_Vector3 v;
    OBJ_LocalPosGet_C(obj, other, &v);
    fn_8007F080(&v);
    return pc + 4;
}

inline const MTH_tt_Matrix44* OBJ_RotM44(OBJ* o) { return (const MTH_tt_Matrix44*)&fn_8006D108(o, 1, 1)->horizon; }

void OBJ_LocalPosSet_C(OBJ* obj, OBJ* other, MTH_tt_Vector3* v) {
    MTH_tt_Vector3 t;
    MTH_Matrix44Vec3Transform(&t, OBJ_RotM44(other), v);
    MTH_tt_TrMatrix* m = fn_8006D108(other, 1, 1);
    register MTH_tt_Vector3* _d = &t;
    register const MTH_tt_TrMatrix* _m = m;
    asm {
        psq_l f2, 0x80(_m), 0, 0;
        psq_l f0, 0(_d), 0, 0;
        psq_l f1, 8(_d), 1, 0;
        ps_add f0, f0, f2;
        psq_st f0, 0(_d), 0, 0;
        psq_l f0, 0x88(_m), 1, 0;
        ps_add f0, f1, f0;
        psq_st f0, 8(_d), 1, 0;
    }
    obj->SetMatrixTranslation(&t, 1, 1);
}

extern "C" char* fn_80118144(char* pc) {
    OBJ* obj = fn_800817F0();
    MTH_tt_Vector3* v = fn_8007E678();
    OBJ* other = fn_80090490();
    OBJ_LocalPosSet_C(obj, other, v);
    return pc + 4;
}

void OBJ_local_PosSet_C(OBJ* obj, MTH_tt_Vector3* v) {
    obj->SetLocalMatrixTranslation(v);
    if (obj->f14 & 0x800) obj->f18 |= 1;
}
