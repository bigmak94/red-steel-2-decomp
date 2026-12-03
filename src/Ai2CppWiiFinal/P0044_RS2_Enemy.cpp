#include "ai2cpp/scr2cpp.h"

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
extern void* lbl_1_bss_24C;

void* SCR_go_GetUniverseInit();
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
long ACT_CurGet_C(ACT* a);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
OBJ* SCR_MainActorGet_C(long i);
void DYN_ZDMFlagsSet_C(DYN* d, long a, long b, long c);
float MTH_VecSqrDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long ACT_ItemCurGet_C(ACT* a);
float ACT_ItemCurTimeRatioGet_C(ACT* a);
long DYN_HasGroundReport_C(DYN* d);
long DYN_HasWallReport_C(DYN* d);
float MTH_FloatAbs_C(float f);

class RS2_Pawn_Player_libs {
public:
    float PawnPlr_GetFKFactor(long k);
    long PawnPlr_IsHiddenMoveActivated(long id);
    long PawnPlr_IsTargetAccessible();
    void PawnPlr_NotifyLiftFinished();
    void PawnPlr_NotifyLiftSucceed();
    void PawnPlr_NotifyDashLiftKnockback();
};
class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsTargetToParry(object o);
    void EnemyManager_OS_NotifyAction(object o, long a);
};
class RS2_PlayerController_libs {
public:
    MDF* PC_GetPawnMdf();
    void PC_TriggerLock_Forced(object o);
    object PC_GetLockedTarget();
    long PC_GetSlashAbility();
    long PC_GetCurrentHiddenMoveOffset();
};
class RS2_EnemyPositioningManager_libs {
public:
    long EPM_GetSlotType(long idx);
    void EPM_ReleaseSlot(long idx);
    vector EPM_GetSlotPos(long idx);
};
class RS2_SfxManager_libs {
public:
    void SfxManager_Fx_Fire_AtFather(object a, long b, object c, object d);
    void SfxManager_Filter_SetTargetMode(long a, long b);
    void SfxManager_Filter_SetThreshold(long a, long b);
    void SfxManager_Filter_SetAlpha(long a, long b);
    void SfxManager_Filter_RenderSet(long a, long b);
};
class RS2_Pawn_libs {
public:
    void Pawn_Component_Display(long c);
};
class FightSpawnPoint_libs {
public:
    long FightSpawnPoint_IsEntryInterruptible();
    long FightSpawnPoint_IsEntryCollisionActivated();
    long FightSpawnPoint_IsGotoUsingGrid();
    long FightSpawnPoint_GetGotoInterrupt();
    float FightSpawnPoint_GetGotoInterruptPlayerRadius();
    object FightSpawnPoint_GetGotoSpawnPoint();
    long FightSpawnPoint_GetGotoMode();
    long FightSpawnPoint_GetEcoEntryType();
    long FightSpawnPoint_IsEcoEntryRun();
    float FightSpawnPoint_GetEcoEntryTime();
    long FightSpawnPoint_GetEntryType();
    long FightSpawnPoint_GetEntryEndType();
    float FightSpawnPoint_GetEntryTime();
};

struct S_DamageContext {
    object m_00;
    long m_04, m_08, m_0c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28, m_2c;
    float m_30, m_34, m_38, m_3c;
    vector m_40;
    vector m_4c;
    vector m_58;
    float m_64;
    long m_68, m_6c, m_70;
};

