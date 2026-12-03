#include "ai2cpp/interfaces.h"

#include "ai2cpp/interfaces.h"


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
    void TExec_Activate(ViD_tt_Stock_&);
    long TExec_GiveDamage(ViD_tt_Stock_&);
    long TExec_RegisterForTargetting(ViD_tt_Stock_&);
    void TExec_SetCurrentHealth(ViD_tt_Stock_&);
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

class RS2_UniversalTrigger_libs : public RS2_Actor {
public:
    void* m_vars;   // 0x30
    void* m_initVars;   // 0x34
    void* m_staticVars;   // 0x38
    long m_UniversalTrigger_Functions_Init_3c;   // 0x3C
    // own part ends at 0x40 (virtual Root starts there in a standalone object)
    RS2_UniversalTrigger_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_UniversalTrigger_libs();
    // non-virtual members (from the original symbols; return types inferred, check them)
    long CB_OnActivateUTrigger(ViD_tt_Stock_&);
    static long TRIGGER_CB_OnActivateUTrigger(void*, ViD_tt_Stock_&);
    long UTrigger_CheckAndExec(SCR_tt_Trigger_);
    void UTrigger_Init();
    long UTrigger_TestCondition();
    long UniversalTrigger_Functions_Init(SCR*);
    static void UniversalTrigger_Functions_StaticInit();
};


struct SCR_tt_Trigger_ { char raw[0xE0]; };
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct SCR_tt_Function_;

long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
long SCR_CallTrigger_C(SCR_tt_Trigger_* t);
SCR_tt_Signal_ SCR_CreateSignal(SCR* s, char* n, long (*f)(void*, ViD_tt_Stock_&));
long SCR_CBAdd_C(SCR*, long, SCR_tt_Signal_*);
void* SCR_MdfMe_C();
float TIME_Get_C();
void SCR_TrackChange_C(long, SCR_tt_Function_*);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

static void* lbl_1_bss_9F0;

#define UT_TRIG(off) (*(SCR_tt_Trigger_*)((char*)m_initVars + (off)))

long RS2_UniversalTrigger_libs::CB_OnActivateUTrigger(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    UTrigger_Init();
    return 1;
}

long RS2_UniversalTrigger_libs::UTrigger_CheckAndExec(SCR_tt_Trigger_ trig) {
    SCR2CPP_Context ctx(m_scr);
    if (SCR_IsValidTrigger_C(&trig)) {
        long r = SCR_CallTrigger_C(&trig);
        return r;
    }
    return 0;
}

void RS2_UniversalTrigger_libs::UTrigger_Init() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 10; i++) {
        *(long*)((char*)m_initVars + 0x14A4 + i * 4) = 0;
    }
    *(long*)((char*)m_initVars + 0x14A0) = 0;
    *(long*)((char*)m_initVars + 0x149C) = 0;
    *(long*)((char*)m_initVars + 0x14D8) = 0;
    *(long*)((char*)m_initVars + 0x14E0) = 0;
    *(long*)((char*)m_initVars + 0x14E4) = 0;
    *(float*)((char*)m_initVars + 0x14D4) = 0.0f;
    if (*(long*)((char*)m_initVars + 0x2BC) != 0) {
        *(float*)((char*)m_initVars + 0x14DC) = TIME_Get_C();
    }
    if (*(long*)((char*)m_initVars + 0x14EC) == 0) {
        *(void**)((char*)m_initVars + 0x14EC) = SCR_MdfMe_C();
    }
    if (*(long*)((char*)m_initVars + 0x14EC) != 0) {
        if (*(long*)((char*)m_initVars + 0x14E8) == 0) {
            SCR_tt_Signal_ sig;
            ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, "CB_OnActivateUTrigger", &RS2_UniversalTrigger_libs::TRIGGER_CB_OnActivateUTrigger);
            *(long*)((char*)m_initVars + 0x14E8) = SCR_CBAdd_C((SCR*)*(void**)((char*)m_initVars + 0x14EC), 0x14FFFF, &sig);
        }
    }
    SCR_TrackChange_C(1, (SCR_tt_Function_*)lbl_1_bss_9F0);
}

long RS2_UniversalTrigger_libs::UTrigger_TestCondition() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    switch (*(unsigned long*)((char*)m_initVars + 0x2B0)) {
    case 1:
        r = UTrigger_CheckAndExec(UT_TRIG(0x10));
        break;
    case 2:
        r = UTrigger_CheckAndExec(UT_TRIG(0x10)) != 0;
        if (r) r = UTrigger_CheckAndExec(UT_TRIG(0xF0)) != 0;
        break;
    case 3:
        r = UTrigger_CheckAndExec(UT_TRIG(0x10)) != 0;
        if (r) r = UTrigger_CheckAndExec(UT_TRIG(0xF0)) != 0;
        if (r) r = UTrigger_CheckAndExec(UT_TRIG(0x1D0)) != 0;
        break;
    case 4:
        r = UTrigger_CheckAndExec(UT_TRIG(0x10)) != 0;
        if (!r) r = UTrigger_CheckAndExec(UT_TRIG(0xF0)) != 0;
        break;
    case 5:
        r = UTrigger_CheckAndExec(UT_TRIG(0x10)) != 0;
        if (!r) r = UTrigger_CheckAndExec(UT_TRIG(0xF0)) != 0;
        if (!r) r = UTrigger_CheckAndExec(UT_TRIG(0x1D0)) != 0;
        break;
    case 6:
        r = UTrigger_CheckAndExec(UT_TRIG(0x10)) != 0;
        if (r) r = UTrigger_CheckAndExec(UT_TRIG(0xF0)) != 0;
        if (!r) r = UTrigger_CheckAndExec(UT_TRIG(0x1D0)) != 0;
        break;
    case 7:
        r = UTrigger_CheckAndExec(UT_TRIG(0x10)) != 0;
        if (!r) r = UTrigger_CheckAndExec(UT_TRIG(0xF0)) != 0;
        if (r) r = UTrigger_CheckAndExec(UT_TRIG(0x1D0)) != 0;
        break;
    case 8:
        r = UTrigger_CheckAndExec(UT_TRIG(0x10)) != 0;
        if (r) r = UTrigger_CheckAndExec(UT_TRIG(0xF0)) == 0;
        break;
    default:
        break;
    }
    return r;
}

long RS2_UniversalTrigger_libs::TRIGGER_CB_OnActivateUTrigger(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_UniversalTrigger_libs*)self)->CB_OnActivateUTrigger(stk);
}

RS2_UniversalTrigger_libs::RS2_UniversalTrigger_libs(SCR* scr) : RS2_Actor(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_UniversalTrigger_Functions_Init_3c = UniversalTrigger_Functions_Init(scr);
}

RS2_UniversalTrigger_libs::~RS2_UniversalTrigger_libs() {}

void RS2_UniversalTrigger_libs::StaticInit() {
    UniversalTrigger_Functions_StaticInit();
}

void RS2_UniversalTrigger_libs::Init(SCR* scr) {
    m_UniversalTrigger_Functions_Init_3c = UniversalTrigger_Functions_Init(scr);
}

void RS2_UniversalTrigger_libs::UniversalTrigger_Functions_StaticInit() {
    lbl_1_bss_9F0 = LOA_pt_KeySearchRealAddress(0x1A303890, 0);
}

long RS2_UniversalTrigger_libs::UniversalTrigger_Functions_Init(SCR* scr) {
    return 0;
}
