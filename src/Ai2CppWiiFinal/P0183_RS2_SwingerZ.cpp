#include "ai2cpp/interfaces.h"

struct MDF;
float TIME_GetDT_C();
long MTH_FloatNullEpsilon_C(float);
float MTH_FloatAbs_C(float);
float MTH_FloatSign_C(float);
void MDF_ControlApplySet_C(MDF*, long);
void OBJ_RotateLocalZ_C(OBJ*, float);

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
    virtual long Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual long Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual long Actor_DamageContextOut_Reset();
    virtual long Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual long Actor_SetGameMatId(long);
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
    virtual long Actor_SetLastCheckWall(float);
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
};

class RS2_SwingerZ_libs : public RS2_Actor {
public:
    void* m_vars;   // 0x30
    void* m_initVars;   // 0x34
    void* m_staticVars;   // 0x38
    void* m_SwingerZ_Functions_Init_3c;   // 0x3C
    RS2_SwingerZ_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SwingerZ_libs();
    virtual void Actor_TakeDamage(S_DamageContext);
};

// Swinger vars (m_initVars of RS2_SwingerZ): floats at 0x8..0x1C
struct RS2_SwingerZ_Vars {
    char p0[8];
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    float f1C;
};

class RS2_SwingerZ : public RS2_SwingerZ_libs {
public:
    void* m_vars;   // 0x40
    void* m_initVars;   // 0x44
    void* m_staticVars;   // 0x48
    RS2_SwingerZ(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SwingerZ();
    long _SwingerZ_Loop();
    static long TRACK_SwingerZ_Loop(void* self, unsigned long);
    static RS2_SwingerZ* Create(SCR* scr);
};

// __ct__17RS2_SwingerZ_libsFP3SCR and StaticInit of the _libs class live in another file.

#define SZV ((RS2_SwingerZ_Vars*)m_initVars)

long RS2_SwingerZ::_SwingerZ_Loop() {
    RS2_SwingerZ_Vars* sv = SZV;
    float dt = TIME_GetDT_C();
    float t = sv->f14 * sv->f8;
    sv->f14 = sv->f14 - t * dt;
    if (MTH_FloatNullEpsilon_C(SZV->f14)) {
        MDF_ControlApplySet_C((MDF*)m_scr, 0);
    }
    if (!MTH_FloatNullEpsilon_C(SZV->f10)) {
        if (MTH_FloatAbs_C(SZV->f18) > SZV->f1C) {
            OBJ* obj = m_obj;
            float s = -1.0f * MTH_FloatSign_C(SZV->f18);
            float dd = MTH_FloatAbs_C(SZV->f18) - SZV->f1C;
            OBJ_RotateLocalZ_C(obj, dd * s);
            SZV->f18 = SZV->f1C * MTH_FloatSign_C(SZV->f18);
            SZV->f14 = 0.6f * (-SZV->f14);
        }
    }
    RS2_SwingerZ_Vars* sv2 = SZV;
    dt = TIME_GetDT_C();
    sv2->f18 = sv2->f14 * dt + sv2->f18;
    OBJ* obj2 = m_obj;
    float dt2 = TIME_GetDT_C();
    OBJ_RotateLocalZ_C(obj2, SZV->f14 * dt2);
    return 2;
}

long RS2_SwingerZ::TRACK_SwingerZ_Loop(void* self, unsigned long) {
    return ((RS2_SwingerZ*)self)->_SwingerZ_Loop();
}

RS2_SwingerZ::RS2_SwingerZ(SCR* scr) : RS2_SwingerZ_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_SwingerZ::~RS2_SwingerZ() {}

RS2_SwingerZ* RS2_SwingerZ::Create(SCR* scr) { return new RS2_SwingerZ(scr); }

void RS2_SwingerZ::StaticInit() { RS2_SwingerZ_libs::StaticInit(); }

void RS2_SwingerZ::Init(SCR* scr) {}

#pragma warning off (10184)
Damage_LIB* RS2_SwingerZ::Cast_Damage_LIB() { return this; }
CheckPoint_LIB* RS2_SwingerZ::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_SwingerZ::Cast_Message_LIB() {}
Ingredient_LIB* RS2_SwingerZ::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_SwingerZ::Cast_Quest_LIB() {}
#pragma warning reset (10184)
