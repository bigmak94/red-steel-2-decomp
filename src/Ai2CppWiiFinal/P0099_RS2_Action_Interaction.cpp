#include "ai2cpp/interfaces.h"

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_Action_functions_Init_14;
    void* m_Action_Public_Init_18;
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
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    virtual ~RS2_Action_Template();
};

class RS2_Action_Interaction_libs : public RS2_Action_Template {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    char pad34[0x38 - 0x34];
    RS2_Action_Interaction_libs(SCR* scr);
    virtual ~RS2_Action_Interaction_libs();
    static void StaticInit();
};

class RS2_Action_Interaction : public RS2_Action_Interaction_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_Action_Interaction(SCR* scr);
    virtual ~RS2_Action_Interaction();
    static RS2_Action_Interaction* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};

// __ct__22RS2_Action_InteractionFP3SCR
RS2_Action_Interaction::RS2_Action_Interaction(SCR* scr) : RS2_Action_Interaction_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__22RS2_Action_InteractionFv
RS2_Action_Interaction::~RS2_Action_Interaction() {}

// Create__22RS2_Action_InteractionFP3SCR
RS2_Action_Interaction* RS2_Action_Interaction::Create(SCR* scr) { return new RS2_Action_Interaction(scr); }

// StaticInit__22RS2_Action_InteractionFv
void RS2_Action_Interaction::StaticInit() { RS2_Action_Interaction_libs::StaticInit(); }

// Init__22RS2_Action_InteractionFP3SCR
void RS2_Action_Interaction::Init(SCR* scr) {}
