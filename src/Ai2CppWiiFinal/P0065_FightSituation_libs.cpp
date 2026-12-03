#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct ViD_tt_Stock_;
struct MDF;

long SCR_ObjMe_C();
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void OBJ_ControlApplySet_C(OBJ* obj, long v);
void OBJ_ControlRenderSet_C(OBJ* obj, long v);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);

class FightSituation_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    void* m_public;      // 0x1C
    void* m_checkpoints; // 0x20
    void* m_base;        // 0x24
    void* m_commands;    // 0x28
    void* m_init;        // 0x2C
    void* m_msgImpl;     // 0x30
    void* m_accessors;   // 0x34
    FightSituation_libs(SCR* scr);
    virtual ~FightSituation_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    static void FightSituation_Public_StaticInit();
    void* FightSituation_Public_Init(SCR* scr);
    static void FightSituation_Checkpoints_StaticInit();
    void* FightSituation_Checkpoints_Init(SCR* scr);
    static void FightSituation_Base_StaticInit();
    void* FightSituation_Base_Init(SCR* scr);
    static void FightSituation_Commands_StaticInit();
    void* FightSituation_Commands_Init(SCR* scr);
    static void FightSituation_Init_StaticInit();
    void* FightSituation_Init_Init(SCR* scr);
    static void FightSituation_MessageImplementation_StaticInit();
    void* FightSituation_MessageImplementation_Init(SCR* scr);
    static void FightSituation_Accessors_StaticInit();
    void* FightSituation_Accessors_Init(SCR* scr);
    void FightSituation_InitLocal();
    void FightSituation_InitGlobal();
    void FightSituation_Activate();
    void FightSituation_ChallengeFailed_Proxied();
    void FightSituation_EnableCritical(long v);
    void FightSituation_EnableRepop(long v);
    void FightSituation_FinishSituation_Proxied();
    void FightSituation_FinishWaveWithDespawn_Proxied();
    void FightSituation_FinishWaveWithoutDespawn_Proxied();
    void FightSituation_ReInit_Proxied();
    void FightSituation_StartFighting_Proxied();
    static void StaticInit();
    void Init(SCR* scr);
    long FightSituation_FirstInit(ViD_tt_Stock_& stk);
    long FightSituation_LastInit(ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_FirstInit(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_LastInit(void* self, ViD_tt_Stock_& stk);
    float FightSituation_GetRepopProbability();
    float FightSituation_GetTimeBetweenRush();
    float FightSituation_GetTimeBetweenGuardBreaker();
    long FightSituation_GetCliffNotifierNumber();
    float FightSituation_GetAttackGauge_AttackTier();
    float FightSituation_GetAttackGauge_ReadyTier();
    long FightSituation_IsEnemyAttackingAtStart();
    long FightSituation_IsValidate();
    long FightSituation_GetEnemyKilledCount();
    long FightSituation_IsInterruptible();
    object FightSituation_GetWave(long w);
    long FightSituation_GetLoadingUnitKey();
    long FightSituation_IsCritical();
};

// Constructor: __ct__19FightSituation_libsFP3SCR
FightSituation_libs::FightSituation_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    Message_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

FightSituation_libs::~FightSituation_libs() {}

long FightSituation_libs::FightSituation_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FightSituation_InitLocal();
    return 0;
}

long FightSituation_libs::FightSituation_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FightSituation_InitGlobal();
    return 0;
}

long FightSituation_libs::TRIGGER_FightSituation_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_FirstInit(stk);
}

long FightSituation_libs::TRIGGER_FightSituation_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_LastInit(stk);
}

