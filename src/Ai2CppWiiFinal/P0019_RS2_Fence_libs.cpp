#include "ai2cpp/interfaces.h"

#include "ai2cpp/damage.h"
#include "ai2cpp/vector_ops.h"
struct MDF;
struct SCR_tt_Function_;
struct TBO;
struct ACT;
class RS2_FenceUP_libs;
class RS2_SfxManager_libs;
class RS2_SliceVolumeManager_libs;
class RS2_Targetting_Manager_libs;

class RS2_FenceUP_libs {
public:
    void FenceUP_Explode();
    void FenceUP_Init(object a, object b, object c);
    void FenceUP_Reinit();
    void FenceUP_Launch(float a, float b, float c, float d, long e, long f, long g);
};

class RS2_SfxManager_libs {
public:
    void SfxManager_Fx_Fire_AtFather(object a, long b, object c, object d);
    long SfxManager_Fx_GetImpactSfxType(long a, long b);
    void SfxManager_Fx_Launch(object a, long b, object c, long d, object e, vector f, vector g, vector h, vector i, long j, float k, float l, long m);
};

class RS2_SliceVolumeManager_libs {
public:
    void SliceVolumeManager_Unregister(long a);
    void SliceVolumeManager_FakeIsDestroyed(object o);
};

class RS2_Targetting_Manager_libs {
public:
    void TgtMgr_AddTarget(object a, long b);
    void TgtMgr_RemoveTarget(object a);
};

object lbl_1_bss_94;  // constructed by this unit's static initializer (fn_1_19050)
#define lbl_1_bss_94 (*(OBJ**)&lbl_1_bss_94)
extern SCR_tt_Function_* lbl_1_bss_8C;
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void COB_SetRaycastSensitive_C(MDF* m, long a, long b);
void MDF_IDSet_C(MDF* m, long a);
object lbl_1_bss_98;  // constructed by this unit's static initializer (fn_1_19050)
#define lbl_1_bss_98 (*(OBJ**)&lbl_1_bss_98)
long OBJ_IsDying_C(OBJ* o);
float OBJ_Dist_C(OBJ* a, OBJ* b);
void OBJ_ControlRenderSet_C(OBJ* o, long a);
class RS2_Pawn_Player_libs {
public:
    void* PawnPlr_GetController();
    float PawnPlr_GetAttackID();
    void PawnPlayer_SwitchSnapTarget(object o);
};
class RS2_PlayerController_libs {
public:
    MDF* PC_GetCamera();
};
OBJ* MDF_OwnerGet_C(MDF* m);
void TBL_SetShapeOneBone_C(TBO* t, long a, long b, long c);
void ACT_CurSet_C(ACT* a, long b, long c);

#define IV(T, off) (*(T*)((char*)m_initVars + (off)))
#define VARS_F(off) (*(float*)((char*)m_vars + (off)))
#define DCL(off) (*(long*)((char*)&ctx + (off)))
#define DCF(off) (*(float*)((char*)&ctx + (off)))
#define IVIDX(off) (*(long*)((char*)m_initVars + IV(long, 0x120) * 4 + (off)))
struct SNK;
struct SCR_tt_Function_;
struct ViD_tt_Stock_;

OBJ* OBJ_MDFGet_C(OBJ* obj, long a, long b);
void VIS_DrawMaskSet_C(VIS* vis, long a, long b);
void MATANIM_SetInt_C(long a, long b, long c, long d);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
void MTH_VecLocalToGlobal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
inline vector FPosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector FBankOf(OBJ* o) { vector r; OBJ_BankingGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector FSightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline void FSightSet(OBJ* o, const vector& s, const vector& b) { OBJ_SightSet_C(o, (MTH_tt_Vector3*)&s, (MTH_tt_Vector3*)&b); }
inline void FPosSet(OBJ* o, const vector& p) { OBJ_PosSet_C(o, (MTH_tt_Vector3*)&p); }
inline vector FNormed(const vector& a) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&r); return r; }
inline vector FLocalToGlobal(OBJ* o, void* l) { vector r; MTH_VecLocalToGlobal_C(o, (MTH_tt_Vector3*)l, (MTH_tt_Vector3*)&r); return r; }
float MTH_FloatATan2_C(float a, float b);
float MTH_FloatAbs_C(float a);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_RotateLocalY_C(OBJ* o, float f);
OBJ* SCR_MainActorGet_C(long a);
long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
OBJ* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void SND_Play_C(SNK* snk, long a, OBJ* o, long b);
void MDF_ControlApplySet_C(MDF* m, long a);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
long OBJ_IsDying_C(OBJ* o);
long LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);

