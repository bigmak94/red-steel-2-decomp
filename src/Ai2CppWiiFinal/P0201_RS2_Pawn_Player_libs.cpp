#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"
#include "ai2cpp/damage.h"
struct MDF;
struct Root;
struct SCR_tt_Function_;
struct S_PawnComponent;


void* SCR_go_GetNativeObject(SCR* scr);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
void SCR_TrackStop_C(long a);
class RS2_PlayerController_libs {
public:
    object PC_GetLockedTarget();
    void PC_PawnSlashParried();
    vector PC_GetCrosshairPos();
    void* PC_GetTargettingManager();
    float PC_GetSynchroCursor();
    void PC_SetSlashAbility(long a);
    long PC_GetInvincibility();
    void PC_SetInvincibility(long a);
    long PC_IsGodMode();
    long PC_GetSlashAbility();
    void PC_PawnGotHit();
    void PC_AutoSwitchToGun();
    object PC_GetSynchroObject();
    long PC_GetAction();
    long PC_GetSynchronizationType();
    vector PC_GetSynchroPos();
    long PC_GetCurrentHiddenMoveID();
    object PC_GetPrelockTarget();
    object PC_GetNearCrossDoor();
    object PC_GetNearDoorDevice();
};
class RS2_DoorDevice_libs {
public:
    object DoorDevice_GetSynchroCloseObject();
};
static SCR_tt_Function_* lbl_1_bss_6F0;
static SCR_tt_Function_* lbl_1_bss_6FC;
static SCR_tt_Function_* lbl_1_bss_700;
static SCR_tt_Function_* lbl_1_bss_704;
// vtable-shape stand-in for RS2_CrossDoor_libs (only slot 45 = CrossDoor_GetSynchroObject is used)
class P201_CrossDoorVT : public SCR2CPP_BaseModel {
public:
    virtual void vt_slot7();
    virtual void vt_slot8();
    virtual void vt_slot9();
    virtual void vt_slot10();
    virtual void vt_slot11();
    virtual void vt_slot12();
    virtual void vt_slot13();
    virtual void vt_slot14();
    virtual void vt_slot15();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual void vt_slot17();
    virtual void vt_slot18();
    virtual void vt_slot19();
    virtual void vt_slot20();
    virtual void vt_slot21();
    virtual void vt_slot22();
    virtual void vt_slot23();
    virtual void vt_slot24();
    virtual void vt_slot25();
    virtual void vt_slot26();
    virtual void vt_slot27();
    virtual void vt_slot28();
    virtual void vt_slot29();
    virtual void vt_slot30();
    virtual void vt_slot31();
    virtual void vt_slot32();
    virtual void vt_slot33();
    virtual void vt_slot34();
    virtual void vt_slot35();
    virtual void vt_slot36();
    virtual void vt_slot37();
    virtual void vt_slot38();
    virtual void vt_slot39();
    virtual void vt_slot40();
    virtual void vt_slot41();
    virtual void vt_slot42();
    virtual void vt_slot43();
    virtual void vt_slot44();
    virtual object CrossDoor_GetSynchroObject();
};
static unsigned long lbl_1_bss_6E8;
struct ACT;
struct MTH_tt_Matrix44 { float m[16]; };
void ACT_MixOff_C(ACT* a, long l);
OBJ* SKL_ObjGetByChannel_C(SKL* s, long ch);
void OBJ_HieSetFather_C(OBJ* o, OBJ* father);
void OBJ_RotationGetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_RotationSetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void* SCR_go_GetUniverseInit();
long SCR_ObjMe_C();
static SCR_tt_Function_* lbl_1_bss_6F8;
static SCR_tt_Function_* lbl_1_bss_708;
static SCR_tt_Function_* lbl_1_bss_70C;
static SCR_tt_Function_* lbl_1_bss_710;
static SCR_tt_Function_* lbl_1_bss_714;
class RS2_EnemyManager_libs {
public:
    void EnemyManager_ProcessPlayerShootStart();
    void EnemyManager_NotifyPlayerShockwave();
    void EnemyManager_NotifyPlayerEarthquake();
    void EnemyManager_NotifyPlayerLoseKatana();
};
struct DYN;
void DYN_SpeedSet_C(DYN* d, MTH_tt_Vector3* v);
void MDF_ControlApplySet_C(MDF* m, long l);
void OBJ_PosSetCut_C(OBJ* o, MTH_tt_Vector3* v);
struct ObjFromPtr : object { ObjFromPtr(void* p) { m_handle = p; } };
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
class RS2_Weapon_libs {
public:
    void WeaponForceShoot(object o, vector v, long a, float f, long b, long c);
    long Weapon_GetNbBullet();
    long Weapon_GetCurrentBulletInMagazine();
    long Weapon_GetBulletPerMagazine();
};
class RS2_Hud_libs {
public:
    void Hud_SetAmmo(long a, long b, long c, long d);
    void Hud_GunFire(long a);
    void Hud_GunFireNearEmpty();
};
struct GRI;
long IO_JoystickTypeGet_C(long a);
GRI* GRID_GetBestGrid_C(MTH_tt_Vector3* p);
void GRID_PosGet_C(GRI* g, MTH_tt_Vector3* p, MTH_tt_Vector3* out);
long GRID_CapaGet_C(MTH_tt_Vector3* p);
long ACT_MixFinished_C(ACT* a, long l);
float SlowMotion_GetFactor(SCR* scr, object o);
void ACT_MixPlaySpeedSet_C(ACT* a, long l, float f);
void ACT_CurPlaySpeedSet_C(ACT* a, float f);
static OBJ* lbl_1_bss_718;
class RS2_AutoTracking_libs {
public:
    void RS2_AutoTracking_Notify_Shoot();
};
// vtable-shape stand-in for RS2_Weapon_libs (slot 56 = WeaponShoot)
class P201_WeaponVT : public SCR2CPP_BaseModel {
public:
    virtual void vt_slot7();
    virtual void vt_slot8();
    virtual void vt_slot9();
    virtual void vt_slot10();
    virtual void vt_slot11();
    virtual void vt_slot12();
    virtual void vt_slot13();
    virtual void vt_slot14();
    virtual void vt_slot15();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual void vt_slot17();
    virtual void vt_slot18();
    virtual void vt_slot19();
    virtual void vt_slot20();
    virtual void vt_slot21();
    virtual void vt_slot22();
    virtual void vt_slot23();
    virtual void vt_slot24();
    virtual void vt_slot25();
    virtual void vt_slot26();
    virtual void vt_slot27();
    virtual void vt_slot28();
    virtual void vt_slot29();
    virtual void vt_slot30();
    virtual void vt_slot31();
    virtual void vt_slot32();
    virtual void vt_slot33();
    virtual void vt_slot34();
    virtual void vt_slot35();
    virtual void vt_slot36();
    virtual void vt_slot37();
    virtual void vt_slot38();
    virtual void vt_slot39();
    virtual void vt_slot40();
    virtual void vt_slot41();
    virtual void vt_slot42();
    virtual void vt_slot43();
    virtual void vt_slot44();
    virtual void vt_slot45();
    virtual void vt_slot46();
    virtual void vt_slot47();
    virtual void vt_slot48();
    virtual void vt_slot49();
    virtual void vt_slot50();
    virtual void vt_slot51();
    virtual void vt_slot52();
    virtual void vt_slot53();
    virtual void vt_slot54();
    virtual void vt_slot55();
    virtual void WeaponShoot(object o, vector a, vector b, long c);
};
class P201_ActorVT : public SCR2CPP_BaseModel {
public:
    virtual void vt_slot7();
    virtual void vt_slot8();
    virtual void vt_slot9();
    virtual void vt_slot10();
    virtual void vt_slot11();
    virtual void vt_slot12();
    virtual void vt_slot13();
    virtual void vt_slot14();
    virtual void vt_slot15();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual vector Actor_GetPosition();
    virtual vector Actor_GetSpecialMoveStartPos();
    virtual void vt_slot21();
    virtual void vt_slot22();
    virtual void vt_slot23();
    virtual void vt_slot24();
    virtual float Actor_GetSnapDistance();
};
class RS2_Targetting_Manager_libs {
public:
    long TgtMgr_IsTargetDead(object o);
    long TgtMgr_IsTargetActive(object o);
};
float TIME_GetDT_C();
long MTH_FloatNullEpsilon_C(float f);
long MTH_FloatNullToler_C(float a, float b);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
void MTH_VecSetNorm_C(MTH_tt_Vector3* v, float f);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_FloatMin_C(float a, float b);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
float MTH_FloatRand_C(float a, float b);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* v);
void SCR_AddFilter_C(long a, long b, long c, long d, long e);
long RAY_CastWorld_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c);
long GRID_ShortWay_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, long p5, long p6, float f1, long p8, long p9, float f2, long p11);
class RS2_PickUp_Weapon_libs {
public:
    void PickUp_Weapon_Enable(vector v);
};
long MDF_IsApply_C(MDF* m);
float SlowMotion_GetRealDT(SCR* scr, object o);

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
    static void PawnPlayer_AnimsFunctions_StaticInit();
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


