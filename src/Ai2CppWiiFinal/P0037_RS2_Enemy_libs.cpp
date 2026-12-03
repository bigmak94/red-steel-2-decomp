#include "ai2cpp/scr2cpp.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct S_DamageContext;
struct S_FightEvent;
struct SCR_tt_Trigger_;
struct MDF;
struct SKL;

float MTH_FloatRand_C(float a, float b);
float TIME_Get_C();
void* SCR_go_GetUniverseInit();
void* SCR_ObjMe_C();
void* SCR_MainActorGet_C(long idx);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MTH_VecNormalize_C(MTH_tt_Vector3* in, MTH_tt_Vector3* out);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* in);
vector operator*(const vector& v, float f);
vector operator/(const vector& v, float f);
float DegToRad(SCR* scr, object o, float f);
void MTH_VecCrossProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* out);
void MTH_VecRotate_C(MTH_tt_Vector3* in, float ang, MTH_tt_Vector3* axis, MTH_tt_Vector3* out);
void SCR_AddFilter_C(long a, long b, long c, long d, long e);
long RAY_CastWorld_C(MTH_tt_Vector3* from, MTH_tt_Vector3* to, long mask);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long MTH_FloatNullEpsilon_C(float f);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
float MTH_FloatAbs_C(float f);
float MTH_FloatLimit_C(float v, float lo, float hi);
void MTH_VecNorm_C(MTH_tt_Vector3* v);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* out);
OBJ* MDF_OwnerGet_C(void* m);
class RS2_PlayerController_libs;
class RS2_Pawn_Player_libs {
public:
    RS2_PlayerController_libs* PawnPlr_GetController();
};
class RS2_PlayerController_libs {
public:
    long PC_GetAction();
    void* PC_GetCamera();
    vector PC_GetAimedDirection();
};
void* SCR_go_GetNativeObject(SCR* scr);
void* OBJ_MDFGet_C(OBJ* o, long id, long idx);
OBJ* SKL_ObjGetByChannel_C(SKL* skl, long ch);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
extern void* lbl_1_bss_1C0[7];

class RS2_EnemyManager_libs {
public:
    long EnemyManager_GetNbOfTicketsLimit(long n);
    long EnemyManager_CanStartAttackBack(object o);
    void EnemyManager_SetLastEnemyAttacking(object o);
    long EnemyManager_AllowEnemyAndLaunchReflexAttack(object o);
    void EnemyManager_NotifyGuardBreakerImpossible(object o);
    void EnemyManager_NotifyRushLongImpossible(object o);
    void EnemyManager_UpdateEnemyInfo();
};

