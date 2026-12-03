#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

void* SCR_go_GetUniverseInit();
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
vector operator*(const vector& v, float f);
void* SCR_go_GetNativeObject(SCR* scr);
OBJ* SCR_ObjMe_C();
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
void* MATANIM_CreateInstanceAnim_C(VIS* v, long l);
struct MTH_tt_Matrix44 { float m[16]; };
void OBJ_ScaleSet_C(OBJ* o, float x, float y, float z);
void OBJ_HieSetFather_C(OBJ* o, OBJ* f);
void OBJ_RotationGetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_RotationSetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_LocalPosSet_C(OBJ* o, OBJ* f, MTH_tt_Vector3* v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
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
};

struct MDF;
struct SCR_tt_Trigger_;
struct S_DamageContext;
struct S_FightEvent;

class RS2_SfxManager_libs {
public:
    long SfxManager_Fx_Launch(object a, long b, object c, long d, object e, vector f, vector g, vector h, vector i, long j, float k, float l, long m);
    object SfxManager_GetFxObjectInstance(long);
    void SfxManager_Fx_SetId_StopThenFree(object, long);
    void SfxManager_Fx_SetId_Free(object, long);
    long SfxManager_Fx_GetImpactSfxType(long, long);
    void SfxManager_Fx_Fire_AtPosition(object a, long b, object c, vector d, vector e, vector f);
};

class RS2_Hud_libs {
public:
    void Hud_StrongSlash_Hint(long, long);
};

class RS2_Pawn_libs {
public:
    void Pawn_Component_Display(long);
    void Pawn_Component_PlaySound(long, long, object);
};

struct SKL;
OBJ* SKL_ObjGetByChannel_C(SKL* s, long ch);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
long MTH_IntMax_C(long a, long b);
long COLOR_SetRGBA_C(long r, long g, long b, long a);
void MATANIM_SetInt_C(long a, long b, long c, long d);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* v);
void SCR_MainActorGet_C(long a);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* a);
long MTH_IntMin_C(long a, long b);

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
    static long Enemy_BehaviourImpact_Init(SCR*);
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
    object Enemy_GetMyAttackingWeapon();
};

// Enemy_Sfx_Update__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_Update() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0xd8)) {
        Enemy_Sfx_Shadow_UpdatePosAndDir();
        if (FLD(long, FLD(void*, this, 0x78), 0x1e1c)) {
            Enemy_Sfx_Shadow_UpdateMatFromHelper(5);
            Enemy_Sfx_Shadow_UpdateMatFromHelper(6);
            Enemy_Sfx_Shadow_UpdateMatFromHelper(3);
            FLD(long, FLD(void*, this, 0x78), 0x1e1c) = 0;
        } else {
            FLD(long, FLD(void*, this, 0x78), 0x1e1c) = 1;
        }
    }
    if (FLD(long, FLD(void*, this, 0x78), 0xa24) == 2) {
        if (FLD(long, FLD(void*, this, 0x78), 0xa20) != 2) {
            Enemy_Sfx_MovingAttackSmoke_SetActivity(2);
        }
    } else {
        if (FLD(long, FLD(void*, this, 0x78), 0xa20) == 2) {
            Enemy_Sfx_MovingAttackSmoke_SetActivity(1);
        }
    }
    FLD(long, FLD(void*, this, 0x78), 0xa24) = FLD(long, FLD(void*, this, 0x78), 0xa20);
}

// Enemy_Sfx_ScaleFade__14RS2_Enemy_libsFl
// NONMATCHING: 99.3% stack slot order of vector locals
void RS2_Enemy_libs::Enemy_Sfx_ScaleFade(long flag) {
    SCR2CPP_Context ctx(m_scr);
    float v = MTH_FloatCurve_C((MTH_tt_Curve*)FLD(void*, FLD(void*, this, 0x78), 0x1f0), FLD(float, FLD(void*, this, 0x78), 0x1ec));
    if (flag == 0) {
        if (FLD(float, FLD(void*, this, 0x78), 0x1ec) > 0.5f) {
            vector pos;
            vector d;
            d.x = 0.0f;
            d.y = 0.0f;
            d.z = 0.1f * v;
            OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
            vector np = pos + d;
            OBJ_PosSetDyn_C(m_obj, (MTH_tt_Vector3*)&np);
        }
    }
}

// Enemy_Sfx_Death__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_Sfx_Death(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (a == -1) {
        a = 1;
    }
    Enemy_PlaySound(a);
    FLD(float, FLD(void*, this, 0x78), 0x1ec) = 0.0f;
}

