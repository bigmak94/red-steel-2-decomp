#include "ai2cpp/interfaces.h"

class RS2_Pawn_Player_libs {
public:
    long PawnPlr_IsGunDisplayed();
    long PawnPlr_IsSwordDisplayed();
    void PawnPlr_WMPMixOFF();
    void PawnPlr_Play_SheathGun();
    void PawnPlr_Play_SheathOrDrawKatana(long);
    void PawnPlr_DisplaySword(long);
    void PawnPlr_DisplayGun(long);
};

class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};

void* SCR_go_GetNativeObject(SCR* scr);

// Base classes (defined in other translation units).
class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    char m_pad8[0x20];   // 0x8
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

class RS2_Action_Sheath_libs : public RS2_Action_Template {
public:
    void* m_vars;          // 0x28
    void* m_initVars;      // 0x2C
    void* m_staticVars;    // 0x30
    void* m_functions;     // 0x34
    RS2_Action_Sheath_libs(SCR* scr);
    virtual ~RS2_Action_Sheath_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    static void Sheath_Functions_StaticInit();
    void* Sheath_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define VW(off) (*(long*)((char*)m_vars + (off)))
#define NAT(off) (SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + (off))))

void RS2_Action_Sheath_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    VW(0x1c) = 0;
    VW(0xb4) = 5;
    VW(0x20) = 1;
    VW(0x40) = 0x1e;
    VW(0x54) = 0x22;
    VW(0x28) = 2;
    VW(0x2c) = 0xf;
    VW(0x4c) = 0x1d;
    VW(0x34) = 0x1c;
    VW(0x74) = 0x2d;
    VW(0x5c) = 0x28;
    VW(0x44) = 0x20;
    VW(0x64) = 0x29;
    VW(0x70) = 0x2c;
    VW(0x84) = 0x13;
    VW(0x30) = 0x12;
    VW(0x88) = 0x30;
    VW(0x78) = 0x35;
    VW(0xc0) = 0x3b;
}

void RS2_Action_Sheath_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_WMPMixOFF();
    if (((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_IsGunDisplayed()) {
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_Play_SheathGun();
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_DisplaySword(0);
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_DisplayGun(1);
    } else if (((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_IsSwordDisplayed()) {
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_Play_SheathOrDrawKatana(1);
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_DisplaySword(0);
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_DisplayGun(1);
    }
}

long RS2_Action_Sheath_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (VW(0x10) != -1 || ((RS2_Pawn_libs*)NAT(0xe4))->Pawn_IsAnimFinished()) {
        return 0;
    }
    return 1;
}

RS2_Action_Sheath_libs::RS2_Action_Sheath_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_functions = Sheath_Functions_Init(scr);
}

RS2_Action_Sheath_libs::~RS2_Action_Sheath_libs() {
}

void RS2_Action_Sheath_libs::StaticInit() {
    Sheath_Functions_StaticInit();
}

void RS2_Action_Sheath_libs::Init(SCR* scr) {
    m_functions = Sheath_Functions_Init(scr);
}

void RS2_Action_Sheath_libs::Sheath_Functions_StaticInit() {
}

void* RS2_Action_Sheath_libs::Sheath_Functions_Init(SCR* scr) {
    return 0;
}
