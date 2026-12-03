#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct ACT;
struct SNK;
struct S_DamageContext;
struct ViD_tt_Stock_;

void* OBJ_MDFGet_C(OBJ* o, long id, long idx);
struct MDF;

float TIME_Get_C();
void MDF_ControlApplySet_C(MDF* m, long v);
void CAM_ViewPosGet_C(long idx, MTH_tt_Vector3* p);
void CAM_View2Dto3D_C(long idx, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
class RS2_Targetting_Manager_libs {
public:
    vector TgtMgr_GetShootAssistedPointer();
};
class RS2_PlayerController_libs {
public:
    long PC_GetPlayerIndex();
    void* PC_GetTargettingManager();
    long PC_Debug_DisplayArms();
    long PC_IsWiiPlay();
};
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_IsGunActivated(long i);
    void* PawnPlr_GetMagnumModifier();
    void* PawnPlr_GetShotgunModifier();
    void* PawnPlr_GetAssaultRifleModifier();
    void* PawnPlr_GetWinchesterModifier();
    long PawnPlr_GetMagnumInfiniteAmmoArea();
    void PawnPlr_GiveAmmo(long a, long b);
    long PawnPlr_GetGunType();
};
class RS2_Hud_libs {
public:
    void Hud_SetWeaponPanelIcon(long a, long b, long c, long d);
    void Hud_SetWeaponPanelText(long a, long b, long c);
};

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void RAY_NormalGet_C(MTH_tt_Vector3* v);
void RAY_PosGet_C(MTH_tt_Vector3* v);
void MTH_VecRotate_C(MTH_tt_Vector3* v, float angle, MTH_tt_Vector3* axis, MTH_tt_Vector3* out);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
class RS2_EnemyManager_libs {
public:
    long EnemyManager_GetEnemyActiveCount();
    object EnemyManager_GetEnemyActive(long i);
};
class RS2_Pawn_libs {
public:
    object Pawn_GetImpactAreaObject(long i);
};
extern unsigned long lbl_1_bss_44;
extern char lbl_1_bss_38[];
void SCR_AddFilter_C(long a, long b, long c, long d, long e);
MDF* RAY_CastWorld_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c);
OBJ* MDF_OwnerGet_C(MDF* m);
OBJ* OBJ_HieGetFather_C(OBJ* o);
long SCR_IsModel_C(SCR* s, unsigned long id);
OBJ* SCR_ObjMe_C();
void SND_Play_C(SNK* s, long id, OBJ* o, long v);
void SND_Stop_C(SNK* s, long id, OBJ* o, long v);
void ACT_CurSet_C(ACT* a, long id, long v);
long ACT_CurFinished_C(ACT* a);
void ACT_CurPlaySpeedSet_C(ACT* a, float f);
long MTH_IntMin_C(long a, long b);
float MTH_FloatBlend_C(float a, float b, float t);

// Layout: this+0x54 = weapon data (pointer), this+0x58 = weapon shoot/feedback data (pointer)
class RS2_Weapon_libs : public SCR2CPP_BaseModel {
public:
    char pad8[0x54 - 0x8];
    void* m_p54;   // 0x54
    void* m_p58;   // 0x58

    virtual ~RS2_Weapon_libs();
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
    virtual long Actor_GetValidKey(object o);
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual void Actor_CheckpointPersistancy();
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

