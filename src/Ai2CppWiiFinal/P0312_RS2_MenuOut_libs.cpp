#pragma pool_data on
#pragma merge_float_consts on
#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct SNK;
struct SCR_tt_Function_;
long SCR_ObjMe_C();
void SND_Play_C(SNK* snk, long id, OBJ* o, long flags);
void SND_Stop_C(SNK* snk, long id, OBJ* o, long flags);
void IO_JoystickEnableHomeButton_C(long);
void WII_LaunchMPLSMovieAndReset_C();
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void* SCR_go_GetUniverseInit();
long MTH_IntModulo_C(long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);
struct RS2_Pawn_Player_libs { long PawnPlr_GetTypePreOrderInSlot(long slot); void PawnPlr_EraseSlot(long); void PawnPlr_CheckPointPlr(); void PawnPlr_SetOrderWeapon(long); void PawnPlr_SetDifficultyLevel(long); };
#define PLAYER_OBJ() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))
struct MenuOutStatics { unsigned long k0, k4, k8, kC, k10, k14, k18; };
// The unit's statics (pooled): objects at +4/+8/+0x10/+0x14/+0x18 are constructed by its static initializer (fn_1_1D4CD4).
unsigned long lbl_1_bss_AD0;
object lbl_1_bss_AD4;
object lbl_1_bss_AD8;
unsigned long lbl_1_bss_ADC;
object lbl_1_bss_AE0;
object lbl_1_bss_AE4;
object lbl_1_bss_AE8;
#define lbl_1_bss_AD0 (*(MenuOutStatics*)&lbl_1_bss_AD0)
#define lbl_1_bss_AD8 (*(OBJ**)&lbl_1_bss_AD8)
#define lbl_1_bss_AE0 (*(OBJ**)&lbl_1_bss_AE0)
unsigned long LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);

static const unsigned char lbl_1_rodata_A790[0x164] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x31, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x32, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x33, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x34, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x35, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x37, 0x00, 0x5f, 0x00, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x37, 0x00, 0x5f, 0x00, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x37, 0x00, 0x5f, 0x00, 0x43, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x30, 0x00, 0x39, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x31, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x31, 0x00, 0x31, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x61, 0x00, 0x70, 0x00, 0x5f, 0x00, 0x31, 0x00, 0x32, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x00, 0x69, 0x00, 0x5f, 0x00, 0x5a, 0x00, 0x6f, 0x00, 0x6f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x30, 0x30, 0x30, 0x5f, 0x63, 0x72, 0x65, 0x64, 0x69, 0x74, 0x73, 0x00, 0x50, 0x5f, 0x30, 0x5f, 0x49, 0x4e, 0x49, 0x54, 0x00, 0x00, 0x00, 0x00, 0x40, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x6e, 0x6f, 0x20, 0x63, 0x61, 0x6c, 0x69, 0x62, 0x72, 0x61, 0x74, 0x69, 0x6f, 0x6e, 0x20, 0x69, 0x6e, 0x20, 0x70, 0x72, 0x6f, 0x67, 0x72, 0x65, 0x73, 0x73, 0x0a, 0x00};
static const unsigned char rodataA8B4[16] = {0x00, 0x20, 0x00, 0x00, 0x30, 0x30, 0x30, 0x5f, 0x63, 0x72, 0x65, 0x64, 0x69, 0x74, 0x73, 0x00};
struct TXT_tt_TextEval_ { long a; long b; };
void TXT_GetByRank_C(long table, long rank, TXT_tt_TextEval_* out);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_* t);
void SCR_string2unichar_C(long* out, char* s, long n);
void SCR_strappend_s_C(long* out, long n, char* s);
void SCR_strappend_i_C(long* out, long n, long v);
char* SCR_unichar2string_C(long* out);
unsigned short* SCR_string2wstring_C(char* s);
long SCR_wstring2int_C(unsigned short* s);

struct RS2_Menu_libs { void Menu_Enable(long); void Menu_PopMagmaContext(long); };
struct RS2_InputManager_libs { void InputManager_PopContext(long); long InputManager_IsStable(); void InputManager_StartWMPCalibration(); long InputManager_IsWMPCalibrationDone(); long InputManager_IsWMPCalibrationInProgress(); };
struct RS2_LoadingManager_libs { long LoadingManager_CurrentLevelGet(); };
void Universe_ChapterLaunch(SCR* scr, object o, long a);
void MGM_SetTo30fps_C(long);
void OBJ_ControlSet_C(OBJ* o, long a, long b);
void Universe_PlayVideo(SCR* scr, object o, long a, long b);
long Global_HasLoadingVideo(SCR* scr, object o, long a);
unsigned short* Global_GetMoneyName(SCR* scr, object o, long a);
unsigned short* Global_GetNumberName(SCR* scr, object o, long a);
void Global_TipDisplay(SCR* scr, object o, long a, long b, long c);
void Global_Restart(SCR* scr, object o, long a);

struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
void SCR_CBGlobalAdd_C(SCR* scr, long a, long b, SCR_tt_Signal_* sig);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MGM_BindMagmaBoutonToJoystick_C(long a, long b);
void MGM_SetActiveController_C(long a, long b);
void MGM_SetVisibility_C(long a);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
struct RS2_Hud_libs { void Hud_Pause(long); };
struct RS2_PlayerController_libs { void* PC_GetInput(); };
struct RS2_Input_Wiimote_libs { long Wiimote_IsWMPConnected(); long Wiimote_IsNunchukConnected(); };
void Universe_Copy_Raw2Save(SCR* scr, object o, long a);
void Universe_Copy_Raw2Chkp(SCR* scr, object o, long a);
long ViD_IsRetailVersion_C();
void DBG_TraceString_C(SCR* scr, long a, char* s);
struct RS2_SaveManager_libs { void SaveManager_Save(long); void SaveManager_SetSlotSelectedDifficulty(long); long SaveManager_SaveFinished(); };
struct RS2_Dialog_libs { void Dialog_EnableSubtitles(long); };
struct RS2_InputManager2_libs { long InputManager_IsStable(); void InputManager_StartWMPCalibration(); long InputManager_IsWMPCalibrationDone(); long InputManager_IsWMPCalibrationInProgress(); };
struct RS2_Wiimote_libs { long Wiimote_IsWMPConnected(); long Wiimote_IsNunchukConnected(); };
void Univers_FullReinitCheckPointInfos(SCR* scr, object o);
void Global_EnableSave(SCR* scr, object o, long a);
void MGM_PopAll_C(long a);
void MGM_PushPageFromName_C(char* name, long a, long b);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
void SCR_TrackStop_C(long a);
static const char lbl_1_rodata_A8F4[] = "CBMagmaMenuOut";

#define IV(off) (*(long*)((char*)m_initVars + (off)))

class RS2_MenuOut_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_MenuOut_Functions_Init_14;   // 0x14
    // own part ends at 0x18 (virtual Root starts there)
    RS2_MenuOut_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_MenuOut_libs();
    long CBMagmaMenuOut(ViD_tt_Stock_&);
    long MenuOut_CalculateChapterState(long);
    long MenuOut_ChapterSetTextForChapters(long);
    long MenuOut_ChapterSetTextForRewards(long, long);
    long MenuOut_ChapterSetTextForScore(long, long);
    long MenuOut_FirstInit(ViD_tt_Stock_&);
    long MenuOut_Functions_Init(SCR*);
    static void MenuOut_Functions_StaticInit();
    long MenuOut_GetMapName(long);
    long MenuOut_GetNextMaps();
    long MenuOut_GetPrevMaps();
    long MenuOut_IsSaveNeeded();
    long MenuOut_OnPlayMap(long);
    long MenuOut_PlayWiiTutorialVideo();
    void MenuOut_PreOrderAddFigure(long);
    long MenuOut_PreOrderCheckCode();
    void MenuOut_PreOrderRemoveFigure();
    long MenuOut_PreOrderSetTextForCode();
    long MenuOut_PreOrderSetTextForWeapon(long);
    long MenuOut_PreOrderTranslationWeapon(long);
    void MenuOut_PrepareStartMap(long);
    long MenuOut_StartRollingDemo();
    long MenuOut_ToggleSound(long, long);
    static long TRIGGER_CBMagmaMenuOut(void*, ViD_tt_Stock_&);
    static long TRIGGER_MenuOut_FirstInit(void*, ViD_tt_Stock_&);
};

#pragma dont_inline on
long RS2_MenuOut_libs::MenuOut_Functions_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

RS2_MenuOut_libs::RS2_MenuOut_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_MenuOut_Functions_Init_14 = MenuOut_Functions_Init(scr);
}

RS2_MenuOut_libs::~RS2_MenuOut_libs() {}

void RS2_MenuOut_libs::StaticInit() { MenuOut_Functions_StaticInit(); }

void RS2_MenuOut_libs::Init(SCR* scr) {
    m_MenuOut_Functions_Init_14 = MenuOut_Functions_Init(scr);
}

long RS2_MenuOut_libs::MenuOut_GetNextMaps() {
    SCR2CPP_Context ctx(m_scr);
    if (IV(0x4) < 0xc) {
        IV(0x4) = IV(0x4) + 4;
    }
    return 1;
}

long RS2_MenuOut_libs::MenuOut_GetPrevMaps() {
    SCR2CPP_Context ctx(m_scr);
    if (IV(0x4) >= 4) {
        IV(0x4) = IV(0x4) - 4;
    }
    return 1;
}