// ---- P0201 function bodies (address order) ----
long RS2_Pawn_Player_libs::PawnPlr_CB_AddMixes(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long RS2_Pawn_Player_libs::TRIGGER_PawnPlr_CB_ApplyTransformations(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Pawn_Player_libs*)self)->PawnPlr_CB_ApplyTransformations(stk);
}

long RS2_Pawn_Player_libs::TRIGGER_PawnPlr_CB_AddMixes(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Pawn_Player_libs*)self)->PawnPlr_CB_AddMixes(stk);
}

void RS2_Pawn_Player_libs::PawnPlayer_AnimsFunctions_StaticInit() {
    lbl_1_bss_6E8 = 0x100004cd;
}

long RS2_Pawn_Player_libs::PawnPlayer_AnimsFunctions_Init(SCR* scr) {
    return 0;
}

void RS2_Pawn_Player_libs::PawnPlr_PatchKatanaDamage(object* list, long& count, long max) {
    SCR2CPP_Context ctx(m_scr);
    if (count < max - 2) {
        void* lk;
        void* pl;
        long found = 0;
        long foundPre = 0;
        lk = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E70)))->PC_GetLockedTarget().m_handle;
        pl = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E70)))->PC_GetPrelockTarget().m_handle;
        if (lk == 0) found = 1;
        if (pl == 0) foundPre = 1;
        if (found == 0) {
            long n = count;
            for (long i = 0; i < n; i++) {
                if (found == 0 && lk == list[i].m_handle) found = 1;
                if (foundPre == 0 && pl == list[i].m_handle) foundPre = 1;
            }
            if (found == 0) {
                list[n].m_handle = lk;
                count++;
            }
            if (foundPre == 0) {
                list[count].m_handle = pl;
                count++;
            }
        }
    }
}

void RS2_Pawn_Player_libs::PawnPlr_WeaponSwitchHand(long hand) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + PawnPlr_GetGunType() * 4 + 0x818) == hand) {
        return;
    }
    void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 6, 0);
    if (mdf != 0) {
        OBJ* sk;
        if (hand == 0) {
            sk = SKL_ObjGetByChannel_C((SKL*)mdf, 0x3b);
        } else {
            sk = SKL_ObjGetByChannel_C((SKL*)mdf, 0x3c);
        }
        if (sk != 0) {
            MTH_tt_Vector3 pos;
            MTH_tt_Matrix44 mat;
            OBJ_PosGet_C(sk, &pos);
            OBJ_HieSetFather_C(*(OBJ**)((char*)m_initVars + 0x7e0), sk);
            OBJ_RotationGetM44_C(sk, &mat);
            OBJ_RotationSetM44_C(*(OBJ**)((char*)m_initVars + 0x7e0), &mat);
            OBJ_PosSet_C(*(OBJ**)((char*)m_initVars + 0x7e0), &pos);
            *(long*)((char*)m_initVars + PawnPlr_GetGunType() * 4 + 0x818) = hand;
        }
    }
}

void RS2_Pawn_Player_libs::PawnPlr_WeaponReinitGoodHand() {
    SCR2CPP_Context ctx(m_scr);
    if (*(void**)((char*)m_initVars + 0x7e0) == *(void**)((char*)m_initVars + 0x7f8)) {
        PawnPlr_WeaponSwitchHand(1);
    } else {
        PawnPlr_WeaponSwitchHand(0);
    }
}

