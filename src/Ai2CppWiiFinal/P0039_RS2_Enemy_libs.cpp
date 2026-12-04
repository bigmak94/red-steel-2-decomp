#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

void* SCR_go_GetUniverseInit();
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
vector operator*(const vector& v, float f);
void* SCR_go_GetNativeObject(SCR* scr);
OBJ* SCR_ObjMe_C();
struct ObjFromPtr : object { ObjFromPtr(void* h) { m_handle = h; } };
inline object ObjMe() { return ObjFromPtr(SCR_ObjMe_C()); }
float TIME_Get_C();
struct ACT;
extern unsigned long lbl_1_bss_1E0;
extern unsigned long lbl_1_bss_1F8;
extern unsigned long lbl_1_bss_1FC;
extern unsigned long lbl_1_bss_208;
extern unsigned long lbl_1_bss_210;
extern unsigned long lbl_1_bss_1E8;
unsigned long SCR_TrackGet_C(long a);
float OBJ_SqrDist_C(OBJ* a, OBJ* b);
unsigned long LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
long ACT_CurGet_C(ACT* a);
float MTH_FloatRand_C(float a, float b);
long MTH_IntRand_C(long a, long b);
long SCR_MainActorGet_C(long a);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MTH_VecCrossProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
long MTH_FloatNullEpsilon_C(float f);
long OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
void DBG_TraceObj_C(SCR* scr, long a, OBJ* o);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void DBG_TraceEOL_C(SCR* scr, long a);

class RS2_Pawn_Player_libs {
public:
    long PawnPlr_IsInDashLiftState();
    void* PawnPlr_GetController();
    void PawnPlr_NotifyReceivingLiftAttack(long l);
};

class RS2_AutoTracking_libs {
public:
    void RS2_AutoTracking_Notify_EnemyKilled(long l);
};

class RS2_PlrPower_Shockwave_libs {
public:
    vector PlrPower_Shockwave_GetSight();
};

class RS2_PlayerController_libs {
public:
    void PC_TriggerLock_Forced(object o);
};

class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsNewAttackLaunchingMustBeAvoided();
    long EnemyManager_AllowEnemyToSlash(object o);
    void EnemyManager_SetMostDangerousEnemy(object o);
    void EnemyManager_RemoveFromAttackPosition(object o);
};

struct MDF;
struct SCR_tt_Trigger_;
struct S_DamageContext;
struct S_FightEvent;
struct l;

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
    virtual long Enemy_IsAnimStanceJumping();
    virtual long Enemy_IsAnimStanceLyingDown();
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
    virtual long Enemy_ShouldMoveInAttack();
    virtual void Enemy_ShouldRun(float);
    virtual void Enemy_ShouldTakeCover();
    virtual void Enemy_GetDodgeSlashType(long, long);
    virtual void Enemy_ChooseDodgeDir(long, long, long);
    virtual long Enemy_IsStateAllowProject();
    virtual void Enemy_IsStateAllowParry();
    virtual long Enemy_IsStateAllowReflexParry();
    virtual void Enemy_IsStateAllowDodge();
    virtual void Enemy_IsDodgeAvailable();
    virtual void Enemy_IsParryAvailable();
    virtual long Enemy_CanParryHiddenMove();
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
    virtual long Enemy_IsAttacking();
    virtual long Enemy_IsSlashing();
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
    virtual long Enemy_ShouldTauntBeforeNextSlash();
    virtual long Enemy_ShouldContinueToMove();
    virtual void Enemy_UpdateMoveDuringSlash(float);
    virtual void Enemy_UpdateMoveDuringBuildUp();
    virtual void Enemy_UpdateMoveDuringAttack();
    virtual void Enemy_UpdateMoveDuringStrongGuardBreaker();
    virtual long Enemy_ProcessComboChange();
    virtual long Enemy_ProcessCombo_StartElement(long);
    virtual long Enemy_ProcessCombo_EndElement();
    virtual void Enemy_ProcessCombo_StartSection(long);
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
    virtual void Enemy_ProcessArmourProtectFailed(long);
    virtual void Enemy_ProcessArmourProtectSucceeded();
    virtual long Enemy_CanArmourPartBeDestroyed(long);
    virtual long Enemy_ShouldCounterAfterProtect();
    virtual long Enemy_ProcessProtectOnTakeDamage(long);
    virtual float Enemy_GetImpactEffectDuration();
    virtual long Enemy_CanBeProjectedToStanceLying();
    virtual long Enemy_CanBeProjectedToStanceKneeling();
    virtual long Enemy_CanBeProjectedToStanceStanding();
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
    long Enemy_IsMyTargetSeeMeVeryFront();
    long Enemy_IsAttackDistanceOK();
    long Enemy_IsMyTargetIsSlashing();
    long Enemy_IsInDangerMode();
    long Enemy_IsCurrentActionFinished();
    long Enemy_ShouldKick();
    static void Enemy_BehaviourAttack_StaticInit();
    void Enemy_Sfx_HitArmour();
    void Enemy_DestroyArmourId(long l);
    long Enemy_IsLifted();
    long Enemy_ProcessArmourProtectOnTakeDamage();
    long Enemy_ShouldSlash();
    void Enemy_SetLastEnemyAlive();
    long Enemy_BehaviourAttack_Init(SCR*);
    long Enemy_IsLastDamageInSpecialPowerOrHiddenMove();
    long Enemy_ShouldImpactMixOnlyDuringLift();
    void Enemy_FakeDamageReactionOnEarthquake();
    void Enemy_ForceLockTarget();
    void Enemy_ProcessDodgeShockwave();
    void Enemy_ProcessProtectSucceed();
};

// Enemy_ShouldSlash__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldSlash() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0x2eb0) != 0) {
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_IsNewAttackLaunchingMustBeAvoided() == 1) {
            if (Enemy_IsMyTargetSeeMeFront() == 0) {
                return 0;
            }
        }
        object me;
        me.m_handle = SCR_ObjMe_C();
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_AllowEnemyToSlash(me) == 0) {
            return 0;
        }
        if (TIME_Get_C() - FLD(float, FLD(void*, this, 0x7c), 0x2edc) < 1.0f) {
            return 0;
        }
        if (Enemy_IsAttackDistanceOK() != 0) {
            if (TIME_Get_C() - FLD(float, FLD(void*, this, 0x7c), 0x2ed4) > FLD(float, FLD(void*, this, 0x78), 0x914)) {
                if (Enemy_IsMyTargetSeeMeFront() != 0) {
                    return 1;
                }
            }
        }
        return Enemy_IsAttacking();
    }
    if (TIME_Get_C() - FLD(float, FLD(void*, this, 0x7c), 0x2ed4) < FLD(float, FLD(void*, this, 0x78), 0x914)) {
        return 0;
    }
    return 1;
}

