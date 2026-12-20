// SND (sound library) instance script API, 0x80097994-0x8009838C: id lookup, parameter set/get, owner set,
// position/rotation getters and setters for the SLib instances. SLib_InstanceId::po_GetInstanceFromId maps
// a script instance id to an instance object (vtable slots 0x24..0x48 are its virtual methods).
#include "LyN/lyn.h"

struct OBJ_ { char pad[0x18]; unsigned long flags; };
// MTH_tt_TrMatrix: 0x90 bytes; the instance virtuals 9 / 8 are handed the two blocks at +0x40 / +0x80
struct MTH_tt_TrMatrix { char rot[0x40]; char x40[0x40]; MTH_tt_Vector3 x80; char pad8c[4]; };

struct SND_Inst {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual float vf7();
    virtual void vf8(MTH_tt_Vector3* v);
    virtual void vf9(MTH_tt_Vector3* v);
    virtual void vf10(OBJ* a, OBJ* b, OBJ* c);
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15(long a, long b);
    virtual void vf16(long idx, float v);
    char pad0[0xd8 - 4];
    MTH_tt_Vector3 vd8;
    MTH_tt_Matrix44 me4;
    char pad1[0x13c - 0x124];
    void* x13c;
    char pad2[0x1a0 - 0x140];
    float fl1a0[16];
};

struct SLib_InstanceId {
    static SND_Inst* po_GetInstanceFromId(unsigned long id);
};

extern "C" long fn_8007E2C0();                                  // VM pop (long)
extern "C" float fn_8007F238();                                 // VM pop (float)
extern "C" MTH_tt_Vector3* fn_8007E678();                       // VM pop (vector pointer)
extern "C" OBJ* fn_80090490();                                  // OBJ from the VM (script object)
extern "C" void fn_8007E434(long v);                            // VM push (long)
extern "C" void fn_8007F298(float f);                           // VM push (float)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                 // VM push (vector)
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                 // zero a vector
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_80036CC0(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src);
extern "C" void fn_80085184(void* m);
extern "C" void fn_80085FBC(void* m, MTH_tt_Vector3* v);
extern "C" void fn_801B7764(void* self, void* o);
extern "C" void fn_800979F4(long id, long a, long b);
extern "C" void fn_80097EE0(long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" void fn_80098014(long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" void fn_80098148(long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" void* fn_80097D8C(long id);

void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* tm, const MTH_tt_Matrix44* m);
void MTH_TrMatrixMakeRotUsingY(MTH_tt_TrMatrix* tm, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixMakeRotUsingZ(MTH_tt_TrMatrix* tm, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixMakeRotUsingX(MTH_tt_TrMatrix* tm, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// MTH_M_VecCopy of a member address that is tested for null first (the compiler keeps the test: `&p->vd8 != 0`).
// The target has the source in r4 and the destination in r3, so the destination register variable is declared
// first and assigned inside the test (MTH_M_VecCopy itself gives src r3 / dst r4 here).
#define SND_M_VecCopyNZ(d, s) { register MTH_tt_Vector3* _d; register const MTH_tt_Vector3* _s = (s); if (_s != 0) { _d = (d); asm { psq_l f0, 0(_s), 0, 0; psq_st f0, 0(_d), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f0, 8(_d), 1, 0 } } }

extern float lbl_804BF0D0[32];
extern void* lbl_8054E004;

long SND_InstanceIsAlive_C(long id);

extern "C" char* fn_800979BC(char* pc) {
    fn_8007E434(SND_InstanceIsAlive_C(fn_8007E2C0()));
    return pc + 4;
}

// defined after its caller (the target calls it out of line)
long SND_InstanceIsAlive_C(long id) { return SLib_InstanceId::po_GetInstanceFromId(id) != 0; }

extern "C" void fn_80097A44() {}

extern "C" char* fn_80097A48(char* pc) {
    long a;
    long b;
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_800979F4(fn_8007E2C0(), a, b);
    return pc + 4;
}

// defined after its caller (the target calls it out of line)
// NONMATCHING: 99.0% the saved argument registers r30/r31 are swapped
extern "C" void fn_800979F4(long id, long a, long b) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    long a2;
    long b2;
    b2 = b;
    a2 = a;
    if (p) p->vf15(a2, b2);
}

void SND_InstanceParamSet_C(long id, long param, float v) {
    if (param < 0x6e) goto second;
    if (0x7d < param) goto second;
    {
        SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
        if (p) p->vf16(param - 0x6e, v);
        return;
    }
second:
    if (param < 0x96) return;
    if (param > 0xb5) return;
    {
        long i = param - 0x96;
        lbl_804BF0D0[i] = v;
    }
}

extern "C" char* fn_80097B24(char* pc) {
    float v = fn_8007F238();
    long param = fn_8007E2C0();
    SND_InstanceParamSet_C(fn_8007E2C0(), param, v);
    return pc + 4;
}

// "0x7d < param" (constant first) keeps the two signed compares; "param > 0x7d" gets range-merged into subi+cmplwi
extern "C" float fn_80097B78(long id, long param) {
    SND_Inst* p;
    if (param == 0x2d) {
        p = SLib_InstanceId::po_GetInstanceFromId(id);
        if (!p) goto zero;
        return p->vf7();
    }
    if (param < 0x6e) goto t96;
    if (0x7d < param) goto t96;
    p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (!p) goto zero;
    {
        long i = param - 0x6e;
        return p->fl1a0[i];
    }
t96:
    if (param < 0x96) goto zero;
    if (0xb5 < param) goto zero;
    return lbl_804BF0D0[param - 0x96];
zero:
    return 0.0f;
}

extern "C" char* fn_80097C24(char* pc) {
    long param = fn_8007E2C0();
    fn_8007F298(fn_80097B78(fn_8007E2C0(), param));
    return pc + 4;
}

void SND_InstanceOwnerSet_C(long id, OBJ* o, long a, long b) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (!p) return;
    p->vf10(o, (o && a) ? o : 0, (o && b) ? o : 0);
    if (o && (((OBJ_*)o)->flags & 0x2)) {
        fn_801B7764(lbl_8054E004, o);
    }
}

extern "C" char* fn_80097D34(char* pc) {
    OBJ* o;
    long a;
    long b;
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    o = fn_80090490();
    SND_InstanceOwnerSet_C(fn_8007E2C0(), o, a, b);
    return pc + 4;
}

extern "C" void* fn_80097D8C(long id) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p) return p->x13c;
    return 0;
}

