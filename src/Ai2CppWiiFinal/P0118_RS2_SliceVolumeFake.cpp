#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

// Parent chain (declarations only, from tools/classgen.py RS2_SliceVolumeFake)
class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0xC];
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
    RS2_Actor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
};

class RS2_SliceVolumeFake_libs : public RS2_Actor, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;   // 0x38
    void* m_initVars;   // 0x3C
    void* m_staticVars;   // 0x40
    char m_pad44[0x10];
    RS2_SliceVolumeFake_libs(SCR* scr);
    virtual ~RS2_SliceVolumeFake_libs();
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    void SVF_UpdateTargetting();
    static void StaticInit();
};

class RS2_SliceVolumeFake : public RS2_SliceVolumeFake_libs {
public:
    void* m_vars;   // 0x54
    void* m_initVars;   // 0x58
    void* m_staticVars;   // 0x5C
    RS2_SliceVolumeFake(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SliceVolumeFake();
    static RS2_SliceVolumeFake* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _SliceVolumeFake_Loop();
    static long TRACK_SliceVolumeFake_Loop(void* self, unsigned long);
    long _SliceVolumeFake_AccessoriesUpdate();
    static long TRACK_SliceVolumeFake_AccessoriesUpdate(void* self, unsigned long);
};

extern void* lbl_1_bss_43C;
object lbl_1_bss_438;  // constructed by this unit's static initializer (fn_1_AA5CC)
#define lbl_1_bss_438 (*(void**)&lbl_1_bss_438)
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

long RS2_SliceVolumeFake::_SliceVolumeFake_Loop() {
    SVF_UpdateTargetting();
    return 2;
}

long MTH_IntRand_C(long a, long b);
float MTH_FloatRand_C(float a, float b);
float MTH_FloatMin_C(float a, float b);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_ObjMe_C();
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* v, MTH_tt_Vector3* w);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void MTH_VecRotate_C(MTH_tt_Vector3* v, float angle, MTH_tt_Vector3* axis, MTH_tt_Vector3* out);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void OBJ_RotateLocalX_C(OBJ* o, float a);
void OBJ_RotateLocalY_C(OBJ* o, float a);
void OBJ_ScaleSet_C(OBJ* o, float x, float y, float z);
struct SCR_tt_Function_;
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);

class RS2_SliceVolumeManager_libs {
public:
    object SliceVolumeManager_AccessoryRequest(object me);
    object SliceVolumeManager_AccessoryFixeRequest(object me);
};

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

inline vector SVF_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector SVF_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
// A vector built inline (init-list ctor: small enough for -inline auto, unlike vector(x,y,z)).
struct SVF_V3 { float x, y, z; SVF_V3(float h) : x(0.0f), y(0.0f), z(h) {} };
inline const vector& SVF_AsVec(const SVF_V3& v) { return *(const vector*)&v; }
inline vector SVF_Rotate(const vector& v, float a, const vector& axis) { vector r; MTH_VecRotate_C((MTH_tt_Vector3*)&v, a, (MTH_tt_Vector3*)&axis, (MTH_tt_Vector3*)&r); return r; }
inline float SVF_Distance(const vector& a, const vector& b) { return MTH_VecDistance_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b); }
inline void SVF_SightSet(OBJ* o, const vector& s, const vector& b) { OBJ_SightSet_C(o, (MTH_tt_Vector3*)&s, (MTH_tt_Vector3*)&b); }