class RS2_Enemy_libs : public SCR2CPP_BaseModel {
public:
    char pad8[0x78 - 0x8];
    void* m_vars;        // 0x78
    void* m_initVars;    // 0x7C
    void* m_staticVars;  // 0x80
    RS2_Enemy_libs(SCR* scr);
    virtual ~RS2_Enemy_libs();
    virtual void Actor_IsActive();   // slot 8
    virtual void Actor_IsDead();   // slot 9
    virtual void Actor_GetHealth();   // slot 10
    virtual void Actor_SetHealth(long);   // slot 11
    virtual void Actor_GetAutoDamageFromSlash();   // slot 12
    virtual void Actor_Activate(long);   // slot 13
    virtual void Actor_TakeDamage(S_DamageContext);   // slot 14
    virtual void Actor_DamageContextOut_Reset();   // slot 15
    virtual void Actor_DamageContextOut_SetResult(long);   // slot 16
    virtual void Actor_DamageContextIn_GetResult();   // slot 17
    virtual void Actor_SetGameMatId(long);   // slot 18
    virtual void Actor_GetPosition();   // slot 19
    virtual void Actor_GetSpecialMoveStartPos();   // slot 20
    virtual void Actor_GetLookAtPos();   // slot 21
    virtual void Actor_GetPointingZoneCenter();   // slot 22
    virtual void Actor_GetTargettingFeedbackCenter();   // slot 23
    virtual void Actor_CanFeedbackTargetting();   // slot 24
    virtual void Actor_GetSnapDistance();   // slot 25
    virtual void Actor_GetColDistance();   // slot 26
    virtual void Actor_GetAutoLockingRange();   // slot 27
    virtual void Actor_GetPointingZoneRadius();   // slot 28
    virtual void Actor_GetCursorAttractionPower();   // slot 29
    virtual void Actor_IsPlayerDetected();   // slot 30
    virtual void Actor_GetTimeOfDeath();   // slot 31
    virtual void Actor_GetDeathLatency();   // slot 32
    virtual void Actor_GetNumImpactAreas();   // slot 33
    virtual void Actor_GetImpactAreaObject(long);   // slot 34
    virtual void Actor_GetHeadImpactAreaObject();   // slot 35
    virtual void Actor_IsFightingTarget();   // slot 36
    virtual void Actor_GetShootAssistRange();   // slot 37
    virtual void Actor_HasToCheckWall();   // slot 38
    virtual void Actor_GetLastCheckWall();   // slot 39
    virtual void Actor_SetLastCheckWall(float);   // slot 40
    virtual void Actor_DamageContext_Reset(S_DamageContext&);   // slot 41
    virtual void Pawn_PlayAnim(long, long, float);   // slot 42
    virtual void Pawn_SetCurAnimRatio(float);   // slot 43
    virtual void Pawn_SetCurAnimFrame(long);   // slot 44
    virtual void Pawn_ProcessEnemyMeleeAttackStart(object);   // slot 45
    virtual void Pawn_ProcessEnemyMeleeAttackImpact(object);   // slot 46
    virtual void Pawn_ProcessEnemyShootStart(object);   // slot 47
    virtual void Pawn_ProcessMyMeleeAttackParried(object);   // slot 48
    virtual void Pawn_GetSnapDistance();   // slot 49
    virtual void Pawn_GetLookAtPos();   // slot 50
    virtual void Pawn_GetTargettingFeedbackCenter();   // slot 51
    virtual void Pawn_IsPlayerDetected();   // slot 52
    virtual void Pawn_NotifyPlayerPowerSlash(long, long);   // slot 53
    virtual void Pawn_ResetPlayerSlashSpam();   // slot 54
    virtual void Pawn_ActivateCollisionCylinder(long);   // slot 55
    virtual void Pawn_AddImpactArea(long, long, long, vector, vector, vector);   // slot 56
    virtual void Pawn_ActivateImpactAreas(long);   // slot 57
    virtual void Pawn_GetLastSlashImpactArea();   // slot 58
    virtual void Pawn_GetHeadImpactAreaObject();   // slot 59
    virtual void Enemy_AddInTargettingManager();   // slot 60
    virtual void Enemy_Activate(long);   // slot 61
    virtual void Enemy_IsDead();   // slot 62
    virtual void Enemy_InitializeGrenade();   // slot 63
    virtual void Enemy_SetGrenadeState(long);   // slot 64
    virtual void Enemy_AttachWeapons();   // slot 65
    virtual void Enemy_DetachWeapons();   // slot 66
    virtual void Enemy_InitiliazeAttackDescriptor();   // slot 67
    virtual void Enemy_InitiliazeComboDescriptor();   // slot 68
    virtual void Enemy_InitiliazeSettings();   // slot 69
    virtual void Enemy_InitializeArmour();   // slot 70
    virtual void Enemy_InitializeDrone();   // slot 71
    virtual void Enemy_FinishKill_Initialize();   // slot 72
    virtual void Enemy_ProcessDataSet_DifficultyLevel();   // slot 73
    virtual void Enemy_Initialize();   // slot 74
    virtual void Enemy_Reset();   // slot 75
    virtual void Enemy_InitializeAllDataSet(long);   // slot 76
    virtual void Enemy_Display(long);   // slot 77
    virtual void Enemy_DisplayHp();   // slot 78
    virtual void Enemy_InflictGunDamageOnMyTarget(MDF*, vector, vector);   // slot 79
    virtual void Enemy_ShouldAddSlowMotionOnAttackMiss(float);   // slot 80
    virtual void Enemy_InflictSlashDamageOnMyTarget();   // slot 81
    virtual void Enemy_InflictDamageOnMyTarget();   // slot 82
    virtual void Enemy_ActiveGridTag_Pos(vector, long, long);   // slot 83
    virtual void Enemy_SetTurret(long);   // slot 84
    virtual void Enemy_SetTurretBehaviourDist(float);   // slot 85
    virtual void Enemy_GetAnimDeathFromType(long);   // slot 86
    virtual void Enemy_GetAnimImpactFromType(long);   // slot 87
    virtual void Enemy_GetAnimImpactExitFromType(long);   // slot 88
    virtual void Enemy_GetAnimGrabSuccess();   // slot 89
    virtual void Enemy_GetAnimMixImpact();   // slot 90
    virtual void Enemy_GetAnimLift();   // slot 91
    virtual void Enemy_GetAnimLiftFall();   // slot 92
    virtual void Enemy_GetAnimLiftImpactGround();   // slot 93
    virtual void Enemy_GetAnimProjectOnGround();   // slot 94
    virtual void Enemy_IsAnimStanceJumping();   // slot 95
    virtual void Enemy_IsAnimStanceLyingDown();   // slot 96
    virtual void Enemy_GetAnim_UnderImpactEffect();   // slot 97
    virtual void Enemy_GetAnim_RecoverImpactEffect();   // slot 98
    virtual void Enemy_GetAnimLyingOnGroundDeathWaiting();   // slot 99
    virtual void Enemy_GetAnimEntryDefault();   // slot 100
    virtual void Enemy_GetAnimEntry(long);   // slot 101
    virtual void Enemy_HasOneAnimEntry();   // slot 102
    virtual void Enemy_GetAnimFall();   // slot 103
    virtual void Enemy_PlayAnimImpactShotOnGround();   // slot 104
    virtual void Enemy_GetAnimMixShoot();   // slot 105
    virtual void Enemy_GetAnimProtect();   // slot 106
    virtual void Enemy_GetAnimProtectBroken();   // slot 107
    virtual void Enemy_GetAnimBuffed();   // slot 108
    virtual void Enemy_PlayAnimExitCombat();   // slot 109
    virtual void Enemy_PlayAnimTransition();   // slot 110
    virtual void Enemy_PlayAnimExitCombatWalkBack();   // slot 111
    virtual void Enemy_PlayAnimAttack();   // slot 112
    virtual void Enemy_PlayAnimAttackShoot();   // slot 113
    virtual void Enemy_PlayAnimGunReload();   // slot 114
    virtual void Enemy_PlayAnimGunAim();   // slot 115
    virtual void Enemy_PlayAnimAttackSlash();   // slot 116
    virtual void Enemy_PlayAnimCounterAttack();   // slot 117
    virtual void Enemy_PlayAnimKick();   // slot 118
    virtual void Enemy_PlayAnimDazed();   // slot 119
    virtual void Enemy_PlayAnimFinishKillProject();   // slot 120
    virtual void Enemy_PlayAnimWaitStunned();   // slot 121
    virtual void Enemy_PlayAnimWaitFinishKill();   // slot 122
    virtual void Enemy_GetAnimWait();   // slot 123
    virtual void Enemy_PlayAnimWait();   // slot 124
    virtual void Enemy_PlayAnimWaitTransToNoGuard();   // slot 125
    virtual void Enemy_PlayAnimWaitFidget();   // slot 126
    virtual void Enemy_PlayAnimAggroWait();   // slot 127
    virtual void Enemy_PlayAnimDeath();   // slot 128
    virtual void Enemy_GetAnimDodge(long);   // slot 129
    virtual void Enemy_PlayAnimDodge();   // slot 130
    virtual void Enemy_PlayAnimFall();   // slot 131
    virtual void Enemy_GetAnimContextualFall(long);   // slot 132
    virtual void Enemy_PlayAnimRoarOnLowHp();   // slot 133
    virtual void Enemy_PlayAnimImpactChest_Katana();   // slot 134
    virtual void Enemy_PlayAnimImpactStabed();   // slot 135
    virtual void Enemy_PlayAnimImpactChest_Procedural();   // slot 136
    virtual void Enemy_PlayAnimImpactChest();   // slot 137
    virtual void Enemy_PlayAnimImpactHead();   // slot 138
    virtual void Enemy_PlayAnimImpactLegs();   // slot 139
    virtual void Enemy_PlayAnimImpact();   // slot 140
    virtual void Enemy_PlayAnimImpactExit();   // slot 141
    virtual void Enemy_PlayAnimGetAttackTicket();   // slot 142
    virtual void Enemy_PlayAnimJumpBackFast();   // slot 143
    virtual void Enemy_PlayAnimPreAttack();   // slot 144
    virtual void Enemy_PlayAnimPostAttack();   // slot 145
    virtual void Enemy_PlayAnimProtect();   // slot 146
    virtual void Enemy_PlayAnimProtectBroken();   // slot 147
    virtual void Enemy_PlayAnimShiftSide();   // slot 148
    virtual void Enemy_PlayAnimTaunt();   // slot 149
    virtual void Enemy_PlayAnimIdle();   // slot 150
    virtual void Enemy_PlayAnimIdleMock();   // slot 151
    virtual void Enemy_PlayAnimTalk();   // slot 152
    virtual void Enemy_PlayAnimDestroyTruck();   // slot 153
    virtual void Enemy_PlayAnimSitOnCase();   // slot 154
    virtual void Enemy_PlayAnimSitOnChair();   // slot 155
    virtual void Enemy_PlayAnimSitOnGround();   // slot 156
    virtual void Enemy_PlayAnimGuard();   // slot 157
    virtual void Enemy_PlayAnimGiveInstructions();   // slot 158
    virtual void Enemy_PlayAnimGuardWall(long);   // slot 159
    virtual void Enemy_PlayAnimRepair(long);   // slot 160
    virtual void Enemy_PlayAnimSharpenKatana();   // slot 161
    virtual void Enemy_PlayAnimHeavyDestroy();   // slot 162
    virtual void Enemy_PlayAnimHeavyThrone();   // slot 163
    virtual void Enemy_PlayAnimTraining(long);   // slot 164
    virtual void Enemy_PlayAnimWaitBeforeHelp();   // slot 165
    virtual void Enemy_PlayAnimHelp();   // slot 166
    virtual void Enemy_PlayAnimNIHvsENH();   // slot 167
    virtual void Enemy_PlayAnimENHvsNIH();   // slot 168
    virtual void Enemy_PlayAnimTryToBreakDoor();   // slot 169
    virtual void Enemy_PlayAnimEntry();   // slot 170
    virtual void Enemy_PlayAnimTurnStepL();   // slot 171
    virtual void Enemy_PlayAnimTurnStepR();   // slot 172
    virtual void Enemy_PlayAnimTurn180();   // slot 173
    virtual void Enemy_PlayAnimTurn90R();   // slot 174
    virtual void Enemy_PlayAnimTurn90L();   // slot 175
    virtual void Enemy_PlayAnimFightingBark();   // slot 176
    virtual void Enemy_PlayAnimLiftDeathFall();   // slot 177
    virtual void Enemy_GetAnimMove();   // slot 178
    virtual void Enemy_GetAnimMoveSpeed();   // slot 179
    virtual void Enemy_PlayAnimMove();   // slot 180
    virtual void Enemy_PlayAnimWait_MoveRight();   // slot 181
    virtual void Enemy_PlayAnimWait_MoveLeft();   // slot 182
    virtual void Enemy_PlayAnimMoveBackFast();   // slot 183
    virtual void Enemy_PlayAnimMoveBackFastOut();   // slot 184
    virtual void Enemy_PlayAnimMoveBack_Parrying();   // slot 185
    virtual void Enemy_PlayAnimStrongRun();   // slot 186
    virtual void Enemy_PlayAnimShooTAndRun();   // slot 187
    virtual void Enemy_PlayAnimCoverKneel();   // slot 188
    virtual void Enemy_PlayAnimCoverKneelShoot();   // slot 189
    virtual void Enemy_GetParryComponentFromAnim();   // slot 190
    virtual void Enemy_OrderMove(long);   // slot 191
    virtual void Enemy_UpdateFallDynamic(long, long, long, long, long, long);   // slot 192
    virtual void Enemy_IsAlwaysLookingAtTarget();   // slot 193
    virtual void Enemy_IsSmoothing_LookAt();   // slot 194
    virtual void Enemy_IsSmoothing_HeadLookAt();   // slot 195
    virtual void Enemy_IsSmoothing_TorsoLookAt();   // slot 196
    virtual void Enemy_CanUpdateHeadLookAt();   // slot 197
    virtual void Enemy_ComputeTorsoLookAtLimit(float);   // slot 198
    virtual void Enemy_UpdateHeadLookAt();   // slot 199
    virtual void Enemy_SetGunLookAt(long);   // slot 200
    virtual void Enemy_UpdateGunLookAt();   // slot 201
    virtual void Enemy_MoveToPosition(vector);   // slot 202
    virtual void Enemy_ChangeStateSettings(long, long);   // slot 203
    virtual void Enemy_OnExitState_Impact();   // slot 204
    virtual void Enemy_OnExitState_Attack();   // slot 205
    virtual void Enemy_GotoState_Attack();   // slot 206
    virtual void Enemy_GotoState_Buff();   // slot 207
    virtual void Enemy_GotoState_RestoreArmour();   // slot 208
    virtual void Enemy_GotoState_Buffed();   // slot 209
    virtual void Enemy_GotoState_ComboProject();   // slot 210
    virtual void Enemy_GotoState_FinishKillSynchro();   // slot 211
    virtual void Enemy_GotoState_Grab();   // slot 212
    virtual void Enemy_GotoState_Death();   // slot 213
    virtual void Enemy_GotoState_DeathLift();   // slot 214
    virtual void Enemy_GotoState_DeathFall();   // slot 215
    virtual void Enemy_GotoState_Dodge();   // slot 216
    virtual void Enemy_GotoState_DodgeDash();   // slot 217
    virtual void Enemy_GotoState_DodgeEnemy();   // slot 218
    virtual void Enemy_GotoState_DodgeSlash();   // slot 219
    virtual void Enemy_GotoState_DodgeBullet();   // slot 220
    virtual void Enemy_GotoState_Enter();   // slot 221
    virtual void Enemy_GotoState_GetUp();   // slot 222
    virtual void Enemy_GotoState_Falling();   // slot 223
    virtual void Enemy_GotoState_Idle();   // slot 224
    virtual void Enemy_GotoState_Impact();   // slot 225
    virtual void Enemy_GotoState_ImpactLift();   // slot 226
    virtual void Enemy_GotoState_ImpactShockWave();   // slot 227
    virtual void Enemy_GotoState_ImpactEarthquake();   // slot 228
    virtual void Enemy_GotoState_Inactive();   // slot 229
    virtual void Enemy_GotoState_InitDrones();   // slot 230
    virtual void Enemy_GotoState_LastStanding();   // slot 231
    virtual void Enemy_GotoState_Lift();   // slot 232
    virtual void Enemy_GotoState_LyingOnGround();   // slot 233
    virtual void Enemy_GotoState_Move();   // slot 234
    virtual void Enemy_GotoState_MoveBackFast();   // slot 235
    virtual void Enemy_GotoState_ProjectOnGround();   // slot 236
    virtual void Enemy_GotoState_Bumped();   // slot 237
    virtual void Enemy_GotoState_ImpactShotOnGround();   // slot 238
    virtual void Enemy_GotoState_Protect();   // slot 239
    virtual void Enemy_GotoState_ProtectBroken();   // slot 240
    virtual void Enemy_GotoState_Wait();   // slot 241
    virtual void Enemy_GotoState_Defense();   // slot 242
    virtual void Enemy_GotoState_Vanish();   // slot 243
    virtual void Enemy_GotoState_ShootAndRun();   // slot 244
    virtual void Enemy_GotoState_Cover();   // slot 245
    virtual void Enemy_GetClosestShootPointFromPlayer();   // slot 246
    virtual void Enemy_GetClosestCoverPosition();   // slot 247
    virtual void Enemy_CanGoStraigth(float);   // slot 248
    virtual void Enemy_CanGoStraigthToPlayer();   // slot 249
    virtual void Enemy_StartAction_Move();   // slot 250
    virtual void Enemy_GoalUpdate();   // slot 251
    virtual void Enemy_SetTargetInfo();   // slot 252
    virtual void Enemy_SetToMoveInfo();   // slot 253
    virtual void Enemy_SetMainInfo();   // slot 254
    virtual void Enemy_SetRotationToTarget();   // slot 255
    virtual void Enemy_SetRotationForProtect();   // slot 256
    virtual void Enemy_SetRotationForAttack();   // slot 257
    virtual void Enemy_SetRotationForStrongGuardBreaker();   // slot 258
    virtual void Enemy_SetRotationForImpact();   // slot 259
    virtual void Enemy_SetRotationForImpactFront();   // slot 260
    virtual void Enemy_SetRotationForImpactBack();   // slot 261
    virtual void Enemy_SetRotationForImpactLeft();   // slot 262
    virtual void Enemy_SetRotationForImpactRight();   // slot 263
    virtual void Enemy_SetNavigationState();   // slot 264
    virtual void Enemy_SetMoveSight(vector);   // slot 265
    virtual void Enemy_InformEnemyManagerToStartFighting(long);   // slot 266
    virtual void Enemy_InformEnemyManagerToCloseArena();   // slot 267
    virtual void Enemy_InformFightingInProgress();   // slot 268
    virtual void Enemy_ShouldMoveInWait();   // slot 269
    virtual void Enemy_ShouldMoveInAttack();   // slot 270
    virtual void Enemy_ShouldRun(float);   // slot 271
    virtual void Enemy_ShouldTakeCover();   // slot 272
    virtual void Enemy_GetDodgeSlashType(long, long);   // slot 273
    virtual void Enemy_ChooseDodgeDir(long, long, long);   // slot 274
    virtual void Enemy_IsStateAllowProject();   // slot 275
    virtual void Enemy_IsStateAllowParry();   // slot 276
    virtual void Enemy_IsStateAllowReflexParry();   // slot 277
    virtual void Enemy_IsStateAllowDodge();   // slot 278
    virtual void Enemy_IsDodgeAvailable();   // slot 279
    virtual void Enemy_IsParryAvailable();   // slot 280
    virtual void Enemy_CanParryHiddenMove();   // slot 281
    virtual void Enemy_CanDodge();   // slot 282
    virtual void Enemy_CanParryBullet();   // slot 283
    virtual void Enemy_CanParrySlash();   // slot 284
    virtual void Enemy_CanDodgeBullet();   // slot 285
    virtual void Enemy_ShouldDodgeBulletOnTakeDamage();   // slot 286
    virtual void Enemy_ShouldDodgeCrosshair();   // slot 287
    virtual void Enemy_ShouldDodgeBullet();   // slot 288
    virtual void Enemy_ProcessDodgeOnSlashNotified();   // slot 289
    virtual void Enemy_ProcessProtectOnSlashNotified();   // slot 290
    virtual void Enemy_ShouldPlayGetAttackTicketAnim();   // slot 291
    virtual void Enemy_ShouldPlayRoarAnim();   // slot 292
    virtual void Enemy_ShouldShift();   // slot 293
    virtual void Enemy_ShouldTaunt();   // slot 294
    virtual void Enemy_ShouldReload();   // slot 295
    virtual void Enemy_Reload();   // slot 296
    virtual void Enemy_ShouldGoInDefenseAfterProtect();   // slot 297
    virtual void Enemy_Dodge();   // slot 298
    virtual void Enemy_DetectTargetToTurn();   // slot 299
    virtual void Enemy_WeaponDrawOut();   // slot 300
    virtual void Enemy_WeaponDrawIn();   // slot 301
    virtual void Enemy_ProcessAnimSignal();   // slot 302
    virtual void Enemy_AnimMixType_IsAvailable(long);   // slot 303
    virtual void Enemy_UpdateBurstState();   // slot 304
    virtual void Enemy_ProcessPlayerBehaviour();   // slot 305
    virtual void Enemy_IsTutoSpoilerAllowed();   // slot 306
    virtual void Enemy_ProcessTick();   // slot 307
    virtual void Actor_NotifyFightEvent(S_FightEvent);   // slot 308
    virtual void Enemy_NotifyFightEventUsingOSAction(object, long);   // slot 309
    virtual void Enemy_NotifyOffscreenRelockSuccess();   // slot 310
    virtual void Enemy_NotifyPlayerPowerAction(long);   // slot 311
    virtual void Enemy_NotifyNearCliff();   // slot 312
    virtual void Enemy_IsOutOfShootPointRange(vector);   // slot 313
    virtual void Enemy_PlayVideo(SCR_tt_Trigger_);   // slot 314
    virtual void Enemy_IsVideoStartFadeFinished();   // slot 315
    virtual void Enemy_DeathVanishBegin();   // slot 316
    virtual void Enemy_DeathVanishUpdate();   // slot 317
    virtual void Enemy_DeathVanishEnd();   // slot 318
    virtual void Enemy_HasShield();   // slot 319
    virtual void Enemy_UseShield();   // slot 320
    virtual void Enemy_CanProtect();   // slot 321
    virtual void Enemy_IsAttacking();   // slot 322
    virtual void Enemy_IsSlashing();   // slot 323
    virtual void Enemy_IsInShiftMove();   // slot 324
    virtual void Enemy_IsTaunting();   // slot 325
    virtual void Enemy_IsBuffed();   // slot 326
    virtual void Enemy_CanPlayBuff();   // slot 327
    virtual void Enemy_IsIdle();   // slot 328
    virtual void Enemy_IsInCyclingCollision();   // slot 329
    virtual void Enemy_IsMyTargetCantTouchMe();   // slot 330
    virtual void Enemy_IsFlyableDash();   // slot 331
    virtual void Enemy_IsInCriticalState();   // slot 332
    virtual void Enemy_IsInFKFromLift();   // slot 333
    virtual void Enemy_IsInFKRangeForCurrentStance();   // slot 334
    virtual void Enemy_IsFinishKillable();   // slot 335
    virtual void Enemy_GetOpeningGaugeValue();   // slot 336
    virtual void Enemy_GetWaitDurationAfterImpact();   // slot 337
    virtual void Enemy_InitDefenseWaitDurationStart();   // slot 338
    virtual void Enemy_SetBuffed(long, float);   // slot 339
    virtual float Enemy_GetAttackGauge();   // slot 340
    virtual void Enemy_SetAttackGauge(float);   // slot 341
    virtual long Enemy_IsValidForReflexAttack();   // slot 342
    virtual long Enemy_IsValidForAttack();   // slot 343
    virtual long Enemy_IsEnemyInFrontOfMePreventMeToShoot();   // slot 344
    virtual vector Enemy_ChooseAttackPosition();   // slot 345
    virtual void Enemy_ChooseStrongGuardBreaker();   // slot 346
    virtual void Enemy_ChooseAttack();   // slot 347
    virtual void Enemy_ActionCombo_UpdateBuildUp();   // slot 348
    virtual long Enemy_ActionCombo_UpdateStrike();   // slot 349
    virtual long Enemy_ActionCombo_IsCurrentAttackDodgeable();   // slot 350
    virtual long Enemy_ShouldPlayPreAttackAnim();   // slot 351
    virtual long Enemy_ShouldMoveBackFastAfterAttack();   // slot 352
    virtual void Enemy_SetReflexAttack(long);   // slot 353
    virtual void Enemy_ShouldAttackAgain();   // slot 354
    virtual void Enemy_ShouldRotateWhenAttackAgain();   // slot 355
    virtual void Enemy_ShouldAttackAfterProtect();   // slot 356
    virtual void Enemy_ShouldAttackAfterDodgeBullet();   // slot 357
    virtual void Enemy_ShouldAttackAfterDodgeSlash();   // slot 358
    virtual void Enemy_CanCounterAttack();   // slot 359
    virtual void Enemy_OrderAttack();   // slot 360
    virtual void Enemy_OrderReflexAttack();   // slot 361
    virtual void Enemy_CancelAttack();   // slot 362
    virtual void Enemy_OrderDelayAttack();   // slot 363
    virtual void Enemy_NeedToAttackNow();   // slot 364
    virtual void Enemy_CanStartAttack(float);   // slot 365
    virtual void Enemy_CanStartAttackSection(long);   // slot 366
    virtual void Enemy_ShouldShootWhileMoving();   // slot 367
    virtual void Enemy_ShouldStartBurst();   // slot 368
    virtual void Enemy_StartBurst();   // slot 369
    virtual void Enemy_UpdateBurst();   // slot 370
    virtual void Enemy_CanLaunchGrenade();   // slot 371
    virtual void Enemy_ShouldLaunchGrenade();   // slot 372
    virtual void Enemy_WeaponGrenadeShoot();   // slot 373
    virtual void Enemy_WeaponGunShoot();   // slot 374
    virtual void Enemy_UpdateShootSequence();   // slot 375
    virtual void Enemy_UpdateShootWhileMoving();   // slot 376
    virtual void Enemy_InitRafale();   // slot 377
    virtual void Enemy_IsRafaleDone();   // slot 378
    virtual void Enemy_EndRafale();   // slot 379
    virtual void Enemy_UpdateRafale();   // slot 380
    virtual void Enemy_GetCurrentAttackBark();   // slot 381
    virtual void Enemy_StartSlash();   // slot 382
    virtual void Enemy_EndSlash();   // slot 383
    virtual void Enemy_ChooseSlash();   // slot 384
    virtual void Enemy_ShouldMakePauseBeforeSlash();   // slot 385
    virtual void Enemy_InitPauseBeforeSlash();   // slot 386
    virtual void Enemy_ShouldContinuePauseBeforeSlash();   // slot 387
    virtual void Enemy_ShouldWaitForSpammingReason();   // slot 388
    virtual long Enemy_ShouldMoveBackBeforeNextSlash();   // slot 389
    virtual void Enemy_ShouldWaitBeforeNextSlash();   // slot 390
    virtual void Enemy_ShouldTauntBeforeNextSlash();   // slot 391
    virtual void Enemy_ShouldContinueToMove();   // slot 392
    virtual void Enemy_UpdateMoveDuringSlash(float);   // slot 393
    virtual void Enemy_UpdateMoveDuringBuildUp();   // slot 394
    virtual void Enemy_UpdateMoveDuringAttack();   // slot 395
    virtual void Enemy_UpdateMoveDuringStrongGuardBreaker();   // slot 396
    virtual void Enemy_ProcessComboChange();   // slot 397
    virtual void Enemy_ProcessCombo_StartElement(long);   // slot 398
    virtual void Enemy_ProcessCombo_EndElement();   // slot 399
    virtual void Enemy_ProcessCombo_StartSection(long);   // slot 400
    virtual void Enemy_CanIgnoreSuperBlock();   // slot 401
    virtual void Enemy_IsLastImpactCloseShootGun();   // slot 402
    virtual void Enemy_IsLastDamageInForceImpactReactionWhileTurning();   // slot 403
    virtual void Enemy_IsLastDamageInForceImpactReaction();   // slot 404
    virtual void Enemy_ShouldImpactMixAnimOnly();   // slot 405
    virtual void Enemy_ShouldBeLifted();   // slot 406
    virtual void Enemy_NotifyDodge(long);   // slot 407
    virtual void Enemy_NotifyInVolumeHole(object);   // slot 408
    virtual void Enemy_Kill(long);   // slot 409
    virtual void Enemy_IsParryMeleeSucceed();   // slot 410
    virtual void Enemy_IsReflexParryMeleeSucceed(long, float, float, float, long);   // slot 411
    virtual void Enemy_IsParryGunSucceed();   // slot 412
    virtual void Enemy_IsParryDirInTheGoodDirectionOfImpact(long, long);   // slot 413
    virtual void Enemy_ProcessArmourProtectFailed(long);   // slot 414
    virtual void Enemy_ProcessArmourProtectSucceeded();   // slot 415
    virtual void Enemy_CanArmourPartBeDestroyed(long);   // slot 416
    virtual void Enemy_ShouldCounterAfterProtect();   // slot 417
    virtual void Enemy_ProcessProtectOnTakeDamage(long);   // slot 418
    virtual void Enemy_GetImpactEffectDuration();   // slot 419
    virtual void Enemy_CanBeProjectedToStanceLying();   // slot 420
    virtual void Enemy_CanBeProjectedToStanceKneeling();   // slot 421
    virtual void Enemy_CanBeProjectedToStanceStanding();   // slot 422
    virtual void Enemy_ProcessImpactEffect(long);   // slot 423
    virtual void Enemy_ProcessImpactReaction();   // slot 424
    virtual void Enemy_ProcessHiddenMoveReaction();   // slot 425
    virtual void Enemy_GetImpactMixFactor();   // slot 426
    virtual void Enemy_ProcessImpactMix();   // slot 427
    virtual void Enemy_IgnoreTakeDamage();   // slot 428
    virtual void Enemy_ProcessImpactLocation();   // slot 429
    virtual void Enemy_ProcessFriendlyFireReaction();   // slot 430
    virtual void Enemy_ProcessChainCount();   // slot 431
    virtual void Enemy_ProcessDamageComboResult();   // slot 432
    virtual void Enemy_Sfx_Reset();   // slot 433
    virtual void Enemy_Sfx_GetImpactGameMat();   // slot 434
    virtual void Enemy_Sfx_GetImpactSfxScale();   // slot 435
    virtual void Enemy_Sfx_Hit(long&);   // slot 436
    virtual void Enemy_Sfx_AttackBuildUp(long);   // slot 437
    virtual void Enemy_Sfx_AttackJump(long);   // slot 438
    virtual void Enemy_Sfx_StrongGuardBreakerBuildUp(long);   // slot 439
    virtual void Enemy_Sfx_Landing(float);   // slot 440
    virtual void Enemy_Sfx_FootStep(long);   // slot 441
    virtual void Enemy_Sfx_InitializeWeaponTrail(object, object, vector, vector);   // slot 442
    virtual void Enemy_Sfx_AttackHitGround(float);   // slot 443
    virtual void Enemy_Sfx_AttackSlideGround(long, float);   // slot 444
    virtual void Enemy_GetDeflectPosition();   // slot 445
    virtual void Enemy_Sfx_Deflect();   // slot 446
    virtual void Enemy_Sfx_SetBuffState(long, float);   // slot 447
    virtual void Enemy_Sfx_Buffed();   // slot 448
    virtual void Enemy_Sfx_BuffedStop();   // slot 449
    virtual void Enemy_UpdateAnimWait();   // slot 450
    // non-virtual
    float Enemy_GetLimitedAngle(float);
    float Enemy_GetCloseCombatPercent();
    long Enemy_GetReflexAttackType();
    void Enemy_SetRushToHelp(long);
    void Enemy_SetStrongGBAuthorise(long);
    void Enemy_SetWaveAndGroup(object, long);
    void Enemy_GetWaveAndGroup(object&, long&);
    float Enemy_GetChancesToLaunchSGB();
    void Enemy_SetChancesToLaunchSGB(float);
    long Enemy_GetMovedBack();
    long Enemy_IsHeavy();
    long Enemy_IsInAir();
    static void Enemy_Accessor_StaticInit();
    static long Enemy_Accessor_Init(SCR*);
    long Enemy_ComputeDodgeLocation();
    void Enemy_ComputeMissedShootLocation();
    void Enemy_ComputeAnticipatedShootLocation(float);
    void Enemy_ComputePassedShootLocation(float, float);
    void Enemy_ComputeRafaleLocation(float, float);
    float Enemy_ComputePlayerSpeedTowardMe();
    void Enemy_TeleportToTarget(long, float);
    void Enemy_CheckMyAttackParriedCount();
    void Enemy_InitAttack();
    void Enemy_ResetAttack();
    long Enemy_ShouldTemporizeAttack();
    long Enemy_ShouldResetAttackAfterSlash();
    long Enemy_IsInDangerMode();
    long Enemy_IsAttackDistanceOK();
    long Enemy_IsWaitDistanceOK();
    long Enemy_IsInCloseCombatRange();
    long Enemy_IsInCloseCombatPercent();
    long Enemy_ShouldStartCloseCombat();
    long Enemy_ShouldInitAttack();
    long Enemy_IsPlayerDetected();
    long Enemy_IsMyTargetSeeMeFront();
    long Enemy_IsAnimFinished();
    long Enemy_ShouldSlash();
    vector Enemy_GetMyTargetMove();
    long Enemy_IsAnEnemyInFrontOfMe(float a, float b);
    void Enemy_Sfx_AttackSlash_SetActivity(long a, float b);
};

