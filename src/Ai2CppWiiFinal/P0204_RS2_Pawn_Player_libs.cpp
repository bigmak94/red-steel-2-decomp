#include "ai2cpp/interfaces.h"
// ---- external (other translation units) ----
struct ACT;
struct SCR_tt_MemoContext_;
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
long SCR_ObjMe_C();
void ACT_MixOff_C(ACT* act, long mix);
// Weapon: vtable slots are declared in order from word 2 (slot index = offset/4 - 2)
class RS2_Weapon_libs : public virtual SCR2CPP_Root {
public:
    virtual long vs00(); virtual long vs01(); virtual long vs02(); virtual long vs03(); virtual long vs04();
    virtual long vs05(); virtual long vs06(); virtual long vs07(); virtual long vs08(); virtual long vs09();
    virtual long vs10(); virtual long vs11(); virtual long vs12(); virtual long vs13(); virtual long vs14();
    virtual long vs15(); virtual long vs16(); virtual long vs17(); virtual long vs18(); virtual long vs19();
    virtual long vs20(); virtual long vs21(); virtual long vs22(); virtual long vs23(); virtual long vs24();
    virtual long vs25(); virtual long vs26(); virtual long vs27(); virtual long vs28(); virtual long vs29();
    virtual long vs30(); virtual long vs31(); virtual long vs32(); virtual long vs33(); virtual long vs34();
    virtual long vs35(); virtual long vs36(); virtual long vs37(); virtual long vs38(); virtual long vs39();
    virtual long vs40(); virtual long vs41(); virtual long vs42(); virtual long vs43(); virtual long vs44();
    virtual long vs45(); virtual long vs46(); virtual long vs47(); virtual long vs48(); virtual long vs49();
    virtual long vs50(); virtual long vs51(); virtual long vs52(); virtual long vs53(); virtual long vs54();
    virtual long vs55(); virtual long vs56(); virtual long vs57(); virtual long vs58(); virtual long vs59();
    virtual long vs60(); virtual long vs61(); virtual long vs62(); virtual long vs63(float); virtual long vs64();
    virtual long vs65();
    long Weapon_GetNbBullet();
    long Weapon_GetCurrentBulletInMagazine();
    long Weapon_GetReloadAnimID();
    void Weapon_FlushMagazine();
    void Weapon_ReloadInstantWithoutAnim();
    float Weapon_GetForceFeedBackRatio();
    long Weapon_GetBulletPerMagazine();
    long Weapon_BulletInMagazineNextReload();
};
class RS2_Hud_libs : public virtual SCR2CPP_Root {
public:
    void Hud_SetAmmo(long, long, long, long);
    void Hud_GunReload();
    void Hud_GunEndReload();
    void Hud_GunFire(long);
    void Hud_GunFireNearEmpty();
};
class RS2_PlayerController_libs : public virtual SCR2CPP_Root {
public:
    long PC_GetCamera();
    long PC_GetScriptedActionID();
    vector PC_GetAimedDirection();
    void PC_LaunchRumble(float, float);
    void PC_TriggerLock_Forced(object);
    long PC_GetTargettingManager();
    long PC_IsWMPActive();
    vector PC_GetWMPAngles(long);
    vector PC_GetCrosshairPos();
    float PC_GetCursorXAngle(vector);
    float PC_GetCursorYAngle(vector);
    long PC_GetNunchukDirection();
    float PC_GetSlashPowerIntensity();
    SCR* PC_GetInput();
    object PC_GetLockedTarget();
    long PC_GetCurrentInputDevice();
};
class RS2_Cam_FPS_libs : public virtual SCR2CPP_Root {
public:
    void CamFPS_StopControlled();
    void CamFPS_RequestShake(long, float, float);
};
long MTH_IntRand_C(long, long);
OBJ* OBJ_MDFGet_C(OBJ* obj, long a, long b);
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
class RS2_SfxManager_libs : public virtual SCR2CPP_Root {
public:
    void SfxManager_Fx_SetId_Stop(object, long);
    void SfxManager_SlowMotion_SetType(long);
    long SfxManager_Fx_Launch(object, long, object, long, object, vector, vector, vector, vector, long, float, float, long);
};
class RS2_AutoTracking_libs : public virtual SCR2CPP_Root {
public:
    void RS2_AutoTracking_Notify_Power(long);
};
static OBJ* lbl_1_bss_718;
struct MTH_tt_Curve;
struct ObjFromPtr : object { ObjFromPtr(OBJ* p) { m_handle = (void*)p; } };
float DegToRad(SCR* scr, object o, float deg);
float ACT_ItemCurTimeRatioGet_C(ACT* act);
float MTH_FloatCurve_C(MTH_tt_Curve* c, float t);
float MTH_FloatBlend_C(float a, float b, float t);
long COLOR_SetRGBA_C(long r, long g, long b, long a);
float TIME_GetDT_C();
float fAvgUpdate(SCR* scr, object o, vector& v, float a, float b, float c);
static unsigned long lbl_1_bss_720;
static unsigned long lbl_1_bss_71C;
OBJ* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
OBJ* OBJ_HieGetFather_C(OBJ* o);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
void CAM_View3Dto2D_C(long cam, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
long SCR_IsModel_C(SCR* scr, unsigned long model);
class FakeVt : public virtual SCR2CPP_Root {
public:
    virtual long vs00(); virtual long vs01(); virtual long vs02(); virtual long vs03(); virtual long vs04();
    virtual long vs05(); virtual long vs06(); virtual long vs07();
};
class RS2_Targetting_Manager_libs : public virtual SCR2CPP_Root {
public:
    void TgtMgr_AddTarget(object, long);
    long TgtMgr_GetFFAutoTargets(long, long, object&, object&, object&, object&, object&, object&, object&, object&, object&, float);
    object TgtMgr_GetFFPaintingTarget(vector, object, object, object, object, object, object, object, object, object);
    object TgtMgr_GetFFAutoAndPaintTarget(vector, object, object, object, object, object, object, object, object, object, float);
};
static unsigned long lbl_1_bss_734;
static unsigned short lbl_1_rodata_70F4[] = { 0x005d, 0x0000 };
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
OBJ* SKL_ObjGetByChannel_C(SKL* skl, long ch);
void STR_Display_W_C(unsigned short* s, MTH_tt_Vector3* v, float f);
class RS2_InventoryManager_libs : public virtual SCR2CPP_Root {
public:
    float InventoryManager_GetSpecialPowerValue(long, long, long&);
};
float MTH_FloatMin_C(float a, float b);
float SlowMotion_GetRealDT(SCR* scr, object o);
float TIME_RealGet_C();
long MTH_FloatNullEpsilon_C(float f);

struct MDF;
struct Root;
struct SCR_tt_Function_;
struct S_PawnComponent;

// Generated by tools/classgen.py RS2_Pawn_Player_libs: chain SCR2CPP_BaseModel -> RS2_Actor_libs -> RS2_Actor -> RS2_Actor_Enhanced_libs -> RS2_Actor_Enhanced -> RS2_Pawn_libs -> RS2_Pawn -> RS2_Pawn_Player_libs
// Virtual functions are in original vtable order. Members m_vars/m_initVars/m_staticVars
// and other constructor-stored fields are placed at their real offsets; the char m_pad
// arrays are unknown members: split them into real fields as you discover them.

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0xC];   // unknown members up to 0x24
    // own part ends at 0x24 (virtual Root starts there in a standalone object)
    RS2_Actor_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Actor_libs();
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
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
    // non-virtual members (from the original symbols; return types inferred, check them)
    long Actor_Base_Init(SCR*);
    static void Actor_Base_StaticInit();
    void Actor_DEBUG_DoNotCall();
    long Actor_Public_Init(SCR*);
    static void Actor_Public_StaticInit();
    long Actor_Triggers_Init(SCR*);
    static void Actor_Triggers_StaticInit();
    long TExec_Activate(ViD_tt_Stock_&);
    long TExec_GiveDamage(ViD_tt_Stock_&);
    long TExec_RegisterForTargetting(ViD_tt_Stock_&);
    long TExec_SetCurrentHealth(ViD_tt_Stock_&);
    static long TRIGGER_TExec_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_GiveDamage(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_RegisterForTargetting(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetCurrentHealth(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsDead(void*, ViD_tt_Stock_&);
    long TTest_IsActive(ViD_tt_Stock_&);
    long TTest_IsDead(ViD_tt_Stock_&);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    void* m_vars;   // 0x24
    void* m_initVars;   // 0x28
    void* m_staticVars;   // 0x2C
    // own part ends at 0x30 (virtual Root starts there in a standalone object)
    RS2_Actor(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
    // non-virtual members (from the original symbols; return types inferred, check them)
    static RS2_Actor* Create(SCR*);
};

class RS2_Actor_Enhanced_libs : public RS2_Actor {
public:
    void* m_vars;   // 0x30
    void* m_initVars;   // 0x34
    void* m_staticVars;   // 0x38
    void* m_Actor_Enhanced_Functions_Init_3c;   // 0x3C
    void* m_Actor_Enhanced_Public_Init_40;   // 0x40
    // own part ends at 0x44 (virtual Root starts there in a standalone object)
    RS2_Actor_Enhanced_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Actor_Enhanced_libs();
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
    virtual long Actor_CanFeedbackTargetting();
    virtual void Actor_DamageContext_Reset(S_DamageContext&);
    // non-virtual members (from the original symbols; return types inferred, check them)
    long Actor_Enhanced_Functions_Init(SCR*);
    static void Actor_Enhanced_Functions_StaticInit();
    long Actor_Enhanced_Public_Init(SCR*);
    static void Actor_Enhanced_Public_StaticInit();
    void Actor_SetRepulsionSpeed(vector);
};

class RS2_Actor_Enhanced : public RS2_Actor_Enhanced_libs {
public:
    void* m_vars;   // 0x44
    void* m_initVars;   // 0x48
    void* m_staticVars;   // 0x4C
    // own part ends at 0x50 (virtual Root starts there in a standalone object)
    RS2_Actor_Enhanced(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor_Enhanced();
    // non-virtual members (from the original symbols; return types inferred, check them)
    static RS2_Actor_Enhanced* Create(SCR*);
};

class RS2_Pawn_libs : public RS2_Actor_Enhanced {
public:
    void* m_vars;   // 0x50
    void* m_initVars;   // 0x54
    void* m_staticVars;   // 0x58
    char m_pad5C[0x10];   // unknown members up to 0x6C
    // own part ends at 0x6C (virtual Root starts there in a standalone object)
    RS2_Pawn_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Pawn_libs();
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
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
    virtual long Pawn_IsPlayerDetected();
    virtual void Pawn_NotifyPlayerPowerSlash(long, long);
    virtual void Pawn_ResetPlayerSlashSpam();
    virtual void Pawn_ActivateCollisionCylinder(long);
    virtual void Pawn_AddImpactArea(long, long, long, vector, vector, vector);
    virtual void Pawn_ActivateImpactAreas(long);
    virtual object Pawn_GetLastSlashImpactArea();
    virtual object Pawn_GetHeadImpactAreaObject();
    // non-virtual members (from the original symbols; return types inferred, check them)
    long Pawn_Actions_Init(SCR*);
    static void Pawn_Actions_StaticInit();
    void Pawn_AttachObjectToBone(object, long, vector);
    long Pawn_Base_Init(SCR*);
    static void Pawn_Base_StaticInit();
    long Pawn_Behaviour_Init(SCR*);
    static void Pawn_Behaviour_StaticInit();
    long Pawn_CanFeedbackTargetting();
    void Pawn_Component_Add(S_PawnComponent);
    void Pawn_Component_Display(long);
    void Pawn_Component_PlaySound(long, long, object);
    long Pawn_Component_Remove(long);
    void Pawn_Component_Type_Display(long, long);
    void Pawn_Component_UpdateMatanim();
    float Pawn_GetAnimDuration();
    object Pawn_GetCollisionCylinder();
    float Pawn_GetCurAnimCursor();
    long Pawn_GetCurAnimFrame();
    long Pawn_GetCurAnimNbFrames();
    float Pawn_GetCursorAttractionPower();
    float Pawn_GetDeathLatency();
    object Pawn_GetImpactAreaObject(long);
    object Pawn_GetLastDamageInstigator();
    float Pawn_GetLastDamageTime();
    long Pawn_GetMeleeAttackDir();
    float Pawn_GetMeleeAttackIntensity();
    long Pawn_GetMeleeAttackType();
    long Pawn_GetNumImpactAreas();
    long Pawn_GetOrientation();
    long Pawn_GetPawnType();
    vector Pawn_GetPointingZoneCenter();
    float Pawn_GetPointingZoneRadius();
    object Pawn_GetSlashImpactAreaPos(long);
    object Pawn_GetSlashImpactAreaSize(long);
    float Pawn_GetTimeOfDeath();
    long Pawn_IsAnimBlended();
    long Pawn_IsAnimFinished();
    long Pawn_IsAnimTransition();
    long Pawn_IsMixFinished(long);
    void Pawn_PauseCurAnim(long);
    long Pawn_Public_Init(SCR*);
    static void Pawn_Public_StaticInit();
    void Pawn_SetHeadOffsetFakeWMP(float);
    void Pawn_SetImpactAreaColmap(object);
    void Pawn_SetSlashImpactArea(object);
};

class RS2_Pawn : public RS2_Pawn_libs {
public:
    void* m_vars;   // 0x6C
    void* m_initVars;   // 0x70
    void* m_staticVars;   // 0x74
    // own part ends at 0x78 (virtual Root starts there in a standalone object)
    RS2_Pawn(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Pawn();
    // non-virtual members (from the original symbols; return types inferred, check them)
    static RS2_Pawn* Create(SCR*);
};

class RS2_Pawn_Player_libs : public RS2_Pawn, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x7C
    void* m_initVars;   // 0x80
    void* m_staticVars;   // 0x84
    char m_pad88[0x2C];   // unknown members up to 0xB4
    // own part ends at 0xB4 (virtual Root starts there in a standalone object)
    RS2_Pawn_Player_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Pawn_Player_libs();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Pawn_PlayAnim(long, long, float);
    virtual void Pawn_SetCurAnimFrame(long);
    virtual void Pawn_ProcessMyMeleeAttackParried(object);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    // non-virtual members (from the original symbols; return types inferred, check them)
    long PawnPlayer_ActionsFunctions_Init(SCR*);
    static void PawnPlayer_ActionsFunctions_StaticInit();
    long PawnPlayer_AnimsFunctions_Init(SCR*);
    static long PawnPlayer_AnimsFunctions_StaticInit();
    long PawnPlayer_Callbacks_Init(SCR*);
    static void PawnPlayer_Callbacks_StaticInit();
    long PawnPlayer_Checkpoints_Init(SCR*);
    static void PawnPlayer_Checkpoints_StaticInit();
    long PawnPlayer_Commands_Functions_Init(SCR*);
    static void PawnPlayer_Commands_Functions_StaticInit();
    long PawnPlayer_FXFunctions_Init(SCR*);
    static void PawnPlayer_FXFunctions_StaticInit();
    float PawnPlayer_GetShockwaveUpgradeLength();
    long PawnPlayer_InitFunctions_Init(SCR*);
    static long PawnPlayer_InitFunctions_StaticInit();
    long PawnPlayer_MoveFunctions_Init(SCR*);
    static void PawnPlayer_MoveFunctions_StaticInit();
    long PawnPlayer_Public_Init(SCR*);
    static void PawnPlayer_Public_StaticInit();
    long PawnPlayer_SettersGettersFunctions_Init(SCR*);
    static void PawnPlayer_SettersGettersFunctions_StaticInit();
    long PawnPlayer_SoundFunctions_Init(SCR*);
    static long PawnPlayer_SoundFunctions_StaticInit();
    void PawnPlayer_SwitchSnapTarget(object);
    void PawnPlr_ActionCounterFailed();
    void PawnPlr_ActionDashDazed();
    void PawnPlr_ActionDeathFall();
    void PawnPlr_ActionDeath(long);
    void PawnPlr_ActionExtraLife();
    void PawnPlr_ActionFK();
    void PawnPlr_ActionImpact();
    void PawnPlr_ActionInteraction(long, long);
    void PawnPlr_ActionParried();
    void PawnPlr_ActionPrepareForDashDazed();
    void PawnPlr_ActionSlashCountered();
    void PawnPlr_ActionSlashParried();
    void PawnPlr_ActionStunned();
    void PawnPlr_ActivateArmProceduralRotationStab();
    void PawnPlr_ActivateArmProceduralRotation();
    void PawnPlr_ActivatePosingBreath();
    void PawnPlr_ActivateWeapon(long, long, long);
    void PawnPlr_ActiveGridTag(vector, long);
    void PawnPlr_AddAmmoUpgrade(long);
    void PawnPlr_AddArmorUpgradeType(long, long);
    void PawnPlr_AddArmorUpgrade();
    void PawnPlr_AddDashFX();
    void PawnPlr_AddExtraLifeCard(long);
    void PawnPlr_AddGunUpgradeSpecific(long, long, long);
    void PawnPlr_AddGunUpgrade(long, long);
    void PawnPlr_AddKatanaUpgrade();
    void PawnPlr_AddLifeUpgrade();
    void PawnPlr_AddPickUp(long, long);
    void PawnPlr_AddPowerChargeFX();
    void PawnPlr_AddPowerSlashChargedFX();
    void PawnPlr_AddSpecialPowerUpgrade(long, long);
    void PawnPlr_AddUpgradeFK(long);
    void PawnPlr_AddXP(long);
    void PawnPlr_ApplyChargeDamages(float);
    void PawnPlr_ApplyDashDamages(MDF*);
    void PawnPlr_ApplyDash(object);
    void PawnPlr_ApplyGunLeftArmTransformations();
    long PawnPlr_ApplyPowerSlashDamages(float, long);
    void PawnPlr_ApplySnap(object);
    void PawnPlr_AttachAssaultRifle(long);
    void PawnPlr_AttachDoorKey(long);
    void PawnPlr_AttachMagnum(long);
    void PawnPlr_AttachShotgun(long);
    void PawnPlr_AttachSword(long);
    void PawnPlr_AttachWMPKatana();
    void PawnPlr_AttachWinchester(long);
    void PawnPlr_Attackable(long, float);
    long PawnPlr_CB_AddMixes(ViD_tt_Stock_&);
    long PawnPlr_CB_AfterApply(ViD_tt_Stock_&);
    long PawnPlr_CB_ApplyTransformations(ViD_tt_Stock_&);
    long PawnPlr_CB_BeforeApply(ViD_tt_Stock_&);
    long PawnPlr_CB_FinishKillHit(ViD_tt_Stock_&);
    long PawnPlr_CB_Magma(ViD_tt_Stock_&);
    long PawnPlr_CB_Sfx(ViD_tt_Stock_&);
    long PawnPlr_CB_Sound(ViD_tt_Stock_&);
    long PawnPlr_CanGetExtraLifeCard(long);
    long PawnPlr_CanGetFK(long, long);
    long PawnPlr_CanGetUpLife(long);
    long PawnPlr_CanParryDir(long);
    long PawnPlr_CanQTE();
    long PawnPlr_CanStartSlash();
    long PawnPlr_CanSwitchToWeapon(long);
    void PawnPlr_CancelSynchro();
    void PawnPlr_ChangeAdditiveTrack(SCR_tt_Function_*);
    void PawnPlr_ChangeBaseKatana();
    void PawnPlr_ChangeMainTrack(SCR_tt_Function_*);
    long PawnPlr_CheckDodgeDir(vector);
    void PawnPlr_CheckPickUpSpecTrigger(long);
    void PawnPlr_CheckPickUpTrigger(long, long);
    void PawnPlr_CheckPointPlr();
    long PawnPlr_CloseEnoughToTarget(object);
    void PawnPlr_CollideBreakable();
    void PawnPlr_CollideNPC();
    void PawnPlr_ConsumePickUpSpec(long);
    void PawnPlr_ConsumePickUp(long, long);
    void PawnPlr_CounterStart();
    void PawnPlr_CounteredShotCompute(vector);
    void PawnPlr_CounteredStart();
    void PawnPlr_CrossMove();
    void PawnPlr_CrossReinitState();
    void PawnPlr_CrossingDoorMove();
    long PawnPlr_CurHasSignal(long);
    void PawnPlr_DashDazedUpdate();
    void PawnPlr_DeactivateArmProceduralRotationStab();
    void PawnPlr_DeactivateArmProceduralRotation();
    void PawnPlr_DeactivatePosingBreath();
    void PawnPlr_DisableSheathingNeeded();
    void PawnPlr_DisplayDoorKey(long);
    void PawnPlr_DisplayGun(long);
    void PawnPlr_DisplayPowerChargeFX(long, long);
    void PawnPlr_DisplaySword(long);
    void PawnPlr_DodgeMove();
    void PawnPlr_DoorDeviceMove();
    void PawnPlr_ElevatorTranslate(vector);
    void PawnPlr_EnableSnap(long);
    void PawnPlr_EndOfReservationInteractionArea();
    void PawnPlr_EndSnap();
    void PawnPlr_EnterDodge();
    void PawnPlr_ErasePreorderWeapon(long);
    void PawnPlr_EraseSlot(long);
    void PawnPlr_ExitDodge();
    long PawnPlr_FFShootFinished();
    long PawnPlr_FFShootIsTgtInvalid();
    void PawnPlr_FFShoot_End();
    long PawnPlr_FFShoot_HasAlreadyShot();
    void PawnPlr_FFShoot_SortTarget();
    void PawnPlr_FFShoot_Start();
    void PawnPlr_FFShoot_Update();
    void PawnPlr_FFShoot();
    void PawnPlr_FFTarget_End();
    void PawnPlr_FFTarget_Start();
    void PawnPlr_FFTarget_Update();
    long PawnPlr_FFTargetsFound();
    long PawnPlr_FFTargettingFinished();
    void PawnPlr_FF_UpdateDisplay(long);
    void PawnPlr_FKDesynchro();
    void PawnPlr_Fade(long, float);
    void PawnPlr_FallClimb_Enter(object, float);
    void PawnPlr_FallClimb_Start();
    void PawnPlr_FinishKillActionStart(float);
    void PawnPlr_FinishKillMove();
    void PawnPlr_FinishKillSynchroStart();
    long PawnPlr_FirstInit(ViD_tt_Stock_&);
    long PawnPlr_GRID_ValidatePosition(long, vector&);
    float PawnPlr_GetActionFreqMultiply();
    long PawnPlr_GetAmmoMax(long);
    long PawnPlr_GetAmmoUpgradeLevel(long);
    long PawnPlr_GetAmmo(long);
    long PawnPlr_GetAnimFall_Cycle();
    long PawnPlr_GetAnimFall_End();
    long PawnPlr_GetAnimFall_Start();
    long PawnPlr_GetArmorUpgradeLvl();
    long PawnPlr_GetAssaultRifleModifier();
    object PawnPlr_GetAttackAngles();
    float PawnPlr_GetAttackID();
    object PawnPlr_GetAttackPosition();
    long PawnPlr_GetAttackPower();
    object PawnPlr_GetAttackSight();
    long PawnPlr_GetCenteredSlashFlag();
    long PawnPlr_GetCharSNK();
    long PawnPlr_GetComboType();
    long PawnPlr_GetController();
    vector PawnPlr_GetCrossingSynchroPos();
    long PawnPlr_GetCrossing();
    float PawnPlr_GetCurActionTimeRatio();
    object PawnPlr_GetCurPos();
    object PawnPlr_GetCurrentKatana();
    object PawnPlr_GetCurrentMagnum();
    long PawnPlr_GetCurrentSelectedGunID();
    long PawnPlr_GetDifficultyLevel();
    long PawnPlr_GetDodgeDir();
    object PawnPlr_GetDoorKeyObj();
    long PawnPlr_GetFFMode();
    long PawnPlr_GetFFTargetNumber();
    object PawnPlr_GetFFTarget(long);
    long PawnPlr_GetFFTargettedNumber(MDF*);
    float PawnPlr_GetFKFactor(long);
    object PawnPlr_GetFakeWMPKatana();
    long PawnPlr_GetFallClimbing();
    float PawnPlr_GetFeedbackForGaugeLife();
    float PawnPlr_GetFeedbackForWantedLife();
    object PawnPlr_GetFinishKillArea();
    object PawnPlr_GetGeeaManager();
    long PawnPlr_GetGrabbedActionId();
    long PawnPlr_GetGunType();
    long PawnPlr_GetGunUpgradeLevel(long, long);
    long PawnPlr_GetGun();
    long PawnPlr_GetHasteMode();
    float PawnPlr_GetHealth();
    long PawnPlr_GetIndex();
    long PawnPlr_GetInfiniteAmmo(long);
    object PawnPlr_GetInteractionAreaPos();
    object PawnPlr_GetInteractionAreaSight();
    object PawnPlr_GetKatanaObj();
    long PawnPlr_GetKatanaUpgradeLvl();
    long PawnPlr_GetLastDamageComboId();
    object PawnPlr_GetLastDamageInstigator();
    long PawnPlr_GetLastDamageOutResult();
    long PawnPlr_GetLastDamageOutTypeRecorded();
    long PawnPlr_GetLastDamagePowerParriedRecorded();
    long PawnPlr_GetLastDamagePowerRecorded();
    float PawnPlr_GetLastDamageRecorded();
    long PawnPlr_GetLastDamageStunRecorded();
    long PawnPlr_GetLastDamageTypeRecorded();
    object PawnPlr_GetLeftMagnet();
    long PawnPlr_GetLfeUpgradeLvl();
    long PawnPlr_GetMagnumInfiniteAmmoArea();
    long PawnPlr_GetMagnumModifier();
    float PawnPlr_GetMaxHealth();
    long PawnPlr_GetMaxStepForFK();
    long PawnPlr_GetMaxStepForInteraction();
    long PawnPlr_GetMoneyLastEarned();
    long PawnPlr_GetMoney();
    object PawnPlr_GetNPCToFinish();
    object PawnPlr_GetNPCToInteractWith();
    long PawnPlr_GetNbFrameToComputeFKArea();
    long PawnPlr_GetNbFrameToComputeInteractionArea();
    long PawnPlr_GetObstacleHeight();
    long PawnPlr_GetObstacleType();
    object PawnPlr_GetObstacle();
    object PawnPlr_GetOldPos();
    long PawnPlr_GetPickUpNumber(long);
    object PawnPlr_GetPickUpWeaponKatana();
    long PawnPlr_GetQTEFailed();
    object PawnPlr_GetRightMagnet();
    long PawnPlr_GetShotgunModifier();
    object PawnPlr_GetSlashAccurateDirection();
    long PawnPlr_GetSlashDirection(vector);
    void PawnPlr_GetSlashScreenInAndOut(vector&, vector&);
    void PawnPlr_GetSlashSnappedObject(vector, vector, long, object&, MDF*&);
    long PawnPlr_GetSlowMoMode();
    object PawnPlr_GetSnapBone();
    object PawnPlr_GetSoraKatana();
    long PawnPlr_GetSoundBank(long);
    long PawnPlr_GetSpecialPowerUpgradeLevel(long, long);
    float PawnPlr_GetSpecialPowerUpgradeValue(long, long, long&);
    long PawnPlr_GetToken();
    long PawnPlr_GetTypePreOrderInSlot(long);
    long PawnPlr_GetUseAnimForSlash();
    object PawnPlr_GetWMPKatana();
    long PawnPlr_GetWinchesterModifier();
    void PawnPlr_GiveAmmo(long, long);
    void PawnPlr_GiveGun(long);
    void PawnPlr_GiveHealthVampire(float, object);
    void PawnPlr_GiveKatana();
    void PawnPlr_GotPickUpSpec(long);
    void PawnPlr_GunsActivate(long, long, long, long);
    long PawnPlr_HasPickUpSpec(long);
    void PawnPlr_HiddenMoveActivate(long, long);
    void PawnPlr_HiddenMoveEnd();
    void PawnPlr_HiddenMoveShoot(MDF*);
    void PawnPlr_HiddenMoveStart();
    void PawnPlr_HiddenMoveUnlock(long, long);
    void PawnPlr_HiddenMoveUpdate();
    void PawnPlr_HideArmsAndWeapons();
    void PawnPlr_InDangerModeTick();
    void PawnPlr_InitMagnumUpgrade(long);
    void PawnPlr_Initialize();
    void PawnPlr_InstantRefillLife();
    void PawnPlr_InteractionSynchroPhase(long);
    long PawnPlr_InteractionUpdateAction(long);
    long PawnPlr_IsAbleToParryAttack();
    long PawnPlr_IsAnimFinished(float);
    long PawnPlr_IsAttackable();
    long PawnPlr_IsBaseKatanaUsed();
    long PawnPlr_IsCombatModeActive();
    long PawnPlr_IsDashOver();
    long PawnPlr_IsDashingInAir();
    long PawnPlr_IsDebugSlash();
    long PawnPlr_IsDodging();
    long PawnPlr_IsDrawingKatana();
    long PawnPlr_IsFallingFromAirDash();
    long PawnPlr_IsGunActivated(long);
    long PawnPlr_IsGunDisplayed();
    long PawnPlr_IsHiddenMoveActivated(long);
    long PawnPlr_IsHiddenMoveUnlocked(long);
    long PawnPlr_IsHorizontalParry();
    long PawnPlr_IsInDangerMode();
    long PawnPlr_IsInDashLiftState();
    long PawnPlr_IsInExplorationMode();
    long PawnPlr_IsInSlashPosition();
    long PawnPlr_IsJumpInHiddenMoveWindow();
    long PawnPlr_IsKatanaActivated();
    long PawnPlr_IsMoneyJustEarned();
    long PawnPlr_IsMyDamageInstigatorInSight();
    long PawnPlr_IsPlayingFKDismantle();
    long PawnPlr_IsPowerCharged();
    long PawnPlr_IsQTEFading();
    long PawnPlr_IsQTESuccess();
    long PawnPlr_IsReloadAnimFinished();
    long PawnPlr_IsRunning();
    long PawnPlr_IsSheathingGun();
    long PawnPlr_IsSheathingKatana();
    long PawnPlr_IsSheathingNeeded();
    long PawnPlr_IsShootFinished();
    long PawnPlr_IsSlashFinished();
    long PawnPlr_IsSpecialPowerActivated(long);
    long PawnPlr_IsStabFinished();
    long PawnPlr_IsSwordDisplayed();
    long PawnPlr_IsSwordFirstDrawing();
    long PawnPlr_IsTargetAccessible();
    long PawnPlr_IsTrailActive();
    void PawnPlr_JumpEnd();
    void PawnPlr_JumpStart();
    void PawnPlr_KatanaActivate(long);
    void PawnPlr_Kill();
    long PawnPlr_LastInit(ViD_tt_Stock_&);
    float PawnPlr_LastMoneyAddedTimeGet();
    void PawnPlr_LastMoneyAddedTimeSet(float);
    void PawnPlr_LastMoneyAdded();
    float PawnPlr_LastMoneyEarnedTime();
    void PawnPlr_LastMoneyTreated();
    void PawnPlr_LaunchCrossingDoorTrack();
    void PawnPlr_LaunchDashedLiftTrack();
    void PawnPlr_LaunchDoorDeviceTrack();
    void PawnPlr_LaunchFinishKillTrack();
    void PawnPlr_LaunchImpactTrack();
    void PawnPlr_LaunchLiftedTrack();
    void PawnPlr_LaunchNormalTrack();
    void PawnPlr_LaunchObstacleCrossTrack();
    void PawnPlr_LaunchParriedTrack();
    long PawnPlr_LoseKatana();
    void PawnPlr_MDF_ActionApplySet(long);
    long PawnPlr_MoneyNeedToBeAddedGet();
    void PawnPlr_MoneyNeedToBeAddedSetTrue();
    void PawnPlr_Move();
    void PawnPlr_NotifyDashLiftKnockback();
    void PawnPlr_NotifyEarthquake();
    void PawnPlr_NotifyEnemyKilled(float);
    void PawnPlr_NotifyFallClimbInputQTE();
    void PawnPlr_NotifyLiftFinished();
    void PawnPlr_NotifyLiftSucceed();
    void PawnPlr_NotifyMeleeAttackStart();
    void PawnPlr_NotifyQTESpam();
    void PawnPlr_NotifyReceivingLiftAttack(long);
    void PawnPlr_NotifyShockwave();
    void PawnPlr_NotifyShoot();
    void PawnPlr_OrientKatana(long);
    long PawnPlr_OwnArmorUpgradeType(long);
    long PawnPlr_OwnFK(long, long);
    long PawnPlr_OwnUpLife(long);
    long PawnPlr_ParadeSlashAuthorised();
    void PawnPlr_ParadeSlashEnd();
    void PawnPlr_ParadeSlashStart();
    void PawnPlr_ParadeSlashUpdate();
    void PawnPlr_ParryStart();
    void PawnPlr_ParryWithKatanaUpdate();
    void PawnPlr_PatchKatanaDamage(object*, long&, long);
    long PawnPlr_PawnSeesObstacle();
    void PawnPlr_PlayAnimImpact(float);
    void PawnPlr_PlayAnimParadeHitOffensiveSucceed();
    void PawnPlr_PlayAnimParadeHitOffensive();
    void PawnPlr_PlayAnimParadeHit();
    void PawnPlr_PlayAnimSlashCountered(float);
    void PawnPlr_PlayAnimSlashParried();
    void PawnPlr_PlayCrossDoorInto(long);
    void PawnPlr_PlayCrossDoorLoop(long);
    void PawnPlr_PlayCrossDoorOuto(long);
    void PawnPlr_PlayDoorDeviceHack();
    void PawnPlr_PlayFFLockSound();
    void PawnPlr_PlayFootSteps(float);
    void PawnPlr_PlayHitIngredient();
    void PawnPlr_PlayImpactSound();
    void PawnPlr_PlayKatanaDrawSound();
    void PawnPlr_PlayLockSound();
    void PawnPlr_PlayMixPan(long, long, long);
    long PawnPlr_PlaySoundFromBank(MDF*, long);
    long PawnPlr_PlaySoundFromKatanaBank(long);
    void PawnPlr_Play_BashDoorSlash(long, long);
    void PawnPlr_Play_ButtonOn();
    void PawnPlr_Play_ChargedPower(long, long, long);
    void PawnPlr_Play_CrossDoorSimple(long);
    void PawnPlr_Play_DeathFall();
    void PawnPlr_Play_Death();
    void PawnPlr_Play_DeskButtonOn();
    void PawnPlr_Play_DesynchroSwitchWMP();
    void PawnPlr_Play_Dodge(long);
    void PawnPlr_Play_Draw();
    void PawnPlr_Play_FFShoot(float);
    void PawnPlr_Play_Fall_Climb_FailLoop();
    void PawnPlr_Play_Fall_Climb_Fail();
    void PawnPlr_Play_Fall_Climb_Success();
    void PawnPlr_Play_Fall_Climb();
    void PawnPlr_Play_FirstDraw();
    void PawnPlr_Play_FirstSheathKatana();
    void PawnPlr_Play_FirstSheath_Sound();
    void PawnPlr_Play_GrabbedParry();
    void PawnPlr_Play_GrabbedWait();
    void PawnPlr_Play_Grabbed(long, long);
    void PawnPlr_Play_HUDComboHit(long);
    void PawnPlr_Play_Hitted();
    void PawnPlr_Play_IngredientHit(long);
    void PawnPlr_Play_KatanaEndPosesMixOff();
    void PawnPlr_Play_Lifted();
    void PawnPlr_Play_MoveDeskLever();
    void PawnPlr_Play_MoveLeverDownUp();
    void PawnPlr_Play_MoveLeverUpDown();
    void PawnPlr_Play_MoveRailSwitchDownUp();
    void PawnPlr_Play_MoveRailSwitchUpDown();
    void PawnPlr_Play_Obstacle_Climb();
    void PawnPlr_Play_Obstacle_Cross_LowOver();
    void PawnPlr_Play_Obstacle_Cross_Low();
    void PawnPlr_Play_Obstacle_Cross();
    void PawnPlr_Play_Obstacle_Fall();
    void PawnPlr_Play_Obstacle_Jump_Failure();
    void PawnPlr_Play_Obstacle_Jump_Start();
    void PawnPlr_Play_Obstacle_Jump_Success();
    void PawnPlr_Play_ParryKatanaStances();
    void PawnPlr_Play_PowerCharge_Sound();
    void PawnPlr_Play_PowerCharge();
    void PawnPlr_Play_PowerGun_Sound();
    void PawnPlr_Play_PowerSlashAttack(long, long);
    void PawnPlr_Play_Rearm();
    void PawnPlr_Play_ReloadOneBullet();
    void PawnPlr_Play_Reload();
    void PawnPlr_Play_SheathGun();
    void PawnPlr_Play_SheathOrDrawKatana(long);
    void PawnPlr_Play_ShieldCounter_Sound();
    void PawnPlr_Play_ShockwaveLight_Sound();
    void PawnPlr_Play_ShockwaveStrong_Sound();
    void PawnPlr_Play_Shoot();
    void PawnPlr_Play_StabAttack();
    void PawnPlr_Play_StopReloadOneBullet();
    void PawnPlr_Play_Stunned();
    void PawnPlr_Play_SynchroButtonOn();
    void PawnPlr_Play_SynchroDeskButtonOn();
    void PawnPlr_Play_SynchroDeskLever();
    void PawnPlr_Play_SynchroLeverDown();
    void PawnPlr_Play_SynchroLeverUp();
    void PawnPlr_Play_SynchroRailSwitchDown();
    void PawnPlr_Play_SynchroRailSwitchUp();
    void PawnPlr_Play_SynchroSwitchWMPRotate();
    void PawnPlr_Play_SynchroSwitchWMP();
    void PawnPlr_Play_TechDeskButtonBg();
    void PawnPlr_Play_TechDeskButton();
    void PawnPlr_Play_TechDeskPDA();
    void PawnPlr_Play_WaitBashDoor(long);
    void PawnPlr_Play_WaitGun();
    void PawnPlr_Play_WaitNeutral();
    void PawnPlr_PowerChargeEnd();
    void PawnPlr_PowerChargeStart();
    void PawnPlr_PowerChargeUpdate();
    void PawnPlr_Power_EarthquakeEnd();
    void PawnPlr_Power_EarthquakeStart();
    void PawnPlr_Power_EarthquakeUpdate();
    long PawnPlr_Power_IsStrongCharge();
    void PawnPlr_Power_LiftEnd();
    void PawnPlr_Power_LiftStart();
    void PawnPlr_Power_LiftUpdate();
    void PawnPlr_Power_ShockwaveEnd();
    void PawnPlr_Power_ShockwaveLaunch();
    void PawnPlr_Power_ShockwaveStart();
    void PawnPlr_Power_ShockwaveUpdate();
    void PawnPlr_ProcessAnimSignal();
    void PawnPlr_RegisterCollideBreakable(object);
    void PawnPlr_ReleaseWeapon(object);
    void PawnPlr_ReloadBlendStart();
    void PawnPlr_ReloadBlendStop();
    void PawnPlr_ReloadInventory();
    long PawnPlr_ReloadOneBullet();
    float PawnPlr_ReloadTimeGet();
    void PawnPlr_ReserveFinishKillArea();
    long PawnPlr_ReserveInteractionArea();
    void PawnPlr_ResetAttackIntel();
    void PawnPlr_ResetFinishKillArea(long);
    void PawnPlr_ResetHorizontalParry();
    void PawnPlr_ResetInteractionArea();
    void PawnPlr_ResetInventory();
    void PawnPlr_ResetKatanaPosing();
    void PawnPlr_ResetObstacleType();
    void PawnPlr_ResetUpdatePanGun();
    void PawnPlr_Reset();
    void PawnPlr_Respawn();
    void PawnPlr_SaveInventory();
    void PawnPlr_ScriptedActionEnd();
    void PawnPlr_ScriptedActionStart();
    void PawnPlr_SetAmmoUpgrade(long, long);
    void PawnPlr_SetCenteredSlashFlag(long);
    void PawnPlr_SetCombatMode();
    void PawnPlr_SetCrossing(long);
    void PawnPlr_SetDebugSlash(long);
    void PawnPlr_SetDifficultyLevel(long);
    void PawnPlr_SetDodgeDamage(long);
    void PawnPlr_SetDodgeDir(vector);
    void PawnPlr_SetExplorationMode();
    void PawnPlr_SetFFMode(long);
    void PawnPlr_SetFallClimbing(long);
    void PawnPlr_SetFollowGao(long);
    void PawnPlr_SetGeeaManager(object);
    void PawnPlr_SetHasteMode(long);
    long PawnPlr_SetHooking(ViD_tt_Stock_&);
    void PawnPlr_SetInDamageZone(long);
    void PawnPlr_SetInDangerMode();
    void PawnPlr_SetInTutoPreparation(long);
    void PawnPlr_SetInfiniteAmmo(long, long);
    void PawnPlr_SetInputGiven(long);
    void PawnPlr_SetKatanaHelpherPos(float);
    void PawnPlr_SetKatanaUsed(long);
    void PawnPlr_SetKeepInteractionMode(long);
    void PawnPlr_SetLastMoneyEarnedTime(float);
    void PawnPlr_SetMagnumInfiniteAmmoArea(long);
    void PawnPlr_SetMagnumUsed(long);
    void PawnPlr_SetMoneyJustEarned(long);
    void PawnPlr_SetMoneyLastEarned(long);
    void PawnPlr_SetMoney(long);
    void PawnPlr_SetNewWeapon(long);
    void PawnPlr_SetOneOneSet(long);
    void PawnPlr_SetOrderWeapon(long);
    void PawnPlr_SetQTEFailed(long);
    void PawnPlr_SetRefillLifeMode(long);
    void PawnPlr_SetSlidingInertia(vector);
    long PawnPlr_SetSoundFromBank(MDF*, long, long);
    void PawnPlr_SetToken(long);
    void PawnPlr_SetUpLife(long, long);
    void PawnPlr_SetUpgradeFK(long, long);
    void PawnPlr_SetUseBaseKatana(long);
    void PawnPlr_SetZdeActive(long);
    void PawnPlr_SetZoneDamage(float);
    void PawnPlr_SetupUniversWeaponMask();
    long PawnPlr_SetupWeaponMsk(ViD_tt_Stock_&);
    void PawnPlr_Sfx_ComboCharge_SetDisplay(long, long);
    void PawnPlr_Sfx_ComboCharge_SetScale(float);
    void PawnPlr_Sfx_ComboFilter_SetDisplay(long);
    void PawnPlr_Sfx_CounteredBigHit();
    void PawnPlr_Sfx_CounteredBigPlusHit();
    void PawnPlr_Sfx_CounteredHit();
    void PawnPlr_Sfx_Filter(long, long);
    void PawnPlr_Sfx_FinishKill(long, long);
    void PawnPlr_Sfx_GrabHit();
    void PawnPlr_Sfx_HitGround();
    void PawnPlr_Sfx_Hit();
    void PawnPlr_Sfx_KatanaParryBroken();
    void PawnPlr_Sfx_KatanaParry();
    void PawnPlr_Sfx_Lifted(long);
    void PawnPlr_Sfx_Parry();
    void PawnPlr_Sfx_SlashScreen();
    void PawnPlr_ShieldCounterEnd();
    float PawnPlr_ShieldCounterPowerGet();
    void PawnPlr_ShieldCounterStart();
    void PawnPlr_ShieldCounterUpdate();
    long PawnPlr_ShootBulletToward(vector, long, float);
    long PawnPlr_ShootBullet(vector, float);
    void PawnPlr_ShootEnd();
    void PawnPlr_ShootStart();
    void PawnPlr_Shoot(vector, long);
    void PawnPlr_ShowArmsAndWeapons();
    long PawnPlr_SimpleSlashIsFinished();
    void PawnPlr_SlashEnd();
    void PawnPlr_SlashFinishKill();
    void PawnPlr_SlashIngredientStart();
    void PawnPlr_SlashStart();
    void PawnPlr_SlashUpdate();
    void PawnPlr_SlowMotion_SetAffectedMode(long);
    void PawnPlr_Sound_ComboNotify();
    void PawnPlr_Sound_GuardBreaker();
    void PawnPlr_Sound_KatanaParry();
    void PawnPlr_Sound_PlayDashLift();
    void PawnPlr_Sound_PlayHiddenMoveImpact();
    void PawnPlr_Sound_PlayStabImpact();
    void PawnPlr_SpecialPowerActivate(long, long);
    void PawnPlr_StabEnd();
    void PawnPlr_StabStart();
    void PawnPlr_StabUpdate();
    void PawnPlr_StartControlled(long);
    void PawnPlr_StartGrabbed();
    long PawnPlr_StartReloading();
    void PawnPlr_StartSlowMoMix();
    void PawnPlr_StartSynchro();
    void PawnPlr_StopAdditiveTrack();
    void PawnPlr_StopControlled();
    void PawnPlr_StopDashFX();
    void PawnPlr_StopDash();
    void PawnPlr_StopFK();
    void PawnPlr_StopGrabbed();
    void PawnPlr_StopInteraction();
    void PawnPlr_StopPowerSlashChargeFX();
    void PawnPlr_StopPowerSlashChargedFX();
    void PawnPlr_StopReloadMix();
    void PawnPlr_StopReloadOneBullet();
    void PawnPlr_StopSlowMoMix();
    long PawnPlr_StopSoundFromBank(MDF*, long);
    long PawnPlr_StopSoundInstance(long);
    void PawnPlr_StopSynchro();
    void PawnPlr_Stop_PowerCharge_Sound();
    void PawnPlr_Stop_PowerGun_Sound();
    void PawnPlr_SwitchGunSwordDisplay();
    void PawnPlr_SwitchToWeapon(long);
    void PawnPlr_TagGrid();
    void PawnPlr_Teleport(ViD_tt_Stock_&);
    void PawnPlr_TickZoneDamage();
    void PawnPlr_TrailGeneratorSetActivity(long);
    void PawnPlr_TrailGeneratorUpdate();
    void PawnPlr_TrailInitActivity();
    void PawnPlr_TrailInitialize();
    void PawnPlr_TrailSetActivity(long, float, long);
    void PawnPlr_TrailStabSetActivity(long, float);
    void PawnPlr_TrailUpdate();
    void PawnPlr_TrainMoveCompute(vector);
    void PawnPlr_TrainRumble(float);
    long PawnPlr_TreatGrabHit(long, long);
    void PawnPlr_UntagGrid();
    void PawnPlr_UpdateAbilityToParryAttack();
    void PawnPlr_UpdateAnimSpeed();
    void PawnPlr_UpdateFallingBelowWorld();
    vector PawnPlr_UpdateGrabMove();
    void PawnPlr_UpdateHUDAfterShoot(MDF*);
    void PawnPlr_UpdateHealth();
    vector PawnPlr_UpdateJump();
    void PawnPlr_UpdateKatanaVisualUpgrade();
    void PawnPlr_UpdateMoveDuringImpact(long);
    long PawnPlr_UpdateReloading();
    void PawnPlr_UpdateRollingMoney();
    void PawnPlr_UpdateSecto();
    void PawnPlr_UpdateSfx();
    vector PawnPlr_UpdateSnap();
    void PawnPlr_UpdateStabBlend();
    void PawnPlr_UpdateState();
    vector PawnPlr_UpdateSynchro();
    void PawnPlr_UpdateTargetAccesibility();
    void PawnPlr_UpdateWMPArms(long);
    void PawnPlr_UpdateWMPPowerChargeArms();
    void PawnPlr_UpdateWaitGun();
    void PawnPlr_WMPKatanaStart(long);
    void PawnPlr_WMPKatanaUpdate();
    void PawnPlr_WMPMixOFF();
    void PawnPlr_WMPPowerChargeKatanaUpdate();
    void PawnPlr_WMPUpdateBlend(long);
    void PawnPlr_WaitKatanaEnd();
    void PawnPlr_WaitWithKatanaUpdateDuringPowerSlash();
    void PawnPlr_WaitWithKatanaUpdate();
    void PawnPlr_WeaponReinitGoodHand();
    void PawnPlr_WeaponSwitchHand(long);
    long Pawnplr_GetNewWeapon();
    long TExec_AttachObjectToPlayer(ViD_tt_Stock_&);
    long TExec_DettachObjectFromPlayer(ViD_tt_Stock_&);
    long TExec_DrawKatana(ViD_tt_Stock_&);
    long TExec_FallClimb_Enter(ViD_tt_Stock_&);
    long TExec_FallClimb_Leave(ViD_tt_Stock_&);
    long TExec_ObstacleCross_Enter(ViD_tt_Stock_&);
    long TExec_ObstacleCross_Leave(ViD_tt_Stock_&);
    long TExec_PlayerGiveAmmo(ViD_tt_Stock_&);
    long TExec_PlayerSetInfiniteAmmo(ViD_tt_Stock_&);
    long TExec_SectorsToKeepActive(ViD_tt_Stock_&);
    long TExec_TeleportPlayer(ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_AddMixes(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_AfterApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_ApplyTransformations(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_BeforeApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_FinishKillHit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_Magma(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_Sfx(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_Sound(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_SetHooking(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_SetupWeaponMsk(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_AttachObjectToPlayer(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DettachObjectFromPlayer(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DrawKatana(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_FallClimb_Enter(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_FallClimb_Leave(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ObstacleCross_Enter(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ObstacleCross_Leave(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PlayerGiveAmmo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PlayerSetInfiniteAmmo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SectorsToKeepActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_TeleportPlayer(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_HasAlreadyShot(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerAddKatanaUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyArmorUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyExtraLifeUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyFinishKillUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyKatanaUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyLifeBonus(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuySpecChestKey(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyWeaponUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerChapterAchieve(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerDisplayGameOver(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerGiveAllBookieUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerGiveAllGunUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerGiveAllSpecialPowerUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerGiveSpecialPower(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerLaunchScriptedAction(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerTrainEffectSet(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerUnlockHiddenMove(void*, ViD_tt_Stock_&);
    long TTest_HasAlreadyShot(ViD_tt_Stock_&);
    long Texec_PlayerAddKatanaUpgrade(ViD_tt_Stock_&);
    long Texec_PlayerBuyArmorUpgrade(ViD_tt_Stock_&);
    long Texec_PlayerBuyExtraLifeUpgrade(ViD_tt_Stock_&);
    long Texec_PlayerBuyFinishKillUpgrade(ViD_tt_Stock_&);
    long Texec_PlayerBuyKatanaUpgrade(ViD_tt_Stock_&);
    long Texec_PlayerBuyLifeBonus(ViD_tt_Stock_&);
    long Texec_PlayerBuySpecChestKey(ViD_tt_Stock_&);
    long Texec_PlayerBuyWeaponUpgrade(ViD_tt_Stock_&);
    long Texec_PlayerChapterAchieve(ViD_tt_Stock_&);
    long Texec_PlayerDisplayGameOver(ViD_tt_Stock_&);
    long Texec_PlayerGiveAllBookieUpgrade(ViD_tt_Stock_&);
    long Texec_PlayerGiveAllGunUpgrade(ViD_tt_Stock_&);
    long Texec_PlayerGiveAllSpecialPowerUpgrade(ViD_tt_Stock_&);
    long Texec_PlayerGiveSpecialPower(ViD_tt_Stock_&);
    long Texec_PlayerLaunchScriptedAction(ViD_tt_Stock_&);
    long Texec_PlayerTrainEffectSet(ViD_tt_Stock_&);
    long Texec_PlayerUnlockHiddenMove(ViD_tt_Stock_&);
};


void RS2_Pawn_Player_libs::PawnPlr_ScriptedActionEnd() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_StopControlled();
    ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetCamera()))->CamFPS_StopControlled();
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetScriptedActionID() == 0) {
        PawnPlr_DisplaySword(0);
    }
}

void RS2_Pawn_Player_libs::PawnPlr_ParadeSlashUpdate() {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_initVars + 0x5d0) = -DegToRad(m_scr, ObjFromPtr(m_obj), 35.0f);
    float ratio = ACT_ItemCurTimeRatioGet_C((ACT*)*(void**)((char*)m_vars + 0x18));
    *(float*)((char*)m_initVars + 0x5d4) = MTH_FloatBlend_C(*(float*)((char*)m_initVars + 0x5d0), DegToRad(m_scr, ObjFromPtr(m_obj), 35.0f), MTH_FloatCurve_C((MTH_tt_Curve*)*(void**)((char*)m_initVars + 0x530), ratio));
    if (PawnPlr_ApplyPowerSlashDamages(0.2f, 1)) {
        *(long*)((char*)m_initVars + 0x58c) = COLOR_SetRGBA_C(0xff, 0x8f, 0x3f, 0xff);
    }
    RS2_PlayerController_libs* pc = (RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c));
    if (pc->PC_IsWMPActive()) {
        vector w = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetWMPAngles(1);
        if (w.y > 0.5f) {
            *(long*)((char*)m_initVars + 0x4ec) = 2;
        } else if (w.y < -0.5f) {
            *(long*)((char*)m_initVars + 0x4ec) = 1;
        }
    }
    PawnPlr_TrailUpdate();
}

class RS2_InputManager_libs {
public:
    vector InputManager_GetWMPSlashStartPos();
    vector InputManager_GetWMPSlashEndPos();
};
class RS2_EnemyManager_libs {
public:
    void EnemyManager_ProcessPlayerStartMeleeAttack();
};
float TIME_Get_C();
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
void CAM_View2Dto3D_C(long cam, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
float MTH_FloatLimit_C(float v, float lo, float hi);
long OBJ_ControlTest_C(OBJ* o, long f);
float OBJ_Dist_C(OBJ* a, OBJ* b);
inline vector PSS_View2Dto3D(vector& v) { vector r; CAM_View2Dto3D_C(0, &v, &r); return r; }
inline vector PSS_Normed(const vector& v) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&v, &r); return r; }
inline void PSS_Normalize(const vector& v, vector& out) { MTH_VecNormalize_C((MTH_tt_Vector3*)&v, &out); }
inline float PSS_AngleOf(vector& a, const vector& b, const vector& c) { return MTH_VecAngle_C(&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c); }
#define PSS_PC() ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))

// NONMATCHING: 99.1% register choice (r3/r4) for the m_initVars+0x724 store
void RS2_Pawn_Player_libs::PawnPlr_ParadeSlashStart() {
    SCR2CPP_Context ctx(m_scr);
    Actor_DamageContextOut_Reset();
    *(long*)((char*)m_initVars + 0x2c) = 1;
    *(long*)((char*)m_initVars + 0x30) = 1;
    *(long*)((char*)m_initVars + 0x38) = PSS_PC()->PC_GetNunchukDirection();
    *(long*)((char*)m_initVars + 0x3c) = 2;
    *(float*)((char*)m_initVars + 0x60) = TIME_Get_C();
    *(float*)((char*)m_initVars + 0x58) = PSS_PC()->PC_GetSlashPowerIntensity();
    long snd = 0xb;
    *(long*)((char*)m_initVars + 0x28) = 2;
    *(float*)((char*)m_initVars + 0x5c) = 29.0f * *(float*)((char*)m_initVars + 0x1e24);
    SCR* inp = PSS_PC()->PC_GetInput();
    vector sPos;
    vector ePos;
    sPos = ((RS2_InputManager_libs*)SCR_go_GetNativeObject(inp))->InputManager_GetWMPSlashStartPos();
    ePos = ((RS2_InputManager_libs*)SCR_go_GetNativeObject(inp))->InputManager_GetWMPSlashEndPos();
    sPos.z = 1.0f;
    ePos.z = 1.0f;
    if (!PSS_PC()->PC_IsWMPActive()) {
        switch (*(long*)((char*)m_initVars + 0x38)) {
        case 2:
            sPos = vector(0.0f, 0.5f, 1.0f);
            ePos = vector(1.0f, 0.5f, 1.0f);
            break;
        case 1:
            sPos = vector(1.0f, 0.5f, 1.0f);
            ePos = vector(0.0f, 0.5f, 1.0f);
            break;
        case 8:
            sPos = vector(0.5f, 0.0f, 1.0f);
            ePos = vector(0.5f, 1.0f, 1.0f);
            snd = 0x7;
            break;
        default:
            sPos = vector(0.0f, 0.5f, 1.0f);
            ePos = vector(1.0f, 0.5f, 1.0f);
            break;
        }
    }
    *(vector*)((char*)m_initVars + 0x7c) = ePos - sPos;
    PawnPlr_PlaySoundFromBank((MDF*)*(void**)((char*)m_initVars + 0x8c4), snd);
    if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)((char*)m_initVars + 0x7c))) {
        return;
    }
    *(vector*)((char*)m_initVars + 0x70) = PSS_Normed(PSS_View2Dto3D(ePos) - PSS_View2Dto3D(sPos));
    if (*(long*)((char*)m_initVars + 0x4c0) != 0) {
        vector delta = ePos - sPos;
        delta.z = 1.0f;
        sPos = vector(0.5f, 0.5f, 1.0f);
        ePos = sPos + delta;
        ePos.z = 1.0f;
        PawnPlr_GetSlashScreenInAndOut(sPos, ePos);
        *(vector*)((char*)m_initVars + 0x5b8) = sPos;
        *(vector*)((char*)m_initVars + 0x5c4) = ePos;
    }
    if (ePos != sPos) {
        vector dir;
        PSS_Normalize(ePos - sPos, dir);
        float ang = PSS_AngleOf(dir, vector(1.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 1.0f));
        float tol = 0.5f;
        if (*(float*)((char*)m_initVars + 0x58) > 0.75f) {
            tol = 0.2f;
        }
        switch (*(long*)((char*)m_initVars + 0x38)) {
        case 1:
            if (ang >= 0.0f) {
                ang = MTH_FloatLimit_C(ang, 3.1415927f - tol, 3.1415927f + tol) - 3.1415927f;
            } else if (ang < 0.0f) {
                ang = MTH_FloatLimit_C(ang, -3.1415927f - tol, -3.1415927f + tol);
                ang += 3.1415927f;
            }
            break;
        case 2:
            ang = MTH_FloatLimit_C(ang, -tol, tol);
            break;
        case 8:
            ang = MTH_FloatLimit_C(ang, -1.5707964f - tol, -1.5707964f + tol);
            ang += 1.5707964f;
            break;
        case 4:
            if (*(float*)((char*)m_initVars + 0x5c4) < 0.5f) {
                ang = ang - 2.3561945f;
            } else {
                ang = MTH_FloatLimit_C(ang, 1.5707964f - tol, 1.5707964f + tol);
            }
            break;
        default:
            ang = 0.0f;
            break;
        }
        *(float*)((char*)m_initVars + 0x4c8) = -ang;
    }
    if (!PSS_PC()->PC_IsWMPActive() && PSS_PC()->PC_GetCurrentInputDevice() != 3) {
        *(long*)((char*)m_initVars + 0x4b8) = 1;
    }
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_ProcessPlayerStartMeleeAttack();
    if (OBJ_ControlTest_C(m_obj, 0x20) != 0) {
        PawnPlr_TrailSetActivity(1, 0.27f, 0);
    }
    PawnPlr_DisplayGun(0);
    PawnPlr_DisplaySword(1);
    *(long*)((char*)m_initVars + 0x8d8) = 0;
    if (*(long*)((char*)m_initVars + 0x4b8) != 0) {
        PawnPlr_Play_PowerSlashAttack(*(long*)((char*)m_initVars + 0x38), *(long*)((char*)m_initVars + 0x3c));
    }
    float minDist = 1.5f;
    object lk = PSS_PC()->PC_GetLockedTarget();
    if (lk.m_handle != 0) {
        OBJ* mdf = OBJ_GetModifier(m_scr, *(object*)&m_obj, lk, lbl_1_bss_720);
        if (mdf != 0 && ((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Actor_IsDead() != 0) {
            return;
        }
        *(float*)((char*)m_initVars + 0x724) = 15.0f;
        float maxDist = 3.6f;
        if (OBJ_Dist_C(m_obj, (OBJ*)lk.m_handle) > minDist && OBJ_Dist_C(m_obj, (OBJ*)lk.m_handle) < maxDist) {
            PawnPlr_ApplySnap(lk);
        }
    }
}

void RS2_Pawn_Player_libs::PawnPlr_ParadeSlashEnd() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_TrailSetActivity(0, 0.0f, 0);
}

// NONMATCHING: 99.5% vector return temp copy (original has an extra temp slot)
void RS2_Pawn_Player_libs::PawnPlr_UpdateWaitGun() {
    SCR2CPP_Context ctx(m_scr);
    vector v1 = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetCrosshairPos();
    float fx = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetCursorXAngle(v1);
    vector v2 = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetCrosshairPos();
    float fy = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetCursorYAngle(v2);
    *(float*)((char*)m_initVars + 0xa94) = fx / 0.61f;
    *(float*)((char*)m_initVars + 0xa98) = fy / 0.34f;
    *(float*)((char*)m_initVars + 0xa94) = fAvgUpdate(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_initVars + 0x958), *(float*)((char*)m_initVars + 0xa94), 0.1f, TIME_GetDT_C());
    *(float*)((char*)m_initVars + 0xa98) = fAvgUpdate(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_initVars + 0x964), *(float*)((char*)m_initVars + 0xa98), 0.1f, TIME_GetDT_C());
}

void RS2_Pawn_Player_libs::PawnPlr_ResetUpdatePanGun() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Pawn_Player_libs::PawnPlr_ShootStart() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_WeaponReinitGoodHand();
    PawnPlr_DisplayGun(1);
    PawnPlr_DisplaySword(0);
    PawnPlr_Shoot(((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetAimedDirection(), 0);
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_LaunchRumble(1.0f, 0.2f);
    long gun = PawnPlr_GetGun();
    long r30 = MTH_IntRand_C(0, 2);
    float ffr = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetForceFeedBackRatio();
    ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetCamera()))->CamFPS_RequestShake(r30 + 0xc, ffr, 0.0f);
    long cur, nb;
    nb = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetNbBullet();
    cur = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine();
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_SetAmmo(cur, nb, -1, 0);
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_GunFire(0);
    float bpm = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetBulletPerMagazine();
    float curF = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine();
    if ((curF / bpm) <= 0.2f) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_GunFireNearEmpty();
    }
}

void RS2_Pawn_Player_libs::PawnPlr_ShootEnd() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0xaac) = -1;
}

long RS2_Pawn_Player_libs::PawnPlr_StartReloading() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x8b0) = 1;
    PawnPlr_WeaponReinitGoodHand();
    long gun = PawnPlr_GetGun();
    float t = PawnPlr_ReloadTimeGet();
    PawnPlr_Play_Reload();
    long nb, cur;
    long ret = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->vs63(t);
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_GunReload();
    if (*(unsigned long*)((char*)m_initVars + 0x7e0) == *(unsigned long*)((char*)m_initVars + 0x7f0)) {
        ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_FlushMagazine();
        nb = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetNbBullet();
        cur = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine();
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_SetAmmo(cur, nb, -1, 0);
    }
    return ret;
}

// NONMATCHING: 79.9% control flow only partly reconstructed (branches around 0x826C/0x8378 unverified)
long RS2_Pawn_Player_libs::PawnPlr_UpdateReloading() {
    SCR2CPP_Context ctx(m_scr);
    long gun = PawnPlr_GetGun();
    unsigned long c0 = *(unsigned long*)((char*)m_initVars + 0x7e0);
    if (c0 == *(unsigned long*)((char*)m_initVars + 0x7e4) || c0 == *(unsigned long*)((char*)m_initVars + 0x7f4)) {
        if (*(long*)((char*)m_initVars + 0x8b0) != 0) {
            if (c0 == *(unsigned long*)((char*)m_initVars + 0x7e4)) {
                if (ACT_ItemCurTimeRatioGet_C((ACT*)*(void**)((char*)m_vars + 0x18)) > 0.5f) {
                    *(long*)((char*)m_initVars + 0x8b0) = 0;
                    ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_ReloadInstantWithoutAnim();
                    long nb = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetNbBullet();
                    long cur = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine();
                    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_SetAmmo(cur, nb, -1, 0);
                    float bpm = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetBulletPerMagazine();
                    float cf = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine();
                    if ((cf / bpm) > 0.2f) {
                        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_GunEndReload();
                    }
                    goto L813C;
                }
            }
        }
        if (c0 == *(unsigned long*)((char*)m_initVars + 0x7f4)) {
            if (ACT_ItemCurTimeRatioGet_C((ACT*)*(void**)((char*)m_vars + 0x18)) > 0.45f) {
                *(long*)((char*)m_initVars + 0x8b0) = 0;
                ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_ReloadInstantWithoutAnim();
                long nb = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetNbBullet();
                long cur = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine();
                ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_SetAmmo(cur, nb, -1, 0);
                float bpm = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetBulletPerMagazine();
                float cf = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine();
                if ((cf / bpm) > 0.2f) {
                    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_GunEndReload();
                }
            }
        }
    }
L813C:
    if (*(unsigned long*)((char*)m_initVars + 0x7e0) == *(unsigned long*)((char*)m_initVars + 0x7f0)) {
        float a = ACT_ItemCurTimeRatioGet_C((ACT*)*(void**)((char*)m_vars + 0x18));
        if (a > 0.5f) {
            if (a >= 0.55f) {
                if (a < 0.6f) {
                    *(long*)((char*)m_initVars + 0x8b0) = 0;
                }
            } else {
                if (*(long*)((char*)m_initVars + 0x8b0) != 0) {
                    ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->vs64();
                    long nb = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetNbBullet();
                    long cur = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine();
                    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_SetAmmo(cur, nb, -1, 0);
                    float bpm = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetBulletPerMagazine();
                    float cf = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine();
                    if ((cf / bpm) > 0.2f) {
                        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_GunEndReload();
                    }
                }
            }
        }
    }
    if (*(unsigned long*)((char*)m_initVars + 0x7e0) == *(unsigned long*)((char*)m_initVars + 0x7f8) && *(long*)((char*)m_initVars + 0x8b0) != 0) {
        if (ACT_ItemCurTimeRatioGet_C((ACT*)*(void**)((char*)m_vars + 0x18)) > 0.5f) {
            float bpm = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetBulletPerMagazine();
            float cf = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine();
            if ((cf / bpm) > 0.2f) {
                ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_GunEndReload();
            }
        }
    }
    return 0;
}

void RS2_Pawn_Player_libs::PawnPlr_StopReloadMix() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0xaa0) > 0) {
        ACT_MixOff_C((ACT*)*(void**)((char*)m_vars + 0x18), *(long*)((char*)m_initVars + 0xaa0));
        *(long*)((char*)m_initVars + 0xaa0) = -1;
        *(float*)((char*)m_initVars + 0x8f4) = -1.0f;
    }
}

long RS2_Pawn_Player_libs::PawnPlr_ReloadOneBullet() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_Play_ReloadOneBullet();
    long gun = PawnPlr_GetGun();
    long nb, cur;
    long ret = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->vs64();
    nb = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetNbBullet();
    cur = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->Weapon_GetCurrentBulletInMagazine();
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_SetAmmo(cur, nb, -1, 0);
    return ret;
}

void RS2_Pawn_Player_libs::PawnPlr_StopReloadOneBullet() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_Play_StopReloadOneBullet();
    ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)PawnPlr_GetGun()))->vs65();
}

void RS2_Pawn_Player_libs::PawnPlr_ReloadBlendStart() {
    SCR2CPP_Context ctx(m_scr);
    long anim = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)PawnPlr_GetGun()))->Weapon_GetReloadAnimID();
    if (anim != -1) {
        Pawn_PlayAnim(anim + 1, 1, 1.0f);
        *(long*)((char*)m_initVars + 0x91c) = 1;
    } else {
        PawnPlr_Play_WaitNeutral();
    }
}

