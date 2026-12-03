#include "ai2cpp/interfaces.h"

struct S_DamageContext;
struct SCR_tt_Function_;
extern void* lbl_1_bss_50;
void SCR_TrackCurChangeNow_C(SCR_tt_Function_* f);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;        // 0xC
    void* m_initVars;    // 0x10
    void* m_staticVars;  // 0x14
    char pad18[0x0c];    // 0x18..0x24
    RS2_Actor_libs(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual long Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext ctx);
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
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    char pad24[0x0c];    // 0x24..0x30
    RS2_Actor(SCR* scr);
    virtual ~RS2_Actor();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

class RS2_Actor_Enhanced_libs : public RS2_Actor {
public:
    void* m_vars;        // 0x30
    void* m_initVars;    // 0x34
    void* m_staticVars;  // 0x38
    void* m_fnInit;      // 0x3C
    void* m_publicInit;  // 0x40
    RS2_Actor_Enhanced_libs(SCR* scr);
    virtual ~RS2_Actor_Enhanced_libs();
    virtual long Actor_IsDead();
    virtual long Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext ctx);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual long Actor_CanFeedbackTargetting();
    virtual void Actor_DamageContext_Reset(S_DamageContext& ctx);
    static void Actor_Enhanced_Functions_Init(SCR* scr);
    static void Actor_Enhanced_Public_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

struct RS2_Weapon_Pad12 { char p[0x0c]; };
class RS2_Weapon_libs : public RS2_Actor_Enhanced_libs, public RS2_Weapon_Pad12, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x54
    void* m_initVars;    // 0x58
    void* m_staticVars;  // 0x5C
    char pad60[0x10];    // 0x60..0x70
    RS2_Weapon_libs(SCR* scr);
    virtual ~RS2_Weapon_libs();
    virtual long Actor_GetValidKey(object o);
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual long Actor_CheckpointPersistancy();
    virtual void Weapon_UpgradeMeshUpdate();
    virtual void WeaponGetDataSets();
    virtual void WeaponInit();
    virtual vector Weapon_GetBoneIdForMuzzle();
    virtual vector Weapon_GetTrailOffset();
    virtual vector Weapon_GetMuzzleOffset();
    virtual void Weapon_SfxFeedbackFFShoot(vector v);
    virtual void Weapon_Play_Sound(long);
    virtual void Weapon_Play_AnimForced(long);
    virtual void Weapon_Play_Shoot();
    virtual void Weapon_End_Shoot();
    virtual void WeaponShoot(object o, vector a, vector b, long c);
    virtual void Weapon_PlayImpactSFX(long a, vector b, vector c, object d);
    virtual void Weapon_AddMuzzle();
    virtual long Weapon_IsReloadNeeded();
    virtual void Weapon_Play_Anim(long);
    virtual long Weapon_IsAnimFinished();
    virtual void Weapon_Stop_Sound(long);
    virtual long Weapon_GetShootAnimID();
    virtual void Weapon_Idle();
    virtual void Weapon_Reload(float);
    virtual void Weapon_ReloadOneBullet();
    virtual void Weapon_StopReloadOneBullet();
    virtual void Weapon_Play_FirstDraw();
    virtual void Weapon_Play_Draw();
    virtual void Weapon_Play_Sheath();
    virtual long Weapon_IsRearmNeededNeed();
    virtual void Weapon_PlayRearm();
    virtual long Weapon_GetRearmAnimID();
    virtual void Weapon_StopReload(long);
    virtual void Weapon_CancelReload();
    virtual long Weapon_CanAutoReload();
    virtual void Weapon_UpdateAnimSpeed();
    virtual long Weapon_IsPlayerWeapon();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Weapon : public RS2_Weapon_libs {
public:
    void* m_vars;        // 0x70
    void* m_initVars;    // 0x74
    void* m_staticVars;  // 0x78
    RS2_Weapon(SCR* scr);
    virtual ~RS2_Weapon();
    static RS2_Weapon* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _Weapon_State_Init();
    long _Weapon_State_Loop();
    static long TRACK_Weapon_State_Init(void* self, unsigned long);
    static long TRACK_Weapon_State_Loop(void* self, unsigned long);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

RS2_Weapon::RS2_Weapon(SCR* scr) : RS2_Weapon_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_Weapon::~RS2_Weapon() {}
Damage_LIB* RS2_Weapon::Cast_Damage_LIB() { return this; }
CheckPoint_LIB* RS2_Weapon::Cast_CheckPoint_LIB() { return this; }
Message_LIB* RS2_Weapon::Cast_Message_LIB() {}
Ingredient_LIB* RS2_Weapon::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Weapon::Cast_Quest_LIB() {}
RS2_Weapon* RS2_Weapon::Create(SCR* scr) { return new RS2_Weapon(scr); }
// NONMATCHING: 74% constant computation order (register choice)
void RS2_Weapon::StaticInit() {
    unsigned long* b = (unsigned long*)&lbl_1_bss_50;
    RS2_Weapon_libs::StaticInit();
    unsigned long hi = 0x10000000;
    unsigned long mid = 0x07300000;
    unsigned long c = mid + 0x1d0;
    unsigned long d = 0xa0000000;
    unsigned long e = hi + 0x119;
    unsigned long f = hi + 0x4cd;
    unsigned long g = d + 0x2637;
    b[3] = e;
    b[2] = c;
    b[1] = f;
    b[0] = (unsigned long)LOA_pt_KeySearchRealAddress(g, 0);
}
void RS2_Weapon::Init(SCR* scr) {}
long RS2_Weapon::_Weapon_State_Init() {
    SCR_TrackCurChangeNow_C((SCR_tt_Function_*)lbl_1_bss_50);
    return 5;
}
long RS2_Weapon::TRACK_Weapon_State_Init(void* self, unsigned long) {
    return ((RS2_Weapon*)self)->_Weapon_State_Init();
}
long RS2_Weapon::TRACK_Weapon_State_Loop(void* self, unsigned long) {
    return ((RS2_Weapon*)self)->_Weapon_State_Loop();
}