// Fence_Base_StaticInit writes its table here (9 words, keys resolved at static init).
extern long lbl_1_bss_88[];

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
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
    char pad0C[0x24 - 0x0C];
};

class RS2_Actor : public RS2_Actor_libs {
public:
    void* m_vars;        // 0x24
    void* m_initVars;    // 0x28
    void* m_staticVars;  // 0x2C
    RS2_Actor(SCR* scr);
    virtual ~RS2_Actor();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

class RS2_Fence_libs : public RS2_Actor {
public:
    void* m_vars;        // 0x30
    void* m_initVars;    // 0x34
    void* m_staticVars;  // 0x38
    long m_baseInit;     // 0x3C
    long m_publicInit;   // 0x40
    RS2_Fence_libs(SCR* scr);
    virtual ~RS2_Fence_libs();
    virtual void Actor_TakeDamage(S_DamageContext ctx);
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    void Fence_Reinit(vector pos, vector sight);
    void Fence_Explode();
    void Fence_Shake();
    void Fence_Sfx_Hit();
    void Fence_Anim_InitMat();
    void Fence_PlayAnim_NormalFall();
    void Fence_PlayAnim_SideFall();
    long Fence_HCutGet(float f);
    long Fence_VCutGet(float f);
    long Fence_WCutGet(float f);
    long Fence_FCutGet(float f);
    long Fence_DestroyUnregister(ViD_tt_Stock_& stk);
    void Fence_UpdateTargetting();
    static long TRIGGER_Fence_DestroyUnregister(void* self, ViD_tt_Stock_& stk);
    static void Fence_Base_StaticInit();
    long Fence_Base_Init(SCR* scr);
    static void Fence_Public_StaticInit();
    long Fence_Public_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// ---- Functions ----

RS2_Fence_libs::RS2_Fence_libs(SCR* scr) : RS2_Actor(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_baseInit = Fence_Base_Init(scr);
    m_publicInit = Fence_Public_Init(scr);
}

RS2_Fence_libs::~RS2_Fence_libs() {}

void RS2_Fence_libs::StaticInit() {
    Fence_Base_StaticInit();
    Fence_Public_StaticInit();
}

void RS2_Fence_libs::Init(SCR* scr) {
    m_baseInit = Fence_Base_Init(scr);
    m_publicInit = Fence_Public_Init(scr);
}

vector RS2_Fence_libs::Actor_GetLookAtPos() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    vector local;
    MTH_VecLocalToGlobal_C(m_obj, (MTH_tt_Vector3*)((char*)m_initVars + 0x64), (MTH_tt_Vector3*)&local);
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    return pos + local;
}

vector RS2_Fence_libs::Actor_GetPointingZoneCenter() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    vector local;
    MTH_VecLocalToGlobal_C(m_obj, (MTH_tt_Vector3*)((char*)m_initVars + 0x64), (MTH_tt_Vector3*)&local);
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    return pos + local;
}

vector RS2_Fence_libs::Actor_GetTargettingFeedbackCenter() {
    SCR2CPP_Context ctx(m_scr);
    vector dir = FNormed(FPosOf(SCR_MainActorGet_C(0)) - FPosOf(m_obj)) * 0.25f;
    dir.z = 0.25f;
    return (FPosOf(m_obj) + FLocalToGlobal(m_obj, (char*)m_initVars + 0x64)) + dir;
}

long RS2_Fence_libs::Actor_CanFeedbackTargetting() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

float RS2_Fence_libs::Actor_GetSnapDistance() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0x60);
}

float RS2_Fence_libs::Actor_GetColDistance() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0x88);
}

float RS2_Fence_libs::Actor_GetAutoLockingRange() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0x84);
}

float RS2_Fence_libs::Actor_GetPointingZoneRadius() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0x80);
}

float RS2_Fence_libs::Actor_GetCursorAttractionPower() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0x7c);
}

void RS2_Fence_libs::Fence_Anim_InitMat() {
    SCR2CPP_Context ctx(m_scr);
}

long RS2_Fence_libs::TRIGGER_Fence_DestroyUnregister(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Fence_libs*)self)->Fence_DestroyUnregister(stk);
}

long RS2_Fence_libs::Fence_Base_Init(SCR* scr) {
    return 0;
}

long RS2_Fence_libs::Fence_Public_Init(SCR* scr) {
    return 0;
}

void RS2_Fence_libs::Fence_Public_StaticInit() {}

