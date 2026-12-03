#include "ai2cpp/interfaces.h"

struct S_DamageContext {
    long f00; long f04; long f08; long f0C; long f10; long f14;
    long f18; long f1C; long f20; long f24; long f28; long f2C;
    float f30; float f34; float f38; float f3C;
    vector v40; vector v4C; vector v58;
    float f64; long f68; long f6C; long result;   // 0x70
};
struct MDF; struct S_FightEvent; struct SCR_tt_Trigger_;

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad0C[0x30 - 0x0C];
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual vector Actor_GetPosition();
    virtual vector Actor_GetSpecialMoveStartPos();
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual float Actor_GetTimeOfDeath();
    virtual float Actor_GetDeathLatency();
    virtual long Actor_GetNumImpactAreas();
    virtual object Actor_GetImpactAreaObject(long);
    virtual object Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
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
    virtual long Enemy_GetDodgeSlashType(long, long);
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
    virtual long Enemy_ProcessDodgeOnSlashNotified();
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

class RS2_Actor : public RS2_Actor_libs {
public:
};

class RS2_Actor_Enhanced_libs : public RS2_Actor {
public:
    void* m_vars;          // 0x30
    void* m_initVars;      // 0x34
    void* m_staticVars;    // 0x38
    long m_fnResult;       // 0x3C
    long m_pubResult;      // 0x40
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual void Actor_DamageContext_Reset(S_DamageContext&);
};

class RS2_Pawn_libs : public RS2_Actor_Enhanced_libs {
public:
    char padPawn44[0x78 - 0x44];
    object Pawn_GetImpactAreaObject(long);
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual float Actor_GetTimeOfDeath();
    virtual float Actor_GetDeathLatency();
    virtual long Actor_GetNumImpactAreas();
    virtual object Actor_GetImpactAreaObject(long);
    virtual object Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual void Pawn_PlayAnim(long, long, float);
    virtual void Pawn_SetCurAnimRatio(float);
    virtual void Pawn_SetCurAnimFrame(long);
    virtual void Pawn_ActivateCollisionCylinder(long);
    virtual void Pawn_AddImpactArea(long, long, long, vector, vector, vector);
    virtual void Pawn_ActivateImpactAreas(long);
    virtual void Pawn_GetLastSlashImpactArea();
};

