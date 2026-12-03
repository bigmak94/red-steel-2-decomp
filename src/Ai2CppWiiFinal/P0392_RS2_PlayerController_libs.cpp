#include "ai2cpp/interfaces.h"
// Free helpers used by this class (declared locally; defined in other files).
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
float TIME_Get_C();
class RS2_EnemyManager_libs {
public:
    void EnemyManager_ResetPlayerSlashSpam();
    void EnemyManager_OS_NotifyAction(object o, long n);
    long EnemyManager_IsFightingInProgress();
    object EnemyManager_GetTargetToParry();
    long EnemyManager_IsTargetToParry(object o);
};
void DBG_TraceString_C(SCR* scr, long a, char* s);
void DBG_TraceEOL_C(SCR* scr, long a);
struct MDF;
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
long MDF_IsApply_C(MDF* m);
long SCR_HasLib_C(SCR* scr, unsigned long lib);
extern void* lbl_1_bss_EA0;
extern unsigned long lbl_1_bss_E98;
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_ParadeSlashAuthorised();
    long PawnPlr_IsKatanaActivated();
    object PawnPlr_GetLastDamageInstigator();
    long PawnPlr_IsAbleToParryAttack();
    float PawnPlr_GetLastDamageRecorded();
    float PawnPlr_GetHealth();
    long PawnPlr_GetLastDamageComboId();
    void PawnPlr_ActionImpact();
    long PawnPlr_IsCombatModeActive();
    long PawnPlr_GetDodgeDir();
    long PawnPlr_PawnSeesObstacle();
    long PawnPlr_GetCrossing();
    long PawnPlr_GetLastDamagePowerRecorded();
    long PawnPlr_GetLastDamagePowerParriedRecorded();
    void PawnPlr_Sfx_Parry();
    long PawnPlr_GetLastDamageTypeRecorded();
    long PawnPlr_IsGunDisplayed();
    long PawnPlr_IsSwordDisplayed();
    long PawnPlr_GetGun();
    long PawnPlr_GetMagnumModifier();
    long PawnPlr_IsInDashLiftState();
    long PawnPlr_IsFallingFromAirDash();
    long PawnPlr_GetFallClimbing();
    long PawnPlr_CanQTE();
    void PawnPlr_SetInputGiven(long);
    void PawnPlr_NotifyFallClimbInputQTE();
    void PawnPlr_SetQTEFailed(long);
    long PawnPlr_GetQTEFailed();
    void PawnPlr_NotifyQTESpam();
    long PawnPlr_IsGunActivated(long);
    long PawnPlr_CanSwitchToWeapon(long);
    long PawnPlr_IsSpecialPowerActivated(long);
};
class RS2_Pawn_libs { public: object Pawn_GetLastDamageInstigator(); };
class RS2_InputManager_libs {
public:
    long InputManager_DefenseStartDetected();
    long InputManager_DefenseDetected();
    long InputManager_ContextualDetected();
    long InputManager_PowerChargeDetected();
    long InputManager_EnterLockDetected();
    long InputManager_ManualLockDetected();
    long InputManager_ShootStartDetected();
    long InputManager_AutoShootDetected();
    long InputManager_MagnumSelectDetected();
    long InputManager_AssaultRifleSelectDetected();
    long InputManager_ShotgunSelectDetected();
    long InputManager_WinchesterSelectDetected();
    long InputManager_ReloadDetected();
    long InputManager_SlashDetected();
    long InputManager_StabDetected();
    long InputManager_GetSlashPower();
    long InputManager_ShootStopDetected();
    long InputManager_DefenseStopDetected();
    long InputManager_ExitLockDetected();
    long InputManager_SpecialMoveDetected();
    long InputManager_GetSpecialMoveDirection();
    long InputManager_CounterDetected();
    long InputManager_InputDetected();
    long InputManager_ExitIngredientDetected();
    float InputManager_GetSlashPowerIntensity();
};
class RS2_InventoryManager_libs { public: long InventoryManager_GetExtraLifeUpgradeLvl(); };
class RS2_Enemy_libs {
public:
    long Enemy_IsFinishKillAvailable(long);
    long Enemy_GetCurrentStanceType();
    long Enemy_IsLifted();
};
class RS2_Tutorial_Dummy_libs {
public:
    long DummyTuto_IsFinishKillAvailable(long);
    long DummyTuto_GetCurrentStanceType();
};
class RS2_WeaponVT : public SCR2CPP_BaseModel {
public:
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void Weapon_Play_Sound(long);
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual long Weapon_IsReloadNeeded();
};
class RS2_EnemyVT : public SCR2CPP_BaseModel {
public:
    virtual void evf8();
    virtual void evf9();
    virtual void evf10();
    virtual void evf11();
    virtual void evf12();
    virtual void evf13();
    virtual void evf14();
    virtual void evf15();
    virtual void evf16();
    virtual void evf17();
    virtual void evf18();
    virtual void evf19();
    virtual void evf20();
    virtual void evf21();
    virtual void evf22();
    virtual void evf23();
    virtual void evf24();
    virtual void evf25();
    virtual void evf26();
    virtual void evf27();
    virtual void evf28();
    virtual void evf29();
    virtual void evf30();
    virtual void evf31();
    virtual void evf32();
    virtual void evf33();
    virtual void evf34();
    virtual void evf35();
    virtual void evf36();
    virtual void evf37();
    virtual void evf38();
    virtual void evf39();
    virtual void evf40();
    virtual void evf41();
    virtual void evf42();
    virtual void evf43();
    virtual void evf44();
    virtual void evf45();
    virtual void evf46();
    virtual void evf47();
    virtual void evf48();
    virtual void evf49();
    virtual void evf50();
    virtual void evf51();
    virtual void evf52();
    virtual void evf53();
    virtual void evf54();
    virtual void evf55();
    virtual void evf56();
    virtual void evf57();
    virtual void evf58();
    virtual void evf59();
    virtual void evf60();
    virtual void evf61();
    virtual void evf62();
    virtual void evf63();
    virtual void evf64();
    virtual void evf65();
    virtual void evf66();
    virtual void evf67();
    virtual void evf68();
    virtual void evf69();
    virtual void evf70();
    virtual void evf71();
    virtual void evf72();
    virtual void evf73();
    virtual void evf74();
    virtual void evf75();
    virtual void evf76();
    virtual void evf77();
    virtual void evf78();
    virtual void evf79();
    virtual void evf80();
    virtual void evf81();
    virtual void evf82();
    virtual void evf83();
    virtual void evf84();
    virtual void evf85();
    virtual void evf86();
    virtual void evf87();
    virtual void evf88();
    virtual void evf89();
    virtual void evf90();
    virtual void evf91();
    virtual void evf92();
    virtual void evf93();
    virtual void evf94();
    virtual void evf95();
    virtual void evf96();
    virtual void evf97();
    virtual void evf98();
    virtual void evf99();
    virtual void evf100();
    virtual void evf101();
    virtual void evf102();
    virtual void evf103();
    virtual void evf104();
    virtual void evf105();
    virtual void evf106();
    virtual void evf107();
    virtual void evf108();
    virtual void evf109();
    virtual void evf110();
    virtual void evf111();
    virtual void evf112();
    virtual void evf113();
    virtual void evf114();
    virtual void evf115();
    virtual void evf116();
    virtual void evf117();
    virtual void evf118();
    virtual void evf119();
    virtual void evf120();
    virtual void evf121();
    virtual void evf122();
    virtual void evf123();
    virtual void evf124();
    virtual void evf125();
    virtual void evf126();
    virtual void evf127();
    virtual void evf128();
    virtual void evf129();
    virtual void evf130();
    virtual void evf131();
    virtual void evf132();
    virtual void evf133();
    virtual void evf134();
    virtual void evf135();
    virtual void evf136();
    virtual void evf137();
    virtual void evf138();
    virtual void evf139();
    virtual void evf140();
    virtual void evf141();
    virtual void evf142();
    virtual void evf143();
    virtual void evf144();
    virtual void evf145();
    virtual void evf146();
    virtual void evf147();
    virtual void evf148();
    virtual void evf149();
    virtual void evf150();
    virtual void evf151();
    virtual void evf152();
    virtual void evf153();
    virtual void evf154();
    virtual void evf155();
    virtual void evf156();
    virtual void evf157();
    virtual void evf158();
    virtual void evf159();
    virtual void evf160();
    virtual void evf161();
    virtual void evf162();
    virtual void evf163();
    virtual void evf164();
    virtual void evf165();
    virtual void evf166();
    virtual void evf167();
    virtual void evf168();
    virtual void evf169();
    virtual void evf170();
    virtual void evf171();
    virtual void evf172();
    virtual void evf173();
    virtual void evf174();
    virtual void evf175();
    virtual void evf176();
    virtual void evf177();
    virtual void evf178();
    virtual void evf179();
    virtual void evf180();
    virtual void evf181();
    virtual void evf182();
    virtual void evf183();
    virtual void evf184();
    virtual void evf185();
    virtual void evf186();
    virtual void evf187();
    virtual void evf188();
    virtual void evf189();
    virtual void evf190();
    virtual void evf191();
    virtual void evf192();
    virtual void evf193();
    virtual void evf194();
    virtual void evf195();
    virtual void evf196();
    virtual void evf197();
    virtual void evf198();
    virtual void evf199();
    virtual void evf200();
    virtual void evf201();
    virtual void evf202();
    virtual void evf203();
    virtual void evf204();
    virtual void evf205();
    virtual void evf206();
    virtual void evf207();
    virtual void evf208();
    virtual void evf209();
    virtual void evf210();
    virtual void evf211();
    virtual void evf212();
    virtual void evf213();
    virtual void evf214();
    virtual void evf215();
    virtual void evf216();
    virtual void evf217();
    virtual void evf218();
    virtual void evf219();
    virtual void evf220();
    virtual void evf221();
    virtual void evf222();
    virtual void evf223();
    virtual void evf224();
    virtual void evf225();
    virtual void evf226();
    virtual void evf227();
    virtual void evf228();
    virtual void evf229();
    virtual void evf230();
    virtual void evf231();
    virtual void evf232();
    virtual void evf233();
    virtual void evf234();
    virtual void evf235();
    virtual void evf236();
    virtual void evf237();
    virtual void evf238();
    virtual void evf239();
    virtual void evf240();
    virtual void evf241();
    virtual void evf242();
    virtual void evf243();
    virtual void evf244();
    virtual void evf245();
    virtual void evf246();
    virtual void evf247();
    virtual void evf248();
    virtual void evf249();
    virtual void evf250();
    virtual void evf251();
    virtual void evf252();
    virtual void evf253();
    virtual void evf254();
    virtual void evf255();
    virtual void evf256();
    virtual void evf257();
    virtual void evf258();
    virtual void evf259();
    virtual void evf260();
    virtual void evf261();
    virtual void evf262();
    virtual void evf263();
    virtual void evf264();
    virtual void evf265();
    virtual void evf266();
    virtual void evf267();
    virtual void evf268();
    virtual void evf269();
    virtual void evf270();
    virtual void evf271();
    virtual void evf272();
    virtual void evf273();
    virtual void evf274();
    virtual void evf275();
    virtual void evf276();
    virtual void evf277();
    virtual void evf278();
    virtual void evf279();
    virtual void evf280();
    virtual void evf281();
    virtual void evf282();
    virtual void evf283();
    virtual void evf284();
    virtual void evf285();
    virtual void evf286();
    virtual void evf287();
    virtual void evf288();
    virtual void evf289();
    virtual void evf290();
    virtual void evf291();
    virtual void evf292();
    virtual void evf293();
    virtual void evf294();
    virtual void evf295();
    virtual void evf296();
    virtual void evf297();
    virtual void evf298();
    virtual void evf299();
    virtual void evf300();
    virtual void evf301();
    virtual void evf302();
    virtual void evf303();
    virtual void evf304();
    virtual void evf305();
    virtual void evf306();
    virtual void evf307();
    virtual void evf308();
    virtual void evf309();
    virtual void evf310();
    virtual void evf311();
    virtual void evf312();
    virtual void evf313();
    virtual void evf314();
    virtual void evf315();
    virtual void evf316();
    virtual void evf317();
    virtual void evf318();
    virtual void evf319();
    virtual void evf320();
    virtual void evf321();
    virtual void evf322();
    virtual void evf323();
    virtual void evf324();
    virtual void evf325();
    virtual void evf326();
    virtual void evf327();
    virtual void evf328();
    virtual void evf329();
    virtual void evf330();
    virtual void evf331();
    virtual long Enemy_IsFlyableDash();
};