void RS2_Pawn_Player_libs::PawnPlr_WMPMixOFF() {
    SCR2CPP_Context ctx(m_scr);
    long v0 = *(long*)((char*)m_initVars + 0xa9c);
    if (v0 > 0) {
        ACT_MixOff_C(*(ACT**)((char*)m_vars + 0x18), v0);
        *(long*)((char*)m_initVars + 0xa9c) = -1;
        *(float*)((char*)m_initVars + 0x8f0) = -1.0f;
    }
    long v1 = *(long*)((char*)m_initVars + 0xaa0);
    if (v1 > 0) {
        ACT_MixOff_C(*(ACT**)((char*)m_vars + 0x18), v1);
        *(long*)((char*)m_initVars + 0xaa0) = -1;
        *(float*)((char*)m_initVars + 0x8f4) = -1.0f;
    }
    long v2 = *(long*)((char*)m_initVars + 0xaa4);
    if (v2 > 0) {
        ACT_MixOff_C(*(ACT**)((char*)m_vars + 0x18), v2);
        *(long*)((char*)m_initVars + 0xaa4) = -1;
        *(float*)((char*)m_initVars + 0x8f8) = -1.0f;
    }
}

void RS2_Pawn_Player_libs::PawnPlr_ChangeMainTrack(SCR_tt_Function_* fn) {
    SCR2CPP_Context ctx(m_scr);
    SCR_TrackChange_C(1, fn);
}

void RS2_Pawn_Player_libs::PawnPlr_ChangeAdditiveTrack(SCR_tt_Function_* fn) {
    SCR2CPP_Context ctx(m_scr);
    SCR_TrackChange_C(2, fn);
}

void RS2_Pawn_Player_libs::PawnPlr_StopAdditiveTrack() {
    SCR2CPP_Context ctx(m_scr);
    SCR_TrackStop_C(2);
}

void RS2_Pawn_Player_libs::PawnPlr_LaunchNormalTrack() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_ChangeMainTrack(lbl_1_bss_6FC);
}

void RS2_Pawn_Player_libs::PawnPlr_LaunchObstacleCrossTrack() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_ChangeMainTrack(lbl_1_bss_700);
}

void RS2_Pawn_Player_libs::PawnPlr_LaunchCrossingDoorTrack() {
    SCR2CPP_Context ctx(m_scr);
    *(vector*)((char*)m_initVars + 0xA20) = vector(0.0f, 0.0f, 0.0f);
    object door = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48C)))->PC_GetNearCrossDoor();
    void* nat = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)door.m_handle, 0, 0));
    object cd = ((P201_CrossDoorVT*)nat)->CrossDoor_GetSynchroObject();
    *(void**)((char*)m_initVars + 0x740) = cd.m_handle;
    PawnPlr_ChangeMainTrack(lbl_1_bss_704);
}

void RS2_Pawn_Player_libs::PawnPlr_LaunchDoorDeviceTrack() {
    SCR2CPP_Context ctx(m_scr);
    object door = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48C)))->PC_GetNearDoorDevice();
    object sync = ((RS2_DoorDevice_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)door.m_handle, 0, 0)))->DoorDevice_GetSynchroCloseObject();
    *(void**)((char*)m_initVars + 0x740) = sync.m_handle;
    PawnPlr_ChangeMainTrack(lbl_1_bss_6F0);
}

void RS2_Pawn_Player_libs::PawnPlr_LaunchFinishKillTrack() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_ChangeMainTrack(lbl_1_bss_708);
}

void RS2_Pawn_Player_libs::PawnPlr_LaunchDashedLiftTrack() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_StopAdditiveTrack();
    PawnPlr_ChangeMainTrack(lbl_1_bss_70C);
}

void RS2_Pawn_Player_libs::PawnPlr_LaunchLiftedTrack() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_ChangeMainTrack(lbl_1_bss_6F8);
}

void RS2_Pawn_Player_libs::PawnPlr_LaunchImpactTrack() {
    SCR2CPP_Context ctx(m_scr);
    if (PawnPlr_IsInDashLiftState() == 0) {
        PawnPlr_ChangeAdditiveTrack(lbl_1_bss_710);
    }
}

void RS2_Pawn_Player_libs::PawnPlr_LaunchParriedTrack() {
    SCR2CPP_Context ctx(m_scr);
    if (PawnPlr_IsInDashLiftState() == 0) {
        PawnPlr_ChangeAdditiveTrack(lbl_1_bss_714);
    }
}

void RS2_Pawn_Player_libs::Pawn_ProcessMyMeleeAttackParried(object o) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48C)))->PC_PawnSlashParried();
}

void RS2_Pawn_Player_libs::PawnPlr_NotifyShoot() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13E7C) != 0) {
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E7C)))->EnemyManager_ProcessPlayerShootStart();
    }
}

void RS2_Pawn_Player_libs::PawnPlr_NotifyShockwave() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13E7C) != 0) {
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E7C)))->EnemyManager_NotifyPlayerShockwave();
    }
}

void RS2_Pawn_Player_libs::PawnPlr_NotifyEarthquake() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13E7C) != 0) {
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E7C)))->EnemyManager_NotifyPlayerEarthquake();
    }
}

void RS2_Pawn_Player_libs::PawnPlr_NotifyMeleeAttackStart() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Pawn_Player_libs::PawnPlr_ApplySnap(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x73c) != 0 && *(long*)((char*)m_initVars + 0x750) == 0 && *(long*)((char*)m_initVars + 0x754) == 0) {
        *(void**)((char*)m_initVars + 0x740) = o.m_handle;
        vector pos;
        OBJ_PosGet_C((OBJ*)m_obj, (MTH_tt_Vector3*)&pos);
        *(vector*)((char*)m_initVars + 0x744) = pos;
        *(float*)((char*)m_initVars + 0x74c) = 0.0f;
        *(float*)((char*)m_initVars + 0x738) = 100.0f;
    }
}

void RS2_Pawn_Player_libs::PawnPlr_EndSnap() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x740) = 0;
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48C)))->PC_GetAction() == 0x2D) {
        if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x48C)))->PC_GetCurrentHiddenMoveID() == 6) {
            PawnPlr_Sfx_Filter(5, 0);
        }
    }
}