class RS2_Pawn : public RS2_Pawn_libs {
public:
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

class RS2_Enemy_libs : public RS2_Pawn {
public:
    void* m_vars78;   // 0x78
    void* m_vars7C;   // 0x7C
    char padEnemy80[0xEC - 0x80];
    static void Enemy_Headers_StaticInit();
    long Enemy_Headers_Init(SCR* scr);
    static void Enemy_Public_StaticInit();
    long Enemy_Public_Init(SCR* scr);
    void Enemy_RemoveFromTargettingManager();
    void Enemy_TakeCoverPoints();
    void Enemy_TakeShootPoints();
    void Enemy_ReleaseShootPoint();
    void Enemy_SetArmourActivity(long);
    void Enemy_SetArmourRender(long);
    void Enemy_ResetArmour();
    void Enemy_DestroyArmourId(long);
    void Enemy_DamageArmourId(long);
    void Enemy_CleanCoverAndShootPoints();
    void Enemy_SetFightScene(object);
    void Enemy_ToneSet();
    long Enemy_ToneGet();
    void Enemy_Sfx_DestroyArmourId(long);
    void Enemy_Sfx_DamageArmourId(long);
    long Enemy_ComputeAttackerQuadrant(object o);
    long Enemy_ShouldCounterSlashSpam();
    void Enemy_ActiveGridTag_CurrentPos(long);
    void Enemy_SetSlotDestinationIndex(long);
    void Enemy_Sfx_Shadow_UpdatePosAndDir();
    long Enemy_GetEntryType();
    void Enemy_SetEnabledGravity(long);
    virtual ~RS2_Enemy_libs();
    virtual long Actor_IsDead();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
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
    virtual object Pawn_GetHeadImpactAreaObject();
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
    virtual long Enemy_GetDodgeSlashType(long, long);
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
    virtual long Enemy_ProcessDodgeOnSlashNotified();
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


long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long MTH_IntRand_C(long, long);
struct MDF;
struct FightShootPoint_libs { void FightShootPoint_Release(); };
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
struct FightCoverPoint_libs { void FightCoverPoint_Release(); };
struct RS2_EnemyManager_libs { object EnemyManager_GetCurrentFightSituation(); long EnemyManager_AllowEnemyAndLaunchReflexAttack(object o); void EnemyManager_EnemyInfo(object o, long v); long EnemyManager_IsFightingInProgress(); };
struct RS2_EnemyPositioningManager_libs { void EPM_ReleaseSlot(long v); };
extern char lbl_1_bss_D8[];
struct SCR_tt_Function_;
struct ACT;
struct DYN;
struct MDF;
void SCR_TrackStop_C(long a);
void SCR_TrackTransitionReset_C(long a);
void OBJ_PosInitGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void ACT_MixOff_C(ACT* a, long v);
void MDF_ControlApplySet_C(MDF* m, long v);
void OBJ_ControlApplySet_C(OBJ* o, long v);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void DYN_UnColRemove_C(DYN* d, OBJ* o);
void DYN_UnColAdd_C(DYN* d, OBJ* o);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);

struct FightSituation_libs { object FightSituation_GetCurrentWave(); };
struct RS2_Pawn_Player_libs { float PawnPlr_GetAttackID(); };
extern unsigned long lbl_1_bss_F8;
long SCR_MainActorGet_C(long a);
long OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
struct FightWave_libs {
    object FightWave_GetCoverPointsGroup(long i, long n);
    object FightWave_GetCoverPoints(long i);
    long FightWave_GetCoverPointNumber();
    object FightWave_GetShootPointsGroup(long i, long n);
    object FightWave_GetShootPointByIndex(long i);
    long FightWave_GetShootPointNumber();
};
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void MATANIM_SetInt_C(long a, long b, long c, long d);
struct RS2_Targetting_Manager_libs {
    void TgtMgr_AddTarget(object o, long v);
    void TgtMgr_RemoveTarget(object o);
};

void RS2_Enemy_libs::Enemy_Headers_StaticInit() {}

long RS2_Enemy_libs::Enemy_Headers_Init(SCR* scr) { return 0; }

void RS2_Enemy_libs::Enemy_Public_StaticInit() {}

long RS2_Enemy_libs::Enemy_Public_Init(SCR* scr) { return 0; }

void RS2_Enemy_libs::Pawn_NotifyPlayerPowerSlash(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    object mainA;
    *(long*)&mainA = SCR_MainActorGet_C(0);
    long r28 = OBJ_GetModifier(m_scr, *(object*)&m_obj, mainA, lbl_1_bss_F8);
    *(long*)((char*)m_vars7C + 0x98) = SCR_MainActorGet_C(0);
    *(long*)((char*)m_vars7C + 0xA0) = 1;
    *(float*)((char*)m_vars7C + 0xD4) = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)r28))->PawnPlr_GetAttackID();
    object c;
    *(long*)&c = *(long*)((char*)m_vars7C + 0x98);
    *(long*)((char*)m_vars7C + 0x100) = RS2_Enemy_libs::Enemy_ComputeAttackerQuadrant(c);
    *(long*)((char*)m_vars7C + 0xB0) = b;
    *(long*)((char*)m_vars7C + 0xAC) = a;
    *(long*)((char*)m_vars7C + 0x108) = 0;
    if (*(long*)((char*)m_vars78 + 0x20) == 7 || *(float*)((char*)m_vars78 + 0x5C0) > *(float*)((char*)m_vars7C + 0x2D28) + 3.6f) {
        return;
    }
    if (b == 1) {
        *(long*)((char*)m_vars7C + 0x2EF0) = *(long*)((char*)m_vars7C + 0x2EF0) + 1;
    }
    long s = *(long*)((char*)m_vars78 + 0x20);
    if ((unsigned long)(s - 0x11) <= 2 || s == 0xA) {
        return;
    }
    if (*(long*)((char*)m_vars78 + 0x8DC) != 0) {
        return;
    }
    if (*(long*)((char*)m_vars7C + 0x2E1C) == 0) {
        return;
    }
    if (Enemy_ProcessDodgeOnSlashNotified()) {
        long t = Enemy_GetDodgeSlashType(*(long*)((char*)m_vars7C + 0xAC), *(long*)((char*)m_vars7C + 0xB0));
        if (t != 0) {
            *(long*)((char*)m_vars78 + 0x464) = t;
            vector vec;
            *(long*)((char*)m_vars7C + 0x2E18) = 1;
            *(long*)((char*)m_vars7C + 0x2E1C) = 0;
            *(long*)((char*)m_vars7C + 0x108) = 0x20;
            OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&vec);
            *(vector*)((char*)m_vars78 + 0x2B80) = vec;
            Enemy_GotoState_DodgeSlash();
            return;
        }
    }
    if (Enemy_ShouldCounterSlashSpam()) {
        object me;
        *(long*)&me = SCR_ObjMe_C();
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E7C)))->EnemyManager_AllowEnemyAndLaunchReflexAttack(me)) {
            *(long*)((char*)m_vars7C + 0x2EF0) = 0;
            *(long*)((char*)m_vars7C + 0x2E18) = 1;
            *(long*)((char*)m_vars7C + 0x2E1C) = 0;
            Enemy_SetReflexAttack(1);
            return;
        }
    }
}

