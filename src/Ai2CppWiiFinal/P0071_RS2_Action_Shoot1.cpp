#include "ai2cpp/interfaces.h"

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    char m_pad8[0x20];   // 0x8
    RS2_Action_Template_libs(SCR* scr);
    virtual ~RS2_Action_Template_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual vector Action_OnEnter();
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
    virtual ~RS2_Action_Template();
};

class RS2_Action_Shoot1_libs : public RS2_Action_Template {
public:
    void* m_vars;          // 0x28
    void* m_initVars;      // 0x2C
    void* m_staticVars;    // 0x30
    void* m_functions;     // 0x34
    RS2_Action_Shoot1_libs(SCR* scr);
    virtual ~RS2_Action_Shoot1_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual vector Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    static void Shoot1_Functions_StaticInit();
    void* Shoot1_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Action_Shoot1 : public RS2_Action_Shoot1_libs {
public:
    void* m_vars;          // 0x38
    void* m_initVars;      // 0x3C
    void* m_staticVars;    // 0x40
    RS2_Action_Shoot1(SCR* scr);
    virtual ~RS2_Action_Shoot1();
    static RS2_Action_Shoot1* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};

// __ct__17RS2_Action_Shoot1FP3SCR
RS2_Action_Shoot1::RS2_Action_Shoot1(SCR* scr) : RS2_Action_Shoot1_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__17RS2_Action_Shoot1Fv
RS2_Action_Shoot1::~RS2_Action_Shoot1() {
}

// Create__17RS2_Action_Shoot1FP3SCR
RS2_Action_Shoot1* RS2_Action_Shoot1::Create(SCR* scr) {
    return new RS2_Action_Shoot1(scr);
}

// StaticInit__17RS2_Action_Shoot1Fv
void RS2_Action_Shoot1::StaticInit() {
    RS2_Action_Shoot1_libs::StaticInit();
}

// Init__17RS2_Action_Shoot1FP3SCR
void RS2_Action_Shoot1::Init(SCR* scr) {
}
