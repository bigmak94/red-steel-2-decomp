#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct MDF;
struct ACT;
struct S_DamageContext;
struct SCR_tt_Function_;
struct S_FightEvent;
struct SCR_tt_Trigger_;
struct MTH_tt_Curve;
extern SCR_tt_Function_* lbl_1_bss_234;
extern SCR_tt_Function_* lbl_1_bss_228;
extern OBJ* lbl_1_bss_24C;
extern SCR_tt_Function_* lbl_1_bss_230;
extern char lbl_1_rodata_125C[];
long SCR_ObjMe_C();
long SCR_MainActorGet_C(long);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long);
void SCR_InitMetaWait(float);
long SCR_b_CheckMetaWait();
long SCR_TrackChange_C(long, SCR_tt_Function_*);
long SCR_TrackTestTransition_C(long);
void* SCR_go_GetNativeObject(SCR*);
void* SCR_go_GetUniverseInit();
void* OBJ_MDFGet_C(OBJ*, long, long);
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_HorizonGet_C(OBJ*, MTH_tt_Vector3*);
float MTH_VecDistance_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
float MTH_VecSqrDistance_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecNormalize_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
long MTH_VecNull_C(MTH_tt_Vector3*);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3*);
long MTH_FloatNullEpsilon_C(float);
float MTH_FloatRand_C(float, float);
long MTH_IntRand_C(long, long);
float TIME_Get_C();
float TIME_GetDT_C();
long DBG_TraceString_C(SCR*, long, char*);
float SlowMotion_GetRealDT(SCR*, object);
long ACT_CurFinished_C(ACT*);
vector operator*(const vector& v, float f);
// class RS2_EnemyPositioningManager_libs
class RS2_EnemyPositioningManager_libs {
public:
    long EPM_GetAvailableSlot(object, long, long, float);
    vector EPM_GetSlotPos(long);
    void EPM_LockSlot(long, object);
    void EPM_ReleaseSlot(long);
};
// class RS2_EnemyManager_libs
class RS2_EnemyManager_libs {
public:
    long EnemyManager_AllowEnemyAndLaunchReflexAttack(object);
    long EnemyManager_EnemyInfo(object, long);
    object EnemyManager_FS_Sentinel_TakePosition(object, object);
    long EnemyManager_GiveAttackPositionToOneEnemy(object);
    long EnemyManager_NotifyGuardBreakerImpossible(object);
    long EnemyManager_NotifyRushLongImpossible(object);
    long EnemyManager_RemoveFromAttackPosition(object);
};
// class RS2_Hud_libs
class RS2_Hud_libs {
public:
    long Hud_Tutorial_Spoiler_RegisterNPC(object);
    long Hud_Tutorial_Spoiler_UnregisterNPC(object);
};
// class RS2_Targetting_Manager_libs
class RS2_Targetting_Manager_libs {
public:
    object TgtMgr_GetLockTarget();
};
class RS2_Enemy_libs : public SCR2CPP_BaseModel {
public:
    virtual ~RS2_Enemy_libs();
virtual void Actor_IsActive();
    virtual void Actor_IsDead();
    virtual void Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual void Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual void Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual void Actor_GetPosition();
    virtual void Actor_GetSpecialMoveStartPos();
    virtual void Actor_GetLookAtPos();
    virtual void Actor_GetPointingZoneCenter();
    virtual void Actor_GetTargettingFeedbackCenter();
    virtual void Actor_CanFeedbackTargetting();
    virtual void Actor_GetSnapDistance();
    virtual void Actor_GetColDistance();
    virtual void Actor_GetAutoLockingRange();
    virtual void Actor_GetPointingZoneRadius();
    virtual void Actor_GetCursorAttractionPower();
    virtual void Actor_IsPlayerDetected();
    virtual void Actor_GetTimeOfDeath();
    virtual void Actor_GetDeathLatency();
    virtual void Actor_GetNumImpactAreas();
    virtual void Actor_GetImpactAreaObject(long);
    virtual void Actor_GetHeadImpactAreaObject();
    virtual void Actor_IsFightingTarget();
    virtual void Actor_GetShootAssistRange();
    virtual void Actor_HasToCheckWall();
    virtual void Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
    virtual void Actor_DamageContext_Reset(S_DamageContext&);
    virtual void Pawn_PlayAnim(long, long, float);
    virtual void Pawn_SetCurAnimRatio(float);
    virtual void Pawn_SetCurAnimFrame(long);
    virtual void Pawn_ProcessEnemyMeleeAttackStart(object);
    virtual void Pawn_ProcessEnemyMeleeAttackImpact(object);
    virtual void Pawn_ProcessEnemyShootStart(object);
    virtual void Pawn_ProcessMyMeleeAttackParried(object);
    virtual void Pawn_GetSnapDistance();
    virtual void Pawn_GetLookAtPos();
    virtual void Pawn_GetTargettingFeedbackCenter();
    virtual void Pawn_IsPlayerDetected();
    virtual void Pawn_NotifyPlayerPowerSlash(long, long);
    virtual void Pawn_ResetPlayerSlashSpam();
    virtual void Pawn_ActivateCollisionCylinder(long);
    virtual void Pawn_AddImpactArea(long, long, long, vector, vector, vector);
    virtual void Pawn_ActivateImpactAreas(long);
    virtual void Pawn_GetLastSlashImpactArea();
    virtual void Pawn_GetHeadImpactAreaObject();
    virtual void Enemy_AddInTargettingManager();
    virtual void Enemy_Activate(long);
    virtual void Enemy_IsDead();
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
    virtual void Enemy_ShouldAddSlowMotionOnAttackMiss(float);
    virtual void Enemy_InflictSlashDamageOnMyTarget();
    virtual void Enemy_InflictDamageOnMyTarget();
    virtual void Enemy_ActiveGridTag_Pos(vector, long, long);
    virtual void Enemy_SetTurret(long);
    virtual void Enemy_SetTurretBehaviourDist(float);
    virtual void Enemy_GetAnimDeathFromType(long);
    virtual void Enemy_GetAnimImpactFromType(long);
    virtual void Enemy_GetAnimImpactExitFromType(long);
    virtual void Enemy_GetAnimGrabSuccess();
    virtual void Enemy_GetAnimMixImpact();
    virtual void Enemy_GetAnimLift();
    virtual void Enemy_GetAnimLiftFall();
    virtual void Enemy_GetAnimLiftImpactGround();
    virtual long Enemy_GetAnimProjectOnGround();
    virtual void Enemy_IsAnimStanceJumping();
    virtual void Enemy_IsAnimStanceLyingDown();
    virtual long Enemy_GetAnim_UnderImpactEffect();
    virtual long Enemy_GetAnim_RecoverImpactEffect();
    virtual void Enemy_GetAnimLyingOnGroundDeathWaiting();
    virtual void Enemy_GetAnimEntryDefault();
    virtual void Enemy_GetAnimEntry(long);
    virtual void Enemy_HasOneAnimEntry();
    virtual void Enemy_GetAnimFall();
    virtual void Enemy_PlayAnimImpactShotOnGround();
    virtual void Enemy_GetAnimMixShoot();
    virtual long Enemy_GetAnimProtect();
    virtual void Enemy_GetAnimProtectBroken();
    virtual void Enemy_GetAnimBuffed();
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
    virtual void Enemy_GetAnimWait();
    virtual void Enemy_PlayAnimWait();
    virtual void Enemy_PlayAnimWaitTransToNoGuard();
    virtual void Enemy_PlayAnimWaitFidget();
    virtual void Enemy_PlayAnimAggroWait();
    virtual void Enemy_PlayAnimDeath();
    virtual void Enemy_GetAnimDodge(long);
    virtual void Enemy_PlayAnimDodge();
    virtual void Enemy_PlayAnimFall();
    virtual void Enemy_GetAnimContextualFall(long);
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
    virtual void Enemy_GetAnimMove();
    virtual void Enemy_GetAnimMoveSpeed();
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
    virtual void Enemy_IsAlwaysLookingAtTarget();
    virtual void Enemy_IsSmoothing_LookAt();
    virtual void Enemy_IsSmoothing_HeadLookAt();
    virtual void Enemy_IsSmoothing_TorsoLookAt();
    virtual void Enemy_CanUpdateHeadLookAt();
    virtual void Enemy_ComputeTorsoLookAtLimit(float);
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
    virtual void Enemy_CanGoStraigth(float);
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
    virtual void Enemy_ShouldRun(float);
    virtual void Enemy_ShouldTakeCover();
    virtual void Enemy_GetDodgeSlashType(long, long);
    virtual void Enemy_ChooseDodgeDir(long, long, long);
    virtual void Enemy_IsStateAllowProject();
    virtual long Enemy_IsStateAllowParry();
    virtual void Enemy_IsStateAllowReflexParry();
    virtual void Enemy_IsStateAllowDodge();
    virtual void Enemy_IsDodgeAvailable();
    virtual void Enemy_IsParryAvailable();
    virtual void Enemy_CanParryHiddenMove();
    virtual long Enemy_CanDodge();
    virtual void Enemy_CanParryBullet();
    virtual void Enemy_CanParrySlash();
    virtual void Enemy_CanDodgeBullet();
    virtual void Enemy_ShouldDodgeBulletOnTakeDamage();
    virtual void Enemy_ShouldDodgeCrosshair();
    virtual void Enemy_ShouldDodgeBullet();
    virtual void Enemy_ProcessDodgeOnSlashNotified();
    virtual void Enemy_ProcessProtectOnSlashNotified();
    virtual void Enemy_ShouldPlayGetAttackTicketAnim();
    virtual long Enemy_ShouldPlayRoarAnim();
    virtual void Enemy_ShouldShift();
    virtual void Enemy_ShouldTaunt();
    virtual long Enemy_ShouldReload();
    virtual void Enemy_Reload();
    virtual long Enemy_ShouldGoInDefenseAfterProtect();
    virtual void Enemy_Dodge();
    virtual long Enemy_DetectTargetToTurn();
    virtual void Enemy_WeaponDrawOut();
    virtual void Enemy_WeaponDrawIn();
    virtual void Enemy_ProcessAnimSignal();
    virtual void Enemy_AnimMixType_IsAvailable(long);
    virtual void Enemy_UpdateBurstState();
    virtual void Enemy_ProcessPlayerBehaviour();
    virtual void Enemy_IsTutoSpoilerAllowed();
    virtual void Enemy_ProcessTick();
    virtual void Actor_NotifyFightEvent(S_FightEvent);
    virtual void Enemy_NotifyFightEventUsingOSAction(object, long);
    virtual void Enemy_NotifyOffscreenRelockSuccess();
    virtual void Enemy_NotifyPlayerPowerAction(long);
    virtual void Enemy_NotifyNearCliff();
    virtual void Enemy_IsOutOfShootPointRange(vector);
    virtual void Enemy_PlayVideo(SCR_tt_Trigger_);
    virtual void Enemy_IsVideoStartFadeFinished();
    virtual void Enemy_DeathVanishBegin();
    virtual long Enemy_DeathVanishUpdate();
    virtual void Enemy_DeathVanishEnd();
    virtual void Enemy_HasShield();
    virtual void Enemy_UseShield();
    virtual void Enemy_CanProtect();
    virtual long Enemy_IsAttacking();
    virtual void Enemy_IsSlashing();
    virtual void Enemy_IsInShiftMove();
    virtual void Enemy_IsTaunting();
    virtual void Enemy_IsBuffed();
    virtual void Enemy_CanPlayBuff();
    virtual void Enemy_IsIdle();
    virtual long Enemy_IsInCyclingCollision();
    virtual void Enemy_IsMyTargetCantTouchMe();
    virtual void Enemy_IsFlyableDash();
    virtual void Enemy_IsInCriticalState();
    virtual void Enemy_IsInFKFromLift();
    virtual void Enemy_IsInFKRangeForCurrentStance();
    virtual void Enemy_IsFinishKillable();
    virtual void Enemy_GetOpeningGaugeValue();
    virtual float Enemy_GetWaitDurationAfterImpact();
    virtual void Enemy_InitDefenseWaitDurationStart();
    virtual void Enemy_SetBuffed(long, float);
    virtual void Enemy_GetAttackGauge();
    virtual void Enemy_SetAttackGauge(float);
    virtual void Enemy_IsValidForReflexAttack();
    virtual void Enemy_IsValidForAttack();
    virtual void Enemy_IsEnemyInFrontOfMePreventMeToShoot();
    virtual void Enemy_ChooseAttackPosition();
    virtual void Enemy_ChooseStrongGuardBreaker();
    virtual void Enemy_ChooseAttack();
    virtual void Enemy_ActionCombo_UpdateBuildUp();
    virtual void Enemy_ActionCombo_UpdateStrike();
    virtual void Enemy_ActionCombo_IsCurrentAttackDodgeable();
    virtual void Enemy_ShouldPlayPreAttackAnim();
    virtual void Enemy_ShouldMoveBackFastAfterAttack();
    virtual void Enemy_SetReflexAttack(long);
    virtual long Enemy_ShouldAttackAgain();
    virtual long Enemy_ShouldRotateWhenAttackAgain();
    virtual void Enemy_ShouldAttackAfterProtect();
    virtual void Enemy_ShouldAttackAfterDodgeBullet();
    virtual void Enemy_ShouldAttackAfterDodgeSlash();
    virtual long Enemy_CanCounterAttack();
    virtual void Enemy_OrderAttack();
    virtual void Enemy_OrderReflexAttack();
    virtual void Enemy_CancelAttack();
    virtual void Enemy_OrderDelayAttack();
    virtual void Enemy_NeedToAttackNow();
    virtual void Enemy_CanStartAttack(float);
    virtual void Enemy_CanStartAttackSection(long);
    virtual void Enemy_ShouldShootWhileMoving();
    virtual void Enemy_ShouldStartBurst();
    virtual void Enemy_StartBurst();
    virtual void Enemy_UpdateBurst();
    virtual void Enemy_CanLaunchGrenade();
    virtual void Enemy_ShouldLaunchGrenade();
    virtual void Enemy_WeaponGrenadeShoot();
    virtual void Enemy_WeaponGunShoot();
    virtual void Enemy_UpdateShootSequence();
    virtual void Enemy_UpdateShootWhileMoving();
    virtual void Enemy_InitRafale();
    virtual void Enemy_IsRafaleDone();
    virtual void Enemy_EndRafale();
    virtual void Enemy_UpdateRafale();
    virtual void Enemy_GetCurrentAttackBark();
    virtual void Enemy_StartSlash();
    virtual void Enemy_EndSlash();
    virtual void Enemy_ChooseSlash();
    virtual long Enemy_ShouldMakePauseBeforeSlash();
    virtual void Enemy_InitPauseBeforeSlash();
    virtual long Enemy_ShouldContinuePauseBeforeSlash();
    virtual long Enemy_ShouldWaitForSpammingReason();
    virtual long Enemy_ShouldMoveBackBeforeNextSlash();
    virtual long Enemy_ShouldWaitBeforeNextSlash();
    virtual void Enemy_ShouldTauntBeforeNextSlash();
    virtual void Enemy_ShouldContinueToMove();
    virtual void Enemy_UpdateMoveDuringSlash(float);
    virtual void Enemy_UpdateMoveDuringBuildUp();
    virtual void Enemy_UpdateMoveDuringAttack();
    virtual void Enemy_UpdateMoveDuringStrongGuardBreaker();
    virtual long Enemy_ProcessComboChange();
    virtual void Enemy_ProcessCombo_StartElement(long);
    virtual void Enemy_ProcessCombo_EndElement();
    virtual void Enemy_ProcessCombo_StartSection(long);
    virtual void Enemy_CanIgnoreSuperBlock();
    virtual void Enemy_IsLastImpactCloseShootGun();
    virtual void Enemy_IsLastDamageInForceImpactReactionWhileTurning();
    virtual void Enemy_IsLastDamageInForceImpactReaction();
    virtual void Enemy_ShouldImpactMixAnimOnly();
    virtual void Enemy_ShouldBeLifted();
    virtual void Enemy_NotifyDodge(long);
    virtual void Enemy_NotifyInVolumeHole(object);
    virtual void Enemy_Kill(long);
    virtual void Enemy_IsParryMeleeSucceed();
    virtual void Enemy_IsReflexParryMeleeSucceed(long, float, float, float, long);
    virtual void Enemy_IsParryGunSucceed();
    virtual void Enemy_IsParryDirInTheGoodDirectionOfImpact(long, long);
    virtual void Enemy_ProcessArmourProtectFailed(long);
    virtual void Enemy_ProcessArmourProtectSucceeded();
    virtual void Enemy_CanArmourPartBeDestroyed(long);
    virtual void Enemy_ShouldCounterAfterProtect();
    virtual void Enemy_ProcessProtectOnTakeDamage(long);
    virtual void Enemy_GetImpactEffectDuration();
    virtual void Enemy_CanBeProjectedToStanceLying();
    virtual void Enemy_CanBeProjectedToStanceKneeling();
    virtual void Enemy_CanBeProjectedToStanceStanding();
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
      long Enemy_CanStartAttackBack();
      long Enemy_ComputeDodgeLocation();
      long Enemy_DetectTargetToTurnAndWaitAnim();
      void Enemy_DetectTargetToWait();
      void Enemy_EmptyLifeBar();
      long Enemy_ErrorString(char*);
      float Enemy_GetEcoEntryTime();
      long Enemy_GetEcoEntryType();
      void Enemy_HandleFKTuto();
      long Enemy_InitAttack();
      long Enemy_IsAnEnemyInFrontOfMe(float, float);
      long Enemy_IsAnimFinished();
      long Enemy_IsAnimType(long);
      long Enemy_IsAttackForbiden();
      long Enemy_IsCurrentActionFinished();
      long Enemy_IsEcoEntryRun();
      long Enemy_IsMyTargetIsSlashing();
      long Enemy_IsPlayerDetected();
      void Enemy_PlayAnimForced(long, float);
      void Enemy_PlayAnimTimed(long, float, float);
      void Enemy_PlaySound(long);
      void Enemy_ProcessMove_Default();
      void Enemy_RemoveFromTargettingManager();
      void Enemy_ResetAttack();
      void Enemy_SetRotationForProjection();
      void Enemy_SetRotationToTargetInWait();
      void Enemy_SetRotationToTargetWithSpeed(float);
      long Enemy_SetSlotDestinationIndex(long);
      void Enemy_Sfx_CounterDeflect();
      void Enemy_SightSet(vector, float);
      void Enemy_SpawnPickUps();
      void Enemy_StartAction_Combo();
      long Enemy_StartAction(SCR_tt_Function_*);
      void Enemy_StartAnimWait();
      void Enemy_StopCurrentAction();
      void Enemy_SuggestPlayerToParry();
      void Enemy_ToMoveDetection_Test();
      long Enemy_UpdateRotationToTarget();
      long Enemy_UpdateRotation(vector);
      void Enemy_UpdateSlotDestinationTime();
};

