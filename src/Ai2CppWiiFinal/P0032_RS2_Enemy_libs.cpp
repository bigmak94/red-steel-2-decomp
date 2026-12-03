#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct S_FightEvent;
struct SCR_tt_Function_;
struct MDF;
struct SKL;
struct ACT;
struct SNK;

vector operator*(const vector& v, float f);
extern unsigned long lbl_1_bss_110;
extern unsigned long lbl_1_bss_130;
extern unsigned long lbl_1_bss_134;
extern unsigned long lbl_1_bss_138;
extern unsigned long lbl_1_bss_13C;
extern unsigned long lbl_1_bss_148;
extern unsigned long lbl_1_bss_14C;
extern unsigned long lbl_1_bss_15C;
extern unsigned long lbl_1_bss_178;
extern unsigned long lbl_1_bss_17C;
extern unsigned long lbl_1_bss_180;
extern unsigned long lbl_1_bss_184;
extern unsigned long lbl_1_bss_1A0;
extern unsigned long lbl_1_bss_1A4;
extern unsigned long lbl_1_bss_1B0;
extern unsigned long lbl_1_bss_1B4;
extern unsigned long lbl_1_bss_1B8;
void GRID_AddCapacityFilter_C(long);
void GRID_ResetCapacityFilters_C();
long GRID_ShortWay_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, long, long, float, long, long, float, long);
long GRID_SmoothWay_C(MTH_tt_Vector3*, long, long);
void MDF_ControlApplySet_C(MDF*, long);
float MTH_FloatBlend_C(float, float, float);
float MTH_FloatLimit_C(float, float, float);
float MTH_FloatMin_C(float, float);
float MTH_VecAngle_C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecBlend_C(MTH_tt_Vector3*, MTH_tt_Vector3*, float, MTH_tt_Vector3*);
float MTH_VecDistance_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecGlobalToLocal_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecLocalToGlobal_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecNormalize_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3*);
long MTH_VecNullToler_C(MTH_tt_Vector3*, float);
long MTH_VecNull_C(MTH_tt_Vector3*);
void MTH_VecSetNormalize_C(MTH_tt_Vector3*);
void OBJ_BankingGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_HorizonGet_C(OBJ*, MTH_tt_Vector3*);
void* OBJ_MDFGet_C(OBJ*, long, long);
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightSet_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void* SCR_MainActorGet_C(long);
long SCR_ObjMe_C();
long SCR_TrackGet_C(long);
void* SCR_go_GetNativeObject(SCR*);
void* SCR_go_GetUniverseInit();
void* SKL_ObjGetByChannel_C(SKL*, long);
float TIME_GetDT_C();
float TIME_Get_C();

class FightCoverPoint_libs {
public:
    long FightCoverPoint_GetCoverType();
    long FightCoverPoint_IsAvailable();
    long FightCoverPoint_IsCoverPonctual();
    void FightCoverPoint_Lock(object o);
    void FightCoverPoint_Release();
};
class FightShootPoint_libs {
public:
    long FightShootPoint_CheckOrientToChoose();
    object FightShootPoint_GetOwner();
    long FightShootPoint_IsAvailable();
    void FightShootPoint_Lock(object o);
    void FightShootPoint_Release();
};
class RS2_EnemyManager_libs {
public:
    vector EnemyManager_GetAttackPosition(object o);
};
class RS2_EnemyPositioningManager_libs {
public:
    vector EPM_GetSlotPos(long l);
};

