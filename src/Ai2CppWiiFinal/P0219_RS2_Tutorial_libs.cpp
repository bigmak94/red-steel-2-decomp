#include "ai2cpp/interfaces.h"

// Helpers used by the original code (declared locally; not defined here)
long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
long Global_GameIsStarted(SCR* scr, object o);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
object lbl_1_bss_798;  // constructed by this unit's static initializer (fn_1_151D2C)
#define lbl_1_bss_798 (*(OBJ**)&lbl_1_bss_798)
extern unsigned long lbl_1_bss_794;
static unsigned long lbl_1_bss_790[3];
extern char lbl_1_rodata_7468[];
unsigned long LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
struct ZDE;
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE* z, OBJ** out, long n, long flags);
long OBJ_GetModifier(SCR* scr, object a, object b, unsigned long m);
float TIME_GetDT_C();

#define UNIV_SCR(off) (*(SCR**)((char*)SCR_go_GetUniverseInit() + (off)))
#define IV_L(off) (*(long*)((char*)m_initVars + (off)))
#define IV_F(off) (*(float*)((char*)m_initVars + (off)))
#define UNIV_ZDE(off) (*(ZDE**)((char*)SCR_go_GetUniverseInit() + (off)))
#define VARS_L(off) (*(long*)((char*)m_vars + (off)))

class RS2_Hud_libs {
public:
    long Hud_IsInitMagmaDone();
    void Hud_TutorialText_AddToStack(unsigned short* text, float f);
    void Hud_TutorialTooltips_AddToStack(long a, long b, unsigned short* text, float f);
    void Hud_TutorialTooltips_Disable();
    void Hud_TutorialText_Disable();
    void Hud_TutorialText_EmptyStack();
    void Hud_TutorialTooltips_Success(long a);
    void Hud_TutorialTooltips_Failed(long a);
    void Hud_RequestFadeOut();
    void Hud_RegisterForTooltip(object o, long a);
};

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};

class RS2_PlayerController_libs {
public:
    long PC_Get3CMode();
    long PC_GetSlashAbility();
    void PC_SetSlashAbility(long v);
};

class RS2_TutorialManager_libs {
public:
    void RS2_TutorialManager_DestroyTrainingDummy();
    object RS2_TutorialManager_GetTrainingDummy();
};

class RS2_Tutorial_Dummy_libs : public SCR2CPP_BaseModel {
public:
    virtual ~RS2_Tutorial_Dummy_libs();
    virtual long Actor_IsActive();
    object DummyTuto_ToolHelperGet();
};

class RS2_Menu_libs {
public:
    long Menu_CurrentMagmaContext();
};

class RS2_InputManager_libs {
public:
    long InputManager_GetContext();
};

class RS2_ShopManager_libs {
public:
    long RS2_ShopManager_IsRewardUnlocked(long a, long b);
    void RS2_ShopManager_RewardUnLock(long a, long b);
};

class RS2_Tutorial_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    char m_pad18[0x14];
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
    long RS2_Tutorial_Callbacks_Init(SCR*);
    static void RS2_Tutorial_Callbacks_StaticInit();
    void RS2_Tutorial_CheckInterruptingState();
    long RS2_Tutorial_CheckPoint_Init(SCR*);
    long RS2_Tutorial_Functions_Init(SCR*);
    static void RS2_Tutorial_CheckPoint_StaticInit();
    void RS2_Tutorial_CompleteTutorial();
    static void RS2_Tutorial_Functions_StaticInit();
    long RS2_Tutorial_GetFather(long);
    long RS2_Tutorial_GetHiddenMoveID();
    long RS2_Tutorial_GetID();
    long RS2_Tutorial_GetState();
    unsigned short* RS2_Tutorial_GetText(unsigned long, long);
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

