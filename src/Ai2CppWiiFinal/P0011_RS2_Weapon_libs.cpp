#include "ai2cpp/scr2cpp.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct ViD_tt_Stock_;
struct S_DamageContext;
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct MDF;
struct OBJ;
class RS2_Pawn_Player_libs;

extern char lbl_1_rodata_518[];
extern char lbl_1_rodata_530[];
object Global_DuplicateInMyWorld(SCR* scr, object a, object b, object c);
extern void* lbl_1_bss_38;
extern void* lbl_1_bss_3C;

long MTH_IntMax_C(long a, long b);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_ObjMe_C();
long SCR_CBDel_C(SCR* scr, long id);
long SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
long OBJ_IsRender_C(OBJ* o);
long OBJ_IsDuplicated_C(OBJ* o);
long OBJ_WorldKeyGet_C(OBJ* o);
void OBJ_WorldAssign_C(OBJ* o, long key);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
object Global_DuplicateInMyWorld(SCR* scr, object a, object b, object c);

class RS2_Weapon_libs : public SCR2CPP_BaseModel {
public:
    RS2_Weapon_libs(SCR* scr);
    virtual ~RS2_Weapon_libs();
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
    virtual void Weapon_SfxFeedbackFFShoot(vector);
    virtual void Weapon_Play_Sound(long);
    virtual void Weapon_Play_AnimForced(long);
    virtual void Weapon_Play_Shoot();
    virtual void Weapon_End_Shoot();
    virtual void WeaponShoot(object, vector, vector, long);
    virtual void Weapon_PlayImpactSFX(long, vector, vector, object);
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

    long Weapon_GetForearmHorizontalMovingAxes();
    long Weapon_GetCurveForearmUp();
    long Weapon_GetCurveForearmDown();
    long Weapon_GetForearmVerticalMovingAxes();
    long Weapon_GetCurveUpperarmLeft();
    long Weapon_GetCurveUpperarmRight();
    long Weapon_GetUpperarmHorizontalMovingAxes();
    long Weapon_GetCurveUpperarmUp();
    long Weapon_GetCurveUpperarmDown();
    long Weapon_GetUpperarmVerticalMovingAxes();
    long Weapon_GetCurveRollLeft();
    long Weapon_GetCurveRollRight();
    float Weapon_GetLeftMargin();
    float Weapon_GetRightMargin();
    float Weapon_GetUpMargin();
    float Weapon_GetDownMargin();
    void Weapon_SetInfiniteAmmo(long);
    void Weapon_SetInfiniteAmmoInMagasine(long);
    long Weapon_GetInfiniteAmmo();
    long Weapon_GetInfiniteAmmoInMagasine();
    float Weapon_GetReloadFactor();
    long Weapon_GetType();
    vector Weapon_GetSfxOffset();
    void Weapon_SetDispersionState(long);
    void Weapon_FillMagazine();
    void Weapon_ReloadInstantWithoutAnim();
    long Weapon_BulletInMagazineNextReload();
    long Weapon_GetPreOrderType();
    long Weapon_GetPawnPlayerWeaponType();
    long Weapon_OnDestroy(ViD_tt_Stock_& stk);
    void Weapon_SetAfterApplyCallback();
    void Weapon_ReassignUpgrades();
    long Weapon_FirstInit(ViD_tt_Stock_& stk);
    void Weapon_FlushMagazine();
    void Weapon_UseBullet();
    void Weapon_ResetVisualUpgrade();
    void Weapon_Display(long a);
    float Weapon_GetShootSpeedFactor();
    void Weapon_AddTrailToManage(long a, float f);
    long Weapon_GetUpgradeLevel(long);
    void Weapon_UpgradeVisual(long, long);
    void Weapon_BasicsInit();
    void Weapon_ReloadInit();
    void Weapon_DispersionInit();
    void Weapon_ArmFollowInit();
    static long TRIGGER_Weapon_SfxFeedbackShoot(void*, ViD_tt_Stock_&);
    static long TRIGGER_Weapon_OnDestroy(void*, ViD_tt_Stock_&);
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_ReleaseWeapon(object o);
};