class RS2_Enemy_libs : public SCR2CPP_BaseModel {
public:
    void Enemy_ResetGridCapacityFilters();
    long Enemy_IsGridCapacityValided(long);
    long Enemy_CanGoStraigthToLocation(vector);
    long Enemy_IsActionGridMove();
    void Enemy_CheckActionMove();
    void Enemy_UpdateLeanDirX();
    void Enemy_UpdateBankingWithLeanDirX();
    long Enemy_IsRotationToTargetOK();
    void Enemy_SetRotationWithSpeed(vector, float);
    void Enemy_SightSet(vector, float);
    void Enemy_SightUpdate();
    void Enemy_InitDir(vector);
    void Enemy_SetRotationToTargetWithSpeed(float);
    void Enemy_SetRotationToTargetInWait();
    vector Enemy_GetDamageInstigatorLocation();
    void Enemy_SetRotationForDeathFront();
    void Enemy_SetRotationForDeathBack();
    void Enemy_ChangeCurrentTrack(SCR_tt_Function_*);
    void Enemy_ErrorString(char*);
    long Enemy_GetGridTag();
    long Enemy_IsAnEnemyInFrontOfMe(float, float);
    long Enemy_IsMyTargetSeeMeFront();
    long Enemy_IsMyTargetSeeMeVeryFront();
    long Enemy_IsPlayerDetected();
    void Enemy_ResetAttack();
    void Enemy_StartAction(SCR_tt_Function_*);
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
    virtual void Enemy_GetAnimProjectOnGround();
    virtual void Enemy_IsAnimStanceJumping();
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
    virtual long Enemy_GetClosestShootPointFromPlayer();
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
    virtual void Enemy_ShouldMoveInWait();
    virtual void Enemy_ShouldMoveInAttack();
    virtual void Enemy_ShouldRun(float);
    virtual long Enemy_ShouldTakeCover();
    virtual void Enemy_GetDodgeSlashType(long, long);
    virtual void Enemy_ChooseDodgeDir(long, long, long);
    virtual void Enemy_IsStateAllowProject();
    virtual void Enemy_IsStateAllowParry();
    virtual void Enemy_IsStateAllowReflexParry();
    virtual void Enemy_IsStateAllowDodge();
    virtual void Enemy_IsDodgeAvailable();
    virtual void Enemy_IsParryAvailable();
    virtual void Enemy_CanParryHiddenMove();
    virtual void Enemy_CanDodge();
    virtual void Enemy_CanParryBullet();
    virtual void Enemy_CanParrySlash();
    virtual void Enemy_CanDodgeBullet();
    virtual void Enemy_ShouldDodgeBulletOnTakeDamage();
    virtual void Enemy_ShouldDodgeCrosshair();
    virtual void Enemy_ShouldDodgeBullet();
    virtual void Enemy_ProcessDodgeOnSlashNotified();
    virtual void Enemy_ProcessProtectOnSlashNotified();
    virtual void Enemy_ShouldPlayGetAttackTicketAnim();
    virtual void Enemy_ShouldPlayRoarAnim();
    virtual void Enemy_ShouldShift();
    virtual void Enemy_ShouldTaunt();
    virtual void Enemy_ShouldReload();
    virtual void Enemy_Reload();
    virtual void Enemy_ShouldGoInDefenseAfterProtect();
    virtual void Enemy_Dodge();
    virtual void Enemy_DetectTargetToTurn();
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
};

void RS2_Enemy_libs::Enemy_GotoState_Inactive() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0, 0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_148);
    MDF_ControlApplySet_C((MDF*)FLD(void*, FLD(void*, this, 0x78), 0x18), 0);
}

void RS2_Enemy_libs::Enemy_GotoState_InitDrones() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_GotoState_LastStanding() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x22, 0x0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_15C);
}

void RS2_Enemy_libs::Enemy_GotoState_Lift() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x11, 0x0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_14C);
}

void RS2_Enemy_libs::Enemy_GotoState_LyingOnGround() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0xa, 0x0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_1B0);
}

void RS2_Enemy_libs::Enemy_GotoState_Move() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0xb, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_130);
}

void RS2_Enemy_libs::Enemy_GotoState_MoveBackFast() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0xc, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_134);
}

void RS2_Enemy_libs::Enemy_GotoState_ProjectOnGround() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0xd, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_1B4);
}

void RS2_Enemy_libs::Enemy_GotoState_Bumped() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x21, 1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_138);
    FLD(long, FLD(void*, this, 0x7c), 0x2e18) = 0;
    FLD(long, FLD(void*, this, 0x7c), 0x2e1c) = 1;
    FLD(long, FLD(void*, this, 0x7c), 0x2e20) = 1;
}

void RS2_Enemy_libs::Enemy_GotoState_ImpactShotOnGround() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x17, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_1A0);
}

void RS2_Enemy_libs::Enemy_GotoState_Protect() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0xe, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_178);
}

void RS2_Enemy_libs::Enemy_GotoState_ProtectBroken() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0xf, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_17C);
}

void RS2_Enemy_libs::Enemy_GotoState_Wait() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x10, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_13C);
}

void RS2_Enemy_libs::Enemy_GotoState_Defense() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x1e, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_180);
}

void RS2_Enemy_libs::Enemy_GotoState_Vanish() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_GotoState_ShootAndRun() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x2a, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_184);
}

void RS2_Enemy_libs::Enemy_GotoState_Cover() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x2c, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_110);
}

