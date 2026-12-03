#include "ai2cpp/scr2cpp.h"

// Local copies of the interface declarations. interfaces.h declares SCR_tt_Trigger_ as a
// 4-byte struct, but the trigger record passed by value here is 0xE0 bytes (copied to a
// temp and passed by pointer), so this file cannot include interfaces.h.
struct SCR_tt_StringID_ { unsigned long id; };
struct SCR_tt_Trigger_ { char data[0xE0]; };
struct S_Message { long w[3]; };
struct S_DamageContext;

class Message_LIB : public virtual SCR2CPP_Root {
public:
    Message_LIB();
    virtual ~Message_LIB();
    virtual long MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_DoAction(long action);
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id);
    static void StaticInit();
    void Init(SCR* scr);
    long m_msgUnk8;
};

class CheckPoint_LIB : public virtual SCR2CPP_Root {
public:
    CheckPoint_LIB();
    virtual ~CheckPoint_LIB();
    virtual long Actor_GetValidKey(object o);
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual void Actor_CheckpointPersistancy();
    virtual void Actor_UpdateDataFromLastCheckpoint(object o);
    static void StaticInit();
    void Init(SCR* scr);
    long m_chkUnk8;
};

class Damage_LIB : public virtual SCR2CPP_Root {
public:
    Damage_LIB();
    virtual ~Damage_LIB();
    virtual void Actor_TakeDamage(S_DamageContext ctx);
    virtual void Actor_DamageContext_Reset(S_DamageContext& ctx);
    static void StaticInit();
    void Init(SCR* scr);
    long m_dmgUnk8;
};

// Declaration-only chain (layout and vtable order); bodies live in other packets.
class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual long Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext ctx);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual long Actor_GetPosition();
    virtual long Actor_GetSpecialMoveStartPos();
    virtual long Actor_GetLookAtPos();
    virtual long Actor_GetPointingZoneCenter();
    virtual long Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual long Actor_GetSnapDistance();
    virtual long Actor_GetColDistance();
    virtual long Actor_GetAutoLockingRange();
    virtual long Actor_GetPointingZoneRadius();
    virtual long Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual long Actor_GetTimeOfDeath();
    virtual long Actor_GetDeathLatency();
    virtual long Actor_GetNumImpactAreas();
    virtual long Actor_GetImpactAreaObject(long);
    virtual long Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual long Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual long Actor_GetLastCheckWall();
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
    virtual long MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg);
    virtual void MSGLIB_RegisterMe();
    void Trigger_CheckAndExec(SCR_tt_Trigger_ trig);
    void Trigger_CheckAndSendMessage(S_Message msg);
    static void StaticInit();
    void Init(SCR* scr);
    char pad34[0x50 - 0x34];
};

class RS2_Trigger_Base : public RS2_Trigger_Base_libs {
public:
    virtual ~RS2_Trigger_Base();
    virtual void _RS2_Trigger_Test();
};

class RS2_Trigger_Receiver_libs : public RS2_Trigger_Base, public virtual CheckPoint_LIB {
public:
    RS2_Trigger_Receiver_libs(SCR* scr);
    virtual ~RS2_Trigger_Receiver_libs();
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual void Actor_CheckpointPersistancy();
    static void StaticInit();
    void Init(SCR* scr);
    char pad50[0x6C - 0x54];
};