// NONMATCHING: 81% register allocation of the table base and key constant
#pragma push
#pragma opt_propagation off
void RS2_Fence_libs::Fence_Base_StaticInit() {
    unsigned long hi = 0x1d300000;
    long* p = lbl_1_bss_88;
    p[8] = LOA_pt_KeySearchRealAddress(hi + 0x1615, 0);
    p[7] = LOA_pt_KeySearchRealAddress(hi + 0x13f2, 0);
    p[6] = LOA_pt_KeySearchRealAddress(hi + 0x1203, 0);
    p[5] = LOA_pt_KeySearchRealAddress(hi + 0x1986, 0);
    p[4] = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
    p[3] = LOA_pt_KeySearchRealAddress(hi + 0x1111, 0);
    p[2] = LOA_pt_KeySearchRealAddress(hi + 0x0ceb, 0);
    p[1] = LOA_pt_KeySearchRealAddress(hi + 0x147e, 0);
    p[0] = LOA_pt_KeySearchRealAddress(hi + 0x0e55, 0);
}
#pragma pop

void RS2_Fence_libs::Fence_Explode() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(long, 0x11c)))->FenceUP_Explode();
    VIS_DrawMaskSet_C((VIS*)OBJ_MDFGet_C(m_obj, 3, IV(long, 0x120)), 0, 1);
    object oC;
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
        ->SfxManager_Fx_Fire_AtFather(ObjMe(), 0x50010, oC, *(object*)((char*)m_initVars + 0x34));
    OBJ* snd = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (snd != 0) {
        SND_Play_C((SNK*)snd, IV(long, 0x4c), (OBJ*)SCR_ObjMe_C(), 0);
    }
    OBJ* mdf = OBJ_MDFGet_C(m_obj, 0x14, 0);
    if (mdf != 0) {
        MDF_ControlApplySet_C((MDF*)mdf, 0);
    }
    IV(long, 0x114) = 1;
}

void RS2_Fence_libs::Fence_Shake() {
    SCR2CPP_Context ctx(m_scr);
    if (IV(long, 0x40) != 0) {
      long h = IV(long, 0x34);
      if (h != 0) {
        object oC;
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
            ->SfxManager_Fx_Fire_AtFather(ObjMe(), IV(long, 0x40), oC, *(object*)((char*)m_initVars + 0x34));
      }
    }
    OBJ* snd = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (snd != 0) {
        SND_Play_C((SNK*)snd, IV(long, 0x48), (OBJ*)SCR_ObjMe_C(), 0);
    }
    if (IV(long, 0x18) != 3) {
        IV(float, 0x1ac) = 1.8f;
        SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_88[0]);
    }
}

long RS2_Fence_libs::Fence_DestroyUnregister(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (OBJ_IsDying_C(lbl_1_bss_94) == 0) {
        OBJ* m = OBJ_MDFGet_C(lbl_1_bss_94, 0, 0);
        if (m != 0) {
            ((RS2_SliceVolumeManager_libs*)SCR_go_GetNativeObject((SCR*)m))->SliceVolumeManager_Unregister(IV(long, 0x20));
        }
    }
    return 1;
}

void RS2_Fence_libs::Fence_UpdateTargetting() {
    SCR2CPP_Context ctx(m_scr);
    if (IV(long, 0x58) == 0) {
        if (IV(long, 0x54) != 0) {
            object o10;
            o10.m_handle = (void*)SCR_ObjMe_C();
            ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))->TgtMgr_RemoveTarget(o10);
            IV(long, 0x54) = 0;
        }
        return;
    } else {
        float dist = OBJ_Dist_C(m_obj, lbl_1_bss_98);
        if (IV(long, 0x54) == 0 && dist < IV(float, 0x5c)) {
            object oc;
            oc.m_handle = (void*)SCR_ObjMe_C();
            ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))->TgtMgr_AddTarget(oc, IV(long, 0x58));
            IV(long, 0x54) = 1;
        } else if (IV(long, 0x54) != 0 && dist > IV(float, 0x5c)) {
            object o8;
            o8.m_handle = (void*)SCR_ObjMe_C();
            ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))->TgtMgr_RemoveTarget(o8);
            IV(long, 0x54) = 0;
        }
    }
}

long RS2_Fence_libs::Fence_HCutGet(float f) {
    SCR2CPP_Context ctx(m_scr);
    if (f < 0.130899578332901f) return 1;
    if (f < 0.3926987648010254f) return 12;
    if (f < 0.6544979214668274f) return 11;
    if (f < 2.4870948791503906f) return 10;
    if (f < 2.748893976211548f) return 9;
    if (f < 3.010693073272705f) return 8;
    return 7;
}

