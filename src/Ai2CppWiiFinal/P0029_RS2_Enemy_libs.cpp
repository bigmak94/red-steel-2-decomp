#include "ai2cpp/scr2cpp.h"

struct S_DamageContext;
struct S_FightEvent;
struct SCR_tt_Trigger_;
struct MDF;
struct ACT;

float MTH_VecSqrNorm_C(MTH_tt_Vector3*);
long MTH_IntRand_C(long, long);
float MTH_FloatLimit_C(float, float, float);
float MTH_FloatAbs_C(float);
void ACT_ForceBlend_C(ACT*, long);

class RS2_Enemy_libs : public SCR2CPP_BaseModel {
public:
    char pad8[0x78 - 0x8];
    void* m_p78;   // 0x78
    void* m_p7c;   // 0x7c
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
    virtual long Enemy_PlayAnimImpactExit();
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
    void Enemy_PlayAnimForced(long, float);
    float Enemy_GetCurAnimDuration();
    void Enemy_ErrorString(char*);
    void Enemy_SetRotationForDeathFront();
    void Enemy_SetRotationForDeathBack();
    long Enemy_GetEcoEntryType();
    long Enemy_GetCurAnimFlags();
    void Enemy_SetForceBlendFromDistToGround();
};

void RS2_Enemy_libs::Enemy_SetForceBlendFromDistToGround() {
    SCR2CPP_Context ctx(m_scr);
    long v;
    if (Enemy_GetCurAnimFlags() & 2) {
        v = 6;
    } else {
        float x = *(float*)((char*)m_p78 + 0x1e6c);
        v = (long)MTH_FloatAbs_C(MTH_FloatLimit_C(20.0f * (x - 1.0f), -10.0f, 30.0f));
    }
    ACT_ForceBlend_C(*(ACT**)((char*)m_p78 + 0x18), v);
}

