#pragma pool_data on
#pragma merge_float_consts on
#include "ai2cpp/scr2cpp.h"
// The unit's .bss (pooled): 46 words written by Enemy_Behaviour_StaticInit; the objects at +0x44/+0x64/+0x78/+0x94
// are constructed by the unit's static initializer (fn_1_355D8).
long lbl_1_bss_110;
unsigned long lbl_1_bss_114;
unsigned long lbl_1_bss_118;
unsigned long lbl_1_bss_11C;
unsigned long lbl_1_bss_120;
unsigned long lbl_1_bss_124;
unsigned long lbl_1_bss_128;
unsigned long lbl_1_bss_12C;
unsigned long lbl_1_bss_130;
unsigned long lbl_1_bss_134;
unsigned long lbl_1_bss_138;
unsigned long lbl_1_bss_13C;
unsigned long lbl_1_bss_140;
unsigned long lbl_1_bss_144;
unsigned long lbl_1_bss_148;
unsigned long lbl_1_bss_14C;
unsigned long lbl_1_bss_150;
object lbl_1_bss_154;
unsigned long lbl_1_bss_158;
unsigned long lbl_1_bss_15C;
unsigned long lbl_1_bss_160;
unsigned long lbl_1_bss_164;
unsigned long lbl_1_bss_168;
unsigned long lbl_1_bss_16C;
unsigned long lbl_1_bss_170;
object lbl_1_bss_174;
unsigned long lbl_1_bss_178;
unsigned long lbl_1_bss_17C;
unsigned long lbl_1_bss_180;
unsigned long lbl_1_bss_184;
object lbl_1_bss_188;
unsigned long lbl_1_bss_18C;
unsigned long lbl_1_bss_190;
unsigned long lbl_1_bss_194;
unsigned long lbl_1_bss_198;
unsigned long lbl_1_bss_19C;
unsigned long lbl_1_bss_1A0;
object lbl_1_bss_1A4;
unsigned long lbl_1_bss_1A8;
unsigned long lbl_1_bss_1AC;
unsigned long lbl_1_bss_1B0;
unsigned long lbl_1_bss_1B4;
unsigned long lbl_1_bss_1B8;
unsigned long lbl_1_bss_1BC;
#define lbl_1_bss_154 (*(OBJ**)&lbl_1_bss_154)
#define lbl_1_bss_174 (*(OBJ**)&lbl_1_bss_174)
#define lbl_1_bss_188 (*(OBJ**)&lbl_1_bss_188)

struct S_DamageContext;
struct S_FightEvent;
struct SCR_tt_Trigger_;
struct MDF;

class RS2_Enemy_libs : public SCR2CPP_BaseModel {
public:
    char pad8[0x78 - 0x8];
    void* m_vars;       // 0x78
    void* m_initVars;   // 0x7C
    void* m_staticVars; // 0x80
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
    virtual long Enemy_GetAnimMixImpact();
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
    virtual long Enemy_GetAnimMixShoot();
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
    virtual long Enemy_ShouldStartBurst();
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
    long Enemy_IsMyTargetSeeMeFront();
    void Enemy_ProcessImpactWithNPCProjetedOnGround(object, long);
    void Enemy_ResetAttack();
    long Enemy_CanBeDamagedByTargetBullet();
    void Enemy_Recycle();
    void Enemy_PlaySound(long);
    long Enemy_GetCurrentStanceType();
    long Enemy_CheckFKAvailableForContext(long, long);
    void Enemy_Scale(float);
    void Enemy_ActiveGridTag_OldPos(long);
    void Enemy_ActiveGridTag_CurrentPos(long);
    void Enemy_ApplyMoverTranslation();
    void Enemy_UpdateLeanDirX();
    void Enemy_UpdateNavigationSpeed();
    void Enemy_SightUpdate();
    long Enemy_IsActionGridMove();
    void Enemy_TakeShootPoints();
    void Enemy_TakeCoverPoints();
    void Enemy_OS_UpdateOpeningSystem();
    long Enemy_ShouldKick();
    long Enemy_IsActionSlash();
    long Enemy_ComputeDodgeLocation();
    long Enemy_IsLifted();
    void Enemy_SuggestPlayerToParryUpdate();
    void Enemy_StopCurrentAction();
    void Enemy_Sfx_Update();
    long Enemy_ComputeAttackerQuadrant(object);
    void Enemy_AnimMixType_Off(long);
    long Enemy_AnimMixType_Add(long);
    void Enemy_UpdateAnimMixType();
    void Enemy_ProcessBump();
    void Enemy_CheckCyclingCollision();
    long Enemy_CheckNotRunningTooLong();
    void Enemy_StartGrab(object);
    void Enemy_StartFKSynchro(object);
    void Enemy_AuthorizeHeal(long);
    void Enemy_NotifyEntryMoveStart();
    void Enemy_NotifyEntryMoveEnd();
    void Enemy_UpdateTurretLock();
    void Enemy_Behaviour_StaticInit();
    long Enemy_Behaviour_Init(SCR*);
    long Enemy_iGetPawnType();
    long Enemy_AcceptOrderFromEnemyManager();
    long Enemy_AcceptToBeMovedByEnemyManager();
    void Enemy_SetAcceptOrderFromEnemyManager(long);
    object Enemy_GetTarget();
    long Enemy_GetCurrentState();
    long Enemy_GetNavigationState();
    float Enemy_GetDistTargetLocation();
    long Enemy_HasArmure();
    long Enemy_IsVisible();
};


