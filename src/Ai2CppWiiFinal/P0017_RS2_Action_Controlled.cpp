#include "ai2cpp/interfaces.h"

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    char pad8[0x38 - 0x8];
    virtual ~RS2_Action_Template_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual void Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    virtual long Action_GetInterruptingAction(long);
};

class RS2_Action_Controlled_libs : public RS2_Action_Template_libs {
public:
    RS2_Action_Controlled_libs(SCR* scr);
    virtual ~RS2_Action_Controlled_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual void Action_bUpdate();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Action_Controlled : public RS2_Action_Controlled_libs {
public:
    void* m_vars;        // 0x38
    void* m_initVars;    // 0x3C
    void* m_staticVars;  // 0x40
    RS2_Action_Controlled(SCR* scr);
    virtual ~RS2_Action_Controlled();
    static RS2_Action_Controlled* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Damage_LIB* Cast_Damage_LIB() {}
};

RS2_Action_Controlled::RS2_Action_Controlled(SCR* scr) : RS2_Action_Controlled_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_Action_Controlled::~RS2_Action_Controlled() {}
RS2_Action_Controlled* RS2_Action_Controlled::Create(SCR* scr) { return new RS2_Action_Controlled(scr); }
void RS2_Action_Controlled::StaticInit() { RS2_Action_Controlled_libs::StaticInit(); }
void RS2_Action_Controlled::Init(SCR* scr) {}
