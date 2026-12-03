#include "ai2cpp/interfaces.h"

#define FLD(T, base, off) (*(T*)((char*)(base) + (off)))
#define HUD() ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))
#define DUMMY() ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0x24)))

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* s);

class RS2_Hud_libs {
public:
    long Hud_TutorialText_SplashScreen_IsOpen();
    void Hud_TutorialText_SplashScreen_Open(long a, unsigned short* b, unsigned short* c);
    void Hud_TutorialTooltips_Success(long l);
    void Hud_TutorialTooltips_Tilt();
    void Hud_TutorialTooltips_Disable();
    void Hud_TutorialTooltips_Warning(long l);
};

class RS2_InputManager_libs {
public:
    long InputManager_DefenseDetected();
};

class RS2_Tutorial_Dummy_libs {
public:
    void DummyTuto_Parry_UberStateSet(long a);
    void DummyTuto_Parry_GoToStateIdle();
    long DummyTuto_GetParryCount();
    void DummyTuto_FSMSet(long s);
    void DummyTuto_FakeKill();
    void DummyTuto_WinSuccessReward(long a, long b);
    void DummyTuto_FadeInRequest();
    void DummyTuto_NotifyFadeInEnd();
    void RS2_Tutorial_Dummy_Tutorials_Activate(long a, object o);
};

class RS2_Tutorial_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    char pad0C[0x38 - 0xC];
    RS2_Tutorial_libs(SCR* scr);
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
    unsigned short* RS2_Tutorial_GetText(unsigned long id, long n);
    long RS2_Tutorial_Tests_GetDummyState();
    void RS2_Tutorial_ToolTipSet(unsigned long id, long a, long b, float c);
    void Tutorial_SetTimer(long n, float t);
    void Tutorial_ReinitTimer(long t);
    void RS2_Tutorial_CompleteTutorial();
    long Tutorial_WaitForTimer(float t, long n);
};

class RS2_Tutorial : public RS2_Tutorial_libs {
public:
    RS2_Tutorial(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Tutorial();
};

class RS2_Tutorial_Parry_libs : public RS2_Tutorial {
public:
    void* m_vars;          // 0x38
    void* m_initVars;      // 0x3C
    void* m_staticVars;    // 0x40
    long m_parryRes;       // 0x44
    RS2_Tutorial_Parry_libs(SCR* scr);
    virtual ~RS2_Tutorial_Parry_libs();
    virtual void RS2_Tutorial_Functions_Init();
    virtual void RS2_Tutorial_ResetTutorial();
    virtual void RS2_Tutorial_Start();
    virtual void RS2_Tutorial_Play();
    void RS2_Tutorial_Parry_Wait();
    void RS2_Tutorial_Parry_TestResultParry();
    static void RS2_Tutorial_Parry_Functions_StaticInit();
    long RS2_Tutorial_Parry_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

void RS2_Tutorial_Parry_libs::RS2_Tutorial_Functions_Init() {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_initVars, 0x30) = 8;
    FLD(long, m_initVars, 0x354) = 0;
    FLD(long, m_initVars, 0x70) = 1;
    RS2_Tutorial_libs::RS2_Tutorial_Functions_Init();
}

void RS2_Tutorial_Parry_libs::RS2_Tutorial_ResetTutorial() {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_initVars, 0x354) = 0;
    RS2_Tutorial_libs::RS2_Tutorial_ResetTutorial();
}

void RS2_Tutorial_Parry_libs::RS2_Tutorial_Start() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Tutorial_libs::RS2_Tutorial_Start();
    FLD(float, m_initVars, 0x3C) = -1.0f;
    if (FLD(long, m_initVars, 0x34) == 3) {
        FLD(long, m_initVars, 0x58) = 1;
        FLD(long, m_initVars, 0x50) = 0;
        FLD(long, m_initVars, 0x35c) = 0;
        unsigned short* t0 = RS2_Tutorial_GetText(0x953023ac, 0);
        unsigned short* t1 = RS2_Tutorial_GetText(0x953023ac, 11);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialText_SplashScreen_Open(0, t1, t0);
    }
}

void RS2_Tutorial_Parry_libs::RS2_Tutorial_Parry_Wait() {
    SCR2CPP_Context ctx(m_scr);
    if (!((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialText_SplashScreen_IsOpen()) {
        FLD(long, m_initVars, 0x50) = 4;
        ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0x24)))->DummyTuto_Parry_UberStateSet(0);
    }
}