struct ACT;
void ACT_MixOff_C(ACT*, long);
long ACT_MixFinished_C(ACT*, long);
float ACT_CurPlaySpeedGet_C(ACT*);
void ACT_MixPlaySpeedSet_C(ACT*, long, float);

#define VW(off) (*(long*)((char*)m_vars + (off)))
#define VF(off) (*(float*)((char*)m_vars + (off)))
void ACT_MixChannelAdd_C(ACT*, long, long);
long ACT_MixAdd_C(ACT*, long, long, float, long, long);
long MTH_FloatNullEpsilon_C(float);








struct DYN;
struct MDF;
struct ACT;
extern unsigned long lbl_1_bss_114;
extern unsigned long lbl_1_bss_150;
long DYN_HasWallReport_C(DYN*);
long DYN_WallReportNumberGet_C(DYN*);
MDF* DYN_ReportGetI_C(DYN*, long, long, long);
SCR* MDF_OwnerGet_C(MDF*);
long SCR_ObjMe_C();
long SCR_IsModel_C(SCR*, unsigned long);
float ACT_ItemCurTimeRatioGet_C(ACT*);
float TIME_GetDT_C();
void* OBJ_MDFGet_C(OBJ*, long, long);
void* SCR_go_GetNativeObject(SCR*);
class RS2_Breakable_libs {
public:
    void Breakable_DestroyWithLift();
};


#define IV(off) (*(long*)((char*)m_initVars + (off)))
#define IF(off) (*(float*)((char*)m_initVars + (off)))


extern unsigned long lbl_1_bss_1D0;
float TIME_Get_C();
struct SCR_tt_Trigger_ { char pad[0xE0]; };
long SCR_IsValidTrigger_C(SCR_tt_Trigger_*);
void SCR_CallTrigger_C(SCR_tt_Trigger_*);
void* SCR_go_GetUniverseInit();
class RS2_Hud_libs {
public:
    long Hud_IsFadeOutFinished();
    void RS2_Hud_FinishKillTooltips_NotifyFinishKill(long, long);
    long Hud_Tutorial_Spoiler_IsTutoSpoilerActivated(object);
    void Hud_Tutorial_Spoiler_AllowShowTutoNPC(object, long);
};
#include "ai2cpp/damage.h"
class RS2_Pawn_libs {
public:
    void Pawn_Component_Display(long);
    void Pawn_SetImpactAreaColmap(object);
    long Pawn_GetMeleeAttackDir();
    long Pawn_GetMeleeAttackType();
    long Pawn_GetOrientation();
};
struct S_FightEvent {
    long a; long b;
    S_FightEvent() {}
    ~S_FightEvent() {}
};
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
class FightShootPoint_libs {
public:
    float FightShootPoint_GedMaxDistFromShootPoint();
};
OBJ* OBJ_MDFGetByID_C(OBJ*, long, long);
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
float MTH_VecDistance_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
class RS2_PlayerController_libs {
public:
    void PC_SetFightingTurrets(long);
    long PC_GetCurrentHiddenMoveID();
    object PC_GetPointedTarget();
    long PC_GetAction();
};
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_GetController();
};
class RS2_Targetting_Manager_libs {
public:
    object TgtMgr_GetPointedObject();
};
class RS2_EnemyManager_libs {
public:
    long EnemyManager_AllowEnemyAndLaunchReflexAttack(object);
    void EnemyManager_SetLastEnemyImpacted(object);
};
class RS2_StatManager_libs {
public:
    void StatManager_SetCurrentFinishKill(long, long);
};
class RS2_AutoTracking_libs {
public:
    void RS2_AutoTracking_Notify_FinishKill(long, long);
};
struct MDF;
long MDF_ControlApplySet_C(MDF*, long);
void* OBJ_MDFGet_C(OBJ*, long, long);
OBJ* SCR_MainActorGet_C(long);
long OBJ_IsDuplicated_C(OBJ*);
void OBJ_Destroy_C(OBJ*);
float MTH_FloatAbs_C(float);
class RS2_SfxManager_libs {
public:
    long SfxManager_Fx_Launch(object, long, object, long, object, vector, vector, vector, vector, long, float, float, long);
    object SfxManager_GetFxObjectInstance(long);
    void SfxManager_Fx_SetId_StopThenFree(object, long);
};
long MTH_VecNullEpsilon_C(MTH_tt_Vector3*);
void OBJ_SightSet_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
extern long lbl_1_bss_110;
long LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
long GRID_GetBestGrid_C(MTH_tt_Vector3*);
long GRID_CapaGet_C(MTH_tt_Vector3*);
void MTH_VecLocalToGlobal_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void ACT_MBRotGet_C(ACT*, MTH_tt_Vector3*);
void OBJ_OldPosGet_C(OBJ*, MTH_tt_Vector3*);
long ACT_CurGet_C(ACT*);
long ACT_CurFinished_C(ACT*);
void OBJ_SightSet_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);

long RS2_Enemy_libs::Enemy_AnimMixType_IsAvailable(long idx) {
    SCR2CPP_Context ctx(m_scr);
    switch (idx) {
    case 0:
        return 1;
    case 2:
        if (Enemy_IsMyTargetSeeMeFront()) {
            return 1;
        }
        break;
    }
    return 0;
}

