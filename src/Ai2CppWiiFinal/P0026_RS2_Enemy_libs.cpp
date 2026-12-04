#include "ai2cpp/interfaces.h"

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
struct S_PawnComponent {
    long f00; long f04; long f08; long f0C; long f10; long f14;
    long f18; long f1C; vector v20;
    S_PawnComponent();
    S_PawnComponent(const S_PawnComponent& o);
};
struct MDF;
struct S_FightEvent;
struct ViD_tt_Stock_;
struct SCR_tt_Trigger_;
struct MTH_tt_Matrix44 { float m[16]; MTH_tt_Matrix44() {} };

class RS2_Pawn_libs { public: void Pawn_Component_Type_Display(long, long); void Pawn_Component_Add(S_PawnComponent); void Pawn_Component_Display(long); };
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
float MTH_FloatLimit_C(float v, float lo, float hi);
void OBJ_ScaleSet_C(OBJ* o, float x, float y, float z);
void ZDE_SizeSet_C(ZDE* z, MTH_tt_Vector3* v);
struct EnemyAD {
    long f00;
    float f04;
    long f08;
    float f0C;
    long f10;
    float f14;
    long f18;
    long f1C;
    float f20;
    long f24;
    float f28;
    float f2C;
    float f30;
    long f34;
    float f38;
    long f3C;
    long f40;
    long f44;
    long f48;
    long f4C;
    long f50;
    long f54;
    long f58;
    long f5C;
    float f60;
    float f64;
    float f68;
    long f6C;
    long f70;
    float f74;
    long f78;
    long f7C;
    long f80;
    float f84;
    long f88;
    float f8C;
    long f90;
    long f94;
    long f98;
    float f9C;
    long fA0;
    float fA4;
    long fA8;
    float fAC;
    long fB0;
    float fB4;
    long fB8;
    long fBC;
    float fC0;
    long fC4;
    long fC8;
    float fCC;
    float fD0;
    float fD4;
    long fD8;
};
struct DYN;
struct ACT;
struct SCR_tt_Signal_ { long a; long b; long c; char pad[0x54 - 12]; };
void SCR_CBAdd_C(SCR* s, long id, SCR_tt_Signal_* sig);
VIS* MATANIM_CreateInstanceAnim_C(VIS* v, long a);
long ACT_KitMerge_C(ACT* a, ACT* b, long c);
void DYN_CrossableSet_C(DYN* d, long a, long b);
void DYN_MassSet_C(DYN* d, float f);
void DYN_FrictionSet_C(DYN* d, MTH_tt_Vector3* v);
struct COB;
void COB_CrossableSet_C(COB* c, long a, long b);
void DBG_TraceString_C(SCR* s, long a, char* c);
void DBG_TraceEOL_C(SCR* s, long a);
struct ACT;
void MDF_ControlApplySet_C(MDF* m, long a);
void DYN_ZDMFlagsSet_C(DYN* d, long a, long b, long c);
void DYN_FlagsSet_C(DYN* d, long a, long b);
long MTH_IntRand_C(long a, long b);
long MDF_IsApply_C(MDF* m);
void DYN_SpeedGet_C(DYN* d, MTH_tt_Vector3* v);
void DYN_SpeedSet_C(DYN* d, MTH_tt_Vector3* v);
void ACT_MBMoveGet_C(ACT* a, MTH_tt_Vector3* v);
void MTH_VecLocalToGlobal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float TIME_GetDT_C();
long MTH_VecNull_C(MTH_tt_Vector3* v);
#define ENEMY_IVAR(T, off) (*(T*)((char*)m_initVars + (off)))
class RS2_Pawn_Player_libs { public: long PawnPlr_GetDifficultyLevel(); };
class RS2_PickUpManager_libs { public: void PickUpManager_Use(object a, long b, long c, long d, long e, float f, object g, object h, long i); };
extern OBJ* lbl_1_bss_F4;
extern OBJ* lbl_1_bss_E4;
SCR_tt_Signal_ SCR_CreateSignal(SCR* s, char* n, long (*f)(void*, ViD_tt_Stock_&));
class RS2_SfxManager_libs { public: void SfxManager_RemoveEnemy(object o); };
class RS2_EnemyManager_libs { public: void EnemyManager_AddEnemy(object o); void EnemyManager_FullRemoveEnemy(object o); vector EnemyManager_SoftColCompute(object o); };
OBJ* SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
SCR* SCR_go_GetNativeObject(SCR* s);
void OBJ_HieSetFather_C(OBJ* a, OBJ* b);
void OBJ_RotationGetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_RotationSetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* p);
long SCR_IsModel_C(SCR* s, unsigned long id);
extern unsigned long lbl_1_bss_DC;
class RS2_Weapon_libs { public: vector Weapon_GetSfxOffset(); long Weapon_GetType(); };
class RS2_NativeVCall : public virtual SCR2CPP_Root {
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
};
OBJ* SCR_MainActorGet_C(long a);
void DYN_UnColRemove_C(DYN* d, OBJ* o);
long OBJ_IsDuplicated_C(OBJ* o);
long SCR_DataSetIdGet_C(SCR* s, char* name);
float SCR_DataSetFloatGet_C(SCR* s, long id, char* name, long idx, long& out);
long SCR_DataSetIntGet_C(SCR* s, long id, char* name, long idx, long& out);

object Global_DuplicateInMyWorld(SCR* scr, object a, object b, object c);
void* SKL_ObjGetByChannel_C(SKL* s, long c);
void OBJ_Destroy_C(OBJ* o);


class RS2_Enemy_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad8[0x78 - 0xC];
    void* m_vars;        // 0x78
    void* m_initVars;    // 0x7C
    void* m_staticVars;  // 0x80
    virtual ~RS2_Enemy_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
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
    virtual long Actor_CanFeedbackTargetting();
    virtual void Actor_GetSnapDistance();
    virtual void Actor_GetColDistance();
    virtual void Actor_GetAutoLockingRange();
    virtual void Actor_GetPointingZoneRadius();
    virtual void Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual void Actor_GetTimeOfDeath();
    virtual void Actor_GetDeathLatency();
    virtual void Actor_GetNumImpactAreas();
    virtual void Actor_GetImpactAreaObject(long);
    virtual void Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual void Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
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
    virtual long Enemy_CancelAttack();
    virtual void Enemy_OrderDelayAttack();
    virtual long Enemy_NeedToAttackNow();
    virtual long Enemy_CanStartAttack(float);
    virtual long Enemy_CanStartAttackSection(long);
    virtual long Enemy_ShouldShootWhileMoving();
    virtual long Enemy_ShouldStartBurst();
    virtual void Enemy_StartBurst();
    virtual void Enemy_UpdateBurst();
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
    void Enemy_InitializeWeaponComponent(long, object, object);
    void Enemy_SetCombo(long, long, long, long, float, float, long);
    void Enemy_SetAttackDescriptorFromOther(long, long, long, long, long, long, long);
    void Enemy_ResetAttackDescriptor();
    void Enemy_ResetComboDescriptor();
    void Enemy_Interaction_Initialize();
    long Enemy_OnDestroy(ViD_tt_Stock_&);
    void Enemy_PlayerSnapDistance_Initialize();
    void Enemy_ProcessDataSet_MainAttributes();
    void Enemy_ProcessDataSet_OpeningSystem();
    void Enemy_ProcessDataSet_HitReaction();
    void Enemy_ProcessDataSet_PickUp();
    long Enemy_AfterApplyAnimation(ViD_tt_Stock_&);
    void Enemy_SetLaskLockSwitchTime(float);
    float Enemy_GetLaskLockSwitchTime();
    void Enemy_AddPickUps(long, long, object);
    void Enemy_SpawnPickUps();
    void Enemy_Scale(float);
    void Enemy_RemoveFromTargettingManager();
    void Enemy_ErrorString(char* s);
    void Enemy_SetEnabledGravity(long a);
    void Enemy_Sfx_Initialize();
    static long TRIGGER_Enemy_OnDestroy(void* a, ViD_tt_Stock_& b);
    static long TRIGGER_Enemy_AfterApplyAnimation(void* a, ViD_tt_Stock_& b);

    long Enemy_IsActionGridMove();
    float Enemy_GetAnimDuration(long a);
};



