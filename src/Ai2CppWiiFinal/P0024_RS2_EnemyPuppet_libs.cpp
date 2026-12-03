#include "ai2cpp/interfaces.h"

struct MDF;
struct S_FightEvent;
struct SCR_tt_Function_;
struct ACT;

// Damage context passed by value to Actor_TakeDamage (0x74 bytes).
#include "ai2cpp/damage.h"

void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_OldPosGet_C(OBJ* o, MTH_tt_Vector3* v);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SKL_ObjGetByChannel_C(SKL* s, long c);
void ACT_MixOff_C(ACT* a, long b);
long ACT_MixAdd_C(ACT* a, long b, long c, float d, long e, long f);
long ACT_CurGet_C(ACT* a);
long ACT_CurFinished_C(ACT* a);
float TIME_GetDT_C();
float TIME_Get_C();
long MTH_FloatNullEpsilon_C(float f);
void* SCR_MainActorGet_C(long a);
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
long SCR_ObjMe_C();
long GRID_GetBestGrid_C(MTH_tt_Vector3* v);
long GRID_CapaGet_C(MTH_tt_Vector3* v);
long OBJ_GetModifier(SCR* s, object a, object b, unsigned long c);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
extern void* lbl_1_bss_C0;
extern long lbl_1_bss_C8;

// Non-virtual members of the parent RS2_Enemy_libs, called directly (bl) from this file.
class RS2_Enemy_libs {
public:
    void Enemy_Reset();
    void Enemy_PlayAnim(long a, float b);
    void Enemy_PlayAnimForced(long a, float b);
    long Enemy_ProcessArmourProtectOnTakeDamage();
    void Enemy_ChangeCurrentTrack(SCR_tt_Function_* f);
    void Enemy_ActiveGridTag_OldPos(long a);
    void Enemy_ActiveGridTag_CurrentPos(long a);
    void Enemy_ApplyMoverTranslation();
    void Enemy_UpdateLeanDirX();
    void Enemy_UpdateNavigationSpeed();
    void Enemy_SightUpdate();
    void Enemy_CheckCyclingCollision();
    void Enemy_UpdateAnimMixType();
    void Enemy_Sfx_Update();
    void Enemy_ProcessBump();
    void Enemy_TakeShootPoints();
    void Enemy_TakeCoverPoints();
    void Enemy_OS_UpdateOpeningSystem();
    long Enemy_ShouldKick();
    long Enemy_IsActionSlash();
    void Enemy_StopCurrentAction();
    long Enemy_ComputeDodgeLocation();
    long Enemy_IsLifted();
    void Enemy_SuggestPlayerToParryUpdate();
    long Enemy_ComputeAttackerQuadrant(object o);
};

// Other script libraries reached through native objects (non-virtual calls only).
class RS2_Pawn_Player_libs {
public:
    void* PawnPlr_GetController();
    float PawnPlr_GetAttackID();
    long PawnPlr_CurHasSignal(long a);
};

class RS2_PlayerController_libs {
public:
    object PC_GetPointedTarget();
    long PC_GetAction();
    void PC_NotifyHit(long a, object o);
};

class RS2_Targetting_Manager_libs {
public:
    object TgtMgr_GetPointedObject();
};

class RS2_EnemyManager_libs {
public:
    long EnemyManager_AllowEnemyAndLaunchReflexAttack(object o);
    void EnemyManager_SetLastEnemyImpacted(object o);
    void EnemyManager_OS_NotifyAction(object o, long a);
};

// Parent in the object chain. It has no data of its own, so the derived class's
// virtual base (Damage_LIB) vbptr lands at +0x8 and the derived fields start at +0xC.
class RS2_EnemySword : public SCR2CPP_BaseModel {
public:
    RS2_EnemySword(SCR* scr);
    ~RS2_EnemySword();
};

class RS2_EnemyPuppet_libs : public RS2_EnemySword, public virtual Damage_LIB {
public:
    char padC[0xe0 - 0xc];
    void* m_vars;          // 0xE0
    void* m_initVars;      // 0xE4
    void* m_staticVars;    // 0xE8
    char padEC[0xfc - 0xec];
    RS2_EnemyPuppet_libs(SCR* scr);
    virtual ~RS2_EnemyPuppet_libs();
    static void StaticInit();
    void Init(SCR* scr);
    static void EnemyPuppet_Behaviour_StaticInit();
    long EnemyPuppet_Behaviour_Init(SCR* scr);
    static void EnemyPuppet_Base_StaticInit();
    long EnemyPuppet_Base_Init(SCR* scr);
    static void EnemyPuppet_Actions_StaticInit();
    long EnemyPuppet_Actions_Init(SCR* scr);
    static void EnemyPuppet_BehaviorImpact_StaticInit();
    long EnemyPuppet_BehaviorImpact_Init(SCR* scr);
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
    virtual float Actor_GetAutoLockingRange();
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
    virtual vector Pawn_GetLookAtPos();
    virtual void Pawn_GetTargettingFeedbackCenter();
    virtual void Pawn_IsPlayerDetected();
    virtual void Pawn_NotifyPlayerPowerSlash(long, long);
    virtual void Pawn_ResetPlayerSlashSpam();
    virtual void Pawn_ActivateCollisionCylinder(long);
    virtual void Pawn_AddImpactArea(long, long, long, vector, vector, vector);
    virtual void Pawn_ActivateImpactAreas(long);
    virtual void Pawn_GetLastSlashImpactArea();
    virtual object Pawn_GetHeadImpactAreaObject();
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
    virtual long Enemy_IsAlwaysLookingAtTarget();
    virtual long Enemy_IsSmoothing_LookAt();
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
    virtual long Enemy_ShouldDodgeCrosshair();
    virtual long Enemy_ShouldDodgeBullet();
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
    virtual void Enemy_IsAttacking();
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
    virtual long Enemy_ProcessProtectOnTakeDamage(long);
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

void RS2_EnemyPuppet_libs::Enemy_GotoState_Idle() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_GotoState_Wait();
}


