#include "ai2cpp/interfaces.h"

struct ACT;
struct MDF;
struct S_FightEvent;

extern unsigned long lbl_1_bss_18C;

#define FLD_L(p, o) (*(long*)((char*)(p) + (o)))
#define FLD_F(p, o) (*(float*)((char*)(p) + (o)))
#define FLD_P(p, o) (*(void**)((char*)(p) + (o)))

long ACT_CurHasSignal_C(ACT*, long, long);
void* SCR_go_GetNativeObject(SCR*);
void* SCR_go_GetUniverseInit();
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
float TIME_Get_C();
void SCR_AddFilter_C(long, long, long, long, long);
long ACT_CurSignalGet_C(ACT*, long);
void MTH_VecNormalize_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
long RAY_CastWorld_C(MTH_tt_Vector3*, MTH_tt_Vector3*, long);
void OBJ_HorizonGet_C(OBJ*, MTH_tt_Vector3*);
void MTH_VecCrossProduct_C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
float MTH_FloatRand_C(float, float);
float MTH_FloatAbs_C(float);
float SlowMotion_GetRealDT(SCR*, object);
long SCR_TrackGet_C(long);
void* SCR_ObjMe_C();
OBJ* SCR_MainActorGet_C(long);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
void* OBJ_MDFGet_C(OBJ*, long, long);
float MTH_VecDotProduct_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
float MTH_VecAngle_C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
long MTH_FloatNullEpsilon_C(float);
float MTH_FloatMin_C(float, float);
float MTH_FloatLimit_C(float, float, float);
long ACT_LoopItemGet_C(ACT*, long);
long ACT_CurGet_C(ACT*);
long ACT_CurFinished_C(ACT*);

#define ENEMY_MGR() ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD_P(SCR_go_GetUniverseInit(), 0x13e7c)))

#define ACT_CUR() ((ACT*)FLD_P(m_p78, 0x18))
#define ACT_HAS(id, arg) ACT_CurHasSignal_C(ACT_CUR(), (id), (arg))
#define ACT_SIG(id) ACT_CurSignalGet_C(ACT_CUR(), (id))

class FightSpawnPoint_libs {
public:
    void FightSpawnPoint_SendEntrySignal();
};

class RS2_EnemyManager_libs {
public:
    void EnemyManager_StartFighting(long);
    void EnemyManager_StartToCloseArena();
    long EnemyManager_AllowEnemyToRun(object);
    long EnemyManager_IsFightingInProgress();
    long EnemyManager_GetEnemyActiveCount();
    long EnemyManager_IsPlayerShooting();
    long EnemyManager_IsPlayerShockwaving();
    long EnemyManager_IsPlayerEarthquaking();
    long EnemyManager_HasBreakableExploded();
    long EnemyManager_IsFightingBark();
    void EnemyManager_SetFightingBark(long);
};