#define ENEMY_VAR(T, off) (*(T*)((char*)m_vars + (off)))

void RS2_Enemy_libs::Enemy_SetGrenadeState(long s) {
    SCR2CPP_Context ctx(m_scr);
    switch (s) {
    case 3:
        Enemy_WeaponGrenadeShoot();
        ((RS2_Pawn_libs*)this)->Pawn_Component_Type_Display(ENEMY_VAR(long, 0x9c4), 0);
        ENEMY_VAR(long, 0x9d0) = 3;
        break;
    case 2:
        ((RS2_Pawn_libs*)this)->Pawn_Component_Type_Display(ENEMY_VAR(long, 0x9c4), 1);
        ENEMY_VAR(long, 0x9d0) = 2;
        break;
    case 1:
        ((RS2_Pawn_libs*)this)->Pawn_Component_Type_Display(ENEMY_VAR(long, 0x9c4), 0);
        ENEMY_VAR(long, 0x9d0) = 1;
        break;
    case 4:
        ENEMY_VAR(long, 0x9c0) = ENEMY_VAR(long, 0x9bc);
        ((RS2_Pawn_libs*)this)->Pawn_Component_Type_Display(ENEMY_VAR(long, 0x9c4), 0);
        ENEMY_VAR(long, 0x9d0) = 1;
        break;
    }
}


// NONMATCHING: 98.7% stack layout now exact; only the f00/f04 store sequence differs (original re-reads a.m_handle for the MDFGet call: two loads)
inline MTH_tt_Matrix44 IWC_RotOf(const object& o) { MTH_tt_Matrix44 r; OBJ_RotationGetM44_C((OBJ*)o.m_handle, &r); return r; }

void RS2_Enemy_libs::Enemy_InitializeWeaponComponent(long n, object a, object b) {
    SCR2CPP_Context ctx(m_scr);
    if (a.m_handle) {
        OBJ_HieSetFather_C((OBJ*)a.m_handle, (OBJ*)b.m_handle);
        {
            OBJ_RotationSetM44_C((OBJ*)a.m_handle, &IWC_RotOf(b));
            MTH_tt_Vector3 pos;
            OBJ_PosGet_C((OBJ*)b.m_handle, &pos);
            OBJ_PosSet_C((OBJ*)a.m_handle, &pos);
        }
        S_PawnComponent comp;
        comp.f00 = (long)a.m_handle;
        comp.f04 = (long)a.m_handle;
        comp.f14 = n;
        MDF* m = OBJ_MDFGet_C((OBJ*)a.m_handle, 0, 0);
        if (m && SCR_IsModel_C((SCR*)m, lbl_1_bss_DC)) {
            ((RS2_NativeVCall*)SCR_go_GetNativeObject((SCR*)m))->v45();
            comp.v20 = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)m))->Weapon_GetSfxOffset();
        }
        ((RS2_Pawn_libs*)this)->Pawn_Component_Add(comp);
        if (m && SCR_IsModel_C((SCR*)m, lbl_1_bss_DC)) {
            if (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)m))->Weapon_GetType() == 8) {
                ENEMY_VAR(long, 0x9c4) = n;
                Enemy_SetGrenadeState(4);
            }
        }
    }
}


// NONMATCHING: 85.6% register allocation of loop locals and zero temporaries
void RS2_Enemy_libs::Enemy_AttachWeapons() {
    SCR2CPP_Context ctx(m_scr);
    long z1 = 0;
    long z2 = 0;
    MDF* mdf = OBJ_MDFGet_C(SCR_ObjMe_C(), 6, 0);
    if (mdf) {
        for (long i = 0; i < 4; i++) {
            long off = i * 0x1c;
            if (ENEMY_VAR(OBJ*, 0x398 + off)) {
                if (OBJ_IsDuplicated_C(m_obj)) {
                    object r = Global_DuplicateInMyWorld(m_scr, ObjFromHandle((long)m_obj), ObjFromHandle((long)ENEMY_VAR(OBJ*, 0x398 + off)), ObjFromHandle((long)SCR_ObjMe_C()));
                    ENEMY_VAR(object, 0x398 + off) = r;
                    if (ENEMY_VAR(OBJ*, 0x3a4 + off)) {
                        object r2 = Global_DuplicateInMyWorld(m_scr, ObjFromHandle((long)m_obj), ObjFromHandle((long)ENEMY_VAR(OBJ*, 0x3a4 + off)), ObjFromHandle((long)SCR_ObjMe_C()));
                        ENEMY_VAR(object, 0x3a4 + off) = r2;
                    }
                }
                void* skl = SKL_ObjGetByChannel_C((SKL*)mdf, ENEMY_VAR(long, 0x39c + off));
                if (skl) {
                    Enemy_InitializeWeaponComponent(i + 1, ObjFromHandle((long)ENEMY_VAR(OBJ*, 0x398 + off)), ObjFromHandle((long)skl));
                    ENEMY_VAR(OBJ*, 0x3a0 + off) = (OBJ*)OBJ_MDFGet_C(ENEMY_VAR(OBJ*, 0x398 + off), 0xf, 0);
                    if (ENEMY_VAR(OBJ*, 0x3a4 + off)) {
                        MDF* mdf2 = OBJ_MDFGet_C(ENEMY_VAR(OBJ*, 0x398 + off), 6, 0);
                        void* skl2 = skl;
                        if (mdf2) {
                            skl2 = SKL_ObjGetByChannel_C((SKL*)mdf2, ENEMY_VAR(long, 0x3a8 + off));
                        }
                        if (skl2) {
                            vector zz(0.0f, 0.0f, 0.0f);
                            vector f(ENEMY_IVAR(float, 0x2d40), ENEMY_IVAR(float, 0x2d40), ENEMY_IVAR(float, 0x2d40));
                            object y;
                            y.m_handle = skl2;
                            object x;
                            x.m_handle = ENEMY_VAR(OBJ*, 0x3a4 + off);
                            Enemy_Sfx_InitializeWeaponTrail(x, y, f, zz);
                        }
                    }
                }
            } else {
                ENEMY_VAR(long, 0x3a0 + off) = z1;
                ENEMY_VAR(long, 0x3a4 + off) = z2;
            }
        }
    }
}