// NONMATCHING: 84% local/loop register allocation differs from original
long RS2_Enemy_libs::Enemy_GetClosestShootPointFromPlayer() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* mainObj = (OBJ*)SCR_MainActorGet_C(0);
    vector myPos;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&myPos);
    if (FLD(void*, FLD(void*, this, 0x78), 0x2bc0) == 0) {
        return 0;
    }
    vector p5c;
    OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x2bc0), (MTH_tt_Vector3*)&p5c);
    float bestDist = 2147483648.0f;
    long found = 0;
    long best = 0;
    long i = 0;
    long off = 0;
    while (i < FLD(long, FLD(void*, this, 0x78), 0x2bec)) {
        OBJ* elem = (OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + off, 0x2bc0);
        object owner = ((FightShootPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(elem, 0, 0)))->FightShootPoint_GetOwner();
        long ownerH = (long)owner.m_handle;
        if (ownerH == SCR_ObjMe_C() || ((FightShootPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(elem, 0, 0)))->FightShootPoint_IsAvailable()) {
            vector p44;
            OBJ_PosGet_C(elem, (MTH_tt_Vector3*)&p44);
            float dist = MTH_VecDistance_C((MTH_tt_Vector3*)&myPos, (MTH_tt_Vector3*)&p44);
            if (dist < bestDist) {
                if (((FightShootPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(elem, 0, 0)))->FightShootPoint_CheckOrientToChoose()) {
                    vector p20;
                    OBJ_PosGet_C(elem, (MTH_tt_Vector3*)&p20);
                    vector p2c;
                    OBJ_PosGet_C(mainObj, (MTH_tt_Vector3*)&p2c);
                    vector v38 = p2c - p20;
                    vector v50;
                    v50 = v38;
                    vector v14;
                    MTH_VecGlobalToLocal_C(elem, (MTH_tt_Vector3*)&v50, (MTH_tt_Vector3*)&v14);
                    v50 = v14;
                    if (v50.x > 0.0f) {
                        bestDist = dist;
                        best = i;
                        found = 1;
                    }
                } else {
                    if (!found) {
                        bestDist = dist;
                        best = i;
                    }
                }
            }
        }
        i++;
        off += 4;
    }
    if (FLD(long, FLD(void*, this, 0x78), 0x2bf0) == best) {
        return best;
    }
    if (((FightShootPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + best * 4, 0x2bc0), 0, 0)))->FightShootPoint_IsAvailable() == 0) {
        return best;
    }
    if (FLD(long, FLD(void*, this, 0x78), 0x2bf0) != -1) {
        object owner2 = ((FightShootPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + FLD(long, FLD(void*, this, 0x78), 0x2bf0) * 4, 0x2bc0), 0, 0)))->FightShootPoint_GetOwner();
        if ((long)owner2.m_handle == SCR_ObjMe_C()) {
            ((FightShootPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + FLD(long, FLD(void*, this, 0x78), 0x2bf0) * 4, 0x2bc0), 0, 0)))->FightShootPoint_Release();
        }
    }
    object me;
    me.m_handle = (void*)SCR_ObjMe_C();
    ((FightShootPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + best * 4, 0x2bc0), 0, 0)))->FightShootPoint_Lock(me);
    return best;
}

// NONMATCHING: 96% stack slot and register order of locals differ
void RS2_Enemy_libs::Enemy_GetClosestCoverPosition() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* mainObj = (OBJ*)SCR_MainActorGet_C(0);
    vector mainPos;
    OBJ_PosGet_C(mainObj, (MTH_tt_Vector3*)&mainPos);
    vector c0;
    if (FLD(void*, FLD(void*, this, 0x78), 0x5d0) != 0) {
        vector t9c;
        OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x5d0), (MTH_tt_Vector3*)&t9c);
        c0 = t9c;
    } else {
        vector t90;
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&t90);
        c0 = t90;
    }
    float bestDist = 2147483648.0f;
    long best = -1;
    if (FLD(long, FLD(void*, this, 0x78), 0x2bfc) != 0) {
        return;
    }
    FLD(long, FLD(void*, this, 0x78), 0x2c04) = 0;
    long off = 0;
    long i = 0;
    float zero = 0.0f;
    while (i < FLD(long, FLD(void*, this, 0x78), 0x2be8)) {
        void* mdf = OBJ_MDFGet_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + off, 0x2b98), 0, 0);
        if (mdf != 0) {
            vector p84;
            OBJ_PosGet_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + off, 0x2b98), (MTH_tt_Vector3*)&p84);
            float dist = MTH_VecDistance_C((MTH_tt_Vector3*)&c0, (MTH_tt_Vector3*)&p84);
            vector p6c;
            OBJ_PosGet_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + off, 0x2b98), (MTH_tt_Vector3*)&p6c);
            vector p78v = mainPos - p6c;
            vector pb4;
            pb4 = p78v;
            vector p60;
            MTH_VecGlobalToLocal_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + off, 0x2b98), (MTH_tt_Vector3*)&pb4, (MTH_tt_Vector3*)&p60);
            pb4 = p60;
            if (pb4.x > zero) {
                if (((FightCoverPoint_libs*)SCR_go_GetNativeObject((SCR*)mdf))->FightCoverPoint_IsAvailable() != 0) {
                    if (dist < bestDist) {
                        best = i;
                        bestDist = dist;
                    }
                }
            }
        }
        i++;
        off += 4;
    }
    if (best != -1) {
        FLD(long, FLD(void*, this, 0x78), 0x2c04) = 1;
        off = best * 4;
        vector v54;
        OBJ_PosGet_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + off, 0x2b98), (MTH_tt_Vector3*)&v54);
        vector vcc;
        vcc = v54;
        FLD(void*, FLD(void*, this, 0x78), 0x2bfc) = OBJ_MDFGet_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + off, 0x2b98), 0, 0);
        if (FLD(void*, FLD(void*, this, 0x78), 0x2bfc) != 0) {
            object me;
            me.m_handle = (void*)SCR_ObjMe_C();
            ((FightCoverPoint_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, FLD(void*, this, 0x78), 0x2bfc)))->FightCoverPoint_Lock(me);
            FLD(long, FLD(void*, this, 0x78), 0x2c00) = ((FightCoverPoint_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, FLD(void*, this, 0x78), 0x2bfc)))->FightCoverPoint_GetCoverType();
            if (((FightCoverPoint_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, FLD(void*, this, 0x78), 0x2bfc)))->FightCoverPoint_IsCoverPonctual() == 0) {
                vector v24;
                OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&v24);
                vector v30;
                OBJ_PosGet_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + off, 0x2b98), (MTH_tt_Vector3*)&v30);
                vector v3c = v30 - v24;
                vector v48;
                MTH_VecGlobalToLocal_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + off, 0x2b98), (MTH_tt_Vector3*)&v3c, (MTH_tt_Vector3*)&v48);
                vector va8;
                va8 = v48;
                va8.x = 0.0f;
                va8.z = 0.0f;
                vector v18;
                MTH_VecLocalToGlobal_C((OBJ*)FLD(void*, (char*)FLD(void*, this, 0x78) + off, 0x2b98), (MTH_tt_Vector3*)&va8, (MTH_tt_Vector3*)&v18);
                vcc -= v18;
            }
            FLD(vector, FLD(void*, this, 0x78), 0x2c08) = vcc;
        }
    } else {
        if (FLD(void*, FLD(void*, this, 0x78), 0x2bfc) != 0) {
            ((FightCoverPoint_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, FLD(void*, this, 0x78), 0x2bfc)))->FightCoverPoint_Release();
            FLD(void*, FLD(void*, this, 0x78), 0x2bfc) = 0;
        }
        vector zc(0.0f, 0.0f, 0.0f);
        FLD(vector, FLD(void*, this, 0x78), 0x2c08) = zc;
    }
}