// Enemy_Sfx_HitDash__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_HitDash() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_Sfx_GetImpactGameMat__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_Sfx_GetImpactGameMat() {
    SCR2CPP_Context ctx(m_scr);
    return 9;
}

// Enemy_Sfx_GetImpactSfxScale__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_Sfx_GetImpactSfxScale() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 1) {
        if (FLD(long, FLD(void*, this, 0x7c), 0xb0) > 2) {
            return 1.0f;
        }
        return 1.0f;
    }
    return 1.0f;
}

// Enemy_Sfx_Finish_SetState__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_Sfx_Finish_SetState(long) {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_Sfx_ComboFilter__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_Sfx_ComboFilter(long) {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_Sfx_Signal_SlashDir_Initialize__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_Signal_SlashDir_Initialize() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_Sfx_Signal_SlashDir_State__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_Sfx_Signal_SlashDir_State(long) {
    SCR2CPP_Context ctx(m_scr);
}

static inline object Enemy_Sfx_ObjOf(void* h) {
    object o;
    o.m_handle = h;
    return o;
}

static inline object Enemy_Sfx_MeObj() {
    object o;
    o.m_handle = SCR_ObjMe_C();
    return o;
}

// Enemy_Sfx_Spawn__14RS2_Enemy_libsFv
// NONMATCHING: 95.6% mgr/object evaluation order in call args
void RS2_Enemy_libs::Enemy_Sfx_Spawn() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0x3000b, object(), -1, Enemy_Sfx_MeObj(), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, 1.0f, 0);
    Enemy_PlaySound(0);
    FLD(float, FLD(void*, this, 0x78), 0x1ec) = 0.0f;
    ((RS2_Pawn_libs*)this)->Pawn_Component_Display(3);
}

// Enemy_Sfx_Landing__14RS2_Enemy_libsFf
// NONMATCHING: 98.9% minor stack/arg ordering
void RS2_Enemy_libs::Enemy_Sfx_Landing(float speed) {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0xdc), (MTH_tt_Vector3*)&pos);
    vector sight;
    OBJ_SightGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0xdc), (MTH_tt_Vector3*)&sight);
    vector banking;
    OBJ_BankingGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0xdc), (MTH_tt_Vector3*)&banking);
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0x30012, object(), -1, object(), pos, sight, banking, vector(0.0f, 0.0f, 0.0f), 0, 1.0f, speed, 0);
    MTH_IntMax_C(0, FLD(long, FLD(void*, this, 0x78), 0x1e68));
    long m = MTH_IntMin_C(FLD(long, FLD(void*, this, 0x78), 0x1e68), 10);
    Enemy_PlaySound(m + 0x46);
}

// Enemy_Sfx_LandingSpe__14RS2_Enemy_libsFv
// NONMATCHING: 98.6% minor stack/arg ordering
void RS2_Enemy_libs::Enemy_Sfx_LandingSpe() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0x30019, object(), -1, Enemy_Sfx_ObjOf(FLD(void*, FLD(void*, this, 0x78), 0xdc)), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.1f), 0, 1.0f, 1.0f, 0);
    MTH_IntMax_C(0, FLD(long, FLD(void*, this, 0x78), 0x1e68));
    long m = MTH_IntMin_C(FLD(long, FLD(void*, this, 0x78), 0x1e68), 10);
    Enemy_PlaySound(m + 0x46);
}

// Enemy_Sfx_WallStruck__14RS2_Enemy_libsFf
// NONMATCHING: 71.2% temporary vector copies and stack layout
void RS2_Enemy_libs::Enemy_Sfx_WallStruck(float speed) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* o = SKL_ObjGetByChannel_C((SKL*)OBJ_MDFGet_C(m_obj, 6, 0), 0xf);
    vector sight;
    OBJ_SightGet_C(o, (MTH_tt_Vector3*)&sight);
    vector bank;
    OBJ_BankingGet_C(o, (MTH_tt_Vector3*)&bank);
    vector pos;
    OBJ_PosGet_C(o, (MTH_tt_Vector3*)&pos);
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0x30012, object(), -1, Enemy_Sfx_MeObj(), pos, -bank, sight, vector(0.0f, 0.0f, 0.0f), 0, 1.0f, speed, 0);
    MTH_IntMax_C(0, FLD(long, FLD(void*, this, 0x78), 0x1e68));
    long m = MTH_IntMin_C(FLD(long, FLD(void*, this, 0x78), 0x1e68), 10);
    Enemy_PlaySound(m + 0x46);
}

