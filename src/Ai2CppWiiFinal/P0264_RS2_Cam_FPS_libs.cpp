#include "ai2cpp/interfaces.h"

// Engine / script helpers used by this file (prototypes only).
struct SKL;
struct MTH_tt_Matrix44 { float m[16]; };
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
long SCR_CBGlobalAdd_C(SCR*, long, long, SCR_tt_Signal_*);
long SCR_ObjMe_C();
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
void* OBJ_MDFGet_C(OBJ*, long, long);
OBJ* SKL_ObjGetByChannel_C(SKL*, long);
void OBJ_RotationGetM44_C(OBJ*, MTH_tt_Matrix44*);
void OBJ_RotationSetM44_C(OBJ*, MTH_tt_Matrix44*);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightSet_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void CAM_ViewMatrixSet_C(long, OBJ*);

// Statics of this script (lbl_1_bss_960 / 964 are separate labels).
object lbl_1_bss_960;  // constructed by this unit's static initializer (fn_1_1934F4)
#define lbl_1_bss_960 (*(void**)&lbl_1_bss_960)
object lbl_1_bss_964;  // constructed by this unit's static initializer (fn_1_1934F4)
#define lbl_1_bss_964 (*(void**)&lbl_1_bss_964)

class RS2_Cam_FPS_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    long m_sub14;        // 0x14 results of the *_Init functions
    long m_sub18;
    long m_sub1C;
    long m_sub20;
    long m_sub24;
    long m_sub28;
    // Root (virtual base) starts at 0x2C
    RS2_Cam_FPS_libs(SCR* scr);
    virtual ~RS2_Cam_FPS_libs();
    static void StaticInit();
    void Init(SCR* scr);
    static void CamFPS_Public_StaticInit();
    static void CamFPS_Functions_StaticInit();
    static void CamFPS_Rotation_StaticInit();
    static void CamFPS_RotationLocked_StaticInit();
    static void CamFPS_BlockingFunctions_StaticInit();
    static void CamFPS_Commands_StaticInit();
    long CamFPS_Public_Init(SCR*);
    long CamFPS_Functions_Init(SCR*);
    long CamFPS_Rotation_Init(SCR*);
    long CamFPS_RotationLocked_Init(SCR*);
    long CamFPS_BlockingFunctions_Init(SCR*);
    long CamFPS_Commands_Init(SCR*);
    void CamFPS_BlockingReset();
    float CamFPS_Config_GetFocalValue();
    void CampFPS_RequestShake(float, float, float);
    long TExec_CamFPS_Shake(ViD_tt_Stock_&);
    long CamFPS_FirstInit(ViD_tt_Stock_&);
    long CamFPS_LastInit(ViD_tt_Stock_&);
    long TExec_CamFPS_TrainShake(ViD_tt_Stock_&);
    long TExec_CamFPS_ResetShake(ViD_tt_Stock_&);
    static long TRIGGER_CamFPS_CB_AfterApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CamFPS_Shake(void*, ViD_tt_Stock_&);
    static long TRIGGER_CamFPS_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_CamFPS_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CamFPS_TrainShake(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CamFPS_ResetShake(void*, ViD_tt_Stock_&);
};

// NONMATCHING: 99.5% vector temporaries in the else branch are constructed in the other order (slots match)
// CamFPS_LastInit__16RS2_Cam_FPS_libsFR13ViD_tt_Stock_
long RS2_Cam_FPS_libs::CamFPS_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (lbl_1_bss_960 != 0) {
        void* mdf = OBJ_MDFGet_C((OBJ*)lbl_1_bss_960, 6, 0);
        if (mdf != 0) {
            OBJ* skl = SKL_ObjGetByChannel_C((SKL*)mdf, 2);
            if (skl != 0) {
                MTH_tt_Matrix44 mtx;
                OBJ_RotationGetM44_C(skl, &mtx);
                OBJ_RotationSetM44_C(m_obj, &mtx);
                vector sight;
                OBJ_SightGet_C(m_obj, (MTH_tt_Vector3*)&sight);
                *(vector*)((char*)m_vars + 0x624) = sight;
            }
        }
    } else {
        vector fwd(0.0f, 0.0f, 1.0f);
        vector up(0.0f, 1.0f, 0.0f);
        OBJ_SightSet_C(m_obj, (MTH_tt_Vector3*)&up, (MTH_tt_Vector3*)&fwd);
    }
    CAM_ViewMatrixSet_C(*(long*)((char*)m_vars + 0x5b0), (OBJ*)SCR_ObjMe_C());
    CamFPS_BlockingReset();
    *(float*)((char*)m_vars + 0x6d4) = CamFPS_Config_GetFocalValue();
    *(float*)((char*)m_vars + 0x6d8) = 1.7f;
    if (*(long*)((char*)m_vars + 0xadc) == 0) {
        SCR_tt_Signal_ sig;
        ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(
            &sig, m_scr, "CamFPS_CB_AfterApply", &RS2_Cam_FPS_libs::TRIGGER_CamFPS_CB_AfterApply);
        *(long*)((char*)m_vars + 0xadc) = SCR_CBGlobalAdd_C(m_scr, 1, 4, &sig);
    }
    return 0;
}

