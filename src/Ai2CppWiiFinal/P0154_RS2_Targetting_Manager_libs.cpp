#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

// ---- engine helpers used by this file (prototypes only) ----
OBJ* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
long SCR_IsModel_C(SCR* s, unsigned long id);
SCR* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
float OBJ_SqrDist_C(OBJ* a, OBJ* b);
float OBJ_Dist_C(OBJ* a, OBJ* b);
long MTH_VecNull_C(MTH_tt_Vector3* v);
long MTH_VecNullToler_C(MTH_tt_Vector3* v, float t);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float TIME_Get_C();
unsigned long SCR_ObjRefResolve_C(unsigned long id);
OBJ* OBJ_ObjRefGet_C(OBJ* o);
void RayPlaneIntersection(SCR* scr, object o, long& a, vector& b, vector c, vector d, vector e, float f);

// minimal views of other classes (virtual slots / member prototypes only)
class RS2_Actor_libs : public SCR2CPP_BaseModel {
public:
    virtual ~RS2_Actor_libs();              // word 7
    virtual long Actor_IsActive();          // word 8
    virtual long Actor_IsDead();            // word 9
    virtual float Actor_GetHealth_w10();    // word 10 (unused)
    virtual void w11(long);
    virtual long w12();
    virtual void w13(long);
    virtual void w14(S_DamageContext);
    virtual void w15();
    virtual void w16(long);
    virtual long w17();
    virtual void w18(long);
    virtual vector Actor_GetPosition();     // word 19
    virtual vector w20();
    virtual vector Actor_GetLookAtPos();    // word 21
    virtual vector Actor_GetPointingZoneCenter(); // word 22
    virtual vector w23();
    virtual long Actor_CanFeedbackTargetting(); // word 24
    virtual float w25();
    virtual float w26();
    virtual float Actor_GetAutoLockingRange();  // word 27
    virtual float Actor_GetPointingZoneRadius(); // word 28
    virtual float Actor_GetCursorAttractionPower(); // word 29
    virtual long Actor_IsPlayerDetected();  // word 30
    virtual float Actor_GetTimeOfDeath();   // word 31
    virtual float Actor_GetDeathLatency();  // word 32
};

class RS2_PlayerController_libs {
public:
    void* PC_GetInput();
    void PC_PlayLockSound();
    long PC_GetAction();
    long PC_Get3CMode();
    void PC_NotifyOffscreenRelockSuccess();
    long PC_IsPointerValid();
    void PC_ComputePointedDirection(vector* out, vector v);
    void PC_ApplyPointerAttraction(vector v);
};

class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsFightingInProgress();
    long EnemyManager_IsTargetToParry(object o);
    void EnemyManager_InformPlayerLockEnemy(object o);
};

class Geea_Manager_libs {
public:
    long GeeaManager_IsFightingInProgress();
    long GeeaManager_IsTargetToParry(object o);
};

class RS2_Enemy_libs {
public:
    void Enemy_ShowLifeBar(long v);
    void Enemy_HudInformChangeEnemy();
};

class GEEA_Mover_libs {
public:
    void Geea_ShowLifeBar(long v);
    void Geea_HudInformChangeEnemy();
};

class RS2_Pawn_Player_libs {
public:
    vector PawnPlr_GetOldPos();
    vector PawnPlr_GetCurPos();
    void* PawnPlr_GetGeeaManager();
};