class RS2_Enemy_libs : public SCR2CPP_BaseModel {
public:
    char pad8[0x78 - 0x8];
    void* m_d78;   // 0x78: enemy data block
    void* m_d7c;   // 0x7C: second block
    void* m_d80;   // 0x80
    char pad84[0xB4 - 0x84];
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
    virtual long Pawn_IsPlayerDetected();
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
    virtual long Enemy_GetAnimEntry(long);
    virtual long Enemy_HasOneAnimEntry();
    virtual long Enemy_GetAnimFall();
    virtual void Enemy_PlayAnimImpactShotOnGround();
    virtual void Enemy_GetAnimMixShoot();
    virtual void Enemy_GetAnimProtect();
    virtual long Enemy_GetAnimProtectBroken();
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
    virtual long Enemy_UpdateFallDynamic(long, long, long, long, long, long);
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
    virtual long Enemy_CanGoStraigth(float);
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
    virtual void Enemy_ShouldPlayRoarAnim();
    virtual void Enemy_ShouldShift();
    virtual void Enemy_ShouldTaunt();
    virtual long Enemy_ShouldReload();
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
    virtual long Enemy_IsInCriticalState();
    virtual long Enemy_IsInFKFromLift();
    virtual long Enemy_IsInFKRangeForCurrentStance();
    virtual long Enemy_IsFinishKillable();
    virtual float Enemy_GetOpeningGaugeValue();
    virtual float Enemy_GetWaitDurationAfterImpact();
    virtual void Enemy_InitDefenseWaitDurationStart();
    virtual void Enemy_SetBuffed(long, float);
    virtual void Enemy_GetAttackGauge();
    virtual void Enemy_SetAttackGauge(float);
    virtual void Enemy_IsValidForReflexAttack();
    virtual void Enemy_IsValidForAttack();
    virtual long Enemy_IsEnemyInFrontOfMePreventMeToShoot();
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
    virtual float Enemy_GetImpactEffectDuration();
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
    long Enemy_GetFamily();
    long Enemy_GetCurrentStanceType();
    long Enemy_CheckFKAvailableForStance(long);
    long Enemy_CheckFKAvailableForContext(long, long);
    long Enemy_IsFinishKillAvailable(long);
    long Enemy_IsShot();
    long Enemy_GetEpmSlotType();
    void Enemy_SetSlotDestinationIndex(long);
    long Enemy_GetSlotDestinationIndex();
    float Enemy_GetSlotDestinationTime();
    void Enemy_UpdateSlotDestinationTime();
    void Enemy_SetSlidingInertia(vector);
    long Enemy_IsPlayerDetected();
    long Enemy_GetNbOfTicketMax();
    long Enemy_IsUsedFirstTicket();
    long Enemy_CanBeCountered();
    long Enemy_IsSlashHorizontal();
    long Enemy_GetAttackDir();
    object Enemy_GetSnapBone();
    long Enemy_GetFPSFinishKillActID();
    long Enemy_IsFinishKillBackSynchro();
    long Enemy_IsSwordFinishKill();
    void Enemy_PlayFinishKill(long);
    float Enemy_GetFinishKillAreaRadius();
    long Enemy_GetMyInteractionActID();
    long Enemy_GetNbAnimsForCurrentInteraction();
    void Enemy_PlayInteraction();
    long Enemy_GetInteraction_Type();
    MDF* Enemy_GetVisual();
    float Enemy_GetInteraction_ZoneRadius();
    float Enemy_GetInteraction_DistanceSnap();
    long Enemy_GetEcoEntryType();
    long Enemy_IsEcoEntryRun();
    float Enemy_GetEcoEntryTime();
    long Enemy_GetEntryType();
    long Enemy_GetEntryEndType();
    float Enemy_GetEntryTime();
    float Enemy_GetAttackDistance();
    long Enemy_IsEnemySnapable(long);
    long Enemy_IsActionSlash();
    void Enemy_SetEnemyIndex(long);
    long Enemy_GetLastDamageTypeRecorded();
    float Enemy_GetLastDamageInValue();
    long Enemy_IsKilled();
    long Enemy_GetCurAnimFlags();
    void Enemy_StopCurrentAction();
    void Enemy_ProcessMove();
    long Enemy_IsAnimFinished();
    void Enemy_Sfx_ParryBroken();
    void Enemy_PlayAnim(long a, float f);
    void Enemy_PlayAnimRun();
    void Enemy_StartKick();
    void Enemy_EndKick();
    void Enemy_ResetAttack();
    void Enemy_Sfx_LandingSpe();
    void Enemy_UpdateLiftFallDyn(vector v);
    void Enemy_PlaySound(long s);
    void Enemy_PlayAnimLiftImpactGround();
    float Enemy_GetMyGroundDistance();
    long Enemy_ShouldKick();
    void Enemy_StartShoot();
    void Enemy_EndShoot();
    long Enemy_ComputeDodgeLocation();
    void Enemy_SetEnabledGravity(long g);
    long Enemy_IsCurrentActionFinished();
    void Enemy_Sfx_ScaleFade(long s);
    long Enemy_UpdateRotation(vector v);
    void Enemy_PlayAnimLift();
    void Enemy_PlayAnimLiftFall();
};

class RS2_Enemy : public RS2_Enemy_libs {
public:
    void* m_vars;        // 0xB4
    void* m_initVars;    // 0xB8
    void* m_staticVars;  // 0xBC
    long _Enemy_State_Enter();
    long _Enemy_State_ProtectBroken();
    long _Enemy_State_Lift();
    long _Enemy_State_Inactive();
    long _Enemy_State_ImpactLift();
    long _Enemy_State_DeathLift();
    long _Enemy_State_Falling();
    long _Enemy_Action_Slash();
    long _Enemy_Action_Shoot();
    long _Enemy_Action_Move();
    long _Enemy_Action_Kick();
    long _Enemy_Action_Taunt();
    long _Enemy_Action_Shift();
    long _Enemy_Action_GridMove();
};

// _Enemy_State_Enter__9RS2_EnemyFv
#define FSP_OF() ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)E_L(m_vars, 0x1d50), 0, 0)))
long RS2_Enemy::_Enemy_State_Enter() {
    long n1;
    long n2;
    long one;
    float zf;
    void* v;
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 0x27) goto S27;
    if (lbl == 0x28) goto S28;
    if (lbl == 0x29) goto S29;
    if (lbl == 0x2a) goto S2A;
    if (lbl == 0x2b) goto S2B;
    if (SCR_TrackTestTransition_C(1) == 0) goto L_AF70;
    E_L(m_initVars, 0x2e18) = 1;
    E_L(m_vars, 0x1d70) = 0;
    E_L(m_vars, 0x1f20) = 0;
L_AF70:
    if (SCR_TrackTestTransition_C(2) == 0) goto L_B05C;
    if (E_L(m_vars, 0x1d68) != 2) goto L_AFA4;
    if (E_L(m_vars, 0x20) == 8) goto L_B05C;
    if (E_L(m_vars, 0x20) == 0xd) goto L_B05C;
L_AFA4:
    *(vector*)((char*)m_vars + 0x5e4) = vector(0.0f, 0.0f, 0.0f);
    *(vector*)((char*)m_vars + 0x5c4) = vector(0.0f, 0.0f, 0.0f);
    E_L(m_vars, 0x1d60) = -1;
    E_L(m_vars, 0x1d64) = 1;
    E_L(m_vars, 0x1d50) = 0;
    E_L(m_vars, 0x1d54) = 0;
    E_L(m_initVars, 0x2e18) = 0;
    Enemy_AddInTargettingManager();
    DYN_ZDMFlagsSet_C((DYN*)E_P(m_initVars, 0x2d34), 0, 0, 2);
    Enemy_SetEnabledGravity(1);
L_B05C:
    if (SCR_TrackTestTransition_C(4) == 0) goto L_B6A4;
    if (E_L(m_vars, 0x1d54) != 0) goto L_B454;
    if (!(Enemy_GetEntryTime() > 0.0f)) goto L_B0E0;
    Enemy_PlayAnimIdle();
    SCR_SetMetaLabel(0x27);
    SCR_InitMetaWait(Enemy_GetEntryTime());
    return 1;
