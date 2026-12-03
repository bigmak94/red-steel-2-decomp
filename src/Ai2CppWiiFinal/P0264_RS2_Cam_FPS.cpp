#include "ai2cpp/interfaces.h"

// Engine / script helpers used by this file (prototypes only).
struct MTH_tt_Matrix44;
struct SCR_tt_Function_;
void* SCR_go_GetUniverseInit();
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long);
void K3D_BinkStopCurrentVideo_C();
void K3D_SplashTexture_Hide_C();
void Universe_StopVideo(SCR*, object);
long Global_TipHide(SCR*, object);
void SCR_TrackCurChangeNow_C(SCR_tt_Function_*);
struct ObjFromPtr : object { ObjFromPtr(OBJ* p) { m_handle = (void*)p; } };
void* SCR_go_GetNativeObject(SCR*);
long SCR_ObjMe_C();
float MTH_VecAngle_C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecRotate_C(MTH_tt_Vector3*, float, MTH_tt_Vector3*, MTH_tt_Vector3*);
void fAvgAngleInit(SCR*, object, vector&, float);
void fAvgInit(SCR*, object, vector&, float);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
float SlowMotion_GetRealDT(SCR*, object);
void CAM_ViewMatrixSet_C(long, OBJ*);
void CAM_ViewFocalSet_C(long, float);
class RS2_InputManager_libs { public: long InputManager_GetContext(); };
class RS2_PlayerController_libs { public: long PC_IsPointerValid(); void PC_DisplayDebugMenu(); void PC_DisplayGunDebug(); void* PC_GetInput(); long PC_GetAction(); };
class RS2_LoadingManager_libs { public: long RS2_LoadingManager_IsLoadingAboutToFinish(); };
class RS2_Pawn_Player_libs { public: void PawnPlr_AttachSword(long); void PawnPlr_DisplaySword(long); void PawnPlr_AttachMagnum(long); };
class RS2_Spawner_Player_libs { public: void Inventory_Setup(); };
inline vector SightOfObj(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
#define UNIV_INIT() ((char*)SCR_go_GetUniverseInit() + 0x10000)

// Statics of this script: lbl_1_bss_968 is one aggregate, 970 / 974 separate labels.
static void* lbl_1_bss_968[5];
static void* lbl_1_bss_970;
static void* lbl_1_bss_974;

// Base class (declared only; its functions live in P0264_RS2_Cam_FPS_libs.cpp).
class RS2_Cam_FPS_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    long m_sub14;        // 0x14
    long m_sub18;
    long m_sub1C;
    long m_sub20;
    long m_sub24;
    long m_sub28;
    // Root (virtual base) starts at 0x2C in the libs part
    RS2_Cam_FPS_libs(SCR* scr);
    virtual ~RS2_Cam_FPS_libs();
    static void StaticInit();
    void Init(SCR* scr);
    void CamFPS_NotifyPointerBack();
    void CamFPS_BlockingBlock(long, float);
    long CamFPS_IsPCLocked();
    void CamFPS_ApplyTransformations(long);
    void CamFPS_BlockingUpdate(float, long);
    void CamFPS_HandleNormalRotation();
    void CamFPS_HandleLockedRotation();
    void CamFPS_UpdateProceduralSlash();
    void CamFPS_UpdateBOB();
    void CamFPS_UpdateShakes();
    void CamFPS_SetOrientationLimited(long);
    void CamFPS_UpdateSynchro();
    void CamFPS_UpdateControlled();
};

