#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern unsigned long lbl_1_bss_1D4;

OBJ* SCR_MainActorGet_C(long a);
SCR* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);

void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* v);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MTH_VecCrossProduct_C(MTH_tt_Vector3* r, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_FloatCos_C(float f);
float MTH_FloatACos_C(float f);

class RS2_Pawn_Player_libs {
public:
    SCR* PawnPlr_GetController();
    long PawnPlr_IsTrailActive();
    long PawnPlr_IsSwordDisplayed();
    long PawnPlr_IsDodging();
};
class RS2_PlayerController_libs {
public:
    long PC_bStillInParry();
    long PC_GetSlashAbility();
    void* PC_GetPawnMovement(void* a);
};

class RS2_Enemy_libs : public SCR2CPP_BaseModel {
public:
    // Layout (partial, raw FLD offsets): +0x78 -> enemy vars block V, +0x7c -> enemy component block C.
    virtual long Enemy_IsTaunting();
    virtual long Enemy_IsBuffed();
    virtual long Enemy_CanPlayBuff();
    virtual long Enemy_IsIdle();
    virtual long Enemy_IsInCyclingCollision();
    virtual long Enemy_GetMyAttackingComponent();
    virtual object Enemy_GetMyAttackingWeapon();
    virtual float Enemy_GetAttackSpeedFactor();
    virtual void Enemy_SetAttackSpeedFactor(float f);
    virtual float Enemy_GetDamageOutFactor();
    virtual void Enemy_SetDamageOutFactor(float f);
    virtual float Enemy_GetTimeBetweenAttacks();
    virtual long Enemy_IsLastImpactGunDodged();
    virtual void Enemy_SetTimeBetweenAttacks(float f);
    virtual float Enemy_GetTimeOfLastAttack();
    virtual float Enemy_GetfLastTimeTargetSeeMeFront();
    virtual float Enemy_GetDotXMeAndTarget();
    virtual float Enemy_GetDotXTargetAndMe();
    virtual float Enemy_GetDotYMeAndTarget();
    virtual float Enemy_GetDotYTargetAndMe();
    virtual float Enemy_GetAngleWithTarget();
    virtual float Enemy_GetAngleBetweenMeAndTarget();
    virtual long Enemy_IsMyTargetInFrontOfMe();
    virtual long Enemy_IsPointInFrontOfMe(vector p);
    virtual long Enemy_IsEnemyInFrontOfMe(object o);
    virtual long Enemy_IsMyTargetOnMyRight();
    virtual long Enemy_IsMyTargetSeeMeFront();
    virtual long Enemy_IsMyTargetSeeMeVeryFront();
    virtual long Enemy_IsMyTargetIsSlashing();
    virtual long Enemy_IsMyTargetIsDodging();
    virtual long Enemy_IsMyTargetIsParrying();
    virtual long Enemy_IsMyTargetUseSword();
    virtual long Enemy_IsMyTargetHasSlashAbility();
    virtual long Enemy_IsMyTargetCantTouchMe();
    virtual long Enemy_GetMyTargetMove();
    virtual float Enemy_GetMyTargetMoveSpeed();
    virtual float Enemy_GetWaitDistTargetWhenWaiting();
    virtual float Enemy_GetWaitDistTargetWhenAttacking();
    virtual void Enemy_SetWaitDistTargetWhenWaiting(float f);
    virtual void Enemy_SetWaitDistTargetWhenAttacking(float f);
    virtual void Enemy_SetWaitDistTarget(float f);
    virtual float Enemy_GetWaitDistTarget();
    virtual float Enemy_GetVitalSpaceRadius();
    virtual void Enemy_SetVitalSpaceRadius(float f);
    virtual long Enemy_IsLyingOnGround();
    virtual long Enemy_IsLifted();
    virtual long Enemy_CanBeLifted();
    virtual long Enemy_IsFlyableDash();
    virtual long Enemy_IsKilled();
    virtual long Enemy_IsInFinishKillState();
};

// Enemy_IsTaunting__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsTaunting() {
    SCR2CPP_Context ctx(m_scr);
    void* v = FLD(void*, this, 0x78);
    if (FLD(long, v, 0x38c) == 0) {
        if (FLD(unsigned long, v, 0x388) == lbl_1_bss_1D4) {
            return 1;
        }
    }
    return 0;
}

// Enemy_IsBuffed__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsBuffed() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x78), 0x578);
}

