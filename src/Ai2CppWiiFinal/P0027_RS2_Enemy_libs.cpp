#pragma pool_data on
#pragma merge_float_consts on
#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct S_DamageContext;
struct S_FightEvent;
struct MDF;
struct ViD_tt_Stock_;

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_NotifyEnemyKilled(float f);
};
void SCR_string2unichar_C(long* d, char* s, long n);
void SCR_strappend_s_C(long* d, long n, char* s);
void SCR_strcpy_C(long* d, long* s, long n);
char* SCR_unichar2string_C(long* s);
long SCR_DataSetIdGet_C(SCR* scr, char* s);
void OBJ_PosSetCut_C(OBJ* o, MTH_tt_Vector3* p);
OBJ* SCR_ObjMe_C();
void SND_InstanceStop_C(long h);
struct SNK;
void* SND_Play_C(SNK* s, long id, OBJ* o, long flags);
void* OBJ_MDFGet_C(OBJ* o, long id, long idx);
void MATANIM_SUBTEX_SetInt_C(long a, long b, long c, long d, long e);
long TIME_Elapsed_C(float a, float b);
float TIME_Get_C();
class RS2_Pawn_libs {
public:
    void Pawn_Component_Display(long v);
    vector Pawn_GetTargettingFeedbackCenter();
    vector Pawn_GetLookAtPos();
};
class RS2_Hud_libs {
public:
    void Hud_ShowLifeBars(long a, long b);
    void Hud_EmptyEnemyLifeBar();
    void Hud_EnemyChange(float f, long a, long b);
    void Hud_EnemyArmorChange(long a, long b);
    void Hud_SetWarningBack(long a, long b);
};
struct DYN;
void DYN_GravitySet_C(DYN* d, MTH_tt_Vector3* v);
#include "ai2cpp/damage.h"
class NativeDamage_ : public virtual SCR2CPP_Root {
public:
    virtual void s0();
    virtual void s1(S_DamageContext& c);
};
struct ACT;
long ACT_ItemCurFrameGet_C(ACT* a);
long ACT_CurGet_C(ACT* a);
long ACT_ItemCurCustomBitGet_C(ACT* a);
long LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
// Base statics of RS2_Enemy_libs (separate objects in the original unit, addressed through its pooled bss base)
unsigned long lbl_1_bss_D8;
unsigned long lbl_1_bss_DC;
unsigned long lbl_1_bss_E0;
object lbl_1_bss_E4;  // objects constructed by this unit's static initializer (fn_1_24C9C)
unsigned long lbl_1_bss_E8;
unsigned long lbl_1_bss_EC;
unsigned long lbl_1_bss_F0;
object lbl_1_bss_F4;
unsigned long lbl_1_bss_F8;
object lbl_1_bss_FC;
#define lbl_1_bss_E4 (*(unsigned long*)&lbl_1_bss_E4)
#define lbl_1_bss_F4 (*(unsigned long*)&lbl_1_bss_F4)
#define lbl_1_bss_FC (*(unsigned long*)&lbl_1_bss_FC)
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
void Debug_SetOutputNum(SCR* s, object o, long v);
void Debug_TraceString(SCR* s, object o, char* str);
void Debug_TraceObj(SCR* s, object o, object v);
void Debug_TraceFloat(SCR* s, object o, float f);
void Debug_TraceEOL(SCR* s, object o);
object m_obj_obj();
vector operator*(const vector& v, float f);
struct SKL;
OBJ* SKL_ObjGetByChannel_C(SKL* s, long ch);
void MTH_VecLocalToGlobal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
struct GRI;
void* GRID_GetBestGrid_C(MTH_tt_Vector3* p);
long GRID_CapaGet_C(MTH_tt_Vector3* p);
void GRID_Tag_C(GRI* g, MTH_tt_Vector3* p, long a, long b);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
OBJ* SCR_MainActorGet_C(long i);
float DegToRad(SCR* s, object o, float f);
float MTH_FloatCos_C(float f);
void Debug_TraceVector(SCR* s, object o, vector v);
class RS2_PlayerController_libs {
public:
    long PC_GetPlayerIndex();
    object PC_GetLockedTarget();
};
void CAM_View3Dto2D_C(long idx, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long STR_Display_W_C(unsigned short* s, MTH_tt_Vector3* p, float f);
void STR_InsInt_C(long h, long idx, long v);
unsigned long SCR_TrackGet_C(long i);
class RS2_EnemyManager_libs {
public:
    void EnemyManager_SetTargetToParry(object o);
    void EnemyManager_ResetTargetToParry(object o);
};
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* p);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
struct MTH_tt_Matrix44 {
    char pad[0x40];
};
void vAvgInit(SCR* s, object o, MTH_tt_Matrix44& m, vector v);
vector vAvgUpdate(SCR* s, object o, MTH_tt_Matrix44& m, vector a, vector b, float f);
float SlowMotion_GetRealDT(SCR* s, object o);
class RS2_SfxManager_libs {
public:
    void SfxManager_SlowMotion_SetType(long t);
};
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* a);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* p);