void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* r);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
extern char lbl_1_bss_E88[];
class RS2_TutorialManager_libs { public: object RS2_TutorialManager_GetDummyToParry(); };
class RS2_Weapon_libs {
public:
    long Weapon_GetBulletPerMagazine();
    long Weapon_GetCurrentBulletInMagazine();
    long Weapon_GetNbBullet();
};
class RS2_Hud_libs { public: void Hud_GunIsEmpty(); void Hud_OpenWeaponPanel(); };
#define UNIV_SCR(off) ((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + (off)))
float TIME_RealGet_C();
float TIME_GetDT_C();
float SlowMotion_GetRealDT(SCR* scr, object o);
long OBJ_GetModifier(SCR* scr, object a, object b, unsigned long k);
extern unsigned long lbl_1_bss_EA8;
struct ObjFromHandle : object { ObjFromHandle(void* h) { m_handle = h; } };
class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    virtual ~RS2_Action_Template_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    virtual long Action_GetInterruptingAction(long);
    void Action_ResetStackedAction();
};
#define PC_FLD(type, p, off) (*(type*)((char*)(p) + (off)))
#define IVL(off) PC_FLD(long, m_initVars, off)
#define IVF(off) PC_FLD(float, m_initVars, off)
#define ACT_NATIVE() ((RS2_Action_Template_libs*)SCR_go_GetNativeObject((SCR*)IVL(0xdc)))
#define UNIV_SCR(off) ((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + (off)))
#define PAWN_P() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e6c)))
#define PAWN_B() ((RS2_Pawn_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e6c)))
#define EMGR() ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e7c)))
#define INVMGR() ((RS2_InventoryManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e8c)))
#define INPUTMGR() ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)IVL(0x3c)))
#define ACT_LOAD() (IVL(0xdc) = *(long*)((char*)m_initVars + 0xec + IVL(0xe0) * 4))
struct MTH_tt_Matrix44;
struct Root;

// Generated by tools/classgen.py RS2_PlayerController_libs: chain SCR2CPP_BaseModel -> RS2_PlayerController_libs
// Virtual functions are in original vtable order. Members m_vars/m_initVars/m_staticVars
// and other constructor-stored fields are placed at their real offsets; the char m_pad
// arrays are unknown members: split them into real fields as you discover them.

