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

RS2_Tutorial_libs::RS2_Tutorial_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}
RS2_Tutorial_libs::~RS2_Tutorial_libs() {}
void RS2_Tutorial_libs::StaticInit() {
    RS2_Tutorial_Functions_StaticInit();
    RS2_Tutorial_Public_StaticInit();
    RS2_Tutorial_Tests_StaticInit();
    RS2_Tutorial_Callbacks_StaticInit();
    RS2_Tutorial_CheckPoint_StaticInit();
}
void RS2_Tutorial_libs::Init(SCR* scr) {
    m_f18 = (void*)RS2_Tutorial_Functions_Init(scr);
    m_f1C = (void*)RS2_Tutorial_Public_Init(scr);
    m_f20 = (void*)RS2_Tutorial_Tests_Init(scr);
    m_f24 = (void*)RS2_Tutorial_Callbacks_Init(scr);
    m_f28 = (void*)RS2_Tutorial_CheckPoint_Init(scr);
}
