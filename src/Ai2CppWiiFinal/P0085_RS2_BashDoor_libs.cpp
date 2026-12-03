#include "ai2cpp/interfaces.h"

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char padA[0x24];
    RS2_Actor_libs(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual vector Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual vector Actor_GetPosition();
    virtual vector Actor_GetSpecialMoveStartPos();
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual float Actor_GetTimeOfDeath();
    virtual float Actor_GetDeathLatency();
    virtual long Actor_GetNumImpactAreas();
    virtual object Actor_GetImpactAreaObject(long);
    virtual object Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    RS2_Actor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
};

class RS2_LoadingDoor_libs : public RS2_Actor, public virtual Ingredient_LIB, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    char padLD[0x30];
    RS2_LoadingDoor_libs(SCR* scr);
    virtual ~RS2_LoadingDoor_libs();
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void LoadingDoor_UpdateWaitDLU();
    virtual void LoadingDoor_NotifyGoodHit();
    virtual void LoadingDoor_NotifyWrongHit(long);
    virtual void LoadingDoor_CheckQTEInput();
    virtual void LoadingDoor_CheckPlayerPresence();
    virtual void LoadingDoor_DoComplete();
    virtual void LoadingDoor_DoReset();
    virtual void LoadingDoor_DoErrors();
    virtual long LoadingDoor_IsPlayerLookingAtMe();
    virtual long LibIngredient_IsSnapNeeded();
    virtual long LibIngredient_IsPosLockNeeded();
    virtual long LibIngredient_IsComplete();
    virtual void LibIngredient_MinigameStart();
    virtual void LibIngredient_MinigameStop();
    virtual void LibIngredient_MinigameEnter();
    virtual void LibIngredient_MinigameExit();
    virtual object LibIngredient_GetSnapObj();
    virtual void LibIngredient_Hit();
    virtual long LibIngredient_IsCamSnapNeeded();
    virtual long LibIngredient_IsCamLockNeeded();
    virtual long LibIngredient_IsSlashNeeded();
    virtual long LibIngredient_IsShootNeeded();
    virtual long LibIngredient_IsLiftNeeded();
    virtual long LibIngredient_GetWMPAnimType();
    virtual long LibIngredient_IsNewSnapNeeded();
    virtual long LibIngredient_IsSnapOnExitNeeded();
    virtual vector LibIngredient_GetSnapPos();
    virtual vector LibIngredient_GetSnapSight();
    virtual void LibIngredient_DisplayHint(long, long);
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void LoadingDoor_SaveCheckPoint();
    vector LoadingDoor_GetFrontLookAtpoint();
    vector LoadingDoor_GetBackLookAtpoint();
};

class RS2_LoadingDoor : public RS2_LoadingDoor_libs {
public:
    RS2_LoadingDoor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_LoadingDoor();
    virtual long _LoadingDoor_Loop();
    virtual long _LoadingDoor_Init_Child();
};

