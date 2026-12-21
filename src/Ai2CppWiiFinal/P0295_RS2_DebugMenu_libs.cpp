#pragma pool_data on
#pragma readonly_strings on
#pragma merge_float_consts on
#include "ai2cpp/interfaces.h"

struct MDF;
struct SCR_tt_Function_;
struct RS2_InputManager_libs;
struct RS2_Pawn_Player_libs;
struct Geea_Manager_libs;
struct RS2_PlayerController_libs;
struct RS2_Cam_FPS_libs;
struct RS2_Menu_libs;
struct RS2_MinimapManager_libs;
struct RS2_QuestManager_libs;
struct RS2_AutoTracking_libs;
struct RS2_TutorialManager_libs;
struct RS2_ShopManager_libs;
struct RS2_StatManager_libs;

void* SCR_go_GetNativeObject(SCR* scr);
char* SCR_go_GetUniverseInit();
OBJ* OBJ_MDFGet_C(OBJ* o, long id, long idx);
long MTH_IntMin_C(long a, long b);
long MTH_IntMax_C(long a, long b);
float TIME_GetDT_C();
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
unsigned short* SCR_string2wstring_C(char* s);
long IO_JoystickButtonJustPressed_C(long a, long b);
OBJ* SCR_MainActorGet_C(long i);
void Universe_ChapterLaunch(SCR* scr, object o, long l);

struct RS2_EnemyManager_libs {
    long EnemyManager_DisplayGaugeGet();
    void EnemyManager_DisplayGaugeSet(long);
    long EnemyManager_DisplayHealthGet();
    void EnemyManager_DisplayHealthSet(long);
    long EnemyManager_GetEnemyActiveCount();
    object EnemyManager_GetEnemyActive(long i);
};
struct RS2_Camera3rd_libs {
    void Cam3rd_SetPawn(object o);
};
struct RS2_PlayerController_libs {
    long PC_Debug_DisplayArms();
    long PC_Debug_DisplayHUD();
    long PC_Debug_GetAnimArms();
    float PC_Debug_GetCameraFOV();
    float PC_Debug_GetCameraHeigth();
    long PC_Debug_GetCanDodge();
    long PC_Debug_GetWMPFake();
    long PC_Debug_IsCameraDebugging();
    long PC_Debug_IsFlying();
    void PC_Debug_SetAnimArms(long);
    void PC_Debug_SetCameraDebugging(long);
    void PC_Debug_SetCanDodge(long);
    void PC_Debug_SetDisplayArms(long);
    void PC_Debug_SetDisplayHUD(long);
    void PC_Debug_SetFlying(long);
    void PC_EnableWMPFake(long);
    long PC_Get3CMode();
    long PC_GetShootAbility();
    void PC_HideCrosshair(long);
    long PC_IsGodMode();
    long PC_IsHiddenCrosshair();
    void PC_Set3CMode(long);
    void PC_SetGodMode(long);
};
struct RS2_Cam_FPS_libs {
    long CamFPS_GetSlashZDE();
    long CamFPS_IsDebugSlash();
    void CamFPS_SetDebugFOV(float);
    void CamFPS_SetDebugHeight(float);
    void CamFPS_SetDebugSlash(long);
};
struct RS2_Menu_libs {
    void Menu_SetMagmaDisplayState(long);
};
struct RS2_MinimapManager_libs {
    void MinimapManager_Hide();
    long MinimapManager_IsActivated();
    void MinimapManager_SetActivate(long);
    void MinimapManager_Show();
};
struct RS2_QuestManager_libs {
    void QuestManager_SetAllQuest(long);
    void QuestManager_SetCurQuestsCompleted();
    long QuestManager_StartedAccessibleQuest();
    long QuestManager_Objectives_GetObjNumber();
    long QuestManager_Objectives_GetObjByRank(long);
    long QuestManager_IsInSpecialChallenge();
    void QuestManager_SetQuestCompleted(long);
    void QuestManager_ChangeQuestState(long, long);
    void QuestManager_Objectives_UpdateCurObjectives();
};
struct RS2_AutoTracking_libs {
    void RS2_AutoTracking_DebugPause(long);
    long RS2_AutoTracking_IsRecordingActive();
    long RS2_AutoTracking_IsTrackingActive();
    void RS2_AutoTracking_SetTracking(long);
};
struct RS2_TutorialManager_libs {
    long RS2_TutorialManager_GetNotANoob();
    void RS2_TutorialManager_SetNotANoobMode(long);
};
struct RS2_ShopManager_libs {
    void Reward_BuyALL();
    void Reward_BuyFK();
    void Reward_BuyHiddenMove();
    void Reward_BuyPowers();
    void Reward_BuyWeapons();
    void Reward_UnlockAll();
    void Reward_UpgradeAllOwned();
};
struct RS2_StatManager_libs {
    long StatManager_IsActive();
    void StatManager_SetActive(long);
};
struct RS2_Pawn_Player_libs {
    object PawnPlr_GetGeeaManager();
    long PawnPlr_AddPickUp(long, long);
    long PawnPlr_GetDifficultyLevel();
    long PawnPlr_GetFFMode();
    long PawnPlr_GetHasteMode();
    long PawnPlr_GetInfiniteAmmo(long);
    void PawnPlr_HideArmsAndWeapons();
    long PawnPlr_IsDebugSlash();
    long PawnPlr_IsSpecialPowerActivated(long);
    void PawnPlr_Kill();
    void PawnPlr_MDF_ActionApplySet(long);
    void PawnPlr_SetDebugSlash(long);
    void PawnPlr_SetDifficultyLevel(long);
    void PawnPlr_SetFFMode(long);
    void PawnPlr_SetHasteMode(long);
    void PawnPlr_SetInfiniteAmmo(long, long);
    void PawnPlr_ShowArmsAndWeapons();
    void PawnPlr_SpecialPowerActivate(long, long);
    void PawnPlr_WMPMixOFF();
};
struct Geea_Manager_libs {
    void GeeaManager_KillAll();
};

class RS2_DebugMenu_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_DebugMenu_Functions_Init_14;   // 0x14
    void* m_DebugMenu_Public_Init_18;   // 0x18
    RS2_DebugMenu_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_DebugMenu_libs();
    void DebugMenu_AIBrowserUpdate();
    void DebugMenu_Display(long, float);
    long DebugMenu_Functions_Init(SCR*);
    static void DebugMenu_Functions_StaticInit();
    void DebugMenu_Input();
    void DebugMenu_ProcessKillAllDroneMode();
    void DebugMenu_ProcessKillAllNPCMode();
    long DebugMenu_Public_Init(SCR*);
    static void DebugMenu_Public_StaticInit();
    void DebugMenu_SetCamera3rd(MDF*);
    long DebugMenu_Trigger();
    void DebugMenu_Update();
};