long RS2_MenuOut_libs::MenuOut_StartRollingDemo() {
    SCR2CPP_Context ctx(m_scr);
    IV(0xf4) = 1;
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_AD0.k0);
    return 1;
}

long RS2_MenuOut_libs::MenuOut_PlayWiiTutorialVideo() {
    SCR2CPP_Context ctx(m_scr);
    IO_JoystickEnableHomeButton_C(0);
    WII_LaunchMPLSMovieAndReset_C();
    return 1;
}

long RS2_MenuOut_libs::MenuOut_IsSaveNeeded() {
    SCR2CPP_Context ctx(m_scr);
    long r = 1;
    long t;
    t = (IV(0x104) != 0 || IV(0x100) != 0);
    if (!t && IV(0x108) == 0) {
        r = 0;
    }
    return r;
}

void RS2_MenuOut_libs::MenuOut_PreOrderRemoveFigure() {
    SCR2CPP_Context ctx(m_scr);
    if (IV(0xc8) == -1) {
        if (IV(0xcc) > 0) {
            IV(0xcc) = IV(0xcc) - 1;
        }
        return;
    }
    IV(0xc8) = IV(0xc8) / 10;
    IV(0xd0) = IV(0xd0) - 1;
    if (IV(0xc8) == 0) {
        IV(0xc8) = -1;
    }
}

void RS2_MenuOut_libs::MenuOut_PreOrderAddFigure(long fig) {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    if (IV(0xd0) + IV(0xcc) >= 8) {
        SCR2CPP_PopContext(ctx);
        return;
    }
    if (IV(0xc8) == -1 && fig == 0) {
        IV(0xcc) = IV(0xcc) + 1;
        SCR2CPP_PopContext(ctx);
        return;
    }
    if (IV(0xc8) == -1) {
        IV(0xc8) = 0;
    }
    IV(0xd0) = IV(0xd0) + 1;
    IV(0xc8) = IV(0xc8) * 10 + fig;
    SCR2CPP_PopContext(ctx);
}

long RS2_MenuOut_libs::MenuOut_ToggleSound(long id, long on) {
    SCR2CPP_Context ctx(m_scr);
    if (on != 0) {
        SND_Play_C(*(SNK**)m_initVars, id, (OBJ*)SCR_ObjMe_C(), 0);
    } else {
        SND_Stop_C(*(SNK**)m_initVars, id, (OBJ*)SCR_ObjMe_C(), 0);
    }
    return 1;
}

long RS2_MenuOut_libs::MenuOut_PreOrderTranslationWeapon(long slot) {
    SCR2CPP_Context ctx(m_scr);
    long t = PLAYER_OBJ()->PawnPlr_GetTypePreOrderInSlot(slot);
    if (t == 0x20) return 1;
    if (t == 0x40) return 2;
    if (t == 0x4) return 3;
    if (t == 0x8) return 4;
    return 0;
}

long RS2_MenuOut_libs::MenuOut_PreOrderCheckCode() {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    long x = IV(0xc8) - 0x57883;
    if (x < 0 || IV(0xcc) > 0) {
        SCR2CPP_PopContext(ctx);
        return 0;
    }
    if (MTH_IntModulo_C(x, 0x527) == 0) {
        SCR2CPP_PopContext(ctx);
        return 0x20;
    }
    if (MTH_IntModulo_C(x, 0x5db) == 0) {
        SCR2CPP_PopContext(ctx);
        return 0x40;
    }
    if (MTH_IntModulo_C(x, 0x655) == 0) {
        SCR2CPP_PopContext(ctx);
        return 4;
    }
    if (MTH_IntModulo_C(x, 0x737) == 0) {
        SCR2CPP_PopContext(ctx);
        return 8;
    }
    SCR2CPP_PopContext(ctx);
    return 0;
}

long RS2_MenuOut_libs::MenuOut_PreOrderSetTextForWeapon(long slot) {
    SCR2CPP_Context ctx(m_scr);
    long t = PLAYER_OBJ()->PawnPlr_GetTypePreOrderInSlot(slot);
    unsigned short* w;
    if (t == 0x20) {
        w = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xd4));
    } else if (t == 0x40) {
        w = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xdc));
    } else if (t == 0x4) {
        w = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xe4));
    } else if (t == 0x8) {
        w = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xec));
    } else {
        w = (unsigned short*)(rodataA8B4);
    }
    return SCR_wstring2int_C(w);
}