extern "C" char* fn_80097DC0(char* pc) {
    fn_8007E434((long)fn_80097D8C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" void fn_80097DF8(long id, MTH_tt_Vector3* out) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p) {
        MTH_M_VecCopy(out, &p->vd8);
    } else {
        fn_8001594C(out);
    }
}

extern "C" char* fn_80097E48(char* pc) {
    MTH_tt_Vector3 v;
    fn_80097DF8(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* fn_80097E88(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(fn_8007E2C0());
    if (p) p->vf8(v);
    return pc + 4;
}

extern "C" void fn_80097EE0(long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p) {
        MTH_tt_Vector3 v8;
        MTH_tt_Matrix44 m;
        MTH_tt_TrMatrix tm;
        MTH_Matrix44SetIdentity(&m);
        if (&p->me4 != 0) fn_80036CC0(&m, &p->me4);
        fn_8001594C(&v8);
        SND_M_VecCopyNZ(&v8, &p->vd8);
        fn_80085184(&tm);
        MTH_TrMatrixSetRotation(&tm, &m);
        fn_80085FBC(&tm, &v8);
        MTH_TrMatrixMakeRotUsingY(&tm, a, b);
        p->vf9((MTH_tt_Vector3*)tm.x40);
        p->vf8(&tm.x80);
    }
}

extern "C" char* fn_80097FC8(char* pc) {
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    b = fn_8007E678();
    a = fn_8007E678();
    fn_80097EE0(fn_8007E2C0(), a, b);
    return pc + 4;
}

extern "C" void fn_80098014(long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p) {
        MTH_tt_Vector3 v8;
        MTH_tt_Matrix44 m;
        MTH_tt_TrMatrix tm;
        MTH_Matrix44SetIdentity(&m);
        if (&p->me4 != 0) fn_80036CC0(&m, &p->me4);
        fn_8001594C(&v8);
        SND_M_VecCopyNZ(&v8, &p->vd8);
        fn_80085184(&tm);
        MTH_TrMatrixSetRotation(&tm, &m);
        fn_80085FBC(&tm, &v8);
        MTH_TrMatrixMakeRotUsingZ(&tm, a, b);
        p->vf9((MTH_tt_Vector3*)tm.x40);
        p->vf8(&tm.x80);
    }
}

extern "C" char* fn_800980FC(char* pc) {
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    b = fn_8007E678();
    a = fn_8007E678();
    fn_80098014(fn_8007E2C0(), a, b);
    return pc + 4;
}

extern "C" void fn_80098148(long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p) {
        MTH_tt_Vector3 v8;
        MTH_tt_Matrix44 m;
        MTH_tt_TrMatrix tm;
        MTH_Matrix44SetIdentity(&m);
        if (&p->me4 != 0) fn_80036CC0(&m, &p->me4);
        fn_8001594C(&v8);
        SND_M_VecCopyNZ(&v8, &p->vd8);
        fn_80085184(&tm);
        MTH_TrMatrixSetRotation(&tm, &m);
        fn_80085FBC(&tm, &v8);
        MTH_TrMatrixMakeRotUsingX(&tm, a, b);
        p->vf9((MTH_tt_Vector3*)tm.x40);
        p->vf8(&tm.x80);
    }
}

extern "C" char* fn_80098230(char* pc) {
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    b = fn_8007E678();
    a = fn_8007E678();
    fn_80098148(fn_8007E2C0(), a, b);
    return pc + 4;
}

extern "C" void fn_8009827C(long id, MTH_tt_Vector3* out) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p) {
        char* q = (char*)&p->me4;
        if (q) {
            MTH_M_VecCopy(out, (MTH_tt_Vector3*)(q + 0x10));
        } else {
            fn_80017540(out, 0.0f, 1.0f, 0.0f);
        }
    }
}

extern "C" char* fn_800982E4(char* pc) {
    MTH_tt_Vector3 v;
    fn_8009827C(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_80098324(long id, MTH_tt_Vector3* out) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p) {
        char* q = (char*)&p->me4;
        if (q) {
            MTH_M_VecCopy(out, (MTH_tt_Vector3*)(q + 0x20));
        } else {
            fn_80017540(out, 0.0f, 1.0f, 0.0f);
        }
    }
}
