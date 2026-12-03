#include "ai2cpp/scr2cpp.h"


// External helpers used by this file (signatures from the mangled names).
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* out);
void MTH_VecBlend_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, MTH_tt_Vector3* out);
void MTH_VecNormalize_C(MTH_tt_Vector3* in, MTH_tt_Vector3* out);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void* SCR_ObjMe_C();
OBJ* SCR_MainActorGet_C(long);
float MTH_FloatAbs_C(float f);
unsigned long SCR_TrackGet_C(long);
void SCR_AddFilter_C(long, long, long, long, long);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void RAY_PosGet_C(MTH_tt_Vector3* out);
void RAY_NormalGet_C(MTH_tt_Vector3* out);
long RAY_MatIdGet_C();
long RAY_CastWorld_C(MTH_tt_Vector3* from, MTH_tt_Vector3* to, long flags);
extern unsigned long lbl_1_bss_100;
extern unsigned long lbl_1_bss_104;

class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsFightingInProgress();
    long EnemyManager_GetEnemyActiveCount();
    object EnemyManager_GetEnemyActive(long);
};
float MTH_FloatLimit_C(float v, float lo, float hi);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);

struct MDF;
struct S_DamageContext;
struct S_FightEvent;
struct SCR_tt_Trigger_;

// Raw field access relative to this (offsets as in the original code).
#define FLD(T, off) (*(T*)((char*)this + (off)))

