#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

// ---- forward declarations of engine / other-class symbols used here ----
struct st_CameraShake;
struct sCameraAxisStatus;
struct MTH_tt_Curve;
struct DYN;
struct SKL;
struct MTH_tt_Matrix44 { float m[16]; MTH_tt_Matrix44() {} MTH_tt_Matrix44(const MTH_tt_Matrix44&); };

struct ObjFromHandle : object { ObjFromHandle(void* h) { m_handle = h; } };

long SCR_ObjMe_C();
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
SKL* SKL_ObjGetByChannel_C(SKL* s, long c);
float NormalizeAngle(SCR*, object, float);
float DegToRad(SCR*, object, float);
float RadToDeg(SCR*, object, float);
float SlowMotion_GetRealDT(SCR*, object);
float fAvgUpdate(SCR*, object, vector&, float, float, float);
void fAvgInit(SCR*, object, vector&, float);
float MTH_FloatAbs_C(float);
float MTH_FloatMin_C(float, float);
float MTH_FloatMax_C(float, float);
long MTH_FloatNullEpsilon_C(float);
long MTH_FloatNullToler_C(float, float);
float MTH_FloatCurve_C(MTH_tt_Curve*, float);
float MTH_FloatBlend_C(float, float, float);
float MTH_FloatLimit_C(float, float, float);
float MTH_FloatSign_C(float);
float MTH_FloatRound_C(float, float);
long MTH_IntMin_C(long, long);
long MTH_IntMax_C(long, long);
float MTH_VecAngle_C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecRotate_C(MTH_tt_Vector3*, float, MTH_tt_Vector3*, MTH_tt_Vector3*);
long MTH_VecNull_C(MTH_tt_Vector3*);
void MTH_VecCrossProduct_C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecNormalize_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecGlobalToLocal_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
float TIME_Get_C();
float TIME_GetDT_C();
long ViD_PlatformCurrentGet_C();
void CAM_ViewMatrixSet_C(long, OBJ*);
void CAM_ViewFocalSet_C(long, float);
void OBJ_RotateLocalZ_C(OBJ*, float);
void OBJ_RotateLocalX_C(OBJ*, float);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_HorizonGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_PosSet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightSet_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void OBJ_RotationGetM44_C(OBJ*, MTH_tt_Matrix44*);
void OBJ_RotationSetM44_C(OBJ*, MTH_tt_Matrix44*);
void OBJ_RotateAroundLocalAxis_C(OBJ*, MTH_tt_Vector3*, float);
void DYN_ZDMGlobalPosGet_C(DYN*, long, MTH_tt_Vector3*);
float DYN_ZDMSizeGet_C(DYN*, long);
void DYN_ZDMLocalPosGet_C(DYN*, long, MTH_tt_Vector3*);
void DBG_TraceString_C(SCR*, long, char*);
void DBG_TraceFloat_C(SCR*, long, float);
void DBG_TraceEOL_C(SCR*, long);
long STR_Display_W_C(unsigned short*, MTH_tt_Vector3*, float);
void STR_InsFloat_C(long, long, float, long);
void STR_InsText_W_C(long, long, unsigned short*);

class RS2_PlayerController_libs {
public:
    void PC_SetFixedCamera(long);
    long PC_GetFixedCamera();
    float PC_GetSignalInvalidTime();
    float PC_GetSignalInvalidTimeMax();
    SCR* PC_GetInput();
    object PC_GetPawnObj();
    float PC_GetPointingZonePenetretationFactor();
};
class RS2_InputManager_libs {
public:
    long InputManager_IsWMPPointerUsed();
    vector InputManager_GetWMPPointerFactor();
};

