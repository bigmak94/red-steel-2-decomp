#include "ai2cpp/scr2cpp.h"

// Raw member access at a fixed byte offset.
#define P0009_FLD(type, p, off) (*(type*)((char*)(p) + (off)))
#define RECF(type, off) P0009_FLD(type, m_x58, P0009_FLD(long, m_x54, 0xdc) * 0x58 + (off))

long MTH_IntModulo_C(long a, long b);
long OBJ_KeyGet_C(OBJ* obj);
void DBG_TraceString_C(SCR* scr, long a, char* s);
extern char lbl_1_rodata_188[];
extern char lbl_1_rodata_270[];
extern char lbl_1_rodata_13C[];
extern char lbl_1_rodata_23C[];
extern char lbl_1_rodata_250[];
extern char lbl_1_rodata_260[];
extern char lbl_1_rodata_130[];
extern char lbl_1_rodata_154[];
extern char lbl_1_rodata_168[];
extern char lbl_1_rodata_178[];
extern char lbl_1_rodata_370[];
extern char lbl_1_rodata_384[];
extern char lbl_1_rodata_398[];
extern char lbl_1_rodata_3A8[];
extern char lbl_1_rodata_3BC[];
extern char lbl_1_rodata_3D4[];
extern char lbl_1_rodata_3EC[];
extern char lbl_1_rodata_400[];
extern char lbl_1_rodata_418[];
extern char lbl_1_rodata_430[];
extern char lbl_1_rodata_448[];
extern char lbl_1_rodata_460[];
extern char lbl_1_rodata_478[];
extern char lbl_1_rodata_490[];
extern char lbl_1_rodata_4AC[];
extern char lbl_1_rodata_4C8[];
extern char lbl_1_rodata_4E0[];
extern char lbl_1_rodata_4EC[];
extern char lbl_1_rodata_27C[];
extern char lbl_1_rodata_294[];
extern char lbl_1_rodata_2B0[];
extern char lbl_1_rodata_2C4[];
extern char lbl_1_rodata_2E0[];
extern char lbl_1_rodata_300[];
extern char lbl_1_rodata_320[];
extern char lbl_1_rodata_33C[];
extern char lbl_1_rodata_350[];
extern char lbl_1_rodata_1B0[];
extern char lbl_1_rodata_1BC[];
extern char lbl_1_rodata_1CC[];
extern char lbl_1_rodata_1D8[];
extern char lbl_1_rodata_1E8[];
extern char lbl_1_rodata_1F0[];
extern char lbl_1_rodata_200[];
extern char lbl_1_rodata_210[];
extern char lbl_1_rodata_220[];
long MATANIM_SUBTEX_SetInt_C(long a, long b, long c, long d, long e);
long OBJ_IsRender_C(OBJ* obj);
long MAT_KeyGet_C(K3D_material* mat);
K3D_material* VIS_MaterialGet_C(VIS* vis);
long MATANIM_CreateGlobalAnim_C(long key, long idx);
void OBJ_ControlRenderSet_C(OBJ* obj, long v);
float SCR_DataSetFloatGet_C(SCR* scr, long id, char* name, long dflt, long& out);
long SCR_DataSetIntGet_C(SCR* scr, long id, char* name, long dflt, long& out);
long SCR_DataSetCurveGet_C(SCR* scr, long id, char* name, long dflt, long& out);
struct SKL;
struct MTH_tt_Matrix44 { float m[16]; };
void* OBJ_MDFGet_C(OBJ* obj, long a, long b);
OBJ* SKL_ObjGetByChannel_C(SKL* skl, long ch);
void OBJ_HieSetFather_C(OBJ* child, OBJ* father);
void OBJ_RotationGetM44_C(OBJ* obj, MTH_tt_Matrix44* m);
void OBJ_RotationSetM44_C(OBJ* obj, MTH_tt_Matrix44* m);
void OBJ_ScaleSet_C(OBJ* obj, float x, float y, float z);
void MTH_VecLocalToGlobal_C(OBJ* obj, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_PosSet_C(OBJ* obj, MTH_tt_Vector3* pos);

struct S_DamageContext;
struct MTH_tt_Curve;
float MTH_FloatBlend_C(float a, float b, float t);
float MTH_FloatRand_C(float a, float b);
float MTH_FloatCurve_C(MTH_tt_Curve* c, float v);
void MTH_VecRotate_C(MTH_tt_Vector3* axis, float ang, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long K3D_WidthGet_C();
long K3D_HeightGet_C();
float TIME_Get_C();
float TIME_GetDT_C();
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long RAY_MatIdGet_C();
void RAY_PosGet_C(MTH_tt_Vector3* out);
void RAY_NormalGet_C(MTH_tt_Vector3* out);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
class RS2_PlayerController_libs {
public:
    long PC_IsPointerValid();
};
class RS2_GunTrailManager_libs {
public:
    void AddTrail(vector a, vector b, float c);
};
class RS2_SfxManager_libs {
public:
    void SfxManager_Fx_Launch(object a, long b, object c, long d, object e, vector f, vector g, vector h, vector i, long j, float k, float l, long m);
    long SfxManager_Fx_Wpn_GetMuzzle(long a);
};
void OBJ_HorizonGet_C(OBJ* obj, MTH_tt_Vector3* out);
void* SCR_ObjMe_C();
long SKL_ObjGetByChannel_C_long(void* skl, long ch);

class RS2_Weapon_libs : public SCR2CPP_BaseModel {
public:
    char pad08[0x54 - 0x8];
    void* m_x54;   // 0x54: data block (+0x18, +0x40, +0x70, +0x74, +0x78, +0x7c, +0x80, +0x84)
    void* m_x58;   // 0x58: data block (+0x234..+0x2f0 and +0x2ac bitfield)

    // vtable slots 5..45 (the Actor_* part is inherited in the original)
    virtual ~RS2_Weapon_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual long Actor_GetHealth();
    virtual void Actor_SetHealth(long v);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long v);
    virtual void Actor_TakeDamage(S_DamageContext ctx);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long v);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long v);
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
    virtual object Actor_GetImpactAreaObject(long i);
    virtual object Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float f);
    virtual void Actor_DamageContext_Reset(S_DamageContext& ctx);
    virtual long Actor_GetValidKey(object o);
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual long Actor_CheckpointPersistancy();
    virtual void Weapon_UpgradeMeshUpdate();
    virtual void WeaponGetDataSets();
    virtual void WeaponInit();
    virtual long Weapon_GetBoneIdForMuzzle();
    virtual vector Weapon_GetTrailOffset();
    virtual vector Weapon_GetMuzzleOffset();

    static void Weapon_Checkpoints_StaticInit();
    long Weapon_Checkpoints_Init(SCR* scr);
    void Weapon_UpgradeEffect(long a, long b);
    void Weapon_UpgradeVisual(long a, long b);
    long Weapon_GetUpgradeLevel(long l);
    long Weapon_GetAmmoUpgradeLevel();
    void Weapon_AddUpgrade(long l);
    void Weapon_AddUpgradeSpecific(long l, long n);
    void Weapon_AddAmmoUpgrade();
    void Weapon_SetAmmoUpgrade(long l);
    void Weapon_ResetUpgrade();
    void Weapon_UpgradeValue(long type, float value, long flag);
    void Weapon_UpgradeInit();
    void Weapon_Activate(long a, long b);
    void Weapon_ReloadInit();
    void Weapon_MaterialInit();
    void Weapon_BasicsInit();
    void Weapon_DispersionInit();
    void Weapon_ArmFollowInit();
    vector Weapon_ComputeShootDispersion(vector v);
    void Weapon_SfxFeedbackFFShoot(vector v);
    void Weapon_SfxTrailShoot(vector a, vector b, vector c);
    long Weapon_SfxFeedbackShoot(ViD_tt_Stock_& stk);
    void Weapon_AddImpact(vector pos, long kind, object a, object b, object c, float fp);
    void Weapon_ShootDeepImpact(object a, vector b, vector c, float d);
    void Weapon_ShootRecoilImpact(object a, vector b, vector c, float d);
};

