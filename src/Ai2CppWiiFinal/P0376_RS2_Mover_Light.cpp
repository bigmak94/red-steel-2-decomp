#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct S_Message { long a, b, c; };
struct SCR_tt_Trigger_;
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
long SCR_StringIDIsValid_C(SCR_tt_StringID_& id);
float TIME_GetDT_C();

class RS2_Mover_Light_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    char m_pad1C[0x14];  // 0x1C..0x2F
    RS2_Mover_Light_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Mover_Light_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void MoverLight_Activate();
    void MoverLight_ComputePositionAndRotation();
    void MoverLight_CountKey();
    void MoverLight_Deactivate();
    void MoverLight_InDirection(long);
    long MoverLight_IsOnFirstKey();
    long MoverLight_IsOnLastKey();
    long MoverLight_LastInit(ViD_tt_Stock_&);
    void MoverLight_LeaveCurrentKey();
    void MoverLight_OnArriveKeyPlaySound();
    void MoverLight_OnArriveTrigger();
    void MoverLight_OnLeaveKeyPlaySound();
    void MoverLight_OnLeaveStopSound();
    void MoverLight_OnLeaveTrigger();
    void MoverLight_PlayNormal();
    void MoverLight_PlayReverse();
    void MoverLight_Reset();
    void MoverLight_SetCurrentKeyWithTriggers(long);
    void MoverLight_SetCurrentKey(long);
    void MoverLight_SetDirection(long);
    void MoverLight_TeleportTo(long, long);
    long Mover_Light_CB_Init(SCR*);
    static void Mover_Light_CB_StaticInit();
    long Mover_Light_Checkpoints_Init(SCR*);
    static void Mover_Light_Checkpoints_StaticInit();
    long Mover_Light_Functions_Init(SCR*);
    static void Mover_Light_Functions_StaticInit();
    long Mover_Light_Message_Init(SCR*);
    static void Mover_Light_Message_StaticInit();
    long Mover_Light_Public_Init(SCR*);
    static void Mover_Light_Public_StaticInit();
    long TE_MoverLight_Activate(ViD_tt_Stock_&);
    long TE_MoverLight_DeactivateOnPlace(ViD_tt_Stock_&);
    long TE_MoverLight_PlayNormal(ViD_tt_Stock_&);
    long TE_MoverLight_PlayReverse(ViD_tt_Stock_&);
    long TE_MoverLight_SwitchDirection(ViD_tt_Stock_&);
    long TE_MoverLight_TeleportTo(ViD_tt_Stock_&);
    static long TRIGGER_MoverLight_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_DeactivateOnPlace(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_PlayNormal(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_PlayReverse(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_SwitchDirection(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_TeleportTo(void*, ViD_tt_Stock_&);
};

class RS2_Mover_Light : public RS2_Mover_Light_libs {
public:
    void* m_vars;        // 0x30
    void* m_initVars;    // 0x34
    void* m_staticVars;  // 0x38
    RS2_Mover_Light(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Mover_Light();
    static RS2_Mover_Light* Create(SCR*);
    static long TRACK_Mover_Light_Loop(void*, unsigned long);
    long _Mover_Light_Loop();
};

// NONMATCHING: 99.7% early-out branch on the first time test is emitted with the opposite sense (beq vs bne)
long RS2_Mover_Light::_Mover_Light_Loop() {
    char* iv = (char*)FLD(void*, this, 0x34);
    if (FLD(long, iv, 0x3d0) == 0) {
        float dt = TIME_GetDT_C();
        FLD(float, FLD(void*, this, 0x34), 0x3dc) = FLD(float, FLD(void*, this, 0x34), 0x3dc) - dt;
        if (FLD(float, FLD(void*, this, 0x34), 0x3dc) <= 0.0f) {
            goto END;
        }
        MoverLight_LeaveCurrentKey();
        goto END;
    }
    {
        float dt = TIME_GetDT_C();
        long idx = FLD(long, iv, 0x3d8);
        FLD(float, iv, 0x3dc) = FLD(float, iv, 0x3dc) - dt / FLD(float, iv + (idx << 2), 0x18);
        if (FLD(float, FLD(void*, this, 0x34), 0x3dc) >= 0.0f) {
            MoverLight_ComputePositionAndRotation();
            goto END;
        }
        FLD(float, FLD(void*, this, 0x34), 0x3dc) = 0.0f;
        MoverLight_ComputePositionAndRotation();
        MoverLight_OnLeaveStopSound();
        FLD(long, FLD(void*, this, 0x34), 0x3cc) = (FLD(long, FLD(void*, this, 0x34), 0x3cc) + 1) % 2;
        MoverLight_OnArriveKeyPlaySound();
        if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)FLD(void*, this, 0x34) + FLD(long, FLD(void*, this, 0x34), 0x3cc) * 0xe0 + 0x28))) {
            SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)FLD(void*, this, 0x34) + FLD(long, FLD(void*, this, 0x34), 0x3cc) * 0xe0 + 0x28));
        }
        if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)FLD(void*, this, 0x34) + FLD(long, FLD(void*, this, 0x34), 0x3cc) * 0xc + 0x428))) {
            char* e = (char*)FLD(void*, this, 0x34) + FLD(long, FLD(void*, this, 0x34), 0x3cc) * 0xc;
            S_Message m = *(S_Message*)(e + 0x428);
            ((Message_LIB*)this)->MSGLIB_SendMessage(m);
        }
    }
    {
        char* r4 = (char*)FLD(void*, this, 0x34);
        float f = FLD(float, r4 + (FLD(long, r4, 0x3cc) << 2), 0x20);
        if (f > 0.0f) {
            FLD(float, FLD(void*, this, 0x34), 0x3dc) = f;
            FLD(long, FLD(void*, this, 0x34), 0x3d0) = 0;
        } else {
            MoverLight_LeaveCurrentKey();
        }
    }
END:
    return 2;
}
long RS2_Mover_Light::TRACK_Mover_Light_Loop(void* self, unsigned long) {
    return ((RS2_Mover_Light*)self)->_Mover_Light_Loop();
}
RS2_Mover_Light::RS2_Mover_Light(SCR* scr) : RS2_Mover_Light_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_Mover_Light::~RS2_Mover_Light() {}
RS2_Mover_Light* RS2_Mover_Light::Create(SCR* scr) { return new RS2_Mover_Light(scr); }
void RS2_Mover_Light::StaticInit() { RS2_Mover_Light_libs::StaticInit(); }
void RS2_Mover_Light::Init(SCR* scr) {}
#pragma push
#pragma warning off (10184)
Damage_LIB* RS2_Mover_Light::Cast_Damage_LIB() {}
Ingredient_LIB* RS2_Mover_Light::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Mover_Light::Cast_Quest_LIB() {}
#pragma pop
Message_LIB* RS2_Mover_Light::Cast_Message_LIB() { return this; }
CheckPoint_LIB* RS2_Mover_Light::Cast_CheckPoint_LIB() { return this; }
