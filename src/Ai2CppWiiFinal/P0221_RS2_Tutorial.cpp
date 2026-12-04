#include "ai2cpp/interfaces.h"

class RS2_Tutorial_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    void* m_f18;    // 0x18
    void* m_f1C;    // 0x1C
    void* m_f20;    // 0x20
    void* m_f24;    // 0x24
    void* m_f28;    // 0x28
    RS2_Tutorial_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Tutorial_libs();
    virtual void RS2_Tutorial_Functions_Init();
    virtual void RS2_Tutorial_CompleteAfterPotentialSplashScreen();
    virtual void RS2_Tutorial_ResetTutorial();
    virtual void RS2_Tutorial_DestroyTrainingDummy();
    virtual long RS2_Tutorial_GetSlash();
    virtual void RS2_Tutorial_SetSlash(long);
    virtual void RS2_Tutorial_BanSlashTimer();
    virtual void RS2_Tutorial_SetBanSlashTimer(long);
    virtual long RS2_Tutorial_IsPlayerInZDE();
    virtual long RS2_Tutorial_IsModelInCamZDE();
    virtual void RS2_Tutorial_HudDisplayOff();
    virtual void RS2_Tutorial_CleanTextOnHUD();
    virtual void RS2_Tutorial_HudDisplay(unsigned long, long, float, float);
    virtual void RS2_Tutorial_GiveReward(long, long);
    virtual long RS2_Tutorial_InitDummy();
    virtual void RS2_Tutorial_Start();
    virtual void RS2_Tutorial_Play();
    virtual void RS2_Tutorial_Stop();
    virtual void RS2_Tutorial_NotifyGoodHit();
    virtual void RS2_Tutorial_NotifyWrongHit();
    virtual void RS2_SetFadeOutRequest(long);
    virtual void RS2_Tutorial_SetHiddenMove(long);
    virtual long RS2_Tutorial_Tests_GetStrongSlash();
    virtual long RS2_Tutorial_Tests_GetWiiMoteOutOfScreen();
    virtual long RS2_Tutorial_Tests_GetLightSlash();
    virtual long RS2_Tutorial_Tests_PreLockTarget_Is_A_Dummy();
    virtual long RS2_Tutorial_Tests_LockTarget_Is_A_Dummy();
    virtual long RS2_Tutorial_Tests_IsPlayerInDummyRange();
    virtual long RS2_Tutorial_Tests_IsDummyDestroy();
    virtual long RS2_Tutorial_Tests_PreLockTarget_Is_A_WoodMan();
    virtual long RS2_Tutorial_Tests_LockTarget_Is_A_WoodMan();
    virtual long RS2_Tutorial_Tests_Input_A();
    virtual long RS2_Tutorial_Tests_Input_B();
    virtual long RS2_Tutorial_Tests_Input_C();
    virtual long RS2_Tutorial_Tests_Input_Z();
    virtual long RS2_Tutorial_Tests_Action_PowerCharge();
    virtual long RS2_Tutorial_Tests_Action_PowerCharged();
    virtual long RS2_Tutorial_Tests_Action_Lift();
    virtual long RS2_Tutorial_Tests_Action_EQ();
    virtual long RS2_Tutorial_Tests_Action_SW();
    virtual long RS2_Tutorial_Tests_Action_FFTarget();
    virtual long RS2_Tutorial_Tests_Action_FFShoot();
    virtual long RS2_Tutorial_IsPadWiiInUse();
    virtual long RS2_Tutorial_Tests_DodgeSide();
    virtual long RS2_Tutorial_Tests_PlayerIsMoving();
    virtual long RS2_Tutorial_Tests_IsAimed(object);
    virtual long RS2_Tutorial_Tests_IsGunActivated();
    virtual long RS2_Tutorial_Tests_IsBreakableDestroyed(object);
    virtual long RS2_Tutorial_Tests_GetVeritalSlash();
    virtual long RS2_Tutorial_Tests_GetHorizontalSlash();
    virtual float RS2_Tutorial_Tests_GetAttackID();
    virtual long RS2_Tutorial_Tests_EnoughParry();
    virtual long RS2_Tutorial_Tests_EnoughSlashDir();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long RS2_Tutorial_Functions_Init(SCR*);
    long RS2_Tutorial_Callbacks_Init(SCR*);
    static void RS2_Tutorial_Callbacks_StaticInit();
    void RS2_Tutorial_CheckInterruptingState();
    long RS2_Tutorial_CheckPoint_Init(SCR*);
    static void RS2_Tutorial_CheckPoint_StaticInit();
    void RS2_Tutorial_CompleteTutorial();
    static long RS2_Tutorial_Functions_StaticInit();
    long RS2_Tutorial_GetFather(long);
    long RS2_Tutorial_GetHiddenMoveID();
    long RS2_Tutorial_GetID();
    long RS2_Tutorial_GetState();
    long RS2_Tutorial_GetText(unsigned long, long);
    long RS2_Tutorial_LastInit(ViD_tt_Stock_&);
    void RS2_Tutorial_MessageSet(unsigned long, long, float);
    long RS2_Tutorial_NeedsDummy();
    void RS2_Tutorial_NotifyPlayerAction(long);
    long RS2_Tutorial_Public_Init(SCR*);
    static void RS2_Tutorial_Public_StaticInit();
    void RS2_Tutorial_SetFather(long, long);
    void RS2_Tutorial_SetState(long);
    long RS2_Tutorial_Tests_Action_ShieldCounter();
    long RS2_Tutorial_Tests_GetDummyState();
    long RS2_Tutorial_Tests_Init(SCR*);
    static long RS2_Tutorial_Tests_StaticInit();
    void RS2_Tutorial_ToolTipSet(unsigned long, long, long, float);
    static long TRIGGER_RS2_Tutorial_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Tutorial_OnDestroy(void*, ViD_tt_Stock_&);
    long Tutorial_IsLaunchAllowed();
    long Tutorial_OnDestroy(ViD_tt_Stock_&);
    void Tutorial_ReinitTimer(long);
    void Tutorial_SetTimer(long, float);
    long Tutorial_WaitForTimerThenLoop(float, long);
    long Tutorial_WaitForTimer(float, long);
    long Tutorial_WaitForTwoTimer(long, long);
};
struct RS2_Hud_libs_dummy_unused;
float TIME_GetDT_C();
void* SCR_go_GetUniverseInit();
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long);
struct SCR_tt_Function_;
void SCR_TrackCurChange_C(SCR_tt_Function_*);
SCR* OBJ_MDFGet_C(OBJ*, long, long);
void* SCR_go_GetNativeObject(SCR*);

