#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct SCR_tt_Function_;
struct S_FightEvent;
struct MDF;
struct ACT;
struct SKL;
struct GRI;
struct MTH_tt_Curve;
struct SCR_tt_Trigger_;


// ---- engine globals / helpers used by this class (declared, defined elsewhere) ----
extern unsigned long lbl_1_bss_100[3];
extern unsigned long lbl_1_bss_120;
extern unsigned long lbl_1_bss_16C;
float TIME_GetDT_C();
MDF* OBJ_MDFGet_C(OBJ*, long, long);
unsigned long SCR_TrackGet_C(long);
void MTH_VecNormalize_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
float MTH_VecNorm_C(MTH_tt_Vector3*);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3*);
float MTH_VecAngle_C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecRotate_C(MTH_tt_Vector3*, float, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecLocalToGlobal_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecBlend_C(MTH_tt_Vector3*, MTH_tt_Vector3*, float, MTH_tt_Vector3*);
float MTH_FloatSin_C(float);
float MTH_FloatMin_C(float, float);
float MTH_FloatBlend_C(float, float, float);
float MTH_FloatAbs_C(float);
float MTH_FloatRand_C(float, float);
extern unsigned long lbl_1_bss_1E0;
extern unsigned long lbl_1_bss_1E4;
float TIME_Get_C();
void OBJ_OldPosGet_C(OBJ*, MTH_tt_Vector3*);
long MTH_IntRand_C(long a, long b);
float MTH_FloatCurve_C(MTH_tt_Curve*, float);
void OBJ_BankingGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_HorizonGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_HorizonSet_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_PosSetCut_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightSet_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
long MDF_IsApply_C(MDF*);
OBJ* SKL_ObjGetByChannel_C(SKL*, long);
OBJ* SCR_go_GetNativeObject(SCR*);
long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
OBJ* SCR_go_GetNativeObject(SCR*);
OBJ* SCR_MainActorGet_C(long);
long ACT_CurGet_C(ACT*);
void ACT_MBMoveGet_C(ACT*, MTH_tt_Vector3*);
void ACT_MixOff_C(ACT*, long);
float ACT_ItemCurTimeGet_C(ACT*);
float ACT_ActionDurationGet_C(ACT*, long, long);
void ACT_CurPlaySpeedSet_C(ACT*, float);
void SCR_TrackChange_C(long, SCR_tt_Function_*);
void SCR_TrackStop_C(long);
long GRID_GetBestGrid_C(MTH_tt_Vector3*);
long GRID_CapaGet_C(MTH_tt_Vector3*);
void GRID_PosGet_C(GRI*, MTH_tt_Vector3*, MTH_tt_Vector3*);
unsigned long LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
vector operator*(const vector&, float);
vector operator/(const vector&, float);
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_NotifyLiftFinished();
    void* PawnPlr_GetController();
};

class RS2_PlayerController_libs {
public:
    long PC_GetAction();
};

class RS2_Pawn_libs_VT_P0038 : public virtual SCR2CPP_Root {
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
    virtual void Pawn_ProcessEnemyMeleeAttackStart(object o);
};

class RS2_Weapon_libs_VT_P0038 : public virtual SCR2CPP_Root {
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
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void WeaponShoot(object o, vector a, vector b, long l);
};

class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsAttackForbiden(object o);
    long EnemyManager_IsAttackBackForbiden(object o);
    long EnemyManager_CanStartAttack(object o, float f);
    void EnemyManager_AttackBack(object o, float f);
    void EnemyManager_FinishStartAttack(object o);
    long EnemyManager_CanStartAttackBack(object o);
    long EnemyManager_IsAttackingBack(object o);
    long EnemyManager_IsTicketFree(long t);
    void EnemyManager_SetMostDangerousEnemy(object o);
    void EnemyManager_SetLastEnemySlashing(object o);
    long EnemyManager_IsAttackAngleDirect(object o);
};

