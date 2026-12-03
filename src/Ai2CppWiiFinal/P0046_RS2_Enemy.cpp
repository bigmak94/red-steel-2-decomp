#include "ai2cpp/scr2cpp.h"
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };

#define E_L(p, o) (*(long*)((char*)(p) + (o)))
#define E_F(p, o) (*(float*)((char*)(p) + (o)))
#define E_P(p, o) (*(void**)((char*)(p) + (o)))

struct MDF;
struct SKL;
struct ACT;
struct DYN;
vector operator*(const vector& v, float f);
// fake class: only used to emit a virtual call at vptr offset 0xAC (36 own virtuals after SCR2CPP_BaseModel's 5 Cast_*)
class RS2_Breakable_Vt_fake : public SCR2CPP_BaseModel {
public:
    virtual void vt_0(); virtual void vt_1(); virtual void vt_2(); virtual void vt_3(); virtual void vt_4();
    virtual void vt_5(); virtual void vt_6(); virtual void vt_7(); virtual void vt_8(); virtual void vt_9();
    virtual void vt_10(); virtual void vt_11(); virtual void vt_12(); virtual void vt_13(); virtual void vt_14();
    virtual void vt_15(); virtual void vt_16(); virtual void vt_17(); virtual void vt_18(); virtual void vt_19();
    virtual void vt_20(); virtual void vt_21(); virtual void vt_22(); virtual void vt_23(); virtual void vt_24();
    virtual void vt_25(); virtual void vt_26(); virtual void vt_27(); virtual void vt_28(); virtual void vt_29();
    virtual void vt_30(); virtual void vt_31(); virtual void vt_32(); virtual void vt_33(); virtual void vt_34();
    virtual void vt_35();
    virtual long Breakable_Fake_VirtualAc();
};
class RS2_StatManager_libs {
public:
    void StatManager_NotifySpecialPower(object o, long a, long b);
};
class RS2_Breakable_libs {
public:
    void Breakable_DestroyWithLift();
};
class RS2_Breakable_Fake_libs {
public:
    void Breakable_Fake_Destroy();
};
long DYN_HasWallReport_C(DYN* d);
long DYN_ReportGetI_C(DYN* d, long a, long b, long c);
MDF* MDF_OwnerGet_C(MDF* m);
long SCR_IsModel_C(SCR* s, unsigned long id);
float MTH_VecSqrDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long GRID_GetBestGrid_C(MTH_tt_Vector3* p);
long GRID_CapaGet_C(MTH_tt_Vector3* p);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* p);
class RS2_Pawn_libs {
public:
    void Pawn_Component_Display(long);
    void Pawn_Component_Type_Display(long, long);
};
struct GRIP;
struct S_DamageContext;
struct S_FightEvent;
struct SCR_tt_Trigger_;

extern void* lbl_1_bss_1C4;
extern void* lbl_1_bss_1D8;
extern unsigned long lbl_1_bss_1C0[];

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

class RS2_Pawn_Player_libs {
public:
    float PawnPlayer_GetShockwaveUpgradeLength();
    float PawnPlr_GetFKFactor(long k);
    long PawnPlr_IsHiddenMoveActivated(long id);
    long PawnPlr_IsTargetAccessible();
};
class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsTargetToParry(object o);
    void EnemyManager_OS_NotifyAction(object o, long a);
    long EnemyManager_AllowEnemyAndLaunchReflexAttack(object o);
    void EnemyManager_EnemyInfo(object o, long v);
};
class RS2_PlayerController_libs {
public:
    MDF* PC_GetPawnMdf();
    long PC_GetSlashAbility();
    long PC_GetCurrentHiddenMoveOffset();
};
class RS2_EnemyPositioningManager_libs {
public:
    vector EPM_GetSlotPos(long idx);
    void EPM_ReleaseSlot(long idx);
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

struct MTH_tt_Matrix44;
struct DYN;
struct ACT;
class RS2_Hud_libs {
public:
    void Hud_Tutorial_Spoiler_UnregisterNPC(object o);
};
class RS2_Targetting_Manager_libs {
public:
    object TgtMgr_GetLockTarget();
};
void DYN_ZDMFlagsSet_C(DYN* d, long a, long b, long c);
void DYN_SpeedSet_C(DYN* d, MTH_tt_Vector3* v);
float ACT_ItemCurTimeRatioGet_C(ACT* a);
long OBJ_IsDuplicated_C(OBJ* o);
void OBJ_Destroy_C(OBJ* o);
void* SCR_go_GetInitObject();
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_HieSetFather_C(OBJ* o, OBJ* father);
void OBJ_HieResetFather_C(OBJ* o);
void MDF_ControlApplySet_C(MDF* m, long v);
void vAvgInit(SCR* scr, object o, MTH_tt_Matrix44& m, vector v);
long SCR_TrackTestTransition_C(long t);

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
    virtual long Enemy_GetAnimDeathFromType(long);
    virtual long Enemy_GetAnimImpactFromType(long);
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
    virtual void Enemy_GetAnimWait();
    virtual void Enemy_PlayAnimWait();
    virtual void Enemy_PlayAnimWaitTransToNoGuard();
    virtual void Enemy_PlayAnimWaitFidget();
    virtual void Enemy_PlayAnimAggroWait();
    virtual void Enemy_PlayAnimDeath();
    virtual long Enemy_GetAnimDodge(long);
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
    virtual void Enemy_ShouldMoveInAttack();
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
    virtual long Enemy_ShouldAttackAfterDodgeBullet();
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
    // extra non-virtual helpers used by P0046 (declared only)
    void Enemy_ProcessMove_Default();
    void Enemy_ResetAttack();
    void Enemy_PlayAnim(long, float);
    void Enemy_PlayAnimForced(long, float);
    void Enemy_PlayAnimGrab(long);
    void Enemy_ActiveGridTag_CurrentPos(long);
    void Enemy_Sfx_WallStruck(float);
    void Enemy_ShowLifeBar(long);
    void Enemy_Sfx_MovingAttackSmoke_SetActivity(long);
    void Enemy_PlaySound(long);
    void Enemy_Recycle();
    void Enemy_RemoveFromTargettingManager();
};