class RS2_Targetting_Manager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    long m_r14;          // 0x14  result of TargetMgr_Public_Init
    long m_r18;          // 0x18  result of TargetMgr_Functions_Init
    long m_r1C;          // 0x1C  result of TargetMgr_UpdateFunctions_Init
    long m_r20;          // 0x20  result of TargetMgr_LockFunctions_Init
    RS2_Targetting_Manager_libs(SCR* scr);
    virtual ~RS2_Targetting_Manager_libs();
    virtual long TgtMgr_GetOwner();
    static void StaticInit();
    void Init(SCR* scr);
    static void TargetMgr_Public_StaticInit();
    static void TargetMgr_Functions_StaticInit();
    long TargetMgr_Public_Init(SCR* scr);
    long TargetMgr_Functions_Init(SCR* scr);
    long TgtMgr_IsTargetInFrustrum(object o);
    long TgtMgr_IsPlayerDirTowardMe(object o);
    long TgtMgr_IsTargetVisible(object o);
    long TgtMgr_IsTargetInTargettingRange(object o);
    long TgtMgr_IsTargetInLockingRange(object o);
    long TgtMgr_IsTargetDead(object o);
    long TgtMgr_IsTargetActive(object o);
    long TgtMgr_IsTargetAutoLockable(object o);
    void TgtMgr_GetCursorProjection(long& a, vector& b, vector c, vector d);
    object TgtMgr_UpdatePointing(vector v);
    static void TargetMgr_UpdateFunctions_StaticInit();
    long TargetMgr_UpdateFunctions_Init(SCR* scr);
    object TgtMgr_GetLockTarget();
    void TgtMgr_LockTargetForced(object o);
    void TgtMgr_EnterLockMode();
    void TgtMgr_ExitLockMode();
    long TgtMgr_IsLockMode();
    void TgtMgr_UpdateLock();
    void TgtMgr_StackLockedTarget(object o);
    static void TargetMgr_LockFunctions_StaticInit();
    long TargetMgr_LockFunctions_Init(SCR* scr);
};

// statics (block at 0x580..0x598, then 0x5A0/0x5A4 are separate labels)
struct TgtMgrStatics580 { unsigned long k0, k4, k8, kC, k10, k14, k18; };
static TgtMgrStatics580 lbl_1_bss_580;
static unsigned long lbl_1_bss_584;
static unsigned long lbl_1_bss_58C;
static unsigned long lbl_1_bss_5A0;
static unsigned long lbl_1_bss_5A4;

// Constructor: __ct__27RS2_Targetting_Manager_libsFP3SCR
RS2_Targetting_Manager_libs::RS2_Targetting_Manager_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// __dt__27RS2_Targetting_Manager_libsFv
RS2_Targetting_Manager_libs::~RS2_Targetting_Manager_libs() {}

// NONMATCHING: 99.9% temp vector stack slot order differs
// TgtMgr_IsTargetInFrustrum__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetInFrustrum(object o) {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    vector sight;
    vector n;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x24), &pos);
    OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x24), &sight);
    vector d = ((RS2_Actor_libs*)SCR_go_GetNativeObject(OBJ_GetModifier(m_scr, *(object*)&m_obj, o, lbl_1_bss_584)))->Actor_GetLookAtPos() - pos;
    if (MTH_VecNull_C(&d)) {
        return 0;
    }
    MTH_VecNormalize_C(&d, &n);
    d = n;
    float dot = MTH_VecDotProduct_C(&d, &sight);
    if (dot < *(float*)((char*)m_vars + 0x8)) {
        return 0;
    }
    return 1;
}

// NONMATCHING: 99.7% vector temp stack/register order differs
// TgtMgr_IsPlayerDirTowardMe__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsPlayerDirTowardMe(object o) {
    TgtMgrStatics580* st = &lbl_1_bss_580;
    SCR2CPP_Context ctx(m_scr);
    if (*(void**)&o == 0) {
        return 0;
    }
    OBJ* mdf = OBJ_MDFGet_C((OBJ*)*(void**)&o, 0, 0);
    if (mdf != 0 && (SCR_IsModel_C((SCR*)mdf, st->k10) || SCR_IsModel_C((SCR*)mdf, st->kC) || SCR_IsModel_C((SCR*)mdf, st->k0) || SCR_IsModel_C((SCR*)mdf, st->k14))) {
        return 1;
    }
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))->PC_GetInput();
    vector d = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetCurPos() - ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetOldPos();
    if (MTH_VecNullToler_C(&d, 0.05f)) {
        return 1;
    }
    vector pos;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x24), &pos);
    vector v = ((RS2_Actor_libs*)SCR_go_GetNativeObject(OBJ_GetModifier(m_scr, *(object*)&m_obj, o, st->k4)))->Actor_GetLookAtPos() - pos;
    v.z = 0.0f;
    vector nv;
    MTH_VecNormalize_C(&v, &nv);
    v = nv;
    vector nd;
    MTH_VecNormalize_C(&d, &nd);
    d = nd;
    float dot = MTH_VecDotProduct_C(&v, &d);
    if (!(dot < 0.98f)) {
        return 1;
    }
    return 0;
}