inline long SVF_IsSet(const object& o) { return (long)o.m_handle != 0; }
// NONMATCHING: 98.9% second loop: acc handle and ok flag saved registers swapped (r30/r27); logic verified
long RS2_SliceVolumeFake::_SliceVolumeFake_AccessoriesUpdate() {
    long nAcc = MTH_IntRand_C(2, 4);
    long i;
    long j;
    OBJ* mdf = OBJ_MDFGet_C((OBJ*)lbl_1_bss_438, 0, 0);
    object accs[6];
    long j2;
    long ok2;
    long nFixe;
    long count = 0;
    long ok;
    float ang;
    float h;
    float scale;
    float dist;
    vector newPos;
    if (nAcc == 2) {
        nFixe = 3;
    } else {
        nFixe = MTH_IntRand_C(2, 4);
    }
    for (i = 0; i < nFixe; i++) {
        object acc;
        acc = ((RS2_SliceVolumeManager_libs*)SCR_go_GetNativeObject((SCR*)mdf))->SliceVolumeManager_AccessoryFixeRequest(ObjMe());
        if (!SVF_IsSet(acc)) break;
        ok = 0;
        while (ok == 0) {
            ok = 1;
            ang = MTH_FloatRand_C(0.0f, 6.2831855f);
            h = MTH_FloatRand_C(0.3f, 2.7f);
            if (nFixe == 1) {
                while (h > 1.2f && h < 1.7f) {
                    h = MTH_FloatRand_C(0.3f, 2.7f);
                }
            } else if (i < 2) {
                while (h > 1.2f) {
                    h = MTH_FloatRand_C(0.3f, 1.2f);
                }
            } else {
                while (h < 1.7f) {
                    h = MTH_FloatRand_C(1.7f, 2.7f);
                }
            }
            scale = (1.0f - (h - 0.3f) / 6.6f) * MTH_FloatRand_C(1.0f, 1.45f);
            if (h > 1.6f) {
                dist = 0.12f - 0.06f * ((h - 1.6f) / 2.0f);
            } else {
                dist = 0.06f * (h / 1.6f) + 0.06f;
            }
            newPos = SVF_PosOf(m_obj) + SVF_AsVec(SVF_V3(h)) + SVF_Rotate(SVF_SightOf(m_obj), ang, vector(0.0f, 0.0f, 1.0f)) * dist;
            for (j = 0; j < count; j++) {
                if (SVF_Distance(newPos, SVF_PosOf((OBJ*)accs[j].m_handle)) < 0.3f) {
                    ok = 0;
                }
            }
        }
        if (scale < 0.45f) {
            scale = 0.45f;
        }
        OBJ_PosSet_C((OBJ*)acc.m_handle, &newPos);
        SVF_SightSet((OBJ*)acc.m_handle, -SVF_Rotate(SVF_SightOf(m_obj), ang, vector(0.0f, 0.0f, 1.0f)), vector(0.0f, 0.0f, 1.0f));
        OBJ_ControlRenderSet_C((OBJ*)acc.m_handle, 1);
        OBJ_RotateLocalX_C((OBJ*)acc.m_handle, MTH_FloatRand_C(-0.1f, -0.5235988f));
        OBJ_RotateLocalY_C((OBJ*)acc.m_handle, MTH_FloatRand_C(-3.1415927f, 3.1415927f));
        OBJ_ScaleSet_C((OBJ*)acc.m_handle, scale, scale, MTH_FloatMin_C(scale, 1.0f));
        accs[count] = acc;
        count++;
    }
    for (i = 0; i < nAcc; i++) {
        object acc;
        acc = ((RS2_SliceVolumeManager_libs*)SCR_go_GetNativeObject((SCR*)mdf))->SliceVolumeManager_AccessoryRequest(ObjMe());
        if (!SVF_IsSet(acc)) break;
        ang = MTH_FloatRand_C(0.0f, 6.2831855f);
        h = MTH_FloatRand_C(0.3f, 3.6f);
        scale = (1.0f - (h - 0.3f) / 6.6f) * MTH_FloatRand_C(1.0f, 1.35f);
        ok2 = 0;
        while (ok2 == 0) {
            ok2 = 1;
            ang = MTH_FloatRand_C(0.0f, 6.2831855f);
            h = MTH_FloatRand_C(0.6f, 3.6f);
            scale = (1.0f - (h - 0.3f) / 6.6f) * MTH_FloatRand_C(1.0f, 1.35f);
            if (h > 1.6f) {
                dist = 0.18f - 0.06f * ((h - 1.6f) / 2.0f);
            } else {
                dist = 0.06f * (h / 1.6f) + 0.12f;
            }
            newPos = SVF_PosOf(m_obj) + SVF_AsVec(SVF_V3(h)) + SVF_Rotate(SVF_SightOf(m_obj), ang, vector(0.0f, 0.0f, 1.0f)) * dist;
            for (j2 = 0; j2 < count; j2++) {
                if (SVF_Distance(newPos, SVF_PosOf((OBJ*)accs[j2].m_handle)) < 0.3f) {
                    ok2 = 0;
                }
            }
        }
        OBJ_PosSet_C((OBJ*)acc.m_handle, &newPos);
        SVF_SightSet((OBJ*)acc.m_handle, -SVF_Rotate(SVF_SightOf(m_obj), ang, vector(0.0f, 0.0f, 1.0f)), vector(0.0f, 0.0f, 1.0f));
        OBJ_ControlRenderSet_C((OBJ*)acc.m_handle, 1);
        OBJ_RotateLocalX_C((OBJ*)acc.m_handle, MTH_FloatRand_C(-0.25f, 0.25f));
        OBJ_RotateLocalY_C((OBJ*)acc.m_handle, MTH_FloatRand_C(-3.1415927f, 3.1415927f));
        OBJ_ScaleSet_C((OBJ*)acc.m_handle, scale, scale, scale);
        accs[count] = acc;
        count++;
    }
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_43C);
    return 2;
}

long RS2_SliceVolumeFake::TRACK_SliceVolumeFake_Loop(void* self, unsigned long) {
    ((RS2_SliceVolumeFake*)self)->SVF_UpdateTargetting();
    return 2;
}

long RS2_SliceVolumeFake::TRACK_SliceVolumeFake_AccessoriesUpdate(void* self, unsigned long) {
    return ((RS2_SliceVolumeFake*)self)->_SliceVolumeFake_AccessoriesUpdate();
}

RS2_SliceVolumeFake::RS2_SliceVolumeFake(SCR* scr) : RS2_SliceVolumeFake_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_SliceVolumeFake::~RS2_SliceVolumeFake() {}

RS2_SliceVolumeFake* RS2_SliceVolumeFake::Create(SCR* scr) { return new RS2_SliceVolumeFake(scr); }

void RS2_SliceVolumeFake::StaticInit() {
    RS2_SliceVolumeFake_libs::StaticInit();
    lbl_1_bss_43C = LOA_pt_KeySearchRealAddress(0x1d301197, 0);
    lbl_1_bss_438 = LOA_pt_KeySearchRealAddress(0x1d301111, 0);
}

void RS2_SliceVolumeFake::Init(SCR* scr) {}

Damage_LIB* RS2_SliceVolumeFake::Cast_Damage_LIB() { return this; }
CheckPoint_LIB* RS2_SliceVolumeFake::Cast_CheckPoint_LIB() { return this; }
Message_LIB* RS2_SliceVolumeFake::Cast_Message_LIB() { return this; }
Ingredient_LIB* RS2_SliceVolumeFake::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_SliceVolumeFake::Cast_Quest_LIB() {}