class RS2_Enemy : public RS2_Enemy_libs {
public:
    long _Enemy_State_Init();
    long _Enemy_State_Move();
    long _Enemy_State_Death();
    long _Enemy_PreTick();
    long _Enemy_State_ProjectOnGround();
    long _Enemy_State_GetUp();
    long _Enemy_State_LyingOnGround();
    long _Enemy_State_Impact();
    long _Enemy_State_Wait();
    long _Enemy_State_Attack();
    long _Enemy_State_Dodge();
    long _Enemy_State_Protect();
    long _Enemy_State_Idle();
    long _Enemy_State_MoveBackFast();
};

long RS2_Enemy::_Enemy_State_Init() {
    if (!SCR_MainActorGet_C(0)) return 2;
    SCR_TrackChange_C(0, lbl_1_bss_234);
    SCR_TrackChange_C(3, lbl_1_bss_228);
    if (*(long*)FLD(void*, this, 0xb4) != 0) {
        Enemy_GoalUpdate();
    } else {
        Enemy_Initialize();
        Enemy_Activate(0);
    }
    return 2;
}

long RS2_Enemy::_Enemy_State_Move() {
    Enemy_ProcessMove_Default();
    return 2;
}

long RS2_Enemy::_Enemy_PreTick() {
    if (!SCR_MainActorGet_C(0)) return 2;
    Enemy_ProcessTick();
    return 2;
}