class RS2_Enemy_libs : public SCR2CPP_BaseModel {
public:
    char pad8[0x78 - 8];
    void* m_d78;
    void* m_d7c;
    RS2_Enemy_libs(SCR* scr);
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
    virtual float Pawn_GetSnapDistance();
    virtual vector Pawn_GetLookAtPos();
    virtual vector Pawn_GetTargettingFeedbackCenter();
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
    virtual void Enemy_InflictGunDamageOnMyTarget(MDF*, vector, vector);
    virtual long Enemy_ShouldAddSlowMotionOnAttackMiss(float);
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
    virtual void Enemy_IsInCriticalState();
    virtual void Enemy_IsInFKFromLift();
    virtual void Enemy_IsInFKRangeForCurrentStance();
    virtual long Enemy_IsFinishKillable();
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
    long Enemy_Recycle();
    void Enemy_InitSpawn(object, vector, vector);
    void Enemy_Spawn(long, unsigned long);
    void Enemy_InformEnemyJustImpacted(object);
    void Enemy_PlaySound(long);
    void Enemy_PlaySoundOnOther(long, object);
    long Enemy_DisplayBlinking(float);
    long Enemy_GetLifeBarHead();
    void Enemy_ShowLifeBar(long);
    void Enemy_EmptyLifeBar();
    void Enemy_HandleFKTuto();
    void Enemy_HudInformChangeEnemy();
    void Enemy_SuggestPlayerToParry();
    void Enemy_SuggestPlayerToParryUpdate();
    long Enemy_CanBeDamagedByTargetBullet();
    float Enemy_DamageContextOut_GetDamageValue();
    void Enemy_DamageContextOut_Update();
    long Enemy_GetGridTag();
    void Enemy_ActiveGridTag(vector, long);
    void Enemy_ActiveGridTag_CurrentPos(long);
    void Enemy_ActiveGridTag_OldPos(long);
    void Enemy_ActiveGridTag_Path(vector*, long, long, long);
    void Enemy_ErrorString(char*);
    void Enemy_ErrorStringAndFloat(char*, float);
    void Enemy_ErrorStringAndVector(char*, vector);
    void Enemy_SetEnabledGravity(long);
    void Enemy_SetCoverGroupId(long);
    void Enemy_SetShootGroupId(long);
    long Enemy_HasBeenStunnedByHiddenMove();
    void Enemy_SetStunnedByHiddenMove(long);
    static long TRIGGER_Enemy_OnDestroy(void* self, ViD_tt_Stock_& s);
    static long TRIGGER_Enemy_AfterApplyAnimation(void* self, ViD_tt_Stock_& s);
    void Enemy_Base_StaticInit();
    long Enemy_Base_Init(SCR*);
    long Enemy_GetAnimCurFrame();
    long Enemy_GetAnim();
    long Enemy_GetCurAnimFlags();
    void Enemy_InitDir(vector v);
    float Enemy_GetEcoEntryTime();
    long Enemy_GetEcoEntryType();
    long Enemy_IsEcoEntryRun();
    void Enemy_ProcessDataSet_MainAttributes();
    void Enemy_ProcessDataSet_PickUp();
    void Enemy_ProcessDataSet_OpeningSystem();
    void Enemy_ProcessDataSet_HitReaction();
    void Enemy_SetEnemyLookAt(object o);
    void Enemy_SetArmourRender(long v);
    long Enemy_OnDestroy(ViD_tt_Stock_& s);
    long Enemy_AfterApplyAnimation(ViD_tt_Stock_& s);
    float Enemy_GetDotXMeAndTarget();
    long Enemy_IsMyTargetOnMyRight();
    long Enemy_IsAttackingBack();
    long Enemy_GetCurrentStanceType();
    object Enemy_GetMyAttackingWeapon();
};


long RS2_Enemy_libs::Enemy_Recycle() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_Sfx_StrongGuardBreakerBuildUp(0);
    if (FLD(long, m_d78, 0x578)) {
        Enemy_Sfx_SetBuffState(0, 0.0f);
    }
    FLD(long, m_d78, 0x1f20) = 0;
    FLD(float, m_d78, 0x1f1c) = 0.0f;
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e6c)))->PawnPlr_NotifyEnemyKilled(FLD(float, m_d78, 0x4));
    Enemy_Activate(0);
    FLD(long, m_d78, 0x1f20) = 0;
    FLD(float, m_d78, 0x1f1c) = 0.0f;
    return 0;
}