S27:
    if (SCR_b_CheckMetaWait() != 0) goto L_B0D8;
    return 1;
L_B0D8:
    SCR_SetMetaLabel(0);
L_B0E0:
    if (Enemy_GetEntryType() == 0) goto L_B3B8;
    if (Enemy_GetEntryType() == -1) goto L_B3B8;
    if (Enemy_GetEntryType() != 3) goto L_B190;
    SCR_InitMetaWait(-1.5f);
    SCR_SetMetaLabel(0x28);
S28:
    n1 = 0;
    goto L_B180;
L_B12C:
    if (n1++ == 0) goto L_B174;
    return 1;
L_B144:
    if (SCR_b_CheckMetaDuring() != 0) goto L_B15C;
    SCR_SetMetaLabel(0);
    goto L_B180;
L_B15C:
    ((RS2_Pawn_libs*)this)->Pawn_Component_Display(3);
    Enemy_Sfx_ScaleFade(1);
L_B174:
    if (n1-- != 0) goto L_B144;
L_B180:
    if (SCR_i_GetMetaLabel() != 0) goto L_B12C;
    goto L_B3B8;
L_B190:
    {
        MTH_tt_Vector3 pos;
        MTH_tt_Vector3 sight;
        OBJ_SightGet_C((OBJ*)E_L(m_vars, 0x1d50), &sight);
        vector a(sight.x * 10.0f, sight.y * 10.0f, sight.z * 10.0f);
        OBJ_PosGet_C((OBJ*)E_L(m_vars, 0x1d50), &pos);
        *(vector*)((char*)m_vars + 0x5e4) = *(vector*)&pos + a;
    }
    SCR_SetMetaLabel(0x29);
S29:
    if (Enemy_UpdateRotation(*(vector*)((char*)m_vars + 0x5e4)) != 0) return 1;
    SCR_SetMetaLabel(0);
    *(vector*)((char*)m_vars + 0x5e4) = vector(0.0f, 0.0f, 0.0f);
    E_L(m_initVars, 0x2e18) = (FSP_OF()->FightSpawnPoint_IsEntryInterruptible() == 0);
    Enemy_SetEnabledGravity(0);
    E_L(m_vars, 0x4c0) = Enemy_GetAnimEntry(0);
    E_L(m_vars, 0x4c4) = Enemy_GetAnimEntry(1);
    E_L(m_vars, 0x4c8) = Enemy_GetAnimEntry(2);
    if (E_L(m_vars, 0x4c0) == -1) goto L_B3A0;
    E_L(m_vars, 0x4cc) = -1;
    E_L(m_vars, 0x4d0) = FSP_OF()->FightSpawnPoint_IsEntryCollisionActivated();
    SCR_SetMetaLabel(0x2a);
S2A:
    {
        v = m_vars;
        long r7 = Enemy_HasOneAnimEntry();
        if (Enemy_UpdateFallDynamic(E_L(v, 0x4c0), E_L(v, 0x4c4), E_L(v, 0x4c8), r7, 1, E_L(v, 0x4d0)) == 1) goto L_B398;
        return 1;
    }
L_B398:
    SCR_SetMetaLabel(0);
L_B3A0:
    E_L(m_initVars, 0x2e18) = 1;
    Enemy_SetEnabledGravity(1);
L_B3B8:
    E_L(m_vars, 0x1d64) = FSP_OF()->FightSpawnPoint_IsGotoUsingGrid();
    E_L(m_vars, 0x1d68) = FSP_OF()->FightSpawnPoint_GetGotoInterrupt();
    E_F(m_vars, 0x1d6c) = FSP_OF()->FightSpawnPoint_GetGotoInterruptPlayerRadius();
    {
        object o = FSP_OF()->FightSpawnPoint_GetGotoSpawnPoint();
        E_L(m_vars, 0x1d54) = (long)o.m_handle;
    }
L_B454:
    if (E_L(m_vars, 0x1d54) == 0) goto L_B654;
    E_L(m_vars, 0x1d60) = FSP_OF()->FightSpawnPoint_GetGotoMode();
    if (E_L(m_vars, 0x1d60) == 0) goto L_B654;
    E_L(m_initVars, 0x2e18) = (E_L(m_vars, 0x1d68) == 0);
    {
        vector v3c;
        OBJ_PosGet_C((OBJ*)E_L(m_vars, 0x1d54), (MTH_tt_Vector3*)&v3c);
        *(vector*)((char*)m_vars + 0x5e4) = v3c;
    }
    *(vector*)((char*)m_vars + 0x5c4) = *(vector*)((char*)m_vars + 0x5e4);
    Enemy_SetMainInfo();
    Enemy_SetEnabledGravity(1);
    Enemy_StartAction_Move();
    SCR_SetMetaLabel(0x2b);
S2B:
    n2 = 0;
    one = 1;
    zf = 0.0f;
    goto L_B5D4;
L_B528:
    if (n2++ == 0) goto L_B5C8;
    return 1;
L_B540:
    if (Enemy_IsCurrentActionFinished() != 0) goto L_B56C;
    if (E_L(m_vars, 0x1d70) != 0) goto L_B56C;
    if (E_L(m_vars, 0x16b4) == 0) goto L_B578;
L_B56C:
    SCR_SetMetaLabel(0);
    goto L_B5D4;
L_B578:
    if (zf == E_F(m_vars, 0x1d6c)) goto L_B5C8;
    {
        vector v24;
        vector v30;
        OBJ_PosGet_C(SCR_MainActorGet_C(0), (MTH_tt_Vector3*)&v24);
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&v30);
        if (MTH_VecDistance_C((MTH_tt_Vector3*)&v30, (MTH_tt_Vector3*)&v24) <= E_F(m_vars, 0x1d6c)) goto L_B5C8;
    }
    E_L(m_vars, 0x1d70) = one;
L_B5C8:
    if (n2-- != 0) goto L_B540;
