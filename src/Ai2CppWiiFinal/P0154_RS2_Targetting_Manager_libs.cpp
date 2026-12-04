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
    vector PC_ComputePointedDirection(vector v);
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

#define TM_VF4(p) virtual void p##a(); virtual void p##b(); virtual void p##c(); virtual void p##d();
#define TM_VF16(p) TM_VF4(p##a) TM_VF4(p##b) TM_VF4(p##c) TM_VF4(p##d)
#define TM_VF64(p) TM_VF16(p##a) TM_VF16(p##b) TM_VF16(p##c) TM_VF16(p##d)
// dummy native view of RS2_Enemy_libs: 308 filler virtuals put Enemy_NotifyOffscreenRelockSuccess at vtable +0x4d8
class TM_EnemyNative : public virtual SCR2CPP_Root { public: TM_VF64(a) TM_VF64(b) TM_VF64(c) TM_VF64(d) TM_VF16(e) TM_VF16(f) TM_VF16(g) TM_VF4(h) virtual void Enemy_NotifyOffscreenRelockSuccess(); };
class GEEA_Mover_libs {
public:
    void Geea_ShowLifeBar(long v);
    void Geea_HudInformChangeEnemy();
};

class RS2_Pawn_Player_libs {
public:
    vector PawnPlr_GetOldPos();
    vector PawnPlr_GetCurPos();
    object PawnPlr_GetGeeaManager();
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

inline vector NormalizedOf(vector& a) { vector r; MTH_VecNormalize_C(&a, &r); return r; }

// TgtMgr_IsTargetInFrustrum__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetInFrustrum(object o) {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    vector sight;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x24), &pos);
    OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x24), &sight);
    vector d = ((RS2_Actor_libs*)SCR_go_GetNativeObject(OBJ_GetModifier(m_scr, *(object*)&m_obj, o, lbl_1_bss_584)))->Actor_GetLookAtPos() - pos;
    if (MTH_VecNull_C(&d)) {
        return 0;
    }
    d = NormalizedOf(d);
    float dot = MTH_VecDotProduct_C(&d, &sight);
    if (dot < *(float*)((char*)m_vars + 0x8)) {
        return 0;
    }
    return 1;
}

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
    v = NormalizedOf(v);
    d = NormalizedOf(d);
    float dot = MTH_VecDotProduct_C(&v, &d);
    if (dot < 0.98f) {
        return 0;
    }
    return 1;
}

// TgtMgr_IsTargetVisible__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetVisible(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Actor_libs*)SCR_go_GetNativeObject(OBJ_GetModifier(m_scr, *(object*)&m_obj, o, lbl_1_bss_584)))->Actor_IsPlayerDetected() == 0) {
        return 0;
    }
    return 1;
}

// TgtMgr_IsTargetInTargettingRange__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetInTargettingRange(object o) {
    SCR2CPP_Context ctx(m_scr);
    float* vars = (float*)m_vars;
    float sq = OBJ_SqrDist_C(*(OBJ**)((char*)m_initVars + 0x20), *(OBJ**)&o);
    return sq < vars[0] * vars[0];
}

// TgtMgr_IsTargetInLockingRange__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetInLockingRange(object o) {
    SCR2CPP_Context ctx(m_scr);
    float* vars = (float*)m_vars;
    float sq = OBJ_SqrDist_C(*(OBJ**)((char*)m_initVars + 0x20), *(OBJ**)&o);
    float r = vars[1];
    if (sq < r * r) {
        return 1;
    }
    return 0;
}