#pragma push
#pragma pool_data off
void RS2_Enemy_libs::Enemy_InitializeAllDataSet(long idx) {
    SCR2CPP_Context ctx(m_scr);
    long buf40[50];
    long buf18[10];
    SCR_string2unichar_C(buf18, "", 1);
    SCR_strappend_s_C(buf18, 10, FLD(char*, m_d7c, 0x2d50));
    switch (idx) {
    case 1:
        SCR_strappend_s_C(buf18, 10, "_B_");
        break;
    case 2:
        SCR_strappend_s_C(buf18, 10, "_C_");
        break;
    case 3:
        SCR_strappend_s_C(buf18, 10, "_D_");
        break;
    default:
        SCR_strappend_s_C(buf18, 10, "_A_");
        break;
    }
    SCR_strcpy_C(buf40, buf18, 10);
    SCR_strappend_s_C(buf40, 10, "MainAttributes");
    FLD(long, m_d7c, 0x2d38) = SCR_DataSetIdGet_C(m_scr, SCR_unichar2string_C(buf40));
    SCR_strcpy_C(buf40, buf18, 10);
    SCR_strappend_s_C(buf40, 10, "OpeningSystem");
    FLD(long, m_d78, 0x173c) = SCR_DataSetIdGet_C(m_scr, SCR_unichar2string_C(buf40));
    SCR_strcpy_C(buf40, buf18, 10);
    SCR_strappend_s_C(buf40, 10, "PickUp");
    FLD(long, m_d78, 0x1df0) = SCR_DataSetIdGet_C(m_scr, SCR_unichar2string_C(buf40));
    SCR_strcpy_C(buf40, buf18, 10);
    SCR_strappend_s_C(buf40, 10, "HitReaction");
    FLD(long, m_d78, 0x1e94) = SCR_DataSetIdGet_C(m_scr, SCR_unichar2string_C(buf40));
    SCR_strcpy_C(buf40, buf18, 10);
    SCR_strappend_s_C(buf40, 10, "DifficultyLevel");
    FLD(long, m_d78, 0x1e2c) = SCR_DataSetIdGet_C(m_scr, SCR_unichar2string_C(buf40));
}

#pragma pop

void RS2_Enemy_libs::Enemy_InitSpawn(object o, vector p, const vector d) {
    SCR2CPP_Context ctx(m_scr);
    FLD(void*, m_d78, 0x1d50) = o.m_handle;
    Enemy_InitDir(d);
    OBJ_PosSetCut_C(m_obj, (MTH_tt_Vector3*)&p);
    FLD(float, m_d78, 0x1e84) = p.z;
    FLD(float, m_d78, 0x1da8) = 0.0f;
    FLD(float, m_d78, 0x1dac) = 0.0f;
    FLD(float, m_d78, 0x1db0) = 0.0f;
    FLD(float, m_d78, 0x1db4) = 0.0f;
    FLD(float, m_d78, 0x1db8) = 0.0f;
    FLD(float, m_d78, 0x1dbc) = 0.0f;
    FLD(long, m_d78, 0x1d64) = 1;
    Enemy_PlayAnimIdle();
    FLD(float, m_d78, 0x1d4c) = Enemy_GetEcoEntryTime();
    if (Enemy_GetEcoEntryTime() <= 0.0f) {
        FLD(long, m_d78, 0x1d58) = Enemy_GetEcoEntryType();
        FLD(long, m_d78, 0x1d5c) = Enemy_IsEcoEntryRun();
    } else {
        FLD(long, m_d78, 0x1d58) = 0;
        FLD(long, m_d78, 0x1d5c) = Enemy_IsEcoEntryRun();
    }
}

void RS2_Enemy_libs::Enemy_Spawn(long a, unsigned long b) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_d7c, 0x2d3c) != a) {
        FLD(long, m_d7c, 0x2d3c) = a;
        Enemy_InitializeAllDataSet(a);
        Enemy_ProcessDataSet_MainAttributes();
        Enemy_ProcessDataSet_PickUp();
        Enemy_ProcessDataSet_OpeningSystem();
        Enemy_ProcessDataSet_HitReaction();
        Enemy_ProcessDataSet_DifficultyLevel();
    }
    if (FLD(long, m_d78, 0x10c)) {
        MATANIM_SUBTEX_SetInt_C(FLD(long, m_d78, 0x10c), 0, 3, 1, b);
    }
    Enemy_Reset();
    Actor_Activate(1);
}

void RS2_Enemy_libs::Enemy_InformEnemyJustImpacted(object o) {
    SCR2CPP_Context ctx(m_scr);
    Enemy_SetEnemyLookAt(o);
}

void RS2_Enemy_libs::Enemy_PlaySound(long s) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_d78, 0x38)) {
        if ((unsigned long)(s - 0xb) <= 0x12) {
            SND_InstanceStop_C(FLD(long, m_d7c, 0x2e00));
            FLD(void*, m_d7c, 0x2e00) = SND_Play_C((SNK*)FLD(void*, m_d78, 0x38), s, (OBJ*)FLD(void*, m_d78, 0x858), 0);
        } else {
            OBJ* me = SCR_ObjMe_C();
            char* p = (char*)m_d78;
            SND_Play_C((SNK*)FLD(void*, p, 0x38), s, me, 0);
        }
    }
}

