#include "ai2cpp/interfaces.h"

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    char m_pad8[0x20];   // 0x8
    RS2_Action_Template_libs(SCR* scr);
    virtual ~RS2_Action_Template_libs();
};
class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    RS2_Action_Template(SCR* scr);
    virtual ~RS2_Action_Template();
};

class RS2_Action_Dash_Double_libs : public RS2_Action_Template {
public:
    char m_pad28[0x10];  // 0x28 (vars/initVars/staticVars/functions 0x28..0x37)
    RS2_Action_Dash_Double_libs(SCR* scr);
    virtual ~RS2_Action_Dash_Double_libs();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Action_Dash_Double : public RS2_Action_Dash_Double_libs {
public:
    void* m_vars;          // 0x38
    void* m_initVars;      // 0x3C
    void* m_staticVars;    // 0x40
    RS2_Action_Dash_Double(SCR* scr);
    virtual ~RS2_Action_Dash_Double();
    static RS2_Action_Dash_Double* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};

// __ct__22RS2_Action_Dash_DoubleFP3SCR
RS2_Action_Dash_Double::RS2_Action_Dash_Double(SCR* scr) : RS2_Action_Dash_Double_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__22RS2_Action_Dash_DoubleFv
RS2_Action_Dash_Double::~RS2_Action_Dash_Double() {
}

// Create__22RS2_Action_Dash_DoubleFP3SCR
RS2_Action_Dash_Double* RS2_Action_Dash_Double::Create(SCR* scr) {
    return new RS2_Action_Dash_Double(scr);
}

// StaticInit__22RS2_Action_Dash_DoubleFv
void RS2_Action_Dash_Double::StaticInit() {
    RS2_Action_Dash_Double_libs::StaticInit();
}

// Init__22RS2_Action_Dash_DoubleFP3SCR
void RS2_Action_Dash_Double::Init(SCR* scr) {
}
