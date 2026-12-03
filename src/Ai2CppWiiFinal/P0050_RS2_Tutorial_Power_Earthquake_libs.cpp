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
    void Hud_TutorialTooltips_Success(long l);
    void Hud_TutorialTooltips_Disable();
};

class RS2_Cam_FPS_libs {
public:
    void CamFPS_StartControlled(long a);
    void CamFPS_StopControlled();
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_StartControlled(long a);
    void PawnPlr_StopControlled();
};

class RS2_Tutorial_Dummy_libs {
public:
    long DummyTuto_GetState();
    object DummyTuto_GetDuplicatedDummy(long i);
    void DummyTuto_NotifyFadeInEnd();
    void DummyTuto_FSMSet(long s);
    void DummyTuto_WinSuccessReward(long a, long b);
    void DummyTuto_FadeInRequest();
    long DummyTuto_IsWaitingForFadeIn();
    void RS2_Tutorial_Dummy_Tutorials_Activate(long a, object o);
};

class RS2_Tutorial_Video_Manager_libs {
public:
    void Tutorial_Video_Manager_RequestPlay(long a, long b, long c);
    void Tutorial_Video_Manager_Stop();
};

struct MDF;
OBJ* MDF_OwnerGet_C(MDF* m);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MTH_VecLocalToGlobal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSetCut_C(OBJ* o, MTH_tt_Vector3* v);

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
    long RS2_Tutorial_Tests_GetDummyState();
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

#define EQ_HUD() ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))
#define EQ_CAM() ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e74)))
#define EQ_PAWN() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))
#define EQ_DUM(off) ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_initVars, off)))
#define EQ_MVDUM() ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0x24)))
#define EQ_VID() ((RS2_Tutorial_Video_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_260, 0, 0)))
#define EQ_TXT 0x95302F6E

// NONMATCHING: 99.4% GetText base constant register and vector temp stack order differ; 0x6c block reg choice
void RS2_Tutorial_Power_Earthquake_libs::RS2_Tutorial_Play() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_initVars, 0x58) != 0) goto L_54FFC;
    if (FLD(long, m_initVars, 0x50) == 0) goto L_55064;
L_54FFC:
    if (RS2_Tutorial_Tests_GetDummyState() != 3) goto L_55064;
    if (EQ_DUM(0x34c)->DummyTuto_GetState() != 3) goto L_55064;
    if (EQ_DUM(0x350)->DummyTuto_GetState() != 3) goto L_55064;
    if ((unsigned long)(FLD(long, m_initVars, 0x50) - 2) > 1) goto L_55058;
    FLD(long, m_initVars, 0x50) = 4;
L_55058:
    FLD(long, m_initVars, 0x70) = 0;
L_55064:
    RS2_Tutorial_libs::RS2_Tutorial_Play();
    if (FLD(long, m_initVars, 0x6c) == 0) goto L_550A8;
    FLD(long, m_initVars, 0x74) = 1;
    if ((unsigned long)(FLD(long, m_initVars, 0x50) - 2) > 1) goto L_5509C;
    FLD(long, m_initVars, 0x50) = 1;
L_5509C:
    return;
L_550A8:
    if (FLD(long, m_initVars, 0x58) != 0) goto L_55448;
    if (FLD(long, m_initVars, 0x50) != 0) goto L_55248;
    if (Tutorial_WaitForTimer(0.38f, 0) == 0) goto END;
    Tutorial_ReinitTimer(0);
    {
        object o14 = EQ_MVDUM()->DummyTuto_GetDuplicatedDummy(0);
        FLD(void*, m_initVars, 0x34c) = OBJ_MDFGet_C((OBJ*)o14.m_handle, 0, 0);
        object o10 = EQ_MVDUM()->DummyTuto_GetDuplicatedDummy(1);
        FLD(void*, m_initVars, 0x350) = OBJ_MDFGet_C((OBJ*)o10.m_handle, 0, 0);
    }
    EQ_DUM(0x34c)->DummyTuto_NotifyFadeInEnd();
    EQ_DUM(0x34c)->DummyTuto_FSMSet(1);
    EQ_DUM(0x350)->DummyTuto_NotifyFadeInEnd();
    EQ_DUM(0x350)->DummyTuto_FSMSet(1);
    EQ_MVDUM()->DummyTuto_NotifyFadeInEnd();
    EQ_MVDUM()->DummyTuto_FSMSet(1);
    {
        unsigned long id = EQ_TXT;
        unsigned short* t30 = RS2_Tutorial_GetText(id, 6);
        unsigned short* t29 = RS2_Tutorial_GetText(id, 7);
        EQ_HUD()->Hud_TutorialText_SplashScreen_Open(2, t29, t30);
    }
    EQ_VID()->Tutorial_Video_Manager_RequestPlay(0xd, 1, 1);
    FLD(long, m_initVars, 0x70) = 1;
    FLD(long, m_initVars, 0x50) = 1;
    goto END;