// Weapon_GetForearmHorizontalMovingAxes__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetForearmHorizontalMovingAxes() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x110);
}

// Weapon_GetCurveForearmUp__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetCurveForearmUp() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x114);
}

// Weapon_GetCurveForearmDown__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetCurveForearmDown() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x118);
}

// Weapon_GetForearmVerticalMovingAxes__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetForearmVerticalMovingAxes() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x11c);
}

// Weapon_GetCurveUpperarmLeft__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetCurveUpperarmLeft() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x120);
}

// Weapon_GetCurveUpperarmRight__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetCurveUpperarmRight() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x124);
}

// Weapon_GetUpperarmHorizontalMovingAxes__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetUpperarmHorizontalMovingAxes() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x128);
}

// Weapon_GetCurveUpperarmUp__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetCurveUpperarmUp() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x12c);
}

// Weapon_GetCurveUpperarmDown__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetCurveUpperarmDown() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x130);
}

// Weapon_GetUpperarmVerticalMovingAxes__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetUpperarmVerticalMovingAxes() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x134);
}

// Weapon_GetCurveRollLeft__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetCurveRollLeft() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x138);
}

// Weapon_GetCurveRollRight__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetCurveRollRight() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x13c);
}

// Weapon_GetLeftMargin__15RS2_Weapon_libsFv
float RS2_Weapon_libs::Weapon_GetLeftMargin() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x54), 0xe0);
}

// Weapon_GetRightMargin__15RS2_Weapon_libsFv
float RS2_Weapon_libs::Weapon_GetRightMargin() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x54), 0xe4);
}

// Weapon_GetUpMargin__15RS2_Weapon_libsFv
float RS2_Weapon_libs::Weapon_GetUpMargin() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x54), 0xe8);
}

// Weapon_GetDownMargin__15RS2_Weapon_libsFv
float RS2_Weapon_libs::Weapon_GetDownMargin() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x54), 0xec);
}

// Weapon_SetInfiniteAmmo__15RS2_Weapon_libsFl
void RS2_Weapon_libs::Weapon_SetInfiniteAmmo(long a) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x54), 0x74) = FLD(long, FLD(void*, this, 0x54), 0x70);
    FLD(long, FLD(void*, this, 0x54), 0x78) =
        MTH_IntMax_C(FLD(long, FLD(void*, this, 0x54), 0x78), FLD(long, FLD(void*, this, 0x54), 0x70) * 2);
    FLD(long, FLD(void*, this, 0x58), 0xf0c) = a;
}

// Weapon_SetInfiniteAmmoInMagasine__15RS2_Weapon_libsFl
void RS2_Weapon_libs::Weapon_SetInfiniteAmmoInMagasine(long a) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x58), 0xf10) = a;
}

// Weapon_GetInfiniteAmmo__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetInfiniteAmmo() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x58), 0xf0c);
}

// Weapon_GetInfiniteAmmoInMagasine__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetInfiniteAmmoInMagasine() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x58), 0xf10);
}

// Weapon_Play_FirstDraw__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_Play_FirstDraw() {
    SCR2CPP_Context ctx(m_scr);
}

// Weapon_Play_Draw__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_Play_Draw() {
    SCR2CPP_Context ctx(m_scr);
}

// Weapon_Play_Sheath__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_Play_Sheath() {
    SCR2CPP_Context ctx(m_scr);
}

// Weapon_GetReloadFactor__15RS2_Weapon_libsFv
float RS2_Weapon_libs::Weapon_GetReloadFactor() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x54), 0x88);
}

// Weapon_GetType__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetType() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x54), 0x34);
}

