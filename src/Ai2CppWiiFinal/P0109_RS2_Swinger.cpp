#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"



class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0xC];   // unknown members up to 0x24
    // own part ends at 0x24 (virtual Root starts there in a standalone object)
    RS2_Actor_libs(SCR* scr);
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
};

class RS2_Actor : public RS2_Actor_libs {
public:
    void* m_vars;   // 0x24
    void* m_initVars;   // 0x28
    void* m_staticVars;   // 0x2C
    // own part ends at 0x30 (virtual Root starts there in a standalone object)
    RS2_Actor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
};


struct SCR_tt_Function_;
struct MDF;
struct ViD_tt_Stock_;
#include "ai2cpp/damage.h"

class RS2_Swinger_libs : public RS2_Actor {
public:
    void* m_vars;   // 0x30
    void* m_initVars;   // 0x34
    void* m_staticVars;   // 0x38
    void* m_fnInit;   // 0x3C
    void* m_publicInit;   // 0x40
    RS2_Swinger_libs(SCR* scr);
    virtual ~RS2_Swinger_libs();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Swinger_Impulse(vector, vector);
    virtual void Swinger_WindSet(vector);
    void Swinger_Snd_Start(float f);
    void Swinger_Snd_Set(float f);
    void Swinger_Snd_Stop();
    static void StaticInit();
};

class RS2_Swinger : public RS2_Swinger_libs {
public:
    void* m_vars;   // 0x44
    void* m_initVars;   // 0x48
    void* m_staticVars;   // 0x4C
    RS2_Swinger(SCR* scr);
    virtual ~RS2_Swinger();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    long _Swinger_Loop();
    static long TRACK_Swinger_Loop(void* self, unsigned long);
    static RS2_Swinger* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define IVF(off) (*(float*)((char*)m_initVars + (off)))
#define IVL(off) (*(long*)((char*)m_initVars + (off)))
#define IVV(off) (*(vector*)((char*)m_initVars + (off)))
#define VFL(off) (*(float*)((char*)m_vars + (off)))


float TIME_GetDT_C();
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
long MTH_FloatNullEpsilon_C(float f);
float MTH_FloatATan2_C(float a, float b);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
void MTH_VecRotate_C(MTH_tt_Vector3* v, float angle, MTH_tt_Vector3* axis, MTH_tt_Vector3* out);
float MTH_FloatMin_C(float, float);
void OBJ_RotateLocalX_C(OBJ* o, float f);
void OBJ_RotateLocalY_C(OBJ* o, float f);
void OBJ_RotateLocalZ_C(OBJ* o, float f);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MDF_ControlApplySet_C(MDF* m, long v);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);

inline vector ScaleBy(const vector& v, float f) { return vector(v.x * f, v.y * f, v.z * f); }
inline vector NormedOf(vector& a) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&r); return r; }
inline void SubVecX(vector& a, const vector& b) { a.x = a.x - b.x; }
inline void SubVecY(vector& a, const vector& b) { a.y = a.y - b.y; }
inline void SubVecZ(vector& a, const vector& b) { a.z = a.z - b.z; }
inline void SubVec(vector& a, const vector& b) { SubVecX(a, b); SubVecY(a, b); SubVecZ(a, b); }
inline float AngleOf(const vector& a, const vector& b, const vector& c) { return MTH_VecAngle_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c); }
inline vector RotatedOf(vector& v, float ang, const vector& axis) { vector r; MTH_VecRotate_C((MTH_tt_Vector3*)&v, ang, (MTH_tt_Vector3*)&axis, (MTH_tt_Vector3*)&r); return r; }

