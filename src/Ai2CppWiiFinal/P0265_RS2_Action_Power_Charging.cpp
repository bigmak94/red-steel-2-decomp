#include "ai2cpp/interfaces.h"

#pragma warning off (10184)

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Action_functions_Init_14;   // 0x14
    void* m_Action_Public_Init_18;   // 0x18
    // own part ends at 0x1C (virtual Root starts there in a standalone object)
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
    // non-virtual members (from the original symbols; return types inferred, check them)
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
    // own part ends at 0x28 (virtual Root starts there in a standalone object)
    RS2_Action_Template(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
    // non-virtual members (from the original symbols; return types inferred, check them)
    static RS2_Action_Template* Create(SCR*);
};

class RS2_Action_Power_Charging_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    void* m_Power_Charging_Functions_Init_34;   // 0x34
    // own part ends at 0x38 (virtual Root starts there in a standalone object)
    RS2_Action_Power_Charging_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Power_Charging_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual long Action_GetNextState();
    // non-virtual members (from the original symbols; return types inferred, check them)
    long Power_Charging_Functions_Init(SCR*);
    static void Power_Charging_Functions_StaticInit();
};

class RS2_Action_Power_Charging : public RS2_Action_Power_Charging_libs {
public:
    void* m_vars;   // 0x38
    void* m_initVars;   // 0x3C
    void* m_staticVars;   // 0x40
    // own part ends at 0x44 (virtual Root starts there in a standalone object)
    RS2_Action_Power_Charging(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Power_Charging();
    // non-virtual members (from the original symbols; return types inferred, check them)
    static RS2_Action_Power_Charging* Create(SCR*);
};


// __ct__25RS2_Action_Power_ChargingFP3SCR
RS2_Action_Power_Charging::RS2_Action_Power_Charging(SCR* scr) : RS2_Action_Power_Charging_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__25RS2_Action_Power_ChargingFv
RS2_Action_Power_Charging::~RS2_Action_Power_Charging() {}

// Create__25RS2_Action_Power_ChargingFP3SCR
RS2_Action_Power_Charging* RS2_Action_Power_Charging::Create(SCR* scr) {
    return new RS2_Action_Power_Charging(scr);
}

// StaticInit__25RS2_Action_Power_ChargingFv
void RS2_Action_Power_Charging::StaticInit() {
    RS2_Action_Power_Charging_libs::StaticInit();
}

// Init__25RS2_Action_Power_ChargingFP3SCR
void RS2_Action_Power_Charging::Init(SCR* scr) {}

// Cast_Quest_LIB__25RS2_Action_Power_ChargingFv
Quest_LIB* RS2_Action_Power_Charging::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__25RS2_Action_Power_ChargingFv
Ingredient_LIB* RS2_Action_Power_Charging::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__25RS2_Action_Power_ChargingFv
Message_LIB* RS2_Action_Power_Charging::Cast_Message_LIB() {}

// Cast_CheckPoint_LIB__25RS2_Action_Power_ChargingFv
CheckPoint_LIB* RS2_Action_Power_Charging::Cast_CheckPoint_LIB() {}

// Cast_Damage_LIB__25RS2_Action_Power_ChargingFv
Damage_LIB* RS2_Action_Power_Charging::Cast_Damage_LIB() {}
