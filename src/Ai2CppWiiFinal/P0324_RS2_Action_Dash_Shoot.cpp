#include "ai2cpp/interfaces.h"

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_Action_functions_Init_14;
    void* m_Action_Public_Init_18;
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
    float Action_GetTimer();
    long Action_Public_Init(SCR*);
    static void Action_Public_StaticInit();
    void Action_ResetStackedAction();
    long Action_functions_Init(SCR*);
    static void Action_functions_StaticInit();
};

class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_Action_Template(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
    static RS2_Action_Template* Create(SCR*);
};

class RS2_Action_Dash_Shoot_libs : public RS2_Action_Template {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_Dash_Shoot_Functions_Init_34;
    RS2_Action_Dash_Shoot_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Dash_Shoot_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    long Dash_Shoot_Functions_Init(SCR*);
    static void Dash_Shoot_Functions_StaticInit();
};

class RS2_Action_Dash_Shoot : public RS2_Action_Dash_Shoot_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_Action_Dash_Shoot(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Dash_Shoot();
    static RS2_Action_Dash_Shoot* Create(SCR*);
};

RS2_Action_Dash_Shoot::RS2_Action_Dash_Shoot(SCR* scr) : RS2_Action_Dash_Shoot_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_Action_Dash_Shoot::~RS2_Action_Dash_Shoot() {}
RS2_Action_Dash_Shoot* RS2_Action_Dash_Shoot::Create(SCR* scr) { return new RS2_Action_Dash_Shoot(scr); }
void RS2_Action_Dash_Shoot::StaticInit() { RS2_Action_Dash_Shoot_libs::StaticInit(); }
void RS2_Action_Dash_Shoot::Init(SCR* scr) {}
#pragma warning off (10184)
Damage_LIB* RS2_Action_Dash_Shoot::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_Action_Dash_Shoot::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_Action_Dash_Shoot::Cast_Message_LIB() {}
Ingredient_LIB* RS2_Action_Dash_Shoot::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Action_Dash_Shoot::Cast_Quest_LIB() {}
#pragma warning reset (10184)