// NONMATCHING: 99.8% branch/return polarity differs
// TgtMgr_IsTargetVisible__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetVisible(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Actor_libs*)SCR_go_GetNativeObject(OBJ_GetModifier(m_scr, *(object*)&m_obj, o, lbl_1_bss_584)))->Actor_IsPlayerDetected() != 0) {
        return 1;
    }
    return 0;
}

// TgtMgr_IsTargetInTargettingRange__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetInTargettingRange(object o) {
    SCR2CPP_Context ctx(m_scr);
    float* vars = (float*)m_vars;
    float sq = OBJ_SqrDist_C(*(OBJ**)((char*)m_initVars + 0x20), *(OBJ**)&o);
    return sq < vars[0] * vars[0];
}

// NONMATCHING: 92.6% float compare/branch form differs
// TgtMgr_IsTargetInLockingRange__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetInLockingRange(object o) {
    SCR2CPP_Context ctx(m_scr);
    float sq = OBJ_SqrDist_C(*(OBJ**)((char*)m_initVars + 0x20), *(OBJ**)&o);
    float r = *(float*)((char*)m_vars + 0x4);
    if (!(sq < r * r)) {
        return 0;
    }
    return 1;
}

// NONMATCHING: 93.8% IsDead check branch polarity and extra temp
// TgtMgr_IsTargetDead__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetDead(object o) {
    SCR2CPP_Context ctx(m_scr);
    SCR* n = OBJ_GetModifier(m_scr, *(object*)&m_obj, o, lbl_1_bss_584);
    if (((RS2_Actor_libs*)SCR_go_GetNativeObject(n))->Actor_IsDead() == 0) {
        return 0;
    }
    float tod = ((RS2_Actor_libs*)SCR_go_GetNativeObject(n))->Actor_GetTimeOfDeath();
    float elapsed = TIME_Get_C() - tod;
    float lat = ((RS2_Actor_libs*)SCR_go_GetNativeObject(n))->Actor_GetDeathLatency();
    if (elapsed >= lat) {
        return 1;
    }
    return 0;
}

// TgtMgr_IsTargetActive__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetActive(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Actor_libs*)SCR_go_GetNativeObject(OBJ_GetModifier(m_scr, *(object*)&m_obj, o, lbl_1_bss_584)))->Actor_IsActive()) {
        return 1;
    }
    return 0;
}

// TgtMgr_GetLockTarget__27RS2_Targetting_Manager_libsFv
object RS2_Targetting_Manager_libs::TgtMgr_GetLockTarget() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0x3d4);
}

// TgtMgr_ExitLockMode__27RS2_Targetting_Manager_libsFv
void RS2_Targetting_Manager_libs::TgtMgr_ExitLockMode() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x3cc) = 0;
    *(long*)((char*)m_initVars + 0x3d4) = 0;
}

// TgtMgr_IsLockMode__27RS2_Targetting_Manager_libsFv
long RS2_Targetting_Manager_libs::TgtMgr_IsLockMode() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x3cc);
}

// NONMATCHING: 95.4% register allocation of handle/me vars
// TgtMgr_IsTargetAutoLockable__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetAutoLockable(object o) {
    TgtMgrStatics580* st = &lbl_1_bss_580;
    SCR2CPP_Context ctx(m_scr);
    SCR* n = OBJ_GetModifier(m_scr, *(object*)&m_obj, o, st->k4);
    long flag;
    if (OBJ_GetModifier(m_scr, *(object*)&m_obj, o, st->k18) != 0 || OBJ_GetModifier(m_scr, *(object*)&m_obj, o, st->k8) != 0 || OBJ_GetModifier(m_scr, *(object*)&m_obj, o, st->kC) != 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    unsigned long h = *(unsigned long*)&o;
    if (!(*(unsigned long*)((char*)m_initVars + 0x3e0) == h)) {
        if (flag == 0) {
            return 0;
        }
    }
    OBJ* me = *(OBJ**)((char*)m_initVars + 0x20);
    float range = ((RS2_Actor_libs*)SCR_go_GetNativeObject(n))->Actor_GetAutoLockingRange();
    float d = OBJ_Dist_C(me, (OBJ*)h);
    if (!(d < range)) {
        return 0;
    }
    return 1;
}

