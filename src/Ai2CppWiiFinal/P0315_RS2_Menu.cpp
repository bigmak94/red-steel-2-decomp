#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long);
char* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR*);
long Global_GameIsStarted(SCR*, object);
void MGM_PopAll_C(long);
void MGM_PushPageFromName_C(char*, long, long);
struct OBJ;
long OBJ_IsApply_C(OBJ*);
void OBJ_ControlApplySet_C(OBJ*, long);
void K3D_BinkPauseCurrentVideo_C();
float SlowMotion_GetRealDT(SCR*, object);
void Global_Pause(SCR*, object, long, long);
void SCR_TrackChange_C(long, SCR_tt_Function_*);
void SCR_InitMetaWait(float);
long SCR_b_CheckMetaWait();
struct MDF;
struct OBJ;
long SCR_TrackTestTransition_C(long);
void K3D_BinkResumeCurrentVideo_C();
void* OBJ_MDFGet_C(OBJ*, long, long);
void MDF_ControlApplySet_C(MDF*, long);
void MGM_SetTo30fps_C(long);
void Global_UnPause(SCR*, object, long, long);
float TIME_GetDT_C();
long ViD_IsRetailVersion_C();
long ViD_PlatformCurrentGet_C();

class RS2_AutoTracking_libs {
public:
    void RS2_AutoTracking_MenuPause(long);
};
class RS2_Hud_libs {
public:
    void Hud_Pause(long);
    void Hud_InitWeapons();
    void Hud_AmmoFadeIn();
};
class RS2_MinimapManager_libs {
public:
    void MinimapManager_Show();
    void MinimapManager_Hide();
};
class RS2_InputManager_libs {
public:
    long InputManager_MenuPauseDetected();
    long InputManager_MenuObjectiveDetected();
    long InputManager_MenuExitObjectiveDetected();
    long InputManager_MenuExitDetected();
    void InputManager_PushContext(long);
    void InputManager_UseMenuSettings(long);
    void InputManager_PopContext(long);
    void InputManager_CustomSettings_AddToSensibilityFactor(long);
    long InputManager_CustomSettings_GetSensibilityFactor();
    void InputManager_CustomSettings_AddToSmoothingFactor(long);
    long InputManager_CustomSettings_GetSmoothingFactor();
    void InputManager_CustomSettings_UseWMPMove(long);
    void InputManager_CustomSettings_InitInputWiimote();
    void InputManager_UseCustomSettings(long);
    long InputManager_CustomSensibilityMenuTestDetected();
    long InputManager_CustomSensibilityMenuPadUpDetected();
    long InputManager_CustomSensibilityMenuPadUpAutoRepeatDetected();
    long InputManager_CustomSensibilityMenuPadDownDetected();
    long InputManager_CustomSensibilityMenuPadDownAutoRepeatDetected();
    long InputManager_CustomSensibilityMenuPadLeftDetected();
    long InputManager_CustomSensibilityMenuPadLeftAutoRepeatDetected();
    long InputManager_CustomSensibilityMenuPadRightDetected();
    long InputManager_CustomSensibilityMenuPadRightAutoRepeatDetected();
    long InputManager_CustomSensibilityMenuSelectDetected();
    long InputManager_CustomSensibilityMenuDefaultDetected();
    long InputManager_CustomSensibilityMenuQuitDetected();
    long InputManager_CustomSensibilityMenuSwapZoneDetected();
};
class RS2_PlayerController_libs {
public:
    void PC_SetMenuCursor(long);
    long PC_IsHiddenCrosshair();
    void PC_HideCrosshair(long);
};
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_IsQTEFading();
};
class RS2_SfxManager_libs {
public:
    void SfxManager_AFX_ModeSet(long);
    void SfxManager_AFX_FadeRequest(long, float);
};
class RS2_QuestManager_libs {
public:
    long QuestManager_IsMissionBoardUse();
    void QuestManager_UseMissionBoard(long);
    long QuestManager_IsNewTier();
    void QuestManager_ValidNewUnlockTier();
};
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};

struct TXT_tt_TextEval_ { long a; long b; };
long MGM_GetIntProperty_C(long, long, long);
void MGM_SetIntProperty_C(long, long, long, long, long);
void MGM_SetWStringProperty_C(long, long, long, unsigned short*, long);
void Debug_SetOutputNum(SCR*, object, long);
void Debug_TraceString(SCR*, object, char*);
void Debug_TraceEOL(SCR*, object);
long MGM_IsActive_C();
class RS2_Cam_FPS_libs {
public:
    long CamFPS_GetSensibility();
    void CamFPS_CustomSensibility_SetToCustom();
    void CamFPS_CustomSensibility_Init();
    void CamFPS_CustomSensibility_InitBoundingZones();
    float CamFPS_CustomSensibility_GetPanPowerX();
    void CamFPS_CustomSensibility_SetPanPowerX(long);
    void CamFPS_CustomSensibility_SetTiltPowerY(long);
    long CamFPS_CustomSensibility_GetPanSpeedFactor();
    void CamFPS_CustomSensibility_SetPanSpeedFactor(long);
    long CamFPS_CustomSensibility_GetMaxSpeedFactor();
    void CamFPS_CustomSensibility_SetMaxSpeedFactor(long);
    long CamFPS_CustomSensibility_GetWMPPanPowerX();
    void CamFPS_CustomSensibility_SetWMPPanPowerX(long);
    float CamFPS_CustomSensibility_GetDeadZoneY();
    void CamFPS_CustomSensibility_SetDeadZoneY(float);
    float CamFPS_CustomSensibility_GetOutZoneY();
    void CamFPS_CustomSensibility_SetOutZoneY(float);
    float CamFPS_CustomSensibility_GetDeadZoneX();
    void CamFPS_CustomSensibility_SetDeadZoneX(float);
    float CamFPS_CustomSensibility_GetOutZoneX();
    void CamFPS_CustomSensibility_SetOutZoneX(float);
};

void TXT_GetByRank_C(long, long, TXT_tt_TextEval_*);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_*);
long SCR_wstring2int_C(unsigned short*);
long IO_JoystickHere_C(long);
long MGM_IsActive_C();
long SCR_TrackGet_C(long);
void MGM_SetActiveController_C(long, long);
void Universe_AlloWiiIcons(SCR*, object, long);

class RS2_Input_Wiimote_libs {
public:
    long Wiimote_IsExtensionUnknown();
    long Wiimote_IsWMPConnected();
    long Wiimote_IsNunchukConnected();
};
class RS2_WiideoMgr_libs {
public:
    long WiideoMgr_IsPlayingAndNotInInteractiveVideo();
};