// NONMATCHING: 98.8% frame size 0x40 vs 0x30 and base register r30 vs r31
long RS2_MenuOut_libs::MenuOut_PreOrderSetTextForCode() {
    const char* b = (const char*)lbl_1_rodata_A790;
    SCR2CPP_Context ctx(m_scr);
    long p;
    long q;
    SCR_string2unichar_C(&p, (char*)b + 0x110, 3);
    SCR_string2unichar_C(&q, (char*)b + 0x114, 1);
    long i;
    for (i = 0; i < IV(0xcc); ++i) {
        SCR_strappend_s_C(&p, 3, (char*)b + 0x11c);
    }
    if (IV(0xc8) != -1) {
        SCR_strappend_i_C(&p, 3, IV(0xc8));
    }
    for (i = IV(0xcc) + IV(0xd0); i < 0xc; ++i) {
        SCR_strappend_s_C(&p, 3, (char*)b + 0x120);
    }
    return SCR_wstring2int_C(SCR_string2wstring_C(SCR_unichar2string_C(&p)));
}

// NONMATCHING: 94.9% register allocation of the jump-table base and result pointer
long RS2_MenuOut_libs::MenuOut_GetMapName(long id) {
    const char* b = (const char*)lbl_1_rodata_A790;
    SCR2CPP_Context ctx(m_scr);
    IV(0xf8) = 0;
    IV(0xfc) = 0;
    const char* s = b;
    switch (id) {
    case 0: s = b + 0x4; break;
    case 1: s = b + 0x14; break;
    case 2: s = b + 0x24; break;
    case 3: s = b + 0x34; break;
    case 4: s = b + 0x44; break;
    case 5: s = b + 0x54; break;
    case 6: s = b + 0x64; break;
    case 7: s = b + 0x74; break;
    case 8: s = b + 0x88; break;
    case 9: s = b + 0x9c; break;
    case 10: s = b + 0xb0; break;
    case 11: s = b + 0xc0; break;
    case 12: s = b + 0xd0; break;
    case 13: s = b + 0xe0; break;
    case 14: s = b + 0xf0; break;
    case 15: s = b + 0x100; break;
    }
    return SCR_wstring2int_C((unsigned short*)s);
}

#define PSM_SET(v, c) { *(long*)((char*)SCR_go_GetUniverseInit() + *(long*)((char*)SCR_go_GetUniverseInit() + 0x138fc) * 0x2c + 0x13884) = (v); *(long*)((char*)SCR_go_GetUniverseInit() + 0x10) = (c); break; }

// Map id -> chapter: maps 0-2 are chapter 1, 3 is chapter 2, 4-6 chapter 3, 7-10 chapter 4 (Map_07 A/B/C),
// 11-13 chapter 5, 14 chapter 6, 15 chapter 7 (jump table jumptable_1_data_1E940).
void RS2_MenuOut_libs::MenuOut_PrepareStartMap(long map) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x138fc) != -1) {
        switch (map) {
        case 0: case 1: case 2: PSM_SET(1, 0)
        case 3: PSM_SET(2, 1)
        case 4: case 5: case 6: PSM_SET(3, 2)
        case 7: case 8: case 9: case 10: PSM_SET(4, 3)
        case 11: case 12: case 13: PSM_SET(5, 4)
        case 14: PSM_SET(6, 5)
        case 15: PSM_SET(7, 6)
        }
    }
}

long RS2_MenuOut_libs::MenuOut_OnPlayMap(long map) {
    SCR2CPP_Context ctx(m_scr);
    SND_Stop_C(*(SNK**)m_initVars, 6, (OBJ*)SCR_ObjMe_C(), 0);
    OBJ_ControlSet_C(lbl_1_bss_AE0, 0, 0x8000);
    if (IV(0xf8) != 0 && IV(0xfc) != 0) {
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x138f8) = 0;
        MGM_SetTo30fps_C(1);
        Universe_ChapterLaunch(m_scr, *(object*)&m_obj, IV(0xfc));
        ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e80)))->Menu_Enable(1);
        ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e80)))->Menu_PopMagmaContext(2);
        ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e78)))->InputManager_PopContext(8);
    } else {
        if (map == 0 && *(long*)((char*)SCR_go_GetUniverseInit() + 0x138f8) != 0) {
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x13db8) = 0;
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x13d8c) = 0;
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x13df8) = 0;
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x13cfc) = -1;
            long lvl = ((RS2_LoadingManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e88)))->LoadingManager_CurrentLevelGet();
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x13cf8) = lvl;
            Global_TipDisplay(m_scr, *(object*)&m_obj, *(long*)((char*)SCR_go_GetUniverseInit() + 0x13cf8), -1, 0);
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x13ce0) = 1;
            Global_Restart(m_scr, *(object*)&m_obj, 0);
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x13900) = 1;
        } else if ((unsigned long)map <= 15) {
            MenuOut_PrepareStartMap(map);
            MGM_SetTo30fps_C(1);
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x13d10) = 0;
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x13c58) = *(long*)((char*)m_initVars + map * 12 + 0x10);
            Universe_PlayVideo(m_scr, *(object*)&m_obj, 0, *(long*)((char*)m_initVars + map * 12 + 0xc));
            if (Global_HasLoadingVideo(m_scr, *(object*)&m_obj, *(long*)((char*)SCR_go_GetUniverseInit() + 0x13c58)) == 0) {
                *(long*)((char*)SCR_go_GetUniverseInit() + 0x13ce0) = 1;
            }
        }
        ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e80)))->Menu_Enable(1);
        ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e80)))->Menu_PopMagmaContext(2);
        ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e78)))->InputManager_PopContext(8);
    }
    return 1;
}

