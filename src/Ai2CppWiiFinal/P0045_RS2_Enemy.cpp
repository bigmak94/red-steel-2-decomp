#include "ai2cpp/interfaces.h"

#define E_L(p, o) (*(long*)((char*)(p) + (o)))
#define E_F(p, o) (*(float*)((char*)(p) + (o)))
#define E_P(p, o) (*(void**)((char*)(p) + (o)))

struct MDF;
struct SKL;
struct ACT;
struct DYN;
struct GRIP;
struct S_DamageContext;
struct S_FightEvent;
struct SCR_tt_Trigger_;

extern void* lbl_1_bss_1C4;
extern void* lbl_1_bss_1D8;
extern unsigned long lbl_1_bss_1C0[];

void* SCR_go_GetUniverseInit();
long SCR_MainActorGet_C(long);
float ACT_ActionDurationGet_C(ACT* a, long b, long c);
float ACT_ItemCurTimeRatioGet_C(ACT* a);
float ACT_ItemCurTimeGet_C(ACT* a);
float ACT_ItemCurDurationGet_C(ACT* a);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* out);
float MTH_FloatCos_C(float f);
float MTH_FloatBlend_C(float a, float b, float t);
void MTH_VecBlendRotate_C(vector* out, vector* a, float t, vector* b);
void MTH_VecLocalToGlobal_C(OBJ* o, vector* in, vector* out);
void ACT_MBMoveGet_C(void* a, vector* out);
void ACT_MBRotGet_C(void* a, vector* out);
void OBJ_SightGet_C(OBJ* o, vector* out);
void OBJ_SightSet_C(OBJ* o, vector* a, vector* b);
void OBJ_PosSetCut_C(OBJ* o, vector* p);
void OBJ_PosSetDyn_C(OBJ* o, vector* p);
long MDF_IsApply_C(MDF* m);
void MDF_ControlApplySet_C(MDF* m, long v);
long SCR_IsModel_C(SCR* scr, unsigned long m);
void OBJ_PosGet_C(OBJ* o, vector* out);
void MTH_VecNormalize_C(vector* in, vector* out);
float MTH_VecSqrDistance_C(vector* a, vector* b);
float MTH_VecSqrDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_PosSetCut_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_PosSetDyn_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MTH_VecLocalToGlobal_C(OBJ* o, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
void MTH_VecBlendRotate_C(MTH_tt_Vector3* out, MTH_tt_Vector3* a, float t, MTH_tt_Vector3* b);
void ACT_MBMoveGet_C(ACT* a, MTH_tt_Vector3* out);
void ACT_MBRotGet_C(ACT* a, MTH_tt_Vector3* out);
long DYN_HasWallReport_C(void* d);
long DYN_WallReportNumberGet_C(void* d);
long DYN_ReportGetI_C(void* d, long a, long b, long c);
long MDF_OwnerGet_C(MDF* m);
float ACT_ItemCurTimeRatioGet_C(void* a);
extern char lbl_1_bss_228[];
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long l);
long SCR_b_CheckMetaWait();
long SCR_b_CheckMetaDuring();
void SCR_InitMetaWait(float f);
long SCR_TrackTestTransition_C(long t);
float TIME_Get_C();
float TIME_GetDT_C();
long SCR_ObjMe_C();
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
float OBJ_Dist_C(OBJ* a, OBJ* b);
SKL* SKL_ObjGetByChannel_C(SKL* s, long ch);
float MTH_FloatRand_C(float a, float b);
long MTH_FloatNullEpsilon_C(float f);
void ACT_ForceBlend_C(ACT* a, long v);
void ACT_CurPlaySpeedSet_C(ACT* a, float v);
unsigned long SCR_TrackGet_C(long t);

class RS2_Breakable_libs {
public:
    void Breakable_DestroyWithLift();
};
class RS2_Pawn_Player_libs {
public:
    float PawnPlr_GetCurActionTimeRatio();
    void PawnPlr_FKDesynchro();
    float PawnPlr_GetFKFactor(long k);
    long PawnPlr_IsHiddenMoveActivated(long id);
    long PawnPlr_IsTargetAccessible();
};
class RS2_Hud_libs {
public:
    void Hud_Tutorial_Spoiler_UnregisterNPC(object o);
    void Hud_UpdateEnemyLifeDisplay(float f, long l);
};
class RS2_EnemyManager_libs {
public:
    void EnemyManager_RemoveFromAttackPosition(object o);
    void EnemyManager_NotifyReflexAttackLaunched(long a);
    void EnemyManager_NotifyGuardBreakerLaunched(long a);
    void EnemyManager_NotifyRushLongLaunched(object o);
    long EnemyManager_AllowEnemyAndLaunchReflexAttack(object o);
    long EnemyManager_IsTargetToParry(object o);
    void EnemyManager_OS_NotifyAction(object o, long a);
};
class RS2_PlayerController_libs {
public:
    float PC_GetSynchroCursor();
    MDF* PC_GetPawnMdf();
    long PC_GetSlashAbility();
    long PC_GetCurrentHiddenMoveOffset();
};
class RS2_EnemyPositioningManager_libs {
public:
    vector EPM_GetSlotPos(long idx);
    void EPM_ReleaseSlot(long idx);
    long EPM_GetSlotType(long idx);
};
class FightSpawnPoint_libs {
public:
    long FightSpawnPoint_GetEcoEntryType();
    long FightSpawnPoint_IsEcoEntryRun();
    float FightSpawnPoint_GetEcoEntryTime();
    long FightSpawnPoint_GetEntryType();
    long FightSpawnPoint_GetEntryEndType();
    float FightSpawnPoint_GetEntryTime();
};

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    // members: (unknown) - own fields go here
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
    virtual void Actor_GetPosition();
    virtual void Actor_GetSpecialMoveStartPos();
    virtual void Actor_GetLookAtPos();
    virtual void Actor_GetPointingZoneCenter();
    virtual void Actor_GetTargettingFeedbackCenter();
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
    virtual void Actor_GetImpactAreaObject(long);
    virtual void Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    // members: (unknown) - own fields go here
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
    // members: (unknown) - own fields go here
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
    // members: (unknown) - own fields go here
    RS2_Actor_Enhanced(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor_Enhanced();
};

class RS2_Pawn_libs : public RS2_Actor_Enhanced {
public:
    // members: (unknown) - own fields go here
    RS2_Pawn_libs(SCR* scr);
    virtual ~RS2_Pawn_libs();
    virtual void Actor_GetLookAtPos();
    virtual void Actor_GetPointingZoneCenter();
    virtual void Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual float Actor_GetTimeOfDeath();
    virtual float Actor_GetDeathLatency();
    virtual long Actor_GetNumImpactAreas();
    virtual void Actor_GetImpactAreaObject(long);
    virtual void Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual void Pawn_PlayAnim(long, long, float);
    virtual void Pawn_SetCurAnimRatio(float);
    virtual void Pawn_SetCurAnimFrame(long);
    virtual void Pawn_ProcessEnemyMeleeAttackStart(object);
    virtual void Pawn_ProcessEnemyMeleeAttackImpact(object);
    virtual void Pawn_ProcessEnemyShootStart(object);
    virtual void Pawn_ProcessMyMeleeAttackParried(object);
    virtual float Pawn_GetSnapDistance();
    virtual void Pawn_GetLookAtPos();
    virtual void Pawn_GetTargettingFeedbackCenter();
    virtual long Pawn_IsPlayerDetected();
    virtual void Pawn_NotifyPlayerPowerSlash(long, long);
    virtual void Pawn_ResetPlayerSlashSpam();
    virtual void Pawn_ActivateCollisionCylinder(long);
    virtual void Pawn_AddImpactArea(long, long, long, vector, vector, vector);
    virtual void Pawn_ActivateImpactAreas(long);
    virtual void Pawn_GetLastSlashImpactArea();
    virtual void Pawn_GetHeadImpactAreaObject();
    long Pawn_IsAnimFinished();
    void Pawn_Component_PlaySound(long a, long b, object o);
};