long RS2_Swinger::_Swinger_Loop() {
    vector v140(-IVF(0x28), -IVF(0x2c), -IVF(0x30));
    float norm = MTH_VecNorm_C((MTH_tt_Vector3*)&IVV(0x28)) / 10.0f;
    float dt = TIME_GetDT_C();
    float s;
    if (norm > 0.6f) {
        s = 1.0f - (norm - 0.6f) / 0.4f;
    } else {
        s = 1.0f;
    }
    float g = 9.8f * s;
    IVV(0x4c) = IVV(0x4c) - IVV(0x4c) * dt;
    IVV(0x40) = IVV(0x40) + (IVV(0x4c) + v140 * g + (IVV(0x58) - IVV(0x28))) * dt;
    IVV(0x40) = IVV(0x40) - IVV(0x40) * IVF(0x10) * dt;
    IVV(0x28) = IVV(0x28) + IVV(0x40) * dt;
    if (!MTH_FloatNullEpsilon_C(VFL(0x4))) {
        if (MTH_VecNorm_C((MTH_tt_Vector3*)&IVV(0x28)) / 10.0f > VFL(0x4)) {
            vector t134;
            MTH_VecNormalize_C((MTH_tt_Vector3*)&IVV(0x28), (MTH_tt_Vector3*)&t134);
            IVV(0x28) = ScaleBy(t134 * VFL(0x4), 10.0f);
            float ang = AngleOf(t134, NormedOf(IVV(0x40)), vector(0.0f, 0.0f, 1.0f));
            IVV(0x40) = ScaleBy(RotatedOf(IVV(0x40), 2.0f * ang + 3.1415927f, vector(0.0f, 0.0f, 1.0f)), 0.6f);
        }
    }
    if (MTH_VecNorm_C((MTH_tt_Vector3*)&IVV(0x28)) > 10.0f) {
        SubVec(IVV(0x28), ScaleBy(ScaleBy(NormedOf(IVV(0x28)), 2.0f), 10.0f));
    }
    IVV(0x34) = IVV(0x28);
    OBJ_SightSet_C(m_obj, (MTH_tt_Vector3*)&IVV(0x64), (MTH_tt_Vector3*)&IVV(0x70));
    if (MTH_VecNorm_C((MTH_tt_Vector3*)&IVV(0x28)) < 0.01f) {
        if (MTH_VecNorm_C((MTH_tt_Vector3*)&IVV(0x40)) < 0.01f) {
            Swinger_Snd_Stop();
            MDF_ControlApplySet_C((MDF*)m_scr, 0);
            goto END;
        }
    }
    long mode = IVL(0x08);
    if (mode == 2) {
        OBJ_RotateLocalX_C(m_obj, 3.1415927f * (IVF(0x2c) / 10.0f));
    } else if (mode == 1) {
        OBJ_RotateLocalY_C(m_obj, 3.1415927f * (-IVF(0x2c) / 10.0f));
    } else {
        float ang;
        if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&IVV(0x28))) {
            ang = 0.0f;
        } else {
            vector t128;
            t128 = NormedOf(IVV(0x28));
            ang = MTH_FloatATan2_C(t128.y, t128.x);
        }
        OBJ_RotateLocalZ_C(m_obj, ang);
        float nr = MTH_VecNorm_C((MTH_tt_Vector3*)&IVV(0x28)) / 10.0f;
        OBJ_RotateLocalY_C(m_obj, 3.1415927f * -nr);
        OBJ_RotateLocalZ_C(m_obj, -ang);
    }
    float s2 = MTH_VecNorm_C((MTH_tt_Vector3*)&IVV(0x40)) / 20.0f;
    Swinger_Snd_Set(30.0f * MTH_FloatMin_C(s2, 1.0f));
END:
    return 2;
}

long RS2_Swinger::TRACK_Swinger_Loop(void* self, unsigned long) {
    return ((RS2_Swinger*)self)->_Swinger_Loop();
}

RS2_Swinger::RS2_Swinger(SCR* scr) : RS2_Swinger_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Swinger::~RS2_Swinger() {}

RS2_Swinger* RS2_Swinger::Create(SCR* scr) { return new RS2_Swinger(scr); }

void RS2_Swinger::StaticInit() { RS2_Swinger_libs::StaticInit(); }

void RS2_Swinger::Init(SCR* scr) {}


#pragma push
#pragma warning off (10184)
Quest_LIB* RS2_Swinger::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Swinger::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Swinger::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_Swinger::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_Swinger::Cast_Damage_LIB() { return this; }
#pragma pop
