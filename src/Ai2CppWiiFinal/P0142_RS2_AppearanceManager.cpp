#include "ai2cpp/interfaces.h"

class RS2_AppearanceManager_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    char m_pad1C[0x18];   // unknown members up to 0x34
    RS2_AppearanceManager_libs(SCR* scr);
    virtual ~RS2_AppearanceManager_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_AppearanceManager : public RS2_AppearanceManager_libs {
public:
    void* m_vars;   // 0x34
    void* m_initVars;   // 0x38
    void* m_staticVars;   // 0x3C
    RS2_AppearanceManager(SCR* scr);
    virtual ~RS2_AppearanceManager();
    static RS2_AppearanceManager* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() { return this; }
    virtual Message_LIB* Cast_Message_LIB() { return this; }
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};

// __ct__21RS2_AppearanceManagerFP3SCR
RS2_AppearanceManager::RS2_AppearanceManager(SCR* scr) : RS2_AppearanceManager_libs(scr) {
    m_scr = scr; m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr); m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__21RS2_AppearanceManagerFv
RS2_AppearanceManager::~RS2_AppearanceManager() {}

// Create__21RS2_AppearanceManagerFP3SCR
RS2_AppearanceManager* RS2_AppearanceManager::Create(SCR* scr) { return new RS2_AppearanceManager(scr); }

// StaticInit__21RS2_AppearanceManagerFv (tail call)
void RS2_AppearanceManager::StaticInit() { RS2_AppearanceManager_libs::StaticInit(); }

// Init__21RS2_AppearanceManagerFP3SCR
void RS2_AppearanceManager::Init(SCR* scr) {}