// Enemy_ShouldMakePauseBeforeSlash__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldMakePauseBeforeSlash() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsMyTargetSeeMeVeryFront() == 0) {
        return 1;
    }
    return 0;
}

// Enemy_InitPauseBeforeSlash__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_InitPauseBeforeSlash() {
    SCR2CPP_Context ctx(m_scr);
    object me;
    me.m_handle = SCR_ObjMe_C();
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_SetMostDangerousEnemy(me);
    FLD(float, FLD(void*, this, 0x78), 0x930) = TIME_Get_C();
}

// Enemy_ShouldContinuePauseBeforeSlash__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldContinuePauseBeforeSlash() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsMyTargetSeeMeFront() == 1) {
        return 0;
    }
    if (2.0f + FLD(float, FLD(void*, this, 0x78), 0x930) < TIME_Get_C()) {
        return 0;
    }
    if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_IsNewAttackLaunchingMustBeAvoided() == 1) {
        return 0;
    }
    return 1;
}

// Enemy_ShouldWaitForSpammingReason__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldWaitForSpammingReason() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsMyTargetIsSlashing() != 0) {
        if (FLD(float, FLD(void*, this, 0x78), 0x5c0) < FLD(float, FLD(void*, this, 0x7c), 0x2dfc)) {
            if (FLD(float, FLD(void*, this, 0x78), 0x5c0) > FLD(float, FLD(void*, this, 0x7c), 0x2df8)) {
                return 1;
            }
        }
    }
    return 0;
}

// Enemy_ShouldMoveBackBeforeNextSlash__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldMoveBackBeforeNextSlash() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0x2d80) == 1) {
        if (FLD(float, FLD(void*, this, 0x78), 0x5c0) < 7.0f) {
            return 1;
        }
    }
    return 0;
}

// Enemy_ShouldWaitBeforeNextSlash__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldWaitBeforeNextSlash() {
    SCR2CPP_Context ctx(m_scr);
    float d = FLD(float, FLD(void*, this, 0x78), 0x1790) - FLD(float, FLD(void*, this, 0x7c), 0x60);
    if (d > 0.0f) {
        if (d < 1.0f) {
            return 1;
        }
    }
    d = FLD(float, FLD(void*, this, 0x78), 0x1794) - FLD(float, FLD(void*, this, 0x7c), 0x60);
    if (d > 0.0f) {
        if (d < 1.0f) {
            return 1;
        }
    }
    return 0;
}

// Enemy_ShouldTauntBeforeNextSlash__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldTauntBeforeNextSlash() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(float, FLD(void*, this, 0x78), 0x5c0) < 4.0f) {
        return 0;
    }
    if (Enemy_IsInDangerMode() == 0) {
        float d = FLD(float, FLD(void*, this, 0x78), 0x1790) - FLD(float, FLD(void*, this, 0x7c), 0x60);
        if (d > 0.0f) {
            if (d < 1.0f) {
                if (MTH_FloatRand_C(0.0f, 100.0f) < 40.0f) {
                    return 1;
                }
            }
        }
        d = FLD(float, FLD(void*, this, 0x78), 0x1794) - FLD(float, FLD(void*, this, 0x7c), 0x60);
        if (d > 0.0f) {
            if (d < 1.0f) {
                if (MTH_FloatRand_C(0.0f, 100.0f) < 40.0f) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Enemy_ShouldContinueToMove__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldContinueToMove() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsCurrentActionFinished() != 0) {
        return 0;
    }
    if (FLD(long, FLD(void*, this, 0x78), 0x16b4) != 0) {
        return 0;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0x2df4) != 0) {
        if (Enemy_ShouldWaitForSpammingReason() != 0) {
            return 0;
        }
    }
    if (Enemy_ShouldMoveInAttack() == 0) {
        return 0;
    }
    if (Enemy_ShouldReload() != 0) {
        return 0;
    }
    if (Enemy_ShouldKick() != 0) {
        return 0;
    }
    return 1;
}

inline vector SightOfObj(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
// Enemy_UpdateMoveDuringSlash__14RS2_Enemy_libsFf
void RS2_Enemy_libs::Enemy_UpdateMoveDuringSlash(float f) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x93c) == 0) {
        FLD(vector, FLD(void*, this, 0x78), 0x1f44) = SightOfObj(m_obj) * f;
    }
}

// Enemy_UpdateMoveDuringBuildUp__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateMoveDuringBuildUp() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_UpdateMoveDuringSlash(FLD(float, FLD(void*, this, 0x7c), 0x2f1c) * FLD(float, FLD(void*, this, 0x78), 0x1f3c));
}

// Enemy_UpdateMoveDuringAttack__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateMoveDuringAttack() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_UpdateMoveDuringSlash(FLD(float, FLD(void*, this, 0x7c), 0x2f80));
}

// Enemy_UpdateMoveDuringStrongGuardBreaker__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateMoveDuringStrongGuardBreaker() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x93c) == 0) {
        if (FLD(float, FLD(void*, this, 0x78), 0x5c0) > 4.0f && ACT_CurGet_C(FLD(ACT*, FLD(void*, this, 0x78), 0x18)) == FLD(long, FLD(void*, this, 0x7c), 0x2ef4) + 1) {
            Enemy_PlayAnimStrongRun();
        } else if (FLD(float, FLD(void*, this, 0x78), 0x5c0) <= 3.0f && ACT_CurGet_C(FLD(ACT*, FLD(void*, this, 0x78), 0x18)) == FLD(long, FLD(void*, this, 0x7c), 0x2ef4) + 5) {
            FLD(long, FLD(void*, this, 0x78), 0x968) = 1;
        } else if (FLD(float, FLD(void*, this, 0x78), 0x5c0) > 2.0f && ACT_CurGet_C(FLD(ACT*, FLD(void*, this, 0x78), 0x18)) == FLD(long, FLD(void*, this, 0x7c), 0x2f04)) {
            Enemy_UpdateMoveDuringSlash(FLD(float, FLD(void*, this, 0x7c), 0x2f1c) * FLD(float, FLD(void*, this, 0x78), 0x1f3c));
        } else if (FLD(float, FLD(void*, this, 0x78), 0x5c0) > 2.0f && ACT_CurGet_C(FLD(ACT*, FLD(void*, this, 0x78), 0x18)) == FLD(long, FLD(void*, this, 0x7c), 0x2f28)) {
            Enemy_UpdateMoveDuringSlash(FLD(float, FLD(void*, this, 0x7c), 0x2f80));
        }
    }
}