// NONMATCHING: 96.9% temp vector layout differs
vector RS2_Pawn_Player_libs::PawnPlr_UpdateSnap() {
    SCR2CPP_Context ctx(m_scr);
    if (MTH_FloatNullEpsilon_C(TIME_GetDT_C()) != 0) {
        return vector(0.0f, 0.0f, 0.0f);
    }
    if (*(long*)((char*)m_initVars + 0x740) != 0) {
        void* mdf = OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_initVars + 0x740), 0, 0);
        vector ac;
        if (((P201_ActorVT*)SCR_go_GetNativeObject((SCR*)mdf))->Actor_DamageContextIn_GetResult() == 0x20) {
            ac = ((P201_ActorVT*)SCR_go_GetNativeObject((SCR*)mdf))->Actor_GetSpecialMoveStartPos();
        } else {
            ac = ((P201_ActorVT*)SCR_go_GetNativeObject((SCR*)mdf))->Actor_GetPosition();
        }
        vector p58;
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p58);
        vector b8;
        b8 = p58 - ac;
        MTH_VecSetNorm_C((MTH_tt_Vector3*)&b8, ((P201_ActorVT*)SCR_go_GetNativeObject((SCR*)mdf))->Actor_GetSnapDistance());
        ac += b8;
        vector p40;
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p40);
        vector v4c;
        v4c = ac - p40;
        float f30 = MTH_VecNorm_C((MTH_tt_Vector3*)&v4c);
        long changed = 0;
        if (*(float*)((char*)m_initVars + 0x738) < f30 || MTH_FloatNullEpsilon_C(f30 - *(float*)((char*)m_initVars + 0x738)) != 0) {
            changed = 1;
        }
        *(float*)((char*)m_initVars + 0x738) = f30;
        vector p88;
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p88);
        p88.z = 0.0f;
        float f31 = MTH_VecDistance_C((MTH_tt_Vector3*)((char*)m_initVars + 0x744), (MTH_tt_Vector3*)&p88);
        void* tm = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetTargettingManager();
        if (changed == 0 && MTH_FloatNullToler_C(f30, 0.1f) == 0 && !(f31 > *(float*)((char*)m_initVars + 0x728))) {
            if (((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)tm))->TgtMgr_IsTargetDead(ObjFromPtr(*(void**)((char*)m_initVars + 0x740))) == 0 &&
                ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)tm))->TgtMgr_IsTargetActive(ObjFromPtr(*(void**)((char*)m_initVars + 0x740))) != 0) {
                vector p28;
                OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p28);
                vector a0;
                a0 = ac - p28;
                if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&a0) == 0) {
                    vector n1c;
                    MTH_VecNormalize_C((MTH_tt_Vector3*)&a0, (MTH_tt_Vector3*)&n1c);
                    vector a94;
                    a94 = n1c;
                    vector p10;
                    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p10);
                    float d = MTH_VecDistance_C((MTH_tt_Vector3*)&p10, (MTH_tt_Vector3*)&ac);
                    MTH_VecSetNorm_C((MTH_tt_Vector3*)&a94, MTH_FloatMin_C(*(float*)((char*)m_initVars + 0x724), d / TIME_GetDT_C()));
                    return a94;
                }
            }
        }
    }
    PawnPlr_EndSnap();
    return vector(0.0f, 0.0f, 0.0f);
}

void RS2_Pawn_Player_libs::PawnPlr_StartSynchro() {
    SCR2CPP_Context ctx(m_scr);
    vector p;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p);
    *(vector*)((char*)m_initVars + 0x72C) = p;
    *(long*)((char*)m_initVars + 0x750) = 1;
    vector zero(0.0f, 0.0f, 0.0f);
    DYN_SpeedSet_C(*(DYN**)((char*)m_initVars + 0x490), (MTH_tt_Vector3*)&zero);
    MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C(m_obj, 0x15, 0), 0);
}

// NONMATCHING: 98.2% named temp slots (sight/nrm/d order) and fmul operand order differ
vector RS2_Pawn_Player_libs::PawnPlr_GetCrossingSynchroPos() {
    SCR2CPP_Context ctx(m_scr);
    vector ret = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetSynchroPos();
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetSynchroCursor();
    object so = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetSynchroObject();
    long st = *(long*)((char*)m_initVars + 0x97c);
    switch (st) {
    case 4:
        if (*(long*)((char*)m_initVars + 0x980) == 2) {
            vector sight1;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight1);
            vector nrm1;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight1, (MTH_tt_Vector3*)&nrm1);
            vector d1(nrm1.x * 0.65f, nrm1.y * 0.65f, nrm1.z * 0.65f);
            ret -= d1;
        }
        break;
    case 1:
        switch (*(long*)((char*)m_initVars + 0x980)) {
        case 9: {
            vector sight2;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight2);
            vector nrm2;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight2, (MTH_tt_Vector3*)&nrm2);
            vector d2(nrm2.x * 1.1f, nrm2.y * 1.1f, nrm2.z * 1.1f);
            ret -= d2;
            vector bank3;
            OBJ_BankingGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&bank3);
            vector nrmb3;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&bank3, (MTH_tt_Vector3*)&nrmb3);
            vector d3(nrmb3.x * 0.06f, nrmb3.y * 0.06f, nrmb3.z * 0.06f);
            ret -= d3;
            break;
        }
        case 10: {
            vector sight4;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight4);
            vector nrm4;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight4, (MTH_tt_Vector3*)&nrm4);
            vector d4(nrm4.x * 1.2f, nrm4.y * 1.2f, nrm4.z * 1.2f);
            ret -= d4;
            vector bank5;
            OBJ_BankingGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&bank5);
            vector nrmb5;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&bank5, (MTH_tt_Vector3*)&nrmb5);
            vector d5(nrmb5.x * 0.1f, nrmb5.y * 0.1f, nrmb5.z * 0.1f);
            ret += d5;
            break;
        }
        default: {
            vector sight6;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight6);
            vector nrm6;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight6, (MTH_tt_Vector3*)&nrm6);
            vector d6(nrm6.x * 1.2f, nrm6.y * 1.2f, nrm6.z * 1.2f);
            ret -= d6;
            break;
        }
        }
        break;
    case 2:
        switch (*(long*)((char*)m_initVars + 0x980)) {
        case 7: {
            vector sight7;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight7);
            vector nrm7;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight7, (MTH_tt_Vector3*)&nrm7);
            vector d7(nrm7.x * 2.4f, nrm7.y * 2.4f, nrm7.z * 2.4f);
            ret -= d7;
            break;
        }
        case 8: {
            vector sight8;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight8);
            vector nrm8;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight8, (MTH_tt_Vector3*)&nrm8);
            vector d8(nrm8.x * 2.4f, nrm8.y * 2.4f, nrm8.z * 2.4f);
            ret -= d8;
            break;
        }
        }
        break;
    case 3:
        switch (*(long*)((char*)m_initVars + 0x980)) {
        case 9: {
            vector sight9;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight9);
            vector nrm9;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight9, (MTH_tt_Vector3*)&nrm9);
            vector d9(nrm9.x * 1.17f, nrm9.y * 1.17f, nrm9.z * 1.17f);
            ret -= d9;
            break;
        }
        case 10: {
            vector sight10;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight10);
            vector nrm10;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight10, (MTH_tt_Vector3*)&nrm10);
            vector d10(nrm10.x * 1.17f, nrm10.y * 1.17f, nrm10.z * 1.17f);
            ret -= d10;
            vector bank11;
            OBJ_BankingGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&bank11);
            vector nrmb11;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&bank11, (MTH_tt_Vector3*)&nrmb11);
            vector d11(nrmb11.x * 0.1f, nrmb11.y * 0.1f, nrmb11.z * 0.1f);
            ret += d11;
            break;
        }
        default: {
            vector sight12;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight12);
            vector nrm12;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight12, (MTH_tt_Vector3*)&nrm12);
            vector d12(nrm12.x * 1.17f, nrm12.y * 1.17f, nrm12.z * 1.17f);
            ret -= d12;
            break;
        }
        }
        break;
    case 5: {
            vector sight13;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight13);
            vector nrm13;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight13, (MTH_tt_Vector3*)&nrm13);
            vector d13(nrm13.x * 2.2f, nrm13.y * 2.2f, nrm13.z * 2.2f);
            ret -= d13;
        }
        break;
    }
    return ret;
}