float RS2_Enemy_libs::Enemy_GetLimitedAngle(float a) {
    SCR2CPP_Context ctx(m_scr);
    if (a < -3.14159274f) {
        a += 6.28318548f;
    } else if (a > 3.14159274f) {
        a -= 6.28318548f;
    }
    return a;
}

void RS2_Enemy_libs::Enemy_InitDefenseWaitDurationStart() {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, m_vars, 0x430) = MTH_FloatRand_C(FLD(float, m_vars, 0x1e30), FLD(float, m_vars, 0x1e34));
}

float RS2_Enemy_libs::Enemy_GetCloseCombatPercent() {
    SCR2CPP_Context ctx(m_scr);
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    long n = mgr->EnemyManager_GetNbOfTicketsLimit(1);
    switch (n) {
    case 1:
        return FLD(float, m_vars, 0x1e38);
    case 2:
        return FLD(float, m_vars, 0x1e3c);
    default:
        return FLD(float, m_vars, 0x1e40);
    }
}

long RS2_Enemy_libs::Enemy_GetReflexAttackType() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_vars, 0x8e0);
}

void RS2_Enemy_libs::Enemy_SetRushToHelp(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_vars, 0x898) = v;
    FLD(long, m_initVars, 0x2e1c) = 0;
    Enemy_SetReflexAttack(5);
    Enemy_ChooseAttack();
}