// Enemy_SetLastEnemyAlive__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_SetLastEnemyAlive() {
    SCR2CPP_Context ctx(m_scr);
    DBG_TraceObj_C(m_scr, 0, SCR_ObjMe_C());
    DBG_TraceString_C(m_scr, 0, " is the last enemy alive");
    DBG_TraceEOL_C(m_scr, 0);
}

// Enemy_ProcessComboChange__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ProcessComboChange() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

struct S_ComboElement {
    long f00; float f04; long f08; float f0c; long f10; float f14; long f18; long f1c; float f20; long f24; float f28; float f2c;
    float f30; long f34; float f38; long f3c; long f40; long f44; long f48; long f4c; long f50; long f54; long f58; long f5c;
    float f60; float f64; float f68; long f6c; long f70; float f74; long f78; long f7c; long f80; float f84; long f88; float f8c;
    long f90; long f94; long f98; float f9c; long fa0; float fa4; long fa8; float fac; long fb0; float fb4; long fb8; long fbc;
    float fc0; long fc4; long fc8; float fcc; float fd0; float fd4; long fd8;
};

struct EnemyFields39 { char pad[0x78]; char* vars; char* iv; };
#define EV39 ((EnemyFields39*)this)
// Enemy_ProcessCombo_StartElement__14RS2_Enemy_libsFl
// NONMATCHING: 97.9% scheduling of the hoisted 1.0f constant load inside the element copy
long RS2_Enemy_libs::Enemy_ProcessCombo_StartElement(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (idx == -1) {
        FLD(long, EV39->vars, 0x880) = *(long*)(EV39->iv + 0x5834 + FLD(long, EV39->vars, 0x870) * 0x210 + FLD(long, EV39->vars, 0x878) * 0x2c);
    } else {
        FLD(long, FLD(void*, this, 0x78), 0x880) = idx;
    }
    {
        S_ComboElement* e = (S_ComboElement*)(EV39->iv + 0x2fd0 + FLD(long, EV39->vars, 0x880) * 0xdc);
        S_ComboElement* d = (S_ComboElement*)((char*)EV39->iv + 0x2ef4);
        d->f00 = e->f00;
        d->f04 = e->f04;
        d->f08 = e->f08;
        d->f0c = e->f0c;
        d->f10 = e->f10;
        d->f14 = e->f14;
        d->f18 = e->f18;
        d->f1c = e->f1c;
        d->f20 = e->f20;
        d->f24 = e->f24;
        d->f28 = e->f28;
        d->f2c = e->f2c;
        d->f30 = e->f30;
        d->f34 = e->f34;
        d->f38 = e->f38;
        d->f3c = e->f3c;
        d->f40 = e->f40;
        d->f44 = e->f44;
        d->f48 = e->f48;
        d->f4c = e->f4c;
        d->f50 = e->f50;
        d->f54 = e->f54;
        d->f58 = e->f58;
        d->f5c = e->f5c;
        d->f60 = e->f60;
        d->f64 = e->f64;
        d->f68 = e->f68;
        d->f6c = e->f6c;
        d->f70 = e->f70;
        d->f74 = e->f74;
        d->f78 = e->f78;
        d->f7c = e->f7c;
        d->f80 = e->f80;
        d->f84 = e->f84;
        d->f88 = e->f88;
        d->f8c = e->f8c;
        d->f90 = e->f90;
        d->f94 = e->f94;
        d->f98 = e->f98;
        d->f9c = e->f9c;
        d->fa0 = e->fa0;
        d->fa4 = e->fa4;
        d->fa8 = e->fa8;
        d->fac = e->fac;
        d->fb0 = e->fb0;
        d->fb4 = e->fb4;
        d->fb8 = e->fb8;
        d->fbc = e->fbc;
        d->fc0 = e->fc0;
        d->fc4 = e->fc4;
        d->fc8 = e->fc8;
        d->fcc = e->fcc;
        d->fd0 = e->fd0;
        d->fd4 = e->fd4;
        d->fd8 = e->fd8;
    }
    FLD(long, EV39->iv, 0x2e1c) = *(long*)(EV39->iv + 0x5858 + FLD(long, EV39->vars, 0x870) * 0x210 + FLD(long, EV39->vars, 0x878) * 0x2c);
    FLD(float, EV39->vars, 0x8ec) = ((S_ComboElement*)((char*)EV39->iv + FLD(long, EV39->vars, 0x880) * 0xdc + 0x2fd0))->f60;
    FLD(float, EV39->vars, 0x8f4) = FLD(float, EV39->vars, 0x8ec) - 1.0f;
    FLD(float, EV39->vars, 0x8fc) = FLD(float, EV39->vars, 0x8ec);
    if (MTH_FloatNullEpsilon_C(((S_ComboElement*)((char*)EV39->iv + FLD(long, EV39->vars, 0x880) * 0xdc + 0x2fd0))->f64)) {
        S_ComboElement* e = (S_ComboElement*)((char*)EV39->iv + FLD(long, EV39->vars, 0x880) * 0xdc + 0x2fd0);
        e->f64 = 1.0f + e->f60;
    }
    return 1;
}
// Enemy_ProcessCombo_EndElement__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ProcessCombo_EndElement() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x890) != 0) {
        return 3;
    }
    return 1;
}

// Enemy_ProcessCombo_StartSection__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_ProcessCombo_StartSection(long l) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x78), 0x888) = 1;
}

// Enemy_BehaviourAttack_StaticInit__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_BehaviourAttack_StaticInit() {
    unsigned long* p = (unsigned long*)&lbl_1_bss_1E0;
    p[2] = 0x10000136;
    p[1] = LOA_pt_KeySearchRealAddress(0x0b303712, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x0b304ece, 0);
}