// RS2_Enemy_libs: virtual functions in vtable order (Cast_* slots come from SCR2CPP_BaseModel).
class RS2_Enemy_libs : public SCR2CPP_BaseModel {
public:
    virtual ~RS2_Enemy_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual long Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual void Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual long Actor_GetPosition();
    virtual long Actor_GetSpecialMoveStartPos();
    virtual long Actor_GetLookAtPos();
    virtual long Actor_GetPointingZoneCenter();
    virtual long Actor_GetTargettingFeedbackCenter();
    virtual void Actor_CanFeedbackTargetting();
    virtual long Actor_GetSnapDistance();
    virtual long Actor_GetColDistance();
    virtual long Actor_GetAutoLockingRange();
    virtual long Actor_GetPointingZoneRadius();
    virtual long Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual long Actor_GetTimeOfDeath();
    virtual long Actor_GetDeathLatency();
    virtual long Actor_GetNumImpactAreas();
    virtual long Actor_GetImpactAreaObject(long);
    virtual long Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual long Actor_GetShootAssistRange();
    virtual void Actor_HasToCheckWall();
    virtual long Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
    virtual void Actor_DamageContext_Reset(S_DamageContext&);
    virtual void Pawn_PlayAnim(long, long, float);
    virtual void Pawn_SetCurAnimRatio(float);
    virtual void Pawn_SetCurAnimFrame(long);
    virtual void Pawn_ProcessEnemyMeleeAttackStart(object);
    virtual void Pawn_ProcessEnemyMeleeAttackImpact(object);
    virtual void Pawn_ProcessEnemyShootStart(object);
    virtual void Pawn_ProcessMyMeleeAttackParried(object);
    virtual long Pawn_GetSnapDistance();
    virtual long Pawn_GetLookAtPos();
    virtual long Pawn_GetTargettingFeedbackCenter();
    virtual long Pawn_IsPlayerDetected();
    virtual void Pawn_NotifyPlayerPowerSlash(long, long);
    virtual void Pawn_ResetPlayerSlashSpam();
    virtual void Pawn_ActivateCollisionCylinder(long);
    virtual void Pawn_AddImpactArea(long, long, long, vector, vector, vector);
    virtual void Pawn_ActivateImpactAreas(long);
    virtual long Pawn_GetLastSlashImpactArea();
    virtual long Pawn_GetHeadImpactAreaObject();
    virtual void Enemy_AddInTargettingManager();
    virtual void Enemy_Activate(long);
    virtual long Enemy_IsDead();
    virtual long Enemy_InitializeGrenade();
    virtual void Enemy_SetGrenadeState(long);
    virtual void Enemy_AttachWeapons();
    virtual void Enemy_DetachWeapons();
    virtual long Enemy_InitiliazeAttackDescriptor();
    virtual long Enemy_InitiliazeComboDescriptor();
    virtual long Enemy_InitiliazeSettings();
    virtual long Enemy_InitializeArmour();
    virtual long Enemy_InitializeDrone();
    virtual void Enemy_FinishKill_Initialize();
    virtual long Enemy_ProcessDataSet_DifficultyLevel();
    virtual long Enemy_Initialize();
    virtual void Enemy_Reset();
    virtual long Enemy_InitializeAllDataSet(long);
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
    virtual void Enemy_PlayAnimImpactExit();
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
    virtual long Enemy_ChangeStateSettings(long, long);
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
    virtual long Enemy_GetClosestShootPointFromPlayer();
    virtual long Enemy_GetClosestCoverPosition();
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
    virtual long Enemy_ChooseDodgeDir(long, long, long);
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
    virtual long Enemy_ProcessAnimSignal();
    virtual long Enemy_AnimMixType_IsAvailable(long);
    virtual void Enemy_UpdateBurstState();
    virtual long Enemy_ProcessPlayerBehaviour();
    virtual long Enemy_IsTutoSpoilerAllowed();
    virtual long Enemy_ProcessTick();
    virtual void Actor_NotifyFightEvent(S_FightEvent);
    virtual void Enemy_NotifyFightEventUsingOSAction(object, long);
    virtual void Enemy_NotifyOffscreenRelockSuccess();
    virtual void Enemy_NotifyPlayerPowerAction(long);
    virtual void Enemy_NotifyNearCliff();
    virtual long Enemy_IsOutOfShootPointRange(vector);
    virtual void Enemy_PlayVideo(SCR_tt_Trigger_);
    virtual long Enemy_IsVideoStartFadeFinished();
    virtual void Enemy_DeathVanishBegin();
    virtual void Enemy_DeathVanishUpdate();
    virtual void Enemy_DeathVanishEnd();
    virtual long Enemy_HasShield();
    virtual void Enemy_UseShield();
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
    virtual long Enemy_GetOpeningGaugeValue();
    virtual long Enemy_GetWaitDurationAfterImpact();
    virtual long Enemy_InitDefenseWaitDurationStart();
    virtual void Enemy_SetBuffed(long, float);
    virtual long Enemy_GetAttackGauge();
    virtual void Enemy_SetAttackGauge(float);
    virtual long Enemy_IsValidForReflexAttack();
    virtual long Enemy_IsValidForAttack();
    virtual long Enemy_IsEnemyInFrontOfMePreventMeToShoot();
    virtual long Enemy_ChooseAttackPosition();
    virtual long Enemy_ChooseStrongGuardBreaker();
    virtual long Enemy_ChooseAttack();
    virtual void Enemy_ActionCombo_UpdateBuildUp();
    virtual void Enemy_ActionCombo_UpdateStrike();
    virtual void Enemy_ActionCombo_IsCurrentAttackDodgeable();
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
    virtual long Enemy_CancelAttack();
    virtual void Enemy_OrderDelayAttack();
    virtual void Enemy_NeedToAttackNow();
    virtual long Enemy_CanStartAttack(float);
    virtual long Enemy_CanStartAttackSection(long);
    virtual long Enemy_ShouldShootWhileMoving();
    virtual long Enemy_ShouldStartBurst();
    virtual void Enemy_StartBurst();
    virtual void Enemy_UpdateBurst();
    virtual long Enemy_CanLaunchGrenade();
    virtual long Enemy_ShouldLaunchGrenade();
    virtual void Enemy_WeaponGrenadeShoot();
    virtual void Enemy_WeaponGunShoot();
    virtual void Enemy_UpdateShootSequence();
    virtual void Enemy_UpdateShootWhileMoving();
    virtual long Enemy_InitRafale();
    virtual long Enemy_IsRafaleDone();
    virtual void Enemy_EndRafale();
    virtual void Enemy_UpdateRafale();
    virtual long Enemy_GetCurrentAttackBark();
    virtual void Enemy_StartSlash();
    virtual void Enemy_EndSlash();
    virtual long Enemy_ChooseSlash();
    virtual long Enemy_ShouldMakePauseBeforeSlash();
    virtual long Enemy_InitPauseBeforeSlash();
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
    virtual long Enemy_ProcessCombo_StartSection(long);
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
    virtual long Enemy_IsReflexParryMeleeSucceed(long, float, float, float, long);
    virtual long Enemy_IsParryGunSucceed();
    virtual long Enemy_IsParryDirInTheGoodDirectionOfImpact(long, long);
    virtual long Enemy_ProcessArmourProtectFailed(long);
    virtual long Enemy_ProcessArmourProtectSucceeded();
    virtual long Enemy_CanArmourPartBeDestroyed(long);
    virtual long Enemy_ShouldCounterAfterProtect();
    virtual long Enemy_ProcessProtectOnTakeDamage(long);
    virtual long Enemy_GetImpactEffectDuration();
    virtual long Enemy_CanBeProjectedToStanceLying();
    virtual long Enemy_CanBeProjectedToStanceKneeling();
    virtual long Enemy_CanBeProjectedToStanceStanding();
    virtual long Enemy_ProcessImpactEffect(long);
    virtual long Enemy_ProcessImpactReaction();
    virtual long Enemy_ProcessHiddenMoveReaction();
    virtual long Enemy_GetImpactMixFactor();
    virtual long Enemy_ProcessImpactMix();
    virtual long Enemy_IgnoreTakeDamage();
    virtual long Enemy_ProcessImpactLocation();
    virtual long Enemy_ProcessFriendlyFireReaction();
    virtual long Enemy_ProcessChainCount();
    virtual long Enemy_ProcessDamageComboResult();
    virtual void Enemy_Sfx_Reset();
    virtual void Enemy_Sfx_GetImpactGameMat();
    virtual void Enemy_Sfx_GetImpactSfxScale();
    virtual void Enemy_Sfx_Hit(long&);
    virtual void Enemy_Sfx_AttackBuildUp(long);
    virtual void Enemy_Sfx_AttackJump(long);
    virtual void Enemy_Sfx_StrongGuardBreakerBuildUp(long);
    virtual void Enemy_Sfx_Landing(float);
    virtual void Enemy_Sfx_FootStep(long);
    virtual void Enemy_Sfx_InitializeWeaponTrail(object, object, vector, vector);
    virtual void Enemy_Sfx_AttackHitGround(float);
    virtual void Enemy_Sfx_AttackSlideGround(long, float);
    virtual long Enemy_GetDeflectPosition();
    virtual void Enemy_Sfx_Deflect();
    virtual void Enemy_Sfx_SetBuffState(long, float);
    virtual void Enemy_Sfx_Buffed();
    virtual void Enemy_Sfx_BuffedStop();
    virtual void Enemy_UpdateAnimWait();
    void Enemy_PlayAnimLift();
    void Enemy_PlayAnimLiftFall();
    void Enemy_PlayAnimLiftImpactGround();
    void Enemy_PlayAnimRun();
    void Enemy_PlayAnimResurrect();
    void Enemy_PlayAnimWalk();
    void Enemy_PlayAnimWalkBack();
    void Enemy_PlayAnimGrab(long);
    void Enemy_NotifyGrabExit(long);
    void Enemy_Actions_StaticInit();
    long Enemy_Actions_Init(SCR*);
    float Enemy_GetMyGroundDistance();
    object Enemy_GetEnemyOnMySide(long, float);
    object Enemy_GetEnemyOnMyLeft(float);
    object Enemy_GetEnemyOnMyRight(float);
    void Enemy_ProcessImpactWithNPCProjetedOnGround(object, long);
    void Enemy_AdaptPositionWithOther();
    void Enemy_ManageNavigation();
    long Enemy_PlayerDistance_Test();
    long Enemy_DBG_IsDetectedGround_Test(long, vector, vector);
    long Enemy_DBG_IsDetectedGround(long, vector, vector);
    long Enemy_PlayerDetection_Test(long);
    void Enemy_ToMoveDetection_Test();
    void Enemy_GroundDetection_Test();
    long Enemy_UpdateRotation(vector);
    long Enemy_UpdateRotationToTarget();
    long Enemy_CanUpdateTorsoLookAt();
    long Enemy_ComputeAngleLimit(float&, float);
    void Enemy_SightSet(vector, float);
    long Enemy_IsPlayerDetected();
    long Enemy_IsMyTargetInFrontOfMe();
    void Enemy_ErrorStringAndVector(char* msg, vector v);
    void Enemy_PlayAnim(long, float);
    void Enemy_PlayAnimForced(long, float);
    void Enemy_PlayAnimSpeedForced(long, float, float);
};