void RS2_EnemyPuppet_libs::Enemy_GotoState_Attack() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_GotoState_Wait();
}


void RS2_EnemyPuppet_libs::Enemy_GotoState_Move() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_GotoState_Wait();
}


void RS2_EnemyPuppet_libs::Enemy_GotoState_MoveBackFast() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_GotoState_Wait();
}


void RS2_EnemyPuppet_libs::Enemy_GotoState_Wait() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x10, 1);
    ((RS2_Enemy_libs*)this)->Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_C0);
}


void RS2_EnemyPuppet_libs::Enemy_SetToMoveInfo() {
    SCR2CPP_Context ctx(m_scr);
}


void RS2_EnemyPuppet_libs::Enemy_SetRotationForImpact() {
    SCR2CPP_Context ctx(m_scr);
}


long RS2_EnemyPuppet_libs::Enemy_IsAlwaysLookingAtTarget() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}


long RS2_EnemyPuppet_libs::Enemy_IsSmoothing_LookAt() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}


void RS2_EnemyPuppet_libs::Enemy_InformEnemyManagerToStartFighting(long) {
    SCR2CPP_Context ctx(m_scr);
}


void RS2_EnemyPuppet_libs::Enemy_InformEnemyManagerToCloseArena() {
    SCR2CPP_Context ctx(m_scr);
}


long RS2_EnemyPuppet_libs::EnemyPuppet_Behaviour_Init(SCR* scr) {
    return 0;
}


// NONMATCHING: 97.4% stack slot layout of block-scoped vector/object locals and callee-saved register allocation differ (early returns shape)
void RS2_EnemyPuppet_libs::Enemy_ProcessTick() {
    SCR2CPP_Context ctx(m_scr);
    do {
    if (*(void**)((char*)m_vars + 0x18) == 0) goto L_C0BC;
    if (ACT_CurGet_C((ACT*)*(void**)((char*)m_vars + 0x18)) < 0) goto L_C0BC;
    *(long*)((char*)m_initVars + 0x2e08) = ACT_CurFinished_C((ACT*)*(void**)((char*)m_vars + 0x18));
    goto L_C0D4;
L_C0BC:
    *(long*)((char*)m_initVars + 0x2e08) = 1;
    break;
L_C0D4:
    if (*(long*)m_vars == 0) goto L_C128;
    ((RS2_Enemy_libs*)this)->Enemy_ActiveGridTag_OldPos(0);
    ((RS2_Enemy_libs*)this)->Enemy_ActiveGridTag_CurrentPos(1);
    *(long*)((char*)m_vars + 0x16fc) = *(long*)((char*)m_vars + 0x16f8);
    {
        vector t7c;
        OBJ_OldPosGet_C(m_obj, &t7c);
        *(vector*)((char*)m_vars + 0x16e4) = t7c;
    }
L_C128:
    if (*(float*)((char*)m_initVars + 0x2e84) <= 0.0f) {
        *(long*)((char*)m_initVars + 0x2e7c) = 0;
    } else {
        float dt = TIME_GetDT_C();
        *(float*)((char*)m_initVars + 0x2e84) = *(float*)((char*)m_initVars + 0x2e84) - dt;
    }
    {
        char* r29 = (char*)m_initVars;
        if (*(long*)(r29 + 0x2e54) > 0) {
            if (*(long*)((char*)m_vars + 0x20) != 0xe) {
                float now = TIME_Get_C();
                if (now - *(float*)(r29 + 0x2edc) > 1.0f) {
                    *(long*)(r29 + 0x2e54) = 0;
                }
            }
        }
    }
    ((RS2_Enemy_libs*)this)->Enemy_ApplyMoverTranslation();
    ((RS2_Enemy_libs*)this)->Enemy_UpdateLeanDirX();
    ((RS2_Enemy_libs*)this)->Enemy_UpdateNavigationSpeed();
    ((RS2_Enemy_libs*)this)->Enemy_SightUpdate();
    ((RS2_Enemy_libs*)this)->Enemy_CheckCyclingCollision();
    if (*(long*)((char*)m_vars + 0x18) != 0) {
        ((RS2_Enemy_libs*)this)->Enemy_UpdateAnimMixType();
    }
    Enemy_ProcessAnimSignal();
    ((RS2_Enemy_libs*)this)->Enemy_Sfx_Update();
    {
        long s = *(long*)((char*)m_vars + 0x20);
        if (s == 2) break;
        if (s == 0x27) break;
        if (s == 0x13) break;
    }
    ((RS2_Enemy_libs*)this)->Enemy_ProcessBump();
    ((RS2_Enemy_libs*)this)->Enemy_TakeShootPoints();
    ((RS2_Enemy_libs*)this)->Enemy_TakeCoverPoints();
    Enemy_SetMainInfo();
    void* mainActor = SCR_MainActorGet_C(0);
    if (mainActor == 0) goto L_C4DC;
    {
        void* mdf = OBJ_MDFGet_C((OBJ*)mainActor, 0, 0);
        if (mdf == 0) goto L_C4DC;
        void* nat = SCR_go_GetNativeObject((SCR*)mdf);
        void* ctrl = ((RS2_Pawn_Player_libs*)nat)->PawnPlr_GetController();
        if (ctrl == 0) goto L_C4DC;
        void* pc = SCR_go_GetNativeObject((SCR*)ctrl);
        object tgt = ((RS2_PlayerController_libs*)pc)->PC_GetPointedTarget();
        void* h29 = tgt.m_handle;
        if (h29 != (void*)SCR_ObjMe_C()) goto L_C344;
        if (MTH_FloatNullEpsilon_C(*(float*)((char*)m_vars + 0x1724)) != 0) {
            *(float*)((char*)m_vars + 0x1728) = TIME_Get_C();
        }
        float dtA = TIME_GetDT_C();
        *(float*)((char*)m_vars + 0x1724) = *(float*)((char*)m_vars + 0x1724) + dtA;
        object t10 = Pawn_GetHeadImpactAreaObject();
        void* h29b = t10.m_handle;
        void* u = SCR_go_GetUniverseInit();
        void* nat2 = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u + 0x13ea4));
        object o14 = ((RS2_Targetting_Manager_libs*)nat2)->TgtMgr_GetPointedObject();
        if (o14.m_handle != h29b) goto L_C35C;
        float dtB = TIME_GetDT_C();
        *(float*)((char*)m_vars + 0x172c) = *(float*)((char*)m_vars + 0x172c) + dtB;
        goto L_C35C;
    }