long RS2_Weapon_libs::Actor_GetValidKey(object o) {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    if (P0009_FLD(long, m_x58, 0x2b0) > 0) {
        SCR2CPP_PopContext(ctx);
        return 0x843015ef;
    }
    long key = P0009_FLD(long, m_x54, 0x18);
    if (key == 0) {
        key = OBJ_KeyGet_C(m_obj);
        SCR2CPP_PopContext(ctx);
        return key;
    }
    SCR2CPP_PopContext(ctx);
    return key;
}

void RS2_Weapon_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        P0009_FLD(long, m_x58, 0x2ac) = data[0];
        P0009_FLD(unsigned long, m_x58, 0xf0c) = (unsigned long)data[1] >> 31;
        P0009_FLD(unsigned long, m_x54, 0x78) = ((unsigned long)data[1] >> 17) & 0x3fff;
        P0009_FLD(unsigned long, m_x54, 0x74) = ((unsigned long)data[1] >> 3) & 0x3fff;
    } else {
        data[0] = P0009_FLD(long, m_x58, 0x2ac);
        data[1] = data[1] | ((P0009_FLD(unsigned long, m_x58, 0xf0c) & 1) << 31);
        data[1] = data[1] | ((P0009_FLD(unsigned long, m_x54, 0x78) & 0x3fff) << 17);
        data[1] = data[1] | ((P0009_FLD(unsigned long, m_x54, 0x74) & 0x3fff) << 3);
    }
}

long RS2_Weapon_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

void RS2_Weapon_libs::Weapon_Checkpoints_StaticInit() {
}

long RS2_Weapon_libs::Weapon_Checkpoints_Init(SCR* scr) {
    return 0;
}

// NONMATCHING: 99.9% stack slot order of the vector locals (v2c/v44 swapped; inline-wrapper variants tried, no gain)
void RS2_Weapon_libs::Weapon_UpgradeMeshUpdate() {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    void* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
    if (mdf == 0) {
        SCR2CPP_PopContext(ctx);
        return;
    }
    OBJ* obj = SKL_ObjGetByChannel_C((SKL*)mdf, P0009_FLD(long, m_x58, 0x29c));
    OBJ_HieSetFather_C(P0009_FLD(OBJ*, m_x58, 0x284), obj);
    MTH_tt_Matrix44 m1;
    OBJ_RotationGetM44_C(obj, &m1);
    OBJ_RotationSetM44_C(P0009_FLD(OBJ*, m_x58, 0x284), &m1);
    OBJ_ScaleSet_C(P0009_FLD(OBJ*, m_x58, 0x284), P0009_FLD(float, m_x58, 0x298), P0009_FLD(float, m_x58, 0x298), P0009_FLD(float, m_x58, 0x298));
    vector v2c;
    MTH_VecLocalToGlobal_C(obj, (MTH_tt_Vector3*)((char*)m_x58 + 0x28c), &v2c);
    vector v38;
    OBJ_PosGet_C(obj, &v38);
    vector v44 = v38 + v2c;
    OBJ_PosSet_C(P0009_FLD(OBJ*, m_x58, 0x284), &v44);
    OBJ_HieSetFather_C(P0009_FLD(OBJ*, m_x58, 0x288), obj);
    MTH_tt_Matrix44 m2;
    OBJ_RotationGetM44_C(obj, &m2);
    OBJ_RotationSetM44_C(P0009_FLD(OBJ*, m_x58, 0x288), &m2);
    OBJ_ScaleSet_C(P0009_FLD(OBJ*, m_x58, 0x288), P0009_FLD(float, m_x58, 0x298), P0009_FLD(float, m_x58, 0x298), P0009_FLD(float, m_x58, 0x298));
    vector v8;
    MTH_VecLocalToGlobal_C(obj, (MTH_tt_Vector3*)((char*)m_x58 + 0x28c), &v8);
    vector v14;
    OBJ_PosGet_C(obj, &v14);
    vector v20 = v14 + v8;
    OBJ_PosSet_C(P0009_FLD(OBJ*, m_x58, 0x288), &v20);
    SCR2CPP_PopContext(ctx);
}

void RS2_Weapon_libs::Weapon_UpgradeValue(long type, float value, long flag) {
    SCR2CPP_Context ctx(m_scr);
    long tmp;
    switch (type) {
    case 0:
        P0009_FLD(float, m_x54, 0x88) = value;
        if (flag != 0) {
            P0009_FLD(float, m_x54, 0x88) = 1.0f;
        }
        break;
    case 1:
        P0009_FLD(float, m_x58, 0x2b4) = value;
        if (flag != 0) {
            P0009_FLD(float, m_x58, 0x2b4) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_130, 0, tmp);
        }
        break;
    case 2:
        P0009_FLD(float, m_x58, 0x2f0) = value;
        if (flag != 0) {
            P0009_FLD(float, m_x58, 0x2f0) = 1.0f;
        }
        break;
    case 3:
        P0009_FLD(long, m_x54, 0x70) = (long)value;
        if (flag != 0) {
            P0009_FLD(long, m_x54, 0x70) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x238), lbl_1_rodata_13C, 0, tmp);
        }
        break;
    case 6:
        P0009_FLD(long, m_x54, 0x40) = (long)value;
        if (flag != 0) {
            P0009_FLD(long, m_x54, 0x40) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_154, 0, tmp);
        }
        break;
    }
}