void RS2_Enemy_libs::Enemy_AnimMixType_Off(long idx) {
    SCR2CPP_Context ctx(m_scr);
    ACT_MixOff_C((ACT*)VW(0x18), *(long*)((char*)m_vars + 0x9d4 + idx * 4));
    *(long*)((char*)m_vars + 0x9d4 + idx * 4) = -1;
    VW(0x9ec)--;
}

long RS2_Enemy_libs::Enemy_AnimMixType_Add(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (!Enemy_AnimMixType_IsAvailable(idx)) {
        return 0;
    }
    long anim = -1;
    switch (idx) {
    case 0:
        anim = Enemy_GetAnimMixImpact();
        break;
    case 2:
        anim = Enemy_GetAnimMixShoot();
        break;
    }
    if (anim == -1) {
        return 0;
    }
    long off = idx * 4;
    if (MTH_FloatNullEpsilon_C(*(float*)((char*)m_vars + off + 0x9f0))) {
        return 0;
    }
    if (*(long*)((char*)m_vars + 0x9d4 + off) != -1) {
        Enemy_AnimMixType_Off(idx);
        *(long*)((char*)m_vars + 0x9e0 + off) += 1;
    }
    switch (idx) {
    case 0:
        *(long*)((char*)m_vars + 0x9d4 + off) = ACT_MixAdd_C((ACT*)VW(0x18), anim, 0xc, *(float*)((char*)m_vars + off + 0x9f0), 4, 4);
        VW(0x9ec) += 1;
        return 1;
    case 2:
        *(long*)((char*)m_vars + 0x9d4 + off) = ACT_MixAdd_C((ACT*)VW(0x18), anim, 8, *(float*)((char*)m_vars + off + 0x9f0), 0, 0);
        ACT_MixChannelAdd_C((ACT*)VW(0x18), *(long*)((char*)m_vars + 0x9d4 + off), 0x21);
        ACT_MixChannelAdd_C((ACT*)VW(0x18), *(long*)((char*)m_vars + 0x9d4 + off), 0x2a);
        ACT_MixChannelAdd_C((ACT*)VW(0x18), *(long*)((char*)m_vars + 0x9d4 + off), 0x22);
        ACT_MixChannelAdd_C((ACT*)VW(0x18), *(long*)((char*)m_vars + 0x9d4 + off), 0x2c);
        ACT_MixChannelAdd_C((ACT*)VW(0x18), *(long*)((char*)m_vars + 0x9d4 + off), 0x20);
        VW(0x9ec) += 1;
        return 1;
    }
    return 0;
}

void RS2_Enemy_libs::Enemy_UpdateAnimMixType() {
    SCR2CPP_Context ctx(m_scr);
    if (VW(0x9ec) == 0) {
        return;
    }
    for (long i = 0; i < 3; i++) {
        long mix = *(long*)((char*)m_vars + 0x9d4 + i * 4);
        if (mix > 0) {
            if (ACT_MixFinished_C((ACT*)VW(0x18), mix)) {
                if (i == 0) {
                    VW(0x9fc) = 0;
                }
                Enemy_AnimMixType_Off(i);
                *(long*)((char*)m_vars + 0x9e0 + i * 4) = 0;
            } else {
                ACT_MixPlaySpeedSet_C((ACT*)VW(0x18), mix, ACT_CurPlaySpeedGet_C((ACT*)VW(0x18)));
            }
        }
    }
}

void RS2_Enemy_libs::Enemy_ProcessBump() {
    SCR2CPP_Context ctx(m_scr);
    DYN* dyn = (DYN*)OBJ_MDFGet_C(m_obj, 0x15, 0);
    if (dyn && DYN_HasWallReport_C(dyn) && VW(0x20) == 0xd) {
        long n = DYN_WallReportNumberGet_C(dyn);
        for (long i = 0; i < n; i++) {
            MDF* rep = DYN_ReportGetI_C(dyn, 0, 1, 0xce);
            if (!rep) {
                continue;
            }
            SCR* owner = MDF_OwnerGet_C(rep);
            if ((unsigned long)owner == (unsigned long)SCR_ObjMe_C()) {
                continue;
            }
            owner = (SCR*)OBJ_MDFGet_C((OBJ*)owner, 0, 0);
            if (!owner) {
                continue;
            }
            if (SCR_IsModel_C(owner, lbl_1_bss_150)) {
                if (ACT_ItemCurTimeRatioGet_C((ACT*)VW(0x18)) <= 0.32f) {
                    if (ACT_ItemCurTimeRatioGet_C((ACT*)VW(0x18)) <= 0.23f) {
                        long me = SCR_ObjMe_C();
                        ((RS2_Enemy_libs*)SCR_go_GetNativeObject(owner))->Enemy_ProcessImpactWithNPCProjetedOnGround(*(object*)&me, 0x1b);
                    } else {
                        long me = SCR_ObjMe_C();
                        ((RS2_Enemy_libs*)SCR_go_GetNativeObject(owner))->Enemy_ProcessImpactWithNPCProjetedOnGround(*(object*)&me, 0x1a);
                    }
                }
            } else if (SCR_IsModel_C(owner, lbl_1_bss_114)) {
                ((RS2_Breakable_libs*)SCR_go_GetNativeObject(owner))->Breakable_DestroyWithLift();
            }
        }
    }
}