void RS2_Pawn_Player_libs::PawnPlr_ReloadBlendStop() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x91c) = 0;
    *(long*)((char*)m_initVars + 0xaac) = -1;
}

// NONMATCHING: 98.1% register allocation of loop variables and this pointer
void RS2_Pawn_Player_libs::PawnPlr_FF_UpdateDisplay(long n) {
    SCR2CPP_Context ctx(m_scr);
    unsigned short* ws = lbl_1_rodata_70F4;
    for (long k = n; k < 9; k++) {
        OBJ* r29 = *(OBJ**)((char*)m_initVars + 0x1e38 + k * 4);
        if (r29 != 0) {
            OBJ* r18 = OBJ_GetModifier(m_scr, ObjFromPtr(m_obj), ObjFromPtr(r29), lbl_1_bss_720);
            while (OBJ_HieGetFather_C(r29) != 0 && r18 == 0) {
                r29 = OBJ_HieGetFather_C(r29);
                r18 = OBJ_GetModifier(m_scr, ObjFromPtr(m_obj), ObjFromPtr(r29), lbl_1_bss_720);
            }
            vector p;
            r18 = OBJ_MDFGet_C(r29, 6, 0);
            OBJ_PosGet_C(r29, &p);
            if (r18 != 0) {
                if (SCR_IsModel_C((SCR*)OBJ_MDFGet_C(r29, 0, 0), lbl_1_bss_734)) {
                    OBJ* sk = SKL_ObjGetByChannel_C((SKL*)r18, 2);
                    if (sk != 0) {
                        vector t;
                        OBJ_PosGet_C(sk, &t);
                        p = t;
                    }
                } else {
                    OBJ* sk = SKL_ObjGetByChannel_C((SKL*)r18, 0x1d);
                    vector t;
                    OBJ_PosGet_C(sk, &t);
                    p = t;
                }
                p.z += 0.2f;
            }
            vector q;
            CAM_View3Dto2D_C(0, &p, &q);
            p = q;
            p.y -= 0.1f;
            long r27 = 0;
            for (long i = 0; i < k; i++) {
                OBJ* r19 = *(OBJ**)((char*)m_initVars + 0x1e38 + i * 4);
                if (r19 != 0) {
                    OBJ* r18b = OBJ_GetModifier(m_scr, ObjFromPtr(m_obj), ObjFromPtr(r19), lbl_1_bss_720);
                    while (OBJ_HieGetFather_C(r19) != 0 && r18b == 0) {
                        r19 = OBJ_HieGetFather_C(r19);
                        r18b = OBJ_GetModifier(m_scr, ObjFromPtr(m_obj), ObjFromPtr(r19), lbl_1_bss_720);
                    }
                    if (r19 == r29) {
                        r27++;
                    }
                }
            }
            p.x = p.x + (0.03f * (float)r27 + -0.045f);
            STR_Display_W_C(ws, &p, 0.0f);
        }
    }
}