class RS2_BashDoor_libs : public RS2_LoadingDoor {
public:
    void* m_vars;          // 0x6C
    void* m_initVars;      // 0x70
    void* m_staticVars;    // 0x74
    long m_init78;         // 0x78
    long m_init7C;         // 0x7C
    long m_init80;         // 0x80
    long m_init84;         // 0x84
    RS2_BashDoor_libs(SCR* scr);
    virtual ~RS2_BashDoor_libs();
    virtual void LoadingDoor_UpdateWaitDLU();
    virtual void LoadingDoor_NotifyGoodHit();
    virtual void LoadingDoor_NotifyWrongHit(long);
    virtual void LoadingDoor_CheckQTEInput();
    virtual void LoadingDoor_CheckPlayerPresence();
    virtual void LoadingDoor_DoReset();
    virtual long LoadingDoor_IsPlayerLookingAtMe();
    virtual long LibIngredient_IsSnapNeeded();
    virtual long LibIngredient_IsComplete();
    virtual void LibIngredient_MinigameStart();
    virtual void LibIngredient_MinigameStop();
    virtual void LibIngredient_MinigameEnter();
    virtual void LibIngredient_MinigameExit();
    virtual void LibIngredient_Hit();
    virtual long LibIngredient_IsCamSnapNeeded();
    virtual long LibIngredient_IsCamLockNeeded();
    virtual long LibIngredient_IsSlashNeeded();
    virtual long LibIngredient_IsShootNeeded();
    virtual long LibIngredient_IsNewSnapNeeded();
    virtual long LibIngredient_IsSnapOnExitNeeded();
    virtual vector LibIngredient_GetSnapPos();
    virtual vector LibIngredient_GetSnapSight();
    virtual long LibIngredient_IsManualSnapAllowed();
    virtual long LibIngredient_GetSide();
    void BashDoor_UpdateDoor();
    void BashDoor_UpdatePlayerLocation();
    long BashDoor_Base_Init(SCR* scr);
    long BashDoor_Callbacks_Init(SCR* scr);
    long BashDoor_Ingredient_Interface_Init(SCR* scr);
    long BashDoor_Public_Init(SCR* scr);
    static void BashDoor_Base_StaticInit();
    static void BashDoor_Callbacks_StaticInit();
    static void BashDoor_Ingredient_Interface_StaticInit();
    static void BashDoor_Public_StaticInit();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Hud_libs {
public:
    void Hud_SetSlashHint(long, long);
    void RS2_Hud_IngredientTooltips_Off();
    void RS2_Hud_IngredientTooltips_On(object, float, unsigned short*, long);
    void Hud_DisplayHoldZToQuit(long);
    void Hud_GunStandBy();
};

class RS2_MinimapManager_libs {
public:
    void MinimapManager_Show();
    void MinimapManager_Hide();
};

class RS2_PlayerController_libs {
public:
    void PC_UnregisterNearIngredient(object);
};

long SCR_ObjMe_C();
extern unsigned char lbl_1_rodata_1AA8[];
char* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

#define UNIV_NATIVE(off) SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + (off)))
#define VARS_L(off) (*(long*)((char*)m_vars + (off)))

long RS2_BashDoor_libs::LibIngredient_IsCamSnapNeeded() { SCR2CPP_Context ctx(m_scr); return 1; }
long RS2_BashDoor_libs::LibIngredient_IsCamLockNeeded() { SCR2CPP_Context ctx(m_scr); return 1; }
long RS2_BashDoor_libs::LibIngredient_IsSlashNeeded() { SCR2CPP_Context ctx(m_scr); return 1; }
long RS2_BashDoor_libs::LibIngredient_IsShootNeeded() { SCR2CPP_Context ctx(m_scr); return 0; }
long RS2_BashDoor_libs::LibIngredient_IsSnapOnExitNeeded() { SCR2CPP_Context ctx(m_scr); return 0; }
long RS2_BashDoor_libs::LibIngredient_IsNewSnapNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return VARS_L(0x10c);
}
long RS2_BashDoor_libs::LibIngredient_IsComplete() {
    SCR2CPP_Context ctx(m_scr);
    return VARS_L(0x54);
}

void RS2_BashDoor_libs::LibIngredient_MinigameStart() {
    SCR2CPP_Context ctx(m_scr);
    if (!((Ingredient_LIB*)this)->LibIngredient_IsMinigameStarted()) {
        ((Ingredient_LIB*)this)->LibIngredient_SetMinigameStarted(1);
        BashDoor_UpdateDoor();
        LoadingDoor_SaveCheckPoint();
    }
}

void RS2_BashDoor_libs::LibIngredient_MinigameStop() {
    SCR2CPP_Context ctx(m_scr);
    ((Ingredient_LIB*)this)->LibIngredient_SetMinigameStarted(0);
    ((Ingredient_LIB*)this)->LibIngredient_SetMinigameExited(1);
    VARS_L(0xac) = 0;
    VARS_L(0x4c) = 0;
    if (VARS_L(0x108) != 0) {
        VARS_L(0x108) = 0;
        long flag = VARS_L(0xec);
        long mode = VARS_L(0xe8);
        if (flag != 0 && VARS_L(0xb0) == -1) {
            if (mode == 1) mode = 2;
            else if (mode == 2) mode = 1;
        }
        ((RS2_Hud_libs*)UNIV_NATIVE(0x13e84))->Hud_SetSlashHint(mode, -1);
        ((RS2_Hud_libs*)UNIV_NATIVE(0x13e84))->RS2_Hud_IngredientTooltips_Off();
    }
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x74)))->PC_UnregisterNearIngredient(ObjMe());
    ((RS2_MinimapManager_libs*)UNIV_NATIVE(0x13ea8))->MinimapManager_Show();
    ((RS2_Hud_libs*)UNIV_NATIVE(0x13e84))->Hud_DisplayHoldZToQuit(0);
}