// TgtMgr_IsTargetDead__27RS2_Targetting_Manager_libsF6object
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetDead(object o) {
    SCR2CPP_Context ctx(m_scr);
    SCR* n = OBJ_GetModifier(m_scr, *(object*)&m_obj, o, lbl_1_bss_584);
    if (((RS2_Actor_libs*)SCR_go_GetNativeObject(n))->Actor_IsDead() != 0) {
        float tod = ((RS2_Actor_libs*)SCR_go_GetNativeObject(n))->Actor_GetTimeOfDeath();
        float elapsed = TIME_Get_C() - tod;
        float lat = ((RS2_Actor_libs*)SCR_go_GetNativeObject(n))->Actor_GetDeathLatency();
        if (elapsed >= lat) {
            return 1;
        }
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
    OBJ* me;
    unsigned long h = *(unsigned long*)&o;
    float range;
    float d;
    if (*(unsigned long*)((char*)m_initVars + 0x3e0) == h) goto ME;
    if (flag == 0) goto RET0;
ME:
    me = *(OBJ**)((char*)m_initVars + 0x20);
    range = ((RS2_Actor_libs*)SCR_go_GetNativeObject(n))->Actor_GetAutoLockingRange();
    d = OBJ_Dist_C(me, (OBJ*)h);
    if (d < range) {
        return 1;
    }
RET0:
    return 0;
}

// TgtMgr_LockTargetForced__27RS2_Targetting_Manager_libsF6object
void RS2_Targetting_Manager_libs::TgtMgr_LockTargetForced(const object o) {
    SCR2CPP_Context ctx(m_scr);
    SCR* gm;
    if (*(unsigned long*)&o != 0 && *(unsigned long*)((char*)m_initVars + 0x3d4) != *(unsigned long*)&o) {
        if (TgtMgr_IsTargetActive(o)) {
            if (TgtMgr_IsTargetInTargettingRange(o)) {
                if (!TgtMgr_IsTargetDead(o)) {
                    if (TgtMgr_IsTargetVisible(o)) {
                        *(long*)((char*)m_initVars + 0x3cc) = 1;
                        *(unsigned long*)((char*)m_initVars + 0x3d4) = *(unsigned long*)&o;
                        for (long i = 0; i < *(long*)((char*)m_initVars + 0x3bc); i++) {
                            unsigned long r = SCR_ObjRefResolve_C(*(unsigned long*)((char*)m_initVars + i * 0x1c + 0x74));
                            if (r == *(unsigned long*)((char*)m_initVars + 0x3d4)) {
                                *(long*)((char*)m_initVars + i * 0x1c + 0x8c) = 1;
                                break;
                            }
                        }
                        if (*(unsigned long*)((char*)m_initVars + 0x3d4) == *(unsigned long*)((char*)m_initVars + 0x3dc)) {
                            *(unsigned long*)((char*)m_initVars + 0x3dc) = 0;
                        }
                        if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0) {
                            ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_PlayLockSound();
                            SCR* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x3d4), lbl_1_bss_5A0);
                            if (mod != 0) {
                                ((RS2_Enemy_libs*)SCR_go_GetNativeObject(mod))->Enemy_ShowLifeBar(1);
                                ((RS2_Enemy_libs*)SCR_go_GetNativeObject(mod))->Enemy_HudInformChangeEnemy();
                            } else {
                                gm = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x3d4), lbl_1_bss_5A4);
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
}

// TgtMgr_UpdateLock__27RS2_Targetting_Manager_libsFv
void RS2_Targetting_Manager_libs::TgtMgr_UpdateLock() {
    SCR2CPP_Context ctx(m_scr);
    SCR* gm;
    long fight;
    if (*(long*)((char*)m_initVars + 0x3cc) == 0) {
        goto END;
    }
    if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0) {
        if (TgtMgr_IsTargetActive(*(object*)((char*)m_initVars + 0x3d4)) && !TgtMgr_IsTargetDead(*(object*)((char*)m_initVars + 0x3d4)) && TgtMgr_IsTargetInLockingRange(*(object*)((char*)m_initVars + 0x3d4))) {
            goto END;
        }
    }
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_GetAction() == 0x2c) {
        return;
    }
    fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    {
        object geea = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGeeaManager();
        if (*(void**)&geea != 0) {
            fight = fight != 0 || ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(void**)&geea, 0, 0)))->GeeaManager_IsFightingInProgress() != 0;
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
            gm = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x3d4), lbl_1_bss_5A4);
            if (gm != 0) {
                ((GEEA_Mover_libs*)SCR_go_GetNativeObject(gm))->Geea_ShowLifeBar(1);
                ((GEEA_Mover_libs*)SCR_go_GetNativeObject(gm))->Geea_HudInformChangeEnemy();
            }
        }
    }
END:
    ;
}

// TgtMgr_StackLockedTarget__27RS2_Targetting_Manager_libsF6object
void RS2_Targetting_Manager_libs::TgtMgr_StackLockedTarget(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (*(unsigned long*)&o != 0 && *(unsigned long*)((char*)m_initVars + 0x3d4) != *(unsigned long*)&o) {
        if (TgtMgr_IsTargetActive(o)) {
            if (TgtMgr_IsTargetInTargettingRange(o)) {
                if (!TgtMgr_IsTargetDead(o)) {
                    if (TgtMgr_IsTargetVisible(o)) {
                        *(unsigned long*)((char*)m_initVars + 0x3dc) = *(unsigned long*)&o;
                    }
                }
            }
        }
    }
}