void RS2_Enemy_libs::Enemy_CheckCyclingCollision() {
    SCR2CPP_Context ctx(m_scr);
    DYN* dyn = (DYN*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x15, 0);
    if (dyn && DYN_HasWallReport_C(dyn)) {
        MDF* rep = DYN_ReportGetI_C(dyn, 0, 1, 0xce);
        if ((unsigned long)rep != (unsigned long)IV(0x2d30)) {
            IV(0x2d30) = (long)rep;
            IF(0x2d2c) = 0.0f;
        } else if (rep) {
            IF(0x2d2c) += TIME_GetDT_C();
        }
    }
}

void RS2_Enemy_libs::Enemy_UpdateBurstState() {
    SCR2CPP_Context ctx(m_scr);
    if (VW(0x580)) {
        if (Enemy_ShouldStartBurst()) {
            Enemy_StartBurst();
        }
    }
}

void RS2_Enemy_libs::Enemy_ProcessPlayerBehaviour() {
    SCR2CPP_Context ctx(m_scr);
}

long RS2_Enemy_libs::Enemy_IsTutoSpoilerAllowed() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

struct TK_ObjFromHandle : object { TK_ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object TK_ObjMe() { return TK_ObjFromHandle(SCR_ObjMe_C()); }
inline vector TK_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector TK_OldPosOf(OBJ* o) { vector r; OBJ_OldPosGet_C(o, &r); return r; }
inline const vector& TK_Ref2(const vector& v, const vector*) { return v; }
#define IVEC(idx) ((vector*)((char*)m_initVars + 0xA2D0 + (idx) * 0x1c))
#define IVEC2(idx) ((vector*)((char*)m_initVars + 0xA2DC + (idx) * 0x1c))
#define IFL(idx) ((float*)((char*)m_initVars + 0xA2E8 + (idx) * 0x1c))
// NONMATCHING: 99.8% only r29/r30 choice for the m_initVars/m_vars pointer cached across TIME_GetDT_C / TIME_Get_C (target r29, ours r30)
void RS2_Enemy_libs::Enemy_ProcessTick() {
    SCR2CPP_Context ctx(m_scr);
    vector p0b8;
    float now = TIME_Get_C();
    TIME_GetDT_C();
    if (VW(0x20) != 2) {
        Enemy_Scale(IF(0x2d40));
    }
    if (VW(0x18) != 0 && ACT_CurGet_C((ACT*)VW(0x18)) >= 0) {
        IV(0x2e08) = ACT_CurFinished_C((ACT*)VW(0x18));
    } else {
        IV(0x2e08) = 1;
        return;
    }
    if (VW(0x0) != 0) {
        Enemy_ActiveGridTag_OldPos(0);
        Enemy_ActiveGridTag_CurrentPos(1);
        VW(0x16fc) = VW(0x16f8);
        vector vold;
        OBJ_OldPosGet_C(m_obj, &vold);
        *(vector*)((char*)m_vars + 0x16e4) = vold;
    }
    if (IF(0x2e84) <= 0.0f) {
        IV(0x2e7c) = 0;
    } else {
        float dt = TIME_GetDT_C();
        IF(0x2e84) = IF(0x2e84) - dt;
    }
    if (IV(0x2e54) > 0 && VW(0x20) != 0xe && (now - IF(0x2edc)) > IF(0x2e58)) {
        IV(0x2e54) = 0;
    }
    if (IV(0x2e68) > 0 && VW(0x20) != 0xe && (now - IF(0x2edc)) > IF(0x2e6c)) {
        IV(0x2e68) = 0;
    }
    if (IF(0x2e8c) <= 0.0f) {
        IV(0x2e90) = 0;
    } else {
        float dt = TIME_GetDT_C();
        IF(0x2e8c) = IF(0x2e8c) - dt;
    }
    Enemy_ApplyMoverTranslation();
    Enemy_UpdateLeanDirX();
    Enemy_UpdateNavigationSpeed();
    Enemy_SightUpdate();
    Enemy_CheckCyclingCollision();
    if (VW(0x18) != 0) {
        Enemy_UpdateAnimMixType();
        if (!Enemy_IsActionGridMove()) {
            vector ga0;
            vector r94;
            vector a88(0.0f, 0.0f, 1.0f);
            ACT_MBRotGet_C((ACT*)VW(0x18), &r94);
            MTH_VecLocalToGlobal_C(m_obj, &r94, &ga0);
            OBJ_SightSet_C(m_obj, &ga0, &a88);
        }
    }
    Enemy_ProcessAnimSignal();
    Enemy_Sfx_Update();
    if (VW(0x20) == 2 || VW(0x20) == 0x27 || VW(0x20) == 0x13) {
        return;
    }
    Enemy_ProcessBump();
    Enemy_ProcessPlayerBehaviour();
    Enemy_TakeShootPoints();
    Enemy_TakeCoverPoints();
    Enemy_SetMainInfo();
    OBJ* ma = SCR_MainActorGet_C(0);
    if (ma != 0) {
        void* mdf = OBJ_MDFGet_C(ma, 0, 0);
        if (mdf != 0) {
            long ctrl = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mdf))->PawnPlr_GetController();
            if (ctrl != 0) {
                object tgt = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)ctrl))->PC_GetPointedTarget();
                long t29 = (long)tgt.m_handle;
                if ((unsigned long)t29 == (unsigned long)SCR_ObjMe_C()) {
                    if (MTH_FloatNullEpsilon_C(VF(0x1724))) {
                        VF(0x1728) = TIME_Get_C();
                    }
                    float dtA = TIME_GetDT_C();
                    VF(0x1724) = VF(0x1724) + dtA;
                    long t2 = (long)Pawn_GetHeadImpactAreaObject().m_handle;
                    object tgt2 = ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))->TgtMgr_GetPointedObject();
                    if ((unsigned long)tgt2.m_handle == (unsigned long)t2) {
                        float dtB = TIME_GetDT_C();
                        VF(0x172c) = VF(0x172c) + dtB;
                    }
                } else {
                    VF(0x1724) = 0.0f;
                    VF(0x172c) = 0.0f;
                }
                *IVEC(IV(0xAFF0)) = TK_PosOf(ma);
                if (MTH_FloatNullEpsilon_C(TIME_GetDT_C())) {
                    *IVEC2(IV(0xAFF0)) = vector(0.0f, 0.0f, 0.0f);
                } else {
                    float dt2 = TIME_GetDT_C();
                    vector* g;
                    *IVEC2(IV(0xAFF0)) = TK_Ref2(vector(g->x / dt2, g->y / dt2, g->z / dt2), g = &(TK_PosOf(ma) - TK_OldPosOf(ma)));
                }
                *IFL(IV(0xAFF0)) = TIME_GetDT_C();
                IV(0xAFF0) += 1;
                IV(0xAFF4) += 1;
                if (IV(0xAFF0) > 0x77) {
                    IV(0xAFF0) = 0;
                }
                if (IV(0xAFF4) > 0x78) {
                    IV(0xAFF4) = 0x78;
                }
            }
        }
    }
    if (VW(0x45c) != 0) {
        if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))->PC_GetAction() == 0x13) {
            VW(0x460) = 1;
        }
    } else {
        VW(0x460) = 0;
    }
    Enemy_OS_UpdateOpeningSystem();
    Enemy_UpdateBurstState();
    if (Enemy_ShouldKick() && !Enemy_IsActionSlash()) {
        long me = SCR_ObjMe_C();
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_AllowEnemyAndLaunchReflexAttack(*(object*)&me)) {
            Enemy_StopCurrentAction();
        }
    } else {
        if (Enemy_ShouldDodgeCrosshair()) {
            if (Enemy_ComputeDodgeLocation()) {
                Enemy_GotoState_Dodge();
            }
        } else {
            if (Enemy_ShouldDodgeBullet()) {
                Enemy_GotoState_DodgeBullet();
            }
        }
    }
    if (Enemy_IsLifted() == 1) {
        long me2 = SCR_ObjMe_C();
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_SetLastEnemyImpacted(*(object*)&me2);
    }
    Enemy_SuggestPlayerToParryUpdate();
    OBJ_PosGet_C(m_obj, &p0b8);
    if (VF(0x1e84) - p0b8.z > 100.0f) {
        Enemy_Kill(1);
    }
    if (GRID_GetBestGrid_C(&TK_PosOf(m_obj))) {
        if (GRID_CapaGet_C(&TK_PosOf(m_obj)) == 0x32) {
            Enemy_Kill(1);
        }
    }
    if (VW(0x570) != 0) {
        if (TIME_Get_C() - VF(0x568) > VF(0x56c)) {
            Enemy_Sfx_BuffedStop();
            VW(0x570) = 0;
        }
    }
    long ma2 = (long)SCR_MainActorGet_C(0);
    IV(0x2e24) = Enemy_ComputeAttackerQuadrant(*(object*)&ma2);
    long me3 = SCR_ObjMe_C();
    if (((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_Tutorial_Spoiler_IsTutoSpoilerActivated(*(object*)&me3)) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_Tutorial_Spoiler_AllowShowTutoNPC(TK_ObjMe(), Enemy_IsTutoSpoilerAllowed());
    }
}