void RS2_Enemy_libs::Enemy_DetachWeapons() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 4; i++) {
        long off = i * 0x1c;
        if (*(OBJ**)((char*)m_vars + off + 0x398) && OBJ_IsDuplicated_C(*(OBJ**)((char*)m_vars + off + 0x398))) {
            OBJ_Destroy_C(*(OBJ**)((char*)m_vars + off + 0x398));
            if (*(OBJ**)((char*)m_vars + off + 0x3a4) && OBJ_IsDuplicated_C(*(OBJ**)((char*)m_vars + off + 0x3a4))) {
                OBJ_Destroy_C(*(OBJ**)((char*)m_vars + off + 0x3a4));
            }
        }
    }
}


void RS2_Enemy_libs::Enemy_SetCombo(long p1, long p2, long p3, long p4, float p5, float p6, long p7) {
    SCR2CPP_Context ctx(m_scr);
    long kind;
    if (p3 == 0) {
        if (p2 == 0) {
            kind = 0;
        } else {
            kind = 0x10;
        }
    } else {
        kind = 0x11;
        if (p3 == p2) {
            kind = 1;
        }
    }
#define SC_ENT(T, f) (*(T*)((char*)((char*)m_initVars + p1 * 0x210) + (f) + p3 * 0x2c))
    SC_ENT(long, 0x5858) = p7;
    SC_ENT(long, 0x5834) = p4;
    SC_ENT(long, 0x5840) = kind;
    SC_ENT(float, 0x584c) = p5;
    SC_ENT(float, 0x5850) = 0.0f;
    SC_ENT(float, 0x5854) = 0.0f;
    if (p6 > 0.0f) {
        if ((*(long*)((char*)m_initVars + p4 * 0xdc + 0x3004)) != -1) {
            SC_ENT(float, 0x5850) = Enemy_GetAnimDuration((*(long*)((char*)m_initVars + p4 * 0xdc + 0x3004)));
            SC_ENT(float, 0x5850) *= p6;
        }
        if ((*(long*)((char*)m_initVars + p4 * 0xdc + 0x3060)) != -1) {
            SC_ENT(float, 0x5854) = Enemy_GetAnimDuration((*(long*)((char*)m_initVars + p4 * 0xdc + 0x3060)));
            SC_ENT(float, 0x5854) *= p6;
        }
    }
#undef SC_ENT
}


void RS2_Enemy_libs::Enemy_SetAttackDescriptorFromOther(long p1, long p2, long p3, long p4, long p5, long p6, long p7) {
    SCR2CPP_Context ctx(m_scr);
    EnemyAD* d = (EnemyAD*)((char*)((char*)m_initVars + 0x2fd0) + p1 * 0xdc);
    EnemyAD* s = (EnemyAD*)((char*)((char*)m_initVars + 0x2fd0) + p2 * 0xdc);
    d->f00 = s->f00;
    d->f04 = s->f04;
    d->f08 = s->f08;
    d->f0C = s->f0C;
    d->f10 = s->f10;
    d->f14 = s->f14;
    d->f18 = s->f18;
    d->f1C = s->f1C;
    d->f20 = s->f20;
    d->f24 = s->f24;
    d->f28 = s->f28;
    d->f2C = s->f2C;
    d->f30 = s->f30;
    d->f34 = s->f34;
    d->f38 = s->f38;
    d->f3C = s->f3C;
    d->f40 = s->f40;
    d->f44 = s->f44;
    d->f48 = s->f48;
    d->f4C = s->f4C;
    d->f50 = s->f50;
    d->f54 = s->f54;
    d->f58 = s->f58;
    d->f5C = s->f5C;
    d->f60 = s->f60;
    d->f64 = s->f64;
    d->f68 = s->f68;
    d->f6C = s->f6C;
    d->f70 = s->f70;
    d->f74 = s->f74;
    d->f78 = s->f78;
    d->f7C = s->f7C;
    d->f80 = s->f80;
    d->f84 = s->f84;
    d->f88 = s->f88;
    d->f8C = s->f8C;
    d->f90 = s->f90;
    d->f94 = s->f94;
    d->f98 = s->f98;
    d->f9C = s->f9C;
    d->fA0 = s->fA0;
    d->fA4 = s->fA4;
    d->fA8 = s->fA8;
    d->fAC = s->fAC;
    d->fB0 = s->fB0;
    d->fB4 = s->fB4;
    d->fB8 = s->fB8;
    d->fBC = s->fBC;
    d->fC0 = s->fC0;
    d->fC4 = s->fC4;
    d->fC8 = s->fC8;
    d->fCC = s->fCC;
    d->fD0 = s->fD0;
    d->fD4 = s->fD4;
    d->fD8 = s->fD8;
    *(long*)((char*)((char*)m_initVars + p1 * 0xdc) + 0x2fd0) = p3;
    *(long*)((char*)((char*)m_initVars + p1 * 0xdc) + 0x2fe0) = p4;
    *(long*)((char*)((char*)m_initVars + p1 * 0xdc) + 0x3004) = p5;
    *(long*)((char*)((char*)m_initVars + p1 * 0xdc) + 0x3060) = p6;
    *(long*)((char*)((char*)m_initVars + p1 * 0xdc) + 0x3078) = p7;
}


void RS2_Enemy_libs::Enemy_ResetAttackDescriptor() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 0x2f; i++) {
#define RAD_E(T, f) (*(T*)((char*)((char*)m_initVars + i * 0xdc) + (f)))
        RAD_E(long, 0x300c) = 1;
        RAD_E(long, 0x3020) = 0;
        RAD_E(long, 0x301c) = 0;
        RAD_E(long, 0x3014) = 3;
        RAD_E(long, 0x3018) = 0;
        RAD_E(long, 0x3010) = 1;
        RAD_E(long, 0x3024) = -1;
        RAD_E(long, 0x3094) = 2;
        RAD_E(long, 0x3098) = 2;
        RAD_E(long, 0x3028) = 2;
        RAD_E(long, 0x303c) = 1;
        RAD_E(long, 0x3040) = 1;
        RAD_E(float, 0x3044) = 1.0f;
        RAD_E(float, 0x3030) = 3.5f;
        RAD_E(long, 0x2fd0) = -1;
        RAD_E(float, 0x2fd4) = -0.5f;
        RAD_E(long, 0x2fd8) = 1;
        RAD_E(long, 0x2ff4) = 1;
        RAD_E(float, 0x2ff8) = 0.0f;
        RAD_E(float, 0x2ffc) = 1.0f;
        RAD_E(long, 0x3004) = -1;
        RAD_E(float, 0x3000) = 4.0f;
        RAD_E(float, 0x3038) = 0.0f;
        RAD_E(long, 0x302c) = 0;
        RAD_E(long, 0x3050) = 1;
        RAD_E(long, 0x3058) = 1;
        RAD_E(float, 0x305c) = 7.0f;
        RAD_E(long, 0x3048) = 0;
        RAD_E(long, 0x304c) = 0;
        RAD_E(float, 0x3054) = 1.0f;
        RAD_E(float, 0x2fdc) = 1.0f;
        RAD_E(float, 0x309c) = 45.0f;
        RAD_E(float, 0x30a0) = 45.0f;
        RAD_E(float, 0x30a4) = 0.3f;
        RAD_E(long, 0x3060) = -1;
        RAD_E(long, 0x3064) = -1;
        RAD_E(long, 0x3068) = -1;
        RAD_E(long, 0x3070) = 0;
        RAD_E(float, 0x3074) = 1.0f;
        RAD_E(long, 0x3078) = -1;
        RAD_E(float, 0x307c) = 0.0f;
        RAD_E(long, 0x3080) = 0;
        RAD_E(float, 0x3084) = 1.0f;
        RAD_E(long, 0x3088) = 0;
        RAD_E(long, 0x308c) = 0;
        RAD_E(float, 0x3090) = 0.0f;
        RAD_E(long, 0x30a8) = 0;
#undef RAD_E
    }
}