long RS2_MenuOut_libs::MenuOut_CalculateChapterState(long c) {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    long t1;
    long t2;
    long t3;
    switch (c) {
    case 1:
        t1 = 0x15f90; t2 = 0x222e0; t3 = 0x3a980;
        break;
    case 2:
        t1 = 0xc350; t2 = 0x15f90; t3 = 0x222e0;
        break;
    case 3:
        t1 = 0x493e0; t2 = 0x6b6c0; t3 = 0x927c0;
        break;
    case 4:
        t1 = 0x3a980; t2 = 0x57e40; t3 = 0x7a120;
        break;
    case 5:
        t1 = 0x445c0; t2 = 0x6ddd0; t3 = 0xa3930;
        break;
    case 6:
        t1 = 0x11170; t2 = 0x186a0; t3 = 0x249f0;
        break;
    case 7:
        t1 = 25000; t2 = 40000; t3 = 60000;
        break;
    }
    if (*(long*)((char*)SCR_go_GetUniverseInit() + c * 4 + 0x10) <= t1) goto R0;
    if (*(long*)((char*)SCR_go_GetUniverseInit() + c * 4 + 0x10) <= t2) goto R1;
    if (*(long*)((char*)SCR_go_GetUniverseInit() + c * 4 + 0x10) <= t3) goto R2;
    SCR2CPP_PopContext(ctx);
    return 3;
R2:
    SCR2CPP_PopContext(ctx);
    return 2;
R1:
    SCR2CPP_PopContext(ctx);
    return 1;
R0:
    SCR2CPP_PopContext(ctx);
    return 0;
}

inline TXT_tt_TextEval_ ChTextByRank(long i) { TXT_tt_TextEval_ r; TXT_GetByRank_C(0x7e3069f9, i, &r); return r; }
#define CH_CASE(k, rank) case k: { TXT_tt_TextEval_ cp = ChTextByRank(rank); w = TXT_cwstr_C(&cp); break; }

long RS2_MenuOut_libs::MenuOut_ChapterSetTextForChapters(long c) {
    SCR2CPP_Context ctx(m_scr);
    unsigned short* w;
    switch (c) {
        CH_CASE(1, 0)
        CH_CASE(2, 1)
        CH_CASE(3, 2)
        CH_CASE(4, 3)
        CH_CASE(5, 5)   // text rank 4 is skipped by the original
        CH_CASE(6, 6)
        CH_CASE(7, 7)
    }
    return SCR_wstring2int_C(w);
}

long RS2_MenuOut_libs::MenuOut_ChapterSetTextForRewards(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long v;
    switch (b) {
    case 1:
        switch (a) {
        case 1: v = 0x1388; break;
        case 2: v = 0x2710; break;
        case 3: v = 0x4e20; break;
        }
        break;
    case 2:
        switch (a) {
        case 1: v = 0x9c4; break;
        case 2: v = 0x1388; break;
        case 3: v = 0x2710; break;
        }
        break;
    case 3:
        switch (a) {
        case 1: v = 0x2710; break;
        case 2: v = 0x4e20; break;
        case 3: v = 0x9c40; break;
        }
        break;
    case 4:
        switch (a) {
        case 1: v = 0x1d4c; break;
        case 2: v = 0x3a98; break;
        case 3: v = 0x7530; break;
        }
        break;
    case 5:
        switch (a) {
        case 1: v = 0x30d4; break;
        case 2: v = 0x61a8; break;
        case 3: v = 0xc350; break;
        }
        break;
    case 6:
        switch (a) {
        case 1: v = 0x1388; break;
        case 2: v = 0x2710; break;
        case 3: v = 0x4e20; break;
        }
        break;
    case 7:
        switch (a) {
        case 1: v = 0x1388; break;
        case 2: v = 0x2710; break;
        case 3: v = 0x4e20; break;
        }
        break;
    }
    return SCR_wstring2int_C(Global_GetMoneyName(m_scr, *(object*)&m_obj, v));
}

