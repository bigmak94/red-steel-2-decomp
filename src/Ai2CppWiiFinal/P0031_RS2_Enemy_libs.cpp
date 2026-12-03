#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
struct S_FightEvent;
struct MDF;
struct ACT;
struct SKL;
struct GRI;
struct MTH_tt_Curve;
struct SCR_tt_Trigger_;

struct RS2_Enemy_vars {
    char pad0[0x18];
    ACT* act18;   // 0x18
    char pad1C[0x4];
    long state20;   // 0x20
    long f24;   // 0x24
    char pad28[0x214];
    long f23c;   // 0x23C
    char pad240[0x148];
    long f388;   // 0x388
    long f38c;   // 0x38C
    char pad390[0xB8];
    long f448;   // 0x448
    char pad44C[0x110];
    float f55c;   // 0x55C
    char pad560[0x54];
    vector v5b4;   // 0x5B4
    float f5c0;   // 0x5C0
    vector v5c4;   // 0x5C4
    char pad5D0[0x10];
    float f5e0;   // 0x5E0
    vector v5e4;   // 0x5E4
    char pad5F0[0x280];
    long f870;   // 0x870
    long f874;   // 0x874
    char pad878[0x20];
    long f898;   // 0x898
    char pad89C[0x40];
    long f8dc;   // 0x8DC
    char pad8E0[0xF0];
    long f9d0;   // 0x9D0
    char pad9D4[0x38];
    long fa0c;   // 0xA0C
    char padA10[0x10];
    long fa20;   // 0xA20
    char padA24[0x18];
    float fa3c;   // 0xA3C
    char padA40[0x34];
    float fa74;   // 0xA74
    char padA78[0x4];
    long fa7c;   // 0xA7C
    char padA80[0xC38];
    vector pos16b8;   // 0x16B8
    char pad16C4[0x14];
    long f16d8;   // 0x16D8
    long f16dc;   // 0x16DC
    char pad16E0[0x44];
    float f1724;   // 0x1724
    char pad1728[0x4];
    float f172c;   // 0x172C
    char pad1730[0x308];
    long f1a38;   // 0x1A38
    char pad1A3C[0x350];
    vector pos1d8c;   // 0x1D8C
    char pad1D98[0x34];
    long flag1dcc;   // 0x1DCC
    float timer1dd0;   // 0x1DD0
    long flag1dd4;   // 0x1DD4
    vector horiz1dd8;   // 0x1DD8
    char pad1DE4[0x74];
    float f1e58;   // 0x1E58
    char pad1E5C[0xE0];
    float f1f3c;   // 0x1F3C
    char pad1F40[0x10];
    vector v1f50;   // 0x1F50
    char pad1F5C[0xC34];
    long f2b90;   // 0x2B90
};

struct RS2_Enemy_statics {
    char pad0[0x2E20];
    long f2e20;   // 0x2E20
    char pad2E24[0x70];
    float f2e94;   // 0x2E94
    char pad2E98[0x5C];
    long f2ef4;   // 0x2EF4
    char pad2EF8[0xC];
    long f2f04;   // 0x2F04
    char pad2F08[0xA8];
    MTH_tt_Curve* curve2fb0;   // 0x2FB0
    float f2fb4;   // 0x2FB4
};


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
void* SCR_go_GetNativeObject(SCR*);
OBJ* SCR_ObjMe_C();
OBJ* SCR_MainActorGet_C(long);
long ACT_CurGet_C(ACT*);
void ACT_MBMoveGet_C(ACT*, MTH_tt_Vector3*);
void ACT_MixOff_C(ACT*, long);
float ACT_ItemCurTimeGet_C(ACT*);
float ACT_ActionDurationGet_C(ACT*, long, long);
void ACT_CurPlaySpeedSet_C(ACT*, float);
void SCR_TrackChange_C(long, SCR_tt_Function_*);
void SCR_TrackStop_C(long);
GRI* GRID_GetBestGrid_C(MTH_tt_Vector3*);
long GRID_CapaGet_C(MTH_tt_Vector3*);
void GRID_PosGet_C(GRI*, MTH_tt_Vector3*, MTH_tt_Vector3*);
unsigned long LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
vector operator*(const vector&, float);
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_NotifyLiftFinished();
};
extern unsigned long lbl_1_bss_190;
void* SCR_go_GetUniverseInit();
extern unsigned long lbl_1_bss_118;
extern unsigned long lbl_1_bss_11C;
extern unsigned long lbl_1_bss_124;
extern unsigned long lbl_1_bss_128;
extern unsigned long lbl_1_bss_12C;
extern unsigned long lbl_1_bss_140;
extern unsigned long lbl_1_bss_144;
extern unsigned long lbl_1_bss_158;
extern unsigned long lbl_1_bss_160;
extern unsigned long lbl_1_bss_164;
extern unsigned long lbl_1_bss_168;
extern unsigned long lbl_1_bss_170;
extern unsigned long lbl_1_bss_18C;
extern unsigned long lbl_1_bss_194;
extern unsigned long lbl_1_bss_198;
extern unsigned long lbl_1_bss_19C;
extern unsigned long lbl_1_bss_1A8;
extern unsigned long lbl_1_bss_1AC;
extern unsigned long lbl_1_bss_1BC;

