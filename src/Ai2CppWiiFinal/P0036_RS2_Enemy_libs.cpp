#include "ai2cpp/scr2cpp.h"

// Field accessors for the raw enemy data block (this->m_d78) and the second block (this->m_d7c).
#define E_L(p, o) (*(long*)((char*)(p) + (o)))
#define E_F(p, o) (*(float*)((char*)(p) + (o)))
#define E_P(p, o) (*(void**)((char*)(p) + (o)))

struct MDF;
struct SKL;
struct ACT;
struct S_DamageContext;
struct S_FightEvent;
struct SCR_tt_Trigger_;

extern void* lbl_1_bss_1C4;
extern void* lbl_1_bss_1D8;
extern unsigned long lbl_1_bss_1C0[];

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
OBJ* SCR_ObjMe_C();
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
float OBJ_Dist_C(OBJ* a, OBJ* b);
SKL* SKL_ObjGetByChannel_C(SKL* s, long ch);
float MTH_FloatRand_C(float a, float b);
float TIME_GetDT_C();
long MTH_FloatNullEpsilon_C(float f);
void ACT_ForceBlend_C(ACT* a, long v);
void ACT_CurPlaySpeedSet_C(ACT* a, float v);
unsigned long SCR_TrackGet_C(long t);

// Other script classes (defined in other translation units; only declared here).
class RS2_Pawn_Player_libs {
public:
    float PawnPlr_GetFKFactor(long k);
    long PawnPlr_IsHiddenMoveActivated(long id);
    long PawnPlr_IsTargetAccessible();
};
class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsTargetToParry(object o);
};
class RS2_PlayerController_libs {
public:
    MDF* PC_GetPawnMdf();
    long PC_GetSlashAbility();
    long PC_GetCurrentHiddenMoveOffset();
};
class RS2_EnemyPositioningManager_libs {
public:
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

class RS2_Enemy_libs : public SCR2CPP_BaseModel {
public:
    char pad8[0x78 - 0x8];
    void* m_d78;   // 0x78: enemy data block
    void* m_d7c;   // 0x7C: second block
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
};

long RS2_Enemy_libs::Enemy_GetFamily() {
    SCR2CPP_Context ctx(m_scr);
    long s = E_L(m_d78, 0x1c);
    if (s >= 0x15) {
        if (s >= 0x36) {
            if (s >= 0x45) goto m1;
            goto g2;
        }
        if (s >= 0x27) goto g1;
        if (s >= 0x18) goto g0;
        goto m1;
    }
    if (s == 9) goto m1;
    if (s > 9) {
        if (s == 0xf) goto m1;
        if (s > 0xf) goto g2;
        goto g1;
    }
    if (s >= 4) goto g0;
    goto m1;
g0:
    return 0;
g1:
    return 1;
g2:
    return 2;
m1:
    return -1;
}

long RS2_Enemy_libs::Enemy_IsInCriticalState() {
    SCR2CPP_Context ctx(m_scr);
    long fam = RS2_Enemy_libs::Enemy_GetFamily();
    float f1 = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)E_P(SCR_go_GetUniverseInit(), 0x13e6c)))->PawnPlr_GetFKFactor(fam);
    float a = E_F(m_d78, 0x8);
    float b = E_F(m_d78, 0x4) * (E_F(m_d78, 0x1798) + f1);
    return a <= b;
}

long RS2_Enemy_libs::Enemy_GetCurrentStanceType() {
    SCR2CPP_Context ctx(m_scr);
    if (E_F(m_d78, 0x8) <= 0.0f) return -1;
    object me;
    me.m_handle = SCR_ObjMe_C();
    if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)E_P(SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_IsTargetToParry(me)) return 4;
    if (!Enemy_IsInCriticalState()) {
        if (MTH_FloatNullEpsilon_C(E_F(m_d78, 0x1f1c))) return -1;
        switch (E_L(m_d78, 0x1f20)) {
        case 1: return 0;
        case 2: return 1;
        case 5: return 2;
        case 3: return 3;
        case 4: return 3;
        default: return -1;
        }
    }
    long t = E_L(m_d78, 0x20);
    if (t == 2 || t == 0x27 || t == 0x13 || t == 0x1a) return -1;
    if (MTH_FloatNullEpsilon_C(E_F(m_d78, 0x1f1c))) {
        long v = E_L(m_d78, 0x1f20);
        if (v != -1 && v != 0) return -1;
    }
    switch (E_L(m_d78, 0x1f20)) {
    case 1: return 0;
    case 2: return 1;
    case 5: return 2;
    case 3: return 3;
    case 4: return 3;
    default: return 0;
    }
}