class RS2_Enemy_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void Enemy_StartShoot();
    void Enemy_EndShoot();
    void Enemy_StartAction_Slash();
    void Enemy_StartAction_Combo();
    void Enemy_UpdateSlash();
    long Enemy_CanShoot();
    long Enemy_ShouldShoot();
    long Enemy_IsAnEnemyAlreadyAttackingBack();
    long Enemy_IsAttackingBack();
    long Enemy_IsAttackAngleDirect();
    long Enemy_CanKick();
    long Enemy_ShouldKick();
    void Enemy_StartKick();
    void Enemy_EndKick();
    long Enemy_IsInCloseCombatRange();
    long Enemy_IsInCloseCombatPercent();
    long Enemy_IsInDangerMode();
    long Enemy_IsKilled();
    float Enemy_ComputePlayerSpeedTowardMe();
    void Enemy_ComputeMissedShootLocation();
    void Enemy_ComputePassedShootLocation(float a, float b);
    void Enemy_ComputeAnticipatedShootLocation(float a);
    void Enemy_PlaySound(long l);
    void Enemy_CheckMyAttackParriedCount();
    long Enemy_IsPlayerDetected();
    long Enemy_IsMyTargetInFrontOfMe();
    void Enemy_AttackBack(float f);
    void Enemy_FinishStartAttack();
    long Enemy_CanStartAttackBack();
    long Enemy_IsMyTargetSeeMeFront();
    long Enemy_ShouldCounterSlashSpam();
    long Enemy_IsAttackForbiden();
    void Enemy_ResetAttack();
    char pad0C[0x78 - 0xC];
    void* m_vars;        // 0x78
    void* m_staticVars;  // 0x7C
    virtual ~RS2_Enemy_libs();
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
    virtual long Enemy_ShouldAddSlowMotionOnAttackMiss(float);
    virtual void Enemy_InflictSlashDamageOnMyTarget();
    virtual void Enemy_InflictDamageOnMyTarget();
    virtual void Enemy_ActiveGridTag_Pos(vector, long, long);
    virtual void Enemy_SetTurret(long);
    virtual void Enemy_SetTurretBehaviourDist(float);
    virtual long Enemy_GetAnimDeathFromType(long);
    virtual long Enemy_GetAnimImpactFromType(long);
    virtual long Enemy_GetAnimImpactExitFromType(long);
    virtual long Enemy_GetAnimGrabSuccess();
    virtual long Enemy_GetAnimMixImpact();
    virtual long Enemy_GetAnimLift();
    virtual long Enemy_GetAnimLiftFall();
    virtual long Enemy_GetAnimLiftImpactGround();
    virtual long Enemy_GetAnimProjectOnGround();
    virtual long Enemy_IsAnimStanceJumping();
    virtual long Enemy_IsAnimStanceLyingDown();
    virtual long Enemy_GetAnim_UnderImpactEffect();
    virtual long Enemy_GetAnim_RecoverImpactEffect();
    virtual long Enemy_GetAnimLyingOnGroundDeathWaiting();
    virtual long Enemy_GetAnimEntryDefault();
    virtual long Enemy_GetAnimEntry(long);
    virtual long Enemy_HasOneAnimEntry();
    virtual long Enemy_GetAnimFall();
    virtual void Enemy_PlayAnimImpactShotOnGround();
    virtual long Enemy_GetAnimMixShoot();
    virtual long Enemy_GetAnimProtect();
    virtual long Enemy_GetAnimProtectBroken();
    virtual long Enemy_GetAnimBuffed();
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
    virtual long Enemy_GetAnimWait();
    virtual void Enemy_PlayAnimWait();
    virtual void Enemy_PlayAnimWaitTransToNoGuard();
    virtual void Enemy_PlayAnimWaitFidget();
    virtual void Enemy_PlayAnimAggroWait();
    virtual void Enemy_PlayAnimDeath();
    virtual long Enemy_GetAnimDodge(long);
    virtual void Enemy_PlayAnimDodge();
    virtual void Enemy_PlayAnimFall();
    virtual long Enemy_GetAnimContextualFall(long);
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
    virtual long Enemy_GetAnimMove();
    virtual long Enemy_GetAnimMoveSpeed();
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
    virtual long Enemy_GetParryComponentFromAnim();
    virtual void Enemy_OrderMove(long);
    virtual void Enemy_UpdateFallDynamic(long, long, long, long, long, long);
    virtual long Enemy_IsAlwaysLookingAtTarget();
    virtual long Enemy_IsSmoothing_LookAt();
    virtual long Enemy_IsSmoothing_HeadLookAt();
    virtual long Enemy_IsSmoothing_TorsoLookAt();
    virtual long Enemy_CanUpdateHeadLookAt();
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
    virtual long Enemy_GetClosestCoverPosition();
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
    virtual long Enemy_ShouldMoveInWait();
    virtual long Enemy_ShouldMoveInAttack();
    virtual long Enemy_ShouldRun(float);
    virtual long Enemy_ShouldTakeCover();
    virtual long Enemy_GetDodgeSlashType(long, long);
    virtual void Enemy_ChooseDodgeDir(long, long, long);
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
    virtual void Enemy_ProcessDodgeOnSlashNotified();
    virtual void Enemy_ProcessProtectOnSlashNotified();
    virtual long Enemy_ShouldPlayGetAttackTicketAnim();
    virtual long Enemy_ShouldPlayRoarAnim();
    virtual long Enemy_ShouldShift();
    virtual long Enemy_ShouldTaunt();
    virtual long Enemy_ShouldReload();
    virtual void Enemy_Reload();
    virtual long Enemy_ShouldGoInDefenseAfterProtect();
    virtual void Enemy_Dodge();
    virtual void Enemy_DetectTargetToTurn();
    virtual void Enemy_WeaponDrawOut();
    virtual void Enemy_WeaponDrawIn();
    virtual void Enemy_ProcessAnimSignal();
    virtual void Enemy_AnimMixType_IsAvailable(long);
    virtual void Enemy_UpdateBurstState();
    virtual void Enemy_ProcessPlayerBehaviour();
    virtual long Enemy_IsTutoSpoilerAllowed();
    virtual void Enemy_ProcessTick();
    virtual void Actor_NotifyFightEvent(S_FightEvent);
    virtual void Enemy_NotifyFightEventUsingOSAction(object, long);
    virtual void Enemy_NotifyOffscreenRelockSuccess();
    virtual void Enemy_NotifyPlayerPowerAction(long);
    virtual void Enemy_NotifyNearCliff();
    virtual long Enemy_IsOutOfShootPointRange(vector);
    virtual void Enemy_PlayVideo(SCR_tt_Trigger_);
    virtual long Enemy_IsVideoStartFadeFinished();
    virtual void Enemy_DeathVanishBegin();
    virtual void Enemy_DeathVanishUpdate();
    virtual void Enemy_DeathVanishEnd();
    virtual long Enemy_HasShield();
    virtual void Enemy_UseShield();
    virtual long Enemy_CanProtect();
    virtual long Enemy_IsAttacking();
    virtual long Enemy_IsSlashing();
    virtual long Enemy_IsInShiftMove();
    virtual long Enemy_IsTaunting();
    virtual long Enemy_IsBuffed();
    virtual long Enemy_CanPlayBuff();
    virtual long Enemy_IsIdle();
    virtual long Enemy_IsInCyclingCollision();
    virtual long Enemy_IsMyTargetCantTouchMe();
    virtual long Enemy_IsFlyableDash();
    virtual long Enemy_IsInCriticalState();
    virtual long Enemy_IsInFKFromLift();
    virtual long Enemy_IsInFKRangeForCurrentStance();
    virtual long Enemy_IsFinishKillable();
    virtual long Enemy_GetOpeningGaugeValue();
    virtual long Enemy_GetWaitDurationAfterImpact();
    virtual void Enemy_InitDefenseWaitDurationStart();
    virtual void Enemy_SetBuffed(long, float);
    virtual long Enemy_GetAttackGauge();
    virtual void Enemy_SetAttackGauge(float);
    virtual long Enemy_IsValidForReflexAttack();
    virtual long Enemy_IsValidForAttack();
    virtual long Enemy_IsEnemyInFrontOfMePreventMeToShoot();
    virtual void Enemy_ChooseAttackPosition();
    virtual void Enemy_ChooseStrongGuardBreaker();
    virtual void Enemy_ChooseAttack();
    virtual void Enemy_ActionCombo_UpdateBuildUp();
    virtual void Enemy_ActionCombo_UpdateStrike();
    virtual void Enemy_ActionCombo_IsCurrentAttackDodgeable();
    virtual long Enemy_ShouldPlayPreAttackAnim();
    virtual long Enemy_ShouldMoveBackFastAfterAttack();
    virtual void Enemy_SetReflexAttack(long);
    virtual long Enemy_ShouldAttackAgain();
    virtual long Enemy_ShouldRotateWhenAttackAgain();
    virtual long Enemy_ShouldAttackAfterProtect();
    virtual long Enemy_ShouldAttackAfterDodgeBullet();
    virtual long Enemy_ShouldAttackAfterDodgeSlash();
    virtual long Enemy_CanCounterAttack();
    virtual void Enemy_OrderAttack();
    virtual void Enemy_OrderReflexAttack();
    virtual void Enemy_CancelAttack();
    virtual void Enemy_OrderDelayAttack();
    virtual long Enemy_NeedToAttackNow();
    virtual long Enemy_CanStartAttack(float);
    virtual long Enemy_CanStartAttackSection(long);
    virtual long Enemy_ShouldShootWhileMoving();
    virtual long Enemy_ShouldStartBurst();
    virtual void Enemy_StartBurst();
    virtual long Enemy_UpdateBurst();
    virtual long Enemy_CanLaunchGrenade();
    virtual long Enemy_ShouldLaunchGrenade();
    virtual void Enemy_WeaponGrenadeShoot();
    virtual void Enemy_WeaponGunShoot();
    virtual void Enemy_UpdateShootSequence();
    virtual void Enemy_UpdateShootWhileMoving();
    virtual void Enemy_InitRafale();
    virtual long Enemy_IsRafaleDone();
    virtual void Enemy_EndRafale();
    virtual void Enemy_UpdateRafale();
    virtual long Enemy_GetCurrentAttackBark();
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
    virtual void Enemy_ProcessComboChange();
    virtual void Enemy_ProcessCombo_StartElement(long);
    virtual void Enemy_ProcessCombo_EndElement();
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
    virtual void Enemy_ProcessProtectOnTakeDamage(long);
    virtual long Enemy_GetImpactEffectDuration();
    virtual long Enemy_CanBeProjectedToStanceLying();
    virtual long Enemy_CanBeProjectedToStanceKneeling();
    virtual long Enemy_CanBeProjectedToStanceStanding();
    virtual void Enemy_ProcessImpactEffect(long);
    virtual void Enemy_ProcessImpactReaction();
    virtual void Enemy_ProcessHiddenMoveReaction();
    virtual long Enemy_GetImpactMixFactor();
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
    virtual long Enemy_GetDeflectPosition();
    virtual void Enemy_Sfx_Deflect();
    virtual void Enemy_Sfx_SetBuffState(long, float);
    virtual void Enemy_Sfx_Buffed();
    virtual void Enemy_Sfx_BuffedStop();
    virtual void Enemy_UpdateAnimWait();
    void Enemy_ApplyMoverTranslation();
    void Enemy_ChangeCurrentTrack(SCR_tt_Function_*);
    long Enemy_ComputeAngleLimit(float&, float);
    void Enemy_ComputeAngle(float&);
    void Enemy_GRID_ValidatePosition(long, vector&);
    vector Enemy_GetBanking(vector);
    float Enemy_GetDistTargetLocation();
    long Enemy_GetEntryType();
    long Enemy_GetLastDamageTypeRecorded();
    void Enemy_GetLookAtAngle(vector, vector, float&, float&);
    long Enemy_IsActionSlash();
    void Enemy_IsCurrentActionFinished();
    long Enemy_ManageNavigation();
    void Enemy_Move_Init(SCR*);
    void Enemy_Move_StaticInit();
    void Enemy_ProcessMove_Default();
    void Enemy_ProcessMove();
    void Enemy_ProcessWait_Enter();
    void Enemy_SetAngleToObject(object, vector, float&, float&, float, float, float&, long);
    void Enemy_SetEnemyGround(float);
    void Enemy_SetEnemyLookAt(object);
    void Enemy_SetMoverTranslation(vector);
    void Enemy_Sfx_MovingAttackSmoke_SetActivity(long);
    void Enemy_Sfx_Spawn();
    void Enemy_StartAction(SCR_tt_Function_*);
    void Enemy_StopCurrentAction();
    void Enemy_UpdateAttackSlowMotion();
    void Enemy_UpdateEnemyLookAt();
    void Enemy_UpdateLookAt();
};