    // ---- non-virtual functions in this packet ----
    float Weapon_GetRateOfFire();
    long Weapon_GetCurrentBulletInMagazine();
    void Weapon_SetCurrentBulletInMagazine(long v);
    void Weapon_SetNbBullet(long v);
    void Weapon_AddAmmunition(long v);
    long Weapon_GetNbBullet();
    long Weapon_GetNbMaxBullet();
    long Weapon_GetBulletPerMagazine();
    long Weapon_IsAuto();
    float Weapon_GetAccuracyCircleRadius();
    float Weapon_GetRecoilCircleRadius();
    float Weapon_GetDispersionCircleRadius();
    float Weapon_GetDispersionRatioUpgrade();
    float Weapon_GetLastShootTime();
    long Weapon_HasLastShotHitted();
    long Weapon_GetReloadAnimID();
    long Weapon_GetReloadOneBulletAnimID();
    long Weapon_GetStopReloadOneBulletAnimID();
    float Weapon_GetForceFeedBackRatio();
    long Weapon_GetCurveWirstLeft();
    long Weapon_GetCurveWirstRight();
    long Weapon_GetWirstHorizontalMovingAxes();
    long Weapon_GetCurveWirstUp();
    long Weapon_GetCurveWirstDown();
    long Weapon_GetWirstVerticalMovingAxes();
    long Weapon_GetCurveForearmLeft();
    long Weapon_GetCurveForearmRight();
    void Weapon_SetDamagePower(long v);
    void Weapon_SetForceDamageContext(long a, long b, float c, float d);
    long WeaponForceShoot(object o, vector v, long a, float f, long b, long c);
    void Weapon_ShootDeepImpact(object o, vector a, vector b, float f);
    void Weapon_AddImpact(vector a, long b, object c, object d, object e, float f);
    vector Weapon_ShootRecoilAssistance(vector a, vector b);
    void Weapon_ShootRecoilImpact(object o, vector a, vector b, float f);
    void Weapon_SfxTrailShoot(vector a, vector b, vector c);
    vector Weapon_ComputeShootDispersion(vector v);
};

// no-op "Init"/ctor/dtor of RS2_Weapon_libs live in other packets

vector operator*(const vector& v, float f);

void RS2_Weapon_libs::Weapon_Play_Sound(long id) {
    SCR2CPP_Context ctx(m_scr);
    SNK* s = (SNK*)OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (s) SND_Play_C(s, id, SCR_ObjMe_C(), 0);
}

void RS2_Weapon_libs::Weapon_Play_AnimForced(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(void*, m_p54, 0xd4)) ACT_CurSet_C((ACT*)FLD(void*, m_p54, 0xd4), id, 1);
}

// NONMATCHING: 93.5% local vector/object stack slots and register assignment differ
void RS2_Weapon_libs::Weapon_ShootDeepImpact(object o, vector a, vector b, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (f > FLD(float, m_p58, 0x2bc)) return;
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    SCR_AddFilter_C(0x90001, 0x17, 0, 0, 0);
    vector t1 = b * (FLD(float, m_p58, 0x2bc) - f);
    vector t2 = b * 0.1f;
    vector t3 = a + t2;
    MDF* mdf = RAY_CastWorld_C(&t3, &t1, 0);
    if (mdf) {
        OBJ* owner = MDF_OwnerGet_C(mdf);
        OBJ* cur = owner;
        OBJ* father = OBJ_HieGetFather_C(owner);
        void* m25 = OBJ_MDFGet_C(owner, 0, 0);
        long ok24 = 0;
        if (m25) ok24 = SCR_IsModel_C((SCR*)m25, lbl_1_bss_44);
        while (father && !(m25 && ok24)) {
            cur = father;
            father = OBJ_HieGetFather_C(father);
            m25 = OBJ_MDFGet_C(cur, 0, 0);
            if (m25) ok24 = SCR_IsModel_C((SCR*)m25, lbl_1_bss_44);
        }
        object ownerObj;
        ownerObj.m_handle = owner;
        if (m25 && ok24) {
            object curObj;
            curObj.m_handle = cur;
            Weapon_AddImpact(a, 1, o, ownerObj, curObj, 1.0f);
        } else {
            Weapon_AddImpact(a, 0, o, ownerObj, object(), 1.0f);
        }
    }
}

vector operator*(const vector& v, float f) {
    return vector(v.x * f, v.y * f, v.z * f);
}