object lbl_1_bss_7C4;  // constructed by this unit's static initializer (fn_1_153C58)
#define lbl_1_bss_7C4 (*(void**)&lbl_1_bss_7C4)
static void* lbl_1_bss_7C0;

class RS2_Hud_libs {
public:
    long Hud_TutorialText_SplashScreen_IsOpen();
    void Hud_TutorialTooltips_Disable();
    void Hud_RequestFadeOut();
    void Hud_RequestFadeIn();
    long Hud_IsFadeOutFinished();
    long Hud_IsFadeInFinished();
};
class RS2_Tutorial_Dummy_libs {
public:
    long DummyTuto_IsWaitingForFadeIn();
    void DummyTuto_NotifyFadeOutEnd();
    void DummyTuto_NotifyFadeInEnd();
};
class RS2_TutorialManager_libs {
public:
    long RS2_TutorialManager_IsPaused();
};


class RS2_Tutorial : public RS2_Tutorial_libs {
public:
    void* m_vars;   // 0x2C
    void* m_initVars;   // 0x30
    void* m_staticVars;   // 0x34
    RS2_Tutorial(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    // dtor declared first: it is defined in this file, so the vtable and its @64@12@ thunks are emitted here (overrides keep their slots)
    virtual ~RS2_Tutorial();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    static RS2_Tutorial* Create(SCR*);
    static long TRACK_RS2_Tutorial_Init(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Loop(void*, unsigned long);
    long _RS2_Tutorial_Init();
    long _RS2_Tutorial_Loop();
};

#define UNIV_HUD() ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))

long RS2_Tutorial::_RS2_Tutorial_Init() {
    if (SCR_i_GetMetaLabel() != 1) {
        SCR_SetMetaLabel(1);
    }
    if (Tutorial_IsLaunchAllowed() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_7C0);
    return 2;
}

long RS2_Tutorial::_RS2_Tutorial_Loop() {
    RS2_Tutorial_BanSlashTimer();
    RS2_TutorialManager_libs* mgr = (RS2_TutorialManager_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)lbl_1_bss_7C4, 0, 0));
    if (mgr->RS2_TutorialManager_IsPaused()) {
        goto R2;
    }
    if (UNIV_HUD()->Hud_TutorialText_SplashScreen_IsOpen()) {
        UNIV_HUD()->Hud_TutorialTooltips_Disable();
        return 4;
    }
    if (*(float*)((char*)m_initVars + 0x38) > 0.0f) {
        float dt = TIME_GetDT_C();
        *(float*)((char*)m_initVars + 0x38) = *(float*)((char*)m_initVars + 0x38) - dt;
        if (*(float*)((char*)m_initVars + 0x38) > 0.0f) {
            return 4;
        }
    }
    if (*(long*)((char*)m_vars + 0x28) == 0 && *(long*)((char*)m_vars + 0x2c) == 0 && *(void**)((char*)m_vars + 0x24) != 0) {
        if (((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0x24)))->DummyTuto_IsWaitingForFadeIn()) {
            *(long*)((char*)m_vars + 0x28) = 1;
            UNIV_HUD()->Hud_RequestFadeOut();
        }
    }
    if (*(long*)((char*)m_vars + 0x28) != 0) {
        if (UNIV_HUD()->Hud_IsFadeOutFinished()) {
            *(long*)((char*)m_vars + 0x28) = 0;
            *(long*)((char*)m_vars + 0x2c) = 1;
            UNIV_HUD()->Hud_TutorialTooltips_Disable();
            UNIV_HUD()->Hud_RequestFadeIn();
            if (RS2_Tutorial_InitDummy()) {
                ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0x24)))->DummyTuto_NotifyFadeOutEnd();
            }
        }
        return 4;
    }
    if (*(long*)((char*)m_vars + 0x2c) == 0) {
        goto L_STATE;
    }
    if (UNIV_HUD()->Hud_IsFadeInFinished()) {
        *(long*)((char*)m_vars + 0x28) = 0;
        *(long*)((char*)m_vars + 0x2c) = 0;
        *(long*)((char*)m_initVars + 0x74) = 1;
        if (RS2_Tutorial_InitDummy()) {
            ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0x24)))->DummyTuto_NotifyFadeInEnd();
        }
    }
    if (*(long*)((char*)m_initVars + 0x34) == 3) {
        if (RS2_Tutorial_IsPlayerInZDE() != 0 || RS2_Tutorial_NeedsDummy()) {
            RS2_Tutorial_Play();
        } else {
            RS2_Tutorial_Stop();
        }
    }
    return 4;
