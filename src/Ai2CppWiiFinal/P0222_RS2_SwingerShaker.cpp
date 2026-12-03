// Packet P0222 - RS2_SwingerShaker
#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct MDF;
struct SCR_tt_Function_;

float TIME_GetDT_C();
float MTH_FloatRand_C(float, float);
float MTH_FloatSign_C(float);
long MTH_FloatNullEpsilon_C(float);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3*);
void MTH_VecNormalize_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecRotate_C(MTH_tt_Vector3*, float, MTH_tt_Vector3*, MTH_tt_Vector3*);
SCR* OBJ_MDFGet_C(OBJ*, long, long);
void* SCR_go_GetNativeObject(SCR*);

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
};

class RS2_SwingerShaker : public RS2_SwingerShaker_libs {
public:
    void* m_vars;   // 0x18
    void* m_initVars;   // 0x1C
    void* m_staticVars;   // 0x20
    RS2_SwingerShaker(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SwingerShaker();
    static RS2_SwingerShaker* Create(SCR*);
    static long TRACK_SwingerShaker_Loop(void*, unsigned long);
    long _SwingerShaker_Loop();
};

struct NativeVT_ : public virtual SCR2CPP_Root {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void VF39(void*, void*);
    virtual void VF40(void*);
};

struct PairVec_ { vector a; vector b; };

struct SwVars_ {
    void* objs[10];     // 0x00
    vector vecs[10];    // 0x28
    float arr[10];      // 0xA0
    long flag;          // 0xC8
    float timer;        // 0xCC
    float timer2;       // 0xD0
    long idx;           // 0xD4
};

#define SWV ((SwVars_*)m_initVars)

// NONMATCHING: 98.8% vector temporary stack slot order and loop register allocation differ
long RS2_SwingerShaker::_SwingerShaker_Loop() {
    float dt = TIME_GetDT_C();
    SWV->timer += dt;
    if (SWV->arr[SWV->idx] < SWV->timer) {
        if (SWV->flag == 0) {
            for (long i = 0; i < 10; i++) {
                if (SWV->objs[i] != 0) {
                    float rnd = MTH_FloatRand_C(-0.2f, 0.2f);
                    float f30 = rnd;
                    SCR* mdf = OBJ_MDFGet_C((OBJ*)SWV->objs[i], 0, 0);
                    vector v74(0.0f, 0.0f, 1.0f);
                    vector v80;
                    MTH_VecRotate_C(&SWV->vecs[SWV->idx], f30, &v74, &v80);
                    float rnd2 = MTH_FloatRand_C(0.55f, 1.1f);
                    vector v98 = v80 * rnd2;
                    vector v50(0.0f, 0.0f, 1.0f);
                    f30 = MTH_FloatSign_C(f30);
                    float rnd3 = MTH_FloatRand_C(0.3f, 0.7f);
                    f30 = rnd3 * f30;
                    vector v5C;
                    vector v68;
                    MTH_VecNormalize_C(&SWV->vecs[SWV->idx], &v5C);
                    MTH_VecRotate_C(&v5C, f30, &v50, &v68);
                    vector v8C(v68.x * 5.0f, v68.y * 5.0f, v68.z * 5.0f);
                    vector pA = v8C;
                    vector pB = v98;
                    NativeVT_* nat = (NativeVT_*)SCR_go_GetNativeObject(mdf);
                    nat->VF39(&pB, &pA);
                }
            }
            SWV->idx = (SWV->idx + 1) % 10;
            if (MTH_VecNullEpsilon_C(&SWV->vecs[SWV->idx]) != 0) SWV->idx = 0;
        } else {
            SWV->idx = (SWV->idx + 1) % 10;
            if (MTH_FloatNullEpsilon_C(SWV->arr[SWV->idx]) != 0) SWV->idx = 0;
            for (long j = 0; j < 10; j++) {
                if (SWV->objs[j] != 0) {
                    SCR* mdf = OBJ_MDFGet_C((OBJ*)SWV->objs[j], 0, 0);
                    SwVars_* p = SWV;
                    float rnd = MTH_FloatRand_C(0.25f, 1.25f);
                    vector v20 = p->vecs[p->idx] * rnd;
                    vector v2C = v20;
                    NativeVT_* nat = (NativeVT_*)SCR_go_GetNativeObject(mdf);
                    nat->VF40(&v2C);
                }
            }
        }
        SWV->timer = 0.0f;
    } else {
        if (SWV->flag != 0) {
            if (MTH_VecNullEpsilon_C(&SWV->vecs[SWV->idx]) == 0) {
                float d = TIME_GetDT_C();
                SWV->timer2 = SWV->timer2 + d;
                if (SWV->timer2 > 0.3f) {
                    for (long j = 0; j < 10; j++) {
                        if (SWV->objs[j] != 0) {
                            SCR* mdf = OBJ_MDFGet_C((OBJ*)SWV->objs[j], 0, 0);
                            SwVars_* p = SWV;
                            float rnd = MTH_FloatRand_C(0.25f, 1.25f);
                            vector v08 = p->vecs[p->idx] * rnd;
                            vector v14 = v08;
                            NativeVT_* nat = (NativeVT_*)SCR_go_GetNativeObject(mdf);
                            nat->VF40(&v14);
                        }
                    }
                    SWV->timer2 = 0.0f;
                }
            }
        }
    }
    return 2;
}

long RS2_SwingerShaker::TRACK_SwingerShaker_Loop(void* self, unsigned long) {
    return ((RS2_SwingerShaker*)self)->_SwingerShaker_Loop();
}

RS2_SwingerShaker::RS2_SwingerShaker(SCR* scr) : RS2_SwingerShaker_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_SwingerShaker::~RS2_SwingerShaker() {}

RS2_SwingerShaker* RS2_SwingerShaker::Create(SCR* scr) { return new RS2_SwingerShaker(scr); }

void RS2_SwingerShaker::StaticInit() { RS2_SwingerShaker_libs::StaticInit(); }

void RS2_SwingerShaker::Init(SCR* scr) {}

#pragma warning off (10184)
Damage_LIB* RS2_SwingerShaker::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_SwingerShaker::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_SwingerShaker::Cast_Message_LIB() {}
Ingredient_LIB* RS2_SwingerShaker::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_SwingerShaker::Cast_Quest_LIB() {}
#pragma warning default (10184)