class RS2_Menu_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    char m_pad14[0x14];   // unknown members up to 0x28
    RS2_Menu_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Menu_libs();
    long Menu_GameIsReady();
    void Menu_SetMagmaDisplayState(long);
    void Menu_PushMagmaContext(long);
    long Menu_IsPaused();
    long Menu_SaveOptionNeeded();
    void Menu_GameOver();
    long Menu_CurrentMagmaContext();
    void Menu_PopMagmaContext(long);
    void Menu_CustomSensitivity_InitSlidersAndTexts();
    void Menu_CustomSensitivity_InitLastMarkers();
    void Menu_CustomSensitivity_SetHelpText();
    void Menu_CustomSensitivity_SetIntToText(long, long);
    void Menu_CustomSensitivity_SetCurveText(long, long);
    void Menu_CustomSensitivity_RefreshDeadZone(long);
    void Menu_CustomSensitivity_RefreshOutZone(long);
};

class RS2_Menu : public RS2_Menu_libs {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    RS2_Menu(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Menu();
    static RS2_Menu* Create(SCR*);
    static long TRACK_Menu_CustomSensibility(void*, unsigned long);
    static long TRACK_Menu_Init(void*, unsigned long);
    static long TRACK_Menu_MissionBoard(void*, unsigned long);
    static long TRACK_Menu_PadCheckInit(void*, unsigned long);
    static long TRACK_Menu_PadCheck(void*, unsigned long);
    static long TRACK_Menu_Pause(void*, unsigned long);
    static long TRACK_Menu_Player(void*, unsigned long);
    static long TRACK_Menu_Playing(void*, unsigned long);
    static long TRACK_Menu_Shop(void*, unsigned long);
    long _Menu_CustomSensibility();
    long _Menu_Init();
    long _Menu_MissionBoard();
    long _Menu_PadCheckInit();
    long _Menu_PadCheck();
    long _Menu_Pause();
    long _Menu_Player();
    long _Menu_Playing();
    long _Menu_Shop();
};

struct MenuStatics { void* f0; void* f1; void* f2; void* f3; void* f4; void* f5; void* f6; };
static MenuStatics lbl_1_bss_B48;
static void* lbl_1_bss_B4C;
static void* lbl_1_bss_B60;

#define UNIV_OFF(off) (SCR_go_GetUniverseInit() + (off))
#define IV(off) (*(long*)((char*)m_initVars + (off)))
#define FV(off) (*(float*)((char*)m_initVars + (off)))

long RS2_Menu::_Menu_Init() {
    if (SCR_i_GetMetaLabel() != 1) SCR_SetMetaLabel(1);
    if (((RS2_LoadingManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)UNIV_OFF(0x13e88)))->RS2_LoadingManager_IsLoadingfinished() == 0) goto RET1;
    if (Global_GameIsStarted(m_scr, *(object*)&m_obj) != 0) goto CONT;
RET1:
    return 1;
CONT:
    SCR_SetMetaLabel(0);
    if (((long*)m_initVars)[1] != 0) {
        if (Menu_GameIsReady() != 0) {
            MGM_PopAll_C(1);
            Menu_SetMagmaDisplayState(1);
            Menu_PushMagmaContext(0);
            MGM_PushPageFromName_C("P_HUD_0", 0, 0);
            SCR_TrackChange_C(1, (SCR_tt_Function_*)lbl_1_bss_B60);
        }
    }
    return 2;
}

#define NATIVE_AT(off) ((void*)SCR_go_GetNativeObject(*(SCR**)UNIV_OFF(off)))

long RS2_Menu::_Menu_Playing() {
    MenuStatics* p = &lbl_1_bss_B48;
    if (SCR_i_GetMetaLabel() == 2) goto L468;
    if (SCR_TrackTestTransition_C(1) == 0) goto L484;
    if (IV(0x3c) == 4) {
        K3D_BinkResumeCurrentVideo_C();
        MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C((OBJ*)p->f4, 0, 0), 1);
    }
    if (IV(4) == 0) goto L484;
    {
        IV(0x3c) = 2;
        if (IV(0x15c) != 0) {
            ((RS2_MinimapManager_libs*)NATIVE_AT(0x13ea8))->MinimapManager_Show();
            IV(0x15c) = 0;
        }
        ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)p->f2, 0, 0)))->RS2_AutoTracking_MenuPause(0);
        Global_UnPause(m_scr, *(object*)&m_obj, 1, 1);
        ((RS2_Hud_libs*)NATIVE_AT(0x13e84))->Hud_Pause(0);
        if (IV(0x10) != 0) MGM_SetTo30fps_C(1);
        IV(0x40) = 0;
        SCR_SetMetaLabel(2);
        SCR_InitMetaWait(1.0f);
        return 1;
    }
L468:
    if (SCR_b_CheckMetaWait() != 0) goto L47C;
    return 1;
L47C:
    SCR_SetMetaLabel(0);