long RS2_Enemy_libs::Enemy_CheckNotRunningTooLong() {
    SCR2CPP_Context ctx(m_scr);
    if (IV(0x2ec0) != 0) {
        if (VW(0xa20) == 2) {
            if (TIME_Get_C() - VF(0xa2c) > 5.0f) {
                if (Enemy_IsAttacking()) {
                    VF(0xa2c) = TIME_Get_C();
                    Enemy_ResetAttack();
                    return 1;
                }
            }
        }
    }
    return 0;
}

// switch with dead float self-assignments: keeps the original compare chain (cases emptied after branch layout)
void RS2_Enemy_libs::Pawn_ProcessEnemyMeleeAttackStart(object) {
    SCR2CPP_Context ctx(m_scr);
    if (VW(0x59c) != 0) {
        ((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)VW(0x59c)))->Pawn_GetMeleeAttackDir();
        ((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)VW(0x59c)))->Pawn_GetMeleeAttackType();
        long o = ((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)VW(0x59c)))->Pawn_GetOrientation();
        float f = 0.0f;
        switch (o) { case 1: f = f; break; case 2: f = f; break; case 3: f = f; break; }
    }
}

void RS2_Enemy_libs::Pawn_ProcessEnemyMeleeAttackImpact(object) {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Pawn_ProcessEnemyShootStart(const object o) {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_CanBeDamagedByTargetBullet()) {
        unsigned long raw[0x74 / 4];
        raw[0] = (unsigned long)o.m_handle;
        raw[2] = 2;
        ((float*)raw)[0x38 / 4] = 30.0f;
        Actor_TakeDamage(*(S_DamageContext*)raw);
    }
}