// Enemy_Sfx_AttackJump__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_Sfx_AttackJump(long) {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_Sfx_CeilingStruck__14RS2_Enemy_libsFf
// NONMATCHING: 75.1% temporary vector copies and stack layout
void RS2_Enemy_libs::Enemy_Sfx_CeilingStruck(float speed) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* o = SKL_ObjGetByChannel_C((SKL*)OBJ_MDFGet_C(m_obj, 6, 0), 0xf);
    vector sight;
    OBJ_SightGet_C(o, (MTH_tt_Vector3*)&sight);
    vector bank;
    OBJ_BankingGet_C(o, (MTH_tt_Vector3*)&bank);
    vector pos;
    OBJ_PosGet_C(o, (MTH_tt_Vector3*)&pos);
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0x30012, object(), -1, Enemy_Sfx_MeObj(), pos, -bank, -sight, vector(0.0f, 0.0f, 0.0f), 0, 1.0f, speed, 0);
    MTH_IntMax_C(0, FLD(long, FLD(void*, this, 0x78), 0x1e68));
    long m = MTH_IntMin_C(FLD(long, FLD(void*, this, 0x78), 0x1e68), 10);
    Enemy_PlaySound(m + 0x46);
}

// Enemy_Sfx_HitMetal__14RS2_Enemy_libsFv
// NONMATCHING: 98.2% minor stack/arg ordering
void RS2_Enemy_libs::Enemy_Sfx_HitMetal() {
    SCR2CPP_Context ctx(m_scr);
    object w = Enemy_GetMyAttackingWeapon();
    if (w.m_handle == 0) {
        w.m_handle = SCR_ObjMe_C();
    }
    vector p68;
    OBJ_PosGet_C((OBJ*)w.m_handle, (MTH_tt_Vector3*)&p68);
    vector p74;
    p74 = p68;
    vector b50;
    OBJ_BankingGet_C((OBJ*)w.m_handle, (MTH_tt_Vector3*)&b50);
    vector t5c = vector(b50.x * 0.5f, b50.y * 0.5f, b50.z * 0.5f);
    p74 += t5c;
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Fire_AtPosition(Enemy_Sfx_MeObj(), 0x30013, object(), p74, vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f));
}

// Enemy_Sfx_InitializeWeaponTrail__14RS2_Enemy_libsF6object6object6vector6vector
void RS2_Enemy_libs::Enemy_Sfx_InitializeWeaponTrail(object p1, object p2, vector p3, vector p4) {
    SCR2CPP_Context ctx(m_scr);
    if (p1.m_handle != 0) {
        OBJ_ScaleSet_C((OBJ*)p1.m_handle, p3.x, p3.y, p3.z);
        OBJ_HieSetFather_C((OBJ*)p1.m_handle, (OBJ*)p2.m_handle);
        MTH_tt_Matrix44 m;
        OBJ_RotationGetM44_C((OBJ*)p2.m_handle, &m);
        OBJ_RotationSetM44_C((OBJ*)p1.m_handle, &m);
        vector v8;
        OBJ_PosGet_C((OBJ*)p2.m_handle, (MTH_tt_Vector3*)&v8);
        OBJ_PosSet_C((OBJ*)p1.m_handle, (MTH_tt_Vector3*)&v8);
        OBJ_LocalPosSet_C((OBJ*)p1.m_handle, (OBJ*)p1.m_handle, (MTH_tt_Vector3*)&p4);
        OBJ_ControlRenderSet_C((OBJ*)p1.m_handle, 1);
    }
}

// Enemy_Sfx_InitializeAttackTrail__14RS2_Enemy_libsF6object6vector6vector
void RS2_Enemy_libs::Enemy_Sfx_InitializeAttackTrail(object p1, vector p2, vector p3) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(void*, FLD(void*, this, 0x78), 0x840) != 0) {
        void* mdf = OBJ_MDFGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), 3, 0);
        if (mdf != 0) {
            FLD(void*, FLD(void*, this, 0x78), 0x844) = MATANIM_CreateInstanceAnim_C((VIS*)mdf, 0);
        }
        OBJ_ScaleSet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), p2.x, p2.y, p2.z);
        OBJ_HieSetFather_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), (OBJ*)p1.m_handle);
        MTH_tt_Matrix44 m;
        OBJ_RotationGetM44_C((OBJ*)p1.m_handle, &m);
        OBJ_RotationSetM44_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), &m);
        vector v8;
        OBJ_PosGet_C((OBJ*)p1.m_handle, (MTH_tt_Vector3*)&v8);
        OBJ_PosSet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), (MTH_tt_Vector3*)&v8);
        OBJ_LocalPosSet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), (OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), (MTH_tt_Vector3*)&p3);
        OBJ_ControlRenderSet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), 0);
    }
}

