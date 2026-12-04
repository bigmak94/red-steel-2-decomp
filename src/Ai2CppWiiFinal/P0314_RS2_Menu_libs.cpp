#include "ai2cpp/interfaces.h"

// ---- engine / other-class declarations (names from the original symbols) ----
struct SCR_tt_Function_;
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct ViD_tt_Stock_;
struct MDF;
void* SCR_go_GetUniverseInit();
unsigned short* SCR_string2wstring_C(char*);
long SCR_wstring2int_C(unsigned short*);
void* SCR_go_GetNativeObject(SCR* scr);
unsigned long LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* MDF_OwnerGet_C(MDF* m);
void MGM_SetIntProperty_C(long, long, long, long, long);
void SCR_TrackChange_C(long, SCR_tt_Function_*);
void MGM_PopPage_C(long, long, long);
void MGM_SetCurrentStackFromID_C(long);
void MGM_PushPageFromName_C(char*, long, long);
void MGM_PushPageFromID_C(long, long, long);
void MGM_SetActiveController_C(long, long);
void MGM_BindMagmaBoutonToJoystick_C(long, long);
long MGM_GetObjectIDFromString_C(char*);
void SCR_CreateSignal(SCR*, char*, long (*)(void*, ViD_tt_Stock_&));
void SCR_CBGlobalAdd_C(SCR*, long, long, SCR_tt_Signal_*);
void Global_Pause(SCR* scr, object o, long a, long b);
void DBG_TraceString_C(SCR* scr, long, char*);

class RS2_InputManager_libs {
public:
    void InputManager_PopContext(long);
    void InputManager_PushContext(long);
    void InputManager_UseMenuSettings(long);
    long InputManager_IsStable();
    void InputManager_StartWMPCalibration();
    long InputManager_IsWMPCalibrationDone();
    long InputManager_IsWMPCalibrationInProgress();
    long InputManager_GetSlashWMPMode();
    void InputManager_SetSlashWMPMode(long);
};
class RS2_Hud_libs {
public:
    void Hud_Enable(long);
};
class RS2_Dialog_libs {
public:
    void Dialog_Functions_Stop();
    void Dialog_EnableSubtitles(long);
    void Dialog_Functions_Start(unsigned long, float, object, object, long);
};
class RS2_QuestManager_libs {
public:
    long QuestManager_GetQuestState(long);
    long QuestManager_TxgBriefing(long);
    long QuestManager_IsNewTier();
    long QuestManager_GetTierOffset();
    long QuestManager_GetCurrentTier();
    long QuestManager_ValidNewUnlockTier();
    long QuestManager_GetTierNbQuest(long);
    long QuestManager_GetQuestMenuPlayerFromSlot(long);
    long QuestManager_GetQuestRelatedSafeplace(long);
    long QuestManager_GetMaxTier();
    long QuestManager_GetQuestType(long);
    long QuestManager_CurObjective();
    long QuestManager_GetCurObjectiveCount();
    long QuestManager_GetCurObjectiveMaxCount();
    long QuestManager_IsCurObjectiveCount();
    long QuestManager_QuestUpdate(long);
    long QuestManager_GetQuestUpdateCount(long);
    long QuestManager_GetQuestUpdateMaxCount(long);
    long QuestManager_IsQuestUpdateCount(long);
    long QuestManager_QuestName(long);
    long QuestManager_QuestDesc(long);
    long QuestManager_QuestReward(long);
};
#define QMGR ((RS2_QuestManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e94)))


// ---- statics (labels of the original) ----
static SCR_tt_Function_* lbl_1_bss_B30;
static SCR_tt_Function_* lbl_1_bss_B2C;
static OBJ* lbl_1_bss_B28;
static object lbl_1_bss_B40;   // constructed by the static initializer fn_1_1D9AB4
#define lbl_1_bss_B40 (*(OBJ**)&lbl_1_bss_B40)
static unsigned long lbl_1_bss_B18[9];
// string pool of the original at lbl_1_rodata_A9C0 (bytes 0x00-0x57; fmatch data dumps it from A9B8, 8 bytes early)
#define SB_A9C0 "\120\137\110\125\104\137\060\000\000\000\000\000\156\157\040\143\141\154\151\142\162\141\164\151\157\156\040\151\156\040\160\162\157\147\162\145\163\163\012\000\100\340\000\000\123\105\116\123\111\102\111\114\111\124\131\000\114\117\103\113\123\131\123\124\105\115\000\000\115\145\156\165\137\103\102\137\115\141\147\155\141\000\000\000\000\000\000\000"