// NONMATCHING: 99.2% loop register allocation (i/pawn/off) differs from the original
long RS2_Enemy_libs::Enemy_CheckFKAvailableForStance(long st) {
    SCR2CPP_Context ctx(m_scr);
    void* pawn = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)E_P(SCR_go_GetUniverseInit(), 0x13e70)))->PC_GetPawnMdf();
    long hid = 0;
    long off = 0;
    long i = 0;
    for (; i < E_L(m_d78, 0x18f8); i++, off += 0xc) {
        if (st != E_L((char*)m_d78 + off, 0x18fc)) continue;
        hid = E_L((char*)m_d78 + off, 0x1900);
        if (hid != -1) {
            if (!((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)pawn))->PawnPlr_IsHiddenMoveActivated(hid)) continue;
        }
        return E_L((char*)m_d78 + off, 0x1904);
    }
    return -1;
}

long RS2_Enemy_libs::Enemy_CheckFKAvailableForContext(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long n = E_L(m_d78, 0x18f8);
    for (long i = 0; i < n; i++) {
        char* e = (char*)m_d78 + i * 0xc;
        if (a != E_L(e, 0x18fc)) continue;
        if (b != E_L(e, 0x1900)) continue;
        return E_L(e, 0x1904);
    }
    return -1;
}

long RS2_Enemy_libs::Enemy_IsInFKFromLift() {
    SCR2CPP_Context ctx(m_scr);
    long s = E_L(m_d78, 0x20);
    if (s == 0x12) return 1;
    if (s == 0xa && E_L(m_d78, 0x24) == 0x12) return 1;
    return 0;
}

long RS2_Enemy_libs::Enemy_IsInFKRangeForCurrentStance() {
    SCR2CPP_Context ctx(m_scr);
    long st = Enemy_GetCurrentStanceType();
    if (st == -1) return 0;
    float r;
    switch (st) {
    case 0: r = 12.0f; break;
    case 1: r = 12.0f; break;
    case 2: r = 12.0f; break;
    case 3: r = 12.0f; break;
    case 4: r = 9.0f; break;
    default: r = 12.0f; break;
    }
    float dist = OBJ_Dist_C(m_obj, (OBJ*)lbl_1_bss_1C4);
    if (!(dist < r)) goto r0;
    if (st != 0) goto r1;
    if (!(Enemy_GetCurAnimFlags() & 1)) goto r1;
    if (E_F(m_d78, 0x1e6c) > 2.0f) return 0;
r1:
    return 1;
r0:
    return 0;
}

long RS2_Enemy_libs::Enemy_IsFinishKillable() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsKilled()) return -1;
    void* univ = SCR_go_GetUniverseInit();
    if (E_P(univ, 0x13e70) != 0) {
        if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)E_P(univ, 0x13e70)))->PC_GetSlashAbility() == 0) return -1;
    }
    if (E_L(m_d78, 0x618) > 0) return -1;
    long st = Enemy_GetCurrentStanceType();
    if (Enemy_CheckFKAvailableForStance(st) == -1) goto neg;
    if (Enemy_IsInFKRangeForCurrentStance()) {
        if (Enemy_IsPlayerDetected()) {
            if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)E_P(SCR_go_GetUniverseInit(), 0x13e6c)))->PawnPlr_IsTargetAccessible()) return 1;
        }
    }
    return 0;
neg:
    return -1;
}

long RS2_Enemy_libs::Enemy_IsFinishKillAvailable(long k) {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsFinishKillable() != 1) return 0;
    long st = Enemy_GetCurrentStanceType();
    if (Enemy_CheckFKAvailableForContext(st, k) == -1) goto zero;
    return 1;