// NONMATCHING: 95.9%: stack frame 0x40 vs 0x30 (temp float[3] local layout) and m_vars register choice differ
void RS2_Enemy_libs::Enemy_PlayAnimDeath() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_p7c + 0x2e14) = 5;
    if (Enemy_IsAnimStanceJumping()) {
        *(long*)((char*)m_p7c + 0xb0) = 4;
        vector* dst = (vector*)((char*)m_p7c + 0xe4);
        dst->x = 0.0f;
        dst->y = 0.0f;
        float tmp_f[3];
        tmp_f[0] = 0.0f;
        tmp_f[1] = 0.0f;
        tmp_f[2] = 1.0f;
        dst->z = 1.0f;
    }
    if (*(long*)((char*)m_p7c + 0xa0) == 5) {
        *(long*)((char*)m_p7c + 0xb0) = 4;
    }
    if ((unsigned long)(*(long*)((char*)m_p78 + 0x24) - 0x11) <= 1) {
        *(long*)((char*)m_p7c + 0xb0) = 4;
        if (*(long*)((char*)m_p7c + 0xa0) != 1) {
            *(long*)((char*)m_p7c + 0xa0) = 1;
            *(long*)((char*)m_p7c + 0xac) = (MTH_IntRand_C(0, 2) > 0) ? 1 : 2;
        }
    }
    if (Enemy_IsAnimStanceLyingDown()) {
        *(long*)((char*)m_p7c + 0x2e14) = 0x14;
    } else {
        long s = *(long*)((char*)m_p7c + 0xa0);
        if (s == 2 || s == 4 || s == 0xd) {
            long b = *(long*)((char*)m_p7c + 0x104);
            if ((unsigned long)(b - 3) > 3) {
                if ((unsigned long)(b - 7) <= 1 || (unsigned long)(b - 1) <= 1) {
                    if (*(long*)((char*)m_p78 + 0x17cc) != 0) {
                        Enemy_SetRotationForDeathFront();
                    }
                    if (MTH_VecSqrNorm_C((MTH_tt_Vector3*)((char*)m_p7c + 0xe4)) > 25.0f || (*(long*)((char*)m_p7c + 0xb0) == 2 && *(long*)((char*)m_p7c + 0xa4) != 6)) {
                        switch (*(long*)((char*)m_p78 + 0x29c)) {
                case 1:
                    *(long*)((char*)m_p7c + 0x2e14) = 4;
                    break;
                case 2:
                    *(long*)((char*)m_p7c + 0x2e14) = 5;
                    break;
                case 4:
                    *(long*)((char*)m_p7c + 0x2e14) = 6;
                    break;
                }
                    } else {
                        switch (*(long*)((char*)m_p78 + 0x29c)) {
                case 1:
                    *(long*)((char*)m_p7c + 0x2e14) = 1;
                    break;
                case 2:
                    *(long*)((char*)m_p7c + 0x2e14) = 2;
                    break;
                case 4:
                    *(long*)((char*)m_p7c + 0x2e14) = 3;
                    break;
                }
                    }
                }
            } else {
                if (*(long*)((char*)m_p78 + 0x17cc) != 0) {
                    Enemy_SetRotationForDeathBack();
                }
                if (MTH_VecSqrNorm_C((MTH_tt_Vector3*)((char*)m_p7c + 0xe4)) > 25.0f || (*(long*)((char*)m_p7c + 0xb0) == 2 && *(long*)((char*)m_p7c + 0xa4) != 6)) {
                    {
                long a = *(long*)((char*)m_p78 + 0x29c);
                if ((unsigned long)(a - 1) <= 1 || a == 4) {
                    *(long*)((char*)m_p7c + 0x2e14) = 8;
                }
            }
                } else {
                    {
                long a = *(long*)((char*)m_p78 + 0x29c);
                if ((unsigned long)(a - 1) <= 1 || a == 4) {
                    *(long*)((char*)m_p7c + 0x2e14) = 7;
                }
            }
                }
            }
        } else if (s == 0xa) {
            float f = *(float*)((char*)m_p78 + 0x4a0);
            if (-99.0f == f) {
                *(long*)((char*)m_p7c + 0x2e14) = 0x16;
            } else if (-98.0f == f) {
                *(long*)((char*)m_p7c + 0x2e14) = 0x15;
            } else {
                *(long*)((char*)m_p7c + 0x2e14) = 0x10;
            }
        } else {
            long b = *(long*)((char*)m_p7c + 0x100);
            if ((unsigned long)(b - 3) > 3) {
                if ((unsigned long)(b - 7) <= 1 || (unsigned long)(b - 1) <= 1) {
                    if (*(long*)((char*)m_p78 + 0x17cc) != 0) {
                        Enemy_SetRotationForDeathFront();
                    }
                    long b0 = *(long*)((char*)m_p7c + 0xb0);
                    if ((unsigned long)(b0 - 1) > 1) {
                        switch (b0) {
                        case 3:
                            switch (*(long*)((char*)m_p7c + 0xac)) {
                            case 1:
                                *(long*)((char*)m_p7c + 0x2e14) = 0xa;
                                break;
                            case 2:
                                *(long*)((char*)m_p7c + 0x2e14) = 0xb;
                                break;
                            case 4:
                                *(long*)((char*)m_p7c + 0x2e14) = 0xd;
                                break;
                            case 8:
                                *(long*)((char*)m_p7c + 0x2e14) = 0xc;
                                break;
                            }
                            break;
                        case 4:
                            switch (*(long*)((char*)m_p7c + 0xac)) {
                            case 1:
                                *(long*)((char*)m_p7c + 0x2e14) = 0xe;
                                break;
                            case 2:
                                *(long*)((char*)m_p7c + 0x2e14) = 0xf;
                                break;
                            case 4:
                                *(long*)((char*)m_p7c + 0x2e14) = 0x11;
                                break;
                            case 8:
                                *(long*)((char*)m_p7c + 0x2e14) = 0x10;
                                break;
                            }
                            break;
                        }
                    } else {
                        *(long*)((char*)m_p7c + 0x2e14) = 9;
                    }
                }
            } else {
                if (*(long*)((char*)m_p78 + 0x17cc) != 0) {
                    Enemy_SetRotationForDeathBack();
                }
                long b0 = *(long*)((char*)m_p7c + 0xb0);
                if ((unsigned long)(b0 - 1) > 1) {
                    switch (b0) {
                    case 3: {
                        long a = *(long*)((char*)m_p7c + 0xac);
                        if ((unsigned long)(a - 1) <= 1 || a == 4 || a == 8) {
                            *(long*)((char*)m_p7c + 0x2e14) = 0x12;
                        }
                        break;
                    }
                    case 4: {
                        long a = *(long*)((char*)m_p7c + 0xac);
                        if ((unsigned long)(a - 1) <= 1 || a == 4 || a == 8) {
                            *(long*)((char*)m_p7c + 0x2e14) = 0x13;
                        }
                        break;
                    }
                    }
                } else {
                    *(long*)((char*)m_p7c + 0x2e14) = 0x12;
                }
            }
        }
    }
    {
        long anim = Enemy_GetAnimDeathFromType(*(long*)((char*)m_p7c + 0x2e14));
        if (anim != -1) {
            Enemy_PlayAnimWait();
            Enemy_SetForceBlendFromDistToGround();
            Enemy_PlayAnimForced(anim, 0.0f);
        } else {
            Enemy_ErrorString("In play anim Death, can not found animation !");
        }
    }
}