void RS2_Enemy_libs::Enemy_PlayAnimLift() {
    SCR2CPP_Context ctx(m_scr);
    long a = Enemy_GetAnimLift();
    if (a != -1) Enemy_PlayAnim(a, 8.0f);
}
void RS2_Enemy_libs::Enemy_PlayAnimLiftFall() {
    SCR2CPP_Context ctx(m_scr);
    long a = Enemy_GetAnimLiftFall();
    if (a != -1) Enemy_PlayAnimForced(a, 5.0f);
}
void RS2_Enemy_libs::Enemy_PlayAnimLiftImpactGround() {
    SCR2CPP_Context ctx(m_scr);
    long a = Enemy_GetAnimLiftImpactGround();
    if (a != -1) Enemy_PlayAnimForced(a, 6.0f);
}
void RS2_Enemy_libs::Enemy_PlayAnimLiftDeathFall() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_PlayAnimForced(0x1b6, 11.0f);
}
long RS2_Enemy_libs::Enemy_GetAnimMove() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}
float RS2_Enemy_libs::Enemy_GetAnimMoveSpeed() {
    SCR2CPP_Context ctx(m_scr);
    return 1.0f;
}
void RS2_Enemy_libs::Enemy_PlayAnimMove() {
    SCR2CPP_Context ctx(m_scr);
    long a = Enemy_GetAnimMove();
    if (a != -1) {
        float s = Enemy_GetAnimMoveSpeed();
        void* obj = FLD(void*, 0x78);
        Enemy_PlayAnimSpeedForced(a, *(float*)((char*)obj + 0xa3c) * s, 12.0f);
    }
}
void RS2_Enemy_libs::Enemy_PlayAnimWait_MoveRight() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)FLD(void*, 0x78) + 0xa20) = 1;
    *(long*)((char*)FLD(void*, 0x78) + 0x16dc) = 3;
    Enemy_PlayAnimMove();
}
void RS2_Enemy_libs::Enemy_PlayAnimWait_MoveLeft() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)FLD(void*, 0x78) + 0xa20) = 1;
    *(long*)((char*)FLD(void*, 0x78) + 0x16dc) = 2;
    Enemy_PlayAnimMove();
}
void RS2_Enemy_libs::Enemy_PlayAnimRun() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)FLD(void*, 0x78) + 0xa20) = 2;
    *(long*)((char*)FLD(void*, 0x78) + 0x16dc) = 1;
    Enemy_PlayAnimMove();
}
void RS2_Enemy_libs::Enemy_PlayAnimResurrect() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_PlayAnimForced(0x147, 0.0f);
}
void RS2_Enemy_libs::Enemy_PlayAnimWalk() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)FLD(void*, 0x78) + 0xa20) = 1;
    *(long*)((char*)FLD(void*, 0x78) + 0x16dc) = 1;
    Enemy_PlayAnimMove();
}
void RS2_Enemy_libs::Enemy_PlayAnimWalkBack() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)FLD(void*, 0x78) + 0xa20) = 4;
    *(long*)((char*)FLD(void*, 0x78) + 0x16dc) = 4;
    Enemy_PlayAnimMove();
}
void RS2_Enemy_libs::Enemy_PlayAnimGrab(long l) {
    SCR2CPP_Context ctx(m_scr);
    long a = Enemy_GetAnimGrabSuccess();
    if (a != -1) Enemy_PlayAnim(a + l, 0.0f);
}
void RS2_Enemy_libs::Enemy_NotifyGrabExit(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)FLD(void*, 0x7c) + 0xa2c4) = v;
}
void RS2_Enemy_libs::Enemy_PlayAnimMoveBackFast() {
    SCR2CPP_Context ctx(m_scr);
}
void RS2_Enemy_libs::Enemy_PlayAnimMoveBackFastOut() {
    SCR2CPP_Context ctx(m_scr);
}
void RS2_Enemy_libs::Enemy_PlayAnimMoveBack_Parrying() {
    SCR2CPP_Context ctx(m_scr);
}
void RS2_Enemy_libs::Enemy_PlayAnimStrongRun() {
    SCR2CPP_Context ctx(m_scr);
}
void RS2_Enemy_libs::Enemy_PlayAnimShooTAndRun() {
    SCR2CPP_Context ctx(m_scr);
}
void RS2_Enemy_libs::Enemy_PlayAnimCoverKneel() {
    SCR2CPP_Context ctx(m_scr);
}
void RS2_Enemy_libs::Enemy_PlayAnimCoverKneelShoot() {
    SCR2CPP_Context ctx(m_scr);
}
long RS2_Enemy_libs::Enemy_GetParryComponentFromAnim() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}
void RS2_Enemy_libs::Enemy_Actions_StaticInit() {
}
long RS2_Enemy_libs::Enemy_Actions_Init(SCR* scr) {
    return 0;
}