inline vector PosOfObj(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector NormVec(vector& a) { vector r; MTH_VecNormalize_C(&a, &r); return r; }

// NONMATCHING: 97.6% loop temporaries and float register assignment differ
vector RS2_Weapon_libs::Weapon_ShootRecoilAssistance(vector a, vector b) {
    SCR2CPP_Context ctx(m_scr);
    float f31;
    long count = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
    float f30 = FLD(float, m_p58, 0x2bc);
    vector ret = b;
    long best = -1;
    vector t5c;
    MTH_VecNormalize_C(&b, &t5c);
    b = t5c;
    f31 = 0.65f;
    for (long i = 0; i < count; i++) {
        RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
        object e = mgr->EnemyManager_GetEnemyActive(i);
        OBJ* eo = (OBJ*)e.m_handle;
        vector p44 = PosOfObj(eo);
        vector t50 = p44 - a;
        vector t68;
        t68 = t50;
        vector t38;
        MTH_VecNormalize_C(&t68, &t38);
        t68 = t38;
        if (MTH_VecDotProduct_C(&b, &t68) > f31) {
            vector t2c;
            OBJ_PosGet_C(eo, &t2c);
            float d = MTH_VecDistance_C(&t2c, &a);
            if (f30 > d) {
                f30 = d;
                best = i;
            }
        }
    }
    if (best != -1) {
        RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c));
        object o8 = mgr->EnemyManager_GetEnemyActive(best);
        RS2_Pawn_libs* pm = (RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o8.m_handle, 0, 0));
        object p = pm->Pawn_GetImpactAreaObject(1);
        vector t14;
        OBJ_PosGet_C((OBJ*)p.m_handle, &t14);
        vector t20 = t14 - a;
        ret = t20;
    }
    return ret;
}

// NONMATCHING: 96.4% stack-slot order of temporaries differs
void RS2_Weapon_libs::Weapon_ShootRecoilImpact(object o, vector a, vector b, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (f > FLD(float, m_p58, 0x2bc)) return;
    if (FLD(long, m_p58, 0xf08) >= 1) {
        FLD(long, m_p58, 0xf08) = 0;
        return;
    }
    long cnt = FLD(long, m_p54, 0xdc);
    if (cnt) FLD(long, (char*)m_p58 + cnt * 0x58, 0x464) = 1;
    vector r104;
    RAY_NormalGet_C(&r104);
    vector ec;
    MTH_VecRotate_C(&b, 3.14159265f, &r104, &ec);
    vector f8 = -ec;
    vector e0 = Weapon_ShootRecoilAssistance(a, f8);
    f8 = e0;
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    SCR_AddFilter_C(0x90001, 0x17, 0, 0, 0);
    vector a4 = f8 * (FLD(float, m_p58, 0x2bc) - f);
    vector b0 = f8 * 0.1f;
    vector bc = a + b0;
    MDF* mdf = RAY_CastWorld_C(&bc, &a4, 0);
    if (mdf) {
        OBJ* owner = MDF_OwnerGet_C(mdf);
        OBJ* cur = owner;
        OBJ* father = OBJ_HieGetFather_C(owner);
        void* m24 = OBJ_MDFGet_C(owner, 0, 0);
        long ok23 = 0;
        if (m24) ok23 = SCR_IsModel_C((SCR*)m24, lbl_1_bss_44);
        while (father && !(m24 && ok23)) {
            cur = father;
            father = OBJ_HieGetFather_C(father);
            m24 = OBJ_MDFGet_C(cur, 0, 0);
            if (m24) ok23 = SCR_IsModel_C((SCR*)m24, lbl_1_bss_44);
        }
        object ownerObj;
        ownerObj.m_handle = owner;
        if (m24 && ok23) {
            object curObj;
            curObj.m_handle = cur;
            Weapon_AddImpact(a, 1, o, ownerObj, curObj, 1.0f);
        } else {
            FLD(long, m_p58, 0xf08) = FLD(long, m_p58, 0xf08) + 1;
            Weapon_AddImpact(a, 0, o, ownerObj, object(), 1.0f);
        }
        vector t5c;
        RAY_PosGet_C(&t5c);
        Weapon_SfxTrailShoot(a, f8, t5c);
    } else {
        vector t20 = f8 * 0.00001f;
        vector t2c = a + t20;
        Weapon_SfxTrailShoot(a, f8, t2c);
    }
}