// NONMATCHING: 99.8% stack slot order of vector temporaries
long RS2_Enemy::_Enemy_State_MoveBackFast() {
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 0x24) goto S24;
    if (lbl == 0x25) goto S25;
    if (lbl == 0x26) goto S26;
    if (FLD(long, FLD(void*, this, 0xb4), 0x42c) == 0) goto DEFAULT;
    Enemy_StartAction(lbl_1_bss_230);
    SCR_SetMetaLabel(0x24);
S24:
    if (!Enemy_IsCurrentActionFinished()) return 1;
    SCR_SetMetaLabel(0);
    goto AEC4;
DEFAULT:
    if (FLD(long, FLD(void*, this, 0xb4), 0x16f0) < 0) goto AE2C;
    {
        object me;
        *(long*)&me = SCR_ObjMe_C();
        long slot = ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_24C, 0, 0)))->EPM_GetAvailableSlot(me, 1, 0, 8.0f);
        if (slot >= 0) {
            ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_24C, 0, 0)))->EPM_ReleaseSlot(FLD(long, FLD(void*, this, 0xb4), 0x16f0));
            Enemy_SetSlotDestinationIndex(slot);
            object me2;
            *(long*)&me2 = SCR_ObjMe_C();
            ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_24C, 0, 0)))->EPM_LockSlot(FLD(long, FLD(void*, this, 0xb4), 0x16f0), me2);
            vector pos = ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_24C, 0, 0)))->EPM_GetSlotPos(FLD(long, FLD(void*, this, 0xb4), 0x16f0));
            FLD(vector, FLD(void*, this, 0xb4), 0x5d4) = pos;
            FLD(float, FLD(void*, this, 0xb4), 0x5f0) = FLD(float, FLD(void*, this, 0xb4), 0x5e0);
            vector v40;
            OBJ_PosGet_C(m_obj, &v40);
            FLD(float, FLD(void*, this, 0xb4), 0x5e0) = MTH_VecDistance_C((MTH_tt_Vector3*)(FLD(char*, this, 0xb4) + 0x5d4), (MTH_tt_Vector3*)&v40);
        }
        vector v10;
        OBJ_PosGet_C(m_obj, &v10);
        vector v1c = v10 - FLD(vector, FLD(void*, this, 0xb4), 0x5d4);
        vector v28;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&v1c, (MTH_tt_Vector3*)&v28);
        Enemy_SightSet(v28, 2.0f);
        goto AE40;
    }
AE2C:
    Enemy_SetRotationToTarget();
AE40:
    Enemy_PlayAnimMoveBackFast();
    SCR_SetMetaLabel(0x25);
S25:
    if (!(FLD(float, FLD(void*, this, 0xb4), 0x5e0) <= 1.0f)) return 1;
    SCR_SetMetaLabel(0);
    Enemy_PlayAnimMoveBackFastOut();
    SCR_SetMetaLabel(0x26);
S26:
    if (!Enemy_IsAnimFinished()) return 1;
    SCR_SetMetaLabel(0);
AEC4:
    Enemy_GoalUpdate();
    return 2;
}

long RS2_Enemy::_Enemy_State_GetUp() {
    if (SCR_TrackTestTransition_C(1)) {
        FLD(long, FLD(void*, this, 0xb4), 0x4c0) = FLD(long, FLD(void*, this, 0xb8), 0x2e28);
        FLD(long, FLD(void*, this, 0xb4), 0x4c4) = Enemy_GetAnim_RecoverImpactEffect();
        FLD(float, FLD(void*, this, 0xb4), 0x1f1c) = 0.0f;
        if (!Enemy_IsStateAllowParry()) FLD(long, FLD(void*, this, 0xb8), 0x2e28) = 0;
        if (FLD(long, FLD(void*, this, 0xb4), 0x4c4) != -1) {
            Enemy_PlayAnimForced(FLD(long, FLD(void*, this, 0xb4), 0x4c4), 9.0f);
        } else {
            Enemy_GoalUpdate();
        }
    }
    if (SCR_TrackTestTransition_C(2)) {
        FLD(long, FLD(void*, this, 0xb8), 0x2e28) = FLD(long, FLD(void*, this, 0xb4), 0x4c0);
        FLD(long, FLD(void*, this, 0xb4), 0x1f20) = 0;
    }
    if (SCR_TrackTestTransition_C(4) && Enemy_IsAnimFinished()) {
        Enemy_GoalUpdate();
    }
    return 2;
}

long RS2_Enemy::_Enemy_State_Death() {
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 1) goto S1;
    if (lbl == 2) goto S2;
    if (lbl == 3) goto S3;
    {
        object t = ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13ea4)))->TgtMgr_GetLockTarget();
        long tgtH = *(long*)&t;
        if ((unsigned long)tgtH == (unsigned long)SCR_ObjMe_C()) {
            Enemy_EmptyLifeBar();
        }
        object me;
        *(long*)&me = SCR_ObjMe_C();
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_Tutorial_Spoiler_UnregisterNPC(me);
        Enemy_ResetAttack();
        if (FLD(long, FLD(void*, this, 0xb4), 0x17cc) != 0) {
            Enemy_PlayAnimDeath();
        }
        SCR_SetMetaLabel(1);
    }
S1:
    if (!Enemy_IsAnimFinished()) return 1;
    SCR_SetMetaLabel(0);
    {
        object me2;
        *(long*)&me2 = SCR_ObjMe_C();
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_EnemyInfo(me2, 0);
    }
    FLD(long, FLD(void*, this, 0xb4), 0x200) = 0;
    Enemy_RemoveFromTargettingManager();
    Pawn_ActivateCollisionCylinder(0);
    Enemy_SpawnPickUps();
    SCR_SetMetaLabel(2);
    SCR_InitMetaWait(0.1f);
    return 1;
S2:
    if (!SCR_b_CheckMetaWait()) return 1;
    SCR_SetMetaLabel(0);
    Enemy_DeathVanishBegin();
    SCR_SetMetaLabel(3);
S3:
    if (Enemy_DeathVanishUpdate()) return 1;
    SCR_SetMetaLabel(0);
    Enemy_DeathVanishEnd();
    return 2;
}

long RS2_Enemy::_Enemy_State_LyingOnGround() {
    if (SCR_TrackTestTransition_C(1)) {
        FLD(long, FLD(void*, this, 0xb4), 0x4c0) = FLD(long, FLD(void*, this, 0xb8), 0x2e28);
        FLD(long, FLD(void*, this, 0xb4), 0x4c4) = Enemy_GetAnim_UnderImpactEffect();
        FLD(float, FLD(void*, this, 0xb8), 0xb148) = -1.0f;
        if (!Enemy_IsStateAllowParry()) FLD(long, FLD(void*, this, 0xb8), 0x2e28) = 0;
        if (MTH_FloatNullEpsilon_C(FLD(float, FLD(void*, this, 0xb4), 0x1f1c))) {
            Enemy_GotoState_GetUp();
        } else {
            long v = FLD(long, FLD(void*, this, 0xb4), 0x4c4);
            if (v != -1) {
                if (FLD(long, FLD(void*, this, 0xb4), 0x1f20) == 5) {
                    Enemy_PlayAnimTimed(v, FLD(float, FLD(void*, this, 0xb4), 0x1f1c), 9.0f);
                } else {
                    Enemy_PlayAnimForced(v, 9.0f);
                }
            }
        }
        Enemy_HandleFKTuto();
    }
    if (SCR_TrackTestTransition_C(2)) {
        FLD(long, FLD(void*, this, 0xb8), 0x2e28) = FLD(long, FLD(void*, this, 0xb4), 0x4c0);
        FLD(float, FLD(void*, this, 0xb8), 0xb148) = -1.0f;
    }
    if (SCR_TrackTestTransition_C(4)) {
        object o;
        o.m_handle = m_obj;
        float dt = SlowMotion_GetRealDT(m_scr, o);
        if (FLD(long, FLD(void*, this, 0xb8), 0xb150) == 0) {
            FLD(float, FLD(void*, this, 0xb4), 0x1f1c) = FLD(float, FLD(void*, this, 0xb4), 0x1f1c) - dt;
        }
        void* p8 = FLD(void*, this, 0xb8);
        if (FLD(float, p8, 0xb148) != -1.0f) {
            FLD(float, p8, 0xb148) = FLD(float, p8, 0xb148) - dt;
        }
        if (FLD(float, FLD(void*, this, 0xb4), 0x1f1c) < 0.0f) {
            if (FLD(float, FLD(void*, this, 0xb8), 0xb148) < 0.0f) {
                FLD(float, FLD(void*, this, 0xb4), 0x1f1c) = 0.0f;
                Enemy_GotoState_GetUp();
            }
        }
    }
    return 2;
}

