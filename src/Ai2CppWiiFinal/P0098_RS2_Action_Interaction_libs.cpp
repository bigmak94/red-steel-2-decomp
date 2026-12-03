#include "ai2cpp/interfaces.h"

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

class RS2_Action_Interaction_libs : public RS2_Action_Template {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    long m_fnInit;       // 0x34
    RS2_Action_Interaction_libs(SCR* scr);
    virtual ~RS2_Action_Interaction_libs();
    static void Interaction_Functions_StaticInit();
    long Interaction_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// __ct__27RS2_Action_Interaction_libsFP3SCR
RS2_Action_Interaction_libs::RS2_Action_Interaction_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_fnInit = Interaction_Functions_Init(scr);
}

// __dt__27RS2_Action_Interaction_libsFv
RS2_Action_Interaction_libs::~RS2_Action_Interaction_libs() {}

// StaticInit__27RS2_Action_Interaction_libsFv
void RS2_Action_Interaction_libs::StaticInit() {
    Interaction_Functions_StaticInit();
}

// Init__27RS2_Action_Interaction_libsFP3SCR
void RS2_Action_Interaction_libs::Init(SCR* scr) {
    m_fnInit = Interaction_Functions_Init(scr);
}

// Interaction_Functions_StaticInit__27RS2_Action_Interaction_libsFv
void RS2_Action_Interaction_libs::Interaction_Functions_StaticInit() {}

// Interaction_Functions_Init__27RS2_Action_Interaction_libsFP3SCR
long RS2_Action_Interaction_libs::Interaction_Functions_Init(SCR* scr) {
    return 0;
}