// Enemy_ShouldAttackAgain__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldAttackAgain() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_ShouldTakeCover()) {
        return 0;
    }
    long st = FLD(long, FLD(void*, this, 0x7c), 0x2f30);
    if (st == 2) {
        if (!Enemy_ShouldReload()) {
            if (FLD(float, FLD(void*, this, 0x78), 0x5c0) < FLD(float, FLD(void*, this, 0x78), 0x8fc)) {
                return 1;
            }
        }
    } else if (st == 1) {
        if (Enemy_IsInCloseCombatRange()) {
            if (Enemy_IsInCloseCombatPercent()) {
                return 1;
            }
        }
    }
    return 0;
}

// Enemy_ShouldRotateWhenAttackAgain__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldRotateWhenAttackAgain() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

// Enemy_ShouldAttackAfterProtect__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldAttackAfterProtect() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0x108) == 0x10) {
        return 1;
    }
    return 0;
}

// Enemy_ShouldAttackAfterDodgeBullet__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldAttackAfterDodgeBullet() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_ShouldAttackAfterDodgeSlash__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldAttackAfterDodgeSlash() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

// Enemy_ShouldCounterSlashSpam__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldCounterSlashSpam() {
    SCR2CPP_Context ctx(m_scr);
    void* c = FLD(void*, this, 0x7c);
    if (FLD(long, c, 0x2da8) != 0) {
        return FLD(long, c, 0x2ef0) > 2;
    }
    return 0;
}