// Weapon_GetSfxOffset__15RS2_Weapon_libsFv
vector RS2_Weapon_libs::Weapon_GetSfxOffset() {
    SCR2CPP_Context ctx(m_scr);
    return *(vector*)((char*)FLD(void*, this, 0x54) + 0x5c);
}

// Weapon_SetDispersionState__15RS2_Weapon_libsFl
void RS2_Weapon_libs::Weapon_SetDispersionState(long a) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x54), 0xc4) = a;
}

// Weapon_FillMagazine__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_FillMagazine() {
    SCR2CPP_Context ctx(m_scr);
    void* d = FLD(void*, this, 0x54);
    long mag = FLD(long, d, 0x78);
    long cap = FLD(long, d, 0x70);
    long need = cap - FLD(long, d, 0x74);
    long cur = FLD(long, d, 0x74);
    if (mag != -1) {
        if (need > mag) {
            FLD(long, d, 0x74) = cur + mag;
            FLD(long, FLD(void*, this, 0x54), 0x78) = 0;
        } else {
            if (FLD(long, FLD(void*, this, 0x58), 0xf0c) == 0) {
                FLD(long, d, 0x78) = mag - need;
            }
            FLD(long, FLD(void*, this, 0x54), 0x74) = FLD(long, FLD(void*, this, 0x54), 0x70);
        }
    } else {
        FLD(long, d, 0x74) = cap;
    }
}

// Weapon_ReloadInstantWithoutAnim__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_ReloadInstantWithoutAnim() {
    SCR2CPP_Context ctx(m_scr);
    Weapon_FillMagazine();
}

// Weapon_BulletInMagazineNextReload__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_BulletInMagazineNextReload() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x58), 0xf0c) == 0) {
        long sum = FLD(long, FLD(void*, this, 0x54), 0x74) + FLD(long, FLD(void*, this, 0x54), 0x78);
        if (sum < FLD(long, FLD(void*, this, 0x54), 0x70)) {
            return sum;
        }
    }
    return FLD(long, FLD(void*, this, 0x54), 0x70);
}

// Weapon_IsRearmNeededNeed__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_IsRearmNeededNeed() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Weapon_PlayRearm__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_PlayRearm() {
    SCR2CPP_Context ctx(m_scr);
}

// Weapon_GetRearmAnimID__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetRearmAnimID() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}

// Weapon_StopReload__15RS2_Weapon_libsFl
void RS2_Weapon_libs::Weapon_StopReload(long a) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x54), 0x8c) = 0;
    Weapon_Play_AnimForced(0);
}

// Weapon_CancelReload__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_CancelReload() {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x54), 0x8c) = 0;
    Weapon_Play_AnimForced(0);
}

// Weapon_FlushMagazine__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_FlushMagazine() {
    SCR2CPP_Context ctx(m_scr);
    void* d = FLD(void*, this, 0x54);
    FLD(long, d, 0x78) = FLD(long, d, 0x78) + FLD(long, d, 0x74);
    FLD(long, FLD(void*, this, 0x54), 0x74) = 0;
}

// Weapon_UseBullet__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_UseBullet() {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x54), 0x74) = MTH_IntMax_C(0, FLD(long, FLD(void*, this, 0x54), 0x74) - 1);
}

// Weapon_ResetVisualUpgrade__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_ResetVisualUpgrade() {
    SCR2CPP_Context ctx(m_scr);
    Weapon_UpgradeVisual(0, Weapon_GetUpgradeLevel(0));
    Weapon_UpgradeVisual(1, Weapon_GetUpgradeLevel(1));
    Weapon_UpgradeMeshUpdate();
    Weapon_UpgradeVisual(2, Weapon_GetUpgradeLevel(2));
    Weapon_UpgradeVisual(3, Weapon_GetUpgradeLevel(3));
}

