#include "ai2cpp/scr2cpp.h"

void* SCR_go_GetNativeObject(SCR* scr);

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_WMPMixOFF();
    long PawnPlr_IsKatanaActivated();
    long PawnPlr_IsSwordDisplayed();
    long PawnPlr_IsDrawingKatana();
    long PawnPlr_IsSheathingNeeded();
    void PawnPlr_Play_SheathOrDrawKatana(long);
    long PawnPlr_IsSheathingKatana();
    void PawnPlr_DisableSheathingNeeded();
    void PawnPlr_Play_WaitNeutral();
    long PawnPlr_IsSwordFirstDrawing();
    void PawnPlr_DisplaySword(long);
    long PawnPlr_IsSheathingGun();
    long PawnPlr_IsGunDisplayed();
    void PawnPlr_DisplayGun(long);
};

class RS2_PlayerController_libs {
public:
    long PC_GetLastAction();
    long PC_Context_HasCtx(long);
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
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

class RS2_Action_WaitNeutral_libs : public RS2_Action_Template {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    long m_fnInit;       // 0x34
    RS2_Action_WaitNeutral_libs(SCR* scr);
    virtual ~RS2_Action_WaitNeutral_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    static void WaitNeutral_Functions_StaticInit();
    long WaitNeutral_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define WN_VAR(off) (*(long*)((char*)m_vars + (off)))
#define WN_SCR(off) (*(SCR**)((char*)m_vars + (off)))
#define WN_PAWN(off) ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(WN_SCR(off)))
#define WN_PC(off) ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(WN_SCR(off)))

// Action_Init__27RS2_Action_WaitNeutral_libsFv
void RS2_Action_WaitNeutral_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    WN_VAR(0x20) = 1;
    WN_VAR(0x40) = 0x1e;
    WN_VAR(0x54) = 0x22;
    WN_VAR(0x28) = 2;
    WN_VAR(0x2c) = 0xf;
    WN_VAR(0x4c) = 0x1d;
    WN_VAR(0x34) = 0x1c;
    WN_VAR(0x74) = 0x2d;
    WN_VAR(0x5c) = 0x28;
    WN_VAR(0x44) = 0x20;
    WN_VAR(0x64) = 0x29;
    WN_VAR(0x70) = 0x2c;
    WN_VAR(0x84) = 0x13;
    WN_VAR(0x30) = 0x12;
    WN_VAR(0x88) = 0x30;
    WN_VAR(0x78) = 0x35;
    WN_VAR(0xb4) = 5;
    WN_VAR(0xc0) = 0x3b;
}

// Action_OnEnter__27RS2_Action_WaitNeutral_libsFv
void RS2_Action_WaitNeutral_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    WN_PAWN(0xe4)->PawnPlr_WMPMixOFF();
    if (WN_PAWN(0xe4)->PawnPlr_IsKatanaActivated() != 0) {
        if (WN_PAWN(0xe4)->PawnPlr_IsSwordDisplayed() == 0) {
            if (WN_PAWN(0xe4)->PawnPlr_IsDrawingKatana() == 0) {
                goto check_sheathing;
            }
        }
        if (WN_PC(0xe8)->PC_GetLastAction() == 0x1c || WN_PC(0xe8)->PC_GetLastAction() == 0x35 ||
            WN_PC(0xe8)->PC_GetLastAction() == 0x13 || WN_PC(0xe8)->PC_GetLastAction() == 0xf) {
            if (WN_PAWN(0xe4)->PawnPlr_IsSheathingNeeded() == 0) {
                goto check_sheathing;
            }
        }
        WN_PAWN(0xe4)->PawnPlr_Play_SheathOrDrawKatana(1);
    }
check_sheathing:
    if (WN_PAWN(0xe4)->PawnPlr_IsSheathingKatana() != 0) {
        WN_VAR(0xf0) = 1;
    }
    WN_PAWN(0xe4)->PawnPlr_DisableSheathingNeeded();
    if (WN_PC(0xe8)->PC_Context_HasCtx(3) == 0) {
        if (WN_VAR(0xf0) == 0) {
            WN_PAWN(0xe4)->PawnPlr_Play_WaitNeutral();
        }
    }
}

// Action_bUpdate__27RS2_Action_WaitNeutral_libsFv
long RS2_Action_WaitNeutral_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (WN_VAR(0x10) == -1) {
        long v14 = WN_VAR(0x14);
        if (v14 == 0 || v14 == -1) {
            goto body;
        }
    }
    return 0;
body:
    {
        if (WN_PC(0xe8)->PC_Context_HasCtx(3) == 0) {
            if (WN_VAR(0xf0) != 0) {
                if (WN_PAWN(0xe4)->PawnPlr_IsSheathingKatana() == 0) {
                    WN_PAWN(0xe4)->PawnPlr_Play_WaitNeutral();
                    WN_VAR(0xf0) = 0;
                }
            }
        }
        if (WN_PC(0xe8)->PC_Context_HasCtx(3) == 0) {
            if (WN_VAR(0xf0) == 0) {
                if (WN_PAWN(0xe4)->PawnPlr_IsSwordDisplayed() != 0) {
                    if (WN_PAWN(0xe4)->PawnPlr_IsSwordFirstDrawing() == 0) {
                        WN_PAWN(0xe4)->PawnPlr_DisplaySword(0);
                        WN_PAWN(0xe4)->PawnPlr_Play_WaitNeutral();
                    }
                }
            }
            if (WN_PAWN(0xe4)->PawnPlr_IsSheathingGun() == 0) {
                if (WN_PAWN(0xe4)->PawnPlr_IsGunDisplayed() != 0) {
                    WN_PAWN(0xe4)->PawnPlr_DisplayGun(0);
                    WN_PAWN(0xe4)->PawnPlr_Play_WaitNeutral();
                }
            }
        }
        return 1;
    }
}

// Action_Reinit__27RS2_Action_WaitNeutral_libsFv
void RS2_Action_WaitNeutral_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    WN_VAR(0xf0) = 0;
}

// __ct__27RS2_Action_WaitNeutral_libsFP3SCR
RS2_Action_WaitNeutral_libs::RS2_Action_WaitNeutral_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_fnInit = WaitNeutral_Functions_Init(scr);
}

// __dt__27RS2_Action_WaitNeutral_libsFv
RS2_Action_WaitNeutral_libs::~RS2_Action_WaitNeutral_libs() {}

// StaticInit__27RS2_Action_WaitNeutral_libsFv
void RS2_Action_WaitNeutral_libs::StaticInit() {
    WaitNeutral_Functions_StaticInit();
}

// Init__27RS2_Action_WaitNeutral_libsFP3SCR
void RS2_Action_WaitNeutral_libs::Init(SCR* scr) {
    m_fnInit = WaitNeutral_Functions_Init(scr);
}

// WaitNeutral_Functions_Init__27RS2_Action_WaitNeutral_libsFP3SCR
long RS2_Action_WaitNeutral_libs::WaitNeutral_Functions_Init(SCR* scr) {
    return 0;
}

// WaitNeutral_Functions_StaticInit__27RS2_Action_WaitNeutral_libsFv
void RS2_Action_WaitNeutral_libs::WaitNeutral_Functions_StaticInit() {}
