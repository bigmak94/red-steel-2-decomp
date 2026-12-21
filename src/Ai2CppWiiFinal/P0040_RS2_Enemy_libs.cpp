#pragma pool_data on
#pragma merge_float_consts on
#include "ai2cpp/interfaces.h"
#include "ai2cpp/damage.h"
struct MDF;
struct MTH_tt_Matrix44 {
    float m[12];
    vector pos;
    float w;
    MTH_tt_Matrix44& operator=(const MTH_tt_Matrix44& o);
};
long OBJ_CustomBitsGet_C(OBJ* o);
void OBJ_RotationGetM44_C(OBJ* o, MTH_tt_Matrix44* m);

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

void* SCR_go_GetUniverseInit();
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
vector operator*(const vector& v, float f);
void* SCR_go_GetNativeObject(SCR* scr);
OBJ* SCR_ObjMe_C();
float TIME_Get_C();
void* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long k);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
void MTH_VecNormalize_C(MTH_tt_Vector3* in, MTH_tt_Vector3* out);
void MTH_VecGlobalToLocal_C(OBJ* o, MTH_tt_Vector3* g, MTH_tt_Vector3* l);
// This unit's .bss (shared with P0037-P0039, one original translation unit), in address order.
// The objects are constructed by the unit's static initializer (fn_1_426FC).
unsigned long lbl_1_bss_1F0;
unsigned long lbl_1_bss_1F4;
object lbl_1_bss_1F8;
object lbl_1_bss_1FC;
unsigned long lbl_1_bss_200;
unsigned long lbl_1_bss_204;
unsigned long lbl_1_bss_208;
unsigned long lbl_1_bss_20C;
object lbl_1_bss_210;
object lbl_1_bss_214;
unsigned long lbl_1_bss_218;
unsigned long lbl_1_bss_21C;
#define lbl_1_bss_214 (*(OBJ**)&lbl_1_bss_214)
class RS2_Pawn_Player_libs {
public:
    void* PawnPlr_GetController();
};
class RS2_Actor_Enhanced_libs {
public:
    void Actor_TakeDamage(S_DamageContext);
};
class RS2_StatManager_libs {
public:
    void StatManager_NotifyHiddenMove(object o, long a, long b);
    void StatManager_NotifyBasicInput(object o, long a, long b);
    void StatManager_NotifySpecialPower(object o, long a, long b);
    void StatManager_NotifyBanalDead(object o);
    void StatManager_ResetFinishKillChain();
};
class RS2_Targetting_Manager_libs {
public:
    object TgtMgr_GetLockTarget();
};
struct DYN;
long DYN_HasGroundReport_C(DYN* d);
long DYN_HasWallReport_C(DYN* d);
MDF* DYN_ReportGetI_C(DYN* d, long a, long b, long c);
long SCR_IsModel_C(SCR* s, unsigned long k);
class RS2_Breakable_libs {
public:
    long Breakable_DestroyWithLift();
};
class RS2_Breakable_Fake_libs {
public:
    void Breakable_Fake_Destroy();
};
class RS2_Hud_libs {

public:
    void Hud_EnemyHitGiven();
    void Hud_EnemyAlertLife(long a);
    void Hud_UpdateEnemyLifeDisplay(float f, long l);
    void Hud_UpdateEnemyArmorDisplay(long a, long b);
};
float MTH_FloatRand_C(float a, float b);
void OBJ_BankingSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* p);
void MATANIM_SetFloat2_C(long h, long a, long b, float x, float y);
struct VIS;
struct SKL;
struct S_PawnComponent {
    object o00; object o04; long f08; long f0C; long f10; long f14;
    long f18; long f1C; vector v20;
};
object Global_DuplicateInMyWorld(SCR* scr, object a, object b, object c);
long SKL_ObjGetByChannel_C(SKL* skl, long ch);
VIS* MATANIM_CreateInstanceAnim_C(VIS* v, long a);
extern OBJ* lbl_1_bss_220;
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* out);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
void MTH_VecRotate_C(MTH_tt_Vector3* dst, float ang, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
void MATANIM_SUBTEX_SetFloat_C(long h, long a, long b, long c, float f);
void MATANIM_SUBTEX_SetFloat2_C(long h, long a, long b, long c, float f, float g);
void MATANIM_SUBTEX_Reinit_C(long h, long a, long b, long c);
class RS2_Pawn_libs {
public:
    void Pawn_Component_Add(S_PawnComponent c);
};
long MTH_IntRand_C(long a, long b);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_HorizonGet_C(OBJ* obj, MTH_tt_Vector3* out);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
OBJ* MDF_OwnerGet_C(MDF* m);
class RS2_PlayerController_libs {
public:
    MDF* PC_GetCamera();
    long PC_GetCurrentHiddenMoveID();
    void PC_NotifyHit(long a, object o);
};

class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsNewAttackLaunchingMustBeAvoided();
    long EnemyManager_AllowEnemyToSlash(object o);
    void EnemyManager_SetMostDangerousEnemy(object o);
    void EnemyManager_SetLastEnemyImpacted(object o);
    void EnemyManager_OS_NotifyAction(object o, long a);
};

struct SCR_tt_Trigger_;
struct S_DamageContext;
struct S_FightEvent;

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
    virtual long Enemy_ShouldTakeCover();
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
    virtual long Enemy_IsInCriticalState();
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
    virtual long Enemy_IsLastImpactCloseShootGun();
    virtual long Enemy_IsLastDamageInForceImpactReactionWhileTurning();
    virtual long Enemy_IsLastDamageInForceImpactReaction();
    virtual long Enemy_ShouldImpactMixAnimOnly();
    virtual long Enemy_ShouldBeLifted();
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
    virtual float Enemy_GetImpactEffectDuration();
    virtual long Enemy_CanBeProjectedToStanceLying();
    virtual long Enemy_CanBeProjectedToStanceKneeling();
    virtual long Enemy_CanBeProjectedToStanceStanding();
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
    long Enemy_GetNbImpactDirInHistory(long, long);
    void Enemy_UpdateLiftFallDyn(vector);
    void Enemy_UpdateLifeHud();
    long Enemy_ComputeAttackerQuadrant(object);
    static void Enemy_BehaviourImpact_StaticInit();
    static long Enemy_BehaviourImpact_Init(SCR*);
    void Enemy_Sfx_MovingAttackSmoke_SetActivity(long);
    void Enemy_PlaySound(long);
    void Enemy_ErrorString(char*);
    long Enemy_IsHeavy();
    void Enemy_AnimMixType_Add(long);
    void Enemy_ResetAttack();
    void Enemy_HandleFKTuto();
    long Enemy_IsLifted();

    void Enemy_Sfx_Initialize();
    void Enemy_Sfx_Shadow_UpdatePosAndDir();
    void Enemy_Sfx_Shadow_UpdateMatOptimized();
    void Enemy_Sfx_Shadow_UpdateMatFromHelper(long);
    long Enemy_IsAttackDistanceOK();
    long Enemy_IsMyTargetIsSlashing();
    long Enemy_ShouldSlash();
};