class RS2_Enemy : public RS2_Enemy_libs {
public:
    void* m_vars;        // 0xB4
    void* m_initVars;    // 0xB8
    void* m_staticVars;  // 0xBC
    long _Enemy_State_LastStanding();
    long _Enemy_State_Interaction_Synchro();
    long _Enemy_State_DodgeBullet();
    long _Enemy_State_Buffed();
    long _Enemy_State_DodgeDash();
    long _Enemy_State_ImpactShockWave();
    long _Enemy_State_DeathFall();
    long _Enemy_State_ImpactEarthquake();
    long _Enemy_State_ShootAndRun();
    long _Enemy_State_DodgeEnemy();
    long _Enemy_State_Grab();
    long _Enemy_State_Cover();
    long _Enemy_State_ProtectWeaken();
    long _Enemy_State_Init();
    long _Enemy_State_Death();
    long _Enemy_PreTick();
    long _Enemy_State_ProjectOnGround();
    long _Enemy_State_GetUp();
    long _Enemy_State_LyingOnGround();
    long _Enemy_State_Impact();
    long _Enemy_State_Wait();
    long _Enemy_State_Attack();
    long _Enemy_State_Dodge();
    long _Enemy_State_Protect();
    long _Enemy_State_Idle();
    long _Enemy_State_MoveBackFast();
    long _Enemy_State_Enter();
    long _Enemy_State_ProtectBroken();
    long _Enemy_State_Lift();
    long _Enemy_State_ImpactLift();
    long _Enemy_State_DeathLift();
    long _Enemy_State_Falling();
    long _Enemy_Action_Shoot();
    long _Enemy_Action_Move();
    long _Enemy_Action_Kick();
    long _Enemy_Action_Taunt();
    long _Enemy_Action_Shift();
    long _Enemy_Action_GridMove();
    long _Enemy_Action_MoveBackAndTaunt();
    long _Enemy_Action_RosaceMove();
    long _Enemy_State_ImpactShotOnGround();
    long _Enemy_Action_Dodge();
    long _Enemy_State_CounterAttack();
    long _Enemy_State_FinishKill_Synchro();
    long _Enemy_State_Defense();
    long _Enemy_Action_Combo();
    static long TRACK_Enemy_State_Init(void* self, unsigned long);
    static long TRACK_Enemy_State_Move(void* self, unsigned long);
    static long TRACK_Enemy_State_Death(void* self, unsigned long);
    static long TRACK_Enemy_PreTick(void* self, unsigned long);
    static long TRACK_Enemy_State_ProjectOnGround(void* self, unsigned long);
    static long TRACK_Enemy_State_GetUp(void* self, unsigned long);
    static long TRACK_Enemy_State_LyingOnGround(void* self, unsigned long);
    static long TRACK_Enemy_State_Impact(void* self, unsigned long);
    static long TRACK_Enemy_State_Wait(void* self, unsigned long);
    static long TRACK_Enemy_State_Attack(void* self, unsigned long);
    static long TRACK_Enemy_State_Dodge(void* self, unsigned long);
    static long TRACK_Enemy_State_Protect(void* self, unsigned long);
    static long TRACK_Enemy_State_Idle(void* self, unsigned long);
    static long TRACK_Enemy_State_MoveBackFast(void* self, unsigned long);
    static long TRACK_Enemy_State_Enter(void* self, unsigned long);
    static long TRACK_Enemy_State_ProtectBroken(void* self, unsigned long);
    static long TRACK_Enemy_State_Lift(void* self, unsigned long);
    static long TRACK_Enemy_State_Inactive(void* self, unsigned long);
    static long TRACK_Enemy_State_ImpactLift(void* self, unsigned long);
    static long TRACK_Enemy_State_DeathLift(void* self, unsigned long);
    static long TRACK_Enemy_State_Falling(void* self, unsigned long);
    static long TRACK_Enemy_Action_Slash(void* self, unsigned long);
    static long TRACK_Enemy_Action_Shoot(void* self, unsigned long);
    static long TRACK_Enemy_Action_Move(void* self, unsigned long);
    static long TRACK_Enemy_Action_Kick(void* self, unsigned long);
    static long TRACK_Enemy_Action_Taunt(void* self, unsigned long);
    static long TRACK_Enemy_Action_Shift(void* self, unsigned long);
    static long TRACK_Enemy_Action_GridMove(void* self, unsigned long);
    static long TRACK_Enemy_Action_MoveBackAndTaunt(void* self, unsigned long);
    static long TRACK_Enemy_Action_RosaceMove(void* self, unsigned long);
    static long TRACK_Enemy_State_ImpactShotOnGround(void* self, unsigned long);
    static long TRACK_Enemy_Action_Dodge(void* self, unsigned long);
    static long TRACK_Enemy_State_CounterAttack(void* self, unsigned long);
    static long TRACK_Enemy_State_FinishKill_Synchro(void* self, unsigned long);
    static long TRACK_Enemy_State_Combo_Project(void* self, unsigned long);
    static long TRACK_Enemy_State_Defense(void* self, unsigned long);
    static long TRACK_Enemy_Action_Combo(void* self, unsigned long);
};