void RS2_Enemy_libs::Pawn_ResetPlayerSlashSpam() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars7C + 0x2EF0) = 0;
}

void RS2_Enemy_libs::Enemy_AddInTargettingManager() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars78 + 0x2B90) != 0) {
        object o;
        *(long*)&o = SCR_ObjMe_C();
        ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13EA4)))->TgtMgr_AddTarget(o, 1);
    } else {
        object o;
        *(long*)&o = SCR_ObjMe_C();
        ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13EA4)))->TgtMgr_AddTarget(o, 3);
    }
}

void RS2_Enemy_libs::Enemy_RemoveFromTargettingManager() {
    SCR2CPP_Context ctx(m_scr);
    object o;
    *(long*)&o = SCR_ObjMe_C();
    ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13EA4)))->TgtMgr_RemoveTarget(o);
}

// NONMATCHING: 97.8% register allocation in the loop over cover points
void RS2_Enemy_libs::Enemy_TakeCoverPoints() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars7C + 0x2DC0) != 0) {
        object fs = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E7C)))->EnemyManager_GetCurrentFightSituation();
        if (*(long*)&fs != 0) {
            MDF* m1 = OBJ_MDFGet_C((OBJ*)*(long*)&fs, 0, 0);
            if (m1 != 0) {
                object wv = ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m1))->FightSituation_GetCurrentWave();
                if (*(long*)&wv != 0) {
                    MDF* m2 = OBJ_MDFGet_C((OBJ*)*(long*)&wv, 0, 0);
                    if (m2 != 0) {
                        SCR* wave = (SCR*)m2;
                        if (*(long*)((char*)m_vars78 + 0x2C14) != -1) {
                            long o; long i;
                            o = 0;
                            *(long*)((char*)m_vars78 + 0x2BE8) = o;
                            i = 0;
                            for (; i < 10; i++, o += 4) {
                                object g = ((FightWave_libs*)SCR_go_GetNativeObject(wave))->FightWave_GetCoverPointsGroup(i, *(long*)((char*)m_vars78 + 0x2C14));
                                if (g.m_handle != 0) {
                                    *(long*)((char*)m_vars78 + o + 0x2B98) = *(long*)&g;
                                    *(long*)((char*)m_vars78 + 0x2BE8) = *(long*)((char*)m_vars78 + 0x2BE8) + 1;
                                }
                            }
                        } else {
                            *(long*)((char*)m_vars78 + 0x2BE8) = ((FightWave_libs*)SCR_go_GetNativeObject(wave))->FightWave_GetCoverPointNumber();
                            for (long i = 0, o = 0; i < *(long*)((char*)m_vars78 + 0x2BE8); i++, o += 4) {
                                object g = ((FightWave_libs*)SCR_go_GetNativeObject(wave))->FightWave_GetCoverPoints(i);
                                *(long*)((char*)m_vars78 + o + 0x2B98) = *(long*)&g;
                            }
                        }
                    }
                }
            }
        }
    }
}