long RS2_Tutorial_libs::Tutorial_IsLaunchAllowed() {
    SCR2CPP_Context ctx(m_scr);
    long r30 = 0;
    long r31 = 0;
    if (((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_IsInitMagmaDone()) {
        if (((RS2_LoadingManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e88)))->RS2_LoadingManager_IsLoadingfinished()) {
            r31 = 1;
        }
    }
    if (r31 != 0) {
        if (Global_GameIsStarted(m_scr, *(object*)&m_obj)) {
            r30 = 1;
        }
    }
    return r30;
}

void RS2_Tutorial_libs::RS2_Tutorial_Functions_Init() {
    SCR2CPP_Context ctx(m_scr);
    if (VARS_L(0) != 0) {
        IV_L(0x34) = 0;
    } else {
        IV_L(0x34) = 1;
    }
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    IV_L(0x68) = 0;
    IV_L(0x334) = -1;
    IV_L(0x338) = -1;
    IV_L(0x33c) = -1;
    IV_L(0x340) = -1;
    IV_L(0x344) = -1;
    switch (IV_L(0x30)) {
    case 5: case 6: case 8: case 10: case 12: case 16: case 17: case 18: case 20: case 21: case 22: case 23:
        IV_L(0x68) = 1;
        break;
    default:
        break;
    }
}

long RS2_Tutorial_libs::RS2_Tutorial_GetState() {
    SCR2CPP_Context ctx(m_scr);
    long r = IV_L(0x34);
    return r;
}

void RS2_Tutorial_libs::RS2_Tutorial_SetState(long v) {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0x34) = v;
    IV_F(0x38) = 0.5f;
}

long RS2_Tutorial_libs::RS2_Tutorial_GetID() {
    SCR2CPP_Context ctx(m_scr);
    long r = IV_L(0x30);
    return r;
}

long RS2_Tutorial_libs::RS2_Tutorial_GetFather(long idx) {
    SCR2CPP_Context ctx(m_scr);
    long r = *(long*)((char*)m_vars + idx * 4 + 4);
    return r;
}

void RS2_Tutorial_libs::RS2_Tutorial_SetFather(long idx, long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + idx * 4 + 4) = v;
}

long RS2_Tutorial_libs::RS2_Tutorial_NeedsDummy() {
    SCR2CPP_Context ctx(m_scr);
    long r = IV_L(0x68);
    return r;
}

long RS2_Tutorial_libs::RS2_Tutorial_GetHiddenMoveID() {
    SCR2CPP_Context ctx(m_scr);
    long r = VARS_L(0x18);
    return r;
}

void RS2_Tutorial_libs::RS2_Tutorial_NotifyPlayerAction(long v) {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0x80) = 1;
    IV_L(0x84) = v;
}

void RS2_Tutorial_libs::RS2_Tutorial_MessageSet(unsigned long id, long a, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (id != 0xFFFFFFFF) {
        unsigned short* text = RS2_Tutorial_GetText(id, a);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialText_AddToStack(text, f);
    }
    if (f == -1.0f) {
        IV_L(0x334) = id;
        IV_L(0x338) = a;
    } else {
        IV_L(0x334) = -1;
        IV_L(0x338) = -1;
    }
}

void RS2_Tutorial_libs::RS2_Tutorial_ToolTipSet(unsigned long id, long a, long b, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (id == 0) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialTooltips_AddToStack(0, b, (unsigned short*)lbl_1_rodata_7468, f);
    } else if (id != 0xFFFFFFFF) {
        unsigned short* text = RS2_Tutorial_GetText(id, a);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialTooltips_AddToStack(0, b, text, f);
    }
    if (f == -1.0f && id != 0xFFFFFFFF) {
        IV_L(0x33c) = id;
        IV_L(0x340) = a;
        IV_L(0x344) = b;
    } else {
        IV_L(0x33c) = -1;
        IV_L(0x340) = -1;
        IV_L(0x344) = -1;
    }
}

void RS2_Tutorial_libs::RS2_Tutorial_CompleteTutorial() {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0x34) = 4;
}

void RS2_Tutorial_libs::RS2_Tutorial_CompleteAfterPotentialSplashScreen() {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0x70) = 0;
    if (IV_L(0x88) != 0) {
        IV_L(0x88) = 0;
        VARS_L(0x24) = 0;
    }
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13908) = 1;
    IV_L(0x34) = 5;
    if (IV_L(0x68) != 0) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialTooltips_Disable();
    }
    for (long i = 0; i < 3; i++) {
        if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + 0x8c + i * 0xe0))) {
            SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + 0x8c + i * 0xe0));
        }
    }
}

void RS2_Tutorial_libs::RS2_Tutorial_ResetTutorial() {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0x50) = 0;
    IV_L(0x64) = 0;
    IV_L(0x34) = 2;
}

void RS2_Tutorial_libs::RS2_Tutorial_DestroyTrainingDummy() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_TutorialManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_798, 0, 0)))->RS2_TutorialManager_DestroyTrainingDummy();
}