void RS2_Enemy_libs::Enemy_InitiliazeAttackDescriptor() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ResetAttackDescriptor();
}


struct EnCmb { long a00; long a04; long a08; long a0C; float a10; long a14; float a18; float a1C; float a20; long a24; long a28; };
struct EnIV5834 { char pad[0x5834]; EnCmb cmb[0x24][12]; };

void RS2_Enemy_libs::Enemy_ResetComboDescriptor() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 0x24; i++) {
        for (long j = 0; j < 12; j++) {
            ((EnIV5834*)m_initVars)->cmb[i][j].a00 = -1;
            ((EnIV5834*)m_initVars)->cmb[i][j].a0C = 0;
            ((EnIV5834*)m_initVars)->cmb[i][j].a10 = 0.0f;
            ((EnIV5834*)m_initVars)->cmb[i][j].a18 = 0.0f;
            ((EnIV5834*)m_initVars)->cmb[i][j].a1C = 0.0f;
            ((EnIV5834*)m_initVars)->cmb[i][j].a20 = 0.0f;
            ((EnIV5834*)m_initVars)->cmb[i][j].a24 = 1;
        }
    }
}


void RS2_Enemy_libs::Enemy_InitiliazeComboDescriptor() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ResetComboDescriptor();
}


void RS2_Enemy_libs::Enemy_InitiliazeSettings() {
    SCR2CPP_Context ctx(m_scr);
    ENEMY_VAR(long, 0x1aa8) = 15;
    ENEMY_VAR(long, 0x1aac) = 5;
    ENEMY_VAR(float, 0x1ab0) = 50.0f;
    ENEMY_VAR(float, 0x1ab4) = 0.0f;
    ENEMY_VAR(float, 0x1ab8) = 50.0f;
    ENEMY_VAR(long, 0x1abc) = 28;
    ENEMY_VAR(long, 0x1ac0) = 5;
    ENEMY_VAR(float, 0x1ac4) = 50.0f;
    ENEMY_VAR(float, 0x1ac8) = 0.0f;
    ENEMY_VAR(float, 0x1acc) = 50.0f;
    ENEMY_VAR(long, 0x1b48) = 13;
    ENEMY_VAR(long, 0x1b4c) = 7;
    ENEMY_VAR(float, 0x1b50) = 50.0f;
    ENEMY_VAR(float, 0x1b54) = 12.5f;
    ENEMY_VAR(float, 0x1b58) = 12.5f;
    ENEMY_VAR(long, 0x1b5c) = 14;
    ENEMY_VAR(long, 0x1b60) = 7;
    ENEMY_VAR(float, 0x1b64) = -25.0f;
    ENEMY_VAR(float, 0x1b68) = 12.5f;
    ENEMY_VAR(float, 0x1b6c) = 12.5f;
    ENEMY_VAR(long, 0x1b70) = 18;
    ENEMY_VAR(long, 0x1b74) = 5;
    ENEMY_VAR(float, 0x1b78) = -50.0f;
    ENEMY_VAR(float, 0x1b7c) = 0.0f;
    ENEMY_VAR(float, 0x1b80) = -10.0f;
    ENEMY_VAR(long, 0x1b84) = 33;
    ENEMY_VAR(long, 0x1b88) = 5;
    ENEMY_VAR(float, 0x1b8c) = 0.0f;
    ENEMY_VAR(float, 0x1b90) = 0.0f;
    ENEMY_VAR(float, 0x1b94) = -50.0f;
    ENEMY_VAR(long, 0x1f20) = 0;
    ENEMY_VAR(float, 0x1f1c) = 0.0f;
    ENEMY_VAR(long, 0x0) = 0;
}


void RS2_Enemy_libs::Enemy_InitializeArmour() {
    SCR2CPP_Context ctx(m_scr);
    ENEMY_VAR(long, 0x614) = 0;
    ENEMY_VAR(long, 0x618) = 0;
    ENEMY_VAR(long, 0x61c) = 0;
}


void RS2_Enemy_libs::Enemy_InitializeDrone() {
    SCR2CPP_Context ctx(m_scr);
}


