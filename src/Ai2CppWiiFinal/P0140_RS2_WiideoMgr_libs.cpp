#include "ai2cpp/interfaces.h"
object lbl_1_bss_50C;  // constructed by this unit's static initializer (fn_1_D565C)

// Helper classes of other scripts (only the methods used here are declared; defined elsewhere).
class RS2_Menu_libs { public: void Menu_Enable(long); void Menu_PushMagmaContext(long); void Menu_PopMagmaContext(long); };
class RS2_SfxManager_libs { public: void SfxManager_SlowMotion_SetType(long); };
class RS2_InputManager_libs { public: void InputManager_PushContext(long); void InputManager_PopContext(long); };
class RS2_Hud_libs { public: void Hud_RequestFadeOut(); };
class RS2_PlayerController_libs { public: void PC_Reset(); };
struct MDF;
struct BVO;
struct SCR_tt_Function_;

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void OBJ_ControlSet_C(OBJ* o, long a, long b);
void OBJ_ControlApplySet_C(OBJ* o, long a);
void MDF_ControlApplySet_C(MDF* m, long a);
void Global_Pause(SCR* scr, object o, long a, long b);
void Global_UnPause(SCR* scr, object o, long a, long b);
void WOR_PauseRender_C(long a);
void WOR_UnPauseRender_C(long a);
void Universe_AlloWiiIcons(SCR* scr, object o, long a);
MDF* WOR_MDFGetByID_C(long a, long b);
void BVO_Run_C(BVO* b, long a);
void BVO_SyncWithEve_C(BVO* b, long a, float f);
void BVO_Stop_C(BVO* b, long a);
void MGM_PopPage_C(long a, long b, long c);
void K3D_SplashTexture_Display_C(char* s, long a, float f);
void DoPlayVideo(SCR* scr, object o, long a, long b, long c);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);

// Holds a handle built from a raw pointer, passed by value to script functions.
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };

// Universe global at offset off (addis + lwz in the original).
#define UNI_PTR(off) (*(void**)((char*)SCR_go_GetUniverseInit() + (off)))
// initVars block of the manager
#define IVARS ((RS2_WiideoMgr_InitVars*)m_initVars)

struct RS2_WiideoMgr_InitVars {
    long f00; long f04; long f08; long f0C; long f10; long f14; long f18; long f1C; long f20;
    OBJ* f24; void* f28;
};

// Statics of the manager (three words, filled by WiideoMgr_Functions_StaticInit).
static void* lbl_1_bss_508;
static void* s_bss50C;
static void* s_bss510;

struct ViD_tt_Stock_ {
    long f00; long f04; long f08; long f0C; long f10;
    char pad14[0x14];
    long f28; long f2C;
};

class RS2_WiideoMgr_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_WiideoMgr_Functions_Init_14;   // 0x14
    void* m_WiideoMgr_Public_Init_18;   // 0x18
    // own part ends at 0x1C (virtual Root starts there in a standalone object)
    RS2_WiideoMgr_libs(SCR* scr);
    virtual ~RS2_WiideoMgr_libs();
    void WiideoMgr_DoRunWiideo();
    void WiideoMgr_StartWiideo();
    void WiideoMgr_StartSpecificWiideo(long a, long b, long c, long d, long e);
    void WiideoMgr_SetCantBeInterrupted(long v);
    void WiideoMgr_SetEndingTrigger(object o);
    void WiideoMgr_EndWiideo();
    void WiideoMgr_EndSpecificWiideo(long v);
    long WiideoMgr_IsPlayingVideo();
    long WiideoMgr_IsPlayingAndNotInInteractiveVideo();
    long WiideoMgr_GetRunningVideoIndex();
    long WiideoMgr_GetRunningVideoState();
    long WiideoMgr_ProcessWiideo(long a, long b, long c, long d, long e, long f, object o1, object o2);
    long TExec_PlayWiideo(ViD_tt_Stock_& stk);
    long TExec_PlayRodeoWiideo(ViD_tt_Stock_& stk);
    long TExec_PlayPresentationWiideo(ViD_tt_Stock_& stk);
    long TExec_PlaySafePlaceWiideo(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_PlayWiideo(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_PlayRodeoWiideo(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_PlayPresentationWiideo(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_PlaySafePlaceWiideo(void* self, ViD_tt_Stock_& stk);
    static void WiideoMgr_Functions_StaticInit();
    void* WiideoMgr_Functions_Init(SCR* scr);
    static void WiideoMgr_Public_StaticInit();
    void* WiideoMgr_Public_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

void RS2_WiideoMgr_libs::WiideoMgr_DoRunWiideo() {
    SCR2CPP_Context ctx(m_scr);
    if (IVARS->f24 != 0) {
        OBJ_ControlSet_C(IVARS->f24, 0, 0x8000);
        OBJ_ControlApplySet_C(IVARS->f24, 1);
    }
    if (IVARS->f14 != 0) {
        Global_Pause(m_scr, ObjFromHandle((long)m_obj), 1, 1);
    }
    WOR_PauseRender_C(1);
    ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)UNI_PTR(0x13e80)))->Menu_PushMagmaContext(4);
    Universe_AlloWiiIcons(m_scr, ObjFromHandle((long)m_obj), 0);
    BVO* bvo = (BVO*)WOR_MDFGetByID_C(0x2e, IVARS->f00);
    MDF_ControlApplySet_C((MDF*)bvo, 1);
    BVO_Run_C(bvo, IVARS->f08);
    if (IVARS->f00 == 7) {
        BVO_SyncWithEve_C(bvo, 1, 0.0f);
    }
    UNI_PTR(0x13eb4) = bvo;
    void* t = (void*)IVARS->f08;
    UNI_PTR(0x13eb8) = t;
    IVARS->f20 = 1;
    IVARS->f04 = 2;
    SCR_TrackChange_C(0, (SCR_tt_Function_*)s_bss510);
}

void RS2_WiideoMgr_libs::WiideoMgr_StartWiideo() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)UNI_PTR(0x13e80)))->Menu_Enable(0);
    OBJ_ControlSet_C((OBJ*)s_bss50C, 0, 0x8000);
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)UNI_PTR(0x13e90)))->SfxManager_SlowMotion_SetType(0);
    ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)UNI_PTR(0x13e78)))->InputManager_PushContext(6);
    OBJ_ControlApplySet_C((OBJ*)m_obj, 1);
    MDF_ControlApplySet_C((MDF*)m_scr, 1);
    if (IVARS->f18 != 0) {
        IVARS->f04 = 1;
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)UNI_PTR(0x13e84)))->Hud_RequestFadeOut();
        SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_508);
    } else {
        WiideoMgr_DoRunWiideo();
    }
}