// _Enemy_State_LastStanding__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_LastStanding() {
    return 2;
}

// _Enemy_State_Interaction_Synchro__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_Interaction_Synchro() {
    Enemy_ResetAttack();
    E_L(m_vars, 0x19c8) = 1;
    E_L(m_vars, 0x19e0) = 0;
    E_L(m_initVars, 0x2e18) = 0;
    E_L(m_vars, 0x19c8) = 0;
    E_L(m_vars, 0x19c4) = 0;
    for (long i = 0; i < 5; i++) {
        *(long*)((char*)m_vars + i * 4 + 0x19fc) = 0;
    }
    E_L(m_vars, 0x1a10) = 0;
    Enemy_GoalUpdate();
    E_L(m_vars, 0x1a20) = 0;
    E_L(m_vars, 0x1a14) = 0;
    E_L(m_vars, 0x1a24) = 0;
    E_L(m_vars, 0x19cc) = 0;
    E_F(m_vars, 0x1fc) = 0.4f;
    return 2;
}

// _Enemy_State_DodgeBullet__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_DodgeBullet() {
    long n;
    if (SCR_i_GetMetaLabel() != 0x5d) {
        long a = Enemy_GetAnimDodge(E_L(m_vars, 0x48c));
        if (a == -1) {
            goto L_5FC;
        }
        Enemy_PlayAnimWait();
        Enemy_PlayAnim(a, 0.0f);
        SCR_SetMetaLabel(0x5d);
    }
    n = 0;
    goto L_5F0;
L_59C:
    if (n++ == 0) {
        goto L_5E4;
    }
    return 1;
L_5B4:
    if (Enemy_IsAnimFinished() == 0) {
        goto L_5D0;
    }
    SCR_SetMetaLabel(0);
    goto L_5F0;
L_5D0:
    Enemy_SetRotationToTarget();
L_5E4:
    if (n-- != 0) {
        goto L_5B4;
    }
L_5F0:
    if (SCR_i_GetMetaLabel() != 0) {
        goto L_59C;
    }
L_5FC:
    if (Enemy_ShouldAttackAfterDodgeBullet() != 0) {
        E_L(m_vars, 0x8d8) = 2;
    } else {
        E_L(m_vars, 0x8d8) = 0;
    }
    {
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_AllowEnemyAndLaunchReflexAttack(me) != 0) {
            Enemy_SetReflexAttack(2);
        } else if (Enemy_IsAttacking() != 0) {
            Enemy_GotoState_Attack();
        } else {
            Enemy_GoalUpdate();
        }
    }
    return 2;
}

// _Enemy_State_Buffed__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_Buffed() {
    if (SCR_i_GetMetaLabel() != 0x5e) {
        long a = Enemy_GetAnimBuffed();
        if (a == -1) {
            goto L_51754;
        }
        Enemy_PlayAnim(a, 3.0f);
        SCR_SetMetaLabel(0x5e);
    }
    if (Enemy_IsAnimFinished() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
L_51754:
    if (Enemy_IsAttacking() != 0) {
        Enemy_GotoState_Attack();
    } else {
        Enemy_GoalUpdate();
    }
    return 2;
}

// _Enemy_State_DodgeDash__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_DodgeDash() {
    long n;
    if (SCR_i_GetMetaLabel() != 0x5f) {
        long a = Enemy_GetAnimDodge(3);
        if (a == -1) {
            goto L_87C;
        }
        Enemy_PlayAnimForced(a, 0.0f);
        SCR_SetMetaLabel(0x5f);
    }
    n = 0;
    goto L_870;
L_81C:
    if (n++ == 0) {
        goto L_864;
    }
    return 1;
L_834:
    if (Enemy_IsAnimFinished() == 0) {
        goto L_850;
    }
    SCR_SetMetaLabel(0);
    goto L_870;
L_850:
    Enemy_SetRotationToTarget();
L_864:
    if (n-- != 0) {
        goto L_834;
    }
L_870:
    if (SCR_i_GetMetaLabel() != 0) {
        goto L_81C;
    }
L_87C:
    if (Enemy_IsAttacking() == 0) {
        goto L_8C8;
    }
    E_L(m_vars, 0x8dc) = 1;
    E_L(m_vars, 0x8e0) = 4;
    Enemy_GotoState_Attack();
    goto L_940;
L_8C8:
    if (E_L(m_vars, 0x8dc) != 0 || E_L(m_vars, 0x8d4) == 1) {
        goto L_92C;
    }
    {
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_AllowEnemyAndLaunchReflexAttack(me) == 0) {
            goto L_92C;
        }
    }
    E_L(m_vars, 0x8dc) = 1;
    E_L(m_vars, 0x8e0) = 4;
    return 4;