// Vtable-slot stand-in: RS2_Enemy_libs::Enemy_Kill is at vptr+0x664 (own index 402 after the 5 Cast_* slots).
struct P0295_EnemyVT : SCR2CPP_BaseModel {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49();
    virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54(); virtual void d55(); virtual void d56(); virtual void d57(); virtual void d58(); virtual void d59();
    virtual void d60(); virtual void d61(); virtual void d62(); virtual void d63(); virtual void d64(); virtual void d65(); virtual void d66(); virtual void d67(); virtual void d68(); virtual void d69();
    virtual void d70(); virtual void d71(); virtual void d72(); virtual void d73(); virtual void d74(); virtual void d75(); virtual void d76(); virtual void d77(); virtual void d78(); virtual void d79();
    virtual void d80(); virtual void d81(); virtual void d82(); virtual void d83(); virtual void d84(); virtual void d85(); virtual void d86(); virtual void d87(); virtual void d88(); virtual void d89();
    virtual void d90(); virtual void d91(); virtual void d92(); virtual void d93(); virtual void d94(); virtual void d95(); virtual void d96(); virtual void d97(); virtual void d98(); virtual void d99();
    virtual void d100(); virtual void d101(); virtual void d102(); virtual void d103(); virtual void d104(); virtual void d105(); virtual void d106(); virtual void d107(); virtual void d108(); virtual void d109();
    virtual void d110(); virtual void d111(); virtual void d112(); virtual void d113(); virtual void d114(); virtual void d115(); virtual void d116(); virtual void d117(); virtual void d118(); virtual void d119();
    virtual void d120(); virtual void d121(); virtual void d122(); virtual void d123(); virtual void d124(); virtual void d125(); virtual void d126(); virtual void d127(); virtual void d128(); virtual void d129();
    virtual void d130(); virtual void d131(); virtual void d132(); virtual void d133(); virtual void d134(); virtual void d135(); virtual void d136(); virtual void d137(); virtual void d138(); virtual void d139();
    virtual void d140(); virtual void d141(); virtual void d142(); virtual void d143(); virtual void d144(); virtual void d145(); virtual void d146(); virtual void d147(); virtual void d148(); virtual void d149();
    virtual void d150(); virtual void d151(); virtual void d152(); virtual void d153(); virtual void d154(); virtual void d155(); virtual void d156(); virtual void d157(); virtual void d158(); virtual void d159();
    virtual void d160(); virtual void d161(); virtual void d162(); virtual void d163(); virtual void d164(); virtual void d165(); virtual void d166(); virtual void d167(); virtual void d168(); virtual void d169();
    virtual void d170(); virtual void d171(); virtual void d172(); virtual void d173(); virtual void d174(); virtual void d175(); virtual void d176(); virtual void d177(); virtual void d178(); virtual void d179();
    virtual void d180(); virtual void d181(); virtual void d182(); virtual void d183(); virtual void d184(); virtual void d185(); virtual void d186(); virtual void d187(); virtual void d188(); virtual void d189();
    virtual void d190(); virtual void d191(); virtual void d192(); virtual void d193(); virtual void d194(); virtual void d195(); virtual void d196(); virtual void d197(); virtual void d198(); virtual void d199();
    virtual void d200(); virtual void d201(); virtual void d202(); virtual void d203(); virtual void d204(); virtual void d205(); virtual void d206(); virtual void d207(); virtual void d208(); virtual void d209();
    virtual void d210(); virtual void d211(); virtual void d212(); virtual void d213(); virtual void d214(); virtual void d215(); virtual void d216(); virtual void d217(); virtual void d218(); virtual void d219();
    virtual void d220(); virtual void d221(); virtual void d222(); virtual void d223(); virtual void d224(); virtual void d225(); virtual void d226(); virtual void d227(); virtual void d228(); virtual void d229();
    virtual void d230(); virtual void d231(); virtual void d232(); virtual void d233(); virtual void d234(); virtual void d235(); virtual void d236(); virtual void d237(); virtual void d238(); virtual void d239();
    virtual void d240(); virtual void d241(); virtual void d242(); virtual void d243(); virtual void d244(); virtual void d245(); virtual void d246(); virtual void d247(); virtual void d248(); virtual void d249();
    virtual void d250(); virtual void d251(); virtual void d252(); virtual void d253(); virtual void d254(); virtual void d255(); virtual void d256(); virtual void d257(); virtual void d258(); virtual void d259();
    virtual void d260(); virtual void d261(); virtual void d262(); virtual void d263(); virtual void d264(); virtual void d265(); virtual void d266(); virtual void d267(); virtual void d268(); virtual void d269();
    virtual void d270(); virtual void d271(); virtual void d272(); virtual void d273(); virtual void d274(); virtual void d275(); virtual void d276(); virtual void d277(); virtual void d278(); virtual void d279();
    virtual void d280(); virtual void d281(); virtual void d282(); virtual void d283(); virtual void d284(); virtual void d285(); virtual void d286(); virtual void d287(); virtual void d288(); virtual void d289();
    virtual void d290(); virtual void d291(); virtual void d292(); virtual void d293(); virtual void d294(); virtual void d295(); virtual void d296(); virtual void d297(); virtual void d298(); virtual void d299();
    virtual void d300(); virtual void d301(); virtual void d302(); virtual void d303(); virtual void d304(); virtual void d305(); virtual void d306(); virtual void d307(); virtual void d308(); virtual void d309();
    virtual void d310(); virtual void d311(); virtual void d312(); virtual void d313(); virtual void d314(); virtual void d315(); virtual void d316(); virtual void d317(); virtual void d318(); virtual void d319();
    virtual void d320(); virtual void d321(); virtual void d322(); virtual void d323(); virtual void d324(); virtual void d325(); virtual void d326(); virtual void d327(); virtual void d328(); virtual void d329();
    virtual void d330(); virtual void d331(); virtual void d332(); virtual void d333(); virtual void d334(); virtual void d335(); virtual void d336(); virtual void d337(); virtual void d338(); virtual void d339();
    virtual void d340(); virtual void d341(); virtual void d342(); virtual void d343(); virtual void d344(); virtual void d345(); virtual void d346(); virtual void d347(); virtual void d348(); virtual void d349();
    virtual void d350(); virtual void d351(); virtual void d352(); virtual void d353(); virtual void d354(); virtual void d355(); virtual void d356(); virtual void d357(); virtual void d358(); virtual void d359();
    virtual void d360(); virtual void d361(); virtual void d362(); virtual void d363(); virtual void d364(); virtual void d365(); virtual void d366(); virtual void d367(); virtual void d368(); virtual void d369();
    virtual void d370(); virtual void d371(); virtual void d372(); virtual void d373(); virtual void d374(); virtual void d375(); virtual void d376(); virtual void d377(); virtual void d378(); virtual void d379();
    virtual void d380(); virtual void d381(); virtual void d382(); virtual void d383(); virtual void d384(); virtual void d385(); virtual void d386(); virtual void d387(); virtual void d388(); virtual void d389();
    virtual void d390(); virtual void d391(); virtual void d392(); virtual void d393(); virtual void d394(); virtual void d395(); virtual void d396(); virtual void d397(); virtual void d398(); virtual void d399();
    virtual void d400(); virtual void d401();
    virtual void Enemy_Kill(long);
};

// Non-virtual engine-side methods used by this file (declared with the real signatures).
struct RS2_InputManager_libs {
    long InputManager_GetCrosskeySlashesMode();
    long InputManager_GetWiimoteCrosskeyStrongSlash();
    long InputManager_IsPadPS2InUse();
    long InputManager_IsPadWiiInUse();
    long InputManager_IsPadX360InUse();
    void InputManager_SetCrosskeySlashesMode(long);
    void InputManager_SetWiimoteCrosskeyStrongSlash(long);
    long InputManager_DebugOnly_CrosskeyLeft();
    void InputManager_PushContext(long);
    void InputManager_PopContext(long);
    long InputManager_MenuDebugShiftDetected();
    long InputManager_MenuDebugUpDetected();
    long InputManager_MenuDebugDownDetected();
    long InputManager_MenuDebugLeftDetected();
    long InputManager_MenuDebugRightDetected();
    long InputManager_MenuDebugPlusDetected();
    long InputManager_MenuDebugMinusDetected();
};

// Unit statics (pooled .bss block of the DebugMenu_libs unit, address order; filled by
// DebugMenu_Functions_StaticInit in P0296, which shares this translation unit in the original).
static OBJ* lbl_1_bss_A38;
static OBJ* lbl_1_bss_A3C;
static SCR_tt_Function_* lbl_1_bss_A40;
static OBJ* lbl_1_bss_A44;
static OBJ* lbl_1_bss_A48;

// Field access into RS2_DebugMenu_libs::m_vars (byte offset given as in the asm).
#define DBG_VAR(T, off) (*(T*)((char*)m_vars + (off)))
#define DBG_NAT(off) (SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + (off))))

void RS2_DebugMenu_libs::DebugMenu_SetCamera3rd(MDF* mdf) {
    SCR2CPP_Context ctx(m_scr);
    DBG_VAR(MDF*, 0x1c) = mdf;
}

void RS2_DebugMenu_libs::DebugMenu_ProcessKillAllNPCMode() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_InputManager_libs*)DBG_NAT(0x18))->InputManager_DebugOnly_CrosskeyLeft()) {
        if (DBG_VAR(float, 0x30) > 0.2f) {
            long n = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
            for (long i = 0; i < n; i++) {
                object e = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActive(i);
                void* nat = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)e.m_handle, 0, 0));
                ((P0295_EnemyVT*)nat)->Enemy_Kill(1);
            }
        }
    }
}