long RS2_Fence_libs::Fence_VCutGet(float f) {
    SCR2CPP_Context ctx(m_scr);
    if (f < 0.6981316804885864f) return 1;
    if (f < 0.9599310755729675f) return 12;
    if (f < 1.3962633609771729f) return 11;
    if (f < 1.7453293800354004f) return 10;
    if (f < 2.181661605834961f) return 9;
    if (f < 2.4434609413146973f) return 8;
    return 7;
}

long RS2_Fence_libs::Fence_WCutGet(float f) {
    SCR2CPP_Context ctx(m_scr);
    if (f < 0.23999999463558197f) return 1;
    if (f < 1.100000023841858f) return 12;
    if (f < 2.041592597961426f) return 10;
    if (f < 2.90159273147583f) return 8;
    return 7;
}

long RS2_Fence_libs::Fence_FCutGet(float f) {
    SCR2CPP_Context ctx(m_scr);
    if (f < 0.23999999463558197f) return 1;
    if (f < 1.100000023841858f) return 12;
    if (f < 2.041592597961426f) return 10;
    if (f < 2.90159273147583f) return 8;
    return 7;
}


void RS2_Fence_libs::Fence_PlayAnim_SideFall() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    vector sight;
    vector bank;
    OBJ_ControlRenderSet_C((OBJ*)IV(long, 0x24), 1);
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    OBJ_PosSet_C((OBJ*)IV(long, 0x24), (MTH_tt_Vector3*)&pos);
    OBJ_BankingGet_C(m_obj, (MTH_tt_Vector3*)&bank);
    OBJ_SightGet_C(m_obj, (MTH_tt_Vector3*)&sight);
    OBJ_SightSet_C((OBJ*)IV(long, 0x24), (MTH_tt_Vector3*)&sight, (MTH_tt_Vector3*)&bank);
    TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 2, 4, 4);
    TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 4, 5, 4);
    TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 5, 2, 4);
    TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 3, 3, 4);
    TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 6, 6, 4);
    if (*(float*)((char*)m_vars + 4) > 0.0f) {
        ACT_CurSet_C((ACT*)IV(long, 0x28), 1, 1);
    } else {
        ACT_CurSet_C((ACT*)IV(long, 0x28), 0, 1);
    }
}

void RS2_Fence_libs::Fence_PlayAnim_NormalFall() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    vector sight;
    vector bank;
    OBJ_ControlRenderSet_C((OBJ*)IV(long, 0x24), 1);
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pos);
    OBJ_PosSet_C((OBJ*)IV(long, 0x24), (MTH_tt_Vector3*)&pos);
    OBJ_BankingGet_C(m_obj, (MTH_tt_Vector3*)&bank);
    OBJ_SightGet_C(m_obj, (MTH_tt_Vector3*)&sight);
    OBJ_SightSet_C((OBJ*)IV(long, 0x24), (MTH_tt_Vector3*)&sight, (MTH_tt_Vector3*)&bank);
    switch (IV(long, 0x120)) {
    case 1:
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 2, 4, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 4, 5, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 5, 2, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 3, 3, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 6, 6, 4);
        break;
    case 2:
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 2, 9, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 4, 10, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 5, 7, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 3, 8, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 6, 11, 4);
        break;
    case 3:
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 2, 13, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 4, 14, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 5, 12, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 3, 15, 4);
        TBL_SetShapeOneBone_C((TBO*)IV(long, 0x2c), 6, 16, 4);
        break;
    }
    if (*(float*)((char*)m_vars + 4) > 0.0f) {
        ACT_CurSet_C((ACT*)IV(long, 0x28), 2, 1);
    } else {
        ACT_CurSet_C((ACT*)IV(long, 0x28), 3, 1);
    }
}

void RS2_Fence_libs::Fence_Sfx_Hit() {
    SCR2CPP_Context ctx(m_scr);
    vector va8;
    vector v9c;
    vector pos;
    OBJ_PosGet_C(MDF_OwnerGet_C(((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0)))->PawnPlr_GetController()))->PC_GetCamera()), (MTH_tt_Vector3*)&pos);
    long type = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_GetImpactSfxType(IV(long, 0x94), 3);
    if (IV(long, 0x94) == 2) {
        va8 = *(vector*)((char*)m_initVars + 0xcc);
        vector v84;
        vector v78 = pos - *(vector*)((char*)m_initVars + 0xcc);
        MTH_VecNormalize_C((MTH_tt_Vector3*)&v78, (MTH_tt_Vector3*)&v84);
        v9c = v84;
        object o18;
        object o1c;
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
            ->SfxManager_Fx_Launch(ObjMe(), type, o1c, -1, o18, va8, v9c, -vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, 1.0f, 0);
    }
}