L_92C:
    Enemy_GoalUpdate();
L_940:
    return 2;
}

// _Enemy_State_ImpactShockWave__9RS2_EnemyFv
// NONMATCHING: 97.7% register allocation and stack slot order of locals
extern char lbl_1_bss_228[];
long RS2_Enemy::_Enemy_State_ImpactShockWave() {
    long r27;
    char* g = lbl_1_bss_228;
    long label = SCR_i_GetMetaLabel();
    long r25;
    long r29;
    long r30;
    float f23, f24, f25, f26, f27, f28, f29, f30, f31;
    if (label == 0x60) {
        goto L_B64;
    }
    if (label == 0x61) {
        goto L_202C;
    }
    if (label == 0x62) {
        goto L_208C;
    }
    if (label == 0x63) {
        goto L_2148;
    }
    Enemy_ResetAttack();
    Enemy_SetRotationForImpact();
    r27 = E_L(m_vars, 0x16f0);
    if (r27 >= 0) {
        vector p94 = ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)E_P(g, 0x24), 0, 0)))->EPM_GetSlotPos(r27);
        MTH_tt_Vector3 p88;
        OBJ_PosGet_C(m_obj, &p88);
        p88.z = p94.z;
        if (MTH_VecSqrDistance_C(&p94, &p88) > 36.0f) {
            ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)E_P(g, 0x24), 0, 0)))->EPM_ReleaseSlot(E_L(m_vars, 0x16f0));
            Enemy_SetSlotDestinationIndex(-1);
        }
    }
    E_L(m_vars, 0x4a8) = 0;
    r27 = Enemy_GetAnimImpactFromType(0x1d);
    Enemy_Sfx_MovingAttackSmoke_SetActivity(1);
    if (r27 == -1) {
        goto L_E8C;
    }
    Enemy_PlayAnim(r27, 0.0f);
    if (E_L(m_initVars, 0xb0) == 4) {
        E_F(m_vars, 0x4a0) = 12.0f * ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlayer_GetShockwaveUpgradeLength();
    } else {
        E_F(m_vars, 0x4a0) = 4.0f * ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlayer_GetShockwaveUpgradeLength();
    }
    E_F(m_vars, 0x4a4) = 0.0f;
    SCR_SetMetaLabel(0x60);
L_B64:
    r27 = 0;
    f24 = -97.0f;
    f31 = 50.0f;
    f30 = 1.5f;
    f26 = 1.0f;
    f27 = 3.0f;
    f28 = 0.5f;
    f25 = -90.0f;
    f29 = 0.0f;
    r30 = 1;
    r29 = 0;
    goto L_E80;
L_BB4:
    if (r27++ == 0) {
        goto L_E74;
    }
    return 1;
L_BCC:
    if (E_F(m_vars, 0x4a0) > f29) {
        goto L_BE8;
    }
    SCR_SetMetaLabel(0);
    goto L_E80;
L_BE8:
    if (E_L(m_vars, 0x1a5c) != 0) {
        goto L_D10;
    }
    {
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        r25 = (long)OBJ_MDFGet_C((OBJ*)me.m_handle, 0x15, 0);
    }
    if (DYN_HasWallReport_C((DYN*)r25) == 0) {
        goto L_D10;
    }
    {
        long ret = DYN_ReportGetI_C((DYN*)r25, 0, 1, 0xce);
        if (ret == 0) {
            goto L_D10;
        }
        r25 = (long)OBJ_MDFGet_C((OBJ*)MDF_OwnerGet_C((MDF*)ret), 0, 0);
    }
    if (r25 == 0) {
        goto L_CD0;
    }
    if (SCR_IsModel_C((SCR*)r25, E_L(g, 0x14)) != 0) {
        goto L_C9C;
    }
    E_L(m_vars, 0x1a60) = r29;
    if (E_F(m_vars, 0x4a4) > f30) {
        E_L(m_vars, 0x1a5c) = r30;
        E_F(m_vars, 0x8) = E_F(m_vars, 0x8) - f31;
    }
    E_F(m_vars, 0x4a0) = f24;
    Enemy_Sfx_WallStruck(1.0f);
L_C9C:
    if (SCR_IsModel_C((SCR*)r25, E_L(g, 0x4)) != 0) {
        goto L_CC4;
    }
    if (SCR_IsModel_C((SCR*)r25, E_L(g, 0x18)) == 0) {
        goto L_D10;
    }
L_CC4:
    E_P(m_vars, 0x4a8) = (void*)r25;
    goto L_D10;
L_CD0:
    E_L(m_vars, 0x1a60) = r29;
    if (E_F(m_vars, 0x4a4) > f30) {
        E_L(m_vars, 0x1a5c) = r30;
        E_F(m_vars, 0x8) = E_F(m_vars, 0x8) - f31;
    }
    E_F(m_vars, 0x4a0) = f24;
    Enemy_Sfx_WallStruck(1.0f);
L_D10:
    if (!(E_F(m_vars, 0x4a0) > f25)) {
        goto L_E74;
    }
    if (!(E_F(m_vars, 0x4a0) < f26)) {
        goto L_D34;
    }
    f23 = f27 * TIME_GetDT_C();
    goto L_D48;