zero:
    return 0;
}

long RS2_Enemy_libs::Enemy_IsShot() {
    SCR2CPP_Context ctx(m_scr);
    long s = E_L(m_d78, 0x20);
    if (s == 8 || s == 0x12) return 1;
    return 0;
}

long RS2_Enemy_libs::Enemy_GetEpmSlotType() {
    SCR2CPP_Context ctx(m_scr);
    long idx = E_L(m_d78, 0x16f0);
    if (idx < 0) goto neg;
    MDF* m = OBJ_MDFGet_C((OBJ*)lbl_1_bss_1D8, 0, 0);
    return ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)m))->EPM_GetSlotType(idx);
neg:
    return -1;
}

void RS2_Enemy_libs::Enemy_SetSlotDestinationIndex(long v) {
    SCR2CPP_Context ctx(m_scr);
    E_L(m_d78, 0x16f0) = v;
    E_F(m_d78, 0x16f4) = MTH_FloatRand_C(1.0f, 3.0f);
}

long RS2_Enemy_libs::Enemy_GetSlotDestinationIndex() {
    SCR2CPP_Context ctx(m_scr);
    return E_L(m_d78, 0x16f0);
}

float RS2_Enemy_libs::Enemy_GetSlotDestinationTime() {
    SCR2CPP_Context ctx(m_scr);
    return E_F(m_d78, 0x16f4);
}

void RS2_Enemy_libs::Enemy_UpdateSlotDestinationTime() {
    SCR2CPP_Context ctx(m_scr);
    if (E_F(m_d78, 0x16f4) > 0.0f) {
        float dt = TIME_GetDT_C();
        E_F(m_d78, 0x16f4) = E_F(m_d78, 0x16f4) - dt;
    }
}

void RS2_Enemy_libs::Enemy_SetSlidingInertia(vector v) {
    SCR2CPP_Context ctx(m_scr);
    *(vector*)((char*)m_d78 + 0x1f44) = v;
}

long RS2_Enemy_libs::Enemy_IsPlayerDetected() {
    SCR2CPP_Context ctx(m_scr);
    return E_L(m_d78, 0x1e78);
}

long RS2_Enemy_libs::Pawn_IsPlayerDetected() {
    SCR2CPP_Context ctx(m_scr);
    return RS2_Enemy_libs::Enemy_IsPlayerDetected();
}

long RS2_Enemy_libs::Enemy_GetNbOfTicketMax() {
    SCR2CPP_Context ctx(m_scr);
    return E_L(m_d78, 0x8e8);
}

long RS2_Enemy_libs::Enemy_IsUsedFirstTicket() {
    SCR2CPP_Context ctx(m_scr);
    return E_L(m_d78, 0x8e4);
}

long RS2_Enemy_libs::Enemy_CanBeCountered() {
    SCR2CPP_Context ctx(m_scr);
    return E_L(m_d78, 0x458);
}

long RS2_Enemy_libs::Enemy_IsSlashHorizontal() {
    SCR2CPP_Context ctx(m_scr);
    if (E_L(m_d78, 0x8a4) == 0) return 0;
    unsigned long v = (unsigned long)(E_L(m_d7c, 0x2f34) - 1);
    if (v <= 1) return 1;
    return 0;
}

long RS2_Enemy_libs::Enemy_GetAttackDir() {
    SCR2CPP_Context ctx(m_scr);
    return E_L(m_d7c, 0x2f34);
}

object RS2_Enemy_libs::Enemy_GetSnapBone() {
    SCR2CPP_Context ctx(m_scr);
    MDF* m = OBJ_MDFGet_C(m_obj, 6, 0);
    if (m != 0) {
        object r;
        r.m_handle = SKL_ObjGetByChannel_C((SKL*)m, 0xa7);
        return r;
    }
    object z;
    z.m_handle = 0;
    return z;
}

long RS2_Enemy_libs::Enemy_GetFPSFinishKillActID() {
    SCR2CPP_Context ctx(m_scr);
    char* e = (char*)m_d78 + E_L(m_d78, 0x17d4) * 0x18;
    return E_L(e, 0x17dc);
}