// NONMATCHING: 71.7% r29/r30 register allocation around EPM block
long RS2_Enemy::_Enemy_State_ProjectOnGround() {
    long r29;
    float f31;
    if (SCR_i_GetMetaLabel() == 4) goto L3F8;
    if (SCR_TrackTestTransition_C(1)) {
        FLD(long, FLD(void*, this, 0xb4), 0x4c0) = FLD(long, FLD(void*, this, 0xb8), 0x2e28);
        if (!Enemy_IsStateAllowParry()) FLD(long, FLD(void*, this, 0xb8), 0x2e28) = 0;
        Enemy_ResetAttack();
    }
    if (SCR_TrackTestTransition_C(2)) {
        FLD(long, FLD(void*, this, 0xb8), 0x2e28) = FLD(long, FLD(void*, this, 0xb4), 0x4c0);
    }
    if (!SCR_TrackTestTransition_C(4)) goto RET2;
    r29 = FLD(long, FLD(void*, this, 0xb4), 0x16f0);
    if (r29 >= 0) {
        vector v18;
        RS2_EnemyPositioningManager_libs* epm = (RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_24C, 0, 0));
        vector pos = epm->EPM_GetSlotPos(r29);
        OBJ_PosGet_C(m_obj, &v18);
        float d = MTH_VecSqrDistance_C((MTH_tt_Vector3*)&v18, (MTH_tt_Vector3*)&pos);
        if (d > 6.25f) {
            ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_24C, 0, 0)))->EPM_ReleaseSlot(FLD(long, FLD(void*, this, 0xb4), 0x16f0));
            Enemy_SetSlotDestinationIndex(-1);
        }
    }
    r29 = Enemy_GetAnimProjectOnGround();
    if (r29 == -1) goto ERR;
    Enemy_PlayAnimWait();
    Enemy_SetRotationForProjection();
    Enemy_PlayAnimForced(r29, 5.0f);
    SCR_SetMetaLabel(4);
L3F8:
    r29 = 0;
    f31 = 0.0f;
    goto L498;
L408:
    if (r29++ != 0) return 1;
L48C:
    if (r29-- != 0) goto L420;
L498:
    if (SCR_i_GetMetaLabel() != 0) goto L408;
    if (FLD(long, FLD(void*, this, 0xb4), 0x1d68) == 2 && FLD(long, FLD(void*, this, 0xb4), 0x1d54) != 0) {
        Enemy_GotoState_Enter();
        return 4;
    }
    Enemy_GotoState_LyingOnGround();
    goto RET2;
L420:
    if (Enemy_IsAnimFinished() != 0) {
        SCR_SetMetaLabel(0);
        goto L498;
    }
    if (FLD(long, FLD(void*, this, 0xb8), 0xb150) == 0) {
        object o;
        o.m_handle = m_obj;
        float dt = SlowMotion_GetRealDT(m_scr, o);
        FLD(float, FLD(void*, this, 0xb4), 0x1f1c) = FLD(float, FLD(void*, this, 0xb4), 0x1f1c) - dt;
    }
    if (FLD(float, FLD(void*, this, 0xb4), 0x1f1c) < f31) {
        FLD(float, FLD(void*, this, 0xb4), 0x1f1c) = f31;
    }
    goto L48C;
ERR:
    Enemy_ErrorString(lbl_1_rodata_125C);
    FLD(float, FLD(void*, this, 0xb4), 0x1f1c) = 0.0f;
    Enemy_GoalUpdate();
RET2:
    return 2;
}

// NONMATCHING: 93.6% float compare form and stack layout
long RS2_Enemy::_Enemy_State_Wait() {
    long r31, r29;
    object me;
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 8) goto S8;
    if (lbl == 9) goto S9;
    if (lbl == 10) goto S10;
    if (lbl == 11) goto S11;
    if (SCR_TrackTestTransition_C(1)) {
        Enemy_SetRotationToTargetInWait();
        *(long*)&me = SCR_ObjMe_C();
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_RemoveFromAttackPosition(me);
        FLD(long, FLD(void*, this, 0xb4), 0x1da4) = 1;
        FLD(long, FLD(void*, this, 0xb8), 0xa274) = 1;
        Enemy_PlayAnimWait();
    }
    if (!SCR_TrackTestTransition_C(4)) goto RET2;
    SCR_SetMetaLabel(8);
S8:
    if (Enemy_UpdateRotationToTarget()) return 1;
    SCR_SetMetaLabel(0);
    if (!(FLD(float, FLD(void*, this, 0xb4), 0x1d78) > 0.0f)) goto EAC;
    {
        float dt = TIME_GetDT_C();
        FLD(float, FLD(void*, this, 0xb4), 0x1d78) = FLD(float, FLD(void*, this, 0xb4), 0x1d78) - dt;
    }
    goto L1C0;
EAC:
    FLD(float, FLD(void*, this, 0xb4), 0x1d78) = MTH_FloatRand_C(0.5f, 2.0f);
    if (Enemy_ShouldMoveInWait() != 1) goto F84;
    Enemy_StartAction_Move();
    SCR_SetMetaLabel(9);
S9:
    r31 = 0;
    r29 = 1;
    goto L78;
L0C:
    if (r31++ != 0) return 1;
    goto L6C;
L24:
    if (Enemy_IsCurrentActionFinished() != 0) {
        SCR_SetMetaLabel(0);
        goto L78;
    }
    FLD(long, FLD(void*, this, 0xb4), 0x1da4) = r29;
    if (FLD(long, FLD(void*, this, 0xb4), 0x16b4) != 0 || FLD(long, FLD(void*, this, 0xb4), 0x1dcc) != 0) {
        Enemy_StopCurrentAction();
    }
L6C:
    if (r31-- != 0) goto L24;
L78:
    if (SCR_i_GetMetaLabel() != 0) goto L0C;
F84:
    Enemy_StartAnimWait();
    if (FLD(long, FLD(void*, this, 0xb4), 0x2b90) != 0) goto L1C0;
    if (FLD(long, FLD(void*, this, 0xb8), 0x2dd0) != 1) goto L1C0;
    if (MTH_FloatRand_C(0.0f, 1.0f) >= 0.5f) goto L1C0;
    FLD(float, FLD(void*, this, 0xb8), 0xa2cc) = 1.5f;
    FLD(long, FLD(void*, this, 0xb8), 0xa2c8) = 0;
    SCR_SetMetaLabel(10);
S10:
    r31 = 0;
    goto L1AC;
L04:
    {
        long nz = (r31 != 0);
        r31 = r31 + 1;
        if (!nz) goto L1A0;
        return 1;
    }
L18:
    if (FLD(long, FLD(void*, this, 0xb8), 0xa2c8) >= 4) goto L44;
    if (!(FLD(float, FLD(void*, this, 0xb4), 0x5c0) > 8.0f)) goto L44;
    FLD(long, FLD(void*, this, 0xb8), 0xa2c8) = FLD(long, FLD(void*, this, 0xb8), 0xa2c8) + 1;
    {
    vector v18;
    OBJ_HorizonGet_C(m_obj, (MTH_tt_Vector3*)&v18);
    vector v30;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&v30);
    vector v24 = v18 * FLD(float, FLD(void*, this, 0xb8), 0xa2cc);
    vector v3c = v30 + v24;
    FLD(vector, FLD(void*, this, 0xb4), 0x5e4) = v3c;
    FLD(vector, FLD(void*, this, 0xb4), 0x5d4) = FLD(vector, FLD(void*, this, 0xb4), 0x5e4);
    FLD(float, FLD(void*, this, 0xb4), 0x5e0) = FLD(float, FLD(void*, this, 0xb8), 0xa2cc);
    }
    Enemy_StartAction_Move();
    SCR_SetMetaLabel(11);
    goto S11;
L44:
    SCR_SetMetaLabel(0);
    goto L1AC;
S11:
    if (FLD(long, FLD(void*, this, 0xb4), 0x16b4) == 0) {
        if (!Enemy_IsCurrentActionFinished()) return 1;
    }
    SCR_SetMetaLabel(0);
    FLD(vector, FLD(void*, this, 0xb4), 0x5e4) = vector(0.0f, 0.0f, 0.0f);
    Enemy_StopCurrentAction();
    if (FLD(long, FLD(void*, this, 0xb4), 0x16b4) != 0) {
        SCR_SetMetaLabel(0);
        goto L1AC;
    }
    if (FLD(float, FLD(void*, this, 0xb8), 0xa2cc) >= 0.0f) goto L194;
    FLD(float, FLD(void*, this, 0xb8), 0xa2cc) = 3.0f;
    goto L1A0;
L194:
    FLD(float, FLD(void*, this, 0xb8), 0xa2cc) = 6.0f;
L1A0:
    {
        long nz = (r31 != 0);
        r31 = r31 - 1;
        if (nz) goto L18;
    }
L1AC:
    if (SCR_i_GetMetaLabel() != 0) goto L04;
    Enemy_StartAnimWait();
