#include "ai2cpp/interfaces.h"

void* SCR_go_GetNativeObject(SCR* scr);

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_WMPMixOFF();
    void PawnPlr_SlashStart();
    void PawnPlr_ActivateArmProceduralRotation();
    void PawnPlr_WaitWithKatanaUpdateDuringPowerSlash();
    void PawnPlr_SlashUpdate();
    long PawnPlr_IsSlashFinished();
    long PawnPlr_IsTrailActive();
    void PawnPlr_Sfx_ComboCharge_SetDisplay(long, long);
    void PawnPlr_SlashEnd();
    void PawnPlr_Play_KatanaEndPosesMixOff();
    void PawnPlr_DeactivateArmProceduralRotation();
    long PawnPlr_IsSwordDisplayed();
};

class RS2_PlayerController_libs {
public:
    void PC_LockStick(long);
    void PC_AttackStart();
    long PC_Context_GetIdle();
    long PC_GetSlashPower();
    void PC_ResetSpamSlash();
    SCR* PC_GetCamera();
    void PC_ResetComboCounter();
};

class RS2_Cam_FPS_libs {
public:
    void CamFPS_StopProceduralSlash(float);
};

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Action_functions_Init_14;   // 0x14
    void* m_Action_Public_Init_18;   // 0x18
    // own part ends at 0x1C (virtual Root starts there in a standalone object)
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
    // non-virtual members (from the original symbols; return types inferred, check them)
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
    // own part ends at 0x28 (virtual Root starts there in a standalone object)
    RS2_Action_Template(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
    // non-virtual members (from the original symbols; return types inferred, check them)
    static RS2_Action_Template* Create(SCR*);
};

class RS2_Action_PowerSlash_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    long m_PowerSlash_Functions_Init_34;   // 0x34
    // own part ends at 0x38 (virtual Root starts there in a standalone object)
    RS2_Action_PowerSlash_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_PowerSlash_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    // non-virtual members (from the original symbols; return types inferred, check them)
    long PowerSlash_Functions_Init(SCR*);
    static void PowerSlash_Functions_StaticInit();
};


#define PSV(off) (*(long*)((char*)m_vars + (off)))
#define PSF(off) (*(float*)((char*)m_vars + (off)))
#define PSP(off) ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + (off))))
#define PSC(off) ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + (off))))

// Action_Init__26RS2_Action_PowerSlash_libsFv
void RS2_Action_PowerSlash_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    PSV(0x1c) = 0x1f;
    PSV(0x20) = 1;
    PSV(0x40) = 0x1e;
    PSV(0x54) = 0x1d;
    PSV(0x28) = 2;
    PSV(0x34) = 0x1c;
    PSV(0x50) = 0x23;
    PSV(0x6c) = 0x2b;
    PSV(0x4c) = 0x1d;
    PSV(0x84) = 0x13;
    PSV(0x70) = 0x2c;
    PSV(0x78) = 0x35;
    PSV(0x74) = 0x2d;
}

// Action_OnEnter__26RS2_Action_PowerSlash_libsFv
void RS2_Action_PowerSlash_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    PSC(0xe8)->PC_LockStick(1);
    PSC(0xe8)->PC_AttackStart();
    PSP(0xe4)->PawnPlr_WMPMixOFF();
    PSP(0xe4)->PawnPlr_SlashStart();
    PSP(0xe4)->PawnPlr_ActivateArmProceduralRotation();
    PSP(0xe4)->PawnPlr_WaitWithKatanaUpdateDuringPowerSlash();
}

// Action_bUpdate__26RS2_Action_PowerSlash_libsFv
long RS2_Action_PowerSlash_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    float thr;
    if (PSV(0x10) != -1 && PSF(0x18) >= PSF(0x0)) {
        return 0;
    }
    if (PSV(0xec) == 0) {
        PSP(0xe4)->PawnPlr_SlashUpdate();
        PSP(0xe4)->PawnPlr_WaitWithKatanaUpdateDuringPowerSlash();
        if (PSP(0xe4)->PawnPlr_IsSlashFinished() != 0) {
            if (PSP(0xe4)->PawnPlr_IsTrailActive() == 0) {
                PSV(0xec) = 1;
            }
        }
    }
    if (PSV(0xec) == 0) {
        goto R1;
    }
    if (PSC(0xe8)->PC_Context_GetIdle() == 0x1e) {
        return 0;
    }
    thr = 0.0f;
    if (PSC(0xe8)->PC_GetSlashPower() == 2) {
        goto X;
    }
    if (PSC(0xe8)->PC_GetSlashPower() != 1) {
        goto C;
    }
X:
    thr = 0.5f;
    goto END;
C:
    if (PSC(0xe8)->PC_GetSlashPower() == 4) {
        thr = 0.75f;
    }
END:
    if (PSF(0x18) >= thr) {
        return 0;
    }
R1:
    return 1;
}

// Action_Reinit__26RS2_Action_PowerSlash_libsFv
void RS2_Action_PowerSlash_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    PSV(0xec) = 0;
    PSF(0xf0) = 0.0f;
    PSP(0xe4)->PawnPlr_Sfx_ComboCharge_SetDisplay(0, 0);
}

// NONMATCHING: 99.2% register allocation of the m_vars pointer around the -1 check
// Action_GetNextState__26RS2_Action_PowerSlash_libsFv
long RS2_Action_PowerSlash_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    PSP(0xe4)->PawnPlr_SlashEnd();
    PSP(0xe4)->PawnPlr_Play_KatanaEndPosesMixOff();
    PSP(0xe4)->PawnPlr_DeactivateArmProceduralRotation();
    if (PSV(0x10) != 6) {
        PSC(0xe8)->PC_ResetSpamSlash();
        ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject(PSC(0xe8)->PC_GetCamera()))->CamFPS_StopProceduralSlash(0.5f);
    }
    if (PSV(0x10) != 3) {
        PSC(0xe8)->PC_ResetComboCounter();
    }
    char* vp = (char*)m_vars;
    long idx = *(long*)(vp + 0x10);
    if (idx == -1) {
        goto M0;
    }
    *(long*)(vp + 0x10) = -1;
    long nxt = PSV(0x1c + idx * 4);
    return nxt;
M0:
    return 0;
}

// __ct__26RS2_Action_PowerSlash_libsFP3SCR
RS2_Action_PowerSlash_libs::RS2_Action_PowerSlash_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_PowerSlash_Functions_Init_34 = PowerSlash_Functions_Init(scr);
}

// __dt__26RS2_Action_PowerSlash_libsFv
RS2_Action_PowerSlash_libs::~RS2_Action_PowerSlash_libs() {}

// StaticInit__26RS2_Action_PowerSlash_libsFv
void RS2_Action_PowerSlash_libs::StaticInit() {
    PowerSlash_Functions_StaticInit();
}

// Init__26RS2_Action_PowerSlash_libsFP3SCR
void RS2_Action_PowerSlash_libs::Init(SCR* scr) {
    m_PowerSlash_Functions_Init_34 = PowerSlash_Functions_Init(scr);
}

// PowerSlash_Functions_StaticInit__26RS2_Action_PowerSlash_libsFv
void RS2_Action_PowerSlash_libs::PowerSlash_Functions_StaticInit() {}

// PowerSlash_Functions_Init__26RS2_Action_PowerSlash_libsFP3SCR
long RS2_Action_PowerSlash_libs::PowerSlash_Functions_Init(SCR* scr) {
    return 0;
}
