#include "ai2cpp/interfaces.h"

class RS2_Actor : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    virtual ~RS2_Actor();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

class RS2_Actor_libs : public RS2_Actor {
public:
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual long Actor_GetHealth();
    virtual void Actor_SetHealth(long h);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long a);
    virtual void Actor_TakeDamage(S_DamageContext ctx);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long r);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long id);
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
    virtual object Actor_GetImpactAreaObject(long idx);
    virtual object Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float f);
};

class RS2_Actor_Enhanced_libs : public RS2_Actor_libs {
public:
    char pad0C[0x44 - 0xC];
    virtual ~RS2_Actor_Enhanced_libs();
    virtual long Actor_IsDead();
    virtual long Actor_GetHealth();
    virtual void Actor_SetHealth(long h);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long a);
    virtual void Actor_TakeDamage(S_DamageContext ctx);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long r);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long id);
    virtual long Actor_CanFeedbackTargetting();
    virtual void Actor_DamageContext_Reset(S_DamageContext& ctx);
    RS2_Actor_Enhanced_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Actor_Enhanced : public RS2_Actor_Enhanced_libs {
public:
    void* m_vars;          // 0x44
    void* m_initVars;      // 0x48
    void* m_staticVars;    // 0x4C

    RS2_Actor_Enhanced(SCR* scr);
    virtual ~RS2_Actor_Enhanced();
    static RS2_Actor_Enhanced* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

RS2_Actor_Enhanced::RS2_Actor_Enhanced(SCR* scr) : RS2_Actor_Enhanced_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Actor_Enhanced::~RS2_Actor_Enhanced() {}

RS2_Actor_Enhanced* RS2_Actor_Enhanced::Create(SCR* scr) {
    return new RS2_Actor_Enhanced(scr);
}

void RS2_Actor_Enhanced::StaticInit() {
    RS2_Actor_Enhanced_libs::StaticInit();
}

void RS2_Actor_Enhanced::Init(SCR* scr) {}