L484:
    if (SCR_TrackTestTransition_C(4) == 0) goto L610;
    if (IV(4) == 0) goto L610;
    if (IV(0x18) == 0) {
        if (FV(0x5c) < 0.0f) {
            ((RS2_Hud_libs*)NATIVE_AT(0x13e84))->Hud_InitWeapons();
            ((RS2_Hud_libs*)NATIVE_AT(0x13e84))->Hud_AmmoFadeIn();
            IV(0x18) = 1;
        } else {
            float dt = TIME_GetDT_C();
            FV(0x5c) = FV(0x5c) - dt;
        }
    }
    if (ViD_IsRetailVersion_C() != 0) {
        if (ViD_PlatformCurrentGet_C() == 1) {
            if (*(long*)UNIV_OFF(0x13d18) == 0) goto L610;
        }
    }
    if (IV(0x20) != 0) goto L610;
    if (IV(0x1c) == 0) goto L610;
    if (((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_MenuPauseDetected() != 0) {
        IV(0x40) = 3;
        SCR_TrackChange_C(1, (SCR_tt_Function_*)p->f5);
        ((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_PushContext(2);
        goto L610;
    }
    if (((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_MenuObjectiveDetected() == 0) {
        if (((RS2_QuestManager_libs*)NATIVE_AT(0x13e94))->QuestManager_IsMissionBoardUse() == 0) goto L610;
    }
    IV(0x40) = 1;
    SCR_TrackChange_C(1, (SCR_tt_Function_*)p->f5);
    ((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_PushContext(2);
L610:
    return 2;
}

static char sb[0x200] = {
    0x50, 0x5f, 0x48, 0x55, 0x44, 0x5f, 0x30, 0x00, 0x3f, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x50, 0x5f, 0x50, 0x72, 0x6f, 0x74, 0x6f, 0x5f, 0x72, 0x65, 0x70, 0x6f, 0x72, 0x74, 0x00, 0x00,
    0x50, 0x5f, 0x30, 0x5f, 0x50, 0x6c, 0x61, 0x79, 0x65, 0x72, 0x00, 0x00, 0x50, 0x5f, 0x50, 0x61,
    0x75, 0x73, 0x65, 0x5f, 0x6d, 0x69, 0x6e, 0x75, 0x73, 0x00, 0x00, 0x00, 0x50, 0x5f, 0x30, 0x5f,
    0x4c, 0x65, 0x61, 0x76, 0x65, 0x5f, 0x6d, 0x61, 0x70, 0x00, 0x00, 0x00, 0x50, 0x5f, 0x30, 0x5f,
    0x43, 0x68, 0x61, 0x70, 0x74, 0x65, 0x72, 0x5f, 0x63, 0x6f, 0x6d, 0x70, 0x6c, 0x65, 0x74, 0x65,
    0x00, 0x00, 0x00, 0x00, 0x50, 0x5f, 0x30, 0x5f, 0x50, 0x61, 0x75, 0x73, 0x65, 0x00, 0x00, 0x00,
    0x50, 0x5f, 0x48, 0x65, 0x6c, 0x70, 0x5f, 0x77, 0x6f, 0x72, 0x6b, 0x73, 0x68, 0x6f, 0x70, 0x00,
    0x50, 0x5f, 0x50, 0x72, 0x6f, 0x74, 0x6f, 0x5f, 0x65, 0x6e, 0x64, 0x73, 0x63, 0x72, 0x65, 0x65,
    0x6e, 0x5f, 0x6d, 0x65, 0x6e, 0x75, 0x00, 0x00, 0x50, 0x5f, 0x30, 0x5f, 0x47, 0x61, 0x6d, 0x65,
    0x6f, 0x76, 0x65, 0x72, 0x00, 0x00, 0x00, 0x00, 0x50, 0x5f, 0x39, 0x5f, 0x4f, 0x75, 0x74, 0x00,
    0x57, 0x41, 0x52, 0x4e, 0x49, 0x4e, 0x47, 0x3a, 0x20, 0x75, 0x6e, 0x6b, 0x6e, 0x6f, 0x77, 0x6e,
    0x20, 0x63, 0x75, 0x72, 0x72, 0x65, 0x6e, 0x74, 0x20, 0x76, 0x61, 0x6c, 0x75, 0x65, 0x20, 0x66,
    0x6f, 0x72, 0x20, 0x73, 0x65, 0x6c, 0x65, 0x63, 0x74, 0x65, 0x64, 0x20, 0x62, 0x6f, 0x78, 0x2e,
    0x00, 0x00, 0x00, 0x00, 0x43, 0x75, 0x73, 0x74, 0x6f, 0x6d, 0x53, 0x65, 0x6e, 0x73, 0x69, 0x62,
    0x69, 0x6c, 0x69, 0x74, 0x79, 0x3a, 0x20, 0x63, 0x75, 0x72, 0x72, 0x65, 0x6e, 0x74, 0x20, 0x62,
    0x6f, 0x78, 0x20, 0x69, 0x6e, 0x64, 0x65, 0x78, 0x20, 0x69, 0x73, 0x20, 0x6e, 0x6f, 0x74, 0x20,
    0x28, 0x79, 0x65, 0x74, 0x3f, 0x29, 0x20, 0x73, 0x75, 0x70, 0x70, 0x6f, 0x72, 0x74, 0x65, 0x64,
    0x2e, 0x00, 0x00, 0x00, 0x50, 0x5f, 0x31, 0x30, 0x5f, 0x4f, 0x70, 0x74, 0x69, 0x6f, 0x6e, 0x73,
    0x5f, 0x63, 0x6f, 0x6e, 0x74, 0x72, 0x6f, 0x6c, 0x73, 0x5f, 0x73, 0x65, 0x6e, 0x73, 0x69, 0x62,
    0x69, 0x6c, 0x69, 0x74, 0x79, 0x5f, 0x63, 0x75, 0x73, 0x74, 0x6f, 0x6d, 0x5f, 0x64, 0x65, 0x61,
    0x64, 0x7a, 0x6f, 0x6e, 0x65, 0x00, 0x00, 0x00, 0x3e, 0x19, 0x99, 0x9a, 0x3e, 0x80, 0x00, 0x00,
    0x3f, 0x2b, 0x85, 0x1f, 0x50, 0x5f, 0x31, 0x30, 0x5f, 0x4f, 0x70, 0x74, 0x69, 0x6f, 0x6e, 0x73,
    0x5f, 0x63, 0x6f, 0x6e, 0x74, 0x72, 0x6f, 0x6c, 0x73, 0x5f, 0x73, 0x65, 0x6e, 0x73, 0x69, 0x62,
    0x69, 0x6c, 0x69, 0x74, 0x79, 0x5f, 0x73, 0x61, 0x76, 0x65, 0x00, 0x00, 0x3c, 0x23, 0xd7, 0x0a,
    0x43, 0x75, 0x73, 0x74, 0x6f, 0x6d, 0x53, 0x65, 0x6e, 0x73, 0x69, 0x62, 0x69, 0x6c, 0x69, 0x74,
    0x79, 0x3a, 0x20, 0x63, 0x75, 0x72, 0x72, 0x65, 0x6e, 0x74, 0x20, 0x70, 0x61, 0x67, 0x65, 0x20,
    0x69, 0x73, 0x20, 0x6e, 0x6f, 0x74, 0x20, 0x28, 0x79, 0x65, 0x74, 0x3f, 0x29, 0x20, 0x73, 0x75,
    0x70, 0x70, 0x6f, 0x72, 0x74, 0x65, 0x64, 0x2e, 0x00, 0x00, 0x00, 0x00, 0x50, 0x5f, 0x35, 0x30,
    0x5f, 0x53, 0x69, 0x67, 0x6e, 0x61, 0x6c, 0x5f, 0x6c, 0x6f, 0x73, 0x74, 0x00, 0x00, 0x00, 0x00,
    0x3f, 0x00, 0x00, 0x00, 0x40, 0xe0, 0x00, 0x00, 0x40, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x45, 0x72, 0x72, 0x6f, 0x72, 0x20, 0x3a, 0x20, 0x44, 0x6f, 0x6f, 0x72, 0x44, 0x65, 0x76, 0x69,
};

long RS2_Menu::_Menu_Pause() {
    char* r31 = sb;
    MenuStatics* p = &lbl_1_bss_B48;
    if (SCR_i_GetMetaLabel() == 3) goto L8C4;
    if (SCR_TrackTestTransition_C(1) == 0) goto L8E0;
    Menu_PushMagmaContext(2);
    IV(0x3c) = 4;
    ((RS2_QuestManager_libs*)NATIVE_AT(0x13e94))->QuestManager_UseMissionBoard(0);
    ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)p->f2, 0, 0)))->RS2_AutoTracking_MenuPause(1);
    K3D_BinkPauseCurrentVideo_C();
    MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C((OBJ*)p->f4, 0, 0), 0);
    if (OBJ_IsApply_C((OBJ*)p->f0) == 0) {
        OBJ_ControlApplySet_C((OBJ*)p->f0, 1);
        IV(0xc) = 1;
    }
    ((RS2_Hud_libs*)NATIVE_AT(0x13e84))->Hud_Pause(1);
    if (IV(0x15c) == 0) {
        ((RS2_MinimapManager_libs*)NATIVE_AT(0x13ea8))->MinimapManager_Hide();
        IV(0x15c) = 1;
    }
    ((RS2_SfxManager_libs*)NATIVE_AT(0x13e90))->SfxManager_AFX_ModeSet(0);
    Global_Pause(m_scr, *(object*)&m_obj, 1, 1);
    if (IV(0x10) != 0) {
        MGM_SetTo30fps_C(0);
        ((RS2_PlayerController_libs*)NATIVE_AT(0x13e70))->PC_SetMenuCursor(1);
        ((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_UseMenuSettings(1);
        switch (IV(0x40)) {
        case 0: MGM_PushPageFromName_C(r31 + 0x10, 0, 0); goto L8A8;
        case 1: MGM_PushPageFromName_C(r31 + 0x20, 0, 0); goto L8A8;
        case 2: MGM_PushPageFromName_C(r31 + 0x2c, 0, 0); goto L8A8;
        case 9: MGM_PushPageFromName_C(r31 + 0x3c, 0, 0); goto L8A8;
        case 10: MGM_PushPageFromName_C(r31 + 0x4c, 0, 0); goto L8A8;
        case 3: MGM_PushPageFromName_C(r31 + 0x64, 0, 0); goto L8A8;
        case 4: MGM_PushPageFromName_C(r31 + 0x70, 0, 0); goto L8A8;
        case 5: MGM_PushPageFromName_C(r31 + 0x80, 0, 0); goto L8A8;
        case 7: MGM_PushPageFromName_C(r31 + 0x98, 0, 0); goto L8A8;
        default: goto L8A8;
        }
    }
L8A8:
    SCR_SetMetaLabel(3);
    SCR_InitMetaWait(1.0f);
    return 1;
L8C4:
    if (SCR_b_CheckMetaWait() != 0) goto L8D8;
    return 1;
L8D8:
    SCR_SetMetaLabel(0);
L8E0:
    if (SCR_TrackTestTransition_C(4) == 0) goto LA98;
    if (IV(0x30) != 0) {
        float rdt = SlowMotion_GetRealDT(m_scr, *(object*)&m_obj);
        char* u = SCR_go_GetUniverseInit();
        *(float*)(u + 0x13d44) = *(float*)(u + 0x13d44) - rdt;
        if (*(float*)UNIV_OFF(0x13d44) <= 0.0f) *(float*)UNIV_OFF(0x13d44) = 0.0f;
    }
    if (IV(0x40) == 1) {
        if (((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_MenuExitObjectiveDetected() != 0) goto L9C4;
    }
    if (IV(0x40) != 3) goto LA98;
    if (((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_MenuExitDetected() == 0) goto LA98;
    if (IV(0x30) != 0) goto LA98;
L9C4:
    if (IV(0x2c) != 0) goto LA98;
    if (((RS2_Pawn_Player_libs*)NATIVE_AT(0x13e6c))->PawnPlr_IsQTEFading() == 0) {
        ((RS2_SfxManager_libs*)NATIVE_AT(0x13e90))->SfxManager_AFX_FadeRequest(1, 0.0f);
    }
    ((RS2_SfxManager_libs*)NATIVE_AT(0x13e90))->SfxManager_AFX_ModeSet(1);
    if (IV(0x40) == 7) goto LA98;
    if (IV(0x40) == 9) goto LA98;
    if (IV(0x10) == 0) goto LA98;
    if (((RS2_QuestManager_libs*)NATIVE_AT(0x13e94))->QuestManager_IsNewTier() == 0) goto LA88;
    IV(0xd0) = 0;
    ((RS2_QuestManager_libs*)NATIVE_AT(0x13e94))->QuestManager_ValidNewUnlockTier();
LA88:
    MGM_PushPageFromName_C(r31 + 0xa8, 0, 9);
LA98:
    return 2;
}


long RS2_Menu::_Menu_Shop() { return 2; }

long RS2_Menu::_Menu_MissionBoard() {
    if (*(long*)((char*)m_initVars + 0x3c) != 9) {
        *(long*)((char*)m_initVars + 0x3c) = 9;
        *(long*)((char*)m_initVars + 0x70) = 2;
    }
    return 2;
}

#define CSIV(self, off) (*(long*)((char*)(self)->m_initVars + (off)))
#define CS_VAL(self) (*(long*)((char*)(self)->m_initVars + 0x88 + 4 * CSIV(self, 0x84)))

#define CS_TABLE(dirv) do { \
    RS2_InputManager_libs* im = (RS2_InputManager_libs*)NATIVE_AT(0x13e78); \
    RS2_Cam_FPS_libs* cam = (RS2_Cam_FPS_libs*)NATIVE_AT(0x13e74); \
    long r29; \
    CSIV(this, 0xb8) = 1; \
    switch (CSIV(this, 0x84)) { \
    case 0: \
        im->InputManager_CustomSettings_AddToSensibilityFactor(dirv); \
        r29 = im->InputManager_CustomSettings_GetSensibilityFactor(); \
        MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 0x2c, 0); \
        MGM_SetIntProperty_C(0x84614c77, 0x4d, 0, r29 - 1, 0); \
        Menu_CustomSensitivity_SetIntToText(r29, 0x95c90000 - 0x71b4); \
        break; \
    case 1: \
        im->InputManager_CustomSettings_AddToSmoothingFactor(dirv); \
        r29 = im->InputManager_CustomSettings_GetSmoothingFactor(); \
        MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 0x2c, 0); \
        MGM_SetIntProperty_C(0x1d680000 + 0x1dcd, 0x4d, 0, r29 - 1, 0); \
        Menu_CustomSensitivity_SetIntToText(r29, 0x0cc20000 - 0x200a); \
        break; \
    case 2: \
        r29 = cam->CamFPS_CustomSensibility_GetPanPowerX() + dirv; \
        cam->CamFPS_CustomSensibility_SetPanPowerX(r29); \
        cam->CamFPS_CustomSensibility_SetTiltPowerY(r29); \
        cam->CamFPS_CustomSensibility_GetPanPowerX(); \
        MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 0x2c, 0); \
        MGM_SetIntProperty_C(0x6a6f2d5b, 0x4d, 0, r29, 0); \
        Menu_CustomSensitivity_SetCurveText(r29, 0x7bc70000 - 0x10a0); \
        break; \
    case 3: \
        r29 = cam->CamFPS_CustomSensibility_GetPanSpeedFactor() + dirv; \
        cam->CamFPS_CustomSensibility_SetPanSpeedFactor(r29); \
        cam->CamFPS_CustomSensibility_GetPanSpeedFactor(); \
        MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 0x2c, 0); \
        MGM_SetIntProperty_C(0xf40c0000 - 0x4708, 0x4d, 0, r29, 0); \
        Menu_CustomSensitivity_SetIntToText(r29, 0xe5a20000 + 0x7ac3); \
        break; \
    case 4: \
        r29 = cam->CamFPS_CustomSensibility_GetMaxSpeedFactor() + dirv; \
        cam->CamFPS_CustomSensibility_SetMaxSpeedFactor(r29); \
        cam->CamFPS_CustomSensibility_GetMaxSpeedFactor(); \
        MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 0x2c, 0); \
        MGM_SetIntProperty_C(0x830d0000 - 0x7792, 0x4d, 0, r29, 0); \
        Menu_CustomSensitivity_SetIntToText(r29, 0x92a50000 + 0x4a55); \
        break; \
    case 5: \
        break; \
    case 6: \
        im->InputManager_CustomSettings_UseWMPMove((dirv) > 0 ? 0 : 1); \
        MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 0x2c, 0); \
        MGM_SetIntProperty_C(0x1a060000 - 0x262c, 0x4d, 0, 0, 0); \
        { \
            TXT_tt_TextEval_ ev; \
            TXT_tt_TextEval_ tmp; \
            TXT_GetByRank_C(0x7e300000 + 0x6294, (dirv) > 0 ? 6 : 5, &ev); \
            tmp = ev; \
            MGM_SetWStringProperty_C(0x0bac0000 + 0x1bef, 0x15, 0, TXT_cwstr_C(&tmp), 0); \
        } \
        Menu_CustomSensitivity_SetHelpText(); \
        MGM_SetIntProperty_C(CSIV(this, 0xa4), 0x4d, 0, (dirv) > 0 ? 0 : 0x36, 0); \
        break; \
    case 7: \
        r29 = cam->CamFPS_CustomSensibility_GetWMPPanPowerX() + dirv; \
        cam->CamFPS_CustomSensibility_SetWMPPanPowerX(r29); \
        cam->CamFPS_CustomSensibility_GetWMPPanPowerX(); \
        MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 0x2c, 0); \
        MGM_SetIntProperty_C(0x6d030000 - 0x16be, 0x4d, 0, r29, 0); \
        Menu_CustomSensitivity_SetCurveText(r29, 0x7cab0000 + 0x2b79); \
        break; \
    default: \
        Debug_SetOutputNum(m_scr, *(object*)&m_obj, 0); \
        Debug_TraceString(m_scr, *(object*)&m_obj, sb + 0xe4); \
        Debug_TraceEOL(m_scr, *(object*)&m_obj); \
        break; \
    } \
} while (0)