L_55248:
    if (FLD(long, m_initVars, 0x50) != 1) goto L_5525C;
    RS2_Tutorial_Power_EQ_Wait();
    goto END;
L_5525C:
    if (FLD(long, m_initVars, 0x50) != 2) goto L_55270;
    RS2_Tutorial_Power_EQ_Charge();
    goto END;
L_55270:
    if (FLD(long, m_initVars, 0x50) != 3) goto L_55284;
    RS2_Tutorial_Power_EQ_TestResult();
    goto END;
L_55284:
    if (FLD(long, m_initVars, 0x50) != 4) goto L_55328;
    if (RS2_Tutorial_Tests_GetDummyState() != 3) goto END;
    if (EQ_DUM(0x34c)->DummyTuto_GetState() != 3) goto END;
    if (EQ_DUM(0x350)->DummyTuto_GetState() != 3) goto END;
    EQ_VID()->Tutorial_Video_Manager_Stop();
    EQ_HUD()->Hud_TutorialTooltips_Success(1);
    FLD(long, m_initVars, 0x50) = 6;
    EQ_MVDUM()->DummyTuto_WinSuccessReward(1, 0xfa);
    goto END;
L_55328:
    if (FLD(long, m_initVars, 0x50) != 6) goto END;
    if (Tutorial_WaitForTimer(1.5f, 0) == 0) goto END;
    Tutorial_ReinitTimer(0);
    EQ_HUD()->Hud_TutorialTooltips_Multi_Disable();
    EQ_HUD()->Hud_TutorialTooltips_Disable();
    {
        unsigned long id = EQ_TXT;
        unsigned short* t30 = RS2_Tutorial_GetText(id, 6);
        unsigned short* t29 = RS2_Tutorial_GetText(id, 9);
        EQ_HUD()->Hud_TutorialText_SplashScreen_Open(4, t29, t30);
    }
    FLD(long, m_initVars, 0x58) = 2;
    FLD(long, m_initVars, 0x50) = 0;
    EQ_MVDUM()->DummyTuto_FadeInRequest();
    EQ_DUM(0x34c)->DummyTuto_FadeInRequest();
    EQ_DUM(0x350)->DummyTuto_FadeInRequest();
    EQ_CAM()->CamFPS_StartControlled(0);
    EQ_PAWN()->PawnPlr_StartControlled(0);
    goto END;