// NONMATCHING: 97.9% register allocation in the loop over shoot points
void RS2_Enemy_libs::Enemy_TakeShootPoints() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars7C + 0x2DBC) != 0) {
        if (*(long*)((char*)m_vars78 + 0x5D0) == 0) {
            object fs = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E7C)))->EnemyManager_GetCurrentFightSituation();
            if (*(long*)&fs != 0) {
                MDF* m1 = OBJ_MDFGet_C((OBJ*)*(long*)&fs, 0, 0);
                if (m1 != 0) {
                    object wv = ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m1))->FightSituation_GetCurrentWave();
                    if (*(long*)&wv != 0) {
                        MDF* m2 = OBJ_MDFGet_C((OBJ*)*(long*)&wv, 0, 0);
                        if (m2 != 0) {
                            SCR* wave = (SCR*)m2;
                            *(long*)((char*)m_vars78 + 0x2BEC) = ((FightWave_libs*)SCR_go_GetNativeObject(wave))->FightWave_GetShootPointNumber();
                            if (*(long*)((char*)m_vars78 + 0x2C18) != -1) {
                                long o; long i;
                                o = 0;
                                *(long*)((char*)m_vars78 + 0x2BEC) = o;
                                i = 0;
                                for (; i < 10; i++, o += 4) {
                                    object g = ((FightWave_libs*)SCR_go_GetNativeObject(wave))->FightWave_GetShootPointsGroup(i, *(long*)((char*)m_vars78 + 0x2C18));
                                    if (g.m_handle != 0) {
                                        *(long*)((char*)m_vars78 + o + 0x2BC0) = *(long*)&g;
                                        *(long*)((char*)m_vars78 + 0x2BEC) = *(long*)((char*)m_vars78 + 0x2BEC) + 1;
                                    }
                                }
                            } else {
                                for (long i = 0, o = 0; i < *(long*)((char*)m_vars78 + 0x2BEC); i++, o += 4) {
                                    object g = ((FightWave_libs*)SCR_go_GetNativeObject(wave))->FightWave_GetShootPointByIndex(i);
                                    *(long*)((char*)m_vars78 + o + 0x2BC0) = *(long*)&g;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void RS2_Enemy_libs::Enemy_ReleaseShootPoint() {
    SCR2CPP_Context ctx(m_scr);
    if (*(OBJ**)((char*)m_vars78 + 0x5D0) != 0) {
        MDF* m = OBJ_MDFGet_C(*(OBJ**)((char*)m_vars78 + 0x5D0), 0, 0);
        if (m != 0) {
            ((FightShootPoint_libs*)SCR_go_GetNativeObject((SCR*)m))->FightShootPoint_Release();
        }
    }
}

void RS2_Enemy_libs::Enemy_SetArmourActivity(long v) {
    SCR2CPP_Context ctx(m_scr);
    long off; long i; i = 0; off = 0;
    for (; i < *(long*)((char*)m_vars78 + 0x614); i++, off += 0x2C) {
        *(long*)((char*)m_vars78 + off + 0x734) = v;
        OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars78 + off + 0x72C), v);
    }
}

void RS2_Enemy_libs::Enemy_SetArmourRender(long v) {
    SCR2CPP_Context ctx(m_scr);
    long off; long i; i = 0; off = 0;
    for (; i < *(long*)((char*)m_vars78 + 0x614); i++, off += 0x2C) {
        if (*(long*)((char*)m_vars78 + off + 0x734) != 0) {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars78 + off + 0x72C), v);
        }
    }
}

// NONMATCHING: 95.9% stack/register allocation of hoisted loop constants differs
void RS2_Enemy_libs::Enemy_ResetArmour() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars78 + 0x618) = *(long*)((char*)m_vars78 + 0x614);
    long off; long i; long z; long one; long two; long kb; i = 0; off = 0; z = off; one = 1; two = 2; kb = 0x10000000;
    for (; i < *(long*)((char*)m_vars78 + 0x614); i++, off += 0x2C) {
        *(long*)((char*)m_vars78 + 0x61C) |= *(long*)((char*)m_vars78 + off + 0x70C);
        *(long*)((char*)m_vars78 + off + 0x734) = one;
        long st = *(long*)((char*)m_vars78 + 0x620);
        switch (st) {
        case 2: *(long*)((char*)m_vars78 + off + 0x714) = one; break;
        case 3: *(long*)((char*)m_vars78 + off + 0x714) = two; break;
        default: *(long*)((char*)m_vars78 + off + 0x714) = z; break;
        }
        if (*(long*)((char*)m_vars78 + off + 0x714) > 0) {
            if (*(long*)((char*)m_vars78 + off + 0x728) != 0) {
                MATANIM_SetInt_C(*(long*)((char*)m_vars78 + off + 0x728), 1, kb + 1, one);
                MATANIM_SetInt_C(*(long*)((char*)m_vars78 + off + 0x728), 0, kb + 1, z);
            }
        }
        OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars78 + off + 0x72C), 1);
    }
}