void RS2_Enemy_libs::Enemy_PlaySoundOnOther(long s, object o) {
    SCR2CPP_Context ctx(m_scr);
    void* m = OBJ_MDFGet_C(SCR_ObjMe_C(), 0x16, 0);
    if (m) {
        if (o.m_handle) {
            SND_Play_C((SNK*)m, s, (OBJ*)o.m_handle, 0);
        } else {
            SND_Play_C((SNK*)m, s, SCR_ObjMe_C(), 0);
        }
    }
}

long RS2_Enemy_libs::Enemy_DisplayBlinking(float t) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(float, m_d78, 0x558) < FLD(float, m_d78, 0x554) + t) {
        if (TIME_Elapsed_C(FLD(float, m_d78, 0x558), 0.075f)) {
            FLD(float, m_d78, 0x558) = TIME_Get_C();
            Enemy_Display(FLD(long, m_d78, 0x54c) == 0);
        }
        return 1;
    }
    FLD(long, m_d78, 0x550) = 0;
    Enemy_Display(0);
    return 0;
}

void RS2_Enemy_libs::Enemy_Display(long b) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Pawn_libs*)this)->Pawn_Component_Display(b);
    Enemy_SetArmourRender(b);
    FLD(long, m_d78, 0x54c) = b;
    if (b != 0 && FLD(long, m_d78, 0x9d0) != 0) {
        Enemy_SetGrenadeState(1);
    }
}

void RS2_Enemy_libs::Enemy_DisplayHp() {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(SCR_ObjMe_C(), 6, 0);
    if (mdf) {
        OBJ* skl = SKL_ObjGetByChannel_C((SKL*)mdf, 0x1d);
        if (skl) {
            void* u = FLD(void*, SCR_go_GetUniverseInit(), 0x13e70);
            if (u) {
                long pidx = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)u))->PC_GetPlayerIndex();
                vector p;
                OBJ_PosGet_C(skl, (MTH_tt_Vector3*)&p);
                p += vector(0.0f, 0.0f, 0.5f);
                vector s2;
                CAM_View3Dto2D_C(pidx, (MTH_tt_Vector3*)&p, (MTH_tt_Vector3*)&s2);
                long sh = STR_Display_W_C((unsigned short*)L"/S0.8//jxcyc//C000000/", (MTH_tt_Vector3*)&s2, 0.0f);
                STR_InsInt_C(sh, 0x15, (long)(100.0f * (FLD(float, m_d78, 0x8) / FLD(float, m_d78, 0x4))));
            }
        }
    }
}

long RS2_Enemy_libs::Enemy_GetLifeBarHead() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_d78, 0x1c);
}

void RS2_Enemy_libs::Enemy_ShowLifeBar(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_d7c, 0x2de0)) {
        long head = Enemy_GetLifeBarHead();
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_ShowLifeBars(v, head);
    }
}

void RS2_Enemy_libs::Enemy_EmptyLifeBar() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_d7c, 0x2de0)) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_EmptyEnemyLifeBar();
    }
}

void RS2_Enemy_libs::Enemy_HandleFKTuto() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_HudInformChangeEnemy() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_d7c, 0x2de0)) {
        long head;
        char* p = (char*)m_d78;
        head = Enemy_GetLifeBarHead();
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_EnemyChange(FLD(float, p, 0x8) / FLD(float, p, 0x4), head, FLD(float, p, 0x8) < 0.25f * FLD(float, p, 0x4));
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_EnemyArmorChange(FLD(long, m_d78, 0x618), FLD(long, m_d78, 0x614));
    }
    {
        SCR2CPP_Context ctx2(m_scr);
    }
}

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline vector PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline __attribute__((always_inline)) vector HalfOf(const vector& c) { vector r(c.x / 2.0f, c.y / 2.0f, c.z / 2.0f); return r; }
inline vector GlobalOf(OBJ* o, const vector& v) { vector r; MTH_VecLocalToGlobal_C(o, (MTH_tt_Vector3*)&v, (MTH_tt_Vector3*)&r); return r; }
inline vector Normed(vector& a) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&r); return r; }
inline vector BankingOf(OBJ* o) { vector r; OBJ_BankingGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline float AngleOf(vector& a, vector& b, const vector& c) { return MTH_VecAngle_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c); }
void RS2_Enemy_libs::Enemy_SuggestPlayerToParry() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e70)))->PC_GetLockedTarget();
    vector sight;
    vector nrm;
    OBJ_SightGet_C(SCR_MainActorGet_C(0), (MTH_tt_Vector3*)&sight);
    vector t30 = PosOf(m_obj) - PosOf(SCR_MainActorGet_C(0));
    MTH_VecNormalize_C((MTH_tt_Vector3*)&t30, (MTH_tt_Vector3*)&nrm);
    long r = 0;
    long w;
    if (Enemy_GetCurrentStanceType() == 4) {
        if (Enemy_IsFinishKillable() == 1) {
            r = 1;
        }
    }
    float ang = AngleOf(sight, nrm, vector(0.0f, 0.0f, 1.0f));
    if (ang < 0.0f) {
        if (r == 1) {
            w = 3;
        } else {
            w = 1;
        }
    } else {
        if (r == 1) {
            w = 4;
        } else {
            w = 2;
        }
    }
    FLD(long, m_d78, 0x1e88) = 1;
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_SetWarningBack(w, FLD(long, m_d78, 0x1c));
}