L_B5D4:
    if (SCR_i_GetMetaLabel() != 0) goto L_B528;
    Enemy_StopCurrentAction();
    Enemy_PlayAnimIdle();
    *(vector*)((char*)m_vars + 0x5e4) = vector(0.0f, 0.0f, 0.0f);
    *(vector*)((char*)m_vars + 0x5c4) = vector(0.0f, 0.0f, 0.0f);
    E_L(m_initVars, 0x2e18) = 1;
L_B654:
    E_L(m_vars, 0x1d50) = E_L(m_vars, 0x1d54);
    E_L(m_vars, 0x1d54) = 0;
    E_L(m_vars, 0x1d68) = 0;
    if (E_L(m_vars, 0x1d50) == 0) goto L_B690;
    if (E_L(m_vars, 0x1d70) != 1) goto L_B6A4;
L_B690:
    Enemy_GoalUpdate();
L_B6A4:
    return 2;
}

// _Enemy_State_ProtectBroken__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_ProtectBroken() {
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 0x2c) goto L_B7E8;
    if (lbl == 0x2d) goto L_B824;
    if (SCR_TrackTestTransition_C(1) == 0) goto L_B73C;
    E_L(m_vars, 0x4c0) = E_L(m_initVars, 0x2e28);
    if (Enemy_IsStateAllowParry() != 0) goto L_B73C;
    E_L(m_initVars, 0x2e28) = 0;
L_B73C:
    if (SCR_TrackTestTransition_C(2) == 0) goto L_B75C;
    E_L(m_initVars, 0x2e28) = E_L(m_vars, 0x4c0);
L_B75C:
    if (SCR_TrackTestTransition_C(4) == 0) goto L_B858;
    E_L(m_vars, 0x4c4) = Enemy_GetAnimProtectBroken();
    if (E_L(m_vars, 0x4c4) == -1) goto L_B7A8;
    Enemy_PlayAnim(E_L(m_vars, 0x4c4), 8.0f);
L_B7A8:
    E_F(m_vars, 0x4d4) = 0.13333334f;
    if (MTH_FloatNullEpsilon_C(E_F(m_vars, 0x4d4)) != 0) goto L_B804;
    SCR_SetMetaLabel(0x2c);
    SCR_InitMetaWait(E_F(m_vars, 0x4d4));
    return 1;
L_B7E8:
    if (SCR_b_CheckMetaWait() != 0) goto L_B7FC;
    return 1;
L_B7FC:
    SCR_SetMetaLabel(0);
L_B804:
    Enemy_Sfx_ParryBroken();
    if (E_L(m_vars, 0x4c4) == -1) goto L_B844;
    SCR_SetMetaLabel(0x2d);
L_B824:
    if (Enemy_IsAnimFinished() != 0) goto L_B83C;
    return 1;
L_B83C:
    SCR_SetMetaLabel(0);
L_B844:
    Enemy_GoalUpdate();
L_B858:
    return 2;
}

// _Enemy_State_Lift__9RS2_EnemyFv
#define UNIV_NATIVE(off) ((void*)SCR_go_GetNativeObject((SCR*)E_P(SCR_go_GetUniverseInit(), (off))))
long RS2_Enemy::_Enemy_State_Lift() {
    long n;
    long r23;
    long zero;
    long one;
    float fl;
    float f28;
    float f29;
    float f30;
    float f31;
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 0x2e) goto S2E;
    if (lbl == 0x2f) goto S2F;
    if (lbl == 0x30) goto S30;
    if (lbl == 0x31) goto S31;
    if (lbl == 0x32) goto S32;
    E_L(m_vars, 0x1a38) = 0;
    E_L(m_vars, 0x1a3c) = 0;
    E_L(m_initVars, 0x2ecc) = 0;
    E_L(m_initVars, 0x2ec8) = 1;
    E_L(m_vars, 0x1a58) = 0;
    E_L(m_vars, 0x4c0) = 1;
    Enemy_SetRotationForImpact();
    Enemy_ResetAttack();
    r23 = SCR_ObjMe_C();
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)m_obj, 6, 0);
        if (m != 0) {
            r23 = (long)SKL_ObjGetByChannel_C((SKL*)m, 2);
        }
    }
    {
        object oa;
        object ob;
        object oc;
        oa.m_handle = (void*)r23;
        ob.m_handle = 0;
        oc.m_handle = (void*)SCR_ObjMe_C();
        ((RS2_SfxManager_libs*)UNIV_NATIVE(0x13e90))->SfxManager_Fx_Fire_AtFather(oc, 0x30015, ob, oa);
    }
    ((RS2_Pawn_Player_libs*)UNIV_NATIVE(0x13e6c))->PawnPlr_NotifyLiftSucceed();
    {
        object od;
        od.m_handle = (void*)SCR_ObjMe_C();
        ((RS2_PlayerController_libs*)UNIV_NATIVE(0x13e70))->PC_TriggerLock_Forced(od);
    }
    ((RS2_SfxManager_libs*)UNIV_NATIVE(0x13e90))->SfxManager_Filter_SetTargetMode(1, 2);
    ((RS2_SfxManager_libs*)UNIV_NATIVE(0x13e90))->SfxManager_Filter_SetThreshold(1, 0x20);
    ((RS2_SfxManager_libs*)UNIV_NATIVE(0x13e90))->SfxManager_Filter_SetAlpha(1, 0x60);
    ((RS2_SfxManager_libs*)UNIV_NATIVE(0x13e90))->SfxManager_Filter_RenderSet(1, 1);
    Enemy_PlayAnimLift();
    SCR_SetMetaLabel(0x2e);
S2E:
    n = 0;
    zero = 0;
    one = 1;
    f28 = 36.0f;
    f31 = 0.55f;
    f30 = 0.1f;
    f29 = 0.0f;
    goto L_BCB4;
