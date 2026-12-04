#include "ai2cpp/interfaces.h"

// ---- external declarations (other translation units / classes) used by this packet ----
struct MDF;
long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
// SfxManager lives at universe + 0x13e90 (an SCR*)
#define SFX_NATIVE() ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
#define PC_NATIVE(scr) ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(scr))

class RS2_SfxManager_libs {
public:
    long SfxManager_Fx_GetId(object, long, object);
    void SfxManager_Fx_SetId_SetFather(object, long, object);
    void SfxManager_Fx_SetId_Play(object, long);
    void SfxManager_Fx_SetId_Stop(object, long);
    long SfxManager_SlowMotion_GetType();
    void SfxManager_SlowMotion_SetType(long);
};
class RS2_PlayerController_libs {
public:
    SCR* PC_GetCamera();
    long PC_GetScriptedActionID();
    vector PC_GetCrosshairPos();
    void PC_LaunchRumble(float, float);
    long PC_IsWMPActive();
    object PC_GetLockedTarget();
    long PC_GetSlashPower();
    long PC_GetCurrentHiddenMoveOffset();
    long PC_GetLastAction();
    object PC_GetPrelockTarget();
    long PC_Get3CMode();
    long PC_GetCurrentHiddenMoveID();
    long PC_GetNunchukDirection();
    float PC_GetSlashPowerIntensity();
    SCR* PC_GetInput();
    void PC_TriggerLock_Forced(object);
    vector PC_GetWMPAngles(long);
};
struct ACT;
struct MTH_tt_Curve;
struct ZDE;
extern unsigned long lbl_1_bss_720;
#include "ai2cpp/damage.h"
class Damage_LIB;
SCR* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long key);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE* z, OBJ** out, long n, long mode);
float DegToRad(SCR* scr, object o, float);
float ACT_ItemCurTimeRatioGet_C(ACT*);
float MTH_FloatCurve_C(MTH_tt_Curve*, float);
float MTH_FloatBlend_C(float, float, float);
long COLOR_SetRGBA_C(long, long, long, long);
class RS2_Weapon_libs {
public:
    void Weapon_SetForceDamageContext(long, long, float, float);
    void WeaponForceShoot(object, vector, long, float, long, long);
    float Weapon_GetRateOfFire();
};
void MDF_OwnerGet_C(MDF*);
void CAM_View3Dto2D_C(long, MTH_tt_Vector3*, MTH_tt_Vector3*);
float TIME_Get_C();
float OBJ_Dist_C(OBJ* a, OBJ* b);
extern unsigned long lbl_1_bss_71C;
class RS2_EnemyManager_libs {
public:
    void EnemyManager_ProcessPlayerStartMeleeAttack();
    void EnemyManager_NotifyPlayerPowerSlash(object, long, long);
};
class RS2_InventoryManager_libs {
public:
    float InventoryManager_GetKatanaUpgradeValue();
    long InventoryManager_GetKatanaUpgradeLvl();
};
class RS2_Enemy_libs {
public:
    long Enemy_IsEnemySnapable(long);
};
void CAM_View2Dto3D_C(long, MTH_tt_Vector3*, MTH_tt_Vector3*);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3*);
float MTH_VecAngle_C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
float RadToDeg(SCR* scr, object o, float);
class RS2_InputManager_libs {
public:
    vector InputManager_GetWMPSlashStartPos();
    vector InputManager_GetWMPSlashEndPos();
};
void ACT_CurPlaySpeedSet_C(ACT*, float);
float SlowMotion_GetRealDT(SCR* scr, object o);
extern char lbl_1_bss_6F0[];
extern unsigned long lbl_1_bss_718;
struct SKL;
void* SKL_ObjGetByChannel_C(SKL*, long);
void DBG_TraceString_C(SCR*, long, char*);
void DBG_TraceEOL_C(SCR*, long);
SCR* OBJ_MDFGet_C(OBJ* o, long a, long b);
long OBJ_ControlTest_C(OBJ* o, long a);
class RS2_AutoTracking_libs {
public:
    void RS2_AutoTracking_Notify_HiddenMove(long);
    void RS2_AutoTracking_Notify_Slash(long);
};
class RS2_Cam_FPS_libs {
public:
    void CamFPS_StartControlled(long);
    void CamFPS_StartProceduralSlash(vector, long);
    ZDE* CamFPS_GetSlashZDE();
};
inline vector PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector View2Dto3D(long c, const vector& v) { vector r; CAM_View2Dto3D_C(c, (MTH_tt_Vector3*)&v, (MTH_tt_Vector3*)&r); return r; }
inline vector View2Dto3DP(long c, MTH_tt_Vector3* v) { vector r; CAM_View2Dto3D_C(c, v, (MTH_tt_Vector3*)&r); return r; }
inline vector VecNorm(const vector& v) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&v, (MTH_tt_Vector3*)&r); return r; }
inline float VecDist(const vector& a, const vector& b) { return MTH_VecDistance_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b); }
inline float VecDot(const vector& a, const vector& b) { return MTH_VecDotProduct_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b); }
inline float VecAngle(const vector& a, const vector& b, const vector& c) { return MTH_VecAngle_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c); }
inline void CheckSlowMoDist(OBJ* me, const object& lk) {
    if (lk.m_handle != 0 && OBJ_Dist_C(me, *(OBJ* volatile*)&lk.m_handle) > 4.0f) {
        SFX_NATIVE()->SfxManager_SlowMotion_SetType(14);
    }
}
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
    vector Pawn_GetSlashImpactAreaPos(long);
    vector Pawn_GetSlashImpactAreaSize(long);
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
    vector PawnPlr_GetAttackAngles();
    float PawnPlr_GetAttackID();
    vector PawnPlr_GetAttackPosition();
    long PawnPlr_GetAttackPower();
    vector PawnPlr_GetAttackSight();
    long PawnPlr_GetCenteredSlashFlag();
    long PawnPlr_GetCharSNK();
    long PawnPlr_GetComboType();
    long PawnPlr_GetController();
    vector PawnPlr_GetCrossingSynchroPos();
    long PawnPlr_GetCrossing();
    float PawnPlr_GetCurActionTimeRatio();
    vector PawnPlr_GetCurPos();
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
    vector PawnPlr_GetInteractionAreaPos();
    vector PawnPlr_GetInteractionAreaSight();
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
    vector PawnPlr_GetOldPos();
    long PawnPlr_GetPickUpNumber(long);
    object PawnPlr_GetPickUpWeaponKatana();
    long PawnPlr_GetQTEFailed();
    object PawnPlr_GetRightMagnet();
    long PawnPlr_GetShotgunModifier();
    vector PawnPlr_GetSlashAccurateDirection();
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


