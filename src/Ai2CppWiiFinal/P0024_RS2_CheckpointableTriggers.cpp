#include "ai2cpp/interfaces.h"

class RS2_CheckpointableTriggers_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;          // 0xC
    void* m_initVars;      // 0x10
    void* m_staticVars;    // 0x14
    long m_functionsInit;  // 0x18
    RS2_CheckpointableTriggers_libs(SCR* scr);
    virtual ~RS2_CheckpointableTriggers_libs();
    static void StaticInit();
    void Init(SCR* scr);
    virtual long Actor_CheckpointPersistancy();
    virtual void Actor_CheckpointExchange(long* data, long mode);
};

class RS2_CheckpointableTriggers : public RS2_CheckpointableTriggers_libs {
public:
    void* m_vars;          // 0x1C
    void* m_initVars;      // 0x20
    void* m_staticVars;    // 0x24

    RS2_CheckpointableTriggers(SCR* scr);
    virtual ~RS2_CheckpointableTriggers();
    static RS2_CheckpointableTriggers* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

RS2_CheckpointableTriggers::RS2_CheckpointableTriggers(SCR* scr) : RS2_CheckpointableTriggers_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_CheckpointableTriggers::~RS2_CheckpointableTriggers() {}

RS2_CheckpointableTriggers* RS2_CheckpointableTriggers::Create(SCR* scr) {
    return new RS2_CheckpointableTriggers(scr);
}

void RS2_CheckpointableTriggers::StaticInit() {
    RS2_CheckpointableTriggers_libs::StaticInit();
}

void RS2_CheckpointableTriggers::Init(SCR* scr) {}

Quest_LIB* RS2_CheckpointableTriggers::Cast_Quest_LIB() {}

Ingredient_LIB* RS2_CheckpointableTriggers::Cast_Ingredient_LIB() {}

Message_LIB* RS2_CheckpointableTriggers::Cast_Message_LIB() {}

CheckPoint_LIB* RS2_CheckpointableTriggers::Cast_CheckPoint_LIB() {
    return this;
}

Damage_LIB* RS2_CheckpointableTriggers::Cast_Damage_LIB() {}