// Enemy_CanCounterAttack__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanCounterAttack() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0x2da4) != 0) {
        if (!Enemy_IsInDangerMode()) {
            return 1;
        }
    }
    return 0;
}

// Enemy_OrderAttack__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_OrderAttack() {
    SCR2CPP_Context ctx(m_scr);
    if (!Enemy_IsKilled()) {
        void* v = FLD(void*, this, 0x78);
        long st = FLD(long, v, 0x20);
        if (st != 0x15 && st != 0x18) {
            if (FLD(long, v, 0x8d0) == 0) {
                Enemy_GotoState_Attack();
            }
        }
    }
}

// Enemy_OrderReflexAttack__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_OrderReflexAttack() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x20) != 1) {
        Enemy_GotoState_Attack();
    }
}

// Enemy_CancelAttack__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_CancelAttack() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ResetAttack();
    FLD(float, FLD(void*, this, 0x7c), 0x2ed4) = 0.0f;
    if (!Enemy_IsDead()) {
        Enemy_GotoState_Wait();
    }
}

// Enemy_OrderDelayAttack__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_OrderDelayAttack() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ResetAttack();
    if (Enemy_IsSlashing()) {
        Enemy_GotoState_MoveBackFast();
    } else {
        long st = FLD(long, FLD(void*, this, 0x78), 0x20);
        if (st == 8 || (unsigned long)(st - 0x1a) <= 1) {
            return;
        }
        Enemy_GotoState_Wait();
    }
}

