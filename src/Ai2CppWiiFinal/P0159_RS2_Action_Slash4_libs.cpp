#include "ai2cpp/interfaces.h"

class RS2_Pawn_libs {
public:
    float Pawn_GetCurAnimCursor();
    long Pawn_IsAnimFinished();
};
RS2_Pawn_libs* SCR_go_GetNativeObject(SCR* scr);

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
};

class RS2_Action_Slash4_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    void* m_Slash4_Functions_Init_34;   // 0x34
    RS2_Action_Slash4_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    static void Slash4_Functions_StaticInit();
    void* Slash4_Functions_Init(SCR* scr);
    virtual ~RS2_Action_Slash4_libs();
    virtual void Action_Init();
    virtual long Action_bUpdate();
    virtual long Action_GetNextState();
};

void RS2_Action_Slash4_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    *(long*)((char*)m_vars + 0x1c) = 1;
    *(long*)((char*)m_vars + 0x24) = 12;
}

long RS2_Action_Slash4_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (*(long*)((char*)m_vars + 0x10) != -1) {
        if (SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xe4))->Pawn_GetCurAnimCursor() > 0.6f) goto RET0;
    }
    if (!SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xe4))->Pawn_IsAnimFinished()) goto RET1;
RET0:
    return 0;
RET1:
    return 1;
}

long RS2_Action_Slash4_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    long* v = (long*)m_vars;
    if (v[4] != -1) {
        long idx = v[4];
        v[4] = -1;
        return ((long*)((char*)m_vars + idx * 4))[7];
    }
    return 0;
}

RS2_Action_Slash4_libs::RS2_Action_Slash4_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Slash4_Functions_Init_34 = Slash4_Functions_Init(scr);
}
RS2_Action_Slash4_libs::~RS2_Action_Slash4_libs() {}
void RS2_Action_Slash4_libs::StaticInit() { Slash4_Functions_StaticInit(); }
void RS2_Action_Slash4_libs::Init(SCR* scr) { m_Slash4_Functions_Init_34 = Slash4_Functions_Init(scr); }

void RS2_Action_Slash4_libs::Slash4_Functions_StaticInit() {}
void* RS2_Action_Slash4_libs::Slash4_Functions_Init(SCR* scr) { return 0; }