// Enemy_ProcessImpactEffect__14RS2_Enemy_libsFl
void RS2_Enemy_libs::Enemy_ProcessImpactEffect(long eff) {
    SCR2CPP_Context ctx(m_scr);
    if (eff == 0 || FLD(long, FLD(void*, this, 0x78), 0x628) != -1) {
        FLD(long, FLD(void*, this, 0x78), 0x1f20) = 0;
        Enemy_GotoState_Impact();
        return;
    }
    if ((unsigned long)(eff - 3) <= 1) {
        if (Enemy_CanBeProjectedToStanceLying() == 0) {
            eff = 2;
        }
    }
    if (eff == 2) {
        if (Enemy_CanBeProjectedToStanceKneeling() == 0) {
            eff = 0;
        }
    } else if (eff == 1) {
        if (Enemy_CanBeProjectedToStanceStanding() == 0) {
            eff = 0;
        }
    }
    FLD(long, FLD(void*, this, 0x78), 0x1f20) = eff;
    FLD(float, FLD(void*, this, 0x78), 0x1f1c) = 0.0f;
    if (FLD(long, FLD(void*, this, 0x78), 0x1f20) != 0) {
        void* s = FLD(void*, this, 0x78);
        void* vars = FLD(void*, this, 0x7c);
        FLD(long, s, 0x1ea8) = FLD(long, vars, 0x98);
        FLD(long, s, 0x1eac) = FLD(long, vars, 0x9c);
        FLD(long, s, 0x1eb0) = FLD(long, vars, 0xa0);
        FLD(long, s, 0x1eb4) = FLD(long, vars, 0xa4);
        FLD(long, s, 0x1eb8) = FLD(long, vars, 0xa8);
        FLD(long, s, 0x1ebc) = FLD(long, vars, 0xac);
        FLD(long, s, 0x1ec0) = FLD(long, vars, 0xb0);
        FLD(long, s, 0x1ec4) = FLD(long, vars, 0xb4);
        FLD(long, s, 0x1ec8) = FLD(long, vars, 0xb8);
        FLD(long, s, 0x1ecc) = FLD(long, vars, 0xbc);
        FLD(long, s, 0x1ed0) = FLD(long, vars, 0xc0);
        FLD(long, s, 0x1ed4) = FLD(long, vars, 0xc4);
        FLD(float, s, 0x1ed8) = FLD(float, vars, 0xc8);
        FLD(float, s, 0x1edc) = FLD(float, vars, 0xcc);
        FLD(float, s, 0x1ee0) = FLD(float, vars, 0xd0);
        FLD(float, s, 0x1ee4) = FLD(float, vars, 0xd4);
        *(vector*)((char*)s + 0x1ee8) = *(vector*)((char*)vars + 0xd8);
        *(vector*)((char*)s + 0x1ef4) = *(vector*)((char*)vars + 0xe4);
        *(vector*)((char*)s + 0x1f00) = *(vector*)((char*)vars + 0xf0);
        FLD(float, s, 0x1f0c) = FLD(float, vars, 0xfc);
        FLD(long, s, 0x1f10) = FLD(long, vars, 0x100);
        FLD(long, s, 0x1f14) = FLD(long, vars, 0x104);
        FLD(long, s, 0x1f18) = FLD(long, vars, 0x108);
        FLD(float, FLD(void*, this, 0x78), 0x1f1c) = Enemy_GetImpactEffectDuration();
        FLD(long, FLD(void*, this, 0x7c), 0xB14C) = 0;
        FLD(long, FLD(void*, this, 0x7c), 0xB150) = 0;
    }
    long st = FLD(long, FLD(void*, this, 0x78), 0x1f20);
    if ((unsigned long)(st - 2) <= 3) goto TAIL_A;
    if (st == 1) goto TAIL_B;
    goto TAIL_C;
TAIL_A:
    Enemy_GotoState_ProjectOnGround();
    goto TAIL_END;
TAIL_B:
    Enemy_GotoState_Impact();
    goto TAIL_END;
TAIL_C:
    FLD(float, FLD(void*, this, 0x78), 0x1f1c) = 0.0f;
    Enemy_GotoState_Impact();
TAIL_END:
    ;
}

// Enemy_ProcessImpactReaction__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessImpactReaction() {
    SCR2CPP_Context ctx(m_scr);
    long act = 0;
    if (FLD(long, FLD(void*, this, 0x78), 0x20) != 8) {
        FLD(float, FLD(void*, this, 0x78), 0x1ea0) = 0.0f;
        FLD(float, FLD(void*, this, 0x78), 0x1ea4) = 0.0f;
    }
    void* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)&FLD(void*, FLD(void*, this, 0x7c), 0x98), lbl_1_bss_21C);
    switch (FLD(long, FLD(void*, this, 0x7c), 0xa0)) {
    case 0:
    case 3:
    case 5:
    case 7:
    case 8:
    case 9:
    case 12:
    case 14:
    case 15:
        break;
    case 6:
        if (FLD(long, FLD(void*, this, 0x78), 0x20) == 0xa) {
            return;
        }
        break;
    case 1:
    case 16:
        switch (FLD(long, FLD(void*, this, 0x7c), 0xb0)) {
        case 1:
        case 2:
            if (FLD(float, FLD(void*, this, 0x78), 0x1ea4) <= 10.0f) {
                FLD(float, FLD(void*, this, 0x78), 0x1ea4) = 10.0f;
                if (FLD(float, FLD(void*, this, 0x78), 0x1ea0) < FLD(float, FLD(void*, this, 0x78), 0x1e98)) {
                    FLD(float, FLD(void*, this, 0x78), 0x1ea0) = FLD(float, FLD(void*, this, 0x78), 0x1ea0) + FLD(float, FLD(void*, this, 0x78), 0x1ea4);
                }
            }
            break;
        case 4:
            if (FLD(float, FLD(void*, this, 0x78), 0x1ea4) <= 30.0f) {
                FLD(float, FLD(void*, this, 0x78), 0x1ea4) = 30.0f;
                FLD(float, FLD(void*, this, 0x78), 0x1ea0) = FLD(float, FLD(void*, this, 0x78), 0x1ea0) + FLD(float, FLD(void*, this, 0x78), 0x1ea4);
            }
            if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 0x10 && mod != 0) {
                Enemy_PlaySound(0x23);
            }
            break;
        }
        if (Enemy_IsAnimStanceJumping() != 0 || Enemy_IsLifted() != 0) {
            if (FLD(long, FLD(void*, this, 0x78), 0x618) > 0 || FLD(long, FLD(void*, this, 0x7c), 0xb0) < 4) {
                FLD(long, FLD(void*, this, 0x7c), 0xa0) = 1;
                FLD(long, FLD(void*, this, 0x7c), 0xac) = 4;
            } else {
                act = 3;
            }
            FLD(long, FLD(void*, this, 0x7c), 0xb0) = 4;
        }
        break;
    case 2:
    case 13:
        if (Enemy_IsAnimStanceJumping() != 0 || Enemy_IsLastImpactCloseShootGun() != 0 || Enemy_IsLifted() != 0) {
            if (FLD(long, FLD(void*, this, 0x78), 0x618) > 0) {
                FLD(long, FLD(void*, this, 0x7c), 0xa0) = 1;
                FLD(long, FLD(void*, this, 0x7c), 0xac) = 4;
            } else {
                act = 3;
            }
            FLD(long, FLD(void*, this, 0x7c), 0xb0) = 4;
            break;
        }
        if (FLD(long, FLD(void*, this, 0x78), 0x29c) == 4 && FLD(long, FLD(void*, this, 0x78), 0x618) == 0) {
            act = 2;
            break;
        }
        if (FLD(long, FLD(void*, this, 0x78), 0x29c) == 1 && FLD(long, FLD(void*, this, 0x78), 0x618) == 0) {
            act = 1;
            break;
        }
        if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 0xd) {
            act = 1;
        }
        break;
    case 10:
        if (FLD(long, FLD(void*, this, 0x7c), 0x2d6c) != 0) {
            Enemy_GotoState_ImpactShockWave();
            return;
        }
        break;
    case 11:
        if (FLD(long, FLD(void*, this, 0x78), 0x20) == 0xa || FLD(long, FLD(void*, this, 0x78), 0x20) == 0xd) {
            goto RET11;
        }
        if (FLD(long, FLD(void*, this, 0x7c), 0x2df0) == 0) {
            if (FLD(long, FLD(void*, this, 0x7c), 0xb0) < 4) {
                act = 2;
            } else {
                act = 3;
            }
        }
        break;
    RET11:
        return;
    case 4:
        if (FLD(long, FLD(void*, this, 0x7c), 0xb0) == 5) {
            FLD(long, FLD(void*, this, 0x7c), 0xb0) = 4;
            act = 3;
        } else {
            FLD(long, FLD(void*, this, 0x7c), 0xb0) = 4;
        }
        break;
    default:
        break;
    }
    if (FLD(float, FLD(void*, this, 0x78), 0x1ea0) >= FLD(float, FLD(void*, this, 0x78), 0x1e9c)) {
        FLD(long, FLD(void*, this, 0x7c), 0xb0) = 4;
        act = 3;
        object me;
        me.m_handle = SCR_ObjMe_C();
        ((RS2_StatManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_214, 0, 0)))->StatManager_NotifyBasicInput(me, 0, 1);
    } else if (FLD(float, FLD(void*, this, 0x78), 0x1ea0) >= FLD(float, FLD(void*, this, 0x78), 0x1e98)) {
        FLD(long, FLD(void*, this, 0x7c), 0xb0) = 4;
    }
    Enemy_ProcessImpactEffect(act);
}

