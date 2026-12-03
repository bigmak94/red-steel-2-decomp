#include "ai2cpp/interfaces.h"

// Forward declarations of types used only by reference/by-value in declarations.
struct st_CameraShake;
struct sCameraAxisStatus;
struct MTH_tt_Curve;
float DegToRad(SCR* scr, object o, float v);
float MTH_FloatCurve_C(MTH_tt_Curve* c, float v);
long MTH_IntModulo_C(long a, long b);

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

// Per-sensibility table entry: m_vars + sens * 0x84 (sens = first word of m_vars)
#define CAM_ENTRY(v) ((char*)(v) + *(long*)(v) * 0x84)

// CamFPS_Public_StaticInit__16RS2_Cam_FPS_libsFv
void RS2_Cam_FPS_libs::CamFPS_Public_StaticInit() {}

// CamFPS_Public_Init__16RS2_Cam_FPS_libsFP3SCR
long RS2_Cam_FPS_libs::CamFPS_Public_Init(SCR*) { return 0; }

// CamFPS_GetViewportIndex__16RS2_Cam_FPS_libsFv
long RS2_Cam_FPS_libs::CamFPS_GetViewportIndex() {
    SCR2CPP_Context ctx(m_scr);
    long rv = *(long*)((char*)m_vars + 0x5b0);
    return rv;
}

// CamFPS_GetRotationAngleY__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_GetRotationAngleY() {
    SCR2CPP_Context ctx(m_scr);
    float rv = *(float*)((char*)m_vars + 0x658);
    return rv;
}

// CamFPS_GetRotationXRatio__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_GetRotationXRatio() {
    SCR2CPP_Context ctx(m_scr);
    float rv = *(float*)((char*)m_vars + 0x638);
    return rv;
}

// NONMATCHING: 98% register allocation of the -1.0f constant in the first block (variants tried, none better)
// CamFPS_UpdatePointer__16RS2_Cam_FPS_libsF6vector
void RS2_Cam_FPS_libs::CamFPS_UpdatePointer(vector p) {
    SCR2CPP_Context ctx(m_scr);
    *(vector*)((char*)m_vars + 0x610) = p;
    vector t(0.5f, 0.5f, 0.0f);
    vector* v = (vector*)((char*)m_vars + 0x610);
    v->x = v->x - t.x;
    v->y = v->y - t.y;
    v->z = v->z - t.z;
    *(float*)((char*)m_vars + 0x614) = *(float*)((char*)m_vars + 0x614) * -1.0f;
    *(float*)((char*)m_vars + 0x618) = 0.0f;
}

// CamFPS_GetSensibility__16RS2_Cam_FPS_libsFv
long RS2_Cam_FPS_libs::CamFPS_GetSensibility() {
    SCR2CPP_Context ctx(m_scr);
    long rv = *(long*)m_vars;
    return rv;
}

// CamFPS_SetSensibility__16RS2_Cam_FPS_libsFl
void RS2_Cam_FPS_libs::CamFPS_SetSensibility(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)m_vars = v;
}

// CamFPS_NextSensibility__16RS2_Cam_FPS_libsFv
void RS2_Cam_FPS_libs::CamFPS_NextSensibility() {
    SCR2CPP_Context ctx(m_scr);
    CamFPS_SetSensibility(MTH_IntModulo_C(CamFPS_GetSensibility() + 1, 4));
}

// CamFPS_PrevSensibility__16RS2_Cam_FPS_libsFv
void RS2_Cam_FPS_libs::CamFPS_PrevSensibility() {
    SCR2CPP_Context ctx(m_scr);
    CamFPS_SetSensibility(MTH_IntModulo_C(CamFPS_GetSensibility() + 3, 4));
}

// CamFPS_Config_GetFocalValue__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetFocalValue() {
    SCR2CPP_Context ctx(m_scr);
    float rv = DegToRad(m_scr, *(object*)&m_obj, *(float*)(CAM_ENTRY(m_vars) + 0x298));
    return rv;
}

// CamFPS_Config_GetCenterAngle__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetCenterAngle() {
    SCR2CPP_Context ctx(m_scr);
    float rv = DegToRad(m_scr, *(object*)&m_obj, *(float*)((char*)m_vars + 0xa80) + *(float*)(CAM_ENTRY(m_vars) + 0x29c));
    return rv;
}

// CamFPS_Config_GetPitchUpMaxAngleOffset__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetPitchUpMaxAngleOffset() {
    SCR2CPP_Context ctx(m_scr);
    float rv = DegToRad(m_scr, *(object*)&m_obj, *(float*)(CAM_ENTRY(m_vars) + 0x2a0));
    return rv;
}

// CamFPS_Config_GetPitchDownMaxAngleOffset__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetPitchDownMaxAngleOffset() {
    SCR2CPP_Context ctx(m_scr);
    float rv = DegToRad(m_scr, *(object*)&m_obj, *(float*)(CAM_ENTRY(m_vars) + 0x2a4));
    return rv;
}

// CamFPS_Config_GetMinVector__16RS2_Cam_FPS_libsFl
vector RS2_Cam_FPS_libs::CamFPS_Config_GetMinVector(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (idx != 0) {
        return vector(*(float*)(CAM_ENTRY(m_vars) + 0x2a8), *(float*)(CAM_ENTRY(m_vars) + 0x2ac), *(float*)(CAM_ENTRY(m_vars) + 0x2b0));
    }
    return vector(*(float*)(CAM_ENTRY(m_vars) + 0x2a8), *(float*)(CAM_ENTRY(m_vars) + 0x2b4), *(float*)(CAM_ENTRY(m_vars) + 0x2b8));
}