void RS2_Enemy_libs::Enemy_OrderMove(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)FLD(void*, 0x78) + 0xa00) = 1;
    *(long*)((char*)FLD(void*, 0x78) + 0xa10) = v;
}
float RS2_Enemy_libs::Enemy_GetMyGroundDistance() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C(m_obj, &pos);
    return pos.z - *(float*)((char*)FLD(void*, 0x78) + 0x1e58);
}
object RS2_Enemy_libs::Enemy_GetEnemyOnMyLeft(float f) {
    SCR2CPP_Context ctx(m_scr);
    return Enemy_GetEnemyOnMySide(0, f);
}
object RS2_Enemy_libs::Enemy_GetEnemyOnMyRight(float f) {
    SCR2CPP_Context ctx(m_scr);
    return Enemy_GetEnemyOnMySide(1, f);
}

long RS2_Enemy_libs::Enemy_IsSmoothing_HeadLookAt() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}
long RS2_Enemy_libs::Enemy_IsSmoothing_TorsoLookAt() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}
long RS2_Enemy_libs::Enemy_CanUpdateHeadLookAt() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}
// NONMATCHING: 99.7% by-value vector argument copy slot differs
long RS2_Enemy_libs::Enemy_UpdateRotationToTarget() {
    SCR2CPP_Context ctx(m_scr);
    vector p;
    OBJ_PosGet_C(SCR_MainActorGet_C(0), &p);
    return Enemy_UpdateRotation(p);
}