void RS2_Weapon_libs::Weapon_UpgradeEffect(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long tmp;
    long v = 0;
    switch (a) {
    case 0:
        switch (b) {
        case -1:
            v = P0009_FLD(long, m_x58, 0x254);
            break;
        case 0:
            v = P0009_FLD(long, m_x58, 0x254);
            break;
        case 1:
            v = P0009_FLD(long, m_x58, 0x258);
            break;
        }
        break;
    case 1:
        switch (b) {
        case -1:
            v = P0009_FLD(long, m_x58, 0x25c);
            break;
        case 0:
            v = P0009_FLD(long, m_x58, 0x25c);
            break;
        case 1:
            v = P0009_FLD(long, m_x58, 0x260);
            break;
        }
        break;
    case 2:
        switch (b) {
        case -1:
            v = P0009_FLD(long, m_x58, 0x264);
            break;
        case 0:
            v = P0009_FLD(long, m_x58, 0x264);
            break;
        case 1:
            v = P0009_FLD(long, m_x58, 0x268);
            break;
        }
        break;
    case 3:
        switch (b) {
        case -1:
            v = P0009_FLD(long, m_x58, 0x26c);
            P0009_FLD(long, m_x58, 0x2a0) = SCR_DataSetIntGet_C(m_scr, v, lbl_1_rodata_168, 0, tmp);
            break;
        case 0:
            v = P0009_FLD(long, m_x58, 0x26c);
            P0009_FLD(long, m_x58, 0x2a0) = SCR_DataSetIntGet_C(m_scr, v, lbl_1_rodata_168, 0, tmp);
            break;
        }
        break;
    }
    if (v != -1 && b > -1) {
        float f = SCR_DataSetFloatGet_C(m_scr, v, lbl_1_rodata_178, 0, tmp);
        Weapon_UpgradeValue(SCR_DataSetIntGet_C(m_scr, v, lbl_1_rodata_168, 0, tmp), f, 0);
    } else if (v != -1) {
        Weapon_UpgradeValue(SCR_DataSetIntGet_C(m_scr, v, lbl_1_rodata_168, 0, tmp), 0.0f, 1);
    }
}

void RS2_Weapon_libs::Weapon_UpgradeVisual(long type, long lvl) {
    SCR2CPP_Context ctx(m_scr);
    switch (type) {
    case 0:
        switch (lvl) {
        case -1:
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 0, 1, -1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 1, 0x1a, 0);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 2, 0x1a, 0);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 0, 1, -1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 1, 2, 0);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 1, 0x1a, 0);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 2, 0x1a, 0);
            break;
        case 0:
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 0, 1, -1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 1, 0x1a, 1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 2, 0x1a, 0);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 0, 1, -1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 1, 2, 0x80);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 1, 0x1a, 1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 2, 0x1a, 0);
            break;
        case 1:
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 0, 1, -1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 1, 0x1a, 1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 2, 0x1a, 1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 0, 1, -1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 1, 2, 0xff);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 1, 0x1a, 1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 2, 0x1a, 1);
            break;
        }
        break;
    case 1:
        if (OBJ_IsRender_C(m_obj) == 0) {
            break;
        }
        Weapon_UpgradeMeshUpdate();
        switch (lvl) {
        case -1:
            OBJ_ControlRenderSet_C(P0009_FLD(OBJ*, m_x58, 0x284), 0);
            OBJ_ControlRenderSet_C(P0009_FLD(OBJ*, m_x58, 0x288), 0);
            break;
        case 0:
            OBJ_ControlRenderSet_C(P0009_FLD(OBJ*, m_x58, 0x284), 1);
            OBJ_ControlRenderSet_C(P0009_FLD(OBJ*, m_x58, 0x288), 0);
            break;
        case 1:
            OBJ_ControlRenderSet_C(P0009_FLD(OBJ*, m_x58, 0x284), 1);
            OBJ_ControlRenderSet_C(P0009_FLD(OBJ*, m_x58, 0x288), 1);
            break;
        }
        break;
    case 2:
        switch (lvl) {
        case -1:
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x278), 0, 0, 1, 0xff33588e);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x278), 0, 1, 2, 0);
            break;
        case 0:
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x278), 0, 0, 1, 0xff172e4f);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x278), 0, 1, 2, 0);
            break;
        case 1:
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x278), 0, 0, 1, 0xff13171c);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x278), 0, 1, 2, 0xff);
            break;
        }
        break;
    case 3:
        if (lvl > -1) {
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 1, 2, 0xff);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 0, 1, 0xffa0cfff);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 1, 2, 0xff);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 0, 1, 0xffa0cfff);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x27c), 0, 1, 2, 0xff);
            OBJ_ControlRenderSet_C(P0009_FLD(OBJ*, m_x58, 0x284), 1);
            OBJ_ControlRenderSet_C(P0009_FLD(OBJ*, m_x58, 0x288), 1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x278), 0, 0, 1, 0xff33588e);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x278), 0, 1, 2, 0xff);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 1, 0x1a, 1);
            MATANIM_SUBTEX_SetInt_C(P0009_FLD(long, m_x58, 0x274), 0, 2, 0x1a, 1);
        }
        break;
    }
}

long RS2_Weapon_libs::Weapon_GetUpgradeLevel(long l) {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    long s = l << 2;
    long v = 0xf << s;
    v &= P0009_FLD(long, m_x58, 0x2ac);
    v >>= s;
    if (v & 1) {
        SCR2CPP_PopContext(ctx);
        return 0;
    }
    if (v & 2) {
        SCR2CPP_PopContext(ctx);
        return 1;
    }
    SCR2CPP_PopContext(ctx);
    return -1;
}

long RS2_Weapon_libs::Weapon_GetAmmoUpgradeLevel() {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    long v = P0009_FLD(long, m_x58, 0x2ac) & 0x01f00000;
    v >>= 20;
    if (v == 0) {
        SCR2CPP_PopContext(ctx);
        return 0;
    }
    if (v & 1) {
        SCR2CPP_PopContext(ctx);
        return 1;
    }
    if (v & 2) {
        SCR2CPP_PopContext(ctx);
        return 2;
    }
    if (v & 4) {
        SCR2CPP_PopContext(ctx);
        return 3;
    }
    if (v & 8) {
        SCR2CPP_PopContext(ctx);
        return 4;
    }
    if (v & 0x10) {
        SCR2CPP_PopContext(ctx);
        return 5;
    }
    SCR2CPP_PopContext(ctx);
    return -1;
}