long RS2_MenuOut_libs::MenuOut_ChapterSetTextForScore(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long v;
    switch (b) {
    case 1:
        switch (a) {
        case 1: v = 0x15f90; break;
        case 2: v = 0x222e0; break;
        case 3: v = 0x3a980; break;
        }
        break;
    case 2:
        switch (a) {
        case 1: v = 0xc350; break;
        case 2: v = 0x15f90; break;
        case 3: v = 0x222e0; break;
        }
        break;
    case 3:
        switch (a) {
        case 1: v = 0x493e0; break;
        case 2: v = 0x6b6c0; break;
        case 3: v = 0x927c0; break;
        }
        break;
    case 4:
        switch (a) {
        case 1: v = 0x3a980; break;
        case 2: v = 0x57e40; break;
        case 3: v = 0x7a120; break;
        }
        break;
    case 5:
        switch (a) {
        case 1: v = 0x445c0; break;
        case 2: v = 0x6ddd0; break;
        case 3: v = 0xa3930; break;
        }
        break;
    case 6:
        switch (a) {
        case 1: v = 0x11170; break;
        case 2: v = 0x186a0; break;
        case 3: v = 0x249f0; break;
        }
        break;
    case 7:
        switch (a) {
        case 1: v = 0x61a8; break;
        case 2: v = 0x9c40; break;
        case 3: v = 0xea60; break;
        }
        break;
    }
    return SCR_wstring2int_C(Global_GetNumberName(m_scr, *(object*)&m_obj, v));
}

void RS2_MenuOut_libs::MenuOut_Functions_StaticInit() {
    unsigned long* p = (unsigned long*)&lbl_1_bss_AD0;
    p[6] = LOA_pt_KeySearchRealAddress(0x4d317880, 0);
    p[5] = LOA_pt_KeySearchRealAddress(0x113085cd, 0);
    p[4] = LOA_pt_KeySearchRealAddress(0x1000014e, 0);
    p[3] = LOA_pt_KeySearchRealAddress(0xa00041b7, 0);
    p[2] = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x1000019b, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x4d3161f5, 0);
}

long RS2_MenuOut_libs::TRIGGER_CBMagmaMenuOut(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MenuOut_libs*)self)->CBMagmaMenuOut(stk);
}

long RS2_MenuOut_libs::TRIGGER_MenuOut_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MenuOut_libs*)self)->MenuOut_FirstInit(stk);
}

long RS2_MenuOut_libs::MenuOut_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, (char*)lbl_1_rodata_A8F4, &RS2_MenuOut_libs::TRIGGER_CBMagmaMenuOut);
    SCR_CBGlobalAdd_C(m_scr, 0, 0x19FFFF, &sig);
    *(void**)m_initVars = OBJ_MDFGet_C(m_obj, 0x16, 0);
    MGM_BindMagmaBoutonToJoystick_C(2, 0);
    MGM_BindMagmaBoutonToJoystick_C(4, 0);
    MGM_BindMagmaBoutonToJoystick_C(2, 0);
    MGM_SetActiveController_C(0, 1);
    MGM_SetVisibility_C(1);
    MGM_SetTo30fps_C(0);
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x138f8) == 0) {
        OBJ_ControlRenderSet_C(lbl_1_bss_AD8, 0);
        ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e80)))->Menu_Enable(0);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_Pause(1);
    }
    MGM_SetActiveController_C(0, 1);
    return 0;
}