class RS2_PlayerController_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x2C];   // unknown members up to 0x44
    // own part ends at 0x44 (virtual Root starts there in a standalone object)
    RS2_PlayerController_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_PlayerController_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    // non-virtual members (from the original symbols; return types inferred, check them)
    void Debug_DrawLine(vector, vector, unsigned long, long);
    void PC_ActivateWMPSlashAlgo();
    void PC_ActivateWMPWaitAlgo();
    void PC_ActivateWiiPlay(long);
    long PC_AddIn0(long);
    long PC_AddIn1(long);
    long PC_AddIn2(long);
    long PC_AddRemoveWeapons_CB(ViD_tt_Stock_&);
    void PC_ApplyPointerAttraction(vector);
    void PC_AttackStart();
    void PC_AutoSwitchToGun();
    void PC_CalcSlashDirection();
    void PC_CameraBlockingBlock(long, float);
    void PC_CameraBlockingReset();
    void PC_CancelSynchro();
    void PC_CheckIdleContexts();
    void PC_CheckInterruptingStates();
    void PC_CheckNormalStates();
    vector PC_Compute2DProjectionPanAndRoll();
    void PC_ComputeMovement();
    vector PC_ComputePointedDirection(vector);
    long PC_Context_Add(long);
    long PC_Context_GetIdle();
    long PC_Context_GetTransition(long);
    long PC_Context_HasCtx(long);
    void PC_Context_Init();
    long PC_Context_Remove(long);
    long PC_Debug_DisplayArms();
    long PC_Debug_DisplayHUD();
    long PC_Debug_GetAnimArms();
    float PC_Debug_GetCameraFOV();
    float PC_Debug_GetCameraHeigth();
    long PC_Debug_GetCanDodge();
    long PC_Debug_GetWMPFake();
    long PC_Debug_IsCameraDebugging();
    long PC_Debug_IsFlying();
    void PC_Debug_SetAnimArms(long);
    void PC_Debug_SetCameraDebugging(long);
    void PC_Debug_SetCameraFOV(float);
    void PC_Debug_SetCameraHeight(float);
    void PC_Debug_SetCanDodge(long);
    void PC_Debug_SetDisplayArms(long);
    void PC_Debug_SetDisplayHUD(long);
    void PC_Debug_SetFlying(long);
    void PC_Debug_SetWMPFake(long);
    void PC_Die(long);
    void PC_DisableSwordCursor();
    void PC_DisplayCameraDebugMenu();
    void PC_DisplayDebugMenu();
    void PC_DisplayFinishKillableTarget(object, object);
    void PC_DisplayGunDebug();
    void PC_DisplayHUD();
    void PC_DisplayLockTarget(object, object);
    void PC_DisplayPickUpKatanaFX(long);
    long PC_DisplayPointer(ViD_tt_Stock_&);
    void PC_DisplayPrelockTarget(object, object);
    void PC_DisplayShootAssistDebug();
    void PC_DisplayWiimotePositions();
    void PC_EnableSwordCursor();
    void PC_EnableWMPFake(long);
    void PC_ExitIngredientRequested(long);
    long PC_FirstInit(ViD_tt_Stock_&);
    void PC_ForceGuardBroken();
    void PC_GeeaAffLock(object, object, float, float, vector);
    long PC_Get3CMode();
    vector PC_GetAcceleration(long);
    long PC_GetAction();
    object PC_GetActionnableObj();
    vector PC_GetAimedDirection();
    void PC_GetAndDisplayCursor0();
    long PC_GetBashDoorMdf();
    object PC_GetBashDoor();
    long PC_GetCameraSensibility();
    long PC_GetCamera();
    long PC_GetContextualState();
    vector PC_GetCrosshairPos();
    float PC_GetCurActionTimer();
    long PC_GetCurrentGroundGmatId();
    long PC_GetCurrentHiddenMoveID();
    long PC_GetCurrentHiddenMoveOffset();
    long PC_GetCurrentInputDevice();
    long PC_GetCurrentSpecificDodgeAction();
    float PC_GetCursorXAngle(vector);
    float PC_GetCursorYAngle(vector);
    long PC_GetDashAbility();
    long PC_GetFinishKillAbility();
    object PC_GetFinishKillTarget();
    long PC_GetFixedCamera();
    long PC_GetGunSelectionRequest();
    long PC_GetHiddenMoveAvailable(long, long);
    long PC_GetHiddenMoveFromContext(long, long, long);
    long PC_GetHiddenMoveOffset(long, long);
    long PC_GetInput();
    object PC_GetInteractionTarget();
    long PC_GetInvincibility();
    long PC_GetLastAction();
    object PC_GetLockedTarget();
    long PC_GetMoveAbility();
    object PC_GetNearActionnable();
    object PC_GetNearCrossDoor();
    object PC_GetNearDoorDevice();
    long PC_GetNearIngredient();
    long PC_GetNunchukDirection();
    long PC_GetParryAbility();
    long PC_GetPawnMdf();
    vector PC_GetPawnMovement();
    object PC_GetPawnObj();
    float PC_GetPlayerBackwardSpeed();
    float PC_GetPlayerForwardSpeed();
    long PC_GetPlayerIndex();
    float PC_GetPlayerMaxSpeed();
    float PC_GetPlayerStrafeSpeed();
    object PC_GetPointedTarget();
    float PC_GetPointingZonePenetretationFactor();
    float PC_GetPowerAngle();
    long PC_GetPowersAuthorised();
    object PC_GetPrelockTarget();
    long PC_GetScriptedActionID();
    long PC_GetShootAbilityInTutorial();
    long PC_GetShootAbility();
    float PC_GetSignalInvalidTimeMax();
    float PC_GetSignalInvalidTime();
    float PC_GetSignalValidTime();
    long PC_GetSlashAbility();
    vector PC_GetSlashDirection();
    float PC_GetSlashPowerIntensity();
    long PC_GetSlashPower();
    object PC_GetSnapObject();
    long PC_GetSpecialMoveAbility();
    long PC_GetStackedAction();
    long PC_GetStackedDashAction();
    float PC_GetSynchroCursor();
    object PC_GetSynchroObject();
    vector PC_GetSynchroPos();
    vector PC_GetSynchroSight();
    long PC_GetSynchronizationType();
    long PC_GetTargettingManager();
    vector PC_GetWMPAnglesXYZ(long);
    vector PC_GetWMPAnglesXZY(long);
    vector PC_GetWMPAnglesYXZ(long);
    vector PC_GetWMPAngles(long);
    MTH_tt_Matrix44 PC_GetWMPOrientation(long);
    vector PC_GetWMPSpeeds();
    long PC_GetWaitGunHammered();
    float PC_GetWalkCoef();
    long PC_GetWalkthroughLevel();
    float PC_GetWeaponBlendFactor();
    long PC_HasActionJustChanged();
    long PC_HasCurrentAttackImpacted();
    void PC_HideCrosshair(long);
    void PC_InTutorialFnFSet(long);
    void PC_InitHiddenMoves();
    long PC_IsActionnableTargetValid();
    long PC_IsAnyGunAvalaible();
    long PC_IsDashingInAir();
    long PC_IsEnemyCurrentlyFKAble();
    long PC_IsGodMode();
    long PC_IsGuardBreaked();
    long PC_IsHiddenCrosshair();
    long PC_IsHiddenMoveEntryAction(long);
    long PC_IsHitGiven();
    long PC_IsInCombo();
    long PC_IsInRelockEntryAction();
    long PC_IsIngredientRunnning();
    long PC_IsIngredientTargetValid();
    long PC_IsLockIngredient();
    long PC_IsLocked();
    long PC_IsMenuDebugDisplayed();
    long PC_IsPlayerInKnockback();
    long PC_IsPlayerSpammingCounter();
    long PC_IsPlayerSpammingSlash();
    long PC_IsPointerValid();
    long PC_IsShotgun2Handed();
    long PC_IsStickLocked();
    long PC_IsSynchroFinished();
    long PC_IsWMPActive();
    long PC_IsWMPAnimSlashActivated();
    long PC_IsWMPFaked();
    long PC_IsWMPSwordIdleActivated();
    long PC_IsWiiPlay();
    void PC_KatCurReset();
    void PC_KillPlayer();
    long PC_LastInit(ViD_tt_Stock_&);
    void PC_LaunchFinishKill(long);
    void PC_LaunchRumble(float, float);
    void PC_LaunchScriptedAction(long);
    void PC_LockStick(long);
    long PC_MagmaCallback(ViD_tt_Stock_&);
    void PC_NotInJump();
    void PC_NotifyFFTargetting(long);
    void PC_NotifyFallClimb(long);
    void PC_NotifyHit(long, object);
    void PC_NotifyNearActionnable(object, long);
    void PC_NotifyNearCrossDoor(object, long);
    void PC_NotifyNearDoorDevice(object);
    void PC_NotifyNearIngredient(object);
    void PC_NotifyNotNearActionnable(object);
    void PC_NotifyNotNearDoorDevice(object);
    void PC_NotifyObstacle(long, long);
    void PC_NotifyOffscreenRelockSuccess();
    void PC_NotifyPowerLaunched(long);
    void PC_NotifyWMPRecalibration();
    void PC_PawnGotHit();
    void PC_PawnSlashParried();
    long PC_PickUpGun_CB(ViD_tt_Stock_&);
    void PC_PickUpGun(long);
    long PC_PickUpKatana_CB(ViD_tt_Stock_&);
    void PC_PlayLockSound();
    void PC_PowerChargeToFnFReset();
    void PC_RegisterFinishKillManager(object);
    long PC_RemoveFrom0(long);
    long PC_RemoveFrom1(long);
    long PC_RemoveFrom2(long);
    void PC_ResetComboCounter();
    void PC_ResetSpamSlash();
    void PC_ResetSynchro();
    void PC_Reset();
    void PC_Set3CMode(long);
    void PC_SetCameraSensibility(long);
    void PC_SetDashAbility(long);
    void PC_SetDisplayMoneyHud(long);
    void PC_SetFightingTurrets(long);
    void PC_SetFinishKillAbility(long);
    void PC_SetFixedCamera(long);
    void PC_SetGodMode(long);
    void PC_SetHUDDisplayLife(long);
    void PC_SetIngredientRunnning(long);
    void PC_SetInvincibility(long);
    void PC_SetLockIngredient(long);
    void PC_SetMenuCursor(long);
    void PC_SetMoveAbility(long);
    void PC_SetParryAbility(long);
    void PC_SetPlayerActive(long);
    void PC_SetPlayerKnockback(long);
    void PC_SetShootAbilityInTuTorial(long);
    void PC_SetShootAbility(long);
    void PC_SetShotgun2Handed(long);
    void PC_SetSlashAbility(long);
    void PC_SetSpecialMoveAbility(long);
    void PC_SetWaitGunHammered(long);
    long PC_SetupAdvancedPowers_CB(ViD_tt_Stock_&);
    long PC_SetupPowers_CB(ViD_tt_Stock_&);
    long PC_SpecMove_Authorised();
    void PC_StackLockedTarget();
    void PC_StartSynchro(float, object, vector, vector, long, long, long, long, long);
    void PC_StopSynchro();
    void PC_StoreWiimotePositions();
    void PC_TriggerLock_Forced(object);
    void PC_UnregisterNearCrossDoor(object);
    void PC_UnregisterNearIngredient(object);
    void PC_UpdateActions();
    void PC_UpdateCamPosAndSight();
    void PC_UpdateIngredient();
    void PC_UpdateInputs();
    void PC_UpdateLock();
    void PC_UpdateSpamSlash();
    void PC_UpdateSynchro();
    void PC_UpdateTargetting();
    long PC_bStillInParry();
    long PlayerController_ActionsFunctions_Init(SCR*);
    static void PlayerController_ActionsFunctions_StaticInit();
    long PlayerController_Callbacks_Init(SCR*);
    static void PlayerController_Callbacks_StaticInit();
    long PlayerController_CameraFunctions_Init(SCR*);
    static void PlayerController_CameraFunctions_StaticInit();
    long PlayerController_Contexts_Init(SCR*);
    static void PlayerController_Contexts_StaticInit();
    long PlayerController_InputsFunctions_Init(SCR*);
    static void PlayerController_InputsFunctions_StaticInit();
    long PlayerController_OtherFunctions_Init(SCR*);
    static void PlayerController_OtherFunctions_StaticInit();
    long PlayerController_PawnFunctions_Init(SCR*);
    static void PlayerController_PawnFunctions_StaticInit();
    long PlayerController_Public_Init(SCR*);
    static void PlayerController_Public_StaticInit();
    long PlayerController_RTCFunctions_Init(SCR*);
    static void PlayerController_RTCFunctions_StaticInit();
    long PlayerController_SetterGetterFunctions_Init(SCR*);
    static void PlayerController_SetterGetterFunctions_StaticInit();
    long PlayerController_TargetsFunctions_Init(SCR*);
    static void PlayerController_TargetsFunctions_StaticInit();
    long TExec_ForceLookAtTarget(ViD_tt_Stock_&);
    long TExec_LaunchRumble(ViD_tt_Stock_&);
    long TExec_RTC_CameraBlock(ViD_tt_Stock_&);
    long TExec_SetDashAbility(ViD_tt_Stock_&);
    long TExec_SetMagnumInfiniteAmmoArea(ViD_tt_Stock_&);
    long TExec_SetPlayerActive(ViD_tt_Stock_&);
    long TExec_SetPlayerWalkthroughLevel(ViD_tt_Stock_&);
    long TExec_TeleportLoadAndWalkthrough(ViD_tt_Stock_&);
    static long TRIGGER_PC_AddRemoveWeapons_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_DisplayPointer(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_MagmaCallback(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_PickUpGun_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_PickUpKatana_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_SetupAdvancedPowers_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_SetupPowers_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ForceLookAtTarget(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_LaunchRumble(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_RTC_CameraBlock(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetDashAbility(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetMagnumInfiniteAmmoArea(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetPlayerActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetPlayerWalkthroughLevel(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_TeleportLoadAndWalkthrough(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_HasAmmo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsLocked(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_ObjectIsPointed(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_PlayerIsSpamming(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_PlayerWalkthroughLevel(void*, ViD_tt_Stock_&);
    long TTest_HasAmmo(ViD_tt_Stock_&);
    long TTest_IsLocked(ViD_tt_Stock_&);
    long TTest_ObjectIsPointed(ViD_tt_Stock_&);
    long TTest_PlayerIsSpamming(ViD_tt_Stock_&);
    long TTest_PlayerWalkthroughLevel(ViD_tt_Stock_&);
};


void RS2_PlayerController_libs::PC_NotifyOffscreenRelockSuccess() {
    SCR2CPP_Context ctx(m_scr);
}

// NONMATCHING: 98.4% loop index kept in the wrong register (r4 instead of r3)
void RS2_PlayerController_libs::PC_ResetSpamSlash() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i != 12; i += 4) {
        *(float*)((char*)m_initVars + 0x6b0 + i) = 0.0f;
    }
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_ResetPlayerSlashSpam();
}

void RS2_PlayerController_libs::PC_UpdateSpamSlash() {
    SCR2CPP_Context ctx(m_scr);
    long o = 8;
    for (long n = 2; n > 0; n--) {
        char* p = (char*)m_initVars + o;
        *(float*)(p + 0x6b0) = *(float*)(p + 0x6ac);
        o -= 4;
    }
    PC_FLD(float, m_initVars, 0x6b0) = TIME_Get_C();
}

void RS2_PlayerController_libs::PC_AttackStart() {
    SCR2CPP_Context ctx(m_scr);
    PC_FLD(long, m_initVars, 0x290) = 0;
    PC_UpdateSpamSlash();
}

long RS2_PlayerController_libs::PC_IsPlayerSpammingSlash() {
    SCR2CPP_Context ctx(m_scr);
    float d = TIME_Get_C() - PC_FLD(float, m_initVars, 0x6b8);
    if (d > 1.0f) { return 0; }
    return 1;
}

void RS2_PlayerController_libs::PC_SetInvincibility(long v) {
    SCR2CPP_Context ctx(m_scr);
    PC_FLD(long, m_initVars, 0x294) = v;
}

long RS2_PlayerController_libs::PC_GetInvincibility() {
    SCR2CPP_Context ctx(m_scr);
    return PC_FLD(long, m_initVars, 0x294);
}

long RS2_PlayerController_libs::PC_IsPlayerSpammingCounter() {
    SCR2CPP_Context ctx(m_scr);
    float d = PC_FLD(float, m_initVars, 0x6a4) - PC_FLD(float, m_initVars, 0x6ac);
    if (d > 0.5f) { return 0; }
    return 1;
}

long RS2_PlayerController_libs::PC_SpecMove_Authorised() {
    SCR2CPP_Context ctx(m_scr);
    if (PC_FLD(long, m_initVars, 0xe0) == 0x1e) {
        object lt = PC_GetLockedTarget();
        if (lt.m_handle == 0) {
            if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                    (SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_ParadeSlashAuthorised() != 0) {
                goto R1;
            }
        }
        return 0;
    }
R1:
    return 1;
}
void RS2_PlayerController_libs::PC_UpdateActions() {
    SCR2CPP_Context ctx(m_scr);
    long r31;
    IVL(0xe8) = 0;
    IVL(0xd8) = 0;
    if (IVL(0x3c) != 0) {
        r31 = IVL(0x278);
        PC_CheckInterruptingStates();
        PC_CheckIdleContexts();
        if (IVL(0x3d4) == -1) {
            PC_CheckNormalStates();
        }
        if (IVL(0x3d4) != -1) {
            if (ACT_NATIVE()->Action_GetInterruptingAction(IVL(0x3d4)) == -2) {
                IVL(0x3d4) = -1;
            }
        }
        if (IVL(0x3d4) != -1) {
            IVF(0x634) = 0.0f;
            long r = ACT_NATIVE()->Action_GetInterruptingAction(IVL(0x3d4));
            IVL(0xe4) = IVL(0xe0);
            IVL(0xe0) = r;
            IVL(0xe8) = 1;
            ACT_NATIVE()->Action_ResetStackedAction();
            ACT_NATIVE()->Action_GetNextState();
            ACT_LOAD();
            ACT_NATIVE()->Action_OnEnter();
            goto END_;
        }
        if (ACT_NATIVE()->Action_bUpdate() == 0) {
            IVL(0xe4) = IVL(0xe0);
            IVL(0xe8) = 1;
            IVL(0xe0) = ACT_NATIVE()->Action_GetNextState();
            if (IVL(0xe0) == -1) {
                DBG_TraceString_C(m_scr, 0, "problem in state engine of PC (m_iIdCurAction == -1)");
                DBG_TraceEOL_C(m_scr, 0);
                IVL(0xe0) = 0;
            }
            if (IVL(0xe0) == 0) {
                IVL(0xe0) = PC_Context_GetIdle();
            }
            if (IVL(0xe0) != 1) {
                IVF(0x634) = 0.0f;
            }
            ACT_LOAD();
            ACT_NATIVE()->Action_OnEnter();
            goto END_;
        }
        {
            long s = IVL(0xe0);
            if (s == 0x1f || s == 1 || s == 0 || s == 0x1e || s == 0x12) {
                long idle = PC_Context_GetIdle();
                if (IVL(0xe0) != idle) {
                    IVL(0xe4) = IVL(0xe0);
                    IVL(0xe0) = ACT_NATIVE()->Action_GetNextState();
                    IVL(0xe0) = idle;
                    ACT_LOAD();
                    ACT_NATIVE()->Action_OnEnter();
                }
                goto END_;
            }
            if (s != 0x29) {
                goto END_;
            }
            if (((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)IVL(0x3c)))->InputManager_DefenseStartDetected() == 0) {
                goto END_;
            }
            if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                    (SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsKatanaActivated() == 0) {
                goto END_;
            }
            IVL(0xe4) = IVL(0xe0);
            ACT_NATIVE()->Action_GetNextState();
            IVL(0xe0) = 0x1e;
            ACT_LOAD();
            ACT_NATIVE()->Action_OnEnter();
        }
END_:
        if (r31 == 0 && IVL(0x278) != 0) {
            IVL(0x278) = 1;
        } else {
            IVL(0x278) = 0;
        }
    }
}
// NONMATCHING: 100% (stack slots of two argument temporaries differ by 4)
void RS2_PlayerController_libs::PC_CheckInterruptingStates() {
    SCR2CPP_Context ctx(m_scr);
    IVL(0x3d4) = -1;
    if (IVL(0x44) != 0) {
        IVL(0x3d4) = PC_Context_GetTransition(0x1e);
        IVL(0x44) = 0;
        return;
    }
    if (IVL(0x278) == 0) goto AC8C;
    if (IVL(0x294) != 0) {
        object o1 = PAWN_P()->PawnPlr_GetLastDamageInstigator();
        EMGR()->EnemyManager_OS_NotifyAction(o1, 0x14);
        goto AC8C;
    }
    if (INPUTMGR()->InputManager_DefenseDetected() == 0) {
        IVL(0x424) = 0;
    } else if (PAWN_P()->PawnPlr_IsAbleToParryAttack() == 0) {
        IVL(0x424) = 1;
    }
    if (PC_GetSlashAbility() == 0) goto A9B8;
    if (INPUTMGR()->InputManager_DefenseDetected() == 0) goto A9B8;
    if (IVL(0x424) != 0) goto A9B8;
    if (EMGR()->EnemyManager_IsTargetToParry(PAWN_B()->Pawn_GetLastDamageInstigator()) != 0) goto A9B8;
    IVL(0x3d4) = PC_Context_GetTransition(0xe);
    goto AAEC;
A9B8:
    {
        if (EMGR()->EnemyManager_IsTargetToParry(PAWN_B()->Pawn_GetLastDamageInstigator()) != 0) {
            IVL(0x424) = 1;
        }
    }
    {
        float ldr = PAWN_P()->PawnPlr_GetLastDamageRecorded();
        float hp = PAWN_P()->PawnPlr_GetHealth();
        if (hp - ldr <= 0.0f) {
            if (INVMGR()->InventoryManager_GetExtraLifeUpgradeLvl() <= 0) {
                IVL(0x3d4) = PC_Context_GetTransition(0x1e);
            } else {
                IVL(0x3d4) = PC_Context_GetTransition(0x2b);
            }
        } else {
            long combo = PAWN_P()->PawnPlr_GetLastDamageComboId();
            if (combo != -1) {
                PAWN_P()->PawnPlr_ActionImpact();
                IVL(0x3d4) = PC_Context_GetTransition(0x1d);
            } else {
                IVL(0x3d4) = PC_Context_GetTransition(0xc);
            }
        }
    }
AAEC:
    if (IVL(0x3d4) != -1) {
        if (ACT_NATIVE()->Action_GetInterruptingAction(IVL(0x3d4)) == 0x1d) {
            if (PAWN_P()->PawnPlr_GetLastDamagePowerRecorded() == 0) {
                IVL(0x3d4) = -1;
                PAWN_P()->PawnPlr_ActionImpact();
            }
        }
    }
    if (IVL(0x3d4) != -1) {
        if (ACT_NATIVE()->Action_GetInterruptingAction(IVL(0x3d4)) == 0x22) {
            if (PAWN_P()->PawnPlr_GetLastDamagePowerParriedRecorded() == 0) {
                IVL(0x3d4) = -1;
                PAWN_P()->PawnPlr_Sfx_Parry();
                long dt = PAWN_P()->PawnPlr_GetLastDamageTypeRecorded();
                object o = PAWN_P()->PawnPlr_GetLastDamageInstigator();
                if (dt == 1 || dt == 5) {
                    object c = o;
                    EMGR()->EnemyManager_OS_NotifyAction(c, 0xc);
                    goto AC8C;
                }
                if (dt == 2) {
                    object c = o;
                    EMGR()->EnemyManager_OS_NotifyAction(c, 0xf);
                    goto AC8C;
                }
                {
                    object c = o;
                    EMGR()->EnemyManager_OS_NotifyAction(c, 0x13);
                }
            }
        }
    }
AC8C:
    if (INPUTMGR()->InputManager_DefenseStartDetected() != 0) {
        IVL(0x424) = 0;
        IVL(0x6a0) = 0;
    }
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)lbl_1_bss_EA0, 0, 0);
        long r0 = 0;
        if (m != 0) r0 = MDF_IsApply_C(m);
        if (r0 != 0) goto AE70;
        if (PAWN_P()->PawnPlr_IsCombatModeActive() != 0) {
            if (IVL(0xc38) == 0) goto AE70;
        }
    }
    if (INPUTMGR()->InputManager_ContextualDetected() == 0) {
        if (IVL(0xe0) != 0x13) goto AE70;
        if (PAWN_P()->PawnPlr_GetDodgeDir() != 2) goto AE70;
    }
    if (IVL(0x5cc) == 0) goto AE24;
    if (PAWN_P()->PawnPlr_PawnSeesObstacle() == 0) goto AE24;
    {
        object lt = PC_GetLockedTarget();
        if (lt.m_handle != 0) goto AE24;
    }
    if (PAWN_P()->PawnPlr_GetCrossing() != 0) goto AE24;
    if (IVL(0x5d4) == 0) goto ADFC;
    if (PC_IsSynchroFinished() == 0) goto ADFC;
    IVL(0x3d4) = PC_Context_GetTransition(0xa);
    IVL(0x2ac) = 2;
    goto AE70;
ADFC:
    if (IVL(0x5d4) != 0) goto AE70;
    IVL(0x3d4) = PC_Context_GetTransition(0x10);
    goto AE70;
AE24:
    if (IVL(0xc38) != 0) goto AE70;
    if (IVL(0x450) == 0) goto AE70;
    if (PAWN_P()->PawnPlr_GetCrossing() != 0) goto AE70;
    IVL(0x3d4) = PC_Context_GetTransition(0x29);
AE70:
    if (INPUTMGR()->InputManager_ContextualDetected() != 0) goto AEB4;
    if (IVL(0xe0) != 0x13) goto AF0C;
    if (PAWN_P()->PawnPlr_GetDodgeDir() != 2) goto AF0C;
AEB4:
    if (IVL(0x444) == 0) goto AEE8;
    if (IVL(0x448) == 0) goto AEE8;
    IVL(0x3d4) = PC_Context_GetTransition(0x1f);
    goto AF0C;
AEE8:
    if (*(long*)((char*)m_vars + 4) == 0) goto AF0C;
    IVL(0x3d4) = PC_Context_GetTransition(0x2a);
AF0C:
    if (IVL(0x620) == 0) goto AF38;
    IVL(0x620) = 0;
    IVL(0x3d4) = PC_Context_GetTransition(0x2c);
AF38:
    if (IVL(0x3d4) != -1) goto B08C;
    if (IVL(0x454) == 0) goto B08C;
    if (IVL(0x610) != 0) goto AF8C;
    if (((SCR2CPP_BaseModel*)SCR_go_GetNativeObject((SCR*)IVL(0x454)))->Cast_Ingredient_LIB()->LibIngredient_IsAutoSnapNeeded() != 0) goto B004;
AF8C:
    if (((SCR2CPP_BaseModel*)SCR_go_GetNativeObject((SCR*)IVL(0x454)))->Cast_Ingredient_LIB()->LibIngredient_IsManualSnapAllowed() == 0) goto AFD8;
    if (INPUTMGR()->InputManager_ContextualDetected() != 0) goto B004;
AFD8:
    if (IVL(0xe0) != 0x13) goto B08C;
    if (PAWN_P()->PawnPlr_GetDodgeDir() != 2) goto B08C;
B004:
    if (IVL(0x454) == 0) goto B08C;
    if (SCR_HasLib_C((SCR*)IVL(0x454), lbl_1_bss_E98) == 0) goto B08C;
    if (((SCR2CPP_BaseModel*)SCR_go_GetNativeObject((SCR*)IVL(0x454)))->Cast_Ingredient_LIB()->LibIngredient_IsComplete() != 0) goto B08C;
    {
        ACT_NATIVE()->Action_NotifyNewAction(PC_Context_GetTransition(0x1b));
    }
B08C:
    ;
}
// NONMATCHING: 99.6% stack slots of the block-scoped lock targets differ
void RS2_PlayerController_libs::PC_CheckIdleContexts() {
    SCR2CPP_Context ctx(m_scr);
    long fight;
    long flag;
    long gun;
    if (IVL(0xe0) == 0x25 || IVL(0xe0) == 0xa) return;
    if (IVF(0xc30) >= 0.0f) {
        float dt = TIME_GetDT_C();
        IVF(0xc30) = IVF(0xc30) - dt;
    } else {
        IVF(0xc30) = -1.0f;
    }
    if (IVF(0xc34) >= 0.0f) {
        float dt = TIME_GetDT_C();
        IVF(0xc34) = IVF(0xc34) - dt;
    } else {
        IVF(0xc34) = -1.0f;
    }
    if (PC_GetSlashAbility() == 0) goto B620;
    if (PC_Context_GetTransition(9) != 9) goto B20C;
    if (INPUTMGR()->InputManager_DefenseDetected() == 0) goto B20C;
    if (IVL(0x6a0) != 0) goto B20C;
    if (IVL(0x448) != 0) goto B20C;
    if (!(IVF(0x414) <= 0.0f)) goto B20C;
    PC_Context_Add(4);
    PC_Context_Remove(6);
    goto B218;
B20C:
    PC_Context_Remove(4);
B218:
    if (PC_Context_GetTransition(5) != 5) goto B2A8;
    if (INPUTMGR()->InputManager_PowerChargeDetected() == 0) goto B2A8;
    if (PC_GetPowersAuthorised() == 0) goto B2A8;
    if (!(IVF(0x410) <= 0.0f)) goto B2A8;
    PC_Context_Add(5);
    PC_Context_Remove(6);
    IVL(0x3fc) = 0;
    IVF(0x414) = 0.3f;
    goto B2F8;
B2A8:
    {
        float rdt = SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
        IVF(0x414) = IVF(0x414) - rdt;
    }
    if (IVF(0x414) <= 0.0f) PC_Context_Remove(5);
B2F8:
    fight = EMGR()->EnemyManager_IsFightingInProgress();
    if (IVL(0x30) != 1) goto B400;
    if (PC_Context_GetTransition(1) != 1) goto B3BC;
    {
        object lt = PC_GetLockedTarget();
        if (lt.m_handle != 0) {
            if (PAWN_P()->PawnPlr_IsGunDisplayed() == 0) goto B388;
        }
    }
B368:
    if (fight != 0) goto B3BC;
    if (INPUTMGR()->InputManager_EnterLockDetected() == 0) goto B3BC;
B388:
    if (PC_Context_Add(1) != 0) {
        IVF(0xc30) = 1.5f;
    }
    PC_Context_Remove(6);
    goto B63C;
B3BC:
    if (EMGR()->EnemyManager_IsFightingInProgress() != 0) goto B63C;
    if (!(IVF(0xc30) < 0.0f)) goto B63C;
    PC_Context_Remove(1);
    goto B63C;
B400:
    if (IVL(0x30) != 0) goto B514;
    flag = 0;
    {
        object lt = PC_GetLockedTarget();
        if (lt.m_handle != 0) {
            if (OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), lt, lbl_1_bss_EA8) != 0) {
                flag = 1;
            }
        }
    }
    if (PC_Context_GetTransition(1) != 1) goto B4EC;
    if (fight == 0) goto B490;
    if (PAWN_P()->PawnPlr_IsGunDisplayed() == 0) goto B4B0;
B490:
    if (INPUTMGR()->InputManager_ManualLockDetected() == 0) {
        if (flag == 0) goto B4EC;
    }
B4B0:
    if (PC_Context_Add(1) != 0) {
        IVF(0xc30) = 1.5f;
    }
    if (fight != 0) goto B63C;
    PC_Context_Remove(6);
    goto B63C;
B4EC:
    if (!(IVF(0xc30) < 0.0f)) goto B63C;
    PC_Context_Remove(1);
    goto B63C;
B514:
    if (IVL(0x30) != 2) goto B63C;
    if (PC_Context_GetTransition(1) != 1) goto B5DC;
    {
        object lt = PC_GetLockedTarget();
        if (lt.m_handle != 0) goto B550;
    }
    if (fight == 0) goto B57C;
B550:
    if (PAWN_P()->PawnPlr_IsGunDisplayed() == 0) goto B59C;
    if (IVL(0x60) != 0) goto B59C;
B57C:
    if (fight != 0) goto B5DC;
    if (INPUTMGR()->InputManager_EnterLockDetected() == 0) goto B5DC;
B59C:
    IVL(0x60) = 0;
    if (PC_Context_Add(1) != 0) {
        IVF(0xc30) = 1.5f;
    }
    PC_Context_Remove(6);
    goto B63C;
B5DC:
    if (EMGR()->EnemyManager_IsFightingInProgress() != 0) goto B63C;
    if (!(IVF(0xc30) < 0.0f)) goto B63C;
    PC_Context_Remove(1);
    goto B63C;
B620:
    if (IVF(0x414) > 0.0f) {
        IVF(0x414) = 0.0f;
    }
B63C:
    gun = PAWN_P()->PawnPlr_GetGun();
    if (PC_Context_GetTransition(0x22) != 0x22) goto B7A4;
    if (PC_IsAnyGunAvalaible() == 0) goto B7A4;
    if (IVL(0x3e4) == 0) goto B7A4;
    if (!(IVF(0x414) <= 0.0f)) goto B7A4;
    if (INPUTMGR()->InputManager_ShootStartDetected() != 0) goto B77C;
    if (INPUTMGR()->InputManager_AutoShootDetected() != 0) goto B77C;
    if (INPUTMGR()->InputManager_MagnumSelectDetected() != 0) goto B77C;
    if (INPUTMGR()->InputManager_AssaultRifleSelectDetected() != 0) goto B77C;
    if (INPUTMGR()->InputManager_ShotgunSelectDetected() != 0) goto B77C;
    if (INPUTMGR()->InputManager_WinchesterSelectDetected() != 0) goto B77C;
    if (INPUTMGR()->InputManager_ReloadDetected() == 0) goto B7A4;
    {
        long mp = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetBulletPerMagazine();
        if (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine() >= mp) goto B7A4;
    }
    if (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetNbBullet() == 0) goto B7A4;
B77C:
    if (PC_Context_Add(6) != 0) {
        IVF(0xc34) = 10.0f;
    }
    goto B7DC;
B7A4:
    if (PAWN_P()->PawnPlr_IsSwordDisplayed() != 0) goto B7D0;
    if (IVL(0xe0) != 6) goto B7DC;
B7D0:
    PC_Context_Remove(6);
B7DC:
    ;
}
extern char lbl_1_bss_E88[];
// NONMATCHING: 99.7% register allocation of transition temporaries differs
void RS2_PlayerController_libs::PC_CheckNormalStates() {
    char* e88 = lbl_1_bss_E88;
    SCR2CPP_Context ctx(m_scr);
    long a30, a29, gun, t26, tr, ha, fl;
    a30 = 0;
    a29 = 0;
    object lt = PC_GetLockedTarget();
    if (lt.m_handle != 0) {
        a30 = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), lt, *(unsigned long*)(e88 + 0x8));
        a29 = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), lt, *(unsigned long*)(e88 + 0x20));
    }
    gun = PAWN_P()->PawnPlr_GetGun();
    if (INPUTMGR()->InputManager_SlashDetected() == 0) goto L_B914;
    if (PC_GetSlashAbility() == 0) goto L_B914;
    tr = PC_Context_GetTransition(2);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C34C;