#define FENCEUP_INIT(n) do { if (IV(long, 0x11c) != 0) { ((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(long, 0x11c)))->FenceUP_Init(*(object*)((char*)m_initVars + 0x30), *(object*)((char*)m_initVars + 0x34), *(object*)((char*)m_initVars + 0x38)); } } while (0)


void RS2_Fence_libs::Fence_Reinit(vector pos, vector sight) {
    SCR2CPP_Context ctx(m_scr);
    vector vec_194;
    *(float*)((char*)m_vars + 4) = 1.5707963705062866f;
    IV(float, 0x104) = 0.0f;
    IV(float, 0x108) = 0.0f;
    IV(float, 0x1b0) = 0.0f;
    IV(long, 0x100) = 0;
    IV(long, 0x114) = 0;
    IV(long, 0x1b4) = 0;
    *(long*)m_vars = 1;
    VIS_DrawMaskSet_C((VIS*)OBJ_MDFGet_C(m_obj, 3, IV(long, 0x120)), 0, 1);
    MATANIM_SetInt_C(IVIDX(0x12c), 0, 1, IV(long, 0x128));
    MATANIM_SetInt_C(IVIDX(0x12c), 0, 2, 0xfa);
    if (IVIDX(0x16c) != -1) {
        MATANIM_SetInt_C(IVIDX(0x16c), 0, 1, IV(long, 0x128));
        MATANIM_SetInt_C(IVIDX(0x16c), 0, 2, 0xfa);
    }
    VIS_DrawMaskSet_C((VIS*)OBJ_MDFGet_C(m_obj, 3, 0), 1, 0);
    IV(long, 0x120) = 0;
    OBJ_PosSet_C(m_obj, (MTH_tt_Vector3*)&pos);
    FSightSet(m_obj, sight, vector(0.0f, 0.0f, 1.0f));
    long t = IV(long, 0x18);
    if (t == 1) {
        if (IV(long, 0x38) != 0) {
            OBJ_PosSet_C((OBJ*)IV(long, 0x38), (MTH_tt_Vector3*)&pos);
            FSightSet((OBJ*)IV(long, 0x38), sight, vector(0.0f, 0.0f, 1.0f));
        }
        if (IV(long, 0x34) != 0) {
            FSightSet((OBJ*)IV(long, 0x34), FSightOf((OBJ*)IV(long, 0x38)), FBankOf((OBJ*)IV(long, 0x38)));
            FPosSet((OBJ*)IV(long, 0x34), (FPosOf((OBJ*)IV(long, 0x38)) + FPosOf((OBJ*)IV(long, 0x30))) * 0.5f);
        }
        FENCEUP_INIT(1);
    } else if (t == 0) {
        if (IV(long, 0x34) != 0) {
            FPosSet((OBJ*)IV(long, 0x34), pos + vector(0.0f, 0.0f, IV(float, 0x110) / 2.0f));
            FSightSet((OBJ*)IV(long, 0x34), FSightOf(m_obj), FBankOf(m_obj));
        }
        if (IV(long, 0x38) != 0) {
            FSightSet((OBJ*)IV(long, 0x38), FSightOf((OBJ*)IV(long, 0x34)), FBankOf((OBJ*)IV(long, 0x34)));
            vec_194 = (FPosOf((OBJ*)IV(long, 0x30)) - FPosOf((OBJ*)IV(long, 0x38))) * 0.5f;
            FPosSet((OBJ*)IV(long, 0x38), pos - vec_194);
        }
        FENCEUP_INIT(2);
    } else if (t == 2) {
        if (IV(long, 0x38) != 0) {
            OBJ_PosSet_C((OBJ*)IV(long, 0x38), (MTH_tt_Vector3*)&pos);
            FSightSet((OBJ*)IV(long, 0x38), sight, vector(0.0f, 0.0f, 1.0f));
        }
        if (IV(long, 0x34) != 0) {
            FPosSet((OBJ*)IV(long, 0x34), FPosOf((OBJ*)IV(long, 0x30)));
            FSightSet((OBJ*)IV(long, 0x34), FSightOf((OBJ*)IV(long, 0x30)), FBankOf((OBJ*)IV(long, 0x30)));
        }
        FENCEUP_INIT(3);
    } else {
        if (IV(long, 0x38) != 0) {
            OBJ_PosSet_C((OBJ*)IV(long, 0x38), (MTH_tt_Vector3*)&pos);
            FSightSet((OBJ*)IV(long, 0x38), sight, vector(0.0f, 0.0f, 1.0f));
        }
        if (IV(long, 0x34) != 0) {
            FPosSet((OBJ*)IV(long, 0x34), FPosOf((OBJ*)IV(long, 0x38)) + vector(0.0f, 0.0f, 1.46f));
            FSightSet((OBJ*)IV(long, 0x34), FSightOf((OBJ*)IV(long, 0x38)), FBankOf((OBJ*)IV(long, 0x38)));
        }
        FENCEUP_INIT(4);
    }
    OBJ* m14 = OBJ_MDFGet_C(m_obj, 0x14, 0);
    if (m14 != 0) {
        MDF_ControlApplySet_C((MDF*)m14, 1);
    }
    MDF* m14b = (MDF*)OBJ_MDFGet_C(m_obj, 0x14, 1);
    if (m14b != 0) {
        COB_SetRaycastSensitive_C(m14b, 1, 1);
        MDF_IDSet_C(m14b, 0x17);
    }
    ((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(long, 0x11c)))->FenceUP_Reinit();
    if (IV(long, 0x24) != 0) {
        OBJ_ControlRenderSet_C((OBJ*)IV(long, 0x24), 0);
    }
    SCR_TrackCurChange_C(lbl_1_bss_8C);
}