L_C344:
    *(float*)((char*)m_vars + 0x1724) = 0.0f;
    *(float*)((char*)m_vars + 0x172c) = 0.0f;
L_C35C:
    {
        vector t70;
        OBJ_PosGet_C((OBJ*)mainActor, &t70);
        *(vector*)((char*)m_initVars + 0xA2D0 + *(long*)((char*)m_initVars + 0xAFF0) * 0x1c) = t70;
    }
    if (MTH_FloatNullEpsilon_C(TIME_GetDT_C()) != 0) {
        *(vector*)((char*)m_initVars + 0xA2DC + *(long*)((char*)m_initVars + 0xAFF0) * 0x1c) = vector(0.0f, 0.0f, 0.0f);
        goto L_C460;
    }
    {
        float dt2 = TIME_GetDT_C();
        vector t34;
        vector t40;
        OBJ_OldPosGet_C((OBJ*)mainActor, &t34);
        OBJ_PosGet_C((OBJ*)mainActor, &t40);
        vector t4c(t40.x - t34.x, t40.y - t34.y, t40.z - t34.z);
        vector t58(t4c.x / dt2, t4c.y / dt2, t4c.z / dt2);
        *(vector*)((char*)m_initVars + 0xA2DC + *(long*)((char*)m_initVars + 0xAFF0) * 0x1c) = t58;
    }
L_C460:
    {
        float dt3 = TIME_GetDT_C();
        *(float*)((char*)m_initVars + 0xA2E8 + *(long*)((char*)m_initVars + 0xAFF0) * 0x1c) = dt3;
    }
    *(long*)((char*)m_initVars + 0xAFF0) = *(long*)((char*)m_initVars + 0xAFF0) + 1;
    *(long*)((char*)m_initVars + 0xAFF4) = *(long*)((char*)m_initVars + 0xAFF4) + 1;
    if (*(long*)((char*)m_initVars + 0xAFF0) > 0x77) {
        *(long*)((char*)m_initVars + 0xAFF0) = 0;
    }
    if (*(long*)((char*)m_initVars + 0xAFF4) > 0x78) {
        *(long*)((char*)m_initVars + 0xAFF4) = 0x78;
    }