struct ObjFromHandleHM : object { ObjFromHandleHM(void* h) { m_handle = h; } };
inline object ObjMeHM() { return ObjFromHandleHM(SCR_ObjMe_C()); }

// Enemy_ProcessHiddenMoveReaction__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessHiddenMoveReaction() {
    SCR2CPP_Context ctx(m_scr);
    long act = 0;
    void* vars = FLD(void*, this, 0x7c);
    switch (FLD(long, vars, 0xc4)) {
    case 2:
        act = 3;
        break;
    case 3:
        act = 2;
        break;
    case 1:
        act = 1;
        break;
    case 4:
        act = 5;
        break;
    }
    void* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)&FLD(void*, vars, 0x98), lbl_1_bss_21C);
    if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 0x10 && mod != 0) {
        Enemy_PlaySound(0x23);
    }
    if (act != 0) {
        if (Enemy_IsLastImpactCloseShootGun() != 0 || Enemy_IsAnimStanceJumping() != 0) {
            act = 3;
        }
    }
    Enemy_ProcessImpactEffect(act);
    if (mod != 0) {
        long hasHidden = FLD(long, FLD(void*, this, 0x78), 0x1f20) != 0;
        long hid = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mod))->PawnPlr_GetController()))->PC_GetCurrentHiddenMoveID();
        ((RS2_StatManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_214, 0, 0)))->StatManager_NotifyHiddenMove(ObjMeHM(), hid, hasHidden);
    }
}

// Enemy_GetImpactMixFactor__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetImpactMixFactor() {
    SCR2CPP_Context ctx(m_scr);
    float f;
    if (FLD(long, FLD(void*, this, 0x78), 0x9fc) == 3) {
        f = MTH_FloatRand_C(0.5f, 0.7f);
    } else {
        f = MTH_FloatRand_C(0.3f, 0.5f);
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0xb0) >= 4) {
        f += 0.3f;
    }

    return f;
}

inline float IM_HorizonDot(MTH_tt_Vector3* b, OBJ* o) { vector r; OBJ_HorizonGet_C(o, &r); return MTH_VecDotProduct_C(&r, b); }

// Enemy_ProcessImpactMix__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessImpactMix() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x1f20) == 3 && FLD(long, FLD(void*, this, 0x78), 0x20) == 0xa) {
        FLD(long, FLD(void*, this, 0x78), 0x9fc) = 3;
    } else if (FLD(long, FLD(void*, this, 0x78), 0x1f20) == 4 && FLD(long, FLD(void*, this, 0x78), 0x20) == 0xa) {
        FLD(long, FLD(void*, this, 0x78), 0x9fc) = 4;
    } else if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 1) {
        if (IM_HorizonDot((MTH_tt_Vector3*)((char*)FLD(void*, this, 0x7c) + 0xe4),
                MDF_OwnerGet_C(((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e70)))->PC_GetCamera())) > 0.0f) {
            FLD(long, FLD(void*, this, 0x78), 0x9fc) = 1;
        } else {
            FLD(long, FLD(void*, this, 0x78), 0x9fc) = 2;
        }
    } else if (FLD(long, FLD(void*, this, 0x78), 0x9fc) != 0) {
        if (FLD(long, FLD(void*, this, 0x78), 0x9fc) == 1) {
            FLD(long, FLD(void*, this, 0x78), 0x9fc) = 2;
        } else if (FLD(long, FLD(void*, this, 0x78), 0x9fc) == 2) {
            FLD(long, FLD(void*, this, 0x78), 0x9fc) = 1;
        } else {
            FLD(long, FLD(void*, this, 0x78), 0x9fc) = (MTH_IntRand_C(0, 2) > 0) + 1;
        }
    } else {
        switch (FLD(long, FLD(void*, this, 0x7c), 0x104)) {
        case 3:
        case 4:
        case 7:
        case 8:
            FLD(long, FLD(void*, this, 0x78), 0x9fc) = 1;
            break;
        case 1:
        case 2:
        case 5:
        case 6:
            FLD(long, FLD(void*, this, 0x78), 0x9fc) = 2;
            break;
        }
    }
    FLD(float, FLD(void*, this, 0x78), 0x9f0) = Enemy_GetImpactMixFactor();
}

// Enemy_IgnoreTakeDamage__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IgnoreTakeDamage() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x0) == 0) {
        return 1;
    }
    void* s = FLD(void*, this, 0x78);
    if (FLD(long, s, 0x20) == 2 || FLD(long, s, 0x20) == 0x13 || FLD(long, s, 0x20) == 0x27 || FLD(long, s, 0x20) == 0x1a) {
        return 1;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0x2e18) == 1) {
        return 1;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0x2dac) != 0) {
        if (FLD(long, s, 0x20) == 4 || FLD(long, s, 0x20) == 0x23) {
            return 1;
        }
    }
    return 0;
}

inline vector AQ_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector AQ_LocalOf(OBJ* o, const vector& v) { vector r; MTH_VecGlobalToLocal_C(o, (MTH_tt_Vector3*)&v, &r); return r; }
inline vector AQ_Normed(vector& a) { vector r; MTH_VecNormalize_C(&a, &r); return r; }