void RS2_Enemy_libs::Enemy_DestroyArmourId(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (id >= 0 && id < *(long*)((char*)m_vars78 + 0x614)) {
        RS2_Enemy_libs::Enemy_Sfx_DestroyArmourId(id);
        *(long*)((char*)m_vars78 + id * 0x2C + 0x734) = 0;
        OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars78 + id * 0x2C + 0x72C), 0);
        if (*(long*)((char*)m_vars78 + 0x618) == *(long*)((char*)m_vars78 + 0x614)) {
            if (*(long*)((char*)m_vars78 + 0x620) == 1) {
                if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_vars78 + 0x62C))) {
                    SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_vars78 + 0x62C));
                }
            }
        }
        *(long*)((char*)m_vars78 + 0x628) = id;
        *(long*)((char*)m_vars78 + 0x618) = *(long*)((char*)m_vars78 + 0x618) - 1;
    }
}

void RS2_Enemy_libs::Enemy_DamageArmourId(long id) {
    SCR2CPP_Context ctx(m_scr);
    RS2_Enemy_libs::Enemy_Sfx_DamageArmourId(id);
    long off = id * 0x2C;
    *(long*)((char*)m_vars78 + off + 0x714) = *(long*)((char*)m_vars78 + off + 0x714) - 1;
    if (*(long*)((char*)m_vars78 + 0x618) == *(long*)((char*)m_vars78 + 0x614)) {
        if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_vars78 + 0x62C))) {
            SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_vars78 + 0x62C));
        }
    }
    if (*(long*)((char*)m_vars78 + off + 0x728) != 0) {
        long k = 0x10000000;
        MATANIM_SetInt_C(*(long*)((char*)m_vars78 + off + 0x728), 1, k + 1, 0);
        MATANIM_SetInt_C(*(long*)((char*)m_vars78 + off + 0x728), 0, k + 1, 1);
    }
}

// NONMATCHING: 97.8% register allocation in the two store loops
void RS2_Enemy_libs::Enemy_CleanCoverAndShootPoints() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Enemy_libs::Enemy_ReleaseShootPoint();
    long o; long z; o = 0; z = o;
    for (long k = 0; k < 10; k++) {
        *(long*)((char*)m_vars78 + o + 0x2B98) = z;
        o += 4;
    }
    o = 0;
    for (long k = 0; k < 10; k++) {
        *(long*)((char*)m_vars78 + o + 0x2BC0) = 0;
        o += 4;
    }
    *(long*)((char*)m_vars78 + 0x5D0) = 0;
    if (*(long*)((char*)m_vars78 + 0x2BFC) != 0) {
        ((FightCoverPoint_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)m_vars78 + 0x2BFC)))->FightCoverPoint_Release();
        *(long*)((char*)m_vars78 + 0x2BFC) = 0;
    }
    *(long*)((char*)m_vars78 + 0x2C04) = 0;
    *(long*)((char*)m_vars78 + 0x2BE8) = 0;
    *(long*)((char*)m_vars78 + 0x2BEC) = 0;
    *(long*)((char*)m_vars78 + 0x2BF0) = -1;
    *(long*)((char*)m_vars78 + 0x2BF4) = 0;
    *(float*)((char*)m_vars78 + 0x2BF8) = 0.0f;
}