long RS2_Tutorial_libs::RS2_Tutorial_GetSlash() {
    SCR2CPP_Context ctx(m_scr);
    long r = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e70)))->PC_GetSlashAbility();
    return r;
}

void RS2_Tutorial_libs::RS2_Tutorial_SetSlash(long v) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e70)))->PC_SetSlashAbility(v);
}

void RS2_Tutorial_libs::RS2_Tutorial_BanSlashTimer() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_Tutorial_GetSlash() == 0) {
        if (VARS_L(0x20) != 0) {
            if (IV_F(0x330) <= 0.0f) {
                RS2_Tutorial_SetSlash(1);
                VARS_L(0x20) = 0;
            } else {
                float dt = TIME_GetDT_C();
                IV_F(0x330) = IV_F(0x330) - dt;
            }
        }
    }
}

void RS2_Tutorial_libs::RS2_Tutorial_SetBanSlashTimer(long v) {
    SCR2CPP_Context ctx(m_scr);
    RS2_Tutorial_SetSlash(0);
    VARS_L(0x20) = 1;
    IV_F(0x330) = (float)v;
}

long RS2_Tutorial_libs::RS2_Tutorial_IsPlayerInZDE() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Menu_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e80)))->Menu_CurrentMagmaContext()) {
        if (((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e78)))->InputManager_GetContext() == 7) {
            return 0;
        }
    }
    OBJ* obj = OBJ_MDFGet_C(m_obj, 0x13, 0);
    if (obj != 0) {
        OBJ* arr[5];
        arr[0] = 0; arr[1] = 0; arr[2] = 0; arr[3] = 0; arr[4] = 0;
        long count = ZDE_ZdeMdfGetAllOverlaps_C((ZDE*)obj, arr, 5, 4);
        if (count > 0) {
            for (long i = 0; i < count; i++) {
                if (OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)&arr[i], lbl_1_bss_794)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

long RS2_Tutorial_libs::RS2_Tutorial_IsModelInCamZDE() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* obj = OBJ_MDFGet_C(m_obj, 0x13, 0);
    if (obj != 0) {
        OBJ* arr[5];
        arr[0] = 0; arr[1] = 0; arr[2] = 0; arr[3] = 0; arr[4] = 0;
        long count = ZDE_ZdeMdfGetAllOverlaps_C(UNIV_ZDE(0x13e74), arr, 5, 4);
        if (count > 0) {
            for (long i = 0; i < count; i++) {
                if (OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)&arr[i], lbl_1_bss_790[0])) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void RS2_Tutorial_libs::RS2_Tutorial_HudDisplayOff() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialText_Disable();
}

void RS2_Tutorial_libs::RS2_Tutorial_CleanTextOnHUD() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialText_EmptyStack();
}

void RS2_Tutorial_libs::RS2_Tutorial_HudDisplay(unsigned long id, long a, float unused, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (a > -1) {
        unsigned short* text = RS2_Tutorial_GetText(id, a);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialText_AddToStack(text, f);
    }
}

void RS2_Tutorial_libs::RS2_Tutorial_GiveReward(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    if (a != 0) {
        if (!((RS2_ShopManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e98)))->RS2_ShopManager_IsRewardUnlocked(a, b)) {
            ((RS2_ShopManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e98)))->RS2_ShopManager_RewardUnLock(a, b);
        }
    }
}

void RS2_Tutorial_libs::RS2_Tutorial_CheckInterruptingState() {
    SCR2CPP_Context ctx(m_scr);
    long r31 = 0;
    if (IV_L(0x70) != 0) {
        if (RS2_Tutorial_Tests_IsDummyDestroy() == 0) {
            if (RS2_Tutorial_Tests_IsPlayerInDummyRange() == 0) {
                r31 = 2;
            } else if (IV_L(0x6c) != 2) {
                if (RS2_Tutorial_Tests_LockTarget_Is_A_Dummy() == 0) {
                    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e70)))->PC_Get3CMode() != 2) {
                        r31 = 1;
                    }
                }
            }
        }
    }
    if (IV_L(0x6c) != r31 && IV_L(0x6c) != 2) {
        if (r31 == 2) {
            unsigned short* text = RS2_Tutorial_GetText(0x95302416, 4);
            ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialTooltips_AddToStack(0, 0x3e8, text, -1.0f);
            ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialText_Disable();
        } else if (r31 == 1) {
            unsigned short* text = RS2_Tutorial_GetText(0x95302416, 5);
            ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialTooltips_AddToStack(0, 0x3c, text, -1.0f);
            ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialText_Disable();
        } else {
            if ((unsigned long)IV_L(0x334) != 0xFFFFFFFF) {
                RS2_Tutorial_HudDisplay((unsigned long)IV_L(0x334), IV_L(0x338), 0.0f, -1.0f);
            } else {
                ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialText_Disable();
            }
            if ((unsigned long)IV_L(0x33c) != 0xFFFFFFFF) {
                unsigned short* text = RS2_Tutorial_GetText((unsigned long)IV_L(0x33c), IV_L(0x340));
                ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialTooltips_AddToStack(0, IV_L(0x344), text, -1.0f);
            }
        }
    }
    IV_L(0x6c) = r31;
}