class RS2_Enemy_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad_0C[0x78 - 0xC];
    void* m_p78;
    void* m_p7c;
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
    virtual void Enemy_GetAnimProjectOnGround();
    virtual long Enemy_IsAnimStanceJumping();
    virtual void Enemy_IsAnimStanceLyingDown();
    virtual void Enemy_GetAnim_UnderImpactEffect();
    virtual void Enemy_GetAnim_RecoverImpactEffect();
    virtual void Enemy_GetAnimLyingOnGroundDeathWaiting();
    virtual void Enemy_GetAnimEntryDefault();
    virtual void Enemy_GetAnimEntry(long);
    virtual void Enemy_HasOneAnimEntry();
    virtual void Enemy_GetAnimFall();
    virtual void Enemy_PlayAnimImpactShotOnGround();
    virtual void Enemy_GetAnimMixShoot();
    virtual void Enemy_GetAnimProtect();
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
    virtual void Enemy_GetParryComponentFromAnim();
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
    virtual void Enemy_CanGoStraigthToPlayer();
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
    virtual void Enemy_DeathVanishUpdate();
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
    virtual void Enemy_IsInCyclingCollision();
    virtual void Enemy_IsMyTargetCantTouchMe();
    virtual void Enemy_IsFlyableDash();
    virtual void Enemy_IsInCriticalState();
    virtual void Enemy_IsInFKFromLift();
    virtual void Enemy_IsInFKRangeForCurrentStance();
    virtual void Enemy_IsFinishKillable();
    virtual void Enemy_GetOpeningGaugeValue();
    virtual void Enemy_GetWaitDurationAfterImpact();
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
    virtual void Enemy_ShouldAttackAgain();
    virtual void Enemy_ShouldRotateWhenAttackAgain();
    virtual void Enemy_ShouldAttackAfterProtect();
    virtual void Enemy_ShouldAttackAfterDodgeBullet();
    virtual void Enemy_ShouldAttackAfterDodgeSlash();
    virtual void Enemy_CanCounterAttack();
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
    virtual void Enemy_ShouldMakePauseBeforeSlash();
    virtual void Enemy_InitPauseBeforeSlash();
    virtual void Enemy_ShouldContinuePauseBeforeSlash();
    virtual void Enemy_ShouldWaitForSpammingReason();
    virtual void Enemy_ShouldMoveBackBeforeNextSlash();
    virtual void Enemy_ShouldWaitBeforeNextSlash();
    virtual void Enemy_ShouldTauntBeforeNextSlash();
    virtual void Enemy_ShouldContinueToMove();
    virtual void Enemy_UpdateMoveDuringSlash(float);
    virtual void Enemy_UpdateMoveDuringBuildUp();
    virtual void Enemy_UpdateMoveDuringAttack();
    virtual void Enemy_UpdateMoveDuringStrongGuardBreaker();
    virtual void Enemy_ProcessComboChange();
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
    virtual void Enemy_GetImpactMixFactor();
    virtual void Enemy_ProcessImpactMix();
    virtual void Enemy_IgnoreTakeDamage();
    virtual void Enemy_ProcessImpactLocation();
    virtual void Enemy_ProcessFriendlyFireReaction();
    virtual void Enemy_ProcessChainCount();
    virtual void Enemy_ProcessDamageComboResult();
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
    virtual void Enemy_GetDeflectPosition();
    virtual void Enemy_Sfx_Deflect();
    virtual void Enemy_Sfx_SetBuffState(long, float);
    virtual void Enemy_Sfx_Buffed();
    virtual void Enemy_Sfx_BuffedStop();
    virtual void Enemy_UpdateAnimWait();
    void Enemy_StartShoot();
    void Enemy_SightSet(vector, float);
    long Enemy_CanDodgeDir(vector, long);
    void Enemy_SetQuadrant(float, float);
    long Enemy_IsPlayerDetected();
    vector Enemy_GetDamageInstigatorLocation();
    void Enemy_ShowLifeBar(long);
    void Enemy_Sfx_LandingSpe();
    void Enemy_Sfx_HitMetal();
    void Enemy_SetMoveQuadrant(float);
    long Enemy_PlayerDistance_Test();
    long Enemy_IsInDangerMode();
    long Enemy_IsActionSlash();
    void Enemy_SetRotationForProjection();
    void Enemy_DetectTargetToWait();
    long Enemy_DetectTargetToTurnAndWaitAnim();
    void Enemy_OS_NotifyAction(long, float);
    void Enemy_OS_UpdateOpeningSystem();
    void Enemy_UpdateNavigationSpeed();
};


// Enemy_SetRotationForImpactLeft__14RS2_Enemy_libsFv
// NONMATCHING: 99.2% stack slot order of pos/temporary vectors
void RS2_Enemy_libs::Enemy_SetRotationForImpactLeft() {
    SCR2CPP_Context ctx(m_scr);
    vector n;
    vector pos;
    OBJ_PosGet_C(m_obj, &pos);
    vector d = Enemy_GetDamageInstigatorLocation() - pos;
    MTH_VecNormalize_C(&d, &n);
    vector c;
    vector up(0.0f, 0.0f, 1.0f);
    MTH_VecCrossProduct_C(&n, &up, &c);
    Enemy_SightSet(c, 0.0f);
}

// Enemy_SetRotationForImpactRight__14RS2_Enemy_libsFv
// NONMATCHING: 99.2% stack slot order of pos/temporary vectors
void RS2_Enemy_libs::Enemy_SetRotationForImpactRight() {
    SCR2CPP_Context ctx(m_scr);
    vector n;
    vector pos;
    OBJ_PosGet_C(m_obj, &pos);
    vector d = Enemy_GetDamageInstigatorLocation() - pos;
    MTH_VecNormalize_C(&d, &n);
    vector c;
    vector up(0.0f, 0.0f, 1.0f);
    MTH_VecCrossProduct_C(&up, &n, &c);
    Enemy_SightSet(c, 0.0f);
}

// Enemy_SetRotationForProjection__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_SetRotationForProjection() {
    SCR2CPP_Context ctx(m_scr);
    long t = FLD_L(FLD_P(this, 0x7c), 0x104);
    switch (t) {
    case 6:
    case 7:
        Enemy_SetRotationForImpactLeft();
        break;
    case 2:
    case 3:
        Enemy_SetRotationForImpactRight();
        break;
    case 4:
    case 5:
        Enemy_SetRotationForImpactBack();
        break;
    default:
        Enemy_SetRotationForImpactFront();
        break;
    }
}

// Enemy_SetMoveQuadrant__14RS2_Enemy_libsFf
void RS2_Enemy_libs::Enemy_SetMoveQuadrant(float f) {
    SCR2CPP_Context ctx(m_scr);
    long q = FLD_L(m_p78, 0x16dc);
    if (q == 1 || q == 4) {
        Enemy_SetQuadrant(f, 0.2f);
    } else {
        Enemy_SetQuadrant(f, -0.2f);
    }
}