class RS2_Cam_FPS_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    char m_pad14[0x18];   // unknown members up to 0x2C
    // own part ends at 0x2C (virtual Root starts there in a standalone object)
    RS2_Cam_FPS_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Cam_FPS_libs();
    // non-virtual members (from the original symbols; return types inferred, check them)
    void CamFPS_ApplyShake(st_CameraShake);
    void CamFPS_ApplySynchronization();
    void CamFPS_ApplyTransformations(long);
    void CamFPS_AttachMicrophone();
    void CamFPS_BlockingAxisUpdate(float, sCameraAxisStatus&);
    void CamFPS_BlockingBlockX(long, float);
    void CamFPS_BlockingBlockY(long, float);
    void CamFPS_BlockingBlock(long, float);
    long CamFPS_BlockingFunctions_Init(SCR*);
    static void CamFPS_BlockingFunctions_StaticInit();
    long CamFPS_BlockingGetXStatus();
    long CamFPS_BlockingGetYStatus();
    void CamFPS_BlockingReset();
    void CamFPS_BlockingSetXStatus(long, float);
    void CamFPS_BlockingSetYStatus(long, float);
    void CamFPS_BlockingUpdate(float, long);
    long CamFPS_CB_AfterApply(ViD_tt_Stock_&);
    void CamFPS_CancelSynchro();
    long CamFPS_Commands_Init(SCR*);
    static void CamFPS_Commands_StaticInit();
    void CamFPS_CompensateRotationForMovement(float, vector&, vector&, vector&);
    float CamFPS_Config_GetAccelDuration();
    float CamFPS_Config_GetAccelPower(float);
    float CamFPS_Config_GetAngleToResetAtten();
    float CamFPS_Config_GetCenterAngle();
    float CamFPS_Config_GetDecelAngle();
    float CamFPS_Config_GetDecelPower(float);
    float CamFPS_Config_GetFloatingDeadZone();
    float CamFPS_Config_GetFloatingRotationX();
    float CamFPS_Config_GetFocalValue();
    float CamFPS_Config_GetMaxSpeed();
    vector CamFPS_Config_GetMaxVector(long);
    vector CamFPS_Config_GetMinVector(long);
    float CamFPS_Config_GetMinimalSpeedAtten();
    float CamFPS_Config_GetPanAccelDuration();
    float CamFPS_Config_GetPanMaxSpeed();
    float CamFPS_Config_GetPanMinSpeed();
    float CamFPS_Config_GetPanPower(float);
    float CamFPS_Config_GetPitchDownMaxAngleOffset();
    float CamFPS_Config_GetPitchUpMaxAngleOffset();
    float CamFPS_Config_GetTiltBufferLag(float, long);
    float CamFPS_Config_GetTiltBufferSize();
    float CamFPS_Config_GetTiltLag();
    float CamFPS_Config_GetTiltPower(float);
    float CamFPS_Config_GetTimeToRecover();
    void CamFPS_Config_SetAccelDuration(float);
    void CamFPS_Config_SetAngleToResetAtten(float);
    void CamFPS_Config_SetBlendZoneX(float);
    void CamFPS_Config_SetDeadZoneX(float);
    void CamFPS_Config_SetDecelAngle(float);
    void CamFPS_Config_SetDownBlendZoneY(float, long);
    void CamFPS_Config_SetDownDeadZoneY(float, long);
    void CamFPS_Config_SetMaxSpeed(float);
    void CamFPS_Config_SetMinimalSpeedAtten(float);
    void CamFPS_Config_SetPanAccelDuration(float);
    void CamFPS_Config_SetPanMaxSpeed(float);
    void CamFPS_Config_SetPanMinSpeed(float);
    void CamFPS_Config_SetTiltBufferSize(float);
    void CamFPS_Config_SetTiltLag(float);
    void CamFPS_Config_SetUpBlendZoneY(float, long);
    void CamFPS_Config_SetUpDeadZoneY(float, long);
    float CamFPS_CustomSensibility_GetDeadZoneX();
    float CamFPS_CustomSensibility_GetDeadZoneY();
    long CamFPS_CustomSensibility_GetDefaultMaxSpeedFactor();
    long CamFPS_CustomSensibility_GetDefaultPanPowerX();
    long CamFPS_CustomSensibility_GetDefaultPanSpeedFactor();
    long CamFPS_CustomSensibility_GetDefaultWMPPanPowerX();
    long CamFPS_CustomSensibility_GetMaxSpeedFactor();
    float CamFPS_CustomSensibility_GetOutZoneX();
    float CamFPS_CustomSensibility_GetOutZoneY();
    long CamFPS_CustomSensibility_GetPanPowerX();
    long CamFPS_CustomSensibility_GetPanSpeedFactor();
    long CamFPS_CustomSensibility_GetWMPPanPowerX();
    void CamFPS_CustomSensibility_InitBoundingZones();
    void CamFPS_CustomSensibility_Init();
    void CamFPS_CustomSensibility_PickFromUniverse();
    void CamFPS_CustomSensibility_SetDeadZoneX(float);
    void CamFPS_CustomSensibility_SetDeadZoneY(float);
    void CamFPS_CustomSensibility_SetMaxSpeedFactor(long);
    void CamFPS_CustomSensibility_SetOutZoneX(float);
    void CamFPS_CustomSensibility_SetOutZoneY(float);
    void CamFPS_CustomSensibility_SetPanPowerX(long);
    void CamFPS_CustomSensibility_SetPanSpeedFactor(long);
    void CamFPS_CustomSensibility_SetTiltPowerY(long);
    void CamFPS_CustomSensibility_SetToCustom();
    void CamFPS_CustomSensibility_SetWMPPanPowerX(long);
    long CamFPS_FirstInit(ViD_tt_Stock_&);
    long CamFPS_Functions_Init(SCR*);
    static void CamFPS_Functions_StaticInit();
    float CamFPS_GetBOBTimer();
    float CamFPS_GetCurrentRotationReduction();
    float CamFPS_GetDebugFOV();
    float CamFPS_GetDebugHeight();
    float CamFPS_GetLastRotationAngleX();
    float CamFPS_GetLastRotationAngleY();
    float CamFPS_GetRotationAngleY();
    float CamFPS_GetRotationXRatio();
    long CamFPS_GetSensibility();
    long CamFPS_GetSlashZDE();
    long CamFPS_GetViewportIndex();
    void CamFPS_HandleLockedRotation();
    void CamFPS_HandleNormalRotation();
    void CamFPS_InitShake(st_CameraShake&);
    long CamFPS_IsCamControlled();
    long CamFPS_IsDebugSlash();
    long CamFPS_IsPCLocked();
    long CamFPS_LastInit(ViD_tt_Stock_&);
    vector CamFPS_LookLockedTarget(object, float);
    void CamFPS_NextSensibility();
    void CamFPS_NotifyPointerBack();
    void CamFPS_PostApply();
    void CamFPS_PrevSensibility();
    long CamFPS_Public_Init(SCR*);
    static void CamFPS_Public_StaticInit();
    void CamFPS_RequestShake(long, float, float);
    void CamFPS_ResetBOB();
    void CamFPS_Reset();
    long CamFPS_RotationLocked_Init(SCR*);
    static void CamFPS_RotationLocked_StaticInit();
    long CamFPS_Rotation_Init(SCR*);
    static void CamFPS_Rotation_StaticInit();
    void CamFPS_SetDeathState(long);
    void CamFPS_SetDebugFOV(float);
    void CamFPS_SetDebugHeight(float);
    void CamFPS_SetDebugSlash(long);
    void CamFPS_SetFocal();
    void CamFPS_SetOffsetSight(float);
    void CamFPS_SetOrientationLimited(long);
    void CamFPS_SetOrientation(long);
    void CamFPS_SetSensibility(long);
    void CamFPS_StartControlled(long);
    void CamFPS_StartProceduralSlash(vector, long);
    void CamFPS_StartSynchro();
    void CamFPS_StopControlled();
    void CamFPS_StopProceduralSlash(float);
    void CamFPS_StopSynchro();
    void CamFPS_TestFrameRate();
    void CamFPS_UpdateBOB();
    void CamFPS_UpdateControlled();
    void CamFPS_UpdatePointer(vector);
    void CamFPS_UpdateProceduralSlash();
    void CamFPS_UpdateShakes();
    void CamFPS_UpdateSynchro();
    void CamFPS_UpdateTrainShake();
    void CampFPS_RequestShake(float, float, float);
    vector GetPointerPosition();
    long TExec_CamFPS_ResetShake(ViD_tt_Stock_&);
    long TExec_CamFPS_Shake(ViD_tt_Stock_&);
    long TExec_CamFPS_TrainShake(ViD_tt_Stock_&);
    long TExec_CamMode(ViD_tt_Stock_&);
    long TExec_CineCamSettings(ViD_tt_Stock_&);
    static long TRIGGER_CamFPS_CB_AfterApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_CamFPS_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_CamFPS_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CamFPS_ResetShake(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CamFPS_Shake(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CamFPS_TrainShake(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CamMode(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CineCamSettings(void*, ViD_tt_Stock_&);
};

#define VL(o) (*(long*)((char*)m_vars + (o)))
#define VF(o) (*(float*)((char*)m_vars + (o)))
#define VP(o) (*(void**)((char*)m_vars + (o)))
#define PCN() ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)VP(0x620)))
#define UNIV(o) (*(long*)((char*)SCR_go_GetUniverseInit() + (o)))
#define UNIVF(o) (*(float*)((char*)SCR_go_GetUniverseInit() + (o)))
#define UNIVL(o) (*(long*)((char*)SCR_go_GetUniverseInit() + (o)))
#define IVL(o) (*(long*)((char*)m_initVars + (o)))

static object lbl_1_bss_950;   // constructed by the unit's static initializer (fn_1_18E678)
#define lbl_1_bss_950 (*(void**)&lbl_1_bss_950)

// Script "TExec" functions
long RS2_Cam_FPS_libs::TExec_CamMode(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    switch (*(long*)&stk) {
    case 0:
        VL(0xad8) = 0;
        PCN()->PC_SetFixedCamera(0);
        break;
    case 1:
        VL(0xaf0) = 0;
        VL(0xad8) = 1;
        PCN()->PC_SetFixedCamera(0);
        break;
    case 2:
        VL(0xaf0) = 1;
        VL(0xad8) = 1;
        PCN()->PC_SetFixedCamera(0);
        break;
    case 3:
        PCN()->PC_SetFixedCamera(1);
        break;
    }
    return 0;
}

long RS2_Cam_FPS_libs::TExec_CineCamSettings(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (0.0f != *(float*)((char*)&stk + 0x14)) {
        VF(0xae4) = -DegToRad(m_scr, ObjFromHandle(m_obj), *(float*)((char*)&stk + 0x14));
    }
    if (0.0f != *(float*)((char*)&stk + 0x18)) {
        VF(0xae8) = DegToRad(m_scr, ObjFromHandle(m_obj), *(float*)((char*)&stk + 0x18));
    }
    if (0.0f != *(float*)((char*)&stk + 0x1c)) {
        VF(0x4b4) = *(float*)((char*)&stk + 0x1c);
    }
    if (0.0f != *(float*)((char*)&stk + 0x20)) {
        VF(0x4b0) = *(float*)((char*)&stk + 0x20);
    }
    return 0;
}

inline float SlashAngle(const vector& a, const vector& b, const vector& c) { return MTH_VecAngle_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c); }

// StartProceduralSlash: body in always_inline helpers taking `self` (gives the target's this/constant-base register order);
// inside always_inline helpers nested inline calls stay out of line, so object arguments go through a POD cast.
#define SVL(o) (*(long*)((char*)self->m_vars + (o)))
#ifndef SVF
#define SVF(o) (*(float*)((char*)self->m_vars + (o)))
#define SVP(o) (*(void**)((char*)self->m_vars + (o)))
#endif
struct SlashObjPOD { void* h; };
#define SLASH_R2D(scr, o, f) ((float (*)(SCR*, SlashObjPOD, float))RadToDeg)(scr, *(SlashObjPOD*)&(o), f)
#define SLASH_D2R(scr, o, f) ((float (*)(SCR*, SlashObjPOD, float))DegToRad)(scr, *(SlashObjPOD*)&(o), f)
inline __attribute__((always_inline)) void SlashStart(RS2_Cam_FPS_libs* self, float ang, long mode) {
    float f31 = -SLASH_R2D(self->m_scr, self->m_obj, ang);
    switch (mode) {
    case 1:
        SVF(0x8a8) = 0.5f;
        SVF(0x894) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8b0), f31);
        SVF(0x894) *= 0.0f;
        SVF(0x898) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8b4), f31);
        SVF(0x898) *= 0.0f;
        SVF(0x89c) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8b8), f31);
        SVF(0x89c) *= 0.0f;
        SVF(0x8a0) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8bc), f31);
        SVF(0x8a0) *= 0.0f;
        SVL(0x8ac) = SVL(0x8c0);
        break;
    case 4:
        SVF(0x8a8) = 1.0f;
        SVF(0x894) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8b0), f31);
        SVF(0x894) *= 1.25f;
        SVF(0x898) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8b4), f31);
        SVF(0x898) *= 1.25f;
        SVF(0x89c) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8b8), f31);
        SVF(0x89c) *= 1.25f;
        SVF(0x8a0) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8bc), f31);
        SVF(0x8a0) *= 1.25f;
        SVL(0x8ac) = SVL(0x8c4);
        break;
    default:
        SVF(0x8a8) = 1.0f;
        SVF(0x894) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8b0), f31);
        SVF(0x894) *= 0.75f;
        SVF(0x898) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8b4), f31);
        SVF(0x898) *= 0.75f;
        SVF(0x89c) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8b8), f31);
        SVF(0x89c) *= 0.75f;
        SVF(0x8a0) = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8bc), f31);
        SVF(0x8a0) *= 0.75f;
        SVL(0x8ac) = SVL(0x8c0);
        break;
    }
    SVF(0x8a4) = SVF(0x8a8);
}
inline __attribute__((always_inline)) void SlashD2R(RS2_Cam_FPS_libs* self, long off) { *(float*)((char*)self->m_vars + off) = SLASH_D2R(self->m_scr, self->m_obj, *(float*)((char*)self->m_vars + off)); }
void RS2_Cam_FPS_libs::CamFPS_StartProceduralSlash(vector dir, long mode) {
    SCR2CPP_Context ctx(m_scr);
    float ang = SlashAngle(vector(1.0f, 0.0f, 0.0f), dir, vector(0.0f, 0.0f, 1.0f));
    SlashStart(this, ang, mode);
    SlashD2R(this, 0x894);
    SlashD2R(this, 0x898);
    VF(0x884) = VF(0x874);
    VF(0x888) = VF(0x878);
    VF(0x88c) = VF(0x87c);
    VF(0x890) = VF(0x880);
}

