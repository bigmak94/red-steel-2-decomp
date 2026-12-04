#include "ai2cpp/interfaces.h"
#include "ai2cpp/damage.h"
#include "ai2cpp/vector_ops.h"

// Engine functions used by this file (signatures as in other P-files)
float MTH_FloatRand_C(float a, float b);
void MTH_VecRotate_C(MTH_tt_Vector3* a, float f, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_RotateLocalY_C(OBJ* o, float f);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
struct VIS;
void VIS_DrawMaskSet_C(VIS* v, long a, long b);
float TIME_GetDT_C();
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

struct MDF;
OBJ* SCR_MainActorGet_C(long a);
OBJ* MDF_OwnerGet_C(MDF* m);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
struct ObjFromPtr : object { ObjFromPtr(void* p) { m_handle = p; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
class RS2_Pawn_Player_libs { public: void* PawnPlr_GetController(); float PawnPlr_GetAttackID(); };
class RS2_PlayerController_libs { public: void* PC_GetCamera(); };
class RS2_Targetting_Manager_libs {
public:
    void TgtMgr_AddTarget(object, long);
    void TgtMgr_RemoveTarget(object);
};
float OBJ_Dist_C(OBJ* a, OBJ* b);
void MTH_VecLocalToGlobal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long OBJ_IsDying_C(OBJ* o);
// This unit's statics (bss 0x1028..0x1033; 0x1028/0x102C are objects constructed by the unit's static initializer fn_1_26F3D0)
object lbl_1_bss_1028;
object lbl_1_bss_102C;
void* lbl_1_bss_1030;
class RS2_SliceVolumeManager_libs { public: void SliceVolumeManager_Unregister(long a); void SliceVolumeManager_FakeIsDestroyed(object o); };
float MTH_FloatATan2_C(float y, float x);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
class RS2_SfxManager_libs {
public:
    long SfxManager_Fx_GetImpactSfxType(long a, long b);
    void SfxManager_Fx_Launch(object, long, object, long, object, vector, vector, vector, vector, long, float, float, long);
    void SfxManager_Fx_Fire_AtFather(object, long, object, object);
};

inline vector HorizonOf(OBJ* o) { vector r; OBJ_HorizonGet_C(o, &r); return r; }
inline vector PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
inline vector BankOf(OBJ* o) { vector r; OBJ_BankingGet_C(o, &r); return r; }
inline vector RotV(vector* v, float a, const vector& ax) { vector r; MTH_VecRotate_C((MTH_tt_Vector3*)v, a, (MTH_tt_Vector3*)&ax, (MTH_tt_Vector3*)&r); return r; }
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
inline void SightSetV(OBJ* o, const vector& s, const vector& u) { OBJ_SightSet_C(o, (MTH_tt_Vector3*)&s, (MTH_tt_Vector3*)&u); }
inline vector MulK(const vector& v, float k) { return vector(v.x * k, v.y * k, v.z * k); }
inline __attribute__((always_inline)) vector WSub(const vector& a, const vector& b) { return vector(a.x - b.x, a.y - b.y, a.z - b.z); }
#define VL(o) (*(long*)((char*)m_vars + (o)))
#define VF(o) (*(float*)((char*)m_vars + (o)))
#define VV(o) (*(vector*)((char*)m_vars + (o)))
#define VO(o) (*(OBJ**)((char*)m_vars + (o)))

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0xC];   // unknown members up to 0x24
    RS2_Actor_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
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
    long Actor_Base_Init(SCR*);
    static void Actor_Base_StaticInit();
    void Actor_DEBUG_DoNotCall();
    long Actor_Public_Init(SCR*);
    static void Actor_Public_StaticInit();
    long Actor_Triggers_Init(SCR*);
    static void Actor_Triggers_StaticInit();
    long TExec_Activate(ViD_tt_Stock_&);
    long TExec_GiveDamage(ViD_tt_Stock_&);
    long TExec_RegisterForTargetting(ViD_tt_Stock_&);
    long TExec_SetCurrentHealth(ViD_tt_Stock_&);
    static long TRIGGER_TExec_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_GiveDamage(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_RegisterForTargetting(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetCurrentHealth(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsDead(void*, ViD_tt_Stock_&);
    long TTest_IsActive(ViD_tt_Stock_&);
    long TTest_IsDead(ViD_tt_Stock_&);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    void* m_vars;   // 0x24
    void* m_initVars;   // 0x28
    void* m_staticVars;   // 0x2C
    RS2_Actor(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
    static RS2_Actor* Create(SCR*);
};

class RS2_Woodman_libs : public RS2_Actor {
public:
    void* m_vars;   // 0x30
    void* m_initVars;   // 0x34
    void* m_staticVars;   // 0x38
    long m_animUnk3C;   // 0x3C (result of Woodman_Anim_Init)
    long m_baseUnk40;   // 0x40 (result of Woodman_Base_Init)
    long m_pubUnk44;    // 0x44 (result of Woodman_Public_Init)
    RS2_Woodman_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Woodman_libs();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    static long TRIGGER_Woodman_DestroyUnregister(void*, ViD_tt_Stock_&);
    void Woodman_AnimMainNSplitSet(long, long, long);
    void Woodman_AnimMainSet(long);
    void Woodman_AnimMain();
    void Woodman_AnimMidSet(long, long, long);
    void Woodman_AnimMid();
    void Woodman_AnimSplit();
    void Woodman_AnimUpSet(long, long, long);
    void Woodman_AnimUp();
    long Woodman_Anim_Init(SCR*);
    static void Woodman_Anim_StaticInit();
    long Woodman_Base_Init(SCR*);
    static void Woodman_Base_StaticInit();
    void Woodman_ChangeVisualMain(long);
    long Woodman_CutGet(float);
    long Woodman_CutInvert(long);
    long Woodman_CutRotate180(long);
    long Woodman_DestroyUnregister(ViD_tt_Stock_&);
    long Woodman_GetFirstCutDir();
    long Woodman_GetSecondCutDir();
    long Woodman_Public_Init(SCR*);
    static void Woodman_Public_StaticInit();
    void Woodman_Reinit(vector, vector);
    void Woodman_Sfx_Hit();
    void Woodman_Sfx_WrongHit();
    void Woodman_Shake();
    void Woodman_UpdateTargetting();
    void Woodman_VisualSetMidFromMain(long);
    void Woodman_VisualSetSplitFromMain(long);
    void Woodman_VisualSetUpFromMain(long);
};
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_RotateLocalX_C(OBJ* o, float f);
void OBJ_RotateLocalZ_C(OBJ* o, float f);
struct SNK;
void SND_Play_C(SNK* s, long a, OBJ* o, long b);
void MATANIM_SetInt_C(long a, long b, long c, long d);
struct MDF;
void MDF_ControlApplySet_C(MDF* m, long a);
void COB_SetRaycastSensitive_C(MDF* m, long a, long b);
void MDF_IDSet_C(MDF* m, long a);
struct SCR_tt_Function_;
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
extern void* lbl_1_bss_1030;

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_AnimUpSet(long a, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    VV(0x184) = HorizonOf(m_obj) * MTH_FloatRand_C(3.0f, 3.5f);
    VF(0x190) = MTH_FloatRand_C(4.712389f, 9.424778f);
    float r = MTH_FloatRand_C(0.5235988f, 1.0471976f);
    if (a == 0) {
        VV(0x184) = -VV(0x184);
        r = -r;
        VF(0x190) = -VF(0x190);
    }
    if (c != 0) {
        float* q = (float*)((char*)m_vars + 0x184);
        q[0] *= 1.5f;
        q[1] *= 1.5f;
        q[2] *= 1.5f;
        VF(0x190) *= 1.8f;
    }
    if (b == 0) {
        VV(0x184) = RotV(&VV(0x184), r, SightOf(m_obj));
        float* q = (float*)((char*)m_vars + 0x184);
        q[0] *= 1.3f;
        q[1] *= 1.3f;
        q[2] *= 1.3f;
    } else if (b == 1) {
        VV(0x184) = RotV(&VV(0x184), r / 2.0f, SightOf(m_obj));
    }
    VF(0x194) = 3.0f;
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_AnimMidSet(long a, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    VV(0x19c) = HorizonOf(m_obj) * MTH_FloatRand_C(3.0f, 3.5f);
    VF(0x1a8) = MTH_FloatRand_C(4.712389f, 9.424778f);
    float r = MTH_FloatRand_C(0.5235988f, 1.0471976f);
    if (a == 0) {
        VV(0x19c) = -VV(0x19c);
        r = -r;
        VF(0x1a8) = -VF(0x1a8);
    }
    if (c != 0) {
        float* q = (float*)((char*)m_vars + 0x19c);
        q[0] *= 1.5f;
        q[1] *= 1.5f;
        q[2] *= 1.5f;
        VF(0x1a8) *= 1.8f;
    }
    if (b == 0) {
        VV(0x19c) = RotV(&VV(0x19c), r, SightOf(m_obj));
        float* q = (float*)((char*)m_vars + 0x19c);
        q[0] *= 1.3f;
        q[1] *= 1.3f;
        q[2] *= 1.3f;
    } else if (b == 1) {
        VV(0x19c) = RotV(&VV(0x19c), r / 2.0f, SightOf(m_obj));
    }
    VF(0x1ac) = 3.0f;
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_AnimMainSet(long a) {
    SCR2CPP_Context ctx(m_scr);
    VF(0x16c) = 1.5707964f;
    VF(0x170) = 0.0f;
    VF(0x174) = 0.0f;
    if (a != 0) {
        VF(0x16c) = -VF(0x16c);
    }
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_AnimMainNSplitSet(long a, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    if (b == 2) {
        VF(0x16c) = 0.0f;
        VF(0x170) = 1.5707964f;
        VF(0x174) = 1.5707964f;
        if (c != 0) {
            VF(0x178) *= 0.5f;
        }
    } else {
        VF(0x16c) = 1.5707964f;
        VF(0x170) = 0.7853982f;
        VF(0x174) = 6.2831855f;
        if (c != 0) {
            VF(0x174) = 6.2831855f + VF(0x174);
        }
    }
    if (a != 0) {
        VF(0x16c) = -VF(0x16c);
        VF(0x174) = -VF(0x174);
    }
    VF(0x1b4) = VF(0x16c);
    VF(0x1b8) = -VF(0x170);
    VF(0x1bc) = -VF(0x174);
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_AnimUp() {
    SCR2CPP_Context ctx(m_scr);
    float dt = TIME_GetDT_C();
    VV(0x184) += vector(0.0f, 0.0f, -5.8f) * dt;
    OBJ_PosSet_C(VO(0x4), (MTH_tt_Vector3*)&(PosOf(VO(0x4)) + VV(0x184) * dt));
    OBJ_RotateLocalY_C(VO(0x4), VF(0x190) * dt);
    VF(0x194) -= dt;
    if (VF(0x194) <= 0.0f) {
        VL(0x180) = 0;
        void* m = OBJ_MDFGet_C(VO(0x4), 3, VL(0xfc));
        if (m != 0) {
            VIS_DrawMaskSet_C((VIS*)m, 0, 1);
        }
    }
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_AnimMid() {
    SCR2CPP_Context ctx(m_scr);
    float dt = TIME_GetDT_C();
    VV(0x19c) += vector(0.0f, 0.0f, -5.8f) * dt;
    OBJ_PosSet_C(VO(0x8), (MTH_tt_Vector3*)&(PosOf(VO(0x8)) + VV(0x19c) * dt));
    OBJ_RotateLocalY_C(VO(0x8), VF(0x1a8) * dt);
    VF(0x1ac) -= dt;
    if (VF(0x1ac) <= 0.0f) {
        VL(0x198) = 0;
        void* m = OBJ_MDFGet_C(VO(0x8), 3, VL(0x100));
        if (m != 0) {
            VIS_DrawMaskSet_C((VIS*)m, 0, 1);
        }
    }
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_AnimMain() {
    SCR2CPP_Context ctx(m_scr);
    float dt = TIME_GetDT_C();
    VF(0x17c) += dt;
    if (VF(0x17c) > VF(0x178)) {
        VL(0x168) = 0;
        VF(0x17c) = VF(0x178);
        VF(0x1c0) = VF(0x1c4);
        void* m = OBJ_MDFGet_C(m_obj, 0x16, 0);
        if (m != 0) {
            SND_Play_C((SNK*)m, VL(0x38), (OBJ*)SCR_ObjMe_C(), 0);
        }
    }
    float f = VF(0x17c) / VF(0x178);
    if (VL(0x1b0) != 0) {
        OBJ_PosSet_C(m_obj, (MTH_tt_Vector3*)&(PosOf(VO(0x1c)) + MulK(HorizonOf(VO(0x1c)), 0.1f) * f));
    } else {
        OBJ_PosSet_C(m_obj, (MTH_tt_Vector3*)&PosOf(VO(0x1c)));
    }
    OBJ_SightSet_C(m_obj, (MTH_tt_Vector3*)&SightOf(VO(0x1c)), (MTH_tt_Vector3*)&BankOf(VO(0x1c)));
    float f1 = f * f;
    f = f * f1;
    OBJ_RotateLocalX_C(m_obj, VF(0x16c) * f);
    OBJ_RotateLocalY_C(m_obj, VF(0x170) * f);
    OBJ_RotateLocalZ_C(m_obj, VF(0x174) * f);
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_AnimSplit() {
    SCR2CPP_Context ctx(m_scr);
    if (VF(0x17c) == VF(0x178)) {
        VL(0x1b0) = 0;
    }
    float f = VF(0x17c) / VF(0x178);
    vector d = WSub(PosOf(VO(0x1c)), MulK(HorizonOf(VO(0x1c)), 0.1f) * f);
    OBJ_PosSet_C(VO(0xc), (MTH_tt_Vector3*)&d);
    OBJ_SightSet_C(VO(0xc), (MTH_tt_Vector3*)&SightOf(VO(0x1c)), (MTH_tt_Vector3*)&BankOf(VO(0x1c)));
    float f1 = f * f;
    f = f * f1;
    OBJ_RotateLocalX_C(VO(0xc), VF(0x1b4) * f);
    OBJ_RotateLocalY_C(VO(0xc), VF(0x1b8) * f);
    OBJ_RotateLocalZ_C(VO(0xc), VF(0x1bc) * f);
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_ChangeVisualMain(long a) {
    SCR2CPP_Context ctx(m_scr);
    VIS_DrawMaskSet_C((VIS*)OBJ_MDFGet_C(m_obj, 3, VL(0xf8)), 0, 1);
    MATANIM_SetInt_C(*(long*)((char*)m_vars + VL(0xf8) * 4 + 0x108), 0, 1, -2);
    MATANIM_SetInt_C(*(long*)((char*)m_vars + VL(0xf8) * 4 + 0x108), 0, 2, 0xfa);
    VIS_DrawMaskSet_C((VIS*)OBJ_MDFGet_C(m_obj, 3, a), 1, 0);
    VL(0xf8) = a;
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_VisualSetUpFromMain(long a) {
    SCR2CPP_Context ctx(m_scr);
    void* m = OBJ_MDFGet_C(VO(0x4), 3, VL(0xfc));
    if (m != 0) {
        VIS_DrawMaskSet_C((VIS*)m, 0, 1);
    }
    switch (a) {
    case 1: a = 0; break;
    case 2: a = 1; break;
    case 3: a = 2; break;
    case 4: a = 3; break;
    default:
        return;
    }
    m = OBJ_MDFGet_C(VO(0x4), 3, a);
    if (m != 0) {
        VIS_DrawMaskSet_C((VIS*)m, 1, 0);
    }
    VL(0xfc) = a;
}

// ---------------------------------------------------------------------------
// NONMATCHING: 99.8% small register/slot difference, not analysed further
void RS2_Woodman_libs::Woodman_VisualSetMidFromMain(long a) {
    SCR2CPP_Context ctx(m_scr);
    void* m = OBJ_MDFGet_C(VO(0x8), 3, VL(0x100));
    if (m != 0) {
        VIS_DrawMaskSet_C((VIS*)m, 0, 1);
    }
    switch (a) {
    case 5: a = 0; break;
    case 6: a = 1; break;
    case 7: a = 2; break;
    case 9: a = 3; break;
    case 10: a = 4; break;
    case 11: a = 5; break;
    case 13: a = 6; break;
    case 14: a = 7; break;
    case 15: a = 8; break;
    default:
        return;
    }
    m = OBJ_MDFGet_C(VO(0x8), 3, a);
    if (m != 0) {
        VIS_DrawMaskSet_C((VIS*)m, 1, 0);
    }
    VL(0x100) = a;
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_VisualSetSplitFromMain(long a) {
    SCR2CPP_Context ctx(m_scr);
    void* m = OBJ_MDFGet_C(VO(0xc), 3, VL(0x104));
    if (m != 0) {
        VIS_DrawMaskSet_C((VIS*)m, 0, 1);
    }
    switch (a) {
    case 4: a = 0; break;
    case 8: a = 1; break;
    case 12: a = 2; break;
    case 16: a = 3; break;
    default:
        return;
    }
    m = OBJ_MDFGet_C(VO(0xc), 3, a);
    if (m != 0) {
        VIS_DrawMaskSet_C((VIS*)m, 1, 0);
    }
    VL(0x104) = a;
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_Reinit(vector pos, vector dir) {
    SCR2CPP_Context ctx(m_scr);
    VF(0x16c) = 1.5707964f;
    VF(0x178) = 1.5f;
    VF(0x17c) = 0.0f;
    VF(0x1c0) = 0.0f;
    VL(0xe8) = 0;
    VL(0xf0) = 0;
    VL(0x1c8) = 0;
    VL(0x0) = 1;
    VL(0x168) = 0;
    VL(0x180) = 0;
    VL(0x198) = 0;
    VL(0x1b0) = 0;
    VL(0x1cc) = 0;
    VL(0x1d0) = 0;
    VV(0x4c) = vector(0.0f, 0.0f, 1.5f);
    Woodman_ChangeVisualMain(0);
    Woodman_VisualSetUpFromMain(0);
    Woodman_VisualSetMidFromMain(0);
    Woodman_VisualSetSplitFromMain(0);
    OBJ_PosSet_C(m_obj, &pos);
    SightSetV(m_obj, -dir, vector(0.0f, 0.0f, 1.0f));
    if (VO(0x1c) != 0) {
        OBJ_PosSet_C(VO(0x1c), &pos);
        SightSetV(VO(0x1c), -dir, vector(0.0f, 0.0f, 1.0f));
    }
    if (VO(0x4) != 0 && VO(0x14) != 0) {
        OBJ_PosSet_C(VO(0x4), (MTH_tt_Vector3*)&PosOf(VO(0x14)));
        OBJ_SightSet_C(VO(0x4), (MTH_tt_Vector3*)&SightOf(VO(0x14)), (MTH_tt_Vector3*)&BankOf(VO(0x14)));
    }
    if (VO(0x8) != 0 && VO(0x18) != 0) {
        OBJ_PosSet_C(VO(0x8), (MTH_tt_Vector3*)&PosOf(VO(0x18)));
        OBJ_SightSet_C(VO(0x8), (MTH_tt_Vector3*)&SightOf(VO(0x18)), (MTH_tt_Vector3*)&BankOf(VO(0x18)));
    }
    if (VO(0xc) != 0 && VO(0x1c) != 0) {
        OBJ_PosSet_C(VO(0xc), (MTH_tt_Vector3*)&PosOf(VO(0x1c)));
        OBJ_SightSet_C(VO(0xc), (MTH_tt_Vector3*)&SightOf(VO(0x1c)), (MTH_tt_Vector3*)&BankOf(VO(0x1c)));
    }
    void* mdf = OBJ_MDFGet_C(m_obj, 0x14, 0);
    if (mdf != 0) {
        MDF_ControlApplySet_C((MDF*)mdf, 1);
    }
    VL(0x15c) = 1;
    void* mdf2 = OBJ_MDFGet_C(m_obj, 0x14, VL(0x15c));
    if (mdf2 != 0) {
        COB_SetRaycastSensitive_C((MDF*)mdf2, 1, 1);
        MDF_IDSet_C((MDF*)mdf2, 0x17);
    }
    for (long i = 2; i < 5; i++) {
        mdf2 = OBJ_MDFGet_C(m_obj, 0x14, i);
        if (mdf2 != 0) {
            COB_SetRaycastSensitive_C((MDF*)mdf2, 0, 0);
            MDF_IDSet_C((MDF*)mdf2, 0);
        }
    }
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_1030);
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_Shake() {
    SCR2CPP_Context ctx(m_scr);
    if (VL(0x1c8) != 0) {
        VF(0x160) = 1.3f;
    } else {
        VF(0x160) = 1.8f;
    }
    VL(0x164) = 1;
}

// ---------------------------------------------------------------------------
inline vector NormedV(const vector& a) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&r); return r; }
#define SFXMGR() ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
void RS2_Woodman_libs::Woodman_Sfx_Hit() {
    SCR2CPP_Context ctx(m_scr);
    vector a8;
    vector n9c;
    vector p90;
    OBJ_PosGet_C(MDF_OwnerGet_C((MDF*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0)))->PawnPlr_GetController()))->PC_GetCamera()), &p90);
    long fx = SFXMGR()->SfxManager_Fx_GetImpactSfxType(VL(0x78), 3);
    if (VL(0x78) == 2) {
        a8 = VV(0xb0);
        n9c = NormedV(p90 - VV(0xb0));
        SFXMGR()->SfxManager_Fx_Launch(ObjMe(), fx, object(), -1, object(), a8, n9c, -vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, 1.0f, 0);
    }
}

// ---------------------------------------------------------------------------
// NONMATCHING: 99.9% local vector stack-slot order differs
void RS2_Woodman_libs::Woodman_Sfx_WrongHit() {
    SCR2CPP_Context ctx(m_scr);
    if (VL(0x28) != 0 && VO(0x18) != 0) {
        vector p2c;
        OBJ_PosGet_C(VO(0x18), &p2c);
        OBJ_PosSet_C(VO(0x20), &p2c);
        vector sg;
        vector bk;
        OBJ_BankingGet_C(VO(0x18), &bk);
        OBJ_SightGet_C(VO(0x18), &sg);
        OBJ_SightSet_C(VO(0x20), &sg, &bk);
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Fire_AtFather(ObjMe(), VL(0x28), object(), ObjFromPtr(VO(0x20)));
    }
    void* mdf = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (mdf != 0) {
        SND_Play_C((SNK*)mdf, VL(0x30), (OBJ*)SCR_ObjMe_C(), 0);
    }
}

// ---------------------------------------------------------------------------
long RS2_Woodman_libs::Woodman_CutGet(float f) {
    SCR2CPP_Context ctx(m_scr);
    if (f < 0.24f) {
        return 1;
    }
    if (f < 1.2f) {
        return 8;
    }
    if (f < 1.9415927f) {
        return 7;
    }
    if (f < 2.9015927f) {
        return 6;
    }
    return 5;
}

// ---------------------------------------------------------------------------
long RS2_Woodman_libs::Woodman_CutRotate180(long a) {
    SCR2CPP_Context ctx(m_scr);
    switch (a) {
    case 5: a = 1; break;
    case 6: a = 2; break;
    case 7: a = 3; break;
    case 8: a = 4; break;
    case 1: a = 5; break;
    default: a = 0; break;
    }
    return a;
}

// ---------------------------------------------------------------------------
long RS2_Woodman_libs::Woodman_CutInvert(long a) {
    SCR2CPP_Context ctx(m_scr);
    switch (a) {
    case 1: a = 5; break;
    case 2: a = 4; break;
    case 4: a = 2; break;
    case 5: a = 1; break;
    case 8: a = 6; break;
    case 6: a = 8; break;
    }
    return a;
}

// ---------------------------------------------------------------------------
// Keeps the compiler-generated S_DamageContext::operator= emitted in this unit (the original has it here).
void Woodman_EmitDamageContextAssign(S_DamageContext& a, const S_DamageContext& b) { a = b; }
void RS2_Woodman_libs::Actor_TakeDamage(S_DamageContext ctx) {
    void* m;
    SCR2CPP_Context guard(m_scr);
    if (ctx.w08 == 1 && ctx.w14 != 0x100) {
        OBJ* mainAct = SCR_MainActorGet_C(0);
        m = OBJ_MDFGet_C(mainAct, 0, 0);
        void* pw0 = SCR_go_GetNativeObject((SCR*)m);
        ((RS2_Pawn_Player_libs*)pw0)->PawnPlr_GetController();
        long r30 = 0;
        if (m != 0) {
            float atk = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)m))->PawnPlr_GetAttackID();
            if (atk != VF(0xf4)) {
                VF(0xf4) = atk;
            } else {
                return;
            }
        }
        if ((unsigned long)(ctx.w18 - 4) <= 1UL) {
            r30 = 1;
        }
        long r25 = 1;
        float ang = 0.0f;
        long r24 = 0;
        vector e4;
        vector d8;
        vector cc;
        e4 = PosOf(mainAct) - PosOf((OBJ*)SCR_ObjMe_C());
        e4.z = 0.0f;
        ang = MTH_FloatATan2_C(ctx.v58.y, ctx.v58.x);
        if (ang < 0.0f) {
            r24 = 1;
            ang += 3.1415927f;
        }
        long r29;
        if (ctx.w28 == 4) {
            if (ctx.w14 == 1) {
                r29 = 5;
            } else {
                r29 = 1;
            }
        } else {
            r29 = Woodman_CutGet(ang);
        }
        if (r24 != 0) {
            r29 = Woodman_CutRotate180(r29);
        }
        d8 = SightOf(m_obj);
        cc = SightOf(mainAct);
        cc = NormedV(cc);
        e4 = NormedV(e4);
        long r28 = 1;
        long r27 = 0;
        float dot = MTH_VecDotProduct_C(&d8, &e4);
        if (dot < 0.0f) {
            d8 = -d8;
            r27 = 1;
        } else {
            r29 = Woodman_CutInvert(r29);
        }
        float dot2 = MTH_VecDotProduct_C(&d8, &e4);
        if (dot2 < 0.6f) {
            r25 = 0;
        }
        float dot3 = MTH_VecDotProduct_C(&d8, &cc);
        if (dot3 > -0.6f) {
            r25 = 0;
        }
        if (r25 != 0) {
            long r31 = VL(0xf8);
            VL(0x164) = 1;
            VIS_DrawMaskSet_C((VIS*)OBJ_MDFGet_C(m_obj, 3, VL(0xf8)), 0, 1);
            float f31;
            long dir;
            switch (r29) {
            case 1:
                r31 = r31 * 4 + 1;
                f31 = -1.5707964f;
                dir = 1;
                break;
            case 2:
                r31 = r31 * 4 + 2;
                f31 = -2.3561945f;
                dir = 0;
                break;
            case 3:
                r31 = r31 * 4 + 4;
                f31 = 3.1415927f;
                dir = 0;
                break;
            case 4:
                r31 = r31 * 4 + 3;
                f31 = 2.3561945f;
                r28 = 0;
                dir = 0;
                break;
            case 5:
                r31 = r31 * 4 + 1;
                f31 = 1.5707964f;
                r28 = 0;
                dir = 1;
                break;
            case 6:
                r31 = r31 * 4 + 2;
                f31 = 0.7853982f;
                r28 = 0;
                dir = 2;
                break;
            case 7:
                r31 = r31 * 4 + 4;
                f31 = 0.0f;
                dir = 2;
                break;
            case 8:
                r31 = r31 * 4 + 3;
                f31 = -0.7853982f;
                dir = 2;
                break;
            default:
                return;
            }
            Woodman_ChangeVisualMain(r31);
            if (VL(0x1c8) == 0) {
                OBJ_PosSet_C(VO(0x20), (MTH_tt_Vector3*)&PosOf(VO(0x14)));
                OBJ_SightSet_C(VO(0x20), (MTH_tt_Vector3*)&SightOf(VO(0x14)), (MTH_tt_Vector3*)&BankOf(VO(0x14)));
                if (r29 == 7 || r29 == 3) {
                    Woodman_VisualSetSplitFromMain(r31);
                    Woodman_AnimMainNSplitSet(r27, dir, r30);
                    VL(0x168) = 1;
                    VL(0x1b0) = 1;
                    VL(0x0) = 0;
                    VL(0x1cc) = 2;
                } else {
                    Woodman_VisualSetUpFromMain(r31);
                    Woodman_AnimUpSet(r28, dir, r30);
                    VV(0x4c) = vector(0.0f, 0.0f, 1.3f);
                    VL(0x180) = 1;
                    VL(0x1c8) = 1;
                    VL(0x1cc) = 1;
                }
            } else {
                OBJ_PosSet_C(VO(0x20), (MTH_tt_Vector3*)&PosOf(VO(0x18)));
                OBJ_SightSet_C(VO(0x20), (MTH_tt_Vector3*)&SightOf(VO(0x18)), (MTH_tt_Vector3*)&BankOf(VO(0x18)));
                if (r29 == 7 || r29 == 3) {
                    Woodman_VisualSetSplitFromMain(r31);
                    Woodman_AnimMainNSplitSet(r27, dir, r30);
                    VL(0x168) = 1;
                    VL(0x1b0) = 1;
                    VL(0x1d0) = 2;
                } else {
                    Woodman_VisualSetMidFromMain(r31);
                    Woodman_AnimMidSet(r28, dir, r30);
                    Woodman_AnimMainSet(r27);
                    VL(0x198) = 1;
                    VL(0x168) = 1;
                    VL(0x1d0) = 1;
                }
                VL(0x0) = 0;
            }
            if (r31 < 4) {
                m = OBJ_MDFGet_C(m_obj, 0x14, 1);
                if (m != 0) {
                    COB_SetRaycastSensitive_C((MDF*)m, 0, 0);
                    MDF_IDSet_C((MDF*)m, 0);
                }
                VL(0x15c) = r31 + 1;
                m = OBJ_MDFGet_C(m_obj, 0x14, VL(0x15c));
                if (m != 0) {
                    COB_SetRaycastSensitive_C((MDF*)m, 1, 1);
                    MDF_IDSet_C((MDF*)m, 0x17);
                }
            } else {
                m = OBJ_MDFGet_C(m_obj, 0x14, 0);
                if (m != 0) {
                    MDF_ControlApplySet_C((MDF*)m, 0);
                }
                m = OBJ_MDFGet_C(m_obj, 0x14, VL(0x15c));
                if (m != 0) {
                    COB_SetRaycastSensitive_C((MDF*)m, 0, 0);
                    MDF_IDSet_C((MDF*)m, 0);
                }
            }
            if (VL(0x24) != 0 && VL(0x18) != 0) {
                OBJ_RotateLocalY_C(VO(0x20), f31);
                ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Fire_AtFather(ObjMe(), VL(0x24), object(), ObjFromPtr(VO(0x20)));
            }
            m = OBJ_MDFGet_C(m_obj, 0x16, 0);
            if (m != 0) {
                SND_Play_C((SNK*)m, VL(0x2c), (OBJ*)SCR_ObjMe_C(), 0);
            }
            m = OBJ_MDFGet_C((OBJ*)lbl_1_bss_1028.m_handle, 0, 0);
            if (m != 0) {
                ((RS2_SliceVolumeManager_libs*)SCR_go_GetNativeObject((SCR*)m))->SliceVolumeManager_FakeIsDestroyed(ObjMe());
            }
        } else {
            Woodman_Sfx_WrongHit();
            Woodman_Shake();
        }
    } else {
        S_DamageContext* d = (S_DamageContext*)((char*)m_vars + 0x70);
        d->o0 = ctx.o0;
        d->w04 = ctx.w04;
        d->w08 = ctx.w08;
        d->w0C = ctx.w0C;
        d->w10 = ctx.w10;
        d->w14 = ctx.w14;
        d->w18 = ctx.w18;
        d->w1C = ctx.w1C;
        d->w20 = ctx.w20;
        d->w24 = ctx.w24;
        d->w28 = ctx.w28;
        d->w2C = ctx.w2C;
        d->f30 = ctx.f30;
        d->f34 = ctx.f34;
        d->f38 = ctx.f38;
        d->f3C = ctx.f3C;
        d->v40 = ctx.v40;
        d->v4C = ctx.v4C;
        d->v58 = ctx.v58;
        d->f64 = ctx.f64;
        d->w68 = ctx.w68;
        d->w6C = ctx.w6C;
        d->result = ctx.result;
        VL(0xe8) = 0;
        Woodman_Sfx_Hit();
        Woodman_Shake();
    }
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_UpdateTargetting() {
    SCR2CPP_Context ctx(m_scr);
    if (VL(0x40) == 0) {
        if (VL(0x3c) != 0) {
            ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))->TgtMgr_RemoveTarget(ObjMe());
            VL(0x3c) = 0;
        }
        return;
    } else {
        float d = OBJ_Dist_C(m_obj, (OBJ*)lbl_1_bss_102C.m_handle);
        if (VL(0x3c) == 0 && d < VF(0x44)) {
            ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))->TgtMgr_AddTarget(ObjMe(), VL(0x40));
            VL(0x3c) = 1;
        } else if (VL(0x3c) != 0 && d > VF(0x44)) {
            ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))->TgtMgr_RemoveTarget(ObjMe());
            VL(0x3c) = 0;
        }
    }
}

// ---------------------------------------------------------------------------
float RS2_Woodman_libs::Actor_GetSnapDistance() {
    SCR2CPP_Context ctx(m_scr);
    float r = VF(0x48);
    return r;
}

// ---------------------------------------------------------------------------
// NONMATCHING: 99.9% local vector stack-slot order differs
vector RS2_Woodman_libs::Actor_GetLookAtPos() {
    SCR2CPP_Context ctx(m_scr);
    vector p;
    vector g;
    MTH_VecLocalToGlobal_C(m_obj, &VV(0x4c), &g);
    OBJ_PosGet_C(m_obj, &p);
    return p + g;
}

// ---------------------------------------------------------------------------
// NONMATCHING: 99.9% local vector stack-slot order differs
vector RS2_Woodman_libs::Actor_GetPointingZoneCenter() {
    SCR2CPP_Context ctx(m_scr);
    vector p;
    vector g;
    MTH_VecLocalToGlobal_C(m_obj, &VV(0x4c), &g);
    OBJ_PosGet_C(m_obj, &p);
    return p + g;
}

// ---------------------------------------------------------------------------
// NONMATCHING: 99.9% local vector stack-slot order differs
vector RS2_Woodman_libs::Actor_GetTargettingFeedbackCenter() {
    SCR2CPP_Context ctx(m_scr);
    vector p;
    vector g;
    vector a = VV(0x4c) + VV(0x58);
    MTH_VecLocalToGlobal_C(m_obj, &a, &g);
    OBJ_PosGet_C(m_obj, &p);
    return p + g;
}

// ---------------------------------------------------------------------------
float RS2_Woodman_libs::Actor_GetPointingZoneRadius() {
    SCR2CPP_Context ctx(m_scr);
    float r = VF(0x68);
    return r;
}

// ---------------------------------------------------------------------------
float RS2_Woodman_libs::Actor_GetCursorAttractionPower() {
    SCR2CPP_Context ctx(m_scr);
    float r = VF(0x64);
    return r;
}

// ---------------------------------------------------------------------------
float RS2_Woodman_libs::Actor_GetAutoLockingRange() {
    SCR2CPP_Context ctx(m_scr);
    float r = VF(0x6c);
    return r;
}

// ---------------------------------------------------------------------------
long RS2_Woodman_libs::Woodman_GetFirstCutDir() {
    SCR2CPP_Context ctx(m_scr);
    long r = VL(0x1cc);
    return r;
}

// ---------------------------------------------------------------------------
long RS2_Woodman_libs::Woodman_GetSecondCutDir() {
    SCR2CPP_Context ctx(m_scr);
    long r = VL(0x1d0);
    return r;
}

// ---------------------------------------------------------------------------
long RS2_Woodman_libs::Woodman_DestroyUnregister(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (OBJ_IsDying_C((OBJ*)lbl_1_bss_1028.m_handle) == 0) {
        void* mdf = OBJ_MDFGet_C((OBJ*)lbl_1_bss_1028.m_handle, 0, 0);
        if (mdf != 0) {
            ((RS2_SliceVolumeManager_libs*)SCR_go_GetNativeObject((SCR*)mdf))->SliceVolumeManager_Unregister(VL(0xe4));
        }
    }
    return 1;
}

// ---------------------------------------------------------------------------
long RS2_Woodman_libs::TRIGGER_Woodman_DestroyUnregister(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Woodman_libs*)self)->Woodman_DestroyUnregister(stk);
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_Base_StaticInit() {
    unsigned long hi = 0x1d300000;
    unsigned long* p = (unsigned long*)&lbl_1_bss_1028;
    p[2] = (unsigned long)LOA_pt_KeySearchRealAddress(hi + 0x14f1, 0);
    p[1] = (unsigned long)LOA_pt_KeySearchRealAddress(0x0830030c, 0);
    p[0] = (unsigned long)LOA_pt_KeySearchRealAddress(hi + 0x1111, 0);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
RS2_Woodman_libs::~RS2_Woodman_libs() {
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::StaticInit() {
    Woodman_Anim_StaticInit();
    Woodman_Base_StaticInit();
    Woodman_Public_StaticInit();
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Init(SCR* scr) {
    m_animUnk3C = Woodman_Anim_Init(scr);
    m_baseUnk40 = Woodman_Base_Init(scr);
    m_pubUnk44 = Woodman_Public_Init(scr);
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_Anim_StaticInit() {
}

// ---------------------------------------------------------------------------
long RS2_Woodman_libs::Woodman_Anim_Init(SCR* scr) {
    return 0;
}

// ---------------------------------------------------------------------------
long RS2_Woodman_libs::Woodman_Base_Init(SCR* scr) {
    return 0;
}


// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_Public_StaticInit() {
}


// ---------------------------------------------------------------------------
long RS2_Woodman_libs::Woodman_Public_Init(SCR* scr) {
    return 0;
}


// ---------------------------------------------------------------------------
RS2_Woodman_libs::RS2_Woodman_libs(SCR* scr) : RS2_Actor(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

