// Script API: MTH 4x4 matrix functions (_C) and their script-VM natives. Packet D0194.
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                                      // VM pop (long)
extern "C" float fn_8007F238();                                     // VM pop (float)
extern "C" MTH_tt_Vector3* fn_8007E678();                           // VM pop (vector pointer)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                     // VM push (vector)
extern "C" MTH_tt_Matrix44* fn_800EB850();                          // VM pop (matrix pointer)
extern "C" void fn_80080290(MTH_tt_Matrix44* m);                    // VM push (matrix, 64 bytes)
extern "C" void fn_80036CC0(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src);  // copy 64 bytes
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                     // set vector to zero
extern "C" float fn_800ECD38(float angle, float period);            // wrap angle into one period
extern "C" void fn_800381D8(MTH_tt_Matrix44* m, const MTH_tt_Vector3* axis, float angle);
extern "C" void fn_80038654(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_800EE74C(long obj, long index, MTH_tt_Vector3* out);
extern "C" void fn_800EE9F0(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src);   // defined below its caller

void MTH_Matrix44InvertOrtho(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src);
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
void MTH_Matrix44MakeRotAngles(MTH_tt_Matrix44* m, const MTH_tt_Vector3* v, unsigned short order);
void MTH_Matrix44ComputeRotAngles(const MTH_tt_Matrix44* m, MTH_tt_Vector3* v, unsigned short order);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* pos,
                       const MTH_tt_Matrix44* m2);

extern "C" char* fn_800EE7BC(char* pc) {
    long index = fn_8007E2C0();
    long obj = fn_8007E2C0();
    MTH_tt_Vector3 v;
    fn_800EE74C(obj, index, &v);
    fn_8007F080(&v);
    return pc + 4;
}

void MTH_M44Invert_C(MTH_tt_Matrix44* a, MTH_tt_Matrix44* b) {
    MTH_Matrix44InvertOrtho(b, a);
}

extern "C" char* fn_800EE818(char* pc) {
    MTH_tt_Matrix44 m;
    MTH_Matrix44InvertOrtho(&m, fn_800EB850());
    fn_80080290(&m);
    return pc + 4;
}

void MTH_M44Mul_C(MTH_tt_Matrix44* a, MTH_tt_Matrix44* b, MTH_tt_Matrix44* c) {
    MTH_Matrix33MulTr(c, a, (MTH_tt_Vector3*)a->m[3], b);
}

extern "C" char* fn_800EE870(char* pc) {
    MTH_tt_Matrix44* a = fn_800EB850();
    MTH_tt_Matrix44* b = fn_800EB850();
    MTH_tt_Matrix44 m;
    MTH_M44Mul_C(b, a, &m);
    fn_80080290(&m);
    return pc + 4;
}

void MTH_M44SetIdentity_C(MTH_tt_Matrix44* m) {
    MTH_Matrix44SetIdentity(m);
}

extern "C" char* fn_800EE8C8(char* pc) {
    MTH_Matrix44SetIdentity(fn_800EB850());
    return pc + 4;
}

void MTH_M44PositionGet_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* out) {
    register MTH_tt_Matrix44* _m = m;
    register MTH_tt_Vector3* _o = out;
    asm { psq_l f0, 0x30(_m), 0, 0; psq_st f0, 0(_o), 0, 0; psq_l f0, 0x38(_m), 1, 0; psq_st f0, 8(_o), 1, 0 }
}