void RS2_Cam_FPS_libs::CamFPS_StopProceduralSlash(float f) {
    SCR2CPP_Context ctx(m_scr);
    VF(0x8a8) = f;
    VF(0x8a4) = VF(0x8a8);
    VF(0x888) = VF(0x878);
    VF(0x884) = VF(0x874);
    VF(0x88c) = VF(0x87c);
    VF(0x890) = VF(0x880);
    VF(0x898) = 0.0f;
    VF(0x894) = 0.0f;
    VF(0x89c) = 0.0f;
    VF(0x8a0) = 0.0f;
    VL(0x8ac) = VL(0x8c8);
}

#define SVF(o) (*(float*)((char*)self->m_vars + (o)))
#define SVP(o) (*(void**)((char*)self->m_vars + (o)))
inline __attribute__((always_inline)) void SlashUpd(RS2_Cam_FPS_libs* self) {
    OBJ* o = OBJ_MDFGet_C((OBJ*)lbl_1_bss_950, 6, 0);
    SKL* s1 = SKL_ObjGetByChannel_C((SKL*)o, 0x3d);
    SKL_ObjGetByChannel_C((SKL*)o, 1);
    if (!MTH_FloatNullEpsilon_C(SVF(0x8a4))) {
        float dt = TIME_GetDT_C();
        SVF(0x8a4) = SVF(0x8a4) - dt;
        if (SVF(0x8a4) < 0.0f) {
            SVF(0x8a4) = 0.0f;
        }
    }
    if (!MTH_FloatNullEpsilon_C(SVF(0x8a8))) {
        float f31 = MTH_FloatCurve_C((MTH_tt_Curve*)SVP(0x8ac), 1.0f - SVF(0x8a4) / SVF(0x8a8));
        SVF(0x874) = MTH_FloatBlend_C(SVF(0x884), SVF(0x894), f31);
        SVF(0x878) = MTH_FloatBlend_C(SVF(0x888), SVF(0x898), f31);
        SVF(0x87c) = MTH_FloatBlend_C(SVF(0x88c), SVF(0x89c), f31);
        SVF(0x880) = MTH_FloatBlend_C(SVF(0x890), SVF(0x8a0), f31);
    }
    OBJ_RotateLocalZ_C((OBJ*)s1, -SVF(0x878));
    OBJ_RotateLocalX_C((OBJ*)s1, SVF(0x874));
}
void RS2_Cam_FPS_libs::CamFPS_UpdateProceduralSlash() {
    SCR2CPP_Context ctx(m_scr);
    SlashUpd(this);
}