void RS2_Enemy_libs::Enemy_SetStrongGBAuthorise(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_vars, 0x970) = v;
}

void RS2_Enemy_libs::Enemy_SetWaveAndGroup(object o, long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(void*, m_vars, 0x1714) = o.m_handle;
    FLD(long, m_vars, 0x1718) = v;
}

void RS2_Enemy_libs::Enemy_GetWaveAndGroup(object& o, long& v) {
    SCR2CPP_Context ctx(m_scr);
    o.m_handle = FLD(void*, m_vars, 0x1714);
    v = FLD(long, m_vars, 0x1718);
}

float RS2_Enemy_libs::Enemy_GetChancesToLaunchSGB() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, m_vars, 0x97c);
}

void RS2_Enemy_libs::Enemy_SetChancesToLaunchSGB(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, m_vars, 0x97c) = f;
}

void RS2_Enemy_libs::Enemy_SetBuffed(long v, float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, m_vars, 0x568) = TIME_Get_C();
    FLD(long, m_vars, 0x570) = v;
    FLD(float, m_vars, 0x56c) = f;
    FLD(long, m_vars, 0x574) = -1;
}

float RS2_Enemy_libs::Enemy_GetAttackGauge() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, m_vars, 0x2b70);
}

void RS2_Enemy_libs::Enemy_SetAttackGauge(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, m_vars, 0x2b70) = f;
}

