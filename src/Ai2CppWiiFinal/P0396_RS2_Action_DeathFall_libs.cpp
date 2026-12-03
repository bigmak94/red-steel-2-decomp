#include "ai2cpp/interfaces.h"

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);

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
    static RS2_Action_Template* Create(SCR*);
};

// external script libraries (methods are defined in other translation units)
class RS2_PlayerController_libs {
public:
    void PC_LockStick(long);
    void* PC_GetCamera();
};
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_ActionDeathFall();
};
class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};
class RS2_Cam_FPS_libs {
public:
    void CamFPS_StartControlled(long);
};
class RS2_Menu_libs {
public:
    void Menu_GameOver();
};

class RS2_Action_DeathFall_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    void* m_DeathFall_Functions_Init_34;   // 0x34
    RS2_Action_DeathFall_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_DeathFall_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    void* DeathFall_Functions_Init(SCR*);
    static void DeathFall_Functions_StaticInit();
};

#define LVAR(off) (*(long*)((char*)m_vars + (off)))
#define VARP(off) (*(void**)((char*)m_vars + (off)))
#define NATIVE(off) ((void*)SCR_go_GetNativeObject((SCR*)VARP(off)))

// Action_Init__25RS2_Action_DeathFall_libsFv
void RS2_Action_DeathFall_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    LVAR(0x1c) = 0x1f;
    LVAR(0xbc) = -2;
    LVAR(0x94) = -2;
    LVAR(0x4c) = -2;
    LVAR(0x90) = -2;
    LVAR(0x54) = -2;
    LVAR(0xc8) = -2;
    LVAR(0x44) = -2;
    LVAR(0x5c) = -2;
    LVAR(0x80) = -2;
    LVAR(0x98) = -2;
    LVAR(0xa8) = -2;
    LVAR(0xc0) = -2;
    LVAR(0xc4) = -2;
    LVAR(0xcc) = -2;
}

// Action_OnEnter__25RS2_Action_DeathFall_libsFv
void RS2_Action_DeathFall_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_PlayerController_libs*)NATIVE(0xe8))->PC_LockStick(1);
    ((RS2_Pawn_Player_libs*)NATIVE(0xe4))->PawnPlr_ActionDeathFall();
    ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)((RS2_PlayerController_libs*)NATIVE(0xe8))->PC_GetCamera()))->CamFPS_StartControlled(0);
}

// Action_bUpdate__25RS2_Action_DeathFall_libsFv
long RS2_Action_DeathFall_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (((RS2_Pawn_libs*)NATIVE(0xe4))->Pawn_IsAnimFinished()) {
        ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e80)))->Menu_GameOver();
    }
    return 1;
}

// Action_Reinit__25RS2_Action_DeathFall_libsFv
void RS2_Action_DeathFall_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
}

// Action_NotifyNewAction__25RS2_Action_DeathFall_libsFl
void RS2_Action_DeathFall_libs::Action_NotifyNewAction(long a) {
    SCR2CPP_Context ctx(m_scr);
}

// Action_NotifyNewIdle__25RS2_Action_DeathFall_libsFl
void RS2_Action_DeathFall_libs::Action_NotifyNewIdle(long a) {
    SCR2CPP_Context ctx(m_scr);
}

// Action_GetNextState__25RS2_Action_DeathFall_libsFv
long RS2_Action_DeathFall_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    return 0;
}

// DeathFall_Functions_StaticInit__25RS2_Action_DeathFall_libsFv
#pragma dont_inline on
void RS2_Action_DeathFall_libs::DeathFall_Functions_StaticInit() {
}

// DeathFall_Functions_Init__25RS2_Action_DeathFall_libsFP3SCR
void* RS2_Action_DeathFall_libs::DeathFall_Functions_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

// __ct__25RS2_Action_DeathFall_libsFP3SCR
RS2_Action_DeathFall_libs::RS2_Action_DeathFall_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_DeathFall_Functions_Init_34 = DeathFall_Functions_Init(scr);
}

// __dt__25RS2_Action_DeathFall_libsFv
RS2_Action_DeathFall_libs::~RS2_Action_DeathFall_libs() {
}

// StaticInit__25RS2_Action_DeathFall_libsFv
void RS2_Action_DeathFall_libs::StaticInit() {
    DeathFall_Functions_StaticInit();
}

// Init__25RS2_Action_DeathFall_libsFP3SCR
void RS2_Action_DeathFall_libs::Init(SCR* scr) {
    m_DeathFall_Functions_Init_34 = DeathFall_Functions_Init(scr);
}