class RS2_Cam_FPS : public RS2_Cam_FPS_libs {
public:
    void* m_vars;        // 0x2C
    void* m_initVars;    // 0x30
    void* m_staticVars;  // 0x34
    // own part ends at 0x38 (Root starts there)
    RS2_Cam_FPS(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Cam_FPS();
    static RS2_Cam_FPS* Create(SCR*);
    static long TRACK_tck_Init(void*, unsigned long);
    static long TRACK_tck_NormalCam(void*, unsigned long);
    static long TRACK_tck_WaitForSetup(void*, unsigned long);
    static long TRACK_tck_LockedCam(void*, unsigned long);
    static long TRACK_tck_DisplayDebug(void*, unsigned long);
    static long TRACK_tck_ControlledCam(void*, unsigned long);
    static long TRACK_tck_CinematicCam(void*, unsigned long);
    long _tck_Init();
    long _tck_NormalCam();
    long _tck_WaitForSetup();
    long _tck_LockedCam();
    long _tck_DisplayDebug();
    long _tck_ControlledCam();
    long _tck_CinematicCam();
};

// __ct__11RS2_Cam_FPSFP3SCR
RS2_Cam_FPS::RS2_Cam_FPS(SCR* scr) : RS2_Cam_FPS_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__11RS2_Cam_FPSFv
RS2_Cam_FPS::~RS2_Cam_FPS() {}

// StaticInit__11RS2_Cam_FPSFv
#pragma push
#pragma opt_propagation off
void RS2_Cam_FPS::StaticInit() {
    void** p = lbl_1_bss_968;
    RS2_Cam_FPS_libs::StaticInit();
    p[4] = LOA_pt_KeySearchRealAddress(0xa00022cf, 0);
    p[3] = LOA_pt_KeySearchRealAddress(0x10000068, 0);
    p[2] = LOA_pt_KeySearchRealAddress(0x1000006a, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x100005c1, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x1a301a9d, 0);
}
#pragma pop

// Init__11RS2_Cam_FPSFP3SCR
void RS2_Cam_FPS::Init(SCR* scr) {}

// Cast_*_LIB overrides (bare blr in the original)
Damage_LIB* RS2_Cam_FPS::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_Cam_FPS::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_Cam_FPS::Cast_Message_LIB() {}
Ingredient_LIB* RS2_Cam_FPS::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Cam_FPS::Cast_Quest_LIB() {}

// Create__11RS2_Cam_FPSFP3SCR
RS2_Cam_FPS* RS2_Cam_FPS::Create(SCR* scr) {
    return new RS2_Cam_FPS(scr);
}

// _tck_Init__11RS2_Cam_FPSFv
long RS2_Cam_FPS::_tck_Init() {
    if (SCR_i_GetMetaLabel() != 1) {
        if (*(long*)(UNIV_INIT() + 0x3c7c) == 0) {
            K3D_BinkStopCurrentVideo_C();
        } else {
            Universe_StopVideo(m_scr, ObjFromPtr(m_obj));
        }
        SCR_SetMetaLabel(1);
    }
    if (Global_TipHide(m_scr, ObjFromPtr(m_obj)) == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    K3D_SplashTexture_Hide_C();
    *(long*)(UNIV_INIT() + 0x3cf0) = -1;
    *(long*)(UNIV_INIT() + 0x3cf4) = -1;
    *(long*)(UNIV_INIT() + 0x3ebc) = 1;
    SCR_TrackCurChangeNow_C((SCR_tt_Function_*)lbl_1_bss_970);
    return 5;
}

// NONMATCHING: 97.8% stack slot order of local vectors; object copy register differs (r3 vs r4 base) in the original
// _tck_NormalCam__11RS2_Cam_FPSFv
long RS2_Cam_FPS::_tck_NormalCam() {
    void** S = lbl_1_bss_968;
    if (*(long*)((char*)m_vars + 0xad8) != 0) {
        CamFPS_NotifyPointerBack();
        SCR_TrackCurChangeNow_C((SCR_tt_Function_*)S[0]);
        return 5;
    }
    if (*(long*)((char*)m_vars + 0xacc) != 0 || *(long*)((char*)m_vars + 0xac8) != 0
        || ((RS2_InputManager_libs*)SCR_go_GetNativeObject(*(SCR**)(UNIV_INIT() + 0x3e78)))->InputManager_GetContext() == 5) {
        CamFPS_BlockingBlock(1, 0.0f);
        SCR_TrackCurChangeNow_C((SCR_tt_Function_*)S[4]);
        return 5;
    }
    if (CamFPS_IsPCLocked()) {
        CamFPS_BlockingBlock(1, 0.0f);
        vector d = *(vector*)((char*)m_vars + 0x624);
        d.z = 0.0f;
        vector zUp(0.0f, 0.0f, 1.0f);
        vector yUp(0.0f, 1.0f, 0.0f);
        float ang = MTH_VecAngle_C(&yUp, &d, &zUp);
        vector z2(0.0f, 0.0f, 1.0f);
        vector x1(1.0f, 0.0f, 0.0f);
        vector rot;
        MTH_VecRotate_C(&x1, -ang, &z2, &rot);
        fAvgAngleInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x6bc), ang);
        float ang2 = MTH_VecAngle_C(&d, (MTH_tt_Vector3*)((char*)m_vars + 0x624), &rot);
        fAvgAngleInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x6c8), ang2);
        *(long*)((char*)m_vars + 0x63c) = 0;
        *(float*)((char*)m_vars + 0x638) = -1.0f;
        SCR_TrackCurChangeNow_C((SCR_tt_Function_*)S[1]);
        return 5;
    }
    CamFPS_ApplyTransformations(0);
    object ob = *(object*)&m_obj;
    long valid = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_IsPointerValid();
    float dt = SlowMotion_GetRealDT(m_scr, ob);
    CamFPS_BlockingUpdate(dt, valid);
    CamFPS_HandleNormalRotation();
    CamFPS_UpdateProceduralSlash();
    CamFPS_UpdateBOB();
    CamFPS_UpdateShakes();
    CamFPS_ApplyTransformations(1);
    CAM_ViewMatrixSet_C(*(long*)((char*)m_vars + 0x5b0), (OBJ*)SCR_ObjMe_C());
    CAM_ViewFocalSet_C(*(long*)((char*)m_vars + 0x5b0), *(float*)((char*)m_vars + 0x630));
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_DisplayDebugMenu();
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_DisplayGunDebug();
    return 2;
}