L_D34:
    f23 = f27 * (E_F(m_vars, 0x4a0) * TIME_GetDT_C());
L_D48:
    if (f23 > f28) {
        f23 = f28;
    }
    E_F(m_vars, 0x4a4) = E_F(m_vars, 0x4a4) + f23;
    E_F(m_vars, 0x4a0) = E_F(m_vars, 0x4a0) - f23;
    Enemy_ActiveGridTag_CurrentPos(0);
    {
        vector p58;
        OBJ_SightGet_C(m_obj, &p58);
        vector p70;
        OBJ_PosGet_C(m_obj, &p70);
        vector p64 = p58 * f23;
        vector p7c = p70 - p64;
        OBJ_PosSet_C(m_obj, &p7c);
    }
    {
        vector p4c, p40;
        OBJ_PosGet_C(m_obj, &p4c);
        if (GRID_GetBestGrid_C(&p4c) != 0) {
            OBJ_PosGet_C(m_obj, &p40);
            if (GRID_CapaGet_C(&p40) != 1) {
                goto L_E68;
            }
        }
    }
    E_F(m_vars, 0x4a0) = f24;
    {
        vector p10;
        OBJ_SightGet_C(m_obj, &p10);
        vector p28;
        OBJ_PosGet_C(m_obj, &p28);
        vector p1c = p10 * f23;
        vector p34 = p28 + p1c;
        OBJ_PosSet_C(m_obj, &p34);
    }
L_E68:
    Enemy_ActiveGridTag_CurrentPos(1);
L_E74:
    if (r27-- != 0) {
        goto L_BCC;
    }
L_E80:
    if (SCR_i_GetMetaLabel() != 0) {
        goto L_BB4;
    }
L_E8C:
    if (E_P(m_vars, 0x4a8) == 0) {
        goto L_F00;
    }
    if (SCR_IsModel_C((SCR*)E_P(m_vars, 0x4a8), E_L(g, 0x4)) == 0) {
        goto L_EC0;
    }
    ((RS2_Breakable_libs*)SCR_go_GetNativeObject((SCR*)E_P(m_vars, 0x4a8)))->Breakable_DestroyWithLift();
    goto L_EF4;
L_EC0:
    if (((RS2_Breakable_Vt_fake*)SCR_go_GetNativeObject((SCR*)E_P(m_vars, 0x4a8)))->Breakable_Fake_VirtualAc() == 0) {
        goto L_EF4;
    }
    ((RS2_Breakable_Fake_libs*)SCR_go_GetNativeObject((SCR*)E_P(m_vars, 0x4a8)))->Breakable_Fake_Destroy();
L_EF4:
    E_L(m_vars, 0x4a8) = 0;
L_F00:
    Enemy_Sfx_MovingAttackSmoke_SetActivity(2);
    if (E_F(m_vars, 0x8) <= 0.0f) {
        goto L_F88;
    }
        {
            object me2;
            me2.m_handle = (void*)SCR_ObjMe_C();
            ((RS2_StatManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)E_P(g, 0x1c), 0, 0)))->StatManager_NotifySpecialPower(me2, 1, 2);
        }
        E_L(m_vars, 0x1a5c) = 0;
        Enemy_PlaySound(0x1c);
        Enemy_Kill(1);
        goto L_2194;
L_F88:
    if (E_F(m_vars, 0x4a0) != -97.0f) {
        goto L_2174;
    }
    {
        object me3;
        me3.m_handle = (void*)SCR_ObjMe_C();
        ((RS2_StatManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)E_P(g, 0x1c), 0, 0)))->StatManager_NotifySpecialPower(me3, 1, 1);
    }
    r27 = Enemy_GetAnimImpactFromType(0x1d);
    E_L(m_vars, 0x1f20) = 1;
    E_F(m_vars, 0x1f1c) = Enemy_GetImpactEffectDuration();
    if (r27 == -1) {
        goto L_204C;
    }
    Enemy_PlayAnim(r27 + 1, 0.0f);
    SCR_SetMetaLabel(0x61);
L_202C:
    if (Enemy_IsAnimFinished() != 0) {
        goto L_2044;
    }
    return 1;
L_2044:
    SCR_SetMetaLabel(0);
L_204C:
    r27 = Enemy_GetAnimImpactFromType(0x1d);
    if (r27 == -1) {
        goto L_20FC;
    }
    Enemy_PlayAnim(r27 + 2, 0.0f);
    SCR_SetMetaLabel(0x62);
L_208C:
    r25 = 0;
    f29 = 0.0f;
    goto L_20F0;
L_209C:
    if (r25++ == 0) {
        goto L_20E4;
    }
    return 1;
L_20B4:
    if (E_F(m_vars, 0x1f1c) > f29) {
        goto L_20D0;
    }
    SCR_SetMetaLabel(0);
    goto L_20F0;
L_20D0:
    E_F(m_vars, 0x1f1c) = E_F(m_vars, 0x1f1c) - TIME_GetDT_C();
L_20E4:
    if (r25-- != 0) {
        goto L_20B4;
    }
L_20F0:
    if (SCR_i_GetMetaLabel() != 0) {
        goto L_209C;
    }