// Enemy_SetQuadrant__14RS2_Enemy_libsFff
void RS2_Enemy_libs::Enemy_SetQuadrant(float a, float eps) {
    SCR2CPP_Context ctx(m_scr);
    if (MTH_FloatAbs_C(a) < 0.52359879f + eps) {
        FLD_L(m_p78, 0x16dc) = 1;
    } else if (MTH_FloatAbs_C(a) > 3.14159274f - (0.52359879f + eps)) {
        FLD_L(m_p78, 0x16dc) = 4;
    } else if (a < 0.0f) {
        FLD_L(m_p78, 0x16dc) = 3;
    } else {
        FLD_L(m_p78, 0x16dc) = 2;
    }
}

// Enemy_SetNavigationState__14RS2_Enemy_libsFv
// NONMATCHING: 97.6% branch layout of the 3.5f virtual-call predicate
void RS2_Enemy_libs::Enemy_SetNavigationState() {
    SCR2CPP_Context ctx(m_scr);
    unsigned long track = SCR_TrackGet_C(2);
    if (track == lbl_1_bss_18C) {
        if (FLD_L(m_p78, 0x1d5c) == 1) {
            FLD_L(m_p78, 0xa20) = 2;
        } else {
            FLD_L(m_p78, 0xa20) = 1;
        }
        return;
    } else if (FLD_L(m_p78, 0x1d60) > 0) {
        if (FLD_L(m_p78, 0x1d60) == 1) {
            FLD_L(m_p78, 0xa20) = 1;
        } else {
            FLD_L(m_p78, 0xa20) = 2;
        }
    } else if (FLD_L(m_p78, 0x16dc) == 4) {
        FLD_L(m_p78, 0xa20) = 1;
    } else if ((unsigned long)(FLD_L(m_p78, 0xa20) - 1) <= 1 && Enemy_IsAttacking() == 0 &&
               FLD_F(m_p78, 0x5e0) < 3.5f) {
        FLD_L(m_p78, 0xa20) = 1;
    } else if (FLD_L(m_p78, 0xa20) == 0) {
        if (FLD_F(m_p78, 0x5c0) > FLD_F(m_p78, 0xa28)) {
            FLD_L(m_p78, 0xa20) = 2;
        } else {
            FLD_L(m_p78, 0xa20) = 1;
        }
        if (FLD_L(m_p78, 0xa30) == 0) {
            FLD_F(m_p78, 0xa3c) = 1.0f;
        } else if (FLD_L(m_p78, 0xa20) == 1 && FLD_L(m_p78, 0xa34) == 0) {
            FLD_F(m_p78, 0xa3c) = 0.4f;
        } else {
            FLD_F(m_p78, 0xa3c) = 0.6f;
        }
    } else if (FLD_L(m_p78, 0xa20) == 1) {
        if (FLD_F(m_p78, 0x5c0) > 1.0f + FLD_F(m_p78, 0xa28)) {
            FLD_L(m_p78, 0xa20) = 2;
        } else {
            FLD_L(m_p78, 0xa20) = 1;
        }
    } else {
        if (FLD_F(m_p78, 0x5c0) < FLD_F(m_p78, 0xa28) - 1.0f) {
            FLD_L(m_p78, 0xa20) = 1;
        } else {
            FLD_L(m_p78, 0xa20) = 2;
        }
    }
    switch (FLD_L(m_p78, 0xa34)) {
    case 1:
        FLD_L(m_p78, 0xa20) = 0;
        break;
    case 2:
        if (FLD_L(m_p78, 0xa20) == 2) {
            FLD_L(m_p78, 0xa20) = 1;
        }
        break;
    }
    if (FLD_L(m_p78, 0xa20) == 2) {
        FLD_L(m_p78, 0x1de8) = 1;
    } else {
        FLD_L(m_p78, 0x1de8) = 0;
    }
}


// Enemy_SetMoveSight__14RS2_Enemy_libsF6vector
// NONMATCHING: 98.8% stack slot order of pos/temporaries and fadds operand order
void RS2_Enemy_libs::Enemy_SetMoveSight(vector v) {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C(m_obj, &pos);
    vector other;
    OBJ_PosGet_C(SCR_MainActorGet_C(0), &other);
    vector d = other - pos;
    float dot = MTH_VecDotProduct_C(&d, &v);
    if (dot < -0.78539819f && FLD_L(m_p78, 0x20) != 5 && FLD_L(m_p78, 0x20) != 7) {
        d.z = 0.0f;
        vector t;
        MTH_VecNormalize_C(&d, &t);
        d = t;
    } else {
        d = v;
    }
    vector up(0.0f, 0.0f, 1.0f);
    float ang = MTH_VecAngle_C(&d, &v, &up);
    if (ang > 3.14159274f) {
        ang = ang - 6.28318548f;
    } else if (ang < -3.14159274f) {
        ang = ang + 6.28318548f;
    }
    Enemy_SetMoveQuadrant(ang);
    Enemy_SightSet(d, 10.0f);
}

// Enemy_InformEnemyManagerToStartFighting__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_InformEnemyManagerToStartFighting(long n) {
    SCR2CPP_Context ctx(m_scr);
    ENEMY_MGR()->EnemyManager_StartFighting(n);
}

// Enemy_InformEnemyManagerToCloseArena__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_InformEnemyManagerToCloseArena() {
    SCR2CPP_Context ctx(m_scr);
    ENEMY_MGR()->EnemyManager_StartToCloseArena();
}

