#include "ai2cpp/interfaces.h"

#define FLD(T, base, off) (*(T*)((char*)(base) + (off)))

extern void* lbl_1_bss_260;

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* s);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);

class RS2_Hud_libs {
public:
    void Hud_TutorialTooltips_Multi_Disable();
    void Hud_TutorialTooltips_Multi_DisableLine(long l);
    void Hud_TutorialTooltips_Multi_Enable(long l);
    void Hud_TutorialTooltips_Multi_Success(long l);
    void Hud_TutorialTooltips_Multi_SetLine(long a, long b, unsigned short* t);
    long Hud_TutorialText_SplashScreen_IsOpen();
    void Hud_TutorialText_SplashScreen_Open(long a, unsigned short* b, unsigned short* c);
};

class RS2_Tutorial_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    char pad0C[0x38 - 0xC];
    RS2_Tutorial_libs(SCR* scr);
    virtual ~RS2_Tutorial_libs();
    virtual long RS2_Tutorial_Functions_Init();
    virtual void RS2_Tutorial_CompleteAfterPotentialSplashScreen();
    virtual void RS2_Tutorial_ResetTutorial();
    virtual void RS2_Tutorial_DestroyTrainingDummy();
    virtual long RS2_Tutorial_GetSlash();
    virtual void RS2_Tutorial_SetSlash(long s);
    virtual long RS2_Tutorial_BanSlashTimer();
    virtual void RS2_Tutorial_SetBanSlashTimer(long t);
    virtual long RS2_Tutorial_IsPlayerInZDE();
    virtual long RS2_Tutorial_IsModelInCamZDE();
    virtual void RS2_Tutorial_HudDisplayOff();
    virtual void RS2_Tutorial_CleanTextOnHUD();
    virtual void RS2_Tutorial_HudDisplay(unsigned long id, long a, float b, float c);
    virtual void RS2_Tutorial_GiveReward(long a, long b);
    virtual void RS2_Tutorial_InitDummy();
    virtual void RS2_Tutorial_Start();
    virtual void RS2_Tutorial_Play();
    virtual void RS2_Tutorial_Stop();
    virtual void RS2_Tutorial_NotifyGoodHit();
    virtual void RS2_Tutorial_NotifyWrongHit();
    virtual void RS2_SetFadeOutRequest(long a);
    virtual void RS2_Tutorial_SetHiddenMove(long a);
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
    virtual long RS2_Tutorial_Tests_IsAimed(object o);
    virtual long RS2_Tutorial_Tests_IsGunActivated();
    virtual long RS2_Tutorial_Tests_IsBreakableDestroyed(object o);
    virtual long RS2_Tutorial_Tests_GetVeritalSlash();
    virtual long RS2_Tutorial_Tests_GetHorizontalSlash();
    virtual long RS2_Tutorial_Tests_GetAttackID();
    virtual long RS2_Tutorial_Tests_EnoughParry();
    virtual long RS2_Tutorial_Tests_EnoughSlashDir();
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual long Actor_CheckpointPersistancy();
    void RS2_Tutorial_CompleteTutorial();
    void Tutorial_ReinitTimer(long t);
    long Tutorial_WaitForTimer(float t, long n);
    long Tutorial_WaitForTwoTimer(long a, long b);
    unsigned short* RS2_Tutorial_GetText(unsigned long id, long n);
};

class RS2_Tutorial : public RS2_Tutorial_libs {
public:
    RS2_Tutorial(SCR* scr);
    virtual ~RS2_Tutorial();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

class RS2_Tutorial_Power_Earthquake_libs : public RS2_Tutorial {
public:
    void* m_vars;          // 0x38
    void* m_initVars;      // 0x3C
    void* m_staticVars;    // 0x40
    long m_functionsInit;  // 0x44

    RS2_Tutorial_Power_Earthquake_libs(SCR* scr);
    virtual ~RS2_Tutorial_Power_Earthquake_libs();
    static void RS2_Tutorial_Power_Earthquake_Functions_StaticInit();
    long RS2_Tutorial_Power_Earthquake_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual long RS2_Tutorial_Functions_Init();
    virtual void RS2_Tutorial_Start();
    virtual void RS2_Tutorial_Play();
    void RS2_Tutorial_Power_EQ_Wait();
    void RS2_Tutorial_Power_EQ_TestResult();
    void RS2_Tutorial_Power_EQ_Charge();
};

long RS2_Tutorial_Power_Earthquake_libs::RS2_Tutorial_Functions_Init() {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_initVars, 0x30) = 0x15;
    FLD(long, m_initVars, 0x70) = 1;
    RS2_Tutorial_libs::RS2_Tutorial_Functions_Init();
}

