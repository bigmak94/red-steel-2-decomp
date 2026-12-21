#pragma pool_data on
#include "ai2cpp/interfaces.h"

// The unit's .bss block: seven key words, then three script objects (0x244..0x24C) constructed by the
// static initializer fn_1_5304C.
void* lbl_1_bss_228;
void* lbl_1_bss_22C;
void* lbl_1_bss_230;
void* lbl_1_bss_234;
void* lbl_1_bss_238;
void* lbl_1_bss_23C;
void* lbl_1_bss_240;
object lbl_1_bss_244;
object lbl_1_bss_248;
object lbl_1_bss_24C;
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

// Non-virtual part of RS2_Enemy_libs: data from 0xC to 0xB4 (vbptr of Damage_LIB at +0x8).
class RS2_Enemy_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad0C[0xB4 - 0xC];
    RS2_Enemy_libs(SCR* scr);
    virtual ~RS2_Enemy_libs();
    virtual void Actor_IsActive();   // 8
    virtual void Actor_IsDead();   // 9
    virtual void Actor_GetHealth();   // 10
    virtual void Actor_SetHealth();   // 11
    virtual void Actor_GetAutoDamageFromSlash();   // 12
    virtual void Actor_Activate();   // 13
    virtual void Actor_TakeDamage(S_DamageContext);   // 14
    virtual void Actor_DamageContextOut_Reset();   // 15
    virtual void Actor_DamageContextOut_SetResult();   // 16
    virtual void Actor_DamageContextIn_GetResult();   // 17
    virtual void Actor_SetGameMatId();   // 18
    virtual void Actor_GetPosition();   // 19
    virtual void Actor_GetSpecialMoveStartPos();   // 20
    virtual void Actor_GetLookAtPos();   // 21
    virtual void Actor_GetPointingZoneCenter();   // 22
    virtual void Actor_GetTargettingFeedbackCenter();   // 23
    virtual void Actor_CanFeedbackTargetting();   // 24
    virtual void Actor_GetSnapDistance();   // 25
    virtual void Actor_GetColDistance();   // 26
    virtual void Actor_GetAutoLockingRange();   // 27
    virtual void Actor_GetPointingZoneRadius();   // 28
    virtual void Actor_GetCursorAttractionPower();   // 29
    virtual void Actor_IsPlayerDetected();   // 30
    virtual void Actor_GetTimeOfDeath();   // 31
    virtual void Actor_GetDeathLatency();   // 32
    virtual void Actor_GetNumImpactAreas();   // 33
    virtual void Actor_GetImpactAreaObject();   // 34
    virtual void Actor_GetHeadImpactAreaObject();   // 35
    virtual void Actor_IsFightingTarget();   // 36
    virtual void Actor_GetShootAssistRange();   // 37
    virtual void Actor_HasToCheckWall();   // 38
    virtual void Actor_GetLastCheckWall();   // 39
    virtual void Actor_SetLastCheckWall();   // 40
    virtual void Actor_DamageContext_Reset(S_DamageContext&);   // 41
    virtual void Pawn_PlayAnim();   // 42
    virtual void Pawn_SetCurAnimRatio();   // 43
    virtual void Pawn_SetCurAnimFrame();   // 44
    virtual void Pawn_ProcessEnemyMeleeAttackStart();   // 45
    virtual void Pawn_ProcessEnemyMeleeAttackImpact();   // 46
    virtual void Pawn_ProcessEnemyShootStart();   // 47
    virtual void Pawn_ProcessMyMeleeAttackParried();   // 48
    virtual void Pawn_GetSnapDistance();   // 49
    virtual void Pawn_GetLookAtPos();   // 50
    virtual void Pawn_GetTargettingFeedbackCenter();   // 51
    virtual void Pawn_IsPlayerDetected();   // 52
    virtual void Pawn_NotifyPlayerPowerSlash();   // 53
    virtual void Pawn_ResetPlayerSlashSpam();   // 54
    virtual void Pawn_ActivateCollisionCylinder();   // 55
    virtual void Pawn_AddImpactArea();   // 56
    virtual void Pawn_ActivateImpactAreas();   // 57
    virtual void Pawn_GetLastSlashImpactArea();   // 58
    virtual void Pawn_GetHeadImpactAreaObject();   // 59
    virtual void Enemy_AddInTargettingManager();   // 60
    virtual void Enemy_Activate();   // 61
    virtual void Enemy_IsDead();   // 62
    virtual void Enemy_InitializeGrenade();   // 63
    virtual void Enemy_SetGrenadeState();   // 64
    virtual void Enemy_AttachWeapons();   // 65
    virtual void Enemy_DetachWeapons();   // 66
    virtual void Enemy_InitiliazeAttackDescriptor();   // 67
    virtual void Enemy_InitiliazeComboDescriptor();   // 68
    virtual void Enemy_InitiliazeSettings();   // 69
    virtual void Enemy_InitializeArmour();   // 70
    virtual void Enemy_InitializeDrone();   // 71
    virtual void Enemy_FinishKill_Initialize();   // 72
    virtual void Enemy_ProcessDataSet_DifficultyLevel();   // 73
    virtual void Enemy_Initialize();   // 74
    virtual void Enemy_Reset();   // 75
    virtual void Enemy_InitializeAllDataSet();   // 76
    virtual void Enemy_Display();   // 77
    virtual void Enemy_DisplayHp();   // 78
    virtual void Enemy_InflictGunDamageOnMyTarget();   // 79
    virtual void Enemy_ShouldAddSlowMotionOnAttackMiss();   // 80
    virtual void Enemy_InflictSlashDamageOnMyTarget();   // 81
    virtual void Enemy_InflictDamageOnMyTarget();   // 82
    virtual void Enemy_ActiveGridTag_Pos();   // 83
    virtual void Enemy_SetTurret();   // 84
    virtual void Enemy_SetTurretBehaviourDist();   // 85
    virtual void Enemy_GetAnimDeathFromType();   // 86
    virtual void Enemy_GetAnimImpactFromType();   // 87
    virtual void Enemy_GetAnimImpactExitFromType();   // 88
    virtual void Enemy_GetAnimGrabSuccess();   // 89
    virtual void Enemy_GetAnimMixImpact();   // 90
    virtual void Enemy_GetAnimLift();   // 91
    virtual void Enemy_GetAnimLiftFall();   // 92
    virtual void Enemy_GetAnimLiftImpactGround();   // 93
    virtual void Enemy_GetAnimProjectOnGround();   // 94
    virtual void Enemy_IsAnimStanceJumping();   // 95
    virtual void Enemy_IsAnimStanceLyingDown();   // 96
    virtual void Enemy_GetAnim_UnderImpactEffect();   // 97
    virtual void Enemy_GetAnim_RecoverImpactEffect();   // 98
    virtual void Enemy_GetAnimLyingOnGroundDeathWaiting();   // 99
    virtual void Enemy_GetAnimEntryDefault();   // 100
    virtual void Enemy_GetAnimEntry();   // 101
    virtual void Enemy_HasOneAnimEntry();   // 102
    virtual void Enemy_GetAnimFall();   // 103
    virtual void Enemy_PlayAnimImpactShotOnGround();   // 104
    virtual void Enemy_GetAnimMixShoot();   // 105
    virtual void Enemy_GetAnimProtect();   // 106
    virtual void Enemy_GetAnimProtectBroken();   // 107
    virtual void Enemy_GetAnimBuffed();   // 108
    virtual void Enemy_PlayAnimExitCombat();   // 109
    virtual void Enemy_PlayAnimTransition();   // 110
    virtual void Enemy_PlayAnimExitCombatWalkBack();   // 111
    virtual void Enemy_PlayAnimAttack();   // 112
    virtual void Enemy_PlayAnimAttackShoot();   // 113
    virtual void Enemy_PlayAnimGunReload();   // 114
    virtual void Enemy_PlayAnimGunAim();   // 115
    virtual void Enemy_PlayAnimAttackSlash();   // 116
    virtual void Enemy_PlayAnimCounterAttack();   // 117
    virtual void Enemy_PlayAnimKick();   // 118
    virtual void Enemy_PlayAnimDazed();   // 119
    virtual void Enemy_PlayAnimFinishKillProject();   // 120
    virtual void Enemy_PlayAnimWaitStunned();   // 121
    virtual void Enemy_PlayAnimWaitFinishKill();   // 122
    virtual void Enemy_GetAnimWait();   // 123
    virtual void Enemy_PlayAnimWait();   // 124
    virtual void Enemy_PlayAnimWaitTransToNoGuard();   // 125
    virtual void Enemy_PlayAnimWaitFidget();   // 126
    virtual void Enemy_PlayAnimAggroWait();   // 127
    virtual void Enemy_PlayAnimDeath();   // 128
    virtual void Enemy_GetAnimDodge();   // 129
    virtual void Enemy_PlayAnimDodge();   // 130
    virtual void Enemy_PlayAnimFall();   // 131
    virtual void Enemy_GetAnimContextualFall();   // 132
    virtual void Enemy_PlayAnimRoarOnLowHp();   // 133
    virtual void Enemy_PlayAnimImpactChest_Katana();   // 134
    virtual void Enemy_PlayAnimImpactStabed();   // 135
    virtual void Enemy_PlayAnimImpactChest_Procedural();   // 136
    virtual void Enemy_PlayAnimImpactChest();   // 137
    virtual void Enemy_PlayAnimImpactHead();   // 138
    virtual void Enemy_PlayAnimImpactLegs();   // 139
    virtual void Enemy_PlayAnimImpact();   // 140
    virtual void Enemy_PlayAnimImpactExit();   // 141
    virtual void Enemy_PlayAnimGetAttackTicket();   // 142
    virtual void Enemy_PlayAnimJumpBackFast();   // 143
    virtual void Enemy_PlayAnimPreAttack();   // 144
    virtual void Enemy_PlayAnimPostAttack();   // 145
    virtual void Enemy_PlayAnimProtect();   // 146
    virtual void Enemy_PlayAnimProtectBroken();   // 147
    virtual void Enemy_PlayAnimShiftSide();   // 148
    virtual void Enemy_PlayAnimTaunt();   // 149
    virtual void Enemy_PlayAnimIdle();   // 150
    virtual void Enemy_PlayAnimIdleMock();   // 151
    virtual void Enemy_PlayAnimTalk();   // 152
    virtual void Enemy_PlayAnimDestroyTruck();   // 153
    virtual void Enemy_PlayAnimSitOnCase();   // 154
    virtual void Enemy_PlayAnimSitOnChair();   // 155
    virtual void Enemy_PlayAnimSitOnGround();   // 156
    virtual void Enemy_PlayAnimGuard();   // 157
    virtual void Enemy_PlayAnimGiveInstructions();   // 158
    virtual void Enemy_PlayAnimGuardWall();   // 159
    virtual void Enemy_PlayAnimRepair();   // 160
    virtual void Enemy_PlayAnimSharpenKatana();   // 161
    virtual void Enemy_PlayAnimHeavyDestroy();   // 162
    virtual void Enemy_PlayAnimHeavyThrone();   // 163
    virtual void Enemy_PlayAnimTraining();   // 164
    virtual void Enemy_PlayAnimWaitBeforeHelp();   // 165
    virtual void Enemy_PlayAnimHelp();   // 166
    virtual void Enemy_PlayAnimNIHvsENH();   // 167
    virtual void Enemy_PlayAnimENHvsNIH();   // 168
    virtual void Enemy_PlayAnimTryToBreakDoor();   // 169
    virtual void Enemy_PlayAnimEntry();   // 170
    virtual void Enemy_PlayAnimTurnStepL();   // 171
    virtual void Enemy_PlayAnimTurnStepR();   // 172
    virtual void Enemy_PlayAnimTurn180();   // 173
    virtual void Enemy_PlayAnimTurn90R();   // 174
    virtual void Enemy_PlayAnimTurn90L();   // 175
    virtual void Enemy_PlayAnimFightingBark();   // 176
    virtual void Enemy_PlayAnimLiftDeathFall();   // 177
    virtual void Enemy_GetAnimMove();   // 178
    virtual void Enemy_GetAnimMoveSpeed();   // 179
    virtual void Enemy_PlayAnimMove();   // 180
    virtual void Enemy_PlayAnimWait_MoveRight();   // 181
    virtual void Enemy_PlayAnimWait_MoveLeft();   // 182
    virtual void Enemy_PlayAnimMoveBackFast();   // 183
    virtual void Enemy_PlayAnimMoveBackFastOut();   // 184
    virtual void Enemy_PlayAnimMoveBack_Parrying();   // 185
    virtual void Enemy_PlayAnimStrongRun();   // 186
    virtual void Enemy_PlayAnimShooTAndRun();   // 187
    virtual void Enemy_PlayAnimCoverKneel();   // 188
    virtual void Enemy_PlayAnimCoverKneelShoot();   // 189
    virtual void Enemy_GetParryComponentFromAnim();   // 190
    virtual void Enemy_OrderMove();   // 191
    virtual void Enemy_UpdateFallDynamic();   // 192
    virtual void Enemy_IsAlwaysLookingAtTarget();   // 193
    virtual void Enemy_IsSmoothing_LookAt();   // 194
    virtual void Enemy_IsSmoothing_HeadLookAt();   // 195
    virtual void Enemy_IsSmoothing_TorsoLookAt();   // 196
    virtual void Enemy_CanUpdateHeadLookAt();   // 197
    virtual void Enemy_ComputeTorsoLookAtLimit();   // 198
    virtual void Enemy_UpdateHeadLookAt();   // 199
    virtual void Enemy_SetGunLookAt();   // 200
    virtual void Enemy_UpdateGunLookAt();   // 201
    virtual void Enemy_MoveToPosition();   // 202
    virtual void Enemy_ChangeStateSettings();   // 203
    virtual void Enemy_OnExitState_Impact();   // 204
    virtual void Enemy_OnExitState_Attack();   // 205
    virtual void Enemy_GotoState_Attack();   // 206
    virtual void Enemy_GotoState_Buff();   // 207
    virtual void Enemy_GotoState_RestoreArmour();   // 208
    virtual void Enemy_GotoState_Buffed();   // 209
    virtual void Enemy_GotoState_ComboProject();   // 210
    virtual void Enemy_GotoState_FinishKillSynchro();   // 211
    virtual void Enemy_GotoState_Grab();   // 212
    virtual void Enemy_GotoState_Death();   // 213
    virtual void Enemy_GotoState_DeathLift();   // 214
    virtual void Enemy_GotoState_DeathFall();   // 215
    virtual void Enemy_GotoState_Dodge();   // 216
    virtual void Enemy_GotoState_DodgeDash();   // 217
    virtual void Enemy_GotoState_DodgeEnemy();   // 218
    virtual void Enemy_GotoState_DodgeSlash();   // 219
    virtual void Enemy_GotoState_DodgeBullet();   // 220
    virtual void Enemy_GotoState_Enter();   // 221
    virtual void Enemy_GotoState_GetUp();   // 222
    virtual void Enemy_GotoState_Falling();   // 223
    virtual void Enemy_GotoState_Idle();   // 224
    virtual void Enemy_GotoState_Impact();   // 225
    virtual void Enemy_GotoState_ImpactLift();   // 226
    virtual void Enemy_GotoState_ImpactShockWave();   // 227
    virtual void Enemy_GotoState_ImpactEarthquake();   // 228
    virtual void Enemy_GotoState_Inactive();   // 229
    virtual void Enemy_GotoState_InitDrones();   // 230
    virtual void Enemy_GotoState_LastStanding();   // 231
    virtual void Enemy_GotoState_Lift();   // 232
    virtual void Enemy_GotoState_LyingOnGround();   // 233
    virtual void Enemy_GotoState_Move();   // 234
    virtual void Enemy_GotoState_MoveBackFast();   // 235
    virtual void Enemy_GotoState_ProjectOnGround();   // 236
    virtual void Enemy_GotoState_Bumped();   // 237
    virtual void Enemy_GotoState_ImpactShotOnGround();   // 238
    virtual void Enemy_GotoState_Protect();   // 239
    virtual void Enemy_GotoState_ProtectBroken();   // 240
    virtual void Enemy_GotoState_Wait();   // 241
    virtual void Enemy_GotoState_Defense();   // 242
    virtual void Enemy_GotoState_Vanish();   // 243
    virtual void Enemy_GotoState_ShootAndRun();   // 244
    virtual void Enemy_GotoState_Cover();   // 245
    virtual void Enemy_GetClosestShootPointFromPlayer();   // 246
    virtual void Enemy_GetClosestCoverPosition();   // 247
    virtual void Enemy_CanGoStraigth();   // 248
    virtual void Enemy_CanGoStraigthToPlayer();   // 249
    virtual void Enemy_StartAction_Move();   // 250
    virtual void Enemy_GoalUpdate();   // 251
    virtual void Enemy_SetTargetInfo();   // 252
    virtual void Enemy_SetToMoveInfo();   // 253
    virtual void Enemy_SetMainInfo();   // 254
    virtual void Enemy_SetRotationToTarget();   // 255
    virtual void Enemy_SetRotationForProtect();   // 256
    virtual void Enemy_SetRotationForAttack();   // 257
    virtual void Enemy_SetRotationForStrongGuardBreaker();   // 258
    virtual void Enemy_SetRotationForImpact();   // 259
    virtual void Enemy_SetRotationForImpactFront();   // 260
    virtual void Enemy_SetRotationForImpactBack();   // 261
    virtual void Enemy_SetRotationForImpactLeft();   // 262
    virtual void Enemy_SetRotationForImpactRight();   // 263
    virtual void Enemy_SetNavigationState();   // 264
    virtual void Enemy_SetMoveSight();   // 265
    virtual void Enemy_InformEnemyManagerToStartFighting();   // 266
    virtual void Enemy_InformEnemyManagerToCloseArena();   // 267
    virtual void Enemy_InformFightingInProgress();   // 268
    virtual void Enemy_ShouldMoveInWait();   // 269
    virtual void Enemy_ShouldMoveInAttack();   // 270
    virtual void Enemy_ShouldRun();   // 271
    virtual void Enemy_ShouldTakeCover();   // 272
    virtual void Enemy_GetDodgeSlashType();   // 273
    virtual void Enemy_ChooseDodgeDir();   // 274
    virtual void Enemy_IsStateAllowProject();   // 275
    virtual void Enemy_IsStateAllowParry();   // 276
    virtual void Enemy_IsStateAllowReflexParry();   // 277
    virtual void Enemy_IsStateAllowDodge();   // 278
    virtual void Enemy_IsDodgeAvailable();   // 279
    virtual void Enemy_IsParryAvailable();   // 280
    virtual void Enemy_CanParryHiddenMove();   // 281
    virtual void Enemy_CanDodge();   // 282
    virtual void Enemy_CanParryBullet();   // 283
    virtual void Enemy_CanParrySlash();   // 284
    virtual void Enemy_CanDodgeBullet();   // 285
    virtual void Enemy_ShouldDodgeBulletOnTakeDamage();   // 286
    virtual void Enemy_ShouldDodgeCrosshair();   // 287
    virtual void Enemy_ShouldDodgeBullet();   // 288
    virtual void Enemy_ProcessDodgeOnSlashNotified();   // 289
    virtual void Enemy_ProcessProtectOnSlashNotified();   // 290
    virtual void Enemy_ShouldPlayGetAttackTicketAnim();   // 291
    virtual void Enemy_ShouldPlayRoarAnim();   // 292
    virtual void Enemy_ShouldShift();   // 293
    virtual void Enemy_ShouldTaunt();   // 294
    virtual void Enemy_ShouldReload();   // 295
    virtual void Enemy_Reload();   // 296
    virtual void Enemy_ShouldGoInDefenseAfterProtect();   // 297
    virtual void Enemy_Dodge();   // 298
    virtual void Enemy_DetectTargetToTurn();   // 299
    virtual void Enemy_WeaponDrawOut();   // 300
    virtual void Enemy_WeaponDrawIn();   // 301
    virtual void Enemy_ProcessAnimSignal();   // 302
    virtual void Enemy_AnimMixType_IsAvailable();   // 303
    virtual void Enemy_UpdateBurstState();   // 304
    virtual void Enemy_ProcessPlayerBehaviour();   // 305
    virtual void Enemy_IsTutoSpoilerAllowed();   // 306
    virtual void Enemy_ProcessTick();   // 307
    virtual void Actor_NotifyFightEvent();   // 308
    virtual void Enemy_NotifyFightEventUsingOSAction();   // 309
    virtual void Enemy_NotifyOffscreenRelockSuccess();   // 310
    virtual void Enemy_NotifyPlayerPowerAction();   // 311
    virtual void Enemy_NotifyNearCliff();   // 312
    virtual void Enemy_IsOutOfShootPointRange();   // 313
    virtual void Enemy_PlayVideo();   // 314
    virtual void Enemy_IsVideoStartFadeFinished();   // 315
    virtual void Enemy_DeathVanishBegin();   // 316
    virtual void Enemy_DeathVanishUpdate();   // 317
    virtual void Enemy_DeathVanishEnd();   // 318
    virtual void Enemy_HasShield();   // 319
    virtual void Enemy_UseShield();   // 320
    virtual void Enemy_CanProtect();   // 321
    virtual void Enemy_IsAttacking();   // 322
    virtual void Enemy_IsSlashing();   // 323
    virtual void Enemy_IsInShiftMove();   // 324
    virtual void Enemy_IsTaunting();   // 325
    virtual void Enemy_IsBuffed();   // 326
    virtual void Enemy_CanPlayBuff();   // 327
    virtual void Enemy_IsIdle();   // 328
    virtual void Enemy_IsInCyclingCollision();   // 329
    virtual void Enemy_IsMyTargetCantTouchMe();   // 330
    virtual void Enemy_IsFlyableDash();   // 331
    virtual void Enemy_IsInCriticalState();   // 332
    virtual void Enemy_IsInFKFromLift();   // 333
    virtual void Enemy_IsInFKRangeForCurrentStance();   // 334
    virtual void Enemy_IsFinishKillable();   // 335
    virtual void Enemy_GetOpeningGaugeValue();   // 336
    virtual void Enemy_GetWaitDurationAfterImpact();   // 337
    virtual void Enemy_InitDefenseWaitDurationStart();   // 338
    virtual void Enemy_SetBuffed();   // 339
    virtual void Enemy_GetAttackGauge();   // 340
    virtual void Enemy_SetAttackGauge();   // 341
    virtual void Enemy_IsValidForReflexAttack();   // 342
    virtual void Enemy_IsValidForAttack();   // 343
    virtual void Enemy_IsEnemyInFrontOfMePreventMeToShoot();   // 344
    virtual void Enemy_ChooseAttackPosition();   // 345
    virtual void Enemy_ChooseStrongGuardBreaker();   // 346
    virtual void Enemy_ChooseAttack();   // 347
    virtual void Enemy_ActionCombo_UpdateBuildUp();   // 348
    virtual void Enemy_ActionCombo_UpdateStrike();   // 349
    virtual void Enemy_ActionCombo_IsCurrentAttackDodgeable();   // 350
    virtual void Enemy_ShouldPlayPreAttackAnim();   // 351
    virtual void Enemy_ShouldMoveBackFastAfterAttack();   // 352
    virtual void Enemy_SetReflexAttack();   // 353
    virtual void Enemy_ShouldAttackAgain();   // 354
    virtual void Enemy_ShouldRotateWhenAttackAgain();   // 355
    virtual void Enemy_ShouldAttackAfterProtect();   // 356
    virtual void Enemy_ShouldAttackAfterDodgeBullet();   // 357
    virtual void Enemy_ShouldAttackAfterDodgeSlash();   // 358
    virtual void Enemy_CanCounterAttack();   // 359
    virtual void Enemy_OrderAttack();   // 360
    virtual void Enemy_OrderReflexAttack();   // 361
    virtual void Enemy_CancelAttack();   // 362
    virtual void Enemy_OrderDelayAttack();   // 363
    virtual void Enemy_NeedToAttackNow();   // 364
    virtual void Enemy_CanStartAttack();   // 365
    virtual void Enemy_CanStartAttackSection();   // 366
    virtual void Enemy_ShouldShootWhileMoving();   // 367
    virtual void Enemy_ShouldStartBurst();   // 368
    virtual void Enemy_StartBurst();   // 369
    virtual void Enemy_UpdateBurst();   // 370
    virtual void Enemy_CanLaunchGrenade();   // 371
    virtual void Enemy_ShouldLaunchGrenade();   // 372
    virtual void Enemy_WeaponGrenadeShoot();   // 373
    virtual void Enemy_WeaponGunShoot();   // 374
    virtual void Enemy_UpdateShootSequence();   // 375
    virtual void Enemy_UpdateShootWhileMoving();   // 376
    virtual void Enemy_InitRafale();   // 377
    virtual void Enemy_IsRafaleDone();   // 378
    virtual void Enemy_EndRafale();   // 379
    virtual void Enemy_UpdateRafale();   // 380
    virtual void Enemy_GetCurrentAttackBark();   // 381
    virtual void Enemy_StartSlash();   // 382
    virtual void Enemy_EndSlash();   // 383
    virtual void Enemy_ChooseSlash();   // 384
    virtual void Enemy_ShouldMakePauseBeforeSlash();   // 385
    virtual void Enemy_InitPauseBeforeSlash();   // 386
    virtual void Enemy_ShouldContinuePauseBeforeSlash();   // 387
    virtual void Enemy_ShouldWaitForSpammingReason();   // 388
    virtual void Enemy_ShouldMoveBackBeforeNextSlash();   // 389
    virtual void Enemy_ShouldWaitBeforeNextSlash();   // 390
    virtual void Enemy_ShouldTauntBeforeNextSlash();   // 391
    virtual void Enemy_ShouldContinueToMove();   // 392
    virtual void Enemy_UpdateMoveDuringSlash();   // 393
    virtual void Enemy_UpdateMoveDuringBuildUp();   // 394
    virtual void Enemy_UpdateMoveDuringAttack();   // 395
    virtual void Enemy_UpdateMoveDuringStrongGuardBreaker();   // 396
    virtual void Enemy_ProcessComboChange();   // 397
    virtual void Enemy_ProcessCombo_StartElement();   // 398
    virtual void Enemy_ProcessCombo_EndElement();   // 399
    virtual void Enemy_ProcessCombo_StartSection();   // 400
    virtual void Enemy_CanIgnoreSuperBlock();   // 401
    virtual void Enemy_IsLastImpactCloseShootGun();   // 402
    virtual void Enemy_IsLastDamageInForceImpactReactionWhileTurning();   // 403
    virtual void Enemy_IsLastDamageInForceImpactReaction();   // 404
    virtual void Enemy_ShouldImpactMixAnimOnly();   // 405
    virtual void Enemy_ShouldBeLifted();   // 406
    virtual void Enemy_NotifyDodge();   // 407
    virtual void Enemy_NotifyInVolumeHole();   // 408
    virtual void Enemy_Kill();   // 409
    virtual void Enemy_IsParryMeleeSucceed();   // 410
    virtual void Enemy_IsReflexParryMeleeSucceed();   // 411
    virtual void Enemy_IsParryGunSucceed();   // 412
    virtual void Enemy_IsParryDirInTheGoodDirectionOfImpact();   // 413
    virtual void Enemy_ProcessArmourProtectFailed();   // 414
    virtual void Enemy_ProcessArmourProtectSucceeded();   // 415
    virtual void Enemy_CanArmourPartBeDestroyed();   // 416
    virtual void Enemy_ShouldCounterAfterProtect();   // 417
    virtual void Enemy_ProcessProtectOnTakeDamage();   // 418
    virtual void Enemy_GetImpactEffectDuration();   // 419
    virtual void Enemy_CanBeProjectedToStanceLying();   // 420
    virtual void Enemy_CanBeProjectedToStanceKneeling();   // 421
    virtual void Enemy_CanBeProjectedToStanceStanding();   // 422
    virtual void Enemy_ProcessImpactEffect();   // 423
    virtual void Enemy_ProcessImpactReaction();   // 424
    virtual void Enemy_ProcessHiddenMoveReaction();   // 425
    virtual void Enemy_GetImpactMixFactor();   // 426
    virtual void Enemy_ProcessImpactMix();   // 427
    virtual void Enemy_IgnoreTakeDamage();   // 428
    virtual void Enemy_ProcessImpactLocation();   // 429
    virtual void Enemy_ProcessFriendlyFireReaction();   // 430
    virtual void Enemy_ProcessChainCount();   // 431
    virtual void Enemy_ProcessDamageComboResult();   // 432
    virtual void Enemy_Sfx_Reset();   // 433
    virtual void Enemy_Sfx_GetImpactGameMat();   // 434
    virtual void Enemy_Sfx_GetImpactSfxScale();   // 435
    virtual void Enemy_Sfx_Hit();   // 436
    virtual void Enemy_Sfx_AttackBuildUp();   // 437
    virtual void Enemy_Sfx_AttackJump();   // 438
    virtual void Enemy_Sfx_StrongGuardBreakerBuildUp();   // 439
    virtual void Enemy_Sfx_Landing();   // 440
    virtual void Enemy_Sfx_FootStep();   // 441
    virtual void Enemy_Sfx_InitializeWeaponTrail();   // 442
    virtual void Enemy_Sfx_AttackHitGround();   // 443
    virtual void Enemy_Sfx_AttackSlideGround();   // 444
    virtual void Enemy_GetDeflectPosition();   // 445
    virtual void Enemy_Sfx_Deflect();   // 446
    virtual void Enemy_Sfx_SetBuffState();   // 447
    virtual void Enemy_Sfx_Buffed();   // 448
    virtual void Enemy_Sfx_BuffedStop();   // 449
    virtual void Enemy_UpdateAnimWait();   // 450
    static void StaticInit();
};