// Enemy_IsIdle__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsIdle() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x78), 0x20) == 7;
}

// Enemy_IsInCyclingCollision__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsInCyclingCollision() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x7c), 0x2d2c) >= 0.5f;
}

// Enemy_GetMyAttackingComponent__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_GetMyAttackingComponent() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x7c), 0x2fbc);
}

// Enemy_GetAttackSpeedFactor__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetAttackSpeedFactor() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x78), 0x86c);
}

// Enemy_SetAttackSpeedFactor__14RS2_Enemy_libsFf
void RS2_Enemy_libs::Enemy_SetAttackSpeedFactor(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x78), 0x86c) = f;
}

// Enemy_GetDamageOutFactor__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetDamageOutFactor() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x78), 0x1e54);
}

// Enemy_SetDamageOutFactor__14RS2_Enemy_libsFf
void RS2_Enemy_libs::Enemy_SetDamageOutFactor(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x78), 0x1e54) = f;
}

// Enemy_GetTimeBetweenAttacks__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetTimeBetweenAttacks() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x78), 0x914);
}

// Enemy_IsLastImpactGunDodged__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsLastImpactGunDodged() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x78), 0x488);
}

// Enemy_SetTimeBetweenAttacks__14RS2_Enemy_libsFf
void RS2_Enemy_libs::Enemy_SetTimeBetweenAttacks(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x78), 0x914) = f;
}

// Enemy_GetTimeOfLastAttack__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetTimeOfLastAttack() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x7c), 0x2ed4);
}

// Enemy_GetfLastTimeTargetSeeMeFront__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetfLastTimeTargetSeeMeFront() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x7c), 0x2eec);
}

// Enemy_GetDotXMeAndTarget__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetDotXMeAndTarget() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0.0f;
    }
    vector v50, v44, sight, pos20, pos14, v8;
    OBJ_SightGet_C(m_obj, &sight);
    v44 = sight;
    OBJ_PosGet_C(m_obj, &pos14);
    OBJ_PosGet_C(FLD(OBJ*, FLD(void*, this, 0x78), 0x598), &pos20);
    v50 = pos20 - pos14;
    v50.z = 0.0f;
    if (MTH_VecNullEpsilon_C(&v50)) {
        return 1.0f;
    }
    MTH_VecNormalize_C(&v50, &v8);
    v50 = v8;
    return MTH_VecDotProduct_C(&v50, &v44);
}

// Enemy_GetDotXTargetAndMe__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetDotXTargetAndMe() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0.0f;
    }
    vector v50, v44, sight, pos20, pos14, v8;
    OBJ_SightGet_C(FLD(OBJ*, FLD(void*, this, 0x78), 0x598), &sight);
    v44 = sight;
    OBJ_PosGet_C(FLD(OBJ*, FLD(void*, this, 0x78), 0x598), &pos14);
    OBJ_PosGet_C(m_obj, &pos20);
    v50 = pos20 - pos14;
    v50.z = 0.0f;
    if (MTH_VecNullEpsilon_C(&v50)) {
        return 1.0f;
    }
    MTH_VecNormalize_C(&v50, &v8);
    v50 = v8;
    return MTH_VecDotProduct_C(&v50, &v44);
}

// Enemy_GetDotYMeAndTarget__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetDotYMeAndTarget() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0.0f;
    }
    vector v50, v44, sight, pos20, pos14, v8;
    OBJ_HorizonGet_C(m_obj, &sight);
    v44 = sight;
    OBJ_PosGet_C(m_obj, &pos14);
    OBJ_PosGet_C(FLD(OBJ*, FLD(void*, this, 0x78), 0x598), &pos20);
    v50 = pos20 - pos14;
    v50.z = 0.0f;
    if (MTH_VecNullEpsilon_C(&v50)) {
        return 1.0f;
    }
    MTH_VecNormalize_C(&v50, &v8);
    v50 = v8;
    return MTH_VecDotProduct_C(&v50, &v44);
}

// Enemy_GetDotYTargetAndMe__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetDotYTargetAndMe() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0.0f;
    }
    vector v50, v44, sight, pos20, pos14, v8;
    OBJ_HorizonGet_C(FLD(OBJ*, FLD(void*, this, 0x78), 0x598), &sight);
    v44 = sight;
    OBJ_PosGet_C(FLD(OBJ*, FLD(void*, this, 0x78), 0x598), &pos14);
    OBJ_PosGet_C(m_obj, &pos20);
    v50 = pos20 - pos14;
    v50.z = 0.0f;
    if (MTH_VecNullEpsilon_C(&v50)) {
        return 1.0f;
    }
    MTH_VecNormalize_C(&v50, &v8);
    v50 = v8;
    return MTH_VecDotProduct_C(&v50, &v44);
}

