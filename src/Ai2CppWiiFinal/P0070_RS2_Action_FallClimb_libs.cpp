#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct MDF;
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void SCR2CPP_PushContext(SCR_tt_MemoContext_& ctx, SCR* scr);
void SCR2CPP_PopContext(SCR_tt_MemoContext_& ctx);
OBJ* MDF_OwnerGet_C(MDF* m);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* s, MTH_tt_Vector3* b);
void MTH_VecGlobalToLocal_C(OBJ* o, MTH_tt_Vector3* g, MTH_tt_Vector3* l);
void MTH_VecLocalToGlobal_C(OBJ* o, MTH_tt_Vector3* l, MTH_tt_Vector3* g);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_FloatACos_C(float f);

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_WMPMixOFF();
    void PawnPlr_Attackable(long, float);
    void PawnPlr_StopAdditiveTrack();
    object PawnPlr_GetObstacle();
    long PawnPlr_IsQTESuccess();
    void PawnPlr_StartControlled(long);
    void PawnPlr_Play_Fall_Climb();
    void PawnPlr_SetFallClimbing(long);
    void PawnPlr_LaunchObstacleCrossTrack();
    long PawnPlr_GetFallClimbing();
    void PawnPlr_StopControlled();
    void PawnPlr_LaunchNormalTrack();
};

class RS2_PlayerController_libs {
public:
    void PC_LockStick(long);
    void PC_StartSynchro(float, object, vector, vector, long, long, long, long, long);
    void PC_SetInvincibility(long);
    long PC_IsSynchroFinished();
    SCR* PC_GetCamera();
    void PC_SetFixedCamera(long);
};

class RS2_Cam_FPS_libs {
public:
    void CamFPS_StartControlled(long);
};

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    char m_pad8[0x28 - 0x8];
    virtual ~RS2_Action_Template_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    virtual long Action_GetInterruptingAction(long);
};

class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    RS2_Action_Template(SCR* scr);
    virtual ~RS2_Action_Template();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

class RS2_Action_FallClimb_libs : public RS2_Action_Template {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    long m_fnInit;       // 0x34
    RS2_Action_FallClimb_libs(SCR* scr);
    virtual ~RS2_Action_FallClimb_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual long Action_GetNextState();
    float FallClimb_GetAngleVec(vector& a, vector& b);
    static void FallClimb_Functions_StaticInit();
    long FallClimb_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define FC_PAWN() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xe4)))
#define FC_PC() ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xe8)))
#define FC_VAR(off) (*(long*)((char*)m_vars + (off)))
#define FC_VEC(off) (*(vector*)((char*)m_vars + (off)))

// Action_Init__25RS2_Action_FallClimb_libsFv
void RS2_Action_FallClimb_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
}

// FallClimb_GetAngleVec__25RS2_Action_FallClimb_libsFR6vectorR6vector
float RS2_Action_FallClimb_libs::FallClimb_GetAngleVec(vector& a, vector& b) {
    SCR2CPP_Context ctx(m_scr);
    float f = MTH_FloatACos_C(MTH_VecDotProduct_C(&a, &b));
    return f;
}

inline vector FC_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector FC_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
inline vector FC_BankOf(OBJ* o) { vector r; OBJ_BankingGet_C(o, &r); return r; }
inline const vector& FC_Ref(const vector& v) { return v; }
inline vector FC_G2L(OBJ* o, const vector& v) { vector r; MTH_VecGlobalToLocal_C(o, (MTH_tt_Vector3*)&v, &r); return r; }
inline vector FC_L2G(OBJ* o, const vector& v) { vector r; MTH_VecLocalToGlobal_C(o, (MTH_tt_Vector3*)&v, &r); return r; }