float RS2_Cam_FPS_libs::CamFPS_GetLastRotationAngleX() {
    SCR2CPP_Context ctx(m_scr);
    float r = VF(0x654);
    return r;
}

float RS2_Cam_FPS_libs::CamFPS_GetLastRotationAngleY() {
    SCR2CPP_Context ctx(m_scr);
    float r = VF(0x658);
    return r;
}

long RS2_Cam_FPS_libs::CamFPS_GetSlashZDE() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* r = OBJ_MDFGet_C(m_obj, 0x13, 0);
    return (long)r;
}

void RS2_Cam_FPS_libs::CamFPS_StartSynchro() {
    SCR2CPP_Context ctx(m_scr);
    VL(0xac8) = 1;
    CamFPS_BlockingBlock(1, 0.0f);
    object p = PCN()->PC_GetPawnObj();
    VF(0xa84) = VF(0x658);
    vector s;
    OBJ_SightGet_C((OBJ*)p.m_handle, (MTH_tt_Vector3*)&s);
    *(vector*)((char*)m_vars + 0xa88) = s;
}

void RS2_Cam_FPS_libs::CamFPS_StopSynchro() {
    SCR2CPP_Context ctx(m_scr);
    CamFPS_UpdateSynchro();
    VL(0xac8) = 0;
}

void RS2_Cam_FPS_libs::CamFPS_CancelSynchro() {
    SCR2CPP_Context ctx(m_scr);
    VL(0xac8) = 0;
}

void RS2_Cam_FPS_libs::CamFPS_StartControlled(long x) {
    SCR2CPP_Context ctx(m_scr);
    VL(0xacc) = 1;
    VL(0xad0) = x;
    fAvgInit(m_scr, ObjFromHandle(m_obj), *(vector*)((char*)m_vars + 0x6e0), 0.0f);
}

void RS2_Cam_FPS_libs::CamFPS_StopControlled() {
    SCR2CPP_Context ctx(m_scr);
    VL(0xacc) = 0;
}

void RS2_Cam_FPS_libs::CamFPS_SetDeathState(long x) {
    SCR2CPP_Context ctx(m_scr);
    VL(0xad4) = x;
}

void RS2_Cam_FPS_libs::CamFPS_TestFrameRate() {
    SCR2CPP_Context ctx(m_scr);
    if (ViD_PlatformCurrentGet_C() == 1) {
        if (VF(0xaf4) >= 0.0f) {
            float dt = TIME_Get_C() - VF(0xaf4);
            if (dt > 0.0181818176f && VL(0xaf8) <= 0) {
                DBG_TraceString_C(m_scr, 0, " WARNING Unstable Framerate // Time since Last Update : ");
                DBG_TraceFloat_C(m_scr, 0, dt);
                DBG_TraceString_C(m_scr, 0, " Meaning framerate = ");
                DBG_TraceFloat_C(m_scr, 0, 1.0f / dt);
                DBG_TraceString_C(m_scr, 0, " FPS");
                DBG_TraceEOL_C(m_scr, 0);
                VL(0xaf8) = 100;
            }
        }
        VF(0xaf4) = TIME_Get_C();
        VL(0xaf8) = VL(0xaf8) - 1;
    }
}

void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_InitBoundingZones() {
    SCR2CPP_Context ctx(m_scr);
    VF(0x53c) = VF(0x2a8);
    VF(0x540) = VF(0x2ac);
    VF(0x544) = VF(0x2ac);
    VF(0x548) = VF(0x2ac);
    VF(0x54c) = VF(0x2ac);
    VF(0x550) = VF(0x2bc);
    VF(0x554) = VF(0x2c0);
    VF(0x558) = VF(0x2c0);
    VF(0x55c) = VF(0x2c0);
    VF(0x560) = VF(0x2c0);
}

void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_Init() {
    SCR2CPP_Context ctx(m_scr);
    VF(0x52c) = VF(0x298);
    VF(0x530) = VF(0x29c);
    VF(0x534) = VF(0x2a0);
    VF(0x538) = VF(0x2a4);
    CamFPS_CustomSensibility_InitBoundingZones();
    VF(0x564) = VF(0x2d0);
    VF(0x568) = VF(0x2d4);
    VF(0xafc) = VF(0x2d4);
    VL(0x56c) = VL(0xb0c);
    VL(0xb04) = VL(0xb0c);
    VF(0x570) = VF(0x2dc);
    VF(0x574) = VF(0x2e0);
    VF(0x578) = VF(0x2e4);
    VL(0x57c) = VL(0xb18);
    VF(0x580) = VF(0x2ec);
    VL(0x584) = VL(0x2f0);
    VL(0x588) = VL(0x2f4);
    VF(0x58c) = VF(0x2f8);
    VF(0x590) = VF(0x2fc);
    VF(0x594) = VF(0x300);
    VF(0x598) = VF(0x304);
    VF(0xb00) = VF(0x304);
    VF(0x59c) = VF(0x308);
    VL(0x5a0) = VL(0x30c);
    VL(0x5a4) = VL(0x310);
    VF(0x5a8) = VF(0x314);
    VF(0x5ac) = VF(0x318);
}

void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_SetToCustom() {
    SCR2CPP_Context ctx(m_scr);
    VL(0x0) = 5;
}

float RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetDeadZoneX() {
    SCR2CPP_Context ctx(m_scr);
    float r = VF(0x53c);
    return r;
}

float RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetDeadZoneY() {
    SCR2CPP_Context ctx(m_scr);
    float r = VF(0x540);
    return r;
}

void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_SetDeadZoneY(float f) {
    SCR2CPP_Context ctx(m_scr);
    VF(0x540) = MTH_FloatLimit_C(f, 0.0f, 0.98f);
    VF(0x544) = MTH_FloatLimit_C(f, 0.0f, 0.98f);
    VF(0x548) = MTH_FloatLimit_C(f, 0.0f, 0.98f);
    VF(0x54c) = MTH_FloatLimit_C(f, 0.0f, 0.98f);
    float q = f / 0.98f;
    UNIVF(0x6c) = q;
}

float RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetOutZoneX() {
    SCR2CPP_Context ctx(m_scr);
    float r = VF(0x550);
    return r;
}

float RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetOutZoneY() {
    SCR2CPP_Context ctx(m_scr);
    float r = VF(0x554);
    return r;
}

