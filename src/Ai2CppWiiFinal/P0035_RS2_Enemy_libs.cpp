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
float MTH_VecNorm_C(MTH_tt_Vector3* v);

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
    vector PC_GetPawnMovement();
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
    virtual vector Enemy_GetMyTargetMove();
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
inline vector PosOfEnemy(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector NormOfEnemy(vector& a) { vector r; MTH_VecNormalize_C(&a, &r); return r; }

float RS2_Enemy_libs::Enemy_GetDotXMeAndTarget() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0.0f;
    }
    vector v50, v44, sight;
    OBJ_SightGet_C(m_obj, &sight);
    v44 = sight;
    v50 = PosOfEnemy(FLD(OBJ*, FLD(void*, this, 0x78), 0x598)) - PosOfEnemy(m_obj);
    v50.z = 0.0f;
    if (MTH_VecNullEpsilon_C(&v50)) {
        return 1.0f;
    }
    v50 = NormOfEnemy(v50);
    return MTH_VecDotProduct_C(&v50, &v44);
}

// Enemy_GetDotXTargetAndMe__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetDotXTargetAndMe() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0.0f;
    }
    vector v50, v44, sight;
    OBJ_SightGet_C(FLD(OBJ*, FLD(void*, this, 0x78), 0x598), &sight);
    v44 = sight;
    v50 = PosOfEnemy(m_obj) - PosOfEnemy(FLD(OBJ*, FLD(void*, this, 0x78), 0x598));
    v50.z = 0.0f;
    if (MTH_VecNullEpsilon_C(&v50)) {
        return 1.0f;
    }
    v50 = NormOfEnemy(v50);
    return MTH_VecDotProduct_C(&v50, &v44);
}

// Enemy_GetDotYMeAndTarget__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetDotYMeAndTarget() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0.0f;
    }
    vector v50, v44, sight;
    OBJ_HorizonGet_C(m_obj, &sight);
    v44 = sight;
    v50 = PosOfEnemy(FLD(OBJ*, FLD(void*, this, 0x78), 0x598)) - PosOfEnemy(m_obj);
    v50.z = 0.0f;
    if (MTH_VecNullEpsilon_C(&v50)) {
        return 1.0f;
    }
    v50 = NormOfEnemy(v50);
    return MTH_VecDotProduct_C(&v50, &v44);
}

// Enemy_GetDotYTargetAndMe__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetDotYTargetAndMe() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0.0f;
    }
    vector v50, v44, sight;
    OBJ_HorizonGet_C(FLD(OBJ*, FLD(void*, this, 0x78), 0x598), &sight);
    v44 = sight;
    v50 = PosOfEnemy(m_obj) - PosOfEnemy(FLD(OBJ*, FLD(void*, this, 0x78), 0x598));
    v50.z = 0.0f;
    if (MTH_VecNullEpsilon_C(&v50)) {
        return 1.0f;
    }
    v50 = NormOfEnemy(v50);
    return MTH_VecDotProduct_C(&v50, &v44);
}

// Enemy_GetAngleWithTarget__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetAngleWithTarget() {
    SCR2CPP_Context ctx(m_scr);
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
    SCR2CPP_Context ctx(m_scr);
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
    vector v44, v38, sight;
    OBJ_SightGet_C(m_obj, &sight);
    v38 = sight;
    v44 = p - PosOfEnemy(m_obj);
    v44.z = 0.0f;
    v44 = NormOfEnemy(v44);
    if (MTH_VecDotProduct_C(&v44, &v38) > 0.1f) {
        return 1;
    }
    return 0;
}

// Enemy_IsEnemyInFrontOfMe__14RS2_Enemy_libsF6object
long RS2_Enemy_libs::Enemy_IsEnemyInFrontOfMe(object o) {
    SCR2CPP_Context ctx(m_scr);
    vector v50, v44, sight;
    OBJ_SightGet_C(m_obj, &sight);
    v44 = sight;
    v50 = PosOfEnemy((OBJ*)o.m_handle) - PosOfEnemy(m_obj);
    v50.z = 0.0f;
    v50 = NormOfEnemy(v50);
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
    long n = FLD(long, FLD(void*, this, 0x7c), 0x2fbc);
    if (n == 0) {
        void* z = 0;
        return *(object*)&z;
    }
    void* el = (char*)FLD(void*, this, 0x78) + n * 0x2c;
    void* a = FLD(void*, el, 0x28);
    void* b = FLD(void*, el, 0x2c);
    void* res = b;
    if (a != 0 && b == 0) {
        res = a;
    }
    return *(object*)&res;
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

// Enemy_GetMyTargetMove__14RS2_Enemy_libsFv
vector RS2_Enemy_libs::Enemy_GetMyTargetMove() {
    SCR2CPP_Context ctx(m_scr);
    SCR* s = OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0);
    SCR* c = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(s))->PawnPlr_GetController();
    return ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(c))->PC_GetPawnMovement();
}

// Enemy_GetMyTargetMoveSpeed__14RS2_Enemy_libsFv
float RS2_Enemy_libs::Enemy_GetMyTargetMoveSpeed() {
    SCR2CPP_Context ctx(m_scr);
    vector v = RS2_Enemy_libs::Enemy_GetMyTargetMove();
    float f = MTH_VecNorm_C((MTH_tt_Vector3*)&v);
    return f;
}

inline vector SightOfEnemy(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector CrossOfEnemy(vector& a, vector& b) { vector r; MTH_VecCrossProduct_C((MTH_tt_Vector3*)&r, (MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b); return r; }

// Enemy_IsMyTargetOnMyRight__14RS2_Enemy_libsFv
// NONMATCHING: 99.5% stack slot order of the vector locals differs
long RS2_Enemy_libs::Enemy_IsMyTargetOnMyRight() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x78), 0x598) == 0) {
        return 0;
    }
    vector mySight;
    mySight = SightOfEnemy(m_obj);
    vector me = PosOfEnemy(m_obj);
    vector tg = PosOfEnemy(FLD(OBJ*, FLD(void*, this, 0x78), 0x598));
    vector d = tg - me;
    vector e;
    e = d;
    e.z = 0.0f;
    vector c = CrossOfEnemy(mySight, e);
    return (c.z < 0.0f);
}

// Enemy_CanPlayBuff__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanPlayBuff() {
    SCR2CPP_Context ctx(m_scr);
    switch (FLD(long, FLD(void*, this, 0x78), 0x20)) {
    case 2: case 3: case 5: case 6: case 8: case 10: case 13: case 17: case 18: case 19:
    case 23: case 26: case 27: case 33: case 38: case 39: case 40:
        return 0;
    case 0: case 1: case 4: case 7: case 9: case 11: case 12: case 14: case 15: case 16:
    case 20: case 21: case 22: case 24: case 25: case 28: case 29: case 30: case 31: case 32:
    case 34: case 35: case 36: case 37:
    default:
        return 1;
    }
}

// Enemy_CanBeLifted__14RS2_Enemy_libsFv
long RS2_Enemy_libs::Enemy_CanBeLifted() {
    SCR2CPP_Context ctx(m_scr);
    switch (FLD(long, FLD(void*, this, 0x78), 0x20)) {
    case 2: case 4: case 6: case 10: case 13: case 17: case 18: case 19: case 32: case 35: case 45:
        return 0;
    case 0: case 1: case 3: case 5: case 7: case 8: case 9: case 11: case 12: case 14: case 15: case 16:
    case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30:
    case 31: case 33: case 34: case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44:
    default:
        return FLD(long, FLD(void*, this, 0x7c), 0x2d98);
    }
}