class RS2_Enemy_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad0C[0x78 - 0xC];
    RS2_Enemy_vars* m_vars;        // 0x78
    RS2_Enemy_statics* m_statics;  // 0x7C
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
    void Enemy_ApplyMoverTranslation();
    void Enemy_ChangeCurrentTrack(SCR_tt_Function_*);
    long Enemy_ComputeAngleLimit(float&, float);
    void Enemy_ComputeAngle(float&);
    long Enemy_GRID_ValidatePosition(long, vector&);
    vector Enemy_GetBanking(vector);
    float Enemy_GetDistTargetLocation();
    long Enemy_GetEntryType();
    long Enemy_GetLastDamageTypeRecorded();
    void Enemy_GetLookAtAngle(vector, vector, float&, float&);
    long Enemy_IsActionSlash();
    long Enemy_IsCurrentActionFinished();
    long Enemy_ManageNavigation();
    static long Enemy_Move_Init(SCR*);
    static void Enemy_Move_StaticInit();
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


// Enemy_ComputeAngle__14RS2_Enemy_libsFRf
void RS2_Enemy_libs::Enemy_ComputeAngle(float& a) {
    SCR2CPP_Context ctx(m_scr);
    if (a <= -3.14159274f) {
        a += 6.28318548f;
    } else if (a >= 3.14159274f) {
        a = a - 6.28318548f;
    }
}

// NONMATCHING: 99.1% local stack slot order of the x/z axis vectors
void RS2_Enemy_libs::Enemy_GetLookAtAngle(vector v1, vector v2, float& a1, float& a2) {
    SCR2CPP_Context ctx(m_scr);
    vector z1(0.0f, 0.0f, 1.0f);
    vector x1(1.0f, 0.0f, 0.0f);
    float ang1 = MTH_VecAngle_C(&v1, &x1, &z1);
    vector z2(0.0f, 0.0f, 1.0f);
    vector x2(1.0f, 0.0f, 0.0f);
    float ang2 = MTH_VecAngle_C(&v2, &x2, &z2);
    a1 = ang1 - ang2;
    a2 = MTH_FloatSin_C(v1.z);
    Enemy_ComputeAngle(a1);
}

// Enemy_GetBanking__14RS2_Enemy_libsF6vector
// NONMATCHING: 99.2% local stack slot order of up/flat
vector RS2_Enemy_libs::Enemy_GetBanking(vector axis) {
    SCR2CPP_Context ctx(m_scr);
    vector res;
    {
        vector up(0.0f, 0.0f, 1.0f);
        MTH_VecRotate_C(&axis, -1.57079637f, &up, &res);
    }
    vector flat = res;
    flat.z = 0.0f;
    if (MTH_VecNullEpsilon_C(&flat) == 1) {
        vector t;
        MTH_VecNormalize_C(&res, &t);
        res = t;
    } else {
        vector t;
        MTH_VecNormalize_C(&flat, &t);
        res = t;
    }
    return res;
}