void RS2_Pawn_Player_libs::PawnPlr_StopSynchro() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x750) = 0;
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetSynchronizationType() != 2) {
        vector sp = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetSynchroPos();
        OBJ_PosSetCut_C(m_obj, (MTH_tt_Vector3*)&sp);
    } else {
        vector cs = PawnPlr_GetCrossingSynchroPos();
        OBJ_PosSetCut_C(m_obj, (MTH_tt_Vector3*)&cs);
    }
    MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C(m_obj, 0x15, 0), 1);
}

void RS2_Pawn_Player_libs::PawnPlr_CancelSynchro() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x750) = 0;
    MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C(m_obj, 0x15, 0), 1);
}

// NONMATCHING: 98.5% temp slot order (sight/nrm/d) and fmul operand order differ
vector RS2_Pawn_Player_libs::PawnPlr_UpdateSynchro() {
    SCR2CPP_Context ctx(m_scr);
    if (MTH_FloatNullEpsilon_C(TIME_GetDT_C()) != 0) {
        return vector(0.0f, 0.0f, 0.0f);
    }
    vector ret = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetSynchroPos();
    float f31 = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetSynchroCursor();
    object so = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetSynchroObject();
    long ty = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetSynchronizationType();
    if (ty == 2) {
        void* dyn = *(void**)((char*)m_initVars + 0x490);
        if (dyn != 0 && MDF_IsApply_C((MDF*)dyn) != 0) {
            MDF_ControlApplySet_C((MDF*)*(void**)((char*)m_initVars + 0x490), 0);
        }
        long st = *(long*)((char*)m_initVars + 0x97c);
        switch (st) {
        case 4:
            if (*(long*)((char*)m_initVars + 0x980) == 2) {
            vector sight1;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight1);
            vector nrm1;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight1, (MTH_tt_Vector3*)&nrm1);
            vector d1(nrm1.x * 0.65f, nrm1.y * 0.65f, nrm1.z * 0.65f);
            ret -= d1;
            }
            break;
        case 1:
            switch (*(long*)((char*)m_initVars + 0x980)) {
            case 9: {
            vector sight2;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight2);
            vector nrm2;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight2, (MTH_tt_Vector3*)&nrm2);
            vector d2(nrm2.x * 1.1f, nrm2.y * 1.1f, nrm2.z * 1.1f);
            ret -= d2;
            vector bank3;
            OBJ_BankingGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&bank3);
            vector nrmb3;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&bank3, (MTH_tt_Vector3*)&nrmb3);
            vector d3(nrmb3.x * 0.06f, nrmb3.y * 0.06f, nrmb3.z * 0.06f);
            ret -= d3;
            break;
            }
            case 10: {
            vector sight4;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight4);
            vector nrm4;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight4, (MTH_tt_Vector3*)&nrm4);
            vector d4(nrm4.x * 1.2f, nrm4.y * 1.2f, nrm4.z * 1.2f);
            ret -= d4;
            vector bank5;
            OBJ_BankingGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&bank5);
            vector nrmb5;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&bank5, (MTH_tt_Vector3*)&nrmb5);
            vector d5(nrmb5.x * 0.05f, nrmb5.y * 0.05f, nrmb5.z * 0.05f);
            ret += d5;
            break;
            }
            default: {
            vector sight6;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight6);
            vector nrm6;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight6, (MTH_tt_Vector3*)&nrm6);
            vector d6(nrm6.x * 1.2f, nrm6.y * 1.2f, nrm6.z * 1.2f);
            ret -= d6;
            break;
            }
            }
            break;
        case 2:
            switch (*(long*)((char*)m_initVars + 0x980)) {
            case 7: {
            vector sight7;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight7);
            vector nrm7;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight7, (MTH_tt_Vector3*)&nrm7);
            vector d7(nrm7.x * 2.4f, nrm7.y * 2.4f, nrm7.z * 2.4f);
            ret -= d7;
            break;
            }
            case 8: {
            vector sight8;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight8);
            vector nrm8;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight8, (MTH_tt_Vector3*)&nrm8);
            vector d8(nrm8.x * 2.4f, nrm8.y * 2.4f, nrm8.z * 2.4f);
            ret -= d8;
            break;
            }
            }
            break;
        case 3:
            switch (*(long*)((char*)m_initVars + 0x980)) {
            case 9: {
            vector sight9;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight9);
            vector nrm9;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight9, (MTH_tt_Vector3*)&nrm9);
            vector d9(nrm9.x * 1.17f, nrm9.y * 1.17f, nrm9.z * 1.17f);
            ret -= d9;
            break;
            }
            case 10: {
            vector sight10;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight10);
            vector nrm10;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight10, (MTH_tt_Vector3*)&nrm10);
            vector d10(nrm10.x * 1.17f, nrm10.y * 1.17f, nrm10.z * 1.17f);
            ret -= d10;
            vector bank11;
            OBJ_BankingGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&bank11);
            vector nrmb11;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&bank11, (MTH_tt_Vector3*)&nrmb11);
            vector d11(nrmb11.x * 0.1f, nrmb11.y * 0.1f, nrmb11.z * 0.1f);
            ret += d11;
            break;
            }
            default: {
            vector sight12;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight12);
            vector nrm12;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight12, (MTH_tt_Vector3*)&nrm12);
            vector d12(nrm12.x * 1.17f, nrm12.y * 1.17f, nrm12.z * 1.17f);
            ret -= d12;
            break;
            }
            }
            break;
        case 5: {
            vector sight13;
            OBJ_SightGet_C((OBJ*)so.m_handle, (MTH_tt_Vector3*)&sight13);
            vector nrm13;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&sight13, (MTH_tt_Vector3*)&nrm13);
            vector d13(nrm13.x * 2.2f, nrm13.y * 2.2f, nrm13.z * 2.2f);
            ret -= d13;
            break;
        }
        }
    } else if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetSynchronizationType() == 3) {
        *(long*)((char*)m_initVars + 0x704) = 1;
        if (ret.z > *(float*)((char*)m_initVars + 0x498)) {
            *(float*)((char*)m_initVars + 0x498) = ret.z;
        }
    }
    vector v1c = ret - *(vector*)((char*)m_initVars + 0x72C);
    vector v28 = v1c * f31;
    vector v214 = *(vector*)((char*)m_initVars + 0x72C) + v28;
    vector p10;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p10);
    vector v208 = v214 - p10;
    return v208 / SlowMotion_GetRealDT(m_scr, ObjFromPtr(m_obj));
}

