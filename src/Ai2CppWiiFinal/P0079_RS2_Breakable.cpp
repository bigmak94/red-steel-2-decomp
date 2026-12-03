#include "ai2cpp/interfaces.h"



class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad0C[0x30 - 0xC];
    RS2_Actor_libs(SCR* scr);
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
};

class RS2_Actor : public RS2_Actor_libs {
public:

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
    char pad30[0x50 - 0x30];
    RS2_Actor_Enhanced_libs(SCR* scr);
    virtual ~RS2_Actor_Enhanced_libs();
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
    virtual long Actor_CanFeedbackTargetting();
    virtual void Actor_DamageContext_Reset(S_DamageContext&);
};

class RS2_Actor_Enhanced : public RS2_Actor_Enhanced_libs {
public:

    RS2_Actor_Enhanced(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor_Enhanced();
};

class RS2_Breakable_libs : public RS2_Actor_Enhanced, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void Breakable_PlayHit();
    void Breakable_Destroyed();
    long Breakable_FindTransition();
    void Breakable_SwitchTransition(long t);
    void Breakable_BlinkSet();
    RS2_Breakable_libs(SCR* scr);
    virtual ~RS2_Breakable_libs();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual long Actor_IsFightingTarget();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void Breakable_UpdateTargetting();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
};

class RS2_Breakable : public RS2_Breakable_libs {
public:
    char pad58[0x8C - 0x58];
    RS2_Breakable(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Breakable();
};

#pragma push
#pragma warning off (10184)
Quest_LIB* RS2_Breakable::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Breakable::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Breakable::Cast_Message_LIB() { return this; }
CheckPoint_LIB* RS2_Breakable::Cast_CheckPoint_LIB() { return this; }
Damage_LIB* RS2_Breakable::Cast_Damage_LIB() { return this; }
#pragma pop