void RS2_Enemy_libs::Enemy_ResetGridCapacityFilters() {
    SCR2CPP_Context ctx(m_scr);
    GRID_ResetCapacityFilters_C();
    GRID_AddCapacityFilter_C(1);
    GRID_AddCapacityFilter_C(10);
    GRID_AddCapacityFilter_C(8);
    if (FLD(long, FLD(void*, this, 0x7c), 0x2dd8) == 0) {
        GRID_AddCapacityFilter_C(9);
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0x2ddc) == 0) {
        for (long i = 2; i < 8; i++) {
            if (i != Enemy_GetGridTag()) {
                GRID_AddCapacityFilter_C(i);
            }
        }
    }
}

long RS2_Enemy_libs::Enemy_IsGridCapacityValided(long n) {
    SCR2CPP_Context ctx(m_scr);
    if (n <= 0 || (FLD(long, FLD(void*, this, 0x7c), 0x2dd8) == 1 && n == 9) ||
        (FLD(long, FLD(void*, this, 0x7c), 0x2ddc) == 1 && (unsigned long)(n - 2) <= 5)) {
        return 1;
    }
    return 0;
}

long RS2_Enemy_libs::Enemy_CanGoStraigth(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x78), 0x1e80) = f;
    if (FLD(long, FLD(void*, this, 0x78), 0x1e7c) == 1) {
        if (!Enemy_IsAnEnemyInFrontOfMe(MTH_FloatMin_C(FLD(float, FLD(void*, this, 0x78), 0x5c0), 7.0f), 2.0f)) {
            return 1;
        }
    }
    return 0;
}

long RS2_Enemy_libs::Enemy_CanGoStraigthToPlayer() {
    SCR2CPP_Context ctx(m_scr);
    return Enemy_CanGoStraigth(-1.0f);
}

// NONMATCHING: 99% branch layout of early-return differs
long RS2_Enemy_libs::Enemy_CanGoStraigthToLocation(vector dest) {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ResetGridCapacityFilters();
    vector pos;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    FLD(long, FLD(void*, this, 0x78), 0xa7c) = GRID_ShortWay_C(m_obj, (MTH_tt_Vector3*)((char*)FLD(void*, this, 0x78) + 0xa80), (MTH_tt_Vector3*)&pos, (MTH_tt_Vector3*)&dest, 0, 4, 128.0f, 0x80, 0x80, 0.5f, 0);
    if (FLD(long, FLD(void*, this, 0x78), 0xa7c) <= 0) {
        return 0;
    }
    FLD(long, FLD(void*, this, 0x78), 0xa7c) = GRID_SmoothWay_C((MTH_tt_Vector3*)((char*)FLD(void*, this, 0x78) + 0xa80), FLD(long, FLD(void*, this, 0x78), 0xa7c), 0);
    if (FLD(long, FLD(void*, this, 0x78), 0xa7c) != 0) {
        return 0;
    }
    return 1;
}

