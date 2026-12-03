#include "ai2cpp/interfaces.h"

#define IVX(off) (*(long*)((char*)m_initVars + (off)))

struct MDF;
void* SCR_go_GetNativeObject(SCR* scr);
void* MDF_OwnerGet_C(MDF* m);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_Destroy_C(OBJ* o);
object Global_DuplicateInMyWorld(SCR* scr, object a, object b, object c);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSetCut_C(OBJ* o, MTH_tt_Vector3* v);
void MTH_VecLocalToGlobal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void* SCR_go_GetUniverseInit();

class RS2_Hud_libs {
public:
    void Hud_TutorialTooltips_Multi_Disable();
    void Hud_TutorialTooltips_Multi_DisableLine(long);
    void Hud_TutorialTooltips_Multi_Enable(long);
    void Hud_TutorialTooltips_Multi_Success(long);
    void Hud_TutorialTooltips_Success(long);
    void Hud_TutorialTooltips_Disable();
    void Hud_TutorialTooltips_Multi_SetLine(long, long, unsigned short*);
    void Hud_TutorialText_SplashScreen_Open(long, unsigned short*, unsigned short*);
    long Hud_TutorialText_SplashScreen_IsOpen();
};

class RS2_PlayerController_libs {
public:
    void PC_InTutorialFnFSet(long);
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_SetInfiniteAmmo(long, long);
    long PawnPlr_GetFFTargetNumber();
    long PawnPlr_GetFFTargettedNumber(MDF*);
};

class RS2_Targetting_Manager_libs {
public:
    void TgtMgr_AddTarget(object, long);
};

class RS2_Tutorial_Dummy_libs {
public:
    void RS2_Tutorial_Dummy_Tutorials_Activate(long, object);
    void DummyTuto_NotifyFadeInEnd();
    void DummyTuto_FSMSet(long);
    void DummyTuto_FakeKill();
    void DummyTuto_WinSuccessReward(long, long);
    void DummyTuto_FadeInRequest();
    void DummyTuto_AttachToolHelper();
    long DummyTuto_GetState();
};

class RS2_Tutorial_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x14];   // unknown members up to 0x2C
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
    void Tutorial_ReinitTimer(long);
    long Tutorial_WaitForTimer(float, long);
    long Tutorial_WaitForTwoTimer(long, long);
    unsigned short* RS2_Tutorial_GetText(unsigned long, long);
    void RS2_Tutorial_CompleteTutorial();
    long RS2_Tutorial_Tests_GetDummyState();
};

class RS2_Tutorial : public RS2_Tutorial_libs {
public:
    void* m_vars;   // 0x2C
    void* m_initVars;   // 0x30
    void* m_staticVars;   // 0x34
    RS2_Tutorial(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Tutorial();
};

class RS2_Tutorial_Power_FireAndForget_libs : public RS2_Tutorial {
public:
    void* m_vars;   // 0x38
    void* m_initVars;   // 0x3C
    void* m_staticVars;   // 0x40
    void* m_RS2_Tutorial_Power_FireAndForget_Functio_44;   // 0x44
    RS2_Tutorial_Power_FireAndForget_libs(SCR* scr);
    virtual ~RS2_Tutorial_Power_FireAndForget_libs();
    virtual void RS2_Tutorial_Functions_Init();
    virtual void RS2_Tutorial_Start();
    virtual void RS2_Tutorial_Play();
    void RS2_Tutorial_Power_FireAndForget_Wait();
    void RS2_Tutorial_Power_FireAndForget_TestResult();
    void RS2_Tutorial_Power_FireAndForget_PressB();
    void RS2_Tutorial_Power_FireAndForget_TargetResult();
    static void StaticInit();
    static void RS2_Tutorial_Power_FireAndForget_Functions_StaticInit();
    void* RS2_Tutorial_Power_FireAndForget_Functions_Init(SCR* scr);
    void Init(SCR* scr);
};

static void* UnivNative(long off) {
    return SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + off));
}

// RS2_Tutorial_Functions_Init__37RS2_Tutorial_Power_FireAndForget_libsFv
void RS2_Tutorial_Power_FireAndForget_libs::RS2_Tutorial_Functions_Init() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x30) = 0x11;
    RS2_Tutorial_libs::RS2_Tutorial_Functions_Init();
}