// Enemy_BehaviourAttack_Init__14RS2_Enemy_libsFP3SCR
long RS2_Enemy_libs::Enemy_BehaviourAttack_Init(SCR* scr) {
    return 0;
}

// Enemy_CanIgnoreSuperBlock__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanIgnoreSuperBlock() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_IsLastImpactCloseShootGun__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsLastImpactCloseShootGun() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0xa4) == 6) {
        if (OBJ_SqrDist_C(m_obj, (OBJ*)lbl_1_bss_1F8) <= FLD(float, FLD(void*, this, 0x78), 0x1f38) * FLD(float, FLD(void*, this, 0x78), 0x1f38)) {
            return 1;
        }
    }
    return 0;
}

// Enemy_IsLastDamageInSpecialPowerOrHiddenMove__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsLastDamageInSpecialPowerOrHiddenMove() {
    SCR2CPP_Context ctx(m_scr);
    long a;
    void* c = FLD(void*, this, 0x7c);
    a = FLD(long, c, 0xa0);
    if ((unsigned long)(a - 10) <= 1 || a == 5 || a == 13) {
        return 1;
    }
    if (FLD(long, c, 0xc0) == -1) goto R0;
    return 1;
R0:
    return 0;
}

// Enemy_IsLastDamageInForceImpactReactionWhileTurning__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsLastDamageInForceImpactReactionWhileTurning() {
    SCR2CPP_Context ctx(m_scr);
    long a = FLD(long, FLD(void*, this, 0x7c), 0xa0);
    if ((unsigned long)(a - 10) <= 1) goto IN;
    if (a != 5) goto OUT;
IN:
    if (FLD(long, FLD(void*, this, 0x7c), 0xb0) <= 2) goto Z;
    return 1;
OUT:
    return 0;
Z:
    return 0;
}

// Enemy_IsLastDamageInForceImpactReaction__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsLastDamageInForceImpactReaction() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x88c) > 0 && FLD(long, FLD(void*, this, 0x7c), 0x2f40) != 0 && FLD(long, FLD(void*, this, 0x7c), 0xa0) != 1) {
        if (FLD(long, FLD(void*, this, 0x7c), 0xb0) > 2 || Enemy_IsLastImpactCloseShootGun() != 0 || FLD(long, FLD(void*, this, 0x78), 0x29c) == 1) {
            return 1;
        }
    }
    if (Enemy_IsLastDamageInSpecialPowerOrHiddenMove() != 0) {
        if (FLD(long, FLD(void*, this, 0x7c), 0xb0) > 2) {
            return 1;
        }
    } else if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 8) {
        if (Enemy_CanIgnoreSuperBlock() == 0) {
            return 1;
        }
    }
    return 0;
}

// Enemy_ShouldImpactMixOnlyDuringLift__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldImpactMixOnlyDuringLift() {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x78), 0x1a58) += 1;
    if (FLD(long, FLD(void*, this, 0x7c), 0x2ec8) == 0) {
        return 1;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0xb0) == 2) {
        if (Enemy_IsLastImpactCloseShootGun() == 0) {
            return 1;
        }
    }
    if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e6c)))->PawnPlr_IsInDashLiftState() == 0) {
        FLD(long, FLD(void*, this, 0x78), 0x1a58) = 4;
        return 1;
    }
    return 0;
}

// Enemy_ShouldImpactMixAnimOnly__14RS2_Enemy_libsFv
#define SV(T, off) FLD(T, FLD(void*, this, 0x78), off)
#define SI(T, off) FLD(T, FLD(void*, this, 0x7c), off)
long RS2_Enemy_libs::Enemy_ShouldImpactMixAnimOnly() {
    SCR2CPP_Context ctx(m_scr);
    if (SI(long, 0xa0) == 8) {
        if (Enemy_CanIgnoreSuperBlock()) return 1;
        return 0;
    }
    if (SI(long, 0x108) == 8) return 0;
    if (SV(long, 0x20) == 0x11) return Enemy_ShouldImpactMixOnlyDuringLift();
    if (SV(long, 0x20) == 0x12) return 1;
    if (SV(long, 0x628) != -1 && SV(long, 0x578) == 0) return 0;
    if (SV(long, 0x29c) == 2 && Enemy_IsLastDamageInSpecialPowerOrHiddenMove() == 0) {
        if (SI(long, 0xa0) == 2 && SI(long, 0xb0) < 4 && Enemy_IsAnimStanceJumping() == 0 && Enemy_IsLastImpactCloseShootGun() == 0) return 1;
        if (SI(long, 0xa0) == 1 && SV(long, 0x88c) > 0 && SI(long, 0x2f40) > 0 && Enemy_IsAnimStanceJumping() == 0) return 1;
        if (SV(long, 0x578) != 0 && Enemy_IsLastImpactCloseShootGun() == 0 && SI(long, 0xa4) != 9) return 1;
    }
    if (SI(long, 0xa4) == 10 && SV(long, 0x20) == 0xf) return 1;
    long t = SV(long, 0x1f20);
    if (t == 3 || t == 4) {
        if (SI(float, 0xb148) == -1.0f) SI(float, 0xb148) = 0.5f;
        return 1;
    }
    if (t == 2 && SI(long, 0xa0) == 2 && SV(long, 0x29c) == 4) return 1;
    if (Enemy_IsAnimStanceLyingDown()) return 1;
    if (SI(long, 0xa0) == 0xb && (SV(long, 0x1f20) == 2 || SV(long, 0x1f20) == 3 || SV(long, 0x1f20) == 4 || SV(long, 0x1f20) == 5)) return 1;
    return 0;
}
#undef SV
#undef SI

// Enemy_ShouldBeLifted__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldBeLifted() {
    SCR2CPP_Context ctx(m_scr);
    long s;
    if (FLD(long, FLD(void*, this, 0x7c), 0x2d98) == 0) goto FAIL;
    s = FLD(long, FLD(void*, this, 0x78), 0x1f20);
    if (s == 3) goto FAIL;
    if (s == 4) goto FAIL;
    if (Enemy_IsLifted() != 0) goto FAIL;
    if (FLD(long, FLD(void*, this, 0x78), 0x618) <= 0) goto B;
    if (FLD(long, FLD(void*, this, 0x7c), 0x2dec) != 0) goto B;
FAIL:
    return 0;