long RS2_Enemy_libs::Enemy_IsActionGridMove() {
    SCR2CPP_Context ctx(m_scr);
    unsigned long t = SCR_TrackGet_C(1);
    if (t == lbl_1_bss_1B8) {
        return 1;
    }
    return 0;
}

void RS2_Enemy_libs::Enemy_CheckActionMove() {
    SCR2CPP_Context ctx(m_scr);
    if (!Enemy_IsActionGridMove()) {
        FLD(long, FLD(void*, this, 0x78), 0x16ac) = 1;
        FLD(long, FLD(void*, this, 0x78), 0x16b4) = 0;
        FLD(float, FLD(void*, this, 0x78), 0x55c) = 0.0f;
        FLD(long, FLD(void*, this, 0x78), 0x16dc) = -1;
        Enemy_StartAction((SCR_tt_Function_*)lbl_1_bss_1B8);
        return;
    }
}

void RS2_Enemy_libs::Enemy_StartAction_Move() {
    SCR2CPP_Context ctx(m_scr);
    float a = FLD(float, FLD(void*, this, 0x78), 0x5c0);
    float b = FLD(float, FLD(void*, this, 0x78), 0xa4c);
    if (a < b) {
        FLD(float, FLD(void*, this, 0x78), 0xa44) = b;
    } else if (a > FLD(float, FLD(void*, this, 0x78), 0xa54)) {
        FLD(float, FLD(void*, this, 0x78), 0xa44) = FLD(float, FLD(void*, this, 0x78), 0xa54);
    } else {
        FLD(float, FLD(void*, this, 0x78), 0xa44) = a;
    }
    FLD(float, FLD(void*, this, 0x78), 0xa2c) = TIME_Get_C();
    FLD(long, FLD(void*, this, 0x78), 0x16b4) = 0;
    Enemy_CheckActionMove();
}

void RS2_Enemy_libs::Enemy_GoalUpdate() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsAttacking()) {
        Enemy_ResetAttack();
    }
    FLD(long, FLD(void*, this, 0x78), 0x8d8) = 0;
    Enemy_GotoState_Wait();
}

// NONMATCHING: 99% stack slot order of temporaries differs
void RS2_Enemy_libs::Enemy_SetTargetInfo() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    vector v2c;
    vector v14;
    FLD(float, FLD(void*, this, 0x78), 0x5f0) = FLD(float, FLD(void*, this, 0x78), 0x5e0);
    FLD(vector, FLD(void*, this, 0x78), 0x5a0) = FLD(vector, FLD(void*, this, 0x78), 0x5b4);
    FLD(vector, FLD(void*, this, 0x78), 0x5b4) = vector(0.0f, 0.0f, 0.0f);
    FLD(void*, FLD(void*, this, 0x78), 0x598) = SCR_MainActorGet_C(0);
    if (MTH_VecNull_C((MTH_tt_Vector3*)&FLD(vector, FLD(void*, this, 0x78), 0x5c4)) == 0) {
        FLD(vector, FLD(void*, this, 0x78), 0x5b4) = FLD(vector, FLD(void*, this, 0x78), 0x5c4);
        FLD(vector, FLD(void*, this, 0x78), 0x1d98) = FLD(vector, FLD(void*, this, 0x78), 0x5b4);
    } else if (FLD(void*, FLD(void*, this, 0x78), 0x598) != 0) {
        FLD(void*, FLD(void*, this, 0x78), 0x59c) = OBJ_MDFGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x598), 0, 0);
        OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x598), (MTH_tt_Vector3*)&pos);
        FLD(vector, FLD(void*, this, 0x78), 0x5b4) = pos;
        void* mdf = OBJ_MDFGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x598), 6, 0);
        if (mdf != 0) {
            OBJ_PosGet_C((OBJ*)SKL_ObjGetByChannel_C((SKL*)mdf, 1), (MTH_tt_Vector3*)&v2c);
            FLD(vector, FLD(void*, this, 0x78), 0x1d98) = v2c;
        } else {
            FLD(vector, FLD(void*, this, 0x78), 0x1d98) = FLD(vector, FLD(void*, this, 0x78), 0x5b4);
        }
    }
    if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&FLD(vector, FLD(void*, this, 0x78), 0x5b4)) == 0) {
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&v14);
        vector v20 = FLD(vector, FLD(void*, this, 0x78), 0x5b4) - v14;
        if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&v20) == 0) {
            vector v8;
            OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&v8);
            FLD(float, FLD(void*, this, 0x78), 0x5c0) = MTH_VecDistance_C((MTH_tt_Vector3*)&FLD(vector, FLD(void*, this, 0x78), 0x5b4), (MTH_tt_Vector3*)&v8);
            goto done;
        }
    }
    FLD(float, FLD(void*, this, 0x78), 0x5c0) = 0.0f;
