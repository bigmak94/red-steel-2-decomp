#include "ai2cpp/scr2cpp.h"

// Forward declarations of classes whose members are called from this file.
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_IsSwordDisplayed();
    void PawnPlr_ActionDeath(long);
    void PawnPlr_Attackable(long, float);
    void PawnPlr_DisplaySword(long);
    void PawnPlr_DisplayGun(long);
    void PawnPlr_StopControlled();
    void PawnPlr_ActionExtraLife();
};
class RS2_PlayerController_libs {
public:
    void PC_LockStick(long);
    void PC_SetInvincibility(long);
    SCR* PC_GetCamera();
};
class RS2_Cam_FPS_libs {
public:
    void CamFPS_StartControlled(long);
    void CamFPS_StopControlled();
};
class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};

void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();

// Base classes (defined in other translation units).
class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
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
};

// Vtable-slot view of this object: slots 5..12 are placeholders, slot 13 is the
// no-argument virtual call made by Action_GetNextState.
class RS2_Action_VCall : public SCR2CPP_BaseModel {
public:
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8();
    virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12();
    virtual long s13();
};

class RS2_Action_ExtraLife_libs : public RS2_Action_Template {
public:
    char m_pad8[0x20];     // 0x8: RS2_Action_Template members
    void* m_vars;          // 0x28
    void* m_initVars;      // 0x2C
    void* m_staticVars;    // 0x30
    void* m_functions;     // 0x34
    RS2_Action_ExtraLife_libs(SCR* scr);
    virtual ~RS2_Action_ExtraLife_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    static void ExtraLife_Functions_StaticInit();
    void* ExtraLife_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define VW(off) (*(long*)((char*)m_vars + (off)))
#define IV(off) (*(long*)((char*)m_initVars + (off)))
#define NAT(off) (SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + (off))))

void RS2_Action_ExtraLife_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    VW(0x1c) = 0x1f;
    VW(0xc8) = -2;
    VW(0x94) = -2;
    VW(0x4c) = -2;
    VW(0x90) = -2;
    VW(0x54) = -2;
    VW(0xc8) = -2;
    VW(0x44) = -2;
    VW(0x5c) = -2;
    VW(0x80) = -2;
    VW(0x98) = -2;
    VW(0xa8) = -2;
    VW(0xc0) = -2;
    VW(0xc4) = -2;
    VW(0xcc) = -2;
}

void RS2_Action_ExtraLife_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    IV(0xf0) = 0;
    if (((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_IsSwordDisplayed()) {
        IV(0xf0) = 1;
    }
    ((RS2_PlayerController_libs*)NAT(0xe8))->PC_LockStick(1);
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_ActionDeath(1);
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_Attackable(0, 0.0f);
    ((RS2_PlayerController_libs*)NAT(0xe8))->PC_SetInvincibility(1);
    SCR* cam = ((RS2_PlayerController_libs*)NAT(0xe8))->PC_GetCamera();
    ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject(cam))->CamFPS_StartControlled(0);
}

long RS2_Action_ExtraLife_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (((RS2_Pawn_libs*)NAT(0xe4))->Pawn_IsAnimFinished()) {
        if (IV(0xec) != 0) {
            return 0;
        }
        IV(0xec) = 1;
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_ActionExtraLife();
    }
    return 1;
}

void RS2_Action_ExtraLife_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    IV(0xec) = 0;
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_Attackable(1, 0.0f);
    ((RS2_PlayerController_libs*)NAT(0xe8))->PC_SetInvincibility(0);
    if (IV(0xf0) != 0) {
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_DisplaySword(1);
    } else {
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_DisplayGun(1);
    }
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_StopControlled();
    ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e74)))->CamFPS_StopControlled();
}

void RS2_Action_ExtraLife_libs::Action_NotifyNewAction(long) {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Action_ExtraLife_libs::Action_NotifyNewIdle(long) {
    SCR2CPP_Context ctx(m_scr);
}

long RS2_Action_ExtraLife_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Action_VCall*)this)->s11();
    return 0x1f;
}

RS2_Action_ExtraLife_libs::RS2_Action_ExtraLife_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_functions = ExtraLife_Functions_Init(scr);
}

RS2_Action_ExtraLife_libs::~RS2_Action_ExtraLife_libs() {
}

void RS2_Action_ExtraLife_libs::StaticInit() {
    ExtraLife_Functions_StaticInit();
}

void RS2_Action_ExtraLife_libs::Init(SCR* scr) {
    m_functions = ExtraLife_Functions_Init(scr);
}

void RS2_Action_ExtraLife_libs::ExtraLife_Functions_StaticInit() {
}

void* RS2_Action_ExtraLife_libs::ExtraLife_Functions_Init(SCR* scr) {
    return 0;
}