// Enemy_InformFightingInProgress__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_InformFightingInProgress() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_p78, 0x20) == 7 && FLD_F(m_p78, 0x1d74) == 0.0f) {
        float r = MTH_FloatRand_C(0.5f, 2.0f);
        FLD_F(m_p78, 0x1d74) = r;
    }
    Enemy_ShowLifeBar(1);
}

// Enemy_ShouldMoveInWait__14RS2_Enemy_libsFv
// NONMATCHING: 98.4% shared return block layout for float range check
long RS2_Enemy_libs::Enemy_ShouldMoveInWait() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_p78, 0x1dcc) != 0) {
        return 0;
    }
    if (!Enemy_IsPlayerDetected()) {
        return 1;
    }
    if (FLD_L(m_p7c, 0x2d9c) == 0) {
        return 0;
    }
    if (FLD_L(m_p78, 0x8e4) == 1) {
        if (FLD_F(m_p78, 0x5e0) > 1.0f) {
            return 1;
        }
        return 0;
    }
    if (FLD_F(m_p78, 0x5c0) < FLD_F(m_p78, 0xa4c) - FLD_F(m_p78, 0xa50) ||
        !(FLD_F(m_p78, 0x5c0) <= FLD_F(m_p78, 0xa54) + FLD_F(m_p78, 0xa58))) {
        return 1;
    }
    return 0;
}

// Enemy_ShouldMoveInAttack__14RS2_Enemy_libsFv
// NONMATCHING: 99.9% return value branch layout
long RS2_Enemy_libs::Enemy_ShouldMoveInAttack() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_F(m_p78, 0x5c0) <= FLD_F(m_p7c, 0x2f58)) {
        return 1;
    }
    return 0;
}

// Enemy_ShouldRun__14RS2_Enemy_libsFf
long RS2_Enemy_libs::Enemy_ShouldRun(float) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_p78, 0x20) == 7) {
        return 0;
    }
    if (Enemy_IsInDangerMode()) {
        return 0;
    }
    if (FLD_L(m_p78, 0x444) == 1) {
        if (FLD_F(m_p78, 0x5c0) > FLD_F(m_p78, 0x44c) || !Enemy_IsAttacking()) {
            return 0;
        }
    }
    float ap = FLD_F(m_p78, 0xa28);
    if (FLD_L(m_p78, 0xa20) == 2) {
        ap = ap - 2.0f;
    }
    if (FLD_F(m_p78, 0x5c0) > ap) {
        object o;
        o.m_handle = (void*)SCR_ObjMe_C();
        if (ENEMY_MGR()->EnemyManager_AllowEnemyToRun(o)) {
            return 1;
        }
    }
    return 0;
}

// Enemy_ShouldTakeCover__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldTakeCover() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_GetDodgeSlashType__14RS2_Enemy_libsFll
long RS2_Enemy_libs::Enemy_GetDodgeSlashType(long, long) {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_CanDodgeDir__14RS2_Enemy_libsF6vectorl
// NONMATCHING: 99.6% stack slot order of temporaries
long RS2_Enemy_libs::Enemy_CanDodgeDir(vector dir, long) {
    SCR2CPP_Context ctx(m_scr);
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    SCR_AddFilter_C(0x90001, 0, 0, 0, 0);
    vector pos;
    OBJ_PosGet_C(m_obj, &pos);
    vector start = pos + vector(0.0f, 0.0f, 0.5f);
    if (RAY_CastWorld_C(&start, &dir, 0)) {
        return 0;
    }
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    SCR_AddFilter_C(0x90001, 0xc, 0, 0, 0);
    vector pos2;
    OBJ_PosGet_C(m_obj, &pos2);
    vector start2 = pos2 + vector(0.0f, 0.0f, 0.5f);
    if (RAY_CastWorld_C(&start2, &dir, 0)) {
        return 0;
    }
    return 1;
}

// Enemy_IsStateAllowProject__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsStateAllowProject() {
    SCR2CPP_Context ctx(m_scr);
    switch (FLD_L(m_p78, 0x20)) {
    case 6: case 10: case 13:
        if ((unsigned long)(FLD_L(m_p78, 0x1f20) - 3) <= 1) {
            return 0;
        }
        return 1;
    case 0: case 2: case 18: case 19: case 23: case 26: case 27:
        return 0;
    default:
        return 1;
    }
}

// Enemy_IsStateAllowParry__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsStateAllowParry() {
    SCR2CPP_Context ctx(m_scr);
    switch (FLD_L(m_p78, 0x20)) {
    case 0: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
    case 10: case 13: case 15: case 17: case 18: case 19: case 23: case 25:
    case 26: case 27: case 31: case 33: case 35: case 38: case 39: case 41:
    case 43: case 45: case 46: case 47:
        return 0;
    default:
        return 1;
    }
}

// Enemy_IsStateAllowReflexParry__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsStateAllowReflexParry() {
    SCR2CPP_Context ctx(m_scr);
    return Enemy_IsStateAllowParry();
}

