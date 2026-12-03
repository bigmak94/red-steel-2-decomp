#include "ai2cpp/scr2cpp.h"

struct ACT;
struct MDF;
struct S_DamageContext;
struct S_FightEvent;
struct SCR_tt_Trigger_;

void DBG_TraceString_C(SCR* scr, long a, char* s);
void DBG_TraceInt_C(SCR* scr, long a, long v);
void DBG_TraceFloat_C(SCR* scr, long a, float v);
void DBG_TraceEOL_C(SCR* scr, long a);
void DBG_TraceObj_C(SCR* scr, long a, OBJ* o);
long SCR_ObjMe_C();
long ACT_ActionExists_C(ACT* act, long id);
void ACT_CurSet_C(ACT* act, long id, long mode);
void ACT_CurPlaySpeedSet_C(ACT* act, float speed);
float ACT_ActionDurationGet_C(ACT* act, long id, long mode);
long ACT_CurGet_C(ACT* act);
long ACT_ItemCurFrameGet_C(ACT* act);
long MTH_IntRand_C(long lo, long hi);
float MTH_FloatRand_C(float lo, float hi);

// raw access to the object layout (offsets taken from the original asm)
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define ENM_ACT(self) FLD(ACT*, FLD(char*, self, 0x78), 0x18)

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
    virtual void Enemy_InflictGunDamageOnMyTarget(MDF*, vector, vector);
    virtual void Enemy_ShouldAddSlowMotionOnAttackMiss(float);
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
    float Enemy_GetCurAnimDuration();
    float Enemy_GetAnimDuration(long);
    void Enemy_PlayAnim(long, float);
    void Enemy_PlayAnimForced(long, float);
    void Enemy_PlayAnimTimed(long, float, float);
    void Enemy_PlayAnimSpeedForced(long, float, float);
    long Enemy_IsAnimFinished();
    long Enemy_IsAnimType(long);
    long Enemy_GetCurAnimFlags();
    long Enemy_GetEntryType();
    long Enemy_GetEntryEndType();
    long Enemy_GetAnim();
    void Enemy_ErrorString(char*);
};