class RS2_Pawn : public RS2_Pawn_libs {
public:
    // members: (unknown) - own fields go here
    RS2_Pawn(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Pawn();
};

class RS2_Enemy_libs : public RS2_Pawn {
public:
    char padEnemyLibs[0xB4 - 0xC];   // own fields of RS2_Enemy_libs (0xC..0xB4), unknown
    // members: (unknown) - own fields go here
    RS2_Enemy_libs(SCR* scr);
    virtual ~RS2_Enemy_libs();
    virtual long Actor_IsDead();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Pawn_ProcessEnemyMeleeAttackStart(object);
    virtual void Pawn_ProcessEnemyMeleeAttackImpact(object);
    virtual void Pawn_ProcessEnemyShootStart(object);
    virtual void Pawn_ProcessMyMeleeAttackParried(object);
    virtual float Pawn_GetSnapDistance();
    virtual void Pawn_GetLookAtPos();
    virtual void Pawn_GetTargettingFeedbackCenter();
    virtual long Pawn_IsPlayerDetected();
    virtual void Pawn_NotifyPlayerPowerSlash(long, long);
    virtual void Pawn_ResetPlayerSlashSpam();
    virtual void Pawn_GetHeadImpactAreaObject();
    virtual void Enemy_AddInTargettingManager();
    virtual void Enemy_Activate(long);
    virtual long Enemy_IsDead();
    virtual void Enemy_InitializeGrenade();
    virtual void Enemy_SetGrenadeState(long);
    virtual void Enemy_AttachWeapons();
    virtual void Enemy_DetachWeapons();
    virtual void Enemy_InitiliazeAttackDescriptor();
    virtual void Enemy_InitiliazeComboDescriptor();
    virtual void Enemy_InitiliazeSettings();
    virtual void Enemy_InitializeArmour();
    virtual void Enemy_InitializeDrone();
    virtual void Enemy_FinishKill_Initialize();
    virtual void Enemy_ProcessDataSet_DifficultyLevel();
    virtual void Enemy_Initialize();
    virtual void Enemy_Reset();
    virtual void Enemy_InitializeAllDataSet(long);
    virtual void Enemy_Display(long);
    virtual void Enemy_DisplayHp();
    virtual void Enemy_InflictGunDamageOnMyTarget(MDF*, vector, vector);
    virtual long Enemy_ShouldAddSlowMotionOnAttackMiss(float);
    virtual void Enemy_InflictSlashDamageOnMyTarget();
    virtual void Enemy_InflictDamageOnMyTarget();
    virtual void Enemy_ActiveGridTag_Pos(vector, long, long);
    virtual void Enemy_SetTurret(long);
    virtual void Enemy_SetTurretBehaviourDist(float);
    virtual long Enemy_GetAnimDeathFromType(long);
    virtual long Enemy_GetAnimImpactFromType(long);
    virtual long Enemy_GetAnimImpactExitFromType(long);
    virtual long Enemy_GetAnimGrabSuccess();
    virtual long Enemy_GetAnimMixImpact();
    virtual long Enemy_GetAnimLift();
    virtual long Enemy_GetAnimLiftFall();
    virtual long Enemy_GetAnimLiftImpactGround();
    virtual long Enemy_GetAnimProjectOnGround();
    virtual long Enemy_IsAnimStanceJumping();
    virtual long Enemy_IsAnimStanceLyingDown();
    virtual long Enemy_GetAnim_UnderImpactEffect();
    virtual long Enemy_GetAnim_RecoverImpactEffect();
    virtual long Enemy_GetAnimLyingOnGroundDeathWaiting();
    virtual long Enemy_GetAnimEntryDefault();
    virtual long Enemy_GetAnimEntry(long);
    virtual long Enemy_HasOneAnimEntry();
    virtual long Enemy_GetAnimFall();
    virtual void Enemy_PlayAnimImpactShotOnGround();
    virtual long Enemy_GetAnimMixShoot();
    virtual long Enemy_GetAnimProtect();
    virtual long Enemy_GetAnimProtectBroken();
    virtual long Enemy_GetAnimBuffed();
    virtual void Enemy_PlayAnimExitCombat();
    virtual void Enemy_PlayAnimTransition();
    virtual void Enemy_PlayAnimExitCombatWalkBack();
    virtual void Enemy_PlayAnimAttack();
    virtual void Enemy_PlayAnimAttackShoot();
    virtual void Enemy_PlayAnimGunReload();
    virtual void Enemy_PlayAnimGunAim();
    virtual void Enemy_PlayAnimAttackSlash();
    virtual void Enemy_PlayAnimCounterAttack();
    virtual void Enemy_PlayAnimKick();
    virtual void Enemy_PlayAnimDazed();
    virtual void Enemy_PlayAnimFinishKillProject();
    virtual void Enemy_PlayAnimWaitStunned();
    virtual void Enemy_PlayAnimWaitFinishKill();
    virtual long Enemy_GetAnimWait();
    virtual void Enemy_PlayAnimWait();
    virtual void Enemy_PlayAnimWaitTransToNoGuard();
    virtual void Enemy_PlayAnimWaitFidget();
    virtual void Enemy_PlayAnimAggroWait();
    virtual void Enemy_PlayAnimDeath();
    virtual long Enemy_GetAnimDodge(long);
    virtual void Enemy_PlayAnimDodge();
    virtual void Enemy_PlayAnimFall();
    virtual long Enemy_GetAnimContextualFall(long);
    virtual void Enemy_PlayAnimRoarOnLowHp();
    virtual void Enemy_PlayAnimImpactChest_Katana();
    virtual void Enemy_PlayAnimImpactStabed();
    virtual void Enemy_PlayAnimImpactChest_Procedural();
    virtual void Enemy_PlayAnimImpactChest();
    virtual void Enemy_PlayAnimImpactHead();
    virtual void Enemy_PlayAnimImpactLegs();
    virtual void Enemy_PlayAnimImpact();
    virtual long Enemy_PlayAnimImpactExit();
    virtual void Enemy_PlayAnimGetAttackTicket();
    virtual void Enemy_PlayAnimJumpBackFast();
    virtual void Enemy_PlayAnimPreAttack();
    virtual void Enemy_PlayAnimPostAttack();
    virtual void Enemy_PlayAnimProtect();
    virtual void Enemy_PlayAnimProtectBroken();
    virtual void Enemy_PlayAnimShiftSide();
    virtual void Enemy_PlayAnimTaunt();
    virtual void Enemy_PlayAnimIdle();
    virtual void Enemy_PlayAnimIdleMock();
    virtual void Enemy_PlayAnimTalk();
    virtual void Enemy_PlayAnimDestroyTruck();
    virtual void Enemy_PlayAnimSitOnCase();
    virtual void Enemy_PlayAnimSitOnChair();
    virtual void Enemy_PlayAnimSitOnGround();
    virtual void Enemy_PlayAnimGuard();
    virtual void Enemy_PlayAnimGiveInstructions();
    virtual void Enemy_PlayAnimGuardWall(long);
    virtual void Enemy_PlayAnimRepair(long);
    virtual void Enemy_PlayAnimSharpenKatana();
    virtual void Enemy_PlayAnimHeavyDestroy();
    virtual void Enemy_PlayAnimHeavyThrone();
    virtual void Enemy_PlayAnimTraining(long);
    virtual void Enemy_PlayAnimWaitBeforeHelp();
    virtual void Enemy_PlayAnimHelp();
    virtual void Enemy_PlayAnimNIHvsENH();
    virtual void Enemy_PlayAnimENHvsNIH();
    virtual void Enemy_PlayAnimTryToBreakDoor();
    virtual void Enemy_PlayAnimEntry();
    virtual void Enemy_PlayAnimTurnStepL();
    virtual void Enemy_PlayAnimTurnStepR();
    virtual void Enemy_PlayAnimTurn180();
    virtual void Enemy_PlayAnimTurn90R();
    virtual void Enemy_PlayAnimTurn90L();
    virtual void Enemy_PlayAnimFightingBark();
    virtual void Enemy_PlayAnimLiftDeathFall();
    virtual long Enemy_GetAnimMove();
    virtual float Enemy_GetAnimMoveSpeed();
    virtual void Enemy_PlayAnimMove();
    virtual void Enemy_PlayAnimWait_MoveRight();
    virtual void Enemy_PlayAnimWait_MoveLeft();
    virtual void Enemy_PlayAnimMoveBackFast();
    virtual void Enemy_PlayAnimMoveBackFastOut();
    virtual void Enemy_PlayAnimMoveBack_Parrying();
    virtual void Enemy_PlayAnimStrongRun();
    virtual void Enemy_PlayAnimShooTAndRun();
    virtual void Enemy_PlayAnimCoverKneel();
    virtual void Enemy_PlayAnimCoverKneelShoot();
    virtual long Enemy_GetParryComponentFromAnim();
    virtual void Enemy_OrderMove(long);
    virtual void Enemy_UpdateFallDynamic(long, long, long, long, long, long);
    virtual long Enemy_IsAlwaysLookingAtTarget();
    virtual long Enemy_IsSmoothing_LookAt();
    virtual long Enemy_IsSmoothing_HeadLookAt();
    virtual long Enemy_IsSmoothing_TorsoLookAt();
    virtual long Enemy_CanUpdateHeadLookAt();
    virtual float Enemy_ComputeTorsoLookAtLimit(float);
    virtual void Enemy_UpdateHeadLookAt();
    virtual void Enemy_SetGunLookAt(long);
    virtual void Enemy_UpdateGunLookAt();
    virtual void Enemy_MoveToPosition(vector);
    virtual void Enemy_ChangeStateSettings(long, long);
    virtual void Enemy_OnExitState_Impact();
    virtual void Enemy_OnExitState_Attack();
    virtual void Enemy_GotoState_Attack();
    virtual void Enemy_GotoState_Buff();
    virtual void Enemy_GotoState_RestoreArmour();
    virtual void Enemy_GotoState_Buffed();
    virtual void Enemy_GotoState_ComboProject();
    virtual void Enemy_GotoState_FinishKillSynchro();
    virtual void Enemy_GotoState_Grab();
    virtual void Enemy_GotoState_Death();
    virtual void Enemy_GotoState_DeathLift();
    virtual void Enemy_GotoState_DeathFall();
    virtual void Enemy_GotoState_Dodge();
    virtual void Enemy_GotoState_DodgeDash();
    virtual void Enemy_GotoState_DodgeEnemy();
    virtual void Enemy_GotoState_DodgeSlash();
    virtual void Enemy_GotoState_DodgeBullet();
    virtual void Enemy_GotoState_Enter();
    virtual void Enemy_GotoState_GetUp();
    virtual void Enemy_GotoState_Falling();
    virtual void Enemy_GotoState_Idle();
    virtual void Enemy_GotoState_Impact();
    virtual void Enemy_GotoState_ImpactLift();
    virtual void Enemy_GotoState_ImpactShockWave();
    virtual void Enemy_GotoState_ImpactEarthquake();
    virtual void Enemy_GotoState_Inactive();
    virtual void Enemy_GotoState_InitDrones();
    virtual void Enemy_GotoState_LastStanding();
    virtual void Enemy_GotoState_Lift();
    virtual void Enemy_GotoState_LyingOnGround();
    virtual void Enemy_GotoState_Move();
    virtual void Enemy_GotoState_MoveBackFast();
    virtual void Enemy_GotoState_ProjectOnGround();
    virtual void Enemy_GotoState_Bumped();
    virtual void Enemy_GotoState_ImpactShotOnGround();
    virtual void Enemy_GotoState_Protect();
    virtual void Enemy_GotoState_ProtectBroken();
    virtual void Enemy_GotoState_Wait();
    virtual void Enemy_GotoState_Defense();
    virtual void Enemy_GotoState_Vanish();
    virtual void Enemy_GotoState_ShootAndRun();
    virtual void Enemy_GotoState_Cover();
    virtual void Enemy_GetClosestShootPointFromPlayer();
    virtual void Enemy_GetClosestCoverPosition();
    virtual long Enemy_CanGoStraigth(float);
    virtual long Enemy_CanGoStraigthToPlayer();
    virtual void Enemy_StartAction_Move();
    virtual void Enemy_GoalUpdate();
    virtual void Enemy_SetTargetInfo();
    virtual void Enemy_SetToMoveInfo();
    virtual void Enemy_SetMainInfo();
    virtual void Enemy_SetRotationToTarget();
    virtual void Enemy_SetRotationForProtect();
    virtual void Enemy_SetRotationForAttack();
    virtual void Enemy_SetRotationForStrongGuardBreaker();
    virtual void Enemy_SetRotationForImpact();
    virtual void Enemy_SetRotationForImpactFront();
    virtual void Enemy_SetRotationForImpactBack();
    virtual void Enemy_SetRotationForImpactLeft();
    virtual void Enemy_SetRotationForImpactRight();
    virtual void Enemy_SetNavigationState();
    virtual void Enemy_SetMoveSight(vector);
    virtual void Enemy_InformEnemyManagerToStartFighting(long);
    virtual void Enemy_InformEnemyManagerToCloseArena();
    virtual void Enemy_InformFightingInProgress();
    virtual long Enemy_ShouldMoveInWait();
    virtual long Enemy_ShouldMoveInAttack();
    virtual long Enemy_ShouldRun(float);
    virtual long Enemy_ShouldTakeCover();
    virtual long Enemy_GetDodgeSlashType(long, long);
    virtual void Enemy_ChooseDodgeDir(long, long, long);
    virtual long Enemy_IsStateAllowProject();
    virtual long Enemy_IsStateAllowParry();
    virtual long Enemy_IsStateAllowReflexParry();
    virtual long Enemy_IsStateAllowDodge();
    virtual long Enemy_IsDodgeAvailable();
    virtual long Enemy_IsParryAvailable();
    virtual long Enemy_CanParryHiddenMove();
    virtual long Enemy_CanDodge();
    virtual long Enemy_CanParryBullet();
    virtual long Enemy_CanParrySlash();
    virtual long Enemy_CanDodgeBullet();
    virtual long Enemy_ShouldDodgeBulletOnTakeDamage();
    virtual long Enemy_ShouldDodgeCrosshair();
    virtual long Enemy_ShouldDodgeBullet();
    virtual long Enemy_ProcessDodgeOnSlashNotified();
    virtual long Enemy_ProcessProtectOnSlashNotified();
    virtual long Enemy_ShouldPlayGetAttackTicketAnim();
    virtual long Enemy_ShouldPlayRoarAnim();
    virtual long Enemy_ShouldShift();
    virtual long Enemy_ShouldTaunt();
    virtual long Enemy_ShouldReload();
    virtual void Enemy_Reload();
    virtual long Enemy_ShouldGoInDefenseAfterProtect();
    virtual void Enemy_Dodge();
    virtual long Enemy_DetectTargetToTurn();
    virtual void Enemy_WeaponDrawOut();
    virtual void Enemy_WeaponDrawIn();
    virtual void Enemy_ProcessAnimSignal();
    virtual long Enemy_AnimMixType_IsAvailable(long);
    virtual void Enemy_UpdateBurstState();
    virtual void Enemy_ProcessPlayerBehaviour();
    virtual long Enemy_IsTutoSpoilerAllowed();
    virtual void Enemy_ProcessTick();
    virtual long Actor_NotifyFightEvent(S_FightEvent);
    virtual long Enemy_NotifyFightEventUsingOSAction(object, long);
    virtual void Enemy_NotifyOffscreenRelockSuccess();
    virtual void Enemy_NotifyPlayerPowerAction(long);
    virtual void Enemy_NotifyNearCliff();
    virtual long Enemy_IsOutOfShootPointRange(vector);
    virtual void Enemy_PlayVideo(SCR_tt_Trigger_);
    virtual long Enemy_IsVideoStartFadeFinished();
    virtual void Enemy_DeathVanishBegin();
    virtual long Enemy_DeathVanishUpdate();
    virtual void Enemy_DeathVanishEnd();
    virtual long Enemy_HasShield();
    virtual long Enemy_UseShield();
    virtual long Enemy_CanProtect();
    virtual long Enemy_IsAttacking();
    virtual long Enemy_IsSlashing();
    virtual long Enemy_IsInShiftMove();
    virtual long Enemy_IsTaunting();
    virtual long Enemy_IsBuffed();
    virtual long Enemy_CanPlayBuff();
    virtual long Enemy_IsIdle();
    virtual long Enemy_IsInCyclingCollision();
    virtual long Enemy_IsMyTargetCantTouchMe();
    virtual long Enemy_IsFlyableDash();
    virtual long Enemy_IsInCriticalState();
    virtual long Enemy_IsInFKFromLift();
    virtual long Enemy_IsInFKRangeForCurrentStance();
    virtual long Enemy_IsFinishKillable();
    virtual float Enemy_GetOpeningGaugeValue();
    virtual float Enemy_GetWaitDurationAfterImpact();
    virtual void Enemy_InitDefenseWaitDurationStart();
    virtual void Enemy_SetBuffed(long, float);
    virtual float Enemy_GetAttackGauge();
    virtual void Enemy_SetAttackGauge(float);
    virtual long Enemy_IsValidForReflexAttack();
    virtual long Enemy_IsValidForAttack();
    virtual long Enemy_IsEnemyInFrontOfMePreventMeToShoot();
    virtual void Enemy_ChooseAttackPosition();
    virtual void Enemy_ChooseStrongGuardBreaker();
    virtual void Enemy_ChooseAttack();
    virtual void Enemy_ActionCombo_UpdateBuildUp();
    virtual long Enemy_ActionCombo_UpdateStrike();
    virtual long Enemy_ActionCombo_IsCurrentAttackDodgeable();
    virtual long Enemy_ShouldPlayPreAttackAnim();
    virtual long Enemy_ShouldMoveBackFastAfterAttack();
    virtual void Enemy_SetReflexAttack(long);
    virtual long Enemy_ShouldAttackAgain();
    virtual long Enemy_ShouldRotateWhenAttackAgain();
    virtual long Enemy_ShouldAttackAfterProtect();
    virtual long Enemy_ShouldAttackAfterDodgeBullet();
    virtual long Enemy_ShouldAttackAfterDodgeSlash();
    virtual long Enemy_CanCounterAttack();
    virtual void Enemy_OrderAttack();
    virtual void Enemy_OrderReflexAttack();
    virtual void Enemy_CancelAttack();
    virtual void Enemy_OrderDelayAttack();
    virtual long Enemy_NeedToAttackNow();
    virtual long Enemy_CanStartAttack(float);
    virtual long Enemy_CanStartAttackSection(long);
    virtual long Enemy_ShouldShootWhileMoving();
    virtual long Enemy_ShouldStartBurst();
    virtual void Enemy_StartBurst();
    virtual long Enemy_UpdateBurst();
    virtual long Enemy_CanLaunchGrenade();
    virtual long Enemy_ShouldLaunchGrenade();
    virtual void Enemy_WeaponGrenadeShoot();
    virtual void Enemy_WeaponGunShoot();
    virtual void Enemy_UpdateShootSequence();
    virtual void Enemy_UpdateShootWhileMoving();
    virtual void Enemy_InitRafale();
    virtual long Enemy_IsRafaleDone();
    virtual void Enemy_EndRafale();
    virtual void Enemy_UpdateRafale();
    virtual long Enemy_GetCurrentAttackBark();
    virtual void Enemy_StartSlash();
    virtual void Enemy_EndSlash();
    virtual void Enemy_ChooseSlash();
    virtual long Enemy_ShouldMakePauseBeforeSlash();
    virtual void Enemy_InitPauseBeforeSlash();
    virtual long Enemy_ShouldContinuePauseBeforeSlash();
    virtual long Enemy_ShouldWaitForSpammingReason();
    virtual long Enemy_ShouldMoveBackBeforeNextSlash();
    virtual long Enemy_ShouldWaitBeforeNextSlash();
    virtual long Enemy_ShouldTauntBeforeNextSlash();
    virtual long Enemy_ShouldContinueToMove();
    virtual void Enemy_UpdateMoveDuringSlash(float);
    virtual void Enemy_UpdateMoveDuringBuildUp();
    virtual void Enemy_UpdateMoveDuringAttack();
    virtual void Enemy_UpdateMoveDuringStrongGuardBreaker();
    virtual long Enemy_ProcessComboChange();
    virtual long Enemy_ProcessCombo_StartElement(long);
    virtual long Enemy_ProcessCombo_EndElement();
    virtual void Enemy_ProcessCombo_StartSection(long);
    virtual long Enemy_CanIgnoreSuperBlock();
    virtual long Enemy_IsLastImpactCloseShootGun();
    virtual long Enemy_IsLastDamageInForceImpactReactionWhileTurning();
    virtual long Enemy_IsLastDamageInForceImpactReaction();
    virtual long Enemy_ShouldImpactMixAnimOnly();
    virtual long Enemy_ShouldBeLifted();
    virtual void Enemy_NotifyDodge(long);
    virtual void Enemy_NotifyInVolumeHole(object);
    virtual void Enemy_Kill(long);
    virtual long Enemy_IsParryMeleeSucceed();
    virtual void Enemy_IsReflexParryMeleeSucceed(long, float, float, float, long);
    virtual void Enemy_IsParryGunSucceed();
    virtual long Enemy_IsParryDirInTheGoodDirectionOfImpact(long, long);
    virtual void Enemy_ProcessArmourProtectFailed(long);
    virtual void Enemy_ProcessArmourProtectSucceeded();
    virtual long Enemy_CanArmourPartBeDestroyed(long);
    virtual long Enemy_ShouldCounterAfterProtect();
    virtual long Enemy_ProcessProtectOnTakeDamage(long);
    virtual float Enemy_GetImpactEffectDuration();
    virtual long Enemy_CanBeProjectedToStanceLying();
    virtual long Enemy_CanBeProjectedToStanceKneeling();
    virtual long Enemy_CanBeProjectedToStanceStanding();
    virtual void Enemy_ProcessImpactEffect(long);
    virtual void Enemy_ProcessImpactReaction();
    virtual void Enemy_ProcessHiddenMoveReaction();
    virtual float Enemy_GetImpactMixFactor();
    virtual void Enemy_ProcessImpactMix();
    virtual long Enemy_IgnoreTakeDamage();
    virtual void Enemy_ProcessImpactLocation();
    virtual long Enemy_ProcessFriendlyFireReaction();
    virtual void Enemy_ProcessChainCount();
    virtual long Enemy_ProcessDamageComboResult();
    virtual void Enemy_Sfx_Reset();
    virtual long Enemy_Sfx_GetImpactGameMat();
    virtual float Enemy_Sfx_GetImpactSfxScale();
    virtual void Enemy_Sfx_Hit(long&);
    virtual void Enemy_Sfx_AttackBuildUp(long);
    virtual void Enemy_Sfx_AttackJump(long);
    virtual void Enemy_Sfx_StrongGuardBreakerBuildUp(long);
    virtual void Enemy_Sfx_Landing(float);
    virtual void Enemy_Sfx_FootStep(long);
    virtual void Enemy_Sfx_InitializeWeaponTrail(object, object, vector, vector);
    virtual void Enemy_Sfx_AttackHitGround(float);
    virtual void Enemy_Sfx_AttackSlideGround(long, float);
    virtual void Enemy_GetDeflectPosition();
    virtual void Enemy_Sfx_Deflect();
    virtual void Enemy_Sfx_SetBuffState(long, float);
    virtual void Enemy_Sfx_Buffed();
    virtual void Enemy_Sfx_BuffedStop();
    virtual void Enemy_UpdateAnimWait();
    // non-virtual helpers
    void Enemy_CheckActionMove();
    void Enemy_ResetAttack();
    void Enemy_ErrorString(char* s);
    void Enemy_PlayAnimForced(long a, float f);
    void Enemy_PlayAnim(long a, float f);
    void Enemy_ProcessImpactWithNPCProjetedOnGround(object o, long a);
    void Enemy_StartAnimWait();
    void Enemy_StopCurrentAction();
    long Enemy_IsAnimFinished();
    void Enemy_SetSlotDestinationIndex(long);
    void Enemy_UpdateBankingWithLeanDirX();
    void Enemy_UpdateAttackSlowMotion();
    void Enemy_UpdateLookAt();
    void Enemy_UpdateTurretLock();
    void Enemy_Scale(float f);
    long Enemy_UpdateRotationToTarget();
    long Enemy_IsMyTargetInFrontOfMe();
    long Enemy_IsAttackAngleDirect();
    void Enemy_PlaySound(long a);
    long Enemy_IsCurrentActionFinished();
    void Enemy_RemoveFromTargettingManager();
    void Enemy_PlayFinishKill(long a);
    void Enemy_PlayAnimTimed(long a, float f, float g);
    void Enemy_Sfx_MovingAttackSmoke_SetActivity(long a);
    void Enemy_Sfx_AttackSlash_SetActivity(long a, float f);
    long Enemy_IsAttackForbiden();
    void Enemy_FinishStartAttack();
    void Enemy_StartShoot();
    void Enemy_SuggestPlayerToParry();
    long Enemy_IsMyTargetSeeMeVeryFront();
    float Enemy_GetAnimDuration(long a);
    object Enemy_GetMyAttackingWeapon();
};


class RS2_Enemy : public RS2_Enemy_libs {
public:
    void* m_vars;        // 0xB4
    void* m_initVars;    // 0xB8
    void* m_staticVars;  // 0xBC
    RS2_Enemy(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Enemy();
    long _Enemy_Action_MoveBackAndTaunt();
    long _Enemy_Action_RosaceMove();
    long _Enemy_State_ImpactShotOnGround();
    long _Enemy_Action_Dodge();
    long _Enemy_State_CounterAttack();
    long _Enemy_State_FinishKill_Synchro();
    long _Enemy_State_Combo_Project();
    long _Enemy_State_Defense();
    long _Enemy_Action_Combo();
    long _Enemy_PostTick();
    long _Enemy_State_DodgeSlash();
    long _Enemy_State_Bumped();
};

#define CB_V ((char*)m_vars)
#define CB_I ((char*)m_initVars)
#define CB_VL(o) (*(long*)(CB_V + (o)))
#define CB_VF(o) (*(float*)(CB_V + (o)))
#define CB_IL(o) (*(long*)(CB_I + (o)))
#define CB_IF(o) (*(float*)(CB_I + (o)))
#define CB_IDX (CB_VL(0x870) * 0x210 + CB_VL(0x878) * 0x2c)
#define CB_CL(o) (*(long*)(CB_I + CB_IDX + (o)))
#define CB_CF(o) (*(float*)(CB_I + CB_IDX + (o)))
#define CB_OBJ (*(OBJ**)(*(char**)this + 4))
#define CB_ACT ((ACT*)*(void**)(CB_V + 0x18))
#define CB_EMGR (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c))))


// NONMATCHING: 96.8% float register/scheduling differences
long RS2_Enemy::_Enemy_Action_MoveBackAndTaunt() {
    long n;
    float f31, f30;
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 0x46) goto L_5AC;
    if (lbl == 0x47) goto L_640;
    if (lbl == 0x48) goto L_720;
    if (lbl == 0x49) goto L_7B8;
    if (E_F(m_vars, 0x5c0) > 5.0f) {
        Enemy_PlayAnimMoveBackFast();
        SCR_SetMetaLabel(0x46);
    }
L_5AC:
    n = 0;
    goto L_608;
L_5B4:
    if (n++ == 0) goto L_5FC;
    return 1;
L_5CC:
    if (Enemy_IsAnimFinished() == 0) goto L_5E8;
    SCR_SetMetaLabel(0);
    goto L_608;
L_5E8:
    Enemy_SetRotationToTarget();
L_5FC:
    if (n-- != 0) goto L_5CC;
L_608:
    if (SCR_i_GetMetaLabel() != 0) goto L_5B4;
    if (!(E_F(m_vars, 0x5c0) > 6.0f)) goto L_6EC;
    SCR_InitMetaWait(-0.5f);
    SCR_SetMetaLabel(0x47);
L_640:
    n = 0;
    f30 = 4.0f;
    f31 = 10.0f;
    goto L_6E0;
L_658:
    if (n++ == 0) goto L_6D4;
    return 1;
L_670:
    if (SCR_b_CheckMetaDuring() != 0) goto L_688;
    SCR_SetMetaLabel(0);
    goto L_6E0;
L_688:
    Enemy_StartAnimWait();
    Enemy_SetRotationToTarget();
    if (!(E_F(m_vars, 0x5c0) < f30)) goto L_6C0;
    SCR_SetMetaLabel(0);
    goto L_6E0;
L_6C0:
    if (!(E_F(m_vars, 0x5c0) > f31)) goto L_6D4;
    SCR_SetMetaLabel(0);
    goto L_6E0;
L_6D4:
    if (n-- != 0) goto L_670;
L_6E0:
    if (SCR_i_GetMetaLabel() != 0) goto L_658;
L_6EC:
    if (!(E_F(m_vars, 0x5c0) > 6.0f)) goto L_7A4;
    Enemy_PlayAnimTaunt();
    SCR_SetMetaLabel(0x48);
L_720:
    n = 0;
    f31 = 6.0f;
    goto L_794;
L_730:
    if (n++ == 0) goto L_788;
    return 1;
L_748:
    if (Enemy_IsAnimFinished() == 0 && E_F(m_vars, 0x5c0) > f31) goto L_774;
    SCR_SetMetaLabel(0);
    goto L_794;
L_774:
    Enemy_SetRotationToTarget();
L_788:
    if (n-- != 0) goto L_748;
L_794:
    if (SCR_i_GetMetaLabel() != 0) goto L_730;
    goto L_848;
L_7A4:
    SCR_InitMetaWait(-2.0f);
    SCR_SetMetaLabel(0x49);
L_7B8:
    n = 0;
    f31 = 4.0f;
    goto L_83C;
L_7C8:
    if (n++ == 0) goto L_830;
    return 1;
L_7E0:
    if (SCR_b_CheckMetaDuring() != 0) goto L_7F8;
    SCR_SetMetaLabel(0);
    goto L_83C;
L_7F8:
    Enemy_StartAnimWait();
    Enemy_SetRotationToTarget();
    if (!(E_F(m_vars, 0x5c0) > f31)) goto L_830;
    SCR_SetMetaLabel(0);
    goto L_83C;
L_830:
    if (n-- != 0) goto L_7E0;
L_83C:
    if (SCR_i_GetMetaLabel() != 0) goto L_7C8;
L_848:
    Enemy_StopCurrentAction();
    return 2;
}

long RS2_Enemy::_Enemy_Action_RosaceMove() {
    if (E_F(m_vars, 0x5e0) < E_F(m_vars, 0xa74)) {
        E_L(m_vars, 0xa20) = 0;
        Enemy_StopCurrentAction();
        return 4;
    }
    Enemy_CheckActionMove();
    if (Enemy_CanGoStraigth(3.0f) == 0) {
        E_L(m_vars, 0xa20) = 0;
        return 4;
    }
    *(vector*)((char*)m_vars + 0x1680) = *(vector*)((char*)m_vars + 0x5d4);
    Enemy_MoveToPosition(*(vector*)((char*)m_vars + 0x1680));
    return 2;
}

long RS2_Enemy::_Enemy_State_ImpactShotOnGround() {
    if (SCR_i_GetMetaLabel() != 0x4a) {
        Enemy_PlayAnimImpactShotOnGround();
        SCR_SetMetaLabel(0x4a);
    }
    if (Enemy_IsAnimFinished() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    Enemy_GotoState_LyingOnGround();
    return 2;
}

inline vector NormedVecDodge(vector& a) {
    vector r;
    MTH_VecNormalize_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&r);
    return r;
}

long RS2_Enemy::_Enemy_Action_Dodge() {
    vector p;
    if (E_F(m_vars, 0x5e0) < E_F(m_vars, 0xa74)) {
        E_L(m_vars, 0xa20) = 0;
        *(vector*)((char*)m_vars + 0x5e4) = vector(0.0f, 0.0f, 0.0f);
        Enemy_StopCurrentAction();
        return 4;
    }
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p);
    vector d = *(vector*)((char*)m_vars + 0x5e4) - p;
    d.z = 0.0f;
    *(vector*)((char*)m_vars + 0x16b8) = NormedVecDodge(d);
    E_L(m_vars, 0xa20) = 2;
    Enemy_SetRotationToTarget();
    Enemy_MoveToPosition(*(vector*)((char*)m_vars + 0x5e4));
    return 2;
}