// RS2_Tutorial_Start__37RS2_Tutorial_Power_FireAndForget_libsFv
void RS2_Tutorial_Power_FireAndForget_libs::RS2_Tutorial_Start() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Tutorial_libs::RS2_Tutorial_Start();
    Tutorial_ReinitTimer(0);
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_Disable();
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_DisableLine(0);
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_DisableLine(1);
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_DisableLine(2);
    if (*(long*)((char*)m_initVars + 0x34) == 3) {
        *(long*)((char*)m_initVars + 0x58) = 1;
        *(long*)((char*)m_initVars + 0x50) = 0;
        unsigned short* t1 = RS2_Tutorial_GetText(0x2e306ae2, 1);
        unsigned short* t0 = RS2_Tutorial_GetText(0x2e306ae2, 0);
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialText_SplashScreen_Open(0, t0, t1);
        ((RS2_Pawn_Player_libs*)UnivNative(0x13e6c))->PawnPlr_SetInfiniteAmmo(1, 1);
    }
    ((RS2_PlayerController_libs*)UnivNative(0x13e70))->PC_InTutorialFnFSet(1);
}

// RS2_Tutorial_Power_FireAndForget_TestResult__37RS2_Tutorial_Power_FireAndForget_libsFv
void RS2_Tutorial_Power_FireAndForget_libs::RS2_Tutorial_Power_FireAndForget_TestResult() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_Tutorial_Tests_Action_FFShoot()) {
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_Success(2);
        *(long*)((char*)m_initVars + 0x50) = 5;
    } else if (!RS2_Tutorial_Tests_Action_FFTarget()) {
        *(long*)((char*)m_initVars + 0x50) = 1;
    }
}

// RS2_Tutorial_Power_FireAndForget_PressB__37RS2_Tutorial_Power_FireAndForget_libsFv
void RS2_Tutorial_Power_FireAndForget_libs::RS2_Tutorial_Power_FireAndForget_PressB() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_Tutorial_Tests_Action_FFTarget()) {
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_Success(0);
        *(long*)((char*)m_initVars + 0x350) = 0;
        *(long*)((char*)m_initVars + 0x50) = 3;
    }
}

// NONMATCHING: 99.5% register swap of GetText temporaries (r29/r30)
// RS2_Tutorial_Power_FireAndForget_Wait__37RS2_Tutorial_Power_FireAndForget_libsFv
void RS2_Tutorial_Power_FireAndForget_libs::RS2_Tutorial_Power_FireAndForget_Wait() {
    SCR2CPP_Context ctx(m_scr);
    if (!((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialText_SplashScreen_IsOpen()) {
        if (Tutorial_WaitForTimer(0.0f, 2)) {
            ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_Enable(0);
            ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_DisableLine(0);
            ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_DisableLine(1);
            ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_DisableLine(2);
            unsigned short* t = RS2_Tutorial_GetText(0x2e306ae2, 5);
            ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_SetLine(0, 0x14, t);
        }
        if (Tutorial_WaitForTimer(0.2f, 3)) {
            unsigned long k = 0x2e306ae2;
            unsigned short* t6 = RS2_Tutorial_GetText(k, 6);
            ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_SetLine(1, 0x41a, t6);
            if (*(long*)((char*)m_initVars + 0x58) != 3) {
                unsigned short* t7 = RS2_Tutorial_GetText(k, 7);
                ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_SetLine(2, 0x3fc, t7);
            }
        }
        if (Tutorial_WaitForTwoTimer(2, 3)) {
            Tutorial_ReinitTimer(2);
            Tutorial_ReinitTimer(3);
            *(long*)((char*)m_initVars + 0x50) = 2;
        }
    }
}

// NONMATCHING: 99.6% register allocation of n/temporaries
// RS2_Tutorial_Power_FireAndForget_TargetResult__37RS2_Tutorial_Power_FireAndForget_libsFv
void RS2_Tutorial_Power_FireAndForget_libs::RS2_Tutorial_Power_FireAndForget_TargetResult() {
    SCR2CPP_Context ctx(m_scr);
    long n = ((RS2_Pawn_Player_libs*)UnivNative(0x13e6c))->PawnPlr_GetFFTargetNumber();
    if (n != *(long*)((char*)m_initVars + 0x350)) {
        *(long*)((char*)m_initVars + 0x350) = n;
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_Success(1);
    } else if (Tutorial_WaitForTimer(1.5f, 0)) {
        unsigned short* t = RS2_Tutorial_GetText(0x2e306ae2, 6);
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_SetLine(1, 0x370, t);
        Tutorial_ReinitTimer(0);
    }
    if (n == 3 && *(long*)((char*)m_initVars + 0x58) != 3) {
        *(long*)((char*)m_initVars + 0x50) = 4;
        Tutorial_ReinitTimer(0);
        goto END_TR;
    }
    if (n == 4 && *(long*)((char*)m_initVars + 0x58) == 3) {
        *(long*)((char*)m_initVars + 0x50) = 4;
        Tutorial_ReinitTimer(0);
        goto END_TR;
    }
    if (!RS2_Tutorial_Tests_Action_FFTarget()) {
        *(long*)((char*)m_initVars + 0x50) = 1;
        Tutorial_ReinitTimer(0);
    }
END_TR:
    ;
}

static inline RS2_Tutorial_Dummy_libs* DummyOf(void* vars) {
    return (RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)vars + 0x24));
}
static inline RS2_Tutorial_Dummy_libs* DummyFromHandle(void* h) {
    return (RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)h);
}
struct ObjH : object {
    ObjH(void* h) { m_handle = h; }
};