long RS2_Enemy_libs::Enemy_GetAnimDodge(long) {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}

void RS2_Enemy_libs::Enemy_PlayAnimDodge() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimFall() {
    SCR2CPP_Context ctx(m_scr);
}

long RS2_Enemy_libs::Enemy_GetAnimContextualFall(long) {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

void RS2_Enemy_libs::Enemy_PlayAnimRoarOnLowHp() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimImpactChest_Katana() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimImpactStabed() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_p7c + 0x2e10) = 0;
    *(float*)((char*)m_p78 + 0x1ce8) = 0.0f;
    long b = *(long*)((char*)m_p7c + 0x100);
    if ((unsigned long)(b - 3) > 3) {
        if ((unsigned long)(b - 7) <= 1 || (unsigned long)(b - 1) <= 1) {
            Enemy_SetRotationForImpactFront();
            switch (*(long*)((char*)m_p7c + 0xb0)) {
            case 2:
                *(long*)((char*)m_p7c + 0x2e10) = 1;
                break;
            case 4:
                *(long*)((char*)m_p7c + 0x2e10) = 0xa;
                break;
            }
        }
    } else {
        Enemy_SetRotationForImpactBack();
        switch (*(long*)((char*)m_p7c + 0xb0)) {
        case 2:
            *(long*)((char*)m_p7c + 0x2e10) = 2;
            break;
        case 4:
            *(long*)((char*)m_p7c + 0x2e10) = 0xc;
            break;
        }
    }
    long anim = Enemy_GetAnimImpactFromType(*(long*)((char*)m_p7c + 0x2e10));
    if (anim != -1) {
        Enemy_PlayAnimForced(anim, 8.0f);
        *(float*)((char*)m_p78 + 0x1c88) = Enemy_GetCurAnimDuration();
    } else {
        Enemy_ErrorString("In play anim Impact Stab, can not found animtion");
        *(float*)((char*)m_p78 + 0x1c88) = Enemy_GetCurAnimDuration();
    }
}

