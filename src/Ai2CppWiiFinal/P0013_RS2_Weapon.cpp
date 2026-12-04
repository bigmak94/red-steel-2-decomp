#include "ai2cpp/interfaces.h"

struct S_DamageContext;
struct SCR_tt_Function_;
extern void* lbl_1_bss_50;
void SCR_TrackCurChangeNow_C(SCR_tt_Function_* f);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
#include "ai2cpp/damage.h"
struct MDF;
struct ZDE;
struct MTH_tt_Curve;
long MTH_FloatNullEpsilon_C(float f);
float MTH_FloatBlend_C(float a, float b, float t);
float MTH_FloatRatioGet_C(float a, float b, float v);
float MTH_FloatCurve_C(MTH_tt_Curve* c, float f);
float SlowMotion_GetRealDT(SCR* scr, object o);
float TIME_GetDT_C();
float TIME_Get_C();
MDF* SCR_MdfMe_C();
long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
SCR* OBJ_MDFGet_C(OBJ* o, long a, long b);
long SCR_IsModel_C(SCR* scr, unsigned long key);
long RAY_GMat_Geti_C(long i);
object Global_DuplicateInGlobal(SCR* scr, object a, object b);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_HieSetFather_C(OBJ* a, OBJ* b);
OBJ* OBJ_HieGetFather_C(OBJ* o);
void OBJ_HieResetFather_C(OBJ* o);
long OBJ_IsApply_C(OBJ* o);
void OBJ_ControlApplySet_C(OBJ* o, long v);
long OBJ_IsRender_C(OBJ* o);
void MDF_ControlApplySet_C(MDF* m, long v);
void ZDE_SizeSet_C(ZDE* z, MTH_tt_Vector3* v);
float ZDE_SizeGet_C(ZDE* z);
void ZDE_SortRef_C(ZDE* z, long v);
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE* z, OBJ** list, long max, long a);

class RS2_Pawn_Player_libs {
public:
    MDF* PawnPlr_GetGun();
    long PawnPlr_IsGunActivated(long type);
    long PawnPlr_GetGunType();
};
class RS2_Hud_libs {
public:
    void Hud_SetAmmo(long a, long b, long c, long d);
    void Hud_GunStandBy();
};
class RS2_Pawn_libs {
public:
    void Pawn_SetImpactAreaColmap(object o);
};
class RS2_Enemy_libs {
public:
    long Enemy_IsLastImpactGunDodged();
};
class RS2_SfxManager_libs {
public:
    void SfxManager_Fx_Launch(object a, long b, object c, long d, object e, vector f, vector g, vector h, vector i, long j, float k, float l, long m);
};
struct WpnObjFromHandle : object { WpnObjFromHandle(long h) { m_handle = (void*)h; } };
inline object WpnObjMe() { return WpnObjFromHandle(SCR_ObjMe_C()); }