class RS2_Menu_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    long m_functionsVar; // 0x14
    long m_publicVar;    // 0x18
    long m_callbacksVar; // 0x1C
    long m_playerVar;    // 0x20
    long m_movesVar;     // 0x24
    RS2_Menu_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Menu_libs();
    long Menu_CB_Magma(ViD_tt_Stock_&);
    long Menu_Callbacks_Init(SCR*);
    static void Menu_Callbacks_StaticInit();
    long Menu_Functions_Init(SCR*);
    static void Menu_Functions_StaticInit();
    long Menu_Public_Init(SCR*);
    static void Menu_Public_StaticInit();
    void Menu_ForceCustomSensibilitiesQuit();
    void Menu_PushMagmaContext(long);
    void Menu_PopMagmaContext(long);
    void Menu_QuitPauseMenu();
    void Menu_PopAllMagmaContexts();
    void Menu_SaveOption();
    long Menu_FirstInit(ViD_tt_Stock_&);
    long RS2_Menu_Player_Init(SCR*);
    long RS2_Menu_Moves_Init(SCR*);
    void RS2_Menu_Player_QuestBriefingPlay();
    void RS2_Menu_Player_QuestBriefingStop();
    void RS2_Menu_Player_SetCurMissionSelected(long);
    void RS2_Menu_Player_SetCurMissionRollOver(long);
    long RS2_Menu_Player_CheckMissionState(long);
    long RS2_Menu_Player_GetMissionID(long);
    long RS2_Menu_Player_MagmaCallBack(ViD_tt_Stock_&);
    static void RS2_Menu_Player_StaticInit();
    long RS2_Menu_Moves_HMID_MagmaToPC(long);
    long RS2_Menu_Moves_PWRID_MagmaToPC(long);
    long RS2_Menu_Moves_GetPowerRewad(long);
    long RS2_Menu_Moves_MagmaCallBack(ViD_tt_Stock_&);
    static void RS2_Menu_Moves_StaticInit();
    long TExec_LeaveMapRequest(ViD_tt_Stock_&);
    long TExec_PlayQTE_SetRodeoFrame(ViD_tt_Stock_&);
    long TExec_PlayQTE_ToggleRodeo(ViD_tt_Stock_&);
    long TExec_ShowHUD(ViD_tt_Stock_&);
    long TExec_ShowPauseMenu(ViD_tt_Stock_&);
    long TExec_ShowScreen(ViD_tt_Stock_&);
    static long TRIGGER_Menu_CB_Magma(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PlayQTE_ToggleRodeo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PlayQTE_SetRodeoFrame(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ShowHUD(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ShowScreen(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ShowPauseMenu(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_LeaveMapRequest(void*, ViD_tt_Stock_&);
    static long TRIGGER_Menu_FirstInit(void*, ViD_tt_Stock_&);
};


class RS2_PlayerController_libs {
public:
    void PC_SetMenuCursor(long);
    void* PC_GetInput();
    long PC_GetCameraSensibility();
    long PC_Get3CMode();
    void PC_Set3CMode(long);
    void PC_SetCameraSensibility(long);
};
class RS2_Input_Wiimote_libs {
public:
    long Wiimote_IsWMPConnected();
    long Wiimote_IsNunchukConnected();
};
class RS2_SaveManager_libs {
public:
    long SaveManager_SaveFinished();
    void SaveManager_Load();
};
class RS2_LoadingManager_libs {
public:
    void RS2_LoadingManager_CancelCurrentLoad(long, long);
};
class RS2_WiideoMgr_libs {
public:
    void WiideoMgr_StartSpecificWiideo(long, long, long, long, long);
    void WiideoMgr_SetEndingTrigger(object);
};
class RS2_SafePlaceMissionBoard_libs {
public:
    long SafePlaceMissionBoard_MagmaCallBack(ViD_tt_Stock_&);
};
class NativeMagmaCallBack_dummy : public virtual SCR2CPP_Root {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49();
    virtual long vf50(ViD_tt_Stock_&);
};



struct SNK;
struct MDF;
long MDF_IsApply_C(MDF*);
long SCR_ObjByKeyTryGet_C(unsigned long);
long SCR_ObjMe_C();
void Universe_Copy_Raw2Map(SCR*, object, long);
void Universe_Copy_Raw2Save(SCR*, object, long);
void Universe_Copy_Raw2Chkp(SCR*, object, long);
void Universe_ChapterLaunch(SCR*, object, long);
long Universe_ChapterLifeRankCompute(SCR*, object);
long Universe_ChapterScoreCompute(SCR*, object, long);
void Universe_AskForSave(SCR*, object, long);
void Universe_PlayVideo(SCR*, object, long, long);
void Universe_BackupCheckPointInfos(SCR*, object, long);
void Global_UnPause(SCR*, object, long, long);
void Global_TipDisplay(SCR*, object, long, long, long);
long Global_HasLoadingVideo(SCR*, object, long);
long Global_IsSaveEnabled(SCR*, object);
unsigned short* Global_GetMoneyName(SCR*, object, long);
unsigned short* Global_GetNumberName(SCR*, object, long);
void TExec_PreLoadGroupWithStartPoint(SCR*, object, ViD_tt_Stock_&);
void SND_Play_C(SNK*, long, OBJ*, long);

class RS2_Pawn_Player_libs {
public:
    long PawnPlr_IsHiddenMoveActivated(long);
    long PawnPlr_IsSpecialPowerActivated(long);
    void Texec_PlayerChapterAchieve(ViD_tt_Stock_&);
};

// universe-manager accessors (offsets from the asm: addis 1 + lwz 0x3eXX)
#define UNIV_P(off) (*(void**)((char*)SCR_go_GetUniverseInit() + (off)))
#define UNIV_L(off) (*(long*)((char*)SCR_go_GetUniverseInit() + (off)))

// compare constants: CodeWarrior emits `addis r0,r3,-X ; cmplwi r0,Y` for `w == KA(X,Y)`
// and `subis r0,r3,X ; cmplwi r0,Y` for `w == KS(X,Y)`
#define KS(X, Y) (((unsigned long)(X) << 16) + (unsigned long)(Y))
#define KA(X, Y) ((unsigned long)(Y) - ((unsigned long)(X) << 16))
#define UNIV(off) ((char*)SCR_go_GetUniverseInit() + (off))
#define UNIV_F(off) (*(float*)UNIV(off))
#define NATIVE(off) SCR_go_GetNativeObject((SCR*)UNIV_P(off))
#define IV_L(off) (*(long*)((char*)m_initVars + (off)))

void RS2_Menu_libs::Menu_QuitPauseMenu() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e78)))->InputManager_PopContext(2);
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e70)))->PC_SetMenuCursor(0);
    ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e78)))->InputManager_UseMenuSettings(0);
    MGM_PopPage_C(1, 0x7f, 0);
    MGM_SetCurrentStackFromID_C(0);
    if (*(long*)m_initVars == 0) {
        MGM_PushPageFromName_C((char*)"P_HUD_0", 0, 0);
        *(long*)m_initVars = 1;
    }
    ((long*)m_initVars)[0x40 / 4] = 0;
    SCR_TrackChange_C(1, lbl_1_bss_B30);
}

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
struct ViD_tt_Stock_ { long w[0x23]; };
long RS2_Menu_libs::Menu_CB_Magma(ViD_tt_Stock_& stk) {
    unsigned long* K = lbl_1_bss_B18;
    ViD_tt_Stock_ stk2;
    void* inp;
    void* mdf;
    SCR2CPP_Context ctx(m_scr);
    if (MDF_IsApply_C((MDF*)m_scr) == 0) {
        return 0;
    }
    RS2_Menu_Player_MagmaCallBack(stk);
    RS2_Menu_Moves_MagmaCallBack(stk);
    if (stk.w[1] == 2) goto C2;
    if (stk.w[1] == 6) goto C6;
    if (stk.w[1] == 4) goto C4;
    if (stk.w[1] == 8) goto C8;
    if (stk.w[1] == 5) goto C5;
    if (stk.w[1] == 7) goto C7;
    goto L887C;

C2:
    if (IV_L(0x4) == 0) goto C2b;
    inp = ((RS2_PlayerController_libs*)NATIVE(0x13e70))->PC_GetInput();
    if (stk.w[2] == 0x0cedfcc9) {
        UNIV_L(0x13d40) = 1;
        if (((RS2_Input_Wiimote_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)K[0], 0, 0)))->Wiimote_IsWMPConnected() != 0 &&
            ((RS2_Input_Wiimote_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)K[0], 0, 0)))->Wiimote_IsNunchukConnected() != 0) {
            stk.w[0] = 1;
            return 1;
        } else {
            stk.w[0] = -1;
            return 1;
        }
    }
    if (stk.w[2] == 0x5d6abd46) {
        UNIV_L(0x13d40) = 1;
        if (((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)inp))->InputManager_IsStable() != 0) {
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)inp))->InputManager_StartWMPCalibration();
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)inp))->InputManager_PushContext(0);
            stk.w[0] = 1;
            return 1;
        } else {
            stk.w[0] = -1;
            return 1;
        }
    }
    if (stk.w[2] == 0x0df0a8b9) {
        if (UNIV_F(0x13d44) <= 0.0f) {
            stk.w[0] = -1;
            return 1;
        } else {
            stk.w[0] = 1;
            return 1;
        }
    }
    if (stk.w[2] == 0x557fdf67) {
        if (((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)inp))->InputManager_IsWMPCalibrationDone() != 0) {
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)inp))->InputManager_PopContext(0);
            stk.w[0] = 1;
            UNIV_L(0x13d40) = 0;
            return 1;
        } else {
            stk.w[0] = -1;
            return 1;
        }
    }
    if (stk.w[2] == 0x25eb47b3) {
        if (((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)inp))->InputManager_IsWMPCalibrationInProgress() != 0) {
            stk.w[0] = 1;
            return 1;
        } else {
            DBG_TraceString_C(m_scr, 0, (char*)"no calibration in progress\n");
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)inp))->InputManager_PopContext(0);
            stk.w[0] = -1;
            return 1;
        }
    }