// NONMATCHING: 99.8%: only relocation names differ (jump table and string literal pool), instructions identical
void RS2_Enemy_libs::Enemy_PlayAnimImpactChest_Procedural() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_p7c + 0x2e10) = 0;
    switch (*(long*)((char*)m_p7c + 0x100)) {
    case 1:
    case 8:
        Enemy_SetRotationForImpactFront();
        switch (*(long*)((char*)m_p7c + 0xac)) {
        case 4:
            *(long*)((char*)m_p7c + 0x2e10) = 6;
            break;
        case 8:
            *(long*)((char*)m_p7c + 0x2e10) = 5;
            break;
        case 2:
            *(long*)((char*)m_p7c + 0x2e10) = 9;
            break;
        case 1:
            *(long*)((char*)m_p7c + 0x2e10) = 8;
            break;
        }
        break;
    case 2:
        switch (*(long*)((char*)m_p7c + 0xac)) {
        case 4:
        case 8:
            Enemy_SetRotationForImpactFront();
            *(long*)((char*)m_p7c + 0x2e10) = 9;
            break;
        case 2:
            Enemy_SetRotationForImpactRight();
            *(long*)((char*)m_p7c + 0x2e10) = 7;
            break;
        case 1:
            Enemy_SetRotationForImpactRight();
            *(long*)((char*)m_p7c + 0x2e10) = 5;
            break;
        }
        break;
    case 3:
        switch (*(long*)((char*)m_p7c + 0xac)) {
        case 4:
        case 8:
            Enemy_SetRotationForImpactBack();
            *(long*)((char*)m_p7c + 0x2e10) = 7;
            break;
        case 2:
            Enemy_SetRotationForImpactRight();
            *(long*)((char*)m_p7c + 0x2e10) = 7;
            break;
        case 1:
            Enemy_SetRotationForImpactRight();
            *(long*)((char*)m_p7c + 0x2e10) = 5;
            break;
        }
        break;
    case 4:
    case 5:
        Enemy_SetRotationForImpactBack();
        *(long*)((char*)m_p7c + 0x2e10) = 7;
        break;
    case 7:
        switch (*(long*)((char*)m_p7c + 0xac)) {
        case 4:
        case 8:
            Enemy_SetRotationForImpactFront();
            *(long*)((char*)m_p7c + 0x2e10) = 8;
            break;
        case 2:
            Enemy_SetRotationForImpactLeft();
            *(long*)((char*)m_p7c + 0x2e10) = 5;
            break;
        case 1:
            Enemy_SetRotationForImpactLeft();
            *(long*)((char*)m_p7c + 0x2e10) = 7;
            break;
        }
        break;
    case 6:
        switch (*(long*)((char*)m_p7c + 0xac)) {
        case 4:
        case 8:
            Enemy_SetRotationForImpactBack();
            *(long*)((char*)m_p7c + 0x2e10) = 7;
            break;
        case 2:
            Enemy_SetRotationForImpactLeft();
            *(long*)((char*)m_p7c + 0x2e10) = 5;
            break;
        case 1:
            Enemy_SetRotationForImpactLeft();
            *(long*)((char*)m_p7c + 0x2e10) = 7;
            break;
        }
        break;
    default:
        break;
    }
    long b0 = *(long*)((char*)m_p7c + 0xb0);
    if ((unsigned long)(b0 - 4) > 1) {
        if (b0 == 1) {
            switch (*(long*)((char*)m_p7c + 0x2e10)) {
            case 5:
            case 6:
                *(long*)((char*)m_p7c + 0x2e10) = 1;
                break;
            case 8:
                *(long*)((char*)m_p7c + 0x2e10) = 3;
                break;
            case 9:
                *(long*)((char*)m_p7c + 0x2e10) = 4;
                break;
            case 7:
                *(long*)((char*)m_p7c + 0x2e10) = 2;
                break;
            }
        }
    } else {
        switch (*(long*)((char*)m_p7c + 0x2e10)) {
        case 5:
            *(long*)((char*)m_p7c + 0x2e10) = 0xa;
            break;
        case 6:
            *(long*)((char*)m_p7c + 0x2e10) = 0xb;
            break;
        case 8:
            *(long*)((char*)m_p7c + 0x2e10) = 0xd;
            break;
        case 9:
            *(long*)((char*)m_p7c + 0x2e10) = 0xe;
            break;
        case 7:
            *(long*)((char*)m_p7c + 0x2e10) = 0xc;
            break;
        }
    }
    long anim = Enemy_GetAnimImpactFromType(*(long*)((char*)m_p7c + 0x2e10));
    if (anim != -1) {
        Enemy_PlayAnimForced(anim, 8.0f);
        *(float*)((char*)m_p78 + 0x1c88) = Enemy_GetCurAnimDuration();
    } else {
        Enemy_ErrorString("In play anim Impact Chest Procedural, can not found animation");
        *(float*)((char*)m_p78 + 0x1c88) = 0.0f;
    }
}