// Enemy_IsStateAllowDodge__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsStateAllowDodge() {
    SCR2CPP_Context ctx(m_scr);
    return Enemy_IsStateAllowParry();
}

// Enemy_IsDodgeAvailable__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsDodgeAvailable() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_p7c, 0x2e1c) == 0) {
        return 0;
    }
    if (!Enemy_IsStateAllowDodge()) {
        return 0;
    }
    if (Enemy_IsAnimStanceJumping()) {
        return 0;
    }
    if (FLD_L(m_p78, 0x88c) > 0 && FLD_L(m_p7c, 0x2f40) > 0) {
        return 0;
    }
    return 1;
}

// Enemy_IsParryAvailable__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsParryAvailable() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_p7c, 0x2e28) == 0) {
        return 0;
    }
    if (FLD_L(m_p7c, 0x2e1c) == 0) {
        return 0;
    }
    if (FLD_L(m_p7c, 0x2e20) != 0) {
        return 0;
    }
    if (!Enemy_IsStateAllowParry()) {
        return 0;
    }
    if (Enemy_IsAnimStanceJumping()) {
        return 0;
    }
    if (FLD_L(m_p78, 0x88c) > 0 && FLD_L(m_p7c, 0x2f40) > 0) {
        return 0;
    }
    return 1;
}

// Enemy_CanParryHiddenMove__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanParryHiddenMove() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_p7c, 0xc0) == 3) {
        return 0;
    }
    return 1;
}

// Enemy_CanDodge__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanDodge() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_p7c, 0x2d90) == 0 || FLD_L(m_p78, 0x454) == 0) {
        return 0;
    }
    if (FLD_L(m_p78, 0x618) > 0) {
        return 0;
    }
    if (FLD_F(m_p78, 0x5c0) < 6.0f) {
        return 0;
    }
    if (Enemy_IsActionSlash() == 1) {
        return 0;
    }
    if (!Enemy_IsStateAllowDodge()) {
        return 0;
    }
    if (FLD_L(m_p78, 0x8d4) == 2) {
        return 0;
    }
    long v = FLD_L(m_p7c, 0x100);
    if (v == 8) {
        goto r1;
    }
    if (v == 1) {
        goto r1;
    }
    return 0;
r1:
    return 1;
}

// Enemy_CanParryBullet__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanParryBullet() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_CanParrySlash__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanParrySlash() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_p7c, 0x2e28) == 0) {
        return 0;
    }
    if (!Enemy_IsStateAllowParry()) {
        return 0;
    }
    if (FLD_L(m_p7c, 0xb0) < 4) {
        return 1;
    }
    if ((FLD_L(m_p7c, 0x2e28) & FLD_L(m_p7c, 0xac)) != 0) {
        return 1;
    }
    return 0;
}

// Enemy_CanDodgeBullet__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanDodgeBullet() {
    SCR2CPP_Context ctx(m_scr);
    if (!Enemy_IsStateAllowDodge()) {
        return 0;
    }
    if (FLD_L(m_p78, 0x8d4) == 2) {
        return 0;
    }
    return 1;
}

// Enemy_ShouldDodgeBulletOnTakeDamage__14RS2_Enemy_libsFv
// NONMATCHING: 96.4% float accumulator register allocation and dead-store layout
long RS2_Enemy_libs::Enemy_ShouldDodgeBulletOnTakeDamage() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_p7c, 0xa0) != 2) {
        return 0;
    }
    if (FLD_F(m_p78, 0x5c0) < 4.0f) {
        return 0;
    }
    float f = FLD_F(m_p78, 0x494);
    long a4 = FLD_L(m_p7c, 0xa4);
    if (a4 == 5) {
        f = 2.0f;
        float t = TIME_Get_C() - FLD_F(m_p78, 0x484);
        f = 1.0f - MTH_FloatMin_C(t, f) / f;
    } else if (a4 == 6) {
        if (FLD_F(m_p78, 0x8) / FLD_F(m_p78, 0x4) >= FLD_F(m_p78, 0x490)) {
            f = f * f;
        } else {
            f = f * FLD_F(m_p78, 0x498);
        }
        f = FLD_F(m_p78, 0x1724) * FLD_F(m_p78, 0x49c) + f;
    } else {
        return 0;
    }
    if (MTH_FloatRand_C(0.0f, 1.0f) > f) {
        return 0;
    }
    FLD_F(m_p78, 0x1724) = 0.0f;
    if (FLD_L(m_p78, 0x48c) == 5) {
        FLD_L(m_p78, 0x48c) = 4;
        FLD_L(m_p78, 0x464) = 1;
    } else {
        FLD_L(m_p78, 0x48c) = 5;
        FLD_L(m_p78, 0x464) = 2;
    }
    FLD_L(m_p78, 0x488) = 1;
    return 1;
}

// Enemy_ShouldPlayGetAttackTicketAnim__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldPlayGetAttackTicketAnim() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_F(m_p78, 0x5c0) > 2.0f + FLD_F(m_p78, 0xa68)) {
        return 0;
    }
    return FLD_L(m_p7c, 0x2d5c);
}