inline vector FNeg(const vector& v) { return -v; }
inline vector FHorizonOf(OBJ* o) { vector r; OBJ_HorizonGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline float FDot(const vector& a, const vector& b) { return MTH_VecDotProduct_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b); }

void RS2_Fence_libs::Actor_TakeDamage(S_DamageContext ctx) {
    long* st = lbl_1_bss_88;
    SCR2CPP_Context guard(m_scr);
    long ok;
    long cut;
    OBJ* mainObj;
    long sideFall;
    OBJ* mdf;
    long flipped;
    float a1;
    float a2;
    float rot;
    if (ctx.w08 == 1 && ctx.w14 != 0x100) {
        mainObj = SCR_MainActorGet_C(0);
        mdf = OBJ_MDFGet_C(mainObj, 0, 0);
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mdf))->PawnPlr_GetController();
        if (mdf != 0) {
            float a = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mdf))->PawnPlr_GetAttackID();
            if (a != VARS_F(0xc)) {
                VARS_F(0xc) = a;
            } else {
                return;
            }
        }
        if (IV(long, 0x1b4) != 0) {
            return;
        }
        if (IV(long, 0x1c) != 0 && ctx.w18 != 4 && ctx.w18 != 5) {
            Fence_Shake();
            return;
        }
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlayer_SwitchSnapTarget(ObjMe());
        vector dir;
        vector sight;
        vector psight;
        rot = 0.0f;
        ok = 1;
        flipped = 0;
        vector delta = FPosOf(mainObj) - FPosOf((OBJ*)SCR_ObjMe_C());
        dir = delta;
        dir.z = 0.0f;
        float ang = MTH_FloatATan2_C(ctx.v58.y, ctx.v58.x);
        if (ang < 0.0f) {
            flipped = 1;
            ang += 3.1415927f;
        }
        if (ctx.w28 == 4) {
            if (ctx.w14 == 1) {
                cut = 7;
            } else {
                cut = 1;
            }
        } else {
            switch (IV(long, 0x18)) {
            case 1: cut = Fence_HCutGet(ang); break;
            case 0: cut = Fence_VCutGet(ang); break;
            case 2: cut = Fence_WCutGet(ang); break;
            case 3: cut = Fence_FCutGet(ang); break;
            }
        }
        if (flipped != 0) {
            switch (cut) {
            case 7: cut = 1; break;
            case 8: cut = 2; break;
            case 9: cut = 3; break;
            case 10: cut = 4; break;
            case 11: cut = 5; break;
            case 12: cut = 6; break;
            case 1: cut = 7; break;
            default: cut = 0; break;
            }
        }
        if (IV(long, 0x18) == 0) {
            if (cut == 7 || cut == 1) {
                ok = 0;
            }
        } else {
            if (cut == 4 || cut == 10) {
                ok = 0;
            }
        }
        sideFall = 1;
        sight = FSightOf(m_obj);
        psight = FSightOf(mainObj);
        psight = FNormed(psight);
        dir = FNormed(dir);
        IV(long, 0x1b8) = 1;
        if (IV(long, 0x18) != 3) {
            if (MTH_FloatAbs_C(FDot(sight, dir)) < 0.6f) {
                ok = 0;
            }
            if (MTH_FloatAbs_C(FDot(sight, psight)) < 0.6f) {
                ok = 0;
            }
        } else if (FDot(psight, dir) > -0.6f) {
            ok = 0;
        } else if (MTH_FloatAbs_C(FDot(sight, dir)) < 0.2f) {
            if (FDot(FHorizonOf(m_obj), dir) < 0.0f) {
                VARS_F(0x4) = -VARS_F(0x4);
            }
            if ((unsigned long)(cut - 1) <= 2 || (unsigned long)(cut - 11) <= 1) {
                VARS_F(0x4) = -VARS_F(0x4);
            }
            sideFall = 0;
        }
        if (sideFall != 0) {
            if (FDot(sight, dir) < 0.0f) {
                sight = -sight;
                VARS_F(0x4) = -VARS_F(0x4);
            } else {
                switch (cut) {
                case 1: cut = 7; break;
                case 2: cut = 6; break;
                case 3: cut = 5; break;
                case 5: cut = 3; break;
                case 6: cut = 2; break;
                case 7: cut = 1; break;
                case 12: cut = 8; break;
                case 11: cut = 9; break;
                case 9: cut = 11; break;
                case 8: cut = 12; break;
                default: cut = 0; break;
                }
            }
        }
        if (ok != 0) {
            switch (IV(long, 0x18)) {
            case 1: a1 = 25.0f; a2 = 10.0f; break;
            case 0: a1 = 50.0f; a2 = 40.0f; break;
            case 2: a1 = 45.0f; a2 = a1; break;
            case 3: a1 = 25.0f; a2 = a1; break;
            }
            VIS_DrawMaskSet_C((VIS*)OBJ_MDFGet_C(m_obj, 3, IV(long, 0x120)), 0, 1);
            switch (cut) {
            case 1:
                IV(long, 0x120) = 1;
                rot = -1.5707964f;
                break;
            case 2:
                IV(long, 0x120) = 5;
                rot = 6.2831855f * ((-90.0f - a2) / 360.0f);
                break;
            case 3:
                IV(long, 0x120) = 3;
                rot = 6.2831855f * ((-90.0f - a1) / 360.0f);
                break;
            case 4:
                IV(long, 0x120) = 1;
                rot = 3.1415927f;
                break;
            case 5:
                IV(long, 0x120) = 2;
                rot = 6.2831855f * ((90.0f + a1) / 360.0f);
                IV(long, 0x1b8) = (IV(long, 0x1b8) == 0);
                break;
            case 6:
                IV(long, 0x120) = 4;
                rot = 6.2831855f * ((90.0f + a2) / 360.0f);
                IV(long, 0x1b8) = (IV(long, 0x1b8) == 0);
                break;
            case 7:
                IV(long, 0x120) = 1;
                rot = 1.5707964f;
                IV(long, 0x1b8) = (IV(long, 0x1b8) == 0);
                break;
            case 8:
                IV(long, 0x120) = 5;
                rot = 6.2831855f * ((90.0f - a2) / 360.0f);
                mainObj = 0;
                IV(long, 0x1b8) = (IV(long, 0x1b8) == 0);
                break;
            case 9:
                IV(long, 0x120) = 3;
                rot = 6.2831855f * ((90.0f - a1) / 360.0f);
                mainObj = 0;
                IV(long, 0x1b8) = (IV(long, 0x1b8) == 0);
                break;
            case 10:
                IV(long, 0x120) = 1;
                rot = 0.0f;
                mainObj = 0;
                break;
            case 11:
                IV(long, 0x120) = 2;
                rot = 6.2831855f * ((-90.0f + a1) / 360.0f);
                break;
            case 12:
                IV(long, 0x120) = 4;
                rot = 6.2831855f * ((-90.0f + a2) / 360.0f);
                mainObj = 0;
                break;
            default:
                IV(long, 0x120) = 1;
                break;
            }
            if (IV(long, 0x18) == 2 || IV(long, 0x18) == 3) {
                if (IV(long, 0x120) != 1) {
                    IV(long, 0x120) = IV(long, 0x120) - 2;
                }
            }
            if (IV(long, 0x18) == 3 && IV(long, 0x24) != 0) {
                if (sideFall == 0) {
                    Fence_PlayAnim_SideFall();
                } else {
                    Fence_PlayAnim_NormalFall();
                }
            } else {
                VIS_DrawMaskSet_C((VIS*)OBJ_MDFGet_C(m_obj, 3, IV(long, 0x120)), 1, 0);
            }
            {
                MDF* m = (MDF*)OBJ_MDFGet_C(m_obj, 0x14, 0);
                if (m != 0) {
                    MDF_ControlApplySet_C(m, 0);
                }
            }
            mdf = OBJ_MDFGet_C(m_obj, 0x14, 1);
            if (mdf != 0) {
                COB_SetRaycastSensitive_C((MDF*)mdf, 0, 0);
                MDF_IDSet_C((MDF*)mdf, 0);
            }
            if (IV(long, 0x34) != 0) {
                if (IV(long, 0x3c) != 0 && IV(long, 0x3c) != 0x5000a) {
                    if (IV(long, 0x18) == 3) {
                        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Fire_AtFather(ObjMe(), 0x50017, ObjFromHandle(0), ObjFromHandle(IV(long, 0x38)));
                    }
                    if (sideFall == 0) {
                        FSightSet((OBJ*)IV(long, 0x34), FNeg(dir), FBankOf((OBJ*)IV(long, 0x34)));
                    }
                    OBJ_RotateLocalY_C((OBJ*)IV(long, 0x34), rot);
                    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Fire_AtFather(ObjMe(), IV(long, 0x3c), ObjFromHandle(0), ObjFromHandle(IV(long, 0x34)));
                    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Fire_AtFather(ObjMe(), 0x5000e, ObjFromHandle(0), ObjFromHandle(IV(long, 0x34)));
                } else {
                    OBJ_RotateLocalY_C((OBJ*)IV(long, 0x34), rot);
                    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Fire_AtFather(ObjMe(), 0x5000e, ObjFromHandle(0), ObjFromHandle(IV(long, 0x34)));
                }
            }
            mdf = OBJ_MDFGet_C(m_obj, 0x16, 0);
            if (mdf != 0) {
                SND_Play_C((SNK*)mdf, IV(long, 0x44), (OBJ*)SCR_ObjMe_C(), 0);
            }
            if (IV(long, 0x18) != 3 || IV(long, 0x24) == 0) {
                ((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(long, 0x11c)))->FenceUP_Launch(
                    VARS_F(0x4), VARS_F(0x8), 3.0f * IV(float, 0x10c), IV(float, 0x110) / 2.0f,
                    IV(long, 0x120) - 1, IV(long, 0x1b8), (long)mainObj);
            }
            IV(long, 0x1b4) = 1;
            mdf = OBJ_MDFGet_C((OBJ*)st[3], 0, 0);
            if (mdf != 0) {
                ((RS2_SliceVolumeManager_libs*)SCR_go_GetNativeObject((SCR*)mdf))->SliceVolumeManager_FakeIsDestroyed(ObjMe());
            }
            if (IV(long, 0x54) != 0) {
                ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))->TgtMgr_RemoveTarget(ObjMe());
                IV(long, 0x54) = 0;
            }
            switch (IV(long, 0x18)) {
            case 1:
                *(long*)m_vars = 0;
                SCR_TrackChange_C(0, (SCR_tt_Function_*)st[2]);
                break;
            case 0:
                *(long*)m_vars = 0;
                SCR_TrackChange_C(0, (SCR_tt_Function_*)st[6]);
                break;
            case 2:
                SCR_TrackChange_C(0, (SCR_tt_Function_*)st[7]);
                break;
            case 3:
                *(long*)m_vars = 0;
                if (IV(long, 0x24) == 0) {
                    SCR_TrackChange_C(0, (SCR_tt_Function_*)st[8]);
                } else {
                    SCR_TrackChange_C(0, (SCR_tt_Function_*)st[5]);
                    IV(float, 0x1b0) = 1.0f + VARS_F(0x10);
                }
                break;
            }
        } else {
            Fence_Shake();
            VARS_F(0x4) = MTH_FloatAbs_C(VARS_F(0x4));
        }
    } else {
        S_DamageContext* d = (S_DamageContext*)((char*)m_initVars + 0x8c);
        d->o0 = ctx.o0;
        d->w04 = ctx.w04; d->w08 = ctx.w08; d->w0C = ctx.w0C; d->w10 = ctx.w10; d->w14 = ctx.w14; d->w18 = ctx.w18;
        d->w1C = ctx.w1C; d->w20 = ctx.w20; d->w24 = ctx.w24; d->w28 = ctx.w28; d->w2C = ctx.w2C;
        d->f30 = ctx.f30; d->f34 = ctx.f34; d->f38 = ctx.f38; d->f3C = ctx.f3C;
        d->v40 = ctx.v40;
        d->v4C = ctx.v4C;
        d->v58 = ctx.v58;
        d->f64 = ctx.f64; d->w68 = ctx.w68; d->w6C = ctx.w6C; d->result = ctx.result;
        if (IV(long, 0x18) == 2) {
            Fence_Sfx_Hit();
        }
    }
}