// NONMATCHING: 97.1% stack layout of the vector temporaries
void RS2_Pawn_Player_libs::PawnPlr_FFTarget_Start() {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_initVars + 0x1e30) = 0.0f;
    *(long*)((char*)m_initVars + 0x1e5c) = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)PawnPlr_GetGun()))->Weapon_BulletInMagazineNextReload();
    long out = 0;
    float f1v = ((RS2_InventoryManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e8c)))->InventoryManager_GetSpecialPowerValue(4, 1, out);
    long r31 = (long)f1v;
    if (out == -1) {
        r31 = 4;
    }
    *(long*)((char*)m_initVars + 0x1e5c) = (long)MTH_FloatMin_C((float)r31, (float)*(long*)((char*)m_initVars + 0x1e5c));
    float f2v = ((RS2_InventoryManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e8c)))->InventoryManager_GetSpecialPowerValue(4, 2, out);
    if (out == -1) {
        f2v = 1.0f;
    }
    if ((unsigned long)(*(long*)((char*)m_initVars + 0x1e64) - 1) <= 1) {
        *(float*)((char*)m_initVars + 0x1e34) = 0.8f * f2v;
        *(long*)((char*)m_initVars + 0x1e60) = 0;
    } else {
        *(float*)((char*)m_initVars + 0x1e34) = 0.5f;
        *(long*)((char*)m_initVars + 0x1e60) = *(long*)((char*)m_initVars + 0x1e5c);
    }
    for (long i = 0; i < r31; i++) {
        *(long*)((char*)m_initVars + 0x1e38 + i * 4) = 0;
    }
    *(long*)((char*)m_initVars + 0x1e68) = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Launch(ObjMe(), 0x4000f, object(), -1, ObjFromHandle(*(long*)((char*)m_initVars + 0x7e0)), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 0.0f, 1.0f, 0);
    PawnPlr_Play_PowerGun_Sound();
}