// CamFPS_Config_GetMaxVector__16RS2_Cam_FPS_libsFl
vector RS2_Cam_FPS_libs::CamFPS_Config_GetMaxVector(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (idx != 0) {
        return vector(*(float*)(CAM_ENTRY(m_vars) + 0x2bc), *(float*)(CAM_ENTRY(m_vars) + 0x2c0), *(float*)(CAM_ENTRY(m_vars) + 0x2c4));
    }
    return vector(*(float*)(CAM_ENTRY(m_vars) + 0x2bc), *(float*)(CAM_ENTRY(m_vars) + 0x2c8), *(float*)(CAM_ENTRY(m_vars) + 0x2cc));
}

// CamFPS_Config_GetPanMinSpeed__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetPanMinSpeed() {
    SCR2CPP_Context ctx(m_scr);
    float rv = DegToRad(m_scr, *(object*)&m_obj, *(float*)(CAM_ENTRY(m_vars) + 0x2d0));
    return rv;
}

// CamFPS_Config_GetPanMaxSpeed__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetPanMaxSpeed() {
    SCR2CPP_Context ctx(m_scr);
    float rv = DegToRad(m_scr, *(object*)&m_obj, *(float*)(CAM_ENTRY(m_vars) + 0x2d4));
    return rv;
}

// CamFPS_Config_GetPanPower__16RS2_Cam_FPS_libsFf
float RS2_Cam_FPS_libs::CamFPS_Config_GetPanPower(float f) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)m_vars == 5) {
        if (f <= 1.0f) {
            return MTH_FloatCurve_C(*(MTH_tt_Curve**)((char*)m_vars + 0x56c), f);
        }
        return MTH_FloatCurve_C(*(MTH_tt_Curve**)((char*)m_vars + 0xb04), f);
    }
    return MTH_FloatCurve_C(*(MTH_tt_Curve**)(CAM_ENTRY(m_vars) + 0x2d8), f);
}

// CamFPS_Config_GetTiltLag__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetTiltLag() {
    SCR2CPP_Context ctx(m_scr);
    float rv = *(float*)(CAM_ENTRY(m_vars) + 0x2e4);
    return rv;
}

// CamFPS_Config_GetTiltBufferSize__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetTiltBufferSize() {
    SCR2CPP_Context ctx(m_scr);
    float rv = *(float*)(CAM_ENTRY(m_vars) + 0x2ec);
    return rv;
}

// CamFPS_Config_GetTiltBufferLag__16RS2_Cam_FPS_libsFfl
float RS2_Cam_FPS_libs::CamFPS_Config_GetTiltBufferLag(float f, long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (idx != 0) {
        return MTH_FloatCurve_C(*(MTH_tt_Curve**)(CAM_ENTRY(m_vars) + 0x2f0), f);
    }
    return MTH_FloatCurve_C(*(MTH_tt_Curve**)(CAM_ENTRY(m_vars) + 0x2f4), f);
}

// CamFPS_Config_GetTiltPower__16RS2_Cam_FPS_libsFf
float RS2_Cam_FPS_libs::CamFPS_Config_GetTiltPower(float f) {
    SCR2CPP_Context ctx(m_scr);
    return MTH_FloatCurve_C(*(MTH_tt_Curve**)(CAM_ENTRY(m_vars) + 0x2e8), f);
}

// CamFPS_Config_GetFloatingRotationX__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetFloatingRotationX() {
    SCR2CPP_Context ctx(m_scr);
    float rv = DegToRad(m_scr, *(object*)&m_obj, *(float*)(CAM_ENTRY(m_vars) + 0x2dc));
    return rv;
}

// CamFPS_Config_GetFloatingDeadZone__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetFloatingDeadZone() {
    SCR2CPP_Context ctx(m_scr);
    float rv = *(float*)(CAM_ENTRY(m_vars) + 0x2e0);
    return rv;
}

// CamFPS_Config_GetMinimalSpeedAtten__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetMinimalSpeedAtten() {
    SCR2CPP_Context ctx(m_scr);
    float rv = *(float*)(CAM_ENTRY(m_vars) + 0x2f8);
    return rv;
}

// CamFPS_Config_GetAngleToResetAtten__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetAngleToResetAtten() {
    SCR2CPP_Context ctx(m_scr);
    float rv = *(float*)(CAM_ENTRY(m_vars) + 0x2fc);
    return rv;
}

// CamFPS_Config_GetAccelDuration__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetAccelDuration() {
    SCR2CPP_Context ctx(m_scr);
    float rv = *(float*)(CAM_ENTRY(m_vars) + 0x300);
    return rv;
}

// CamFPS_Config_GetMaxSpeed__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetMaxSpeed() {
    SCR2CPP_Context ctx(m_scr);
    float rv = *(float*)(CAM_ENTRY(m_vars) + 0x304);
    return rv;
}

// CamFPS_Config_GetDecelAngle__16RS2_Cam_FPS_libsFv
float RS2_Cam_FPS_libs::CamFPS_Config_GetDecelAngle() {
    SCR2CPP_Context ctx(m_scr);
    float rv = *(float*)(CAM_ENTRY(m_vars) + 0x308);
    return rv;
}