void RS2_Weapon_libs::Weapon_AddUpgrade(long l) {
    SCR2CPP_Context ctx(m_scr);
    long cur = Weapon_GetUpgradeLevel(l);
    if (cur > 0 || (l == 3 && cur > -1)) {
        return;
    }
    long s = cur + l * 4;
    long bit = 1 << (s + 1);
    long mask = -16;
    for (long i = 0; i < l; i++) {
        mask <<= 4;
        mask |= 0xf;
    }
    P0009_FLD(long, m_x58, 0x2ac) &= mask;
    P0009_FLD(long, m_x58, 0x2ac) |= bit;
    if (P0009_FLD(long, m_x58, 0x2b0) == 0) {
        Weapon_UpgradeVisual(l, cur + 1);
    }
    Weapon_UpgradeEffect(l, cur + 1);
}

// NONMATCHING: 98.3% register order of the mask computation (adj/q in r31/r30, original r30/r31)
void RS2_Weapon_libs::Weapon_AddUpgradeSpecific(long l, long n) {
    SCR2CPP_Context ctx(m_scr);
    long adj = -1;
    if (n != 0) adj = 0;
    long q = l / 2;
    long bit = 1 << (q * 4 + (adj + MTH_IntModulo_C(l, 2)));
    long mask = -16;
    for (long i = 0; i < q; i++) {
        mask <<= 4;
        mask |= 0xf;
    }
    P0009_FLD(long, m_x58, 0x2ac) &= mask;
    P0009_FLD(long, m_x58, 0x2ac) |= bit;
}

void RS2_Weapon_libs::Weapon_AddAmmoUpgrade() {
    SCR2CPP_Context ctx(m_scr);
    long cur = Weapon_GetAmmoUpgradeLevel();
    if (cur == -1) {
        DBG_TraceString_C(m_scr, 0, lbl_1_rodata_188);
    }
    for (long i = 0; i < 5; i++) {
        P0009_FLD(long, m_x58, 0x2ac) &= ~(1 << (i + 20));
    }
    P0009_FLD(long, m_x58, 0x2ac) |= 1 << (cur + 20);
}

void RS2_Weapon_libs::Weapon_SetAmmoUpgrade(long l) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        P0009_FLD(long, m_x58, 0x2ac) &= ~(1 << (i + 20));
    }
    if (l > 0) {
        P0009_FLD(long, m_x58, 0x2ac) |= 1 << (l + 19);
    }
}

void RS2_Weapon_libs::Weapon_BasicsInit() {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    long tmp = 0;
    if (P0009_FLD(long, m_x58, 0x234) == -1) {
        SCR2CPP_PopContext(ctx);
        return;
    }
    P0009_FLD(long, m_x54, 0x34) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_1B0, 0, tmp);
    P0009_FLD(long, m_x54, 0x38) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_1BC, 0, tmp);
    P0009_FLD(float, m_x58, 0x2b4) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_130, 0, tmp);
    P0009_FLD(float, m_x58, 0x2b8) = P0009_FLD(float, m_x58, 0x2b4);
    P0009_FLD(long, m_x54, 0x3c) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_1CC, 0, tmp);
    P0009_FLD(long, m_x54, 0x40) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_154, 0, tmp);
    P0009_FLD(float, m_x54, 0x44) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_1D8, 0, tmp);
    P0009_FLD(float, m_x54, 0x48) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_1E8, 0, tmp);
    P0009_FLD(float, m_x54, 0x4c) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_1F0, 0, tmp);
    P0009_FLD(long, m_x54, 0x50) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_200, 0, tmp);
    P0009_FLD(long, m_x54, 0x54) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_210, 0, tmp);
    P0009_FLD(float, m_x54, 0x6c) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x234), lbl_1_rodata_220, 0, tmp);
    SCR2CPP_PopContext(ctx);
}

void RS2_Weapon_libs::Weapon_ReloadInit() {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    long tmp = 0;
    if (P0009_FLD(long, m_x58, 0x238) == -1) {
        SCR2CPP_PopContext(ctx);
        return;
    }
    P0009_FLD(long, m_x54, 0x70) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x238), lbl_1_rodata_13C, 0, tmp);
    P0009_FLD(long, m_x54, 0x80) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x238), lbl_1_rodata_23C, 0, tmp);
    P0009_FLD(long, m_x54, 0x80) += P0009_FLD(long, m_x58, 0x2b0);
    P0009_FLD(float, m_x54, 0x84) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x238), lbl_1_rodata_250, 0, tmp);
    P0009_FLD(long, m_x54, 0x7c) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x238), lbl_1_rodata_260, 0, tmp);
    SCR2CPP_PopContext(ctx);
}

void RS2_Weapon_libs::Weapon_Activate(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long tmp = 0;
    if (a == 0) {
        long v = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x238), lbl_1_rodata_270, 0, tmp);
        P0009_FLD(long, m_x54, 0x78) += v;
        if (P0009_FLD(long, m_x54, 0x78) > P0009_FLD(long, m_x54, 0x7c)) {
            P0009_FLD(long, m_x54, 0x78) = P0009_FLD(long, m_x54, 0x7c);
        }
        P0009_FLD(long, m_x54, 0x74) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x238), lbl_1_rodata_13C, 0, tmp);
        P0009_FLD(long, m_x54, 0x78) -= P0009_FLD(long, m_x54, 0x74);
    }
    if (b != 0) {
        P0009_FLD(long, m_x54, 0x78) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x238), lbl_1_rodata_270, 0, tmp);
        P0009_FLD(long, m_x54, 0x74) = SCR_DataSetIntGet_C(m_scr, P0009_FLD(long, m_x58, 0x238), lbl_1_rodata_13C, 0, tmp);
        P0009_FLD(long, m_x54, 0x78) -= P0009_FLD(long, m_x54, 0x74);
    }
}

