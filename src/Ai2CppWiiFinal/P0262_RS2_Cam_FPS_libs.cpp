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
float MTH_FloatNullEpsilon_C(float);
float MTH_FloatNullToler_C(float, float);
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

TODO_REPLACE_ME