// Enemy_ComputeAttackerQuadrant__14RS2_Enemy_libsF6object
long RS2_Enemy_libs::Enemy_ComputeAttackerQuadrant(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle == 0) {
        return 0;
    }
    vector n;
    long q = 0;
    n = AQ_LocalOf(m_obj, AQ_PosOf((OBJ*)o.m_handle) - AQ_PosOf(m_obj));
    n.z = 0.0f;
    if (MTH_VecNullEpsilon_C(&n) == 0) {
        n = AQ_Normed(n);
    }
    if (n.y > 0.707000017f) {
        if (n.x > 0.0f) {
            q = 1;
        } else {
            q = 8;
        }
    } else if (n.y < -0.707000017f) {
        if (n.x > 0.0f) {
            q = 4;
        } else {
            q = 5;
        }
    } else {
        if (n.x > 0.707000017f) {
            if (n.y > 0.0f) {
                q = 2;
            } else {
                q = 3;
            }
        } else if (n.x < -0.707000017f) {
            if (n.y > 0.0f) {
                q = 7;
            } else {
                q = 6;
            }
        }
    }
    return q;
}

// Enemy_ProcessImpactLocation__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessImpactLocation() {
    SCR2CPP_Context ctx(m_scr);
    MTH_tt_Matrix44 dst;
    vector a;
    vector t;
    if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 1 || FLD(long, FLD(void*, this, 0x7c), 0xa0) == 5) {
        switch (FLD(long, FLD(void*, this, 0x78), 0x1d20)) {
        case 0:
            if (FLD(long, FLD(void*, this, 0x7c), 0xac) == 8) {
                FLD(long, FLD(void*, this, 0x78), 0x1d20) = 1;
                FLD(long, FLD(void*, this, 0x78), 0x298) = FLD(long, FLD(void*, this, 0x78), 0x2a8);
            } else {
                FLD(long, FLD(void*, this, 0x78), 0x298) = FLD(long, FLD(void*, this, 0x78), 0x2a4);
            }
            break;
        case 1:
            switch (FLD(long, FLD(void*, this, 0x7c), 0xac)) {
            case 4:
                FLD(long, FLD(void*, this, 0x78), 0x1d20) = 0;
                FLD(long, FLD(void*, this, 0x78), 0x298) = FLD(long, FLD(void*, this, 0x78), 0x2a4);
                break;
            case 8:
                FLD(long, FLD(void*, this, 0x78), 0x1d20) = 2;
                FLD(long, FLD(void*, this, 0x78), 0x298) = FLD(long, FLD(void*, this, 0x78), 0x2a8);
                break;
            default:
                FLD(long, FLD(void*, this, 0x78), 0x298) = FLD(long, FLD(void*, this, 0x78), 0x2a8);
                break;
            }
            break;
        case 2:
            if (FLD(long, FLD(void*, this, 0x7c), 0xac) == 4) {
                FLD(long, FLD(void*, this, 0x78), 0x1d20) = 1;
                FLD(long, FLD(void*, this, 0x78), 0x298) = FLD(long, FLD(void*, this, 0x78), 0x2a8);
            } else {
                FLD(long, FLD(void*, this, 0x78), 0x298) = FLD(long, FLD(void*, this, 0x78), 0x2ac);
            }
            break;
        }
        FLD(long, FLD(void*, this, 0x78), 0x1d20) = 1;
        FLD(long, FLD(void*, this, 0x78), 0x298) = FLD(long, FLD(void*, this, 0x78), 0x2a8);
    }
    FLD(long, FLD(void*, this, 0x78), 0x1cec) = FLD(long, FLD(void*, this, 0x78), 0x298);
    if (FLD(void*, FLD(void*, this, 0x78), 0x298) != 0) {
        FLD(long, FLD(void*, this, 0x78), 0x29c) = OBJ_CustomBitsGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x298));
        vector pos44;
        OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x298), &pos44);
        a = pos44;
        if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 2 || FLD(long, FLD(void*, this, 0x7c), 0xa0) == 0xd) {
            vector loc;
            vector d = *(vector*)((char*)FLD(void*, this, 0x7c) + 0xd8) - a;
            MTH_VecGlobalToLocal_C(m_obj, &d, &loc);
            t = loc;
            t.z = 0.0f;
            vector nn;
            MTH_VecNormalize_C(&t, &nn);
            t = nn;
            if (t.y > 0.707000017f) {
                if (t.x > 0.0f) {
                    FLD(long, FLD(void*, this, 0x7c), 0x104) = 1;
                } else {
                    FLD(long, FLD(void*, this, 0x7c), 0x104) = 8;
                }
            } else if (t.y < -0.707000017f) {
                if (t.x > 0.0f) {
                    FLD(long, FLD(void*, this, 0x7c), 0x104) = 4;
                } else {
                    FLD(long, FLD(void*, this, 0x7c), 0x104) = 5;
                }
            } else {
                if (t.x > 0.707000017f) {
                    if (t.y > 0.0f) {
                        FLD(long, FLD(void*, this, 0x7c), 0x104) = 2;
                    } else {
                        FLD(long, FLD(void*, this, 0x7c), 0x104) = 3;
                    }
                } else if (t.x < -0.707000017f) {
                    if (t.y > 0.0f) {
                        FLD(long, FLD(void*, this, 0x7c), 0x104) = 7;
                    } else {
                        FLD(long, FLD(void*, this, 0x7c), 0x104) = 6;
                    }
                }
            }
        }
    } else {
        FLD(long, FLD(void*, this, 0x78), 0x29c) = 2;
        vector p14;
        OBJ_PosGet_C(m_obj, &p14);
        a = p14;
        MTH_tt_Matrix44 mat;
        OBJ_RotationGetM44_C(m_obj, &mat);
        dst = mat;
    }
    if (FLD(long, FLD(void*, this, 0x7c), 0xa4) == 6) {
        FLD(long, FLD(void*, this, 0x78), 0x29c) = 2;
        vector p8;
        OBJ_PosGet_C(m_obj, &p8);
        a = p8;
        MTH_tt_Matrix44 mat2;
        OBJ_RotationGetM44_C(m_obj, &mat2);
        dst = mat2;
    }
}

