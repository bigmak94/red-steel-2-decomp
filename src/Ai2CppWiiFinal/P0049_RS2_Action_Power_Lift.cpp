#include "ai2cpp/interfaces.h"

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
    virtual ~RS2_Action_Template();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

class RS2_Action_Power_Lift_libs : public RS2_Action_Template {
public:
    char m_pad28[0x10];  // 0x28-0x37
    RS2_Action_Power_Lift_libs(SCR* scr);
    virtual ~RS2_Action_Power_Lift_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Action_Power_Lift : public RS2_Action_Power_Lift_libs {
public:
    void* m_vars;        // 0x38
    void* m_initVars;    // 0x3C
    void* m_staticVars;  // 0x40
    RS2_Action_Power_Lift(SCR* scr);
    virtual ~RS2_Action_Power_Lift();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    static RS2_Action_Power_Lift* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

RS2_Action_Power_Lift::RS2_Action_Power_Lift(SCR* scr) : RS2_Action_Power_Lift_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Action_Power_Lift::~RS2_Action_Power_Lift() {}

RS2_Action_Power_Lift* RS2_Action_Power_Lift::Create(SCR* scr) {
    return new RS2_Action_Power_Lift(scr);
}

void RS2_Action_Power_Lift::StaticInit() {
    RS2_Action_Power_Lift_libs::StaticInit();
}

void RS2_Action_Power_Lift::Init(SCR* scr) {}

Damage_LIB* RS2_Action_Power_Lift::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_Action_Power_Lift::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_Action_Power_Lift::Cast_Message_LIB() {}
Ingredient_LIB* RS2_Action_Power_Lift::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Action_Power_Lift::Cast_Quest_LIB() {}
