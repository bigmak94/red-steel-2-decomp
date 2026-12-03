#include "ai2cpp/interfaces.h"

float TIME_GetDT_C();

class RS2_Timer_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;            // 0x10
    void* m_initVars;        // 0x14
    void* m_staticVars;      // 0x18
    long m_baseInit;         // 0x1C
    long m_callbacksInit;    // 0x20
    long m_publicInit;       // 0x24
    long m_msgImplInit;      // 0x28
    long m_checkpointsInit;  // 0x2C
    long m_initCallbackInit; // 0x30
    RS2_Timer_libs(SCR* scr);
    virtual ~RS2_Timer_libs();
    virtual void Timer_Loop();
    virtual void Timer_Reset();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void Timer_Display();
    void Timer_Undisplay();
    static void Timer_Base_StaticInit();
    long Timer_Base_Init(SCR* scr);
    static void Timer_Callbacks_StaticInit();
    long Timer_Callbacks_Init(SCR* scr);
    static void Timer_Public_StaticInit();
    long Timer_Public_Init(SCR* scr);
    static void Timer_MessageImplementation_StaticInit();
    long Timer_MessageImplementation_Init(SCR* scr);
    static void Timer_Checkpoints_StaticInit();
    long Timer_Checkpoints_Init(SCR* scr);
    static void Timer_InitCallback_StaticInit();
    long Timer_InitCallback_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Timer : public RS2_Timer_libs {
public:
    void* m_vars;        // 0x34
    void* m_initVars;    // 0x38
    void* m_staticVars;  // 0x3C
    RS2_Timer(SCR* scr);
    virtual ~RS2_Timer();
    static RS2_Timer* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _Timer_Loop();
    static long TRACK_Timer_Loop(void* self, unsigned long);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

// _Timer_Loop__9RS2_TimerFv
long RS2_Timer::_Timer_Loop() {
    if (*(long*)m_vars != 0) {
        Timer_Loop();
        Timer_Display();
    } else if (*(long*)((char*)m_initVars + 0x5F4) != 0) {
        if (*(float*)((char*)m_initVars + 0x5F0) < 0.0f) {
            *(long*)((char*)m_initVars + 0x5F4) = 0;
            Timer_Undisplay();
        } else {
            *(float*)((char*)m_initVars + 0x5F0) -= TIME_GetDT_C();
        }
    }
    return 2;
}

// TRACK_Timer_Loop__9RS2_TimerFPvUl
long RS2_Timer::TRACK_Timer_Loop(void* self, unsigned long) {
    return ((RS2_Timer*)self)->_Timer_Loop();
}

// __ct__9RS2_TimerFP3SCR
RS2_Timer::RS2_Timer(SCR* scr) : RS2_Timer_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__9RS2_TimerFv
RS2_Timer::~RS2_Timer() {}

// Create__9RS2_TimerFP3SCR
RS2_Timer* RS2_Timer::Create(SCR* scr) {
    return new RS2_Timer(scr);
}

// StaticInit__9RS2_TimerFv
void RS2_Timer::StaticInit() {
    RS2_Timer_libs::StaticInit();
}

// Init__9RS2_TimerFP3SCR
void RS2_Timer::Init(SCR* scr) {}

// Cast_Quest_LIB__9RS2_TimerFv
Quest_LIB* RS2_Timer::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__9RS2_TimerFv
Ingredient_LIB* RS2_Timer::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__9RS2_TimerFv
Message_LIB* RS2_Timer::Cast_Message_LIB() { return this; }

// Cast_CheckPoint_LIB__9RS2_TimerFv
CheckPoint_LIB* RS2_Timer::Cast_CheckPoint_LIB() { return this; }

// Cast_Damage_LIB__9RS2_TimerFv
Damage_LIB* RS2_Timer::Cast_Damage_LIB() {}