void RS2_DebugMenu_libs::DebugMenu_ProcessKillAllDroneMode() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_InputManager_libs*)DBG_NAT(0x18))->InputManager_DebugOnly_CrosskeyLeft()) {
        if (DBG_VAR(float, 0x30) > 0.2f && DBG_VAR(long, 0xc) != 0) {
            object g = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)DBG_VAR(long, 0xc)))->PawnPlr_GetGeeaManager();
            if (g.m_handle != 0) {
                OBJ* mdf = OBJ_MDFGet_C((OBJ*)g.m_handle, 0, 0);
                if (mdf != 0) {
                    ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)mdf))->GeeaManager_KillAll();
                }
            }
        }
    }
}

void RS2_DebugMenu_libs::DebugMenu_AIBrowserUpdate() {
    SCR2CPP_Context ctx(m_scr);
    if (DBG_VAR(long, 0x24) == 1 || DBG_VAR(long, 0x40) == 0) {
        return;
    }
    long n = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
    if (n == 0) {
        if (DBG_VAR(long, 0x1c) != 0) {
            object tmp;
            ((RS2_Camera3rd_libs*)SCR_go_GetNativeObject((SCR*)DBG_VAR(long, 0x1c)))->Cam3rd_SetPawn(tmp);
        }
        return;
    }
    object e = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActive(DBG_VAR(long, 0x44));
    DBG_VAR(long, 0x44) = MTH_IntMin_C(DBG_VAR(long, 0x44), n - 1);
    DBG_VAR(long, 0x44) = MTH_IntMax_C(DBG_VAR(long, 0x44), 0);
    if (DBG_VAR(long, 0x1c) != 0) {
        object tmp = e;
        ((RS2_Camera3rd_libs*)SCR_go_GetNativeObject((SCR*)DBG_VAR(long, 0x1c)))->Cam3rd_SetPawn(tmp);
    }
}

void RS2_DebugMenu_libs::DebugMenu_Input() {
    SCR2CPP_Context ctx(m_scr);
    long n = MTH_IntMin_C(12, 0x35 - DBG_VAR(long, 0x34) * 12);
    DBG_VAR(float, 0x60) = 1.0f;
    DBG_VAR(long, 0x54) = 0;
    DBG_VAR(long, 0x58) = 0;
    DBG_VAR(long, 0x5c) = 0;
    if (DebugMenu_Trigger()) {
        DBG_VAR(long, 0x24) = (DBG_VAR(long, 0x24) == 0);
        if (DBG_VAR(long, 0x24) != 0) {
            ((RS2_InputManager_libs*)DBG_NAT(0x18))->InputManager_PushContext(3);
        } else {
            ((RS2_InputManager_libs*)DBG_NAT(0x18))->InputManager_PopContext(3);
        }
    } else {
        DBG_VAR(float, 0x3c) = 0.0f;
    }
    if (((RS2_InputManager_libs*)DBG_NAT(0x18))->InputManager_MenuDebugShiftDetected()) {
        DBG_VAR(float, 0x60) = 0.1f;
    }
    if (((RS2_InputManager_libs*)DBG_NAT(0x18))->InputManager_MenuDebugUpDetected() && DBG_VAR(float, 0x30) > 0.2f) {
        if (DBG_VAR(long, 0x2c) > DBG_VAR(long, 0x34) * 12) {
            DBG_VAR(long, 0x2c) = DBG_VAR(long, 0x2c) - 1;
        } else {
            DBG_VAR(long, 0x2c) = MTH_IntMin_C((DBG_VAR(long, 0x34) + 1) * 12 - 1, 0x34);
        }
        DBG_VAR(float, 0x30) = 0.0f;
    } else if (((RS2_InputManager_libs*)DBG_NAT(0x18))->InputManager_MenuDebugDownDetected() && DBG_VAR(float, 0x30) > 0.2f) {
        if (DBG_VAR(long, 0x2c) == 0x35 || DBG_VAR(long, 0x2c) == (DBG_VAR(long, 0x34) + 1) * 12 - 1) {
            DBG_VAR(long, 0x2c) = DBG_VAR(long, 0x34) * 12;
        } else {
            DBG_VAR(long, 0x2c) = DBG_VAR(long, 0x2c) + 1;
        }
        if (DBG_VAR(long, 0x2c) >= n + DBG_VAR(long, 0x34) * 12) {
            DBG_VAR(long, 0x2c) = DBG_VAR(long, 0x34) * 12;
        }
        DBG_VAR(float, 0x30) = 0.0f;
    } else if (((RS2_InputManager_libs*)DBG_NAT(0x18))->InputManager_MenuDebugLeftDetected() && DBG_VAR(float, 0x30) > 0.2f) {
        DBG_VAR(long, 0x5c) = 1;
        DBG_VAR(long, 0x54) = 1;
        DBG_VAR(float, 0x30) = 0.0f;
    } else if (((RS2_InputManager_libs*)DBG_NAT(0x18))->InputManager_MenuDebugRightDetected() && DBG_VAR(float, 0x30) > 0.2f) {
        DBG_VAR(long, 0x58) = 1;
        DBG_VAR(long, 0x54) = 1;
        DBG_VAR(float, 0x30) = 0.0f;
    } else if (((RS2_InputManager_libs*)DBG_NAT(0x18))->InputManager_MenuDebugPlusDetected() && DBG_VAR(float, 0x30) > 0.2f && DBG_VAR(long, 0x34) < DBG_VAR(long, 0x50)) {
        DBG_VAR(long, 0x38) = DBG_VAR(long, 0x34) + 1;
        DBG_VAR(long, 0x2c) = DBG_VAR(long, 0x38) * 12;
        DBG_VAR(float, 0x30) = 0.0f;
        DBG_VAR(long, 0x74) = 0;
        SCR_TrackCurChange_C(lbl_1_bss_A40);
    } else if (((RS2_InputManager_libs*)DBG_NAT(0x18))->InputManager_MenuDebugMinusDetected() && DBG_VAR(float, 0x30) > 0.2f && DBG_VAR(long, 0x34) > 0) {
        DBG_VAR(long, 0x38) = DBG_VAR(long, 0x34) - 1;
        DBG_VAR(long, 0x2c) = DBG_VAR(long, 0x38) * 12;
        DBG_VAR(long, 0x74) = 0;
        SCR_TrackCurChange_C(lbl_1_bss_A40);
        DBG_VAR(float, 0x30) = 0.0f;
    } else {
        float dt = TIME_GetDT_C();
        DBG_VAR(float, 0x30) = DBG_VAR(float, 0x30) + dt;
    }
    if (DBG_VAR(long, 0x24) == 0) {
        DebugMenu_AIBrowserUpdate();
    }
}

void RS2_DebugMenu_libs::DebugMenu_Update() {
    SCR2CPP_Context ctx(m_scr);
    if (DBG_VAR(long, 0x48) != 0) {
        DebugMenu_ProcessKillAllNPCMode();
    }
    if (DBG_VAR(long, 0x48) != 0 || DBG_VAR(long, 0x4c) != 0) {
        DebugMenu_ProcessKillAllDroneMode();
    }
}

// Label strings are separate objects at loop-invariant hoisting time in the original (not hoisted like ON/OFF).
#pragma dont_reuse_strings on
// ---- DebugMenu_Display: one row per debug option (53 options, 12 per page).
long STR_Display_W_C(unsigned short* s, MTH_tt_Vector3* p, float f);
long STR_InsInt_C(long h, long col, long v);
void STR_InsText_W_C(long h, long col, unsigned short* s);
long STR_InsFloat_C(long h, long col, float f, long dec);
void Debug_PrintDisplaySet(SCR* scr, object o, long l);
void ViD_Reapply_C();
void MDF_ControlApplySet_C(MDF* m, long v);
long MTH_IntModulo_C(long a, long b);
struct DYN;
float DYN_ZDMSizeGet_C(DYN* d, long i);
void DYN_ZDMSizeSet_C(DYN* d, long i, MTH_tt_Vector3* v);
void DYN_ZDMLocalPosSet_C(DYN* d, long i, MTH_tt_Vector3* v);
void SKL_ActivateLOD_C(long on);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
void SCR_string2unichar_C(long* d, char* s, long n);
void SCR_strappend_s_C(long* d, long n, char* s);
void SCR_strappend_i_C(long* d, long n, long v);
char* SCR_unichar2string_C(long* s);

