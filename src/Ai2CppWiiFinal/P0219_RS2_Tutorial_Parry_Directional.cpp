#include "ai2cpp/interfaces.h"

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

class RS2_Tutorial : public RS2_Tutorial_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_Tutorial(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Tutorial();
    static RS2_Tutorial* Create(SCR*);
    static long TRACK_RS2_Tutorial_Init(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Loop(void*, unsigned long);
    long _RS2_Tutorial_Init();
    long _RS2_Tutorial_Loop();
};

class RS2_Tutorial_Parry_Directional_libs : public RS2_Tutorial {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_RS2_Tutorial_Parry_Directional_Functions_44;
    RS2_Tutorial_Parry_Directional_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Tutorial_Parry_Directional_libs();
    virtual void RS2_Tutorial_Functions_Init();
    virtual void RS2_Tutorial_ResetTutorial();
    virtual void RS2_Tutorial_Start();
    virtual void RS2_Tutorial_Play();
    void RS2_Tutorial_Parry_Dir_TestAttackResult();
    void RS2_Tutorial_Parry_Dir_TestParryResult(long);
    void RS2_Tutorial_Parry_Dir_UpdateMultiTT(long);
    void RS2_Tutorial_Parry_Dir_Wait(long);
    long RS2_Tutorial_Parry_Directional_Functions_Init(SCR*);
    static void RS2_Tutorial_Parry_Directional_Functions_StaticInit();
};

class RS2_Tutorial_Parry_Directional : public RS2_Tutorial_Parry_Directional_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_Tutorial_Parry_Directional(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Tutorial_Parry_Directional();
    static RS2_Tutorial_Parry_Directional* Create(SCR*);
};

RS2_Tutorial_Parry_Directional::RS2_Tutorial_Parry_Directional(SCR* scr) : RS2_Tutorial_Parry_Directional_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_Tutorial_Parry_Directional::~RS2_Tutorial_Parry_Directional() {}
RS2_Tutorial_Parry_Directional* RS2_Tutorial_Parry_Directional::Create(SCR* scr) { return new RS2_Tutorial_Parry_Directional(scr); }
void RS2_Tutorial_Parry_Directional::StaticInit() { RS2_Tutorial_Parry_Directional_libs::StaticInit(); }
void RS2_Tutorial_Parry_Directional::Init(SCR* scr) {}
Quest_LIB* RS2_Tutorial_Parry_Directional::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Tutorial_Parry_Directional::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Tutorial_Parry_Directional::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_Tutorial_Parry_Directional::Cast_CheckPoint_LIB() { return this; }
Damage_LIB* RS2_Tutorial_Parry_Directional::Cast_Damage_LIB() {}
