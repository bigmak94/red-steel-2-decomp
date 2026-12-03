#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

void* SCR_go_GetUniverseInit();
object lbl_1_bss_220;  // constructed by this unit's static initializer (fn_1_47318)
#define lbl_1_bss_220 (*(void**)&lbl_1_bss_220)
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
vector operator*(const vector& v, float f);
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_ObjMe_C();
float TIME_Get_C();
float MTH_FloatRand_C(float a, float b);
long MTH_IntRand_C(long a, long b);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_HorizonGet_C(OBJ* obj, MTH_tt_Vector3* out);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
struct MDF;
OBJ* MDF_OwnerGet_C(MDF* m);
extern char lbl_1_bss_1F0[];
struct MTH_tt_Curve;
float MTH_FloatCurve_C(MTH_tt_Curve* c, float t);
void OBJ_PosSetDyn_C(OBJ* o, MTH_tt_Vector3* v);
class RS2_PlayerController_libs {
public:
    MDF* PC_GetCamera();
};

class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsNewAttackLaunchingMustBeAvoided();
    long EnemyManager_AllowEnemyToSlash(object o);
    void EnemyManager_SetMostDangerousEnemy(object o);
    long EnemyManager_IsAnEnemyInThatDirection(object, vector, float, float);
    long EnemyManager_IsAnEnemyInFrontOfMe(object, float, float);
    long EnemyManager_IsAnEnemyInMyBack(object, float, float);
};

struct MDF;
struct SCR_tt_Trigger_;
struct S_DamageContext;
struct S_FightEvent;

struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
SCR_tt_Signal_ SCR_CreateSignal(SCR*, char*, long (*)(void*, ViD_tt_Stock_&));
long SCR_CBAdd_C(SCR*, long, SCR_tt_Signal_*);
void* OBJ_MDFGet_C(OBJ*, long, long);
struct SKL;
long SKL_ObjGetByChannel_C(SKL*, long);
void MDF_ControlApplySet_C(MDF*, long);
class RS2_SfxManager_libs {
public:
    long SfxManager_Fx_GetImpactSfxType(long, long);
    void SfxManager_SlowMotion_SetType(long);
    long SfxManager_Fx_GetId(object, long, object);
    long SfxManager_Fx_GetFreeId(object, long, object);
    void SfxManager_Fx_SetId_Play(object, long);
    void SfxManager_Fx_SetId_Stop(object, long);
    void SfxManager_Fx_SetId_Free(object, long);
    void SfxManager_Fx_Fire_AtPosition(object, long, object, vector, vector, vector);
    long SfxManager_Fx_Launch(object, long, object, long, object, vector, vector, vector, vector, long, float, float, long);
};
long MTH_FloatNullEpsilon_C(float);
long COLOR_SetRGBA_C(long, long, long, long);
OBJ* SCR_MainActorGet_C(long);
void* PawnPlr_GetController_dummy();
long MTH_VecNullEpsilon_C(MTH_tt_Vector3*);
void MTH_VecNormalize_C(MTH_tt_Vector3*, MTH_tt_Vector3*);

