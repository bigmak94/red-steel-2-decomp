#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct ViD_tt_Stock_;

OBJ* SCR_ObjMe_C();
struct MDF;
MDF* OBJ_MDFGet_C(OBJ* obj, long a, long b);
void OBJ_ControlApplySet_C(OBJ* obj, long v);
void OBJ_ControlRenderSet_C(OBJ* obj, long v);
long OBJ_IsApply_C(OBJ* obj);
long OBJ_IsRender_C(OBJ* obj);
void MDF_ControlApplySet_C(MDF* mdf, long v);
long MDF_IsApply_C(MDF* mdf);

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

class RS2_Trigger_Base_libs : public RS2_Actor, public virtual Message_LIB {
public:
    void* m_vars;   // 0x34
    void* m_initVars;   // 0x38
    void* m_staticVars;   // 0x3C
    void* m_RS2_Trigger_Functions_Init_40;   // 0x40
    // own part ends at 0x44 (virtual Root starts there in a standalone object)
    RS2_Trigger_Base_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Trigger_Base_libs();
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Trigger_ReinitAfterProcess();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    // non-virtual members (from the original symbols; return types inferred, check them)
    long RS2_Trigger_Functions_Init(SCR*);
    static void RS2_Trigger_Functions_StaticInit();
    long Trigger_CheckAndExec(SCR_tt_Trigger_);
    long Trigger_CheckAndSendMessage(S_Message);
};

class RS2_Trigger_Base : public RS2_Trigger_Base_libs {
public:
    void* m_vars;   // 0x44
    void* m_initVars;   // 0x48
    void* m_staticVars;   // 0x4C
    // own part ends at 0x50 (virtual Root starts there in a standalone object)
    RS2_Trigger_Base(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Trigger_Base();
    virtual long _RS2_Trigger_Test();
    // non-virtual members (from the original symbols; return types inferred, check them)
    static RS2_Trigger_Base* Create(SCR*);
    static long TRACK_RS2_Trigger_Exec(void*, unsigned long);
    static long TRACK_RS2_Trigger_Test(void*, unsigned long);
    long _RS2_Trigger_Exec();
};

class RS2_Trigger_Receiver_libs : public RS2_Trigger_Base, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x54
    void* m_initVars;   // 0x58
    void* m_staticVars;   // 0x5C
    char m_pad60[0xC];   // unknown members up to 0x6C
    // own part ends at 0x6C (virtual Root starts there in a standalone object)
    RS2_Trigger_Receiver_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Trigger_Receiver_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    // non-virtual members (from the original symbols; return types inferred, check them)
    static long TRIGGER_Trigger_Receiver_Decrease(void*, ViD_tt_Stock_&);
    static long TRIGGER_Trigger_Receiver_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Trigger_Receiver_Increase(void*, ViD_tt_Stock_&);
    static long TRIGGER_Trigger_Receiver_Reset(void*, ViD_tt_Stock_&);
    void* Trigger_Receiver_CB_Init(SCR*);
    static void Trigger_Receiver_CB_StaticInit();
    void* Trigger_Receiver_Checkpoints_Init(SCR*);
    static void Trigger_Receiver_Checkpoints_StaticInit();
    long Trigger_Receiver_Decrease(ViD_tt_Stock_&);
    long Trigger_Receiver_FirstInit(ViD_tt_Stock_&);
    long Trigger_Receiver_Increase(ViD_tt_Stock_&);
    void* Trigger_Receiver_InitCallback_Init(SCR*);
    static void Trigger_Receiver_InitCallback_StaticInit();
    long Trigger_Receiver_Reset(ViD_tt_Stock_&);
};

RS2_Trigger_Receiver_libs::RS2_Trigger_Receiver_libs(SCR* scr) : RS2_Trigger_Base(scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    FLD(void*, this, 0x54) = SCR_go_GetVars(scr);
    FLD(void*, this, 0x58) = SCR_go_GetInitVars(scr);
    FLD(void*, this, 0x5c) = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_Trigger_Receiver_libs::~RS2_Trigger_Receiver_libs() {}

void RS2_Trigger_Receiver_libs::StaticInit() {
    Trigger_Receiver_CB_StaticInit();
    Trigger_Receiver_Checkpoints_StaticInit();
    Trigger_Receiver_InitCallback_StaticInit();
}

void RS2_Trigger_Receiver_libs::Init(SCR* scr) {
    FLD(void*, this, 0x60) = Trigger_Receiver_CB_Init(scr);
    FLD(void*, this, 0x64) = Trigger_Receiver_Checkpoints_Init(scr);
    FLD(void*, this, 0x68) = Trigger_Receiver_InitCallback_Init(scr);
}

void RS2_Trigger_Receiver_libs::Trigger_Receiver_CB_StaticInit() {}

void* RS2_Trigger_Receiver_libs::Trigger_Receiver_CB_Init(SCR* scr) {
    return 0;
}

void RS2_Trigger_Receiver_libs::Trigger_Receiver_Checkpoints_StaticInit() {}

void* RS2_Trigger_Receiver_libs::Trigger_Receiver_Checkpoints_Init(SCR* scr) {
    return 0;
}

void RS2_Trigger_Receiver_libs::Trigger_Receiver_InitCallback_StaticInit() {}

void* RS2_Trigger_Receiver_libs::Trigger_Receiver_InitCallback_Init(SCR* scr) {
    return 0;
}

long RS2_Trigger_Receiver_libs::Trigger_Receiver_Increase(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x58), 0x4) != 0 && FLD(long, FLD(void*, this, 0x58), 0x8) != 0) {
        return 0;
    }
    FLD(long, FLD(void*, this, 0x54), 0x10) = FLD(long, FLD(void*, this, 0x54), 0x10) + 1;
    if (FLD(long, FLD(void*, this, 0x54), 0x14) == 0) {
        FLD(long, FLD(void*, this, 0x54), 0x14) = 1;
        FLD(float, FLD(void*, this, 0x54), 0x18) = FLD(float, FLD(void*, this, 0x54), 0xc);
    }
    return 1;
}