class RS2_Enemy : public RS2_Enemy_libs {
public:
    void* m_vars;        // 0xB4
    void* m_initVars;    // 0xB8
    void* m_staticVars;  // 0xBC
    RS2_Enemy(SCR* scr);
    virtual ~RS2_Enemy();
    static RS2_Enemy* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() { return this; }
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    long _Enemy_PostTick();
    long _Enemy_State_DodgeSlash();
    long _Enemy_State_Bumped();
    long _Enemy_State_Interaction_Synchro();
    long _Enemy_State_DodgeBullet();
    long _Enemy_State_Buffed();
    long _Enemy_State_DodgeDash();
    long _Enemy_State_ImpactShockWave();
    long _Enemy_State_DeathFall();
    long _Enemy_State_DodgeEnemy();
    long _Enemy_State_Grab();
    long _Enemy_State_ProtectWeaken();
    static long TRACK_Enemy_PostTick(void* self, unsigned long);
    static long TRACK_Enemy_State_DodgeSlash(void* self, unsigned long);
    static long TRACK_Enemy_State_Bumped(void* self, unsigned long);
    static long TRACK_Enemy_State_LastStanding(void* self, unsigned long);
    static long TRACK_Enemy_State_Interaction_Synchro(void* self, unsigned long);
    static long TRACK_Enemy_State_DodgeBullet(void* self, unsigned long);
    static long TRACK_Enemy_State_Buffed(void* self, unsigned long);
    static long TRACK_Enemy_State_DodgeDash(void* self, unsigned long);
    static long TRACK_Enemy_State_ImpactShockWave(void* self, unsigned long);
    static long TRACK_Enemy_State_DeathFall(void* self, unsigned long);
    static long TRACK_Enemy_State_ImpactEarthquake(void* self, unsigned long);
    static long TRACK_Enemy_State_ShootAndRun(void* self, unsigned long);
    static long TRACK_Enemy_State_DodgeEnemy(void* self, unsigned long);
    static long TRACK_Enemy_State_Grab(void* self, unsigned long);
    static long TRACK_Enemy_State_Cover(void* self, unsigned long);
    static long TRACK_Enemy_State_ProtectWeaken(void* self, unsigned long);
};