L_C4DC:
    if (*(long*)((char*)m_vars + 0x45c) != 0) {
        void* u2 = SCR_go_GetUniverseInit();
        void* pcn = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u2 + 0x13e70));
        if (((RS2_PlayerController_libs*)pcn)->PC_GetAction() == 0x13) {
            *(long*)((char*)m_vars + 0x460) = 1;
        }
    } else {
        *(long*)((char*)m_vars + 0x460) = 0;
    }
    ((RS2_Enemy_libs*)this)->Enemy_OS_UpdateOpeningSystem();
    Enemy_UpdateBurstState();
    if (((RS2_Enemy_libs*)this)->Enemy_ShouldKick() != 0) {
        if (((RS2_Enemy_libs*)this)->Enemy_IsActionSlash() == 0) {
            object ob;
            ob.m_handle = (void*)SCR_ObjMe_C();
            void* u3 = SCR_go_GetUniverseInit();
            void* mgr = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u3 + 0x13e7c));
            if (((RS2_EnemyManager_libs*)mgr)->EnemyManager_AllowEnemyAndLaunchReflexAttack(ob) != 0) {
                ((RS2_Enemy_libs*)this)->Enemy_StopCurrentAction();
            }
            goto L_C604;
        }
    }
    if (Enemy_ShouldDodgeCrosshair() != 0) {
        if (((RS2_Enemy_libs*)this)->Enemy_ComputeDodgeLocation() != 0) {
            Enemy_GotoState_Dodge();
        }
    } else {
        if (Enemy_ShouldDodgeBullet() != 0) {
            Enemy_GotoState_DodgeBullet();
        }
    }
L_C604:
    if (((RS2_Enemy_libs*)this)->Enemy_IsLifted() == 1) {
        object o8;
        o8.m_handle = (void*)SCR_ObjMe_C();
        void* u4 = SCR_go_GetUniverseInit();
        void* mgr2 = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u4 + 0x13e7c));
        ((RS2_EnemyManager_libs*)mgr2)->EnemyManager_SetLastEnemyImpacted(o8);
    }
    ((RS2_Enemy_libs*)this)->Enemy_SuggestPlayerToParryUpdate();
    {
        vector t88;
        OBJ_PosGet_C(m_obj, &t88);
        if (*(float*)((char*)m_vars + 0x1e84) - t88.z > 100.0f) {
            Enemy_Kill(1);
        }
    }
    {
        vector t28;
        OBJ_PosGet_C(m_obj, &t28);
        if (GRID_GetBestGrid_C(&t28) != 0) {
            vector t1c;
            OBJ_PosGet_C(m_obj, &t1c);
            if (GRID_CapaGet_C(&t1c) == 0x32) {
                Enemy_Kill(1);
            }
        }
    }
    {
        char* r29p = (char*)m_vars;
        if (*(long*)(r29p + 0x570) != 0) {
            if (TIME_Get_C() - *(float*)(r29p + 0x568) > *(float*)(r29p + 0x56c)) {
                Enemy_Sfx_BuffedStop();
                *(long*)((char*)m_vars + 0x570) = 0;
            }
        }
    }
    } while (0);
}

void RS2_EnemyPuppet_libs::Enemy_InitiliazeSettings() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0x2c24) == 0) {
        *(long*)((char*)m_vars + 0x1c) = 2;
    } else {
        *(long*)((char*)m_vars + 0x1c) = 3;
    }
    *(float*)((char*)m_initVars + 0x2d40) = 1.0f;
    *(float*)((char*)m_vars + 0x4) = 10000.0f;
    *(long*)((char*)m_initVars + 0x2de0) = 0;
    *(long*)((char*)m_vars + 0x420) = 10000000;
    *(long*)((char*)m_initVars + 0x2d78) = 0;
    *(long*)((char*)m_initVars + 0x2d68) = 0;
    *(long*)((char*)m_initVars + 0x2d70) = 0;
    *(long*)((char*)m_initVars + 0x2da8) = 1;
    *(float*)((char*)m_vars + 0xa28) = 3.0f;
    *(float*)((char*)m_vars + 0x914) = 3.0f;
    *(long*)((char*)m_vars + 0x90c) = 0;
    *(long*)((char*)m_vars + 0x928) = 0;
    *(float*)((char*)m_vars + 0x1710) = 3.0f;
    *(long*)((char*)m_initVars + 0x2d98) = 0;
    *(float*)((char*)m_vars + 0x1a80) = 0.0f;
    *(float*)((char*)m_vars + 0x208) = 1.3f;
    vector v(0.0f, 0.0f, -0.15f);
    char* vars = (char*)m_vars;
    *(float*)(vars + 0x1e20) = v.x;
    *(float*)(vars + 0x1e24) = v.y;
    *(float*)(vars + 0x1e28) = v.z;
}

void RS2_EnemyPuppet_libs::Enemy_Reset() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Enemy_libs*)this)->Enemy_Reset();
    *(long*)((char*)m_vars + 0x2c2c) = 1;
}


void RS2_EnemyPuppet_libs::Enemy_AttachWeapons() {
    SCR2CPP_Context ctx(m_scr);
}


vector RS2_EnemyPuppet_libs::Pawn_GetLookAtPos() {
    SCR2CPP_Context ctx(m_scr);
    char* vars = (char*)m_vars;
    MTH_tt_Vector3 p;
    OBJ_PosGet_C(m_obj, &p);
    vector r(p.x + *(float*)(vars + 0x20c), p.y + *(float*)(vars + 0x210), p.z + *(float*)(vars + 0x214));
    r.z += *(float*)((char*)m_vars + 0x208) + *(float*)((char*)m_vars + 0x290);
    return r;
}


