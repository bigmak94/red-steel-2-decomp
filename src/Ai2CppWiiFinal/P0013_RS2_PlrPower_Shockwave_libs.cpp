#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct ViD_tt_Stock_;
struct MDF;
struct DYN;
struct VIS;
struct SCR_tt_Function_;
extern void* lbl_1_bss_60;
extern void* lbl_1_bss_64;
extern void* lbl_1_bss_68;
extern void* lbl_1_bss_6C;
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
void MDF_ControlApplySet_C(MDF* m, long v);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
OBJ* SCR_ObjMe_C();
void OBJ_HieSetFather_C(OBJ* a, OBJ* b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* v, MTH_tt_Vector3* w);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
VIS* MATANIM_CreateInstanceAnim_C(VIS* v, long a);
void MDF_Reinit_C(MDF* m);
void DYN_SpeedSet_C(DYN* d, MTH_tt_Vector3* v);
void DYN_GravitySet_C(DYN* d, MTH_tt_Vector3* v);
void DYN_CrossableSet_C(DYN* d, long a, long b);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
vector operator*(const vector& v, float f);
float MTH_FloatAbs_C(float f);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
void MTH_VecNormalize_C(MTH_tt_Vector3* in, MTH_tt_Vector3* out);

class RS2_EnemyManager_libs {
public:
    long EnemyManager_GetEnemyActiveCount();
    object EnemyManager_GetEnemyActive(long i);
    void EnemyManager_NotifyPlayerPowerAction(object o, long a);
};

class RS2_PlrPower_Shockwave_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;        // 0xC
    void* m_initVars;    // 0x10
    void* m_staticVars;  // 0x14
    void* m_fnInit;      // 0x18
    void* m_publicInit;  // 0x1C
    RS2_PlrPower_Shockwave_libs(SCR* scr);
    virtual ~RS2_PlrPower_Shockwave_libs();
    static void StaticInit();
    void Init(SCR* scr);
    static void TRIGGER_PlrPower_Shockwave_LastInit(void* self, ViD_tt_Stock_& stk);
    long PlrPower_Shockwave_LastInit(ViD_tt_Stock_& stk);
    void PlrPower_Shockwave_ResetDyn();
    long PlrPower_Shockwave_CheckNewNPC(object o);
    void PlrPower_Shockwave_RegisterNPC(object o);
    long PlrPower_Shockwave_CheckPosNPC(object o);
    void PlrPower_Shockwave_NotifyEnemyManagerStart();
    void PlrPower_Shockwave_NotifyEnemyManagerEnd();
    void PlrPower_Shockwave_FindBestNPCToAim();
    void PlrPower_Shockwave_CheckSightAndDust();
    void PlrPower_Shockwave_PlayHit();
    void PlrPower_Shockwave_Init(S_DamageContext ctx, vector a, vector b, vector c, float f1, float f2);
    void PlrPower_Shockwave_Launch();
    void PlrPower_Shockwave_End();
    vector PlrPower_Shockwave_GetSight();
    static void PlrPower_Shockwave_Functions_StaticInit();
    void* PlrPower_Shockwave_Functions_Init(SCR* scr);
    static void PlrPower_Shockwave_Public_StaticInit();
    void* PlrPower_Shockwave_Public_Init(SCR* scr);
};