void RS2_Weapon_libs::Weapon_Play_Shoot() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Weapon_libs::Weapon_End_Shoot() {
    SCR2CPP_Context ctx(m_scr);
}

#define PAWN() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e6c)))
#define MODNB(m) (((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)(m)))->Weapon_GetNbBullet())
// NONMATCHING: 93.8% original keeps the i20 zero flag in a register (cmpwi kept); stack/register layout differs
long RS2_Weapon_libs::WeaponShoot(object o, vector a, vector b, long n) {
    SCR2CPP_Context ctx(m_scr);
    Weapon_Play_Sound(3);
    Weapon_Play_Shoot();
    MDF_ControlApplySet_C((MDF*)m_scr, 1);
    FLD(long, m_p54, 0xc8) = n;
    void* univ = SCR_go_GetUniverseInit();
    void* pc = FLD(void*, univ, 0x13e70);
    long i20 = 0;
    if (pc) {
        FLD(long, m_p54, 0xd0) = 0;
        FLD(float, m_p54, 0xcc) = TIME_Get_C();
        RS2_PlayerController_libs* pcl = (RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc);
        long idx = pcl->PC_GetPlayerIndex();
        vector bc;
        CAM_ViewPosGet_C(idx, &bc);
        i20 = FLD(long, m_p54, 0xd0) != 0;
        RS2_Targetting_Manager_libs* tm = (RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc))->PC_GetTargettingManager());
        b = tm->TgtMgr_GetShootAssistedPointer();
        long i21 = 0;
        for (i21 = 0; i21 < FLD(long, m_p54, 0x40); i21++) {
            vector d = Weapon_ComputeShootDispersion(b);
            d.z = 1.0f;
            vector d2 = d;
            vector t98;
            CAM_View2Dto3D_C(idx, &d2, &t98);
            vector t68 = t98 - bc;
            vector t8c;
            MTH_VecNormalize_C(&t68, &t8c);
            if (i20 == 0) {
                if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc))->PC_Debug_DisplayArms()) {
                    if (!((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc))->PC_IsWiiPlay()) {
                        FLD(vector, m_p58, 0x2c8) = t8c;
                        FLD(long, m_p58, 0x2c4) = 1;
                    }
                }
            }
            SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
            SCR_AddFilter_C(0x90001, 0x17, 0, 0, 0);
            vector t5c = t8c * FLD(float, m_p58, 0x2bc);
            MDF* mdf = RAY_CastWorld_C(&bc, &t5c, 0);
            if (mdf) {
                OBJ* owner = MDF_OwnerGet_C(mdf);
                OBJ* cur = owner;
                OBJ* father = OBJ_HieGetFather_C(owner);
                void* m19 = OBJ_MDFGet_C(owner, 0, 0);
                long m18 = 0;
                if (m19) m18 = SCR_IsModel_C((SCR*)m19, lbl_1_bss_44);
                while (father && !(m19 && m18)) {
                    cur = father;
                    father = OBJ_HieGetFather_C(father);
                    m19 = OBJ_MDFGet_C(cur, 0, 0);
                    if (m19) m18 = SCR_IsModel_C((SCR*)m19, lbl_1_bss_44);
                }
                if (i20 == 0) {
                    vector t50;
                    RAY_PosGet_C(&t50);
                    FLD(vector, m_p58, 0x2d4) = t50;
                }
                object ownerObj;
                ownerObj.m_handle = owner;
                if (m19 && m18) {
                    object curObj;
                    curObj.m_handle = cur;
                    Weapon_AddImpact(bc, 1, o, ownerObj, curObj, 1.0f);
                } else {
                    Weapon_AddImpact(bc, 0, o, ownerObj, object(), 1.0f);
                }
            } else {
                if (i20 == 0) {
                    vector t20 = t8c * 0.0001f;
                    vector t2c = bc + t20;
                    FLD(vector, m_p58, 0x2d4) = t2c;
                }
            }
        }
    }
    if (FLD(long, m_p58, 0xf10) == 0) {
        FLD(long, m_p54, 0x74) = FLD(long, m_p54, 0x74) - 1;
    }
    if (FLD(long, m_p54, 0x74) == 0) {
        long g = 1;
        if (PAWN()->PawnPlr_IsGunActivated(0)) {
            g = MODNB(PAWN()->PawnPlr_GetMagnumModifier()) < 2;
        }
        if (g) {
            if (PAWN()->PawnPlr_IsGunActivated(1)) g = MODNB(PAWN()->PawnPlr_GetShotgunModifier()) == 0;
        }
        if (g) {
            if (PAWN()->PawnPlr_IsGunActivated(2)) g = MODNB(PAWN()->PawnPlr_GetAssaultRifleModifier()) == 0;
        }
        if (g) {
            if (PAWN()->PawnPlr_IsGunActivated(3)) g = MODNB(PAWN()->PawnPlr_GetWinchesterModifier()) == 0;
        }
        if (g) {
            if (PAWN()->PawnPlr_GetMagnumInfiniteAmmoArea()) {
                PAWN()->PawnPlr_GiveAmmo(0, 0x10);
                g = PAWN()->PawnPlr_GetGunType() == 0;
                ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_SetWeaponPanelIcon(0, 1, g, 1);
                ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->Hud_SetWeaponPanelText(0, 1, 0x10);
            }
        }
    }
    return 0;
}

