#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct MDF;

void MDF_ControlApplySet_C(MDF*, long);
SCR* OBJ_MDFGet_C(OBJ*, long, long);
void* SCR_go_GetNativeObject(SCR*);
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
float MTH_VecNorm_C(MTH_tt_Vector3*);
void MTH_VecNormalize_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
float MTH_FloatRand_C(float, float);
float MTH_FloatSign_C(float);
void MTH_VecRotate_C(MTH_tt_Vector3*, float, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecGlobalToLocal_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);

class RS2_SwingerShaker_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_SwingerShaker_Functions_Init_14;   // 0x14
    RS2_SwingerShaker_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SwingerShaker_libs();
    long SwingerShaker_Explode(ViD_tt_Stock_&);
    long SwingerShaker_Functions_Init(SCR*);
    static void SwingerShaker_Functions_StaticInit();
    long SwingerShaker_LastInit(ViD_tt_Stock_&);
    static long TRIGGER_SwingerShaker_Explode(void*, ViD_tt_Stock_&);
    static long TRIGGER_SwingerShaker_LastInit(void*, ViD_tt_Stock_&);
};

long RS2_SwingerShaker_libs::SwingerShaker_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long flag = 0;
    for (long i = 0; i < 10; i++) {
        if (0.0f == *(float*)((char*)m_initVars + 0xa0 + i * 4)) {
            continue;
        }
        flag = 1;
        break;
    }
    if (flag == 0) {
        MDF_ControlApplySet_C((MDF*)m_scr, 0);
    }
    return 1;
}

class SwingerNativeVt : public SCR2CPP_BaseModel {
public:
    virtual void Vpad5();
    virtual void Vpad6();
    virtual void Vpad7();
    virtual void Vpad8();
    virtual void Vpad9();
    virtual void Vpad10();
    virtual void Vpad11();
    virtual void Vpad12();
    virtual void Vpad13();
    virtual void Vpad14();
    virtual void Vpad15();
    virtual void Vpad16();
    virtual void Vpad17();
    virtual void Vpad18();
    virtual void Vpad19();
    virtual void Vpad20();
    virtual void Vpad21();
    virtual void Vpad22();
    virtual void Vpad23();
    virtual void Vpad24();
    virtual void Vpad25();
    virtual void Vpad26();
    virtual void Vpad27();
    virtual void Vpad28();
    virtual void Vpad29();
    virtual void Vpad30();
    virtual void Vpad31();
    virtual void Vpad32();
    virtual void Vpad33();
    virtual void Vpad34();
    virtual void Vpad35();
    virtual void Vpad36();
    virtual void Vpad37();
    virtual void Vpad38();
    virtual void Vcall41(vector a, vector b);
};

inline vector SsPos(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector SsNormed(const vector& v) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&v, (MTH_tt_Vector3*)&r); return r; }
inline vector SsRot(const vector& v, float a, const vector& axis) { vector r; MTH_VecRotate_C((MTH_tt_Vector3*)&v, a, (MTH_tt_Vector3*)&axis, (MTH_tt_Vector3*)&r); return r; }
inline vector SsG2L(OBJ* o, const vector& v) { vector r; MTH_VecGlobalToLocal_C(o, (MTH_tt_Vector3*)&v, (MTH_tt_Vector3*)&r); return r; }
inline __attribute__((always_inline)) vector SsSub(const vector& a, const vector& b) { return vector(a.x - b.x, a.y - b.y, a.z - b.z); }
#define SS_TGT(i) (*(OBJ**)((char*)m_initVars + (i) * 4))
#define SS_F(o) (*(float*)((char*)&stk + (o)))

long RS2_SwingerShaker_libs::SwingerShaker_Explode(ViD_tt_Stock_& stk) {
    {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)&stk + 0x28) != 0) {
        for (long i = 0; i < 10; i++) {
            if (SS_TGT(i) == 0) {
                continue;
            }
            vector c = SsSub(SsPos(SS_TGT(i)), SsPos(*(OBJ**)((char*)&stk + 0x28)));
            vector vbc;
            float dist = MTH_VecNorm_C((MTH_tt_Vector3*)&c);
            long flag = 0;
            if (c.z > (c.x + c.y) / 2.0f) {
                flag = 1;
            }
            c.z = 0.0f;
            c = SsNormed(c);
            float f27;
            if (dist <= SS_F(0x18)) {
                f27 = SS_F(0x14);
            } else {
                if (!(dist <= SS_F(0x1c))) {
                    continue;
                }
                f27 = SS_F(0x14) * (1.0f - (dist - SS_F(0x18)) / (SS_F(0x1c) - SS_F(0x18)));
            }
            c = SsRot(c, MTH_FloatRand_C(0.2f, 0.4f), vector(0.0f, 0.0f, 1.0f)) * f27 * MTH_FloatRand_C(0.9f, 1.1f);
            if (flag != 0) {
                f27 = 2.0f;
            } else {
                f27 = 10.0f;
            }
            vbc = SsRot(SsNormed(c), MTH_FloatRand_C(0.3f, 0.7f) * MTH_FloatSign_C(MTH_FloatRand_C(-1.0f, 1.0f)), vector(0.0f, 0.0f, 1.0f)) * f27;
            SCR* mdf = OBJ_MDFGet_C(SS_TGT(i), 0, 0);
            c = SsG2L(SS_TGT(i), c);
            vbc = SsG2L(SS_TGT(i), vbc);
            ((SwingerNativeVt*)SCR_go_GetNativeObject(mdf))->Vcall41(c, vbc);
        }
    }
    }
    return 1;
}
long RS2_SwingerShaker_libs::TRIGGER_SwingerShaker_Explode(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SwingerShaker_libs*)self)->SwingerShaker_Explode(stk);
}
long RS2_SwingerShaker_libs::TRIGGER_SwingerShaker_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SwingerShaker_libs*)self)->SwingerShaker_LastInit(stk);
}
RS2_SwingerShaker_libs::RS2_SwingerShaker_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_SwingerShaker_Functions_Init_14 = (void*)SwingerShaker_Functions_Init(scr);
}
RS2_SwingerShaker_libs::~RS2_SwingerShaker_libs() {}
void RS2_SwingerShaker_libs::StaticInit() {
    SwingerShaker_Functions_StaticInit();
}
void RS2_SwingerShaker_libs::Init(SCR* scr) {
    m_SwingerShaker_Functions_Init_14 = (void*)SwingerShaker_Functions_Init(scr);
}
void RS2_SwingerShaker_libs::SwingerShaker_Functions_StaticInit() {}
long RS2_SwingerShaker_libs::SwingerShaker_Functions_Init(SCR* scr) {
    return 0;
}