void RS2_Weapon_libs::Weapon_DispersionInit() {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    long tmp = 0;
    if (P0009_FLD(long, m_x58, 0x23c) == -1) {
        SCR2CPP_PopContext(ctx);
        return;
    }
    P0009_FLD(float, m_x54, 0x94) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x23c), lbl_1_rodata_27C, 0, tmp);
    P0009_FLD(long, m_x54, 0x98) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x23c), lbl_1_rodata_294, 0, tmp);
    P0009_FLD(float, m_x54, 0x9c) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x23c), lbl_1_rodata_2B0, 0, tmp);
    P0009_FLD(long, m_x54, 0xa0) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x23c), lbl_1_rodata_2C4, 0, tmp);
    P0009_FLD(float, m_x54, 0xa4) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x23c), lbl_1_rodata_2E0, 0, tmp);
    P0009_FLD(float, m_x54, 0xa8) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x23c), lbl_1_rodata_300, 0, tmp);
    P0009_FLD(long, m_x54, 0xac) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x23c), lbl_1_rodata_320, 0, tmp);
    P0009_FLD(float, m_x54, 0xc0) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x23c), lbl_1_rodata_33C, 0, tmp);
    P0009_FLD(float, m_x58, 0x2f4) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x23c), lbl_1_rodata_350, 0, tmp);
    SCR2CPP_PopContext(ctx);
}

void RS2_Weapon_libs::Weapon_ArmFollowInit() {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    long tmp = 0;
    if (P0009_FLD(long, m_x58, 0x240) == -1) {
        SCR2CPP_PopContext(ctx);
        return;
    }
    P0009_FLD(float, m_x54, 0xe0) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_370, 0, tmp);
    P0009_FLD(float, m_x54, 0xe4) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_384, 0, tmp);
    P0009_FLD(float, m_x54, 0xe8) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_398, 0, tmp);
    P0009_FLD(float, m_x54, 0xec) = SCR_DataSetFloatGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_3A8, 0, tmp);
    P0009_FLD(long, m_x54, 0xf0) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_3BC, 0, tmp);
    P0009_FLD(long, m_x54, 0xf4) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_3D4, 0, tmp);
    P0009_FLD(long, m_x54, 0xfc) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_3EC, 0, tmp);
    P0009_FLD(long, m_x54, 0x100) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_400, 0, tmp);
    P0009_FLD(long, m_x54, 0x108) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_418, 0, tmp);
    P0009_FLD(long, m_x54, 0x10c) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_430, 0, tmp);
    P0009_FLD(long, m_x54, 0x114) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_448, 0, tmp);
    P0009_FLD(long, m_x54, 0x118) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_460, 0, tmp);
    P0009_FLD(long, m_x54, 0x120) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_478, 0, tmp);
    P0009_FLD(long, m_x54, 0x124) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_490, 0, tmp);
    P0009_FLD(long, m_x54, 0x12c) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_4AC, 0, tmp);
    P0009_FLD(long, m_x54, 0x130) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_4C8, 0, tmp);
    P0009_FLD(long, m_x54, 0x138) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_4E0, 0, tmp);
    P0009_FLD(long, m_x54, 0x13c) = SCR_DataSetCurveGet_C(m_scr, P0009_FLD(long, m_x58, 0x240), lbl_1_rodata_4EC, 0, tmp);
    SCR2CPP_PopContext(ctx);
}

void RS2_Weapon_libs::Weapon_UpgradeInit() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 4; i++) {
        if (P0009_FLD(long, m_x58, 0x2b0) == 0) {
            Weapon_UpgradeVisual(i, Weapon_GetUpgradeLevel(i));
        }
        Weapon_UpgradeEffect(i, Weapon_GetUpgradeLevel(i));
    }
}

void RS2_Weapon_libs::Weapon_ResetUpgrade() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Weapon_libs::WeaponGetDataSets() {
    SCR2CPP_Context ctx(m_scr);
}

// NONMATCHING: 99.9% vector slot order of v2c/v38/v44 (same as UpgradeMeshUpdate)
void RS2_Weapon_libs::Weapon_MaterialInit() {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    OBJ* obj;
    void* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
    if (mdf == 0) {
        SCR2CPP_PopContext(ctx);
        return;
    }
    OBJ* o = SKL_ObjGetByChannel_C((SKL*)mdf, P0009_FLD(long, m_x58, 0x280));
    if (o == 0) {
        SCR2CPP_PopContext(ctx);
        return;
    }
    if (P0009_FLD(long, m_x58, 0x2b0) > 0) {
        SCR2CPP_PopContext(ctx);
        return;
    }
    VIS* vis = (VIS*)OBJ_MDFGet_C(o, 3, 0);
    K3D_material* mat = VIS_MaterialGet_C(vis);
    P0009_FLD(long, m_x58, 0x274) = MATANIM_CreateGlobalAnim_C(MAT_KeyGet_C(mat), 0);
    P0009_FLD(long, m_x58, 0x278) = MATANIM_CreateGlobalAnim_C(MAT_KeyGet_C(mat), 1);
    P0009_FLD(long, m_x58, 0x27c) = MATANIM_CreateGlobalAnim_C(MAT_KeyGet_C(VIS_MaterialGet_C((VIS*)OBJ_MDFGet_C(P0009_FLD(OBJ*, m_x58, 0x284), 3, 0))), 0);
    obj = SKL_ObjGetByChannel_C((SKL*)mdf, P0009_FLD(long, m_x58, 0x29c));
    OBJ_HieSetFather_C(P0009_FLD(OBJ*, m_x58, 0x284), obj);
    MTH_tt_Matrix44 m1;
    OBJ_RotationGetM44_C(obj, &m1);
    OBJ_RotationSetM44_C(P0009_FLD(OBJ*, m_x58, 0x284), &m1);
    OBJ_ScaleSet_C(P0009_FLD(OBJ*, m_x58, 0x284), P0009_FLD(float, m_x58, 0x298), P0009_FLD(float, m_x58, 0x298), P0009_FLD(float, m_x58, 0x298));
    vector v2c;
    MTH_VecLocalToGlobal_C(obj, (MTH_tt_Vector3*)((char*)m_x58 + 0x28c), &v2c);
    vector v38;
    OBJ_PosGet_C(obj, &v38);
    vector v44 = v38 + v2c;
    OBJ_PosSet_C(P0009_FLD(OBJ*, m_x58, 0x284), &v44);
    OBJ_HieSetFather_C(P0009_FLD(OBJ*, m_x58, 0x288), obj);
    MTH_tt_Matrix44 m2;
    OBJ_RotationGetM44_C(obj, &m2);
    OBJ_RotationSetM44_C(P0009_FLD(OBJ*, m_x58, 0x288), &m2);
    OBJ_ScaleSet_C(P0009_FLD(OBJ*, m_x58, 0x288), P0009_FLD(float, m_x58, 0x298), P0009_FLD(float, m_x58, 0x298), P0009_FLD(float, m_x58, 0x298));
    vector v8;
    MTH_VecLocalToGlobal_C(obj, (MTH_tt_Vector3*)((char*)m_x58 + 0x28c), &v8);
    vector v14;
    OBJ_PosGet_C(obj, &v14);
    vector v20 = v14 + v8;
    OBJ_PosSet_C(P0009_FLD(OBJ*, m_x58, 0x288), &v20);
    SCR2CPP_PopContext(ctx);
}

