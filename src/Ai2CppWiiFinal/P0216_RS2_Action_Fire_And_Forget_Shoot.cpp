#include "ai2cpp/interfaces.h"

#pragma push
#pragma warning off (10184)

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Action_functions_Init_14;   // 0x14
    void* m_Action_Public_Init_18;   // 0x18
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
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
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

class RS2_Action_Fire_And_Forget_Shoot_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    void* m_Fire_And_Forget_Shoot_Functions_Init_34;   // 0x34
    RS2_Action_Fire_And_Forget_Shoot_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Fire_And_Forget_Shoot_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual long Action_GetNextState();
    long Fire_And_Forget_Shoot_Functions_Init(SCR*);
    static void Fire_And_Forget_Shoot_Functions_StaticInit();
};

class RS2_Action_Fire_And_Forget_Shoot : public RS2_Action_Fire_And_Forget_Shoot_libs {
public:
    void* m_vars;   // 0x38
    void* m_initVars;   // 0x3C
    void* m_staticVars;   // 0x40
    RS2_Action_Fire_And_Forget_Shoot(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_Action_Fire_And_Forget_Shoot();
    static RS2_Action_Fire_And_Forget_Shoot* Create(SCR*);
};

// __ct__32RS2_Action_Fire_And_Forget_ShootFP3SCR
RS2_Action_Fire_And_Forget_Shoot::RS2_Action_Fire_And_Forget_Shoot(SCR* scr) : RS2_Action_Fire_And_Forget_Shoot_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__32RS2_Action_Fire_And_Forget_ShootFv
RS2_Action_Fire_And_Forget_Shoot::~RS2_Action_Fire_And_Forget_Shoot() {}

// Create__32RS2_Action_Fire_And_Forget_ShootFP3SCR
RS2_Action_Fire_And_Forget_Shoot* RS2_Action_Fire_And_Forget_Shoot::Create(SCR* scr) {
    return new RS2_Action_Fire_And_Forget_Shoot(scr);
}

// StaticInit__32RS2_Action_Fire_And_Forget_ShootFv
void RS2_Action_Fire_And_Forget_Shoot::StaticInit() {
    RS2_Action_Fire_And_Forget_Shoot_libs::StaticInit();
}

// Init__32RS2_Action_Fire_And_Forget_ShootFP3SCR
void RS2_Action_Fire_And_Forget_Shoot::Init(SCR* scr) {}

#pragma pop
