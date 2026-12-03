#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

class RS2_Mover_Light_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    char m_pad1C[0x14];  // 0x1C..0x2F: results of the Init sub-functions (0x1C, 0x20, 0x24, 0x28, 0x2C)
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

RS2_Mover_Light_libs::RS2_Mover_Light_libs(SCR* scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}
RS2_Mover_Light_libs::~RS2_Mover_Light_libs() {}
void RS2_Mover_Light_libs::StaticInit() {
    Mover_Light_Functions_StaticInit();
    Mover_Light_Message_StaticInit();
    Mover_Light_CB_StaticInit();
    Mover_Light_Public_StaticInit();
    Mover_Light_Checkpoints_StaticInit();
}
void RS2_Mover_Light_libs::Init(SCR* scr) {
    FLD(long, this, 0x1c) = Mover_Light_Functions_Init(scr);
    FLD(long, this, 0x20) = Mover_Light_Message_Init(scr);
    FLD(long, this, 0x24) = Mover_Light_CB_Init(scr);
    FLD(long, this, 0x28) = Mover_Light_Public_Init(scr);
    FLD(long, this, 0x2c) = Mover_Light_Checkpoints_Init(scr);
}