L_55448:
    if (FLD(long, m_initVars, 0x58) != 2) goto L_558E4;
    if (FLD(long, m_initVars, 0x50) != 0) goto L_556B0;
    EQ_CAM()->CamFPS_StartControlled(0);
    EQ_PAWN()->PawnPlr_StartControlled(0);
    if (Tutorial_WaitForTimer(0.38f, 0) == 0) goto END;
    Tutorial_ReinitTimer(0);
    EQ_CAM()->CamFPS_StartControlled(0);
    EQ_PAWN()->PawnPlr_StartControlled(0);
    EQ_DUM(0x34c)->DummyTuto_NotifyFadeInEnd();
    EQ_DUM(0x34c)->DummyTuto_FSMSet(2);
    EQ_DUM(0x350)->DummyTuto_NotifyFadeInEnd();
    EQ_DUM(0x350)->DummyTuto_FSMSet(2);
    {
        OBJ* owner = MDF_OwnerGet_C((MDF*)FLD(void*, m_initVars, 0x34c));
        vector v108(-1.5f, -4.5f, 0.0f);
        vector v114;
        MTH_VecLocalToGlobal_C(owner, &v108, &v114);
        vector v120;
        OBJ_PosGet_C(owner, &v120);
        vector v12c = v120 + v114;
        OBJ_PosSetCut_C(owner, &v12c);
    }
    {
        OBJ* owner = MDF_OwnerGet_C((MDF*)FLD(void*, m_initVars, 0x350));
        vector vd8(1.5f, -6.0f, 0.0f);
        vector ve4;
        MTH_VecLocalToGlobal_C(owner, &vd8, &ve4);
        vector vf0;
        OBJ_PosGet_C(owner, &vf0);
        vector vfc = vf0 + ve4;
        OBJ_PosSetCut_C(owner, &vfc);
    }
    EQ_MVDUM()->DummyTuto_NotifyFadeInEnd();
    EQ_MVDUM()->DummyTuto_FSMSet(2);
    {
        unsigned long id = EQ_TXT;
        unsigned short* t30 = RS2_Tutorial_GetText(id, 0xd);
        unsigned short* t29 = RS2_Tutorial_GetText(id, 0xe);
        EQ_HUD()->Hud_TutorialText_SplashScreen_Open(2, t29, t30);
    }
    EQ_VID()->Tutorial_Video_Manager_RequestPlay(0xf, 1, 1);
    FLD(long, m_initVars, 0x50) = 1;
    FLD(long, m_initVars, 0x354) = 1;
    FLD(long, m_initVars, 0x70) = 1;
    goto END;
L_556B0:
    if (FLD(long, m_initVars, 0x50) != 1) goto L_556F8;
    if (FLD(long, m_initVars, 0x354) == 0) goto L_556EC;
    EQ_VID()->Tutorial_Video_Manager_Stop();
    FLD(long, m_initVars, 0x354) = 0;
L_556EC:
    RS2_Tutorial_Power_EQ_Wait();
    goto END;
L_556F8:
    if (FLD(long, m_initVars, 0x50) != 2) goto L_5570C;
    RS2_Tutorial_Power_EQ_Charge();
    goto END;
L_5570C:
    if (FLD(long, m_initVars, 0x50) != 3) goto L_55720;
    RS2_Tutorial_Power_EQ_TestResult();
    goto END;
L_55720:
    if (FLD(long, m_initVars, 0x50) != 4) goto L_557C4;
    if (RS2_Tutorial_Tests_GetDummyState() != 3) goto END;
    if (EQ_DUM(0x34c)->DummyTuto_GetState() != 3) goto END;
    if (EQ_DUM(0x350)->DummyTuto_GetState() != 3) goto END;
    EQ_VID()->Tutorial_Video_Manager_Stop();
    EQ_HUD()->Hud_TutorialTooltips_Success(1);
    FLD(long, m_initVars, 0x50) = 6;
    EQ_MVDUM()->DummyTuto_WinSuccessReward(1, 0xfa);
    goto END;
L_557C4:
    if (FLD(long, m_initVars, 0x50) != 6) goto END;
    if (Tutorial_WaitForTimer(2.0f, 0) == 0) goto END;
    Tutorial_ReinitTimer(0);
    EQ_HUD()->Hud_TutorialTooltips_Multi_Disable();
    EQ_HUD()->Hud_TutorialTooltips_Disable();
    {
        unsigned long id = EQ_TXT;
        unsigned short* t30 = RS2_Tutorial_GetText(id, 0xd);
        unsigned short* t29 = RS2_Tutorial_GetText(id, 0x10);
        EQ_HUD()->Hud_TutorialText_SplashScreen_Open(4, t29, t30);
    }
    FLD(long, m_initVars, 0x58) = 3;
    FLD(long, m_initVars, 0x50) = 0;
    EQ_MVDUM()->DummyTuto_FadeInRequest();
    EQ_DUM(0x34c)->DummyTuto_FadeInRequest();
    EQ_DUM(0x350)->DummyTuto_FadeInRequest();
    EQ_CAM()->CamFPS_StartControlled(0);
    EQ_PAWN()->PawnPlr_StartControlled(0);
    goto END;