// TgtMgr_EnterLockMode__27RS2_Targetting_Manager_libsFv
void RS2_Targetting_Manager_libs::TgtMgr_EnterLockMode() {
    SCR2CPP_Context ctx(m_scr);
    long parry;
    object geea = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGeeaManager();
    parry = 0;
    if (*(void**)&geea != 0) {
        object cp = *(object*)((char*)m_initVars + 0x3d4);
        parry = ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(void**)&geea, 0, 0)))->GeeaManager_IsTargetToParry(cp);
    }
    long r29 = 1;
    long r28 = 1;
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
    r29 = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    if (old29 == 0 && ((r29 == 0 && TgtMgr_IsPlayerDirTowardMe(*(object*)((char*)m_initVars + 0x3d8))) || r29 != 0)) {
        goto LOCK;
    }
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_Get3CMode()) {
        goto L5AC;
    }
LOCK:
    *(long*)((char*)m_initVars + 0x3cc) = 1;
    *(unsigned long*)((char*)m_initVars + 0x3d4) = *(unsigned long*)((char*)m_initVars + 0x3d8);
    for (long cnt = 0; cnt < *(long*)((char*)m_initVars + 0x3bc); cnt++) {
        unsigned long r = SCR_ObjRefResolve_C(*(unsigned long*)((char*)m_initVars + cnt * 0x1c + 0x74));
        if (r == *(unsigned long*)((char*)m_initVars + 0x3d4)) {
            *(long*)((char*)m_initVars + cnt * 0x1c + 0x8c) = 1;
            break;
        }
    }
    *(float*)((char*)m_initVars + 0x3fc) = 1.5f;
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
    }
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_InformPlayerLockEnemy(*(object*)((char*)m_initVars + 0x3d4));
L5AC:
    if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0 && ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsTargetToParry(*(object*)((char*)m_initVars + 0x3d4))) {
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_NotifyOffscreenRelockSuccess();
        SCR* mod2 = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x3d4), lbl_1_bss_5A0);
        if (mod2 != 0) {
            ((TM_EnemyNative*)SCR_go_GetNativeObject(mod2))->Enemy_NotifyOffscreenRelockSuccess();
        }
    } else if (*(unsigned long*)((char*)m_initVars + 0x3d4) != 0 && parry != 0) {
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_NotifyOffscreenRelockSuccess();
    }
}

// TgtMgr_GetCursorProjection__27RS2_Targetting_Manager_libsFRlR6vector6vector6vector
void RS2_Targetting_Manager_libs::TgtMgr_GetCursorProjection(long& a, vector& b, vector c, const vector d) {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x24), &pos);
    vector n;
    MTH_VecNormalize_C(&(pos - c), &n);
    float dot = MTH_VecDotProduct_C(&n, &c);
    RayPlaneIntersection(m_scr, *(object*)&m_obj, a, b, pos, d, n, -dot);
}