// Enemy_SetAngleToObject__14RS2_Enemy_libsF6object6vectorRfRfffRfl
// NONMATCHING: 95.6% stack slot order of the vector temporaries
void RS2_Enemy_libs::Enemy_SetAngleToObject(object o, vector v, float& a1, float& a2, float p1, float p2, float& a3, long mode) {
    SCR2CPP_Context ctx(m_scr);
    float f31;
    float f30;
    float f29;
    if (mode == 1) {
        f29 = 1.10000002f;
        f30 = 15.0f;
        f31 = 50.0f;
    } else {
        f29 = 0.5f;
        f30 = 15.0f;
        f31 = 50.0f;
    }
    Enemy_ComputeAngle(a1);
    Enemy_ComputeAngle(a2);
    Enemy_ComputeAngle(p1);
    Enemy_ComputeAngle(p2);
    float dt = TIME_GetDT_C();
    a3 = f31 * dt + a3;
    a3 = MTH_FloatMin_C(a3, f30);
    float dt2 = TIME_GetDT_C();
    float s2 = a3 * dt2;
    a1 = MTH_FloatBlend_C(a1, p1, s2);
    float dt3 = TIME_GetDT_C();
    float s3 = a3 * dt3;
    a2 = MTH_FloatBlend_C(a2, p2, s3);
    if (Enemy_ComputeAngleLimit(a1, f29) == 1 || MTH_FloatAbs_C(a1 - p1) < 0.1f) {
        if (Enemy_ComputeAngleLimit(a2, f29) == 1 || MTH_FloatAbs_C(a2 - p2) < 0.1f) {
            a3 = 0.0f;
        }
    }
    vector vc = v;
    vector up(0.0f, 0.0f, 1.0f);
    vector r58;
    MTH_VecRotate_C(&vc, a1, &up, &r58);
    vc = r58;
    vector b34 = Enemy_GetBanking(vc);
    vector r40;
    MTH_VecRotate_C(&vc, a2, &b34, &r40);
    vc = r40;
    vector b70 = Enemy_GetBanking(vc);
    vector ob;
    OBJ_BankingGet_C((OBJ*)o.m_handle, &ob);
    b70.z = ob.z;
    vector n10;
    MTH_VecNormalize_C(&b70, &n10);
    b70 = n10;
    OBJ_SightSet_C((OBJ*)o.m_handle, &vc, &b70);
}

// Enemy_UpdateHeadLookAt__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateHeadLookAt() {
    SCR2CPP_Context ctx(m_scr);
}

// Enemy_SetGunLookAt__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_SetGunLookAt(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (v == 1) {
        if (m_vars->flag1dd4 == 0) {
            MDF* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
            if (mdf != 0) {
                OBJ* h = SKL_ObjGetByChannel_C((SKL*)mdf, 0x20);
                vector p;
                OBJ_HorizonGet_C(h, &p);
                m_vars->horiz1dd8 = p;
            }
        }
    }
    m_vars->flag1dd4 = v;
}

// Enemy_UpdateGunLookAt__14RS2_Enemy_libsFv
// NONMATCHING: 98.9% register allocation of the mdf/handle temporaries
void RS2_Enemy_libs::Enemy_UpdateGunLookAt() {
    SCR2CPP_Context ctx(m_scr);
    if (m_vars->flag1dd4 == 1) {
        MDF* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
        if (mdf != 0) {
            if (SCR_MainActorGet_C(0) != 0) {
                OBJ* h20 = SKL_ObjGetByChannel_C((SKL*)mdf, 0x20);
                OBJ* h2c = SKL_ObjGetByChannel_C((SKL*)mdf, 0x2c);
                vector v74;
                OBJ_HorizonGet_C(h20, &v74);
                vector v68;
                OBJ_HorizonGet_C(h2c, &v68);
                vector v50;
                OBJ_PosGet_C(m_obj, &v50);
                vector v5c = m_vars->v5b4 - v50;
                vector v44;
                MTH_VecNormalize_C(&v5c, &v44);
                v5c = v44;
                OBJ* h0f = SKL_ObjGetByChannel_C((SKL*)mdf, 0xf);
                vector v2c(0.0f, 0.0f, 1.0f);
                vector v38;
                OBJ_SightGet_C(h0f, &v38);
                float ang = MTH_VecAngle_C(&v38, &v5c, &v2c);
                if (ang <= 0.600000024f && ang >= -2.5999999f) {
                    v74 = v5c;
                }
                vector v20;
                MTH_VecBlend_C(&m_vars->horiz1dd8, &v74, 0.200000003f, &v20);
                m_vars->horiz1dd8 = v20;
                vector v14;
                OBJ_BankingGet_C(h20, &v14);
                OBJ_HorizonSet_C(h20, &m_vars->horiz1dd8, &v14);
                vector v8;
                OBJ_BankingGet_C(h2c, &v8);
                OBJ_HorizonSet_C(h2c, &m_vars->horiz1dd8, &v8);
            }
        }
    }
}