C2b:
    if (stk.w[2] == 0x9288a1a3) {
        if (((RS2_SaveManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)K[8], 0, 0)))->SaveManager_SaveFinished() != 0) {
            stk.w[0] = 1;
            switch (IV_L(0x24)) {
            case 2:
            IV_L(0x24) = 0;
            UNIV_L(0x13db8) = 0;
            UNIV_L(0x13d8c) = 0;
            UNIV_L(0x13df8) = 0;
            ((RS2_LoadingManager_libs*)NATIVE(0x13e88))->RS2_LoadingManager_CancelCurrentLoad(1, 0);
            UNIV_L(0x138f8) = 0;
            Global_UnPause(m_scr, *(object*)&m_obj, 1, 1);
            Global_TipDisplay(m_scr, *(object*)&m_obj, UNIV_L(0x13cf8), -1, 0);
            Menu_PopAllMagmaContexts();
                break;
            case 3:
            case 5:
            IV_L(0x24) = 0;
            Universe_Copy_Raw2Map(m_scr, *(object*)&m_obj, 1);
            Universe_Copy_Raw2Save(m_scr, *(object*)&m_obj, 0);
            Universe_Copy_Raw2Chkp(m_scr, *(object*)&m_obj, 0);
            UNIV_L(0x13db8) = 0;
            UNIV_L(0x13d8c) = 0;
            UNIV_L(0x13df8) = 0;
            UNIV_L(0x13c78) = 1;
            ((RS2_LoadingManager_libs*)NATIVE(0x13e88))->RS2_LoadingManager_CancelCurrentLoad(1, 0);
            UNIV_L(0x138f8) = 0;
            Global_UnPause(m_scr, *(object*)&m_obj, 1, 1);
            Global_TipDisplay(m_scr, *(object*)&m_obj, UNIV_L(0x13cf8), -1, 0);
            Menu_PopAllMagmaContexts();
                break;
            case 4:
            IV_L(0x24) = 0;
            UNIV_L(0x138f8) = 0;
            Universe_ChapterLaunch(m_scr, *(object*)&m_obj, IV_L(0x28));
            Global_UnPause(m_scr, *(object*)&m_obj, 1, 1);
            if (Global_HasLoadingVideo(m_scr, *(object*)&m_obj, UNIV_L(0x13cf8)) != 0) {
                break;
            }
            Global_TipDisplay(m_scr, *(object*)&m_obj, UNIV_L(0x13cf8), -1, 0);
                break;
            }
        } else {
            stk.w[0] = -1;
        }
        goto L887C;
    }
    if (stk.w[2] == 0xa038eb72) {
        if (UNIV_L(0x13924) != 0) {
            stk.w[0] = 1;
        } else {
            stk.w[0] = -1;
        }
        goto L887C;
    }
    if (stk.w[2] == 0x44bceedc) {
        if (UNIV_L(0x13924) == 1) {
            stk.w[0] = 1;
        } else {
            stk.w[0] = -1;
        }
        goto L887C;
    }
    if (stk.w[2] == 0xd50f4f0e) {
        if (UNIV_L(0x13924) == 2) {
            stk.w[0] = 1;
        } else {
            stk.w[0] = -1;
        }
        goto L887C;
    }
    if (stk.w[2] == 0xf3313ece) {
        if (UNIV_L(0x13924) == 3) {
            stk.w[0] = 1;
        } else {
            stk.w[0] = -1;
        }
        goto L887C;
    }
    if (stk.w[2] == 0x728af937) {
        if (UNIV_L(0x1391c) != 0) {
            stk.w[0] = 1;
        } else {
            stk.w[0] = -1;
        }
        goto L887C;
    }
    if (stk.w[2] == 0x598839ad) {
        if (Global_IsSaveEnabled(m_scr, *(object*)&m_obj) != 0) {
            stk.w[0] = -1;
        } else {
            stk.w[0] = 1;
        }
        goto L887C;
    }
    if (stk.w[2] == 0xbaeb46e9) {
        if (IV_L(0x158) > 0) {
            if (UNIV_L(0x1391c) != 0) {
                stk.w[0] = 1;
                goto L887C;
            }
        }
        stk.w[0] = -1;
        goto L887C;
    }
    goto L887C;

