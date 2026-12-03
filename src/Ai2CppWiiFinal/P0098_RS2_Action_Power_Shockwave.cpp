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

class RS2_Action_Power_Shockwave_libs : public RS2_Action_Template {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    long m_fnInit;       // 0x34
    RS2_Action_Power_Shockwave_libs(SCR* scr);
    virtual ~RS2_Action_Power_Shockwave_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual long Action_GetNextState();
    static void Action_Power_Shockwave_Functions_StaticInit();
    long Action_Power_Shockwave_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Action_Power_Shockwave : public RS2_Action_Power_Shockwave_libs {
public:
    void* m_vars;        // 0x38
    void* m_initVars;    // 0x3C
    void* m_staticVars;  // 0x40
    RS2_Action_Power_Shockwave(SCR* scr);
    virtual ~RS2_Action_Power_Shockwave();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    static RS2_Action_Power_Shockwave* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// __ct__26RS2_Action_Power_ShockwaveFP3SCR
RS2_Action_Power_Shockwave::RS2_Action_Power_Shockwave(SCR* scr) : RS2_Action_Power_Shockwave_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__26RS2_Action_Power_ShockwaveFv
RS2_Action_Power_Shockwave::~RS2_Action_Power_Shockwave() {}

// Create__26RS2_Action_Power_ShockwaveFP3SCR
RS2_Action_Power_Shockwave* RS2_Action_Power_Shockwave::Create(SCR* scr) {
    return new RS2_Action_Power_Shockwave(scr);
}

// StaticInit__26RS2_Action_Power_ShockwaveFv
void RS2_Action_Power_Shockwave::StaticInit() {
    RS2_Action_Power_Shockwave_libs::StaticInit();
}

// Init__26RS2_Action_Power_ShockwaveFP3SCR
void RS2_Action_Power_Shockwave::Init(SCR* scr) {}

// Cast_Quest_LIB__26RS2_Action_Power_ShockwaveFv
Quest_LIB* RS2_Action_Power_Shockwave::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__26RS2_Action_Power_ShockwaveFv
Ingredient_LIB* RS2_Action_Power_Shockwave::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__26RS2_Action_Power_ShockwaveFv
Message_LIB* RS2_Action_Power_Shockwave::Cast_Message_LIB() {}

// Cast_CheckPoint_LIB__26RS2_Action_Power_ShockwaveFv
CheckPoint_LIB* RS2_Action_Power_Shockwave::Cast_CheckPoint_LIB() {}

// Cast_Damage_LIB__26RS2_Action_Power_ShockwaveFv
Damage_LIB* RS2_Action_Power_Shockwave::Cast_Damage_LIB() {}