void RS2_Enemy_libs::Enemy_PlayAnimImpactChest() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_p7c + 0x2e10) = 0;
    long s = *(long*)((char*)m_p7c + 0xa0);
    switch (s) {
    case 2:
    case 0xd:
    case 4: {
        unsigned long idx = *(long*)((char*)m_p7c + 0x104);
        switch (idx) {
        case 5:
            Enemy_SetRotationForImpactBack();
            *(long*)((char*)m_p7c + 0x2e10) = 0x15;
            break;
        case 4:
            Enemy_SetRotationForImpactBack();
            *(long*)((char*)m_p7c + 0x2e10) = 0x16;
            break;
        case 8:
            Enemy_SetRotationForImpactFront();
            *(long*)((char*)m_p7c + 0x2e10) = 0x10;
            break;
        case 1:
            Enemy_SetRotationForImpactFront();
            *(long*)((char*)m_p7c + 0x2e10) = 0x11;
            break;
        case 7:
            Enemy_SetRotationForImpactLeft();
            *(long*)((char*)m_p7c + 0x2e10) = 9;
            break;
        case 6:
            Enemy_SetRotationForImpactLeft();
            *(long*)((char*)m_p7c + 0x2e10) = 9;
            break;
        case 2:
            Enemy_SetRotationForImpactRight();
            *(long*)((char*)m_p7c + 0x2e10) = 8;
            break;
        case 3:
            Enemy_SetRotationForImpactRight();
            *(long*)((char*)m_p7c + 0x2e10) = 8;
            break;
        default:
            Enemy_SetRotationForImpactFront();
            *(long*)((char*)m_p7c + 0x2e10) = 5;
            break;
        }
        break;
    }
    case 8: {
        switch (*(long*)((char*)m_p7c + 0x38)) {
        case 1:
            *(long*)((char*)m_p7c + 0x2e10) = 0x18;
            break;
        case 2:
            *(long*)((char*)m_p7c + 0x2e10) = 0x19;
            break;
        default:
            *(long*)((char*)m_p7c + 0x2e10) = (MTH_IntRand_C(0, 2) > 0) + 0x18;
            break;
        }
        break;
    }
    case 0xb:
        *(long*)((char*)m_p7c + 0x2e10) = 0x21;
        break;
    case 5:
        *(long*)((char*)m_p7c + 0x2e10) = 0x22;
        break;
    case 6:
        Enemy_PlayAnimDazed();
        return;
    default:
        if (*(long*)((char*)m_p7c + 0xac) == 0x100) {
            Enemy_PlayAnimImpactStabed();
        } else {
            Enemy_PlayAnimImpactChest_Procedural();
        }
        return;
    }
    long anim = Enemy_GetAnimImpactFromType(*(long*)((char*)m_p7c + 0x2e10));
    if (anim != -1) {
        Enemy_PlayAnimForced(anim, 8.0f);
    }
}

void RS2_Enemy_libs::Enemy_PlayAnimImpactHead() {
    SCR2CPP_Context ctx(m_scr);
    long s = *(long*)((char*)m_p7c + 0xa0);
    if (s == 2 || s == 0xd) {
        long b = *(long*)((char*)m_p7c + 0x104);
        switch (b) {
        case 7:
        case 8:
        case 1:
        case 2:
            Enemy_SetRotationForImpactFront();
            *(long*)((char*)m_p7c + 0x2e10) = 0xf;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            Enemy_SetRotationForImpactBack();
            *(long*)((char*)m_p7c + 0x2e10) = 0x14;
            break;
        default:
            Enemy_SetRotationForImpactFront();
            *(long*)((char*)m_p7c + 0x2e10) = 0xf;
            break;
        }
        long anim = Enemy_GetAnimImpactFromType(*(long*)((char*)m_p7c + 0x2e10));
        if (anim != -1) {
            Enemy_PlayAnimForced(anim, 8.0f);
        }
    } else {
        Enemy_PlayAnimImpactChest();
    }
}

void RS2_Enemy_libs::Enemy_PlayAnimImpactLegs() {
    SCR2CPP_Context ctx(m_scr);
    long s = *(long*)((char*)m_p7c + 0xa0);
    if (s == 2 || s == 0xd) {
        long b = *(long*)((char*)m_p7c + 0x104);
        switch (b) {
        case 8:
            Enemy_SetRotationForImpactFront();
            *(long*)((char*)m_p7c + 0x2e10) = 0x12;
            break;
        case 1:
            Enemy_SetRotationForImpactFront();
            *(long*)((char*)m_p7c + 0x2e10) = 0x13;
            break;
        case 7:
            Enemy_SetRotationForImpactLeft();
            *(long*)((char*)m_p7c + 0x2e10) = 0x12;
            break;
        case 2:
            Enemy_SetRotationForImpactRight();
            *(long*)((char*)m_p7c + 0x2e10) = 0x13;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            Enemy_SetRotationForImpactBack();
            *(long*)((char*)m_p7c + 0x2e10) = 0x17;
            break;
        default:
            Enemy_SetRotationForImpactFront();
            *(long*)((char*)m_p7c + 0x2e10) = 0x12;
            break;
        }
        long anim = Enemy_GetAnimImpactFromType(*(long*)((char*)m_p7c + 0x2e10));
        if (anim != -1) {
            Enemy_PlayAnimForced(anim, 8.0f);
        }
    } else {
        Enemy_PlayAnimImpactChest();
    }
}