void RS2_Enemy_libs::Enemy_FinishKill_Initialize() {
    SCR2CPP_Context ctx(m_scr);
    ENEMY_VAR(long, 0x17d8) = 472;
    ENEMY_VAR(long, 0x17dc) = 309;
    ENEMY_VAR(float, 0x17e0) = 2.0f;
    ENEMY_VAR(long, 0x17e4) = 0;
    ENEMY_VAR(long, 0x17e8) = 1;
    ENEMY_VAR(float, 0x17ec) = 1.0f;
    ENEMY_VAR(long, 0x17f0) = 473;
    ENEMY_VAR(long, 0x17f4) = 310;
    ENEMY_VAR(float, 0x17f8) = 2.5f;
    ENEMY_VAR(long, 0x17fc) = 0;
    ENEMY_VAR(long, 0x1800) = 1;
    ENEMY_VAR(float, 0x1804) = 0.5f;
    ENEMY_VAR(long, 0x1808) = 474;
    ENEMY_VAR(long, 0x180c) = 311;
    ENEMY_VAR(float, 0x1810) = 2.5f;
    ENEMY_VAR(long, 0x1814) = 0;
    ENEMY_VAR(long, 0x1818) = 1;
    ENEMY_VAR(float, 0x181c) = 1.0f;
    ENEMY_VAR(long, 0x1820) = 475;
    ENEMY_VAR(long, 0x1824) = 312;
    ENEMY_VAR(float, 0x1828) = 4.0999999f;
    ENEMY_VAR(long, 0x182c) = 0;
    ENEMY_VAR(long, 0x1830) = 1;
    ENEMY_VAR(float, 0x1834) = 1.0f;
    ENEMY_VAR(long, 0x1838) = 476;
    ENEMY_VAR(long, 0x183c) = 313;
    ENEMY_VAR(float, 0x1840) = 2.5f;
    ENEMY_VAR(long, 0x1844) = 0;
    ENEMY_VAR(long, 0x1848) = 1;
    ENEMY_VAR(float, 0x184c) = 0.550000012f;
    ENEMY_VAR(long, 0x1850) = 478;
    ENEMY_VAR(long, 0x1854) = 315;
    ENEMY_VAR(float, 0x1858) = 2.5f;
    ENEMY_VAR(long, 0x185c) = 1;
    ENEMY_VAR(long, 0x1860) = 1;
    ENEMY_VAR(float, 0x1864) = 0.850000024f;
    ENEMY_VAR(long, 0x1868) = 480;
    ENEMY_VAR(long, 0x186c) = 317;
    ENEMY_VAR(float, 0x1870) = 2.5f;
    ENEMY_VAR(long, 0x1874) = 0;
    ENEMY_VAR(long, 0x1878) = 1;
    ENEMY_VAR(float, 0x187c) = 1.0f;
    ENEMY_VAR(long, 0x1880) = 482;
    ENEMY_VAR(long, 0x1884) = 319;
    ENEMY_VAR(float, 0x1888) = 2.5999999f;
    ENEMY_VAR(long, 0x188c) = 0;
    ENEMY_VAR(long, 0x1890) = 0;
    ENEMY_VAR(float, 0x1894) = 0.349999994f;
    ENEMY_VAR(long, 0x1898) = 468;
    ENEMY_VAR(long, 0x189c) = 305;
    ENEMY_VAR(float, 0x18a0) = 2.5f;
    ENEMY_VAR(long, 0x18a4) = 0;
    ENEMY_VAR(long, 0x18a8) = 1;
    ENEMY_VAR(float, 0x18ac) = 0.779999971f;
    ENEMY_VAR(long, 0x18b0) = 469;
    ENEMY_VAR(long, 0x18b4) = 306;
    ENEMY_VAR(float, 0x18b8) = 2.5f;
    ENEMY_VAR(long, 0x18bc) = 0;
    ENEMY_VAR(long, 0x18c0) = 1;
    ENEMY_VAR(float, 0x18c4) = 0.349999994f;
    ENEMY_VAR(long, 0x18c8) = 471;
    ENEMY_VAR(long, 0x18cc) = 308;
    ENEMY_VAR(float, 0x18d0) = 2.0f;
    ENEMY_VAR(long, 0x18d4) = 0;
    ENEMY_VAR(long, 0x18d8) = 1;
    ENEMY_VAR(float, 0x18dc) = 1.0f;
    ENEMY_VAR(long, 0x18f8) = 11;
    ENEMY_VAR(long, 0x18fc) = 4;
    ENEMY_VAR(long, 0x1900) = 4;
    ENEMY_VAR(long, 0x1904) = 4;
    ENEMY_VAR(long, 0x1908) = 0;
    ENEMY_VAR(long, 0x190c) = 1;
    ENEMY_VAR(long, 0x1910) = 1;
    ENEMY_VAR(long, 0x1914) = 3;
    ENEMY_VAR(long, 0x1918) = 0;
    ENEMY_VAR(long, 0x191c) = 0;
    ENEMY_VAR(long, 0x1920) = 1;
    ENEMY_VAR(long, 0x1924) = 5;
    ENEMY_VAR(long, 0x1928) = 5;
    ENEMY_VAR(long, 0x192c) = 0;
    ENEMY_VAR(long, 0x1930) = 7;
    ENEMY_VAR(long, 0x1934) = 7;
    ENEMY_VAR(long, 0x1938) = 3;
    ENEMY_VAR(long, 0x193c) = 2;
    ENEMY_VAR(long, 0x1940) = 2;
    ENEMY_VAR(long, 0x1944) = 1;
    ENEMY_VAR(long, 0x1948) = 6;
    ENEMY_VAR(long, 0x194c) = 6;
    ENEMY_VAR(long, 0x1950) = 3;
    ENEMY_VAR(long, 0x1954) = 3;
    ENEMY_VAR(long, 0x1958) = 3;
    ENEMY_VAR(long, 0x195c) = 0;
    ENEMY_VAR(long, 0x1960) = -1;
    ENEMY_VAR(long, 0x1964) = 8;
    ENEMY_VAR(long, 0x1968) = 1;
    ENEMY_VAR(long, 0x196c) = -1;
    ENEMY_VAR(long, 0x1970) = 9;
    ENEMY_VAR(long, 0x1974) = 3;
    ENEMY_VAR(long, 0x1978) = -1;
    ENEMY_VAR(long, 0x197c) = 10;
}


void RS2_Enemy_libs::Enemy_Interaction_Initialize() {
    SCR2CPP_Context ctx(m_scr);
}


long RS2_Enemy_libs::Enemy_OnDestroy(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Enemy_RemoveFromTargettingManager();
    object me;
    me.m_handle = SCR_ObjMe_C();
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_RemoveEnemy(me);
    object me2;
    me2.m_handle = SCR_ObjMe_C();
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_FullRemoveEnemy(me2);
    MDF* o = OBJ_MDFGet_C(m_obj, 0x15, 0);
    if (o) {
        OBJ* actor = SCR_MainActorGet_C(0);
        if (actor) {
            DYN_UnColRemove_C((DYN*)o, actor);
        }
    }
    return 0;
}


void RS2_Enemy_libs::Enemy_PlayerSnapDistance_Initialize() {
    SCR2CPP_Context ctx(m_scr);
    MDF* m = OBJ_MDFGet_C(m_obj, 0x13, 1);
    if (m) {
        float f = *(float*)((char*)m_initVars + 0x2d28) - 0.5f;
        MTH_tt_Vector3 v;
        v.x = f;
        v.y = f;
        v.z = f;
        ZDE_SizeSet_C((ZDE*)m, &v);
    }
}


void RS2_Enemy_libs::Enemy_ProcessDataSet_MainAttributes() {
    SCR2CPP_Context ctx(m_scr);
    if (ENEMY_IVAR(long, 0x2d38) == 0) {
        ENEMY_IVAR(long, 0x2d38) = SCR_DataSetIdGet_C(m_scr, "Enemy_MainAttributes_Template");
    }
    long l = 0;
    ENEMY_IVAR(float, 0x2d40) = SCR_DataSetFloatGet_C(m_scr, ENEMY_IVAR(long, 0x2d38), "fSizeScale", 0, l);
    ENEMY_VAR(float, 0x97c) = SCR_DataSetFloatGet_C(m_scr, ENEMY_IVAR(long, 0x2d38), "fChancesToLaunchSGB", 0, l);
    ENEMY_IVAR(float, 0x2d48) = SCR_DataSetFloatGet_C(m_scr, ENEMY_IVAR(long, 0x2d38), "fColorAnimFactor", 0, l);
    ENEMY_IVAR(float, 0x2d4c) = SCR_DataSetFloatGet_C(m_scr, ENEMY_IVAR(long, 0x2d38), "fHiddenMoveCoef", 0, l);
}


