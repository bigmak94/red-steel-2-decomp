#include "ai2cpp/interfaces.h"

void* SCR_go_GetNativeObject(SCR* scr);

class RS2_Pawn_libs {
public:
    float Pawn_GetCurAnimCursor();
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

class RS2_Action_Shoot6_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    long m_Shoot6_Functions_Init_34;   // 0x34
    RS2_Action_Shoot6_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Shoot6_libs();
    virtual void Action_Init();
    virtual long Action_bUpdate();
    virtual long Action_GetNextState();
    long Shoot6_Functions_Init(SCR*);
    static void Shoot6_Functions_StaticInit();
};

void RS2_Action_Shoot6_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    ((long*)m_vars)[7] = 0;
    ((long*)m_vars)[9] = 8;
}

long RS2_Action_Shoot6_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (((long*)m_vars)[4] != -1) {
        float c = ((RS2_Pawn_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xE4)))->Pawn_GetCurAnimCursor();
        if (c > 0.33333334f) {
            goto RET0;
        }
    }
    if (((RS2_Pawn_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xE4)))->Pawn_IsAnimFinished() == 0) {
        goto RET1;
    }
RET0:
    return 0;
RET1:
    return 1;
}

long RS2_Action_Shoot6_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    long* vars = (long*)m_vars;
    if (vars[4] != -1) {
        long s = vars[4];
        vars[4] = -1;
        float c = ((RS2_Pawn_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xE4)))->Pawn_GetCurAnimCursor();
        if (c > 0.6666667f) {
            long v = *(long*)((char*)m_vars + (s << 2) + 0x1C);
            return v;
        }
        float c2 = ((RS2_Pawn_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xE4)))->Pawn_GetCurAnimCursor();
        if (c2 > 0.33333334f) {
            if (s == 3) {
                return 2;
            }
        }
        long v2 = *(long*)((char*)m_vars + (s << 2) + 0x1C);
        return v2;
    }
    return 0;
}

RS2_Action_Shoot6_libs::RS2_Action_Shoot6_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Shoot6_Functions_Init_34 = Shoot6_Functions_Init(scr);
}

RS2_Action_Shoot6_libs::~RS2_Action_Shoot6_libs() {}

void RS2_Action_Shoot6_libs::StaticInit() {
    Shoot6_Functions_StaticInit();
}

void RS2_Action_Shoot6_libs::Init(SCR* scr) {
    m_Shoot6_Functions_Init_34 = Shoot6_Functions_Init(scr);
}

long RS2_Action_Shoot6_libs::Shoot6_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_Action_Shoot6_libs::Shoot6_Functions_StaticInit() {
}