void RS2_Pawn_Player_libs::PawnPlr_StartControlled(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x754) = 1;
    *(long*)((char*)m_initVars + 0x758) = v;
    MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C(m_obj, 0x15, 0), 0);
}

void RS2_Pawn_Player_libs::PawnPlr_StopControlled() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x754) = 0;
    *(long*)((char*)m_initVars + 0x758) = 0;
    MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C(m_obj, 0x15, 0), 1);
}

void RS2_Pawn_Player_libs::PawnPlr_ApplyDash(object o) {
    SCR2CPP_Context ctx(m_scr);
    void* h = o.m_handle;
    *(void**)((char*)m_initVars + 0x6E0) = h;
    *(void**)((char*)m_initVars + 0x6E4) = h;
    vector pos2;
    vector pos;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    *(vector*)((char*)m_initVars + 0x6E8) = pos;
    OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_initVars + 0x6E0), 0, 0);
    OBJ_PosGet_C((OBJ*)*(void**)((char*)m_initVars + 0x6E0), (MTH_tt_Vector3*)&pos2);
    *(long*)((char*)m_initVars + 0x6DC) = 1;
    PawnPlr_AddDashFX();
}

void RS2_Pawn_Player_libs::PawnPlr_StopDash() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x6DC) = 0;
    *(long*)((char*)m_initVars + 0x6E0) = 0;
}

void RS2_Pawn_Player_libs::PawnPlr_UpdateHUDAfterShoot(MDF* mdf) {
    SCR2CPP_Context ctx(m_scr);
    long cur;
    long nb;
    nb = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Weapon_GetNbBullet();
    cur = ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Weapon_GetCurrentBulletInMagazine();
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E84)))->Hud_SetAmmo(cur, nb, -1, 0);
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E84)))->Hud_GunFire(0);
    float maxB = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Weapon_GetBulletPerMagazine();
    float ratio = (float)((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Weapon_GetCurrentBulletInMagazine() / maxB;
    if (ratio <= 0.2f) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E84)))->Hud_GunFireNearEmpty();
    }
}

// NONMATCHING: 95.9% vector parameter copy scheduling differs
long RS2_Pawn_Player_libs::PawnPlr_ShootBulletToward(vector v, long a, float f) {
    SCR2CPP_Context ctx(m_scr);
    long gun = PawnPlr_GetGun();
    if (gun != 0) {
        ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)gun))->WeaponForceShoot(ObjMe(), v, a, f, 0, 0);
        PawnPlr_UpdateHUDAfterShoot((MDF*)gun);
        PawnPlr_NotifyShoot();
        return 1;
    }
    return 0;
}

// NONMATCHING: 91.5% vector temp copies and register order differ
long RS2_Pawn_Player_libs::PawnPlr_ShootBullet(vector v, float f) {
    SCR2CPP_Context ctx(m_scr);
    long gun = PawnPlr_GetGun();
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetLockedTarget();
    ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_718, 0, 0)))->RS2_AutoTracking_Notify_Shoot();
    if (gun != 0) {
        vector ch = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetCrosshairPos();
        ((P201_WeaponVT*)SCR_go_GetNativeObject((SCR*)gun))->WeaponShoot(ObjMe(), v, ch, 0);
        PawnPlr_UpdateHUDAfterShoot((MDF*)gun);
        PawnPlr_NotifyShoot();
        return 1;
    }
    return 0;
}

// NONMATCHING: 89.0% temp vector placement and register order differ
void RS2_Pawn_Player_libs::PawnPlr_Shoot(vector v, long flag) {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_WeaponReinitGoodHand();
    if (flag != 0) {
        PawnPlr_Play_Shoot();
        PawnPlr_ShootBullet(v, 48.0f);
    } else {
        PawnPlr_Play_Shoot();
        PawnPlr_ShootBullet(v, 24.0f);
    }
}

