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

class RS2_Action_Jump_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    long m_Jump_Functions_Init_34;   // 0x34
    RS2_Action_Jump_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Jump_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual long Action_GetNextState();
    long Jump_Functions_Init(SCR*);
    static void Jump_Functions_StaticInit();
};

// Engine / sibling-class helpers (declared only).
extern unsigned long lbl_1_bss_A20;
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
void* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_JumpStart();
    void PawnPlr_JumpEnd();
    void PawnPlr_WMPMixOFF();
};

class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};

class RS2_PlayerController_libs {
public:
    void* PC_GetCamera();
    object PC_GetLockedTarget();
    long PC_IsEnemyCurrentlyFKAble();
    void PC_LockStick(long);
    void PC_Context_Add(long);
    void PC_Context_Remove(long);
};

class RS2_Cam_FPS_libs {
public:
    void CamFPS_StopProceduralSlash(float);
};

class RS2_SfxManager_libs {
public:
    void SfxManager_SlowMotion_SetType(long);
};

class RS2_Enemy_libs {
public:
    void Enemy_NotifyEntryMoveStart();
    void Enemy_NotifyEntryMoveEnd();
};

#define VARS_L(off) (*(long*)((char*)m_vars + (off)))
#define VARS_F(off) (*(float*)((char*)m_vars + (off)))
#define NAT_VAR(off) (SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + (off))))
#define PAWN() ((RS2_Pawn_Player_libs*)NAT_VAR(0xE4))
#define PCTL() ((RS2_PlayerController_libs*)NAT_VAR(0xE8))
#define SFX() ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E90)))

void RS2_Action_Jump_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    VARS_L(0x1c) = 0x1f;
    VARS_L(0x20) = 1;
    VARS_L(0x40) = 0x1e;
    VARS_L(0x34) = 0x1c;
    VARS_L(0x74) = 0x2d;
    VARS_L(0x70) = 0x2c;
    VARS_L(0x28) = 2;
    VARS_L(0x4c) = 0x1d;
    VARS_L(0x54) = 0x1d;
    VARS_L(0x78) = 0x35;
}

void RS2_Action_Jump_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)PCTL()->PC_GetCamera()))->CamFPS_StopProceduralSlash(0.5f);
    PAWN()->PawnPlr_JumpStart();
    PAWN()->PawnPlr_WMPMixOFF();
    PCTL()->PC_Context_Add(2);
    PCTL()->PC_LockStick(1);
    object tgt = PCTL()->PC_GetLockedTarget();
    void* mod = 0;
    if (tgt.m_handle != 0) {
        mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, tgt, lbl_1_bss_A20);
    }
    if (mod != 0) {
        if (PCTL()->PC_IsEnemyCurrentlyFKAble() != 0) {
            SFX()->SfxManager_SlowMotion_SetType(0xd);
            ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)mod))->Enemy_NotifyEntryMoveStart();
        }
    }
}

long RS2_Action_Jump_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (VARS_L(0x10) != -1) {
        if (VARS_F(0x18) >= VARS_F(0x0)) goto RET0;
    }
    if (((RS2_Pawn_libs*)NAT_VAR(0xE4))->Pawn_IsAnimFinished() == 0) goto RET1;
RET0:
    return 0;
RET1:
    return 1;
}

long RS2_Action_Jump_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    SFX()->SfxManager_SlowMotion_SetType(0);
    object tgt = PCTL()->PC_GetLockedTarget();
    if (tgt.m_handle != 0) {
        void* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, tgt, lbl_1_bss_A20);
        if (mod != 0) {
            ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)mod))->Enemy_NotifyEntryMoveEnd();
        }
    }
    PAWN()->PawnPlr_JumpEnd();
    PCTL()->PC_Context_Remove(2);
    long idx;
    {
        char* v = (char*)m_vars;
        idx = *(long*)(v + 0x10);
        if (idx != -1) {
            *(long*)(v + 0x10) = -1;
            return *(long*)((char*)m_vars + idx * 4 + 0x1c);
        }
    }
    return 0;
}

RS2_Action_Jump_libs::RS2_Action_Jump_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Jump_Functions_Init_34 = Jump_Functions_Init(scr);
}

RS2_Action_Jump_libs::~RS2_Action_Jump_libs() {}

void RS2_Action_Jump_libs::StaticInit() { Jump_Functions_StaticInit(); }

void RS2_Action_Jump_libs::Init(SCR* scr) {
    m_Jump_Functions_Init_34 = Jump_Functions_Init(scr);
}

void RS2_Action_Jump_libs::Jump_Functions_StaticInit() { lbl_1_bss_A20 = 0x100004cd; }

long RS2_Action_Jump_libs::Jump_Functions_Init(SCR* scr) { return 0; }