long RS2_Enemy::_Enemy_State_CounterAttack() {
    if (SCR_i_GetMetaLabel() != 0x4b) {
        Enemy_PlayAnimMoveBackFastOut();
        SCR_SetMetaLabel(0x4b);
    }
    long n = 0;
    goto L_98;
L_44:
    if (n++ == 0) goto L_8C;
    return 1;
L_5C:
    if (Enemy_IsAnimFinished() == 0) goto L_78;
    SCR_SetMetaLabel(0);
    goto L_98;
L_78:
    Enemy_SetRotationToTarget();
L_8C:
    if (n-- != 0) goto L_5C;
L_98:
    if (SCR_i_GetMetaLabel() != 0) goto L_44;
    E_L(m_initVars, 0x2e18) = 0;
    {
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_AllowEnemyAndLaunchReflexAttack(me)) {
            E_L(m_vars, 0x8dc) = 1;
            Enemy_StopCurrentAction();
            return 4;
        }
    }
    Enemy_GoalUpdate();
    return 2;
}

// Emits the vector operator+= (__apl__) body that the original file contains.
void FK_VecAddEmit(vector* a, vector* b) { *a += *b; }

// NONMATCHING: 93.5% vector stack layout differences
long RS2_Enemy::_Enemy_State_FinishKill_Synchro() {
    long r28;
    long r27;
    float f31;
    float f30;
    long r31;
    long lbl = SCR_i_GetMetaLabel();
    if (lbl != 0x4c) {
        {
            object me;
            me.m_handle = (void*)SCR_ObjMe_C();
            ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_Tutorial_Spoiler_UnregisterNPC(me);
        }
        Enemy_ResetAttack();
        Enemy_StopCurrentAction();
        Pawn_PlayAnim(0x1e7, 1, 1.0f);
        Enemy_PlayFinishKill(1);
        r27 = 0;
        E_L(m_vars, 0x1f20) = r27;
        Enemy_RemoveFromTargettingManager();
        E_L(m_vars, 0x17c8) = r27;
        E_L(m_vars, 0x17d0) = r27;
        SCR_SetMetaLabel(0x4c);
    }
    r28 = 0;
    f31 = 0.0f;
    r31 = 1;
    goto L_4F050;
L_4ECF8:
    if (r28++ == 0) goto L_4F044;
    return 1;
L_4ED10:
    {
        long st = E_L(m_vars, 0x17c8);
        if (st == 0) {
            E_L(m_vars, 0x17c8) = r31;
            goto L_4F028;
        }
        if (st == 1) goto L_4ED3C;
        if (st == 2) goto L_4EE1C;
        goto L_4F028;
    }
L_4ED3C:
    {
        void* nat = SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70));
        f30 = ((RS2_PlayerController_libs*)nat)->PC_GetSynchroCursor();
        vector a;
        vector b;
        vector c;
        vector d;
        OBJ_PosGet_C(*(OBJ**)((char*)m_vars + 0x179c), (MTH_tt_Vector3*)&a);
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&b);
        a.z = b.z;
        OBJ_SightGet_C(*(OBJ**)((char*)m_vars + 0x179c), (MTH_tt_Vector3*)&c);
        MTH_VecBlendRotate_C((MTH_tt_Vector3*)((char*)m_vars + 0x17a0), (MTH_tt_Vector3*)&c, f30, (MTH_tt_Vector3*)&d);
        Enemy_Scale(MTH_FloatBlend_C(E_F(m_initVars, 0x2d40), E_F(m_initVars, 0x2d44), f30));
        OBJ_PosSetCut_C(m_obj, (MTH_tt_Vector3*)&a);
        vector e(0.0f, 0.0f, 1.0f);
        OBJ_SightSet_C(m_obj, (MTH_tt_Vector3*)&d, (MTH_tt_Vector3*)&e);
        *(vector*)((char*)m_vars + 0x17ac) = a;
        *(vector*)((char*)m_vars + 0x17b8) = a;
    }
    goto L_4F028;