L_558E4:
    if (FLD(long, m_initVars, 0x58) != 3) goto L_56018;
    if (FLD(long, m_initVars, 0x50) != 0) goto L_55B50;
    EQ_CAM()->CamFPS_StartControlled(0);
    EQ_PAWN()->PawnPlr_StartControlled(0);
    if (Tutorial_WaitForTimer(0.38f, 0) == 0) goto END;
    Tutorial_ReinitTimer(0);
    EQ_CAM()->CamFPS_StartControlled(0);
    EQ_PAWN()->PawnPlr_StartControlled(0);
    EQ_DUM(0x34c)->DummyTuto_NotifyFadeInEnd();
    EQ_DUM(0x34c)->DummyTuto_FSMSet(2);
    EQ_DUM(0x350)->DummyTuto_NotifyFadeInEnd();
    EQ_DUM(0x350)->DummyTuto_FSMSet(2);
    {
        OBJ* owner = MDF_OwnerGet_C((MDF*)FLD(void*, m_initVars, 0x34c));
        vector va8(-1.5f, -4.5f, 0.0f);
        vector vb4;
        MTH_VecLocalToGlobal_C(owner, &va8, &vb4);
        vector vc0;
        OBJ_PosGet_C(owner, &vc0);
        vector vcc = vc0 + vb4;
        OBJ_PosSetCut_C(owner, &vcc);
    }
    {
        OBJ* owner = MDF_OwnerGet_C((MDF*)FLD(void*, m_initVars, 0x350));
        vector v78(1.5f, -6.0f, 0.0f);
        vector v84;
        MTH_VecLocalToGlobal_C(owner, &v78, &v84);
        vector v90;
        OBJ_PosGet_C(owner, &v90);
        vector v9c = v90 + v84;
        OBJ_PosSetCut_C(owner, &v9c);
    }
    EQ_MVDUM()->DummyTuto_NotifyFadeInEnd();
    EQ_MVDUM()->DummyTuto_FSMSet(2);
    {
        unsigned long id = EQ_TXT;
        unsigned short* t30 = RS2_Tutorial_GetText(id, 0x11);
        unsigned short* t29 = RS2_Tutorial_GetText(id, 0x12);
        EQ_HUD()->Hud_TutorialText_SplashScreen_Open(2, t29, t30);
    }
    EQ_VID()->Tutorial_Video_Manager_RequestPlay(0xf, 1, 1);
    FLD(long, m_initVars, 0x50) = 1;
    FLD(long, m_initVars, 0x348) = 0;
    FLD(long, m_initVars, 0x70) = 1;
    goto END;
L_55B50:
    if (FLD(long, m_initVars, 0x50) != 1) goto L_55D3C;
    if (EQ_DUM(0x34c)->DummyTuto_IsWaitingForFadeIn() == 0) goto L_55C34;
    {
        object o0c;
        EQ_DUM(0x34c)->RS2_Tutorial_Dummy_Tutorials_Activate(FLD(long, m_initVars, 0x30), o0c);
    }
    EQ_DUM(0x34c)->DummyTuto_NotifyFadeInEnd();
    {
        OBJ* owner = MDF_OwnerGet_C((MDF*)FLD(void*, m_initVars, 0x34c));
        vector v18(-1.5f, -4.5f, 0.0f);
        vector v24;
        MTH_VecLocalToGlobal_C(owner, &v18, &v24);
        vector v30;
        OBJ_PosGet_C(owner, &v30);
        vector v3c = v30 + v24;
        OBJ_PosSetCut_C(owner, &v3c);
    }
    EQ_CAM()->CamFPS_StartControlled(0);
    EQ_PAWN()->PawnPlr_StartControlled(0);
L_55C34:
    if (EQ_DUM(0x350)->DummyTuto_IsWaitingForFadeIn() == 0) goto L_55D14;
    {
        object o08;
        EQ_DUM(0x350)->RS2_Tutorial_Dummy_Tutorials_Activate(FLD(long, m_initVars, 0x30), o08);
    }
    EQ_DUM(0x350)->DummyTuto_NotifyFadeInEnd();
    {
        OBJ* owner = MDF_OwnerGet_C((MDF*)FLD(void*, m_initVars, 0x350));
        vector v48(1.5f, -6.0f, 0.0f);
        vector v54;
        MTH_VecLocalToGlobal_C(owner, &v48, &v54);
        vector v60;
        OBJ_PosGet_C(owner, &v60);
        vector v6c = v60 + v54;
        OBJ_PosSetCut_C(owner, &v6c);
    }
    EQ_CAM()->CamFPS_StartControlled(0);
    EQ_PAWN()->PawnPlr_StartControlled(0);