// Enemy_SetEnemyLookAt__14RS2_Enemy_libsF6object
void RS2_Enemy_libs::Enemy_SetEnemyLookAt(object o) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* obj = (OBJ*)o.m_handle;
    if (obj != SCR_ObjMe_C()) {
        RS2_Enemy_libs* e = (RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(obj, 0, 0));
        if (0.699999988f + m_vars->f5c0 >= e->Enemy_GetDistTargetLocation()) {
            e = (RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(obj, 0, 0));
            if (e->Enemy_GetLastDamageTypeRecorded() != 2) {
                e = (RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(obj, 0, 0));
                if (e->Enemy_GetLastDamageTypeRecorded() != 13) {
                    m_vars->flag1dcc = (long)o.m_handle;
                    m_vars->timer1dd0 = MTH_FloatRand_C(1.0f, 2.0f);
                }
            }
        }
    }
}

// Enemy_UpdateEnemyLookAt__14RS2_Enemy_libsFv
// NONMATCHING: 99.1% operand order of the track-id compares
void RS2_Enemy_libs::Enemy_UpdateEnemyLookAt() {
    unsigned long* lbl = lbl_1_bss_100;
    SCR2CPP_Context ctx(m_scr);
    if (m_vars->flag1dcc != 0 && m_vars->timer1dd0 > 0.0f && !(SCR_TrackGet_C(1) == lbl[2]) &&
        !(SCR_TrackGet_C(1) == lbl[0]) && !(SCR_TrackGet_C(1) == lbl[1])) {
        float dt = TIME_GetDT_C();
        m_vars->timer1dd0 = m_vars->timer1dd0 - dt;
    } else {
        m_vars->timer1dd0 = 0.0f;
        m_vars->flag1dcc = 0;
    }
}

// Enemy_UpdateLookAt__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateLookAt() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_UpdateHeadLookAt();
    Enemy_UpdateGunLookAt();
    Enemy_UpdateEnemyLookAt();
}

// NONMATCHING: 95.6% stack frame layout of the temporary vectors (frame 0xA0 vs 0x90)
void RS2_Enemy_libs::Enemy_MoveToPosition(vector target) {
    SCR2CPP_Context ctx(m_scr);
    vector objPos;
    OBJ_PosGet_C(m_obj, &objPos);
    vector d = target - objPos;
    d.z = 0.0f;
    if (MTH_VecNullEpsilon_C(&d) != 0) {
        m_vars->fa20 = 0;
        return;
    }
    float len = MTH_VecNorm_C(&d);
    if (m_vars->f2b90 != 0) {
        if (len <= 0.200000003f) {
            m_vars->fa20 = 0;
            Enemy_StopCurrentAction();
            return;
        }
    }
    vector n38;
    MTH_VecNormalize_C(&d, &n38);
    m_vars->pos16b8 = n38;
    vector v2c = m_vars->pos16b8;
    Enemy_SetMoveSight(v2c);
    Enemy_SetNavigationState();
    if (m_vars->fa20 == 0) {
        Enemy_StopCurrentAction();
        return;
    }
    MDF* mdf = OBJ_MDFGet_C(m_obj, 0x15, 0);
    if (MDF_IsApply_C(mdf)) {
        float f31 = 0.0f;
        vector v44;
        if (m_vars->f448 != 0) {
            f31 = 10.0f;
        } else {
            if (m_vars->act18 != 0) {
                if (ACT_CurGet_C(m_vars->act18) >= 0) {
                    vector v14;
                    ACT_MBMoveGet_C(m_vars->act18, &v14);
                    vector v20;
                    MTH_VecLocalToGlobal_C(m_obj, &v14, &v20);
                    v44 = v20;
                    if (MTH_VecNullEpsilon_C(&v44) == 0) {
                        float n = MTH_VecNorm_C(&v44);
                        f31 = n / TIME_GetDT_C();
                    }
                }
            }
        }
        f31 = f31 * m_vars->fa3c;
        vector t8 = m_vars->pos16b8 * f31;
        v44 = t8;
        m_vars->v1f50 = v44;
    }
    Enemy_PlayAnimMove();
    float dt = TIME_GetDT_C();
    m_vars->f55c = m_vars->f55c - dt;
}