// Enemy_GetDeflectPosition__14RS2_Enemy_libsFv
// NONMATCHING: 99.2% register allocation of float constants
vector RS2_Enemy_libs::Enemy_GetDeflectPosition() {
    SCR2CPP_Context ctx(m_scr);
    long c = FLD(long, FLD(void*, this, 0x7c), 0x2e64);
    void* p78 = FLD(void*, this, 0x78);
    float r = MTH_FloatRand_C(0.8f, 1.2f);
    float f31 = 0.5f * FLD(float, p78, 0x828) * r;
    if (c == 0) {
        c = FLD(long, p78, 0x848);
        if (c == 0) {
            c = (long)SCR_ObjMe_C();
        }
    }
    vector bank;
    vector pos;
    OBJ_BankingGet_C((OBJ*)c, (MTH_tt_Vector3*)&bank);
    OBJ_PosGet_C((OBJ*)c, (MTH_tt_Vector3*)&pos);
    return pos + bank * f31;
}

// Enemy_Sfx_AttackHitGround__14RS2_Enemy_libsFf
// NONMATCHING: 99.0% minor stack/arg ordering
void RS2_Enemy_libs::Enemy_Sfx_AttackHitGround(float f) {
    SCR2CPP_Context ctx(m_scr);
    vector w;
    if (FLD(void*, FLD(void*, this, 0x78), 0x8a4) != 0) {
        vector bank;
        OBJ_BankingGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x8a4), (MTH_tt_Vector3*)&bank);
        vector pos;
        OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x8a4), (MTH_tt_Vector3*)&pos);
        w = pos + bank * FLD(float, FLD(void*, this, 0x78), 0x828);
    } else {
        vector p80;
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p80);
        w = p80;
    }
    w.z = FLD(float, FLD(void*, this, 0x78), 0x1e58);
    long h = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0x30014, object(), -1, object(), w, vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, f, 0);
    object o = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_GetFxObjectInstance(h);
    ((RS2_Pawn_libs*)this)->Pawn_Component_PlaySound(FLD(long, FLD(void*, this, 0x7c), 0x2fbc), 0x25, o);
}

// Enemy_Sfx_AttackSlideGround__14RS2_Enemy_libsFlf
// NONMATCHING: 97.3% temporary vector copies and branch layout
void RS2_Enemy_libs::Enemy_Sfx_AttackSlideGround(long flag, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (flag != 0) {
        if (FLD(void*, FLD(void*, this, 0x78), 0x8a4) != 0) {
            if (FLD(long, FLD(void*, this, 0x78), 0x8c8) == -1) {
                long h = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0x2000c, object(), -1, Enemy_Sfx_ObjOf(FLD(void*, FLD(void*, this, 0x78), 0x8a4)), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), *(vector*)((char*)FLD(void*, this, 0x78) + 0x820), 1, 1.0f, f, 0);
                FLD(long, FLD(void*, this, 0x78), 0x8c8) = h;
            }
        }
    } else {
        if (FLD(long, FLD(void*, this, 0x78), 0x8c8) != -1) {
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_SetId_StopThenFree(Enemy_Sfx_MeObj(), FLD(long, FLD(void*, this, 0x78), 0x8c8));
            FLD(long, FLD(void*, this, 0x78), 0x8c8) = -1;
        }
    }
}

// Enemy_Sfx_FootStep__14RS2_Enemy_libsFl
// NONMATCHING: 98.4% minor stack/arg ordering
void RS2_Enemy_libs::Enemy_Sfx_FootStep(long idx) {
    SCR2CPP_Context ctx(m_scr);
    vector p;
    OBJ_PosGet_C(*(OBJ**)((char*)FLD(void*, this, 0x78) + idx * 4 + 0x848), (MTH_tt_Vector3*)&p);
    p.z = FLD(float, FLD(void*, this, 0x78), 0x1e58);
    if (FLD(long, FLD(void*, this, 0x78), 0x1e08) != 0) {
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0, Enemy_Sfx_ObjOf(FLD(void*, FLD(void*, this, 0x78), 0x1e08)), -1, object(), p, vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, 1.0f, 0);
    } else {
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0x30011, object(), -1, object(), p, vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, 1.0f, 0);
    }
}