void RS2_Enemy_libs::Enemy_SuggestPlayerToParryUpdate() {
    SCR2CPP_Context ctx(m_scr);
    unsigned long v = SCR_TrackGet_C(1);
    if (v == lbl_1_bss_EC) goto BODY;
    v = SCR_TrackGet_C(1);
    if (v == lbl_1_bss_E0) goto BODY;
    v = SCR_TrackGet_C(1);
    if (v != lbl_1_bss_F0) goto AFTER;
BODY:
    if (Enemy_IsAttackingBack() == 1) {
        if (Enemy_ShouldMakePauseBeforeSlash() == 1) {
            Enemy_SuggestPlayerToParry();
        }
    }
AFTER:
    if (FLD(long, m_d78, 0x1e88) != FLD(long, m_d78, 0x1e8c)) {
        if (FLD(long, m_d78, 0x1e88) != 0) {
            object t;
            t.m_handle = SCR_ObjMe_C();
            ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_SetTargetToParry(t);
        } else {
            object t;
            t.m_handle = SCR_ObjMe_C();
            ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_ResetTargetToParry(t);
        }
    }
    FLD(long, m_d78, 0x1e8c) = FLD(long, m_d78, 0x1e88);
    FLD(long, m_d78, 0x1e88) = 0;
}

long RS2_Enemy_libs::Enemy_CanBeDamagedByTargetBullet() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(float, m_d78, 0x8) <= 0.0f) {
        return 0;
    }
    return 1;
}

float RS2_Enemy_libs::Pawn_GetSnapDistance() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, m_d7c, 0x2d28);
}

vector RS2_Enemy_libs::Pawn_GetLookAtPos() {
    SCR2CPP_Context ctx(m_scr);
    void* m = OBJ_MDFGet_C(m_obj, 6, 0);
    if (m) {
        if (FLD(long, m_d78, 0x23c) != 0) {
            vector t80 = HalfOf(PosOf(SKL_ObjGetByChannel_C((SKL*)m, 0x1b)) + PosOf(SKL_ObjGetByChannel_C((SKL*)m, 0x2a)));
            t80 += GlobalOf(m_obj, FLD(vector, m_d78, 0x224) * FLD(float, m_d7c, 0x2d40));
            if (FLD(long, m_d78, 0x24c) == 0) {
                vAvgInit(m_scr, ObjFromHandle((long)m_obj), FLD(MTH_tt_Matrix44, m_d78, 0x250), t80);
                FLD(long, m_d78, 0x24c) = 1;
            }
            FLD(vector, m_d78, 0x240) = vAvgUpdate(m_scr, ObjFromHandle((long)m_obj), FLD(MTH_tt_Matrix44, m_d78, 0x250), t80, FLD(vector, m_d78, 0x230), SlowMotion_GetRealDT(m_scr, ObjFromHandle((long)m_obj)));
        }
        return FLD(vector, m_d78, 0x240);
    }
    return ((RS2_Pawn_libs*)this)->Pawn_GetLookAtPos();
}