void RS2_Enemy_libs::Pawn_ProcessMyMeleeAttackParried(const object o) {
    SCR2CPP_Context ctx(m_scr);
    object none;
    ((RS2_Pawn_libs*)this)->Pawn_SetImpactAreaColmap(none);
    S_DamageContext dmg;
    (*(long*)&dmg.o0) = (long)o.m_handle;
    dmg.w08 = 3;
    Actor_TakeDamage(dmg);
}

void RS2_Enemy_libs::Enemy_StartGrab(object o) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 0x179c) = (long)o.m_handle;
    vector sight;
    OBJ_SightGet_C(m_obj, &sight);
    *(vector*)((char*)m_vars + 0x17a0) = sight;
    Enemy_GotoState_Grab();
}

void RS2_Enemy_libs::Enemy_StartFKSynchro(object o) {
    SCR2CPP_Context ctx(m_scr);
    VW(0x179c) = (long)o.m_handle;
    vector sight;
    OBJ_SightGet_C(m_obj, &sight);
    *(vector*)((char*)m_vars + 0x17a0) = sight;
    VW(0x17c4) = 0;
    SCR* pc = *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70);
    long hm;
    long st = Enemy_GetCurrentStanceType();
    hm = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(pc))->PC_GetCurrentHiddenMoveID();
    VW(0x17d4) = Enemy_CheckFKAvailableForContext(st, hm);
    ((RS2_StatManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_174, 0, 0)))->StatManager_SetCurrentFinishKill(st, hm);
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->RS2_Hud_FinishKillTooltips_NotifyFinishKill(st, hm);
    OBJ* mdf154 = lbl_1_bss_154;
    ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(mdf154, 0, 0)))->RS2_AutoTracking_Notify_FinishKill(((RS2_PlayerController_libs*)SCR_go_GetNativeObject(pc))->PC_GetCurrentHiddenMoveID(), Enemy_GetCurrentStanceType());
    MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C(m_obj, 0x15, 0), 0);
    VW(0x200) = 0;
    Enemy_GotoState_FinishKillSynchro();
}

void RS2_Enemy_libs::Enemy_AuthorizeHeal(long) {
    SCR2CPP_Context ctx(m_scr);
}

long RS2_Enemy_libs::Actor_NotifyFightEvent(S_FightEvent) {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long RS2_Enemy_libs::Enemy_NotifyFightEventUsingOSAction(object o, long l) {
    SCR2CPP_Context ctx(m_scr);
    S_FightEvent ev;
    ev.a = (long)o.m_handle;
    ev.b = l;
    return Actor_NotifyFightEvent(ev);
}

void RS2_Enemy_libs::Enemy_NotifyOffscreenRelockSuccess() {
    SCR2CPP_Context ctx(m_scr);
    VW(0x23c) = 1;
}

void RS2_Enemy_libs::Enemy_NotifyPlayerPowerAction(long) {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_NotifyEntryMoveStart() {
    SCR2CPP_Context ctx(m_scr);
    if (IV(0xb14c) == 0) {
        IV(0xb14c) = 1;
        IV(0xb150) = 1;
    }
}

void RS2_Enemy_libs::Enemy_NotifyEntryMoveEnd() {
    SCR2CPP_Context ctx(m_scr);
    IV(0xb150) = 0;
}

void RS2_Enemy_libs::Enemy_NotifyNearCliff() {
    SCR2CPP_Context ctx(m_scr);
    if (VW(0x0) == 0) {
        return;
    }
    long st = VW(0x20);
    if (st == 0x26 || st == 0xd || st == 0x21 || (st == 8 && IV(0xb0) > 2)) {
        IV(0x2ec4) = 1;
        Enemy_Kill(1);
    } else if (st == 0x11) {
        IV(0x2ec4) = 1;
    }
}

void RS2_Enemy_libs::Enemy_UpdateTurretLock() {
    SCR2CPP_Context ctx(m_scr);
    if (VW(0x2b90) != 0) {
        OBJ* ma = SCR_MainActorGet_C(0);
        if (ma != 0) {
            vector p1;
            OBJ_PosGet_C(ma, &p1);
            vector p2;
            OBJ_PosGet_C(m_obj, &p2);
            if (MTH_FloatAbs_C(p1.z - p2.z) <= 1.0f) {
                float d = MTH_VecDistance_C(&p1, &p2);
                if (d <= VF(0x2b94)) {
                    VW(0x2b90) = 0;
                    Enemy_AddInTargettingManager();
                    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))->PC_SetFightingTurrets(0);
                }
            }
        }
    }
}

long RS2_Enemy_libs::Enemy_IsOutOfShootPointRange(vector v) {
    SCR2CPP_Context ctx(m_scr);
    long idx = Enemy_GetClosestShootPointFromPlayer();
    VW(0x5d0) = *(long*)((char*)m_vars + 0x2bc0 + idx * 4);
    float maxDist;
    if (VW(0x5d0) != 0) {
        OBJ* o = OBJ_MDFGetByID_C((OBJ*)VW(0x5d0), 0, 0);
        if (o != 0) {
            maxDist = ((FightShootPoint_libs*)SCR_go_GetNativeObject((SCR*)o))->FightShootPoint_GedMaxDistFromShootPoint();
        }
        vector pos;
        OBJ_PosGet_C((OBJ*)VW(0x5d0), &pos);
        float dist = MTH_VecDistance_C(&v, &pos);
        if (dist > maxDist) {
            return 1;
        }
        return 0;
    }
    return 0;
}