void RS2_Weapon_libs::Weapon_SetForceDamageContext(long a, long b, float c, float d) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_p58, 0x418) = a;
    FLD(long, m_p58, 0x41c) = b;
    FLD(float, m_p58, 0x420) = c;
    FLD(float, m_p58, 0x428) = d;
    FLD(long, m_p58, 0x464) = 1;
}

// NONMATCHING: 80.9% constant-zero flag folded, lbl_1_bss_38 base not CSE'd, stack layout differs
long RS2_Weapon_libs::WeaponForceShoot(object o, vector a, long n, float f, long p, long q) {
    SCR2CPP_Context ctx(m_scr);
    MDF_ControlApplySet_C((MDF*)m_scr, 1);
    if (n) Weapon_Play_Sound(7);
    else Weapon_Play_Sound(3);
    if (FLD(long, m_p58, 0x2e8) != -1) Weapon_Play_AnimForced(FLD(long, m_p58, 0x2e8));
    FLD(long, m_p54, 0xc8) = n;
    void* univ = SCR_go_GetUniverseInit();
    void* pc = FLD(void*, univ, 0x13e70);
    if (pc) {
        FLD(long, m_p54, 0xd0) = 0;
        FLD(float, m_p54, 0xcc) = TIME_Get_C();
        RS2_PlayerController_libs* pcl = (RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc);
        long idx = pcl->PC_GetPlayerIndex();
        vector d4;
        CAM_ViewPosGet_C(idx, &d4);
        long i23 = 0;
        float f31 = 1.0f;
        long r22 = 0;
        for (i23 = 0; i23 < FLD(long, m_p54, 0x40); i23++) {
            vector v;
            if (p) {
                vector c8 = Weapon_ComputeShootDispersion(a);
                c8.z = 1.0f;
                vector b0 = c8;
                vector a4;
                CAM_View2Dto3D_C(idx, &b0, &a4);
                vector t74 = a4 - d4;
                vector t80;
                MTH_VecNormalize_C(&t74, &t80);
                v = t80;
            } else {
                v = a;
            }
            if (r22 == 0) {
                if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc))->PC_Debug_DisplayArms()) {
                    if (!((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc))->PC_IsWiiPlay()) {
                        if (FLD(long, m_p54, 0xc8) != 0) {
                            Weapon_SfxFeedbackFFShoot(v);
                        } else {
                            FLD(vector, m_p58, 0x2c8) = v;
                            FLD(long, m_p58, 0x2c4) = 1;
                            if (FLD(long, m_p58, 0x464) != 0) {
                                if (FLD(long, m_p58, 0x418) != -1) FLD(long, m_p58, 0x2e4) = 1;
                            }
                        }
                    }
                }
            }
            SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
            SCR_AddFilter_C(0x90001, 0x17, 0, 0, 0);
            vector t5c = v * FLD(float, m_p58, 0x2bc);
            MDF* mdf = RAY_CastWorld_C(&d4, &t5c, 0);
            if (mdf) {
                OBJ* owner = MDF_OwnerGet_C(mdf);
                OBJ* cur = owner;
                OBJ* father = OBJ_HieGetFather_C(owner);
                void* m21 = OBJ_MDFGet_C(owner, 0, 0);
                long r20 = 0;
                if (m21) r20 = SCR_IsModel_C((SCR*)m21, FLD(unsigned long, lbl_1_bss_38, 0xc));
                while (father && !(m21 && r20)) {
                    cur = father;
                    father = OBJ_HieGetFather_C(father);
                    m21 = OBJ_MDFGet_C(cur, 0, 0);
                    r20 = 0;
                    if (SCR_IsModel_C((SCR*)m21, FLD(unsigned long, lbl_1_bss_38, 0x8))) r20 = 1;
                    else if (SCR_IsModel_C((SCR*)m21, FLD(unsigned long, lbl_1_bss_38, 0x10))) r20 = 1;
                }
                object ownerObj;
                ownerObj.m_handle = owner;
                if (m21 && r20) {
                    object curObj;
                    curObj.m_handle = cur;
                    Weapon_AddImpact(d4, 1, o, ownerObj, curObj, f);
                } else if (r22 == 0) {
                    Weapon_AddImpact(d4, 0, o, object(), object(), 1.0f);
                }
                if (r22 == 0) {
                    vector t38;
                    RAY_PosGet_C(&t38);
                    FLD(vector, m_p58, 0x2d4) = t38;
                }
            } else {
                if (r22 == 0) {
                    vector t20 = v * 0.0001f;
                    vector t2c = d4 + t20;
                    FLD(vector, m_p58, 0x2d4) = t2c;
                }
            }
        }
        FLD(long, m_p58, 0x464) = 0;
    }
    if (FLD(long, m_p58, 0xf10) == 0) {
        if (q == 0) FLD(long, m_p54, 0x74) = FLD(long, m_p54, 0x74) - 1;
    }
    return 0;
}