L_4EE1C:
    Enemy_Scale(E_F(m_initVars, 0x2d44));
    E_L(m_initVars, 0x2e18) = r31;
    r27 = (long)OBJ_MDFGet_C(m_obj, 0x15, 0);
    {
        float ratio = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetCurActionTimeRatio();
        if (ratio > E_F(m_vars, 0x17ec + 0x18 * E_L(m_vars, 0x17d4))) {
            if (MDF_IsApply_C((MDF*)r27) == 0) {
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_FKDesynchro();
                MDF_ControlApplySet_C((MDF*)r27, 1);
            }
        }
    }
    if (E_F(m_vars, 0x8) > f31) {
        E_F(m_vars, 0x8) = f31;
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_UpdateEnemyLifeDisplay(0.0f, E_L(m_vars, 0x1c));
    }
    {
        vector v90;
        vector v48;
        vector v84;
        vector v3c;
        vector v30(0.0f, 0.0f, 1.0f);
        vector v24;
        ACT_MBMoveGet_C(*(ACT**)((char*)m_vars + 0x18), (MTH_tt_Vector3*)&v90);
        MTH_VecLocalToGlobal_C(m_obj, (MTH_tt_Vector3*)&v90, (MTH_tt_Vector3*)&v48);
        {
            vector* acc = (vector*)((char*)m_vars + 0x17ac);
            acc->x += v48.x;
            acc->y += v48.y;
            acc->z += v48.z;
        }
        ACT_MBRotGet_C(*(ACT**)((char*)m_vars + 0x18), (MTH_tt_Vector3*)&v84);
        MTH_VecLocalToGlobal_C(m_obj, (MTH_tt_Vector3*)&v84, (MTH_tt_Vector3*)&v3c);
        OBJ_SightSet_C(m_obj, (MTH_tt_Vector3*)&v3c, (MTH_tt_Vector3*)&v30);
        OBJ_PosGet_C(*(OBJ**)((char*)m_vars + 0x179c), (MTH_tt_Vector3*)&v24);
        vector v78 = v24 - *(vector*)((char*)m_vars + 0x17b8);
        v78.z = 0.0f;
        if (MDF_IsApply_C((MDF*)r27) == 0) {
            vector v18 = *(vector*)((char*)m_vars + 0x17ac) + v78;
            OBJ_PosSetCut_C(m_obj, (MTH_tt_Vector3*)&v18);
        } else {
            vector v0c = *(vector*)((char*)m_vars + 0x17ac) + v78;
            OBJ_PosSetDyn_C(m_obj, (MTH_tt_Vector3*)&v0c);
        }
        if (Pawn_IsAnimFinished() != 0) {
            E_L(m_vars, 0x17c4) = r31;
            E_L(m_vars, 0x17d0) = r31;
        }
    }