L_STATE:
    if (*(long*)((char*)m_initVars + 0x34) == 2) {
        if (RS2_Tutorial_IsPlayerInZDE()) {
            RS2_Tutorial_Start();
        }
        goto R2;
    }
    if (*(long*)((char*)m_initVars + 0x34) == 3) {
        if (RS2_Tutorial_IsPlayerInZDE() != 0 || RS2_Tutorial_NeedsDummy()) {
            RS2_Tutorial_Play();
        } else {
            RS2_Tutorial_Stop();
        }
        goto R2;
    }
    if (*(long*)((char*)m_initVars + 0x34) == 4) {
        if (!UNIV_HUD()->Hud_TutorialText_SplashScreen_IsOpen()) {
            RS2_Tutorial_CompleteAfterPotentialSplashScreen();
        }
    }
R2:
    return 2;
}

RS2_Tutorial* RS2_Tutorial::Create(SCR* scr) {
    return new RS2_Tutorial(scr);
}
long RS2_Tutorial::TRACK_RS2_Tutorial_Init(void* self, unsigned long) {
    return ((RS2_Tutorial*)self)->_RS2_Tutorial_Init();
}
long RS2_Tutorial::TRACK_RS2_Tutorial_Loop(void* self, unsigned long) {
    return ((RS2_Tutorial*)self)->_RS2_Tutorial_Loop();
}
RS2_Tutorial::RS2_Tutorial(SCR* scr) : RS2_Tutorial_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_Tutorial::~RS2_Tutorial() {}
void RS2_Tutorial::StaticInit() {
    RS2_Tutorial_libs::StaticInit();
    lbl_1_bss_7C4 = LOA_pt_KeySearchRealAddress(0x7e305cce, 0);
    lbl_1_bss_7C0 = LOA_pt_KeySearchRealAddress(0x7e305cdf, 0);
}
void RS2_Tutorial::Init(SCR* scr) {
}