C6:
    if (stk.w[2] == 0x9bb86ba2) {
        stk.w[0] = ((RS2_PlayerController_libs*)NATIVE(0x13e70))->PC_GetCameraSensibility() + 1;
        goto L887C;
    }
    if (stk.w[2] == 0x0f4ed0ad) {
        stk.w[0] = ((RS2_PlayerController_libs*)NATIVE(0x13e70))->PC_Get3CMode() + 1;
        goto L887C;
    }
    if (stk.w[2] == 0x531adca0) {
        stk.w[0] = 3 - ((RS2_InputManager_libs*)NATIVE(0x13e78))->InputManager_GetSlashWMPMode();
        goto L887C;
    }
    if (stk.w[2] == 0xd79bd8d2) {
        stk.w[0] = 4 - UNIV_L(0x30);
        goto L887C;
    }
    if (stk.w[2] == 0x94ba9949) {
        stk.w[0] = Universe_ChapterLifeRankCompute(m_scr, *(object*)&m_obj);
        goto L887C;
    }
    if (stk.w[2] == 0xe3fbd769) {
        stk.w[0] = UNIV_L(0x40) + 1;
        return 1;
    }
    goto L887C;

C4:
    if (stk.w[2] == 0xfeaead7e) {
        Menu_PopAllMagmaContexts();
        if (stk.w[3] == 0x3e7) {
            UNIV_L(0x13db8) = 0;
            UNIV_L(0x13d8c) = 0;
            UNIV_L(0x13df8) = 0;
            ((RS2_LoadingManager_libs*)NATIVE(0x13e88))->RS2_LoadingManager_CancelCurrentLoad(1, 0);
        } else {
            UNIV_L(0x13db8) = stk.w[3];
            UNIV_L(0x13d8c) = stk.w[3];
            UNIV_L(0x13df8) = stk.w[3];
            ((RS2_LoadingManager_libs*)NATIVE(0x13e88))->RS2_LoadingManager_CancelCurrentLoad(1, 0);
        }
        Universe_Copy_Raw2Chkp(m_scr, *(object*)&m_obj, 1);
        Global_UnPause(m_scr, *(object*)&m_obj, 1, 1);
        Global_TipDisplay(m_scr, *(object*)&m_obj, UNIV_L(0x13cf8), -1, 0);
        stk.w[0] = 1;
        goto L8650;
    }
    if (stk.w[2] == 0x55bcf632) {
        IV_L(0x24) = 3;
        ((RS2_SaveManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)K[8], 0, 0)))->SaveManager_Load();
        goto L8650;
    }
    if (stk.w[2] == 0xb9c982c8) {
        IV_L(0x24) = 2;
        ((RS2_SaveManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)K[8], 0, 0)))->SaveManager_Load();
        goto L8650;
    }
    if (stk.w[2] == 0x1df8b243) {
        IV_L(0x24) = 4;
        IV_L(0x28) = UNIV_L(0x1391c);
        UNIV_L(0x1391c) = 0;
        ((RS2_SaveManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)K[8], 0, 0)))->SaveManager_Load();
        goto L8650;
    }
    if (stk.w[2] == 0x9bb4ac7b) {
        IV_L(0x24) = 5;
        goto L8650;
    }
    if (stk.w[2] == 0x5c7ddbaa) {
        if (UNIV_L(0x13930) != 0) {
            if (UNIV_L(0x1391c) == 7) {
                UNIV_L(0x13d20) = 1;
                ((RS2_WiideoMgr_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)K[2], 0, 0)))->WiideoMgr_StartSpecificWiideo(0, 0xf, 0, 0, 0);
                ((RS2_WiideoMgr_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)K[2], 0, 0)))->WiideoMgr_SetEndingTrigger(ObjFromHandle(SCR_ObjByKeyTryGet_C(0x2d30d3ad)));
                UNIV_L(0x13ce0) = 0;
            } else {
                UNIV_L(0x13c58) = 0x4d311833;
                Universe_PlayVideo(m_scr, *(object*)&m_obj, 1, 0);
                UNIV_L(0x13ce0) = 1;
            }
            UNIV_L(0x13c74) = 1;
            UNIV_L(0x1391c) = 0;
            UNIV_L(0x13924) = -1;
            UNIV_L(0x13920) = 0;
            UNIV_L(0xea74) = 0;
            UNIV_L(0x1392c) = 0;
            UNIV_L(0x13928) = 0;
            UNIV_L(0x13930) = 0;
            Universe_AskForSave(m_scr, *(object*)&m_obj, 0);
        } else {
            if (UNIV_L(0x1391c) != -1) {
                UNIV_L(0x1391c) = 0;
                UNIV_L(0x13924) = -1;
                UNIV_L(0x13920) = 0;
                UNIV_L(0xea74) = 0;
                UNIV_L(0x1392c) = 0;
                UNIV_L(0x13928) = 0;
                UNIV_L(0x13930) = 0;
            }
            UNIV_L(0x13c58) = 0x4d311833;
            UNIV_L(0x13ce0) = 1;
            UNIV_L(0x13c74) = 1;
        }
        stk.w[0] = 1;
        goto L8650;
    }
    if (stk.w[2] == 0x3f3fd532) {
        if (IV_L(0x2c) != 0) {
            goto L8650;
        }
        Menu_PopMagmaContext(2);
        ((RS2_InputManager_libs*)NATIVE(0x13e78))->InputManager_PopContext(2);
        ((RS2_PlayerController_libs*)NATIVE(0x13e70))->PC_SetMenuCursor(IV_L(0x6c));
        ((RS2_InputManager_libs*)NATIVE(0x13e78))->InputManager_UseMenuSettings(0);
        if (IV_L(0x70) == 2) {
            SCR_TrackChange_C(1, (SCR_tt_Function_*)K[3]);
        } else {
            SCR_TrackChange_C(1, (SCR_tt_Function_*)K[6]);
        }
        IV_L(0x20) = 0;
        stk.w[0] = 1;
        goto L8650;
    }
    if (stk.w[2] == IV_L(0x64)) {
        ((RS2_PlayerController_libs*)NATIVE(0x13e70))->PC_SetCameraSensibility(stk.w[3] - 1);
        IV_L(0xb4) = 1;
        stk.w[0] = 1;
        goto L8650;
    }
    if (stk.w[2] == 0xc596470e) {
        SCR_TrackChange_C(1, (SCR_tt_Function_*)K[1]);
        stk.w[0] = 1;
        goto L8650;
    }
    if (stk.w[2] == IV_L(0x68)) {
        ((RS2_PlayerController_libs*)NATIVE(0x13e70))->PC_Set3CMode(stk.w[3] - 1);
        IV_L(0xb0) = 1;
        stk.w[0] = 1;
        goto L8650;
    }
    if (stk.w[2] == 0xaeed38e6) {
        Menu_SaveOption();
        goto L8650;
    }
    if (stk.w[2] == 0x531adca0) {
        ((RS2_InputManager_libs*)NATIVE(0x13e78))->InputManager_SetSlashWMPMode(3 - stk.w[3]);
        IV_L(0xbc) = 1;
        goto L8650;
    }
    if (stk.w[2] == 0xe3fbd769) {
        mdf = OBJ_MDFGet_C((OBJ*)K[7], 0, 0);
        IV_L(0xc0) = 1;
        ((RS2_Dialog_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Dialog_EnableSubtitles((stk.w[3] - 2) != 0);
        stk.w[0] = 1;
        goto L8650;
    }
    if (stk.w[2] == 0x7e4f44fd) {
        if (IV_L(0x158) > 0 && UNIV_L(0x1391c) != 0) {
            goto L8624;
        }
        stk2.w[1] = IV_L(0x14c);
        stk2.w[3] = IV_L(0x150);
        stk2.w[2] = IV_L(0x154);
        TExec_PreLoadGroupWithStartPoint(m_scr, *(object*)&m_obj, stk2);
L8624:
        if (IV_L(0x158) > 0) {
            stk2.w[0] = IV_L(0x158);
            ((RS2_Pawn_Player_libs*)NATIVE(0x13e6c))->Texec_PlayerChapterAchieve(stk2);
        }
        goto L8650;
    }
    goto L8650;

L8650:
    if (IV_L(0x4) == 0) {
        goto L887C;
    }
    if (stk.w[2] != 0x71c126fb) {
        goto L887C;
    }
    if (stk.w[3] == 1) {
        IV_L(0x30) = 1;
        UNIV_F(0x13d44) = 7.0f;
    } else {
        IV_L(0x30) = 0;
    }
    goto L887C;

C8:
    if (stk.w[2] == 0x2bad2b21) {
        SND_Play_C((SNK*)IV_L(0x60), stk.w[3], (OBJ*)SCR_ObjMe_C(), 0);
        stk.w[0] = 1;
        goto L887C;
    }
    goto L887C;

C5:
    if (stk.w[2] == 0x89925f18) {
        stk.w[0] = IV_L(0x38);
        return 1;
    }
    if (stk.w[2] == 0x16768288) {
        Universe_BackupCheckPointInfos(m_scr, *(object*)&m_obj, 1);
        stk.w[0] = SCR_wstring2int_C(Global_GetMoneyName(m_scr, *(object*)&m_obj, UNIV_L(0x13920)));
        return 1;
    }
    if (stk.w[2] == 0xbf5c0628) {
        stk.w[0] = SCR_wstring2int_C(Global_GetNumberName(m_scr, *(object*)&m_obj, Universe_ChapterScoreCompute(m_scr, *(object*)&m_obj, UNIV_L(0x13920))));
        return 1;
    }
    if (stk.w[2] == 0x508e98b4) {
        stk.w[0] = SCR_wstring2int_C(Global_GetMoneyName(m_scr, *(object*)&m_obj, UNIV_L(0x13928)));
        return 1;
    }

C7:
    if (stk.w[2] == 0x31cd309e) {
        if (UNIV_L(0x13d3c) != 0) {
            stk.w[0] = -1;
            return 1;
        } else {
            stk.w[0] = 1;
            return 1;
        }
    }
    goto L887C;

L887C:
    if (IV_L(0x78) != 0) {
        return ((RS2_SafePlaceMissionBoard_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)IV_L(0x78), 0, 0)))->SafePlaceMissionBoard_MagmaCallBack(stk);
    }
    if (IV_L(0x80) != 0) {
        return ((NativeMagmaCallBack_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)IV_L(0x80), 0, 0)))->vf50(stk);
    }
    return 0;
}