// ---- Enemy_GetCurAnimDuration ----
float RS2_Enemy_libs::Enemy_GetCurAnimDuration() {
    SCR2CPP_Context ctx(m_scr);
    long cur = ACT_CurGet_C(ENM_ACT(this));
    return ACT_ActionDurationGet_C(ENM_ACT(this), cur, 0);
}
// ---- Enemy_GetAnimDuration ----
float RS2_Enemy_libs::Enemy_GetAnimDuration(long id) {
    SCR2CPP_Context ctx(m_scr);
    return ACT_ActionDurationGet_C(ENM_ACT(this), id, 0);
}
// ---- Enemy_PlayAnim ----
// NONMATCHING: 98.3% string-pool blob (P0095 trick); small loop-offset register order differs
void RS2_Enemy_libs::Enemy_PlayAnim(long anim, float speed) {
    char* sb = "GPP ERROR : [Action does not exist] Enemy_PlayAnim(\000) on enemy \000 in state ";
    SCR2CPP_Context ctx(m_scr);
    if (ACT_ActionExists_C(ENM_ACT(this), anim) == 0) {
        DBG_TraceString_C(m_scr, 0, sb);
        DBG_TraceInt_C(m_scr, 0, anim);
        DBG_TraceString_C(m_scr, 0, sb + 0x34);
        DBG_TraceObj_C(m_scr, 0, (OBJ*)SCR_ObjMe_C());
        DBG_TraceString_C(m_scr, 0, sb + 0x40);
        DBG_TraceInt_C(m_scr, 0, FLD(long, FLD(char*, this, 0x78), 0x20));
        DBG_TraceEOL_C(m_scr, 0);
        return;
    }
    ACT_CurSet_C(ENM_ACT(this), anim, 0);
    long off = 0;
    FLD(long, FLD(char*, this, 0x7c), 0x2e08) = off;
    FLD(long, FLD(char*, this, 0x7c), 0x2e0c) = (long)speed;
    if (FLD(long, FLD(char*, this, 0x7c), 0x2d54) != 0) {
        long i = 0;
        for (; i < 4; i++, off += 0x1c) {
            ACT* a = FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0);
            if (a != 0) {
                if (ACT_ActionExists_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), anim) != 0) {
                    ACT_CurSet_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), anim, 0);
                } else {
                    ACT_CurSet_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), 0, 1);
                }
            }
        }
    }
}
// ---- Enemy_PlayAnimForced ----
// NONMATCHING: 98.5% string-pool blob; zero/offset register assignment differs
void RS2_Enemy_libs::Enemy_PlayAnimForced(long anim, float speed) {
    char* sb = "GPP ERROR : [Action does not exist] Enemy_PlayAnim(\000) on enemy \000 in state \000\000GPP Message : Enemy_PlayAnimForced(\000, \000\000)\000\000\000GPP ERROR : [Action does not exist] Enemy_PlayAnimForced(\000\000\000GPP Message : inside Enemy_PlayAnimForced / m_asAttachedWeapons[\000\000\000\000]\000";
    SCR2CPP_Context ctx(m_scr);
    DBG_TraceString_C(m_scr, 0, sb + 0x4c);
    DBG_TraceInt_C(m_scr, 0, anim);
    DBG_TraceString_C(m_scr, 0, sb + 0x70);
    DBG_TraceFloat_C(m_scr, 0, speed);
    DBG_TraceString_C(m_scr, 0, sb + 0x74);
    DBG_TraceEOL_C(m_scr, 0);
    if (ACT_ActionExists_C(ENM_ACT(this), anim) == 0) {
        DBG_TraceString_C(m_scr, 0, sb + 0x78);
        DBG_TraceInt_C(m_scr, 0, anim);
        DBG_TraceString_C(m_scr, 0, sb + 0x34);
        DBG_TraceObj_C(m_scr, 0, (OBJ*)SCR_ObjMe_C());
        DBG_TraceString_C(m_scr, 0, sb + 0x40);
        DBG_TraceInt_C(m_scr, 0, FLD(long, FLD(char*, this, 0x78), 0x20));
        DBG_TraceEOL_C(m_scr, 0);
        return;
    }
    ACT_CurSet_C(ENM_ACT(this), anim, 1);
    long off = 0;
    FLD(long, FLD(char*, this, 0x7c), 0x2e08) = off;
    FLD(long, FLD(char*, this, 0x7c), 0x2e0c) = (long)speed;
    if (FLD(long, FLD(char*, this, 0x7c), 0x2d54) != 0) {
        long i = 0;
        for (; i < 4; i++, off += 0x1c) {
            ACT* a = FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0);
            if (a != 0) {
                DBG_TraceString_C(m_scr, 0, sb + 0xb4);
                DBG_TraceInt_C(m_scr, 0, anim);
                DBG_TraceString_C(m_scr, 0, sb + 0xf8);
                DBG_TraceEOL_C(m_scr, 0);
                if (ACT_ActionExists_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), anim) != 0) {
                    ACT_CurSet_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), anim, 1);
                } else {
                    ACT_CurSet_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), 0, 1);
                }
            }
        }
    }
}
// ---- Enemy_PlayAnimTimed ----
// NONMATCHING: 99% string-pool blob; one register differs in the loop
void RS2_Enemy_libs::Enemy_PlayAnimTimed(long anim, float t, float speed) {
    char* sb = "GPP ERROR : [Action does not exist] Enemy_PlayAnim(\000) on enemy \000 in state \000\000GPP Message : Enemy_PlayAnimForced(\000, \000\000)\000\000\000GPP ERROR : [Action does not exist] Enemy_PlayAnimForced(\000\000\000GPP Message : inside Enemy_PlayAnimForced / m_asAttachedWeapons[\000\000\000\000]\000\000\000GPP ERROR : [Action does not exist] Enemy_PlayAnimTimed(\000";
    SCR2CPP_Context ctx(m_scr);
    if (ACT_ActionExists_C(ENM_ACT(this), anim) == 0) {
        DBG_TraceString_C(m_scr, 0, sb + 0xfc);
        DBG_TraceInt_C(m_scr, 0, anim);
        DBG_TraceString_C(m_scr, 0, sb + 0x34);
        DBG_TraceObj_C(m_scr, 0, (OBJ*)SCR_ObjMe_C());
        DBG_TraceString_C(m_scr, 0, sb + 0x40);
        DBG_TraceInt_C(m_scr, 0, FLD(long, FLD(char*, this, 0x78), 0x20));
        DBG_TraceEOL_C(m_scr, 0);
        return;
    }
    ACT_CurSet_C(ENM_ACT(this), anim, 1);
    if (t > 0.0f) {
        ACT_CurPlaySpeedSet_C(ENM_ACT(this), ACT_ActionDurationGet_C(ENM_ACT(this), anim, 0) / t);
    }
    long off = 0;
    FLD(long, FLD(char*, this, 0x7c), 0x2e08) = off;
    FLD(long, FLD(char*, this, 0x7c), 0x2e0c) = (long)speed;
    if (FLD(long, FLD(char*, this, 0x7c), 0x2d54) != 0) {
        long i = 0;
        for (; i < 4; i++, off += 0x1c) {
            ACT* a = FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0);
            if (a != 0) {
                if (ACT_ActionExists_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), anim) != 0) {
                    ACT_CurSet_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), anim, 1);
                    if (t > 0.0f) {
                        ACT_CurPlaySpeedSet_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), ACT_ActionDurationGet_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), anim, 0) / t);
                    }
                } else {
                    ACT_CurSet_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), 0, 1);
                }
            }
        }
    }
}
// ---- Enemy_PlayAnimSpeedForced ----
// NONMATCHING: 98.8% string-pool blob; zero/offset register assignment differs
void RS2_Enemy_libs::Enemy_PlayAnimSpeedForced(long anim, float t, float speed) {
    char* sb = "GPP ERROR : [Action does not exist] Enemy_PlayAnim(\000) on enemy \000 in state \000\000GPP Message : Enemy_PlayAnimForced(\000, \000\000)\000\000\000GPP ERROR : [Action does not exist] Enemy_PlayAnimForced(\000\000\000GPP Message : inside Enemy_PlayAnimForced / m_asAttachedWeapons[\000\000\000\000]\000\000\000GPP ERROR : [Action does not exist] Enemy_PlayAnimTimed(\000\000\000\000\000\000\000\000GPP ERROR : [Action does not exist] Enemy_PlayAnimSpeedForced(\000";
    SCR2CPP_Context ctx(m_scr);
    if (ACT_ActionExists_C(ENM_ACT(this), anim) == 0) {
        DBG_TraceString_C(m_scr, 0, sb + 0x13c);
        DBG_TraceInt_C(m_scr, 0, anim);
        DBG_TraceString_C(m_scr, 0, sb + 0x34);
        DBG_TraceObj_C(m_scr, 0, (OBJ*)SCR_ObjMe_C());
        DBG_TraceString_C(m_scr, 0, sb + 0x40);
        DBG_TraceInt_C(m_scr, 0, FLD(long, FLD(char*, this, 0x78), 0x20));
        DBG_TraceEOL_C(m_scr, 0);
        return;
    }
    ACT_CurSet_C(ENM_ACT(this), anim, 0);
    if (t > 0.0f) {
        ACT_CurPlaySpeedSet_C(ENM_ACT(this), t);
    }
    long zero = 0;
    FLD(long, FLD(char*, this, 0x7c), 0x2e08) = zero;
    FLD(long, FLD(char*, this, 0x7c), 0x2e0c) = (long)speed;
    if (FLD(long, FLD(char*, this, 0x7c), 0x2d54) != 0) {
        long off = zero;
        long i = 0;
        for (; i < 4; i++, off += 0x1c) {
            ACT* a = FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0);
            if (a != 0) {
                if (ACT_ActionExists_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), anim) != 0) {
                    ACT_CurSet_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), anim, 0);
                    if (t > 0.0f) {
                        ACT_CurPlaySpeedSet_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), t);
                    }
                } else {
                    ACT_CurSet_C(FLD(ACT*, FLD(char*, this, 0x78) + off, 0x3a0), 0, 0);
                }
            }
        }
    }
}
// ---- Enemy_IsAnimFinished ----
long RS2_Enemy_libs::Enemy_IsAnimFinished() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(char*, this, 0x7c), 0x2e08);
}
// ---- Enemy_IsAnimType ----
long RS2_Enemy_libs::Enemy_IsAnimType(long t) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(char*, this, 0x7c), 0x2e0c) == t) {
        return 1;
    }
    return 0;
}
// ---- Enemy_GetAnimDeathFromType ----
long RS2_Enemy_libs::Enemy_GetAnimDeathFromType(long t) {
    SCR2CPP_Context ctx(m_scr);
    switch (t) {
    case 1: return 0x1a0;
    case 2: return 0x19f;
    case 3: return 0x1a1;
    case 4: return 0x1a3;
    case 5: return 0x1a2;
    case 6: return 0x1a4;
    case 7: return 0x1a5;
    case 8: return 0x1a6;
    case 9: return 0x194;
    case 10: return 0x196;
    case 11: return 0x197;
    case 12: return 0x198;
    case 13: return 0x195;
    case 14: return 0x19a;
    case 15: return 0x19b;
    case 16: return 0x19c;
    case 17: return 0x199;
    case 18: return 0x19d;
    case 19: return 0x19e;
    case 20: return 0x1a7;
    case 21: return 0x1a8;
    case 22: return 0x1a9;
    default: return -1;
    }
}
// ---- Enemy_GetAnimImpactFromType ----
// NONMATCHING: 91% jump-table switch layout (+40 bytes); random-case blocks differ
long RS2_Enemy_libs::Enemy_GetAnimImpactFromType(long t) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(char*, this, 0x7c), 0xac) == 0x100) {
        if ((unsigned long)t > 0x22) {
            goto oor;
        }
        switch (t) {
        case 1: return 0x164;
        case 2: return 0x165;
        case 10: return 0x167;
        case 12: return 0x168;
        case 15: return 0x15a;
        case 16: return 0x15b;
        case 17: return 0x15c;
        case 18: return 0x15d;
        case 19: return 0x15e;
        case 20: return 0x15f;
        case 21: return 0x160;
        case 22: return 0x161;
        case 23: return 0x162;
        case 24: return 0x16a;
        case 25: return 0x16b;
        case 26: return 0x16d;
        case 27:
            if (MTH_FloatRand_C(0.0f, 100.0f) < 50.0f) {
                return 0x16e;
            }
            return 0x16f;
        case 28: return 0x16e;
        case 29: return 0x171;
        case 33: return 0x16e;
        case 34: return 0x16e;
        default: return -1;
        }
    }
    if ((unsigned long)t > 0x22) {
        goto oor;
    }
    switch (t) {
    case 1: return 0x14b;
    case 2: return 0x14c;
    case 3: return 0x149;
    case 4: return 0x14a;
    case 5: return 0x14f;
    case 6: return 0x150;
    case 7: return 0x151;
    case 8: return 0x14d;
    case 9: return 0x14e;
    case 10: return 0x156;
    case 11: return 0x157;
    case 12: return 0x158;
    case 13: return 0x152 + MTH_IntRand_C(0, 2);
    case 14: return 0x154 + MTH_IntRand_C(0, 2);
    case 15: return 0x15a;
    case 16: return 0x15b;
    case 17: return 0x15c;
    case 18: return 0x15d;
    case 19: return 0x15e;
    case 20: return 0x15f;
    case 21: return 0x160;
    case 22: return 0x161;
    case 23: return 0x162;
    case 24: return 0x16a;
    case 25: return 0x16b;
    case 26: return 0x16d;
    case 27:
        if (MTH_FloatRand_C(0.0f, 100.0f) < 50.0f) {
            return 0x16e;
        }
        return 0x16f;
    case 28: return 0x16e;
    case 29: return 0x171;
    case 33: return 0x16e;
    case 34:
        if (FLD(long, FLD(char*, this, 0x7c), 0xb0) >= 4) {
            return 0x157;
        }
        return 0x150;
    default: return -1;
    }