// Enemy_ProcessMove__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessMove() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_ManageNavigation() == 0) {
        Enemy_SetRotationToTarget();
    }
}

// Enemy_ProcessMove_Default__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessMove_Default() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ProcessMove();
    if (m_vars->f5e0 < m_vars->fa74) {
        Enemy_GoalUpdate();
    }
}

// Enemy_UpdateAttackSlowMotion__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateAttackSlowMotion() {
    SCR2CPP_Context ctx(m_scr);
    m_vars->f1f3c = 1.0f;
    if (m_statics->curve2fb0 != 0) {
        unsigned long tr = SCR_TrackGet_C(1);
        if (tr == lbl_1_bss_100[0]) {
            float f31 = 0.0f;
            float f30 = f31;
            long flag = 0;
            if (m_statics->f2ef4 != -1) {
                if (m_statics->f2ef4 == ACT_CurGet_C(m_vars->act18)) {
                    float it = ACT_ItemCurTimeGet_C(m_vars->act18);
                    float t = f31 + it;
                    flag = 1;
                    f31 = f31 + t;
                }
                f30 = f30 + ACT_ActionDurationGet_C(m_vars->act18, m_statics->f2ef4, 0);
            }
            if (m_statics->f2f04 != -1) {
                if (m_statics->f2f04 == ACT_CurGet_C(m_vars->act18)) {
                    float it = ACT_ItemCurTimeGet_C(m_vars->act18);
                    float t = f30 + it;
                    flag = 1;
                    f31 = f31 + t;
                }
                f30 = f30 + ACT_ActionDurationGet_C(m_vars->act18, m_statics->f2f04, 0);
            }
            if (flag == 1) {
                float c = MTH_FloatCurve_C(m_statics->curve2fb0, f31 / f30);
                m_vars->f1f3c = 1.0f - c * m_statics->f2fb4;
                ACT_CurPlaySpeedSet_C(m_vars->act18, m_vars->f1f3c);
            }
        }
    }
}

// Enemy_GRID_ValidatePosition__14RS2_Enemy_libsFlR6vector
// NONMATCHING: 91.7% register allocation of the grid search loop
long RS2_Enemy_libs::Enemy_GRID_ValidatePosition(long n, vector& pos) {
    SCR2CPP_Context ctx(m_scr);
    long res = 0;
    vector base = pos;
    GRI* grid = GRID_GetBestGrid_C(&pos);
    if (grid != 0) {
        vector p;
        GRID_PosGet_C(grid, &pos, &p);
        base = p;
    }
    long capa = GRID_CapaGet_C(&base);
    long i = -1;
    long j = 1;
    long state = 0;
    long step = 1;
    long done = 0;
    while (capa > 0 && done == 0) {
        vector off((float)i, (float)j, 0.0f);
        vector v2c;
        v2c = off;
        vector v8 = base + v2c;
        v2c = v8;
        if (GRID_GetBestGrid_C(&v2c) != 0) {
            capa = GRID_CapaGet_C(&v2c);
            if (capa <= 0) {
                pos = v2c;
                break;
            }
        }
        if (state == 0) {
            i = i + 1;
            if (i == step) {
                state = 1;
            }
        } else if (state == 1) {
            j = j - 1;
            if (j == -step) {
                state = 2;
            }
        } else if (state == 2) {
            i = i - 1;
            if (i == -step) {
                state = 3;
            }
        } else {
            j = j + 1;
            if (j == step) {
                state = 0;
                if (step >= n) {
                    done = 1;
                }
                step = step + 1;
                j = step;
                i = -step;
            }
        }
    }
    if (capa <= 0) {
        res = 1;
    }
    return res;
}

// Enemy_SetMoverTranslation__14RS2_Enemy_libsF6vector
void RS2_Enemy_libs::Enemy_SetMoverTranslation(vector v) {
    SCR2CPP_Context ctx(m_scr);
    m_vars->pos1d8c = v;
}