// _tck_WaitForSetup__11RS2_Cam_FPSFv
long RS2_Cam_FPS::_tck_WaitForSetup() {
    if (((RS2_LoadingManager_libs*)SCR_go_GetNativeObject(*(SCR**)(UNIV_INIT() + 0x3e88)))->RS2_LoadingManager_IsLoadingAboutToFinish()) {
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)(UNIV_INIT() + 0x3e6c)))->PawnPlr_AttachSword(0);
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)(UNIV_INIT() + 0x3e6c)))->PawnPlr_DisplaySword(0);
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)(UNIV_INIT() + 0x3e6c)))->PawnPlr_AttachMagnum(1);
        if (*(long*)(UNIV_INIT() + 0x3e68) != 0) {
            ((RS2_Spawner_Player_libs*)SCR_go_GetNativeObject(*(SCR**)(UNIV_INIT() + 0x3e68)))->Inventory_Setup();
        }
        SCR_TrackCurChangeNow_C((SCR_tt_Function_*)lbl_1_bss_974);
        return 5;
    }
    return 2;
}

// NONMATCHING: 97.6% object copy register differs (r3 vs r4 base) from the original
// _tck_LockedCam__11RS2_Cam_FPSFv
long RS2_Cam_FPS::_tck_LockedCam() {
    void** S = lbl_1_bss_968;
    if (*(long*)((char*)m_vars + 0xad8) != 0) {
        CamFPS_NotifyPointerBack();
        SCR_TrackCurChangeNow_C((SCR_tt_Function_*)S[0]);
        return 5;
    }
    if (*(long*)((char*)m_vars + 0xacc) != 0 || *(long*)((char*)m_vars + 0xac8) != 0
        || ((RS2_InputManager_libs*)SCR_go_GetNativeObject(*(SCR**)(UNIV_INIT() + 0x3e78)))->InputManager_GetContext() == 5) {
        CamFPS_BlockingBlock(1, 0.0f);
        SCR_TrackCurChangeNow_C((SCR_tt_Function_*)S[4]);
        return 5;
    }
    if (!CamFPS_IsPCLocked()) {
        CamFPS_NotifyPointerBack();
        fAvgInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x698), *(float*)((char*)m_vars + 0x634));
        fAvgInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x680), 2.0f * *(float*)((char*)m_vars + 0x614));
        fAvgInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x6a4), 0.0f);
        fAvgInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x6b0), 0.0f);
        SCR_TrackCurChangeNow_C((SCR_tt_Function_*)S[2]);
        return 5;
    }
    CamFPS_ApplyTransformations(0);
    object ob = *(object*)&m_obj;
    long valid = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_IsPointerValid();
    float dt = SlowMotion_GetRealDT(m_scr, ob);
    CamFPS_BlockingUpdate(dt, valid);
    CamFPS_HandleLockedRotation();
    CamFPS_UpdateProceduralSlash();
    CamFPS_UpdateBOB();
    CamFPS_UpdateShakes();
    CamFPS_ApplyTransformations(1);
    CAM_ViewMatrixSet_C(*(long*)((char*)m_vars + 0x5b0), (OBJ*)SCR_ObjMe_C());
    CAM_ViewFocalSet_C(*(long*)((char*)m_vars + 0x5b0), *(float*)((char*)m_vars + 0x630));
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_DisplayDebugMenu();
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_DisplayGunDebug();
    return 2;
}