B:
    if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 5 && FLD(long, FLD(void*, this, 0x78), 0x59c) != 0) {
        return 1;
    }
    return 0;
}

// Enemy_NotifyDodge__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_NotifyDodge(long l) {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_ProcessArmourProtectFailed__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_ProcessArmourProtectFailed(long l) {
    SCR2CPP_Context ctx(m_scr);
    Enemy_DestroyArmourId(l);
    if (FLD(long, FLD(void*, this, 0x78), 0x1c) == 8) {
        if (l == 2) {
            Enemy_DestroyArmourId(3);
        }
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0xc0) == -1) {
        FLD(long, FLD(void*, this, 0x7c), 0xb0) = 2;
    }
    FLD(float, FLD(void*, this, 0x7c), 0xd0) = 0.0f;
    if (FLD(long, FLD(void*, this, 0x7c), 0x108) != 8) {
        FLD(long, FLD(void*, this, 0x7c), 0x108) = 1;
    }
    FLD(long, FLD(void*, this, 0x78), 0x978) = 1;
}

class RS2_ArmourHit_VT_P0039 : public virtual SCR2CPP_Root {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void ArmourHit_Notify(object o);
};

// Enemy_ProcessArmourProtectSucceeded__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessArmourProtectSucceeded() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_Sfx_HitArmour();
    FLD(long, FLD(void*, this, 0x7c), 0x108) = 4;
    long s = FLD(long, FLD(void*, this, 0x7c), 0xa0);
    if (s == 1 || s == 5) {
        ((RS2_ArmourHit_VT_P0039*)SCR_go_GetNativeObject((SCR*)FLD(void*, FLD(void*, this, 0x78), 0x59c)))->ArmourHit_Notify(ObjMe());
    }
}

// Enemy_CanArmourPartBeDestroyed__14RS2_Enemy_libsFl
long RS2_Enemy_libs::Enemy_CanArmourPartBeDestroyed(long l) {
    SCR2CPP_Context ctx(m_scr);
    if (l == 0 || (l < 3 && FLD(long, FLD(void*, this, 0x7c), 0xa4) == 6) || (l < 3 && FLD(long, FLD(void*, this, 0x7c), 0xc0) == 6) || (l < 5 && FLD(long, FLD(void*, this, 0x7c), 0xc0) == 3)) {
        return 1;
    }
    return 0;
}

// Enemy_FakeDamageReactionOnEarthquake__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_FakeDamageReactionOnEarthquake() {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x7c), 0xa0) = 1;
    if (FLD(long, FLD(void*, this, 0x7c), 0xb0) < 4) {
        FLD(long, FLD(void*, this, 0x7c), 0xac) = 8;
    } else {
        FLD(long, FLD(void*, this, 0x7c), 0xac) = 4;
    }
}

// Enemy_ProcessArmourProtectOnTakeDamage__14RS2_Enemy_libsFv
#define AV(T, off) FLD(T, FLD(void*, this, 0x78), off)
#define AI(T, off) FLD(T, FLD(void*, this, 0x7c), off)
long RS2_Enemy_libs::Enemy_ProcessArmourProtectOnTakeDamage() {
    SCR2CPP_Context ctx(m_scr);
    if (AV(long, 0x618) == 0) return 0;
    long nDestroyed = 0;
    long mask = 0;
    switch (AI(long, 0xa0)) {
    case 1: case 2: case 4: case 5: case 13: case 16:
        if ((AV(long, 0x61c) & AV(long, 0x29c)) != 0) {
            if (AI(long, 0xb0) < 4) {
                Enemy_ProcessArmourProtectSucceeded();
                if (Enemy_IsLastImpactCloseShootGun()) {
                    AI(float, 0xd0) = 0.0f;
                    return 0;
                }
                if (AI(long, 0xa0) == 5) {
                    AI(float, 0xd0) = 0.0f;
                    AI(long, 0xa0) = 1;
                    return 0;
                }
                return 1;
            }
            for (long i = 0; i < AV(long, 0x614); i++) {
                if (*(long*)((char*)FLD(void*, this, 0x78) + i * 0x2c + 0x734) != 0) {
                    if (Enemy_CanArmourPartBeDestroyed(nDestroyed)) {
                        Enemy_ProcessArmourProtectFailed(i);
                        nDestroyed++;
                    } else {
                        mask |= *(long*)((char*)FLD(void*, this, 0x78) + i * 0x2c + 0x70c);
                    }
                }
            }
            AV(long, 0x61c) = mask;
            return 0;
        }
        return 0;
    case 10:
        if (AI(long, 0xb0) >= 4) {
            for (long i = 0; i < AV(long, 0x614); i++) {
                if (*(long*)((char*)FLD(void*, this, 0x78) + i * 0x2c + 0x734) != 0) {
                    if (nDestroyed == 0) {
                        Enemy_ProcessArmourProtectFailed(i);
                        nDestroyed++;
                    } else {
                        mask |= *(long*)((char*)FLD(void*, this, 0x78) + i * 0x2c + 0x70c);
                    }
                }
            }
            AV(long, 0x61c) = mask;
            return 0;
        }
        AI(float, 0xd0) = 0.0f;
        AI(long, 0xa0) = 1;
        AI(long, 0xb0) = 4;
        AI(long, 0xac) = 8;
        return 0;
    case 8:
        AI(float, 0xd0) = 0.0f;
        return 0;
    case 11:
        AI(float, 0xd0) = 0.0f;
        Enemy_FakeDamageReactionOnEarthquake();
        return 0;
    default:
        Enemy_ProcessArmourProtectSucceeded();
        return 1;
    }
}
#undef AV
#undef AI

// Enemy_ShouldCounterAfterProtect__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldCounterAfterProtect() {
    SCR2CPP_Context ctx(m_scr);
    void* c = FLD(void*, this, 0x7c);
    long r;
    if (FLD(long, c, 0xa0) == 1) {
        if (FLD(long, c, 0x2e2c) > FLD(long, c, 0x2e34)) {
            r = 0;
        } else if (FLD(long, c, 0x2e3c) >= 0 && FLD(long, c, 0x2e54) < FLD(long, c, 0x2e3c)) {
            r = 0;
        } else if (FLD(long, c, 0xb0) >= 4) {
            r = 0;
        } else {
            r = 1;
        }
    } else {
        r = 0;
    }
    return r;
}