void RS2_Enemy_libs::Enemy_ProcessDataSet_OpeningSystem() {
    SCR2CPP_Context ctx(m_scr);
    if (ENEMY_VAR(long, 0x173c) == 0) {
        Enemy_ErrorString("Are you sure you don't want to define specific opening system parameters for this NPC ??");
        return;
    }
    long l = 0;
    ENEMY_VAR(float, 0x1740) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_GaugeDecreaseRate", 0, l);
    ENEMY_VAR(float, 0x1744) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_IncreaseCoolDownDuration", 0, l);
    ENEMY_VAR(float, 0x1748) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_DecreaseCoolDownDuration", 0, l);
    ENEMY_VAR(float, 0x174c) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_StunCoolDownDuration", 0, l);
    ENEMY_VAR(float, 0x1750) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_Player_SlashMedium_Impacted_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x1754) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_Player_SlashMedium_Parried_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x1758) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_Player_SlashStrong_Impacted_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x175c) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_Player_SlashStrong_Parried_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x1760) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_Player_Slash_Missed_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x1764) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_Player_Shoot_Impacted_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x1768) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_Player_Shoot_Parried_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x176c) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_Player_Shoot_Missed_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x1770) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_Player_ComboEnd_Success_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x1774) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_Player_ComboEnd_Missed_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x1778) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_Player_Counter", 0, l);
    ENEMY_VAR(float, 0x177c) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_NPC_Slash_Impacted_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x1780) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_NPC_Slash_Parried_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x1784) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_NPC_Shoot_Impacted_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x1788) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_NPC_Shoot_Parried_GaugeIncrease", 0, l);
    ENEMY_VAR(float, 0x178c) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x173c), "f_OS_NPC_Taunt_GaugeIncrease", 0, l);
}


void RS2_Enemy_libs::Enemy_ProcessDataSet_HitReaction() {
    SCR2CPP_Context ctx(m_scr);
    if (ENEMY_VAR(long, 0x1e94) == 0) {
        ENEMY_VAR(long, 0x1e94) = SCR_DataSetIdGet_C(m_scr, "Enemy_HitReaction_Template");
    }
    long l = 0;
    ENEMY_VAR(float, 0x1e98) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e94), "fStrongReactionThreshold", 0, l);
    ENEMY_VAR(float, 0x1e9c) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e94), "fProjectionReactionThreshold", 0, l);
    ENEMY_VAR(float, 0x1f24) = 0.0f;
    for (long i = 1; i < 5; i++) {
        long off = i * 4;
        *(float*)((char*)m_vars + off + 0x1f24) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e94), "afImpactEffectDuration", i - 1, l);
    }
}


static char lbl_1_rodata_AF4[] = "Enemy_DifficultyLevel_Template";
static char lbl_1_rodata_B14[] = "fImpactEffectCoef";
static char lbl_1_rodata_B28[] = "fMaxHealth";
static char lbl_1_rodata_B34[] = "fCriticalLifeThreshold";
static char lbl_1_rodata_B4C[] = "fDefenseWaitDurationStartMin";
static char lbl_1_rodata_B6C[] = "fDefenseWaitDurationStartMax";
static char lbl_1_rodata_B8C[] = "fCloseCombaFor1Ticket";
static char lbl_1_rodata_BA4[] = "fCloseCombaFor2Tickets";
static char lbl_1_rodata_BBC[] = "fCloseCombaFor3Tickets";
static char lbl_1_rodata_BD4[] = "fDamageSlashLight";
static char lbl_1_rodata_BE8[] = "fDamageSlashMedium";
static char lbl_1_rodata_BFC[] = "fDamageSlashStrong";
static char lbl_1_rodata_C10[] = "fDamageSlashMperade";
// original references these data blobs one by one (they belong to other units): no pooling here
#pragma push
#pragma pool_data off
void RS2_Enemy_libs::Enemy_ProcessDataSet_DifficultyLevel() {
    SCR2CPP_Context ctx(m_scr);
    if (ENEMY_VAR(long, 0x1e2c) == 0) {
        ENEMY_VAR(long, 0x1e2c) = SCR_DataSetIdGet_C(m_scr, lbl_1_rodata_AF4);
    }
    long l = 0;
    long diff = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0)))->PawnPlr_GetDifficultyLevel();
    long idx = diff - 1;
    for (long k = 1; k < 5; k++) {
        float f = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_B14, idx, l);
        long off = k * 4;
        float cur = *(float*)((char*)m_vars + off + 0x1f24);
        *(float*)((char*)m_vars + off + 0x1f24) = cur * f;
    }
    ENEMY_VAR(float, 0x4) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_B28, idx, l);
    ENEMY_VAR(float, 0x1798) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_B34, idx, l);
    ENEMY_VAR(float, 0x1e30) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_B4C, idx, l);
    ENEMY_VAR(float, 0x1e34) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_B6C, idx, l);
    ENEMY_VAR(float, 0x1e38) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_B8C, idx, l);
    ENEMY_VAR(float, 0x1e3c) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_BA4, idx, l);
    ENEMY_VAR(float, 0x1e40) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_BBC, idx, l);
    ENEMY_VAR(float, 0x1e44) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_BD4, idx, l);
    ENEMY_VAR(float, 0x1e48) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_BE8, idx, l);
    ENEMY_VAR(float, 0x1e4c) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_BFC, idx, l);
    ENEMY_VAR(float, 0x1e50) = SCR_DataSetFloatGet_C(m_scr, ENEMY_VAR(long, 0x1e2c), lbl_1_rodata_C10, idx, l);
}
#pragma pop


void RS2_Enemy_libs::Enemy_ProcessDataSet_PickUp() {
    SCR2CPP_Context ctx(m_scr);
    if (ENEMY_VAR(long, 0x1df0) == 0) {
        Enemy_ErrorString("Are you sure you don't want to define specific  PickUp parameters for this NPC ??");
        return;
    }
    long l = 0;
    ENEMY_VAR(long, 0x1df4) = SCR_DataSetIntGet_C(m_scr, ENEMY_VAR(long, 0x1df0), "iXp", 0, l);
    ENEMY_VAR(long, 0x1df8) = SCR_DataSetIntGet_C(m_scr, ENEMY_VAR(long, 0x1df0), "iDropAmmoMagnumQty", 0, l);
    ENEMY_VAR(long, 0x1dfc) = SCR_DataSetIntGet_C(m_scr, ENEMY_VAR(long, 0x1df0), "iDropAmmoShotgunQty", 0, l);
    ENEMY_VAR(long, 0x1e00) = SCR_DataSetIntGet_C(m_scr, ENEMY_VAR(long, 0x1df0), "iDropAmmoThommygunQty", 0, l);
    ENEMY_VAR(long, 0x1e04) = SCR_DataSetIntGet_C(m_scr, ENEMY_VAR(long, 0x1df0), "iDropAmmoWinchesterQty", 0, l);
}