// NONMATCHING: 98.8% stack layout of the object temporaries
void RS2_Pawn_Player_libs::PawnPlr_FFTarget_Update() {
    SCR2CPP_Context ctx(m_scr);
    float f31;
    float dt = SlowMotion_GetRealDT(m_scr, ObjFromPtr(m_obj));
    *(float*)((char*)m_initVars + 0x1e30) = *(float*)((char*)m_initVars + 0x1e30) + dt;
    if (*(float*)((char*)m_initVars + 0x1e30) < *(float*)((char*)m_initVars + 0x1e34)) {
        return;
    }
    f31 = 1.0f;
    if (*(long*)((char*)m_initVars + 0x1e64) == 0) {
        if (*(long*)((char*)m_initVars + 0x1e60) > 0) {
            if (!MTH_FloatNullEpsilon_C(dt)) {
                f31 = *(float*)((char*)m_initVars + 0x1e30) / *(float*)((char*)m_initVars + 0x1e34);
            }
            long ret = ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetTargettingManager()))->TgtMgr_GetFFAutoTargets(*(long*)((char*)m_initVars + 0x1e60), *(long*)((char*)m_initVars + 0x1e5c) - *(long*)((char*)m_initVars + 0x1e60), *(object*)((char*)m_initVars + 0x1e38), *(object*)((char*)m_initVars + 0x1e3c), *(object*)((char*)m_initVars + 0x1e40), *(object*)((char*)m_initVars + 0x1e44), *(object*)((char*)m_initVars + 0x1e48), *(object*)((char*)m_initVars + 0x1e4c), *(object*)((char*)m_initVars + 0x1e50), *(object*)((char*)m_initVars + 0x1e54), *(object*)((char*)m_initVars + 0x1e58), f31);
            if (ret > 0) {
                PawnPlr_PlayFFLockSound();
            }
            *(long*)((char*)m_initVars + 0x1e60) = *(long*)((char*)m_initVars + 0x1e60) - ret;
        }
    } else if (*(long*)((char*)m_initVars + 0x1e64) == 1) {
        if (*(long*)((char*)m_initVars + 0x1e60) < *(long*)((char*)m_initVars + 0x1e5c)) {
            if (TIME_RealGet_C() - *(float*)((char*)m_initVars + 0x1e6c) > 0.15f) {
                object r = ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetTargettingManager()))->TgtMgr_GetFFPaintingTarget(((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetCrosshairPos(), *(object*)((char*)m_initVars + 0x1e38), *(object*)((char*)m_initVars + 0x1e3c), *(object*)((char*)m_initVars + 0x1e40), *(object*)((char*)m_initVars + 0x1e44), *(object*)((char*)m_initVars + 0x1e48), *(object*)((char*)m_initVars + 0x1e4c), *(object*)((char*)m_initVars + 0x1e50), *(object*)((char*)m_initVars + 0x1e54), *(object*)((char*)m_initVars + 0x1e58));
                if (r.m_handle != 0) {
                    *(object*)((char*)m_initVars + 0x1e38 + *(long*)((char*)m_initVars + 0x1e60) * 4) = r;
                    *(long*)((char*)m_initVars + 0x1e60) = *(long*)((char*)m_initVars + 0x1e60) + 1;
                    *(float*)((char*)m_initVars + 0x1e6c) = TIME_RealGet_C();
                    PawnPlr_PlayFFLockSound();
                }
            }
        }
    } else {
        if (*(long*)((char*)m_initVars + 0x1e60) < *(long*)((char*)m_initVars + 0x1e5c)) {
            if (!MTH_FloatNullEpsilon_C(dt)) {
                f31 = *(float*)((char*)m_initVars + 0x1e30) / *(float*)((char*)m_initVars + 0x1e34);
            }
            if (TIME_RealGet_C() - *(float*)((char*)m_initVars + 0x1e6c) > 0.5f) {
                object r = ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetTargettingManager()))->TgtMgr_GetFFAutoAndPaintTarget(((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetCrosshairPos(), *(object*)((char*)m_initVars + 0x1e38), *(object*)((char*)m_initVars + 0x1e3c), *(object*)((char*)m_initVars + 0x1e40), *(object*)((char*)m_initVars + 0x1e44), *(object*)((char*)m_initVars + 0x1e48), *(object*)((char*)m_initVars + 0x1e4c), *(object*)((char*)m_initVars + 0x1e50), *(object*)((char*)m_initVars + 0x1e54), *(object*)((char*)m_initVars + 0x1e58), f31);
                if (r.m_handle != 0) {
                    *(object*)((char*)m_initVars + 0x1e38 + *(long*)((char*)m_initVars + 0x1e60) * 4) = r;
                    *(long*)((char*)m_initVars + 0x1e60) = *(long*)((char*)m_initVars + 0x1e60) + 1;
                    *(float*)((char*)m_initVars + 0x1e6c) = TIME_RealGet_C();
                    PawnPlr_PlayFFLockSound();
                }
            } else if (TIME_RealGet_C() - *(float*)((char*)m_initVars + 0x1e6c) > 0.15f) {
                object r = ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetTargettingManager()))->TgtMgr_GetFFPaintingTarget(((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_GetCrosshairPos(), *(object*)((char*)m_initVars + 0x1e38), *(object*)((char*)m_initVars + 0x1e3c), *(object*)((char*)m_initVars + 0x1e40), *(object*)((char*)m_initVars + 0x1e44), *(object*)((char*)m_initVars + 0x1e48), *(object*)((char*)m_initVars + 0x1e4c), *(object*)((char*)m_initVars + 0x1e50), *(object*)((char*)m_initVars + 0x1e54), *(object*)((char*)m_initVars + 0x1e58));
                if (r.m_handle != 0) {
                    *(object*)((char*)m_initVars + 0x1e38 + *(long*)((char*)m_initVars + 0x1e60) * 4) = r;
                    *(long*)((char*)m_initVars + 0x1e60) = *(long*)((char*)m_initVars + 0x1e60) + 1;
                    *(float*)((char*)m_initVars + 0x1e6c) = TIME_RealGet_C();
                    PawnPlr_PlayFFLockSound();
                }
            }
        }
    }
    PawnPlr_FF_UpdateDisplay(0);
}

