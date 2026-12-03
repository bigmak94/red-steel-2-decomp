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
    RS2_Action_Template(SCR* scr);
    virtual ~RS2_Action_Template();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

class RS2_Action_Actionnable_libs;

class RS2_Action_Actionnable_libs : public RS2_Action_Template {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    long m_actionFuncs;  // 0x34
    RS2_Action_Actionnable_libs(SCR* scr);
    virtual ~RS2_Action_Actionnable_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    long Action_Actionnable_Functions_Init(SCR* scr);
    static void Action_Actionnable_Functions_StaticInit();
    static void StaticInit();
    void Init(SCR* scr);
};


class RS2_Action_Actionnable : public RS2_Action_Actionnable_libs {
public:
    void* m_vars;        // 0x38
    void* m_initVars;    // 0x3C
    void* m_staticVars;  // 0x40
    RS2_Action_Actionnable(SCR* scr);
    virtual ~RS2_Action_Actionnable();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    static RS2_Action_Actionnable* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

RS2_Action_Actionnable::RS2_Action_Actionnable(SCR* scr) : RS2_Action_Actionnable_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Action_Actionnable::~RS2_Action_Actionnable() {}

RS2_Action_Actionnable* RS2_Action_Actionnable::Create(SCR* scr) {
    return new RS2_Action_Actionnable(scr);
}

void RS2_Action_Actionnable::StaticInit() {
    RS2_Action_Actionnable_libs::StaticInit();
}

void RS2_Action_Actionnable::Init(SCR* scr) {}

Damage_LIB* RS2_Action_Actionnable::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_Action_Actionnable::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_Action_Actionnable::Cast_Message_LIB() {}
Ingredient_LIB* RS2_Action_Actionnable::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Action_Actionnable::Cast_Quest_LIB() {}