class RS2_Pawn_libs {
public:
    void Pawn_Component_PlaySound(long, long, object);
};
void MTH_VecGlobalToLocal_C(void*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecLocalToGlobal_C(void*, MTH_tt_Vector3*, MTH_tt_Vector3*);
class RS2_Pawn_Player_libs {
public:
    void* PawnPlr_GetController();
};
float MTH_FloatLimit_C(float, float, float);
float MTH_FloatRand_C(float, float);
float TIME_GetDT_C();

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
    virtual void Enemy_InflictGunDamageOnMyTarget(MDF, vector, vector);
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
    virtual void Enemy_ShouldMoveInWait();
    virtual void Enemy_ShouldMoveInAttack();
    virtual void Enemy_ShouldRun(float);
    virtual void Enemy_ShouldTakeCover();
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
    virtual vector Enemy_GetDeflectPosition();
    virtual void Enemy_Sfx_Deflect();
    virtual void Enemy_Sfx_SetBuffState(long, float);
    virtual void Enemy_Sfx_Buffed();
    virtual void Enemy_Sfx_BuffedStop();
    virtual void Enemy_UpdateAnimWait();
    long Enemy_IsMyTargetSeeMeFront();
    long Enemy_IsMyTargetSeeMeVeryFront();
    long Enemy_GetNbImpactDirInHistory(long, long);
    void Enemy_UpdateLiftFallDyn(vector);
    void Enemy_UpdateLifeHud();
    long Enemy_ComputeAttackerQuadrant(object);
    static void Enemy_BehaviourImpact_StaticInit();
    long Enemy_BehaviourImpact_Init(SCR*);
    void Enemy_Sfx_MovingAttackSmoke_SetActivity(long);
    void Enemy_Sfx_Initialize();
    void Enemy_Sfx_Shadow_UpdatePosAndDir();
    void Enemy_Sfx_Shadow_UpdateMatOptimized();
    void Enemy_Sfx_Shadow_UpdateMatFromHelper(long);
    long Enemy_IsAttackDistanceOK();
    long Enemy_IsMyTargetIsSlashing();
    long Enemy_ShouldSlash();
    void Enemy_Sfx_Update();
    void Enemy_Sfx_ScaleFade(long);
    void Enemy_Sfx_Spawn();
    void Enemy_Sfx_Death(long);
    void Enemy_Sfx_HitDash();
    void Enemy_Sfx_Finish_SetState(long);
    void Enemy_Sfx_ComboFilter(long);
    void Enemy_Sfx_Signal_SlashDir_Initialize();
    void Enemy_Sfx_Signal_SlashDir_State(long);
    void Enemy_Sfx_WallStruck(float);
    void Enemy_Sfx_CeilingStruck(float);
    void Enemy_Sfx_LandingSpe();
    void Enemy_Sfx_InitializeAttackTrail(object, vector, vector);
    void Enemy_Sfx_AttackSlash_SetActivity(long, float);
    void Enemy_Sfx_HitMetal();
    void Enemy_PlaySound(long);
    RS2_Enemy_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    void Enemy_Sfx_ParryBroken();
    void Enemy_Sfx_SlowMotionOnAttackParried();
    void Enemy_Sfx_SlowMotionOnArmourDestroyed();
    void Enemy_Sfx_CounterDeflect();
    void Enemy_Sfx_CounterSlowMotion();
    void Enemy_Sfx_HitArmour();
    void Enemy_Sfx_DamageArmourId(long);
    void Enemy_Sfx_DestroyArmourId(long);
    void Enemy_Sfx_ComponentTypeHit(long);
    static void Enemy_Sfx_StaticInit();
    long Enemy_Sfx_Init(SCR*);
    void Enemy_StartAnimWait();
    void Enemy_ProcessWait_Enter();
    long Enemy_IsAnEnemyInThatDirection(vector, float, float);
    long Enemy_IsAnEnemyInFrontOfMe(float, float);
    long Enemy_IsAnEnemyInMyBack(float, float);
    static void Enemy_Wait_StaticInit();
    long Enemy_Wait_Init(SCR*);
    long Enemy_CB_Sfx(ViD_tt_Stock_&);
    long Enemy_CB_Sound(ViD_tt_Stock_&);
    long Enemy_FirstInit(ViD_tt_Stock_&);
    static void Enemy_Callbacks_StaticInit();
    long Enemy_Callbacks_Init(SCR*);
    long Enemy_IsAnimType(long);
    long Enemy_IsAnimFinished();
    long Enemy_GetAnim();
    float Enemy_GetAnimDuration(long);
    static long TRIGGER_Enemy_CB_Sfx(void*, ViD_tt_Stock_&);
    static long TRIGGER_Enemy_CB_Sound(void*, ViD_tt_Stock_&);
    static long TRIGGER_Enemy_FirstInit(void*, ViD_tt_Stock_&);
    static void Enemy_Headers_StaticInit();
    long Enemy_Headers_Init(SCR*);
    static void Enemy_Public_StaticInit();
    long Enemy_Public_Init(SCR*);
    static void Enemy_Base_StaticInit();
    long Enemy_Base_Init(SCR*);
    static void Enemy_Actions_StaticInit();
    long Enemy_Actions_Init(SCR*);
    static void Enemy_Move_StaticInit();
    long Enemy_Move_Init(SCR*);
    static void Enemy_Behaviour_StaticInit();
    long Enemy_Behaviour_Init(SCR*);
    static void Enemy_Accessor_StaticInit();
    long Enemy_Accessor_Init(SCR*);
    static void Enemy_BehaviourAttack_StaticInit();
    long Enemy_BehaviourAttack_Init(SCR*);
};