L_B914:
    if (INPUTMGR()->InputManager_StabDetected() == 0) goto L_BBC8;
    if (PC_GetSlashAbility() == 0) goto L_BBC8;
    IVL(0xd0) = INPUTMGR()->InputManager_GetSlashPower();
    t26 = -1;
    if (a30 == 0) goto L_B9B0;
    if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_IsFinishKillAvailable(-1) == 0) goto L_B9B0;
    if (PC_GetAction() == 0x12) goto L_B9B0;
    if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_GetCurrentStanceType() != 0) goto L_BA04;
    t26 = ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_GetCurrentStanceType();
    goto L_BA04;
L_B9B0:
    if (a29 == 0) goto L_BA04;
    if (((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)a29))->DummyTuto_IsFinishKillAvailable(-1) == 0) goto L_BA04;
    if (PC_GetAction() == 0x12) goto L_BA04;
    if (((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)a29))->DummyTuto_GetCurrentStanceType() != 0) goto L_BA04;
    t26 = ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)a29))->DummyTuto_GetCurrentStanceType();
L_BA04:
    tr = PC_Context_GetTransition(0x17);
    ha = PC_GetHiddenMoveAvailable(tr, -1);
    if (ha != -1) goto L_BA30;
    if (t26 == -1) goto L_BB94;
