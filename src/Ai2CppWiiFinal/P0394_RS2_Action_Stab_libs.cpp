#include "ai2cpp/interfaces.h"

// ---- external declarations (only what this file calls) ----
void* SCR_go_GetNativeObject(SCR* scr);

class RS2_PlayerController_libs {
public:
    long PC_GetCamera();
    void PC_LockStick(long);
    void PC_AttackStart();
    long PC_GetInput();
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_WMPMixOFF();
    void PawnPlr_ActivateArmProceduralRotationStab();
    void PawnPlr_DisplayGun(long);
    void PawnPlr_DisplaySword(long);
    void PawnPlr_StabStart();
    void PawnPlr_StabUpdate();
    long PawnPlr_IsStabFinished();
    void PawnPlr_StabEnd();
    void PawnPlr_Play_KatanaEndPosesMixOff();
    void PawnPlr_DeactivateArmProceduralRotationStab();
};

class RS2_InputManager_libs {
public:
    vector InputManager_GetWiiMotionPlusAnglesXYZ(long);
};

class RS2_Cam_FPS_libs {
public:
    void CamFPS_RequestShake(long, float, float);
};

// ---- class chain (from tools/classgen.py RS2_Action_Stab_libs) ----
class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Action_functions_Init_14;   // 0x14
    void* m_Action_Public_Init_18;   // 0x18
    RS2_Action_Template_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Template_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    virtual long Action_GetInterruptingAction(long);
    float Action_GetTimer();
    long Action_Public_Init(SCR*);
    static void Action_Public_StaticInit();
    void Action_ResetStackedAction();
    long Action_functions_Init(SCR*);
    static void Action_functions_StaticInit();
};

class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_Action_Template(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
    static RS2_Action_Template* Create(SCR*);
};

class RS2_Action_Stab_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    void* m_Stab_Functions_Init_34;   // 0x34
    RS2_Action_Stab_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Stab_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    long Stab_Functions_Init(SCR*);
    static void Stab_Functions_StaticInit();
};

// Action_Init__20RS2_Action_Stab_libsFv
void RS2_Action_Stab_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    *(long*)((char*)m_vars + 0x1c) = 0x1f;
    *(long*)((char*)m_vars + 0x20) = 1;
    *(long*)((char*)m_vars + 0x40) = 0x1e;
    *(long*)((char*)m_vars + 0x54) = 0x1d;
    *(long*)((char*)m_vars + 0x28) = 2;
    *(long*)((char*)m_vars + 0x34) = 0x1c;
    *(long*)((char*)m_vars + 0x50) = 0x23;
    *(long*)((char*)m_vars + 0x6c) = 0x2b;
    *(long*)((char*)m_vars + 0x4c) = 0x1d;
    *(long*)((char*)m_vars + 0x84) = 0x13;
    *(long*)((char*)m_vars + 0x70) = 0x2c;
    *(long*)((char*)m_vars + 0x78) = 0x35;
    *(long*)((char*)m_vars + 0xec) = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe8)))->PC_GetCamera();
}

// NONMATCHING: 99.5% float-constant relocations in the CamFPS_RequestShake branches differ (values equal)
// Action_OnEnter__20RS2_Action_Stab_libsFv
void RS2_Action_Stab_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe8)))->PC_LockStick(1);
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe8)))->PC_AttackStart();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_WMPMixOFF();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_ActivateArmProceduralRotationStab();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_DisplayGun(0);
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_DisplaySword(1);
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_StabStart();
    vector v = ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe8)))->PC_GetInput()))->InputManager_GetWiiMotionPlusAnglesXYZ(0);
    if (v.z > 0.0f) {
        ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xec)))->CamFPS_RequestShake(0x12, 1.0f, 0.0f);
    } else {
        ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xec)))->CamFPS_RequestShake(0x13, 1.0f, 0.0f);
    }
}

// NONMATCHING: 99.9% one branch opcode (cror/bne after fcmpo) chosen differently by the compiler
// Action_bUpdate__20RS2_Action_Stab_libsFv
long RS2_Action_Stab_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_StabUpdate();
    if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_IsStabFinished() == 0) {
        if (*(long*)((char*)m_vars + 0x10) == -1) {
            goto L40;
        }
        if (!(*(float*)((char*)m_vars + 0x18) >= *(float*)m_vars)) {
            goto L40;
        }
    }
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_StabEnd();
    return 0;
L40:
    return 1;
}

// Action_Reinit__20RS2_Action_Stab_libsFv
void RS2_Action_Stab_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
}

// Action_GetNextState__20RS2_Action_Stab_libsFv
long RS2_Action_Stab_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_StabEnd();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_Play_KatanaEndPosesMixOff();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_DeactivateArmProceduralRotationStab();
    long nxt = RS2_Action_Template_libs::Action_GetNextState();
    return nxt;
}

// Stab_Functions_StaticInit__20RS2_Action_Stab_libsFv
#pragma dont_inline on
void RS2_Action_Stab_libs::Stab_Functions_StaticInit() {
}

// Stab_Functions_Init__20RS2_Action_Stab_libsFP3SCR
long RS2_Action_Stab_libs::Stab_Functions_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

// __ct__20RS2_Action_Stab_libsFP3SCR
RS2_Action_Stab_libs::RS2_Action_Stab_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Stab_Functions_Init_34 = (void*)Stab_Functions_Init(scr);
}

// __dt__20RS2_Action_Stab_libsFv
RS2_Action_Stab_libs::~RS2_Action_Stab_libs() {
}

// StaticInit__20RS2_Action_Stab_libsFv
void RS2_Action_Stab_libs::StaticInit() {
    Stab_Functions_StaticInit();
}

// Init__20RS2_Action_Stab_libsFP3SCR
void RS2_Action_Stab_libs::Init(SCR* scr) {
    m_Stab_Functions_Init_34 = (void*)Stab_Functions_Init(scr);
}