long RS2_Menu_libs::TRIGGER_Menu_CB_Magma(void* self, ViD_tt_Stock_& s) { return ((RS2_Menu_libs*)self)->Menu_CB_Magma(s); }

long RS2_Menu_libs::TExec_PlayQTE_ToggleRodeo(ViD_tt_Stock_& s) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)&s != 0) {
        Menu_ForceCustomSensibilitiesQuit();
        ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e78)))->InputManager_PushContext(0xb);
        Menu_PushMagmaContext(4);
        MGM_PushPageFromID_C(0x99d2ef65, 0, 0x2d);
        UNIV_L(0x13d3c) = 1;
    } else {
        ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e78)))->InputManager_PopContext(0xb);
        Menu_PopMagmaContext(4);
        UNIV_L(0x13d3c) = 0;
    }
    return 0;
}

long RS2_Menu_libs::TExec_PlayQTE_SetRodeoFrame(ViD_tt_Stock_& s) {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x99d2ef65, 0x4d, 0, *(long*)&s, 0);
    return 0;
}

long RS2_Menu_libs::TExec_ShowHUD(ViD_tt_Stock_& s) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)&s != 0) {
        Menu_PushMagmaContext(0);
    } else {
        Menu_PopMagmaContext(0);
    }
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e84)))->Hud_Enable(*(long*)&s);
    return 0;
}

long RS2_Menu_libs::TExec_ShowScreen(ViD_tt_Stock_& s) {
    SCR2CPP_Context ctx(m_scr);
    switch (*(long*)&s) {
    case 0:
        IV_L(0x40) = 5;
        SCR_TrackChange_C(1, lbl_1_bss_B2C);
        break;
    case 1:
        IV_L(0x40) = 4;
        SCR_TrackChange_C(1, lbl_1_bss_B2C);
        break;
    }
    return 0;
}

long RS2_Menu_libs::TExec_ShowPauseMenu(ViD_tt_Stock_& s) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)&s == 0) {
        IV_L(0x1c) = 0;
    } else {
        IV_L(0x1c) = 1;
    }
    return 0;
}

long RS2_Menu_libs::TExec_LeaveMapRequest(ViD_tt_Stock_& s) {
    SCR2CPP_Context ctx(m_scr);
    long* w = (long*)&s;
    IV_L(0x14c) = w[1];
    IV_L(0x150) = w[3];
    IV_L(0x154) = w[2];
    IV_L(0x158) = w[0];
    IV_L(0x40) = 9;
    SCR_TrackChange_C(1, lbl_1_bss_B2C);
    ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e78)))->InputManager_PushContext(2);
    Global_Pause(m_scr, *(object*)&m_obj, 1, 1);
    return 0;
}