// Enemy_Sfx_Deflect__14RS2_Enemy_libsFv
// NONMATCHING: 81.9% switch/branch structure and vector temporaries
void RS2_Enemy_libs::Enemy_Sfx_Deflect() {
    SCR2CPP_Context ctx(m_scr);
    vector v94(0.0f, 0.0f, 0.0f);
    vector v88(0.0f, 0.0f, 0.0f);
    long col = COLOR_SetRGBA_C(0x80, 0x80, 0x80, 0xff);
    long r31 = FLD(long, FLD(void*, this, 0x7c), 0x2e64);
    long id = 0x20003;
    long r30 = 0;
    float f31 = 0.0f;
    long a0 = FLD(long, FLD(void*, this, 0x7c), 0xa0);
    if (a0 == 2 || a0 == 0xd) {
        r30 = 7;
        f31 = 1.5f;
    } else if (a0 == 1 || a0 == 5) {
        if (FLD(long, FLD(void*, this, 0x7c), 0xb0) >= 4) {
            r30 = 8;
            f31 = 2.0f;
            col = COLOR_SetRGBA_C(0xff, 0x80, 0x80, 0xff);
        } else {
            r30 = 6;
            f31 = 1.5f;
        }
    } else {
        id = -1;
    }
    if (id != -1) {
        if (r31 != 0) {
            float rr = MTH_FloatRand_C(0.3f, 0.7f);
            v88 = *(vector*)((char*)FLD(void*, this, 0x78) + 0x820) * rr;
        } else {
            v94 = Enemy_GetDeflectPosition();
        }
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), id, object(), -1, Enemy_Sfx_ObjOf((void*)r31), v94, vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), v88, 1, 1.0f, f31, col);
        ((RS2_Pawn_libs*)this)->Pawn_Component_PlaySound(FLD(long, FLD(void*, this, 0x7c), 0x2e60), r30, object());
    }
}

// Enemy_Sfx_StrongGuardBreakerBuildUp__14RS2_Enemy_libsFl
// NONMATCHING: 77.5% hud/branch structure and arg order
void RS2_Enemy_libs::Enemy_Sfx_StrongGuardBreakerBuildUp(long flag) {
    SCR2CPP_Context ctx(m_scr);
    if (flag != 0) {
        if (FLD(long, FLD(void*, this, 0x78), 0x8c0) == -1) {
            long id;
            long p = FLD(long, FLD(void*, this, 0x7c), 0x2f30);
            if (p == 1) {
                long q = FLD(long, FLD(void*, this, 0x7c), 0x2f40);
                if (q == 0) {
                    id = 0x3000c;
                } else {
                    id = 0x30016;
                    if (q == 1 && FLD(long, FLD(void*, this, 0x7c), 0x2f34) == 4) {
                        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_StrongSlash_Hint(1, 1);
                    } else if (FLD(long, FLD(void*, this, 0x7c), 0x2f34) == 8) {
                        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_StrongSlash_Hint(1, 1);
                    } else if (q == 1) {
                        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_StrongSlash_Hint(1, 0);
                    }
                }
            } else {
                if (p == 5) {
                    id = 0x2000d;
                } else {
                    id = 0x3000d;
                }
            }
            long h = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), id, object(), -1, Enemy_Sfx_ObjOf(FLD(void*, FLD(void*, this, 0x78), 0x8a4)), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), *(vector*)((char*)FLD(void*, this, 0x78) + 0x820), 1, 1.0f, FLD(float, FLD(void*, this, 0x78), 0x82c), 0);
            FLD(long, FLD(void*, this, 0x78), 0x8c0) = h;
        }
    } else {
        if (FLD(long, FLD(void*, this, 0x78), 0x8c0) != -1) {
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_SetId_StopThenFree(Enemy_Sfx_MeObj(), FLD(long, FLD(void*, this, 0x78), 0x8c0));
            FLD(long, FLD(void*, this, 0x78), 0x8c0) = -1;
        }
    }
}