L_BA30:
    IVL(0x62c) = ha;
    IVL(0x630) = PC_GetHiddenMoveOffset(IVL(0x62c), 0x17);
    if (a30 == 0) goto L_BAB8;
    if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_IsFinishKillAvailable(IVL(0x62c)) == 0) goto L_BAB8;
    IVL(0x698) = (long)lt.m_handle;
    tr = PC_Context_GetTransition(0x15);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C34C;
L_BAB8:
    if (a29 == 0) goto L_BB1C;
    if (((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)a29))->DummyTuto_IsFinishKillAvailable(IVL(0x62c)) == 0) goto L_BB1C;
    IVL(0x698) = (long)lt.m_handle;
    tr = PC_Context_GetTransition(0x15);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C34C;
L_BB1C:
    if (IVL(0x62c) == -1) goto L_BB60;
    tr = PC_Context_GetTransition(0x16);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C34C;
L_BB60:
    tr = PC_Context_GetTransition(0x17);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C34C;
L_BB94:
    tr = PC_Context_GetTransition(0x17);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C34C;
L_BBC8:
    if (INPUTMGR()->InputManager_ShootStartDetected() == 0) goto L_BC68;
    if (IVL(0x3e0) == 0) goto L_BC68;
    if (IVL(0x3e4) == 0) goto L_BC68;
    if (PC_IsAnyGunAvalaible() == 0) goto L_BC68;
    if (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetNbBullet() != 0) goto L_BC68;
    if (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine() != 0) goto L_BC68;
    tr = PC_Context_GetTransition(3);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C34C;