// NONMATCHING: 97.0% `this` lives in r29 instead of r30; a few temporaries are register-swapped; the 0x6c early-exit must share the END epilogue (goto) to keep size close
// RS2_Tutorial_Play__37RS2_Tutorial_Power_FireAndForget_libsFv
void RS2_Tutorial_Power_FireAndForget_libs::RS2_Tutorial_Play() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Tutorial_libs::RS2_Tutorial_Play();
    if (IVX(0x6c) == 0) goto L_941D4;
    IVX(0x74) = 1;
    if (IVX(0x50) == 2) goto L_941C0;
    if (IVX(0x50) != 4) goto END_PL;
L_941C0:
    IVX(0x50) = 1;
    goto END_PL;

L_941D4:
    if (IVX(0x58) != 1) goto L_94480;
    if (IVX(0x50) != 0) goto L_942B8;
    if (!Tutorial_WaitForTimer(0.38f, 0)) goto END_PL;
    Tutorial_ReinitTimer(0);
    DummyOf(m_vars)->RS2_Tutorial_Dummy_Tutorials_Activate(IVX(0x30), object());
    DummyOf(m_vars)->DummyTuto_NotifyFadeInEnd();
    DummyOf(m_vars)->DummyTuto_FSMSet(1);
    {
        unsigned short* t2 = RS2_Tutorial_GetText(0x2e306ae2, 2);
        unsigned short* t3 = RS2_Tutorial_GetText(0x2e306ae2, 3);
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialText_SplashScreen_Open(3, t3, t2);
    }
    IVX(0x50) = 1;
    goto END_PL;

L_942B8:
    if (IVX(0x50) != 1) goto L_942CC;
    RS2_Tutorial_Power_FireAndForget_Wait();
    goto END_PL;
L_942CC:
    if (IVX(0x50) != 2) goto L_942E0;
    RS2_Tutorial_Power_FireAndForget_PressB();
    goto END_PL;
L_942E0:
    if (IVX(0x50) != 3) goto L_942F4;
    RS2_Tutorial_Power_FireAndForget_TargetResult();
    goto END_PL;
L_942F4:
    if (IVX(0x50) != 4) goto L_94308;
    RS2_Tutorial_Power_FireAndForget_TestResult();
    goto END_PL;
L_94308:
    if (IVX(0x50) != 5) goto L_943B0;
    if (Tutorial_WaitForTimer(2.0f, 0)) {
        Tutorial_ReinitTimer(0);
        IVX(0x50) = 1;
    }
L_94344:
    if (RS2_Tutorial_Tests_GetDummyState() != 2) goto END_PL;
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Success(1);
    Tutorial_ReinitTimer(0);
    DummyOf(m_vars)->DummyTuto_FakeKill();
    IVX(0x50) = 7;
    DummyOf(m_vars)->DummyTuto_WinSuccessReward(1, 0xfa);
    goto END_PL;

L_943B0:
    if (IVX(0x50) != 7) goto END_PL;
    if (!Tutorial_WaitForTimer(2.0f, 0)) goto END_PL;
    Tutorial_ReinitTimer(0);
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_Disable();
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Disable();
    {
        unsigned short* t2 = RS2_Tutorial_GetText(0x2e306ae2, 2);
        unsigned short* t4 = RS2_Tutorial_GetText(0x2e306ae2, 4);
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialText_SplashScreen_Open(4, t4, t2);
    }
    IVX(0x58) = 2;
    IVX(0x50) = 0;
    DummyOf(m_vars)->DummyTuto_FadeInRequest();
    goto END_PL;