void RS2_Weapon_libs::Weapon_SetDamagePower(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_p54, 0x38) = v;
}

void RS2_Weapon_libs::Weapon_PlayImpactSFX(long id, vector a, vector b, long c, object o) {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Weapon_libs::Weapon_AddMuzzle() {
    SCR2CPP_Context ctx(m_scr);
}

float RS2_Weapon_libs::Weapon_GetRateOfFire() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, m_p58, 0x2b4);
}

// NONMATCHING: 89.5% compiler emits srwi for the ==0 test, original uses cntlzw+rlwnm
long RS2_Weapon_libs::Weapon_IsReloadNeeded() {
    SCR2CPP_Context ctx(m_scr);
    long r = FLD(long, m_p54, 0x74) == 0;
    return r;
}

long RS2_Weapon_libs::Weapon_GetCurrentBulletInMagazine() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x74);
}

void RS2_Weapon_libs::Weapon_SetCurrentBulletInMagazine(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_p54, 0x74) = v;
}

void RS2_Weapon_libs::Weapon_SetNbBullet(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_p54, 0x78) = v;
}

void RS2_Weapon_libs::Weapon_AddAmmunition(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_p54, 0x78) = MTH_IntMin_C(FLD(long, m_p54, 0x7c), FLD(long, m_p54, 0x78) + v);
}

long RS2_Weapon_libs::Weapon_GetNbBullet() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x78);
}

long RS2_Weapon_libs::Weapon_GetNbMaxBullet() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x7c);
}

long RS2_Weapon_libs::Weapon_GetBulletPerMagazine() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x70);
}