void RS2_Tutorial_Parry_libs::RS2_Tutorial_Parry_TestResultParry() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_Tutorial_Tests_GetDummyState() == 5) {
        if (FLD(long, m_initVars, 0x35c) != 10) {
            RS2_Tutorial_ToolTipSet(0x953023ac, 10, 0x302, -1.0f);
            FLD(long, m_initVars, 0x35c) = 10;
        }
        Tutorial_SetTimer(2, 0.4f);
        Tutorial_SetTimer(1, 1.0f);
    }
    if (Tutorial_WaitForTimer(-1.0f, 2)) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Success(0);
    }
    if (Tutorial_WaitForTimer(0.0f, 1)) {
        if (FLD(long, m_initVars, 0x35c) != 2) {
            ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Tilt();
            RS2_Tutorial_ToolTipSet(0x953023ac, 2, 0x2a8, -1.0f);
            FLD(long, m_initVars, 0x35c) = 2;
        }
    }
    if (FLD(long, m_initVars, 0x35c) == 2) {
        if (((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e78)))->InputManager_DefenseDetected()) {
            if (FLD(long, m_initVars, 0x354) == 0) {
                ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_Success(1);
                FLD(long, m_initVars, 0x35c) = 0;
                FLD(long, m_initVars, 0x354) = 1;
            }
        } else if (FLD(long, m_initVars, 0x354) != 0) {
            FLD(long, m_initVars, 0x35c) = 0;
            FLD(long, m_initVars, 0x354) = 0;
        }
    }
}