void RS2_Enemy_libs::Enemy_PlayAnimImpact() {
    SCR2CPP_Context ctx(m_scr);
    Enemy_PlayAnimWait();
    Enemy_SetForceBlendFromDistToGround();
    switch (*(long*)((char*)m_p78 + 0x29c)) {
    case 1:
        Enemy_PlayAnimImpactHead();
        break;
    case 4:
        Enemy_PlayAnimImpactLegs();
        break;
    default:
        Enemy_PlayAnimImpactChest();
        break;
    }
}

long RS2_Enemy_libs::Enemy_PlayAnimImpactExit() {
    SCR2CPP_Context ctx(m_scr);
    long anim = Enemy_GetAnimImpactExitFromType(*(long*)((char*)m_p7c + 0x2e10));
    if (anim == -1) {
        return 0;
    }
    Enemy_PlayAnimForced(anim, 8.0f);
    return 1;
}

void RS2_Enemy_libs::Enemy_PlayAnimGetAttackTicket() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimJumpBackFast() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimPreAttack() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimPostAttack() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimProtect() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimProtectBroken() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimShiftSide() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimTaunt() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimIdle() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimIdleMock() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimTalk() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimDestroyTruck() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimSitOnCase() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimSitOnChair() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimSitOnGround() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimGuard() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimGiveInstructions() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimGuardWall(long) {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimRepair(long) {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimSharpenKatana() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimHeavyDestroy() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimHeavyThrone() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimTraining(long) {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimWaitBeforeHelp() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimHelp() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimNIHvsENH() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimENHvsNIH() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimTryToBreakDoor() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimEntry() {
    SCR2CPP_Context ctx(m_scr);
    switch (Enemy_GetEcoEntryType()) {
    case 1:
        Enemy_PlayAnimTalk();
        break;
    case 3:
        Enemy_PlayAnimDestroyTruck();
        break;
    case 4:
        Enemy_PlayAnimSitOnCase();
        break;
    case 5:
        Enemy_PlayAnimSitOnChair();
        break;
    case 6:
        Enemy_PlayAnimSitOnGround();
        break;
    case 7:
        Enemy_PlayAnimGuard();
        break;
    case 8:
        Enemy_PlayAnimGiveInstructions();
        break;
    case 9:
        Enemy_PlayAnimGuardWall(1);
        break;
    case 10:
        Enemy_PlayAnimGuardWall(2);
        break;
    case 11:
        Enemy_PlayAnimGuardWall(3);
        break;
    case 12:
        Enemy_PlayAnimRepair(1);
        break;
    case 13:
        Enemy_PlayAnimRepair(2);
        break;
    case 14:
        Enemy_PlayAnimRepair(3);
        break;
    case 15:
        Enemy_PlayAnimSharpenKatana();
        break;
    case 16:
        Enemy_PlayAnimHeavyDestroy();
        break;
    case 17:
        Enemy_PlayAnimHeavyThrone();
        break;
    case 18:
        Enemy_PlayAnimTraining(1);
        break;
    case 19:
        Enemy_PlayAnimTraining(2);
        break;
    case 20:
        Enemy_PlayAnimWaitBeforeHelp();
        break;
    case 21:
        Enemy_PlayAnimENHvsNIH();
        break;
    case 22:
        Enemy_PlayAnimNIHvsENH();
        break;
    case 23:
        Enemy_PlayAnimTryToBreakDoor();
        break;
    default:
        Enemy_PlayAnimIdle();
        break;
    }
}

void RS2_Enemy_libs::Enemy_PlayAnimTurnStepL() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimTurnStepR() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimTurn180() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimTurn90R() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimTurn90L() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_PlayAnimFightingBark() {
    SCR2CPP_Context ctx(m_scr);
}