// Enemy_ProcessFriendlyFireReaction__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ProcessFriendlyFireReaction() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_UpdateLiftFallDyn__14RS2_Enemy_libsF6vector
void RS2_Enemy_libs::Enemy_UpdateLiftFallDyn(vector v) {
    unsigned long* lbl = (unsigned long*)&lbl_1_bss_1F0;
    SCR2CPP_Context ctx(m_scr);
    if (MTH_VecNullEpsilon_C(&v) == 0) {
        *(vector*)((char*)FLD(void*, this, 0x78) + 0x1f44) = v;
    }
    if (DYN_HasGroundReport_C((DYN*)FLD(void*, FLD(void*, this, 0x7c), 0x2d34)) != 0) {
        MDF* rep = DYN_ReportGetI_C((DYN*)FLD(void*, FLD(void*, this, 0x7c), 0x2d34), 0, 2, 0xce);
        if (rep != 0) {
            OBJ* mdf = OBJ_MDFGet_C(MDF_OwnerGet_C(rep), 0, 0);
            if (mdf != 0) {
                if (SCR_IsModel_C((SCR*)mdf, lbl[5]) == 0) {
                    FLD(long, FLD(void*, this, 0x78), 0x1a3c) = 1;
                }
                if (SCR_IsModel_C((SCR*)mdf, lbl[0]) != 0) {
                    if (((RS2_Breakable_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Breakable_DestroyWithLift() == 0) {
                        FLD(long, FLD(void*, this, 0x78), 0x1a3c) = 1;
                    }
                } else if (SCR_IsModel_C((SCR*)mdf, lbl[7]) != 0) {
                    ((RS2_Breakable_Fake_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Breakable_Fake_Destroy();
                }
            } else {
                FLD(long, FLD(void*, this, 0x78), 0x1a3c) = 1;
            }
        }
    } else if (DYN_HasWallReport_C((DYN*)FLD(void*, FLD(void*, this, 0x7c), 0x2d34)) != 0) {
        MDF* rep = DYN_ReportGetI_C((DYN*)FLD(void*, FLD(void*, this, 0x7c), 0x2d34), 0, 1, 0xce);
        if (rep != 0) {
            OBJ* mdf = OBJ_MDFGet_C(MDF_OwnerGet_C(rep), 0, 0);
            if (mdf != 0) {
                if (SCR_IsModel_C((SCR*)mdf, lbl[0]) != 0) {
                    ((RS2_Breakable_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Breakable_DestroyWithLift();
                } else if (SCR_IsModel_C((SCR*)mdf, lbl[7]) != 0) {
                    ((RS2_Breakable_Fake_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Breakable_Fake_Destroy();
                }
            }
        }
    }
}

// Enemy_UpdateLifeHud__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_UpdateLifeHud() {
    SCR2CPP_Context ctx(m_scr);
    object lt = ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13ea4)))->TgtMgr_GetLockTarget();
    if (FLD(long, FLD(void*, this, 0x7c), 0x2de0) != 0) {
        void* h = (void*)*(volatile long*)&lt.m_handle;
        if (h == (void*)SCR_ObjMe_C() || lt.m_handle == 0) {
            goto update;
        }
        if (OBJ_GetModifier(m_scr, *(object*)&m_obj, lt, lbl_1_bss_200) != 0) {
            goto skipupd;
        }
        if (OBJ_GetModifier(m_scr, *(object*)&m_obj, lt, lbl_1_bss_218) != 0) {
            goto skipupd;
        }
update:
        {
            ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_EnemyHitGiven();
            if (FLD(long, FLD(void*, this, 0x78), 0x564) == 0) {
                if (FLD(float, FLD(void*, this, 0x78), 0x8) < 0.25f * FLD(float, FLD(void*, this, 0x78), 0x4)) {
                    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_EnemyAlertLife(1);
                    FLD(long, FLD(void*, this, 0x78), 0x564) = 1;
                }
            }
            ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_UpdateEnemyLifeDisplay(FLD(float, FLD(void*, this, 0x78), 0x8) / FLD(float, FLD(void*, this, 0x78), 0x4), FLD(long, FLD(void*, this, 0x78), 0x1c));
            ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_UpdateEnemyArmorDisplay(FLD(long, FLD(void*, this, 0x78), 0x618), FLD(long, FLD(void*, this, 0x78), 0x614));
        }
skipupd:
        ;
    }
}

// Enemy_ProcessChainCount__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_ProcessChainCount() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x7c), 0xa0) == 1) {
        FLD(long, FLD(void*, this, 0x7c), 0x2e7c) += 1;
        FLD(float, FLD(void*, this, 0x7c), 0x2e84) = 1.5f;
    }
}

OBJ* SCR_MainActorGet_C(long);
struct ObjFromHandle40 : object { ObjFromHandle40(void* h) { m_handle = h; } };
inline object ObjMe40() { return ObjFromHandle40(SCR_ObjMe_C()); }
#define EMGR40 ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))
#define STATS40 ((RS2_StatManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_214, 0, 0)))
#define TV(T, off) FLD(T, FLD(void*, this, 0x78), off)
#define TI(T, off) FLD(T, FLD(void*, this, 0x7c), off)
static char lbl_1_rodata_11DC[] = "ERROR in ENEMY TAKE DAMAGE, m_stLastDamageIn.iDir is Undefined, Check it !!!!!!!!";

// The by-value S_DamageContext argument of the base call is copied inline by the original (all words loaded,
// then stored). Reproduced with an explicit word copy and a direct call of the base method's symbol.
struct DC_POD { long w00, w04, w08, w0C, w10, w14, w18, w1C, w20, w24, w28, w2C; float f30, f34, f38, f3C; long v40, v44, v48, v4C, v50, v54, v58, v5C, v60; float f64; long w68, w6C, w70; };
extern "C" void Actor_TakeDamage__23RS2_Actor_Enhanced_libsF15S_DamageContext(void*, DC_POD*);
inline __attribute__((always_inline)) void DC_Copy(DC_POD* d, const DC_POD* sp) {
    long tw00 = sp->w00;
    long tw04 = sp->w04;
    long tw08 = sp->w08;
    long tw0C = sp->w0C;
    long tw10 = sp->w10;
    long tw14 = sp->w14;
    long tw18 = sp->w18;
    long tw1C = sp->w1C;
    long tw20 = sp->w20;
    long tw24 = sp->w24;
    long tw28 = sp->w28;
    long tw2C = sp->w2C;
    float tf30 = sp->f30;
    float tf34 = sp->f34;
    float tf38 = sp->f38;
    float tf3C = sp->f3C;
    long tv40 = sp->v40;
    long tv44 = sp->v44;
    long tv48 = sp->v48;
    long tv4C = sp->v4C;
    long tv50 = sp->v50;
    long tv54 = sp->v54;
    long tv58 = sp->v58;
    long tv5C = sp->v5C;
    long tv60 = sp->v60;
    float tf64 = sp->f64;
    long tw68 = sp->w68;
    long tw6C = sp->w6C;
    long tw70 = sp->w70;
    d->w04 = tw04;
    d->w08 = tw08;
    d->w0C = tw0C;
    d->w10 = tw10;
    d->w14 = tw14;
    d->w18 = tw18;
    d->w1C = tw1C;
    d->w20 = tw20;
    d->w24 = tw24;
    d->w28 = tw28;
    d->w2C = tw2C;
    d->f30 = tf30;
    d->f34 = tf34;
    d->f38 = tf38;
    d->f3C = tf3C;
    d->v40 = tv40;
    d->v44 = tv44;
    d->v48 = tv48;
    d->v4C = tv4C;
    d->v50 = tv50;
    d->v54 = tv54;
    d->v58 = tv58;
    d->v5C = tv5C;
    d->v60 = tv60;
    d->f64 = tf64;
    d->w68 = tw68;
    d->w6C = tw6C;
    d->w70 = tw70;
    d->w00 = tw00;
}
// keeps the out-of-line S_DamageContext copy constructor emitted in this unit like the original
void P0040_DCUse(S_DamageContext);
static void P0040_DCEmit(S_DamageContext* d) { P0040_DCUse(*d); }

// Actor_TakeDamage__14RS2_Enemy_libsF15S_DamageContext
// NONMATCHING: 95.7% register allocation: crit gets r23 instead of r31 (rotates crit/K/stop/this/dc), spill choice in the inline argument copy; logic verified
void RS2_Enemy_libs::Actor_TakeDamage(S_DamageContext dc) {
    SCR2CPP_Context ctx(m_scr);
    long stop = 0;
    long crit = Enemy_IsInCriticalState();
    void* plr;
    void* mod1;
    void* mod2;
    TV(long, 0x458) = 0;
    long basicInput = -1;
    long specialPower = -1;
    long friendlyFire = 0;
    TV(long, 0x488) = 0;
    object src;
    if (Enemy_IgnoreTakeDamage() != 0 || (OBJ*)(src = dc.o0).m_handle == SCR_ObjMe_C()) {
        if (TI(long, 0xa0) == 2) TV(float, 0x484) = TIME_Get_C();
        return;
    }
    plr = OBJ_GetModifier(m_scr, *(object*)&m_obj, src, lbl_1_bss_21C);
    mod1 = OBJ_GetModifier(m_scr, *(object*)&m_obj, src, lbl_1_bss_200);
    mod2 = OBJ_GetModifier(m_scr, *(object*)&m_obj, src, lbl_1_bss_1F4);
    if (plr != 0) {
        if (TV(float, 0x964) != dc.f3C) {
            TV(float, 0x964) = dc.f3C;
            TV(float, 0x1f1c) = 0.0f;
        } else if (TI(long, 0xa0) == 1 || TI(long, 0xa0) == 5) {
            return;
        }
    } else if (mod1 != 0 && mod2 == 0 && dc.w08 == 2) {
        if (Enemy_ProcessFriendlyFireReaction()) return;
        friendlyFire = 1;
    } else if (mod1 != 0 && mod2 == 0) {
        return;
    } else if (mod2 != 0) {
        if (-1.0f == dc.f3C || dc.f3C != TV(float, 0x964)) {
            TV(float, 0x964) = dc.f3C;
        } else if (dc.w08 != 2 || dc.w28 != -1) {
            return;
        }
    } else if (mod1 == 0 && mod2 == 0) {
        if (-1.0f == dc.f3C || dc.f3C != TV(float, 0x964)) {
            TV(float, 0x964) = dc.f3C;
            TV(float, 0x1f1c) = 0.0f;
        } else {
            return;
        }
    }
    long savedDir = TI(long, 0x108);
    long savedQuadrant = TI(long, 0x100);
    float savedD4 = TI(float, 0xd4);
    {
        DC_POD tmp;
        DC_Copy(&tmp, (DC_POD*)&dc);
        Actor_TakeDamage__23RS2_Actor_Enhanced_libsF15S_DamageContext(this, &tmp);
    }
    if (TI(long, 0xac) == 0) {
        Enemy_ErrorString(lbl_1_rodata_11DC);
        TI(long, 0xac) = 4;
    }
    if (savedD4 == TV(float, 0x964)) {
        TI(long, 0x108) = savedDir;
        TI(long, 0x100) = savedQuadrant;
    } else if (TI(long, 0x98) != 0) {
        TI(long, 0x100) = Enemy_ComputeAttackerQuadrant(*(object*)&TI(long, 0x98));
    }
    if (mod2 != 0) TI(float, 0xd0) *= 0.5f;
    if (TI(long, 0x98) == 0) TI(long, 0x100) = Enemy_ComputeAttackerQuadrant(ObjFromHandle40(SCR_MainActorGet_C(0)));
    TI(long, 0x104) = TI(long, 0x100);
    TI(long, 0x2d20) = 0;
    if (plr != 0) {
        EMGR40->EnemyManager_SetLastEnemyImpacted(ObjMe40());
        if (TV(long, 0x59c) != 0) Enemy_ProcessImpactLocation();
    } else {
        TV(long, 0x29c) = 2;
    }
    if (TV(long, 0x29c) == 1 && TI(long, 0xa0) == 2) TI(float, 0xd0) *= 3.0f;
    for (long i = 4; i > 0; i--) {
        *(long*)((char*)FLD(void*, this, 0x78) + i * 4 + 0x4ac) = *(long*)((char*)FLD(void*, this, 0x78) + i * 4 + 0x4a8);
    }
    TV(long, 0x4ac) = TI(long, 0xac);
    Enemy_InformEnemyManagerToStartFighting(1);
    TV(long, 0x628) = -1;
    if (plr != 0) {
        if (Enemy_ProcessProtectOnTakeDamage(0)) {
            ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)plr))->PawnPlr_GetController()))->PC_NotifyHit(0, ObjMe40());
            if (TI(long, 0xa0) == 1) {
                if (TI(long, 0xb0) == 3) EMGR40->EnemyManager_OS_NotifyAction(ObjMe40(), 1);
                else if (TI(long, 0xb0) == 4) EMGR40->EnemyManager_OS_NotifyAction(ObjMe40(), 3);
            } else if (TI(long, 0xa0) == 2 || TI(long, 0xa0) == 0xd) {
                EMGR40->EnemyManager_OS_NotifyAction(ObjMe40(), 6);
                TV(float, 0x484) = TIME_Get_C();
            }
            Enemy_UpdateLifeHud();
            return;
        }
        if (TI(long, 0xa0) == 2) TV(float, 0x484) = TIME_Get_C();
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)plr))->PawnPlr_GetController()))->PC_NotifyHit(1, ObjMe40());
        if (TI(long, 0xa0) == 1) {
            switch (TI(long, 0xb0)) {
            case 2: case 3:
                EMGR40->EnemyManager_OS_NotifyAction(ObjMe40(), 0);
                break;
            case 4: case 5:
                EMGR40->EnemyManager_OS_NotifyAction(ObjMe40(), 2);
                break;
            }
        } else if (TI(long, 0xa0) == 2 || TI(long, 0xa0) == 0xd) {
            EMGR40->EnemyManager_OS_NotifyAction(ObjMe40(), 5);
            if (plr != 0) {
                if (TI(long, 0xa0) == 0xd) specialPower = 4;
                else if (TV(long, 0x29c) == 1) basicInput = 2;
                else if (TV(long, 0x29c) == 4) basicInput = 3;
            }
        } else if (TI(long, 0xa0) == 8) {
            EMGR40->EnemyManager_OS_NotifyAction(ObjMe40(), 0xa);
        } else if (TI(long, 0xa0) == 0xa) {
            EMGR40->EnemyManager_OS_NotifyAction(ObjMe40(), 0x13);
        } else if (TI(long, 0xa0) == 0xb) {
            if (TV(long, 0x20) != 0x28) {
                specialPower = 3;
                EMGR40->EnemyManager_OS_NotifyAction(ObjMe40(), 0x16);
            } else {
                return;
            }
        }
    } else {
        if (Enemy_ProcessProtectOnTakeDamage(friendlyFire)) return;
    }
    if (TI(long, 0x108) == 0) TI(long, 0x108) = 1;
    if (TI(long, 0x108) == 8) TI(float, 0xd0) = 0.0f;
    TV(float, 0xc) = TV(float, 0x8);
    switch (TI(long, 0xa0)) {
    case 2: case 13:
        switch (TI(long, 0xa4)) {
        case 5: TV(float, 0x8) -= TI(float, 0xd0) * TV(float, 0x1a88); break;
        case 6: TV(float, 0x8) -= TI(float, 0xd0) * TV(float, 0x1a8c); break;
        case 9: TV(float, 0x8) -= TI(float, 0xd0) * TV(float, 0x1a90); break;
        case 10: TV(float, 0x8) -= TI(float, 0xd0) * TV(float, 0x1a94); break;
        default: TV(float, 0x8) -= TI(float, 0xd0) * TV(float, 0x1a84); break;
        }
        break;
    case 6:
        TV(float, 0x8) -= 50.0f;
        break;
    case 8: case 10: case 11:
        TV(float, 0x8) -= TI(float, 0xd0);
        break;
    case 1: case 5: case 16:
        TV(float, 0x8) -= TI(float, 0xd0) * TV(float, 0x1a80);
        break;
    case 4:
        TV(float, 0x8) -= TI(float, 0xd0);
        break;
    case 7:
        TV(float, 0x8) = 0.0f;
        break;
    }
    if (TV(float, 0x8) < TV(float, 0xc)) STATS40->StatManager_ResetFinishKillChain();
    if ((TV(float, 0x8) <= 0.0f) != 0 && plr != 0) {
        if (TI(long, 0xc0) != -1 && TV(long, 0x618) == 0) STATS40->StatManager_NotifyHiddenMove(ObjMe40(), TI(long, 0xc0), 2);
        else if (specialPower != -1) STATS40->StatManager_NotifySpecialPower(ObjMe40(), specialPower, 2);
        else if (basicInput != -1) STATS40->StatManager_NotifyBasicInput(ObjMe40(), basicInput, 2);
        else STATS40->StatManager_NotifyBanalDead(ObjMe40());
    }
    TV(long, 0x1dcc) = 0;
    TV(vector, 0x1dc0) = vector(0.0f, 0.0f, 0.0f);
    long sfx;
    Enemy_Sfx_Hit(sfx);
    Enemy_UpdateLifeHud();
    if (TV(float, 0x8) <= 0.0f) {
        TV(long, 0x17cc) = 1;
        Enemy_PlaySound(0x1c);
        Enemy_Kill(1);
        return;
    }
    long lost = TV(float, 0x8) < TV(float, 0xc);
    long crit2 = Enemy_IsInCriticalState();
    if (TI(long, 0xb0) == 0 && (friendlyFire == 0 || Enemy_IsHeavy())) {
        if (lost) {
            if (basicInput == -1) {
                if (crit == 0 && crit2 != 0) STATS40->StatManager_NotifyBasicInput(ObjMe40(), 1, 1);
            } else if (basicInput == 2) {
                STATS40->StatManager_NotifyBasicInput(ObjMe40(), basicInput, 1);
            }
        }
        return;
    }
    Enemy_PlaySound(sfx);
    if (Enemy_ShouldTakeCover()) {
        Enemy_ProcessImpactMix();
        Enemy_AnimMixType_Add(0);
        return;
    }
    if (Enemy_ShouldImpactMixAnimOnly()) {
        Enemy_ProcessImpactMix();
        Enemy_AnimMixType_Add(0);
        if (lost && basicInput != -1) STATS40->StatManager_NotifyBasicInput(ObjMe40(), basicInput, 1);
        return;
    }
    if (TI(long, 0x2dd4) == 0 && TV(long, 0xa20) == 3 && Enemy_IsLastDamageInForceImpactReactionWhileTurning() == 0) return;
    if (TI(long, 0x2e1c) == 0) {
        if (Enemy_IsLastDamageInForceImpactReaction()) TI(long, 0x2e1c) = 1;
        else return;
    }
    Enemy_ProcessChainCount();
    Enemy_ResetAttack();
    if (Enemy_ShouldBeLifted()) {
        specialPower = 0;
        if (TI(long, 0xb0) == 4) TV(long, 0x1a64) = 1;
        TV(long, 0x1f20) = 3;
        TV(float, 0x1f1c) = 0.0f;
        Enemy_GotoState_Lift();
    } else if (TV(long, 0x20) == 0x11) {
        Enemy_GotoState_ImpactLift();
    } else if (TI(long, 0x108) == 8) {
        Enemy_GotoState_ProtectBroken();
    } else if (TI(long, 0xc0) != -1 && TV(long, 0x618) == 0) {
        Enemy_ProcessHiddenMoveReaction();
        stop = 1;
    } else {
        Enemy_ProcessImpactReaction();
    }
    if (0.0f == TV(float, 0x1f1c)) Enemy_HandleFKTuto();
    if (stop) return;
    long dead = TV(float, 0x8) <= 0.0f;
    long lifted = TV(long, 0x1f20) != 0;
    if (dead || lifted || crit2 != 0) {
        if (plr != 0) {
            long n = dead ? 2 : 1;
            if (specialPower != -1) {
                STATS40->StatManager_NotifySpecialPower(ObjMe40(), specialPower, n);
            } else if (lost) {
                if (basicInput == -1) {
                    if (crit == 0 && crit2 != 0) STATS40->StatManager_NotifyBasicInput(ObjMe40(), 1, n);
                } else {
                    STATS40->StatManager_NotifyBasicInput(ObjMe40(), basicInput, n);
                }
            }
        }
    }
}
#undef TV
#undef TI