done:;
}

// NONMATCHING: 92% extra temporaries: frame size 0x110 vs 0x100
void RS2_Enemy_libs::Enemy_SetToMoveInfo() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    FLD(vector, FLD(void*, this, 0x78), 0x5d4) = pos;
    if (MTH_VecNull_C((MTH_tt_Vector3*)&FLD(vector, FLD(void*, this, 0x78), 0x5e4)) == 0) {
        FLD(vector, FLD(void*, this, 0x78), 0x5d4) = FLD(vector, FLD(void*, this, 0x78), 0x5e4);
    } else if (FLD(long, FLD(void*, this, 0x78), 0x2b90) != 0 && Enemy_ShouldTakeCover()) {
        Enemy_GetClosestCoverPosition();
        if (FLD(long, FLD(void*, this, 0x78), 0x2bfc) != 0) {
            FLD(vector, FLD(void*, this, 0x78), 0x5d4) = FLD(vector, FLD(void*, this, 0x78), 0x2c08);
        }
    } else if (FLD(long, FLD(void*, this, 0x78), 0x2b90) != 0) {
        if (FLD(long, FLD(void*, this, 0x78), 0x2bfc) != 0) {
            ((FightCoverPoint_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, FLD(void*, this, 0x78), 0x2bfc)))->FightCoverPoint_Release();
            FLD(long, FLD(void*, this, 0x78), 0x2bfc) = 0;
            FLD(long, FLD(void*, this, 0x78), 0x2c04) = 0;
        }
        long idx = Enemy_GetClosestShootPointFromPlayer();
        if (FLD(void*, (char*)FLD(void*, this, 0x78) + idx * 4, 0x2bc0) != 0) {
            FLD(void*, FLD(void*, this, 0x78), 0x5d0) = FLD(void*, (char*)FLD(void*, this, 0x78) + idx * 4, 0x2bc0);
            vector cc;
            OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x5d0), (MTH_tt_Vector3*)&cc);
            FLD(vector, FLD(void*, this, 0x78), 0x5d4) = cc;
        }
    } else {
        if (FLD(long, FLD(void*, this, 0x78), 0x2bfc) != 0) {
            ((FightCoverPoint_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, FLD(void*, this, 0x78), 0x2bfc)))->FightCoverPoint_Release();
            FLD(long, FLD(void*, this, 0x78), 0x2bfc) = 0;
            FLD(long, FLD(void*, this, 0x78), 0x2c04) = 0;
        }
        if (Enemy_IsAttacking() == 1) {
            object me;
            me.m_handle = (void*)SCR_ObjMe_C();
            void* univ = SCR_go_GetUniverseInit();
            vector ap = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, univ, 0x13e7c)))->EnemyManager_GetAttackPosition(me);
            FLD(vector, FLD(void*, this, 0x78), 0x5d4) = ap;
        } else if (FLD(long, FLD(void*, this, 0x78), 0x8e4) == 1) {
            long k = FLD(long, FLD(void*, this, 0x78), 0x16f0);
            if (k >= 0) {
                void* epm = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_1A4, 0, 0));
                vector slot = ((RS2_EnemyPositioningManager_libs*)epm)->EPM_GetSlotPos(k);
                FLD(vector, FLD(void*, this, 0x78), 0x5d4) = slot;
            }
        } else {
            if (Enemy_IsPlayerDetected() != 0 && 0.0f != FLD(float, FLD(void*, this, 0x78), 0xa44)) {
                if (Enemy_IsMyTargetSeeMeVeryFront() == 1) {
                    vector p90;
                    OBJ_PosGet_C((OBJ*)SCR_MainActorGet_C(0), (MTH_tt_Vector3*)&p90);
                    vector p9c;
                    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p9c);
                    vector e4 = p9c - p90;
                    e4.z = 0.0f;
                    if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&e4) == 0) {
                        vector v78;
                        MTH_VecNormalize_C((MTH_tt_Vector3*)&e4, (MTH_tt_Vector3*)&v78);
                        e4 = v78 * FLD(float, FLD(void*, this, 0x78), 0xa44);
                    }
                    vector v6c = FLD(vector, FLD(void*, this, 0x78), 0x5b4) + e4;
                    FLD(vector, FLD(void*, this, 0x78), 0x5d4) = v6c;
                } else {
                    if (FLD(float, FLD(void*, this, 0x78), 0x5c0) > FLD(float, FLD(void*, this, 0x78), 0xa44)) {
                        vector p54;
                        OBJ_SightGet_C((OBJ*)SCR_MainActorGet_C(0), (MTH_tt_Vector3*)&p54);
                        vector e4 = p54 * FLD(float, FLD(void*, this, 0x78), 0xa44);
                        if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&e4) == 0) {
                            vector v3c;
                            MTH_VecNormalize_C((MTH_tt_Vector3*)&e4, (MTH_tt_Vector3*)&v3c);
                            e4 = v3c * FLD(float, FLD(void*, this, 0x78), 0xa44);
                        }
                        vector v30 = FLD(vector, FLD(void*, this, 0x78), 0x5b4) + e4;
                        FLD(vector, FLD(void*, this, 0x78), 0x5d4) = v30;
                    }
                }
            } else {
                FLD(vector, FLD(void*, this, 0x78), 0x5d4) = FLD(vector, FLD(void*, this, 0x78), 0x5b4);
            }
        }
    }
    vector p18;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p18);
    vector p24 = FLD(vector, FLD(void*, this, 0x78), 0x5d4) - p18;
    if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&p24) == 0) {
        vector pc;
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pc);
        FLD(float, FLD(void*, this, 0x78), 0x5e0) = MTH_VecDistance_C((MTH_tt_Vector3*)&FLD(vector, FLD(void*, this, 0x78), 0x5d4), (MTH_tt_Vector3*)&pc);
    } else {
        FLD(float, FLD(void*, this, 0x78), 0x5e0) = 0.0f;
    }
}