// PawnPlr_JumpEnd__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_JumpEnd() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0xac8) = 0;
    *(long*)((char*)m_initVars + 0xac4) = 0;
}

// PawnPlr_StabEnd__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_StabEnd() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x56c) != 0) {
        PawnPlr_TrailStabSetActivity(0, 0.0f);
    }
}

// PawnPlr_SlashEnd__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_SlashEnd() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_TrailSetActivity(0, 0.0f, 0);
    PawnPlr_WMPMixOFF();
    *(long*)((char*)m_initVars + 0xaac) = -1;
}

// PawnPlr_HiddenMoveEnd__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_HiddenMoveEnd() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_TrailSetActivity(0, 0.0f, 0);
    if (*(long*)((char*)m_initVars + 0x604) != 0) {
        SFX_NATIVE()->SfxManager_Fx_SetId_Stop(ObjMe(), *(long*)((char*)m_initVars + 0x5a8));
    }
    *(long*)((char*)m_initVars + 0x668) = 0;
    *(long*)((char*)m_initVars + 0xac8) = 0;
    *(long*)((char*)m_initVars + 0xac4) = 0;
    if (SFX_NATIVE()->SfxManager_SlowMotion_GetType() == 0xa || SFX_NATIVE()->SfxManager_SlowMotion_GetType() == 0xb) {
        SFX_NATIVE()->SfxManager_SlowMotion_SetType(0);
    }
    if (*(long*)((char*)m_initVars + 0x790) != -1) {
        PawnPlr_StopSlowMoMix();
    }
}

// PawnPlr_ScriptedActionStart__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_ScriptedActionStart() {
    SCR2CPP_Context ctx(m_scr);
    PawnPlr_StartControlled(0);
    ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject(PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCamera()))->CamFPS_StartControlled(0);
    switch (PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetScriptedActionID()) {
    case 0:
        PawnPlr_DisplayGun(0);
        PawnPlr_DisplaySword(1);
        Pawn_PlayAnim(0xc0, 1, 1.0f);
        break;
    case 1:
        PawnPlr_DisplayGun(1);
        PawnPlr_DisplaySword(0);
        PawnPlr_Play_FirstDraw();
        break;
    case 2:
        PawnPlr_DisplaySword(0);
        PawnPlr_DisplayGun(0);
        Pawn_PlayAnim(0x1d, 1, 1.0f);
        break;
    }
}

