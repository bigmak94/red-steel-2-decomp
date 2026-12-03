#include "ai2cpp/interfaces.h"

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Action_functions_Init_14;   // 0x14
    void* m_Action_Public_Init_18;   // 0x18
    RS2_Action_Template_libs(SCR* scr);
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
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
};

class RS2_Action_Slash2_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    long m_Slash2_Functions_Init_34;   // 0x34
    RS2_Action_Slash2_libs(SCR* scr);
    virtual ~RS2_Action_Slash2_libs();
    virtual void Action_Init();
    virtual long Action_bUpdate();
    virtual long Action_GetNextState();
    static void StaticInit();
    void Init(SCR* scr);
    long Slash2_Functions_Init(SCR* scr);
    static void Slash2_Functions_StaticInit();
};

class RS2_Pawn_libs {
public:
    float Pawn_GetCurAnimCursor();
    long Pawn_IsAnimFinished();
};

void* SCR_go_GetNativeObject(SCR* scr);

struct RS2_Action_Slash2_vars {
    char pad0[0x10];
    long idx;        // 0x10
    char pad14[0x8];
    long st0;        // 0x1C, array of states indexed by idx
    char padA0[0xC4];
    long handle;     // 0xE4
};

void RS2_Action_Slash2_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    ((RS2_Action_Slash2_vars*)m_vars)->st0 = 1;
}

long RS2_Action_Slash2_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (((RS2_Action_Slash2_vars*)m_vars)->idx != -1) {
        if (((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)((RS2_Action_Slash2_vars*)m_vars)->handle))->Pawn_GetCurAnimCursor() > 0.6666667f) {
            goto L30;
        }
    }
    if (!((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)((RS2_Action_Slash2_vars*)m_vars)->handle))->Pawn_IsAnimFinished()) {
        goto L40;
    }
L30:
    return 0;
L40:
    return 1;
}

long RS2_Action_Slash2_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Slash2_vars* v = (RS2_Action_Slash2_vars*)m_vars;
    if (v->idx != -1) {
        long idx = v->idx;
        v->idx = -1;
        return (&((RS2_Action_Slash2_vars*)m_vars)->st0)[idx];
    }
    return 0;
}

RS2_Action_Slash2_libs::RS2_Action_Slash2_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Slash2_Functions_Init_34 = Slash2_Functions_Init(scr);
}

RS2_Action_Slash2_libs::~RS2_Action_Slash2_libs() {}

void RS2_Action_Slash2_libs::StaticInit() {
    Slash2_Functions_StaticInit();
}

void RS2_Action_Slash2_libs::Init(SCR* scr) {
    m_Slash2_Functions_Init_34 = Slash2_Functions_Init(scr);
}

void RS2_Action_Slash2_libs::Slash2_Functions_StaticInit() {
}

long RS2_Action_Slash2_libs::Slash2_Functions_Init(SCR* scr) {
    return 0;
}
