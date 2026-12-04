#pragma pool_data on
#pragma merge_float_consts on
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

// The unit's .bss (pooled), written by RS2_Tutorial_Dummy_Functions_StaticInit; the objects at +0xc/+0x10/+0x2c/
// +0x3c/+0x4c are constructed by the unit's static initializer (fn_1_D0D34).
unsigned long lbl_1_bss_4A8;
unsigned long lbl_1_bss_4AC;
unsigned long lbl_1_bss_4B0;
object lbl_1_bss_4B4;
object lbl_1_bss_4B8;
unsigned long lbl_1_bss_4BC;
unsigned long lbl_1_bss_4C0;
unsigned long lbl_1_bss_4C4;
unsigned long lbl_1_bss_4C8;
unsigned long lbl_1_bss_4CC;
unsigned long lbl_1_bss_4D0;
object lbl_1_bss_4D4;
unsigned long lbl_1_bss_4D8;
unsigned long lbl_1_bss_4DC;
unsigned long lbl_1_bss_4E0;
object lbl_1_bss_4E4;
unsigned long lbl_1_bss_4E8;
unsigned long lbl_1_bss_4EC;
unsigned long lbl_1_bss_4F0;
object lbl_1_bss_4F4;
unsigned long lbl_1_bss_4F8;
unsigned long lbl_1_bss_4FC;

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

void RS2_Tutorial_Dummy_libs::RS2_Tutorial_Dummy_Functions_StaticInit() {
    lbl_1_bss_4FC = LOA_pt_KeySearchRealAddress(0x05e01074, 0);
    lbl_1_bss_4F8 = 0x7e305fea;
    lbl_1_bss_4F4.m_handle = (void*)LOA_pt_KeySearchRealAddress(0x7e305cce, 0);
    lbl_1_bss_4F0 = LOA_pt_KeySearchRealAddress(0xa00037c0, 0);
    lbl_1_bss_4EC = LOA_pt_KeySearchRealAddress(0x1d3037ff, 0);
    lbl_1_bss_4E8 = 0x10000136;
    lbl_1_bss_4E4.m_handle = (void*)LOA_pt_KeySearchRealAddress(0x0b304297, 0);
    lbl_1_bss_4E0 = LOA_pt_KeySearchRealAddress(0xa00037eb, 0);
    lbl_1_bss_4DC = LOA_pt_KeySearchRealAddress(0x1d3031bc, 0);
    lbl_1_bss_4D8 = LOA_pt_KeySearchRealAddress(0x1d3030a5, 0);
    lbl_1_bss_4D4.m_handle = (void*)LOA_pt_KeySearchRealAddress(0x083016f3, 0);
    lbl_1_bss_4D0 = LOA_pt_KeySearchRealAddress(0x083104f1, 0);
    lbl_1_bss_4CC = LOA_pt_KeySearchRealAddress(0x1d302c7b, 0);
    lbl_1_bss_4C8 = LOA_pt_KeySearchRealAddress(0x1d3032dc, 0);
    lbl_1_bss_4C4 = LOA_pt_KeySearchRealAddress(0x1d302c81, 0);
    lbl_1_bss_4C0 = LOA_pt_KeySearchRealAddress(0x08310528, 0);
    lbl_1_bss_4BC = LOA_pt_KeySearchRealAddress(0x1d302ca3, 0);
    lbl_1_bss_4B8.m_handle = (void*)LOA_pt_KeySearchRealAddress(0x0830030c, 0);
    lbl_1_bss_4B4.m_handle = (void*)LOA_pt_KeySearchRealAddress(0x06001962, 0);
    lbl_1_bss_4B0 = LOA_pt_KeySearchRealAddress(0xa000378d, 0);
    lbl_1_bss_4AC = LOA_pt_KeySearchRealAddress(0xa000379a, 0);
    lbl_1_bss_4A8 = LOA_pt_KeySearchRealAddress(0x0831049d, 0);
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