// __ct__9RS2_EnemyFP3SCR (rest of the real function is generated by the compiler)
RS2_Enemy::RS2_Enemy(SCR* scr) : RS2_Enemy_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_Enemy::~RS2_Enemy() {}
RS2_Enemy* RS2_Enemy::Create(SCR* scr) { return new RS2_Enemy(scr); }

void RS2_Enemy::StaticInit() {
    RS2_Enemy_libs::StaticInit();
    unsigned long hi_b30 = 0x0B300000;
    lbl_1_bss_24C.m_handle = LOA_pt_KeySearchRealAddress(hi_b30 + 0x3A07, 0);
    unsigned long hi_1000 = 0x10000000;
    lbl_1_bss_248.m_handle = LOA_pt_KeySearchRealAddress(hi_1000 + 0x14E, 0);
    lbl_1_bss_244.m_handle = LOA_pt_KeySearchRealAddress(0xAA302788, 0);
    unsigned long hi_730 = 0x07300000;
    lbl_1_bss_240 = (void*)(0x1D302300);
    lbl_1_bss_23C = (void*)(hi_730 + 0x1D0);
    lbl_1_bss_238 = (void*)(hi_1000 + 0x4CD);
    lbl_1_bss_234 = LOA_pt_KeySearchRealAddress(hi_730 + 0x1E1, 0);
    lbl_1_bss_230 = LOA_pt_KeySearchRealAddress(hi_730 + 0xA8C, 0);
    lbl_1_bss_22C = (void*)0x0830136F;
    lbl_1_bss_228 = LOA_pt_KeySearchRealAddress(hi_b30 + 0x5139, 0);
}
void RS2_Enemy::Init(SCR* scr) {}