// PawnPlr_HiddenMoveShoot__20RS2_Pawn_Player_libsFP3MDF
void RS2_Pawn_Player_libs::PawnPlr_HiddenMoveShoot(MDF* mdf) {
    SCR2CPP_Context ctx(m_scr);
    MDF_OwnerGet_C((MDF*)PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCamera());
    vector cross = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCrosshairPos();
    SCR* gun = (SCR*)PawnPlr_GetGun();
    if (mdf != 0) {
        vector v2;
        vector v1 = ((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Actor_GetPointingZoneCenter();
        CAM_View3Dto2D_C(0, &v1, &v2);
        cross = v2;
    }
    ((RS2_Weapon_libs*)SCR_go_GetNativeObject(gun))->Weapon_SetForceDamageContext(*(long*)((char*)m_initVars + 0x4c), *(long*)((char*)m_initVars + 0x50), *(float*)((char*)m_initVars + 0x54), *(float*)((char*)m_initVars + 0x5c));
    long flag = 0;
    if (*(long*)((char*)m_initVars + 0x614) > 1) {
        flag = 1;
    }
    ((RS2_Weapon_libs*)SCR_go_GetNativeObject(gun))->WeaponForceShoot(ObjMe(), cross, 0, 1.0f, 1, flag);
    PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_LaunchRumble(1.0f, 0.2f);
    PawnPlr_UpdateHUDAfterShoot((MDF*)gun);
}

// PawnPlr_SlashUpdate__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_SlashUpdate() {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_initVars + 0x5d0) = -DegToRad(m_scr, *(object*)&m_obj, 35.0f);
    float ratio = ACT_ItemCurTimeRatioGet_C((ACT*)*(void**)((char*)m_vars + 0x18));
    MTH_tt_Curve* curvePtr = (MTH_tt_Curve*)*(void**)((char*)m_initVars + 0x530);
    if (*(long*)((char*)m_initVars + 0x3c) == 4) {
        curvePtr = (MTH_tt_Curve*)*(void**)((char*)m_initVars + 0x534);
    }
    *(float*)((char*)m_initVars + 0x5d4) = MTH_FloatBlend_C(*(float*)((char*)m_initVars + 0x5d0), DegToRad(m_scr, *(object*)&m_obj, 35.0f), MTH_FloatCurve_C(curvePtr, ratio));
    if (PawnPlr_ApplyPowerSlashDamages(0.2f, 1)) {
        *(long*)((char*)m_initVars + 0x58c) = COLOR_SetRGBA_C(0xff, 0x8f, 0x3f, 0xff);
    }
    if (PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_IsWMPActive()) {
        vector a = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetWMPAngles(1);
        if (a.y > 0.5f) {
            *(long*)((char*)m_initVars + 0x4ec) = 2;
        } else if (a.y < -0.5f) {
            *(long*)((char*)m_initVars + 0x4ec) = 1;
        }
    }
    PawnPlr_TrailUpdate();
}

// PawnPlr_StabUpdate__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_StabUpdate() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0xaa0) <= 0 || *(long*)((char*)m_initVars + 0xaa4) <= 0) {
        return;
    }
    MDF_OwnerGet_C((MDF*)PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCamera());
    ZDE* zde = ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject(PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCamera()))->CamFPS_GetSlashZDE();
    object ovl[20];
    long count = ZDE_ZdeMdfGetAllOverlaps_C(zde, (OBJ**)ovl, 20, 2);
    PawnPlr_PatchKatanaDamage(ovl, count, 20);
    for (long i = 0; i < count; i++) {
        OBJ* o = (OBJ*)ovl[i].m_handle;
        SCR* mdf = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)&o, lbl_1_bss_720);
        if (mdf == 0) {
            continue;
        }
        if (((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_IsActive() == 0) {
            continue;
        }
        float f30 = 0.2f;
        f30 += ((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_GetSnapDistance();
        if (((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_GetAutoDamageFromSlash() != 0) {
            ((Damage_LIB*)((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Cast_Damage_LIB())->Actor_TakeDamage(*(S_DamageContext*)((char*)m_initVars + 0x24));
            return;
        }
        if (VecDist(((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_GetPosition(), PosOf(m_obj)) > f30) {
            continue;
        }
        if (VecDot(VecNorm(((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_GetPosition() - PosOf(m_obj)), SightOf(m_obj)) < 0.95f) {
            continue;
        }
        if (o == (OBJ*)*(void**)((char*)m_initVars + 0x740)) {
            PawnPlr_EndSnap();
        }
        if (o != (OBJ*)PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLockedTarget().m_handle) {
            PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_TriggerLock_Forced(*(object*)&o);
            PawnPlr_EndSnap();
        }
        ((Damage_LIB*)((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Cast_Damage_LIB())->Actor_TakeDamage(*(S_DamageContext*)((char*)m_initVars + 0x24));
    }
    PawnPlr_TrailUpdate();
}

// PawnPlr_StabStart__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_StabStart() {
    SCR2CPP_Context ctx(m_scr);
    Actor_DamageContextOut_Reset();
    *(long*)((char*)m_initVars + 0x2c) = 1;
    *(long*)((char*)m_initVars + 0x30) = 1;
    *(long*)((char*)m_initVars + 0x38) = 0x100;
    *(long*)((char*)m_initVars + 0x3c) = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetSlashPower();
    *(float*)((char*)m_initVars + 0x60) = TIME_Get_C();
    *(float*)((char*)m_initVars + 0x58) = 0.5f;
    *(long*)((char*)m_initVars + 0x28) = 2;
    *(float*)((char*)m_initVars + 0x5c) = 29.0f * *(float*)((char*)m_initVars + 0x1e24);
    vector v28;
    OBJ_SightGet_C(m_obj, &v28);
    *(vector*)((char*)m_initVars + 0x70) = v28;
    PawnPlr_Play_StabAttack();
    PawnPlr_TrailStabSetActivity(1, 0.3f);
    object locked = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLockedTarget();
    if (locked.m_handle != 0) {
        SCR* mdf = OBJ_GetModifier(m_scr, *(object*)&m_obj, locked, lbl_1_bss_720);
        if (((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_IsDead() != 0
            || ((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_IsPlayerDetected() == 0) {
            return;
        }
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_ProcessPlayerStartMeleeAttack();
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_NotifyPlayerPowerSlash(*(object*)&locked, *(long*)((char*)m_initVars + 0x38), *(long*)((char*)m_initVars + 0x3c));
        *(float*)((char*)m_initVars + 0x728) = ((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_GetSnapDistance();
        if (*(long*)((char*)m_initVars + 0x3c) == 2) {
            *(float*)((char*)m_initVars + 0x728) += 3.6f;
            *(float*)((char*)m_initVars + 0x724) = 15.0f;
        } else {
            *(float*)((char*)m_initVars + 0x728) += 3.6f;
            *(float*)((char*)m_initVars + 0x724) = 20.0f;
        }
        if (OBJ_Dist_C(m_obj, (OBJ*)locked.m_handle) < *(float*)((char*)m_initVars + 0x728)) {
            SCR* mdf2 = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)&locked, lbl_1_bss_71C);
            if (mdf2 != 0) {
                if (((RS2_Enemy_libs*)SCR_go_GetNativeObject(mdf2))->Enemy_IsEnemySnapable(*(long*)((char*)m_initVars + 0x3c))) {
                    PawnPlr_ApplySnap(*(object*)&locked);
                }
            } else {
                PawnPlr_ApplySnap(*(object*)&locked);
            }
        }
    }
    float f31 = ((RS2_InventoryManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e8c)))->InventoryManager_GetKatanaUpgradeValue();
    long lvl = ((RS2_InventoryManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e8c)))->InventoryManager_GetKatanaUpgradeLvl();
    float v;
    if (lvl == -1) {
        v = 1.0f;
    } else {
        v = f31 * (float)(lvl + 1) + 1.0f;
    }
    long snd = 0xb;
    switch (*(long*)((char*)m_initVars + 0x3c)) {
    case 2:
        *(float*)((char*)m_initVars + 0x5c) = 29.0f * v;
        break;
    case 4:
        snd = 0xd;
        *(float*)((char*)m_initVars + 0x5c) = 49.0f * v;
        break;
    }
    PawnPlr_PlaySoundFromBank((MDF*)*(void**)((char*)m_initVars + 0x8c4), snd);
}

// PawnPlr_SlashIngredientStart__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_SlashIngredientStart() {
    SCR2CPP_Context ctx(m_scr);
    Actor_DamageContextOut_Reset();
    *(long*)((char*)m_initVars + 0x38) = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetNunchukDirection();
    *(long*)((char*)m_initVars + 0x3c) = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetSlashPower();
    *(float*)((char*)m_initVars + 0x58) = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetSlashPowerIntensity();
    long snd = 0xb;
    SCR* inp = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetInput();
    vector a124;
    vector a118;
    a124 = ((RS2_InputManager_libs*)SCR_go_GetNativeObject(inp))->InputManager_GetWMPSlashStartPos();
    a118 = ((RS2_InputManager_libs*)SCR_go_GetNativeObject(inp))->InputManager_GetWMPSlashEndPos();
    a124.z = 1.0f;
    a118.z = 1.0f;
    if (!PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_IsWMPActive()) {
        switch (*(long*)((char*)m_initVars + 0x38)) {
        case 2:
            a124 = vector(0.0f, 0.5f, 1.0f);
            a118 = vector(1.0f, 0.5f, 1.0f);
            break;
        case 1:
            a124 = vector(1.0f, 0.5f, 1.0f);
            a118 = vector(0.0f, 0.5f, 1.0f);
            break;
        case 8:
            a124 = vector(0.5f, 0.0f, 1.0f);
            a118 = vector(0.5f, 1.0f, 1.0f);
            snd = 0x7;
            break;
        default:
            a124 = vector(0.0f, 0.5f, 1.0f);
            a118 = vector(1.0f, 0.5f, 1.0f);
            break;
        }
    }
    *(vector*)((char*)m_initVars + 0x7c) = a118 - a124;
    long sp = *(long*)((char*)m_initVars + 0x3c);
    switch (sp) {
    case 1:
    case 2:
        *(float*)((char*)m_initVars + 0x5c) = 29.0f * *(float*)((char*)m_initVars + 0x1e24);
        break;
    case 4:
        snd += 2;
        *(float*)((char*)m_initVars + 0x5c) = 49.0f * *(float*)((char*)m_initVars + 0x1e24);
        break;
    default:
        snd += 1;
        *(float*)((char*)m_initVars + 0x5c) = 20.0f * *(float*)((char*)m_initVars + 0x1e24);
        break;
    }
    PawnPlr_PlaySoundFromBank((MDF*)*(void**)((char*)m_initVars + 0x8c4), snd);
    if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)((char*)m_initVars + 0x7c))) {
        return;
    }
    *(vector*)((char*)m_initVars + 0x70) = VecNorm(View2Dto3D(0, a118) - View2Dto3D(0, a124));
    vector v10c = a118 - a124;
    v10c.z = 1.0f;
    a124 = vector(0.5f, 0.5f, 1.0f);
    a118 = a124 + v10c;
    a118.z = 1.0f;
    PawnPlr_GetSlashScreenInAndOut(a124, a118);
    *(vector*)((char*)m_initVars + 0x5b8) = a124;
    *(vector*)((char*)m_initVars + 0x5c4) = a118;
    if (a118 != a124) {
        vector v100 = VecNorm(a118 - a124);
        *(float*)((char*)m_initVars + 0x4c8) = DegToRad(m_scr, *(object*)&m_obj, MTH_FloatCurve_C((MTH_tt_Curve*)*(void**)((char*)m_initVars + 0x4c4), RadToDeg(m_scr, *(object*)&m_obj, VecAngle(v100, vector(1.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 1.0f)))));
    }
    PawnPlr_DisplayGun(0);
    PawnPlr_DisplaySword(1);
    *(long*)((char*)m_initVars + 0x8d8) = 0;
    PawnPlr_Play_BashDoorSlash(*(long*)((char*)m_initVars + 0x38), *(long*)((char*)m_initVars + 0x3c));
}

// PawnPlr_HiddenMoveUpdate__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_HiddenMoveUpdate() {
    SCR2CPP_Context ctx(m_scr);
    object locked = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLockedTarget();
    SCR* mdf = 0;
    SCR* gun = (SCR*)PawnPlr_GetGun();
    if (locked.m_handle != 0) {
        mdf = OBJ_GetModifier(m_scr, *(object*)&m_obj, locked, lbl_1_bss_720);
    }
    if (PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCurrentHiddenMoveID() == 6) {
        if (ACT_ItemCurTimeRatioGet_C((ACT*)*(void**)((char*)m_vars + 0x18)) > 0.47f) {
            object lk = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLockedTarget();
            if (lk.m_handle != 0 && OBJ_Dist_C(m_obj, (OBJ*)lk.m_handle) > 5.0f && *(void**)((char*)m_initVars + 0x740) != 0) {
                *(long*)((char*)m_initVars + 0x2c) = 0x10;
                PawnPlr_ApplyChargeDamages(4.0f);
                ACT_CurPlaySpeedSet_C((ACT*)*(void**)((char*)m_vars + 0x18), 0.05f);
            } else {
                *(float*)((char*)m_initVars + 0x5f8) = ACT_ItemCurTimeRatioGet_C((ACT*)*(void**)((char*)m_vars + 0x18));
                *(long*)((char*)m_initVars + 0x2c) = 1;
                *(long*)((char*)m_initVars + 0x4c) = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCurrentHiddenMoveID();
                ACT_CurPlaySpeedSet_C((ACT*)*(void**)((char*)m_vars + 0x18), 1.0f);
            }
        }
    }
    if (*(long*)((char*)m_initVars + 0x61c) != 0) {
        goto HMU_ELSE1;
    }
    if (!(ACT_ItemCurTimeRatioGet_C((ACT*)*(void**)((char*)m_vars + 0x18)) >= *(float*)((char*)m_initVars + 0x5f8))) {
        goto HMU_ELSE1;
    }
    {
        if (*(long*)((char*)m_initVars + 0x604) != 0) {
            *(long*)((char*)m_initVars + 0x61c) = 1;
            *(vector*)((char*)m_initVars + 0x70) = VecNorm(View2Dto3DP(0, (MTH_tt_Vector3*)((char*)m_initVars + 0x5e4)) - View2Dto3DP(0, (MTH_tt_Vector3*)((char*)m_initVars + 0x5d8)));
            PawnPlr_TrailSetActivity(1, *(float*)((char*)m_initVars + 0x5f4), *(long*)((char*)m_initVars + 0x60c));
        } else {
            if (!(*(float*)((char*)m_initVars + 0x618) <= 0.0f)) {
                goto HMU_DT;
            }
            {
                *(long*)((char*)m_initVars + 0x614) = *(long*)((char*)m_initVars + 0x614) + 1;
                if (*(long*)((char*)m_initVars + 0x614) == *(long*)((char*)m_initVars + 0x610)) {
                    *(long*)((char*)m_initVars + 0x61c) = 1;
                }
                *(float*)((char*)m_initVars + 0x618) = ((RS2_Weapon_libs*)SCR_go_GetNativeObject(gun))->Weapon_GetRateOfFire();
                PawnPlr_HiddenMoveShoot((MDF*)mdf);
            }
            goto HMU_AFTER1;
HMU_DT:
            {
                float dt = SlowMotion_GetRealDT(m_scr, *(object*)&m_obj);
                *(float*)((char*)m_initVars + 0x618) -= dt;
            }
        }
        goto HMU_AFTER1;
    }
HMU_ELSE1:
    if (*(long*)((char*)m_initVars + 0x604) != 0) {
        PawnPlr_TrailUpdate();
    }
HMU_AFTER1:
    if (*(long*)((char*)m_initVars + 0x620) != 0) {
        goto HMU_AFTER2;
    }
    if (!(ACT_ItemCurTimeRatioGet_C((ACT*)*(void**)((char*)m_vars + 0x18)) >= *(float*)((char*)m_initVars + 0x5fc))) {
        goto HMU_AFTER2;
    }
    {
        *(long*)((char*)m_initVars + 0x620) = 1;
        if (*(long*)((char*)m_initVars + 0x600) != 0) {
            *(long*)((char*)m_initVars + 0x668) = 0;
            if (mdf != 0) {
                if (((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_IsDead() == 0) {
                    if (PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCurrentHiddenMoveID() == 6
                        && *(long*)((char*)m_initVars + 0x750) == 0 && *(long*)((char*)m_initVars + 0x754) == 0) {
                        PawnPlr_Sfx_Filter(5, 1);
                    }
                    PawnPlr_ApplySnap(*(object*)&locked);
                }
            }
        }
    }
HMU_AFTER2:
    if (PawnPlr_IsTrailActive()) {
        PawnPlr_ApplyPowerSlashDamages(*(float*)((char*)m_initVars + 0x5f0), *(long*)((char*)m_initVars + 0x608));
    }
    if (*(long*)((char*)m_initVars + 0x790) != -1) {
        if (((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_SlowMotion_GetType() != 0xa) {
            PawnPlr_StopSlowMoMix();
        }
    }
}

// PawnPlr_SlashStart__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_SlashStart() {
    char* b6 = lbl_1_bss_6F0;
    SCR2CPP_Context ctx(m_scr);
    Actor_DamageContextOut_Reset();
    *(long*)((char*)m_initVars + 0x2c) = 1;
    *(long*)((char*)m_initVars + 0x30) = 1;
    *(long*)((char*)m_initVars + 0x38) = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetNunchukDirection();
    *(long*)((char*)m_initVars + 0x3c) = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetSlashPower();
    *(float*)((char*)m_initVars + 0x60) = TIME_Get_C();
    *(float*)((char*)m_initVars + 0x58) = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetSlashPowerIntensity();
    *(long*)((char*)m_initVars + 0x28) = 2;
    long snd = 0xb;
    SCR* inp = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetInput();
    ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C(*(OBJ**)(b6 + 0x28), 0, 0)))->RS2_AutoTracking_Notify_Slash(*(long*)((char*)m_initVars + 0x3c));
    vector a178;
    vector a16c;
    a178 = ((RS2_InputManager_libs*)SCR_go_GetNativeObject(inp))->InputManager_GetWMPSlashStartPos();
    a16c = ((RS2_InputManager_libs*)SCR_go_GetNativeObject(inp))->InputManager_GetWMPSlashEndPos();
    a178.z = 1.0f;
    a16c.z = 1.0f;
    if (!PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_IsWMPActive()) {
        switch (*(long*)((char*)m_initVars + 0x38)) {
        case 2:
            a178 = vector(0.0f, 0.5f, 1.0f);
            a16c = vector(1.0f, 0.5f, 1.0f);
            break;
        case 1:
            a178 = vector(1.0f, 0.5f, 1.0f);
            a16c = vector(0.0f, 0.5f, 1.0f);
            break;
        case 8:
            a178 = vector(0.5f, 0.0f, 1.0f);
            a16c = vector(0.5f, 1.0f, 1.0f);
            snd = 0x7;
            break;
        default:
            a178 = vector(0.0f, 0.5f, 1.0f);
            a16c = vector(1.0f, 0.5f, 1.0f);
            break;
        }
    }
    *(vector*)((char*)m_initVars + 0x7c) = a16c - a178;
    float f31 = ((RS2_InventoryManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e8c)))->InventoryManager_GetKatanaUpgradeValue();
    long lvl = ((RS2_InventoryManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e8c)))->InventoryManager_GetKatanaUpgradeLvl();
    float v;
    if (lvl == -1) {
        v = 1.0f;
    } else {
        v = f31 * (float)(lvl + 1) + 1.0f;
    }
    switch (*(long*)((char*)m_initVars + 0x3c)) {
    case 1:
        *(float*)((char*)m_initVars + 0x5c) = v;
        break;
    case 2:
        *(float*)((char*)m_initVars + 0x5c) = 29.0f * v;
        break;
    case 4:
        snd += 2;
        *(float*)((char*)m_initVars + 0x5c) = 49.0f * v;
        break;
    default:
        snd += 1;
        *(float*)((char*)m_initVars + 0x5c) = 20.0f * v;
        break;
    }
    PawnPlr_PlaySoundFromBank((MDF*)*(void**)((char*)m_initVars + 0x8c4), snd);
    if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)((char*)m_initVars + 0x7c))) {
        return;
    }
    *(vector*)((char*)m_initVars + 0x70) = VecNorm(View2Dto3D(0, a16c) - View2Dto3D(0, a178));
    if (*(long*)((char*)m_initVars + 0x2c) == 1 && *(long*)((char*)m_initVars + 0x704) == 0) {
        long r27 = *(long*)((char*)m_initVars + 0x3c);
        object locked = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLockedTarget();
        if (locked.m_handle != 0) {
            SCR* mdf = OBJ_GetModifier(m_scr, *(object*)&m_obj, locked, *(unsigned long*)(b6 + 0x2c));
            if (mdf != 0 && ((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Pawn_GetPawnType() == 2) {
                if (r27 == 4) {
                    r27 = 2;
                } else if (r27 == 2) {
                    r27 = 1;
                }
            }
        }
        ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject(PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCamera()))->CamFPS_StartProceduralSlash(VecNorm(a16c - a178), r27);
    }
    if (*(long*)((char*)m_initVars + 0x4c0) != 0) {
        vector v160 = a16c - a178;
        v160.z = 1.0f;
        a178 = vector(0.5f, 0.5f, 1.0f);
        a16c = a178 + v160;
        a16c.z = 1.0f;
        PawnPlr_GetSlashScreenInAndOut(a178, a16c);
        *(vector*)((char*)m_initVars + 0x5b8) = a178;
        *(vector*)((char*)m_initVars + 0x5c4) = a16c;
    }
    if (a16c != a178) {
        vector v154 = VecNorm(a16c - a178);
        *(float*)((char*)m_initVars + 0x4c8) = DegToRad(m_scr, *(object*)&m_obj, MTH_FloatCurve_C((MTH_tt_Curve*)*(void**)((char*)m_initVars + 0x4c4), RadToDeg(m_scr, *(object*)&m_obj, VecAngle(v154, vector(1.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 1.0f)))));
    }
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_ProcessPlayerStartMeleeAttack();
    if (*(long*)((char*)m_initVars + 0x3c) != 1 && OBJ_ControlTest_C(m_obj, 0x20) != 0) {
        PawnPlr_TrailSetActivity(1, 0.27f, 0);
    }
    PawnPlr_DisplayGun(0);
    PawnPlr_DisplaySword(1);
    *(long*)((char*)m_initVars + 0x8d8) = 0;
    PawnPlr_Play_PowerSlashAttack(*(long*)((char*)m_initVars + 0x38), *(long*)((char*)m_initVars + 0x3c));
    object lk38 = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLockedTarget();
    if (PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_Get3CMode() == 2 && lk38.m_handle == 0) {
        lk38 = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetPrelockTarget();
    }
    if (lk38.m_handle != 0) {
        SCR* mdf = OBJ_GetModifier(m_scr, *(object*)&m_obj, lk38, *(unsigned long*)(b6 + 0x30));
        if (((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_IsDead() != 0
            || ((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_IsPlayerDetected() == 0) {
            return;
        }
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_NotifyPlayerPowerSlash(*(object*)&lk38, *(long*)((char*)m_initVars + 0x38), *(long*)((char*)m_initVars + 0x3c));
        *(float*)((char*)m_initVars + 0x728) = ((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Actor_GetSnapDistance();
        if (*(long*)((char*)m_initVars + 0x3c) == 2) {
            *(float*)((char*)m_initVars + 0x728) += 3.6f;
            *(float*)((char*)m_initVars + 0x724) = 15.0f;
        } else {
            *(float*)((char*)m_initVars + 0x728) += 3.6f;
            *(float*)((char*)m_initVars + 0x724) = 20.0f;
        }
        if (OBJ_Dist_C(m_obj, (OBJ*)lk38.m_handle) < *(float*)((char*)m_initVars + 0x728)) {
            SCR* mdf2 = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)&lk38, *(unsigned long*)(b6 + 0x2c));
            if (mdf2 != 0) {
                if (((RS2_Enemy_libs*)SCR_go_GetNativeObject(mdf2))->Enemy_IsEnemySnapable(*(long*)((char*)m_initVars + 0x3c))) {
                    PawnPlr_ApplySnap(*(object*)&lk38);
                }
            } else {
                PawnPlr_ApplySnap(*(object*)&lk38);
            }
        }
    }
    *(long*)((char*)m_initVars + 0x1f28) = 0;
}
inline long HmIsSet(const object& o) { return (long)o.m_handle != 0; }
// PawnPlr_HiddenMoveStart__20RS2_Pawn_Player_libsFv
void RS2_Pawn_Player_libs::PawnPlr_HiddenMoveStart() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCamera();
    OBJ_PosGet_C(m_obj, &pos);
    pos.z = 0.0f;
    long pid = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCurrentHiddenMoveID();
    long moff = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetCurrentHiddenMoveOffset();
    ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)lbl_1_bss_718, 0, 0)))->RS2_AutoTracking_Notify_HiddenMove(pid);
    if (*(long*)((char*)m_initVars + 0x5a8) == -1) {
        *(long*)((char*)m_initVars + 0x5a8) = SFX_NATIVE()->SfxManager_Fx_GetId(ObjMe(), 0x4000d, object());
        SFX_NATIVE()->SfxManager_Fx_SetId_SetFather(ObjMe(), *(long*)((char*)m_initVars + 0x5a8), ObjFromHandle((long)SKL_ObjGetByChannel_C((SKL*)OBJ_MDFGet_C(m_obj, 6, 0), 0x3b)));
    }
    *(long*)((char*)m_initVars + 0x608) = 1;
    *(float*)((char*)m_initVars + 0x5f0) = 0.2f;
    *(float*)((char*)m_initVars + 0x5f4) = 0.27f;
    *(float*)((char*)m_initVars + 0x5f8) = 0.0f;
    *(float*)((char*)m_initVars + 0x5fc) = 0.0f;
    *(long*)((char*)m_initVars + 0x600) = 1;
    *(long*)((char*)m_initVars + 0x60c) = 0;
    *(long*)((char*)m_initVars + 0x61c) = 0;
    *(long*)((char*)m_initVars + 0x620) = 0;
    *(long*)((char*)m_initVars + 0x604) = 1;
    *(long*)((char*)m_initVars + 0x614) = 0;
    *(float*)((char*)m_initVars + 0x618) = 0.0f;
    Actor_DamageContextOut_Reset();
    *(long*)((char*)m_initVars + 0x2c) = 1;
    *(long*)((char*)m_initVars + 0x30) = 1;
    *(long*)((char*)m_initVars + 0x3c) = 4;
    *(float*)((char*)m_initVars + 0x60) = TIME_Get_C();
    *(float*)((char*)m_initVars + 0x58) = 1.0f;
    *(long*)((char*)m_initVars + 0x28) = 2;
    *(long*)((char*)m_initVars + 0x4c) = pid;
    switch (pid) {
    case 0:
        *(long*)((char*)m_initVars + 0x38) = 8;
        *(float*)((char*)m_initVars + 0x5c) = 100.0f * *(float*)((char*)m_initVars + 0x1e24);
        *(long*)((char*)m_initVars + 0x50) = 3;
        *(vector*)((char*)m_initVars + 0x5d8) = vector(0.4f, 0.0f, 1.0f);
        *(vector*)((char*)m_initVars + 0x5e4) = vector(0.6f, 1.0f, 1.0f);
        *(float*)((char*)m_initVars + 0x5d0) = -DegToRad(m_scr, *(object*)&m_obj, 35.0f);
        *(float*)((char*)m_initVars + 0x5d4) = DegToRad(m_scr, *(object*)&m_obj, 35.0f);
        *(float*)((char*)m_initVars + 0x724) = 30.0f;
        *(float*)((char*)m_initVars + 0x728) = 10.0f - MTH_VecDistance_C(&pos, (MTH_tt_Vector3*)((char*)m_initVars + 0xacc));
        break;
    case 1:
        *(long*)((char*)m_initVars + 0x38) = 256;
        *(float*)((char*)m_initVars + 0x5c) = 70.0f * *(float*)((char*)m_initVars + 0x1e24);
        *(long*)((char*)m_initVars + 0x50) = 2;
        *(vector*)((char*)m_initVars + 0x5d8) = vector(0.0f, 0.5f, 1.0f);
        *(vector*)((char*)m_initVars + 0x5e4) = vector(1.0f, 0.5f, 1.0f);
        *(float*)((char*)m_initVars + 0x5d0) = -DegToRad(m_scr, *(object*)&m_obj, 5.0f);
        *(float*)((char*)m_initVars + 0x5d4) = DegToRad(m_scr, *(object*)&m_obj, 5.0f);
        *(float*)((char*)m_initVars + 0x5f8) = 0.5f;
        *(float*)((char*)m_initVars + 0x5fc) = 0.4f;
        *(long*)((char*)m_initVars + 0x60c) = 1;
        *(float*)((char*)m_initVars + 0x724) = 32.0f;
        *(float*)((char*)m_initVars + 0x728) = 3.0f;
        if (*(long*)((char*)m_initVars + 0x660) == 3) {
            *(float*)((char*)m_initVars + 0x728) = 6.0f;
        }
        {
            object lk;
            lk = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLockedTarget();
            if (HmIsSet(lk)) {
                if (OBJ_Dist_C(m_obj, (OBJ*)lk.m_handle) > 4.0f) {
                    SFX_NATIVE()->SfxManager_SlowMotion_SetType(14);
                }
            }
        }
        *(long*)((char*)m_initVars + 0x668) = 1;
        *(long*)((char*)m_initVars + 0x65c) = *(long*)((char*)m_initVars + 0x660);
        *(float*)((char*)m_initVars + 0x66c) = 0.75f;
        break;
    case 2:
        *(long*)((char*)m_initVars + 0x38) = 8;
        *(float*)((char*)m_initVars + 0x5c) = 40.0f * *(float*)((char*)m_initVars + 0x1e24);
        *(long*)((char*)m_initVars + 0x50) = 1;
        *(long*)((char*)m_initVars + 0x48) = 2;
        *(vector*)((char*)m_initVars + 0x5d8) = vector(0.4f, 0.0f, 1.0f);
        *(vector*)((char*)m_initVars + 0x5e4) = vector(0.6f, 1.0f, 1.0f);
        *(float*)((char*)m_initVars + 0x5d0) = -DegToRad(m_scr, *(object*)&m_obj, 5.0f);
        *(float*)((char*)m_initVars + 0x5d4) = DegToRad(m_scr, *(object*)&m_obj, 5.0f);
        *(float*)((char*)m_initVars + 0x5f8) = 0.35f;
        *(float*)((char*)m_initVars + 0x5fc) = 0.3f;
        *(long*)((char*)m_initVars + 0x60c) = 1;
        *(float*)((char*)m_initVars + 0x724) = 30.0f;
        *(float*)((char*)m_initVars + 0x728) = 3.0f;
        {
            object lk;
            lk = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLockedTarget();
            if (HmIsSet(lk)) {
                if (OBJ_Dist_C(m_obj, (OBJ*)lk.m_handle) > 4.0f) {
                    SFX_NATIVE()->SfxManager_SlowMotion_SetType(14);
                }
            }
        }
        *(long*)((char*)m_initVars + 0x668) = 1;
        *(long*)((char*)m_initVars + 0x65c) = *(long*)((char*)m_initVars + 0x660);
        *(float*)((char*)m_initVars + 0x66c) = 0.75f;
        break;
    case 3:
        *(long*)((char*)m_initVars + 0x38) = 8;
        *(float*)((char*)m_initVars + 0x5c) = 120.0f * *(float*)((char*)m_initVars + 0x1e24);
        *(long*)((char*)m_initVars + 0x50) = 3;
        *(vector*)((char*)m_initVars + 0x5d8) = vector(0.4f, 0.0f, 1.0f);
        *(vector*)((char*)m_initVars + 0x5e4) = vector(0.6f, 1.0f, 1.0f);
        *(float*)((char*)m_initVars + 0x5d0) = -DegToRad(m_scr, *(object*)&m_obj, 35.0f);
        *(float*)((char*)m_initVars + 0x5d4) = DegToRad(m_scr, *(object*)&m_obj, 35.0f);
        *(float*)((char*)m_initVars + 0x5f8) = 0.5f;
        *(float*)((char*)m_initVars + 0x5fc) = 0.35f;
        *(float*)((char*)m_initVars + 0x724) = 28.0f;
        *(float*)((char*)m_initVars + 0x728) = 12.0f;
        {
            object lk;
            lk = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLockedTarget();
            if (HmIsSet(lk)) {
                if (OBJ_Dist_C(m_obj, (OBJ*)lk.m_handle) > 4.0f) {
                    SFX_NATIVE()->SfxManager_SlowMotion_SetType(14);
                }
            }
        }
        *(long*)((char*)m_initVars + 0x668) = 1;
        *(long*)((char*)m_initVars + 0x65c) = *(long*)((char*)m_initVars + 0x660);
        *(float*)((char*)m_initVars + 0x66c) = 0.75f;
        break;
    case 4:
        if (moff == 0) {
            *(long*)((char*)m_initVars + 0x38) = 1;
            *(vector*)((char*)m_initVars + 0x5d8) = vector(1.0f, 0.5f, 1.0f);
            *(vector*)((char*)m_initVars + 0x5e4) = vector(0.0f, 0.5f, 1.0f);
        } else {
            *(long*)((char*)m_initVars + 0x38) = 2;
            *(vector*)((char*)m_initVars + 0x5d8) = vector(0.0f, 0.5f, 1.0f);
            *(vector*)((char*)m_initVars + 0x5e4) = vector(1.0f, 0.5f, 1.0f);
        }
        *(float*)((char*)m_initVars + 0x5c) = 90.0f * *(float*)((char*)m_initVars + 0x1e24);
        *(long*)((char*)m_initVars + 0x50) = 1;
        *(float*)((char*)m_initVars + 0x5d0) = -DegToRad(m_scr, *(object*)&m_obj, 10.0f);
        *(float*)((char*)m_initVars + 0x5d4) = DegToRad(m_scr, *(object*)&m_obj, 10.0f);
        *(float*)((char*)m_initVars + 0x5f0) = 1.25f;
        *(long*)((char*)m_initVars + 0x608) = 0;
        *(float*)((char*)m_initVars + 0x5f4) = 0.7f;
        *(float*)((char*)m_initVars + 0x5f8) = 0.1f;
        *(float*)((char*)m_initVars + 0x5fc) = 0.1f;
        *(long*)((char*)m_initVars + 0x600) = 0;
        break;
    case 5:
        if (moff == 0) {
            *(long*)((char*)m_initVars + 0x38) = 1;
            *(vector*)((char*)m_initVars + 0x5d8) = vector(1.0f, 0.5f, 1.0f);
            *(vector*)((char*)m_initVars + 0x5e4) = vector(0.0f, 0.5f, 1.0f);
        } else {
            *(long*)((char*)m_initVars + 0x38) = 2;
            *(vector*)((char*)m_initVars + 0x5d8) = vector(0.0f, 0.5f, 1.0f);
            *(vector*)((char*)m_initVars + 0x5e4) = vector(1.0f, 0.5f, 1.0f);
        }
        *(float*)((char*)m_initVars + 0x5c) = 90.0f * *(float*)((char*)m_initVars + 0x1e24);
        *(long*)((char*)m_initVars + 0x50) = 1;
        *(float*)((char*)m_initVars + 0x5d0) = -DegToRad(m_scr, *(object*)&m_obj, 20.0f);
        *(float*)((char*)m_initVars + 0x5d4) = DegToRad(m_scr, *(object*)&m_obj, 20.0f);
        *(float*)((char*)m_initVars + 0x5f8) = 0.25f;
        *(float*)((char*)m_initVars + 0x5fc) = 0.25f;
        *(float*)((char*)m_initVars + 0x724) = 30.0f;
        *(float*)((char*)m_initVars + 0x728) = 6.0f;
        *(long*)((char*)m_initVars + 0x668) = 1;
        *(long*)((char*)m_initVars + 0x65c) = *(long*)((char*)m_initVars + 0x660);
        *(float*)((char*)m_initVars + 0x66c) = 0.5f;
        break;
    case 6:
        if (moff == 0) {
            *(long*)((char*)m_initVars + 0x38) = 1;
            *(vector*)((char*)m_initVars + 0x5d8) = vector(1.0f, 0.5f, 1.0f);
            *(vector*)((char*)m_initVars + 0x5e4) = vector(0.0f, 0.5f, 1.0f);
        } else {
            *(long*)((char*)m_initVars + 0x38) = 2;
            *(vector*)((char*)m_initVars + 0x5d8) = vector(0.0f, 0.5f, 1.0f);
            *(vector*)((char*)m_initVars + 0x5e4) = vector(1.0f, 0.5f, 1.0f);
        }
        *(float*)((char*)m_initVars + 0x5c) = 120.0f * *(float*)((char*)m_initVars + 0x1e24);
        *(long*)((char*)m_initVars + 0x50) = 2;
        *(long*)((char*)m_initVars + 0x48) = 2;
        *(float*)((char*)m_initVars + 0x5d0) = -DegToRad(m_scr, *(object*)&m_obj, 35.0f);
        *(float*)((char*)m_initVars + 0x5d4) = DegToRad(m_scr, *(object*)&m_obj, 35.0f);
        *(float*)((char*)m_initVars + 0x5f8) = 1.0f;
        *(float*)((char*)m_initVars + 0x5fc) = 0.45f;
        *(long*)((char*)m_initVars + 0x608) = 0;
        *(float*)((char*)m_initVars + 0x5f4) = 0.5f;
        *(float*)((char*)m_initVars + 0x724) = 40.0f;
        *(float*)((char*)m_initVars + 0x728) = 20.0f;
        *(long*)((char*)m_initVars + 0x668) = 1;
        *(long*)((char*)m_initVars + 0x65c) = *(long*)((char*)m_initVars + 0x660);
        *(float*)((char*)m_initVars + 0x66c) = 0.5f;
        break;
    case 7:
        Actor_DamageContextOut_Reset();
        switch (moff) {
        case 0:
            *(float*)((char*)m_initVars + 0x5c) = 0.2f;
            break;
        case 1:
            *(float*)((char*)m_initVars + 0x5c) = 0.0f;
            break;
        case 2:
            *(float*)((char*)m_initVars + 0x5c) = 0.3f;
            break;
        default:
            *(float*)((char*)m_initVars + 0x5c) = 0.0f;
            break;
        }
        *(long*)((char*)m_initVars + 0x4c) = pid;
        *(long*)((char*)m_initVars + 0x50) = 3;
        *(float*)((char*)m_initVars + 0x5f8) = 0.3f;
        *(long*)((char*)m_initVars + 0x604) = 0;
        *(long*)((char*)m_initVars + 0x600) = 0;
        *(long*)((char*)m_initVars + 0x610) = 1;
        *(float*)((char*)m_initVars + 0x66c) = 0.75f;
        if (PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLastAction() == 0x13) {
            *(long*)((char*)m_initVars + 0x668) = 1;
            *(long*)((char*)m_initVars + 0x65c) = *(long*)((char*)m_initVars + 0x660);
        } else if (PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLastAction() == 0xf) {
            *(long*)((char*)m_initVars + 0xac8) = 1;
            object lk7;
            lk7 = PC_NATIVE(*(SCR**)((char*)m_initVars + 0x48c))->PC_GetLockedTarget();
            *(long*)((char*)m_initVars + 0xac4) = (long)lk7.m_handle;
        }
        if (moff == 2) {
            *(long*)((char*)m_initVars + 0x610) = 3;
            SFX_NATIVE()->SfxManager_SlowMotion_SetType(11);
        } else if (moff == 3) {
            *(float*)((char*)m_initVars + 0x5f8) = 0.4f;
        }
        break;
    default:
        DBG_TraceString_C(m_scr, 2, "Hidden move asked isn't managed (yet) ");
        DBG_TraceEOL_C(m_scr, 2);
        break;
    }
    PawnPlr_DisplaySword(*(long*)((char*)m_initVars + 0x604));
    PawnPlr_DisplayGun(*(long*)((char*)m_initVars + 0x604) == 0);
    if (*(long*)((char*)m_initVars + 0x604) != 0) {
        object me8 = ObjMe();
        SFX_NATIVE()->SfxManager_Fx_SetId_Play(me8, *(long*)((char*)m_initVars + 0x5a8));
    }
    if (*(long*)((char*)m_initVars + 0x604) == 0 && moff == 3) {
        PawnPlr_WeaponSwitchHand(0);
    }
    long animIdx;
    if (pid < 4) {
        animIdx = pid + 0x45;
    } else if (pid < 7) {
        animIdx = (pid - 4) * 2 + 0x49;
    } else {
        animIdx = (pid - 7) * 4 + 0x4f;
    }
    animIdx += moff;
    Pawn_PlayAnim(animIdx, 1, 1.0f);
}