long RS2_Trigger_Receiver_libs::Trigger_Receiver_Decrease(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x54), 0x10) = FLD(long, FLD(void*, this, 0x54), 0x10) - 1;
    return 1;
}

long RS2_Trigger_Receiver_libs::Trigger_Receiver_Reset(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x54), 0x10) = 0;
    FLD(float, FLD(void*, this, 0x54), 0x18) = 0.0f;
    FLD(long, FLD(void*, this, 0x54), 0x14) = 0;
    FLD(long, FLD(void*, this, 0x58), 0x8) = 0;
    return 1;
}

long RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_Increase(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Trigger_Receiver_libs*)self)->Trigger_Receiver_Increase(stk);
}

long RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_Decrease(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Trigger_Receiver_libs*)self)->Trigger_Receiver_Decrease(stk);
}

long RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_Reset(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Trigger_Receiver_libs*)self)->Trigger_Receiver_Reset(stk);
}

struct TrigVC : public virtual SCR2CPP_Root {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(object* o);
};

long RS2_Trigger_Receiver_libs::Trigger_Receiver_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    void* h = SCR_ObjMe_C();
    object* po = (object*)&h;
    void* cp = (void*)this;
    if (this) {
        cp = FLD(void*, this, 0x50);
    }
    ((TrigVC*)cp)->f4(po);
    return 0;
}

long RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Trigger_Receiver_libs*)self)->Trigger_Receiver_FirstInit(stk);
}

long RS2_Trigger_Receiver_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x58), 0xa10);
}

void RS2_Trigger_Receiver_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode) {
        OBJ_ControlApplySet_C(m_obj, (data[0] & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[0] & 0x40000000) != 0);
        MDF* mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 0);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x20000000) != 0);
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 1);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x10000000) != 0);
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 2);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x08000000) != 0);
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 0);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x04000000) != 0);
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 1);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x02000000) != 0);
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 2);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x01000000) != 0);
        FLD(float, FLD(void*, this, 0x54), 0x18) = (float)(long)((((unsigned long)data[0]) >> 8) & 0xFFFF);
        for (long i = 0; i < 10; i++) {
            FLD(long, (char*)FLD(void*, this, 0x58) + i * 4, 0x9a4) = (data[1] >> (31 - i)) & 1;
        }
        for (long i = 0; i < 10; i++) {
            FLD(long, (char*)FLD(void*, this, 0x58) + i * 4, 0x9cc) = (data[1] >> (21 - i)) & 1;
        }
        FLD(long, FLD(void*, this, 0x54), 0x10) = (unsigned long)data[1] >> 25;
        FLD(long, FLD(void*, this, 0x54), 0x14) = (data[1] >> 24) & 1;
    } else {
        if (OBJ_IsApply_C(m_obj)) data[0] |= 0x80000000;
        if (OBJ_IsRender_C(m_obj)) data[0] |= 0x40000000;
        MDF* mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 0);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x20000000;
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 1);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x10000000;
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 2);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x08000000;
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 0);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x04000000;
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 1);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x02000000;
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 2);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x01000000;
        data[0] = data[0] | ((((long)FLD(float, FLD(void*, this, 0x54), 0x18)) & 0xFFFF) << 8);
        for (long i = 0; i < 10; i++) {
            data[1] |= (FLD(long, (i * 4) + (char*)FLD(void*, this, 0x58), 0x9a4) & 1) << (31 - i);
        }
        for (long i = 0; i < 10; i++) {
            data[1] |= (FLD(long, (i * 4) + (char*)FLD(void*, this, 0x58), 0x9cc) & 1) << (21 - i);
        }
        data[1] |= (FLD(long, FLD(void*, this, 0x54), 0x10) & 0x7f) << 25;
        data[1] |= (FLD(long, FLD(void*, this, 0x54), 0x14) & 1) << 24;
    }
}