vector RS2_Enemy_libs::Pawn_GetTargettingFeedbackCenter() {
    SCR2CPP_Context ctx(m_scr);
    vector p;
    vector b;
    void* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
    if (mdf) {
        vector a = FLD(vector, m_d78, 0x218) * FLD(float, m_d7c, 0x2d40);
        MTH_VecLocalToGlobal_C(m_obj, (MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b);
        OBJ_PosGet_C(SKL_ObjGetByChannel_C((SKL*)mdf, 0xf), (MTH_tt_Vector3*)&p);
        return p + b;
    }
    return ((RS2_Pawn_libs*)this)->Pawn_GetTargettingFeedbackCenter();
}

float RS2_Enemy_libs::Enemy_DamageContextOut_GetDamageValue() {
    SCR2CPP_Context ctx(m_scr);
    char* p = (char*)m_d7c + FLD(long, m_d78, 0x880) * 0xdc;
    switch (FLD(long, p, 0x3028)) {
    case 1:
        return FLD(float, m_d78, 0x1e44);
    case 2:
        return FLD(float, m_d78, 0x1e48);
    case 3:
        return FLD(float, m_d78, 0x1e4c);
    case 4:
        return FLD(float, m_d78, 0x1e50);
    default:
        return 0.0f;
    }
}

void RS2_Enemy_libs::Enemy_DamageContextOut_Update() {
    SCR2CPP_Context ctx(m_scr);
    Actor_DamageContextOut_Reset();
    FLD(long, m_d7c, 0x2c) = FLD(long, m_d7c, 0x2f30);
    FLD(long, m_d7c, 0x30) = FLD(long, m_d7c, 0x2fb8);
    FLD(long, m_d7c, 0x3c) = FLD(long, m_d7c, 0x2f38);
    FLD(long, m_d7c, 0x40) = FLD(long, m_d7c, 0x2f3c);
    FLD(long, m_d7c, 0x44) = FLD(long, m_d7c, 0x2f44);
    FLD(long, m_d7c, 0x48) = FLD(long, m_d7c, 0x2f40);
    FLD(long, m_d7c, 0x38) = FLD(long, m_d7c, 0x2f34);
    FLD(float, m_d7c, 0x60) = TIME_Get_C();
    FLD(float, m_d7c, 0x5c) = Enemy_DamageContextOut_GetDamageValue();
    FLD(long, m_d7c, 0x94) = 0;
    FLD(long, m_d7c, 0x4c) = FLD(long, m_d7c, 0x2f48);
    if (FLD(long, m_d7c, 0x40) == 0) {
        FLD(long, m_d7c, 0x40) = FLD(long, m_d7c, 0x3c);
    }
}

void RS2_Enemy_libs::Enemy_InflictGunDamageOnMyTarget(MDF* m, vector a, vector b) {
    SCR2CPP_Context ctx(m_scr);
    Enemy_DamageContextOut_Update();
    FLD(vector, m_d7c, 0x64) = a;
    FLD(vector, m_d7c, 0x70) = b;
    ((SCR2CPP_BaseModel*)SCR_go_GetNativeObject((SCR*)m))->Cast_Damage_LIB()->Actor_TakeDamage(S_DamageContext(FLD(S_DamageContext, m_d7c, 0x24)));
    FLD(long, m_d78, 0x93c) = 1;
}

long RS2_Enemy_libs::Enemy_ShouldAddSlowMotionOnAttackMiss(float f) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_d78, 0x89c) == 0) {
        if (FLD(float, m_d78, 0x5c0) < FLD(float, m_d7c, 0x2f24) + 1.5f) {
            if (f > 0.8f) {
                return 1;
            }
        }
    }
    return 0;
}

void RS2_Enemy_libs::Enemy_InflictSlashDamageOnMyTarget() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_d78, 0x93c) != 0) {
        return;
    }
    vector t60(0.0f, 0.0f, 0.0f);
    vector t54(0.0f, 0.0f, 0.0f);
    if (FLD(long, m_d78, 0x598) != 0) {
        vector t48 = PosOf((OBJ*)FLD(void*, m_d78, 0x598)) - PosOf(m_obj);
        t54 = t48;
        t54.z = 0.0f;
        t54 = Normed(t54);
        object w = Enemy_GetMyAttackingWeapon();
        OBJ* wo = (OBJ*)w.m_handle;
        if (*(volatile long*)&w != 0) {
            t60 = BankingOf(wo);
            t60.z = 0.0f;
        }
        float dot;
        if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&t60) == 0) {
            t60 = Normed(t60);
            dot = MTH_VecDotProduct_C((MTH_tt_Vector3*)&t54, (MTH_tt_Vector3*)&t60);
        } else {
            dot = 1.0f;
        }
        if (FLD(float, m_d78, 0x5c0) > FLD(float, m_d7c, 0x2f24)) {
            if (Enemy_ShouldAddSlowMotionOnAttackMiss(dot) != 0) {
                FLD(long, m_d78, 0x89c) = 1;
                ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))->SfxManager_SlowMotion_SetType(4);
            }
        } else {
            if (!(dot < 0.9f)) {
                void* mdf = OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0);
                Enemy_DamageContextOut_Update();
                ((SCR2CPP_BaseModel*)SCR_go_GetNativeObject((SCR*)mdf))->Cast_Damage_LIB()->Actor_TakeDamage(S_DamageContext(FLD(S_DamageContext, m_d7c, 0x24)));
                FLD(long, m_d78, 0x93c) = 1;
                return;
            }
        }
    }
    FLD(long, m_d7c, 0x94) = 2;
}

void RS2_Enemy_libs::Enemy_InflictDamageOnMyTarget() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_d78, 0x598) == 0) goto ELSE;
    if (FLD(float, m_d78, 0x5c0) > FLD(float, m_d7c, 0x2f24)) goto ELSE;
    {
        float dot = Enemy_GetDotXMeAndTarget();
        if (Enemy_IsMyTargetOnMyRight()) {
            object t;
            t.m_handle = m_obj;
            if (dot < MTH_FloatCos_C(DegToRad(m_scr, t, FLD(float, m_d7c, 0x2fc4)))) goto ELSE;
            goto BODY;
        } else {
            object t;
            t.m_handle = m_obj;
            if (dot < MTH_FloatCos_C(DegToRad(m_scr, t, FLD(float, m_d7c, 0x2fc0)))) goto ELSE;
        }
    }