L_94480:
    if (IVX(0x58) != 2) goto L_947BC;
    switch (IVX(0x50)) {
    case 0:
        if (!Tutorial_WaitForTimer(0.38f, 0)) goto END_PL;
        Tutorial_ReinitTimer(0);
        DummyOf(m_vars)->RS2_Tutorial_Dummy_Tutorials_Activate(IVX(0x30), object());
        DummyOf(m_vars)->DummyTuto_NotifyFadeInEnd();
        DummyOf(m_vars)->DummyTuto_FSMSet(1);
        {
            unsigned short* t8 = RS2_Tutorial_GetText(0x2e306ae2, 8);
            unsigned short* t9 = RS2_Tutorial_GetText(0x2e306ae2, 9);
            ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialText_SplashScreen_Open(3, t9, t8);
        }
        IVX(0x50) = 1;
        IVX(0x348) = 0;
        goto END_PL;
    case 1:
        RS2_Tutorial_Power_FireAndForget_Wait();
        goto END_PL;
    case 2:
        RS2_Tutorial_Power_FireAndForget_PressB();
        goto END_PL;
    case 3:
        RS2_Tutorial_Power_FireAndForget_TargetResult();
        goto END_PL;
    case 4:
        RS2_Tutorial_Power_FireAndForget_TestResult();
        goto END_PL;
    case 5:
        if (Tutorial_WaitForTimer(2.0f, 0)) {
            Tutorial_ReinitTimer(0);
            IVX(0x50) = 1;
        }
        if (RS2_Tutorial_Tests_GetDummyState() != 2) goto END_PL;
        IVX(0x348) = IVX(0x348) + 1;
        if (IVX(0x348) >= 3) {
            ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Success(1);
            Tutorial_ReinitTimer(0);
            DummyOf(m_vars)->DummyTuto_FakeKill();
            IVX(0x50) = 7;
            DummyOf(m_vars)->DummyTuto_WinSuccessReward(1, 0xfa);
            goto END_PL;
        }
        IVX(0x50) = 6;
        Tutorial_ReinitTimer(0);
        goto END_PL;
    case 6:
        if (!Tutorial_WaitForTimer(2.0f, 0)) goto END_PL;
        Tutorial_ReinitTimer(0);
        IVX(0x50) = 1;
        DummyOf(m_vars)->DummyTuto_FakeKill();
        DummyOf(m_vars)->DummyTuto_FadeInRequest();
        DummyOf(m_vars)->DummyTuto_FSMSet(1);
        goto END_PL;
    case 7:
        if (!Tutorial_WaitForTimer(2.0f, 0)) goto END_PL;
        Tutorial_ReinitTimer(0);
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_Disable();
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Disable();
        {
            unsigned short* t8 = RS2_Tutorial_GetText(0x2e306ae2, 8);
            unsigned short* t10 = RS2_Tutorial_GetText(0x2e306ae2, 10);
            ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialText_SplashScreen_Open(4, t10, t8);
        }
        IVX(0x58) = 3;
        IVX(0x50) = 0;
        DummyOf(m_vars)->DummyTuto_FadeInRequest();
        goto END_PL;
    default:
        goto END_PL;
    }