// Enemy_ShouldPlayRoarAnim__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldPlayRoarAnim() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_ShouldShift__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldShift() {
    SCR2CPP_Context ctx(m_scr);
    long r = 1;
    if (FLD_L(m_p78, 0xa04) == 0 && FLD_L(m_p78, 0xa00) == 0) {
        r = 0;
    }
    return r;
}

// Enemy_ShouldTaunt__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldTaunt() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_p7c, 0x2da0) == 0) {
        return 0;
    }
    if (FLD_F(m_p78, 0x1724) > 1.0f) {
        float t = TIME_Get_C();
        if (3.0f + FLD_F(m_p7c, 0x2ed0) < t) {
            return 1;
        }
    }
    return 0;
}

// Enemy_ShouldReload__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldReload() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_Reload__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Reload() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_ShouldGoInDefenseAfterProtect__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldGoInDefenseAfterProtect() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_Dodge__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Dodge() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_GotoState_Dodge();
}

// Enemy_DetectTargetToTurn__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_DetectTargetToTurn() {
    SCR2CPP_Context ctx(m_scr);
    if (ENEMY_MGR()->EnemyManager_IsFightingInProgress() == 1) {
        return 1;
    }
    ENEMY_MGR()->EnemyManager_GetEnemyActiveCount();
    if (ENEMY_MGR()->EnemyManager_IsPlayerShooting() == 1) {
        return 1;
    }
    if (ENEMY_MGR()->EnemyManager_IsPlayerShockwaving() == 1) {
        return 1;
    }
    if (ENEMY_MGR()->EnemyManager_IsPlayerEarthquaking() == 1) {
        return 1;
    }
    if (ENEMY_MGR()->EnemyManager_HasBreakableExploded() == 1) {
        return 1;
    }
    if (!Enemy_PlayerDistance_Test()) {
        return 0;
    }
    if (Enemy_IsPlayerDetected()) {
        return 1;
    }
    return 0;
}

// Enemy_DetectTargetToWait__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_DetectTargetToWait() {
    SCR2CPP_Context ctx(m_scr);
    if (ENEMY_MGR()->EnemyManager_IsFightingBark() == 0) {
        ENEMY_MGR()->EnemyManager_SetFightingBark(1);
        Enemy_PlayAnimFightingBark();
    }
}

// Enemy_DetectTargetToTurnAndWaitAnim__14RS2_Enemy_libsFv
// NONMATCHING: 99.4% float compare branch sense
long RS2_Enemy_libs::Enemy_DetectTargetToTurnAndWaitAnim() {
    SCR2CPP_Context ctx(m_scr);
    long cur = ACT_CurGet_C((ACT*)FLD_P(m_p78, 0x18));
    if (FLD_F(m_p78, 0x1d4c) <= 0.0f) {
        goto virt;
    }
    if (cur == ACT_LoopItemGet_C((ACT*)FLD_P(m_p78, 0x18), cur)) {
        goto ret1;
    }
    if (ACT_CurFinished_C((ACT*)FLD_P(m_p78, 0x18)) == 1) {
        goto ret1;
    }
virt:
    if (Enemy_DetectTargetToTurn() != 1) {
        return 0;
    }
ret1:
    return 1;
}

// Enemy_WeaponDrawOut__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_WeaponDrawOut() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_WeaponDrawIn__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_WeaponDrawIn() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_ShouldDodgeCrosshair__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldDodgeCrosshair() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_ShouldDodgeBullet__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldDodgeBullet() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_ProcessDodgeOnSlashNotified__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ProcessDodgeOnSlashNotified() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_CanDodge()) {
        return 1;
    }
    return 0;
}

// Enemy_ProcessProtectOnSlashNotified__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ProcessProtectOnSlashNotified() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_UpdateNavigationSpeed__14RS2_Enemy_libsFv
// NONMATCHING: 99.5% float compare branch sense
void RS2_Enemy_libs::Enemy_UpdateNavigationSpeed() {
    SCR2CPP_Context ctx(m_scr);
    object o;
    o.m_handle = m_obj;
    float dt = SlowMotion_GetRealDT(m_scr, o);
    if (FLD_F(m_p78, 0xa38) > 0.0f) {
        FLD_F(m_p78, 0xa38) = FLD_F(m_p78, 0xa38) - dt;
        if (FLD_F(m_p78, 0xa38) <= 0.0f) {
        } else {
            FLD_L(m_p78, 0xa34) = 0;
        }
    } else {
        if (FLD_F(m_p78, 0xa3c) < 1.0f) {
            FLD_F(m_p78, 0xa3c) = dt * FLD_F(m_p78, 0xa40) + FLD_F(m_p78, 0xa3c);
            if (FLD_F(m_p78, 0xa3c) > 1.0f) {
                FLD_F(m_p78, 0xa3c) = 1.0f;
            }
        }
    }
}