BODY:
    if (FLD(long, m_d78, 0x93c) == 0) {
        void* mdf = OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0);
        Enemy_DamageContextOut_Update();
        FLD(long, m_d78, 0x93c) = 1;
        ((SCR2CPP_BaseModel*)SCR_go_GetNativeObject((SCR*)mdf))->Cast_Damage_LIB()->Actor_TakeDamage(S_DamageContext(FLD(S_DamageContext, m_d7c, 0x24)));
    }
    return;
ELSE:
    FLD(long, m_d7c, 0x94) = 2;
}

long RS2_Enemy_libs::Enemy_GetGridTag() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_d78, 0x16f8) + 2;
}

void RS2_Enemy_libs::Enemy_ActiveGridTag(vector v, long flag) {
    SCR2CPP_Context ctx(m_scr);
    void* grid = GRID_GetBestGrid_C((MTH_tt_Vector3*)&v);
    if (grid) {
        long capa = GRID_CapaGet_C((MTH_tt_Vector3*)&v);
        if (capa == 0 || capa == Enemy_GetGridTag() || capa == 8) {
            if (flag == 1) {
                GRID_Tag_C((GRI*)grid, (MTH_tt_Vector3*)&v, 1, Enemy_GetGridTag());
            } else {
                GRID_Tag_C((GRI*)grid, (MTH_tt_Vector3*)&v, 1, 0);
            }
        }
    }
}

void RS2_Enemy_libs::Enemy_ActiveGridTag_Pos(vector p, long flag, long b) {
    SCR2CPP_Context ctx(m_scr);
    if (flag == 1) {
        Enemy_ActiveGridTag(p, b);
    } else {
        Enemy_ActiveGridTag(p, b);
        Enemy_ActiveGridTag(p + vector(1.0f, 0.0f, 0.0f), b);
        Enemy_ActiveGridTag(p + vector(-1.0f, 0.0f, 0.0f), b);
        Enemy_ActiveGridTag(p + vector(0.0f, 1.0f, 0.0f), b);
        Enemy_ActiveGridTag(p + vector(0.0f, -1.0f, 0.0f), b);
        Enemy_ActiveGridTag(p + vector(1.0f, 1.0f, 0.0f), b);
        Enemy_ActiveGridTag(p + vector(-1.0f, 1.0f, 0.0f), b);
        Enemy_ActiveGridTag(p + vector(1.0f, -1.0f, 0.0f), b);
        Enemy_ActiveGridTag(p + vector(-1.0f, -1.0f, 0.0f), b);
    }
}

void RS2_Enemy_libs::Enemy_ActiveGridTag_CurrentPos(long idx) {
    SCR2CPP_Context ctx(m_scr);
    vector p;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p);
    FLD(vector, m_d78, 0xa14) = p;
    Enemy_ActiveGridTag_Pos(FLD(vector, m_d78, 0xa14), 2, idx);
}

void RS2_Enemy_libs::Enemy_ActiveGridTag_OldPos(long idx) {
    SCR2CPP_Context ctx(m_scr);
    Enemy_ActiveGridTag_Pos(FLD(vector, m_d78, 0xa14), 2, idx);
}

void RS2_Enemy_libs::Enemy_ActiveGridTag_Path(vector* pts, long n, long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < n; i++) {
        Enemy_ActiveGridTag_Pos(pts[i], a, b);
        if (i < n - 1) {
            float d = MTH_VecDistance_C((MTH_tt_Vector3*)&pts[i], (MTH_tt_Vector3*)&pts[i + 1]);
            if (d > 1.1f) {
                vector dir = pts[i + 1] - pts[i];
                dir.z = 0.0f;
                dir = Normed(dir);
                for (float f = 1.0f; f < d; f += 1.0f) {
                    vector q = pts[i] + dir * f;
                    Enemy_ActiveGridTag_Pos(q, a, b);
                }
            }
        }
    }
}

inline object ObjMe() { return ObjFromHandle((long)SCR_ObjMe_C()); }
void RS2_Enemy_libs::Enemy_ErrorString(char* str) {
    SCR2CPP_Context ctx(m_scr);
    { object t; t.m_handle = m_obj; Debug_SetOutputNum(m_scr, t, 2); }
    { object t; t.m_handle = m_obj; Debug_TraceString(m_scr, t, "Error Enemy : "); }
    Debug_TraceObj(m_scr, ObjFromHandle((long)m_obj), ObjMe());
    { object t; t.m_handle = m_obj; Debug_TraceString(m_scr, t, " : "); }
    { object t; t.m_handle = m_obj; Debug_TraceString(m_scr, t, str); }
    { object t; t.m_handle = m_obj; Debug_TraceEOL(m_scr, t); }
}