L1C0:
    Enemy_UpdateAnimWait();
    Enemy_UpdateSlotDestinationTime();
RET2:
    return 2;
}

// NONMATCHING: 95% stack layout of the zero-vector temporary
// NONMATCHING: 95.0% stack layout of zero-vector temporary
long RS2_Enemy::_Enemy_State_Dodge() {
    if (FLD(float, FLD(void*, this, 0xb4), 0x5e0) < FLD(float, FLD(void*, this, 0xb4), 0xa74)) goto A048;
    if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)((char*)FLD(void*, this, 0xb4) + 0x5e4)) == 1) goto A048;
    if (Enemy_IsInCyclingCollision() == 0) goto A0E0;
A048:
    FLD(long, FLD(void*, this, 0xb4), 0xa20) = 0;
    FLD(vector, FLD(void*, this, 0xb4), 0x5e4) = vector(0.0f, 0.0f, 0.0f);
    FLD(float, FLD(void*, this, 0xb4), 0x1724) = 0.0f;
    if (Enemy_IsAttacking() == 0) goto A0BC;
    Enemy_GotoState_Attack();
    goto A0D8;
A0BC:
    Enemy_ResetAttack();
    Enemy_GoalUpdate();
A0D8:
    return 4;
A0E0:
    {
        vector v38;
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&v38);
        vector v2c = FLD(vector, FLD(void*, this, 0xb4), 0x5e4) - v38;
        v2c.z = 0.0f;
        vector v14;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&v2c, (MTH_tt_Vector3*)&v14);
        FLD(vector, FLD(void*, this, 0xb4), 0x16b8) = v14;
        FLD(long, FLD(void*, this, 0xb4), 0xa20) = 2;
        if (FLD(long, FLD(void*, this, 0xb8), 0x2d94) != 0) {
            if (FLD(float, FLD(void*, this, 0xb4), 0x5e0) < FLD(float, FLD(void*, this, 0xb4), 0x9b0)) {
                Enemy_UpdateShootWhileMoving();
            }
        }
        Enemy_MoveToPosition(FLD(vector, FLD(void*, this, 0xb4), 0x5e4));
    }
    return 2;
}

long RS2_Enemy::_Enemy_State_Protect() {
    long r30;
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 0x1a) goto S1a;
    if (lbl == 0x1b) goto S1b;
    SCR_TrackTestTransition_C(1);
    if (!SCR_TrackTestTransition_C(2)) goto A220;
    FLD(long, FLD(void*, this, 0xb8), 0x2e28) = FLD(long, FLD(void*, this, 0xb4), 0x4c0);
    FLD(long, FLD(void*, this, 0xb4), 0x8d8) = 0;
A220:
    if (!SCR_TrackTestTransition_C(4)) goto RET2;
    FLD(long, FLD(void*, this, 0xb4), 0x4c0) = FLD(long, FLD(void*, this, 0xb8), 0x2e28);
    if (!Enemy_IsStateAllowParry()) FLD(long, FLD(void*, this, 0xb8), 0x2e28) = 0;
    FLD(long, FLD(void*, this, 0xb4), 0x4c4) = Enemy_GetAnimProtect();
    if (FLD(long, FLD(void*, this, 0xb4), 0x4c4) != -1) {
        Enemy_PlayAnimForced(FLD(long, FLD(void*, this, 0xb4), 0x4c4), 16.0f);
    } else {
        Enemy_PlayAnimProtect();
    }
    Enemy_SetRotationForProtect();
    {
        long v = Enemy_GetParryComponentFromAnim();
        if ((unsigned long)(v - 1) <= 3) {
            FLD(long, FLD(void*, this, 0xb8), 0x2e60) = v;
            FLD(long, FLD(void*, this, 0xb8), 0x2e64) = FLD(long, (char*)FLD(void*, this, 0xb4) + (FLD(long, FLD(void*, this, 0xb8), 0x2e60) - 1) * 0x1c, 0x398);
        }
    }
    FLD(float, FLD(void*, this, 0xb4), 0x4d4) = 0.13333334f;
    if (MTH_FloatNullEpsilon_C(FLD(float, FLD(void*, this, 0xb4), 0x4d4)) == 0) {
        SCR_SetMetaLabel(0x1a);
        SCR_InitMetaWait(FLD(float, FLD(void*, this, 0xb4), 0x4d4));
        return 1;
    }
    goto A374;
S1a:
    if (SCR_b_CheckMetaWait() == 0) return 1;
    SCR_SetMetaLabel(0);
A374:
    Enemy_Sfx_Deflect();
    if (FLD(long, FLD(void*, this, 0xb8), 0x108) == 0x10) {
        Enemy_Sfx_CounterDeflect();
    }
    if (FLD(long, FLD(void*, this, 0xb4), 0x4c4) == -1) goto A420;
    SCR_SetMetaLabel(0x1b);
S1b:
    r30 = 0;
    goto A414;
A3C0:
    if (r30++ != 0) return 1;
    goto A408;
A3D8:
    if (Enemy_IsAnimFinished() == 0) goto A3F4;
    SCR_SetMetaLabel(0);
    goto A414;
A3F4:
    Enemy_SetRotationToTarget();
A408:
    if (r30-- != 0) goto A3D8;
A414:
    if (SCR_i_GetMetaLabel() != 0) goto A3C0;
A420:
    if (FLD(long, FLD(void*, this, 0xb8), 0x108) == 0x10) {
        FLD(long, FLD(void*, this, 0xb4), 0x8d8) = 3;
        object me;
        *(long*)&me = SCR_ObjMe_C();
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_AllowEnemyAndLaunchReflexAttack(me) != 0) {
            Enemy_SetReflexAttack(3);
            FLD(long, FLD(void*, this, 0xb8), 0x2e18) = 1;
            FLD(long, FLD(void*, this, 0xb8), 0x2e1c) = 0;
            FLD(long, FLD(void*, this, 0xb8), 0x2e3c) = MTH_IntRand_C(FLD(long, FLD(void*, this, 0xb8), 0x2e40), FLD(long, FLD(void*, this, 0xb8), 0x2e44) + 1);
            return 4;
        }
    }
    if (Enemy_ShouldGoInDefenseAfterProtect() != 0) {
        Enemy_GotoState_Defense();
        goto RET2;
    }
    Enemy_GoalUpdate();
RET2:
    return 2;
}

// NONMATCHING: 98% loop counter register (r29/r30) around the EPM block
// NONMATCHING: 98.2% loop counter register around EPM block
long RS2_Enemy::_Enemy_State_Impact() {
    long r29;
    float f31;
    vector v28;
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 5) goto S5;
    if (lbl == 6) goto S6;
    if (lbl == 7) goto S7;
    if (SCR_TrackTestTransition_C(2)) {
        FLD(long, FLD(void*, this, 0xb8), 0x2e28) = FLD(long, FLD(void*, this, 0xb4), 0x4c0);
        Enemy_OnExitState_Impact();
    }
    if (!SCR_TrackTestTransition_C(4)) goto RET2;
    FLD(long, FLD(void*, this, 0xb4), 0x1a38) = 1;
    FLD(float, FLD(void*, this, 0xb8), 0x2ed8) = TIME_Get_C();
    FLD(float, FLD(void*, this, 0xb4), 0x1d48) = Enemy_GetWaitDurationAfterImpact();
    FLD(long, FLD(void*, this, 0xb4), 0x4c0) = FLD(long, FLD(void*, this, 0xb8), 0x2e28);
    if (!Enemy_IsStateAllowParry()) FLD(long, FLD(void*, this, 0xb8), 0x2e28) = 0;
    if (FLD(long, FLD(void*, this, 0xb8), 0xa0) == 8 && FLD(long, FLD(void*, this, 0xb8), 0x108) == 1) {
        FLD(long, FLD(void*, this, 0xb8), 0x2e20) = 1;
    }
    r29 = FLD(long, FLD(void*, this, 0xb4), 0x16f0);
    if (r29 >= 0) {
        RS2_EnemyPositioningManager_libs* epm = (RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_24C, 0, 0));
        vector pos = epm->EPM_GetSlotPos(r29);
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&v28);
        if (MTH_VecSqrDistance_C((MTH_tt_Vector3*)&v28, (MTH_tt_Vector3*)&pos) > 6.25f) {
            ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_24C, 0, 0)))->EPM_ReleaseSlot(FLD(long, FLD(void*, this, 0xb4), 0x16f0));
            Enemy_SetSlotDestinationIndex(-1);
        }
    }
    Enemy_SetRotationForImpact();
    Enemy_PlayAnimImpact();
    SCR_SetMetaLabel(5);
S5:
    r29 = 0;
    f31 = 0.0f;
    goto AFC;
A6C:
    if (r29++ != 0) return 1;
    goto AF0;
A84:
    if (Enemy_IsAnimFinished() != 0) {
        SCR_SetMetaLabel(0);
        goto AFC;
    }
    if (FLD(long, FLD(void*, this, 0xb8), 0xb150) == 0) {
        object o;
        o.m_handle = m_obj;
        float dt = SlowMotion_GetRealDT(m_scr, o);
        FLD(float, FLD(void*, this, 0xb4), 0x1f1c) = FLD(float, FLD(void*, this, 0xb4), 0x1f1c) - dt;
    }
    if (FLD(float, FLD(void*, this, 0xb4), 0x1f1c) < f31) {
        FLD(float, FLD(void*, this, 0xb4), 0x1f1c) = f31;
    }
AF0:
    if (r29-- != 0) goto A84;