float RS2_EnemyPuppet_libs::Actor_GetAutoLockingRange() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_vars + 0x2c34);
}


void RS2_EnemyPuppet_libs::Enemy_InitializeArmour() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0x2c24) != 0) {
        SKL* mdf = (SKL*)OBJ_MDFGet_C(m_obj, 6, 0);
        *(long*)((char*)m_vars + 0x61c) = 7;
        *(long*)((char*)m_vars + 0x620) = 1;
        *(long*)((char*)m_vars + 0x624) = 2;
        *(long*)((char*)m_vars + 0x614) = 4;
        *(long*)((char*)m_vars + 0x618) = 4;
        *(long*)((char*)m_vars + 0x70c) = 2;
        *(long*)((char*)m_vars + 0x718) = 0x30006;
        *(float*)((char*)m_vars + 0x71c) = 1.0f;
        *(long*)((char*)m_vars + 0x720) = 0x1b;
        *(long*)((char*)m_vars + 0x724) = 0x2a;
        *(void**)((char*)m_vars + 0x72c) = SKL_ObjGetByChannel_C(mdf, 0xf);
        *(long*)((char*)m_vars + 0x734) = 1;
        *(long*)((char*)m_vars + 0x738) = 1;
        *(long*)((char*)m_vars + 0x744) = 0x30006;
        *(float*)((char*)m_vars + 0x748) = 1.0f;
        *(long*)((char*)m_vars + 0x74c) = 0x1d;
        *(long*)((char*)m_vars + 0x750) = -1;
        *(void**)((char*)m_vars + 0x758) = SKL_ObjGetByChannel_C(mdf, 0x1d);
        *(long*)((char*)m_vars + 0x760) = 1;
        *(long*)((char*)m_vars + 0x764) = 4;
        *(long*)((char*)m_vars + 0x770) = 0x30006;
        *(float*)((char*)m_vars + 0x774) = 1.0f;
        *(long*)((char*)m_vars + 0x778) = 2;
        *(long*)((char*)m_vars + 0x77c) = -1;
        *(void**)((char*)m_vars + 0x784) = SKL_ObjGetByChannel_C(mdf, 0xe);
        *(long*)((char*)m_vars + 0x78c) = 1;
        *(long*)((char*)m_vars + 0x790) = 2;
        *(long*)((char*)m_vars + 0x79c) = 0x30006;
        *(float*)((char*)m_vars + 0x7a0) = 1.0f;
        *(long*)((char*)m_vars + 0x7a4) = 0xf;
        *(long*)((char*)m_vars + 0x7a8) = -1;
        *(void**)((char*)m_vars + 0x7b0) = SKL_ObjGetByChannel_C(mdf, 0xd);
        *(long*)((char*)m_vars + 0x7b8) = 1;
    }
}

void RS2_EnemyPuppet_libs::Enemy_AddInTargettingManager() {
    SCR2CPP_Context ctx(m_scr);
}


long RS2_EnemyPuppet_libs::EnemyPuppet_Base_Init(SCR* scr) {
    return 0;
}


void RS2_EnemyPuppet_libs::Enemy_PlayAnimImpact() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_PlayAnimImpactChest_Katana();
}


void RS2_EnemyPuppet_libs::Enemy_PlayAnimIdle() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Enemy_libs*)this)->Enemy_PlayAnim(0, 0.0f);
}


void RS2_EnemyPuppet_libs::Enemy_PlayAnimDeath() {
    SCR2CPP_Context ctx(m_scr);
}


void RS2_EnemyPuppet_libs::Enemy_PlayAnimImpactChest_Katana() {
    SCR2CPP_Context ctx(m_scr);
    float f31 = 0.5f;
    long r31 = 1;
    long r30 = 2;
    long st = *(long*)((char*)m_initVars + 0x100);
    if (st >= 6) {
        if (st == 8) goto L_CDF8;
        if (st > 8) goto L_END;
        goto L_D248;
    }
    if (st == 1) goto L_CDF8;
    if (st < 1) goto L_END;
    if (st >= 4) goto L_D0E8;
    goto L_CF58;

L_CDF8:
    Enemy_SetRotationForImpactFront();
    {
        long ty = *(long*)((char*)m_initVars + 0xac);
        if (ty == 4) goto L_CE38;
        if (ty == 8) goto L_CE38;
        if (ty == 2) goto L_CE98;
        if (ty == 1) goto L_CEF8;
        goto L_END;
    }
L_CE38:
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_CE54;
        if (b0 == 4) goto L_CE70;
        goto L_END;
    }
L_CE54:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 8;
    goto L_END;
L_CE70:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 8;
    r30 = 9;
    goto L_END;
L_CE98:
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_CEB4;
        if (b0 == 4) goto L_CED0;
        goto L_END;
    }
L_CEB4:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 5;
    goto L_END;
L_CED0:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 5;
    r30 = 6;
    goto L_END;
L_CEF8:
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_CF14;
        if (b0 == 4) goto L_CF30;
        goto L_END;
    }