float RS2_Enemy_libs::Enemy_ComputeTorsoLookAtLimit(float f) {
    SCR2CPP_Context ctx(m_scr);
    return MTH_FloatLimit_C(MTH_FloatAbs_C(0.5f - f) / 0.5f, -1.0f, 1.0f);
}
// NONMATCHING: 99.3% compare operand register assignment differs
long RS2_Enemy_libs::Enemy_ComputeAngleLimit(float& r, float lim) {
    SCR2CPP_Context ctx(m_scr);
    float nl = -lim;
    if (r <= -lim) {
        r = nl;
        return 1;
    }
    if (r >= lim) {
        r = lim;
        return 1;
    }
    return 0;
}

// NONMATCHING: 99% local stack-slot order (vector pa/pb/bl/nrm) differs
void RS2_Enemy_libs::Enemy_ProcessImpactWithNPCProjetedOnGround(object o, long l) {
    SCR2CPP_Context ctx(m_scr);
    long ty = *(long*)((char*)FLD(void*, 0x78) + 0x20);
    if (ty == 0x21 || ty == 0xd || ty == 0xa || ty == 2) {
        return;
    }
    vector sight, pa, pb, bl, nrm;
    OBJ_SightGet_C((OBJ*)o.m_handle, &sight);
    OBJ_PosGet_C(m_obj, &pa);
    OBJ_PosGet_C((OBJ*)o.m_handle, &pb);
    vector d = pb - pa;
    MTH_VecBlend_C(&sight, &d, 0.5f, &bl);
    bl.z = 0.0f;
    MTH_VecNormalize_C(&bl, &nrm);
    Enemy_SightSet(nrm, 0.0f);
    *(long*)((char*)FLD(void*, 0x7c) + 0x2e10) = l;
    Enemy_GotoState_Bumped();
}