// NONMATCHING: 99.8% only the pooled string base label differs (target addresses lbl_1_rodata_A9C0, a named
// static array instead gets a different register/schedule: 95-96.6%)
long RS2_Menu_libs::Menu_FirstInit(ViD_tt_Stock_& stk) {
    const char* sb = SB_A9C0;
    SCR2CPP_Context ctx(m_scr);
    void* o28 = OBJ_MDFGet_C(lbl_1_bss_B28, 0, 0);
    *(void**)((char*)SCR_go_GetUniverseInit() + 0x13e80) = o28;
    IV_L(0x1c) = 1;
    IV_L(0x60) = (long)OBJ_MDFGet_C(m_obj, 0x16, 0);
    IV_L(0x64) = MGM_GetObjectIDFromString_C((char*)sb + 0x2c);
    IV_L(0x68) = MGM_GetObjectIDFromString_C((char*)sb + 0x38);
    MGM_BindMagmaBoutonToJoystick_C(2, 0);
    MGM_BindMagmaBoutonToJoystick_C(4, 0);
    IV_L(0x88) = 0x5f0b196f;
    IV_L(0x8c) = 0xc60248d5;
    IV_L(0x90) = 0x2f61ede0;
    IV_L(0x94) = 0x5866dd76;
    IV_L(0x98) = 0xb1057843;
    IV_L(0x9c) = 0x26d7a1cb;
    IV_L(0xa0) = 0xc16f8ccc;
    IV_L(0xa4) = 0xb668bc5a;
    SCR_tt_Signal_ sig;
    ((void (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, (char*)sb + 0x44, &RS2_Menu_libs::TRIGGER_Menu_CB_Magma);
    SCR_CBGlobalAdd_C(m_scr, 1, 0x19ffff, &sig);
    IV_L(0x0) = 0;
    IV_L(0x10) = 1;
    IV_L(0x14) = 1;
    MGM_SetActiveController_C(0, 1);
    MGM_SetIntProperty_C(0x1bebcc38, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x1bebcc38, 0x4e, 0, 0, 0);
    MGM_SetIntProperty_C(0x54e6f830, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x54e6f830, 0x4e, 0, 0, 0);
    MGM_SetActiveController_C(0, 1);
    IV_L(0x2c) = 0;
    return 0;
}

long RS2_Menu_libs::TRIGGER_Menu_FirstInit(void* self, ViD_tt_Stock_& s) { return ((RS2_Menu_libs*)self)->Menu_FirstInit(s); }



long RS2_Menu_libs::TRIGGER_TExec_PlayQTE_ToggleRodeo(void* self, ViD_tt_Stock_& s) { return ((RS2_Menu_libs*)self)->TExec_PlayQTE_ToggleRodeo(s); }
long RS2_Menu_libs::TRIGGER_TExec_PlayQTE_SetRodeoFrame(void* self, ViD_tt_Stock_& s) { return ((RS2_Menu_libs*)self)->TExec_PlayQTE_SetRodeoFrame(s); }
long RS2_Menu_libs::TRIGGER_TExec_ShowHUD(void* self, ViD_tt_Stock_& s) { return ((RS2_Menu_libs*)self)->TExec_ShowHUD(s); }
long RS2_Menu_libs::TRIGGER_TExec_ShowScreen(void* self, ViD_tt_Stock_& s) { return ((RS2_Menu_libs*)self)->TExec_ShowScreen(s); }
long RS2_Menu_libs::TRIGGER_TExec_ShowPauseMenu(void* self, ViD_tt_Stock_& s) { return ((RS2_Menu_libs*)self)->TExec_ShowPauseMenu(s); }
long RS2_Menu_libs::TRIGGER_TExec_LeaveMapRequest(void* self, ViD_tt_Stock_& s) { return ((RS2_Menu_libs*)self)->TExec_LeaveMapRequest(s); }

#pragma push
#pragma opt_propagation off
#pragma dont_inline on
void RS2_Menu_libs::Menu_Callbacks_StaticInit() {
    unsigned long* p = lbl_1_bss_B18;
    p[8] = LOA_pt_KeySearchRealAddress(0x4d317880, 0);
    p[7] = LOA_pt_KeySearchRealAddress(0x113085cd, 0);
    p[6] = LOA_pt_KeySearchRealAddress(0x0f3035ff, 0);
    p[5] = LOA_pt_KeySearchRealAddress(0x0f30360c, 0);
    p[4] = LOA_pt_KeySearchRealAddress(0x0f303612, 0);
    p[3] = LOA_pt_KeySearchRealAddress(0x6b300d3a, 0);
    p[2] = LOA_pt_KeySearchRealAddress(0x4d315097, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x6b300e7c, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x1000019b, 0);
}
#pragma dont_inline off
#pragma pop

#pragma dont_inline on
long RS2_Menu_libs::Menu_Callbacks_Init(SCR*) {
    return 0;
}
#pragma dont_inline off

void RS2_Menu_libs::RS2_Menu_Player_QuestBriefingPlay() {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(lbl_1_bss_B40, 0, 0);
    long txg = ((RS2_QuestManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e94)))->QuestManager_TxgBriefing(IV_L(0xcc));
    IV_L(0xd4) = 1;
    void* owner = MDF_OwnerGet_C((MDF*)UNIV_P(0x13e6c));
    ((RS2_Dialog_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Dialog_Functions_Start(txg, 0.0f, object(), *(object*)&owner, 1);
}

void RS2_Menu_libs::RS2_Menu_Player_QuestBriefingStop() {
    SCR2CPP_Context ctx(m_scr);
    void* p = OBJ_MDFGet_C(lbl_1_bss_B40, 0, 0);
    ((RS2_Dialog_libs*)SCR_go_GetNativeObject((SCR*)p))->Dialog_Functions_Stop();
    IV_L(0xd4) = 0;
}

void RS2_Menu_libs::RS2_Menu_Player_SetCurMissionSelected(long l) {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0xcc) = l;
}

void RS2_Menu_libs::RS2_Menu_Player_SetCurMissionRollOver(long l) {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0xc8) = l;
}

long RS2_Menu_libs::RS2_Menu_Player_CheckMissionState(long l) {
    SCR2CPP_Context ctx(m_scr);
    if (l >= 0) {
        long st = ((RS2_QuestManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e94)))->QuestManager_GetQuestState(l);
        if (st > 3) {
            return 1;
        }
    }
    return -1;
}

