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

class RS2_Action_Sprint_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    void* m_Sprint_Functions_Init_34;   // 0x34
    RS2_Action_Sprint_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Sprint_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    static void Sprint_Functions_StaticInit();
    long Sprint_Functions_Init(SCR* scr);
};

class RS2_Action_Sprint : public RS2_Action_Sprint_libs {
public:
    void* m_vars;   // 0x38
    void* m_initVars;   // 0x3C
    void* m_staticVars;   // 0x40
    RS2_Action_Sprint(SCR* scr);
    static RS2_Action_Sprint* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_Action_Sprint();
};

class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
    long Pawn_IsAnimBlended();
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_WMPMixOFF();
    void PawnPlr_DisplaySword(long);
    void PawnPlr_DisplayGun(long);
};

void* SCR_go_GetNativeObject(SCR* scr);

void RS2_Action_Sprint_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    *(long*)((char*)m_vars + 0x1c) = 0x1f;
    *(long*)((char*)m_vars + 0x20) = 1;
    *(long*)((char*)m_vars + 0x40) = 0x1e;
    *(long*)((char*)m_vars + 0x28) = 2;
    *(long*)((char*)m_vars + 0x2c) = 0xf;
    *(long*)((char*)m_vars + 0x4c) = 0x1d;
    *(long*)((char*)m_vars + 0x34) = 0x1c;
    *(long*)((char*)m_vars + 0x5c) = 0x28;
    *(long*)((char*)m_vars + 0x44) = 0x20;
    *(long*)((char*)m_vars + 0x64) = 0x29;
    *(long*)((char*)m_vars + 0x54) = 0x22;
    *(long*)((char*)m_vars + 0xc0) = 0x3b;
}

void RS2_Action_Sprint_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xe4)))->PawnPlr_WMPMixOFF();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xe4)))->PawnPlr_DisplaySword(1);
}

long RS2_Action_Sprint_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (((RS2_Pawn_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xe4)))->Pawn_IsAnimFinished()) {
        return 0;
    }
    if (!((RS2_Pawn_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xe4)))->Pawn_IsAnimBlended()) {
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xe4)))->PawnPlr_DisplayGun(0);
    }
    return 1;
}

RS2_Action_Sprint_libs::RS2_Action_Sprint_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Sprint_Functions_Init_34 = (void*)Sprint_Functions_Init(scr);
}

RS2_Action_Sprint_libs::~RS2_Action_Sprint_libs() {}

void RS2_Action_Sprint_libs::Init(SCR* scr) {
    m_Sprint_Functions_Init_34 = (void*)Sprint_Functions_Init(scr);
}

long RS2_Action_Sprint_libs::Sprint_Functions_Init(SCR* scr) { return 0; }

RS2_Action_Sprint::RS2_Action_Sprint(SCR* scr) : RS2_Action_Sprint_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Action_Sprint::~RS2_Action_Sprint() {}

RS2_Action_Sprint* RS2_Action_Sprint::Create(SCR* scr) { return new RS2_Action_Sprint(scr); }

void RS2_Action_Sprint::Init(SCR* scr) {}

void RS2_Action_Sprint::StaticInit() { RS2_Action_Sprint_libs::StaticInit(); }

void RS2_Action_Sprint_libs::StaticInit() { Sprint_Functions_StaticInit(); }

void RS2_Action_Sprint_libs::Sprint_Functions_StaticInit() {}