L_CF14:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 2;
    goto L_END;
L_CF30:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 2;
    r30 = 3;
    goto L_END;
L_CF58:
    {
        long ty = *(long*)((char*)m_initVars + 0xac);
        if (ty == 4) goto L_CF80;
        if (ty == 8) goto L_CF80;
        if (ty == 2) goto L_CFF8;
        if (ty == 1) goto L_D070;
        goto L_END;
    }
L_CF80:
    Enemy_SetRotationForImpactRight();
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_CFB4;
        if (b0 == 4) goto L_CFD0;
        goto L_END;
    }
L_CFB4:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 8;
    goto L_END;
L_CFD0:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 8;
    r30 = 9;
    goto L_END;
L_CFF8:
    Enemy_SetRotationForImpactRight();
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_D02C;
        if (b0 == 4) goto L_D048;
        goto L_END;
    }
L_D02C:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 8;
    goto L_END;
L_D048:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 8;
    r30 = 9;
    goto L_END;
L_D070:
    Enemy_SetRotationForImpactRight();
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_D0A4;
        if (b0 == 4) goto L_D0C0;
        goto L_END;
    }
L_D0A4:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 8;
    goto L_END;
L_D0C0:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 8;
    r30 = 9;
    goto L_END;
L_D0E8:
    Enemy_SetRotationForImpactBack();
    {
        long ty = *(long*)((char*)m_initVars + 0xac);
        if (ty == 4) goto L_D128;
        if (ty == 8) goto L_D128;
        if (ty == 2) goto L_D188;
        if (ty == 1) goto L_D1E8;
        goto L_END;
    }
L_D128:
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_D144;
        if (b0 == 4) goto L_D160;
        goto L_END;
    }
L_D144:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 8;
    goto L_END;
L_D160:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 8;
    r30 = 9;
    goto L_END;
L_D188:
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_D1A4;
        if (b0 == 4) goto L_D1C0;
        goto L_END;
    }
L_D1A4:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 2;
    goto L_END;
L_D1C0:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 2;
    r30 = 3;
    goto L_END;
L_D1E8:
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_D204;
        if (b0 == 4) goto L_D220;
        goto L_END;
    }
L_D204:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 5;
    goto L_END;
L_D220:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 5;
    r30 = 6;
    goto L_END;
L_D248:
    {
        long ty = *(long*)((char*)m_initVars + 0xac);
        if (ty == 4) goto L_D270;
        if (ty == 8) goto L_D270;
        if (ty == 2) goto L_D2E8;
        if (ty == 1) goto L_D360;
        goto L_END;
    }
L_D270:
    Enemy_SetRotationForImpactLeft();
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_D2A4;
        if (b0 == 4) goto L_D2C0;
        goto L_END;
    }
L_D2A4:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 8;
    goto L_END;
L_D2C0:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 8;
    r30 = 9;
    goto L_END;
L_D2E8:
    Enemy_SetRotationForImpactLeft();
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_D31C;
        if (b0 == 4) goto L_D338;
        goto L_END;
    }
L_D31C:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 8;
    goto L_END;
L_D338:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 8;
    r30 = 9;
    goto L_END;
L_D360:
    Enemy_SetRotationForImpactLeft();
    {
        long b0 = *(long*)((char*)m_initVars + 0xb0);
        if ((unsigned long)(b0 - 2) <= 1) goto L_D394;
        if (b0 == 4) goto L_D3B0;
        goto L_END;
    }
L_D394:
    f31 = *(float*)((char*)m_initVars + 0xcc) / 0.4f;
    r31 = 0;
    r30 = 8;
    goto L_END;
L_D3B0:
    f31 = (*(float*)((char*)m_initVars + 0xcc) - 0.75f) / 0.25f;
    r31 = 8;
    r30 = 9;
    goto L_END;
L_END:
    if (*(long*)((char*)m_vars + 0x2c28) > 0) {
        ACT_MixOff_C((ACT*)*(void**)((char*)m_vars + 0x18), *(long*)((char*)m_vars + 0x2c28));
        *(long*)((char*)m_vars + 0x2c28) = -1;
    }
    ((RS2_Enemy_libs*)this)->Enemy_PlayAnimForced(r31, 0.0f);
    *(long*)((char*)m_vars + 0x2c28) = ACT_MixAdd_C((ACT*)*(void**)((char*)m_vars + 0x18), r30, 0x14, f31, 0, 0);
}

void RS2_EnemyPuppet_libs::Enemy_PlayAnimWait() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Enemy_libs*)this)->Enemy_PlayAnim(0, 0.0f);
}


long RS2_EnemyPuppet_libs::EnemyPuppet_Actions_Init(SCR* scr) {
    return 0;
}


long RS2_EnemyPuppet_libs::Enemy_ProcessProtectOnTakeDamage(long) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Enemy_libs*)this)->Enemy_ProcessArmourProtectOnTakeDamage() == 0) {
        return 0;
    }
    return 1;
}


long RS2_EnemyPuppet_libs::EnemyPuppet_BehaviorImpact_Init(SCR* scr) {
    return 0;
}


