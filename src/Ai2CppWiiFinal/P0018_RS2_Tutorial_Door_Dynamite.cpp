#include "ai2cpp/interfaces.h"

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

class RS2_Tutorial_Door_Dynamite_libs : public RS2_Tutorial {
public:
    void* m_vars;          // 0x38
    void* m_initVars;      // 0x3C
    void* m_staticVars;    // 0x40
    long m_functionsInit;  // 0x44

    RS2_Tutorial_Door_Dynamite_libs(SCR* scr);
    virtual ~RS2_Tutorial_Door_Dynamite_libs();
    static void RS2_Tutorial_Door_Dynamite_Functions_StaticInit();
    long RS2_Tutorial_Door_Dynamite_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual void RS2_Tutorial_Play();
};

class RS2_Tutorial_Door_Dynamite : public RS2_Tutorial_Door_Dynamite_libs {
public:
    void* m_vars;          // 0x48
    void* m_initVars;      // 0x4C
    void* m_staticVars;    // 0x50

    RS2_Tutorial_Door_Dynamite(SCR* scr);
    virtual ~RS2_Tutorial_Door_Dynamite();
    static RS2_Tutorial_Door_Dynamite* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

RS2_Tutorial_Door_Dynamite::RS2_Tutorial_Door_Dynamite(SCR* scr) : RS2_Tutorial_Door_Dynamite_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Tutorial_Door_Dynamite::~RS2_Tutorial_Door_Dynamite() {}

RS2_Tutorial_Door_Dynamite* RS2_Tutorial_Door_Dynamite::Create(SCR* scr) {
    return new RS2_Tutorial_Door_Dynamite(scr);
}

void RS2_Tutorial_Door_Dynamite::StaticInit() {
    RS2_Tutorial_Door_Dynamite_libs::StaticInit();
}

void RS2_Tutorial_Door_Dynamite::Init(SCR* scr) {}

Quest_LIB* RS2_Tutorial_Door_Dynamite::Cast_Quest_LIB() {}

CheckPoint_LIB* RS2_Tutorial_Door_Dynamite::Cast_CheckPoint_LIB() {
    return this;
}

Message_LIB* RS2_Tutorial_Door_Dynamite::Cast_Message_LIB() {}

Ingredient_LIB* RS2_Tutorial_Door_Dynamite::Cast_Ingredient_LIB() {}

Damage_LIB* RS2_Tutorial_Door_Dynamite::Cast_Damage_LIB() {}
