#include "ai2cpp/interfaces.h"

void* SCR_go_GetNativeObject(SCR* scr);
long SCR_HasLib_C(SCR* scr, unsigned long lib);
extern unsigned long lbl_1_bss_250;

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_WMPMixOFF();
    void PawnPlr_DisplayGun(long);
    void PawnPlr_DisplaySword(long);
    void PawnPlr_Power_LiftStart();
    void PawnPlr_Power_LiftUpdate();
    void PawnPlr_Power_LiftEnd();
    void PawnPlr_PowerChargeEnd();
};

class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};

class RS2_PlayerController_libs {
public:
    long PC_IsIngredientRunnning();
    SCR* PC_GetNearIngredient();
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

class RS2_Action_Power_Lift_libs : public RS2_Action_Template {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    long m_fnInit;       // 0x34
    RS2_Action_Power_Lift_libs(SCR* scr);
    virtual ~RS2_Action_Power_Lift_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    static void Power_Lift_Functions_StaticInit();
    long Power_Lift_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define PL_VAR(off) (*(long*)((char*)m_vars + (off)))
#define PL_SCR(off) (*(SCR**)((char*)m_vars + (off)))
#define PL_PAWN(off) ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(PL_SCR(off)))
#define PL_PAWNB(off) ((RS2_Pawn_libs*)SCR_go_GetNativeObject(PL_SCR(off)))
#define PL_PC(off) ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(PL_SCR(off)))

// Action_Init__26RS2_Action_Power_Lift_libsFv
void RS2_Action_Power_Lift_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    PL_VAR(0x1c) = 1;
    PL_VAR(0x20) = 1;
    PL_VAR(0x28) = 2;
    PL_VAR(0x4c) = 0x1d;
    PL_VAR(0x84) = 0x13;
    PL_VAR(0x30) = 0x12;
    PL_VAR(0x44) = 0x20;
    PL_VAR(0xb0) = 3;
}

// Action_OnEnter__26RS2_Action_Power_Lift_libsFv
void RS2_Action_Power_Lift_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    PL_PAWN(0xe4)->PawnPlr_WMPMixOFF();
    PL_PAWN(0xe4)->PawnPlr_DisplayGun(0);
    PL_PAWN(0xe4)->PawnPlr_DisplaySword(1);
    PL_PAWN(0xe4)->PawnPlr_Power_LiftStart();
}

// Action_bUpdate__26RS2_Action_Power_Lift_libsFv
long RS2_Action_Power_Lift_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    PL_PAWN(0xe4)->PawnPlr_Power_LiftUpdate();
    if (PL_VAR(0x10) == -1) {
        if (PL_PAWNB(0xe4)->Pawn_IsAnimFinished() == 0) {
            goto body;
        }
    }
    return 0;
body:
    if (PL_PC(0xe8)->PC_IsIngredientRunnning() != 0) {
        if (PL_VAR(0xec) == 0) {
            PL_VAR(0xec) = 1;
            SCR* near = PL_PC(0xe8)->PC_GetNearIngredient();
            if (near != 0) {
                if (SCR_HasLib_C(near, lbl_1_bss_250) != 0) {
                    ((SCR2CPP_BaseModel*)SCR_go_GetNativeObject(near))->Cast_Ingredient_LIB()->LibIngredient_Hit();
                }
            }
        }
    }
    return 1;
}

// Action_Reinit__26RS2_Action_Power_Lift_libsFv
void RS2_Action_Power_Lift_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    PL_VAR(0xec) = 0;
}

// Action_GetNextState__26RS2_Action_Power_Lift_libsFv
long RS2_Action_Power_Lift_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    PL_PAWN(0xe4)->PawnPlr_Power_LiftEnd();
    if (PL_PC(0xe8)->PC_IsIngredientRunnning() != 0) {
        PL_PAWN(0xe4)->PawnPlr_PowerChargeEnd();
        return 0x30;
    }
    long idx = PL_VAR(0x10);
    if (idx != -1) {
        PL_VAR(0x10) = -1;
        PL_PAWN(0xe4)->PawnPlr_PowerChargeEnd();
        return *(long*)((char*)m_vars + 0x1c + (idx << 2));
    }
    PL_PAWN(0xe4)->PawnPlr_PowerChargeEnd();
    return 0;
}

// __ct__26RS2_Action_Power_Lift_libsFP3SCR
RS2_Action_Power_Lift_libs::RS2_Action_Power_Lift_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_fnInit = Power_Lift_Functions_Init(scr);
}

// __dt__26RS2_Action_Power_Lift_libsFv
RS2_Action_Power_Lift_libs::~RS2_Action_Power_Lift_libs() {}

// StaticInit__26RS2_Action_Power_Lift_libsFv
void RS2_Action_Power_Lift_libs::StaticInit() {
    Power_Lift_Functions_StaticInit();
}

// Init__26RS2_Action_Power_Lift_libsFP3SCR
void RS2_Action_Power_Lift_libs::Init(SCR* scr) {
    m_fnInit = Power_Lift_Functions_Init(scr);
}

// Power_Lift_Functions_Init__26RS2_Action_Power_Lift_libsFP3SCR
long RS2_Action_Power_Lift_libs::Power_Lift_Functions_Init(SCR* scr) {
    return 0;
}

// Power_Lift_Functions_StaticInit__26RS2_Action_Power_Lift_libsFv
void RS2_Action_Power_Lift_libs::Power_Lift_Functions_StaticInit() {
    lbl_1_bss_250 = 0x1a3039f8;
}