L_4F028:
    if (E_L(m_vars, 0x17d0) == 0) goto L_4F044;
    SCR_SetMetaLabel(0);
    goto L_4F050;
L_4F044:
    if (r28-- != 0) goto L_4ED10;
L_4F050:
    if (SCR_i_GetMetaLabel() != 0) goto L_4ECF8;
    E_L(m_initVars, 0x2e18) = 0;
    if (E_F(m_vars, 0x8) > 0.0f) {
        E_F(m_vars, 0x8) = 0.0f;
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_UpdateEnemyLifeDisplay(0.0f, E_L(m_vars, 0x1c));
    }
    E_F(m_initVars, 0xcc) = 0.0f;
    E_L(m_initVars, 0xa0) = 1;
    E_L(m_vars, 0x17c4) = 0;
    E_L(m_vars, 0x17c8) = 0;
    E_L(m_vars, 0x17d4) = -1;
    MDF_ControlApplySet_C(OBJ_MDFGet_C(m_obj, 0x15, 0), 0);
    Enemy_Kill(0);
    return 2;
}

long RS2_Enemy::_Enemy_State_Combo_Project() {
    Enemy_GoalUpdate();
    return 2;
}

long RS2_Enemy::_Enemy_State_Defense() {
    long r30;
    float f31;
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 0x4d) goto L_4F2E4;
    if (lbl == 0x4e) goto L_4F308;
    if (lbl == 0x4f) goto L_4F388;
    if (lbl == 0x50) goto L_4F490;
    if (lbl == 0x51) goto L_4F508;
    if (lbl == 0x52) goto L_4F5FC;
    E_L(m_initVars, 0x10000 - 0x5d8c) = 0;
    if (E_L(m_vars, 0x578) != 0) {
        if (Enemy_IsValidForAttack()) {
            Enemy_GotoState_Attack();
        } else {
            Enemy_ResetAttack();
            Enemy_GoalUpdate();
        }
        return 4;
    }
    if (E_L(m_initVars, 0x2f30) == 2) {
        if (Enemy_IsValidForAttack()) {
            Enemy_GotoState_Attack();
        } else {
            Enemy_ResetAttack();
            Enemy_GoalUpdate();
        }
        return 4;
    }
    Enemy_StartAnimWait();
    Enemy_InitDefenseWaitDurationStart();
    SCR_SetMetaLabel(0x4d);
    SCR_InitMetaWait(E_F(m_vars, 0x430));
    return 1;
L_4F2E4:
    if (SCR_b_CheckMetaWait() != 0) goto L_4F2F8;
    return 1;
L_4F2F8:
    SCR_SetMetaLabel(0);
    SCR_SetMetaLabel(0x4e);
L_4F308:
    if (Enemy_UpdateRotationToTarget() == 0) goto L_4F320;
    return 1;
L_4F320:
    SCR_SetMetaLabel(0);
    if (Enemy_ShouldMoveBackBeforeNextSlash() == 0) goto L_4F3F0;
    if (Enemy_IsMyTargetInFrontOfMe() == 0) goto L_4F3F0;
    if (!(E_F(m_vars, 0x5c0) < 4.0f)) goto L_4F3F0;
    Enemy_PlayAnimExitCombat();
    SCR_SetMetaLabel(0x4f);
L_4F388:
    r30 = 0;
    goto L_4F3E4;
L_4F390:
    if (r30++ == 0) goto L_4F3D8;
    return 1;
L_4F3A8:
    if (Enemy_IsAnimFinished() == 0) goto L_4F3C4;
    SCR_SetMetaLabel(0);
    goto L_4F3E4;
L_4F3C4:
    Enemy_SetRotationForAttack();
L_4F3D8:
    if (r30-- != 0) goto L_4F3A8;
L_4F3E4:
    if (SCR_i_GetMetaLabel() != 0) goto L_4F390;
L_4F3F0:
    E_L(m_initVars, 0x10000 - 0x5d8c) = 1;
    {
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_RemoveFromAttackPosition(me);
    }
    if (Enemy_IsAttackAngleDirect() != 0) goto L_4F4D0;
    Enemy_StartAction_Move();
    if (!(10.0f + E_F(m_initVars, 0x2ed4) < TIME_Get_C())) goto L_4F488;
    if (E_F(m_vars, 0x5c0) > 20.0f) {
        Enemy_PlaySound(0x11);
    }
L_4F488:
    SCR_SetMetaLabel(0x50);
L_4F490:
    if (Enemy_IsCurrentActionFinished() != 0) goto L_4F4B8;
    if (E_L(m_vars, 0x16b4) == 0) return 1;
L_4F4B8:
    SCR_SetMetaLabel(0);
    Enemy_StopCurrentAction();
    return 4;
L_4F4D0:
    if (Enemy_ShouldTauntBeforeNextSlash() == 0) goto L_4F588;
    Enemy_PlayAnimTaunt();
    SCR_SetMetaLabel(0x51);
L_4F508:
    r30 = 0;
    goto L_4F564;
L_4F510:
    if (r30++ == 0) goto L_4F558;
    return 1;
L_4F528:
    if (Enemy_IsAnimFinished() == 0) goto L_4F544;
    SCR_SetMetaLabel(0);
    goto L_4F564;
L_4F544:
    Enemy_SetRotationForAttack();
L_4F558:
    if (r30-- != 0) goto L_4F528;
L_4F564:
    if (SCR_i_GetMetaLabel() != 0) goto L_4F510;
    f31 = MTH_FloatRand_C(E_F(m_vars, 0x43c), E_F(m_vars, 0x440));
    goto L_4F59C;
