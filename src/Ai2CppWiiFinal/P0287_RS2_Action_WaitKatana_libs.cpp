#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
void* SCR_go_GetNativeObject(SCR* scr);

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

class RS2_PlayerController_libs {
public:
    void PC_DisableSwordCursor();
    long PC_GetLastAction();
    long PC_IsWMPActive();
    long PC_Context_HasCtx(long);
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_DeactivatePosingBreath();
    void PawnPlr_WMPMixOFF();
    long PawnPlr_IsSwordDisplayed();
    long PawnPlr_IsSheathingKatana();
    void PawnPlr_Play_SheathOrDrawKatana(long);
    long PawnPlr_IsDrawingKatana();
    void PawnPlr_DisplayGun(long);
    void PawnPlr_DisplaySword(long);
    void PawnPlr_ActivatePosingBreath();
    void PawnPlr_WMPUpdateBlend(long);
    void PawnPlr_WMPKatanaStart(long);
    void PawnPlr_WaitWithKatanaUpdate();
    void PawnPlr_WaitKatanaEnd();
    void PawnPlr_WMPKatanaUpdate();
};

class RS2_Action_WaitKatana_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    void* m_WaitKatana_Functions_Init_34;   // 0x34
    RS2_Action_WaitKatana_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_WaitKatana_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    long WaitKatana_Functions_Init(SCR*);
    static void WaitKatana_Functions_StaticInit();
};

#define PAWN_PL() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))
#define PC_PL() ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))

// Action_Init__26RS2_Action_WaitKatana_libsFv
void RS2_Action_WaitKatana_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    FLD(long, m_vars, 0x1c) = 0x1f;
    FLD(long, m_vars, 0x40) = 0x1e;
    FLD(long, m_vars, 0x54) = 0x22;
    FLD(long, m_vars, 0x28) = 2;
    FLD(long, m_vars, 0x2c) = 0xf;
    FLD(long, m_vars, 0x34) = 0x1c;
    FLD(long, m_vars, 0x74) = 0x2d;
    FLD(long, m_vars, 0x4c) = 0x1d;
    FLD(long, m_vars, 0x64) = 0x29;
    FLD(long, m_vars, 0x44) = 0x20;
    FLD(long, m_vars, 0x70) = 0x2c;
    FLD(long, m_vars, 0x84) = 0x13;
    FLD(long, m_vars, 0x30) = 0x12;
    FLD(long, m_vars, 0x88) = 0x30;
    FLD(long, m_vars, 0x78) = 0x35;
    FLD(long, m_vars, 0xb4) = 5;
}

// Action_bUpdate__26RS2_Action_WaitKatana_libsFv
long RS2_Action_WaitKatana_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (FLD(long, m_vars, 0x10) != -1) {
        PAWN_PL()->PawnPlr_WaitKatanaEnd();
        return 0;
    }
    if (FLD(long, m_vars, 0xec) != 0) {
        if (PAWN_PL()->PawnPlr_IsDrawingKatana() == 0) {
            PAWN_PL()->PawnPlr_WMPKatanaStart(0);
            FLD(long, m_vars, 0xec) = 0;
        }
    }
    if (PC_PL()->PC_Context_HasCtx(3) == 0) {
        if (FLD(long, m_vars, 0xec) != 0) {
            if (PAWN_PL()->PawnPlr_IsDrawingKatana() == 0) {
                return 1;
            }
        }
    }
    PAWN_PL()->PawnPlr_WMPKatanaUpdate();
    return 1;
}

// Action_OnEnter__26RS2_Action_WaitKatana_libsFv
void RS2_Action_WaitKatana_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    if (PAWN_PL()->PawnPlr_IsSwordDisplayed() == 0 || PAWN_PL()->PawnPlr_IsSheathingKatana() != 0) {
        if (PC_PL()->PC_GetLastAction() != 0x1e) {
            PAWN_PL()->PawnPlr_Play_SheathOrDrawKatana(0);
        }
    }
    if (PAWN_PL()->PawnPlr_IsDrawingKatana() != 0) {
        FLD(long, m_vars, 0xec) = 1;
    }
    PAWN_PL()->PawnPlr_DisplayGun(0);
    PAWN_PL()->PawnPlr_DisplaySword(1);
    PAWN_PL()->PawnPlr_WMPMixOFF();
    PAWN_PL()->PawnPlr_ActivatePosingBreath();
    PAWN_PL()->PawnPlr_WMPUpdateBlend(0);
    if (PC_PL()->PC_IsWMPActive() != 0 && FLD(long, m_vars, 0xec) == 0) {
        PAWN_PL()->PawnPlr_WMPKatanaStart(0);
    } else {
        PAWN_PL()->PawnPlr_WaitWithKatanaUpdate();
    }
}

// Action_Reinit__26RS2_Action_WaitKatana_libsFv
void RS2_Action_WaitKatana_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    FLD(long, m_vars, 0xec) = 0;
}

// Action_GetNextState__26RS2_Action_WaitKatana_libsFv
long RS2_Action_WaitKatana_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    PC_PL()->PC_DisableSwordCursor();
    PAWN_PL()->PawnPlr_DeactivatePosingBreath();
    PAWN_PL()->PawnPlr_WMPMixOFF();
    if (FLD(long, m_vars, 0x10) != -1) {
        long idx = FLD(long, m_vars, 0x10);
        FLD(long, m_vars, 0x10) = -1;
        long rv = FLD(long, (char*)m_vars + idx * 4, 0x1c);
        return rv;
    }
    return 0;
}

// __ct__26RS2_Action_WaitKatana_libsFP3SCR
RS2_Action_WaitKatana_libs::RS2_Action_WaitKatana_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_WaitKatana_Functions_Init_34 = (void*)WaitKatana_Functions_Init(scr);
}

// __dt__26RS2_Action_WaitKatana_libsFv
RS2_Action_WaitKatana_libs::~RS2_Action_WaitKatana_libs() {}

// StaticInit__26RS2_Action_WaitKatana_libsFv
void RS2_Action_WaitKatana_libs::StaticInit() {
    WaitKatana_Functions_StaticInit();
}

// Init__26RS2_Action_WaitKatana_libsFP3SCR
void RS2_Action_WaitKatana_libs::Init(SCR* scr) {
    m_WaitKatana_Functions_Init_34 = (void*)WaitKatana_Functions_Init(scr);
}

// WaitKatana_Functions_StaticInit__26RS2_Action_WaitKatana_libsFv
void RS2_Action_WaitKatana_libs::WaitKatana_Functions_StaticInit() {}

// WaitKatana_Functions_Init__26RS2_Action_WaitKatana_libsFP3SCR
long RS2_Action_WaitKatana_libs::WaitKatana_Functions_Init(SCR*) { return 0; }