// Enemy_NeedToAttackNow__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_NeedToAttackNow() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// NONMATCHING: 90.6% SCR_ObjMe_C result stored to the object local via a register copy (store scheduling differs)
// Enemy_IsAttackForbiden__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsAttackForbiden() {
    SCR2CPP_Context ctx(m_scr);
    long me = SCR_ObjMe_C();
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    if (mgr->EnemyManager_IsAttackForbiden(*(object*)&me) == 1) {
        return 1;
    }
    if (!Enemy_IsMyTargetSeeMeFront()) {
        long me2 = SCR_ObjMe_C();
        mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
            (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
        if (mgr->EnemyManager_IsAttackBackForbiden(*(object*)&me2) == 1) {
            return 1;
        }
    }
    return 0;
}

// NONMATCHING: 95.8% SCR_ObjMe_C object local store scheduling (register copy)
// Enemy_CanStartAttack__14RS2_Enemy_libsFf
long RS2_Enemy_libs::Enemy_CanStartAttack(float f) {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsAttackForbiden() == 1) {
        return 0;
    }
    long me = SCR_ObjMe_C();
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    return mgr->EnemyManager_CanStartAttack(*(object*)&me, f);
}

// Enemy_CanStartAttackSection__14RS2_Enemy_libsFl
long RS2_Enemy_libs::Enemy_CanStartAttackSection(long section) {
    SCR2CPP_Context ctx(m_scr);
    long r = -1;
    switch (section) {
    case 1:
        r = FLD(long, FLD(void*, this, 0x7c), 0x2ef4);
        break;
    case 2:
        r = FLD(long, FLD(void*, this, 0x7c), 0x2f04);
        break;
    case 4:
        r = FLD(long, FLD(void*, this, 0x7c), 0x2f28);
        break;
    case 8:
        r = FLD(long, FLD(void*, this, 0x7c), 0x2f84);
        break;
    case 0x10:
        r = FLD(long, FLD(void*, this, 0x7c), 0x2f9c);
        break;
    }
    if (r != -1) {
        return 1;
    }
    return 0;
}

// NONMATCHING: 85.4% SCR_ObjMe_C object local store scheduling; extra saved register
// Enemy_AttackBack__14RS2_Enemy_libsFf
void RS2_Enemy_libs::Enemy_AttackBack(float f) {
    SCR2CPP_Context ctx(m_scr);
    long me = SCR_ObjMe_C();
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    mgr->EnemyManager_AttackBack(*(object*)&me, f);
}

// NONMATCHING: 83.6% SCR_ObjMe_C object local store scheduling; extra saved register
// Enemy_FinishStartAttack__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_FinishStartAttack() {
    SCR2CPP_Context ctx(m_scr);
    long me = SCR_ObjMe_C();
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    mgr->EnemyManager_FinishStartAttack(*(object*)&me);
}

// NONMATCHING: 95.3% SCR_ObjMe_C object local store scheduling (register copy)
// Enemy_CanStartAttackBack__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanStartAttackBack() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsAttackForbiden() == 1) {
        return 0;
    }
    long me = SCR_ObjMe_C();
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    return mgr->EnemyManager_CanStartAttackBack(*(object*)&me);
}