long RS2_Enemy_libs::Enemy_IsFinishKillBackSynchro() {
    SCR2CPP_Context ctx(m_scr);
    char* e = (char*)m_d78 + E_L(m_d78, 0x17d4) * 0x18;
    return E_L(e, 0x17e4);
}

long RS2_Enemy_libs::Enemy_IsSwordFinishKill() {
    SCR2CPP_Context ctx(m_scr);
    char* e = (char*)m_d78 + E_L(m_d78, 0x17d4) * 0x18;
    return E_L(e, 0x17e8);
}

void RS2_Enemy_libs::Enemy_PlayFinishKill(long b) {
    SCR2CPP_Context ctx(m_scr);
    if (b != 0) {
        void* nat = SCR_go_GetNativeObject((SCR*)E_P(SCR_go_GetUniverseInit(), 0x13e70));
        long off = ((RS2_PlayerController_libs*)nat)->PC_GetCurrentHiddenMoveOffset();
        ACT_ForceBlend_C((ACT*)E_P(m_d78, 0x18), 0);
        char* e = (char*)m_d78 + E_L(m_d78, 0x17d4) * 0x18;
        Pawn_PlayAnim(off + E_L(e, 0x17d8), 1, 1.0f);
        ACT_CurPlaySpeedSet_C((ACT*)E_P(m_d78, 0x18), 0.0f);
    } else {
        ACT_CurPlaySpeedSet_C((ACT*)E_P(m_d78, 0x18), 1.0f);
        E_L(m_d78, 0x17c8) = 2;
    }
}

float RS2_Enemy_libs::Enemy_GetFinishKillAreaRadius() {
    SCR2CPP_Context ctx(m_scr);
    char* e = (char*)m_d78 + E_L(m_d78, 0x17d4) * 0x18;
    return E_F(e, 0x17e0);
}

long RS2_Enemy_libs::Enemy_GetMyInteractionActID() {
    SCR2CPP_Context ctx(m_scr);
    return E_L(m_d78, 0x19f4);
}

long RS2_Enemy_libs::Enemy_GetNbAnimsForCurrentInteraction() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

void RS2_Enemy_libs::Enemy_PlayInteraction() {
    SCR2CPP_Context ctx(m_scr);
    if (E_L(m_d78, 0x19b4) != 0) {
        long idx = E_L(m_d78, 0x1a10);
        E_L((char*)m_d78 + idx * 4, 0x19fc) = 1;
        idx = E_L(m_d78, 0x1a10);
        if (Enemy_GetNbAnimsForCurrentInteraction() > idx) {
            Pawn_PlayAnim(E_L(m_d78, 0x19f0) + idx, 1, 1.0f);
        }
        E_L(m_d78, 0x1a10) = E_L(m_d78, 0x1a10) + 1;
    }
}

long RS2_Enemy_libs::Enemy_GetInteraction_Type() {
    SCR2CPP_Context ctx(m_scr);
    return E_L(m_d78, 0x19e8);
}

MDF* RS2_Enemy_libs::Enemy_GetVisual() {
    SCR2CPP_Context ctx(m_scr);
    MDF* m = OBJ_MDFGet_C(m_obj, 6, 0);
    SKL* s = SKL_ObjGetByChannel_C((SKL*)m, 0);
    return OBJ_MDFGet_C((OBJ*)s, 3, 0);
}

float RS2_Enemy_libs::Enemy_GetInteraction_ZoneRadius() {
    SCR2CPP_Context ctx(m_scr);
    return 1.0f;
}

float RS2_Enemy_libs::Enemy_GetInteraction_DistanceSnap() {
    SCR2CPP_Context ctx(m_scr);
    return 1.0f;
}

float RS2_Enemy_libs::Enemy_GetOpeningGaugeValue() {
    SCR2CPP_Context ctx(m_scr);
    return E_F(m_d78, 0x1734);
}

