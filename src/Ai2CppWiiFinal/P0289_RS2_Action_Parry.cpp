#include "ai2cpp/interfaces.h"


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

class RS2_Action_Parry_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    long m_Parry_Functions_Init_34;   // 0x34
    RS2_Action_Parry_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Parry_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    long Parry_Functions_Init(SCR*);
    static void Parry_Functions_StaticInit();
};

// Model class: classgen tools/classgen.py RS2_Action_Parry (its own part; the _libs parent is declared above).
class RS2_Action_Parry : public RS2_Action_Parry_libs {
public:
    void* m_vars;   // 0x38
    void* m_initVars;   // 0x3C
    void* m_staticVars;   // 0x40
    RS2_Action_Parry(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Parry();
    static RS2_Action_Parry* Create(SCR*);
};

#pragma push
#pragma warning off (10184)   // bare blr Cast_* overrides: no return value

RS2_Action_Parry::RS2_Action_Parry(SCR* scr) : RS2_Action_Parry_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Action_Parry::~RS2_Action_Parry() {}

RS2_Action_Parry* RS2_Action_Parry::Create(SCR* scr) { return new RS2_Action_Parry(scr); }

void RS2_Action_Parry::StaticInit() { RS2_Action_Parry_libs::StaticInit(); }

void RS2_Action_Parry::Init(SCR* scr) {}

Damage_LIB* RS2_Action_Parry::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_Action_Parry::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_Action_Parry::Cast_Message_LIB() {}
Ingredient_LIB* RS2_Action_Parry::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Action_Parry::Cast_Quest_LIB() {}

#pragma pop