long RS2_Enemy_libs::Enemy_GetMovedBack() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if (FLD(long, m_initVars, 0xa274) != 0 || !Enemy_ShouldMoveBackBeforeNextSlash()) {
        r = 1;
    }
    return r;
}

long RS2_Enemy_libs::Enemy_IsHeavy() {
    SCR2CPP_Context ctx(m_scr);
    long v = FLD(long, m_vars, 0x1c);
    switch (v) {
    case 0x6:
    case 0xc:
    case 0x12:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x42:
    case 0x43:
    case 0x44:
        return 1;
    default:
        return 0;
    }
}

long RS2_Enemy_libs::Enemy_IsInAir() {
    SCR2CPP_Context ctx(m_scr);
    float thr = 0.3f;
    SKL* s = (SKL*)OBJ_MDFGet_C(m_obj, 6, 0);
    MTH_tt_Vector3 p1;
    OBJ_PosGet_C(SKL_ObjGetByChannel_C(s, 5), &p1);
    long c1 = (p1.z - FLD(float, m_vars, 0x1e58)) > thr;
    if (!c1) {
        return 0;
    }
    MTH_tt_Vector3 p2;
    OBJ_PosGet_C(SKL_ObjGetByChannel_C(s, 0xb), &p2);
    long c2 = (p2.z - FLD(float, m_vars, 0x1e58)) > thr;
    return c2;
}

// NONMATCHING: 79.7% bss base address materialized late; register allocation differs
void RS2_Enemy_libs::Enemy_Accessor_StaticInit() {
    lbl_1_bss_1C0[6] = LOA_pt_KeySearchRealAddress(0xb303a07, 0);
    lbl_1_bss_1C0[5] = LOA_pt_KeySearchRealAddress(0x7300900, 0);
    lbl_1_bss_1C0[4] = LOA_pt_KeySearchRealAddress(0x7300902, 0);
    lbl_1_bss_1C0[3] = LOA_pt_KeySearchRealAddress(0xb303712, 0);
    lbl_1_bss_1C0[2] = LOA_pt_KeySearchRealAddress(0xb303714, 0);
    lbl_1_bss_1C0[1] = LOA_pt_KeySearchRealAddress(0x830030c, 0);
    lbl_1_bss_1C0[0] = LOA_pt_KeySearchRealAddress(0xb304ece, 0);
}

