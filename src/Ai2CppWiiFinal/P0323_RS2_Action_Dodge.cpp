#include "ai2cpp/interfaces.h"

// Layout chain (classgen): RS2_Action_Template_libs -> RS2_Action_Template -> RS2_Action_Dodge_libs -> RS2_Action_Dodge.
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
};

class RS2_Action_Dodge_libs : public RS2_Action_Template {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    long m_Dodge_Functions_Init_34;
    RS2_Action_Dodge_libs(SCR* scr);
    virtual ~RS2_Action_Dodge_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    long Dodge_Functions_Init(SCR* scr);
    static void Dodge_Functions_StaticInit();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Action_Dodge : public RS2_Action_Dodge_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_Action_Dodge(SCR* scr);
    virtual ~RS2_Action_Dodge();
    static RS2_Action_Dodge* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

// __ct__16RS2_Action_DodgeFP3SCR
RS2_Action_Dodge::RS2_Action_Dodge(SCR* scr) : RS2_Action_Dodge_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__16RS2_Action_DodgeFv
RS2_Action_Dodge::~RS2_Action_Dodge() {}

// Create__16RS2_Action_DodgeFP3SCR
RS2_Action_Dodge* RS2_Action_Dodge::Create(SCR* scr) {
    return new RS2_Action_Dodge(scr);
}

// StaticInit__16RS2_Action_DodgeFv
void RS2_Action_Dodge::StaticInit() { RS2_Action_Dodge_libs::StaticInit(); }

// Init__16RS2_Action_DodgeFP3SCR
void RS2_Action_Dodge::Init(SCR* scr) {}

// Cast_*_LIB overrides: bare blr in the original (no return statement).
#pragma push
#pragma warning off (10184)
// Cast_Quest_LIB__16RS2_Action_DodgeFv
Quest_LIB* RS2_Action_Dodge::Cast_Quest_LIB() {}
// Cast_Ingredient_LIB__16RS2_Action_DodgeFv
Ingredient_LIB* RS2_Action_Dodge::Cast_Ingredient_LIB() {}
// Cast_Message_LIB__16RS2_Action_DodgeFv
Message_LIB* RS2_Action_Dodge::Cast_Message_LIB() {}
// Cast_CheckPoint_LIB__16RS2_Action_DodgeFv
CheckPoint_LIB* RS2_Action_Dodge::Cast_CheckPoint_LIB() {}
// Cast_Damage_LIB__16RS2_Action_DodgeFv
Damage_LIB* RS2_Action_Dodge::Cast_Damage_LIB() {}
#pragma pop