void RS2_Enemy_libs::Enemy_SetMainInfo() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_SetTargetInfo();
    Enemy_SetToMoveInfo();
    if (!Enemy_IsMyTargetSeeMeFront()) {
        FLD(float, FLD(void*, this, 0x7c), 0x2eec) = TIME_Get_C();
    }
}

void RS2_Enemy_libs::Enemy_UpdateLeanDirX() {
    SCR2CPP_Context ctx(m_scr);
    float f = 0.0f;
    if (FLD(long, FLD(void*, this, 0x78), 0x1de8) == 1) {
        if (MTH_VecNull_C((MTH_tt_Vector3*)&FLD(vector, FLD(void*, this, 0x78), 0x16c4)) == 0) {
            vector s;
            vector up(0.0f, 0.0f, 1.0f);
            MTH_tt_Vector3* sp = (MTH_tt_Vector3*)&FLD(vector, FLD(void*, this, 0x78), 0x16c4);
            OBJ_SightGet_C(m_obj, (MTH_tt_Vector3*)&s);
            float ang = MTH_VecAngle_C((MTH_tt_Vector3*)&s, sp, (MTH_tt_Vector3*)&up);
            f = MTH_FloatLimit_C(ang, -0.3f, 0.3f) / 0.3f;
        }
    }
    FLD(float, FLD(void*, this, 0x78), 0x1de4) = MTH_FloatBlend_C(FLD(float, FLD(void*, this, 0x78), 0x1de4), f, 0.3f);
}

void RS2_Enemy_libs::Enemy_UpdateBankingWithLeanDirX() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(float, FLD(void*, this, 0x78), 0x1de4) != 0.0f) {
        vector h;
        vector horizon;
        vector n;
        vector bank;
        vector n2;
        vector sight;
        OBJ_HorizonGet_C(m_obj, (MTH_tt_Vector3*)&horizon);
        h = horizon;
        h.z = 0.0f;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&h, (MTH_tt_Vector3*)&n);
        h = n;
        float k = -0.2f * FLD(float, FLD(void*, this, 0x78), 0x1de4);
        h.x *= k;
        h.y *= k;
        h.z *= k;
        OBJ_BankingGet_C(m_obj, (MTH_tt_Vector3*)&bank);
        h.x += bank.x;
        h.y += bank.y;
        h.z += bank.z;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&h, (MTH_tt_Vector3*)&n2);
        h = n2;
        OBJ_SightGet_C(m_obj, (MTH_tt_Vector3*)&sight);
        OBJ_SightSet_C(m_obj, (MTH_tt_Vector3*)&sight, (MTH_tt_Vector3*)&h);
    }
    FLD(long, FLD(void*, this, 0x78), 0x1de8) = 0;
}

// NONMATCHING: 99% stack slot order of temporaries differs
long RS2_Enemy_libs::Enemy_IsRotationToTargetOK() {
    SCR2CPP_Context ctx(m_scr);
    vector n;
    vector pos;
    vector sight;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    n = FLD(vector, FLD(void*, this, 0x78), 0x5b4) - pos;
    MTH_VecSetNormalize_C((MTH_tt_Vector3*)&n);
    OBJ_SightGet_C(m_obj, (MTH_tt_Vector3*)&sight);
    n -= sight;
    n.z = 0.0f;
    return MTH_VecNullToler_C((MTH_tt_Vector3*)&n, 0.1f);
}

