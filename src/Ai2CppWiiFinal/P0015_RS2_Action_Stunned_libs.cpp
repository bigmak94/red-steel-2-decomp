#include "ai2cpp/scr2cpp.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

class RS2_PlayerController_libs {
public:
    void PC_LockStick(long);
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_ActionStunned();
    long PawnPlr_GetLastDamageStunRecorded();
};

void* SCR_go_GetNativeObject(SCR* scr);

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

class RS2_Action_Stunned_libs : public RS2_Action_Template {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    long m_stunnedFuncs; // 0x34
    RS2_Action_Stunned_libs(SCR* scr);
    virtual ~RS2_Action_Stunned_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    static void Stunned_Functions_StaticInit();
    long Stunned_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

void RS2_Action_Stunned_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    FLD(long, m_vars, 0x1c) = 0x1f;
    FLD(long, m_vars, 0x20) = 1;
    FLD(long, m_vars, 0x40) = 0x1e;
    FLD(long, m_vars, 0x30) = 0x12;
    FLD(long, m_vars, 0x4c) = 0x1d;
    FLD(long, m_vars, 0x54) = 0x1d;
}

// NONMATCHING: 99.2% only float literal pool references differ (0.0/0.5/1.0/1.5/3.0 constant naming)
void RS2_Action_Stunned_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))->PC_LockStick(1);
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_ActionStunned();
    FLD(float, m_vars, 0xec) = 0.0f;
    switch (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_GetLastDamageStunRecorded()) {
    case 1:
        FLD(float, m_vars, 0xec) = 0.5f;
        break;
    case 2:
        FLD(float, m_vars, 0xec) = 1.0f;
        break;
    case 3:
        FLD(float, m_vars, 0xec) = 1.5f;
        break;
    case 4:
        FLD(float, m_vars, 0xec) = 3.0f;
        break;
    }
}

long RS2_Action_Stunned_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (FLD(float, m_vars, 0x18) > FLD(float, m_vars, 0xec)) {
        return 0;
    }
    return 1;
}

RS2_Action_Stunned_libs::RS2_Action_Stunned_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_stunnedFuncs = Stunned_Functions_Init(scr);
}

RS2_Action_Stunned_libs::~RS2_Action_Stunned_libs() {}

void RS2_Action_Stunned_libs::StaticInit() {
    Stunned_Functions_StaticInit();
}

void RS2_Action_Stunned_libs::Init(SCR* scr) {
    m_stunnedFuncs = Stunned_Functions_Init(scr);
}

void RS2_Action_Stunned_libs::Stunned_Functions_StaticInit() {}

long RS2_Action_Stunned_libs::Stunned_Functions_Init(SCR* scr) {
    return 0;
}