// NONMATCHING: 83.9% branch sense and return-block layout differ
long RS2_Enemy_libs::Enemy_IsAlwaysLookingAtTarget() {
    SCR2CPP_Context ctx(m_scr);
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c));
    if (mgr->EnemyManager_IsFightingInProgress() != 0) {
        if (Enemy_IsPlayerDetected() != 0) {
            if (*(long*)((char*)FLD(void*, 0x78) + 0x460) == 0) {
                long ty = *(long*)((char*)FLD(void*, 0x78) + 0x20);
                if (ty == 7 || ty == 0x10 || ty == 0x1e || ty == 4 || ty == 0xb) return 1;
                return 0;
            }
        }
    }
    return 0;
}
// NONMATCHING: 83.8% branch layout / pop placement differs
long RS2_Enemy_libs::Enemy_CanUpdateTorsoLookAt() {
    SCR2CPP_Context ctx(m_scr);
    if (lbl_1_bss_100 == SCR_TrackGet_C(1)) return 0;
    if (lbl_1_bss_104 != SCR_TrackGet_C(1)) return 1;
    return 0;
}

long RS2_Enemy_libs::Enemy_DBG_IsDetectedGround_Test(long l, vector a, vector b) {
    SCR2CPP_Context ctx(m_scr);
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    SCR_AddFilter_C(0x90001, l, 0x17, 0, 0);
    if (RAY_CastWorld_C(&a, &b, 0)) return 1;
    return 0;
}

long RS2_Enemy_libs::Enemy_PlayerDistance_Test() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* me = SCR_MainActorGet_C(0);
    if (me == 0) return 0;
    vector ca, db, pa, pb;
    OBJ_PosGet_C(m_obj, &pa);
    ca = pa;
    OBJ_PosGet_C(me, &pb);
    db = pb;
    float dist = MTH_VecDistance_C(&ca, &db);
    if (Enemy_IsMyTargetInFrontOfMe() == 1) {
        if (dist < 20.0f) {
            *(long*)((char*)FLD(void*, 0x78) + 0x60c) = 1;
            return 1;
        }
    } else {
        if (dist < 10.0f) {
            *(long*)((char*)FLD(void*, 0x78) + 0x610) = 1;
            return 1;
        }
    }
    return 0;
}

// NONMATCHING: 98.3% stack slot of ctor temporary and nn local differ
void RS2_Enemy_libs::Enemy_GroundDetection_Test() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* tgt = *(OBJ**)((char*)FLD(void*, 0x78) + 0x854);
    if (tgt != 0) {
        vector q, u, hit, p, nn;
        OBJ_PosGet_C(tgt, &p);
        q = p;
        q.z += 0.1f;
        u = vector(0.0f, 0.0f, -30.0f);
        SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
        SCR_AddFilter_C(0x90001, 0, 0, 0, 0);
        void* o = FLD(void*, 0x78);
        SCR_AddFilter_C(0xb0001, *(long*)((char*)o + 0x2a4), *(long*)((char*)o + 0x2a8), *(long*)((char*)o + 0x2ac), 0);
        if (RAY_CastWorld_C(&q, &u, 0)) {
            RAY_PosGet_C(&hit);
            *(float*)((char*)FLD(void*, 0x78) + 0x1e58) = hit.z;
            RAY_NormalGet_C(&nn);
            *(vector*)((char*)FLD(void*, 0x78) + 0x1e5c) = nn;
            *(long*)((char*)FLD(void*, 0x78) + 0x1e68) = RAY_MatIdGet_C();
        } else if (*(long*)((char*)FLD(void*, 0x78) + 0x1e74) == 0) {
            if (Enemy_DBG_IsDetectedGround(0, q, u) == 0) {
                *(long*)((char*)FLD(void*, 0x78) + 0x1e74) = 1;
                Enemy_ErrorStringAndVector("Enemy_GroundDetection_Test : Ground with ID 0 no found : ", q);
            }
        }
    }
}
