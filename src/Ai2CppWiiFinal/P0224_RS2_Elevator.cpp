#include "ai2cpp/interfaces.h"
#pragma warning off (10184)

float TIME_GetDT_C();

class RS2_Elevator_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    char m_pad1C[0x14];   // unknown members up to 0x30
    RS2_Elevator_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Elevator_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    long Elevator_Base_Init(SCR*);
    static void Elevator_Base_StaticInit();
    long Elevator_Callbacks_Init(SCR*);
    static void Elevator_Callbacks_StaticInit();
    long Elevator_Checkpoints_Init(SCR*);
    static void Elevator_Checkpoints_StaticInit();
    void Elevator_CloseDoor();
    long Elevator_FirstInit(ViD_tt_Stock_&);
    void Elevator_FreeSwitch();
    void Elevator_GotoFloor(long);
    long Elevator_InitCallback_Init(SCR*);
    static long Elevator_InitCallback_StaticInit();
    long Elevator_LastInit(ViD_tt_Stock_&);
    long Elevator_MessageImplementation_Init(SCR*);
    static void Elevator_MessageImplementation_StaticInit();
    void Elevator_OpenDoor();
    void Elevator_StartSynchro();
    void Elevator_StopSynchro();
    long TExec_Elevator_GoDown(ViD_tt_Stock_&);
    long TExec_Elevator_GoNext(ViD_tt_Stock_&);
    long TExec_Elevator_GoUp(ViD_tt_Stock_&);
    long TExec_Elevator_GotoFloor(ViD_tt_Stock_&);
    long TExec_Elevator_NotifyFloor(ViD_tt_Stock_&);
    long TExec_Elevator_SyncPlayer(ViD_tt_Stock_&);
    static long TRIGGER_Elevator_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Elevator_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GoDown(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GoNext(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GoUp(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GotoFloor(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_NotifyFloor(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_SyncPlayer(void*, ViD_tt_Stock_&);
};

class RS2_Elevator : public RS2_Elevator_libs {
public:
    void* m_vars;   // 0x30
    void* m_initVars;   // 0x34
    void* m_staticVars;   // 0x38
    RS2_Elevator(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Elevator();
    static RS2_Elevator* Create(SCR*);
    static long TRACK_Elevator_Loop(void*, unsigned long);
    long _Elevator_Loop();
};

long RS2_Elevator::_Elevator_Loop() {
    switch (*(long*)((char*)m_initVars + 0x17a0)) {
    case 1: {
        float dt = TIME_GetDT_C();
        *(float*)((char*)m_initVars + 0x179c) = *(float*)((char*)m_initVars + 0x179c) - dt;
        if (*(float*)((char*)m_initVars + 0x179c) <= 0.0f) {
            *(long*)((char*)m_initVars + 0x17a0) = 0;
            Elevator_OpenDoor();
            Elevator_FreeSwitch();
        }
        break;
    }
    case 2: {
        float dt = TIME_GetDT_C();
        *(float*)((char*)m_initVars + 0x179c) = *(float*)((char*)m_initVars + 0x179c) - dt;
        if (*(float*)((char*)m_initVars + 0x179c) <= 0.0f) {
            *(long*)((char*)m_initVars + 0x17a0) = 3;
            Elevator_GotoFloor(*(long*)((char*)m_initVars + 0x1794));
            Elevator_StopSynchro();
        }
        break;
    }
    }
    return 2;
}

long RS2_Elevator::TRACK_Elevator_Loop(void* self, unsigned long) {
    return ((RS2_Elevator*)self)->_Elevator_Loop();
}

RS2_Elevator::RS2_Elevator(SCR* scr) : RS2_Elevator_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Elevator::~RS2_Elevator() {}

RS2_Elevator* RS2_Elevator::Create(SCR* scr) {
    return new RS2_Elevator(scr);
}

void RS2_Elevator::StaticInit() {
    RS2_Elevator_libs::StaticInit();
}

void RS2_Elevator::Init(SCR* scr) {}

Damage_LIB* RS2_Elevator::Cast_Damage_LIB() {}

CheckPoint_LIB* RS2_Elevator::Cast_CheckPoint_LIB() {
    return this;
}

Message_LIB* RS2_Elevator::Cast_Message_LIB() {
    return this;
}

Ingredient_LIB* RS2_Elevator::Cast_Ingredient_LIB() {}

Quest_LIB* RS2_Elevator::Cast_Quest_LIB() {}