// Enemy_Sfx_AttackSlash_SetActivity__14RS2_Enemy_libsFlf
// NONMATCHING: 79.9% branch structure and vector temporaries
void RS2_Enemy_libs::Enemy_Sfx_AttackSlash_SetActivity(long mode, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0x2fb8) == 4) {
        return;
    }
    if (mode == 7) {
        if (FLD(long, FLD(void*, this, 0x78), 0x8c4) != -1) {
            object me;
            me.m_handle = SCR_ObjMe_C();
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_SetId_StopThenFree(me, FLD(long, FLD(void*, this, 0x78), 0x8c4));
            FLD(long, FLD(void*, this, 0x78), 0x8c4) = -1;
        }
    }
    float f31 = 255.0f - 254.0f * f;
    if ((unsigned long)(mode - 6) <= 1) {
        MATANIM_SetInt_C(FLD(long, FLD(void*, this, 0x78), 0x844), 0, 3, (long)f31);
        OBJ_ScaleSet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), FLD(float, FLD(void*, this, 0x78), 0x834) * f, FLD(float, FLD(void*, this, 0x78), 0x838), FLD(float, FLD(void*, this, 0x78), 0x83c));
    } else if (mode == 5) {
        if (FLD(void*, FLD(void*, this, 0x78), 0x840) != 0) {
            OBJ_ControlRenderSet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), 0);
            if (FLD(long, FLD(void*, this, 0x78), 0x8c4) != -1) {
                object me;
                me.m_handle = SCR_ObjMe_C();
                ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_SetId_StopThenFree(me, FLD(long, FLD(void*, this, 0x78), 0x8c4));
                FLD(long, FLD(void*, this, 0x78), 0x8c4) = -1;
            }
        }
    } else if (mode == 4) {
        if (FLD(void*, FLD(void*, this, 0x78), 0x8a4) == 0) {
            return;
        }
        long sub = FLD(long, FLD(void*, this, 0x7c), 0x2f50);
        if (sub == 0) {
            return;
        }
        if (FLD(void*, FLD(void*, this, 0x78), 0x840) == 0) {
            return;
        }
        OBJ* o8a4 = (OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x8a4);
        vector e0;
        if (sub == 1) {
            vector d4;
            OBJ_SightGet_C(o8a4, (MTH_tt_Vector3*)&d4);
            e0 = d4;
        } else if (sub == 2) {
            vector bc;
            OBJ_SightGet_C(o8a4, (MTH_tt_Vector3*)&bc);
            e0 = -bc;
        } else if (sub == 3) {
            vector b0;
            OBJ_HorizonGet_C(o8a4, (MTH_tt_Vector3*)&b0);
            e0 = b0;
        } else if (sub == 4) {
            vector h98;
            OBJ_HorizonGet_C(o8a4, (MTH_tt_Vector3*)&h98);
            e0 = -h98;
        } else {
            return;
        }
        MATANIM_SetInt_C(FLD(long, FLD(void*, this, 0x78), 0x844), 0, 3, (long)f31);
        MTH_tt_Matrix44 m;
        OBJ_RotationGetM44_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x8a4), &m);
        OBJ_RotationSetM44_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), &m);
        vector p8c;
        OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x8a4), (MTH_tt_Vector3*)&p8c);
        OBJ_PosSet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), (MTH_tt_Vector3*)&p8c);
        OBJ_LocalPosSet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), (OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), (MTH_tt_Vector3*)((char*)FLD(void*, this, 0x78) + 0x820));
        vector bk80;
        OBJ_BankingGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x8a4), (MTH_tt_Vector3*)&bk80);
        OBJ_SightSet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), (MTH_tt_Vector3*)&e0, (MTH_tt_Vector3*)&bk80);
        OBJ_ScaleSet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), FLD(float, FLD(void*, this, 0x78), 0x834) * f, FLD(float, FLD(void*, this, 0x78), 0x838), FLD(float, FLD(void*, this, 0x78), 0x83c));
        OBJ_ControlRenderSet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x840), 1);
        if (FLD(long, FLD(void*, this, 0x78), 0x8c4) == -1) {
            long h = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0x2000b, object(), -1, Enemy_Sfx_ObjOf(FLD(void*, FLD(void*, this, 0x78), 0x8a4)), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), *(vector*)((char*)FLD(void*, this, 0x78) + 0x820), 1, 0.0f, 1.0f, 0);
            FLD(long, FLD(void*, this, 0x78), 0x8c4) = h;
        }
    }
}