L_947BC:
    if (IVX(0x58) != 3) goto L_94D20;
    if (IVX(0x50) != 0) goto L_94918;
    if (!Tutorial_WaitForTimer(0.38f, 0)) goto END_PL;
    Tutorial_ReinitTimer(0);
    {
        void* mdf = MDF_OwnerGet_C(*(MDF**)((char*)m_vars + 0x24));
        object dup = Global_DuplicateInMyWorld(m_scr, ObjH(m_obj), ObjH(mdf), ObjH(mdf));
        IVX(0x34c) = (long)OBJ_MDFGet_C((OBJ*)dup.m_handle, 0, 0);
        object cpy(dup);
        ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))->TgtMgr_AddTarget(cpy, 3);
        DummyOf(m_vars)->RS2_Tutorial_Dummy_Tutorials_Activate(IVX(0x30), object());
        DummyOf(m_vars)->DummyTuto_NotifyFadeInEnd();
        DummyOf(m_vars)->DummyTuto_FSMSet(1);
        DummyFromHandle((void*)IVX(0x34c))->RS2_Tutorial_Dummy_Tutorials_Activate(IVX(0x30), object());
        DummyFromHandle((void*)IVX(0x34c))->DummyTuto_NotifyFadeInEnd();
        vector v5c(1.0f, -4.0f, 0.0f);
        vector v68;
        MTH_VecLocalToGlobal_C((OBJ*)mdf, &v5c, &v68);
        vector v74;
        OBJ_PosGet_C((OBJ*)mdf, &v74);
        vector v80 = v74 + v68;
        OBJ_PosSetCut_C((OBJ*)mdf, &v80);
        vector v2c(-2.0f, 0.0f, 0.0f);
        vector v38;
        MTH_VecLocalToGlobal_C((OBJ*)mdf, &v2c, &v38);
        vector v44;
        OBJ_PosGet_C((OBJ*)mdf, &v44);
        vector v50 = v44 + v38;
        OBJ_PosSetCut_C((OBJ*)dup.m_handle, &v50);
        unsigned short* t11 = RS2_Tutorial_GetText(0x2e306ae2, 11);
        unsigned short* t12 = RS2_Tutorial_GetText(0x2e306ae2, 12);
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialText_SplashScreen_Open(3, t12, t11);
    }
    IVX(0x50) = 1;
    IVX(0x348) = 0;
    IVX(0x354) = 1;
    goto END_PL;

L_94918:
    if (IVX(0x50) != 1) goto L_9492C;
    RS2_Tutorial_Power_FireAndForget_Wait();
    goto END_PL;
L_9492C:
    if (IVX(0x50) != 2) goto L_94940;
    RS2_Tutorial_Power_FireAndForget_PressB();
    goto END_PL;
L_94940:
    if (IVX(0x50) != 3) goto L_94A64;
    if (((RS2_Pawn_Player_libs*)UnivNative(0x13e6c))->PawnPlr_GetFFTargetNumber() < 2) goto L_94A58;
    if (((RS2_Pawn_Player_libs*)UnivNative(0x13e6c))->PawnPlr_GetFFTargettedNumber((MDF*)*(void**)((char*)m_vars + 0x24)) < 2) goto L_949BC;
    if (((RS2_Pawn_Player_libs*)UnivNative(0x13e6c))->PawnPlr_GetFFTargettedNumber((MDF*)IVX(0x34c)) >= 2) goto L_949BC;
    DummyFromHandle((void*)IVX(0x34c))->DummyTuto_AttachToolHelper();
L_949BC:
    if (IVX(0x354) == 0) goto L_94A58;
    if (((RS2_Pawn_Player_libs*)UnivNative(0x13e6c))->PawnPlr_GetFFTargettedNumber((MDF*)*(void**)((char*)m_vars + 0x24)) >= 2) goto L_94A14;
    if (((RS2_Pawn_Player_libs*)UnivNative(0x13e6c))->PawnPlr_GetFFTargettedNumber((MDF*)IVX(0x34c)) < 2) goto L_94A58;
L_94A14:
    {
        unsigned short* t7 = RS2_Tutorial_GetText(0x2e306ae2, 7);
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_SetLine(2, 0x3fc, t7);
    }
    IVX(0x354) = 0;
L_94A58:
    RS2_Tutorial_Power_FireAndForget_TargetResult();
    goto END_PL;
L_94A64:
    if (IVX(0x50) != 4) goto L_94A78;
    RS2_Tutorial_Power_FireAndForget_TestResult();
    goto END_PL;
L_94A78:
    if (IVX(0x50) != 5) goto L_94C38;
    if (!Tutorial_WaitForTimer(1.3f, 0)) goto L_94BE8;
    Tutorial_ReinitTimer(0);
    if (RS2_Tutorial_Tests_GetDummyState() != 2) goto L_94AF8;
    if (DummyFromHandle((void*)IVX(0x34c))->DummyTuto_GetState() != 2) goto L_94AF8;
    IVX(0x50) = 7;
    DummyOf(m_vars)->DummyTuto_WinSuccessReward(1, 0x1f4);
    goto END_PL;
L_94AF8:
    IVX(0x50) = 1;
    goto END_PL;