// Enemy_GetNbImpactDirInHistory__14RS2_Enemy_libsFll
long RS2_Enemy_libs::Enemy_GetNbImpactDirInHistory(long dir, long n) {
    SCR2CPP_Context ctx(m_scr);
    long count = 0;
    if (n >= 5) {
        n = 5;
    }
    for (long i = 0; i < n; i++) {
        if (((long*)((char*)FLD(void*, this, 0x78) + 0x4ac))[i] == dir) {
            count++;
        }
    }
    return count;
}

// Enemy_ProcessDamageComboResult__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_ProcessDamageComboResult() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_BehaviourImpact_StaticInit__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_BehaviourImpact_StaticInit() {
    lbl_1_bss_21C = 0x10000136;
    lbl_1_bss_218 = 0xa930001a;
    *(void**)&lbl_1_bss_214 = LOA_pt_KeySearchRealAddress(0xaa302788, 0);
    *(void**)&lbl_1_bss_210 = LOA_pt_KeySearchRealAddress(0x1d301a7c, 0);
    lbl_1_bss_20C = 0x1d302300;
    lbl_1_bss_208 = (unsigned long)LOA_pt_KeySearchRealAddress(0x07300823, 0);
    lbl_1_bss_204 = 0x073001d0;
    lbl_1_bss_200 = 0x100004cd;
    *(void**)&lbl_1_bss_1FC = LOA_pt_KeySearchRealAddress(0x06001962, 0);
    *(void**)&lbl_1_bss_1F8 = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
    lbl_1_bss_1F4 = 0x07300e08;
    lbl_1_bss_1F0 = 0x0830136f;
}

