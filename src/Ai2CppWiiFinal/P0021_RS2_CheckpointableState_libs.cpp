#include "ai2cpp/interfaces.h"

#define SCR_UNIV_FLAG(u) (*(long*)((char*)(u) + 0x13df8))

struct SCR_tt_Trigger_;
struct ViD_tt_Stock_;
void* SCR_go_GetUniverseInit();
long SCR_ObjMe_C();
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);

class RS2_CheckpointableState_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0xC
    void* m_initVars;    // 0x10
    void* m_staticVars;  // 0x14
    void* m_funcs;       // 0x18
    RS2_CheckpointableState_libs(SCR* scr);
    virtual ~RS2_CheckpointableState_libs();
    virtual void Actor_CheckpointExchange(long* data, long mode);
    void RS2_CheckpointableState_SetState(long s);
    long RS2_CheckpointableState_FirstInit(ViD_tt_Stock_& stk);
    long TExec_State_Change(ViD_tt_Stock_& stk);
    static long TRIGGER_RS2_CheckpointableState_FirstInit(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_State_Change(void* self, ViD_tt_Stock_& stk);
    static void RS2_CheckpointableState_Functions_StaticInit();
    void* RS2_CheckpointableState_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

void RS2_CheckpointableState_libs::RS2_CheckpointableState_SetState(long s) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)m_vars = s;
    if (s != 0) {
        if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_vars + 4))) {
            SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_vars + 4));
        }
    } else {
        if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_vars + 0xe4))) {
            SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_vars + 0xe4));
        }
    }
}

void RS2_CheckpointableState_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (SCR_UNIV_FLAG(SCR_go_GetUniverseInit())) {
        *(long*)m_vars = 1;
        *data = *(long*)m_vars;
        SCR_UNIV_FLAG(SCR_go_GetUniverseInit()) = 0;
    }
    if (mode != 0) {
        *(long*)m_vars = *data;
    } else {
        *data = *(long*)m_vars;
    }
}

long RS2_CheckpointableState_libs::RS2_CheckpointableState_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long me = SCR_ObjMe_C();
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(*(object*)&me);
    return 0;
}

long RS2_CheckpointableState_libs::TExec_State_Change(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    RS2_CheckpointableState_SetState(*(long*)&stk);
    return 0;
}

long RS2_CheckpointableState_libs::TRIGGER_RS2_CheckpointableState_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_CheckpointableState_libs*)self)->RS2_CheckpointableState_FirstInit(stk);
}

long RS2_CheckpointableState_libs::TRIGGER_TExec_State_Change(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_CheckpointableState_libs*)self)->TExec_State_Change(stk);
}

RS2_CheckpointableState_libs::RS2_CheckpointableState_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_funcs = RS2_CheckpointableState_Functions_Init(scr);
}

RS2_CheckpointableState_libs::~RS2_CheckpointableState_libs() {}

void RS2_CheckpointableState_libs::StaticInit() {
    RS2_CheckpointableState_Functions_StaticInit();
}

void RS2_CheckpointableState_libs::Init(SCR* scr) {
    m_funcs = RS2_CheckpointableState_Functions_Init(scr);
}

void RS2_CheckpointableState_libs::RS2_CheckpointableState_Functions_StaticInit() {}

void* RS2_CheckpointableState_libs::RS2_CheckpointableState_Functions_Init(SCR* scr) {
    return 0;
}
