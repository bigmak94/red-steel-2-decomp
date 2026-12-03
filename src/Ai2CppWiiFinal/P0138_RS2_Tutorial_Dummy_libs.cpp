#include "ai2cpp/interfaces.h"

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0xC];   // unknown members up to 0x24
    RS2_Actor_libs(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual vector Actor_GetPosition();
    virtual vector Actor_GetSpecialMoveStartPos();
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual float Actor_GetTimeOfDeath();
    virtual float Actor_GetDeathLatency();
    virtual long Actor_GetNumImpactAreas();
    virtual object Actor_GetImpactAreaObject(long);
    virtual object Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    void* m_vars;   // 0x24
    void* m_initVars;   // 0x28
    void* m_staticVars;   // 0x2C
    RS2_Actor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
};

class RS2_Actor_Enhanced_libs : public RS2_Actor {
public:
    void* m_vars;   // 0x30
    void* m_initVars;   // 0x34
    void* m_staticVars;   // 0x38
    void* m_Actor_Enhanced_Functions_Init_3c;   // 0x3C
    void* m_Actor_Enhanced_Public_Init_40;   // 0x40
    RS2_Actor_Enhanced_libs(SCR* scr);
    virtual ~RS2_Actor_Enhanced_libs();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual long Actor_CanFeedbackTargetting();
    virtual void Actor_DamageContext_Reset(S_DamageContext&);
};

class RS2_Actor_Enhanced : public RS2_Actor_Enhanced_libs {
public:
    void* m_vars;   // 0x44
    void* m_initVars;   // 0x48
    void* m_staticVars;   // 0x4C
    RS2_Actor_Enhanced(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor_Enhanced();
};

class RS2_Tutorial_Dummy_libs : public RS2_Actor_Enhanced {
public:
    void* m_vars;   // 0x50
    void* m_initVars;   // 0x54
    void* m_staticVars;   // 0x58
    long m_tutFuncInit;   // 0x5C  (RS2_Tutorial_Dummy_Tutorials_Functions_Init result)
    long m_funcInit;      // 0x60  (RS2_Tutorial_Dummy_Functions_Init result)
    long m_publicInit;    // 0x64  (RS2_Tutorial_Dummy_Public_Init result)
    RS2_Tutorial_Dummy_libs(SCR* scr);
    virtual ~RS2_Tutorial_Dummy_libs();
    virtual long Actor_IsActive();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual long Actor_GetNumImpactAreas();
    virtual object Actor_GetImpactAreaObject(long);
    static long TRIGGER_Tutorial_Dummy_OnDestroy(void* self, ViD_tt_Stock_& stk);
    long Tutorial_Dummy_OnDestroy(ViD_tt_Stock_& stk);
    static void RS2_Tutorial_Dummy_Tutorials_Functions_StaticInit();
    long RS2_Tutorial_Dummy_Tutorials_Functions_Init(SCR* scr);
    static void RS2_Tutorial_Dummy_Functions_StaticInit();
    long RS2_Tutorial_Dummy_Functions_Init(SCR* scr);
    static void RS2_Tutorial_Dummy_Public_StaticInit();
    long RS2_Tutorial_Dummy_Public_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// Static block written by RS2_Tutorial_Dummy_Functions_StaticInit (offsets 0x0..0x54 of one aggregate)
static unsigned long s_dummyFuncStatics[22];

long LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

long RS2_Tutorial_Dummy_libs::TRIGGER_Tutorial_Dummy_OnDestroy(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Tutorial_Dummy_libs*)self)->Tutorial_Dummy_OnDestroy(stk);
}

float RS2_Tutorial_Dummy_libs::Actor_GetAutoLockingRange() {
    SCR2CPP_Context ctx(m_scr);
    return 0.0f;
}

long RS2_Tutorial_Dummy_libs::Actor_GetNumImpactAreas() {
    SCR2CPP_Context ctx(m_scr);
    return 3;
}

object RS2_Tutorial_Dummy_libs::Actor_GetImpactAreaObject(long idx) {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + idx * 4 + 0x17c);
}