L_20FC:
    E_F(m_vars, 0x1f1c) = 0.0f;
    r27 = Enemy_GetAnimImpactFromType(0x1d);
    if (r27 == -1) {
        goto L_2168;
    }
    Enemy_PlayAnim(r27 + 3, 0.0f);
    SCR_SetMetaLabel(0x63);
L_2148:
    if (Enemy_IsAnimFinished() != 0) {
        goto L_2160;
    }
    return 1;
L_2160:
    SCR_SetMetaLabel(0);
L_2168:
    E_L(m_vars, 0x1f20) = 0;
L_2174:
    E_L(m_vars, 0x1a5c) = 0;
    Enemy_GoalUpdate();
L_2194:
    return 2;
}

// _Enemy_State_DeathFall__9RS2_EnemyFv
// NONMATCHING: 97.5% register choice for loop constants and mo pointer
long RS2_Enemy::_Enemy_State_DeathFall() {
    long r29;
    long r30;
    float f29, f30, f31;
    object o1;
    object lt;
    object o3;
    long label = SCR_i_GetMetaLabel();
    if (label == 0x64) {
        goto L_46C;
    }
    if (label == 0x65) {
        goto L_5D8;
    }
    o1.m_handle = (void*)SCR_ObjMe_C();
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_Tutorial_Spoiler_UnregisterNPC(o1);
    Enemy_ResetAttack();
    E_L(m_vars, 0x1a3c) = 0;
    r29 = -1;
    ((RS2_Pawn_libs*)this)->Pawn_Component_Type_Display(4, 0);
    lt = ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))->TgtMgr_GetLockTarget();
    if ((void*)lt.m_handle == (void*)SCR_ObjMe_C()) {
        Enemy_ShowLifeBar(0);
    }
    E_F(m_vars, 0x4a4) = 0.0f;
    MDF_ControlApplySet_C((MDF*)E_P(m_initVars, 0x2d34), 0);
    {
        long k = E_L(m_vars, 0x24);
        if (k != 0x26) {
            goto L_374;
        }
        Enemy_Sfx_MovingAttackSmoke_SetActivity(2);
        if (E_F(m_vars, 0x4a0) > 4.8f) {
            r29 = Enemy_GetAnimDeathFromType(0x16);
            goto L_3EC;
        }
        r29 = Enemy_GetAnimDeathFromType(0x15);
        goto L_3EC;
L_374:
        if (k == 0xd) {
            goto L_384;
        }
        if (k != 0x28) {
            goto L_3A4;
        }
L_384:
        r29 = Enemy_GetAnimDeathFromType(0x16);
        goto L_3EC;
L_3A4:
        if (k != 0x11) {
            goto L_3C4;
        }
        Enemy_PlayAnimLiftDeathFall();
        goto L_3EC;
L_3C4:
        r29 = Enemy_GetAnimDeathFromType(0x15);
        E_F(m_vars, 0x4a0) = 0.0f;
    }
L_3EC:
    if (r29 != -1) {
        Enemy_PlayAnimForced(r29, 0.0f);
    }
    o3.m_handle = (void*)SCR_ObjMe_C();
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_EnemyInfo(o3, 0);
    E_L(m_vars, 0x200) = 0;
    Enemy_RemoveFromTargettingManager();
    Pawn_ActivateCollisionCylinder(0);
    E_L(m_vars, 0x4c0) = 1;
    SCR_SetMetaLabel(0x64);
L_46C:
    r29 = 0;
    f30 = -32.0f;
    f29 = 0.0f;
    r30 = 0;
    f31 = 0.7f;
    goto L_544;
L_490:
    if (r29++ == 0) {
        goto L_538;
    }
    return 1;
L_4A8:
    if (Enemy_IsAnimFinished() == 0) {
        goto L_4C4;
    }
    SCR_SetMetaLabel(0);
    goto L_544;
L_4C4:
    if (E_L(m_vars, 0x4c0) == 0) {
        goto L_538;
    }
    if (ACT_ItemCurTimeRatioGet_C((ACT*)E_P(m_vars, 0x18)) > f31) {
        E_L(m_vars, 0x4c0) = r30;
        DYN_ZDMFlagsSet_C((DYN*)E_P(m_initVars, 0x2d34), 0, 2, 0);
        MDF_ControlApplySet_C((MDF*)E_P(m_initVars, 0x2d34), 1);
        MTH_tt_Vector3 v;
        v.x = f29;
        v.y = f29;
        v.z = f30 * TIME_GetDT_C();
        DYN_SpeedSet_C((DYN*)E_P(m_initVars, 0x2d34), &v);
    }
L_538:
    if (r29-- != 0) {
        goto L_4A8;
    }
L_544:
    if (SCR_i_GetMetaLabel() != 0) {
        goto L_490;
    }
    if (E_L(m_vars, 0x4c0) != 0) {
        DYN_ZDMFlagsSet_C((DYN*)E_P(m_initVars, 0x2d34), 0, 2, 0);
        MDF_ControlApplySet_C((MDF*)E_P(m_initVars, 0x2d34), 1);
        MTH_tt_Vector3 v2;
        float z2 = -64.0f * TIME_GetDT_C();
        v2.x = 0.0f;
        v2.y = 0.0f;
        v2.z = z2;
        DYN_SpeedSet_C((DYN*)E_P(m_initVars, 0x2d34), &v2);
    }
    SCR_SetMetaLabel(0x65);
    SCR_InitMetaWait(2.0f);
    return 1;