void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_SetOutZoneY(float f) {
    SCR2CPP_Context ctx(m_scr);
    VF(0x554) = MTH_FloatLimit_C(f, 0.0f, 0.98f);
    VF(0x558) = MTH_FloatLimit_C(f, 0.0f, 0.98f);
    VF(0x55c) = MTH_FloatLimit_C(f, 0.0f, 0.98f);
    VF(0x560) = MTH_FloatLimit_C(f, 0.0f, 0.98f);
    float q = f / 0.98f;
    UNIVF(0x74) = q;
}

long RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetPanSpeedFactor() {
    SCR2CPP_Context ctx(m_scr);
    long res = (long)MTH_FloatRound_C(50.0f * (VF(0x568) / VF(0xafc)), 1.0f);
    return res;
}

long RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetDefaultPanSpeedFactor() {
    SCR2CPP_Context ctx(m_scr);
    return 50;
}

void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_SetPanSpeedFactor(long v) {
    SCR2CPP_Context ctx(m_scr);
    long c = MTH_IntMax_C(0, MTH_IntMin_C(v, 100));
    float q = ((float)c) / 50.0f;
    VF(0x564) = 0.0f;
    VF(0x568) = q * VF(0xafc);
    UNIVL(0x58) = c;
}

long RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetMaxSpeedFactor() {
    SCR2CPP_Context ctx(m_scr);
    long res = (long)MTH_FloatRound_C(50.0f * (VF(0x598) / VF(0xb00)), 1.0f);
    return res;
}

long RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetDefaultMaxSpeedFactor() {
    SCR2CPP_Context ctx(m_scr);
    return 50;
}

void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_SetMaxSpeedFactor(long v) {
    SCR2CPP_Context ctx(m_scr);
    long c = MTH_IntMax_C(0, MTH_IntMin_C(v, 100));
    float cf = (float)c;
    VF(0x598) = (cf / 50.0f) * VF(0xb00);
    UNIVL(0x5c) = c;
}

long RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetPanPowerX() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if ((unsigned long)VL(0x56c) == (unsigned long)VL(0xb08)) {
        r = 0;
    } else if ((unsigned long)VL(0x56c) == (unsigned long)VL(0xb0c)) {
        r = 1;
    } else if ((unsigned long)VL(0x56c) == (unsigned long)VL(0xb10)) {
        r = 2;
    }
    return r;
}

long RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetDefaultPanPowerX() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_SetPanPowerX(long v) {
    SCR2CPP_Context ctx(m_scr);
    long c = MTH_IntMax_C(0, MTH_IntMin_C(v, 2));
    switch (c) {
    case 0: VL(0x56c) = VL(0xb08); break;
    case 1: VL(0x56c) = VL(0xb0c); break;
    case 2: VL(0x56c) = VL(0xb10); break;
    }
    UNIVL(0x60) = c;
}

void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_SetTiltPowerY(long v) {
    SCR2CPP_Context ctx(m_scr);
    long c = MTH_IntMax_C(0, MTH_IntMin_C(v, 2));
    switch (c) {
    case 0: VL(0x57c) = VL(0xb14); break;
    case 1: VL(0x57c) = VL(0xb18); break;
    case 2: VL(0x57c) = VL(0xb1c); break;
    }
    UNIVL(0x60) = c;
}

long RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetWMPPanPowerX() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if ((unsigned long)VL(0xb04) == (unsigned long)VL(0xb08)) {
        r = 0;
    } else if ((unsigned long)VL(0xb04) == (unsigned long)VL(0xb0c)) {
        r = 1;
    } else if ((unsigned long)VL(0xb04) == (unsigned long)VL(0xb10)) {
        r = 2;
    }
    return r;
}

long RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetDefaultWMPPanPowerX() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_SetWMPPanPowerX(long v) {
    SCR2CPP_Context ctx(m_scr);
    long c = MTH_IntMax_C(0, MTH_IntMin_C(v, 2));
    switch (c) {
    case 0: VL(0xb04) = VL(0xb08); break;
    case 1: VL(0xb04) = VL(0xb0c); break;
    case 2: VL(0xb04) = VL(0xb10); break;
    }
    UNIVL(0x64) = c;
}

void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_PickFromUniverse() {
    SCR2CPP_Context ctx(m_scr);
    CamFPS_CustomSensibility_SetDeadZoneX(0.98f * UNIVF(0x68));
    CamFPS_CustomSensibility_SetDeadZoneY(0.98f * UNIVF(0x6c));
    CamFPS_CustomSensibility_SetOutZoneX(0.98f * UNIVF(0x70));
    CamFPS_CustomSensibility_SetOutZoneY(0.98f * UNIVF(0x74));
    CamFPS_CustomSensibility_SetPanPowerX(UNIVL(0x60));
    CamFPS_CustomSensibility_SetTiltPowerY(UNIVL(0x60));
    CamFPS_CustomSensibility_SetPanSpeedFactor(UNIVL(0x58));
    CamFPS_CustomSensibility_SetMaxSpeedFactor(UNIVL(0x5c));
    CamFPS_CustomSensibility_SetWMPPanPowerX(UNIVL(0x64));
}

void RS2_Cam_FPS_libs::CamFPS_SetDebugSlash(long v) {
    SCR2CPP_Context ctx(m_scr);
    IVL(0xb8c) = v;
}

long RS2_Cam_FPS_libs::CamFPS_IsDebugSlash() {
    SCR2CPP_Context ctx(m_scr);
    long r = IVL(0xb8c);
    return r;
}

long RS2_Cam_FPS_libs::TRIGGER_TExec_CamMode(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Cam_FPS_libs*)self)->TExec_CamMode(s);
}

long RS2_Cam_FPS_libs::TRIGGER_TExec_CineCamSettings(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Cam_FPS_libs*)self)->TExec_CineCamSettings(s);
}

void RS2_Cam_FPS_libs::CamFPS_Functions_StaticInit() {
    lbl_1_bss_950 = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
}

long RS2_Cam_FPS_libs::CamFPS_Functions_Init(SCR*) {
    return 0;
}

long RS2_Cam_FPS_libs::CamFPS_CB_AfterApply(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (VL(0xacc) != 0 && VL(0xad0) != 0) {
        CamFPS_ApplyTransformations(0);
        CamFPS_UpdateControlled();
        CamFPS_ApplyTransformations(1);
        CAM_ViewMatrixSet_C(VL(0x5b0), (OBJ*)SCR_ObjMe_C());
        CAM_ViewFocalSet_C(VL(0x5b0), VF(0x630));
    }
    return 0;
}

#define VEC(o) (*(vector*)((char*)m_vars + (o)))

static unsigned short ws_vitesse[] = {0x56, 0x69, 0x74, 0x65, 0x73, 0x73, 0x65, 0x5f, 0x41, 0x6e, 0x67, 0x5f, 0x3a, 0x5f, 0};
static unsigned short ws_underscores[] = {0x5f, 0x5f, 0x5f, 0};
static unsigned short ws_angles[] = {0x41, 0x6e, 0x67, 0x6c, 0x65, 0x73, 0x5f, 0x3a, 0x5f, 0};

