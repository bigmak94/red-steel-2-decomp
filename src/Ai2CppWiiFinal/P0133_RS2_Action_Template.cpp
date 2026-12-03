#include "ai2cpp/interfaces.h"

void* SCR_go_GetUniverseInit();
void* SCR_New(unsigned long n);
void SCR_Delete(void* p);

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Action_functions_Init_14;   // 0x14
    void* m_Action_Public_Init_18;   // 0x18
    RS2_Action_Template_libs(SCR* scr);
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
    void Action_ResetStackedAction();
    static void Action_functions_StaticInit();
    void* Action_functions_Init(SCR* scr);
    static void Action_Public_StaticInit();
    void* Action_Public_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_Action_Template(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
    static RS2_Action_Template* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// __ct__19RS2_Action_TemplateFP3SCR
RS2_Action_Template::RS2_Action_Template(SCR* scr) : RS2_Action_Template_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__19RS2_Action_TemplateFv
RS2_Action_Template::~RS2_Action_Template() {}

// Create__19RS2_Action_TemplateFP3SCR
RS2_Action_Template* RS2_Action_Template::Create(SCR* scr) {
    return new RS2_Action_Template(scr);
}

// StaticInit__19RS2_Action_TemplateFv
void RS2_Action_Template::StaticInit() {
    RS2_Action_Template_libs::StaticInit();
}

// Init__19RS2_Action_TemplateFP3SCR
void RS2_Action_Template::Init(SCR* scr) {}

// __nw__FUl
void* operator new(unsigned long n) {
    return SCR_New(n);
}

// __dl__FPv
void operator delete(void* p) {
    SCR_Delete(p);
}