void RS2_WiideoMgr_libs::WiideoMgr_StartSpecificWiideo(long a, long b, long c, long d, long e) {
    SCR2CPP_Context ctx(m_scr);
    IVARS->f00 = a;
    IVARS->f08 = b;
    IVARS->f0C = c;
    IVARS->f14 = (d == 0);
    IVARS->f1C = e;
    IVARS->f18 = e;
    IVARS->f24 = 0;
    IVARS->f28 = 0;
    WiideoMgr_StartWiideo();
}

void RS2_WiideoMgr_libs::WiideoMgr_SetCantBeInterrupted(long v) {
    SCR2CPP_Context ctx(m_scr);
    IVARS->f0C = v;
}

void RS2_WiideoMgr_libs::WiideoMgr_SetEndingTrigger(object o) {
    SCR2CPP_Context ctx(m_scr);
    IVARS->f28 = o.m_handle;
}

void RS2_WiideoMgr_libs::WiideoMgr_EndWiideo() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)UNI_PTR(0x13e80)))->Menu_Enable(1);
    OBJ_ControlSet_C((OBJ*)s_bss50C, 0x8000, 0);
    ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)UNI_PTR(0x13e78)))->InputManager_PopContext(6);
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)UNI_PTR(0x13e70)))->PC_Reset();
    if (IVARS->f10 != 0) {
        IVARS->f10 = 0;
        MGM_PopPage_C(1, 0x7f, 0);
    }
    BVO* bvo = (BVO*)WOR_MDFGetByID_C(0x2e, IVARS->f00);
    BVO_Stop_C(bvo, 0);
    UNI_PTR(0x13eb4) = 0;
    MDF_ControlApplySet_C((MDF*)bvo, 0);
    Universe_AlloWiiIcons(m_scr, ObjFromHandle((long)m_obj), 1);
    ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)UNI_PTR(0x13e80)))->Menu_PopMagmaContext(4);
    if (IVARS->f28 != 0) {
        OBJ_ControlApplySet_C((OBJ*)IVARS->f28, 1);
    }
    IVARS->f28 = 0;
    IVARS->f24 = 0;
    IVARS->f0C = 0;
    if (IVARS->f14 != 0) {
        Global_UnPause(m_scr, ObjFromHandle((long)m_obj), 1, 1);
    }
    if (IVARS->f1C == 0) {
        WOR_UnPauseRender_C(1);
    }
    if (UNI_PTR(0x13d20) != 0) {
        K3D_SplashTexture_Display_C("Tips", 0xd, -1.0f);
    }
    IVARS->f20 = 0;
    OBJ_ControlApplySet_C((OBJ*)m_obj, 0);
}

void RS2_WiideoMgr_libs::WiideoMgr_EndSpecificWiideo(long v) {
    SCR2CPP_Context ctx(m_scr);
    WiideoMgr_EndWiideo();
}

long RS2_WiideoMgr_libs::WiideoMgr_IsPlayingVideo() {
    SCR2CPP_Context ctx(m_scr);
    return IVARS->f20;
}

long RS2_WiideoMgr_libs::WiideoMgr_IsPlayingAndNotInInteractiveVideo() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if (WiideoMgr_IsPlayingVideo()) {
        if (IVARS->f00 != 7) {
            r = 1;
        }
    }
    return r;
}

long RS2_WiideoMgr_libs::WiideoMgr_GetRunningVideoIndex() {
    SCR2CPP_Context ctx(m_scr);
    return IVARS->f08;
}