void RS2_Pawn_Player_libs::PawnPlr_SlashFinishKill() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Pawn_Player_libs::PawnPlr_PlayHitIngredient() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_Play_IngredientHit(*(long*)((char*)m_initVars + 0x38));
}

// NONMATCHING: 93.3% first block keeps m_initVars reload differently
void RS2_Pawn_Player_libs::PawnPlr_UpdateAnimSpeed() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x8e4) == 2) {
        if (-1.0f != *(float*)((char*)m_initVars + 0x8e8)) {
            float fac = SlowMotion_GetFactor(m_scr, ObjFromPtr(m_obj));
            ACT_CurPlaySpeedSet_C(*(ACT**)((char*)m_vars + 0x18), *(float*)((char*)m_initVars + 0x8e8) / fac);
        }
        if (-1.0f != *(float*)((char*)m_initVars + 0x8ec) && *(long*)((char*)m_initVars + 0xa90) > 0 && ACT_MixFinished_C(*(ACT**)((char*)m_vars + 0x18), *(long*)((char*)m_initVars + 0xa90)) == 0) {
            char* iv = (char*)m_initVars;
            float fac = SlowMotion_GetFactor(m_scr, ObjFromPtr(m_obj));
            ACT_MixPlaySpeedSet_C(*(ACT**)((char*)m_vars + 0x18), *(long*)(iv + 0xa90), *(float*)(iv + 0x8ec) / fac);
        }
        if (-1.0f != *(float*)((char*)m_initVars + 0x8f0) && *(long*)((char*)m_initVars + 0xa9c) > 0 && ACT_MixFinished_C(*(ACT**)((char*)m_vars + 0x18), *(long*)((char*)m_initVars + 0xa9c)) == 0) {
            char* iv = (char*)m_initVars;
            float fac = SlowMotion_GetFactor(m_scr, ObjFromPtr(m_obj));
            ACT_MixPlaySpeedSet_C(*(ACT**)((char*)m_vars + 0x18), *(long*)(iv + 0xa9c), *(float*)(iv + 0x8f0) / fac);
        }
        if (-1.0f != *(float*)((char*)m_initVars + 0x8f4) && *(long*)((char*)m_initVars + 0xaa4) > 0 && ACT_MixFinished_C(*(ACT**)((char*)m_vars + 0x18), *(long*)((char*)m_initVars + 0xaa4)) == 0) {
            char* iv = (char*)m_initVars;
            float fac = SlowMotion_GetFactor(m_scr, ObjFromPtr(m_obj));
            ACT_MixPlaySpeedSet_C(*(ACT**)((char*)m_vars + 0x18), *(long*)(iv + 0xaa4), *(float*)(iv + 0x8f4) / fac);
        }
        if (-1.0f != *(float*)((char*)m_initVars + 0x8f8) && *(long*)((char*)m_initVars + 0xaa4) > 0 && ACT_MixFinished_C(*(ACT**)((char*)m_vars + 0x18), *(long*)((char*)m_initVars + 0xaa4)) == 0) {
            char* iv = (char*)m_initVars;
            float fac = SlowMotion_GetFactor(m_scr, ObjFromPtr(m_obj));
            ACT_MixPlaySpeedSet_C(*(ACT**)((char*)m_vars + 0x18), *(long*)(iv + 0xaa4), *(float*)(iv + 0x8f8) / fac);
        } else if (-1.0f != *(float*)((char*)m_initVars + 0x8f8) && *(long*)((char*)m_initVars + 0xaac) > 0 && ACT_MixFinished_C(*(ACT**)((char*)m_vars + 0x18), *(long*)((char*)m_initVars + 0xaac)) == 0) {
            char* iv = (char*)m_initVars;
            float fac = SlowMotion_GetFactor(m_scr, ObjFromPtr(m_obj));
            ACT_MixPlaySpeedSet_C(*(ACT**)((char*)m_vars + 0x18), *(long*)(iv + 0xaac), *(float*)(iv + 0x8f8) / fac);
        }
    }
}

void RS2_Pawn_Player_libs::PawnPlr_UpdateAbilityToParryAttack() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0xa70) = 1;
    if (IO_JoystickTypeGet_C(0x1e) == 3) {
        return;
    }
    switch (*(long*)((char*)m_initVars + 0xa0)) {
    case 1:
        switch (*(long*)((char*)m_initVars + 0xbc)) {
        case 2:
            *(long*)((char*)m_initVars + 0xa70) = 0;
            break;
        case 1: {
            long a6c = *(long*)((char*)m_initVars + 0xa6c);
            if (a6c != 0 && (unsigned long)*(long*)((char*)m_initVars + 0xac) <= 2) {
                *(long*)((char*)m_initVars + 0xa70) = 0;
            } else if (a6c == 0) {
                long ac = *(long*)((char*)m_initVars + 0xac);
                if (ac == 4 || ac == 8 || ac == 0) {
                    *(long*)((char*)m_initVars + 0xa70) = 0;
                }
            }
            break;
        }
        }
        break;
    case 2:
        if (*(long*)((char*)m_initVars + 0xbc) != 0) {
            *(long*)((char*)m_initVars + 0xa70) = 0;
        }
        break;
    case 5:
        *(long*)((char*)m_initVars + 0xa70) = 1;
        break;
    default:
        *(long*)((char*)m_initVars + 0xa70) = 0;
        break;
    }
}

// NONMATCHING: 94.7% spiral loop codegen and temp layout differ
inline vector GridPosOf(GRI* g, vector& p) { vector r; GRID_PosGet_C(g, (MTH_tt_Vector3*)&p, (MTH_tt_Vector3*)&r); return r; }
long RS2_Pawn_Player_libs::PawnPlr_GRID_ValidatePosition(long maxRing, vector& pos) {
    SCR2CPP_Context ctx(m_scr);
    long res = 0;
    vector gp = pos;
    GRI* bg = GRID_GetBestGrid_C((MTH_tt_Vector3*)&pos);
    if (bg != 0) {
        gp = GridPosOf(bg, pos);
    }
    long capa = GRID_CapaGet_C((MTH_tt_Vector3*)&gp);
    long dx = -1;
    long dy = 1;
    long st = 0;
    long ring = 1;
    long done = 0;
    while (capa > 0 && done == 0) {
        vector off;
        off.x = (float)dx;
        off.y = (float)dy;
        off.z = 0.0f;
        vector c;
        c = gp + off;
        if (GRID_GetBestGrid_C((MTH_tt_Vector3*)&c) != 0) {
            capa = GRID_CapaGet_C((MTH_tt_Vector3*)&c);
            if (capa <= 0) {
                pos = c;
                break;
            }
        }
        switch (st) {
        case 0:
            dx++;
            if (dx == ring) st = 1;
            break;
        case 1:
            dy--;
            if (dy == -ring) st = 2;
            break;
        case 2:
            dx--;
            if (dx == -ring) st = 3;
            break;
        default:
            dy++;
            if (dy == ring) {
                st = 0;
                if (ring >= maxRing) done = 1;
                ring++;
                dy = ring;
                dx = -ring;
            }
            break;
        }
    }
    if (capa <= 0) res = 1;
    return res;
}

