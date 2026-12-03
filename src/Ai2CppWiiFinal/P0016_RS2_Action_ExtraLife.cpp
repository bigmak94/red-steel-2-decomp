#include "ai2cpp/scr2cpp.h"

// Base classes (declared only; defined in other translation units).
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

class RS2_Action_ExtraLife : public RS2_Action_ExtraLife_libs {
public:
    void* m_vars;          // 0x38
    void* m_initVars;      // 0x3C
    void* m_staticVars;    // 0x40
    RS2_Action_ExtraLife(SCR* scr);
    virtual ~RS2_Action_ExtraLife();
    static RS2_Action_ExtraLife* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};

RS2_Action_ExtraLife::RS2_Action_ExtraLife(SCR* scr) : RS2_Action_ExtraLife_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Action_ExtraLife::~RS2_Action_ExtraLife() {
}

RS2_Action_ExtraLife* RS2_Action_ExtraLife::Create(SCR* scr) {
    return new RS2_Action_ExtraLife(scr);
}

void RS2_Action_ExtraLife::StaticInit() {
    RS2_Action_ExtraLife_libs::StaticInit();
}

void RS2_Action_ExtraLife::Init(SCR* scr) {
}