// NONMATCHING: 96.0% register allocation and object copies
// TgtMgr_LockTargetForced__27RS2_Targetting_Manager_libsF6object
void RS2_Targetting_Manager_libs::TgtMgr_LockTargetForced(object o) {
    SCR2CPP_Context ctx(m_scr);
    unsigned long h = *(unsigned long*)&o;
    if (h != 0 && *(unsigned long*)((char*)m_initVars + 0x3d4) != h) {
        object a = *(object*)&h;
        if (TgtMgr_IsTargetActive(*(object*)&h)) {
            if (TgtMgr_IsTargetInTargettingRange(o)) {
                if (!TgtMgr_IsTargetDead(o)) {
                    if (TgtMgr_IsTargetVisible(o)) {
                        *(long*)((char*)m_initVars + 0x3cc) = 1;
                        *(unsigned long*)((char*)m_initVars + 0x3d4) = h;
                        for (long i = 0; i < *(long*)((char*)m_initVars + 0x3bc); i++) {
                            char* e = (char*)m_initVars + i * 0x1c;
                            if (SCR_ObjRefResolve_C(*(unsigned long*)(e + 0x74)) == *(unsigned long*)((char*)m_initVars + 0x3d4)) {
                                *(long*)(e + 0x8c) = 1;
                                break;
                            }
                        }
                        if (*(unsigned long*)((char*)m_initVars + 0x3d4) == *(unsigned long*)((char*)m_initVars + 0x3dc)) {
                            *(unsigned long*)((char*)m_initVars + 0x3dc) = 0;
                        }
                        if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0) {
                            ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_PlayLockSound();
                        }
                        SCR* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x3d4), lbl_1_bss_5A0);
                        if (mod != 0) {
                            ((RS2_Enemy_libs*)SCR_go_GetNativeObject(mod))->Enemy_ShowLifeBar(1);
                            ((RS2_Enemy_libs*)SCR_go_GetNativeObject(mod))->Enemy_HudInformChangeEnemy();
                        } else {
                            SCR* gm = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x3d4), lbl_1_bss_5A4);
                            if (gm != 0) {
                                ((GEEA_Mover_libs*)SCR_go_GetNativeObject(gm))->Geea_ShowLifeBar(1);
                                ((GEEA_Mover_libs*)SCR_go_GetNativeObject(gm))->Geea_HudInformChangeEnemy();
                            }
                        }
                    }
                }
            }
        }
    }
}