#define SFX_MGR() ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))

// Enemy_Sfx_ParryBroken__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_ParryBroken() {
    SCR2CPP_Context ctx(m_scr);
    float k = 0.6f;
    long col = COLOR_SetRGBA_C(0xff, 0x80, 0x80, 0xff);
    long me;
    SFX_MGR()->SfxManager_Fx_Launch(*(object*)&(me = SCR_ObjMe_C()), 0x3000e, object(), -1, object(*(object*)&FLD(long, FLD(void*, this, 0x78), 0x854)), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 1, 1.0f, k, col);
    switch (FLD(long, FLD(void*, this, 0x7c), 0xa0)) {
    case 2:
    case 0xd:
        ((RS2_Pawn_libs*)this)->Pawn_Component_PlaySound(FLD(long, FLD(void*, this, 0x7c), 0x2e60), 7, object());
        break;
    case 1:
    case 5:
        ((RS2_Pawn_libs*)this)->Pawn_Component_PlaySound(FLD(long, FLD(void*, this, 0x7c), 0x2e60), 9, object());
        break;
    }
}

// Enemy_Sfx_DamageArmourId__14RS2_Enemy_libsFl
// NONMATCHING: 96.0% the two zero launch args are separate regs (mr copies of the loop offset reg) in the original
void RS2_Enemy_libs::Enemy_Sfx_DamageArmourId(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 1) {
        void* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
        long off = id * 0x2c;
        long r29 = FLD(long, (char*)FLD(void*, this, 0x78) + off, 0x730);
        float sc = FLD(float, (char*)FLD(void*, this, 0x78) + off, 0x71c) / 2.0f;
        long r26 = FLD(long, (char*)FLD(void*, this, 0x78) + off, 0x718);
        if (r29 != 0) {
            r26 = 0;
        }
        for (long j = 0; j < 2; j++) {
            long k = FLD(long, (char*)FLD(void*, this, 0x78) + j * 4 + off, 0x720);
            if (k == -1) {
                continue;
            }
            long skl = SKL_ObjGetByChannel_C((SKL*)mdf, k);
            long me;
            SFX_MGR()->SfxManager_Fx_Launch(*(object*)&(me = SCR_ObjMe_C()), r26, object(*(object*)&r29), -1, object(*(object*)&skl), vector(0.0f, 0.0f, 0.0f), *(vector*)((char*)FLD(void*, this, 0x7c) + 0xe4), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, sc, 0);
        }
    }
}

// Enemy_Sfx_ComponentTypeHit__14RS2_Enemy_libsFl
// NONMATCHING: 98.7% only register numbering of the vector-copy base (r4/r5 vs r5/r0) and idx*0x2c temp differs
void RS2_Enemy_libs::Enemy_Sfx_ComponentTypeHit(long idx) {
    SCR2CPP_Context ctx(m_scr);
    vector va = vector(*(vector*)((char*)FLD(void*, this, 0x7c) + 0xd8));
    vector vb = vector(*(vector*)((char*)FLD(void*, this, 0x7c) + 0xe4));
    long h = FLD(long, (char*)FLD(void*, this, 0x78) + idx * 0x2c, 0x28);
    long obj = FLD(long, (char*)FLD(void*, this, 0x78) + idx * 0x2c, 0x2c);
    if (h != 0) {
        if (obj == 0) {
            obj = h;
        }
        if (FLD(long, FLD(void*, this, 0x7c), 0xa0) != 2) {
            vector p;
            OBJ_PosGet_C((OBJ*)obj, (MTH_tt_Vector3*)&p);
            va = p;
            vector sg;
            OBJ_SightGet_C((OBJ*)obj, (MTH_tt_Vector3*)&sg);
            vb = sg;
        }
    }
    long me;
    SFX_MGR()->SfxManager_Fx_Launch(*(object*)&(me = SCR_ObjMe_C()), 0x10002, object(), -1, object(), va, vb, vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, 0.5f, 0);
}