void RS2_Enemy_libs::Enemy_ErrorStringAndFloat(char* str, float f) {
    SCR2CPP_Context ctx(m_scr);
    { object t; t.m_handle = m_obj; Debug_SetOutputNum(m_scr, t, 2); }
    { object t; t.m_handle = m_obj; Debug_TraceString(m_scr, t, "Error Enemy : "); }
    Debug_TraceObj(m_scr, ObjFromHandle((long)m_obj), ObjMe());
    { object t; t.m_handle = m_obj; Debug_TraceString(m_scr, t, " : "); }
    { object t; t.m_handle = m_obj; Debug_TraceString(m_scr, t, str); }
    { object t; t.m_handle = m_obj; Debug_TraceFloat(m_scr, t, f); }
    { object t; t.m_handle = m_obj; Debug_TraceEOL(m_scr, t); }
}

void RS2_Enemy_libs::Enemy_ErrorStringAndVector(char* str, const vector v) {
    SCR2CPP_Context ctx(m_scr);
    { object t; t.m_handle = m_obj; Debug_SetOutputNum(m_scr, t, 2); }
    { object t; t.m_handle = m_obj; Debug_TraceString(m_scr, t, "Error Enemy : "); }
    Debug_TraceObj(m_scr, ObjFromHandle((long)m_obj), ObjMe());
    { object t; t.m_handle = m_obj; Debug_TraceString(m_scr, t, " : "); }
    { object t; t.m_handle = m_obj; Debug_TraceString(m_scr, t, str); }
    Debug_TraceVector(m_scr, ObjFromHandle((long)m_obj), v);
    { object t; t.m_handle = m_obj; Debug_TraceEOL(m_scr, t); }
}

void RS2_Enemy_libs::Enemy_SetEnabledGravity(long on) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_d7c, 0x2d34)) {
        if (on == 1) {
            vector g(0.0f, 0.0f, -9.8f);
            DYN_GravitySet_C((DYN*)FLD(void*, m_d7c, 0x2d34), &g);
            FLD(long, m_d78, 0x1a38) = 1;
        } else {
            vector z(0.0f, 0.0f, 0.0f);
            DYN_GravitySet_C((DYN*)FLD(void*, m_d7c, 0x2d34), &z);
            FLD(long, m_d78, 0x1a38) = 0;
        }
    }
}

void RS2_Enemy_libs::Enemy_SetTurret(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_d78, 0x2b90) = v;
}

void RS2_Enemy_libs::Enemy_SetTurretBehaviourDist(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, m_d78, 0x2b94) = f;
}

void RS2_Enemy_libs::Enemy_SetCoverGroupId(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_d78, 0x2c14) = v;
}

void RS2_Enemy_libs::Enemy_SetShootGroupId(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_d78, 0x2c18) = v;
}

long RS2_Enemy_libs::Enemy_HasBeenStunnedByHiddenMove() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_d78, 0x2c20);
}

void RS2_Enemy_libs::Enemy_SetStunnedByHiddenMove(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_d78, 0x2c20) = v;
}

long RS2_Enemy_libs::TRIGGER_Enemy_OnDestroy(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Enemy_libs*)self)->Enemy_OnDestroy(s);
}

long RS2_Enemy_libs::TRIGGER_Enemy_AfterApplyAnimation(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Enemy_libs*)self)->Enemy_AfterApplyAnimation(s);
}

void RS2_Enemy_libs::Enemy_Base_StaticInit() {
    lbl_1_bss_FC = LOA_pt_KeySearchRealAddress(0x0b303a07, 0);
    lbl_1_bss_F8 = 0x10000136;
    lbl_1_bss_F4 = LOA_pt_KeySearchRealAddress(0x083016f3, 0);
    lbl_1_bss_F0 = LOA_pt_KeySearchRealAddress(0x0b303712, 0);
    lbl_1_bss_EC = LOA_pt_KeySearchRealAddress(0x0b303714, 0);
    lbl_1_bss_E8 = LOA_pt_KeySearchRealAddress(0x073001e1, 0);
    lbl_1_bss_E4 = LOA_pt_KeySearchRealAddress(0x1b308914, 0);
    lbl_1_bss_E0 = LOA_pt_KeySearchRealAddress(0x0b304ece, 0);
    lbl_1_bss_DC = 0x0b30169c;
    lbl_1_bss_D8 = LOA_pt_KeySearchRealAddress(0x0b305139, 0);
}

long RS2_Enemy_libs::Enemy_Base_Init(SCR* scr) {
    return 0;
}

long RS2_Enemy_libs::Enemy_GetAnimCurFrame() {
    SCR2CPP_Context ctx(m_scr);
    return ACT_ItemCurFrameGet_C((ACT*)FLD(void*, m_d78, 0x18));
}

long RS2_Enemy_libs::Enemy_GetAnim() {
    SCR2CPP_Context ctx(m_scr);
    return ACT_CurGet_C((ACT*)FLD(void*, m_d78, 0x18));
}

long RS2_Enemy_libs::Enemy_GetCurAnimFlags() {
    SCR2CPP_Context ctx(m_scr);
    return ACT_ItemCurCustomBitGet_C((ACT*)FLD(void*, m_d78, 0x18));
}