oor:
    return 0x162;
}
// ---- Enemy_GetAnimImpactExitFromType ----
long RS2_Enemy_libs::Enemy_GetAnimImpactExitFromType(long t) {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}
// ---- Enemy_GetAnimGrabSuccess ----
long RS2_Enemy_libs::Enemy_GetAnimGrabSuccess() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}
// ---- Enemy_GetAnimMixImpact ----
// NONMATCHING: 72% branch and return-block layout differs (+8 bytes)
long RS2_Enemy_libs::Enemy_GetAnimMixImpact() {
    SCR2CPP_Context ctx(m_scr);
    char* p = FLD(char*, this, 0x78);
    long a = FLD(long, p, 0x20);
    if ((unsigned long)(a - 0x11) <= 2) {
        long n = FLD(long, p, 0x9fc);
        if (n == 1) {
            if ((unsigned long)(FLD(long, FLD(char*, this, 0x7c), 0xac) - 1) <= 1) {
                return 0x1b4;
            }
            return 0x192;
        }
        if (n == 2) {
            if ((unsigned long)(FLD(long, FLD(char*, this, 0x7c), 0xac) - 1) <= 1) {
                return 0x1b3;
            }
            return 0x18f;
        }
        return -1;
    }
    long n2 = FLD(long, p, 0x9fc);
    if (n2 == 1) {
        return 0x190;
    }
    if (n2 == 2) {
        return 0x191;
    }
    if (n2 == 3) {
        return 0x192;
    }
    if (n2 == 4) {
        return 0x18f;
    }
    return -1;
}
// ---- Enemy_GetAnimLift ----
long RS2_Enemy_libs::Enemy_GetAnimLift() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(char*, this, 0x78), 0x1a64) != 0) {
        return 0x1ae;
    }
    return 0x1ab;
}
// ---- Enemy_GetAnimLiftFall ----
long RS2_Enemy_libs::Enemy_GetAnimLiftFall() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0x1ac;
    if (FLD(long, FLD(char*, this, 0x78), 0x1a64) != 0) {
        r = 0x1af;
    }
    return r;
}
// ---- Enemy_GetAnimLiftImpactGround ----
long RS2_Enemy_libs::Enemy_GetAnimLiftImpactGround() {
    SCR2CPP_Context ctx(m_scr);
    char* p = FLD(char*, this, 0x78);
    long r;
    if (FLD(float, p, 0x8) > 0.0f) {
        if (FLD(long, p, 0x1a64) != 0) {
            r = 0x1b0;
        } else {
            r = 0x1ad;
        }
    } else {
        r = (FLD(long, p, 0x1a64) != 0) + 0x1b7;
    }
    return r;
}
// ---- Enemy_GetAnimProjectOnGround ----
long RS2_Enemy_libs::Enemy_GetAnimProjectOnGround() {
    SCR2CPP_Context ctx(m_scr);
    long a = FLD(long, FLD(char*, this, 0x7c), 0x104);
    if (a >= 6) {
        if (a == 8) goto case_1d4;
        if (a >= 9) goto dflt;
        goto case_268;
    }
    if (a == 1) goto case_1d4;
    if (a < 1) goto dflt;
    if (a >= 4) goto case_2c8;
    goto case_298;
case_1d4:
    if (FLD(long, FLD(char*, this, 0x78), 0x1f20) == 2) {
        if (MTH_IntRand_C(0, 2) == 0) return 0x178;
        return 0x179;
    }
    {
        long k = MTH_IntRand_C(0, 3);
        switch (k) {
        case 0: return 0x17b;
        case 1: return 0x17c;
        default: return 0x17a;
        }
    }
case_268:
    if (FLD(long, FLD(char*, this, 0x78), 0x1f20) == 2) return 0x178;
    return 0x17f;
case_298:
    if (FLD(long, FLD(char*, this, 0x78), 0x1f20) == 2) return 0x179;
    return 0x17e;
case_2c8:
    if (FLD(long, FLD(char*, this, 0x78), 0x1f20) == 2) {
        if (MTH_IntRand_C(0, 2) == 0) return 0x178;
        return 0x179;
    }
    return 0x17d;
dflt:
    return -1;
}
// ---- Enemy_IsAnimStanceJumping ----
long RS2_Enemy_libs::Enemy_IsAnimStanceJumping() {
    SCR2CPP_Context ctx(m_scr);
    if ((Enemy_GetCurAnimFlags() & 1) != 0) {
        if (FLD(float, FLD(char*, this, 0x78), 0x1e6c) > 1.0f) {
            return 1;
        }
    }
    return 0;
}
// NONMATCHING: 83% return-0 blocks merged differently (switch on anim)
long RS2_Enemy_libs::Enemy_IsAnimStanceLyingDown() {
    SCR2CPP_Context ctx(m_scr);
    if ((Enemy_GetCurAnimFlags() & 2) == 0) {
        return 0;
    }
    long frame = ACT_ItemCurFrameGet_C(ENM_ACT(this));
    long anim = Enemy_GetAnim();
    switch (anim) {
    case 0x189:
        if (frame > 0xe) {
            return 0;
        }
        break;
    case 0x18a:
        if (frame > 0x14) {
            return 0;
        }
        break;
    default:
        break;
    }
    return 1;
}
// ---- Enemy_GetAnim_UnderImpactEffect ----
long RS2_Enemy_libs::Enemy_GetAnim_UnderImpactEffect() {
    SCR2CPP_Context ctx(m_scr);
    char* p = FLD(char*, this, 0x78);
    long r = -1;
    switch (FLD(long, p, 0x1f20)) {
    case 1:
        r = 0x183;
        if (FLD(long, p, 0x1eb0) == 10) {
            r = 0x173;
        }
        break;
    case 2:
        r = 0x184;
        break;
    case 5:
        r = 0x186;
        break;
    case 3:
        r = 0x185;
        break;
    case 4:
        r = -1;
        break;
    default:
        break;
    }
    return r;
}
// ---- Enemy_GetAnim_RecoverImpactEffect ----
long RS2_Enemy_libs::Enemy_GetAnim_RecoverImpactEffect() {
    SCR2CPP_Context ctx(m_scr);
    char* p = FLD(char*, this, 0x78);
    long r;
    switch (FLD(long, p, 0x1f20)) {
    case 1:
        r = -1;
        if (FLD(long, p, 0x1eb0) == 10) {
            r = 0x174;
        }
        break;
    case 2:
        r = 0x188;
        break;
    case 5:
        r = 0x18d;
        break;
    case 3:
        {
            long t = MTH_IntRand_C(0, 2);
            r = 0x18a + (((-t) & ~t) >> 31);
        }
        break;
    case 4:
        {
            long t = MTH_IntRand_C(0, 2);
            r = 0x18c + (((-t) & ~t) >> 31);
        }
        break;
    default:
        r = 0x189;
        break;
    }
    return r;
}
// ---- Enemy_GetAnimLyingOnGroundDeathWaiting ----
long RS2_Enemy_libs::Enemy_GetAnimLyingOnGroundDeathWaiting() {
    SCR2CPP_Context ctx(m_scr);
    return 0x185;
}
// ---- Enemy_GetAnimEntryDefault ----
long RS2_Enemy_libs::Enemy_GetAnimEntryDefault() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}
// ---- Enemy_GetAnimEntry ----
long RS2_Enemy_libs::Enemy_GetAnimEntry(long type) {
    SCR2CPP_Context ctx(m_scr);
    switch (Enemy_GetEntryType()) {
    case 6:
        switch (type) {
        case 0: return 0x1ba;
        case 1: return 0x1bb;
        case 2:
            switch (Enemy_GetEntryEndType()) {
            case 1: return 0x1bd;
            case 2: return 0x1bc;
            case 0: return 0x1bc;
            default: return 0x1bd;
            }
        }
    case 8:
        switch (type) {
        case 0: return 0x1be;
        case 1: return 0x1bf;
        case 2:
            switch (Enemy_GetEntryEndType()) {
            case 3: return 0x1c1;
            case 4: return 0x1c0;
            case 0: return 0x1c0;
            default: return 0x1c1;
            }
        }
    case 1:
        switch (type) {
        case 0: return 0x1c2;
        case 1: return 0x1c3;
        case 2:
            switch (Enemy_GetEntryEndType()) {
            case 5: return 0x1c5;
            case 6: return 0x1c4;
            case 0: return 0x1c4;
            default: return 0x1c5;
            }
        }
    case 7:
        switch (type) {
        case 0: return 0x1c6;
        case 1: return 0x1c7;
        case 2:
            switch (Enemy_GetEntryEndType()) {
            case 7: return 0x1c9;
            case 8: return 0x1c8;
            case 0: return 0x1c8;
            default: return 0x1c9;
            }
        }
    case 2:
        switch (type) {
        case 0: return 0x1ca;
        case 1: return 0x1cb;
        case 2:
            switch (Enemy_GetEntryEndType()) {
            case 9: return 0x1cd;
            case 10: return 0x1cc;
            case 0: return 0x1cc;
            default: return 0x1cd;
            }
        }
    case 4:
        return 0x1ce;
    case 5:
        return 0x1cf;
    case 9:
        switch (type) {
        case 0: return 0x1d0;
        case 1: return -1;
        case 2:
            switch (Enemy_GetEntryEndType()) {
            case 1: return 0x1bd;
            case 2: return 0x1bc;
            case 3: return 0x1c1;
            case 4: return 0x1c0;
            case 5: return 0x1c5;
            case 6: return 0x1c4;
            case 7: return 0x1c9;
            case 8: return 0x1c8;
            case 9: return 0x1cd;
            case 10: return 0x1cc;
            default: return 0x1cd;
            }
        }
    case 10:
        return 0x1d1;
    case 11:
        switch (type) {
        case 0: return 0x1d2;
        case 1:
            switch (Enemy_GetEntryEndType()) {
            case 1: case 2: return 0x1bb;
            case 3: case 4: return 0x1bf;
            case 5: case 6: return 0x1c3;
            case 7: case 8: return 0x1c7;
            case 9: case 10: return 0x1cb;
            default: return 0x1cb;
            }
        case 2:
            switch (Enemy_GetEntryEndType()) {
            case 1: return 0x1bd;
            case 2: return 0x1bc;
            case 3: return 0x1c1;
            case 4: return 0x1c0;
            case 5: return 0x1c5;
            case 6: return 0x1c4;
            case 7: return 0x1c9;
            case 8: return 0x1c8;
            case 9: return 0x1cd;
            case 10: return 0x1cc;
            default: return 0x1cd;
            }
        }
    default:
        return Enemy_GetAnimEntryDefault();
    }
}
// ---- Enemy_HasOneAnimEntry ----
// NONMATCHING: 94% switch block layout (+16 bytes)
long RS2_Enemy_libs::Enemy_HasOneAnimEntry() {
    SCR2CPP_Context ctx(m_scr);
    switch (Enemy_GetEntryType()) {
    case 1: return 0;
    case 2: return 0;
    case 3: return 1;
    case 4: return 1;
    case 5: return 1;
    case 6: return 0;
    case 7: return 0;
    case 8: return 0;
    case 9: return 0;
    case 10: return 1;
    case 11: return 0;
    default: return 1;
    }
}
// ---- Enemy_GetAnimFall ----
long RS2_Enemy_libs::Enemy_GetAnimFall() {
    SCR2CPP_Context ctx(m_scr);
    return 0x1ba;
}
// ---- Enemy_PlayAnimImpactShotOnGround ----
void RS2_Enemy_libs::Enemy_PlayAnimImpactShotOnGround() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_PlayAnimForced(0x181, 6.0f);
}
// ---- Enemy_GetAnimMixShoot ----
long RS2_Enemy_libs::Enemy_GetAnimMixShoot() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}
// ---- Enemy_GetAnimProtect ----
long RS2_Enemy_libs::Enemy_GetAnimProtect() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}
// ---- Enemy_GetAnimProtectBroken ----
long RS2_Enemy_libs::Enemy_GetAnimProtectBroken() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}
// ---- Enemy_GetAnimBuffed ----
long RS2_Enemy_libs::Enemy_GetAnimBuffed() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}
// ---- Enemy_PlayAnimExitCombat ----
void RS2_Enemy_libs::Enemy_PlayAnimExitCombat() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimTransition ----
void RS2_Enemy_libs::Enemy_PlayAnimTransition() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimExitCombatWalkBack ----
void RS2_Enemy_libs::Enemy_PlayAnimExitCombatWalkBack() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimAttack ----
void RS2_Enemy_libs::Enemy_PlayAnimAttack() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimAttackShoot ----
void RS2_Enemy_libs::Enemy_PlayAnimAttackShoot() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimGunReload ----
void RS2_Enemy_libs::Enemy_PlayAnimGunReload() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimGunAim ----
void RS2_Enemy_libs::Enemy_PlayAnimGunAim() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimAttackSlash ----
void RS2_Enemy_libs::Enemy_PlayAnimAttackSlash() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimCounterAttack ----
void RS2_Enemy_libs::Enemy_PlayAnimCounterAttack() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimKick ----
void RS2_Enemy_libs::Enemy_PlayAnimKick() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimDazed ----
void RS2_Enemy_libs::Enemy_PlayAnimDazed() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_PlayAnimForced(0x183, 0.0f);
}
// ---- Enemy_PlayAnimFinishKillProject ----
void RS2_Enemy_libs::Enemy_PlayAnimFinishKillProject() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimWaitStunned ----
void RS2_Enemy_libs::Enemy_PlayAnimWaitStunned() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimWaitFinishKill ----
void RS2_Enemy_libs::Enemy_PlayAnimWaitFinishKill() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_GetAnimWait ----
long RS2_Enemy_libs::Enemy_GetAnimWait() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}
// ---- Enemy_PlayAnimWait ----
void RS2_Enemy_libs::Enemy_PlayAnimWait() {
    SCR2CPP_Context ctx(m_scr);
    long r = Enemy_GetAnimWait();
    if (r != -1) {
        Enemy_PlayAnim(r, 1.0f);
    } else {
        if (Enemy_IsAnimType(1) == 0) {
            Enemy_ErrorString("In PlayAnimWait, can not find animation");
        }
    }
}
// ---- Enemy_PlayAnimWaitTransToNoGuard ----
void RS2_Enemy_libs::Enemy_PlayAnimWaitTransToNoGuard() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimWaitFidget ----
void RS2_Enemy_libs::Enemy_PlayAnimWaitFidget() {
    SCR2CPP_Context ctx(m_scr);
}
// ---- Enemy_PlayAnimAggroWait ----
void RS2_Enemy_libs::Enemy_PlayAnimAggroWait() {
    SCR2CPP_Context ctx(m_scr);
}