struct RS2_Objective_libs {
    long RS2_Objective_GetID();
    long RS2_Objective_GetState();
    void RS2_Objective_Start();
};

struct P0295_V3 { float x, y, z; P0295_V3(float a, float b, float c) : x(a), y(b), z(c) {} };
inline MTH_tt_Vector3* DBG_VP(const vector& v) { return (MTH_tt_Vector3*)&v; }
inline vector DBG_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector DBG_BankOf(OBJ* o) { vector r; OBJ_BankingGet_C(o, (MTH_tt_Vector3*)&r); return r; }

#define DBG_IV(T, off) (*(T*)((char*)m_initVars + (off)))
#define DBG_UNIVL(off) (*(long*)(SCR_go_GetUniverseInit() + (off)))
#define DBG_UNIV(off) (SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + (off))))
#define DBG_KEYNAT(k) (SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)(k), 0, 0)))
#define DBG_PC() ((RS2_PlayerController_libs*)DBG_NAT(0x8))
#define DBG_PAWN() ((RS2_Pawn_Player_libs*)DBG_NAT(0xc))
#define DBG_CAM() ((RS2_Cam_FPS_libs*)DBG_NAT(0x14))
#define DBG_INPUT() ((RS2_InputManager_libs*)DBG_NAT(0x18))
#define DBG_ENEMYMGR() ((RS2_EnemyManager_libs*)DBG_UNIV(0x13e7c))
#define DBG_QUESTMGR() ((RS2_QuestManager_libs*)DBG_UNIV(0x13e94))
#define DBG_SHOPMGR() ((RS2_ShopManager_libs*)DBG_UNIV(0x13e98))
inline unsigned short* DBG_OnOff(long b) { return b ? SCR_string2wstring_C((char*)"ON") : SCR_string2wstring_C((char*)"OFF"); }
#define DBG_ONOFF(b) STR_InsText_W_C(h, -1, DBG_OnOff(b))
#define DBG_HELP(s) STR_Display_W_C((unsigned short*)(s), DBG_VP(vector(0.1f, 0.8f, 0.0f)), 0.0f)
#define DBG_LABEL(s) STR_InsText_W_C(h, 2, (unsigned short*)(s))
#define DBG_VALUE(s) STR_InsText_W_C(h, -1, (unsigned short*)(s))
#define DBG_PRESSED() (IO_JoystickButtonJustPressed_C(0, 4) || IO_JoystickButtonJustPressed_C(0, 0x20))