// Enemy_Sfx_DestroyArmourId__14RS2_Enemy_libsFl
// NONMATCHING: 95.6% the four zero launch args are separate regs (mr copies of the loop offset reg) in the original
void RS2_Enemy_libs::Enemy_Sfx_DestroyArmourId(long id) {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
    long off = id * 0x2c;
    long r20 = FLD(long, (char*)FLD(void*, this, 0x78) + off, 0x730);
    long r17 = FLD(long, (char*)FLD(void*, this, 0x78) + off, 0x718);
    float f31 = FLD(float, (char*)FLD(void*, this, 0x78) + off, 0x71c);
    if (r20 != 0) {
        r17 = 0;
    }
    for (long j = 0; j < 2; j++) {
        long k = FLD(long, (char*)FLD(void*, this, 0x78) + j * 4 + off, 0x720);
        if (k == -1) {
            continue;
        }
        long skl = SKL_ObjGetByChannel_C((SKL*)mdf, k);
        if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 2) {
            long me;
            SFX_MGR()->SfxManager_Fx_Launch(*(object*)&(me = SCR_ObjMe_C()), r17, object(*(object*)&r20), -1, object(*(object*)&skl), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 1.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, f31, 0);
        } else {
            long me2;
            SFX_MGR()->SfxManager_Fx_Launch(*(object*)&(me2 = SCR_ObjMe_C()), r17, object(*(object*)&r20), -1, object(*(object*)&skl), vector(0.0f, 0.0f, 0.0f), *(vector*)((char*)FLD(void*, this, 0x7c) + 0xe4), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, f31, 0);
        }
    }
}

// Enemy_Sfx_HitArmour__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_HitArmour() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Pawn_Player_libs* plr = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0));
    RS2_PlayerController_libs* pc = (RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)plr->PawnPlr_GetController());
    OBJ* owner = MDF_OwnerGet_C(pc->PC_GetCamera());
    vector sight;
    OBJ_SightGet_C(owner, (MTH_tt_Vector3*)&sight);
    vector pos;
    OBJ_PosGet_C(owner, (MTH_tt_Vector3*)&pos);
    long type = SFX_MGR()->SfxManager_Fx_GetImpactSfxType(FLD(long, FLD(void*, this, 0x7c), 0xa0), FLD(long, FLD(void*, this, 0x78), 0x624));
    switch (FLD(long, FLD(void*, this, 0x7c), 0xa0)) {
    case 1: {
        vector v144;
        v144 = FLD(vector, FLD(void*, this, 0x7c), 0xe4);
        if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&v144) != 0) {
            return;
        }
        vector n;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&v144, (MTH_tt_Vector3*)&n);
        v144 = n;
        vector v_e4 = v144 * 0.2f;
        vector v_f0 = sight * 0.5f;
        vector v_fc = v_f0 + v_e4;
        vector v_108 = -v_fc;
        vector v138;
        v138 = v_108;
        void* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
        long skl = SKL_ObjGetByChannel_C((SKL*)mdf, 0xf);
        if (skl != 0) {
            vector v9c = v138;
            vector v_a8 = -sight;
            vector v_b4 = v_a8;
            vector v_c0 = v144;
            long me;
            SFX_MGR()->SfxManager_Fx_Launch(*(object*)&(me = SCR_ObjMe_C()), type, object(), -1, object(*(object*)&skl), vector(0.0f, 0.0f, 0.0f), v_c0, v_b4, v9c, 0, 1.0f, 1.0f, 0);
        }
        break;
    }
    case 0x10:
        break;
    default: {
        vector v150;
        v150 = FLD(vector, FLD(void*, this, 0x7c), 0xd8);
        vector v84 = pos - FLD(vector, FLD(void*, this, 0x7c), 0xd8);
        vector v90;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&v84, (MTH_tt_Vector3*)&v90);
        vector v144;
        v144 = v90;
        vector v30 = vector(0.0f, 0.0f, 0.0f);
        vector v54 = -vector(0.0f, 0.0f, 0.0f);
        vector v60 = v54;
        long me;
        SFX_MGR()->SfxManager_Fx_Launch(*(object*)&(me = SCR_ObjMe_C()), type, object(), -1, object(), v150, v144, v60, v30, 0, 1.0f, 1.0f, 0);
        break;
    }
    }
}

