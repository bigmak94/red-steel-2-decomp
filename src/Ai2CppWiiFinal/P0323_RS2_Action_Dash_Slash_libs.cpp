#include "ai2cpp/interfaces.h"

// Layout chain (classgen): RS2_Action_Template_libs -> RS2_Action_Template -> RS2_Action_Dash_Slash_libs.
class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_Action_functions_Init_14;
    void* m_Action_Public_Init_18;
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
};

class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_Action_Template(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
};

// External helpers (declared only).
void* SCR_go_GetNativeObject(SCR* scr);

class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};

class RS2_Action_Dash_Slash_libs : public RS2_Action_Template {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    long m_Dash_Slash_Functions_Init_34;
    RS2_Action_Dash_Slash_libs(SCR* scr);
    virtual ~RS2_Action_Dash_Slash_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual long Action_GetNextState();
    long Dash_Slash_Functions_Init(SCR* scr);
    static void Dash_Slash_Functions_StaticInit();
    static void StaticInit();
    void Init(SCR* scr);
};

// Accessors into the vars block (m_vars = pointer at 0x28 of the model).
#define VARL(off) (*(long*)((char*)m_vars + (off)))
#define NATIVE(h) SCR_go_GetNativeObject((SCR*)(h))
#define PAWN(h) ((RS2_Pawn_libs*)NATIVE(h))

// Action_Init__26RS2_Action_Dash_Slash_libsFv
void RS2_Action_Dash_Slash_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    VARL(0x1c) = 0x1f;
}

// Action_bUpdate__26RS2_Action_Dash_Slash_libsFv
long RS2_Action_Dash_Slash_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (PAWN(VARL(0xe4))->Pawn_IsAnimFinished()) {
        return 0;
    }
    return 1;
}

// Action_OnEnter__26RS2_Action_Dash_Slash_libsFv
void RS2_Action_Dash_Slash_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
}

// Action_GetNextState__26RS2_Action_Dash_Slash_libsFv
long RS2_Action_Dash_Slash_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    return 0;
}

// __ct__26RS2_Action_Dash_Slash_libsFP3SCR
RS2_Action_Dash_Slash_libs::RS2_Action_Dash_Slash_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Dash_Slash_Functions_Init_34 = Dash_Slash_Functions_Init(scr);
}

// __dt__26RS2_Action_Dash_Slash_libsFv
RS2_Action_Dash_Slash_libs::~RS2_Action_Dash_Slash_libs() {}

// StaticInit__26RS2_Action_Dash_Slash_libsFv
void RS2_Action_Dash_Slash_libs::StaticInit() { Dash_Slash_Functions_StaticInit(); }

// Init__26RS2_Action_Dash_Slash_libsFP3SCR
void RS2_Action_Dash_Slash_libs::Init(SCR* scr) {
    m_Dash_Slash_Functions_Init_34 = Dash_Slash_Functions_Init(scr);
}

// Dash_Slash_Functions_StaticInit__26RS2_Action_Dash_Slash_libsFv
void RS2_Action_Dash_Slash_libs::Dash_Slash_Functions_StaticInit() {}

// Dash_Slash_Functions_Init__26RS2_Action_Dash_Slash_libsFP3SCR
long RS2_Action_Dash_Slash_libs::Dash_Slash_Functions_Init(SCR* scr) {
    return 0;
}