long RS2_Enemy::TRACK_Enemy_PostTick(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_PostTick(); }
long RS2_Enemy::TRACK_Enemy_State_DodgeSlash(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_State_DodgeSlash(); }
long RS2_Enemy::TRACK_Enemy_State_Bumped(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_State_Bumped(); }
long RS2_Enemy::TRACK_Enemy_State_LastStanding(void* self, unsigned long) { return 2; }
long RS2_Enemy::TRACK_Enemy_State_Interaction_Synchro(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_State_Interaction_Synchro(); }
long RS2_Enemy::TRACK_Enemy_State_DodgeBullet(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_State_DodgeBullet(); }
long RS2_Enemy::TRACK_Enemy_State_Buffed(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_State_Buffed(); }
long RS2_Enemy::TRACK_Enemy_State_DodgeDash(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_State_DodgeDash(); }
long RS2_Enemy::TRACK_Enemy_State_ImpactShockWave(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_State_ImpactShockWave(); }
long RS2_Enemy::TRACK_Enemy_State_DeathFall(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_State_DeathFall(); }
long RS2_Enemy::TRACK_Enemy_State_ImpactEarthquake(void* self, unsigned long) {
    ((RS2_Enemy*)self)->Enemy_GoalUpdate();
    return 2;
}
long RS2_Enemy::TRACK_Enemy_State_ShootAndRun(void* self, unsigned long) { return 2; }
long RS2_Enemy::TRACK_Enemy_State_DodgeEnemy(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_State_DodgeEnemy(); }
long RS2_Enemy::TRACK_Enemy_State_Grab(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_State_Grab(); }
long RS2_Enemy::TRACK_Enemy_State_Cover(void* self, unsigned long) {
    ((RS2_Enemy*)self)->Enemy_GotoState_Wait();
    return 2;
}
long RS2_Enemy::TRACK_Enemy_State_ProtectWeaken(void* self, unsigned long) { return ((RS2_Enemy*)self)->_Enemy_State_ProtectWeaken(); }
