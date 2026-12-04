#include "ai2cpp/interfaces.h"

struct SCR_tt_Trigger_ { char data[0xE0]; };
struct SCR_tt_Function_;
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
long SCR_b_CheckMetaWait();
void SCR_InitMetaWait(float t);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
static void* lbl_1_bss_338;  // owned by this unit (statics: declaration order = .bss order)
static void* lbl_1_bss_33C;

// Declaration-only chain up to RS2_Trigger_Base (layout and vtable order).
class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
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
    char pad0C[0x30 - 0x0C];
};

class RS2_Actor : public RS2_Actor_libs, public virtual Message_LIB {
};

class RS2_Trigger_Base_libs : public RS2_Actor {
public:
    virtual ~RS2_Trigger_Base_libs();
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Trigger_ReinitAfterProcess();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg);
    virtual void MSGLIB_RegisterMe();
    long Trigger_CheckAndExec(SCR_tt_Trigger_ trig);
    char pad34[0x50 - 0x34];
};

class RS2_Trigger_Base : public RS2_Trigger_Base_libs {
public:
    RS2_Trigger_Base(SCR* scr);
    virtual ~RS2_Trigger_Base();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual long _RS2_Trigger_Test();
};

class RS2_MultiTrigger_libs : public RS2_Trigger_Base {
public:
    RS2_MultiTrigger_libs(SCR* scr);
    virtual ~RS2_MultiTrigger_libs();
    static void StaticInit();
    void Init(SCR* scr);
    void* m_vars;        // 0x50
    void* m_initVars;    // 0x54
    void* m_staticVars;  // 0x58
};

class RS2_MultiTrigger : public RS2_MultiTrigger_libs {
public:
    void* m_vars;        // 0x5C
    void* m_initVars;    // 0x60
    void* m_staticVars;  // 0x64
    RS2_MultiTrigger(SCR* scr);
    virtual ~RS2_MultiTrigger();
    static RS2_MultiTrigger* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual long _RS2_Trigger_Test();
    long _RS2_Trigger_Test00();
    static long TRACK_RS2_Trigger_Test(void* self, unsigned long flag);
    static long TRACK_RS2_Trigger_Test00(void* self, unsigned long flag);
};

#define RS2_TRIG(i) (*(SCR_tt_Trigger_*)((char*)m_vars + 4 + 0xE0 * (i)))

// _RS2_Trigger_Test__16RS2_MultiTriggerFv
long RS2_MultiTrigger::_RS2_Trigger_Test() {
    if (SCR_i_GetMetaLabel() != 1) {
        if (Actor_IsActive()) {
            SCR_SetMetaLabel(1);
            SCR_InitMetaWait(*(float*)((char*)m_initVars + 0xc));
            return 1;
        }
        goto END;
    }
    if (SCR_b_CheckMetaWait() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    switch (*(unsigned long*)((char*)m_vars + 0x2a4)) {
    case 1:
        if (Trigger_CheckAndExec(RS2_TRIG(0))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 2:
        if (Trigger_CheckAndExec(RS2_TRIG(1))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 3:
        if (Trigger_CheckAndExec(RS2_TRIG(2))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 4:
        if (Trigger_CheckAndExec(RS2_TRIG(0)) && Trigger_CheckAndExec(RS2_TRIG(1))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 5:
        if (Trigger_CheckAndExec(RS2_TRIG(0)) && Trigger_CheckAndExec(RS2_TRIG(2))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 6:
        if (Trigger_CheckAndExec(RS2_TRIG(1)) && Trigger_CheckAndExec(RS2_TRIG(2))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 7:
        if (Trigger_CheckAndExec(RS2_TRIG(0)) && Trigger_CheckAndExec(RS2_TRIG(1)) && Trigger_CheckAndExec(RS2_TRIG(2))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 8:
        if (Trigger_CheckAndExec(RS2_TRIG(0)) || Trigger_CheckAndExec(RS2_TRIG(1))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 9:
        if (Trigger_CheckAndExec(RS2_TRIG(0)) || Trigger_CheckAndExec(RS2_TRIG(2))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 10:
        if (Trigger_CheckAndExec(RS2_TRIG(1)) || Trigger_CheckAndExec(RS2_TRIG(2))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 11:
        if (Trigger_CheckAndExec(RS2_TRIG(0)) || Trigger_CheckAndExec(RS2_TRIG(1)) || Trigger_CheckAndExec(RS2_TRIG(2))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 12:
        if ((Trigger_CheckAndExec(RS2_TRIG(0)) && Trigger_CheckAndExec(RS2_TRIG(1))) || Trigger_CheckAndExec(RS2_TRIG(2))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 13:
        if ((Trigger_CheckAndExec(RS2_TRIG(0)) || Trigger_CheckAndExec(RS2_TRIG(1))) && Trigger_CheckAndExec(RS2_TRIG(2))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    case 14:
        if (Trigger_CheckAndExec(RS2_TRIG(0)) && !Trigger_CheckAndExec(RS2_TRIG(1))) SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_33C);
        break;
    default:
        break;
    }
END:
    return 2;
}

// _RS2_Trigger_Test00__16RS2_MultiTriggerFv
long RS2_MultiTrigger::_RS2_Trigger_Test00() {
    Actor_Activate(1);
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_338);
    return 2;
}

// TRACK_RS2_Trigger_Test__16RS2_MultiTriggerFPvUl
long RS2_MultiTrigger::TRACK_RS2_Trigger_Test(void* self, unsigned long flag) {
    if (flag) {
        return ((RS2_MultiTrigger*)self)->_RS2_Trigger_Test();
    }
    return ((RS2_MultiTrigger*)self)->RS2_MultiTrigger::_RS2_Trigger_Test();
}

// TRACK_RS2_Trigger_Test00__16RS2_MultiTriggerFPvUl
long RS2_MultiTrigger::TRACK_RS2_Trigger_Test00(void* self, unsigned long flag) {
    return ((RS2_MultiTrigger*)self)->_RS2_Trigger_Test00();
}

// __ct__16RS2_MultiTriggerFP3SCR
RS2_MultiTrigger::RS2_MultiTrigger(SCR* scr) : RS2_MultiTrigger_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__16RS2_MultiTriggerFv
RS2_MultiTrigger::~RS2_MultiTrigger() {}

// Create__16RS2_MultiTriggerFP3SCR
RS2_MultiTrigger* RS2_MultiTrigger::Create(SCR* scr) { return new RS2_MultiTrigger(scr); }

// StaticInit__16RS2_MultiTriggerFv
void RS2_MultiTrigger::StaticInit() {
    RS2_MultiTrigger_libs::StaticInit();
    lbl_1_bss_33C = LOA_pt_KeySearchRealAddress(0x0f305109, 0);
    lbl_1_bss_338 = LOA_pt_KeySearchRealAddress(0x0f305110, 0);
}

// Init__16RS2_MultiTriggerFP3SCR
void RS2_MultiTrigger::Init(SCR* scr) {}

// Cast_Quest_LIB__16RS2_MultiTriggerFv
Quest_LIB* RS2_MultiTrigger::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__16RS2_MultiTriggerFv
Ingredient_LIB* RS2_MultiTrigger::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__16RS2_MultiTriggerFv
Message_LIB* RS2_MultiTrigger::Cast_Message_LIB() { return this; }

// Cast_CheckPoint_LIB__16RS2_MultiTriggerFv
CheckPoint_LIB* RS2_MultiTrigger::Cast_CheckPoint_LIB() {}

// Cast_Damage_LIB__16RS2_MultiTriggerFv
Damage_LIB* RS2_MultiTrigger::Cast_Damage_LIB() { return this; }