void RS2_Tutorial_Power_Earthquake_libs::RS2_Tutorial_Start() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Tutorial_libs::RS2_Tutorial_Start();
    Tutorial_ReinitTimer(0);
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_Disable();
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_DisableLine(0);
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_DisableLine(1);
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_DisableLine(2);
    FLD(long, m_initVars, 0x70) = 0;
    if (FLD(long, m_initVars, 0x34) == 3) {
        FLD(long, m_initVars, 0x58) = 0;
        FLD(long, m_initVars, 0x50) = 0;
        unsigned short* t1 = RS2_Tutorial_GetText(0x95302F6E, 1);
        unsigned short* t0 = RS2_Tutorial_GetText(0x95302F6E, 0);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialText_SplashScreen_Open(0, t0, t1);
    }
}

void RS2_Tutorial_Power_Earthquake_libs::RS2_Tutorial_Power_EQ_Wait() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialText_SplashScreen_IsOpen()) {
        goto END;
    }
    if (Tutorial_WaitForTimer(0.0f, 2)) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_Enable(0);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_DisableLine(0);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_DisableLine(1);
        long st = FLD(long, m_initVars, 0x58);
        if (st == 2 || st == 3) {
            unsigned short* t = RS2_Tutorial_GetText(0x95302F6E, 0xf);
            ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_SetLine(0, 0x186, t);
        } else {
            unsigned short* t = RS2_Tutorial_GetText(0x95302F6E, 4);
            ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_SetLine(0, 0x186, t);
        }
    }
    if (Tutorial_WaitForTimer(0.2f, 3)) {
        unsigned short* t = RS2_Tutorial_GetText(0x95302F6E, 8);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_SetLine(1, 0x262, t);
    }
    if (Tutorial_WaitForTwoTimer(2, 3)) {
        Tutorial_ReinitTimer(2);
        Tutorial_ReinitTimer(3);
        FLD(long, m_initVars, 0x50) = 2;
    }
END:
    ;
}

void RS2_Tutorial_Power_Earthquake_libs::RS2_Tutorial_Power_EQ_TestResult() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_Tutorial_Tests_Action_EQ()) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_Success(1);
        FLD(long, m_initVars, 0x50) = 4;
        goto END;
    }
    if (RS2_Tutorial_Tests_Action_PowerCharge()) {
        goto END;
    }
    if (FLD(long, m_initVars, 0x58) == 2) {
        unsigned short* t = RS2_Tutorial_GetText(0x95302F6E, 0xf);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_SetLine(0, 0x186, t);
        FLD(long, m_initVars, 0x50) = 2;
    } else {
        unsigned short* t = RS2_Tutorial_GetText(0x95302F6E, 4);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_SetLine(0, 0x186, t);
        FLD(long, m_initVars, 0x50) = 2;
    }
END:
    ;
}

void RS2_Tutorial_Power_Earthquake_libs::RS2_Tutorial_Power_EQ_Charge() {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)(FLD(long, m_initVars, 0x58) - 2) > 1) {
        goto L_F44;
    }
    if (!RS2_Tutorial_Tests_Action_PowerCharged()) {
        goto L_F44;
    }
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_Success(0);
    FLD(long, m_initVars, 0x50) = 3;
    goto END;
L_F44:
    if (FLD(long, m_initVars, 0x58) == 2) {
        goto END;
    }
    if (FLD(long, m_initVars, 0x58) == 3) {
        goto END;
    }
    if (!RS2_Tutorial_Tests_Action_PowerCharge()) {
        goto END;
    }
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Multi_Success(0);
    FLD(long, m_initVars, 0x50) = 3;
END:
    ;
}

RS2_Tutorial_Power_Earthquake_libs::RS2_Tutorial_Power_Earthquake_libs(SCR* scr) : RS2_Tutorial(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_functionsInit = RS2_Tutorial_Power_Earthquake_Functions_Init(scr);
}

RS2_Tutorial_Power_Earthquake_libs::~RS2_Tutorial_Power_Earthquake_libs() {}

void RS2_Tutorial_Power_Earthquake_libs::StaticInit() {
    RS2_Tutorial_Power_Earthquake_Functions_StaticInit();
}

void RS2_Tutorial_Power_Earthquake_libs::Init(SCR* scr) {
    m_functionsInit = RS2_Tutorial_Power_Earthquake_Functions_Init(scr);
}

void RS2_Tutorial_Power_Earthquake_libs::RS2_Tutorial_Power_Earthquake_Functions_StaticInit() {
    lbl_1_bss_260 = LOA_pt_KeySearchRealAddress(0x36310F4E, 0);
}

long RS2_Tutorial_Power_Earthquake_libs::RS2_Tutorial_Power_Earthquake_Functions_Init(SCR* scr) {
    return 0;
}