// Enemy_Sfx_AttackBuildUp__14RS2_Enemy_libsFl
// NONMATCHING: 89.6% branch structure and vector temporaries
void RS2_Enemy_libs::Enemy_Sfx_AttackBuildUp(long flag) {
    SCR2CPP_Context ctx(m_scr);
    if (flag != 0) {
        if (FLD(void*, FLD(void*, this, 0x78), 0x8a4) == 0) {
            return;
        }
        if (FLD(long, FLD(void*, this, 0x78), 0x8ac) == -1) {
            long p = FLD(long, FLD(void*, this, 0x7c), 0x2f30);
            if (p == 0xf) {
                long h1 = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0x2000d, object(), -1, Enemy_Sfx_ObjOf(FLD(void*, FLD(void*, this, 0x78), 0x58)), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), *(vector*)((char*)FLD(void*, this, 0x78) + 0x820), 1, 0.0f, FLD(float, FLD(void*, this, 0x78), 0x82c), 0);
                FLD(long, FLD(void*, this, 0x78), 0x8ac) = h1;
                long h2 = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), 0x2000d, object(), -1, Enemy_Sfx_ObjOf(FLD(void*, FLD(void*, this, 0x78), 0x84)), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), *(vector*)((char*)FLD(void*, this, 0x78) + 0x820), 1, 0.0f, FLD(float, FLD(void*, this, 0x78), 0x82c), 0);
                FLD(long, FLD(void*, this, 0x78), 0x8b0) = h2;
            } else {
                long id = -1;
                if (p == 1) {
                    id = 0x3000c;
                } else if (p == 5) {
                    id = 0x2000d;
                }
                if (id != -1) {
                    long h3 = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), id, object(), -1, Enemy_Sfx_ObjOf(FLD(void*, FLD(void*, this, 0x78), 0x8a4)), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), *(vector*)((char*)FLD(void*, this, 0x78) + 0x820), 1, 0.0f, FLD(float, FLD(void*, this, 0x78), 0x82c), 0);
                    FLD(long, FLD(void*, this, 0x78), 0x8ac) = h3;
                    FLD(long, FLD(void*, this, 0x78), 0x8b0) = -1;
                }
            }
        }
    } else {
        if (FLD(long, FLD(void*, this, 0x78), 0x8ac) != -1) {
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_SetId_Free(Enemy_Sfx_MeObj(), FLD(long, FLD(void*, this, 0x78), 0x8ac));
            FLD(long, FLD(void*, this, 0x78), 0x8ac) = -1;
        }
        if (FLD(long, FLD(void*, this, 0x78), 0x8b0) != -1) {
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_SetId_Free(Enemy_Sfx_MeObj(), FLD(long, FLD(void*, this, 0x78), 0x8b0));
            FLD(long, FLD(void*, this, 0x78), 0x8b0) = -1;
        }
    }
}