// Enemy_OS_UpdateOpeningSystem__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_OS_UpdateOpeningSystem() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_ChooseDodgeDir__14RS2_Enemy_libsFlll
// Enemy_ChooseDodgeDir__14RS2_Enemy_libsFlll
// NONMATCHING: 95.7% loop/this register allocation differs (this in r30 in original)
long RS2_Enemy_libs::Enemy_ChooseDodgeDir(long a, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    long dirs[3];
    dirs[0] = a;
    dirs[1] = b;
    dirs[2] = c;
    for (long i = 0; i < 3; i++) {
        long dir = dirs[i];
        long r = 0;
        switch (dir) {
        case 1: {
            vector h;
            OBJ_HorizonGet_C(m_obj, &h);
            vector n = -h;
            vector s(2.0f * n.x, 2.0f * n.y, 2.0f * n.z);
            r = Enemy_CanDodgeDir(s, 0);
        } break;
        case 2: {
            vector h;
            OBJ_HorizonGet_C(m_obj, &h);
            vector s(2.0f * h.x, 2.0f * h.y, 2.0f * h.z);
            r = Enemy_CanDodgeDir(s, 0);
        } break;
        case 3: {
            vector sight;
            OBJ_SightGet_C(m_obj, &sight);
            vector n = -sight;
            vector s(2.0f * n.x, 2.0f * n.y, 2.0f * n.z);
            r = Enemy_CanDodgeDir(s, 0);
        } break;
        }
        if (r) {
            return dir;
        }
    }
    return 0;
}


// Enemy_OS_NotifyAction__14RS2_Enemy_libsFlf
void RS2_Enemy_libs::Enemy_OS_NotifyAction(long action, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsDead()) {
        return;
    }
    if ((action == 0 || action == 2 || action == 5) && MTH_FloatNullEpsilon_C(FLD_F(m_p7c, 0xd0))) {
        return;
    }
    {
        switch (action) {
        case 0:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1750) * f + FLD_F(m_p78, 0x1734);
            break;
        case 1:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1754) * f + FLD_F(m_p78, 0x1734);
            break;
        case 2:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1758) * f + FLD_F(m_p78, 0x1734);
            break;
        case 3:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x175c) * f + FLD_F(m_p78, 0x1734);
            break;
        case 4:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1760) * f + FLD_F(m_p78, 0x1734);
            break;
        case 5:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1764) * f + FLD_F(m_p78, 0x1734);
            break;
        case 6:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1768) * f + FLD_F(m_p78, 0x1734);
            break;
        case 7:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x176c) * f + FLD_F(m_p78, 0x1734);
            break;
        case 8:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1770) * f + FLD_F(m_p78, 0x1734);
            break;
        case 9:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1774) * f + FLD_F(m_p78, 0x1734);
            break;
        case 10:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1778) * f + FLD_F(m_p78, 0x1734);
            break;
        case 11:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x177c) * f + FLD_F(m_p78, 0x1734);
            FLD_F(m_p78, 0x1790) = TIME_Get_C();
            FLD_L(m_p7c, 0x94) = 1;
            break;
        case 12:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1780) * f + FLD_F(m_p78, 0x1734);
            FLD_F(m_p78, 0x1794) = TIME_Get_C();
            FLD_L(m_p7c, 0x94) = 4;
            break;
        case 14:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1784) * f + FLD_F(m_p78, 0x1734);
            FLD_L(m_p7c, 0x94) = 1;
            break;
        case 15:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x1788) * f + FLD_F(m_p78, 0x1734);
            FLD_L(m_p7c, 0x94) = 4;
            break;
        case 17:
            FLD_F(m_p78, 0x1734) = FLD_F(m_p78, 0x178c) * f + FLD_F(m_p78, 0x1734);
            break;
        case 18:
            FLD_L(m_p7c, 0x94) = 1;
            break;
        case 19:
            FLD_L(m_p7c, 0x94) = 4;
            break;
        case 20:
            FLD_L(m_p7c, 0x94) = 2;
            break;
        }
    }
    FLD_F(m_p78, 0x1734) = MTH_FloatLimit_C(FLD_F(m_p78, 0x1734), 0.0f, 1.0f);
}