void RS2_Pawn_Player_libs::PawnPlr_FFTarget_End() {
    SCR2CPP_Context ctx(m_scr);
    unsigned long n = *(long*)((char*)m_initVars + 0x1e64) - 1;
    if (n <= 1) {
        *(long*)((char*)m_initVars + 0x1e5c) = *(long*)((char*)m_initVars + 0x1e60);
    } else {
        *(long*)((char*)m_initVars + 0x1e5c) = *(long*)((char*)m_initVars + 0x1e5c) - *(long*)((char*)m_initVars + 0x1e60);
    }
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_SetId_Stop(ObjMe(), *(long*)((char*)m_initVars + 0x1e68));
    PawnPlr_Stop_PowerGun_Sound();
}

long RS2_Pawn_Player_libs::PawnPlr_FFTargetsFound() {
    SCR2CPP_Context ctx(m_scr);
    long res = 1;
    long c = 0;
    long a = *(long*)((char*)m_initVars + 0x1e60);
    if (a < *(long*)((char*)m_initVars + 0x1e5c)) {
        if (*(long*)((char*)m_initVars + 0x1e64) == 0) {
            c = 1;
        }
    }
    if (c != 0) {
        goto END;
    }
    c = 0;
    if (a > 0) {
        if (*(long*)((char*)m_initVars + 0x1e64) != 0) {
            c = 1;
        }
    }
    if (c != 0) {
        goto END;
    }
    res = 0;
END:
    return res;
}