// Action_OnEnter__25RS2_Action_FallClimb_libsFv
void RS2_Action_FallClimb_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    FC_PC()->PC_LockStick(1);
    FC_PAWN()->PawnPlr_WMPMixOFF();
    FC_PAWN()->PawnPlr_Attackable(0, 0.0f);
    FC_PAWN()->PawnPlr_StopAdditiveTrack();
    OBJ* owner = MDF_OwnerGet_C((MDF*)*(void**)((char*)m_vars + 0xe4));
    object obst = FC_PAWN()->PawnPlr_GetObstacle();
    vector sight2;
    const vector* a;
    const vector* b;
    FC_VEC(0xfc) = FC_G2L((OBJ*)obst.m_handle, vector(b->x - a->x, b->y - a->y, (b = &FC_PosOf(owner))->z - (a = &FC_PosOf((OBJ*)obst.m_handle))->z));
    *(float*)((char*)m_vars + 0x100) = -0.0100f;
    *(float*)((char*)m_vars + 0x104) = 0.0f;
    FC_VEC(0xfc) = FC_Ref(vector(a->x + b->x, a->y + b->y, (a = &FC_PosOf((OBJ*)obst.m_handle))->z + (b = &FC_L2G((OBJ*)obst.m_handle, FC_VEC(0xfc)))->z));
    FC_VEC(0xf0) = FC_Ref(vector(-a->x, -a->y, -(a = &FC_SightOf((OBJ*)obst.m_handle))->z));
    FC_VEC(0x108) = FC_BankOf((OBJ*)obst.m_handle);
    OBJ_SightGet_C(m_obj, &sight2);
    float angle = FallClimb_GetAngleVec(FC_VEC(0xf0), sight2);
    float f31 = 0.15f * angle;
    FC_PC()->PC_StartSynchro(f31, object(), FC_VEC(0xfc), FC_VEC(0xf0), 1, 1, 1, 0, 0);
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))->PC_SetInvincibility(1);
}

// Action_bUpdate__25RS2_Action_FallClimb_libsFv
long RS2_Action_FallClimb_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (FC_PC()->PC_IsSynchroFinished() != 0) {
        if (FC_VAR(0x118) == 0) {
            OBJ* own = MDF_OwnerGet_C((MDF*)*(void**)((char*)m_vars + 0xe4));
            OBJ_SightSet_C(own, (MTH_tt_Vector3*)((char*)m_vars + 0xf0), (MTH_tt_Vector3*)((char*)m_vars + 0x108));
            FC_VAR(0x118) = 1;
        }
    }
    if (FC_VAR(0x114) == 0) {
        FC_VAR(0x114) = 1;
        FC_PAWN()->PawnPlr_StartControlled(0);
        ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject(FC_PC()->PC_GetCamera()))->CamFPS_StartControlled(0);
        FC_PAWN()->PawnPlr_Play_Fall_Climb();
        FC_PAWN()->PawnPlr_SetFallClimbing(1);
        FC_PAWN()->PawnPlr_LaunchObstacleCrossTrack();
        return 1;
    }
    if (FC_PAWN()->PawnPlr_GetFallClimbing() != 0) {
        return 1;
    }
    FC_VAR(0x114) = 0;
    FC_VAR(0x118) = 0;
    FC_PAWN()->PawnPlr_StopControlled();
    FC_PC()->PC_SetFixedCamera(0);
    FC_PAWN()->PawnPlr_LaunchNormalTrack();
    return 0;
}

// Action_GetNextState__25RS2_Action_FallClimb_libsFv
long RS2_Action_FallClimb_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    FC_PC()->PC_LockStick(0);
    FC_PAWN()->PawnPlr_Attackable(1, 0.0f);
    if (FC_PAWN()->PawnPlr_IsQTESuccess() != 0) {
        return 0;
    }
    return 7;
}

// __ct__25RS2_Action_FallClimb_libsFP3SCR
RS2_Action_FallClimb_libs::RS2_Action_FallClimb_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_fnInit = FallClimb_Functions_Init(scr);
}

// __dt__25RS2_Action_FallClimb_libsFv
RS2_Action_FallClimb_libs::~RS2_Action_FallClimb_libs() {}

// StaticInit__25RS2_Action_FallClimb_libsFv
void RS2_Action_FallClimb_libs::StaticInit() { FallClimb_Functions_StaticInit(); }

// Init__25RS2_Action_FallClimb_libsFP3SCR
void RS2_Action_FallClimb_libs::Init(SCR* scr) { m_fnInit = FallClimb_Functions_Init(scr); }

// FallClimb_Functions_StaticInit__25RS2_Action_FallClimb_libsFv
void RS2_Action_FallClimb_libs::FallClimb_Functions_StaticInit() {}

// FallClimb_Functions_Init__25RS2_Action_FallClimb_libsFP3SCR
long RS2_Action_FallClimb_libs::FallClimb_Functions_Init(SCR* scr) { return 0; }