// Pending gun impact (RS2_Weapon m_initVars + 0x468, stride 0x58)
struct WpnImpact {
    long active;      // 0x00
    long source;      // 0x04
    OBJ* target;      // 0x08
    OBJ* area;        // 0x0C
    float f10;        // 0x10
    float f14;        // 0x14
    vector pos;       // 0x18
    vector v24;       // 0x24
    vector dir;       // 0x30
    long sfx;         // 0x3C
    float delay;      // 0x40
    long l44;         // 0x44
    long l48;         // 0x48
    long l4c;         // 0x4C
    float f50;        // 0x50
    long l54;         // 0x54
};
// Impact dust (RS2_Weapon m_initVars + 0x310, stride 0x2C, count at +0x30C)
struct WpnDust {
    long source;      // 0x00
    vector pos;       // 0x04
    float life;       // 0x10
    float delay;      // 0x14
    OBJ* obj;         // 0x18
    float time;       // 0x1C
    vector dir;       // 0x20
};
inline void WSizeSet(ZDE* z, const vector& v) { ZDE_SizeSet_C(z, (MTH_tt_Vector3*)&v); }
inline vector WPosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline const vector& WRef(const vector& v) { return v; }
struct WV3 { float x, y, z; WV3(float a, float b, float c) : x(a), y(b), z(c) {} };
#define WV(T, off) (*(T*)((char*)m_vars + (off)))
#define WI(T, off) (*(T*)((char*)m_initVars + (off)))
// RS2_Weapon m_initVars layout (partial)
struct WpnInitVars {
    char pad0[0x304];
    long dustTemplate;     // 0x304 object
    long dustEnabled;      // 0x308
    long dustCount;        // 0x30C
    WpnDust dust[7];       // 0x310
    char pad444[0x468 - 0x444];
    WpnImpact impacts[1];  // 0x468
};
#define WIMP(i) (((WpnInitVars*)m_initVars)->impacts[i])
#define WDUST(i) (((WpnInitVars*)m_initVars)->dust[i])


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
    virtual void Weapon_PlayImpactSFX(long a, vector b, vector c, long d, object e);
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
    void Weapon_ReloadInstantWithoutAnim();
    long Weapon_GetPawnPlayerWeaponType();
    long Weapon_GetNbBullet();
    long Weapon_GetCurrentBulletInMagazine();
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
// NONMATCHING: 99.6% stack slots match; register numbering: i (r27) vs o/d/s temps (r26), K (r21) vs 0.0f/list base (r20)
long RS2_Weapon::_Weapon_State_Loop() {
    SCR* mdf;
    unsigned long* K = (unsigned long*)&lbl_1_bss_50;
    long i;
    long j;
    long unload = 0;
    Weapon_UpdateAnimSpeed();
    if (!MTH_FloatNullEpsilon_C(WI(float, 0x2f8)) && MTH_FloatNullEpsilon_C(WI(float, 0x300))) {
        WV(float, 0xb0) = MTH_FloatBlend_C(WV(float, 0xb8), WV(float, 0x94), (WV(float, 0xa8) - WV(float, 0xbc)) / WV(float, 0xa8));
        WI(float, 0x2f8) = MTH_FloatRatioGet_C(WV(float, 0x94), WV(float, 0x9c), WV(float, 0xb0));
        WI(float, 0x2f8) = MTH_FloatCurve_C(WV(MTH_tt_Curve*, 0xac), WI(float, 0x2f8));
        if (WV(float, 0xbc) < 0.0f || MTH_FloatNullEpsilon_C(WV(float, 0xbc))) {
            WV(float, 0xbc) = 0.0f;
        } else {
            WV(float, 0xbc) -= SlowMotion_GetRealDT(m_scr, *(object*)&m_obj);
        }
    } else if (!MTH_FloatNullEpsilon_C(WI(float, 0x300))) {
        WI(float, 0x300) -= SlowMotion_GetRealDT(m_scr, *(object*)&m_obj);
        if (WI(float, 0x300) < 0.0f || MTH_FloatNullEpsilon_C(WI(float, 0x300))) {
            WI(float, 0x300) = 0.0f;
        }
    } else {
        unload = 1;
        WV(float, 0xb0) = WV(float, 0xb4);
    }
    if (Weapon_CanAutoReload() && WV(float, 0x90) > 0.0f) {
        WV(float, 0x90) -= TIME_GetDT_C();
        if (WV(float, 0x90) <= 0.0f) {
            Weapon_ReloadInstantWithoutAnim();
            if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGun() == SCR_MdfMe_C()
                && ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsGunActivated(Weapon_GetPawnPlayerWeaponType())) {
                ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_SetAmmo(Weapon_GetCurrentBulletInMagazine(), Weapon_GetNbBullet(), -1, 1);
                if ((float)WV(long, 0x74) / (float)WV(long, 0x70) > 0.2f
                    && Weapon_GetPawnPlayerWeaponType() == ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGunType()) {
                    ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_GunStandBy();
                }
            }
        }
    }
    i = 0;
    while (i < WV(long, 0xdc)) {
        WIMP(i).delay -= TIME_GetDT_C();
        if (WIMP(i).delay <= 0.0f) {
            if (WIMP(i).active != 0) {
                mdf = OBJ_MDFGet_C(WIMP(i).target, 0, 0);
                if (SCR_IsModel_C(mdf, K[3])) {
                    ((RS2_Pawn_libs*)SCR_go_GetNativeObject(mdf))->Pawn_SetImpactAreaColmap(*(object*)&WIMP(i).area);
                }
                ((RS2_Actor_libs*)SCR_go_GetNativeObject(mdf))->Actor_SetGameMatId(RAY_GMat_Geti_C(0));
                Actor_DamageContextOut_Reset();
                WI(long, 0x24) = WIMP(i).source;
                WI(long, 0x2c) = WV(long, 0xc8) ? 0xd : 2;
                WI(long, 0x3c) = WIMP(i).l44;
                WI(long, 0x30) = WV(long, 0x34);
                WI(float, 0x5c) = WIMP(i).f10;
                WI(vector, 0x64) = WIMP(i).pos;
                WI(vector, 0x70) = WIMP(i).v24;
                WI(float, 0x60) = TIME_Get_C();
                WI(long, 0x38) = -1;
                WI(long, 0x50) = WIMP(i).l4c;
                WI(float, 0x54) = WIMP(i).f50;
                WI(long, 0x4c) = WIMP(i).l48;
                WI(long, 0x48) = 0;
                if (WI(long, 0x2c) == 0xd) {
                    WI(long, 0x48) = 2;
                }
                if (WI(long, 0x308) != 0) {
                    WDUST(WI(long, 0x30c)).source = WIMP(i).source;
                    WDUST(WI(long, 0x30c)).time = TIME_Get_C();
                    WDUST(WI(long, 0x30c)).pos = WIMP(i).pos;
                    WDUST(WI(long, 0x30c)).life = 0.1f;
                    WDUST(WI(long, 0x30c)).delay = 0.0f;
                    WDUST(WI(long, 0x30c)).dir = WIMP(i).dir;
                    if (WDUST(WI(long, 0x30c)).obj == 0) {
                        OBJ* dup = (OBJ*)Global_DuplicateInGlobal(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x304)).m_handle;
                        WDUST(WI(long, 0x30c)).obj = dup;
                    }
                    OBJ_PosSet_C(WDUST(WI(long, 0x30c)).obj, &WIMP(i).pos);
                    OBJ_HieSetFather_C(WDUST(WI(long, 0x30c)).obj, WIMP(i).target);
                    WSizeSet((ZDE*)OBJ_MDFGet_C(WDUST(WI(long, 0x30c)).obj, 0x13, 0), vector(0.0f, 0.0f, 0.0f));
                    WI(float, 0x5c) = 0.0f;
                    WI(long, 0x3c) = 2;
                    WI(float, 0x60) -= TIME_GetDT_C();
                    WI(long, 0x30c)++;
                }
                ((RS2_Actor_libs*)SCR_go_GetNativeObject(mdf))->Cast_Damage_LIB()->Actor_TakeDamage(S_DamageContext(*(S_DamageContext*)((char*)m_initVars + 0x24)));
                if (SCR_IsModel_C(mdf, K[1]) && ((RS2_Enemy_libs*)SCR_go_GetNativeObject(mdf))->Enemy_IsLastImpactGunDodged()) {
                    WV(long, 0xd0) = 0;
                } else {
                    WV(long, 0xd0) = 1;
                }
            } else {
                WV(long, 0xd0) = 0;
                long found = 0;
                OBJ* o = WIMP(i).area;
                while (o != 0 && found == 0) {
                    OBJ* father = OBJ_HieGetFather_C(o);
                    OBJ* cur = o;
                    o = father;
                    if (OBJ_MDFGet_C(cur, 0, 0) != 0) {
                        found = 1;
                    }
                }
                if (found) {
                    Weapon_PlayImpactSFX(WIMP(i).sfx, WIMP(i).pos, WIMP(i).dir, 0, *(object*)&WIMP(i).area);
                } else {
                    Weapon_PlayImpactSFX(WIMP(i).sfx, WIMP(i).pos, WIMP(i).dir, 1, object());
                }
                if (WI(long, 0x308) != 0) {
                    WDUST(WI(long, 0x30c)).source = WIMP(i).source;
                    WDUST(WI(long, 0x30c)).time = TIME_Get_C();
                    WDUST(WI(long, 0x30c)).pos = WIMP(i).pos;
                    WDUST(WI(long, 0x30c)).life = 0.1f;
                    WDUST(WI(long, 0x30c)).delay = 0.0f;
                    WDUST(WI(long, 0x30c)).dir = WIMP(i).dir;
                    if (WDUST(WI(long, 0x30c)).obj == 0) {
                        OBJ* dup = (OBJ*)Global_DuplicateInGlobal(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x304)).m_handle;
                        WDUST(WI(long, 0x30c)).obj = dup;
                    }
                    OBJ_PosSet_C(WDUST(WI(long, 0x30c)).obj, &WIMP(i).pos);
                    WSizeSet((ZDE*)OBJ_MDFGet_C(WDUST(WI(long, 0x30c)).obj, 0x13, 0), vector(0.0f, 0.0f, 0.0f));
                    WI(long, 0x30c)++;
                }
            }
            if (i != WV(long, 0xdc) - 1) {
                WpnImpact& d = WIMP(i);
                WpnImpact& s = WIMP(WV(long, 0xdc) - 1);
                d.active = s.active; d.source = s.source; d.target = s.target; d.area = s.area;
                d.f10 = s.f10; d.f14 = s.f14;
                d.pos = s.pos; d.v24 = s.v24; d.dir = s.dir;
                d.sfx = s.sfx; d.delay = s.delay; d.l44 = s.l44; d.l48 = s.l48; d.l4c = s.l4c; d.f50 = s.f50; d.l54 = s.l54;
            }
            WV(long, 0xdc)--;
        } else {
            i++;
        }
    }
    j = 0;
    while (j < WI(long, 0x30c)) {
        WDUST(j).delay -= TIME_GetDT_C();
        if (WDUST(j).delay > 0.0f) {
            j++;
            continue;
        }
        if (!OBJ_IsApply_C(WDUST(j).obj)) {
            OBJ_ControlApplySet_C(WDUST(j).obj, 1);
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
                ->SfxManager_Fx_Launch(WpnObjMe(), 0x40015, object(), -1, object(), WDUST(j).pos, WDUST(j).dir,
                    vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 1, 1.0f, 2.5f, 0);
        }
        WDUST(j).life -= TIME_GetDT_C();
        float grow = 3.0f * TIME_GetDT_C() / 0.1f;
        ZDE* zde = (ZDE*)OBJ_MDFGet_C(WDUST(j).obj, 0x13, 0);
        float sz = ZDE_SizeGet_C(zde);
        sz += grow;
        ZDE_SizeSet_C(zde, (MTH_tt_Vector3*)&WV3(sz, sz, sz));
        ZDE_SortRef_C(zde, 1);
        object list[10];
        long n = ZDE_ZdeMdfGetAllOverlaps_C(zde, (OBJ**)list, 10, 1);
        if (n > 0) {
            for (long k = 0; k < n; k++) {
                SCR* mdf = OBJ_MDFGet_C((OBJ*)list[k].m_handle, 0, 0);
                if (mdf != 0 && SCR_IsModel_C(mdf, K[2])) {
                    Actor_DamageContextOut_Reset();
                    WI(OBJ*, 0x24) = WDUST(j).obj;
                    WI(long, 0x2c) = 4;
                    WI(long, 0x3c) = 5;
                    WI(long, 0x30) = WV(long, 0x34);
                    WI(float, 0x5c) = 220.0f;
                    WI(vector, 0x64) = WDUST(j).pos;
                    WI(float, 0x60) = WDUST(j).time;
                    WI(long, 0x38) = 4;
                    const vector* pa;
                    const vector* pb;
                    WI(vector, 0x70) = WRef(vector(pb->x - pa->x, pb->y - pa->y, (pb = &WPosOf((OBJ*)list[k].m_handle))->z - (pa = &WPosOf(WDUST(j).obj))->z));
                    ((RS2_Actor_libs*)SCR_go_GetNativeObject(mdf))->Cast_Damage_LIB()->Actor_TakeDamage(S_DamageContext(*(S_DamageContext*)((char*)m_initVars + 0x24)));
                }
            }
        }
        if (WDUST(j).life <= 0.0f) {
            OBJ_ControlApplySet_C(WDUST(j).obj, 0);
            OBJ_HieResetFather_C(WDUST(j).obj);
            if (j != WI(long, 0x30c) - 1) {
                WDUST(j).source = WDUST(WI(long, 0x30c) - 1).source;
                WDUST(j).time = WDUST(WI(long, 0x30c) - 1).time;
                WDUST(j).pos = WDUST(WI(long, 0x30c) - 1).pos;
                WDUST(j).life = WDUST(WI(long, 0x30c) - 1).life;
                WDUST(j).obj = WDUST(WI(long, 0x30c) - 1).obj;
            }
            WI(long, 0x30c)--;
        } else {
            j++;
        }
    }
    if (unload && WI(long, 0x30c) == 0 && WV(long, 0xdc) == 0 && WV(float, 0x90) <= 0.0f && !OBJ_IsRender_C(m_obj)) {
        MDF_ControlApplySet_C((MDF*)m_scr, 0);
    }
    return 2;
}
long RS2_Weapon::TRACK_Weapon_State_Init(void* self, unsigned long) {
    return ((RS2_Weapon*)self)->_Weapon_State_Init();
}
long RS2_Weapon::TRACK_Weapon_State_Loop(void* self, unsigned long) {
    return ((RS2_Weapon*)self)->_Weapon_State_Loop();
}
