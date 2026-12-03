#include "ai2cpp/interfaces.h"

void* SCR_go_GetNativeObject(SCR* scr);

class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};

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

class RS2_Action_Land_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    void* m_Land_Functions_Init_34;   // 0x34
    RS2_Action_Land_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Land_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    long Land_Functions_Init(SCR*);
    static void Land_Functions_StaticInit();
};

// Action_Init__20RS2_Action_Land_libsFv
void RS2_Action_Land_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    ((long*)m_vars)[7] = 0x1f;
    ((long*)m_vars)[9] = 8;
    ((long*)m_vars)[10] = 2;
    ((long*)m_vars)[11] = 0xf;
}

// Action_bUpdate__20RS2_Action_Land_libsFv
long RS2_Action_Land_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (*(long*)((char*)m_vars + 0x10) != -1) {
        return 0;
    }
    if (!((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->Pawn_IsAnimFinished()) {
        return 1;
    }
    return 0;
}

// Action_OnEnter__20RS2_Action_Land_libsFv
void RS2_Action_Land_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
}

// StaticInit__20RS2_Action_Land_libsFv (tail call: defined before its callee)
void RS2_Action_Land_libs::StaticInit() { Land_Functions_StaticInit(); }

// Land_Functions_StaticInit__20RS2_Action_Land_libsFv
void RS2_Action_Land_libs::Land_Functions_StaticInit() {}

// __ct__20RS2_Action_Land_libsFP3SCR
RS2_Action_Land_libs::RS2_Action_Land_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr; m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr); m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Land_Functions_Init_34 = (void*)Land_Functions_Init(scr);
}

// __dt__20RS2_Action_Land_libsFv
RS2_Action_Land_libs::~RS2_Action_Land_libs() {}

// Init__20RS2_Action_Land_libsFP3SCR
void RS2_Action_Land_libs::Init(SCR* scr) {
    m_Land_Functions_Init_34 = (void*)Land_Functions_Init(scr);
}

// Land_Functions_Init__20RS2_Action_Land_libsFP3SCR (defined last: its callers above must stay calls)
long RS2_Action_Land_libs::Land_Functions_Init(SCR* scr) { return 0; }