L_55D14:
    EQ_VID()->Tutorial_Video_Manager_Stop();
    RS2_Tutorial_Power_EQ_Wait();
    goto END;
L_55D3C:
    if (FLD(long, m_initVars, 0x50) != 2) goto L_55D50;
    RS2_Tutorial_Power_EQ_Charge();
    goto END;
L_55D50:
    if (FLD(long, m_initVars, 0x50) != 3) goto L_55D64;
    RS2_Tutorial_Power_EQ_TestResult();
    goto END;
L_55D64:
    if (FLD(long, m_initVars, 0x50) != 4) goto L_55E18;
    if (RS2_Tutorial_Tests_GetDummyState() != 3) goto END;
    if (EQ_DUM(0x34c)->DummyTuto_GetState() != 3) goto END;
    if (EQ_DUM(0x350)->DummyTuto_GetState() != 3) goto END;
    FLD(long, m_initVars, 0x348) = FLD(long, m_initVars, 0x348) + 1;
    if (FLD(long, m_initVars, 0x348) >= 3) goto L_55DD8;
    FLD(long, m_initVars, 0x50) = 5;
    goto END;
L_55DD8:
    EQ_HUD()->Hud_TutorialTooltips_Success(1);
    FLD(long, m_initVars, 0x50) = 6;
    EQ_MVDUM()->DummyTuto_WinSuccessReward(1, 0x1f4);
    goto END;
L_55E18:
    if (FLD(long, m_initVars, 0x50) != 5) goto L_55EF4;
    if (Tutorial_WaitForTimer(2.0f, 0) == 0) goto END;
    Tutorial_ReinitTimer(0);
    EQ_CAM()->CamFPS_StartControlled(0);
    EQ_PAWN()->PawnPlr_StartControlled(0);
    FLD(long, m_initVars, 0x50) = 1;
    EQ_MVDUM()->DummyTuto_FadeInRequest();
    EQ_MVDUM()->DummyTuto_FSMSet(2);
    EQ_DUM(0x34c)->DummyTuto_FadeInRequest();
    EQ_DUM(0x34c)->DummyTuto_FSMSet(2);
    EQ_DUM(0x350)->DummyTuto_FadeInRequest();
    EQ_DUM(0x350)->DummyTuto_FSMSet(2);
    goto END;
L_55EF4:
    if (FLD(long, m_initVars, 0x50) != 6) goto END;
    if (Tutorial_WaitForTimer(2.0f, 0) == 0) goto END;
    Tutorial_ReinitTimer(0);
    EQ_HUD()->Hud_TutorialTooltips_Multi_Disable();
    EQ_HUD()->Hud_TutorialTooltips_Disable();
    {
        unsigned long id = EQ_TXT;
        unsigned short* t30 = RS2_Tutorial_GetText(id, 0x11);
        unsigned short* t29 = RS2_Tutorial_GetText(id, 0x13);
        EQ_HUD()->Hud_TutorialText_SplashScreen_Open(4, t29, t30);
    }
    FLD(long, m_initVars, 0x58) = 4;
    FLD(long, m_initVars, 0x50) = 0;
    EQ_MVDUM()->DummyTuto_FSMSet(4);
    EQ_DUM(0x34c)->DummyTuto_FSMSet(4);
    EQ_DUM(0x350)->DummyTuto_FSMSet(4);
    EQ_CAM()->CamFPS_StopControlled();
    EQ_PAWN()->PawnPlr_StopControlled();
    goto END;
L_56018:
    if (FLD(long, m_initVars, 0x58) != 4) goto END;
    if (Tutorial_WaitForTimer(0.3f, 0) == 0) goto END;
    Tutorial_ReinitTimer(0);
    {
        unsigned short* t29 = RS2_Tutorial_GetText(EQ_TXT, 0);
        unsigned short* t30 = RS2_Tutorial_GetText(0x95302416, 6);
        EQ_HUD()->Hud_TutorialText_SplashScreen_Open(1, t30, t29);
    }
    EQ_HUD()->Hud_TutorialTooltips_Disable();
    EQ_HUD()->Hud_TutorialTooltips_Multi_Disable();
    RS2_Tutorial_CompleteTutorial();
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