long RS2_Weapon_libs::Weapon_IsAuto() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x3c);
}

float RS2_Weapon_libs::Weapon_GetAccuracyCircleRadius() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, m_p54, 0x94);
}

float RS2_Weapon_libs::Weapon_GetRecoilCircleRadius() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, m_p54, 0x9c) * FLD(float, m_p58, 0x2f0);
}

float RS2_Weapon_libs::Weapon_GetDispersionCircleRadius() {
    SCR2CPP_Context ctx(m_scr);
    return MTH_FloatBlend_C(FLD(float, m_p54, 0x94), FLD(float, m_p54, 0x9c) * FLD(float, m_p58, 0x2f0), FLD(float, m_p58, 0x2f8));
}

float RS2_Weapon_libs::Weapon_GetDispersionRatioUpgrade() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, m_p58, 0x2f0);
}

float RS2_Weapon_libs::Weapon_GetLastShootTime() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, m_p54, 0xcc);
}

long RS2_Weapon_libs::Weapon_HasLastShotHitted() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0xd0);
}

void RS2_Weapon_libs::Weapon_Play_Anim(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(void*, m_p54, 0xd4)) ACT_CurSet_C((ACT*)FLD(void*, m_p54, 0xd4), id, 0);
}

long RS2_Weapon_libs::Weapon_IsAnimFinished() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(void*, m_p54, 0xd4)) return ACT_CurFinished_C((ACT*)FLD(void*, m_p54, 0xd4));
    return 1;
}

void RS2_Weapon_libs::Weapon_Stop_Sound(long id) {
    SCR2CPP_Context ctx(m_scr);
    SNK* s = (SNK*)OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (s) SND_Stop_C(s, id, SCR_ObjMe_C(), 0);
}

long RS2_Weapon_libs::Weapon_GetReloadAnimID() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x80);
}

long RS2_Weapon_libs::Weapon_GetShootAnimID() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x50);
}

void RS2_Weapon_libs::Weapon_Idle() {
    SCR2CPP_Context ctx(m_scr);
    Weapon_Play_Anim(0);
}

long RS2_Weapon_libs::Weapon_Reload(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_p54, 0x8c) = 1;
    if (FLD(void*, m_p54, 0xd4)) {
        ACT_CurSet_C((ACT*)FLD(void*, m_p54, 0xd4), 1, 0);
        ACT_CurPlaySpeedSet_C((ACT*)FLD(void*, m_p54, 0xd4), 1.0f / FLD(float, m_p54, 0x88));
    }
    return 1;
}

long RS2_Weapon_libs::Weapon_ReloadOneBullet() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

void RS2_Weapon_libs::Weapon_StopReloadOneBullet() {
    SCR2CPP_Context ctx(m_scr);
}

long RS2_Weapon_libs::Weapon_GetReloadOneBulletAnimID() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x80) + 1;
}

long RS2_Weapon_libs::Weapon_GetStopReloadOneBulletAnimID() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x80) + 2;
}

float RS2_Weapon_libs::Weapon_GetForceFeedBackRatio() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, m_p58, 0x2f0) * (FLD(float, m_p54, 0xc0) * FLD(float, m_p58, 0x2f8));
}

long RS2_Weapon_libs::Weapon_GetCurveWirstLeft() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0xf0);
}

long RS2_Weapon_libs::Weapon_GetCurveWirstRight() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0xf4);
}

long RS2_Weapon_libs::Weapon_GetWirstHorizontalMovingAxes() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0xf8);
}

long RS2_Weapon_libs::Weapon_GetCurveWirstUp() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0xfc);
}

long RS2_Weapon_libs::Weapon_GetCurveWirstDown() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x100);
}

long RS2_Weapon_libs::Weapon_GetWirstVerticalMovingAxes() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x104);
}

long RS2_Weapon_libs::Weapon_GetCurveForearmLeft() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x108);
}

long RS2_Weapon_libs::Weapon_GetCurveForearmRight() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, m_p54, 0x10c);
}