// NONMATCHING: 98.8% operand order of the struct-array offset adds (base-first form reshuffles the loop registers)
void RS2_Weapon_libs::WeaponInit() {
    SCR2CPP_Context ctx(m_scr);
    Weapon_MaterialInit();
    Weapon_UpgradeInit();
    for (long i = 0; i < 5; i++) {
        long off = i * 0x2c;
        P0009_FLD(long, m_x58, 0x310 + off) = 0;
        P0009_FLD(vector, m_x58, 0x314 + off) = vector(0.0f, 0.0f, 0.0f);
        P0009_FLD(float, m_x58, 0x320 + off) = 0.0f;
        P0009_FLD(float, m_x58, 0x324 + off) = 0.0f;
        P0009_FLD(long, m_x58, 0x328 + off) = 0;
        P0009_FLD(float, m_x58, 0x32c + off) = 0.0f;
        P0009_FLD(vector, m_x58, 0x330 + off) = vector(0.0f, 0.0f, 0.0f);
    }
}

// NONMATCHING: 97.8% parameter copy register order
vector RS2_Weapon_libs::Weapon_ComputeShootDispersion(vector v) {
    SCR2CPP_Context ctx(m_scr);
    vector pv = v;
    float f30 = MTH_FloatBlend_C(P0009_FLD(float, m_x54, 0x94), P0009_FLD(float, m_x54, 0x9c) * P0009_FLD(float, m_x58, 0x2f0), P0009_FLD(float, m_x58, 0x2f8));
    SCR* scr2 = *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70);
    if (!((RS2_PlayerController_libs*)SCR_go_GetNativeObject(scr2))->PC_IsPointerValid()) {
        f30 = 0.5f;
    }
    float fw = (float)K3D_WidthGet_C();
    float f31 = f30 * ((float)K3D_HeightGet_C() / fw);
    float f29 = MTH_FloatRand_C(0.0f, 6.2831855f);
    float f28 = MTH_FloatCurve_C(P0009_FLD(MTH_tt_Curve*, m_x54, 0x98), MTH_FloatRand_C(0.0f, 1.0f));
    f28 = MTH_FloatBlend_C(f28, MTH_FloatCurve_C(P0009_FLD(MTH_tt_Curve*, m_x54, 0xa0), MTH_FloatRand_C(0.0f, 1.0f)), P0009_FLD(float, m_x58, 0x2f8));
    if (!((RS2_PlayerController_libs*)SCR_go_GetNativeObject(scr2))->PC_IsPointerValid()) {
        f28 = 1.0f;
    }
    vector v14(0.0f, 0.0f, 1.0f);
    vector v20(1.0f, 0.0f, 0.0f);
    vector v2c;
    MTH_VecRotate_C((MTH_tt_Vector3*)&v20, f29, (MTH_tt_Vector3*)&v14, (MTH_tt_Vector3*)&v2c);
    v2c.x = v2c.x * f31 * f28;
    v2c.y = v2c.y * f30 * f28;
    v2c.z = v2c.z * f28;
    P0009_FLD(float, m_x58, 0x2f8) = P0009_FLD(float, m_x58, 0x2f8) + P0009_FLD(float, m_x58, 0x2f4);
    if (P0009_FLD(float, m_x58, 0x2f8) >= 1.0f) {
        P0009_FLD(float, m_x58, 0x2f8) = 1.0f;
    }
    P0009_FLD(float, m_x54, 0xb0) = MTH_FloatBlend_C(P0009_FLD(float, m_x54, 0x94), P0009_FLD(float, m_x54, 0x9c), P0009_FLD(float, m_x58, 0x2f8));
    P0009_FLD(float, m_x54, 0xbc) = P0009_FLD(float, m_x54, 0xa8) * P0009_FLD(float, m_x58, 0x2f8);
    P0009_FLD(float, m_x54, 0xb8) = P0009_FLD(float, m_x54, 0xb0);
    P0009_FLD(float, m_x58, 0x300) = 1.0f;
    if (P0009_FLD(long, m_x54, 0xc4) == 0) {
        v2c = vector(0.0f, 0.0f, 0.0f);
    }
    return pv + v2c;
}

long RS2_Weapon_libs::Weapon_GetBoneIdForMuzzle() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

vector RS2_Weapon_libs::Weapon_GetTrailOffset() {
    SCR2CPP_Context ctx(m_scr);
    return vector(0.0f, 0.0f, 0.0f);
}

vector RS2_Weapon_libs::Weapon_GetMuzzleOffset() {
    SCR2CPP_Context ctx(m_scr);
    return vector(0.0f, 0.0f, 0.0f);
}

// NONMATCHING: 57.7% register/stack allocation of temporaries, not fully resolved
void RS2_Weapon_libs::Weapon_SfxFeedbackFFShoot(vector v) {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
    if (mdf != 0) {
        long ch = Weapon_GetBoneIdForMuzzle();
        OBJ* o = SKL_ObjGetByChannel_C((SKL*)mdf, ch);
        if (o != 0) {
            vector hor;
            OBJ_HorizonGet_C(o, &hor);
            vector neg = -hor;
            vector tm = Weapon_GetMuzzleOffset();
            object me;
            me.m_handle = SCR_ObjMe_C();
            object oo;
            oo.m_handle = o;
            object nul;
            RS2_SfxManager_libs* mgr = (RS2_SfxManager_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90));
            mgr->SfxManager_Fx_Launch(me, 0x2000e, nul, -1, oo, vector(0.0f, 0.0f, 0.0f), v, vector(0.0f, 0.0f, 0.0f), tm, 1, 1.0f, 1.0f, 0);
            object me2;
            me2.m_handle = SCR_ObjMe_C();
            object oo2;
            oo2.m_handle = o;
            object nul2;
            mgr = (RS2_SfxManager_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90));
            mgr->SfxManager_Fx_Launch(me2, 0x2000f, nul2, -1, oo2, vector(0.0f, 0.0f, 0.0f), neg, vector(0.0f, 0.0f, 0.0f), tm, 1, 1.0f, 1.0f, 0);
        }
    }
}