L_BA80:
    if (n++ == 0) goto L_BCA8;
    return 1;
L_BA98:
    if (Enemy_IsAnimFinished() == 0) goto L_BAB4;
    SCR_SetMetaLabel(0);
    goto L_BCB4;
L_BAB4:
    r23 = E_L(m_vars, 0x16f0);
    if (r23 < 0) goto L_BB40;
    {
        MTH_tt_Vector3 pos;
        void* epm = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_24C, 0, 0));
        vector slot = ((RS2_EnemyPositioningManager_libs*)epm)->EPM_GetSlotPos(r23);
        OBJ_PosGet_C(m_obj, &pos);
        pos.z = slot.z;
        if (!(MTH_VecSqrDistance_C((MTH_tt_Vector3*)&slot, &pos) > f28)) goto L_BB40;
        ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_24C, 0, 0)))->EPM_ReleaseSlot(E_L(m_vars, 0x16f0));
        Enemy_SetSlotDestinationIndex(-1);
    }
L_BB40:
    if (E_L(m_vars, 0x4c0) != 1) goto L_BB84;
    {
        object t;
        t = ((RS2_PlayerController_libs*)UNIV_NATIVE(0x13e70))->PC_GetLockedTarget();
        r23 = (long)t.m_handle;
    }
    if ((unsigned long)r23 == (unsigned long)SCR_ObjMe_C()) goto L_BB84;
    E_L(m_vars, 0x4c0) = zero;
L_BB84:
    if (ACT_ItemCurGet_C((ACT*)E_P(m_vars, 0x18)) != 1) goto L_BCA8;
    if (DYN_HasGroundReport_C((DYN*)E_P(m_initVars, 0x2d34)) != 0) goto L_BBC0;
    if (DYN_HasWallReport_C((DYN*)E_P(m_initVars, 0x2d34)) == 0) goto L_BBC8;
L_BBC0:
    E_L(m_vars, 0x1a3c) = one;
L_BBC8:
    if (!(E_F(m_vars, 0x8) > f29)) goto L_BC4C;
    if (!(ACT_ItemCurTimeRatioGet_C((ACT*)E_P(m_vars, 0x18)) > f30)) goto L_BC4C;
    if (!(ACT_ItemCurTimeRatioGet_C((ACT*)E_P(m_vars, 0x18)) < f31)) goto L_BC4C;
    if (E_L(m_vars, 0x1a3c) != 0) goto L_BC4C;
    if (E_L(m_vars, 0x1a58) >= 4) goto L_BC4C;
    if (E_L(m_vars, 0x4c0) == 0) goto L_BC4C;
    if (E_L(m_initVars, 0x2ecc) != 0) goto L_BC70;
    E_L(m_initVars, 0x2ecc) = one;
    ACT_CurPlaySpeedSet_C((ACT*)E_P(m_vars, 0x18), 0.1f);
    goto L_BC70;
L_BC4C:
    if (E_L(m_initVars, 0x2ecc) == 0) goto L_BC70;
    E_L(m_initVars, 0x2ecc) = zero;
    ACT_CurPlaySpeedSet_C((ACT*)E_P(m_vars, 0x18), 1.0f);
L_BC70:
    Enemy_UpdateLiftFallDyn(vector(0.0f, 0.0f, 0.0f));
L_BCA8:
    if (n-- != 0) goto L_BA98;
L_BCB4:
    if (SCR_i_GetMetaLabel() != 0) goto L_BA80;
    E_L(m_vars, 0x1a3c) = zero;
    E_L(m_initVars, 0x2ecc) = zero;
    ((RS2_Pawn_Player_libs*)UNIV_NATIVE(0x13e6c))->PawnPlr_NotifyLiftFinished();
    Enemy_PlayAnimLiftFall();
    SCR_SetMetaLabel(0x2f);
S2F:
    r23 = 0;
    goto L_BD8C;
L_BD04:
    if (r23++ == 0) goto L_BD80;
    return 1;
L_BD1C:
    if (Enemy_IsAnimFinished() != 0) goto L_BD3C;
    if (E_L(m_vars, 0x1a3c) == 0) goto L_BD48;
L_BD3C:
    SCR_SetMetaLabel(0);
    goto L_BD8C;
L_BD48:
    Enemy_UpdateLiftFallDyn(vector(0.0f, 0.0f, 0.0f));
L_BD80:
    if (r23-- != 0) goto L_BD1C;
L_BD8C:
    if (SCR_i_GetMetaLabel() != 0) goto L_BD04;
    if (E_L(m_vars, 0x1a3c) == 0) goto L_BDB8;
    if (E_L(m_initVars, 0x2ec4) == 0) goto L_BEA0;
L_BDB8:
    *(vector*)((char*)m_vars + 0x510) = vector(0.0f, 0.0f, -25.0f);
    E_F(m_vars, 0x4d4) = 2.0f;
    SCR_SetMetaLabel(0x30);
S30:
    r23 = 0;
    f31 = 0.0f;
    goto L_BE94;
L_BE0C:
    if (r23++ == 0) goto L_BE88;
    return 1;
L_BE24:
    if (E_L(m_vars, 0x1a3c) != 0) goto L_BE40;
    if (E_F(m_vars, 0x4d4) > f31) goto L_BE4C;
L_BE40:
    SCR_SetMetaLabel(0);
    goto L_BE94;
L_BE4C:
    {
        float dt = TIME_GetDT_C();
        E_F(m_vars, 0x4d4) = E_F(m_vars, 0x4d4) - dt;
    }
    Enemy_UpdateLiftFallDyn(*(vector*)((char*)m_vars + 0x510));
L_BE88:
    if (r23-- != 0) goto L_BE24;
L_BE94:
    if (SCR_i_GetMetaLabel() != 0) goto L_BE0C;