// Enemy_GetAngleWithTarget__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetAngleWithTarget() {
    float x = RS2_Enemy_libs::Enemy_GetDotXTargetAndMe();
    float y = RS2_Enemy_libs::Enemy_GetDotYTargetAndMe();
    float a = MTH_FloatACos_C(x);
    if (y < 0.0f) {
        a = 6.2831855f - a;
    }
    return a;
}

// Enemy_GetAngleBetweenMeAndTarget__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetAngleBetweenMeAndTarget() {
    float x = RS2_Enemy_libs::Enemy_GetDotXMeAndTarget();
    float y = RS2_Enemy_libs::Enemy_GetDotYMeAndTarget();
    float a = MTH_FloatACos_C(x);
    if (y < 0.0f) {
        a = 6.2831855f - a;
    }
    return a;
}

// Enemy_IsMyTargetInFrontOfMe__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsMyTargetInFrontOfMe() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0;
    }
    float x = RS2_Enemy_libs::Enemy_GetDotXMeAndTarget();
    if (x > MTH_FloatCos_C(0.927f)) {
        return 1;
    }
    return 0;
}

// Enemy_IsPointInFrontOfMe__14RS2_Enemy_libsF6vector
long RS2_Enemy_libs::Enemy_IsPointInFrontOfMe(vector p) {
    SCR2CPP_Context ctx(m_scr);
    vector v44, v38, sight, pos14, v8;
    OBJ_SightGet_C(m_obj, &sight);
    v38 = sight;
    OBJ_PosGet_C(m_obj, &pos14);
    v44 = p - pos14;
    v44.z = 0.0f;
    MTH_VecNormalize_C(&v44, &v8);
    v44 = v8;
    if (MTH_VecDotProduct_C(&v44, &v38) > 0.1f) {
        return 1;
    }
    return 0;
}

// Enemy_IsEnemyInFrontOfMe__14RS2_Enemy_libsF6object
long RS2_Enemy_libs::Enemy_IsEnemyInFrontOfMe(object o) {
    SCR2CPP_Context ctx(m_scr);
    vector sight, v44, pos14, pos20, v50, v8;
    OBJ_SightGet_C(m_obj, &sight);
    v44 = sight;
    OBJ_PosGet_C(m_obj, &pos14);
    OBJ_PosGet_C((OBJ*)o.m_handle, &pos20);
    v50 = pos20 - pos14;
    v50.z = 0.0f;
    MTH_VecNormalize_C(&v50, &v8);
    v50 = v8;
    if (MTH_VecDotProduct_C(&v50, &v44) > 0.1f) {
        return 1;
    }
    return 0;
}

// Enemy_IsMyTargetSeeMeFront__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsMyTargetSeeMeFront() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x0) == 0) {
        return 0;
    }
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0;
    }
    float x = RS2_Enemy_libs::Enemy_GetDotXTargetAndMe();
    if (x > MTH_FloatCos_C(0.863f)) {
        return 1;
    }
    return 0;
}

// Enemy_IsMyTargetSeeMeVeryFront__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsMyTargetSeeMeVeryFront() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x0) == 0) {
        return 0;
    }
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0;
    }
    float x = RS2_Enemy_libs::Enemy_GetDotXTargetAndMe();
    if (x > MTH_FloatCos_C(0.554f)) {
        return 1;
    }
    return 0;
}

// Enemy_IsLyingOnGround__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsLyingOnGround() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x20) == 0xa) {
        return 1;
    }
    return 0;
}

// Enemy_IsLifted__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsLifted() {
    SCR2CPP_Context ctx(m_scr);
    long s = FLD(long, FLD(void*, this, 0x78), 0x20);
    if (s == 0x11 || s == 0x13) {
        return 1;
    }
    return 0;
}

// Enemy_IsKilled__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsKilled() {
    SCR2CPP_Context ctx(m_scr);
    long s = FLD(long, FLD(void*, this, 0x78), 0x20);
    if (s == 2 || s == 0x13 || s == 0x27) {
        return 1;
    }
    return 0;
}

// Enemy_IsInFinishKillState__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsInFinishKillState() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x20) == 0x1a) {
        return 1;
    }
    return 0;
}