L_5D8:
    if (SCR_b_CheckMetaWait() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    DYN_ZDMFlagsSet_C((DYN*)E_P(m_initVars, 0x2d34), 0, 0, 2);
    Enemy_PlaySound(1);
    ((RS2_Pawn_libs*)this)->Pawn_Component_Display(0);
    Enemy_Recycle();
    if (OBJ_IsDuplicated_C(m_obj) != 0) {
        Enemy_DetachWeapons();
        OBJ_Destroy_C(m_obj);
        OBJ* mo = m_obj;
        if ((void*)mo == SCR_go_GetInitObject()) {
            return 3;
        }
    }
    return 2;
}

// _Enemy_State_ImpactEarthquake__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_ImpactEarthquake() {
    Enemy_GoalUpdate();
    return 2;
}

// _Enemy_State_ShootAndRun__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_ShootAndRun() {
    return 2;
}

// _Enemy_State_DodgeEnemy__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_DodgeEnemy() {
    long n;
    if (SCR_i_GetMetaLabel() != 0x66) {
        long t = E_L(m_initVars, 0x100);
        long a;
        if ((unsigned long)(t - 5) <= 3) {
            goto L_740;
        }
        if (t < 1) {
            goto L_780;
        }
        if (t <= 4) {
            goto L_760;
        }
        goto L_780;
L_740:
        a = Enemy_GetAnimDodge(5);
        goto L_79C;
L_760:
        a = Enemy_GetAnimDodge(4);
        goto L_79C;
L_780:
        a = Enemy_GetAnimDodge(3);
L_79C:
        if (a == -1) {
            goto L_824;
        }
        Enemy_PlayAnimForced(a, 0.0f);
        SCR_SetMetaLabel(0x66);
    }
    n = 0;
    goto L_818;
L_7C4:
    if (n++ == 0) {
        goto L_80C;
    }
    return 1;
L_7DC:
    if (Enemy_IsAnimFinished() == 0) {
        goto L_7F8;
    }
    SCR_SetMetaLabel(0);
    goto L_818;
L_7F8:
    Enemy_SetRotationToTarget();
L_80C:
    if (n-- != 0) {
        goto L_7DC;
    }
L_818:
    if (SCR_i_GetMetaLabel() != 0) {
        goto L_7C4;
    }
L_824:
    if (Enemy_IsAttacking() != 0) {
        Enemy_GotoState_Attack();
    } else {
        Enemy_GoalUpdate();
    }
    return 2;
}

// _Enemy_State_Grab__9RS2_EnemyFv
// NONMATCHING: 99.9% stack slot order of temporaries in vAvgInit call
long RS2_Enemy::_Enemy_State_Grab() {
    MTH_tt_Vector3 p12;
    MTH_tt_Vector3 p18;
    object o;
    if (SCR_TrackTestTransition_C(1) != 0) {
        Enemy_ResetAttack();
        Enemy_StopCurrentAction();
        Enemy_PlayAnimWait();
        E_L(m_initVars, 0xA2C0) = 0;
        Enemy_PlayAnimGrab(0);
        long k = E_L(m_initVars, 0x4c);
        if (k != 3 && k != 6) {
            OBJ_PosGet_C(m_obj, &p18);
            vAvgInit(m_scr, ObjFromHandle((long)m_obj), *(MTH_tt_Matrix44*)((char*)m_initVars + 0xA280), *(vector*)&p18);
            OBJ_PosGet_C((OBJ*)E_P(m_vars, 0x179c), &p12);
            OBJ_PosSet_C(m_obj, &p12);
            OBJ_HieSetFather_C(m_obj, (OBJ*)E_P(m_vars, 0x179c));
            E_P(m_vars, 0x4fc) = OBJ_MDFGet_C(m_obj, 0x15, 0);
            MDF_ControlApplySet_C((MDF*)E_P(m_vars, 0x4fc), 0);
        }
    }
    if (SCR_TrackTestTransition_C(4) != 0) {
        if (Enemy_IsAnimFinished() != 0) {
            if (E_L(m_initVars, 0xA2C4) != 0) {
                OBJ_HieResetFather_C(m_obj);
                Enemy_GoalUpdate();
            }
        }
    }
    if (SCR_TrackTestTransition_C(2) != 0) {
        if (E_P(m_vars, 0x4fc) != 0) {
            MDF_ControlApplySet_C((MDF*)E_P(m_vars, 0x4fc), 1);
        }
        E_P(m_vars, 0x4fc) = 0;
    }
    return 2;
}

// _Enemy_State_Cover__9RS2_EnemyFv
long RS2_Enemy::_Enemy_State_Cover() {
    Enemy_GotoState_Wait();
    return 2;
}