// Enemy_GetImpactEffectDuration__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetImpactEffectDuration() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x618) > 0) {
        return 0.0f;
    }
    float f = FLD(float, (char*)FLD(void*, this, 0x78) + FLD(long, FLD(void*, this, 0x78), 0x1f20) * 4, 0x1f24);
    if (FLD(long, FLD(void*, this, 0x7c), 0xc0) == -1) {
        f += f * FLD(float, FLD(void*, this, 0x7c), 0xc8);
    } else {
        f += f * FLD(float, FLD(void*, this, 0x7c), 0x2d4c);
    }
    return f;
}
// Enemy_CanBeProjectedToStanceLying__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanBeProjectedToStanceLying() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0x2d78) != 0) {
        if (FLD(long, FLD(void*, this, 0x78), 0x618) == 0) {
            if (Enemy_IsStateAllowProject() != 0) {
                return 1;
            }
        }
    }
    return 0;
}

// Enemy_CanBeProjectedToStanceKneeling__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanBeProjectedToStanceKneeling() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0x2d78) != 0) {
        if (Enemy_IsStateAllowProject() != 0) {
            return 1;
        }
    }
    return 0;
}

// Enemy_CanBeProjectedToStanceStanding__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanBeProjectedToStanceStanding() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0x2d78) != 0) {
        if (Enemy_IsStateAllowProject() != 0) {
            return 1;
        }
    }
    return 0;
}

// Enemy_ForceLockTarget__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ForceLockTarget() {
    SCR2CPP_Context ctx(m_scr);
    void* ma = (void*)SCR_MainActorGet_C(0);
    if (ma != 0) {
        long r = OBJ_GetModifier(FLD(SCR*, FLD(void*, this, 0), 0), ObjFromPtr(FLD(void*, FLD(void*, this, 0), 4)), ObjFromPtr(ma), lbl_1_bss_1E8);
        if (r != 0) {
            RS2_Pawn_Player_libs* pl = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)r);
            void* ctl = pl->PawnPlr_GetController();
            if (ctl != 0) {
                object me;
                me.m_handle = SCR_ObjMe_C();
                ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)ctl))->PC_TriggerLock_Forced(me);
            }
            long s = FLD(long, FLD(void*, this, 0x7c), 0x2f48);
            if (s == 2 || s == 3 || (unsigned long)(s - 5) <= 1) {
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)r))->PawnPlr_NotifyReceivingLiftAttack(1);
            } else {
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)r))->PawnPlr_NotifyReceivingLiftAttack(0);
            }
        }
    }
}

inline vector PosOfShock(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
// Enemy_ProcessDodgeShockwave__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessDodgeShockwave() {
    SCR2CPP_Context ctx(m_scr);
    vector sight = ((RS2_PlrPower_Shockwave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_210, 0, 0)))->PlrPower_Shockwave_GetSight();
    vector n;
    vector cross;
    vector d = PosOfShock(m_obj) - PosOfShock((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x598));
    MTH_VecNormalize_C(&d, &n);
    if (MTH_VecDotProduct_C(&sight, &n) > 0.92f) {
        MTH_VecCrossProduct_C(&sight, &n, &cross);
        if (MTH_FloatNullEpsilon_C(cross.z) != 0) {
            FLD(long, FLD(void*, this, 0x78), 0x48c) = 4 + (FLD(long, FLD(void*, this, 0x78), 0x48c) == 4);
        } else if (cross.z > 0.0f) {
            FLD(long, FLD(void*, this, 0x78), 0x48c) = 5;
        } else {
            FLD(long, FLD(void*, this, 0x78), 0x48c) = 4;
        }
        Enemy_GotoState_DodgeBullet();
    }
}

// Enemy_NotifyInVolumeHole__14RS2_Enemy_libsF6object
void RS2_Enemy_libs::Enemy_NotifyInVolumeHole(object o) {
    SCR2CPP_Context ctx(m_scr);
    unsigned long t = SCR_TrackGet_C(2);
    if (t == lbl_1_bss_208) {
        return;
    }
    Enemy_GotoState_Falling();
}

// Enemy_Kill__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_Kill(long l) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_1FC, 0, 0)))->RS2_AutoTracking_Notify_EnemyKilled(FLD(long, FLD(void*, this, 0x7c), 0xa0));
    if (FLD(long, FLD(void*, this, 0x78), 0) == 0) {
        return;
    }
    FLD(float, FLD(void*, this, 0x78), 0x8) = 0.0f;
    FLD(long, FLD(void*, this, 0x78), 0x17cc) = l;
    object me;
    me.m_handle = SCR_ObjMe_C();
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_RemoveFromAttackPosition(me);
    long s = FLD(long, FLD(void*, this, 0x78), 0x20);
    if (s != 2 && s != 0x13 && s != 0x27) {
        if (FLD(long, FLD(void*, this, 0x78), 0x578) != 0) {
            Enemy_Sfx_SetBuffState(0, 0.0f);
        }
        if (FLD(long, FLD(void*, this, 0x78), 0x570) != 0) {
            Enemy_Sfx_BuffedStop();
        }
        FLD(long, FLD(void*, this, 0x78), 0x1f20) = 0;
        FLD(float, FLD(void*, this, 0x78), 0x1f1c) = 0.0f;
        FLD(float, FLD(void*, this, 0x78), 0x1f4) = TIME_Get_C();
        FLD(float, FLD(void*, this, 0x78), 0x558) = FLD(float, FLD(void*, this, 0x78), 0x1f4);
        if (FLD(long, FLD(void*, this, 0x7c), 0x2ec4) != 0) {
            FLD(long, FLD(void*, this, 0x7c), 0x2ec4) = 0;
            FLD(long, FLD(void*, this, 0x78), 0x200) = 1;
            Enemy_GotoState_DeathFall();
            return;
        } else {
            s = FLD(long, FLD(void*, this, 0x78), 0x20);
            if ((unsigned long)(s - 0x11) <= 1) {
                Enemy_GotoState_DeathLift();
                return;
            } else {
                Enemy_GotoState_Death();
            }
        }
    }
}