// TExec_CamFPS_TrainShake__16RS2_Cam_FPS_libsFR13ViD_tt_Stock_
long RS2_Cam_FPS_libs::TExec_CamFPS_TrainShake(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    CampFPS_RequestShake(*(float*)((char*)&stk + 0x14), *(float*)((char*)&stk + 0x18), *(float*)((char*)&stk + 0x1c));
    return 0;
}

// TExec_CamFPS_ResetShake__16RS2_Cam_FPS_libsFR13ViD_tt_Stock_
long RS2_Cam_FPS_libs::TExec_CamFPS_ResetShake(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        *(float*)((char*)m_vars + 0x7dc + i * 4) = 0.0f;
    }
    return 0;
}

long RS2_Cam_FPS_libs::TRIGGER_TExec_CamFPS_Shake(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Cam_FPS_libs*)self)->TExec_CamFPS_Shake(stk);
}
long RS2_Cam_FPS_libs::TRIGGER_CamFPS_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Cam_FPS_libs*)self)->CamFPS_FirstInit(stk);
}
long RS2_Cam_FPS_libs::TRIGGER_CamFPS_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Cam_FPS_libs*)self)->CamFPS_LastInit(stk);
}
long RS2_Cam_FPS_libs::TRIGGER_TExec_CamFPS_TrainShake(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Cam_FPS_libs*)self)->TExec_CamFPS_TrainShake(stk);
}
long RS2_Cam_FPS_libs::TRIGGER_TExec_CamFPS_ResetShake(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Cam_FPS_libs*)self)->TExec_CamFPS_ResetShake(stk);
}


// __ct__16RS2_Cam_FPS_libsFP3SCR
RS2_Cam_FPS_libs::RS2_Cam_FPS_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// __dt__16RS2_Cam_FPS_libsFv
RS2_Cam_FPS_libs::~RS2_Cam_FPS_libs() {}

// StaticInit__16RS2_Cam_FPS_libsFv
void RS2_Cam_FPS_libs::StaticInit() {
    CamFPS_Public_StaticInit();
    CamFPS_Functions_StaticInit();
    CamFPS_Rotation_StaticInit();
    CamFPS_RotationLocked_StaticInit();
    CamFPS_BlockingFunctions_StaticInit();
    CamFPS_Commands_StaticInit();
}

// Init__16RS2_Cam_FPS_libsFP3SCR
void RS2_Cam_FPS_libs::Init(SCR* scr) {
    m_sub14 = CamFPS_Public_Init(scr);
    m_sub18 = CamFPS_Functions_Init(scr);
    m_sub1C = CamFPS_Rotation_Init(scr);
    m_sub20 = CamFPS_RotationLocked_Init(scr);
    m_sub24 = CamFPS_BlockingFunctions_Init(scr);
    m_sub28 = CamFPS_Commands_Init(scr);
}

// CamFPS_Commands_Init__16RS2_Cam_FPS_libsFP3SCR
long RS2_Cam_FPS_libs::CamFPS_Commands_Init(SCR* scr) {
    return 0;
}

// CamFPS_Commands_StaticInit__16RS2_Cam_FPS_libsFv
void RS2_Cam_FPS_libs::CamFPS_Commands_StaticInit() {
    lbl_1_bss_964 = LOA_pt_KeySearchRealAddress(0x1000014e, 0);
    lbl_1_bss_960 = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
}