long RS2_Menu_libs::RS2_Menu_Player_GetMissionID(long l) {
    SCR2CPP_Context ctx(m_scr);
    if (!((unsigned long)(l - 1) > 0x12)) {
        return l;
    }
    return -1;
}

static char lbl_1_rodata_AA18[] = "/";
static char lbl_1_rodata_AA1C[] = " ";
long RS2_Menu_libs::RS2_Menu_Player_MagmaCallBack(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long* w = (long*)&stk;
    switch (w[1]) {
    case 2:
        if (w[2] == 0x2ed4494c) {
            long nt = QMGR->QuestManager_IsNewTier();
            if (w[3] == QMGR->QuestManager_GetCurrentTier() + QMGR->QuestManager_GetTierOffset() + 1 && nt != 0) {
                QMGR->QuestManager_ValidNewUnlockTier();
                w[0] = 1;
            } else {
                w[0] = -1;
            }
        }
        else if (w[2] == 0xadbf63a6) {
            if (QMGR->QuestManager_IsNewTier() != 0) {
                w[0] = 1;
            } else {
                w[0] = -1;
            }
        }
        else if (w[2] == 0x3f51516c) {
            long nt = QMGR->QuestManager_IsNewTier();
            long cur = QMGR->QuestManager_GetCurrentTier();
            long r28 = cur + 1;
            if (nt != 0) {
                IV_L(0xd0) = QMGR->QuestManager_GetTierNbQuest(r28);
                IV_L(0xc4) = r28 + QMGR->QuestManager_GetTierOffset();
                long to = QMGR->QuestManager_GetTierOffset();
                long mp = QMGR->QuestManager_GetQuestMenuPlayerFromSlot(r28 + to);
                RS2_Menu_Player_SetCurMissionSelected(mp);
                w[0] = 1;
            } else {
                w[0] = -1;
            }
        }
        else if (w[2] == 0xd77eb41c) {
            w[0] = -1;
        }
        else if (w[2] == 0xf0de2384) {
            IV_L(0xd0) -= 1;
            if (IV_L(0xd0) > 0) {
                w[0] = 1;
            } else {
                w[0] = -1;
            }
        }
        else if (w[2] == 0x3ba41940) {
            if (QMGR->QuestManager_GetMaxTier() > 0 && QMGR->QuestManager_GetQuestType(IV_L(0xcc)) == 1) {
                w[0] = 1;
            } else {
                w[0] = -1;
            }
        }
        break;
    case 6:
        if (w[2] == 0xf16f9d32) {
            if (w[3] <= 0) {
                w[0] = QMGR->QuestManager_GetQuestRelatedSafeplace(IV_L(0xcc)) + 1;
            } else {
                long p = QMGR->QuestManager_GetQuestMenuPlayerFromSlot(w[3]);
                w[0] = QMGR->QuestManager_GetQuestRelatedSafeplace(p) + 1;
            }
        }
        else if (w[2] == 0x076dfcf3) {
            if (w[3] <= 0) {
                w[0] = QMGR->QuestManager_GetQuestState(IV_L(0xcc));
            } else {
                long p = QMGR->QuestManager_GetQuestMenuPlayerFromSlot(w[3]);
                w[0] = QMGR->QuestManager_GetQuestState(p);
            }
        }
        break;
    case 4:
        if (w[2] == 0x66760342) {
            RS2_Menu_Player_SetCurMissionSelected(QMGR->QuestManager_GetQuestMenuPlayerFromSlot(w[3]));
        }
        else if (w[2] == 0xbe3ae064) {
            RS2_Menu_Player_SetCurMissionRollOver(QMGR->QuestManager_GetQuestMenuPlayerFromSlot(w[3]));
        }
        else if (w[2] == 0x7f077737) {
            RS2_Menu_Player_SetCurMissionRollOver(-1);
        }
        else if (w[2] == 0x58224f7a) {
            IV_L(0xc4) += 6;
            RS2_Menu_Player_SetCurMissionSelected(QMGR->QuestManager_GetQuestMenuPlayerFromSlot(IV_L(0xc4)));
        }
        else if (w[2] == 0x1352faba) {
            RS2_Menu_Player_QuestBriefingPlay();
        }
        else if (w[2] == 0xf48d32b6) {
            if (IV_L(0x40) == 1) {
                if (IV_L(0xd4) != 0) {
                    RS2_Menu_Player_QuestBriefingStop();
                }
            }
        }
        break;
    case 5:
        if (w[2] == 0xdf9aaec6) {
            w[0] = QMGR->QuestManager_CurObjective();
        }
        else if (w[2] == 0xdfa9e202) {
            w[0] = QMGR->QuestManager_GetCurObjectiveCount();
        }
        else if (w[2] == 0xaa5b2a5e) {
            w[0] = QMGR->QuestManager_GetCurObjectiveMaxCount();
        }
        else if (w[2] == 0x5039c310) {
            if (QMGR->QuestManager_IsCurObjectiveCount() != 0) {
                w[0] = SCR_wstring2int_C(SCR_string2wstring_C(lbl_1_rodata_AA18));
            } else {
                w[0] = SCR_wstring2int_C(SCR_string2wstring_C(lbl_1_rodata_AA1C));
            }
        }
        else if (w[2] == 0x5cdf51e3) {
            w[0] = QMGR->QuestManager_QuestUpdate(IV_L(0xcc));
        }
        else if (w[2] == 0xae025477) {
            w[0] = QMGR->QuestManager_GetQuestUpdateCount(IV_L(0xcc));
        }
        else if (w[2] == 0x3b290d15) {
            w[0] = QMGR->QuestManager_GetQuestUpdateMaxCount(IV_L(0xcc));
        }
        else if (w[2] == 0x19c68c79) {
            if (QMGR->QuestManager_IsQuestUpdateCount(IV_L(0xcc)) != 0) {
                w[0] = SCR_wstring2int_C(SCR_string2wstring_C(lbl_1_rodata_AA18));
            } else {
                w[0] = SCR_wstring2int_C(SCR_string2wstring_C(lbl_1_rodata_AA1C));
            }
        }
        else if (w[2] == 0x9a402085) {
            w[0] = QMGR->QuestManager_QuestName(IV_L(0xcc));
        }
        else if (w[2] == 0x7d0e4964) {
            w[0] = QMGR->QuestManager_QuestDesc(IV_L(0xcc));
        }
        else if (w[2] == 0x32bcebbc) {
            w[0] = QMGR->QuestManager_QuestReward(IV_L(0xcc));
        }
        break;
    case 7:
        if (w[2] == 0x70f8f775) {
            long p = QMGR->QuestManager_GetQuestMenuPlayerFromSlot(w[3]);
            w[0] = RS2_Menu_Player_CheckMissionState(p);
        }
        break;
    }
    return 1;
}