// NONMATCHING: 65% state machine rebuilt from the asm; per-setting case bodies and the wiimote branch are incomplete
long RS2_Menu::_Menu_CustomSensibility() {
    char* r31 = sb;
    MenuStatics* p = &lbl_1_bss_B48;
    long r28, r29;
    if (IV(0x3c) != 10) {
        IV(0x3c) = 10;
        ((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_PushContext(7);
        Global_UnPause(m_scr, *(object*)&m_obj, 1, 1);
        MGM_SetTo30fps_C(1);
        ((RS2_PlayerController_libs*)NATIVE_AT(0x13e70))->PC_SetMenuCursor(0);
        IV(0xac) = ((RS2_Cam_FPS_libs*)NATIVE_AT(0x13e74))->CamFPS_GetSensibility();
        IV(0x84) = 0;
        MGM_SetIntProperty_C(0x5f0b196f, 0x4d, 0, 1, 0);
        r28 = 1;
        r29 = 4;
        do {
            MGM_SetIntProperty_C(*(long*)((char*)m_initVars + r29 + 0x88), 0x4d, 0, 0, 0);
            r28++;
            r29 += 4;
        } while (r28 < 8);
        ((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_UseCustomSettings(1);
        ((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_UseMenuSettings(0);
        ((RS2_Cam_FPS_libs*)NATIVE_AT(0x13e74))->CamFPS_CustomSensibility_SetToCustom();
        Menu_CustomSensitivity_InitSlidersAndTexts();
        Menu_CustomSensitivity_InitLastMarkers();
        Menu_CustomSensitivity_SetHelpText();
    }
    switch (IV(0xa8)) {
    case 0: {
        RS2_InputManager_libs* im = (RS2_InputManager_libs*)NATIVE_AT(0x13e78);
        if (im->InputManager_CustomSensibilityMenuTestDetected()) {
            IV(0xa8) = 1;
            MGM_SetIntProperty_C(0x835a0000 - 0x676b, 0x4d, 0, 0x3c, 0);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuPadUpDetected()) {
            MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 0, 0);
            if (IV(0x84) == 0) {
                if (MGM_GetIntProperty_C(IV(0xa4), 0x4d, 0) == 0x36) IV(0x84) = 6;
                else IV(0x84) = 7;
            } else if (IV(0x84) <= 7) {
                IV(0x84) = IV(0x84) - 1;
            } else {
                Debug_SetOutputNum(m_scr, *(object*)&m_obj, 0);
                Debug_TraceString(m_scr, *(object*)&m_obj, r31 + 0xb0);
                Debug_TraceEOL(m_scr, *(object*)&m_obj);
            }
            MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 1, 0);
            Menu_CustomSensitivity_SetHelpText();
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuPadDownDetected()) {
            MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 0, 0);
            if (IV(0x84) <= 5) {
                IV(0x84) = IV(0x84) + 1;
            } else if (IV(0x84) == 6) {
                if (MGM_GetIntProperty_C(IV(0xa4), 0x4d, 0) == 0x36) IV(0x84) = 0;
                else IV(0x84) = IV(0x84) + 1;
            } else if (IV(0x84) == 7) {
                IV(0x84) = 0;
            } else {
                Debug_SetOutputNum(m_scr, *(object*)&m_obj, 0);
                Debug_TraceString(m_scr, *(object*)&m_obj, r31 + 0xe4);
                Debug_TraceEOL(m_scr, *(object*)&m_obj);
            }
            MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 1, 0);
            Menu_CustomSensitivity_SetHelpText();
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuPadLeftDetected() || im->InputManager_CustomSensibilityMenuPadLeftAutoRepeatDetected()) {
            CS_TABLE(-1);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuPadRightDetected() || im->InputManager_CustomSensibilityMenuPadRightAutoRepeatDetected()) {
            CS_TABLE(1);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuSelectDetected()) {
            if (IV(0x84) == 5) {
                MGM_PushPageFromName_C(r31 + 0x124, 0, 10);
                MGM_SetIntProperty_C(0x835a0000 - 0x676b, 0x4d, 0, 0x28, 0);
                IV(0xa8) = 2;
                Menu_CustomSensitivity_RefreshDeadZone(1);
                Menu_CustomSensitivity_RefreshOutZone(0);
            }
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuDefaultDetected()) {
            IV(0xb8) = 0;
            ((RS2_Cam_FPS_libs*)NATIVE_AT(0x13e74))->CamFPS_CustomSensibility_Init();
            im->InputManager_CustomSettings_InitInputWiimote();
            {
                long* w = (long*)NATIVE_AT(0x13e78);
                w[0x4c / 4] = 0x19; w[0x50 / 4] = 0x19; w[0x54 / 4] = 1;
                w[0x58 / 4] = 0x32; w[0x5c / 4] = 0x32; w[0x60 / 4] = 1; w[0x64 / 4] = 1;
            }
            Menu_CustomSensitivity_InitSlidersAndTexts();
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuQuitDetected()) {
            MGM_SetIntProperty_C(CS_VAL(this), 0x4d, 0, 0, 0);
            im->InputManager_PopContext(7);
            Global_Pause(m_scr, *(object*)&m_obj, 1, 1);
            MGM_SetTo30fps_C(0);
            MGM_PushPageFromName_C(r31 + 0x164, 0, 10);
            ((RS2_PlayerController_libs*)NATIVE_AT(0x13e70))->PC_SetMenuCursor(1);
            im->InputManager_UseMenuSettings(1);
            IV(0x3c) = 4;
            SCR_TrackChange_C(1, (SCR_tt_Function_*)p->f5);
        }
        goto CS_END;
    }
    case 1:
        if (((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_CustomSensibilityMenuTestDetected() == 0) goto CS_END;
        IV(0xa8) = 0;
        MGM_SetIntProperty_C(0x835a0000 - 0x676b, 0x4d, 0, 0x46, 0);
        goto CS_END;
    case 2: {
        RS2_InputManager_libs* im = (RS2_InputManager_libs*)NATIVE_AT(0x13e78);
        RS2_Cam_FPS_libs* cam = (RS2_Cam_FPS_libs*)NATIVE_AT(0x13e74);
        float fv;
        if (im->InputManager_CustomSensibilityMenuPadUpDetected() || im->InputManager_CustomSensibilityMenuPadUpAutoRepeatDetected()) {
            fv = cam->CamFPS_CustomSensibility_GetDeadZoneY() + 0.01f;
            if (fv >= cam->CamFPS_CustomSensibility_GetOutZoneY()) goto CS_END;
            IV(0xb8) = 1;
            cam->CamFPS_CustomSensibility_SetDeadZoneY(fv);
            Menu_CustomSensitivity_RefreshDeadZone(1);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuPadDownDetected() || im->InputManager_CustomSensibilityMenuPadDownAutoRepeatDetected()) {
            fv = cam->CamFPS_CustomSensibility_GetDeadZoneY() - 0.01f;
            if (fv >= cam->CamFPS_CustomSensibility_GetOutZoneY()) goto CS_END;
            IV(0xb8) = 1;
            cam->CamFPS_CustomSensibility_SetDeadZoneY(fv);
            Menu_CustomSensitivity_RefreshDeadZone(1);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuPadLeftDetected() || im->InputManager_CustomSensibilityMenuPadLeftAutoRepeatDetected()) {
            fv = cam->CamFPS_CustomSensibility_GetDeadZoneX() - 0.01f;
            if (fv >= cam->CamFPS_CustomSensibility_GetOutZoneX()) goto CS_END;
            IV(0xb8) = 1;
            cam->CamFPS_CustomSensibility_SetDeadZoneX(fv);
            Menu_CustomSensitivity_RefreshDeadZone(1);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuPadRightDetected() || im->InputManager_CustomSensibilityMenuPadRightAutoRepeatDetected()) {
            fv = cam->CamFPS_CustomSensibility_GetDeadZoneX() + 0.01f;
            if (fv >= cam->CamFPS_CustomSensibility_GetOutZoneX()) goto CS_END;
            IV(0xb8) = 1;
            cam->CamFPS_CustomSensibility_SetDeadZoneX(fv);
            Menu_CustomSensitivity_RefreshDeadZone(1);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuTestDetected()) {
            IV(0xa8) = 3;
            MGM_SetIntProperty_C(0x6d980000 - 0x612b, 0x4d, 0, 0x3c, 0);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuSwapZoneDetected()) {
            IV(0xa8) = 4;
            MGM_SetIntProperty_C(0x6d980000 - 0x612b, 0x4d, 0, 0x5a, 0);
            Menu_CustomSensitivity_RefreshOutZone(1);
            Menu_CustomSensitivity_RefreshDeadZone(0);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuDefaultDetected()) {
            cam->CamFPS_CustomSensibility_InitBoundingZones();
            Menu_CustomSensitivity_RefreshDeadZone(1);
            Menu_CustomSensitivity_RefreshOutZone(0);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuQuitDetected()) {
            IV(0xa8) = 0;
            MGM_SetIntProperty_C(0x6d980000 - 0x612b, 0x4d, 0, 0x28, 0);
            Menu_CustomSensitivity_InitSlidersAndTexts();
        }
        goto CS_END;
    }
    case 3:
        if (((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_CustomSensibilityMenuTestDetected() == 0) goto CS_END;
        IV(0xa8) = 2;
        MGM_SetIntProperty_C(0x6d980000 - 0x612b, 0x4d, 0, 0x46, 0);
        goto CS_END;
    case 4: {
        RS2_InputManager_libs* im = (RS2_InputManager_libs*)NATIVE_AT(0x13e78);
        RS2_Cam_FPS_libs* cam = (RS2_Cam_FPS_libs*)NATIVE_AT(0x13e74);
        float fv;
        if (im->InputManager_CustomSensibilityMenuPadUpDetected() || im->InputManager_CustomSensibilityMenuPadUpAutoRepeatDetected()) {
            fv = cam->CamFPS_CustomSensibility_GetOutZoneY() + 0.01f;
            if (fv <= cam->CamFPS_CustomSensibility_GetDeadZoneY()) goto CS_END;
            IV(0xb8) = 1;
            cam->CamFPS_CustomSensibility_SetOutZoneY(fv);
            Menu_CustomSensitivity_RefreshOutZone(1);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuPadDownDetected() || im->InputManager_CustomSensibilityMenuPadDownAutoRepeatDetected()) {
            fv = cam->CamFPS_CustomSensibility_GetOutZoneY() - 0.01f;
            if (fv <= cam->CamFPS_CustomSensibility_GetDeadZoneY()) goto CS_END;
            IV(0xb8) = 1;
            cam->CamFPS_CustomSensibility_SetOutZoneY(fv);
            Menu_CustomSensitivity_RefreshOutZone(1);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuPadLeftDetected() || im->InputManager_CustomSensibilityMenuPadLeftAutoRepeatDetected()) {
            fv = cam->CamFPS_CustomSensibility_GetOutZoneX() - 0.01f;
            if (fv <= cam->CamFPS_CustomSensibility_GetDeadZoneX()) goto CS_END;
            IV(0xb8) = 1;
            cam->CamFPS_CustomSensibility_SetOutZoneX(fv);
            Menu_CustomSensitivity_RefreshOutZone(1);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuPadRightDetected() || im->InputManager_CustomSensibilityMenuPadRightAutoRepeatDetected()) {
            fv = cam->CamFPS_CustomSensibility_GetOutZoneX() + 0.01f;
            if (fv <= cam->CamFPS_CustomSensibility_GetDeadZoneX()) goto CS_END;
            IV(0xb8) = 1;
            cam->CamFPS_CustomSensibility_SetOutZoneX(fv);
            Menu_CustomSensitivity_RefreshOutZone(1);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuTestDetected()) {
            IV(0xa8) = 5;
            MGM_SetIntProperty_C(0xc8240000 - 0x56e5, 0x4d, 0, 0x3c, 0);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuSwapZoneDetected()) {
            IV(0xa8) = 2;
            MGM_SetIntProperty_C(0xc8240000 - 0x56e5, 0x4d, 0, 0x5a, 0);
            Menu_CustomSensitivity_RefreshDeadZone(1);
            Menu_CustomSensitivity_RefreshOutZone(0);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuDefaultDetected()) {
            cam->CamFPS_CustomSensibility_InitBoundingZones();
            Menu_CustomSensitivity_RefreshOutZone(1);
            Menu_CustomSensitivity_RefreshDeadZone(0);
            goto CS_END;
        }
        if (im->InputManager_CustomSensibilityMenuQuitDetected()) {
            IV(0xa8) = 0;
            MGM_SetIntProperty_C(0xc8240000 - 0x56e5, 0x4d, 0, 0x28, 0);
            Menu_CustomSensitivity_InitSlidersAndTexts();
        }
        goto CS_END;
    }
    case 5:
        if (((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_CustomSensibilityMenuTestDetected() == 0) goto CS_END;
        IV(0xa8) = 4;
        MGM_SetIntProperty_C(0xc8240000 - 0x56e5, 0x4d, 0, 1, 0);
        goto CS_END;
    default:
        Debug_SetOutputNum(m_scr, *(object*)&m_obj, 0);
        Debug_TraceString(m_scr, *(object*)&m_obj, r31 + 0x190);
        Debug_TraceEOL(m_scr, *(object*)&m_obj);
        goto CS_END;
    }
CS_END:
    return 2;
}

// NONMATCHING: 98% float constant register allocation in the 1.0/0.0 tail (f30/f31) and the extra f30 save
long RS2_Menu::_Menu_PadCheck() {
    MenuStatics* p = &lbl_1_bss_B48;
    long r30;
    void* mdf;
    TXT_tt_TextEval_ tmp1, tmp2, tmp3, tmp4, ev1, ev2, ev3, ev4;
    if (SCR_i_GetMetaLabel() == 4) goto CAB4;
    if (ViD_IsRetailVersion_C() == 0) goto CC24;
    if (ViD_PlatformCurrentGet_C() != 1) goto CC24;
    if (MGM_IsActive_C() != 0) goto C67C;
    return 4;
C67C:
    if (*(long*)UNIV_OFF(0x13d18) != 0) goto C698;
    return 4;
C698:
    if (*(long*)UNIV_OFF(0x13d58) == 0) goto C6E0;
    if (((RS2_LoadingManager_libs*)NATIVE_AT(0x13e88))->RS2_LoadingManager_IsLoadingfinished() != 0) goto C6D0;
    return 4;
C6D0:
    r30 = 0;
    *(long*)UNIV_OFF(0x13d58) = r30;
C6E0:
    if (Global_GameIsStarted(m_scr, *(object*)&m_obj) != 0) goto C708;
    return 4;
C708:
    mdf = OBJ_MDFGet_C((OBJ*)p->f4, 0, 0);
    if (mdf == 0) goto C738;
    if (((RS2_WiideoMgr_libs*)SCR_go_GetNativeObject((SCR*)mdf))->WiideoMgr_IsPlayingAndNotInInteractiveVideo() == 0) goto C738;
    return 4;
C738:
    r30 = 0;
    if (IO_JoystickHere_C(0) != 0) goto C754;
    r30 = 1;
    goto C7C8;
C754:
    if (((RS2_Input_Wiimote_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)p->f3, 0, 0)))->Wiimote_IsExtensionUnknown() == 0) goto C77C;
    r30 = 2;
    goto C7C8;
C77C:
    if (((RS2_Input_Wiimote_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)p->f3, 0, 0)))->Wiimote_IsWMPConnected() != 0) goto C7A4;
    r30 = 3;
    goto C7C8;
C7A4:
    if (((RS2_Input_Wiimote_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)p->f3, 0, 0)))->Wiimote_IsNunchukConnected() != 0) goto C7C8;
    r30 = 4;
C7C8:
    if (r30 != 1) goto C81C;
    if (IV(0x2c) == 1) goto C914;
    TXT_GetByRank_C(0x11310000 - 0x7858, 3, &ev1);
    tmp1 = ev1;
    IV(0x38) = SCR_wstring2int_C(TXT_cwstr_C(&tmp1));
    goto C914;
C81C:
    if (r30 != 2) goto C870;
    if (IV(0x2c) == 2) goto C914;
    TXT_GetByRank_C(0x11310000 - 0x7858, 7, &ev2);
    tmp2 = ev2;
    IV(0x38) = SCR_wstring2int_C(TXT_cwstr_C(&tmp2));
    goto C914;
C870:
    if (r30 != 3) goto C8C4;
    if (IV(0x2c) == 3) goto C914;
    TXT_GetByRank_C(0x11310000 - 0x7858, 5, &ev3);
    tmp3 = ev3;
    IV(0x38) = SCR_wstring2int_C(TXT_cwstr_C(&tmp3));
    goto C914;
C8C4:
    if (r30 != 4) goto C914;
    if (IV(0x2c) == 4) goto C914;
    TXT_GetByRank_C(0x11310000 - 0x7858, 6, &ev4);
    tmp4 = ev4;
    IV(0x38) = SCR_wstring2int_C(TXT_cwstr_C(&tmp4));
C914:
    if (r30 == 0) goto CA98;
    if (IV(0x2c) != r30) goto C93C;
    if (Menu_CurrentMagmaContext() == 3) goto CA84;
C93C:
    if (IV(0x2c) == 0) goto C974;
    Menu_PopMagmaContext(3);
    ((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_PopContext(2);
    goto C9B8;
C974:
    IV(0x34) = ((RS2_PlayerController_libs*)NATIVE_AT(0x13e70))->PC_IsHiddenCrosshair();
    if (IV(0x34) != 0) goto C9B8;
    ((RS2_PlayerController_libs*)NATIVE_AT(0x13e70))->PC_HideCrosshair(1);
C9B8:
    if ((unsigned long)p->f5 != (unsigned long)SCR_TrackGet_C(1)) goto C9DC;
    IV(0x8) = 1;
    goto CA20;
C9DC:
    IV(0x8) = 0;
    ((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_PushContext(2);
    K3D_BinkResumeCurrentVideo_C();
    K3D_BinkPauseCurrentVideo_C();
    MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C((OBJ*)p->f4, 0, 0), 0);
CA20:
    Menu_PushMagmaContext(3);
    MGM_PushPageFromName_C("P_50_Signal_lost", 0, 0x32);
    Global_Pause(m_scr, *(object*)&m_obj, 1, 1);
    Universe_AlloWiiIcons(m_scr, *(object*)&m_obj, 0);
    IV(0x2c) = r30;
CA84:
    r30 = 1;
    *(long*)UNIV_OFF(0x13d54) = r30;
    goto CC5C;
CA98:
    SCR_SetMetaLabel(4);
    SCR_InitMetaWait(0.5f);
    return 1;
CAB4:
    if (SCR_b_CheckMetaWait() != 0) goto CAC8;
    return 1;
CAC8:
    SCR_SetMetaLabel(0);
    if (IV(0x2c) == 0) goto CC08;
    Menu_PopMagmaContext(3);
    Universe_AlloWiiIcons(m_scr, *(object*)&m_obj, 1);
    MGM_SetActiveController_C(0, 1);
    if (IV(0x8) != 0) goto CB7C;
    ((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_PopContext(2);
    Global_UnPause(m_scr, *(object*)&m_obj, 1, 1);
    K3D_BinkResumeCurrentVideo_C();
    MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C((OBJ*)p->f4, 0, 0), 1);
    goto CB94;
CB7C:
    ((RS2_InputManager_libs*)NATIVE_AT(0x13e78))->InputManager_PushContext(2);
CB94:
    IV(0x8) = 0;
    float f30 = 7.0f;
    *(float*)(SCR_go_GetUniverseInit() + 0x13d44) = f30;
    f30 = 1.0f;
    *(float*)(SCR_go_GetUniverseInit() + 0x13d50) = f30;
    f30 = 0.0f;
    float f31 = f30;
    *(float*)(SCR_go_GetUniverseInit() + 0x13d48) = f30;
    *(float*)(SCR_go_GetUniverseInit() + 0x13d4c) = f31;
    ((RS2_PlayerController_libs*)NATIVE_AT(0x13e70))->PC_HideCrosshair(IV(0x34));
CC08:
    r30 = 0;
    IV(0x2c) = r30;
    *(long*)UNIV_OFF(0x13d54) = r30;
    goto CC5C;
CC24:
    r30 = 1;
    *(long*)UNIV_OFF(0x13d34) = r30;
    *(long*)UNIV_OFF(0x13d28) = r30;
    r30 = 0;
    *(long*)UNIV_OFF(0x13d30) = r30;
    *(long*)UNIV_OFF(0x13d54) = r30;
CC5C:
    return 2;
}

long RS2_Menu::_Menu_Player() { return 2; }

long RS2_Menu::_Menu_PadCheckInit() {
    if (SCR_i_GetMetaLabel() != 5) {
        if (*(long*)(SCR_go_GetUniverseInit() + 0x13d18) != 0) {
            *(long*)(SCR_go_GetUniverseInit() + 0x13d28) = 1;
            *(long*)(SCR_go_GetUniverseInit() + 0x13d2c) = 0;
            *(long*)(SCR_go_GetUniverseInit() + 0x13d30) = 0;
            *(long*)(SCR_go_GetUniverseInit() + 0x13d38) = 3;
            *(long*)(SCR_go_GetUniverseInit() + 0x13d34) = 1;
            SCR_SetMetaLabel(5);
            SCR_InitMetaWait(3.0f);
            return 1;
        }
    } else {
        if (SCR_b_CheckMetaWait() == 0) return 1;
        SCR_SetMetaLabel(0);
        SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_B4C);
    }
    return 2;
}

long RS2_Menu::TRACK_Menu_Init(void* self, unsigned long) { return ((RS2_Menu*)self)->_Menu_Init(); }
long RS2_Menu::TRACK_Menu_Playing(void* self, unsigned long) { return ((RS2_Menu*)self)->_Menu_Playing(); }
long RS2_Menu::TRACK_Menu_Pause(void* self, unsigned long) { return ((RS2_Menu*)self)->_Menu_Pause(); }
long RS2_Menu::TRACK_Menu_Shop(void* self, unsigned long) { return 2; }
long RS2_Menu::TRACK_Menu_MissionBoard(void* self, unsigned long) { return ((RS2_Menu*)self)->_Menu_MissionBoard(); }
long RS2_Menu::TRACK_Menu_CustomSensibility(void* self, unsigned long) { return ((RS2_Menu*)self)->_Menu_CustomSensibility(); }
long RS2_Menu::TRACK_Menu_PadCheck(void* self, unsigned long) { return ((RS2_Menu*)self)->_Menu_PadCheck(); }


long RS2_Menu::TRACK_Menu_Player(void* self, unsigned long) { return 2; }
long RS2_Menu::TRACK_Menu_PadCheckInit(void* self, unsigned long) { return ((RS2_Menu*)self)->_Menu_PadCheckInit(); }
RS2_Menu::RS2_Menu(SCR* scr) : RS2_Menu_libs(scr) {
    m_scr = scr; m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr); m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_Menu::~RS2_Menu() {}
RS2_Menu* RS2_Menu::Create(SCR* scr) { return new RS2_Menu(scr); }

#pragma push
#pragma opt_propagation off
void RS2_Menu::StaticInit() {
    MenuStatics* p = &lbl_1_bss_B48;
    RS2_Menu_libs::StaticInit();
    p->f6 = LOA_pt_KeySearchRealAddress(0x0F3035FF, 0);
    p->f5 = LOA_pt_KeySearchRealAddress(0x0F30360C, 0);
    p->f4 = LOA_pt_KeySearchRealAddress(0x4D315097, 0);
    p->f3 = LOA_pt_KeySearchRealAddress(0x1000019B, 0);
    p->f2 = LOA_pt_KeySearchRealAddress(0x06001962, 0);
    p->f1 = LOA_pt_KeySearchRealAddress(0x4D33123D, 0);
    p->f0 = LOA_pt_KeySearchRealAddress(0x0B301EF0, 0);
}
#pragma pop
void RS2_Menu::Init(SCR* scr) {}

#pragma warning off (10184)
Damage_LIB* RS2_Menu::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_Menu::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_Menu::Cast_Message_LIB() {}
Ingredient_LIB* RS2_Menu::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Menu::Cast_Quest_LIB() {}
#pragma warning on (10184)
