#include "ai2cpp/interfaces.h"

// Class RS2_Spinner (vtable order from `fmatch.py vtable RS2_Spinner`).
// Own members: m_vars 0x28, m_initVars 0x2C, m_staticVars 0x30; Root at 0x34, CheckPoint_LIB at 0x3C; sizeof 0x4C.

#define VARS_L(o) (*(long*)((char*)m_vars + (o)))

extern float TIME_GetDT_C();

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


class RS2_Spinner : public RS2_Spinner_libs {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    RS2_Spinner(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Spinner();
    static RS2_Spinner* Create(SCR*);
    static long TRACK_Spinner_Loop(void*, unsigned long);
    long _Spinner_Loop();
};

long RS2_Spinner::_Spinner_Loop() {
    if (VARS_L(0) != 0) {
        float dt = TIME_GetDT_C();
        Spinner_Rotate(VARS_L(0x10), dt, 1);
        Spinner_Rotate(VARS_L(0x14), dt, 0);
        Spinner_Rotate(VARS_L(0x18), dt, 0);
    }
    return 2;
}

long RS2_Spinner::TRACK_Spinner_Loop(void* self, unsigned long) {
    return ((RS2_Spinner*)self)->_Spinner_Loop();
}

RS2_Spinner::RS2_Spinner(SCR* scr) : RS2_Spinner_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Spinner::~RS2_Spinner() {}

RS2_Spinner* RS2_Spinner::Create(SCR* scr) { return new RS2_Spinner(scr); }

void RS2_Spinner::StaticInit() { RS2_Spinner_libs::StaticInit(); }

void RS2_Spinner::Init(SCR* scr) {}

#pragma push
#pragma warning off (10184)   // bare blr base-style Cast_* bodies: no return value
Damage_LIB* RS2_Spinner::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_Spinner::Cast_CheckPoint_LIB() { return this; }
Message_LIB* RS2_Spinner::Cast_Message_LIB() {}
Ingredient_LIB* RS2_Spinner::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Spinner::Cast_Quest_LIB() {}
#pragma pop
