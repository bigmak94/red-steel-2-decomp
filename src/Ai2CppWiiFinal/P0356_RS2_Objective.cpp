#include "ai2cpp/interfaces.h"

struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
long SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
void SCR_InitMetaWait(float t);
long SCR_b_CheckMetaWait();
void SCR_TrackCurStop_C();

class RS2_Objective_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    char m_pad1C[0x1C];   // unknown members up to 0x38
    RS2_Objective_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Objective_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    void RS2_Objective_OnStarted();
    static long TRIGGER_Objective_OnDestroy(void*, ViD_tt_Stock_&);
};

class RS2_Objective : public RS2_Objective_libs {
public:
    void* m_vars;   // 0x38
    void* m_initVars;   // 0x3C
    void* m_staticVars;   // 0x40
    RS2_Objective(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Objective();
    static RS2_Objective* Create(SCR*);
    static long TRACK_RS2_Objective_Init(void*, unsigned long);
    static long TRACK_RS2_Objective_Wait(void*, unsigned long);
    long _RS2_Objective_Init();
    long _RS2_Objective_Wait();
};

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

// _RS2_Objective_Init__13RS2_ObjectiveFv
long RS2_Objective::_RS2_Objective_Init() {
    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(
        &sig, m_scr, "Objective_OnDestroy", RS2_Objective_libs::TRIGGER_Objective_OnDestroy);
    SCR_CBAdd_C(m_scr, 0xdffff, &sig);
    SCR_TrackCurStop_C();
    return 2;
}

// _RS2_Objective_Wait__13RS2_ObjectiveFv
long RS2_Objective::_RS2_Objective_Wait() {
    if (SCR_i_GetMetaLabel() != 1) {
        SCR_SetMetaLabel(1);
        SCR_InitMetaWait(*(float*)((char*)m_initVars + 0x30));
        return 1;
    }
    if (SCR_b_CheckMetaWait() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    RS2_Objective_OnStarted();
    SCR_TrackCurStop_C();
    return 2;
}

// TRACK_RS2_Objective_Init__13RS2_ObjectiveFPvUl
long RS2_Objective::TRACK_RS2_Objective_Init(void* self, unsigned long) {
    return ((RS2_Objective*)self)->_RS2_Objective_Init();
}

// TRACK_RS2_Objective_Wait__13RS2_ObjectiveFPvUl
long RS2_Objective::TRACK_RS2_Objective_Wait(void* self, unsigned long) {
    return ((RS2_Objective*)self)->_RS2_Objective_Wait();
}

// __ct__13RS2_ObjectiveFP3SCR
RS2_Objective::RS2_Objective(SCR* scr) : RS2_Objective_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__13RS2_ObjectiveFv
RS2_Objective::~RS2_Objective() {}

// Create__13RS2_ObjectiveFP3SCR
RS2_Objective* RS2_Objective::Create(SCR* scr) { return new RS2_Objective(scr); }

// StaticInit__13RS2_ObjectiveFv
void RS2_Objective::StaticInit() { RS2_Objective_libs::StaticInit(); }

// Init__13RS2_ObjectiveFP3SCR
void RS2_Objective::Init(SCR* scr) {}

#pragma push
#pragma warning off (10184)
// Cast_Quest_LIB__13RS2_ObjectiveFv
Quest_LIB* RS2_Objective::Cast_Quest_LIB() {}
// Cast_Ingredient_LIB__13RS2_ObjectiveFv
Ingredient_LIB* RS2_Objective::Cast_Ingredient_LIB() {}
// Cast_Damage_LIB__13RS2_ObjectiveFv
Damage_LIB* RS2_Objective::Cast_Damage_LIB() {}
#pragma pop

// Cast_Message_LIB__13RS2_ObjectiveFv
Message_LIB* RS2_Objective::Cast_Message_LIB() { return this; }

// Cast_CheckPoint_LIB__13RS2_ObjectiveFv
CheckPoint_LIB* RS2_Objective::Cast_CheckPoint_LIB() { return this; }