// NONMATCHING: 99.7% stack frame layout of the two LoadingDoor vector temporaries (0x40 vs 0x30 frame)
void RS2_BashDoor_libs::LibIngredient_MinigameEnter() {
    SCR2CPP_Context ctx(m_scr);
    BashDoor_UpdatePlayerLocation();
    if (((Ingredient_LIB*)this)->LibIngredient_IsMinigameExited()) {
        if (VARS_L(0x108) == 0) {
            VARS_L(0x108) = 1;
            long flag = VARS_L(0xec);
            long mode = VARS_L(0xe8);
            if (flag != 0 && VARS_L(0xb0) == -1) {
                if (mode == 1) mode = 2;
                else if (mode == 2) mode = 1;
            }
            ((RS2_Hud_libs*)UNIV_NATIVE(0x13e84))->Hud_SetSlashHint(mode, 0);
            if (mode == 1) {
                ((RS2_Hud_libs*)UNIV_NATIVE(0x13e84))->RS2_Hud_IngredientTooltips_On(ObjMe(), 0.7f, (unsigned short*)lbl_1_rodata_1AA8, 0x118);
            } else {
                ((RS2_Hud_libs*)UNIV_NATIVE(0x13e84))->RS2_Hud_IngredientTooltips_On(ObjMe(), 0.7f, (unsigned short*)lbl_1_rodata_1AA8, 0x334);
            }
        }
        ((Ingredient_LIB*)this)->LibIngredient_SetMinigameExited(0);
        ((RS2_MinimapManager_libs*)UNIV_NATIVE(0x13ea8))->MinimapManager_Hide();
        ((RS2_Hud_libs*)UNIV_NATIVE(0x13e84))->Hud_DisplayHoldZToQuit(1);
    }
    ((RS2_Hud_libs*)UNIV_NATIVE(0x13e84))->Hud_GunStandBy();
    {
        vector front = LoadingDoor_GetFrontLookAtpoint();
        *(long*)((char*)m_initVars + 0x978) = *(long*)&front.x;
    }
    {
        vector back = LoadingDoor_GetBackLookAtpoint();
        *(long*)((char*)m_initVars + 0x97c) = *(long*)&back.x;
    }
}

void RS2_BashDoor_libs::LibIngredient_MinigameExit() {
    SCR2CPP_Context ctx(m_scr);
    if (!((Ingredient_LIB*)this)->LibIngredient_IsMinigameExited()) {
        if (VARS_L(0x108) != 0) {
            VARS_L(0x108) = 0;
            long flag = VARS_L(0xec);
            long mode = VARS_L(0xe8);
            if (flag != 0 && VARS_L(0xb0) == -1) {
                if (mode == 1) mode = 2;
                else if (mode == 2) mode = 1;
            }
            ((RS2_Hud_libs*)UNIV_NATIVE(0x13e84))->Hud_SetSlashHint(mode, -1);
            ((RS2_Hud_libs*)UNIV_NATIVE(0x13e84))->RS2_Hud_IngredientTooltips_Off();
        }
        ((Ingredient_LIB*)this)->LibIngredient_SetMinigameExited(1);
        VARS_L(0xac) = 0;
        VARS_L(0x4c) = 0;
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0x74)))->PC_UnregisterNearIngredient(ObjMe());
    }
    ((RS2_MinimapManager_libs*)UNIV_NATIVE(0x13ea8))->MinimapManager_Show();
    ((RS2_Hud_libs*)UNIV_NATIVE(0x13e84))->Hud_DisplayHoldZToQuit(0);
}


RS2_BashDoor_libs::RS2_BashDoor_libs(SCR* scr) : RS2_LoadingDoor(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_BashDoor_libs::~RS2_BashDoor_libs() {}

void RS2_BashDoor_libs::StaticInit() {
    BashDoor_Base_StaticInit();
    BashDoor_Callbacks_StaticInit();
    BashDoor_Ingredient_Interface_StaticInit();
    BashDoor_Public_StaticInit();
}

void RS2_BashDoor_libs::Init(SCR* scr) {
    m_init78 = BashDoor_Base_Init(scr);
    m_init7C = BashDoor_Callbacks_Init(scr);
    m_init80 = BashDoor_Ingredient_Interface_Init(scr);
    m_init84 = BashDoor_Public_Init(scr);
}

void RS2_BashDoor_libs::BashDoor_Ingredient_Interface_StaticInit() {}
long RS2_BashDoor_libs::BashDoor_Ingredient_Interface_Init(SCR* scr) { return 0; }
void RS2_BashDoor_libs::BashDoor_Public_StaticInit() {}
long RS2_BashDoor_libs::BashDoor_Public_Init(SCR* scr) { return 0; }
