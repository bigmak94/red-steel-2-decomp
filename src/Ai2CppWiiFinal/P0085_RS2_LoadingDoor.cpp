#include "ai2cpp/interfaces.h"

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char padA[0x24];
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

class RS2_LoadingDoor_libs : public RS2_Actor, public virtual Ingredient_LIB, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    char padLD[0x30];
    RS2_LoadingDoor_libs(SCR* scr);
    virtual ~RS2_LoadingDoor_libs();
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void LoadingDoor_UpdateWaitDLU();
    virtual void LoadingDoor_NotifyGoodHit();
    virtual void LoadingDoor_NotifyWrongHit(long);
    virtual void LoadingDoor_CheckQTEInput();
    virtual void LoadingDoor_CheckPlayerPresence();
    virtual void LoadingDoor_DoComplete();
    virtual void LoadingDoor_DoReset();
    virtual void LoadingDoor_DoErrors();
    virtual long LoadingDoor_IsPlayerLookingAtMe();
    virtual long LibIngredient_IsSnapNeeded();
    virtual long LibIngredient_IsPosLockNeeded();
    virtual long LibIngredient_IsComplete();
    virtual void LibIngredient_MinigameStart();
    virtual void LibIngredient_MinigameStop();
    virtual void LibIngredient_MinigameEnter();
    virtual void LibIngredient_MinigameExit();
    virtual object LibIngredient_GetSnapObj();
    virtual void LibIngredient_Hit();
    virtual long LibIngredient_IsCamSnapNeeded();
    virtual long LibIngredient_IsCamLockNeeded();
    virtual long LibIngredient_IsSlashNeeded();
    virtual long LibIngredient_IsShootNeeded();
    virtual long LibIngredient_IsLiftNeeded();
    virtual long LibIngredient_GetWMPAnimType();
    virtual long LibIngredient_IsNewSnapNeeded();
    virtual long LibIngredient_IsSnapOnExitNeeded();
    virtual vector LibIngredient_GetSnapPos();
    virtual vector LibIngredient_GetSnapSight();
    virtual void LibIngredient_DisplayHint(long, long);
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
};

class RS2_LoadingDoor : public RS2_LoadingDoor_libs {
public:
    RS2_LoadingDoor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_LoadingDoor();
    virtual long _LoadingDoor_Loop();
    virtual long _LoadingDoor_Init_Child();
};

// Cast_* overrides: each returns this converted to the interface (virtual base)
Quest_LIB* RS2_LoadingDoor::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_LoadingDoor::Cast_Ingredient_LIB() { return this; }
Message_LIB* RS2_LoadingDoor::Cast_Message_LIB() { return this; }
CheckPoint_LIB* RS2_LoadingDoor::Cast_CheckPoint_LIB() { return this; }
Damage_LIB* RS2_LoadingDoor::Cast_Damage_LIB() { return this; }