long RS2_Tutorial_Dummy_libs::Actor_CanFeedbackTargetting() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x148);
}

// NONMATCHING: 93% the static block base register is computed after the first LOA call (original hoists lis/addi before it) and the offset-0 store reuses the hi part
void RS2_Tutorial_Dummy_libs::RS2_Tutorial_Dummy_Functions_StaticInit() {
    s_dummyFuncStatics[21] = LOA_pt_KeySearchRealAddress(0x05e01074, 0);
    s_dummyFuncStatics[20] = 0x7e305fea;
    s_dummyFuncStatics[19] = LOA_pt_KeySearchRealAddress(0x7e305cce, 0);
    s_dummyFuncStatics[18] = LOA_pt_KeySearchRealAddress(0xa00037c0, 0);
    s_dummyFuncStatics[17] = LOA_pt_KeySearchRealAddress(0x1d3037ff, 0);
    s_dummyFuncStatics[16] = 0x10000136;
    s_dummyFuncStatics[15] = LOA_pt_KeySearchRealAddress(0x0b304297, 0);
    s_dummyFuncStatics[14] = LOA_pt_KeySearchRealAddress(0xa00037eb, 0);
    s_dummyFuncStatics[13] = LOA_pt_KeySearchRealAddress(0x1d3031bc, 0);
    s_dummyFuncStatics[12] = LOA_pt_KeySearchRealAddress(0x1d3030a5, 0);
    s_dummyFuncStatics[11] = LOA_pt_KeySearchRealAddress(0x083016f3, 0);
    s_dummyFuncStatics[10] = LOA_pt_KeySearchRealAddress(0x083104f1, 0);
    s_dummyFuncStatics[9] = LOA_pt_KeySearchRealAddress(0x1d302c7b, 0);
    s_dummyFuncStatics[8] = LOA_pt_KeySearchRealAddress(0x1d3032dc, 0);
    s_dummyFuncStatics[7] = LOA_pt_KeySearchRealAddress(0x1d302c81, 0);
    s_dummyFuncStatics[6] = LOA_pt_KeySearchRealAddress(0x08310528, 0);
    s_dummyFuncStatics[5] = LOA_pt_KeySearchRealAddress(0x1d302ca3, 0);
    s_dummyFuncStatics[4] = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
    s_dummyFuncStatics[3] = LOA_pt_KeySearchRealAddress(0x06001962, 0);
    s_dummyFuncStatics[2] = LOA_pt_KeySearchRealAddress(0xa000378d, 0);
    s_dummyFuncStatics[1] = LOA_pt_KeySearchRealAddress(0xa000379a, 0);
    s_dummyFuncStatics[0] = LOA_pt_KeySearchRealAddress(0x0831049d, 0);
}




RS2_Tutorial_Dummy_libs::RS2_Tutorial_Dummy_libs(SCR* scr) : RS2_Actor_Enhanced(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_Tutorial_Dummy_libs::~RS2_Tutorial_Dummy_libs() {}

void RS2_Tutorial_Dummy_libs::StaticInit() {
    RS2_Tutorial_Dummy_Tutorials_Functions_StaticInit();
    RS2_Tutorial_Dummy_Functions_StaticInit();
    RS2_Tutorial_Dummy_Public_StaticInit();
}

void RS2_Tutorial_Dummy_libs::Init(SCR* scr) {
    m_tutFuncInit = RS2_Tutorial_Dummy_Tutorials_Functions_Init(scr);
    m_funcInit = RS2_Tutorial_Dummy_Functions_Init(scr);
    m_publicInit = RS2_Tutorial_Dummy_Public_Init(scr);
}

long RS2_Tutorial_Dummy_libs::RS2_Tutorial_Dummy_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_Tutorial_Dummy_libs::RS2_Tutorial_Dummy_Public_StaticInit() {
}

long RS2_Tutorial_Dummy_libs::RS2_Tutorial_Dummy_Public_Init(SCR* scr) {
    return 0;
}
