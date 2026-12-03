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

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_AnimUpSet(long a, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    vector h;
    OBJ_HorizonGet_C(m_obj, &h);
    VV(0x184) = h * MTH_FloatRand_C(3.0f, 3.5f);
    VF(0x190) = MTH_FloatRand_C(4.712389f, 9.424778f);
    float r = MTH_FloatRand_C(1.0471976f, 0.5235988f);
    if (a == 0) {
        VV(0x184) = -VV(0x184);
        r = -r;
        VF(0x190) = -VF(0x190);
    }
    if (c != 0) {
        VF(0x184) = VF(0x184) * 1.5f;
        VF(0x188) = VF(0x188) * 1.5f;
        VF(0x18c) = VF(0x18c) * 1.5f;
        VF(0x190) = VF(0x190) * 1.8f;
    }
    if (b == 0) {
        vector sight;
        OBJ_SightGet_C(m_obj, &sight);
        vector t;
        MTH_VecRotate_C(&VV(0x184), r, &sight, &t);
        VV(0x184) = t;
        VF(0x184) = VF(0x184) * 1.3f;
        VF(0x188) = VF(0x188) * 1.3f;
        VF(0x18c) = VF(0x18c) * 1.3f;
    } else if (b == 1) {
        vector sight;
        OBJ_SightGet_C(m_obj, &sight);
        vector t;
        MTH_VecRotate_C(&VV(0x184), r * 0.5f, &sight, &t);
        VV(0x184) = t;
    }
    VF(0x194) = 3.0f;
}

// ---------------------------------------------------------------------------
void RS2_Woodman_libs::Woodman_AnimMidSet(long a, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    vector h;
    OBJ_HorizonGet_C(m_obj, &h);
    VV(0x19c) = h * MTH_FloatRand_C(3.0f, 3.5f);
    VF(0x1a8) = MTH_FloatRand_C(4.712389f, 9.424778f);
    float r = MTH_FloatRand_C(1.0471976f, 0.5235988f);
    if (a == 0) {
        VV(0x19c) = -VV(0x19c);
        r = -r;
        VF(0x1a8) = -VF(0x1a8);
    }
    if (c != 0) {
        VF(0x19c) = VF(0x19c) * 1.5f;
        VF(0x1a0) = VF(0x1a0) * 1.5f;
        VF(0x1a4) = VF(0x1a4) * 1.5f;
        VF(0x1a8) = VF(0x1a8) * 1.8f;
    }
    if (b == 0) {
        vector sight;
        OBJ_SightGet_C(m_obj, &sight);
        vector t;
        MTH_VecRotate_C(&VV(0x19c), r, &sight, &t);
        VV(0x19c) = t;
        VF(0x19c) = VF(0x19c) * 1.3f;
        VF(0x1a0) = VF(0x1a0) * 1.3f;
        VF(0x1a4) = VF(0x1a4) * 1.3f;
    } else if (b == 1) {
        vector sight;
        OBJ_SightGet_C(m_obj, &sight);
        vector t;
        MTH_VecRotate_C(&VV(0x19c), r * 0.5f, &sight, &t);
        VV(0x19c) = t;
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
            VF(0x178) = VF(0x178) * 0.5f;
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
    vector g(0.0f, 0.0f, -5.8f);
    VV(0x184) += g * dt;
    vector p;
    OBJ_PosGet_C(VO(0x4), &p);
    vector d = VV(0x184) * dt;
    vector e = p + d;
    OBJ_PosSet_C(VO(0x4), &e);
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
    vector g(0.0f, 0.0f, -5.8f);
    VV(0x19c) += g * dt;
    vector p;
    OBJ_PosGet_C(VO(0x8), &p);
    vector d = VV(0x19c) * dt;
    vector e = p + d;
    OBJ_PosSet_C(VO(0x8), &e);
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