extern "C" char* fn_800EE910(char* pc) {
    MTH_tt_Vector3 v;
    MTH_M44PositionGet_C(fn_800EB850(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

void MTH_M44PositionSet_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* v) {
    register MTH_tt_Matrix44* _m = m;
    register const MTH_tt_Vector3* _v = v;
    asm { psq_l f0, 0(_v), 0, 0; psq_st f0, 0x30(_m), 0, 0; psq_l f0, 8(_v), 1, 0; psq_st f0, 0x38(_m), 1, 0 }
}

extern "C" char* fn_800EE964(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    MTH_M44PositionSet_C(fn_800EB850(), v);
    return pc + 4;
}

extern "C" char* fn_800EE9A4(char* pc) {
    MTH_tt_Matrix44 m;
    fn_80036CC0(&m, fn_800EB850());
    fn_8001594C((MTH_tt_Vector3*)m.m[3]);
    fn_80080290(&m);
    return pc + 4;
}

// fn_800EE9F0 (3x3 copy) is called out of line by fn_800EEA3C, so it is defined after its caller.
extern "C" char* fn_800EEA3C(char* pc) {
    MTH_tt_Matrix44* src = fn_800EB850();
    MTH_tt_Matrix44* dst = fn_800EB850();
    fn_800EE9F0(dst, src);
    return pc + 4;
}

extern "C" void fn_800EE9F0(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src) {
    register MTH_tt_Matrix44* _d = dst;
    register const MTH_tt_Matrix44* _s = src;
    asm {
        lfs f0, 0x0(_s); stfs f0, 0x0(_d); lfs f0, 0x4(_s); stfs f0, 0x4(_d); lfs f0, 0x8(_s); stfs f0, 0x8(_d);
        lfs f0, 0x10(_s); stfs f0, 0x10(_d); lfs f0, 0x14(_s); stfs f0, 0x14(_d); lfs f0, 0x18(_s); stfs f0, 0x18(_d);
        lfs f0, 0x20(_s); stfs f0, 0x20(_d); lfs f0, 0x24(_s); stfs f0, 0x24(_d); lfs f0, 0x28(_s); stfs f0, 0x28(_d)
    }
}

void MTH_M44FromRotation_C(MTH_tt_Vector3* v, float angle, MTH_tt_Matrix44* m) {
    angle = fn_800ECD38(angle, 6.2831855f);
    fn_800381D8(m, v, angle);
}

extern "C" char* fn_800EEAC4(char* pc) {
    float angle = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    MTH_tt_Matrix44 m;
    MTH_M44FromRotation_C(v, angle, &m);
    fn_80080290(&m);
    return pc + 4;
}

void MTH_M44FromEulerAngles_C(MTH_tt_Vector3* v, MTH_tt_Matrix44* m) {
    MTH_Matrix44MakeRotAngles(m, v, 4);
}

extern "C" char* fn_800EEB50(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    MTH_tt_Matrix44 m;
    MTH_M44FromEulerAngles_C(v, &m);
    fn_80080290(&m);
    return pc + 4;
}

void MTH_M44EulerAnglesGet_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* v) {
    MTH_Matrix44ComputeRotAngles(m, v, 4);
}

extern "C" char* fn_800EEBA0(char* pc) {
    MTH_tt_Vector3 v;
    MTH_Matrix44ComputeRotAngles(fn_800EB850(), &v, 4);
    fn_8007F080(&v);
    return pc + 4;
}

void MTH_M44TargetGeneral_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Matrix44* out) {
    MTH_Matrix44SetIdentity(out);
    fn_80038654(out, a, b);
}

extern "C" char* fn_800EEC2C(char* pc) {
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    b = fn_8007E678();
    a = fn_8007E678();
    MTH_tt_Matrix44 m;
    MTH_M44TargetGeneral_C(a, b, &m);
    fn_80080290(&m);
    return pc + 4;
}

void MTH_M44HorizonGet_C(MTH_tt_Matrix44* m, MTH_tt_Vector3* out) {
    register MTH_tt_Matrix44* _m = m;
    register MTH_tt_Vector3* _o = out;
    asm { psq_l f0, 0(_m), 0, 0; psq_st f0, 0(_o), 0, 0; psq_l f0, 8(_m), 1, 0; psq_st f0, 8(_o), 1, 0 }
}

extern "C" char* fn_800EEC9C(char* pc) {
    MTH_tt_Vector3 v;
    MTH_M44HorizonGet_C(fn_800EB850(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_800EECDC(MTH_tt_Vector3* d, const MTH_tt_Vector3* s) {
    MTH_M_VecCopy(d, s);
}
