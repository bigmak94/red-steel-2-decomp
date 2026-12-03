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

// NONMATCHING: 96.4% float guard layout (else-part fall-through) and register allocation of loop/vector locals
long RS2_SwingerShaker_libs::SwingerShaker_Explode(ViD_tt_Stock_& stk) {
    {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)&stk + 0x28) != 0) {
        for (long i = 0, off = 0; i < 10; i++, off += 4) {
            if (*(long*)((char*)m_initVars + off) == 0) {
                continue;
            }
            vector pa;
            vector pb;
            OBJ_PosGet_C(*(OBJ**)((char*)&stk + 0x28), &pa);
            OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + off), &pb);
            vector c(pb.x - pa.x, pb.y - pa.y, pb.z - pa.z);
            float dist = MTH_VecNorm_C(&c);
            long flag = 0;
            if (c.z > (c.x + c.y) * 0.5f) {
                flag = 1;
            }
            c.z = 0.0f;
            vector t98;
            MTH_VecNormalize_C(&c, &t98);
            c = t98;
            float f18 = *(float*)((char*)&stk + 0x18);
            float f27;
            if (dist <= f18) {
                float f1C = *(float*)((char*)&stk + 0x1c);
                if (!(dist <= f1C)) {
                    continue;
                }
                float f14 = *(float*)((char*)&stk + 0x14);
                f27 = f14 * (1.0f - (dist - f18) / (f1C - f18));
            } else {
                float f14 = *(float*)((char*)&stk + 0x14);
                f27 = f14;
            }
            vector up(0.0f, 0.0f, 1.0f);
            float r1 = MTH_FloatRand_C(0.2f, 0.1f);
            vector t74;
            MTH_VecRotate_C(&c, r1, &up, &t74);
            float r2 = MTH_FloatRand_C(0.9f, 1.1f);
            vector t80 = t74 * f27;
            vector t8c = t80 * r2;
            c = t8c;
            if (flag != 0) {
                f27 = 2.0f;
            } else {
                f27 = 10.0f;
            }
            vector up2(0.0f, 0.0f, 1.0f);
            float r3 = MTH_FloatRand_C(-1.0f, 1.0f);
            float r4 = MTH_FloatSign_C(r3);
            float r5 = MTH_FloatRand_C(0.3f, 0.7f);
            r4 = r5 * r4;
            vector t44;
            MTH_VecNormalize_C(&c, &t44);
            vector t50;
            MTH_VecRotate_C(&t44, r4, &up2, &t50);
            vector t5c = t50 * f27;
            vector vbc;
            vbc = t5c;
            SCR* mdf = OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + off), 0, 0);
            vector t2c;
            MTH_VecGlobalToLocal_C(*(OBJ**)((char*)m_initVars + off), &c, &t2c);
            c = t2c;
            vector t20;
            MTH_VecGlobalToLocal_C(*(OBJ**)((char*)m_initVars + off), &vbc, &t20);
            vbc = t20;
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