inline vector DynSpeedOf(DYN* d) { vector r; DYN_SpeedGet_C(d, &r); return r; }
inline vector AAA_MBMoveOf(ACT* a) { vector r; ACT_MBMoveGet_C(a, &r); return r; }
inline vector AAA_L2G(OBJ* o, const vector& v) { vector r; MTH_VecLocalToGlobal_C(o, (MTH_tt_Vector3*)&v, &r); return r; }
inline void AAA_SpeedSet(DYN* d, const vector& v) { DYN_SpeedSet_C(d, (MTH_tt_Vector3*)&v); }
inline object AAA_ObjMe() { return ObjFromHandle((long)SCR_ObjMe_C()); }
// NONMATCHING: 98.5% only the scheduling of one addi r3,r1,0x84 (v84 address) differs
long RS2_Enemy_libs::Enemy_AfterApplyAnimation(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (ENEMY_VAR(long, 0x18) && MDF_IsApply_C((MDF*)ENEMY_IVAR(long, 0x2d34))) {
        vector v84(0.0f, 0.0f, 0.0f);
        vector v78 = DynSpeedOf((DYN*)ENEMY_IVAR(long, 0x2d34)) - *(vector*)((char*)m_vars + 0x1f5c);
        if (v78.z > 0.0f) {
            v78.z = 0.0f;
        }
        if (!Enemy_IsActionGridMove()) {
            v84 = AAA_L2G((OBJ*)m_obj, AAA_MBMoveOf((ACT*)ENEMY_VAR(void*, 0x18)));
            float dt = TIME_GetDT_C();
            v84.x = v84.x / dt;
            v84.y = v84.y / dt;
            v84.z = v84.z / dt;
            v84 += *(vector*)((char*)m_vars + 0x1f44);
            v84 += *(vector*)((char*)m_vars + 0x1f50);
            *(vector*)((char*)m_vars + 0x1f5c) = v84;
        }
        if (ENEMY_VAR(long, 0x1a38)) {
            v84.z = v84.z + v78.z;
        }
        if (MTH_VecNull_C((MTH_tt_Vector3*)((char*)m_initVars + 0x18))) {
            AAA_SpeedSet((DYN*)ENEMY_IVAR(long, 0x2d34), v84 + ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_SoftColCompute(AAA_ObjMe()));
        } else {
            AAA_SpeedSet((DYN*)ENEMY_IVAR(long, 0x2d34), v84 + *(vector*)((char*)m_initVars + 0x18));
        }
        *(vector*)((char*)m_vars + 0x1f44) = vector(0.0f, 0.0f, 0.0f);
        *(vector*)((char*)m_vars + 0x1f50) = vector(0.0f, 0.0f, 0.0f);
        *(vector*)((char*)m_initVars + 0x18) = vector(0.0f, 0.0f, 0.0f);
    }
    return 1;
}


// NONMATCHING: 99.4% extra vector temporaries change the stack frame
void RS2_Enemy_libs::Enemy_Initialize() {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_Signal_ s1;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&s1, m_scr, "Enemy_OnDestroy", &RS2_Enemy_libs::TRIGGER_Enemy_OnDestroy);
    SCR_CBAdd_C(m_scr, (0xe << 16) - 1, &s1);
    ENEMY_VAR(MDF*, 0x18) = OBJ_MDFGet_C(m_obj, 0xf, 0);
    ENEMY_IVAR(MDF*, 0x2d34) = OBJ_MDFGet_C(m_obj, 0x15, 0);
    if (lbl_1_bss_E4) {
        ENEMY_IVAR(MDF*, 0x2e04) = OBJ_MDFGet_C(lbl_1_bss_E4, 0xf, 0);
        if (ENEMY_IVAR(MDF*, 0x2e04)) {
            ACT_KitMerge_C((ACT*)ENEMY_VAR(MDF*, 0x18), (ACT*)ENEMY_IVAR(MDF*, 0x2e04), 1);
        }
    }
    SCR_tt_Signal_ s2;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&s2, m_scr, "Enemy_AfterApplyAnimation", &RS2_Enemy_libs::TRIGGER_Enemy_AfterApplyAnimation);
    SCR_CBAdd_C((SCR*)ENEMY_VAR(MDF*, 0x18), (3 << 16) - 1, &s2);
    Enemy_InitiliazeAttackDescriptor();
    Enemy_InitiliazeComboDescriptor();
    Enemy_InitiliazeSettings();
    Enemy_InitializeArmour();
    Enemy_InitializeDrone();
    Enemy_FinishKill_Initialize();
    Enemy_PlayerSnapDistance_Initialize();
    MDF* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
    void* skl = SKL_ObjGetByChannel_C((SKL*)mdf, 2);
    if (!skl) {
        skl = SKL_ObjGetByChannel_C((SKL*)mdf, 0);
    }
    S_PawnComponent comp;
    comp.f14 = 0;
    comp.f00 = (long)SCR_ObjMe_C();
    comp.f04 = (long)skl;
    ((RS2_Pawn_libs*)this)->Pawn_Component_Add(comp);
    MDF* m3 = OBJ_MDFGet_C((OBJ*)comp.f04, 3, 0);
    if (m3) {
        ENEMY_VAR(VIS*, 0x10c) = MATANIM_CreateInstanceAnim_C((VIS*)m3, 0);
    } else {
        ENEMY_VAR(long, 0x10c) = 0;
    }
    Enemy_Sfx_Initialize();
    ENEMY_VAR(float, 0x8) = ENEMY_VAR(float, 0x4);
    if (ENEMY_IVAR(long, 0x2d34)) {
        DYN_ZDMFlagsSet_C((DYN*)ENEMY_IVAR(long, 0x2d34), 0, 0, 2);
        DYN_FlagsSet_C((DYN*)ENEMY_IVAR(long, 0x2d34), 0x40, 1);
        vector fr(1.0f, 1.0f, 0.0f);
        DYN_FrictionSet_C((DYN*)ENEMY_IVAR(long, 0x2d34), &fr);
        DYN_MassSet_C((DYN*)ENEMY_IVAR(long, 0x2d34), 80.0f);
        DYN_CrossableSet_C((DYN*)ENEMY_IVAR(long, 0x2d34), 0, -1);
        Enemy_SetEnabledGravity(0);
        vector sp(0.0f, 0.0f, 0.0f);
        DYN_SpeedSet_C((DYN*)ENEMY_IVAR(long, 0x2d34), &sp);
        ENEMY_VAR(long, 0x1a38) = 1;
    }
    MDF* m14 = OBJ_MDFGet_C(m_obj, 0x14, 0);
    if (m14) {
        COB_CrossableSet_C((COB*)m14, 1, 0);
    }
    SCR* em = *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c);
    if (em) {
        object me;
        me.m_handle = SCR_ObjMe_C();
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(em))->EnemyManager_AddEnemy(me);
    } else {
        DBG_TraceString_C(m_scr, 0xf, "WARNING : ENEMY INITIALIZING BEFORE MANAGER");
        DBG_TraceEOL_C(m_scr, 0xf);
    }
    ENEMY_VAR(long, 0x458) = 0;
    ENEMY_VAR(float, 0x1e58) = -10000.0f;
    ENEMY_VAR(vector, 0x1e5c) = vector(0.0f, 0.0f, 1.0f);
    ENEMY_VAR(long, 0x470) = ENEMY_IVAR(long, 0x2de8);
    Enemy_AttachWeapons();
    Pawn_AddImpactArea(3, 1, 0x1d, vector(0.0f, 0.0f, 0.0f), vector(0.5f, 0.16666667f, 0.0f), vector(0.0f, 0.0f, 0.0f));
    Pawn_AddImpactArea(8, 2, 0xe, vector(0.0f, 0.0f, 0.0f), vector(0.5f, 0.5f, 0.0f), vector(0.5f, 0.5f, 0.0f));
    Pawn_AddImpactArea(9, 4, 2, vector(-0.35f, 0.1f, 0.0f), vector(0.5f, 0.75f, 0.0f), vector(0.0f, 0.0f, 0.0f));
    ENEMY_VAR(long, 0x974) = 0;
    ENEMY_VAR(long, 0x970) = 0;
    ENEMY_VAR(float, 0x980) = 0.0f;
}