object DummyTuto_ToolHelperGet_unused_guard_never_called();

// NONMATCHING: 95.4% stack slots of the two object temporaries are swapped and the Actor_IsActive branch sense is inverted
long RS2_Tutorial_libs::RS2_Tutorial_InitDummy() {
    SCR2CPP_Context ctx(m_scr);
    if (VARS_L(0x24) != 0) {
        return 1;
    }
    if (IV_L(0x68) == 0) {
        goto RET1;
    }
    if (IV_L(0x88) == 0) {
        object d = ((RS2_TutorialManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_798, 0, 0)))->RS2_TutorialManager_GetTrainingDummy();
        IV_L(0x88) = (long)d.m_handle;
    }
    if (IV_L(0x88) == 0) {
        goto RET0;
    }
    if (VARS_L(0x24) == 0) {
        VARS_L(0x24) = (long)OBJ_MDFGet_C((OBJ*)IV_L(0x88), 0, 0);
    }
    if (((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)VARS_L(0x24)))->Actor_IsActive() != 0) {
        object t = ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)VARS_L(0x24)))->DummyTuto_ToolHelperGet();
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_RegisterForTooltip(t, 0);
        goto RET1;
    }
RET0:
    return 0;
RET1:
    return 1;
}

void RS2_Tutorial_libs::RS2_Tutorial_Start() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Tutorial_InitDummy();
    IV_L(0x74) = 1;
    IV_L(0x78) = 0;
    IV_L(0x34) = 3;
}

void RS2_Tutorial_libs::RS2_Tutorial_Play() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Tutorial_CheckInterruptingState();
}

void RS2_Tutorial_libs::RS2_Tutorial_Stop() {
    SCR2CPP_Context ctx(m_scr);
    if (IV_L(0x34) == 3) {
        IV_L(0x34) = 2;
    }
    IV_L(0x6c) = 0;
    RS2_Tutorial_HudDisplayOff();
    if (IV_L(0x88) != 0) {
        IV_L(0x88) = 0;
        VARS_L(0x24) = 0;
    }
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialTooltips_Disable();
}

void RS2_Tutorial_libs::RS2_Tutorial_NotifyGoodHit() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialTooltips_Success(0);
}

void RS2_Tutorial_libs::RS2_Tutorial_NotifyWrongHit() {
    SCR2CPP_Context ctx(m_scr);
    if (IV_L(0x7c) != 0) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_TutorialTooltips_Failed(0);
    }
}

void RS2_Tutorial_libs::RS2_SetFadeOutRequest(long v) {
    SCR2CPP_Context ctx(m_scr);
    VARS_L(0x28) = v;
    if (VARS_L(0x28) != 0) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e84)))->Hud_RequestFadeOut();
    }
}

void RS2_Tutorial_libs::RS2_Tutorial_SetHiddenMove(long v) {
    SCR2CPP_Context ctx(m_scr);
    VARS_L(0x18) = v;
}

void RS2_Tutorial_libs::RS2_Tutorial_Functions_StaticInit() {
    unsigned long* p = (unsigned long*)&lbl_1_bss_790[0];
    p[2] = LOA_pt_KeySearchRealAddress(0x7e305cce, 0);
    p[1] = 0x10000136;
    p[0] = 0x10000066;
}

long RS2_Tutorial_libs::RS2_Tutorial_Functions_Init(SCR*) {
    return 0;
}

void RS2_Tutorial_libs::RS2_Tutorial_Public_StaticInit() {}

long RS2_Tutorial_libs::RS2_Tutorial_Public_Init(SCR*) {
    return 0;
}
