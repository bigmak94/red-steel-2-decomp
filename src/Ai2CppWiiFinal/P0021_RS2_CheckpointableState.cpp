#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
struct SCR_tt_Trigger_;
void SCR_TrackCurStop_C();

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

class RS2_CheckpointableState : public RS2_CheckpointableState_libs {
public:
    void* m_vars;        // 0x1C
    void* m_initVars;    // 0x20
    void* m_staticVars;  // 0x24
    RS2_CheckpointableState(SCR* scr);
    virtual ~RS2_CheckpointableState();
    static RS2_CheckpointableState* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _RS2_CheckpointableState_Track_Init();
    static long TRACK_RS2_CheckpointableState_Track_Init(void* self, unsigned long);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

long RS2_CheckpointableState::_RS2_CheckpointableState_Track_Init() {
    RS2_CheckpointableState_SetState(*(long*)m_vars);
    SCR_TrackCurStop_C();
    return 2;
}

long RS2_CheckpointableState::TRACK_RS2_CheckpointableState_Track_Init(void* self, unsigned long) {
    RS2_CheckpointableState* s = (RS2_CheckpointableState*)self;
    s->RS2_CheckpointableState_SetState(*(long*)s->m_vars);
    SCR_TrackCurStop_C();
    return 2;
}

RS2_CheckpointableState::RS2_CheckpointableState(SCR* scr) : RS2_CheckpointableState_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_CheckpointableState::~RS2_CheckpointableState() {}

RS2_CheckpointableState* RS2_CheckpointableState::Create(SCR* scr) {
    return new RS2_CheckpointableState(scr);
}

void RS2_CheckpointableState::StaticInit() {
    RS2_CheckpointableState_libs::StaticInit();
}

void RS2_CheckpointableState::Init(SCR* scr) {}

Damage_LIB* RS2_CheckpointableState::Cast_Damage_LIB() {}

CheckPoint_LIB* RS2_CheckpointableState::Cast_CheckPoint_LIB() {
    return this;
}

Message_LIB* RS2_CheckpointableState::Cast_Message_LIB() {}

Ingredient_LIB* RS2_CheckpointableState::Cast_Ingredient_LIB() {}

Quest_LIB* RS2_CheckpointableState::Cast_Quest_LIB() {}