AFC:
    if (SCR_i_GetMetaLabel() != 0) goto A6C;
    if (Enemy_PlayAnimImpactExit() == 0) goto B80;
    SCR_SetMetaLabel(6);
S6:
    r29 = 0;
    goto B74;
B34:
    if (r29++ != 0) return 1;
    goto B68;
B4C:
    if (Enemy_IsAnimFinished() != 0) {
        SCR_SetMetaLabel(0);
        goto B74;
    }
B68:
    if (r29-- != 0) goto B4C;
B74:
    if (SCR_i_GetMetaLabel() != 0) goto B34;
B80:
    if (FLD(long, FLD(void*, this, 0xb4), 0x1d20) == 2) {
        if (FLD(float, FLD(void*, this, 0xb8), 0xcc) >= 0.67f) {
            FLD(long, FLD(void*, this, 0xb4), 0x1d20) = 1;
            goto BC4;
        }
    }
    FLD(float, FLD(void*, this, 0xb4), 0x1d24) = 2.0f;
BC4:
    FLD(vector, FLD(void*, this, 0xb4), 0x230) = vector(0.3f, 0.3f, 0.3f);
    if (FLD(long, FLD(void*, this, 0xb4), 0x1d68) == 2 && FLD(long, FLD(void*, this, 0xb4), 0x1d54) != 0) {
        Enemy_GotoState_Enter();
        return 4;
    }
    if (MTH_FloatNullEpsilon_C(FLD(float, FLD(void*, this, 0xb4), 0x1f1c)) == 0) {
        Enemy_GotoState_LyingOnGround();
        return 4;
    }
    if (Enemy_CanCounterAttack() != 0) {
        object me2;
        *(long*)&me2 = SCR_ObjMe_C();
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_AllowEnemyAndLaunchReflexAttack(me2) != 0) {
            Enemy_SetReflexAttack(4);
            return 4;
        }
    }
CB4:
    if (Enemy_IsAttacking() == 1) {
        Enemy_GotoState_Attack();
        goto D7C;
    }
    if (FLD(long, FLD(void*, this, 0xb8), 0x2d84) != 0) {
        Enemy_GotoState_MoveBackFast();
        goto D7C;
    }
    if (FLD(float, FLD(void*, this, 0xb4), 0x1d48) > 0.0f) {
        Enemy_StartAnimWait();
        SCR_SetMetaLabel(7);
        SCR_InitMetaWait(FLD(float, FLD(void*, this, 0xb4), 0x1d48));
        return 1;
    }
    goto D68;
S7:
    if (SCR_b_CheckMetaWait() == 0) return 1;
    SCR_SetMetaLabel(0);
D68:
    Enemy_GoalUpdate();
D7C:
    return 2;
RET2:
    return 2;
}

// NONMATCHING: 92% register allocation (this kept in r30 instead of r31)
// NONMATCHING: 92.8% this kept in r30 instead of r31 (switch)
long RS2_Enemy::_Enemy_State_Idle() {
    long r29;
    long r30;
    object o8, me, o10;
    vector v80, v5c, v38, v44, v50, v20, v14;
    switch (SCR_i_GetMetaLabel()) {
        case 0x1c: goto C1C;
        case 0x1d: goto LOOP1;
        case 0x1e: goto C1E;
        case 0x1f: goto LOOP2;
        case 0x20: goto LOOP3;
        case 0x21: goto C21;
        case 0x22: goto LOOP4;
        case 0x23: goto LOOP5;
    }
    if (Enemy_DetectTargetToTurn() != 0) goto AA44;
    if (FLD(long, FLD(void*, this, 0xb4), 0x1d58) != 0) goto A7F0;
    *(volatile long*)&o8 = FLD(long, FLD(void*, this, 0xb4), 0x1d50);
    *(long*)&me = SCR_ObjMe_C();
    o10 = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_FS_Sentinel_TakePosition(me, o8);
    if (*(long*)&o10 == 0) goto A7AC;
    FLD(long, FLD(void*, this, 0xb4), 0x1d50) = *(long*)&o10;
    OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0xb4), 0x1d50), (MTH_tt_Vector3*)&v80);
    FLD(vector, FLD(void*, this, 0xb4), 0x5e4) = v80;
    FLD(vector, FLD(void*, this, 0xb4), 0x5c4) = FLD(vector, FLD(void*, this, 0xb4), 0x5e4);
    Enemy_SetMainInfo();
    if (MTH_VecNull_C((MTH_tt_Vector3*)((char*)FLD(void*, this, 0xb4) + 0x5e4)) != 0) {
        SCR_SetMetaLabel(0x1c);
        goto C1C;
    }
    goto A720;
C1C:
    {
        vector v74 = FLD(vector, FLD(void*, this, 0xb4), 0x5e4);
        if (Enemy_UpdateRotation(v74) != 0) return 1;
    }
    SCR_SetMetaLabel(0);
    Enemy_StartAction_Move();
    SCR_SetMetaLabel(0x1d);
LOOP1:
    r30 = 0;
    goto A714;
A698:
    if (r30++ != 0) return 1;
    goto A708;
A6B0:
    if (Enemy_IsCurrentActionFinished() != 0) goto A6DC;
    if (Enemy_DetectTargetToTurn() == 0) goto A6E8;
A6DC:
    SCR_SetMetaLabel(0);
    goto A714;
A6E8:
    if (FLD(long, FLD(void*, this, 0xb4), 0x16b4) == 0) goto A708;
    Enemy_StopCurrentAction();
    return 2;
A708:
    if (r30-- != 0) goto A6B0;
A714:
    if (SCR_i_GetMetaLabel() != 0) goto A698;
A720:
    if (FLD(long, FLD(void*, this, 0xb4), 0x1d50) == 0) goto AA3C;
    OBJ_SightGet_C((OBJ*)FLD(void*, FLD(void*, this, 0xb4), 0x1d50), (MTH_tt_Vector3*)&v5c);
    {
        vector c68 = v5c;
        Enemy_SightSet(c68, 5.0f);
    }
    FLD(float, FLD(void*, this, 0xb4), 0x1d4c) = Enemy_GetEcoEntryTime();
    FLD(long, FLD(void*, this, 0xb4), 0x1d58) = Enemy_GetEcoEntryType();
    FLD(long, FLD(void*, this, 0xb4), 0x1d5c) = Enemy_IsEcoEntryRun();
    Enemy_PlayAnimEntry();
    goto AA3C;
A7AC:
    FLD(float, FLD(void*, this, 0xb4), 0x1d4c) = 3.0f;
    FLD(long, FLD(void*, this, 0xb4), 0x1d58) = 2;
    FLD(long, FLD(void*, this, 0xb4), 0x1d5c) = Enemy_IsEcoEntryRun();
    Enemy_PlayAnimEntry();
    goto AA3C;
A7F0:
    OBJ_SightGet_C((OBJ*)FLD(void*, FLD(void*, this, 0xb4), 0x1d50), (MTH_tt_Vector3*)&v38);
    OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0xb4), 0x1d50), (MTH_tt_Vector3*)&v44);
    v50 = v44 + v38;
    FLD(vector, FLD(void*, this, 0xb4), 0x5e4) = v50;
    FLD(vector, FLD(void*, this, 0xb4), 0x5c4) = FLD(vector, FLD(void*, this, 0xb4), 0x5e4);
    Enemy_SetMainInfo();
    if (MTH_VecNull_C((MTH_tt_Vector3*)((char*)FLD(void*, this, 0xb4) + 0x5e4)) == 0) {
        SCR_SetMetaLabel(0x1e);
        goto C1E;
    }
    goto A8AC;
C1E:
    {
        vector v74 = FLD(vector, FLD(void*, this, 0xb4), 0x5e4);
        if (Enemy_UpdateRotation(v74) != 0) return 1;
    }
    SCR_SetMetaLabel(0);
A8AC:
    if (0.0f != FLD(float, FLD(void*, this, 0xb4), 0x1d4c)) goto A958;
    SCR_SetMetaLabel(0x1f);
LOOP2:
    r30 = 0;
    goto A948;
A8D4:
    if (r30++ != 0) return 1;
    goto A93C;
A8EC:
    if (Enemy_DetectTargetToTurn() == 0) goto A914;
    SCR_SetMetaLabel(0);
    goto A948;
A914:
    if (ACT_CurFinished_C((ACT*)FLD(void*, FLD(void*, this, 0xb4), 0x18)) != 1) goto A93C;
    Enemy_PlayAnimEntry();
A93C:
    if (r30-- != 0) goto A8EC;
A948:
    if (SCR_i_GetMetaLabel() != 0) goto A8D4;
    goto AA3C;
A958:
    SCR_SetMetaLabel(0x20);
LOOP3:
    r30 = 0;
    goto A9E4;
A968:
    if (r30++ != 0) return 1;
    goto A9D8;
A980:
    if (Enemy_DetectTargetToTurnAndWaitAnim() == 0) goto A99C;
    SCR_SetMetaLabel(0);
    goto A9E4;
A99C:
    FLD(float, FLD(void*, this, 0xb4), 0x1d4c) = FLD(float, FLD(void*, this, 0xb4), 0x1d4c) - TIME_GetDT_C();
    if (ACT_CurFinished_C((ACT*)FLD(void*, FLD(void*, this, 0xb4), 0x18)) == 1) Enemy_PlayAnimEntry();
A9D8:
    if (r30-- != 0) goto A980;
A9E4:
    if (SCR_i_GetMetaLabel() != 0) goto A968;
    if (FLD(long, FLD(void*, this, 0xb4), 0x1d50) == 0) goto AA1C;
    FLD(long, FLD(void*, this, 0xb4), 0x1d58) = 0;
    FLD(long, FLD(void*, this, 0xb4), 0x1d5c) = Enemy_IsEcoEntryRun();
    goto AA3C;