long RS2_Enemy_libs::Enemy_Accessor_Init(SCR* scr) {
    return 0;
}

// NONMATCHING: 98.4% switch/jump table layout differs slightly
long RS2_Enemy_libs::Enemy_IsValidForReflexAttack() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_vars, 0x0) == 0) {
        return 0;
    }
    if (FLD(float, m_vars, 0x8) <= 0.0f && FLD(long, m_vars, 0x17c4) != 0) {
        return 0;
    }
    if (!Enemy_IsPlayerDetected()) {
        return 0;
    }
    switch (FLD(long, m_vars, 0x20)) {
    case 0x0:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0xa:
    case 0xc:
    case 0xd:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x17:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1d:
    case 0x1f:
    case 0x21:
    case 0x24:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x2b:
    case 0x2d:
    case 0x2e:
    case 0x2f:
        return 0;
    case 0x1:
    case 0x8:
    case 0x9:
    case 0xb:
    case 0xf:
    case 0x10:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x18:
    case 0x1c:
    case 0x1e:
    case 0x22:
    case 0x25:
    case 0x29:
    case 0x2a:
    case 0x2c:
        break;
    case 0xe:
        return FLD(long, m_vars, 0x8d8) == 3;
    case 0x20:
    case 0x23:
        return FLD(long, m_vars, 0x8d8) == 2;
    default:
        break;
    }
}

// NONMATCHING: 95.1% temp object placement and branch layout differ
long RS2_Enemy_libs::Enemy_IsValidForAttack() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_vars, 0x0) == 0) {
        return 0;
    }
    if (FLD(long, m_initVars, 0x2e7c) > 0) {
        return 0;
    }
    if (FLD(float, m_vars, 0x8) <= 0.0f && FLD(long, m_vars, 0x17c4) != 0) {
        return 0;
    }
    if (!Enemy_IsPlayerDetected()) {
        return 0;
    }
    if (!Enemy_IsMyTargetSeeMeFront()) {
        object me;
        me.m_handle = SCR_ObjMe_C();
        RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
        if (!mgr->EnemyManager_CanStartAttackBack(me)) {
            return 0;
        }
    }
    switch (FLD(long, m_vars, 0x20)) {
    case 0x0:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0xa:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x17:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1d:
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x21:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x2b:
    case 0x2d:
    case 0x2e:
    case 0x2f:
        return 0;
    case 0x1:
    case 0x9:
    case 0xb:
    case 0x10:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x18:
    case 0x1c:
    case 0x22:
    case 0x29:
    case 0x2a:
    case 0x2c:
    default:
        return 1;
    }
}

// NONMATCHING: 97.5% stack frame layout of locals differs
long RS2_Enemy_libs::Enemy_ComputeDodgeLocation() {
    SCR2CPP_Context ctx(m_scr);
    void* mainAct = SCR_MainActorGet_C(0);
    float ang = FLD(float, m_vars, 0x478);
    if (mainAct != 0) {
        void* mdf = OBJ_MDFGet_C((OBJ*)mainAct, 0, 0);
        if (mdf != 0) {
            RS2_PlayerController_libs* pc = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mdf))->PawnPlr_GetController();
            if (pc != 0) {
                object o;
                o.m_handle = m_obj;
                ang = DegToRad(m_scr, o, ang);
                vector sight;
                OBJ_SightGet_C(m_obj, &sight);
                vector aim = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc))->PC_GetAimedDirection();
                vector cross;
                MTH_VecCrossProduct_C(&aim, &sight, &cross);
                if (cross.z <= 0.0f) {
                    ang = -ang;
                }
                vector pa;
                OBJ_PosGet_C((OBJ*)mainAct, &pa);
                vector pb;
                OBJ_PosGet_C(m_obj, &pb);
                vector dir = pb - pa;
                vector up(0.0f, 0.0f, 1.0f);
                vector rot;
                MTH_VecRotate_C(&dir, ang, &up, &rot);
                SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
                vector diff = rot - dir;
                vector pc3;
                OBJ_PosGet_C(m_obj, &pc3);
                if (RAY_CastWorld_C(&pc3, &diff, 0)) {
                    ang = -ang;
                    vector up2(0.0f, 0.0f, 1.0f);
                    MTH_VecRotate_C(&dir, ang, &up2, &rot);
                    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
                    vector diff2 = rot - dir;
                    vector pc4;
                    OBJ_PosGet_C(m_obj, &pc4);
                    if (RAY_CastWorld_C(&pc4, &diff2, 0)) {
                        return 0;
                    }
                }
                vector n18 = rot - dir;
                vector nn;
                MTH_VecNormalize_C(&n18, &nn);
                vector s30(nn.x * 0.6f, nn.y * 0.6f, nn.z * 0.6f);
                vector pm;
                OBJ_PosGet_C((OBJ*)mainAct, &pm);
                vector q = pm + rot;
                vector r = q - s30;
                FLD(vector, m_vars, 0x5e4) = r;
                FLD(float, m_vars, 0x5f0) = FLD(float, m_vars, 0x5e0);
                vector pm2;
                OBJ_PosGet_C(m_obj, &pm2);
                FLD(float, m_vars, 0x5e0) = MTH_VecDistance_C((MTH_tt_Vector3*)((char*)m_vars + 0x5e4), &pm2);
                return 1;
            }
        }
    }
    return 0;
}

// NONMATCHING: 95.5% branch and register allocation differ
void RS2_Enemy_libs::Enemy_ComputeMissedShootLocation() {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C((OBJ*)SCR_MainActorGet_C(0), 0, 0);
    if (mdf != 0) {
        RS2_Pawn_Player_libs* pawn = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mdf);
        RS2_PlayerController_libs* pc = pawn->PawnPlr_GetController();
        if (pc != 0) {
            RS2_PlayerController_libs* pc2 = (RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc);
            void* cam = pc2->PC_GetCamera();
            if (cam != 0) {
                OBJ* owner = MDF_OwnerGet_C(cam);
                if (owner != 0) {
                    vector p;
                    OBJ_PosGet_C(owner, (MTH_tt_Vector3*)&p);
                    vector t(0.0f, 0.0f, 0.15f);
                    vector s = p + t;
                    FLD(vector, m_vars, 0x948) = s;
                }
            }
        }
    }
}

// NONMATCHING: 41.6% accumulator loop structure and register allocation differ
void RS2_Enemy_libs::Enemy_ComputeAnticipatedShootLocation(float param) {
    SCR2CPP_Context ctx(m_scr);
    vector acc(0.0f, 0.0f, 0.0f);
    long found = 0;
    float wsum = 0.0f;
    char* iv = (char*)m_initVars;
    long i = FLD(long, iv, 0xAFF0) - 1;
    if (i < 0) {
        i = 0x77;
    }
    while (wsum < param) {
        long total2 = FLD(long, iv, 0xAFF4);
        if (found > total2) {
            break;
        }
        long j = i - 1;
        if (j < 0) {
            j = total2 - 1;
        }
        float w = FLD(float, iv, i * 0x1c + 0xA2E8);
        if (w > 0.0f) {
            wsum += w;
            vector d = *(vector*)(iv + i * 0x1c + 0xA2D0) - *(vector*)(iv + j * 0x1c + 0xA2D0);
            vector t = d / w;
            acc += t;
            found++;
        }
        i = i - 1;
        if (i < 0) {
            i = 0x77;
        }
    }
    if (wsum > 0.0f) {
        vector t8 = acc / (float)found;
        vector t14 = t8 * wsum;
        vector t20 = *(vector*)(iv + i * 0x1c + 0xA2D0) + t14;
        FLD(vector, m_vars, 0x948) = t20;
    } else {
        FLD(vector, m_vars, 0x948) = *(vector*)(iv + i * 0x1c + 0xA2D0);
    }
    void* mdf = OBJ_MDFGet_C((OBJ*)SCR_MainActorGet_C(0), 0, 0);
    if (mdf != 0) {
        RS2_Pawn_Player_libs* pawn = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mdf);
        RS2_PlayerController_libs* pc = pawn->PawnPlr_GetController();
        if (pc != 0) {
            RS2_PlayerController_libs* pc2 = (RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc);
            void* cam = pc2->PC_GetCamera();
            if (cam != 0) {
                OBJ* owner = MDF_OwnerGet_C(cam);
                if (owner != 0) {
                    vector p;
                    OBJ_PosGet_C(owner, (MTH_tt_Vector3*)&p);
                    FLD(float, m_vars, 0x950) = p.z;
                }
            }
        }
    }
}