// Enemy_CB_Sfx__14RS2_Enemy_libsFR13ViD_tt_Stock_
long RS2_Enemy_libs::Enemy_CB_Sfx(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long type = *(long*)&stk;
    long chan = *(long*)((char*)&stk + 8);
    long sub = *(long*)((char*)&stk + 0xc);
    long me = *(long*)((char*)&stk + 0x28);
    vector v120 = *(vector*)((char*)&stk + 0x50);
    vector v108 = *(vector*)((char*)&stk + 0x68);
    vector v114 = *(vector*)((char*)&stk + 0x5c);
    vector vfc = *(vector*)((char*)&stk + 0x74);
    if (me == 0) {
        me = SCR_ObjMe_C();
    }
    if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&v120) != 0) {
        vector pp;
        OBJ_PosGet_C((OBJ*)me, (MTH_tt_Vector3*)&pp);
        v120 = pp;
    }
    if (type == 0) {
        vector ve4;
        MTH_VecGlobalToLocal_C((void*)me, (MTH_tt_Vector3*)&vfc, (MTH_tt_Vector3*)&ve4);
        vfc = ve4;
        long chid = (chan << 16) | sub;
        if (chid == -1) {
            return 0;
        }
        vector vd8 = v120 + vfc;
        long me2;
        SFX_MGR()->SfxManager_Fx_Fire_AtPosition(*(object*)&(me2 = SCR_ObjMe_C()), chid, object(), vd8, v114, v108);
        return 1;
    } else if (type == 0xc) {
        RS2_Enemy_libs* self = this;
        void* vars = FLD(void*, self, 0x78);
        vector va = vector(FLD(float, vars, 0x820) * 0.5f, FLD(float, vars, 0x824) * 0.5f, FLD(float, vars, 0x828) * 0.5f);
        v120 = va;
        long obj = FLD(long, vars, 0x84);
        vector v84;
        OBJ_PosGet_C((OBJ*)obj, (MTH_tt_Vector3*)&v84);
        vector v90;
        MTH_VecLocalToGlobal_C((void*)obj, (MTH_tt_Vector3*)&v120, (MTH_tt_Vector3*)&v90);
        vector v9c = v90 + v84;
        v120 = v9c;
        vector v30 = vector(0.0f, 0.0f, 0.0f);
        vector v48 = vector(0.0f, 0.0f, 0.0f);
        vector v60 = vector(0.0f, 0.0f, 0.0f);
        long me3;
        SFX_MGR()->SfxManager_Fx_Launch(*(object*)&(me3 = SCR_ObjMe_C()), 0x20003, object(), -1, object(), v120, v60, v48, v30, 0, 1.0f, 2.0f, 0);
        long q = (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 2) ? 7 : 6;
        ((RS2_Pawn_libs*)this)->Pawn_Component_PlaySound(2, q, object());
        return 1;
    }
    return 0;
}

// Enemy_Sfx_SlowMotionOnAttackParried__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_SlowMotionOnAttackParried() {
    SCR2CPP_Context ctx(m_scr);
    SFX_MGR()->SfxManager_SlowMotion_SetType(0x12);
}

// Enemy_Sfx_SlowMotionOnArmourDestroyed__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_SlowMotionOnArmourDestroyed() {
    SCR2CPP_Context ctx(m_scr);
    SFX_MGR()->SfxManager_SlowMotion_SetType(0x4);
}

// Enemy_Sfx_CounterSlowMotion__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_CounterSlowMotion() {
    SCR2CPP_Context ctx(m_scr);
    SFX_MGR()->SfxManager_SlowMotion_SetType(0x4);
}

// Enemy_Sfx_BuffedStop__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_BuffedStop() {
    SCR2CPP_Context ctx(m_scr);
    long me = SCR_ObjMe_C();
    SFX_MGR()->SfxManager_Fx_SetId_Stop(*(object*)&me, FLD(long, FLD(void*, this, 0x78), 0x574));
}