long RS2_Pawn_Player_libs::PawnPlr_FFTargettingFinished() {
    SCR2CPP_Context ctx(m_scr);
    long res = 1;
    long flag = 1;
    long x = 0;
    if (*(float*)((char*)m_initVars + 0x1e30) > *(float*)((char*)m_initVars + 0x1e34)) {
        goto L41C;
    }
    x = 0;
    if (*(long*)((char*)m_initVars + 0x1e60) <= 0) {
        if (*(long*)((char*)m_initVars + 0x1e64) == 0) {
            x = 1;
        }
    }
    if (x == 0) {
        flag = 0;
    }
L41C:
    if (flag != 0) {
        goto END;
    }
    {
        long a = *(long*)((char*)m_initVars + 0x1e60);
        long c2 = 0;
        if (a >= *(long*)((char*)m_initVars + 0x1e5c)) {
            if (*(long*)((char*)m_initVars + 0x1e64) != 0) {
                c2 = 1;
            }
        }
        if (c2 == 0) {
            res = 0;
        }
    }
END:
    return res;
}

void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
float MTH_FloatAbs_C(float f);
inline vector FFS_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector FFS_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
inline float FFS_AngleOf(const vector& a, const vector& b, const vector& c) { return MTH_VecAngle_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c); }
#define FFS_TGT(idx) (*(OBJ**)((char*)m_initVars + (idx) * 4 + 0x1e38))