void FightSituation_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    switch (action) {
    case 24:
        FightSituation_Activate();
        break;
    case 25:
        FightSituation_ChallengeFailed_Proxied();
        break;
    case 19:
        FightSituation_EnableCritical(1);
        break;
    case 20:
        FightSituation_EnableCritical(0);
        break;
    case 21:
        FightSituation_EnableRepop(1);
        break;
    case 22:
        FightSituation_EnableRepop(0);
        break;
    case 23:
        FightSituation_FinishSituation_Proxied();
        break;
    case 26:
        FightSituation_FinishWaveWithDespawn_Proxied();
        break;
    case 27:
        FightSituation_FinishWaveWithoutDespawn_Proxied();
        break;
    case 29:
        FightSituation_ReInit_Proxied();
        break;
    case 28:
        FightSituation_StartFighting_Proxied();
        break;
    case 30:
        *(long*)((char*)m_initVars + 0xe8) = 1;
        break;
    case 11:
        OBJ_ControlApplySet_C((OBJ*)m_obj, 1);
        OBJ_ControlRenderSet_C((OBJ*)m_obj, 1);
        break;
    case 12:
        OBJ_ControlApplySet_C((OBJ*)m_obj, 0);
        OBJ_ControlRenderSet_C((OBJ*)m_obj, 0);
        break;
    case 13:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 0);
            if (mdf) MDF_ControlApplySet_C(mdf, 1);
        }
        break;
    case 14:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 1);
            if (mdf) MDF_ControlApplySet_C(mdf, 1);
        }
        break;
    case 15:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 2);
            if (mdf) MDF_ControlApplySet_C(mdf, 1);
        }
        break;
    case 16:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 0);
            if (mdf) MDF_ControlApplySet_C(mdf, 0);
        }
        break;
    case 17:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 1);
            if (mdf) MDF_ControlApplySet_C(mdf, 0);
        }
        break;
    case 18:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 2);
            if (mdf) MDF_ControlApplySet_C(mdf, 0);
        }
        break;
    case 3:
        OBJ_ControlRenderSet_C((OBJ*)m_obj, 1);
        break;
    case 4:
        OBJ_ControlRenderSet_C((OBJ*)m_obj, 0);
        break;
    case 1:
        OBJ_ControlApplySet_C((OBJ*)m_obj, 1);
        break;
    case 2:
        OBJ_ControlApplySet_C((OBJ*)m_obj, 0);
        break;
    case 5:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
            if (mdf) MDF_ControlApplySet_C(mdf, 1);
        }
        break;
    case 8:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
            if (mdf) MDF_ControlApplySet_C(mdf, 0);
        }
        break;
    case 6:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
            if (mdf) MDF_ControlApplySet_C(mdf, 1);
        }
        break;
    case 9:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
            if (mdf) MDF_ControlApplySet_C(mdf, 0);
        }
        break;
    case 7:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
            if (mdf) MDF_ControlApplySet_C(mdf, 1);
        }
        break;
    case 10:
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
            if (mdf) MDF_ControlApplySet_C(mdf, 0);
        }
        break;
    default:
        DBG_TraceString_C(m_scr, 4, "Message : The given action is unrecognized for this object");
        break;
    }
}

// NONMATCHING: 79% SCR_tt_StringID_ is 4 bytes in interfaces.h; original copies 8-byte records
void FightSituation_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    long me1;
    long me2;
    long off = 0;
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x13f4 + off))) {
            long bit = (*(long*)((char*)m_initVars + 0x142c) >> i) & 1;
            if (!bit || arg != 0) {
                me1 = SCR_ObjMe_C();
                ((Message_LIB*)this)->MSGLIB_DebugReception(*(object*)&me1, id, *(long*)((char*)m_initVars + 0x13f0 + off), 1);
            } else {
                me2 = SCR_ObjMe_C();
                ((Message_LIB*)this)->MSGLIB_DebugReception(*(object*)&me2, id, *(long*)((char*)m_initVars + 0x13f0 + off), 0);
            }
            bit = (*(long*)((char*)m_initVars + 0x142c) >> i) & 1;
            if (!bit || arg != 0) {
                *(long*)((char*)m_initVars + 0x142c) |= (1L << i);
                MSGLIB_DoAction(*(long*)((char*)m_initVars + 0x13f0 + off));
            }
        }
        off += 0xc;
    }
}