L_94BE8:
    if (RS2_Tutorial_Tests_GetDummyState() != 2) goto END_PL;
    if (DummyFromHandle((void*)IVX(0x34c))->DummyTuto_GetState() != 2) goto END_PL;
    IVX(0x50) = 7;
    DummyOf(m_vars)->DummyTuto_WinSuccessReward(1, 0x1f4);
    goto END_PL;
L_94C38:
    if (IVX(0x50) != 7) goto END_PL;
    if (!Tutorial_WaitForTimer(1.0f, 0)) goto END_PL;
    Tutorial_ReinitTimer(0);
    DummyOf(m_vars)->DummyTuto_FSMSet(3);
    DummyFromHandle((void*)IVX(0x34c))->DummyTuto_FSMSet(3);
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_Disable();
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Disable();
    {
        unsigned short* t11 = RS2_Tutorial_GetText(0x2e306ae2, 11);
        unsigned short* t13 = RS2_Tutorial_GetText(0x2e306ae2, 13);
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialText_SplashScreen_Open(4, t13, t11);
    }
    IVX(0x58) = 5;
    IVX(0x50) = 0;
    goto END_PL;

L_94D20:
    if (IVX(0x58) != 5) goto END_PL;
    if (!Tutorial_WaitForTimer(0.3f, 0)) goto END_PL;
    Tutorial_ReinitTimer(0);
    {
        unsigned short* t0 = RS2_Tutorial_GetText(0x2e306ae2, 0);
        unsigned short* t6 = RS2_Tutorial_GetText(0x95302416, 6);
        ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialText_SplashScreen_Open(1, t6, t0);
    }
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Disable();
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_Disable();
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_DisableLine(0);
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_DisableLine(1);
    ((RS2_Hud_libs*)UnivNative(0x13e84))->Hud_TutorialTooltips_Multi_DisableLine(2);
    ((RS2_Pawn_Player_libs*)UnivNative(0x13e6c))->PawnPlr_SetInfiniteAmmo(0, 1);
    ((RS2_Pawn_Player_libs*)UnivNative(0x13e6c))->PawnPlr_SetInfiniteAmmo(0, 0);
    RS2_Tutorial_CompleteTutorial();
    ((RS2_PlayerController_libs*)UnivNative(0x13e70))->PC_InTutorialFnFSet(0);
    if (IVX(0x34c) != 0) {
        OBJ_Destroy_C((OBJ*)MDF_OwnerGet_C((MDF*)IVX(0x34c)));
        IVX(0x34c) = 0;
    }

END_PL:
    ;
}

// RS2_Tutorial_Power_FireAndForget_Functions_StaticInit / Functions_Init / ctor / dtor / StaticInit / Init
// are defined below, after their callers (empty helpers would otherwise be inlined).

// __ct__37RS2_Tutorial_Power_FireAndForget_libsFP3SCR
RS2_Tutorial_Power_FireAndForget_libs::RS2_Tutorial_Power_FireAndForget_libs(SCR* scr) : RS2_Tutorial(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_RS2_Tutorial_Power_FireAndForget_Functio_44 = RS2_Tutorial_Power_FireAndForget_Functions_Init(scr);
}

// __dt__37RS2_Tutorial_Power_FireAndForget_libsFv
RS2_Tutorial_Power_FireAndForget_libs::~RS2_Tutorial_Power_FireAndForget_libs() {}

// StaticInit__37RS2_Tutorial_Power_FireAndForget_libsFv
void RS2_Tutorial_Power_FireAndForget_libs::StaticInit() { RS2_Tutorial_Power_FireAndForget_Functions_StaticInit(); }

// Init__37RS2_Tutorial_Power_FireAndForget_libsFP3SCR
void RS2_Tutorial_Power_FireAndForget_libs::Init(SCR* scr) {
    m_RS2_Tutorial_Power_FireAndForget_Functio_44 = RS2_Tutorial_Power_FireAndForget_Functions_Init(scr);
}

// RS2_Tutorial_Power_FireAndForget_Functions_StaticInit__37RS2_Tutorial_Power_FireAndForget_libsFv
void RS2_Tutorial_Power_FireAndForget_libs::RS2_Tutorial_Power_FireAndForget_Functions_StaticInit() {}

// RS2_Tutorial_Power_FireAndForget_Functions_Init__37RS2_Tutorial_Power_FireAndForget_libsFP3SCR
void* RS2_Tutorial_Power_FireAndForget_libs::RS2_Tutorial_Power_FireAndForget_Functions_Init(SCR* scr) { return 0; }