// NONMATCHING: 83.4% loop structure and register allocation differ
void RS2_Enemy_libs::Enemy_ComputePassedShootLocation(float p1, float p2) {
    SCR2CPP_Context ctx(m_scr);
    vector v44(0.0f, 0.0f, 0.0f);
    long found = 0;
    float wsum = 0.0f;
    char* iv = (char*)m_initVars;
    long i = FLD(long, iv, 0xAFF0) - 1;
    if (i < 0) {
        i = 0x77;
    }
    while (wsum < p1) {
        long total2 = FLD(long, iv, 0xAFF4);
        if (found > total2) {
            break;
        }
        float w = FLD(float, iv, i * 0x1c + 0xA2E8);
        if (w > 0.0f) {
            wsum += w;
            found++;
        }
        i = i - 1;
        if (i < 0) {
            i = 0x77;
        }
    }
    FLD(vector, m_vars, 0x948) = *(vector*)(iv + i * 0x1c + 0xA2D0);
    void* mdf = OBJ_MDFGet_C((OBJ*)SCR_MainActorGet_C(0), 0, 0);
    if (mdf != 0) {
        RS2_Pawn_Player_libs* pawn = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mdf);
        RS2_PlayerController_libs* pc = pawn->PawnPlr_GetController();
        if (pc != 0) {
            RS2_PlayerController_libs* pc2 = (RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc);
            void* cam = pc2->PC_GetCamera();
            if (cam != 0) {
                OBJ* owner = MDF_OwnerGet_C(cam);
                if (owner != 0) {
                    vector p;
                    OBJ_PosGet_C(owner, (MTH_tt_Vector3*)&p);
                    FLD(float, m_vars, 0x950) = p.z;
                }
            }
        }
    }
    if (!MTH_FloatNullEpsilon_C(p2)) {
        float r1 = MTH_FloatRand_C(-0.2f, -0.4f);
        float r2 = MTH_FloatRand_C(-p2, p2);
        float r3 = MTH_FloatRand_C(-p2, p2);
        vector rv(r3, r2, r1);
        v44 = rv;
    }
    if (MTH_VecNullEpsilon_C(&v44)) {
        float r1 = MTH_FloatRand_C(-0.2f, -0.4f);
        float r2 = MTH_FloatRand_C(-0.8f, 0.8f);
        float r3 = MTH_FloatRand_C(-0.8f, 0.8f);
        vector rv(r3, r2, r1);
        FLD(vector, m_vars, 0x954) = rv;
    } else {
        vector n8;
        MTH_VecNormalize_C(&v44, &n8);
        vector v14(n8.x * 0.6f, n8.y * 0.6f, n8.z * 0.6f);
        FLD(vector, m_vars, 0x954) = v14;
    }
    FLD(vector, m_vars, 0x954) += FLD(vector, m_vars, 0x948);
    FLD(vector, m_vars, 0x948) += v44;
}

// NONMATCHING: 66.7% loop and constant reuse differ; frame layout differs
void RS2_Enemy_libs::Enemy_ComputeRafaleLocation(float p1, float p2) {
    SCR2CPP_Context ctx(m_scr);
    vector v74(0.0f, 0.0f, 0.0f);
    vector v68(0.0f, 0.0f, 0.0f);
    float absp1 = MTH_FloatAbs_C(p1);
    char* iv = (char*)m_initVars;
    long i0 = FLD(long, iv, 0xAFF0) - 1;
    if (i0 < 0) {
        i0 = 0x77;
    }
    long i = i0;
    if (MTH_FloatNullEpsilon_C(p1)) {
        FLD(vector, m_vars, 0x948) = *(vector*)(iv + i0 * 0x1c + 0xA2D0);
    } else {
        float wsum = 0.0f;
        long found = 0;
        while (wsum < absp1) {
            long total2 = FLD(long, iv, 0xAFF4);
            if (found > total2) {
                break;
            }
            float w = FLD(float, iv, i * 0x1c + 0xA2E8);
            if (w > 0.0f) {
                wsum += w;
                found++;
            }
            i = i - 1;
            if (i < 0) {
                i = 0x77;
            }
        }
        vector d = *(vector*)(iv + i0 * 0x1c + 0xA2D0) - *(vector*)(iv + i * 0x1c + 0xA2D0);
        v68 = d;
        MTH_VecNorm_C(&v68);
        if (p1 > 0.0f) {
            FLD(vector, m_vars, 0x948) = *(vector*)(iv + i0 * 0x1c + 0xA2D0) + v68;
        } else {
            FLD(vector, m_vars, 0x948) = *(vector*)(iv + i * 0x1c + 0xA2D0);
        }
    }
    vector v5c(0.0f, 0.0f, 0.0f);
    void* mdf = OBJ_MDFGet_C((OBJ*)SCR_MainActorGet_C(0), 0, 0);
    if (mdf != 0) {
        RS2_Pawn_Player_libs* pawn = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mdf);
        RS2_PlayerController_libs* pc = pawn->PawnPlr_GetController();
        if (pc != 0) {
            RS2_PlayerController_libs* pc2 = (RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc);
            void* cam = pc2->PC_GetCamera();
            if (cam != 0) {
                OBJ* owner = MDF_OwnerGet_C(cam);
                if (owner != 0) {
                    vector p50;
                    OBJ_PosGet_C(owner, (MTH_tt_Vector3*)&p50);
                    vector h20;
                    OBJ_HorizonGet_C(owner, (MTH_tt_Vector3*)&h20);
                    v5c = h20;
                    FLD(float, m_vars, 0x950) = p50.z + FLD(float, m_vars, 0x1f40);
                }
            }
        }
    }
    float r1 = MTH_FloatRand_C(-v5c.x, v5c.x);
    float f30 = MTH_FloatLimit_C(r1, -p2, p2);
    float r2 = MTH_FloatRand_C(-v5c.y, v5c.y);
    float f31 = MTH_FloatLimit_C(r2, -p2, p2);
    float r3 = MTH_FloatRand_C(-0.1f, 0.1f);
    vector v44(f30, f31, r3);
    vector v8 = v44 * 2.0f;
    vector v14 = FLD(vector, m_vars, 0x948) + v8;
    FLD(vector, m_vars, 0x954) = v14;
    FLD(vector, m_vars, 0x948) += v44;
}

// NONMATCHING: 99.5% stack slot ordering of locals differs
float RS2_Enemy_libs::Enemy_ComputePlayerSpeedTowardMe() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(void*, m_vars, 0x598) != 0) {
        vector me;
        OBJ_PosGet_C(m_obj, &me);
        vector tgt;
        OBJ_PosGet_C((OBJ*)FLD(void*, m_vars, 0x598), &tgt);
        vector d = tgt - me;
        d.z = 0.0f;
        vector n;
        MTH_VecNormalize_C(&d, &n);
        d = n;
        vector mv = Enemy_GetMyTargetMove();
        return MTH_VecDotProduct_C(&d, &mv);
    }
    return 0.0f;
}

// NONMATCHING: 99.9% single register allocation difference
void RS2_Enemy_libs::Enemy_TeleportToTarget(long obj, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(void*, m_vars, 0x598) != 0) {
        vector p;
        OBJ_PosGet_C((OBJ*)FLD(void*, m_vars, 0x598), &p);
        vector s;
        OBJ_SightGet_C((OBJ*)FLD(void*, m_vars, 0x598), &s);
        vector t = s * f;
        vector r = p + t;
        OBJ_PosSet_C(m_obj, &r);
    }
}

long RS2_Enemy_libs::Enemy_IsEnemyInFrontOfMePreventMeToShoot() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsAnEnemyInFrontOfMe(FLD(float, m_vars, 0x5c0), 0.5f)) {
        return 1;
    }
    return 0;
}