class RS2_Trigger_Receiver : public RS2_Trigger_Receiver_libs {
public:
    void* m_vars;        // 0x6C
    void* m_initVars;    // 0x70
    void* m_staticVars;  // 0x74
    RS2_Trigger_Receiver(SCR* scr);
    virtual ~RS2_Trigger_Receiver();
    static RS2_Trigger_Receiver* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _Trigger_Receiver_Loop();
    static long TRACK_Trigger_Receiver_Loop(void* self, unsigned long);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

float TIME_GetDT_C();
void TIME_FloatDtDiminution_C(float& f);

long RS2_Trigger_Receiver::_Trigger_Receiver_Loop() {
    if (*(long*)((char*)m_vars + 0x14) != 0) {
        float dt = TIME_GetDT_C();
        *(float*)((char*)m_vars + 0x18) = *(float*)((char*)m_vars + 0x18) - dt;
        if (*(long*)((char*)m_vars + 0x10) >= *(long*)((char*)m_vars + 0x4)) {
            if (*(long*)((char*)m_initVars + 0x9a0) == 0) {
                *(long*)((char*)m_initVars + 0x9a0) = 1;
                *(float*)((char*)m_initVars + 0x998) = 0.0f;
                for (int i = 0; i < 10; i++) {
                    char* q = (char*)m_initVars + i * 4;
                    if (*(float*)((char*)m_initVars + 0x998) < *(float*)(q + 0x8d0)) {
                        *(float*)((char*)m_initVars + 0x998) = *(float*)(q + 0x8d0);
                    }
                }
                for (int i = 0; i < 10; i++) {
                    char* q = (char*)m_initVars + i * 4;
                    if (*(float*)((char*)m_initVars + 0x998) < *(float*)(q + 0x970)) {
                        *(float*)((char*)m_initVars + 0x998) = *(float*)(q + 0x970);
                    }
                }
                *(float*)((char*)m_initVars + 0x99c) = *(float*)((char*)m_initVars + 0x998);
            }
            int k = 0;
            for (int i = 0; i < 10; i++) {
                if (*(long*)((char*)m_initVars + 0x9a4 + i * 4) == 0) {
                    if (*(float*)((char*)m_initVars + 0x8d0 + i * 4) <=
                        *(float*)((char*)m_initVars + 0x99c) - *(float*)((char*)m_initVars + 0x998)) {
                        SCR_tt_Trigger_ trig = *(SCR_tt_Trigger_*)((char*)m_initVars + 0x10 + i * 0xE0);
                        Trigger_CheckAndExec(trig);
                        *(long*)((char*)m_initVars + 0x9a4 + i * 4) = 1;
                    }
                }
            }
            for (k = 0; k < 10; k++) {
                if (*(long*)((char*)m_initVars + 0x9cc + k * 4) == 0) {
                    if (*(float*)((char*)m_initVars + 0x970 + k * 4) <=
                        *(float*)((char*)m_initVars + 0x99c) - *(float*)((char*)m_initVars + 0x998)) {
                        *(long*)((char*)m_initVars + 0x9cc + k * 4) = 1;
                        S_Message msg = *(S_Message*)((char*)m_initVars + 0x8f8 + k * 0xC);
                        Trigger_CheckAndSendMessage(msg);
                    }
                }
            }
            TIME_FloatDtDiminution_C(*(float*)((char*)m_initVars + 0x998));
        } else {
            if (*(long*)((char*)m_vars + 0x8) != 0) {
                if (*(float*)((char*)m_vars + 0x18) <= 0.0f) {
                    *(long*)((char*)m_vars + 0x14) = 0;
                    *(long*)((char*)m_vars + 0x10) = 0;
                }
            }
        }
    }
    return 2;
}

long RS2_Trigger_Receiver::TRACK_Trigger_Receiver_Loop(void* self, unsigned long) {
    return ((RS2_Trigger_Receiver*)self)->_Trigger_Receiver_Loop();
}

RS2_Trigger_Receiver::RS2_Trigger_Receiver(SCR* scr) : RS2_Trigger_Receiver_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Trigger_Receiver::~RS2_Trigger_Receiver() {}

RS2_Trigger_Receiver* RS2_Trigger_Receiver::Create(SCR* scr) {
    return new RS2_Trigger_Receiver(scr);
}

void RS2_Trigger_Receiver::StaticInit() {
    RS2_Trigger_Receiver_libs::StaticInit();
}

void RS2_Trigger_Receiver::Init(SCR* scr) {}

Quest_LIB* RS2_Trigger_Receiver::Cast_Quest_LIB() {}

Ingredient_LIB* RS2_Trigger_Receiver::Cast_Ingredient_LIB() {}

Message_LIB* RS2_Trigger_Receiver::Cast_Message_LIB() { return this; }

CheckPoint_LIB* RS2_Trigger_Receiver::Cast_CheckPoint_LIB() { return this; }

Damage_LIB* RS2_Trigger_Receiver::Cast_Damage_LIB() { return this; }
