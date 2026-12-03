#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct Root;

class RS2_PlayerController_libs {
public:
    long PC_GetInput();
    long PC_IsHitGiven();
};

class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};

class RS2_Pawn_Player_libs : public RS2_Pawn_libs {
public:
    void PawnPlr_ParadeSlashStart();
    long PawnPlr_GetUseAnimForSlash();
    void PawnPlr_WMPMixOFF();
    void PawnPlr_ActivateArmProceduralRotation();
    void PawnPlr_WaitWithKatanaUpdateDuringPowerSlash();
    void PawnPlr_ParadeSlashUpdate();
    long PawnPlr_IsTrailActive();
    void PawnPlr_DeactivateArmProceduralRotation();
    void PawnPlr_WMPKatanaUpdate();
    void PawnPlr_ParadeSlashEnd();
    void PawnPlr_Play_KatanaEndPosesMixOff();
};

class RS2_InputManager_libs {
public:
    void InputManager_OnlyParadeSlashes(long);
    long InputManager_IsWiimoteBouncing();
};

void* SCR_go_GetNativeObject(SCR* scr);
float SlowMotion_GetRealDT(SCR* scr, object o);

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
};

class RS2_Action_ParadeSlash_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    long m_paradeFuncs;   // 0x34
    RS2_Action_ParadeSlash_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_ParadeSlash_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    static void ParadeSlash_Functions_StaticInit();
    long ParadeSlash_Functions_Init(SCR* scr);
};

void RS2_Action_ParadeSlash_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    FLD(long, m_vars, 0x1c) = 0x1f;
    FLD(long, m_vars, 0x20) = 1;
    FLD(long, m_vars, 0x40) = 0x1e;
    FLD(long, m_vars, 0x54) = 0x22;
    FLD(long, m_vars, 0x28) = 2;
    FLD(long, m_vars, 0x34) = 0x24;
    FLD(long, m_vars, 0xfc) = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))->PC_GetInput();
}

void RS2_Action_ParadeSlash_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_ParadeSlashStart();
    if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_GetUseAnimForSlash()) {
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_WMPMixOFF();
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_ActivateArmProceduralRotation();
    }
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_WaitWithKatanaUpdateDuringPowerSlash();
    ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xfc)))->InputManager_OnlyParadeSlashes(1);
}

long RS2_Action_ParadeSlash_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    long slash = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_GetUseAnimForSlash();
    if (FLD(long, m_vars, 0x10) == 6) {
        if (FLD(float, m_vars, 0x18) >= FLD(float, m_vars, 0x0)) {
            return 0;
        }
    }
    if (slash == 0) {
        if (!((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xfc)))->InputManager_IsWiimoteBouncing()) {
            return 0;
        }
    }
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))->PC_IsHitGiven();
    if (slash != 0) {
        if (FLD(long, m_vars, 0xf0) == 0) {
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_ParadeSlashUpdate();
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_WaitWithKatanaUpdateDuringPowerSlash();
            if (((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->Pawn_IsAnimFinished()) {
                if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_IsTrailActive() == 0) {
                    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_DeactivateArmProceduralRotation();
                    FLD(long, m_vars, 0xf0) = 1;
                }
            }
        }
    }
    if (FLD(long, m_vars, 0xf0) != 0) {
        float dt = SlowMotion_GetRealDT(m_scr, *(object*)&m_obj);
        FLD(float, m_vars, 0xf8) = FLD(float, m_vars, 0xf8) + dt;
        if (FLD(float, m_vars, 0xf8) >= 0.3f) {
            return 0;
        }
    }
    if (slash == 0) {
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_WMPKatanaUpdate();
    }
    return 1;
}

void RS2_Action_ParadeSlash_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    FLD(long, m_vars, 0xf0) = 0;
    FLD(long, m_vars, 0xf4) = 0;
    FLD(float, m_vars, 0xf8) = 0.0f;
    ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xfc)))->InputManager_OnlyParadeSlashes(0);
}

long RS2_Action_ParadeSlash_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_ParadeSlashEnd();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_KatanaEndPosesMixOff();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_DeactivateArmProceduralRotation();
    if (FLD(long, m_vars, 0x10) == 6) {
        if (FLD(long, m_vars, 0x14) == 9) {
            return 0x24;
        }
        if (FLD(long, m_vars, 0x14) == 1) {
            return 0x1c;
        }
        return 0x1f;
    }
    return 0;
}

#pragma dont_inline on
void RS2_Action_ParadeSlash_libs::ParadeSlash_Functions_StaticInit() {}

long RS2_Action_ParadeSlash_libs::ParadeSlash_Functions_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

RS2_Action_ParadeSlash_libs::RS2_Action_ParadeSlash_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_paradeFuncs = ParadeSlash_Functions_Init(scr);
}

RS2_Action_ParadeSlash_libs::~RS2_Action_ParadeSlash_libs() {}

void RS2_Action_ParadeSlash_libs::StaticInit() {
    ParadeSlash_Functions_StaticInit();
}

void RS2_Action_ParadeSlash_libs::Init(SCR* scr) {
    m_paradeFuncs = ParadeSlash_Functions_Init(scr);
}