void RS2_Enemy_libs::Enemy_CheckMyAttackParriedCount() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Pawn_Player_libs* pawn = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)SCR_MainActorGet_C(0), 0, 0));
    RS2_PlayerController_libs* pc = (RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pawn->PawnPlr_GetController());
    if (pc->PC_GetAction() == 0x1e) {
        FLD(long, m_vars, 0x920) = FLD(long, m_vars, 0x920) + 1;
    } else {
        FLD(long, m_vars, 0x920) = 0;
    }
}

// NONMATCHING: 99.9% single register allocation difference
vector RS2_Enemy_libs::Enemy_ChooseAttackPosition() {
    SCR2CPP_Context ctx(m_scr);
    vector me;
    OBJ_PosGet_C(m_obj, &me);
    vector ret;
    if (FLD(float, m_vars, 0x5c0) < FLD(float, m_initVars, 0x2f58)) {
        ret = me;
    } else {
        vector tgt;
        OBJ_PosGet_C((OBJ*)FLD(void*, m_vars, 0x598), &tgt);
        vector dir = tgt - me;
        vector nrm;
        MTH_VecNormalize_C(&dir, &nrm);
        ret = nrm;
        vector sum = ret + me;
        ret = sum;
    }
    return ret;
}

void RS2_Enemy_libs::Enemy_ChooseStrongGuardBreaker() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Enemy_libs::Enemy_ChooseAttack() {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, m_vars, 0xa44) = FLD(float, m_vars, 0xa6c);
    Enemy_ChooseSlash();
}

// NONMATCHING: 95.3% temp object placement differs
void RS2_Enemy_libs::Enemy_InitAttack() {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_vars, 0x8d0) = 1;
    FLD(long, m_vars, 0x8d4) = 0;
    FLD(long, m_vars, 0x908) = 0;
    FLD(long, m_vars, 0x920) = 0;
    object me;
    me.m_handle = SCR_ObjMe_C();
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    mgr->EnemyManager_SetLastEnemyAttacking(me);
}

// NONMATCHING: 95.1% manager reload per call differs from original
void RS2_Enemy_libs::Enemy_ResetAttack() {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_vars, 0x8d0) = 0;
    FLD(long, m_vars, 0x8dc) = 0;
    FLD(long, m_vars, 0x8d4) = 0;
    FLD(long, m_vars, 0x908) = 0;
    FLD(long, m_vars, 0x454) = 1;
    FLD(long, m_initVars, 0x2e20) = 0;
    Enemy_Sfx_AttackBuildUp(0);
    Enemy_Sfx_StrongGuardBreakerBuildUp(0);
    Enemy_Sfx_AttackSlash_SetActivity(5, 0.0f);
    object a;
    a.m_handle = SCR_ObjMe_C();
    RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    mgr->EnemyManager_NotifyGuardBreakerImpossible(a);
    object b;
    b.m_handle = SCR_ObjMe_C();
    mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    mgr->EnemyManager_NotifyRushLongImpossible(b);
    mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
    mgr->EnemyManager_UpdateEnemyInfo();
}

void RS2_Enemy_libs::Enemy_ActionCombo_UpdateBuildUp() {
    SCR2CPP_Context ctx(m_scr);
}

long RS2_Enemy_libs::Enemy_ActionCombo_UpdateStrike() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsAnimFinished()) {
        return 0;
    }
    return 1;
}

// NONMATCHING: 99.8% single branch layout difference
long RS2_Enemy_libs::Enemy_ActionCombo_IsCurrentAttackDodgeable() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_initVars, 0x2f60) == 0 || FLD(long, m_vars, 0x460) == 0 || FLD(long, m_initVars, 0x2f40) != 1) {
        return 0;
    }
    return 1;
}

long RS2_Enemy_libs::Enemy_ShouldTemporizeAttack() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, m_vars, 0x924) > 0.0f;
}

// NONMATCHING: 99.8% single branch layout difference
long RS2_Enemy_libs::Enemy_ShouldResetAttackAfterSlash() {
    SCR2CPP_Context ctx(m_scr);
    if (!Enemy_IsMyTargetSeeMeFront() || !Enemy_ShouldSlash()) {
        return 1;
    }
    if (FLD(long, m_vars, 0x908) < FLD(long, m_vars, 0x90c)) {
        return 0;
    }
    return 1;
}

long RS2_Enemy_libs::Enemy_ShouldPlayPreAttackAnim() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_initVars, 0x2d60) == 1;
}

long RS2_Enemy_libs::Enemy_ShouldMoveBackFastAfterAttack() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_initVars, 0x2d7c) == 1 && FLD(float, m_vars, 0x5c0) < 5.0f) {
        return 1;
    }
    return 0;
}

long RS2_Enemy_libs::Enemy_IsInDangerMode() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if (FLD(float, m_vars, 0x1734) > 0.5f && FLD(float, m_vars, 0x1734) <= 1.0f) {
        r = 1;
    }
    return r;
}

long RS2_Enemy_libs::Enemy_IsAttackDistanceOK() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if (FLD(float, m_vars, 0x5c0) >= FLD(float, m_vars, 0x8f4) && FLD(float, m_vars, 0x5c0) <= FLD(float, m_vars, 0x8fc)) {
        r = 1;
    }
    return r;
}

long RS2_Enemy_libs::Enemy_IsWaitDistanceOK() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if (FLD(float, m_vars, 0x5c0) >= FLD(float, m_vars, 0xa4c) && FLD(float, m_vars, 0x5c0) <= FLD(float, m_vars, 0xa54)) {
        r = 1;
    }
    return r;
}

long RS2_Enemy_libs::Enemy_IsInCloseCombatRange() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_initVars, 0x2dc4) != 0 && FLD(float, m_vars, 0x5c0) < 4.0f) {
        return 1;
    }
    return 0;
}

long RS2_Enemy_libs::Enemy_IsInCloseCombatPercent() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_initVars, 0x94) == 1) {
        return 0;
    }
    float p = Enemy_GetCloseCombatPercent();
    if (MTH_FloatRand_C(0.0f, 1.0f) < p) {
        return 1;
    }
    return 0;
}

// NONMATCHING: 65.0% nested switch layout differs
void RS2_Enemy_libs::Enemy_SetReflexAttack(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_vars, 0x8dc) = v;
    switch (v) {
    case 1: {
        long x = FLD(long, m_initVars, 0x100);
        if (x == 1 || x == 8) {
            FLD(long, m_vars, 0x8e0) = 9;
        } else if (x == 2 || x == 3) {
            FLD(long, m_vars, 0x8e0) = 0xc;
        } else if (x == 4 || x == 5) {
            FLD(long, m_vars, 0x8e0) = 0xa;
        } else if (x == 6 || x == 7) {
            FLD(long, m_vars, 0x8e0) = 0xb;
        }
        break;
    }
    case 2: {
        long x = FLD(long, m_vars, 0x464);
        if (x == 1) {
            FLD(long, m_vars, 0x8e0) = 7;
        } else if (x == 2) {
            FLD(long, m_vars, 0x8e0) = 8;
        } else {
            FLD(long, m_vars, 0x8e0) = 6;
        }
        break;
    }
    case 3:
    case 4:
        FLD(long, m_vars, 0x8e0) = 4;
        break;
    case 7:
        FLD(long, m_vars, 0x8e0) = 0xe;
        break;
    default:
        break;
    }
}

// NONMATCHING: 83.2% branch layout differs
long RS2_Enemy_libs::Enemy_ShouldStartCloseCombat() {
    SCR2CPP_Context ctx(m_scr);
    if (Enemy_IsInCloseCombatRange() && FLD(long, m_vars, 0x8dc) == 0) {
        RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
        object me;
        me.m_handle = SCR_ObjMe_C();
        if (mgr->EnemyManager_AllowEnemyAndLaunchReflexAttack(me)) {
            FLD(long, m_vars, 0x8dc) = 1;
            FLD(long, m_vars, 0x8e0) = 5;
            return 1;
        }
    }
    return 0;
}

long RS2_Enemy_libs::Enemy_ShouldInitAttack() {
    SCR2CPP_Context ctx(m_scr);
    if (TIME_Get_C() - FLD(float, m_initVars, 0x2ed4) < FLD(float, m_vars, 0x914)) {
        return 0;
    }
    return 1;
}

vector operator/(const vector& v, float f) {
    return vector(v.x / f, v.y / f, v.z / f);
}
