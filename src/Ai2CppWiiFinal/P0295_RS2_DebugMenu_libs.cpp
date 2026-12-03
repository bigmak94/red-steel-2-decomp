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

extern SCR_tt_Function_* lbl_1_bss_A40;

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