// Enemy_IsParryMeleeSucceed__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsParryMeleeSucceed() {
    SCR2CPP_Context ctx(m_scr);
    long s = FLD(long, FLD(void*, this, 0x7c), 0x100);
    if ((unsigned long)(s - 3) <= 3) {
        return 0;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0xb0) < 4) {
        if ((FLD(long, FLD(void*, this, 0x7c), 0x2e28) & FLD(long, FLD(void*, this, 0x7c), 0xac)) != 0) {
            if ((FLD(long, FLD(void*, this, 0x78), 0x61c) & FLD(long, FLD(void*, this, 0x78), 0x29c)) == 0) {
                goto parry_yes;
            }
            FLD(long, FLD(void*, this, 0x7c), 0x2e54) += 1;
            FLD(float, FLD(void*, this, 0x7c), 0x2edc) = TIME_Get_C();
            if (FLD(long, FLD(void*, this, 0x7c), 0x2e54) < FLD(long, FLD(void*, this, 0x7c), 0x2e3c)) {
                goto parry_no;
            }
            if (FLD(long, FLD(void*, this, 0x7c), 0x2e2c) <= FLD(long, FLD(void*, this, 0x7c), 0x2e38)) {
                goto parry_yes;
            }
        parry_no:
            return 0;
        parry_yes:
            return 1;
        }
        return 0;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 5) {
        return 0;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0x2e2c) < FLD(long, FLD(void*, this, 0x7c), 0x2e38) && FLD(long, FLD(void*, this, 0x7c), 0xbc) != 2) {
        if ((FLD(long, FLD(void*, this, 0x7c), 0x2e28) & FLD(long, FLD(void*, this, 0x7c), 0xac)) != 0) {
            return 1;
        }
        if (FLD(long, FLD(void*, this, 0x7c), 0x2e2c) > 0) {
            return 1;
        }
        return 0;
    }
    FLD(long, FLD(void*, this, 0x7c), 0x108) = 8;
    FLD(float, FLD(void*, this, 0x7c), 0x2e5c) = 0.0f;
    return 0;
}

// Enemy_IsReflexParryMeleeSucceed__14RS2_Enemy_libsFlfffl
long RS2_Enemy_libs::Enemy_IsReflexParryMeleeSucceed(long a, float f1, float f2, float f3, long e) {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsStateAllowReflexParry() == 0) {
        return 0;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0x2ef0) > 0) {
        return 1;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0x2e7c) >= a) {
        FLD(float, FLD(void*, this, 0x7c), 0x2e5c) = FLD(float, FLD(void*, this, 0x7c), 0x2e5c) + f1;
        if (FLD(long, FLD(void*, this, 0x7c), 0xb0) > 2) {
            FLD(float, FLD(void*, this, 0x7c), 0x2e5c) = FLD(float, FLD(void*, this, 0x7c), 0x2e5c) + f2;
        }
        if (Enemy_IsInDangerMode() != 0) {
            FLD(float, FLD(void*, this, 0x7c), 0x2e5c) = FLD(float, FLD(void*, this, 0x7c), 0x2e5c) + f3;
        }
        if (FLD(float, FLD(void*, this, 0x7c), 0x2e5c) > MTH_FloatRand_C(0.0f, 1.0f)) {
            if (FLD(long, FLD(void*, this, 0x7c), 0xbc) != 2) {
                if (e != 0) {
                    FLD(long, FLD(void*, this, 0x7c), 0x2e54) = FLD(long, FLD(void*, this, 0x7c), 0x2e3c);
                }
                FLD(long, FLD(void*, this, 0x7c), 0x2e2c) = 0;
                return 1;
            }
        }
    }
    return 0;
}

// Enemy_IsParryGunSucceed__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsParryGunSucceed() {
    SCR2CPP_Context ctx(m_scr);
    void* c = FLD(void*, this, 0x7c);
    long rnd = MTH_IntRand_C(0, 3);
    long lim = FLD(long, c, 0x2e70) + rnd;
    if (FLD(long, c, 0x104) >= 3 && FLD(long, c, 0x104) <= 6) {
        return 0;
    }
    if (FLD(long, c, 0xb0) < 4 && (FLD(long, FLD(void*, this, 0x78), 0x61c) & FLD(long, FLD(void*, this, 0x78), 0x29c)) != 0) {
        return 0;
    }
    if (FLD(long, c, 0xb0) > 2) {
        if (Enemy_IsLastImpactCloseShootGun() == 0) {
            FLD(long, FLD(void*, this, 0x7c), 0x108) = 8;
            FLD(float, FLD(void*, this, 0x7c), 0x2e5c) = 0.0f;
        }
        return 0;
    }
    if (Enemy_IsLastImpactCloseShootGun() != 0) {
        FLD(long, FLD(void*, this, 0x7c), 0x108) = 8;
        FLD(float, FLD(void*, this, 0x7c), 0x2e5c) = 0.0f;
        return 0;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0x2e2c) < FLD(long, FLD(void*, this, 0x7c), 0x2e38) && FLD(long, FLD(void*, this, 0x7c), 0xbc) != 2 && FLD(long, FLD(void*, this, 0x7c), 0x2e68) < lim) {
        return 1;
    }
    FLD(long, FLD(void*, this, 0x7c), 0x108) = 8;
    FLD(float, FLD(void*, this, 0x7c), 0x2e5c) = 0.0f;
    return 0;
}

// Enemy_IsParryDirInTheGoodDirectionOfImpact__14RS2_Enemy_libsFll
long RS2_Enemy_libs::Enemy_IsParryDirInTheGoodDirectionOfImpact(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long r = 1;
    switch (a) {
    case 1:
        r = 1;
        break;
    case 0:
        r = 0;
        break;
    case 3:
        if (b != 2) {
            r = 0;
        }
        break;
    case 2:
        if (b != 1) {
            r = 0;
        }
        break;
    case 4:
        if (b != 8 && b != 4) {
            r = 0;
        }
        break;
    case 5:
        if (b != 1 && b != 8 && b != 4) {
            r = 0;
        }
        break;
    case 6:
        if (b != 1 && b != 2) {
            r = 0;
        }
        break;
    case 7:
        if (b != 2 && b != 8 && b != 4) {
            r = 0;
        }
        break;
    }
    return r;
}

class RS2_ProtectNotify_VT_P0039 : public virtual SCR2CPP_Root {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void Protect_NotifyState(long l);
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45();
    virtual void Protect_ObjCall(object o);
};