// Enemy_BehaviourImpact_Init__14RS2_Enemy_libsFP3SCR
long RS2_Enemy_libs::Enemy_BehaviourImpact_Init(SCR* scr) {
    return 0;
}

// The by-value S_PawnComponent argument is built in place by the original (the inlined copy of the
// script's local struct is forwarded; only the never-written vector words are read from the local).
struct PC_POD { OBJ* o00; OBJ* o04; long f08, f0C, f10, f14, f18, f1C; long v20, v24, v28; };
extern "C" void Pawn_Component_Add__13RS2_Pawn_libsF15S_PawnComponent(void*, PC_POD*);
// keeps the out-of-line S_PawnComponent copy constructor emitted in this unit like the original
void P0040_PCUse(S_PawnComponent);
static void P0040_PCEmit(S_PawnComponent* c) { P0040_PCUse(*c); }

// Enemy_Sfx_Initialize__14RS2_Enemy_libsFv
// NONMATCHING: 98.5% register allocation only (this/dh/o get r30/r29/r31, original r31/r30/r29)
void RS2_Enemy_libs::Enemy_Sfx_Initialize() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* o = OBJ_MDFGet_C(SCR_ObjMe_C(), 6, 0);
    if (o != 0) {
        FLD(long, FLD(void*, this, 0x78), 0x848) = SKL_ObjGetByChannel_C((SKL*)o, 0x2c);
        FLD(long, FLD(void*, this, 0x78), 0x84c) = SKL_ObjGetByChannel_C((SKL*)o, 0x2b);
        FLD(long, FLD(void*, this, 0x78), 0x850) = SKL_ObjGetByChannel_C((SKL*)o, 0xf);
        FLD(long, FLD(void*, this, 0x78), 0x858) = SKL_ObjGetByChannel_C((SKL*)o, 0x1d);
        FLD(long, FLD(void*, this, 0x78), 0x854) = SKL_ObjGetByChannel_C((SKL*)o, 0x2);
        FLD(long, FLD(void*, this, 0x78), 0x85c) = SKL_ObjGetByChannel_C((SKL*)o, 0x5);
        FLD(long, FLD(void*, this, 0x78), 0x860) = SKL_ObjGetByChannel_C((SKL*)o, 0xa);
        FLD(long, FLD(void*, this, 0x78), 0x864) = SKL_ObjGetByChannel_C((SKL*)o, 0x2d);
    }
    OBJ* dh = lbl_1_bss_220;
    if (dh != 0) {
        object dup = Global_DuplicateInMyWorld(m_scr, *(object*)&m_obj, ObjFromHandle40(dh), ObjMe40());
        dh = (OBJ*)dup.m_handle;
        OBJ* mdf = OBJ_MDFGet_C((OBJ*)*(volatile long*)&dup.m_handle, 3, 0);
        if (mdf != 0) {
            o = (OBJ*)MATANIM_CreateInstanceAnim_C((VIS*)mdf, 0);
        }
        PC_POD comp;
        PC_POD arg;
        arg.o00 = dh;
        arg.o04 = dh;
        arg.f08 = (long)o;
        arg.f0C = (long)this;
        arg.f10 = (long)this;
        arg.f14 = 4;
        arg.f18 = (long)this;
        arg.f1C = (long)this;
        arg.v20 = *(volatile long*)&comp.v20;
        arg.v24 = *(volatile long*)&comp.v24;
        arg.v28 = *(volatile long*)&comp.v28;
        Pawn_Component_Add__13RS2_Pawn_libsF15S_PawnComponent(this, &arg);
    }
}