// BEGIN HELPERS-CamFPS_SetOrientation
inline vector SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector HorizonOf(OBJ* o) { vector r; OBJ_HorizonGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector RotatedVec(vector& v, float a, const vector& axis) { vector r; MTH_VecRotate_C((MTH_tt_Vector3*)&v, a, (MTH_tt_Vector3*)&axis, (MTH_tt_Vector3*)&r); return r; }
inline vector CrossOf(vector& a, const vector& b) { vector r; MTH_VecCrossProduct_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&r); return r; }
inline vector ToLocal(OBJ* o, vector& v) { vector r; MTH_VecGlobalToLocal_C(o, (MTH_tt_Vector3*)&v, (MTH_tt_Vector3*)&r); return r; }
inline vector ZdmLocalPosOf(DYN* d, long i) { vector r; DYN_ZDMLocalPosGet_C(d, i, (MTH_tt_Vector3*)&r); return r; }
inline float AngleOf(vector& a, vector& b, const vector& c) { return MTH_VecAngle_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c); }
inline vector ScaledVec(vector& v, float k) { return vector(v.x * k, v.y * k, v.z * k); }
inline void SubX(vector& a, const vector& b) { a.x = a.x - b.x; }
inline void SubY(vector& a, const vector& b) { a.y = a.y - b.y; }
inline void SubZ(vector& a, const vector& b) { a.z = a.z - b.z; }
inline void SubVec(vector& a, const vector& b) { SubX(a, b); SubY(a, b); SubZ(a, b); }
inline void SetVec(vector& d, const vector& s) { d = s; }
inline void SightSetV(OBJ* o, vector& s, const vector& up) { OBJ_SightSet_C(o, (MTH_tt_Vector3*)&s, (MTH_tt_Vector3*)&up); }
inline long StrDisplayAt(unsigned short* s, const vector& pos, float f) { return STR_Display_W_C(s, (MTH_tt_Vector3*)&pos, f); }
#define FMAXF(a, b) ((a) < (b) ? (b) : (a))
#define FMINF(a, b) ((a) > (b) ? (b) : (a))