// NONMATCHING: 96.7% register allocation, spill slots and string-address hoisting only (the original hoists the
// help-text addresses of the last cases into r25-r31 and keeps pad360/padPS2/i/n/zdm/objective on the stack,
// hence its 0x20 bigger frame); logic verified (data flow, branches, both jump tables, calls, constants)
void RS2_DebugMenu_libs::DebugMenu_Display(long line, float y) {
    SCR2CPP_Context ctx(m_scr);
    vector sight;
    vector bank;
    long objective;
    long pad360 = DBG_INPUT()->InputManager_IsPadX360InUse();
    long padPS2 = DBG_INPUT()->InputManager_IsPadPS2InUse();
    long padWii = DBG_INPUT()->InputManager_IsPadWiiInUse();
    if (DBG_VAR(long, 0x24) == 0) {
        return;
    }
    long base = line * 12;
    long count = MTH_IntMin_C(12, 0x35 - base);
    if (DBG_VAR(long, 0x74) == 1) {
        if (line < DBG_VAR(long, 0x50)) {
            STR_Display_W_C((unsigned short*)L">>", DBG_VP(vector(0.85f, 0.05f, 0.0f)), 0.0f);
            if (pad360) {
                STR_Display_W_C((unsigned short*)L"Press_Start", DBG_VP(vector(0.8f, 0.1f, 0.0f)), 0.0f);
            } else if (padPS2) {
                STR_Display_W_C((unsigned short*)L"Press_Start", DBG_VP(vector(0.8f, 0.1f, 0.0f)), 0.0f);
            } else {
                STR_Display_W_C((unsigned short*)L"Press_+", DBG_VP(vector(0.8f, 0.1f, 0.0f)), 0.0f);
            }
        }
        if (line > 0) {
            STR_Display_W_C((unsigned short*)L"<<", DBG_VP(vector(0.05f, 0.05f, 0.0f)), 0.0f);
            if (pad360) {
                STR_Display_W_C((unsigned short*)L"Press_Back", DBG_VP(vector(0.01f, 0.1f, 0.0f)), 0.0f);
            } else if (padPS2) {
                STR_Display_W_C((unsigned short*)L"Press_Select", DBG_VP(vector(0.01f, 0.1f, 0.0f)), 0.0f);
            } else {
                STR_Display_W_C((unsigned short*)L"Press_-", DBG_VP(vector(0.05f, 0.1f, 0.0f)), 0.0f);
            }
        }
    }
    long i = 0;
    if (count > 0) {
    for (; i < count; i++) {
        float ry = 0.05f * (float)i;
        long h = STR_Display_W_C((unsigned short*)L"_:_", (MTH_tt_Vector3*)&P0295_V3(y + 0.2f, 0.05f + ry, 0.0f), 0.0f);
        long row = i + base;
        STR_InsInt_C(h, 0, row);
        long sel = (row == DBG_VAR(long, 0x2c));
        long edit = 0;
        if (DBG_VAR(long, 0x54) != 0 && sel != 0) {
            edit = 1;
        }
        switch (row) {
        case 0:
            if (edit) {
                DBG_IV(long, 0xb4) = (DBG_IV(long, 0xb4) == 0);
                if (DBG_IV(long, 0xb4)) {
                    DBG_PAWN()->PawnPlr_SetHasteMode(1);
                    DBG_PC()->PC_SetGodMode(1);
                    DBG_PAWN()->PawnPlr_SetInfiniteAmmo(1, 1);
                    DBG_VAR(long, 0x48) = 1;
                } else {
                    DBG_PAWN()->PawnPlr_SetHasteMode(0);
                    DBG_PC()->PC_SetGodMode(0);
                    DBG_PAWN()->PawnPlr_SetInfiniteAmmo(0, 0);
                    DBG_VAR(long, 0x48) = 0;
                }
            }
            DBG_LABEL(L"_Cheater");
            DBG_ONOFF(DBG_IV(long, 0xb4));
            if (sel) DBG_HELP(L"Add_Haste_+_God_Mode_+_Infinite_Ammo_+_KillNPC");
            break;
        case 1: {
            long fly = DBG_PC()->PC_Debug_IsFlying();
            if (edit) {
                fly = (fly == 0);
                if (DBG_VAR(long, 0x10) != 0) {
                    MDF_ControlApplySet_C((MDF*)DBG_VAR(long, 0x10), (fly == 0));
                }
                DBG_PC()->PC_Debug_SetFlying(fly);
            }
            DBG_LABEL(L"_Flying");
            DBG_ONOFF(fly);
            break;
        }
        case 12: {
            long hud = DBG_PC()->PC_Debug_DisplayHUD();
            if (edit) {
                hud = (hud == 0);
                ((RS2_Menu_libs*)DBG_UNIV(0x13e80))->Menu_SetMagmaDisplayState(hud);
                DBG_PC()->PC_Debug_SetDisplayHUD(hud);
                if (hud) {
                    ((RS2_MinimapManager_libs*)DBG_UNIV(0x13ea8))->MinimapManager_Show();
                } else {
                    ((RS2_MinimapManager_libs*)DBG_UNIV(0x13ea8))->MinimapManager_Hide();
                }
            }
            DBG_LABEL(L"_HUD");
            DBG_ONOFF(hud);
            break;
        }
        case 13: {
            long arms = DBG_PC()->PC_Debug_DisplayArms();
            if (edit) {
                arms = (arms == 0);
                DBG_PC()->PC_Debug_SetDisplayArms(arms);
                if (arms == 0) {
                    DBG_PAWN()->PawnPlr_HideArmsAndWeapons();
                } else {
                    DBG_PAWN()->PawnPlr_ShowArmsAndWeapons();
                }
            }
            DBG_LABEL(L"_FPS");
            DBG_ONOFF(arms);
            break;
        }
        case 32: {
            long wmp = DBG_PC()->PC_Debug_GetWMPFake();
            if (edit) {
                wmp = (wmp == 0);
                DBG_PC()->PC_EnableWMPFake(wmp);
            }
            DBG_LABEL(L"_WMP_Fake");
            DBG_ONOFF(wmp);
            break;
        }
        case 14: {
            long cd = DBG_PC()->PC_Debug_IsCameraDebugging();
            float fov = DBG_PC()->PC_Debug_GetCameraFOV();
            float hgt = DBG_PC()->PC_Debug_GetCameraHeigth();
            if (edit) {
                cd = (cd == 0);
                DBG_PC()->PC_Debug_SetCameraDebugging(cd);
                if (cd) {
                    fov = 3.14159f * (fov / 2.0f) / 180.0f;
                    DBG_CAM()->CamFPS_SetDebugFOV(fov);
                    DBG_CAM()->CamFPS_SetDebugHeight(hgt);
                }
            }
            DBG_LABEL(L"_Cam_Debug");
            DBG_ONOFF(cd);
            break;
        }
        case 15: {
            long cd = DBG_PC()->PC_Debug_IsCameraDebugging();
            float fov = DBG_PC()->PC_Debug_GetCameraFOV();
            if (edit) {
                if (DBG_VAR(long, 0x58)) {
                    fov = fov + DBG_VAR(float, 0x60);
                    if (fov > 120.0f) fov = 120.0f;
                } else {
                    fov = fov - DBG_VAR(float, 0x60);
                    if (fov < 60.0f) fov = 60.0f;
                }
                if (cd) {
                    float rad = 3.14159f * (fov / 2.0f) / 180.0f;
                    DBG_CAM()->CamFPS_SetDebugFOV(rad);
                }
            }
            DBG_LABEL(L"_Cam_FOV");
            STR_InsFloat_C(h, -1, fov, 1);
            break;
        }
        case 16: {
            long cd = DBG_PC()->PC_Debug_IsCameraDebugging();
            float hgt = DBG_PC()->PC_Debug_GetCameraHeigth();
            if (edit) {
                if (DBG_VAR(long, 0x58)) {
                    hgt = hgt + 0.1f * DBG_VAR(float, 0x60);
                    if (hgt > 2.0f) hgt = 2.0f;
                } else {
                    hgt = hgt - 0.1f * DBG_VAR(float, 0x60);
                    if (hgt < 1.0f) hgt = 1.0f;
                }
                if (cd) {
                    DBG_CAM()->CamFPS_SetDebugHeight(hgt);
                }
            }
            DBG_LABEL(L"_Cam_Height");
            STR_InsFloat_C(h, -1, hgt, 1);
            break;
        }
        case 24: {
            long mode = DBG_PC()->PC_Get3CMode();
            if (edit) {
                if (DBG_VAR(long, 0x58)) {
                    mode = MTH_IntModulo_C(mode + 1, 3);
                    DBG_PC()->PC_Set3CMode(mode);
                } else {
                    mode = mode - 1;
                    if (mode < 0) mode = 2;
                    mode = MTH_IntModulo_C(mode, 3);
                    DBG_PC()->PC_Set3CMode(mode);
                }
            }
            DBG_LABEL(L"_3C//Lock_Mode");
            switch (mode) {
            case 1:
                STR_InsText_W_C(h, 30, (unsigned short*)L"Auto Lock");
                break;
            case 0:
                STR_InsText_W_C(h, 30, (unsigned short*)L"Manual Lock");
                break;
            case 2:
                STR_InsText_W_C(h, 30, (unsigned short*)L"Semi Auto Lock");
                break;
            }
            break;
        }
        case 17: {
            long dodge = DBG_PC()->PC_Debug_GetCanDodge();
            if (edit) {
                dodge = (dodge == 0);
                DBG_PC()->PC_Debug_SetCanDodge(dodge);
            }
            DBG_LABEL(L"_Can_Dodge");
            DBG_ONOFF(dodge);
            break;
        }
        case 18: {
            long shoot = DBG_PC()->PC_GetShootAbility();
            if (edit) {
                shoot = (shoot == 0);
            }
            DBG_LABEL(L"_Can_Shoot");
            DBG_ONOFF(shoot);
            break;
        }
        case 2: {
            long god = DBG_PC()->PC_IsGodMode();
            if (edit) {
                god = (god == 0);
                DBG_PC()->PC_SetGodMode(god);
            }
            DBG_LABEL(L"_God_Mode");
            DBG_ONOFF(god);
            break;
        }
        case 19:
            if (edit) {
                if (DBG_INPUT()->InputManager_GetCrosskeySlashesMode()) {
                    DBG_INPUT()->InputManager_SetCrosskeySlashesMode(0);
                } else {
                    DBG_INPUT()->InputManager_SetCrosskeySlashesMode(1);
                }
            }
            DBG_LABEL(L"_Crosskey_Slashes");
            DBG_ONOFF(DBG_INPUT()->InputManager_GetCrosskeySlashesMode());
            if (sel) DBG_HELP(L"Incompatible_with_WM+");
            break;
        case 11:
            if (edit) {
                if (DBG_INPUT()->InputManager_GetWiimoteCrosskeyStrongSlash()) {
                    DBG_INPUT()->InputManager_SetWiimoteCrosskeyStrongSlash(0);
                } else {
                    DBG_INPUT()->InputManager_SetWiimoteCrosskeyStrongSlash(1);
                }
            }
            DBG_LABEL(L"_Auto_Strong_Slashes");
            DBG_ONOFF(DBG_INPUT()->InputManager_GetWiimoteCrosskeyStrongSlash());
            break;
        case 21: {
            long anim = DBG_PC()->PC_Debug_GetAnimArms();
            if (edit) {
                anim = (anim == 0);
                DBG_PC()->PC_Debug_SetAnimArms(anim);
            }
            if (anim) {
                DBG_PAWN()->PawnPlr_MDF_ActionApplySet(1);
            } else {
                DBG_PAWN()->PawnPlr_WMPMixOFF();
                DBG_PAWN()->PawnPlr_MDF_ActionApplySet(0);
            }
            DBG_LABEL(L"_Animation_of_FPS_arms");
            DBG_ONOFF(anim);
            break;
        }
        case 22: {
            long lift = DBG_PAWN()->PawnPlr_IsSpecialPowerActivated(1);
            if (edit) {
                lift = (lift == 0);
                DBG_PAWN()->PawnPlr_SpecialPowerActivate(1, lift);
            }
            DBG_LABEL(L"_Can_lift");
            DBG_ONOFF(lift);
            break;
        }
        case 6: {
            long inf = DBG_PAWN()->PawnPlr_GetInfiniteAmmo(0);
            if (edit) {
                inf = (inf == 0);
                DBG_PAWN()->PawnPlr_SetInfiniteAmmo(inf, 0);
            }
            DBG_LABEL(L"_Infinite_ammo");
            DBG_ONOFF(inf);
            if (sel) DBG_HELP(L"infinite_ammo_in_inventory");
            break;
        }
        case 3: {
            long haste = DBG_PAWN()->PawnPlr_GetHasteMode();
            if (edit) {
                haste = (haste == 0);
                DBG_PAWN()->PawnPlr_SetHasteMode(haste);
            }
            DBG_LABEL(L"_Haste");
            DBG_ONOFF(haste);
            if (sel) DBG_HELP(L"increased_player_when_C_pressed");
            break;
        }
        case 7: {
            long inf = DBG_PAWN()->PawnPlr_GetInfiniteAmmo(1);
            if (edit) {
                inf = (inf == 0);
                DBG_PAWN()->PawnPlr_SetInfiniteAmmo(inf, 1);
            }
            DBG_LABEL(L"_Infinite_ammo_in_magasine");
            DBG_ONOFF(inf);
            if (sel) DBG_HELP(L"infinite_ammo_in_magasine");
            break;
        }
        case 23: {
            long hide = DBG_PC()->PC_IsHiddenCrosshair();
            if (edit) {
                hide = (hide == 0);
                DBG_PC()->PC_HideCrosshair(hide);
            }
            DBG_LABEL(L"_Hide_crosshair");
            DBG_ONOFF(hide);
            break;
        }
        case 8:
            if (edit) {
                DBG_VAR(long, 0x40) = (DBG_VAR(long, 0x40) == 0);
            }
            if (DBG_VAR(long, 0x40) == 0 && DBG_VAR(long, 0x1c) != 0) {
                ((RS2_Camera3rd_libs*)DBG_NAT(0x1c))->Cam3rd_SetPawn(object());
            }
            DBG_LABEL(L"_Debug_Enemy");
            DBG_ONOFF(DBG_VAR(long, 0x40));
            if (sel) DBG_HELP(L"Watch_enemies_using_a_3rd_person_camera");
            break;
        case 9:
            DBG_LABEL(L"_Enemy_Num");
            if (DBG_VAR(long, 0x40) != 0) {
                long n = DBG_ENEMYMGR()->EnemyManager_GetEnemyActiveCount();
                if (n > 0) {
                    if (edit) {
                        if (DBG_VAR(long, 0x58)) {
                            DBG_VAR(long, 0x44) = DBG_VAR(long, 0x44) + 1;
                        } else {
                            DBG_VAR(long, 0x44) = DBG_VAR(long, 0x44) - 1;
                        }
                    }
                    DBG_VAR(long, 0x44) = MTH_IntMin_C(DBG_VAR(long, 0x44), n - 1);
                    DBG_VAR(long, 0x44) = MTH_IntMax_C(DBG_VAR(long, 0x44), 0);
                    for (long k = 0; k < n; k++) {
                        if (k == DBG_VAR(long, 0x44)) {
                            STR_InsText_W_C(h, k + 30, (unsigned short*)L"(");
                            STR_InsInt_C(h, k + 30, DBG_VAR(long, 0x44));
                            STR_InsText_W_C(h, k + 30, (unsigned short*)L")");
                        } else {
                            STR_InsInt_C(h, k + 30, k);
                        }
                    }
                    object e = DBG_ENEMYMGR()->EnemyManager_GetEnemyActive(DBG_VAR(long, 0x44));
                    if (e.m_handle != 0) {
                        sight = DBG_SightOf((OBJ*)e.m_handle);
                        bank = DBG_BankOf((OBJ*)e.m_handle);
                        if (DBG_VAR(long, 0x1c) != 0) {
                            ((RS2_Camera3rd_libs*)DBG_NAT(0x1c))->Cam3rd_SetPawn(e);
                        }
                    }
                } else {
                    STR_InsText_W_C(h, 30, (unsigned short*)L"-");
                }
            } else {
                STR_InsText_W_C(h, 30, (unsigned short*)L"OFF");
            }
            if (row == DBG_VAR(long, 0x2c)) DBG_HELP(L"With_debug_enemy_mode,_npc_selection");
            break;
        case 4:
            if (edit) {
                DBG_VAR(long, 0x48) = (DBG_VAR(long, 0x48) == 0);
            }
            DBG_LABEL(L"_Kill_NPC_Mode");
            DBG_ONOFF(DBG_VAR(long, 0x48));
            if (sel) DBG_HELP(L"Press_left_during_game_to_kill_all_active_npc");
            break;
        case 5:
            if (edit) {
                DBG_VAR(long, 0x4c) = (DBG_VAR(long, 0x4c) == 0);
            }
            DBG_LABEL(L"_Kill_Drone_Mode");
            DBG_ONOFF(DBG_VAR(long, 0x4c));
            if (sel) DBG_HELP(L"Press_left_during_game_to_kill_all_active_drone");
            break;
        case 25: {
            long gauge = DBG_ENEMYMGR()->EnemyManager_DisplayGaugeGet();
            if (edit) {
                gauge = (gauge == 0);
                DBG_ENEMYMGR()->EnemyManager_DisplayGaugeSet(gauge);
            }
            DBG_LABEL(L"_Npc_Attack_Gauge_");
            DBG_ONOFF(gauge);
            if (sel) DBG_HELP(L"Display_attack_gauge_above_enemies'_head");
            break;
        }
        case 26: {
            long health = DBG_ENEMYMGR()->EnemyManager_DisplayHealthGet();
            if (edit) {
                health = (health == 0);
                DBG_ENEMYMGR()->EnemyManager_DisplayHealthSet(health);
            }
            DBG_LABEL(L"_Npc_Health_");
            DBG_ONOFF(health);
            if (sel) DBG_HELP(L"Display_Health_above_enemies'_head");
            break;
        }
        case 27:
            if (edit) {
                DBG_VAR(long, 0x64) = (DBG_VAR(long, 0x64) == 0);
                Debug_PrintDisplaySet(m_scr, *(object*)&m_obj, DBG_VAR(long, 0x64));
            }
            DBG_LABEL(L"_Screen_LOG");
            DBG_ONOFF(DBG_VAR(long, 0x64));
            break;
        case 20:
            if (edit) {
                if (DBG_VAR(long, 0x70)) {
                    DBG_VAR(long, 0x70) = 0;
                } else {
                    DBG_VAR(long, 0x70) = 1;
                }
                SKL_ActivateLOD_C(DBG_VAR(long, 0x70));
            }
            DBG_LABEL(L"_Skeleton_LOD");
            DBG_ONOFF(DBG_VAR(long, 0x70));
            break;
        case 28: {
            long diff = DBG_PAWN()->PawnPlr_GetDifficultyLevel();
            if (edit) {
                if (DBG_VAR(long, 0x58)) {
                    diff = diff + 1;
                    if (diff > 3) diff = 3;
                }
                if (DBG_VAR(long, 0x5c)) {
                    diff = diff - 1;
                    if (diff < 1) diff = 1;
                }
                DBG_PAWN()->PawnPlr_SetDifficultyLevel(diff);
            }
            switch (diff) {
            case 1:
                DBG_LABEL(L"_Difficulty");
                DBG_VALUE(L"EASY");
                break;
            case 2:
                DBG_LABEL(L"_Difficulty");
                DBG_VALUE(L"NORMAL");
                break;
            case 3:
                DBG_LABEL(L"_Difficulty");
                DBG_VALUE(L"HARD");
                break;
            }
            break;
        }
        default:
            STR_InsInt_C(h, 0, row);
            DBG_LABEL(L"_UNASSIGNED");
            break;
        case 29: {
            long lvl = DBG_UNIVL(0x9c74);
            if (edit) {
                if (DBG_VAR(long, 0x58)) {
                    lvl = lvl + 1;
                    if (lvl > 4) lvl = 4;
                }
                if (DBG_VAR(long, 0x5c)) {
                    lvl = lvl - 1;
                    if (lvl < 0) lvl = 0;
                }
                DBG_UNIVL(0x9c74) = lvl;
            }
            DBG_LABEL(L"_Replay_Level");
            STR_InsInt_C(h, -1, lvl);
            break;
        }
        case 30: {
            long ff = DBG_PAWN()->PawnPlr_GetFFMode();
            if (edit) {
                if (DBG_VAR(long, 0x58)) {
                    ff = ff + 1;
                    if (ff > 2) ff = 0;
                }
                if (DBG_VAR(long, 0x5c)) {
                    ff = ff - 1;
                    if (ff < 0) ff = 2;
                }
                DBG_PAWN()->PawnPlr_SetFFMode(ff);
            }
            switch (ff) {
            case 0:
                DBG_LABEL(L"_Fire_Forget_Mode");
                DBG_VALUE(L"AUTO");
                break;
            case 1:
                DBG_LABEL(L"_Fire_Forget_Mode");
                DBG_VALUE(L"PAINTING");
                break;
            case 2:
                DBG_LABEL(L"_Fire_Forget_Mode");
                DBG_VALUE(L"AUTO+PAINT");
                break;
            }
            break;
        }
        case 31: {
            long shield = DBG_PAWN()->PawnPlr_IsSpecialPowerActivated(3);
            if (edit) {
                shield = (shield == 0);
                DBG_PAWN()->PawnPlr_SpecialPowerActivate(3, shield);
            }
            DBG_LABEL(L"_Shield_Counter");
            DBG_ONOFF(shield);
            break;
        }
        case 10:
            if (edit) {
                DBG_PAWN()->PawnPlr_Kill();
            }
            DBG_LABEL(L"_Kill_Player");
            DBG_VALUE(L"-");
            break;
        case 35: {
            long coll = 0;
            DYN* zdm = (DYN*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_A38, 0x15, 0);
            if (0.75f == DYN_ZDMSizeGet_C(zdm, 0)) {
                coll = 1;
            }
            if (edit) {
                coll = (coll == 0);
                if (coll) {
                    DYN_ZDMSizeSet_C(zdm, 0, DBG_VP(vector(0.75f, 0.75f, 0.75f)));
                    DYN_ZDMLocalPosSet_C(zdm, 0, DBG_VP(vector(0.0f, 0.5f, 0.75f)));
                } else {
                    DYN_ZDMSizeSet_C(zdm, 0, DBG_VP(vector(0.5f, 0.5f, 0.5f)));
                    DYN_ZDMLocalPosSet_C(zdm, 0, DBG_VP(vector(0.0f, 0.0f, 0.5f)));
                }
            }
            DBG_LABEL(L"_New_FPS_Collisions");
            DBG_ONOFF(coll);
            break;
        }
        case 36:
            if (edit) {
                if (DBG_VAR(long, 0x58)) {
                    DBG_VAR(long, 0x98) = DBG_VAR(long, 0x98) + 1;
                    if (DBG_VAR(long, 0x98) > 5) DBG_VAR(long, 0x98) = 5;
                }
                if (DBG_VAR(long, 0x5c)) {
                    DBG_VAR(long, 0x98) = DBG_VAR(long, 0x98) - 1;
                    if (DBG_VAR(long, 0x98) < 3) DBG_VAR(long, 0x98) = 3;
                }
                DBG_QUESTMGR()->QuestManager_SetAllQuest(DBG_VAR(long, 0x98));
            }
            switch (DBG_VAR(long, 0x98)) {
            case 2:
                DBG_LABEL(L"_Quest_Set_All");
                DBG_VALUE(L"-");
                break;
            case 3:
                DBG_LABEL(L"_Quest_Set_All");
                DBG_VALUE(L"UnLock");
                break;
            case 4:
                DBG_LABEL(L"_Quest_Set_All");
                DBG_VALUE(L"Started");
                break;
            case 5:
                DBG_LABEL(L"_Quest_Set_All");
                DBG_VALUE(L"Complete");
                break;
            }
            break;
        case 51: {
            long track = ((RS2_AutoTracking_libs*)DBG_KEYNAT(lbl_1_bss_A3C))->RS2_AutoTracking_IsTrackingActive();
            if (edit) {
                track = (track == 0);
                ((RS2_AutoTracking_libs*)DBG_KEYNAT(lbl_1_bss_A3C))->RS2_AutoTracking_SetTracking(track);
            }
            DBG_LABEL(L"_AutoTracking");
            DBG_ONOFF(track);
            if (sel) DBG_HELP(L"Active_Desactive_AutoTracking");
            break;
        }
        case 52: {
            long rec = ((RS2_AutoTracking_libs*)DBG_KEYNAT(lbl_1_bss_A3C))->RS2_AutoTracking_IsRecordingActive();
            if (edit) {
                ((RS2_AutoTracking_libs*)DBG_KEYNAT(lbl_1_bss_A3C))->RS2_AutoTracking_DebugPause(rec == 0);
            }
            DBG_LABEL(L"_AutoTracking_Recording");
            DBG_ONOFF(rec);
            if (sel) DBG_HELP(L"AutoTracking_Data_Recording");
            break;
        }
        case 40: {
            if (edit) {
                if (DBG_VAR(long, 0x58)) {
                    DBG_IV(long, 0x9c) = DBG_IV(long, 0x9c) + 1;
                }
                if (DBG_VAR(long, 0x5c)) {
                    DBG_IV(long, 0x9c) = DBG_IV(long, 0x9c) - 1;
                    if (DBG_IV(long, 0x9c) < -1) DBG_IV(long, 0x9c) = -1;
                }
            }
            long buf[1];
            SCR_string2unichar_C(buf, (char*)"    ", 1);
            if (DBG_IV(long, 0x9c) == -1) {
                SCR_strappend_s_C(buf, 1, (char*)"-");
            } else {
                SCR_strappend_i_C(buf, 1, DBG_IV(long, 0x9c));
            }
            unsigned short* txt = SCR_string2wstring_C(SCR_unichar2string_C(buf));
            if (DBG_VAR(long, 0x2c) == 40 && DBG_PRESSED()) {
                if (DBG_QUESTMGR()->QuestManager_IsInSpecialChallenge() == 0) {
                    DBG_QUESTMGR()->QuestManager_SetQuestCompleted(DBG_IV(long, 0x9c));
                    DBG_QUESTMGR()->QuestManager_ChangeQuestState(DBG_IV(long, 0x9c), 4);
                }
            }
            DBG_LABEL(L"_Go_to_special_challenge");
            STR_InsText_W_C(h, -1, txt);
            if (sel) DBG_HELP(L"press_1_or_RB_to_start_the_special_challenge");
            break;
        }
        case 38:
            if (edit) {
                DBG_QUESTMGR()->QuestManager_StartedAccessibleQuest();
            }
            DBG_LABEL(L"_Start_Accessible_Quests");
            DBG_VALUE(L"-");
            break;
        case 37:
            if (edit) {
                DBG_QUESTMGR()->QuestManager_SetCurQuestsCompleted();
            }
            DBG_LABEL(L"_Complete_Started_Quests");
            DBG_VALUE(L"-");
            break;
        case 39: {
            long nobj = DBG_QUESTMGR()->QuestManager_Objectives_GetObjNumber();
            if (edit) {
                if (DBG_VAR(long, 0x58)) {
                    DBG_IV(long, 0xa8) = DBG_IV(long, 0xa8) + 1;
                    if (DBG_IV(long, 0xa8) > nobj) DBG_IV(long, 0xa8) = -2;
                }
                if (DBG_VAR(long, 0x5c)) {
                    DBG_IV(long, 0xa8) = DBG_IV(long, 0xa8) - 1;
                    if (DBG_IV(long, 0xa8) < -2) DBG_IV(long, 0xa8) = nobj - 1;
                }
            }
            long rank = DBG_IV(long, 0xa8);
            if (rank > -1) {
                objective = DBG_QUESTMGR()->QuestManager_Objectives_GetObjByRank(rank);
                if (objective == 0) {
                    DBG_IV(long, 0xa8) = -1;
                }
            }
            long buf[1];
            SCR_string2unichar_C(buf, (char*)"    ", 1);
            if (DBG_IV(long, 0xa8) <= -2) {
                SCR_strappend_s_C(buf, 1, (char*)" ");
            } else if (DBG_IV(long, 0xa8) == -1) {
                SCR_strappend_s_C(buf, 1, (char*)"All Currents");
            } else {
                SCR_strappend_i_C(buf, 1, ((RS2_Objective_libs*)SCR_go_GetNativeObject((SCR*)objective))->RS2_Objective_GetID());
            }
            unsigned short* txt = SCR_string2wstring_C(SCR_unichar2string_C(buf));
            if (DBG_VAR(long, 0x2c) == 39 && DBG_PRESSED()) {
                if (DBG_IV(long, 0xa8) == -1) {
                    DBG_QUESTMGR()->QuestManager_Objectives_UpdateCurObjectives();
                } else if (((RS2_Objective_libs*)SCR_go_GetNativeObject((SCR*)objective))->RS2_Objective_GetState() < 3) {
                    ((RS2_Objective_libs*)SCR_go_GetNativeObject((SCR*)objective))->RS2_Objective_Start();
                } else {
                    DBG_QUESTMGR()->QuestManager_Objectives_UpdateCurObjectives();
                }
            }
            if (DBG_IV(long, 0xa8) <= -1) {
                DBG_LABEL(L"_Objective_Update");
                STR_InsText_W_C(h, -1, txt);
                if (sel) DBG_HELP(L"press_1_or_RB_to_update_started_objectives");
            } else {
                DBG_LABEL(L"_Objective_Update");
                STR_InsText_W_C(h, -1, txt);
                if (sel) DBG_HELP(L"press_1_or_RB_to_start_or_update_this_objectives");
            }
            break;
        }
        case 41:
            if (edit) {
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0)))->PawnPlr_AddPickUp(1, 100000000);
            }
            DBG_LABEL(L"_Money x 100.000.000");
            DBG_VALUE(L"-");
            break;
        case 33: {
            long stats = ((RS2_StatManager_libs*)DBG_KEYNAT(lbl_1_bss_A44))->StatManager_IsActive();
            if (edit) {
                stats = (stats == 0);
                ((RS2_StatManager_libs*)DBG_KEYNAT(lbl_1_bss_A44))->StatManager_SetActive(stats);
            }
            DBG_LABEL(L"_Fighting_Stats");
            DBG_ONOFF(stats);
            break;
        }
        case 34: {
            long noob = ((RS2_TutorialManager_libs*)DBG_KEYNAT(lbl_1_bss_A48))->RS2_TutorialManager_GetNotANoob();
            if (edit) {
                noob = (noob == 0);
                ((RS2_TutorialManager_libs*)DBG_KEYNAT(lbl_1_bss_A48))->RS2_TutorialManager_SetNotANoobMode(noob);
            }
            DBG_LABEL(L"_No Tutorial");
            DBG_ONOFF(noob);
            break;
        }
        case 42:
            if (edit) {
                DBG_SHOPMGR()->Reward_UnlockAll();
            }
            DBG_LABEL(L"_Rewards Unlock");
            DBG_VALUE(L"-");
            break;
        case 44: {
            long mini = ((RS2_MinimapManager_libs*)DBG_UNIV(0x13ea8))->MinimapManager_IsActivated();
            if (edit) {
                mini = (mini == 0);
                ((RS2_MinimapManager_libs*)DBG_UNIV(0x13ea8))->MinimapManager_SetActivate(mini);
            }
            DBG_LABEL(L"_Minimap_Activated");
            DBG_ONOFF(mini);
            break;
        }
        case 45: {
            if (edit) {
                if (DBG_VAR(long, 0x58)) {
                    DBG_IV(long, 0xb8) = MTH_IntMin_C(DBG_IV(long, 0xb8) + 1, 7);
                }
                if (DBG_VAR(long, 0x5c)) {
                    DBG_IV(long, 0xb8) = MTH_IntMax_C(DBG_IV(long, 0xb8) - 1, 1);
                }
            }
            long buf[1];
            SCR_string2unichar_C(buf, (char*)"    ", 1);
            SCR_strappend_i_C(buf, 1, DBG_IV(long, 0xb8));
            unsigned short* txt = SCR_string2wstring_C(SCR_unichar2string_C(buf));
            if (DBG_VAR(long, 0x2c) == 45 && DBG_PRESSED()) {
                Universe_ChapterLaunch(m_scr, *(object*)&m_obj, DBG_IV(long, 0xb8));
            }
            DBG_LABEL(L"_Launch_chapter");
            STR_InsText_W_C(h, -1, txt);
            if (sel) DBG_HELP(L"press_1_or_RB_to_launch_the_chapter");
            break;
        }
        case 46:
            if (edit) {
                DBG_UNIVL(0x1417c) = (DBG_UNIVL(0x1417c) == 0);
            }
            DBG_LABEL(L"_AI_Grid_Debug");
            DBG_ONOFF(DBG_UNIVL(0x1417c));
            if (sel) DBG_HELP(L"Allow_visual_debugging_of_AI_Grid");
            break;
        case 47:
            if (edit) {
                DBG_UNIVL(0x14180) = (DBG_UNIVL(0x14180) == 0);
            }
            DBG_LABEL(L"_AI_Grid_Debug_Alpha_Blend");
            DBG_ONOFF(DBG_UNIVL(0x14180));
            if (sel) DBG_HELP(L"Enable_Alpha_Blending_on_AI_Grid");
            break;
        case 48: {
            long slash = ((RS2_Pawn_Player_libs*)DBG_UNIV(0x13e6c))->PawnPlr_IsDebugSlash();
            if (edit) {
                slash = (slash == 0);
                ((RS2_Pawn_Player_libs*)DBG_UNIV(0x13e6c))->PawnPlr_SetDebugSlash(slash);
            }
            DBG_LABEL(L"_Slash_Debug");
            DBG_ONOFF(slash);
            break;
        }
        case 49:
            if (edit) {
                ((RS2_Cam_FPS_libs*)DBG_UNIV(0x13e74))->CamFPS_GetSlashZDE();
                ViD_Reapply_C();
            }
            DBG_LABEL(L"_Slash_Debug_reinit_zde");
            DBG_VALUE(L"-");
            break;
        case 50: {
            long cs = ((RS2_Cam_FPS_libs*)DBG_UNIV(0x13e74))->CamFPS_IsDebugSlash();
            if (edit) {
                cs = (cs == 0);
                ((RS2_Cam_FPS_libs*)DBG_UNIV(0x13e74))->CamFPS_SetDebugSlash(cs);
            }
            DBG_LABEL(L"_Slash_Debug_reinit_cam");
            DBG_ONOFF(cs);
            break;
        }
        case 43:
            if (edit) {
                if (DBG_VAR(long, 0x58)) {
                    DBG_IV(long, 0xa4) = DBG_IV(long, 0xa4) + 1;
                    if (DBG_IV(long, 0xa4) > 7) DBG_IV(long, 0xa4) = 0;
                }
                if (DBG_VAR(long, 0x5c)) {
                    DBG_IV(long, 0xa4) = DBG_IV(long, 0xa4) - 1;
                    if (DBG_IV(long, 0xa4) < 0) DBG_IV(long, 0xa4) = 7;
                }
            }
            switch (DBG_IV(long, 0xa4)) {
            case 0:
                DBG_LABEL(L"_Buy");
                DBG_VALUE(L"-");
                break;
            case 1:
                DBG_LABEL(L"_Buy");
                DBG_VALUE(L"All Buy And Upgrade");
                break;
            case 2:
                DBG_LABEL(L"_Buy");
                DBG_VALUE(L"All Buy");
                break;
            case 3:
                DBG_LABEL(L"_Buy");
                DBG_VALUE(L"All Upgrade");
                break;
            case 4:
                DBG_LABEL(L"_Buy");
                DBG_VALUE(L"All Buy Weapons");
                break;
            case 5:
                DBG_LABEL(L"_Buy");
                DBG_VALUE(L"All Buy Powers");
                break;
            case 6:
                DBG_LABEL(L"_Buy");
                DBG_VALUE(L"All Buy HiddenMoves");
                break;
            case 7:
                DBG_LABEL(L"__Buy");
                DBG_VALUE(L"All Buy FinishKill");
                break;
            }
            if (DBG_VAR(long, 0x2c) == 43 && DBG_IV(long, 0xa4) != 0 && DBG_PRESSED()) {
                switch (DBG_IV(long, 0xa4)) {
                case 1:
                    DBG_SHOPMGR()->Reward_BuyALL();
                    DBG_SHOPMGR()->Reward_UpgradeAllOwned();
                    break;
                case 2:
                    DBG_SHOPMGR()->Reward_BuyALL();
                    break;
                case 3:
                    DBG_SHOPMGR()->Reward_UpgradeAllOwned();
                    break;
                case 4:
                    DBG_SHOPMGR()->Reward_BuyWeapons();
                    break;
                case 5:
                    DBG_SHOPMGR()->Reward_BuyPowers();
                    break;
                case 6:
                    DBG_SHOPMGR()->Reward_BuyHiddenMove();
                    break;
                case 7:
                    DBG_SHOPMGR()->Reward_BuyFK();
                    break;
                }
            }
            break;
        }
        if (row == DBG_VAR(long, 0x2c)) {
            STR_InsText_W_C(h, 0, (unsigned short*)L"/C008080/");
        } else {
            STR_InsText_W_C(h, 0, (unsigned short*)L"/CFFFFFF/");
        }
    }
    }
    if (pad360 != 0 || padPS2 != 0) {
        STR_Display_W_C((unsigned short*)L"Exit_:_LStick_click", DBG_VP(vector(0.05f, 0.9f, 0.0f)), 0.0f);
    } else {
        STR_Display_W_C((unsigned short*)L"Exit_:_Press_2_twice", DBG_VP(vector(0.05f, 0.9f, 0.0f)), 0.0f);
    }
}