void RS2_Pawn_Player_libs::PawnPlr_FFShoot_SortTarget() {
    SCR2CPP_Context ctx(m_scr);
    long groups[9][4];
    float sorted[9][2];
    object fathers[9];
    OBJ* o;
    OBJ* extra;
    long nGroups = 0;
    long gotMod = 0;
    long i;
    long found;
    long j;
    long m;
    long t;
    long k;
    for (i = 0; i < 9; i++) {
        o = FFS_TGT(i);
        if (o != 0) {
            while (OBJ_HieGetFather_C(o) != 0) {
                o = OBJ_HieGetFather_C(o);
            }
            if (gotMod == 0) {
                if (OBJ_GetModifier(m_scr, ObjFromPtr(m_obj), ObjFromPtr(o), lbl_1_bss_71C) == 0) {
                    return;
                }
                gotMod = 1;
            }
            found = 0;
            for (j = 0; j < nGroups && found == 0; j++) {
                if ((OBJ*)fathers[j].m_handle == o) {
                    found = 1;
                    groups[j][0]++;
                    groups[j][groups[j][0]] = i;
                }
            }
            if (found == 0) {
                fathers[nGroups].m_handle = o;
                nGroups++;
                groups[j][0] = 1;
                groups[j][1] = i;
            }
        }
    }
    for (i = 0; i < nGroups; i++) {
        vector d = FFS_PosOf((OBJ*)fathers[i].m_handle) - FFS_PosOf(m_obj);
        sorted[i][0] = (float)i;
        sorted[i][1] = FFS_AngleOf(d, FFS_SightOf(m_obj), vector(0.0f, 0.0f, 1.0f));
    }
    for (i = 0; i < nGroups; i++) {
        for (j = i; j < nGroups - 1; j++) {
            if (sorted[j][1] > sorted[j + 1][1]) {
                float tmp = sorted[j][1];
                sorted[j][1] = sorted[j + 1][1];
                sorted[j + 1][1] = tmp;
                tmp = sorted[j][0];
                sorted[j][0] = sorted[j + 1][0];
                sorted[j + 1][0] = tmp;
            }
        }
    }
    object result[9];
    long nRes = 0;
    extra = 0;
    if (sorted[nGroups][1] - sorted[0][1] > 2.0943952f) {
        if (MTH_FloatAbs_C(sorted[nGroups][1]) > MTH_FloatAbs_C(sorted[nGroups][0])) {
            k = (long)sorted[0][0];
            if (groups[k][0] > 1) {
                extra = FFS_TGT(groups[k][groups[k][0]]);
                groups[k][0]--;
            }
            for (m = 0; m < nGroups; m++) {
                k = (long)sorted[m][0];
                for (t = 0; t < groups[k][0]; t++) {
                    result[nRes].m_handle = FFS_TGT(groups[k][t + 1]);
                    nRes++;
                }
            }
            if (extra != 0) {
                result[nRes].m_handle = extra;
                nRes++;
            }
        } else {
            k = (long)sorted[nGroups - 1][0];
            if (groups[k][0] > 1) {
                extra = FFS_TGT(groups[k][groups[k][0]]);
                groups[k][0]--;
            }
            for (m = nGroups - 1; m > -1; m--) {
                k = (long)sorted[m][0];
                for (t = 0; t < groups[k][0]; t++) {
                    result[nRes].m_handle = FFS_TGT(groups[k][t + 1]);
                    nRes++;
                }
            }
            if (extra != 0) {
                result[nRes].m_handle = extra;
                nRes++;
            }
        }
    } else {
        for (t = 0; t < 3; t++) {
            for (m = 0; m < nGroups; m++) {
                if (groups[m][0] > 0) {
                    result[nRes].m_handle = FFS_TGT(groups[m][groups[m][0]]);
                    groups[m][0]--;
                    nRes++;
                }
            }
        }
    }
    for (m = 0; m < nRes; m++) {
        FFS_TGT(m) = (OBJ*)result[m].m_handle;
    }
    for (m = nRes; m < 9; m++) {
        FFS_TGT(m) = 0;
    }
}

