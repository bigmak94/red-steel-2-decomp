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

static void* lbl_1_bss_950;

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

// NONMATCHING: 98% register assignment of this/params differs
void RS2_Cam_FPS_libs::CamFPS_StartProceduralSlash(vector dir, long mode) {
    SCR2CPP_Context ctx(m_scr);
    vector a(0.0f, 0.0f, 1.0f);
    vector b(1.0f, 0.0f, 0.0f);
    float ang = MTH_VecAngle_C((MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&dir, (MTH_tt_Vector3*)&a);
    float f31 = -RadToDeg(m_scr, ObjFromHandle(m_obj), ang);
    switch (mode) {
    case 1:
        VF(0x8a8) = 0.5f;
        VF(0x894) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8b0), f31);
        VF(0x894) *= 0.0f;
        VF(0x898) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8b4), f31);
        VF(0x898) *= 0.0f;
        VF(0x89c) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8b8), f31);
        VF(0x89c) *= 0.0f;
        VF(0x8a0) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8bc), f31);
        VF(0x8a0) *= 0.0f;
        VL(0x8ac) = VL(0x8c0);
        break;
    case 4:
        VF(0x8a8) = 1.0f;
        VF(0x894) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8b0), f31);
        VF(0x894) *= 1.25f;
        VF(0x898) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8b4), f31);
        VF(0x898) *= 1.25f;
        VF(0x89c) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8b8), f31);
        VF(0x89c) *= 1.25f;
        VF(0x8a0) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8bc), f31);
        VF(0x8a0) *= 1.25f;
        VL(0x8ac) = VL(0x8c4);
        break;
    default:
        VF(0x8a8) = 1.0f;
        VF(0x894) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8b0), f31);
        VF(0x894) *= 0.75f;
        VF(0x898) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8b4), f31);
        VF(0x898) *= 0.75f;
        VF(0x89c) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8b8), f31);
        VF(0x89c) *= 0.75f;
        VF(0x8a0) = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8bc), f31);
        VF(0x8a0) *= 0.75f;
        VL(0x8ac) = VL(0x8c0);
        break;
    }
    VF(0x8a4) = VF(0x8a8);
    VF(0x894) = DegToRad(m_scr, ObjFromHandle(m_obj), VF(0x894));
    VF(0x898) = DegToRad(m_scr, ObjFromHandle(m_obj), VF(0x898));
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

// NONMATCHING: 99% register assignment of this differs
void RS2_Cam_FPS_libs::CamFPS_UpdateProceduralSlash() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* o = OBJ_MDFGet_C((OBJ*)lbl_1_bss_950, 6, 0);
    SKL* s1 = SKL_ObjGetByChannel_C((SKL*)o, 0x3d);
    SKL_ObjGetByChannel_C((SKL*)o, 1);
    if (!MTH_FloatNullEpsilon_C(VF(0x8a4))) {
        float dt = TIME_GetDT_C();
        VF(0x8a4) = VF(0x8a4) - dt;
        if (VF(0x8a4) < 0.0f) {
            VF(0x8a4) = 0.0f;
        }
    }
    if (!MTH_FloatNullEpsilon_C(VF(0x8a8))) {
        float f31 = MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x8ac), 1.0f - VF(0x8a4) / VF(0x8a8));
        VF(0x874) = MTH_FloatBlend_C(VF(0x884), VF(0x894), f31);
        VF(0x878) = MTH_FloatBlend_C(VF(0x888), VF(0x898), f31);
        VF(0x87c) = MTH_FloatBlend_C(VF(0x88c), VF(0x89c), f31);
        VF(0x880) = MTH_FloatBlend_C(VF(0x890), VF(0x8a0), f31);
    }
    OBJ_RotateLocalZ_C((OBJ*)s1, -VF(0x878));
    OBJ_RotateLocalX_C((OBJ*)s1, VF(0x874));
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