L_4F588:
    f31 = MTH_FloatRand_C(E_F(m_vars, 0x434), E_F(m_vars, 0x438));
L_4F59C:
    if (MTH_FloatNullEpsilon_C(f31) != 0) goto L_4F674;
    if (Enemy_ShouldWaitBeforeNextSlash() == 0) goto L_4F674;
    Enemy_StartAnimWait();
    E_F(m_vars, 0x608) = E_F(m_vars, 0x5c0);
    E_F(m_vars, 0x430) = f31;
    SCR_InitMetaWait(-E_F(m_vars, 0x430));
    SCR_SetMetaLabel(0x52);
L_4F5FC:
    r30 = 0;
    goto L_4F668;
L_4F604:
    if (r30++ == 0) goto L_4F65C;
    return 1;
L_4F61C:
    if (SCR_b_CheckMetaDuring() != 0) goto L_4F634;
    SCR_SetMetaLabel(0);
    goto L_4F668;
L_4F634:
    Enemy_SetRotationForAttack();
    Enemy_UpdateAnimWait();
L_4F65C:
    if (r30-- != 0) goto L_4F61C;
L_4F668:
    if (SCR_i_GetMetaLabel() != 0) goto L_4F604;
L_4F674:
    if (Enemy_IsValidForAttack() == 0) goto L_4F6A8;
    Enemy_GotoState_Attack();
    goto L_END;
L_4F6A8:
    Enemy_GoalUpdate();
L_END:
    return 2;
}

// NONMATCHING: 96.5% register allocation (this in r28 vs r30)
long RS2_Enemy::_Enemy_Action_Combo() {
    long cnt;
    long lbl;
    long hh;
    long snd0;
    object w_obj;
    vector p, d, t, nrm, sight;
    float dot, f29, dur, cur, ratio, q1;
    long q;

    lbl = SCR_i_GetMetaLabel();
    switch (lbl) {
    case 0x53: goto CHK53;
    case 0x54: goto CHK54;
    case 0x55: goto CHK55;
    case 0x56: goto CHK56;
    case 0x57: goto CHK57;
    case 0x58: goto CHK58;
    case 0x59: goto CHK59;
    case 0x5a: goto CHK5A;
    case 0x5b: goto L5B;
    default: break;
    }

    if (SCR_TrackTestTransition_C(1)) {
        CB_VL(0x454) = 0;
        CB_VL(0x96c) = 0;
    }
    if (SCR_TrackTestTransition_C(2)) {
        CB_VL(0x88c) = 0;
    }
    if (!SCR_TrackTestTransition_C(4)) goto EBC;
    if (CB_CL(0x5834) == -1) goto E64;

    CB_IL(0xA27C) = 0;
    CB_VL(0x888) = Enemy_ProcessCombo_StartElement(-1);
    CB_VL(0x88c) = 0;
    CB_VL(0x23c) = CB_IL(0x2f64);
    w_obj = Enemy_GetMyAttackingWeapon();
    CB_VL(0x8a4) = *(long*)&w_obj;
    if (CB_VL(0x8a4) != 0) CB_VL(0x8a8) = (long)OBJ_MDFGet_C((OBJ*)CB_VL(0x8a4), 0, 0);
    if (CB_VL(0x878) == 0) CB_VL(0x8a0) = 1;

    CB_VF(0x1d80) = 0.0f;
    if (CB_IL(0x2ef4) != -1) {
        if (CB_IF(0x2ef8) > 0.0f) CB_VF(0x1d80) = CB_VF(0x1d80) + CB_IF(0x2ef8);
        else CB_VF(0x1d80) = CB_VF(0x1d80) + Enemy_GetAnimDuration(CB_IL(0x2ef4));
    }
    if (CB_IL(0x2f04) != -1) {
        if (CB_IF(0x2f08) > 0.0f) CB_VF(0x1d80) = CB_VF(0x1d80) + CB_IF(0x2f08);
        else CB_VF(0x1d80) = CB_VF(0x1d80) + Enemy_GetAnimDuration(CB_IL(0x2f04));
    }

    CB_VL(0x868) = 0;
    SCR_SetMetaLabel(0x53);
{
long cnt;
cnt = 0;
goto CHK53;
ENT53:
if (cnt++ == 0) goto DEC53;
return 1;
BODY53:
    if (Enemy_CanStartAttack(CB_VF(0x1d80))) {
        SCR_SetMetaLabel(0);
        goto CHK53;
    }
    if (CB_VL(0x878) == 0 && CB_VL(0x868) == 1) Enemy_StartAnimWait();
    CB_VL(0x868) = CB_VL(0x868) + 1;
    DEC53:
    if (cnt-- != 0) goto BODY53;
CHK53:
    if (SCR_i_GetMetaLabel() != 0) goto ENT53;
}
A53:
    Enemy_StartSlash();
    CB_VL(0x1e90) = 0;
    Enemy_ProcessCombo_StartSection(1);
    CB_VL(0x88c) = 1;

    if (CB_IL(0x2ef4) != -1 && (CB_CL(0x5840) & 1) == 0) {
        if (CB_IF(0x2ef8) > 0.0f) Enemy_PlayAnimTimed(CB_IL(0x2ef4), CB_IF(0x2ef8), 0.0f);
        else Enemy_PlayAnimForced(CB_IL(0x2ef4), 0.0f);
        SCR_SetMetaLabel(0x54);
    } else {
        goto B14;
    }
{
long cnt;
cnt = 0;
goto CHK54;
ENT54:
if (cnt++ == 0) goto DEC54;
return 1;
BODY54:
    if (Enemy_IsAnimFinished()) {
        SCR_SetMetaLabel(0);
        goto CHK54;
    }
    if (CB_IL(0x2efc) != 0) {
        ratio = ACT_ItemCurTimeRatioGet_C(CB_ACT);
        if (ratio <= CB_IF(0x2f00)) {
            if (CB_IL(0x2f40) == 1) Enemy_SetRotationForStrongGuardBreaker();
            else Enemy_SetRotationForAttack();
        }
    }
    DEC54:
    if (cnt-- != 0) goto BODY54;
CHK54:
    if (SCR_i_GetMetaLabel() != 0) goto ENT54;
}
B14:
    if (CB_VL(0x23c) == 0) {
        if (CB_IF(0x2f68) > 0.0f) {
            SCR_InitMetaWait(-CB_IF(0x2f68));
            SCR_SetMetaLabel(0x55);
        } else {
            goto BD4;
        }
{
long cnt;
cnt = 0;
goto CHK55;
ENT55:
if (cnt++ == 0) goto DEC55;
return 1;
BODY55:
        if (!SCR_b_CheckMetaDuring()) {
            SCR_SetMetaLabel(0);
            goto CHK55;
        }
        if (Enemy_IsMyTargetSeeMeVeryFront()) {
            SCR_SetMetaLabel(0);
            goto CHK55;
        }
        Enemy_SuggestPlayerToParry();
        Enemy_UpdateMoveDuringBuildUp();
        DEC55:
    if (cnt-- != 0) goto BODY55;
CHK55:
    if (SCR_i_GetMetaLabel() != 0) goto ENT55;
}
BD4:
        CB_VL(0x23c) = 1;
    }

    CB_IL(0x2e18) = 0;
    if (CB_VL(0x8dc) != 0) {
        CB_EMGR->EnemyManager_NotifyReflexAttackLaunched(CB_VL(0x8e0));
    }
    if (CB_IL(0x2f40) == 1) {
        CB_EMGR->EnemyManager_NotifyGuardBreakerLaunched(CB_IL(0x2f34));
    }
    if (CB_IL(0x2fcc) != 0) {
        hh = SCR_ObjMe_C();
        CB_EMGR->EnemyManager_NotifyRushLongLaunched(*(object*)&hh);
    }
    Enemy_ProcessCombo_StartSection(2);
    CB_VL(0x88c) = 2;

    if (CB_IL(0x2f04) != -1) {
        if (1.0f == CB_VF(0x86c)) {
            if (CB_CF(0x584c) > 0.0f) {
                CB_VF(0x8b8) = CB_IF(0x2f08);
                Enemy_PlayAnimTimed(CB_IL(0x2f04), CB_CF(0x584c), 0.0f);
            } else {
                CB_VF(0x8b8) = ACT_ActionDurationGet_C(CB_ACT, CB_IL(0x2f04), 0);
                Enemy_PlayAnimForced(CB_IL(0x2f04), 0.0f);
            }
        } else {
            if (CB_CF(0x584c) > 0.0f) {
                CB_VF(0x8b8) = CB_IF(0x2f08) * CB_VF(0x86c);
                Enemy_PlayAnimTimed(CB_IL(0x2f04), CB_VF(0x86c) * CB_CF(0x584c), 0.0f);
            } else {
                dur = ACT_ActionDurationGet_C(CB_ACT, CB_IL(0x2f04), 0);
                CB_VF(0x8b8) = CB_VF(0x86c) * dur;
                Enemy_PlayAnimTimed(CB_IL(0x2f04), CB_VF(0x8b8), 0.0f);
            }
        }

        if (CB_IL(0x2f40) == 1) Enemy_Sfx_StrongGuardBreakerBuildUp(1);
        else if (CB_IL(0x2fac) == 0) Enemy_Sfx_AttackBuildUp(1);
        if (CB_IL(0x2dc8) != 0) CB_VL(0x45c) = 1;
        if (CB_IL(0x2f18) != 0) Enemy_Sfx_MovingAttackSmoke_SetActivity(1);
        if (CB_IL(0x2f30) == 0xc) Enemy_SetGrenadeState(2);

        SCR_SetMetaLabel(0x56);
        goto CHK56;
    }
    goto L016C;

{
long cnt;
cnt = 0;
goto CHK56;
ENT56:
if (cnt++ == 0) goto DEC56;
return 1;
BODY56:
    if (Enemy_IsAnimFinished() || CB_VL(0x968) != 0) {
        SCR_SetMetaLabel(0);
        goto CHK56;
    }
    Enemy_ActionCombo_UpdateBuildUp();
    if (CB_IL(0x2f10) != 0) {
        ratio = ACT_ItemCurTimeRatioGet_C(CB_ACT);
        if (ratio <= CB_IF(0x2f14)) {
            if (!Enemy_ActionCombo_IsCurrentAttackDodgeable()) {
                if (CB_IL(0x2f40) == 1 || CB_IL(0x2f60) == 0) Enemy_SetRotationForStrongGuardBreaker();
                else Enemy_SetRotationForAttack();
            }
        }
    }

    dur = ACT_ItemCurDurationGet_C(CB_ACT);
    f29 = dur - CB_IF(0x2fc8);
    f29 = (f29 > 0.0f) ? f29 : 0.0f;
    cur = ACT_ItemCurTimeGet_C(CB_ACT);
    if (cur >= f29 && CB_VL(0x458) == 0) CB_VL(0x458) = 1;

    if (CB_IL(0x2f18) != 0) {
        OBJ_PosGet_C(CB_OBJ, (MTH_tt_Vector3*)&p);
        {
            vector tmp = *(vector*)(CB_V + 0x5b4) - p;
            t = tmp;
        }
        t.z = 0.0f;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&t, (MTH_tt_Vector3*)&nrm);
        t = nrm;
        OBJ_SightGet_C(CB_OBJ, (MTH_tt_Vector3*)&sight);
        dot = MTH_VecDotProduct_C((MTH_tt_Vector3*)&sight, (MTH_tt_Vector3*)&t);
        if (dot >= MTH_FloatCos_C(0.6283185f)) {
            if (CB_IL(0x2f40) == 1) Enemy_UpdateMoveDuringStrongGuardBreaker();
            else Enemy_UpdateMoveDuringBuildUp();
        }
    }

    if (CB_VF(0x5c0) > CB_IF(0x2f58)) {
        ratio = ACT_ItemCurTimeRatioGet_C(CB_ACT);
        if (ratio >= CB_IF(0x2f20)) {
            CB_IL(0x2e20) = 0;
            CB_IL(0x2e1c) = 1;
            SCR_SetMetaLabel(0);
            goto CHK56;
        }
    }
    DEC56:
    if (cnt-- != 0) goto BODY56;
CHK56:
    if (SCR_i_GetMetaLabel() != 0) goto ENT56;
}
A56:
    Enemy_Sfx_MovingAttackSmoke_SetActivity(2);
    CB_VL(0x968) = 0;
    Enemy_Sfx_AttackBuildUp(0);
    CB_VL(0x458) = 0;

