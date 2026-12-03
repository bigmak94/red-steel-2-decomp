#include "ai2cpp/interfaces.h"

struct MDF;
long SCR_ObjMe_C();
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
void MDF_ControlApplySet_C(MDF* m, long v);
long MDF_IsApply_C(MDF* m);

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad0C[0x30 - 0xC];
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

class RS2_Actionnable_libs : public RS2_Actor, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;          // 0x38
    void* m_initVars;      // 0x3C
    void* m_staticVars;    // 0x40
    void* m_pubInit;       // 0x44
    void* m_funcInit;      // 0x48
    void* m_cmdInit;       // 0x4C
    void* m_msgInit;       // 0x50
    void* m_cbInit;        // 0x54
    void* m_chkInit;       // 0x58
    RS2_Actionnable_libs(SCR* scr);
    virtual ~RS2_Actionnable_libs();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actionnable_Activate(long);
    virtual void Actionnable_Reset(long);
    virtual long Actionnable_IsOn();
    virtual long Actionnable_GetType();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    void Actionnable_SetGoodVisual();
    virtual long Actor_CheckpointPersistancy();
    static void Actionnable_InitCallback_StaticInit();
    long Actionnable_InitCallback_Init(SCR* scr);
    static void Actionnable_Checkpoints_StaticInit();
    long Actionnable_Checkpoints_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    static void Actionnable_Public_StaticInit();
    long Actionnable_Public_Init(SCR* scr);
    static void Actionnable_Functions_StaticInit();
    long Actionnable_Functions_Init(SCR* scr);
    static void Actionnable_Commands_StaticInit();
    long Actionnable_Commands_Init(SCR* scr);
    static void Actionnable_MessageImplementation_StaticInit();
    long Actionnable_MessageImplementation_Init(SCR* scr);
};


void RS2_Actionnable_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (*data & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (*data & 0x40000000) != 0);
        MDF* m;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x20000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x10000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x08000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x04000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x02000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x01000000) != 0);
        *(long*)m_vars = ((unsigned long)data[0] >> 23) & 1;
        *(long*)((char*)m_initVars + 0x9d8) = (unsigned long)data[1] >> 31;
        *(long*)((char*)m_initVars + 0x9dc) = ((unsigned long)data[1] >> 30) & 1;
        *(long*)((char*)m_initVars + 0x9e0) = ((unsigned long)data[1] >> 29) & 1;
        *(long*)((char*)m_initVars + 0xa54) = data[1] & 0x1f;
        Actionnable_SetGoodVisual();
    } else {
        if (OBJ_IsApply_C(m_obj)) *data |= 0x80000000;
        if (OBJ_IsRender_C(m_obj)) *data |= 0x40000000;
        MDF* m;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0 && MDF_IsApply_C(m)) *data |= 0x20000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0 && MDF_IsApply_C(m)) *data |= 0x10000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0 && MDF_IsApply_C(m)) *data |= 0x08000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0 && MDF_IsApply_C(m)) *data |= 0x04000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0 && MDF_IsApply_C(m)) *data |= 0x02000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0 && MDF_IsApply_C(m)) *data |= 0x01000000;
        if (*(long*)m_vars != 0) *data |= 0x00800000;
        data[1] |= (*(long*)((char*)m_initVars + 0x9d8) & 1) << 31;
        data[1] |= (*(long*)((char*)m_initVars + 0x9dc) & 1) << 30;
        data[1] |= (*(long*)((char*)m_initVars + 0x9e0) & 1) << 29;
        *(long*)((char*)m_initVars + 0xa54) = *(long*)((char*)m_initVars + 0xa54) | (*(long*)((char*)m_initVars + 0xa54) >> 5);
        data[1] |= *(long*)((char*)m_initVars + 0xa54) & 0x1f;
    }
}

long RS2_Actionnable_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return ((long*)m_initVars)[0x14/4];
}

RS2_Actionnable_libs::RS2_Actionnable_libs(SCR* scr) : RS2_Actor(scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_Actionnable_libs::~RS2_Actionnable_libs() {}

void RS2_Actionnable_libs::StaticInit() {
    Actionnable_Public_StaticInit();
    Actionnable_Functions_StaticInit();
    Actionnable_Commands_StaticInit();
    Actionnable_MessageImplementation_StaticInit();
    Actionnable_InitCallback_StaticInit();
    Actionnable_Checkpoints_StaticInit();
}

void RS2_Actionnable_libs::Init(SCR* scr) {
    m_pubInit = (void*)Actionnable_Public_Init(scr);
    m_funcInit = (void*)Actionnable_Functions_Init(scr);
    m_cmdInit = (void*)Actionnable_Commands_Init(scr);
    m_msgInit = (void*)Actionnable_MessageImplementation_Init(scr);
    m_cbInit = (void*)Actionnable_InitCallback_Init(scr);
    m_chkInit = (void*)Actionnable_Checkpoints_Init(scr);
}

void RS2_Actionnable_libs::Actionnable_InitCallback_StaticInit() {}

long RS2_Actionnable_libs::Actionnable_InitCallback_Init(SCR* scr) { return 0; }

void RS2_Actionnable_libs::Actionnable_Checkpoints_StaticInit() {}

long RS2_Actionnable_libs::Actionnable_Checkpoints_Init(SCR* scr) { return 0; }