// NONMATCHING: 94% int-to-float conversion constant/register order differs
void RS2_Cam_FPS_libs::CamFPS_CustomSensibility_SetPanSpeedFactor(long v) {
    SCR2CPP_Context ctx(m_scr);
    long c = MTH_IntMax_C(0, MTH_IntMin_C(v, 100));
    float cf = (float)c;
    VF(0x564) = 0.0f;
    VF(0x568) = (cf / 50.0f) * VF(0xafc);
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

// NONMATCHING: 98% register allocation of m_vars
long RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetPanPowerX() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    unsigned long cur = (unsigned long)VL(0x56c);
    if (cur == (unsigned long)VL(0xb08)) {
        r = 0;
    } else if (cur == (unsigned long)VL(0xb0c)) {
        r = 1;
    } else if (cur == (unsigned long)VL(0xb10)) {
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

// NONMATCHING: 98% register allocation of m_vars
long RS2_Cam_FPS_libs::CamFPS_CustomSensibility_GetWMPPanPowerX() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    unsigned long cur = (unsigned long)VL(0xb04);
    if (cur == (unsigned long)VL(0xb08)) {
        r = 0;
    } else if (cur == (unsigned long)VL(0xb0c)) {
        r = 1;
    } else if (cur == (unsigned long)VL(0xb10)) {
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

// NONMATCHING: 91% stack frame/local layout and some float branch sense differ
void RS2_Cam_FPS_libs::CamFPS_SetOrientation(long p) {
    SCR2CPP_Context ctx(m_scr);
    if (PCN()->PC_GetFixedCamera() != 0) {
        return;
    }
    vector v240 = VEC(0x610);
    vector v234(0.0f, 1.0f, 0.0f);
    vector v210;
    vector v1f8;
    vector v174;
    vector v180;
    vector v204;
    vector v9c;
    vector v90;
    vector v1d4;
    vector v1c8;
    vector v78;
    vector v84;
    vector v60;
    vector v1bc;
    vector v54;
    MTH_tt_Matrix44 m258;
    if (VL(0xad4) != 0) {
        v240 = vector(0.0f, 0.0f, 0.0f);
    }
    float f29 = 0.0f;
    float f28 = f29;
    if (VP(0x620) != 0) {
        f29 = PCN()->PC_GetSignalInvalidTime();
        f28 = PCN()->PC_GetSignalInvalidTimeMax();
    }
    SCR* r27 = PCN()->PC_GetInput();
    long r28 = ((RS2_InputManager_libs*)SCR_go_GetNativeObject(r27))->InputManager_IsWMPPointerUsed();
    vector v228 = ((RS2_InputManager_libs*)SCR_go_GetNativeObject(r27))->InputManager_GetWMPPointerFactor();
    float f30 = 0.25f;
    float f21 = 0.0f;
    float f22 = 0.0f;
    float f23 = 0.0f;
    float f24 = 0.0f;
    float f26 = 0.0f;
    float f25 = 0.0f;
    float f27 = 0.0f;
    float f31 = 0.0f;
    if (r28 != 0) {
        vector v1a4(v228.x * 0.5f, v228.y * 0.5f, v228.z * 0.5f);
        v240 = v1a4;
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
            float dd = VEC(0x604).x - v240.x;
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
            float dd2 = VEC(0x604).x - v240.x;
            if (dd2 < -0.1f) {
                VL(0x5f4) = 1;
            } else if (dd2 > 0.05f) {
                VL(0x5f4) = 0;
            }
        }
    } else {
        VL(0x5f4) = 0;
        VEC(0x604) = v240;
        f30 = 1.0f;
    }
    if (VL(0x5f4) != 0) {
        VF(0x5f0) = 0.5f;
    } else {
        VF(0x5f0) = 1.0f;
    }
    float dt1 = SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
    f21 = fAvgUpdate(m_scr, ObjFromHandle(m_obj), VEC(0x5f8), VF(0x5f0), f30, dt1);
    f22 = MTH_FloatMin_C(MTH_FloatAbs_C(2.0f * v240.x), 2.0f);
    float dt2 = SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
    f22 = fAvgUpdate(m_scr, ObjFromHandle(m_obj), VEC(0x674), f22, 0.05f, dt2);
    vector v198 = CamFPS_Config_GetMinVector(1);
    f23 = v198.x;
    vector v18c = CamFPS_Config_GetMaxVector(1);
    f24 = -1.0f;
    if (f22 > f23) {
        if (f22 < v18c.x) {
            f24 = CamFPS_Config_GetPanPower((f22 - f23) / (v18c.x - f23));
            goto EBE0;
        }
    }
    if (f22 > v18c.x) {
        if (f22 < 1.0f) {
            f24 = CamFPS_Config_GetPanPower(1.0f);
            goto EBE0;
        }
    }
    if (f22 >= 1.0f) {
        f24 = CamFPS_Config_GetPanPower(f22);
    }
EBE0:
    f24 = f24 * f21;
    f31 = 0.0f;
    f21 = CamFPS_Config_GetPanMinSpeed();
    float pmax = CamFPS_Config_GetPanMaxSpeed();
    VF(0x638) = f24;
    if (f24 > 0.0f) {
        f31 = MTH_FloatAbs_C(f24 * (pmax - f21) + f21);
        if (v240.x < 0.0f) {
            f31 = f31 * -1.0f;
        }
    }
    if (VL(0x824) == 1) {
        if (MTH_FloatNullEpsilon_C(VF(0x828)) != 0) {
            f31 *= 0.0f;
        } else {
            f31 *= (1.0f - MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x844), VF(0x82c) / VF(0x828)));
        }
    } else if (VL(0x824) == 0) {
        if (MTH_FloatNullEpsilon_C(VF(0x828)) == 0) {
            f31 *= MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x844), VF(0x82c) / VF(0x828));
        }
    }
    if (p != 0) {
        if (0.0f != f31) {
            if (f29 >= f28) {
                if (0.0f != VF(0x654)) {
                    float dg = DegToRad(m_scr, ObjFromHandle(m_obj), VF(0x5e4));
                    f21 = MTH_FloatSign_C(VF(0x654)) * dg;
                    float dt3 = SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
                    VF(0x654) = VF(0x654) - dt3 * f21;
                }
                if (f31 * VF(0x654) < 0.0f) {
                    VF(0x654) = 0.0f;
                    CamFPS_BlockingBlock(1, 0.1f);
                }
                f31 = VF(0x654);
            }
        }
    } else {
        VF(0x654) = f31;
    }
    ObjFromHandle o34(m_obj);
    f27 = NormalizeAngle(m_scr, o34, CamFPS_Config_GetCenterAngle());
    ObjFromHandle o30(m_obj);
    f26 = -NormalizeAngle(m_scr, o30, CamFPS_Config_GetPitchUpMaxAngleOffset());
    ObjFromHandle o2c(m_obj);
    f25 = NormalizeAngle(m_scr, o2c, CamFPS_Config_GetPitchDownMaxAngleOffset());
    vector v21c = VEC(0x624);
    ObjFromHandle o28(m_obj);
    float dt4 = SlowMotion_GetRealDT(m_scr, o28);
    f30 = f31 * dt4;
    if (VF(0xabc) <= 0.0f) {
        if (MTH_FloatNullEpsilon_C(VF(0xac0)) != 0) {
            if (MTH_FloatNullEpsilon_C(f30) == 0) {
                VF(0xabc) = CamFPS_Config_GetPanAccelDuration();
                VF(0xac4) = f30;
            }
        }
    }
    f21 = MTH_FloatSign_C(f30);
    if (MTH_FloatSign_C(VF(0xac4)) != f21) {
        VF(0xabc) = CamFPS_Config_GetPanAccelDuration();
        VF(0xac4) = f30;
    }
    f21 = 0.0f;
    if (VF(0xabc) > 0.0f) {
        if (MTH_FloatNullEpsilon_C(CamFPS_Config_GetPanAccelDuration()) == 0) {
            f21 = VF(0xabc) / CamFPS_Config_GetPanAccelDuration();
        }
        ObjFromHandle o24(m_obj);
        f30 = f30 * (1.0f - f21);
        float dt5 = SlowMotion_GetRealDT(m_scr, o24);
        VF(0xabc) = VF(0xabc) - dt5;
        if (VF(0xabc) <= 0.0f) {
            VF(0xabc) = 0.0f;
        }
    }
    VF(0xac0) = f30;
    object pawn = PCN()->PC_GetPawnObj();
    OBJ* mdf = 0;
    if (pawn.m_handle != 0) {
        mdf = OBJ_MDFGet_C((OBJ*)pawn.m_handle, 6, 0);
        if (mdf != 0) {
            if (SKL_ObjGetByChannel_C((SKL*)mdf, 0) != 0) {
                OBJ_SightGet_C((OBJ*)pawn.m_handle, (MTH_tt_Vector3*)&v180);
                v210 = v180;
            }
        }
        v1f8 = v210;
        OBJ_HorizonGet_C((OBJ*)pawn.m_handle, (MTH_tt_Vector3*)&v174);
        float ang = MTH_VecAngle_C((MTH_tt_Vector3*)&v21c, (MTH_tt_Vector3*)&v1f8, (MTH_tt_Vector3*)&v174);
        float t = ang - f27;
        float fr;
        if (t < 0.0f) {
            fr = t / (f26 - f27);
        } else {
            fr = -(t / (f25 - f27));
        }
        f30 = f30 * MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x5b4), fr);
        vector v15c(0.0f, 0.0f, 1.0f);
        vector v168;
        MTH_VecRotate_C((MTH_tt_Vector3*)&v210, f30, (MTH_tt_Vector3*)&v15c, (MTH_tt_Vector3*)&v168);
        v210 = v168;
    } else {
        v210 = VEC(0x624);
        v1f8 = v210;
        vector v144(0.0f, 0.0f, 1.0f);
        vector v150;
        MTH_VecRotate_C((MTH_tt_Vector3*)&v210, f30, (MTH_tt_Vector3*)&v144, (MTH_tt_Vector3*)&v150);
        v210 = v150;
    }
    vector v1ec = v1f8;
    v1ec.z = 0.0f;
    if (MTH_VecNull_C((MTH_tt_Vector3*)&v1ec) == 0) {
        vector v12c(0.0f, 0.0f, 1.0f);
        vector v138;
        MTH_VecCrossProduct_C((MTH_tt_Vector3*)&v1ec, (MTH_tt_Vector3*)&v12c, (MTH_tt_Vector3*)&v138);
        v204 = v138;
    } else {
        vector v120(1.0f, 0.0f, 0.0f);
        v204 = v120;
    }
    f21 = PCN()->PC_GetPointingZonePenetretationFactor();
    vector v1e0(0.0f, 0.0f, 1.0f);
    CamFPS_CompensateRotationForMovement(f21, v210, v204, v1e0);
    v234 = v210;
    VF(0x654) = f31;
    f30 = 2.0f * v240.y;
    f31 = MTH_VecAngle_C((MTH_tt_Vector3*)&v21c, (MTH_tt_Vector3*)&v1f8, (MTH_tt_Vector3*)&v204);
    if (f30 >= 0.0f) {
        vector v114 = CamFPS_Config_GetMinVector(1);
        float g24 = v114.y;
        vector v108 = CamFPS_Config_GetMaxVector(1);
        float g23 = v108.y;
        vector v0fc = CamFPS_Config_GetMinVector(1);
        float g22 = v0fc.y;
        vector v0f0 = CamFPS_Config_GetMaxVector(1);
        float g21 = v0f0.y;
        float tv = (f30 - g24) / (g23 - g24);
        if (!(tv >= 0.0f)) {
            tv = 0.0f;
        }
        float tp = CamFPS_Config_GetTiltPower(tv);
        float ff = (f26 - f27) * tp + f27;
        f24 = g24;
        f23 = g23;
        if (ff <= f31) {
            f24 = g22;
            f23 = g21;
        }
    } else {
        vector v0e4 = CamFPS_Config_GetMinVector(0);
        float g24 = v0e4.y;
        vector v0d8 = CamFPS_Config_GetMaxVector(0);
        float g23 = v0d8.y;
        vector v0cc = CamFPS_Config_GetMinVector(0);
        float g22 = v0cc.y;
        vector v0c0 = CamFPS_Config_GetMaxVector(0);
        float g21 = v0c0.y;
        float tv = (-f30 - g24) / (g23 - g24);
        float t2 = tv;
        if (!(t2 >= 0.0f)) {
            t2 = 0.0f;
        }
        float tp = CamFPS_Config_GetTiltPower(-t2);
        float ff = (f25 - f27) * tp + f27;
        f24 = g24;
        f23 = g23;
        if (ff <= f31) {
            f24 = g22;
            f23 = g21;
        }
    }
    if (VL(0x834) == 1) {
        if (MTH_FloatNullEpsilon_C(VF(0x838)) != 0) {
            f30 *= 0.0f;
        } else {
            f30 *= (1.0f - MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x844), VF(0x83c) / VF(0x838)));
        }
    } else if (VL(0x834) == 0) {
        if (MTH_FloatNullEpsilon_C(VF(0x838)) == 0) {
            f30 *= MTH_FloatCurve_C((MTH_tt_Curve*)VP(0x844), VF(0x83c) / VF(0x838));
        }
    }
    if (p != 0) {
        if (0.0f != f30) {
            if (f29 >= f28) {
                f30 = 0.0f;
            }
        }
    }
    if (f30 >= 0.0f) {
        if (f30 > f24) {
            if (f30 < f23) {
                float tq = CamFPS_Config_GetTiltPower((f30 - f24) / (f23 - f24));
                f26 = tq * (f26 - f27) + f27;
            }
        } else {
            f26 = f27;
        }
    } else {
        f30 = f30 * -1.0f;
        if (f30 > f24) {
            if (f30 < f23) {
                float tq = CamFPS_Config_GetTiltPower(-((f30 - f24) / (f23 - f24)));
                f26 = tq * (f25 - f27) + f27;
            } else {
                f26 = f25;
            }
        } else {
            f26 = f27;
        }
    }
    ObjFromHandle o20(m_obj);
    f21 = MTH_FloatSign_C(f26 - f31);
    f21 = DegToRad(m_scr, o20, CamFPS_Config_GetMaxSpeed()) * f21;
    f30 = 1.0f;
    float ab = MTH_FloatAbs_C(2.0f * v240.y);
    if (ab < f30) {
        float h = MTH_FloatAbs_C(v240.y - VF(0xab8));
        float f22b = 1.0f;
        float e0 = 2.0f * h;
        if (e0 <= 1.0f) {
            f22b = e0;
        }
        float a2;
        if (f22b < CamFPS_Config_GetMinimalSpeedAtten()) {
            a2 = CamFPS_Config_GetMinimalSpeedAtten();
        } else {
            a2 = f22b;
        }
        f30 = a2;
        f21 = f21 * a2;
    } else {
        float ab2 = MTH_FloatAbs_C(2.0f * v240.y);
        float lim = MTH_FloatLimit_C((ab2 - f30) / (VF(0x5ec) - f30), 0.0f, f30);
        f21 = f21 * MTH_FloatBlend_C(f30, VF(0x5e8), lim);
    }
    float s22 = MTH_FloatSign_C(VF(0xaa4));
    float s21 = MTH_FloatSign_C(f21);
    if (s21 != s22) {
        VL(0xa94) = 1;
        VF(0xab8) = v240.y;
    }
    ObjFromHandle o1c(m_obj);
    float tol = DegToRad(m_scr, o1c, CamFPS_Config_GetAngleToResetAtten());
    if (MTH_FloatNullToler_C(f26 - f31, tol) != 0) {
        VF(0xab8) = v240.y;
    }
    float acc = CamFPS_Config_GetAccelDuration();
    if (VL(0xa94) != 0) {
        if (MTH_FloatNullToler_C(f26 - VF(0xab0), 0.001f) == 0) {
            VF(0xa98) = acc;
            VF(0xa9c) = VF(0xaa4);
            VL(0xa94) = 0;
            if (MTH_FloatSign_C(f21) != MTH_FloatSign_C(VF(0xaa4))) {
                VF(0xa9c) = 0.0f;
            }
        }
    }
    if (VF(0xa98) != 0.0f) {
        ObjFromHandle o18(m_obj);
        float dt6 = SlowMotion_GetRealDT(m_scr, o18);
        VF(0xa98) = VF(0xa98) - dt6;
        if (VF(0xa98) < 0.0f) {
            VF(0xa98) = 0.0f;
        }
    }
    acc = CamFPS_Config_GetAccelPower((acc - VF(0xa98)) / acc);
    f22 = MTH_FloatBlend_C(VF(0xa9c), f21, acc);
    float f24d = 1.0f;
    ObjFromHandle o14(m_obj);
    f21 = DegToRad(m_scr, o14, CamFPS_Config_GetDecelAngle());
    if (MTH_FloatAbs_C(f26 - f31) < f21) {
        f24d = CamFPS_Config_GetDecelPower(MTH_FloatAbs_C(f26 - f31) / f21);
        VL(0xa94) = 1;
    }
    f21 = f22 * f24d;
    if (VL(0xab4) != 0) {
        vector v0b4(0.2f, 0.8f, 0.0f);
        long r27s = STR_Display_W_C(ws_vitesse, (MTH_tt_Vector3*)&v0b4, 0.0f);
        STR_InsFloat_C(r27s, 0x11, f21, 4);
        STR_InsText_W_C(r27s, 0x19, ws_underscores);
        STR_InsFloat_C(r27s, 0x1d, acc, 4);
        STR_InsText_W_C(r27s, 0x24, ws_underscores);
        STR_InsFloat_C(r27s, 0x28, f24d, 4);
        vector v0a8(0.25f, 0.9f, 0.0f);
        long r27y = STR_Display_W_C(ws_angles, (MTH_tt_Vector3*)&v0a8, 0.0f);
        ObjFromHandle o10(m_obj);
        float rd1 = RadToDeg(m_scr, o10, f26);
        STR_InsFloat_C(r27y, 0xa, rd1, 4);
        STR_InsText_W_C(r27y, 0x12, ws_underscores);
        ObjFromHandle o0c(m_obj);
        float rd2 = RadToDeg(m_scr, o0c, f31);
        STR_InsFloat_C(r27y, 0x16, rd2, 4);
        STR_InsText_W_C(r27y, 0x1d, ws_underscores);
        STR_InsFloat_C(r27y, 0x21, f30, 4);
    }
    VF(0xaac) = f24d;
    VF(0xaa4) = f21;
    VF(0xab0) = f26;
    ObjFromHandle o8(m_obj);
    float dt7 = SlowMotion_GetRealDT(m_scr, o8);
    f21 = f21 * dt7 + f31;
    MTH_VecRotate_C((MTH_tt_Vector3*)&v234, f21, (MTH_tt_Vector3*)&v204, (MTH_tt_Vector3*)&v9c);
    v234 = v9c;
    MTH_VecCrossProduct_C((MTH_tt_Vector3*)&v204, (MTH_tt_Vector3*)&v234, (MTH_tt_Vector3*)&v90);
    v1e0 = v90;
    VEC(0x624) = v234;
    if (pawn.m_handle != 0) {
        v210 = v234;
        v210.z = 0.0f;
        OBJ* dyn = OBJ_MDFGet_C((OBJ*)pawn.m_handle, 0x15, 0);
        DYN_ZDMGlobalPosGet_C((DYN*)dyn, 0, (MTH_tt_Vector3*)&v1d4);
        float sz = DYN_ZDMSizeGet_C((DYN*)dyn, 0);
        v1d4.z = v1d4.z - sz;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&v210, (MTH_tt_Vector3*)&v1c8);
        DYN_ZDMLocalPosGet_C((DYN*)dyn, 0, (MTH_tt_Vector3*)&v78);
        v84 = v1c8 * v78.y;
        v1d4.x = v1d4.x - v84.x;
        v1d4.y = v1d4.y - v84.y;
        v1d4.z = v1d4.z - v84.z;
        OBJ_PosSet_C((OBJ*)pawn.m_handle, (MTH_tt_Vector3*)&v1d4);
        vector v6c(0.0f, 0.0f, 1.0f);
        OBJ_SightSet_C((OBJ*)pawn.m_handle, (MTH_tt_Vector3*)&v210, (MTH_tt_Vector3*)&v6c);
        if (dyn != 0) {
            OBJ* s1 = (OBJ*)SKL_ObjGetByChannel_C((SKL*)dyn, 1);
            OBJ* s2 = (OBJ*)SKL_ObjGetByChannel_C((SKL*)dyn, 0x3d);
            if (s1 != 0) {
                if (s2 != 0) {
                    OBJ_PosGet_C(s1, (MTH_tt_Vector3*)&v60);
                    OBJ_PosSet_C(s2, (MTH_tt_Vector3*)&v60);
                    OBJ_RotationGetM44_C(s1, &m258);
                    OBJ_RotationSetM44_C(s2, &m258);
                    OBJ_HorizonGet_C(s2, (MTH_tt_Vector3*)&v1bc);
                    v1bc.z = 0.0f;
                    MTH_VecGlobalToLocal_C(s2, (MTH_tt_Vector3*)&v1bc, (MTH_tt_Vector3*)&v54);
                    OBJ_RotateAroundLocalAxis_C(s2, (MTH_tt_Vector3*)&v54, -f21);
                    VF(0x658) = f21;
                    VF(0x634) = f21;
                }
            }
        }
    }
}