long RS2_Enemy_libs::Enemy_GetEcoEntryType() {
    SCR2CPP_Context ctx(m_scr);
    long v = E_L(m_d78, 0x1d50);
    if (v == 0) return 0;
    void* nat = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)v, 0, 0));
    return ((FightSpawnPoint_libs*)nat)->FightSpawnPoint_GetEcoEntryType();
}

long RS2_Enemy_libs::Enemy_IsEcoEntryRun() {
    SCR2CPP_Context ctx(m_scr);
    long v = E_L(m_d78, 0x1d50);
    if (v == 0) return 0;
    void* nat = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)v, 0, 0));
    return ((FightSpawnPoint_libs*)nat)->FightSpawnPoint_IsEcoEntryRun();
}

float RS2_Enemy_libs::Enemy_GetEcoEntryTime() {
    SCR2CPP_Context ctx(m_scr);
    long v = E_L(m_d78, 0x1d50);
    if (v == 0) return 0.0f;
    void* nat = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)v, 0, 0));
    return ((FightSpawnPoint_libs*)nat)->FightSpawnPoint_GetEcoEntryTime();
}

long RS2_Enemy_libs::Enemy_GetEntryType() {
    SCR2CPP_Context ctx(m_scr);
    long v = E_L(m_d78, 0x1d50);
    if (v == 0) return 0;
    void* nat = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)v, 0, 0));
    return ((FightSpawnPoint_libs*)nat)->FightSpawnPoint_GetEntryType();
}

long RS2_Enemy_libs::Enemy_GetEntryEndType() {
    SCR2CPP_Context ctx(m_scr);
    long v = E_L(m_d78, 0x1d50);
    if (v == 0) return 0;
    void* nat = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)v, 0, 0));
    return ((FightSpawnPoint_libs*)nat)->FightSpawnPoint_GetEntryEndType();
}

float RS2_Enemy_libs::Enemy_GetEntryTime() {
    SCR2CPP_Context ctx(m_scr);
    long v = E_L(m_d78, 0x1d50);
    if (v == 0) return 0.0f;
    void* nat = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)v, 0, 0));
    return ((FightSpawnPoint_libs*)nat)->FightSpawnPoint_GetEntryTime();
}

float RS2_Enemy_libs::Enemy_GetAttackDistance() {
    SCR2CPP_Context ctx(m_scr);
    return E_F(m_d78, 0x8ec);
}

long RS2_Enemy_libs::Enemy_IsEnemySnapable(long k) {
    SCR2CPP_Context ctx(m_scr);
    switch (E_L(m_d78, 0x20)) {
    case 2: case 4: case 6: case 10: case 13: case 17: case 18: case 19: case 35: case 45:
        return 0;
    case 8:
        if ((unsigned long)(k - 1) <= 1) goto cmpz;
        if (k == 4) goto one;
        goto dflt;
    cmpz:
        return E_F(m_d78, 0x1ea0) < E_F(m_d78, 0x1e98);
    one:
        return 1;
    default:
    dflt:
        return 1;
    }
}

long RS2_Enemy_libs::Enemy_IsActionSlash() {
    unsigned long* t = lbl_1_bss_1C0;
    SCR2CPP_Context ctx(m_scr);
    unsigned long v = SCR_TrackGet_C(1);
    if (v == t[2]) goto one;
    v = SCR_TrackGet_C(1);
    if (v == t[0]) goto one;
    v = SCR_TrackGet_C(1);
    if (v != t[3]) goto zero;
one:
    return 1;
zero:
    return 0;
}

void RS2_Enemy_libs::Enemy_SetEnemyIndex(long v) {
    SCR2CPP_Context ctx(m_scr);
    E_L(m_d78, 0x16f8) = v;
}

long RS2_Enemy_libs::Enemy_GetLastDamageTypeRecorded() {
    SCR2CPP_Context ctx(m_scr);
    return E_L(m_d7c, 0xa0);
}

float RS2_Enemy_libs::Enemy_GetLastDamageInValue() {
    SCR2CPP_Context ctx(m_scr);
    return E_F(m_d7c, 0xd0);
}

float RS2_Enemy_libs::Enemy_GetWaitDurationAfterImpact() {
    SCR2CPP_Context ctx(m_scr);
    return 0.0f;
}