// Enemy_ProcessAnimSignal__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessAnimSignal() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_p78, 0x18) == 0) {
        return;
    }
    FLD_L(m_p78, 0x934) = 0;
    if (FLD_L(m_p7c, 0x2f6c) == 1) {
        if (ACT_SIG(0x118) == 0) {
            if (FLD_L(m_p7c, 0x2f30) == 0xe) {
                Enemy_InflictDamageOnMyTarget();
            } else {
                Enemy_InflictSlashDamageOnMyTarget();
            }
        } else if (ACT_HAS(0x118, 0)) {
            if (FLD_L(m_p7c, 0x2f30) == 0xe) {
                Enemy_InflictDamageOnMyTarget();
            } else {
                Enemy_InflictSlashDamageOnMyTarget();
            }
        }
    }
    if (ACT_HAS(0x143, 0xa)) {
        Enemy_WeaponDrawOut();
    }
    if (ACT_HAS(0x143, 0xb)) {
        Enemy_WeaponDrawIn();
    }
    if (ACT_HAS(0x142, 0) && FLD_L(m_p78, 0x1d50) != 0) {
        FightSpawnPoint_libs* fsp = (FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)FLD_P(m_p78, 0x1d50), 0, 0));
        fsp->FightSpawnPoint_SendEntrySignal();
    }
    if (ACT_HAS(0x120, 0)) {
        Enemy_UpdateShootSequence();
        Enemy_StartShoot();
        Enemy_WeaponGunShoot();
    }
    if (FLD_L(m_p7c, 0x2f6c) == 1) {
        if (ACT_HAS(0x120, 1)) {
            FLD_L(m_p78, 0x8a4) = FLD_L(m_p78, 0x84);
            Enemy_UpdateShootSequence();
            Enemy_StartShoot();
            Enemy_WeaponGunShoot();
        }
        if (ACT_HAS(0x120, 2)) {
            FLD_L(m_p78, 0x8a4) = FLD_L(m_p78, 0x58);
            Enemy_UpdateShootSequence();
            Enemy_StartShoot();
            Enemy_WeaponGunShoot();
        }
    }
    if (ACT_HAS(0x122, 0)) {
        FLD_L(m_p78, 0x944) = 1;
    }
    if (ACT_HAS(0x119, 0)) {
        FLD_L(m_p78, 0x934) = 1;
    }
    if (ACT_HAS(0x11a, 0)) {
        FLD_L(m_p7c, 0x2e08) = 1;
    }
    if (ACT_HAS(0x1f7, 0)) {
        FLD_L(m_p78, 0x550) = 1;
        FLD_F(m_p78, 0x554) = TIME_Get_C();
    }
    FLD_L(m_p78, 0x1a6c) = 0;
    FLD_L(m_p78, 0x1a70) = 0;
    FLD_L(m_p78, 0x1a74) = 0;
    if (ACT_SIG(0x11b) == 0) {
        FLD_L(m_p78, 0x1a6c) = 1;
    } else if (ACT_HAS(0x11b, 0)) {
        FLD_L(m_p78, 0x1a6c) = 1;
    }
    if (ACT_SIG(0x11c) == 0) {
        FLD_L(m_p78, 0x1a70) = 1;
    } else if (ACT_HAS(0x11c, 0)) {
        FLD_L(m_p78, 0x1a70) = 1;
    }
    if (ACT_SIG(0x11d) == 0) {
        FLD_L(m_p78, 0x1a74) = 1;
    } else if (ACT_HAS(0x11d, 0)) {
        FLD_L(m_p78, 0x1a74) = 1;
    }
    if (ACT_HAS(0x13b, 7)) {
        if (FLD_L(m_p78, 0x1e18) == 0) {
            FLD_L(m_p78, 0x1e18) = 1;
            Enemy_Sfx_HitMetal();
        }
    } else if (ACT_HAS(0x13b, 4)) {
        if (FLD_L(m_p78, 0x1e18) == 0) {
            FLD_L(m_p78, 0x1e18) = 1;
            Enemy_Sfx_Landing(0.4f);
        }
    } else if (ACT_HAS(0x13b, 5)) {
        if (FLD_L(m_p78, 0x1e18) == 0) {
            FLD_L(m_p78, 0x1e18) = 1;
            Enemy_Sfx_Landing(0.7f);
        }
    } else if (ACT_HAS(0x13b, 6)) {
        if (FLD_L(m_p78, 0x1e18) == 0) {
            FLD_L(m_p78, 0x1e18) = 1;
            Enemy_Sfx_Landing(1.0f);
        }
    } else if (ACT_HAS(0x13b, 10)) {
        if (FLD_L(m_p78, 0x1e18) == 0) {
            FLD_L(m_p78, 0x1e18) = 1;
            Enemy_Sfx_LandingSpe();
        }
    } else if (ACT_HAS(0x13b, 3)) {
        if (FLD_L(m_p78, 0x1e18) == 0) {
            FLD_L(m_p78, 0x1e18) = 1;
            Enemy_Sfx_Landing(0.3f);
        }
    } else if (ACT_HAS(0x13b, 1)) {
        if (FLD_L(m_p78, 0x1e18) == 0) {
            FLD_L(m_p78, 0x1e18) = 1;
            Enemy_Sfx_FootStep(6);
        }
    } else if (ACT_HAS(0x13b, 2)) {
        if (FLD_L(m_p78, 0x1e18) == 0) {
            FLD_L(m_p78, 0x1e18) = 1;
            Enemy_Sfx_FootStep(5);
        }
    } else if (ACT_HAS(0x13b, 8)) {
        if (FLD_L(m_p78, 0x1e18) == 0) {
            FLD_L(m_p78, 0x1e18) = 1;
            Enemy_Sfx_AttackHitGround(1.0f);
        }
    } else if (ACT_HAS(0x13b, 9)) {
        if (FLD_L(m_p78, 0x1e18) == 0) {
            FLD_L(m_p78, 0x1e18) = 1;
            Enemy_Sfx_AttackSlideGround(1, 2.0f);
        }
    } else {
        FLD_L(m_p78, 0x1e18) = 0;
        if (FLD_L(m_p78, 0x8c8) != -1) {
            Enemy_Sfx_AttackSlideGround(0, 1.0f);
        }
    }
}
