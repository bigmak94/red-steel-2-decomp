#pragma pool_data on
#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
struct S_DamageContext;

void* SCR_go_GetUniverseInit();
long Global_IsLoadingCheckPoint(SCR* scr, object o);
long Global_IsTransitingMaps(SCR* scr, object o);
long OBJ_IsDuplicated_C(OBJ* o);
void Global_ResetCheckstock(SCR* scr, object o, long* p);
unsigned long OBJ_KeyGet_C(OBJ* o);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
// The unit's statics; the two objects are constructed by its static initializer (fn_1_10A10).
static object lbl_1_bss_38;
static object lbl_1_bss_3C;
static unsigned long lbl_1_bss_40;
static unsigned long lbl_1_bss_44;
static unsigned long lbl_1_bss_48;

// Actor base (declared here, defined in another translation unit).
// Y holds the model base and the Damage vbptr (0x8); the CheckPoint vbptr lands after Y at 0x50.
class RS2_Actor_Enhanced_Y : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad[0x50 - 0x0C];
};
// The Actor virtuals (and the Damage_LIB overrides) are declared by RS2_Actor_Enhanced_libs: the Damage_LIB
// thunks of this unit's vtables are then named @120@12@...__23RS2_Actor_Enhanced_libs like the original.
class RS2_Actor_Enhanced_libs : public RS2_Actor_Enhanced_Y {
public:
    virtual ~RS2_Actor_Enhanced_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long v);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long v);
    virtual void Actor_TakeDamage(S_DamageContext ctx);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long v);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long v);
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
    virtual object Actor_GetImpactAreaObject(long i);
    virtual object Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float f);
    virtual void Actor_DamageContext_Reset(S_DamageContext& ctx);
};
class RS2_Actor_Enhanced : public RS2_Actor_Enhanced_libs, public virtual CheckPoint_LIB {
public:
    RS2_Actor_Enhanced(SCR* scr);
    virtual ~RS2_Actor_Enhanced();
};

class RS2_Weapon_libs : public RS2_Actor_Enhanced {
public:
    void* m_vars;        // 0x54
    void* m_initVars;    // 0x58
    void* m_staticVars;  // 0x5C
    long m_chkInit;      // 0x60
    long m_fnInit;       // 0x64
    long m_pubInit;      // 0x68
    long m_cmdInit;      // 0x6C

    RS2_Weapon_libs(SCR* scr);
    virtual ~RS2_Weapon_libs();
    virtual long Actor_GetValidKey(object o);
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual long Actor_CheckpointPersistancy();
    virtual void Weapon_UpgradeMeshUpdate();
    virtual void WeaponGetDataSets();
    virtual void WeaponInit();
    virtual long Weapon_GetBoneIdForMuzzle();
    virtual vector Weapon_GetTrailOffset();
    virtual vector Weapon_GetMuzzleOffset();
    virtual void Weapon_SfxFeedbackFFShoot(vector v);
    virtual void Weapon_Play_Sound(long id);
    virtual void Weapon_Play_AnimForced(long id);
    virtual void Weapon_Play_Shoot();
    virtual void Weapon_End_Shoot();
    virtual long WeaponShoot(object o, vector a, vector b, long c);
    virtual void Weapon_PlayImpactSFX(long id, vector a, vector b, long c, object o);
    virtual void Weapon_AddMuzzle();
    virtual long Weapon_IsReloadNeeded();
    virtual void Weapon_Play_Anim(long id);
    virtual long Weapon_IsAnimFinished();
    virtual void Weapon_Stop_Sound(long id);
    virtual long Weapon_GetShootAnimID();
    virtual void Weapon_Idle();
    virtual long Weapon_Reload(float f);
    virtual long Weapon_ReloadOneBullet();
    virtual void Weapon_StopReloadOneBullet();
    virtual void Weapon_Play_FirstDraw();
    virtual void Weapon_Play_Draw();
    virtual void Weapon_Play_Sheath();
    virtual long Weapon_IsRearmNeededNeed();
    virtual void Weapon_PlayRearm();
    virtual long Weapon_GetRearmAnimID();
    virtual void Weapon_StopReload(long id);
    virtual void Weapon_CancelReload();
    virtual long Weapon_CanAutoReload();
    virtual void Weapon_UpdateAnimSpeed();
    virtual long Weapon_IsPlayerWeapon();