// NONMATCHING: 95.1% register allocation and reload order
// TgtMgr_UpdateLock__27RS2_Targetting_Manager_libsFv
void RS2_Targetting_Manager_libs::TgtMgr_UpdateLock() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x3cc) != 0) {
        if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0) {
            if (TgtMgr_IsTargetActive(*(object*)((char*)m_initVars + 0x3d4)) && !TgtMgr_IsTargetDead(*(object*)((char*)m_initVars + 0x3d4)) && TgtMgr_IsTargetInLockingRange(*(object*)((char*)m_initVars + 0x3d4))) {
                return;
            }
        }
    }
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_GetAction() == 0x2c) {
        return;
    }
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    void* geea = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGeeaManager();
    if (geea != 0) {
        if (fight != 0) {
            fight = 1;
        } else if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)geea, 0, 0)))->GeeaManager_IsFightingInProgress() != 0) {
            fight = 1;
        }
    }
    if (fight == 0 && *(unsigned long*)((char*)m_initVars + 0x3d4) == 0) {
        *(long*)((char*)m_initVars + 0x3cc) = 0;
        return;
    }
    if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0) {
        *(void**)((char*)m_initVars + 0x3c8) = OBJ_ObjRefGet_C((OBJ*)*(unsigned long*)((char*)m_initVars + 0x3d4));
    } else {
        *(void**)((char*)m_initVars + 0x3c8) = 0;
    }
    *(unsigned long*)((char*)m_initVars + 0x3d4) = 0;
    *(unsigned long*)((char*)m_initVars + 0x3d4) = *(unsigned long*)((char*)m_initVars + 0x3d8);
    *(unsigned long*)((char*)m_initVars + 0x3dc) = 0;
    if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0) {
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_PlayLockSound();
        SCR* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x3d4), lbl_1_bss_5A0);
        if (mod != 0) {
            ((RS2_Enemy_libs*)SCR_go_GetNativeObject(mod))->Enemy_ShowLifeBar(1);
            ((RS2_Enemy_libs*)SCR_go_GetNativeObject(mod))->Enemy_HudInformChangeEnemy();
        } else {
            SCR* gm = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x3d4), lbl_1_bss_5A4);
            if (gm != 0) {
                ((GEEA_Mover_libs*)SCR_go_GetNativeObject(gm))->Geea_ShowLifeBar(1);
                ((GEEA_Mover_libs*)SCR_go_GetNativeObject(gm))->Geea_HudInformChangeEnemy();
            }
        }
    }
}

// NONMATCHING: 96.2% register allocation of parameter pointer
// TgtMgr_StackLockedTarget__27RS2_Targetting_Manager_libsF6object
void RS2_Targetting_Manager_libs::TgtMgr_StackLockedTarget(object o) {
    SCR2CPP_Context ctx(m_scr);
    unsigned long h = *(unsigned long*)&o;
    if (h != 0 && *(unsigned long*)((char*)m_initVars + 0x3d4) != h) {
        if (TgtMgr_IsTargetActive(o)) {
            if (TgtMgr_IsTargetInTargettingRange(o)) {
                if (!TgtMgr_IsTargetDead(o)) {
                    if (TgtMgr_IsTargetVisible(o)) {
                        *(unsigned long*)((char*)m_initVars + 0x3dc) = h;
                    }
                }
            }
        }
    }
}

// NONMATCHING: 95.3% register allocation and temp order
// TgtMgr_EnterLockMode__27RS2_Targetting_Manager_libsFv
void RS2_Targetting_Manager_libs::TgtMgr_EnterLockMode() {
    SCR2CPP_Context ctx(m_scr);
    long parry = 0;
    void* geea = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGeeaManager();
    if (geea != 0) {
        object cp = *(object*)((char*)m_initVars + 0x3d4);
        parry = ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)geea, 0, 0)))->GeeaManager_IsTargetToParry(cp);
    }
    long r28 = 1;
    long r29 = 1;
    long r3f = (*(unsigned long*)((char*)m_initVars + 0x3d8) == 0 || *(unsigned long*)((char*)m_initVars + 0x3d8) == *(unsigned long*)((char*)m_initVars + 0x3d4)) ? 1 : 0;
    if (r3f == 0) {
        long r27 = 0;
        if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0) {
            object cp2 = *(object*)((char*)m_initVars + 0x3d4);
            if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsTargetToParry(cp2)) {
                r27 = 1;
            }
        }
        if (r27 == 0) {
            r28 = 0;
        }
    }
    if (r28 == 0) {
        long t = 0;
        if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0 && parry != 0) {
            t = 1;
        }
        if (t == 0) {
            r29 = 0;
        }
    }
    long old29 = r29;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    r29 = fight;
    bool toLockBody = false;
    if (old29 == 0) {
        if (fight == 0) {
            if (TgtMgr_IsPlayerDirTowardMe(*(object*)((char*)m_initVars + 0x3d8))) {
                toLockBody = true;
            }
        } else {
            toLockBody = true;
        }
    }
    if (!toLockBody) {
        if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_Get3CMode()) {
            goto L5AC;
        }
    }
    *(long*)((char*)m_initVars + 0x3cc) = 1;
    *(unsigned long*)((char*)m_initVars + 0x3d4) = *(unsigned long*)((char*)m_initVars + 0x3d8);
    {
        long cnt = 0;
        long off = 0;
        while (cnt < *(long*)((char*)m_initVars + 0x3bc)) {
            if (SCR_ObjRefResolve_C(*(unsigned long*)((char*)m_initVars + off + 0x74)) == *(unsigned long*)((char*)m_initVars + 0x3d4)) {
                *(long*)((char*)m_initVars + off + 0x8c) = 1;
                break;
            }
            cnt++;
            off += 0x1c;
        }
    }
    *(float*)((char*)m_initVars + 0x3fc) = -2.0f;
    if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0) {
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_PlayLockSound();
        SCR* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x3d4), lbl_1_bss_5A0);
        if (mod != 0) {
            ((RS2_Enemy_libs*)SCR_go_GetNativeObject(mod))->Enemy_HudInformChangeEnemy();
        } else {
            SCR* gm = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x3d4), lbl_1_bss_5A4);
            if (gm != 0) {
                ((GEEA_Mover_libs*)SCR_go_GetNativeObject(gm))->Geea_HudInformChangeEnemy();
            }
        }
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_InformPlayerLockEnemy(*(object*)((char*)m_initVars + 0x3d4));
    }