struct MTH_tt_Curve;
unsigned long COLOR_SetRGBA_C(long r, long g, long b, long a);
void DBG_RenderCircle_C(SCR* scr, MTH_tt_Vector3* c, MTH_tt_Vector3* n, float r, unsigned long col);
void MTH_VecGlobalToLocal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void CAM_View3Dto2D_C(long cam, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
float MTH_FloatCurve_C(MTH_tt_Curve* c, float t);
inline vector UP_Normed(vector& a) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&r); return r; }
inline vector UP_G2L(OBJ* o, vector& a) { vector r; MTH_VecGlobalToLocal_C(o, (MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&r); return r; }
inline __attribute__((always_inline)) vector UP_Add(const vector& a, const vector& b) { return vector(a.x + b.x, a.y + b.y, a.z + b.z); }
struct UP_Obj : object { UP_Obj(unsigned long h) { m_handle = (void*)h; } };
#define UP_REC(i, off) (*(long*)((char*)m_initVars + (i) * 0x1c + (off)))

// Pointing: picks the closest (in 2D screen distance) target whose pointing zone contains the cursor, and
// accumulates a weighted cursor attraction toward the targets flagged as attracting (bit 0 of +0x80).
// NONMATCHING: 99.5% register allocation only (best/handle GPRs, weight/length FPRs); logic verified vs asm
// TgtMgr_UpdatePointing__27RS2_Targetting_Manager_libsF6vector (returns object via hidden pointer)
object RS2_Targetting_Manager_libs::TgtMgr_UpdatePointing(vector v) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_IsPointerValid() == 0) {
        return UP_Obj(0);
    }
    vector zero(0.0f, 0.0f, 0.0f);
    *(float*)((char*)m_initVars + 0x1c) = -1.0f;
    float bestDist = 100.0f;
    unsigned long best = 0;
    vector pos;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x24), (MTH_tt_Vector3*)&pos);
    vector sight;
    OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x24), (MTH_tt_Vector3*)&sight);
    vector pointed = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_ComputePointedDirection(v);
    vector acc(0.0f, 0.0f, 0.0f);
    float sumW = 0.0f;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    object geea = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGeeaManager();
    if (geea.m_handle != 0) {
        fight = fight || ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)geea.m_handle, 0, 0)))->GeeaManager_IsFightingInProgress();
    }
    long attracted = 0;
    for (long i = 0; i < *(long*)((char*)m_initVars + 0x3bc); i++) {
        if (UP_REC(i, 0x84) == 0) {
            continue;
        }
        if (fight != 0 && UP_REC(i, 0x7c) == 0) {
            if (OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)&UP_REC(i, 0x78), lbl_1_bss_58C) == 0) {
                continue;
            }
        }
        unsigned long h = UP_REC(i, 0x78);
        SCR* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)&h, lbl_1_bss_584);
        vector dir = ((RS2_Actor_libs*)SCR_go_GetNativeObject(mod))->Actor_GetLookAtPos() - pos;
        dir = UP_Normed(dir);
        float dot = MTH_VecDotProduct_C((MTH_tt_Vector3*)&sight, (MTH_tt_Vector3*)&dir);
        if (h == *(unsigned long*)((char*)m_initVars + 0x20)) {
            continue;
        }
        if (!(dot > 0.0f)) {
            continue;
        }
        vector center = ((RS2_Actor_libs*)SCR_go_GetNativeObject(mod))->Actor_GetPointingZoneCenter();
        long hit;
        vector proj;
        TgtMgr_GetCursorProjection(hit, proj, center, pointed);
        if (hit == 0) {
            continue;
        }
        float dist = MTH_VecDistance_C((MTH_tt_Vector3*)&proj, (MTH_tt_Vector3*)&center);
        float w = ((RS2_Actor_libs*)SCR_go_GetNativeObject(mod))->Actor_GetPointingZoneRadius();
        if (*(long*)((char*)m_vars + 0x14) != 0) {
            vector nrm;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&(pos - center), (MTH_tt_Vector3*)&nrm);
            DBG_RenderCircle_C(m_scr, (MTH_tt_Vector3*)&center, (MTH_tt_Vector3*)&nrm, w, COLOR_SetRGBA_C(0x7f, 0, 0, 0));
        }
        proj.x -= center.x;
        proj.y -= center.y;
        proj.z -= center.z;
        proj = UP_G2L((OBJ*)h, proj);
        if (!(dist <= w)) {
            continue;
        }
        w = 1.0f - dist / w;
        vector scr2d;
        CAM_View3Dto2D_C(0, (MTH_tt_Vector3*)&center, (MTH_tt_Vector3*)&scr2d);
        scr2d.z = 0.0f;
        vector d2 = v - scr2d;
        dist = MTH_VecNorm_C((MTH_tt_Vector3*)&d2);
        if (UP_REC(i, 0x80) & 1) {
            float k = MTH_FloatCurve_C(*(MTH_tt_Curve**)((char*)m_initVars + 0x400), 1.0f - w) - (1.0f - w);
            k *= ((RS2_Actor_libs*)SCR_go_GetNativeObject(mod))->Actor_GetCursorAttractionPower();
            k += 1.0f - w;
            vector off = d2 * (k / (1.0f - w));
            vector* t = &((UP_Add(scr2d, off) - v) * w);
            acc.x += t->x;
            acc.y += t->y;
            acc.z += t->z;
            sumW += w;
            attracted = 1;
        }
        if (dist < bestDist) {
            bestDist = dist;
            best = h;
            if ((UP_REC(i, 0x80) & 1) && UP_REC(i, 0x7c) != 0) {
                *(float*)((char*)m_initVars + 0x1c) = w;
            }
        }
    }
    if (attracted != 0) {
        acc.x /= sumW;
        acc.y /= sumW;
        acc.z = 0.0f;
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_ApplyPointerAttraction(acc);
    }
    return UP_Obj(best);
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