// Enemy_Sfx_Buffed__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_Buffed() {
    SCR2CPP_Context ctx(m_scr);
    vector t;
    vector p;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p);
    t = p;
    long me;
    FLD(long, FLD(void*, this, 0x78), 0x574) = SFX_MGR()->SfxManager_Fx_GetId(*(object*)&(me = SCR_ObjMe_C()), 0x30018, object());
    long me2 = SCR_ObjMe_C();
    SFX_MGR()->SfxManager_Fx_SetId_Play(*(object*)&me2, FLD(long, FLD(void*, this, 0x78), 0x574));
}

// Enemy_Sfx_CounterDeflect__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_CounterDeflect() {
    SCR2CPP_Context ctx(m_scr);
    long me;
    SFX_MGR()->SfxManager_Fx_Launch(*(object*)&(me = SCR_ObjMe_C()), 0x40006, object(), -1, object(), Enemy_GetDeflectPosition(), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, 0.5f, 0);
}

// Enemy_Sfx_MovingAttackSmoke_SetActivity__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_Sfx_MovingAttackSmoke_SetActivity(long mode) {
    SCR2CPP_Context ctx(m_scr);
    switch (mode) {
    case 1:
        if (FLD(long, FLD(void*, this, 0x78), 0x8cc) == -1) {
            long me;
            FLD(long, FLD(void*, this, 0x78), 0x8cc) = SFX_MGR()->SfxManager_Fx_GetFreeId(*(object*)&(me = SCR_ObjMe_C()), 0x30010, object());
        }
        if (FLD(long, FLD(void*, this, 0x78), 0x8cc) != -1) {
            long me2;
            SFX_MGR()->SfxManager_Fx_SetId_Play(*(object*)&(me2 = SCR_ObjMe_C()), FLD(long, FLD(void*, this, 0x78), 0x8cc));
        }
    break;
    case 2:
        if (FLD(long, FLD(void*, this, 0x78), 0x8cc) != -1) {
            long me3;
            SFX_MGR()->SfxManager_Fx_SetId_Stop(*(object*)&(me3 = SCR_ObjMe_C()), FLD(long, FLD(void*, this, 0x78), 0x8cc));
        }
    break;
    case 3:
        if (FLD(long, FLD(void*, this, 0x78), 0x8cc) != -1) {
            long me4;
            SFX_MGR()->SfxManager_Fx_SetId_Free(*(object*)&(me4 = SCR_ObjMe_C()), FLD(long, FLD(void*, this, 0x78), 0x8cc));
            FLD(long, FLD(void*, this, 0x78), 0x8cc) = -1;
        }
    break;
    }
}

// Enemy_Sfx_SetBuffState__14RS2_Enemy_libsFlf
void RS2_Enemy_libs::Enemy_Sfx_SetBuffState(long state, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (state != 0 && FLD(long, FLD(void*, this, 0x78), 0x578) == 0) {
        if (MTH_FloatNullEpsilon_C(f)) {
            f = FLD(float, FLD(void*, this, 0x7c), 0x2d40);
        }
        long me;
        long r = SFX_MGR()->SfxManager_Fx_Launch(*(object*)&(me = SCR_ObjMe_C()), 0x30018, object(), -1, object(*(object*)&FLD(long, FLD(void*, this, 0x78), 0x850)), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 0.0f, f, 0);
        FLD(long, FLD(void*, this, 0x78), 0x57c) = r;
        FLD(long, FLD(void*, this, 0x78), 0x578) = 1;
    } else if (state == 0) {
        if (FLD(long, FLD(void*, this, 0x78), 0x57c) != -1) {
            long me;
            SFX_MGR()->SfxManager_Fx_SetId_Stop(*(object*)&(me = SCR_ObjMe_C()), FLD(long, FLD(void*, this, 0x78), 0x57c));
            FLD(long, FLD(void*, this, 0x78), 0x57c) = -1;
            FLD(long, FLD(void*, this, 0x78), 0x578) = 0;
        }
    }
}

// Enemy_StartAnimWait__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_StartAnimWait() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsAnimType(2) == 0) {
        Enemy_PlayAnimWait();
        FLD(float, FLD(void*, this, 0x7c), 0x2e94) = MTH_FloatRand_C(0.5f, 1.0f);
    }
}