    // non-virtual members of this packet and their callees in other packets
    long Weapon_LastInit(ViD_tt_Stock_& stk);
    static long TRIGGER_Weapon_LastInit(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_Weapon_SfxFeedbackShoot(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_Weapon_OnDestroy(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_Weapon_FirstInit(void* self, ViD_tt_Stock_& stk);
    long Weapon_SfxFeedbackShoot(ViD_tt_Stock_& stk);
    long Weapon_OnDestroy(ViD_tt_Stock_& stk);
    long Weapon_FirstInit(ViD_tt_Stock_& stk);
    static void Weapon_Functions_StaticInit();
    long Weapon_Functions_Init(SCR* scr);
    static void Weapon_Public_StaticInit();
    long Weapon_Public_Init(SCR* scr);
    static void Weapon_Commands_StaticInit();
    long Weapon_Commands_Init(SCR* scr);
    static void Weapon_Checkpoints_StaticInit();
    long Weapon_Checkpoints_Init(SCR* scr);
    void Weapon_AddUpgrade(long v);
    long Weapon_Upgrade(ViD_tt_Stock_& stk);
    static long TRIGGER_Weapon_Upgrade(void* self, ViD_tt_Stock_& stk);
    static void StaticInit();
    void Init(SCR* scr);
};

void RS2_Weapon_libs::StaticInit() {
    Weapon_Checkpoints_StaticInit();
    Weapon_Functions_StaticInit();
    Weapon_Public_StaticInit();
    Weapon_Commands_StaticInit();
}

void RS2_Weapon_libs::Init(SCR* scr) {
    m_chkInit = Weapon_Checkpoints_Init(scr);
    m_fnInit = Weapon_Functions_Init(scr);
    m_pubInit = Weapon_Public_Init(scr);
    m_cmdInit = Weapon_Commands_Init(scr);
}

long RS2_Weapon_libs::Weapon_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13E68)) {
        object a;
        a.m_handle = m_obj;
        if (!Global_IsLoadingCheckPoint(m_scr, a)) {
            object b;
            b.m_handle = m_obj;
            if (!Global_IsTransitingMaps(m_scr, b)) {
                if (!OBJ_IsDuplicated_C(m_obj)) {
                    object c;
                    c.m_handle = m_obj;
                    long x[6];
                    Global_ResetCheckstock(m_scr, c, x);
                    Actor_CheckpointExchange(x, 0);
                    OBJ* o = m_obj;
                    CheckPoint_LIB* cp = this;
                    cp->ChkPt_SaveCheckPointInfosForObject(OBJ_KeyGet_C(o), x);
                }
            }
        }
    }
    return 0;
}

long RS2_Weapon_libs::TRIGGER_Weapon_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Weapon_libs*)self)->Weapon_LastInit(stk);
}

long RS2_Weapon_libs::TRIGGER_Weapon_SfxFeedbackShoot(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Weapon_libs*)self)->Weapon_SfxFeedbackShoot(stk);
}

long RS2_Weapon_libs::TRIGGER_Weapon_OnDestroy(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Weapon_libs*)self)->Weapon_OnDestroy(stk);
}

long RS2_Weapon_libs::TRIGGER_Weapon_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Weapon_libs*)self)->Weapon_FirstInit(stk);
}

void RS2_Weapon_libs::Weapon_Functions_StaticInit() {
    lbl_1_bss_48 = 0x7e305fea;
    lbl_1_bss_44 = 0x073001d0;
    lbl_1_bss_40 = 0x100004cd;
    lbl_1_bss_3C.m_handle = LOA_pt_KeySearchRealAddress(0x84303226, 0);
    lbl_1_bss_38.m_handle = LOA_pt_KeySearchRealAddress(0x8430322a, 0);
}

long RS2_Weapon_libs::Weapon_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_Weapon_libs::Weapon_Public_StaticInit() {
}

long RS2_Weapon_libs::Weapon_Public_Init(SCR* scr) {
    return 0;
}

long RS2_Weapon_libs::Weapon_Upgrade(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Weapon_AddUpgrade(*(long*)&stk);
    return 0;
}

long RS2_Weapon_libs::TRIGGER_Weapon_Upgrade(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Weapon_libs*)self)->Weapon_Upgrade(stk);
}

void RS2_Weapon_libs::Weapon_Commands_StaticInit() {
}

long RS2_Weapon_libs::Weapon_Commands_Init(SCR* scr) {
    return 0;
}


RS2_Weapon_libs::RS2_Weapon_libs(SCR* scr) : RS2_Actor_Enhanced(scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_Weapon_libs::~RS2_Weapon_libs() {}