void RS2_Tutorial_Parry_libs::RS2_Tutorial_Play() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Tutorial_libs::RS2_Tutorial_Play();
    if (FLD(long, m_initVars, 0x6c) != 0) {
        FLD(long, m_initVars, 0x35c) = 0;
        Tutorial_ReinitTimer(0);
        Tutorial_ReinitTimer(1);
        return;
    }
    if (FLD(long, m_initVars, 0x80) != 0) {
        FLD(long, m_initVars, 0x80) = 0;
        if ((unsigned long)(FLD(long, m_initVars, 0x84) - 1) <= 3) {
            HUD()->Hud_TutorialTooltips_Success(0);
            RS2_Tutorial_GiveReward(0x1e, 0xa);
        }
    }
    if (FLD(long, m_initVars, 0x58) == 1) {
        if (FLD(long, m_initVars, 0x50) == 0) {
            if (Tutorial_WaitForTimer(0.2f, 0)) {
                Tutorial_ReinitTimer(0);
                FLD(long, m_initVars, 0x354) = 0;
                HUD()->Hud_TutorialTooltips_Disable();
                HUD()->Hud_TutorialText_SplashScreen_Open(3, RS2_Tutorial_GetText(0x953023ac, 0x1), RS2_Tutorial_GetText(0x953023ac, 0xc));
                FLD(long, m_initVars, 0x50) = 3;
                DUMMY()->DummyTuto_Parry_GoToStateIdle();
                FLD(long, m_initVars, 0x74) = 0;
            }
        } else if (FLD(long, m_initVars, 0x50) == 3) {
            RS2_Tutorial_Parry_Wait();
        } else if (FLD(long, m_initVars, 0x50) == 4) {
            RS2_Tutorial_Parry_TestResultParry();
            if (DUMMY()->DummyTuto_GetParryCount() >= 1) {
                DUMMY()->DummyTuto_FSMSet(0xe);
                FLD(long, m_initVars, 0x50) = 1;
            }
        } else if (FLD(long, m_initVars, 0x50) == 1) {
            if (Tutorial_WaitForTimer(0.3f, 2)) {
                HUD()->Hud_TutorialTooltips_Success(1);
            }
            if (Tutorial_WaitForTimer(1.5f, 0)) {
                Tutorial_ReinitTimer(0);
                Tutorial_ReinitTimer(1);
                Tutorial_ReinitTimer(2);
                HUD()->Hud_TutorialTooltips_Disable();
                HUD()->Hud_TutorialText_SplashScreen_Open(4, RS2_Tutorial_GetText(0x953023ac, 0x3), RS2_Tutorial_GetText(0x953023ac, 0xc));
                FLD(long, m_initVars, 0x58) = 2;
                FLD(long, m_initVars, 0x50) = 0;
                DUMMY()->DummyTuto_FadeInRequest();
            }
        }
    }
    if (FLD(long, m_initVars, 0x58) == 2) {
        if (FLD(long, m_initVars, 0x50) == 0) {
            if (Tutorial_WaitForTimer(0.2f, 0)) {
                Tutorial_ReinitTimer(0);
                HUD()->Hud_TutorialTooltips_Disable();
                HUD()->Hud_TutorialText_SplashScreen_Open(3, RS2_Tutorial_GetText(0x953023ac, 0x11), RS2_Tutorial_GetText(0x953023ac, 0x10));
                FLD(long, m_initVars, 0x354) = 0;
                FLD(long, m_initVars, 0x50) = 3;
                DUMMY()->DummyTuto_Parry_GoToStateIdle();
            }
        } else if (FLD(long, m_initVars, 0x50) == 3) {
            RS2_Tutorial_Parry_Wait();
        } else if (FLD(long, m_initVars, 0x50) == 4) {
            RS2_Tutorial_Parry_TestResultParry();
            if (DUMMY()->DummyTuto_GetParryCount() >= 3) {
                DUMMY()->DummyTuto_FSMSet(0xe);
                FLD(long, m_initVars, 0x50) = 1;
            }
        } else if (FLD(long, m_initVars, 0x50) == 1) {
            if (Tutorial_WaitForTimer(0.3f, 2)) {
                HUD()->Hud_TutorialTooltips_Success(1);
            }
            if (Tutorial_WaitForTimer(1.5f, 0)) {
                Tutorial_ReinitTimer(0);
                Tutorial_ReinitTimer(1);
                Tutorial_ReinitTimer(2);
                HUD()->Hud_TutorialTooltips_Disable();
                HUD()->Hud_TutorialText_SplashScreen_Open(4, RS2_Tutorial_GetText(0x953023ac, 0x12), RS2_Tutorial_GetText(0x953023ac, 0x10));
                FLD(long, m_initVars, 0x58) = 3;
                FLD(long, m_initVars, 0x50) = 0;
                DUMMY()->DummyTuto_FadeInRequest();
            }
        }
    }
    else if (FLD(long, m_initVars, 0x58) == 3) {
        if (FLD(long, m_initVars, 0x50) == 0) {
            if (Tutorial_WaitForTimer(0.38f, 0)) {
                Tutorial_ReinitTimer(0);
                object o;
                DUMMY()->RS2_Tutorial_Dummy_Tutorials_Activate(FLD(long, m_initVars, 0x30), o);
                DUMMY()->DummyTuto_NotifyFadeInEnd();
                HUD()->Hud_TutorialTooltips_Disable();
                HUD()->Hud_TutorialText_SplashScreen_Open(3, RS2_Tutorial_GetText(0x953023ac, 0x4), RS2_Tutorial_GetText(0x953023ac, 0xd));
                FLD(long, m_initVars, 0x354) = 0;
                FLD(long, m_initVars, 0x50) = 3;
                DUMMY()->DummyTuto_Parry_GoToStateIdle();
            }
        } else if (FLD(long, m_initVars, 0x50) == 3) {
            RS2_Tutorial_Parry_Wait();
        } else if (FLD(long, m_initVars, 0x50) == 4) {
            RS2_Tutorial_Parry_TestResultParry();
            if (DUMMY()->DummyTuto_GetParryCount() >= 1) {
                DUMMY()->DummyTuto_FSMSet(0xe);
                FLD(long, m_initVars, 0x50) = 5;
            }
        } else if (FLD(long, m_initVars, 0x50) == 5) {
            if (Tutorial_WaitForTimer(0.3f, 2)) {
                Tutorial_ReinitTimer(1);
                HUD()->Hud_TutorialTooltips_Success(0);
            }
            if (RS2_Tutorial_Tests_GetDummyState() == 0xb) {
                if (Tutorial_WaitForTimer(0.3f, 1)) {
                    if (FLD(long, m_initVars, 0x35c) != 5) {
                        RS2_Tutorial_ToolTipSet(0x953023ac, 5, 0x118, -1.0f);
                        HUD()->Hud_TutorialTooltips_Tilt();
                        FLD(long, m_initVars, 0x35c) = 5;
                    }
                }
            } else if (RS2_Tutorial_Tests_GetDummyState() == 0xc) {
                HUD()->Hud_TutorialTooltips_Success(1);
                DUMMY()->DummyTuto_FakeKill();
                DUMMY()->DummyTuto_WinSuccessReward(1, 0x1f4);
                DUMMY()->DummyTuto_Parry_GoToStateIdle();
                FLD(long, m_initVars, 0x50) = 1;
            }
        } else if (FLD(long, m_initVars, 0x50) == 1) {
            if (Tutorial_WaitForTimer(1.5f, 0)) {
                Tutorial_ReinitTimer(0);
                Tutorial_ReinitTimer(1);
                Tutorial_ReinitTimer(2);
                HUD()->Hud_TutorialTooltips_Disable();
                HUD()->Hud_TutorialText_SplashScreen_Open(4, RS2_Tutorial_GetText(0x953023ac, 0x6), RS2_Tutorial_GetText(0x953023ac, 0xd));
                FLD(long, m_initVars, 0x58) = 4;
                FLD(long, m_initVars, 0x50) = 0;
                DUMMY()->DummyTuto_FadeInRequest();
            }
        }
    }
    else if (FLD(long, m_initVars, 0x58) == 4) {
        if (FLD(long, m_initVars, 0x50) == 0) {
            if (Tutorial_WaitForTimer(0.38f, 0)) {
                Tutorial_ReinitTimer(0);
                object o;
                DUMMY()->RS2_Tutorial_Dummy_Tutorials_Activate(FLD(long, m_initVars, 0x30), o);
                DUMMY()->DummyTuto_NotifyFadeInEnd();
                HUD()->Hud_TutorialTooltips_Disable();
                HUD()->Hud_TutorialText_SplashScreen_Open(3, RS2_Tutorial_GetText(0x953023ac, 0x7), RS2_Tutorial_GetText(0x953023ac, 0xe));
                FLD(long, m_initVars, 0x354) = 0;
                FLD(long, m_initVars, 0x50) = 3;
                DUMMY()->DummyTuto_Parry_GoToStateIdle();
            }
        } else if (FLD(long, m_initVars, 0x50) == 3) {
            RS2_Tutorial_Parry_Wait();
        } else if (FLD(long, m_initVars, 0x50) == 4) {
            RS2_Tutorial_Parry_TestResultParry();
            if (DUMMY()->DummyTuto_GetParryCount() >= 1) {
                DUMMY()->DummyTuto_FSMSet(0xd);
                FLD(long, m_initVars, 0x50) = 5;
            }
        } else if (FLD(long, m_initVars, 0x50) == 5) {
            if (Tutorial_WaitForTimer(0.3f, 2)) {
                Tutorial_ReinitTimer(1);
                HUD()->Hud_TutorialTooltips_Success(0);
            }
            if (RS2_Tutorial_Tests_IsDummyDestroy()) {
                HUD()->Hud_TutorialTooltips_Success(1);
                FLD(long, m_initVars, 0x50) = 1;
                DUMMY()->DummyTuto_WinSuccessReward(1, 0x1f4);
                DUMMY()->DummyTuto_Parry_GoToStateIdle();
            } else if (RS2_Tutorial_Tests_GetDummyState() == 4) {
                if (Tutorial_WaitForTimer(0.3f, 1)) {
                    if (FLD(long, m_initVars, 0x35c) != 5) {
                        RS2_Tutorial_ToolTipSet(0x953023ac, 5, 0x118, -1.0f);
                        HUD()->Hud_TutorialTooltips_Tilt();
                        FLD(long, m_initVars, 0x35c) = 5;
                    }
                }
            } else if (RS2_Tutorial_Tests_GetDummyState() == 1) {
                if (FLD(long, m_initVars, 0x35c) != 2) {
                    RS2_Tutorial_ToolTipSet(0x953023ac, 2, 0, -1.0f);
                    FLD(long, m_initVars, 0x35c) = 2;
                }
                HUD()->Hud_TutorialTooltips_Warning(0);
                Tutorial_ReinitTimer(2);
                Tutorial_ReinitTimer(1);
                FLD(long, m_initVars, 0x50) = 4;
            }
        } else if (FLD(long, m_initVars, 0x50) == 1) {
            if (Tutorial_WaitForTimer(1.5f, 0)) {
                Tutorial_ReinitTimer(0);
                Tutorial_ReinitTimer(1);
                Tutorial_ReinitTimer(2);
                HUD()->Hud_TutorialText_SplashScreen_Open(4, RS2_Tutorial_GetText(0x953023ac, 0x8), RS2_Tutorial_GetText(0x953023ac, 0xe));
                FLD(long, m_initVars, 0x58) = 5;
                FLD(long, m_initVars, 0x50) = 0;
            }
        }
    }
    else if (FLD(long, m_initVars, 0x58) == 5) {
        if (Tutorial_WaitForTimer(0.3f, 0)) {
            Tutorial_ReinitTimer(0);
            HUD()->Hud_TutorialText_SplashScreen_Open(1, RS2_Tutorial_GetText(0x953023ac, 0xb), RS2_Tutorial_GetText(0x95302416, 0x6));
            RS2_Tutorial_CompleteTutorial();
        }
    }
}

RS2_Tutorial_Parry_libs::RS2_Tutorial_Parry_libs(SCR* scr) : RS2_Tutorial(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_parryRes = RS2_Tutorial_Parry_Functions_Init(scr);
}

RS2_Tutorial_Parry_libs::~RS2_Tutorial_Parry_libs() {}

void RS2_Tutorial_Parry_libs::StaticInit() { RS2_Tutorial_Parry_Functions_StaticInit(); }

void RS2_Tutorial_Parry_libs::RS2_Tutorial_Parry_Functions_StaticInit() {}

void RS2_Tutorial_Parry_libs::Init(SCR* scr) { m_parryRes = RS2_Tutorial_Parry_Functions_Init(scr); }

long RS2_Tutorial_Parry_libs::RS2_Tutorial_Parry_Functions_Init(SCR* scr) { return 0; }