// NONMATCHING: 82.3% stack layout of the default-constructed object temp differs
// Enemy_IsAnEnemyAlreadyAttackingBack__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsAnEnemyAlreadyAttackingBack() {
    SCR2CPP_Context ctx(m_scr);
    object o;
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    return mgr->EnemyManager_IsAttackingBack(o);
}

// NONMATCHING: 93.8% SCR_ObjMe_C object local store scheduling (register copy)
// Enemy_IsAttackingBack__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsAttackingBack() {
    SCR2CPP_Context ctx(m_scr);
    long me = SCR_ObjMe_C();
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    return mgr->EnemyManager_IsAttackingBack(*(object*)&me);
}

// NONMATCHING: 93.8% SCR_ObjMe_C object local store scheduling (register copy)
// Enemy_IsAttackAngleDirect__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsAttackAngleDirect() {
    SCR2CPP_Context ctx(m_scr);
    long me = SCR_ObjMe_C();
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    return mgr->EnemyManager_IsAttackAngleDirect(*(object*)&me);
}

// Enemy_CanKick__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanKick() {
    SCR2CPP_Context ctx(m_scr);
    switch (FLD(long, FLD(void*, this, 0x78), 0x20)) {
    case 0: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
    case 10: case 13: case 14: case 15: case 17: case 18: case 19:
    case 23: case 25: case 26: case 27: case 37: case 39: case 43:
        return 0;
    default:
        break;
    }
    if (Enemy_IsMyTargetSeeMeFront()) {
        if (FLD(long, FLD(void*, this, 0x7c), 0x2d8c) != 0) {
            return 1;
        }
    }
    return 0;
}

// Enemy_ShouldKick__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldKick() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_CanKick()) {
        if (FLD(float, FLD(void*, this, 0x78), 0x5c0) < FLD(float, FLD(void*, this, 0x78), 0x904)) {
            void* c = FLD(void*, this, 0x7c);
            if (TIME_Get_C() - FLD(float, c, 0x2ee4) > 2.0f + FLD(float, c, 0x2ee8)) {
                if (Enemy_IsMyTargetInFrontOfMe()) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Enemy_StartKick__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_StartKick() {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x7c), 0x2ed4) = TIME_Get_C();
    FLD(long, FLD(void*, this, 0x78), 0x8d4) = 3;
    FLD(long, FLD(void*, this, 0x78), 0x93c) = 0;
    FLD(long, FLD(void*, this, 0x78), 0x908) = FLD(long, FLD(void*, this, 0x78), 0x908) + 1;
    Enemy_ChooseSlash();
    Enemy_PlayAnimKick();
}

// Enemy_EndKick__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_EndKick() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_CanShoot__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanShoot() {
    SCR2CPP_Context ctx(m_scr);
    return Enemy_IsPlayerDetected();
}

// Enemy_ShouldShoot__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldShoot() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0x2eb0) != 0) {
        if (!Enemy_CanShoot()) {
            return 0;
        }
        void* v = FLD(void*, this, 0x78);
        if (TIME_Get_C() - FLD(float, FLD(void*, this, 0x7c), 0x2ed4) < FLD(float, v, 0x914)) {
            return 0;
        }
        RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
            (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
        if (!mgr->EnemyManager_IsTicketFree(FLD(long, v, 0x8e4))) {
            return 0;
        }
    }
    if (TIME_Get_C() - FLD(float, FLD(void*, this, 0x7c), 0x2ed4) < FLD(float, FLD(void*, this, 0x78), 0x914)) {
        return 0;
    }
    return 1;
}

// NONMATCHING: 99.7% branch layout of the two return-0 / return-1 exits
// Enemy_ShouldShootWhileMoving__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldShootWhileMoving() {
    SCR2CPP_Context ctx(m_scr);
    if (!Enemy_IsPlayerDetected()) {
        return 0;
    }
    void* v = FLD(void*, this, 0x78);
    if (FLD(long, v, 0x20) != 0x2c) {
        if ((unsigned long)(FLD(long, v, 0xa20) - 1) > 1) {
            return 0;
        }
    }
    return 1;
}

// Enemy_ShouldStartBurst__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldStartBurst() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_StartBurst__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_StartBurst() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_UpdateBurst__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_UpdateBurst() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_CanLaunchGrenade__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanLaunchGrenade() {
    SCR2CPP_Context ctx(m_scr);
    void* v = FLD(void*, this, 0x78);
    if (FLD(long, v, 0x9c0) > 0) {
        if (TIME_Get_C() > FLD(float, v, 0x9c8) + FLD(float, v, 0x9cc)) {
            return 1;
        }
    }
    return 0;
}