// Enemy_Sfx_Reset__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_Reset() {
    SCR2CPP_Context ctx(m_scr);
    {
        SCR2CPP_Context ctx2(m_scr);
    }
    Enemy_Sfx_MovingAttackSmoke_SetActivity(3);
}

// Enemy_Sfx_Shadow_UpdatePosAndDir__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_Shadow_UpdatePosAndDir() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(void*, FLD(void*, this, 0x78), 0x854) != 0) {
        OBJ* sh = (OBJ*)FLD(void*, FLD(void*, this, 0x78), 0xd8);
        vector pos;
        OBJ_PosGet_C((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x854), &pos);
        FLD(float, FLD(void*, this, 0x78), 0x1e6c) = pos.z - FLD(float, FLD(void*, this, 0x78), 0x1e58);
        pos.z = FLD(float, FLD(void*, this, 0x78), 0x1e58);
        vector up(0.0f, 1.0f, 0.0f);
        OBJ_BankingSet_C(sh, (MTH_tt_Vector3*)((char*)FLD(void*, this, 0x78) + 0x1e5c), (MTH_tt_Vector3*)&up);
        OBJ_PosSet_C(sh, &pos);
    }
}

// Enemy_Sfx_Shadow_UpdateMatOptimized__14RS2_Enemy_libsFv
void RS2_Enemy_libs::Enemy_Sfx_Shadow_UpdateMatOptimized() {
    SCR2CPP_Context ctx(m_scr);
    long h = FLD(long, FLD(void*, this, 0x78), 0xe0);
    MATANIM_SetFloat2_C(h, 0, 6, 0.5f, 0.5f);
    MATANIM_SetFloat2_C(h, 0, 9, 0.5f, 0.5f);
}

inline vector UM_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector UM_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
inline vector UM_Normed(vector& a) { vector r; MTH_VecNormalize_C(&a, &r); return r; }
inline float UM_AngleOf(const vector& a, vector& b, const vector& c) { return MTH_VecAngle_C((MTH_tt_Vector3*)&a, &b, (MTH_tt_Vector3*)&c); }
inline vector UM_Rotated(vector& a, float ang, const vector& ax) { vector r; MTH_VecRotate_C(&a, ang, (MTH_tt_Vector3*)&ax, &r); return r; }

// Enemy_Sfx_Shadow_UpdateMatFromHelper__14RS2_Enemy_libsFl
// NONMATCHING: 99.2% lis register order of the 0.55/0.8 constants in case 3 (only diff)
void RS2_Enemy_libs::Enemy_Sfx_Shadow_UpdateMatFromHelper(long idx) {
    SCR2CPP_Context ctx(m_scr);
    vector c8;
    vector bc;
    vector b0;
    OBJ* owner = (OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x854);
    OBJ* helper = *(OBJ**)((char*)FLD(void*, this, 0x78) + idx * 4 + 0x848);
    long sub = -1;
    float ang = 0.0f;
    float sx = 1.0f;
    float ox = 0.5f;
    float sy = 1.0f;
    float dist = 0.0f;
    float oy = 0.5f;
    if (owner == 0) return;
    if (helper == 0) return;
    bc = UM_PosOf(owner);
    switch (idx) {
    case 5:
    case 6:
        sub = (idx == 5) ? 1 : 2;
        c8 = bc - UM_PosOf(helper);
        b0 = UM_SightOf(helper);
        b0.z = 0.0f;
        if (MTH_VecNullEpsilon_C(&b0) == 0) {
            dist = MTH_VecNorm_C(&b0);
            ang = UM_AngleOf(vector(0.0f, 1.0f, 0.0f), b0, vector(0.0f, 0.0f, 1.0f));
            c8 = UM_Rotated(c8, ang, vector(0.0f, 0.0f, 1.0f));
            ang = (180.0f * ang) / 3.14159274f;
        }
        sx = 1.0f;
        sy = sx - 0.5f * dist;
        ox = c8.x * sx + ox;
        oy = oy + (c8.y * sy - 0.05f * dist);
        break;
    case 3:
        sub = 0;
        b0 = UM_PosOf((OBJ*)FLD(void*, FLD(void*, this, 0x78), 0x850)) - bc;
        if (MTH_VecNullEpsilon_C(&b0) == 0) {
            b0 = UM_Normed(b0);
            b0.z = 0.0f;
        }
        sy = 0.8f - 0.55f * MTH_VecNorm_C(&b0);
        sx = 0.6f;
        if (sy > sx) {
            b0 = UM_SightOf(helper);
            b0.z = 0.0f;
        }
        if (MTH_VecNullEpsilon_C(&b0) == 0) {
            ang = UM_AngleOf(vector(0.0f, 1.0f, 0.0f), b0, vector(0.0f, 0.0f, 1.0f));
            ang = (180.0f * ang) / 3.14159274f;
        }
        break;
    }
    if (sub == -1) return;
    long h = FLD(long, FLD(void*, this, 0x78), 0xe0);
    MATANIM_SUBTEX_SetFloat_C(h, 0, sub, 0x19, -ang);
    MATANIM_SUBTEX_SetFloat2_C(h, 0, sub, 6, sx, sy);
    MATANIM_SUBTEX_SetFloat2_C(h, 0, sub, 9, ox, oy);
    MATANIM_SUBTEX_Reinit_C(h, 0, sub, -1);
}