L_BC68:
    if (INPUTMGR()->InputManager_ReloadDetected() == 0) goto L_BCB8;
    t26 = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetBulletPerMagazine();
    if (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine() >= t26) goto L_BCB8;
    if (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetNbBullet() != 0) goto L_BD1C;
L_BCB8:
    if (INPUTMGR()->InputManager_ShootStartDetected() == 0) goto L_BD50;
    if (IVL(0x3e0) == 0) goto L_BD50;
    if (IVL(0x3e4) == 0) goto L_BD50;
    if (PC_IsAnyGunAvalaible() == 0) goto L_BD50;
    if (((RS2_WeaponVT*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_IsReloadNeeded() == 0) goto L_BD50;
L_BD1C:
    tr = PC_Context_GetTransition(0x12);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C34C;
L_BD50:
    if (INPUTMGR()->InputManager_ReloadDetected() == 0) goto L_BE08;
    if (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetNbBullet() != 0) goto L_BE08;
    if (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine() != 0) goto L_BDC4;
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_GunIsEmpty();
    ((RS2_WeaponVT*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_Play_Sound(0xb);
    goto L_C34C;
L_BDC4:
    t26 = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetBulletPerMagazine();
    if (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine() >= t26) goto L_C34C;
    ((RS2_WeaponVT*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_Play_Sound(0xb);
    goto L_C34C;
L_BE08:
    if (INPUTMGR()->InputManager_ShootStartDetected() == 0) goto L_BFD0;
    if (IVL(0x3e0) == 0) goto L_BFD0;
    if (IVL(0x3e4) == 0) goto L_BFD0;
    if (PC_IsAnyGunAvalaible() == 0) goto L_BFD0;
    tr = PC_Context_GetTransition(3);
    ha = PC_GetHiddenMoveAvailable(tr, -1);
    if (ha == -1) goto L_BF90;
    IVL(0x62c) = ha;
    IVL(0x630) = PC_GetHiddenMoveOffset(IVL(0x62c), 3);
    if (a30 == 0) goto L_BEF8;
    if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_IsFinishKillAvailable(IVL(0x62c)) == 0) goto L_BEF8;
    IVL(0x698) = (long)lt.m_handle;
    tr = PC_Context_GetTransition(0x15);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C34C;
L_BEF8:
    if (a29 == 0) goto L_BF5C;
    if (((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)a29))->DummyTuto_IsFinishKillAvailable(IVL(0x62c)) == 0) goto L_BF5C;
    IVL(0x698) = (long)lt.m_handle;
    tr = PC_Context_GetTransition(0x15);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C34C;
L_BF5C:
    tr = PC_Context_GetTransition(0x16);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C34C;
L_BF90:
    tr = PC_Context_GetTransition(3);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    IVF(0x6d0) = TIME_RealGet_C();
    goto L_C34C;
L_BFD0:
    if (INPUTMGR()->InputManager_AutoShootDetected() == 0) goto L_C140;
    if (IVL(0x3e0) == 0) goto L_C140;
    if (IVL(0x3e4) == 0) goto L_C140;
    if (PC_IsAnyGunAvalaible() == 0) goto L_C140;
    if (((RS2_WeaponVT*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_IsReloadNeeded() != 0) goto L_C140;
    if (!(IVF(0x414) <= 0.0f)) goto L_C140;
    if ((unsigned long)gun != (unsigned long)PAWN_P()->PawnPlr_GetMagnumModifier()) goto L_C0FC;
    if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e6c)))->PawnPlr_IsSpecialPowerActivated(4) == 0) goto L_C0FC;
    if (IVL(0x3fc) == 0) goto L_C0FC;
    if (IVL(0x6c8) != 0) goto L_C0FC;
    if (!(TIME_RealGet_C() - IVF(0x6d0) > 1.0f)) goto L_C0FC;
    tr = PC_Context_GetTransition(0x25);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C12C;
L_C0FC:
    tr = PC_Context_GetTransition(0x11);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
L_C12C:
    IVF(0x6cc) = -1.0f;
    goto L_C34C;
L_C140:
    if (INPUTMGR()->InputManager_AutoShootDetected() == 0) goto L_C170;
    if (INPUTMGR()->InputManager_ShootStopDetected() == 0) goto L_C2F4;
L_C170:
    if (IVL(0x3e0) == 0) goto L_C2F4;
    if (IVL(0x3e4) == 0) goto L_C2F4;
    if (PC_IsAnyGunAvalaible() == 0) goto L_C2F4;
    if (gun == 0) goto L_C224;
    if (((RS2_WeaponVT*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_IsReloadNeeded() == 0) goto L_C224;
    if (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetNbBullet() == 0) goto L_C224;
    if (PAWN_P()->PawnPlr_IsGunDisplayed() == 0) goto L_C224;
    tr = PC_Context_GetTransition(0x12);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
L_C224:
    if ((unsigned long)gun != (unsigned long)PAWN_P()->PawnPlr_GetMagnumModifier()) goto L_C2B8;
    if (IVL(0x3fc) == 0) goto L_C2B8;
    if (IVL(0x6c8) == 0) goto L_C2B8;
    if (PAWN_P()->PawnPlr_IsSpecialPowerActivated(4) == 0) goto L_C2B8;
    tr = PC_Context_GetTransition(0x24);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    IVL(0x6c8) = 0;
L_C2B8:
    if (IVL(0x3fc) != 0) goto L_C2D0;
    IVL(0x3fc) = 1;
L_C2D0:
    IVF(0x6d0) = -1.0f;
    IVF(0x6cc) = 0.0f;
    goto L_C34C;
L_C2F4:
    if (INPUTMGR()->InputManager_ExitLockDetected() == 0) goto L_C34C;
    if (IVL(0x58) != 0) goto L_C34C;
    tr = PC_Context_GetTransition(0x1c);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
L_C34C:
    if (!(IVF(0x6cc) >= 0.0f)) goto L_C3C0;
    {
        float rdt = SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
        IVF(0x6cc) = IVF(0x6cc) + rdt;
        if (IVF(0x6cc) > 0.0f) {
            IVL(0x6d4) = 0;
            IVF(0x6cc) = -1.0f;
        }
    }
L_C3C0:
    if (INPUTMGR()->InputManager_DefenseStopDetected() == 0) goto L_C538;
    if (IVL(0x6f8) == 0) goto L_C538;
    if (PAWN_P()->PawnPlr_IsInDashLiftState() != 0) goto L_C538;
    if (IVL(0x3ec) == 0) goto L_C538;
    if (lt.m_handle == 0) goto L_C508;
    if (a30 == 0) goto L_C4B8;
    if (((RS2_EnemyVT*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_IsFlyableDash() == 0) goto L_C464;
    if (PAWN_P()->PawnPlr_IsFallingFromAirDash() == 0) goto L_C494;
L_C464:
    if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_IsLifted() != 0) goto L_C4B8;
    if (PAWN_P()->PawnPlr_IsFallingFromAirDash() == 0) goto L_C4B8;
L_C494:
    IVL(0x3d4) = PC_Context_GetTransition(0xa);
    IVL(0x2ac) = 3;
    goto L_C538;
L_C4B8:
    if (PAWN_P()->PawnPlr_IsFallingFromAirDash() != 0) goto L_C538;
    tr = PC_Context_GetTransition(0x1a);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_C538;
L_C508:
    tr = PC_Context_GetTransition(0x1a);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
L_C538:
    if (PC_GetSlashAbility() == 0) goto L_CC54;
    if (INPUTMGR()->InputManager_SpecialMoveDetected() == 0) goto L_CC54;
    if (IVL(0x3f0) == 0) goto L_CC54;
    if (PC_SpecMove_Authorised() == 0) goto L_CC54;
    IVL(0xcc) = INPUTMGR()->InputManager_GetSpecialMoveDirection();
    if (IVL(0xe0) != 0x26) goto L_C5B0;
    IVL(0x6a0) = 1;
L_C5B0:
    if (PC_IsPlayerSpammingSlash() == 0) goto L_C5E0;
    IVL(0xd0) = 1;
    IVF(0xd4) = 0.1f;
    goto L_C610;
L_C5E0:
    IVL(0xd0) = INPUTMGR()->InputManager_GetSlashPower();
    IVF(0xd4) = INPUTMGR()->InputManager_GetSlashPowerIntensity();
L_C610:
    t26 = -1;
    if (a30 == 0) goto L_C6B8;
    if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_IsFinishKillAvailable(-1) == 0) goto L_C6B8;
    if (PC_GetAction() == 0x12) goto L_C6B8;
    if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_GetCurrentStanceType() != 1) goto L_C680;
    if ((unsigned long)(IVL(0xcc) - 1) > 1ul) goto L_C680;
    t26 = ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_GetCurrentStanceType();
    goto L_C758;
L_C680:
    if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_GetCurrentStanceType() != 3) goto L_C758;
    if (IVL(0xcc) != 8) goto L_C758;
    t26 = ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_GetCurrentStanceType();
    goto L_C758;
L_C6B8:
    if (a29 == 0) goto L_C758;
    if (((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)a29))->DummyTuto_IsFinishKillAvailable(-1) == 0) goto L_C758;
    if (PC_GetAction() == 0x12) goto L_C758;
    if (((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)a29))->DummyTuto_GetCurrentStanceType() != 1) goto L_C724;
    if ((unsigned long)(IVL(0xcc) - 1) > 1ul) goto L_C724;
    t26 = ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)a29))->DummyTuto_GetCurrentStanceType();
    goto L_C758;