L016C:
    Enemy_Sfx_AttackJump(0);
    if (Enemy_IsAttackForbiden() == 1) {
        Enemy_FinishStartAttack();
        Enemy_Sfx_StrongGuardBreakerBuildUp(0);
        goto E64;
    }
    Enemy_FinishStartAttack();
    CB_VL(0x1e90) = 1;
    Enemy_ProcessCombo_StartSection(4);
    CB_VL(0x88c) = 4;
    if (CB_IL(0x2f28) == -1) goto L85C;
    CB_IL(0x2e20) = 1;
    if (CB_IL(0x2f70) != 0) {
        Enemy_InitRafale();
    } else if (CB_IL(0x2f6c) == 0 && CB_IL(0x2f30) == 2) {
        Enemy_StartShoot();
        Enemy_UpdateShootSequence();
        Enemy_WeaponGunShoot();
    }

    if (CB_IL(0x2f30) == 0xc) {
        Enemy_SetGrenadeState(3);
    } else if (CB_VL(0x93c) == 0 && CB_IL(0x2f6c) == 0) {
        Enemy_InflictDamageOnMyTarget();
        CB_IL(0x2e1c) = 1;
    }

    CB_VL(0x944) = (CB_IL(0x2f7c) == 0) ? 1 : 0;
    if (1.0f == CB_VF(0x86c)) {
        if (CB_CF(0x5850) > 0.0f) Enemy_PlayAnimTimed(CB_IL(0x2f28), CB_CF(0x5850), 0.0f);
        else Enemy_PlayAnimForced(CB_IL(0x2f28), 0.0f);
    } else {
        dur = ACT_ActionDurationGet_C(CB_ACT, CB_IL(0x2f28), 0);
        Enemy_PlayAnimTimed(CB_IL(0x2f28), CB_VF(0x86c) * dur, 0.0f);
    }

    if (CB_IL(0x2f30) == 1) {
        snd0 = 0;
        switch (CB_IL(0x2f38)) {
        case 2:
            Pawn_Component_PlaySound(CB_IL(0x2fbc), 3, *(object*)&snd0);
            break;
        case 3:
            Pawn_Component_PlaySound(CB_IL(0x2fbc), 4, *(object*)&snd0);
            break;
        default:
            Pawn_Component_PlaySound(CB_IL(0x2fbc), 5, *(object*)&snd0);
            break;
        }
    }
    if (CB_IL(0x2f50) != 0) {
        Enemy_Sfx_AttackSlash_SetActivity(4, CB_IF(0x2f5c) > 0.0f ? 0.01f : 1.0f);
    }
    if (CB_IL(0x2f7c) != 0 && CB_VL(0x944) == 0) Enemy_Sfx_MovingAttackSmoke_SetActivity(1);

    if (CB_IL(0x2f70) == 0) goto S58;
    SCR_SetMetaLabel(0x57);
{
long cnt;
cnt = 0;
goto CHK57;
ENT57:
if (cnt++ == 0) goto DEC57;
return 1;
BODY57:
    if (Enemy_IsRafaleDone()) {
        SCR_SetMetaLabel(0);
        goto CHK57;
    }
    Enemy_UpdateRafale();
    if (CB_IL(0x2f74) != 0) {
        ratio = ACT_ItemCurTimeRatioGet_C(CB_ACT);
        if (ratio <= CB_IF(0x2f78) && (CB_IL(0x2f60) == 0 || CB_VL(0x460) == 0)) {
            Enemy_SetRotationForAttack();
        }
    }
    DEC57:
    if (cnt-- != 0) goto BODY57;
CHK57:
    if (SCR_i_GetMetaLabel() != 0) goto ENT57;
}
A57:
    Enemy_EndRafale();
    goto L820;

S58:
    SCR_SetMetaLabel(0x58);
    f29 = 0.0f;
{
long cnt;
cnt = 0;
goto CHK58;
ENT58:
if (cnt++ == 0) goto DEC58;
return 1;
BODY58:
    if (!Enemy_ActionCombo_UpdateStrike()) {
        SCR_SetMetaLabel(0);
        goto CHK58;
    }
    if (CB_IL(0x2f74) != 0) {
        ratio = ACT_ItemCurTimeRatioGet_C(CB_ACT);
        if (ratio <= CB_IF(0x2f78) && (CB_IL(0x2f60) == 0 || CB_VL(0x460) == 0)) {
            if (CB_IL(0x2f40) == 1) Enemy_SetRotationForStrongGuardBreaker();
            else Enemy_SetRotationForAttack();
        }
    }
    if (CB_IL(0x2f7c) != 0 && CB_VL(0x944) == 0) {
        OBJ_PosGet_C(CB_OBJ, (MTH_tt_Vector3*)&p);
        {
            vector tmp = *(vector*)(CB_V + 0x5b4) - p;
            t = tmp;
        }
        t.z = 0.0f;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&t, (MTH_tt_Vector3*)&nrm);
        t = nrm;
        OBJ_SightGet_C(CB_OBJ, (MTH_tt_Vector3*)&sight);
        dot = MTH_VecDotProduct_C((MTH_tt_Vector3*)&sight, (MTH_tt_Vector3*)&t);
        if (dot >= MTH_FloatCos_C(0.6283185f)) {
            if (CB_IL(0x2f40) == 0) Enemy_UpdateMoveDuringAttack();
            else Enemy_UpdateMoveDuringStrongGuardBreaker();
        }
    }
    if (CB_IL(0x2f30) == 1 && CB_IL(0x2f50) != 0 && CB_IF(0x2f5c) > 0.0f) {
        if (ACT_ItemCurTimeRatioGet_C(CB_ACT) <= CB_IF(0x2f5c)) {
            Enemy_Sfx_AttackSlash_SetActivity(6, ACT_ItemCurTimeRatioGet_C(CB_ACT) / CB_IF(0x2f5c));
        } else if (ACT_ItemCurTimeRatioGet_C(CB_ACT) >= 1.0f - CB_IF(0x2f5c)) {
            Enemy_Sfx_AttackSlash_SetActivity(7, (1.0f - ACT_ItemCurTimeRatioGet_C(CB_ACT)) / CB_IF(0x2f5c));
        }
    }
    DEC58:
    if (cnt-- != 0) goto BODY58;
CHK58:
    if (SCR_i_GetMetaLabel() != 0) goto ENT58;
}
A58:
L820:
    Enemy_Sfx_MovingAttackSmoke_SetActivity(2);
    Enemy_Sfx_StrongGuardBreakerBuildUp(0);
    Enemy_Sfx_AttackSlash_SetActivity(5, 0.0f);
    goto L864;

L85C:
    CB_IL(0x94) = 0;

L864:
    CB_IL(0x2e1c) = 1;
    CB_VL(0x890) = 0;
    CB_VL(0x894) = 0;
    if (CB_VL(0x878) < 11) {
        q = CB_CL(0x5860);
        if (q != -1 && CB_VL(0x2b90) == 0 && CB_VF(0x5c0) > *(float*)(CB_I + q * 0xdc + 0x3034)) {
            CB_VL(0x890) = 1;
        }
    }
    if (CB_IL(0x94) == 0 && CB_IL(0x2f28) != -1) {
        Enemy_ErrorString((char*)"DmxCtx have no result !, this should not happen, player do not give attack result to enemy");
    } else {
        if (CB_CL(0x5838) & CB_IL(0x94)) CB_VL(0x890) = 1;
        else if (CB_CL(0x583c) & CB_IL(0x94)) CB_VL(0x894) = 1;
    }

    if (CB_IL(0x94) == 1) CB_VL(0x8a0) = 0;
    Enemy_ProcessCombo_StartSection(8);
    CB_VL(0x88c) = 8;
    CB_VL(0x87c) = CB_IL(0x2f84);
    if (CB_IL(0x94) == 4 && CB_IL(0x2f88) != -1) {
        if (CB_IL(0x2f38) < 4) {
            CB_IL(0x2e20) = 1;
            CB_VL(0x87c) = CB_IL(0x2f88);
            CB_IF(0x2f90) = 1.0f;
            CB_IL(0x2f9c) = -1;
        } else if (CB_VL(0x8a0) != 0 && CB_CL(0x5860) == -1) {
            CB_IL(0x2e20) = 1;
            CB_VL(0x87c) = CB_IL(0x2f88);
            CB_IF(0x2f90) = 1.5f;
            CB_IL(0x2f9c) = -1;
        }
    } else if (CB_IL(0x94) == 2 && CB_IL(0x2f8c) != -1) {
        CB_VL(0x87c) = CB_IL(0x2f8c);
    }

    if (CB_VL(0x87c) >= 0) {
        if (CB_IF(0x2f90) > 0.0f) Enemy_PlayAnimTimed(CB_VL(0x87c), CB_IF(0x2f90), 0.0f);
        else Enemy_PlayAnimForced(CB_VL(0x87c), 0.0f);
        SCR_SetMetaLabel(0x59);
        goto CHK59;
    }
    goto BB4;