// Weapon_Display__15RS2_Weapon_libsFl
void RS2_Weapon_libs::Weapon_Display(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (OBJ_IsRender_C(m_obj) && a == 0) {
        FLD(float, FLD(void*, this, 0x54), 0x90) = FLD(float, FLD(void*, this, 0x54), 0x84);
        MDF_ControlApplySet_C((MDF*)m_scr, 1);
    } else if (!OBJ_IsRender_C(m_obj) && a != 0) {
        FLD(float, FLD(void*, this, 0x54), 0x90) = -1.0f;
        MDF_ControlApplySet_C((MDF*)m_scr, 1);
    }
    if (OBJ_IsRender_C(m_obj) && a != 0) goto done;
    if (OBJ_IsRender_C(m_obj) || a != 0) goto set;
done:
    return;
set:
    OBJ_ControlRenderSet_C(m_obj, a);
    if (FLD(long, FLD(void*, this, 0x58), 0x2b0) == 0) {
        if (a != 0) {
            Weapon_ResetVisualUpgrade();
        } else {
            OBJ_ControlRenderSet_C(FLD(OBJ*, FLD(void*, this, 0x58), 0x284), 0);
            OBJ_ControlRenderSet_C(FLD(OBJ*, FLD(void*, this, 0x58), 0x288), 0);
        }
    } else {
        OBJ_ControlRenderSet_C(FLD(OBJ*, FLD(void*, this, 0x58), 0x284), 0);
        OBJ_ControlRenderSet_C(FLD(OBJ*, FLD(void*, this, 0x58), 0x288), 0);
    }
}

// Weapon_GetShootSpeedFactor__15RS2_Weapon_libsFv
float RS2_Weapon_libs::Weapon_GetShootSpeedFactor() {
    SCR2CPP_Context ctx(m_scr);
    void* d = FLD(void*, this, 0x58);
    return FLD(float, d, 0x2b8) / FLD(float, d, 0x2b4);
}

// Weapon_AddTrailToManage__15RS2_Weapon_libsFlf
// NONMATCHING: 98.3% loop index kept in r4 (original r3, bdnz counter); condition polarity/register order differ
void RS2_Weapon_libs::Weapon_AddTrailToManage(long a, float f) {
    SCR2CPP_Context ctx(m_scr);
    long off = 0;
    for (int n = 0; n < 10; ++n) {
        if (!(FLD(float, FLD(void*, this, 0x58), 0xee0 + off) <= 0.0f)) {
            FLD(float, FLD(void*, this, 0x58), 0xee0 + off) = f;
            FLD(long, FLD(void*, this, 0x58), 0xeb8 + off) = a;
            break;
        }
        off += 4;
    }
}

// Weapon_CanAutoReload__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_CanAutoReload() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Weapon_UpdateAnimSpeed__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_UpdateAnimSpeed() {
    SCR2CPP_Context ctx(m_scr);
}

// Weapon_GetPreOrderType__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetPreOrderType() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x58), 0x2b0);
}

// Weapon_GetPawnPlayerWeaponType__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_GetPawnPlayerWeaponType() {
    SCR2CPP_Context ctx(m_scr);
    switch (FLD(long, FLD(void*, this, 0x54), 0x34)) {
    case 5: return 0;
    case 6: return 1;
    case 10: return 2;
    case 9: return 3;
    default: return -1;
    }
}

// Weapon_IsPlayerWeapon__15RS2_Weapon_libsFv
long RS2_Weapon_libs::Weapon_IsPlayerWeapon() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Weapon_OnDestroy__15RS2_Weapon_libsFR13ViD_tt_Stock_
// NONMATCHING: 95.8% ObjMe result is kept in a register and stored late instead of right after the call (4 bytes too large)
long RS2_Weapon_libs::Weapon_OnDestroy(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (Weapon_IsPlayerWeapon()) {
        SCR_CBDel_C(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e74), FLD(long, FLD(void*, this, 0x58), 0x2ec));
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        RS2_Pawn_Player_libs* pl = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c));
        pl->PawnPlr_ReleaseWeapon(me);
    }
    return 0;
}