// Enemy_ShouldLaunchGrenade__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ShouldLaunchGrenade() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

// NONMATCHING: 88.0% vector ctor/operator calls are out-of-line in the original (inlined here), extra stack temps
// Enemy_WeaponGrenadeShoot__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_WeaponGrenadeShoot() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x8a4) != 0) {
        MDF* mdf = OBJ_MDFGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x8a4), 0, 0);
        if (mdf != 0) {
            vector dir(0.0f, 0.0f, 0.0f);
            float f30;
            if (FLD(float, FLD(void*, this, 0x78), 0x5c0) > FLD(float, FLD(void*, this, 0x78), 0x8ec)) {
                if (Enemy_ComputePlayerSpeedTowardMe() > -5.0f) {
                    f30 = 1.0f;
                    OBJ* actor = SCR_MainActorGet_C(0);
                    if (actor != 0) {
                        MDF* pm = OBJ_MDFGet_C(actor, 0, 0);
                        if (pm != 0) {
                            void* ctrl = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)pm))->PawnPlr_GetController();
                            if (ctrl != 0) {
                                if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)ctrl))->PC_GetAction() == 0x13) {
                                    f30 = 0.1f;
                                }
                            }
                        }
                    }
                    vector p1;
                    vector p2;
                    OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x598), &p1);
                    OBJ_OldPosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x598), &p2);
                    float dt = TIME_GetDT_C();
                    vector d1 = p2 - p1;
                    vector d2 = d1 / dt;
                    vector d3(-d2.x, -d2.y, -d2.z);
                    dir = d3 * f30;
                } else {
                    vector p3;
                    vector p4;
                    OBJ_PosGet_C(m_obj, &p3);
                    OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x598), &p4);
                    vector d = p4 - p3;
                    dir = d;
                    MTH_tt_Vector3 n;
                    MTH_VecNormalize_C((MTH_tt_Vector3*)&dir, &n);
                    vector s(n.x * 9.0f, n.y * 9.0f, n.z * 9.0f);
                    dir = s;
                }
                vector q;
                OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x598), &q);
                vector r = q + dir;
                *(vector*)((char*)FLD(void*, this, 0x78) + 0x948) = r;
            }
        }
        vector zero(0.0f, 0.0f, 0.0f);
        vector b = zero;
        vector c;
        c.x = FLD(float, FLD(void*, this, 0x78), 0x948);
        c.y = FLD(float, FLD(void*, this, 0x78), 0x94c);
        c.z = FLD(float, FLD(void*, this, 0x78), 0x950);
        long me = SCR_ObjMe_C();
        ((RS2_Weapon_libs_VT_P0038*)SCR_go_GetNativeObject((SCR*)mdf))->WeaponShoot(*(object*)&me, c, b, 0);
        FLD(long, FLD(void*, this, 0x78), 0x9c0) = FLD(long, FLD(void*, this, 0x78), 0x9c0) - 1;
        FLD(float, FLD(void*, this, 0x78), 0x9c8) = TIME_Get_C();
    }
}

// NONMATCHING: 65.8% original calls out-of-line vector ctor __ct__6vectorFfff, inlined here
// Enemy_WeaponGunShoot__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_WeaponGunShoot() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x8a8) != 0) {
        vector a(0.0f, 0.0f, 0.0f);
        vector b = a;
        vector c;
        c.x = FLD(float, FLD(void*, this, 0x78), 0x948);
        c.y = FLD(float, FLD(void*, this, 0x78), 0x94c);
        c.z = FLD(float, FLD(void*, this, 0x78), 0x950);
        long me = SCR_ObjMe_C();
        ((RS2_Weapon_libs_VT_P0038*)SCR_go_GetNativeObject((SCR*)FLD(long, FLD(void*, this, 0x78), 0x8a8)))
            ->WeaponShoot(*(object*)&me, c, b, 0);
        FLD(long, FLD(void*, this, 0x78), 0x990) = FLD(long, FLD(void*, this, 0x78), 0x990) - 1;
    }
}

// Enemy_StartShoot__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_StartShoot() {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x7c), 0x2ed4) = TIME_Get_C();
    FLD(long, FLD(void*, this, 0x78), 0x8d4) = 2;
    FLD(long, FLD(void*, this, 0x78), 0x908) = FLD(long, FLD(void*, this, 0x78), 0x908) + 1;
}

// Enemy_EndShoot__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_EndShoot() {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x7c), 0x2ed4) = TIME_Get_C();
    FLD(long, FLD(void*, this, 0x78), 0x8d4) = 0;
}