// NONMATCHING: 96.2% object copy register/order differs (store to 0x8(r1) is early in the original)
// _tck_CinematicCam__11RS2_Cam_FPSFv
long RS2_Cam_FPS::_tck_CinematicCam() {
    if (*(long*)((char*)m_vars + 0xad8) == 0) {
        SCR_TrackCurChangeNow_C((SCR_tt_Function_*)lbl_1_bss_970);
        return 5;
    }
    *(long*)m_vars = 4;
    CamFPS_ApplyTransformations(0);
    object ob = *(object*)&m_obj;
    long valid = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_IsPointerValid();
    float dt = SlowMotion_GetRealDT(m_scr, ob);
    CamFPS_BlockingUpdate(dt, valid);
    SCR* in = (SCR*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_GetInput();
    if (in != 0) {
        if (((RS2_InputManager_libs*)SCR_go_GetNativeObject(in))->InputManager_GetContext() != 6) {
            CamFPS_SetOrientationLimited(0);
        }
    }
    CamFPS_UpdateShakes();
    CamFPS_ApplyTransformations(1);
    CAM_ViewMatrixSet_C(*(long*)((char*)m_vars + 0x5b0), (OBJ*)SCR_ObjMe_C());
    CAM_ViewFocalSet_C(*(long*)((char*)m_vars + 0x5b0), *(float*)((char*)m_vars + 0x630));
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_DisplayDebugMenu();
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_DisplayGunDebug();
    return 2;
}

// NONMATCHING: 97.4% object temp for SlowMotion built before the PC call; vector slot order
// _tck_ControlledCam__11RS2_Cam_FPSFv
long RS2_Cam_FPS::_tck_ControlledCam() {
    void** S = lbl_1_bss_968;
    if (*(long*)((char*)m_vars + 0xad8) != 0) {
        CamFPS_NotifyPointerBack();
        SCR_TrackCurChangeNow_C((SCR_tt_Function_*)S[0]);
        return 5;
    }
    if (*(long*)((char*)m_vars + 0xac8) == 0 && *(long*)((char*)m_vars + 0xacc) == 0
        && ((RS2_InputManager_libs*)SCR_go_GetNativeObject(*(SCR**)(UNIV_INIT() + 0x3e78)))->InputManager_GetContext() != 5) {
        if (CamFPS_IsPCLocked()) {
            CamFPS_BlockingBlock(1, 0.0f);
            *(vector*)((char*)m_vars + 0x624) = SightOfObj(m_obj);
            vector d = *(vector*)((char*)m_vars + 0x624);
            d.z = 0.0f;
            vector zUp(0.0f, 0.0f, 1.0f);
            vector yUp(0.0f, 1.0f, 0.0f);
            float ang = MTH_VecAngle_C(&yUp, &d, &zUp);
            vector z2(0.0f, 0.0f, 1.0f);
            vector x1(1.0f, 0.0f, 0.0f);
            vector rot;
            MTH_VecRotate_C(&x1, -ang, &z2, &rot);
            fAvgAngleInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x6bc), ang);
            float ang2 = MTH_VecAngle_C(&d, (MTH_tt_Vector3*)((char*)m_vars + 0x624), &rot);
            fAvgAngleInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x6c8), ang2);
            *(long*)((char*)m_vars + 0x63c) = 0;
            SCR_TrackCurChangeNow_C((SCR_tt_Function_*)S[1]);
            return 5;
        }
        if (!CamFPS_IsPCLocked()) {
            CamFPS_NotifyPointerBack();
            *(vector*)((char*)m_vars + 0x624) = SightOfObj(m_obj);
            *(float*)((char*)m_vars + 0x62c) = 0.0f;
            fAvgInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x698), *(float*)((char*)m_vars + 0x634));
            fAvgInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x680), 2.0f * *(float*)((char*)m_vars + 0x614));
            fAvgInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x6a4), 0.0f);
            fAvgInit(m_scr, ObjFromPtr(m_obj), *(vector*)((char*)m_vars + 0x6b0), 0.0f);
            SCR_TrackCurChangeNow_C((SCR_tt_Function_*)S[2]);
            return 5;
        }
    }
    CamFPS_ApplyTransformations(0);
    if (*(long*)((char*)m_vars + 0xac8) != 0) {
        CamFPS_UpdateSynchro();
    }
    if (*(long*)((char*)m_vars + 0xacc) != 0) {
        CamFPS_UpdateControlled();
    }
    long valid = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_IsPointerValid();
    float dt = SlowMotion_GetRealDT(m_scr, ObjFromPtr(m_obj));
    CamFPS_BlockingUpdate(dt, valid);
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_GetAction() != 0x2c) {
        CamFPS_UpdateShakes();
    }
    CamFPS_ApplyTransformations(1);
    CAM_ViewMatrixSet_C(*(long*)((char*)m_vars + 0x5b0), (OBJ*)SCR_ObjMe_C());
    CAM_ViewFocalSet_C(*(long*)((char*)m_vars + 0x5b0), *(float*)((char*)m_vars + 0x630));
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x620)))->PC_DisplayDebugMenu();
    return 2;
}