// Weapon_SetAfterApplyCallback__15RS2_Weapon_libsFv
// NONMATCHING: 99.7% only the stack frame size differs (0x30 here, 0x70 in the original)
void RS2_Weapon_libs::Weapon_SetAfterApplyCallback() {
    SCR2CPP_Context ctx(m_scr);
    if (!OBJ_IsDuplicated_C(m_obj)) {
        SCR_tt_Signal_ sig;
        ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(
            &sig, m_scr, lbl_1_rodata_518, RS2_Weapon_libs::TRIGGER_Weapon_SfxFeedbackShoot);
        void* univ = SCR_go_GetUniverseInit();
        FLD(long, FLD(void*, this, 0x58), 0x2ec) =
            SCR_CBAdd_C(*(SCR**)((char*)univ + 0x13e74), 0x2ffff, &sig);
    }
}

// Weapon_ReassignUpgrades__15RS2_Weapon_libsFv
void RS2_Weapon_libs::Weapon_ReassignUpgrades() {
    SCR2CPP_Context ctx(m_scr);
    if (OBJ_IsDuplicated_C(m_obj)) {
        long a = FLD(long, FLD(void*, this, 0x58), 0x284);
        if (a) {
            OBJ_WorldAssign_C((OBJ*)a, OBJ_WorldKeyGet_C(m_obj));
        }
        a = FLD(long, FLD(void*, this, 0x58), 0x288);
        if (a) {
            OBJ_WorldAssign_C((OBJ*)a, OBJ_WorldKeyGet_C(m_obj));
        }
    }
}

// Weapon_FirstInit__15RS2_Weapon_libsFR13ViD_tt_Stock_
// NONMATCHING: 82.5% object temporaries and their stack order differ; the this->0x50 pointer-check path is compiled differently
long RS2_Weapon_libs::Weapon_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD(void*, FLD(void*, this, 0x58), 0x284) = lbl_1_bss_38;
    FLD(void*, FLD(void*, this, 0x58), 0x288) = lbl_1_bss_3C;
    if (Weapon_IsPlayerWeapon()) {
        if (OBJ_IsDuplicated_C(m_obj)) {
            object me;
            me.m_handle = (void*)SCR_ObjMe_C();
            object a1;
            a1.m_handle = FLD(void*, FLD(void*, this, 0x58), 0x284);
            object a2;
            a2.m_handle = m_obj;
            object r1 = Global_DuplicateInMyWorld(m_scr, a2, a1, me);
            FLD(object, FLD(void*, this, 0x58), 0x284) = r1;
            object me2;
            me2.m_handle = (void*)SCR_ObjMe_C();
            object a3;
            a3.m_handle = FLD(void*, FLD(void*, this, 0x58), 0x288);
            object a4;
            a4.m_handle = m_obj;
            object r2 = Global_DuplicateInMyWorld(m_scr, a4, a3, me2);
            FLD(object, FLD(void*, this, 0x58), 0x288) = r2;
        }
        SCR_tt_Signal_ sig;
        ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(
            &sig, m_scr, lbl_1_rodata_530, RS2_Weapon_libs::TRIGGER_Weapon_OnDestroy);
        SCR_CBAdd_C(m_scr, 0xdffff, &sig);
    }
    FLD(void*, FLD(void*, this, 0x54), 0xd4) = OBJ_MDFGet_C(m_obj, 15, 0);
    WeaponGetDataSets();
    Weapon_BasicsInit();
    Weapon_ReloadInit();
    Weapon_DispersionInit();
    Weapon_ArmFollowInit();
    object me3;
    me3.m_handle = (void*)SCR_ObjMe_C();
    void* p = this;
    if (p) {
        p = FLD(void*, p, 0x50);
    }
    typedef void (*FnObj)(void*, object);
    void** vt = *(void***)((char*)p + 4);
    ((FnObj)vt[6])(p, me3);
    return 0;
}