struct FSMsgRec { SCR_tt_StringID_ id; long arg; };
// forces emission of the __as__ copy that the original file also contains (dont_inline keeps it out of line)
#pragma dont_inline on
void FSMsgRec_CopyId(SCR_tt_StringID_& a, const SCR_tt_StringID_& b) { a = b; }
#pragma dont_inline off
void FightSituation_libs::MSGLIB_RegisterMe() {
    SCR_tt_StringID_ ids[5];
    OBJ* o;
    SCR2CPP_Context ctx(m_scr);
    long i;
    long count = 0;
    for (i = 0; i < 5; i++) {
        SCR_tt_StringID_ tmp = ((FSMsgRec*)((char*)m_initVars + 0x13f4))[i].id;
        if (((Message_LIB*)this)->MSGLIB_IsValidID(tmp)) {
            ids[count].id = ((FSMsgRec*)((char*)m_initVars + 0x13f4))[i].id.id;
            ids[count].id2 = ((FSMsgRec*)((char*)m_initVars + 0x13f4))[i].id.id2;
            count++;
        }
    }
    if (count != 0) {
        o = m_obj;
        OBJ_ListSet_C(o, (long)OBJ_ListGet_C(o) | 0x4000);
        object from;
        *(long*)&from = SCR_ObjMe_C();
        ((Message_LIB*)this)->MSGLIB_CheckMessages(from, ids, count);
    }
}

// NONMATCHING: 99% register allocation of the flags pointer differs (nor/and order)
void FightSituation_libs::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    for (long k = 0; k < 5; k++) {
        if (SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x13f4 + k * 0xc))) {
            long m = 1L << k;
            m = ~m;
            *(long*)((char*)m_initVars + 0x142c) = *(long*)((char*)m_initVars + 0x142c) & m;
        }
    }
}

float FightSituation_libs::FightSituation_GetRepopProbability() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0x30);
}

float FightSituation_libs::FightSituation_GetTimeBetweenRush() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0xc0);
}

float FightSituation_libs::FightSituation_GetTimeBetweenGuardBreaker() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0xc4);
}

long FightSituation_libs::FightSituation_GetCliffNotifierNumber() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x13e0);
}

float FightSituation_libs::FightSituation_GetAttackGauge_AttackTier() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0x28);
}

float FightSituation_libs::FightSituation_GetAttackGauge_ReadyTier() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0x2c);
}

long FightSituation_libs::FightSituation_IsEnemyAttackingAtStart() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)m_vars;
}

long FightSituation_libs::FightSituation_IsValidate() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xe8);
}

long FightSituation_libs::FightSituation_GetEnemyKilledCount() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xb8);
}

long FightSituation_libs::FightSituation_IsInterruptible() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x24);
}

object FightSituation_libs::FightSituation_GetWave(long w) {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + w * 4 + 0xd4);
}

long FightSituation_libs::FightSituation_GetLoadingUnitKey() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x20);
}

long FightSituation_libs::FightSituation_IsCritical() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + 0xc);
}

void FightSituation_libs::StaticInit() {
    FightSituation_Public_StaticInit();
    FightSituation_Checkpoints_StaticInit();
    FightSituation_Base_StaticInit();
    FightSituation_Commands_StaticInit();
    FightSituation_Init_StaticInit();
    FightSituation_MessageImplementation_StaticInit();
    FightSituation_Accessors_StaticInit();
}

void FightSituation_libs::Init(SCR* scr) {
    m_public = FightSituation_Public_Init(scr);
    m_checkpoints = FightSituation_Checkpoints_Init(scr);
    m_base = FightSituation_Base_Init(scr);
    m_commands = FightSituation_Commands_Init(scr);
    m_init = FightSituation_Init_Init(scr);
    m_msgImpl = FightSituation_MessageImplementation_Init(scr);
    m_accessors = FightSituation_Accessors_Init(scr);
}

// Small empty helpers are defined last so they are not inlined into their callers above.
void FightSituation_libs::FightSituation_Commands_StaticInit() {}
void FightSituation_libs::FightSituation_Init_StaticInit() {}
void FightSituation_libs::FightSituation_MessageImplementation_StaticInit() {}
void FightSituation_libs::FightSituation_Accessors_StaticInit() {}
void* FightSituation_libs::FightSituation_Commands_Init(SCR* scr) { return 0; }
void* FightSituation_libs::FightSituation_Init_Init(SCR* scr) { return 0; }
void* FightSituation_libs::FightSituation_MessageImplementation_Init(SCR* scr) { return 0; }
void* FightSituation_libs::FightSituation_Accessors_Init(SCR* scr) { return 0; }
