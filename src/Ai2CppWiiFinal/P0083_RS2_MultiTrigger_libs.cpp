#include "ai2cpp/interfaces.h"

// Declaration-only chain up to RS2_Trigger_Base (layout and vtable order).
class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual vector Actor_SetHealth(long);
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
    char pad0C[0x30 - 0x0C];
};

class RS2_Actor : public RS2_Actor_libs, public virtual Message_LIB {
};

class RS2_Trigger_Base_libs : public RS2_Actor {
public:
    virtual ~RS2_Trigger_Base_libs();
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Trigger_ReinitAfterProcess();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg);
    virtual void MSGLIB_RegisterMe();
    char pad34[0x50 - 0x34];
};

class RS2_Trigger_Base : public RS2_Trigger_Base_libs {
public:
    RS2_Trigger_Base(SCR* scr);
    virtual ~RS2_Trigger_Base();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual long _RS2_Trigger_Test();
};

class RS2_MultiTrigger_libs : public RS2_Trigger_Base {
public:
    RS2_MultiTrigger_libs(SCR* scr);
    virtual ~RS2_MultiTrigger_libs();
    static void StaticInit();
    void Init(SCR* scr);
    void* m_vars;        // 0x50
    void* m_initVars;    // 0x54
    void* m_staticVars;  // 0x58
};

// __ct__21RS2_MultiTrigger_libsFP3SCR
RS2_MultiTrigger_libs::RS2_MultiTrigger_libs(SCR* scr) : RS2_Trigger_Base(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__21RS2_MultiTrigger_libsFv
RS2_MultiTrigger_libs::~RS2_MultiTrigger_libs() {}

void RS2_MultiTrigger_libs::StaticInit() {}
void RS2_MultiTrigger_libs::Init(SCR* scr) {}