L5AC:
    if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0 && ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsTargetToParry(*(object*)((char*)m_initVars + 0x3d4))) {
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_NotifyOffscreenRelockSuccess();
        SCR* mod2 = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x3d4), lbl_1_bss_5A0);
        if (mod2 != 0) {
            OBJ* nat = SCR_go_GetNativeObject(mod2);
            typedef void (*VFn)(void*);
            ((VFn)(*(void**)((char*)*(void**)((char*)nat + 4) + 0x4d8)))(nat);
        }
    } else if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0 && parry != 0) {
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_NotifyOffscreenRelockSuccess();
    }
}

// NONMATCHING: 66.5% by-value vector params copied in callee; RayPlaneIntersection arg layout approximated
// TgtMgr_GetCursorProjection__27RS2_Targetting_Manager_libsFRlR6vector6vector6vector
void RS2_Targetting_Manager_libs::TgtMgr_GetCursorProjection(long& a, vector& b, vector c, vector d) {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x24), &pos);
    vector t = pos - c;
    vector n;
    MTH_VecNormalize_C(&t, &n);
    float dot = MTH_VecDotProduct_C(&n, &c);
    RayPlaneIntersection(m_scr, *(object*)&m_obj, a, b, n, d, pos, -dot);
}

// NONMATCHING: 52.1% approximate reconstruction; control flow, debug render and vector math not transcribed exactly
// TgtMgr_UpdatePointing__27RS2_Targetting_Manager_libsF6vector (returns object via hidden pointer)
object RS2_Targetting_Manager_libs::TgtMgr_UpdatePointing(vector v) {
    object result;
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_IsPointerValid() == 0) {
        result.m_handle = 0;
        return result;
    }
    vector zero(0.0f, 0.0f, 0.0f);
    *(float*)((char*)m_initVars + 0x1c) = -1.0f;
    vector pos;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x24), (MTH_tt_Vector3*)&pos);
    vector sight;
    OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x24), (MTH_tt_Vector3*)&sight);
    vector pointed;
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_ComputePointedDirection(&pointed, v);
    vector acc(0.0f, 0.0f, 0.0f);
    float sum = 0.0f;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    void* geea = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGeeaManager();
    if (geea != 0) {
        if (fight == 0) {
            if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)geea, 0, 0)))->GeeaManager_IsFightingInProgress() != 0) {
                fight = 1;
            }
        } else {
            fight = 1;
        }
    }
    long count = 0;
    long best = 0;
    long bestOff = 0;
    long off = 0;
    float bestDot = 0.0f;
    for (long i = 0; i < *(long*)((char*)m_initVars + 0x3bc); i++) {
        off = i * 0x1c;
        char* e = (char*)m_initVars + off;
        if (*(long*)(e + 0x84) == 0) {
            continue;
        }
        unsigned long hnd = *(unsigned long*)(e + 0x78);
        if (fight != 0 && *(long*)(e + 0x7c) == 0) {
            object cp = *(object*)(e + 0x78);
            if (OBJ_GetModifier(m_scr, *(object*)&m_obj, cp, lbl_1_bss_58C) == 0) {
                continue;
            }
        }
        hnd = *(unsigned long*)(e + 0x78);
        SCR* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)(e + 0x78), lbl_1_bss_584);
        vector look = ((RS2_Actor_libs*)SCR_go_GetNativeObject(mod))->Actor_GetLookAtPos();
        vector dir = look - pos;
        vector nd;
        MTH_VecNormalize_C(&dir, &nd);
        dir = nd;
        float dot = MTH_VecDotProduct_C(&sight, &dir);
        if (hnd == *(unsigned long*)((char*)m_initVars + 0x20)) {
            continue;
        }
        if (!(dot > 0.0f)) {
            continue;
        }
        vector center = ((RS2_Actor_libs*)SCR_go_GetNativeObject(mod))->Actor_GetPointingZoneCenter();
        long a = 0;
        vector bvec;
        TgtMgr_GetCursorProjection(a, bvec, center, pointed);
        if (a == 0) {
            continue;
        }
        float dist = MTH_VecDistance_C(&bvec, &center);
        float radius = ((RS2_Actor_libs*)SCR_go_GetNativeObject(mod))->Actor_GetPointingZoneRadius();
        if (dist < radius) {
            count++;
            sum += dot;
        }
        bestOff = off;
        best = (long)hnd;
    }
    result.m_handle = (void*)best;
    return result;
}