// Enemy_UpdateAnimWait__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateAnimWait() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0x2ea0) == 1) {
        if (Enemy_IsAnimType(2) == 1) {
            if (Enemy_IsAnimFinished() == 1) {
                Enemy_StartAnimWait();
                float dur = Enemy_GetAnimDuration(Enemy_GetAnim());
                FLD(float, FLD(void*, this, 0x7c), 0x2e94) = MTH_FloatLimit_C(MTH_FloatRand_C(0.5f, 2.0f), dur, 2.0f);
            }
        } else {
            if (FLD(float, FLD(void*, this, 0x7c), 0x2e94) <= 0.0f) {
                Enemy_PlayAnimWaitFidget();
            } else {
                float dt = TIME_GetDT_C();
                FLD(float, FLD(void*, this, 0x7c), 0x2e94) = FLD(float, FLD(void*, this, 0x7c), 0x2e94) - dt;
            }
        }
    } else {
        if (FLD(float, FLD(void*, this, 0x7c), 0x2e94) <= 0.0f) {
            Enemy_StartAnimWait();
        } else {
            float dt = TIME_GetDT_C();
                FLD(float, FLD(void*, this, 0x7c), 0x2e94) = FLD(float, FLD(void*, this, 0x7c), 0x2e94) - dt;
        }
    }
}

// Enemy_ProcessWait_Enter__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessWait_Enter() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_SetToMoveInfo();
    FLD(float, FLD(void*, this, 0x78), 0x1d78) = 0.0f;
}

// Enemy_IsAnEnemyInThatDirection__14RS2_Enemy_libsF6vectorff
long RS2_Enemy_libs::Enemy_IsAnEnemyInThatDirection(const vector v, float a, float b) {
    SCR2CPP_Context ctx(m_scr);
    long me;
    return ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_IsAnEnemyInThatDirection(*(object*)&(me = SCR_ObjMe_C()), v, a, b);
}

// Enemy_IsAnEnemyInFrontOfMe__14RS2_Enemy_libsFff
long RS2_Enemy_libs::Enemy_IsAnEnemyInFrontOfMe(float a, float b) {
    SCR2CPP_Context ctx(m_scr);
    long me;
    return ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_IsAnEnemyInFrontOfMe(*(object*)&(me = SCR_ObjMe_C()), a, b);
}

// Enemy_IsAnEnemyInMyBack__14RS2_Enemy_libsFff
long RS2_Enemy_libs::Enemy_IsAnEnemyInMyBack(float a, float b) {
    SCR2CPP_Context ctx(m_scr);
    long me;
    return ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_IsAnEnemyInMyBack(*(object*)&(me = SCR_ObjMe_C()), a, b);
}

// Enemy_CB_Sound__14RS2_Enemy_libsFR13ViD_tt_Stock_
long RS2_Enemy_libs::Enemy_CB_Sound(ViD_tt_Stock_& s) {
    SCR2CPP_Context ctx(m_scr);
    long snd = *(long*)&s;
    if (*((long*)&s + 1) != 0) {
        long add = FLD(long, FLD(void*, this, 0x78), 0x1e68);
        if (add > 0) {
            snd += add;
        }
    }
    Enemy_PlaySound(snd);
    return 1;
}

// Enemy_FirstInit__14RS2_Enemy_libsFR13ViD_tt_Stock_
long RS2_Enemy_libs::Enemy_FirstInit(ViD_tt_Stock_& s) {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(m_obj, 0x14, 0);
    if (mdf != 0) {
        MDF_ControlApplySet_C((MDF*)mdf, 0);
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0xB154) == 0) {
        SCR_tt_Signal_ sig;
        ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, "Enemy_CB_Sfx", &RS2_Enemy_libs::TRIGGER_Enemy_CB_Sfx);
        FLD(long, FLD(void*, this, 0x7c), 0xB154) = SCR_CBAdd_C(m_scr, 100, &sig);
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0xB158) == 0) {
        SCR_tt_Signal_ sig2;
        ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig2, m_scr, "Enemy_CB_Sound", &RS2_Enemy_libs::TRIGGER_Enemy_CB_Sound);
        FLD(long, FLD(void*, this, 0x7c), 0xB158) = SCR_CBAdd_C(m_scr, 110, &sig2);
    }
    return 1;
}