L_BEA0:
    E_L(m_vars, 0x1a38) = one;
    E_L(m_initVars, 0x2ec8) = zero;
    if (E_L(m_initVars, 0x2ec4) != 0) goto L_BF00;
    if (E_L(m_vars, 0x1a64) == 0) goto L_BEE4;
    fl = 1.3f;
    goto L_BEEC;
L_BEE4:
    fl = 1.0f;
L_BEEC:
    Enemy_Sfx_Landing(fl);
L_BF00:
    if (!(E_F(m_vars, 0x8) > 0.0f)) goto L_BFB4;
    E_L(m_vars, 0x1f20) = 3;
    *(S_DamageContext*)((char*)m_vars + 0x1ea8) = *(S_DamageContext*)((char*)m_initVars + 0x98);
    E_F(m_vars, 0x1f1c) = Enemy_GetImpactEffectDuration();
    E_L(m_initVars, 0xb14c) = 0;
    E_L(m_initVars, 0xb150) = 0;
    Enemy_PlayAnimLiftImpactGround();
    SCR_SetMetaLabel(0x31);
S31:
    if (Enemy_IsAnimFinished() != 0) goto L_BF94;
    return 1;
L_BF94:
    SCR_SetMetaLabel(0);
    Enemy_GotoState_LyingOnGround();
    goto L_C018;
L_BFB4:
    if (E_L(m_initVars, 0x2ec4) != 0) goto L_BFF4;
    Enemy_PlayAnimLiftImpactGround();
    SCR_SetMetaLabel(0x32);
S32:
    if (Enemy_IsAnimFinished() != 0) goto L_BFEC;
    return 1;
L_BFEC:
    SCR_SetMetaLabel(0);
L_BFF4:
    Enemy_PlaySound(0x1c);
    Enemy_Kill(1);
L_C018:
    E_L(m_vars, 0x1a64) = 0;
    return 2;
}

// _Enemy_State_Inactive__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_Inactive() {
    return 2;
}

// _Enemy_State_ImpactLift__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_ImpactLift() {
    long slot;
    long n;
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 0x33) goto S33;
    if (lbl == 0x34) goto S34;
    Enemy_ResetAttack();
    slot = E_L(m_vars, 0x16f0);
    if (slot < 0) goto L_C1E4;
    ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_24C, 0, 0)))->EPM_ReleaseSlot(slot);
    Enemy_SetSlotDestinationIndex(-1);
L_C1E4:
    if (!(E_F(m_vars, 0x8) - 50.0f > 0.0f)) goto L_C264;
    E_L(m_vars, 0x1f20) = 3;
    *(S_DamageContext*)((char*)m_vars + 0x1ea8) = *(S_DamageContext*)((char*)m_initVars + 0x98);
    E_F(m_vars, 0x1f1c) = Enemy_GetImpactEffectDuration();
    E_L(m_initVars, 0xb14c) = 0;
    E_L(m_initVars, 0xb150) = 0;
    E_L(m_vars, 0x1a3c) = 0;
L_C264:
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)E_P(SCR_go_GetUniverseInit(), 0x13e6c)))->PawnPlr_NotifyLiftFinished();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)E_P(SCR_go_GetUniverseInit(), 0x13e6c)))->PawnPlr_NotifyDashLiftKnockback();
    SCR_SetMetaLabel(0x33);
S33:
    n = 0;
    goto L_C31C;
L_C2A4:
    if (n++ == 0) goto L_C310;
    return 1;
L_C2BC:
    if (E_L(m_vars, 0x1a3c) == 0) goto L_C2D8;
    SCR_SetMetaLabel(0);
    goto L_C31C;
L_C2D8:
    Enemy_UpdateLiftFallDyn(vector(0.0f, 0.0f, -25.0f));
L_C310:
    if (n-- != 0) goto L_C2BC;
L_C31C:
    if (SCR_i_GetMetaLabel() != 0) goto L_C2A4;
    E_F(m_vars, 0x8) = E_F(m_vars, 0x8) - 50.0f;
    Enemy_Sfx_LandingSpe();
    E_L(m_vars, 0x1a64) = 0;
    E_L(m_initVars, 0x2ec8) = 0;
    E_L(m_vars, 0x1a38) = 1;
    Enemy_PlayAnimLiftImpactGround();
    SCR_SetMetaLabel(0x34);
S34:
    if (Enemy_IsAnimFinished() != 0) goto L_C390;
    return 1;
L_C390:
    SCR_SetMetaLabel(0);
    if (!(E_F(m_vars, 0x8) > 0.0f)) goto L_C3C8;
    Enemy_GotoState_LyingOnGround();
    goto L_C3EC;
L_C3C8:
    Enemy_PlaySound(0x1c);
    Enemy_Kill(1);
L_C3EC:
    return 2;
}

// NOT YET WRITTEN: _Enemy_State_DeathLift

// _Enemy_State_Falling__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_Falling() {
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 0x3b) goto S3B;
    if (lbl == 0x3c) goto S3C;
    Enemy_SetRotationForImpact();
    Enemy_ResetAttack();
    E_F(m_vars, 0x1a50) = Enemy_GetMyGroundDistance();
    E_L(m_vars, 0x4c0) = Enemy_GetAnimFall();
    if (E_L(m_vars, 0x4c0) == -1) goto L_CDD0;
    E_L(m_vars, 0x4cc) = -1;
    if (!(E_F(m_vars, 0x1a50) < 7.0f)) goto L_CD80;
    SCR_SetMetaLabel(0x3b);
S3B:
    if (Enemy_UpdateFallDynamic(E_L(m_vars, 0x4c0), E_L(m_vars, 0x4c0) + 1, E_L(m_vars, 0x4c0) + 2, 0, 1, 1) != 0) goto L_CD74;
    return 1;
L_CD74:
    SCR_SetMetaLabel(0);
    goto L_CDD0;