// Enemy_Sfx_Hit__14RS2_Enemy_libsFRl
// NONMATCHING: 60.7% large function; control flow and vector temporaries not fully recovered
void RS2_Enemy_libs::Enemy_Sfx_Hit(long& ref) {
    SCR2CPP_Context ctx(m_scr);
    long disp = -1;
    SCR_MainActorGet_C(0);
    vector v258(0.0f, 0.0f, 0.0f);
    MDF* cam = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e70)))->PC_GetCamera();
    OBJ* owner = MDF_OwnerGet_C(cam);
    vector sight;
    OBJ_SightGet_C(owner, (MTH_tt_Vector3*)&sight);
    vector pos;
    OBJ_PosGet_C(owner, (MTH_tt_Vector3*)&pos);
    long kind = Enemy_Sfx_GetImpactGameMat();
    long sfx = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_GetImpactSfxType(FLD(long, FLD(void*, this, 0x7c), 0xa0), kind);
    vector v234(0.0f, 0.0f, 0.0f);
    long a0 = FLD(long, FLD(void*, this, 0x7c), 0xa0);
    long r31 = 0;
    if (a0 == 1 || a0 == 5) {
        if (FLD(long, FLD(void*, this, 0x7c), 0xac) == 0x100) {
            sfx = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_GetImpactSfxType(2, kind);
            ref = 0x1a;
            if (!(FLD(float, FLD(void*, this, 0x7c), 0xd0) > 0.0f)) {
                goto end;
            }
            if (kind == 9) {
                disp = 0x21;
                if (FLD(long, FLD(void*, this, 0x7c), 0xc0) != -1) {
                    sfx = 0x1000c;
                }
            }
            long wp = FLD(long, FLD(void*, this, 0x78), 0x29c);
            if (wp == 1) {
                r31 = FLD(long, FLD(void*, this, 0x78), 0x858);
            } else if (wp == 4) {
                r31 = FLD(long, FLD(void*, this, 0x78), 0x854);
            } else {
                r31 = FLD(long, FLD(void*, this, 0x78), 0x850);
            }
            vector d21c = -sight;
            vector v228 = vector(d21c.x * 0.5f, d21c.y * 0.5f, d21c.z * 0.5f);
            v234 = v228;
            vector d1e0 = pos - *(vector*)((char*)FLD(void*, this, 0x7c) + 0xd8);
            vector nrm;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&d1e0, (MTH_tt_Vector3*)&nrm);
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), sfx, object(), -1, Enemy_Sfx_ObjOf((void*)r31), vector(0.0f, 0.0f, 0.0f), nrm, vector(0.0f, 0.0f, 0.0f), v234, 0, 1.0f, 0.8f, 0);
            goto end;
        }
        r31 = FLD(long, FLD(void*, this, 0x78), 0x850);
        if (r31 == 0) {
            goto end_noplay;
        }
        v258 = *(vector*)((char*)FLD(void*, this, 0x7c) + 0xe4);
        if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&v258) == 1) {
            goto end_noplay;
        }
        vector n1b0;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&v258, (MTH_tt_Vector3*)&n1b0);
        v258 = n1b0;
        vector nsight = -sight;
        v234 = vector(nsight.x * 0.5f, nsight.y * 0.5f, nsight.z * 0.5f);
        if ((unsigned long)(FLD(long, FLD(void*, this, 0x7c), 0xac) - 1) <= 1) {
            v234 += *(vector*)((char*)FLD(void*, this, 0x78) + 0x1e20);
        }
        vector v18c = v258 * 0.3f;
        v234.x = v234.x - v18c.x;
        v234.y = v234.y - v18c.y;
        v234.z = v234.z - v18c.z;
    } else if (a0 == 2) {
        ref = 0x1a;
        if (!(FLD(float, FLD(void*, this, 0x7c), 0xd0) > 0.0f)) {
            goto end;
        }
        if (kind == 9) {
            disp = 0x21;
            if (FLD(long, FLD(void*, this, 0x7c), 0xc0) != -1) {
                sfx = 0x1000c;
            }
        }
        long wp = FLD(long, FLD(void*, this, 0x78), 0x29c);
        if (wp == 1) {
            r31 = FLD(long, FLD(void*, this, 0x78), 0x858);
        } else if (wp == 4) {
            r31 = FLD(long, FLD(void*, this, 0x78), 0x854);
        } else {
            r31 = FLD(long, FLD(void*, this, 0x78), 0x850);
        }
        vector p12c;
        OBJ_PosGet_C((OBJ*)r31, (MTH_tt_Vector3*)&p12c);
        vector d138 = *(vector*)((char*)FLD(void*, this, 0x7c) + 0xd8) - p12c;
        v234 = d138;
        vector nz = pos - *(vector*)((char*)FLD(void*, this, 0x7c) + 0xd8);
        vector nrm;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&nz, (MTH_tt_Vector3*)&nrm);
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), sfx, object(), -1, Enemy_Sfx_ObjOf((void*)r31), vector(0.0f, 0.0f, 0.0f), nrm, vector(0.0f, 0.0f, 0.0f), v234, 0, 1.0f, 0.8f, 0);
        goto end;
    } else if (a0 == 6) {
        if (kind == 9) {
            disp = 0x21;
        }
        ref = 0x18;
        {
            SCR2CPP_Context ctx2(m_scr);
        }
        goto end;
    } else if (a0 == 0xd) {
        ref = 0x1a;
        if (!(FLD(float, FLD(void*, this, 0x7c), 0xd0) > 0.0f)) {
            goto end;
        }
        if (kind == 9) {
            disp = 0x21;
        }
        long wp = FLD(long, FLD(void*, this, 0x78), 0x29c);
        if (wp == 1) {
            r31 = FLD(long, FLD(void*, this, 0x78), 0x858);
        } else if (wp == 4) {
            r31 = FLD(long, FLD(void*, this, 0x78), 0x854);
        } else {
            r31 = FLD(long, FLD(void*, this, 0x78), 0x850);
        }
        vector p0;
        OBJ_PosGet_C((OBJ*)r31, (MTH_tt_Vector3*)&p0);
        vector d = *(vector*)((char*)FLD(void*, this, 0x7c) + 0xd8) - p0;
        v234 = d;
        vector nz = pos - *(vector*)((char*)FLD(void*, this, 0x7c) + 0xd8);
        vector nrm;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&nz, (MTH_tt_Vector3*)&nrm);
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_Fx_Launch(Enemy_Sfx_MeObj(), sfx, object(), -1, Enemy_Sfx_ObjOf((void*)r31), vector(0.0f, 0.0f, 0.0f), nrm, vector(0.0f, 0.0f, 0.0f), v234, 0, 1.0f, 0.8f, 0);
        goto end;
    } else {
        ref = 0x1a;
    }
end:
    if (disp != -1) {
        Enemy_PlaySound(disp);
    }
end_noplay:
    return;
}