RS2_EnemyPuppet_libs::RS2_EnemyPuppet_libs(SCR* scr) : RS2_EnemySword(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}


RS2_EnemyPuppet_libs::~RS2_EnemyPuppet_libs() {}


void RS2_EnemyPuppet_libs::StaticInit() {
    EnemyPuppet_Behaviour_StaticInit();
    EnemyPuppet_Base_StaticInit();
    EnemyPuppet_Actions_StaticInit();
    EnemyPuppet_BehaviorImpact_StaticInit();
}


void RS2_EnemyPuppet_libs::EnemyPuppet_Behaviour_StaticInit() {
    lbl_1_bss_C0 = LOA_pt_KeySearchRealAddress(0x07300814, 0);
}


void S_DamageContext_CopyForEmit(S_DamageContext& a, const S_DamageContext& b) { a = b; }

// NONMATCHING: 89.8% register allocation (this in r28) and some branch bodies differ
void RS2_EnemyPuppet_libs::Actor_TakeDamage(S_DamageContext ctx) {
    SCR2CPP_Context sc(m_scr);
    *(long*)((char*)m_vars + 0x458) = 0;
    object a34 = ctx.o0;
    object a38 = *(object*)&m_obj;
    long mod = OBJ_GetModifier(m_scr, a38, a34, lbl_1_bss_C8);
    if (mod == 0) return;
    void* nat = SCR_go_GetNativeObject((SCR*)mod);
    float atk = ((RS2_Pawn_Player_libs*)nat)->PawnPlr_GetAttackID();
    if (*(long*)((char*)m_initVars + 0x2d58) == 0) {
        if (-1.0f == atk) goto L_D5CC;
        if (atk == *(float*)((char*)m_vars + 0x964)) goto L_D5D8;
L_D5CC:
        *(float*)((char*)m_vars + 0x964) = atk;
        goto L_D6A0;
L_D5D8:
        return;
    }
    if (-1.0f == atk) goto L_D604;
    if (atk == *(float*)((char*)m_vars + 0x964)) goto L_D638;
L_D604:
    *(float*)((char*)m_vars + 0x964) = atk;
    if (ctx.w08 == 1) {
        *(long*)((char*)m_initVars + 0x2d20) = 1;
    } else {
        *(long*)((char*)m_initVars + 0x2d20) = 0;
    }
    goto L_D650;
L_D638:
    if (*(long*)((char*)m_initVars + 0x2d20) == 0) return;
L_D650:
    if (*(long*)((char*)m_initVars + 0x2d20) == 1) {
        void* nat2 = SCR_go_GetNativeObject((SCR*)mod);
        if (((RS2_Pawn_Player_libs*)nat2)->PawnPlr_CurHasSignal(0x118) == 0) return;
        *(long*)((char*)m_initVars + 0x2d20) = 0;
    }
L_D6A0:
    {
        S_DamageContext* d = (S_DamageContext*)((char*)m_initVars + 0x98);
        d->o0 = ctx.o0;
        d->w04 = ctx.w04; d->w08 = ctx.w08; d->w0C = ctx.w0C; d->w10 = ctx.w10; d->w14 = ctx.w14; d->w18 = ctx.w18;
        d->w1C = ctx.w1C; d->w20 = ctx.w20; d->w24 = ctx.w24; d->w28 = ctx.w28; d->w2C = ctx.w2C;
        d->f30 = ctx.f30; d->f34 = ctx.f34; d->f38 = ctx.f38; d->f3C = ctx.f3C;
        d->v40 = ctx.v40;
        d->v4C = ctx.v4C;
        d->v58 = ctx.v58;
        d->f64 = ctx.f64; d->w68 = ctx.w68; d->w6C = ctx.w6C; d->result = ctx.result;
    }
    object o30;
    o30.m_handle = (void*)SCR_MainActorGet_C(0);
    *(long*)((char*)m_initVars + 0x100) = ((RS2_Enemy_libs*)this)->Enemy_ComputeAttackerQuadrant(o30);
    *(long*)((char*)m_initVars + 0x2d20) = 0;
    object o2c;
    o2c.m_handle = (void*)SCR_ObjMe_C();
    void* u = SCR_go_GetUniverseInit();
    void* mgr = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u + 0x13e7c));
    ((RS2_EnemyManager_libs*)mgr)->EnemyManager_SetLastEnemyImpacted(o2c);
    if (*(long*)((char*)m_vars + 0x59c) != 0) {
        Enemy_ProcessImpactLocation();
    }
    {
        long k = 0x10;
        for (int n = 0; n < 4; n++) {
            *(long*)((char*)m_vars + k + 0x4ac) = *(long*)((char*)m_vars + k + 0x4a8);
            k -= 4;
        }
    }
    *(long*)((char*)m_vars + 0x4ac) = *(long*)((char*)m_initVars + 0xac);
    if (*(long*)((char*)m_vars + 0x2c24) != 0) {
        if (*(long*)((char*)m_vars + 0x618) >= 0) {
            if (Enemy_ProcessProtectOnTakeDamage(0) != 0) {
                object o28;
                o28.m_handle = (void*)SCR_ObjMe_C();
                void* nat3 = SCR_go_GetNativeObject((SCR*)mod);
                void* ctrl3 = ((RS2_Pawn_Player_libs*)nat3)->PawnPlr_GetController();
                void* pc3 = SCR_go_GetNativeObject((SCR*)ctrl3);
                ((RS2_PlayerController_libs*)pc3)->PC_NotifyHit(0, o28);
                if (*(long*)((char*)m_initVars + 0xa0) == 1) {
                    if (*(long*)((char*)m_initVars + 0xb0) == 3) {
                        object o24;
                        o24.m_handle = (void*)SCR_ObjMe_C();
                        void* u5 = SCR_go_GetUniverseInit();
                        void* mgr5 = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u5 + 0x13e7c));
                        ((RS2_EnemyManager_libs*)mgr5)->EnemyManager_OS_NotifyAction(o24, 1);
                    } else if (*(long*)((char*)m_initVars + 0xb0) == 4) {
                        object o20;
                        o20.m_handle = (void*)SCR_ObjMe_C();
                        void* u6 = SCR_go_GetUniverseInit();
                        void* mgr6 = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u6 + 0x13e7c));
                        ((RS2_EnemyManager_libs*)mgr6)->EnemyManager_OS_NotifyAction(o20, 3);
                    }
                } else if (*(long*)((char*)m_initVars + 0xa0) == 2) {
                    object o1c;
                    o1c.m_handle = (void*)SCR_ObjMe_C();
                    void* u7 = SCR_go_GetUniverseInit();
                    void* mgr7 = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u7 + 0x13e7c));
                    ((RS2_EnemyManager_libs*)mgr7)->EnemyManager_OS_NotifyAction(o1c, 6);
                }
                Enemy_InformEnemyManagerToStartFighting(1);
                Enemy_GotoState_Impact();
                return;
            }
        }
    }
    Enemy_InformEnemyManagerToStartFighting(1);
    if (mod != 0) {
        object o18;
        o18.m_handle = (void*)SCR_ObjMe_C();
        void* nat4 = SCR_go_GetNativeObject((SCR*)mod);
        void* ctrl4 = ((RS2_Pawn_Player_libs*)nat4)->PawnPlr_GetController();
        void* pc4 = SCR_go_GetNativeObject((SCR*)ctrl4);
        ((RS2_PlayerController_libs*)pc4)->PC_NotifyHit(1, o18);
        if (*(long*)((char*)m_initVars + 0xa0) == 1) {
            long b0 = *(long*)((char*)m_initVars + 0xb0);
            if ((unsigned long)(b0 - 2) <= 1) {
                object o14;
                o14.m_handle = (void*)SCR_ObjMe_C();
                void* u8 = SCR_go_GetUniverseInit();
                void* mgr8 = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u8 + 0x13e7c));
                ((RS2_EnemyManager_libs*)mgr8)->EnemyManager_OS_NotifyAction(o14, 0);
            } else if (b0 == 4) {
                object o10;
                o10.m_handle = (void*)SCR_ObjMe_C();
                void* u9 = SCR_go_GetUniverseInit();
                void* mgr9 = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u9 + 0x13e7c));
                ((RS2_EnemyManager_libs*)mgr9)->EnemyManager_OS_NotifyAction(o10, 2);
            }
        } else if (*(long*)((char*)m_initVars + 0xa0) == 2) {
            object oc;
            oc.m_handle = (void*)SCR_ObjMe_C();
            void* u10 = SCR_go_GetUniverseInit();
            void* mgr10 = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u10 + 0x13e7c));
            ((RS2_EnemyManager_libs*)mgr10)->EnemyManager_OS_NotifyAction(oc, 5);
        } else if (*(long*)((char*)m_initVars + 0xa0) == 8) {
            object o8;
            o8.m_handle = (void*)SCR_ObjMe_C();
            void* u11 = SCR_go_GetUniverseInit();
            void* mgr11 = SCR_go_GetNativeObject((SCR*)*(void**)((char*)u11 + 0x13e7c));
            ((RS2_EnemyManager_libs*)mgr11)->EnemyManager_OS_NotifyAction(o8, 10);
        }
    }
    *(long*)((char*)m_vars + 0x1dcc) = 0;
    {
        vector zv;
        zv.x = 0.0f;
        zv.y = 0.0f;
        zv.z = 0.0f;
        *(vector*)((char*)m_vars + 0x1dc0) = zv;
    }
    if (*(long*)((char*)m_vars + 0x618) <= 0) {
        long u3c;
        Enemy_Sfx_Hit(u3c);
    }
    Enemy_GotoState_Impact();
}

void RS2_EnemyPuppet_libs::EnemyPuppet_BehaviorImpact_StaticInit() {
    lbl_1_bss_C8 = 0x10000136;
}


void RS2_EnemyPuppet_libs::EnemyPuppet_Base_StaticInit() {}


void RS2_EnemyPuppet_libs::EnemyPuppet_Actions_StaticInit() {}