L_CD80:
    SCR_SetMetaLabel(0x3c);
S3C:
    if (Enemy_UpdateFallDynamic(E_L(m_vars, 0x4c0), E_L(m_vars, 0x4c0) + 1, E_L(m_vars, 0x4c0) + 2, 0, 0, 1) != 0) goto L_CDC8;
    return 1;
L_CDC8:
    SCR_SetMetaLabel(0);
L_CDD0:
    if (E_F(m_vars, 0x1a50) >= 7.0f) goto L_CF1C;
    Enemy_GotoState_Wait();
    {
        S_DamageContext c;
        c.m_00.m_handle = (void*)SCR_ObjMe_C();
        c.m_08 = 7;
        c.m_38 = 1e10f;
        Actor_TakeDamage(c);
    }
    goto L_CF30;
L_CF1C:
    Enemy_GotoState_Wait();
L_CF30:
    return 2;
}

// _Enemy_Action_Slash__9RS2_EnemyFv
long RS2_Enemy::_Enemy_Action_Slash() {
    return 2;
}

// _Enemy_Action_Shoot__9RS2_EnemyFv
long RS2_Enemy::_Enemy_Action_Shoot() {
    long n;
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 0x3d) goto S3D;
    if (lbl == 0x3e) goto S3E;
    if (lbl == 0x3f) goto S3F;
    if (lbl == 0x40) goto S40;
    E_L(m_vars, 0x454) = 0;
    if (Enemy_ShouldReload() == 0) goto L_D074;
    Enemy_PlayAnimGunReload();
    Enemy_Reload();
    SCR_SetMetaLabel(0x3d);
S3D:
    n = 0;
    goto L_D064;
L_CFF0:
    if (n++ == 0) goto L_D058;
    return 1;
L_D008:
    if (Enemy_IsAnimFinished() == 0) goto L_D024;
    SCR_SetMetaLabel(0);
    goto L_D064;
L_D024:
    Enemy_SetRotationToTarget();
    if (Enemy_ShouldKick() != 1) goto L_D058;
    Enemy_StopCurrentAction();
    return 2;
L_D058:
    if (n-- != 0) goto L_D008;
L_D064:
    if (SCR_i_GetMetaLabel() != 0) goto L_CFF0;
    goto L_D12C;
L_D074:
    if (ACT_CurGet_C((ACT*)E_P(m_vars, 0x18)) == 0x117) goto L_D12C;
    Enemy_PlayAnimGunAim();
    SCR_SetMetaLabel(0x3e);
S3E:
    n = 0;
    goto L_D120;
L_D0AC:
    if (n++ == 0) goto L_D114;
    return 1;
L_D0C4:
    if (Enemy_IsAnimFinished() == 0) goto L_D0E0;
    SCR_SetMetaLabel(0);
    goto L_D120;
L_D0E0:
    Enemy_SetRotationToTarget();
    if (Enemy_ShouldKick() != 1) goto L_D114;
    Enemy_StopCurrentAction();
    return 2;
L_D114:
    if (n-- != 0) goto L_D0C4;
L_D120:
    if (SCR_i_GetMetaLabel() != 0) goto L_D0AC;
L_D12C:
    Enemy_PlayAnimPreAttack();
    SCR_InitMetaWait(-0.1f);
    SCR_SetMetaLabel(0x3f);
S3F:
    n = 0;
    goto L_D1CC;
L_D15C:
    if (n++ == 0) goto L_D1C0;
    return 1;
L_D174:
    if (SCR_b_CheckMetaDuring() != 0) goto L_D18C;
    SCR_SetMetaLabel(0);
    goto L_D1CC;
L_D18C:
    Enemy_SetRotationToTarget();
    if (Enemy_ShouldKick() != 1) goto L_D1C0;
    Enemy_StopCurrentAction();
    return 2;
L_D1C0:
    if (n-- != 0) goto L_D174;
L_D1CC:
    if (SCR_i_GetMetaLabel() != 0) goto L_D15C;
    E_L(m_vars, 0x9b4) = 0;
    goto L_D37C;
L_D1E8:
    if (Enemy_IsEnemyInFrontOfMePreventMeToShoot() == 0) goto L_D214;
    Enemy_StopCurrentAction();
    return 4;
L_D214:
    Enemy_SetRotationToTarget();
    Enemy_UpdateShootSequence();
    Enemy_PlayAnimAttack();
    Enemy_StartShoot();
    Enemy_WeaponGunShoot();
    SCR_SetMetaLabel(0x40);
S40:
    n = 0;
    goto L_D2D0;
L_D27C:
    if (n++ == 0) goto L_D2C4;
    return 1;
L_D294:
    if (Enemy_IsAnimFinished() == 0) goto L_D2B0;
    SCR_SetMetaLabel(0);
    goto L_D2D0;
L_D2B0:
    Enemy_SetRotationToTarget();
L_D2C4:
    if (n-- != 0) goto L_D294;
L_D2D0:
    if (SCR_i_GetMetaLabel() != 0) goto L_D27C;
    Enemy_EndShoot();
    if (E_L(m_vars, 0x9b4) < 0) goto L_D2FC;
    E_L(m_vars, 0x454) = 1;
L_D2FC:
    if (E_L(m_vars, 0x454) == 0) goto L_D37C;
    if (Enemy_ShouldMoveInAttack() == 0) goto L_D37C;
    if (!(MTH_FloatAbs_C(E_F(m_vars, 0x5c0) - E_F(m_vars, 0x8ec)) > E_F(m_vars, 0x900))) goto L_D37C;
    if (Enemy_CanGoStraigth(-1.0f) == 0) goto L_D37C;
    SCR_SetMetaLabel(0);
    goto L_D3A8;
L_D37C:
    if (Enemy_ShouldReload() != 0) goto L_D3A8;
    if (Enemy_IsPlayerDetected() != 0) goto L_D1E8;