// TRIGGER_Enemy_CB_Sfx__14RS2_Enemy_libsFPvR13ViD_tt_Stock_
long RS2_Enemy_libs::TRIGGER_Enemy_CB_Sfx(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Enemy_libs*)self)->Enemy_CB_Sfx(s);
}

// TRIGGER_Enemy_CB_Sound__14RS2_Enemy_libsFPvR13ViD_tt_Stock_
long RS2_Enemy_libs::TRIGGER_Enemy_CB_Sound(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Enemy_libs*)self)->Enemy_CB_Sound(s);
}

// TRIGGER_Enemy_FirstInit__14RS2_Enemy_libsFPvR13ViD_tt_Stock_
long RS2_Enemy_libs::TRIGGER_Enemy_FirstInit(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Enemy_libs*)self)->Enemy_FirstInit(s);
}

// __ct__14RS2_Enemy_libsFP3SCR
RS2_Enemy_libs::RS2_Enemy_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    FLD(void*, this, 0x78) = SCR_go_GetVars(scr);
    FLD(void*, this, 0x7c) = SCR_go_GetInitVars(scr);
    FLD(void*, this, 0x80) = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// __dt__14RS2_Enemy_libsFv
RS2_Enemy_libs::~RS2_Enemy_libs() {
}

// StaticInit__14RS2_Enemy_libsFv
void RS2_Enemy_libs::StaticInit() {
    Enemy_Headers_StaticInit();
    Enemy_Public_StaticInit();
    Enemy_Base_StaticInit();
    Enemy_Actions_StaticInit();
    Enemy_Move_StaticInit();
    Enemy_Behaviour_StaticInit();
    Enemy_Accessor_StaticInit();
    Enemy_BehaviourAttack_StaticInit();
    Enemy_BehaviourImpact_StaticInit();
    Enemy_Sfx_StaticInit();
    Enemy_Wait_StaticInit();
    Enemy_Callbacks_StaticInit();
}

// Init__14RS2_Enemy_libsFP3SCR
void RS2_Enemy_libs::Init(SCR* scr) {
    FLD(long, this, 0x84) = Enemy_Headers_Init(scr);
    FLD(long, this, 0x88) = Enemy_Public_Init(scr);
    FLD(long, this, 0x8c) = Enemy_Base_Init(scr);
    FLD(long, this, 0x90) = Enemy_Actions_Init(scr);
    FLD(long, this, 0x94) = Enemy_Move_Init(scr);
    FLD(long, this, 0x98) = Enemy_Behaviour_Init(scr);
    FLD(long, this, 0x9c) = Enemy_Accessor_Init(scr);
    FLD(long, this, 0xa0) = Enemy_BehaviourAttack_Init(scr);
    FLD(long, this, 0xa4) = Enemy_BehaviourImpact_Init(scr);
    FLD(long, this, 0xa8) = Enemy_Sfx_Init(scr);
    FLD(long, this, 0xac) = Enemy_Wait_Init(scr);
    FLD(long, this, 0xb0) = Enemy_Callbacks_Init(scr);
}

// Enemy_Sfx_StaticInit__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_StaticInit() {
    lbl_1_bss_220 = LOA_pt_KeySearchRealAddress(0x1b307ae3, 0);
}


// Enemy_Wait_StaticInit__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Wait_StaticInit() {
}


// Enemy_Callbacks_StaticInit__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Callbacks_StaticInit() {
}


// Enemy_Sfx_Init__14RS2_Enemy_libsFP3SCR
long RS2_Enemy_libs::Enemy_Sfx_Init(SCR* scr) {
    return 0;
}


// Enemy_Wait_Init__14RS2_Enemy_libsFP3SCR
long RS2_Enemy_libs::Enemy_Wait_Init(SCR* scr) {
    return 0;
}


// Enemy_Callbacks_Init__14RS2_Enemy_libsFP3SCR
long RS2_Enemy_libs::Enemy_Callbacks_Init(SCR* scr) {
    return 0;
}