// NONMATCHING: 93.6% temp vector placement differs
long RS2_Pawn_Player_libs::PawnPlr_LoseKatana() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x1dc8) == 0) {
        return 0;
    }
    float r = MTH_FloatRand_C(4.0f, 8.0f);
    if (*(long*)((char*)m_initVars + 0xac) == 1) {
        r = -r;
    }
    vector p7c;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&p7c);
    vector p94;
    p94 = p7c;
    vector h58;
    OBJ_HorizonGet_C(m_obj, (MTH_tt_Vector3*)&h58);
    vector t64 = h58 * r;
    vector t70 = p94 + t64;
    vector p88;
    p88 = t70;
    if (PawnPlr_GRID_ValidatePosition(5, p88) == 0) {
        return 0;
    }
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    SCR_AddFilter_C(0x90001, 0, 0, 0, 0);
    vector v1c(0.0f, 0.0f, 0.25f);
    vector t28 = p88 - p94;
    vector t34 = t28 + v1c;
    vector v40(0.0f, 0.0f, 0.25f);
    vector t4c = p94 + v40;
    if (RAY_CastWorld_C((MTH_tt_Vector3*)&t4c, (MTH_tt_Vector3*)&t34, 0) != 0) {
        return 0;
    }
    PawnPlr_UntagGrid();
    vector b0;
    long gs = GRID_ShortWay_C(m_obj, (MTH_tt_Vector3*)&b0, (MTH_tt_Vector3*)&p94, (MTH_tt_Vector3*)&p88, 0, 4, 128.0f, 0x80, 0x80, 0.5f, 0);
    PawnPlr_TagGrid();
    if (gs <= 0) {
        return 0;
    }
    vector cp;
    cp = p88;
    void* mdf = OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_initVars + 0xaf0), 0, 0);
    ((RS2_PickUp_Weapon_libs*)SCR_go_GetNativeObject((SCR*)mdf))->PickUp_Weapon_Enable(cp);
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E7C)))->EnemyManager_NotifyPlayerLoseKatana();
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_SetSlashAbility(0);
    PawnPlr_KatanaActivate(0);
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_AutoSwitchToGun();
    return 1;
}

void RS2_Pawn_Player_libs::Actor_TakeDamage(S_DamageContext ctx) {
    SCR2CPP_Context guard(m_scr);
    long who = (long)ctx.o0.m_handle;
    if ((unsigned long)who == (unsigned long)SCR_ObjMe_C()) {
        return;
    }
    if (*(float*)((char*)m_vars + 0x8) <= 0.0f || ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetInvincibility() != 0) {
        ((P201_ActorVT*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)ctx.o0.m_handle, 0, 0)))->Actor_DamageContextOut_SetResult(2);
        return;
    }
    if (*(float*)((char*)m_initVars + 0xd4) == ctx.f3C) {
        ctx.f38 = ctx.f38 + *(float*)((char*)m_initVars + 0xd0);
    }
    {
        S_DamageContext* dst = (S_DamageContext*)((char*)m_initVars + 0x98);
        dst->o0 = ctx.o0;
        dst->w04 = ctx.w04;
        dst->w08 = ctx.w08;
        dst->w0C = ctx.w0C;
        dst->w10 = ctx.w10;
        dst->w14 = ctx.w14;
        dst->w18 = ctx.w18;
        dst->w1C = ctx.w1C;
        dst->w20 = ctx.w20;
        dst->w24 = ctx.w24;
        dst->w28 = ctx.w28;
        dst->w2C = ctx.w2C;
        dst->f30 = ctx.f30;
        dst->f34 = ctx.f34;
        dst->f38 = ctx.f38;
        dst->f3C = ctx.f3C;
        dst->v40 = ctx.v40;
        dst->v4C = ctx.v4C;
        dst->v58 = ctx.v58;
        dst->f64 = ctx.f64;
        dst->w68 = ctx.w68;
        dst->w6C = ctx.w6C;
        dst->result = ctx.result;
    }
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_IsGodMode() != 0) {
        float hp = *(float*)((char*)m_vars + 0x8);
        if (hp - *(float*)((char*)m_initVars + 0xd0) <= 1.0f) {
            ctx.f38 = hp - 1.0f;
            *(float*)((char*)m_initVars + 0xd0) = *(float*)((char*)m_vars + 0x8) - 1.0f;
            PawnPlr_SetInDangerMode();
        }
    }
    PawnPlr_UpdateAbilityToParryAttack();
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetAction() == 0x13) {
        if (*(long*)((char*)m_initVars + 0xbc) == 1) {
            *(long*)((char*)m_initVars + 0xa70) = 0;
            ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_SetInvincibility(0);
        }
    }
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_GetSlashAbility() != 0) {
        if (*(long*)((char*)m_initVars + 0xa0) == 0xf) {
            if (PawnPlr_LoseKatana() == 0) {
                ((P201_ActorVT*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_initVars + 0x98), 0, 0)))->Actor_DamageContextOut_SetResult(2);
            }
        }
    }
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x48C)))->PC_PawnGotHit();
}

void RS2_Pawn_Player_libs::PawnPlr_Kill() {
    SCR2CPP_Context ctx(m_scr);
    S_DamageContext dc;
    Actor_DamageContext_Reset(dc);
    dc.o0.m_handle = 0;
    dc.f38 = 100000.0f;
    Actor_TakeDamage(dc);
}