void RS2_Enemy_libs::Enemy_SetRotationWithSpeed(vector target, float speed) {
    SCR2CPP_Context ctx(m_scr);
    vector v;
    vector b;
    vector sight;
    if (speed > 0.0f) {
        float t = speed * TIME_GetDT_C();
        OBJ_SightGet_C(m_obj, (MTH_tt_Vector3*)&sight);
        MTH_VecBlend_C((MTH_tt_Vector3*)&sight, (MTH_tt_Vector3*)&target, t, (MTH_tt_Vector3*)&b);
        v = b;
    } else {
        v = target;
    }
    v.z = 0.0f;
    MTH_VecSetNormalize_C((MTH_tt_Vector3*)&v);
    vector up(0.0f, 0.0f, 1.0f);
    OBJ_SightSet_C(m_obj, (MTH_tt_Vector3*)&v, (MTH_tt_Vector3*)&up);
}

void RS2_Enemy_libs::Enemy_SightSet(vector v, float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(vector, FLD(void*, this, 0x78), 0x16c4) = v;
    FLD(float, FLD(void*, this, 0x78), 0x16d0) = f;
}

void RS2_Enemy_libs::Enemy_SightUpdate() {
    SCR2CPP_Context ctx(m_scr);
    if (!MTH_VecNull_C((MTH_tt_Vector3*)&FLD(vector, FLD(void*, this, 0x78), 0x16c4))) {
        Enemy_SetRotationWithSpeed(FLD(vector, FLD(void*, this, 0x78), 0x16c4), FLD(float, FLD(void*, this, 0x78), 0x16d0));
        FLD(vector, FLD(void*, this, 0x78), 0x16c4) = vector(0.0f, 0.0f, 0.0f);
    }
}

void RS2_Enemy_libs::Enemy_InitDir(vector dir) {
    SCR2CPP_Context ctx(m_scr);
    vector up(0.0f, 0.0f, 1.0f);
    OBJ_SightSet_C(m_obj, &dir, &up);
    Enemy_SightSet(dir, 0.0f);
    FLD(vector, FLD(void*, this, 0x78), 0x16b8) = dir;
}

// NONMATCHING: 99% stack slot order of temporaries differs
void RS2_Enemy_libs::Enemy_SetRotationToTargetWithSpeed(float f) {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    Enemy_SetRotationWithSpeed(FLD(vector, FLD(void*, this, 0x78), 0x5b4) - pos, f);
}

void RS2_Enemy_libs::Enemy_SetRotationToTarget() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_SetRotationToTargetWithSpeed(5.0f);
}

void RS2_Enemy_libs::Enemy_SetRotationToTargetInWait() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_SetRotationToTargetWithSpeed(0.5f);
}

void RS2_Enemy_libs::Enemy_SetRotationForProtect() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_SetRotationToTargetWithSpeed(0.0f);
}

void RS2_Enemy_libs::Enemy_SetRotationForAttack() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_SetRotationToTargetWithSpeed(5.0f);
}

void RS2_Enemy_libs::Enemy_SetRotationForStrongGuardBreaker() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_SetRotationToTargetWithSpeed(15.0f);
}

// NONMATCHING: 81% return-slot copy (NRVO) layout differs
vector RS2_Enemy_libs::Enemy_GetDamageInstigatorLocation() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(void*, FLD(void*, this, 0x7c), 0x98) != 0) {
        vector res;
        OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x7c), 0x98), (MTH_tt_Vector3*)&res);
        return res;
    }
    Enemy_ErrorString("--- ERROR in Enemy DmgCtx --- m_stLastDamageIn.oInstigator is Unknowed, Check it !!! ---------------------------");
    return FLD(vector, FLD(void*, this, 0x78), 0x5b4);
}

// NONMATCHING: 99% stack slot order of vector temporaries differs
void RS2_Enemy_libs::Enemy_SetRotationForDeathFront() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    Enemy_SightSet(Enemy_GetDamageInstigatorLocation() - pos, 0.0f);
}

// NONMATCHING: 99% stack slot order of vector temporaries differs
void RS2_Enemy_libs::Enemy_SetRotationForDeathBack() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    Enemy_SightSet(pos - Enemy_GetDamageInstigatorLocation(), 0.0f);
}

// NONMATCHING: 99% stack slot order of vector temporaries differs
void RS2_Enemy_libs::Enemy_SetRotationForImpact() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    Enemy_SightSet(Enemy_GetDamageInstigatorLocation() - pos, 0.0f);
}

// NONMATCHING: 99% stack slot order of vector temporaries differs
void RS2_Enemy_libs::Enemy_SetRotationForImpactFront() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    Enemy_SightSet(Enemy_GetDamageInstigatorLocation() - pos, 0.0f);
}

// NONMATCHING: 99% stack slot order of vector temporaries differs
void RS2_Enemy_libs::Enemy_SetRotationForImpactBack() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    Enemy_SightSet(pos - Enemy_GetDamageInstigatorLocation(), 0.0f);
}