L_C724:
    if (((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)a29))->DummyTuto_GetCurrentStanceType() != 3) goto L_C758;
    if (IVL(0xcc) != 8) goto L_C758;
    t26 = ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)a29))->DummyTuto_GetCurrentStanceType();
L_C758:
    tr = PC_Context_GetTransition(6);
    ha = PC_GetHiddenMoveAvailable(tr, IVL(0xcc));
    if (ha != -1) goto L_C788;
    if (t26 == -1) goto L_CC20;
L_C788:
    IVL(0x62c) = ha;
    IVL(0x630) = PC_GetHiddenMoveOffset(IVL(0x62c), 6);
    fl = 1;
    {
        object ttp = EMGR()->EnemyManager_GetTargetToParry();
        if (ttp.m_handle == 0) goto L_C93C;
        if (IVL(0x62c) != 4) goto L_C93C;
        fl = 0;
        if (PC_GetNunchukDirection() == 2) goto L_C80C;
        if (PC_GetNunchukDirection() != 1) goto L_C810;
L_C80C:
        fl = 1;
L_C810:
        if (fl == 0) goto L_CAD0;
        {
            long rr = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ttp, *(unsigned long*)(e88 + 0x8));
            if (rr == 0) goto L_CAD0;
            if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)rr))->Enemy_IsFinishKillAvailable(IVL(0x62c)) == 0) goto L_CAD0;
            IVL(0x698) = (long)ttp.m_handle;
            tr = PC_Context_GetTransition(0x15);
            ACT_NATIVE()->Action_NotifyNewAction(tr);
        }
        IVL(0x630) = 0;
        {
            vector pme, ptg, sight;
            OBJ_SightGet_C((OBJ*)*(void**)(e88 + 0xc), (MTH_tt_Vector3*)&sight);
            OBJ_PosGet_C((OBJ*)*(void**)(e88 + 0xc), (MTH_tt_Vector3*)&pme);
            OBJ_PosGet_C((OBJ*)IVL(0x698), (MTH_tt_Vector3*)&ptg);
            vector dd = ptg - pme;
            vector nn;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&dd, (MTH_tt_Vector3*)&nn);
            vector up(0.0f, 0.0f, 1.0f);
            float ang = MTH_VecAngle_C((MTH_tt_Vector3*)&sight, (MTH_tt_Vector3*)&nn, (MTH_tt_Vector3*)&up);
            if (ang < 0.0f) {
                IVL(0x630) = 1;
            }
        }
        return;
