#include "ai2cpp/interfaces.h"

// Class RS2_Spinner_libs (vtable order from `fmatch.py vtable RS2_Spinner_libs`).
// Layout: vptr +4, CheckPoint_LIB vbptr +8, m_vars 0xC, m_initVars 0x10, m_staticVars 0x14,
// Init results 0x18/0x1C/0x20/0x24, Root at 0x28.

class RS2_Spinner_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0xC
    void* m_initVars;    // 0x10
    void* m_staticVars;  // 0x14
    long m_baseInit;     // 0x18
    long m_callbacksInit;   // 0x1C
    long m_initCallbackInit; // 0x20
    long m_checkpointsInit;  // 0x24
    RS2_Spinner_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Spinner_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void Spinner_Activate(long);
    long Spinner_Base_Init(SCR*);
    static void Spinner_Base_StaticInit();
    long Spinner_Callbacks_Init(SCR*);
    static void Spinner_Callbacks_StaticInit();
    long Spinner_Checkpoints_Init(SCR*);
    static void Spinner_Checkpoints_StaticInit();
    void Spinner_ComputeSoundParam(float);
    float Spinner_ComputeSpeedX(float, long);
    float Spinner_ComputeSpeedY(float, long);
    float Spinner_ComputeSpeedZ(float, long);
    long Spinner_FirstInit(ViD_tt_Stock_&);
    long Spinner_InitCallback_Init(SCR*);
    static void Spinner_InitCallback_StaticInit();
    long Spinner_LastInit(ViD_tt_Stock_&);
    void Spinner_Rotate(long, float, long);
    void Spinner_SetRotationX(float, float, float);
    void Spinner_SetRotationY(float, float, float);
    void Spinner_SetRotationZ(float, float, float);
    void TExec_Spinner_Activate(ViD_tt_Stock_&);
    long TExec_Spinner_RotationChangeOrder(ViD_tt_Stock_&);
    long TExec_Spinner_SetRotationX(ViD_tt_Stock_&);
    long TExec_Spinner_SetRotationY(ViD_tt_Stock_&);
    long TExec_Spinner_SetRotationZ(ViD_tt_Stock_&);
    static long TRIGGER_Spinner_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Spinner_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_RotationChangeOrder(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_SetRotationX(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_SetRotationY(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_SetRotationZ(void*, ViD_tt_Stock_&);
};

void RS2_Spinner_libs::Init(SCR* scr) {
    m_baseInit = Spinner_Base_Init(scr);
    m_callbacksInit = Spinner_Callbacks_Init(scr);
    m_initCallbackInit = Spinner_InitCallback_Init(scr);
    m_checkpointsInit = Spinner_Checkpoints_Init(scr);
}
