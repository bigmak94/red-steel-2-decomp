#include "ai2cpp/interfaces.h"
#include "ai2cpp/damage.h"
#include "ai2cpp/vector_ops.h"

struct SCR_tt_Function_;
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
void DBG_TraceString_C(SCR* scr, long, char* s);
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

class RS2_InputManager_libs {
public:
    void InputManager_RequestPointerInvalidity(float f);
};

// statics written by RS2_SwitchWMP::StaticInit (label lbl_1_bss_9A8)
static SCR_tt_Function_* lbl_1_bss_9A8;

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0xC];   // unknown members up to 0x24
    // own part ends at 0x24 (virtual Root starts there in a standalone object)
    RS2_Actor_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long);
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
    // non-virtual members (from the original symbols; return types inferred, check them)
    long Actor_Base_Init(SCR*);
    static void Actor_Base_StaticInit();
    void Actor_DEBUG_DoNotCall();
    long Actor_Public_Init(SCR*);
    static void Actor_Public_StaticInit();
    long Actor_Triggers_Init(SCR*);
    static void Actor_Triggers_StaticInit();
    long TExec_Activate(ViD_tt_Stock_&);
    long TExec_GiveDamage(ViD_tt_Stock_&);
    long TExec_RegisterForTargetting(ViD_tt_Stock_&);
    long TExec_SetCurrentHealth(ViD_tt_Stock_&);
    static long TRIGGER_TExec_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_GiveDamage(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_RegisterForTargetting(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetCurrentHealth(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsDead(void*, ViD_tt_Stock_&);
    long TTest_IsActive(ViD_tt_Stock_&);
    long TTest_IsDead(ViD_tt_Stock_&);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    void* m_vars;   // 0x24
    void* m_initVars;   // 0x28
    void* m_staticVars;   // 0x2C
    // own part ends at 0x30 (virtual Root starts there in a standalone object)
    RS2_Actor(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
    // non-virtual members (from the original symbols; return types inferred, check them)
    static RS2_Actor* Create(SCR*);
};

class RS2_SwitchWMP_libs : public RS2_Actor, public virtual Ingredient_LIB, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;   // 0x3C
    void* m_initVars;   // 0x40
    void* m_staticVars;   // 0x44
    char m_pad48[0x14];   // unknown members up to 0x5C
    // own part ends at 0x5C (virtual Root starts there in a standalone object)
    RS2_SwitchWMP_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SwitchWMP_libs();
    virtual vector LibIngredient_GetSnapSight();
    virtual object LibIngredient_GetSnapObj();
    virtual void LibIngredient_Hit();
    virtual long LibIngredient_IsSnapNeeded();
    virtual long LibIngredient_IsPosLockNeeded();
    virtual long LibIngredient_IsCamSnapNeeded();
    virtual long LibIngredient_IsCamLockNeeded();
    virtual long LibIngredient_IsShootNeeded();
    virtual long LibIngredient_IsSlashNeeded();
    virtual long LibIngredient_IsSnapOnExitNeeded();
    virtual long LibIngredient_GetWMPAnimType();
    virtual long LibIngredient_IsComplete();
    virtual long LibIngredient_IsValidForExit();
    virtual vector LibIngredient_GetSnapPos();
    virtual void LibIngredient_DisplayHint(long, long);
    virtual void LibIngredient_MinigameStart();
    virtual void LibIngredient_MinigameStop();
    virtual void LibIngredient_MinigameExit();
    virtual void LibIngredient_MinigameEnter();
    virtual long LibIngredient_IsNewSnapNeeded();
    virtual long LibIngredient_IsAnimControllNeeded();
    virtual long LibIngredient_IsAutoSnapNeeded();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    // non-virtual members (from the original symbols; return types inferred, check them)
    long RS2_SwitchWMP_Checkpoints_Init(SCR*);
    static void RS2_SwitchWMP_Checkpoints_StaticInit();
    long RS2_SwitchWMP_InitCallback_Init(SCR*);
    static void RS2_SwitchWMP_InitCallback_StaticInit();
    void SwitchWMP_ActivateLight(long);
    void SwitchWMP_Activate(long);
    long SwitchWMP_BlendHandPos();
    void SwitchWMP_BlendLightning(float, float);
    void SwitchWMP_BlinkTargetLight();
    void SwitchWMP_CheckState();
    float SwitchWMP_DegToFrame(float);
    float SwitchWMP_FrameToRad(float);
    long SwitchWMP_Functions_Init(SCR*);
    static void SwitchWMP_Functions_StaticInit();
    float SwitchWMP_GetAngleVec(vector&, vector&);
    float SwitchWMP_GetDeltaBankingZ();
    object SwitchWMP_GetHolder();
    float SwitchWMP_GetSnap(float);
    object SwitchWMP_GetTargetRafter();
    float SwitchWMP_GetWMPAngleSinceStart();
    float SwitchWMP_GetWMPFrame();
    long SwitchWMP_Ingredient_Interface_Init(SCR*);
    static void SwitchWMP_Ingredient_Interface_StaticInit();
    long SwitchWMP_IsDone();
    long SwitchWMP_IsExited();
    long SwitchWMP_IsInGoodAngle();
    long SwitchWMP_IsPlayerLookingAtMe();
    long SwitchWMP_IsRafterOn();
    long SwitchWMP_IsStarted();
    long SwitchWMP_IsValidLight(float, long);
    long SwitchWMP_IsValid(float);
    long SwitchWMP_LookAtFinished();
    long SwitchWMP_MessageImplementation_Init(SCR*);
    static void SwitchWMP_MessageImplementation_StaticInit();
    void SwitchWMP_PlaySound(long);
    void SwitchWMP_PlayerIn();
    long SwitchWMP_ReinitHandPos();
    void SwitchWMP_ReinitLights();
    void SwitchWMP_Reset();
    long SwitchWMP_SaveFinished();
    void SwitchWMP_SetActive(long);
    void SwitchWMP_SetRotationToSwitch(float);
    void SwitchWMP_Sfx_Activate();
    long SwitchWMP_Sfx_Active_CB(ViD_tt_Stock_&);
    void SwitchWMP_Sfx_Deactivate();
    long SwitchWMP_Sfx_Deactive_CB(ViD_tt_Stock_&);
    long SwitchWMP_ShouldPlaySound_NewPos(float);
    void SwitchWMP_TriggerOnEnding();
    void SwitchWMP_UpdateLight(float);
    void SwitchWMP_Update();
    void SwitchWMP_ValidateLight(long);
    static long TRIGGER_SwitchWMP_Sfx_Active_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_SwitchWMP_Sfx_Deactive_CB(void*, ViD_tt_Stock_&);
};

class RS2_SwitchWMP : public RS2_SwitchWMP_libs {
public:
    void* m_vars;   // 0x5C
    void* m_initVars;   // 0x60
    void* m_staticVars;   // 0x64
    // own part ends at 0x68 (virtual Root starts there in a standalone object)
    RS2_SwitchWMP(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SwitchWMP();
    // non-virtual members (from the original symbols; return types inferred, check them)
    static RS2_SwitchWMP* Create(SCR*);
    static long TRACK_SwitchWMP_Init(void*, unsigned long);
    static long TRACK_SwitchWMP_Loop(void*, unsigned long);
    static long TRACK_SwitchWMP_Saving(void*, unsigned long);
    long _SwitchWMP_Init();
    long _SwitchWMP_Loop();
    long _SwitchWMP_Saving();
};


long RS2_SwitchWMP::_SwitchWMP_Init() {
    SwitchWMP_Sfx_Activate();
    SCR_TrackCurChange_C(lbl_1_bss_9A8);
    return 2;
}

long RS2_SwitchWMP::_SwitchWMP_Loop() {
    Ingredient_LIB* ing = this;
    long v;
    {
        SCR2CPP_Context ctx(ing->m_scr);
        v = *(long*)ing->m_ingrUnk8;
    }
    if (v == 0 && *(long*)((char*)m_vars + 0x3F0) == 0) {
        SwitchWMP_PlayerIn();
    } else if (*(long*)((char*)m_vars + 0x3F0) == 0) {
        SwitchWMP_CheckState();
        SCR* s = *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E78);
        ((RS2_InputManager_libs*)SCR_go_GetNativeObject(s))->InputManager_RequestPointerInvalidity(0.05f);
    }
    return 2;
}

long RS2_SwitchWMP::_SwitchWMP_Saving() {
    if (SCR_i_GetMetaLabel() != 1) {
        DBG_TraceString_C(m_scr, 0, "Actionnable : Saving... \n");
        SCR_SetMetaLabel(1);
    }
    if (SwitchWMP_SaveFinished() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    DBG_TraceString_C(m_scr, 0, "Actionnable : Saving Finished ! \n");
    SCR_TrackCurChange_C(lbl_1_bss_9A8);
    return 2;
}

long RS2_SwitchWMP::TRACK_SwitchWMP_Init(void* self, unsigned long) {
    ((RS2_SwitchWMP_libs*)self)->SwitchWMP_Sfx_Activate();
    SCR_TrackCurChange_C(lbl_1_bss_9A8);
    return 2;
}

long RS2_SwitchWMP::TRACK_SwitchWMP_Loop(void* self, unsigned long) {
    return ((RS2_SwitchWMP*)self)->_SwitchWMP_Loop();
}

long RS2_SwitchWMP::TRACK_SwitchWMP_Saving(void* self, unsigned long) {
    return ((RS2_SwitchWMP*)self)->_SwitchWMP_Saving();
}

RS2_SwitchWMP::RS2_SwitchWMP(SCR* scr) : RS2_SwitchWMP_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_SwitchWMP::~RS2_SwitchWMP() {}

RS2_SwitchWMP* RS2_SwitchWMP::Create(SCR* scr) { return new RS2_SwitchWMP(scr); }

void RS2_SwitchWMP::StaticInit() {
    RS2_SwitchWMP_libs::StaticInit();
    lbl_1_bss_9A8 = (SCR_tt_Function_*)LOA_pt_KeySearchRealAddress(0x7B30472D, 0);
}

void RS2_SwitchWMP::Init(SCR* scr) {}

#pragma push
#pragma warning off (10184)
Quest_LIB* RS2_SwitchWMP::Cast_Quest_LIB() {}
#pragma pop

Ingredient_LIB* RS2_SwitchWMP::Cast_Ingredient_LIB() { return this; }
Message_LIB* RS2_SwitchWMP::Cast_Message_LIB() { return this; }
CheckPoint_LIB* RS2_SwitchWMP::Cast_CheckPoint_LIB() { return this; }
Damage_LIB* RS2_SwitchWMP::Cast_Damage_LIB() { return this; }
