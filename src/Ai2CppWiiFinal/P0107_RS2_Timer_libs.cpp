#include "ai2cpp/interfaces.h"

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

// __ct__14RS2_Timer_libsFP3SCR
RS2_Timer_libs::RS2_Timer_libs(SCR* scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// __dt__14RS2_Timer_libsFv
RS2_Timer_libs::~RS2_Timer_libs() {}

// StaticInit__14RS2_Timer_libsFv
void RS2_Timer_libs::StaticInit() {
    Timer_Base_StaticInit();
    Timer_Callbacks_StaticInit();
    Timer_Public_StaticInit();
    Timer_MessageImplementation_StaticInit();
    Timer_Checkpoints_StaticInit();
    Timer_InitCallback_StaticInit();
}

// Init__14RS2_Timer_libsFP3SCR
void RS2_Timer_libs::Init(SCR* scr) {
    m_baseInit = Timer_Base_Init(scr);
    m_callbacksInit = Timer_Callbacks_Init(scr);
    m_publicInit = Timer_Public_Init(scr);
    m_msgImplInit = Timer_MessageImplementation_Init(scr);
    m_checkpointsInit = Timer_Checkpoints_Init(scr);
    m_initCallbackInit = Timer_InitCallback_Init(scr);
}
