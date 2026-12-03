#include "ai2cpp/interfaces.h"

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_ResetAttackIntel();
};
class RS2_PlayerController_libs {
public:
    void PC_LockStick(long);
};
float SlowMotion_GetRealDT(SCR* scr, object o);

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Action_functions_Init_14;   // 0x14
    void* m_Action_Public_Init_18;   // 0x18
    // own part ends at 0x1C (virtual Root starts there in a standalone object)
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
    float Action_GetTimer();
    void Action_ResetStackedAction();
    static void Action_functions_StaticInit();
    void* Action_functions_Init(SCR* scr);
    static void Action_Public_StaticInit();
    void* Action_Public_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define AV(off) (*(long*)((char*)m_vars + (off)))
#define AF(off) (*(float*)((char*)m_vars + (off)))

// Action_Init__24RS2_Action_Template_libsFv
void RS2_Action_Template_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    AV(0xe4) = *(long*)((char*)SCR_go_GetUniverseInit() + 0x13e6c);
    AV(0xe8) = *(long*)((char*)SCR_go_GetUniverseInit() + 0x13e70);
}

// Action_NotifyNewAction__24RS2_Action_Template_libsFl
void RS2_Action_Template_libs::Action_NotifyNewAction(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (a != -1) {
        if (((long*)((char*)m_vars + 0x1c))[a] != -1) {
            if (AF(0x18) >= AF(0x4)) {
                AV(0x10) = a;
            }
        }
    }
}

// Action_NotifyNewIdle__24RS2_Action_Template_libsFl
void RS2_Action_Template_libs::Action_NotifyNewIdle(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (((long*)((char*)m_vars + 0x1c))[a] != -1) {
        AV(0x14) = a;
    }
}

// Action_OnEnter__24RS2_Action_Template_libsFv
void RS2_Action_Template_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    if (AV(0x8) != 0) {
        Action_Init();
        AV(0x8) = 0;
    }
    RS2_Pawn_Player_libs* p = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)AV(0xe4));
    p->PawnPlr_ResetAttackIntel();
    AV(0x10) = -1;
    AV(0x14) = -1;
}

// Action_bUpdate__24RS2_Action_Template_libsFv
long RS2_Action_Template_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    AF(0x18) += SlowMotion_GetRealDT(m_scr, *(object*)&m_obj);
    return 0;
}

// Action_Reinit__24RS2_Action_Template_libsFv
void RS2_Action_Template_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    AF(0x18) = 0.0f;
    AV(0xc) = 1;
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)AV(0xe8)))->PC_LockStick(0);
}

// Action_GetNextState__24RS2_Action_Template_libsFv
long RS2_Action_Template_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    if (AV(0x10) != -1) {
        long cur = AV(0x10);
        AV(0x10) = -1;
        return ((long*)((char*)m_vars + 0x1c))[cur];
    }
    return 0;
}

// Action_GetTimer__24RS2_Action_Template_libsFv
float RS2_Action_Template_libs::Action_GetTimer() {
    SCR2CPP_Context ctx(m_scr);
    return AF(0x18);
}

// Action_ResetStackedAction__24RS2_Action_Template_libsFv
void RS2_Action_Template_libs::Action_ResetStackedAction() {
    SCR2CPP_Context ctx(m_scr);
    AV(0x10) = -1;
    AV(0x14) = -1;
}

// Action_GetInterruptingAction__24RS2_Action_Template_libsFl
long RS2_Action_Template_libs::Action_GetInterruptingAction(long a) {
    SCR2CPP_Context ctx(m_scr);
    long r = ((long*)((char*)m_vars + 0x1c))[a];
    if (r != -1) {
        return r;
    }
    switch (a) {
    case 0x0c: return 0x1d;
    case 0x1d: return 0x32;
    case 0x0e: return 0x22;
    case 0x1e: return 0x25;
    case 0x2b: return 0x0a;
    case 0x0a: return 0x20;
    case 0x10: return 0x28;
    case 0x19: return 0x2e;
    case 0x1f: return 0x33;
    case 0x23: return 0x36;
    case 0x29: return 0x3b;
    case 0x2a: return 0x3c;
    case 0x2c: return 0x10;
    }
    return -1;
}

// __ct__24RS2_Action_Template_libsFP3SCR
RS2_Action_Template_libs::RS2_Action_Template_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Action_functions_Init_14 = Action_functions_Init(scr);
    m_Action_Public_Init_18 = Action_Public_Init(scr);
}

// __dt__24RS2_Action_Template_libsFv
RS2_Action_Template_libs::~RS2_Action_Template_libs() {}

// StaticInit__24RS2_Action_Template_libsFv
void RS2_Action_Template_libs::StaticInit() {
    Action_functions_StaticInit();
    Action_Public_StaticInit();
}

// Init__24RS2_Action_Template_libsFP3SCR
void RS2_Action_Template_libs::Init(SCR* scr) {
    m_Action_functions_Init_14 = Action_functions_Init(scr);
    m_Action_Public_Init_18 = Action_Public_Init(scr);
}

// Action_functions_StaticInit__24RS2_Action_Template_libsFv
void RS2_Action_Template_libs::Action_functions_StaticInit() {}

// Action_functions_Init__24RS2_Action_Template_libsFP3SCR
void* RS2_Action_Template_libs::Action_functions_Init(SCR* scr) { return 0; }

// Action_Public_StaticInit__24RS2_Action_Template_libsFv
void RS2_Action_Template_libs::Action_Public_StaticInit() {}

// Action_Public_Init__24RS2_Action_Template_libsFP3SCR
void* RS2_Action_Template_libs::Action_Public_Init(SCR* scr) { return 0; }