void RS2_Enemy_libs::Enemy_PlayVideo(SCR_tt_Trigger_ trig) {
    SCR2CPP_Context ctx(m_scr);
    if (!SCR_IsValidTrigger_C(&trig)) {
        return;
    }
    SCR_CallTrigger_C(&trig);
}

long RS2_Enemy_libs::Enemy_IsVideoStartFadeFinished() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_IsFadeOutFinished()) {
        return 0;
    }
    return 1;
}

inline vector DVB_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
struct DVB_ObjFromHandle : object { DVB_ObjFromHandle(long h) { m_handle = (void*)h; } };
void RS2_Enemy_libs::Enemy_DeathVanishBegin() {
    SCR2CPP_Context ctx(m_scr);
    long fx = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Launch(DVB_ObjFromHandle(SCR_ObjMe_C()), 0x30009, object(), -1, object(), DVB_PosOf(m_obj), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 1.0f, 0);
    VW(0x4c4) = fx;
    VW(0x4e8) = (long)((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_GetFxObjectInstance(VW(0x4c4)).m_handle;
    VF(0x4d4) = 1.5f;
    Enemy_PlaySound(1);
}

inline vector DVU_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector DVU_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
inline void DVU_SightSet(OBJ* o, vector& d, const vector& e) { OBJ_SightSet_C(o, &d, (MTH_tt_Vector3*)&e); }
long RS2_Enemy_libs::Enemy_DeathVanishUpdate() {
    SCR2CPP_Context ctx(m_scr);
    if (VF(0x4d4) >= 0.0f) {
        if (VW(0x4e8) != 0 && VW(0x598) != 0) {
            vector d = DVU_PosOf((OBJ*)VW(0x598)) - DVU_PosOf(m_obj);
            d.z = 0.0f;
            if (MTH_VecNullEpsilon_C(&d)) {
                d = -DVU_SightOf(lbl_1_bss_188);
            }
            DVU_SightSet((OBJ*)VW(0x4e8), d, vector(0.0f, 0.0f, 1.0f));
        }
        float dt = TIME_GetDT_C();
        VF(0x4d4) = VF(0x4d4) - dt;
        return 1;
    }
    long me = SCR_ObjMe_C();
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_SetId_StopThenFree(*(object*)&me, VW(0x4c4));
    return 0;
}

void RS2_Enemy_libs::Enemy_DeathVanishEnd() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Pawn_libs*)this)->Pawn_Component_Display(0);
    Enemy_Recycle();
    if (OBJ_IsDuplicated_C((OBJ*)m_obj)) {
        Enemy_DetachWeapons();
        OBJ_Destroy_C((OBJ*)SCR_ObjMe_C());
    }
}