AA1C:
    FLD(float, FLD(void*, this, 0xb4), 0x1d4c) = 0.0f;
    Enemy_PlayAnimEntry();
AA3C:
    return 4;
AA44:
    Enemy_StopCurrentAction();
    Enemy_PlayAnimIdle();
    FLD(vector, FLD(void*, this, 0xb4), 0x5e4) = vector(0.0f, 0.0f, 0.0f);
    FLD(vector, FLD(void*, this, 0xb4), 0x5c4) = vector(0.0f, 0.0f, 0.0f);
    Enemy_InformEnemyManagerToCloseArena();
    SCR_SetMetaLabel(0x21);
C21:
    if (Enemy_UpdateRotationToTarget() != 0) return 1;
    SCR_SetMetaLabel(0);
    Enemy_DetectTargetToWait();
    if (Enemy_IsAnimType(3) == 0) goto AB70;
    SCR_SetMetaLabel(0x22);
LOOP4:
    r29 = 0;
    goto AB64;
AB18:
    if (r29++ != 0) return 1;
    goto AB58;
AB30:
    if (Enemy_IsAnimFinished() == 0) goto AB4C;
    SCR_SetMetaLabel(0);
    goto AB64;
AB4C:
    Enemy_SetRotationToTargetWithSpeed(0.5f);
AB58:
    if (r29-- != 0) goto AB30;
AB64:
    if (SCR_i_GetMetaLabel() != 0) goto AB18;
AB70:
    if (Enemy_GetEcoEntryType() != 0x14) goto ABF0;
    Enemy_PlayAnimHelp();
    SCR_SetMetaLabel(0x23);
LOOP5:
    r29 = 0;
    goto ABE4;
ABA4:
    if (r29++ != 0) return 1;
    goto ABD8;
ABBC:
    if (Enemy_IsAnimFinished() == 0) goto ABD8;
    SCR_SetMetaLabel(0);
    goto ABE4;
ABD8:
    if (r29-- != 0) goto ABBC;
ABE4:
    if (SCR_i_GetMetaLabel() != 0) goto ABA4;
ABF0:
    Enemy_InformEnemyManagerToStartFighting(1);
    Enemy_GoalUpdate();
    return 2;
}

long RS2_Enemy::_Enemy_State_Attack() {
    long r31;
    object o18, o14, o10, o0c, o08;
    float ft;
    switch (SCR_i_GetMetaLabel()) {
        case 0xc: goto L49414;
        case 0xd: goto L4949C;
        case 0xe: goto L49580;
        case 0xf: goto L497D8;
        case 0x10: goto L49850;
        case 0x11: goto L498E8;
        case 0x12: goto L49A34;
        case 0x13: goto L49B0C;
        case 0x14: goto L49D18;
        case 0x15: goto L49E0C;
        case 0x16: goto L49E4C;
        case 0x17: goto L49EA4;
        case 0x18: goto L49F0C;
        case 0x19: goto L49F50;
    }
    if (SCR_TrackTestTransition_C(1) == 0) goto L492C0;
    *(long*)&o18 = SCR_ObjMe_C();
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_Tutorial_Spoiler_RegisterNPC(o18);
    FLD(long, FLD(void*, this, 0xb4), 0x4c0) = FLD(long, FLD(void*, this, 0xb8), 0x2e28);
    if (Enemy_IsStateAllowParry() != 0) goto L492C0;
    FLD(long, FLD(void*, this, 0xb8), 0x2e28) = 0;
L492C0:
    if (SCR_TrackTestTransition_C(2) == 0) goto L492F4;
    FLD(long, FLD(void*, this, 0xb8), 0x2e28) = FLD(long, FLD(void*, this, 0xb4), 0x4c0);
    Enemy_OnExitState_Attack();
L492F4:
    if (SCR_TrackTestTransition_C(4) == 0) goto L49FA4;
    if (Enemy_IsAttacking() != 0) goto L49340;
    Enemy_InitAttack();
    Enemy_ChooseAttack();
    goto L49370;
L49340:
    if (FLD(long, FLD(void*, this, 0xb4), 0x8dc) != 0) goto L4935C;
    if (FLD(long, FLD(void*, this, 0xb4), 0x878) >= 0) goto L49370;
L4935C:
    Enemy_ChooseAttack();
L49370:
    *(long*)&o14 = SCR_ObjMe_C();
    if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GiveAttackPositionToOneEnemy(o14) != 0) goto L493BC;
    Enemy_ResetAttack();
    Enemy_GoalUpdate();
    return 4;
L493BC:
    FLD(float, FLD(void*, this, 0xb8), 0xA278) = TIME_Get_C();
    Enemy_Sfx_AttackJump(0);
    Enemy_Sfx_StrongGuardBreakerBuildUp(0);
    if (FLD(long, FLD(void*, this, 0xb4), 0x8dc) != 0) goto L49D8C;
    SCR_SetMetaLabel(0xc);
L49414:
    if (Enemy_UpdateRotationToTarget() == 0) goto L4942C;
    return 1;
L4942C:
    SCR_SetMetaLabel(0);
    Enemy_SetToMoveInfo();
    if (Enemy_ShouldMoveInAttack() == 0) goto L49920;
    if (Enemy_ShouldPlayRoarAnim() == 0) goto L494D0;
    Enemy_PlayAnimRoarOnLowHp();
    SCR_SetMetaLabel(0xd);
L4949C:
    if (Enemy_IsAnimFinished() != 0) goto L494B4;
    return 1;
L494B4:
    SCR_SetMetaLabel(0);
    Enemy_ChooseAttack();
L494D0:
    if (FLD(long, FLD(void*, this, 0xb8), 0x2fac) != 1) goto L494F8;
    Enemy_Sfx_AttackJump(1);
L494F8:
    FLD(long, FLD(void*, this, 0xb4), 0x580) = 1;
    Enemy_StartAction_Move();
    FLD(float, FLD(void*, this, 0xb4), 0x5ac) = FLD(float, FLD(void*, this, 0xb4), 0x5c0);
    FLD(float, FLD(void*, this, 0xb4), 0x5b0) = 0.0f;
    ft = TIME_Get_C();
    if (10.0f + FLD(float, FLD(void*, this, 0xb8), 0x2ed4) < ft) {
        if (FLD(float, FLD(void*, this, 0xb4), 0x5c0) > 20.0f) Enemy_PlaySound(0x11);
    }
    SCR_SetMetaLabel(0xe);
L49580:
    r31 = 0;
    goto L4971C;
L495A8:
    if (r31++ != 0) return 1;
    goto L49710;
L495C0:
    if (Enemy_IsCurrentActionFinished() != 0) goto L49628;
    if (FLD(long, FLD(void*, this, 0xb4), 0x16b4) != 0) goto L49628;
    if (FLD(long, FLD(void*, this, 0xb8), 0x2df4) == 0) goto L4960C;
    if (Enemy_ShouldWaitForSpammingReason() != 0) goto L49628;
L4960C:
    if (Enemy_ShouldMoveInAttack() != 0) goto L49634;
L49628:
    SCR_SetMetaLabel(0);
    goto L4971C;
L49634:
    ft = TIME_Get_C();
    if (!(ft > 0.3f + FLD(float, FLD(void*, this, 0xb8), 0xA278))) goto L496AC;
    *(long*)&o10 = SCR_ObjMe_C();
    if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GiveAttackPositionToOneEnemy(o10) != 0) goto L4969C;
    Enemy_ResetAttack();
    Enemy_GoalUpdate();
    return 4;
L4969C:
    FLD(float, FLD(void*, this, 0xb8), 0xA278) = TIME_Get_C();
L496AC:
    if (!(FLD(float, FLD(void*, this, 0xb4), 0x5c0) > 2.0f + FLD(float, FLD(void*, this, 0xb4), 0x5ac))) goto L49710;
    if (!(FLD(float, FLD(void*, this, 0xb4), 0x5b0) > 1.0f)) goto L496FC;
    Enemy_ChooseAttack();
    FLD(float, FLD(void*, this, 0xb4), 0x5ac) = FLD(float, FLD(void*, this, 0xb4), 0x5c0);
    FLD(float, FLD(void*, this, 0xb4), 0x5b0) = 0.0f;
    goto L49710;
L496FC:
    ft = TIME_GetDT_C();
    FLD(float, FLD(void*, this, 0xb4), 0x5b0) = FLD(float, FLD(void*, this, 0xb4), 0x5b0) + ft;
L49710:
    if (r31-- != 0) goto L495C0;
L4971C:
    if (SCR_i_GetMetaLabel() != 0) goto L495A8;
    FLD(long, FLD(void*, this, 0xb4), 0x580) = 0;
    Enemy_StopCurrentAction();
    if (FLD(long, FLD(void*, this, 0xb4), 0x16b4) == 0) goto L49790;
    Enemy_StopCurrentAction();
    Enemy_ResetAttack();
    Enemy_GoalUpdate();
    DBG_TraceString_C(FLD(SCR*, FLD(void*, this, 0), 0), 0, "STATE ATTACK ------------> on_track_update --> return track --> 03 Invalid Path\n");
    return 4;
L49790:
    if (FLD(long, FLD(void*, this, 0xb8), 0x2df4) != 1) goto L49920;
    if (Enemy_ShouldWaitForSpammingReason() != 1) goto L49920;
    Enemy_PlayAnimTaunt();
    SCR_SetMetaLabel(0xf);