// Enemy_ApplyMoverTranslation__14RS2_Enemy_libsFv
// NONMATCHING: 99.6% stack slot order of the position temporaries
void RS2_Enemy_libs::Enemy_ApplyMoverTranslation() {
    SCR2CPP_Context ctx(m_scr);
    vector cur;
    OBJ_PosGet_C(m_obj, &cur);
    vector np = cur + m_vars->pos1d8c;
    OBJ_PosSetCut_C(m_obj, &np);
    m_vars->pos1d8c = vector(0.0f, 0.0f, 0.0f);
}

// Enemy_SetEnemyGround__14RS2_Enemy_libsFf
void RS2_Enemy_libs::Enemy_SetEnemyGround(float g) {
    SCR2CPP_Context ctx(m_scr);
    m_vars->f1e58 = g;
}

// Enemy_Move_StaticInit__14RS2_Enemy_libsFv
// NONMATCHING: 63% register allocation of the lbl_1_bss_100 pointer setup
void RS2_Enemy_libs::Enemy_Move_StaticInit() {
    unsigned long* p = lbl_1_bss_100;
    unsigned long base = 0x0b300000;
    unsigned long k = LOA_pt_KeySearchRealAddress(base + 0x3714, 0);
    p[2] = k;
    k = LOA_pt_KeySearchRealAddress(base + 0x3712, 0);
    p[1] = k;
    k = LOA_pt_KeySearchRealAddress(base + 0x4ece, 0);
    p[0] = k;
}

// Enemy_Move_Init__14RS2_Enemy_libsFP3SCR
long RS2_Enemy_libs::Enemy_Move_Init(SCR* scr) {
    return 0;
}

// Enemy_StartAction__14RS2_Enemy_libsFP16SCR_tt_Function_
void RS2_Enemy_libs::Enemy_StartAction(SCR_tt_Function_* fn) {
    SCR2CPP_Context ctx(m_scr);
    m_vars->f388 = (long)fn;
    m_vars->f38c = 0;
    m_vars->f16d8 = -1;
    m_vars->f16dc = -1;
    SCR_TrackChange_C(1, fn);
}

// Enemy_StopCurrentAction__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_StopCurrentAction() {
    SCR2CPP_Context ctx(m_scr);
    m_vars->f38c = 1;
    m_vars->fa20 = 0;
    if (m_vars->state20 != 4) {
        m_vars->v5e4 = vector(0.0f, 0.0f, 0.0f);
    }
    unsigned long tr = SCR_TrackGet_C(1);
    if (tr == lbl_1_bss_120) {
        m_vars->f874 = m_vars->f870;
        Enemy_Sfx_MovingAttackSmoke_SetActivity(2);
    }
    if (m_vars->f16d8 > 0) {
        ACT_MixOff_C(m_vars->act18, m_vars->f16d8);
        m_vars->f16d8 = -1;
        m_vars->f16dc = -1;
    }
    m_vars->fa7c = -1;
    m_vars->f23c = 1;
    m_vars->f8dc = 0;
    SCR_TrackStop_C(1);
}

// Enemy_IsCurrentActionFinished__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsCurrentActionFinished() {
    SCR2CPP_Context ctx(m_scr);
    return m_vars->f38c;
}

// Enemy_ChangeCurrentTrack__14RS2_Enemy_libsFP16SCR_tt_Function_
void RS2_Enemy_libs::Enemy_ChangeCurrentTrack(SCR_tt_Function_* fn) {
    SCR2CPP_Context ctx(m_scr);
    if (m_vars->state20 == 0x1a && (unsigned long)fn != lbl_1_bss_16C) {
        return;
    }
    SCR_TrackChange_C(2, fn);
    Enemy_StopCurrentAction();
}