void RS2_Enemy_libs::Enemy_Behaviour_StaticInit() {
    lbl_1_bss_1BC = LOA_pt_KeySearchRealAddress(0xB30877F, 0);
    lbl_1_bss_1B8 = LOA_pt_KeySearchRealAddress(0xB3037DB, 0);
    lbl_1_bss_1B4 = LOA_pt_KeySearchRealAddress(0x7300276, 0);
    lbl_1_bss_1B0 = LOA_pt_KeySearchRealAddress(0x730027A, 0);
    lbl_1_bss_1AC = LOA_pt_KeySearchRealAddress(0x1D301D5D, 0);
    lbl_1_bss_1A8 = LOA_pt_KeySearchRealAddress(0x7300278, 0);
    lbl_1_bss_1A4.m_handle = (void*)LOA_pt_KeySearchRealAddress(0xB303A07, 0);
    lbl_1_bss_1A0 = LOA_pt_KeySearchRealAddress(0xB30406B, 0);
    lbl_1_bss_19C = LOA_pt_KeySearchRealAddress(0xB305C08, 0);
    lbl_1_bss_198 = LOA_pt_KeySearchRealAddress(0x7300280, 0);
    lbl_1_bss_194 = LOA_pt_KeySearchRealAddress(0x7300395, 0);
    lbl_1_bss_190 = LOA_pt_KeySearchRealAddress(0x7300282, 0);
    lbl_1_bss_18C = LOA_pt_KeySearchRealAddress(0x73004B3, 0);
    lbl_1_bss_188 = (OBJ*)LOA_pt_KeySearchRealAddress(0x1000014E, 0);
    lbl_1_bss_184 = LOA_pt_KeySearchRealAddress(0x7B30236F, 0);
    lbl_1_bss_180 = LOA_pt_KeySearchRealAddress(0xB304D57, 0);
    lbl_1_bss_17C = LOA_pt_KeySearchRealAddress(0x73006FF, 0);
    lbl_1_bss_178 = LOA_pt_KeySearchRealAddress(0x73003CD, 0);
    lbl_1_bss_174 = (OBJ*)LOA_pt_KeySearchRealAddress(0xAA302788, 0);
    lbl_1_bss_170 = LOA_pt_KeySearchRealAddress(0x1B307E31, 0);
    lbl_1_bss_16C = LOA_pt_KeySearchRealAddress(0xA0002828, 0);
    lbl_1_bss_168 = LOA_pt_KeySearchRealAddress(0x7300823, 0);
    lbl_1_bss_164 = LOA_pt_KeySearchRealAddress(0x73001CD, 0);
    lbl_1_bss_160 = LOA_pt_KeySearchRealAddress(0xA0002831, 0);
    lbl_1_bss_15C = LOA_pt_KeySearchRealAddress(0xB30560D, 0);
    lbl_1_bss_158 = LOA_pt_KeySearchRealAddress(0xB302FC9, 0);
    lbl_1_bss_154 = (OBJ*)LOA_pt_KeySearchRealAddress(0x6001962, 0);
    lbl_1_bss_150 = 0x100004CD;
    lbl_1_bss_14C = LOA_pt_KeySearchRealAddress(0xB302DC0, 0);
    lbl_1_bss_148 = LOA_pt_KeySearchRealAddress(0xF30324D, 0);
    lbl_1_bss_144 = LOA_pt_KeySearchRealAddress(0xB302DCC, 0);
    lbl_1_bss_140 = LOA_pt_KeySearchRealAddress(0xE30972B, 0);
    lbl_1_bss_13C = LOA_pt_KeySearchRealAddress(0x100004E1, 0);
    lbl_1_bss_138 = LOA_pt_KeySearchRealAddress(0xB30552B, 0);
    lbl_1_bss_134 = LOA_pt_KeySearchRealAddress(0x7300534, 0);
    lbl_1_bss_130 = LOA_pt_KeySearchRealAddress(0x73000F5, 0);
    lbl_1_bss_12C = LOA_pt_KeySearchRealAddress(0x7300537, 0);
    lbl_1_bss_128 = LOA_pt_KeySearchRealAddress(0x7300FD0, 0);
    lbl_1_bss_124 = LOA_pt_KeySearchRealAddress(0x7301303, 0);
    lbl_1_bss_120 = LOA_pt_KeySearchRealAddress(0xB304ECE, 0);
    lbl_1_bss_11C = LOA_pt_KeySearchRealAddress(0xB305BB6, 0);
    lbl_1_bss_118 = LOA_pt_KeySearchRealAddress(0x1D301D1A, 0);
    lbl_1_bss_114 = 0x830136F;
    lbl_1_bss_110 = LOA_pt_KeySearchRealAddress(0x7B303B88, 0);
}

long RS2_Enemy_libs::Enemy_Behaviour_Init(SCR* scr) {
    return 0;
}

long RS2_Enemy_libs::Enemy_iGetPawnType() {
    SCR2CPP_Context ctx(m_scr);
    return VW(0x1c);
}

long RS2_Enemy_libs::Enemy_AcceptOrderFromEnemyManager() {
    SCR2CPP_Context ctx(m_scr);
    return IV(0x2eb0);
}

long RS2_Enemy_libs::Enemy_AcceptToBeMovedByEnemyManager() {
    SCR2CPP_Context ctx(m_scr);
    return IV(0x2eb4);
}

void RS2_Enemy_libs::Enemy_SetAcceptOrderFromEnemyManager(long v) {
    SCR2CPP_Context ctx(m_scr);
    IV(0x2eb0) = v;
}

object RS2_Enemy_libs::Enemy_GetTarget() {
    SCR2CPP_Context ctx(m_scr);
    long t = VW(0x598);
    return *(object*)&t;
}

long RS2_Enemy_libs::Enemy_GetCurrentState() {
    SCR2CPP_Context ctx(m_scr);
    return VW(0x20);
}

long RS2_Enemy_libs::Enemy_GetNavigationState() {
    SCR2CPP_Context ctx(m_scr);
    return VW(0xa20);
}

float RS2_Enemy_libs::Enemy_GetDistTargetLocation() {
    SCR2CPP_Context ctx(m_scr);
    return VF(0x5c0);
}

long RS2_Enemy_libs::Enemy_HasShield() {
    SCR2CPP_Context ctx(m_scr);
    return VW(0x818) != 0;
}

long RS2_Enemy_libs::Enemy_HasArmure() {
    SCR2CPP_Context ctx(m_scr);
    return VW(0x618) > 0;
}

long RS2_Enemy_libs::Enemy_UseShield() {
    SCR2CPP_Context ctx(m_scr);
    return VW(0x818) != 0;
}

long RS2_Enemy_libs::Enemy_CanProtect() {
    SCR2CPP_Context ctx(m_scr);
    long r = 1;
    if (IV(0x2d68) == 0 && IV(0x2d70) == 0) {
        r = 0;
    }
    return r;
}

long RS2_Enemy_libs::Enemy_IsVisible() {
    SCR2CPP_Context ctx(m_scr);
    return VW(0x54c);
}

long RS2_Enemy_libs::Enemy_IsAttacking() {
    SCR2CPP_Context ctx(m_scr);
    return VW(0x8d0) != 0;
}

long RS2_Enemy_libs::Enemy_IsSlashing() {
    SCR2CPP_Context ctx(m_scr);
    return VW(0x8d4) == 1;
}

long RS2_Enemy_libs::Enemy_IsInShiftMove() {
    SCR2CPP_Context ctx(m_scr);
    if (VW(0x38c) == 0 && (unsigned long)VW(0x388) == lbl_1_bss_1D0) {
        return 1;
    }
    return 0;
}