// Init__27RS2_Targetting_Manager_libsFP3SCR
void RS2_Targetting_Manager_libs::Init(SCR* scr) {
    m_r14 = TargetMgr_Public_Init(scr);
    m_r18 = TargetMgr_Functions_Init(scr);
    m_r1C = TargetMgr_UpdateFunctions_Init(scr);
    m_r20 = TargetMgr_LockFunctions_Init(scr);
}

// TargetMgr_UpdateFunctions_Init__27RS2_Targetting_Manager_libsFP3SCR
long RS2_Targetting_Manager_libs::TargetMgr_UpdateFunctions_Init(SCR* scr) {
    return 0;
}

// TargetMgr_LockFunctions_Init__27RS2_Targetting_Manager_libsFP3SCR
long RS2_Targetting_Manager_libs::TargetMgr_LockFunctions_Init(SCR* scr) {
    return 0;
}

// StaticInit__27RS2_Targetting_Manager_libsFv
void RS2_Targetting_Manager_libs::StaticInit() {
    TargetMgr_Public_StaticInit();
    TargetMgr_Functions_StaticInit();
    TargetMgr_UpdateFunctions_StaticInit();
    TargetMgr_LockFunctions_StaticInit();
}

// NONMATCHING: 82.9% constant lis/addi scheduling differs
// TargetMgr_UpdateFunctions_StaticInit__27RS2_Targetting_Manager_libsFv
#pragma push
#pragma opt_propagation off
void RS2_Targetting_Manager_libs::TargetMgr_UpdateFunctions_StaticInit() {
    TgtMgrStatics580* st = &lbl_1_bss_580;
    st->k18 = 0x1d300e67;
    st->k14 = 0x7e305fea;
    st->k10 = 0x10000119;
    st->kC = 0xa930001a;
    st->k8 = 0x1d300cca;
    st->k4 = 0x073001d0;
    st->k0 = 0x0e304b09;
}
#pragma pop

// TargetMgr_LockFunctions_StaticInit__27RS2_Targetting_Manager_libsFv
void RS2_Targetting_Manager_libs::TargetMgr_LockFunctions_StaticInit() {
    lbl_1_bss_5A4 = 0xa930001a;
    lbl_1_bss_5A0 = 0x100004cd;
}