L_D3A8:
    E_L(m_vars, 0x454) = 1;
    if (Enemy_CanDodge() == 0) goto L_D414;
    if (!(E_F(m_vars, 0x1724) > 0.1f)) goto L_D414;
    if (Enemy_ComputeDodgeLocation() == 0) goto L_D414;
    Enemy_GotoState_Dodge();
    return 4;
L_D414:
    E_L(m_vars, 0x454) = 0;
    if (Enemy_ShouldReload() == 0) goto L_D454;
    if (Enemy_IsPlayerDetected() == 0) goto L_D454;
    return 4;
L_D454:
    Enemy_StopCurrentAction();
    return 2;
}

// _Enemy_Action_Move__9RS2_EnemyFv
long RS2_Enemy::_Enemy_Action_Move() {
    if (E_F(m_vars, 0x5e0) < E_F(m_vars, 0xa74)) {
        Enemy_StopCurrentAction();
        return 2;
    }
    Enemy_ProcessMove();
    if (Enemy_CanGoStraigth(-1.0f) == 0) {
        E_L(m_vars, 0x16b4) = 1;
        E_L(m_vars, 0xa20) = 0;
        Enemy_StopCurrentAction();
        return 2;
    }
    return 2;
}

// _Enemy_Action_Kick__9RS2_EnemyFv
long RS2_Enemy::_Enemy_Action_Kick() {
    long n;
    long lbl = SCR_i_GetMetaLabel();
    if (lbl == 0x41) goto S41;
    if (lbl == 0x42) goto S42;
    if (lbl == 0x43) goto S43;
    Enemy_SetRotationToTarget();
    if (!(E_F(m_vars, 0x5c0) > E_F(m_vars, 0x904))) goto L_D5EC;
    Enemy_PlayAnimRun();
    SCR_SetMetaLabel(0x41);
S41:
    n = 0;
    goto L_D5E0;
L_D588:
    if (n++ == 0) goto L_D5D4;
    return 1;
L_D5A0:
    if (E_F(m_vars, 0x5c0) > E_F(m_vars, 0x904)) goto L_D5C0;
    SCR_SetMetaLabel(0);
    goto L_D5E0;
L_D5C0:
    Enemy_SetRotationToTarget();
L_D5D4:
    if (n-- != 0) goto L_D5A0;
L_D5E0:
    if (SCR_i_GetMetaLabel() != 0) goto L_D588;
L_D5EC:
    Enemy_StartKick();
    SCR_SetMetaLabel(0x42);
S42:
    n = 0;
    goto L_D658;
L_D604:
    if (n++ == 0) goto L_D64C;
    return 1;
L_D61C:
    if (Enemy_IsAnimFinished() == 0) goto L_D638;
    SCR_SetMetaLabel(0);
    goto L_D658;
L_D638:
    Enemy_SetRotationToTarget();
L_D64C:
    if (n-- != 0) goto L_D61C;
L_D658:
    if (SCR_i_GetMetaLabel() != 0) goto L_D604;
    Enemy_PlayAnimMoveBackFast();
    SCR_InitMetaWait(-0.5f);
    SCR_SetMetaLabel(0x43);
S43:
    n = 0;
    goto L_D6E4;
L_D694:
    if (n++ == 0) goto L_D6D8;
    return 1;
L_D6AC:
    if (SCR_b_CheckMetaDuring() != 0) goto L_D6C4;
    SCR_SetMetaLabel(0);
    goto L_D6E4;
L_D6C4:
    Enemy_SetRotationToTarget();
L_D6D8:
    if (n-- != 0) goto L_D6AC;
L_D6E4:
    if (SCR_i_GetMetaLabel() != 0) goto L_D694;
    Enemy_EndKick();
    Enemy_StopCurrentAction();
    return 2;
}

// _Enemy_Action_Taunt__9RS2_EnemyFv
long RS2_Enemy::_Enemy_Action_Taunt() {
    long n;
    object me;
    if (SCR_i_GetMetaLabel() != 0x44) {
        E_F(m_initVars, 0x2ed0) = TIME_Get_C();
        Enemy_PlayAnimTaunt();
        me.m_handle = (void*)SCR_ObjMe_C();
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)E_P(SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_OS_NotifyAction(me, 0x11);
        SCR_SetMetaLabel(0x44);
    }
    n = 0;
    goto L_check;
L_D790:
    if (n++ == 0) goto L_D7D8;
    return 1;
L_D7A8:
    if (Enemy_IsAnimFinished() == 0) goto L_D7C4;
    SCR_SetMetaLabel(0);
    goto L_check;
L_D7C4:
    Enemy_SetRotationToTarget();
L_D7D8:
    if (n-- != 0) goto L_D7A8;
L_check:
    if (SCR_i_GetMetaLabel() != 0) goto L_D790;
    Enemy_StopCurrentAction();
    return 2;
}

// _Enemy_Action_Shift__9RS2_EnemyFv
long RS2_Enemy::_Enemy_Action_Shift() {
    long n;
    if (SCR_i_GetMetaLabel() != 0x45) {
        Enemy_PlayAnimShiftSide();
        SCR_SetMetaLabel(0x45);
    }
    n = 0;
    goto L_check;
L_D854:
    if (n++ == 0) goto L_D89C;
    return 1;
L_D86C:
    if (Enemy_IsAnimFinished() == 0) goto L_D888;
    SCR_SetMetaLabel(0);
    goto L_check;
L_D888:
    Enemy_SetRotationToTarget();
L_D89C:
    if (n-- != 0) goto L_D86C;
L_check:
    if (SCR_i_GetMetaLabel() != 0) goto L_D854;
    E_L(m_vars, 0xa00) = 0;
    Enemy_StopCurrentAction();
    return 2;
}

// NOT YET WRITTEN: _Enemy_Action_GridMove
