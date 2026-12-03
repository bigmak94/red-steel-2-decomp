#include "ai2cpp/interfaces.h"

void* SCR_go_GetNativeObject(SCR* scr);
long SCR_HasLib_C(SCR* scr, unsigned long lib);
extern unsigned long lbl_1_bss_388;

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_WMPMixOFF();
    void PawnPlr_DisplayGun(long);
    void PawnPlr_DisplaySword(long);
    void PawnPlr_Power_ShockwaveStart();
    void PawnPlr_Power_ShockwaveUpdate();
    void PawnPlr_Power_ShockwaveEnd();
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

class RS2_Action_Power_Shockwave_libs : public RS2_Action_Template {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    long m_fnInit;       // 0x34
    RS2_Action_Power_Shockwave_libs(SCR* scr);
    virtual ~RS2_Action_Power_Shockwave_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual long Action_GetNextState();
    static void Action_Power_Shockwave_Functions_StaticInit();
    long Action_Power_Shockwave_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define SW_VAR(off) (*(long*)((char*)m_vars + (off)))
#define SW_SCR(off) (*(SCR**)((char*)m_vars + (off)))
#define SW_PAWN(off) ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(SW_SCR(off)))
#define SW_PAWNB(off) ((RS2_Pawn_libs*)SCR_go_GetNativeObject(SW_SCR(off)))
#define SW_PC(off) ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(SW_SCR(off)))

// Action_Init__31RS2_Action_Power_Shockwave_libsFv
void RS2_Action_Power_Shockwave_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    SW_VAR(0x1c) = 1;
    SW_VAR(0x20) = 1;
    SW_VAR(0x28) = 2;
    SW_VAR(0x4c) = 0x1d;
    SW_VAR(0x84) = 0x13;
    SW_VAR(0x30) = 0x12;
    SW_VAR(0x44) = 0x20;
}

// Action_bUpdate__31RS2_Action_Power_Shockwave_libsFv
long RS2_Action_Power_Shockwave_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    SW_PAWN(0xe4)->PawnPlr_Power_ShockwaveUpdate();
    if (SW_VAR(0x10) == -1) {
        if (SW_PAWNB(0xe4)->Pawn_IsAnimFinished() == 0) {
            goto body;
        }
    }
    return 0;
body:
    if (SW_PC(0xe8)->PC_IsIngredientRunnning() != 0) {
        SCR* near = SW_PC(0xe8)->PC_GetNearIngredient();
        if ((unsigned long)SW_VAR(0xec) == (unsigned long)near) {
            if (near != 0) {
                if (SCR_HasLib_C(near, lbl_1_bss_388) != 0) {
                    ((SCR2CPP_BaseModel*)SCR_go_GetNativeObject(near))->Cast_Ingredient_LIB()->LibIngredient_Hit();
                }
            }
        }
    }
    return 1;
}

// Action_OnEnter__31RS2_Action_Power_Shockwave_libsFv
void RS2_Action_Power_Shockwave_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    SW_PAWN(0xe4)->PawnPlr_WMPMixOFF();
    SW_PAWN(0xe4)->PawnPlr_DisplayGun(0);
    SW_PAWN(0xe4)->PawnPlr_DisplaySword(1);
    SW_PAWN(0xe4)->PawnPlr_Power_ShockwaveStart();
    if (SW_PC(0xe8)->PC_IsIngredientRunnning() != 0) {
        SW_VAR(0xec) = (long)SW_PC(0xe8)->PC_GetNearIngredient();
    }
}

// Action_GetNextState__31RS2_Action_Power_Shockwave_libsFv
long RS2_Action_Power_Shockwave_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    SW_PAWN(0xe4)->PawnPlr_Power_ShockwaveEnd();
    if (SW_PC(0xe8)->PC_IsIngredientRunnning() != 0) {
        SW_PAWN(0xe4)->PawnPlr_PowerChargeEnd();
        return 0x30;
    }
    long idx = SW_VAR(0x10);
    if (idx != -1) {
        SW_VAR(0x10) = -1;
        SW_PAWN(0xe4)->PawnPlr_PowerChargeEnd();
        return *(long*)((char*)m_vars + 0x1c + (idx << 2));
    }
    SW_PAWN(0xe4)->PawnPlr_PowerChargeEnd();
    return 0;
}

// __ct__31RS2_Action_Power_Shockwave_libsFP3SCR
RS2_Action_Power_Shockwave_libs::RS2_Action_Power_Shockwave_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_fnInit = Action_Power_Shockwave_Functions_Init(scr);
}

// __dt__31RS2_Action_Power_Shockwave_libsFv
RS2_Action_Power_Shockwave_libs::~RS2_Action_Power_Shockwave_libs() {}

// StaticInit__31RS2_Action_Power_Shockwave_libsFv
void RS2_Action_Power_Shockwave_libs::StaticInit() {
    Action_Power_Shockwave_Functions_StaticInit();
}

// Init__31RS2_Action_Power_Shockwave_libsFP3SCR
void RS2_Action_Power_Shockwave_libs::Init(SCR* scr) {
    m_fnInit = Action_Power_Shockwave_Functions_Init(scr);
}

// Action_Power_Shockwave_Functions_StaticInit__31RS2_Action_Power_Shockwave_libsFv
void RS2_Action_Power_Shockwave_libs::Action_Power_Shockwave_Functions_StaticInit() {
    lbl_1_bss_388 = 0x1a3039f8;
}

// Action_Power_Shockwave_Functions_Init__31RS2_Action_Power_Shockwave_libsFP3SCR
long RS2_Action_Power_Shockwave_libs::Action_Power_Shockwave_Functions_Init(SCR* scr) {
    return 0;
}