RS2_PlrPower_Shockwave_libs::RS2_PlrPower_Shockwave_libs(SCR* scr) {
    Damage_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_fnInit = PlrPower_Shockwave_Functions_Init(scr);
    m_publicInit = PlrPower_Shockwave_Public_Init(scr);
}
RS2_PlrPower_Shockwave_libs::~RS2_PlrPower_Shockwave_libs() {}
void RS2_PlrPower_Shockwave_libs::StaticInit() {
    PlrPower_Shockwave_Functions_StaticInit();
    PlrPower_Shockwave_Public_StaticInit();
}
void RS2_PlrPower_Shockwave_libs::Init(SCR* scr) {
    m_fnInit = PlrPower_Shockwave_Functions_Init(scr);
    m_publicInit = PlrPower_Shockwave_Public_Init(scr);
}
// NONMATCHING: 92% constant materialization / store order (lis r4 0x1000 scheduled after the third call)
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_Functions_StaticInit() {
    unsigned long* b = (unsigned long*)&lbl_1_bss_60;
    b[3] = (unsigned long)LOA_pt_KeySearchRealAddress(0x3c301c59, 0);
    b[2] = (unsigned long)LOA_pt_KeySearchRealAddress(0x3c301c55, 0);
    b[1] = (unsigned long)LOA_pt_KeySearchRealAddress(0x1d301a86, 0);
    unsigned long k = 0x10000000;
    b[0] = k + 0x4cd;
}
void* RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_Functions_Init(SCR* scr) { return 0; }
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_Public_StaticInit() {}
void* RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_Public_Init(SCR* scr) { return 0; }
void RS2_PlrPower_Shockwave_libs::TRIGGER_PlrPower_Shockwave_LastInit(void* self, ViD_tt_Stock_& stk) {
    ((RS2_PlrPower_Shockwave_libs*)self)->PlrPower_Shockwave_LastInit(stk);
}
long RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MDF_ControlApplySet_C((MDF*)m_scr, 0);
    FLD(void*, m_initVars, 0xb8) = lbl_1_bss_68;
    OBJ* o1 = FLD(OBJ*, m_initVars, 0xb8);
    OBJ_HieSetFather_C(o1, SCR_ObjMe_C());
    MTH_tt_Vector3 pos;
    OBJ_PosGet_C(m_obj, &pos);
    OBJ_PosSet_C(FLD(OBJ*, m_initVars, 0xb8), &pos);
    MTH_tt_Vector3 sight;
    MTH_tt_Vector3 bank;
    OBJ_BankingGet_C(m_obj, &bank);
    OBJ_SightGet_C(m_obj, &sight);
    OBJ_SightSet_C(FLD(OBJ*, m_initVars, 0xb8), &sight, &bank);
    OBJ_ControlRenderSet_C(FLD(OBJ*, m_initVars, 0xb8), 0);
    FLD(void*, m_initVars, 0xdc) = MATANIM_CreateInstanceAnim_C((VIS*)OBJ_MDFGet_C(FLD(OBJ*, m_initVars, 0xb8), 3, 0), 0);
    FLD(void*, m_initVars, 0xbc) = lbl_1_bss_6C;
    OBJ* o2 = FLD(OBJ*, m_initVars, 0xbc);
    OBJ_HieSetFather_C(o2, SCR_ObjMe_C());
    MTH_tt_Vector3 pos2;
    OBJ_PosGet_C(m_obj, &pos2);
    OBJ_PosSet_C(FLD(OBJ*, m_initVars, 0xbc), &pos2);
    MTH_tt_Vector3 sight2;
    MTH_tt_Vector3 bank2;
    OBJ_BankingGet_C(m_obj, &bank2);
    OBJ_SightGet_C(m_obj, &sight2);
    OBJ_SightSet_C(FLD(OBJ*, m_initVars, 0xbc), &sight2, &bank2);
    OBJ_ControlRenderSet_C(FLD(OBJ*, m_initVars, 0xbc), 0);
    FLD(void*, m_initVars, 0xe0) = MATANIM_CreateInstanceAnim_C((VIS*)OBJ_MDFGet_C(FLD(OBJ*, m_initVars, 0xbc), 3, 0), 0);
    FLD(void*, m_initVars, 0x100) = OBJ_MDFGet_C(m_obj, 0x15, 0);
    MDF_ControlApplySet_C(FLD(MDF*, m_initVars, 0x100), 0);
    OBJ_ControlApplySet_C(m_obj, 0);
    return 0;
}
// NONMATCHING: 99% stack slot assignment of the local vectors
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_ResetDyn() {
    SCR2CPP_Context ctx(m_scr);
    MDF_Reinit_C(FLD(MDF*, m_initVars, 0x100));
    vector sight;
    OBJ_SightGet_C(m_obj, &sight);
    float ratio = FLD(float, m_initVars, 0x10) / FLD(float, m_initVars, 0xc);
    vector speed = sight * ratio;
    DYN_SpeedSet_C(FLD(DYN*, m_initVars, 0x100), &speed);
    vector grav(0.0f, 0.0f, 0.0f);
    DYN_GravitySet_C(FLD(DYN*, m_initVars, 0x100), &grav);
    DYN_CrossableSet_C(FLD(DYN*, m_initVars, 0x100), 1, 0);
}
// NONMATCHING: 99% loop register allocation (initVars kept in r6 instead of r5)
long RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_CheckNewNPC(object o) {
    SCR2CPP_Context ctx(m_scr);
    long n = FLD(long, m_initVars, 0x18);
    for (long i = 0; i < n; i++) {
        if (FLD(unsigned long, m_initVars, 0xc0 + i * 4) == (unsigned long)o.m_handle) {
            return 0;
        }
    }
    return 1;
}
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_RegisterNPC(object o) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, (char*)m_initVars + FLD(long, m_initVars, 0x18) * 4, 0xc0) = (long)o.m_handle;
    FLD(long, m_initVars, 0x18) = FLD(long, m_initVars, 0x18) + 1;
}
// NONMATCHING: 99% stack slot assignment of the local vectors
long RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_CheckPosNPC(object o) {
    SCR2CPP_Context ctx(m_scr);
    vector p;
    vector d;
    OBJ_PosGet_C((OBJ*)o.m_handle, &p);
    d = p - *(vector*)((char*)m_initVars + 0x1c);
    vector up(0.0f, 0.0f, 1.0f);
    float ang = MTH_FloatAbs_C(MTH_VecAngle_C((MTH_tt_Vector3*)((char*)m_initVars + 0x28), &d, &up));
    float len = MTH_VecNorm_C(&d);
    if (len > 30.0f) {
        return 0;
    }
    if (ang > 0.52359879f) {
        return 0;
    }
    return 1;
}
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_NotifyEnemyManagerStart() {
    SCR2CPP_Context ctx(m_scr);
    long n = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
    for (long i = 0; i < n; i++) {
        object o = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActive(i);
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_NotifyPlayerPowerAction(o, 0x12);
    }
}
// NONMATCHING: 99% stack frame size (0x40 vs 0x30)
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_NotifyEnemyManagerEnd() {
    SCR2CPP_Context ctx(m_scr);
    long n = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
    object t = *(object*)((char*)m_initVars + 0xf4);
    long act = 0x13 + (PlrPower_Shockwave_CheckNewNPC(t) != 0);
    for (long i = 0; i < n; i++) {
        object o = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActive(i);
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_NotifyPlayerPowerAction(o, act);
    }
}
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_Launch() {
    SCR2CPP_Context ctx(m_scr);
    PlrPower_Shockwave_CheckSightAndDust();
    PlrPower_Shockwave_NotifyEnemyManagerStart();
    PlrPower_Shockwave_ResetDyn();
    MDF_ControlApplySet_C(FLD(MDF*, m_initVars, 0x100), 1);
    OBJ_ControlApplySet_C(m_obj, 1);
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_64);
    MDF_ControlApplySet_C((MDF*)m_scr, 1);
    OBJ_ControlRenderSet_C(FLD(OBJ*, m_initVars, 0xb4), 1);
}
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_End() {
    SCR2CPP_Context ctx(m_scr);
    PlrPower_Shockwave_NotifyEnemyManagerEnd();
    MDF_ControlApplySet_C(FLD(MDF*, m_initVars, 0x100), 0);
}
vector RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_GetSight() {
    SCR2CPP_Context ctx(m_scr);
    return *(vector*)((char*)m_initVars + 0x28);
}
// NONMATCHING: 94% float register assignment (aimScale/minDist) and loop-local stack slot order
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_FindBestNPCToAim() {
    SCR2CPP_Context ctx(m_scr);
    long count = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
    float minLimit = -368.39251708984375f;
    float minDist = 99.0f;

    long best = 0;
    vector dir;
    long i = 0;
    float aimScale = 1.2f;
    for (; i < count; i++) {
        object tmp = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActive(i);
        unsigned long h = (unsigned long)tmp.m_handle;
        vector pos;
        OBJ_PosGet_C((OBJ*)tmp.m_handle, &pos);
        vector t58 = pos - *(vector*)((char*)m_initVars + 0x1c);
        vector n64;
        MTH_VecNormalize_C(&t58, &n64);
        dir = n64;
        MTH_tt_Vector3 sight;
        MTH_tt_Vector3 bank;
        OBJ_BankingGet_C(m_obj, &bank);
        OBJ_SightGet_C(m_obj, &sight);
        float a = MTH_VecAngle_C(&dir, &sight, &bank);
        if ((unsigned long)h == FLD(unsigned long, m_initVars, 0xf4)) {
            a = a / aimScale;
        }
        float absA = MTH_FloatAbs_C(a);
        if (absA < minDist) {
            object t8 = *(object*)&h;
            if (PlrPower_Shockwave_CheckPosNPC(t8)) {
                best = (long)h;
                minDist = absA;
            }
        }
    }
    if (minDist <= minLimit && best != 0) {
        vector pos2;
        OBJ_PosGet_C((OBJ*)best, &pos2);
        vector t1c = pos2 - *(vector*)((char*)m_initVars + 0x1c);
        vector n28;
        MTH_VecNormalize_C(&t1c, &n28);
        dir = n28;
        OBJ_SightSet_C(m_obj, &dir, (MTH_tt_Vector3*)((char*)m_initVars + 0x34));
    }
}