L497D8:
    r31 = 0;
    goto L49834;
L497E0:
    if (r31++ != 0) return 1;
    goto L49828;
L497F8:
    if (Enemy_IsAnimFinished() == 0) goto L49814;
    SCR_SetMetaLabel(0);
    goto L49834;
L49814:
    Enemy_SetRotationForAttack();
L49828:
    if (r31-- != 0) goto L497F8;
L49834:
    if (SCR_i_GetMetaLabel() != 0) goto L497E0;
    Enemy_StartAnimWait();
    SCR_SetMetaLabel(0x10);
L49850:
    r31 = 0;
    goto L498C0;
L49858:
    if (r31++ != 0) return 1;
    goto L498B4;
L49870:
    if (Enemy_IsMyTargetIsSlashing() != 0) goto L4988C;
    SCR_SetMetaLabel(0);
    goto L498C0;
L4988C:
    Enemy_UpdateAnimWait();
    Enemy_SetRotationForAttack();
L498B4:
    if (r31-- != 0) goto L49870;
L498C0:
    if (SCR_i_GetMetaLabel() != 0) goto L49858;
    SCR_SetMetaLabel(0x11);
    SCR_InitMetaWait(0.5f);
    return 1;
L498E8:
    if (SCR_b_CheckMetaWait() != 0) goto L498FC;
    return 1;
L498FC:
    SCR_SetMetaLabel(0);
    Enemy_GotoState_Attack();
    return 4;
L49920:
    if (FLD(long, FLD(void*, this, 0xb8), 0x2de4) != 1) goto L4995C;
    if (Enemy_IsAttackForbiden() != 1) goto L4995C;
    Enemy_PlayAnimWait();
    return 4;
L4995C:
    if (FLD(long, FLD(void*, this, 0xb4), 0x2b90) != 0) goto L499A8;
    {
        vector v34 = FLD(vector, FLD(void*, this, 0xb4), 0x5d4);
        FLD(vector, FLD(void*, this, 0xb4), 0x5d4) = FLD(vector, FLD(void*, this, 0xb4), 0x5b4);
        Enemy_ToMoveDetection_Test();
        FLD(vector, FLD(void*, this, 0xb4), 0x5d4) = v34;
    }
L499A8:
    if (Enemy_IsPlayerDetected() != 0) goto L49B6C;
    if (FLD(long, FLD(void*, this, 0xb4), 0x2b90) != 0) goto L499E4;
    FLD(vector, FLD(void*, this, 0xb4), 0x5e4) = FLD(vector, FLD(void*, this, 0xb4), 0x5b4);
    FLD(vector, FLD(void*, this, 0xb4), 0x5d4) = FLD(vector, FLD(void*, this, 0xb4), 0x5e4);
L499E4:
    {
        vector v28;
        OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0), 4), (MTH_tt_Vector3*)&v28);
        FLD(float, FLD(void*, this, 0xb4), 0x5e0) = MTH_VecDistance_C((MTH_tt_Vector3*)((char*)FLD(void*, this, 0xb4) + 0x5d4), (MTH_tt_Vector3*)&v28);
    }
    FLD(long, FLD(void*, this, 0xb4), 0x580) = 1;
    Enemy_StartAction_Move();
    SCR_SetMetaLabel(0x12);
L49A34:
    r31 = 0;
    goto L49AE4;
L49A3C:
    if (r31++ != 0) return 1;
    goto L49AD8;
L49A54:
    if (Enemy_IsCurrentActionFinished() != 0) goto L49ABC;
    if (FLD(long, FLD(void*, this, 0xb4), 0x16b4) != 0) goto L49ABC;
    if (Enemy_IsPlayerDetected() != 0) goto L49ABC;
    if (Enemy_CanGoStraigthToPlayer() != 1) goto L49ABC;
    if (Enemy_ShouldMoveInAttack() != 0) goto L49AC8;
L49ABC:
    SCR_SetMetaLabel(0);
    goto L49AE4;
L49AC8:
    FLD(vector, FLD(void*, this, 0xb4), 0x5e4) = FLD(vector, FLD(void*, this, 0xb4), 0x5b4);
L49AD8:
    if (r31-- != 0) goto L49A54;
L49AE4:
    if (SCR_i_GetMetaLabel() != 0) goto L49A3C;
    SCR_SetMetaLabel(0x13);
    SCR_InitMetaWait(0.25f);
    return 1;
L49B0C:
    if (SCR_b_CheckMetaWait() != 0) goto L49B20;
    return 1;
L49B20:
    SCR_SetMetaLabel(0);
    FLD(long, FLD(void*, this, 0xb4), 0x580) = 0;
    {
        FLD(vector, FLD(void*, this, 0xb4), 0x5e4) = vector(0.0f, 0.0f, 0.0f);
    }
    Enemy_StopCurrentAction();
    return 4;
L49B6C:
    if (FLD(long, FLD(void*, this, 0xb8), 0x2de4) != 1) goto L49C24;
    if (Enemy_CanDodge() == 0) goto L49C24;
    if (Enemy_IsAnEnemyInFrontOfMe(7.0f, 2.0f) != 1) goto L49C24;
    if (Enemy_ComputeDodgeLocation() == 0) goto L49C1C;
    *(long*)&o0c = SCR_ObjMe_C();
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_NotifyGuardBreakerImpossible(o0c);
    *(long*)&o08 = SCR_ObjMe_C();
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_NotifyRushLongImpossible(o08);
    Enemy_GotoState_Dodge();
L49C1C:
    return 4;
L49C24:
    if (FLD(long, FLD(void*, this, 0xb4), 0x16b4) == 0) goto L49C80;
    if (Enemy_IsPlayerDetected() != 0) goto L49C80;
    Enemy_ResetAttack();
    Enemy_GoalUpdate();
    DBG_TraceString_C(FLD(SCR*, FLD(void*, this, 0), 0), 0, " LD WARNING !!! Issue during attack, ennemy can't find valid path to player. Attack cancelled ! LD please Check GRID\n");
    return 4;
L49C80:
    if (FLD(long, FLD(void*, this, 0xb4), 0x16b4) == 0) goto L49CC8;
    if (!(FLD(float, FLD(void*, this, 0xb4), 0x5c0) > FLD(float, FLD(void*, this, 0xb8), 0x2f58))) goto L49CC8;
    Enemy_ResetAttack();
    Enemy_GoalUpdate();
    return 4;
L49CC8:
    if (Enemy_ShouldMakePauseBeforeSlash() == 0) goto L49D8C;
    if (Enemy_CanStartAttackBack() != 1) goto L49D84;
    Enemy_StartAnimWait();
    Enemy_InitPauseBeforeSlash();
    SCR_SetMetaLabel(0x14);
L49D18:
    r31 = 0;
    goto L49D74;
L49D20:
    if (r31++ != 0) return 1;
    goto L49D68;
L49D38:
    if (Enemy_ShouldContinuePauseBeforeSlash() != 0) goto L49D60;
    SCR_SetMetaLabel(0);
    goto L49D74;
L49D60:
    Enemy_SuggestPlayerToParry();
L49D68:
    if (r31-- != 0) goto L49D38;
L49D74:
    if (SCR_i_GetMetaLabel() != 0) goto L49D20;
    goto L49D8C;
L49D84:
    return 4;
L49D8C:
    if (Enemy_ProcessComboChange() != 0) return 4;
    if (FLD(long, FLD(void*, this, 0xb8), 0x2f30) != 2) goto L49E2C;
    if (Enemy_ShouldReload() == 0) goto L49E2C;
    Enemy_Reload();
    Enemy_PlayAnimGunReload();
    SCR_SetMetaLabel(0x15);
L49E0C:
    if (Enemy_IsAnimFinished() != 0) goto L49E24;
    return 1;
L49E24:
    SCR_SetMetaLabel(0);
L49E2C:
    FLD(long, FLD(void*, this, 0xb8), 0xA274) = 0;
    Enemy_StartAction_Combo();
    SCR_SetMetaLabel(0x16);
L49E4C:
    if (Enemy_IsCurrentActionFinished() != 0) goto L49E64;
    return 1;
L49E64:
    SCR_SetMetaLabel(0);
    FLD(long, FLD(void*, this, 0xb4), 0x8dc) = 0;
    if (Enemy_ProcessDamageComboResult() != 0) return 4;
    SCR_SetMetaLabel(0x17);
L49EA4:
    r31 = 0;
    goto L49F7C;
L49EAC:
    if (r31++ != 0) return 1;
    goto L49F70;
L49EC0:
    if (Enemy_ShouldAttackAgain() != 0) goto L49EE8;
    SCR_SetMetaLabel(0);
    goto L49F7C;
L49EE8:
    if (Enemy_ShouldRotateWhenAttackAgain() != 1) goto L49F2C;
    SCR_SetMetaLabel(0x18);
L49F0C:
    if (Enemy_UpdateRotationToTarget() == 0) goto L49F24;
    return 1;
L49F24:
    SCR_SetMetaLabel(0);
L49F2C:
    Enemy_ChooseAttack();
    Enemy_StartAction_Combo();
    SCR_SetMetaLabel(0x19);
L49F50:
    if (Enemy_IsCurrentActionFinished() != 0) goto L49F68;
    return 1;
L49F68:
    SCR_SetMetaLabel(0);
L49F70:
    if (r31-- != 0) goto L49EC0;
L49F7C:
    if (SCR_i_GetMetaLabel() != 0) goto L49EAC;
    Enemy_GotoState_Defense();
    return 4;
L49FA4:
    return 2;
}