void RS2_Enemy_libs::Enemy_Activate(long activate) {
    char* g = lbl_1_bss_D8;
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars78 + 0x0) = activate;
    *(long*)((char*)m_vars78 + 0x458) = 0;
    if (activate == 0) {
        Enemy_ActiveGridTag_CurrentPos(0);
        SCR_TrackStop_C(0);
        SCR_TrackTransitionReset_C(0);
        SCR_TrackStop_C(2);
        SCR_TrackTransitionReset_C(2);
        SCR_TrackStop_C(1);
        SCR_TrackTransitionReset_C(1);
        SCR_TrackStop_C(3);
        SCR_TrackTransitionReset_C(3);
        Enemy_RemoveFromTargettingManager();
        MTH_tt_Vector3 vec;
        OBJ_PosInitGet_C(m_obj, &vec);
        OBJ_PosSet_C(m_obj, &vec);
        if (*(long*)((char*)m_vars78 + 0x16D8) > 0) {
            ACT_MixOff_C(*(ACT**)((char*)m_vars78 + 0x18), *(long*)((char*)m_vars78 + 0x16D8));
            *(long*)((char*)m_vars78 + 0x16D8) = -1;
            *(long*)((char*)m_vars78 + 0x16DC) = -1;
        }
        if (*(long*)((char*)m_vars78 + 0x18) != 0) {
            MDF_ControlApplySet_C(*(MDF**)((char*)m_vars78 + 0x18), 0);
        }
        OBJ_ControlApplySet_C(m_obj, 0);
        Enemy_Display(0);
        Enemy_CleanCoverAndShootPoints();
        Pawn_ActivateImpactAreas(0);
        Pawn_ActivateCollisionCylinder(0);
        object me;
        *(long*)&me = SCR_ObjMe_C();
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E7C)))->EnemyManager_EnemyInfo(me, 1);
        long r29 = *(long*)((char*)m_vars78 + 0x16F0);
        if (r29 > 0) {
            ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject(
                (SCR*)OBJ_MDFGet_C(*(OBJ**)(g + 0x24), 0, 0)))->EPM_ReleaseSlot(r29);
            Enemy_SetSlotDestinationIndex(-1);
        }
        MDF* mdf = OBJ_MDFGet_C(m_obj, 0x15, 0);
        if (mdf != 0) {
            OBJ* mainA = (OBJ*)SCR_MainActorGet_C(0);
            if (mainA != 0) {
                DYN_UnColRemove_C((DYN*)mdf, mainA);
            }
        }
    } else {
        if (*(long*)((char*)m_vars78 + 0x18) != 0) {
            MDF_ControlApplySet_C(*(MDF**)((char*)m_vars78 + 0x18), 1);
        }
        OBJ_ControlApplySet_C(m_obj, 1);
        Enemy_ResetArmour();
        Enemy_Sfx_Shadow_UpdatePosAndDir();
        Enemy_Display(1);
        Pawn_ActivateImpactAreas(1);
        Pawn_ActivateCollisionCylinder(1);
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E7C)))->EnemyManager_IsFightingInProgress() == 1) {
            if (Enemy_GetEntryType() == -1) {
                Enemy_SetEnabledGravity(1);
                Enemy_AddInTargettingManager();
                Enemy_GotoState_Inactive();
            } else {
                Enemy_GotoState_Enter();
            }
        } else {
            Enemy_SetEnabledGravity(1);
            Enemy_AddInTargettingManager();
            Enemy_PlayAnimEntry();
            Enemy_GotoState_Idle();
        }
        MDF* mdf = OBJ_MDFGet_C(m_obj, 0x15, 0);
        if (mdf != 0) {
            OBJ* mainA = (OBJ*)SCR_MainActorGet_C(0);
            if (mainA != 0) {
                DYN_UnColAdd_C((DYN*)mdf, mainA);
            }
        }
        *(long*)((char*)m_vars7C + 0xAFF0) = 0;
        *(long*)((char*)m_vars7C + 0xAFF4) = 0;
        SCR_TrackChange_C(0, *(SCR_tt_Function_**)(g + 0x10));
        SCR_TrackChange_C(3, *(SCR_tt_Function_**)(g + 0x0));
    }
}

void RS2_Enemy_libs::Actor_Activate(long a) {
    SCR2CPP_Context ctx(m_scr);
    Enemy_Activate(a);
}

long RS2_Enemy_libs::Enemy_IsDead() {
    SCR2CPP_Context ctx(m_scr);
    long r31 = 1;
    long r0 = 1;
    long s = *(long*)((char*)m_vars78 + 0x20);
    if (s != 2) {
        if (s != 0x27) r0 = 0;
    }
    if (r0 == 0 && s != 0x13) r31 = 0;
    return r31;
}

long RS2_Enemy_libs::Actor_IsDead() {
    SCR2CPP_Context ctx(m_scr);
    return Enemy_IsDead();
}

object RS2_Enemy_libs::Pawn_GetHeadImpactAreaObject() {
    SCR2CPP_Context ctx(m_scr);
    return Pawn_GetImpactAreaObject(0);
}

void RS2_Enemy_libs::Enemy_SetFightScene(object o) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars78 + 0x170C) = *(long*)&o;
}

void RS2_Enemy_libs::Enemy_ToneSet() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars78 + 0x41C) = MTH_IntRand_C(0, 3);
}

long RS2_Enemy_libs::Enemy_ToneGet() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars78 + 0x41C);
}

void RS2_Enemy_libs::Enemy_InitializeGrenade() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars78 + 0x9C0) = *(long*)((char*)m_vars78 + 0x9BC);
}