// Enemy_IsMyTargetCantTouchMe__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsMyTargetCantTouchMe() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// Enemy_GetWaitDistTargetWhenWaiting__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetWaitDistTargetWhenWaiting() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x78), 0xa68);
}

// Enemy_GetWaitDistTargetWhenAttacking__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetWaitDistTargetWhenAttacking() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x78), 0xa6c);
}

// Enemy_SetWaitDistTargetWhenWaiting__14RS2_Enemy_libsFf
void RS2_Enemy_libs::Enemy_SetWaitDistTargetWhenWaiting(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x78), 0xa68) = f;
}

// Enemy_SetWaitDistTargetWhenAttacking__14RS2_Enemy_libsFf
void RS2_Enemy_libs::Enemy_SetWaitDistTargetWhenAttacking(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x78), 0xa6c) = f;
}

// Enemy_SetWaitDistTarget__14RS2_Enemy_libsFf
void RS2_Enemy_libs::Enemy_SetWaitDistTarget(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x78), 0xa44) = f;
}

// Enemy_GetWaitDistTarget__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetWaitDistTarget() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x78), 0xa44);
}

// Enemy_GetVitalSpaceRadius__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetVitalSpaceRadius() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(float, FLD(void*, this, 0x78), 0x1710);
}

// Enemy_SetVitalSpaceRadius__14RS2_Enemy_libsFf
void RS2_Enemy_libs::Enemy_SetVitalSpaceRadius(float f) {
    SCR2CPP_Context ctx(m_scr);
    FLD(float, FLD(void*, this, 0x78), 0x1710) = f;
}

// Enemy_IsFlyableDash__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsFlyableDash() {
    SCR2CPP_Context ctx(m_scr);
    void* v = FLD(void*, this, 0x78);
    if (FLD(long, v, 0x20) == 0x11) {
        void* c = FLD(void*, this, 0x7c);
        if (FLD(long, c, 0x2ec8) != 0) {
            if (FLD(float, v, 0x8) > 0.0f) {
                if (FLD(long, c, 0x2ecc) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Enemy_GetMyAttackingWeapon__14RS2_Enemy_libsFv
object RS2_Enemy_libs::Enemy_GetMyAttackingWeapon() {
    SCR2CPP_Context ctx(m_scr);
    object r;
    long n = FLD(long, FLD(void*, this, 0x7c), 0x2fbc);
    if (n == 0) {
        r.m_handle = 0;
        return r;
    }
    void* el = (char*)FLD(void*, this, 0x78) + n * 0x2c;
    void* a = FLD(void*, el, 0x28);
    void* b = FLD(void*, el, 0x2c);
    void* res;
    if (a == 0 || b != 0) {
        res = b;
    } else {
        res = a;
    }
    r.m_handle = res;
    return r;
}

// Enemy_IsMyTargetIsSlashing__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsMyTargetIsSlashing() {
    SCR2CPP_Context ctx(m_scr);
    SCR* s = OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0);
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)s))->PawnPlr_GetController();
    if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(s))->PawnPlr_IsTrailActive() == 1) {
        return 1;
    }
    return 0;
}

// Enemy_IsMyTargetIsDodging__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsMyTargetIsDodging() {
    SCR2CPP_Context ctx(m_scr);
    SCR* s = OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0);
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(s))->PawnPlr_GetController();
    if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(s))->PawnPlr_IsDodging() == 1) {
        return 1;
    }
    return 0;
}

// Enemy_IsMyTargetUseSword__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsMyTargetUseSword() {
    SCR2CPP_Context ctx(m_scr);
    SCR* s = OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0);
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(s))->PawnPlr_GetController();
    if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(s))->PawnPlr_IsSwordDisplayed() != 0) {
        return 1;
    }
    return 0;
}

// Enemy_IsMyTargetIsParrying__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsMyTargetIsParrying() {
    SCR2CPP_Context ctx(m_scr);
    SCR* s = OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0);
    SCR* c = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(s))->PawnPlr_GetController();
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(c))->PC_bStillInParry() != 0) {
        return 1;
    }
    return 0;
}

// Enemy_IsMyTargetHasSlashAbility__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_IsMyTargetHasSlashAbility() {
    SCR2CPP_Context ctx(m_scr);
    SCR* s = OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0);
    SCR* c = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(s))->PawnPlr_GetController();
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(c))->PC_GetSlashAbility() != 0) {
        return 1;
    }
    return 0;
}