#pragma dont_inline on
void RS2_Menu_libs::RS2_Menu_Player_StaticInit() {
    lbl_1_bss_B40 = (OBJ*)LOA_pt_KeySearchRealAddress(0x113085cd, 0);
}
#pragma dont_inline off

#pragma dont_inline on
long RS2_Menu_libs::RS2_Menu_Player_Init(SCR*) {
    return 0;
}
#pragma dont_inline off

long RS2_Menu_libs::RS2_Menu_Moves_HMID_MagmaToPC(long l) {
    SCR2CPP_Context ctx(m_scr);
    switch (l) {
    case 1: return 1;
    case 2: return 0;
    case 3: return 4;
    case 5: return 5;
    case 4: return 7;
    case 6: return 2;
    case 7: return 3;
    case 8: return 6;
    default: return -1;
    }
}

long RS2_Menu_libs::RS2_Menu_Moves_PWRID_MagmaToPC(long l) {
    SCR2CPP_Context ctx(m_scr);
    switch (l) {
    case 2: return 0;
    case 1: return 1;
    case 3: return 2;
    case 4: return 3;
    case 5: return 4;
    default: return -1;
    }
}

long RS2_Menu_libs::RS2_Menu_Moves_GetPowerRewad(long l) {
    SCR2CPP_Context ctx(m_scr);
    switch (l) {
    case 2: return 0xb;
    case 1: return 0xa;
    case 3: return 0xc;
    case 4: return 0xe;
    case 5: return 0xd;
    default: return -1;
    }
}

class RS2_ShopManager_libs {
public:
    long RS2_ShopManager_GetRewardNameToInt(long, long);
    long RS2_ShopManager_GetRewardDescToInt(long, long);
};
struct TXT_tt_TextEval_;
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_*);
long SCR_wstring2int_C(unsigned short*);

long RS2_Menu_libs::RS2_Menu_Moves_MagmaCallBack(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long* w = (long*)&stk;
    switch (w[1]) {
    case 4:
        if (w[2] == 0x85820abe) {
            IV_L(0xd8) = 0;
            IV_L(0xdc) = 1;
            IV_L(0xe0) = w[3] - 1;
        } else if (w[2] == 0x2654a832) {
            IV_L(0xd8) = 1;
            IV_L(0xdc) = 0;
            IV_L(0xe0) = w[3];
        }
        break;
    case 5:
        if (w[2] == 0xd5487359) {
            if (w[3] <= 0) {
                if (IV_L(0xdc) != 0) {
                    w[0] = ((RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e98)))->RS2_ShopManager_GetRewardNameToInt(IV_L(0xe0) + 0x16, 0);
                }
                if (IV_L(0xd8) != 0) {
                    w[0] = ((RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e98)))->RS2_ShopManager_GetRewardNameToInt(RS2_Menu_Moves_GetPowerRewad(IV_L(0xe0)), 0);
                }
            } else {
                if (IV_L(0xdc) != 0) {
                    w[0] = ((RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e98)))->RS2_ShopManager_GetRewardNameToInt(w[3] + 0x15, 0);
                }
                if (IV_L(0xd8) != 0) {
                    w[0] = ((RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e98)))->RS2_ShopManager_GetRewardNameToInt(RS2_Menu_Moves_GetPowerRewad(w[3]), 0);
                }
            }
        } else if (w[2] == 0x14818a6f) {
            if (IV_L(0xdc) != 0) {
                w[0] = ((RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e98)))->RS2_ShopManager_GetRewardDescToInt(IV_L(0xe0) + 0x16, 0);
            }
            if (IV_L(0xd8) != 0) {
                w[0] = ((RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e98)))->RS2_ShopManager_GetRewardDescToInt(RS2_Menu_Moves_GetPowerRewad(IV_L(0xe0)), 0);
            }
        } else if (w[2] == 0x18193577) {
            if (IV_L(0xdc) != 0) {
                w[0] = SCR_wstring2int_C(TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xe4 + IV_L(0xe0) * 8)));
            }
            if (IV_L(0xd8) != 0) {
                w[0] = SCR_wstring2int_C(TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x124 + (IV_L(0xe0) - 1) * 8)));
            }
        }
        break;
    case 7:
        if (w[2] == 0xf3bd3e58) {
            if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e6c)))->PawnPlr_IsHiddenMoveActivated(RS2_Menu_Moves_HMID_MagmaToPC(w[3])) != 0) {
                w[0] = 1;
            } else {
                w[0] = -1;
            }
        } else if (w[2] == 0xb1b43229) {
            if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)UNIV_P(0x13e6c)))->PawnPlr_IsSpecialPowerActivated(RS2_Menu_Moves_PWRID_MagmaToPC(w[3])) != 0) {
                w[0] = 1;
            } else {
                w[0] = -1;
            }
        }
        break;
    }
    return 1;
}

#pragma dont_inline on
void RS2_Menu_libs::RS2_Menu_Moves_StaticInit() {
}
#pragma dont_inline off

#pragma dont_inline on
long RS2_Menu_libs::RS2_Menu_Moves_Init(SCR*) {
    return 0;
}
#pragma dont_inline off

RS2_Menu_libs::RS2_Menu_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_Menu_libs::~RS2_Menu_libs() {}

void RS2_Menu_libs::StaticInit() {
    RS2_Menu_libs::Menu_Functions_StaticInit();
    RS2_Menu_libs::Menu_Public_StaticInit();
    RS2_Menu_libs::Menu_Callbacks_StaticInit();
    RS2_Menu_libs::RS2_Menu_Player_StaticInit();
    RS2_Menu_libs::RS2_Menu_Moves_StaticInit();
}

void RS2_Menu_libs::Init(SCR* scr) {
    m_functionsVar = Menu_Functions_Init(scr);
    m_publicVar = Menu_Public_Init(scr);
    m_callbacksVar = Menu_Callbacks_Init(scr);
    m_playerVar = RS2_Menu_Player_Init(scr);
    m_movesVar = RS2_Menu_Moves_Init(scr);
}