// NONMATCHING: 60.3% register/stack allocation of temporaries, not fully resolved
long RS2_Weapon_libs::Weapon_SfxFeedbackShoot(ViD_tt_Stock_& stk) {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    if (P0009_FLD(long, m_x58, 0x2c4) == 0) {
        SCR2CPP_PopContext(ctx);
        return 0;
    }
    RS2_SfxManager_libs* mgr = (RS2_SfxManager_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90));
    long muzzle = mgr->SfxManager_Fx_Wpn_GetMuzzle(P0009_FLD(long, m_x54, 0x34));
    void* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
    if (mdf != 0) {
        OBJ* o = SKL_ObjGetByChannel_C((SKL*)mdf, Weapon_GetBoneIdForMuzzle());
        if (o != 0) {
            vector v174 = Weapon_GetTrailOffset();
            if (P0009_FLD(long, m_x58, 0x2b0) == 1) {
                v174.x = -v174.x;
            }
            if (P0009_FLD(long, m_x58, 0x2c0) != 0) {
                if (P0009_FLD(long, m_x58, 0x2e0) != 0) {
                    P0009_FLD(long, m_x58, 0x2e0) = 0;
                    object me;
                    me.m_handle = SCR_ObjMe_C();
                    object nul;
                    object oo;
                    oo.m_handle = o;
                    mgr = (RS2_SfxManager_libs*)SCR_go_GetNativeObject(
                        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90));
                    mgr->SfxManager_Fx_Launch(me, 0x2000e, nul, -1, oo, vector(0.0f, 0.0f, 0.0f),
                        *(vector*)((char*)m_x58 + 0x2c8), vector(0.0f, 0.0f, 0.0f), v174, 1, 1.0f, 1.0f, 0);
                } else {
                    vector d8 = *(vector*)((char*)m_x58 + 0x2d4);
                    vector e4;
                    MTH_VecLocalToGlobal_C(o, &v174, &e4);
                    vector f0;
                    OBJ_PosGet_C(o, &f0);
                    vector fc = f0 + e4;
                    RS2_GunTrailManager_libs* gtm = (RS2_GunTrailManager_libs*)SCR_go_GetNativeObject(
                        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13eac));
                    gtm->AddTrail(fc, d8, P0009_FLD(float, m_x54, 0x44));
                }
            }
            if (P0009_FLD(long, m_x58, 0x2e4) != 0) {
                P0009_FLD(long, m_x58, 0x2e4) = 0;
                if (P0009_FLD(long, m_x58, 0x2c0) != 0) {
                    object me2;
                    me2.m_handle = SCR_ObjMe_C();
                    object nul2;
                    object oo2;
                    oo2.m_handle = o;
                    mgr = (RS2_SfxManager_libs*)SCR_go_GetNativeObject(
                        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90));
                    mgr->SfxManager_Fx_Launch(me2, 0x20012, nul2, -1, oo2, vector(0.0f, 0.0f, 0.0f),
                        *(vector*)((char*)m_x58 + 0x2c8), vector(0.0f, 0.0f, 0.0f), v174, 1, 1.0f, 1.0f, 0);
                }
                muzzle = (muzzle == 0x20006) ? 0x20010 : 0x20011;
            }
            vector h84;
            OBJ_HorizonGet_C(o, &h84);
            vector neg = -h84;
            vector mz = Weapon_GetMuzzleOffset();
            object me3;
            me3.m_handle = SCR_ObjMe_C();
            object nul3;
            object oo3;
            oo3.m_handle = o;
            mgr = (RS2_SfxManager_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90));
            mgr->SfxManager_Fx_Launch(me3, muzzle, nul3, -1, oo3, vector(0.0f, 0.0f, 0.0f), neg, vector(0.0f, 0.0f, 0.0f), mz, 1, 1.0f, 1.0f, 0);
        }
    }
    P0009_FLD(long, m_x58, 0x2c4) = 0;
    SCR2CPP_PopContext(ctx);
    return 0;
}

// NONMATCHING: 51.4% parameter register assignment differs
void RS2_Weapon_libs::Weapon_SfxTrailShoot(vector a, vector b, vector c) {
    SCR2CPP_Context ctx(m_scr);
    RS2_SfxManager_libs* mgr = (RS2_SfxManager_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90));
    mgr->SfxManager_Fx_Wpn_GetMuzzle(P0009_FLD(long, m_x54, 0x34));
    void* mdf = OBJ_MDFGet_C(m_obj, 6, 0);
    if (mdf != 0) {
        OBJ* o = SKL_ObjGetByChannel_C((SKL*)mdf, Weapon_GetBoneIdForMuzzle());
        if (o != 0) {
            if (P0009_FLD(long, m_x58, 0x2e0) != 0) {
                P0009_FLD(long, m_x58, 0x2e0) = 0;
                vector tr = Weapon_GetTrailOffset();
                object me;
                me.m_handle = SCR_ObjMe_C();
                object nul1;
                object nul2;
                mgr = (RS2_SfxManager_libs*)SCR_go_GetNativeObject(
                    *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90));
                mgr->SfxManager_Fx_Launch(me, 0x2000e, nul1, -1, nul2, a, b, vector(0.0f, 0.0f, 0.0f), tr, 1, 1.0f, 1.0f, 0);
            } else {
                RS2_GunTrailManager_libs* gtm = (RS2_GunTrailManager_libs*)SCR_go_GetNativeObject(
                    *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13eac));
                gtm->AddTrail(a, c, 360.0f);
            }
        }
    }
}