// Enemy_UpdateShootSequence__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateShootSequence() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x960) >= 3) {
        FLD(long, FLD(void*, this, 0x78), 0x960) = 0;
    }
    switch (FLD(long, FLD(void*, this, 0x78), 0x960)) {
    case 0:
        if (MTH_IntRand_C(1, 100) >= 0x5a) {
            Enemy_ComputePassedShootLocation(0.0f, 0.0f);
        } else {
            Enemy_ComputeMissedShootLocation();
        }
        break;
    case 1:
        Enemy_ComputePassedShootLocation(0.25f, 0.0f);
        break;
    case 2:
        Enemy_ComputeAnticipatedShootLocation(2.0f);
        break;
    }
    FLD(long, FLD(void*, this, 0x78), 0x960) = FLD(long, FLD(void*, this, 0x78), 0x960) + 1;
}

// Enemy_UpdateShootWhileMoving__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateShootWhileMoving() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_InitRafale__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_InitRafale() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_IsRafaleDone__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsRafaleDone() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

// Enemy_EndRafale__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_EndRafale() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_UpdateRafale__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateRafale() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_StartAction_Slash__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_StartAction_Slash() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_StartAction((SCR_tt_Function_*)lbl_1_bss_1E4);
}

// Enemy_StartAction_Combo__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_StartAction_Combo() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x878) != -1) {
        Enemy_StartAction((SCR_tt_Function_*)lbl_1_bss_1E0);
    } else {
        Enemy_StartAction((SCR_tt_Function_*)lbl_1_bss_1E4);
    }
}

// Enemy_GetCurrentAttackBark__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_GetCurrentAttackBark() {
    SCR2CPP_Context ctx(m_scr);
    long r;
    switch (FLD(long, FLD(void*, this, 0x7c), 0x2f38)) {
    case 2:
        r = 0x14;
        break;
    case 3:
        r = 0x15;
        break;
    case 4:
        r = 0x16;
        break;
    case 5:
        r = 0x17;
        break;
    default:
        r = 0x15;
        break;
    }
    return r;
}

// NONMATCHING: 96.0% SCR_ObjMe_C object local store scheduling (register copy)
// Enemy_StartSlash__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_StartSlash() {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x7c), 0x2ed4) = TIME_Get_C();
    FLD(float, FLD(void*, this, 0x7c), 0x2ee4) = TIME_Get_C();
    FLD(long, FLD(void*, this, 0x78), 0x8d4) = 1;
    FLD(long, FLD(void*, this, 0x78), 0x93c) = 0;
    FLD(long, FLD(void*, this, 0x78), 0x938) = 0;
    FLD(long, FLD(void*, this, 0x78), 0x89c) = 0;
    FLD(long, FLD(void*, this, 0x78), 0x908) = FLD(long, FLD(void*, this, 0x78), 0x908) + 1;
    long st = FLD(long, FLD(void*, this, 0x7c), 0x2f30);
    if (st == 1 || st == 5) {
        Enemy_PlaySound(Enemy_GetCurrentAttackBark());
    }
    if (FLD(long, FLD(void*, this, 0x78), 0x59c) != 0) {
        long me = SCR_ObjMe_C();
        ((RS2_Pawn_libs_VT_P0038*)SCR_go_GetNativeObject((SCR*)FLD(long, FLD(void*, this, 0x78), 0x59c)))
            ->Pawn_ProcessEnemyMeleeAttackStart(*(object*)&me);
    }
    long me2 = SCR_ObjMe_C();
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    mgr->EnemyManager_SetMostDangerousEnemy(*(object*)&me2);
    long me3 = SCR_ObjMe_C();
    mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    mgr->EnemyManager_SetLastEnemySlashing(*(object*)&me3);
}

// Enemy_UpdateSlash__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateSlash() {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x78), 0x93c) = 0;
    FLD(long, FLD(void*, this, 0x78), 0x938) = 0;
}

// Enemy_EndSlash__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_EndSlash() {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x7c), 0x2ed4) = TIME_Get_C();
    FLD(long, FLD(void*, this, 0x78), 0x8d4) = 0;
    FLD(long, FLD(void*, this, 0x7c), 0x2e48) = FLD(long, FLD(void*, this, 0x7c), 0x2e50);
    Enemy_CheckMyAttackParriedCount();
}

// Enemy_ChooseSlash__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ChooseSlash() {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x78), 0x8f4) = 2.5f;
    FLD(float, FLD(void*, this, 0x78), 0x8fc) = 2.5f;
    FLD(float, FLD(void*, this, 0x78), 0xa44) = FLD(float, FLD(void*, this, 0x78), 0x8f4) - 1.0f;
}