long RS2_WiideoMgr_libs::WiideoMgr_GetRunningVideoState() {
    SCR2CPP_Context ctx(m_scr);
    return IVARS->f04;
}

// NONMATCHING: 99.4% register choice for the 0 store vs the o1 handle load
long RS2_WiideoMgr_libs::WiideoMgr_ProcessWiideo(long a, long b, long c, long d, long e, long f, const object o1, const object o2) {
    SCR2CPP_Context ctx(m_scr);
    void* h1 = o1.m_handle;
    IVARS->f18 = d;
    IVARS->f1C = e;
    IVARS->f00 = b;
    IVARS->f08 = a;
    IVARS->f14 = f;
    IVARS->f0C = 0;
    IVARS->f24 = (OBJ*)h1;
    IVARS->f28 = o2.m_handle;
    if (c == 0) {
        WiideoMgr_StartWiideo();
    } else if (c == 1) {
        WiideoMgr_EndWiideo();
    } else {
        DoPlayVideo(m_scr, ObjFromHandle((long)m_obj), b, a, c);
    }
    return 1;
}

long RS2_WiideoMgr_libs::TExec_PlayWiideo(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long f = (stk.f10 == 0);
    long d = 0;
    if (stk.f08 != 0) {
        if (stk.f0C == 0) {
            d = 1;
        }
    }
    return WiideoMgr_ProcessWiideo(stk.f00, 2, stk.f04, d, stk.f08, f, *(object*)&stk.f28, *(object*)&stk.f2C);
}

long RS2_WiideoMgr_libs::TExec_PlayRodeoWiideo(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long f = (stk.f10 == 0);
    long d = 0;
    if (stk.f08 != 0) {
        if (stk.f0C == 0) {
            d = 1;
        }
    }
    long r = WiideoMgr_ProcessWiideo(stk.f00, 7, stk.f04, d, stk.f08, f, *(object*)&stk.f28, *(object*)&stk.f2C);
    IVARS->f0C = 1;
    return r;
}

long RS2_WiideoMgr_libs::TExec_PlayPresentationWiideo(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long f = (stk.f10 == 0);
    long d = 0;
    if (stk.f08 != 0) {
        if (stk.f0C == 0) {
            d = 1;
        }
    }
    return WiideoMgr_ProcessWiideo(stk.f00, 5, stk.f04, d, stk.f08, f, *(object*)&stk.f28, *(object*)&stk.f2C);
}

long RS2_WiideoMgr_libs::TExec_PlaySafePlaceWiideo(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long f = (stk.f10 == 0);
    long d = 0;
    if (stk.f08 != 0) {
        if (stk.f0C == 0) {
            d = 1;
        }
    }
    return WiideoMgr_ProcessWiideo(stk.f00, 6, stk.f04, d, stk.f08, f, *(object*)&stk.f28, *(object*)&stk.f2C);
}

long RS2_WiideoMgr_libs::TRIGGER_TExec_PlayWiideo(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_WiideoMgr_libs*)self)->TExec_PlayWiideo(stk);
}

long RS2_WiideoMgr_libs::TRIGGER_TExec_PlayRodeoWiideo(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_WiideoMgr_libs*)self)->TExec_PlayRodeoWiideo(stk);
}

long RS2_WiideoMgr_libs::TRIGGER_TExec_PlayPresentationWiideo(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_WiideoMgr_libs*)self)->TExec_PlayPresentationWiideo(stk);
}

long RS2_WiideoMgr_libs::TRIGGER_TExec_PlaySafePlaceWiideo(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_WiideoMgr_libs*)self)->TExec_PlaySafePlaceWiideo(stk);
}

RS2_WiideoMgr_libs::RS2_WiideoMgr_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_WiideoMgr_Functions_Init_14 = WiideoMgr_Functions_Init(scr);
    m_WiideoMgr_Public_Init_18 = WiideoMgr_Public_Init(scr);
}

RS2_WiideoMgr_libs::~RS2_WiideoMgr_libs() {}

void RS2_WiideoMgr_libs::StaticInit() {
    WiideoMgr_Functions_StaticInit();
    WiideoMgr_Public_StaticInit();
}

void RS2_WiideoMgr_libs::Init(SCR* scr) {
    m_WiideoMgr_Functions_Init_14 = WiideoMgr_Functions_Init(scr);
    m_WiideoMgr_Public_Init_18 = WiideoMgr_Public_Init(scr);
}

// NONMATCHING: 99.6% last two stores pick a different base register/relocation; pragma keeps base computed first
#pragma push
#pragma opt_propagation off
// NONMATCHING: 99.6%
void RS2_WiideoMgr_libs::WiideoMgr_Functions_StaticInit() {
    void** p = &lbl_1_bss_508;
    p[2] = LOA_pt_KeySearchRealAddress(0x4d315092, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x0b301ef0, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x07303656, 0);
}
#pragma pop

void* RS2_WiideoMgr_libs::WiideoMgr_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_WiideoMgr_libs::WiideoMgr_Public_StaticInit() {
}

void* RS2_WiideoMgr_libs::WiideoMgr_Public_Init(SCR* scr) {
    return 0;
}