// NONMATCHING: 81.9% register/stack allocation and some expression order
void RS2_Weapon_libs::Weapon_AddImpact(vector pos, long kind, object a, object b, object c, float fp) {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    if (kind != 0) {
        if (P0009_FLD(long, m_x54, 0xdc) >= 0x1e) {
            SCR2CPP_PopContext(ctx);
            return;
        }
        RECF(long, 0x4b0) = -1;
        RECF(long, 0x4b4) = 0;
        RECF(float, 0x4b8) = 0.0f;
        if (P0009_FLD(long, m_x58, 0x464) != 0) {
            RECF(long, 0x4b0) = P0009_FLD(long, m_x58, 0x418);
            RECF(long, 0x4b4) = P0009_FLD(long, m_x58, 0x41c);
            RECF(float, 0x4b8) = P0009_FLD(float, m_x58, 0x420);
            RECF(float, 0x478) = P0009_FLD(float, m_x58, 0x428) * RECF(float, 0x478) + RECF(float, 0x478);
        }
        RECF(long, 0x468) = 1;
        RECF(long, 0x46c) = (long)a.m_handle;
        RECF(long, 0x470) = (long)c.m_handle;
        RECF(long, 0x474) = (long)b.m_handle;
        float lvlf = (float)Weapon_GetAmmoUpgradeLevel();
        RECF(float, 0x478) = P0009_FLD(float, m_x54, 0x48) * (1.0f + P0009_FLD(float, m_x58, 0x2a8) * lvlf);
        RECF(long, 0x4ac) = P0009_FLD(long, m_x54, 0x38);
        RECF(float, 0x47c) = 0.0f;
        RAY_PosGet_C((MTH_tt_Vector3*)((char*)m_x58 + P0009_FLD(long, m_x54, 0xdc) * 0x58 + 0x480));
        vector t_ac = *(vector*)((char*)m_x58 + P0009_FLD(long, m_x54, 0xdc) * 0x58 + 0x480) - pos;
        *(vector*)((char*)m_x58 + P0009_FLD(long, m_x54, 0xdc) * 0x58 + 0x48c) = t_ac;
        RECF(long, 0x4a4) = RAY_MatIdGet_C();
        vector t_a0 = pos - *(vector*)((char*)m_x58 + P0009_FLD(long, m_x54, 0xdc) * 0x58 + 0x480);
        RECF(float, 0x4a8) = MTH_VecNorm_C((MTH_tt_Vector3*)&t_a0) / P0009_FLD(float, m_x54, 0x44);
        P0009_FLD(long, m_x58, 0x308) = 0;
        P0009_FLD(long, m_x54, 0xdc) = P0009_FLD(long, m_x54, 0xdc) + 1;
        long lvl = Weapon_GetUpgradeLevel(3);
        if (lvl > -1) {
            switch (P0009_FLD(long, m_x58, 0x2a0)) {
            case 4:
                if (TIME_Get_C() - P0009_FLD(float, m_x58, 0x2a4) > 0.3f) {
                    RECF(long, 0x454) = 4;
                    RECF(float, 0x450) = RECF(float, 0x450) + TIME_GetDT_C();
                    P0009_FLD(float, m_x58, 0x2a4) = TIME_Get_C();
                }
                break;
            case 5:
                P0009_FLD(long, m_x58, 0x308) = 1;
                break;
            case 8: {
                vector t70;
                RAY_PosGet_C((MTH_tt_Vector3*)&t70);
                float dist = MTH_VecDistance_C((MTH_tt_Vector3*)&pos, (MTH_tt_Vector3*)&t70);
                vector t88;
                t88 = *(vector*)((char*)m_x58 + P0009_FLD(long, m_x54, 0xdc) * 0x58 + 0x434);
                RAY_PosGet_C((MTH_tt_Vector3*)&t88);
                vector t94 = t88;
                vector t7c = *(vector*)((char*)m_x58 + P0009_FLD(long, m_x54, 0xdc) * 0x58 + 0x434);
                Weapon_ShootDeepImpact(a, t94, t7c, dist);
                break;
            }
            }
        }
    } else {
        if (P0009_FLD(long, m_x54, 0xdc) >= 0x1e) {
            SCR2CPP_PopContext(ctx);
            return;
        }
        RECF(long, 0x474) = (long)b.m_handle;
        RECF(long, 0x4b0) = -1;
        RECF(long, 0x4b4) = 0;
        RECF(float, 0x4b8) = 0.0f;
        if (P0009_FLD(long, m_x58, 0x464) != 0) {
            P0009_FLD(long, m_x58, 0x464) = 0;
            RECF(long, 0x4b0) = P0009_FLD(long, m_x58, 0x418);
            RECF(long, 0x4b4) = P0009_FLD(long, m_x58, 0x41c);
            RECF(float, 0x4b8) = P0009_FLD(float, m_x58, 0x420);
            RECF(float, 0x478) = P0009_FLD(float, m_x58, 0x428) * RECF(float, 0x478) + RECF(float, 0x478);
        }
        vector n64;
        RAY_NormalGet_C((MTH_tt_Vector3*)&n64);
        *(vector*)((char*)m_x58 + P0009_FLD(long, m_x54, 0xdc) * 0x58 + 0x498) = n64;
        RECF(long, 0x468) = 0;
        vector p58;
        RAY_PosGet_C((MTH_tt_Vector3*)&p58);
        *(vector*)((char*)m_x58 + P0009_FLD(long, m_x54, 0xdc) * 0x58 + 0x480) = p58;
        RECF(long, 0x4a4) = RAY_MatIdGet_C();
        vector t4c = pos - *(vector*)((char*)m_x58 + P0009_FLD(long, m_x54, 0xdc) * 0x58 + 0x480);
        RECF(float, 0x4a8) = MTH_VecNorm_C((MTH_tt_Vector3*)&t4c) / P0009_FLD(float, m_x54, 0x44);
        P0009_FLD(long, m_x58, 0x308) = 0;
        P0009_FLD(long, m_x54, 0xdc) = P0009_FLD(long, m_x54, 0xdc) + 1;
        long lvl = Weapon_GetUpgradeLevel(3);
        if (lvl > -1) {
            switch (P0009_FLD(long, m_x58, 0x2a0)) {
            case 5:
                P0009_FLD(long, m_x58, 0x308) = 1;
                break;
            case 7: {
                if (P0009_FLD(long, m_x54, 0xdc) != 1) {
                    if (P0009_FLD(long, m_x58, P0009_FLD(long, m_x54, 0xdc) * 0x58 + 0x464) != 0) {
                        vector t40;
                        t40 = pos - *(vector*)((char*)m_x58 + (P0009_FLD(long, m_x54, 0xdc) - 1) * 0x58 + 0x480);
                        float f1 = MTH_VecNorm_C((MTH_tt_Vector3*)&t40);
                        RECF(float, 0x450) = RECF(float, 0x3f8) + f1 / (0.01f * P0009_FLD(float, m_x54, 0x44));
                    }
                }
                vector tc4 = *(vector*)((char*)m_x58 + (P0009_FLD(long, m_x54, 0xdc) - 1) * 0x58 + 0x480) - pos;
                vector t10;
                RAY_PosGet_C((MTH_tt_Vector3*)&t10);
                float dist = MTH_VecDistance_C((MTH_tt_Vector3*)&pos, (MTH_tt_Vector3*)&t10);
                vector t1c = tc4;
                vector t28;
                RAY_PosGet_C((MTH_tt_Vector3*)&t28);
                vector t34 = t28;
                Weapon_ShootRecoilImpact(a, t34, t1c, dist);
                break;
            }
            }
        }
    }
    SCR2CPP_PopContext(ctx);
}