{
long cnt;
cnt = 0;
goto CHK59;
ENT59:
if (cnt++ == 0) goto DEC59;
return 1;
BODY59:
    if (Enemy_IsAnimFinished()) {
        SCR_SetMetaLabel(0);
        goto CHK59;
    }
    if (CB_IL(0x2f94) != 0) {
        ratio = ACT_ItemCurTimeRatioGet_C(CB_ACT);
        if (ratio <= CB_IF(0x2f98)) {
            if (CB_IL(0x2f60) == 0 || CB_VL(0x460) == 0) {
                if (CB_IL(0x2f40) == 1) Enemy_SetRotationForStrongGuardBreaker();
                else Enemy_SetRotationForAttack();
            }
        }
    }
    DEC59:
    if (cnt-- != 0) goto BODY59;
CHK59:
    if (SCR_i_GetMetaLabel() != 0) goto ENT59;
}
BB4:
    CB_IL(0x2e20) = 0;
    Enemy_ProcessCombo_StartSection(0x10);
    CB_VL(0x88c) = 0x10;
    if (CB_IL(0x2f9c) != -1) {
        if (!((CB_CL(0x5840) & 0x10) != 0 && CB_VL(0x890) == 0)) {
            if (CB_VL(0x87c) == CB_IL(0x2f84)) {
                if (CB_IF(0x2fa0) > 0.0f) Enemy_PlayAnimTimed(CB_IL(0x2f9c), CB_IF(0x2fa0), 0.0f);
                else Enemy_PlayAnimForced(CB_IL(0x2f9c), 0.0f);
                SCR_SetMetaLabel(0x5a);
                goto CHK5A;
            }
        }
    }
    goto D44;

{
long cnt;
cnt = 0;
goto CHK5A;
ENT5A:
if (cnt++ == 0) goto DEC5A;
return 1;
BODY5A:
    if (Enemy_IsAnimFinished()) {
        SCR_SetMetaLabel(0);
        goto CHK5A;
    }
    if (CB_IL(0x2fa4) != 0) {
        ratio = ACT_ItemCurTimeRatioGet_C(CB_ACT);
        if (ratio <= CB_IF(0x2fa8)) {
            if (CB_IL(0x2f60) == 0 || CB_VL(0x460) == 0) {
                if (CB_IL(0x2f40) == 1) Enemy_SetRotationForStrongGuardBreaker();
                else Enemy_SetRotationForAttack();
            }
        }
    }
    DEC5A:
    if (cnt-- != 0) goto BODY5A;
CHK5A:
    if (SCR_i_GetMetaLabel() != 0) goto ENT5A;
}
D44:
    Enemy_EndSlash();
    CB_VL(0x458) = 0;
    CB_VL(0x45c) = 0;
    CB_IL(0x2e1c) = 1;
    CB_IL(0x2e20) = 0;
    if (CB_CL(0x5848) != 0) {
        SCR_SetMetaLabel(0x5b);
L5B:
        if (Enemy_UpdateRotationToTarget()) return 1;
        SCR_SetMetaLabel(0);
    }

    if (CB_VF(0x5c0) < CB_CF(0x5844)) CB_VL(0x894) = 1;
    if (CB_VL(0x894) != 0) CB_VL(0x878) = CB_VL(0x878) + 1;
    CB_VL(0x888) = Enemy_ProcessCombo_EndElement();
    if (CB_VL(0x888) != 3) {
        CB_VL(0x878) = CB_VL(0x878) + 1;
        goto EBC;
    }

E64:
    if (CB_IL(0x2f40) == 1) CB_VL(0x974) = 0;
    CB_VL(0x878) = -1;
    CB_IL(0x2e1c) = 1;
    CB_VL(0x454) = 1;
    CB_VL(0x8dc) = 0;
    CB_VL(0x88c) = 0;
    Enemy_StopCurrentAction();
EBC:
    return 2;
}

#undef CB_V
#undef CB_I
#undef CB_VL
#undef CB_VF
#undef CB_IL
#undef CB_IF
#undef CB_IDX
#undef CB_CL
#undef CB_CF
#undef CB_OBJ
#undef CB_ACT
#undef CB_EMGR

long RS2_Enemy::_Enemy_PostTick() {
    if (!SCR_MainActorGet_C(0)) return 2;
    Enemy_UpdateBankingWithLeanDirX();
    Enemy_UpdateAttackSlowMotion();
    Enemy_UpdateLookAt();
    Enemy_UpdateTurretLock();
    return 2;
}

long RS2_Enemy::_Enemy_State_DodgeSlash() {
    if (SCR_TrackTestTransition_C(1)) {
        E_L(m_vars, 0x4c0) = Enemy_GetAnimDodge(E_L(m_vars, 0x464));
        if (E_L(m_vars, 0x4c0) != -1) {
            Enemy_PlayAnim(E_L(m_vars, 0x4c0), 0.0f);
        }
    }
    if (SCR_TrackTestTransition_C(2)) {
        E_L(m_vars, 0x23c) = 1;
        E_L(m_vars, 0x468) = E_L(m_vars, 0x464);
        E_L(m_vars, 0x464) = 0;
        E_L(m_vars, 0x8d8) = 0;
    }
    if (SCR_TrackTestTransition_C(4)) {
        if (E_L(m_vars, 0x4c0) == -1) goto L_5C;
        if (Enemy_IsAnimFinished() != 0) goto L_5C;
        if (E_L(m_vars, 0x46c) == 0) goto L_END;
        Enemy_SetRotationToTarget();
        goto L_END;
L_5C:
        if (Enemy_ShouldAttackAfterDodgeSlash()) {
            E_L(m_vars, 0x8d8) = 2;
        } else {
            E_L(m_vars, 0x8d8) = 0;
        }
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_AllowEnemyAndLaunchReflexAttack(me)) {
            Enemy_SetReflexAttack(2);
            goto L_END;
        }
        Enemy_GoalUpdate();
        E_L(m_initVars, 0x2e18) = 0;
        E_L(m_initVars, 0x2e1c) = 1;
    }
L_END:
    return 2;
}

// NONMATCHING: 97.3% register allocation (base register r28 vs r29)
long RS2_Enemy::_Enemy_State_Bumped() {
    char* sb = lbl_1_bss_228;
    long r27;
    long r25;
    long r30;
    long r28;
    void* r26;
    float f29, f30, f31;
    if (SCR_i_GetMetaLabel() != 0x5c) {
        Enemy_ResetAttack();
        long anim = Enemy_GetAnimImpactFromType(*(long*)((char*)m_initVars + 0x2e10));
        if (anim == -1) {
            Enemy_ErrorString("In play anim Impact Bump, Can not found animation !");
            goto L_13E4;
        }
        Enemy_PlayAnimForced(anim, 0.0f);
        SCR_SetMetaLabel(0x5c);
    }
    r27 = 0;
    f31 = 0.0625f;
    f30 = 0.14f;
    f29 = 6.25f;
    goto L_13D8;
L_11DC:
    if (r27++ == 0) goto L_13CC;
    return 1;
L_11F4:
    if (Enemy_IsAnimFinished() == 0) goto L_1210;
    SCR_SetMetaLabel(0);
    goto L_13D8;
L_1210:
    r28 = E_L(m_vars, 0x16f0);
    if (r28 < 0) goto L_1294;
    {
        void* nat = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(*(OBJ**)(sb + 0x24), 0, 0));
        vector pos = ((RS2_EnemyPositioningManager_libs*)nat)->EPM_GetSlotPos(r28);
        vector self;
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&self);
        if (MTH_VecSqrDistance_C((MTH_tt_Vector3*)&self, (MTH_tt_Vector3*)&pos) > f29) {
            nat = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(*(OBJ**)(sb + 0x24), 0, 0));
            ((RS2_EnemyPositioningManager_libs*)nat)->EPM_ReleaseSlot(E_L(m_vars, 0x16f0));
            Enemy_SetSlotDestinationIndex(-1);
        }
    }
L_1294:
    r26 = OBJ_MDFGet_C(*(OBJ**)((char*)m_obj), 0x15, 0);
    if (r26 == 0) goto L_13CC;
    if (DYN_HasWallReport_C(r26) == 0) goto L_13CC;
    r30 = DYN_WallReportNumberGet_C(r26);
    r25 = 0;
    goto L_13C4;
L_12D4:
    {
        long rep = DYN_ReportGetI_C(r26, 0, 1, 0xce);
        if (rep == 0) goto L_13C0;
        r28 = MDF_OwnerGet_C((MDF*)rep);
    }
    if ((unsigned long)r28 == (unsigned long)SCR_ObjMe_C()) goto L_13C0;
    r28 = (long)OBJ_MDFGet_C((OBJ*)r28, 0, 0);
    if (r28 == 0) goto L_13C0;
    if (SCR_IsModel_C((SCR*)r28, *(unsigned long*)(sb + 0x10)) != 0) {
        if (!(ACT_ItemCurTimeRatioGet_C(*(void**)((char*)m_vars + 0x18)) <= f30)) goto L_13C0;
        if (!(ACT_ItemCurTimeRatioGet_C(*(void**)((char*)m_vars + 0x18)) <= f31)) goto L_1380;
        {
            object o;
            o.m_handle = (void*)SCR_ObjMe_C();
            ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)r28))->Enemy_ProcessImpactWithNPCProjetedOnGround(o, 0x1b);
        }
        goto L_13C0;
L_1380:
        {
            object o;
            o.m_handle = (void*)SCR_ObjMe_C();
            ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)r28))->Enemy_ProcessImpactWithNPCProjetedOnGround(o, 0x1a);
        }
        goto L_13C0;
    }
    if (SCR_IsModel_C((SCR*)r28, *(unsigned long*)(sb + 0x4)) == 0) goto L_13C0;
    ((RS2_Breakable_libs*)SCR_go_GetNativeObject((SCR*)r28))->Breakable_DestroyWithLift();
L_13C0:
    r25++;
L_13C4:
    if (r25 < r30) goto L_12D4;
L_13CC:
    if (r27-- != 0) goto L_11F4;
L_13D8:
    if (SCR_i_GetMetaLabel() != 0) goto L_11DC;
L_13E4:
    Enemy_GoalUpdate();
    return 2;
}