// NONMATCHING: 99.4% only the 0x3d channel object (s2) gets r27 instead of r31 (mdf's register); FP webs split into per-web locals in target register order
void RS2_Cam_FPS_libs::CamFPS_SetOrientation(long p) {
    SCR2CPP_Context ctx(m_scr);
    if (PCN()->PC_GetFixedCamera() != 0) {
        return;
    }
    vector v240 = VEC(0x610);
    if (VL(0xad4) != 0) {
        v240 = vector(0.0f, 0.0f, 0.0f);
    }
    vector v234(0.0f, 1.0f, 0.0f);
    float f31a;
    float f31b;
    float f30b;
    float f22a;
    float f30c;
    float f30d;
    float f29;
    float f30a;
    float f28;
    float f27;
    float f26;
    float f25;
    float f24b;
    float f23a;
    float f23b;
    float f22z;
    float f22b;
    float f22c;
    float f21a;
    float f21b;
    float f21c;
    float f21d;
    float f21e;
    float f24a;
    float f21h;
    float f21i;
    float f21j;
    float acc1;
    float acc2;
    float mx;
    float pmax;
    float ang;
    float t;
    float fr;
    float ff;
    float t24;
    float t23;
    float t22;
    float t21;
    float e0;
    float f21f;
    float a2;
    float s22;
    float sgn;
    float s21;
    float tol;
    float f24d;
    float dd;
    float dd2;
    f29 = 0.0f;
    f28 = f29;
    if (VP(0x620) != 0) {
        f29 = PCN()->PC_GetSignalInvalidTime();
        f28 = PCN()->PC_GetSignalInvalidTimeMax();
    }
    SCR* r27 = PCN()->PC_GetInput();
    long r28 = ((RS2_InputManager_libs*)SCR_go_GetNativeObject(r27))->InputManager_IsWMPPointerUsed();
    vector v228 = ((RS2_InputManager_libs*)SCR_go_GetNativeObject(r27))->InputManager_GetWMPPointerFactor();
    f30a = 0.25f;
    if (r28 != 0) {
        SetVec(v240, vector(v228.x / 2.0f, v228.y / 2.0f, v228.z / 2.0f));
        if (v240.x > 0.0f) {
            if (VL(0x5f4) == 0) {
                if (v240.x - VEC(0x604).x > 0.0f) {
                    VEC(0x604) = v240;
                }
            } else {
                if (v240.x - VEC(0x604).x < 0.0f) {
                    VEC(0x604) = v240;
                }
            }
            dd = VEC(0x604).x - v240.x;
            if (dd > 0.1f) {
                VL(0x5f4) = 1;
            } else if (dd < -0.05f) {
                VL(0x5f4) = 0;
            }
        }
        if (v240.x < 0.0f) {
            if (VL(0x5f4) == 0) {
                if (v240.x - VEC(0x604).x < 0.0f) {
                    VEC(0x604) = v240;
                }
            } else {
                if (v240.x - VEC(0x604).x > 0.0f) {
                    VEC(0x604) = v240;
                }
            }
            dd2 = VEC(0x604).x - v240.x;
            if (dd2 < -0.1f) {
                VL(0x5f4) = 1;
            } else if (dd2 > 0.05f) {
                VL(0x5f4) = 0;
            }
        }
    } else {
        VL(0x5f4) = 0;
        VEC(0x604) = v240;
        f30a = 1.0f;
    }
    if (VL(0x5f4) != 0) {
        VF(0x5f0) = 0.5f;
    } else {
        VF(0x5f0) = 1.0f;
    }
    f21a = fAvgUpdate(m_scr, ObjFromHandle(m_obj), VEC(0x5f8), VF(0x5f0), f30a,
                     SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj)));
    f22z = MTH_FloatMin_C(MTH_FloatAbs_C(2.0f * v240.x), 2.0f);
    f22a = fAvgUpdate(m_scr, ObjFromHandle(m_obj), VEC(0x674), f22z, 0.05f,
                     SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj)));
    f23a = CamFPS_Config_GetMinVector(1).x;
    mx = CamFPS_Config_GetMaxVector(1).x;
    f24a = -1.0f;
    if (f22a > f23a && f22a < mx) {
        f24a = CamFPS_Config_GetPanPower((f22a - f23a) / (mx - f23a));
    } else if (f22a > mx && f22a < 1.0f) {
        f24a = CamFPS_Config_GetPanPower(1.0f);
    } else if (f22a >= 1.0f) {
        f24a = CamFPS_Config_GetPanPower(f22a);
    }
    f24a *= f21a;
    f31a = 0.0f;
    f21b = CamFPS_Config_GetPanMinSpeed();
    pmax = CamFPS_Config_GetPanMaxSpeed();
    VF(0x638) = f24a;
    if (f24a > 0.0f) {
        f31a = MTH_FloatAbs_C(f24a * (pmax - f21b) + f21b);
        if (v240.x < 0.0f) {
            f31a *= -1.0f;
        }
    }
    if (VL(0x824) == 1) {
        if (MTH_FloatNullEpsilon_C(VF(0x828)) != 0) {
            f31a *= 0.0f;
        } else {
            f31a *= (1.0f - MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x844), VF(0x82c) / VF(0x828)));
        }
    } else if (VL(0x824) == 0) {
        if (MTH_FloatNullEpsilon_C(VF(0x828)) == 0) {
            f31a *= MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x844), VF(0x82c) / VF(0x828));
        }
    }
    if (p != 0) {
        if (0.0f != f31a) {
            if (f29 >= f28) {
                if (0.0f != VF(0x654)) {
                    VF(0x654) -= SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj)) *
                                 (MTH_FloatSign_C(VF(0x654)) * DegToRad(m_scr, ObjFromHandle(m_obj), VF(0x5e4)));
                }
                if (f31a * VF(0x654) < 0.0f) {
                    VF(0x654) = 0.0f;
                    CamFPS_BlockingBlock(1, 0.1f);
                }
                f31a = VF(0x654);
            }
        }
    } else {
        VF(0x654) = f31a;
    }
    f27 = NormalizeAngle(m_scr, ObjFromHandle(m_obj), CamFPS_Config_GetCenterAngle());
    f26 = -NormalizeAngle(m_scr, ObjFromHandle(m_obj), CamFPS_Config_GetPitchUpMaxAngleOffset());
    f25 = NormalizeAngle(m_scr, ObjFromHandle(m_obj), CamFPS_Config_GetPitchDownMaxAngleOffset());
    vector v21c = VEC(0x624);
    f30b = f31a * SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
    if (VF(0xabc) <= 0.0f) {
        if (MTH_FloatNullEpsilon_C(VF(0xac0)) != 0) {
            if (MTH_FloatNullEpsilon_C(f30b) == 0) {
                VF(0xabc) = CamFPS_Config_GetPanAccelDuration();
                VF(0xac4) = f30b;
            }
        }
    }
    f21c = MTH_FloatSign_C(f30b);
    sgn = MTH_FloatSign_C(VF(0xac4));
    if (sgn != f21c) {
        VF(0xabc) = CamFPS_Config_GetPanAccelDuration();
        VF(0xac4) = f30b;
    }
    if (VF(0xabc) > 0.0f) {
        f21d = 0.0f;
        if (MTH_FloatNullEpsilon_C(CamFPS_Config_GetPanAccelDuration()) == 0) {
            f21d = VF(0xabc) / CamFPS_Config_GetPanAccelDuration();
        }
        f30b = f30b * (1.0f - f21d);
        VF(0xabc) -= SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
        if (VF(0xabc) <= 0.0f) {
            VF(0xabc) = 0.0f;
        }
    }
    VF(0xac0) = f30b;
    object pawn = PCN()->PC_GetPawnObj();
    vector v210;
    vector v204;
    vector v1f8;
    OBJ* s2;
    OBJ* mdf = 0;
    if (pawn.m_handle != 0) {
        mdf = OBJ_MDFGet_C((OBJ*)pawn.m_handle, 6, 0);
        if (mdf != 0) {
            if (SKL_ObjGetByChannel_C((SKL*)mdf, 0) != 0) {
                v210 = SightOf((OBJ*)pawn.m_handle);
            }
        }
        v1f8 = v210;
        ang = AngleOf(v21c, v1f8, HorizonOf((OBJ*)pawn.m_handle));
        t = ang - f27;
        if (t < 0.0f) {
            fr = t / (f26 - f27);
        } else {
            fr = -(t / (f25 - f27));
        }
        f30b *= MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x5b4), fr);
        v210 = RotatedVec(v210, f30b, vector(0.0f, 0.0f, 1.0f));
    } else {
        v210 = VEC(0x624);
        v1f8 = v210;
        v210 = RotatedVec(v210, f30b, vector(0.0f, 0.0f, 1.0f));
    }
    vector v1ec = v1f8;
    v1ec.z = 0.0f;
    if (MTH_VecNull_C((MTH_tt_Vector3*)&v1ec) == 0) {
        v204 = CrossOf(v1ec, vector(0.0f, 0.0f, 1.0f));
    } else {
        v204 = vector(1.0f, 0.0f, 0.0f);
    }
    f21e = PCN()->PC_GetPointingZonePenetretationFactor();
    vector v1e0(0.0f, 0.0f, 1.0f);
    vector v1d4;
    vector v1c8;
    vector v1bc;
    CamFPS_CompensateRotationForMovement(f21e, v210, v204, v1e0);
    v234 = v210;
    VF(0x654) = f31a;
    f30c = 2.0f * v240.y;
    f31b = AngleOf(v21c, v1f8, v204);
    if (f30c >= 0.0f) {
        t24 = CamFPS_Config_GetMinVector(1).y;
        t23 = CamFPS_Config_GetMaxVector(1).y;
        t22 = CamFPS_Config_GetMinVector(1).z;
        t21 = CamFPS_Config_GetMaxVector(1).z;
        float tv = (f30c - t24) / (t23 - t24);
        tv = FMAXF(tv, 0.0f);
        ff = (f26 - f27) * CamFPS_Config_GetTiltPower(tv) + f27;
    } else {
        t24 = CamFPS_Config_GetMinVector(0).y;
        t23 = CamFPS_Config_GetMaxVector(0).y;
        t22 = CamFPS_Config_GetMinVector(0).z;
        t21 = CamFPS_Config_GetMaxVector(0).z;
        float tv = (-f30c - t24) / (t23 - t24);
        tv = FMAXF(tv, 0.0f);
        ff = (f25 - f27) * CamFPS_Config_GetTiltPower(-tv) + f27;
    }
    if (ff <= f31b) {
        f24b = t24;
        f23b = t23;
    } else {
        f24b = t22;
        f23b = t21;
    }
    if (VL(0x834) == 1) {
        if (MTH_FloatNullEpsilon_C(VF(0x838)) != 0) {
            f30c *= 0.0f;
        } else {
            f30c *= (1.0f - MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x844), VF(0x83c) / VF(0x838)));
        }
    } else if (VL(0x834) == 0) {
        if (MTH_FloatNullEpsilon_C(VF(0x838)) == 0) {
            f30c *= MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x844), VF(0x83c) / VF(0x838));
        }
    }
    if (p != 0) {
        if (0.0f != f30c) {
            if (f29 >= f28) {
                f30c = 0.0f;
            }
        }
    }
    if (f30c >= 0.0f) {
        if (f30c > f24b) {
            if (f30c < f23b) {
                float tp = CamFPS_Config_GetTiltPower((f30c - f24b) / (f23b - f24b));
                f26 = tp * (f26 - f27) + f27;
            } else {
                f26 = f26;
            }
        } else {
            f26 = f27;
        }
    } else {
        f30c *= -1.0f;
        if (f30c > f24b) {
            if (f30c < f23b) {
                float tp = CamFPS_Config_GetTiltPower(-((f30c - f24b) / (f23b - f24b)));
                f26 = tp * (f25 - f27) + f27;
            } else {
                f26 = f25;
            }
        } else {
            f26 = f27;
        }
    }
    f21f = DegToRad(m_scr, ObjFromHandle(m_obj), CamFPS_Config_GetMaxSpeed()) * MTH_FloatSign_C(f26 - f31b);
    f30d = 1.0f;
    if (MTH_FloatAbs_C(2.0f * v240.y) < 1.0f) {
        e0 = 2.0f * MTH_FloatAbs_C(v240.y - VF(0xab8));
        f22b = FMINF(e0, 1.0f);
        a2 = FMAXF(f22b, CamFPS_Config_GetMinimalSpeedAtten());
        f30d = a2;
        f21f *= a2;
    } else {
        f21f *= MTH_FloatBlend_C(f30d, VF(0x5e8),
                  MTH_FloatLimit_C((MTH_FloatAbs_C(2.0f * v240.y) - 1.0f) / (VF(0x5ec) - 1.0f), 0.0f, 1.0f));
    }
    s22 = MTH_FloatSign_C(VF(0xaa4));
    s21 = MTH_FloatSign_C(f21f);
    if (s21 != s22) {
        VL(0xa94) = 1;
        VF(0xab8) = v240.y;
    }
    tol = DegToRad(m_scr, ObjFromHandle(m_obj), CamFPS_Config_GetAngleToResetAtten());
    if (MTH_FloatNullToler_C(f26 - f31b, tol) != 0) {
        VF(0xab8) = v240.y;
    }
    acc1 = CamFPS_Config_GetAccelDuration();
    if (VL(0xa94) != 0) {
        if (MTH_FloatNullToler_C(f26 - VF(0xab0), 0.001f) == 0) {
            VF(0xa98) = acc1;
            VF(0xa9c) = VF(0xaa4);
            VL(0xa94) = 0;
            if (MTH_FloatSign_C(f21f) != MTH_FloatSign_C(VF(0xaa4))) {
                VF(0xa9c) = 0.0f;
            }
        }
    }
    if (0.0f != VF(0xa98)) {
        VF(0xa98) -= SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
        if (VF(0xa98) < 0.0f) {
            VF(0xa98) = 0.0f;
        }
    }
    acc2 = CamFPS_Config_GetAccelPower((acc1 - VF(0xa98)) / acc1);
    f22c = MTH_FloatBlend_C(VF(0xa9c), f21f, acc2);
    f24d = 1.0f;
    f21h = DegToRad(m_scr, ObjFromHandle(m_obj), CamFPS_Config_GetDecelAngle());
    if (MTH_FloatAbs_C(f26 - f31b) < f21h) {
        f24d = CamFPS_Config_GetDecelPower(MTH_FloatAbs_C(f26 - f31b) / f21h);
        VL(0xa94) = 1;
    }
    f21i = f22c * f24d;
    if (VL(0xab4) != 0) {
        long r27s = StrDisplayAt(ws_vitesse, vector(0.2f, 0.8f, 0.0f), 0.0f);
        STR_InsFloat_C(r27s, 0x11, f21i, 4);
        STR_InsText_W_C(r27s, 0x19, ws_underscores);
        STR_InsFloat_C(r27s, 0x1d, acc2, 4);
        STR_InsText_W_C(r27s, 0x24, ws_underscores);
        STR_InsFloat_C(r27s, 0x28, f24d, 4);
        long r27y = StrDisplayAt(ws_angles, vector(0.25f, 0.9f, 0.0f), 0.0f);
        STR_InsFloat_C(r27y, 0xa, RadToDeg(m_scr, ObjFromHandle(m_obj), f26), 4);
        STR_InsText_W_C(r27y, 0x12, ws_underscores);
        STR_InsFloat_C(r27y, 0x16, RadToDeg(m_scr, ObjFromHandle(m_obj), f31b), 4);
        STR_InsText_W_C(r27y, 0x1d, ws_underscores);
        STR_InsFloat_C(r27y, 0x21, f30d, 4);
    }
    VF(0xaac) = f24d;
    VF(0xaa4) = f21i;
    VF(0xab0) = f26;
    f21j = f21i * SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj)) + f31b;
    v234 = RotatedVec(v234, f21j, v204);
    v1e0 = CrossOf(v204, v234);
    VEC(0x624) = v234;
    if (pawn.m_handle != 0) {
        v210 = v234;
        v210.z = 0.0f;
        OBJ* dyn = OBJ_MDFGet_C((OBJ*)pawn.m_handle, 0x15, 0);
        DYN_ZDMGlobalPosGet_C((DYN*)dyn, 0, (MTH_tt_Vector3*)&v1d4);
        v1d4.z = v1d4.z - DYN_ZDMSizeGet_C((DYN*)dyn, 0);
        MTH_VecNormalize_C((MTH_tt_Vector3*)&v210, (MTH_tt_Vector3*)&v1c8);
        SubVec(v1d4, v1c8 * ZdmLocalPosOf((DYN*)dyn, 0).y);
        OBJ_PosSet_C((OBJ*)pawn.m_handle, (MTH_tt_Vector3*)&v1d4);
        SightSetV((OBJ*)pawn.m_handle, v210, vector(0.0f, 0.0f, 1.0f));
        if (mdf != 0) {
            OBJ* s1 = (OBJ*)SKL_ObjGetByChannel_C((SKL*)mdf, 1);
            s2 = (OBJ*)SKL_ObjGetByChannel_C((SKL*)mdf, 0x3d);
            if (s1 != 0) {
                if (s2 != 0) {
                    OBJ_PosSet_C(s2, (MTH_tt_Vector3*)&PosOf(s1));
                    MTH_tt_Matrix44 m258;
                    OBJ_RotationGetM44_C(s1, &m258);
                    OBJ_RotationSetM44_C(s2, &m258);
                    OBJ_HorizonGet_C(s2, (MTH_tt_Vector3*)&v1bc);
                    v1bc.z = 0.0f;
                    OBJ_RotateAroundLocalAxis_C(s2, (MTH_tt_Vector3*)&ToLocal(s2, v1bc), -f21j);
                    VF(0x658) = f21j;
                    VF(0x634) = f21j;
                }
            }
        }
    }
}

// Keeps the weak vector::operator-= (__ami__6vectorFRC6vector) emitted in this unit; SetOrientation subtracts inline.
static void CamFPS_EmitAmi(vector& a, const vector& b) { a -= b; }