// Enemy_ProcessProtectSucceed__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessProtectSucceed() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_ShouldCounterAfterProtect() != 0) {
        FLD(long, FLD(void*, this, 0x7c), 0x108) = 0x10;
        ((RS2_ProtectNotify_VT_P0039*)SCR_go_GetNativeObject((SCR*)FLD(void*, FLD(void*, this, 0x78), 0x59c)))->Protect_NotifyState(0x10);
        FLD(long, FLD(void*, this, 0x7c), 0x2e1c) = 0;
        FLD(long, FLD(void*, this, 0x7c), 0x2e68) = 0;
        FLD(long, FLD(void*, this, 0x7c), 0x2e54) = 0;
        FLD(long, FLD(void*, this, 0x7c), 0x2e2c) = 0;
        FLD(long, FLD(void*, this, 0x7c), 0x2e30) = 0;
    } else {
        FLD(long, FLD(void*, this, 0x7c), 0x108) = 4;
        ((RS2_ProtectNotify_VT_P0039*)SCR_go_GetNativeObject((SCR*)FLD(void*, FLD(void*, this, 0x78), 0x59c)))->Protect_NotifyState(4);
        FLD(long, FLD(void*, this, 0x7c), 0x2e1c) = 1;
        long a0 = FLD(long, FLD(void*, this, 0x7c), 0xa0);
        if (a0 == 2 || a0 == 13) {
            FLD(long, FLD(void*, this, 0x7c), 0x2e68) += 1;
        } else {
            FLD(long, FLD(void*, this, 0x7c), 0x2e54) += 1;
        }
        if (FLD(long, FLD(void*, this, 0x7c), 0xb0) >= 4) {
            FLD(long, FLD(void*, this, 0x7c), 0x2e30) = FLD(long, FLD(void*, this, 0x7c), 0x2e2c);
            FLD(long, FLD(void*, this, 0x7c), 0x2e2c) += 1;
        } else {
            long x = FLD(long, FLD(void*, this, 0x7c), 0x2e2c);
            if (x > 0 && x <= FLD(long, FLD(void*, this, 0x7c), 0x2e30)) {
                FLD(long, FLD(void*, this, 0x7c), 0x2e30) = x;
                FLD(long, FLD(void*, this, 0x7c), 0x2e2c) = x - 1;
            } else {
                FLD(long, FLD(void*, this, 0x7c), 0x2e30) = x;
            }
        }
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0xb0) < 4) {
        long a0 = FLD(long, FLD(void*, this, 0x7c), 0xa0);
        if (a0 == 1 || a0 == 5) {
            ((RS2_ProtectNotify_VT_P0039*)SCR_go_GetNativeObject((SCR*)FLD(void*, FLD(void*, this, 0x78), 0x59c)))->Protect_ObjCall(ObjMe());
        }
    }
    FLD(float, FLD(void*, this, 0x7c), 0x2edc) = TIME_Get_C();
    FLD(long, FLD(void*, this, 0x7c), 0x2e7c) = 0;
    Enemy_GotoState_Protect();
}

// Enemy_ProcessProtectOnTakeDamage__14RS2_Enemy_libsFl
long RS2_Enemy_libs::Enemy_ProcessProtectOnTakeDamage(long l) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x2b90) != 0) {
        FLD(long, FLD(void*, this, 0x78), 0x2bf4) = FLD(long, FLD(void*, this, 0x78), 0x2bf4) + 1;
    }
    long flag = 0;
    long old618 = FLD(long, FLD(void*, this, 0x78), 0x618);
    if (Enemy_ProcessArmourProtectOnTakeDamage() != 0) {
        flag = 1;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0x2d68) != 0 || FLD(long, FLD(void*, this, 0x7c), 0x2d70) != 0 || FLD(long, FLD(void*, this, 0x7c), 0x2d74) != 0) {
        long a0 = FLD(long, FLD(void*, this, 0x7c), 0xa0);
        if (a0 == 1 && FLD(long, FLD(void*, this, 0x78), 0x59c) != 0 && FLD(long, FLD(void*, this, 0x7c), 0x2d68) != 0) {
            flag = 1;
        }
        if (a0 == 6 && FLD(long, FLD(void*, this, 0x78), 0x59c) != 0 && FLD(long, FLD(void*, this, 0x7c), 0x2d74) != 0) {
            flag = 1;
        }
        if ((a0 == 2 || a0 == 13) && FLD(long, FLD(void*, this, 0x78), 0x59c) != 0 && FLD(long, FLD(void*, this, 0x7c), 0x2d70) != 0) {
            flag = 1;
        }
        if (a0 == 5 && FLD(long, FLD(void*, this, 0x78), 0x59c) != 0 && FLD(long, FLD(void*, this, 0x7c), 0x2d68) != 0) {
            flag = 1;
        }
    }
    long s = FLD(long, FLD(void*, this, 0x78), 0x20);
    if ((unsigned long)(s - 0x11) <= 1) {
        goto set0;
    }
    if (s == 8) goto B8;
    if (s == 0xa) goto set0;
    if (s == 0xd) goto set0;
    if (s == 6) goto set0;
    goto CHAIN_END;
B8:
        if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 1) {
            long t = FLD(long, FLD(void*, this, 0x78), 0x424);
            if (FLD(long, FLD(void*, this, 0x7c), 0x2e7c) >= t && t > 0) {
                flag = 1;
            } else {
                flag = 0;
            }
        }
        if (FLD(long, FLD(void*, this, 0x78), 0x428) != 0) {
            if (Enemy_IsParryDirInTheGoodDirectionOfImpact(FLD(long, FLD(void*, this, 0x7c), 0x2e48), FLD(long, FLD(void*, this, 0x7c), 0xac)) != 0) {
                flag = 1;
            }
            if (FLD(long, FLD(void*, this, 0x78), 0x614) > 0 && old618 == FLD(long, FLD(void*, this, 0x78), 0x618)) {
                flag = 1;
            }
        }
    goto CHAIN_END;
set0:
    flag = 0;
CHAIN_END:;
    if (Enemy_IsSlashing() != 0) {
        if (old618 > FLD(long, FLD(void*, this, 0x78), 0x618)) {
            flag = 0;
        }
    }
    if (FLD(long, FLD(void*, this, 0x78), 0x20) == 0x13) {
        flag = 1;
    }
    if (Enemy_CanParryHiddenMove() == 0) {
        flag = 0;
    }
    if (flag == 0) {
        return 0;
    }
    Enemy_ProcessProtectSucceed();
    return 1;
}
