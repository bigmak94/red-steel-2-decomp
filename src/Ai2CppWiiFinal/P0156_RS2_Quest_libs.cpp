#include "ai2cpp/interfaces.h"

class RS2_QuestManager_libs {
public:
    void QuestManager_MenuInit();
};
void* SCR_go_GetNativeObject(SCR* scr);

class RS2_Quest_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    long m_baseInit;     // 0x1C
    long m_publicInit;   // 0x20
    long m_checkInit;    // 0x24
    RS2_Quest_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Quest_libs();
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    static void TRIGGER_Quest_FirstInit(void* self, ViD_tt_Stock_& stk);
    static void TRIGGER_Quest_LastInit(void* self, ViD_tt_Stock_& stk);
    void Quest_FirstInit(ViD_tt_Stock_& stk);
    void Quest_LastInit(ViD_tt_Stock_& stk);
    static void Quest_Base_StaticInit();
    long Quest_Base_Init(SCR* scr);
    static void Quest_Public_StaticInit();
    long Quest_Public_Init(SCR* scr);
    static void Quest_Checkpoint_StaticInit();
    long Quest_Checkpoint_Init(SCR* scr);
    void Quest_UnlockSpecialChallenge();
    void Quest_ChangeStateTo(long, long);
};

void RS2_Quest_libs::TRIGGER_Quest_FirstInit(void* self, ViD_tt_Stock_& stk) {
    ((RS2_Quest_libs*)self)->Quest_FirstInit(stk);
}

void RS2_Quest_libs::TRIGGER_Quest_LastInit(void* self, ViD_tt_Stock_& stk) {
    ((RS2_Quest_libs*)self)->Quest_LastInit(stk);
}

void RS2_Quest_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        ((RS2_QuestManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 4)))->QuestManager_MenuInit();
        long v = (long)((unsigned long)data[0] >> 29);
        switch (v) {
        case 4:
            *(unsigned long*)m_initVars = 4;
            break;
        case 5:
            *(unsigned long*)m_initVars = v;
            Quest_UnlockSpecialChallenge();
            *(unsigned long*)((char*)m_initVars + 0xb0c) = 0;
            break;
        case 6:
            *(unsigned long*)m_initVars = v;
            break;
        case 7:
            Quest_ChangeStateTo(7, 0);
            break;
        }
        *(unsigned long*)((char*)m_initVars + 0xb0c) = (unsigned long)data[1] >> 29;
    } else {
        data[0] = data[0] | ((*(unsigned long*)m_initVars & 7) << 29);
        data[1] = data[1] | ((*(unsigned long*)((char*)m_initVars + 0xb0c) & 7) << 29);
    }
}

long RS2_Quest_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return 2;
}

RS2_Quest_libs::RS2_Quest_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    Message_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_Quest_libs::~RS2_Quest_libs() {}

void RS2_Quest_libs::StaticInit() {
    Quest_Base_StaticInit();
    Quest_Public_StaticInit();
    Quest_Checkpoint_StaticInit();
}

void RS2_Quest_libs::Init(SCR* scr) {
    m_baseInit = Quest_Base_Init(scr);
    m_publicInit = Quest_Public_Init(scr);
    m_checkInit = Quest_Checkpoint_Init(scr);
}

void RS2_Quest_libs::Quest_Base_StaticInit() {}

long RS2_Quest_libs::Quest_Base_Init(SCR* scr) { return 0; }

void RS2_Quest_libs::Quest_Public_StaticInit() {}

long RS2_Quest_libs::Quest_Public_Init(SCR* scr) { return 0; }

long RS2_Quest_libs::Quest_Checkpoint_Init(SCR* scr) { return 0; }

void RS2_Quest_libs::Quest_Checkpoint_StaticInit() {}