// _Enemy_State_ProtectWeaken__9RS2_EnemyFv
// NONMATCHING: 99.9% branch displacement differs
long RS2_Enemy::_Enemy_State_ProtectWeaken() {
    if (SCR_TrackTestTransition_C(1) != 0) {
        E_L(m_vars, 0x4c0) = E_L(m_initVars, 0x2e28);
        if (Enemy_IsStateAllowParry() == 0) {
            E_L(m_initVars, 0x2e28) = 0;
        }
    }
    E_F(m_initVars, 0x2edc) = TIME_Get_C();
    E_L(m_initVars, 0x2e54) = E_L(m_initVars, 0x2e54) + 1;
    if (E_L(m_initVars, 0xb0) >= 4) {
        E_L(m_initVars, 0x2e2c) = E_L(m_initVars, 0x2e2c) + 1;
    } else {
        if (E_L(m_initVars, 0x2e2c) > 0) {
            E_L(m_initVars, 0x2e2c) = E_L(m_initVars, 0x2e2c) - 1;
        }
    }
    E_L(m_vars, 0x4c4) = Enemy_GetAnimProtect();
    if (E_L(m_vars, 0x4c4) != -1) {
        Enemy_SetRotationForProtect();
        Enemy_PlayAnim(E_L(m_vars, 0x4c4), 16.0f);
    }
    Enemy_Sfx_Deflect();
    if (SCR_TrackTestTransition_C(2) != 0) {
        E_L(m_initVars, 0x2e28) = E_L(m_vars, 0x4c0);
        E_L(m_vars, 0x8dc) = 0;
    }
    if (SCR_TrackTestTransition_C(4) != 0) {
        if (E_L(m_vars, 0x4c4) == -1 || Enemy_IsAnimFinished() != 0) {
            Enemy_GoalUpdate();
        } else {
            Enemy_SetRotationToTarget();
        }
    }
    return 2;
}


long RS2_Enemy::TRACK_Enemy_State_Init(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Init();
}
long RS2_Enemy::TRACK_Enemy_State_Move(void* self, unsigned long) {
    ((RS2_Enemy*)self)->Enemy_ProcessMove_Default();
    return 2;
}
long RS2_Enemy::TRACK_Enemy_State_Death(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Death();
}
long RS2_Enemy::TRACK_Enemy_PreTick(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_PreTick();
}
long RS2_Enemy::TRACK_Enemy_State_ProjectOnGround(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_ProjectOnGround();
}
long RS2_Enemy::TRACK_Enemy_State_GetUp(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_GetUp();
}
long RS2_Enemy::TRACK_Enemy_State_LyingOnGround(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_LyingOnGround();
}
long RS2_Enemy::TRACK_Enemy_State_Impact(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Impact();
}
long RS2_Enemy::TRACK_Enemy_State_Wait(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Wait();
}
long RS2_Enemy::TRACK_Enemy_State_Attack(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Attack();
}
long RS2_Enemy::TRACK_Enemy_State_Dodge(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Dodge();
}
long RS2_Enemy::TRACK_Enemy_State_Protect(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Protect();
}
long RS2_Enemy::TRACK_Enemy_State_Idle(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Idle();
}
long RS2_Enemy::TRACK_Enemy_State_MoveBackFast(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_MoveBackFast();
}
long RS2_Enemy::TRACK_Enemy_State_Enter(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Enter();
}
long RS2_Enemy::TRACK_Enemy_State_ProtectBroken(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_ProtectBroken();
}
long RS2_Enemy::TRACK_Enemy_State_Lift(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Lift();
}
long RS2_Enemy::TRACK_Enemy_State_Inactive(void* self, unsigned long) {
    return 2;
}
long RS2_Enemy::TRACK_Enemy_State_ImpactLift(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_ImpactLift();
}
long RS2_Enemy::TRACK_Enemy_State_DeathLift(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_DeathLift();
}
long RS2_Enemy::TRACK_Enemy_State_Falling(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Falling();
}
long RS2_Enemy::TRACK_Enemy_Action_Slash(void* self, unsigned long) {
    return 2;
}
long RS2_Enemy::TRACK_Enemy_Action_Shoot(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_Action_Shoot();
}
long RS2_Enemy::TRACK_Enemy_Action_Move(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_Action_Move();
}
long RS2_Enemy::TRACK_Enemy_Action_Kick(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_Action_Kick();
}
long RS2_Enemy::TRACK_Enemy_Action_Taunt(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_Action_Taunt();
}
long RS2_Enemy::TRACK_Enemy_Action_Shift(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_Action_Shift();
}
long RS2_Enemy::TRACK_Enemy_Action_GridMove(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_Action_GridMove();
}
long RS2_Enemy::TRACK_Enemy_Action_MoveBackAndTaunt(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_Action_MoveBackAndTaunt();
}
long RS2_Enemy::TRACK_Enemy_Action_RosaceMove(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_Action_RosaceMove();
}
long RS2_Enemy::TRACK_Enemy_State_ImpactShotOnGround(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_ImpactShotOnGround();
}
long RS2_Enemy::TRACK_Enemy_Action_Dodge(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_Action_Dodge();
}
long RS2_Enemy::TRACK_Enemy_State_CounterAttack(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_CounterAttack();
}
long RS2_Enemy::TRACK_Enemy_State_FinishKill_Synchro(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_FinishKill_Synchro();
}
long RS2_Enemy::TRACK_Enemy_State_Combo_Project(void* self, unsigned long) {
    ((RS2_Enemy*)self)->Enemy_GoalUpdate();
    return 2;
}
long RS2_Enemy::TRACK_Enemy_State_Defense(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_State_Defense();
}
long RS2_Enemy::TRACK_Enemy_Action_Combo(void* self, unsigned long) {
    return ((RS2_Enemy*)self)->_Enemy_Action_Combo();
}