// Enemy_ChangeStateSettings__14RS2_Enemy_libsFll
void RS2_Enemy_libs::Enemy_ChangeStateSettings(long newState, long p2) {
    SCR2CPP_Context ctx(m_scr);
    if (newState == m_vars->state20) {
        return;
    }
    if (m_vars->state20 == 0x1a && newState != 2) {
        return;
    }
    m_vars->f1a38 = 1;
    m_vars->f24 = m_vars->state20;
    m_vars->state20 = newState;
    m_vars->fa0c = p2;
    m_statics->f2e94 = 0.0f;
    m_statics->f2e20 = 0;
    switch (m_vars->f24) {
    case 7:
        m_vars->v5e4 = vector(0.0f, 0.0f, 0.0f);
        m_vars->v5c4 = vector(0.0f, 0.0f, 0.0f);
        break;
    case 1:
        if (Enemy_IsActionSlash()) {
            Enemy_Sfx_AttackJump(0);
            Enemy_Sfx_StrongGuardBreakerBuildUp(0);
            Enemy_Sfx_AttackBuildUp(0);
            Enemy_EndRafale();
        }
        if (m_vars->f9d0 == 2) {
            Enemy_SetGrenadeState(1);
        }
        break;
    case 0x11: {
        void* u = SCR_go_GetUniverseInit();
        SCR* s = *(SCR**)((char*)u + 0x13e6c);
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(s))->PawnPlr_NotifyLiftFinished();
        break;
    }
    }
    switch (m_vars->state20) {
    case 8:
    case 0xf:
        m_vars->v5e4 = vector(0.0f, 0.0f, 0.0f);
        m_vars->v5c4 = vector(0.0f, 0.0f, 0.0f);
    case 1:
        m_vars->f898 = 0;
        break;
    case 0x10:
        Enemy_ProcessWait_Enter();
        break;
    case 5:
        if (Enemy_GetEntryType() == 3) {
            Enemy_Sfx_Spawn();
        }
        break;
    }
}

// Enemy_OnExitState_Impact__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_OnExitState_Impact() {
    SCR2CPP_Context ctx(m_scr);

}

// Enemy_OnExitState_Attack__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_OnExitState_Attack() {
    SCR2CPP_Context ctx(m_scr);

}

// Enemy_GotoState_Attack__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_Attack() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x1, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_190);
}

// Enemy_GotoState_Buff__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_Buff() {
    SCR2CPP_Context ctx(m_scr);

}

// Enemy_GotoState_RestoreArmour__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_RestoreArmour() {
    SCR2CPP_Context ctx(m_scr);

}

// Enemy_GotoState_Buffed__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_Buffed() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x25, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_124);
}

// Enemy_GotoState_ComboProject__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_ComboProject() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x19, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_160);
}

// Enemy_GotoState_FinishKillSynchro__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_FinishKillSynchro() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x1a, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_16C);
}

// Enemy_GotoState_Grab__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_Grab() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x2e, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_140);
}

// Enemy_GotoState_Death__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_Death() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x2, 0x0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_164);
}

// Enemy_GotoState_DeathLift__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_DeathLift() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x13, 0x0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_158);
}

// Enemy_GotoState_DeathFall__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_DeathFall() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x2, 0x0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_118);
}

// Enemy_GotoState_Dodge__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_Dodge() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x4, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_194);
}

// Enemy_GotoState_DodgeDash__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_DodgeDash() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x1f, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_11C);
}

// Enemy_GotoState_DodgeEnemy__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_DodgeEnemy() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x2d, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_1BC);
}

// Enemy_GotoState_DodgeSlash__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_DodgeSlash() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x20, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_170);
}

// Enemy_GotoState_DodgeBullet__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_DodgeBullet() {
    SCR2CPP_Context ctx(m_scr);
    m_vars->f1724 = 0.0f;
    m_vars->f172c = 0.0f;
    Enemy_ChangeStateSettings(0x23, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_128);
}

// Enemy_GotoState_Enter__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_Enter() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x5, 0x0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_12C);
}

// Enemy_GotoState_GetUp__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_GetUp() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x6, 0x0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_1A8);
}

// Enemy_GotoState_Falling__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_Falling() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x15, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_168);
}

// Enemy_GotoState_Idle__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_Idle() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x7, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_18C);
}

// Enemy_GotoState_Impact__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_Impact() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x8, 0x1);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_198);
}

// Enemy_GotoState_ImpactLift__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_ImpactLift() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x12, 0x0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_144);
}

// Enemy_GotoState_ImpactShockWave__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_ImpactShockWave() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x26, 0x0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_19C);
}

// Enemy_GotoState_ImpactEarthquake__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_GotoState_ImpactEarthquake() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ChangeStateSettings(0x28, 0x0);
    Enemy_ChangeCurrentTrack((SCR_tt_Function_*)lbl_1_bss_1AC);
}
