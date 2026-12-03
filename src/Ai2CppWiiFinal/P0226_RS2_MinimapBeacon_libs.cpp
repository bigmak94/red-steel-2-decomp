#include "ai2cpp/interfaces.h"

class RS2_MinimapBeacon_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    long m_1C;           // 0x1C  result of MinimapBeacon_Base_Init
    long m_20;           // 0x20  result of MinimapBeacon_CB_Init
    long m_24;           // 0x24  result of MinimapBeacon_MessageImplementation_Init
    long m_28;           // 0x28  result of MinimapBeacon_Checkpoints_Init
    long m_2C;           // 0x2C  result of MinimapBeacon_InitCallback_Init
    RS2_MinimapBeacon_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_MinimapBeacon_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long MinimapBeacon_Base_Init(SCR*);
    static void MinimapBeacon_Base_StaticInit();
    long MinimapBeacon_CB_Init(SCR*);
    static void MinimapBeacon_CB_StaticInit();
    long MinimapBeacon_Checkpoints_Init(SCR*);
    static void MinimapBeacon_Checkpoints_StaticInit();
    long MinimapBeacon_InitCallback_Init(SCR*);
    static void MinimapBeacon_InitCallback_StaticInit();
    long MinimapBeacon_MessageImplementation_Init(SCR*);
    static void MinimapBeacon_MessageImplementation_StaticInit();
};

RS2_MinimapBeacon_libs::RS2_MinimapBeacon_libs(SCR* scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_MinimapBeacon_libs::~RS2_MinimapBeacon_libs() {}

void RS2_MinimapBeacon_libs::StaticInit() {
    MinimapBeacon_Base_StaticInit();
    MinimapBeacon_CB_StaticInit();
    MinimapBeacon_MessageImplementation_StaticInit();
    MinimapBeacon_Checkpoints_StaticInit();
    MinimapBeacon_InitCallback_StaticInit();
}

void RS2_MinimapBeacon_libs::Init(SCR* scr) {
    m_1C = MinimapBeacon_Base_Init(scr);
    m_20 = MinimapBeacon_CB_Init(scr);
    m_24 = MinimapBeacon_MessageImplementation_Init(scr);
    m_28 = MinimapBeacon_Checkpoints_Init(scr);
    m_2C = MinimapBeacon_InitCallback_Init(scr);
}

// Defined after its caller (Init) so it is not inlined there.
long RS2_MinimapBeacon_libs::MinimapBeacon_InitCallback_Init(SCR*) {
    return 0;
}