void RS2_Pawn_Player_libs::PawnPlr_FFShoot_Start() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_718, 0, 0)))->RS2_AutoTracking_Notify_Power(4);

    ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)PawnPlr_GetGun()))->Weapon_ReloadInstantWithoutAnim();
    long cur, nb;
    nb = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)PawnPlr_GetGun()))->Weapon_GetNbBullet();
    cur = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)PawnPlr_GetGun()))->Weapon_GetCurrentBulletInMagazine();
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_SetAmmo(cur, nb, -1, 0);
    *(long*)((char*)m_initVars + 0x1e74) = 0;
    *(long*)((char*)m_initVars + 0x1e70) = 1;
    *(long*)((char*)m_initVars + 0x1e60) = 0;
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_SlowMotion_SetType(0xf);
    PawnPlr_FFShoot_SortTarget();
}

// NONMATCHING: 99.7% register choice for m_obj load in first OBJ_GetModifier call
void RS2_Pawn_Player_libs::PawnPlr_FFShoot_Update() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_FF_UpdateDisplay(*(long*)((char*)m_initVars + 0x1e60));
    OBJ* r29 = *(OBJ**)((char*)m_initVars + 0x1e38 + *(long*)((char*)m_initVars + 0x1e60) * 4);
    *(long*)((char*)m_initVars + 0x1e70) = 1;
    if (r29 != 0) {
        {
            vector s;
            vector p2;
            vector p3;
            OBJ_PosGet_C(r29, &p3);
            CAM_View3Dto2D_C(0, &p3, &p2);
            s = p2;
            if (s.x >= 0.3f) {
                if (s.x <= 0.7f) {
                    if (s.y >= 0.2f) {
                        *(long*)((char*)m_initVars + 0x1e70) = 0;
                        goto END;
                    }
                }
            }
        }
        OBJ* r28 = OBJ_GetModifier(m_scr, ObjFromPtr(m_obj), ObjFromPtr(r29), lbl_1_bss_720);
        while (OBJ_HieGetFather_C(r29) != 0 && r28 == 0) {
            r29 = OBJ_HieGetFather_C(r29);
            r28 = OBJ_GetModifier(m_scr, ObjFromPtr(m_obj), ObjFromPtr(r29), lbl_1_bss_720);
        }
        if (r28 != 0) {
            if (SCR_IsModel_C((SCR*)r28, lbl_1_bss_71C)) {
                ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))->TgtMgr_AddTarget(ObjFromPtr(r29), 2);
            }
            if (((FakeVt*)SCR_go_GetNativeObject((SCR*)r28))->vs07() == 0) {
                ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48c)))->PC_TriggerLock_Forced(ObjFromPtr(r29));
            } else {
                *(long*)((char*)m_initVars + 0x1e60) = *(long*)((char*)m_initVars + 0x1e60) + 1;
            }
        } else {
            *(long*)((char*)m_initVars + 0x1e70) = 0;
        }
    } else {
        *(long*)((char*)m_initVars + 0x1e70) = 0;
    }
END:
    ;
}

void RS2_Pawn_Player_libs::PawnPlr_FFShoot_End() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 9; i++) {
        *(long*)((char*)m_initVars + 0x1e38 + i * 4) = 0;
    }
    *(long*)((char*)m_initVars + 0x1e5c) = 0;
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_SlowMotion_SetType(0);
}

long RS2_Pawn_Player_libs::PawnPlr_FFShootFinished() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x1e60) >= *(long*)((char*)m_initVars + 0x1e5c);
}

long RS2_Pawn_Player_libs::PawnPlr_FFShootIsTgtInvalid() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x1e70);
}

long RS2_Pawn_Player_libs::PawnPlr_FFShoot_HasAlreadyShot() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x1e74);
}