// Inner id tests alternate two spellings of s[2] (s[2] / *(unsigned long*)(s+8)): with one spelling MWCC turns
// the long if-chains into a binary switch tree; the target keeps the chains.
long RS2_MenuOut_libs::CBMagmaMenuOut(ViD_tt_Stock_& stkRef) {
    long* s = (long*)&stkRef;
    char* ro;
    MenuOutStatics* st;
    st = &lbl_1_bss_AD0;
    ro = (char*)lbl_1_rodata_A790;
    SCR2CPP_Context ctx(m_scr);
    switch (s[2]) {
    case 0x0D55916B:
        s[0] = MenuOut_GetMapName(s[3] + IV(0x4));
        break;
    case (long)0xEB5FD29F:
        s[0] = MenuOut_StartRollingDemo();
        break;
    case 0x5920DA86:
        s[0] = MenuOut_GetNextMaps();
        break;
    case (long)0x9AAFDD68:
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x13d18) = s[3];
        break;
    case (long)0xE1ED42EF:
        s[0] = MenuOut_GetPrevMaps();
        break;
    case (long)0xC026EEC4:
        s[0] = MenuOut_PlayWiiTutorialVideo();
        break;
    case 0x474A90D9:
        s[0] = MenuOut_ToggleSound(s[3], s[4] == 0);
        break;
    case 0x697ECC7C:
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x138f8) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x13c84) = 0;
        Univers_FullReinitCheckPointInfos(m_scr, *(object*)&m_obj);
        Global_EnableSave(m_scr, *(object*)&m_obj, 0);
        break;
    }
    switch (s[1]) {
    case 6:
        if ((unsigned long)s[2] == 0xD220DF3B) {
            s[0] = MenuOut_PreOrderTranslationWeapon(s[3]);
            return 1;
        } else if (*(unsigned long*)((char*)s + 8) == 0x023A4397) {
            s[0] = MenuOut_CalculateChapterState(s[3]);
            return 1;
        } else if ((unsigned long)s[2] == 0xF9EEF53C) {
            s[0] = IV(0xfc);
            return 1;
        } else if (*(unsigned long*)((char*)s + 8) == 0xB0F472D0) {
            s[0] = *(long*)((char*)SCR_go_GetUniverseInit() + 0x30);
            return 1;
        } else if ((unsigned long)s[2] == 0xE3FBD769) {
            s[0] = *(long*)((char*)SCR_go_GetUniverseInit() + 0x40) + 1;
            return 1;
        }
        break;
    case 4:
        if (*(unsigned long*)((char*)s + 8) == 0xE972DF99) {
            MenuOut_PreOrderAddFigure(s[3]);
            return 1;
        }
        if ((unsigned long)s[2] == 0x9654E941) {
            MenuOut_PreOrderRemoveFigure();
            return 1;
        }
        if (*(unsigned long*)((char*)s + 8) == 0x5E3148CD) {
            PLAYER_OBJ()->PawnPlr_EraseSlot(s[3]);
            PLAYER_OBJ()->PawnPlr_CheckPointPlr();
            ((RS2_SaveManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)st->k18, 0, 0)))->SaveManager_Save(0);
            return 1;
        }
        if ((unsigned long)s[2] == 0x88936FFE) {
            IV(0xfc) = s[3];
            return 1;
        }
        if (*(unsigned long*)((char*)s + 8) == 0xF9DC1A6C) {
            IV(0xf8) = s[3];
            return 1;
        }
        if ((unsigned long)s[2] == 0xF446C5B8) {
            MGM_PopAll_C(1);
            MGM_PushPageFromName_C(ro + 0x128, 0, 0);
            return 1;
        }
        if (*(unsigned long*)((char*)s + 8) == 0xA62D557D) {
            MGM_PopAll_C(1);
            MGM_PushPageFromName_C(ro + 0x134, 0, 0);
            return 1;
        }
        if ((unsigned long)s[2] == 0x71C126FB) {
            if (s[3] == 1) {
                *(float*)((char*)SCR_go_GetUniverseInit() + 0x13d44) = 7.0f;
                SCR_TrackChange_C(1, (SCR_tt_Function_*)st->kC);
            } else {
                SCR_TrackStop_C(1);
            }
            break;
        }
        if (*(unsigned long*)((char*)s + 8) == 0xE3FBD769) {
            ((RS2_Dialog_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)st->k14, 0, 0)))->Dialog_EnableSubtitles(s[3] != 2);
            s[0] = 1;
            IV(0x100) = 1;
            break;
        }
        if ((unsigned long)s[2] == 0xB8224FA8) {
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x30) = s[3];
            ((RS2_SaveManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)st->k18, 0, 0)))->SaveManager_SetSlotSelectedDifficulty(s[3]);
            PLAYER_OBJ()->PawnPlr_SetDifficultyLevel(s[3]);
            IV(0x104) = 1;
            break;
        }
        if (*(unsigned long*)((char*)s + 8) == 0xAEE37C32) {
            if (MenuOut_IsSaveNeeded()) {
                IV(0x104) = 0;
                IV(0x100) = 0;
                IV(0x108) = 0;
                ((RS2_SaveManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)st->k18, 0, 0)))->SaveManager_Save(0);
            }
        }
        break;
    case 5:
        if ((unsigned long)s[2] == 0xF1F1475F) {
            s[0] = MenuOut_PreOrderSetTextForCode();
            return 1;
        } else if (*(unsigned long*)((char*)s + 8) == 0x12435363) {
            s[0] = MenuOut_PreOrderSetTextForWeapon(s[3]);
            return 1;
        } else if ((unsigned long)s[2] == 0x26216C87) {
            if (s[3] == 0) {
                s[3] = IV(0xfc);
            }
            s[0] = MenuOut_ChapterSetTextForChapters(s[3]);
            return 1;
        } else if (*(unsigned long*)((char*)s + 8) == 0xF3FA0E4F) {
            s[0] = MenuOut_ChapterSetTextForRewards(s[3], IV(0xfc));
            return 1;
        } else if ((unsigned long)s[2] == 0x4781CF54) {
            s[0] = MenuOut_ChapterSetTextForScore(s[3], IV(0xfc));
        } else if (*(unsigned long*)((char*)s + 8) == 0xDB8450B9) {
            s[0] = SCR_wstring2int_C(Global_GetNumberName(m_scr, *(object*)&m_obj, *(long*)((char*)SCR_go_GetUniverseInit() + IV(0xfc) * 4 + 0x10)));
        }
        break;
    case 2: {
        void* in = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))->PC_GetInput();
        if ((unsigned long)s[2] == 0xBDD0B417) {
            long code = MenuOut_PreOrderCheckCode();
            if (code > 0) {
                PLAYER_OBJ()->PawnPlr_SetOrderWeapon(code);
                PLAYER_OBJ()->PawnPlr_CheckPointPlr();
                Universe_Copy_Raw2Save(m_scr, *(object*)&m_obj, 0);
                Universe_Copy_Raw2Chkp(m_scr, *(object*)&m_obj, 0);
                IV(0x108) = 1;
                IV(0xc8) = -1;
                IV(0xcc) = 0;
                IV(0xd0) = 0;
                s[0] = 1;
                return 1;
            }
            s[0] = -1;
            return 1;
        }
        if (*(unsigned long*)((char*)s + 8) == 0x0CEDFCC9) {
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x13d40) = 1;
            if (((RS2_Input_Wiimote_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)st->k4, 0, 0)))->Wiimote_IsWMPConnected()
                && ((RS2_Input_Wiimote_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)st->k4, 0, 0)))->Wiimote_IsNunchukConnected()) {
                if (MenuOut_IsSaveNeeded()) {
                    IV(0x104) = 0;
                    IV(0x100) = 0;
                    IV(0x108) = 0;
                    ((RS2_SaveManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)st->k18, 0, 0)))->SaveManager_Save(0);
                    s[0] = -1;
                    return 1;
                }
                if (((RS2_SaveManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)st->k18, 0, 0)))->SaveManager_SaveFinished()) {
                    s[0] = 1;
                    return 1;
                }
            }
            s[0] = -1;
            return 1;
        }
        if ((unsigned long)s[2] == 0x5D6ABD46) {
            if (((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)in))->InputManager_IsStable()) {
                ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)in))->InputManager_StartWMPCalibration();
                s[0] = 1;
                return 1;
            }
            s[0] = -1;
            return 1;
        }
        if (*(unsigned long*)((char*)s + 8) == 0x0DF0A8B9) {
            if (*(float*)((char*)SCR_go_GetUniverseInit() + 0x13d44) <= 0.0f) {
                s[0] = -1;
                return 1;
            }
            s[0] = 1;
            return 1;
        }
        if ((unsigned long)s[2] == 0x557FDF67) {
            if (((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)in))->InputManager_IsWMPCalibrationDone()) {
                *(long*)((char*)SCR_go_GetUniverseInit() + 0x13d40) = 0;
                s[0] = 1;
                return 1;
            }
            s[0] = -1;
            return 1;
        }
        if (*(unsigned long*)((char*)s + 8) == 0x25EB47B3) {
            if (((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)in))->InputManager_IsWMPCalibrationInProgress()) {
                s[0] = 1;
                return 1;
            }
            DBG_TraceString_C(m_scr, 0, ro + 0x148);
            s[0] = -1;
            return 1;
        }
        if ((unsigned long)s[2] == 0x0AAD10CE) {
            s[0] = 1;
            return 1;
        }
        if (*(unsigned long*)((char*)s + 8) == 0x524E4DD4) {
            s[0] = 1;
            return 1;
        }
        return 0;
    }
    case 7:
        if ((unsigned long)s[2] == 0xE9084623) {
            if (ViD_IsRetailVersion_C()) {
                s[0] = -1;
            } else if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x138f8) != 0) {
                s[0] = -1;
            } else {
                s[0] = 1;
            }
        } else if (*(unsigned long*)((char*)s + 8) == 0xB9982AE5) {
            if (PLAYER_OBJ()->PawnPlr_GetTypePreOrderInSlot(s[3]) != -1) {
                s[0] = 1;
            } else {
                s[0] = -1;
            }
            return 1;
        } else if ((unsigned long)s[2] == 0xC0DCB45B) {
            if (ViD_IsRetailVersion_C()) {
                s[0] = -1;
            } else {
                s[0] = 1;
            }
        } else if (*(unsigned long*)((char*)s + 8) == 0x45CD0817) {
            if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x10) >= s[3]) {
                s[0] = 1;
            } else {
                s[0] = -1;
            }
        }
        break;
    case 1:
        s[0] = MenuOut_OnPlayMap(s[2] + IV(0x4));
        break;
    }
    return 0;
}
