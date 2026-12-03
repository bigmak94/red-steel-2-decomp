#include "ai2cpp/interfaces.h"

void* SCR_go_GetNativeObject(SCR* scr);

class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_WMPMixOFF();
    void PawnPlr_ShootStart();
    void PawnPlr_Play_WaitGun();
};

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
    float Action_GetTimer();
    long Action_Public_Init(SCR*);
    static void Action_Public_StaticInit();
    void Action_ResetStackedAction();
    long Action_functions_Init(SCR*);
    static void Action_functions_StaticInit();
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
    static RS2_Action_Template* Create(SCR*);
};

class RS2_Action_Dash_Shoot_libs : public RS2_Action_Template {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_Dash_Shoot_Functions_Init_34;
    RS2_Action_Dash_Shoot_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Dash_Shoot_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    long Dash_Shoot_Functions_Init(SCR*);
    static void Dash_Shoot_Functions_StaticInit();
};

class RS2_Action_Dash_Shoot : public RS2_Action_Dash_Shoot_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_Action_Dash_Shoot(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Dash_Shoot();
    static RS2_Action_Dash_Shoot* Create(SCR*);
};


void RS2_Action_Dash_Shoot_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    *(long*)((char*)m_vars + 0x1c) = 0x1f;
    *(long*)((char*)m_vars + 0x34) = 0x1c;
    *(long*)((char*)m_vars + 0x28) = 2;
}
// NONMATCHING: 94% bUpdate: compiler lays out return-0 blocks and the t==-1/t==9 compares differently than the original
long RS2_Action_Dash_Shoot_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (*(long*)((char*)m_vars + 0xec) != 0) {
        if (*(long*)((char*)m_vars + 0x10) != -1) {
            if (*(long*)((char*)m_vars + 0x10) != 9) return 0;
        }
        if (*(float*)((char*)m_vars + 0x18) > 1.0f) return 0;
    } else {
        long t = *(long*)((char*)m_vars + 0x10);
        if (t != -1 && t != 9 && *(float*)((char*)m_vars + 0x18) > *(float*)m_vars) return 0;
    }
    if (((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->Pawn_IsAnimFinished() != 0) {
        *(float*)((char*)m_vars + 0x18) = 0.0f;
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_Play_WaitGun();
        *(long*)((char*)m_vars + 0xec) = 1;
    }
    if (*(long*)((char*)m_vars + 0x10) == 9) {
        *(long*)((char*)m_vars + 0x10) = -1;
    }
    return 1;
}
void RS2_Action_Dash_Shoot_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_WMPMixOFF();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0xe4)))->PawnPlr_ShootStart();
}
void RS2_Action_Dash_Shoot_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    *(long*)((char*)m_vars + 0xec) = 0;
}
// NONMATCHING: 90% NotifyNewAction: original duplicates the action==9 / action==6 compares; layout differs
void RS2_Action_Dash_Shoot_libs::Action_NotifyNewAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    if (action != -1 && *(long*)((char*)m_vars + 0x1c + action * 4) != -1 &&
        *(float*)((char*)m_vars + 0x18) > *(float*)((char*)m_vars + 0x4)) {
        if (action == 9 && *(long*)((char*)m_vars + 0x10) != -1) goto END;
        if (action == 6) {
            if (*(long*)((char*)m_vars + 0x10) == 9) goto STORE;
            goto END;
        }
STORE:
        *(long*)((char*)m_vars + 0x10) = action;
    }
END:
    ;
}
#pragma dont_inline on
void RS2_Action_Dash_Shoot_libs::Dash_Shoot_Functions_StaticInit() {}
long RS2_Action_Dash_Shoot_libs::Dash_Shoot_Functions_Init(SCR* scr) { return 0; }
#pragma dont_inline off
RS2_Action_Dash_Shoot_libs::RS2_Action_Dash_Shoot_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Dash_Shoot_Functions_Init_34 = (void*)Dash_Shoot_Functions_Init(scr);
}
RS2_Action_Dash_Shoot_libs::~RS2_Action_Dash_Shoot_libs() {}
void RS2_Action_Dash_Shoot_libs::StaticInit() { Dash_Shoot_Functions_StaticInit(); }
void RS2_Action_Dash_Shoot_libs::Init(SCR* scr) { m_Dash_Shoot_Functions_Init_34 = (void*)Dash_Shoot_Functions_Init(scr); }