// TRACK_tck_DisplayDebug__11RS2_Cam_FPSFPvUl
long RS2_Cam_FPS::TRACK_tck_DisplayDebug(void* self, unsigned long) {
    return 2;
}

// _tck_DisplayDebug__11RS2_Cam_FPSFv
long RS2_Cam_FPS::_tck_DisplayDebug() {
    return 2;
}

// TRACK_tck_* wrappers: tail calls to the _tck_ member with self as this
long RS2_Cam_FPS::TRACK_tck_NormalCam(void* self, unsigned long) {
    return ((RS2_Cam_FPS*)self)->_tck_NormalCam();
}
long RS2_Cam_FPS::TRACK_tck_WaitForSetup(void* self, unsigned long) {
    return ((RS2_Cam_FPS*)self)->_tck_WaitForSetup();
}
long RS2_Cam_FPS::TRACK_tck_LockedCam(void* self, unsigned long) {
    return ((RS2_Cam_FPS*)self)->_tck_LockedCam();
}
long RS2_Cam_FPS::TRACK_tck_ControlledCam(void* self, unsigned long) {
    return ((RS2_Cam_FPS*)self)->_tck_ControlledCam();
}
long RS2_Cam_FPS::TRACK_tck_CinematicCam(void* self, unsigned long) {
    return ((RS2_Cam_FPS*)self)->_tck_CinematicCam();
}
long RS2_Cam_FPS::TRACK_tck_Init(void* self, unsigned long) {
    return ((RS2_Cam_FPS*)self)->_tck_Init();
}
