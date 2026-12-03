#include "ai2cpp/interfaces.h"

class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};

void* SCR_go_GetNativeObject(SCR* scr);

// Base classes (defined in other translation units).
class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    char m_pad8[0x20];   // 0x8: RS2_Action_Template_libs members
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

class RS2_Action_Dash_Double_libs : public RS2_Action_Template {
public:
    void* m_vars;          // 0x28
    void* m_initVars;      // 0x2C
    void* m_staticVars;    // 0x30
    void* m_functions;     // 0x34
    RS2_Action_Dash_Double_libs(SCR* scr);
    virtual ~RS2_Action_Dash_Double_libs();
    virtual void Action_Init();
    virtual long Action_bUpdate();
    static void Dash_Double_Functions_StaticInit();
    void* Dash_Double_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define VW(off) (*(long*)((char*)m_vars + (off)))
#define NAT(off) (SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + (off))))

void RS2_Action_Dash_Double_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
}

long RS2_Action_Dash_Double_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (VW(0x10) != -1) goto R0;
    if (((RS2_Pawn_libs*)NAT(0xe4))->Pawn_IsAnimFinished() == 0) goto R1;
R0:
    return 0;
R1:
    return 1;
}

RS2_Action_Dash_Double_libs::RS2_Action_Dash_Double_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_functions = Dash_Double_Functions_Init(scr);
}

RS2_Action_Dash_Double_libs::~RS2_Action_Dash_Double_libs() {
}

void RS2_Action_Dash_Double_libs::StaticInit() {
    Dash_Double_Functions_StaticInit();
}

void RS2_Action_Dash_Double_libs::Init(SCR* scr) {
    m_functions = Dash_Double_Functions_Init(scr);
}

void RS2_Action_Dash_Double_libs::Dash_Double_Functions_StaticInit() {
}

void* RS2_Action_Dash_Double_libs::Dash_Double_Functions_Init(SCR* scr) {
    return 0;
}