L_C93C:
        ttp = ((RS2_TutorialManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(void**)(e88 + 0x1c), 0, 0)))->RS2_TutorialManager_GetDummyToParry();
        if (ttp.m_handle == 0) goto L_CAD0;
        if (IVL(0x62c) != 4) goto L_CAD0;
        fl = 0;
        if (PC_GetNunchukDirection() == 2) goto L_C9A0;
        if (PC_GetNunchukDirection() != 1) goto L_C9A4;
L_C9A0:
        fl = 1;
L_C9A4:
        if (fl == 0) goto L_CAD0;
        {
            long rr2 = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ttp, *(unsigned long*)(e88 + 0x20));
            if (rr2 == 0) goto L_CAD0;
            if (((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)rr2))->DummyTuto_IsFinishKillAvailable(IVL(0x62c)) == 0) goto L_CAD0;
            IVL(0x698) = (long)ttp.m_handle;
            tr = PC_Context_GetTransition(0x15);
            ACT_NATIVE()->Action_NotifyNewAction(tr);
        }
        IVL(0x630) = 0;
        {
            vector pme2, ptg2, sight2;
            OBJ_SightGet_C((OBJ*)*(void**)(e88 + 0xc), (MTH_tt_Vector3*)&sight2);
            OBJ_PosGet_C((OBJ*)*(void**)(e88 + 0xc), (MTH_tt_Vector3*)&pme2);
            OBJ_PosGet_C((OBJ*)IVL(0x698), (MTH_tt_Vector3*)&ptg2);
            vector dd2 = ptg2 - pme2;
            vector nn2;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&dd2, (MTH_tt_Vector3*)&nn2);
            vector up2(0.0f, 0.0f, 1.0f);
            float ang2 = MTH_VecAngle_C((MTH_tt_Vector3*)&sight2, (MTH_tt_Vector3*)&nn2, (MTH_tt_Vector3*)&up2);
            if (ang2 < 0.0f) {
                IVL(0x630) = 1;
            }
        }
        return;
    }
L_CAD0:
    if (a30 == 0) goto L_CB3C;
    if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)a30))->Enemy_IsFinishKillAvailable(IVL(0x62c)) == 0) goto L_CB3C;
    if (fl == 0) goto L_CB3C;
    IVL(0x698) = (long)lt.m_handle;
    tr = PC_Context_GetTransition(0x15);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_CD08;
L_CB3C:
    if (a29 == 0) goto L_CBA8;
    if (((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)a29))->DummyTuto_IsFinishKillAvailable(IVL(0x62c)) == 0) goto L_CBA8;
    if (fl == 0) goto L_CBA8;
    IVL(0x698) = (long)lt.m_handle;
    tr = PC_Context_GetTransition(0x15);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_CD08;
L_CBA8:
    if (IVL(0x62c) == -1) goto L_CBEC;
    tr = PC_Context_GetTransition(0x16);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_CD08;
L_CBEC:
    tr = PC_Context_GetTransition(6);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_CD08;
L_CC20:
    tr = PC_Context_GetTransition(6);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_CD08;
L_CC54:
    if (PC_GetSlashAbility() == 0) goto L_CD08;
    if (INPUTMGR()->InputManager_CounterDetected() == 0) goto L_CD08;
    if (PAWN_P()->PawnPlr_IsSpecialPowerActivated(3) == 0) goto L_CD08;
    if (IVL(0x424) != 0) goto L_CD08;
    if (!(TIME_Get_C() - IVF(0x6d8) > 1.2f)) goto L_CD08;
    tr = PC_Context_GetTransition(0x13);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    IVF(0x6d8) = TIME_Get_C();
L_CD08:
    if (IVL(0x27c) == 0) goto L_CD50;
    IVL(0x27c) = 0;
    tr = PC_Context_GetTransition(0x14);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
L_CD50:
    if (IVL(0x698) == 0) goto L_CDA0;
    if (PC_IsPointerValid() == 0) goto L_CDA0;
    tr = PC_Context_GetTransition(0x18);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
L_CDA0:
    if (PAWN_P()->PawnPlr_GetFallClimbing() != 0) goto L_CDD8;
    if (PAWN_P()->PawnPlr_GetCrossing() == 0) goto L_CF20;
L_CDD8:
    if (INPUTMGR()->InputManager_InputDetected() == 0) goto L_CF20;
    if (PAWN_P()->PawnPlr_CanQTE() == 0) goto L_CEC0;
    PAWN_P()->PawnPlr_SetInputGiven(1);
    if (INPUTMGR()->InputManager_ContextualDetected() == 0) goto L_CEA4;
    if (PAWN_P()->PawnPlr_GetFallClimbing() == 0) goto L_CE88;
    PAWN_P()->PawnPlr_NotifyFallClimbInputQTE();
    PAWN_P()->PawnPlr_SetQTEFailed(0);
    goto L_CF20;
L_CE88:
    PAWN_P()->PawnPlr_SetQTEFailed(0);
    goto L_CF20;
L_CEA4:
    PAWN_P()->PawnPlr_SetQTEFailed(1);
    goto L_CF20;
L_CEC0:
    if (PAWN_P()->PawnPlr_GetQTEFailed() == 0) goto L_CF20;
    if (INPUTMGR()->InputManager_ContextualDetected() == 0) goto L_CF20;
    PAWN_P()->PawnPlr_NotifyQTESpam();
    PAWN_P()->PawnPlr_SetQTEFailed(1);
L_CF20:
    if (INPUTMGR()->InputManager_ExitIngredientDetected() == 0) goto L_CF68;
    tr = PC_Context_GetTransition(0x21);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
L_CF68:
    if (IVL(0x3e4) == 0) goto L_D23C;
    if (INPUTMGR()->InputManager_MagnumSelectDetected() == 0) goto L_D024;
    if (PAWN_P()->PawnPlr_IsGunActivated(0) == 0) goto L_D024;
    if (PAWN_P()->PawnPlr_CanSwitchToWeapon(0) == 0) goto L_D00C;
    IVL(0x42c) = 0;
    tr = PC_Context_GetTransition(0x26);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_D23C;
L_D00C:
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_OpenWeaponPanel();
    goto L_D23C;
L_D024:
    if (IVL(0x3f8) != 0) goto L_D23C;
    if (INPUTMGR()->InputManager_ShotgunSelectDetected() == 0) goto L_D0E0;
    if (PAWN_P()->PawnPlr_IsGunActivated(1) == 0) goto L_D0E0;
    if (PAWN_P()->PawnPlr_CanSwitchToWeapon(1) == 0) goto L_D0C8;
    IVL(0x42c) = 1;
    tr = PC_Context_GetTransition(0x26);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_D23C;
L_D0C8:
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_OpenWeaponPanel();
    goto L_D23C;
L_D0E0:
    if (INPUTMGR()->InputManager_AssaultRifleSelectDetected() == 0) goto L_D190;
    if (PAWN_P()->PawnPlr_IsGunActivated(2) == 0) goto L_D190;
    if (PAWN_P()->PawnPlr_CanSwitchToWeapon(2) == 0) goto L_D178;
    IVL(0x42c) = 2;
    tr = PC_Context_GetTransition(0x26);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_D23C;
L_D178:
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_OpenWeaponPanel();
    goto L_D23C;
L_D190:
    if (INPUTMGR()->InputManager_WinchesterSelectDetected() == 0) goto L_D23C;
    if (PAWN_P()->PawnPlr_IsGunActivated(3) == 0) goto L_D23C;
    if (PAWN_P()->PawnPlr_CanSwitchToWeapon(3) == 0) goto L_D228;
    IVL(0x42c) = 3;
    tr = PC_Context_GetTransition(0x26);
    ACT_NATIVE()->Action_NotifyNewAction(tr);
    goto L_D23C;
L_D228:
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_OpenWeaponPanel();
L_D23C:
    ;
}