void RS2_Enemy_libs::Enemy_SetLaskLockSwitchTime(float f) {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_initVars + 0x2d24) = f;
}


float RS2_Enemy_libs::Enemy_GetLaskLockSwitchTime() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0x2d24);
}


void RS2_Enemy_libs::Enemy_AddPickUps(long a, long b, object o) {
    SCR2CPP_Context ctx(m_scr);
    ENEMY_VAR(object, 0x2b8c) = o;
}


void RS2_Enemy_libs::Enemy_SpawnPickUps() {
    SCR2CPP_Context ctx(m_scr);
    if (ENEMY_VAR(long, 0x2b90)) {
        return;
    }
    if (ENEMY_VAR(long, 0x1df8) > 0) {
        ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_F4, 0, 0)))->PickUpManager_Use(ObjFromHandle((long)SCR_ObjMe_C()), 4, ENEMY_VAR(long, 0x1df8), 1, 8, 2.0f, object(), object(), 0);
    }
    if (ENEMY_VAR(long, 0x1dfc) > 0) {
        ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_F4, 0, 0)))->PickUpManager_Use(ObjFromHandle((long)SCR_ObjMe_C()), 5, ENEMY_VAR(long, 0x1dfc), 1, 8, 2.0f, object(), object(), 0);
    }
    if (ENEMY_VAR(long, 0x1e00) > 0) {
        ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_F4, 0, 0)))->PickUpManager_Use(ObjFromHandle((long)SCR_ObjMe_C()), 8, ENEMY_VAR(long, 0x1e00), 1, 8, 2.0f, object(), object(), 0);
    }
    if (ENEMY_VAR(long, 0x1e04) > 0) {
        ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_F4, 0, 0)))->PickUpManager_Use(ObjFromHandle((long)SCR_ObjMe_C()), 9, ENEMY_VAR(long, 0x1e04), 1, 8, 2.0f, object(), object(), 0);
    }
}


void RS2_Enemy_libs::Enemy_Scale(float s) {
    SCR2CPP_Context ctx(m_scr);
    float v = MTH_FloatLimit_C(s, 0.1f, 10.0f);
    OBJ_ScaleSet_C(m_obj, v, v, v);
}


// NONMATCHING: 94.2% callee-saved register assignment (this/saved/zero) and one fmr f3 placement differ
void RS2_Enemy_libs::Enemy_Reset() {
    SCR2CPP_Context ctx(m_scr);
    long saved = *(long*)m_vars;
    ENEMY_VAR(long, 0x1e70) = 0;
    ENEMY_VAR(long, 0x1e74) = 0;
    Enemy_InitiliazeSettings();
    ((RS2_Pawn_libs*)this)->Pawn_Component_Display(2);
    Enemy_Sfx_Reset();
    *(long*)m_vars = saved;
    ENEMY_VAR(float, 0x8) = ENEMY_VAR(float, 0x4);
    ENEMY_IVAR(long, 0x2e7c) = 0;
    ENEMY_IVAR(float, 0x2ed4) = 0.0f;
    ENEMY_IVAR(float, 0x2ee4) = 0.0f;
    ENEMY_VAR(long, 0x8dc) = 0;
    ENEMY_VAR(long, 0x8d0) = 0;
    ENEMY_VAR(long, 0x8d4) = 0;
    ENEMY_VAR(long, 0x8e0) = 0;
    ENEMY_VAR(long, 0xa20) = 0;
    ENEMY_VAR(long, 0x1a58) = 0;
    ENEMY_VAR(long, 0x1dcc) = 0;
    ENEMY_VAR(float, 0x1e54) = 1.0f;
    ENEMY_VAR(float, 0x86c) = 1.0f;
    ENEMY_IVAR(long, 0x2d30) = 0;
    ENEMY_IVAR(float, 0x2d2c) = 0.0f;
    ENEMY_VAR(float, 0x1734) = 0.0f;
    ENEMY_VAR(float, 0x1738) = 0.0f;
    ENEMY_VAR(float, 0x1e58) = -10000.0f;
    ENEMY_VAR(vector, 0x1e5c) = vector(0.0f, 0.0f, 0.0f);
    ENEMY_VAR(long, 0x1e78) = 0;
    ENEMY_VAR(long, 0x1e7c) = 0;
    ENEMY_IVAR(long, 0x2e18) = 0;
    ENEMY_IVAR(long, 0x2e20) = 0;
    ENEMY_VAR(float, 0x1ea0) = 0.0f;
    ENEMY_VAR(float, 0x1ea4) = 0.0f;
    ENEMY_VAR(long, 0x1dcc) = 0;
    ENEMY_VAR(vector, 0x1dc0) = vector(0.0f, 0.0f, 0.0f);
    ENEMY_VAR(long, 0x23c) = 1;
    ENEMY_VAR(long, 0x470) = ENEMY_IVAR(long, 0x2de8);
    ENEMY_VAR(long, 0x24c) = 0;
    ENEMY_VAR(long, 0x564) = 0;
    ENEMY_VAR(long, 0x200) = 1;
    ENEMY_VAR(long, 0x578) = 0;
    ENEMY_IVAR(long, 0x2e2c) = 0;
    ENEMY_IVAR(long, 0x2e30) = 0;
    ENEMY_IVAR(long, 0x2e54) = 0;
    ENEMY_IVAR(long, 0x2e3c) = MTH_IntRand_C(ENEMY_IVAR(long, 0x2e40), ENEMY_IVAR(long, 0x2e44) + 1);
    ENEMY_IVAR(long, 0x2e60) = 2;
    ENEMY_IVAR(long, 0x2e64) = ENEMY_VAR(long, 0x398 + (ENEMY_IVAR(long, 0x2e60) - 1) * 0x1c);
    Enemy_Scale(ENEMY_IVAR(float, 0x2d40));
    if (ENEMY_IVAR(long, 0x2d34)) {
        MDF_ControlApplySet_C((MDF*)ENEMY_IVAR(long, 0x2d34), 1);
        DYN_ZDMFlagsSet_C((DYN*)ENEMY_IVAR(long, 0x2d34), 0, 0, 2);
        DYN_FlagsSet_C((DYN*)ENEMY_IVAR(long, 0x2d34), 0, 1);
    }
    AAA_SpeedSet((DYN*)ENEMY_IVAR(long, 0x2d34), vector(0.0f, 0.0f, 0.0f));
    ENEMY_VAR(long, 0x1a38) = 1;
    for (long k = 0; k < 5; k++) {
        ENEMY_VAR(long, 0x4ac + k * 4) = 0;
    }
}

